/*
	F-RAMアクセス制御
		<fram.h>

	Copyright (c) 2019 OMRON Corporation

	参考資料: Cypress CY15B104QN データシート (2018年10月19日)
*/
#pragma once
#include <stdint.h>

uint32_t writeFram( uint32_t adrs, uint32_t bytes, const uint8_t *data );
void readFram( uint32_t adrs, uint32_t bytes, uint8_t *data );

