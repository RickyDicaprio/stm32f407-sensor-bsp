/*
 * BME_280.H
 *
 *  Created on: Dec 26, 2026
 *      Author: rajat
 */

#ifndef INC_BME_280_H_
#define INC_BME_280_H_

#include <stdint.h>
#include <i2c_driver.h>

#define CHIP_ID_ADDR	0xD0U


u8 BME_SensorConfirmation(I2Cx_TypeDef* pI2Cx);



#endif /* INC_BME_280_H_ */
