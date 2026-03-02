/*
	F-RAMアクセス制御
		<fram.c>

	Copyright (c) 2019 OMRON Corporation

	参考資料: Cypress CY15B104QN データシート (2018年10月19日)
*/
#include <fcntl.h>
#include <unistd.h>
#include "fram.h"

#define FRAM_DEVICE_NAME		"/dev/mtdblock1"

uint32_t writeFram( uint32_t adrs, uint32_t bytes, const uint8_t *data )
{
	return 0;
}

void readFram( uint32_t adrs, uint32_t bytes, uint8_t *data )
{
}

