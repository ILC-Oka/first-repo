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

		IPSSDrawCaption( pHandle, agsGS->hGenifaWnd, agsGS, &rBox, (IPSS_CAPTION*)&pCaption2, szTime );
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
long DrawTrendTime(
	void				*pHandle,
	void				*lParam,
	AGSWINDOW_SYS		*agsGS,
	PARTS_STRUCT_RUN	*pMem,
	RECT				*prBox,
	long				lDispTime )
{
	RECT			rBox;
	PANEL_CAPTION3	Cap;
	PANEL_CAPTION3	Capw;
	IPSS_CAPTION	ipssCap;
	IPSS_CAPTION	pCaption2;
	unsigned short	nCurLang;
	double			nWidth;
	double			nHeight;
	int				DivLineSize0;
	int				DivLineSize1;
	int				TimeAreaWidth;
	int				TimeAreaHeight;
	int				TimeWidth;
	int				TimeHeight;
	int				i;
	time_t			tmOld;			/* 最古データ日時         */
	time_t			tmRange[2];		/* 表示最古[0]と表示最新[1] */
	BOOL			bTimeDrawFlag=FALSE;
	_rect			rTimeArea;
	WORD			TimeFormat;
	WORD			DateFormat;
	TCHAR			szBuf[100];
	RECT			rTime;
	short			nMainColor = 0; // todo 2.


	/* パラメータチェック */
	if( (pHandle==NULL) || (lParam==NULL) || (agsGS==NULL) ||
		(pMem==NULL) ||	(prBox==NULL) ){
		return( 0 );
	}

	/* 初期設定 */
	rBox       = *prBox;
	nWidth     = pMem->nWidth;
	nHeight    = pMem->nHeight;
	tmOld      = pMem->tmDataOld;
	tmRange[0] = pMem->tmDispOld;
	tmRange[1] = pMem->tmDispNew;

	/* 日時表示用文字属性の設定 */
	nCurLang=IPSSGetCurrentLanguage(pHandle);
	TimeFormat=pMem->pTimeFormat[nCurLang];
	DateFormat=pMem->pDateFormat[nCurLang];
	Cap.nCaptionAttrH = pMem->pCaption[nCurLang].nCaptionAttrH;
	Cap.nCaptionOfstH = pMem->pCaption[nCurLang].nCaptionOfstH;
	Cap.nCaptionAttrV = pMem->pCaption[nCurLang].nCaptionAttrV;
	Cap.nCaptionOfstV = pMem->pCaption[nCurLang].nCaptionOfstV;
	Cap.font.wFontStyle = pMem->pCaption[nCurLang].font.wFontStyle;
	Cap.font.nFontPoint = pMem->pCaption[nCurLang].font.nFontPoint;
	Cap.font.bFontColor = pMem->pCaption[nCurLang].font.bFontColor;
	_tcscpy((TCHAR*)Cap.font.szFontName,pMem->pCaption[nCurLang].font.szFontName);

	pCaption2.nCaptionAttrH = Cap.nCaptionAttrH;	//  銘板の位置 横 
    pCaption2.nCaptionOfstH = Cap.nCaptionOfstH;	//  銘板の位置 横オフセット 
    pCaption2.xxx = Cap.xxx;                        //  予約(0固定)
    pCaption2.nCaptionAttrV = Cap.nCaptionAttrV;	//  銘板の位置 縦 
    pCaption2.nCaptionOfstV = Cap.nCaptionOfstV;	//  銘板の位置 縦オフセット 
    pCaption2.yyy = Cap.yyy;                        //  予約(0固定)
    memcpy( &pCaption2.font,&Cap.font,sizeof(PANEL_FONT));                            //  フォント情報 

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

	/* 日付時間表示する領域の高さを算出 */
	// todo 2.
	TCHAR szString[10] = { 0 };	// 日付時間表示なので幅の大きい'8'を渡して幅を取得する。
	szString[0] = '8';
	TimeAreaHeight = IPSSGetFontHeight( pHandle, &pCaption2, szString );
	// 00.10.5 K.Konomi 時刻の上側が欠ける事が有るので補正
	TimeAreaHeight += 2;
	if(pMem->nShowTime || pMem->nShowDate){
		if(TimeAreaHeight*(pMem->nShowTime+pMem->nShowDate)>rBox.bottom-rBox.top){
			TimeAreaHeight=(rBox.bottom-rBox.top)/(pMem->nShowTime+pMem->nShowDate)-1;
		}
	}

	/* 日付時間表示する領域の幅を算出 */
	if((pMem->nShowTime || pMem->nShowDate) && pMem->lggrad[0].nValid){
		/* 日付時間の横幅を計算する*/
		HFONT hFont, hOldFont;
		LOGFONT lf;
		RECT rTime,rDate;
		IPSS_FONT fTemp;
		SYSTEMTIME stTime;
		HINSTANCE hInst = IPSSGetInstanceRC(pHandle);
		_TCHAR szForm[100],szBuf[100];

		/* 現在時刻を取得して擬似的に日付・時間の文字列を取得して必要なサイズを求める */
		GetLocalTime( &stTime );
		memcpy( &fTemp,&Cap.font,sizeof(IPSS_FONT));

		if(Cap.font.nFontPoint & 0x8000){			// 00.11.16 K.Konomi ラスター対応
			BYTE temp[2] = {0};
			char cTemp[256+1] = {0};
			int	nlen = 0;
			memcpy(temp, &Cap.font.nFontPoint, 2 );
			
#ifdef CPU_BIGEND
				IPSSChgEndian16( (short *)&temp );
#endif /* CPU_BIGEND */
			// todo 2. 2007.07.13 ライブラリから幅を取得する。
			lf.lfWidth = IPSSGetFontWidth( pHandle, &pCaption2, szString );
			
				/* 日付のサイズ算出 */
			if(pMem->nShowDate){
				LoadString( hInst, IDS_DATE0+DateFormat,szForm, 100 );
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
			nlen = IPSSGetStringWidth( pHandle, &pCaption2, szBuf );
			nlen += (int)strlen( cTemp );	// 既存の補正処理

			rDate.left = rDate.top = 0;
			rDate.right  = nlen;
			rDate.bottom = 16;			/* 最終的には設定された高さを設定 */

			if(pMem->nShowTime){
				/* NSV6 ｵﾌｾｯﾄ表示対応 */
				if( TimeFormat == 10 || TimeFormat == 11 ){
					///一番長い文字列を取得
					TCHAR szWk[10 + 1];	///最長文字列"86400000ms"
					short nMax = -1;
					short nLen;
					for( i = 0; i <= pMem->lggrad[0].wDivision ; i++ ){
						nLen = GetSecFormat( pHandle, pMem, TimeFormat, lDispTime, tmOld, tmRange[0], pMem->lggrad[0].wDivision, i, szWk );
						if( nMax < nLen ){
							_tcscpy( szBuf, szWk );
							nMax = nLen;
						}
					}
					if( nMax == -1 ){
						_stprintf( szBuf, ("") );
					}
				}else{
					LoadString( hInst, IDS_TIME0+TimeFormat,szForm, 100 );
					if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){
						IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetTimeDispFormat(pHandle, TimeFormat), szBuf, 100 );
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
			nlen = IPSSGetStringWidth( pHandle, &pCaption2, szBuf );
			nlen += (int)strlen( cTemp );	// 既存の補正処理

			rTime.left = rTime.top = 0;
			rTime.right  = nlen;
			rTime.bottom = 16;			/* 最終的には設定された高さを設定 */

		} else {
#ifndef	_LINUX
			HDC hDC = GetDC( ((IPPI_DRAW_PARTS*)lParam)->hWnd );
			UINT	uFormat;
			lf.lfHeight = TimeAreaHeight;	// 00.11.16 K.Konomi True type font
			lf.lfWidth = TimeAreaHeight/2;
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
				LoadString( hInst, IDS_DATE0+DateFormat,szForm, 100 );

				if( IPSSGetVersionInfo( pHandle ) == 0x110 && IPSSGetRcLang(pHandle) == 1){
					IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetDateDispFormat(pHandle, DateFormat), szBuf, 100 );
				}else{
					IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szForm, szBuf, 100 );
				}
			} else {
				szBuf[0]=0;
			}
			DrawText( hDC, szBuf, -1, &rDate, uFormat );
			if(pMem->nShowTime){
				LoadString( hInst, IDS_TIME0+TimeFormat,szForm, 100 );
// 日付・時間フォーマットの仕様変更に対応
				if( IPSSGetVersionInfo( pHandle ) == 0x110 && IPSSGetRcLang(pHandle) == 1){
					IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetTimeDispFormat(pHandle, TimeFormat), szBuf, 100 );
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
#endif /* _LINUX */
		}
		if(rDate.right-rDate.left > rTime.right-rTime.left){
			TimeAreaWidth = rDate.right-rDate.left;
		}else{
			TimeAreaWidth = rTime.right-rTime.left;
		}

		if(pMem->nDirection==0 || pMem->nDirection==1){		/* 上下 */
			rBox.left+=TimeAreaWidth;			
		}else{												/* 左上 */
			rBox.bottom-=TimeAreaHeight*(pMem->nShowTime+pMem->nShowDate);
		}
		/* 文字列幅,高さを保持 */
		TimeWidth = TimeAreaWidth;
		TimeHeight = TimeAreaHeight;
	}

	/* 時間軸表示長と分割数から表示する時間のオフセット値を算出する */
	long nTimeOffset =(long) ( lDispTime/pMem->lggrad[0].wDivision );

	/* 目盛りと補助目盛りの分割数から各目盛り間の長さを求める */
	if(pMem->nDirection==0 || pMem->nDirection==1){
		if(pMem->lggrad[0].wWidth>(rBox.right-rBox.left))
			DivLineSize0=(rBox.right-rBox.left)*pMem->lggrad[0].nValid;
		else
			DivLineSize0=pMem->lggrad[0].wWidth*pMem->lggrad[0].nValid;
		if(pMem->lggrad[1].wWidth>(rBox.bottom-rBox.top))
			DivLineSize1=rBox.bottom-rBox.top*pMem->lggrad[1].nValid;
		else
			DivLineSize1=pMem->lggrad[1].wWidth*pMem->lggrad[1].nValid;
		if( !DivLineSize0 )  DivLineSize0=1;	// todo 1. NSV6:枠線に重ならないようにする
		if( !DivLineSize1 )  DivLineSize1=1;	// todo 1. NSV6:枠線に重ならないようにする
		rBox.left += DivLineSize0;
		if(pMem->nDirection==0){		// 下から上
			rBox.bottom -= DivLineSize1;
		} else{							// 上から下
			rBox.top += DivLineSize1;
		}
		if(rBox.left>rBox.right) rBox.left=rBox.right;
		if(rBox.bottom<rBox.top) rBox.bottom=rBox.top;
		nHeight = (double)(rBox.bottom - rBox.top)/(double)pMem->lggrad[0].wDivision;
		nWidth = (double)((rBox.right - rBox.left)/pMem->lggrad[1].wDivision);
		pMem->nAuxHeight =nHeight/pMem->lggrad[0].wAuxDivision;
		pMem->nAuxWidth = nWidth/pMem->lggrad[1].wAuxDivision;
	}else if(pMem->nDirection==2 || pMem->nDirection==3){
		if(pMem->lggrad[0].wWidth>(rBox.bottom-rBox.top))
			DivLineSize0=rBox.bottom-rBox.top*pMem->lggrad[0].nValid;
		else
			DivLineSize0=pMem->lggrad[0].wWidth*pMem->lggrad[0].nValid;
		if(pMem->lggrad[1].wWidth>(rBox.right-rBox.left))
			DivLineSize1=rBox.right-rBox.left*pMem->lggrad[1].nValid;
		else
			DivLineSize1=pMem->lggrad[1].wWidth*pMem->lggrad[1].nValid;
		if( !DivLineSize0 )  DivLineSize0=1;	// todo 1. NSV6:枠線に重ならないようにする
		if( !DivLineSize1 )  DivLineSize1=1;	// todo 1. NSV6:枠線に重ならないようにする
		if(pMem->nDirection==2){		// 左から右
			rBox.left += DivLineSize1;	// メモリサイズ分右へ
		} else {						// 右から左
			rBox.right -= DivLineSize1;
		}
		rBox.bottom -= DivLineSize0;
		if(rBox.left>rBox.right) rBox.left=rBox.right;
		if(rBox.bottom<rBox.top) rBox.bottom=rBox.top;
		nHeight = (double)((rBox.bottom - rBox.top)/pMem->lggrad[1].wDivision);
		nWidth = (double)(rBox.right - rBox.left)/(double)pMem->lggrad[0].wDivision;
		pMem->nAuxHeight =nHeight/pMem->lggrad[1].wAuxDivision;
		pMem->nAuxWidth = nWidth/pMem->lggrad[0].wAuxDivision;
	}

	/* 時間軸目盛り有りで日付又は時間の表示設定があれば表示を行う ========= */
	/* 先頭の日時は表示最古の時間情報とし、以降の日時は目盛り毎に表示する */
	/* NSV6:CSVデータのみの場合は日時表示しない */
// 2004-04-06	Ver6　読み出したCSVのみ表示対応
//	if( pMem->DlogCsv.nDataRead != CSV_MODE_NOTIME ){
		if((pMem->nShowTime || pMem->nShowDate) && pMem->lggrad[0].nValid){
			double dOffsetwk=(double)lDispTime / (double)pMem->lggrad[0].wDivision;/*2003.03.13*/
			time_t tm = tmRange[0];
			for( i = 0; i <= pMem->lggrad[0].wDivision ; i++,tm+=nTimeOffset ){
				/* 時間軸ｽｹｰﾙが時間軸分割数より小さい場合の対策 2003.03.13 */
				if( (nTimeOffset==0) && (tmOld !=pMem->tmPaused) ){
					tm = tmRange[0] + (long)((double)i*dOffsetwk);
				}
				if(tm > tmRange[1]) break;

// 2004-06-30	未来時刻を表示しないようにする
//				if(pMem->pOption->nEndScroll == 1){
//					if(tm >= tmRange[1] - lDispTime / 2) break;
//				}

				memcpy(&Capw,&Cap,sizeof(Cap));
				switch (pMem->nDirection){
				case 0:		/* 下から上 */
					rTimeArea.Xmax=(short)rBox.left-DivLineSize0;
					rTimeArea.Xmin=(short)(rBox.left-DivLineSize0-TimeAreaWidth);
					if(pMem->nShowTime && pMem->nShowDate){
						rTimeArea.Ymax=(short)(rBox.bottom-nHeight*i);
						if(rTimeArea.Ymax+TimeAreaHeight>rBox.bottom+DivLineSize1)
							rTimeArea.Ymax = (short)(rBox.bottom+DivLineSize1-TimeAreaHeight);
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
						}else if( i == pMem->lggrad[0].wDivision ){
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
								continue;
							}
						}
						/* 位置補正してもはみ出す場合は小さくする */
						if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
						if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

						Cap.nFormatType=DateFormat;
						GenifaDrawDate(pHandle,agsGS,&rTimeArea,&Cap,tm);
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
						}else if( i == pMem->lggrad[0].wDivision ){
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
								continue;
							}
						}
						/* 位置補正してもはみ出す場合は小さくする */
						if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
						if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

						Cap.nFormatType=TimeFormat;
						GenifaDrawTime(pHandle,agsGS,&rTimeArea,&Cap,tm);
					}else if( pMem->nShowTime && ! pMem->nShowDate){
						rTimeArea.Ymin=(short)(rBox.bottom-nHeight*(i)-TimeAreaHeight/2-1);
						if(rTimeArea.Ymin<rBox.top) rTimeArea.Ymin= (short)rBox.top;
						rTimeArea.Ymax=(short)(rBox.bottom-nHeight*(i)+TimeAreaHeight/2+1);
						if(rTimeArea.Ymax>rBox.bottom+DivLineSize1) rTimeArea.Ymax=(short)rBox.bottom+DivLineSize1;
						/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
						if( i == 0 ){
							rTimeArea.Ymin = ( short )rBox.bottom - TimeAreaHeight;
							rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
						}else if( i == pMem->lggrad[0].wDivision ){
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
								continue;
							}
						}
						/* 位置補正してもはみ出す場合は小さくする */
						if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
						if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

						if( TimeFormat == 10 || TimeFormat == 11 ){
							GetSecFormat( pHandle, pMem, TimeFormat, lDispTime, pMem->tmDataOld, tmRange[0], pMem->lggrad[0].wDivision, i, szBuf );
							SetRect( &rTime, rTimeArea.Xmin, rTimeArea.Ymin, rTimeArea.Xmax, rTimeArea.Ymax );
							PanelCaption3ToIpssCaption( &Cap, &ipssCap );

#ifdef _LINUX
							IPSSDrawCaptionEx( pHandle, NULL, agsGS, &rTime, (IPSS_CAPTION*)&ipssCap, szBuf, &pMem->nFontNum[nCurLang], nMainColor );
#else
							IPSSDrawCaption( pHandle, agsGS->hGenifaWnd, agsGS, &rTime, (IPSS_CAPTION*)&ipssCap, szBuf );
#endif
						}else{
							Cap.nFormatType=TimeFormat;
							GenifaDrawTime(pHandle,agsGS,&rTimeArea,&Cap,tm);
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
						}else if( i == pMem->lggrad[0].wDivision ){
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
								continue;
							}
						}

						/* 位置補正してもはみ出す場合は小さくする */
						if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
						if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

						Cap.nFormatType=DateFormat;
						GenifaDrawDate(pHandle,agsGS,&rTimeArea,&Cap,tm);
					}
					break;
				case 1:		/* 上から下 */
					rTimeArea.Xmax=(short)rBox.left-DivLineSize0;
					rTimeArea.Xmin=(short)(rBox.left-DivLineSize0-TimeAreaWidth);
					bTimeDrawFlag=TRUE;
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
						}else if( i == pMem->lggrad[0].wDivision ) {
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
								continue;
							}
						}
						/* 位置補正してもはみ出す場合は小さくする */
						if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
						if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

						Cap.nFormatType=DateFormat;
						GenifaDrawDate(pHandle,agsGS,&rTimeArea,&Cap,tm);
						rTimeArea.Ymin=rTimeArea.Ymax;
						rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
						if(rTimeArea.Ymax>rBox.bottom) rTimeArea.Ymax=(short)rBox.bottom;

						/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
						if( i == 0 ){
								rTimeArea.Ymin = ( short )rBox.top + TimeAreaHeight;
							rTimeArea.Ymax= rTimeArea.Ymin + TimeAreaHeight;
						}else if( i == pMem->lggrad[0].wDivision ){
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
								continue;
							}
						}
						/* 位置補正してもはみ出す場合は小さくする */
						if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
						if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

						Cap.nFormatType=TimeFormat;
						GenifaDrawTime(pHandle,agsGS,&rTimeArea,&Cap,tm);
					}else if( pMem->nShowTime && ! pMem->nShowDate){
						rTimeArea.Ymin=(short)(rBox.top+nHeight*(i)-TimeAreaHeight/2-1);
						if(rTimeArea.Ymin<rBox.top-DivLineSize1) rTimeArea.Ymin=(short)rBox.top-DivLineSize1;
						rTimeArea.Ymax=(short)(rBox.top+nHeight*(i)+TimeAreaHeight/2+1);
						if(rTimeArea.Ymax>rBox.bottom) rTimeArea.Ymax=(short)rBox.bottom;

						/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
						if( i == 0 ){
							rTimeArea.Ymin = ( short )rBox.top;
							rTimeArea.Ymax = rTimeArea.Ymin + TimeAreaHeight;
						}else if( i == pMem->lggrad[0].wDivision ){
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
								continue;
							}
						}
						/* 位置補正してもはみ出す場合は小さくする */
						if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
						if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

						if( TimeFormat == 10 || TimeFormat == 11 ){
							GetSecFormat( pHandle, pMem, TimeFormat, lDispTime, pMem->tmDataOld, tmRange[0], pMem->lggrad[0].wDivision, i, szBuf );
							SetRect( &rTime, rTimeArea.Xmin, rTimeArea.Ymin, rTimeArea.Xmax, rTimeArea.Ymax );
							PanelCaption3ToIpssCaption( &Cap, &ipssCap );
#ifdef _LINUX
							IPSSDrawCaptionEx( pHandle, NULL, agsGS, &rTime, (IPSS_CAPTION*)&ipssCap, szBuf, &pMem->nFontNum[nCurLang], nMainColor );
#else
							IPSSDrawCaption( pHandle, agsGS->hGenifaWnd, agsGS, &rTime, (IPSS_CAPTION*)&ipssCap, szBuf );
#endif
						}else{
							Cap.nFormatType=TimeFormat;
							GenifaDrawTime(pHandle,agsGS,&rTimeArea,&Cap,tm);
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
						}else if( i == pMem->lggrad[0].wDivision ){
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
								continue;
							}
						}
						/* 位置補正してもはみ出す場合は小さくする */
						if( rTimeArea.Ymin < ( short )rBox.top    ){ rTimeArea.Ymin = ( short )rBox.top; }
						if( rTimeArea.Ymax > ( short )rBox.bottom ){ rTimeArea.Ymax = ( short )rBox.bottom; }

						Cap.nFormatType=DateFormat;
						GenifaDrawDate(pHandle,agsGS,&rTimeArea,&Cap,tm);
					}
					break;
				case 2:		/* 左から右 */
					TimeAreaWidth=(short)nWidth;
					rTimeArea.Xmin=(short)(rBox.left+nWidth*(i)-TimeAreaWidth/2);
					if(rTimeArea.Xmin<rBox.left-DivLineSize1){
						rTimeArea.Xmin=(short)rBox.left-DivLineSize1;
						Capw.nCaptionAttrH = CAPTION_ATTR_LEFT;		/* 左詰 */
					}
					rTimeArea.Xmax=rTimeArea.Xmin+TimeAreaWidth;
					if(rTimeArea.Xmax>rBox.right){
						rTimeArea.Xmax=(short)rBox.right;
						rTimeArea.Xmin = rTimeArea.Xmax-TimeAreaWidth;
						if(rTimeArea.Xmin < rBox.left-DivLineSize1)
							rTimeArea.Xmin=(short)rBox.left-DivLineSize1;
						Capw.nCaptionAttrH = CAPTION_ATTR_RIGHT;		/* 右詰 */
					}
					bTimeDrawFlag=TRUE;

					/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
					if( i == 0 ){
						rTimeArea.Xmin = ( short )rBox.left;
						rTimeArea.Xmax = rTimeArea.Xmin + TimeWidth;
					}else if( i == pMem->lggrad[0].wDivision ){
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
								continue;
						}
					}
					/* 位置補正してもはみ出す場合は小さくする */
					if( rTimeArea.Xmin < ( short )rBox.left		){ rTimeArea.Xmin = ( short )rBox.left; }
					if( rTimeArea.Xmax > ( short )rBox.right	){ rTimeArea.Xmax = ( short )rBox.right; }

					if(pMem->nShowTime && pMem->nShowDate){
						rTimeArea.Ymin=(short)(rBox.bottom+DivLineSize0);
						rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
						Capw.nFormatType=DateFormat;
						GenifaDrawDate(pHandle,agsGS,&rTimeArea,&Capw,tm);
						rTimeArea.Ymin=rTimeArea.Ymax;
						rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
						Capw.nFormatType=TimeFormat;
						GenifaDrawTime(pHandle,agsGS,&rTimeArea,&Capw,tm);
					}else if( pMem->nShowTime && ! pMem->nShowDate){
						rTimeArea.Ymin=(short)(rBox.bottom+DivLineSize0);
						rTimeArea.Ymax=(short)(rBox.bottom+DivLineSize0+TimeAreaHeight);
						
						if( TimeFormat == 10 || TimeFormat == 11 ){
							GetSecFormat( pHandle, pMem, TimeFormat, lDispTime, pMem->tmDataOld, tmRange[0], pMem->lggrad[0].wDivision, i, szBuf );
							SetRect( &rTime, rTimeArea.Xmin, rTimeArea.Ymin, rTimeArea.Xmax, rTimeArea.Ymax );
							PanelCaption3ToIpssCaption( &Capw, &ipssCap );
#ifdef _LINUX
							IPSSDrawCaptionEx( pHandle, NULL, agsGS, &rTime, (IPSS_CAPTION*)&ipssCap, szBuf, &pMem->nFontNum[nCurLang], nMainColor );
#else
							IPSSDrawCaption( pHandle, agsGS->hGenifaWnd, agsGS, &rTime, (IPSS_CAPTION*)&ipssCap, szBuf );
#endif
						}else{
							Capw.nFormatType=TimeFormat;
							GenifaDrawTime(pHandle,agsGS,&rTimeArea,&Capw,tm);
						}
					}else{
						rTimeArea.Ymin=(short)rBox.bottom+DivLineSize0;
						rTimeArea.Ymax=(short)(rBox.bottom+DivLineSize0+TimeAreaHeight);
						Capw.nFormatType=DateFormat;
						GenifaDrawDate(pHandle,agsGS,&rTimeArea,&Capw,tm);
					}
					break;
				case 3:		/* 右から左 */
					TimeAreaWidth=(short)nWidth;
					rTimeArea.Xmin=(short)(rBox.right-nWidth*(i)-TimeAreaWidth/2);
					if(rTimeArea.Xmin<rBox.left){
						rTimeArea.Xmin=(short)rBox.left;
						Capw.nCaptionAttrH = CAPTION_ATTR_LEFT;		/* 左詰 */
					}
					rTimeArea.Xmax=rTimeArea.Xmin+TimeAreaWidth;
					if(rTimeArea.Xmax>rBox.right+DivLineSize1){
						rTimeArea.Xmax=(short)rBox.right+DivLineSize1;
						rTimeArea.Xmin = rTimeArea.Xmax-TimeAreaWidth;
						if(rTimeArea.Xmin < rBox.left)
							rTimeArea.Xmin=(short)rBox.left;
						Capw.nCaptionAttrH = CAPTION_ATTR_RIGHT;		/* 右詰 */
					}
					bTimeDrawFlag=TRUE;

					/* 先頭と末尾以外のデータは先頭・末尾にかからないように補正する */
					if( i == 0 ){
						rTimeArea.Xmin = ( short )rBox.right - TimeWidth;
						rTimeArea.Xmax = rTimeArea.Xmin + TimeWidth;
					}else if( i == pMem->lggrad[0].wDivision ){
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
								continue;
						}
					}
					/* 位置補正してもはみ出す場合は小さくする */
					if( rTimeArea.Xmin < ( short )rBox.left		){ rTimeArea.Xmin = ( short )rBox.left; }
					if( rTimeArea.Xmax > ( short )rBox.right	){ rTimeArea.Xmax = ( short )rBox.right; }

					// 2000/7/27 B-1564 両端の日付／時間の表示が重なる kawamura ↑
					if(pMem->nShowTime && pMem->nShowDate){
						rTimeArea.Ymin=(short)rBox.bottom+DivLineSize0;
						rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
						Capw.nFormatType=DateFormat;
						GenifaDrawDate(pHandle,agsGS,&rTimeArea,&Capw,tm);
						rTimeArea.Ymin=rTimeArea.Ymax;
						rTimeArea.Ymax=rTimeArea.Ymin+TimeAreaHeight;
						Capw.nFormatType=TimeFormat;
						GenifaDrawTime(pHandle,agsGS,&rTimeArea,&Capw,tm);
					}else if( pMem->nShowTime && ! pMem->nShowDate){
						rTimeArea.Ymax=(short)(rBox.bottom+DivLineSize0+TimeAreaHeight);
						rTimeArea.Ymin=(short)rBox.bottom+DivLineSize0;
						
						if( TimeFormat == 10 || TimeFormat == 11 ){
							GetSecFormat( pHandle, pMem, TimeFormat, lDispTime, pMem->tmDataOld, tmRange[0], pMem->lggrad[0].wDivision, i, szBuf );
							SetRect( &rTime, rTimeArea.Xmin, rTimeArea.Ymin, rTimeArea.Xmax, rTimeArea.Ymax );
							PanelCaption3ToIpssCaption( &Capw, &ipssCap );
#ifdef _LINUX
							IPSSDrawCaptionEx( pHandle, NULL, agsGS, &rTime, (IPSS_CAPTION*)&ipssCap, szBuf, &pMem->nFontNum[nCurLang], nMainColor );
#else
							IPSSDrawCaption( pHandle, agsGS->hGenifaWnd, agsGS, &rTime, (IPSS_CAPTION*)&ipssCap, szBuf );
#endif
						}else{
							Capw.nFormatType=TimeFormat;
							GenifaDrawTime(pHandle,agsGS,&rTimeArea,&Capw,tm);
						}
					}else{
						rTimeArea.Ymax=(short)(rBox.bottom+DivLineSize0+TimeAreaHeight);
						rTimeArea.Ymin=(short)rBox.bottom+DivLineSize0;
						Capw.nFormatType=DateFormat;
						GenifaDrawDate(pHandle,agsGS,&rTimeArea,&Capw,tm);
					}
					break;
				}
			}
		}
// 2004-04-06	Ver6　読み出したCSVのみ表示対応
//	}

	*prBox             = rBox;
	pMem->nWidth       = nWidth;
	pMem->nHeight      = nHeight;
	pMem->DivLineSize0 = DivLineSize0;
	pMem->DivLineSize1 = DivLineSize1;

	return 1;
}

