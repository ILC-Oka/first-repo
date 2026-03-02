/*
	バックライト制御
		<backlight.h>

	Copyright (c) 2019 OMRON Corporation
*/
#pragma once
extern "C" void setBacklight( uint8_t brightness );
uint8_t getBacklight( void );
void backlightOn( void );
void backlightOff( void );
