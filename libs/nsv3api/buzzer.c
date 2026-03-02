
/*
	ブザー制御
		<buzzer.c>

	Copyright (c) 2019 OMRON Corporation
*/
#include "buzzer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>

#define DEFAULT_PERIOD	"500000"
#define DEFAULT_DCYCLE	"250000"

void buzzerOn( void )
{
	return;
}

void buzzerOff( void )
{
}

void setBuzzerFreq( uint16_t freq )
{
	return;
}
