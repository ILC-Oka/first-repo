// @(h) TrendDrawTime.cpp
//		データログ部品の日時描画処理

/*
	データログ（トレンドグラフ）部品表示関数群
*/
#include "partscommoninclude.h"
#include "StructDataLog.h"
#include "RCDLLH.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif


///#define	TRENDDRAW_DEBUG_PRINT			1		///< デバッグ用出力用

inline void noFunc_DrawTrendTime4StopLogOpt(...){}
#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_DrawTrendTime4StopLogOpt
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * 日時表示用文字属性の設定 
*/
static void DateSetDisplayCharacterAttributes( void *pHandle, PARTS_STRUCT_RUN	*pMem, 
												WORD *pTimeFormat,	WORD *pDateFormat,
												PANEL_CAPTION3 *pCap,	IPSS_CAPTION *pCaption2 )
{
	unsigned short	nCurLang=0;

	nCurLang=IPSSGetCurrentLanguage(pHandle);

	*pTimeFormat=pMem->pTimeFormat[nCurLang];
	*pDateFormat=pMem->pDateFormat[nCurLang];

	pCap->nCaptionAttrH = pMem->pCaption[nCurLang].nCaptionAttrH;
	pCap->nCaptionOfstH = pMem->pCaption[nCurLang].nCaptionOfstH;
	pCap->nCaptionAttrV = pMem->pCaption[nCurLang].nCaptionAttrV;
	pCap->nCaptionOfstV = pMem->pCaption[nCurLang].nCaptionOfstV;
	pCap->font.wFontStyle = pMem->pCaption[nCurLang].font.wFontStyle;
	pCap->font.nFontPoint = pMem->pCaption[nCurLang].font.nFontPoint;
	pCap->font.bFontColor = pMem->pCaption[nCurLang].font.bFontColor;
	_tcscpy((TCHAR*)pCap->font.szFontName,pMem->pCaption[nCurLang].font.szFontName);

	pCaption2->nCaptionAttrH = pCap->nCaptionAttrH;	//  銘板の位置 横 
    pCaption2->nCaptionOfstH = pCap->nCaptionOfstH;	//  銘板の位置 横オフセット 
    pCaption2->xxx = pCap->xxx;                        //  予約(0固定)
    pCaption2->nCaptionAttrV = pCap->nCaptionAttrV;	//  銘板の位置 縦 
    pCaption2->nCaptionOfstV = pCap->nCaptionOfstV;	//  銘板の位置 縦オフセット 
    pCaption2->yyy = pCap->yyy;                        //  予約(0固定)
    memcpy( &pCaption2->font, &pCap->font,sizeof(PANEL_FONT));                            //  フォント情報 
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * 日時表示用文字属性の設定 
*/
static	int	DateTimeWidthDisplayAreaCalculation( void *pHandle, void *lParam ,PARTS_STRUCT_RUN	*pMem, 
												PANEL_CAPTION3 *pCap,	IPSS_CAPTION *pCaption2,
												WORD nTimeFormat,	WORD nDateFormat, long	lDispTime,
												int *pTimeWidth, int *pTimeHeight, 
												int *pTimeAreaWidth,int *pTimeAreaHeight,
												RECT *prBox, WORD wDivision)
{
	int				i;
	time_t			tmOld;			/* 最古データ日時         */
	time_t			tmRange[2];		/* 表示最古[0]と表示最新[1] */

	tmOld      = pMem->tmDataOld;
	tmRange[0] = pMem->tmDispOld;
	tmRange[1] = pMem->tmDispNew;

	if((pMem->nShowTime || pMem->nShowDate) && pMem->lggrad[0].nValid){
		/* 日付時間の横幅を計算する*/
		HFONT hFont, hOldFont;
		LOGFONT lf;
		RECT rTime,rDate;
		IPSS_FONT fTemp;
		SYSTEMTIME stTime;

		HINSTANCE hInst = IPSSGetInstanceRC(pHandle);
		_TCHAR szForm[100] = {0};
		_TCHAR szBuf[100] = {0};

		/* 現在時刻を取得して擬似的に日付・時間の文字列を取得して必要なサイズを求める */
		GetLocalTime(&stTime);
		memcpy(&fTemp, &pCap->font, sizeof(IPSS_FONT));

		if( pCap->font.nFontPoint & 0x8000 ){			// ラスターフォント表示
			///////////////////////////////////////////////////////////////////
			// todo 2.
			TCHAR	szString[10] = {0};
			szString[0] = '8';		// 幅の大きい8を渡す（ライブラリにて求める）

			char	cTemp[256+1] = {0};
			int		nlen = 0;

			// todo 2. 2007.07.13 ライブラリから幅を取得する。
			lf.lfWidth = IPSSGetFontWidth( pHandle, pCaption2, szString );

			/* 日付のサイズ算出 */
			if(pMem->nShowDate){
				LoadString( hInst, IDS_DATE0+nDateFormat,szForm, 100 );
				IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szForm, szBuf, 100 );
			} else {
				szBuf[0]=0;
			}
#ifdef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, cTemp, 256, NULL, NULL);
#else
			_tcscpy(cTemp,szBuf);
#endif
			// todo 2. 2007.07.18 文字列の幅をライブラリから取得する
			nlen = IPSSGetStringWidth( pHandle, pCaption2, szBuf );
			nlen += strlen( cTemp );	// 既存の補正処理

			rDate.left = rDate.top = 0;
			rDate.right  = nlen;
			rDate.bottom = 16;			/* 最終的には設定された高さを設定 */

			if(pMem->nShowTime){		// 時刻表示
				/* NSV6 ｵﾌｾｯﾄ表示対応 */
				if( nTimeFormat == 10 || nTimeFormat == 11 ){
					///一番長い文字列を取得
					TCHAR szWk[10 + 1];	///最長文字列"86400000ms"
					short nMax = -1;
					short nLen;
					for( i = 0; i <= wDivision ; i++ ){
						nLen = GetSecFormat( pHandle, pMem, nTimeFormat, 
												lDispTime, tmOld, tmRange[0], wDivision, i, szWk );

						if( nMax < nLen ){
							_tcscpy( szBuf, szWk );
							nMax = nLen;
						}
					}
					if( nMax == -1 ){
						_stprintf( szBuf, _T("") );
					}
				}else{
					LoadString( hInst, IDS_TIME0+nTimeFormat,szForm, 100 );
					if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){
						IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, 
												IPSSGetTimeDispFormat(pHandle, nTimeFormat), szBuf, 100 );
					}else{
						IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szForm, szBuf, 100 );
					}
				}

			} else {
				szBuf[0]=0;
			}
#ifdef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, cTemp, 256, NULL, NULL);
#else
			_tcscpy(cTemp,szBuf);
#endif
			// todo 2. 2007.07.18 文字列の幅をライブラリから取得する
			nlen = IPSSGetStringWidth( pHandle, pCaption2, szBuf );
			nlen += strlen( cTemp );	// 既存の補正処理

			rTime.left = rTime.top = 0;
			rTime.right  = nlen;
			rTime.bottom = 16;			/* 最終的には設定された高さを設定 */

		} else {
#ifndef	_LINUX
			///////////////////////////////////////////////////////////////////
			/// True type font
			HDC hDC = GetDC( ((IPPI_DRAW_PARTS*)lParam)->hWnd );
			UINT	uFormat;
			lf.lfHeight = *pTimeAreaHeight;	
			lf.lfWidth = *pTimeAreaHeight/2;
			lf.lfEscapement     = 0;
			lf.lfOrientation    = 0;
			lf.lfWeight = ((fTemp.wFontStyle & 0x02)>>1) == 1 ? FW_BOLD : FW_NORMAL;
			lf.lfItalic = fTemp.wFontStyle & 0x01;
			lf.lfUnderline = FALSE;
			lf.lfStrikeOut = FALSE;
			lf.lfCharSet = DEFAULT_CHARSET;
			lf.lfOutPrecision   = OUT_DEFAULT_PRECIS;
			lf.lfClipPrecision  = CLIP_DEFAULT_PRECIS;
			lf.lfQuality        = DEFAULT_QUALITY;
			lf.lfPitchAndFamily = DEFAULT_PITCH;
			lstrcpy(lf.lfFaceName, fTemp.szFontName);
			hFont = CreateFontIndirect( &lf );
			hOldFont = (HFONT)SelectObject(hDC, hFont);
			uFormat	= DT_CALCRECT | DT_LEFT | DT_SINGLELINE;

			if(pMem->nShowDate){
				LoadString( hInst, IDS_DATE0+nDateFormat,szForm, 100 );

				if( IPSSGetVersionInfo( pHandle ) == 0x110 && IPSSGetRcLang(pHandle) == 1){
					IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, 
											IPSSGetDateDispFormat(pHandle, nDateFormat), szBuf, 100 );
				}else{
					IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szForm, szBuf, 100 );
				}

			} else {
				szBuf[0]=0;
			}
			DrawText( hDC, szBuf, -1, &rDate, uFormat );
			if(pMem->nShowTime){
				LoadString( hInst, IDS_TIME0+nTimeFormat,szForm, 100 );
				if( IPSSGetVersionInfo( pHandle ) == 0x110 && IPSSGetRcLang(pHandle) == 1){
					IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, 
												IPSSGetTimeDispFormat(pHandle, nTimeFormat), szBuf, 100 );
				}else{
					IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szForm, szBuf, 100 );
				}

			} else {
				szBuf[0]=0;
			}
			DrawText( hDC, szBuf, -1, &rTime, uFormat );
#ifdef _WIN32_WCE
#else
			DPtoLP( hDC, (LPPOINT)&rDate,2);
			DPtoLP( hDC, (LPPOINT)&rTime,2);
#endif
			// グラフィック環境を元に戻す
			SelectObject( hDC, hOldFont );
			ReleaseDC(((IPPI_DRAW_PARTS*)lParam)->hWnd,hDC);
			DeleteObject( hFont );
#endif /* OS9000 */
		}
		if(rDate.right-rDate.left > rTime.right-rTime.left){
			*pTimeAreaWidth = rDate.right-rDate.left;
		}else{
			*pTimeAreaWidth = rTime.right-rTime.left;
		}

		if(pMem->nDirection==0 || pMem->nDirection==1){		/* 上下 */
			prBox->left+=*pTimeAreaWidth;			
		}else{												/* 左上 */
			prBox->bottom-=*pTimeAreaHeight*(pMem->nShowTime+pMem->nShowDate);
		}
		/* 文字列幅,高さを保持 */
		*pTimeWidth = *pTimeAreaWidth;
		*pTimeHeight = *pTimeAreaHeight;
		return 1;
	}
	else {
		return 0;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * 目盛りと補助目盛りの分割数から各目盛り間の長さを求める 
*/
static void CalculateLengthScale(PARTS_STRUCT_RUN	*pMem, 
								int *pDivLineSize0, int *pDivLineSize1, 
								double *pHeight,double *pWidth,
								RECT *prBox, WORD wDivision)
{
	/// 方向により計算をかえる
	if(pMem->nDirection==0 || pMem->nDirection==1){
		/// 下から上もしくは、上から下方向にグラフ表示
		if( pMem->lggrad[0].wWidth > (prBox->right-prBox->left) ) {
			*pDivLineSize0=(prBox->right-prBox->left)*pMem->lggrad[0].nValid;
		} else {
			*pDivLineSize0=pMem->lggrad[0].wWidth*pMem->lggrad[0].nValid;
		}
		if( pMem->lggrad[1].wWidth > (prBox->bottom-prBox->top) ) {
			*pDivLineSize1=prBox->bottom-prBox->top*pMem->lggrad[1].nValid;
		} else {
			*pDivLineSize1=pMem->lggrad[1].wWidth*pMem->lggrad[1].nValid;
		}
		if( !*pDivLineSize0 )  {*pDivLineSize0=1;}	// todo 1. NSV6:枠線に重ならないようにする
		if( !*pDivLineSize1 )  {*pDivLineSize1=1;}	// todo 1. NSV6:枠線に重ならないようにする
		prBox->left += *pDivLineSize0;
		if( pMem->nDirection==0 ){		// 下から上
			prBox->bottom -= *pDivLineSize1;
		} else{							// 上から下
			prBox->top += *pDivLineSize1;
		}
		if( prBox->left>prBox->right ) {prBox->left=prBox->right;}
		if( prBox->bottom<prBox->top ) {prBox->bottom=prBox->top;}
		*pHeight = (double)(prBox->bottom - prBox->top)/(double)wDivision;
		*pWidth = (double)((prBox->right - prBox->left)/pMem->lggrad[1].wDivision);
		pMem->nAuxHeight =*pHeight/pMem->lggrad[0].wAuxDivision;
		pMem->nAuxWidth = *pWidth/pMem->lggrad[1].wAuxDivision;

	}else if(pMem->nDirection==2 || pMem->nDirection==3){
		/// 左から右もしくは、右から左方向にグラフ表示
		if( pMem->lggrad[0].wWidth > (prBox->bottom-prBox->top) ) {
			*pDivLineSize0=prBox->bottom-prBox->top*pMem->lggrad[0].nValid;
		} else {
			*pDivLineSize0=pMem->lggrad[0].wWidth*pMem->lggrad[0].nValid;
		}
		if( pMem->lggrad[1].wWidth > (prBox->right-prBox->left) ) {
			*pDivLineSize1=prBox->right-prBox->left*pMem->lggrad[1].nValid;
		} else {
			*pDivLineSize1=pMem->lggrad[1].wWidth*pMem->lggrad[1].nValid;
		}
		if( !*pDivLineSize0 )  {*pDivLineSize0=1;}	// todo 1. NSV6:枠線に重ならないようにする
		if( !*pDivLineSize1 )  {*pDivLineSize1=1;}	// todo 1. NSV6:枠線に重ならないようにする
		if( pMem->nDirection==2 ){		// 左から右
			prBox->left += *pDivLineSize1;	// メモリサイズ分右へ
		} else {						// 右から左
			prBox->right -= *pDivLineSize1;
		}
		prBox->bottom -= *pDivLineSize0;
		if( prBox->left>prBox->right ) {prBox->left=prBox->right;}
		if( prBox->bottom<prBox->top ) {prBox->bottom=prBox->top;}
		*pHeight = (double)((prBox->bottom - prBox->top)/pMem->lggrad[1].wDivision);
		*pWidth = (double)(prBox->right - prBox->left)/(double)wDivision;
		pMem->nAuxHeight =*pHeight/pMem->lggrad[1].wAuxDivision;
		pMem->nAuxWidth = *pWidth/pMem->lggrad[0].wAuxDivision;
	}
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（時間表示）
//
// 機能		:	キャプション情報に従い指定文字列を表示する
//
// 返り値	:	正常 : TRUE
//				異常 : FALSE
//
// 機能説明	:	キャプション情報（３）の情報に従い指定されされさ矩形内に
//				指定された文字列を表示する
//
static BOOL DrawTextWithFont(AGSWINDOW_SYS *pAgsSys, rect *box, PPANEL_CAPTION3 pCapt, _TCHAR *szText, short bColor)
{
	TEXTATTRIBUTE	ta;
	short	sRet;

	memset(&ta, 0x00, sizeof(ta));
	_tcscpy((TCHAR*)ta.szFontName, (TCHAR*)pCapt->font.szFontName);
	ta.nFontPoint	= 	pCapt->font.nFontPoint;
	ta.wFontStyle	= 	pCapt->font.wFontStyle;
	ta.bFontColor	= 	pCapt->font.bFontColor;
	ta.bBackColor	= 	bColor;
	ta.nHPosition	=	pCapt->nCaptionAttrH;
	ta.nHOffset		=	pCapt->nCaptionOfstH;
	ta.nVPosition	=	pCapt->nCaptionAttrV;
	ta.nVOffset		=	pCapt->nCaptionOfstV;

#ifdef _UNICODE
	sRet	= draw_caption_unicode(pAgsSys, box, &ta, szText);
#else
	sRet	= draw_caption(pAgsSys, box, &ta, szText);
#endif

	return((BOOL)sRet);
}

/**
* タイプ選択ポップアップを表示する関数である。 \n
* @param		LPVOID pHandle \n
* @param		LPVOID pGenifa \n
* @param		_rect *pRect \n
* @param		PPANEL_CAPTION3 pCaption \n
* @return		int \n
* @see			EventParts() \n
* @note			2004-06-21 NSV7 リソース統合のため改造 \n
* @note			2006-07-12 [NSV670] 多言語化：日付/時刻ﾌｫｰﾏｯﾄの取得をﾃｽﾄﾗﾝから流用
*
* @todo 1.		2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*/
static void GenifaDrawTime(
	LPVOID			pHandle,
	LPVOID			pGenifa,
	_rect			*pRect,
	PPANEL_CAPTION3	pCaption,
	time_t tm)
{
	AGSWINDOW_SYS	*agsGS;
	TCHAR			szTime[100],szBuf[100];
	BOOL			bret;
	_rect			r;
	SYSTEMTIME		stNow;

	if( (pHandle==NULL) || (pGenifa==NULL) || (pRect==NULL) ){
		return;
	}

	agsGS = (AGSWINDOW_SYS	*)pGenifa;
	IPSSTimeToSystemTime(&tm,&stNow);

	LoadString( IPSSGetInstanceRC(pHandle), IDS_TIME0+pCaption->nFormatType,szBuf, 100 );
	if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle)==1){
		IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stNow,
				   IPSSGetTimeDispFormat(pHandle, pCaption->nFormatType),szTime, 100 );
	}else{
		IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stNow,
				   szBuf,szTime, 32 );
	}

	// 時間を描画
	memcpy( &r, pRect, sizeof(_rect) );

#ifdef _LINUX	// 00.10.5 K.Konomi 追加 fontのメモリリーク対策と高速化
	RECT rBox;
	short lang = IPSSGetCurrentLanguage(pHandle);
	rBox.left = r.Xmin;
	rBox.top = r.Ymin;
	rBox.right = r.Xmax;
	rBox.bottom = r.Ymax;
	PANEL_CAPTION2 pCaption2;
	pCaption2.nCaptionAttrH = pCaption->nCaptionAttrH;           //  銘板の位置 横 
	pCaption2.nCaptionOfstH = pCaption->nCaptionOfstH;           //  銘板の位置 横オフセット 
	pCaption2.xxx = pCaption->xxx;                     //  予約(0固定)
	pCaption2.nCaptionAttrV = pCaption->nCaptionAttrV;           //  銘板の位置 縦 
	pCaption2.nCaptionOfstV = pCaption->nCaptionOfstV;           //  銘板の位置 縦オフセット 
	pCaption2.yyy = pCaption->yyy;                     //  予約(0固定)
	memcpy( &pCaption2.font,&pCaption->font,sizeof(PANEL_FONT));                            //  フォント情報 
	// todo 1.背景色を取得
	PARTS_STRUCT_RUN	*pMem = ( PPARTS_STRUCT_RUN )IPSSGetMyData( pHandle );
	short nMainColor = 0;
	if( pMem->bBackCol == 0 ){
		nMainColor = -1;		// 背景無し
	} else {
		nMainColor = pMem->nBackCol;
		if(pMem->addressBackCol.nType >= TYPE_LOCAL){
			if (IPSSIsNumrSet(&pMem->numrBackCol)){
				IPSSIsNumrData( &pMem->numrBackCol, (void*)&nMainColor );
			}
		}
	}

	IPSSDrawCaptionEx( pHandle, NULL, agsGS, &rBox, (IPSS_CAPTION*)&pCaption2, szTime, &pMem->nFontNum[lang], nMainColor );
#else
	if(pCaption->font.nFontPoint & 0x8000){
		RECT rBox;
		rBox.left = r.Xmin;
		rBox.top = r.Ymin;
		rBox.right = r.Xmax;
		rBox.bottom = r.Ymax;
		PANEL_CAPTION2 pCaption2;
		pCaption2.nCaptionAttrH = pCaption->nCaptionAttrH;           //  銘板の位置 横 
	    pCaption2.nCaptionOfstH = pCaption->nCaptionOfstH;           //  銘板の位置 横オフセット 
		pCaption2.xxx = pCaption->xxx;                     //  予約(0固定)
		pCaption2.nCaptionAttrV = pCaption->nCaptionAttrV;           //  銘板の位置 縦 
		pCaption2.nCaptionOfstV = pCaption->nCaptionOfstV;           //  銘板の位置 縦オフセット 
		pCaption2.yyy = pCaption->yyy;                     //  予約(0固定)
		memcpy( &pCaption2.font,&pCaption->font,sizeof(PANEL_FONT));                            //  フォント情報 
		// todo 1.
		IPSSDrawCaption( pHandle, agsGS->hGenifaWnd, agsGS, &rBox, (IPSS_CAPTION*)&pCaption2, szTime );
	} else {
		bret = DrawTextWithFont( agsGS, &r, pCaption, szTime, -1);
	}
#endif
}
///////////////////////////////////////////////////////////////////////////////////////////
/**
* 指定されているフォーマット番号のフォーマットで日付表示を行う関数である。 \n
* @param		LPVOID pHandle \n
* @param		LPVOID pGenifa \n
* @param		_rect *pRect \n
* @param		PPANEL_CAPTION3 pCaption \n
* @param		time_t tm
*
* @return		int \n
*
* @see			EventParts() \n
*
* @note			2004-06-21 NSV7 リソース統合のため改造 \n
* @note			2006-07-12 [NSV670] 多言語化：日付/時刻ﾌｫｰﾏｯﾄの取得をﾃｽﾄﾗﾝから流用
*
* @todo 1.		2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*/

static void GenifaDrawDate(
	LPVOID			pHandle,
	LPVOID			pGenifa,
	_rect			*pRect,
	PPANEL_CAPTION3	pCaption ,
	time_t tm)
{
	AGSWINDOW_SYS	*agsGS;
	_TCHAR			szTime[32],szBuf[100];
	BOOL			bret;
	_rect			r;
	SYSTEMTIME		stNow;

	if( (pHandle==NULL) || (pGenifa==NULL) || (pRect==NULL) ){
		return;
	}

	agsGS = (AGSWINDOW_SYS	*)pGenifa;
	IPSSTimeToSystemTime(&tm,&stNow);

	LoadString( IPSSGetInstanceRC(pHandle), IDS_DATE0+pCaption->nFormatType,szBuf, 100 );

	if( IPSSGetVersionInfo( pHandle ) == 0x110 && IPSSGetRcLang(pHandle) == 1){
		PPARTS_STRUCT_RUN	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);
		IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stNow, IPSSGetDateDispFormat(pHandle, pMem->pDateFormat[IPSSGetCurrentLanguage(pHandle)]), szTime, 100 );
	}else{
		IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stNow, szBuf,szTime, 32 );
	}

	// 日付を描画
	memcpy( &r, pRect, sizeof(_rect) );

#ifdef _LINUX	// 00.10.5 K.Konomi 追加 fontのメモリリーク対策と高速化
	RECT rBox;
	short lang = IPSSGetCurrentLanguage(pHandle);
	rBox.left = r.Xmin;
	rBox.top = r.Ymin;
	rBox.right = r.Xmax;
	rBox.bottom = r.Ymax;
	PANEL_CAPTION2 pCaption2;
	pCaption2.nCaptionAttrH = pCaption->nCaptionAttrH;           //  銘板の位置 横 
	pCaption2.nCaptionOfstH = pCaption->nCaptionOfstH;           //  銘板の位置 横オフセット 
	pCaption2.xxx = pCaption->xxx;                     //  予約(0固定)
	pCaption2.nCaptionAttrV = pCaption->nCaptionAttrV;           //  銘板の位置 縦 
	pCaption2.nCaptionOfstV = pCaption->nCaptionOfstV;           //  銘板の位置 縦オフセット 
	pCaption2.yyy = pCaption->yyy;                     //  予約(0固定)
	memcpy( &pCaption2.font,&pCaption->font,sizeof(PANEL_FONT));                            //  フォント情報 
	// todo 1.背景色を取得
	PARTS_STRUCT_RUN	*pMem = ( PPARTS_STRUCT_RUN )IPSSGetMyData( pHandle );
	short nMainColor = 0;
	if( pMem->bBackCol == 0 ){
		nMainColor = -1;		// 背景無し
	} else {
		nMainColor = pMem->nBackCol;
		if(pMem->addressBackCol.nType >= TYPE_LOCAL){
			if (IPSSIsNumrSet(&pMem->numrBackCol)){
				IPSSIsNumrData( &pMem->numrBackCol, (void*)&nMainColor );
			}
		}
	}
	IPSSDrawCaptionEx( pHandle, NULL, agsGS, &rBox, (IPSS_CAPTION*)&pCaption2, szTime, &pMem->nFontNum[lang], nMainColor );
#else
	if(pCaption->font.nFontPoint & 0x8000){
		RECT rBox;
		rBox.left = r.Xmin;
		rBox.top = r.Ymin;
		rBox.right = r.Xmax;
		rBox.bottom = r.Ymax;
		PANEL_CAPTION2 pCaption2;
		pCaption2.nCaptionAttrH = pCaption->nCaptionAttrH;           //  銘板の位置 横 
	    pCaption2.nCaptionOfstH = pCaption->nCaptionOfstH;           //  銘板の位置 横オフセット 
		pCaption2.xxx = pCaption->xxx;                     //  予約(0固定)
	    pCaption2.nCaptionAttrV = pCaption->nCaptionAttrV;           //  銘板の位置 縦 
		pCaption2.nCaptionOfstV = pCaption->nCaptionOfstV;           //  銘板の位置 縦オフセット 
		pCaption2.yyy = pCaption->yyy;                     //  予約(0固定)
		memcpy( &pCaption2.font,&pCaption->font,sizeof(PANEL_FONT));                            //  フォント情報 

		IPSSDrawCaption( pHandle, NULL, agsGS, &rBox, (IPSS_CAPTION*)&pCaption2, szTime );
	} else {
		bret = DrawTextWithFont( agsGS, &r, pCaption, szTime, -1);
	}
#endif
}

/**
 * PanelCaption3ToIpssCaptionの説明 \n
 * PANEL_CAPTION2型のデータをIPSS_CAPTION型に変換する. \n
 * @param	PANEL_CAPTION2* pPanelCaption \n
 *				I : 変換元のデータ \n
 * @param	IPSS_CAPTION2 \n
 *				O : 変換後のデータ \n
 * @exception	NONE \n
 * @return		NONE \n
 *
 */
static void PanelCaption3ToIpssCaption( PANEL_CAPTION3* pPanelCaption, IPSS_CAPTION* pIpssCaption )
{
	if( !pPanelCaption || !pIpssCaption ){
		return;
	}

	pIpssCaption->nCaptionAttrH = pPanelCaption->nCaptionAttrH;					//  銘板の位置 横 
	pIpssCaption->nCaptionOfstH = pPanelCaption->nCaptionOfstH;					//  銘板の位置 横オフセット 
	pIpssCaption->nCaptionAttrV = pPanelCaption->nCaptionAttrV;					//  銘板の位置 縦 
	pIpssCaption->nCaptionOfstV = pPanelCaption->nCaptionOfstV;					//  銘板の位置 縦オフセット 
	memcpy( &pIpssCaption->font,&pPanelCaption->font, sizeof( PANEL_FONT ) );	//  フォント情報 
}

////////////////////////////////////////////////////////////////////////////////////
/**
 * 下から上方向に日付描画
 */
static int DateUpwardDisplay(void *pHandle, AGSWINDOW_SYS *agsGS,PARTS_STRUCT_RUN	*pMem, 
							PANEL_CAPTION3 *pCap,IPSS_CAPTION *pIpssCap,
							time_t tm,int i, long lDispTime,
							int DivLineSize0, int DivLineSize1, 
							int TimeAreaWidth, int TimeAreaHeight, double nWidth, double nHeight, int TimeWidth,int TimeHeight,
							WORD DateFormat,WORD TimeFormat, RECT rBox, WORD wDivision)
{
	_rect			rTimeArea={0};
	RECT			rTime={0};
	time_t			tmRange[2]={0};		/* 表示最古[0]と表示最新[1] */
	TCHAR			szBuf[128]={0};

	tmRange[0] = pMem->tmDispOld;
	tmRange[1] = pMem->tmDispNew;

	rTimeArea.Xmax=(short)rBox.left-DivLineSize0;
	rTimeArea.Xmin=rBox.left-DivLineSize0-TimeAreaWidth;
	if(pMem->nShowTime && pMem->nShowDate){
		rTimeArea.Ymax=(short)(rBox.bottom-nHeight*i);
		if(rTimeArea.Ymax+TimeAreaHeight>rBox.bottom+DivLineSize1)
			rTimeArea.Ymax = rBox.bottom+DivLineSize1-TimeAreaHeight;
		if(rTimeArea.Ymax<rBox.top+TimeAreaHeight) rTimeArea.Ymax=(short)rBox.top+TimeAreaHeight;
		rTimeArea.Ymin=rTimeArea.Ymax-TimeAreaHeight;
		if(rTimeArea.Ymin<rBox.top){
			rTimeArea.Ymin=(short)rBox.top;
			rTimeArea.Ymax = rTimeArea.Ymin+TimeAreaHeight;
		}
		/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
		if( i == 0 ){
			rTimeArea.Ymin = ( short )rBox.bottom - TimeAreaHeight * 2;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else if( i == wDivision ){
			rTimeArea.Ymin = ( short )rBox.top;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else{
			if( rTimeArea.Ymax > ( short )rBox.bottom - TimeAreaHeight * 2 ){
				rTimeArea.Ymax = ( short )rBox.bottom - TimeAreaHeight * 2;
			}
			if( rTimeArea.Ymin < ( short )rBox.top + TimeAreaHeight * 2 ){
				rTimeArea.Ymin = ( short )rBox.top + TimeAreaHeight * 2;
			}
			if( rTimeArea.Ymin >= rTimeArea.Ymax ){
				return 0;
			}
		}
		/* 位置補正してもはみ出す場合は小さくする */
		if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
		if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

		pCap->nFormatType=DateFormat;
		GenifaDrawDate(pHandle,agsGS,&rTimeArea,pCap,tm);
		rTimeArea.Ymin=rTimeArea.Ymax;
		rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
		if(rTimeArea.Ymax>rBox.bottom+DivLineSize1){
			rTimeArea.Ymax=(short)rBox.bottom+DivLineSize1;
			rTimeArea.Ymin = rTimeArea.Ymax - TimeAreaHeight;
		}

		/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
		if( i == 0 ){
			rTimeArea.Ymin = ( short )rBox.bottom - TimeAreaHeight;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else if( i == wDivision ){
				rTimeArea.Ymin = ( short )rBox.top + TimeAreaHeight;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else{
			if( rTimeArea.Ymax > ( short )rBox.bottom - TimeAreaHeight * 2 ){
				rTimeArea.Ymax = ( short )rBox.bottom - TimeAreaHeight * 2;
			}
			if( rTimeArea.Ymin < ( short )rBox.top + TimeAreaHeight * 2 ){
				rTimeArea.Ymin = ( short )rBox.top + TimeAreaHeight * 2;
			}
			if( rTimeArea.Ymin >= rTimeArea.Ymax ){
				return 0;
			}
		}
		/* 位置補正してもはみ出す場合は小さくする */
		if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
		if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

		pCap->nFormatType=TimeFormat;
		GenifaDrawTime(pHandle,agsGS,&rTimeArea,pCap,tm);

	}else if( pMem->nShowTime && ! pMem->nShowDate){
		rTimeArea.Ymin=(short)(rBox.bottom-nHeight*(i)-TimeAreaHeight/2-1);
		if(rTimeArea.Ymin<rBox.top) rTimeArea.Ymin= (short)rBox.top;
		rTimeArea.Ymax=(short)(rBox.bottom-nHeight*(i)+TimeAreaHeight/2+1);
		if(rTimeArea.Ymax>rBox.bottom+DivLineSize1) rTimeArea.Ymax=(short)rBox.bottom+DivLineSize1;
		/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
		if( i == 0 ){
			rTimeArea.Ymin = ( short )rBox.bottom - TimeAreaHeight;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else if( i == wDivision ){
			rTimeArea.Ymin = ( short )rBox.top;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;							
		}else{
			if( rTimeArea.Ymax > ( short )rBox.bottom - TimeAreaHeight ){
				rTimeArea.Ymax = ( short )rBox.bottom - TimeAreaHeight;
			}
			if( rTimeArea.Ymin < ( short )rBox.top + TimeAreaHeight ){
				rTimeArea.Ymin = ( short )rBox.top + TimeAreaHeight;
			}
			if( rTimeArea.Ymin >= rTimeArea.Ymax ){
				return 0;
			}
		}
		/* 位置補正してもはみ出す場合は小さくする */
		if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
		if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

		if( TimeFormat == 10 || TimeFormat == 11 ){
			GetSecFormat4StopLogOpt(TimeFormat, pMem->tmDataOld, tm, szBuf);
			SetRect( &rTime, rTimeArea.Xmin, rTimeArea.Ymin, rTimeArea.Xmax, rTimeArea.Ymax );
			PanelCaption3ToIpssCaption( pCap, pIpssCap );

			IPSSDrawCaption( pHandle, NULL, agsGS, &rTime, pIpssCap, szBuf );
		}else{
			pCap->nFormatType=TimeFormat;
			GenifaDrawTime(pHandle,agsGS,&rTimeArea,pCap,tm);
		}
	}else{
		rTimeArea.Ymin=(short)(rBox.bottom-nHeight*(i)-TimeAreaHeight/2-1);
		if(rTimeArea.Ymin<rBox.top){
			rTimeArea.Ymin = (short)rBox.top;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeHeight;
		}
		rTimeArea.Ymax=(short)(rBox.bottom-nHeight*(i)+TimeAreaHeight/2+1);
		if(rTimeArea.Ymax>rBox.bottom+DivLineSize1){
			rTimeArea.Ymax=(short)rBox.bottom+DivLineSize1;
			rTimeArea.Ymax=rTimeArea.Ymax-TimeHeight;
		}

		/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
		if( i == 0 ){
			rTimeArea.Ymin = ( short )rBox.bottom - TimeAreaHeight;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else if( i == wDivision ){
			rTimeArea.Ymin = ( short )rBox.top;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else{
			if( rTimeArea.Ymax > ( short )rBox.bottom - TimeAreaHeight ){
				rTimeArea.Ymax = ( short )rBox.bottom - TimeAreaHeight;
			}
			if( rTimeArea.Ymin < ( short )rBox.top + TimeAreaHeight ){
				rTimeArea.Ymin = ( short )rBox.top + TimeAreaHeight;
			}
			if( rTimeArea.Ymin >= rTimeArea.Ymax ){
				return 0;
			}
		}

		/* 位置補正してもはみ出す場合は小さくする */
		if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
		if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

		pCap->nFormatType=DateFormat;
		GenifaDrawDate(pHandle,agsGS,&rTimeArea,pCap,tm);
	}

	return 1;

}
////////////////////////////////////////////////////////////////////////////////////
/**
 * 上から下方向に日付描画
 */
static int DateDownDisplay(void *pHandle, AGSWINDOW_SYS *agsGS,PARTS_STRUCT_RUN	*pMem, 
							PANEL_CAPTION3 *pCap,IPSS_CAPTION *pIpssCap,
							time_t tm,int i, long lDispTime,
							int DivLineSize0, int DivLineSize1, 
							int TimeAreaWidth, int TimeAreaHeight, double nWidth, double nHeight, int TimeWidth,int TimeHeight,
							WORD DateFormat,WORD TimeFormat, RECT rBox, WORD wDivision)
{
	_rect			rTimeArea={0};
	RECT			rTime={0};
	time_t			tmRange[2]={0};		/* 表示最古[0]と表示最新[1] */
	TCHAR			szBuf[128]={0};

	rTimeArea.Xmax=(short)rBox.left-DivLineSize0;
	rTimeArea.Xmin=rBox.left-DivLineSize0-TimeAreaWidth;
	if(pMem->nShowTime && pMem->nShowDate){
		rTimeArea.Ymax=(short)(rBox.top+nHeight*i);
		if(rTimeArea.Ymax+TimeAreaHeight>rBox.bottom)
			rTimeArea.Ymax -= TimeAreaHeight;
		if(rTimeArea.Ymax>rBox.bottom) rTimeArea.Ymax=(short)rBox.bottom;
		rTimeArea.Ymin=rTimeArea.Ymax-TimeAreaHeight;
		if(rTimeArea.Ymin<rBox.top-DivLineSize1){
			rTimeArea.Ymin=(short)rBox.top-DivLineSize1;
			rTimeArea.Ymax = rTimeArea.Ymin+TimeAreaHeight;
		}

		/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
		if( i == 0 ){
			rTimeArea.Ymin = ( short )rBox.top;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else if( i == wDivision ) {
			rTimeArea.Ymin = ( short )rBox.bottom - TimeAreaHeight * 2;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else{
			if( rTimeArea.Ymax > ( short )rBox.bottom - TimeHeight * 2 ){
				rTimeArea.Ymax = ( short )rBox.bottom - TimeHeight * 2;
			}
			if( rTimeArea.Ymin < ( short )rBox.top + TimeHeight * 2 ){
				rTimeArea.Ymin = ( short )rBox.top + TimeHeight * 2;
			}
			if( rTimeArea.Ymin >= rTimeArea.Ymax ){
				return 0;
			}
		}
		/* 位置補正してもはみ出す場合は小さくする */
		if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
		if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

		pCap->nFormatType=DateFormat;
		GenifaDrawDate(pHandle,agsGS,&rTimeArea,pCap,tm);
		rTimeArea.Ymin=rTimeArea.Ymax;
		rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
		if(rTimeArea.Ymax>rBox.bottom) rTimeArea.Ymax=(short)rBox.bottom;

		/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
		if( i == 0 ){
			rTimeArea.Ymin = ( short )rBox.top + TimeAreaHeight;
			rTimeArea.Ymax= rTimeArea.Ymin + TimeAreaHeight;
		}else if( i == wDivision ){
			rTimeArea.Ymin = ( short )rBox.bottom - TimeAreaHeight;
			rTimeArea.Ymax= rTimeArea.Ymin + TimeAreaHeight;
		}else{
			if( rTimeArea.Ymax > ( short )rBox.bottom - TimeHeight * 2 ){
				rTimeArea.Ymax = ( short )rBox.bottom - TimeHeight * 2;
			}
			if( rTimeArea.Ymin < ( short )rBox.top + TimeHeight * 2 ){
				rTimeArea.Ymin = ( short )rBox.top + TimeHeight * 2;
			}
			if( rTimeArea.Ymin >= rTimeArea.Ymax ){
				return 0;
			}
		}
		/* 位置補正してもはみ出す場合は小さくする */
		if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
		if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

		pCap->nFormatType=TimeFormat;
		GenifaDrawTime(pHandle,agsGS,&rTimeArea,pCap,tm);
	}else if( pMem->nShowTime && ! pMem->nShowDate){
		rTimeArea.Ymin=(short)(rBox.top+nHeight*(i)-TimeAreaHeight/2-1);
		if(rTimeArea.Ymin<rBox.top-DivLineSize1) rTimeArea.Ymin=(short)rBox.top-DivLineSize1;
		rTimeArea.Ymax=(short)(rBox.top+nHeight*(i)+TimeAreaHeight/2+1);
		if(rTimeArea.Ymax>rBox.bottom) rTimeArea.Ymax=(short)rBox.bottom;

		/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
		if( i == 0 ){
			rTimeArea.Ymin = ( short )rBox.top;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else if( i == wDivision ){
			rTimeArea.Ymin = ( short )rBox.bottom - TimeAreaHeight;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else{
			if( rTimeArea.Ymax > ( short )rBox.bottom - TimeHeight ){
				rTimeArea.Ymax = ( short )rBox.bottom - TimeHeight;
			}
			if( rTimeArea.Ymin < ( short )rBox.top + TimeHeight ){
				rTimeArea.Ymin = ( short )rBox.top + TimeHeight;
			}
			if( rTimeArea.Ymin >= rTimeArea.Ymax ){
				return 0;
			}
		}
		/* 位置補正してもはみ出す場合は小さくする */
		if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
		if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

		if( TimeFormat == 10 || TimeFormat == 11 ){
			GetSecFormat4StopLogOpt(TimeFormat, pMem->tmDataOld, tm, szBuf);
			SetRect( &rTime, rTimeArea.Xmin, rTimeArea.Ymin, rTimeArea.Xmax, rTimeArea.Ymax );
			PanelCaption3ToIpssCaption( pCap, pIpssCap );
			IPSSDrawCaption( pHandle, NULL, agsGS, &rTime, pIpssCap, szBuf );
		}else{
			pCap->nFormatType=TimeFormat;
			GenifaDrawTime(pHandle,agsGS,&rTimeArea,pCap,tm);
		}
	}else{
		rTimeArea.Ymin=(short)(rBox.top+nHeight*(i)-TimeAreaHeight/2-1);
		if(rTimeArea.Ymin<rBox.top-DivLineSize1) rTimeArea.Ymin=(short)rBox.top-DivLineSize1;
		rTimeArea.Ymax=(short)(rBox.top+nHeight*(i)+TimeAreaHeight/2+1);
		if(rTimeArea.Ymax>rBox.bottom) rTimeArea.Ymax=(short)rBox.bottom;

		/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
		if( i == 0 ){
			rTimeArea.Ymin = ( short )rBox.top;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else if( i == wDivision ){
			rTimeArea.Ymin = ( short )rBox.bottom - TimeAreaHeight;
			rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
		}else{
			if( rTimeArea.Ymax > ( short )rBox.bottom - TimeHeight ){
				rTimeArea.Ymax = ( short )rBox.bottom - TimeHeight;
			}
			if( rTimeArea.Ymin < ( short )rBox.top + TimeHeight ){
				rTimeArea.Ymin = ( short )rBox.top + TimeHeight;
			}
			if( rTimeArea.Ymin >= rTimeArea.Ymax ){
				return 0;
			}
		}
		/* 位置補正してもはみ出す場合は小さくする */
		if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
		if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

		pCap->nFormatType=DateFormat;
		GenifaDrawDate(pHandle,agsGS,&rTimeArea,pCap,tm);
	}
	return 1;
}

////////////////////////////////////////////////////////////////////////////////////
/**
 * 左から右方向に日付描画
 */
static int DateLeftToRightDisplay(void *pHandle, AGSWINDOW_SYS *agsGS,PARTS_STRUCT_RUN	*pMem, 
							PANEL_CAPTION3 *pCap,IPSS_CAPTION *pIpssCap,
							time_t tm,int i, long lDispTime,
							int DivLineSize0, int DivLineSize1, 
							int TimeAreaWidth, int TimeAreaHeight, double nWidth, double nHeight, int TimeWidth,int TimeHeight,
							WORD DateFormat,WORD TimeFormat, RECT rBox, WORD wDivision)
{
	_rect			rTimeArea={0};
	RECT			rTime={0};
	time_t			tmRange[2]={0};		/* 表示最古[0]と表示最新[1] */
	TCHAR			szBuf[128]={0};

	TimeAreaWidth=(short)nWidth;				/// 時刻表示幅をセット
	rTimeArea.Xmin=(short)(rBox.left+nWidth*(i)-TimeAreaWidth/2);
	if(rTimeArea.Xmin<rBox.left-DivLineSize1){
		rTimeArea.Xmin=(short)rBox.left-DivLineSize1;
		pCap->nCaptionAttrH = CAPTION_ATTR_LEFT;		/* 左詰 */
	}
	rTimeArea.Xmax=rTimeArea.Xmin+TimeAreaWidth;
	if(rTimeArea.Xmax>rBox.right){
		rTimeArea.Xmax=(short)rBox.right;
		rTimeArea.Xmin = rTimeArea.Xmax-TimeAreaWidth;
		if(rTimeArea.Xmin < rBox.left-DivLineSize1) {
			rTimeArea.Xmin=(short)rBox.left-DivLineSize1;
		}
		pCap->nCaptionAttrH = CAPTION_ATTR_RIGHT;		/* 右詰 */
	}

	/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
	if( i == 0 ){
		rTimeArea.Xmin = ( short )rBox.left;
		rTimeArea.Xmax = rTimeArea.Xmin + TimeWidth;
	}else if( i == wDivision ){
		rTimeArea.Xmin = ( short )rBox.right - TimeWidth;
		rTimeArea.Xmax = rTimeArea.Xmin + TimeWidth;
	}else{					
		if( rTimeArea.Xmax > ( short )rBox.right - TimeWidth ){
			rTimeArea.Xmax = ( short )rBox.right - TimeWidth;
		}
		if( rTimeArea.Xmin < ( short )( short )rBox.left + TimeWidth ){
			rTimeArea.Xmin = ( short )( short )rBox.left + TimeWidth;
		}
		if( rTimeArea.Xmin >= rTimeArea.Xmax ){
			return 0;
		}
	}
	/* 位置補正してもはみ出す場合は小さくする */
	if( rTimeArea.Xmin < ( short )rBox.left		){ rTimeArea.Xmin = ( short )rBox.left; }
	if( rTimeArea.Xmax > ( short )rBox.right	){ rTimeArea.Xmax = ( short )rBox.right; }

	if(pMem->nShowTime && pMem->nShowDate){
		/// 時間と日付を表示する
		rTimeArea.Ymin=rBox.bottom+DivLineSize0;
		rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
		pCap->nFormatType=DateFormat;
		GenifaDrawDate(pHandle,agsGS,&rTimeArea,pCap,tm);

		rTimeArea.Ymin=rTimeArea.Ymax;
		rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
		pCap->nFormatType=TimeFormat;
		GenifaDrawTime(pHandle,agsGS,&rTimeArea,pCap,tm);

	}else if( pMem->nShowTime && ! pMem->nShowDate){
		
		/// 時間のみ表示
		rTimeArea.Ymin=rBox.bottom+DivLineSize0;
		rTimeArea.Ymax=rBox.bottom+DivLineSize0+TimeAreaHeight;
		
		if( TimeFormat == 10 || TimeFormat == 11 ){
			GetSecFormat4StopLogOpt(TimeFormat, pMem->tmDataOld, tm, szBuf);
			SetRect( &rTime, rTimeArea.Xmin, rTimeArea.Ymin, rTimeArea.Xmax, rTimeArea.Ymax );
			PanelCaption3ToIpssCaption( pCap, pIpssCap );
			IPSSDrawCaption( pHandle, NULL, agsGS, &rTime, pIpssCap, szBuf );
			
		}else{
			pCap->nFormatType=TimeFormat;
			GenifaDrawTime(pHandle,agsGS,&rTimeArea,pCap,tm);
		}
	}else{
		
		/// 日付のみ表示
		rTimeArea.Ymin=(short)rBox.bottom+DivLineSize0;
		rTimeArea.Ymax=rBox.bottom+DivLineSize0+TimeAreaHeight;
		pCap->nFormatType=DateFormat;
		GenifaDrawDate(pHandle,agsGS,&rTimeArea,pCap,tm);
		
	}

	return 1;
}

////////////////////////////////////////////////////////////////////////////////////
/**
 * 右から左方向に日付描画
 */
static int DateRightToLeftDisplay(void *pHandle, AGSWINDOW_SYS *agsGS,PARTS_STRUCT_RUN	*pMem, 
							PANEL_CAPTION3 *pCap,IPSS_CAPTION *pIpssCap,
							time_t tm,int i, long lDispTime,
							int DivLineSize0, int DivLineSize1, 
							int TimeAreaWidth, int TimeAreaHeight, double nWidth, double nHeight, int TimeWidth,int TimeHeight,
							WORD DateFormat,WORD TimeFormat, RECT rBox, WORD wDivision)
{
	_rect			rTimeArea={0};
	RECT			rTime={0};
	time_t			tmRange[2]={0};		/* 表示最古[0]と表示最新[1] */
	TCHAR			szBuf[128]={0};

	TimeAreaWidth=(short)nWidth;
	rTimeArea.Xmin=(short)(rBox.right-nWidth*(i)-TimeAreaWidth/2);
	if(rTimeArea.Xmin<rBox.left){
		rTimeArea.Xmin=(short)rBox.left;
		pCap->nCaptionAttrH = CAPTION_ATTR_LEFT;		/* 左詰 */
	}
	rTimeArea.Xmax=rTimeArea.Xmin+TimeAreaWidth;
	if(rTimeArea.Xmax>rBox.right+DivLineSize1){
		rTimeArea.Xmax=(short)rBox.right+DivLineSize1;
		rTimeArea.Xmin = rTimeArea.Xmax-TimeAreaWidth;
		if(rTimeArea.Xmin < rBox.left) {
			rTimeArea.Xmin=(short)rBox.left;
		}
		pCap->nCaptionAttrH = CAPTION_ATTR_RIGHT;		/* 右詰 */
	}

	/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
	if( i == 0 ){
		rTimeArea.Xmin = ( short )rBox.right - TimeWidth;
		rTimeArea.Xmax = rTimeArea.Xmin + TimeWidth;
	}else if( i == wDivision ){
		rTimeArea.Xmin = ( short )rBox.left;
		rTimeArea.Xmax = rTimeArea.Xmin + TimeWidth;
	}else{					
		if( rTimeArea.Xmax > ( short )rBox.right - TimeWidth ){
			rTimeArea.Xmax = ( short )rBox.right - TimeWidth;
		}
		if( rTimeArea.Xmin < ( short )rBox.left + TimeWidth ){
			rTimeArea.Xmin = ( short )rBox.left + TimeWidth;
		}
		if( rTimeArea.Xmin >= rTimeArea.Xmax ){
			return 0;
		}
	}
	/* 位置補正してもはみ出す場合は小さくする */
	if( rTimeArea.Xmin < ( short )rBox.left		){ rTimeArea.Xmin = ( short )rBox.left; }
	if( rTimeArea.Xmax > ( short )rBox.right	){ rTimeArea.Xmax = ( short )rBox.right; }

	// 2000/7/27 B-1564 両端の日付／時間の表示が重なる kawamura ↑
	if(pMem->nShowTime && pMem->nShowDate){
		rTimeArea.Ymin=(short)rBox.bottom+DivLineSize0;
		rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
		pCap->nFormatType=DateFormat;
		GenifaDrawDate(pHandle,agsGS,&rTimeArea,pCap,tm);
		rTimeArea.Ymin=rTimeArea.Ymax;
		rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
		pCap->nFormatType=TimeFormat;
		GenifaDrawTime(pHandle,agsGS,&rTimeArea,pCap,tm);
	}else if( pMem->nShowTime && ! pMem->nShowDate){
		rTimeArea.Ymax=rBox.bottom+DivLineSize0+TimeAreaHeight;
		rTimeArea.Ymin=(short)rBox.bottom+DivLineSize0;
		
		if( TimeFormat == 10 || TimeFormat == 11 ){
			GetSecFormat4StopLogOpt(TimeFormat, pMem->tmDataOld, tm, szBuf);
			SetRect( &rTime, rTimeArea.Xmin, rTimeArea.Ymin, rTimeArea.Xmax, rTimeArea.Ymax );
			PanelCaption3ToIpssCaption( pCap, pIpssCap );
			IPSSDrawCaption( pHandle, NULL, agsGS, &rTime, pIpssCap, szBuf );
		}else{
			pCap->nFormatType=TimeFormat;
			GenifaDrawTime(pHandle,agsGS,&rTimeArea,pCap,tm);
		}
	}else{
		rTimeArea.Ymax=rBox.bottom+DivLineSize0+TimeAreaHeight;
		rTimeArea.Ymin=(short)rBox.bottom+DivLineSize0;
		pCap->nFormatType=DateFormat;
		GenifaDrawDate(pHandle,agsGS,&rTimeArea,pCap,tm);
	}

	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログの日時描画処理  (NSV6でDrawTrendから分割)\n
* 日付と時刻を表示する\n
* NSV6からms表示可能なオプションを追加する。先頭と最後は確実に表示する。
*
* @param	void				*pHandle	I:部品ハンドル
* @param	void				*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param	AGSWINDOW_SYS		*agsGS		I:描画ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	RECT				*prBox		I/O:グラフ表示領域
* @param	long				lDispTime	I:時間軸スケール
*
* @return	long :	1 : 日時描画有り\n
*					0 : 日時描画無し
*
* @see	TrendDraw
* @note		2004-04-06	Ver6　読み出したCSVのみ表示対応
* @todo 1	2004-05-14	Ver6　ｸﾞﾗﾌ表示位置を1ﾄﾞｯﾄ上にし枠線と重ならないようにする
* @todo 2.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*/
long DrawTrendTime4StopLogOpt(
	void				*pHandle,
	void				*lParam,
	AGSWINDOW_SYS		*agsGS,
	PARTS_STRUCT_RUN	*pMem,
	RECT				*prBox,
	long				lDispHead,
	long				lDispTime,
	BOOL				bMustCheckRing)
{
	RECT			rBox;
	PANEL_CAPTION3	Cap;
	PANEL_CAPTION3	Capw;
	IPSS_CAPTION	ipssCap;
	IPSS_CAPTION	Caption2;
	unsigned short	nCurLang;
	double			nWidth;
	double			nHeight;
	int				DivLineSize0;
	int				DivLineSize1;
	int				TimeAreaWidth;
	int				TimeAreaHeight;
	int				TimeWidth;
	int				TimeHeight;
	time_t			tmOld;			/* 最古データ日時         */
	time_t			tmRange[2];		/* 表示最古[0]と表示最新[1] */
	BOOL			bTimeDrawFlag=FALSE;
	_rect			rTimeArea;
	WORD			TimeFormat;
	WORD			DateFormat;
	TCHAR			szBuf[100];
	RECT			rTime;
	short			nMainColor = 0; // todo 2.

	WORD			wDivision = 0;		/*表示点数*/
	WORD			wDrwDiv = 0;
	long			lInterval = 0, lLogCnt = 0, lDrwDispTime = 0;
	float			fLength = 0;
	RECT			rBoxTemp = {0};
	PPANEL_DLOG_RUN			pDlog = NULL;
	PPANEL_DLOG_ITEM 		pItem = NULL;
	PPANEL_DLOG_ITEM_RUN 	pItemR = NULL;
#ifdef	TRENDDRAW_DEBUG_PRINT
SYSTEMTIME		stTM = {0}, stTM1 = {0};
#endif	/*#ifdef	TRENDDRAW_DEBUG_PRINT*/

	/* パラメータチェック */
	if( (pHandle==NULL) || (lParam==NULL) || (agsGS==NULL) ||
		(pMem==NULL) ||	(prBox==NULL) ){
		return( 0 );
	}

	/* 初期設定 */
	rBox		= *prBox;
	nWidth		= pMem->nWidth;
	nHeight		= pMem->nHeight;
	tmOld		= pMem->tmDataOld;
	tmRange[0]	= pMem->tmDispOld;
	tmRange[1]	= pMem->tmDispNew;
	/*ﾃﾞｰﾀﾛｸﾞ情報*/
	pDlog	= (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	//pItem	= &pDlog->pItem[pMem->bGroupNo];
	//pItemR	= &pDlog->pItemR[pMem->bGroupNo];
	//=================================================================================
	//  [NSV3 Porting] : address fetching for datalog shared memory
	//=================================================================================
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
	pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]
	/*時間軸ｽｹｰﾙから点数を取得する*/
	wDivision = GetTimeAxisScaleDivision(pItem, pItemR, lDispTime);
	wDrwDiv = wDivision;
	/*時間軸ｽｹｰﾙ保存*/
	lDrwDispTime = lDispTime;
	/*ｻﾝﾌﾟﾘﾝｸﾞ周期取得*/
	lInterval = GetLogSamplingTime(pItem, pItemR);
	/*ﾛｸﾞ点数取得*/
	if (pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME || pMem->DlogCsv.nDataRead == CSV_MODE_TIME){
		lLogCnt = pMem->DlogCsv.lLogCnt;
	}
	else {
		lLogCnt = pItem->lDispCnt;
	}
	if (1 > lLogCnt) {
		lLogCnt = 2;
	}
	/*時間軸の単位時間当たりの長さ取得*/
	rBoxTemp	= *prBox;
	switch (pMem->nDirection){
	////////////////////////////////////////////////////////////////////////////////////////
	case 0:		/* 下から上 */
	case 1:		/* 上から下 */
		fLength = (float)((float)(rBoxTemp.bottom - rBoxTemp.top) / (float)lDispTime);
		break;
	////////////////////////////////////////////////////////////////////////////////////////
	case 2:		/* 左から右 */
	case 3:		/* 右から左 */
	default:
		fLength = (float)((float)(rBoxTemp.right - rBoxTemp.left) / (float)lDispTime);
		break;
	}
	/*時間軸ｽｹｰﾙとﾛｸﾞ全体時間比較*/
	if (lDispTime > ((lLogCnt - 1) * lInterval)) {
		/*実際に表示する時間軸ｽｹｰﾙ取得*/
		lDrwDispTime = (long)((lLogCnt - 1) * lInterval);
		/*ﾛｸﾞ全体の時間が時間軸ｽｹｰﾙより小さい場合(部品内に全てのﾛｸﾞが表示できる場合)*/
		/*日時の最終表示位置を取得*/
		wDrwDiv = (WORD)(lLogCnt - 1);
		/********************************/
		/*多い分、部品の座標を縮める	*/
		/********************************/
		switch (pMem->nDirection){
		////////////////////////////////////////////////////////////////////////////////////////
		case 0:		/* 下から上 */
			rBoxTemp.top = rBoxTemp.bottom - (short)((float)lDrwDispTime * fLength);
			break;
		////////////////////////////////////////////////////////////////////////////////////////
		case 1:		/* 上から下 */
			rBoxTemp.bottom = rBoxTemp.top + (short)((float)lDrwDispTime * fLength);
			break;
		////////////////////////////////////////////////////////////////////////////////////////
		case 2:		/* 左から右 */
			rBoxTemp.right = rBoxTemp.left + (short)((float)lDrwDispTime * fLength);
			break;
		////////////////////////////////////////////////////////////////////////////////////////
		case 3:		/* 右から左 */
			rBoxTemp.left = rBoxTemp.right - (short)((float)lDrwDispTime * fLength);
			break;
		default:
			rBoxTemp.right = rBoxTemp.left + (short)((float)lDrwDispTime * fLength);
			break;
		}
	}
	else {
		/*一度に表示可能な時間軸ｽｹｰﾙが小さい場合*/
		if ((wDivision * lInterval) < lDispTime) {
			/*実際に表示する時間軸ｽｹｰﾙ取得*/
			if (0 < wDivision) {
				lDrwDispTime = (long)(wDivision * lInterval);
			}
			else {
				lDrwDispTime = lInterval;
			}
			/*実際に表示する時間軸ｽｹｰﾙから部品座標変更*/
			switch (pMem->nDirection){
			////////////////////////////////////////////////////////////////////////////////////////
			case 0:		/* 下から上 */
				rBoxTemp.top = rBoxTemp.bottom - (short)((float)lDrwDispTime * fLength);
				break;
			////////////////////////////////////////////////////////////////////////////////////////
			case 1:		/* 上から下 */
				rBoxTemp.bottom = rBoxTemp.top + (short)((float)lDrwDispTime * fLength);
				break;
			////////////////////////////////////////////////////////////////////////////////////////
			case 2:		/* 左から右 */
				rBoxTemp.right = rBoxTemp.left + (short)((float)lDrwDispTime * fLength);
				break;
			////////////////////////////////////////////////////////////////////////////////////////
			case 3:		/* 右から左 */
				rBoxTemp.left = rBoxTemp.right - (short)((float)lDrwDispTime * fLength);
				break;
			default:
				rBoxTemp.right = rBoxTemp.left + (short)((float)lDrwDispTime * fLength);
				break;
			}
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////
	/* 日時表示用文字属性の設定 */
	DateSetDisplayCharacterAttributes( pHandle, pMem, 
										&TimeFormat, &DateFormat, &Cap, &Caption2);
	////////////////////////////////////////////////////////////////////////////////////////////////
	// todo 2.背景色を取得
	if( pMem->bBackCol == 0 ){
		nMainColor = -1;		// 背景無し
	} else {
		nMainColor = pMem->nBackCol;
		if(pMem->addressBackCol.nType >= TYPE_LOCAL){
			if (IPSSIsNumrSet(&pMem->numrBackCol)){
				IPSSIsNumrData( &pMem->numrBackCol, (void*)&nMainColor );
			}
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////
	/* 日付時間表示する領域の高さを算出 */
	// todo 2.
	TCHAR szString[10] = { 0 };	// 日付時間表示なので幅の大きい'8'を渡して幅を取得する。
	szString[0] = '8';
	TimeAreaHeight = IPSSGetFontHeight( pHandle, &Caption2, szString );
	// 00.10.5 K.Konomi 時刻の上側が欠ける事が有るので補正
	TimeAreaHeight += 2;
	if(pMem->nShowTime || pMem->nShowDate){
		if(TimeAreaHeight*(pMem->nShowTime+pMem->nShowDate)>rBox.bottom-rBox.top){
			TimeAreaHeight=(rBox.bottom-rBox.top)/(pMem->nShowTime+pMem->nShowDate)-1;
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////
	/* 日付時間表示する領域の幅を算出 */
	DateTimeWidthDisplayAreaCalculation( pHandle, lParam, pMem,
												&Cap, &Caption2,
												TimeFormat, DateFormat, lDrwDispTime,
												&TimeWidth, &TimeHeight, 
												&TimeAreaWidth, &TimeAreaHeight, &rBoxTemp, wDrwDiv);
	/*ｸﾞﾗﾌ表示高さ補正値反映*/
	if (pMem->nDirection == 0 || pMem->nDirection == 1) {	/* 上下 */
		rBox.left = rBoxTemp.left;
	}
	else {													/* 左右 */
		rBox.bottom = rBoxTemp.bottom;
	}
	////////////////////////////////////////////////////////////////////////////////////////////////
	/*ｸﾞﾗﾌをﾌﾟﾛｯﾄする点数を分割数とし、各目盛り間の長さを求め、日時描画に使用する*/
	CalculateLengthScale(pMem,&DivLineSize0,&DivLineSize1,&nHeight,&nWidth,&rBoxTemp,wDrwDiv);
	////////////////////////////////////////////////////////////////////////////////////////////////
	/* 時間軸目盛り有りで日付又は時間の表示設定があれば表示を行う ========= */
	/* 先頭の日時は表示最古の時間情報とし、以降の日時は目盛り毎に表示する */
	/* NSV6:CSVデータのみの場合は日時表示しない */
	if ((pMem->nShowTime || pMem->nShowDate) && pMem->lggrad[0].nValid) {
		/*ロギングされている日付を表示*/
		long		i, j, k;
		time_t 		tm = tmRange[0];
		long		lMaxTemp = ( bMustCheckRing ) ? pItem->lDispCnt:pItemR->lHead+1;
		long		lDispOld = lDispHead;
		/*CSVのみ表示対応*/
		if (pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME || pMem->DlogCsv.nDataRead == CSV_MODE_TIME){
			/*表示開始位置をCSVﾃﾞｰﾀから取得*/
			if (!GetLogDataPosByDateTimeFromCsv(pMem->DlogCsv.lLogCnt - 1, tm, &pMem->DlogCsv, &lDispOld)) {
				if (pMem->DlogCsv.lLogCnt > 0) {
					/*見つからなければﾛｸﾞ最古位置*/
					lDispOld = 0;
				}
			}
		}
TRENDDRAW_DEBUG_TRACE("DrawTrendTime4StopLogOpt: *** START *** ---> lDispOld[%d] wDivision[%d] wDrwDiv[%d]\n", lDispOld, wDivision, wDrwDiv);
TRENDDRAW_DEBUG_TRACE("DrawTrendTime4StopLogOpt: lHead    [%5d] lDispCnt    [%5d]\n", pItemR->lHead, pItem->lDispCnt);
TRENDDRAW_DEBUG_TRACE("DrawTrendTime4StopLogOpt: nDataRead[%5d] lLogCnt     [%5d]\n", pMem->DlogCsv.nDataRead, pMem->DlogCsv.lLogCnt);
TRENDDRAW_DEBUG_TRACE("DrawTrendTime4StopLogOpt: lDispTime[%5d] lDrwDispTime[%5d] bMustCheckRing[%d]\n", lDispTime, lDrwDispTime, bMustCheckRing);
#ifdef TRENDDRAW_DEBUG_PRINT
IPSSTimeToSystemTime(&tmRange[0], &stTM);
IPSSTimeToSystemTime(&tmRange[1], &stTM1);
TRENDDRAW_DEBUG_TRACE(
					"DrawTrendTime4StopLogOpt: tmRange[0] ---> [%04d/%02d/%02d %02d:%02d:%02d]\n",
					stTM.wYear, stTM.wMonth, stTM.wDay, stTM.wHour, stTM.wMinute, stTM.wSecond
					);
TRENDDRAW_DEBUG_TRACE(
					"DrawTrendTime4StopLogOpt: tmRange[1] ---> [%04d/%02d/%02d %02d:%02d:%02d]\n",
					stTM1.wYear, stTM1.wMonth, stTM1.wDay, stTM1.wHour, stTM1.wMinute, stTM1.wSecond
					);
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/

		for (i = 0, j = lDispOld, k = 0; ; j++, k++) {	/*iはﾌﾟﾛｯﾄｶｳﾝﾀ、jはﾃﾞｰﾀ位置、kはﾙｰﾌﾟ回数(=参照したﾃﾞｰﾀ点数)*/
			//////////////////////////////////////////////////////////////////////////////
			/*描画点数分書き終わったら終了*/
			if (i > wDivision) {
TRENDDRAW_DEBUG_TRACE("DrawTrendTime4StopLogOpt: *** Roop out *** ---> i[%d] wDivision[%d]\n", i, wDivision);
				break;
			}
			/*描画ﾃﾞｰﾀ無しなら終了*/
			if (0 > lDispOld) {
TRENDDRAW_DEBUG_TRACE("DrawTrendTime4StopLogOpt: *** Roop out *** ---> i[%d] lDispOld[%d]\n", i, lDispOld);
				break;
			}
			//////////////////////////////////////////////////////////////////////////////
			/*CSVのみ表示対応*/
			if (pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME || pMem->DlogCsv.nDataRead == CSV_MODE_TIME){
				/*点数ﾁｪｯｸ*/
				if (pMem->DlogCsv.lLogCnt <= k) {
					break;
				}
				/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
				if (IsMarkCsvLogData(&pMem->DlogCsv, j)) {
					continue;
				}
				else {
					/*ﾛｸﾞから日時取得*/
					tm = pMem->DlogCsv.pSaveTime[j];
				}
			}
			else {
				/*ﾘﾝｸﾞﾁｪｯｸ*/
				if (bMustCheckRing) {
					if (j >= lMaxTemp) {
						j = 0;
					}
				}
				else {
					/*ﾘﾝｸﾞしていない場合、最終ﾃﾞｰﾀ以降になったら終了*/
					if (j >= lMaxTemp) {
TRENDDRAW_DEBUG_TRACE("DrawTrendTime4StopLogOpt: *** Roop out *** ---> i[%d] j[%d] lMaxTemp[%d]\n", i, j, lMaxTemp);
						break;
					}
				}
				/*点数ﾁｪｯｸ*/
				if (pItem->lDispCnt <= k) {
TRENDDRAW_DEBUG_TRACE("DrawTrendTime4StopLogOpt: *** Roop out *** ---> i[%d] k[%d] lDispCnt[%d]\n", i, j, pItem->lDispCnt);
					break;
				}
				/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
				if (IsMarkLogData(pItemR, (long)(j * pItem->nNum))) {
					continue;
				}
				else {
					/*ﾃﾞｰﾀ無効ﾁｪｯｸ*/
					//=================================================================================
					//  [NSV3 Porting] : address fetching for datalog shared memory
					//=================================================================================
					if (((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[j*pItem->nNum].nValid != 1) {	//[NSV3 Porting]
						continue;
					}
					else {
						/*ﾛｸﾞから日時取得*/
						tm = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[j];	//[NSV3 Porting]
					}
				}
			}
			//////////////////////////////////////////////////////////////////////////////
			/*表示最新日時より大きい場合は描画しない								*/
			/* ---> 描画中にﾃﾞｰﾀが更新されて、表示先頭位置が先頭でなくなった場合対策*/
			if (tm <= tmRange[1]) {
#ifdef TRENDDRAW_DEBUG_PRINT
IPSSTimeToSystemTime(&tm, &stTM);
TRENDDRAW_DEBUG_TRACE(
					"DrawTrendTime4StopLogOpt: tm[%04d/%02d/%02d %02d:%02d:%02d] ---> i[%d] j[%d] lDispOld[%d]\n",
					stTM.wYear, stTM.wMonth, stTM.wDay, stTM.wHour, stTM.wMinute, stTM.wSecond, i, j, lDispOld
					);
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
				//////////////////////////////////////////////////////////////////////////////
				/*日時描画*/
				memcpy(&Capw,&Cap,sizeof(Cap));
				switch (pMem->nDirection){
				////////////////////////////////////////////////////////////////////////////////////////
				case 0:		/* 下から上 */
					if( !DateUpwardDisplay(pHandle, agsGS, pMem, &Cap, &ipssCap,
									tm, i, lDrwDispTime, DivLineSize0, DivLineSize1,
									TimeAreaWidth, TimeAreaHeight, nWidth, nHeight,TimeWidth, TimeHeight,
									DateFormat, TimeFormat,	rBoxTemp, wDrwDiv) ) {
						;	/*描画ｶｳﾝﾀｱｯﾌﾟのため、ｴﾗｰ処理なし*/
					}
					break;
				////////////////////////////////////////////////////////////////////////////////////////
				case 1:		/* 上から下 */
					if( !DateDownDisplay(pHandle, agsGS, pMem, &Cap, &ipssCap,
									tm, i, lDrwDispTime, DivLineSize0, DivLineSize1,
									TimeAreaWidth, TimeAreaHeight, nWidth, nHeight,TimeWidth, TimeHeight,
									DateFormat, TimeFormat,	rBoxTemp, wDrwDiv) ) {
						;	/*描画ｶｳﾝﾀｱｯﾌﾟのため、ｴﾗｰ処理なし*/
					}
					break;
				////////////////////////////////////////////////////////////////////////////////////////
				case 2:		/* 左から右 */
					if( !DateLeftToRightDisplay(pHandle, agsGS, pMem, &Capw, &ipssCap,
									tm, i, lDrwDispTime, DivLineSize0, DivLineSize1,
									TimeAreaWidth, TimeAreaHeight, nWidth, nHeight,TimeWidth, TimeHeight,
									DateFormat, TimeFormat,	rBoxTemp, wDrwDiv) ) {
						;	/*描画ｶｳﾝﾀｱｯﾌﾟのため、ｴﾗｰ処理なし*/
					}
					break;
				////////////////////////////////////////////////////////////////////////////////////////
				case 3:		/* 右から左 */
					if( !DateRightToLeftDisplay(pHandle, agsGS, pMem, &Capw, &ipssCap,
									tm, i, lDrwDispTime, DivLineSize0, DivLineSize1,
									TimeAreaWidth, TimeAreaHeight, nWidth, nHeight,TimeWidth, TimeHeight,
									DateFormat, TimeFormat,	rBoxTemp, wDrwDiv) ) {
						;	/*描画ｶｳﾝﾀｱｯﾌﾟのため、ｴﾗｰ処理なし*/
					}
					break;
				}
				/*ｶｳﾝﾀｲﾝｸﾘﾒﾝﾄ*/
				i++;
			}
			else {
				/*描画数ﾃﾞｸﾘﾒﾝﾄ*/
				wDivision -= 1;
			}
		}
TRENDDRAW_DEBUG_TRACE("DrawTrendTime4StopLogOpt: *** END   *** ---> i[%d] wDivision[%d] wDrwDiv[%d]\n", i, wDivision, wDrwDiv);
	}

	////////////////////////////////////////////////////////////////////////////////////////////////
	/*実際の目盛りと補助目盛り描画のため、分割数から各目盛り間の長さを求め直す*/
	CalculateLengthScale(pMem,&DivLineSize0,&DivLineSize1,&nHeight,&nWidth,&rBox,pMem->lggrad[0].wDivision);

	*prBox             = rBox;
	pMem->nWidth       = nWidth;
	pMem->nHeight      = nHeight;
	pMem->DivLineSize0 = DivLineSize0;
	pMem->DivLineSize1 = DivLineSize1;

	return 1;
}

