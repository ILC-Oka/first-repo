//[NSV3 Porting]: File to be removed: TBD

#if 0
#include "runv3commoninclude.h"
#include "CNSPortPermit.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

CNSPortPermit::CNSPortPermit()
{
	return ;
}

bool CNSPortPermit::ev_prohibit()
{
	return 0;
}

bool CNSPortPermit::prohibit(short host)
{
	return 0;
}

bool CNSPortPermit::ev_permit()
{
	return 0;
}

void CNSPortPermit::destroy()
{
	return ;
}
#endif
