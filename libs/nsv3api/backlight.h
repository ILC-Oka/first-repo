/*
	バックライト制御
		<backlight.h>

	Copyright (c) 2019 OMRON Corporation
*/
#pragma once
void setBacklight( uint8_t brightness );
uint8_t getBacklight( void );
void lcdPowerSequenceOn( void );
void lcdPowerSequenceOff( void );
void setBacklight200( uint8_t brightness );
