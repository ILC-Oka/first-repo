// (h) TrendDraw.cpp
//		データログ部品の描画共通処理

/*
	データログ（トレンドグラフ）部品表示関数群
*/

#include "partscommoninclude.h"
#include "StructDataLog.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

///#define	TRENDDRAW_DEBUG_OPTION			1		/*強制的にｵﾌﾟｼｮﾝON*/
///#define	TRENDDRAW_DEBUG_PRINT			1		///< デバッグ用出力用

inline void noFunc_TrendDrawUtil(...){}

#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_TrendDrawUtil
#endif

/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );

//////////////////////////////////////////////////////////////////////////////
/**
* データログ部品用の矢印、アイコンを描画する\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	HWND				hWnd		I:ウィンドウハンドル
* @param	AGSWINDOW_SYS		agsGS		I:描画ハンドル
* @param	rect				*rBox		I:描画サイズ
* @param	BYTE				isUp		I:矢印、アイコン種別
* @param	WORD				wCol		I:描画色
*
* @return	無し
*
*/
void TrendDrawArrowBox(void* pHandle, HWND hWnd,AGSWINDOW_SYS *agsGS, RECT *rBox, BYTE isUp, WORD wCol)
{
	rect box;
	point	xyPoints[8];						// 矢印頂点座標
	poly	xyArrow;							// 矢印描画データ
	IPSS_CAPTION Cap;
	RECT rCap;


	rCap.left=rBox->left+1;
	rCap.right=rBox->right-1;
	rCap.top=rBox->top+1;
	rCap.bottom=rBox->bottom-1;

	if(rCap.left>rCap.right) rCap.left=rCap.right;
	if(rCap.top>rCap.bottom) rCap.top=rCap.bottom;

	box.Xmin = (short)rBox->left+1;
	box.Ymin = (short)rBox->top+1;
	box.Xmax = (short)rBox->right-1;
	box.Ymax = (short)rBox->bottom-1;

	if(box.Xmin>box.Xmax) box.Xmin=box.Xmax;
	if(box.Ymin>box.Ymax) box.Ymin=box.Ymax;

	WORD wHeight = box.Ymax - box.Ymin;	//矩形の高さ
	WORD wWidth = box.Xmax - box.Xmin;	//矩形の幅
	Cap.nCaptionAttrH=CAPTION_ATTR_CENTER;
	Cap.nCaptionOfstH=0;
	Cap.nCaptionAttrV=CAPTION_ATTR_CENTER;
	Cap.nCaptionOfstV=0;
	Cap.font.bFontColor=(BYTE)wCol;
	Cap.font.wFontStyle=FONT_STYLE_BOLD;
	Cap.font.nFontPoint=(short)(min(wHeight*0.9,wWidth/3));
#ifdef _LINUX
//	_stprintf((TCHAR*)Cap.font.szFontName,"Standard");
	_stprintf((TCHAR*)Cap.font.szFontName,"Rough");
#else
	_tcscpy(Cap.font.szFontName,_T("ＭＳゴシック"));
#endif

	// 矢印の座標設定
	xyArrow.num_pts	= 4;								// 矢印の頂点数
	xyArrow.pts		= xyPoints;							// 縁の頂点数
	switch(isUp){
		case UPARROW:
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 3-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymax - wHeight / 3-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymax - wHeight / 3-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 3-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case DOWNARROW:
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymax - wHeight / 3-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymin + wHeight / 3-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymin + wHeight / 3-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymax - wHeight / 3-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case DOUBLEUPARROW:
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 4-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymin + wHeight / 2-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymin + wHeight / 2-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 4-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 2-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymax - wHeight / 4-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymax - wHeight / 4-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 2-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case DOUBLEDOWNARROW:
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymax - wHeight / 4-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymin + wHeight / 2-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymin + wHeight / 2-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymax - wHeight / 4-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);

			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 2-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymin + wHeight / 4-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymin + wHeight / 4-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 2-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case LEFTARROW:
			xyPoints[0].X = box.Xmin + wWidth /3-1;
			xyPoints[0].Y = box.Ymin + wHeight /2;
			xyPoints[1].X = box.Xmax - wWidth /3-1;
			xyPoints[1].Y = box.Ymax - wHeight /4;
			xyPoints[2].X = box.Xmax - wWidth /3-1;
			xyPoints[2].Y = box.Ymin + wHeight /4-1;
			xyPoints[3].X = box.Xmin + wWidth /3-1;
			xyPoints[3].Y = box.Ymin + wHeight /2;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case START:
		case RIGHTARROW:
			xyPoints[0].X = box.Xmax - wWidth /3-1;
			xyPoints[0].Y = box.Ymax - wHeight /2;
			xyPoints[1].X = box.Xmin + wWidth /3-1;
			xyPoints[1].Y = box.Ymin + wHeight /4;
			xyPoints[2].X = box.Xmin + wWidth /3-1;
			xyPoints[2].Y = box.Ymax - wHeight /4-1;
			xyPoints[3].X = box.Xmax - wWidth /3-1;
			xyPoints[3].Y = box.Ymax - wHeight /2;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case DOUBLELEFTARROW:
			xyPoints[0].X = box.Xmin + wWidth /4-1;
			xyPoints[0].Y = box.Ymin + wHeight /2-1;
			xyPoints[1].X = box.Xmin + wWidth /2-1;
			xyPoints[1].Y = box.Ymin + wHeight /4-1;
			xyPoints[2].X = box.Xmin + wWidth /2-1;
			xyPoints[2].Y = box.Ymax - wHeight /4-1;
			xyPoints[3].X = box.Xmin + wWidth /4-1;
			xyPoints[3].Y = box.Ymin + wHeight /2-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			xyPoints[0].X = box.Xmin + wWidth /2-1;
			xyPoints[0].Y = box.Ymin + wHeight /2-1;
			xyPoints[1].X = box.Xmax - wWidth /4-1;
			xyPoints[1].Y = box.Ymax - wHeight /4-1;
			xyPoints[2].X = box.Xmax - wWidth /4-1;
			xyPoints[2].Y = box.Ymin + wHeight /4-1;
			xyPoints[3].X = box.Xmin + wWidth /2-1;
			xyPoints[3].Y = box.Ymin + wHeight /2-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case DOUBLERIGHTARROW:
			xyPoints[0].X = box.Xmax - wWidth /4+1;
			xyPoints[0].Y = box.Ymin + wHeight /2-1;
			xyPoints[1].X = box.Xmax - wWidth /2+1;
			xyPoints[1].Y = box.Ymin + wHeight /4-1;
			xyPoints[2].X = box.Xmax - wWidth /2+1;
			xyPoints[2].Y = box.Ymax - wHeight /4-1;
			xyPoints[3].X = box.Xmax - wWidth /4+1;
			xyPoints[3].Y = box.Ymin + wHeight /2-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			xyPoints[0].X = box.Xmin + wWidth /2+1;
			xyPoints[0].Y = box.Ymin + wHeight /2-1;
			xyPoints[1].X = box.Xmin + wWidth /4+1;
			xyPoints[1].Y = box.Ymin + wHeight /4-1;
			xyPoints[2].X = box.Xmin + wWidth /4+1;
			xyPoints[2].Y = box.Ymax - wHeight /4-1;
			xyPoints[3].X = box.Xmin + wWidth /2+1;
			xyPoints[3].Y = box.Ymin + wHeight /2-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case STOP:
			xyPoints[0].X = box.Xmin + wWidth/4 +1;
			xyPoints[0].Y = box.Ymin + wHeight/4+1;
			xyPoints[1].X = box.Xmax - wWidth/4 -1;
			xyPoints[1].Y = box.Ymin + wHeight/4+1;
			xyPoints[2].X = box.Xmax - wWidth/4 -1;
			xyPoints[2].Y = box.Ymax - wHeight/4-1;
			xyPoints[3].X = box.Xmin + wWidth/4 +1;
			xyPoints[3].Y = box.Ymax - wHeight/4-1;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case PAUSE:
			xyPoints[0].X = (short)(box.Xmin + (wWidth/10)*2 +1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/10)*2.5+1);
			xyPoints[1].X = (short)(box.Xmin + (wWidth/10)*4 +1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/10)*2.5+1);
			xyPoints[2].X = (short)(box.Xmin + (wWidth/10)*4 +1);
			xyPoints[2].Y = (short)(box.Ymax - (wHeight/10)*2.5-1);
			xyPoints[3].X = (short)(box.Xmin + (wWidth/10)*2 +1);
			xyPoints[3].Y = (short)(box.Ymax - (wHeight/10)*2.5-1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);

			xyPoints[0].X = (short)(box.Xmax - (wWidth/10)*2 -1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/10)*2.5+1);
			xyPoints[1].X = (short)(box.Xmax - (wWidth/10)*4 -1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/10)*2.5+1);
			xyPoints[2].X = (short)(box.Xmax - (wWidth/10)*4 -1);
			xyPoints[2].Y = (short)(box.Ymax - (wHeight/10)*2.5-1);
			xyPoints[3].X = (short)(box.Xmax - (wWidth/10)*2 -1);
			xyPoints[3].Y = (short)(box.Ymax - (wHeight/10)*2.5-1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case CLEAR:
#ifdef _LINUX
			{
			TCHAR	szWk[8];
			PPARTS_STRUCT_RUN pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);
			_stprintf(szWk,("CLR"));
			IPSSDrawCaptionEx(pHandle,hWnd,agsGS,&rCap,&Cap,szWk,&pMem->nFontNum[IPSSGetLanguageNum(pHandle)], -1 );	// 00.10.5 K.Konomi メモリリーク対策
			}
#else /* _LINUX */
			IPSSDrawCaption(pHandle,hWnd,agsGS,&rCap,&Cap,_T("CLR"));
#endif /* _LINUX */
			break;
		case LOGCLEAR:
#ifdef _LINUX
			{
			TCHAR	szWk[8];
			PPARTS_STRUCT_RUN pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);
			if(rCap.right-rCap.left < 30 || rCap.bottom-rCap.top < 30){	// 00.10.5 K.Konomi ボタンが小さい時アイコンに字が入りきらないため
				Cap.font.nFontPoint = 10;
				_stprintf(szWk,("C"));
			} else
				_stprintf(szWk,("LOG\nCLR"));
			IPSSDrawCaptionEx(pHandle,hWnd,agsGS,&rCap,&Cap,szWk,&pMem->nFontNum[IPSSGetLanguageNum(pHandle)], -1 );	// 00.10.5 K.Konomi メモリリーク対策
			}
#else /* OS9000 */
			IPSSDrawCaption(pHandle,hWnd,agsGS,&rCap,&Cap,_T("LOG\nCLR"));
#endif /* OS9000 */
			break;
		case SAVE:
			rect rTemp,rDraw;
			int nHeight,nWidth;

			rTemp.Xmin=box.Xmin+wWidth/6+1;
			rTemp.Xmax=box.Xmax-wWidth/6-1;
			rTemp.Ymin=box.Ymin+wHeight/6+1;
			rTemp.Ymax=box.Ymax-wHeight/6-1;

			nHeight=rTemp.Ymax-rTemp.Ymin;
			nWidth=rTemp.Xmax-rTemp.Xmin;

			rDraw.Xmin=rTemp.Xmin;
			rDraw.Xmax=rTemp.Xmax;
			rDraw.Ymin=rTemp.Ymax-nHeight/3;
			rDraw.Ymax=rTemp.Ymax;
			draw_oval(agsGS,&rDraw,ARROW_COLOR,wCol,wCol,FILL_PATTERN,agsREP);

			rDraw.Ymin=rTemp.Ymin+nHeight/6;
			rDraw.Ymax=rTemp.Ymax-nHeight/6;
			draw_rect(agsGS,&rDraw,-1,wCol,wCol,FILL_PATTERN,agsREP);

			rDraw.Ymin=rTemp.Ymin;
			rDraw.Ymax=rTemp.Ymin+nHeight/3;
			draw_oval(agsGS,&rDraw,ARROW_COLOR,wCol,wCol,FILL_PATTERN,agsREP);

			pen_color(agsGS,ARROW_COLOR);
			pen_size(agsGS,1,1);
			move_to(agsGS,rTemp.Xmin,rTemp.Ymin+nHeight/6);
			line_to(agsGS,rTemp.Xmin,rTemp.Ymax-nHeight/6);

			move_to(agsGS,rTemp.Xmax,rTemp.Ymin+nHeight/6);
			line_to(agsGS,rTemp.Xmax,rTemp.Ymax-nHeight/6);

			break;
		case CURSORRIGHT:
			xyPoints[0].X = (short)(box.Xmin + (wWidth/5)+1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/5)*2+1);
			xyPoints[1].X = (short)(box.Xmin + (wWidth/5)+1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/5)*3+1);
			xyPoints[2].X = (short)(box.Xmin + (wWidth/5)*3 +1);
			xyPoints[2].Y = (short)(box.Ymin + (wHeight/5)*3+1);
			xyPoints[3].X = (short)(box.Xmin + (wWidth/5)*3 +1);
			xyPoints[3].Y = (short)(box.Ymin + (wHeight/5)*2+1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);

			xyPoints[0].X = (short)(box.Xmin + (wWidth/5)*3+1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/5)+1);
			xyPoints[1].X = (short)(box.Xmin + (wWidth/5)*3+1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/5)*4+1);
			xyPoints[2].X = (short)(box.Xmin + (wWidth/5)*4 +1);
			xyPoints[2].Y = (short)(box.Ymin + (wHeight/5)*2.5+1);
			xyPoints[3].X = (short)(box.Xmin + (wWidth/5)*3 +1);
			xyPoints[3].Y = (short)(box.Ymin + (wHeight/5)+1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;

		case CURSORLEFT:
			xyPoints[0].X = (short)(box.Xmin + (wWidth/5)*2+1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/5)*2+1);
			xyPoints[1].X = (short)(box.Xmin + (wWidth/5)*2+1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/5)*3+1);
			xyPoints[2].X = (short)(box.Xmin + (wWidth/5)*4 +1);
			xyPoints[2].Y = (short)(box.Ymin + (wHeight/5)*3+1);
			xyPoints[3].X = (short)(box.Xmin + (wWidth/5)*4 +1);
			xyPoints[3].Y = (short)(box.Ymin + (wHeight/5)*2+1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);

			xyPoints[0].X = (short)(box.Xmin + (wWidth/5)+1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/5)*2.5+1);
			xyPoints[1].X = (short)(box.Xmin + (wWidth/5)*2+1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/5)*4+1);
			xyPoints[2].X = (short)(box.Xmin + (wWidth/5)*2 +1);
			xyPoints[2].Y = (short)(box.Ymin + (wHeight/5)+1);
			xyPoints[3].X = (short)(box.Xmin + (wWidth/5) +1);
			xyPoints[3].Y = (short)(box.Ymin + (wHeight/5)*2.5+1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case CURSORDOWN:
			xyPoints[0].X = (short)(box.Xmin + (wWidth/5)*2+1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/5)*1+1);
			xyPoints[1].X = (short)(box.Xmin + (wWidth/5)*2+1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/5)*3+1);
			xyPoints[2].X = (short)(box.Xmin + (wWidth/5)*3 +1);
			xyPoints[2].Y = (short)(box.Ymin + (wHeight/5)*3+1);
			xyPoints[3].X = (short)(box.Xmin + (wWidth/5)*3 +1);
			xyPoints[3].Y = (short)(box.Ymin + (wHeight/5)*1+1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);

			xyPoints[0].X = (short)(box.Xmin + (wWidth/5)+1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/5)*3+1);
			xyPoints[1].X = (short)(box.Xmin + (wWidth/5)*2.5+1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/5)*4+1);
			xyPoints[2].X = (short)(box.Xmin + (wWidth/5)*4 +1);
			xyPoints[2].Y = (short)(box.Ymin + (wHeight/5)*3+1);
			xyPoints[3].X = (short)(box.Xmin + (wWidth/5) +1);
			xyPoints[3].Y = (short)(box.Ymin + (wHeight/5)*3+1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case CURSORUP:
			xyPoints[0].X = (short)(box.Xmin + (wWidth/5)*2.5+1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/5)*1+1);
			xyPoints[1].X = (short)(box.Xmin + (wWidth/5)*1+1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/5)*2+1);
			xyPoints[2].X = (short)(box.Xmin + (wWidth/5)*4 +1);
			xyPoints[2].Y = (short)(box.Ymin + (wHeight/5)*2+1);
			xyPoints[3].X = (short)(box.Xmin + (wWidth/5)*2.5 +1);
			xyPoints[3].Y = (short)(box.Ymin + (wHeight/5)*1+1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);

			xyPoints[0].X = (short)(box.Xmin + (wWidth/5)*2+1);
			xyPoints[0].Y = (short)(box.Ymin + (wHeight/5)*2+1);
			xyPoints[1].X = (short)(box.Xmin + (wWidth/5)*2+1);
			xyPoints[1].Y = (short)(box.Ymin + (wHeight/5)*4+1);
			xyPoints[2].X = (short)(box.Xmin + (wWidth/5)*3 +1);
			xyPoints[2].Y = (short)(box.Ymin + (wHeight/5)*4+1);
			xyPoints[3].X = (short)(box.Xmin + (wWidth/5)*3 +1);
			xyPoints[3].Y = (short)(box.Ymin + (wHeight/5)*2+1);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case CURSOR1:
			xyPoints[0].X = (short)(box.Xmin + wWidth/2);
			xyPoints[0].Y = (short) box.Ymax;
			xyPoints[1].X = (short) box.Xmax;
			xyPoints[1].Y = (short)(box.Ymax - 7);
			xyPoints[2].X = (short) box.Xmin ;
			xyPoints[2].Y = (short)(box.Ymax - 7);
			xyPoints[3].X = (short)(box.Xmin + wWidth/2);
			xyPoints[3].Y = (short) box.Ymax;
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;
		case CURSOR2:
			xyPoints[0].X = (short) box.Xmin;
			xyPoints[0].Y = (short)(box.Ymin +  wHeight/2);
			xyPoints[1].X = (short)(box.Xmin + 7);
			xyPoints[1].Y = (short) box.Ymin ;
			xyPoints[2].X = (short)(box.Xmin + 7);
			xyPoints[2].Y = (short) box.Ymax;
			xyPoints[3].X = (short) box.Xmin ;
			xyPoints[3].Y = (short)(box.Ymin + wHeight/2);
			draw_poly(agsGS, &xyArrow, wCol, wCol, wCol, FILL_PATTERN, agsREP);
			break;

	}
	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* グラフのモニタ点にマーカを描画する\n
*
* @param	AGSWINDOW_SYS		agsGS		I:描画ハンドル
* @param	short				x			I:Ｘ座標
* @param	short				y			I:Ｙ座標
* @param	rect				*rBox		I:部品描画サイズ
* @param	LINE_ATTR			*pLine		I:線の属性
* @param	unsigned short		OrgCol		I:線の色（元の色）
*
* @return	無し
*
*/
void TrendDrawMark(AGSWINDOW_SYS *agsGS,short x,short y, RECT* rBox,LINE_ATTR* pLine,unsigned short OrgCol){
	unsigned short nSize;
	point Start,End;
	rect r;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	switch(pLine->nMarkerSize){
	case 0:
		nSize=8;
		break;
	case 1:
		nSize=4;
		break;
	case 2:
		nSize=2;
		break;
	}
	
	pen_color(agsGS,pLine->nMarkerCol);
	pen_dash(agsGS,0);
	switch(pLine->nMarkerType){
	case 0:
		break;
	case 1:
		set_rect(&r,x-nSize,y-nSize,x+nSize,y+nSize);
		if(r.Xmin>(short)rBox->right || r.Xmax<(short)rBox->left || r.Ymin>(short)rBox->bottom || r.Ymax<(short)rBox->top)
			return;
		draw_rect(agsGS,&r,pLine->nMarkerCol,0,0,-1,agsREP);
		break;
	case 2:
		set_rect(&r,x-nSize,y-nSize,x+nSize,y+nSize);
		if(r.Xmin>(short)rBox->right || r.Xmax<(short)rBox->left || r.Ymin>(short)rBox->bottom || r.Ymax<(short)rBox->top)
			return;
		draw_oval(agsGS,&r,pLine->nMarkerCol,0,0,-1,agsREP);
		break;
	case 3:
		Start.X=(short)x;
		Start.Y=(short)y+nSize;
		if(Start.Y>rBox->bottom) Start.Y=(short)(rBox->bottom-1);
		End.X=(short)x;
		End.Y=(short)y-nSize;
		if(End.Y<rBox->top) End.Y=(short)(rBox->top+1);
		move_to(agsGS,(short)Start.X,(short)Start.Y);
		line_to(agsGS,(short)End.X,(short)End.Y);
		Start.X=(short)x-nSize;
		if(Start.X<rBox->left) Start.X=(short)(rBox->left+1);
		Start.Y=(short)y;
		End.X=(short)x+nSize;
		if(End.X>rBox->right) End.X=(short)(rBox->right-1);
		End.Y=(short)y;
		move_to(agsGS,(short)Start.X,(short)Start.Y);
		line_to(agsGS,(short)End.X,(short)End.Y);
		break;
	case 4:
		Start.X=(short)x+nSize;
		Start.Y=(short)y+nSize;
		End.X=(short)x-nSize;
		End.Y=(short)y-nSize;
		move_to(agsGS,(short)Start.X,(short)Start.Y);
		line_to(agsGS,(short)End.X,(short)End.Y);

		Start.X=(short)x-nSize;
		Start.Y=(short)y+nSize;
		End.X=(short)x+nSize;
		End.Y=(short)y-nSize;
		move_to(agsGS,(short)Start.X,(short)Start.Y);
		line_to(agsGS,(short)End.X,(short)End.Y);
		break;
	default:
		break;
	}
	pen_color( agsGS, OrgCol );
}

//////////////////////////////////////////////////////////////////////////////
/**
* グラフの座標の算出処理\n
* 最大値、最小値、モニタ値、描画矩形サイズよりグラフをポイントする座標を求める\n
*
* @param	short			*pMem		I:データログ部品情報のポインタ
* @param	point			*pt			O:算出した座標
* @param	long			tmOff		I:ポイント対象の描画先頭時間からの経過時間
* @param	long			lDispTime	I:描画可能時間（グラフの時間軸スケール）
* @param	RECT			*rBox		I:描画範囲
* @param	NUM_NUM			*numrVal	I:モニタ結果
* @param	unsigned short	*nOffset	I:数値軸のオフセット
* @param	NUM_NUM_RUN		*numrMin	I:下限値値
* @param	NUM_NUM_RUN		*numrMax	I:上限値値
* @param	short			*nDrawOver	O:範囲外の時に上下限値の値とするか
* @param	long			*lVal		O:モニタ値
*
* @return	long :	表示先頭データ位置\n
*
* @todo 1.	2006.10.16 [APT06-040] 上下限の判定値がおかしくなる。
*
* @see	TrendDraw
*/
int	GetGraphPoint(short nDirection,point *pt,long tmOff, long lDispTime,
						  RECT *rBox,NUM_NUM *numrVal,unsigned short nOffset,
						  NUM_NUM_RUN *numrMin,NUM_NUM_RUN *numrMax,short nDrawOver,long *lVal)
{
	double	dVal,dMax,dMin,dOff;
	float	fVal;
	long	lWidth = 0;
	long	lHeight = 0;


	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	/* NS_V30_5180 2002.12.20 T.Shimizu */
	/* 最大値・最小値を間接指定時に値が未確定の場合は描画してはいけない     */
	/*   NSではdouble,floatは非正規化数で処理すると異常終了する [104:009]   */
	/*   double,floatを初期化しておく                                       */
	dVal = dMin = dMax = dOff = fVal = 0;
	if( (numrMin->nValid!=1) || (numrMax->nValid!=1) ){
		return -1;
	}

    if(numrVal->nValid != 1){ // APT20-41対応 2002-01-16 H.Ishii
            return -1;
    }

	if(lDispTime == 0){ return -1; }
	if( lDispTime >= 1000 * 1000 ){ //lDispTimeが大きいとｵｰﾊﾞｰﾌﾛｰするため,秒単位で計算を行う
		lDispTime /= 1000; tmOff /= 1000;
	}
	/* グラフ方向から幅と時間軸側の位置を求める */
	switch(nDirection){
	case 0:		/* D to U */
		lWidth = rBox->bottom - rBox->top;
		pt->Y = (short)(rBox->bottom-tmOff*lWidth/lDispTime);
		break;
	case 1:		/* U to D */
		lWidth = rBox->bottom - rBox->top;
		pt->Y = (short)(rBox->top+tmOff*lWidth/lDispTime);
		break;
	case 2:		/* L to R */
		lWidth = rBox->right - rBox->left;
		pt->X = (short)(rBox->left+tmOff*lWidth/lDispTime);
		break;
	case 3:		/* R to L */
		lWidth = rBox->right - rBox->left;
		pt->X = (short)(rBox->right-tmOff*lWidth/lDispTime);
		break;
	}
	/* 数値軸の値を取得 */
	switch(numrVal->nType){
		case DLOG_TYPE_SHORT:
			dVal = (double)numrVal->data.sData;
			*lVal = numrVal->data.sData;
			break;
		case DLOG_TYPE_WORD:
			dVal = (double)numrVal->data.wData;
			*lVal = numrVal->data.wData;
			break;
		case DLOG_TYPE_LONG:
			dVal = (double)numrVal->data.lData;
			*lVal = numrVal->data.lData;
			break;
		case DLOG_TYPE_ULONG:
			dVal = (double)numrVal->data.ulData;
			*lVal = numrVal->data.lData;
			break;
		case DLOG_TYPE_DOUBLE:
			dVal = numrVal->data.dData;
			fVal = (float)dVal;
			memcpy(lVal,&fVal,sizeof(long));
			break;
		case 7:					// float ariyoshi
			dVal = numrVal->data.fData;
			fVal = (float)dVal;
			memcpy(lVal,&fVal,sizeof(long));
			break;
		case DLOG_STOP_MARK:	// アイコンの停止
		case DLOG_START_MARK:	// タイミング入力の開始
		case DLOG_END_MARK:		// タイミング入力の停止
		default:
			return -1;
			break;
	}
	/* 数値軸の最小値を取得 */
	switch(numrMin->nType){
		case DLOG_TYPE_SHORT:
			dMin = (double)numrMin->data.sData;		// 2000.2.10 Bugfix
			break;
		case DLOG_TYPE_WORD:
			dMin = (double)numrMin->data.wData;		// 2000.2.10 Bugfix
			break;
		case DLOG_TYPE_LONG:
			dMin = (double)numrMin->data.lData;
			break;
		case DLOG_TYPE_ULONG:
			dMin = (double)numrMin->data.ulData;	// 2000.2.10 Bugfix
			break;
		case DLOG_TYPE_DOUBLE:
			dMin = numrMin->data.dData;
			break;
		case 7:					// float ariyoshi
			dMin = numrMin->data.fData;
			break;
	}
	/* 数値軸の最大値を取得 */
	switch(numrMax->nType){
		case DLOG_TYPE_SHORT:
			dMax = (double)numrMax->data.sData;		// 2000.2.10 Bugfix
			break;
		case DLOG_TYPE_WORD:
			dMax = (double)numrMax->data.wData;		// 2000.2.10 Bugfix
			break;
		case DLOG_TYPE_LONG:
			dMax = (double)numrMax->data.lData;
			break;
		case DLOG_TYPE_ULONG:
			dMax = (double)numrMax->data.ulData;	// 2000.2.10 Bugfix
			break;
		case DLOG_TYPE_DOUBLE:
			dMax = numrMax->data.dData;
			break;
		case 7:					// float ariyoshi
			dMax = numrMax->data.fData;
			break;
	}

	/* 表示範囲外かチェックする */
	if(dMax == dMin) {
		return -1;
	}
	if(dMax > dMin){
		dOff = dMax-dMin;
	} else {
		// 2002-02-08	Start	H.Ishii
		// APT20-300対応
		// MinとMaxが逆転したときは表示を行わない
		return -1;
		// 2002-02-08	End
	}
	if(!nDrawOver){		// 00.10.13 K.Konomi 表示位置でチェックすると誤差が有るので値でまずチェックしておく
		if(dVal < dMin || dVal > dMax){
			return -1;
		}
	}

	//todo 1. [APT06-040]2006.10.16 doubleで計算する。
	short nDispPos = 0;
	/* 表示可能なので数値軸の位置を求める */
	switch(nDirection){
	case 0:		/* D to U */
	case 1:		/* U to D */
		lWidth = rBox->right - rBox->left;
		//todo 1. [APT06-040]2006.10.16 直値での比較
		if( dVal > dMax ){
				pt->X = (short)rBox->right;
		}
		else if( dVal < dMin ){
				pt->X = (short)rBox->left+nOffset;
		}
		else{
			nDispPos = ( short )( ( dVal-dMin )*( double )lWidth/dOff );
			pt->X = ( short )( rBox->left + nDispPos + nOffset);
		}
		break;
	case 2:		/* L to R */
	case 3:		/* R to L */
		lHeight = rBox->bottom - rBox->top;
		//todo 1. [APT06-040]2006.10.16 直値での比較
		if( dVal > dMax ){
				pt->Y = (short)rBox->top;
		}
		else if( dVal < dMin ){
				pt->Y = (short)rBox->bottom-nOffset;
		}
		else{
			nDispPos = ( short )( ( dVal-dMin )*( double )lHeight/dOff );
			pt->Y = ( short )( rBox->bottom - nDispPos - nOffset );
		}
		break;
	}
	return 0;
}

/**
 * グラフのスケール決定処理 \n
 * 表示時間が24時間を超えている		→sec \n
 * 表示時間が24時間を超えている以内	→msec \n
 * @param	void*				pHandle		I : 部品ハンドル \n
 * @param	PPARTS_STRUCT_RUN	pMem		I : データログ部品情報のポインタ \n
 * @param	long				lDispTime	I : 表示時間(sec) \n
 * @param	time_t				tmOff		I : プロットする点の時間(sec) \n
 * @param	WORD				wtkOff		I : プロットする点の時間のティック値 \n
 * @param	WORD				wOldTick	I : 最古データのティック値 \n
 * @param	time_t				tmDispOld	I : 表示最古の時間(sec) \n
 * @param	long*				pOff		O : 表示最古からの経過時間( sec || msec ) \n
 * @param	long				pDispTime	O : 表示時間( sec || msec ) \n
 * @return	BOOL \n
 *								TRUE : 正常終了 \n
 *								FALSE: パラメータ異常 \n
 *
 * @see	DrawTrendGraph, DrawCsvGraph \n
 */
BOOL GetGraphScale( void* pHandle,
					   PPARTS_STRUCT_RUN pMem,
					   long lDispTime,
					   time_t tmOff,
					   WORD wtkOff,
					   WORD	wtkOld,
					   time_t tmDispOld,
					   long* pOff,
					   long* pDispTime )
{
	unsigned short	nCurLang;	///選択中の言語番号
	WORD			TimeFormat;	///時刻表示ﾌｫｰﾏｯﾄ番号

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================

	///ﾊﾟﾗﾒｰﾀﾁｪｯｸ
	if( !pHandle || !pMem || !pOff || !pDispTime ){
		return FALSE;
	}

	///表示時間が24時間を超えている場合secにする
	if( lDispTime > 24 * 60 * 60 ){
		*pOff = (long)(tmOff - tmDispOld);
		*pDispTime = lDispTime;
	///表示時間が24時間を超えていない場合msecにする
	}else{
		*pOff = ( (long)(tmOff - tmDispOld) ) * 1000 + wtkOff;			//[NSV3 Porting]
		*pDispTime = lDispTime * 1000;
		if( pMem->lggrad[0].nValid && pMem->nShowTime ){
			nCurLang = IPSSGetCurrentLanguage( pHandle );
			TimeFormat = pMem->pTimeFormat[nCurLang];
			///ｵﾌｾｯﾄ表示の場合ﾒﾓﾘ上にﾌﾟﾛｯﾄするために,最古ﾃﾞｰﾀのﾃｨｯｸ値分ｵﾌｾｯﾄをとる
			if( TimeFormat == 10 || TimeFormat == 11 ){
				*pOff -= wtkOld;
			}
		}
	}

	return TRUE;
}

/**
 * オフセット表示用文字列作成処理 \n
 * 経過時間が24時間を超えていれば"----"を返す. \n
 * @param	PPARTS_STRUCT_RUN	pMem		I : データログ部品情報のポインタ \n
 * @param	WORD				wTimeFormat I : 表示時刻フォーマット \n
 * @param	long				lDispTime	I : 表示時間 \n
 * @param	time_t				tmOld;		I : 最古の時間 \n
 * @param	time_t				tmDispOld	I : 表示最古の時間 \n
 * @param	short				nDivision	I : 分割数 \n
 * @param	short				nIndex		I : 位置 \n
 * @param	TCHAR*				pSpend		O : 経過時刻文字列 \n
 * @return	short \n
 *								!-1:経過時刻文字列長 \n
 *								-1 : パラメータ異常 \n
 *
 * @see	DrawTrendTime \n
 */
short GetSecFormat( void *pHandle,
					   PPARTS_STRUCT_RUN pMem,
					   WORD wTimeFormat,
					   long lDispTime,
					   time_t tmOld,
					   time_t tmDispOld,
					   short nDivision,
					   short nIndex,
					   TCHAR* pSpend )

{
	long tmTime;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	///ﾊﾟﾗﾒｰﾀﾁｪｯｸ
	if( !pMem || !pSpend ){
		return -1;
	}
	///ｵﾌｾｯﾄ表示形式ﾁｪｯｸ
	if( ( wTimeFormat != 10 ) && ( wTimeFormat != 11 ) ){
		return -1;
	}
	///指定位置の時間
	tmTime = (long)tmDispOld + ( (long)(lDispTime * nIndex / nDivision) );

	///24時間超えﾁｪｯｸ	
	if( tmTime - tmOld > ( 24 * 60 * 60 ) ){
		_stprintf( pSpend, ( wTimeFormat == 10 ) ? TIMEOVER_STRING_MSEC : TIMEOVER_STRING_SEC );
	}else{
		if( wTimeFormat == 10 ){
			tmTime = (long)(tmDispOld) * 1000 + ( lDispTime * 1000 * nIndex / nDivision );
			tmOld *= 1000;
		}
		_stprintf( pSpend, ("%d%s"), ( tmTime - tmOld ) , ( wTimeFormat == 10 ) ? ("ms") : ("s") );
	}

	return (short)_tcslen( pSpend );
}
/**
 * オフセット表示用文字列作成処理(電断・停止時ｸﾞﾗﾌ表示用) \n
 * 経過時間が24時間を超えていれば"----"を返す. \n
 * @param	PPARTS_STRUCT_RUN	pMem		I : データログ部品情報のポインタ \n
 * @param	WORD				wTimeFormat I : 表示時刻フォーマット \n
 * @param	time_t				tmOld;		I : 最古の時間 \n
 * @param	time_t				tmTime		I : 表示ログ時間 \n
 * @param	TCHAR*				pSpend		O : 経過時刻文字列 \n
 * @return	short \n
 *								!-1:経過時刻文字列長 \n
 *								-1 : パラメータ異常 \n
 *
 * @see	DateUpwardDisplay, DateDownDisplay, \n
 *		DateLeftToRightDisplay,DateRightToLeftDisplay \n
 */
short GetSecFormat4StopLogOpt(
								WORD				wTimeFormat,
								time_t				tmOld,
								time_t				tmTime,
								TCHAR *				pSpend
								)
{
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	///ﾊﾟﾗﾒｰﾀﾁｪｯｸ
	if (!pSpend) {
		return -1;
	}
	///ｵﾌｾｯﾄ表示形式ﾁｪｯｸ
	if ((wTimeFormat != 10) && (wTimeFormat != 11)) {
		return -1;
	}
	///24時間超えﾁｪｯｸ	
	if (tmTime - tmOld > (24 * 60 * 60)) {
		_stprintf( pSpend, ( wTimeFormat == 10 ) ? TIMEOVER_STRING_MSEC : TIMEOVER_STRING_SEC );
	}
	else {
		if (wTimeFormat == 10) {	/*msの場合は単位に合わせる*/
			tmTime *= 1000;
			tmOld *= 1000;
		}
		_stprintf( pSpend, _T("%d%s"), ( tmTime - tmOld ) , ( wTimeFormat == 10 ) ? UNIT_STRING_MSEC : UNIT_STRING_SEC );
	}
	return _tcslen( pSpend );
}

//////////////////////////////////////////////////////////////////////////////
/**
* 指定時刻の座標を検索する処理(エラーならすべてのグラフを調べる)\n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	PPANEL_DLOG_ITEM	pItem		I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	long				lDispTime	I:表示時間長
* @param	time_t				tmCursor	I:時刻データ
* @param	WORD				wtkCursor	I:Tick値
* @param	long				lHead		I:ロギングデータ位置
* @param	point				*pt			O:該当座標
*
* @return	BOOL TRUE:取得できた / FALSE:取得できなかった
*
* @see	EventParts
* @note 2004.06.21 [NSV6]時間軸ｶｰｿﾙ操作時、ﾛｷﾞﾝｸﾞ値がある場所に移動するように改善するため新規作
*/
BOOL GetCursorPoint(
	void				*pHandle,
	PARTS_STRUCT_RUN	*pMem,
	RECT				*prBox,
	PPANEL_DLOG_ITEM		pItem,
	PPANEL_DLOG_ITEM_RUN	pItemR,
	long				lDispTime,
	time_t				tmCursor,
	WORD				wtkCursor,
	long				lDispHead,
	point				*pt)
{
	int			nRet;			/* 戻り値 */

	long 	lDispTimeWK,lOff;
	long	lVal;			/* グラフポイントのモニタ値 */
	int		n;
	BOOL	bSuccess = FALSE;	/* 座標取得成功,失敗 */
	point	ptMax;				/* 座標 */


	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================

	if(pMem->nPaused && tmCursor > pMem->tmDispNew) return(FALSE);
	if(pMem->nPaused && tmCursor > pMem->tmPaused) return(FALSE);
	
	if( tmCursor < pMem->tmDispOld ) {
		return(FALSE);
	}

	/* GetPastScaleGraph()でGetGraphPointに渡す表示時間,経過時間を取得する */
	GetGraphScale( pHandle, pMem,
				   lDispTime,							/* 表示時間(i) */
				   tmCursor,  wtkCursor,				/* 指定時間(i) */
				   pMem->wtkOld,pMem->tmDispOld,		/* 表示最古時間(i) */
				   &lOff,&lDispTimeWK );				/* 表示時間(o) */
	
	/* 数値軸の指定がある場合は最大値・最小値を数値軸の値とする */
	for(n=0;n<pItem->nNum;n++){
		if( (pMem->pOption!=NULL) && pMem->pOption->nNumAxisUseScale ){
			nRet = GetGraphPoint(pMem->nDirection,&ptMax,lOff,lDispTimeWK,prBox,
				&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lDispHead*pItem->nNum+n)],pMem->LineProp[n].nOffset,		//[NSV3 Porting]
				&pMem->numrAxisDispMin,		/* 数値軸の最小値 */
				&pMem->numrAxisDispMax,		/* 数値軸の最大値 */
				pMem->nDrawOver,&lVal);
		}else{
			nRet = GetGraphPoint(pMem->nDirection,&ptMax,lOff,lDispTimeWK,prBox,
				&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[(lDispHead*pItem->nNum+n)],pMem->LineProp[n].nOffset,		//[NSV3 Porting]
				&pItemR->numrMin[n],&pItemR->numrMax[n],pMem->nDrawOver,&lVal);
		}
		/* 座標取得成功し,最新位置であれば座標を更新する */
		if( nRet >= 0 ){
			if( !bSuccess || 
				( ( pMem->nDirection == 0 ) && ( pt->Y <= ptMax.Y ) ) ||	// D to U
				( ( pMem->nDirection == 1 ) && ( pt->Y >= ptMax.Y ) ) ||	// U to D
				( ( pMem->nDirection == 2 ) && ( pt->X <= ptMax.X ) ) ||	// L to R
				( ( pMem->nDirection == 3 ) && ( pt->X >= ptMax.X ) ) ){	// R to L
				bSuccess = TRUE;
				memcpy( pt, &ptMax, sizeof( point ) );
			}
		}
	}
	
	return bSuccess;
}
//////////////////////////////////////////////////////////////////////////////
/**
* データログの時間軸カーソル操作処理 \n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	int					nType		I:スクロール操作（０：現在より過去に移動／１：現在より未来に移動／２：指定位置）
* @param	long				lPos		I:タッチ位置
* @param	bool				bSPU		I:SPUフラグ
*
* @return	BOOL TRUE:移動可能 / FALSE:移動なし
*
* @see	TrendDraw
* @note 2004.06.21 [NSV6]時間軸ｶｰｿﾙ操作時、ﾛｷﾞﾝｸﾞ値がある場所に移動するように改善するため新規作\n
*         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
*/
long GetTrendDrawTime(void *pHandle,PARTS_STRUCT_RUN *pMem,long *plDispTime,long *plLogTime,BOOL *bMustCheckRing,PPANEL_DLOG_ITEM pItem,PPANEL_DLOG_ITEM_RUN pItemR,BOOL bSPU );
BOOL TrendCursorScroll(
	void				*pHandle,
	PARTS_STRUCT_RUN	*pMem,
	RECT				*prBox,
	int					nType,
	long				lPos)
{

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================

	/* パラメータチェック */
	if( (pHandle==NULL) || (pMem==NULL) ){
		return (FALSE);
	}

	int			i,j,k;			/* カウンタ（ログデータ数） */
	int			lMax;			/* ログデータ数 */

	PPANEL_DLOG_RUN			pDlog;		/* データログ情報 */
	PPANEL_DLOG_ITEM		pItem;		/* グループ別のファイル設定 */
	PPANEL_DLOG_ITEM_RUN	pItemR;		/* グループ別の実行時設定   */

	BOOL		bMustCheckRing = FALSE;
	long		lDispTime;		/* 表示時間長 */
	long		lLogTime;		/* 表示可能時間長 */
	long		lDispHead;		/* 表示先頭データのテーブルインデックス位置 */
	long		lCursor=-1;		/* カーソル位置のテーブルインデックス位置 */
	long		lCursorPos;		/* ワーク用カーソル位置 */
	long		lCursorHead;	/* ワーク用カーソル位置のテーブルインデックス位置　*/
	time_t		tmCursor;					/* ｶｰｿﾙ位置の時間保持 */
	WORD		wtkCursor;					/* ｶｰｿﾙ位置のﾃｨｯｸ保持 */
	BOOL		bRing=FALSE;	// 表示ﾘﾝｸﾞﾌﾗｸﾞ

	point		ptMin,ptMax;	/* グラフ描画ポイント */

	pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	if( (pDlog==NULL) ){
		return (FALSE);
	}
	if( pMem->bGroupNo >= pDlog->head.lItemNum ){	/* ｸﾞﾙｰﾌﾟNoﾁｪｯｸ */
		return (FALSE);
	}

	//pItem = &pDlog->pItem[pMem->bGroupNo];
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
	if( pMem->bDispData ){
		pItemR = &pMem->pSaveData;
	}else{
		//pItemR = &pDlog->pItemR[pMem->bGroupNo];
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]
	}
	if(pItem==NULL || pItemR==NULL){				/* ｸﾞﾙｰﾌﾟNo別情報のﾁｪｯｸ */
		return (FALSE);
	}
	if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime)) == NULL){			//[NSV3 Porting]
		return (FALSE);
	}

	/* 表示用の各時間情報を設定する ======================================= */
	lDispHead = GetTrendDrawTime( pHandle, pMem, &lDispTime, &lLogTime,
									&bMustCheckRing, pItem, pItemR, pDlog->bSpuFlag  );
	/// 2004.12.16:APT04-146不具合修正(ﾘﾝｸﾞしている場合表示点数分から探す)
	if(pItemR->nRinged) bMustCheckRing=TRUE;
	lMax = (bMustCheckRing)? lDispTime:pItemR->lHead+1;

	if ( nType == 0 || nType == 3 ) {
		// 現在より前に移動
		lCursor=-1;
		lCursorHead = pMem->lCursorHead;
		if( nType == 0 ) { lCursorHead--; }
		/// 2004.12.16:APT04-146不具合修正(ﾘﾝｸﾞしている場合最初から探す)
		/// 表示時間軸スケール分ループし、ﾘﾝｸﾞしている場合はいろいろ考慮する
		if( lDispHead==pMem->lCursorHead ) {
			return (FALSE);	// 表示最古で止める
		}
		for(i=lCursorHead,j=0;j<lMax;i--,j++){
			if( !bMustCheckRing && i<lDispHead) {
				return (FALSE);			// 表示最古で止める
			} else {
				if( lDispHead<=i && i<pItem->lDispCnt ) {
					if( lDispHead>i ) {// 表示最古からﾛｸﾞ点数までの間中
						return (FALSE);	// 表示最古で止める
					}
				} else {				// 0～最新HEAD間
					if( i<0 ) {			// 表示最古からﾛｸﾞ点数までの間中
						i=(pItem->lDispCnt-1);	// 最終ﾛｸﾞから検索開始
					}
				}
			}

			if( ((pItemR->offsetwTick)) ) {			//[NSV3 Porting] changes related to DataLog
				tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];
				wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];
			} else  {
				tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];
				wtkCursor=0;
			}
			if( GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
								lDispTime, tmCursor,	wtkCursor,
								i,&ptMin) ) {
				pMem->lCursorHead=lCursor=i;
				if( ((pItemR->offsetwTick)) ) {		//[NSV3 Porting] changes related to DataLog
					pMem->tmCursor = tmCursor;
					pMem->wtkCursor = wtkCursor;
				} else  {
					pMem->tmCursor = tmCursor;
				}
				break;
			}
		}
	} else if( nType == 1 || nType == 4 ) {
		// 現在より後に移動
		lCursor=-1;
		lCursorHead = pMem->lCursorHead;
		if( nType == 1 ) { lCursorHead++; }
		/// 2004.12.16:APT04-146不具合修正(ﾘﾝｸﾞしている場合最初から探す)
		/// 表示時間軸スケール分ループし、ﾘﾝｸﾞしている場合はいろいろ考慮する
		if( pMem->lCursorHead<=pItemR->lHead ) {
			bRing=TRUE;
		}
		for(i=lCursorHead,j=0;j<lMax;i++,j++){
			if( !bMustCheckRing && i>=lMax ) {
				return (FALSE);			// 表示最新で止める
			} else {
				if( i==pItem->lDispCnt ) {
					i=0;				// 最終ﾛｸﾞを越えたら０から
					bRing=TRUE;
				} else {				// 0～最新HEAD間
					if( bRing && i>pItemR->lHead ) {			// 表示最古からﾛｸﾞ点数までの間中
						return (FALSE);	// 表示最新で止める
					}
				}
			}
			if( ((pItemR->offsetwTick)) ) {				//[NSV3 Porting] changes related to DataLog
					tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];
					wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];
			} else  {
					tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];			//[NSV3 Porting] changes related to DataLog
				wtkCursor=0;
			}
			if( GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
								lDispTime, tmCursor,	wtkCursor,
								i,&ptMin) ) {
				pMem->lCursorHead = lCursor= i;
				if( ((pItemR->offsetwTick)) ) {			//[NSV3 Porting] changes related to DataLog
					pMem->tmCursor = tmCursor;
					pMem->wtkCursor = wtkCursor;
				} else  {
					pMem->tmCursor = tmCursor;
				}
				break;
			}
		}
	} else if( nType == 2 ) {
		// 指定位置に移動
		lCursor=-1;
		lCursorPos = pMem->lwkCursorPos;
		lCursorHead = pMem->lCursorHead;
		tmCursor = pMem->tmCursor;
		if( ((pItemR->offsetwTick)) ) {			//[NSV3 Porting] changes related to DataLog
			wtkCursor = pMem->wtkCursor;
		}
		/// 2004.12.16:APT04-146不具合修正(ﾘﾝｸﾞしている場合最初から探す)
		/// 表示時間軸スケール分ループし、ﾘﾝｸﾞしている場合はいろいろ考慮する
		lMax = (bMustCheckRing)? pItem->lDispCnt:pItemR->lHead+1;
		for(i=lDispHead,j=0;j<lMax;i++,j++){
			if( !bMustCheckRing ) {
				if(i>=lMax ) {
					break;			// 表示最新で止める
				}
			} else {
				if( i==pItem->lDispCnt ) {
					i=0;				// 最終ﾛｸﾞを越えたら０から
					bRing=TRUE;
				} else {				// 0～最新HEAD間
					if( bRing && i>pItemR->lHead ) {			// 表示最古からﾛｸﾞ点数までの間中
						break;			// 表示最新で止める
					}
				}
			}

			if( !GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
								lDispTime, 
								((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i],	( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i] : 0,		//[NSV3 Porting] changes related to DataLog
								i,&ptMin) ) {
				continue;
			} 
			// 最終ﾃﾞｰﾀの情報保持
			if(pMem->nDirection < 2){		// D to U or U to D
				lCursorPos = ptMin.Y;
			} else {						// L to R or R to L
				lCursorPos = ptMin.X;
			}
			lCursorHead=i;
			tmCursor = pMem->tmCursor;
			if( ((pItemR->offsetwTick)) ) {			//[NSV3 Porting] changes related to DataLog
				wtkCursor = pMem->wtkCursor;
			}
			if( pMem->nDirection == 0 || pMem->nDirection == 3 ) {	// D to U or R to L
				if( pMem->lCursorPos > lCursorPos ) {	// 先頭より大きい位置なら先頭に移動
					break;
				}
			} else {									// U to D or L to R
				if( pMem->lCursorPos < lCursorPos ) {	// 先頭より小さい位置なら先頭に移動
					break;
				}
			}
			if( bMustCheckRing && (i+1)>=lMax ) {
				k=0;				// 最終ﾛｸﾞを越えたら０から
			} else {
				k=i+1;
			}
			if( k < lMax ) {
				if( !GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
									lDispTime, 
									((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[k],	( ((pItemR->offsetwTick)) ) ? ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[k] : 0,		//[NSV3 Porting] changes related to DataLog
									k,&ptMax) ) {
					continue;
				}
				if(pMem->nDirection < 2){
					if(pMem->nDirection == 1){		// U to D
						if( (ptMax.Y >= lPos) && (lPos >= ptMin.Y) ) {
							pMem->lCursorHead=lCursor=i;
							pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];			//[NSV3 Porting] changes related to DataLog
							if( ((pItemR->offsetwTick)) ) {pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];}		//[NSV3 Porting] changes related to DataLog
							break;
						}
					} else {						// D to U
						if( (ptMin.Y >= lPos) && (lPos >= ptMax.Y) ) {
							pMem->lCursorHead=lCursor=i;
							pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];			//[NSV3 Porting] changes related to DataLog
							if( ((pItemR->offsetwTick)) ) {pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];}		//[NSV3 Porting] changes related to DataLog
							break;
						}
					}
				} else {
					if(pMem->nDirection == 2){		// L to R
						if( (ptMax.X >= lPos) && (lPos >= ptMin.X) ) {
							pMem->lCursorHead=lCursor=i;
							pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];			//[NSV3 Porting] changes related to DataLog
							if( ((pItemR->offsetwTick)) ) {pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];}		//[NSV3 Porting] changes related to DataLog
							break;
						}
					} else {						// R to L
						if( (ptMin.X >= lPos) && (lPos >= ptMax.X) ) {
							pMem->lCursorHead=lCursor=i;
							pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i];			//[NSV3 Porting] changes related to DataLog
							if( ((pItemR->offsetwTick)) ) {pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[i];}		//[NSV3 Porting] changes related to DataLog
							break;
						}
					}
				}
			}
		}
		if( lCursor < 0 ) {
			pMem->lCursorPos=lCursorPos;
			pMem->lCursorHead=lCursorHead;
			pMem->tmCursor=tmCursor;
			if( ((pItemR->offsetwTick)) ) {			//[NSV3 Porting] changes related to DataLog
				pMem->wtkCursor=wtkCursor;
			}
		}
	///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24	
	}else if ( nType == 5 ){		///前ｽｸﾛｰﾙ
		///ｽｸﾛｰﾙ前のｶｰｿﾙ位置保持用
		long	lCursorHeadOrg;
		time_t	tmCursorOrg;
		WORD	wtkCursorOrg;
		///ｽｸﾛｰﾙ後のｶｰｿﾙ位置検索用
		long	lCursorHead;
		time_t	tmCursorScroll;		

		lCursorHeadOrg	= pMem->lCursorHead;
		tmCursorOrg		= pMem->tmCursor;
		wtkCursorOrg	= pMem->wtkCursor;

		lCursorHead		= pMem->lCursorHead;
		tmCursorScroll	= pMem->tmCursor - lPos;		///ｽｸﾛｰﾙ時間分ずらす

		///ｽｸﾛｰﾙ前のｶｰｿﾙ位置の時間から順にｽｸﾛｰﾙ後の時間と比較していき,
		///ｽｸﾛｰﾙ後のﾃﾞｰﾀ位置を特定する		
		for( i = pMem->lCursorHead, j = 0; j < lMax; i--, j++ ){
			if( !bMustCheckRing && i < lDispHead ){
				return FALSE;
			}else{
				if( i == pItem->lDispCnt ){
					i = 0;				// 最終ﾛｸﾞを越えたら０から
					bRing = TRUE;
				}else{				// 0～最新HEAD間
					if( bRing && i > pItemR->lHead ) {			// 表示最古からﾛｸﾞ点数までの間中
						return FALSE;	// 表示最新で止める
					}
				}
			}
			///ｽｸﾛｰﾙ後のｶｰｿﾙ位置の時間と,各ﾃﾞｰﾀ採取時間とを比較
			if( tmCursorScroll > ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] ){				//[NSV3 Porting]

				pMem->lCursorHead = lCursor = lCursorHead;
				if( ((pItemR->offsetwTick)) ){			//[NSV3 Porting] changes related to DataLog
					pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lCursorHead];			//[NSV3 Porting]
					pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lCursorHead];			//[NSV3 Porting]
				}else{
					pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lCursorHead];			//[NSV3 Porting]
					pMem->wtkCursor = 0;
				}

				///有効ﾃﾞｰﾀの場合ｶｰｿﾙを移動する
				if( GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
									lDispTime, pMem->tmCursor, pMem->wtkCursor,
									pMem->lCursorHead,&ptMin ) ) {
					break;
				///無効ﾃﾞｰﾀの場合,次のﾃﾞｰﾀ位置にｶｰｿﾙを移動する
				}else{					
					if( TrendCursorScroll( pHandle, pMem, prBox, 1, 0 ) ){
						return TRUE;
					}else{
						///ｶｰｿﾙを移動できるところがないため,ｶｰｿﾙ位置情報を元に戻す
						pMem->lCursorHead	= lCursorHeadOrg;
						pMem->tmCursor		= tmCursorOrg;
						pMem->wtkCursor		= wtkCursorOrg;
						return FALSE;
					}
				}
			}
			lCursorHead = i;
		}
	///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24	
	}else if ( nType == 6 ){		///後ｽｸﾛｰﾙ
		///ｽｸﾛｰﾙ前のｶｰｿﾙ位置保持用
		long	lCursorHeadOrg;
		time_t	tmCursorOrg;
		WORD	wtkCursorOrg;
		///ｽｸﾛｰﾙ後のｶｰｿﾙ位置検索用
		long	lCursorHead;
		time_t	tmCursorScroll;		

		lCursorHeadOrg	= pMem->lCursorHead;
		tmCursorOrg		= pMem->tmCursor;
		wtkCursorOrg	= pMem->wtkCursor;

		lCursorHead		= pMem->lCursorHead;
		tmCursorScroll	= pMem->tmCursor + lPos;		///ｽｸﾛｰﾙ時間分ずらす

		///ｽｸﾛｰﾙ前のｶｰｿﾙ位置の時間から順にｽｸﾛｰﾙ後の時間と比較していき,
		///ｽｸﾛｰﾙ後のﾃﾞｰﾀ位置を特定する		
		for( i = pMem->lCursorHead, j = 0; j < lMax; i++, j++ ){
			if( !bMustCheckRing ) {
				if(i>=lMax ) {
					break;			// 表示最新で止める
				}
			} else {
				if( i==pItem->lDispCnt ) {
					i=0;				// 最終ﾛｸﾞを越えたら０から
					bRing=TRUE;
				} else {				// 0～最新HEAD間
					if( bRing && i>pItemR->lHead ) {			// 表示最古からﾛｸﾞ点数までの間中
						break;			// 表示最新で止める
					}
				}
			}
			///ｽｸﾛｰﾙ後のｶｰｿﾙ位置の時間と,各ﾃﾞｰﾀ採取時間とを比較
			if( tmCursorScroll < ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] ){			//[NSV3 Porting]

				pMem->lCursorHead = lCursor = lCursorHead;
				if( ((pItemR->offsetwTick)) ){			//[NSV3 Porting] changes related to DataLog
					pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lCursorHead];			//[NSV3 Porting]
					pMem->wtkCursor = ((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lCursorHead];			//[NSV3 Porting]
				}else{
					pMem->tmCursor = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lCursorHead];			//[NSV3 Porting]
					pMem->wtkCursor = 0;
				}

				///有効ﾃﾞｰﾀの場合,このﾃﾞｰﾀ位置にｶｰｿﾙを移動する
				if( GetCursorPoint( pHandle,pMem,prBox,pItem,pItemR,
									lDispTime, pMem->tmCursor, pMem->wtkCursor,
									pMem->lCursorHead,&ptMin ) ) {
					break;
				///無効ﾃﾞｰﾀの場合,前のﾃﾞｰﾀ位置にｶｰｿﾙを移動する
				}else{					
					if( TrendCursorScroll( pHandle, pMem, prBox, 0, 0 ) ){
						return TRUE;
					}else{
						///ｶｰｿﾙを移動できるところがないため,ｶｰｿﾙ位置情報を元に戻す
						pMem->lCursorHead	= lCursorHeadOrg;
						pMem->tmCursor		= tmCursorOrg;
						pMem->wtkCursor		= wtkCursorOrg;
						return FALSE;
					}
				}
			}
			lCursorHead = i;
		}
	}

	if( lCursor < 0 ) {
		return (FALSE);
	}
	if(pMem->nDirection < 2){		// D to U or U to D
		pMem->lCursorPos = ptMin.Y;
	} else {						// L to R or R to L
		pMem->lCursorPos = ptMin.X;
	}
	return (TRUE);
}
//////////////////////////////////////////////////////////////////////////////
/**
* データログの時間軸カーソル位置設定処理 \n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	long				lTime		I:移動量（時間）
*
* @return	BOOL TRUE:移動可能 / FALSE:移動なし
*
* @see	TrendDraw
* @note 2004.07.01 [NSV6]時間軸ｶｰｿﾙ操作時、ﾛｷﾞﾝｸﾞ値がある場所に移動するように改善するため新規作
*/
BOOL SetTrendCursorDispPos(
	void				*pHandle,
	PARTS_STRUCT_RUN	*pMem,
	long				lTime)
{
	int	i;
	PPANEL_DLOG_RUN			pDlog;		/* データログ情報 */
	PPANEL_DLOG_ITEM		pItem;		/* グループ別のファイル設定 */
	PPANEL_DLOG_ITEM_RUN	pItemR;		/* グループ別の実行時設定   */

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================

	pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	if( (pDlog==NULL) ){
		return (FALSE);
	}
	if( pMem->bGroupNo >= pDlog->head.lItemNum ){	/* ｸﾞﾙｰﾌﾟNoﾁｪｯｸ */
		return (FALSE);
	}

	//pItem = &pDlog->pItem[pMem->bGroupNo];
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
	if( pMem->bDispData ){
		pItemR = &pMem->pSaveData;
	}else{
		//pItemR = &pDlog->pItemR[pMem->bGroupNo];
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]
	}
	if(pItem==NULL || pItemR==NULL){				/* ｸﾞﾙｰﾌﾟNo別情報のﾁｪｯｸ */
		return (FALSE);
	}
	if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime)) == NULL){			//[NSV3 Porting]
		return (FALSE);
	}

	pMem->nCursorSearch=4;		// 表示中更新で移動
	if(pMem->tmCursor + lTime > pMem->tmDataNew){
		pMem->tmCursor = pMem->tmDataNew;
	}else if(pMem->tmCursor + lTime < pMem->tmDataOld){
		pMem->tmCursor = pMem->tmDataOld;
	}else{
		pMem->tmCursor += lTime;
	}
	if(pItemR->nRinged){
		for(i=pItemR->lHead+1;i<pItem->lDispCnt;i++){
			if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] == pMem->tmCursor){			//[NSV3 Porting]
				pMem->lCursorHead = i;
				break;
			}
		}
	} else {
		for(i=0;i<=pItemR->lHead;i++){
			if(((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i] == pMem->tmCursor){			//[NSV3 Porting]
				pMem->lCursorHead = i;
				break;
			}
		}
	}

	return (TRUE);
}


//////////////////////////////////////////////////////////////////////////////
/**
* データログの時間軸カーソル位置設定処理 \n
*
* @param	void				*pHandle	I:部品ハンドル
* @param	PARTS_STRUCT_RUN	*pMem		I:データログ部品情報のポインタ
* @param	long				lTime		I:移動量（時間）
*
* @return	BOOL TRUE:移動可能 / FALSE:移動なし
*
* @see	TrendDraw
* @note 2004.07.01 [NSV6]時間軸ｶｰｿﾙ操作時、ﾛｷﾞﾝｸﾞ値がある場所に移動するように改善するため新規作
*/
int DTL_PNLConvBin2Bcd(WORD *wData,short nSign,short nFlag)
{
	WORD w,val,n[4];
	short s,nSignData;
	int i;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================

	nSignData = 1;
	if(nSign){
		s = (short)*wData;
		if(s < 0){
			nSignData = -1;
			w = (WORD)(s*(-1));
		} else {
			w = (WORD)s;
		}
	} else {
		w = *wData;
	}
	for(i=0;i<4;i++){
		n[i]=w%10;
		w/=10;
	}
	val = 0;
	for(i=0;i<4;i++){
		val *= 0x10;
		val += n[3-i];
	}
	if(nSign && nSignData == -1){
		if(nFlag & 1){	// MSB = sign
			if(val & 0x8000) return -1;		// error
			*wData = val | 0x8000;
		} else {	// 上位４ビットがsign
			if(val & 0xf000) return -1;		// error
			*wData = val | 0xf000;
		}
	} else {
		*wData = val;
	}
	return 0;
}

int DTL_PNLConvDBin2Bcd(ULONG *ulData,short nSign,short nFlag)
{
	ULONG w,val,n[8];
	long s,nSignData;
	int i;

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================

	nSignData = 1;
	if(nSign){
		s = (long)*ulData;
		if(s < 0){
			nSignData = -1;
			w = (ULONG)(s*(-1));
		} else {
			w = (ULONG)s;
		}
	} else {
		w = *ulData;
	}
	for(i=0;i<8;i++){
		n[i]=w%10;
		w/=10;
	}
	val = 0;
	for(i=0;i<8;i++){
		val *= 0x10;
		val += n[7-i];
	}
	if(nSign && nSignData == -1){
		if(nFlag & 1){	// MSB = sign
			if(val & 0x80000000) return -1;		// error
			*ulData = val | 0x80000000;
		} else {	// 上位４ビットがsign
			if(val & 0xf0000000) return -1;		// error
			*ulData = val | 0xf0000000;
		}
	} else {
		*ulData = val;
	}
	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* 電断・停止時ｸﾞﾗﾌ表示ｵﾌﾟｼｮﾝ取得処理 \n
*
* @param	void	*pHandle	I:部品ハンドル
*
* @return	BOOL	TRUE:ｵﾌﾟｼｮﾝON / FALSE:ｵﾌﾟｼｮﾝOFF
*
* @see	TrendDraw
* @note 2008.05.19 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
BOOL	IsGraph4StopLogOpt(void	*pHandle)
{
	PARTS_STRUCT_RUN		*pMem;			/*部品構造体*/
	PPANEL_DLOG_RUN			pDlog = NULL;	/*ﾃﾞｰﾀﾛｸﾞ情報*/
	PPANEL_DLOG_ITEM		pItem = NULL;	/*ｸﾞﾙｰﾌﾟ別のﾌｧｲﾙ設定*/
	BOOL					bRFALSE;
	/*引数ﾁｪｯｸ*/
	if (NULL == pHandle) {
		return FALSE;
	}

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	/*部品構造体,ﾃﾞｰﾀﾛｸﾞ情報取得*/
	pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	pMem  = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);
	if ((NULL == pDlog) || (NULL == pMem)) {
		return FALSE;
	}
	/*ｸﾞﾙｰﾌﾟNoﾁｪｯｸ*/
	if (pMem->bGroupNo >= pDlog->head.lItemNum) {
		return FALSE;
	}
	/*ｸﾞﾙｰﾌﾟ別のﾌｧｲﾙ設定取得*/
	//pItem = &pDlog->pItem[pMem->bGroupNo];
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
	if (NULL == pItem) {
		return FALSE;
	}
	/*ｵﾌﾟｼｮﾝﾁｪｯｸ*/
#ifdef TRENDDRAW_DEBUG_OPTION
	return TRUE;
#else	/*#if TRENDDRAW_DEBUG_OPTION*/
	if (pItem->nStopLogGraphOpt) {
		return TRUE;		/*ｵﾌﾟｼｮﾝON*/
	}
	else {
		return FALSE;		/*ｵﾌﾟｼｮﾝOFF*/
	}
#endif	/*#if TRENDDRAW_DEBUG_OPTION*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* 停止・開始ﾏｰｸﾛｸﾞﾃﾞｰﾀ判断処理 \n
*
* @param	PPANEL_DLOG_ITEM_RUN 	pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	long					lLogCnt		I:ﾛｸﾞ位置ｲﾝﾃﾞｯｸｽ \n
*
* @return	BOOL	TRUE:ﾏｰｸﾃﾞｰﾀ / FALSE:ﾏｰｸﾃﾞｰﾀではない
*
* @see	TrendDraw
* @note 2008.05.26 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
BOOL	IsMarkLogData(PPANEL_DLOG_ITEM_RUN	pItemR, long lLogCnt)
{
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	if (
		(((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[lLogCnt].nType == DLOG_STOP_MARK)	||	/*ｱｲｺﾝによる停止*/		//[NSV3 Porting]
		(((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[lLogCnt].nType == DLOG_START_MARK)	||	/*ｱﾄﾞﾚｽによる開始*/		//[NSV3 Porting]
		(((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[lLogCnt].nType == DLOG_END_MARK)			/*ｱﾄﾞﾚｽによる停止*/		//[NSV3 Porting]
	) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* 停止・開始ﾏｰｸCSVﾛｸﾞﾃﾞｰﾀ判断処理 \n
*
* @param	DLOG_CSV				*pDlog		I:CSV読出しデータ \n
* @param	long					lLogCnt		I:ﾛｸﾞ位置ｲﾝﾃﾞｯｸｽ \n
*
* @return	BOOL	TRUE:ﾏｰｸﾃﾞｰﾀ / FALSE:ﾏｰｸﾃﾞｰﾀではない
*
* @see	TrendDraw etc...
* @note 2008.06.11 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
BOOL	IsMarkCsvLogData(DLOG_CSV* pDlog, long lLogCnt)
{
	if (CSV_MARKDATA_TYPE == pDlog->pcType[lLogCnt]) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* 無効CSVﾛｸﾞﾃﾞｰﾀ判断処理 \n
*
* @param	DLOG_CSV				*pDlog		I:CSV読出しデータ \n
* @param	long					lLogCnt		I:ﾛｸﾞ位置ｲﾝﾃﾞｯｸｽ \n
*
* @return	BOOL	TRUE:無効ﾃﾞｰﾀ / FALSE:無効ﾃﾞｰﾀではない
*
* @see	TrendDraw etc...
* @note 2008.06.11 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
BOOL	IsInvalidCsvLogData(DLOG_CSV* pDlog, long lLogCnt)
{
	if (
		(CSV_LOGDATA_TYPE != pDlog->pcType[lLogCnt]) &&	/*数値*/
		(CSV_MARKDATA_TYPE != pDlog->pcType[lLogCnt])	/*停止・開始*/
		) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* グラフの時間軸スケールを秒単位で求める (キョーリ専用)
* @param	PPANEL_DLOG_ITEM		pItem		I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN 	pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	PARTS_STRUCT_RUN		*pMem,		I:データログ部品情報のポインタ \n
* @return	long :	時間軸スケール(秒) \n
* @see	GetTrendDrawTime4StopLogOpt
* @note 2008.06.05 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
long TimeAxisGraphScaleSeekSeconds(
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR,
									PARTS_STRUCT_RUN		*pMem
									)
{
	long		lDispTime = 0;		/* 表示時間長 */
	short		nDispPos = 0;
	/* グラフの時間軸スケールを描画単位で求める */
	if (pMem->addressDispTime.nType < TYPE_LOCAL) {		/* 定数 */
#ifdef _LINUX /* 以前のデータ互換用 (nType=TYPE_SHORTの場合あり) */
		if (pMem->addressDispTime.nType == TYPE_SHORT) {
			WORD wwk;
			wwk = pMem->addressDispTime.data.wData;
			pMem->addressDispTime.data.ulData = (ULONG)wwk;
		}
#endif /*OS9000*/
		switch(pMem->nTimeUnit){
		case 0:					/*sec*/
			lDispTime = pMem->addressDispTime.data.ulData;
			break;
		case 1:					/*min*/
			lDispTime = pMem->addressDispTime.data.ulData * 60;
			break;
		case 2:					/*hour*/
			lDispTime = pMem->addressDispTime.data.ulData * 3600;
			break;
		default:				/*ないはずではあるが、指定無しは秒と同等*/
			lDispTime = pMem->addressDispTime.data.ulData;
			break;
		}
	}
	else {												/* 間接指定 */
		/*間接指定の場合はﾃﾞﾌｫﾙﾄ値をとる*/
		/*lDispTime = 60;*/
		lDispTime = pMem->addressDispTime.data.ulData;
		switch (pMem->nTimeUnit) {
		case 0:				// sec
			break;
		case 1:				// min
			lDispTime *= 60;
			break;
		case 2:				// hour
			lDispTime *= 3600;
			break;
		}	
	}
	return lDispTime;
}

//////////////////////////////////////////////////////////////////////////////
/**
* ｻﾝﾌﾟﾘﾝｸﾞ周期を取得する
* @param	PPANEL_DLOG_ITEM		pItem		I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN 	pItemR		I:データログ設定情報(RUN専用設定) \n
* @return	long :	ｻﾝﾌﾟﾘﾝｸﾞ周期(秒)	 \n
* @see	GetTrendDrawTime4StopLogOpt
* @note	2008.06.10	[NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
long	GetLogSamplingTime(
							PPANEL_DLOG_ITEM		pItem,
							PPANEL_DLOG_ITEM_RUN	pItemR
							)
{
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	long	lInterval = 0;
	/*時間軸ｽｹｰﾙとｻﾝﾌﾟﾘﾝｸﾞ周期より表示点数を取得する*/
	if (pItem->nType == 1) 							{		/*ｲﾍﾞﾝﾄ毎の場合は周期を1秒*/
		lInterval = 1;
	}
	else {
		if ((pItem->lInterval % 10) && ((pItemR->offsetwTick))) {		/*0.5秒周期の場合は周期を1秒*/ //[NSV3 Porting] changes related to DataLog
			lInterval = 1;
		}
		else {
			/*10倍されて保存されているので、10で割る*/
			lInterval = (pItem->lInterval / 10);
		}
	}
	return(lInterval);
}

//////////////////////////////////////////////////////////////////////////////
/**
* 表示するｸﾞﾗﾌ点数を取得する
* @param	PPANEL_DLOG_ITEM		pItem		I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN 	pItemR		I:データログ設定情報(RUN専用設定) \n
* @param	long					lTimeScale	I:時間軸ｽｹｰﾙ(秒) \n
* @return	WORD :	ｸﾞﾗﾌ点数	 \n
* @see	GetTrendDrawTime4StopLogOpt
* @note	2008.06.05	[NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*							点数は、時間軸ｽｹｰﾙ/ｻﾝﾌﾟﾘﾝｸﾞ周期で取得する
*/
WORD	GetTimeAxisScaleDivision(
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR,
									long					lTimeScale
									)
{
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	WORD	wDiv = 0;
	/*時間軸ｽｹｰﾙとｻﾝﾌﾟﾘﾝｸﾞ周期より表示点数を取得する*/
	if (pItem->nType == 1) 							{		/*ｲﾍﾞﾝﾄ毎の場合は周期を1秒*/
		wDiv = (WORD)lTimeScale;
	}
	else {
		if ((pItem->lInterval % 10) && ((pItemR->offsetwTick))) {			/*0.5秒周期の場合は周期を1秒*/		//[NSV3 Porting] changes related to DataLog
			wDiv = (WORD)lTimeScale;
		}
		else {
			wDiv = (WORD)(lTimeScale / (pItem->lInterval / 10));
		}
	}
	return(wDiv);
}

//////////////////////////////////////////////////////////////////////////////
/**
* ｵﾌｾｯﾄ時間取得処理 \n
* 表示最古位置から指定位置までの有効点数を取得し、有効点数で経過時間を取得する
*
* @param	BOOL					bMustCheckRing	I:ﾘﾝｸﾞﾌﾗｸﾞ　TRUE：ﾘﾝｸﾞﾊﾞｯﾌｧ \n
* @param	PPANEL_DLOG_ITEM		pItem			I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN 	pItemR			I:データログ設定情報(RUN専用設定) \n
* @param	long					lDispHead		I:表示最古位置 \n
* @param	long					lSearchEnd		I:検索終了ﾛｸﾞﾃﾞｰﾀ位置 \n
* @param	long					lDispTime		I:時間軸スケール \n
* @param	long					lDivision		I:分割数 \n
* @param	time_t					*ptmOffset		O:ｵﾌｾｯﾄ日時 \n
*
* @return	short	0:成功
*					-1:ｴﾗｰ
*
* @see	GetTrendCursorScroll4StopLogOpt, DrawTrendCursor4StopLogOpt
* @note 2008.05.21 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
short	GetOffsetDateTime(
	BOOL					bMustCheckRing,
	PPANEL_DLOG_ITEM		pItem,
	PPANEL_DLOG_ITEM_RUN	pItemR,
	long					lDispHead,
	long					lSearchEnd,
	long					lDispTime,
	long					lDivision,
	time_t					*ptmOffset
)
{
	long		lEffective = 0;
	long		lTimeOffset = (long)(lDispTime / lDivision);	/*1分割当たりの単位時間*/
	/*表示最古位置と検索終了位置が同じなら検索しない*/
	if (lDispHead == lSearchEnd) {
		lEffective = 0;
	}
	else {
		/*有効点数取得*/
		lEffective = GetEffectiveLogDataCount(bMustCheckRing, pItem, pItemR, lDispHead + 1, lSearchEnd);
	}
	/*表示最古時間からのｵﾌｾｯﾄ時間取得*/
	*ptmOffset = lTimeOffset * lEffective;

	return(0);
}

//////////////////////////////////////////////////////////////////////////////
/**
* 有効ﾃﾞｰﾀ点数取得処理 \n
*
* @param	BOOL					bMustCheckRing	I:ﾘﾝｸﾞﾌﾗｸﾞ　TRUE：ﾘﾝｸﾞﾊﾞｯﾌｧ \n
* @param	PPANEL_DLOG_ITEM		pItem			I:データログ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN 	pItemR			I:データログ設定情報(RUN専用設定) \n
* @param	long					lSearchStart	I:検索開始ﾛｸﾞﾃﾞｰﾀ位置 \n
* @param	long					lSearchEnd		I:検索終了ﾛｸﾞﾃﾞｰﾀ位置 \n
*
* @return	long	有効ﾃﾞｰﾀ点数
*
* @see	GetTrendCursorScroll4StopLogOpt, DrawTrendCursor4StopLogOpt
* @note 2008.05.21 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
long	GetEffectiveLogDataCount(
	BOOL					bMustCheckRing,
	PPANEL_DLOG_ITEM		pItem,
	PPANEL_DLOG_ITEM_RUN	pItemR,
	long					lSearchStart,
	long					lSearchEnd
)
{
	long	i = 0, lCount = 0;
	long	lRingMax = 0, lMax = 0, lMaxTemp = 0;
	long	lStart = lSearchStart;
	/*開始指定位置ﾁｪｯｸ*/
	if (lSearchStart >= pItem->lDispCnt) {
		if (pItemR->nRinged) {
			lStart = 0;
		}
		else {
			return(0);
		}
	}
	else {
		lStart = lSearchStart;
	}
	/*最終ﾛｸﾞﾃﾞｰﾀ位置取得*/
	lMax = ( bMustCheckRing ) ? pItem->lDispCnt : pItemR->lHead + 1;
	lMaxTemp = lMax;
	/**/
	lRingMax = pItemR->lHead + 1;
	/*検索開始位置から終了位置までの有効ﾃﾞｰﾀ数取得*/
	for (i = lStart, lCount = 0; i < lMaxTemp; i++) {
		/*停止・開始ﾏｰｸﾃﾞｰﾀでないかﾁｪｯｸ*/
		if (!IsMarkLogData(pItemR, (long)(i * pItem->nNum))) {
			/*停止・開始ﾏｰｸﾃﾞｰﾀでないので、有効ﾃﾞｰﾀｶｳﾝﾄｲﾝｸﾘﾒﾝﾄ*/
			lCount++;
		}
		/*検索終了ﾃﾞｰﾀなら終了*/
		if (lSearchEnd == i) {
			break;
		}
		/*ﾛｸﾞﾃﾞｰﾀがﾘﾝｸﾞしている場合*/
		if (bMustCheckRing) {
			/*ﾛｸﾞﾃﾞｰﾀがﾘﾝｸﾞしている場合*/
			if (i == lMax - 1) {
				i = -1;
				if (lMaxTemp <= lRingMax) {
					break;
				}
				lMaxTemp = lRingMax;
			}
		}
	}
	return(lCount);
}

//////////////////////////////////////////////////////////////////////////////
/**
* 指定ﾃﾞｰﾀ位置から逆算して指定有効ﾃﾞｰﾀ数分のﾃﾞｰﾀ位置を取得する
* @param	long					lPos			I:検索開始ﾃﾞｰﾀ位置 \n
* @param	long					lEffectiveCnt	I:有効ﾃﾞｰﾀ数 \n
* @param	PPANEL_DLOG_ITEM		pItem			I:ﾃﾞｰﾀﾛｸﾞ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN	pItemR			I:ﾃﾞｰﾀﾛｸﾞ設定情報(RUN専用設定) \n
* @param	long *					plResultPos		O:ﾃﾞｰﾀ位置 \n
*
* @return	long :	データ位置\n
*
* @see	GetTrendDrawTime4StopLogOpt
*/
BOOL	GetEffectiveLogDataPos(
								long					lPos,
								long					lEffectiveCnt,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long *					plResultPos
								)
{
	BOOL	bRet = FALSE;
	long	i, j, lCount = 0, lStart = lPos;
	long	lMax = 0, lPosBack = -1;
	long	lResultPos = -1;
	/*引数ﾁｪｯｸ*/
	if ((NULL == pItem) || (NULL == pItemR)) {
		goto EXIT_GetEffectiveLogDataPos;
	}
	/*開始指定位置ﾁｪｯｸ*/
	if (lPos >= pItem->lDispCnt) {
		if (pItemR->nRinged) {
			lStart = 0;
		}
		else {
			lResultPos = pItem->lDispCnt - 1;
			goto EXIT_GetEffectiveLogDataPos;
		}
	}
	else {
		lStart = lPos;
	}
	/*最終ﾛｸﾞﾃﾞｰﾀ位置取得*/
	if (pItemR->nRinged) {
		if (pItemR->lHead + 1 < pItem->lDispCnt) {
			lMax = pItemR->lHead + 1;
		}
		else {
			lMax = 0;
		}
	}
	else {
		lMax = 0;
	}
	/*指定から遡ってﾁｪｯｸ*/
	for (i = lStart, j = 0, lCount = 0; j < pItem->lDispCnt; i--) {
		if (0 <= i) {
			/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
			if (!IsMarkLogData(pItemR, (i * pItem->nNum))) {
				/*有効ﾃﾞｰﾀ数ｶｳﾝﾄｱｯﾌﾟ*/
				lCount += 1;
				/*有効ﾃﾞｰﾀ位置保存*/
				lPosBack = i;
				/*指定有効ﾃﾞｰﾀ数ﾁｪｯｸ*/
				if (lEffectiveCnt == lCount) {
					/*指定された有効ﾃﾞｰﾀ数分みつけたので処理終了*/
					lResultPos = i;
					bRet = TRUE;
					break;
				}
			}
			/*参照ﾃﾞｰﾀ数ｶｳﾝﾄｱｯﾌﾟ*/
			j++;
		}
		/*最古ﾛｸﾞﾁｪｯｸ*/
		if (lMax == i) {	/*指定数分見つからなかった*/
			if (0 <= lPosBack) {
				lResultPos = lPosBack;
			}
			else {
				lResultPos = i;
			}
			break;
		}
		/*次回参照先ﾁｪｯｸ*/
		if (0 >= i) {
			/*ﾘﾝｸﾞﾁｪｯｸ*/
			if (pItemR->nRinged) {
				i = pItem->lDispCnt;	/*ﾘﾝｸﾞ時はﾃﾞｰﾀ末尾*/
			}
			else {
				/*ﾛｷﾞﾝｸﾞﾃﾞｰﾀ先頭*/
				if (0 <= lPosBack) {
					lResultPos = lPosBack;
				}
				else {
					lResultPos = 0;
				}
				break;
			}
		}
	}
EXIT_GetEffectiveLogDataPos:;
	/*戻す値を設定*/
	if (NULL != plResultPos) {
		*plResultPos = lResultPos;
	}
	return(bRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
* 指定ﾃﾞｰﾀ位置から指定有効ﾃﾞｰﾀ数分未来のﾃﾞｰﾀ位置を取得する
* @param	long					lPos			I:検索開始ﾃﾞｰﾀ位置 \n
* @param	long					lEffectiveCnt	I:有効ﾃﾞｰﾀ数 \n
* @param	long					lMaxPos			I:検索終了ﾃﾞｰﾀ位置 \n
* @param	PPANEL_DLOG_ITEM		pItem			I:ﾃﾞｰﾀﾛｸﾞ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN	pItemR			I:ﾃﾞｰﾀﾛｸﾞ設定情報(RUN専用設定) \n
* @param	long *					plResultPos		O:ﾃﾞｰﾀ位置 \n
*
* @return	long :	データ位置\n
*
* @see	GetTrendDrawTime4StopLogOpt
*/
BOOL	GetEffectiveLogDataPosUpper(
									long					lPos,
									long					lEffectiveCnt,
									long					lMaxPos,
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR,
									long *					plResultPos
									)
{
	BOOL	bRet = FALSE;
	long	i, j, lCount = 0, lStart = lPos;
	long	lMax = 0, lPosBack = -1;
	long	lResultPos = -1;
	/*引数ﾁｪｯｸ*/
	if ((NULL == pItem) || (NULL == pItemR)) {
		goto EXIT_GetEffectiveLogDataPosUpper;
	}
	/*開始指定位置ﾁｪｯｸ*/
	if (lPos >= pItem->lDispCnt) {
		if (pItemR->nRinged) {
			lStart = 0;
		}
		else {
			lResultPos = pItem->lDispCnt - 1;
			goto EXIT_GetEffectiveLogDataPosUpper;
		}
	}
	else {
		lStart = lPos;
	}
	/*最終ﾛｸﾞﾃﾞｰﾀ位置取得*/
	lMax = lMaxPos;
	/*指定から順に未来方向にﾁｪｯｸ*/
	for (i = lStart, j = 0, lCount = 0; j < pItem->lDispCnt; i++) {
		if (i < pItem->lDispCnt) {
			/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
			if (!IsMarkLogData(pItemR, (i * pItem->nNum))) {
				/*有効ﾃﾞｰﾀ数ｶｳﾝﾄｱｯﾌﾟ*/
				lCount += 1;
				/*有効ﾃﾞｰﾀ位置保存*/
				lPosBack = i;
				/*指定有効ﾃﾞｰﾀ数ﾁｪｯｸ*/
				if (lEffectiveCnt == lCount) {
					/*指定された有効ﾃﾞｰﾀ数分みつけたので処理終了*/
					lResultPos = i;
					bRet = TRUE;
					break;
				}
			}
			/*参照ﾃﾞｰﾀ数ｶｳﾝﾄｱｯﾌﾟ*/
			j++;
		}
		/*最新ﾛｸﾞﾁｪｯｸ*/
		if (lMax == i) {	/*指定数分見つからなかった*/
			if (0 <= lPosBack) {
				lResultPos = lPosBack;
			}
			else {
				lResultPos = i;
			}
			break;
		}
		/*次回参照先ﾁｪｯｸ*/
		if (i == (pItem->lDispCnt - 1)) {
			/*ﾘﾝｸﾞﾁｪｯｸ*/
			if (pItemR->nRinged) {
				i = -1;		/*ﾘﾝｸﾞ時はﾃﾞｰﾀ末尾*/
			}
			else {
				/*ﾛｷﾞﾝｸﾞﾃﾞｰﾀ末尾*/
				if (0 <= lPosBack) {
					lResultPos = lPosBack;
				}
				else {
					lResultPos = (pItem->lDispCnt - 1);
				}
				break;
			}
		}
	}
EXIT_GetEffectiveLogDataPosUpper:;
	/*戻す値を設定*/
	if (NULL != plResultPos) {
		*plResultPos = lResultPos;
	}

	return(bRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
* 指定ﾃﾞｰﾀ位置から逆算して指定有効ﾃﾞｰﾀ数分のﾃﾞｰﾀ位置を取得する
* @param	long					lPos			I:検索開始ﾃﾞｰﾀ位置 \n
* @param	time_t					tmSearch		I:検索する日時 \n
* @param	PPANEL_DLOG_ITEM		pItem			I:ﾃﾞｰﾀﾛｸﾞ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN	pItemR			I:ﾃﾞｰﾀﾛｸﾞ設定情報(RUN専用設定) \n
* @param	long *					plResultPos		O:ﾃﾞｰﾀ位置 \n
*
* @return	long :	データ位置\n
*
* @see	GetTrendDrawTime4StopLogOpt
*/
BOOL	GetLogDataPosByDateTime(
								long					lPos,
								time_t					tmSearch,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long *					plResultPos
								)
{
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR macro for address fetching from datalog shared memory
	//========================================================================================
	BOOL	bRet = FALSE;
	long	i, j;
	long	lMax = 0;
	long	lResultPos = -1;
	/*引数ﾁｪｯｸ*/
	if ((NULL == pItem) || (NULL == pItemR)) {
		goto EXIT_GetLogDataPosByDateTime;
	}
	/*最終ﾛｸﾞﾃﾞｰﾀ位置取得*/
	if (pItemR->nRinged) {
		if (pItemR->lHead + 1 < pItem->lDispCnt) {
			lMax = pItemR->lHead + 1;
		}
		else {
			lMax = 0;
		}
	}
	else {
		lMax = 0;
	}
	/*指定から遡ってﾁｪｯｸ*/
	for (i = lPos, j = 0; j < pItem->lDispCnt; i--) {
		if (0 <= i) {
			/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
			if (!IsMarkLogData(pItemR, (i * pItem->nNum))) {
				/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
				if (tmSearch == ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[i]) {		//[NSV3 Porting]
					/*指定された日時ﾃﾞｰﾀをみつけたので処理終了*/
					lResultPos = i;
					bRet = TRUE;
					break;
				}
			}
			/*参照ﾃﾞｰﾀ数ｶｳﾝﾄｱｯﾌﾟ*/
			j++;
		}
		/*最古ﾛｸﾞﾁｪｯｸ*/
		if (lMax == i) {	/*見つからなかった*/
			lResultPos = i;
			break;
		}
		/*次回参照先ﾁｪｯｸ*/
		if (0 >= i) {
			/*ﾘﾝｸﾞﾁｪｯｸ*/
			if (pItemR->nRinged) {
				i = pItem->lDispCnt;	/*ﾘﾝｸﾞ時はﾃﾞｰﾀ末尾*/
			}
			else {
				/*ﾛｷﾞﾝｸﾞﾃﾞｰﾀ先頭*/
				lResultPos = 0;
				break;
			}
		}
	}
EXIT_GetLogDataPosByDateTime:;
	/*戻す値を設定*/
	if (NULL != plResultPos) {
		*plResultPos = lResultPos;
	}
	return(bRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
* CSVﾃﾞｰﾀの有効ﾃﾞｰﾀ点数取得処理 \n
*
* @param	DLOG_CSV				*pDlog			I:CSV読出しデータ \n
* @param	long					lSearchStart	I:検索開始ﾛｸﾞﾃﾞｰﾀ位置 \n
* @param	long					lSearchEnd		I:検索終了ﾛｸﾞﾃﾞｰﾀ位置 \n
*
* @return	long	有効ﾃﾞｰﾀ点数
*
* @see	GetTrendCursorScroll4StopLogOpt, DrawTrendCursor4StopLogOpt
* @note 2008.05.21 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善のため新規作成
*/
long	GetEffectiveLogDataCountFromCsv(
										DLOG_CSV	*pDlog,
										long		lSearchStart,
										long		lSearchEnd
										)
{
	long	i = 0, lCount = 0;
	long	lRingMax = 0, lMax = 0, lMaxTemp = 0;
	long	lStart = lSearchStart, lEnd = pDlog->lLogCnt - 1;
	/*引数ﾁｪｯｸ*/
	if (NULL == pDlog) {
		goto EXIT_GetEffectiveLogDataCountFromCsv;
	}
	if ((NULL == pDlog->pcType) || (NULL == pDlog->pSaveTime)) {
		goto EXIT_GetEffectiveLogDataCountFromCsv;
	}
	if (0 >= pDlog->lLogCnt) {
		goto EXIT_GetEffectiveLogDataCountFromCsv;
	}
	/*開始指定位置ﾁｪｯｸ*/
	if (lSearchStart >= pDlog->lLogCnt) {
		lStart = pDlog->lLogCnt - 1;
	}
	if (lStart < 0) {
		lStart = 0;
	}
	else {
		lStart = lSearchStart;
	}
	/*終了指定位置ﾁｪｯｸ*/
	if (lSearchEnd >= pDlog->lLogCnt) {
		lEnd = pDlog->lLogCnt - 1;
	}
	if (lEnd < 0) {
		lEnd = 0;
	}
	else {
		lEnd = lSearchEnd;
	}
	/*指定位置ﾁｪｯｸ*/
	if (lStart > lEnd) {
		goto EXIT_GetEffectiveLogDataCountFromCsv;
	}
	/*検索開始位置から終了位置までの有効ﾃﾞｰﾀ数取得*/
	for (i = lStart, lCount = 0; i < pDlog->lLogCnt; i++) {
		/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
		if (!IsMarkCsvLogData(pDlog, i)) {
			/*停止・開始ﾏｰｸﾃﾞｰﾀでないので、有効ﾃﾞｰﾀｶｳﾝﾄｲﾝｸﾘﾒﾝﾄ*/
			lCount++;
		}
		/*検索終了ﾃﾞｰﾀなら終了*/
		if (lEnd == i) {
			break;
		}
	}
EXIT_GetEffectiveLogDataCountFromCsv:;
	return(lCount);
}

//////////////////////////////////////////////////////////////////////////////
/**
* CSVﾃﾞｰﾀの指定ﾃﾞｰﾀ位置から逆算して指定有効ﾃﾞｰﾀ数分のﾃﾞｰﾀ位置を取得する
* @param	long					lPos			I:検索開始ﾃﾞｰﾀ位置 \n
* @param	long					lEffectiveCnt	I:有効ﾃﾞｰﾀ数 \n
* @param	DLOG_CSV				*pDlog			I:CSV読出しデータ \n
* @param	long *					plResultPos		O:ﾃﾞｰﾀ位置 \n
*
* @return	long :	データ位置\n
*
* @see	GetTrendDrawTime4StopLogOpt
*/
BOOL	GetEffectiveLogDataPosFromCsv(
										long					lPos,
										long					lEffectiveCnt,
										DLOG_CSV				*pDlog,
										long *					plResultPos
										)
{
	BOOL	bRet = FALSE;
	long	i, j, lCount = 0, lStart = lPos;
	long	lMax = 0, lPosBack = -1;
	long	lResultPos = -1;
	/*引数ﾁｪｯｸ*/
	if (NULL == pDlog) {
		goto EXIT_GetEffectiveLogDataPosFromCsv;
	}
	if ((NULL == pDlog->pcType) || (NULL == pDlog->pSaveTime)) {
		goto EXIT_GetEffectiveLogDataPosFromCsv;
	}
	if (0 >= pDlog->lLogCnt) {
		goto EXIT_GetEffectiveLogDataPosFromCsv;
	}
	/*開始指定位置ﾁｪｯｸ*/
	if (lPos >= pDlog->lLogCnt) {
		lStart = pDlog->lLogCnt - 1;
	}
	else if (lPos < 0) {
		lStart = 0;
	}
	else {
		lStart = lPos;
	}
	/*指定から遡ってﾁｪｯｸ*/
	for (i = lStart, j = 0, lCount = 0; i >= 0; i--) {
		/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
		if (!IsMarkCsvLogData(pDlog, i)) {
			/*有効ﾃﾞｰﾀ数ｶｳﾝﾄｱｯﾌﾟ*/
			lCount += 1;
			/*有効ﾃﾞｰﾀ位置保存*/
			lPosBack = i;
			/*指定有効ﾃﾞｰﾀ数ﾁｪｯｸ*/
			if (lEffectiveCnt == lCount) {
				/*指定された有効ﾃﾞｰﾀ数分みつけたので処理終了*/
				lResultPos = i;
				bRet = TRUE;
				break;
			}
			/*参照ﾃﾞｰﾀ数ｶｳﾝﾄｱｯﾌﾟ*/
			j++;
		}
		/*最古ﾛｸﾞﾁｪｯｸ*/
		if (0 == i) {	/*指定数分見つからなかった*/
			if (0 <= lPosBack) {
				lResultPos = lPosBack;
			}
			else {
				lResultPos = i;
			}
			break;
		}
	}
EXIT_GetEffectiveLogDataPosFromCsv:;
	/*戻す値を設定*/
	if (NULL != plResultPos) {
		*plResultPos = lResultPos;
	}
	return(bRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
* CSVﾃﾞｰﾀの指定ﾃﾞｰﾀ位置から指定有効ﾃﾞｰﾀ数分未来のﾃﾞｰﾀ位置を取得する
* @param	long					lPos			I:検索開始ﾃﾞｰﾀ位置 \n
* @param	long					lEffectiveCnt	I:有効ﾃﾞｰﾀ数 \n
* @param	long					lMaxPos			I:検索終了ﾃﾞｰﾀ位置 \n
* @param	DLOG_CSV				*pDlog			I:CSV読出しデータ \n
* @param	long *					plResultPos		O:ﾃﾞｰﾀ位置 \n
*
* @return	long :	データ位置\n
*
* @see	GetTrendDrawTime4StopLogOpt
*/
BOOL	GetEffectiveLogDataPosUpperFromCsv(
											long					lPos,
											long					lEffectiveCnt,
											long					lMaxPos,
											DLOG_CSV				*pDlog,
											long *					plResultPos
											)
{
	BOOL	bRet = FALSE;
	long	i, j, lCount = 0, lStart = lPos, lEnd = lMaxPos;
	long	lPosBack = -1;
	long	lResultPos = -1;
	/*引数ﾁｪｯｸ*/
	if (NULL == pDlog) {
		goto EXIT_GetEffectiveLogDataPosUpperFromCsv;
	}
	if ((NULL == pDlog->pcType) || (NULL == pDlog->pSaveTime)) {
		goto EXIT_GetEffectiveLogDataPosUpperFromCsv;
	}
	if (0 >= pDlog->lLogCnt) {
		goto EXIT_GetEffectiveLogDataPosUpperFromCsv;
	}
	/*開始指定位置ﾁｪｯｸ*/
	if (lPos >= pDlog->lLogCnt) {
		lStart = pDlog->lLogCnt - 1;
	}
	if (lStart < 0) {
		lStart = 0;
	}
	else {
		lStart = lPos;
	}
	/*終了指定位置ﾁｪｯｸ*/
	if (lMaxPos >= pDlog->lLogCnt) {
		lEnd = pDlog->lLogCnt - 1;
	}
	if (lEnd < 0) {
		lEnd = 0;
	}
	else {
		lEnd = lMaxPos	;
	}
	/*指定位置ﾁｪｯｸ*/
	if (lStart > lEnd) {
		goto EXIT_GetEffectiveLogDataPosUpperFromCsv;
	}
	/*検索開始位置から終了位置までの有効ﾃﾞｰﾀ数取得*/
	for (i = lStart, lCount = 0; i < pDlog->lLogCnt; i++) {
		/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
		if (!IsMarkCsvLogData(pDlog, i)) {
			/*有効ﾃﾞｰﾀ数ｶｳﾝﾄｱｯﾌﾟ*/
			lCount += 1;
			/*有効ﾃﾞｰﾀ位置保存*/
			lPosBack = i;
			/*指定有効ﾃﾞｰﾀ数ﾁｪｯｸ*/
			if (lEffectiveCnt == lCount) {
				/*指定された有効ﾃﾞｰﾀ数分みつけたので処理終了*/
				lResultPos = i;
				bRet = TRUE;
				break;
			}
			/*参照ﾃﾞｰﾀ数ｶｳﾝﾄｱｯﾌﾟ*/
			j++;
		}
		/*最新ﾛｸﾞﾁｪｯｸ*/
		if (lEnd == i) {	/*指定数分見つからなかった*/
			if (0 <= lPosBack) {
				lResultPos = lPosBack;
			}
			else {
				lResultPos = i;
			}
			break;
		}
	}
EXIT_GetEffectiveLogDataPosUpperFromCsv:;
	/*戻す値を設定*/
	if (NULL != plResultPos) {
		*plResultPos = lResultPos;
	}

	return(bRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
* CSVﾃﾞｰﾀの指定ﾃﾞｰﾀ位置から逆算して指定有効ﾃﾞｰﾀ数分のﾃﾞｰﾀ位置を取得する
* @param	long					lPos			I:検索開始ﾃﾞｰﾀ位置 \n
* @param	time_t					tmSearch		I:検索する日時 \n
* @param	DLOG_CSV				*pDlog			I:CSV読出しデータ \n
* @param	long *					plResultPos		O:ﾃﾞｰﾀ位置 \n
*
* @return	long :	データ位置\n
*
* @see	GetTrendDrawTime4StopLogOpt
*/
BOOL	GetLogDataPosByDateTimeFromCsv(
										long					lPos,
										time_t					tmSearch,
										DLOG_CSV				*pDlog,
										long *					plResultPos
										)
{
	BOOL	bRet = FALSE;
	long	i;
	long	lStart = 0;
	long	lResultPos = -1;
	/*引数ﾁｪｯｸ*/
	if (NULL == pDlog) {
		goto EXIT_GetLogDataPosByDateTimeFromCsv;
	}
	if ((NULL == pDlog->pcType) || (NULL == pDlog->pSaveTime)) {
		goto EXIT_GetLogDataPosByDateTimeFromCsv;
	}
	if (0 >= pDlog->lLogCnt) {
		goto EXIT_GetLogDataPosByDateTimeFromCsv;
	}
	/*検索開始位置ﾁｪｯｸ*/
	if (lPos >= pDlog->lLogCnt) {
		lStart = pDlog->lLogCnt - 1;
	}
	else if (lPos < 0) {
		lStart = 0;
	}
	else {
		lStart = lPos;
	}
	/*指定から遡ってﾁｪｯｸ*/
	for (i = lStart; i >= 0; i--) {
		/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
		if (!IsMarkCsvLogData(pDlog, i)) {
			/*停止・開始ﾏｰｸﾃﾞｰﾀﾁｪｯｸ*/
			if (tmSearch == pDlog->pSaveTime[i]) {
				/*指定された日時ﾃﾞｰﾀをみつけたので処理終了*/
				lResultPos = i;
				bRet = TRUE;
				break;
			}
		}
	}
EXIT_GetLogDataPosByDateTimeFromCsv:;
	/*戻す値を設定*/
	if (NULL != plResultPos) {
		*plResultPos = lResultPos;
	}
	return(bRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
* 最新有効ﾃﾞｰﾀ位置取得処理 \n
*
* @param	long					lMaxPos		I:検索終了ﾃﾞｰﾀ位置 \n
* @param	PPANEL_DLOG_ITEM		pItem,		I:ﾃﾞｰﾀﾛｸﾞ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN	pItemR,		I:ﾃﾞｰﾀﾛｸﾞ設定情報(RUN専用設定) \n
*
* @return	long	最新有効ﾃﾞｰﾀ位置
*
* @see	EventParts
* @note 2008.05.26 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善 新規作成
*/
long	GetNewEffectiveLogDataPos(
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR
									)
{
	long	lResult = -1;
	/*最新ﾛｸﾞ位置から有効ﾃﾞｰﾀ確認*/
	if (!GetEffectiveLogDataPos(pItemR->lHead, 1, pItem, pItemR, &lResult)) {
		lResult = -1;
	}
	return(lResult);
}

//////////////////////////////////////////////////////////////////////////////
/**
* 最古有効ﾃﾞｰﾀ位置取得処理 \n
*
* @param	PPANEL_DLOG_ITEM		pItem,		I:ﾃﾞｰﾀﾛｸﾞ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN	pItemR,		I:ﾃﾞｰﾀﾛｸﾞ設定情報(RUN専用設定) \n
*
* @return	long	最古有効ﾃﾞｰﾀ位置
*
* @see	EventParts
* @note 2008.05.26 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善 新規作成
*/
long	GetOldEffectiveLogDataPos(
									long					lMaxPos,
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR
									)
{
	long	lResult = -1, lPos = 0;
	if (pItemR->nRinged) {
		if (pItemR->lHead + 1 < pItem->lDispCnt) {
			lPos = pItemR->lHead + 1;
		}
		else {
			lPos = 0;
		}
	}
	else {
		lPos = 0;
	}
	/*最古ﾛｸﾞ位置から有効ﾃﾞｰﾀ確認*/
	if (!GetEffectiveLogDataPosUpper(lPos, 1, lMaxPos, pItem, pItemR, &lResult)) {
		lResult = -1;
	}
	return(lResult);
}

//////////////////////////////////////////////////////////////////////////////
/**
* ｶｰｿﾙ位置ﾃﾞｰﾀ･日時通知処理 \n
*
* @param	void					*pHandle,	I:部品ﾊﾝﾄﾞﾙ \n
* @param	PARTS_STRUCT_RUN		*pMem,		I:データログ部品情報のポインタ \n
* @param	PPANEL_DLOG_ITEM		pItem,		I:ﾃﾞｰﾀﾛｸﾞ設定情報(NSD設定) \n
* @param	PPANEL_DLOG_ITEM_RUN	pItemR,		I:ﾃﾞｰﾀﾛｸﾞ設定情報(RUN専用設定) \n
* @param	time_t					tmCursor,	I:ｶｰｿﾙ位置日時 \n
* @param	WORD					wtkCursor,	I:ｶｰｿﾙ位置日時ﾃｨｯｸ値 \n
* @param	long					nIndex		I:ｶｰｿﾙ位置日時ﾃｨｯｸ値 \n
*
* @return	long	有効ﾃﾞｰﾀ点数
*
* @see	DrawTrendCursor, DrawTrendCursor4StopLogOpt
* @note 2008.05.26 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善 共通関数化
*/
void NotificationCursorValue(
							void					*pHandle,
							PARTS_STRUCT_RUN		*pMem,
							PPANEL_DLOG_ITEM		pItem,
							PPANEL_DLOG_ITEM_RUN	pItemR,
							time_t					tmCursor,
							WORD					wtkCursor,
							long					nIndex
							)
{
	BOOL		bValid = 0;
	int			m = 0;
	short		sData = 0;					/* 数値データ転送用(符号付き1word) */
	WORD		wData = 0;					/* 数値データ転送用(符号なし1word) */
	DWORD		dwData = 0;					/* 数値データ転送用(符号付き/符号なし2word) */
	long		lPoints = 0;				/* 転送するデータのCH数 */
	void*		pVal = NULL;				/* 転送するデータのポインタ */

	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStopMonitorControl(pHandle, (MONITOR_MASK|SBSW_MASK|USUAL_MONITOR_SLOW) );
	
	///ｶｰｿﾙ位置の日時,時刻を転送 2004.06.02 start
	if( pMem->nOption && pMem->pOption && pMem->pOption->nTimeDataSend ){
		///前回と時間が異なる場合のみ転送
		if( tmCursor != pMem->tmCursorOld || wtkCursor != pMem->wtkCursorOld ){
			SYSTEMTIME		stTime;
			WORD			wWK;
			BYTE*			p;

			IPSSTimeToSystemTime( ( time_t* )&tmCursor, &stTime );

			///ｵﾌｾｯﾄ形式で転送
			if( pMem->pOption->nOffsetTimeTrans ){			
				if( ( tmCursor > pMem->tmDataOld ) && ( wtkCursor - pMem->wtkOld ) < 0 ){ tmCursor--; }
				stTime.wHour			= ( tmCursor - pMem->tmDataOld ) / 60 / 60 % 24;
				stTime.wMinute			= ( tmCursor - pMem->tmDataOld ) / 60 % 60;
				stTime.wSecond			= ( tmCursor - pMem->tmDataOld ) % 60;
				stTime.wMilliseconds	= abs( wtkCursor - pMem->wtkOld );
				///時刻表示で転送
			}else{
				///IPSSTimeToSystemTime()では,msは「0」にｾｯﾄされるので個別にｾｯﾄする			
				stTime.wMilliseconds	= wtkCursor;
			}
			///BCD/BINを考慮		
			p = ( BYTE* )&stTime;
			for( int i = 0; i < sizeof( SYSTEMTIME ) / 2; i++ ){
				IPSSCnvIndirectBcdBin( pHandle, TYPE_DATALOGCUR, CNVTYPE_BIN2BCD, p + i * sizeof( WORD ) );
			}
			///日付,曜日の順で転送するため入れ替える
			wWK = stTime.wDayOfWeek;
			stTime.wDayOfWeek = stTime.wDay;
			stTime.wDay = wWK;

			IPSSSetMemData( pHandle, &pMem->pOption->addressTranTime, ( void* )&stTime, sizeof( SYSTEMTIME ) / 2, 0, CHECK_CHANNEL, false );
			///ｶｰｿﾙ位置の日時,時刻を転送 2004.06.02 end
		}
	}
	///ｶｰｿﾙ位置の前回位置時間を更新
	pMem->tmCursorOld = tmCursor;
	pMem->wtkCursorOld = wtkCursor;
	/// todo 4. [NSV6.02]値比較ﾛｼﾞｯｸ見直し
	bValid = FALSE;
	for (m = 0; m < pItem->nNum; m++) {
		if (pMem->LineProp[m].nDraw==0) continue;
		if (pMem->CheckTb[m].nValid == -1 ) {
			/* 初回書き込み実施 */
			pMem->CheckTb[m].lVal = pMem->findTb[m][nIndex].lVal;
			pMem->CheckTb[m].nValid = pMem->findTb[m][nIndex].nValid;
		}
		else {
			/* データが有効でも無効でも比較 */
			if( pMem->CheckTb[m].lVal == pMem->findTb[m][nIndex].lVal ) {
				/* 前回と同じ値 */
				continue;
			}
			else {
				/* 前回値と違う値なので書き込み実施 */
				pMem->CheckTb[m].lVal = pMem->findTb[m][nIndex].lVal;
				pMem->CheckTb[m].nValid = pMem->findTb[m][nIndex].nValid;
			}
		}
		bValid = TRUE;
	}
	/// [NSV6.02]1本でも値が有効であれば有効とする(仕様調整が必要)
	short nValidOld;
	short nValid=0;
	for (m = 0; m < pItem->nNum; m++) {
		if (pMem->LineProp[m].nDraw == 0) continue;
		if (pMem->CheckTb[m].nValid) {
			nValid=1;
			break;
		}
	}
	IPSSSetNumrData( pHandle, &pMem->addressBitDev, &pMem->numrBitDev, TYPE_NON );
	if( IPSSIsNumrData( &pMem->numrBitDev, (void*)&nValidOld ) ){
		if( nValid != nValidOld ){
			if ( IPSSSetMemData( pHandle, &pMem->addressBitDev, &nValid, 1, 0, CHECK_BOOL, false ) == -1 ){
				goto Exit_NotificationCursorValue;
			}
		}
	}
	if (!bValid) {
		/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
		goto Exit_NotificationCursorValue;
	}

	pVal = (void *)malloc((sizeof(long)*pItem->nNum));
	if (!pVal) {
		goto Exit_NotificationCursorValue;
	}
	BYTE *pBuf;
	pBuf = (BYTE*)pVal;
	lPoints = 0;
	for(m=0;m<pItem->nNum;m++){
		if(pMem->LineProp[m].nDraw==0) continue;
		/* NSV6 数値ﾃﾞｰﾀ転送
		ｶｰｿﾙ位置の値はlong型で保持されている
		これを格納形式に変換して通知する		*/
		switch( pItem->data[m].nDataFormat ){
		case 0:		/* INT(符号付き1word) */
			sData = ( short )pMem->CheckTb[m].lVal;
			memcpy( pBuf, &sData, sizeof( short ) );
			pBuf+=sizeof(short);
			lPoints += 1;
			break;
		case 1:		/* UINT(符号無し1word) */
			wData = ( WORD )pMem->CheckTb[m].lVal;
			memcpy( pBuf, &wData, sizeof( WORD ) );
			pBuf+=sizeof(WORD);
			lPoints += 1;
			break;
		case 2:		/* DINT(符号付き2word) */
			memcpy( &dwData, &pMem->CheckTb[m].lVal, sizeof( DWORD ) );
#ifdef _LINUX
			dwData = (((dwData >> 16) & 0xffffL) | ((dwData & 0xffffL) << 16));
#endif
			memcpy( pBuf, &dwData, sizeof( DWORD ) );
			pBuf+=sizeof(DWORD);
			lPoints += 2;
			break;
		case 3:		/* UDINT(符号付き2word) */
			memcpy( &dwData, &pMem->CheckTb[m].lVal, sizeof( DWORD ) );
#ifdef _LINUX
			dwData = (((dwData >> 16) & 0xffffL) | ((dwData & 0xffffL) << 16));
#endif
			memcpy( pBuf, &dwData, sizeof( DWORD ) );
			pBuf+=sizeof(DWORD);
			lPoints += 2;
			break;
		case 4:		/* real(float) */
			memcpy( &dwData, &pMem->CheckTb[m].lVal, sizeof( DWORD ) );
#ifdef _LINUX
			dwData = (((dwData >> 16) & 0xffffL) | ((dwData & 0xffffL) << 16));
#endif
			memcpy( pBuf, &dwData, sizeof( DWORD ) );
			pBuf+=sizeof(DWORD);
			lPoints += 2;
			break;
		case 5:		/* BCD(符号無し1word) */
			wData = (WORD)pMem->CheckTb[m].lVal;
			if( DTL_PNLConvBin2Bcd( &wData, 0, 0 ) ){
				goto Exit_NotificationCursorValue;
			}
			memcpy( pBuf, &wData, sizeof( WORD ) );
			pBuf+=sizeof(WORD);
			lPoints += 1;
			break;
		case 6:		/* BCD(符号無し2word) */
			dwData = pMem->CheckTb[m].lVal;
			if( DTL_PNLConvDBin2Bcd( &dwData, 0, 0 ) ){
				goto Exit_NotificationCursorValue;
			}
#ifdef _LINUX
			dwData = (((dwData >> 16) & 0xffffL) | ((dwData & 0xffffL) << 16));
#endif
			memcpy( pBuf, &dwData, sizeof( DWORD ) );
			pBuf+=sizeof(DWORD);
			lPoints += 2;
			break;
		case 7:		/* BCD1(符号付き1word) 最上位桁 Fが符号 */
			sData = ( short )pMem->CheckTb[m].lVal;
			memcpy( &wData, &sData, sizeof( WORD ) );
			if( DTL_PNLConvBin2Bcd( &wData, 1, 0 ) ){
				goto Exit_NotificationCursorValue;
			}
			memcpy( pBuf, &wData, sizeof( WORD ) );
			pBuf+=sizeof(WORD);
			lPoints += 1;
			break;
		case 8:		/* BCD1(符号付き2word) 最上位桁 Fが符号 */
			memcpy( &dwData, &pMem->CheckTb[m].lVal, sizeof( DWORD ) );
			if( DTL_PNLConvDBin2Bcd( &dwData, 1, 0 ) ){
				goto Exit_NotificationCursorValue;
			}
#ifdef _LINUX
			dwData = (((dwData >> 16) & 0xffffL) | ((dwData & 0xffffL) << 16));
#endif
			memcpy( pBuf, &dwData, sizeof( DWORD ) );
			pBuf+=sizeof(DWORD);
			lPoints += 2;
			break;
		case 9:		/* BCD2(符号付き1word) 最上位1bitが符号 */
			sData = ( short )pMem->CheckTb[m].lVal;
			memcpy( &wData, &sData, sizeof( WORD ) );
			if( DTL_PNLConvBin2Bcd( &wData, 1, 1 ) ){
				goto Exit_NotificationCursorValue;
			}
			memcpy( pBuf, &wData, sizeof( WORD ) );
			pBuf+=sizeof(WORD);
			lPoints += 1;
			break;
		case 10:	/* BCD2(符号付き2word) 最上位1bitが符号 */
			memcpy( &dwData, &pMem->CheckTb[m].lVal, sizeof( DWORD ) );
			if( DTL_PNLConvDBin2Bcd( &dwData, 1, 1 ) ){
				goto Exit_NotificationCursorValue;
			}
#ifdef _LINUX
			dwData = (((dwData >> 16) & 0xffffL) | ((dwData & 0xffffL) << 16));
#endif
			memcpy( pBuf, &dwData, sizeof( DWORD ) );
			pBuf+=sizeof(DWORD);
			lPoints += 2;
			break;
		}
	}
	IPSSSetMemData( pHandle, &pMem->addressTranDev, pVal, lPoints, 0, ERROR_DATATYPE, false );

Exit_NotificationCursorValue:;
	if (NULL != pVal) {
		free(pVal);
	}
	/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(全てのﾓﾆﾀ開始)
	PNLStartMonitorControl(pHandle, (MONITOR_MASK|USUAL_MONITOR_MASK|SBSW_MASK) );
}
