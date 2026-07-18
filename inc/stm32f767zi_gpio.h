/*
 * stm32f767zi_gpio.h
 *
 *  Created on: Oct 3, 2025
 *      Author: alexnesov
 */

#ifndef INC_STM32F767ZI_GPIO_H_
#define INC_STM32F767ZI_GPIO_H_

#include "stm32f767zi.h"


#define INPUT_MODE 	0
#define OUTPUT_MODE 1
#define ALTFUN_MODE 2
#define ANALOG_MODE 3

#define IT_FT		4
#define IT_RT		5
#define IT_RFT		6


#define OUTPUT_TYPE_PUSH_PULL 	0
#define OUTPUT_TYPE_OPEN_DRAIN 	1


#define OUTPUT_SPEED_LOW 	0
#define OUTPUT_SPEED_MEDIUM 1
#define OUTPUT_SPEED_FAST 	2
#define OUTPUT_SPEED_HIGH 	3

#define GPIO_NO_PUPD 	0
#define GPIO_PULL_UP 	1
#define GPIO_PULL_DOWN 	2


#define PIN0 	0
#define PIN1	1
#define PIN2	2
#define PIN3	3
#define PIN4	4
#define PIN5	5
#define PIN6	6
#define PIN7	7
#define PIN8	8
#define PIN9	9
#define PIN10	10
#define PIN11	11
#define PIN12	12
#define PIN13	13
#define PIN14	14
#define PIN15	15

typedef struct {
	uint8_t PinNumber;
	uint8_t PinMode;
	uint8_t PinSpeed;
	uint8_t PinPuPdControl;
	uint8_t PinOPType;
	uint8_t PinAltFunMode;
} GPIO_PinConfig_t;


typedef struct {
	GPIO_RegDef_t * pGPIOBaseAddr;
	GPIO_PinConfig_t GPIO_PinConfig;
} GPIO_Handle_t;



/**
 * GPIO API Definition
 */

void GPIO_PeriClockControl(GPIO_RegDef_t* pGPIOx, uint8_t EnorDi);
void GPIO_Init(GPIO_Handle_t* pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t* pGPIOx);
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t* pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t* pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t* pGPIOx, uint8_t PinNumber, uint8_t Value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t* pGPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t* pGPIOx, uint8_t PinNumber);

void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);


#endif /* INC_STM32F767ZI_GPIO_H_ */
