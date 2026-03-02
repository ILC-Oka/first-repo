// (c) Copyright OMRON Corporation 1999
// All Rights Reserved
#ifndef _FgwLog_Em_h_
#define _FgwLog_Em_h_

#include <Fgw/FgwLog.h>
//--------------------------------
// Error Log
//--------------------------------
enum
{
	eLogHandleAllocError, 
	eLogProxyAttachError, 
	eLogPeerPortNotFound, 
	eLogSegmentInfo, 
	eLogdlopen, 
	eLogdlsym, 
	eLogEnd
};

extern tFgwLogMessageForm gLogForms_Em[];

//===================================
//	Error Stack Utility
//===================================
void EmError_push(
	DWORD code,
	LPTSTR file,
	DWORD line
	);
//--------------------------------
// Error Stack macro
//--------------------------------
#define mEmError_push( code )	\
			EmError_push( \
						code, \
						__FILE__,\
						__LINE__\
						)

#endif //_FgwLog_Em_h_
