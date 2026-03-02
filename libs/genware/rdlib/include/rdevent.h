/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#ifndef _RDEVENT_H_
#define _RDEVENT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "rduser.h"
#include "rdstate.h"

#define RD_MAX_EVENT_MESSAGE	50

typedef struct tagRDEventMessage{
	INT16			priority;	/* 優先順位		*/
	INT16			target;		/* 送信先		*/
	RDST_EVENT_ID	event;		/* イベントID	*/
	RDST_LPARAM		lparam;		/* 付加情報1	*/
	RDST_UPARAM		uparam;		/* 付加情報2	*/
}RDEventMessage;

typedef struct RDEvent{
	UINT16	uiRead;
	UINT16	uiWrite;
	UINT16	uiCount;
	UINT8	arrayUseFlag[RD_MAX_EVENT_MESSAGE];
	RDEventMessage arrayEventMessage[RD_MAX_EVENT_MESSAGE];
	void*	hEventWait;
	void*	hEventSemaphore;
}*HRDEVENT, RDEVENT;

RDST_RESULT RDSTInitEvent( HRDEVENT hEvent );
RDST_RESULT RDSTQuitEvent( HRDEVENT hEvent );
RDST_RESULT RDSTSetEvent( HRDEVENT hEvent, RDST_EVENT_ID event, INT16 priority, RDST_LPARAM lparam, RDST_UPARAM uparam );
RDST_RESULT RDSTGetEvent( HRDEVENT hEvent, INT16 priority, RDEventMessage *pEventMessage, INT32 lTimeOut );
RDST_RESULT RDSTSetEventTo( HRDEVENT hEvent, INT16 target, RDST_EVENT_ID event, INT16 priority, RDST_LPARAM lparam, RDST_UPARAM uparam );
RDST_RESULT RDSTInsertEventTop( HRDEVENT hEvent, INT16 target, RDST_EVENT_ID event, INT16 priority, RDST_LPARAM lparam, RDST_UPARAM uparam );
#ifdef __cplusplus
};
#endif

#endif /* _RDEVENT_H_ */
