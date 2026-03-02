/** @file
	@brief 汎用イーサネットユニット定数値
*/
#ifndef __FINSMODBUSTCP_H__
#define __FINSMODBUSTCP_H__
#include <stdio.h>
#include <signal.h>
#include "CommonDef.h"

static inline void DBG_nop(...){}

//#define APETNTRACE

#ifdef APETNTRACE
	#define DBGTRACE printf
	#define ERROR_PRINT printf
#else 
	#define DBGTRACE DBG_nop
	#define ERROR_PRINT printf
#endif

// definition of PDU type
typedef enum {
	APETN_REQUEST = 0,
	APETN_RESPONSE
}APETN_PDUTYPE;

// TCP setting / definition
char  const ComuUnitName[]		= "APETN";
char  const FmtProfileFile[]	= "ApEtn.ini";


#endif // __FINSMODBUSTCP_H__
