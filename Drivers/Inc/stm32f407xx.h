/*
 * stm32f407xx.h
 *
 *  Created on: Oct 4, 2026
 *      Author: rajat
 */

#ifndef STM32F407XX_H_
#define STM32F407XX_H_

#include <stddef.h>
#include <stdint.h>

#define __IO volatile

#define u8 		uint8_t
#define u16 	uint16_t
#define u32 	uint32_t


/*
 * ****************************************************Processor Specific Details****************************************************
 */

/*
 * Base address of the NVIC
 */
#define NVIC_BASE				0xE000E100UL

/*
 * Structural Definition of NVIC
 */
typedef struct {
	__IO u32 ISER[8];
	__IO u32 RESERVED[24];
	__IO u32 ICER[8];
	__IO u32 RESERVED1[24];
	__IO u32 ISPR[8];
	__IO u32 RESERVED2[24];
	__IO u32 ICPR[8];
	__IO u32 RESERVED3[24];
	__IO u32 IABR[8];
	__IO u32 RESERVED4[56];
	__IO u32 IPR[60];
	__IO u32 RESERVED5[644];
	__IO u32 STIR;
} NVIC_TypeDef;

#define NVIC	((NVIC_TypeDef *) NVIC_BASE)


/*
 * ****************************************************Memory & Bus Base Addresses****************************************************
 */

/*
 * Base addresses of FLASH and SRAM memories
 */
#define SRAM2_BASE   			0x2001C000UL
#define SRAM1_BASE   			0x20000000UL
#define ROM_BASE     			0x1FFF0000UL  	/* also known as system memory. */
#define FLASH_BASE   			0x08000000UL   	/* addresses cannot be signed */

/*
 * APBx and AHBx Bus Peripheral base address
 */
#define AHB3PERIPH_BASE			0xA0000000UL
#define AHB2PERIPH_BASE			0x50000000UL
#define AHB1PERIPH_BASE			0x40020000UL
#define APB2PERIPH_BASE			0x40010000UL
#define APB1PERIPH_BASE			0x40000000UL

/*
 * AHB3 Peripherals Base Addresses
 */
#define FSMC_CR_BASE 			AHB3PERIPH_BASE

/*
 * AHB2 Peripherals Base Addresses
 */
#define RNG 					(AHB2PERIPH_BASE + 0x60800UL)
#define HASH					(AHB2PERIPH_BASE + 0x60400UL)
#define CRYP					(AHB2PERIPH_BASE + 0x60000UL)
#define DCMI					(AHB2PERIPH_BASE + 0x50000UL)
#define USB_OTG_FS				(AHB2PERIPH_BASE + 0x00000UL)

/*
 * AHB1 Peripherals Base Addresses
 */
#define USB_OTG_HS				(AHB1PERIPH_BASE + 0x20000UL)
#define DMA2D					(AHB1PERIPH_BASE + 0xB000UL)
#define ETHERNET_MAC			(AHB1PERIPH_BASE + 0x8000UL)
#define DMA2					(AHB1PERIPH_BASE + 0x6400UL)
#define DMA1					(AHB1PERIPH_BASE + 0x6000UL)
#define BKPSRAM					(AHB1PERIPH_BASE + 0x4000UL)
#define FLASH_INTERFACE			(AHB1PERIPH_BASE + 0x3C00UL)
#define RCC_BASE				(AHB1PERIPH_BASE + 0x3800UL)
#define CRC_BASE				(AHB1PERIPH_BASE + 0x3000UL)
#define GPIOK_BASE				(AHB1PERIPH_BASE + 0x2800UL)
#define GPIOJ_BASE				(AHB1PERIPH_BASE + 0x2400UL)
#define GPIOI_BASE				(AHB1PERIPH_BASE + 0x2000UL)
#define GPIOH_BASE				(AHB1PERIPH_BASE + 0x1C00UL)
#define GPIOG_BASE 				(AHB1PERIPH_BASE + 0x1800UL)
#define GPIOF_BASE				(AHB1PERIPH_BASE + 0x1400UL)
#define GPIOE_BASE				(AHB1PERIPH_BASE + 0x1000UL)
#define GPIOD_BASE				(AHB1PERIPH_BASE + 0x0C00UL)
#define	GPIOC_BASE				(AHB1PERIPH_BASE + 0x0800UL)
#define GPIOB_BASE				(AHB1PERIPH_BASE + 0x0400UL)
#define GPIOA_BASE 				(AHB1PERIPH_BASE + 0x0000UL)

/*
 * APB2 Peripherals Base Addresses
 */
#define SPI6_BASE             	(APB2PERIPH_BASE + 0x5400UL)
#define SPI5_BASE             	(APB2PERIPH_BASE + 0x5000UL)
#define SAI1_BASE             	(APB2PERIPH_BASE + 0x5800UL)
#define LTDC_BASE             	(APB2PERIPH_BASE + 0x6800UL)
#define TIM11_BASE            	(APB2PERIPH_BASE + 0x4800UL)
#define TIM10_BASE            	(APB2PERIPH_BASE + 0x4400UL)
#define TIM9_BASE             	(APB2PERIPH_BASE + 0x4000UL)
#define EXTI_BASE             	(APB2PERIPH_BASE + 0x3C00UL)
#define SYSCFG_BASE           	(APB2PERIPH_BASE + 0x3800UL)
#define SPI4_BASE             	(APB2PERIPH_BASE + 0x3400UL)
#define SPI1_BASE             	(APB2PERIPH_BASE + 0x3000UL)
#define SDIO_BASE             	(APB2PERIPH_BASE + 0x2C00UL)
#define ADC_BASE              	(APB2PERIPH_BASE + 0x2000UL)
#define USART6_BASE           	(APB2PERIPH_BASE + 0x1400UL)
#define USART1_BASE           	(APB2PERIPH_BASE + 0x1000UL)
#define TIM8_BASE             	(APB2PERIPH_BASE + 0x0400UL)
#define TIM1_BASE             	(APB2PERIPH_BASE + 0x0000UL)

/*
 * APB1 Peripherals Base Addresses
 */
#define DAC_BASE             	(APB1PERIPH_BASE + 0x7400UL)
#define PWR_BASE             	(APB1PERIPH_BASE + 0x7000UL)
#define CAN2_BASE            	(APB1PERIPH_BASE + 0x6800UL)
#define CAN1_BASE            	(APB1PERIPH_BASE + 0x6400UL)
#define I2C3_BASE            	(APB1PERIPH_BASE + 0x5C00UL)
#define I2C2_BASE            	(APB1PERIPH_BASE + 0x5800UL)
#define I2C1_BASE            	(APB1PERIPH_BASE + 0x5400UL)
#define UART5_BASE           	(APB1PERIPH_BASE + 0x5000UL)
#define UART4_BASE           	(APB1PERIPH_BASE + 0x4C00UL)
#define USART3_BASE          	(APB1PERIPH_BASE + 0x4800UL)
#define USART2_BASE          	(APB1PERIPH_BASE + 0x4400UL)
#define I2S3EXT_BASE         	(APB1PERIPH_BASE + 0x4000UL)
#define SPI3_BASE            	(APB1PERIPH_BASE + 0x3C00UL)
#define SPI2_BASE            	(APB1PERIPH_BASE + 0x3800UL)
#define I2S2EXT_BASE         	(APB1PERIPH_BASE + 0x3400UL)
#define IWDG_BASE            	(APB1PERIPH_BASE + 0x3000UL)
#define WWDG_BASE            	(APB1PERIPH_BASE + 0x2C00UL)
#define RTC_BKP_BASE         	(APB1PERIPH_BASE + 0x2800UL)
#define TIM14_BASE           	(APB1PERIPH_BASE + 0x2000UL)
#define TIM13_BASE           	(APB1PERIPH_BASE + 0x1C00UL)
#define TIM12_BASE           	(APB1PERIPH_BASE + 0x1800UL)
#define TIM7_BASE            	(APB1PERIPH_BASE + 0x1400UL)
#define TIM6_BASE            	(APB1PERIPH_BASE + 0x1000UL)
#define TIM5_BASE            	(APB1PERIPH_BASE + 0x0C00UL)
#define TIM4_BASE            	(APB1PERIPH_BASE + 0x0800UL)
#define TIM3_BASE            	(APB1PERIPH_BASE + 0x0400UL)
#define TIM2_BASE            	(APB1PERIPH_BASE + 0x0000UL)


/*
 * ****************************************************Peripheral Register Definitions****************************************************
 */

/*
 * Structural definition of GPIOx (Because these are memory-mapped)
 */
typedef struct {
	__IO u32 MODER;
	__IO u32 OTYPER;
	__IO u32 OSPEEDR;
	__IO u32 PUPDR;
	__IO u32 IDR;
	__IO u32 ODR;
	__IO u32 BSRR;
	__IO u32 LCKR;
	__IO u32 AFR[2]; /* [0] --> AFRL, [1] ---> AFRH */
} GPIO_TypeDef;

/*
 * Reset & Clock Control registers structural definitions
 */
typedef struct {
	__IO u32 CR;
	__IO u32 PLLCFGR;
	__IO u32 CFGR;
	__IO u32 CIR;
	__IO u32 AHB1RSTR;
	__IO u32 AHB2RSTR;
	__IO u32 AHB3RSTR;
	__IO u32 RESERVED0;
	__IO u32 APB1RSTR;
	__IO u32 APB2RSTR;
	__IO u32 RESERVED1[2];
	__IO u32 AHB1ENR;
	__IO u32 AHB2ENR;
	__IO u32 AHB3ENR;
	__IO u32 RESERVED2;
	__IO u32 APB1ENR;
	__IO u32 APB2ENR;
	__IO u32 RESERVED3[2];
	__IO u32 AHB1LPENR;
	__IO u32 AHB2LPENR;
	__IO u32 AHB3LPENR;
	__IO u32 RESERVED4;
	__IO u32 APB1LPENR;
	__IO u32 APB2LPENR;
	__IO u32 RESERVED5[2];
	__IO u32 BDCR;
	__IO u32 CSR;
	__IO u32 RESERVED6[2];
	__IO u32 RCC_SSCGR;
	__IO u32 PLLI2SCFGR;
} RCC_TypeDef;

/*
 * EXTI registers structural definitions
 */
typedef struct {
	__IO u32 IMR;
	__IO u32 EMR;
	__IO u32 RTSR;
	__IO u32 FTSR;
	__IO u32 SWIER;
	__IO u32 PR;
} EXTI_TypeDef;

/*
 * SYSCFG registers structural definitions
 */
typedef struct {
	__IO u32 MEMRMP;
	__IO u32 PMC;
	__IO u32 EXTICR[4];
	__IO u32 RESERVED1;
	__IO u32 CMPCR;
} SYSCFG_TypeDef;

/*
 * Structural Definition of USARTx Peripheral
 */
typedef struct {
	__IO u32 SR;
	__IO u32 DR;
	__IO u32 BRR;
	__IO u32 CR[3];
	__IO u32 GTPR;
} USARTx_TypeDef;

/*
 * Structural Definition of SPIx Peripheral
 */
typedef struct {
	__IO u32 CR1;
	__IO u32 CR2;
	__IO u32 SR;
	__IO u32 DR;
	__IO u32 CRCPR;
	__IO u32 RXCRCR;
	__IO u32 TXCRCR;
	__IO u32 I2SCFGR;
	__IO u32 I2SPR;
} SPIx_TypeDef;

/*
 * Structural Definition of I2Cx Peripheral
 */
typedef struct {
	__IO u32 CR1;
	__IO u32 CR2;
	__IO u32 OAR1;
	__IO u32 OAR2;
	__IO u32 DR;
	__IO u32 SR1;
	__IO u32 SR2;
	__IO u32 CCR;
	__IO u32 TRISE;
	__IO u32 FLTR;
} I2Cx_TypeDef;


/*
 * ****************************************************Peripheral Pointer Definitions****************************************************
 */

#define GPIOA  	((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB  	((GPIO_TypeDef *) GPIOB_BASE)
#define GPIOC  	((GPIO_TypeDef *) GPIOC_BASE)
#define GPIOD  	((GPIO_TypeDef *) GPIOD_BASE)
#define GPIOE  	((GPIO_TypeDef *) GPIOE_BASE)

#define RCC 	((RCC_TypeDef *) RCC_BASE)
#define EXTI	((EXTI_TypeDef *) EXTI_BASE)
#define SYSCFG	((SYSCFG_TypeDef *) SYSCFG_BASE)

#define USART1	((USARTx_TypeDef *) USART1_BASE)
#define USART2	((USARTx_TypeDef *) USART2_BASE)
#define USART3	((USARTx_TypeDef *) USART3_BASE)
#define UART4	((USARTx_TypeDef *) UART4_BASE)
#define UART5	((USARTx_TypeDef *) UART5_BASE)
#define USART6	((USARTx_TypeDef *) USART6_BASE)

#define SPI1	((SPIx_TypeDef *) SPI1_BASE)
#define SPI2	((SPIx_TypeDef *) SPI2_BASE)
#define SPI3	((SPIx_TypeDef *) SPI3_BASE)
#define SPI4	((SPIx_TypeDef *) SPI4_BASE)
#define SPI5	((SPIx_TypeDef *) SPI5_BASE)
#define SPI6	((SPIx_TypeDef *) SPI6_BASE)

#define I2C1	((I2Cx_TypeDef *) I2C1_BASE)
#define I2C2	((I2Cx_TypeDef *) I2C2_BASE)
#define I2C3	((I2Cx_TypeDef *) I2C3_BASE)


/*
 * *********************************************************Clock Enable Macros*********************************************************
 */

/*
 * Clock Enable Macros for GPIOx Peripherals
 */
#define GPIOA_CLK_EN()			(RCC->AHB1ENR |= (1 << 0))
#define GPIOB_CLK_EN()			(RCC->AHB1ENR |= (1 << 1))
#define GPIOC_CLK_EN()			(RCC->AHB1ENR |= (1 << 2))
#define GPIOD_CLK_EN()			(RCC->AHB1ENR |= (1 << 3))
#define GPIOE_CLK_EN()			(RCC->AHB1ENR |= (1 << 4))

/*
 * Clock Enable Macros for I2Cx Peripherals
 */
#define I2C1_CLK_EN() 			(RCC->APB1ENR |= (1 << 21))
#define I2C2_CLK_EN() 			(RCC->APB1ENR |= (1 << 22))
#define I2C3_CLK_EN() 			(RCC->APB1ENR |= (1 << 23))

/*
 * Clock Enable Macros for SPIx Peripherals
 */
#define SPI1_CLK_EN()			(RCC->APB2ENR |= (1 << 12))
#define SPI2_CLK_EN()			(RCC->APB1ENR |= (1 << 14))
#define SPI3_CLK_EN()			(RCC->APB1ENR |= (1 << 15))

/*
 * Clock Enable Macros for USARTx & UARTx Peripherals
 */
#define USART1_CLK_EN()			(RCC->APB2ENR |= (1 << 4))
#define USART2_CLK_EN()			(RCC->APB1ENR |= (1 << 17))
#define USART3_CLK_EN()			(RCC->APB1ENR |= (1 << 18))
#define UART4_CLK_EN()			(RCC->APB1ENR |= (1 << 19))
#define UART5_CLK_EN()			(RCC->APB1ENR |= (1 << 20))
#define USART6_CLK_EN()			(RCC->APB2ENR |= (1 << 5))

/*
 * Clock Enable Macros for SYSCFG peripherals
 */
#define SYSCFG_CLK_EN()			(RCC->APB2ENR |= (1 << 14))


/*
 * *********************************************************Clock Disable Macros*********************************************************
 */

/*
 * Clock Disable Macros for GPIOx peripherals
 */
#define GPIOA_CLK_DI()  		(RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_CLK_DI()  		(RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_CLK_DI()  		(RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_CLK_DI()  		(RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_CLK_DI()  		(RCC->AHB1ENR &= ~(1 << 4))

/*
 * Clock Disable Macros for I2Cx peripherals
 */
#define I2C1_CLK_DI() 			(RCC->APB1ENR &= ~(1 << 21))
#define I2C2_CLK_DI() 			(RCC->APB1ENR &= ~(1 << 22))
#define I2C3_CLK_DI() 			(RCC->APB1ENR &= ~(1 << 23))

/*
 * Clock Disable Macros for SPIx peripherals
 */
#define SPI1_CLK_DI()			(RCC->APB2ENR &= ~(1 << 12))
#define SPI2_CLK_DI()			(RCC->APB1ENR &= ~(1 << 14))
#define SPI3_CLK_DI()			(RCC->APB1ENR &= ~(1 << 15))

/*
 * Clock Disable Macros for USARTx & UARTx peripherals
 */
#define USART1_CLK_DI()			(RCC->APB2ENR &= ~(1 << 4))
#define USART2_CLK_DI()			(RCC->APB1ENR &= ~(1 << 17))
#define USART3_CLK_DI()			(RCC->APB1ENR &= ~(1 << 18))
#define UART4_CLK_DI()			(RCC->APB1ENR &= ~(1 << 19))
#define UART5_CLK_DI()			(RCC->APB1ENR &= ~(1 << 20))
#define USART6_CLK_DI()			(RCC->APB2ENR &= ~(1 << 5))

/*
 * Clock Disable Macros for SYSCFGx peripherals
 */
#define SYSCFG_CLK_DI()			(RCC->APB2ENR &= ~(1 << 14))


/*
 * *******************************************************Peripheral Reset Macros*******************************************************
 */

/*
 * GPIOx Reset macros
 */
#define GPIOA_RST()				do { (RCC->AHB1RSTR |= (1 << 0)); (RCC->AHB1RSTR &= ~(1 << 0));	} while(0)    // sending a high to low signal to reset
#define GPIOB_RST()				do { (RCC->AHB1RSTR |= (1 << 1)); (RCC->AHB1RSTR &= ~(1 << 1)); } while(0)
#define GPIOC_RST()				do { (RCC->AHB1RSTR |= (1 << 2)); (RCC->AHB1RSTR &= ~(1 << 2)); } while(0)
#define GPIOD_RST()				do { (RCC->AHB1RSTR |= (1 << 3)); (RCC->AHB1RSTR &= ~(1 << 3)); } while(0)
#define GPIOE_RST()				do { (RCC->AHB1RSTR |= (1 << 4)); (RCC->AHB1RSTR &= ~(1 << 4)); } while(0)

/*
 * USARTx Reset Macros
 */
#define USART1_RST()			do { (RCC->APB2RSTR |= (1 << 4)); (RCC->APB2RSTR &= ~(1 << 4));   	} while(0)
#define USART2_RST()			do { (RCC->APB1RSTR |= (1 << 17)); (RCC->APB1RSTR &= ~(1 << 17)); 	} while(0)
#define USART3_RST()			do { (RCC->APB1RSTR |= (1 << 18)); (RCC->APB1RSTR &= ~(1 << 18)); 	} while(0)
#define UART4_RST()				do { (RCC->APB1RSTR |= (1 << 19)); (RCC->APB1RSTR &= ~(1 << 19)); 	} while(0)
#define UART5_RST()				do { (RCC->APB1RSTR |= (1 << 20)); (RCC->APB1RSTR &= ~(1 << 20)); 	} while(0)
#define USART6_RST()			do { (RCC->APB2RSTR |= (1 << 5)); (RCC->APB2RSTR &= ~(1 << 5)); 	} while(0)

/*
 * SPIx Reset Macros
 */
#define SPI1_RST()				do { (RCC->APB2RSTR |= (1 << 12)); (RCC->APB2RSTR &= ~(1 << 12)); } while(0)
#define SPI2_RST()				do { (RCC->APB1RSTR |= (1 << 14)); (RCC->APB1RSTR &= ~(1 << 14)); } while(0)
#define SPI3_RST()				do { (RCC->APB1RSTR |= (1 << 15)); (RCC->APB1RSTR &= ~(1 << 15)); } while(0)

/*
 * I2C Reset Macros
 */
#define I2C1_RST()				do { (RCC->APB1RSTR |= (1 << 21)); (RCC->APB1RSTR &= ~(1 << 21)); } while(0)
#define I2C2_RST()				do { (RCC->APB1RSTR |= (1 << 22)); (RCC->APB1RSTR &= ~(1 << 22)); } while(0)
#define I2C3_RST()				do { (RCC->APB1RSTR |= (1 << 23)); (RCC->APB1RSTR &= ~(1 << 23)); } while(0)


/*
 * ****************************************************Generic & Helper Macros****************************************************
 */

/*
 * Some generic Macros
 */
#define ENABLE 					1
#define DISABLE					0
#define SET 					ENABLE
#define CLEAR					DISABLE
#define HIGH					ENABLE
#define LOW						DISABLE

/*
 * Return port code for the given GPIOx base address
 */
#define GPIO_BASEADDR_TO_CODE(x)		((x == GPIOA) ? 0 : \
										 (x == GPIOB) ? 1 : \
										 (x == GPIOC) ? 2 : \
										 (x == GPIOD) ? 3 : \
										 (x == GPIOE) ? 4 : 0)


/*
 * ****************************************************IRQ Numbers & NVIC Priorities****************************************************
 */

/*
 * EXTI IRQ numbers
 */
#define IRQ_NO_EXTI0			6
#define IRQ_NO_EXTI1			7
#define IRQ_NO_EXTI2			8
#define IRQ_NO_EXTI3			9
#define IRQ_NO_EXTI4			10
#define IRQ_NO_EXTI9_5			23
#define IRQ_NO_EXTI15_10		40

/*
 * SPI IRQ Numbers
 */
#define IRQ_NO_SPI1				35
#define IRQ_NO_SPI2				36
#define IRQ_NO_SPI3				51

/*
 * USART IRQ Numbers
 */
#define IRQ_NO_USART1			37
#define IRQ_NO_USART2			38
#define IRQ_NO_USART3			39
#define IRQ_NO_UART4			52
#define IRQ_NO_UART5			53
#define IRQ_NO_USART6			71

/*
 * I2C IRQ Numbers
 */
#define	IRQ_NO_I2C1_EV			31
#define	IRQ_NO_I2C1_ER			32
#define	IRQ_NO_I2C2_EV			33
#define	IRQ_NO_I2C2_ER			34
#define	IRQ_NO_I2C3_EV			72
#define	IRQ_NO_I2C3_ER			73

/*
 * IRQ Priorities
 */
#define NVIC_IRQ_PRI_0 			0
#define NVIC_IRQ_PRI_1 			1
#define NVIC_IRQ_PRI_2 			2
#define NVIC_IRQ_PRI_3 			3
#define NVIC_IRQ_PRI_4 			4
#define NVIC_IRQ_PRI_5 			5
#define NVIC_IRQ_PRI_6 			6
#define NVIC_IRQ_PRI_7 			7
#define NVIC_IRQ_PRI_8 			8
#define NVIC_IRQ_PRI_9 			9
#define NVIC_IRQ_PRI_10 		10
#define NVIC_IRQ_PRI_11			11
#define NVIC_IRQ_PRI_12			12
#define NVIC_IRQ_PRI_13			13
#define NVIC_IRQ_PRI_14			14
#define NVIC_IRQ_PRI_15			15


/*
 * ********************************************Bit Position Definitions of USART Peripheral********************************************
 */

/*
 * Bit position definitions USART_SR
 */
#define USART_SR_PE				0
#define USART_SR_FE				1
#define USART_SR_NF				2
#define USART_SR_ORE			3
#define USART_SR_IDLE			4
#define USART_SR_RXNE			5
#define USART_SR_TC				6
#define USART_SR_TXE			7
#define USART_SR_LBD			8
#define USART_SR_CTS			9

/*
 * Bit position definitions USART_CR1
 */
#define USART_CR1_SBK			0
#define USART_CR1_RWU			1
#define USART_CR1_RE			2
#define USART_CR1_TE			3
#define USART_CR1_IDLEIE		4
#define USART_CR1_RXNEIE		5
#define USART_CR1_TCIE			6
#define USART_CR1_TXEIE			7
#define USART_CR1_PEIE			8
#define USART_CR1_PS			9
#define USART_CR1_PCE			10
#define USART_CR1_WAKE			11
#define USART_CR1_M				12
#define USART_CR1_UE			13
#define USART_CR1_OVER8			15

/*
 * Bit position definitions USART_CR2
 */
#define USART_CR2_ADD			0
#define USART_CR2_LBDL			5
#define USART_CR2_LBDIE			6
#define USART_CR2_LBCL			8
#define USART_CR2_CPHA			9
#define USART_CR2_CPOL			10
#define USART_CR2_CLKEN			11
#define USART_CR2_STOP			12
#define USART_CR2_LINEN			14

/*
 * Bit position definitions USART_CR3
 */
#define USART_CR3_EIE			0
#define USART_CR3_IREN			1
#define USART_CR3_IRLP			2
#define USART_CR3_HDSEL			3
#define USART_CR3_NACK			4
#define USART_CR3_SCEN			5
#define USART_CR3_DMAR			6
#define USART_CR3_DMAT			7
#define USART_CR3_RTSE			8
#define USART_CR3_CTSE			9
#define USART_CR3_CTSIE			10
#define USART_CR3_ONEBIT		11


/*
 * *********************************************Bit Position Definitions of SPI Peripheral*********************************************
 */

/*
 * Bit position definitions SPI_SR
 */
#define SPI_SR_RXNE				0
#define SPI_SR_TXE				1
#define SPI_SR_CHSIDE			2
#define SPI_SR_UDR				3
#define SPI_SR_CRCERR			4
#define SPI_SR_MODF				5
#define SPI_SR_OVR				6
#define SPI_SR_BSY				7
#define SPI_SR_FRE				8

/*
 * Bit position definitions SPI_CR1
 */
#define SPI_CR1_CPHA			0
#define SPI_CR1_CPOL			1
#define SPI_CR1_MSTR			2
#define SPI_CR1_BR				3
#define SPI_CR1_SPE				6
#define SPI_CR1_LSBFIRST		7
#define SPI_CR1_SSI				8
#define SPI_CR1_SSM				9
#define SPI_CR1_RXONLY			10
#define SPI_CR1_DFF				11
#define SPI_CR1_CRCNEXT			12
#define SPI_CR1_CRCEN			13
#define SPI_CR1_BIDIOE			14
#define SPI_CR1_BIDIMODE		15

/*
 * Bit position definitions SPI_CR2
 */
#define SPI_CR2_RXDMAEN			0
#define SPI_CR2_TXDMAEN			1
#define SPI_CR2_SSOE			2
#define SPI_CR2_FRF				4
#define SPI_CR2_ERRIE			5
#define SPI_CR2_RXNEIE			6
#define SPI_CR2_TXEIE			7


/*
 * *********************************************Bit Position Definitions of I2C Peripheral*********************************************
 */

/*
 * Bit position definitions I2C_CR1
 */
#define I2C_CR1_PE				0
#define I2C_CR1_SMBUS			1
#define I2C_CR1_SMBTYPE			3
#define I2C_CR1_ENARP			4
#define I2C_CR1_ENPEC			5
#define I2C_CR1_ENGC			6
#define I2C_CR1_NOSTRETCH		7
#define I2C_CR1_START			8
#define I2C_CR1_STOP			9
#define I2C_CR1_ACK				10
#define I2C_CR1_POS				11
#define I2C_CR1_PEC				12
#define I2C_CR1_ALERT			13
#define I2C_CR1_SWRST			15

/*
 * Bit position definitions I2C_CR2
 */
#define I2C_CR2_FREQ			0
#define I2C_CR2_ITERREN			8
#define I2C_CR2_ITEVTEN			9
#define I2C_CR2_ITBUFEN			10
#define I2C_CR2_DMAEN			11
#define I2C_CR2_LAST			12

/*
 * Bit position definitions I2C_SR1
 */
#define I2C_SR1_SB				0
#define I2C_SR1_ADDR			1
#define I2C_SR1_BTF				2
#define I2C_SR1_ADD10			3
#define I2C_SR1_STOPF			4
#define I2C_SR1_RXNE			6
#define I2C_SR1_TXE				7
#define I2C_SR1_BERR			8
#define I2C_SR1_ARLO			9
#define I2C_SR1_AF				10
#define I2C_SR1_OVR				11
#define I2C_SR1_PECERR			12
#define I2C_SR1_TIMEOUT			14
#define I2C_SR1_SMBALERT		15

/*
 * Bit position definitions I2C_SR2
 */
#define I2C_SR2_MSL				0
#define I2C_SR2_BUSY			1
#define I2C_SR2_TRA				2
#define I2C_SR2_GENCALL			4
#define I2C_SR2_SMBDEFAULT		5
#define I2C_SR2_SMBHOST			6
#define I2C_SR2_DUALF			7
#define I2C_SR2_PEC				8


#endif /* STM32F407XX_H_ */
