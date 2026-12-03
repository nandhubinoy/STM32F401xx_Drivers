/*
 * stm32f401xx.h
 * Device header file for STM32F401RE MCU
 *
 *  Created on: 10-Jun-2026
 *      Author: Nandhu
 */

#ifndef INC_STM32F401XX_H_
#define INC_STM32F401XX_H_

#include <stdint.h>
#define __vol volatile

/* MEMORY BASE ADDR */
/* *******************+++++++++
 * STM32F401RE Specifications
 * Base address of Flash (512 Kb), ROM, SRAM (96 Kb)
 */
#define FLASH_BASEADDR				0x08000000U // where Application programs are flashed
#define ROM_BASEADDR				0x1FFF0000U	//SYSTEM MEMORY, where Embedded Bootloader sits
#define SRAM_BASEADDR				0x20000000U	// where Temporary data & variables are stored

/* PERIPHERAL BUS BASE ADDR */
/*****************************
 * Bus Domain Base Addresses
 */
#define PERIPH_BASEADDR				0x40000000U
#define APB1_BASEADDR				(PERIPH_BASEADDR)	//0x40000000U
#define APB2_BASEADDR				0x40010000U
#define AHB1_BASEADDR				0x40020000U
#define AHB2_BASEADDR				0x50000000U

/* APB1 PERIPHERAL BASE ADDR
 * Base Addresses of peripherals that are hanging on APB1 Bus
 */
#define TIM2_BASEADDR				(APB1_BASEADDR + 0x0000)
#define TIM3_BASEADDR				(APB1_BASEADDR + 0x0400)
#define TIM4_BASEADDR				(APB1_BASEADDR + 0x0800)
#define TIM5_BASEADDR				(APB1_BASEADDR + 0x0C00)
#define RTC_BKP_REG_BASEADDR		(APB1_BASEADDR + 0x2800)
#define WWDG_BASEADDR				(APB1_BASEADDR + 0x2C00)
#define IWDG_BASEADDR				(APB1_BASEADDR + 0x3000)
#define I2S2ext_BASEADDR			(APB1_BASEADDR + 0x3400)
#define SPI2_I2S2_BASEADDR			(APB1_BASEADDR + 0x3800)
#define SPI3_I2S3_BASEADDR			(APB1_BASEADDR + 0x3C00)
#define I2S3ext_BASEADDR			(APB1_BASEADDR + 0x4000)
#define USART2_BASEADDR				(APB1_BASEADDR + 0X4400)
#define I2C1_BASEADDR				(APB1_BASEADDR + 0X5400)
#define I2C2_BASEADDR				(APB1_BASEADDR + 0X5800)
#define I2C3_BASEADDR				(APB1_BASEADDR + 0X5C00)
#define PWR_BASEADDR				(APB1_BASEADDR + 0X7000)

/* APB2 PERIPHERAL BASE ADDR
 * Base Addresses of peripherals that are hanging on APB2 Bus
 */
#define TIM1_BASEADDR 				(APB2_BASEADDR + 0x0000)
#define TIM8_BASEADDR 				(APB2_BASEADDR + 0x0400)
#define USART1_BASEADDR 			(APB2_BASEADDR + 0x1000)
#define USART6_BASEADDR 			(APB2_BASEADDR + 0x1400)
#define ADC1_BASEADDR 				(APB2_BASEADDR + 0x2000)
#define SDIO_BASEADDR 				(APB2_BASEADDR + 0x2C00)
#define SPI1_BASEADDR 				(APB2_BASEADDR + 0x3000)
#define SPI4_I2S4_BASEADDR 			(APB2_BASEADDR + 0x3400)
#define SYSCFG_BASEADDR 			(APB2_BASEADDR + 0x3800)
#define EXTI_BASEADDR 				(APB2_BASEADDR + 0x3C00)
#define TIM9_BASEADDR 				(APB2_BASEADDR + 0x4000)
#define TIM10_BASEADDR 				(APB2_BASEADDR + 0x4400)
#define TIM11_BASEADDR 				(APB2_BASEADDR + 0x4800)

/* AHB1 PERIPHERAL BASE ADDR
 * Base Addresses of peripherals that are hanging on AHB1 Bus
 */
#define GPIOA_BASEADDR				(AHB1_BASEADDR + 0x0000)
#define GPIOB_BASEADDR				(AHB1_BASEADDR + 0x0400)
#define GPIOC_BASEADDR				(AHB1_BASEADDR + 0x0800)
#define GPIOD_BASEADDR				(AHB1_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR				(AHB1_BASEADDR + 0x1000)
#define GPIOH_BASEADDR				(AHB1_BASEADDR + 0x1C00)
#define CRC_BASEADDR				(AHB1_BASEADDR + 0x3000)
#define RCC_BASEADDR				(AHB1_BASEADDR + 0x3800)
#define FLASH_INTERFACEREG_BASEADDR	(AHB1_BASEADDR + 0x3C00)
#define DMA1_BASEADDR				(AHB1_BASEADDR + 0x6000)
#define DMA2_BASEADDR				(AHB1_BASEADDR + 0x6400)

/* AHB2 PERIPHERAL BASE ADDR
 * Base Addresses of peripherals that are hanging on AHB2 Bus
 */
#define USB_OTG_BASEADDR			(AHB2_BASEADDR + 0x0000)

/*
 * Peripheral register definition structure for RCC
 */
typedef struct
{
	__vol uint32_t CR;
	__vol uint32_t PLLCFGR;
	__vol uint32_t CFGR;
	__vol uint32_t CIR;
	__vol uint32_t AHB1RSTR;
	__vol uint32_t AHB2RSTR;
		  uint32_t Reserved0[2];
	__vol uint32_t APB1RSTR;
	__vol uint32_t APB2RSTR;
		  uint32_t Reserved1[2];
    __vol uint32_t AHB1ENR;
    __vol uint32_t AHB2ENR;
	  	  uint32_t Reserved2[2];
	__vol uint32_t APB1ENR;
    __vol uint32_t APB2ENR;
    	  uint32_t Reserved3[2];
    __vol uint32_t AHB1LPENR;
    __vol uint32_t AHB2LPENR;
    	  uint32_t Reserved4[2];
    __vol uint32_t APB1LPENR;
    __vol uint32_t APB2LPENR;
    	  uint32_t Reserved5[2];
    __vol uint32_t BDCR;
    __vol uint32_t CSR;
    	  uint32_t Reserved6[2];
    __vol uint32_t SSCGR;
    __vol uint32_t PLLI2SCFGR;
    	  uint32_t Reserved7;
    __vol uint32_t DCKCFGR;
}RCC_RegDef_t;

/*
 * Peripheral register definition structure for GPIO
 */
typedef struct
{
	__vol uint32_t MODER;
	__vol uint32_t OTYPER;
	__vol uint32_t OSPEEDR;
	__vol uint32_t PUPDR;
	__vol uint32_t IDR;
	__vol uint32_t ODR;
	__vol uint32_t BSRR;
	__vol uint32_t LCKR;
	__vol uint32_t AFR[2];	/*!< Alternate function registers,
                                 AFR[0] = AFRL (Offset: 0x20)
                                 AFR[1] = AFRH (Offset: 0x24) */
}GPIO_RegDef_t;

/*
 * Peripheral register definition structure for SPI
 */
typedef struct
{							// Offset (uint32_t = 0x04)
	__vol uint32_t CR1;		// 0x00
	__vol uint32_t Reserved0;
	__vol uint32_t SR;		// 0x08
	__vol uint32_t DR;		// 0x0C
	__vol uint32_t CRCPR;	// 0x10
	__vol uint32_t RXCRCR;
	__vol uint32_t TXCRCR;
	__vol uint32_t I2SCFGR;
	__vol uint32_t I2SPR;
}SPI_RegDef_t;

/*
 * Peripheral register definition structure for I2C
 */
typedef struct
{
	__vol uint32_t CR1;
	__vol uint32_t CR2;
	__vol uint32_t OAR1;
	__vol uint32_t OAR2;
	__vol uint32_t DR;
	__vol uint32_t SR1;
	__vol uint32_t SR2;
	__vol uint32_t CCR;
	__vol uint32_t TRISE;
	__vol uint32_t FLTR;
}I2C_RegDef_t;
/*
 * Peripheral register definition structure for UART
 */
typedef struct
{
	__vol uint32_t SR;
	__vol uint32_t DR;
	__vol uint32_t BRR;
	__vol uint32_t CR1;
	__vol uint32_t CR2;
	__vol uint32_t CR3;
	__vol uint32_t GTPR;
}USART_RegDef_t;

/****************************************************************************************
 * Create pointers to each peripheral by casting the base addresses to the structure type
 * By typecasting the base address to our structure pointer,
 * we can access registers like structure members.
 *
 ****************************************************************************************/
#define RCC 		((RCC_RegDef_t*)RCC_BASEADDR)

#define GPIOA		((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB		((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC		((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD		((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE		((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOH		((GPIO_RegDef_t*)GPIOH_BASEADDR)

#define SPI1		((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2		((SPI_RegDef_t*)SPI2_I2S2_BASEADDR)
#define SPI3		((SPI_RegDef_t*)SPI3_I2S3_BASEADDR)
#define SPI4		((SPI_RegDef_t*)SPI4_I2S4_BASEADDR)

#define I2C1 		((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2		((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3 		((I2C_RegDef_t*)I2C3_BASEADDR)

#define USART1		((USART_RegDef_t*)USART1_BASEADDR)
#define USART2 		((USART_RegDef_t*)USART2_BASEADDR)
#define USART6		((USART_RegDef_t*)USART6_BASEADDR)

/*************************************************************
 * To save power all peripheral clocks are disabled by DEFAULT
 * CLOCK ENABLE MACROS
 *************************************************************/
/*
 * Clock Enable Macros for GPIOx
 * GPIOx clocks are on AHB1 bus
 */
#define GPIOA_PCLK_EN() (RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN() (RCC->AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN() (RCC->AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN() (RCC->AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN() (RCC->AHB1ENR |= (1 << 4))
#define GPIOH_PCLK_EN() (RCC->AHB1ENR |= (1 << 7))

/*
 * Clock Enable Macros for SPIx
 * SPI1/4 are on APB2 bus
 * SPI2/3 are on APB1 bus
 */
#define SPI1_PCLK_EN()	(RCC->APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN()	(RCC->APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN()	(RCC->APB1ENR |= (1 << 15))
#define SPI4_PCLK_EN()	(RCC->APB2ENR |= (1 << 13))

/*
 * Clock Enable Macros for I2Cx
 * I2C1/2/3 are on APB1 bus
 */
#define I2C1_PCLK_EN() (RCC->APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN() (RCC->APB1ENR |= (1 << 22))
#define I2C3_PCLK_EN() (RCC->APB1ENR |= (1 << 23))

/*
 * Clock Enable Macros for USARTx
 * USART1/6 are on APB2 bus
 * USART2 on APB1 bus
 */
#define USART1_PCLK_EN() (RCC->APB2ENR |= (1 << 4))
#define USART6_PCLK_EN() (RCC->APB2ENR |= (1 << 5))
#define USART2_PCLK_EN() (RCC->APB1ENR |= (1 << 17))

/*************************************************************
 * To save power all peripheral clocks are disabled by DEFAULT
 * CLOCK DISABLE MACROS
 *************************************************************/
/*
 * Clock Disable Macros for GPIOx
 * GPIOx clocks are on AHB1 bus
 */
#define GPIOA_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 4))
#define GPIOH_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 7))

/*
 * Clock Disable Macros for SPIx
 * SPI1/4 are on APB2 bus
 * SPI2/3 are on APB1 bus
 */
#define SPI1_PCLK_DIS()	(RCC->APB2ENR &= ~(1 << 12))
#define SPI2_PCLK_DIS()	(RCC->APB1ENR &= ~(1 << 14))
#define SPI3_PCLK_DIS()	(RCC->APB1ENR &= ~(1 << 15))
#define SPI4_PCLK_DIS()	(RCC->APB2ENR &= ~(1 << 13))

/*
 * Clock Disable Macros for I2Cx
 * I2C1/2/3 are on APB1 bus
 */
#define I2C1_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 22))
#define I2C3_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 23))

/*
 * Clock Disable Macros for USARTx
 * I2C1/6 are on APB2 bus
 */
#define USART1_PCLK_DIS() (RCC->APB2ENR &= ~(1 << 4))
#define USART6_PCLK_DIS() (RCC->APB2ENR &= ~(1 << 5))
#define USART2_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 17))
/*
 *  General Purpose MACROS
 */
#define ENABLE				1
#define DISABLE				0
#define SET					ENABLE
#define RESET				DISABLE

/******************************* Bit Position Definitions of SPI **********************************/
// Bit position definition SPI_CR1

#define SPI_CR1_CPHA						0
#define SPI_CR1_CPOL						1
#define SPI_CR1_MSTR						2
#define SPI_CR1_BR							3
#define SPI_CR1_SPE							6
#define SPI_CR1_LSBFIRST					7
#define SPI_CR1_SSI							8
#define SPI_CR1_SSM							9
#define SPI_CR1_RXONLY						10
#define SPI_CR1_DFF							11
#define SPI_CR1_CRCNEXT						12
#define SPI_CR1_CRCEN						13
#define SPI_CR1_BIDIOE						14
#define SPI_CR1_BIDIMODE					15

// Bit position definition SPI_CR2

#define SPI_CR2_RXDMAEN						0
#define SPI_CR2_TXDMAEN 					1
#define SPI_CR2_SSOE 						2
#define SPI_CR2_FRF							4
#define SPI_CR2_ERRIE						5
#define SPI_CR2_RXNEIE						6
#define SPI_CR2_TXEIE						7

// Bit position definition SPI_SR

#define SPI_SR_RXNE							0
#define SPI_SR_TXE							1
#define SPI_SR_CHSIDE 						2
#define SPI_SR_UDR 							3
#define SPI_SR_CRCERR						4
#define SPI_SR_MODF							5
#define SPI_SR_OVR							6
#define SPI_SR_BSY 							7
#define SPI_SR_FRE							8


/******************************* Bit Position Definitions of USART **********************************/
/*
 * @brief position definitions USART_CR1
 */
#define USART_CR1_SBK                       0
#define USART_CR1_RWU                       1
#define USART_CR1_RE                        2
#define USART_CR1_TE                        3
#define USART_CR1_IDLEIE                    4
#define USART_CR1_RXNEIE                    5
#define USART_CR1_TCIE                      6
#define USART_CR1_TXEIE                     7
#define USART_CR1_PEIE                      8
#define USART_CR1_PS                        9
#define USART_CR1_PCE                       10
#define USART_CR1_WAKE                      11
#define USART_CR1_M                         12
#define USART_CR1_UE                        13
#define USART_CR1_OVER8                     15

/*
 * @brief Bit position definitions USART_CR2
 */
#define USART_CR2_ADD                       0
#define USART_CR2_LBDL                      5
#define USART_CR2_LBDIE                     6
#define USART_CR2_LBCL                      8
#define USART_CR2_CPHA                      9
#define USART_CR2_CPOL                      10
#define USART_CR2_CLKEN                     11
#define USART_CR2_STOP                      12
#define USART_CR2_LINEN                     14

/*
 * @brief Bit position definitions USART_CR3
 */
#define USART_CR3_EIE                       0
#define USART_CR3_IREN                      1
#define USART_CR3_IRLP                      2
#define USART_CR3_HDSEL                     3
#define USART_CR3_NACK                      4
#define USART_CR3_SCEN                      5
#define USART_CR3_DMAR                      6
#define USART_CR3_DMAT                      7
#define USART_CR3_RTSE                      8
#define USART_CR3_CTSE                      9
#define USART_CR3_CTSIE                     10
#define USART_CR3_ONEBIT                    11

/*
 * @brief Bit position definitions USART_SR
 */
#define USART_SR_PE                         0
#define USART_SR_FE                         1
#define USART_SR_NE                         2
#define USART_SR_ORE                        3
#define USART_SR_IDLE                       4
#define USART_SR_RXNE                       5
#define USART_SR_TC                         6
#define USART_SR_TXE                        7
#define USART_SR_LBD                        8
#define USART_SR_CTS                        9


/******************************* Bit Position Definitions of I2C **********************************/
/*
 * Bit position definitions I2C_CR1
 */
#define I2C_CR1_PE                          0
#define I2C_CR1_SMBUS                       1
#define I2C_CR1_SMBTYPE                     3
#define I2C_CR1_ENARP                       4
#define I2C_CR1_ENPEC                       5
#define I2C_CR1_ENGC                        6
#define I2C_CR1_NOSTRETCH                   7
#define I2C_CR1_START                       8
#define I2C_CR1_STOP                        9
#define I2C_CR1_ACK                         10
#define I2C_CR1_POS                         11
#define I2C_CR1_PEC                         12
#define I2C_CR1_ALERT                       13
#define I2C_CR1_SWRST                       15

/*
 * Bit position definitions I2C_CR2
 */
#define I2C_CR2_FREQ                        0
#define I2C_CR2_ITERREN                     8
#define I2C_CR2_ITEVTEN                     9
#define I2C_CR2_ITBUFEN                     10
#define I2C_CR2_DMAEN                       11
#define I2C_CR2_LAST                        12

/*
 * Bit position definitions I2C_OAR1
 */
#define I2C_OAR1_ADD0                       0
#define I2C_OAR1_ADD71                      1
#define I2C_OAR1_ADD98                      8
#define I2C_OAR1_ADDMODE                    15

/*
 * Bit position definitions I2C_SR1
 */
#define I2C_SR1_SB                          0
#define I2C_SR1_ADDR                        1
#define I2C_SR1_BTF                         2
#define I2C_SR1_ADD10                       3
#define I2C_SR1_STOPF                       4
#define I2C_SR1_RXNE                        6
#define I2C_SR1_TXE                         7
#define I2C_SR1_BERR                        8
#define I2C_SR1_ARLO                        9
#define I2C_SR1_AF                          10
#define I2C_SR1_OVR                         11
#define I2C_SR1_PECERR                      12
#define I2C_SR1_TIMEOUT                     14
#define I2C_SR1_SMBALERT                    15

/*
 * Bit position definitions I2C_SR2
 */
#define I2C_SR2_MSL                         0
#define I2C_SR2_BUSY                        1
#define I2C_SR2_TRA                         2
#define I2C_SR2_GENCALL                     4
#define I2C_SR2_SMBDEFAULT                  5
#define I2C_SR2_SMBHOST                     6
#define I2C_SR2_DUALF                       7

/*
 * Bit position definitions I2C_CCR
 */
#define I2C_CCR_CCR                         0
#define I2C_CCR_DUTY                        14
#define I2C_CCR_FS                          15

#include "stm32f401xx_gpio.h"
#include "stm32f401xx_rcc.h"
#include "stm32f401xx_usart.h"
#include "stm32f401xx_spi.h"
#include "stm32f401xx_i2c.h"

#endif /* INC_STM32F401XX_H_ */
