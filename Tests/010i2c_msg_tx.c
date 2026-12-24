/*
 * 010i2c_msg_tx.c
 *
 *  Created on: Dec 20, 2026
 *      Author: rajat
 */

#include <string.h>

#include "i2c_driver.h"
#include "gpio_driver.h"

extern void i2c_msg_tx();

u8 someData[] = "Hello World";
__IO u8 transmitData = 0;

I2Cx_Handle_t i2c1_handle_tx;

void I2C1_GPIOInitTx(){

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

void I2C1_InitTx() {

	i2c1_handle_tx.pI2Cx = I2C1;
	i2c1_handle_tx.I2Cx_Config.SCLSpeed = I2C_SPEED_SM;
	i2c1_handle_tx.I2Cx_Config.AddrMode = I2C_ADDR_MODE_7;
	i2c1_handle_tx.I2Cx_Config.DeviceAddr = 0x61;
	i2c1_handle_tx.I2Cx_Config.ACKControl = I2C_ACK_E;
	i2c1_handle_tx.I2Cx_Config.FMDutyCycle = I2C_FM_DUTY_2;

	I2C_PeriClockControl(i2c1_handle_tx.pI2Cx, ENABLE);
	I2C_Init(&i2c1_handle_tx);
}

void GPIO_ButtonPD9InitTx() {
	// PD9 will be configured as button interrupt

	GPIO_Handle_t GpioBtn;
	memset(&GpioBtn, 0, sizeof(GpioBtn));
	GpioBtn.pGPIOx = GPIOD;
	GpioBtn.GPIO_PinConfig.PinNumber = GPIO_PIN_9;
	GpioBtn.GPIO_PinConfig.PinMode = GPIO_MODE_IT_FT;
	GpioBtn.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_PU;

	GPIO_PeriClockControl(GpioBtn.pGPIOx, ENABLE);
	GPIO_Init(&GpioBtn);

	GPIO_IRQPriorityConfig(IRQ_NO_EXTI9_5, 15);
	GPIO_IRQEnOrDi(IRQ_NO_EXTI9_5, ENABLE);
}

//void EXTI9_5_IRQHandler(void) {
//	GPIO_ISRHandling(GPIO_PIN_9);
//	transmitData = 1;
//}

void i2c_msg_tx() {
	GPIO_ButtonPD9InitTx();

	I2C1_GPIOInitTx();

	I2C1_InitTx();

	// Enabling the Peripheral is done in the I2C_Init API
	while(1) {
		while(transmitData == 0);
		for(__IO u32 i = 0; i < 400000; i++); // for button de-bounce
		transmitData = 0;

		I2C_MasterSendData(&i2c1_handle_tx, someData, strlen((char*)someData), 0x68, I2C_NO_REP_START);
	}
}


