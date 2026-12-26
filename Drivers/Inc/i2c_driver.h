/*
 * i2c_driver.h
 *
 *  Created on: Dec 14, 2026
 *      Author: rajat
 */

#ifndef INC_I2C_DRIVER_H_
#define INC_I2C_DRIVER_H_


#include "stm32f407xx.h"

/**********************************************************************************************
 *						I2C Configuration and Handle Structural Definitions				  	  *
 **********************************************************************************************/

/* 
 *  This is the Configuration structure for an I2C peripheral
 */
typedef struct {
	__IO u32 SCLSpeed;
	__IO u8 AddrMode;
	__IO u8 DeviceAddr;  	///< Not configured in master/controller mode
	__IO u8 ACKControl;
	__IO u8 FMDutyCycle; 	///< Not configured in standard mode

} I2Cx_Config_t;

/* 
 *  This is the Handle structure for an I2C peripheral
 */
typedef struct {
	I2Cx_TypeDef* pI2Cx;
	I2Cx_Config_t I2Cx_Config;
	u8* pTxBuffer;
	u8* pRxBuffer;
	u32 TxLen;
	u32 RxLen;
	u32 RxSize;				///< I don't know what is this for ):, But i'll find out :) [I did ;)]
	__IO u8 I2CState;
	u8 DeviceAddr;
	u8 RepeatedStart;
} I2Cx_Handle_t;



/*
 *	I2C Application Call Back Events
 */

#define I2C_EV_TX_CMPLT		0
#define I2C_EV_RX_CMPLT		1
#define I2C_EV_STOPF		2
#define I2C_EV_DATA_REQ		3
#define I2C_EV_DATA_RX		4


#define I2C_ERR_BERR		5
#define I2C_ERR_ARLO		6
#define I2C_ERR_AF			7
#define I2C_ERR_OVR			8
#define I2C_ERR_PEC			9
#define I2C_ERR_TIMEOUT		10
#define I2C_ERR_SMBALERT	11




/*
 * @I2C_States
 */

#define I2C_FREE			0
#define I2C_BUSY_TX			1
#define I2C_BUSY_RX			2


/*
 * @I2C_SCLSpeed
 */

#define I2C_SPEED_SM		100000
#define I2C_SPEED_F2K		200000
#define I2C_SPEED_F4K		400000

/*
 * @I2C_ACKConrol
 */

#define I2C_ACK_E			1
#define I2C_ACK_D 			0

/*
 * @I2C_FMDufyCycle
 */

#define I2C_FM_DUTY_2		0
#define I2C_FM_DUTY_16_9	1

/*
 *  @I2C_AddrMode
 */

#define I2C_ADDR_MODE_7		0
#define I2C_ADDR_MODE_10	1

/*
 *  I2C SR Regsiter's flag definitions
 */

/*
 *  I2C Repeated Stop Enable/Disable
 */

#define I2C_REP_START 		1
#define I2C_NO_REP_START  	0

/* *****************************************************************************************
 *                               APIs supported by this driver                             *
 *******************************************************************************************/

/*
 * *******************************************************Peripheral Clock Control******************************************************
 */

/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_PeriClockControl(I2Cx_TypeDef* pI2Cx, u8 EnorDi);

/*
 * ************************************************************Init & DeInit************************************************************
 */
/**
 * @fn          - I2C_Init
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx_Handle: Base address of the I2C peripheral
 */
void I2C_Init(I2Cx_Handle_t* pI2Cx_Handle);
/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_DeInit(I2Cx_TypeDef* pI2Cx);


/*
 * ***********************************************************Data Read & Write***********************************************************
 */
/**
 * @fn          - I2C_MasterSendData
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_MasterSendData(I2Cx_Handle_t* pI2Cx_Handle, u8* pTxBuffer, u32 Len, u8 SlaveAddr, u8 RepeatedStart);
/**
 * @fn          - I2C_MasterReceiveData
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_MasterReceiveData(I2Cx_Handle_t* pI2Cx_Handle, u8* pRxBuffer, u32 Len, u8 SlaveAddr, u8 RepeatedStart);

/**
 * @fn          - I2C_MasterSendDataIT
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
u8 I2C_MasterSendDataIT(I2Cx_Handle_t* pI2Cx_Handle, u8* pTxBuffer, u32 Len, u8 SlaveAddr, u8 RepeatedStart);
/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
u8 I2C_MasterReceiveDataIT(I2Cx_Handle_t* pI2Cx_Handle, u8* pRxBuffer, u32 Len, u8 SlaveAddr, u8 RepeatedStart);
/**
 * @fn          - I2C_SlaveReceiveData
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_SlaveSendData(I2Cx_TypeDef* pI2Cx, u8 data);
/**
 * @fn          - I2C_SlaveSendData
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
u8 I2C_SlaveReceiveData(I2Cx_TypeDef* pI2Cx);

/*
 * ****************************************************IRQ Configuration and ISR Handling**************************************************
 */

/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_IRQEnOrDi(u8 IRQNumber, u8 EnorDi);
/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_IRQPriorityConfig(u8 IRQNumber, u8 IRQPriority);
/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_EVNISRHandling(I2Cx_Handle_t* pI2Cx_Handle);
/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_ERRISRHandling(I2Cx_Handle_t* pI2Cx_Handle);


/*
 * ****************************************************Other Peripheral control APIs*******************************************************
 */

/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_PeripheralControl(I2Cx_TypeDef* pI2Cx, u8 EnorDi);

/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
u8 I2C_GetSR1FlagStatus(I2Cx_TypeDef* pI2Cx, u8 FlagName);
/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
u8 I2C_GetSR2FlagStatus(I2Cx_TypeDef* pI2Cx, u8 FlagName);
/**
 * @fn          - I2C_PeriClockControl
 * @brief       - Enables or disables peripheral clock for the given I2C peripheral
 * @param[in]   - pI2Cx: Base address of the I2C peripheral
 * @param[in]   - EnorDi: ENABLE or DISABLE macro
 */
void I2C_SlaveEnableDisableCallBackEvents(I2Cx_TypeDef* pI2Cx, u8 EnorDi);




/*
 * ****************************************************Application Event Call Back*******************************************************
 */
void I2C_ApplicationEventCallBack(I2Cx_Handle_t* pI2Cx_Handle, u8 EventName);

#endif /* INC_I2C_DRIVER_H */



