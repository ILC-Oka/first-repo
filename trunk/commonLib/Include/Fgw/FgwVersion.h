/*
 *	(c) Copyright OMRON Corporation 1999,2000-2001
 *	All Rights Reserved
 */
#ifndef _FgwVersion_h_
#define _FgwVersion_h_

// FgwVersion.h : FinsGatewayQNX Version

typedef struct _tagFgwRuntimeVersion
{
	unsigned short versionNumber;
	char* versionString;
	char* targetString;
	char* releaseDateString;
	char* commentString;
} tFgwRuntimeVersion, *pFgwRuntimeVersion;

extern tFgwRuntimeVersion gFgwRuntimeVersion;
extern unsigned long gEmnetBuildNumber;

#define cFgwSdkVersion "FinsGateway Linux SDK Version 2.9"
#pragma message(cFgwSdkVersion)

#endif //_FgwVersion_h_
