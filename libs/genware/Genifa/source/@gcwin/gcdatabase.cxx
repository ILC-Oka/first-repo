#include "genifa.h"
#include "gprivate.h"
#include "gcdatabase.hpp"

#ifdef GMULTITASK
#define _CTRL_TASK_ID 0	/* とりあえずのコントロールタスクID定義 */
#endif	/* GMULTITASK */

/* アプリケーションで唯一のGUIデータベースのインスタンスのポインタ格納用 */
static GCDataBase* g_pDBInstance = NULL;

extern GPIFunctionTable gftFunctionTable;

/* GCDBChgMgr*を要素とするコンテナの実装 */
#ifdef GMULTITASK
ImplementList_MS( GCDBCMList,GCDBChgMgr )
#else	/* GMULTITASK */
ImplementList( GCDBCMList,GCDBChgMgr )
#endif	/* GMULTITASK */


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	アプリケーションで唯一のGUIデータベースのインスタンスのポインタを取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	アプリケーションで唯一のGUIデータベースのインスタンスのポインタを取得
 *						まだ、GUIデータベースのインスタンスが生成されていない場合は、
 *						GUIデータベースのインスタンスの生成を行う。
 */
GCDataBase *GWDBInstance( void )
{
	if( g_pDBInstance == NULL ){
		g_pDBInstance = new GCDataBase();
	}

	return g_pDBInstance;
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	GUIデータベースの初期化
*
*	<parameter>:	(i) const GDBObject *pGDBObject;	GUIデータベーステーブル
*					(i) unsigned short usDBNum;			GUIデータベースオブジェクト配列数
*
*	<return>:	TRUE:	初期化成功
*				FALSE:	初期化失敗
*
*	<description>:	GUIデータベースの初期化を行い、GUIデータベーステーブルを登録する。
*
*	<exception>:	pGDBObjectがNULLの場合:
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値：FALSE
*					
*					usGDBNumが最大値を超えているの場合:
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値：FALSE
*					
*					メモリ領域の確保に失敗した場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値：FALSE
*
*/
short GWDBInit( const GDBObject *pDBObject, unsigned short usGDBNum  )
{
	GCDataBase *pDBInstance = GWDBInstance();

	return pDBInstance->Init( pDBObject, usGDBNum );
	
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	GUIデータベースの終了
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	アプリケーションで唯一のGUIデータベースのインスタンスを解放する
 */
void GWDBQuit( void )
{
	if( g_pDBInstance == NULL ){
		return;
	}

	g_pDBInstance->Quit();

	delete g_pDBInstance;
	g_pDBInstance = NULL;
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	GUIデータベースからの読出し
*
*	<parameter>:	(i) unsigned short usGDBID；	GUIデータベースオブジェクトID
*					(i) void *pData; 				GUIデータベースオブジェクトが管理する変数のデータを
*													受け取る変数へのポインタ
*					(i) unsigned long ulSize;		pDataのサイズ
*
*	<return>:	TRUE:	読出し成功
*				FALSE：	読出し失敗
*
*	<description>:	usGDBID で指定したGUIデータベースオブジェクトの読出し関数を実行し、
*					pDataにGUIデータベースオブジェクトの実体を格納する。
*					なお、該当オブジェクトの読出し関数が指定されていない(関数ポインタがNULL)
*					場合は、該当オブジェクトのデータをpDataにメモリコピーする
*					
*
*	<exception>:	
*					usGDBIDが範囲外の場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					
*					pDataがNULLの場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					
*					セマフォの取得/解放に失敗した場合:
*						戻り値:FLASE
*
*					GUIデータベースのインスタンスが生成されていない場合:
*						戻り値:FLASE
*/
short GWDBReadData( unsigned short usGDBID, void *pData, unsigned long ulSize )
{
	if( g_pDBInstance == NULL ){
		return FALSE;
	}

	return g_pDBInstance->ReadData( usGDBID, pData, ulSize );
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	GUIデータベースへの書込み
*
*	<parameter>:	(i) unsigned short usGDBID；	GUIデータベースオブジェクトID
*					(i) void *pData; 				GUIデータベースオブジェクトが管理する変数に
*													書込むデータを格納した変数へのポインタ
*					(i) unsigned long ulSize;		pDataのサイズ
*					(i) short fNotify;				更新通知の有無(FALSE：なし、TRUE：あり)
*
*	<return>:	TRUE:	書込み成功
*				FALSE：	書込み失敗
*
*
*	<description>:	usGDBID で指定したGUIデータベースオブジェクトの書込み関数を実行し、
*					pDataの実体をGUIデータベースオブジェクトの変数の実体に格納する。
*					あわせて、GUIデータベースオブジェクトの書込用フラグを1にする。
*					fNotifyが1の場合は、GM_DB_REQUEST_UPDATEを発行する。
*
*	<exception>:	us	GDBIDが範囲外の場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					
*					pDataがNULLの場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					
*					セマフォの取得/解放に失敗した場合:
*						戻り値:FLASE
*					
*/
short GWDBWriteData( unsigned short usGDBID, void *pData, unsigned long ulSize, short fNotify )
{
	if( g_pDBInstance == NULL ){
		return FALSE;
	}

	return g_pDBInstance->WriteData( usGDBID, pData, ulSize, fNotify );
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	GUIデータベース更新要求
*
*	<parameter>:	なし
*
*	<return>:	なし
*
*	<description>:	GUIデータベースの内容を、表示反映させるための要求を発行する
*
*/
void GWDBRequestUpdate( void )
{
	if( g_pDBInstance == NULL ){
		return;
	}

	g_pDBInstance->RequestUpdate();
}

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
GCDataBase::GCDataBase()
{
	m_usType = GDATABASE;
	m_pGDBObjs = NULL;
	
	m_usGDBNum = 0;
	
	/* ChgMgrリストの初期化 */
#ifdef GMULTITASK
	InitGCDBCMList( &m_gblChgMgr, _CTRL_TASK_ID, GMEM_SPACE_GPI, 0 );
#else	/* GMULTITASK */
	InitGCDBCMList( &m_gblChgMgr );
#endif	/* GMULTITASK */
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
GCDataBase::~GCDataBase()
{
	/* ChgMgrリストのクリア */
	ClearGCDBCMList( &m_gblChgMgr );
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
void *GCDataBase::operator new( size_t stAllocateBlock ) throw()
#else
void *GCDataBase::operator new( size_t stAllocateBlock )
#endif
{
#ifdef GMULTITASK
    return GMMTMemoryAlloc( _CTRL_TASK_ID, GMEM_SPACE_GPI, 0, stAllocateBlock );
#else	/* GMULTITASK */
    return GMMemoryAlloc( GMEM_SPACE_GWIN, 0, stAllocateBlock );
#endif	/* GMULTITASK */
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
void GCDataBase::operator delete( void *pvMem )
{
#ifdef GMULTITASK
    GMMTMemoryFree( _CTRL_TASK_ID, GMEM_SPACE_GPI, 0, pvMem );
#else	/* GMULTITASK */
    GMMemoryFree( GMEM_SPACE_GWIN, 0, pvMem );
#endif	/* GMULTITASK */
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	GUIデータベース管理オブジェクトの初期化関数
*
*	<parameter>:	(i) const GDBObject *pGDBObject;	GUIデータベースオブジェクト配列
*					(i) unsigned short usDBNum;			GUIデータベースオブジェクト配列数
*
*	<return>:	TRUE:	初期化成功
*				FALSE:	初期化失敗
*
*	<description>:	GUIデータベース管理オブジェクトの初期化を行い、GUIデータベース
*					オブジェクトテーブルを登録する。
*					また、更新通知用の管理フラグ用のメモリ領域の確保も行う
*
*	<exception>:	pGDBObjectがNULLの場合:
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値：FALSE
*					
*					usGDBNumが最大値を超えている、あるいは0の場合:
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値：FALSE
*					
*					メモリ領域の確保に失敗した場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値：FALSE
*
*/
short GCDataBase::Init( const GDBObject *pDBObject, unsigned short usGDBNum  )
{
	/* すでに初期化されているときは、初期化しない */
	if( m_usGDBNum != 0 ){
		return FALSE;
	}
	
	/* 引数異常をチェック */
	if( pDBObject == NULL ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}

	if( usGDBNum == 0 
		|| usGDBNum > GDATABASE_OBJECT_NUM_MAX ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	
	/* インスタンスに情報を設定 */
	m_pGDBObjs = pDBObject;	/*	GUI DataBase Object配列の先頭アドレス	*/
	m_usGDBNum = usGDBNum; 	/*	GUI DataBase Object配列の要素数			*/
	
	/* すべてのChgMgrに初期化の通知 */
	void *pvItemPos = FindFirstGCDBCMList( &m_gblChgMgr );
	GCDBChgMgr* pChgMgr;
	
	pvItemPos = FindNextGCDBCMList( &m_gblChgMgr, pvItemPos, &pChgMgr );
	
	while( pvItemPos != NULL ){
		pChgMgr->OnNotifyInitDB( usGDBNum );
		
		pvItemPos = FindNextGCDBCMList( &m_gblChgMgr, pvItemPos, &pChgMgr );
	}

	/* セマフォ初期化 */
	if( gftFunctionTable.fpGPIInitDBSemaphore != NULL ){
		if( !gftFunctionTable.fpGPIInitDBSemaphore() ){
			return FALSE;
		}
	}

	
	return TRUE;

}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	GUIデータベースの終了関数
*
*	<parameter>:	(i) const GDBObject *pGDBObject;	GUIデータベースオブジェクト配列
*					(i) unsigned short usDBNum;			GUIデータベースオブジェクト配列数
*
*	<return>:	TRUE:	初期化成功
*				FALSE:	初期化失敗
*
*	<description>:	GUIデータベースの終了関数
*
*
*/
void GCDataBase::Quit()
{
	m_pGDBObjs = NULL;
	m_usGDBNum = 0;
	
	/* セマフォ終了 */
	if( gftFunctionTable.fpGPIQuitDBSemaphore != NULL ){
		gftFunctionTable.fpGPIQuitDBSemaphore();
	}

}


/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	GUIデータベース管理オブジェクトの読出関数
*
*	<parameter>:	(i) unsigned short usGDBID；	GUIデータベースオブジェクトID
*					(i) void *pData; 				GUIデータベースオブジェクトが管理する変数のデータを
*													受け取る変数へのポインタ
*					(i) unsigned long ulSize;		pDataのサイズ
*
*	<return>:	TRUE:	読出し成功
*				FALSE：	読出し失敗
*
*	<description>:	usGDBID で指定したGUIデータベースオブジェクトの読出し関数を実行し、
*					pDataにGUIデータベースオブジェクトの実体を格納する。
*					なお、該当オブジェクトの読出し関数が指定されていない(関数ポインタがNULL)
*					場合は、該当オブジェクトのデータをpDataにメモリコピーする
*					
*
*	<exception>:	
*					usGDBIDが範囲外の場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					
*					pDataがNULLの場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					
*					セマフォの取得/解放に失敗した場合:
*						戻り値:FLASE
*
*/
short GCDataBase::ReadData( unsigned short usGDBID, void *pData, unsigned long ulSize )
{
	short result;
	
	/* 引数異常をチェック */
	if( usGDBID >= m_usGDBNum ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	
	if( pData == NULL ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	
	/* セマフォ取得 */
	if( gftFunctionTable.fpGPIGetDBSemaphore != NULL ){
		if( !gftFunctionTable.fpGPIGetDBSemaphore( -1 ) ){
			return FALSE;
		}
	}
	
	if( m_pGDBObjs[usGDBID].GDBReadFunc != NULL ){
		/* 読出し関数が設定されている場合は、呼び出す */
		result = m_pGDBObjs[usGDBID].GDBReadFunc( m_pGDBObjs[usGDBID].pData, pData, ulSize );
		
	}else{
		/* 読出し関数が設定されていない場合は、メモリコピー */
		unsigned long ulCopySize = min( m_pGDBObjs[usGDBID].ulSize, ulSize );
		
		memcpy( pData, m_pGDBObjs[usGDBID].pData, ulCopySize );
		
		result = TRUE;
	}
	
	/* セマフォ解放 */
	if( gftFunctionTable.fpGPIReleaseDBSemaphore != NULL ){
		gftFunctionTable.fpGPIReleaseDBSemaphore();
	}
	
	return result;
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	GUIデータベース管理オブジェクトの書込関数
*
*	<parameter>:	(i) unsigned short usGDBID；	GUIデータベースオブジェクトID
*					(i) void *pData; 				GUIデータベースオブジェクトが管理する変数に
*													書込むデータを格納した変数へのポインタ
*					(i) unsigned long ulSize;		pDataのサイズ
*					(i) short fNotify;				更新通知の有無(FALSE：なし、TRUE：あり)
*
*	<return>:	TRUE:	書込み成功
*				FALSE：	書込み失敗
*
*
*	<description>:	usGDBID で指定したGUIデータベースオブジェクトの書込み関数を実行し、
*					pDataの実体をGUIデータベースオブジェクトの変数の実体に格納する。
*					あわせて、GUIデータベースオブジェクトの書込用フラグを1にする。
*					fNotifyが1の場合は、GM_DB_REQUEST_UPDATEを発行する。
*
*	<exception>:	usGDBIDが範囲外の場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					
*					pDataがNULLの場合:
*						無処理で終了する。
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					
*					セマフォの取得/解放に失敗した場合:
*						戻り値:FLASE
*					
*/
short GCDataBase::WriteData( unsigned short usGDBID, void *pData, unsigned long ulSize, short fNotify )
{
	short result;
	void *pvItemPos = FindFirstGCDBCMList( &m_gblChgMgr );
	GCDBChgMgr* pChgMgr;
	
	
	/* 引数異常をチェック */
	if( usGDBID >= m_usGDBNum ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	
	if( pData == NULL ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return FALSE;
	}
	
	/* セマフォ取得 */
	if( gftFunctionTable.fpGPIGetDBSemaphore != NULL ){
		if( !gftFunctionTable.fpGPIGetDBSemaphore( -1 ) ){
			return FALSE;
		}
	}
	
	if( m_pGDBObjs[usGDBID].GDBWriteFunc != NULL ){
		/* 書込み関数が設定されている場合は、呼び出す */
		result = m_pGDBObjs[usGDBID].GDBWriteFunc( m_pGDBObjs[usGDBID].pData, pData, ulSize );
		
	}else{
		/* 書込み関数が設定されていない場合は、メモリコピー */
		unsigned long ulCopySize = min( m_pGDBObjs[usGDBID].ulSize, ulSize );
		
		memcpy( m_pGDBObjs[usGDBID].pData, pData, ulCopySize );
		
		result = TRUE;
	}
	
	/* すべてのChgMgrに書込みの通知 */
	pvItemPos = FindNextGCDBCMList( &m_gblChgMgr, pvItemPos, &pChgMgr );
	
	while( pvItemPos != NULL ){
		pChgMgr->OnNotifyWriteDB( usGDBID );
		
		pvItemPos = FindNextGCDBCMList( &m_gblChgMgr, pvItemPos, &pChgMgr );
	}
	
	/* セマフォ解放 */
	if( gftFunctionTable.fpGPIReleaseDBSemaphore != NULL ){
		gftFunctionTable.fpGPIReleaseDBSemaphore();
	}
	
	if( fNotify ){
		/* 更新通知を発行 */
		RequestUpdate();
	}
	
	return result;
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	GUIデータベース更新要求
*
*	<parameter>:	なし
*
*	<return>:	なし
*
*	<description>:	すべてのChgMgrに更新要求を通知する
*
*/
void GCDataBase::RequestUpdate( void )
{
	void *pvItemPos = FindFirstGCDBCMList( &m_gblChgMgr );
	GCDBChgMgr* pChgMgr;
	
	/* すべてのChgMgrに更新要求の通知 */
	pvItemPos = FindNextGCDBCMList( &m_gblChgMgr, pvItemPos, &pChgMgr );
	
	while( pvItemPos != NULL ){
		pChgMgr->OnNotifyReqUpdateDB();
		
		pvItemPos = FindNextGCDBCMList( &m_gblChgMgr, pvItemPos, &pChgMgr );
	}
	
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	データベース要素数取得
*
*	<parameter>:	なし
*
*	<return>:	データベース要素数
*
*	<description>:	データベースの要素数を取得通知する
*
*/
unsigned short GCDataBase::GetDBNum()
{
	return m_usGDBNum;
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	ChangeManagerの追加
*
*	<parameter>:	(i)GCDBChgMgr* pChgMgr;		ChangeManagerオブジェクトへのポインタ
*
*	<return>:	なし
*
*	<description>:	ChangeManagerオブジェクトをリストに追加する
*
*/
void GCDataBase::AddChgMgr( GCDBChgMgr* pChgMgr )
{
	AddGCDBCMList( &m_gblChgMgr, pChgMgr );

	if( m_usGDBNum != 0 ){
		/* すでに、DataBaseが初期化されている場合は、初期化コールバックを呼ぶ */
		 pChgMgr->OnNotifyInitDB( m_usGDBNum );
	}
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	ChangeManagerの削除
*
*	<parameter>:	(i)GCDBChgMgr* pChgMgr;		ChangeManagerオブジェクトへのポインタ
*
*	<return>:	なし
*
*	<description>:	ChangeManagerオブジェクトをリストに追加する
*
*/
void GCDataBase::RemoveChgMgr( GCDBChgMgr* pChgMgr )
{
	RemoveGCDBCMList( &m_gblChgMgr, pChgMgr );
}
