// (c) Copyright OMRON Corporation 1999
// All Rights Reserved
#ifndef _FgwLog_Gen_h_
#define _FgwLog_Gen_h_

#include <Fgw/FgwLog.h>

#ifdef __cplusplus
extern "C" {
#endif
//--------------------------------
// Error Log
//--------------------------------
enum
{
	eLogSemOpen, 
	eLogMmap,
	eLogEnd
};

extern tFgwLogMessageForm gLogForms_Gen[];
#ifdef __cplusplus
};
#endif
#endif //_FgwLog_Gen_h_
