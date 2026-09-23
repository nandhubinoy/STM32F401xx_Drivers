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

void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	SPI_PeripheralClkControl(pSPIHandle->pSPIx, ENABLE);
	uint32_t tempreg = 0;
	/* CR1 Configuration */
	//
	if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		// Full Duplex: Clear the BIDIMODE bit (Bit 15)
		tempreg &= ~(1 << 15);
	}
	else
	if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		// Half Duplex: Set the BIDIMODE bit (Bit 15)
		tempreg |= (1 << 15);
	}
	else
	if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RX)
	{
		//Simplex
		tempreg &= ~(1 << 15);
		tempreg |= (1 << 10);	// Rx only
	}

	// Master/Slave selection
	tempreg |= (pSPIHandle->SPI_Config.SPI_DeviceMode << 2);

	// Baud rate control
	tempreg |= (pSPIHandle->SPI_Config.SPI_SclkSpeed << 3);

	// Data Frame Format
	tempreg |= (pSPIHandle->SPI_Config.SPI_DFF << 11);

	// SW Slave Management
	tempreg |= (pSPIHandle->SPI_Config.SPI_SSM << 9);

	// CPOL
	tempreg |= (pSPIHandle->SPI_Config.SPI_CPOL << 1);

	// CPHA
	tempreg |= (pSPIHandle->SPI_Config.SPI_CPHA << 0);

	pSPIHandle->pSPIx->CR1 = tempreg;
}



