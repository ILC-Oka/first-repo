/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
//------------------------------------------------------
#include <malloc.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwTimer.h>
#include <Fgw/FgwError.h>

//------------------------------------------------------
//------------------------------------------------------
EXPORT void FgwTimer_defaultSigalarmHandler()
{
	/*do nothing*/
}
//------------------------------------------------------
pFgwTimerObj FgwTimer_new()
{
	pFgwTimerObj	timer = (pFgwTimerObj)calloc(1, sizeof(tFgwTimerObj));
	if ( timer == NULL )
	{
		mFgwError_pushOsError();
		return timer;
	}

	timer->timerId = (timer_t)-1;
	timer->handler = FgwTimer_defaultSigalarmHandler;
	timer->prevHandler = SIG_DFL;

	return timer;
}
//------------------------------------------------------
void FgwTimer_delete(
	pFgwTimerObj timerObj
	)
{
	if ( timerObj == NULL )
		return;

	if ( timerObj->timerId != (timer_t)-1 )
	{
		//-----------------------------------------
		// delete OS timer object
		//-----------------------------------------
		if ( timer_delete( timerObj->timerId ) == -1 )
			mFgwError_pushOsError();

		//------------------------------
		// restore Signal handler
		//------------------------------
		if ( timerObj->prevHandler != SIG_DFL )
		{
			//Linux has no member "notify_type"
			//if ( timerObj->spec.notify_type == _TNOTIFY_SLEEP)
			{
				signal(SIGALRM, timerObj->prevHandler);
			}
			//else if (timerObj->spec.notify_type == _TNOTIFY_SIGNAL)
			//{
			//	signal(timerObj->spec.data, timerObj->prevHandler);
			//}
		}
	}

	free(timerObj);
}
//------------------------------------------------------
BOOL FgwTimer_setSignalHandler(
	pFgwTimerObj timerObj,
	__sig_func handler
	)
{
	if ( timerObj == NULL )	
		return FALSE;

	timerObj->handler = handler;

	return TRUE;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT BOOL FgwTimer_resetAlarm(
	pFgwTimerObj timerObj
	)
{
	int iValue;

	if ( timerObj == NULL )
		return FALSE;

	//------------------------------
	// if OS timer object not created
	//------------------------------
	if ( timerObj->timerId == (timer_t)-1 )
		return TRUE;

	//------------------------------
	// reset OS timer
	//------------------------------
	timerObj->spec.it_value.tv_sec = 0;
	timerObj->spec.it_value.tv_nsec = 0;
	timerObj->spec.it_interval.tv_sec = 0;
	timerObj->spec.it_interval.tv_nsec = 0;

	iValue = timer_settime( 
					timerObj->timerId, 
					//TIMER_ADDREL,
					0,
					&timerObj->spec,
					NULL
					);
	if ( iValue == -1 )
	{
		//ERROR: timer_settime
		mFgwError_pushOsError();
	}

	//------------------------------
	// restore Signal handler
	//------------------------------
	if ( timerObj->prevHandler != SIG_DFL )
	{
		signal(SIGALRM, timerObj->prevHandler);
		timerObj->prevHandler = SIG_DFL;
	}

	return iValue != -1 ? TRUE : FALSE;
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
EXPORT BOOL FgwTimer_setAlarm(
	pFgwTimerObj timerObj,
	DWORD milisecond
	)
{
	//-------------------------------
	//IF waitTime eq INFINITE, clear timer
	//-------------------------------
	if ( milisecond == INFINITE )
	{
		return FgwTimer_resetAlarm( timerObj );
	}
	//-------------------------------
	//ELSE IF waitTime eq 0, 
	//-------------------------------
	else if (milisecond == 0 )
	{
		return TRUE;
	}
	//-------------------------------
	//ELSE
	//-------------------------------
	else
	{
		int iValue;

		//------------------------------
		// if TimerObj not created
		//------------------------------
		if ( timerObj->timerId == (timer_t)-1 )
		{
			int iValue;
			sigevent_t event;
#if 0
			timerObj->timerId = timer_create( 
									CLOCK_REALTIME, 
									NULL,	/*fire SIGALRM*/
									NULL
									);
#endif
			event.sigev_notify = SIGEV_SIGNAL;
			event.sigev_signo = SIGALRM;
			iValue = timer_create( 
									CLOCK_REALTIME, 
									//NULL,	/*fire SIGALRM*/
									&event,
									&timerObj->timerId
									);
			//if ( timerObj->timerId == (timer_t)-1 )
			if ( iValue == -1 )
			{
				//ERROR: timer_create
				mFgwError_pushOsError();
				return FALSE;
			}
		}

		//-------------------------------
		//save signale handler proc
		//-------------------------------
		timerObj->prevHandler = signal(SIGALRM, SIG_IGN);

		//-------------------------------
		//set signale handler proc
		//-------------------------------
		signal(SIGALRM, timerObj->handler);

		//-------------------------------
		//set OS timer
		//-------------------------------
		//Linux has no member "notify_type"
		//timerObj->spec.notify_type = _TNOTIFY_SLEEP;
		timerObj->spec.it_value.tv_sec = milisecond / 1000;
		timerObj->spec.it_value.tv_nsec = (milisecond % 1000)*1000*1000;
		timerObj->spec.it_interval.tv_sec = 0;
		timerObj->spec.it_interval.tv_nsec = 0;
		iValue = timer_settime( 
						timerObj->timerId, 
						//TIMER_ADDREL,
						0,
						&timerObj->spec,
						NULL
						);
		if ( iValue == -1 )
			mFgwError_pushOsError();

		return iValue != -1 ? TRUE : FALSE;
	}
}
