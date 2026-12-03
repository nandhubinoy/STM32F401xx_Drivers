/*
 * stm32f401xx_spi.c
 *
 *  Created on: Sep 18, 2026
 *      Author: Nandhu
 */

#include "stm32f401xx_spi.h"

void SPI_PeripheralClkControl(SPI_RegDef_t *pSPIx, uint8_t EnOrDi)
{
	if(EnOrDi == ENABLE)
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_EN();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_EN();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_EN();
		}
		else if(pSPIx == SPI4)
		{
			SPI4_PCLK_EN();
		}
	}
	else
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_DIS();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_DIS();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_DIS();
		}
		else if(pSPIx == SPI4)
		{
			SPI4_PCLK_DIS();
		}
	}
}

// To Enable SPI
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi)
	{
		pSPIx->CR1 |= (1 << 6);
	}
	else
	{
		pSPIx->CR1 &= ~(1 << 6);
	}
}

void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	SPI_PeripheralClkControl(pSPIHandle->pSPIx, ENABLE);
	uint32_t tempreg = 0;
	/* CR1 Configuration */
	//
	if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		// Full Duplex: Clear the BIDIMODE bit (Bit 15)
		tempreg &= ~(1 << SPI_CR1_BIDIMODE);
	}
	else
	if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		// Half Duplex: Set the BIDIMODE bit (Bit 15)
		tempreg |= (1 << SPI_CR1_BIDIMODE);
	}
	else
	if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RX)
	{
		//Simplex
		tempreg &= ~(1 << SPI_CR1_BIDIMODE);
		tempreg |= (1 << SPI_CR1_RXONLY);	// Rx only
	}

	// Master/Slave selection
	tempreg |= (pSPIHandle->SPI_Config.SPI_DeviceMode << SPI_CR1_MSTR);

	// Baud rate control
	tempreg |= (pSPIHandle->SPI_Config.SPI_SclkSpeed << SPI_CR1_BR);

	// Data Frame Format
	tempreg |= (pSPIHandle->SPI_Config.SPI_DFF << SPI_CR1_DFF);

	// SW Slave Management
	tempreg |= (pSPIHandle->SPI_Config.SPI_SSM << SPI_CR1_SSM);
//	if(pSPIHandle->SPI_Config.SPI_SSM == )
//	{
//		pSPIHandle->pSPIx->CR1
//	}

	// CPOL
	tempreg |= (pSPIHandle->SPI_Config.SPI_CPOL << SPI_CR1_CPOL);

	// CPHA
	tempreg |= (pSPIHandle->SPI_Config.SPI_CPHA << SPI_CR1_CPHA);

	pSPIHandle->pSPIx->CR1 = tempreg;
}

void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
	if(pSPIx == SPI1)
	{
		RCC->APB2RSTR |= (1 << 12);  // Assert reset
		RCC->APB2RSTR &= ~(1 << 12); // Release reset
	}
	else
	if(pSPIx == SPI2)
	{
		RCC->APB1RSTR |= (1 << 14);
		RCC->APB1RSTR &= ~(1 << 14);
	}
	else
	if(pSPIx == SPI3)
	{
		RCC->APB1RSTR |= (1 << 15);
		RCC->APB1RSTR &= ~(1 << 15);
	}
	else
	if(pSPIx == SPI4)
	{
		RCC->APB2RSTR |= (1 << 13);
		RCC->APB2RSTR &= ~(1 << 13);
	}
}

void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
	uint8_t flush;
	while(Len > 0)
	{
		while(!(pSPIx->SR & SPI_TXE_FLAG));	// Check if TXE bit is set

		if(pSPIx->CR1 & (1 << 11))	// 16 DFF
		{
			pSPIx->DR = (*(uint16_t *)pTxBuffer & 0xFFFF);
			pTxBuffer += 2;
			Len -= 2;

			while(!(pSPIx->SR & SPI_RXNE_FLAG));
			flush = pSPIx->DR;
			(void)flush;
		}
		else						// 8 DFF
		{
			pSPIx->DR = (*(uint8_t *)pTxBuffer & 0xFF);
			pTxBuffer++;
			Len--;

			while(!(pSPIx->SR & SPI_RXNE_FLAG));
			flush = pSPIx->DR;
			(void)flush;
		}

	}
	while((pSPIx->SR & SPI_BSY_FLAG)); // wait till the bit-7 is set (BUSY)
	/*
	 * We needed this because the TXE flag only tells us the buffer is empty,
	 * not that the shift register is finished pushing bits to the physical wire.
	 */
}

void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)
{
	uint8_t dummyData = 0xFF;
	while(Len > 0)
	{
		//SPI_SendData(pSPIx, &dummyData, 1);
		while(!(pSPIx->SR & SPI_TXE_FLAG));	// Wait until TX Buffer is empty

		pSPIx->DR = dummyData;

		while(!(pSPIx->SR & SPI_RXNE_FLAG));// Wait till RX Buffer is not empty

		if(pSPIx->CR1 & (1 << 11))
		{
			(*(uint16_t*)pRxBuffer) = ((uint16_t)pSPIx->DR & 0xFFFF);
			pRxBuffer += 2;
			Len -= 2;
		}
		else
		{
			(*(uint8_t*)pRxBuffer) = ((uint8_t)pSPIx->DR & 0xFF);
			pRxBuffer++;
			Len--;
		}
	}
	//while((pSPIx->SR & SPI_BSY_FLAG));
	/*
	 * But in the receive function, the RXNE flag tells us the data has already arrived and is sitting safely in the Data Register for us to read.
	 * Once we read that final byte from DR, we have our complete data!
	 * Waiting for the BSY flag here is harmless, but technically not required.
	 */
}


