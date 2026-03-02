// @(h) TrendDrawNum.cpp
//		データログ部品の数値軸の値、しきい値描画処理

/*
	データログ（トレンドグラフ）部品表示関数群
*/

#include "partscommoninclude.h"
#include "StructDataLog.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* データログの数値軸の値描画範囲を計算する (NSV6新規作成)\n
*   縦方向（上から下 or 下から上）の場合\n
*		top,bottomに描画位置、left,rightに設定データで描画時の幅をセットする\n
*   横方向（左から右 or 右から左）の場合\n
*		left,rightに描画位置、top,bottomに設定データで描画時の高さをセットする\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	RECT				*prNumDisp	I/O:数値軸の値描画領域
* @param	RECT				*prBox		I/O:グラフ表示領域
*
* @return	int			1  : 描画領域設定\n
*						0  : 数値軸無し\n
*						-1 : パラメータ異常
*
* @see	TrendDraw
* @todo 1.	2007.05.09 [NSV700] きれいなフォント対応 \n
*/
int CalcTrendNum(
	void				*pHandle,
	PARTS_STRUCT_RUN	*pMem,
	RECT				*prNumDisp,
	RECT				*prBox )
{
	PDLOG_OPTION	pOption;		/* データログのオプション構造体 */
	RECT			rBox;			/* グラフ描画領域               */
	RECT			rDisp;			/* 数値軸の数値描画領域         */
	unsigned short	nCurLang;		/* 銘板番号                     */
	int				NumAreaHeight;	/* 数値の文字属性での文字の高さ */
	int				NumAreaWidth;	/* 数値の文字属性での文字の幅   */
	IPSS_CAPTION ipssCap = {0};		/* 文字列描画用構造体           */

	/* パラメータチェック */
	if( (pHandle==NULL) || (pMem==NULL) ||
		(prNumDisp==NULL) || (prBox==NULL) ){
		return -1;
	}
	/* 数値軸設定無し */
	if( pMem->lggrad[1].nValid == 0 ){
		return 0;
	}
	/* オプション構造体無しなら数値軸の数値表示無し */
	if( (pMem->nOption==0) || (pMem->pOption==NULL) ){
		return 0;
	}
	/* 数値軸のスケール設定無しor数値表示無し */
	pOption = pMem->pOption;
	if( (pOption->nNumAxisUseScale==0) || (pOption->nNumAxisDispValue==0) ){
		return 0;
	}
	/* 現在の銘板番号を取得する－部品の銘板数より大きければ無処理 */
	nCurLang=IPSSGetCurrentLanguage( pHandle );
	if(nCurLang>=pMem->nLang){
		return 0;
	}

	/* 現在のグラフ描画領域をワークに取得 */
	memcpy( &rBox, prBox, sizeof( RECT ) );

	/* 数値軸の値の縦幅を計算 */
	ipssCap.font.wFontStyle = pOption->pCaptionNum[nCurLang].font.wFontStyle;
	ipssCap.font.nFontPoint = pOption->pCaptionNum[nCurLang].font.nFontPoint;
	ipssCap.font.bFontColor = pOption->pCaptionNum[nCurLang].font.bFontColor;
	_tcscpy( ( TCHAR* )ipssCap.font.szFontName,pOption->pCaptionNum[nCurLang].font.szFontName );

	// todo 1. 
	TCHAR szString[10] = {0};  
	szString[0] = '3';	 // 数値軸なので幅の大きい'3'を渡して幅を取得する。
	NumAreaHeight = IPSSGetFontHeight( pHandle, &ipssCap, szString );
	NumAreaHeight += 2;
	if( NumAreaHeight > rBox.bottom-rBox.top ){
		NumAreaHeight = rBox.bottom - rBox.top - 1;
	}

	/* 数値軸の値の横幅を計算(半角１文字分の幅) */
	if(ipssCap.font.nFontPoint & 0x8000){
		//todo 1. ライブラリから取得する 
		// 2007.07.19 表示用に倍率を考慮する。
		NumAreaHeight = static_cast<int>( static_cast<double>( NumAreaHeight ) * DATALOG_DISP_MAG );
		NumAreaWidth = static_cast<int>( static_cast<double>( IPSSGetFontWidth( pHandle, &ipssCap, szString ) ) * DATALOG_DISP_MAG );
	} else {		/* Windowsフォントの場合（NSでは通らないパス） */
		NumAreaWidth = NumAreaHeight/2;
	}

	/* 数値軸の値描画領域の設定 */
	/* グラフ描画領域から数値軸の数値描画領域を引く */
	if( pMem->nDirection == 0 ){		/* 下から上 */
		rDisp.left   = 0;
		rDisp.top    = rBox.bottom - NumAreaHeight;
		rDisp.right  = rDisp.left + pOption->nDisp * NumAreaWidth;
		rDisp.bottom = rBox.bottom;
		rBox.bottom -= NumAreaHeight;
	}else if( pMem->nDirection == 1 ){	/* 上から下 */
		rDisp.left   = 0;
		rDisp.top    = rBox.top;
		rDisp.right  = rDisp.left + pOption->nDisp * NumAreaWidth;
		rDisp.bottom = rBox.top + NumAreaHeight;
		rBox.top    += NumAreaHeight;
	} else if( pMem->nDirection == 2 ){	/* 左から右 */
		rDisp.left   = rBox.left;
		rDisp.top    = 0;
		rDisp.right  = rDisp.left + pOption->nDisp * NumAreaWidth;
		rDisp.bottom = NumAreaHeight;
		rBox.left   += pOption->nDisp * NumAreaWidth;
	}else{								/* 右から左 */
		rDisp.left   = rBox.right - pOption->nDisp * NumAreaWidth;
		rDisp.top    = 0;
		rDisp.right  = rBox.right;
		rDisp.bottom = NumAreaHeight;
		rBox.right  -= pOption->nDisp * NumAreaWidth;
	}
	/* 算出した矩形領域を返す */
	memcpy( prNumDisp, &rDisp, sizeof( RECT ) );
	memcpy( prBox,     &rBox,  sizeof( RECT ) );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログの数値軸の値描画処理 (NSV6新規作成)\n
* 分割線の値を描画する\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	AGSWINDOW_SYS		*agsGS		I:描画ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	RECT				rNumDisp	I:数値軸の値描画領域
* @param	RECT				rBox		I:グラフ表示領域
*
* @return	int		1  : 数値描画有り\n
*					0  : 数値描画無し\n
*					-1 : パラメータ異常
*
* @see		TrendDraw
*
* @todo 2.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*/
int DrawTrendNum(
	void				*pHandle,
	AGSWINDOW_SYS		*agsGS,
	PARTS_STRUCT_RUN	*pMem,
	RECT				rNumDisp,
	RECT				rBox )
{
	PDLOG_OPTION	pOption;		/* データログのオプション構造体 */
	RECT			rDraw;			/* 数値描画領域                 */
	unsigned short	nCurLang;		/* 銘板番号                     */
	int				i,j;			/* カウンタ                     */
	double			nWidth;			/* 目盛り線の幅                 */
	double			nHeight;		/* 目盛り線の高さ               */
	double			dNumDiv;		/* 目盛り位置のオフセット値     */
	IPSS_CAPTION	ipssCap = {0};	/* 文字列描画用構造体           */
	TCHAR			szNum[256];		/* 表示文字列                   */
	long			lDataMax;		/* スケール用最大値(INT,DINT)	*/
	unsigned long	ulDataMax;		/* スケール用最大値(UINT,UDINT)	*/
	long			lDataMin;		/* スケール用最小値(INT,DINT)	*/
	unsigned long	ulDataMin;		/* スケール用最小値(UINT,UDINT)	*/
	short			nData;			/* 1ワードデータ受け取り用		*/
	long			lData;			/* 2ワードデータ受け取り用		*/
	unsigned long	lRange;			/* スケール範囲					*/
	int				nRet;			/* 戻り値                       */

	/* パラメータチェック */
	if( (pHandle==NULL) || (agsGS==NULL) || (pMem==NULL) ){
		return -1;
	}
	/* 数値軸設定無し */
	if( pMem->lggrad[1].nValid == 0 ){
		return 0;
	}
	/* オプション構造体無しなら数値軸の数値表示無し */
	if( (pMem->nOption==0) || (pMem->pOption==NULL) ){
		return 0;
	}
	/* 数値軸のスケール設定無しor数値表示無し */
	pOption = pMem->pOption;
	if( (pOption->nNumAxisUseScale==0) || (pOption->nNumAxisDispValue==0) ){
		return 0;
	}
	/* 現在の銘板番号を取得する－部品の銘板数より大きければ無処理 */
	nCurLang=IPSSGetCurrentLanguage( pHandle );
	if(nCurLang>=pMem->nLang){
		return 0;
	}

	/* スケール値が取得できなければ表示無し */
	switch( pOption->nDataType ){
	case IPSS_NUM_SEL_INT:
		nRet = IPSSIsNumrData( &pMem->numrAxisDispMin, (void*)&nData );
		if( nRet <= 0 ){ return 0; }
		lDataMin = ( short )nData;
		nRet = IPSSIsNumrData( &pMem->numrAxisDispMax, (void*)&nData );
		if( nRet <= 0 ){ return 0; }
		lDataMax = ( short )nData;
		break;
	case IPSS_NUM_SEL_UINT:
		nRet = IPSSIsNumrData( &pMem->numrAxisDispMin, (void*)&nData );
		if( nRet <= 0 ){ return 0; }
		ulDataMin = ( WORD )nData;
		nRet = IPSSIsNumrData( &pMem->numrAxisDispMax, (void*)&nData );
		if( nRet <= 0 ){ return 0; }
		ulDataMax = ( WORD )nData;
		break;
	case IPSS_NUM_SEL_DINT:
		nRet = IPSSIsNumrData( &pMem->numrAxisDispMin, (void*)&lData );
		if( nRet <= 0 ){ return 0; }
		lDataMin = ( long )lData;
		nRet = IPSSIsNumrData( &pMem->numrAxisDispMax, (void*)&lData );
		if( nRet <= 0 ){ return 0; }
		lDataMax = ( long )lData;
		break;
	case IPSS_NUM_SEL_UDINT:
		nRet = IPSSIsNumrData( &pMem->numrAxisDispMin, (void*)&lData );
		if( nRet <= 0 ){ return 0; }
		ulDataMin = ( unsigned long )lData;
		nRet = IPSSIsNumrData( &pMem->numrAxisDispMax, (void*)&lData );
		if( nRet <= 0 ){ return 0; }
		ulDataMax = ( unsigned long )lData;
		break;
	default:
		return 0;
	}

	/* 初期設定 */
	nWidth       = pMem->nWidth;
	nHeight      = pMem->nHeight;

	/* フォント情報設定 */
	ipssCap.nCaptionOfstH = pOption->pCaptionNum[nCurLang].nCaptionOfstH;
	ipssCap.nCaptionOfstV = pOption->pCaptionNum[nCurLang].nCaptionOfstV;
	ipssCap.font.wFontStyle = pOption->pCaptionNum[nCurLang].font.wFontStyle;
	ipssCap.font.nFontPoint = pOption->pCaptionNum[nCurLang].font.nFontPoint;
	ipssCap.font.bFontColor = pOption->pCaptionNum[nCurLang].font.bFontColor;
	_tcscpy( ( TCHAR* )ipssCap.font.szFontName,pOption->pCaptionNum[nCurLang].font.szFontName );

	for( i = 0; i <= pMem->lggrad[1].wDivision; i++ ){
		/* 文字寄せ方向は補正により変更する事があるので毎回設定する */
		ipssCap.nCaptionAttrH = pOption->pCaptionNum[nCurLang].nCaptionAttrH;
		ipssCap.nCaptionAttrV = pOption->pCaptionNum[nCurLang].nCaptionAttrV;
		/* 数値軸に表示する文字列作成(先頭、末尾、その他で分ける) */
		if( i == 0 ){
			if( pOption->nDataType == IPSS_NUM_SEL_INT || pOption->nDataType == IPSS_NUM_SEL_DINT ){
				_stprintf( szNum, ("%d"), lDataMin );
			}else if( pOption->nDataType == IPSS_NUM_SEL_UINT || pOption->nDataType == IPSS_NUM_SEL_UDINT ){
				_stprintf( szNum, ("%u"), ulDataMin );
			}
		}else if( i == pMem->lggrad[1].wDivision ){
			if( pOption->nDataType == IPSS_NUM_SEL_INT || pOption->nDataType == IPSS_NUM_SEL_DINT ){
				_stprintf( szNum, ("%d"), lDataMax );
			}else if( pOption->nDataType == IPSS_NUM_SEL_UINT || pOption->nDataType == IPSS_NUM_SEL_UDINT ){
				_stprintf( szNum, ("%u"), ulDataMax );
			}			
		}else{
			if( ( pOption->nDataType == IPSS_NUM_SEL_INT || pOption->nDataType == IPSS_NUM_SEL_DINT ) &&
				( lDataMax >= lDataMin ) ){
				lRange = lDataMax - lDataMin;
				dNumDiv = ( double )i * lRange / pMem->lggrad[1].wDivision;
				_stprintf( szNum, ("%d"), ( long )( lDataMin + dNumDiv ) );
			}else if( ( pOption->nDataType == IPSS_NUM_SEL_UINT || pOption->nDataType == IPSS_NUM_SEL_UDINT ) &&
				( ulDataMax >= ulDataMin ) ){
				lRange = ulDataMax - ulDataMin;
				dNumDiv = ( double )i * lRange / pMem->lggrad[1].wDivision;
				_stprintf( szNum, ("%u"), ( unsigned long )( ulDataMin + dNumDiv ) );
			}else{
				for( j=0 ; j<pOption->nDisp ; j++ ){
					szNum[j] = '-';
				}
				szNum[j] = 0x00;
			}
		}
		/* 指定桁数をオーバーしたら桁数分[-]で埋める */
		if( _tcslen(szNum)>pOption->nDisp ){
			for( j=0 ; j<pOption->nDisp ; j++ ){
				szNum[j] = '-';
			}
			szNum[j] = 0x00;
		}

		/* 数値を描画 */
		/* 上下方向(左がMin) */
		if( pMem->nDirection == 0 || pMem->nDirection == 1 ){
			rDraw.left   = ( short )( rBox.left + nWidth * i - nWidth / 2 );
			rDraw.right  = ( short )rDraw.left + ( short )nWidth;
			rDraw.top    = ( short )rNumDisp.top;
			rDraw.bottom = ( short )rNumDisp.top + (rNumDisp.bottom - rNumDisp.top);
			/* はみ出し補正 */
			if( rDraw.left < rBox.left ){
				rDraw.left = rBox.left;
				rDraw.right = rDraw.left + (rNumDisp.right - rNumDisp.left);
				ipssCap.nCaptionAttrH = CAPTION_ATTR_LEFT;
			}
			if( rDraw.right > rBox.right ){
				rDraw.right = rBox.right;
				rDraw.left = rDraw.right - (rNumDisp.right - rNumDisp.left);
				ipssCap.nCaptionAttrH = CAPTION_ATTR_RIGHT;
			}
			if( i == 0 ){ rDraw.right = rBox.left + (rNumDisp.right - rNumDisp.left); }
			if( i == pMem->lggrad[1].wDivision ){ rDraw.left = rBox.right - (rNumDisp.right - rNumDisp.left); }
			/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
			if( (i != 0) && (i != pMem->lggrad[1].wDivision) ){
				if( rDraw.right > rBox.right - (rNumDisp.right - rNumDisp.left) ){
					rDraw.right = rBox.right - (rNumDisp.right - rNumDisp.left);
				}
				if( rDraw.left < rBox.left + (rNumDisp.right - rNumDisp.left) ){
					rDraw.left = rBox.left + (rNumDisp.right - rNumDisp.left);
				}
				if( rDraw.left >= rDraw.right ){
					continue;
				}
			}
			/* 位置補正してもはみ出す場合は小さくする */
			if( rDraw.left  < rBox.left  ){ rDraw.left  = rBox.left; }
			if( rDraw.right > rBox.right ){ rDraw.right = rBox.right; }
		}
		/* 左右方向(下がMin) */
		else if( pMem->nDirection == 2 || pMem->nDirection == 3 ){
			ipssCap.nCaptionAttrH = CAPTION_ATTR_RIGHT;		/* 左右方向は設定によらず右寄せにする */
			rDraw.left   = ( short )rNumDisp.right - (rNumDisp.right - rNumDisp.left) / pOption->nDisp * (long)_tcslen(szNum);
			rDraw.right  = ( short )rNumDisp.right;
			rDraw.top    = ( short )( rBox.bottom - nHeight * i - nHeight / 2 );
			rDraw.bottom = ( short )rDraw.top + (short)nHeight;
			/* はみ出し補正 */
			if( rDraw.top < rBox.top ){
				rDraw.top = rBox.top;
				rDraw.bottom = rDraw.top + ( rNumDisp.bottom - rNumDisp.top );
				ipssCap.nCaptionAttrV = CAPTION_ATTR_TOP;
			}
			if( rDraw.bottom > rBox.bottom ){
				rDraw.bottom = rBox.bottom;
				rDraw.top = rDraw.bottom - ( rNumDisp.bottom - rNumDisp.top );
				ipssCap.nCaptionAttrV = CAPTION_ATTR_BOTTOM;
			}
			/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
			if( (i != 0) && (i != pMem->lggrad[1].wDivision) ){
				if( rDraw.bottom > rBox.bottom - (rNumDisp.bottom - rNumDisp.top) ){
					rDraw.bottom = rBox.bottom - (rNumDisp.bottom - rNumDisp.top);
				}
				if( rDraw.top < rBox.top + (rNumDisp.bottom - rNumDisp.top) ){
					rDraw.top = rBox.top + (rNumDisp.bottom - rNumDisp.top);
				}
				if( rDraw.top >= rDraw.bottom ){
					continue;
				}
			}
			/* 位置補正してもはみ出す場合は小さくする */
			if( rDraw.top    < rBox.top    ){ rDraw.top    = rBox.top; }
			if( rDraw.bottom > rBox.bottom ){ rDraw.bottom = rBox.bottom; }
		}

		/* 数値文字列描画 */
		// todo 1.
		IPSSDrawCaptionEx( pHandle, NULL, agsGS, &rDraw, &ipssCap, szNum, pMem->pnFontNum, pMem->nBackCol );
	}

	return(1);
}

//////////////////////////////////////////////////////////////////////////////
/**
* しきい値の描画処理 (NSV6新規作成)\n
* 数値軸スケール指定有り、しきい値表示有りの場合に描画する
*
* @param	void				*pHandle	I:部品ハンドル
* @param	AGSWINDOW_SYS		*agsGS		I:描画ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	RECT				rBox		I:グラフ表示領域
*
* @return	なし\n
*
* @see	TrendDraw
*/
void DrawTrendLevel(
	void				*pHandle,
	AGSWINDOW_SYS		*agsGS,
	PARTS_STRUCT_RUN	*pMem,
	RECT				rBox )
{
	PDLOG_OPTION	pOption;		/* データログのオプション構造体 */
	short			nDash;			/* 線種 */
	int				nRet;			/* 戻り値 */
	long			lVal;			/* グラフポイントのモニタ値 */
	point			pt;				/* しきい値描画ポイント */
	NUM_NUM			numLevelData;	/* 開始座標取得用 */
	short			nData;			/* INT,DINT用 */
	long			lData;			/* DINT,UDINT用 */

	/* パラメータチェック */
	if( (pHandle==NULL) || (agsGS==NULL) || (pMem==NULL) ){
		return ;
	}
	/* 数値軸設定無し */
	if( pMem->lggrad[1].nValid == 0 ){
		return ;
	}
	/* オプション構造体無しなら「しきい値」表示無し */
	if( (pMem->nOption==0) || (pMem->pOption==NULL) ){
		return ;
	}
	/* 数値軸のスケール設定無し */
	pOption = pMem->pOption;
	if( pOption->nNumAxisUseScale==0 ){
		return ;
	}

	numLevelData.nValid = 1;
	numLevelData.nType  = DLOG_TYPE_SHORT + pOption->nDataType;

	/* 線種と線色を設定 */
	if( pMem->pOption->LevelLineProp.nLineType == 1 ){
		nDash = 2;
	}else if( pMem->pOption->LevelLineProp.nLineType == 2 ){
		nDash = 1;
	}else{
		nDash = pMem->pOption->LevelLineProp.nLineType;
	}
	pen_dash( agsGS, nDash );

	/* しきい値H取得 */
	switch( pOption->nDataType ){
	case IPSS_NUM_SEL_INT:
		nRet = IPSSIsNumrData( &pMem->numrAxisLevelHH, (void*)&nData );
		if( nRet <= 0 ){ return; }
		memcpy( &numLevelData.data.sData, &nData, sizeof(short) );
		break;
	case IPSS_NUM_SEL_UINT:
		nRet = IPSSIsNumrData( &pMem->numrAxisLevelHH, (void*)&nData );
		if( nRet <= 0 ){ return; }
		memcpy( &numLevelData.data.wData, &nData, sizeof(WORD) );
		break;
	case IPSS_NUM_SEL_DINT:
		nRet = IPSSIsNumrData( &pMem->numrAxisLevelHH, (void*)&lData );
		if( nRet <= 0 ){ return; }
		memcpy( &numLevelData.data.lData, &lData, sizeof(long) );
		break;
	case IPSS_NUM_SEL_UDINT:
		nRet = IPSSIsNumrData( &pMem->numrAxisLevelHH, (void*)&lData );
		if( nRet <= 0 ){ return; }
		memcpy( &numLevelData.data.ulData, &lData, sizeof(unsigned long) );
		break;
	default:
		return;
	}

	/* しきい値Hの座標取得、描画 */
	pen_color( agsGS, pMem->pOption->LevelLineProp.nLineCol );		
	nRet = GetGraphPoint( pMem->nDirection,&pt,
							0,
							pMem->lDispTime,
							&rBox,
							&numLevelData,
							0,
							&pMem->numrAxisDispMin,		/* 数値軸の最小値 */
							&pMem->numrAxisDispMax,		/* 数値軸の最大値 */
							0,&lVal);
	if( nRet == 0 ){
		switch(pMem->nDirection){
		case 0:		/* D to U */
		case 1:		/* U to D */
			move_to( agsGS, pt.X, (short)rBox.top );
			line_to( agsGS, pt.X, (short)rBox.bottom );
			break;
		case 2:		/* L to R */
		case 3:		/* R to L */
			move_to( agsGS, (short)rBox.left,  pt.Y );
			line_to( agsGS, (short)rBox.right, pt.Y );
			break;
		default:
			break;
		}
	}

	/* しきい値L取得 */
	switch( pOption->nDataType ){
	case IPSS_NUM_SEL_INT:
		nRet = IPSSIsNumrData( &pMem->numrAxisLevelLL, (void*)&nData );
		if( nRet <= 0 ){ return; }
		memcpy( &numLevelData.data.sData, &nData, sizeof(short) );
		break;
	case IPSS_NUM_SEL_UINT:
		nRet = IPSSIsNumrData( &pMem->numrAxisLevelLL, (void*)&nData );
		if( nRet <= 0 ){ return; }
		memcpy( &numLevelData.data.wData, &nData, sizeof(WORD) );
		break;
	case IPSS_NUM_SEL_DINT:
		nRet = IPSSIsNumrData( &pMem->numrAxisLevelLL, (void*)&lData );
		if( nRet <= 0 ){ return; }
		memcpy( &numLevelData.data.lData, &lData, sizeof(long) );
		break;
	case IPSS_NUM_SEL_UDINT:
		nRet = IPSSIsNumrData( &pMem->numrAxisLevelLL, (void*)&lData );
		if( nRet <= 0 ){ return; }
		memcpy( &numLevelData.data.ulData, &lData, sizeof(unsigned long) );
		break;
	default:
		return;
	}
	
	/* しきい値Lの座標取得、描画 */
	pen_color( agsGS, pMem->pOption->nLevelLColor );
	nRet = GetGraphPoint( pMem->nDirection,&pt,
							0,
							pMem->lDispTime,
							&rBox,
							&numLevelData,
							0,
							&pMem->numrAxisDispMin,		/* 数値軸の最小値 */
							&pMem->numrAxisDispMax,		/* 数値軸の最大値 */
							0,&lVal);
	if( nRet == 0 ){
		switch(pMem->nDirection){
		case 0:		/* D to U */
		case 1:		/* U to D */
			move_to( agsGS, pt.X, (short)rBox.top );
			line_to( agsGS, pt.X, (short)rBox.bottom );
			break;
		case 2:		/* L to R */
		case 3:		/* R to L */
			move_to( agsGS, (short)rBox.left,  pt.Y );
			line_to( agsGS, (short)rBox.right, pt.Y );
			break;
		default:
			break;
		}
	}

	return;
}
