// ============================================================================
// @(h) OmListExR.cpp		NS_Ver6.X	( 2005.12.06 zzl )

// ============================================================================
// @(s) リスト部品(ラン)処理共通関数群
//  

// ============================================================================
/**
 * @file OmListExR.cpp
 *  リスト部品(ラン)処理共通関数群
 *
*/

// ============================================================================
// @(h) OmListExR.cpp
// @(h) OmListExR.cpp Ver1.1 (Agiliad [NSV3 Porting])

#include "partscommoninclude.h" // [NSV3 Porting]
#include "DATAEXT.H"
#include "VLA_WIN.h"
#include "ListStruct.h"
#include "gservice.h"

static int PartsListEvent(
			void* pHandle,	//(i)部品ハンドル
			WORD *wLine)
{
	short nEdgeSize;
	rect rInside,rLine;
	WORD wX,wY;
	RECT rBounds,rectFrame;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	point pt;
	short lang,nLines,i,nLineHeight;
	IPSS_CAPTION pCaption;

	ASSERT(wLine != NULL);

	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSGetMousePosition( pHandle,&wX,&wY);
	
	pt.X = wX;
	pt.Y = wY;

	nEdgeSize = (pMem->nFrameSize + pMem->nEdge) + pMem->nEdge;
	rInside.Xmin = rBounds.left + rectFrame.left + nEdgeSize;
	rInside.Ymin = rBounds.top + rectFrame.top + nEdgeSize;
	rInside.Xmax = rBounds.right + rectFrame.left - nEdgeSize;
	rInside.Ymax = rBounds.bottom + rectFrame.top - nEdgeSize;

	lang = IPSSGetCurrentLanguage( pHandle );
	memcpy( &pCaption.font, &pMem->pCaption[lang].font, sizeof(IPSS_FONT));
	// 2007.05.09 空白を渡してサイズを取得
	TCHAR szString[10] = { 0x20 };
	nLineHeight = ( short )( IPSSGetFontHeight( pHandle, &pCaption, szString ) * 1.2 );
	nLines = (rInside.Ymax - rInside.Ymin)/nLineHeight;
	*wLine = max(nLines,pMem->nListDispLines);	// 00.12.5 K.Konomi 最下行が押せないときがある
	nLines = *wLine;

	if( pMem->nDispScroll ){
		rect rBar,rBox;
		rBar.Xmin = rInside.Xmax - pMem->nBarWidth;
		rBar.Xmax = rInside.Xmax;
		rBar.Ymin = rInside.Ymin;
		rBar.Ymax = rInside.Ymax;
		if( pMem->nOneLineScroll && pMem->nMultiLineScroll ){
			GetButtonRect( pHandle, rBox, rBar, UPARROW );
			if( point_in_rect(&pt, &rBox) )
				return 1;
			GetButtonRect( pHandle, rBox, rBar, DOWNARROW );
			if( point_in_rect(&pt, &rBox) )
				return 2;
			GetButtonRect( pHandle, rBox, rBar, DOUBLEUPARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return 5;
			}
			GetButtonRect( pHandle, rBox, rBar, DOUBLEDOWNARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return 6;
			}
		}else if( pMem->nOneLineScroll ){
			GetButtonRect( pHandle, rBox, rBar, UPARROW );
			if( point_in_rect(&pt, &rBox) )
				return 1;
			GetButtonRect( pHandle, rBox, rBar, DOWNARROW );
			if( point_in_rect(&pt, &rBox) )
				return 2;
		}else if( pMem->nMultiLineScroll ){ 
			GetButtonRect( pHandle, rBox, rBar, DOUBLEUPARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return 5;
			}
			GetButtonRect( pHandle, rBox, rBar, DOUBLEDOWNARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return 6;
			}
		}
	}

	if( point_in_rect(&pt, &rInside) ){
		for( i = 0; i < nLines; i++ ){
			rLine.Xmin = rInside.Xmin;
			rLine.Xmax = rInside.Xmax - pMem->nBarWidth*pMem->nDispScroll;
			rLine.Ymin = rInside.Ymin + i * nLineHeight;
			rLine.Ymax = rInside.Ymin + (i + 1) * nLineHeight - 1;
			if( point_in_rect(&pt, &rLine) ){
				*wLine = i;
				return 3;
			}
		}
	}
	return 4;
}

/**
 * OmListExOnEventの説明\n
 * リスト部品　ON_EVENT処理
 *
 * @param void *pHandle		I: 部品ハンドル
 *
 * @return short 0:処理／1:無処理
 *
 * @see 
 * @note 2005.12.06 [NSV6.x] キーボーダ機能対応
 */
#ifndef _LINUX
extern "C" __declspec(dllexport) short OmListExOnEvent( void* pHandle )
#else /*!_LINUX*/
short OmListExOnEvent( void* pHandle )
#endif /*!_LINUX*/
{
	int iEvent = 0;
	WORD wLine = 0;
	short sTemp = 0;
	// コマンドボタンのデータを取得する
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);

	if (pMem == NULL) {
		return 1;
	}

	iEvent = PartsListEvent( pHandle, &wLine );
	if ( iEvent == 3 ) {   
	   IPSSIsNumrData(&pMem->numrTop, &sTemp);	
	   sTemp += wLine;
	   // 指定されたアドレスを書き込む
	   VLA_EvntWrite(SMEM_OM_TR, OMK_TR_985, 1, (short *)&sTemp);	
	   // ページを更新する
	   IPSSDispAllPage(pHandle, 1, NULL);
	}

	return 1;
}

