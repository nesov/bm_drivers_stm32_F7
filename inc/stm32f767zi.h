/*
 * stm32f767zi.h
 *
 *  Created on: Oct 1, 2025
 *      Author: alexnesov
 */

#ifndef INC_STM32F767ZI_H_
#define INC_STM32F767ZI_H_

#include <stdint.h>

#define __vo volatile


/*
 * ARM Cortex M7 NVIC Registers addresses
 * */


#define NVIC_ISER0  		((__vo uint32_t *)0xE000E100)
#define NVIC_ISER1  		((__vo uint32_t *)0xE000E104)
#define NVIC_ISER2  		((__vo uint32_t *)0xE000E108)
#define NVIC_ISER3  		((__vo uint32_t *)0xE000E10C)


#define NVIC_ICER0 			((__vo uint32_t *) 0xE000E180)
#define NVIC_ICER1 			((__vo uint32_t *) 0xE000E184)
#define NVIC_ICER2 			((__vo uint32_t *) 0xE000E188)
#define NVIC_ICER3 			((__vo uint32_t *) 0xE000E18C)

#define NVIC_IPR_BASEADDR 			((__vo uint32_t *) 0xE000E400)

#define NO_PR_BITS_IMPLEMENTED 4


/*
 * STM32F767xx details
 * */

#define FLASH_BASEADDR 		0x08000000U

#define SRAM1_BASEADDR 		0x20020000U 		// 368kb
#define SRAM2_BASEADDR		0x2007C000U 		// 16kb

#define ROM_BASEADDR 		0x1FF00000 			// 60kb
#define SRAM 				SRAM1_BASEADDR


//Clock bus addresses
#define PERIPH_BASEADDR 	0x40000000U

#define APB1_PERIPH_BASE 	PERIPH_BASEADDR
#define APB2_PERIPH_BASE 	0x40010000U

#define AHB1_PERIPH_BASE  	0x40020000U
#define AHB2_PERIPH_BASE  	0x50000000U
#define AHB3_PERIPH_BASE  	0xA0000000U

// AHB1 PERIPHIRALS
#define RCC_BASE_ADDR	(AHB1_PERIPH_BASE + 0x3800)

#define GPIOA_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x0000)
#define GPIOB_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x0400)
#define GPIOC_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x0800)
#define GPIOD_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x0C00)
#define GPIOE_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x1000)
#define GPIOF_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x1400)
#define GPIOG_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x1800)
#define GPIOH_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x1C00)
#define GPIOI_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x2000)
#define GPIOJ_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x2400)
#define GPIOK_BASE_ADDR 	(AHB1_PERIPH_BASE + 0x2800)


// AHB2 PERIPHIRALS


// AHB3 PERIPHIRALS


// APB1 PERIPHIRALS
#define I2C1_BASE_ADDR 		(APB1_PERIPH_BASE + 0x5400)
#define I2C2_BASE_ADDR 		(APB1_PERIPH_BASE + 0x5800)
#define I2C3_BASE_ADDR 		(APB1_PERIPH_BASE + 0x5C00)

#define SPI2_BASE_ADDR 		(APB1_PERIPH_BASE + 0x3800)
#define SPI3_BASE_ADDR 		(APB1_PERIPH_BASE + 0x3C00)


#define USART2_BASE_ADDR 	(APB1_PERIPH_BASE + 0x4400)
#define USART3_BASE_ADDR 	(APB1_PERIPH_BASE + 0x4800)

#define UART4_BASE_ADDR 	(APB1_PERIPH_BASE + 0x4C00)
#define UART5_BASE_ADDR 	(APB1_PERIPH_BASE + 0x5000)


// APB2 PERIPHIRALS
#define EXTI_BASE_ADDR 		(APB2_PERIPH_BASE + 0x3C00)

#define SPI1_BASE_ADDR 		(APB2_PERIPH_BASE + 0x3000)
#define SPI4_BASE_ADDR 		(APB2_PERIPH_BASE + 0x3400)
#define SPI5_BASE_ADDR		(APB2_PERIPH_BASE + 0x5000)
#define SPI6_BASE_ADDR		(APB2_PERIPH_BASE + 0x5400)

#define USART1_BASE_ADDR (APB2_PERIPH_BASE + 0x1000)
#define USART6_BASE_ADDR (APB2_PERIPH_BASE + 0x1400)

#define SYSCFG_BASE_ADDR (APB2_PERIPH_BASE + 0x3800)


//GPIO Register map
typedef struct {
	__vo uint32_t MODER;
	__vo uint32_t OTYPER;
	__vo uint32_t OSPEEDR;
	__vo uint32_t PUPDR;
	__vo uint32_t IDR;
	__vo uint32_t ODR;
	__vo uint32_t BSRR;
	__vo uint32_t LCKR;
	__vo uint32_t AFR[2];//AFR[0] - Alternative Functionality low register, AFR[1] - Alternative Functionality High register
} GPIO_RegDef_t;

//RCC Register map
typedef struct {
	__vo uint32_t RCC_CR;
	__vo uint32_t RCC_PLLCFGR;
	__vo uint32_t RCC_CFGR;
	__vo uint32_t RCC_CIR;
	__vo uint32_t RCC_AHB1RSTR;
	__vo uint32_t RCC_AHB2RSTR;
	__vo uint32_t RCC_AHB3RSTR;
	uint32_t _RESERVED1;
	__vo uint32_t RCC_APB1RSTR;
	__vo uint32_t RCC_APB2RSTR;
	uint32_t _RESERVED2[2];
	__vo uint32_t RCC_AHB1ENR;
	__vo uint32_t RCC_AHB2ENR;
	__vo uint32_t RCC_AHB3ENR;
	uint32_t _RESERVED3;
	__vo uint32_t RCC_APB1ENR;
	__vo uint32_t RCC_APB2ENR;
	uint32_t _RESERVED4[2];
	__vo uint32_t RCC_AHB1LPENR;
	__vo uint32_t RCC_AHB2LPENR;
	__vo uint32_t RCC_AHB3LPENR;
	uint32_t _RESERVED5;
	__vo uint32_t RCC_APB1LPENR;
	__vo uint32_t RCC_APB2LPENR;
	uint32_t _RESERVED6[2];
	__vo uint32_t RCC_BDCR;
	__vo uint32_t RCC_CSR;
	uint32_t _RESERVED7[2];
	__vo uint32_t RCC_SSCGR;
	__vo uint32_t RCC_PLLI2SCFGR;
	__vo uint32_t RCC_PLLSAICFGR;
	__vo uint32_t RCC_DCKCFGR1;
	__vo uint32_t RCC_DCKCFGR2;
} RCC_RegDef_t;


//EXTI Register map
typedef struct {
	__vo uint32_t EXTI_IMR;
	__vo uint32_t EXTI_EMR;
	__vo uint32_t EXTI_RTSR;
	__vo uint32_t EXTI_FTSR;
	__vo uint32_t EXTI_SWIER;
	__vo uint32_t EXTI_PR;
} EXTI_RegDef_t;

//SYSCFG Register map
typedef struct {
	__vo uint32_t SYSCFG_MEMRMP; 		// 0x00
	__vo uint32_t SYSCFG_PMC;			// 0x04
	__vo uint32_t SYSCFG_EXTICR[4]; 	// 0x08 - 0x14
	uint32_t _RESERVED0;				// 0x18 - reserved
	__vo uint32_t SYSCFG_CBR;			// 0x1C
	__vo uint32_t SYSCFG_CMPCR;			// 0x20
} SYSCFG_Reg_Def_t;

// SPI Register map

typedef struct {
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t SR;
	__vo uint32_t DR;
	__vo uint32_t CRCPR;
	__vo uint32_t RXCRCR;
	__vo uint32_t TXCRCR;
	__vo uint32_t I2SCFGR;
	__vo uint32_t I2SPR;
} SPI_RegDef_t;

//SPI_CR1 bits
#define SPI_CR1_CPHA 		0
#define SPI_CR1_CPOL 		1
#define SPI_CR1_MSTR 		2
#define SPI_CR1_BR 			3 // uses 3,4,5 bits
#define SPI_CR1_SPE 		6
#define SPI_CR1_LSBFIRST 	7
#define SPI_CR1_SSI			8
#define SPI_CR1_SSM			9
#define SPI_CR1_RXONLY		10
#define SPI_CR1_CRCL		11
#define SPI_CR1_CRCNEXT		12
#define SPI_CR1_CRCEN		13
#define SPI_CR1_BIDIOE		14
#define SPI_CR1_BIDIMODE	15

//SPI_CR2 bits
#define SPI_CR2_RXDMAEN 	0
#define SPI_CR2_TXDMAEN		1
#define SPI_CR2_SSOE		2
#define SPI_CR2_NSSP		3
#define SPI_CR2_FRF			4
#define SPI_CR2_ERRIE		5
#define SPI_CR2_RXNEIE 		6
#define SPI_CR2_TXEIE		7
#define SPI_CR2_DS 			8	// uses 4 bits 8,9,10 and 11 to store frame size value
#define SPI_CR2_FRXTH		12
#define SPI_CR2_LDMA_RX		13
#define SPI_CR2_LDMA_TX		14

//SPI_SR
#define SPI_SR_RXNE 		0
#define SPI_SR_TXE			1
#define SPI_SR_CHSIDE 		2
#define SPI_SR_UDR 			3
#define SPI_SR_CRCERR 		4
#define SPI_SR_MODF			5
#define SPI_SR_OVR			6
#define SPI_SR_BSY			7
#define SPI_SR_FRE			8
#define SPI_SR_FRLVL		9		//uses 2bits 9,10 to hold value
#define SPI_SR_FTLVL		11		//uses 2bits 11,12 to hold value



#define RCC 		((RCC_RegDef_t *) RCC_BASE_ADDR)
#define EXTI 		((EXTI_RegDef_t* ) EXTI_BASE_ADDR)
#define SYSCFG 		((SYSCFG_Reg_Def_t *) SYSCFG_BASE_ADDR)


#define SPI1 		((SPI_RegDef_t*) SPI1_BASE_ADDR)
#define SPI2		((SPI_RegDef_t*) SPI2_BASE_ADDR)
#define SPI3		((SPI_RegDef_t*) SPI3_BASE_ADDR)
#define SPI4		((SPI_RegDef_t*) SPI4_BASE_ADDR)
#define SPI5		((SPI_RegDef_t*) SPI5_BASE_ADDR)
#define SPI6		((SPI_RegDef_t*) SPI6_BASE_ADDR)

#define GPIOA 		((GPIO_RegDef_t*) GPIOA_BASE_ADDR)
#define GPIOB 		((GPIO_RegDef_t*) GPIOB_BASE_ADDR)
#define GPIOC 		((GPIO_RegDef_t*) GPIOC_BASE_ADDR)
#define GPIOD 		((GPIO_RegDef_t*) GPIOD_BASE_ADDR)
#define GPIOE 		((GPIO_RegDef_t*) GPIOE_BASE_ADDR)
#define GPIOF 		((GPIO_RegDef_t*) GPIOF_BASE_ADDR)
#define GPIOG 		((GPIO_RegDef_t*) GPIOG_BASE_ADDR)
#define GPIOH 		((GPIO_RegDef_t*) GPIOH_BASE_ADDR)
#define GPIOI 		((GPIO_RegDef_t*) GPIOI_BASE_ADDR)
#define GPIOJ 		((GPIO_RegDef_t*) GPIOJ_BASE_ADDR)
#define GPIOK 		((GPIO_RegDef_t*) GPIOK_BASE_ADDR)



/* Enable Peripherals */
/* GPIO Enable Clock */
#define GPIOA_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 4))
#define GPIOF_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 5))
#define GPIOG_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 6))
#define GPIOH_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 7))
#define GPIOI_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 8))
#define GPIOJ_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 9))
#define GPIOK_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 10))


/* SPI Enable Clock */
#define SPI1_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 15))
#define SPI4_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 13))
#define SPI5_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 20))
#define SPI6_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 21))

/* I2C Enable Clock */
#define I2C1_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 22))
#define I2C3_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 23))


/* SysConfig Enable Clock*/
#define SYSCFG_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 14))


/* UART Enable Clock */
#define UART4_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 19))
#define UART5_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 20))


/* USART Enable Clock */
#define USART2_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 17))
#define USART3_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 18))


/* Disable Peripherals */
/* GPIO Disable Clock */
#define GPIOA_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 4))
#define GPIOF_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 5))
#define GPIOG_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 6))
#define GPIOH_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 7))
#define GPIOI_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 8))
#define GPIOJ_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 9))
#define GPIOK_PCLK_DI() (RCC->RCC_AHB1ENR &= ~(1 << 10))


/* SPI Disable Clock */
#define SPI1_PCLK_DI() (RCC->RCC_APB2ENR &= ~(1 << 12))
#define SPI2_PCLK_DI() (RCC->RCC_APB1ENR &= ~(1 << 14))
#define SPI3_PCLK_DI() (RCC->RCC_APB1ENR &= ~(1 << 15))
#define SPI4_PCLK_DI() (RCC->RCC_APB2ENR &= ~(1 << 13))
#define SPI5_PCLK_DI() (RCC->RCC_APB2ENR &= ~(1 << 20))
#define SPI6_PCLK_DI() (RCC->RCC_APB2ENR &= ~(1 << 21))


/* I2C Disable Clock */
#define I2C1_PCLK_DI() (RCC->RCC_APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DI() (RCC->RCC_APB1ENR &= ~(1 << 22))
#define I2C3_PCLK_DI() (RCC->RCC_APB1ENR &= ~(1 << 23))


/* SysConfig Disable Clock*/
#define SYSCFG_PCLK_DI() (RCC->RCC_APB2ENR &= ~(1 << 14))

/* UART Disable Clock */
#define UART4_PCLK_DI() (RCC->RCC_APB1ENR &= ~(1 << 19))
#define UART5_PCLK_DI() (RCC->RCC_APB1ENR &= ~(1 << 20))


/* USART Disable Clock */
#define USART2_PCLK_DI() (RCC->RCC_APB1ENR &= ~(1 << 17))
#define USART3_PCLK_DI() (RCC->RCC_APB1ENR &= ~(1 << 18))


/* Reset GPIO */
#define GPIOA_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 0)); (RCC->RCC_AHB1RSTR &= ~(1 << 0)); } while(0)
#define GPIOB_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 1)); (RCC->RCC_AHB1RSTR &= ~(1 << 1)); } while(0)
#define GPIOC_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 2)); (RCC->RCC_AHB1RSTR &= ~(1 << 2)); } while(0)
#define GPIOD_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 3)); (RCC->RCC_AHB1RSTR &= ~(1 << 3)); } while(0)
#define GPIOE_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 4)); (RCC->RCC_AHB1RSTR &= ~(1 << 4)); } while(0)
#define GPIOF_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 5)); (RCC->RCC_AHB1RSTR &= ~(1 << 5)); } while(0)
#define GPIOG_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 6)); (RCC->RCC_AHB1RSTR &= ~(1 << 6)); } while(0)
#define GPIOH_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 7)); (RCC->RCC_AHB1RSTR &= ~(1 << 7)); } while(0)
#define GPIOI_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 8)); (RCC->RCC_AHB1RSTR &= ~(1 << 8)); } while(0)
#define GPIOJ_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 9)); (RCC->RCC_AHB1RSTR &= ~(1 << 9)); } while(0)
#define GPIOK_REG_RESET() do { (RCC->RCC_AHB1RSTR |= (1 << 10)); (RCC->RCC_AHB1RSTR &= ~(1 << 10)); } while(0)



#define GPIO_BASE_ADDR_TO_CODE(x) ((x == GPIOA) ? 0 : \
								  (x == GPIOB) ? 1 : \
								  (x == GPIOC) ? 2 : \
								  (x == GPIOD) ? 3 : \
								  (x == GPIOE) ? 4 : \
								  (x == GPIOF) ? 5 : \
								  (x == GPIOG) ? 6 : \
								  (x == GPIOH) ? 7 : \
								  (x == GPIOI) ? 8 : \
								  (x == GPIOJ) ? 9 : \
								  (x == GPIOK) ? 10 :0)


//generic macro
#define ENABLE 				1
#define DISABLE 			0
#define SET 				ENABLE
#define RESET 				DISABLE
#define GPIO_PIN_SET 		SET
#define GPIO_PIN_RESET 		RESET

#define FLAG_SET 			SET
#define FLAG_RESET 			RESET

//IRQs table
//GPIO Lines
#define IRQ_NO_EXTI0		6
#define IRQ_NO_EXTI1		7
#define IRQ_NO_EXTI2		8
#define IRQ_NO_EXTI3		9
#define IRQ_NO_EXTI4		10
#define IRQ_NO_EXTI9_5		23
#define IRQ_NO_EXTI15_10	40

//SPI Periph Lines
#define IRQ_NO_SPI1			35
#define IRQ_NO_SPI2			36
#define IRQ_NO_SPI3			51
#define IRQ_NO_SPI4			84
#define IRQ_NO_SPI5			85
#define IRQ_NO_SPI6			86


//IRQ priorities
#define NVIC_IRQ_PRI0	0
#define NVIC_IRQ_PRI1	1
#define NVIC_IRQ_PRI2	2
#define NVIC_IRQ_PRI3	3
#define NVIC_IRQ_PRI4	4
#define NVIC_IRQ_PRI5	5
#define NVIC_IRQ_PRI6	6
#define NVIC_IRQ_PRI7	7
#define NVIC_IRQ_PRI8	8
#define NVIC_IRQ_PRI9	9
#define NVIC_IRQ_PRI10	10
#define NVIC_IRQ_PRI11	11
#define NVIC_IRQ_PRI12	12
#define NVIC_IRQ_PRI13	13
#define NVIC_IRQ_PRI14	14
#define NVIC_IRQ_PRI15	15



#include "stm32f767zi_gpio.h"
#include "stm32f767zi_spi.h"

#endif /* INC_STM32F767ZI_H_ */
