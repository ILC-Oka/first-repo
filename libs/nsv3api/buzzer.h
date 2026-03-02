/*
	ブザー制御
		<buzzer.h>

	Copyright (c) 2019 OMRON Corporation
*/
#pragma once
#include <stdint.h>

void buzzerOn( void );
void buzzerOff( void );
void setBuzzerFreq( uint16_t freq );

