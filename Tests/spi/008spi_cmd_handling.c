/*
 * 007spi_cmd_handling.c
 *
 *  Created on: Dec 7, 2026
 *      Author: rajat
 */


/*
 * spi_master_test.c  (master: STM32F407, SPI2)
 */

#include <stdio.h>
#include <string.h>
#include "stm32f407xx.h"
#include "gpio_driver.h"
#include "spi_driver.h"

//command codes
#define COMMAND_LED_CTRL      		0x50
#define COMMAND_SENSOR_READ      	0x51
#define COMMAND_LED_READ      		0x52
#define COMMAND_PRINT      			0x53
#define COMMAND_ID_READ      		0x54

#define LED_ON     1
#define LED_OFF    0

//arduino analog pins
#define ANALOG_PIN0 	0
#define ANALOG_PIN1 	1
#define ANALOG_PIN2 	2
#define ANALOG_PIN3 	3
#define ANALOG_PIN4 	4

//arduino led
#define LED_PIN  9

void delay1(void)
{
	for(u32 i = 0 ; i < 500000/2 ; i ++);
}

// short gap so the slave can load its next TX byte (roughly 40-50 us at 16 MHz, tune if needed)
void short_delay1(void)
{
	for(volatile u32 i = 0 ; i < 100 ; i ++);
}

/*
 * PB14 --> SPI2_MISO
 * PB15 --> SPI2_MOSI
 * PB13 --> SPI2_SCLK
 * PB12 --> SPI2_NSS
 * ALT function mode : 5
 */
void SPI2_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;

	GPIO_PeriClockControl(GPIOB, ENABLE);

	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.PinAltFunction = GPIO_ALTFN_MODE_5;
	SPIPins.GPIO_PinConfig.PinOPType = GPIO_OTYPE_PP;
	SPIPins.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
	SPIPins.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;

	//SCLK
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_13;
	GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_15;
	GPIO_Init(&SPIPins);

	//MISO
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_14;
	GPIO_Init(&SPIPins);

	//NSS
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_12;
	GPIO_Init(&SPIPins);
}

void SPI2_Inits(void)
{
	SPIx_Handle_t SPI2Handle;

	SPI_PeriClockControl(SPI2, ENABLE);

	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPIx_Config.DeviceMode 	= SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPIx_Config.BusConfig  	= SPI_BUS_CONFIG_FD;
	SPI2Handle.SPIx_Config.BaudRate   	= SPI_CLOCK_PRESCALER_32;
	SPI2Handle.SPIx_Config.DFF        	= SPI_DFF_8;
	SPI2Handle.SPIx_Config.CPOL       	= SPI_CPOL_0;
	SPI2Handle.SPIx_Config.CPHA       	= SPI_CPHA_1;               // must match the slave
	SPI2Handle.SPIx_Config.SSM        	= SPI_SSM_HW;               // hardware NSS management

	SPI_Init(&SPI2Handle);
}

void GPIO_ButtonInit1(void)
{
	GPIO_Handle_t GPIOBtn, GpioLed;

	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_PeriClockControl(GPIOD, ENABLE);

	//this is btn gpio configuration
	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.PinNumber 		= GPIO_PIN_0;
	GPIOBtn.GPIO_PinConfig.PinMode 			= GPIO_MODE_INPUT;
	GPIOBtn.GPIO_PinConfig.PinOSpeed 		= GPIO_OSPEED_H;
	GPIOBtn.GPIO_PinConfig.PinPuPdControl 	= GPIO_PUPD_NONE;

	GPIO_Init(&GPIOBtn);

	//this is led gpio configuration
	GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.PinNumber 		= GPIO_PIN_12;
	GpioLed.GPIO_PinConfig.PinMode 			= GPIO_MODE_OUTPUT;
	GpioLed.GPIO_PinConfig.PinOSpeed 		= GPIO_OSPEED_H;
	GpioLed.GPIO_PinConfig.PinOPType 		= GPIO_OTYPE_OD;
	GpioLed.GPIO_PinConfig.PinPuPdControl 	= GPIO_PUPD_NONE;

	GPIO_Init(&GpioLed);
}

u8 SPI_VerifyResponse(u8 ackbyte)
{
	if(ackbyte == (u8)0xF5)
	{
		//ack
		return 1;
	}

	return 0;
}

// sends the command byte, waits briefly, fetches the ACK. Returns 1 on ACK.
u8 SendCommand(u8 cmd)
{
	u8 dummy_write = 0xFF;
	u8 dummy_read;
	u8 ackbyte;

	//send command
	SPI_SendData(SPI2, &cmd, 1);

	//do dummy read to clear off the RXNE
	SPI_RecieveData(SPI2, &dummy_read, 1);

	//give the slave time to load the ACK
	short_delay1();

	//send a dummy byte to fetch the ACK from the slave
	SPI_SendData(SPI2, &dummy_write, 1);

	//read the ack byte received
	SPI_RecieveData(SPI2, &ackbyte, 1);

	return SPI_VerifyResponse(ackbyte);
}

void spi_cmd(void)
{
	u8 dummy_write = 0xff;
	u8 dummy_read;
	u8 args[2];

	printf("Application is running\n");

	GPIO_ButtonInit1();

	//initialize the GPIO pins to behave as SPI2 pins
	SPI2_GPIOInits();

	//initialize the SPI2 peripheral parameters
	SPI2_Inits();

	printf("SPI Init. done\n");

	/*
	 * SSOE = 1 enables NSS output, so the hardware manages NSS:
	 * NSS is low while SPE = 1 and high while SPE = 0.
	 */
	SPI_SSOEConfig(SPI2, ENABLE);

	while(1)
	{
		//wait till button is pressed
		while( ! GPIO_ReadInputPin(GPIOA, GPIO_PIN_0) );

		//to avoid button de-bouncing related issues
		delay1();

		//enable SPI2 (NSS stays low until it is disabled at the end of the loop)
		SPI_PeripheralControl(SPI2, ENABLE);

		//1. CMD_LED_CTRL  	<pin no(1)>     <value(1)>
		if( SendCommand(COMMAND_LED_CTRL) )
		{
			args[0] = LED_PIN;
			args[1] = LED_ON;

			//send arguments
			SPI_SendData(SPI2, args, 2);
			//dummy read
			SPI_RecieveData(SPI2, args, 2);
			printf("COMMAND_LED_CTRL Executed\n");
		}

		//2. CMD_SENSOR_READ   <analog pin number(1)>

		while( ! GPIO_ReadInputPin(GPIOA, GPIO_PIN_0) );
		delay1();

		if( SendCommand(COMMAND_SENSOR_READ) )
		{
			args[0] = ANALOG_PIN0;

			//send arguments
			SPI_SendData(SPI2, args, 1);

			//dummy read to clear off the RXNE
			SPI_RecieveData(SPI2, &dummy_read, 1);

			//delay1 so the slave can have the data ready
			delay1();

			//send a dummy byte to fetch the response from the slave
			SPI_SendData(SPI2, &dummy_write, 1);

			u8 analog_read;
			SPI_RecieveData(SPI2, &analog_read, 1);
			printf("COMMAND_SENSOR_READ %d\n", analog_read);
		}

		//3. CMD_LED_READ   <pin no(1)>

		while( ! GPIO_ReadInputPin(GPIOA, GPIO_PIN_0) );
		delay1();

		if( SendCommand(COMMAND_LED_READ) )
		{
			args[0] = LED_PIN;

			//send arguments
			SPI_SendData(SPI2, args, 1);

			//dummy read to clear off the RXNE
			SPI_RecieveData(SPI2, &dummy_read, 1);

			//delay1 so the slave can have the data ready
			delay1();

			//send a dummy byte to fetch the response from the slave
			SPI_SendData(SPI2, &dummy_write, 1);

			u8 led_status;
			SPI_RecieveData(SPI2, &led_status, 1);
			printf("COMMAND_READ_LED %d\n", led_status);
		}

		//4. CMD_PRINT   <len(1)>  <message(len)>

		while( ! GPIO_ReadInputPin(GPIOA, GPIO_PIN_0) );
		delay1();

		u8 message[] = "Hello ! How are you ??";
		if( SendCommand(COMMAND_PRINT) )
		{
			args[0] = strlen((char*)message);

			//send length
			SPI_SendData(SPI2, args, 1);

			//dummy read to clear off the RXNE
			SPI_RecieveData(SPI2, &dummy_read, 1);

			delay1();

			//send message
			for(u32 i = 0 ; i < args[0] ; i++)
			{
				SPI_SendData(SPI2, &message[i], 1);
				SPI_RecieveData(SPI2, &dummy_read, 1);
			}

			printf("COMMAND_PRINT Executed \n");
		}

		//5. CMD_ID_READ

		while( ! GPIO_ReadInputPin(GPIOA, GPIO_PIN_0) );
		delay1();

		u8 id[11];
		if( SendCommand(COMMAND_ID_READ) )
		{
			//read 10 bytes of id from the slave
			for(u32 i = 0 ; i < 10 ; i++)
			{
				//let the slave load the next ID byte
				short_delay1();

				//send a dummy byte to fetch data from the slave
				SPI_SendData(SPI2, &dummy_write, 1);
				SPI_RecieveData(SPI2, &id[i], 1);
			}

			id[10] = '\0';

			printf("COMMAND_ID : %s \n", id);
		}

		//confirm SPI is not busy
		while( SPI_GetFlagStatus(SPI2, SPI_FLAG_BSY) );

		//disable SPI2 (NSS goes high, ending the session)
		SPI_PeripheralControl(SPI2, DISABLE);

		printf("SPI Communication Closed\n");
	}
}
