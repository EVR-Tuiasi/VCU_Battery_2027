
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

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define BMS_SPI_CHANNEL 0U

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
Spi_DataBufferType writeBuffer[64], readBuffer[64];

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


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

	//CanMessaging_Test();
	//UartMessaging_Test();

	Spi_SetupEB(BMS_SPI_CHANNEL, writeBuffer, readBuffer, 64U);

	for(uint8_t i = 0; i < 64; i++){
		writeBuffer[i] = 0xAA;
	}

	volatile uint32_t delei = 100000U;
	volatile Spi_SeqResultType res;

	while(1){
		Spi_SyncTransmit(0U);
		do{
			res =  Spi_GetSequenceResult(0U);
		}while(SPI_SEQ_PENDING == res);
		while(delei--);
		delei = 100000U;

	}
}


#ifdef __cplusplus
}
#endif

/** @} */
