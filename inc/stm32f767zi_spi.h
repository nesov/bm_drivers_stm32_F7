/*
 * stm32f767zi_spi.h
 *
 *  Created on: Oct 9, 2025
 *      Author: alexnesov
 */

#ifndef INC_STM32F767ZI_SPI_H_
#define INC_STM32F767ZI_SPI_H_

#include "stm32f767zi.h"

typedef struct {
	uint32_t SPI_DeviceMode;
	uint32_t SPI_BusConfig;
	uint32_t SPI_SclkSpeed;
	uint32_t SPI_DS; 	// DFF in SPIv1, DS in SPIv2; F767ZI doesn't have DFF in CR1, DS uses instead in CR2 register
	uint32_t SPI_FRXTH; 	// 0 = 16bit, 1 = 8bit; FRXTH - flag related to SPIv2 protocol
	uint32_t SPI_LSBFIRST;
	uint32_t SPI_CPOL;
	uint32_t SPI_CPHA;
	uint32_t SPI_SSM;
} SPI_Config_t;

typedef struct {
	SPI_RegDef_t * pSPIx;
	SPI_Config_t SPIConfig;
} SPI_Handle_t;



//SPI Device modes
#define SPI_DEVICE_MODE_MASTER	 	1
#define SPI_DEVICE_MODE_SLAVE		0

//SPI Bus Config
#define SPI_BUS_CONFIG_FULLDUPLEX		1
#define SPI_BUS_CONFIG_HALFDUPLEX		2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY	3

//SPI System Clock Config
#define SPI_SCLK_SPEED_DIV2 	0
#define SPI_SCLK_SPEED_DIV4 	1
#define SPI_SCLK_SPEED_DIV8 	2
#define SPI_SCLK_SPEED_DIV16 	3
#define SPI_SCLK_SPEED_DIV32 	4
#define SPI_SCLK_SPEED_DIV64 	5
#define SPI_SCLK_SPEED_DIV128 	6
#define SPI_SCLK_SPEED_DIV256	7

//SPI Data Frame
#define SPI_DS_8BITS 	7
#define SPI_DS_16BITS 	15

#define SPI_FRXTH16  	0 //16bit
#define SPI_FRXTH8  	1 //8bit

#define SPI_MSBFIRST0  0
#define SPI_LSBFIRST1  1



//SPI CPOL
#define SPI_CPOL_HIGH 	1
#define SPI_CPOL_LOW	0

//SPI CPHA
#define SPI_CPHA_HIGH	1
#define SPI_CPHA_LOW	0

//SPI SSM
#define SPI_SSM_EN	1
#define SPI_SSM_DI	0

//SPI Status registers bits macros to verify statuses
#define SPI_TXE_FLAG (1 << SPI_SR_TXE)
#define SPI_RXNE_FLAG (1 << SPI_SR_RXNE)
#define SPI_BUSY_FLAG (1 << SPI_SR_BSY)




/*------SPI API------*/
void SPI_PeriClockControl(SPI_RegDef_t* pSPIx, uint8_t EnorDi);

/*------SPI Init and De-Init ------*/
void SPI_Init(SPI_Handle_t* pSPIHandle);
//void SPI_DeInit(SPI_RegDef_t* pSPIx);

/*------SPI Send and Receive methods------*/
void SPI_SendData(SPI_RegDef_t* pSPIx, uint8_t * pTxBuffer, uint32_t length);
//void SPI_ReceivedData(SPI_RegDef_t* pSPIx, uint8_t * pRxBuffer, uint32_t length);
//
///*----SPI IRQ Config----*/
//void SPI_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi);
//void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
//void SPI_IRQHandling(SPI_Handle_t * pHandle);


uint8_t SPI_GetFlagStatus(SPI_RegDef_t* pSPIx, uint32_t FlagName);


void SPI_PeripheralControl(SPI_RegDef_t* pSPIx, uint8_t EnorDi);
void SPI_SSIConfig(SPI_RegDef_t* pSPIx, uint8_t EnorDi);
void SPI_SSOEConfig(SPI_RegDef_t* pSPIx, uint8_t EnorDi);


#endif /* INC_STM32F767ZI_SPI_H_ */
