/*==================================================================================================
* Project : RTD AUTOSAR 4.9
* Platform : CORTEXM
* Peripheral : S32K3XX
* Dependencies : none
*
* Autosar Version : 4.9.0
* Autosar Revision : ASR_REL_4_9_REV_0000
* Autosar Conf.Variant :
* SW Version : 7.0.1
* Build Version : S32K3_RTD_7_0_1_D2602_ASR_REL_4_9_REV_0000_20260206
*
* Copyright 2020 - 2026 NXP
*
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

/**
*   @file main.c
*
*   @addtogroup main_module main module documentation
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/* Including necessary configuration files. */
#include "Mcal.h"
#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Spi.h"
#include "Platform.h"
/* User includes */
#include "Thermistors.h"

/*!
  \brief The main function for the project.
  \details The startup initialization sequence is the following:
 * - startup asm routine
 * - main()
*/
int main(void)
{
	    /* Initialize the Mcu driver */
	    Mcu_Init(NULL_PTR);
	    Mcu_InitClock(McuClockSettingConfig_0);
		while(MCU_PLL_LOCKED != Mcu_GetPllStatus())
		{
			 ;
		}
		Mcu_DistributePllClock();
	    Mcu_SetMode(McuModeSettingConf_0);

	    Port_Init(NULL_PTR);

	    Platform_Init(NULL_PTR);
	    //Spi_Init(NULL_PTR);

	    Thermistors_Setup();

		while(1){
			Thermistors_Read_All_Banks();
		}
}

#ifdef __cplusplus
}
#endif

/** @} */
