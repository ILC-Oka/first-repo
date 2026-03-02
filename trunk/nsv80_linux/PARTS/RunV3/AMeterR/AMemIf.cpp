// @(h) AMemIf.cpp

// @(s) 
//		レベル表示部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		レベル表示部品に関するＩ／Ｆ関数群を集めたものである。
//

// 作成     1999.02.23 (清水剛)

#include "partscommoninclude.h"
#include "AnalogMeter.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
//	●ラン全般に関する関数													//
//////////////////////////////////////////////////////////////////////////////

//
// 分類		:	ラン全般
//
// 機能		:	ランからの部品生成要求
//
// 返り値	:	確保したメモリのポインタアドレス
//				確保に失敗した場合NULLを返す
//
// 機能説明	:	ランでデータ作成の目的で呼ばれる関数
//				部品データを格納するためのメモリエリアを確保する。
//				確保したメモリエリアのポインタは、ランにリターン値として通知する。
//
#ifdef _LINUX
void* ANA_IPPINewParts(
#else
void* IPPINewParts(
#endif
			void* pHandle)	//(o)部品ハンドル
{
	PPANEL_AMETER_RUN	pMem;
	
	pMem = (PPANEL_AMETER_RUN)malloc(sizeof(PANEL_AMETER_RUN));

	if( pMem == NULL ) goto MEMORY_ERR;

	memset(pMem,0,sizeof(PANEL_AMETER_RUN));
	pMem->nFontNum = (short*)calloc(IPSSGetLanguageNum(pHandle),sizeof(short));

	if( pMem->nFontNum == NULL ) goto MEMORY_ERR;

	return((LPVOID)pMem);
MEMORY_ERR:
	if( pMem ){
		if( pMem->nFontNum ) free( pMem->nFontNum );
		free( pMem );
	}
	return(NULL);
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン全般
//
// 機能		:	ランからの部品削除要求
//
// 返り値	:	なし
//
// 機能説明	:	ランで部品を削除した際にデータ削除の目的で呼ばれる関数
//				確保した部品データエリアを開放する。
//
#ifdef _LINUX
void ANA_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
			void* pHandle)	//(i)部品ハンドル
{
	PPANEL_AMETER_RUN	pMem;
	pMem = (PPANEL_AMETER_RUN)IPSSGetMyData(pHandle);

	if( pMem->nFontNum ) free( pMem->nFontNum );

	if(pMem != NULL){
		free((LPVOID)pMem);
	}
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン全般
//
// 機能		:	ランからの各種要求の受け取り
//
// 返り値	:	処理   : FALSE
//				未処理 : TRUE
//
// 機能説明	:	ランから送られた各種要求の処理を行う。
//
#ifdef _LINUX
BOOL ANA_IPPIOnCommand(
#else
BOOL IPPIOnCommand(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL				bFlag = FALSE;
	long				lret;

	switch(wParam)
	{
	case IPPI_COMMAND_GET_PARTS_INFO :			//部品情報取得要求
#ifdef _LINUX
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
		((PIPPI_PARTSINFO)pResult)->szVersion = MY_VERSION;				//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,("ｱﾅﾛｸﾞﾒｰﾀ"));			//(o)部品の説明
#else /* _LINUX*/
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
																		//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = MY_VERSION;				//(o)部品バージョン
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T("ｱﾅﾛｸﾞﾒｰﾀ"));	//(o)部品の説明
#endif /* _LINUX*/
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("ANA"));
#else /* _OS9000*/
		_tcscpy((TCHAR*)pResult,_T("ANA"));
#endif /* _OS9000*/
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		lret = ANA_PartsInfoSet( pHandle, (FILE*)lParam );
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		lret = ANA_PartsDataInit( pHandle );
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		lret = ANA_PartsDataQuit( pHandle );
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用デバイス初期化処理要求
		ANA_PartsDeviceInit( pHandle );
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :		//部品使用ローカルデバイス初期化処理要求
		ANA_PartsLocalInit( pHandle );
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用デバイスモニタ値取得処理
		lret = ANA_PartsDataGet( pHandle );
		*((long *)pResult) = lret;
		break;
	default:
		bFlag = 1;
		break;
	}
	return(bFlag);
}
