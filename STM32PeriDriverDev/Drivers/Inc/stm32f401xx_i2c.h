/*
 * stm32f401xx_i2c.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Nandhu
 */

#ifndef INC_STM32F401XX_I2C_H_
#define INC_STM32F401XX_I2C_H_

#include <stddef.h>
#include "stm32f401xx.h"
/*
 *
 * 1.	Hardware Vector Handlers:
The I2C1 peripheral routes interrupts through two specific hardware IRQ vectors:

I2C1_EV_IRQHandler (I2C1 Event Interrupt — handles SB, ADDR, TXE, RXNE, BTF)
I2C1_ER_IRQHandler (I2C1 Error Interrupt — handles BERR, ARLO, AF, OVR, TIMEOUT)

These can be placed directly in your stm32f401xx_i2c.c driver file or an application-level interrupt routing file (e.g., stm32f4xx_it.c).

* 2.	Decoupled Driver Design (Recommended):
Implement the hardware ISR inside stm32f401xx_i2c.c as a router that delegates to a centralized driver function (e.g., I2C_EV_IRQHandling(pI2CHandle)),
which then uses function pointers to notify application tasks.
 */
// Communication States
#define I2C_READY           0
#define I2C_BUSY_IN_RX      1
#define I2C_BUSY_IN_TX      2

// Application Event / Error Callbacks
#define I2C_EV_TX_CMPLT     1
#define I2C_EV_RX_CMPLT     2
#define I2C_ERROR_BERR      3
#define I2C_ERROR_ARLO      4
#define I2C_ERROR_AF        5
#define I2C_ERROR_OVR       6

/*
 * Configuration structure for I2Cx peripheral
 * By default, it operates in slave mode. The interface automatically switches from
 * slave to master, after it generates a START condition and from
 * master to slave, if an arbitration loss or a Stop generation occurs, allowing multimaster capability.
 */
typedef struct
{
	uint32_t I2C_SCLSpeed;
	uint8_t I2C_DeviceAddr;
	uint8_t I2C_AckControl;
	uint8_t FastModeDutyCycle;
} I2C_Config_t;

/*
 * Handle structure for I2Cx peripheral
 */
typedef struct
{
	I2C_RegDef_t *pI2Cx;		// Pointer to the base address of SPI1, SPI2, SPI3, or SPI4
	I2C_Config_t I2C_Config;	// User's Configuration settings

    // For interrupt-based communication
	uint8_t  	*pTxBuffer;        // Pre-allocated static buffer pointer
    uint8_t     *pRxBuffer;        // Pre-allocated static buffer pointer
    __vol uint32_t 	TxLen;
    __vol uint32_t 	RxLen;
    __vol uint8_t 	TxRxState;
    __vol uint8_t 	DevAddr;
    __vol uint8_t 	RxSize;

    void(*ApplicationEventCallback)(uint8_t AppEvent);

}I2C_Handle_t;

/*
 * MACRO for I2C_SCLSpeed
 */
#define I2C_SCL_SPEED_SM 		100000
#define I2C_SCL_SPEED_FM 		400000
/*
 * MACRO for I2C_AckControl
 */
#define I2C_ACK_ENABLE 			1
#define I2C_ACK_DISABLE 		0
/*
 * MACRO for FastModeDutyCycle
 */
#define I2C_FM_DUTY_2 			1
#define I2C_FM_DUTY_16_9 		0

/*
 * A Master needs to perform a "Write-then-Read" operation back-to-back without losing control of the bus.
 * To do this, the Master sends a second START condition instead of a STOP.
 * This is called a Repeated Start.
 */
#define I2C_DISABLE_SR  	DISABLE
#define I2C_ENABLE_SR   	ENABLE
/*************************************************************
 *                 APIs supported by this driver
 *************************************************************/
/*
 * Peripheral Clock Setup
 */
void I2C_PeripheralClkControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi);

/*
 * Init and De-init
 */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);

/*
 * Data Send and Receive (Blocking/Polling)
 * MASTER	: Main
 * SLAVE	: SubNode
 */
void I2C_MainSendData(I2C_Handle_t *pI2CHandle,uint8_t *pTxbuffer, uint32_t Len, uint8_t SubNodeAddr,uint8_t Sr);
void I2C_MainReceiveData(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr,uint8_t Sr);


/*
 * Other Peripheral Control APIs
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

/*
 *  APIs for Interrupt
 */
// Non-blocking Interrupt APIs
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr);
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr);

// Generic Driver IRQ Helpers (called by the ISR)
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);

// Application Callback (Weak implementation)
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv);
#endif /* INC_STM32F401XX_I2C_H_ */
