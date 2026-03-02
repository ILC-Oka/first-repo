/*
 * $(s)
 * ファイル名
 *			DrawDataTrace.c
 *
 * 機能
 *			ﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ描画に関連する関数群
 *
 * 主関数
 *			DrawDataTrace()				- ﾃﾞｰﾀﾄﾚｰｽﾞｸﾞﾗﾌ描画ﾒｲﾝ
 *
 * 著作権
 *			Copyright(c) 2004-2007 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.00  ( 2007.11.23   向山       )
 *				- 新規作成
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef NB_V1
#include <stdbool.h>
#endif
#include "genifa.h"
#include "gtchar.h"
#include "gprivate.h"

//#include "gbasiccontrol.h"
#include "gbutton.h"
//#include "gcheckbox.h"
#include "glabel.h"
#include "glist.h"
//#include "gpicture.h"
//#include "gprogressbar.h"
//#include "gradiobutton.h"
#include "gtextbox.h"
//#include "gtextboxex.h"
#include "gscrollbarex.h"
//#include "ggrid.h"
#include "gstatictext.h"
#include "GResource.h"
#include "GControlID.h"

// #include "extfont.h"

#include "CommonDataTrace.h"

#include "gsline.h"
#include "gspoly.h"

#include "apt2api.h"

/*---------------------------------------------------------------------------
	構造体
----------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------
	関数のプロトタイプ宣言
----------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif
/******************************/
/***	別ﾌｧｲﾙ、ﾗｲﾌﾞﾗﾘ		***/
/******************************/
void draw_fill(short nX, short nY, short nWidth, short nHeight, unsigned short usColor);
void draw_line(short nX1, short nY1, short nX2, short nY2, unsigned short usColor);
void draw_point(short nX, short nY, unsigned short usColor);
void draw_poly(GPoly *pgpPolygon, unsigned short usColor, GRect pgrClip);
void draw_flush(short nX, short nY, short nWidth, short nHeight);

void draw_set_bold(short nBold);

#ifdef __cplusplus
};
#endif

/*---------------------------------------------------------------------------
	関数の定義(別ﾌｧｲﾙ、ﾗｲﾌﾞﾗﾘ)
----------------------------------------------------------------------------*/
GTCHAR*	GPIstrcat( GTCHAR *pString1, const GTCHAR *pString2 );
GTCHAR*	GPIstrncat( GTCHAR *pString1, const GTCHAR *pString2, size_t nCount );
int		GPIstrcmp( const GTCHAR *pString1, const GTCHAR *pString2 );
int		GPIstricmp( const GTCHAR *pString1, const GTCHAR *pString2 );
GTCHAR*	GPIstrcpy( GTCHAR *pString1, const GTCHAR *pString2 );
GTCHAR*	GPIstrncpy( GTCHAR *pString1, const GTCHAR *pString2, size_t nCount );
int		GPIstrncmp( const GTCHAR *pString1, const GTCHAR *pString2, size_t nCount );
int		GPIstrnicmp( const GTCHAR *pString1, const GTCHAR *pString2, size_t nCount );
int		GPIsprintf( GTCHAR *pBuffer, const GTCHAR *pFormat, ... );
int		GPIsscanf( const GTCHAR *pBuffer, const GTCHAR *pFormat, ... );
short	GetCountWCharString(LPWSTR lpwString, short nMaxCount);

/*---------------------------------------------------------------------------
    ﾌﾟﾘﾌﾟﾛｾｯｻ
----------------------------------------------------------------------------*/
#define DEBUG_PRINT

/*---------------------------------------------------------------------------
	変数の定義
----------------------------------------------------------------------------*/
														/*1画面に表示するｸﾞﾗﾌﾃﾞｰﾀ点数ｲﾝﾃﾞｯｸｽ*/
static	short				gnDataPointCountIndex = GRAPH_DATA_DEF_POINT_INDEX;
														/*1画面に表示するﾁｬﾈﾙｸﾞﾗﾌのY軸最大値*/
static	DWORD				gdwGraphYScaleMax = GRAPH_DATA_DEF_MAX_1WORD;
static	DWORD				gdwGraphYScaleMin = 0;				/*1画面に表示するﾁｬﾈﾙｸﾞﾗﾌのY軸最小値*/
static	short				gnGraphDataPointTop = 0;			//1画面に表示するｸﾞﾗﾌﾃﾞｰﾀの先頭(X軸)
static	short				gnGraphDataTop = 0;					//描画しているｸﾞﾗﾌの先頭ｲﾝﾃﾞｯｸｽ(Y軸)
static	short				gnCursorPos = 0;					//描画しているｶｰｿﾙの表示位置
static	long				glCurPosTime = 0;					//ｶｰｿﾙ位置の時間（表示は1000分の1にして行う）

static	GRect				grectGraphCtrl;						//ｸﾞﾗﾌを表示するｺﾝﾄﾛｰﾙの座標
static	BOOL				gbExecReadFlg = FALSE;				/*ﾄﾚｰｽﾃﾞｰﾀ読込み実行ﾌﾗｸﾞ*/

static	short				gnGraphMaxDataCount = 0;			//1画面に描画するｸﾞﾗﾌの最大本数
static	short				gnGraphBitDataCount = 0;			//接点ﾃﾞｰﾀﾄﾚｰｽ画面に描画するｸﾞﾗﾌの最大本数
static	short				gnGraphChannelDataCount = 0;		//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ画面に描画するｸﾞﾗﾌの最大本数

														//ｸﾞﾗﾌﾃﾞｰﾀ
static	GTextBox*			gtxtXAxis[GRAPH_DATA_MAX_X_AXIS];

static	USHORT				gunGraphColor = 0;						//ｸﾞﾗﾌ描画色
static	USHORT				gunChannelGraphColor[] =
{
	CHANNEL_GRAPH_COLOR_1,		//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-1(白色)
	CHANNEL_GRAPH_COLOR_2,		//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-2(赤色)
	CHANNEL_GRAPH_COLOR_3,		//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-3(黄色)
	CHANNEL_GRAPH_COLOR_4,		//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-4(水色)
	CHANNEL_GRAPH_COLOR_5,		//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-5(緑色)
	CHANNEL_GRAPH_COLOR_6,		//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-6(青色)
};
static	USHORT				gunGraphBackColor = 0;					//ｸﾞﾗﾌ背景色
static	short				gnGraphTBMargin = 0;					//ｸﾞﾗﾌ上下ﾏｰｼﾞﾝ

static	WORD				gwValueStrID[BITADDR_VAL_MAX][BIT_MAX] =
{
	{ID_STRING00045, ID_STRING00046},
	{ID_STRING00047, ID_STRING00048}
};

static	WORD				gwChannellFormatStrID[CHLADDR_FORMAT_MAX] =
{
	ID_STRING00190,
	ID_STRING00191,
	ID_STRING00192,
	ID_STRING00193,
};

static	WORD				gwAddrValFormat = BITADDR_VAL_STR;

static	short	gsXAxisScaleTable[] =
{
	10, 20, 50, 100, 150, 200, 250, 300, 350, 400, 450, 500
};

static	void*		gpBitAddrInfo[GRAPH_DATA_DISP_COUNT][CTRL_IDX_MAX] = {0};
static	void*		gpChannelAddrInfo[GRAPH_DATA_DISP_COUNT][CTRL_IDX_MAX] = {0};

static	void*		gpSampInfo[SAMP_IDX_MAX] = {0};
static	void*		gpCursorCtrl[2] = {0};
static	void*		gpCursorTimeCtrl = NULL;

static	WORD		gwChannelFormat = CHLADDR_FORMAT_DEC;

static	CHANNEL_FORMAT_TABLE		gstChannelFormatTable[2][CHLADDR_FORMAT_MAX] =
{
	{
		{CHLADDR_FORMAT_BIN,	"%X"	},	/*BIN*/
		{CHLADDR_FORMAT_DEC,	"%u"	},	/*10進数*/
		{CHLADDR_FORMAT_REAL,	"%d"	},	/*符号付10進数*/
		{CHLADDR_FORMAT_HEX,	"%X"	},	/*HEX*/
	},
	{
		{CHLADDR_FORMAT_BIN,	"%X"	},	/*BIN*/
		{CHLADDR_FORMAT_DEC,	"%lu"	},	/*10進数*/
		{CHLADDR_FORMAT_REAL,	"%ld"	},	/*符号付10進数*/
		{CHLADDR_FORMAT_HEX,	"%X"	},	/*HEX*/
	}
};

static	DWORD		gwChannelScaleMax[GRAPHDATA_MAX] =
{
	GRAPH_DATA_DEF_MAX_1WORD,	/*65535		:1WORD指定時のY軸最大値*/
	GRAPH_DATA_DEF_MAX_2WORD	/*4294967295:2WORD指定時のY軸最大値*/
};

//*****************************************************************************
//各ﾃﾞｰﾀ設定・取得
//*****************************************************************************
/*X軸拡大・縮小（表示点数制御）・・・接点・ﾁｬﾈﾙ*/
short	getGraphXPoint()			{return(gsXAxisScaleTable[gnDataPointCountIndex]);		}
short	getDefaultGraphXPoint()		{return(gsXAxisScaleTable[GRAPH_DATA_DEF_POINT_INDEX]);	}
void	setDefaultGraphXPoint()		{gnDataPointCountIndex = GRAPH_DATA_DEF_POINT_INDEX;	}
BOOL	IsMaxZoomXScale()
{
	BOOL	bRet = FALSE;
	if (GRAPH_DATA_MIN_POINT == getGraphXPoint()) {
		bRet = TRUE;
	}
	return(bRet);
}
void	ZoomGraphXScale()
{
	if (GRAPH_DATA_MIN_POINT < getGraphXPoint()) {
		gnDataPointCountIndex -= 1;
	}
}
BOOL	IsMaxFarXScale()
{
	BOOL	bRet = FALSE;
	if (GRAPH_DATA_MAX_POINT == getGraphXPoint()) {
		bRet = TRUE;
	}
	return(bRet);
}
void	FarGraphXScale()
{
	if (GRAPH_DATA_MAX_POINT > getGraphXPoint()) {
		gnDataPointCountIndex += 1;
	}
}

/*Y軸拡大・縮小（表示範囲制御）・・・ﾁｬﾈﾙのみ*/
DWORD	getChannelMaxScale()				{return(gwChannelScaleMax[getChannelAddrUnit()]);	};	/*表示可能最大範囲*/
DWORD	getChannelMinScale()				{return(GRAPH_DATA_MIN_YSCALE);	};						/*表示可能最小範囲*/
DWORD	getGraphYMaxScale()					{return(gdwGraphYScaleMax);		};						/*表示する最大値*/
void	setGraphYMaxScale(DWORD dwVal)		{gdwGraphYScaleMax = dwVal;		};
DWORD	getGraphYMinScale()					{return(gdwGraphYScaleMin);		};						/*表示する最小値*/
void	setGraphYMinScale(DWORD dwVal)		{gdwGraphYScaleMin = dwVal;		};
BOOL	IsMaxZoomYScale()
{
	if (getChannelMinScale() >= (getGraphYMaxScale() - getGraphYMinScale())) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
}
BOOL	IsMaxFarYScale()
{
	if (getChannelMaxScale() <= (getGraphYMaxScale() - getGraphYMinScale())) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
}
void	FarGraphYScale()
{
	DWORD	dwScale = 0;
	/*現在の表示範囲取得*/
	dwScale = getGraphYMaxScale() - getGraphYMinScale() + 1;
	/*表示範囲設定*/
	if (dwScale > getGraphYMinScale()) {
		if (0 >= getGraphYMinScale()) {
			setGraphYMaxScale(getGraphYMaxScale() + dwScale);
		}
		else {
			setGraphYMaxScale(dwScale - (DWORD)(1));
			setGraphYMinScale(0);
		}
	}
	else {
		setGraphYMinScale(getGraphYMinScale() - dwScale);
	}
}
void	ZoomGraphYScale()
{
	DWORD	dwScale = 0, dwTemp = 0;
	/*拡大した場合の表示範囲取得*/
	dwTemp = getGraphYMaxScale() - getGraphYMinScale();
	if (GRAPH_DATA_DEF_MAX_2WORD <= dwTemp) {
		dwScale = ((dwTemp - 1) / 2) + 1;
	}
	else {
		dwScale = (dwTemp + 1) / 2;
	}
	/*下限値設定*/
	setGraphYMinScale(getGraphYMinScale() + dwScale);
}
void	setDefaultGraphYScale()
{
	setGraphYMaxScale(getChannelMaxScale());
	setGraphYMinScale(0);
}

BOOL	IsMaxYScale()
{
	if (getChannelMaxScale() <= getGraphYMaxScale()) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
}
BOOL	IsMinYScale()
{
	if (0 >= getGraphYMinScale()) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
}
void	IncGraphYScale()
{
	/*現在の表示範囲取得*/
	DWORD	dwScale = getGraphYMaxScale() - getGraphYMinScale();
	/*範囲設定*/
	if (getChannelMaxScale() <= (getGraphYMaxScale() + GRAPH_DATA_MOVE_YSCALE)) {
		setGraphYMaxScale(getChannelMaxScale());
		setGraphYMinScale(getChannelMaxScale() - dwScale);
	}
	else {
		setGraphYMaxScale(getGraphYMaxScale() + GRAPH_DATA_MOVE_YSCALE);
		setGraphYMinScale(getGraphYMinScale() + GRAPH_DATA_MOVE_YSCALE);
	}
}
void	DecGraphYScale()
{
	/*現在の表示範囲取得*/
	DWORD	dwScale = getGraphYMaxScale() - getGraphYMinScale();
	/*範囲設定*/
	if (getGraphYMinScale() <= GRAPH_DATA_MOVE_YSCALE) {
		setGraphYMaxScale(dwScale);
		setGraphYMinScale(0);
	}
	else {
		setGraphYMaxScale(getGraphYMaxScale() - GRAPH_DATA_MOVE_YSCALE);
		setGraphYMinScale(getGraphYMinScale() - GRAPH_DATA_MOVE_YSCALE);
	}
}
void	IncPageGraphYScale()
{
	/*現在の表示範囲取得*/
	DWORD	dwScale = getGraphYMaxScale() - getGraphYMinScale();
	/*範囲設定*/
	if (getChannelMaxScale() <= (getGraphYMaxScale() + dwScale + 1)) {
		setGraphYMaxScale(getChannelMaxScale());
		setGraphYMinScale(getChannelMaxScale() - dwScale);
	}
	else {
		setGraphYMaxScale(getGraphYMaxScale() + (dwScale + 1));
		setGraphYMinScale(getGraphYMinScale() + (dwScale + 1));
	}
}
void	DecPageGraphYScale()
{
	/*現在の表示範囲取得*/
	DWORD	dwScale = getGraphYMaxScale() - getGraphYMinScale();
	/*範囲設定*/
	if (getGraphYMinScale() <= (dwScale + 1)) {
		setGraphYMaxScale(dwScale);
		setGraphYMinScale(0);
	}
	else {
		setGraphYMaxScale(getGraphYMaxScale() - (dwScale + 1));
		setGraphYMinScale(getGraphYMinScale() - (dwScale + 1));
	}
}

/*ｶｰｿﾙ位置*/
short	getCursorPos()				{return(gnCursorPos);	}
void	setCursorPos(short sVal)	{gnCursorPos = sVal;	}
BOOL	IsMaxCurPos()
{
	BOOL	bRet = FALSE;
	if ((getCursorPos() + 1) >= getGraphXPoint()) {
		bRet = TRUE;
	}
	if (getBitDataCount() <= (getGraphPointTop() + getCursorPos() + 1)) {
		bRet = TRUE;
	}
	return(bRet);
}
BOOL	IsMinCurPos()
{
	BOOL	bRet = FALSE;
	if (0 == getCursorPos()) {
		bRet = TRUE;
	}
	return(bRet);
}
void	MoveRCurPos()
{
	if (!IsMaxCurPos()) {
		setCursorPos((getCursorPos() + 1));
	}
}
void	MoveRRCurPos()
{
	if (!IsMaxCurPos()) {
		if ((getCursorPos() + 1 + MOVE_CUR_RRLL_SIZE) >= getGraphXPoint()) {
			setCursorPos((getGraphXPoint() - 1));
		}
		else if (getBitDataCount() <= (getGraphPointTop() + getCursorPos() + MOVE_CUR_RRLL_SIZE + 1)) {
			setCursorPos(getBitDataCount() - getGraphPointTop() - 1);
		}
		else {
			setCursorPos((getCursorPos() + MOVE_CUR_RRLL_SIZE));
		}
	}
}
void	MoveREdgeCurPos()
{
	setCursorPos((getGraphXPoint() - 1));
}
void	MoveLCurPos()
{
	if (!IsMinCurPos()) {
		setCursorPos((getCursorPos() - 1));
	}
}
void	MoveLLCurPos()
{
	if (!IsMinCurPos()) {
		if (getCursorPos() <= MOVE_CUR_RRLL_SIZE) {
			setCursorPos(0);
		}
		else {
			setCursorPos((getCursorPos() - MOVE_CUR_RRLL_SIZE));
		}
	}
}
void	MoveLEdgeCurPos()
{
	setCursorPos(0);
}

/*ｶｰｿﾙ位置時間	*/
long	getCurPosTime()				{return(glCurPosTime);		}
void	setCurPosTime(long lVal)	{glCurPosTime = lVal;		}

/*ﾄﾚｰｽﾃﾞｰﾀ読込み実行ﾌﾗｸﾞ*/
BOOL	getExecReadFlg()			{return(gbExecReadFlg);		}
void	setExecReadFlg(BOOL bFlg)	{gbExecReadFlg = bFlg;		}

/*ｸﾞﾗﾌ表示先頭（ｸﾞﾗﾌY軸）	*/
void	setGraphDataTop(short nTop)	{gnGraphDataTop = nTop;		}
short	getGraphDataTop()			{return(gnGraphDataTop);	}
BOOL	IsMaxGraphDataTop()
{
	BOOL	bRet = FALSE;
	if (getBitAddrCount() <= (getGraphDataTop() + getBitGraphCount())) {
		bRet = TRUE;
	}
	return(bRet);
}
BOOL	IsMinGraphDataTop()
{
	BOOL	bRet = FALSE;
	if (0 >= getGraphDataTop()) {
		bRet = TRUE;
	}
	return(bRet);
}
void	IncGraphDataTop()
{
	if (!IsMaxGraphDataTop()) {
		gnGraphDataTop += 1;
	}
}
void	DecGraphDataTop()
{
	if (!IsMinGraphDataTop()) {
		gnGraphDataTop -= 1;
	}
}

/*表示ｸﾞﾗﾌﾃﾞｰﾀ先頭（ｸﾞﾗﾌX軸）	*/
void	setGraphPointTop(short nTop)	{gnGraphDataPointTop = nTop;	}
short	getGraphPointTop()				{return(gnGraphDataPointTop);	}
BOOL	IsGraphPointMax()
{
	BOOL	bRet = FALSE;
	if (getBitDataCount() <= getGraphPointTop() + getGraphXPoint()) {
		bRet = TRUE;
	}
	return(bRet);
}
BOOL	IsGraphPointMin()
{
	BOOL	bRet = FALSE;
	if (0 >= getGraphPointTop()) {
		bRet = TRUE;
	}
	return(bRet);
}
void	IncGraphPointTop()
{
	short	nPoint = (short)(getGraphPointTop() + getGraphXPoint());
	if (getBitDataCount() > nPoint) {
		setGraphPointTop(getGraphPointTop() + 1);
	}
}
void	DecGraphPointTop()
{
	if (0 < getGraphPointTop()) {
		setGraphPointTop(getGraphPointTop() - 1);
	}
}
void	IncPageGraphPointTop()
{
	short	nPoint1 = (short)(getBitDataCount() - getGraphXPoint());
	short	nPoint2 = (short)(getGraphPointTop() + getGraphXPoint());
	if (nPoint1 <= nPoint2) {
		setGraphPointTop(nPoint1);
	}
	else {
		setGraphPointTop(nPoint2);
	}
}
void	DecPageGraphPointTop()
{
	if (0 < getGraphPointTop()) {
		if (getGraphXPoint() > getGraphPointTop()) {
			setGraphPointTop(0);
		}
		else {
			setGraphPointTop((getGraphPointTop() - getGraphXPoint()));
		}
	}
}
//ｸﾞﾗﾌ色
void	setGraphColor(USHORT unColor)		{gunGraphColor = unColor;		}
USHORT	getGraphColor()						{return(gunGraphColor);			}
USHORT	getChannelGraphColor(WORD wIndex)
{
	if (wIndex < (sizeof(gunChannelGraphColor) / sizeof(USHORT))) {
		return(gunChannelGraphColor[wIndex]);
	}
	else {
		return(gunChannelGraphColor[0]);
	}
}
//ｸﾞﾗﾌ背景色
void	setGraphBackColor(USHORT unColor)	{gunGraphBackColor = unColor;	}
USHORT	getGraphBackColor()					{return(gunGraphBackColor);		}
//ｸﾞﾗﾌ間縦ﾏｰｼﾞﾝ
void	setGraphTBMargin(short sVal)		{gnGraphTBMargin = sVal;		}
short	getGraphTBMargin()					{return(gnGraphTBMargin);		}
//1画面に表示するｸﾞﾗﾌ本数
void	setGraphMaxCount(short sVal)		{gnGraphMaxDataCount = sVal;	}
short	getGraphMaxCount()					{return(gnGraphMaxDataCount);	}
void	setBitGraphCount(short sVal)		{gnGraphBitDataCount = sVal;	}
short	getBitGraphCount()					{return(gnGraphBitDataCount);	}
void	setChannelGraphCount(short sVal)	{gnGraphChannelDataCount = sVal;	}
short	getChannelGraphCount()				{return(gnGraphChannelDataCount);	}

void	setBitAddrValFmt(WORD wVal)		{gwAddrValFormat = wVal;	};
WORD	getBitAddrValFmt(void)			{return(gwAddrValFormat);	};

void	setChannelFormat(WORD wVal)		{gwChannelFormat = wVal;	};
WORD	getChannelFormat(void)			{return(gwChannelFormat);	};

/*接点値表示ﾘｿｰｽ文字列ID取得*/
WORD	getBitValueStrID(WORD wVal)	{return(gwValueStrID[getBitAddrValFmt()][wVal]);};
/*ﾁｬﾈﾙ表示書式文字列ID取得	*/
WORD	getChannelFormatStrID(WORD wIndex)	{return(gwChannellFormatStrID[wIndex]);	};

/*接点ｱﾄﾞﾚｽ情報表示ｺﾝﾄﾛｰﾙ（変数種別、ｱﾄﾞﾚｽ、接点値）*/
void	setBitAddrInfoCtrl(WORD	wIndex, WORD wCtrl, void *pCtrl)
{
	if ((wIndex < GRAPH_DATA_DISP_COUNT) && (wCtrl < CTRL_IDX_MAX)) {
		gpBitAddrInfo[wIndex][wCtrl] = pCtrl;
	}
}
void*	getBitAddrInfoCtrl(WORD	wIndex, WORD wCtrl)
{
	if ((wIndex < GRAPH_DATA_DISP_COUNT) && (wCtrl < CTRL_IDX_MAX)) {
		return(gpBitAddrInfo[wIndex][wCtrl]);
	}
	else {
		return(NULL);
	}
}
/*ﾁｬﾈﾙｱﾄﾞﾚｽ情報表示ｺﾝﾄﾛｰﾙ（変数種別、ｱﾄﾞﾚｽ、接点値）*/
void	setChannelAddrInfoCtrl(WORD	wIndex, WORD wCtrl, void *pCtrl)
{
	if ((wIndex < GRAPH_DATA_DISP_COUNT) && (wCtrl < CTRL_IDX_MAX)) {
		gpChannelAddrInfo[wIndex][wCtrl] = pCtrl;
	}
}
void*	getChannelAddrInfoCtrl(WORD	wIndex, WORD wCtrl)
{
	if ((wIndex < GRAPH_DATA_DISP_COUNT) && (wCtrl < CTRL_IDX_MAX)) {
		return(gpChannelAddrInfo[wIndex][wCtrl]);
	}
	else {
		return(NULL);
	}
}

/*ｻﾝﾌﾟﾘﾝｸﾞ時間表示	*/
void	setSampInfoCtrl(WORD wIndex, void *pCtrl)
{
	if (wIndex < SAMP_IDX_MAX) {
		gpSampInfo[wIndex] = pCtrl;
	}
}
void*	getSampInfoCtrl(WORD	wIndex)
{
	if (wIndex < SAMP_IDX_MAX) {
		return(gpSampInfo[wIndex]);
	}
	else {
		return(NULL);
	}
}

/*ｶｰｿﾙｺﾝﾄﾛｰﾙ（多角形、直線）*/
void	setCursorCtrl(WORD wCtrl, void *pCtrl)
{
	gpCursorCtrl[wCtrl] = pCtrl;
}
void*	getCursorCtrl(WORD wCtrl)
{
	return(gpCursorCtrl[wCtrl]);
}
/*ｶｰｿﾙ位置時間ｺﾝﾄﾛｰﾙ	*/
void	setCursorTimeCtrl(void *pCtrl)	{gpCursorTimeCtrl = pCtrl;	}
void*	getCursorTimeCtrl(void)			{return(gpCursorTimeCtrl);	}

/*ﾁｬﾈﾙ値表示書式文字列取得*/
char*	getChannelFormatString(WORD wUnit, WORD wIndex)	{return(gstChannelFormatTable[wUnit][wIndex].szFormat);};

/*
 *	<summary>		:	ﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ描画初期処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ描画に必要な各変数を初期化する
 */
void InitializeDataTraceDraw()
{
	char	cResolution = 0;						/* 解像度識別用*/
	/*各設定値のﾃﾞﾌｫﾙﾄ設定*/
	setGraphPointTop(0);							/*1画面に表示するｸﾞﾗﾌﾃﾞｰﾀの先頭	*/
	setGraphDataTop(0);								/*描画しているｸﾞﾗﾌの先頭ｲﾝﾃﾞｯｸｽ	*/
	/*1画面に描画するｸﾞﾗﾌの最大本数*/
	setGraphMaxCount(GRAPH_DATA_DISP_COUNT);
	/*HW情報から画面ｻｲｽﾞ取得*/
	cResolution = getResolution();
	/*各画面の1画面のｸﾞﾗﾌ表示最大数設定*/
	switch (cResolution) {
	case NS_RESOLUTION_VGA:				/*VGA*/
		setBitGraphCount(GRAPH_DISP_COUNT_VGA_BIT);		/*接点ﾃﾞｰﾀﾄﾚｰｽ 6本*/
		setChannelGraphCount(GRAPH_DISP_COUNT_VGA_CH);	/*ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ 6本*/
		break;
	case NS_RESOLUTION_XGA:				/*XGA*/
		setBitGraphCount(GRAPH_DISP_COUNT_XGA_BIT);		/*接点ﾃﾞｰﾀﾄﾚｰｽ 12本*/
		setChannelGraphCount(GRAPH_DISP_COUNT_XGA_CH);	/*ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ 6本*/
		break;
	case NS_RESOLUTION_SVGA:			/*SVGA*/
	default:
		setBitGraphCount(GRAPH_DISP_COUNT_SVGA_BIT);	/*接点ﾃﾞｰﾀﾄﾚｰｽ 8本*/
		setChannelGraphCount(GRAPH_DISP_COUNT_SVGA_CH);	/*ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ 6本*/
		break;
	}

	setDefaultGraphXPoint();						/*1画面に描画するｸﾞﾗﾌ点数		*/
	setDefaultGraphYScale();						/*1画面に描画するﾁｬﾈﾙｸﾞﾗﾌ範囲	*/

	GDMZeroClear(&grectGraphCtrl, sizeof(GRect));	/*ｸﾞﾗﾌを表示するｺﾝﾄﾛｰﾙの座標*/

	//ｸﾞﾗﾌﾃﾞｰﾀ
	GDMZeroClear(gtxtXAxis, sizeof(GTextBox*) * GRAPH_DATA_MAX_X_AXIS);

	setGraphColor(DEFAULT_GRAPH_COLOR);				/*ｸﾞﾗﾌ描画色(白)*/
	setGraphBackColor(DEFAULT_GRAPH_BACK_COLOR);	/*ｸﾞﾗﾌ背景色*/
	setGraphTBMargin(DEFAULT_GRAPH_TB_MARGIN);		/*ｸﾞﾗﾌ上下ﾏｰｼﾞﾝ*/
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void setGraphCtrlRect(GRect rectR)
{
//	grectGraphCtrl.nXmin = pRect->nXmin;
//	grectGraphCtrl.nYmin = pRect->nYmin;
//	grectGraphCtrl.nXmax = pRect->nXmax;
//	grectGraphCtrl.nYmax = pRect->nYmax;
	grectGraphCtrl = rectR;
}
short getGraphCtrlXmin(void)	{return(grectGraphCtrl.nXmin);						};
short getGraphCtrlXmax(void)	{return(grectGraphCtrl.nXmax);						};
short getGraphCtrlYmin(void)	{return(grectGraphCtrl.nYmin);						};
short getGraphCtrlYmax(void)	{return(grectGraphCtrl.nYmax);						};
short getGraphCtrlXLen(void)	{return(getGraphCtrlXmax() - getGraphCtrlXmin());	};
short getGraphCtrlYLen(void)	{return(getGraphCtrlYmax() - getGraphCtrlYmin());	};

BOOL	IsGraphDraw(WORD wDrawFlg)
{
	BOOL	bRet = FALSE;
	if ((wDrawFlg | DATATRACE_DRAW_GRAPH)) {
		bRet = TRUE;
	}
	return(bRet);
}

BOOL	IsAddrDraw(WORD wDrawFlg)
{
	BOOL	bRet = FALSE;
	if ((wDrawFlg | DATATRACE_DRAW_ADDR)) {
		bRet = TRUE;
	}
	return(bRet);
}

BOOL	IsValueDraw(WORD wDrawFlg)
{
	BOOL	bRet = FALSE;
	if ((wDrawFlg | DATATRACE_DRAW_VALUE)) {
		bRet = TRUE;
	}
	return(bRet);
}

BOOL	IsKindDraw(WORD wDrawFlg)
{
	BOOL	bRet = FALSE;
	if ((wDrawFlg | DATATRACE_DRAW_KIND)) {
		bRet = TRUE;
	}
	return(bRet);
}

void	setDrawDefaultSetting(void)
{
	setGraphDataTop(0);			/*描画しているｸﾞﾗﾌの先頭ｲﾝﾃﾞｯｸｽ(接点用Y軸)*/
	setGraphPointTop(0);		/*1画面に表示するｸﾞﾗﾌﾃﾞｰﾀの先頭(X軸)*/
	setDefaultGraphYScale();	/*描画しているｸﾞﾗﾌの表示範囲(ﾁｬﾈﾙ用Y軸)*/
	setCursorPos(0);			/*ｶｰｿﾙ位置*/
}

/*
 *	<summary>		:	ﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ描画ﾒｲﾝ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ描画ﾒｲﾝ
 */
void DrawBitDataTrace(WORD wDrawFlg)
{
	WORD		i;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	/****************************************/
	/*描画ｽｲｯﾁをﾁｪｯｸしながら描画していく	*/
	/****************************************/
	/*描画実施*/
	for (i = 0; i < getBitGraphCount(); i++) {
		/*描画ﾁｪｯｸ*/
		if ((getGraphDataTop() + i) >= getBitAddrCount()) {
			break;
		}
		/*ｱﾄﾞﾚｽ情報表示	*/
		DrawBitAddrInfo(i, wDrawFlg);
	}
	/*ｶｰｿﾙ位置時間表示*/
	if (NULL != getCursorTimeCtrl()) {
		/*ｶｰｿﾙ位置時間文字列取得	*/
		GetCurPosTimeString(szTextBuf);
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間表示*/
		GTextBox_SetString(getCursorTimeCtrl(), szTextBuf);
	}
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawBitAddrInfo(WORD wIndex, WORD wDrawFlg)
{
	/****************************************/
	/*描画ｽｲｯﾁをﾁｪｯｸしながら描画していく	*/
	/****************************************/
	/*変数種別表示*/
	if (IsKindDraw(wDrawFlg)) {
		DrawBitAddrKind(wIndex);
	}
	/*ｱﾄﾞﾚｽ表示*/
	if (IsAddrDraw(wDrawFlg)) {
		DrawBitAddr(wIndex);
	}
	/*接点値表示*/
	if (IsValueDraw(wDrawFlg)) {
		/*接点値表示*/
		DrawBitAddrValue(wIndex);
	}
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawBitAddrKind(WORD wIndex)
{
	GTextBox	*pText = NULL;
	/*設定されている接点ﾃﾞｰﾀのｲﾝﾃﾞｯｸｽ取得*/
	WORD	wIdx = getGraphDataTop() + wIndex;
	/*変数種別表示*/
	pText = (GTextBox*)getBitAddrInfoCtrl(wIndex, CTRL_IDX_KIND);
	if (NULL != pText) {
		GTextBox_SetString(pText, getBitAddrKindNameFromList(wIdx));
	}
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawBitAddr(WORD wIndex)
{
	WORD		wIdx = 0;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox	*pText = NULL;
	/*設定されている接点ﾃﾞｰﾀのｲﾝﾃﾞｯｸｽ取得*/
	wIdx = getGraphDataTop() + wIndex;
	/*ｺﾝﾄﾛｰﾙ取得*/
	pText = (GTextBox*)getBitAddrInfoCtrl(wIndex, CTRL_IDX_ADDR);
	if (NULL != pText) {
		/*ｱﾄﾞﾚｽ表示文字編集	*/
		switch (getBitAddrKindFromList(wIdx)) {
		case ADDRKIND_TU:
		case ADDRKIND_CU:
		case ADDRKIND_CF:
			sprintf(szWork, DATATRACE_FORMAT_ADDRESS, getBitAddrNoFromList(wIdx));
			break;
		default:
			sprintf(szWork, DATATRACE_FORMAT_ADDRBIT, getBitAddrNoFromList(wIdx), getBitAddrBitPosFromList(wIdx));
			break;
		}
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

/*
 *	<summary>		:	半角ｽﾍﾟｰｽ(0x20)削除
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	EraseSpace(char *pszDst, char *pszSrc, short sMax)
{
	WORD	i, j;
	/*引数ﾁｪｯｸ*/
	if ((NULL != pszDst) && (NULL != pszSrc)) {
		for (i = 0, j = 0; i < sMax; i++) {
			if (NULL != pszSrc[i]) {
				if (0x20 != pszSrc[i]) {
					pszDst[j] = pszSrc[i];
					j++;
				}
			}
			else {
				break;
			}
		}
	}
}

/*
 *	<summary>		:	ｶｰｿﾙ位置時間取得
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	GetCurPosTimeString(GTCHAR *pszTime)
{
	/*引数ﾁｪｯｸ*/
	if (NULL != pszTime) {
		GetSetPosTimeString((long)(getGraphPointTop() + getCursorPos()), pszTime);
	}
}

/*
 *	<summary>		:	ｶｰｿﾙ位置時間取得
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	GetSetPosTimeString(long lPos, GTCHAR *pszTime)
{
	long		lVal = 0;
	char		szVal[DATATRACE_MAX_BUFF * 2] = {0};
#ifdef _UNICODE
	char		szRetVal[DATATRACE_MAX_BUFF * 2] = {0};
#endif	/*#ifdef _UNICODE*/
	/*引数ﾁｪｯｸ*/
	if (NULL != pszTime) {
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間取得*/
		lVal = GetSetPosTime(lPos);
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間を表示書式に変更*/
		sprintf(szVal, DATATRACE_FORMAT_SAMPTIME, (float)((float)lVal / (float)DATATRACE_SAMPTIME_PER));
#ifdef _UNICODE
		/*半角ｽﾍﾟｰｽ(0x20)削除	*/
		EraseSpace(szRetVal, szVal, sizeof(szVal));
		MultiByteToWideChar(0, 0, szRetVal, -1, pszTime, DATATRACE_MAX_BUFF);
#else	/*#ifdef _UNICODE*/
		/*半角ｽﾍﾟｰｽ(0x20)削除	*/
		EraseSpace(pszTime, szVal, sizeof(szVal));
#endif	/*#ifdef _UNICODE*/
	}
}

/*
 *	<summary>		:	ｶｰｿﾙ位置時間取得
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	GetSetPosTimeStringA(long lPos, char *pszTime)
{
	long		lVal = 0;
	char		szVal[DATATRACE_MAX_BUFF * 2] = {0};
	char		szRetVal[DATATRACE_MAX_BUFF * 2] = {0};
	/*引数ﾁｪｯｸ*/
	if (NULL != pszTime) {
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間取得*/
		lVal = GetSetPosTime(lPos);
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間を表示書式に変更*/
		sprintf(szVal, DATATRACE_FORMAT_SAMPTIME, (float)((float)lVal / (float)DATATRACE_SAMPTIME_PER));
		/*半角ｽﾍﾟｰｽ(0x20)削除	*/
		EraseSpace(pszTime, szVal, sizeof(szVal));
	}
}

/*
 *	<summary>		:	ｶｰｿﾙ位置時間取得
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
long	GetCurPosTimeVal(void)
{
	return(GetSetPosTime((long)(getGraphPointTop() + getCursorPos())));
}

/*
 *	<summary>		:	指定位置時間取得
 *
 *	<parameter>		:	long lPos	:指定位置ｲﾝﾃﾞｯｸｽ
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
long	GetSetPosTime(long lPos)
{
	long		lVal = 0;
	long		lRet = 0;
	/*ﾃﾞｨﾚｲ取得		*/
	if (SAMPKIND_FIXED == getSamplingKind()) {	/*固定間隔					*/
		lVal = (long)getSamplingInterval();		/*入力されたｻﾝﾌﾟﾘﾝｸﾞ時間	*/
	}
	else {										/*ｻｲｸﾙ毎					*/
		lVal = 1000;
	}
	/*lRet = lVal * (lPos - (long)getDataOffset());*/
	lRet = lVal * (lPos - (short)getDataOffset());

	return(lRet);
}

/*
 *	<summary>		:	時間からｶｰｿﾙ位置取得
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
WORD	GetCurPosByTime(void)
{
	WORD		wRet = 0;
	WORD		wSamp = 0;
	long		lVal = getCurPosTime();
	/*ﾃﾞｨﾚｲ取得		*/
	if (SAMPKIND_FIXED == getSamplingKind()) {	/*固定間隔					*/
		wSamp = getSamplingInterval();			/*入力されたｻﾝﾌﾟﾘﾝｸﾞ時間	*/
	}
	else {										/*ｻｲｸﾙ毎					*/
		wSamp = 1000;
	}
	/*ｶｰｿﾙ位置取得	*/
	wRet = (WORD)((WORD)lVal / wSamp) - getGraphPointTop() + (short)getDataOffset();
	/*ｶｰｿﾙ位置のﾃﾞｰﾀ有無ﾁｪｯｸ*/
	if (getBitDataCount() <= (getGraphPointTop() + wRet + 1)) {
		wRet = getBitDataCount() - getGraphPointTop() - 1;
	}

	return(wRet);
}

/*
 *	<summary>		:	ｶｰｿﾙ位置値表示
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawBitAddrValue(WORD wIndex)
{
	WORD		wIdx = 0,
				wVal = BIT_OFF;
	BYTE		*pbData = NULL;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	/*設定されている接点ﾃﾞｰﾀのｲﾝﾃﾞｯｸｽ取得*/
	wIdx = getGraphDataTop() + wIndex;
	/*ｺﾝﾄﾛｰﾙﾁｪｯｸ*/
	if (NULL != getBitAddrInfoCtrl(wIndex, CTRL_IDX_VALUE)) {
		/*ﾃﾞｰﾀﾊﾞｯﾌｧ取得*/
		pbData = getBitTraceData(wIdx);
		if (NULL != pbData) {
			/*指定ﾃﾞｰﾀの現在ｶｰｿﾙ位置の値取得*/
			wVal = (WORD)pbData[getGraphPointTop() + getCursorPos()];
		}
		/*接点値表示*/
		GStaticText_SetStringID(getBitAddrInfoCtrl(wIndex, CTRL_IDX_VALUE), getBitValueStrID(wVal));
	}
}

/*
 *	<summary>		:	ｻﾝﾌﾟﾘﾝｸﾞ時間取得
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	ｶｰｿﾙ更新ﾏｸﾛの時間更新処理より抜粋
 */
long	GetSamplingTime(WORD wIndex)
{
	long		lRet = 0;
	WORD		wGW6100 = 0;
	/*ﾃﾞｨﾚｲ取得	*/
	if (SAMPKIND_FIXED == getSamplingKind()) {	/*固定間隔					*/
		wGW6100 = getSamplingInterval();		/*入力されたｻﾝﾌﾟﾘﾝｸﾞ時間	*/
	}
	else {										/*ｻｲｸﾙ毎					*/
		wGW6100 = 1000;
	}
	/*ｻﾝﾌﾟﾘﾝｸﾞ時間取得*/
	switch (wIndex) {
	case SAMP_IDX_1:
		lRet = wGW6100*(getGraphPointTop()-(short)getDataOffset());							/*最初	*/
		break;
	case SAMP_IDX_2:
		lRet = wGW6100*((getGraphPointTop()+getGraphXPoint()/4)-(short)getDataOffset());		/*4分の1*/
		break;
	case SAMP_IDX_3:
		lRet = wGW6100*((getGraphPointTop()+getGraphXPoint()/2)-(short)getDataOffset());		/*真ん中*/
		break;
	case SAMP_IDX_4:
		lRet = wGW6100*((getGraphPointTop()+getGraphXPoint()*3/4)-(short)getDataOffset());		/*4分の3*/
		break;
	case SAMP_IDX_5:
		lRet = wGW6100*((getGraphPointTop()+getGraphXPoint()-1)-(short)getDataOffset());		/*最終	*/
		break;
	default:
		break;
	}
	return(lRet);
}

/*
 *	<summary>		:	指定場所のｻﾝﾌﾟﾘﾝｸﾞ時間文字列
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	GetSamplingTimeString(WORD wIndex, GTCHAR *pszTime)
{
	long		lVal = 0;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szVal[DATATRACE_MAX_BUFF * 2] = {0};
#ifdef _UNICODE
	char		szRetVal[DATATRACE_MAX_BUFF * 2] = {0};
#endif	/*#ifdef _UNICODE*/
	/*引数ﾁｪｯｸ*/
	if (NULL != pszTime) {
		if (SAMP_IDX_MAX > wIndex) {
			/*ｻﾝﾌﾟﾘﾝｸﾞ時間取得*/
			lVal = GetSamplingTime(wIndex);
			/*ｻﾝﾌﾟﾘﾝｸﾞ時間を表示書式に変更*/
			sprintf(szVal, DATATRACE_FORMAT_SAMPTIME, (float)((float)lVal / (float)DATATRACE_SAMPTIME_PER));
#ifdef _UNICODE
			/*半角ｽﾍﾟｰｽ(0x20)削除	*/
			EraseSpace(szRetVal, szVal, sizeof(szRetVal));
			MultiByteToWideChar(0, 0, szRetVal, -1, pszTime, DATATRACE_MAX_BUFF);
#else	/*#ifdef _UNICODE*/
			/*半角ｽﾍﾟｰｽ(0x20)削除	*/
			EraseSpace(pszTime, szVal, sizeof(szVal));
#endif	/*#ifdef _UNICODE*/
		}
	}
}

/*
 *	<summary>		:	ｻﾝﾌﾟﾘﾝｸﾞ時間表示
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	ｶｰｿﾙ更新ﾏｸﾛの時間更新処理より抜粋
 */
void DrawSamplingTime(void)
{
	WORD		i;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};

	for (i = 0; i < SAMP_IDX_UNIT; i++) {
		if (NULL != getSampInfoCtrl(i)) {
			/*ｻﾝﾌﾟﾘﾝｸﾞ時間取得*/
			GetSamplingTimeString(i, szTextBuf);
			/*ｻﾝﾌﾟﾘﾝｸﾞ時間表示*/
			GTextBox_SetString(getSampInfoCtrl(i), szTextBuf);
		}
	}
}

/*
 *	<summary>		:	ｶｰｿﾙ移動
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	MoveCursor(void)
{
	float		fXLen = 0, fXBase = 0, fXPoint = 0;
	float		fMove = 0;
	GRect		rectR = {0};
	/*ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄﾁｪｯｸ*/
	if (
		(NULL == getCursorCtrl(CUR_IDX_POLY)) ||
		(NULL == getCursorCtrl(CUR_IDX_LINE))
		) {
		return;
	}
	/*表示範囲ﾁｪｯｸ*/
	if (getCursorPos() >= getGraphXPoint()) {
		/*範囲外のため、最大にする	*/
		MoveREdgeCurPos();
	}
	/*基準のｸﾞﾗﾌｺﾝﾄﾛｰﾙのX座標取得				*/
	fXBase = (float)getGraphCtrlXmin();
	/*表示点数より、ｸﾞﾗﾌﾎﾟｲﾝﾄ間の大きさを取得	*/
	fXLen =  (float)getGraphCtrlXLen() / (float)((float)getGraphXPoint() - 1);
	/*移動先ｶｰｿﾙ位置より、移動先のX座標取得		*/
	fXPoint = (float)fXBase + (fXLen * (float)getCursorPos());
	/*まず直線の外周矩形を求める	*/
	GSLine_GetBounds(getCursorCtrl(CUR_IDX_LINE), &rectR);
	/*今の直線の位置からの移動量取得*/
	if (fXPoint < (float)rectR.nXmin) {
		fMove = (float)rectR.nXmin - fXPoint;
		fMove = fMove * (-1);
	}
	else {
		fMove = fXPoint - (float)rectR.nXmin;
	}
	/*X座標を移動量で算出*/
	rectR.nXmin += (short)fMove;
	rectR.nXmax += (short)fMove;
	/*直線の外周矩形を設定		*/
	GSLine_SetBounds(getCursorCtrl(CUR_IDX_LINE), &rectR);
	/*多角形の外周矩形を求める	*/
	GSPoly_GetBounds(getCursorCtrl(CUR_IDX_POLY), &rectR);
	/*X座標を移動量で算出*/
	rectR.nXmin += (short)fMove;
	rectR.nXmax += (short)fMove;
	/*多角形の外周矩形を設定	*/
	GSPoly_SetBounds(getCursorCtrl(CUR_IDX_POLY), &rectR);
	/*ｶｰｿﾙ位置時間表示*/
	if (NULL != getCursorTimeCtrl()) {
		GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
		/*ｶｰｿﾙ位置時間文字列取得	*/
		GetCurPosTimeString(szTextBuf);
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間表示*/
		GTextBox_SetString(getCursorTimeCtrl(), szTextBuf);
	}
}

/*
 *	<summary>		:	ﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ描画ﾒｲﾝ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ描画ﾒｲﾝ
 */
void DrawChannelDataTrace(WORD wDrawFlg)
{
	WORD		i;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	/****************************************/
	/*描画ｽｲｯﾁをﾁｪｯｸしながら描画していく	*/
	/****************************************/
	/*描画実施*/
	for (i = 0; i < getChannelGraphCount(); i++) {
		/*描画ﾁｪｯｸ*/
		if (i >= getChannelAddrCount()) {
			break;
		}
		/*ｱﾄﾞﾚｽ情報表示	*/
		DrawChannelAddrInfo(i, wDrawFlg);
	}
	/*ｶｰｿﾙ位置時間表示*/
	if (NULL != getCursorTimeCtrl()) {
		/*ｶｰｿﾙ位置時間文字列取得	*/
		GetCurPosTimeString(szTextBuf);
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間表示*/
		GTextBox_SetString(getCursorTimeCtrl(), szTextBuf);
	}
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawChannelAddrInfo(WORD wIndex, WORD wDrawFlg)
{
	/****************************************/
	/*描画ｽｲｯﾁをﾁｪｯｸしながら描画していく	*/
	/****************************************/
	/*変数種別表示*/
	if (IsKindDraw(wDrawFlg)) {
		DrawChannelAddrKind(wIndex);
	}
	/*ｱﾄﾞﾚｽ表示*/
	if (IsAddrDraw(wDrawFlg)) {
		DrawChannelAddr(wIndex);
	}
	/*ﾁｬﾈﾙ値表示*/
	if (IsValueDraw(wDrawFlg)) {
		/*ﾁｬﾈﾙ値表示*/
		DrawChannelAddrValue(wIndex);
	}
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawChannelAddrKind(WORD wIndex)
{
	GTextBox	*pText = NULL;
	/*変数種別表示*/
	pText = (GTextBox*)getChannelAddrInfoCtrl(wIndex, CTRL_IDX_KIND);
	if (NULL != pText) {
		GTextBox_SetString(pText, getChannelAddrKindNameFromList(wIndex));
	}
}

/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawChannelAddr(WORD wIndex)
{
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox	*pText = NULL;
	/*ｺﾝﾄﾛｰﾙ取得*/
	pText = (GTextBox*)getChannelAddrInfoCtrl(wIndex, CTRL_IDX_ADDR);
	if (NULL != pText) {
		/*ｱﾄﾞﾚｽ表示文字編集	*/
		sprintf(szWork, DATATRACE_FORMAT_ADDRESS, getChannelAddrNoFromList(wIndex));
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}


/*
 *	<summary>		:	ｶｰｿﾙ位置値表示
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawChannelAddrValue(WORD wIndex)
{
	/*ｺﾝﾄﾛｰﾙﾁｪｯｸ*/
	if (NULL != getChannelAddrInfoCtrl(wIndex, CTRL_IDX_VALUE)) {
		/*WORD単位によるデータ取得*/
		if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
			DrawChannelAddrWORDValue(wIndex);
		}
		else {
			DrawChannelAddrDWORDValue(wIndex);
		}
	}
}

/*
	*	<summary>		:	ｶｰｿﾙ位置値表示(1WORD用)
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawChannelAddrWORDValue(WORD wIndex)
{
	WORD		wVal = 0;
	WORD		*pwData = NULL;
	char		szVal[DATATRACE_MAX_BUFF] = {0};
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	/*引数ﾁｪkｯｸ*/
	if (wIndex >= CHANNEL_ADDR_COUNT_MAX) {
		return;
	}
	/*ﾃﾞｰﾀﾊﾞｯﾌｧ取得*/
	pwData = getChannelTraceData(wIndex);
	if (NULL != pwData) {
		/*指定ﾃﾞｰﾀの現在ｶｰｿﾙ位置の値取得*/
		wVal = pwData[getGraphPointTop() + getCursorPos()];
	}
	/*選択されている書式に設定*/
	GetChannelValString(wVal, szVal);
#ifdef _UNICODE
	MultiByteToWideChar(0, 0, szVal, -1, szTextBuf, (sizeof(szTextBuf)/sizeof(szTextBuf[0])));
#else	/*#ifdef _UNICODE*/
	strcpy(szTextBuf, szVal);
#endif	/*#ifdef _UNICODE*/
	/*値表示*/
	GTextBox_SetString(getChannelAddrInfoCtrl(wIndex, CTRL_IDX_VALUE), szTextBuf);
}

/*
 *	<summary>		:	ｶｰｿﾙ位置値表示(2WORD用)
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void DrawChannelAddrDWORDValue(WORD wIndex)
{
	DWORD		dwVal = 0;
	WORD		*pwData = NULL, *pwDataH = NULL;
	char		szVal[DATATRACE_MAX_BUFF] = {0};
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	/*引数ﾁｪkｯｸ*/
	if (wIndex >= (CHANNEL_ADDR_COUNT_MAX / 2)) {
		return;
	}
	/*ﾃﾞｰﾀﾊﾞｯﾌｧ取得*/
	/*機種ﾁｪｯｸ*/
	if (PLC_MODEL_CJ2 == getHostModel()) {			/*CJ2*/
		pwDataH = getChannelTraceData(wIndex * 2);
		pwData = getChannelTraceData((wIndex * 2) + 1);
	}
	else {											/*CJ2以外*/
		pwData = getChannelTraceData(wIndex * 2);
		pwDataH = getChannelTraceData((wIndex * 2) + 1);
	}
	if ((NULL != pwData) && (NULL != pwDataH)) {
		/*指定ﾃﾞｰﾀの現在ｶｰｿﾙ位置の値取得*/
//		dwVal = (DWORD)((pwDataH[getGraphPointTop() + getCursorPos()]) << 16) | (DWORD)(pwData[getGraphPointTop() + getCursorPos()]);
		WORD	wHigh = pwDataH[getGraphPointTop() + getCursorPos()];
		WORD	wLow = pwData[getGraphPointTop() + getCursorPos()];
		dwVal = (DWORD)((wHigh << 16) | wLow);
	}
	/*選択されている書式に設定*/
	GetChannelValString(dwVal, szVal);
#ifdef _UNICODE
	MultiByteToWideChar(0, 0, szVal, -1, szTextBuf, (sizeof(szTextBuf)/sizeof(szTextBuf[0])));
#else	/*#ifdef _UNICODE*/
	strcpy(szTextBuf, szVal);
#endif	/*#ifdef _UNICODE*/
	/*値表示*/
	GTextBox_SetString(getChannelAddrInfoCtrl(wIndex, CTRL_IDX_VALUE), szTextBuf);
}

/*
 *	<summary>		:	ｸﾞﾗﾌ表示範囲最大・最小値表示
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	DrawChannelScaleMaxMin(void* pMaxCtrl, void* pMinCtrl)
{
	/*最大値*/
	if (NULL != pMaxCtrl) {
		DrawChannelScaleVal(pMaxCtrl, getGraphYMaxScale());
	}
	/*最小値*/
	if (NULL != pMinCtrl) {
		DrawChannelScaleVal(pMinCtrl, getGraphYMinScale());
	}
}

/*
 *	<summary>		:	ｸﾞﾗﾌ表示範囲最大・最小値表示
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	DrawChannelScaleVal(void* pCtrl, DWORD dwVal)
{
	char		szVal[DATATRACE_MAX_BUFF * 2 + 1] = {0};
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	/*引数ﾁｪｯｸ*/
	if (NULL != pCtrl) {
		/*選択されている書式に設定*/
		GetChannelScaleValString(dwVal, szVal);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szVal, -1, szTextBuf, (sizeof(szTextBuf)/sizeof(szTextBuf[0])));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szVal);
#endif	/*#ifdef _UNICODE*/
		/*値表示*/
		GTextBox_SetString(pCtrl, szTextBuf);
	}
}

/*
 *	<summary>		:	ｸﾞﾗﾌ表示範囲最大・最小値表示
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	GetChannelValString(DWORD dwVal, char *pszVal)
{
	/*引数ﾁｪｯｸ*/
	if (NULL != pszVal) {
		/*書式文字列取得*/
		char	*pszFormat = getChannelFormatString(getChannelAddrUnit(), getChannelFormat());
		/*選択されている書式に設定*/
		if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
			switch (getChannelFormat()) {
			case CHLADDR_FORMAT_REAL:	/*符号付10進数	*/
				sprintf(pszVal, pszFormat, (short)dwVal);
				break;
			case CHLADDR_FORMAT_BIN:	/*BIN			*/
				ConvWORD2BinString((WORD)dwVal, pszVal);
				break;
			case CHLADDR_FORMAT_DEC:	/*10進数		*/
			case CHLADDR_FORMAT_HEX:	/*HEX			*/
			default:
				sprintf(pszVal, pszFormat, (WORD)dwVal);
				break;
			}
		}
		else {											/*2WORD*/
			switch (getChannelFormat()) {
			case CHLADDR_FORMAT_REAL:	/*符号付10進数	*/
				sprintf(pszVal, pszFormat, (long)dwVal);
				break;
			case CHLADDR_FORMAT_BIN:	/*BIN			*/
				ConvDWORD2BinString(dwVal, pszVal);
				break;
			case CHLADDR_FORMAT_DEC:	/*10進数		*/
			case CHLADDR_FORMAT_HEX:	/*HEX			*/
			default:
				sprintf(pszVal, pszFormat, dwVal);
				break;
			}
		}
	}
}

/*
 *	<summary>		:	数値→2進数文字列変換(WORD(2Byte数値)用)
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	ConvWORD2BinString(WORD wSrc, char *pszStr)
{
	WORD		wData = 0, wBit = 0;
	int			i = 0, j = 0;
	wData = wSrc;
	for (i = 0, j = 0, wBit = 0x8000; wBit != 0; i++, wBit >>= 1) {
		pszStr[i] = '0' + ((wData & wBit)? 1:0);
		j++;
		if ((j % 4) == 0 && j != 16) {	/*4桁ごとに空白*/
			pszStr[++i] = ' ';
		}
	}
	pszStr[i] = NULL;	/*最後にNULL*/
}

/*
 *	<summary>		:	数値→2進数文字列変換(DWORD(4Byte数値)用)
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	ConvDWORD2BinString(DWORD dwSrc, char *pszStr)
{
	int				i = 0, j = 0;
	unsigned long	ulData = 0, ulBit = 0;
	ulData = (unsigned long)dwSrc;
	for (i = 0, j = 0, ulBit = 0x80000000; ulBit != 0; i++, ulBit >>= 1) {
		pszStr[i] = '0'+ ((ulData & ulBit)? 1:0);
		j++;
		if ((j % 4) == 0 && j != 32)	/*4桁ごとに空白*/
			pszStr[++i] = ' ';
	}
	pszStr[i] = NULL;	/*最後にNULL*/
}

/*
 *	<summary>		:	ｸﾞﾗﾌ表示範囲最大・最小値表示
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 * 	<description>	:	
 */
void	GetChannelScaleValString(DWORD dwVal, char *pszVal)
{
	/*引数ﾁｪｯｸ*/
	if (NULL != pszVal) {
		/*書式文字列取得*/
		char	*pszFormat = getChannelFormatString(getChannelAddrUnit(), getChannelFormat());
		/*選択されている書式に設定*/
		if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
			switch (getChannelFormat()) {
			case CHLADDR_FORMAT_REAL:	/*符号付10進数	*/
				sprintf(pszVal, pszFormat, (short)dwVal);
				break;
			case CHLADDR_FORMAT_BIN:	/*BIN			*/
			case CHLADDR_FORMAT_DEC:	/*10進数		*/
			case CHLADDR_FORMAT_HEX:	/*HEX			*/
			default:
				sprintf(pszVal, pszFormat, (WORD)dwVal);
				break;
			}
		}
		else {											/*2WORD*/
			switch (getChannelFormat()) {
			case CHLADDR_FORMAT_REAL:	/*符号付10進数	*/
				sprintf(pszVal, pszFormat, (long)dwVal);
				break;
			case CHLADDR_FORMAT_BIN:	/*BIN			*/
			case CHLADDR_FORMAT_DEC:	/*10進数		*/
			case CHLADDR_FORMAT_HEX:	/*HEX			*/
			default:
				sprintf(pszVal, pszFormat, dwVal);
				break;
			}
		}
	}
}

