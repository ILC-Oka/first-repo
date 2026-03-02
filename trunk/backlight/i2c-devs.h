/*
	I2C デバイス制御
		<i2c-devs.h>

	Copyright (c) 2019 OMRON Corporation
*/
#pragma once
#include "nsv3-defs.h"

void initNju6063( void );
void setLedBrightness( uint8_t brightness );
#if NSV3_NAND_WIDTH == 16
uint8_t readModel( void );
#endif	// NSV3_NAND_WIDTH

#if NSV3_PANEL_SIZE == 15
uint8_t readSdDipsw( void );
#endif	// NSV3_PANEL_SIZE

