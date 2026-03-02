/*
 *	(c) Copyright OMRON Corporation 1999
 *	All Rights Reserved
 */
#ifndef _FgwSerialUtil_h_
#define _FgwSerialUtil_h_

#include <FgwConfig.h>
#include <FgwGenericType.h>
#include <fins.h>
#include <finshead.h>
#include <vardata.h>

#ifdef __cplusplus
extern "C" {
#endif

/*	Terminater*/
#define	cTerminater					0x2A	/*	Terminater[*]	*/
#define	cDelimiter					0x0D	/*	Delimitter[CR]	*/
#define cSpace						0x20	/*	Space[ ]	*/


EXPORT BYTE WINAPI FgwSysway_calcFcs(
	BYTE* data,
	DWORD sizeofByte
	);
/*----------------------------------------
 *
 *----------------------------------------*/
EXPORT BOOL WINAPI FgwSysway_checkFcs(
	pFgwData data,
	int delimiterIndex
	);

/*======================================================
 * SYSWAY FA FINS
 *======================================================*/
typedef struct
{
	BYTE syswayUnitId;
	BYTE responseWaitTime;
	FINSPCI finsPci;
	DWORD dataSizeofByte;
	BYTE data[2048];
} tSyswayFaFinsData, *pSyswayFaFinsData;
/*----------------------------------------
 *
 * faFinsCommand -> "@xxFA"
 *----------------------------------------*/
EXPORT BOOL WINAPI FgwSyswayFa_makeSlaveResponse( 
	pFgwData uartSendData, 				/*out*/
	pSyswayFaFinsData faFinsCommand,	/*in*/
	LPFINSHEAD peerHead, 				/*in*/
	BYTE* peerData, 					/*in*/
	int peerDataSizeofByte				/*in*/
	);
/*----------------------------------------
 *
 * "@xxFA.." -> pSyswayFaFinsData
 *  without check FCS
 *----------------------------------------*/
EXPORT BOOL WINAPI FgwSyswayFa_convertMasterCommandToFins(
	pFgwData data,				/*in*/
	pSyswayFaFinsData faFins,	/*out*/
	int delimiterIndex			/*in*/
	);

/*======================================================*/
#ifdef __cplusplus
};
#endif

#endif /*_FgwSerialUtil_h_*/
