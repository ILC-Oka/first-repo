// (c) Copyright OMRON Corporation 1999
// All Rights Reserved

#include <Fgw/FgwError.h>
#include "FgwLog_Em.h"

//--------------------------------
// Generic lib Error Log Messages
//--------------------------------
tFgwLogMessageForm gLogForms_Em[] = 
{
	{ eLogHandleAllocError, "alloc handle failed"},
	{ eLogProxyAttachError, "%s: PROXY attach failed %d, %s"},
	{ eLogPeerPortNotFound, "Error: Em_sendEvent coudn't find app %s"},
	{ eLogSegmentInfo, "SegmentInfo: %s, Channels:%d, Conds:%d, Map:%d"},
	{ eLogdlopen, "dlopen faild: %s"},
	{ eLogdlsym, "dlsymfaild: %s"},
	{ cFGWLOG_MSGTERMINATE, NULL },
};

//===================================
//	Error Stack Utility
//===================================
void EmError_push(
	DWORD code,
	LPTSTR file,
	DWORD line
	)
{
	FgwErrorStack_push( 
			gFgwError, 
			eFgwErrorType_EvtMem, 
			code, 
			file, 
			line, 
			NULL
			);
}
