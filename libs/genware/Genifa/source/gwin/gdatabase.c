#include "genifa.h"
#include "gprivate.h"
#include "gdatabase.h"


#define _CTRL_TASK_ID 0	/* とりあえずのコントロールタスクID定義 */

/* アプリケーションで唯一のGUIデータベースのインスタンスのポインタ格納用 */
static GDataBase* g_pDBInstance = NULL;

extern GPIFunctionTable gftFunctionTable;

/* GDBChgMgr*を要素とするコンテナの実装 */
#ifdef GMULTITASK
ImplementList_MS( GDBCMList,GDBChgMgr )
#else	/* GMULTITASK */
ImplementList( GDBCMList,GDBChgMgr )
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
GDataBase *GWDBInstance( void )
{
	if( g_pDBInstance == NULL ){
		g_pDBInstance = GWNewGDataBase();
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
	GDataBase *pDBInstance = GWDBInstance();

	return GWGetVmt(GDataBase_VMT, pDBInstance )->Init( pDBInstance, pDBObject, usGDBNum );
	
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

	GWGetVmt(GDataBase_VMT, g_pDBInstance )->Quit( g_pDBInstance );

	GWDeleteGDataBase( g_pDBInstance );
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

	return GWGetVmt(GDataBase_VMT, g_pDBInstance )->ReadData( g_pDBInstance, usGDBID, pData, ulSize );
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

	return GWGetVmt(GDataBase_VMT, g_pDBInstance )->WriteData( g_pDBInstance, usGDBID, pData, ulSize, fNotify );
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

	GWGetVmt(GDataBase_VMT, g_pDBInstance )->RequestUpdate( g_pDBInstance );
}


/*
 *	<summary>		:	GDataBase用関数テーブル
 *
 *	<description>	:	GDataBaseおよびその親クラスで定義している関数
 *						テーブル構造体である。GDataBaseおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GDataBase_VMT vmt=
{
	GDataBase_MessageProcedure,
	GDataBase_CallBackMessageProcedure,
	GDataBase_ReadData,
	GDataBase_WriteData,
	GDataBase_RequestUpdate,
	GDataBase_Init,
	GDataBase_Quit,
	GDataBase_GetDBNum,
	GDataBase_AddChgMgr,
	GDataBase_RemoveChgMgr,
};

/*
 *	<histroy>		:  1.00    Y.takahashi      関数作成		（2007/06/22)
 *
 *	<summary>		:	GDataBase関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GDataBaseオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GDataBase_VMT *GWGetGDataBaseVMT( void )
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
GDataBase* GWNewGDataBase( void )
{
	GDataBase *pNewObject;

#ifdef GMULTITASK
	pNewObject = (GDataBase*)GMMTMemoryAlloc( _CTRL_TASK_ID, GMEM_SPACE_GPI, 0, sizeof(GDataBase));
#else	/* GMULTITASK */
	pNewObject = (GDataBase*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(GDataBase));
#endif
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GDataBase) );

	GWInitGDataBase( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    Y.Takahashi      関数作成		（2006/06/22)
 *
 *	<summary>		:	オブジェクト削除
 *
 *	<parameter>		:	(i)GDataBase* pSelf;	削除するオブジェクト
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GDataBaseオブジェクトの終了処理を実施し、メモリを解放する。
 */
void GWDeleteGDataBase( GDataBase* pSelf )
{
	/* ChgMgrリストのクリア */
	ClearGDBCMList( &pSelf->gblChgMgr );
#ifdef GMULTITASK
    GMMTMemoryFree( _CTRL_TASK_ID, GMEM_SPACE_GPI, 0, (void*)pSelf );
#else	/* GMULTITASK */
    GMMemoryFree( GMEM_SPACE_GWIN, 0, (void*)pSelf );
#endif	/* GMULTITASK */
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
short GWInitGDataBase( GDataBase* pSelf )
{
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

	pSelf->usType = GDATABASE;
	pSelf->pGDBObjs = NULL;
	
	pSelf->usGDBNum = 0;
	
	/* ChgMgrリストの初期化 */
#ifdef GMULTITASK
	InitGDBCMList( &pSelf->gblChgMgr, _CTRL_TASK_ID, GMEM_SPACE_GPI, 0 );
#else	/* GMULTITASK */
	InitGDBCMList( &pSelf->gblChgMgr );
#endif	/* GMULTITASK */
	return TRUE;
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
short GDataBase_Init( void* pSelf, const GDBObject *pDBObject, unsigned short usGDBNum  )
{
	void *pvItemPos;
	GDBChgMgr* pChgMgr;
	
	/* すでに初期化されているときは、初期化しない */
	if( ((GDataBase*)pSelf)->usGDBNum != 0 ){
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
	((GDataBase*)pSelf)->pGDBObjs = pDBObject;	/*	GUI DataBase Object配列の先頭アドレス	*/
	((GDataBase*)pSelf)->usGDBNum = usGDBNum; 	/*	GUI DataBase Object配列の要素数			*/
	
	/* すべてのChgMgrに初期化の通知 */
	pvItemPos = FindFirstGDBCMList( &((GDataBase*)pSelf)->gblChgMgr );
	
	pvItemPos = FindNextGDBCMList( &((GDataBase*)pSelf)->gblChgMgr, pvItemPos, &pChgMgr );
	
	while( pvItemPos != NULL ){
		GWGetVmt( GDBChgMgr_VMT, pChgMgr )->OnNotifyInitDB( pChgMgr, usGDBNum );
		
		pvItemPos = FindNextGDBCMList( &((GDataBase*)pSelf)->gblChgMgr, pvItemPos, &pChgMgr );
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
void GDataBase_Quit( void* pSelf )
{
	((GDataBase*)pSelf)->pGDBObjs = NULL;
	((GDataBase*)pSelf)->usGDBNum = 0;
	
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
short GDataBase_ReadData( void* pSelf, unsigned short usGDBID, void *pData, unsigned long ulSize )
{
	short result;
	
	/* 引数異常をチェック */
	if( usGDBID >= ((GDataBase*)pSelf)->usGDBNum ){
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
	
	if( ((GDataBase*)pSelf)->pGDBObjs[usGDBID].GDBReadFunc != NULL ){
		/* 読出し関数が設定されている場合は、呼び出す */
		result = ((GDataBase*)pSelf)->pGDBObjs[usGDBID].GDBReadFunc( ((GDataBase*)pSelf)->pGDBObjs[usGDBID].pData, pData, ulSize );
		
	}else{
		/* 読出し関数が設定されていない場合は、メモリコピー */
		unsigned long ulCopySize = min( ((GDataBase*)pSelf)->pGDBObjs[usGDBID].ulSize, ulSize );
		
		memcpy( pData, ((GDataBase*)pSelf)->pGDBObjs[usGDBID].pData, ulCopySize );
		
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
short GDataBase_WriteData( void* pSelf, unsigned short usGDBID, void *pData, unsigned long ulSize, short fNotify )
{
	short result;
	void *pvItemPos = FindFirstGDBCMList( &((GDataBase*)pSelf)->gblChgMgr );
	GDBChgMgr* pChgMgr;
	
	
	/* 引数異常をチェック */
	if( usGDBID >= ((GDataBase*)pSelf)->usGDBNum ){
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
	
	if( ((GDataBase*)pSelf)->pGDBObjs[usGDBID].GDBWriteFunc != NULL ){
		/* 書込み関数が設定されている場合は、呼び出す */
		result = ((GDataBase*)pSelf)->pGDBObjs[usGDBID].GDBWriteFunc( ((GDataBase*)pSelf)->pGDBObjs[usGDBID].pData, pData, ulSize );
		
	}else{
		/* 書込み関数が設定されていない場合は、メモリコピー */
		unsigned long ulCopySize = min( ((GDataBase*)pSelf)->pGDBObjs[usGDBID].ulSize, ulSize );
		
		memcpy( ((GDataBase*)pSelf)->pGDBObjs[usGDBID].pData, pData, ulCopySize );
		
		result = TRUE;
	}
	
	/* すべてのChgMgrに書込みの通知 */
	pvItemPos = FindNextGDBCMList( &((GDataBase*)pSelf)->gblChgMgr, pvItemPos, &pChgMgr );
	
	while( pvItemPos != NULL ){
		GWGetVmt( GDBChgMgr_VMT, pChgMgr )->OnNotifyWriteDB( pChgMgr, usGDBID );
		
		pvItemPos = FindNextGDBCMList( &((GDataBase*)pSelf)->gblChgMgr, pvItemPos, &pChgMgr );
	}
	
	/* セマフォ解放 */
	if( gftFunctionTable.fpGPIReleaseDBSemaphore != NULL ){
		gftFunctionTable.fpGPIReleaseDBSemaphore();
	}
	
	if( fNotify ){
		/* 更新通知を発行 */
		GWGetVmt( GDataBase_VMT, pSelf)->RequestUpdate( pSelf );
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
void GDataBase_RequestUpdate( void* pSelf )
{
	void *pvItemPos = FindFirstGDBCMList( &((GDataBase*)pSelf)->gblChgMgr );
	GDBChgMgr* pChgMgr;
	
	/* すべてのChgMgrに更新要求の通知 */
	pvItemPos = FindNextGDBCMList( &((GDataBase*)pSelf)->gblChgMgr, pvItemPos, &pChgMgr );
	
	while( pvItemPos != NULL ){
		GWGetVmt( GDBChgMgr_VMT, pChgMgr )->OnNotifyReqUpdateDB( pChgMgr );
		
		pvItemPos = FindNextGDBCMList( &((GDataBase*)pSelf)->gblChgMgr, pvItemPos, &pChgMgr );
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
unsigned short GDataBase_GetDBNum( void* pSelf )
{
	return ((GDataBase*)pSelf)->usGDBNum;
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	ChangeManagerの追加
*
*	<parameter>:	(i)GDBChgMgr* pChgMgr;		ChangeManagerオブジェクトへのポインタ
*
*	<return>:	なし
*
*	<description>:	ChangeManagerオブジェクトをリストに追加する
*
*/
void GDataBase_AddChgMgr( void* pSelf, GDBChgMgr* pChgMgr )
{
	AddGDBCMList( &((GDataBase*)pSelf)->gblChgMgr, pChgMgr );

	if( ((GDataBase*)pSelf)->usGDBNum != 0 ){
		/* すでに、DataBaseが初期化されている場合は、初期化コールバックを呼ぶ */
		 GWGetVmt( GDBChgMgr_VMT, pChgMgr )->OnNotifyInitDB( pChgMgr, ((GDataBase*)pSelf)->usGDBNum );
	}
}

/*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	ChangeManagerの削除
*
*	<parameter>:	(i)GDBChgMgr* pChgMgr;		ChangeManagerオブジェクトへのポインタ
*
*	<return>:	なし
*
*	<description>:	ChangeManagerオブジェクトをリストに追加する
*
*/
void GDataBase_RemoveChgMgr( void* pSelf, GDBChgMgr* pChgMgr )
{
	RemoveGDBCMList( &((GDataBase*)pSelf)->gblChgMgr, pChgMgr );
}
