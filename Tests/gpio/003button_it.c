/*
 * 003button_interrupt.c
 *
 *  Created on: Oct 18, 2026
 *      Author: rajat
 */

/*
 * 003button_interrupt.c
 */

#include <string.h>
#include "gpio_driver.h"

void button_interrupt(void) {
    GPIO_Handle_t GpioBtn, GpioLed;
    memset(&GpioLed, 0, sizeof(GpioLed));
    memset(&GpioBtn, 0, sizeof(GpioBtn));

    // 1. Enable GPIOD Clock
    GPIO_PeriClockControl(GPIOD, ENABLE);

    // 2. Button on PD3 (Falling edge trigger)
    GpioBtn.pGPIOx = GPIOD;
    GpioBtn.GPIO_PinConfig.PinNumber = GPIO_PIN_3;
    GpioBtn.GPIO_PinConfig.PinMode = GPIO_MODE_IT_FT;       // Falling edge (3.3V -> 0V upon press)
    GpioBtn.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;
    GpioBtn.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_PU;   // Pull-up keeps idle at 3.3V
    GPIO_Init(&GpioBtn);

    // 3. On-board Green LED on PD12
    GpioLed.pGPIOx = GPIOD;
    GpioLed.GPIO_PinConfig.PinNumber = GPIO_PIN_1;
    GpioLed.GPIO_PinConfig.PinMode = GPIO_MODE_OUTPUT;
    GpioLed.GPIO_PinConfig.PinOPType = GPIO_OTYPE_PP;
    GpioLed.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_L;
    GpioLed.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
    GPIO_Init(&GpioLed);

    // 4. Configure NVIC for EXTI3 (Position 9)
    GPIO_IRQPriorityConfig(IRQ_NO_EXTI3, NVIC_IRQ_PRI_15);
    GPIO_IRQEnOrDi(IRQ_NO_EXTI3, ENABLE);
}

// 5. Vector table matches EXTI3_IRQHandler
void EXTI3_IRQHandler(void) {
    for (volatile uint32_t i = 0; i < 200000; i++); // Short debounce guard
    GPIO_ISRHandling(GPIO_PIN_3);
//    if(!GPIO_ReadInputPin(GPIOD, GPIO_PIN_3))
    if(!GPIO_ReadInputPin(GPIOD, GPIO_PIN_3))GPIO_ToggleOutputPin(GPIOD, GPIO_PIN_1);
}
