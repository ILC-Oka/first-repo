// @(h) DrawParts.cpp
// @(s) 
//		時間部品の描画関数群
//		本ファイルはINTAPANELの
//		時間部品に関する関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "StructTime.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/* __NBR__ */
#ifdef _UNICODE
#define draw_caption draw_caption_unicode
#endif
/* __NBR__ */

void*	pGlobalhandle = NULL;	///<[NSV670]リソース取得用



static SYSTEMTIME stNow;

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
	_tcscpy(ta.szFontName, pCapt->font.szFontName);
	ta.nFontPoint	= 	pCapt->font.nFontPoint;
	ta.wFontStyle	= 	pCapt->font.wFontStyle;
	ta.bFontColor	= 	pCapt->font.bFontColor;
	ta.bBackColor	= 	bColor;
	ta.nHPosition	=	pCapt->nCaptionAttrH;
	ta.nHOffset		=	pCapt->nCaptionOfstH;
	ta.nVPosition	=	pCapt->nCaptionAttrV;
	ta.nVOffset		=	pCapt->nCaptionOfstV;

#ifdef	_LINUX /* 文字列表示時のクリップ対策 2000.03.11 */
	rect rClip;
	// 00.11.1 K.Konomi 1dotづつクリップエリアが広がってしまう
	set_rect( &rClip, pAgsSys->agsUser.cliprect.Xmin,  pAgsSys->agsUser.cliprect.Ymin,
					  pAgsSys->agsUser.cliprect.Xmax, pAgsSys->agsUser.cliprect.Ymax );
#endif

	sRet	= draw_caption(pAgsSys, box, &ta, szText);

#ifdef	_LINUX /* 文字列表示時のクリップ対策 2000.03.11 */
	clip_rect(pAgsSys, &rClip);
#endif  /*LINUX*/

	return((BOOL)sRet);
}

//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（時間表示）
//
// 機能		:	時間表示
//
// 返り値	:	無し
//
// 機能説明	:	指定されているフォーマット番号のフォーマットで
//				時間表示を行う
//
/**
* 指定されているフォーマット番号のフォーマットで時間表示を行う \n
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
* @see			DrawParts()
* @note			2004-06-21 NSV7 リソース直書きをやめる \n
* @todo 1.	2007.05.11 [NSV700] きれいなフォント対応 
*/
void GenifaDrawTime(
	LPVOID			pHandle,
	LPVOID			pGenifa,
	_rect			*pRect,
	PPANEL_CAPTION3	pCaption,
	short nBkColor)
{
	AGSWINDOW_SYS	*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	TCHAR			szTime[100*2] = { 0 };
	BOOL			bret;
	_rect			r;
#ifdef _LINUX
	TCHAR			szForm[100] = { 0 };
	int				nret;
#endif

	//部品ハンドルを保持
	pGlobalhandle = pHandle;
	// 現在の時間を取得
	GetLocalTime( &stNow );

	// 時間の文字列を作成
	if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){
		IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stNow,
				   IPSSGetTimeDispFormat(pHandle, pCaption->nFormatType),
				   szTime, 100 );
	}else{
		LoadString(IPSSGetInstanceRC(pHandle), IDS_TIME0 + pCaption->nFormatType, szForm, 100);
		IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stNow,
				   szForm,
				   szTime, 100 );
	}

	// 時間を描画
	memcpy( &r, pRect, sizeof(_rect) );
	short lang = IPSSGetCurrentLanguage(pHandle);
   	PPANEL_TIME_RUN	pMem = (PPANEL_TIME_RUN)IPSSGetMyData(pHandle);

/* XXX */
#ifdef _LINUX
	if ( 0 ){
#else
	if(pCaption->font.nFontPoint & 0x8000){
#endif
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
#ifndef _LINUX
		if(nBkColor != -1)
			draw_rect(agsGS,&r,nBkColor,nBkColor,nBkColor,1,agsREP);
#endif
		// todo 1. 7セグ表示の場合背景がグレーになるため
		IPSSDrawCaptionEx( pHandle, NULL, agsGS, &rBox, (IPSS_CAPTION*)&pCaption2, szTime, &pMem->nFontNum[lang], nBkColor );
	} else {
#ifdef _LINUX	// 00.10.5 K.Konomi 追加 fontのメモリリーク対策と高速化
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

		IPSSDrawCaptionEx2( pHandle, NULL, agsGS, &rBox, (IPSS_CAPTION*)&pCaption2, szTime, &pMem->nFontNum[lang],nBkColor);

#if DEBUGMASK & DEBUG0
		{		// memoryの空き容量を算出
			void *start,*buffer;
			u_int32 size_a,min_alloc,num_segs,tot_mem,free_mem;	size_a = 0;
			_os_get_blkmap(start,buffer,size_a,&min_alloc,&num_segs,&tot_mem,&free_mem);
			printf("   *****Time after free_size[%d]\n", free_mem);
		}
#endif /* DEBUGMASK & DEBUG0 */

#else
		bret = DrawTextWithFont( agsGS, &r, pCaption, szTime, nBkColor);
#endif
	}
	if( agsGS != NULL ){
		//printf("AGSWINDOW FLUSH\n");
		Display* disp = agsGS->windev.get();
		//XFlush( disp );
	}
}
#if 0
//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（時間表示）
//
// 機能		:	時間のフリッカ表示
//
// 返り値	:	無し
//
// 機能説明	:	指定されているフォーマット番号のフォーマットで
//				時間のフリッカ表示を行う
//
void DrawBlinkTime(
	LPVOID			pGenifa,
	_rect			*pRect,
	PPANEL_TIME_RUN pData )
{
	AGSWINDOW_SYS	*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	PPANEL_CAPTION3	pCaption;
	_TCHAR			szTime[32*2];
	BOOL			bret;
	_rect			r;
#ifdef _LINUX
	TCHAR			szForm[32];
	int				nret;
#endif

	// フォーマットを取得し時間文字列作成
	pCaption = &pData->pCaption[pData->nLangNo];
#ifdef _LINUX
	nret = LoadString( (HINSTANCE)IPSSGetDefaultResourceInstance( pGlobalhandle ), IDS_TIME0 + pCaption->nFormatType, szForm, 30 );
	if ( nret == 0 ) {
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)szTimeForm[pCaption->nFormatType], 
					   		 32, szForm, sizeof(szForm) );
	}
	GetTimeFormat( LOCALE_SYSTEM_DEFAULT, 0, &stNow,
				   szForm, szTime, 32 );
#else /* LINUX */
	GetTimeFormat( LOCALE_SYSTEM_DEFAULT, 0, &stNow,
				   szTimeForm[pCaption->nFormatType],
				   szTime, 32 );
#endif /* LINUX */

	// 時間を描画
	memcpy( &r, pRect, sizeof(_rect) );
	if ( pData->nBlink > 0 && pData->bBlinkOn == TRUE ){
		drawing_mode( agsGS, agsXOR );

	}
	else{
		drawing_mode( agsGS, agsREP );
	}

	bret = DrawTextWithFont( agsGS, &r, pCaption, szTime, -1);

}
#endif
