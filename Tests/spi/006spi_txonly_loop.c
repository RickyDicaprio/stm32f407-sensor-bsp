/*
 * 006spi_txonly_loop.c
 *
 *  Created on: Dec 6, 2026
 *      Author: rajat
 */

#include "spi_driver.h"
#include "gpio_driver.h"
#include "string.h"

extern void spi_txonly(void);


void spi2_init() {

	SPI_PeriClockControl(SPI2, ENABLE);

	SPIx_Handle_t SPI2Handle;

	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPIx_Config.DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPIx_Config.BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.SPIx_Config.BaudRate = SPI_CLOCK_PRESCALER_2;
	SPI2Handle.SPIx_Config.DFF = SPI_DFF_8;
	SPI2Handle.SPIx_Config.CPOL = SPI_CPOL_0;
	SPI2Handle.SPIx_Config.CPHA = SPI_CPHA_0;
	SPI2Handle.SPIx_Config.SSM = SPI_SSM_HW;

	SPI_Init(&SPI2Handle);
}

void spi2_gpio_init() {

	GPIO_PeriClockControl(GPIOB, ENABLE);


	GPIO_Handle_t GPIOHandle;

	GPIOHandle.pGPIOx = GPIOB;
	GPIOHandle.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
	GPIOHandle.GPIO_PinConfig.PinOPType = GPIO_OTYPE_PP;
	GPIOHandle.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;
	GPIOHandle.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
	GPIOHandle.GPIO_PinConfig.PinAltFunction = GPIO_ALTFN_MODE_5;

	// For PB12 - SPI2_NSS
	GPIOHandle.GPIO_PinConfig.PinNumber = GPIO_PIN_12;
	GPIO_Init(&GPIOHandle);

	// For PB13 - SPI2_SCLK
	GPIOHandle.GPIO_PinConfig.PinNumber = GPIO_PIN_13;
	GPIO_Init(&GPIOHandle);

//	// For PB14 - SPI2_MISO
//	GPIOHandle.GPIO_PinConfig.PinNumber = GPIO_PIN_14;
//	GPIO_Init(&GPIOHandle);

	// For PB15 - SPI2_MOSI
	GPIOHandle.GPIO_PinConfig.PinNumber = GPIO_PIN_15;
	GPIO_Init(&GPIOHandle);

}


void spi_txonly(void) {
	char user_data[] = "Mujhe maaf karde please";

	// 1. Configuring the GPIO pin as the SPI mode
	spi2_gpio_init();

	// 2. Configuring the SPI
	spi2_init();

	// 3. Setting the SSI bit in the CR1 register inorder to avoid the MODF fault
	SPI_SSIConfig(SPI2, SET);

	// 4. SPI Peripheral Enable
	SPI_PeripheralControl(SPI2, ENABLE);

	// 5. Sending the data
	while (1) {
		SPI_SendData(SPI2, (uint8_t*)user_data, strlen(user_data));
		while (SPI_GetFlagStatus(SPI2, SPI_FLAG_BSY));
		// Software delay between transmissions (approx. 200-300 ms)
		for (volatile uint32_t i = 0; i < 50000; i++);
	}
}
