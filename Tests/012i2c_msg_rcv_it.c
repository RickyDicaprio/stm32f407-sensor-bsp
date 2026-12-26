/*
 * 012i2c_msg_rcv_it.c
 *
 *  Created on: Dec 24, 2026
 *      Author: rajat
 */

#include <stdio.h>
#include <string.h>

#include "gpio_driver.h"
#include "i2c_driver.h"

extern void i2c_msg_rcv_it(void);

__IO u8 transmitData_it = 0;
__IO u8 len_it;
__IO u8 rxCmplt;

char rxBuffer_it[256];

char length_it[] = "l";
char data_it[] = "d";



I2Cx_Handle_t i2c1_handle_rx_it;

void I2C1_GPIOInitRxIt() {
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

void I2C1_InitRxIt() {
	i2c1_handle_rx_it.pI2Cx = I2C1;
	i2c1_handle_rx_it.I2Cx_Config.SCLSpeed = I2C_SPEED_SM;
	i2c1_handle_rx_it.I2Cx_Config.AddrMode = I2C_ADDR_MODE_7;
	i2c1_handle_rx_it.I2Cx_Config.DeviceAddr = 0x61;
	i2c1_handle_rx_it.I2Cx_Config.ACKControl = I2C_ACK_E;
	i2c1_handle_rx_it.I2Cx_Config.FMDutyCycle = I2C_FM_DUTY_2;

	I2C_PeriClockControl(i2c1_handle_rx_it.pI2Cx, ENABLE);
	I2C_Init(&i2c1_handle_rx_it);
}

void GPIO_ButtonPD9InitRxIt() {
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

//void EXTI9_5_IRQHandler() {
//	GPIO_ISRHandling(GPIO_PIN_9);
//	transmitData_it = 1;
//}
//
//
//void I2C1_EV_IRQHandler() {
//	I2C_EVNISRHandling(&i2c1_handle_rx_it);
//}
//
//void I2C1_ER_IRQHandler() {
//	I2C_ERRISRHandling(&i2c1_handle_rx_it);
//}

void i2c_msg_rcv_it(void) {
	printf("Application is running\n");

	GPIO_ButtonPD9InitRxIt();
	I2C1_GPIOInitRxIt();
	I2C1_InitRxIt();

	I2C_IRQEnOrDi(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQEnOrDi(IRQ_NO_I2C1_ER, ENABLE);

	while(1) {
		while(!transmitData_it);
		transmitData_it = 0;

		// length
		rxCmplt = 0;
		while(I2C_MasterSendDataIT(&i2c1_handle_rx_it, (u8*)length_it, 1, 0x68, I2C_REP_START) != I2C_FREE);
		while(I2C_MasterReceiveDataIT(&i2c1_handle_rx_it, (u8*)&len_it, 1, 0x68, I2C_REP_START) != I2C_FREE);
		while(!rxCmplt);
		printf("Length: %u\n", len_it);

		// data
		rxCmplt = 0;
		while(I2C_MasterSendDataIT(&i2c1_handle_rx_it, (u8*)data_it, 1, 0x68, I2C_REP_START) != I2C_FREE);
		while(I2C_MasterReceiveDataIT(&i2c1_handle_rx_it, (u8*)rxBuffer_it, len_it, 0x68, I2C_NO_REP_START) != I2C_FREE);
		while(!rxCmplt);

		rxBuffer_it[len_it] = '\0';
		printf("Data: %s\n", rxBuffer_it);
	}
}

//void I2C_ApplicationEventCallBack(I2Cx_Handle_t* pI2Cx_Handle, u8 EventName) {
//	if(EventName == I2C_EV_TX_CMPLT) {
//		printf("Tx complete\n");
//	} else if(EventName == I2C_EV_RX_CMPLT) {
//		printf("Rx is complete\n");
//		rxCmplt = 1;
//	} else if(EventName == I2C_ERR_AF) {
//		printf("Error: Ack Failure\nReset the board\n");
//
//		pI2Cx_Handle->I2CState = I2C_FREE;
//		pI2Cx_Handle->TxLen = 0;
//		pI2Cx_Handle->pTxBuffer = NULL;
//
//		pI2Cx_Handle->pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
//	}
//}



