#ifndef _GDATABASE_H_
#define _GDATABASE_H_
#include "genifa.h"
#include "gwin.h"
#include "gwdb.h"
#include "gobject.h"
#include "gbasewindow.h"
#include "gdbchgmgr.h"
#ifdef GMULTITASK
#include "gbdlistms.h"
#else	/* GMULTITASK */
#include "gbdlist.h"
#endif	/* GMULTITASK */

#ifdef __cplusplus
extern "C" {
#endif

/* ChangeManagerへの参照を要素とするコンテナ */
#ifdef GMULTITASK
InterfaceList_MS( GDBCMList,GDBChgMgr )
#else	/* GMULTITASK */
InterfaceList( GDBCMList,GDBChgMgr )
#endif	/* GMULTITASK */

typedef struct GDataBase GDataBase;

typedef struct GDataBase_VMT{
	/* GObjectのメソッド */
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );

	/* GDataBaseのメソッド */
	/* データ読出し/書込み（外部タスク/スレッドへの公開可	排他制御あり） */
	short (*ReadData)( void* pSelf, unsigned short usGDBID, void *pData, unsigned long ulSize );					/* データ読出し */
	short (*WriteData)( void* pSelf, unsigned short usGDBID, void *pData, unsigned long ulSize, short fNotify );	/* データ書込み */
	
	/* 更新要求 */
	void (*RequestUpdate)( void* pSelf );
	
	/* 初期化/終了処理	*/
	short (*Init)( void* pSelf, const GDBObject *pDBObject, unsigned short usGDBNum  );
												/* 初期化			*/
	void (*Quit)( void* pSelf );				/* 終了				*/
	
	unsigned short (*GetDBNum)( void* pSelf );					/* データベースの要素数取得	*/

	/* ChangeManagerの追加/削除 */
	void (*AddChgMgr)( void* pSelf, GDBChgMgr* pChgMgr );		/* 追加 */
	void (*RemoveChgMgr)( void* pSelf, GDBChgMgr* pChgMgr );	/* 削除 */
}GDataBase_VMT;

/* GDataBaseのメンバ */
GDefClass( GDataBase, GObject )
	unsigned short usType;				/* 種類										*/
	
	const GDBObject *pGDBObjs;			/*	GUI DataBase Object配列の先頭アドレス	*/
	unsigned short usGDBNum; 				/*	GUI DataBase Object配列の要素数(初期化前：0)	*/
	
	GDBCMList gblChgMgr;					/*	ChangeManagerのリスト					*/
GDefEnd

/* GDataBase生成初期化関数群 */
GDataBase* GWNewGDataBase( void );
void GWDeleteGDataBase( GDataBase* pSelf );
const GDataBase_VMT *GWGetGDataBaseVMT( void );
short GWInitGDataBase( GDataBase* pSelf );

/* GDataBase専用関数群 */
short GDataBase_ReadData( void* pSelf, unsigned short usGDBID, void *pData, unsigned long ulSize );					/* データ読出し */
short GDataBase_WriteData( void* pSelf, unsigned short usGDBID, void *pData, unsigned long ulSize, short fNotify );	/* データ書込み */

/* 更新要求 */
void GDataBase_RequestUpdate( void* pSelf );

/* 初期化/終了処理	*/
short GDataBase_Init( void* pSelf, const GDBObject *pDBObject, unsigned short usGDBNum  );
											/* 初期化			*/
void GDataBase_Quit( void* pSelf );					/* 終了				*/

unsigned short GDataBase_GetDBNum( void* pSelf );					/* データベースの要素数取得	*/

/* ChangeManagerの追加/削除 */
void GDataBase_AddChgMgr( void* pSelf, GDBChgMgr* pChgMgr );		/* 追加 */
void GDataBase_RemoveChgMgr( void* pSelf, GDBChgMgr* pChgMgr );	/* 削除 */

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GDataBase_MessageProcedure				GObject_MessageProcedure
#define GDataBase_CallBackMessageProcedure		GObject_CallBackMessageProcedure

#ifdef __cplusplus
};
#endif

#endif	/* _GDATABASE_H_ */

