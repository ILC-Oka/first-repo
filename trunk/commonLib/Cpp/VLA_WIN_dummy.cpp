#include "CprocCommonInclude.h"
#include "VLA_WIN.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

DLLExport ULONG WINAPI VLA_SendMsg(ULONG,ULONG,ULONG,ULONG,ULONG,PCHAR,ULONG)
{
	return 0;
}

DLLExport ULONG WINAPI VLA_RecvMsg(ULONG,ULONG *,ULONG *,ULONG *,PCHAR,ULONG)
{
	return 0;
}
