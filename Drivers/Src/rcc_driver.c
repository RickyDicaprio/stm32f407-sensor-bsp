/*
 * rcc_driver.c
 *
 *  Created on: Nov 29, 2026
 *      Author: rajat
 */


#include "rcc_driver.h"


u16 AHB_PreScalers[] = {2, 4, 8, 16, 32, 64, 128, 256, 512};
u8 APB_PreScalers[] = {2, 4, 8, 16};


/*
 * *******************************************************Clock Frequency Retrieval APIs******************************************************
 */

u32 RCC_GetPCLK1Value(void) {

	u8 clkSrc = (RCC->CFGR >> 2 & 0x3);
	u32 SystemClk;
	if(clkSrc == 0) { 			// HSI used as the system clock
		SystemClk = 16000000;
	} else if(clkSrc == 1) { 	// HSE used as the system clock
		SystemClk = 8000000;
	} else if(clkSrc == 2) {  	// PLL used as the system clock
		SystemClk = RCC_GetPLLOutputClock();
	}


	// Calculating the AHB PreScaler

	u8 ahbPreCheck = (RCC->CFGR >> 4 & 0xFF);
	u8 ahbp;
	if(ahbPreCheck < 8) {
		ahbp = 1;
	} else {
		ahbp = AHB_PreScalers[ahbPreCheck-8];
	}


	// Calculating the APB1 PreScaler

	u8 apb1PreCheck = (RCC->CFGR >> 10 & 0x7);
	u8 apb1p;
	if(apb1PreCheck < 4) {
		apb1p = 1;
	} else {
		apb1p = APB_PreScalers[apb1PreCheck-4];
	}


	return (SystemClk / ahbp) / apb1p;
}


u32 RCC_GetPCLK2Value(void) {
	u8 clkSrc = (RCC->CFGR >> 2 & 0x3);
	u32 SystemClk;
	if(clkSrc == 0) { // HSI is selected as the system clock.
		SystemClk = 16000000;
	} else if(clkSrc == 1) {
		SystemClk = 8000000;
	} else if(clkSrc == 2) {
		SystemClk = RCC_GetPLLOutputClock();
	}

	// Calculating the AHB PreScaler
	u8 ahbPreCheck = (RCC->CFGR >> 4 & 0xFF);
	u8 ahbp;
	if(ahbPreCheck < 8) {
		ahbp = 1;
	} else {
		ahbp = AHB_PreScalers[ahbPreCheck-8];
	}


	// Calculating the APB2 PreScaler

	u8 apb2PreCheck = (RCC->CFGR >> 13 & 0x7);
	u8 apb2p;
	if(apb2PreCheck < 4) {
		apb2p = 1;
	} else {
		apb2p = APB_PreScalers[apb2PreCheck-4];
	}


	return (SystemClk / ahbp) / apb2p;
}



u32 RCC_GetPLLOutputClock(void) {
	return 0;
}
