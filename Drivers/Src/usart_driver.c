/*
- usart_driver.c
 *
-  Created on: Oct 25, 2026
-      Author: rajat
 */


#include "usart_driver.h"
#include "rcc_driver.h"


/*
- ****************************************************Peripheral Clock Control****************************************************
 */

void USART_PeriClockControl(USARTx_TypeDef* pUSARTx, u8 EnOrDi) {
	if(EnOrDi == ENABLE) {
		if(pUSARTx == USART1) 		{ USART1_CLK_EN(); }
		else if(pUSARTx == USART2) 	{ USART2_CLK_EN(); }
		else if(pUSARTx == USART3) 	{ USART3_CLK_EN(); }
		else if(pUSARTx == UART4) 	{ UART4_CLK_EN();  }
		else if(pUSARTx == UART5) 	{ UART5_CLK_EN();  }
		else if(pUSARTx == USART6) 	{ USART6_CLK_EN(); }
	} else {
		if(pUSARTx == USART1) 		{ USART1_CLK_DI(); }
		else if(pUSARTx == USART2) 	{ USART2_CLK_DI(); }
		else if(pUSARTx == USART3) 	{ USART3_CLK_DI(); }
		else if(pUSARTx == UART4)	{ UART4_CLK_DI();  }
		else if(pUSARTx == UART5) 	{ UART5_CLK_DI();  }
		else if(pUSARTx == USART6) 	{ USART6_CLK_DI(); }
	}
}





/*
- *********************************************************Init & DeInit*********************************************************
 */

void USART_SetBaudRate(USARTx_TypeDef *pUSARTx, u32 BaudRate) {
	u32 PCLKx;
	if(pUSARTx == USART1 || pUSARTx == USART6) {
		PCLKx = RCC_GetPCLK2Value();	// USART1 and USART6 are on the apb2 bus
	} else {
		PCLKx = RCC_GetPCLK1Value();
	}

	u16 F_Part, M_Part;
	// Getting the OVER8 bit from the CR1 register
	u8 OVER8 = ((pUSARTx->CR[0] >> 15) & 1);

	// Computing the USARTDIV by precalculating it by 100 for easy mantissa and fractional part extraction
	u32 usartDiv = (PCLKx * 100)/(8 * (2-OVER8) * BaudRate);


	M_Part = usartDiv/100;

	// Rouding off the Fractional part as we calculate it.
	F_Part = (((usartDiv - (M_Part*100)) * 8 * (2-OVER8)) + 50)/100;

	// For this refer the note on page 973 in the reference manual
	F_Part = (OVER8 == 0 ? (F_Part & 0x0F) : (F_Part & 0x07));


	pUSARTx->BRR = ((M_Part << 4) | (F_Part));
}




void USART_Init(USARTx_Handle_t *pUSARTx_Handle) {
//	USART_PeriClockControl(pUSARTx_Handle->pUSARTx, ENABLE); // we can do this in the driver code as well

	/********************************* Configuration of CR1 ***************************************/

	// 1. Mode Configuration
	if(pUSARTx_Handle->USARTx_Config.Mode == USART_MODE_RX) {
		// USART Rx Mode
		pUSARTx_Handle->pUSARTx->CR[0] |= (1 << 2);
	} else if(pUSARTx_Handle->USARTx_Config.Mode == USART_MODE_TX){
		// USART Tx Mode
		pUSARTx_Handle->pUSARTx->CR[0] |= (1 << 3);
	} else {
		// USART Rx and Tx Mode
		pUSARTx_Handle->pUSARTx->CR[0] |= (1 << 2) | (1 << 3);
	}


	// 2. Word Length Configuration
	pUSARTx_Handle->pUSARTx->CR[0] &= ~(1 << 12);
	pUSARTx_Handle->pUSARTx->CR[0] |= (pUSARTx_Handle->USARTx_Config.WordLength << 12);

	// 3. Parity Control Configuration
	if(pUSARTx_Handle->USARTx_Config.ParityControl == USART_PARITY_DI) {
		pUSARTx_Handle->pUSARTx->CR[0] &= ~(1 << 10);
	} else if(pUSARTx_Handle->USARTx_Config.ParityControl == USART_PARITY_EVEN){
		pUSARTx_Handle->pUSARTx->CR[0] |= (1 << 10);
		pUSARTx_Handle->pUSARTx->CR[0] &= ~(1 << 9);
	} else if(pUSARTx_Handle->USARTx_Config.ParityControl == USART_PARITY_ODD) {
		pUSARTx_Handle->pUSARTx->CR[0] |= (1 << 10);
		pUSARTx_Handle->pUSARTx->CR[0] |= (1 << 9);
	}


	/********************************* Configuration of CR2 ***************************************/
	// 4. Stop bits configuration

	pUSARTx_Handle->pUSARTx->CR[1] &= ~(0x3 << 12);
	pUSARTx_Handle->pUSARTx->CR[1] |= (pUSARTx_Handle->USARTx_Config.NoOfStopBits << 12);


	/********************************* Configuration of CR3 ***************************************/
	// 5. Hardware Flow Control Configuration

	pUSARTx_Handle->pUSARTx->CR[2] &= ~(0x3 << 8);
	pUSARTx_Handle->pUSARTx->CR[2] |= (pUSARTx_Handle->USARTx_Config.HWFlowControl << 8);

	/********************************* Configuration of BRR ***************************************/
	// 6. Baud Rate Configuration

	USART_SetBaudRate(pUSARTx_Handle->pUSARTx, pUSARTx_Handle->USARTx_Config.BaudRate);

}




void USART_DeInit(USARTx_Handle_t *pUSARTx) {
	if(pUSARTx == USART1) {
		USART1_RST();
	} else if(pUSARTx == USART2) {
		USART2_RST();
	} else if(pUSARTx == USART3) {
		USART3_RST();
	} else if(pUSARTx == UART4) {
		UART4_RST();
	} else if(pUSARTx == UART5) {
		UART5_RST();
	} else if(pUSARTx == USART6) {
		USART6_RST();
	}
}




/*
- ***********************************************************Data Read & Write***********************************************************
 */


void USART_SendData(USARTx_Handle_t *pUSARTx_Handle, u8 *pTxBuffer, u32 Len) {


   // Loop over until "Len" number of bytes are transferred
	for(u32 i = 0 ; i < Len; i++) {
		/*
		 *	TXE bit is set by hardware and it indicates, data has been moved from TDR to the shift register and the data transmission has started.
		 *	The TDR register is empty.
		 *	The next data can be written in the USART_DR register without overwriting the previous data.
		 */
		while(!USART_GetFlagStatus(pUSARTx_Handle->pUSARTx,  USART_SR_TXE)); // wait here if TXE = 0 .i.e data is being written to the DR.

         // Check the USART_WordLength for 9BIT or 8BIT in a frame
		if(pUSARTx_Handle->USARTx_Config.WordLength == USART_WORDLEN_9) {
			// if 9BIT, load the DR with 2bytes masking the bits other than first 9 bits
			pUSARTx_Handle->pUSARTx->DR = (*((u16*)pTxBuffer) & (u16)0x01FF);

			// check for parity bit
			if(pUSARTx_Handle->USARTx_Config.ParityControl == USART_PARITY_DI) {
				// No parity is used in this transfer. so, 9bits of user data will be sent
				pTxBuffer += 2;
			}
			else {
				//Parity is enabled so 8 bits will be sent
				//The 9th bit will be replaced by the parity bit by the hardware
				pTxBuffer++;
			}
		}
		else {
			// This is 8bit data transfer
			pUSARTx_Handle->pUSARTx->DR = (*pTxBuffer  & (u8)0xFF);
			pTxBuffer++;
		}
	}

	//Wait here till TC flag is set in the SR
	while(!USART_GetFlagStatus(pUSARTx_Handle->pUSARTx, USART_SR_TC));
}




void USART_RecieveData(USARTx_Handle_t* pUSARTx_Handle, u8 *pRxBuffer, u32 Len) {
	for(u32 i = 0; i < Len; i++) {
		// Wait until the data is being recieved i.e. wait until the RXNE bit is set.
		while(!USART_GetFlagStatus(pUSARTx_Handle->pUSARTx, USART_SR_RXNE));

		// 9 Bit word length
		if(pUSARTx_Handle->USARTx_Config.WordLength == USART_WORDLEN_9) {
			if(pUSARTx_Handle->USARTx_Config.ParityControl == USART_PARITY_DI) {
				*((u16*)pRxBuffer) = (pUSARTx_Handle->pUSARTx->DR & (u16)0x1FF);
				pRxBuffer += 2;
			} else {
				*pRxBuffer = pUSARTx_Handle->pUSARTx->DR & (u8)0xFF;
				pRxBuffer++;
			}
		} else { // 8 Bit word length
			if(pUSARTx_Handle->USARTx_Config.ParityControl == USART_PARITY_DI) {
				*pRxBuffer = pUSARTx_Handle->pUSARTx->DR & (u8)0xFF;
			} else {
				*pRxBuffer = pUSARTx_Handle->pUSARTx->DR & (u8)0x7F;
			}
			pRxBuffer++;
		}
	}
}




u8 USART_SendDataIT(USARTx_Handle_t* pUSARTx_Handle, u8 *pTxBuffer, u32 Len) {
	u8 state = pUSARTx_Handle->TxState;

	if(state != USART_BUSY_TX) {
		pUSARTx_Handle->pTxBuffer = pTxBuffer;
		pUSARTx_Handle->TxLen = Len;


		pUSARTx_Handle->pUSARTx->CR[0] |= (1 << USART_CR1_TCIE);

		pUSARTx_Handle->pUSARTx->CR[0] |= (1 << USART_CR1_TXEIE);
	}
	return state;
}




u8 USART_RecieveDataIT(USARTx_Handle_t* pUSARTx_Handle, u8 *pRxBuffer, u32 Len) {
	u8 state = pUSARTx_Handle->RxState;

	if(state != USART_BUSY_RX) {
		pUSARTx_Handle->pRxBuffer = pRxBuffer;
		pUSARTx_Handle->RxLen = Len;

		pUSARTx_Handle->RxState = USART_BUSY_RX;

		pUSARTx_Handle->pUSARTx->CR[0] |= (1 << USART_CR1_RXNEIE);

	}
	return state;
}


/*
- ****************************************************IRQ Configuration and ISR Handling****************************************************
 */

void USART_IRQPriorityConfig(u8 IRQNumber, u32 IRQPriority) {
	NVIC->IPR[IRQNumber/4] &= ~(0xFFUL << (IRQNumber%4)*8);
	NVIC->IPR[IRQNumber/4] |= ((IRQPriority << 4) << (IRQNumber%4)*8);
}




void USART_IRQInterruptConfig(u8 IRQNumber, u8 EnorDi) {
	if(EnorDi == ENABLE) {
		NVIC->ISER[IRQNumber/32] |= (1UL << (IRQNumber%32));
	} else {
		NVIC->ICER[IRQNumber/32] |= (1UL << (IRQNumber%32));
	}
}








void USART_IRQHandling(USARTx_Handle_t *pUSARTx_Handle) {
	// 1. Check the TC and TCIE (Transmission Complete Flag)
	u8 temp1 = 1UL & (pUSARTx_Handle->pUSARTx->SR >> USART_SR_TC);
	u8 temp2 = 1UL & (pUSARTx_Handle->pUSARTx->CR[0] >> USART_CR1_TCIE);

	if(temp1 && temp2 && (pUSARTx_Handle->TxLen == 0) && (pUSARTx_Handle->TxState == USART_BUSY_TX)) {
		pUSARTx_Handle->pUSARTx->SR &= ~(1 << USART_SR_TC);
		pUSARTx_Handle->TxLen = 0;
		pUSARTx_Handle->TxState = USART_READY;
		pUSARTx_Handle->pTxBuffer = NULL;
		USART_ApplicationEventCallback(pUSARTx_Handle, USART_EVENT_TX_CMPLT);
	}

	// 2. TXE and TXEIE
	temp1 = 1UL & (pUSARTx_Handle->pUSARTx->SR >> USART_SR_TXE);
	temp2 = 1UL & (pUSARTx_Handle->pUSARTx->CR[0] >> USART_CR1_TXEIE);

	if(pUSARTx_Handle->TxLen > 0) {  // if the Len > 0
		if(pUSARTx_Handle->USARTx_Config.WordLength == USART_WORDLEN_9) {
			// if 9BIT, load the DR with 2bytes masking the bits other than first 9 bits
			pUSARTx_Handle->pUSARTx->DR = (*((u16*)pUSARTx_Handle->pTxBuffer) & (u16)0x01FF);

			// check for parity bit
			if(pUSARTx_Handle->USARTx_Config.ParityControl == USART_PARITY_DI) {
				// No parity is used in this transfer. so, 9bits of user data will be sent
				pUSARTx_Handle->pTxBuffer += 2;
			} else {
				//Parity is enabled so 8 bits will be sent
				//The 9th bit will be replaced by the parity bit by the hardware
				pUSARTx_Handle->pTxBuffer++;
			}
		} else {
			// This is 8bit data transfer
			pUSARTx_Handle->pUSARTx->DR = (*pUSARTx_Handle->pTxBuffer  & (u8)0xFF);
			pUSARTx_Handle->pTxBuffer++;
		}
	} else { // if the Len == 0
		pUSARTx_Handle->pUSARTx->CR[0] &= ~(1 << USART_CR1_TXEIE);
	}



	// 3. RXNE and RXNEIE

	temp1 = 1UL & (pUSARTx_Handle->pUSARTx->SR >> USART_SR_RXNE);
	temp2 = 1UL & (pUSARTx_Handle->pUSARTx->SR >> USART_CR1_RXNEIE);

	if(pUSARTx_Handle->RxLen > 0) {
		if(pUSARTx_Handle->USARTx_Config.WordLength == USART_WORDLEN_9) {
			if(pUSARTx_Handle->USARTx_Config.ParityControl == USART_PARITY_DI) {
				*((u16*)pUSARTx_Handle->pRxBuffer) = (pUSARTx_Handle->pUSARTx->DR & (u16)0x1FF);
				pUSARTx_Handle->pRxBuffer += 2;
				pUSARTx_Handle->RxLen -= 2;
			} else {
				*pUSARTx_Handle->pRxBuffer = pUSARTx_Handle->pUSARTx->DR & (u8)0xFF;
				pUSARTx_Handle->pRxBuffer++;
				pUSARTx_Handle->RxLen--;
			}
		} else { // 8 Bit word length
			if(pUSARTx_Handle->USARTx_Config.ParityControl == USART_PARITY_DI) {
				*pUSARTx_Handle->pRxBuffer = pUSARTx_Handle->pUSARTx->DR & (u8)0xFF;
			} else {
				*pUSARTx_Handle->pRxBuffer = pUSARTx_Handle->pUSARTx->DR & (u8)0x7F;
			}
			pUSARTx_Handle->pRxBuffer++;
			pUSARTx_Handle->RxLen--;
		}
	}

	if(pUSARTx_Handle->RxLen == 0) {
		pUSARTx_Handle->pUSARTx->CR[0] &= ~(1 << USART_CR1_RXNEIE);
		pUSARTx_Handle->RxState = USART_READY;
		pUSARTx_Handle->pRxBuffer = NULL;
		USART_ApplicationEventCallback(pUSARTx_Handle, USART_EVENT_RX_CMPLT);
	}
}


/*
- ****************************************************Other Peripheral control APIs****************************************************
 */

void USART_PeripheralControl(USARTx_TypeDef *pUSARTx, u8 EnOrDi) {
    if(EnOrDi == ENABLE) {
        pUSARTx->CR[0] |= (1 << 13);  // Set UE (USART Enable) bit
    } else {
        pUSARTx->CR[0] &= ~(1 << 13); // Clear UE bit
    }
}




u8 USART_GetFlagStatus(USARTx_TypeDef *pUSARTx, u8 FlagName) {
	if(FlagName == USART_SR_PE) {
		return (pUSARTx->SR >> USART_SR_PE) & 1;
	} else if(FlagName == USART_SR_FE) {
		return (pUSARTx->SR >> USART_SR_FE) & 1;
	} else if(FlagName == USART_SR_NF) {
		return (pUSARTx->SR >> USART_SR_NF) & 1;
	} else if(FlagName == USART_SR_ORE) {
		return (pUSARTx->SR >> USART_SR_ORE) & 1;
	} else if(FlagName == USART_SR_IDLE) {
		return (pUSARTx->SR >> USART_SR_IDLE) & 1;
	} else if(FlagName == USART_SR_RXNE) {
		return (pUSARTx->SR >> USART_SR_RXNE) & 1;
	} else if(FlagName == USART_SR_TC) {
		return (pUSARTx->SR >> USART_SR_TC) & 1;
	} else if(FlagName == USART_SR_TXE) {
		return (pUSARTx->SR >> USART_SR_TXE) & 1;
	} else if(FlagName == USART_SR_LBD) {
		return (pUSARTx->SR >> USART_SR_LBD) & 1;
	} else if(FlagName == USART_SR_CTS) {
		return (pUSARTx->SR >> USART_SR_CTS) & 1;
	}
	return 0;
}


/*
- ****************************************************Application Event Call Back****************************************************
 */

__attribute__((weak)) void USART_ApplicationEventCallback(USARTx_Handle_t *pUSARTHandle,u8 EventName) {

}
