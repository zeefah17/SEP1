/*****************************************************************************
 @Project	  : 
 @File 		  : 
 @Details  	: All Ports and peripherals configuration                    
 @Author	  : 
 @Hardware	: 
 
 --------------------------------------------------------------------------
 @Revision	:
  Ver  	Author    	Date        	Changes
 --------------------------------------------------------------------------
   1.0  Name     XXXX-XX-XX  		Initial Release
   
******************************************************************************/

#ifndef __HAL_DOT_H__
#define __HAL_DOT_H__

#include "stdint.h"

/*****************************************************************************
 Define
******************************************************************************/
#define GPIO_MODE_INPUT 	0x00U
#define GPIO_MODE_OUTPUT 	0x01U
#define GPIO_MODE_AF		0x02U
#define GPIO_MODE_ANALOGUE	0x03U

#define GPIO_PULL_DIS		0x00U
#define GPIO_PULL_UP		0x01U
#define GPIO_PULL_DWN		0x02U

#define GPIO_SPEED_MIN		0x00U
#define GPIO_SPEED_MEDIUM	0x01U
#define GPIO_SPEED_HIGH 	0x02U
#define GPIO_SPEED_MAX 		0x03U

#define GPIO_PWM_AF1		0x01U
#define GPIO_PWM_AF2		0x02U
#define GPIO_I2C1_AF4		0x04U
#define GPIO_SPI1_AF5		0x05U
#define GPIO_SPI2_AF5		0x05U
#define GPIO_UART5_AF5		0x05U
#define GPIO_SPI3_AF6       0x06U
#define GPIO_USART1_AF7		0x07U
#define GPIO_USART2_AF7		0x07U
#define GPIO_UART7_AF8		0x08U
#define GPIO_LPUART_AF12	12

/*****************************************************************************
 Define - Pins
******************************************************************************/
#define PA_LD2_GREEN		5U // user LED on Nucleo
#define PA_RIGHT_RGB		9U
#define PA_LEFT_RGB			10U

#define PA_BUZZER			0U

#define PB_MP3_LEFT			4U
#define PA_MP3_RIGHT		8U

#define PC_LCD_RESET		0U
#define PC_LCD_DC			4U
#define PC_LCD_BL			3U

#define PB_LCD_SPI2_CS		12U
#define PB_LCD_SPI2_CLK		13U
#define PB_LCD_SPI2_MISO	14U
#define PB_LCD_SPI2_MOSI	15U

/* ToF */
#define PC_LASER1_IRQ       10U
#define PC_TOF1_XSHUT       11U

#define PA_LASER2_IRQ       11U
#define PA_TOF2_XSHUT       12U

/* Ultrasound */
#define PB_US0_TRIG          10U  // US0 TRIG
#define PB_ECHO_US0          2U   // US0 ECHO

#define PB_US1_TRIG          11U   // US1 TRIG
#define PB_ECHO_US1          5U  // US1 ECHO

#define PB_US2_TRIG          0U   // US2 TRIG
#define PC_ECHO_US2          6U  // US2 ECHO

#define PB_US3_TRIG          1U   // US3 TRIG
#define PC_ECHO_US3          7U  // US3 ECHO

/*****************************************************************************
 Type definition
******************************************************************************/


/*****************************************************************************
 Macro
******************************************************************************/
#define BIT( x )					(1U<<(x))

/* LEDs */

// Green_LED
#define LED_LD2_ON()				(GPIOA->BSRR = BIT(PA_LD2_GREEN))
#define LED_LD2_OFF()				(GPIOA->BSRR = (BIT(PA_LD2_GREEN)<<16U))
#define LED_LD2_SET( x )            ((x)? LED_LD2_ON() : LED_LD2_OFF())

// Left RGB
#define LED_LEFT_RGB_ON()			(GPIOA->BSRR = BIT(PA_LEFT_RGB))
#define LED_LEFT_RGB_OFF()			(GPIOA->BSRR = (BIT(PA_LEFT_RGB)<<16U))
#define LED_LEFT_RGB_SET( x )       ((x)? LED_LEFT_RGB_ON() : LED_LEFT_RGB_OFF())

// Right RGB
#define LED_RIGHT_RGB_ON()			(GPIOA->BSRR = BIT(PA_RIGHT_RGB))
#define LED_RIGHT_RGB_OFF()			(GPIOA->BSRR = (BIT(PA_RIGHT_RGB)<<16U))
#define LED_RIGHT_RGB_SET( x )      ((x)? LED_RIGHT_RGB_ON() : LED_RIGHT_RGB_OFF())

/* Buzzer */
#define BUZZ_ON()					(GPIOA->BSRR = BIT(PA_BUZZER))
#define BUZZ_OFF()					(GPIOA->BSRR = (BIT(PA_BUZZER)<<16U))
#define BUZZ_SET( x )          		((x)? BUZZ_ON() : BUZZ_OFF())

/* MP3 */
#define MP3_LEFT_OFF()				(GPIOB->BSRR = BIT(PB_MP3_LEFT))
#define MP3_LEFT_ON()				(GPIOB->BSRR = (BIT(PB_MP3_LEFT)<<16U))
#define MP3_LEFT_SET( x )           ((x)? MP3_LEFT_ON() : MP3_LEFT_OFF())

#define MP3_RIGHT_OFF()				(GPIOA->BSRR = BIT(PA_MP3_RIGHT))
#define MP3_RIGHT_ON()				(GPIOA->BSRR = (BIT(PA_MP3_RIGHT)<<16U))
#define MP3_RIGHT_SET( x )          ((x)? MP3_RIGHT_ON() : MP3_RIGHT_OFF())

/* LCD */
#define LCD_RESET_LOW()				(GPIOC->BSRR = (BIT(PC_LCD_RESET)<<16U))
#define LCD_RESET_HIGH()			(GPIOC->BSRR = BIT(PC_LCD_RESET))
#define LCD_RESET_SET( x )			((x)? LCD_RESET_HIGH() : LCD_RESET_LOW())

#define LCD_DC_HIGH()				(GPIOC->BSRR = BIT(PC_LCD_DC))
#define LCD_DC_LOW()				(GPIOC->BSRR = (BIT(PC_LCD_DC)<<16U))
#define LCD_DC_SET( x )				((x)? LCD_DC_HIGH() : LCD_DC_LOW())

#define LCD_BL_ON()					(GPIOC->BSRR = BIT(PC_LCD_BL))
#define LCD_BL_OFF()				(GPIOC->BSRR = (BIT(PC_LCD_BL)<<16U))
#define LCD_BL_SET( x )				((x)? LCD_BL_ON() : LCD_BL_OFF())

#define LCD_CS_LOW()				(GPIOB->BSRR = (BIT(PB_LCD_SPI2_CS)<<16U))
#define LCD_CS_HIGH()               (GPIOB->BSRR = BIT(PB_LCD_SPI2_CS))

/* ToF */
#define TOF1_XSHUT_ON()            (GPIOC->BSRR = BIT(PC_TOF1_XSHUT))
#define TOF1_XSHUT_OFF()           (GPIOC->BRR = BIT(PC_TOF1_XSHUT))
#define TOF1_XSHUT_SET( x )        ((x)? TOF1_XSHUT_ON() : TOF1_XSHUT_OFF())

#define TOF2_XSHUT_ON()            (GPIOA->BSRR = BIT(PA_TOF2_XSHUT))
#define TOF2_XSHUT_OFF()           (GPIOA->BRR = BIT(PA_TOF2_XSHUT))
#define TOF2_XSHUT_SET( x )        ((x)? TOF2_XSHUT_ON() : TOF2_XSHUT_OFF())

/* US */
#define US0_TRIG_ON()				(GPIOB->BSRR = BIT(PB_US0_TRIG))
#define US0_TRIG_OFF()				(GPIOB->BRR = BIT(PB_US0_TRIG))
#define US0_TRIG_SET( x )			((x)? US0_TRIG_ON() : US0_TRIG_OFF())
#define IN_US0_ECHO()           	(GPIOB->IDR & BIT(PB_ECHO_US0))
   
#define US1_TRIG_ON()           	(GPIOB->BSRR = BIT(PB_US1_TRIG))
#define US1_TRIG_OFF()				(GPIOB->BRR = BIT(PB_US1_TRIG))
#define US1_TRIG_SET( x )			((x)? US1_TRIG_ON() : US1_TRIG_OFF())
#define IN_US1_ECHO()           	(GPIOB->IDR & BIT(PB_ECHO_US1))

#define US2_TRIG_ON()           	(GPIOB->BSRR = BIT(PB_US2_TRIG))
#define US2_TRIG_OFF()				(GPIOB->BRR = BIT(PB_US2_TRIG))
#define US2_TRIG_SET( x )			((x)? US2_TRIG_ON() : US2_TRIG_OFF())
#define IN_US2_ECHO()           	(GPIOC->IDR & BIT(PC_ECHO_US2))

#define US3_TRIG_ON()           	(GPIOB->BSRR = BIT(PB_US3_TRIG))
#define US3_TRIG_OFF()				(GPIOB->BRR = BIT(PB_US3_TRIG))
#define US3_TRIG_SET( x )			((x)? US3_TRIG_ON() : US3_TRIG_OFF())
#define IN_US3_ECHO()           	(GPIOC->IDR & BIT(PC_ECHO_US3))

/******************************************************************************
 Global functions
******************************************************************************/

/******************************************************************************
 @Description 	: 

 @param			: 
 
 @revision		: 1.0.0
 
******************************************************************************/
void PortInit( void );



#endif /* __HAL_DOT_H__ */









