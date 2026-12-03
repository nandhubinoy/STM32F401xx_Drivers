/*
 * stm32f401xx_i2c.c
 *
 *  Created on: Oct 7, 2026
 *      Author: Nandhu
 */

#include "stm32f401xx_i2c.h"

static void I2C_GenerateSTARTCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_START);
}

static void I2C_GenerateSTOPCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}

static void I2C_ExecuteAddressWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	SlaveAddr = SlaveAddr << 1;
	SlaveAddr &= ~(1); //SlaveAddr is Slave address + r/nw bit=0
	pI2Cx->DR = SlaveAddr;
}

static void I2C_ExecuteAddressRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	SlaveAddr = SlaveAddr << 1;
	SlaveAddr |= 1; //SlaveAddr is Slave address + r/nw bit=1
	pI2Cx->DR = SlaveAddr;
}

void I2C_PeripheralClkControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi)
{
	if(EnOrDi == ENABLE)
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_EN();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_EN();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_EN();
		}
	}
	else
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_DIS();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_DIS();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_DIS();
		}
	}
}

// To Enable I2C
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
	}
}

void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	uint32_t tempreg = 0;
	// Peripheral CLOCK enable
	I2C_PeripheralClkControl(pI2CHandle->pI2Cx, ENABLE);

	// Configure FREQ in CR2
	tempreg = 0;
	tempreg |= RCC_GetPCLK1Value() / 1000000;
	pI2CHandle->pI2Cx->CR2 = (tempreg & 0x3F);

	// Configure OAR1 register
	tempreg = 0;
	tempreg |= (pI2CHandle->I2C_Config.I2C_DeviceAddr << I2C_OAR1_ADD71);
	tempreg |= (1 << 14);	// Bit 14 Should always be kept at 1 by software
	pI2CHandle->pI2Cx->OAR1 = tempreg;

	// Configure CCR register
	// The CCR register must be configured only when the I2C is disabled (PE = 0)
	tempreg = 0;
	uint16_t ccr_value = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM) // STD mode
	{
		ccr_value = (RCC_GetPCLK1Value() / (2 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		tempreg |= (ccr_value & 0xFFF);
	}
	else		//	FAST Mode
	{
		tempreg |= (1 << I2C_CCR_FS); // Fast mode selected
		tempreg |= (pI2CHandle->I2C_Config.FastModeDutyCycle << I2C_CCR_DUTY);
		if(pI2CHandle->I2C_Config.FastModeDutyCycle == I2C_FM_DUTY_2)
		{
			ccr_value = (RCC_GetPCLK1Value() / (3 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		else
		{
			ccr_value = (RCC_GetPCLK1Value() / (25 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		tempreg |= (ccr_value & 0xFFF);
	}
	pI2CHandle->pI2Cx->CCR = tempreg;

	// TRISE Configuration
	tempreg = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		// Standard mode: Clean and simple division
		tempreg = (RCC_GetPCLK1Value() / 1000000U) + 1;
	}
	else
	{
		// Fast mode: Safe fraction to prevent integer overflow
		tempreg = ((RCC_GetPCLK1Value() * 3) / 10000000U) + 1;
	}

	// Apply the mask to ensure we only write to the bottom 6 bits
	pI2CHandle->pI2Cx->TRISE = (tempreg & 0x3F);

	I2C_PeripheralControl(pI2CHandle->pI2Cx, ENABLE);
	if(pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_ENABLE)
	{	// ACK bit should be enabled only when PE = 1
		pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
	}
}

void I2C_MainSendData(I2C_Handle_t *pI2CHandle,uint8_t *pTxbuffer, uint32_t Len, uint8_t SubNodeAddr,uint8_t Sr)
{
	// Reference is the Transfer sequence diagram in the RM
	// 1. Start condition
	I2C_GenerateSTARTCondition(pI2CHandle->pI2Cx);

	// 2. Confirm the START condition was successfully sent by checking the SB flag in the SR1
	// Note: Until SB is cleared SCL will be stretched (pulled to LOW)
	while(!(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB)));

	// 3. Send the 7-bit Target Address + Write Bit. Write = 0, Read = 1
	I2C_ExecuteAddressWrite(pI2CHandle->pI2Cx,SubNodeAddr);

	// 4. Confirm the Address was ACKed by the sensor.
	while(!(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR)));
	// Clear ADDR flag
	(void)(pI2CHandle->pI2Cx->SR1);
	(void)(pI2CHandle->pI2Cx->SR2);


	// 5. Send the data bytes one by one.
	//I2C_SendDataBytes(uint8_t *pTxbuffer, uint32_t Len);
	while(Len > 0)
	{
		while(!(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE)));
		pI2CHandle->pI2Cx->DR = (uint8_t)(*pTxbuffer & 0xFF);
		pTxbuffer++;
		Len--;
	}

	// 6. Wait for all byte transfers to finish. BTF = 1: Data byte transfer succeeded
	while(!(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BTF)));

	// 7. Generate the STOP condition.
	if(Sr == I2C_DISABLE_SR) // Checks for repeated start
	{
		I2C_GenerateSTOPCondition(pI2CHandle->pI2Cx);
	}
}

void I2C_MainReceiveData(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint8_t Len, uint8_t SubNodeAddr,uint8_t Sr)
{
	// 1. Start condition
	I2C_GenerateSTARTCondition(pI2CHandle->pI2Cx);

	// 2. Confirm the START condition was successfully sent by checking the SB flag in the SR1
	// Note: Until SB is cleared SCL will be stretched (pulled to LOW)
	while(!(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB)));

	// 3. Send the 7-bit Target Address + Write Bit. Write = 0, Read = 1
	I2C_ExecuteAddressRead(pI2CHandle->pI2Cx,SubNodeAddr);

	// 4. Confirm the Address was ACKed by the sensor.
	while(!(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR)));

	// 5. Read the bytes
	// If read only single byte
	if(Len == 1)
	{
		// NACK
		pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);

		(void)(pI2CHandle->pI2Cx->SR1);
		(void)(pI2CHandle->pI2Cx->SR2);

		//Wait until RXNE becomes 1
		while(!(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE)));

		if(Sr == I2C_DISABLE_SR)
		{
			I2C_GenerateSTOPCondition(pI2CHandle->pI2Cx);
		}

		*pRxBuffer = pI2CHandle->pI2Cx->DR;
	}

	if(Len > 1)
	{
		pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_ACK);

		(void)(pI2CHandle->pI2Cx->SR1);
		(void)(pI2CHandle->pI2Cx->SR2);

		while(Len > 0)
		{
			while(!(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE)));
			*pRxBuffer = pI2CHandle->pI2Cx->DR;
			pRxBuffer++;
			Len--;
			if(Len == 1)
			{
				// NACK
				pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
				if(Sr == I2C_DISABLE_SR)
				{
					I2C_GenerateSTOPCondition(pI2CHandle->pI2Cx);
				}
			}
		}
	}
}
/*
 * 			INTERRUPT BASED TRANSFER APIs
 */
// Helper: Clear ADDR flag per hardware manual sequence (Read SR1 -> Read SR2)
static inline void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
    volatile uint32_t dummyRead;
    dummyRead = pI2CHandle->pI2Cx->SR1;
    dummyRead = pI2CHandle->pI2Cx->SR2;
    (void)dummyRead;
}

// Helper: Safely disable interrupt control bits
static void I2C_CloseTransmission(I2C_Handle_t *pI2CHandle)
{
    pI2CHandle->pI2Cx->CR2 &= ~(I2C_CR2_ITBUFEN | I2C_CR2_ITEVTEN);
    pI2CHandle->TxRxState = I2C_READY;
    pI2CHandle->pTxBuffer = NULL;
    pI2CHandle->TxLen = 0;
}
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
    uint32_t sr1 = pI2CHandle->pI2Cx->SR1;
    uint32_t cr2 = pI2CHandle->pI2Cx->CR2;

    uint32_t itevten = cr2 & I2C_CR2_ITEVTEN;
    uint32_t itbufen = cr2 & I2C_CR2_ITBUFEN;

    // 1. SB (Start Bit Generated) — Master Mode Only
    if (itevten && (sr1 & I2C_SR1_SB))
    {
        // Reading SR1 then writing to DR clears SB
        if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            pI2CHandle->pI2Cx->DR = (pI2CHandle->DevAddr << 1) | 0; // Write bit (0)
        }
        else if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            pI2CHandle->pI2Cx->DR = (pI2CHandle->DevAddr << 1) | 1; // Read bit (1)
        }
        return;
    }

    // 2. ADDR (Address Matched / Acknowledged)
    if (itevten && (sr1 & I2C_SR1_ADDR))
    {
        I2C_ClearADDRFlag(pI2CHandle);
        return;
    }

    // 3. TXE (Data Register Empty) — Transmit Next Byte
    if (itevten && itbufen && (sr1 & I2C_SR1_TXE))
    {
        if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            if (pI2CHandle->TxLen > 0)
            {
                // Write byte to DR (hardware automatically clears TXE)
                pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);
                pI2CHandle->pTxBuffer++;
                pI2CHandle->TxLen--;
            }
        }
        return;
    }

    // 4. BTF (Byte Transfer Finished) — All bytes pushed, ready to stop
    if (itevten && (sr1 & I2C_SR1_BTF))
    {
        if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            if (pI2CHandle->TxLen == 0)
            {
                // 1. Generate STOP condition
                pI2CHandle->pI2Cx->CR1 |= I2C_CR1_STOP;

                // 2. Disable interrupts and reset state
                I2C_CloseTransmission(pI2CHandle);

                // 3. Notify upper layer / offload task
                if (pI2CHandle->ApplicationEventCallback != NULL)
                {
                    pI2CHandle->ApplicationEventCallback(I2C_EV_TX_CMPLT);
                }
            }
        }
        return;
    }

    // ARM Cortex-M Pipeline Drain: Prevents tail-chaining back into same ISR
    __asm volatile ("dsb 0xF" ::: "memory");
}

void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{
    uint32_t sr1 = pI2CHandle->pI2Cx->SR1;
    uint32_t iterren = pI2CHandle->pI2Cx->CR2 & I2C_CR2_ITERREN;

    if (!iterren) return;

    // Acknowledge Failure (NACK)
    if (sr1 & I2C_SR1_AF)
    {
        // Clear AF flag by writing 0
        pI2CHandle->pI2Cx->SR1 &= ~I2C_SR1_AF;

        // Generate STOP condition to release the bus
        pI2CHandle->pI2Cx->CR1 |= I2C_CR1_STOP;

        I2C_CloseTransmission(pI2CHandle);

        if (pI2CHandle->ApplicationEventCallback != NULL)
        {
            pI2CHandle->ApplicationEventCallback(I2C_ERROR_AF);
        }
    }

    // Bus Error
    if (sr1 & I2C_SR1_BERR)
    {
        pI2CHandle->pI2Cx->SR1 &= ~I2C_SR1_BERR;
        if (pI2CHandle->ApplicationEventCallback != NULL)
        {
            pI2CHandle->ApplicationEventCallback(I2C_ERROR_BERR);
        }
    }

    __asm volatile ("dsb 0xF" ::: "memory");
}



