#ifndef MFRC522_H
#define MFRC522_H

#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_def.h"


//REGISTROS
#define VERSION_REG  0x37
#define TX_CONTROL_REG 0x14
#define ANTENNA_ENABLE 0x3 //bits 0 y 1 de TxControlReg

HAL_StatusTypeDef MFRC522_ReadReg(SPI_HandleTypeDef *hspi, uint8_t addr, uint8_t* value);
HAL_StatusTypeDef MFRC522_WriteReg(SPI_HandleTypeDef *hspi, uint8_t addr, uint8_t data);
HAL_StatusTypeDef MFRC522_Init(SPI_HandleTypeDef *hspi);
HAL_StatusTypeDef MFRC522_AntennaOn(SPI_HandleTypeDef *hspi);
void MFRC522_Transceive(void);
void MFRC522_Request(void);
void MFRC522_ReadUID(void);

#endif
