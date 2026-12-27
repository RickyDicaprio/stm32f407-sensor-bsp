/*
 * rcc_driver.h
 *
 *  Created on: Nov 29, 2026
 *      Author: rajat
 */

#ifndef INC_RCC_DRIVER_H_
#define INC_RCC_DRIVER_H_


#include "stm32f407xx.h"

/* *****************************************************************************************
 *                               APIs supported by this driver                             *
 *******************************************************************************************/

/*
 * *******************************************************Clock Frequency Retrieval APIs******************************************************
 */

/**
 * @fn          - RCC_GetPCLK1Value
 * @brief       - Calculates and returns the current APB1 peripheral clock frequency (PCLK1)
 * @return      - APB1 clock frequency in Hz
 */
u32 RCC_GetPCLK1Value(void);

/**
 * @fn          - RCC_GetPCLK2Value
 * @brief       - Calculates and returns the current APB2 peripheral clock frequency (PCLK2)
 * @return      - APB2 clock frequency in Hz
 */
u32 RCC_GetPCLK2Value(void);

/**
 * @fn          - RCC_GetPLLOutputClock
 * @brief       - Calculates and returns the current PLL output clock frequency
 * @return      - PLL output clock frequency in Hz
 */
u32 RCC_GetPLLOutputClock(void);


#endif /* INC_RCC_DRIVER_H_ */
