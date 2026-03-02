// @(h) DrawParts.cpp

// @(s) 
//		日付部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL BUILDERの
//		日付部品に関する関数群を集めたものである。
//

// 作成     1999.02.11 (清水剛)

#include "partscommoninclude.h"
#include "StructDate.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
// Y.Tsuji 95対応 >>

static SYSTEMTIME		stNow;
// [NSV3 Porting] for Planio 440
extern bool bTimeSet;
//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（日付表示）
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
	lstrcpy(ta.szFontName, pCapt->font.szFontName);
	ta.nFontPoint	= 	pCapt->font.nFontPoint;
	ta.wFontStyle	= 	pCapt->font.wFontStyle;
	ta.bFontColor	= 	pCapt->font.bFontColor;
	ta.bBackColor	= 	bColor;
	ta.nHPosition	=	pCapt->nCaptionAttrH;
	ta.nHOffset		=	pCapt->nCaptionOfstH;
	ta.nVPosition	=	pCapt->nCaptionAttrV;
	ta.nVOffset		=	pCapt->nCaptionOfstV;

// Y.Tsuji 95対応 >>
#ifdef _UNICODE
	sRet	= draw_caption_unicode(pAgsSys, box, &ta, szText);
#else
	sRet	= draw_caption(pAgsSys, box, &ta, szText);
#endif
// << Y.Tsuji 95対応

	return((BOOL)sRet);
}

//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（日付表示）
//
// 機能		:	日付表示
//
// 返り値	:	無し
//
// 機能説明	:	指定されているフォーマット番号のフォーマットで
//				日付表示を行う
//
/**
* 指定されているフォーマット番号のフォーマットで日付表示を行う \n
* @param		LPVOID pHandle \n
*				I:部品ハンドル \n
* @param		LPVOID pGenifa \n
*				I:AGSWINDOW_SYS構造体へのポインタ \n
* @param		_rect *pRect \n
*				I:部品のrectへのインタ \n
* @param		PPANEL_CAPTION3 pCaption \n
*				I:部品データへのポインタ \n
* @param		short nBkColor \n
*				I:背景色 \n
* @return		NONE \n
* @see			DrawParts()
* @note			2004-06-21 NSV7 リソース直書きをやめる \n
*/
void GenifaDrawDate(
	LPVOID			pHandle,
	LPVOID			pGenifa,
	_rect			*pRect,
	PPANEL_CAPTION3	pCaption,
	short nBkColor)
{
	ASSERT(pRect != NULL);
	
	AGSWINDOW_SYS	*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	_TCHAR			szTime[100*2] = { 0 };// Y.Tsuji 95対応
	BOOL			bret;
	_rect			r;
	PPANEL_DATE_RUN		pData;
#ifdef _LINUX
	TCHAR			szForm[100] = { 0 };
	int				nret;
#endif

	// 現在の日付を取得
	GetLocalTime( &stNow );
	pData = (PPANEL_DATE_RUN)IPSSGetMyData( pHandle );
//========================================================================================
// [NSV3 Porting] do not copy the updated date/time(by event on parts) for first time
// added as time updated by event on parts, is reflected after some time in case of NSV2
//========================================================================================
#ifndef _LINUX
	memcpy( &pData->stDisp, &stNow, sizeof( SYSTEMTIME ) );
#else /* _LINUX */
	if(!bTimeSet)
	memcpy( &pData->stDisp, &stNow, sizeof( SYSTEMTIME ) );
	bTimeSet = 0;		//reset flag
#endif /* _LINUX */
	// フォーマットを取得し日付文字列作成
// 日付・時間フォーマットの仕様変更に対応
	if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle)){
		IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stNow,
				   IPSSGetDateDispFormat(pHandle, pCaption->nFormatType),
				   szTime, 100 );
	}else{
		LoadString(IPSSGetInstanceRC(pHandle), IDS_DATE0 + pCaption->nFormatType, szForm, 100);
		IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stNow,
					   szForm,
				   szTime, 100 );
	}

	// 日付を描画
	memcpy( &r, pRect, sizeof(_rect) );
#ifdef _LINUX
	RECT rBox;
	short lang = IPSSGetCurrentLanguage(pHandle);
	PPANEL_DATE_RUN	pMem = (PPANEL_DATE_RUN)IPSSGetMyData(pHandle);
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
	IPSSDrawCaptionEx2( pHandle, NULL, agsGS, &rBox, (IPSS_CAPTION*)&pCaption2, szTime, &pMem->nFontNum[lang],nBkColor);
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

		if(nBkColor != -1)
			draw_rect(agsGS,&r,nBkColor,nBkColor,nBkColor,1,agsREP);
		IPSSDrawCaption( pHandle, NULL, agsGS, &rBox, (IPSS_CAPTION*)&pCaption2, szTime );
	} else {
		bret = DrawTextWithFont( agsGS, &r, pCaption, szTime, nBkColor);
	}
#endif
}
#if 0
//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（日付表示）
//
// 機能		:	日付のフリッカ表示
//
// 返り値	:	無し
//
// 機能説明	:	指定されているフォーマット番号のフォーマットで
//				日付のフリッカ表示を行う
//
void DrawBlinkDate(
	LPVOID			pGenifa,
	_rect			*pRect,
	PPANEL_DATE_RUN pData )
{
	ASSERT(pRect != NULL);

	AGSWINDOW_SYS	*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	PPANEL_CAPTION3	pCaption;
	_TCHAR			szTime[32*2];// Y.Tsuji 95対応
	_rect			r;

	// 現在の日付を取得
	GetLocalTime( &stNow );
	memcpy( &pData->stDisp, &stNow, sizeof( SYSTEMTIME ) );

	// フォーマットを取得し日付文字列作成
	pCaption = &pData->pCaption[pData->nLangNo];
	GetDateFormat( LOCALE_SYSTEM_DEFAULT, 0, &stNow,
				   szDateForm[pCaption->nFormatType],
				   szTime, 32 );

	// 日付を描画
	memcpy( &r, pRect, sizeof(_rect) );
	if ( pData->nBlink > 0 && pData->bBlinkOn == TRUE ){
		drawing_mode( agsGS, agsXOR );

	}
	else{
		drawing_mode( agsGS, agsREP );
	}

}
#endif
