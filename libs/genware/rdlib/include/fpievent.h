/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#ifndef _FPIEVENT_H_
#define _FPIEVENT_H_

#ifdef __cplusplus
extern "C" {
#endif

RDST_RESULT FPIInitEvent( HRDEVENT hEvent );
RDST_RESULT FPIQuitEvent( HRDEVENT hEvent );
RDST_RESULT FPIOnSetEvent( HRDEVENT hEvent );
RDST_RESULT FPIOnGetEvent( HRDEVENT hEvent );
RDST_RESULT FPIWaitEvent( HRDEVENT hEvent, INT32 lTimeOut );
RDST_RESULT FPIGetEventSemaphore( HRDEVENT hEvent, INT32 lTimeOut );
RDST_RESULT FPIReleaseEventSemaphore( HRDEVENT hEvent );

#ifdef __cplusplus
};
#endif

#endif /* _FPIEVENT_H_ */
