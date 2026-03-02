/*
	ブザー制御
		<buzzer.h>

	Copyright (c) 2019 OMRON Corporation
*/
#pragma once
#include <stdint.h>

extern "C" void buzzerOn( void );
extern "C" void buzzerOff( void );
void setBuzzerFreq( uint16_t freq );

