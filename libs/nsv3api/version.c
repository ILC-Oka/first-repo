/*
	バージョン情報
		<version.c>

	Copyright (c) 2019 OMRON Corporation
*/
#include <stdio.h>
#include "version.h"

#define VERSION		"NSV3 API Ver %d.%d.%d  %s  %s"

static char version[64];

const char *getVersion( void )
{
	sprintf(version, VERSION, 0, 0, 0, __DATE__, __TIME__);
	return version;
}

