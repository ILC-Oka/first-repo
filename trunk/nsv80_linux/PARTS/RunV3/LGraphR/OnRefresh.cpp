// @(h) OnRefresh.cpp

/*
	折れ線グラフ部品表示（RUN用）
*/

#include "partscommoninclude.h"
#define LGRAPH_RUN
#include "StructLGraph.h"
#include "LGraph.h"

//==========================================================
// NSV3 Porting : delay library added for macro zooming planio 538
//==========================================================
#ifdef _LINUX
	#include <unistd.h>
#endif


#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define UpLeftCol	15
#define DownRightCol	0
#ifdef _LINUX /* OS-9では0～253までしか使用できない */
#define BackCol1	253
#else
#define BackCol1	254
#endif
#define BackCol2	7
#define CAPTION_ATTR_CENTER         0           //  中央 
#define CAPTION_ATTR_TOP            1           //  上寄せ 
#define CAPTION_ATTR_BOTTOM         2           //  下 
#define CAPTION_ATTR_LEFT           1           //  左 
#define CAPTION_ATTR_RIGHT          2           //  右 
#define FONT_STYLE_NORMAL           0x0000      //  標準 
#define FONT_STYLE_ITALIC           0x0001      //  斜体 
#define FONT_STYLE_BOLD             0x0002      //  太字 

//////////////////////////////////////////////////////////
//
//部品描画
//
//////////////////////////////////////////////////////////
//
//部品描画
//
#define		ARROW_COLOR			0			// 矢印の表示色
#define		FILL_PATTERN		0			// 塗込みパーターン（全般）
#define		UPARROW				0
#define		DOWNARROW			1
#define		DOUBLEUPARROW		2
#define		DOUBLEDOWNARROW		3
#define		LEFTARROW			4
#define		RIGHTARROW			5
#define		DOUBLELEFTARROW		6
#define		DOUBLERIGHTARROW	7
#define		SAVE				8

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示表示）
//
// 機能		:	レベル表示表示
//
// 返り値	:	無し
//
// 機能説明	:	レベル表示のメモリと各レンジの表示
//
static short PNLConvBcd2Bin(WORD wBCD,short nSign,short nFlag, short *fErr)
{
	short i,n[4]={0},nVal,nMinus,nKeta;
	WORD wOrg;

	*fErr = 1;
	wOrg = wBCD;
	nFlag &= 1;
	nMinus = 1;
	if(wBCD & 0x8000){
		if(nSign){
			if(!nFlag){		/* 最上位4bit=fが符号 */
				if((wBCD & 0xf000) == 0xf000){
					wBCD &= 0xfff;
					nMinus = -1;
				}
			} else {
				wBCD &= 0x7fff;
				nMinus = -1;
			}
		}
	}
	nKeta = 4;
	
	for(i=0;i<4;i++){
		n[i] = wBCD & 0xf;
		if(n[i]>9){
			if( i < nKeta )
				return -1;
			else
				break;
		}
		wBCD >>= 4;
	}
	nVal = 0;
	for(i=3;i>=0;i--)
		nVal = nVal*10+n[i];
	*fErr = 0;
	if(nSign && nMinus == -1) return -nVal;
	return nVal;

}

static long PNLConvDBcd2Bin(unsigned long ulBCD,short nSign,short nFlag,short *fErr)
{
	short i,n[8]={0};
	unsigned long ulOrg;
	long lVal,lMinus,nKeta;

	*fErr = 1;
	ulOrg = ulBCD;
	nFlag &= 1;
	lMinus = 1;
	if(ulBCD & 0x80000000){
		if(nSign){
			if(!nFlag){		/* 最上位4bitが符号 */
				if((ulBCD & 0xf0000000) == 0xf0000000){
					ulBCD &= 0xfffffff;
					lMinus = -1;
				}
			} else {
				ulBCD &= 0x7fffffff;
				lMinus = -1;
			}
		}
	}
	nKeta = 8;
	for(i=0;i<8;i++){
		n[i] = (short)(ulBCD & 0xf);
		if(n[i]>9){
			if( i < nKeta )
				return -1;
			else
				break;
		}
		ulBCD >>= 4;
	}
	lVal = 0;
	for(i=7;i>=0;i--)
		lVal = lVal*10+n[i];
	*fErr = 0;
	if(nSign && lMinus == -1) return -lVal;
	return lVal;

}
double GetValue(WORD wType,void *pData,int n)
{
	short nErr;
	short *sData;
	WORD *wData;
	long *lData;
	ULONG *ulData;
	float *fData;
	DOUBLE dData;
#ifdef _LINUX
	float f;
	TCHAR szStr[257];
	CHAR szMulti[128+1];
#endif

	switch( wType ){
		case 0:
			sData = (short*)pData;
			return (double)sData[n];
			break;		
		case 1:
			wData = (WORD*)pData;
			return (double)wData[n];
			break;		
		case 2:
			lData = (long*)pData;
			return (double)lData[n];
			break;		
		case 3:
			ulData = (ULONG*)pData;
			return (double)ulData[n];
			break;		
		case 4: 
			wData = (WORD*)pData;
			dData = (double)PNLConvBcd2Bin(wData[n],0,1,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 5:
			ulData = (ULONG*)pData;
			dData = (double)PNLConvDBcd2Bin(ulData[n],0,1,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 6:
			wData = (WORD*)pData;
			dData = (double)PNLConvBcd2Bin(wData[n],1,0,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 7:
			ulData = (ULONG*)pData;
			dData = (double)PNLConvDBcd2Bin(ulData[n],1,0,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 8:
			wData = (WORD*)pData;
			dData = (double)PNLConvBcd2Bin(wData[n],1,1,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 9:
			ulData = (ULONG*)pData;
			dData = (double)PNLConvDBcd2Bin(ulData[n],1,1,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 10:
			fData = (float*)pData;
#ifdef _LINUX	// 00.10.20 K.Konomi floatについてハングする件を修正
			// [SAKAUE_2000_10_20]
			// [実数データとしてOKかどうかの判定を追加する]
			// [実数データとして認められない場合は0となり処理を続行する]
			memmove(&f, &fData[n], sizeof(float));
			_isnan_os9( &f );
			_stprintf(szStr,("%lf"),f);
			WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
			sscanf(szMulti,"%lf",&dData);
			return dData;
#else
			return (double)fData[n];
#endif
			break;		
	}
	return 0;
}

static double GetNumrValue(WORD wType,PNUM_NUM_RUN numrData)
{
	short nErr;
	short sData;
	WORD wData;
	long lData;
	ULONG ulData;
	float fData;
	DOUBLE dData;
#ifdef _LINUX
	float f;
	TCHAR szStr[257];
	CHAR szMulti[128+1];
#endif

	switch( wType ){
		case 0:
		case 6:
		case 8:
			IPSSIsNumrData( numrData, &sData );
			return (double)sData;
			break;		
		case 1:
		case 4: 
			IPSSIsNumrData( numrData, &wData );
			return (double)wData;
			break;		
		case 2:
		case 7:
		case 9:
			IPSSIsNumrData( numrData, &lData );
			return (double)lData;
			break;		
		case 3:
		case 5:
			IPSSIsNumrData( numrData, &ulData );
			return (double)ulData;
			break;		
// 00.11.3 K.Konomi dataがBCDでMAX,MINが間接指定の時はBCDの範囲はBINに変換して処理する
		case 104: 
			IPSSIsNumrData( numrData, &wData );
			dData = (double)PNLConvBcd2Bin(wData,0,1,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 105:
			IPSSIsNumrData( numrData, &ulData );
			dData = (double)PNLConvDBcd2Bin(ulData,0,1,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 106:
			IPSSIsNumrData( numrData, &wData );
			dData = (double)PNLConvBcd2Bin(wData,1,0,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 107:
			IPSSIsNumrData( numrData, &ulData );
			dData = (double)PNLConvDBcd2Bin(ulData,1,0,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 108:
			IPSSIsNumrData( numrData, &wData );
			dData = (double)PNLConvBcd2Bin(wData,1,1,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 109:
			IPSSIsNumrData( numrData, &ulData );
			dData = (double)PNLConvDBcd2Bin(ulData,1,1,&nErr);
			if( nErr ) return 0;
			else return dData;
			break;		
		case 10:
			IPSSIsNumrData( numrData, &fData );
#ifdef _LINUX	// 00.10.20 K.Konomi floatについてハングする件を修正
			// [SAKAUE_2000_10_20]
			// [実数データとしてOKかどうかの判定を追加する]
			// [実数データとして認められない場合は0となり処理を続行する]
			memmove(&f, &fData, sizeof(float));
			_isnan_os9( &f );
			_stprintf(szStr,("%lf"),f);
			WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
			sscanf(szMulti,"%lf",&dData);
			return dData;
#else
			return (double)fData;
#endif
			break;		
	}
	return 0;
}

static void DrawArrowBox(AGSWINDOW_SYS *agsGS, RECT *rBox, BYTE isUp, WORD wCol)
{
	rect box;
	point	xyPoints[8];						// 矢印頂点座標
	poly	xyArrow;							// 矢印描画データ

	box.Xmin = (short)rBox->left;
	box.Ymin = (short)rBox->top;
	box.Xmax = (short)rBox->right;
	box.Ymax = (short)rBox->bottom;

	WORD wHeight = box.Ymax - box.Ymin;	//矩形の高さ
	WORD wWidth = box.Xmax - box.Xmin;	//矩形の幅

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
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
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
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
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
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 2-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymax - wHeight / 4-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymax - wHeight / 4-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 2-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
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
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 2-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymin + wHeight / 4-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymin + wHeight / 4-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 2-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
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
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case RIGHTARROW:
			xyPoints[0].X = box.Xmax - wWidth /3-1;
			xyPoints[0].Y = box.Ymax - wHeight /2;
			xyPoints[1].X = box.Xmin + wWidth /3-1;
			xyPoints[1].Y = box.Ymin + wHeight /4;
			xyPoints[2].X = box.Xmin + wWidth /3-1;
			xyPoints[2].Y = box.Ymax - wHeight /4-1;
			xyPoints[3].X = box.Xmax - wWidth /3-1;
			xyPoints[3].Y = box.Ymax - wHeight /2;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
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
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			xyPoints[0].X = box.Xmin + wWidth /2-1;
			xyPoints[0].Y = box.Ymin + wHeight /2-1;
			xyPoints[1].X = box.Xmax - wWidth /4-1;
			xyPoints[1].Y = box.Ymax - wHeight /4-1;
			xyPoints[2].X = box.Xmax - wWidth /4-1;
			xyPoints[2].Y = box.Ymin + wHeight /4-1;
			xyPoints[3].X = box.Xmin + wWidth /2-1;
			xyPoints[3].Y = box.Ymin + wHeight /2-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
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
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			xyPoints[0].X = box.Xmin + wWidth /2+1;
			xyPoints[0].Y = box.Ymin + wHeight /2-1;
			xyPoints[1].X = box.Xmin + wWidth /4+1;
			xyPoints[1].Y = box.Ymin + wHeight /4-1;
			xyPoints[2].X = box.Xmin + wWidth /4+1;
			xyPoints[2].Y = box.Ymax - wHeight /4-1;
			xyPoints[3].X = box.Xmin + wWidth /2+1;
			xyPoints[3].Y = box.Ymin + wHeight /2-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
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
	}
	return;
}

static void DrawMarker(AGSWINDOW_SYS *agsGS,float x,float y, RECT* rBox,PARTS_LGLINE_RUN* pLine)
{
	unsigned short nSize,DeltaX,DeltaY,Delta;
	point Start,End;
	float angle=0;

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
	switch(pLine->nMarkerType){
	case 0:
		break;
	case 1:
		if((short)x+nSize>rBox->right && (short)x-nSize<rBox->left && (short)y+nSize>rBox->bottom && (short)y-nSize<rBox->top)
			return;
		Start.X=(short)x-nSize;
		Start.Y=(short)y-nSize;
		End.X=(short)x+nSize;
		End.Y=(short)y-nSize;
		if(Start.Y>rBox->top){
			if(Start.X<rBox->left) Start.X=(short)(rBox->left+1);
			if(End.X>rBox->right) End.X=(short)(rBox->right-1);
			move_to(agsGS,(short)Start.X,(short)Start.Y);
			line_to(agsGS,(short)End.X,(short)End.Y);
		}
		Start.X=(short)x+nSize;
		Start.Y=(short)y-nSize;
		End.X=(short)x+nSize;
		End.Y=(short)y+nSize;
		if(Start.X<rBox->right){
			if(Start.Y<rBox->top) Start.Y=(short)(rBox->top+1);
			if(End.Y>rBox->bottom) End.Y=(short)(rBox->bottom-1);
			move_to(agsGS,(short)Start.X,(short)Start.Y);
			line_to(agsGS,(short)End.X,(short)End.Y);
		}
		Start.X=(short)x+nSize;
		Start.Y=(short)y+nSize;
		End.X=(short)x-nSize;
		End.Y=(short)y+nSize;
		if(Start.Y<rBox->bottom){
			if(Start.X>rBox->right) Start.X=(short)(rBox->right-1);
			if(End.X<rBox->left) End.X=(short)(rBox->left+1);
			move_to(agsGS,(short)Start.X,(short)Start.Y);
			line_to(agsGS,(short)End.X,(short)End.Y);
		}
		Start.X=(short)x-nSize;
		Start.Y=(short)y+nSize;
		End.X=(short)x-nSize;
		End.Y=(short)y-nSize;
		if(Start.X>rBox->left){
			if(Start.Y>rBox->bottom) Start.Y=(short)(rBox->bottom-1);
			if(End.Y<rBox->top) End.Y=(short)(rBox->top+1);
			move_to(agsGS,(short)Start.X,(short)Start.Y);
			line_to(agsGS,(short)End.X,(short)End.Y);
		}
		break;
	case 2:	/* 円 Ver6.03:独自処理では遅いのでGenifa関数で描画するように変更 */
		rect r;
		short n;

#ifdef _LINUX
		n = 1;
#else
		n = 0;
#endif
		set_rect( &r, (short)x-nSize, (short)y-nSize, (short)x+nSize+n, (short)y+nSize+n );
		draw_oval( agsGS, &r, pLine->nMarkerCol, -n, -n, -1, agsREP );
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
		DeltaX=DeltaY=0;
		if(Start.X>rBox->right) DeltaX=(unsigned short)(Start.X-rBox->right);
		if(Start.Y>rBox->bottom) DeltaY=(unsigned short)(Start.Y-rBox->bottom);
		Delta=max(DeltaX,DeltaY);
		Start.X=(short)x+nSize-Delta;
		Start.Y=(short)y+nSize-Delta;
		End.X=(short)x-nSize;
		End.Y=(short)y-nSize;
		DeltaX=DeltaY=0;
		if(End.X<rBox->left) DeltaX=(unsigned short)(rBox->left-End.X);
		if(End.Y<rBox->top) DeltaY=(unsigned short)(rBox->top-End.Y);
		Delta=max(DeltaX,DeltaY);
		End.X=(short)x-(nSize-Delta);
		End.Y=(short)y-(nSize-Delta);
		move_to(agsGS,(short)Start.X,(short)Start.Y);
		line_to(agsGS,(short)End.X,(short)End.Y);

		Start.X=(short)x-nSize;
		Start.Y=(short)y+nSize;
		DeltaX=DeltaY=0;
		if(Start.X<rBox->left) DeltaX=(unsigned short)(rBox->left-Start.X);
		if(Start.Y>rBox->bottom) DeltaY=(unsigned short)(Start.Y-rBox->bottom);
		Delta=max(DeltaX,DeltaY);
		Start.X=(short)x-(nSize-Delta);
		Start.Y=(short)y+(nSize-Delta);
		End.X=(short)x+nSize;
		End.Y=(short)y-nSize;
		DeltaX=DeltaY=0;
		if(End.X>rBox->right) DeltaX=(unsigned short)(End.X-rBox->right);
		if(End.Y<rBox->top) DeltaY=(unsigned short)(rBox->top-End.Y);
		Delta=max(DeltaX,DeltaY);
		End.X=(short)x+(nSize-Delta);
		End.Y=(short)y-(nSize-Delta);
		move_to(agsGS,(short)Start.X,(short)Start.Y);
		line_to(agsGS,(short)End.X,(short)End.Y);
		break;
	default:
		break;
	}
}

/**
 * DrawLGraphScroll \n
 * スクロール描画処理 \n
 * @param	void*	pHandle \n
 *				I : IPPIハンドル \n
 * @param	HWND	hWnd \n
 *				I : ウィンドウハンドル \n
 * @param	PARTS_STRUCT_RUN* pMem \n
 *				I : 部品情報 \n
 * @param	long wVisible n
 *				I : 表示点数 \n
 * @param	short nEdgeCol \n
 *				I : 縁色 \n
 * @param	RECT rInside \n
 *				I : 部品内側矩形領域 \n
 * @param	RECT* pBox \n
 *				O : 描画領域 \n
 * @return	NONE \n
 * @see		DrawLGraph \n
 * @note	[NSV640]折れ線グラフ改善 関数分割実施 \n
 *
 */
static void DrawLGraphScroll( void* pHandle, HWND hWnd, PARTS_STRUCT_RUN* pMem, long wVisible, short nEdgeCol, RECT rInside, RECT* pBox )
{
	float			nWidth,nHeight,fScroll;	
	int				Width,Height;
	RECT			rBox,rDummy;
	AGSWINDOW_SYS	*agsGS = NULL;

	if( !pHandle || !pMem || !pBox ){ return; }

	IPSSGenifaGetAgs( pHandle, &agsGS ); 
	*pBox = rInside;

	if( pMem->nUseScroll ){
		if( pMem->nDirection == 0 ||  pMem->nDirection == 1 ){
//	99/9/1	追加
			if( pMem->nWidthSize > ( rInside.right - rInside.left ) ){
				Width = rInside.right - rInside.left - 1;
			}else{
				Width=pMem->nWidthSize;
			}
			if( ( pMem->nOneLine && !pMem->nMultiLine ) || ( pMem->nMultiLine && !pMem->nOneLine ) ){
				if( pMem->nHeightSize * 2 > ( rInside.bottom - rInside.top ) ){
					Height = ( rInside.bottom - rInside.top ) / 2 - 1;
				}else{
					Height = pMem->nHeightSize;
				}
			}else if( pMem->nOneLine && pMem->nMultiLine ){
				if( pMem->nHeightSize * 4 > ( rInside.bottom - rInside.top ) ){
					Height = ( rInside.bottom - rInside.top ) / 4 - 1;
				}else{
					Height = pMem->nHeightSize;
				}
			}else{
				;
			}
			if( pMem->nOneLine ){				
				rBox.left	= rInside.right - Width;
				rBox.right	= rInside.right;
				rBox.top	= rInside.top;
				rBox.bottom = rInside.top + Height;
				IPSSDrawBox( pHandle, hWnd,
							agsGS, &rBox,
							&rDummy, IPSS_RECT1, BackCol2,	-1,
							1, UpLeftCol, DownRightCol, nEdgeCol );
				DrawArrowBox( agsGS, &rBox, UPARROW, 0 ); 
				rBox.left	= rInside.right -Width;
				rBox.right	= rInside.right;
				rBox.top	= rInside.bottom - Height;
				rBox.bottom = rInside.bottom ;
				IPSSDrawBox( pHandle, hWnd,
							agsGS, &rBox,
							&rDummy, IPSS_RECT1, BackCol2,	-1,
							1, UpLeftCol, DownRightCol, nEdgeCol );
				DrawArrowBox( agsGS, &rBox, DOWNARROW, 0 ); 
			}
			if( pMem->nMultiLine ){				
				rBox.left	= rInside.right - Width;
				rBox.right	= rInside.right;
				rBox.top	= rInside.top + Height * pMem->nOneLine;
				rBox.bottom = rInside.top + Height * ( 1 + pMem->nOneLine );
				IPSSDrawBox( pHandle, hWnd,
							agsGS, &rBox,
							&rDummy, IPSS_RECT1, BackCol2,	-1,
							1, UpLeftCol, DownRightCol, nEdgeCol );
				DrawArrowBox( agsGS, &rBox, DOUBLEUPARROW, 0 ); 
				rBox.left	= rInside.right - Width;
				rBox.right	= rInside.right;
				rBox.top	= rInside.bottom - Height * ( 1 + pMem->nOneLine );
				rBox.bottom = rInside.bottom - Height * pMem->nOneLine;
				IPSSDrawBox( pHandle, hWnd,
							agsGS, &rBox,
							&rDummy, IPSS_RECT1, BackCol2,	-1,
							1, UpLeftCol, DownRightCol, nEdgeCol);
				DrawArrowBox( agsGS, &rBox, DOUBLEDOWNARROW, 0 ); 
			}
		}else{
			if( pMem->nHeightSize > ( rInside.bottom - rInside.top ) ){
				Height = rInside.bottom-rInside.top - 1;
			}else{
				Height =pMem->nHeightSize;
			}
			if( ( pMem->nOneLine && !pMem->nMultiLine ) || ( pMem->nMultiLine && !pMem->nOneLine ) ){
				if( pMem->nWidthSize * 2 > ( rInside.right - rInside.left ) ){
					Width = (rInside.right-rInside.left)/2-1;
				}else{
					Width = pMem->nWidthSize;
				}
			}else if( pMem->nOneLine && pMem->nMultiLine ){
				if( pMem->nWidthSize * 4 > ( rInside.right - rInside.left ) ){
					Width = ( rInside.right - rInside.left ) / 4 - 1;
				}else{
					Width = pMem->nWidthSize;
				}
			}else{
				;
			}
			if( pMem->nOneLine ){				
				rBox.left	= rInside.left;
				rBox.right	= rInside.left+Width;
				rBox.top	= rInside.top;
				rBox.bottom = rInside.top + Height;
				IPSSDrawBox( pHandle, hWnd,
							agsGS, &rBox,
							&rDummy, IPSS_RECT1, BackCol2,	-1,
							1, UpLeftCol, DownRightCol, nEdgeCol );
				DrawArrowBox( agsGS, &rBox, LEFTARROW, 0 ); 
				rBox.left	= rInside.right - Width;
				rBox.right	= rInside.right;
				rBox.top	= rInside.top;
				rBox.bottom = rInside.top + Height ;
				IPSSDrawBox( pHandle, hWnd,
							agsGS, &rBox,
							&rDummy, IPSS_RECT1, BackCol2,	-1,
							1, UpLeftCol, DownRightCol, nEdgeCol );
				DrawArrowBox( agsGS, &rBox, RIGHTARROW, 0 ); 
			}
			if( pMem->nMultiLine ){				
				rBox.left	= rInside.left + Width*pMem->nOneLine;
				rBox.right	= rInside.left + Width*(1+pMem->nOneLine);
				rBox.top	= rInside.top;
				rBox.bottom = rInside.top + Height;
				IPSSDrawBox( pHandle, hWnd,
							agsGS, &rBox,
							&rDummy, IPSS_RECT1, BackCol2,	-1,
							1, UpLeftCol, DownRightCol, nEdgeCol );
				DrawArrowBox( agsGS, &rBox, DOUBLELEFTARROW, 0 ); 
				rBox.left	= rInside.right - Width * ( 1 + pMem->nOneLine );
				rBox.right	= rInside.right - Width*pMem->nOneLine;
				rBox.top	= rInside.top;
				rBox.bottom = rInside.top + Height;
				IPSSDrawBox( pHandle, hWnd,
							agsGS, &rBox,
							&rDummy, IPSS_RECT1, BackCol2,	-1,
							1, UpLeftCol, DownRightCol, nEdgeCol );
				DrawArrowBox( agsGS, &rBox, DOUBLERIGHTARROW, 0 ); 
			}
		}
	}

	if( pMem->nUseScroll ){
		if( pMem->nDirection == 0 ||  pMem->nDirection == 1 ){
			nWidth		= ( float )Width;
			nHeight		= ( float )( rInside.bottom - rInside.top - Height * pMem->nOneLine * 2 - Height * pMem->nMultiLine * 2) * wVisible / pMem->wMonitor;
			fScroll		= ( float )( rInside.bottom - rInside.top - Height * pMem->nOneLine * 2 - Height * pMem->nMultiLine * 2) / pMem->wMonitor;
			rBox.left	= rInside.right - ( long )nWidth;
			rBox.right	= rInside.right;
			rBox.top	= rInside.top + Height * pMem->nOneLine + Height * pMem->nMultiLine;
			rBox.bottom = rInside.bottom - Height * pMem->nOneLine-Height * pMem->nMultiLine;

			IPSSDrawBox( pHandle, hWnd,
						agsGS, &rBox,
						&rDummy, IPSS_RECT1, BackCol1,	-1,
						1, DownRightCol,UpLeftCol, -1 );
			rBox.left	= rInside.right - ( long )nWidth + 1;
			rBox.right	= rInside.right - 1;
			if( pMem->nDirection == 0 ){
				rBox.top	= ( long )( rInside.bottom - nHeight - Height * pMem->nOneLine - Height * pMem->nMultiLine - pMem->wPos * fScroll );
				rBox.bottom = ( long )( rInside.bottom - 1 - Height * pMem->nOneLine - Height * pMem->nMultiLine - pMem->wPos * fScroll );
			}else if( pMem->nDirection == 1 ){
				rBox.top	= ( long )( rInside.top + 1 + Height * pMem->nOneLine + Height * pMem->nMultiLine + pMem->wPos * fScroll );
				rBox.bottom = ( long )( rInside.top + nHeight - 1 + Height*pMem->nOneLine + Height * pMem->nMultiLine+pMem->wPos*fScroll );
			}
			if( rBox.bottom < rBox.top ) rBox.bottom = rBox.top;
			if( wVisible > 0 ){	// 00.10.25 K.Konomi 表示点数が正の時
				IPSSDrawBox( pHandle, hWnd,
						agsGS, &rBox,
						&rDummy, IPSS_RECT1, BackCol2,	-1,
						1, UpLeftCol,DownRightCol, -1 );
			}		
			rBox.left	= rInside.left;
			rBox.right	= rInside.right - (long)nWidth;
			rBox.top	= rInside.top;
			rBox.bottom = rInside.bottom;
						
		}else if(  pMem->nDirection == 2 ||  pMem->nDirection == 3 ){
			nWidth	= ( float )Height;
			nHeight = ( float )( rInside.right - rInside.left - Width*pMem->nOneLine*2 - Width * pMem->nMultiLine * 2) * wVisible / pMem->wMonitor;
			fScroll = ( float )( rInside.right - rInside.left - Width*pMem->nOneLine*2 - Width * pMem->nMultiLine * 2) / pMem->wMonitor;

			rBox.left	= rInside.left + Width*pMem->nOneLine + Width * pMem->nMultiLine;
			rBox.right	= rInside.right -  Width*pMem->nOneLine - Width * pMem->nMultiLine;
			rBox.top	= rInside.top;
			rBox.bottom = rInside.top + ( long )nWidth;

			IPSSDrawBox( pHandle, hWnd,
						agsGS, &rBox,
						&rDummy, IPSS_RECT1, BackCol1, -1,
						1, DownRightCol,UpLeftCol, -1 );
			if( pMem->nDirection == 2 ){
				rBox.left	= ( long )( rInside.left + 1 + Width * pMem->nOneLine + Width * pMem->nMultiLine + fScroll * pMem->wPos);
				rBox.right	= ( long )( rInside.left + nHeight -1 + Width*pMem->nOneLine + Width*pMem->nMultiLine + fScroll * pMem->wPos);
			}else if( pMem->nDirection == 3 ){
				rBox.left	= ( long )( rInside.right - nHeight + 1 - Width*pMem->nOneLine - Width*pMem->nMultiLine - fScroll * pMem->wPos);
				rBox.right	= ( long )( rInside.right -1 - Width * pMem->nOneLine-Width*pMem->nMultiLine - fScroll * pMem->wPos);
			}
			rBox.top	= rInside.top + 1;
			rBox.bottom = rInside.top + ( long )nWidth - 1;
			if( rBox.right < rBox.left ) rBox.right = rBox.left;
			if( wVisible > 0 ){	// 00.10.25 K.Konomi 表示点数が正の時
				IPSSDrawBox( pHandle, hWnd,
						agsGS, &rBox,
						&rDummy, IPSS_RECT1, BackCol2,	-1,
						1, UpLeftCol,DownRightCol, -1 );
			}
			rBox.left	= rInside.left;
			rBox.right	= rInside.right;
			rBox.top	= rInside.top + ( long )nWidth;
			rBox.bottom = rInside.bottom;

		}
	} else {
		rBox.left	= rInside.left;
		rBox.right	= rInside.right;
		rBox.top	= rInside.top;
		rBox.bottom = rInside.bottom;
	}

	*pBox = rBox;

}

/**
 * DrawLGraphGrad \n
 * 目盛り線描画処理 \n
 * @param	void*	pHandle \n
 *				I : IPPIハンドル \n
 * @param	HWND	hWnd \n
 *				I : ウィンドウハンドル \n
 * @param	PARTS_STRUCT_RUN* pMem \n
 *				I : 部品情報 \n
 * @param	RECT* pBox \n
 *				O : 描画領域 \n
 * @return	NONE \n
 * @see		DrawLGraph \n
 * @note	1.[NSV640] 関数分割実施 \n
 * @note	2.[NSV640] 目盛り線の線種,間接指定対応 \n
 *
 */
static void DrawLGraphGrad( void* pHandle, HWND hWnd, PARTS_STRUCT_RUN* pMem, RECT* pBox )
{
	int				DivLineSize;
	int				i;
	float			nWidth,nHeight;
	RECT			rBox;
	AGSWINDOW_SYS	*agsGS = NULL;	
	BOOL			bDrawLine;
	WORD			wData;

	if( !pHandle || !pMem || !pBox ){ return; }
	
	IPSSGenifaGetAgs( pHandle, &agsGS ); 
	rBox = *pBox;

	// todo 2. 目盛り線の設定がない場合はデフォルト値が入っているので、
	// 1にしておくことで、目盛り線の計算に影響がないようにする。
	if( !pMem->lggrad[0].nValid ) pMem->lggrad[0].wWidth = 1;
	if( !pMem->lggrad[1].nValid ) pMem->lggrad[1].wWidth = 1;

	if( pMem->nDirection == 0 || pMem->nDirection == 1 ){
		nHeight = (float)(rBox.bottom - rBox.top - pMem->lggrad[1].wWidth)/pMem->lggrad[0].wDivision;
		nWidth = (float)(rBox.right - rBox.left - pMem->lggrad[0].wWidth)/pMem->lggrad[1].wDivision;
	}else{
		nHeight = (float)(rBox.bottom - rBox.top -pMem->lggrad[0].wWidth)/pMem->lggrad[1].wDivision;
		nWidth = (float)(rBox.right - rBox.left - pMem->lggrad[1].wWidth)/pMem->lggrad[0].wDivision;
	}

	if( pMem->lggrad[0].nValid ){
		if( pMem->nDirection == 0 || pMem->nDirection == 1 ){
			if( pMem->lggrad[0].wWidth > ( rBox.right - rBox.left ) ){
				DivLineSize = rBox.right - rBox.left;
			}else{
				DivLineSize = pMem->lggrad[0].wWidth;
			}
		}else if( pMem->nDirection == 2 || pMem->nDirection == 3 ){
			if( pMem->lggrad[0].wWidth > ( rBox.bottom - rBox.top ) ){
				DivLineSize = rBox.bottom - rBox.top;
			}else{
				DivLineSize = pMem->lggrad[0].wWidth;
			}
		}

		///[NSV640] 折れ線グラフ改善編
		///線種,間接指定対応
		bDrawLine = pMem->lggrad[0].bDrawLine;
		if( pMem->pOption ){
			if( pMem->pOption->nLineTypeX == 1 ){
				pen_dash( agsGS, 2 );				
			}else if( pMem->pOption->nLineTypeX == 2 ){
				pen_dash( agsGS, 1 );
			}else{
				pen_dash( agsGS, pMem->pOption->nLineTypeX );
			}
			///目盛り線間接指定
			if( bDrawLine && IPSSIsLocalDevice( pHandle, &pMem->pOption->addrGrabIndirectX ) ){
				IPSSIsNumrData( &pMem->pOption->numrGrabIndirectX, &wData );
				wData = wData & 1;
				if( wData == 0 ){ bDrawLine = FALSE; }				
			}
		}else{
			pen_dash( agsGS, 0 );
		}

		for( i = -1; i < pMem->lggrad[0].wDivision ; i++ ){
			switch( pMem->nDirection ){
			case 0:
				pen_color( agsGS, pMem->lggrad[0].nCol );
				move_to( agsGS, ( short )rBox.left, ( short )( rBox.bottom - pMem->lggrad[1].wWidth - ( nHeight * ( i + 1 ) ) ) );
				line_to( agsGS, (short)(rBox.left + DivLineSize - 1), ( short )( rBox.bottom - pMem->lggrad[1].wWidth - ( nHeight * ( i + 1 ) ) ) );
				if( bDrawLine ){
					move_to( agsGS, (short)(rBox.right - 1), ( short )( rBox.bottom - pMem->lggrad[1].wWidth - nHeight * ( i + 1 ) ) );
					line_to( agsGS, ( short )rBox.left, ( short )( rBox.bottom - pMem->lggrad[1].wWidth - nHeight * ( i + 1 ) ) );
				}
				break;
			case 1:
				pen_color( agsGS, pMem->lggrad[0].nCol );
				move_to( agsGS, (short)(rBox.left + DivLineSize + 1), (short)(rBox.top + pMem->lggrad[1].wWidth + ( short )nHeight * ( i + 1 )) );
				line_to( agsGS, ( short )rBox.left, ( short )( rBox.top + pMem->lggrad[1].wWidth + nHeight * ( i + 1 ) ) );
				if( bDrawLine ){
					move_to( agsGS,( short )rBox.left,( short )( rBox.top + pMem->lggrad[1].wWidth +nHeight * ( i + 1 ) ) );
					line_to( agsGS, (short)(rBox.right + 1), ( short )( rBox.top + pMem->lggrad[1].wWidth + nHeight * ( i + 1 ) ) );
				}
				break;
			case 2:
				pen_color( agsGS, pMem->lggrad[0].nCol );
				move_to( agsGS, ( short )( rBox.left + pMem->lggrad[1].wWidth + nWidth * ( i + 1 ) ), ( short )rBox.bottom );
//========================================================================================
//  [NSV3 Porting] : Line Graph changes
//========================================================================================
#ifndef _LINUX	//NSv3 porting: for Line graph defect #11547
				line_to( agsGS, ( short )( rBox.left + pMem->lggrad[1].wWidth + nWidth * ( i + 1 ) ), (short)(rBox.bottom - DivLineSize - 1) );
#else
				line_to( agsGS, ( short )( rBox.left + pMem->lggrad[1].wWidth + nWidth * ( i + 1 ) ), (short)(rBox.bottom - DivLineSize ) );
#endif	
				if( bDrawLine ){
					move_to( agsGS, ( short )( rBox.left+ pMem->lggrad[1].wWidth + nWidth * ( i + 1 ) ), (short)(rBox.bottom - 1) );
					line_to( agsGS, ( short )( rBox.left+ pMem->lggrad[1].wWidth + nWidth * ( i + 1 ) ), (short)(rBox.top + 1) );
				}
				break;
			case 3:
				pen_color( agsGS, pMem->lggrad[0].nCol );
				move_to( agsGS, ( short )( rBox.right - pMem->lggrad[1].wWidth - nWidth * ( i + 1 ) ), (short)(rBox.bottom - DivLineSize + 1));
				line_to( agsGS, ( short )( rBox.right - pMem->lggrad[1].wWidth - nWidth * ( i + 1 ) ), ( short )rBox.bottom );
				if( bDrawLine ){
					move_to( agsGS, ( short )( rBox.right - pMem->lggrad[1].wWidth - nWidth * ( i + 1 ) ), (short)(rBox.bottom - 1) );
					line_to( agsGS, ( short )( rBox.right - pMem->lggrad[1].wWidth - nWidth * ( i + 1 ) ), (short)(rBox.top + 1) );
				}
				break;
			}
		}
	}
	
	if( pMem->lggrad[1].nValid ){
		if( pMem->nDirection == 2 || pMem->nDirection == 3 ){
			if( pMem->lggrad[1].wWidth >( rBox.right - rBox.left ) ){
				DivLineSize = rBox.right-rBox.left;
			}else{
				DivLineSize = pMem->lggrad[1].wWidth;
			}
		}else if( pMem->nDirection == 1 || pMem->nDirection == 0 ){
			if( pMem->lggrad[1].wWidth > ( rBox.bottom - rBox.top ) ){
				DivLineSize = rBox.bottom - rBox.top;
			}else{
				DivLineSize = pMem->lggrad[1].wWidth;
			}
		}
		
		///[NSV640] 折れ線グラフ改善編
		///線種,間接指定対応
		bDrawLine = pMem->lggrad[1].bDrawLine;
		if( pMem->pOption ){
			if( pMem->pOption->nLineTypeY == 1 ){
				pen_dash( agsGS, 2 );				
			}else if( pMem->pOption->nLineTypeY == 2 ){
				pen_dash( agsGS, 1 );
			}else{
				pen_dash( agsGS, pMem->pOption->nLineTypeY );
			}
			///目盛り線間接指定
			if( bDrawLine && IPSSIsLocalDevice( pHandle, &pMem->pOption->addrGrabIndirectY ) ){
				IPSSIsNumrData( &pMem->pOption->numrGrabIndirectY, &wData );
				wData = wData & 1;
				if( wData == 0 ){ bDrawLine = FALSE; }				
			}
		}else{
			pen_dash( agsGS, 0 );
		}

		for( i = -1; i < pMem->lggrad[1].wDivision ; i++ ){
			switch( pMem->nDirection ){
			case 0:
				pen_color( agsGS, pMem->lggrad[1].nCol );
				move_to( agsGS, ( short )( rBox.left + pMem->lggrad[0].wWidth + nWidth * ( i + 1 ) ), (short)(rBox.bottom - DivLineSize + 1) );
				line_to( agsGS, ( short )( rBox.left + pMem->lggrad[0].wWidth + nWidth * ( i + 1 ) ), ( short )rBox.bottom );
				if( bDrawLine ){
					move_to( agsGS, ( short )( rBox.left + pMem->lggrad[0].wWidth + nWidth * ( i + 1 ) ), (short)(rBox.top + 1) );
					line_to( agsGS, ( short )( rBox.left + pMem->lggrad[0].wWidth + nWidth * ( i + 1 ) ), (short)(rBox.bottom - 1) );
				}
				break;
			case 1:
				pen_color( agsGS, pMem->lggrad[1].nCol );
				move_to( agsGS, ( short )( rBox.left + pMem->lggrad[0].wWidth + nWidth * ( i + 1 ) ), ( short )rBox.top );
				line_to( agsGS, ( short )( rBox.left + pMem->lggrad[0].wWidth + nWidth * ( i + 1  ) ), (short)(rBox.top + DivLineSize -1) );
				if( bDrawLine ){
					move_to( agsGS, ( short )( rBox.left + pMem->lggrad[0].wWidth + nWidth * ( i + 1 ) ), (short)(rBox.top + 1 ));
					line_to( agsGS, ( short )( rBox.left + pMem->lggrad[0].wWidth + nWidth * ( i + 1 ) ), (short)(rBox.bottom - 1) );
				}
				break;
			case 2:
				pen_color( agsGS, pMem->lggrad[1].nCol );
				move_to( agsGS, ( short )rBox.left, ( short )( rBox.bottom - pMem->lggrad[0].wWidth - nHeight * ( i + 1 ) ) );
				line_to( agsGS, (short)(rBox.left + DivLineSize - 1) , ( short )( rBox.bottom - pMem->lggrad[0].wWidth - nHeight * ( i +  1) ) );
				if( bDrawLine ){
					move_to( agsGS, ( short )rBox.left, ( short )( rBox.bottom - pMem->lggrad[0].wWidth - nHeight * ( i + 1 ) ) );
					line_to( agsGS, (short)(rBox.right-1), ( short )( rBox.bottom - pMem->lggrad[0].wWidth - nHeight * ( i + 1 ) ) );
				}
				break;
			case 3:
				pen_color( agsGS, pMem->lggrad[1].nCol );
				move_to( agsGS, (short)(rBox.right - DivLineSize + 1) , ( short )( rBox.bottom - pMem->lggrad[0].wWidth - nHeight * ( i + 1 ) ) );
				line_to( agsGS, ( short )rBox.right, ( short )( rBox.bottom - pMem->lggrad[0].wWidth - nHeight * ( i + 1 ) ) );
				if( bDrawLine ){
					move_to( agsGS,(short)(rBox.left + 1), ( short )( rBox.bottom - pMem->lggrad[0].wWidth - nHeight * ( i + 1 ) ) );
					line_to( agsGS, ( short )rBox.right, ( short )( rBox.bottom - pMem->lggrad[0].wWidth - nHeight * ( i + 1 ) ) );
				}
				break;
			}
		}
	}

	*pBox = rBox;

	pen_dash( agsGS, 0 );

}

/**
 * DrawLGraphLine \n
 * グラフ描画処理 \n
 * @param	void*	pHandle \n
 *				I : IPPIハンドル \n
 * @param	HWND	hWnd \n
 *				I : ウィンドウハンドル \n
 * @param	PARTS_STRUCT_RUN* pMem \n
 *				I : 部品情報 \n
 * @param	long wVisible n
 *				I : 表示点数 \n
 * @param	long wValidCnt n
 *				I : 表示有効点数 \n
 * @param	RECT* pBox \n
 *				O : 描画領域 \n
 * @return	NONE \n
 * @see		DrawLGraph \n
 * @note	1.[NSV640] 関数分割実施 \n
 *			2.[NSV640] 履歴グラフの表示対応 \n
 *
 */
static void DrawLGraphLine( void* pHandle, HWND hWnd, PARTS_STRUCT_RUN* pMem, long wVisible, long wValidCnt, RECT* pBox )
{
	float			nWidth,nHeight,fX,fY,fXOrg,fYOrg;
	rect			rClipIn,rClipOut,rOrgClip;
	RECT			rBox,rIn;
	AGSWINDOW_SYS	*agsGS = NULL;
	int				i;

	double			dData;
	float			fSeed;
	short*			pData;
	unsigned short	nDrawRange;
	double			dMaxValue,dMinValue;
	point			pt1;

	BOOL			bDrawStep[256] = { 0 };
	BOOL			bOver,bDisp;
	
	PPARTS_STRUCT_OPTION_RUN	pOption			= NULL;		///拡張情報
	PPANEL_SAVEGRAPH_GROUP_RUN	pGroupInfo		= NULL;		///ｸﾞﾙｰﾌﾟ情報
	PPANEL_SAVEGRAPH_GROUP_RUN*	ppGroupInfo		= NULL;		///ｸﾞﾙｰﾌﾟ情報のﾎﾟｲﾝﾀ
	PANEL_LGRAPH_PARAM			lGraphParam		= { 0 };	///ｸﾞﾙｰﾌﾟ情報,履歴ﾃﾞｰﾀ取得要求
	PANEL_LGRAPH_PARAM			lGraphResult	= { 0 };	///ｸﾞﾙｰﾌﾟ情報,履歴ﾃﾞｰﾀ取得結果
	BOOL						bHistory		= FALSE;	///履歴ﾃﾞｰﾀ有無	
	long						lDataNum		= 0;		///描画するﾃﾞｰﾀ数
	long						lDataCnt		= 0;		///描画用ｶｳﾝﾀ
	long						lPos			= 0;		///履歴ﾃﾞｰﾀ位置		
	char**						ppData			= NULL;		///履歴ﾃﾞｰﾀのﾎﾟｲﾝﾀ
	WORD						wData			= 0;		///値取得用(ﾜｰｸ)
	short						nNormalCol		= 0;		///通常色
	short						nOutCol			= 0;		///範囲外色

	if( !pHandle || !pMem || !pBox ){ return; }
	
	IPSSGenifaGetAgs( pHandle, &agsGS ); 
	rBox = *pBox;

	if( !pHandle || !pMem || !pBox ){ return; }

	/* クリップ範囲を考慮する 2002.02.22 T.Shimizu */
	rClipOut.Xmin = ( short )rBox.left;
	rClipOut.Ymin = ( short )rBox.top;
	rClipOut.Xmax = ( short )rBox.right;
	rClipOut.Ymax = ( short )rBox.bottom;

#ifdef _LINUX
	rect rClipNow;	/* 現在のクリップ範囲 2002.02.22 */
	get_clip_rect( agsGS, &rClipNow );
	incept_rect( &rClipNow, &rClipOut, &rClipOut );
#else
	rect rClipNow,rTemp;	/* 現在のクリップ範囲 2002.02.22 */
	RECT rClipNowTemp;
	
	///現在のｸﾞﾘｯﾌﾟ範囲を取得
	IPSSStartClip( pHandle, agsGS, &rBox, &rClipNow );

	///rect→RECTに変換
	rClipNowTemp.left	= rClipNow.Xmin;
	rClipNowTemp.top	= rClipNow.Ymin;
	rClipNowTemp.right	= rClipNow.Xmax;
	rClipNowTemp.bottom	= rClipNow.Ymax;	

	///現在のｸﾞﾘｯﾌﾟ範囲に戻す
	IPSSStartClip( pHandle, agsGS, &rClipNowTemp, &rTemp );

	incept_rect( &rClipNow, &rClipOut, &rClipOut );
#endif

	lDataNum = 1;

	///[NSV640] 履歴情報取得対応
	pOption = ( PPARTS_STRUCT_OPTION_RUN )pMem->pOption;
	if( pOption ){		
		///折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟのｸﾞﾗﾌを表示する場合,ｸﾞﾙｰﾌﾟ情報を取得し,$Lに履歴保持されているﾃﾞｰﾀ数を取得する
		if( pOption->pGroupInfo ){
			///要求
			memset( &lGraphParam,  0, sizeof( PANEL_LGRAPH_PARAM ) );
			lGraphParam.wGroup = pOption->nGroup - 1;
			///結果
			memset( &lGraphResult, 0, sizeof( PANEL_LGRAPH_PARAM ) );
			ppGroupInfo = ( PPANEL_SAVEGRAPH_GROUP_RUN* )&lGraphResult.pData;
			*ppGroupInfo = pOption->pGroupInfo;

			///ｸﾞﾙｰﾌﾟ情報取得
			if( IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_GET_GROUPINFO, &lGraphParam, &lGraphResult ) ){
				pGroupInfo = ( PPANEL_SAVEGRAPH_GROUP_RUN )pOption->pGroupInfo;
				///履歴保存するｸﾞﾙｰﾌﾟ
				if( pGroupInfo->lHistory ){
					bHistory = TRUE;
					///最古ﾃﾞｰﾀから描画するため,最古ﾃﾞｰﾀが格納されている位置を調べる
					///ﾘﾝｸﾞしている
					if( pGroupInfo->nRing ){
						///最新ﾃﾞｰﾀ位置がﾃﾞｰﾀ格納ﾃｰﾌﾞﾙの最後の場合は,最古ﾃﾞｰﾀは先頭にある
						if( pGroupInfo->lPos >= pGroupInfo->lHistory - 1 ){
							lPos = 0;
						///最新ﾃﾞｰﾀ位置が最後でない場合は,最古ﾃﾞｰﾀは最新ﾃﾞｰﾀの次の位置にある
						}else{
							lPos = pGroupInfo->lPos + 1;
						}						
						lDataNum = pGroupInfo->lHistory;
					///ﾘﾝｸﾞしていない
					}else{						
						lDataNum = ( pGroupInfo->lPos == -1 ) ? 0 : pGroupInfo->lPos + 1;
						lPos = 0;
					}
				}
			}
		}
	}

	for( lDataCnt = 0; lDataCnt < lDataNum; lDataCnt++ ){
			
		switch( pMem->nDirection ){
		case 0:
		case 1:
			if( pMem->wLineCnt != 0 ){
				nWidth = ( float )( rBox.right - rBox.left ) / pMem->wLineCnt;
			}else{
				nWidth = 0;
			}
			nHeight = ( float )( rBox.bottom - rBox.top ) / ( wVisible - 1 );
			break;
		case 2:
		case 3:
			if( pMem->wLineCnt != 0 ){
				nWidth = ( float )( rBox.bottom - rBox.top ) / pMem->wLineCnt;
			}else{
				nWidth = 0;
			}
			nHeight = ( float )( rBox.right - rBox.left ) / ( wVisible - 1 );
			break;
		}
				
		for( int m = 0; m < pMem->wLineCnt; m++ ){
			if( !pMem->nValidGraph ){		// 00.11.21 K.Konomi Graph data が無効時は表示しない
				break;
			}
			if( wVisible <= 0 ){			// 00.11.27 K.Konomi 0点のときは表示しない
				break;
			}
			
			///線表示しない場合,次の線へ
			if( pMem->plgline[m].pLineOption ){
				if( ( pMem->plgline[m].pLineOption->nIndirectDisp )										&& 
					( IPSSIsLocalDevice( pHandle, &pMem->plgline[m].pLineOption->addrIndirectDisp ) )	){

					IPSSIsNumrData( &pMem->plgline[m].pLineOption->numrIndirectDisp, &wData );
					wData = wData & 1;
					if( wData == 0 ){ continue; }
				}
			}

// 00.11.3 K.Konomi dataがBCDでMAX,MINが間接指定の時はBCDの範囲はBINに変換して処理する
			if( ( pMem->wNumType >= 4 && pMem->wNumType <= 9) && pMem->plgline[m].addressMax.nType > TYPE_DOUBLE ){
				dMaxValue = GetNumrValue( pMem->wNumType + 100, &pMem->plgline[m].numrMax );
			}else{
				dMaxValue = GetNumrValue( pMem->wNumType, &pMem->plgline[m].numrMax );
			}
			if( ( pMem->wNumType >=4 && pMem->wNumType <=9 ) && pMem->plgline[m].addressMin.nType > TYPE_DOUBLE ){
				dMinValue = GetNumrValue( pMem->wNumType + 100, &pMem->plgline[m].numrMin );
			}else{
				dMinValue = GetNumrValue( pMem->wNumType, &pMem->plgline[m].numrMin );
			}

			///線色を表示色に設定
			nNormalCol	= pMem->plgline[m].nNormalCol;
			nOutCol		= pMem->plgline[m].nOutCol;

			///履歴ﾃﾞｰﾀを$Lから取得する
			///最新ﾃﾞｰﾀは部品が保持しているものを使用する
			if( bHistory ){
				if( lDataCnt < lDataNum - 1 ){
					if( pMem->plgline[m].pLineOption ){
						///履歴表示しない場合,次のﾃﾞｰﾀへ
						///間接指定
						if( IPSSIsLocalDevice( pHandle, &pMem->plgline[m].pLineOption->addrIndirectOverlap ) ){
							if( IPSSIsCtrlFlag( &pMem->plgline[m].pLineOption->numrIndirectOverlap, pMem->plgline[m].pLineOption->nIndirectOverlap ) == 0 ){
								continue;
							}
						///直接指定
						}else{
							///0:表示,1:非表示
							IPSSIsNumrData( &pMem->plgline[m].pLineOption->numrIndirectOverlap, &wData );
							wData = wData & 1;
							if( wData == 1 ){
								continue;
							}
						}

						///線色を履歴表示色に設定
						nNormalCol	= pMem->plgline[m].pLineOption->nNormalColHistory;
						nOutCol		= pMem->plgline[m].pLineOption->nOutColHistory;
					}
				}

				///要求
				memset( &lGraphParam,  0, sizeof( PANEL_LGRAPH_PARAM ) );
				lGraphParam.wGroup	= pOption->nGroup - 1;
				lGraphParam.wLine	= m;
				lGraphParam.lIndex	= lPos;
				lGraphParam.nMode	= LGRAPH_MEM_DATA;
				///結果
				memset( &lGraphResult, 0, sizeof( PANEL_LGRAPH_PARAM ) );
				ppData = ( char** )&lGraphResult.pData;
				*ppData = ( char* )pOption->pHistory;

				///履歴ﾃﾞｰﾀ取得
				if( !IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_LOAD, &lGraphParam, &lGraphResult ) ){
					continue;
				}

				pData = ( short* )pOption->pHistory;
			}else{
				pData = ( short* )pMem->plgline[m].pBuffer;
			}
			
			bDrawStep[m] = pMem->plgline[m].nStepDraw;		// ステップ表示かどうか
			pen_color( agsGS, nNormalCol );

			if( pMem->plgline[m].nStyle == 1 ){
				pen_dash( agsGS, 2 );
			}else if( pMem->plgline[m].nStyle == 2 ){
				pen_dash( agsGS, 1 );
			}else{
				pen_dash( agsGS, pMem->plgline[m].nStyle );
			}

			switch( pMem->nDirection ){
			case 0:		// 下から上
			case 1:		// 上から下
				nHeight = ( float )( rBox.bottom - rBox.top ) / ( wVisible - 1 );
				nDrawRange = ( unsigned short )( rBox.right - rBox.left );
				fSeed = ( float )nDrawRange / ( float )( dMaxValue - dMinValue );

				rIn.left	= rClipIn.Xmin = ( short )rBox.left+pMem->plgline[m].nOffset;
				rIn.top		= rClipIn.Ymin = ( short )rBox.top;
				rIn.right	= rClipIn.Xmax = ( short )rBox.right;
				rIn.bottom	= rClipIn.Ymax = ( short )rBox.bottom;
				IPSSStartClip( pHandle, agsGS, &rIn, &rOrgClip );

				/* クリップ範囲を考慮する 2002.02.22 T.Shimizu */
				incept_rect( &rClipNow, &rClipIn, &rClipIn );

				dData = GetValue( pMem->wNumType, pData, pMem->wPos );
				fX = ( float )( rBox.left + pMem->plgline[m].nOffset + fSeed * ( float )( dData - dMinValue ) );
				if( pMem->nDirection == 0 ){
					fY= ( float )rBox.bottom;
				}else{
					fY = ( float )rBox.top;
				}
				for( i = 1; i < wVisible && pMem->wPos + i < wValidCnt && pMem->wPos + i < pMem->wMonitor; i++ ){
					pt1.X = ( short )fX;
					pt1.Y = ( short )fY;
					bDisp = TRUE;
					bOver = FALSE;
					if ( dData > dMaxValue || dData < dMinValue ){
						if( pMem->nDrawOver ){
							fX = ( float )( ( fX < ( float )rIn.left )? rIn.left : rIn.right );
							clip_rect( agsGS, &rClipOut );
							DrawMarker( agsGS, fX, fY, &rBox, &pMem->plgline[m] );
							clip_rect( agsGS, &rClipIn );
						} else {
							bDisp = FALSE;
						}
						bOver = TRUE;
					} else {
						DrawMarker( agsGS, fX, fY, &rBox, &pMem->plgline[m] );
					}
					move_to( agsGS, ( short )fX, ( short )fY );
					dData = GetValue( pMem->wNumType, pData, pMem->wPos + i );
					fXOrg = fX;
					fYOrg = fY;
					if( pMem->nDirection == 0 ){
						fY = rBox.bottom - i * nHeight;
					}else{
						fY = rBox.top + i * nHeight;
					}
					fX = rBox.left + pMem->plgline[m].nOffset + fSeed * ( float )( dData - dMinValue );
					pen_color( agsGS, ( bOver ) ? nOutCol : nNormalCol );
					if( bDisp ){
						if( bDrawStep[m] ){
							clip_rect( agsGS, &rClipOut );
							line_to( agsGS, ( short )fXOrg, ( short )fY );	// DB6142:描画処理を左右に合わせる
							clip_rect( agsGS, &rClipIn );
						}
						pt1.X = ( short )fX;
						pt1.Y = ( short )fY;
						if ( dData > dMaxValue || dData < dMinValue ){
							if( pMem->nDrawOver ){
								fXOrg=fX;
								fX = ( float )( ( fX < ( float )rIn.left ) ? rIn.left : rIn.right );
								pen_color( agsGS, nOutCol);
								clip_rect( agsGS, &rClipOut );
								line_to( agsGS, ( short )fX, ( short )fY );
								clip_rect( agsGS, &rClipIn );
								fX = fXOrg;
							}
						} else {
							line_to( agsGS, ( short )fX, ( short )fY );
						}
					}
				}
				pt1.X = ( short )fX;
				pt1.Y = ( short )fY;
				if ( dData > dMaxValue || dData < dMinValue ){
					if( pMem->nDrawOver ){
						fX = ( float )( ( fX < ( float )rIn.left ) ? rIn.left : rIn.right );
						clip_rect( agsGS, &rClipOut );
						DrawMarker( agsGS, fX, fY, &rBox, &pMem->plgline[m] );
						clip_rect( agsGS, &rClipIn );
					}
				} else {
					DrawMarker( agsGS, fX, fY, &rBox, &pMem->plgline[m] );
				}
				break;
			case 2:		// 左から右
			case 3:		// 右から左
				nWidth= ( float )( rBox.right - rBox.left ) / ( wVisible - 1 );
				nDrawRange = ( unsigned short )( rBox.bottom - rBox.top );
				fSeed = ( float )nDrawRange / ( float )( dMaxValue - dMinValue );

				rIn.left	= rClipIn.Xmin = (short)rBox.left;
				rIn.top		= rClipIn.Ymin = (short)rBox.top;
				rIn.right	= rClipIn.Xmax = (short)rBox.right;
				rIn.bottom	= rClipIn.Ymax = (short)rBox.bottom - pMem->plgline[m].nOffset;
				IPSSStartClip( pHandle, agsGS, &rIn, &rOrgClip );

				/* クリップ範囲を考慮する 2002.02.22 T.Shimizu */
				incept_rect( &rClipNow, &rClipIn, &rClipIn );

				dData = GetValue( pMem->wNumType, pData, pMem->wPos );
				if( pMem->nDirection == 2)
					fX = ( float )rBox.left;
				else
					fX = ( float )rBox.right;
				fY = ( float )( rBox.bottom - pMem->plgline[m].nOffset - fSeed * ( float )( dData - dMinValue ) );
				for( i = 1; i < wVisible && pMem->wPos + i < wValidCnt && pMem->wPos + i < pMem->wMonitor; i++ ){
					pt1.X =  ( short )fX;
					pt1.Y =  ( short )fY;
					bDisp = TRUE;
					bOver = FALSE;
					if( dData > dMaxValue || dData < dMinValue ){
						if( pMem->nDrawOver ){
							fY = ( float )( ( fY < ( float )rIn.top ) ? rIn.top:rIn.bottom );
							clip_rect( agsGS, &rClipOut );
							DrawMarker( agsGS, fX, fY, &rBox, &pMem->plgline[m] );
							clip_rect( agsGS, &rClipIn );
						} else {
							bDisp = FALSE;
						}
						bOver = TRUE;
					} else {
						DrawMarker( agsGS, fX, fY, &rBox, &pMem->plgline[m] );
					}
					move_to( agsGS, ( short )fX, ( short )fY );
					dData = GetValue( pMem->wNumType, pData,pMem->wPos + i );
					fXOrg = fX;
					fYOrg = fY;
					if(pMem->nDirection == 2){
						fX = ( float )( rBox.left + i * nWidth );
					}else{
						fX = ( float )( rBox.right - i * nWidth );
					}
					fY = rBox.bottom - pMem->plgline[m].nOffset - fSeed * ( float )( dData - dMinValue );
					pen_color( agsGS, ( bOver )? nOutCol : nNormalCol );
					if( bDisp ){
						if( bDrawStep[m] ){
							clip_rect( agsGS, &rClipOut );
							line_to( agsGS, ( short )fX, ( short )fYOrg );
							clip_rect( agsGS, &rClipIn );
						}
						pt1.X = ( short )fX;
						pt1.Y = ( short )fY;
						if( dData > dMaxValue || dData < dMinValue ){
							if( pMem->nDrawOver ){
								fYOrg=fY;
								fY = ( float )( ( fY < ( float )rIn.top)? rIn.top : rIn.bottom );
								pen_color( agsGS, nOutCol );
								clip_rect( agsGS, &rClipOut );
								line_to( agsGS, ( short )fX, ( short )fY );
								clip_rect( agsGS, &rClipIn );
								fY = fYOrg;
							}
						}else{
/* Ver1.Xと表示をあわせるため最後の縦線は描画しない  2002.04.04 T.Shimizu */
/* 将来オプションで描画する場合は以下のif分に条件を追加する               */
/* ステップ表示時は[右から左]または[最後の点で背景有り]以外の時は描画する */
/* APT02-021 上記対応はステップ表示のみ、その他の場合は元の処理とする     */
/*                                                   2002.10.10 T.Shimizu */
							if( bDrawStep[m] ){
								if( !( ( i + 1 ) == wVisible && pMem->bBackCol ) || pMem->nDirection == 3 ){
									line_to(agsGS, ( short )fX, ( short )fY );
								}
							} else {
								line_to( agsGS, ( short )fX, ( short )fY );
							}
						}
					}
				}
				pt1.X = ( short )fX;
				pt1.Y = ( short )fY;
				if ( dData > dMaxValue || dData < dMinValue ){
					if( pMem->nDrawOver ){
						fY = ( float )( ( fY < ( float )rIn.top ) ? rIn.top:rIn.bottom );
						clip_rect( agsGS, &rClipOut );
						DrawMarker( agsGS,fX,fY, &rBox, &pMem->plgline[m] );
						clip_rect( agsGS, &rClipIn );
					}
				} else {
					DrawMarker( agsGS, fX, fY, &rBox, &pMem->plgline[m] );
				}
				break;
			}
		}

		///次の履歴ﾃﾞｰﾀを描画する
		if( bHistory ){
			lPos++;
			if( lPos >= pGroupInfo->lHistory ){ lPos = 0; }
		}
	}

	/* クリップ範囲を考慮する 2002.02.22 T.Shimizu */
	clip_rect( agsGS, &rClipNow );

}

//////////////////////////////////////////////////////////////////////////////
/**
* 折れ線グラフを描画する
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア（未使用）
*
* @return	BOOL : 常にTRUE
*
* @see	DrawParts
* @todo 1. 2004.05.13 [NSV6]目盛を表示しない時表示位置を0の位置からｸﾞﾗﾌ表示する
*/
static BOOL DrawLGraph( 
		void*	pHandle,	//(i)部品ハンドル
		int		wParam,		//(i)メッセージ番号
		void*	lParam,		//(i)メッセージのパラメータ格納エリア
		void*	pResult)	//(o)結果格納エリア
{
	PARTS_STRUCT_RUN *pMem;

	short nMainColor;
	short nULColor, nLRColor;
	short nEdgeCol,nEdgeCol0;
	RECT rInside,rBox,rDummy,rInside0;
	int Width,Height;	

	AGSWINDOW_SYS *agsGS = NULL;

	IPSSGenifaGetAgs( pHandle, &agsGS ); 
	pMem = (PARTS_STRUCT_RUN*)IPSSGetMyData( pHandle );

	push_graphics(agsGS);
	pen_size(agsGS,1,1);
	SetPenDashMode(agsGS,1);

	if( pMem->bBackCol == 0 ) nMainColor = -1;
	else {
		if( pMem->addressBackCol.nType <= TYPE_WORD )
			nMainColor = pMem->nBackCol;
		else
			nMainColor = (short)IPSSIsNumrDouble( &pMem->numrBackCol );
	}
	if( pMem->nOutline == 0 ) nEdgeCol = -1;
	else nEdgeCol = pMem->bOutlineCol[2];

	if( pMem->nState == 1 ){
		nULColor = pMem->bOutlineCol[1];
		nLRColor = pMem->bOutlineCol[0];
	}else if( pMem->nState == 0 ){
		nULColor = pMem->bOutlineCol[0];
		nLRColor = pMem->bOutlineCol[1];
	}
#ifdef _LINUX
	/* モニタ値変更のみの場合は枠内側のみ再描画 2000.07.07 */
	/* 全部表示済みかどうかをnDispAllでチェック 2000.11.28 */
	if ( wParam ==IPPI_REFRESH_CHANGED && pMem->bBackCol && pMem->nDrawInside &&
	     pMem->nDispAll == 0 ){
#else
	if ( wParam ==IPPI_REFRESH_CHANGED && pMem->bBackCol && pMem->nDrawInside){
#endif
		// 内側のみを表示	
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &((IPPI_DRAW_PARTS*)lParam)->r,
			   &rInside, (short)(IPSS_RECT1 | IPSS_INSIDE_ONLY), nMainColor,	-1,
				pMem->nOutlineSize, nULColor, nLRColor, nEdgeCol);
	} else {
		// 全体枠を表示	
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &((IPPI_DRAW_PARTS*)lParam)->r,
			   &rInside, IPSS_RECT1, nMainColor,	-1,
				pMem->nOutlineSize, nULColor, nLRColor, nEdgeCol);
	}

	rInside0 = rInside;		// todo 1.
	nEdgeCol0 = nEdgeCol;	// todo 1. 

	BOOL bDrawScroll=FALSE;
	if( pMem->nDirection == 0 ||  pMem->nDirection == 1 ){			//  0:下から上 1:上から下 2:左から右 3:右から左
		Height=0;
		Width=min((rInside.right-rInside.left-1),pMem->nWidthSize);
	}else if( pMem->nDirection == 2 ||  pMem->nDirection == 3 ){
		Height=min((rInside.bottom-rInside.top-1),pMem->nHeightSize);
		Width=0;
	}

	long wVisible,wValidCnt;
	wVisible = (long)IPSSIsNumrDouble( &pMem->numrVisible );
	if(pMem->numrVisible.nValid && pMem->addrVisible.nType >= TYPE_LOCAL && pMem->numrVisible.data.sData < 0)
		wVisible = 0;
	if(wVisible > pMem->wMonitor)
		wVisible = pMem->wMonitor;

	if(pMem->nRefreshCnt){		// 表示有効点数指定
		if(pMem->numrVisible.nValid)	// 00.10.23 K.Konomi 符号を考慮
			wValidCnt = pMem->numrRefreshCnt.data.sData;
		else
			wValidCnt = 0;
		if(wValidCnt < 0)
			wValidCnt = 0;
	} else {
		wValidCnt = pMem->wMonitor;
	}

/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
	nEdgeCol   = BackCol2;
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/

	short IconNum = 0;
	short IconHeight = 32;
	short IconWidth = 32;
	rBox.top=rInside.bottom-IconHeight;
	rBox.bottom=rInside.bottom;
	if( pMem->nCsvIcon){		// ICON設定はやめ(将来)
		rBox.left=rInside.left+IconNum*IconWidth+2;
		rBox.right=rInside.left+(IconNum+1)*IconWidth+2;
		IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS, &rBox,
			   &rDummy, IPSS_RECT1, BackCol2,	-1,
				1, UpLeftCol,DownRightCol,  nEdgeCol);
		DrawArrowBox( agsGS, &rBox, SAVE, 14 ); 
		IconNum++;

		rInside.bottom -= IconHeight+1;
	}

	///[NSV640]折れ線グラフ改善 関数分割実施
	///ｽｸﾛｰﾙ描画
	DrawLGraphScroll( pHandle, ( ( IPPI_DRAW_PARTS* )lParam )->hWnd, pMem, wVisible, nEdgeCol, rInside, &rBox );

	///[NSV640]折れ線グラフ改善 関数分割実施
	///目盛り線描画
	DrawLGraphGrad( pHandle, ( ( IPPI_DRAW_PARTS* )lParam )->hWnd, pMem, &rBox );

	///todo 1. 2004.05.14 内側の周辺枠を再描画する(ボタン等を描いているうちに消すことがあるから)
	if(nEdgeCol0 != -1){	
		rect r1;
		r1.Xmin = (short)rInside0.left;
		r1.Xmax = (short)rInside0.right;
		r1.Ymin = (short)rInside0.top;
		r1.Ymax = (short)rInside0.bottom;
		draw_rect(agsGS,&r1,nEdgeCol0,0,0,-1,agsREP);
	}

	/// todo 1. [NSV6]不具合修正目盛り描画しない時Graphの描画位置が不正
	short Wid0,Wid1;
	if(pMem->lggrad[0].nValid){		// [0]モニタ方向目盛あり
		Wid0 = pMem->lggrad[0].wWidth;
	}else{
		Wid0 = 1;					// 枠線と重ならないように1ﾄﾞｯﾄ上から
	}
	if(pMem->lggrad[1].nValid){		// [1]値方向目盛あり
		Wid1 = pMem->lggrad[1].wWidth;
	}else{
		Wid1 = 1;					// 枠線と重ならないように1ﾄﾞｯﾄ上から
	}
	switch(pMem->nDirection){
	case 0:
		rBox.bottom-= Wid1;
		rBox.left  += Wid0;
		break;
	case 1:
		rBox.top  += Wid1;
		rBox.left += Wid0;
		break;
	case 2:
		rBox.left   += Wid1;
		rBox.bottom -= Wid0;
		break;
	case 3:
		rBox.right  -= Wid1;
		rBox.bottom -= Wid0;
		break;
	}

	if(rBox.right<rBox.left) rBox.right=rBox.left;
	if(rBox.bottom<rBox.top) rBox.bottom=rBox.top;

	///[NSV640]折れ線グラフ改善 関数分割実施
	///ｸﾞﾗﾌ描画
	DrawLGraphLine( pHandle, ( ( IPPI_DRAW_PARTS* )lParam )->hWnd, pMem, wVisible, wValidCnt, &rBox );

	pop_graphics(agsGS);
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   折れ線グラフ部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	LIG_IPPIOnRefresh/IPPIOnRefresh
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPARTS_STRUCT_RUN partsData;
	RECT rBounds, rectFrame,rInside;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 ){
		return TRUE;
	}

	/* [NSV700] 2007.01.26 反転色フリッカ以外は無処理 */
	if( IPSSGetFlickerType( pHandle, partsData->wFlickerIndex ) != FLICKER_REVERSECOLOR ){
		return TRUE;
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							NULL, &rBounds,
							&rInside, IPSS_RECT1, -1,	-1,
							partsData->nOutlineSize, -1, -1, partsData->nOutline-1);

	if(partsData->szLibName[0]){
		IPSSCallUserDllFunc(pHandle,
			(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
			partsData->szLibName,0);
	}
	if( (wParam == IPPI_REFRESH_FLICKER_ON) || ( wParam == IPPI_REFRESH_FLICKER_OFF))
		IPSSDispFlicker(pHandle,agsGS,&rBounds, &rInside, &rectFrame, nType,partsData->wFlickerIndex); // フリッカタイプ

	if( wParam == IPPI_REFRESH_FLICKER_ON )
		partsData->nBlink = 1;
	else if( wParam == IPPI_REFRESH_FLICKER_OFF )
		partsData->nBlink = 0;


	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   折れ線グラフ部品の描画を行なう\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see LIG_IPPIOnRefresh/IPPIOnRefresh
*
*/
static BOOL DrawParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
//==========================================================
// NSV3 Porting : delay added for macro zooming planio 538
//==========================================================	
#ifdef _LINUX
	usleep(60000);
#endif
	
	int iRet = 1;
	RECT rBounds, rectFrame;
	short nChanged;
	PPARTS_STRUCT_RUN pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	rect rClip;
	BOOL bClipChanged = FALSE;
	PIPPI_DRAW_PARTS pidpDraw; 
#ifdef _LINUX
	BOOL bLocked = FALSE;
#endif
	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */
	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );

	nChanged = pMem->nChanged;			//	変化フラグ

	//  初回表示時はnInitDispを立て,表示開始位置から描画する
	if( wParam == IPPI_REFRESH_DRAW ){ pMem->nInitDisp = 1; }

	//	重なり時の再描画のときは変化フラグはそのまま 
	// 04.08.31 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		pMem->nChanged = 0;				//	変化フラグOFF
	}
	
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 1 )
		return TRUE;

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pMem->numrCtrlValid) == 0 ||
		 IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
		// 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 1 )	//	変更箇所描画
		{
			//	背景画を描画
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			/// todo . 2009/11/06 Lock/Unlock追加
			rect						rLock		= { 0 };	
			///	背景描画で一旦部品の矩形部分を塗りつぶす
			IPSSGenifaGetAgs( pHandle, &agsGS );
			IPSSDispClip( pHandle, agsGS, &rectFrame );		// 部品領域でクリップをかける
			IPSSRect2GenRect( &( ( IPPI_DRAW_PARTS* )lParam )->r, &rLock );
			GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin );
			IPSSDispBack( pHandle, &rBounds, &rectFrame);

			/// todo . 2009/11/06 補正はしない！！！
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
			//	重なっている部分を再描画
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			pMem->nOverlap = 0;

			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		pMem->nDispAll = 1;						//  次回は全部表示 2000.11.28
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし

	IPSSGenifaGetAgs( pHandle, &agsGS );

	pMem->nDisp = 1;				//	表示中

	if(pMem->szLibName[0]){
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,pMem->szLibName,wParam);
	}
	if( iRet == 1 ){
		// 2000.2.12 Bugfix
		IPSSGetMyRect ( pHandle, &rBounds );
		IPSSGetMyFrame ( pHandle, &rectFrame );
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			//	描画領域をクリップ
			rClip = agsGS->agsUser.cliprect;
			IPSSDispClip(pHandle,agsGS,&rectFrame);		// 2000.2.12 Bugfix
			bClipChanged = TRUE;
			if ( pMem->bBackCol == 0 ){
#ifdef _LINUX		// 00.10.13 K.Konomi 背景無しの時はここでロックする
				GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
				bLocked = TRUE;
#endif
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
#ifdef _LINUX	// 自分自身は後で描く
				pMem->nOverlap = 2;
#else
				pMem->nOverlap = 0;
#endif
				/// todo . 2009/11/06 補正はしない！！！
//				rBounds.left--;
//				rBounds.top--;
//				rBounds.right++;
//				rBounds.bottom++;
				IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
				pMem->nOverlap = 0;
				if(rectFrame.left || rectFrame.right || rectFrame.top || rectFrame.bottom){
					IPSSDispClip(pHandle,agsGS,&rectFrame);		// 00.10.28 K.Konomi フレーム内の時を考慮してもう一度クリップ
				}
			}
		} else {
			rClip = agsGS->agsUser.cliprect;
		}

#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		// OFFスクリーン設定 2000.07.07
/*KIMURA 2000/10/12 ベースとポップアップの両方にグラフをおくと枠にゴミを描画する start*/
//初回(nDispAll==1)は全て描画する
		if ( wParam ==IPPI_REFRESH_CHANGED && pMem->bBackCol && pMem->nDrawInside && pMem->nDispAll == 0 ){
			/* 内側のみロックする */
			RECT rInside;
			short nWide;
			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					NULL, &((IPPI_DRAW_PARTS*)lParam)->r,
				   &rInside, (short)(IPSS_RECT1 | IPSS_INSIDE_ONLY), 0,	0,
					pMem->nOutlineSize, 0, 0, 0);

			nWide = rInside.right-rInside.left+1;
			if( pMem->nOutlineSize > 0 && pMem->nOutline==0 ){
				nWide+=1;
			}
			GsLockDctx( agsGS, 1, rInside.left, rInside.top, nWide,
						rInside.bottom-rInside.top );

			bLocked = TRUE;
		} else {
			/* 全体をロックする */
			if ( pMem->bBackCol || (pMem->bBackCol==0 && wParam ==IPPI_REFRESH_OVERLAP)){	// 00.10.30 K.Konomi条件追加
				GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
				bLocked = TRUE;
			}
		}
/*KIMURA 2000/10/12 ベースとポップアップの両方にグラフをおくと枠にゴミを描画する end*/
#endif
		DrawLGraph(  pHandle, wParam, lParam, pResult );
#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		if(bLocked){
			GsUnlockDctx( agsGS );
		}
#endif

		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,((IPPI_DRAW_PARTS*)lParam)->lDispIndex);
			pMem->nOverlap = 0;
		}
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(pMem->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&((IPPI_DRAW_PARTS*)lParam)->r) == 1){
			pMem->nChanged = 1;
			pMem->nDispAll = 0;
		}
#endif
		if( pMem->nBlink ){
			FlickerParts(pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult );
		}
		if(bClipChanged){
			clip_rect(agsGS,&rClip);// 2000.2.16 Bugfix
		}
	}

	pMem->nDisp = 0;				//	表示中
		
	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.11.28 */
	if ( wParam != IPPI_REFRESH_OVERLAP ){
		pMem->nDispAll = 0;
	}

	return 0;
}

#ifdef _LINUX
BOOL LIG_IPPIOnRefresh(
			void*	pHandle,	//(i)部品ハンドル
			int 	wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
#else
BOOL IPPIOnRefresh(
			void*	pHandle,	//(i)部品ハンドル
			WORD	wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
#endif
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_REFRESH_DRAW:
		case IPPI_REFRESH_CHANGED:
		case IPPI_REFRESH_OVERLAP:
			bFlag = DrawParts( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_FLICKER_ON:
		case IPPI_REFRESH_FLICKER_OFF:
			bFlag = FlickerParts(pHandle, wParam, lParam, pResult );
			break;
	}

	return 0;
}
