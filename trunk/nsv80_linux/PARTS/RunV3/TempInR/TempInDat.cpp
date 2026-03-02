// @(h) TempInDat.cpp

// @(s) 
//		テンポラリ入力部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		テンポラリ入力部品に関するデータ関連要求の処理を集めたものである。
//

// 修正履歴
// 2004.04.06 T.Shimizu	新規作成

#include "partscommoninclude.h"
#include "StructTempIn.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;		/* OS-9共通領域 */

#ifdef CPU_BIGEND
void IPSSChgEndianCap2( PANEL_CAPTION2 *Cap2 );
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* TMP_PartsRead（データ読み出し処理）\n
*   ビルダ設定情報をファイルから読み込みラン用の情報領域に設定する\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	FILE	*fp			I : ファイルハンドル
*
* @return	long\n
*			0  = 正常終了\n
*			-1 = パラメータ異常
*			-2 = ファイル読み出し異常
*
* @note NSV60で新規作成
*/
long TMP_PartsRead( 
	LPVOID	pHandle,			// 部品ハンドル
	FILE	*fp )				// ファイルハンドル
{
	PPANEL_TEMPIN_OM_RUN		pMem;
	PANEL_TEMPIN_OM				BldDat;
	PPANEL_CAPTION2				pCaption;
	int							lang;
	int							i;
	long						lret;
	long						lSize;

	/* パラメータチェック */
	if( (pHandle==NULL) || (fp==NULL) ){ return -1; }

	// ファイルからビルダ設定情報取得
#ifdef SH_4
	lret = get_PANEL_TEMPIN_OM( &BldDat, fp );
#else
	lret = IPSSfread( &BldDat, sizeof(PANEL_TEMPIN_OM), 1, fp );
#endif
	if ( lret != 1 ){
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_TEMPIN_OM( (void *)&BldDat );
#endif /*CPU_BIGEND*/

	/* テンポラリ部品情報取り出し */
	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData( pHandle );
	if( pMem == NULL ){ return -1; }

	/* 銘板情報のポインタを保持 */
	pCaption = pMem->pCaption;

	/* ビルダデータ部コピー */
	lSize = sizeof( PANEL_TEMPIN_OM );
	memcpy( pMem, &BldDat, lSize );

	/* 銘板データの読み出し */
	pMem->pCaption = pCaption;
	lang = IPSSGetLanguageNum(pHandle);
	for( i=0 ; i<lang ; i++ ){
		if( i < pMem->nLangCnt ){
#if SH_4
			get_PANEL_CAPTION2(&pCaption[i],1,fp);
#else
			IPSSfread(&pCaption[i],sizeof(PANEL_CAPTION2),1,fp);
#endif
#ifdef CPU_BIGEND
			IPSSChgEndianCap2( &pCaption[i] );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
			TCHAR szBuffer2[256+1];
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCaption[i].font.szFontName, -1, szBuffer2, sizeof(szBuffer2), NULL, NULL);
			_tcscpy(pCaption[i].font.szFontName,szBuffer2);			
#endif
		}
	}

	/* 部品の銘板数がプロジェクトの銘板数より多い時は読み飛ばす */
	if( i < pMem->nLangCnt ){
		for( ; i<pMem->nLangCnt ; i++ ){
#if SH_4
			IPSSfseek(fp,SZ_PANEL_CAPTION2,SEEK_CUR );
#else
			IPSSfseek(fp,sizeof(PANEL_CAPTION2),SEEK_CUR );
#endif
		}
	}		

	// 終了
	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* TMP_PartsDataInit（初期化処理）\n
* テンポラリ入力部品の表示情報を初期化する
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	 0 : 初期設定完了
*
* @note NSV60で新規作成
*/
long TMP_PartsDataInit( 
	LPVOID	pHandle )				// 部品ハンドル
{
	short					nSet;
	short					nRet;
	PPANEL_TEMPIN_OM_RUN	pMem;

	/* パラメータチェック */
	if( pHandle == NULL ){ return 0; }

	/* テンポラリ部品情報取り出し */
	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData( pHandle );
	if( pMem == NULL ){ return 0; }

	/* 初期化情報設定 */
	pMem->bReDraw  = 0;				// 再描画フラグ
	pMem->bDisp    = 0;				// 表示中フラグ
	pMem->bOverlap = 0;				// 自部品以外の重なり再描画
	pMem->nDispType += 1;			// 部品のテンポラリ入力種別
									//   読み出しデータに+1した値を保持する

	/* テンポラリ入力設定状態を取得し、設定有りで対象部品が無い場合は */
	/* 自部品を対象部品に設定する                                     */
	nSet = IPSSGetTempInput( pHandle, pMem->nDispType );
	if( nSet==TMPIN_SET ){
		nRet = IPSSSetTempMyData( pHandle, pMem->nDispType );
		if( nRet==1 ){
			/* 自部品が入力対象部品であることを設定 */
			switch( pMem->nDispType ){
			case TMPTYPE_INPUT:		/* テンポラリ入力 */
				pMem->nTempMode = TEMP_MODE_STR;
				break;
			case TMPTYPE_MAX:		/* 入力上限値 */
				pMem->nTempMode = TEMP_MODE_MAX;
				break;
			case TMPTYPE_MIN:		/* 入力下限値 */
				pMem->nTempMode = TEMP_MODE_MIN;
				break;
			default:
				pMem->nTempMode = TEMP_MODE_NOSTR;
				break;
			}
		}
	}

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* TMP_PartsDataQuit(終了処理)\n
*   部品の終了処理を行う
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	 0 : 終了処理完了
*
* @note NSV60で新規作成
*/
long TMP_PartsDataQuit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_TEMPIN_OM_RUN	pMem;

	/* パラメータチェック */
	if( pHandle == NULL ){ return 0; }

	/* テンポラリ部品情報取り出し */
	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData( pHandle );
	if( pMem == NULL ){ return 0; }

	/* テンポラリ対象部品の場合は部品終了時にテンポラリ入力も終了する */
	if( pMem->nTempMode ){
		IPSSSetTempInput( pHandle, pMem->nDispType, 0 );
	}

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* TMP_PartsDeviceInit(テンポラリ入力部品デバイス初期化処理)\n
*   部品内の全デバイスの初期化処理\n
*   通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体(NUM_NUM_RUN) の\n
*   初期化を行う\n
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	 無し\n
*
* @note NSV60で新規作成
*/
void TMP_PartsDeviceInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	/* テンポラリ入力部品はアドレス設定なし */
	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* TMP_PartsLocalInit(ローカルデバイス登録)\n
*   部品内の全デバイスのローカル登録処理\n
*   通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体(NUM_NUM_RUN) の\n
*   ローカル登録を行う\n
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	 無し\n
*
* @note NSV60で新規作成
*/
void TMP_PartsLocalInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	/* テンポラリ入力部品はアドレス設定なし */
	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* TMP_PartsDataGet(デバイスモニタ値取得)\n
*   通信アドレス構造体が指定するアドレスのモニタ値を取得し、\n
*   変化があった場合には変化フラグを立てる\n
*   特殊：テンポラリ入力部品ではテンポラリ入力変更フラグを確認し\n
*   　　　変化があった場合に変更フラグを立てる\n
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	long\n
*			正常 : 0\n
*			異常 : その他
*
* @note NSV60で新規作成
*/
long TMP_PartsDataGet( 
	LPVOID pHandle )			// 部品ハンドル
{
	short					nChange;
	PPANEL_TEMPIN_OM_RUN	pMem;

	/* パラメータチェック */
	if( pHandle == NULL ){ return -1; }

	/* テンポラリ部品情報取り出し */
	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData( pHandle );
	if( pMem == NULL ){ return -1; }

	/* 文字列の表示が無い場合は変化状態の確認は不要 */
	if( pMem->nTempMode == TEMP_MODE_NOSTR ){ return 0; }

	/* テンポラリ入力部品では入力中文字列の変更状態を取得する */
	nChange = IPSSGetTempChange( pHandle );
	if( nChange ){
		if( IPSSGetTempInput( pHandle, pMem->nDispType ) == TMPIN_CALCEL ){
			pMem->nTempMode = TEMP_MODE_NOSTR;
			pMem->bChanged  = 1;				/* ｷｬﾝｾﾙ時は変化有りを設定する */
		}else if( (IPSSGetTempInput( pHandle, pMem->nDispType ) == TMPIN_PARTS) ){
			/* ﾃﾝﾎﾟﾗﾘ入力で現在値表示中に入力があったら入力中表示にする */
			if( pMem->nDispType==TMPTYPE_INPUT ){
				IPSSSetTempChange( pHandle, 0 );
				if( nChange==TMPCHG_INPUT ){
					IPSSSetTempInput( pHandle, pMem->nDispType, TMPIN_INPUT );
					pMem->nTempMode = TEMP_MODE_INPUT;
					pMem->bChanged  = 1;			/* 入力した場合は変化有りを設定する */
				}
			}
		}else if( (IPSSGetTempInput( pHandle, pMem->nDispType ) == TMPIN_INPUT) ){
			if( pMem->nDispType == TMPTYPE_INPUT ){
				IPSSSetTempChange( pHandle, 0 );
				pMem->nTempMode = TEMP_MODE_INPUT;
				pMem->bChanged  = 1;			/* 入力した場合は変化有りを設定する */
			}
		}
	}

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* TMP_IsTempType（テンポラリ部品の種別を返す）\n
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	1 = テンポラリ入力\n
*			2 = 入力最大値\n
*			3 = 入力最小値\n
*
* @note NSV60で新規作成
*/
long TMP_IsTempType( 
	LPVOID	pHandle )				// 部品ハンドル
{
	PPANEL_TEMPIN_OM_RUN	pMem;

	/* パラメータチェック */
	if( pHandle == NULL ){ return 0; }

	/* テンポラリ部品情報取り出し */
	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData( pHandle );
	if( pMem == NULL ){ return 0; }

	return( pMem->nDispType );
}

//////////////////////////////////////////////////////////////////////////////
/**
* TMP_SetParts（テンポラリ入力対象になったことを設定する）\n
* 入力開始時にTMP_IsTempType関数で最初答えた部品のみ呼ばれる処理\n
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	なし
*
* @note NSV60で新規作成
*/
void TMP_SetParts( 
	LPVOID	pHandle )				// 部品ハンドル
{
	PPANEL_TEMPIN_OM_RUN	pMem;

	/* パラメータチェック */
	if( pHandle == NULL ){ return; }

	/* テンポラリ部品情報取り出し */
	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData( pHandle );
	if( pMem == NULL ){ return; }

	switch( pMem->nDispType ){
	case TMPTYPE_INPUT:		/* テンポラリ入力 */
		pMem->nTempMode = TEMP_MODE_STR;
		break;
	case TMPTYPE_MAX:		/* 入力上限値 */
		pMem->nTempMode = TEMP_MODE_MAX;
		break;
	case TMPTYPE_MIN:		/* 入力下限値 */
		pMem->nTempMode = TEMP_MODE_MIN;
		break;
	default:
		break;
	}

	pMem->bChanged = 1;		// 変化有りを設定する

	return;
}
