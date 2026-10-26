#include "mfrc522.h"

HAL_StatusTypeDef MFRC522_ReadReg(SPI_HandleTypeDef *hspi, uint8_t addr, uint8_t* value){
	uint8_t tx[2];
	uint8_t rx[2] = {0};

	tx[0] = ((addr << 1) & 0x7E) | 0x80; // Mismo formato SPI, con bit 7 = lectura
	tx[1] = 0x0;

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET); 	//seleccionamos el chipselect del MRFC522
	HAL_StatusTypeDef status = HAL_SPI_TransmitReceive(hspi, tx, rx, 2, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET); 	//deseleccionamos el MRFC522

	if(status == HAL_OK){
		*value = rx[1];
	}

	return status;
}

HAL_StatusTypeDef MFRC522_WriteReg(SPI_HandleTypeDef *hspi, uint8_t addr, uint8_t data){
	uint8_t tx[2];

	tx[0] = (addr << 1) & 0x7E; // SPI: bit 7 = escritura, bits 6..1 = direccion, bit 0 = 0
	tx[1] = data;

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_StatusTypeDef status = HAL_SPI_Transmit(hspi, tx, 2, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);

	return status;
}

HAL_StatusTypeDef MFRC522_AntennaOn(SPI_HandleTypeDef *hspi){
	uint8_t value;
	HAL_StatusTypeDef status;

	if (hspi == NULL)
			return HAL_ERROR;

	status = MFRC522_ReadReg(hspi, TX_CONTROL_REG, &value);
	if(status != HAL_OK){
		return status;
	}

	value |= 0x3;
	status = MFRC522_WriteReg(hspi, TX_CONTROL_REG, value);

	return status;
}

HAL_StatusTypeDef MFRC522_Init(SPI_HandleTypeDef *hspi){
	uint8_t version;
	uint8_t i = 0;
	HAL_StatusTypeDef status;

	if (hspi == NULL)
		return HAL_ERROR;

	HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET); //Mantenemos el PE3 en HIGH para que el giroscopio esté deseleccionado

	while(i<10){
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET); //Nos aseguramos de que PA4 (CS del MFRC522) está deseleccionado antes de reiniciar
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET); //Reseteamos el MRFC522 poniendo el PA3 (RST) a 0 (activo nivel bajo), para evitar que estuviera en un estado inesperado al iniciar la comunicación
		HAL_Delay(10);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET); //quitamos el reset
		HAL_Delay(10); //tiempo para que se estabilice

		status = MFRC522_ReadReg(hspi, VERSION_REG, &version);

		if (status == HAL_OK){
			if (version == 0x91 || version == 0x92)
				break;
		}
		i++;
	}

	if(i >= 10)
		return HAL_ERROR;

	//Configurar la modulación
	status = MFRC522_WriteReg(hspi, TX_ASK_REG, 0x40);
	if (status != HAL_OK) return status;

	status = MFRC522_WriteReg(hspi, RX_MODE_REG, 0x08); //Para descartar señales de menos de cuatro bits
	if (status != HAL_OK) return status;

	if (status != HAL_OK)
	    return status;

	return MFRC522_AntennaOn(hspi);
}

HAL_StatusTypeDef MFRC522_Transceive(SPI_HandleTypeDef *hspi, uint8_t* data, uint8_t length, uint8_t *response, uint8_t tx_last_bits, uint8_t *response_length){
	HAL_StatusTypeDef status;
	uint8_t irq = 0;
	uint8_t error = 0;
	uint8_t fifo_level = 0;
	uint32_t start_time;
	*response_length = 0;

	if (hspi == NULL || data == NULL || length == 0 || length > 64)
		return HAL_ERROR;

	//Detener comandos anteriores
	 status = MFRC522_WriteReg(hspi, COMMAND_REG, 0x00);
	 if (status != HAL_OK) return status;

	//Borrar indicadores anteriores
	status = MFRC522_WriteReg(hspi, COM_IRQ_REG, 0x7F);
	if (status != HAL_OK) return status;

	//Vaciar el FIFO
	status = MFRC522_WriteReg(hspi, FIFO_LEVEL_REG, 0x80);
	if (status != HAL_OK) return status;

	//Introducir los bytes en el FIFO
	for (uint8_t i = 0; i < length; i++)
	{
		status = MFRC522_WriteReg(hspi, FIFO_DATA_REG, data[i]);
		if (status != HAL_OK) return status;
	}

	//Configuramos cuántos bits del último byte son válidos
	status = MFRC522_WriteReg(hspi, BIT_FRAMING_REG, tx_last_bits);
	if (status != HAL_OK) return status;

	//Seleccionamos el comando Transceive
	status = MFRC522_WriteReg(hspi, COMMAND_REG, TRANSCEIVE);
	if (status != HAL_OK) return status;

	//Iniciamos la transmisión
	status = MFRC522_WriteReg(hspi, BIT_FRAMING_REG, 0x80 | tx_last_bits); // 1000 0xxx
	if (status != HAL_OK) return status;

	start_time = HAL_GetTick();

	while (1) {
		status = MFRC522_ReadReg(hspi, COM_IRQ_REG, &irq);
		if (status != HAL_OK)
			break;

		// RxIRq, IdleIRq o ErrIRq
		if (irq & 0x32)
			break;

		// TimerIRq o timeout del STM32
		if ((irq & 0x01) || (HAL_GetTick() - start_time >= 30U)) {
			status = HAL_TIMEOUT;
			break;
		}
	}

	//Comprobar errores del MFRC522
	if (status == HAL_OK) {
		status = MFRC522_ReadReg(hspi, ERROR_REG, &error);

		// Errores, incluida una posible colisión
		if (status == HAL_OK && (error & 0xDF))
			status = HAL_ERROR;
	}

	//Recuperar la respuesta
	if (status == HAL_OK) {
		status = MFRC522_ReadReg(hspi, FIFO_LEVEL_REG, &fifo_level);

		if (status == HAL_OK) {
			if (fifo_level == 0) {
				status = HAL_ERROR;
			} else {
				for (uint8_t i = 0; i < fifo_level; i++) {
					status = MFRC522_ReadReg(hspi, FIFO_DATA_REG, &response[i]);

					if (status != HAL_OK)
						break;
				}
			}
		}
	}

	*response_length = fifo_level;

	//Finalizar la operación (también si hubo timeout o error)
	HAL_StatusTypeDef stop_status;

	// Desactivar StartSend
	stop_status = MFRC522_WriteReg(hspi, BIT_FRAMING_REG, tx_last_bits);

	if (status == HAL_OK)
	    status = stop_status;

	// Detener Transceive
	stop_status = MFRC522_WriteReg(hspi, COMMAND_REG, 0x00);

	if (status == HAL_OK)
	    status = stop_status;

	return status;
}

HAL_StatusTypeDef MFRC522_Request(SPI_HandleTypeDef *hspi)
{
    uint8_t REQA = 0x26;
    uint8_t ATQA[64] = {0};
    uint8_t control;
    uint8_t response_length = 0;

    // Enviar REQA (7 bits) y recibir ATQA
    HAL_StatusTypeDef status = MFRC522_Transceive(hspi, &REQA, sizeof(REQA), ATQA, 7, &response_length);

    if (status != HAL_OK)
        return status;

    // ATQA debe contener exactamente 2 bytes
    if (response_length != 2)
        return HAL_ERROR;

    // Comprobar que el último byte recibido está completo
    status = MFRC522_ReadReg(hspi, CONTROL_REG, &control);

    if (status != HAL_OK)
        return status;

    if ((control & 0x07) != 0)
        return HAL_ERROR;

    return HAL_OK;
}
