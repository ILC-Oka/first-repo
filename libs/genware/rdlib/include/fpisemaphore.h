/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#ifndef _FPISEMAPHORE_H_
#define _FPISEMAPHORE_H_

#ifdef __cplusplus
extern "C" {
#endif

RDST_RESULT FPIInitHandlerSemaphore( HRDSTATE hState );
RDST_RESULT FPIQuitHandlerSemaphore( HRDSTATE hState );
RDST_RESULT FPIGetHandlerSemaphore( HRDSTATE hState, INT32 lTimeOut );
RDST_RESULT FPIReleaseHandlerSemaphore( HRDSTATE hState );

#ifdef __cplusplus
};
#endif

#endif /* _FPISEMAPHORE_H_ */
