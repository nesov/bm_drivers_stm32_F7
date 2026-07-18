/*
 * stm32f767zi_gpio.c
 *
 *  Created on: Oct 3, 2025
 *      Author: alexnesov
 */

#include "stm32f767zi_gpio.h"

/**
 * GPIO API Implementation
 */

void GPIO_PeriClockControl(GPIO_RegDef_t* pGPIOx, uint8_t EnorDi){
	if (EnorDi == ENABLE) {
		if (pGPIOx == GPIOA){ GPIOA_PCLK_EN(); }
		else if (pGPIOx == GPIOB){ GPIOB_PCLK_EN(); }
		else if (pGPIOx == GPIOC){ GPIOC_PCLK_EN(); }
		else if (pGPIOx == GPIOD){ GPIOD_PCLK_EN(); }
		else if (pGPIOx == GPIOE){ GPIOE_PCLK_EN(); }
		else if (pGPIOx == GPIOF){ GPIOF_PCLK_EN(); }
		else if (pGPIOx == GPIOG){ GPIOG_PCLK_EN(); }
		else if (pGPIOx == GPIOH){ GPIOH_PCLK_EN(); }
		else if (pGPIOx == GPIOI){ GPIOI_PCLK_EN(); }
		else if (pGPIOx == GPIOJ){ GPIOJ_PCLK_EN(); }
		else if (pGPIOx == GPIOK){ GPIOK_PCLK_EN(); }
	}

	if (EnorDi == DISABLE) {
		if (pGPIOx == GPIOA){ GPIOA_PCLK_DI(); }
		else if (pGPIOx == GPIOB){ GPIOB_PCLK_DI(); }
		else if (pGPIOx == GPIOC){ GPIOC_PCLK_DI(); }
		else if (pGPIOx == GPIOD){ GPIOD_PCLK_DI(); }
		else if (pGPIOx == GPIOE){ GPIOE_PCLK_DI(); }
		else if (pGPIOx == GPIOF){ GPIOF_PCLK_DI(); }
		else if (pGPIOx == GPIOG){ GPIOG_PCLK_DI(); }
		else if (pGPIOx == GPIOH){ GPIOH_PCLK_DI(); }
		else if (pGPIOx == GPIOI){ GPIOI_PCLK_DI(); }
		else if (pGPIOx == GPIOJ){ GPIOJ_PCLK_DI(); }
		else if (pGPIOx == GPIOK){ GPIOK_PCLK_DI(); }
	}
}

void GPIO_Init(GPIO_Handle_t *pGPIOHandle){

	GPIO_PeriClockControl(pGPIOHandle->pGPIOBaseAddr, ENABLE);

    uint32_t temp = 0;
    if (pGPIOHandle->GPIO_PinConfig.PinMode <= ANALOG_MODE){
        uint32_t pos = 2 * pGPIOHandle->GPIO_PinConfig.PinNumber;
        temp = (pGPIOHandle->GPIO_PinConfig.PinMode << pos);
        pGPIOHandle->pGPIOBaseAddr->MODER &= ~(0x3U << pos);
        pGPIOHandle->pGPIOBaseAddr->MODER |= temp;
    } else {
        if (pGPIOHandle->GPIO_PinConfig.PinMode == IT_FT){
            EXTI->EXTI_FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.PinNumber);
            EXTI->EXTI_RTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.PinNumber);
        } else if (pGPIOHandle->GPIO_PinConfig.PinMode == IT_RT){
            EXTI->EXTI_RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.PinNumber);
            EXTI->EXTI_FTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.PinNumber);
        } else if (pGPIOHandle->GPIO_PinConfig.PinMode == IT_RFT){
            EXTI->EXTI_FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.PinNumber);
            EXTI->EXTI_RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.PinNumber);
        }

        uint8_t idx = pGPIOHandle->GPIO_PinConfig.PinNumber / 4;
        uint8_t pos  = (pGPIOHandle->GPIO_PinConfig.PinNumber % 4) * 4;
        uint8_t portcode = GPIO_BASE_ADDR_TO_CODE(pGPIOHandle->pGPIOBaseAddr);

        SYSCFG_PCLK_EN();

        SYSCFG->SYSCFG_EXTICR[idx] &= ~(0xF << pos);
        SYSCFG->SYSCFG_EXTICR[idx] |=  ((uint32_t)portcode << pos);

        EXTI->EXTI_IMR |= (1 << pGPIOHandle->GPIO_PinConfig.PinNumber);
    }

    temp = (pGPIOHandle->GPIO_PinConfig.PinSpeed << (2 * pGPIOHandle->GPIO_PinConfig.PinNumber));
    pGPIOHandle->pGPIOBaseAddr->OSPEEDR &= ~(0x3 << (2 * pGPIOHandle->GPIO_PinConfig.PinNumber));
    pGPIOHandle->pGPIOBaseAddr->OSPEEDR |= temp;

    temp = (pGPIOHandle->GPIO_PinConfig.PinPuPdControl << (2 * pGPIOHandle->GPIO_PinConfig.PinNumber));
    pGPIOHandle->pGPIOBaseAddr->PUPDR &= ~(0x3 << (2 * pGPIOHandle->GPIO_PinConfig.PinNumber));
    pGPIOHandle->pGPIOBaseAddr->PUPDR |= temp;

    temp = (pGPIOHandle->GPIO_PinConfig.PinOPType << pGPIOHandle->GPIO_PinConfig.PinNumber);
    pGPIOHandle->pGPIOBaseAddr->OTYPER &= ~(0x1 << pGPIOHandle->GPIO_PinConfig.PinNumber);
    pGPIOHandle->pGPIOBaseAddr->OTYPER |= temp;

    if (pGPIOHandle->GPIO_PinConfig.PinMode == ALTFUN_MODE){
        uint8_t afr_index = pGPIOHandle->GPIO_PinConfig.PinNumber / 8;
        uint8_t afr_pos   = (pGPIOHandle->GPIO_PinConfig.PinNumber % 8) * 4;
        pGPIOHandle->pGPIOBaseAddr->AFR[afr_index] &= ~(0xF << afr_pos);
        pGPIOHandle->pGPIOBaseAddr->AFR[afr_index] |= ( (pGPIOHandle->GPIO_PinConfig.PinAltFunMode & 0xF) << afr_pos);
    }
}


void GPIO_DeInit(GPIO_RegDef_t *pGPIOx){
	if (pGPIOx == GPIOA){ GPIOA_REG_RESET(); }
	else if(pGPIOx == GPIOB){GPIOB_REG_RESET(); }
	else if (pGPIOx == GPIOC){ GPIOC_REG_RESET(); }
	else if (pGPIOx == GPIOD){ GPIOD_REG_RESET(); }
	else if (pGPIOx == GPIOE){ GPIOE_REG_RESET(); }
	else if (pGPIOx == GPIOF){ GPIOF_REG_RESET(); }
	else if (pGPIOx == GPIOG){ GPIOG_REG_RESET(); }
	else if (pGPIOx == GPIOH){ GPIOH_REG_RESET(); }
	else if (pGPIOx == GPIOI){ GPIOI_REG_RESET(); }
	else if (pGPIOx == GPIOJ){ GPIOJ_REG_RESET(); }
	else { GPIOK_REG_RESET(); }
}


uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t* pGPIOx, uint8_t PinNumber){
	return (uint8_t)((pGPIOx -> IDR >> PinNumber) & 0x00000001);;
}


uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t* pGPIOx){
	return (uint16_t)(pGPIOx ->IDR);
}


void GPIO_WriteToOutputPin(GPIO_RegDef_t* pGPIOx, uint8_t PinNumber, uint8_t Value){
	if (Value  ==  GPIO_PIN_SET){
		pGPIOx->ODR |= (1 << PinNumber);
	}else {
		pGPIOx->ODR &= ~(1 << PinNumber);
	}
}


void GPIO_WriteToOutputPort(GPIO_RegDef_t* pGPIOx, uint16_t Value){
	pGPIOx->ODR = Value;
}


void GPIO_ToggleOutputPin(GPIO_RegDef_t* pGPIOx, uint8_t PinNumber){
	pGPIOx->ODR  ^= (1 << PinNumber);
}


void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi){

	if (EnorDi == ENABLE){
		if (IRQNumber <= 31){
			*NVIC_ISER0 |= (1 << IRQNumber);
		}else if (IRQNumber > 31 && IRQNumber < 64){
			*NVIC_ISER1 |= (1 << (IRQNumber % 32));
		}else if (IRQNumber >= 64 && IRQNumber < 96){
			*NVIC_ISER2 |= (1 << (IRQNumber % 64));
		}
	} else {
		if (IRQNumber <= 31){
				*NVIC_ICER0 |= (1 << IRQNumber);
			}else if (IRQNumber > 31 && IRQNumber < 64){
				*NVIC_ICER1 |= (1 << (IRQNumber % 32));
			}else if (IRQNumber >= 64 && IRQNumber < 96){
				*NVIC_ICER2 |= (1 << (IRQNumber % 64));
		}
	}
}


void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority){
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
	*(NVIC_IPR_BASEADDR + iprx) |= (IRQPriority << shift);

}


void GPIO_IRQHandling(uint8_t PinNumber){
	if(EXTI->EXTI_PR & (1 << PinNumber)){
		EXTI->EXTI_PR |= (1 << PinNumber);
	}
}

