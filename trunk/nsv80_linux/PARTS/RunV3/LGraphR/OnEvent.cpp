// @(h) OnEvent.cpp

/*
	データログ（トレンドグラフ）部品イベント処理（RUN用）
*/

#include "partscommoninclude.h"
#define LGRAPH_RUN
#include "StructLGraph.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


static int CheckLGraphEvent( void* pHandle )
{
	short nEdgeSize;
	rect rInside,rDraw,rBox;
	WORD wX,wY;
	RECT rBounds,rectFrame;
	PPARTS_STRUCT_RUN pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );
	point pt;
	short lang;
	int Width,Height,IconHeight,IconWidth,IconNum;
	
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSGetMousePosition( pHandle,&wX,&wY);
	
	pt.X = wX;
	pt.Y = wY;

	nEdgeSize = pMem->nOutlineSize + pMem->nOutline*2;
	rInside.Xmin = (short)(rBounds.left + rectFrame.left + nEdgeSize);
	rInside.Ymin = (short)(rBounds.top + rectFrame.top + nEdgeSize);
	rInside.Xmax = (short)(rBounds.right + rectFrame.left - nEdgeSize);
	rInside.Ymax = (short)(rBounds.bottom + rectFrame.top - nEdgeSize);

	lang = IPSSGetCurrentLanguage( pHandle );

	IconNum= pMem->nCsvIcon ;
	IconWidth=pMem->nWidthSize;
	if((rInside.Ymax-rInside.Ymin)<pMem->nHeightSize+2){
		IconHeight=rInside.Ymax-rInside.Ymin-2;
	}else{
		IconHeight=pMem->nHeightSize;
	}
	rDraw.Ymin=rInside.Ymax-IconHeight;
	rDraw.Ymax=rInside.Ymax;

	IconNum=0;

	// Icon button check
	if( pMem->nCsvIcon){
		rDraw.Xmin=rInside.Xmin+IconNum*IconWidth+2;
		rDraw.Xmax=rInside.Xmin+(IconNum+1)*IconWidth+2;
		if( point_in_rect(&pt, &rDraw) ) return 1;
		IconNum++;
	}

	if(IconNum>0) rInside.Ymax -= (IconHeight+2);
	if(rInside.Ymax<rInside.Ymin) rInside.Ymax=rInside.Ymin;
	
	if( pMem->nUseScroll ){		/* with scroll bar */
		if( pMem->nDirection == 0 ||  pMem->nDirection == 1 ){
			if(pMem->nWidthSize>(rInside.Xmax-rInside.Xmin))
				Width=rInside.Xmax-rInside.Xmin-1;
			else
				Width=pMem->nWidthSize;

			if((pMem->nOneLine && !pMem->nMultiLine) || (pMem->nMultiLine && !pMem->nOneLine)){
				if(pMem->nHeightSize*2 > (rInside.Ymax-rInside.Ymin))
					Height=(rInside.Ymax-rInside.Ymin)/2-1;
				else
					Height=pMem->nHeightSize;
			}else if(pMem->nOneLine && pMem->nMultiLine){
				if(pMem->nHeightSize*4 > (rInside.Ymax-rInside.Ymin))
					Height=(rInside.Ymax-rInside.Ymin)/4-1;
				else
					Height=pMem->nHeightSize;
			}
			if( pMem->nOneLine ){
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymin,rInside.Xmax,rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==1)? 10:11;		/* 1scale old */
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymax-Height,rInside.Xmax,rInside.Ymax);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==1)? 11:10;		/* 1scale new */
			}
			if( pMem->nMultiLine ){
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymin+Height*pMem->nOneLine,rInside.Xmax,rInside.Ymin+Height*(1+pMem->nOneLine));
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==1)? 12:13;		/* multi-scale new */
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymax-(1+pMem->nOneLine)*Height,rInside.Xmax,rInside.Ymax-Height*pMem->nOneLine);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==1)? 13:12;		/* multi-line old */
			}
			memcpy(&rBox,&rInside,sizeof(rect));
			rBox.Xmax -= Width;
		}else{
			if(pMem->nHeightSize>(rInside.Ymax-rInside.Ymin))
				Height=rInside.Ymax-rInside.Ymin-1;
			else
				Height=pMem->nHeightSize;
			if((pMem->nOneLine && !pMem->nMultiLine) || (pMem->nMultiLine && !pMem->nOneLine)){
				if(pMem->nWidthSize*2 > (rInside.Xmax-rInside.Xmin))
					Width=(rInside.Xmax-rInside.Xmin)/2-1;
				else
					Width=pMem->nWidthSize;
			}else if(pMem->nOneLine && pMem->nMultiLine){
				if(pMem->nWidthSize*4 > (rInside.Xmax-rInside.Xmin))
					Width=(rInside.Xmax-rInside.Xmin)/4-1;
				else
					Width=pMem->nWidthSize;
			}
			if( pMem->nOneLine ){
				set_rect(&rBox,rInside.Xmin,rInside.Ymin,rInside.Xmin+Width,rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==2)? 10:11;		/* 1scale old */
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymin,rInside.Xmax,rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==2)? 11:10;		/* 1scale new */
			}
			if( pMem->nMultiLine ){
				set_rect(&rBox,rInside.Xmin+Width*pMem->nOneLine,rInside.Ymin,rInside.Xmin+Width*(1+pMem->nOneLine),rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==2)? 12:13;		/* multi-scale new */
				set_rect(&rBox,rInside.Xmax-Width*(1+pMem->nOneLine),rInside.Ymin,rInside.Xmax-Width*pMem->nOneLine,rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==2)? 13:12;		/* multi-scale old */
			}
			memcpy(&rBox,&rInside,sizeof(rect));
			rBox.Ymin += Height;
		}
	} else {
		memcpy(&rBox,&rInside,sizeof(rect));
	}

	return 0;
}

extern double GetValue(WORD wType,void *pData,int n);

//////////////////////////////////////////////////////////////////////////////
/**
* 折れ線グラフ部品で必要なイベント処理実施\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*								[wParam=IPPI_EVENT_PRECHECK]\n
*								  0:イベント処理しない\n
*								  1:イベント処理する\n
*								[wParam=IPPI_EVENT_PRECHECK以外]\n
*								  0:正常終了\n
*
* @return	BOOL : 常にTRUE
*
* @see	LIG_IPPIOnEvent
*/
static BOOL EventParts( 
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア/SENDCMD no.
	void* pResult)	//(o)結果格納エリア
{
	short nCmd;
	BOOL bFromParts = FALSE;
	PIPPI_SCROLL_INFO pScrollInfo = NULL;
	long *lRet;
	PPARTS_STRUCT_RUN pMem;
	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);

	lRet = (long *)pResult;
	*lRet = 0;

	if ( IPSSIsNumrDisp(&pMem->numrCtrlValid) == 0 )
		return TRUE;									//	無効中
	if ( IPSSIsCtrlFlag(&pMem->numrCtrlInput,pMem->nIndirectInput) == 0 ){
		return TRUE;									//	入力禁止中
	}
	//	入力許可を確認
	if(wParam == IPPI_EVENT_PRECHECK){
		if(!CheckLGraphEvent( pHandle ))	// 00.10.5 K.Konomi イベントを受け付ける位置以外は入力禁止（ブザーのため）
			return TRUE;
		*lRet = 1;
		return TRUE;		// 入力は受け付ける時
	}

	int iRet;

	if(pMem->szLibName[0]){
		iRet = 1;
		switch(wParam){
		case IPPI_EVENT_MOUSE_ON:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,pMem->szLibName,0);
			break;
		}
		if(iRet != 1){
			return TRUE;
		}
	}

	int iEvent,i,j;
	TCHAR szFilePath[_MAX_PATH+1];
	FILE *fp;

	//	event処理実施
	long lVisible;
	lVisible = (long)IPSSIsNumrDouble( &pMem->numrVisible );

	switch(wParam){
		case IPPI_EVENT_MOUSE_OFF:					//	マウスOFF
			break;
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_SENDCMD:
			iEvent = 0;
			if( wParam == IPPI_EVENT_MOUSE_ON ){
			iEvent = CheckLGraphEvent( pHandle );
			}else{
				nCmd = *( ( short* )lParam );
				switch( nCmd ){
				case IPPI_EVENT_SENDCMD_SCROLL_LEFT:
					if( pMem->nDirection == 2 ){
						iEvent = 12;
					}else if( pMem->nDirection == 3 ){
						iEvent = 13;
					}
					bFromParts = TRUE;
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_RIGHT:
					if( pMem->nDirection == 3 ){
						iEvent = 12;
					}else if( pMem->nDirection == 2 ){
						iEvent = 13;
					}
					bFromParts = TRUE;
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_UP:
					if( pMem->nDirection == 0 ){
						iEvent = 13;	// CB/6不具合修正　[MF]部品スクロールの動作が設定と逆になっている
					}else if( pMem->nDirection == 1 ){
						iEvent = 12;	// CB/6不具合修正　[MF]部品スクロールの動作が設定と逆になっている
					}
					bFromParts = TRUE;
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_DOWN:
					if( pMem->nDirection == 1 ){
						iEvent = 13;	// CB/6不具合修正　[MF]部品スクロールの動作が設定と逆になっている
					}else if( pMem->nDirection == 0 ){
						iEvent = 12;	// CB/6不具合修正　[MF]部品スクロールの動作が設定と逆になっている
					}
					bFromParts = TRUE;
					break;
				default:
					break;
				}
			}
			switch(iEvent){
				case 1:			/* save button */
#ifdef _LINUX
				{
					char	cFilePath[_MAX_PATH];
					TCHAR	szWk[16];
					_tcscpy( szFilePath, IPSSGetProjectPath( pHandle ) );
					_stprintf( szWk, ("/%s"), ("LGRAPH.CSV") );
					_tcscat( szFilePath, szWk );
					WideCharToMultiByte(CP_ACP, 0, szFilePath, -1,
										(LPSTR)cFilePath, _MAX_PATH, NULL, NULL);
					fp = fopen(cFilePath,"wt");
				}
#else
					_stprintf( szFilePath,TEXT("%s\\%s"),IPSSGetProjectPath( pHandle ),TEXT("LGRAPH.CSV"));
					fp = _tfopen(szFilePath,TEXT("wt"));
#endif
					if( fp == NULL ) return TRUE;
					for( i = 0; i < pMem->wLineCnt; i++ ){
						for( j = 0; j < pMem->wMonitor; j++ ){
							fprintf(fp,"%f",GetValue(pMem->wNumType,pMem->plgline[i].pBuffer,j));
							if( j != pMem->wMonitor - 1)
								fprintf(fp,",");
						}
						fprintf(fp,"\n");
					}
					fclose(fp);
					break;
				case 10:		/* 1scale old */
					if( pMem->wPos <= 0 ) return TRUE;
					pMem->wPos--;
					pMem->nChanged = 1;
					IPSSReadAndDraw(pHandle);
					break;
				case 11:		/* 1scale new */
					if( pMem->wMonitor - (pMem->wPos + lVisible ) <= 0 ) return TRUE;
					pMem->wPos++;
					pMem->nChanged = 1;
					IPSSReadAndDraw(pHandle);
					break;
				case 12:		/* multi-scale old */
					if( pMem->wPos <= 0 ) return TRUE;
					if( bFromParts ){
						pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
						switch( pScrollInfo->wType ){
							case 0:
								if( pMem->wPos - lVisible > 0 )
									pMem->wPos -= (WORD)lVisible;
								else
									pMem->wPos = 0;
								break;
							case 1:
								if( pMem->wPos - (lVisible/2) > 0 )
									pMem->wPos -= (WORD)(lVisible/2);
								else
									pMem->wPos = 0;
								break;
							case 2:
								// マルチファンクション不具合038修正 2007.04.27 zhangling →
								if( pMem->wPos - pScrollInfo->wValue > 0 )
									pMem->wPos -= pScrollInfo->wValue;
								// マルチファンクション不具合038修正 2007.04.27 zhangling ←
								else
									pMem->wPos = 0;
								break;
						}
					}else{
					switch( pMem->nScrollValue ){
						case 0:
							if( pMem->wPos - lVisible > 0 )
								pMem->wPos -= (WORD)lVisible;
							else
								pMem->wPos = 0;
							break;
						case 1:
							if( pMem->wPos - (lVisible/2) > 0 )
								pMem->wPos -= (WORD)(lVisible/2);
							else
								pMem->wPos = 0;
							break;
						case 2:
							if( pMem->wPos - pMem->nScrollRange > 0 )
								pMem->wPos -= pMem->nScrollRange;
							else
								pMem->wPos = 0;
							break;
					}
					}
					pMem->nChanged = 1;
					IPSSReadAndDraw(pHandle);
					break;
				case 13:		/* multi-scale new */
					if( pMem->wMonitor - (pMem->wPos + lVisible ) <= 0 ) return TRUE;
					if( bFromParts ){
						pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
						switch( pScrollInfo->wType ){
							case 0:
								if( pMem->wPos + (WORD)lVisible + (WORD)lVisible < pMem->wMonitor )
									pMem->wPos += (WORD)lVisible;
								else
									pMem->wPos = pMem->wMonitor - (WORD)lVisible;
								break;
							case 1:
								if( pMem->wPos + (lVisible/2) + (WORD)lVisible< pMem->wMonitor )
									pMem->wPos += (WORD)(lVisible/2);
								else
									pMem->wPos = pMem->wMonitor - (WORD)lVisible;
								break;
							case 2:
								// マルチファンクション不具合038修正 2007.04.27 zhangling →
								if( pMem->wPos + pScrollInfo->wValue + (WORD)lVisible < pMem->wMonitor )
									pMem->wPos += pScrollInfo->wValue;
								// マルチファンクション不具合038修正 2007.04.27 zhangling ←
								else
									pMem->wPos = pMem->wMonitor - (WORD)lVisible;
								break;
						}
					}else{
					switch( pMem->nScrollValue ){
						case 0:
							if( pMem->wPos + (WORD)lVisible + (WORD)lVisible < pMem->wMonitor )
								pMem->wPos += (WORD)lVisible;
							else
								pMem->wPos = pMem->wMonitor - (WORD)lVisible;
							break;
						case 1:
							if( pMem->wPos + (lVisible/2) + (WORD)lVisible< pMem->wMonitor )
								pMem->wPos += (WORD)(lVisible/2);
							else
								pMem->wPos = pMem->wMonitor - (WORD)lVisible;
							break;
						case 2:
							if( pMem->wPos + pMem->nScrollRange + (WORD)lVisible < pMem->wMonitor )
								pMem->wPos += pMem->nScrollRange;
							else
								pMem->wPos = pMem->wMonitor - (WORD)lVisible;
							break;
					}
					}
					pMem->nChanged = 1;
					IPSSReadAndDraw(pHandle);
					break;
			}
			break;
		case IPPI_EVENT_HOT_KEY:
			break;
	}

	if( bFromParts && *lRet == 0 ){
		*lRet = 1;
	}

	return TRUE;
}

#ifdef _LINUX
BOOL LIG_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_PRECHECK:
		case IPPI_EVENT_SENDCMD:
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}

