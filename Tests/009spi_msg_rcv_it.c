/*
 * main.c
 *
 * This application receives and prints the user message received from the Arduino peripheral in SPI interrupt mode
 * User sends the message through Arduino IDE's serial monitor tool
 * Monitor the message received in the SWV itm data console
 */
/*
 * Note : Follow the instructions to test this code
 * 1. Download this code on to STM32 board , acts as Master
 * 2. Download Slave code (SPISlaveMessageTx.ino) on to Arduino board (Slave)
 * 3. Reset both the boards
 * 4. Enable SWV ITM data console to see the message
 * 5. Open Arduino IDE serial monitor tool
 * 6. Type anything and send the message (Make sure that in the serial monitor tool line ending set to carriage return)
 *
 * printf() output goes through _write() in Tests/syscalls.c, which sends it to the ITM port.
 */

#include <stdio.h>
#include <string.h>
#include "stm32f407xx.h"
#include "gpio_driver.h"
#include "spi_driver.h"

extern void spi_msg_rcv_it(void);

SPIx_Handle_t SPI2handle;

#define MAX_LEN 500

char RcvBuff[MAX_LEN];

volatile char ReadByte;

volatile u8 rcvStop = 0;
volatile u8 byteDone = 0;

/* This flag will be set in the interrupt handler of the Arduino interrupt GPIO */
volatile u8 dataAvailable = 0;


/*
 * PB14 --> SPI2_MISO
 * PB15 --> SPI2_MOSI
 * PB13 -> SPI2_SCLK
 * PB12 --> SPI2_NSS
 * ALT function mode : 5
 */

static void SPI2_GPIOInits1(void)
{
	GPIO_Handle_t SPIPins;
	memset(&SPIPins, 0, sizeof(SPIPins));

	/* The GPIO driver does not enable the port clock inside GPIO_Init */
	GPIO_PeriClockControl(GPIOB, ENABLE);

	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.PinAltFunction = GPIO_ALTFN_MODE_5;
	SPIPins.GPIO_PinConfig.PinOPType = GPIO_OTYPE_PP;
	SPIPins.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
	SPIPins.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;

	// SCLK
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_13;
	GPIO_Init(&SPIPins);

	// MOSI
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_15;
	GPIO_Init(&SPIPins);

	// MISO
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_14;
	GPIO_Init(&SPIPins);

	// NSS
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_12;
	GPIO_Init(&SPIPins);
}

static void SPI2_Inits1(void)
{
	/* The SPI driver does not enable the peripheral clock inside SPI_Init */
	SPI_PeriClockControl(SPI2, ENABLE);

	SPI2handle.pSPIx = SPI2;
	SPI2handle.SPIx_Config.BusConfig = SPI_BUS_CONFIG_FD;
	SPI2handle.SPIx_Config.DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2handle.SPIx_Config.BaudRate = SPI_CLOCK_PRESCALER_32;
	SPI2handle.SPIx_Config.DFF = SPI_DFF_8;
	SPI2handle.SPIx_Config.CPOL = SPI_CPOL_0;
	SPI2handle.SPIx_Config.CPHA = SPI_CPHA_1; // must match the Arduino slave (CPOL = 0, CPHA = 1)
	SPI2handle.SPIx_Config.SSM = SPI_SSM_HW; // Hardware slave management enabled for NSS pin

	/* Enable SSOE before SPI_Init sets MSTR=1 so MODF does not trigger */
	SPI_SSOEConfig(SPI2, ENABLE);

	SPI_Init(&SPI2handle);
}


/* This function configures the gpio pin over which SPI peripheral issues data available interrupt */
static void Slave_GPIO_InterruptPinInit(void)
{
	GPIO_Handle_t spiIntPin;
	memset(&spiIntPin, 0, sizeof(spiIntPin));

	GPIO_PeriClockControl(GPIOD, ENABLE);

	spiIntPin.pGPIOx = GPIOD;
	spiIntPin.GPIO_PinConfig.PinNumber = GPIO_PIN_6;
	spiIntPin.GPIO_PinConfig.PinMode = GPIO_MODE_IT_FT;
	spiIntPin.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_L;
	spiIntPin.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE; // D8 drives this pin push-pull at 5 V; internal pull must stay off

	GPIO_Init(&spiIntPin);

	GPIO_IRQPriorityConfig(IRQ_NO_EXTI9_5, NVIC_IRQ_PRI_15);
	GPIO_IRQEnOrDi(IRQ_NO_EXTI9_5, ENABLE);
}


void spi_msg_rcv_it(void)
{
	u8 dummy = 0xff;

	setvbuf(stdout, NULL, _IONBF, 0);   // send printf output immediately instead of buffering it
	printf("SWV ready\n");              // if this line shows in the ITM console, SWV is set up correctly

	Slave_GPIO_InterruptPinInit();

	// this function is used to initialize the GPIO pins to behave as SPI2 pins
	SPI2_GPIOInits1();

	// This function is used to initialize the SPI2 peripheral parameters
	SPI2_Inits1();

	/*
	 * making SSOE 1 does NSS output enable.
	 * The NSS pin is automatically managed by the hardware.
	 * i.e when SPE=1 , NSS will be pulled to low
	 * and NSS pin will be high when SPE=0
	 */
	SPI_SSOEConfig(SPI2, ENABLE);

	SPI_IRQEnOrDi(IRQ_NO_SPI2, ENABLE);

	/* Clear any boot-time glitch latched on EXTI6 before entering main loop */
	EXTI->PR = (1 << GPIO_PIN_6);
	dataAvailable = 0;

	while(1) {

		rcvStop = 0;
		while(!dataAvailable); // wait till data available interrupt from transmitter device(slave)

		// a new message is starting: clear the previous one now, so it stays visible until this point
		memset(RcvBuff, 0, MAX_LEN);
		GPIO_IRQEnOrDi(IRQ_NO_EXTI9_5, DISABLE);

		// enable the SPI2 peripheral
		SPI_PeripheralControl(SPI2, ENABLE);

		// give the Arduino slave a brief moment to see NSS low
		for(volatile u32 d = 0; d < 2000; d++);

		while(!rcvStop)
		{
			byteDone = 0;

			/* fetch the data from the SPI peripheral byte by byte in interrupt mode */
			while(SPI_SendDataIT(&SPI2handle, &dummy, 1) == SPI_BUSY_TX);
			while(SPI_RecieveDataIT(&SPI2handle, (u8*)&ReadByte, 1) == SPI_BUSY_RX);

			/* wait for this byte's RX complete callback before clocking the next byte */
			while(!byteDone);
		}

		// confirm SPI is not busy
		while(SPI_GetFlagStatus(SPI2, SPI_FLAG_BSY));

		// Disable the SPI2 peripheral
		SPI_PeripheralControl(SPI2, DISABLE);

		printf("Rcvd data = %s\n", RcvBuff);

		EXTI->PR = (1 << GPIO_PIN_6);
		dataAvailable = 0;

		GPIO_IRQEnOrDi(IRQ_NO_EXTI9_5, ENABLE);
	}

	return 0;
}

/* Runs when a data byte is received from the peripheral over SPI */
void SPI2_IRQHandler(void)
{
	SPI_ISRHandling(&SPI2handle);
}


void SPI_ApplicationCallBack(SPIx_Handle_t *pSPIx_Handle, u8 EventName)
{
	static u32 i = 0;
	(void)pSPIx_Handle;

	/* In the RX complete event , copy data in to rcv buffer . '\0' indicates end of message(rcvStop = 1) */
	if(EventName == SPI_EVEN_RX_CMPLT)
	{
		/* Skip leading 0x00 dummy byte if the slave shift register started empty */
		if(i == 0 && ReadByte == '\0')
		{
			byteDone = 1;
			return;
		}

		RcvBuff[i++] = ReadByte;
		if(ReadByte == '\0' || (i == MAX_LEN)) {
			rcvStop = 1;
			RcvBuff[i-1] = '\0';
			i = 0;
		}

		byteDone = 1;
	}
}

/* Slave data available interrupt handler */
//void EXTI9_5_IRQHandler(void)
//{
//	GPIO_ISRHandling(GPIO_PIN_6);
//	dataAvailable = 1;
//}
