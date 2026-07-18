/*
 * stm32f767zi_spi.c
 *
 *  Created on: Oct 9, 2025
 *      Author: alexnesov
 */

#include "stm32f767zi_spi.h"



void SPI_PeriClockControl(SPI_RegDef_t* pSPIx, uint8_t EnorDi){

	if (EnorDi == ENABLE) {
		if (pSPIx == SPI1){
			SPI1_PCLK_EN();
		} else if (pSPIx == SPI2) {
			SPI2_PCLK_EN();
		} else if (pSPIx == SPI3){
			SPI3_PCLK_EN();
		} else if (pSPIx == SPI4){
			SPI4_PCLK_EN();
		} else if (pSPIx == SPI5){
			SPI5_PCLK_EN();
		} else if (pSPIx == SPI6){
			SPI6_PCLK_EN();
		}
	} else {
		if (pSPIx == SPI1){
			SPI1_PCLK_DI();
		} else if (pSPIx == SPI2) {
			SPI2_PCLK_DI();
		} else if (pSPIx == SPI3){
			SPI3_PCLK_DI();
		} else if (pSPIx == SPI4){
			SPI4_PCLK_DI();
		} else if (pSPIx == SPI5){
			SPI5_PCLK_DI();
		} else if (pSPIx == SPI6){
			SPI6_PCLK_DI();
		}
	}
}

void SPI_Init(SPI_Handle_t* pSPIHandle){

	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	uint32_t tempreg1 = 0 , tempreg2 = 0;
	tempreg1 |= pSPIHandle->SPIConfig.SPI_DeviceMode << SPI_CR1_MSTR;

	if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FULLDUPLEX){
		tempreg1  &= ~(1 << SPI_CR1_BIDIMODE);

	} else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HALFDUPLEX) {
		tempreg1  |= (1 << SPI_CR1_BIDIMODE);

	} else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY){
		tempreg1 &= ~(1 << SPI_CR1_BIDIMODE);
		tempreg1 |= (1 << SPI_CR1_RXONLY);
	}

	tempreg1 |= pSPIHandle->SPIConfig.SPI_SclkSpeed << SPI_CR1_BR;
	tempreg1 |= pSPIHandle->SPIConfig.SPI_CPOL 		<< SPI_CR1_CPOL;
	tempreg1 |= pSPIHandle->SPIConfig.SPI_CPHA 		<< SPI_CR1_CPHA;
	tempreg1 |= pSPIHandle->SPIConfig.SPI_SSM 		<< SPI_CR1_SSM;

	tempreg1 |= pSPIHandle->SPIConfig.SPI_LSBFIRST 	<< SPI_CR1_LSBFIRST;

	tempreg2 |= pSPIHandle->SPIConfig.SPI_DS 		<< SPI_CR2_DS;
	tempreg2 |= pSPIHandle->SPIConfig.SPI_FRXTH 	<< SPI_CR2_FRXTH;

	pSPIHandle->pSPIx->CR1 = tempreg1;
	pSPIHandle->pSPIx->CR2 = tempreg2;

}

//void SPI_DeInit(SPI_RegDef_t* pSPIx){
//
//}

void SPI_SendData(SPI_RegDef_t* pSPIx, uint8_t* pTxBuffer, uint32_t length){

	while (length > 0){
		while (SPI_GetFlagStatus (pSPIx, SPI_TXE_FLAG) == FLAG_RESET);
		if (pSPIx->CR2 & (1 << SPI_CR2_FRXTH)){
			pSPIx->DR = *pTxBuffer;
			length--;
			pTxBuffer++;
		} else {
			pSPIx->DR = *((uint16_t*) pTxBuffer);
			length -= 2;
			(uint16_t *) pTxBuffer++;
		}
	}
}

void SPI_ReceivedData(SPI_RegDef_t* pSPIx, uint8_t * pRxBuffer, uint32_t length){

	while (length > 0){
			while (SPI_GetFlagStatus (pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);
			if (pSPIx->CR2 & (1 << SPI_CR2_FRXTH)){
				*pRxBuffer = pSPIx->DR;
				length--;
				pRxBuffer++;
			} else {
				 *((uint16_t*) pRxBuffer) = pSPIx->DR;
				length -= 2;
				(uint16_t *) pRxBuffer++;
			}
		}

}


//void SPI_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi){
//
//}
//
//void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority){
//
//}
//
//void SPI_IRQHandling(SPI_Handle_t * pHandle){
//
//}

uint8_t SPI_GetFlagStatus(SPI_RegDef_t* pSPIx, uint32_t FlagName){
	if (pSPIx->SR & FlagName){
		return FLAG_SET;
	}
	return FLAG_RESET;
}

void SPI_PeripheralControl(SPI_RegDef_t* pSPIx, uint8_t EnorDi){

	if (EnorDi == ENABLE){
		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}
}


void SPI_SSIConfig(SPI_RegDef_t* pSPIx, uint8_t EnorDi){

	if (EnorDi == ENABLE){
		pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
	}
}

void SPI_SSOEConfig(SPI_RegDef_t* pSPIx, uint8_t EnorDi){
	if (EnorDi == ENABLE){
		pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
	} else {
		pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
	}

}


