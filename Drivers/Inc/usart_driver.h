/*
 * usart_driver.h
 *
 *  Created on: Oct 25, 2026
 *      Author: rajat
 */

#ifndef INC_USART_DRIVER_H_
#define INC_USART_DRIVER_H_


#include "stm32f407xx.h"


/**********************************************************************************************
 *					USART Configuration and Handle Structural Definitions				  	  *
 **********************************************************************************************/

/*
 * Configuration structure for USARTx peripheral
 */
typedef struct {
	u8 Mode;					/*!< possible values from @USART_Mode >*/
	u32 BaudRate;				/*!< possible values from @USART_Baud >*/
	u8 NoOfStopBits;			/*!< possible values from @USART_NoOfStopBits >*/
	u8 WordLength;				/*!< possible values from @USART_WordLength >*/
	u8 ParityControl;			/*!< possible values from @USART_ParityControl >*/
	u8 HWFlowControl;			/*!< possible values from @USART_HWFlowControl >*/
} USARTx_Config_t;

/*
 * Handle structure for USARTx peripheral
 */
typedef struct {
	USARTx_TypeDef *pUSARTx;	/*!< This holds the base address of the USARTx peripheral >*/
	USARTx_Config_t USARTx_Config;
	u8 *pTxBuffer;
	u8 *pRxBuffer;
	u32 TxLen;
	u32 RxLen;
	u8 TxState;					/*!< possible values from @USART_States >*/
	u8 RxState;					/*!< possible values from @USART_States >*/
} USARTx_Handle_t;


/**********************************************************************************************
 *						All the possible Values for Configuring USART					  	  *
 **********************************************************************************************/

/*
 * @USART_Mode
 * Possible options for USART_Mode
 */
#define USART_MODE_TX			0
#define USART_MODE_RX			1
#define USART_MODE_TXRX			2

/*
 * @USART_Baud
 * Possible options for USART_Baud
 */
#define USART_STD_BAUD_1200		1200
#define USART_STD_BAUD_2400		2400
#define USART_STD_BAUD_9600		9600
#define USART_STD_BAUD_19200	19200
#define USART_STD_BAUD_38400	38400
#define USART_STD_BAUD_57600	57600
#define USART_STD_BAUD_115200	115200
#define USART_STD_BAUD_230400	230400
#define USART_STD_BAUD_460800	460800
#define USART_STD_BAUD_921600	921600
#define USART_STD_BAUD_2M		2000000
#define USART_STD_BAUD_3M		3000000

/*
 * @USART_ParityControl
 * Possible options for USART_ParityControl
 */
#define USART_PARITY_EVEN		2
#define USART_PARITY_ODD		1
#define USART_PARITY_DI			0

/*
 * @USART_WordLength
 * Possible options for USART_WordLength
 */
#define USART_WORDLEN_8			0
#define USART_WORDLEN_9			1

/*
 * @USART_NoOfStopBits
 * Possible options for USART_NoOfStopBits
 */
#define USART_STOPBITS_1		0
#define USART_STOPBITS_0_5		1
#define USART_STOPBITS_2		2
#define USART_STOPBITS_1_5		3

/*
 * @USART_HWFlowControl
 * Possible options for USART_HWFlowControl
 */
#define USART_HW_FLOW_CTRL_NONE		0
#define USART_HW_FLOW_CTRL_CTS		1
#define USART_HW_FLOW_CTRL_RTS		2
#define USART_HW_FLOW_CTRL_CTS_RTS	3

/*
 * @USART_States
 * USART application states
 */
#define USART_READY				0
#define USART_BUSY_RX			1
#define USART_BUSY_TX			2

/*
 * USART Application Event Macros
 */
#define USART_EVENT_TX_CMPLT	0
#define USART_EVENT_RX_CMPLT	1
#define USART_EVENT_IDLE		2
#define USART_EVENT_CTS			3
#define USART_EVENT_PE			4
#define USART_ERR_FE			5
#define USART_ERR_NE			6
#define USART_ERR_ORE			7


/* *****************************************************************************************
 *                               APIs supported by this driver                             *
 *******************************************************************************************/

/*
 * *******************************************************Peripheral Clock Control******************************************************
 */

/**
 * @fn          - USART_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given USART/UART peripheral
 * @param[in]   - pUSARTx: Base address of the USART/UART peripheral
 * @param[in]   - EnOrDi: ENABLE or DISABLE macro
 */
void USART_PeriClockControl(USARTx_TypeDef *pUSARTx, u8 EnOrDi);

/*
 * ************************************************************Init & DeInit************************************************************
 */

/**
 * @fn          - USART_SetBaudRate
 * @brief       - Configures the baud rate register (BRR) for the given USART/UART peripheral
 * @param[in]   - pUSARTx: Base address of the USART/UART peripheral
 * @param[in]   - BaudRate: Desired baud rate value (from @USART_Baud)
 */
void USART_SetBaudRate(USARTx_TypeDef *pUSARTx, u32 BaudRate);

/**
 * @fn          - USART_Init
 * @brief       - Initializes the given USART/UART peripheral according to the handle configuration
 * @param[in]   - pUSARTx_Handle: Pointer to the USART handle structure
 */
void USART_Init(USARTx_Handle_t *pUSARTx_Handle);

/**
 * @fn          - USART_DeInit
 * @brief       - Resets all registers of the given USART/UART peripheral to their default values
 * @param[in]   - pUSARTx: Pointer to the USART handle structure
 */
void USART_DeInit(USARTx_Handle_t *pUSARTx);

/*
 * ***********************************************************Data Read & Write***********************************************************
 */

/**
 * @fn          - USART_SendData
 * @brief       - Sends data over the USART/UART peripheral (blocking/polling)
 * @param[in]   - pUSARTx_Handle: Pointer to the USART handle structure
 * @param[in]   - pTxBuffer: Pointer to the transmit data buffer
 * @param[in]   - Len: Number of bytes to transmit
 */
void USART_SendData(USARTx_Handle_t *pUSARTx_Handle, u8 *pTxBuffer, u32 Len);

/**
 * @fn          - USART_RecieveData
 * @brief       - Receives data over the USART/UART peripheral (blocking/polling)
 * @param[in]   - pUSARTx_Handle: Pointer to the USART handle structure
 * @param[in]   - pRxBuffer: Pointer to the receive data buffer
 * @param[in]   - Len: Number of bytes to receive
 */
void USART_RecieveData(USARTx_Handle_t *pUSARTx_Handle, u8 *pRxBuffer, u32 Len);

/**
 * @fn          - USART_SendDataIT
 * @brief       - Initiates non-blocking data transmission over USART/UART using interrupts
 * @param[in]   - pUSARTx_Handle: Pointer to the USART handle structure
 * @param[in]   - pTxBuffer: Pointer to the transmit data buffer
 * @param[in]   - Len: Number of bytes to transmit
 * @return      - Previous USART Tx state (USART_READY or USART_BUSY_TX)
 */
u8 USART_SendDataIT(USARTx_Handle_t *pUSARTx_Handle, u8 *pTxBuffer, u32 Len);

/**
 * @fn          - USART_RecieveDataIT
 * @brief       - Initiates non-blocking data reception over USART/UART using interrupts
 * @param[in]   - pUSARTx_Handle: Pointer to the USART handle structure
 * @param[in]   - pRxBuffer: Pointer to the receive data buffer
 * @param[in]   - Len: Number of bytes to receive
 * @return      - Previous USART Rx state (USART_READY or USART_BUSY_RX)
 */
u8 USART_RecieveDataIT(USARTx_Handle_t *pUSARTx_Handle, u8 *pRxBuffer, u32 Len);

/*
 * ****************************************************IRQ Configuration and ISR Handling**************************************************
 */

/**
 * @fn          - USART_IRQPriorityConfig
 * @brief       - Configures the interrupt priority for the given IRQ number
 * @param[in]   - IRQNumber: IRQ number for the USART/UART interrupt
 * @param[in]   - IRQPriority: Priority value to assign
 */
void USART_IRQPriorityConfig(u8 IRQNumber, u32 IRQPriority);

/**
 * @fn          - USART_IRQInterruptConfig
 * @brief       - Enables or disables the given IRQ number in the NVIC
 * @param[in]   - IRQNumber: IRQ number for the USART/UART interrupt
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void USART_IRQInterruptConfig(u8 IRQNumber, u8 EnorDi);

/**
 * @fn          - USART_IRQHandling
 * @brief       - Handles USART/UART interrupts (TC, TXE, and RXNE)
 * @param[in]   - pUSARTx_Handle: Pointer to the USART handle structure
 */
void USART_IRQHandling(USARTx_Handle_t *pUSARTx_Handle);

/*
 * ****************************************************Other Peripheral control APIs*******************************************************
 */

/**
 * @fn          - USART_PeripheralControl
 * @brief       - Enables or disables the USART/UART peripheral (UE bit in CR1)
 * @param[in]   - pUSARTx: Base address of the USART/UART peripheral
 * @param[in]   - EnOrDi: ENABLE or DISABLE macro
 */
void USART_PeripheralControl(USARTx_TypeDef *pUSARTx, u8 EnOrDi);

/**
 * @fn          - USART_GetFlagStatus
 * @brief       - Checks the status of a specified flag in the USART status register (SR)
 * @param[in]   - pUSARTx: Base address of the USART/UART peripheral
 * @param[in]   - FlagName: Flag bit position in SR (USART_SR_*)
 * @return      - 1 if flag is set, 0 if reset
 */
u8 USART_GetFlagStatus(USARTx_TypeDef *pUSARTx, u8 FlagName);

/*
 * ****************************************************Application Event Call Back*******************************************************
 */

/**
 * @fn          - USART_ApplicationEventCallback
 * @brief       - Weak callback function invoked by the driver on USART/UART events or errors
 * @param[in]   - pUSARTHandle: Pointer to the USART handle structure
 * @param[in]   - EventName: Event or error macro (USART_EVENT_* or USART_ERR_*)
 */
void USART_ApplicationEventCallback(USARTx_Handle_t *pUSARTHandle, u8 EventName);


#endif /* INC_USART_DRIVER_H_ */
