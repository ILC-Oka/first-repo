// (c) Copyright OMRON Corporation 1999
// All Rights Reserved

#include "FgwLog_Gen.h"

//--------------------------------
// Generic lib Error Log Messages
//--------------------------------
tFgwLogMessageForm gLogForms_Gen[] = 
{
	{ eLogSemOpen, "shm_open error:%d,%s"},
	{ eLogMmap, "mmap error:%d,%s" },
	{ cFGWLOG_MSGTERMINATE, NULL },
};
