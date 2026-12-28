///*
// * 013i2c_slave_tx.c
// *
// *  Created on: Dec 26, 2026
// *      Author: rajat
// */
//
//#include <stdio.h>
//#include <string.h>
//
//#include "gpio_driver.h"
//#include "i2c_driver.h"
//
//
//#define SLAVE_ADDR 	0x68
//extern void i2c1_slave_rx(void);
//
//
//char txBuff[310] =
//		"Here is a \n"
//		;
//u8 commandCode;
//u8 Cnt = 0;
//
//I2Cx_Handle_t i2c1_slave_rcv;
//
//void I2C1_GPIOInitRxSl() {
//	GPIO_Handle_t i2c1_gpio;
//	memset(&i2c1_gpio, 0, sizeof(i2c1_gpio));
//	i2c1_gpio.pGPIOx = GPIOB;
//	i2c1_gpio.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
//	i2c1_gpio.GPIO_PinConfig.PinOPType = GPIO_OTYPE_OD;
//	i2c1_gpio.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;
//	i2c1_gpio.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
//	i2c1_gpio.GPIO_PinConfig.PinAltFunction = GPIO_ALTFN_MODE_4;
//
//	GPIO_PeriClockControl(i2c1_gpio.pGPIOx, ENABLE);
//
//	// PB6 -> SCL
//	i2c1_gpio.GPIO_PinConfig.PinNumber = GPIO_PIN_6;
//	GPIO_Init(&i2c1_gpio);
//	// PB7 -> SDA
//	i2c1_gpio.GPIO_PinConfig.PinNumber = GPIO_PIN_7;
//	GPIO_Init(&i2c1_gpio);
//}
//
//void I2C1_InitRxSl() {
//	i2c1_slave_rcv.pI2Cx = I2C1;
//	i2c1_slave_rcv.I2Cx_Config.SCLSpeed = I2C_SPEED_SM;
//	i2c1_slave_rcv.I2Cx_Config.AddrMode = I2C_ADDR_MODE_7;
//	i2c1_slave_rcv.I2Cx_Config.DeviceAddr = SLAVE_ADDR;
//	i2c1_slave_rcv.I2Cx_Config.ACKControl = I2C_ACK_E;
//	i2c1_slave_rcv.I2Cx_Config.FMDutyCycle = I2C_FM_DUTY_2;
//
//	I2C_PeriClockControl(i2c1_slave_rcv.pI2Cx, ENABLE);
//	I2C_Init(&i2c1_slave_rcv);
//}
//
//void GPIO_ButtonPD9InitRxSl() {
//	// PD9 will be configured as button interrupt
//
//	GPIO_Handle_t GpioBtn;
//	memset(&GpioBtn, 0, sizeof(GpioBtn));
//	GpioBtn.pGPIOx = GPIOD;
//	GpioBtn.GPIO_PinConfig.PinNumber = GPIO_PIN_9;
//	GpioBtn.GPIO_PinConfig.PinMode = GPIO_MODE_IT_RT;
//	GpioBtn.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
//
//	GPIO_PeriClockControl(GpioBtn.pGPIOx, ENABLE);
//	GPIO_Init(&GpioBtn);
//
//	GPIO_IRQPriorityConfig(IRQ_NO_EXTI9_5, 15);
//	GPIO_IRQEnOrDi(IRQ_NO_EXTI9_5, ENABLE);
//}
//
//
//void I2C1_EV_IRQHandler() {
//	I2C_EVNISRHandling(&i2c1_slave_rcv);
//}
//
//void I2C1_ER_IRQHandler() {
//	I2C_ERRISRHandling(&i2c1_slave_rcv);
//}
//
//void i2c_slave_tx(void) {
//	printf("Application is running\n");
//
//	GPIO_ButtonPD9InitRxSl();
//	I2C1_GPIOInitRxSl();
//	I2C1_InitRxSl();
//
//	I2C_IRQEnOrDi(IRQ_NO_I2C1_EV, ENABLE);
//	I2C_IRQEnOrDi(IRQ_NO_I2C1_ER, ENABLE);
//
//	I2C_SlaveEnableDisableCallBackEvents(i2c1_slave_rcv.pI2Cx, ENABLE);
//
//	while(1);
//}
//
//void I2C_ApplicationEventCallBack(I2Cx_Handle_t* pI2Cx_Handle, u8 EventName) {
//	if(EventName == I2C_EV_DATA_REQ) {
//		// Slave has to send data
//		if(commandCode == 'l') {
//			I2C_SlaveSendData(pI2Cx_Handle->pI2Cx, strlen((char *)txBuff));
//		} else if(commandCode == 'd') {
//			I2C_SlaveSendData(pI2Cx_Handle->pI2Cx, txBuff[Cnt++]);
//		}
//	} else if(EventName == I2C_EV_DATA_RX) {
//		// Slave has to read data
//		commandCode = I2C_SlaveReceiveData(pI2Cx_Handle->pI2Cx);
//	} else if(EventName == I2C_ERR_AF) {
//		// Master doesn't need more data
//		commandCode = 0xff;
//		Cnt = 0;
//	} else if(EventName == I2C_EV_STOPF) {
//		// Only during slave reception. Master has ended communication with slave
//	}
//}
//
//
//
