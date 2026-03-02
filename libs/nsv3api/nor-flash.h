/*
	NOR Flashのアクセス関数
		<nor-flash.h>

	Copyright (c) 2019 OMRON Corporation
*/
#pragma once
#include <stdint.h>
#include <stdbool.h>

#define BACKLIGHT_INDEX_SIZE	 32
#define BACKLIGHT_TABLE_SIZE	200
#define LED_TABLE_SIZE			 32

typedef struct {
	uint16_t model;
	uint16_t version;
	uint16_t checkSum;		// NOR check sum
} NSV3MakerInfo;

typedef struct {
	uint8_t  macAddress[6];
	uint16_t macSum;		// MAC check sum
} NSV3MacInfo;

int readSector( int start, int sectors, uint8_t *data );
int writeSector( int start, int sectors, const uint8_t *data );
int writeNSV3MakerInfo( const NSV3MakerInfo *info );
int readNSV3MakerInfo( NSV3MakerInfo *info );
int writeNSV3MacInfo( const uint8_t *mac );
int readNSV3MacInfo( NSV3MacInfo *info );
void readUserInfo( uint8_t *buff, int offset, int size );
void writeUserInfo( const uint8_t *buff, int offset, int size );
void getBacklightIndex( uint8_t *index );
void setBacklightIndex( const uint8_t *index );
void getBacklightTable( uint16_t *table );
void setBacklightTable( const uint16_t *table );
void getLedTable( uint8_t *table );
void setLedTable( const uint8_t *table );

void writeOpeningImage( uint16_t width, uint16_t height, const uint8_t *logo );
bool existOpeningImage( void );

