// @(h) CreateEvent.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emurate function module.
// Auther: K. Hara (Aug.02.'99)
//===========================================================================
// CreateEvent
//	This function creates a named or unnamed event object.
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
static error_code	EventCompulsionDelete(LPCTSTR lpName)
{
	return( 0 );
}

//---------------------------------------------------------------------------
//Parameters
//	lpEventAttributes	points to security attributes.	(not support)
//	bManualReset		flag for manual-reset event.	(not support)
//	bInitialState		flag for initial state.
//								TRUE :signal
//								FALSE:non signal
//	lpName				points to event-object name.
//Return Values
//	If the function succeeds, the return value is a handle to the event	object.
//	If the function fails, the return value is NULL.
//---------------------------------------------------------------------------
HANDLE	CreateEvent(LPSECURITY_ATTRIBUTES lpEventAttributes, BOOL bManualReset, BOOL bInitialState, LPCTSTR lpName)
{
	return( NULL );
}

