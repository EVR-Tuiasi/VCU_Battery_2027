/*
 * Thermistors.c
 *
 *  Created on: Dec 15, 2026
 *      Author: Andrei Sonea
 */
#include "Thermistors.h"
#include "Adc.h"
#include "Dio.h"
#include "Port.h"

static Adc_ValueGroupType ADC0_Buf[4];  /* ADC_1, ADC_2, ADC_4, ADC_5 */
static Adc_ValueGroupType ADC1_Buf[4];  /* ADC_3, ADC_6, ADC_7, ADC_8 */

void Thermistors_Setup(void)
{
	Adc_Init(NULL_PTR);

    Adc_SetupResultBuffer(AdcConf_AdcGroup_AdcGroup_0, ADC0_Buf);
    Adc_SetupResultBuffer(AdcConf_AdcGroup_AdcGroup_1, ADC1_Buf);


}

Std_ReturnType Thermistors_Read_Group(Adc_GroupType Group, Adc_ValueGroupType * DataBufferPtr)
{
	Adc_StatusType status = ADC_BUSY;

	Adc_StartGroupConversion(Group);

	while ((status = Adc_GetGroupStatus(Group)) == ADC_BUSY) {}

	if (status != ADC_STREAM_COMPLETED && status != ADC_COMPLETED)
	{
		return E_NOT_OK;
	}

	return Adc_ReadGroup(Group, DataBufferPtr);
}

Std_ReturnType Thermistors_Read_Groups(void)
{
	if (Thermistors_Read_Group(AdcConf_AdcGroup_AdcGroup_0, ADC0_Buf) == E_NOT_OK)
	{
		return E_NOT_OK;
	}

	if (Thermistors_Read_Group(AdcConf_AdcGroup_AdcGroup_1, ADC1_Buf) == E_NOT_OK)
	{
		return E_NOT_OK;
	}

	return E_OK;

}
