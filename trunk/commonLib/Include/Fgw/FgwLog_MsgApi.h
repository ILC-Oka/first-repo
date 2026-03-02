// (c) Copyright OMRON Corporation 1999
// All Rights Reserved
#ifndef _FgwLog_MsgApi_h_
#define _FgwLog_MsgApi_h_

#include <Fgw/FgwLog.h>
//--------------------------------
// Error Log
//--------------------------------
enum
{
	eLogDeliveError, 
	eLogSendError, 
	eLogSyntaxErrorThreePair, 
	eLogSyntaxErrorTwoPair,
	eLogUnlockError, 
	eLogNotFoundRouteTable,
	eLogDuplicateNetOnLocalTable,
	eLogEnd
};

extern tFgwLogMessageForm gLogForms_MsgApi[];
#endif //_FgwLog_MsgApi_h_
