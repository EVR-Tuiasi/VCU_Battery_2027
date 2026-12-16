
#ifdef __cplusplus
extern "C" {
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcu.h"
#include "Port.h"
#include "Platform.h"
#include "Can_GeneralTypes.h"
#include "Can_43_FLEXCAN.h"
#include "CanIf.h"
#include "SchM_Can_43_FLEXCAN.h"
#include "CDD_Uart.h"
#include "Dio.h"
#include "Mcl.h"
#include "Gpt.h"
#include "Spi.h"
#include "CanMessaging.h"
#include "UartMessaging.h"

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef enum{
	SLEEP,
	TRANSCIEVER_WAKE_UP,
	BMS_WAKE_UP
}bmsState_t;
/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define BMS_SPI_CHANNEL 0U
#define DATA_LENGHT 64U
#define GPT_500US_TIMER 15000U
#define WAIT_TIMER_CHANNEL 1U

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
Spi_DataBufferType writeBuffer[DATA_LENGHT], readBuffer[DATA_LENGHT];
volatile uint8_t wait_over = 0;
bmsState_t currentBmsState = SLEEP;

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
void Wait_Timer_Timeout(void){
	wait_over = 1;
}

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

int main(void)
{
	Mcu_Init(NULL_PTR);
	Mcu_InitClock(McuModeSettingConf_0);
	while(MCU_PLL_LOCKED != Mcu_GetPllStatus())
	{
		 ;
	}
	Mcu_DistributePllClock();
	Mcu_SetMode(McuModeSettingConf_0);
	Mcl_Init(NULL_PTR);
	Port_Init(NULL_PTR);
	Platform_Init(NULL_PTR);
	Can_43_FLEXCAN_Init(NULL_PTR);
	CanIf_Init(NULL_PTR);
	Gpt_Init(NULL_PTR);
	Spi_Init(NULL_PTR);

	CanMessaging_Init();
	UartMessaging_Init();
	Gpt_EnableNotification(WAIT_TIMER_CHANNEL);

	//CanMessaging_Test();
	//UartMessaging_Test();

	Spi_SetupEB(BMS_SPI_CHANNEL, writeBuffer, readBuffer, DATA_LENGHT);

	volatile Spi_SeqResultType res;
	//RDCFGA
	for(int i = 0; i < DATA_LENGHT; i++){
		writeBuffer[i] = 0xFF;
	}
	writeBuffer[0] = 0x00;
	writeBuffer[1] = 0x02;
	writeBuffer[2] = 0x2B;
	writeBuffer[3] = 0x0A;

	uint8_t triedToWake = 0;

	while(1){
		if(currentBmsState == SLEEP){
			if(triedToWake == 0){
				Spi_SyncTransmit(0U);
				Gpt_StartTimer(WAIT_TIMER_CHANNEL, GPT_500US_TIMER);
				triedToWake = 1;
			}
			if(wait_over == 1){
				wait_over = 0;
				triedToWake = 0;
				currentBmsState = TRANSCIEVER_WAKE_UP;
			}
		}
		else{
			if(currentBmsState == TRANSCIEVER_WAKE_UP){
				if(triedToWake == 0){
					Spi_SyncTransmit(0U);
					Gpt_StartTimer(WAIT_TIMER_CHANNEL, GPT_500US_TIMER);
					triedToWake = 1;
				}
				if(wait_over == 1){
					wait_over = 0;
					currentBmsState = BMS_WAKE_UP;
				}
			}
			else{
				Spi_SyncTransmit(0U);
				do{
					res =  Spi_GetSequenceResult(0U);
				}while(SPI_SEQ_PENDING == res);
			}
		}
	}
}


#ifdef __cplusplus
}
#endif

/** @} */
