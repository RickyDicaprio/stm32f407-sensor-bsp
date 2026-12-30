
/*
 * bme_280.c
 *
 *  Created on: Dec 26, 2026
 *      Author: rajat
 */

#include "bme_280.h"


static u8 dig1[26], dig2[16];
static u8 dig1_addr = 0x88, dig2_addr = 0xE1;

static unsigned short dig_T1, dig_P1;
static signed short dig_T2, dig_T3, dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9, dig_H2, dig_H4, dig_H5;
static unsigned char dig_H1, dig_H3;
static signed char dig_H6;


static long signed int t_fine;

static long signed int BME280_compensate_T_int32(long signed int adc_T);
static long unsigned int BME280_compensate_P_int32(long signed int adc_P);
static long unsigned int BME280_compensate_H_int32(long signed int adc_H);

static long signed int BME280_compensate_T_int32(long signed int adc_T) {

	long signed int var1, var2, T;
	var1 = ((((adc_T>>3) - ((long signed int)dig_T1<<1))) * ((long signed int)dig_T2)) >> 11;
	var2 = (((((adc_T>>4) - ((long signed int)dig_T1)) * ((adc_T>>4) - ((long signed int)dig_T1)))>> 12) * ((long signed int)dig_T3)) >> 14;
	t_fine = var1 + var2;
	T = (t_fine * 5 + 128) >> 8;
	return T;
}

static long unsigned int BME280_compensate_P_int32(long signed int adc_P) {
	long signed int var1, var2;
	long unsigned int p;
	var1 = (((long signed int)t_fine)>>1) - (long signed int)64000;
	var2 = (((var1>>2) * (var1>>2)) >> 11 ) * ((long signed int)dig_P6);
	var2 = var2 + ((var1*((long signed int)dig_P5))<<1);
	var2 = (var2>>2)+(((long signed int)dig_P4)<<16);
	var1 = (((dig_P3 * (((var1>>2) * (var1>>2)) >> 13 )) >> 3) + ((((long signed int)dig_P2) * var1)>>1))>>18;
	var1 =((((32768+var1))*((long signed int)dig_P1))>>15);
	if (var1 == 0) {
		return 0; // avoid exception caused by division by zero
	}
	p = (((long unsigned int)(((long signed int)1048576)-adc_P)-(var2>>12)))*3125;
	if (p < 0x80000000) {
		p = (p << 1) / ((long unsigned int)var1);
	} else {
		p = (p / (long unsigned int)var1) * 2;
	}
	var1 = (((long signed int)dig_P9) * ((long signed int)(((p>>3) * (p>>3))>>13)))>>12;
	var2 = (((long signed int)(p>>2)) * ((long signed int)dig_P8))>>13;
	p = (long unsigned int)((long signed int)p + ((var1 + var2 + dig_P7) >> 4));
	return p;
}

static long unsigned int BME280_compensate_H_int32(long signed int adc_H) {
	long signed int v_x1_u32r;
	v_x1_u32r = (t_fine - ((long signed int)76800));
	v_x1_u32r = (((((adc_H << 14) - (((long signed int)dig_H4) << 20) - (((long signed int)dig_H5) *
				v_x1_u32r)) + ((long signed int)16384)) >> 15) * (((((((v_x1_u32r *
				((long signed int)dig_H6)) >> 10) * (((v_x1_u32r * ((long signed int)dig_H3)) >> 11) +
				((long signed int)32768))) >> 10) + ((long signed int)2097152)) * ((long signed int)dig_H2) + 8192) >> 14));

	v_x1_u32r = (v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) * ((long signed int)dig_H1)) >> 4));
	v_x1_u32r = (v_x1_u32r < 0 ? 0 : v_x1_u32r);
	v_x1_u32r = (v_x1_u32r > 419430400 ? 419430400 : v_x1_u32r);

	return (long unsigned int)(v_x1_u32r>>12);
}

void BME_I2CConnectionInit(I2Cx_Handle_t* pI2Cx_Handle_t) {

	// Button Interrupt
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



	GPIO_Handle_t bme280_gpio;
	memset(&bme280_gpio, 0, sizeof(bme280_gpio));
	bme280_gpio.pGPIOx = GPIOB;
	bme280_gpio.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
	bme280_gpio.GPIO_PinConfig.PinOPType = GPIO_OTYPE_OD;
	bme280_gpio.GPIO_PinConfig.PinOSpeed = GPIO_OSPEED_H;
	bme280_gpio.GPIO_PinConfig.PinPuPdControl = GPIO_PUPD_NONE;
	bme280_gpio.GPIO_PinConfig.PinAltFunction = GPIO_ALTFN_MODE_4;

	GPIO_PeriClockControl(bme280_gpio.pGPIOx, ENABLE);

	// PB8 -> SCL
	bme280_gpio.GPIO_PinConfig.PinNumber = GPIO_PIN_8;
	GPIO_Init(&bme280_gpio);
	// PB9 -> SDA
	bme280_gpio.GPIO_PinConfig.PinNumber = GPIO_PIN_9;
	GPIO_Init(&bme280_gpio);

	pI2Cx_Handle_t->pI2Cx = I2C1;
	pI2Cx_Handle_t->I2Cx_Config.SCLSpeed = I2C_SPEED_SM;
	pI2Cx_Handle_t->I2Cx_Config.AddrMode = I2C_ADDR_MODE_7;
	pI2Cx_Handle_t->I2Cx_Config.DeviceAddr = 0x61;
	pI2Cx_Handle_t->I2Cx_Config.ACKControl = I2C_ACK_E;
	pI2Cx_Handle_t->I2Cx_Config.FMDutyCycle = I2C_FM_DUTY_2;

	I2C_PeriClockControl(pI2Cx_Handle_t->pI2Cx, ENABLE);
	I2C_Init(pI2Cx_Handle_t);
}


bool BME_SensorConfirmation(I2Cx_Handle_t* pI2Cx_Handle_t) {
	u8 chip_id;
	u8 ID_reg = ID;
	I2C_MasterSendData(pI2Cx_Handle_t, &ID_reg, 1, DEVICE_ADDR, I2C_REP_START);
	I2C_MasterReceiveData(pI2Cx_Handle_t, &chip_id, 1, DEVICE_ADDR, I2C_REP_START);

	if(chip_id == CHIP_ID) {
		return true;
	}
	return false;
}

void BME_StoreCaliberationValues(I2Cx_Handle_t* pI2Cx_Handle_t) {
	I2C_MasterSendData(pI2Cx_Handle_t, &dig1_addr, 1, DEVICE_ADDR, I2C_REP_START);
	I2C_MasterReceiveData(pI2Cx_Handle_t, dig1, 26, DEVICE_ADDR, I2C_REP_START);

	I2C_MasterSendData(pI2Cx_Handle_t, &dig2_addr, 1, DEVICE_ADDR, I2C_REP_START);
	I2C_MasterReceiveData(pI2Cx_Handle_t, dig2, 16, DEVICE_ADDR, I2C_REP_START);



	dig_T1 = ((dig1[1] << 8) | dig1[0]) & 0xFFFF;
	dig_T2 = ((dig1[3] << 8) | dig1[2]) & 0xFFFF;
	dig_T3 = ((dig1[5] << 8) | dig1[4]) & 0xFFFF;

	dig_P1 = ((dig1[7] << 8) | dig1[6]) & 0xFFFF;
	dig_P2 = ((dig1[9] << 8) | dig1[8]) & 0xFFFF;
	dig_P3 = ((dig1[11] << 8) | dig1[10]) & 0xFFFF;
	dig_P4 = ((dig1[13] << 8) | dig1[12]) & 0xFFFF;
	dig_P5 = ((dig1[15] << 8) | dig1[14]) & 0xFFFF;
	dig_P6 = ((dig1[17] << 8) | dig1[16]) & 0xFFFF;
	dig_P7 = ((dig1[19] << 8) | dig1[18]) & 0xFFFF;
	dig_P8 = ((dig1[21] << 8) | dig1[20]) & 0xFFFF;
	dig_P9 = ((dig1[23] << 8) | dig1[22]) & 0xFFFF;

	dig_H1 = dig1[25];
	dig_H2 = ((dig2[1] << 8) | dig2[0]) & 0xFFFF;
	dig_H3 = dig2[2];
	dig_H4 = ((dig2[3] << 4) | (dig2[4] & 0x0F)) & 0xFFF;
	dig_H5 = ((dig2[5] << 4) | ((dig2[4] >> 4) & 0x0F)) & 0xFFF;
	dig_H6 = dig2[6];
}



void BME_ReadData(I2Cx_Handle_t* pI2Cx_Handle_t) {

	// 1. Configuring the config register
	u8 config[] = {CONFIG, 0b00001000};
	I2C_MasterSendData(pI2Cx_Handle_t, config, 2, DEVICE_ADDR, I2C_REP_START);

	// 2. Configuring ctrl_hum register using I2C
	u8 hum_ovr = 0b00000011;
	u8 ctrl_hum[] = {CTRL_HUM, hum_ovr};
	I2C_MasterSendData(pI2Cx_Handle_t, ctrl_hum, 2, DEVICE_ADDR, I2C_REP_START);

	// 3. Configuring the mode in the ctrl_meas register
	u8 mode = 0b01101111;
	u8 ctrl_meas[] = {CTRL_MEAS, mode};
	I2C_MasterSendData(pI2Cx_Handle_t, ctrl_meas, 2, DEVICE_ADDR, I2C_REP_START);

	// 4. Read the data from the registers
	u8 data[8];
	u8 srt = PRESS_MSB;
	I2C_MasterSendData(pI2Cx_Handle_t, &srt, 1, DEVICE_ADDR, I2C_REP_START);
	I2C_MasterReceiveData(pI2Cx_Handle_t, data, 8, DEVICE_ADDR, I2C_REP_START);


	// 5. Apply compensation formula and display the results
	 long signed int adc_T, adc_H, adc_P;

	 adc_T = ((data[3] << 12) | (data[4] << 4)| (data[5] >> 4)) & 0xFFFFF;
	 adc_P = ((data[0] << 12) | (data[1] << 4)| (data[2] >> 4)) & 0xFFFFF;
	 adc_H = ((data[6] << 8) | data[7]) & 0xFFFF;

	 long signed int temp_data = BME280_compensate_T_int32(adc_T);
	 long unsigned int pressure_data = BME280_compensate_P_int32(adc_P);
	 long unsigned int humidity_data = BME280_compensate_H_int32(adc_H);


	 printf("Temp: %ld.%02ld C\t"
	        "Pressure: %lu.%02lu hPa\t"
	        "Humidity: %lu.%02lu %%\t\n",
	        temp_data / 100, (temp_data % 100),
	        pressure_data / 100, (pressure_data % 100),
	        humidity_data / 1024, ((humidity_data % 1024) * 100) / 1024);

//	 for(__IO u32 i = 0; i < 1000000; i++);
}











