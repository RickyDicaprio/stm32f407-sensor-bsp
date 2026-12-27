/*
 * gpio_driver.c
 *
 *  Created on: Oct 5, 2026
 *      Author: rajat
 */

#include "gpio_driver.h"

/*
 * ****************************************************Peripheral Clock Control****************************************************
 */

void GPIO_PeriClockControl(GPIO_TypeDef *pGPIOx, u8 EnorDi) {
    if (EnorDi == ENABLE) {
        if (pGPIOx == GPIOA) {
            GPIOA_CLK_EN();
        } else if (pGPIOx == GPIOB) {
            GPIOB_CLK_EN();
        } else if (pGPIOx == GPIOC) {
            GPIOC_CLK_EN();
        } else if (pGPIOx == GPIOD) {
            GPIOD_CLK_EN();
        } else if (pGPIOx == GPIOE) {
            GPIOE_CLK_EN();
        }
    } else {
        if (pGPIOx == GPIOA) {
            GPIOA_CLK_DI();
        } else if (pGPIOx == GPIOB) {
            GPIOB_CLK_DI();
        } else if (pGPIOx == GPIOC) {
            GPIOC_CLK_DI();
        } else if (pGPIOx == GPIOD) {
            GPIOD_CLK_DI();
        } else if (pGPIOx == GPIOE) {
            GPIOE_CLK_DI();
        }
    }
}

/*
 * ****************************************************Init & DeInit****************************************************
 */

void GPIO_Init(GPIO_Handle_t *pGPIOHandle) {
    u8 pinNo = pGPIOHandle->GPIO_PinConfig.PinNumber;

    // 1. Configure Pin Mode
    if (pGPIOHandle->GPIO_PinConfig.PinMode <= GPIO_MODE_ANALOG) {
        pGPIOHandle->pGPIOx->MODER &= ~(0x3UL << (2 * pinNo));
        pGPIOHandle->pGPIOx->MODER |= ((u32)pGPIOHandle->GPIO_PinConfig.PinMode << (2 * pinNo));
    } else {
        // Interrupt Mode: Configure pin in input mode (00)
        pGPIOHandle->pGPIOx->MODER &= ~(0x3UL << (2 * pinNo));

        if (pGPIOHandle->GPIO_PinConfig.PinMode == GPIO_MODE_IT_RT) {          // Rising edge triggered
            EXTI->FTSR &= ~(1UL << pinNo);
            EXTI->RTSR |= (1UL << pinNo);
        } else if (pGPIOHandle->GPIO_PinConfig.PinMode == GPIO_MODE_IT_FT) {   // Falling edge triggered
            EXTI->RTSR &= ~(1UL << pinNo);
            EXTI->FTSR |= (1UL << pinNo);
        } else if (pGPIOHandle->GPIO_PinConfig.PinMode == GPIO_MODE_IT_RFT) {  // Both rising and falling edge triggered
            EXTI->RTSR |= (1UL << pinNo);
            EXTI->FTSR |= (1UL << pinNo);
        }

        // Configure GPIO port selection in SYSCFG_EXTICR
        u8 registerNo = pinNo / 4;
        u8 bitShift = (pinNo % 4) * 4;
        u8 portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);

        SYSCFG_CLK_EN();
        (void)RCC->APB2ENR; // Bus synchronization delay to ensure clock is settled

        SYSCFG->EXTICR[registerNo] &= ~(0xFUL << bitShift);
        SYSCFG->EXTICR[registerNo] |= ((u32)portcode << bitShift);

        // Enable EXTI interrupt delivery using IMR
        EXTI->IMR |= (1UL << pinNo);
    }

    // 2. Configure Speed
    pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3UL << (2 * pinNo));
    pGPIOHandle->pGPIOx->OSPEEDR |= ((u32)pGPIOHandle->GPIO_PinConfig.PinOSpeed << (2 * pinNo));

    // 3. Configure Pull-up / Pull-down
    pGPIOHandle->pGPIOx->PUPDR &= ~(0x3UL << (2 * pinNo));
    pGPIOHandle->pGPIOx->PUPDR |= ((u32)pGPIOHandle->GPIO_PinConfig.PinPuPdControl << (2 * pinNo));

    // 4. Configure Output Type
    pGPIOHandle->pGPIOx->OTYPER &= ~(1UL << pinNo);
    pGPIOHandle->pGPIOx->OTYPER |= ((u32)pGPIOHandle->GPIO_PinConfig.PinOPType << pinNo);

    // 5. Configure Alternate Functionality
    if (pGPIOHandle->GPIO_PinConfig.PinMode == GPIO_MODE_ALTFN) {
        u8 temp1 = pinNo / 8;
        u8 temp2 = (pinNo % 8) * 4;

        pGPIOHandle->pGPIOx->AFR[temp1] &= ~(0xFUL << temp2);
        pGPIOHandle->pGPIOx->AFR[temp1] |= ((u32)pGPIOHandle->GPIO_PinConfig.PinAltFunction << temp2);
    }
}

void GPIO_DeInit(GPIO_TypeDef *pGPIOx) {
    if (pGPIOx == GPIOA) {
        GPIOA_RST();
    } else if (pGPIOx == GPIOB) {
        GPIOB_RST();
    } else if (pGPIOx == GPIOC) {
        GPIOC_RST();
    } else if (pGPIOx == GPIOD) {
        GPIOD_RST();
    } else if (pGPIOx == GPIOE) {
        GPIOE_RST();
    }
}

/*
 * ****************************************************Data Read & Write****************************************************
 */

u8 GPIO_ReadInputPin(GPIO_TypeDef *pGPIOx, u8 PinNumber) {
    return (u8)((pGPIOx->IDR >> PinNumber) & 1UL);
}

u16 GPIO_ReadInputPort(GPIO_TypeDef *pGPIOx) {
    return (u16)pGPIOx->IDR;
}

void GPIO_WriteOutputPin(GPIO_TypeDef *pGPIOx, u8 PinNumber, u8 Value) {
    if (Value == SET) {
        pGPIOx->ODR |= (1UL << PinNumber);
    } else {
        pGPIOx->ODR &= ~(1UL << PinNumber);
    }
}

void GPIO_WriteOutputPort(GPIO_TypeDef *pGPIOx, u16 Value) {
    pGPIOx->ODR = Value;
}

void GPIO_ToggleOutputPin(GPIO_TypeDef *pGPIOx, u8 PinNumber) {
    pGPIOx->ODR ^= (1UL << PinNumber);
}

/*
 * ****************************************************IRQ Configuration and ISR Handling****************************************************
 */

void GPIO_IRQEnOrDi(u8 IRQNumber, u8 EnorDi) {
    if (EnorDi == ENABLE) {
        NVIC->ISER[IRQNumber / 32] = (1UL << (IRQNumber % 32));
    } else {
        NVIC->ICER[IRQNumber / 32] = (1UL << (IRQNumber % 32));
    }
}

void GPIO_IRQPriorityConfig(u8 IRQNumber, u8 IRQPriority) {
    u8 ipr_index = IRQNumber / 4;
    u8 bit_shift = (IRQNumber % 4) * 8;
    u32 value = ((u32)(IRQPriority & 0x0F) << 4); /* only the upper nibble is considered, i.e. shifted to the left */

    NVIC->IPR[ipr_index] &= ~(0xFFUL << bit_shift);
    NVIC->IPR[ipr_index] |= (value << bit_shift);
}

void GPIO_ISRHandling(u8 PinNumber) {
    if (EXTI->PR & (1UL << PinNumber)) {
        EXTI->PR = (1UL << PinNumber); // Direct write 1 to clear rc_w1 flag
    }
}
