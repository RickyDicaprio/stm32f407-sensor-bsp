/*
 * 011i2c_msg_rcv.c
 *
 *  Created on: Dec 21, 2026
 *      Author: rajat
 */


#include <string.h>
#include <stdio.h>

#include "gpio_driver.h"
#include "i2c_driver.h"

extern void i2c_msg_rcv(void);

I2Cx_Handle_t i2c1_handle_rx;

u8 receiveData = 0;
u8 len;

char rxBuffer[256];

char length[] = "l";
char data[] = "d";


void I2C1_GPIOInitRx() {
	GPIO_Handle_t i2c1_gpio;
	memset(&i2c1_gpio, 0, sizeof(i2c1_gpio));
	i2c1_gpio.pGPIOx = GPIOB;
	i2c1_gpio.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
	i2c1_gpio.GPIO_PinConfig.PinOPType = GPIO_OTYPE_OD;
	i2c1_gpio.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;
	i2c1_gpio.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
	i2c1_gpio.GPIO_PinConfig.PinAltFunction = GPIO_ALTFN_MODE_4;

	GPIO_PeriClockControl(i2c1_gpio.pGPIOx, ENABLE);

	// PB6 -> SCL
	i2c1_gpio.GPIO_PinConfig.PinNumber = GPIO_PIN_6;
	GPIO_Init(&i2c1_gpio);
	// PB7 -> SDA
	i2c1_gpio.GPIO_PinConfig.PinNumber = GPIO_PIN_7;
	GPIO_Init(&i2c1_gpio);
}

void I2C1_InitRx() {
	i2c1_handle_rx.pI2Cx = I2C1;
	i2c1_handle_rx.I2Cx_Config.SCLSpeed = I2C_SPEED_SM;
	i2c1_handle_rx.I2Cx_Config.AddrMode = I2C_ADDR_MODE_7;
	i2c1_handle_rx.I2Cx_Config.DeviceAddr = 0x61;
	i2c1_handle_rx.I2Cx_Config.ACKControl = I2C_ACK_E;
	i2c1_handle_rx.I2Cx_Config.FMDutyCycle = I2C_FM_DUTY_2;

	I2C_PeriClockControl(i2c1_handle_rx.pI2Cx, ENABLE);
	I2C_Init(&i2c1_handle_rx);
}

void GPIO_ButtonPD9InitRx() {
	// PD9 will be configured as button interrupt

	GPIO_Handle_t GpioBtn;
	memset(&GpioBtn, 0, sizeof(GpioBtn));
	GpioBtn.pGPIOx = GPIOD;
	GpioBtn.GPIO_PinConfig.PinNumber = GPIO_PIN_9;
	GpioBtn.GPIO_PinConfig.PinMode = GPIO_MODE_IT_RT;
	GpioBtn.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;

	GPIO_PeriClockControl(GpioBtn.pGPIOx, ENABLE);
	GPIO_Init(&GpioBtn);

	GPIO_IRQPriorityConfig(IRQ_NO_EXTI9_5, 15);
	GPIO_IRQEnOrDi(IRQ_NO_EXTI9_5, ENABLE);
}



void EXTI9_5_IRQHandler(void) {
//	GPIO_ISRHandling(GPIO_PIN_9);
//	for(__IO u32 i = 0; i < 400000; i++);
//	receiveData = 1;


	I2C_MasterSendData(&i2c1_handle_rx, (u8*)length, strlen(length), 0x68, I2C_REP_START);
	I2C_MasterReceiveData(&i2c1_handle_rx, (u8*)&len, sizeof(len), 0x68, I2C_REP_START);

	printf("Length of the data: %d\n", len);

	I2C_MasterSendData(&i2c1_handle_rx, (u8*)data, strlen(data), 0x68, I2C_REP_START);
	I2C_MasterReceiveData(&i2c1_handle_rx, (u8*)rxBuffer, len, 0x68, I2C_NO_REP_START);

	rxBuffer[len] = '\0';

	printf("Received Data: %s\n", rxBuffer);
	GPIO_ISRHandling(GPIO_PIN_9);
}



void i2c_msg_rcv(void) {
	GPIO_ButtonPD9InitRx();

	I2C1_GPIOInitRx();

	I2C1_InitRx();
	setvbuf(stdout, NULL, _IONBF, 0);

	while(1) {
//		while(!receiveData);
//		for(__IO u32 i = 0; i < 400000; i++);
//		receiveData = 0;
//
//		setvbuf(stdout, NULL, _IONBF, 0);
//		I2C_MasterSendData(&i2c1_handle_rx, (u8*)length, strlen(length), 0x68, I2C_REP_START);
//		I2C_MasterReceiveData(&i2c1_handle_rx, (u8*)&len, sizeof(len), 0x68, I2C_REP_START);
//
//		printf("Length of the data: %d\n", len);
////
////		while(!receiveData);
////		for(__IO u32 i = 0; i < 400000; i++);
////		receiveData = 0;
//
//		I2C_MasterSendData(&i2c1_handle_rx, (u8*)data, strlen(data), 0x68, I2C_REP_START);
//		I2C_MasterReceiveData(&i2c1_handle_rx, (u8*)rxBuffer, len, 0x68, I2C_NO_REP_START);
//
//		rxBuffer[len] = '\0';
//
//		printf("Received Data: %s\n", rxBuffer);
	}

}


