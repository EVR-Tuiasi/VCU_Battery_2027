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

static volatile uint16_t Thermistor_ADC_Values[8 * THERMISTOR_BANKS];
static volatile bool Thermistor_ADC_Errors[8 * THERMISTOR_BANKS];

void Wait_Settle(void)
{
	volatile int i = 5000;
	while (--i) {}
}

void Thermistors_Bank_Deactivate(int Bank)
{
	Port_SetPinDirection(PortGrounds[Bank], PORT_PIN_HIGH_Z);
}

void Thermistors_Bank_Activate(int Bank)
{
	Dio_WriteChannel(DioGrounds[Bank], STD_LOW);
	Port_SetPinDirection(PortGrounds[Bank], PORT_PIN_OUT);
}

void Thermistors_Setup(void)
{
	Adc_Init(NULL_PTR);

    Adc_SetupResultBuffer(AdcConf_AdcGroup_AdcGroup_0, ADC0_Buf);
    Adc_SetupResultBuffer(AdcConf_AdcGroup_AdcGroup_1, ADC1_Buf);

    for (int i = 0; i < THERMISTOR_BANKS; i++)
    {
    	Thermistors_Bank_Deactivate(i);
    }
}

/**
 * Wrapper around Adc_StartGroupConversation, Adc_GetGroupStatus and Adc_ReadGroup
 */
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

/**
 * Reads the 2 ADC groups (ADC_0 and ADC_1 which we use)
 */
Std_ReturnType Thermistors_Read_ADC_Groups(void)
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

// Bank = [0,15]
Std_ReturnType Thermistors_Read_Bank(int Bank)
{
    if (Bank < 0 || Bank >= THERMISTOR_BANKS)
    {
    	return E_NOT_OK;
    }

	Thermistors_Bank_Activate(Bank);
	Wait_Settle();

	Std_ReturnType Return_Status = Thermistors_Read_ADC_Groups();

	Thermistors_Bank_Deactivate(Bank);
	Wait_Settle();

	return Return_Status;
}

Std_ReturnType Thermistors_Read_All_Banks(void)
{
	for (int i = 0; i < THERMISTOR_BANKS; i++)
	{
		Std_ReturnType status = Thermistors_Read_Bank(i);

		for (int j = 0; j < 4; j++)
		{
			Thermistor_ADC_Values[i * 8 + j] = status == E_OK ? ADC0_Buf[j] : 0;
			Thermistor_ADC_Errors[i * 8 + j] = status != E_OK;
		}
		for (int j = 0; j < 4; j++)
		{
			Thermistor_ADC_Values[i * 8 + 4 + j] = status == E_OK ? ADC1_Buf[j] : 0;
			Thermistor_ADC_Errors[i * 8 + 4 + j] = status != E_OK;
		}
	}

	return E_OK;
}


