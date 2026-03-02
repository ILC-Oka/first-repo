// @(h) DrawParts.cpp  [SHIMIZU_2000_12_05 ０原点の処理対応]
// @(h) DrawParts.cpp  [SHIMIZU_2000_11_30 各種補正]
// @(h) DrawParts.cpp  [KIMURA_2000_10_16 目盛り位置が違う]
// @(h) DrawParts.cpp  [KIMURA_2000_10_12 円 背景が表示されない]
// @(h) DrawParts.cpp  [KIMURA_2000_10_12 円、０を原点 180°を越える場合反対を描画してしまう]
// @(h) DrawParts.cpp  [SAKAUE_2000_10_02 境界値を実数形式以外で入力された場合0となり処理を続行する]
// @(h) DrawParts.cpp

// @(s) 
//		アナログメータ表示部品の描画関数群
//		本ファイルはINTAPANELの
//		アナログメータ表示部品に関する関数群を集めたものである。
//
//#define DEBUGMASK (1 << 1)

#include "partscommoninclude.h"
#include "AnalogMeter.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/*===========================================================================*/
/* ０原点の処理↓ 2000.12.05 */
short AmeterInCheck( short, short, short );
short AMeterDrawPie( AGSWINDOW_SYS *, rect,	short, short, short, short, short, short, short, short, short,	short, short );
/* ０原点の処理↑ 2000.12.05 */
/*===========================================================================*/

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（アナログメータ表示表示）
//
// 機能		:	アナログメータ表示表示
//
// 返り値	:	無し
//
// 機能説明	:	アナログメータ表示のメモリと各レンジの表示
//
short PNLConvBcd2Bin(WORD wBCD,short nSign,short nFlag, short *fErr)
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

long PNLConvDBcd2Bin(unsigned long ulBCD,short nSign,short nFlag,short *fErr)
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

/* GenifaDrawAMeterが長すぎてコンパイラーが落ちるので別関数とする */
/* 座標の補正 */
short CheckLinePos( short nFrom, short nTo ){
	short nRet = nTo;
	if ( abs(nFrom-nRet) <= 2 ){
		nRet = nFrom;
	}
	return( nRet );
}

/* GenifaDrawAMeterが長すぎてコンパイラーが落ちるので別関数とする */
/* 境界値、モニタ値取り出し 2000.12.16 */
static long GetNumrShort( NUM_NUM_RUN *numrData ){
	short	nWk = 0;
	long	lWk = 0;
	long	lRet;

	/* データ取り出し */
	if( numrData->nType == TYPE_LONG){
		IPSSIsNumrData( numrData, (LPVOID)&lWk );
		lRet = (long)lWk;
	} else {
		IPSSIsNumrData( numrData, (LPVOID)&nWk );
		lRet = (long)nWk;
	}

	/* 取り出し値を戻す */
	return( lRet );
}

// ==========================================================================
/**
* DrawAMeterInnerFrame \n
*   メータ内側の描画処理\n
* 
* @return	TRUE	：正常終了\n
*			FALSE	：異常終了\n
* @see		GenifaDrawAMeter
*
* @note		2009.01.21 [NSV820] アナログメータ表示改善
*								針の種類追加に伴い新規作成 kajikawa\n
*/
// ==========================================================================
static	BOOL	DrawAMeterInnerFrame(
   			LPVOID pLevel, LPVOID pGenifa,
			short StartAngle1, short EndAngle,
			_rect rDraw,_rect rInner)
{
	BOOL				bRet = TRUE;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;
	AGSWINDOW_SYS		*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	
	pen_size(agsGS,AMETER_FRAME_WIDTH,AMETER_FRAME_WIDTH);
	
	if(pData->nShape == METER_TYPE_FULL){	// 円形メータ
		draw_oval(agsGS,&rInner,pData->nMeterOuterCol,pData->nMeterInnerCol,pData->nMeterInnerCol,1,agsREP);
	} else {
		draw_pie(agsGS,&rInner,StartAngle1,EndAngle,NOLINE,pData->nMeterInnerCol,pData->nMeterInnerCol,1,agsREP);
		draw_arc(agsGS,&rInner,StartAngle1,EndAngle,pData->nMeterOuterCol,agsREP);
	}
	return( bRet );
}

// ==========================================================================
/**
* DrawAMeterOuterFrame \n
*   メータ枠（外側）の描画処理\n
* 
* @return	TRUE	：正常終了\n
*			FALSE	：異常終了\n
* @see		GenifaDrawAMeter
*
* @note		2009.01.21 [NSV820] アナログメータ表示改善
*								針の種類追加に伴い新規作成 kajikawa\n
*/
// ==========================================================================
static	BOOL	DrawAMeterOuterFrame(
   			LPVOID pLevel, LPVOID pGenifa,
			short StartAngle1, short EndAngle,
			_rect rDraw,
			POINT CenterPoint,
			 short RadH, short RadV)
{
	BOOL				bRet = TRUE;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;
	AGSWINDOW_SYS		*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	POINT EndPoint;
	
	pen_size(agsGS,AMETER_FRAME_WIDTH,AMETER_FRAME_WIDTH);
	
	if(pData->nShape == METER_TYPE_FULL){	// 円形メータ
		draw_oval(agsGS,&rDraw,pData->nMeterOuterCol,0,0,NOFILL,agsREP);
	} else {
		
		pen_color(agsGS,pData->nMeterOuterCol);
		
		draw_arc(agsGS,&rDraw,StartAngle1,EndAngle,pData->nMeterOuterCol,agsREP);
		EndPoint.x=(long)(CenterPoint.x+RadH*cos(StartAngle1*PI/1800)+0.5);
		EndPoint.y=(long)(CenterPoint.y-RadV*sin(StartAngle1*PI/1800)+0.5);
		/* 直線になるように補正 2000.11.30 */
		EndPoint.x = CheckLinePos( CenterPoint.x, EndPoint.x );
		EndPoint.y = CheckLinePos( CenterPoint.y, EndPoint.y );
		move_to(agsGS,(short)CenterPoint.x,(short)CenterPoint.y);
		line_to(agsGS,(short)EndPoint.x,(short)EndPoint.y);
		if ( CenterPoint.x != EndPoint.x ){
			EndPoint.x=(long)(CenterPoint.x+RadH*cos(EndAngle*PI/1800)+0.5);
		}
		if ( CenterPoint.y != EndPoint.y ){
			EndPoint.y=(long)(CenterPoint.y-RadV*sin(EndAngle*PI/1800)+0.5);
		}
		move_to(agsGS,(short)CenterPoint.x,(short)CenterPoint.y);
		line_to(agsGS,(short)EndPoint.x,(short)EndPoint.y);
		
	}

	return( bRet );
}

// ==========================================================================
/**
* DrawOutsideMeterQuater \n
*   1/4円メータのメータ外側にはみ出た部分の消去処理\n
* 
* @return	TRUE	：正常終了\n
*			FALSE	：異常終了\n
* @see		GenifaDrawAMeter
*
* @note		2009.01.21 [NSV820] アナログメータ表示改善
*								針の種類追加に伴い新規作成 kajikawa\n
*/
// ==========================================================================
static	BOOL	DrawOutsideMeterQuater(
   			LPVOID pLevel, LPVOID pGenifa,
			short StartAngle1, short EndAngle,
			POINT CenterPoint, short RadH, short RadV)
{
	BOOL				bRet = TRUE;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;
	AGSWINDOW_SYS		*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	
	point	xyPoints[6];						// 塗りつぶし領域の頂点座標
	poly	xyDelta;
	
	xyDelta.num_pts	= 6;								// 塗りつぶし領域の頂点数
	xyDelta.pts		= xyPoints;							// 縁の頂点数
	
#ifdef _LINUX
	pen_size(agsGS,2,2);
#else
	pen_size(agsGS,1,1);
#endif
	
	xyPoints[0].X = (long)(CenterPoint.x+RadH*cos(StartAngle1*PI/1800)+0.5);
	xyPoints[0].Y = (long)(CenterPoint.y-RadV*sin(StartAngle1*PI/1800)+0.5);
	xyPoints[1].X = CenterPoint.x;
	xyPoints[1].Y = CenterPoint.y;
	xyPoints[2].X = (long)(CenterPoint.x+RadH*cos(EndAngle*PI/1800)+0.5);
	xyPoints[2].Y = (long)(CenterPoint.y-RadV*sin(EndAngle*PI/1800)+0.5);
	
	if(pData->nDir == METER_DIRECTION_UP || pData->nDir == METER_DIRECTION_DOWN){// 表示方向：上か下
		xyPoints[3].X = xyPoints[2].X;
		xyPoints[3].Y = CenterPoint.y;
		xyPoints[4].X = xyPoints[0].X;
		xyPoints[4].Y = CenterPoint.y;
	}else{ // 表示方向：左か右
		xyPoints[3].X = CenterPoint.x;
		xyPoints[3].Y = xyPoints[2].Y;
		xyPoints[4].X = CenterPoint.x;
		xyPoints[4].Y = xyPoints[0].Y;
	}
	
	xyPoints[5].X = xyPoints[0].X;
	xyPoints[5].Y = xyPoints[0].Y;
	
	draw_poly(agsGS, &xyDelta, pData->nBackCol, pData->nBackCol, pData->nBackCol, FILL_PATTERN, agsREP);
	
	return( bRet );
}

// ==========================================================================
/**
* DrawOutsideMeterSemi \n
*   半円メータのメータ外側にはみ出た部分の消去処理\n
* 
* @return	TRUE	：正常終了\n
*			FALSE	：異常終了\n
* @see		GenifaDrawAMeter
*
* @note		2009.01.21 [NSV820] アナログメータ表示改善
*								針の種類追加に伴い新規作成 kajikawa\n
*/
// ==========================================================================
static	BOOL	DrawOutsideMeterSemi(
   			LPVOID pLevel, LPVOID pGenifa,
			short StartAngle1, short EndAngle,
			POINT CenterPoint, short RadH, short RadV)
{
	BOOL				bRet = TRUE;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;
	AGSWINDOW_SYS		*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	
	point	xyPoints[5];						// 塗りつぶし領域の頂点座標
	poly	xySquare;
	
	xySquare.num_pts	= 5;								// 塗りつぶし領域の頂点数
	xySquare.pts		= xyPoints;							// 縁の頂点数
	
	pen_size(agsGS,1,1);
	
	xyPoints[0].X = (long)(CenterPoint.x+RadH*cos(StartAngle1*PI/1800));
	xyPoints[0].Y = (long)(CenterPoint.y-RadV*sin(StartAngle1*PI/1800));
	xyPoints[1].X = (long)(CenterPoint.x+RadH*cos(EndAngle*PI/1800));
	xyPoints[1].Y = (long)(CenterPoint.y-RadV*sin(EndAngle*PI/1800));
	
	switch(pData->nDir){
		case METER_DIRECTION_UP:// 表示方向：上
			xyPoints[2].X = xyPoints[0].X;
			xyPoints[2].Y = xyPoints[0].Y + 2;
			xyPoints[3].X = xyPoints[1].X;
			xyPoints[3].Y = xyPoints[1].Y + 2;
			break;
		case METER_DIRECTION_DOWN:// 表示方向：下
			xyPoints[2].X = xyPoints[0].X;
			xyPoints[2].Y = xyPoints[0].Y - 2;
			xyPoints[3].X = xyPoints[1].X;
			xyPoints[3].Y = xyPoints[1].Y - 2;
			break;
		case METER_DIRECTION_LEFT:// 表示方向：左
			xyPoints[2].X = xyPoints[0].X + 2;
			xyPoints[2].Y = xyPoints[0].Y;
			xyPoints[3].X = xyPoints[1].X + 2;
			xyPoints[3].Y = xyPoints[1].Y;
			break;
		case METER_DIRECTION_RIGHT:// 表示方向：右
			xyPoints[2].X = xyPoints[0].X - 2;
			xyPoints[2].Y = xyPoints[0].Y;
			xyPoints[3].X = xyPoints[1].X - 2;
			xyPoints[3].Y = xyPoints[1].Y;
			break;
		}
	xyPoints[4].X = xyPoints[0].X;
	xyPoints[4].Y = xyPoints[0].Y;
	
	draw_poly(agsGS, &xySquare, pData->nBackCol, pData->nBackCol, pData->nBackCol, FILL_PATTERN, agsREP);

	return( bRet );
}

// ==========================================================================
/**
* NeedleShiftQuater \n
*   1/4円メータ時の針描画座標の移動処理\n
* 
* @return	TRUE	：正常終了\n
*			FALSE	：異常終了\n
* @see		DrawNeedle
*
* @note		2009.01.21 [NSV820] アナログメータ表示改善
*								針の種類追加に伴い新規作成 kajikawa\n
*/
// ==========================================================================
static	BOOL	NeedleShiftQuater(
   			LPVOID pLevel,POINT &CenterPoint)
{
	BOOL				bRet = TRUE;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;
	short bottom_x_shift = 0, bottom_y_shift = 0;	// 針の根元部
	
	switch(pData->nDir){
		case METER_DIRECTION_UP:// 表示方向：上		//StartAngle1=450; EndAngle=1350;
			bottom_x_shift = 0;
			bottom_y_shift = -1;
			break;
		case METER_DIRECTION_DOWN:// 表示方向：下		//StartAngle1=2250; EndAngle=3150;
			bottom_x_shift = 0;
			bottom_y_shift = 1;
			break;
		case METER_DIRECTION_LEFT:// 表示方向：左		//StartAngle1=1350; EndAngle=2250;
			bottom_x_shift = -2;
			bottom_y_shift = 0;
			break;
		case METER_DIRECTION_RIGHT:// 表示方向：右		//StartAngle1=3150; EndAngle=450;
			bottom_x_shift = 1;
			bottom_y_shift = 0;
			break;
	}
	
	CenterPoint.x += bottom_x_shift;
	CenterPoint.y += bottom_y_shift;
	
	return( bRet );
}

// ==========================================================================
/**
* NeedleShiftSemi \n
*   半円メータ時の針描画座標の移動処理\n
* 
* @return	TRUE	：正常終了\n
*			FALSE	：異常終了\n
* @see		DrawNeedle
*
* @note		2009.01.21 [NSV820] アナログメータ表示改善
*								針の種類追加に伴い新規作成 kajikawa\n
*/
// ==========================================================================
static	BOOL	NeedleShiftSemi(
   			LPVOID pLevel, POINT &CenterPoint)
{
	BOOL				bRet = TRUE;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;
	short bottom_x_shift = 0, bottom_y_shift = 0;	// 針の根元部
	
	switch(pData->nDir){
		case METER_DIRECTION_UP:// 表示方向：上			//StartAngle1=0; EndAngle=1800;
			bottom_x_shift = 0;
			bottom_y_shift = -1;
			break;
		case METER_DIRECTION_DOWN:// 表示方向：下		//StartAngle1=1800; EndAngle=3600;
			bottom_x_shift = 0;
			bottom_y_shift = 1;
			break;
		case METER_DIRECTION_LEFT:// 表示方向：左		//StartAngle1=900; EndAngle=2700;
			bottom_x_shift = -1;
			bottom_y_shift = 0;
			break;
		case METER_DIRECTION_RIGHT:// 表示方向：右		//StartAngle1=2700; EndAngle=900;
			bottom_x_shift = 1;
			bottom_y_shift = 0;
			break;
	}
	CenterPoint.x += bottom_x_shift;
	CenterPoint.y += bottom_y_shift;
	return( bRet );
}


// ==========================================================================
/**
* DrawDeltaAllow \n
*   三角針の描画処理\n
* 
* @return	TRUE	：正常終了\n
*			FALSE	：異常終了\n
* @see		DrawNeedle
*
* @note		2009.01.21 [NSV820] アナログメータ表示改善
*								針の種類追加に伴い新規作成 kajikawa\n
*/
// ==========================================================================
static	BOOL	DrawDeltaAllow(
   			LPVOID pLevel, LPVOID pGenifa,
			POINT EndPoint, POINT CenterPoint,
			double hand_thickness,
			double current_value_angle_sin, double current_value_angle_cos)
{
	BOOL				bRet = TRUE;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;
	AGSWINDOW_SYS		*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	
	point	xyPoints[4];						// 矢印頂点座標
	poly	xyArrow;
		
	xyArrow.num_pts	= 4;								// 矢印の頂点数
	xyArrow.pts		= xyPoints;							// 縁の頂点数
	   	
	xyPoints[0].X = (short)CenterPoint.x - hand_thickness * current_value_angle_sin + 0.5;
	xyPoints[0].Y = (short)CenterPoint.y - hand_thickness * current_value_angle_cos + 0.5;
	xyPoints[1].X = (short)CenterPoint.x + hand_thickness * current_value_angle_sin + 0.5;
	xyPoints[1].Y = (short)CenterPoint.y + hand_thickness * current_value_angle_cos + 0.5;
	xyPoints[2].X = (short)EndPoint.x;
	xyPoints[2].Y = (short)EndPoint.y;
	xyPoints[3].X = xyPoints[0].X;
	xyPoints[3].Y = xyPoints[0].Y;
	
#ifdef _LINUX
	//QVGAﾁｪｯｸ
	BOOL bIsQVGA = IPSSIsQVGA();
	if (bIsQVGA) {// 角度によって線が途切れるため枠も描く
		draw_poly(agsGS, &xyArrow, pData->nPointerCol, pData->nPointerCol, pData->nPointerCol, FILL_PATTERN, agsREP);
	}else{
		draw_poly(agsGS, &xyArrow, NOLINE, pData->nPointerCol, pData->nPointerCol, FILL_PATTERN, agsREP);
	}
#else
	draw_poly(agsGS, &xyArrow, pData->nPointerCol, pData->nPointerCol, pData->nPointerCol, FILL_PATTERN, agsREP);
#endif
	
	return( bRet );
}

// ==========================================================================
/**
* DrawAllowhead \n
*   鏃部分の描画処理\n
*
* @return	TRUE	：正常終了\n
*			FALSE	：異常終了\n
* @see		DrawNeedle
*
* @note		2009.01.21 [NSV820] アナログメータ表示改善
*								針の種類追加に伴い新規作成 kajikawa\n
*/
// ==========================================================================
static	BOOL	DrawAllowhead(
   			LPVOID pLevel, LPVOID pGenifa,
			POINT EndPoint, POINT CenterPoint)
{
	BOOL				bRet = TRUE;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;
	AGSWINDOW_SYS		*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	
	// 矢印針の鏃（やじり）の長さ
	double allow_thickness = NEEDLE_HEAD_LENGTH_BASIS + NEEDLE_HEAD_LENGTH_UNIT * (pData->nNeedleWidth - 1);

	double a_angle = atan2( EndPoint.y - CenterPoint.y , EndPoint.x - CenterPoint.x);
	
	float arrowHead_L_x, arrowHead_L_y, arrowHead_R_x, arrowHead_R_y;
	float newArrowHead_L_x, newArrowHead_L_y, newArrowHead_R_x, newArrowHead_R_y;
	
	point	xyPoints[4];								// 鏃の頂点座標
	poly	xyArrow;
		
	xyArrow.num_pts	= 4;								// 頂点数
	xyArrow.pts		= xyPoints;

	// 鏃の左端部
	arrowHead_L_x = allow_thickness * (-1) * COS30;
	arrowHead_L_y = allow_thickness * (-1) * SIN30;

	// 鏃の右端部
	arrowHead_R_x = arrowHead_L_x;
	arrowHead_R_y = allow_thickness * SIN30;

	// 鏃の左端部 の回転
	newArrowHead_L_x = arrowHead_L_x * cos(a_angle) - arrowHead_L_y * sin(a_angle);
	newArrowHead_L_y = arrowHead_L_x * sin(a_angle) + arrowHead_L_y * cos(a_angle);
	
	// 鏃の右端部 の回転
	newArrowHead_R_x = arrowHead_R_x * cos(a_angle) - arrowHead_R_y * sin(a_angle);
	newArrowHead_R_y = arrowHead_R_x * sin(a_angle) + arrowHead_R_y * cos(a_angle);
	
	// 鏃の左端部 の移動
	newArrowHead_L_x += EndPoint.x;
	newArrowHead_L_y += EndPoint.y;
	
	// 鏃の右端部 の移動
	newArrowHead_R_x += EndPoint.x;
	newArrowHead_R_y += EndPoint.y;
	
	xyPoints[0].X = (short)newArrowHead_L_x;
	xyPoints[0].Y = (short)newArrowHead_L_y;
	xyPoints[1].X = (short)EndPoint.x;
	xyPoints[1].Y = (short)EndPoint.y;
	xyPoints[2].X = (short)newArrowHead_R_x;
	xyPoints[2].Y = (short)newArrowHead_R_y;
	xyPoints[3].X = (short)EndPoint.x;
	xyPoints[3].Y = (short)EndPoint.y;
	
#ifdef _LINUX
	// 色番号に[+256]すると連続直線を閉じない 
	draw_polyline( agsGS, &xyArrow, pData->nPointerCol, agsREP );
#else
	move_to(agsGS,xyPoints[0].X,xyPoints[0].Y);
	for(int i=1;i<xyArrow.num_pts;i++){
		line_to(agsGS,xyPoints[i].X,xyPoints[i].Y);
		if( pData->nNeedleWidth > 1 ){	// 1/4補完円描画
			if( i+1 < xyArrow.num_pts ){
				draw_Boldpoly( agsGS, &xyPoints[i-1] );
			}
		}
	}
#endif
	
	return( bRet );
}

// ==========================================================================
/**
* DrawNeedle \n
*   針の描画処理\n
* 
* @return	TRUE	：正常終了\n
*			FALSE	：異常終了\n
* @see		GenifaDrawAMeter
*
* @note		2009.01.21 [NSV820] アナログメータ表示改善
*								針の種類追加に伴い新規作成 kajikawa\n
*/
// ==========================================================================
static	BOOL	DrawNeedle(
   			LPVOID pLevel, LPVOID pGenifa,
			short StartAngle1, short EndAngle, short MonitorAngle,
			POINT CenterPoint,
			short RadH, short RadV)
{
	BOOL				bRet = TRUE;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;
	AGSWINDOW_SYS		*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	POINT EndPoint;
	   	
	pen_color(agsGS,pData->nPointerCol);
	pen_size(agsGS,pData->nNeedleWidth,pData->nNeedleWidth);
	
	double PointerAngle = MonitorAngle*PI/1800;
	const double current_value_angle_cos =  cos(PointerAngle);
	const double current_value_angle_sin =  sin(PointerAngle);

	//針の垂直方向の長さと水平方向の長さを短くする（針の先端突き抜け防止）
//==================================================
// [NSv3 Porting] changes for needle length
//==================================================
#ifdef _LINUX
	if(pData->nNeedleWidth != 1){
		RadH = RadH -1; //- (AMETER_FRAME_WIDTH + 1);//1
   		RadV = RadV -1; //- (AMETER_FRAME_WIDTH + 1);//1
	}else{
		RadH = RadH -1;//- (AMETER_FRAME_WIDTH );	// needle height change
		RadV = RadV  -1;//- (AMETER_FRAME_WIDTH );  //
	}
	if(RadH<1) { RadH=1; }
	if(RadV<1) { RadV=1; }

#else
	if(pData->nNeedleWidth != 1){
		RadH = RadH - (AMETER_FRAME_WIDTH + 1);
   		RadV = RadV - (AMETER_FRAME_WIDTH + 1);
	}else{
		RadH = RadH - (AMETER_FRAME_WIDTH);
		RadV = RadV - (AMETER_FRAME_WIDTH);
	}
#endif
	if(RadH<1) { RadH=1; }
	if(RadV<1) { RadV=1; }

	//針が最小値か最大値のとき、メータ枠に隠れないようにする
	switch(pData->nShape){
	
	case METER_TYPE_QUATER:
		NeedleShiftQuater(pLevel,CenterPoint);
		//1ドット幅の針がメータ枠に隠れないための処理、2ドットで描く
		if(StartAngle1 == MonitorAngle && pData->nNeedleWidth != 3){
			pen_size(agsGS,2,2);
		} else if(EndAngle == MonitorAngle && pData->nNeedleWidth != 3){
			pen_size(agsGS,2,2);
		}
		break;
	case METER_TYPE_SEMI:
		NeedleShiftSemi(pLevel,CenterPoint);
		//1ドット幅の針がメータ枠に隠れないための処理、2ドットで描く
		if(StartAngle1 == MonitorAngle && pData->nNeedleWidth != 3){
			pen_size(agsGS,2,2);
		} else if(EndAngle == MonitorAngle && pData->nNeedleWidth != 3){
			pen_size(agsGS,2,2);
		}
		break;
	case METER_TYPE_FULL:
		break;
	default:
		break;
	}
	
	EndPoint.x=(long)(CenterPoint.x+RadH*current_value_angle_cos+0.5);
	EndPoint.y=(long)(CenterPoint.y-RadV*current_value_angle_sin+0.5);

	if(pData->nNeedleType==NEEDLE_TYPE_DELTA){	// 三角矢印針
		
		// 三角矢印針の底辺（半分）の長さ （針自体の長さの7%とする）
		double hand_thickness = (min(RadH,RadV)>=NEEDLE_LENGTH_MIN) ? (min(RadH,RadV) * 0.07) : 1.0;
		pen_size(agsGS,1,1);
		DrawDeltaAllow(pLevel,pGenifa,EndPoint,CenterPoint,hand_thickness,
			current_value_angle_sin,current_value_angle_cos);
		
	}else{
		
		/* 角度90°の倍数の場合は針を直線に補正する 2000.11.30 */
		if ( MonitorAngle==0 || MonitorAngle==1800 ){
			EndPoint.y = CenterPoint.y;
		} else if ( MonitorAngle==900 || MonitorAngle==2700 ){
			EndPoint.x = CenterPoint.x;
		}
		
		move_to(agsGS,(short)EndPoint.x,(short)EndPoint.y);// 針の描画
		line_to(agsGS,(short)CenterPoint.x,(short)CenterPoint.y);
	
		if(pData->nNeedleType==NEEDLE_TYPE_ALLOW){// 鏃部分の描画処理
			if(pData->nShape != METER_TYPE_FULL){
				//1ドット幅の針がメータ枠に隠れないための処理、やじり部分は本来の線幅で描く
				if(StartAngle1 == MonitorAngle && pData->nNeedleWidth == 1){
					pen_size(agsGS,1,1);
				} else if(EndAngle == MonitorAngle && pData->nNeedleWidth == 1){
					pen_size(agsGS,1,1);
				}
			}
			DrawAllowhead(pLevel,pGenifa,EndPoint,CenterPoint);
		}
	}
	return( bRet );
}

/**
* @todo 1.長すぎてコンパイラーが落ちるので別関数とする
* @todo 2.現在値がレンジ３の間でない？
* @todo 3.[NSV660] 2006.02.03 APT05-124対応（ある特定の値によりﾒｰﾀ塗りつぶし領域がおかしくなる）
*/
/* アナログメータ描画 */
void GenifaDrawAMeter(
	LPVOID			pHandle,
	LPVOID			pGenifa,
	_rect			*pRect,
	LPVOID			pLevel )
{
	AGSWINDOW_SYS		*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	PPANEL_AMETER_RUN	pData  = (PPANEL_AMETER_RUN)pLevel;

	BOOL	b1=TRUE;	// レンジ１描画フラグ
	BOOL	b2=TRUE;	// レンジ２描画フラグ
	BOOL	b3=TRUE;	// レンジ３描画フラグ
	short	nLength;	// 描画するアナログメータ表示の画面上の長さ
	short	nBrd1;		// 境界線２（小さい方）までのサイズ
	short	nBrd2;		// 境界線１（大きい方）までのサイズ

	short	nCol1;		// レンジ１色
	short	nCol2;		// レンジ２色
	short	nCol3;		// レンジ３色

	short	nBackCol1;
	short	nBackCol2;
	short	nBackCol3;

	short	nWk;
	WORD	wWk;
	ULONG	ulWk;
	long	lData;		// 現在の値
	long	lRange;		// 実値の最大長（最大値－最小値）
	long	lRngMax;	// 最大値
	long	lRng1;		// 境界値１
	long	lRng2;		// 境界値２
	long	lRngMin;	// 最小値
	float	fData;		// 現在の値
	float	fRange;		// 実値の最大長（最大値－最小値）
	float	fRngMax;	// 最大値
	float	fRng1;		// 境界値１
	float	fRng2;		// 境界値２
	float	fRngMin;	// 最小値
	double	dRaito;		// 指定サイズと実際のサイズの割合
	double	dOffset;
	short nErr;
	short nOfstPos=0;
	_rect rOut,rMiddle,rMiddle1,rInner,rDraw,rDraw_temp,rDraw_B;
//====================================================================================	
// [NSV3 Porting] Variables for rectangle bound backup
//====================================================================================	
#ifdef _LINUX
	rDraw_temp,rDraw_B;
#endif /*_LINUX*/
	short temp,temp1,tempV,tempH;
	short FillPattern,LineColr=0;
	short StartAngle1,StartAngle2,StartAngle3,EndAngle,OffsetStart,OffsetEnd,MonitorAngle,ZeroAngle;
	POINT StartPoint,EndPoint,CenterPoint;
	short RadH,RadV,RadH1,RadV1,RadH2,RadV2,RadH3,RadV3;	// 2000.2.15
	double pi=3.1415926;
	double IncAngle;
	BOOL bPlus;

	short	nZeroNo;		/* 2000.12.05 原点０の対応 */
	short	nOval=FALSE;	/* 2003.03.19 円描画対策用：モニタ値が最小値に近く無い時ONする */

	// 境界値の取り出し
	switch( pData->nDataFormate ){
		case 0: // short
#ifdef _LINUX		// 00.9.27 K.Konomi NS-Dで一度もプロパティ設定OKをしてない時、Min/MaxがLongになっている不具合を吸収
             //todo 1
			lRngMax = GetNumrShort( &pData->numrRngMax );
			lRng1   = GetNumrShort( &pData->numrRngBrd1 );
			lRng2   = GetNumrShort( &pData->numrRngBrd2 );
			lRngMin = GetNumrShort( &pData->numrRngMin );
			lData   = GetNumrShort( &pData->numrMonita );
             //todo 1
#else
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&nWk );
			lRngMax = (long)nWk;
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&nWk );
			lRng1 = (long)nWk;
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&nWk );
			lRng2 = (long)nWk;
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&nWk );
			lRngMin = (long)nWk;
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&nWk );
			lData = (long)nWk;
#endif
			break;		
		case 1: // word
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&wWk );
			lRngMax = (long)wWk;
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&wWk );
			lRng1 = (long)wWk;
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&wWk );
			lRng2 = (long)wWk;
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&wWk );
			lRngMin = (long)wWk;
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&wWk );
			lData = (long)wWk;
			break;		
		case 2: // long
			IPSSIsNumrData( &pData->numrRngMax,  (LPVOID)&lRngMax );
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&lRng1 );
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&lRng2 );
			IPSSIsNumrData( &pData->numrRngMin,  (LPVOID)&lRngMin );
			IPSSIsNumrData( &pData->numrMonita,  (LPVOID)&lData );
			fRngMax = (float)lRngMax;
			fRng1 = (float)lRng1;
			fRng2 = (float)lRng2;
			fRngMin = (float)lRngMin;
			fData = (float)lData;
			break;		
		case 3:	// ulong
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&ulWk );
			lRngMax = (long)ulWk;
			fRngMax = (float)ulWk;		// 2000.2.11
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&ulWk );
			lRng1 = (long)ulWk;
			fRng1 = (float)ulWk;		// 2000.2.11
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&ulWk );
			lRng2 = (long)ulWk;
			fRng2 = (float)ulWk;		// 2000.2.11
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&ulWk );
			lRngMin = (long)ulWk;
			fRngMin = (float)ulWk;		// 2000.2.11
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&ulWk );
			lData = (long)ulWk;
			fData = (float)ulWk;		// 2000.2.11
			break;		
		case 4:	// BCD2
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&wWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&wWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&wWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&wWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&wWk );
			lData = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
			if( nErr ) return;
			break;		
		case 5:	// BCD2L
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&ulWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&ulWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&ulWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&ulWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&ulWk );
			lData = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
			if( nErr ) return;
			break;		
		case 6:	// BCD1
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&wWk );// 2000.2.11
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&wWk );// 2000.2.11
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&wWk );// 2000.2.11
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&wWk );// 2000.2.11
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&wWk );
			lData = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
			if( nErr ) return;
			break;		
		case 7:	// BCD1L
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&ulWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&ulWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&ulWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&ulWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&ulWk );
			lData = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
			if( nErr ) return;
			break;		
		case 8:	// BCD2S
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&wWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&wWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&wWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&wWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&wWk );
			lData = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
			if( nErr ) return;
			break;		
		case 9:	// BCD2SL
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&ulWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&ulWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&ulWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&ulWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&ulWk );
			lData = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
			if( nErr ) return;
			break;		
		case 10:
			IPSSIsNumrData( &pData->numrRngMax,  (LPVOID)&fRngMax );
			IPSSIsNumrData( &pData->numrRngBrd1,  (LPVOID)&fRng1 );
			IPSSIsNumrData( &pData->numrRngBrd2,  (LPVOID)&fRng2 );
			IPSSIsNumrData( &pData->numrRngMin,  (LPVOID)&fRngMin );
			IPSSIsNumrData( &pData->numrMonita,  (LPVOID)&fData );
#ifdef _LINUX
			// [SAKAUE_2000_10_02]
			// [境界値を実数形式以外で入力された場合実数データとして認識できなくなる]
			// [実数データとしてOKかどうかの判定を追加する]
			// [実数データとして認められない場合は0となり処理を続行する]
			// [Start]
			_isnan_os9( &fRngMax );
			_isnan_os9( &fRng1 );
			_isnan_os9( &fRng2 );
			_isnan_os9( &fRngMin );
			_isnan_os9( &fData );
			// [End]
#endif
			break;		
	}

	// 各レンジの色の取り出し
	IPSSIsNumrData( &pData->numrRngCol1, (LPVOID)&nCol1 );
	IPSSIsNumrData( &pData->numrRngCol2, (LPVOID)&nCol2 );
	IPSSIsNumrData( &pData->numrRngCol3, (LPVOID)&nCol3 );

	// 各レンジの背景色の取り出し
	IPSSIsNumrData( &pData->numrBackCol1, (LPVOID)&nBackCol1 );
	IPSSIsNumrData( &pData->numrBackCol2, (LPVOID)&nBackCol2 );
	IPSSIsNumrData( &pData->numrBackCol3, (LPVOID)&nBackCol3 );

	// 描画範囲の矩形を取得
	rOut.Xmin=pRect->Xmin;
	rOut.Xmax=pRect->Xmax;
	rOut.Ymin=pRect->Ymin;
	rOut.Ymax=pRect->Ymax;

	switch(pData->nShape){
	case 0:					//	1/4円
		IncAngle=pi/(2*pData->nDivNum);
		nLength = 900;
		switch(pData->nDir){
		case 0:
			rOut.Ymax+=(rOut.Ymax-rOut.Ymin);
			StartAngle1=450;
			StartAngle2=750;
			StartAngle3=1050;
			EndAngle=1350;
			break;
		case 1:
			rOut.Ymin-=(rOut.Ymax-rOut.Ymin);
			StartAngle1=2250;
			StartAngle2=2550;
			StartAngle3=2850;
			EndAngle=3150;
			break;
		case 2:
			rOut.Xmax+=(rOut.Xmax-rOut.Xmin);
			StartAngle1=1350;
			StartAngle2=1650;
 			StartAngle3=1950;
			EndAngle=2250;
			break;
		case 3:
			rOut.Xmin-=(rOut.Xmax-rOut.Xmin);
			StartAngle1=3150;
			StartAngle2=3450;
			StartAngle3=150;
			EndAngle=450;
			break;
		}
		break;
	case 1:					//	半円
		IncAngle=pi/pData->nDivNum;
		nLength = 1800;
		switch(pData->nDir){
		case 0:
			rOut.Ymax+=(rOut.Ymax-rOut.Ymin);
			StartAngle1=0;
			StartAngle2=600;
			StartAngle3=1200;
			EndAngle=1800;
			break;
		case 1:
			rOut.Ymin-=(rOut.Ymax-rOut.Ymin);
			StartAngle1=1800;
			StartAngle2=2400;
			StartAngle3=3000;
			/* 半円で下向きの場合は最終角度を0ではなく3600にする 2000.11.30 */
			EndAngle=3600;
			break;
		case 2:
			rOut.Xmax+=(rOut.Xmax-rOut.Xmin);
			StartAngle1=900;
			StartAngle2=1500;
			StartAngle3=2100;
			EndAngle=2700;
			break;
		case 3:
			rOut.Xmin-=(rOut.Xmax-rOut.Xmin);
			StartAngle1=2700;
			StartAngle2=3300;
			StartAngle3=300;
			EndAngle=900;
			break;
		}
		break;
	case 2:					//	円
		IncAngle=2*pi/pData->nDivNum;
		LineColr=NOLINE;
		nLength = 3600;
		switch(pData->nDir){
		case 0:
			StartAngle1=900;
			StartAngle2=2100;
			StartAngle3=3300;
			EndAngle=900;
			break;
		case 1:
			StartAngle1=2700;
			StartAngle2=300;
			StartAngle3=1500;
			EndAngle=2700;
			break;
		case 2:
			StartAngle1=1800;
			StartAngle2=3000;
			StartAngle3=600;
			EndAngle=1800;
			break;
		case 3:
			StartAngle1=0;
			StartAngle2=1200;
			StartAngle3=2400;
			EndAngle=3600;
			break;
		}
		break;
	}

	/* 外接矩形サイズ補正 2000.11.30 */
	/* 下向き、右向き、円の場合 */
//==================================================================
// [NSV3 Porting] <Commom changes for 9198,9724,10641,10047,10223>
//==================================================================
#ifndef _LINUX
	if ( pData->nDir==1 || pData->nDir==3 || pData->nShape==2 ){
		/// todo 3. APT05-124 ﾒｰﾀ塗りつぶしがはみ出してしまう件修正
		rOut.Xmax += 2;
		rOut.Ymax += 2;
	}
	/* 上向き半円の場合 */
	else if ( pData->nDir==0 && pData->nShape==1 ){
		/// todo 3. APT05-124 ﾒｰﾀ塗りつぶしがはみ出してしまう件修正
		rOut.Xmax += 2;
	}
	/* 左向き半円の場合 */
	else if ( pData->nDir==2 && pData->nShape==1 ){
		/// todo 3. APT05-124 ﾒｰﾀ塗りつぶしがはみ出してしまう件修正
		rOut.Ymax += 2;
	}
#endif/*_LINUX*/
#ifdef _LINUX
	if ( pData->nDir==0 && pData->nShape==0 ){
		rOut.Xmax -= 1;
	}
#endif/*_LINUX*/
	short rad,wide;
	if(pData->bDivLine){				//	目盛り線有り/無し
		if(pData->nDivPos>=0 && pData->nDivLineSize>=0){
			rad=min((rOut.Xmax-rOut.Xmin),(rOut.Ymax-rOut.Ymin));
			wide=pData->nDivLineSize+pData->nDivPos;
			if(wide>rad/2){
				temp=pData->nDivLineSize/wide*rad/2-1;
				temp1=pData->nDivPos/wide*rad/2-1;
				if(temp<0) temp=0;
				if(temp1<0) temp1=0;
			}else{
				temp=pData->nDivLineSize;
				temp1=pData->nDivPos;
			}
			rMiddle=rOut;
			rMiddle1.Xmin=rOut.Xmin+temp;
			rMiddle1.Xmax=rOut.Xmax-temp;
			rMiddle1.Ymin=rOut.Ymin+temp;
			rMiddle1.Ymax=rOut.Ymax-temp;

			rDraw.Xmin=rMiddle1.Xmin+temp1;
			rDraw.Xmax=rMiddle1.Xmax-temp1;
			rDraw.Ymin=rMiddle1.Ymin+temp1;
			rDraw.Ymax=rMiddle1.Ymax-temp1;

			tempH=((rDraw.Xmax-rDraw.Xmin)/2)*pData->nMeterWidth/100;
			tempV=((rDraw.Ymax-rDraw.Ymin)/2)*pData->nMeterWidth/100;
			rInner.Xmin=rDraw.Xmin+tempH;
			rInner.Xmax=rDraw.Xmax-tempH;
			rInner.Ymin=rDraw.Ymin+tempV;
			rInner.Ymax=rDraw.Ymax-tempV;
		}else if(pData->nDivPos>=0 && pData->nDivLineSize<0){
/*KIMURA 2000/10/16 目盛り位置が違う start*/
/* コーディングケアレスミス */
/*			rad=min((rOut.Xmax-rOut.Xmin),(rOut.Ymax,rOut.Ymin));*/
			rad=min((rOut.Xmax-rOut.Xmin),(rOut.Ymax-rOut.Ymin));
/*KIMURA 2000/10/16 目盛り位置が違う end*/
			if(pData->nDivPos>=rad/2){
				temp1=rad/2-1;
				if(temp1<0) temp1=0;
			}else{
				temp1=pData->nDivPos;
			}
			if(abs(pData->nDivLineSize)>temp1){
				temp=temp1;
			}else{
				temp=abs(pData->nDivLineSize);
			}

			rMiddle1=rOut;
			rMiddle.Xmin=rMiddle1.Xmin+temp;
			rMiddle.Xmax=rMiddle1.Xmax-temp;
			rMiddle.Ymin=rMiddle1.Ymin+temp;
			rMiddle.Ymax=rMiddle1.Ymax-temp;

			rDraw.Xmin=rMiddle1.Xmin+temp1;
			rDraw.Xmax=rMiddle1.Xmax-temp1;
			rDraw.Ymin=rMiddle1.Ymin+temp1;
			rDraw.Ymax=rMiddle1.Ymax-temp1;

			tempH=((rDraw.Xmax-rDraw.Xmin)/2)*pData->nMeterWidth/100;
			tempV=((rDraw.Ymax-rDraw.Ymin)/2)*pData->nMeterWidth/100;
			rInner.Xmin=rDraw.Xmin+tempH;
			rInner.Xmax=rDraw.Xmax-tempH;
			rInner.Ymin=rDraw.Ymin+tempV;
			rInner.Ymax=rDraw.Ymax-tempV;
		}else if(pData->nDivPos<0 && pData->nDivLineSize<0){
			rDraw=rOut;

			tempH=((rDraw.Xmax-rDraw.Xmin)/2)*pData->nMeterWidth/100;
			tempV=((rDraw.Ymax-rDraw.Ymin)/2)*pData->nMeterWidth/100;
			rInner.Xmin=rDraw.Xmin+tempH;
			rInner.Xmax=rDraw.Xmax-tempH;
			rInner.Ymin=rDraw.Ymin+tempV;
			rInner.Ymax=rDraw.Ymax-tempV;

			rad=min((rInner.Xmax-rInner.Xmin),(rInner.Ymax-rInner.Ymin));
			wide=abs(pData->nDivPos)+abs(pData->nDivLineSize);
			if(wide>rad/2){
				temp=abs(pData->nDivLineSize)/wide*rad/2-1;
				temp1=abs(pData->nDivPos)/wide*rad/2-1;
				if(temp<0) temp=0;
				if(temp1<0) temp1=0;
			}else{
				temp=abs(pData->nDivLineSize);
				temp1=abs(pData->nDivPos);
			}

			rMiddle1.Xmin=rInner.Xmin+temp1;
			rMiddle1.Xmax=rInner.Xmax-temp1;
			rMiddle1.Ymin=rInner.Ymin+temp1;
			rMiddle1.Ymax=rInner.Ymax-temp1;

			rMiddle.Xmin=rMiddle1.Xmin+temp;
			rMiddle.Xmax=rMiddle1.Xmax-temp;
			rMiddle.Ymin=rMiddle1.Ymin+temp;
			rMiddle.Ymax=rMiddle1.Ymax-temp;
		}else if(pData->nDivPos<0 && pData->nDivLineSize>=0){
			rDraw=rOut;

			tempH=((rDraw.Xmax-rDraw.Xmin)/2)*pData->nMeterWidth/100;
			tempV=((rDraw.Ymax-rDraw.Ymin)/2)*pData->nMeterWidth/100;
			rInner.Xmin=rDraw.Xmin+tempH;
			rInner.Xmax=rDraw.Xmax-tempH;
			rInner.Ymin=rDraw.Ymin+tempV;
			rInner.Ymax=rDraw.Ymax-tempV;

			rad=min((rInner.Xmax-rInner.Xmin),(rInner.Ymax-rInner.Ymin));
			if(abs(pData->nDivPos)>rad/2){
				temp1=rad/2-1;
				if(temp1<0) temp1=0;
			}else{
				temp1=abs(pData->nDivPos);
			}
			if(pData->nDivLineSize>temp1){
				temp=temp1;
			}else{
				temp=pData->nDivLineSize;
			}
	
			rMiddle1.Xmin=rInner.Xmin+temp1;
			rMiddle1.Xmax=rInner.Xmax-temp1;
			rMiddle1.Ymin=rInner.Ymin+temp1;
			rMiddle1.Ymax=rInner.Ymax-temp1;

			rMiddle.Xmin=rMiddle1.Xmin-temp;
			rMiddle.Xmax=rMiddle1.Xmax+temp;
			rMiddle.Ymin=rMiddle1.Ymin-temp;
			rMiddle.Ymax=rMiddle1.Ymax+temp;
		}
	}else{
		temp=temp1=0;
		rDraw=rOut;
		tempH=((rDraw.Xmax-rDraw.Xmin)/2)*pData->nMeterWidth/100;
		tempV=((rDraw.Ymax-rDraw.Ymin)/2)*pData->nMeterWidth/100;
		rInner.Xmin=rDraw.Xmin+tempH;
		rInner.Xmax=rDraw.Xmax-tempH;
		rInner.Ymin=rDraw.Ymin+tempV;
		rInner.Ymax=rDraw.Ymax-tempV;
	}

	CenterPoint.x=rDraw.Xmin+(rDraw.Xmax-rDraw.Xmin)/2;
	CenterPoint.y=rDraw.Ymin+(rDraw.Ymax-rDraw.Ymin)/2;
//====================================================
// [NSV3 Porting] Planio 329 : changes made for incorrect circle filling
//====================================================
#ifdef _LINUX

	rDraw_temp=rDraw;// backup for back arc and line drawing .

#endif


/******************************************************************************************************************/

//	ﾒｰﾀ内側描画
	// 針描画改善に伴い、メータ内側描画の順番を変更 2009.01.23 kajikawa

	RadH=(rDraw.Xmax-rDraw.Xmin)/2;
	RadV=(rDraw.Ymax-rDraw.Ymin)/2;
	RadH1=(rInner.Xmax-rInner.Xmin)/2;
	RadV1=(rInner.Ymax-rInner.Ymin)/2;
	
	pen_size(agsGS,1,1 );	/* DB5627:無関係の線の太さが変わる */

	if( pData->nDataFormate == 2 || pData->nDataFormate == 3 || pData->nDataFormate == 10){	// long,ulong,float
			fRange = fRngMax - fRngMin;
			dOffset = 0;
		if ( fRange <= 0.000001 ) return;	
	}else{
			lRange = lRngMax - lRngMin;
			dOffset = 0;
		if ( lRange <= 1 ) return;	
	}

	// 実表示サイズと指定サイズの割合を算出
	if( pData->nDataFormate == 2 || pData->nDataFormate == 3 || pData->nDataFormate == 10){		// 2000.2.23
		dRaito = (double)fRange / (double)nLength;
	}else{
		dRaito = (double)lRange / (double)nLength;
	}

	dOffset /= dRaito;

	OffsetStart = StartAngle1;
	OffsetEnd = EndAngle;

	if(pData->nDataFormate == 2 || pData->nDataFormate == 3 || pData->nDataFormate == 10){
		if ( fRng1 < fRngMin ) fRng1 = fRngMin;
		if ( fRng1 > fRngMax ) fRng1 = fRngMax;
		if ( fRng2 < fRngMin ) fRng2 = fRngMin;
		if ( fRng2 > fRngMax ) fRng2 = fRngMax;

		if ( fRng2 == fRngMin ){	// レンジ２－３の境界無しの場合
			nBrd1 = -1;				// 　レンジ３を非表示にする
			b3    = FALSE;
		}else{
			nBrd1 = (short)( (double)(fRng2-fRngMin)/dRaito );
		}

		if ( fRng1 <= fRng2   ||	// レンジ２が無い場合または
			 fRng1 == fRngMin ){	// レンジ１－２の境界無しの場合
			nBrd2 = -1;				//	 レンジ２を非表示にする
			b2    = FALSE;
		}else{
			nBrd2 = (short)( (double)(fRng1-fRngMin)/dRaito );
		}
		/* 余計な描画をしない 00/12/27 追加 */
		if( fRngMax <= fRng1 || fRngMax <= fRng2 || fRngMax <= fRngMin ){
			b1 = FALSE;
		}
	}else{
		if ( lRng1 < lRngMin ) lRng1 = lRngMin;
		if ( lRng1 > lRngMax ) lRng1 = lRngMax;
		if ( lRng2 < lRngMin ) lRng2 = lRngMin;
		if ( lRng2 > lRngMax ) lRng2 = lRngMax;

		if ( lRng2 == lRngMin ){	// レンジ２－３の境界無しの場合
			nBrd1 = -1;				// 　レンジ３を非表示にする
			b3    = FALSE;
		}else{
			nBrd1 = (short)( (double)(lRng2-lRngMin)/dRaito );
		}

		if ( lRng1 <= lRng2   ||	// レンジ２が無い場合または
			 lRng1 == lRngMin ){	// レンジ１－２の境界無しの場合
			nBrd2 = -1;				//	 レンジ２を非表示にする
			b2    = FALSE;
		}else{
			nBrd2 = (short)( (double)(lRng1-lRngMin)/dRaito );
		}
		/* 余計な描画をしない 00/12/27 追加 */
		if( lRngMax <= lRng1 || lRngMax <= lRng2 || lRngMax <= lRngMin ){
			b1 = FALSE;
		}
	}
	
	if(pData->nRoundDir==1){	// 0:時計周り 1:反時計周り
		StartAngle2=(nBrd1 != -1)? (OffsetStart+nBrd1):OffsetStart;
		if( StartAngle2 >= 3600 ) StartAngle2 -= 3600;
		StartAngle3=(nBrd2 != -1)? (OffsetStart+nBrd2):StartAngle2;
		if( StartAngle3 >= 3600 ) StartAngle3 -= 3600;
	}else{
		// T.Sota 2001.1.22 修正 レンジ１とレンジ２の境界が同じ時塗りつぶしがおかしくなる件
		StartAngle3=(nBrd1 != -1)? (OffsetEnd-nBrd1):OffsetEnd;
		if( StartAngle3 < 0 ) StartAngle3 += 3600;
		StartAngle2=(nBrd2 != -1)? (OffsetEnd-nBrd2):StartAngle3;
		if( StartAngle2 < 0 ) StartAngle2 += 3600;
	}
	

	// 背景色で塗りつぶし
	FillPattern=1;	
/*KIMURA 2000/10/11 背景が表示されない start*/


		//====================================================
		// [NSV3 Porting] Planio 329 : changes made for incorrect circle filling 
		//====================================================

#ifndef _LINUX  // changes made for planio 329 analog meter filling incorrect @ full circle 149,150,151





#ifndef _LINUX  // changes made for planio 329 analog meter filling incorrect @ full circle 149,150,151

	if(pData->nRoundDir==1){	// 0:時計周り 1:反時計周り
		// T.Sota 2001.1.22 修正 レンジ１とレンジ２の境界が同じ時塗りつぶしがおかしくなる件
		if(b3){
			if(OffsetStart < StartAngle2){
				draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
			}else{
				draw_pie(agsGS,&rDraw,OffsetStart, 3600,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
				draw_pie(agsGS,&rDraw, 0,StartAngle2,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
			}
		}
		if(b2){
			if(StartAngle2 < StartAngle3){
				draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
			}else{
				draw_pie(agsGS,&rDraw,StartAngle2, 3600,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
				draw_pie(agsGS,&rDraw, 0,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
			}
		}
		if(b1){
			if(StartAngle3 < OffsetEnd){
				draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
			}else{
				draw_pie(agsGS,&rDraw,StartAngle3, 3600,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
				draw_pie(agsGS,&rDraw, 0,OffsetEnd,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
			}
		}
	}else{// 各レンジの背景色描画
		if(b1){
			if(OffsetStart < StartAngle2){
				draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
			}else{
				draw_pie(agsGS,&rDraw,OffsetStart, 3600,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
				draw_pie(agsGS,&rDraw, 0,StartAngle2,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
			}
		}
		if(b2){
			if(StartAngle2 < StartAngle3){
				draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
			}else{
				draw_pie(agsGS,&rDraw,StartAngle2, 3600,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
				draw_pie(agsGS,&rDraw, 0,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
			}
		}
		if(b3){
			if(StartAngle3 < OffsetEnd){
				draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
			}else{
				draw_pie(agsGS,&rDraw,StartAngle3, 3600,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
				draw_pie(agsGS,&rDraw, 0,OffsetEnd,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
			}
		}
	}


#endif

		//====================================================
		// [NSV3 Porting] changes made for correct filling for circle sector
		//====================================================

#ifdef _LINUX // corrected changes according to the changes provided in NSV2 

if(pData->nRoundDir==1){	// 0:時計周り 1:反時計周り
		// T.Sota 2001.1.22 修正 レンジ１とレンジ２の境界が同じ時塗りつぶしがおかしくなる件
		if(b3){
			if(OffsetStart < StartAngle2){
				draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
			}else{
				if(OffsetStart != 3600) draw_pie(agsGS,&rDraw,OffsetStart, 3600,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP); // planio 329
				if(StartAngle2 != 0)draw_pie(agsGS,&rDraw, 0,StartAngle2,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);//329
			}
		}
		if(b2){
			if(StartAngle2 < StartAngle3){
				draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
			}else{
				if(StartAngle2 != 3600) draw_pie(agsGS,&rDraw,StartAngle2, 3600,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP); // 329
				if(StartAngle3 != 0) draw_pie(agsGS,&rDraw, 0,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);// 329
			}
		}
		if(b1){
			if(StartAngle3 < OffsetEnd){
				draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
			}else{
				if(StartAngle3 != 3600) draw_pie(agsGS,&rDraw,StartAngle3, 3600,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);// 329
				if(OffsetEnd != 0) draw_pie(agsGS,&rDraw, 0,OffsetEnd,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);//329
			}
		}
	}else{// 各レンジの背景色描画
		if(b1){
			if(OffsetStart < StartAngle2){
				draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
			}else{
				if(OffsetStart != 3600) draw_pie(agsGS,&rDraw,OffsetStart, 3600,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);//329
				if(StartAngle2 != 0) draw_pie(agsGS,&rDraw, 0,StartAngle2,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);//329
			}
		}
		if(b2){
			if(StartAngle2 < StartAngle3){
				draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
			}else{
				if(StartAngle2 != 3600) draw_pie(agsGS,&rDraw,StartAngle2, 3600,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);//329
				if(StartAngle3 != 0) draw_pie(agsGS,&rDraw, 0,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);//329
			}
		}
		if(b3){
			if(StartAngle3 < OffsetEnd){
				draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
			}else{
				if(StartAngle3 != 3600) draw_pie(agsGS,&rDraw,StartAngle3, 3600,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);//329
				if(OffsetEnd != 0) draw_pie(agsGS,&rDraw, 0,OffsetEnd,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);//329
			}
		}
	}
	
#endif	




#endif


//====================================================
// [NSV3 Porting]: analogmeter filling bhind lines .
//====================================================
#ifdef _LINUX
		if (pData->nShape==1 ){
				if(pData->nDir==0 ){
				rDraw.Ymax-=2;
				}

				if(pData->nDir==1 ){
				rDraw.Ymin+=1;
				}
		}
		if (pData->nShape==0 ){
				if(pData->nDir==0 ){
					rDraw.Xmax-=3;
					rDraw.Xmin+=2;
				}

				if(pData->nDir==1 ){
					rDraw.Xmax-=2;
				}

				if(pData->nDir==2 ){
					rDraw.Ymax-=1;
					rDraw.Xmin-=1;


				}
				if(pData->nDir==3 ){
				rDraw.Ymax-=2;


				}

		}

		rDraw_B=rDraw;						// rdraw _backup
#endif /*_LINUX*/


#ifdef _LINUX // corrected changes according to the changes provided in NSV2 

if(pData->nRoundDir==1){	// 0:時計周り 1:反時計周り
		// T.Sota 2001.1.22 修正 レンジ１とレンジ２の境界が同じ時塗りつぶしがおかしくなる件
		if(b3){
			if(OffsetStart < StartAngle2){
				draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
			}else{
				if(OffsetStart != 3600) draw_pie(agsGS,&rDraw,OffsetStart, 3600,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP); // planio 329
				if(StartAngle2 != 0)draw_pie(agsGS,&rDraw, 0,StartAngle2,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);//329
			}
		}
		if(b2){
			if(StartAngle2 < StartAngle3){
				draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
			}else{
				if(StartAngle2 != 3600) draw_pie(agsGS,&rDraw,StartAngle2, 3600,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP); // 329
				if(StartAngle3 != 0) draw_pie(agsGS,&rDraw, 0,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);// 329
			}
		}
		if(b1){
			if(StartAngle3 < OffsetEnd){
				draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
			}else{
				if(StartAngle3 != 3600) draw_pie(agsGS,&rDraw,StartAngle3, 3600,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);// 329
				if(OffsetEnd != 0) draw_pie(agsGS,&rDraw, 0,OffsetEnd,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);//329
			}
		}
	}else{// 各レンジの背景色描画
		if(b1){
			if(OffsetStart < StartAngle2){
				draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);
			}else{
				if(OffsetStart != 3600) draw_pie(agsGS,&rDraw,OffsetStart, 3600,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);//329
				if(StartAngle2 != 0) draw_pie(agsGS,&rDraw, 0,StartAngle2,NOLINE,nBackCol1,nBackCol1,FillPattern,agsREP);//329
			}
		}
		if(b2){
			if(StartAngle2 < StartAngle3){
				draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);
			}else{
				if(StartAngle2 != 3600) draw_pie(agsGS,&rDraw,StartAngle2, 3600,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);//329
				if(StartAngle3 != 0) draw_pie(agsGS,&rDraw, 0,StartAngle3,NOLINE,nBackCol2,nBackCol2,FillPattern,agsREP);//329
			}
		}
		if(b3){
			if(StartAngle3 < OffsetEnd){
				draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);
			}else{
				if(StartAngle3 != 3600) draw_pie(agsGS,&rDraw,StartAngle3, 3600,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);//329
				if(OffsetEnd != 0) draw_pie(agsGS,&rDraw, 0,OffsetEnd,NOLINE,nBackCol3,nBackCol3,FillPattern,agsREP);//329
			}
		}
	}
	
#endif	/*_LINUX*/


	/* モニタ値から描画角を算出する */
	if(pData->nDataFormate == 2 || pData->nDataFormate == 3 || pData->nDataFormate == 10){		// 2000.2.23
		if( pData->nDispType==1 ){		// 0:塗りつぶし 1:針
			if ( fData < fRngMin ){
				fData = fRngMin;
			}
		}else{
			if ( fData <= fRngMin ){
				if(!pData->bStartPos)
					goto Draw_Back;
				fData = fRngMin;		// 00.8.10 bugfix
			}
		}
		if ( fData >  fRngMax ) fData = fRngMax;
#ifdef _LINUX
		if(_isnan_os9(&fData)) fData = 0;
#endif /*OS9000*/
		if ( pData->nRoundDir == 0 ){
			MonitorAngle = (short)( (double)OffsetEnd - (double)(fData-fRngMin)/dRaito );
		}else{
			MonitorAngle = (short)( (double)OffsetStart + (double)(fData-fRngMin)/dRaito );
		}

		/* 円で最小値に近い値で無い場合はnOvalをONする 2003.03.19 T.Shimizu */
		if( pData->nShape==2 && fData > (fRngMin+fRngMax)/2 ){
			nOval = TRUE;
		}

		if( MonitorAngle >= 3600 ) MonitorAngle -= 3600;
		if( MonitorAngle < 0 ) MonitorAngle += 3600;
		if(pData->bStartPos && pData->nDispType==0 && fRngMin < 0){		// 0を原点
			if ( pData->nRoundDir == 0 ){	// 0:時計周り 1:反時計周り
				ZeroAngle = (short)( (double)OffsetEnd - (double)(0-fRngMin)/dRaito );
			}else{
				ZeroAngle = (short)( (double)OffsetStart + (double)(0-fRngMin)/dRaito );
			}	
			if( ZeroAngle >= 3600 ) ZeroAngle -= 3600;
			if( ZeroAngle < 0 ) ZeroAngle += 3600;
			if(fData < 0){
				if ( pData->nRoundDir == 0 ){	// 0:時計周り 1:反時計周り
					if(fData > fRngMin)
						OffsetEnd = MonitorAngle;
					OffsetStart = ZeroAngle;
				}else{
					if(fData > fRngMin)
						OffsetStart = MonitorAngle;
					OffsetEnd = ZeroAngle;
				}	
				if(fData >= fRng2) b3 = FALSE;
				if(fData >= fRng1) b2 = FALSE;
				if(fRng1 >= 0) b1 = FALSE;
				if(fRng2 >= 0) b2 = FALSE;
				bPlus = FALSE;
			} else {
				if(fData == 0){
					b1=b2=b3=FALSE;
				}
				if ( pData->nRoundDir == 0 ){	// 0:時計周り 1:反時計周り
					OffsetEnd = ZeroAngle;
				}else{
					OffsetStart = ZeroAngle;
				}	
				if(fRng1 <= 0) b2 = FALSE;
				if(fRng2 <= 0) b3 = FALSE;
				if ( fData <= fRng1 ) b1 = FALSE;
				if ( fData <= fRng2 ) b2 = FALSE;
				bPlus = TRUE;
			}
		} else {
			if ( fData <= fRng1 ) b1 = FALSE;
			if ( fData <= fRng2 ) b2 = FALSE;
			if(pData->bStartPos && 0 <= fRngMin && fData<=fRngMin)	// 00.9.28 K.Konomi 0を原点 && 最小値>=0の時は何も描かない
				b3 = FALSE;
			ZeroAngle = -1;
		}
	}else{
		if( pData->nDispType==1 ){		// 0:塗りつぶし 1:針
			if ( lData < lRngMin ){
				lData = lRngMin;
			}
		}else{
			if ( lData <= lRngMin){
				if(!pData->bStartPos)
					goto Draw_Back;
				lData = lRngMin;		// 00.8.10 bugfix
			}
		}
		if ( lData >  lRngMax ) lData = lRngMax;
		if ( pData->nRoundDir == 0 ){	// 0:時計周り 1:反時計周り
			MonitorAngle = (short)( (double)OffsetEnd - (double)(lData-lRngMin)/dRaito );
		}else{
			MonitorAngle = (short)( (double)OffsetStart + (double)(lData-lRngMin)/dRaito );
		}

		/* 円で最小値に近い値で無い場合はnOvalをONする 2003.03.19 T.Shimizu */
		if( pData->nShape==2 && lData > (lRngMin+lRngMax)/2 ){
			nOval = TRUE;
		}

		if( MonitorAngle >= 3600 ) MonitorAngle -= 3600;
		if( MonitorAngle < 0 ) MonitorAngle += 3600;
		if(pData->bStartPos && pData->nDispType==0 && lRngMin < 0){		// 0を原点
			if ( pData->nRoundDir == 0 ){	// 0:時計周り 1:反時計周り
				ZeroAngle = (short)( (double)OffsetEnd - (double)(0-lRngMin)/dRaito );
			}else{
				ZeroAngle = (short)( (double)OffsetStart + (double)(0-lRngMin)/dRaito );
			}	
			if( ZeroAngle >= 3600 ) ZeroAngle -= 3600;
			if( ZeroAngle < 0 ) ZeroAngle += 3600;
			if(lData < 0){
				if ( pData->nRoundDir == 0 ){	// 0:時計周り 1:反時計周り
					if(lData > lRngMin)
						OffsetEnd = MonitorAngle;
					OffsetStart = ZeroAngle;
				}else{
					if(lData > lRngMin)
						OffsetStart = MonitorAngle;
					OffsetEnd = ZeroAngle;
				}	
				if(lData >= lRng2) b3 = FALSE;
				if(lData >= lRng1) b2 = FALSE;
				if(lRng1 >= 0) b1 = FALSE;
				if(lRng2 >= 0) b2 = FALSE;
				bPlus = FALSE;
			} else {
				if(lData == 0){
					b1=b2=b3=FALSE;
				}
				if ( pData->nRoundDir == 0 ){	// 0:時計周り 1:反時計周り
					OffsetEnd = ZeroAngle;
				}else{
					OffsetStart = ZeroAngle;
				}	
				if(lRng1 <= 0) b2 = FALSE;
				if(lRng2 <= 0) b3 = FALSE;
				if ( lData <= lRng1 ) b1 = FALSE;
				if ( lData <= lRng2 ) b2 = FALSE;
				bPlus = TRUE;
			}
		} else {
			if ( lData <= lRng1 ) b1 = FALSE;
			if ( lData <= lRng2 ) b2 = FALSE;
			if(pData->bStartPos && 0 <= lRngMin && lData<=lRngMin)	// 00.9.28 K.Konomi 0を原点 && 最小値>=0の時は何も描かない
				b3 = FALSE;
			ZeroAngle = -1;
		}
	}

	if( MonitorAngle >= 3600) MonitorAngle -= 3600;
	if( MonitorAngle < 0 ) MonitorAngle += 3600;

	/* ここからモニタ値の描画処理 */
	if(pData->nDispType==0){			//	表示形式 塗りつぶし	
		if(pData->nRoundDir==1){	// 反時計周り
/*===========================================================================*/
/* ０原点の処理↓ 2000.12.05 */
		  if ( ZeroAngle != -1 ){
			nZeroNo = 0;
			if ( AmeterInCheck(StartAngle1,StartAngle2,ZeroAngle) )      nZeroNo = 3;
			else if ( AmeterInCheck(StartAngle2,StartAngle3,ZeroAngle) ) nZeroNo = 2;
			else if ( AmeterInCheck(StartAngle3,EndAngle,   ZeroAngle) ) nZeroNo = 1;

			if ( b3 ) AMeterDrawPie( agsGS, rDraw, pData->nRoundDir, 3, 
									 StartAngle1,StartAngle2,ZeroAngle,MonitorAngle,
									 OffsetStart, OffsetEnd, bPlus, nCol3, nZeroNo );
			if ( b2 ) AMeterDrawPie( agsGS, rDraw, pData->nRoundDir, 2, 
									 StartAngle2,StartAngle3,ZeroAngle,MonitorAngle,
									 OffsetStart, OffsetEnd, bPlus, nCol2, nZeroNo );
			if ( b1 ) AMeterDrawPie( agsGS, rDraw, pData->nRoundDir, 1, 
									 StartAngle3,EndAngle,ZeroAngle,MonitorAngle,
									 OffsetStart, OffsetEnd, bPlus, nCol1, nZeroNo );
		  } else {
/* ０原点の処理↑ 2000.12.05 */
/*===========================================================================*/
			if(b3){
//====================================================
// [NSV3 Porting]: analog meter pie filling corrections  .
//====================================================

#ifdef _LINUX
		rDraw = rDraw_B;																							//rdraw_backup
		if(pData->nShape==0){
			if(pData->nDir==0){
				rDraw.Ymin-=1;
				rDraw.Xmax+=1;
			}
		}
#endif /*_LINUX*/

				if(OffsetStart>=StartAngle2){	/* 角度の比較条件を変更 2003.03.19 */
#ifdef _DEBUGPRN_K
/*KDEBUG*/
printf("********B3 00 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K
					if( MonitorAngle < StartAngle2 || MonitorAngle >= OffsetStart ){	/* 角度の比較条件を変更 2003.03.19 */
						/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
						if( (OffsetStart!=MonitorAngle) || (nOval==TRUE) ){
						draw_pie(agsGS,&rDraw,OffsetStart,MonitorAngle,NOLINE,nCol3,nCol3,FillPattern,agsREP);
						}
					}else{
						draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nCol3,nCol3,FillPattern,agsREP);
					}
				}else{
					if( MonitorAngle < StartAngle2 ) {
						if(ZeroAngle != -1){
							if( ( OffsetStart != StartAngle1 )&&
								( MonitorAngle == StartAngle1) ){
								draw_pie(agsGS,&rDraw,ZeroAngle,StartAngle2,NOLINE,nCol3,nCol3,FillPattern,agsREP);
							}else{
								if( MonitorAngle < StartAngle2 ){
									draw_pie(agsGS,&rDraw,MonitorAngle,StartAngle2,NOLINE,nCol3,nCol3,FillPattern,agsREP);
								}else{
									draw_pie(agsGS,&rDraw,StartAngle2,MonitorAngle,NOLINE,nCol3,nCol3,FillPattern,agsREP);
								}
							}
						}else{
/*KIMURA 2000/11/02 レンジ２の色でレンジ３を塗りつぶしてしまうことがある end*/
							/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
							if( (OffsetStart!=MonitorAngle) || (nOval==TRUE) ){
								draw_pie(agsGS,&rDraw,OffsetStart,MonitorAngle,NOLINE,nCol3,nCol3,FillPattern,agsREP);
							}
						}
					} else{
						/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
						if( (OffsetStart!=StartAngle2) || (nOval==TRUE) ){
						draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nCol3,nCol3,FillPattern,agsREP);
					}
				}
			}
			}
			if(b2){
#ifdef _DEBUGPRN_K
/*KDEBUG*/
printf("********B2 00 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K
				if(StartAngle2>=StartAngle3){	/* 角度の比較条件を変更 2003.03.19 */
					if( MonitorAngle <= StartAngle3 || StartAngle2 <= MonitorAngle ) {
						if(ZeroAngle != -1){
							if(MonitorAngle >= StartAngle3){
								if(pData->nShape==2){
									if(bPlus)
										draw_pie(agsGS,&rDraw,ZeroAngle,min(MonitorAngle,StartAngle3+3600),NOLINE,nCol2,nCol2,FillPattern,agsREP);
									else
										draw_pie(agsGS,&rDraw,MonitorAngle,min(StartAngle3+3600,ZeroAngle),NOLINE,nCol2,nCol2,FillPattern,agsREP);
								} else
									draw_pie(agsGS,&rDraw,MonitorAngle,min(StartAngle3,ZeroAngle),NOLINE,nCol2,nCol2,FillPattern,agsREP);
							} else
								draw_pie(agsGS,&rDraw,min(StartAngle2,ZeroAngle),MonitorAngle,NOLINE,nCol2,nCol2,FillPattern,agsREP);
						} else {
							/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
							if( (StartAngle2!=MonitorAngle) || (nOval==TRUE) ){
							draw_pie(agsGS,&rDraw,StartAngle2,MonitorAngle,NOLINE,nCol2,nCol2,FillPattern,agsREP);
							}
						}
					} else {
						if(ZeroAngle != -1){
							if(MonitorAngle > OffsetEnd){
								draw_pie(agsGS,&rDraw,StartAngle2,min(ZeroAngle,StartAngle3),NOLINE,nCol2,nCol2,FillPattern,agsREP);
							}else {
								if(pData->nShape==2){
									if(bPlus)
										draw_pie(agsGS,&rDraw,ZeroAngle,min(MonitorAngle,StartAngle3),NOLINE,nCol2,nCol2,FillPattern,agsREP);
									else
										draw_pie(agsGS,&rDraw,StartAngle2,min(ZeroAngle,StartAngle3+3600),NOLINE,nCol2,nCol2,FillPattern,agsREP);
								} else
									draw_pie(agsGS,&rDraw,min(ZeroAngle,StartAngle2),StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
							}
						} else
							draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
					}
				}else if(StartAngle2<=StartAngle3){
#ifdef _DEBUGPRN_K
/*KDEBUG*/
printf("********B2 03 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle1[%d]StartAngle2[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle1, StartAngle2, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K
					if( MonitorAngle < StartAngle3 && StartAngle2 <= MonitorAngle ) {	/* 角度の比較条件を変更 2003.03.19 */
						if(ZeroAngle != -1){
							if(MonitorAngle > ZeroAngle)
								if( OffsetStart > OffsetEnd )
									draw_pie(agsGS,&rDraw,MonitorAngle,max(ZeroAngle,StartAngle3),NOLINE,nCol2,nCol2,FillPattern,agsREP);
								else
									draw_pie(agsGS,&rDraw,max(ZeroAngle,StartAngle2),MonitorAngle,NOLINE,nCol2,nCol2,FillPattern,agsREP);
							else
								draw_pie(agsGS,&rDraw,MonitorAngle,min(ZeroAngle,StartAngle3),NOLINE,nCol2,nCol2,FillPattern,agsREP);
						} else {
							/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
							if( (StartAngle2!=MonitorAngle) || (nOval==TRUE) ){
							draw_pie(agsGS,&rDraw,StartAngle2,MonitorAngle,NOLINE,nCol2,nCol2,FillPattern,agsREP);
							}
						}
					} else {
						if(ZeroAngle != -1){
							if(MonitorAngle > ZeroAngle)
								draw_pie(agsGS,&rDraw,max(StartAngle2,ZeroAngle),StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
							else {
								if(MonitorAngle == 0 && b1)
									draw_pie(agsGS,&rDraw,max(ZeroAngle,StartAngle2),StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
								else
									draw_pie(agsGS,&rDraw,StartAngle2,min(ZeroAngle,StartAngle3),NOLINE,nCol2,nCol2,FillPattern,agsREP);
							}
						} else
							draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
					}
				}
			}
			if(b1){
#ifdef _DEBUGPRN_K
/*KDEBUG*/
printf("********B1 00 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle1[%d]StartAngle2[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle1, StartAngle2, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K

//====================================================
// [NSV3 Porting]: analog meter pie filling corrections  .
//====================================================
#ifdef _LINUX
				rDraw = rDraw_B;																							//rdraw_backup
				if(pData->nShape==0){
					if(pData->nDir==0){
						rDraw.Xmin-=1;
						rDraw.Xmax+=4;//3
					}
				}
#endif /*_LINUX*/

	if(StartAngle3>=OffsetEnd){	/* 角度の比較条件を変更 2003.03.19 */
#ifdef _DEBUGPRN_K
/*KDEBUG*/
printf("********B1 01 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle1[%d]StartAngle2[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle1, StartAngle2, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K
/*KIMURA 2000/11/03 表示範囲がちがう start*/
					if( MonitorAngle < EndAngle && StartAngle3 < MonitorAngle ) 
						draw_pie(agsGS,&rDraw,MonitorAngle,EndAngle,NOLINE,nCol1,nCol1,FillPattern,agsREP);
					else if( MonitorAngle >= EndAngle && StartAngle3 <= MonitorAngle ) {	/* 角度の比較条件を変更 2003.03.19 */
						/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
						if( (StartAngle3!=MonitorAngle) || (nOval==TRUE) ){
							draw_pie(agsGS,&rDraw,StartAngle3,MonitorAngle,NOLINE,nCol1,nCol1,FillPattern,agsREP);
						}
					} else if( MonitorAngle < EndAngle && StartAngle3 >= MonitorAngle ) {
						/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
						if( (StartAngle3!=MonitorAngle) || (nOval==TRUE) ){
							draw_pie(agsGS,&rDraw,StartAngle3,MonitorAngle,NOLINE,nCol1,nCol1,FillPattern,agsREP); 
						}
					} else
						draw_pie(agsGS,&rDraw,StartAngle3,EndAngle,NOLINE,nCol1,nCol1,FillPattern,agsREP);
				}else if(StartAngle3<=OffsetEnd) {
#ifdef _DEBUGPRN_K
/*KDEBUG*/
printf("********B1 02 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle1[%d]StartAngle2[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle1, StartAngle2, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K
					if( MonitorAngle <= OffsetEnd && StartAngle3 <= MonitorAngle ) {	/* 角度の比較条件を変更 2003.03.19 */
						if(ZeroAngle != -1){
							if(pData->nShape==2)
								draw_pie(agsGS,&rDraw,max(ZeroAngle,StartAngle3+3600),MonitorAngle,NOLINE,nCol1,nCol1,FillPattern,agsREP);
							else
								draw_pie(agsGS,&rDraw,max(ZeroAngle,StartAngle3),MonitorAngle,NOLINE,nCol1,nCol1,FillPattern,agsREP);
						} else {
							/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
							if( (StartAngle3!=MonitorAngle) || (nOval==TRUE) ){
							draw_pie(agsGS,&rDraw,StartAngle3,MonitorAngle,NOLINE,nCol1,nCol1,FillPattern,agsREP);
							}
						}
					} else{
						draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nCol1,nCol1,FillPattern,agsREP);
					}
				}
			}
/*===========================================================================*/
/* ０原点の処理↓ 2000.12.05 */
		  }
/* ０原点の処理↑ 2000.12.05 */
/*===========================================================================*/
		}else{	// 時計周り
/*===========================================================================*/
/* ０原点の処理↓ 2000.12.05 */
		  if ( ZeroAngle != -1 ){
			nZeroNo = 0;
			if ( AmeterInCheck(StartAngle1,StartAngle2,ZeroAngle) )      nZeroNo = 1;
			else if ( AmeterInCheck(StartAngle2,StartAngle3,ZeroAngle) ) nZeroNo = 2;
			else if ( AmeterInCheck(StartAngle3,EndAngle,   ZeroAngle) ) nZeroNo = 3;

			if ( b3 ) AMeterDrawPie( agsGS, rDraw, pData->nRoundDir, 3, 
									 StartAngle3,EndAngle,ZeroAngle,MonitorAngle,
									 OffsetStart, OffsetEnd, bPlus, nCol3, nZeroNo );
			if ( b2 ) AMeterDrawPie( agsGS, rDraw, pData->nRoundDir, 2, 
									 StartAngle2,StartAngle3,ZeroAngle,MonitorAngle,
									 OffsetStart, OffsetEnd, bPlus, nCol2, nZeroNo );
			if ( b1 ) AMeterDrawPie( agsGS, rDraw, pData->nRoundDir, 1, 
									 StartAngle1,StartAngle2,ZeroAngle,MonitorAngle,
									 OffsetStart, OffsetEnd, bPlus, nCol1, nZeroNo );
		  } else {
/* ０原点の処理↑ 2000.12.05 */
/*===========================================================================*/
			if(b3){
#ifdef _DEBUGPRN_K_
/*KDEBUG*/
printf("********b3 00 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K
//====================================================
// [NSV3 Porting]: analog meter pie filling corrections  .
//====================================================

#ifdef _LINUX
			if(pData->nShape==1){
				if(pData->nDir==1){
					rDraw.Xmax-=1;
				}
			}

			if(pData->nShape==2){
				if(pData->nDir==3 ){ 		// changes for  circle dir down
					rDraw.Xmax-=1;
			}
			}
#endif /*_LINUX*/

			if(OffsetEnd<=StartAngle3){	/* 角度の比較条件を変更 2003.03.19 */
					if( OffsetEnd>MonitorAngle || MonitorAngle > StartAngle3 ){
						/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
						if( (OffsetEnd!=MonitorAngle) || (nOval==TRUE) ){
						draw_pie(agsGS,&rDraw,MonitorAngle,OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
						}
					} else {
						if(ZeroAngle != -1) {
							if(OffsetEnd == ZeroAngle)
								draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
							else
								draw_pie(agsGS,&rDraw,min(ZeroAngle,StartAngle3),OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
						} else
							draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
					}
				}else{
#ifdef _LINUX
					if(OffsetEnd > MonitorAngle && MonitorAngle >= StartAngle3 ){	/* 角度の比較条件を変更 2003.03.19 */
#else /*_LINUX*/
					if(OffsetEnd >= MonitorAngle && MonitorAngle >= StartAngle3 ){	/* 角度の比較条件を変更 2003.03.19 */
#endif /*_LINUX*/
// todo 2. ↓
						if(ZeroAngle != -1){
							if(OffsetEnd == ZeroAngle)				// 00.8.10 bugfix
								draw_pie(agsGS,&rDraw,MonitorAngle,OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
							else if(MonitorAngle >= ZeroAngle)		// 00.8.10 bugfix
								draw_pie(agsGS,&rDraw,ZeroAngle,OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
							else
								draw_pie(agsGS,&rDraw,StartAngle3,MonitorAngle,NOLINE,nCol3,nCol3,FillPattern,agsREP);
						} else {
							/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
							if( (OffsetEnd!=MonitorAngle) || (nOval==TRUE) ){
								if( (OffsetEnd==3600) && (MonitorAngle==0) ){ OffsetEnd=0; }	/* Pieで0-3600は描画しないので補正 */
							draw_pie(agsGS,&rDraw,MonitorAngle,OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
							}
						}
					} else {
// todo 2. ↑
						if( ZeroAngle != -1 ){
							/* OffsetEnd == EndAngleはMonitorAngleが0になったときの対策 */
							if(( OffsetEnd == EndAngle )||( MonitorAngle > ZeroAngle )){
								draw_pie(agsGS,&rDraw,OffsetStart,OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
							}else{
								draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
							}
						}else{
							draw_pie(agsGS,&rDraw,StartAngle3,OffsetEnd,NOLINE,nCol3,nCol3,FillPattern,agsREP);
						}
					}
				}
			}
			if(b2){
#ifdef _DEBUGPRN_K_
/*KDEBUG*/
printf("********b2 00 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle2[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle2, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K

//====================================================
// [NSV3 Porting]: analog meter pie filling corrections  .
//====================================================
#ifdef _LINUX
			rDraw = rDraw_B;
			if(pData->nShape==0){
				if(pData->nDir==2){
					rDraw.Xmin+=1;
				}
				if(pData->nDir==1){
					rDraw.Ymax-=1;
				}

			}

				if(pData->nShape==1){
				if(pData->nDir==3 ){ 		// changes for semi circle dir right
					rDraw.Xmax-=1;
					}
				if(pData->nDir==1 ){		// changes for semi circle dir down
					rDraw.Ymax-=1;
					}
				}
				if(pData->nShape==2){
					if(pData->nDir==0 ){ 		// changes for  circle dir up
					rDraw.Ymax-=1;
					}

			}


#endif /*_LINUX*/
					if(StartAngle3<=StartAngle2){	/* 角度の比較条件を変更 2003.03.19 */
					if( StartAngle3>=MonitorAngle || MonitorAngle>=StartAngle2 ){
						if(ZeroAngle != -1){
							if(StartAngle3 >= MonitorAngle){
/* ０原点でモニタ角が原点角より小さい場合の対策追加 2000.12.02 */
								if(pData->nShape==2){
									if ( min(ZeroAngle,StartAngle2) > MonitorAngle )
										draw_pie(agsGS,&rDraw,MonitorAngle,min(ZeroAngle,StartAngle2),NOLINE,nCol2,nCol2,FillPattern,agsREP);
									else
										draw_pie(agsGS,&rDraw,max(ZeroAngle,StartAngle2),MonitorAngle,NOLINE,nCol2,nCol2,FillPattern,agsREP);
								}
								else
									draw_pie(agsGS,&rDraw,min(ZeroAngle,StartAngle2),MonitorAngle,NOLINE,nCol2,nCol2,FillPattern,agsREP);
							} else {
								if(pData->nShape != 2 || MonitorAngle < min(ZeroAngle,(StartAngle3+3600)))
									draw_pie(agsGS,&rDraw,MonitorAngle,min(ZeroAngle,(StartAngle3+3600)),NOLINE,nCol2,nCol2,FillPattern,agsREP);
/*KIMURA 2000/10/12 180°を越える場合反対を描画してしまう start*/
								else{
									if( MonitorAngle - ZeroAngle < 1800 ){
										draw_pie(agsGS,&rDraw,ZeroAngle,MonitorAngle,NOLINE,nCol2,nCol2,FillPattern,agsREP);
									}else{
										draw_pie(agsGS,&rDraw,MonitorAngle,ZeroAngle,NOLINE,nCol2,nCol2,FillPattern,agsREP);
									}
								}
/*KIMURA 2000/10/12 180°を越えて描画してしまう end*/
							}
						} else {
							/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
							if( (StartAngle3!=MonitorAngle) || (nOval==TRUE) ){
							draw_pie(agsGS,&rDraw,MonitorAngle,StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
						}
						}
					} else {
						if(ZeroAngle != -1){
							if(StartAngle3 < MonitorAngle){
								if(MonitorAngle <= OffsetEnd){
									if(pData->nShape == 2){
										if(bPlus)
											draw_pie(agsGS,&rDraw,StartAngle2,min(StartAngle3+3600,ZeroAngle),NOLINE,nCol2,nCol2,FillPattern,agsREP);
										else
											draw_pie(agsGS,&rDraw,max(ZeroAngle,StartAngle2),StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
									} else
										draw_pie(agsGS,&rDraw,min(ZeroAngle,StartAngle2),StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
								} else {
									draw_pie(agsGS,&rDraw,StartAngle2,min(ZeroAngle,StartAngle3),NOLINE,nCol2,nCol2,FillPattern,agsREP);
								}
							}
						} else {
							draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
						}
					}
				} else if(StartAngle3>=StartAngle2){
#ifdef _DEBUGPRN_K_
/*KDEBUG*/
printf("********b2 03 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle2[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle2, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K
					if( StartAngle3>MonitorAngle && MonitorAngle>=StartAngle2 ){	/* 角度の比較条件を変更 2003.03.19 */
#ifdef _DEBUGPRN_K_
/*KDEBUG*/
printf("********b2 04 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle2[%d]StartAngle3[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle2, StartAngle3, ZeroAngle);
#endif//_DEBUGPRN_K
						if(ZeroAngle != -1){
							if(MonitorAngle > ZeroAngle){
								if(bPlus)
									draw_pie(agsGS,&rDraw,MonitorAngle,StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
								else
									draw_pie(agsGS,&rDraw,max(ZeroAngle,StartAngle2),MonitorAngle,NOLINE,nCol2,nCol2,FillPattern,agsREP);
							} else
								draw_pie(agsGS,&rDraw,MonitorAngle,min(ZeroAngle,StartAngle3),NOLINE,nCol2,nCol2,FillPattern,agsREP);
						} else {
							/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
							if( (StartAngle3!=MonitorAngle) || (nOval==TRUE) ){
								if( (StartAngle3==3600) && (MonitorAngle==0) ){ StartAngle3=0; }	/* Pieで0-3600は描画しないので補正 */
							draw_pie(agsGS,&rDraw,MonitorAngle,StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
							}
						}
					} else {
/* 現在値がレンジ２と３の間でない */
						if(ZeroAngle != -1){
/* ０原点の時 */
							if(MonitorAngle > ZeroAngle)
								draw_pie(agsGS,&rDraw,max(StartAngle2,ZeroAngle),StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
							else {
								if(MonitorAngle==0 && !b1)
									draw_pie(agsGS,&rDraw,max(ZeroAngle,StartAngle2),StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
								else{

									if( StartAngle2 < StartAngle3 ){
										draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
									}else{
										draw_pie(agsGS,&rDraw,StartAngle3,StartAngle2,NOLINE,nCol2,nCol2,FillPattern,agsREP);
									}
								}
							}
						} else
							draw_pie(agsGS,&rDraw,StartAngle2,StartAngle3,NOLINE,nCol2,nCol2,FillPattern,agsREP);
					}
				}
			}
			if(b1){
#ifdef _DEBUGPRN_K_
/*KDEBUG*/
printf("********b1 00 StartAngle2[%3d]OffsetStart[%3d]\n",
	StartAngle2, OffsetStart);
#endif//_DEBUGPRN_K
//====================================================
// [NSV3 Porting]: analog meter pie filling corrections  .
//====================================================

#ifdef _LINUX
				rDraw = rDraw_B;										//rdraw_backup
					if(pData->nShape==0){
						if(pData->nDir==0){
							rDraw.Ymin-=1;
							rDraw.Xmax+=1;
							rDraw.Xmin-=1;
						}

						if(pData->nDir==2){
						rDraw.Xmin+=1;
						}

						if(pData->nDir==3){
						rDraw.Xmax+=1;
						}

					}

					if(pData->nShape==1){
						if(pData->nDir==2 ){
							rDraw.Xmax-=1;
						}

						if(pData->nDir==3 ){
						rDraw.Xmax-=1;
						}
					}


					if(pData->nShape==2){
						if(pData->nDir==1 ){ 		// changes for  circle dir down
						rDraw.Xmax-=1;
						}
					}
#endif /*_LINUX*/

					if(StartAngle2<=OffsetStart){	/* 角度の比較条件を変更 2003.03.19 */
					if( StartAngle2>MonitorAngle || MonitorAngle>OffsetStart )
						draw_pie(agsGS,&rDraw,MonitorAngle,StartAngle2,NOLINE,nCol1,nCol1,FillPattern,agsREP);
					else
						draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nCol1,nCol1,FillPattern,agsREP);
				} else {
#ifdef _DEBUGPRN_K_
/*KDEBUG*/
printf("********b1 01 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle2[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle2, ZeroAngle);
#endif//_DEBUGPRN_K
					if( StartAngle2>=MonitorAngle && MonitorAngle>OffsetStart ){	/* 角度の比較条件を変更 2003.03.19 */
						if(ZeroAngle != -1){
							if(OffsetStart > OffsetEnd)
								draw_pie(agsGS,&rDraw,MonitorAngle,StartAngle2,NOLINE,nCol1,nCol1,FillPattern,agsREP);
/*KIMURA 2000/11/02 開始終了が逆になるときおかしな表示になる start*/
/*							else
								draw_pie(agsGS,&rDraw,MonitorAngle,min(ZeroAngle,StartAngle2),NOLINE,nCol1,nCol1,FillPattern,agsREP);
*/
							else{
								if( MonitorAngle < min(ZeroAngle,StartAngle2) ){
									draw_pie(agsGS,&rDraw,MonitorAngle,min(ZeroAngle,StartAngle2),NOLINE,nCol1,nCol1,FillPattern,agsREP);
								}else{
									draw_pie(agsGS,&rDraw,min(ZeroAngle,StartAngle2),MonitorAngle,NOLINE,nCol1,nCol1,FillPattern,agsREP);
								}
							}
/*KIMURA 2000/11/02 開始終了が逆になるときおかしな表示になる end*/
						} else {

// 2005-06-23	[WinRun]
							if((StartAngle2 == MonitorAngle) && (StartAngle2 != OffsetStart)){
								// 何もしない
							}else

							/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
							if( (StartAngle2!=MonitorAngle) || (nOval==TRUE) ){
								draw_pie(agsGS,&rDraw,MonitorAngle,StartAngle2,NOLINE,nCol1,nCol1,FillPattern,agsREP);
							}
						}
					} else {
#ifdef _DEBUGPRN_K_
/*KDEBUG*/
printf("********b1 02 OffsetStart[%3d]OffsetEnd[%3d]MonitorAngle[%d]StartAngle2[%d]ZeroAngle[%d]\n",
	OffsetStart, OffsetEnd, MonitorAngle, StartAngle2, ZeroAngle);
#endif//_DEBUGPRN_K
						/* 開始角と終了角が同じ場合に円を描いてしまう件対策 2003.03.19 T.Shimizu */
						if( (StartAngle2!=OffsetStart) || (nOval==TRUE) ){
							if( (StartAngle2==3600) && (OffsetStart==0) ){ StartAngle2=0; }	/* Pieで0-3600は描画しないので補正 */
							draw_pie(agsGS,&rDraw,OffsetStart,StartAngle2,NOLINE,nCol1,nCol1,FillPattern,agsREP);
						}
					}
				}
			}
//====================================================
// [NSV3 Porting]: analog meter pie filling corrections  .
//====================================================

#ifdef _LINUX

	rDraw = rDraw_B;
			// rdraw backup
#endif /*_LINUX*/

/*===========================================================================*/
/* ０原点の処理↓ 2000.12.05 */
		  }
/* ０原点の処理↑ 2000.12.05 */
/*===========================================================================*/
		}
Draw_Back:
		pen_size(agsGS,2,2);	// 2000.2.15
	#ifdef _LINUX
		if(StartAngle1 == 0 && EndAngle == 3600 ||
		   StartAngle1 == EndAngle ){
	#else /*OS9000*/
		if(StartAngle1 == 0 && EndAngle == 3600){
	#endif /*OS9000*/
//====================================================
// [NSV3 Porting]: analog meter oval overlapping corrections  .
//====================================================

#ifdef _LINUX
			draw_arc(agsGS,&rDraw,0,3600,pData->nMeterOuterCol,agsREP);
#else
			draw_oval(agsGS,&rDraw,pData->nMeterOuterCol,0,0,NOFILL,agsREP);
			draw_oval(agsGS,&rInner,pData->nMeterOuterCol,pData->nMeterInnerCol,pData->nMeterInnerCol,1,agsREP);
#endif
		} else {
//====================================================
// [NSV3 Porting]: analog meter pie filling corrections  .
//====================================================
#ifdef _LINUX
			draw_arc(agsGS,&rDraw_temp,StartAngle1,EndAngle,pData->nMeterOuterCol,agsREP);
#else
			draw_arc(agsGS,&rDraw,StartAngle1,EndAngle,pData->nMeterOuterCol,agsREP);
#endif
			draw_arc(agsGS,&rInner,StartAngle1,EndAngle,pData->nMeterOuterCol,agsREP);
			draw_pie(agsGS,&rInner,StartAngle1,EndAngle,NOLINE,pData->nMeterInnerCol,pData->nMeterInnerCol,1,agsREP);
			draw_arc(agsGS,&rInner,StartAngle1,EndAngle,pData->nMeterOuterCol,agsREP);
		}

		/* 左右の線が消されてしまうためもう一度 */
	// Draw the border line of the left and right side	
		if(pData->nShape != 2){	
			pen_color(agsGS,pData->nMeterOuterCol);
			EndPoint.x=(long)(CenterPoint.x+RadH*cos(StartAngle1*pi/1800));
			EndPoint.y=(long)(CenterPoint.y-RadV*sin(StartAngle1*pi/1800));
			/* 直線になるように補正 2000.11.30 */
			EndPoint.x = CheckLinePos( CenterPoint.x, EndPoint.x );
			EndPoint.y = CheckLinePos( CenterPoint.y, EndPoint.y );
			move_to(agsGS,(short)CenterPoint.x,(short)CenterPoint.y);
			line_to(agsGS,(short)EndPoint.x,(short)EndPoint.y);
			if ( CenterPoint.x != EndPoint.x ){
				EndPoint.x=(long)(CenterPoint.x+RadH*cos(EndAngle*pi/1800));
			}
			if ( CenterPoint.y != EndPoint.y ){
				EndPoint.y=(long)(CenterPoint.y-RadV*sin(EndAngle*pi/1800));
			}
			move_to(agsGS,(short)CenterPoint.x,(short)CenterPoint.y);
			line_to(agsGS,(short)EndPoint.x,(short)EndPoint.y);
		}
	//対応するifは1734行目
	}else{						//	針
		//	メータ内側の描画
		if(pData->nPointerType == POINTER_TYPE_FULL){
			DrawAMeterInnerFrame(pLevel, pGenifa, StartAngle1, EndAngle, rDraw, rInner);
		}
			
		//	針の描画
		DrawNeedle(pLevel,pGenifa,StartAngle1,EndAngle,MonitorAngle,CenterPoint,
			RadH,RadV);
		
		//	メータ内側・枠の描画
		if(pData->nPointerType != POINTER_TYPE_FULL){
			DrawAMeterInnerFrame(pLevel, pGenifa, StartAngle1, EndAngle, rDraw, rInner);
		}
		
		/* メータ枠外にはみ出た部分の消去 */
		if(pData->nShape == METER_TYPE_SEMI){// 半円メータ
			DrawOutsideMeterSemi(pLevel,pGenifa,StartAngle1,EndAngle,CenterPoint,RadH,RadV);
		}
		
		if(pData->nShape == METER_TYPE_QUATER){// 1/4円メータ
			DrawOutsideMeterQuater(pLevel,pGenifa,StartAngle1,EndAngle,CenterPoint,RadH,RadV);
		}
//====================================================
// [NSV3 Porting]: analog meter background frame corrections  .
//====================================================
#ifdef _LINUX
	   	DrawAMeterOuterFrame(pLevel, pGenifa, StartAngle1, EndAngle, rDraw_temp, CenterPoint,RadH,RadV);
#else
		DrawAMeterOuterFrame(pLevel, pGenifa, StartAngle1, EndAngle, rDraw, CenterPoint,RadH,RadV);
#endif /*_LINUX*/
	}

/*KIMURA 2000/10/31 目盛りの色がおかしい start */
/* 普通の縁が2,2なので表示がずれる */
/*	pen_size(agsGS,1,1);	// 2000.2.15*/
	pen_size(agsGS,2,2);
/*KIMURA 2000/10/31 目盛りの色がおかしい end */
	if(pData->bDivLine){
		pen_color(agsGS,pData->nDivLineColr);
		draw_arc(agsGS,&rMiddle1,StartAngle1,EndAngle,pData->nDivLineColr,agsREP);	// 目盛りARC
/*KIMURA 2000/10/31 目盛りの色がおかしい start */
		pen_size(agsGS,1,1);
/*KIMURA 2000/10/31 目盛りの色がおかしい end */
		RadH1=(rMiddle.Xmax-rMiddle.Xmin)/2;
		RadV1=(rMiddle.Ymax-rMiddle.Ymin)/2;
		RadH2=(rMiddle1.Xmax-rMiddle1.Xmin)/2;
		RadV2=(rMiddle1.Ymax-rMiddle1.Ymin)/2;
		for(int m=0;m<=pData->nDivNum;m++){
			StartPoint.x=(long)(CenterPoint.x+RadH1*cos(pi*StartAngle1/1800+IncAngle*m)+0.5);
			StartPoint.y=(long)(CenterPoint.y-RadV1*sin(pi*StartAngle1/1800+IncAngle*m)+0.5);
			EndPoint.x=(long)(CenterPoint.x+RadH2*cos(pi*StartAngle1/1800+IncAngle*m)+0.5);
			EndPoint.y=(long)(CenterPoint.y-RadV2*sin(pi*StartAngle1/1800+IncAngle*m)+0.5);
/*KIMURA 2000/10/30 目盛り線がずれる start*/
			if( pData->nShape == 1 ){/*半円*/
				if( pData->nDir == 0 || pData->nDir == 1 ){/*上下*/
					if( StartPoint.y == EndPoint.y ){/*水平線なら中央に合せる*/
						StartPoint.y = EndPoint.y = CenterPoint.y;
					}
				}else{							/*左右*/
					if( StartPoint.x == EndPoint.x ){/*垂直線なら中央に合せる*/
						StartPoint.x = EndPoint.x = CenterPoint.x;
					}
				}
			}
/*KIMURA 2000/10/30 目盛り線がずれる end*/
			move_to(agsGS,(short)StartPoint.x,(short)StartPoint.y);
			line_to(agsGS,(short)EndPoint.x,(short)EndPoint.y);
		}
	}

	pen_size(agsGS,1,1 );	/* DB5627:無関係の線の太さが変わる */

}

///////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（アナログメータ表示）
//
// 機能		:	角度の前後を比較する（大小では無くどちらが前側かを比較する）
//
// 返り値	:	 0 - 同じ
//				 1 - Check1角が前側
//				-1 - Check2角が前側
//
// 機能説明	:	指定範囲内の２つの角度のどちらが開始角に近いか判断する
//
// 備考     :   2000.12.05作成 (T.Shimizu)
//
/*
 *  todo 1. 2006.08.10 [NSV661] APT06-012:開始角と終了角が同じ場合に円を描いてしまう件対策 
**/
short AmeterComp(
	short	nFrom,
	short	nTo,
	short	nCheck1,
	short	nCheck2	)
{
	/* 同じ */
	if ( nCheck1 == nCheck2 ){
		return( 0 );
	}

	/* ０を挟まない */
	if ( nFrom < nTo ){
		if ( nCheck1 < nCheck2 ) return( -1 );
		else					 return( 1 );
	/* ０を挟む */
	} else {
		/// todo 1. 同じ角度の場合範囲内にする
		if ( nCheck1 >= nFrom && nCheck2 >= nFrom ){
			if ( nCheck1 < nCheck2 ) return( -1 );
			else					 return( 1 );
		}
		/// todo 1. 同じ角度の場合範囲内にする
		else if ( nCheck1 <= nTo && nCheck2 <= nTo ){
			if ( nCheck1 < nCheck2 ) return( -1 );
			else					 return( 1 );
		}
		else {
			if ( nCheck1 > nFrom ) return( -1 );
			else				   return( 1 );
		}
	}
}

//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（アナログメータ表示）
//
// 機能		:	角度が指定範囲内に入っているか確認
//
// 返り値	:	 0 - 指定範囲外
//				 1 - 指定範囲内
//
// 機能説明	:	指定範囲内の２つの角度内に確認する角度が入っているかチェック
//
// 備考     :   2000.12.05作成 (T.Shimizu)
//
/*
 *  todo 1. 2006.08.10 [NSV661] APT06-012:開始角と終了角が同じ場合に円を描いてしまう件対策 
**/
short AmeterInCheck(
	short	nFrom,
	short	nTo,
	short	nCheck	)
{
	/* ０を挟まない */
	if ( nFrom < nTo ){
		/* APT01-172 ０を挟まない時は同じ角度を範囲内とする 2002.02.28 T.Shimizu */
		if ( nCheck >= nFrom && nCheck <= nTo ){
			return( 1 );
		} else {
			return( 0 );
		}
	}
	/* ０を挟む */
	else {
		/// todo 1. 同じ角度の場合範囲内にする（なぜ上記だけ対策したかは、不明）
		if ( nCheck <= nFrom && nCheck <= nTo || nCheck >= nFrom && nCheck >= nTo ){
			return( 1 );
		} else {
			return( 0 );
		}
	}
}

//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（アナログメータ表示）
//
// 機能		:	アナログメータ用の扇型描画処理
//
// 返り値	:	 0 - 正常終了（固定）
//
// 機能説明	:	指定範囲内で描画すべきメータを扇型で描画する
//				（０原点の円に対応）
//
// 備考     :   2000.12.05作成 (T.Shimizu)
//
/*
 *  todo 1. 2006.08.03 [NSV661] APT06-012:開始角と終了角が同じ場合に円を描いてしまう件対策 
**/
short AMeterDrawPie( 
	AGSWINDOW_SYS	*agsGS,				/* Genifaハンドル						*/
	rect			rDraw,				/* 外接矩形								*/
	short			nDir,				/* 描画方向	(0:時計周り 1:反時計周り)	*/
	short			nDrawNo,			/* レンジＮｏ							*/
	short			nDrawStart,			/* レンジ開始角							*/
	short			nDrawEnd,			/* レンジ終了角							*/
	short			nZero,				/* 原点角								*/
	short			nMonitor,			/* モニタ角								*/
	short			nDrawMin,			/* 描画範囲開始角						*/
	short			nDrawMax,			/* 描画範囲終了角						*/
	short			nPlus,				/* モニタ値の符号(1:正, 0:負)			*/
	short			nCol,				/* 表示色								*/
	short			nZeroNo		)		/* 原点を含むレンジＮｏ					*/
{
	/*======================================*/
	/* 360度以上の場合は360度未満に補正     */
	/*======================================*/
	if ( nDrawEnd >= 3600 ) nDrawEnd -= 3600;
	if ( nDrawMax >= 3600 ) nDrawMax -= 3600;

	TRACE1(("DRAWPIE : No=%d, Start=%d, End=%d, "
			"Zero=%d, Mon=%d, Min=%d, Max=%d, nZeroNo=%d\n",
			nDrawNo, nDrawStart, nDrawEnd,
			nZero, nMonitor, nDrawMin, nDrawMax, nZeroNo));

	/*=======================================================================*/
	/* 時計回り                                                              */
	/*=======================================================================*/
	if ( nDir == 0 ){	// 0:時計周り 1:反時計周り
		/*===================================================================*/
		/* ０度を挟まない (時計回り)                                         */
		/*===================================================================*/
		if ( nDrawStart < nDrawEnd ){
			/*===================================================================*/
			/* レンジ内にモニタ値がある (０度を挟まない, 時計回り)               */
			/*===================================================================*/
			if ( AmeterInCheck(nDrawStart,nDrawEnd,nMonitor) ){
				/* 原点０無し */
				if ( nZero == -1 ){
					draw_pie(agsGS,&rDraw,nMonitor,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
				}
				/* 原点０有り */
				else {
					/* レンジ内に原点がある */
					if ( AmeterInCheck(nDrawStart,nDrawEnd,nZero) ){
						TRACE1(("DRAW 001: Zero In Range.."));
						if ( nMonitor > nZero ){
							if(nPlus) {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nMonitor == nDrawEnd ) { nDrawEnd += 1; }
								draw_pie(agsGS,&rDraw,nMonitor,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
							} else {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nZero == nMonitor ) { nMonitor += 1; }
								draw_pie(agsGS,&rDraw,nZero,nMonitor,NOLINE,nCol,nCol,1,agsREP);
							}
						} else {
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nMonitor == nZero ) { nZero += 1; }
							TRACE1(("[%d]\n",__LINE__));
							draw_pie(agsGS,&rDraw,nMonitor,nZero,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、StartDrawより前側 */
					else if ( nDrawNo > nZeroNo ){
						TRACE1(("DRAW 002: Zero Out Range1[%d]\n",__LINE__));
						/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
						if( nDrawStart == nMonitor ) { nMonitor += 1; }
						draw_pie(agsGS,&rDraw,nDrawStart,nMonitor,NOLINE,nCol,nCol,1,agsREP);
					}
					/* レンジの外に原点があり、EndDrawより後側 */
					else if ( nDrawNo < nZeroNo ){
						TRACE1(("DRAW 003: Zero Out Range2[%d]\n",__LINE__));
						/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
						if( nMonitor == nDrawEnd ) { nDrawEnd += 1; }
						draw_pie(agsGS,&rDraw,nMonitor,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
					}
				}
			}
			/*===================================================================*/
			/* レンジ外にモニタ値がある (０度を挟まない, 時計回り)               */
			/*===================================================================*/
			else {
				/* 原点０無し */
				if ( nZero == -1 ){
					if ( AmeterInCheck(nDrawStart,nMonitor,nDrawEnd) ){
						draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
					}
				}
				/* 原点０有り */
				else {
					/* レンジ内に原点がある */
					/* APT01-172 AmeterInCheck関数を使用する 2002.02.28 T.Shimizu */
					if ( AmeterInCheck(nDrawStart,nDrawEnd,nZero) ){
						TRACE1(("DRAW 011: Zero In Range.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawEnd ||
							 nMonitor == nDrawMax   || nMonitor == nDrawMin ){
							if(nPlus){
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nDrawStart == nZero ) { nZero += 1; }
								draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
							} else {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nZero == nDrawEnd ) { nDrawEnd += 1; }
								draw_pie(agsGS,&rDraw,nZero,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
							}
						} else if ( AmeterInCheck(nDrawMin,nDrawStart,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nZero ) { nZero += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
						} else if ( AmeterInCheck(nDrawEnd,nDrawMax,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nZero == nMonitor ) { nMonitor += 1; }
							draw_pie(agsGS,&rDraw,nZero,nMonitor,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、StartDrawより前側 */
					else if ( nDrawNo > nZeroNo ){
						TRACE1(("DRAW 012: Zero Out Range1.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawEnd ||
							 nMonitor == nDrawMax   || nMonitor == nDrawMin ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は終了角より後 */
						else if ( AmeterInCheck(nDrawEnd,nDrawMax,nMonitor) ||
								  nDrawMin == nDrawStart ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、EndDrawより後側 */
					else if ( nDrawNo < nZeroNo ){
						TRACE1(("DRAW 013: Zero Out Range2.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawEnd ||
							 nMonitor == nDrawMax   || nMonitor == nDrawMin ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は開始角より前 */
						else if ( AmeterInCheck(nDrawMin,nDrawStart,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
					}
				}
			}
		}
		/*===================================================================*/
		/* ０度を挟む (時計回り)                                             */
		/*===================================================================*/
		else{
			/*===============================================================*/
			/* レンジ内にモニタ値がある (０度を挟む, 時計回り)               */
			/*===============================================================*/
			if ( AmeterInCheck(nDrawStart,nDrawEnd,nMonitor) ){
				/* 原点０無し */
				if ( nZero == -1 ){
					draw_pie(agsGS,&rDraw,nMonitor,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
				}
				/* 原点０有り */
				else {
					/* レンジ内に原点がある */
					if ( AmeterInCheck(nDrawStart,nDrawEnd,nZero) ){
						TRACE1(("DRAW 021: Zero In Range [nPlus=%d]..",
								nPlus));
						if ( nMonitor == nDrawStart || nMonitor == nDrawEnd ||
							 nMonitor == nDrawMax   || nMonitor == nDrawMin ){
							if(nPlus) {
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nMonitor == nZero ) { 
									nMonitor += 1;
									TRACE1(("[%d]\n",__LINE__));
									draw_pie(agsGS,&rDraw,nZero,nMonitor,NOLINE,nCol,nCol,1,agsREP);
								} else {
									if( nDrawStart == nZero ) { nZero += 1; }
									TRACE1(("[%d]\n",__LINE__));
									draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
								}
							} else {
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nZero == nMonitor ) { nMonitor += 1; }
								TRACE1(("[%d]\n",__LINE__));
								draw_pie(agsGS,&rDraw,nZero,nMonitor,NOLINE,nCol,nCol,1,agsREP);
							}
						} else if ( AmeterComp(nDrawStart,nDrawEnd,nZero,nMonitor)==-1 ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nZero == nMonitor ) { nMonitor += 1; }
							draw_pie(agsGS,&rDraw,nZero,nMonitor,NOLINE,nCol,nCol,1,agsREP);
						} else if ( AmeterComp(nDrawStart,nDrawEnd,nZero,nMonitor)==1 ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nMonitor == nZero ) { nZero += 1; }
							draw_pie(agsGS,&rDraw,nMonitor,nZero,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、StartDrawより前側 */
					else if ( nDrawNo > nZeroNo ){
						TRACE1(("DRAW 022: Zero Out Range1..[%d]\n",__LINE__));
						/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
						if( nDrawStart == nMonitor ) { nMonitor += 1; }
						draw_pie(agsGS,&rDraw,nDrawStart,nMonitor,NOLINE,nCol,nCol,1,agsREP);
					}
					/* レンジの外に原点があり、EndDrawより後側 */
					else if ( nDrawNo < nZeroNo ){
						TRACE1(("DRAW 023: Zero Out Range2..[%d]\n",__LINE__));
						/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
						if( nMonitor == nDrawEnd ) { nDrawEnd += 1; }
						draw_pie(agsGS,&rDraw,nMonitor,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
					}
				}
			}
			/*===============================================================*/
			/* レンジ外にモニタ値がある (０度を挟む, 時計回り)               */
			/*===============================================================*/
			else {
				/* 原点０無し */
				if ( nZero == -1 ){
					if ( AmeterInCheck(nDrawStart,nMonitor,nDrawEnd) ){
						draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
					}
				}
				/* 原点０有り */
				else {
					/* レンジ内に原点がある */
					if ( AmeterInCheck(nDrawStart,nDrawEnd,nZero) ){
						TRACE1(("DRAW 031: Zero In Range.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawEnd ||
							 nMonitor == nDrawMax   || nMonitor == nDrawMin ){
							if(nPlus) {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nDrawStart == nZero ) { nZero += 1; }
								draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
							} else {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nZero == nDrawEnd ) { nDrawEnd += 1; }
								draw_pie(agsGS,&rDraw,nZero,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
							}
						}
						/* モニタ値は開始角より前 */
						else if ( AmeterInCheck(nDrawMin,nDrawStart,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nZero ) { nZero += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は終了角より後 */
						else if ( AmeterInCheck(nDrawEnd,nDrawMax,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nZero == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nZero,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、StartDrawより前側 */
					else if ( nDrawNo > nZeroNo ){
						TRACE1(("DRAW 032: Zero Out Range1.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawEnd ||
							 nMonitor == nDrawMax   || nMonitor == nDrawMin ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は終了角より後 */
						else if ( AmeterInCheck(nDrawEnd,nDrawMax,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、EndDrawより後側 */
					else if ( nDrawNo < nZeroNo ){
						TRACE1(("DRAW 033: Zero Out Range2.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawEnd ||
							 nMonitor == nDrawMax   || nMonitor == nDrawMin ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は開始角より前 */
						else if ( AmeterInCheck(nDrawMin,nDrawStart,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
					}
				}
			}
		}
	}
	/*=======================================================================*/
	/* 反時計回り                                                            */
	/*=======================================================================*/
	else {
		/*===================================================================*/
		/* ０度を挟まない (反時計回り)                                       */
		/*===================================================================*/
		if ( nDrawStart < nDrawEnd ){
			/*===============================================================*/
			/* レンジ内にモニタ値がある (０度を挟まない, 反時計回り)         */
			/*===============================================================*/
			if ( AmeterInCheck(nDrawStart,nDrawEnd,nMonitor) ){
				/* 原点０無し */
				if ( nZero == -1 ){
					draw_pie(agsGS,&rDraw,nDrawStart,nMonitor,NOLINE,nCol,nCol,1,agsREP);
				}
				/* 原点０有り */
				else {
					/* レンジ内に原点がある */
					if ( AmeterInCheck(nDrawStart,nDrawEnd,nZero) ){
						TRACE1(("DRAW 101: Zero In Range.."));
						if ( nMonitor > nZero ){
							if(nPlus) {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nZero == nMonitor ) { nMonitor += 1; }
								draw_pie(agsGS,&rDraw,nZero,nMonitor,NOLINE,nCol,nCol,1,agsREP);
							} else {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nMonitor == nDrawEnd ) { nDrawEnd += 1; }
								draw_pie(agsGS,&rDraw,nMonitor,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
							}
						} else {
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nMonitor == nZero ) { nZero += 1; }
							TRACE1(("[%d]\n",__LINE__));
							draw_pie(agsGS,&rDraw,nMonitor,nZero,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、StartDrawより前側 */
					else if ( nDrawNo > nZeroNo ){
						TRACE1(("DRAW 102: Zero Out Range1..[%d]\n",__LINE__));
						/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
						if( nMonitor == nDrawEnd ) { nDrawEnd += 1; }
						draw_pie(agsGS,&rDraw,nMonitor,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
					}
					/* レンジの外に原点があり、EndDrawより後側 */
					else if ( nDrawNo < nZeroNo ){
						TRACE1(("DRAW 103: Zero Out Range2..[%d]\n",__LINE__));
						/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
						if( nDrawStart == nMonitor ) { nMonitor += 1; }
						draw_pie(agsGS,&rDraw,nDrawStart,nMonitor,NOLINE,nCol,nCol,1,agsREP);
					}
				}
			}
			/*===============================================================*/
			/* レンジ外にモニタ値がある (０度を挟まない, 反時計回り)         */
			/*===============================================================*/
			else {
				/* 原点０無し */
				if ( nZero == -1 ){
					if ( AmeterInCheck(nDrawMin,nMonitor,nDrawStart) ){
						draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
					}
					draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
				}
				/* 原点０有り */
				else {
					/* レンジ内に原点がある */
					/* APT01-172 AmeterInCheck関数を使用する 2002.02.28 T.Shimizu */
					if ( AmeterInCheck(nDrawStart,nDrawEnd,nZero) ){
						TRACE1(("DRAW 111: Zero In Range.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawMin ||
							 nMonitor == nDrawEnd   || nMonitor == nDrawMax ){
							if(nPlus) {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nZero == nDrawEnd ) { nDrawEnd += 1; }
								draw_pie(agsGS,&rDraw,nZero,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
							} else {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nDrawStart == nZero ) { nZero += 1; }
								draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
							}
						} else if ( AmeterInCheck(nDrawMin,nDrawStart,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nZero == nMonitor ) { nMonitor += 1; }
							draw_pie(agsGS,&rDraw,nZero,nMonitor,NOLINE,nCol,nCol,1,agsREP);
						} else if ( AmeterInCheck(nDrawEnd,nDrawMax,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nZero ) { nZero += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、StartDrawより前側 */
					else if ( nDrawNo > nZeroNo ){
						TRACE1(("DRAW 112: Zero Out Range1.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawMin ||
							 nMonitor == nDrawEnd   || nMonitor == nDrawMax ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は開始角より前 */
						else if ( AmeterInCheck(nDrawMin,nDrawStart,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、EndDrawより後側 */
					else if ( nDrawNo < nZeroNo ){
						TRACE1(("DRAW 113: Zero Out Range2.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawMin ||
							 nMonitor == nDrawEnd   || nMonitor == nDrawMax ){
							if ( AmeterInCheck(nDrawStart,nDrawEnd,nDrawMin) && nMonitor==nDrawMin ){
								nDrawStart = nDrawMin;
							}
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は終了角より後 */
						else if ( AmeterInCheck(nDrawEnd,nDrawMax,nMonitor) || nDrawMin == nDrawStart ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
					}
				}
			}
		}
		/*===================================================================*/
		/* ０度を挟む (反時計回り)                                           */
		/*===================================================================*/
		else{
			/*===============================================================*/
			/* レンジ内にモニタ値がある (０度を挟む, 反時計回り)             */
			/*===============================================================*/
			if ( AmeterInCheck(nDrawStart,nDrawEnd,nMonitor) ){
				/* 原点０無し */
				if ( nZero == -1 ){
					draw_pie(agsGS,&rDraw,nDrawStart,nMonitor,NOLINE,nCol,nCol,1,agsREP);
				}
				/* 原点０有り */
				else {
					/* レンジ内に原点がある */
					if ( AmeterInCheck(nDrawStart,nDrawEnd,nZero) ){
						TRACE1(("DRAW 121: Zero In Range [nPlus=%d]..",
								nPlus));
						if ( nMonitor == nDrawStart || nMonitor == nDrawMin ||
							 nMonitor == nDrawEnd   || nMonitor == nDrawMax ){
							if ( nMonitor == nDrawMin ) nDrawStart = nDrawMin;
							if(nPlus) {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nZero == nMonitor ) { nMonitor += 1; }
								draw_pie(agsGS,&rDraw,nZero,nMonitor,NOLINE,nCol,nCol,1,agsREP);
							} else {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nDrawStart == nZero ) { nZero += 1; }
								draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
							}
						} else if ( AmeterComp(nDrawStart,nDrawEnd,nZero,nMonitor)==-1 ){
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nMonitor == nZero ) { nMonitor += 1; }
							TRACE1(("[%d]\n",__LINE__));
							draw_pie(agsGS,&rDraw,nZero,nMonitor,NOLINE,nCol,nCol,1,agsREP);
						} else if ( AmeterComp(nDrawStart,nDrawEnd,nZero,nMonitor)==1 ){
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nMonitor == nZero ) { nZero += 1; }
							TRACE1(("[%d]\n",__LINE__));
							draw_pie(agsGS,&rDraw,nMonitor,nZero,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、StartDrawより前側 */
					else if ( nDrawNo > nZeroNo ){
						TRACE1(("DRAW 122: Zero Out Range1..[%d]\n",__LINE__));
						/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
						if( nMonitor == nDrawEnd ) { nDrawEnd += 1; }
						draw_pie(agsGS,&rDraw,nMonitor,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
					}
					/* レンジの外に原点があり、EndDrawより後側 */
					else if ( nDrawNo < nZeroNo ){
						TRACE1(("DRAW 123: Zero Out Range2..[%d]\n",__LINE__));
						/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
						if( nDrawStart == nMonitor ) { nMonitor += 1; }
						draw_pie(agsGS,&rDraw,nDrawStart,nMonitor,NOLINE,nCol,nCol,1,agsREP);
					}
				}
			}
			/*===============================================================*/
			/* レンジ外にモニタ値がある (０度を挟む, 反時計回り)             */
			/*===============================================================*/
			else {
				/* 原点０無し */
				if ( nZero == -1 ){
					if ( AmeterInCheck(nDrawMin,nMonitor,nDrawStart) ){
						draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
					}
				}
				/* 原点０有り */
				else {
					/* レンジ内に原点がある */
					if ( AmeterInCheck(nDrawStart,nDrawEnd,nZero) ){
						TRACE1(("DRAW 131: Zero In Range.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawMin ||
							 nMonitor == nDrawEnd   || nMonitor == nDrawMax ){
							if(nPlus) {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nZero == nDrawEnd ) { nDrawEnd += 1; }
								draw_pie(agsGS,&rDraw,nZero,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
							} else {
								TRACE1(("[%d]\n",__LINE__));
								/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
								if( nDrawStart == nZero ) { nZero += 1; }
								draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
							}
						}
						/* モニタ値は開始角より前 */
						else if ( AmeterInCheck(nDrawMin,nDrawStart,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nZero == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nZero,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は終了角より後 */
						else if ( AmeterInCheck(nDrawEnd,nDrawMax,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nZero ) { nZero += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nZero,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、StartDrawより前側 */
					else if ( nDrawNo > nZeroNo ){
						TRACE1(("DRAW 132: Zero Out Range1.."));
						if ( nMonitor == nDrawStart || nMonitor == nDrawEnd ||
							 nMonitor == nDrawMax   || nMonitor == nDrawMin ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は開始角より前 */
						else if ( AmeterInCheck(nDrawMin,nDrawStart,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
					}
					/* レンジの外に原点があり、EndDrawより後側 */
					else if ( nDrawNo < nZeroNo ){
						TRACE1(("DRAW 133: Zero Out Range2"));
						if ( nMonitor == nDrawStart || nMonitor == nDrawEnd ||
							 nMonitor == nDrawMax   || nMonitor == nDrawMin ){
							if ( AmeterInCheck(nDrawStart,nDrawEnd,nDrawMin) && nMonitor==nDrawMin ){
								nDrawStart = nDrawMin;
							}
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
						/* モニタ値は終了角より後 */
						else if ( AmeterInCheck(nDrawEnd,nDrawMax,nMonitor) ){
							TRACE1(("[%d]\n",__LINE__));
							/* todo 1. 開始角と終了角が同じ場合に円を描いてしまう件対策 */
							if( nDrawStart == nDrawEnd ) { nDrawEnd += 1; }
							draw_pie(agsGS,&rDraw,nDrawStart,nDrawEnd,NOLINE,nCol,nCol,1,agsREP);
						}
					}
				}
			}
		}
	}
	TRACE1(("\n"));

	return( 0 );

}
