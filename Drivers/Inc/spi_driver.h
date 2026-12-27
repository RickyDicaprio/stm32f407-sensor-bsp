/*
 * spi_driver.h
 *
 *  Created on: Dec 2, 2026
 *      Author: rajat
 */

#ifndef INC_SPI_DRIVER_H_
#define INC_SPI_DRIVER_H_


#include "stm32f407xx.h"



/**********************************************************************************************
 *						SPI Configuration and Handle Structural Definitions					  *
 **********************************************************************************************/


/*
 * Configuration Structure of SPIx
 */

typedef struct {
	u8 DeviceMode;			/*!< possible values from @SPI_DeviceMode >*/
	u8 BusConfig;			/*!< possible values from @SPI_BusConfig >*/
	u8 BaudRate;			/*!< possible values from @SPI_BaudRate >*/
	u8 DFF;          		/*!< possible values from @SPI_DataFrameFormat >*/
	u8 CPOL;				/*!< possible values from @SPI_ClockPolarity >*/
	u8 CPHA;				/*!< possible values from @SPI_ClockPhase >*/
	u8 SSM;					/*!< possible values from @SPI_SoftwareSlaveManagement >*/
} SPIx_Config_t;

/*
 * Handle Structure of SPIx
 */

typedef struct {
	SPIx_TypeDef* pSPIx; 			/*!< This holds the base address of the SPIx >*/
	SPIx_Config_t SPIx_Config;		/*!< This holds the SPIx configurations done by the user/maker >*/
	u8* pRxBuffer;
	u8* pTxBuffer;
	u8 TxState;
	u8 RxState;
	u32 TxLen;
	u32 RxLen;
} SPIx_Handle_t;



/**********************************************************************************************
 *						All the possible Values for Configuring SPI						  	  *
 **********************************************************************************************/

/*
 *  Tx States
 */
#define SPI_READY		0
#define SPI_BUSY_TX		1
#define SPI_BUSY_RX		2


/*
 *  Possible SPI Application Events
 */
#define SPI_EVEN_TX_CMPLT		0
#define SPI_EVEN_RX_CMPLT		1
#define SPI_EVEN_OVR_EROR		2


/*
 *  @SPI_DeviceMode
 */

#define SPI_DEVICE_MODE_MASTER		1
#define SPI_DEVICE_MODE_SLAVE		0

/*
 *  @SPI_BusConfig
 */

#define SPI_BUS_CONFIG_FD				1
#define SPI_BUS_CONFIG_HD 				2
#define SPI_BUS_CONFIG_SIMPLEX_RX		3

/*
 * @SPI_BaudRate
 */

#define SPI_CLOCK_PRESCALER_2		0
#define SPI_CLOCK_PRESCALER_4		1
#define SPI_CLOCK_PRESCALER_8		2
#define SPI_CLOCK_PRESCALER_16		3
#define SPI_CLOCK_PRESCALER_32		4
#define SPI_CLOCK_PRESCALER_64		5
#define SPI_CLOCK_PRESCALER_128		6
#define SPI_CLOCK_PRESCALER_256		7

/*
 * @SPI_DataFrameFormat
 */

#define SPI_DFF_8		0
#define SPI_DFF_16		1


/*
 * @SPI_ClockPolarity
 */

#define SPI_CPOL_0		0
#define SPI_CPOL_1		1


/*
 * @SPI_ClockPhase
 */

#define SPI_CPHA_0		0
#define SPI_CPHA_1		1

/*
 *  @SPI_SoftwareSlaveManagement
 */

#define SPI_SSM_HW		0
#define SPI_SSM_SW		1


/**********************************************************************************************
 *						Different Flags in the Status Register
 **********************************************************************************************/

#define SPI_FLAG_RXNE		(1 << SPI_SR_RXNE)
#define SPI_FLAG_TXE		(1 << SPI_SR_TXE)
#define SPI_FLAG_CHSIDE		(1 << SPI_SR_CHSIDE)
#define SPI_FLAG_UDR		(1 << SPI_SR_UDR)
#define SPI_FLAG_CRCERR		(1 << SPI_SR_CRCERR)
#define SPI_FLAG_MODF		(1 << SPI_SR_MODF)
#define SPI_FLAG_OVR		(1 << SPI_SR_OVR)
#define SPI_FLAG_BSY		(1 << SPI_SR_BSY)
#define SPI_FLAG_FRE		(1 << SPI_SR_FRE)




/* *****************************************************************************************
 *                               APIs supported by this driver                             *
 *******************************************************************************************/

/*
 * *******************************************************Peripheral Clock Control******************************************************
 */

/**
 * @fn          - SPI_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given SPI peripheral
 * @param[in]   - pSPIx: Base address of the SPI peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void SPI_PeriClockControl(SPIx_TypeDef *pSPIx, u8 EnorDi);

/*
 * ************************************************************Init & DeInit************************************************************
 */

/**
 * @fn          - SPI_Init
 * @brief       - Initializes the given SPI peripheral according to the handle configuration
 * @param[in]   - pSPIx_Handle: Pointer to the SPI handle structure
 */
void SPI_Init(SPIx_Handle_t *pSPIx_Handle);

/**
 * @fn          - SPI_DeInit
 * @brief       - Resets all registers of the given SPI peripheral to their default values
 * @param[in]   - pSPIx: Base address of the SPI peripheral to be reset
 */
void SPI_DeInit(SPIx_TypeDef* pSPIx);        /*!< By this we will get the base address of the respective SPI port to be reset >*/



/*
 * ***********************************************************Data Read & Write***********************************************************
 */

/**
 * @fn          - SPI_SendData
 * @brief       - Sends data over the SPI peripheral (blocking/polling)
 * @param[in]   - pSPIx: Base address of the SPI peripheral
 * @param[in]   - pTxBuffer: Pointer to the transmit data buffer
 * @param[in]   - Len: Number of bytes to transmit
 */
void SPI_SendData(SPIx_TypeDef* pSPIx, u8* pTxBuffer, u32 Len);

/**
 * @fn          - SPI_RecieveData
 * @brief       - Receives data over the SPI peripheral (blocking/polling)
 * @param[in]   - pSPIx: Base address of the SPI peripheral
 * @param[in]   - pRxBuffer: Pointer to the receive data buffer
 * @param[in]   - Len: Number of bytes to receive
 */
void SPI_RecieveData(SPIx_TypeDef* pSPIx, u8* pRxBuffer, u32 Len);

/**
 * @fn          - SPI_SendDataIT
 * @brief       - Initiates non-blocking data transmission over SPI using interrupts
 * @param[in]   - pSPIx_Handle: Pointer to the SPI handle structure
 * @param[in]   - pTxBuffer: Pointer to the transmit data buffer
 * @param[in]   - Len: Number of bytes to transmit
 * @return      - Previous SPI Tx state (SPI_READY or SPI_BUSY_TX)
 */
u8 SPI_SendDataIT(SPIx_Handle_t* pSPIx_Handle, u8* pTxBuffer, u32 Len);

/**
 * @fn          - SPI_RecieveDataIT
 * @brief       - Initiates non-blocking data reception over SPI using interrupts
 * @param[in]   - pSPIx_Handle: Pointer to the SPI handle structure
 * @param[in]   - pRxBuffer: Pointer to the receive data buffer
 * @param[in]   - Len: Number of bytes to receive
 * @return      - Previous SPI Rx state (SPI_READY or SPI_BUSY_RX)
 */
u8 SPI_RecieveDataIT(SPIx_Handle_t* pSPIx_Handle, u8* pRxBuffer, u32 Len);



/*
 * ****************************************************IRQ Configuration and ISR Handling**************************************************
 */

/**
 * @fn          - SPI_IRQEnOrDi
 * @brief       - Enables or disables the given IRQ number in the NVIC
 * @param[in]   - IRQNumber: IRQ number for the SPI interrupt
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void SPI_IRQEnOrDi(u8 IRQNumber, u8 EnorDi);

/**
 * @fn          - SPI_IRQPriorityConfig
 * @brief       - Configures the interrupt priority for the given IRQ number
 * @param[in]   - IRQNumber: IRQ number for the SPI interrupt
 * @param[in]   - IRQPriority: Priority value to assign
 */
void SPI_IRQPriorityConfig(u8 IRQNumber, u8 IRQPriority);

/**
 * @fn          - SPI_ISRHandling
 * @brief       - Handles SPI interrupts (TXE, RXNE, and OVR error)
 * @param[in]   - pSPIx_Handle: Pointer to the SPI handle structure
 */
void SPI_ISRHandling(SPIx_Handle_t* pSPIx_Handle);


/*
 * ****************************************************Other Peripheral control APIs*******************************************************
 */

/**
 * @fn          - SPI_GetFlagStatus
 * @brief       - Checks the status of a specified flag in the SPI status register (SR)
 * @param[in]   - pSPIx: Base address of the SPI peripheral
 * @param[in]   - FlagName: Flag mask macro (SPI_FLAG_*)
 * @return      - 1 if flag is set, 0 if reset
 */
u8 SPI_GetFlagStatus(SPIx_TypeDef *pSPIx, u32 FlagName);

/**
 * @fn          - SPI_SSIConfig
 * @brief       - Configures the SSI (Internal Slave Select) bit in CR1
 * @param[in]   - pSPIx: Base address of the SPI peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void SPI_SSIConfig(SPIx_TypeDef* pSPIx, u8 EnorDi);

/**
 * @fn          - SPI_SSOEConfig
 * @brief       - Configures the SSOE (Slave Select Output Enable) bit in CR2
 * @param[in]   - pSPIx: Base address of the SPI peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void SPI_SSOEConfig(SPIx_TypeDef* pSPIx, u8 EnorDi);

/**
 * @fn          - SPI_PeripheralControl
 * @brief       - Enables or disables the SPI peripheral (SPE bit in CR1)
 * @param[in]   - pSPIx: Base address of the SPI peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void SPI_PeripheralControl(SPIx_TypeDef *pSPIx, u8 EnorDi);


/*
 * ****************************************************Application Event Call Back*******************************************************
 */

/**
 * @fn          - SPI_ApplicationCallBack
 * @brief       - Weak callback function invoked by the driver on SPI events or errors
 * @param[in]   - pSPIx_Handle: Pointer to the SPI handle structure
 * @param[in]   - EventName: Event macro (SPI_EVEN_*)
 */
void SPI_ApplicationCallBack(SPIx_Handle_t* pSPIx_Handle, u8 EventName);

#endif /* INC_SPI_DRIVER_H_ */
