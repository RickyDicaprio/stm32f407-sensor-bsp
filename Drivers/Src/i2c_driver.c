/*
 * i2c_driver.c
 *
 *  Created on: Dec 14, 2026
 *      Author: rajat
 */

#include "i2c_driver.h"
#include "rcc_driver.h"

/*
 * ****************************************************Peripheral Clock Control****************************************************
 */


void I2C_PeriClockControl(I2Cx_TypeDef* pI2Cx, u8 EnorDi) {
	if(EnorDi == ENABLE) {
		if (pI2Cx == I2C1) 		{ I2C1_CLK_EN(); }
		else if (pI2Cx == I2C2) { I2C2_CLK_EN(); }
		else if (pI2Cx == I2C3) { I2C3_CLK_EN(); }
	} else {
		if (pI2Cx == I2C1) 		{ I2C1_CLK_DI(); }
		else if (pI2Cx == I2C2) { I2C2_CLK_DI(); }
		else if (pI2Cx == I2C3) { I2C3_CLK_DI(); }
	}
}

/*
 * *********************************************************Init & DeInit*********************************************************
 */

void I2C_Init(I2Cx_Handle_t* pI2Cx_Handle) {
	u32 pclk1 = RCC_GetPCLK1Value();

	// 1.configuring the FREQ field of the CR2 register
	pI2Cx_Handle->pI2Cx->CR2 &= ~(0x3FUL);
	pI2Cx_Handle->pI2Cx->CR2 |= (0x3FUL & (pclk1/1000000UL));

	// 2. CCR Calculations & TRISE
	u32 tempReg = 0;
	u16 ccr_value;
	if(pI2Cx_Handle->I2Cx_Config.SCLSpeed <= I2C_SPEED_SM) {
		// Standard Mode
		tempReg = 0;
		ccr_value = (pclk1/(2*pI2Cx_Handle->I2Cx_Config.SCLSpeed));
		tempReg |= (ccr_value & 0xFFF);

		// Configuring the TRISE register for standard mode
		pI2Cx_Handle->pI2Cx->TRISE = (pI2Cx_Handle->pI2Cx->CR2 & 0x3F) + 1;

	} else {
		// Fast Mode
		tempReg |= (1 << 15);
		tempReg |= (pI2Cx_Handle->I2Cx_Config.FMDutyCycle << 14);
		if(pI2Cx_Handle->I2Cx_Config.FMDutyCycle == I2C_FM_DUTY_2) {
			ccr_value = (pclk1/(3*pI2Cx_Handle->I2Cx_Config.SCLSpeed));
		} else {
			ccr_value = (pclk1/(25*pI2Cx_Handle->I2Cx_Config.SCLSpeed));
		}
		tempReg |= (ccr_value & 0xFFF);
		// Configuring the TRISE register for fast mode
		pI2Cx_Handle->pI2Cx->TRISE = ((((pclk1/1000000UL)*300)/1000UL) + 1) & 0x3F;
	}

	pI2Cx_Handle->pI2Cx->CCR = tempReg;


	// 3. Configuring the address mode & device address
	pI2Cx_Handle->pI2Cx->OAR1 = (1 << 14) | ((pI2Cx_Handle->I2Cx_Config.DeviceAddr & 0x7F) << 1);


	// 4. Acknowledgement Control, { Set this after the PE = 1 }

	I2C_PeripheralControl(pI2Cx_Handle->pI2Cx, ENABLE);

	if(pI2Cx_Handle->I2Cx_Config.ACKControl == I2C_ACK_E) {
		pI2Cx_Handle->pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
	} else {
		pI2Cx_Handle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
	}
}



void I2C_DeInit(I2Cx_TypeDef* pI2Cx) {
	if(pI2Cx == I2C1) { I2C1_RST(); }
	else if(pI2Cx == I2C2) { I2C2_RST(); }
	else if(pI2Cx == I2C3) { I2C3_RST(); }
}


/*
 * ***********************************************************Data Read & Write***********************************************************
 */
void I2C_MasterSendData(I2Cx_Handle_t* pI2Cx_Handle, u8* pTxBuffer, u32 Len, u8 SlaveAddr, u8 RepeatedStart) {
	// 1. Generating the start condition
	pI2Cx_Handle->pI2Cx->CR1 |= (1 << I2C_CR1_START);

	// 2. Wait until SB is set
	while(!I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_SB));


	// 3. Sent the slave address with the read/write bit i.e. 0 for write
	pI2Cx_Handle->pI2Cx->DR = (u8)((SlaveAddr << 1) & 0xFE);

	// 4. Confirming until ADDR = 1
	while(!I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_ADDR));

	// 5. Clearing the ADDR bit
	u32 tempReg = pI2Cx_Handle->pI2Cx->SR1;
	tempReg = pI2Cx_Handle->pI2Cx->SR2;
	(void)tempReg;

	// 6. Keep sending data until Len = 0
	while(Len > 0) {
		/* Check if the TxE = 1 */
		while(!I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_TXE));
		pI2Cx_Handle->pI2Cx->DR = *pTxBuffer;
		pTxBuffer++;
		Len--;
	}

	// 7. Generate the stop condition after TxE = 1 & BTF = 1
	while(!I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_TXE));
	while(!I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_BTF));

	// 8. Generating the stop condition
	if(RepeatedStart == I2C_NO_REP_START) pI2Cx_Handle->pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}

void I2C_MasterReceiveData(I2Cx_Handle_t* pI2Cx_Handle, u8* pRxBuffer, u32 Len, u8 SlaveAddr, u8 RepeatedStart) {
	// 1. Generating the start condition
	pI2Cx_Handle->pI2Cx->CR1 |= (1UL << I2C_CR1_START);

	// 2. Waiting until SB = 1
	while(!I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_SB));

	// 3. Sending the address with read/write bit i.e. 1 for read.
	pI2Cx_Handle->pI2Cx->DR = (u8)((SlaveAddr << 1) | 1UL);

	// 4. Wait here until ADDR = 1
	while(!I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_ADDR));

	// 5. if Len == 1
	if(Len == 1) {
		pI2Cx_Handle->pI2Cx->CR1 &= ~(1UL << I2C_CR1_ACK);

		u32 tempReg = pI2Cx_Handle->pI2Cx->SR1;
		tempReg = pI2Cx_Handle->pI2Cx->SR2;
		(void)tempReg;

		if(RepeatedStart == I2C_NO_REP_START) pI2Cx_Handle->pI2Cx->CR1 |= (1UL << I2C_CR1_STOP);

		while(!I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_RXNE));

		*pRxBuffer = (u8)pI2Cx_Handle->pI2Cx->DR;
	} else if(Len > 1) {

		u32 tempReg = pI2Cx_Handle->pI2Cx->SR1;
		tempReg = pI2Cx_Handle->pI2Cx->SR2;
		(void)tempReg;

		for(u32 i = Len; i > 0; i--) {

			while(!I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_RXNE));


			// for the second last byte we send NACK by disabling the ACK
			if(i == 2) {
				pI2Cx_Handle->pI2Cx->CR1 &= ~(1UL << I2C_CR1_ACK);

				// Generating the stop condition
				if(RepeatedStart == I2C_NO_REP_START) pI2Cx_Handle->pI2Cx->CR1 |= (1UL << I2C_CR1_STOP);
			}
			/*
			 * If an unrelated interrupt happens to fire right between reading DR and clearing ACK, the CPU gets pulled away while the I2C hardware keeps
			 * clocking in the final byte. If the ISR takes longer than ~22 µs (at 400 kHz), the final byte finishes before ACK is cleared,
			 * and the STM32 accidentally sends an ACK and requests an extra byte.
			 * Putting ACK = 0 and STOP = 1 just before reading DR (still after RxNE == 1) avoids that race condition while achieving the exact same
			 * hardware timing—because the clock doesn't resume until DR is actually read.
			 */
			*pRxBuffer = pI2Cx_Handle->pI2Cx->DR;
			pRxBuffer++;
		}
	}


	if(pI2Cx_Handle->I2Cx_Config.ACKControl == I2C_ACK_E) {
		pI2Cx_Handle->pI2Cx->CR1 |= (1UL << I2C_CR1_ACK);
	}
}


u8 I2C_MasterSendDataIT(I2Cx_Handle_t* pI2Cx_Handle, u8* pTxBuffer, u32 Len, u8 SlaveAddr, u8 RepeatedStart) {
	u8 busyState = pI2Cx_Handle->I2CState;

	if((busyState != I2C_BUSY_TX) && (busyState != I2C_BUSY_RX)) {
		pI2Cx_Handle->TxLen = Len;
		pI2Cx_Handle->I2CState = I2C_BUSY_TX;
		pI2Cx_Handle->RepeatedStart = RepeatedStart;
		pI2Cx_Handle->pTxBuffer = pTxBuffer;
		pI2Cx_Handle->DeviceAddr = SlaveAddr;

		// Enabling all the three bits together
		pI2Cx_Handle->pI2Cx->CR1 |= (1UL << I2C_CR1_START);
		pI2Cx_Handle->pI2Cx->CR2 |= (0x7UL << I2C_CR2_ITERREN);

	}

	return busyState;
}



u8 I2C_MasterReceiveDataIT(I2Cx_Handle_t* pI2Cx_Handle, u8* pRxBuffer, u32 Len, u8 SlaveAddr, u8 RepeatedStart) {
	u8 busyState = pI2Cx_Handle->I2CState;

	if((busyState != I2C_BUSY_TX) && (busyState != I2C_BUSY_RX)) {
		pI2Cx_Handle->RxLen = Len;
		pI2Cx_Handle->RxSize = Len;
		pI2Cx_Handle->I2CState = I2C_BUSY_RX;
		pI2Cx_Handle->RepeatedStart = RepeatedStart;
		pI2Cx_Handle->DeviceAddr = SlaveAddr;
		pI2Cx_Handle->pRxBuffer = pRxBuffer;

		// Enabling all the three bits together
		/*
		 * In the old order(i.e. enabling Interrupts before the start condition), enabling the interrupts fired the handler immediately,
		 * before START was requested. Nothing in the receive state clears those flags, so it re-entered forever and main never reached the START line.
		 */

		/*
		 * When you send `'l'` with a repeated start, no STOP is sent, so the flags `TXE` and `BTF` stay set after the byte has gone out.
		 * In your old code, the receive function enabled the interrupts before setting `START`. The interrupt fired at once because of those old flags,
		 * but the handler had nothing to do for them in the receive state, so it returned without clearing them. It then fired again and again,
		 * and the CPU never reached the line that sets `START`. In the new code, `START` is requested first. The handler may still fire a few times,
		 * but the hardware now sends the repeated start, which clears the old flags and sets `SB`. The handler then sends the slave address,
		 * and the read continues normally.
		 */
		pI2Cx_Handle->pI2Cx->CR1 |= (1UL << I2C_CR1_START);
		pI2Cx_Handle->pI2Cx->CR2 |= (0x7UL << I2C_CR2_ITERREN);

	}
	return busyState;
}


void I2C_SlaveSendData(I2Cx_TypeDef* pI2Cx, u8 data) {
	pI2Cx->DR = data;
}

u8 I2C_SlaveReceiveData(I2Cx_TypeDef* pI2Cx) {
	return (u8)pI2Cx->DR;
}


/*
 * ****************************************************IRQ Configuration and ISR Handling****************************************************
 */
void I2C_IRQEnOrDi(u8 IRQNumber, u8 EnorDi) {
	if(EnorDi == ENABLE) {
		NVIC->ISER[IRQNumber/32] |= (1UL << (IRQNumber%32));
	} else {
		NVIC->ICER[IRQNumber/32] = (1UL << (IRQNumber%32));
	}
}

void I2C_IRQPriorityConfig(u8 IRQNumber, u8 IRQPriority) {
	NVIC->IPR[IRQNumber/4] &= ~(0xFFUL << (IRQNumber%4)*8);
	NVIC->IPR[IRQNumber/4] |= (u32)((IRQPriority & 0x0FUL)<< 4) << ((IRQNumber%4)*8);
}




void I2C_EVNISRHandling(I2Cx_Handle_t* pI2Cx_Handle) {
	u32 temp1, temp2, temp3;

	temp1 = (pI2Cx_Handle->pI2Cx->CR2 >> I2C_CR2_ITEVTEN) & 1U;
	temp2 = (pI2Cx_Handle->pI2Cx->CR2 >> I2C_CR2_ITBUFEN) & 1U;

	// 1. Handling interrupt generated by the SB flag (only in master mode)
	temp3 = (pI2Cx_Handle->pI2Cx->SR1 >> I2C_SR1_SB) & 1U;
	if(temp1 && temp3) {
		// SB = 1
		// In this block we will execute the next step after start condition generation i.e. we will execute the address phase
		if(pI2Cx_Handle->I2CState == I2C_BUSY_TX) {
			// send write bit
			pI2Cx_Handle->pI2Cx->DR = (u8)((pI2Cx_Handle->DeviceAddr << 1U) & 0xFE);
		} else if(pI2Cx_Handle->I2CState == I2C_BUSY_RX){
			// send read bit
			pI2Cx_Handle->pI2Cx->DR = (u8)((pI2Cx_Handle->DeviceAddr << 1U) | 1UL);
		}
	}

	// 2. Handling interrupt generated by ADDR event
	//
	temp3 = (pI2Cx_Handle->pI2Cx->SR1 >> I2C_SR1_ADDR) & 1U;
	if(temp1 && temp3) {
		// ADDR = 1

		// Device is in Master mode
		if(I2C_GetSR2FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR2_MSL)) {
			if(pI2Cx_Handle->I2CState == I2C_BUSY_RX) {
				if(pI2Cx_Handle->RxSize == 1){
					pI2Cx_Handle->pI2Cx->CR1 &= ~(1UL << I2C_CR1_ACK);
				}
				u32 tempReg = pI2Cx_Handle->pI2Cx->SR1;
				tempReg = pI2Cx_Handle->pI2Cx->SR2;
				(void)tempReg;
			} else {
				// I2C is in TX
				u32 tempReg = pI2Cx_Handle->pI2Cx->SR1;
				tempReg = pI2Cx_Handle->pI2Cx->SR2;
				(void)tempReg;
			}
		} else { // Device is in slave mode
			u32 tempReg = pI2Cx_Handle->pI2Cx->SR1;
			tempReg = pI2Cx_Handle->pI2Cx->SR2;
			(void)tempReg;
		}
	}

	// 3. Handling interrupt generated by BTF event (Byte Transfer Finished)
	temp3 = (pI2Cx_Handle->pI2Cx->SR1 >> I2C_SR1_BTF) & 1;
	if(temp1 && temp3) {
		// BTF = 1
		if(pI2Cx_Handle->I2CState == I2C_BUSY_TX) {
			// TxE = 1
			if(I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_TXE)){
				if(pI2Cx_Handle->TxLen == 0) {
					// 1. Generate the stop condition
					if(pI2Cx_Handle->RepeatedStart == I2C_NO_REP_START) {
						pI2Cx_Handle->pI2Cx->CR1 |= (1UL << I2C_CR1_STOP);
					}
					// 2. Reset the member elements of the handle structure
					pI2Cx_Handle->pTxBuffer = NULL;
					pI2Cx_Handle->I2CState = I2C_FREE;
					// 3. Disabling the interrupt controll bits
					pI2Cx_Handle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
					pI2Cx_Handle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);
					// 4. Call the ApplicationCallBack
					I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_EV_TX_CMPLT);
				}
			}
		}
	}

	// 4. Handling interrupt generated by STOPF event(slave mode only)
	temp3 = (pI2Cx_Handle->pI2Cx->SR1 >> I2C_SR1_STOPF) & 1U;
	if(temp1 && temp3) {
		// STOPF = 1
		pI2Cx_Handle->pI2Cx->CR1 |= 0;
		I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_EV_STOPF);
	}

	// 5. Handling interrupt generated when TxE = 1
	temp3 = (pI2Cx_Handle->pI2Cx->SR1 >> I2C_SR1_TXE) & 1U;
	if(temp1 && temp2 && temp3) {
		// TxE = 1
		// Checking for device mode
		if(I2C_GetSR2FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR2_MSL)) {  ///// But the transmission can also be done in the slave mode right ???!!!
			if(pI2Cx_Handle->I2CState == I2C_BUSY_TX) {
				if(pI2Cx_Handle->TxLen > 0) {
					pI2Cx_Handle->pI2Cx->DR = *pI2Cx_Handle->pTxBuffer;
					pI2Cx_Handle->TxLen--;
					pI2Cx_Handle->pTxBuffer++;
				}
			}
		} else { // the device is in slave mode
			if(I2C_GetSR2FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR2_TRA)) {
				I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_EV_DATA_REQ);
			}
		}
	}


	// 6. Handling interrupt generated when RxNE = 1
	temp3 = (pI2Cx_Handle->pI2Cx->SR1 >> I2C_SR1_RXNE) & 1U;
	if(temp1 && temp2 && temp3) {
		// RxNE = 1

		// master mode
		if(I2C_GetSR2FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR2_MSL)) {
			if(pI2Cx_Handle->I2CState == I2C_BUSY_RX) {
				if(pI2Cx_Handle->RxSize == 1) {
					*pI2Cx_Handle->pRxBuffer = pI2Cx_Handle->pI2Cx->DR;
					pI2Cx_Handle->RxLen--;
				} else if(pI2Cx_Handle->RxSize > 1) {
					// 1. Disable the ACK when 2 bytes remain
					if(pI2Cx_Handle->RxLen == 2) {
						pI2Cx_Handle->pI2Cx->CR1 &= ~(1UL << I2C_CR1_ACK);
					}

					// 2. Store the value from the DR in the Rx Buffer
					*pI2Cx_Handle->pRxBuffer = pI2Cx_Handle->pI2Cx->DR;
					pI2Cx_Handle->RxLen--;
					pI2Cx_Handle->pRxBuffer++;
				}

				if(pI2Cx_Handle->RxLen == 0) {
					// 1. Generating the stop condition
					if(pI2Cx_Handle->RepeatedStart == I2C_NO_REP_START) {
						pI2Cx_Handle->pI2Cx->CR1 |= (1UL << I2C_CR1_STOP);
					}
					// 2. Disabling the interrupt controll bits
					pI2Cx_Handle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
					pI2Cx_Handle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

					// 3. Resetting the value of the handle structure
					pI2Cx_Handle->I2CState = I2C_FREE;
					pI2Cx_Handle->pRxBuffer = NULL;
					pI2Cx_Handle->RxSize = 0;
					if(pI2Cx_Handle->I2Cx_Config.ACKControl == I2C_ACK_E) {
						pI2Cx_Handle->pI2Cx->CR1 |= (1UL << I2C_CR1_ACK);
					}
					pI2Cx_Handle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
					pI2Cx_Handle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

					// 3. Call the Application Event
					I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_EV_RX_CMPLT);
				}

			}
		} else {
			// slave mode
			if(!I2C_GetSR2FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR2_TRA)) {
				I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_EV_DATA_RX);
			}
		}
	}
}


void I2C_ERRISRHandling(I2Cx_Handle_t* pI2Cx_Handle) {
	u32 temp1, temp2;

	temp1 = (pI2Cx_Handle->pI2Cx->CR2 >> I2C_CR2_ITERREN) & 1U;

	// 1. Handling interrupt generated by the BERR error.
	temp2 = I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_BERR);
	if(temp1 && temp2) {
		// BERR = 1
		// Clear the bus to clear the error flag
		pI2Cx_Handle->pI2Cx->SR1 &= ~(1 << I2C_SR1_BERR);
		// Call the Application Event Call Back function
		I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_ERR_BERR);
	}

	// 2. Handling interrupt generated by ARLO error
	temp2 = I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_ARLO);
	if(temp1 && temp2) {
		// ARLO = 1
		// Clear the bus to clear the error flag
		pI2Cx_Handle->pI2Cx->SR1 &= ~(1 << I2C_SR1_ARLO);
		// Call the Application Event Call Back function
		I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_ERR_ARLO);
	}

	// 3. Handling interrupt generated by AF error
	temp2 = I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_AF);
	if(temp1 && temp2) {
		// AF = 1
		// Clear the bus to clear the error flag
		pI2Cx_Handle->pI2Cx->SR1 &= ~(1 << I2C_SR1_AF);
		// Call the Application Event Call Back function
		I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_ERR_AF);
	}

	// 4. Handling interrupt generated by OVR error
	temp2 = I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_OVR);
	if(temp1 && temp2) {
		// OVR = 1
		// Clear the bus to clear the error flag
		pI2Cx_Handle->pI2Cx->SR1 &= ~(1 << I2C_SR1_OVR);
		// Call the Application Event Call Back function
		I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_ERR_OVR);
	}

	// 5. Handling interrupt generated by PEC error
	temp2 = I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_PECERR);
	if(temp1 && temp2) {
		// PECERROR = 1
		// Clear the bus to clear the error flag
		pI2Cx_Handle->pI2Cx->SR1 &= ~(1 << I2C_SR1_PECERR);
		// Call the Application Event Call Back function
		I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_ERR_PEC);
	}


	// 6. Handling interrupt generated by TIMEOUT error
	temp2 = I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_TIMEOUT);
	if(temp1 && temp2) {
		// TIMEOUT = 1
		// Clear the bus to clear the error flag
		pI2Cx_Handle->pI2Cx->SR1 &= ~(1 << I2C_SR1_TIMEOUT);
		// Call the Application Event Call Back function
		I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_ERR_TIMEOUT);
	}

	// 7. Handling interrupt generated when SMBALERT = 1
	temp2 = I2C_GetSR1FlagStatus(pI2Cx_Handle->pI2Cx, I2C_SR1_SMBALERT);
	if(temp1 && temp2) {
		// SMBALERT = 1
		// Clear the bus to clear the error flag
		pI2Cx_Handle->pI2Cx->SR1 &= ~(1 << I2C_SR1_SMBALERT);
		// Call the Application Event Call Back function
		I2C_ApplicationEventCallBack(pI2Cx_Handle, I2C_ERR_SMBALERT);
	}
}


/*
 * ****************************************************Other Peripheral control APIs****************************************************
 */
void I2C_PeripheralControl(I2Cx_TypeDef* pI2Cx, u8 EnorDi) {
	if(EnorDi == ENABLE) {
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	} else {
		pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
	}
}


u8 I2C_GetSR1FlagStatus(I2Cx_TypeDef* pI2Cx, u8 FlagName) {
	return (pI2Cx->SR1 >> FlagName) & 1U;
}

u8 I2C_GetSR2FlagStatus(I2Cx_TypeDef* pI2Cx, u8 FlagName) {
	return (pI2Cx->SR2 >> FlagName) & 1U;
}


void I2C_SlaveEnableDisableCallBackEvents(I2Cx_TypeDef* pI2Cx, u8 EnorDi) {
	if(EnorDi == ENABLE) {
		pI2Cx->CR2 |= ((1U << I2C_CR2_ITBUFEN) | (1U << I2C_CR2_ITEVTEN) | (1U << I2C_CR2_ITERREN));
	} else {
		pI2Cx->CR2 &= ~((1U << I2C_CR2_ITBUFEN) | (1U << I2C_CR2_ITEVTEN) | (1U << I2C_CR2_ITERREN));
	}
}

/*
 * ****************************************************Application Event Call Back****************************************************
 */


__attribute__((weak)) void I2C_ApplicationEventCallBack(I2Cx_Handle_t* pI2Cx_Handle, u8 EventName) {

}
