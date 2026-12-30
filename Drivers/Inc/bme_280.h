/*
 * BME_280.H
 *
 *  Created on: Dec 26, 2026
 *      Author: rajat
 */

#ifndef INC_BME_280_H_
#define INC_BME_280_H_

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "i2c_driver.h"
#include "gpio_driver.h"


//typedef struct {
//
//} BME280_Handle_t;
//







/************************************************* Device Addresse *************************************************/
#define DEVICE_ADDR		0x77U


/************************************************* Register Addresses *************************************************/
#define HUM_LSB	        0xFEU
#define HUM_MSB         0xFDU
#define TEMP_XLSB       0xFCU
#define TEMP_LSB        0xFBU
#define TEMP_MSB        0xFAU
#define PRESS_XLSB      0xF9U
#define PRESS_LSB       0xF8U
#define PRESS_MSB       0xF7U
#define CONFIG          0xF5U
#define CTRL_MEAS       0xF4U
#define STATUS          0xF3U
#define CTRL_HUM        0xF2U
#define RESET           0xE0U
#define ID              0xD0U

/************************************************* Register Read Values *************************************************/
#define CHIP_ID         0x60

/************************************************* Register Write Values *************************************************/
#define RESET_WRITE_VAL   0xB6



/************************************************* Humidity Oversampling values (for OxF4 ctrl_hum)*************************************************/
#define HUM_OVR_1		1U
#define HUM_OVR_2		2U
#define HUM_OVR_4		3U
#define HUM_OVR_8		4U
#define HUM_OVR_16		5U





/* *****************************************************************************************
 *                               APIs supported by this driver                             *
 *******************************************************************************************/


/************************************************* Chip Confirmation & Reset *************************************************/
void BME_I2CConnectionInit(I2Cx_Handle_t* pI2Cx_Handle_t);

/************************************************* Chip Confirmation & Reset *************************************************/
void BME_ChipReset(I2Cx_TypeDef* pI2Cx, u8 RepeatedStart);
bool BME_SensorConfirmation(I2Cx_Handle_t* pI2Cx_Handle_t);

void BME_StoreCaliberationValues(I2Cx_Handle_t* pI2Cx_Handle_t);

/************************************************* Read APIs **********************************************/
void BME_ReadData(I2Cx_Handle_t* pI2Cx_Handle_t);



#endif /* INC_BME_280_H_ */
