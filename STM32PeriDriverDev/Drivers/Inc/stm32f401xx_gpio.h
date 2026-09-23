/*
 * stm32f401xx_gpio.h
 *
 *  Created on: Aug 31, 2026
 *      Author: Nandhu
 */

#ifndef INC_STM32F401XX_GPIO_H_
#define INC_STM32F401XX_GPIO_H_

#include "stm32f401xx.h"

// We are making 2 variables,
//	1. _PinConfig_t for deciding 'for which Configuration',
//  2. _Handle_t 'for which GPIO & what CONFIG'

/*
 * Create a structure to hold all configuration options for a GPIO pin
 */
 typedef struct{
	uint8_t GPIO_PinNumber;			// Pin number (0-15)
	uint8_t GPIO_PinMode;			// Mode: Input/Output/AltFn/Analog
	uint8_t GPIO_PinSpeed;			// Speed: Low/Medium/High/Very High
	uint8_t GPIO_PinPuPdControl;	// Pull-Up / Pull-Down
	uint8_t GPIO_PinOPType;			// Output Type
	uint8_t GPIO_PinAltFunction;	// Alternate function
}GPIO_PinConfig_t;

/*
 * Handle structure for a GPIO pin
 */
typedef struct
{
	GPIO_RegDef_t *pGPIOx;        	  // Pointer to GPIO port base address
    GPIO_PinConfig_t GPIO_PinConfig;  // Pin configuration settings
} GPIO_Handle_t;

/*
 * GPIO PIN NUMBER MACROS
 */
#define GPIO_PIN_0 			0
#define GPIO_PIN_1 			1
#define GPIO_PIN_2 			2
#define GPIO_PIN_3 			3
#define GPIO_PIN_4 			4
#define GPIO_PIN_5 			5
#define GPIO_PIN_6 			6
#define GPIO_PIN_7 			7
#define GPIO_PIN_8 			8
#define GPIO_PIN_9 			9
#define GPIO_PIN_10 		10
#define GPIO_PIN_11 		11
#define GPIO_PIN_12 		12
#define GPIO_PIN_13 		13
#define GPIO_PIN_14 		14
#define GPIO_PIN_15 		15

/*
 * GPIO PIN MODE MACROS
 */
#define GPIO_MODE_IN 		0
#define GPIO_MODE_OUT 		1
#define GPIO_MODE_ALTFN		2
#define GPIO_MODE_ANALOG 	3
// Interrupt modes (custom values > 3)
#define GPIO_MODE_IT_FT    	4   // Input with falling edge trigger
#define GPIO_MODE_IT_RT    	5   // Input with rising edge trigger
#define GPIO_MODE_IT_RFT   	6   // Input with rising/falling edge trigger
/*
 * GPIO PIN SPEED MACROS
 */
#define GPIO_SPEED_LOW		0
#define GPIO_SPEED_MEDIUM	1
#define GPIO_SPEED_HIGH		2
#define GPIO_SPEED_VERYHIGH	3

/*
 * GPIO PIN PULL-UP/DOWN MACROS
 * GPIO pin pull-up/pull-down configuration
 */
#define GPIO_NO_PUPD       	0   // No pull-up, pull-down
#define GPIO_PIN_PU        	1   // Pull-up
#define GPIO_PIN_PD        	2   // Pull-down

/*
 * GPIO PIN TYPE MACROS
 * GPIO pin output types
 */
#define GPIO_PUSH_PULL		0
#define GPIO_OPEN_DRAIN		1

/********************************************************
 * 	GPIO Peripheral Clock Control
 ********************************************************/
void GPIO_PeripheralClkControl(GPIO_RegDef_t *pGPIOx, uint8_t EnOrDi);

/********************************************************
 * 	GPIO Initialization	& De-Initialization
 ********************************************************/
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

/********************************************************
 *  GPIO Write & Read functions
 ********************************************************/
uint8_t GPIO_ReadfromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
void GPIO_WritetoOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value);

uint16_t GPIO_ReadfromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WritetoOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);

void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);



#endif /* INC_STM32F401XX_GPIO_H_ */
