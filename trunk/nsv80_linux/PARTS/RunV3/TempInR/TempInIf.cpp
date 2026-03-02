// @(h) TempInIf.cpp

//		テンポラリ入力部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		テンポラリ入力部品に関するＩ／Ｆ関数群を集めたものである。
//

// 修正履歴
// 2004.04.06 T.Shimizu	新規作成

#include "partscommoninclude.h"
#include "StructTempIn.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
//	●ラン全般に関する関数													//
//////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
/**
* テンポラリ入力部品ボタンの部品生成要求\n
*   ランでデータ作成の目的で呼ばれる関数\n
*   部品データを格納するためのメモリエリアを確保する\n
*   確保したメモリエリアのポインタは、ランにリターン値として通知する\n
*
* @param	void	*pHandle	I : 部品ハンドル
*
* @return	void * \n
*			確保したメモリのポインタアドレス\n
*			確保に失敗した場合NULLを返す\n
*/
#ifdef _LINUX
void* TMP_IPPINewParts(
#else
void* IPPINewParts(
#endif
			void* pHandle)	//(o)部品ハンドル
{
	PPANEL_TEMPIN_OM_RUN		pMem;
	WORD						wNum;

	/* テンポラリ入力部品用メモリ確保 */
	pMem = (PPANEL_TEMPIN_OM_RUN)malloc(sizeof(PANEL_TEMPIN_OM_RUN));
	if( pMem == NULL ){
		return( NULL );
	}
	memset(pMem,0,sizeof(PANEL_TEMPIN_OM_RUN));

	wNum = IPSSGetLanguageNum( pHandle );
	pMem->pCaption = (PANEL_CAPTION2*)calloc(wNum, sizeof(PANEL_CAPTION2));
	if( pMem->pCaption == NULL ){ goto MEMORY_ERR; }

	/* フォント番号領域確保 */
	pMem->nFontNum = (short*)calloc(wNum, sizeof(short));
	if( pMem->nFontNum == NULL ){ goto MEMORY_ERR; }

	return((LPVOID)pMem);

MEMORY_ERR:
	if(pMem != NULL){
		if( pMem->pCaption != NULL ){		/* フォント情報開放 */
			free((LPVOID)pMem->pCaption);
		}
		if( pMem->nFontNum != NULL ){		/* フォント番号開放 */
			free((LPVOID)pMem->nFontNum);
		}
		free((LPVOID)pMem);
	}
	return( NULL );

}

//////////////////////////////////////////////////////////////////////////////
/**
* テンポラリ入力部品ボタンの削除要求\n
*   ランで部品を削除した際にデータ削除の目的で呼ばれる関数\n
*   確保した部品データエリアを開放する\n
*
* @param	void	*pHandle	I : 部品ハンドル
*
* @return	無し\n
*/
#ifdef _LINUX
void TMP_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
			void* pHandle)	//(i)部品ハンドル
{
	PPANEL_TEMPIN_OM_RUN	pMem;

	/* テンポラリ部品領域削除 */
	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData(pHandle);
	if(pMem != NULL){
		if( pMem->pCaption != NULL ){		/* フォント情報開放 */
			free((LPVOID)pMem->pCaption);
		}
		if( pMem->nFontNum != NULL ){		/* フォント番号開放 */
			free((LPVOID)pMem->nFontNum);
		}
		free((LPVOID)pMem);
	}
}

/**
* ランから送られた各種要求の処理を行う
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIイベント種別
* @param	void	*lParam		I : IPPIイベントパラメータ
* @param	void	*pResult	O : 結果格納エリア
* @return	BOOL \n
*			TRUE  : 未処理（未サポートのコマンド）\n
*			FALSE : 処理実施
*/
#ifdef _LINUX
BOOL TMP_IPPIOnCommand(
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

	switch(wParam){
	case IPPI_COMMAND_GET_PARTS_INFO :			//部品情報取得要求
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,("TEMPIN.BMP"));	//(o)DLLリソースに含まれるビットマップ名を返します。
		((PIPPI_PARTSINFO)pResult)->szVersion = 600;						//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,(""));				//(o)部品の説明
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
		_stprintf((TCHAR*)pResult,("TMP"));	
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		lret = TMP_PartsRead( pHandle, (FILE*)lParam );
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		lret = TMP_PartsDataInit( pHandle );
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		lret = TMP_PartsDataQuit( pHandle );
		*((long *)pResult) = lret;
		break;
#ifdef USE_ADDR /* Ver6ではアドレスを使用しない */
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用アドレスの初期化処理要求
		TMP_PartsDeviceInit( pHandle );
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :		//部品使用ローカルデバイス初期化処理要求
		TMP_PartsLocalInit( pHandle );
		break;
#endif
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用アドレスのモニタ値取得処理
		lret = TMP_PartsDataGet( pHandle );
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_IS_TEMPIN :				//テンポラリ入力部品か確認する
		lret = TMP_IsTempType( pHandle );
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_START_TEMPIN :			//部品使用アドレスのモニタ値取得処理
		TMP_SetParts( pHandle );
		break;
	default:
		bFlag = TRUE;
		break;
	}
	return(bFlag);
}
