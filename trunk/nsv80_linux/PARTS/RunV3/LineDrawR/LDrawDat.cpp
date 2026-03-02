// @(h) LDrawDat.cpp

// @(s) 
//		NSシリーズの連続線部品処理
//		ランからのデータ関連要求の内部処理
//

// 作成     2005.01.18 (清水剛)

// 修正履歴
// 2005.01.18 T.Shimizu	新規作成

#include "partscommoninclude.h"
#include "StructLineDraw.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//////////////////////////////////////////////////////////////////////////////
/**
* LDR_PartsDataReadの説明\n
*   ランからの部品データ読み出し要求処理\n
*   ランが部品ヘッダ読み出し後に対象となる部品データを読み出す時に呼び出す関数\n
*   部品毎用に確保したメモリ領域にデータを読み出す\n
*
* @param void			*pHandle	I:部品ハンドル
* @param file			*fp			I:ファイルポインタ
*
* @return	0 : ファイル読み出し成功\n
* @return	1 : ファイル読み出し失敗
*
* @see	IPPIOnCommand
*/
long LDR_PartsDataRead( 
	LPVOID pHandle,			// 部品ハンドル
	FILE *fp )				// ファイルハンドル
{
	PPANEL_LINE_DRAW_RUN		pData;
	PANEL_LINE_DRAW				BldDat;
	long						lret;
	long						lSize;
	WORD						wStructSize;

	if( (pHandle==NULL) || (fp==NULL) ){ return 0; }

	// ファイルからビルダ設定情報取得
#ifdef SH_4
	lret = get_PANEL_LINE_DRAW( &BldDat, fp );
#else
	// サイズを取得して読み出す。過去データ（今より小さいこと）が前提
	memset( &BldDat, 0x00, sizeof(PANEL_LINE_DRAW) );
	lret = IPSSfread( &wStructSize, sizeof(WORD), 1, fp );
	if( lret != 1 ){ return 1; }
	lret = IPSSfread( &BldDat.szComment[0], (wStructSize-sizeof(WORD)), 1, fp );
#endif
	if ( lret != 1 ){
		return 1;
	}

#ifdef CPU_BIGEND
	chg_PANEL_LINE_DRAW( (void *)&BldDat );
#endif /*CPU_BIGEND*/

	// ラン用領域を取得
	pData = (PPANEL_LINE_DRAW_RUN)IPSSGetMyData( pHandle );

	// ビルダデータ部コピー
	lSize = sizeof( PANEL_LINE_DRAW );
	memcpy( pData, &BldDat, lSize );

	/* 描画位置情報の確保 */
	if( pData->ucShapeType == LDRAW_TYPE_POINT ){	/* 頂点指定 */
		pData->pwDrawData = (WORD *)malloc( pData->nCnt * 2 * sizeof(WORD) );
	}
	if( pData->pwDrawData == NULL ){
		return 1;
	}
	if( pData->ucShapeType == LDRAW_TYPE_POINT ){	/* 頂点指定 */
		pData->pwGetData = (WORD *)malloc( pData->nCnt * 2 * sizeof(WORD) );
	}
	if( pData->pwGetData == NULL ){
		free( pData->pwDrawData );
		return 1;
	}

	/* 領域の初期化 */
	if( pData->ucShapeType == LDRAW_TYPE_POINT ){	/* 頂点指定 */
		memset( pData->pwDrawData, 0x00, (pData->nCnt * 2 * sizeof(WORD)) );
		memset( pData->pwGetData,  0x00, (pData->nCnt * 2 * sizeof(WORD)) );
	}

	// 終了
	return 0;
}


//////////////////////////////////////////////////////////////////////////////
/**
* LDR_PartsDataInitの説明\n
*   連続線部品の初期化処理\n
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	 0 : 常に0
*
* @see	IPPIOnCommand
*/
long LDR_PartsDataInit( 
	LPVOID pHandle )				// 部品ハンドル
{
	PPANEL_LINE_DRAW_RUN pData;

	if( pHandle == NULL ){ return 0; }
	pData = (PPANEL_LINE_DRAW_RUN)IPSSGetMyData(pHandle);
	if( pData == NULL ){ return 0; }

	pData->bInit = 1;

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* LDR_PartsDeviceInitの説明\n
*   部品内で使用する全ての通信アドレスの初期化処理\n
*	通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体(NUM_NUM_RUN)
*	 の初期化を行う
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	 なし
*
* @see	IPPIOnCommand
*/
void LDR_PartsDeviceInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_LINE_DRAW_RUN pData;

	if( pHandle == NULL ){ return; }
	pData = (PPANEL_LINE_DRAW_RUN)IPSSGetMyData(pHandle);
	if( pData == NULL ){ return; }

	/* すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し */
	/* 初期データの設定を行う。                             */
	IPSSDeviceAdrCopy2NumDefault(pHandle,		/* 線色 */
								 &pData->numrLineColor, &pData->addrLineColor );
	if( pData->ucValidUse ){
		IPSSDeviceAdrCopy2NumDefault(pHandle,	/* 有効座標数 */
									 &pData->numrPointValid, &pData->addrPointValid );
	}

	/* 座標アドレスは先頭アドレスから指定点数分をモニタ登録する */
	if( pData->ucShapeType == LDRAW_TYPE_POINT ){	/* 頂点指定 */
		IPSSDeviceAdrCopy2NumDefaultEx(pHandle,		/* 先頭アドレス */
									   &pData->numrFirstPoint, &pData->addrFirstPoint,
									   pData->nCnt*2 );
	}

	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* LDR_PartsLocalInitの説明\n
*   部品内で使用する通信アドレスのローカル登録処理\n
*	通信アドレスをモニタ対象として登録する
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	 なし
*
* @see	IPPIOnCommand
*/
void LDR_PartsLocalInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	int i;
	PPANEL_LINE_DRAW_RUN pData;

	if( pHandle == NULL ){ return; }
	pData = (PPANEL_LINE_DRAW_RUN)IPSSGetMyData(pHandle);
	if( pData == NULL ){ return; }

	/* モニタを行うアドレスを登録する */
	IPSSDeviceAdr2Local(pHandle, &pData->numrLineColor,  &pData->addrLineColor, CHECK_CHANNEL );
	if( pData->ucValidUse ){
		IPSSDeviceAdr2Local(pHandle, &pData->numrPointValid, &pData->addrPointValid, CHECK_CHANNEL );
	}

	if( pData->ucShapeType == LDRAW_TYPE_POINT ){	/* 頂点指定 */
		IPSSDeviceAdr2Local(pHandle, &pData->numrFirstPoint, &pData->addrFirstPoint, CHECK_CHANNEL );
		/* 2CH以上使用する場合は残りの部分を登録 */
		for( i=1 ; i < pData->nCnt*2 ; i++ ){
			IPSSDeviceAdr2LocalEx(pHandle, NULL, &pData->addrFirstPoint, i, CHECK_CHANNEL );
		}
	}

	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* LDR_GetDrawData(連続線データのモニタ結果取得と反映)\n
*   頂点先頭座標から各線のデータを取得する\n
*   前回値と比較して変化の有無を確認する\n
*
* @param PPANEL_LINE_DRAW_RUN	*pData		I:連続線描画部品情報
* @param WORD					wDataCnt	I:取得・比較するデータの数
*
* @return	1 : 変化有り\n
*			0 : 変化無し\n
*
*/
static long LDR_GetDrawData( 
	LPVOID					pHandle,
	PPANEL_LINE_DRAW_RUN	pData,			// 部品情報
	WORD					wDataCnt )
{
	NUM_NUM_RUN numrTemp;
	WORD i;
	WORD wGetData;
	short nChg = 0;

	if( (pHandle==NULL) || (pData==NULL) ){ return 0; }
	if( wDataCnt < 0 ){ return 0; }

	/* 先頭アドレスからモニタ数分の結果を取得する */
	for( i=0 ; i<wDataCnt ; i++ ){
		memcpy(&numrTemp,&pData->numrFirstPoint,sizeof(numrTemp));
		numrTemp.wLocalNum += i;
		numrTemp.nValid = 0;
		IPSSSetNumrData( pHandle, &pData->addrFirstPoint, &numrTemp, TYPE_NON );
		/* ﾃﾞｰﾀが有効な時にﾓﾆﾀ結果を取得する */
		if(numrTemp.nValid ){
			wGetData = numrTemp.data.wData;
			/* BCDﾌﾗｸﾞがONの場合はBCD変換する */
			if( IPSSCnvIndirectBcdBin(pHandle, TYPE_LINEDRAW, 
										CNVTYPE_BCD2BIN, &wGetData) ){
				pData->pwGetData[i] = wGetData;
			}
		}
	}

	/* 初期状態で無ければ比較する */
	if( pData->bInit == FALSE ){
		for( i=0 ; i<wDataCnt ; i++ ){
			if( pData->pwDrawData[i] != pData->pwGetData[i] ){
				nChg |= 1;
				break;
			}
		}
	}else{
		pData->bInit = FALSE;
		nChg = 1;
	}

	/* モニタ結果をコピーする */
	memcpy( pData->pwDrawData, pData->pwGetData, wDataCnt*sizeof(WORD) );

	return nChg;
}

//////////////////////////////////////////////////////////////////////////////
/**
* LDR_PartsDataGetの説明\n
*   部品内で使用中の通信アドレスの変化有無とモニタ結果を取得する\n
*	変化があった場合は変化フラグをONして描画処理時に変化を反映した表示を行う
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	 0 : モニタ結果取得
*
* @see	IPPIOnCommand
*/
long LDR_PartsDataGet( 
	LPVOID pHandle )			// 部品ハンドル
{
	short nChg;
	WORD  wDrawCnt;
	WORD  wDataCnt;

	PPANEL_LINE_DRAW_RUN pData;

	if( pHandle == NULL ){ return 0; }
	pData = (PPANEL_LINE_DRAW_RUN)IPSSGetMyData(pHandle);
	if( pData == NULL ){ return 0; }

	nChg = 0;
	nChg |= IPSSSetNumrData( pHandle,		/* 線色 */
							&pData->addrLineColor, &pData->numrLineColor, TYPE_NON );

	/* 頂点の数を取得する */
	if( pData->ucValidUse ){
		nChg |= IPSSSetNumrData( pHandle,	/* 有効座標数 */
								&pData->addrPointValid, &pData->numrPointValid, TYPE_NON );
		IPSSIsNumrData(&pData->numrPointValid,&wDrawCnt);
		if( IPSSCnvIndirectBcdBin(pHandle, TYPE_LINEDRAW, CNVTYPE_BCD2BIN, &wDrawCnt)==0 ){
			wDrawCnt = 0;
		}
		if( wDrawCnt > (WORD)pData->nCnt ){
			wDrawCnt = (WORD)pData->nCnt;
		}
	}else{
		wDrawCnt = (WORD)pData->nCnt;
	}
	pData->wDrawCnt = wDrawCnt;
	/* 頂点の数からCH数を算出する */
	if( pData->ucShapeType == LDRAW_TYPE_POINT ){	/* 頂点指定 */
		wDataCnt = wDrawCnt * 2;
	}else{
		wDataCnt = 0;
	}

	/* 描画位置取得と変化有無の確認を行う */
	nChg |= LDR_GetDrawData( pHandle, pData, wDataCnt );

	/* 変化があったら変化フラグをONして描画更新を行うようにする */
	if( nChg != 0 ){
		pData->bReDraw = TRUE;
	}

	return 0;
}
