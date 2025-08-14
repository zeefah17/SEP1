/*****************************************************************************
 @Project	: 
 @File 		: BSP.c
 @Details  	:
 @Author	: 
 @Hardware	: 
 
 --------------------------------------------------------------------------
 @Revision	:
  Ver  	Author    	Date        	Changes
 --------------------------------------------------------------------------
   1.0  Name     XXXX-XX-XX  		Initial Release
   
******************************************************************************/
#include <Common.h>
#include "BSP.h"


/*****************************************************************************
 Define
******************************************************************************/


/*****************************************************************************
 Type definition
******************************************************************************/


/*****************************************************************************
 Global Variables
******************************************************************************/
extern void EXTI2_US0_ECHO_IRQHandler( uint32_t Status );
extern void EXTI5_US1_ECHO_IRQHandler( uint32_t Status );
extern void EXTI6_US2_ECHO_IRQHandler( uint32_t Status );
extern void EXTI7_US3_ECHO_IRQHandler( uint32_t Status );
extern void EXTI10_DIST1_RDY_IRQHandler( uint32_t Status );
extern void EXTI11_DIST2_RDY_IRQHandler( uint32_t Status );

/*****************************************************************************
 Local Variables
******************************************************************************/
void IRQInit( void )
{
	NVIC_EnableIRQ( EXTI2_IRQn );
	NVIC_EnableIRQ( EXTI9_5_IRQn );
	NVIC_EnableIRQ( EXTI15_10_IRQn );
}


/*****************************************************************************
 Implementation
******************************************************************************/
void EXTI0_IRQHandler( void )
{
	uint32_t irqStatus = EXTI->PR1;
	UNUSE( irqStatus );
}

void EXTI2_IRQHandler( void )
{
	uint32_t irqStatus = EXTI->PR1;
	if(0 != (irqStatus&EXTI_PR1_PIF2))
	{
		EXTI2_US0_ECHO_IRQHandler( irqStatus );
		EXTI->PR1 = EXTI_PR1_PIF2;
	}
}

void EXTI9_5_IRQHandler( void )
{
	uint32_t irqStatus = EXTI->PR1;
	
	if(0 != (irqStatus&EXTI_PR1_PIF5))
	{
		EXTI5_US1_ECHO_IRQHandler( irqStatus );
		EXTI->PR1 = EXTI_PR1_PIF5;
	}
	
	if(0 != (irqStatus&EXTI_PR1_PIF6))
	{
		EXTI6_US2_ECHO_IRQHandler( irqStatus );
		EXTI->PR1 = EXTI_PR1_PIF6;
	}
	
	if(0 != (irqStatus&EXTI_PR1_PIF7))
	{
		EXTI7_US3_ECHO_IRQHandler( irqStatus );
		EXTI->PR1 = EXTI_PR1_PIF7;
	}
}

void EXTI15_10_IRQHandler( void )
{
	uint32_t irqStatus = EXTI->PR1;
	if(0 != (irqStatus&EXTI_PR1_PIF10))
	{
		EXTI10_DIST1_RDY_IRQHandler( irqStatus );
		EXTI->PR1 = EXTI_PR1_PIF10;
	}	
	
	if(0 != (irqStatus&EXTI_PR1_PIF11))
	{
		EXTI11_DIST2_RDY_IRQHandler( irqStatus );
		EXTI->PR1 = EXTI_PR1_PIF11;
	}
}

/*****************************************************************************
 Callback functions
******************************************************************************/


/*****************************************************************************
 Local functions
******************************************************************************/


/*****************************************************************************
 Interrupt functions
******************************************************************************/






















