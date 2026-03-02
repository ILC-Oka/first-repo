/*
	NOR Flashのアクセス関数
		<nor-flash.c>

	Copyright (c) 2019 OMRON Corporation
*/
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include "nor-flash.h"

#define NOR_DEVICE_NAME		"/dev/mtdblock0"

#define NOR_SECTOR_SIZE		4096		// 1 sector = 4096 bytes

// Sector number definition
#define NOR_SECTOR_MAKER	1661		// maker info-area
#define NOR_SECTOR_MACAD	1662		// MAC address
#define NOR_SECTOR_USER		1663		// user info-area
#define NOR_SECTOR_LOGO		1664		// Boot logo

// User area offset
#define NOR_BL_INDEX		   0		// Backlight index
#define NOR_BL_TABLE		  32		// Backlight table
#define NOR_LED_TABLE		 432		// Front LED table
#define NOR_LOGO_WIDTH		 464		// Boot logo width
#define NOR_LOGO_HEIGHT		 466		// Boot logo height

// LCD size definition
#define LCD_WIDTH_8_10		 640
#define LCD_HEIGHT_8_10		 480
#define LCD_WIDTH_12		 800
#define LCD_HEIGHT_12		 600
#define LCD_WIDTH_15		1024
#define LCD_HEIGHT_15		 768

static uint8_t norBuf[NOR_SECTOR_SIZE];

int readSector( int start, int sectors, uint8_t *data )
{
	return 0;
}

int writeSector( int start, int sectors, const uint8_t *data )
{
	return 0;
}

int readNSV3MakerInfo( NSV3MakerInfo *info )
{
	return 0;
}

int writeNSV3MacInfo( const uint8_t *mac )
{
	return 0;
}

int readNSV3MacInfo( NSV3MacInfo *info )
{
	return 0;
}

void readUserInfo( uint8_t *buff, int offset, int size )
{
}

void writeUserInfo( const uint8_t *buff, int offset, int size )
{
}

void getBacklightIndex( uint8_t *index )
{
}

void setBacklightIndex( const uint8_t *index )
{
}

void getBacklightTable( uint16_t *table )
{
}

void setBacklightTable( const uint16_t *table )
{
}

void getLedTable( uint8_t *table )
{
}

void setLedTable( const uint8_t *table )
{
}

void writeOpeningImage( uint16_t width, uint16_t height, const uint8_t *logo )
{
}

bool existOpeningImage( void )
{
	return true;
}

