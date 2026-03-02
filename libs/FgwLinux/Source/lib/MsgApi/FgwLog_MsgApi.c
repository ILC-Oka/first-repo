// (c) Copyright OMRON Corporation 1999
// All Rights Reserved

#include "FgwLog_MsgApi.h"

//--------------------------------
// Generic lib Error Log Messages
//--------------------------------
tFgwLogMessageForm gLogForms_MsgApi[] = 
{
	{ eLogDeliveError, "Coudn't find PeerUnit"},
	{ eLogSendError, "Send failed:errno %d, %s"},
	{ eLogSyntaxErrorThreePair, "SyntaxErr on getThreeNumericPair:[%s]"},
	{ eLogSyntaxErrorTwoPair, "SyntaxErr on getTwoNumericPair:[%s]"},
	{ eLogUnlockError, "Fatal: %s(@%d) FgwShmem_unlock failed"},
	{ eLogNotFoundRouteTable, "Coudn't find RouteTable on file[%s]"},
	{ eLogDuplicateNetOnLocalTable, "duplicate Local Network(#%d) on RouteTable"},
	{ cFGWLOG_MSGTERMINATE, NULL },
};
