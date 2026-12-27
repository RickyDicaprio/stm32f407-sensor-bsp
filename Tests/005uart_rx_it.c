/*
 * 005uart_interrupt.c
 *
 *  Created on: Dec 7, 2026
 *      Author: rajat
 */


#include <gpio_driver.h>
#include <usart_driver.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

extern void usart_interrupt_rx(void);

USARTx_Handle_t Usart1;
//char *messages[3] = {"first message by stm", "second message by stm", "third message by stm"};
char *messages[3] = {
    "a",   // 13 chars + 5 spaces = 18
    "a",
	"a"// 18 chars
};
char recieve_buffer[1024];
__IO bool dataSent = false;
__IO bool recieveCmplt = false;
__IO u8 ind = 0;

void USART_GPIO_Init() {
	// PB6(Tx) and PB7(Rx) in Mode 7

	GPIO_Handle_t GpioRxTx;
	GpioRxTx.pGPIOx = GPIOB;
	GpioRxTx.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
	GpioRxTx.GPIO_PinConfig.PinOPType = GPIO_OTYPE_PP;
	GpioRxTx.GPIO_PinConfig.PinPuPdControl= GPIO_PUPD_PU; // should be in high impedence state
	GpioRxTx.GPIO_PinConfig.PinOSpeed= GPIO_OSPEED_H;
	GpioRxTx.GPIO_PinConfig.PinAltFunction = GPIO_ALTFN_MODE_7;

	GPIO_PeriClockControl(GPIOB, ENABLE);

	GpioRxTx.GPIO_PinConfig.PinNumber = GPIO_PIN_6;
	GPIO_Init(&GpioRxTx);

	GpioRxTx.GPIO_PinConfig.PinNumber = GPIO_PIN_7;
	GPIO_Init(&GpioRxTx);
}

void GPIO_BTN_LED_Init() {
	// PB4(Button) & PB5(Led)

	GPIO_Handle_t GpioLed, GpioBtn;
	memset(&GpioLed, 0, sizeof(GpioLed));
	GpioLed.pGPIOx = GPIOB;
	GpioLed.GPIO_PinConfig.PinNumber = GPIO_PIN_5;
	GpioLed.GPIO_PinConfig.PinMode = GPIO_MODE_OUTPUT;
	GpioLed.GPIO_PinConfig.PinOPType = GPIO_OTYPE_PP;
	GpioLed.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;
	GpioLed.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
	GPIO_Init(&GpioLed);

	GpioBtn.pGPIOx = GPIOB;
	GpioBtn.GPIO_PinConfig.PinNumber = GPIO_PIN_4;
	GpioBtn.GPIO_PinConfig.PinMode = GPIO_MODE_IT_FT;
	GpioBtn.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_PU;
	GPIO_Init(&GpioBtn);
}

void USART1_Init() {

	Usart1.pUSARTx = USART1;
	Usart1.USARTx_Config.Mode = USART_MODE_TXRX;
	Usart1.USARTx_Config.BaudRate = USART_STD_BAUD_115200;
	Usart1.USARTx_Config.HWFlowControl = USART_HW_FLOW_CTRL_NONE;
	Usart1.USARTx_Config.NoOfStopBits = USART_STOPBITS_1;
	Usart1.USARTx_Config.ParityControl = USART_PARITY_DI;
	Usart1.USARTx_Config.WordLength = USART_WORDLEN_8;

	USART_PeriClockControl(USART1, ENABLE);
	USART_Init(&Usart1);
}

void EXTI4_IRQHandler(void) {
	// The first Message will be sent to USART

	dataSent = true;
	GPIO_ISRHandling(GPIO_PIN_4);
//	GPIO_ToggleOutputPin(GPIOB, GPIO_PIN_5);
}

void USART1_IRQHandler(void) {
	GPIO_WriteOutputPin(GPIOB, GPIO_PIN_5, ENABLE);
	for(__IO u32 i = 0; i < 20000000; i++);
	USART_IRQHandling(&Usart1);
}

void USART_ApplicationEventCallback(USARTx_Handle_t *pUSARTHandle, u8 EventName) {
	if(EventName == USART_EVENT_RX_CMPLT) {
		recieveCmplt = true;
	}
}

void usart_interrupt_rx() {
	USART_GPIO_Init();
	GPIO_BTN_LED_Init();
	USART1_Init();

	GPIO_IRQPriorityConfig(IRQ_NO_EXTI4, NVIC_IRQ_PRI_1);
	GPIO_IRQEnOrDi(IRQ_NO_EXTI4, ENABLE);

	USART_IRQInterruptConfig(IRQ_NO_USART1, ENABLE);
	USART_PeripheralControl(USART1, ENABLE);

	while(1) {
		while(!dataSent);
		for(__IO u32 i = 0; i < 2000000; i++);
		dataSent = false;
		 // for the next transmision;
		ind %= 3;

		while(USART_RecieveDataIT(&Usart1, (u8*)recieve_buffer, strlen(messages[ind])) != USART_READY);

		USART_SendData(&Usart1, (u8*)messages[ind], strlen(messages[ind]));

		printf("Transmitted Message: %s\n", messages[ind]);

		while(!recieveCmplt);
		GPIO_WriteOutputPin(GPIOB, GPIO_PIN_5, DISABLE);
		for(__IO u32 i = 0; i < 20000000; i++);

		recieveCmplt = false;

		recieve_buffer[strlen(messages[ind])] = '\0';
		printf("Recieved Message: %s\n", recieve_buffer);

		ind++;
	}
}
