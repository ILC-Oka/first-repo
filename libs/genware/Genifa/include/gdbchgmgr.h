#ifndef _GDBCHGMGR_H_
#define _GDBCHGMGR_H_
#include "genifa.h"
#include "gwin.h"
#include "gobject.h"
#include "gbasewindow.h"

#ifdef __cplusplus
extern "C" {
#endif

/*	GUI DataBase Change Managerクラス	*/

typedef struct GDBChgMgr GDBChgMgr;

typedef struct GDBChgMgr_VMT{
	/* GObjectのメソッド */
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );

	/* GDBChgMgrのメソッド */
	short (*IsChangeData)( void* pSelf, unsigned short usGDBID );	/* 更新有無の確認			*/
	
	
#ifdef GMULTITASK
	void (*SetObserver)( void* pSelf, GBaseWindow *pObserver, short nLogicalTaskID );
													/* Observerオブジェクト設定	*/
#else	/* GMULTITASK */
	void (*SetObserver)( void* pSelf, GBaseWindow *pObserver );	/* Observerオブジェクト設定	*/
#endif	/* GMULTITASK */
	
	void (*UpdateProc)( void* pSelf );						/* 変更フラグ更新処理		*/
	
	/* GUIデータベースからのコールバック */
	short (*OnNotifyInitDB)( void* pSelf, unsigned short usGDBNum );	/* DB初期化時のコールバック */
	short (*OnNotifyWriteDB)( void* pSelf, unsigned short usGDBID );	/* DB書込み時のコールバック */
	void (*OnNotifyReqUpdateDB)( void* pSelf );				/* DB更新要求時のコールバック */
	
}GDBChgMgr_VMT;

/* GDBChgMgrのメンバ */
GDefClass( GDBChgMgr, GObject )
	unsigned short usType;				/* 種類										*/
	
	GBaseWindow *pObserver;			/* Observerオブジェクト						*/
	
	unsigned char *pIsChgFlags;			/*	更新確認フラグ配列の先頭アドレス			*/
	unsigned char *pWriteFlags;			/*	書込フラグ配列の先頭アドレス				*/
	unsigned long ulFlagSize;			/* 更新確認フラグ/書込フラグ配列のメモリサイズ	*/
#ifdef GMULTITASK
	short nLogicalTaskID;				/* Observerオブジェクトが属するタスクID		*/
#endif	/* GMULTITASK */
GDefEnd

/* GDBChgMgr生成初期化関数群 */
GDBChgMgr* GWNewGDBChgMgr( void );
const GDBChgMgr_VMT *GWGetGDBChgMgrVMT( void );
short GWInitGDBChgMgr( GDBChgMgr* pSelf );
void GWDeleteGDBChgMgr( GDBChgMgr* pSelf );

/* GDataBase専用関数群 */
short GDBChgMgr_IsChangeData( void* pSelf, unsigned short usGDBID );	/* 更新有無の確認			*/


#ifdef GMULTITASK
void GDBChgMgr_SetObserver( void* pSelf, GBaseWindow *pObserver, short nLogicalTaskID );
												/* Observerオブジェクト設定	*/
#else	/* GMULTITASK */
void GDBChgMgr_SetObserver( void* pSelf, GBaseWindow *pObserver );	/* Observerオブジェクト設定	*/
#endif	/* GMULTITASK */

void GDBChgMgr_UpdateProc( void* pSelf );						/* 変更フラグ更新処理		*/

/* GUIデータベースからのコールバック */
short GDBChgMgr_OnNotifyInitDB( void* pSelf, unsigned short usGDBNum );	/* DB初期化時のコールバック */
short GDBChgMgr_OnNotifyWriteDB( void* pSelf, unsigned short usGDBID );	/* DB書込み時のコールバック */
void GDBChgMgr_OnNotifyReqUpdateDB( void* pSelf );				/* DB更新要求時のコールバック */

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GDBChgMgr_MessageProcedure				GObject_MessageProcedure
#define GDBChgMgr_CallBackMessageProcedure		GObject_CallBackMessageProcedure

#ifdef __cplusplus
};
#endif

#endif /* _GDBCHGMGR_H_ */
