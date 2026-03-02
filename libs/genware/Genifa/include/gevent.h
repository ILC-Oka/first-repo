#ifndef _GEVENT_H_
#define _GEVENT_H_
#include "genifa.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef	WIN32
#define MAX_EVENT_MESSAGE	50
#else /* WIN32 */
#define MAX_EVENT_MESSAGE	500
#endif/* WIN32 */
#define MAX_EVENT_TIMER 	10

/*
	メッセージ構造体
*/
typedef struct GEventMessage{
	unsigned long	ulMessage;		/* メッセージ種類		*/
	short			nLogicalTaskID; /* 送信先(タスク)		*/
	void *			pvTarget;		/* 送信先(オブジェクト) */
	long			lLParam;		/* イベント情報 		*/
	long			lUParam;		/* イベント情報 		*/
	unsigned long	ulLTime;		/* 発生時刻(下位)		*/
	unsigned long	ulUTime;		/* 発生時刻(上位)		*/
}GEventMessage;

/*
	イベントキュー構造体
 */
typedef struct tagGSystemEvent {
	char			cEvent; 		/* 使用(=TRUE)/ 		*/
									/*		未使用(=FALSE)	*/
	GEventMessage	gemEvent;		/* メッセージ構造体 	*/
} GSystemEvent;
typedef struct tagGEventQueue {
	short			nRead;			/* 読み出し位置 		*/
	short			nWrite; 		/* 書き込み位置 		*/
	GSystemEvent	gemSystem[MAX_EVENT_MESSAGE];
									/* キューバッファ		*/
} GEventQueue;

/*
	イベント配信先指定用特殊ID
 */
#define GE_TASK_MULTICAST		(-1)
#define GE_TASK_THIS			(-2)
#define	GE_TASK_OTHERS			(-3)
#define GE_TASK_CONTROL 		(-4)

/* GEvent Event Message (0x0000-0x0FFF) */
/* System (0x0000-0x00FF)				*/
#define GM_QUIT 				0x0000
#define GM_TIMER				0x0001
#define GM_CHAR 				0x0002
#define	GM_SETACTIVECOORDINATE	0x0003

/* Mouse(PD) (0x0100-0x01FF)		*/
#define GM_MOUSEMOVE			0x0100
#define GM_LBUTTONPRESS 		0x0101
#define GM_LBUTTONRELEASE		0x0102
#define GM_RBUTTONPRESS 		0x0103
#define GM_RBUTTONRELEASE		0x0104
#define GM_MBUTTONPRESS 		0x0105
#define GM_MBUTTONRELEASE		0x0106

/* Key (0x0200-0x02FF)				*/
#define GM_KEYPRESS 			0x0200
#define GM_KEYRELEASE			0x0201

/* 仮想キーコード*/
#define GK_BACKSPACE	0x08
#define GK_LEFT 		0x25
#define GK_UP			0x26
#define GK_RIGHT		0x27
#define GK_DOWN 		0x28
#define GK_DELETE		0x2E

#define GM_DUMMY				0x7FFF	/* ダミーイベント */

/* 状態遷移イベント閾値 */
#define GM_STATE_EVENT			0x8000

#ifndef _WIN32
#ifndef LONGLONG
/* 2005.02.21 H.Matsuo LONGLONG対応>> */
/* #define LONGLONG long long */
#define LONGLONG long
/* 2005.02.21 H.Matsuo LONGLONG対応<< */
#endif
#endif

/*	システム時間用変数定義(singnedで0～) */
#define TIME_VARIABLE		LONGLONG
#define TIME_VARIABLE_UMAX	2147483647UL
#define TIME_VARIABLE_LMAX	4294967295UL

#ifdef	GMULTITASK
/*
	Task ID Define.
 */
#define GTASKID_CONTROL		0	/* Control Task ID		*/

/* 各スクリーンのタスクIDは、アプリケーションコード中に	*/
/* GENSKETCHにより生成される							*/
#endif/*GMULTITASK*/

/*
	GEvent
 */
#ifndef GMULTITASK
short GEInitEvent(void);
void  GEQuitEvent(void);
#endif /* GMULTITASK */
GEventMessage GECreateEventMessage(unsigned long ulMessage, void *pvTarget, long lLParam, long lUParam);
short GESetEvent(GEventMessage gemMsg, short fMarge);
short GESetEventMessage( unsigned long ulMessage, void *pvTarget, long lLParam, long lUParam, short fMarge );
short GEGetEvent(GEventMessage *gemMsg, long lTimeOut);
void  GEClearTimerEvent(void *pvTarget, unsigned short usTimerID);
void  GEClearTargetEvent(void *pvTarget);
short GECheckEventEntry(unsigned long ulMessage);
GEventMessage *GECheckTargetEvent(unsigned long ulMessage);
GEventMessage *GEGetTargetEvent(unsigned long ulMessage);
short GEDeleteTargetEvent(unsigned long ulMessage);

/*
	GEvent(Multi Screen)
 */
#ifdef GMULTITASK
short GEMTInitEvent(short nLogicalTaskID);
void  GEMTQuitEvent(short nLogicalTaskID);
GEventMessage GEMTCreateEventMessage(unsigned long ulMessage, short nLogicalTaskID, void *pvTarget, long lLParam, long lUParam);
short GEMTSetEvent(GEventMessage gemMsg, short fMarge );
short GEMTGetEvent(short nLogicalTaskID, GEventMessage *gemMsg, long lTimeOut);
void  GEMTClearTimerEvent(short nLogicalTaskID, void *pvTarget, unsigned short usTimerID);
void  GEMTClearTargetEvent(short nLogicalTaskID, void *pvTarget);
short GEMTCheckEventEntry(short nLogicalTaskID, unsigned long ulMessage);
GEventMessage *GEMTCheckTargetEvent(short nLogicalTaskID, unsigned long ulMessage);
GEventMessage *GEMTGetTargetEvent(short nLogicalTaskID, unsigned long ulMessage);
short GEMTDeleteTargetEvent(short nLogicalTaskID, unsigned long ulMessage);
#endif
/*
	GTimer
 */
short GESetTimer( void *pvTarget, unsigned short usTimerID, unsigned long ulTimeOut ); 
void GEKillTimer( void *pvTarget, unsigned short usTimerID );
void GEKillTargetTimer(void *pvTarget);
void GECheckTimer( void );
short GESetSystemTime( GSystemTime *pSystemTime );
short GEGetSystemTime( GSystemTime *pSystemTime );
long GECompareSystemTime( GSystemTime *pSystemTime1,GSystemTime *pSystemTime2 );
GSystemTime GEDiffTime( GSystemTime *pstBefore, GSystemTime *pstNow );

/*
	GTask
 */
short	GTInitControlTask(void);
short	GTQuitControlTask(void);
short	GTCreateTask(short nLogicalTaskID, void *pTaskHandler, void *pArgument);
short	GTDeleteTask(short nLogicalTaskID);
short	GTTaskPreempt(void);
short	GTGetCurrentTaskID(void);

#define GEInitEvent_MS				GEMTInitEvent
#define GEQuitEvent_MS				GEMTQuitEvent
#define GECreateEventMessage_MS		GEMTCreateEventMessage
#define GESetEvent_MS				GEMTSetEvent
#define GEGetEvent_MS				GEMTGetEvent
#define GEClearTimerEvent_MS		GEMTClearTimerEvent
#define GEClearTargetEvent_MS		GEMTClearTargetEvent
#define GECheckEventEntry_MS		GEMTCheckEventEntry
#define GECheckTargetEvent_MS		GEMTCheckTargetEvent
#define GEGetTargetEvent_MS			GEMTGetTargetEvent
#define GEDeleteTargetEvent_MS		GEMTDeleteTargetEvent

#define	GTInitControlTask_MS		GTInitControlTask
#define	GTQuitControlTask_MS		GTQuitControlTask
#define	GTCreateTask_MS				GTCreateTask
#define	GTDeleteTask_MS				GTDeleteTask
#define	GTTaskPreempt_MS			GTTaskPreempt
#define	GTGetCurrentTaskID_MS		GTGetCurrentTaskID

#ifdef __cplusplus
};
#endif

#endif

