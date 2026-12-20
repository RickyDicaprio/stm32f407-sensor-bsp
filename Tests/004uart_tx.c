#include <stdio.h>
#include <string.h>
#include "usart_driver.h"
#include "gpio_driver.h"

extern void uartTesting(void);

char msg[1024] = "Hello :)\n";

USARTx_Handle_t usart2_handle;

void USART2_Init(void) {
    // 1. Enable peripheral clock FIRST before touching USART registers
    USART_PeriClockControl(USART2, ENABLE);

    usart2_handle.pUSARTx = USART2;
    usart2_handle.USARTx_Config.BaudRate = USART_BAUD_115200;
    usart2_handle.USARTx_Config.HWFlowControl = USART_HWFLOWCTRL_NONE;
    usart2_handle.USARTx_Config.Mode = USART_MODE_TX;
    usart2_handle.USARTx_Config.NoOfStopBits = USART_STOPBITS_1;
    usart2_handle.USARTx_Config.WordLength = USART_WORDLEN_8;
    usart2_handle.USARTx_Config.ParityControl = USART_PARITY_DI;

    USART_Init(&usart2_handle);
}

void USART2_GPIOInit(void) {
    GPIO_Handle_t usart_gpios;

    // Enable GPIOA clock on AHB1 bus
    GPIO_PeriClockControl(GPIOA, ENABLE);

    usart_gpios.pGPIOx = GPIOA;
    usart_gpios.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
    usart_gpios.GPIO_PinConfig.PinOPType = GPIO_OTYPE_PP;
    usart_gpios.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;
    usart_gpios.GPIO_PinConfig.PinAltFunction = 7;

    // USART2 TX (PA2) - Pull-up enabled so line idles high cleanly
    usart_gpios.GPIO_PinConfig.PinNumber = GPIO_PIN_2;
    usart_gpios.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_PU;
    GPIO_Init(&usart_gpios);

    // USART2 RX (PA3) - Floating (No Pull-up/down) for safe 5V direct tolerance
    usart_gpios.GPIO_PinConfig.PinNumber = GPIO_PIN_3;
    usart_gpios.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
    GPIO_Init(&usart_gpios);
}

void GPIO_ButtonInit(void) {
    GPIO_Handle_t GPIOBtn, GpioLed;

    GPIO_PeriClockControl(GPIOA, ENABLE);
    GPIO_PeriClockControl(GPIOD, ENABLE);

    // Button configuration (PA0)
    GPIOBtn.pGPIOx = GPIOA;
    GPIOBtn.GPIO_PinConfig.PinNumber = GPIO_PIN_0;
    GPIOBtn.GPIO_PinConfig.PinMode = GPIO_MODE_INPUT;
    GPIOBtn.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;
    GPIOBtn.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_PD; // Internal pull-down
    GPIO_Init(&GPIOBtn);

    // LED configuration (PD12)
    GpioLed.pGPIOx = GPIOD;
    GpioLed.GPIO_PinConfig.PinNumber = GPIO_PIN_12;
    GpioLed.GPIO_PinConfig.PinMode = GPIO_MODE_OUTPUT;
    GpioLed.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;
    GpioLed.GPIO_PinConfig.PinOPType = GPIO_OTYPE_PP; // Push-pull for clear ON/OFF
    GpioLed.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
    GPIO_Init(&GpioLed);
}

void delay(void) {
    for(uint32_t i = 0; i < 500000/2; i++);
}

void uartTesting(void) {
    GPIO_ButtonInit();
    USART2_GPIOInit();
    USART2_Init();

    // Enable the USART peripheral (UE bit in CR1) if your driver has a separate enable function
    USART_PeripheralEnable(USART2, ENABLE);

    while(1) {
            // Wait till button is pressed (PA0 reads HIGH)
            while(!GPIO_ReadInputPin(GPIOA, GPIO_PIN_0));

            // Turn ON Green LED (PD12) to confirm button detection
            GPIO_WriteOuputPin(GPIOD, GPIO_PIN_12, SET);

            // Debounce delay
            delay();

            // Transmit message over PA2
            USART_SendData(&usart2_handle, (u8*)msg, strlen(msg));

            // Wait until button is released
            while(GPIO_ReadInputPin(GPIOA, GPIO_PIN_0));
            delay();

            // Turn OFF Green LED (PD12)
            GPIO_WriteOuputPin(GPIOD, GPIO_PIN_12, CLEAR);
    }
}
