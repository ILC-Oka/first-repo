#include "genifa.h"
#include "gprivate.h"
#include "gwdb.h"
#include "gdbchgmgr.h"
#include "gdatabase.h"

extern GDataBase* GWDBInstance( void );

extern GPIFunctionTable gftFunctionTable;

/*
 *	<summary>		:	GDBChgMgr用関数テーブル
 *
 *	<description>	:	GDBChgMgrおよびその親クラスで定義している関数
 *						テーブル構造体である。GDBChgMgrおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GDBChgMgr_VMT vmt=
{
	GDBChgMgr_MessageProcedure,
	GDBChgMgr_CallBackMessageProcedure,
	GDBChgMgr_IsChangeData,	/* 更新有無の確認			*/
#ifdef GMULTITASK
	GDBChgMgr_SetObserver,	/* Observerオブジェクト設定	*/
#else	/* GMULTITASK */
	GDBChgMgr_SetObserver,	/* Observerオブジェクト設定	*/
#endif	/* GMULTITASK */
	GDBChgMgr_UpdateProc,	/* 変更フラグ更新処理		*/
	GDBChgMgr_OnNotifyInitDB,	/* DB初期化時のコールバック */
	GDBChgMgr_OnNotifyWriteDB,	/* DB書込み時のコールバック */
	GDBChgMgr_OnNotifyReqUpdateDB,	/* DB更新要求時のコールバック */
};

/*
 *	<histroy>		:  1.00    Y.takahashi      関数作成		（2007/06/22)
 *
 *	<summary>		:	GDBChgMgr関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GDBChgMgrオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GDBChgMgr_VMT *GWGetGDBChgMgrVMT( void )
{
	return &vmt;
}

/*
 *	<histroy>		:  1.00    Y.Takahashi      関数作成		（2006/06/22)
 *
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GDataBaseオブジェクトのメモリを確保し、初期化を実施する。
 */
GDBChgMgr* GWNewGDBChgMgr( void )
{
	GDBChgMgr *pNewObject;

	pNewObject = (GDBChgMgr*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(GDBChgMgr));
	
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GDBChgMgr) );

	GWInitGDBChgMgr( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    Y.Takahashi      関数作成		（2006/06/22)
 *
 *	<summary>		:	オブジェクト削除
 *
 *	<parameter>		:	(i)GDBChgMgr* pSelf;	削除するオブジェクト
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GDBChgMgrオブジェクトの終了処理を実施し、メモリを解放する。
 */
void GWDeleteGDBChgMgr( GDBChgMgr* pSelf )
{
	GDataBase *pDBInstance;	/* GUIデータベースのインスタンスのポインタ */

	pDBInstance = GWDBInstance();

	if( pDBInstance != NULL ){
		GWGetVmt( GDataBase_VMT, pDBInstance )->RemoveChgMgr( pDBInstance, pSelf );
	}
	
    GMMemoryFree( GMEM_SPACE_GWIN, 0, (void*)pSelf );
}

/*
 *	<histroy>		:  1.00    Y.Takahashi      関数作成		（2007/06/22)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GDataBase* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GDataBaseオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGDBChgMgr( GDBChgMgr* pSelf )
{
	GDataBase *pDBInstance;	/* GUIデータベースのインスタンスのポインタ */
	
	if (pSelf == NULL) {
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	GWInitGObject( (GObject*)pSelf );
	((GObject*)pSelf)->vmt = (GObject_VMT*)&vmt;

	((GDBChgMgr*)pSelf)->usType = GDB_CHGMGR;
	
	((GDBChgMgr*)pSelf)->pIsChgFlags = NULL;
	((GDBChgMgr*)pSelf)->pWriteFlags = NULL;
	((GDBChgMgr*)pSelf)->ulFlagSize = 0;
	
	((GDBChgMgr*)pSelf)->pObserver = NULL;
	
	pDBInstance = GWDBInstance();
	if( pDBInstance != NULL ){
		GWGetVmt( GDataBase_VMT, pDBInstance )->AddChgMgr( pDBInstance, pSelf );
	}
	
	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	Observerオブジェクト設定
 *
 *	<parameter>		:	GBaseWindow *pObserver;	:Observerオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	Observerオブジェクトを設定する。
 *
 */
#ifdef GMULTITASK
void GDBChgMgr_SetObserver( void *pSelf, GBaseWindow *pObserver, short nLogicalTaskID )
#else	/* GMULTITASK */
void GDBChgMgr_SetObserver( void *pSelf, GBaseWindow *pObserver )
#endif	/* GMULTITASK */
{
	((GDBChgMgr*)pSelf)->pObserver = pObserver;

#ifdef GMULTITASK
	((GDBChgMgr*)pSelf)->nLogicalTaskID = nLogicalTaskID;
#endif	/* GMULTITASK */

}

/*
*   <histroy>:  1.00          インタフェース作成	
*
*	<summary>:	GUIデータベースオブジェクトの変更有無取得
*
*	<parameter>:	(i) unsigned short usGDBID；	GUIデータベースオブジェクトID
*
*	<return>:	TRUE:		変更あり
*				FALSE:		変更なし
*
*	<description>:	usGDBIDで指定したGUIデータベースオブジェクトの変更有無を取得する。
*
*	<exception>:	usGDBIDが範囲外の場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					
*/
short GDBChgMgr_IsChangeData( void *pSelf, unsigned short usGDBID )
{
	unsigned char ucRet;
	GDataBase *pDBInstance = GWDBInstance();

	if( usGDBID >= GWGetVmt( GDataBase_VMT, pDBInstance )->GetDBNum( pDBInstance ) ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	
	/* 変更フラグを確認 */
	ucRet = ((GDBChgMgr*)pSelf)->pIsChgFlags[(usGDBID >> 3)] & ( 0x01 << (usGDBID & 0x07) );
	
	
	return (short)( ( ucRet != 0 ) ? TRUE : FALSE );
}

/*
*   <histroy>:  1.00          インタフェース作成	
*
*	<summary>:	GUIデータベースオブジェクトの更新通知
*
*	<parameter>:	なし
*
*	<return>:		なし
*
*	<description>:	更新確認用フラグを更新する。
*					更新確認用フラグに書込フラグをコピーし、書込フラグをクリアする。
*
*	<exception>:	なし
*					
*/
void GDBChgMgr_UpdateProc( void *pSelf )
{
	if( ((GDBChgMgr*)pSelf)->ulFlagSize == 0 ){
		return;	/* データが格納されていない場合は、即終了 */
	}
	
	/* セマフォ取得 */
	if( gftFunctionTable.fpGPIGetDBSemaphore != NULL ){
		if( !gftFunctionTable.fpGPIGetDBSemaphore( -1 ) ){
			return;
		}
	}
	
	/* 変更フラグを書込み用から読出し用にコピー */
	memcpy( ((GDBChgMgr*)pSelf)->pIsChgFlags, ((GDBChgMgr*)pSelf)->pWriteFlags, ((GDBChgMgr*)pSelf)->ulFlagSize );
	
	/* 書込み用変更フラグをクリア */
	memset( ((GDBChgMgr*)pSelf)->pWriteFlags, 0, ((GDBChgMgr*)pSelf)->ulFlagSize );
	
	/* セマフォ解放 */
	if( gftFunctionTable.fpGPIReleaseDBSemaphore != NULL ){
		gftFunctionTable.fpGPIReleaseDBSemaphore();
	}
}

/*
*   <histroy>:  1.00          インタフェース作成	
*
*	<summary>:	DB初期化時のコールバック
*
*	<parameter>:	(i)unsigned short usGDBNum;	GUIデータベースの要素数
*
*	<return>:	処理成功：TRUE
*				処理成功：FALSE
*
*	<description>:	更新確認用フラグ/書込フラグを生成する。
*
*	<exception>:	更新確認用フラグ/書込フラグの生成に失敗した場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short GDBChgMgr_OnNotifyInitDB( void *pSelf, unsigned short usGDBNum )
{
	unsigned long ulFlagSize;	/* フラグのデータサイズ */
	
	if( usGDBNum == 0 ){
		return TRUE;
	}

	ulFlagSize = ( usGDBNum + 7 ) >> 3;	/* 更新フラグのデータサイズを算出 */
	
	((GDBChgMgr*)pSelf)->pIsChgFlags = (unsigned char*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, ulFlagSize );
	((GDBChgMgr*)pSelf)->pWriteFlags = (unsigned char*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, ulFlagSize );
	
	if( ((GDBChgMgr*)pSelf)->pIsChgFlags == NULL || ((GDBChgMgr*)pSelf)->pWriteFlags == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		if( ((GDBChgMgr*)pSelf)->pIsChgFlags != NULL ) GMMemoryFree( GMEM_SPACE_GWIN, 0, ((GDBChgMgr*)pSelf)->pIsChgFlags );
		if( ((GDBChgMgr*)pSelf)->pWriteFlags != NULL ) GMMemoryFree( GMEM_SPACE_GWIN, 0, ((GDBChgMgr*)pSelf)->pWriteFlags );
		
		return FALSE;
	}
	
	memset( ((GDBChgMgr*)pSelf)->pIsChgFlags, 0, ulFlagSize );
	memset( ((GDBChgMgr*)pSelf)->pWriteFlags, 0, ulFlagSize );
	
	/* フラグ配列のサイズを設定 */
	((GDBChgMgr*)pSelf)->ulFlagSize = ulFlagSize;
	
	return TRUE;
}

/*
*   <histroy>:  1.00          インタフェース作成	
*
*	<summary>:	DB書込み時のコールバック
*
*	<parameter>:	(i)unsigned short usGDBID;	GUIデータベースの要素ID
*
*	<return>:	処理成功：TRUE
*				処理成功：FALSE
*
*	<description>:	該当要素用の書込フラグをONする。
*
*	<exception>:	usGDBIDが範囲外の場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short GDBChgMgr_OnNotifyWriteDB( void *pSelf, unsigned short usGDBID )
{
	GDataBase *pDBInstance = GWDBInstance();

	if( usGDBID >= GWGetVmt( GDataBase_VMT, pDBInstance )->GetDBNum( pDBInstance ) ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	
	/* 書込みフラグをセット */
	((GDBChgMgr*)pSelf)->pWriteFlags[(usGDBID >> 3)] |= ( 0x01 << (usGDBID & 0x07) );
	
	return TRUE;
}

/*
*   <histroy>:  1.00          インタフェース作成	
*
*	<summary>:	DB更新要求時のコールバック
*
*	<parameter>:	なし
*
*	<return>:	なし
*
*	<description>:	Observerに更新要求を発行する
*
*/
void GDBChgMgr_OnNotifyReqUpdateDB( void *pSelf )
{
#ifdef GMULTITASK
	GEMTSetEvent( GEMTCreateEventMessage( GM_DB_REQUEST_UPDATE, ((GDBChgMgr*)pSelf)->nLogicalTaskID, ((GDBChgMgr*)pSelf)->pObserver, (long)NULL, (long)NULL ), TRUE );
#else	/* GMULTITASK */
	GESetEvent( GECreateEventMessage( GM_DB_REQUEST_UPDATE, ((GDBChgMgr*)pSelf)->pObserver, (long)NULL, (long)NULL ), TRUE );
#endif	/* GMULTITASK */
}
