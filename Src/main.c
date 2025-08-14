/*****************************************************************************
 @Project	:
 @File 		: main.c
 @Details  	: Main entry
 @Author	: mohammad hafeez
 @Hardware	: STM32
 
 ----------------------------------------------------------------------------
 @Revision	:
  Ver  	Author    	Date        	Changes
 ----------------------------------------------------------------------------
   1.0  XXXXXX     12-Feb-2023  	Initial Release
																	
*****************************************************************************/
#include <Common.h>
#include "Hal.h"
#include "IRQ.h"
#include "BSP.h"
#include "Timer.h"
#include "spim.h"
#include "LCD.h"
#include "gui.h"
#include "I2c.h"
#include "DistSensor.h"
#include "UbiquityMotor.h"
#include "Serial.h"
#include "UltraSound.h"
#include "Remote.h"


/* NOTE: Please follows code style provided. All tabs is 4 space */

/*****************************************************************************
 Define
************************"******************************************************/
#define SYS_TICK_MS 500 /* Software Timer with 500 ms */
#define LCD_BUF_SIZE			4096
#define LCD_UPDATE_MS			10

#define TOF_TOTAL               2
#define TOF_IRQ_TIMEOUT_MS		200

#define MOTOR_TICK_MS           10

#define TOTAL_USONIC          	4U
#define USONIC_TICK_MS        	100U  // measure ultrsound distances every USONIC_TICK_MS ms
#define USONIC_ECHO_TIMEOUT   	200U // timeout if no ECHO back

/*****************************************************************************
 Type definition
******************************************************************************/
typedef union _tagUS_Status
{
    uint32_t Status;    
    struct
    {
      uint32_t bUSonic0 :1;
      uint32_t bUSonic1 :1;
      uint32_t bUSonic2 :1;
      uint32_t bUSonic3 :1;
	  uint32_t bError0 	:1;
      uint32_t bError1 	:1;
      uint32_t bError2 	:1;
      uint32_t bError3 	:1;
      uint32_t Reserved :24;
    }b;
}US_STATUS, *PUS_STATUS;

/*****************************************************************************
 Global Variables
******************************************************************************/
void main_Delayms( int nMs );

/*****************************************************************************
 Const Local Variables
******************************************************************************/


/*****************************************************************************
 Local Variables
******************************************************************************/
static volatile int     	g_nSysTick = SYS_TICK_MS;
static volatile BOOL    	g_bSysTickReady = FALSE;
static volatile BOOL    	g_bToggle = FALSE;
static int 					g_nDelayms = 0;
static SPIM_HANDLE			g_SpimHandle;
static GUI_DATA				g_aBuf[LCD_BUF_SIZE];
static GUI_MEMDEV			g_MemDev;
volatile BOOL 				g_bLcdFree  = TRUE;

/* LCD */
static volatile int     	g_nLCDTick = LCD_UPDATE_MS;
static volatile BOOL    	g_nLCDTickReady = FALSE;
static uint32_t         	g_nCount = 0;

static uint32_t				g_nTimeSec = 0;

/* Timer 1 */
static TIMER_HANDLE     	g_Timer1Handle; /* This is timer 1 handle */
static TIMER_HOOK       	g_TImer1Hook;    /* This is hook 1 to timer 1 */

/* I2C */
static I2C_HANDLE			g_I2cHandle;
static I2C_HOOK             g_I2cHook;

/* ToF */
static VL53L0X_Dev_t 		g_hDistSensor[TOF_TOTAL];
static volatile BOOL        g_bDistSensorX = FALSE;
static int					g_nDistData[TOF_TOTAL] = {0};
static volatile int			g_nTofTrigCount = 0;
static volatile BOOL        g_bTofTriggered = FALSE;
static int                  g_nToFSensorCount = 0;
static volatile int			g_ToFIRQTimeoutCnt = 0;

/* MCB UART */
static UART_HANDLE          g_UartMCBHandle;
static char                 g_aUartMCBTxBuf[64];
static char                 g_aUartMCBRxBuf[64];
static volatile BOOL        g_abUartMCBReady = FALSE;

/* RC UART*/
static UART_HANDLE          g_UartRemoteHandle;
static char                 g_aUartRemoteTxBuf[64];
static char                 g_aUartRemoteRxBuf[64];
static volatile BOOL        g_abUartRemoteReady = FALSE;
static int                  g_nCmd = 0;


/*  Motor */
static volatile int         g_nMotorTick = MOTOR_TICK_MS;
static volatile BOOL        g_bMotorTickReady = FALSE;

/* Ultrasonic */
static USONIC_HANDLE      	g_USHandles[TOTAL_USONIC];
static volatile US_STATUS 	g_USonicStatus;
static volatile int       	g_nUSonicTick = USONIC_TICK_MS;
static volatile BOOL      	g_bUSonicTickReady = FALSE;

/* my variables */
static volatile int     	g_nLedTick = 180;
static volatile BOOL    	g_bLedToggle = FALSE;
static volatile BOOL    	g_bLedTickReady = FALSE;

static volatile uint32_t	g_nUS0_reading = 0;
static volatile uint32_t	g_nUS1_reading = 0;
static volatile uint32_t	g_nUS2_reading = 0;
static volatile uint32_t	g_nUS3_reading = 0;
static volatile uint32_t	g_nToFL_reading = 0;
static volatile uint32_t	g_nToFR_reading = 0;

static volatile uint8_t		g_nState = 0;

/*****************************************************************************
 Local functions
******************************************************************************/
static void main_SpimInit( void );
static void main_LcdInit( void );
static void main_I2cInit( void );
static void main_vl53Init( void );
static void main_UartInit( void );
static void RC_UartInit( void );
static void main_UltraSoundInit( void );
static void main_HostCmdExe( char *pCmd );


/* my functions */

/*****************************************************************************
 Callback functions
******************************************************************************/
static void main_cbGuiFrameEnd( void );
static void main_cbLcdTransferDone( void );
static void main_cbI2cDone( void );
static void main_cbUartRemoteOnRx( void );


/*****************************************************************************
 Implementation 
******************************************************************************/
int main( void )
{
	
	
	int dist = 0;
	BOOL res;
	char *cmd;
	
    BSPInit( );
	
	MP3_LEFT_OFF();
	MP3_RIGHT_OFF();
	BUZZ_OFF();
	
	/* Generate interrupt each 1 ms as system tick */
	SysTick_Config( SystemCoreClock / 1000 );
	TRACE("SystemCoreClock %dHz\r\n", SystemCoreClock);

	main_SpimInit();
	main_LcdInit();
	RC_UartInit();


	TimerInit( &g_Timer1Handle, 1U, 10000 );
	/* Start timer 1 now */
    TimerStart( &g_Timer1Handle );	

	main_I2cInit();
	main_vl53Init();

	main_UltraSoundInit();

	main_UartInit();
	MotorsInit( &g_UartMCBHandle );
    MotorsSetSpeeds( 25, 25 );  //Speed at 25 ticks/ 100ms

	/* NVIC Interrupt enable */
    IRQInit();

	USonicTrigger(&g_USHandles[0]); /* start the trigger for the 1st ultrasound sensor */
	
	/* Runtime for loop */
	for(;;)
    {	
		if( FALSE != g_bSysTickReady )
		{
			g_bSysTickReady = FALSE;

			/* Every 500ms per tick */    
			LED_LD2_SET(g_bToggle);
			g_bToggle = !g_bToggle;
			
			char chData[80];
			
			sprintf(chData, "%us| 0:%d,1:%d,2:%d,3:%d | L:%d,R:%d\r\n",g_nTimeSec, g_nUS0_reading,g_nUS1_reading,g_nUS2_reading,g_nUS3_reading,g_nToFL_reading,g_nToFR_reading);
			SerialWriteEx( &g_UartRemoteHandle, chData, strlen(chData));
			
			printf("sent! %d\r\n", sizeof(chData));
		}
		
		if( FALSE != g_bLedTickReady )
		{
			g_bLedTickReady = FALSE;

			if (g_nState != 3) {
				LED_LEFT_RGB_SET(g_bLedToggle);
				LED_RIGHT_RGB_SET(g_bLedToggle);
			} else {
				LED_LEFT_RGB_OFF();
				LED_RIGHT_RGB_OFF();
			}

			g_bLedToggle = !g_bLedToggle;
		}

        if( FALSE != g_nLCDTickReady )
		{
			if( 0 != g_bLcdFree )
			{
				g_nLCDTickReady = FALSE;
				g_bLcdFree = FALSE;
				/* Draw every block.Consume less time  */
				GUI_Draw_Exe(); 
			}
		}
		
		if( FALSE != g_bMotorTickReady )
        {
            g_bMotorTickReady = FALSE;
            MotorOnTimer(); // shall maintain at 50ms as required by ubiquity MCB
        }
		
		if( FALSE != g_bDistSensorX )
        {
            g_bDistSensorX = FALSE;
			
			if(0 == g_ToFIRQTimeoutCnt )
			{
				TRACE("TOF%d:IRQ Timeout. Reading might not be trusted\r\n", g_nToFSensorCount);
			}

			res = DistSensorRead(
					&g_hDistSensor[g_nToFSensorCount], 
					&g_nDistData[g_nToFSensorCount]
			);
			
			
			if( TRUE == res )
			{	
				if (g_nToFSensorCount == 0) {
					g_nToFR_reading = g_nDistData[g_nToFSensorCount];
				} else if (g_nToFSensorCount == 1) {
					g_nToFL_reading = g_nDistData[g_nToFSensorCount];
				}
				
				if (g_nUS0_reading <= 30) {
					g_nState = 3;
					TRACE("Stop\r\n");
					MotorsStop();
					MP3_LEFT_OFF();
					MP3_RIGHT_OFF();
					BUZZ_ON();
				}
				else if(g_nUS3_reading < g_nUS1_reading) {					
					TRACE("Left Wall HUG FUNCTION\r\n");
					BUZZ_OFF();
	
					if (g_nToFL_reading <= 400 && g_nState != 2) {
						g_nState = 2;
						TRACE("Right\r\n");
						MotorsFwdRight();
						MP3_LEFT_OFF();
						MP3_RIGHT_ON();
					} else if (g_nToFL_reading >= 400 && g_nToFL_reading <= 600 && g_nState != 0) {
						g_nState = 0;
						TRACE("Forward\r\n");
						MotorsMoveFront();
						MP3_LEFT_OFF();
						MP3_RIGHT_OFF();
					} else if (g_nToFL_reading >= 600 && g_nState != 1) {
						g_nState = 1;
						TRACE("Left\r\n");
						MotorsFwdLeft();
						MP3_LEFT_ON();
						MP3_RIGHT_OFF();
					}
				} else if (g_nUS3_reading > g_nUS1_reading) {
					TRACE("Right Wall HUG FUNCTION\r\n");
					BUZZ_OFF();
					
					if (g_nToFR_reading <= 390 && g_nState != 1) {
						g_nState = 1;
						TRACE("Left\r\n");
						MotorsFwdLeft();
						MP3_LEFT_ON();
						MP3_RIGHT_OFF();
					} else if (g_nToFR_reading >= 390 && g_nToFR_reading <= 600 && g_nState != 0) {
						g_nState = 0;
						TRACE("Forward\r\n");
						MotorsMoveFront();
						MP3_LEFT_OFF();
						MP3_RIGHT_OFF();
					} else if (g_nToFR_reading >= 600 && g_nState != 2) {
						g_nState = 2;
						TRACE("Right\r\n");
						MotorsFwdRight();
						MP3_LEFT_OFF();
						MP3_RIGHT_ON();
					}
				}
			}
			else
			{
				TRACE("TOF%d:Error\r\n", g_nToFSensorCount);
			}
			
			//Round robin kick the sensors
			g_nToFSensorCount++;
			
			if(g_nToFSensorCount>=TOF_TOTAL)
			{
				g_nToFSensorCount = 0;
			}
	
			res = DistSensorStart( &g_hDistSensor[g_nToFSensorCount] );
			if( FALSE == res )
			{
				TRACE("TOF%d:Error\r\n", g_nToFSensorCount);
			}
			g_ToFIRQTimeoutCnt = TOF_IRQ_TIMEOUT_MS;
        }
				
		if( FALSE != g_abUartRemoteReady )
		{
			g_abUartRemoteReady = FALSE;

			cmd = RemoteParse( &g_UartRemoteHandle );

            if( 0 != cmd )
			{
				main_HostCmdExe( cmd );
			}
		}

		
		if (FALSE != g_bUSonicTickReady)
		{
			g_bUSonicTickReady = FALSE;

			if( FALSE != g_USonicStatus.b.bUSonic0 )
			{
				g_USonicStatus.b.bUSonic0 = FALSE;
				
				if( FALSE != g_USonicStatus.b.bError0 )
				{
					g_USonicStatus.b.bError0 = FALSE;
					g_nUS0_reading = 999;
					TRACE( "US0: Err: Sensor fault " );
				}
				else
				{
					dist = USonicRead( &g_USHandles[0] );
					g_nUS0_reading = dist/100;
					
					TRACE( "US0: %d cm ", dist/100 );
				}
				
				USonicTrigger(&g_USHandles[1]);
			}

			if( FALSE != g_USonicStatus.b.bUSonic1 )
			{
				g_USonicStatus.b.bUSonic1 = FALSE;
				
				if( FALSE != g_USonicStatus.b.bError1 )
				{
					g_USonicStatus.b.bError1 = FALSE;
					g_nUS1_reading = 999;
					TRACE( "US1: Err: Sensor fault " );
				}
				else
				{
					dist = USonicRead( &g_USHandles[1] );
					g_nUS1_reading = dist/100;
					
					TRACE( "US1: %d cm ", dist/100 );
				}
				
				USonicTrigger(&g_USHandles[2]);
			}
			
			if( FALSE != g_USonicStatus.b.bUSonic2 )
			{
				g_USonicStatus.b.bUSonic2 = FALSE;
				
				if( FALSE != g_USonicStatus.b.bError2 )
				{
					g_USonicStatus.b.bError2 = FALSE;
					g_nUS2_reading = 999;
					TRACE( "US2: Err: Sensor fault " );
				}
				else
				{
					dist = USonicRead( &g_USHandles[2] );
					g_nUS2_reading = dist/100;
					TRACE( "US2: %d cm ", dist/100 );
				}
				
				USonicTrigger(&g_USHandles[3]);
			}
			
			if( FALSE != g_USonicStatus.b.bUSonic3 )
			{
				g_USonicStatus.b.bUSonic3 = FALSE;
				
				if( FALSE != g_USonicStatus.b.bError3 )
				{
					g_USonicStatus.b.bError3 = FALSE;
					g_nUS3_reading = 999;
					TRACE( "US3: Err: Sensor fault\r\n" );
				}
				else
				{
					dist = USonicRead( &g_USHandles[3] );
					g_nUS3_reading = dist/100;
					TRACE( "US3: %d cm\r\n", dist/100 );
				}
				
				USonicTrigger(&g_USHandles[0]);
			}
		}
		
		if( 0 != g_abUartMCBReady )
        {
            g_abUartMCBReady = FALSE;
            SerialRxEmpty( &g_UartMCBHandle );
            // Ignore incoming Uart bytes from MCB. Not in use.
        }
    }
}


/*****************************************************************************
 Callback functions
******************************************************************************/
void GUI_AppDraw( BOOL bFrameStart )
{
	static char buf0[20],buf1[20],buf2[15];

	if( TRUE == bFrameStart ) // framestart = TRUE indicate the display dynamic area can be updated.
	{
    /* choose one to display - count or time elapsed */
		//g_nCount++;
		//sprintf( buf0, "%08X", g_nCount);
		sprintf( buf0, "ToFL: %d", g_nToFL_reading);
		sprintf( buf1, "ToFR: %d", g_nToFR_reading);
		sprintf( buf2, "State %d", g_nState);
	}
		
	/* Set background to blue. Refer to gui.h for color code */
	GUI_Clear( ClrBlue ); 
	GUI_SetFont( &g_sFontCalibri24 );

	/* Display g_nCount string */
	GUI_PrintString( "STM32G474RE", ClrWhite, 5, 1);
	GUI_PrintString( "KEIL V5.36.0.0", ClrWhite, 5, 21 );
	GUI_PrintString( "STLINK-V3E", ClrWhite, 5, 41 );
	GUI_PrintString( buf0, ClrGreenYellow, 5, 61 );
	GUI_PrintString( buf1, ClrYellowGreen , 5, 81 );
	GUI_PrintString( buf2, ClrYellowGreen , 5, 101 );
}

static void main_cbLcdTransferDone( void )
{
	g_bLcdFree = TRUE;
}

static void main_cbGuiFrameEnd( void )
{
	g_bLcdFree = TRUE;
}

static void main_cbI2cDone( void )
{
	DistI2cInterruptHandler( &g_hDistSensor[g_nToFSensorCount] );
}

static void main_cbMCBOnRx( void )
{
   g_abUartMCBReady  = TRUE;
}

static void main_cbUS0OnTrigger( BOOL bON )
{
  US0_TRIG_SET( bON );
}

static void main_cbUS1OnTrigger( BOOL bON )
{
  US1_TRIG_SET( bON );
}

static void main_cbUS2OnTrigger( BOOL bON )
{
  US2_TRIG_SET( bON );
}

static void main_cbUS3OnTrigger( BOOL bON )
{
  US3_TRIG_SET( bON );
}

static void main_cbUS0OnReady( int Error )
{
	if( USONIC_SUCCESS != Error )
	{
		g_USonicStatus.b.bError0 = TRUE;
	}
	else
	{
		g_USonicStatus.b.bError0 = FALSE;
	}
	g_USonicStatus.b.bUSonic0 = TRUE;
}

static void main_cbUS1OnReady( int Error )
{
	if( USONIC_SUCCESS != Error )
	{
		g_USonicStatus.b.bError1 = TRUE;
	}
	else
	{
		g_USonicStatus.b.bError1 = FALSE;
	}
	
	g_USonicStatus.b.bUSonic1 = TRUE;
}

static void main_cbUS2OnReady( int Error )
{
	if( USONIC_SUCCESS != Error )
	{
		g_USonicStatus.b.bError2 = TRUE;
	}
	else
	{
		g_USonicStatus.b.bError2 = FALSE;
	}
	
	g_USonicStatus.b.bUSonic2 = TRUE;
}

static void main_cbUS3OnReady( int Error )
{
	if( USONIC_SUCCESS != Error )
	{
		g_USonicStatus.b.bError3 = TRUE;
	}
	else
	{
		g_USonicStatus.b.bError3 = FALSE;
	}
	
	g_USonicStatus.b.bUSonic3 = TRUE;
}

static void main_cbUartRemoteOnRx( void )
{
    g_abUartRemoteReady = TRUE;
	//SerialRxEmpty( &g_UartRemoteHandle );
}
/*****************************************************************************
 Local functions
******************************************************************************/
static void main_SpimInit( void )
{
	SpimInit(
        &g_SpimHandle,
        2,
        15000000U, 
        SPI_CLK_INACT_LOW,
        SPI_CLK_RISING_EDGE,
        SPI_DATA_SIZE_8 );
}

static void main_I2cInit( void )
{
	int res;
	NVIC_SetPriority( I2C1_EV_IRQn, 0x09 );
	res = I2cInit( &g_I2cHandle, 1U, 400000U ); /* I2C1 */
	ASSERT( I2C_STS_OK == res );

    I2cAddHook(
       &g_I2cHandle,
       &g_I2cHook,
       main_cbI2cDone );
}

static void main_LcdInit( void )
{
	int screenx;
	int screeny;
	
	/* g_SpimHandle shall be initialized before use */
	
	/* Choosing a landscape orientation */
	LcdInit( &g_SpimHandle, LCD_LANDSCAPE );
	
	/* Get physical LCD size in pixels */
	LCD_GetSize( &screenx, &screeny );
	
	/* Initialize GUI */
	GUI_Init(
		&g_MemDev,
		screenx,
		screeny,
		g_aBuf,
		sizeof(g_aBuf) );
	
	/* Switch to transfer word for faster performance */
	SpimSetDataSize( &g_SpimHandle, SPI_DATA_SIZE_16 );
	GUI_16BitPerPixel( TRUE );
	
	/* Clear LCD screen to Blue */
	GUI_Clear( ClrBlue );

    /* set font color background */
    GUI_SetFontBackColor( ClrBlue );
    
    /* Set font */
    GUI_SetFont( &g_sFontCalibri10 );
	
	LCD_AddCallback( main_cbLcdTransferDone );
	
	GUI_AddCbFrameEnd( main_cbGuiFrameEnd );
	
	/* Backlight ON */
	LCD_BL_ON();
}


static void main_vl53Init( void )
{
	/* Distance Sensor 1 */
    TOF1_XSHUT_OFF();
    TOF2_XSHUT_OFF();
    main_Delayms( 1000 );

    /* Enable Sensor 1 XSHUT to change its address before configuration */
    TOF1_XSHUT_ON();
    g_nToFSensorCount = 0; /* We define 0 for senseor 1, 1 for sensor 2 */
    main_Delayms( 1000 );

    DistSensorInit( &g_hDistSensor[0], &g_I2cHandle, 0x52 );
    DistSensorSetDevAddress( &g_hDistSensor[0], 0x02 );
    DistSensorConfigure( &g_hDistSensor[0], TOF_MODE_LONG_RANGE );
    main_Delayms( 1000 );
	
#if (TOF_TOTAL>1)
    /* Enable Sensor 2 XSHUT to change its address before configuration */
    TOF2_XSHUT_ON();
    g_nToFSensorCount = 1;
    main_Delayms( 1000 );

    DistSensorInit( &g_hDistSensor[1], &g_I2cHandle, 0x52 );
    DistSensorSetDevAddress( &g_hDistSensor[1], 0x06 );
    DistSensorConfigure( &g_hDistSensor[1], TOF_MODE_LONG_RANGE );
    main_Delayms( 1000 );
#endif
    g_nToFSensorCount = 0;
    DistSensorStart( &g_hDistSensor[0] );
	g_ToFIRQTimeoutCnt = TOF_IRQ_TIMEOUT_MS;
}

void main_Delayms( int nMs )
{
	g_nDelayms = nMs;
	
	while( 0 != g_nDelayms ){}
}

static void main_UartInit( void )
{
    int mcbRes = SerialInit(&g_UartMCBHandle, 1, 38400);
    ASSERT(mcbRes == UART_STS_OK);
	
	SerialConfig(
        &g_UartMCBHandle,
        UART_BITS_8,
        UART_NONE,
        UART_ONE);
	
	SerialBuffer(
        &g_UartMCBHandle,
        g_aUartMCBTxBuf,
        sizeof(g_aUartMCBTxBuf),
        g_aUartMCBRxBuf,
        sizeof(g_aUartMCBRxBuf));
		
	SerialAddCallback(&g_UartMCBHandle, 0, main_cbMCBOnRx);
}

static void RC_UartInit( void )
{
	int res;
   // Remote controller from esp32
    res = SerialInit( &g_UartRemoteHandle, 5, 921600 );
    ASSERT( res == UART_STS_OK );

    SerialConfig(
    	&g_UartRemoteHandle, 
    	UART_BITS_8, 
    	UART_NONE,
    	UART_ONE );

   SerialBuffer(
    	&g_UartRemoteHandle, 
    	g_aUartRemoteTxBuf,
    	sizeof(g_aUartRemoteTxBuf),
    	g_aUartRemoteRxBuf,
    	sizeof(g_aUartRemoteTxBuf) );

   SerialAddCallback( &g_UartRemoteHandle, 0, main_cbUartRemoteOnRx );
}

static void main_UltraSoundInit( void )
{
	/* Ultrasonic initialization */
	USonicInit( &g_Timer1Handle, 10000 );
  
	/* Add a callback to get notify when ultrasonic sensor is ready to be read */
	UsonicAddDevice( &g_USHandles[0], 0U, main_cbUS0OnTrigger, main_cbUS0OnReady );
	UsonicAddDevice( &g_USHandles[1], 1U, main_cbUS1OnTrigger, main_cbUS1OnReady );
	UsonicAddDevice( &g_USHandles[2], 2U, main_cbUS2OnTrigger, main_cbUS2OnReady );
	UsonicAddDevice( &g_USHandles[3], 3U, main_cbUS3OnTrigger, main_cbUS3OnReady );
}

static void main_HostCmdExe( char *pCmd )
{
	HOST_REQ_PKT *req = (HOST_REQ_PKT *)pCmd;
  
	
    switch( req->Cmd.Cmd )
    {
        case CMD_HOST_STOP:
			TRACE( "cmd: STOP\r\n" );
        break;

        case CMD_HOST_MOVE_FWD:
            TRACE( "cmd: FWD\r\n" );
        break;

        case CMD_HOST_MOVE_BWD:
            TRACE( "cmd: BWD\r\n" );
        break;

        case CMD_HOST_MOVE_LEFT:
            TRACE( "cmd: LEFT\r\n" );
        break;

        case CMD_HOST_MOVE_RIGHT:
			TRACE( "cmd: RIGHT\r\n" );
        break;
		
		case CMD_HOST_ROTATE_LEFT:
			TRACE( "cmd: ROTATE LEFT\r\n" );
        break;

        case CMD_HOST_ROTATE_RIGHT:
			TRACE( "cmd: ROTATE RIGHT\r\n" );
        break;
		
		case CMD_HOST_MOVE_FL:		// Not in use
            TRACE( "cmd: FRONT LEFT\r\n" );
        break;

        case CMD_HOST_MOVE_BL:		// Not in use
            TRACE( "cmd: BACK LEFT\r\n" );
        break;

        case CMD_HOST_MOVE_FR:		// Not in use
			TRACE( "cmd: FRONT RIGHT\r\n" );
        break;

        case CMD_HOST_MOVE_BR:		// Not in use
			TRACE( "cmd: BACK RIGHT\r\n" );
        break;

        default:
            TRACE( "cmd: Invalid\r\n" );
        break;
	}
}

/*****************************************************************************
 Interrupt functions
******************************************************************************/
void SysTick_Handler( void )
{
	/* NOTE:
	It is more efficient to compare to 0 for Cortex M
	*/

	g_nCount++;
	if (g_nCount == 1000)
	{
		//g_bSecTick = TRUE;
		g_nCount=0;
		
		/* Keep track of time based on 1 sec interval */ 
		g_nTimeSec++;
		if(g_nTimeSec > 24*60*60)
		{
			g_nTimeSec = 0;
		}
	}
	
	if(0 != g_nDelayms)
	{
		g_nDelayms--;
	}

	if( 0 != g_nSysTick ) // g_nSysTick counts down from SYS_TICK_MS
	{
		g_nSysTick--;
		if( 0 == g_nSysTick )
		{
			g_nSysTick = SYS_TICK_MS;
			g_bSysTickReady = TRUE;
		}
	}
	
	if( 0 != g_nLedTick ) // g_nSysTick counts down from SYS_TICK_MS
	{
		g_nLedTick--;
		if( 0 == g_nLedTick )
		{
			g_nLedTick = 180;
			g_bLedTickReady = TRUE;
		}
	}

	if( 0 != g_nLCDTick )
	{
		g_nLCDTick--;
		if( 0 == g_nLCDTick )
		{
			g_nLCDTick = LCD_UPDATE_MS;
			g_nLCDTickReady = TRUE;
		}
	}
	
	if( 0 != g_ToFIRQTimeoutCnt )
	{
		g_ToFIRQTimeoutCnt--;
		if( 0 == g_ToFIRQTimeoutCnt )
		{
			g_bDistSensorX = TRUE;
		}
	}
	
	if( 0 != g_nMotorTick )
    {
        g_nMotorTick--;

        if( 0 == g_nMotorTick )
        {
            g_nMotorTick = MOTOR_TICK_MS;
            g_bMotorTickReady = TRUE;
        }
    }
	
	if( 0 != g_nUSonicTick )
    {
        g_nUSonicTick--;

        if( 0 == g_nUSonicTick )
        {
            g_nUSonicTick = USONIC_TICK_MS;
            g_bUSonicTickReady = TRUE;
        }
    }
}

void EXTI2_US0_ECHO_IRQHandler( uint32_t Status )
{
	UsonicISR( &g_USHandles[0], IN_US0_ECHO() );
}

void EXTI5_US1_ECHO_IRQHandler( uint32_t Status )
{
	UsonicISR( &g_USHandles[1], IN_US1_ECHO() );
}

void EXTI6_US2_ECHO_IRQHandler( uint32_t Status )
{
	UsonicISR( &g_USHandles[2], IN_US2_ECHO() );
}

void EXTI7_US3_ECHO_IRQHandler( uint32_t Status )
{
	UsonicISR( &g_USHandles[3], IN_US3_ECHO() );
}

void EXTI10_DIST1_RDY_IRQHandler( uint32_t Status )
{
    UNUSE( Status );

    g_bDistSensorX = TRUE;
}

void EXTI11_DIST2_RDY_IRQHandler( uint32_t Status )
{
    UNUSE( Status );

    g_bDistSensorX = TRUE;
}
