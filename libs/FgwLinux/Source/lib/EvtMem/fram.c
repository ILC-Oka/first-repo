/*
	F-RAMアクセス制御
		<fram.c>

	Copyright (c) 2019 OMRON Corporation

	参考資料: Cypress CY15B104QN データシート (2018年10月19日)
*/
#include <fcntl.h>
#include <unistd.h>
#include "fram.h"

#ifndef NB_V1 //EmAccessFRAM.cに実装を移動する

#define FRAM_DEVICE_NAME		"/dev/mtdblock1"

uint32_t writeFram( uint32_t adrs, uint32_t bytes, const uint8_t *data )
{
	adrs &= (FRAM_SIZE - 1);
	if ( adrs + bytes > FRAM_SIZE )
		bytes = FRAM_SIZE - adrs;
	int fd = open(FRAM_DEVICE_NAME, O_WRONLY);
	lseek(fd, adrs, SEEK_SET);
	uint32_t nWritten = write(fd, data, bytes);
	close( fd );
	return nWritten;
}

uint32_t readFram( uint32_t adrs, uint32_t bytes, uint8_t *data )
{
	adrs &= (FRAM_SIZE - 1);
	if ( adrs + bytes > FRAM_SIZE )
		bytes = FRAM_SIZE - adrs;
	int fd = open(FRAM_DEVICE_NAME, O_RDONLY);
	lseek(fd, adrs, SEEK_SET);
	uint32_t nRead = read(fd, data, bytes);
	close( fd );
	return nRead;
}

#endif //NB_V1
