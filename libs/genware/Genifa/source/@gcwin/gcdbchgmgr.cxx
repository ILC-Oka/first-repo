#include "genifa.h"
#include "gprivate.h"
#include "gwdb.h"
#include "gcdbchgmgr.hpp"
#include "gcdatabase.hpp"

extern GCDataBase* GWDBInstance( void );

extern GPIFunctionTable gftFunctionTable;

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定および各メンバ変数の
 *						初期化を行う。
 */
GCDBChgMgr::GCDBChgMgr()
{
	GCDataBase *pDBInstance;	/* GUIデータベースのインスタンスのポインタ */
	
	m_usType = GDB_CHGMGR;
	
	m_pIsChgFlags = NULL;
	m_pWriteFlags = NULL;
	m_ulFlagSize = 0;
	
	m_pObserver = NULL;
	
	pDBInstance = GWDBInstance();
	pDBInstance->AddChgMgr( this );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCDBChgMgr::~GCDBChgMgr()
{
	GCDataBase *pDBInstance;	/* GUIデータベースのインスタンスのポインタ */

	pDBInstance = GWDBInstance();

	if( pDBInstance != NULL ){
		pDBInstance->RemoveChgMgr( this );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ取得
 *
 *	<parameter>		:	size_t stAllocateBlock;	:取得メモリサイズ
 *
 *	<return>		:	NULL:取得失敗
 *						NULL以外:取得したメモリへのポインタ
 *
 *	<description>	:	オブジェクトで使用するメモリを確保する。
 *
 */
#ifdef ENABLE_EXCEPTION
void *GCDBChgMgr::operator new( size_t stAllocateBlock ) throw()
#else
void *GCDBChgMgr::operator new( size_t stAllocateBlock )
#endif
{
    return GMMemoryAlloc( GMEM_SPACE_GWIN, 0, stAllocateBlock );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ解放
 *
 *	<parameter>		:	void *pvMem;	:解放するメモリ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトで使用したメモリを解放する。
 *
 */
void GCDBChgMgr::operator delete( void *pvMem )
{
    GMMemoryFree( GMEM_SPACE_GWIN, 0, pvMem );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	Observerオブジェクト設定
 *
 *	<parameter>		:	GCBaseWindow *pObserver;	:Observerオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	Observerオブジェクトを設定する。
 *
 */
#ifdef GMULTITASK
void GCDBChgMgr::SetObserver( GCBaseWindow *pObserver, short nLogicalTaskID )
#else	/* GMULTITASK */
void GCDBChgMgr::SetObserver( GCBaseWindow *pObserver )
#endif	/* GMULTITASK */
{
	m_pObserver = pObserver;

#ifdef GMULTITASK
	m_nLogicalTaskID = nLogicalTaskID;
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
short GCDBChgMgr::IsChangeData( unsigned short usGDBID )
{
	unsigned char ucRet;
	GCDataBase *pDBInstance = GWDBInstance();

	if( usGDBID >= pDBInstance->GetDBNum() ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	
	/* 変更フラグを確認 */
	ucRet = m_pIsChgFlags[(usGDBID >> 3)] & ( 0x01 << (usGDBID & 0x07) );
	
	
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
void GCDBChgMgr::UpdateProc()
{
	if( m_ulFlagSize == 0 ){
		return;	/* データが格納されていない場合は、即終了 */
	}
	
	/* セマフォ取得 */
	if( gftFunctionTable.fpGPIGetDBSemaphore != NULL ){
		if( !gftFunctionTable.fpGPIGetDBSemaphore( -1 ) ){
			return;
		}
	}
	
	/* 変更フラグを書込み用から読出し用にコピー */
	memcpy( m_pIsChgFlags, m_pWriteFlags, m_ulFlagSize );
	
	/* 書込み用変更フラグをクリア */
	memset( m_pWriteFlags, 0, m_ulFlagSize );
	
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
short GCDBChgMgr::OnNotifyInitDB( unsigned short usGDBNum )
{
	unsigned long ulFlagSize;	/* フラグのデータサイズ */
	
	if( usGDBNum == 0 ){
		return TRUE;
	}

	ulFlagSize = ( usGDBNum + 7 ) >> 3;	/* 更新フラグのデータサイズを算出 */
	
	m_pIsChgFlags = (unsigned char*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, ulFlagSize );
	m_pWriteFlags = (unsigned char*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, ulFlagSize );
	
	if( m_pIsChgFlags == NULL || m_pWriteFlags == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		if( m_pIsChgFlags != NULL ) GMMemoryFree( GMEM_SPACE_GWIN, 0, m_pIsChgFlags );
		if( m_pWriteFlags != NULL ) GMMemoryFree( GMEM_SPACE_GWIN, 0, m_pWriteFlags );
		
		return FALSE;
	}
	
	memset( m_pIsChgFlags, 0, ulFlagSize );
	memset( m_pWriteFlags, 0, ulFlagSize );
	
	/* フラグ配列のサイズを設定 */
	m_ulFlagSize = ulFlagSize;
	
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
short GCDBChgMgr::OnNotifyWriteDB( unsigned short usGDBID )
{
	GCDataBase *pDBInstance = GWDBInstance();

	if( usGDBID >= pDBInstance->GetDBNum() ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	
	/* 書込みフラグをセット */
	m_pWriteFlags[(usGDBID >> 3)] |= ( 0x01 << (usGDBID & 0x07) );
	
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
void GCDBChgMgr::OnNotifyReqUpdateDB()
{
#ifdef GMULTITASK
	GEMTSetEvent( GEMTCreateEventMessage( GM_DB_REQUEST_UPDATE, m_nLogicalTaskID, m_pObserver, (long)NULL, (long)NULL ), TRUE );
#else	/* GMULTITASK */
	GESetEvent( GECreateEventMessage( GM_DB_REQUEST_UPDATE, m_pObserver, (long)NULL, (long)NULL ), TRUE );
#endif	/* GMULTITASK */
}
