/*
 * 007spi_txonly_arduino_r4.c
 *
 *  Created on: Dec 6, 2026
 *      Author: rajat
 */


/*
 * 007spi_txonly_arduino_r4.c
 * Master TX to Arduino UNO R4 WiFi Slave
 */

#include "spi_driver.h"
#include "gpio_driver.h"
#include <string.h>

extern void spi_txonly_R4(void);

void spi2_init_R4(void) {
    SPI_PeriClockControl(SPI2, ENABLE);

    SPIx_Handle_t SPI2Handle;
    SPI2Handle.pSPIx = SPI2;
    SPI2Handle.SPIx_Config.DeviceMode = SPI_DEVICE_MODE_MASTER;
    SPI2Handle.SPIx_Config.BusConfig  = SPI_BUS_CONFIG_FD;
    SPI2Handle.SPIx_Config.BaudRate   = SPI_CLOCK_PRESCALER_256;
    SPI2Handle.SPIx_Config.DFF        = SPI_DFF_8;
    SPI2Handle.SPIx_Config.CPOL       = SPI_CPOL_0;
    SPI2Handle.SPIx_Config.CPHA       = SPI_CPHA_0;
    SPI2Handle.SPIx_Config.SSM        = SPI_SSM_HW;

    SPI_Init(&SPI2Handle);
}

void spi2_gpio_init_R4(void) {
    GPIO_PeriClockControl(GPIOB, ENABLE);

    GPIO_Handle_t GPIOHandle;
    GPIOHandle.pGPIOx = GPIOB;
    GPIOHandle.GPIO_PinConfig.PinMode        = GPIO_MODE_ALTFN;
    GPIOHandle.GPIO_PinConfig.PinOPType      = GPIO_OTYPE_PP;
    GPIOHandle.GPIO_PinConfig.PinOSpeed       = GPIO_OSPEED_H;
    GPIOHandle.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
    GPIOHandle.GPIO_PinConfig.PinAltFunction = GPIO_ALTFN_MODE_5;

    // PB12 - SPI2_NSS
    GPIOHandle.GPIO_PinConfig.PinNumber = GPIO_PIN_12;
    GPIO_Init(&GPIOHandle);

    // PB13 - SPI2_SCLK
    GPIOHandle.GPIO_PinConfig.PinNumber = GPIO_PIN_13;
    GPIO_Init(&GPIOHandle);

    // PB15 - SPI2_MOSI
    GPIOHandle.GPIO_PinConfig.PinNumber = GPIO_PIN_15;
    GPIO_Init(&GPIOHandle);
}


void GPIO_ButtonInit_R4(void) {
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


void spi_txonly_R4(void) {
	char user_data[] = "Hello World";
    uint8_t data_len = strlen(user_data);

    spi2_gpio_init_R4();
    spi2_init_R4();
    GPIO_ButtonInit_R4();

    // Enable SS Output in hardware mode (automatically pulls PB12 LOW when SPE = 1)
    SPI_SSOEConfig(SPI2, ENABLE);


    while (1) {

    	while(!GPIO_ReadInputPin(GPIOA, GPIO_PIN_0));

    	GPIO_WriteOutputPin(GPIOD, GPIO_PIN_12, SET);
        for (volatile uint32_t i = 0; i < 250000; i++);


        // 1. Enable SPI -> NSS automatically pulls LOW
        SPI_PeripheralControl(SPI2, ENABLE);

        // 2. Send length byte first
        SPI_SendData(SPI2, &data_len, 1);

        // 3. Send text payload
        SPI_SendData(SPI2, (u8*)user_data, data_len);

        // 4. Wait until SPI is not busy
        while (SPI_GetFlagStatus(SPI2, SPI_FLAG_BSY));

        // 5. Disable SPI -> NSS automatically releases HIGH (signals end of frame to Arduino)
        SPI_PeripheralControl(SPI2, DISABLE);

        while(GPIO_ReadInputPin(GPIOA, GPIO_PIN_0));
        for (volatile uint32_t i = 0; i < 250000; i++);

        GPIO_WriteOutputPin(GPIOD, GPIO_PIN_12, CLEAR);
        // Inter-packet delay
        for (volatile uint32_t i = 0; i < 250000; i++);
    }
}
