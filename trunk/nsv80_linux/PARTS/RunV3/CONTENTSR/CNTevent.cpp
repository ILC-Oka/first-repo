 // @(h) CNTevent.cpp

// @(s) 
//		マルチコンテンツ部品のメンバ関数群
//		ランからの要求(イベント要求)に対応する関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructContents.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern short CNTCheckTouchPos( void* pHandle );

/**
 * CNTEventOnの説明 \n
 * タッチONイベントに対応する処理 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 *
 */
BOOL CNTEventOn( void* pHandle, int wParam, void* lParam, void* pResult )
{
	BOOL bFlag = FALSE;
	long lRet = 0;

	switch( wParam ){
		case IPPI_EVENT_MOUSE_OFF:		// タッチOFF要求
		case IPPI_EVENT_HOT_KEY:		// 割付キー要求
		case IPPI_EVENT_RADIO_OFF:		// ラジオボタン排他制御要求
		case IPPI_EVENT_FRAMECHANGE:	// フレーム切換要求
		case IPPI_EVENT_PAGECHANGE:		// 画面切換要求
		case IPPI_EVENT_COMPULSIVEOFF:	// 強制OFFイベント要求
			bFlag = FALSE;
			break;
		case IPPI_EVENT_PRECHECK:		// 画面切換要求
			bFlag = CNTEventPrecheck(pHandle, wParam, lParam, pResult);
			break;
		case IPPI_EVENT_SENDCMD:		// SENDCMDによる命令送信
		case IPPI_EVENT_MOUSE_ON:		// タッチON要求
			{
				int nXPoint = 0;	// 横ピクセル数
				int nYPoint = 0;	// 縦ピクセル数
				int i = 0;
				BOOL bFromParts = TRUE;
				PIPPI_SCROLL_INFO pScrollInfo = NULL;
				PPANEL_MULTICONTENTS_PARTS_RUN partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);
				int nPos = CNTCheckTouchPos(pHandle);
				partsData->nChanged = 1;
				// CB/31 不具合修正 部品スクロールがマルチコンテンツで動作しない ↓
				if (wParam == IPPI_EVENT_SENDCMD) {
					short nCmd = *(short*)lParam;
					bFromParts = FALSE;
					switch(nCmd) {
					case IPPI_EVENT_SENDCMD_SCROLL_UP:		//SENDCMDによる命令送信(Scroll UP)
						nPos = SC_VLINEMULTIUP;
						break;
					case IPPI_EVENT_SENDCMD_SCROLL_DOWN:	//SENDCMDによる命令送信(Scroll DOWN)
						nPos = SC_VLINEMULTIDOWN;
						break;
					case IPPI_EVENT_SENDCMD_SCROLL_LEFT:	//SENDCMDによる命令送信(Scroll LEFT)
						nPos = SC_HLINEMULTIUP;
						break;
					case IPPI_EVENT_SENDCMD_SCROLL_RIGHT:	//SENDCMDによる命令送信(Scroll RIGHT)
						nPos = SC_HLINEMULTIDOWN;
						break;
					default:
						break;
					}
				}
				// CB/31 不具合修正 部品スクロールがマルチコンテンツで動作しない ↑
				switch (nPos) {
				case SC_VLINEUP:				//  縦方向上１単位スクロール
					if (partsData->wVPos <= 0 || 
						(partsData->wDispType == 1 && partsData->nFitImg)) {//画像 
						partsData->nChanged = 0;
						break;
					}
					if (partsData->wDispType == 0) {	// 文字列
						partsData->pStrPos = partsData->pStrPos->pPrev;						
					}

					partsData->wVPos--;
					break;
				case SC_VLINEMULTIUP:			//  縦方向上複数単位スクロール
					if (partsData->wDispType == 0) {	// 文字列
						WORD wVPos = 0;
						if (partsData->wVPos <= 0) {
							partsData->nChanged = 0;
							break;
						}
						if (bFromParts) {
							if (partsData->nVScrollMulti == 1) {	// 1ページ
								wVPos = partsData->wStrLine;
							} else if (partsData->nVScrollMulti == 2) {	// 半ページ
								wVPos = partsData->wStrLine/2;
							} else if (partsData->nVScrollMulti == 3) { //　指定数
								wVPos = partsData->wVScrollValue;
							} else {
								wVPos = 0;
							}
						// CB/260 修正　↓
						} else {
							pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
							/* 1ページ */
							if( pScrollInfo->wType == 0 ){
								wVPos = partsData->wStrLine;
							/* 半ページ */
							}else if( pScrollInfo->wType == 1 ){
								wVPos = partsData->wStrLine/2;
							/* 指定行 */
							}else if( pScrollInfo->wType == 2 ){
								wVPos = pScrollInfo->wValue;
							} else {
								wVPos = 0;
							}
						}
						// CB/260 修正　↑
					
						for (i=0; i<wVPos && partsData->pStrPos->pPrev != NULL;i++) {
							if (partsData->wVPos <= 0){
								break;
							}
							partsData->wVPos--;
							partsData->pStrPos = partsData->pStrPos->pPrev;							
						}
					} else {
						int nDispImgHeight = 0;
						int nDispHeight = 0;
						int nVPos = 0;
						
						if (partsData->nFitImg)  {
							partsData->nChanged = 0;
							break;
						}
						nDispImgHeight = partsData->rContentsSize.bottom - partsData->rContentsSize.top;
						nDispHeight = partsData->rContentsArea.bottom - partsData->rContentsArea.top;
						nVPos = partsData->wVPos;
						if ( nVPos > 0 ) {
							if (bFromParts) {
								if (partsData->nVScrollMulti == 1) {	// 1ページ
									nVPos -= nDispHeight;
								} else if (partsData->nVScrollMulti == 2) {	// 半ページ
									nVPos -= nDispHeight/2;
								} else if (partsData->nVScrollMulti == 3) { //　指定数
									nVPos -= partsData->wVScrollValue;
								}
							// CB/260 修正　↓
							} else {
								pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
								/* 1ページ */
								if( pScrollInfo->wType == 0 ){
									nVPos -= nDispHeight;
								/* 半ページ */
								}else if( pScrollInfo->wType == 1 ){
									nVPos -= nDispHeight/2;
								/* 指定行 */
								}else if( pScrollInfo->wType == 2 ){
									nVPos -= pScrollInfo->wValue;
								}		
							}
							// CB/260 修正　↑
						}
						if ( nVPos < 0 ) {
							nVPos = 0;
						}

						partsData->wVPos = nVPos;
					}
					break;
				case SC_VLINEDOWN:				//  縦方向下１単位スクロール
					if (partsData->wDispType == 0) {	// 文字列
						if (partsData->wVPos >= partsData->wStrLineMax - partsData->wStrLine) {
							partsData->nChanged = 0;
							break;
						}
						partsData->pStrPos = partsData->pStrPos->pNext;	
					} else {							
						if (partsData->nFitImg ||
							partsData->wVPos >= partsData->rContentsSize.bottom-partsData->rContentsArea.bottom) {
							partsData->nChanged = 0;
							break;
						}
					}
					partsData->wVPos++;
					break;
				case SC_VLINEMULTIDOWN:			//  縦方向下複数単位スクロール
					if (partsData->wDispType == 0) {	// 文字列
						WORD wVPos = 0;
						if (partsData->wVPos >= partsData->wStrLineMax - partsData->wStrLine) {
							partsData->nChanged = 0;
							break;
						}
						if (bFromParts) {
							if (partsData->nVScrollMulti == 1) {	// 1ページ
								wVPos = partsData->wStrLine;
							} else if (partsData->nVScrollMulti == 2) {	// 半ページ
								wVPos = partsData->wStrLine/2;
							} else if (partsData->nVScrollMulti == 3) { //　指定数
								wVPos = partsData->wVScrollValue;
							} else {
								wVPos = 0;
							}
						} 
						// CB/260 修正　↓
						else {
							pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
							/* 1ページ */
							if( pScrollInfo->wType == 0 ){
								wVPos = partsData->wStrLine;
							/* 半ページ */
							}else if( pScrollInfo->wType == 1 ){
								wVPos = partsData->wStrLine/2;
							/* 指定行 */
							}else if( pScrollInfo->wType == 2 ){
								wVPos = pScrollInfo->wValue;
							} else {
								wVPos = 0;
							}
						}
						// CB/260 修正　↑
					
						for (i=0; i<wVPos && partsData->pStrPos->pNext != NULL;i++) {
							if (partsData->wVPos >= partsData->wStrLineMax - partsData->wStrLine){
								break;
							}
							partsData->wVPos++;
							partsData->pStrPos = partsData->pStrPos->pNext;							
						}
					} else {
						int nDispImgHeight = 0;
						int nDispHeight = 0;
						int nVPos = 0;
						if (partsData->nFitImg) {
							partsData->nChanged = 0;
							break;
						}

						nDispImgHeight = partsData->rContentsSize.bottom - partsData->rContentsSize.top;
						nDispHeight = partsData->rContentsArea.bottom - partsData->rContentsArea.top;
						nVPos = partsData->wVPos;
						if (bFromParts) {
							if (partsData->nVScrollMulti == 1) {	// 1ページ
								nVPos += nDispHeight;
							} else if (partsData->nVScrollMulti == 2) {	// 半ページ
								nVPos += nDispHeight/2;
							} else if (partsData->nVScrollMulti == 3) { //　指定数
								nVPos += partsData->wVScrollValue;
							}
						// CB/260 修正　↓
						} else {
							pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
							/* 1ページ */
							if ( pScrollInfo->wType == 0 ) {	
								nVPos += nDispHeight;
							/* 半ページ */
							} else if ( pScrollInfo->wType == 1 ) {	
								nVPos += nDispHeight/2;
							/* 指定行 */
							} else if ( pScrollInfo->wType == 2 ) { 
								nVPos += pScrollInfo->wValue;
							}
						}
						// CB/260 修正　↑

						if ( (nVPos + nDispHeight) > nDispImgHeight ) {
							nVPos -= (nVPos + nDispHeight) - nDispImgHeight;
							if (nVPos <= 0) {
								nVPos = 0;
							}
						}

						partsData->wVPos = nVPos;
					}
					break;
				case SC_HLINEUP:				//  横方向上１単位スクロール
					if ((partsData->wDispType == 0 && partsData->nTurn) //文字列
						|| (partsData->wDispType == 1 && partsData->nFitImg) //画像
						|| partsData->wHPos <= 0) {
						partsData->nChanged = 0;
						break;
					}
					partsData->wHPos--;
					break;
				case SC_HLINEMULTIUP:			//  横方向上複数単位スクロール
					{
						if (partsData->wDispType == 0) {
							WORD wHPos = 0;
							if (partsData->nTurn || partsData->wHPos <= 0) {
								partsData->nChanged = 0;
								break;
							}			
							if(bFromParts) {
								if (partsData->nHScrollMulti == 1) {	// 1ページ
									wHPos = (WORD)(partsData->rContentsArea.right - partsData->rContentsArea.left);
								} else if (partsData->nHScrollMulti == 2) {	// 半ページ
									wHPos = (WORD)((partsData->rContentsArea.right - partsData->rContentsArea.left)/2);
								} else if (partsData->nHScrollMulti == 3) { //　指定数
									wHPos = partsData->wHScrollValue;
								} else {
									wHPos = 0;
								}
							// CB/260 修正　↓
							} else {
								pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
								/* 1ページ */
								if( pScrollInfo->wType == 0 ){
									wHPos = (WORD)(partsData->rContentsArea.right - partsData->rContentsArea.left);
								/* 半ページ */
								}else if( pScrollInfo->wType == 1 ){
									wHPos = (WORD)((partsData->rContentsArea.right - partsData->rContentsArea.left)/2);
								/* 指定行 */
								}else if( pScrollInfo->wType == 2 ){
									wHPos = pScrollInfo->wValue;
								}else {
									wHPos = 0;
								}					
							}
							// CB/260 修正　↑
							if (partsData->wHPos < wHPos) {
								partsData->wHPos = 0;
							} else {
								partsData->wHPos -= wHPos;
							}						
						} else {
							int nDispImgWidth = 0;
							int nDispWidth = 0;
							int nHPos = 0;
							
							if (partsData->nFitImg) {
								partsData->nChanged = 0;
								break;
							}
							
							nDispImgWidth = partsData->rContentsSize.right - partsData->rContentsSize.left;
							nDispWidth = partsData->rContentsArea.right - partsData->rContentsArea.left;
							nHPos = partsData->wHPos;

							if ( nHPos > 0 ) {
								if (bFromParts) {
									if (partsData->nHScrollMulti == 1) {	// 1ページ
										nHPos -= nDispWidth;
									} else if (partsData->nHScrollMulti == 2) {	// 半ページ
										nHPos -= nDispWidth/2;
									} else if (partsData->nHScrollMulti == 3) { //　指定数
										nHPos -= partsData->wHScrollValue;
									}
								// CB/260 修正　↓
								} else {
									pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
									/* 1ページ */
									if( pScrollInfo->wType == 0 ){
										nHPos -= nDispWidth;
									/* 半ページ */
									}else if( pScrollInfo->wType == 1 ){
										nHPos -= nDispWidth/2;
									/* 指定行 */
									}else if( pScrollInfo->wType == 2 ){
										nHPos -= pScrollInfo->wValue;							
									}		
								}
								// CB/260 修正　↑
								if ( nHPos < 0 ) {
									nHPos = 0;
								}

								partsData->wHPos = nHPos;
							}
						}
					}
					break;
				case SC_HLINEDOWN:				//  横方向下１単位スクロール
					if ((partsData->wDispType == 0 && partsData->nTurn) //文字列
						|| (partsData->wDispType == 1 && partsData->nFitImg) //画像
						|| partsData->wHPos >= partsData->rContentsSize.right-partsData->rContentsArea.right) {
						partsData->nChanged = 0;
						break;
					}				
					partsData->wHPos++;
					break;
				case SC_HLINEMULTIDOWN:			//  横方向下複数単位スクロール
					{
						if (partsData->wDispType == 0) {
							if (partsData->nTurn) {
								partsData->nChanged = 0;
								break;
							}

							WORD wHPos = 0;
							if (bFromParts) {
								if (partsData->nHScrollMulti == 1) {	// 1ページ
									wHPos = (WORD)(partsData->rContentsArea.right - partsData->rContentsArea.left);
								} else if (partsData->nHScrollMulti == 2) {	// 半ページ
									wHPos = (WORD)((partsData->rContentsArea.right - partsData->rContentsArea.left)/2);
								} else if (partsData->nHScrollMulti == 3) { //　指定数
									wHPos = partsData->wHScrollValue;
								} else {
									wHPos = 0;
								}
							// CB/260 修正　↓
							} else {
								pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
								/* 1ページ */
								if( pScrollInfo->wType == 0 ){
									wHPos = (WORD)(partsData->rContentsArea.right - partsData->rContentsArea.left);
								/* 半ページ */
								}else if( pScrollInfo->wType == 1 ){
									wHPos = (WORD)((partsData->rContentsArea.right - partsData->rContentsArea.left)/2);
								/* 指定行 */
								}else if( pScrollInfo->wType == 2 ){
									wHPos = pScrollInfo->wValue;
								}else{
									wHPos = 0;
								}	
							}
							// CB/260 修正　↑
							if (partsData->wHPos+wHPos > partsData->rContentsSize.right-partsData->rContentsArea.right) {
								if (partsData->rContentsSize.right-partsData->rContentsArea.right >= 0) {
									partsData->wHPos = (WORD)(partsData->rContentsSize.right-partsData->rContentsArea.right);
								} else {
									partsData->wHPos = 0;
								}
								break;
							}			
							partsData->wHPos += wHPos;
						} else {
							int nDispImgWidth = 0;
							int nDispWidth = 0;
							int nHPos = 0;

							if (partsData->nFitImg) {
								partsData->nChanged = 0;
								break;
							}
							
							nDispImgWidth = partsData->rContentsSize.right - partsData->rContentsSize.left;
							nDispWidth = partsData->rContentsArea.right - partsData->rContentsArea.left;
							nHPos = partsData->wHPos;

							if (bFromParts) {
								if (partsData->nHScrollMulti == 1) {	// 1ページ
									nHPos += nDispWidth;
								} else if (partsData->nHScrollMulti == 2) {	// 半ページ
									nHPos += nDispWidth/2;
								} else if (partsData->nHScrollMulti == 3) { //　指定数
									nHPos += partsData->wHScrollValue;
								}
							// CB/260 修正　↓
							} else {
								pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
								/* 1ページ */
								if( pScrollInfo->wType == 0 ){
									nHPos += nDispWidth;
								/* 半ページ */
								}else if( pScrollInfo->wType == 1 ){
									nHPos += nDispWidth/2;
								/* 指定行 */
								}else if( pScrollInfo->wType == 2 ){
									nHPos += pScrollInfo->wValue;							
								}	
							}
							// CB/260 修正　↑

							if ( (nHPos + nDispWidth) > nDispImgWidth ) {
								nHPos -= (nHPos + nDispWidth) - nDispImgWidth; 
								if (nHPos <= 0) {
									nHPos = 0;
								}
							}

							partsData->wHPos = nHPos;
						}
					}
					break;
				default:
					partsData->nChanged = 0;
					break;
				}
			}
			// CB/53 修正
			lRet = 1;
			*((long *)pResult) = lRet;
			bFlag = TRUE;
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}


/**
 * CNTEventPrecheckの説明 \n
 * 入力イベント受付確認イベントに対応する処理 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return	TRUE \n
 *
 */
BOOL CNTEventPrecheck( void* pHandle, int wParam, void* lParam, void* pResult )
{
	*((long*)pResult) = 1;
	return TRUE;
}

/**
 * CNTCheckTouchPosの説明 \n
 * タッチ位置確認処理 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 *
 * @return	short \n
 *				0 : 下記以外 \n
 *				1 : 左スクロールボタン \n
 *				2 : 左マルチスクロールボタン \n
 *				3 : 右スクロールボタン \n
 *				4 : 右マルチスクロールボタン \n
 */
short CNTCheckTouchPos( void* pHandle )
{
	RECT rBounds = {0};
	RECT rectFrame = {0};
	rect rInside = {0};
	point pt = {0};
	short nEdgeSize = 0;
	WORD wX = 0;		//マウスX
	WORD wY = 0;		//マウスY	

	PPANEL_MULTICONTENTS_PARTS_RUN partsData = NULL;

	partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);
	IPSSGetMyRect(pHandle, &rBounds);
	IPSSGetMyFrame(pHandle, &rectFrame);
	IPSSGetMousePosition( pHandle,&wX,&wY);
	
	pt.X = wX;
	pt.Y = wY;
	// フレームのサイズはどこですか？
	nEdgeSize = partsData->nOutline ? partsData->nOutlineSize : 0;
	rInside.Xmin = (short)(rBounds.left + rectFrame.left + nEdgeSize);
	rInside.Ymin = (short)(rBounds.top + rectFrame.top + nEdgeSize);
	rInside.Xmax = (short)(rBounds.right + rectFrame.left - nEdgeSize);
	rInside.Ymax = (short)(rBounds.bottom + rectFrame.top - nEdgeSize);

	rect rBar = {0};
	rect rBox = {0};
	if (partsData->nVScroll) {	// 縦スクロール有
		rBar.Xmin = rInside.Xmax - partsData->wVScrollWidth;
		rBar.Xmax = rInside.Xmax;
		rBar.Ymin = rInside.Ymin;
		rBar.Ymax = rInside.Ymax;
		if (partsData->nVScrollSingle && partsData->nVScrollMulti) {
			GetButtonRect(pHandle, rBox, rBar, UPARROW, 0);
			if(point_in_rect(&pt, &rBox)) {
				return SC_VLINEUP;
			}
			GetButtonRect(pHandle, rBox, rBar, DOWNARROW, 0);
			if(point_in_rect(&pt, &rBox)) {
				return SC_VLINEDOWN;
			}
			GetButtonRect(pHandle, rBox, rBar, DOUBLEUPARROW, 0);
			if(point_in_rect(&pt, &rBox)){
				return SC_VLINEMULTIUP;
			}
			GetButtonRect(pHandle, rBox, rBar, DOUBLEDOWNARROW, 0);
			if(point_in_rect(&pt, &rBox)){
				return SC_VLINEMULTIDOWN;
			}
		} else if (partsData->nVScrollSingle) {
			GetButtonRect(pHandle, rBox, rBar, UPARROW, 0);
			if(point_in_rect(&pt, &rBox)) {
				return SC_VLINEUP;
			}
			GetButtonRect(pHandle, rBox, rBar, DOWNARROW, 0);
			if(point_in_rect(&pt, &rBox)) {
				return SC_VLINEDOWN;
			}
		} else if (partsData->nVScrollMulti){
			GetButtonRect(pHandle, rBox, rBar, DOUBLEUPARROW, 0);
			if(point_in_rect(&pt, &rBox)){
				return SC_VLINEMULTIUP;
			}
			GetButtonRect(pHandle, rBox, rBar, DOUBLEDOWNARROW, 0);
			if(point_in_rect(&pt, &rBox)){
				return SC_VLINEMULTIDOWN;
			}
		}
	} 
	if (partsData->nHScroll) { // 横スクロール有
		rBar.Xmin = rInside.Xmin;
		if (partsData->nVScroll) {
			rBar.Xmax = rInside.Xmax - partsData->wVScrollWidth;
		} else {
			rBar.Xmax = rInside.Xmax;
		}
		rBar.Ymin = rInside.Ymax - partsData->wHScrollHeight;
		rBar.Ymax = rInside.Ymax;
		if (partsData->nHScrollSingle && partsData->nHScrollMulti) {
			GetButtonRect(pHandle, rBox, rBar, UPARROW, 1);
			if(point_in_rect(&pt, &rBox)) {
				return SC_HLINEUP;
			}
			GetButtonRect(pHandle, rBox, rBar, DOWNARROW, 1);
			if(point_in_rect(&pt, &rBox)) {
				return SC_HLINEDOWN;
			}
			GetButtonRect(pHandle, rBox, rBar, DOUBLEUPARROW, 1);
			if(point_in_rect(&pt, &rBox)){
				return SC_HLINEMULTIUP;
			}
			GetButtonRect(pHandle, rBox, rBar, DOUBLEDOWNARROW, 1);
			if(point_in_rect(&pt, &rBox)){
				return SC_HLINEMULTIDOWN;
			}
		} else if (partsData->nHScrollSingle) {
			GetButtonRect(pHandle, rBox, rBar, UPARROW, 1);
			if(point_in_rect(&pt, &rBox)) {
				return SC_HLINEUP;
			}
			GetButtonRect(pHandle, rBox, rBar, DOWNARROW, 1);
			if(point_in_rect(&pt, &rBox)) {
				return SC_HLINEDOWN;
			}
		} else if (partsData->nHScrollMulti){
			GetButtonRect(pHandle, rBox, rBar, DOUBLEUPARROW, 1);
			if(point_in_rect(&pt, &rBox)){
				return SC_HLINEMULTIUP;
			}
			GetButtonRect(pHandle, rBox, rBar, DOUBLEDOWNARROW, 1);
			if(point_in_rect(&pt, &rBox)){
				return SC_HLINEMULTIDOWN;
			}
		}
	} 

	return 0;
}

/**
 * GetButtonRectの説明 \n
 * ボタンの矩形座標をセット \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param rect&			r	I: \n
 * @param rect&			rBar	I:タ \n
 * @param int			nKind	I: \n
 * @param int           nBar	I: 0 縦スクロール
 *								   1 横スクロール
 *
 * @return	void
 */
void GetButtonRect(void *pHandle, rect& r, rect& rBar, int nKind, int nBar )
{
	PPANEL_MULTICONTENTS_PARTS partsData = (PPANEL_MULTICONTENTS_PARTS)IPSSGetMyData(pHandle);

	if (nBar == 0) {
		// 縦サイズを計算
		WORD wHeight = partsData->wVScrollHeight;
		if(partsData->nVScrollSingle && partsData->nVScrollMulti) {
			if((WORD)(rBar.Ymax - rBar.Ymin) < wHeight * 4) {
				wHeight = (rBar.Ymax - rBar.Ymin + 1) / 4;
			}
		} else if(partsData->nVScrollSingle || partsData->nVScrollMulti) {
			if((WORD)(rBar.Ymax - rBar.Ymin) < wHeight * 2) {
				wHeight = (rBar.Ymax - rBar.Ymin) / 2;
			}
		}
		switch(nKind) {
		case DOUBLEUPARROW:
			if(partsData->nVScrollSingle) {
				set_rect(&r, rBar.Xmin, rBar.Ymin + wHeight, rBar.Xmax, rBar.Ymin + wHeight * 2 - 1);
				break;
			}
		case UPARROW:
			set_rect(&r, rBar.Xmin, rBar.Ymin, rBar.Xmax, rBar.Ymin + wHeight);
			break;
		case DOUBLEDOWNARROW:
			if(partsData->nVScrollSingle) {
				set_rect(&r, rBar.Xmin, rBar.Ymax - wHeight * 2, rBar.Xmax, rBar.Ymax - wHeight);
				break;
			}
		case DOWNARROW:
			set_rect(&r, rBar.Xmin, rBar.Ymax - wHeight, rBar.Xmax, rBar.Ymax);
			break;
		}	
	} else {
		// 横サイズを計算
		WORD wWidth = partsData->wHScrollWidth;
		if(partsData->nVScrollSingle && partsData->nVScrollMulti) {
			if((WORD)(rBar.Xmax - rBar.Xmin) < wWidth * 4)
				wWidth = (rBar.Xmax - rBar.Xmin) / 4;
		} else if(partsData->nVScrollSingle || partsData->nVScrollMulti) {
			if((WORD)(rBar.Xmax - rBar.Xmin) < wWidth * 2)
				wWidth = (rBar.Xmax - rBar.Xmin) / 2;
		}
		switch(nKind) {
		case DOUBLEUPARROW:
			if(partsData->nHScrollSingle) {
				set_rect(&r, rBar.Xmin + wWidth, rBar.Ymin, rBar.Xmin + wWidth * 2, rBar.Ymax);
				break;
			}
		case UPARROW:
			set_rect(&r, rBar.Xmin, rBar.Ymin, rBar.Xmin + wWidth, rBar.Ymax);
			break;
		case DOUBLEDOWNARROW:
			if(partsData->nHScrollSingle) {
				set_rect(&r, rBar.Xmax - wWidth * 2, rBar.Ymin, rBar.Xmax - wWidth, rBar.Ymax);
				break;
			}
		case DOWNARROW:
			set_rect(&r, rBar.Xmax - wWidth, rBar.Ymin, rBar.Xmax, rBar.Ymax);
			break;
		}	
	}
}
