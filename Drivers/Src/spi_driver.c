/*
 * spi_driver.c
 *
 *  Created on: Dec 2, 2026
 *      Author: rajat
 */


#include "spi_driver.h"


/*
 * ****************************************************Peripheral Clock Control****************************************************
 */
void SPI_PeriClockControl(SPIx_TypeDef *pSPIx, u8 EnorDi) {
    if(EnorDi == ENABLE) {
        if(pSPIx == SPI1){
        	SPI1_CLK_EN();
        } else if(pSPIx == SPI2) {
        	SPI2_CLK_EN();
        } else if(pSPIx == SPI3) {
        	SPI3_CLK_EN();
        }
    } else {
        if(pSPIx == SPI1){
        	SPI1_CLK_DI();
        } else if(pSPIx == SPI2) {
        	SPI2_CLK_DI();
        } else if(pSPIx == SPI3) {
        	SPI3_CLK_DI();
        }
    }
}


/*
 * *********************************************************Init & DeInit*********************************************************
 */
void SPI_Init(SPIx_Handle_t *pSPIx_Handle) {
	u32 tempReg = pSPIx_Handle->pSPIx->CR1;


	// 1. Configuring the mode
	tempReg |= (pSPIx_Handle->SPIx_Config.DeviceMode << SPI_CR1_MSTR);

	// 2. Bus Configuration
	if(pSPIx_Handle->SPIx_Config.BusConfig == SPI_BUS_CONFIG_FD) {
		tempReg &= ~(1 << SPI_CR1_BIDIMODE);
	} else if(pSPIx_Handle->SPIx_Config.BusConfig == SPI_BUS_CONFIG_HD) {
		tempReg |= (1 << SPI_CR1_BIDIMODE);
	} else if(pSPIx_Handle->SPIx_Config.BusConfig == SPI_BUS_CONFIG_SIMPLEX_RX) {
		tempReg |= (1 << SPI_CR1_RXONLY);
		tempReg &= ~(1 << SPI_CR1_BIDIMODE);
	}


	// 3. Configuring the SCLK Clock Speed
	tempReg |= (pSPIx_Handle->SPIx_Config.BaudRate << SPI_CR1_BR);

	// 4. Configuring the Data frame format
	tempReg |= (pSPIx_Handle->SPIx_Config.DFF << SPI_CR1_DFF);

	// 5. Configuring the Clock Polarity
	tempReg |= (pSPIx_Handle->SPIx_Config.CPOL << SPI_CR1_CPOL);

	// 6. Configuring the Clock Phase
	tempReg |= (pSPIx_Handle->SPIx_Config.CPHA << SPI_CR1_CPHA);

	// 7. Configuring the Software Slave Management
	tempReg |= (pSPIx_Handle->SPIx_Config.SSM << SPI_CR1_SSM);


	pSPIx_Handle->pSPIx->CR1 = tempReg;
}


void SPI_DeInit(SPIx_TypeDef* pSPIx) {
	if(pSPIx == SPI1) {
		SPI1_RST();
	} else if(pSPIx == SPI2) {
		SPI2_RST();
	}else if(pSPIx == SPI3) {
		SPI3_RST();
	}
}


/*
 * ***********************************************************Data Read & Write***********************************************************
 */
void SPI_SendData(SPIx_TypeDef* pSPIx, u8* pTxBuffer, u32 Len) {
	while(Len > 0) {
		/*	rm0090 - Pg.No. 881
		 *	TXE flag (Tx buffer empty) is set when the data are transferred from the Tx buffer to the
		 *	shift register. It indicates that the internal Tx buffer is ready to be loaded with the next data.
		 *	When TXE = 1, The Tx buffer is empty, and ready to be loaded with the next data
		 */


		while(!SPI_GetFlagStatus(pSPIx, SPI_FLAG_TXE));  // Polling

		if(pSPIx->CR1 & (1 << SPI_CR1_DFF)) {
			// 16-bit data
			pSPIx->DR = *((u16*) pTxBuffer);
			Len -= 2;
			(u16*)pTxBuffer++;
		} else {
			// 8-bit data
			pSPIx->DR = *pTxBuffer;
			Len--;
			pTxBuffer++;
		}
	}
}


void SPI_RecieveData(SPIx_TypeDef* pSPIx, u8* pRxBuffer, u32 Len) {
	while(Len > 0) {
		/* 	rm0090 - Pg.No. 881
		 * 	The RXNE flag (Rx buffer not empty) is set on the last sampling clock edge, when the data
		 *	are transferred from the shift register to the Rx buffer. It indicates that data are ready to be
		 *	read from the SPI_DR register
		 */

		while(!SPI_GetFlagStatus(pSPIx, SPI_FLAG_RXNE));

		if(pSPIx->CR1 & (1 << SPI_CR1_DFF)) {
			*(u16*)pRxBuffer = pSPIx->DR;
			Len -= 2;
			(u16*)pRxBuffer++;
		} else {
			*pRxBuffer = pSPIx->DR;
			Len--;
			pRxBuffer++;
		}
	}
}


u8 SPI_SendDataIT(SPIx_Handle_t* pSPIx_Handle, u8* pTxBuffer, u32 Len) {
	u8 state = pSPIx_Handle->TxState;
	if(pSPIx_Handle->TxState != SPI_BUSY_TX) {
		//1. Save the Tx Buffer address and len info
		pSPIx_Handle->pTxBuffer = pTxBuffer;
		pSPIx_Handle->TxLen = Len;

		//2. Mark the SPI state as busy in transmitting
		pSPIx_Handle->TxState = SPI_BUSY_TX;

		//3 . Enable the TXEIE Control bit to get interrupt whenever TXE flag is set
		pSPIx_Handle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);
	}

	return state;
}


u8 SPI_RecieveDataIT(SPIx_Handle_t* pSPIx_Handle, u8* pRxBuffer, u32 Len) {
	u8 state = pSPIx_Handle->RxState;

	if(pSPIx_Handle->RxState != SPI_BUSY_RX) {
		//1. Save the Rx Buffer address and len info
		pSPIx_Handle->pRxBuffer = pRxBuffer;
		pSPIx_Handle->RxLen = Len;

		//2. Mark the SPI state as busy in recieving
		pSPIx_Handle->RxState = SPI_BUSY_RX;

		//3 . Enable the RXNEIE Control bit to get interrupt whenever RXNE flag is set
		pSPIx_Handle->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);
	}
	return state;
}


/*
 * ****************************************************IRQ Configuration and ISR Handling****************************************************
 */
void SPI_IRQEnOrDi(u8 IRQNumber, u8 EnorDi) {
	if(EnorDi == ENABLE) {
		NVIC->ISER[IRQNumber/32] |= (1UL << (IRQNumber%32));
	} else {
		NVIC->ICER[IRQNumber/32] = (1UL << (IRQNumber%32));
	}
}


void SPI_IRQPriorityConfig(u8 IRQNumber, u8 IRQPriority) {
	u32 value = IRQPriority << 4;
	NVIC->IPR[IRQNumber/4] &= ~(0xFFUL << ((IRQNumber%4)*8));
	NVIC->IPR[IRQNumber/4] |= (value << ((IRQNumber%4)*8));
}


void SPI_ISRHandling(SPIx_Handle_t* pSPIx_Handle) {
	// 1. Interrupt caused by Transmitting

	u8 temp1 = 1 & (pSPIx_Handle->pSPIx->SR >> SPI_SR_TXE);
	u8 temp2 = 1 & (pSPIx_Handle->pSPIx->CR2 >> SPI_CR2_TXEIE);

	if(temp1 && temp2) {
		if(pSPIx_Handle->pSPIx->CR1 & (1 << SPI_CR1_DFF)) {
			// 16-bit data
			pSPIx_Handle->pSPIx->DR = *((u16*) pSPIx_Handle->pTxBuffer);
			pSPIx_Handle->TxLen -= 2;
			(u16*)pSPIx_Handle->pTxBuffer++;
		} else {
			// 8-bit data
			pSPIx_Handle->pSPIx->DR = *pSPIx_Handle->pTxBuffer;
			pSPIx_Handle->TxLen--;
			pSPIx_Handle->pTxBuffer++;
		}

		if(pSPIx_Handle->TxLen == 0) {
			// If the TxLen = 0, it means that the transfer is finished and we need to
			// disable the interrupts and resetting the buffers and the configurations
			// in the handle structure.
			pSPIx_Handle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
			pSPIx_Handle->pTxBuffer = NULL;
			pSPIx_Handle->TxLen = 0;
			pSPIx_Handle->TxState = SPI_READY;
			SPI_ApplicationCallBack(pSPIx_Handle, SPI_EVEN_TX_CMPLT);
		}
	}

	// 2. Interrupt caused by Recieving
	temp1 = 1 & (pSPIx_Handle->pSPIx->SR >> SPI_SR_RXNE);
	temp2 = 1 & (pSPIx_Handle->pSPIx->CR2 >> SPI_CR2_RXNEIE);

	if(temp1 && temp2) {
		if(pSPIx_Handle->pSPIx->CR1 & (1 << SPI_CR1_DFF)) {
			*(u16*)pSPIx_Handle->pRxBuffer = pSPIx_Handle->pSPIx->DR;
			pSPIx_Handle->RxLen -= 2;
			(u16*)pSPIx_Handle->pRxBuffer++;
		} else {
			*pSPIx_Handle->pRxBuffer = pSPIx_Handle->pSPIx->DR;
			pSPIx_Handle->RxLen--;
			pSPIx_Handle->pRxBuffer++;
		}
		if(pSPIx_Handle->RxLen == 0) {
			pSPIx_Handle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);
			pSPIx_Handle->pRxBuffer = NULL;
			pSPIx_Handle->RxLen = 0;
			pSPIx_Handle->RxState = SPI_READY;
			SPI_ApplicationCallBack(pSPIx_Handle, SPI_EVEN_RX_CMPLT);
		}
	}




	//3. Interrupt caused by overrun error  (TODO)
//	temp1 = 1 & (pSPIx_Handle->pSPIx->SR >> SPI_SR_OVR);
//
//	if(temp1) {
//
//	}
}


/*
 * ****************************************************Other Peripheral control APIs****************************************************
 */
u8 SPI_GetFlagStatus(SPIx_TypeDef *pSPIx, u32 FlagName) { return pSPIx->SR & FlagName; }


void SPI_SSIConfig(SPIx_TypeDef* pSPIx, u8 EnorDi) {
	if(EnorDi == SET) {
		pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
	}
}


void SPI_SSOEConfig(SPIx_TypeDef* pSPIx, u8 EnorDi) {
	if(EnorDi == SET) {
		pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
	} else {
		pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
	}
}


void SPI_PeripheralControl(SPIx_TypeDef* pSPIx, u8 EnorDi) {
	if(EnorDi == ENABLE) {
		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}
}


/*
 * ****************************************************Application Event Call Back****************************************************
 */
__attribute__((weak)) void SPI_ApplicationCallBack(SPIx_Handle_t* pSPIx_Handle, u8 EventName) {

}
