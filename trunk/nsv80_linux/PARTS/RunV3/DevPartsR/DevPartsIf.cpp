// @(h) DevLibIf.cpp

// @(s) 
//		デバイスライブラリ部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		デバイスライブラリ部品に関するＩ／Ｆ関数群を集めたものである。
//

// 作成     2002.09.09 (S.Nakata)

// 修正履歴
// 2002.09.09 S.Nakata	新規作成

#include "partscommoninclude.h"
#include "StructDevParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
//	●ラン全般に関する関数													//
//////////////////////////////////////////////////////////////////////////////

/**
 * 本体ランからの部品生成要求を処理する関数です。 \n
 * データ作成の目的で呼ばれる関数であり、 \n
 * 部品データを格納するためのメモリエリアを確保する。\n
 * 確保したメモリエリアのポインタは、リターン値として通知する。\n
 * 
 * @param void* pHandle \n
 *         I: 部品ハンドル(未使用) \n
 *
 * @return void* 確保したメモリのポインタアドレス \n
 *               NULL:確保に失敗した \n
 *
 * @see PNLLoadDllPartsData()
 *
 */
#ifdef _LINUX
void* DEV_IPPINewParts(
#else
void* IPPINewParts(
#endif
			void* pHandle)	//(i)部品ハンドル
{
	PPANEL_DEVPARTS_OM_RUN		pMem = NULL;
	
	/// デバイスライブラリ部品用メモリ確保
	pMem = (PPANEL_DEVPARTS_OM_RUN)malloc(sizeof(PANEL_DEVPARTS_OM_RUN));
	if( pMem == NULL ){
		return( NULL );
	}
	memset(pMem,0,sizeof(PANEL_DEVPARTS_OM_RUN));

	return((LPVOID)pMem);
}

/**
 * 本体ランからの部品削除要求を処理する関数です。 \n
 * 本体ランで部品を削除した際にデータ削除の目的で呼ばれる関数 \n
 * 確保した部品データエリアを開放する。\n
 * 
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 *
 * @see PNLDeleteDllPartsData()
 *
 */
#ifdef _LINUX
void DEV_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
			void* pHandle)	//(i)部品ハンドル
{
	PPANEL_DEVPARTS_OM_RUN	pMem = NULL;
	int						i,j;

	/// デバイスライブラリ部品領域削除
	/// 自分の部品情報を取得する
	pMem = (PPANEL_DEVPARTS_OM_RUN)IPSSGetMyData(pHandle);
	if(pMem != NULL){
		/// マクロ用バッファ１０個分の領域を開放
		for(i=0;i<MACRO_NUM;i++){
			for(j=0;j<2;j++){
				if(pMem->dMacro[i][j].pBuf)
					free(pMem->dMacro[i][j].pBuf);
			}
		}
		free((LPVOID)pMem);
	}
}

/**
 * 本体ランからの各種要求の受け取りを行いそれぞれの要求処理を行う関数です。 \n
 * 
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 * @param int wParam \n
 *         I: メッセージ番号（要求コマンド） \n
 * @param void* lParam \n
 *         I: メッセージのパラメータ格納エリアのポインタ（ファイルハンドル等） \n
 * @param void* pResult \n
 *         I: 結果格納エリアのポインタ（要求コマンド毎に決まる） \n
 *
 * @return BOOL  FALSE:処理実行／TRUE:未処理 \n
 *
 * @see PNLLoadPartsDll(),PNLLoadDllPartsData(),PNLPartsInitFunc(),PNLPartsQuitFunc() \n
 *		PNLSetDataDefault(),PNLSetLocalDevice(),PNLSetData(),IPSSSendData2Parts() \n
 *
 * @todo 1. 2004.04.23[NSV6]定期マクロ発行確認要求および実行要求に対応する\n
 */
#ifdef _LINUX
BOOL DEV_IPPIOnCommand(
#else
BOOL IPPIOnCommand(
#endif
	void* pHandle,	/// (i)部品ハンドル
	int wParam,		/// (i)メッセージ番号
	void* lParam,	/// (i)メッセージのパラメータ格納エリア
	void* pResult)	/// (o)結果格納エリア
{
	BOOL				bFlag = FALSE;
	long				lret  = 0l;

	switch(wParam){
	case IPPI_COMMAND_GET_PARTS_INFO :			/// 部品情報取得要求
		/// 現状このケースを処理されることはないが、他の部品処理にあわせておく！！
#ifdef _LINUX
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,("DEVPARTS.BMP"));	/// (o)DLLリソースに含まれるビットマップ名を返します。
																		//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = MY_VERSION;				/// (o)部品バージョン(=300)
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,(""));				/// (o)部品の説明(=なし)
#else /* _LINUX */
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T("DEVPARTS.BMP"));/// (o)DLLリソースに含まれるビットマップ名を返します。
																		//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = MY_VERSION;				/// (o)部品バージョン(=300)
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T(""));				/// (o)部品の説明(=なし)
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			/// 部品識別名称取得要求
		/// 部品識別名称を返す
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("DEV"));		/// 結果格納エリアに部品名をセット
												/// PNLLoadPartsDll関数に返す
#else /* _LINUX */
		_tcscpy((TCHAR*)pResult,_T("DEV"));		/// 結果格納エリアに部品名をセット
												/// PNLLoadPartsDll関数に返す
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_READ_PARTS :				/// 部品データのファイル読込み要求
		lret = DEV_PartsInfoSet( pHandle, (FILE*)lParam );
		*((long *)pResult) = lret;				/// 関数処理結果を結果格納エリアにセット
												/// DEV_PartsInfoSet関数から、0:正常/
												/// -1:読出し異常/-2:メモリ不足が返される
												/// PNLLoadDllPartsData関数でｴﾗｰ判断あり
		break;
	case IPPI_COMMAND_INIT_PARTS :				/// 部品初期化要求
		lret = DEV_PartsDataInit( pHandle );
		*((long *)pResult) = lret;				/// 関数処理結果を結果格納エリアにセット
												/// DEV_PartsDataInit関数は、処理なし(=0)
												/// PNLPartsInitFunc関数は、ｴﾗｰ判断なし
		break;
	case IPPI_COMMAND_QUIT_PARTS :				/// 部品終了処理要求
		lret = DEV_PartsDataQuit( pHandle );
		*((long *)pResult) = lret;				/// 関数処理結果を結果格納エリアにセット
												/// DEV_PartsDataQuit関数は、処理なし(=0)
												/// PNLPartsQuitFunc関数は、ｴﾗｰ判断なし
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		/// 部品使用デバイス初期化処理要求
		lret = DEV_PartsDeviceInit( pHandle );
		*((long *)pResult) = lret;				/// 関数処理結果を結果格納エリアにセット
												/// エラーで返しても、PNLSetDataDefault関数では
												///	エラー処理なし
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :		/// 部品使用ローカルデバイス初期化処理要求
		lret = DEV_PartsLocalInit( pHandle );
		*((long *)pResult) = lret;				/// 関数処理結果を結果格納エリアにセット
												/// エラーで返しても、PNLSetLocalDevice関数では
												///	エラー処理なし
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			/// 部品使用デバイスモニタ値取得処理
		lret = DEV_PartsDataGet( pHandle );
		*((long *)pResult) = lret;				/// 関数処理結果を結果格納エリアにセット
												/// エラーで返しても、PNLSetData関数では
												///	エラー処理なし
		break;
	case IPPI_COMMAND_IS_CYCLIC :				/// todo 1.[NSV6]定期発行マクロ確認要求
		lret = DEV_PartsMacroCheck( pHandle,(int*)lParam );
		*((long *)pResult) = lret;				/// 関数処理結果を結果格納エリアにセット
												/// 有無を返す、
		break;
	case IPPI_COMMAND_DO_CYCLIC :				/// todo 1.[NSV6]NSV6:定期発行マクロ実行要求
		lret = DEV_PartsMacroExec( pHandle );
		*((long *)pResult) = lret;				/// 関数処理結果を結果格納エリアにセット
												/// 実行結果を返す、
		break;
	default:
												/// IPSSSendData2Parts関数から
												/// IPPI_COMMAND_GET_CAPTION要求された場合等に
												/// NO SUPPORTで返す
#ifdef DBGDEV
printf("IPPIOnCommand default=%d\n",wParam);
#endif
		bFlag = TRUE;
		break;
	}

	return(bFlag);
}

