#include "mfrc522.h"

HAL_StatusTypeDef MFRC522_ReadReg(SPI_HandleTypeDef *hspi, uint8_t addr, uint8_t* value){
	uint8_t tx[2];
	uint8_t rx[2] = {0};

	tx[0] = (addr << 1) | 0x80; //Se desplaza un 0 y se pone el bit mas significativo a 1 (lectura)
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

	tx[0] = addr & 0x7e; //Se desplaza un 0 y se pone el bit mas significativo a 0 (escritura)
	tx[1] = data;

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_StatusTypeDef status = HAL_SPI_Transmit(hspi, tx, 2, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);

	return status;
}

HAL_StatusTypeDef MFRC522_AntennaOn(SPI_HandleTypeDef *hspi){
	uint8_t value;

	HAL_StatusTypeDef status = MFRC522_ReadReg(hspi, TX_CONTROL_REG, &value);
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

	HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET); //Mantenemos el PE3 en HIGH para que el giroscopio esté deseleccionado

	while(i<10){
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET); //Nos aseguramos de que PA4 (CS del MFRC522) está deseleccionado antes de reiniciar
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET); //Reseteamos el MRFC522 poniendo el PA3 (RST) a 0 (activo nivel bajo), para evitar que estuviera en un estado inesperado al iniciar la comunicación
		HAL_Delay(2);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET); //quitamos el reset
		HAL_Delay(10); //tiempo para que se estabilice

		HAL_StatusTypeDef status = MFRC522_ReadReg(hspi, VERSION_REG, &version);

		if (status == HAL_OK){
			if (version == 0x91 || version == 0x92)
				break;
		}
		i++;
	}

	if(i >= 10)
		return HAL_ERROR;
	return MFRC522_AntennaOn(hspi);
}
