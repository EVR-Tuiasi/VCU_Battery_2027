/*
 * Thermistors.h
 *
 *  Created on: Dec 15, 2026
 *      Author: Andrei Sonea
 */

#ifndef INCLUDE_THERMISTORS_H_
#define INCLUDE_THERMISTORS_H_

#include "Dio.h"
#include "Port.h"

#define THERMISTOR_BANKS 16

static const Dio_ChannelType DioGrounds[THERMISTOR_BANKS] =
{
    DioConf_DioChannel_GND_1,
    DioConf_DioChannel_GND_2,
    DioConf_DioChannel_GND_3,
    DioConf_DioChannel_GND_4,
    DioConf_DioChannel_GND_5,
    DioConf_DioChannel_GND_6,
    DioConf_DioChannel_GND_7,
    DioConf_DioChannel_GND_8,
    DioConf_DioChannel_GND_9,
    DioConf_DioChannel_GND_10,
    DioConf_DioChannel_GND_11,
    DioConf_DioChannel_GND_12,
    DioConf_DioChannel_GND_13,
    DioConf_DioChannel_GND_14,
    DioConf_DioChannel_GND_15,
    DioConf_DioChannel_GND_16
};

static const Port_PinType PortGrounds[THERMISTOR_BANKS] =
{
	PortConf_PortPin_GND_1,
	PortConf_PortPin_GND_2,
	PortConf_PortPin_GND_3,
	PortConf_PortPin_GND_4,
	PortConf_PortPin_GND_5,
	PortConf_PortPin_GND_6,
	PortConf_PortPin_GND_7,
	PortConf_PortPin_GND_8,
	PortConf_PortPin_GND_9,
	PortConf_PortPin_GND_10,
	PortConf_PortPin_GND_11,
	PortConf_PortPin_GND_12,
	PortConf_PortPin_GND_13,
	PortConf_PortPin_GND_14,
	PortConf_PortPin_GND_15,
	PortConf_PortPin_GND_16
};

void Thermistors_Setup(void);
Std_ReturnType Thermistors_Read_Bank(int Bank);
Std_ReturnType Thermistors_Read_All_Banks(void);

#endif /* INCLUDE_THERMISTORS_H_ */
