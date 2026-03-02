#include <stdlib.h>
#include <string.h>
#include "GPLC_DATATRACE_XGA_GUIStateScreen.h"
#include "gwin.h"
#include "gbasiccontrol.h"
#include "gbutton.h"
#include "glabel.h"
#include "glist.h"
#include "gpicture.h"
#include "gtextbox.h"
//#include "gtextboxex.h"
//#include "gcheckbox.h"
//#include "gradiobutton.h"
//#include "gprogressbar.h"
//#include "gscrollbarex.h"
//#include "ggrid.h"
#include "gstatictext.h"
//#include "gnumbmp.h"
#include "gsline.h"
#include "gslines.h"
#include "gsarc.h"
#include "gsrect.h"
#include "gsrrect.h"
#include "gsoval.h"
#include "gspoly.h"
#include "gspie.h"
#include "gwindow.h"
#include "gevent.h"
#include "GResource.h"
#include "gcachetext.h"
#include "GScript.h"
#include "GDBObject.h"

#define GUISTATE_USE 1

#if		(GUISTATE_USE != 0)
#include "GUIState/DTCtrl/DataTraceCtrlMain.h"
#include "GUIState/DTCtrl/DataTraceCtrlMain_def.h"
#include "GUIState/Protocol/ProtocolMain.h"
#include "GUIState/Protocol/ProtocolMain_def.h"
#endif/*(GUISTATE_USE != 0)*/

#include "CommonDataTrace.h"
#include "DevMonCommon.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "GPLC_DATATRACE_XGA_GUIStateScreen.prc"

/****************************************************************************/
/*	新規追加分	>>>															*/
/****************************************************************************/
static	long			glSaveScreenNo		= GPanel00000_ScrNo;
static	unsigned long	gulSaveConfirmEvent	= RDEvent_Init;
static	short			gnSaveConfirmMode	= RDMode_Init;
static	BOOL			gbFirstStartFlg		= TRUE;

/*ﾀｲﾌﾟ別表示区分ﾃｰﾌﾞﾙ*/
NUMINPUT_TYPE_TABLE			gstNumInputTable[] =
{
	{INPUTTYPE_WORD,	5,	"%d"	},
	{INPUTTYPE_SHORT,	5,	"%d"	},
	{INPUTTYPE_REAL,	10,	"%10.3f"},
	{INPUTTYPE_CUR,		8,	"%8.2f"	},
	{INPUTTYPE_ADDR,	5,	"%05d"	},
	{INPUTTYPE_BIT,		2,	"%02d"	},
};

WORD			gwNumInputType	= INPUTTYPE_WORD;
float			gfNumInputMax	= 0;
float			gfNumInputMin	= 0;
float			gfNumInputVal	= 0;
GTCHAR			ggtNumInput[DATATRACE_MAX_BUFF]	= {0};

BOOL			gbInitialize										= FALSE;
void			*gpCtrlPanel										= NULL;

/*ﾄﾚｰｽ制御ﾎﾞﾀﾝ*/
GButton			*gpCtrlBtn[CTRL_BTN_MAX]							= {0};
/*ﾄﾚｰｽ状態表示*/
GStaticText		*gpCtrlStatic										= NULL;
/*接点ﾃﾞｰﾀﾄﾚｰｽ*/
void			*gpConfigReadCtrl[CONFIGREAD_CTRL_MAX]				= {0};
void			*gpConfigReadVisCtrl[SAMP_IDX_MAX]					= {0};
/*ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ*/
void			*gpConfigReadChlCtrl[CONFIGREAD_CHLCTRL_MAX]		= {0};
void			*gpConfigReadChlVisCtrl[SAMP_IDX_MAX]				= {0};

BOOL			gbMoveMode					= FALSE;
void			*gpMoveObject				= NULL;

void			*gpMoveCtrlObject			= NULL;
GRect			grectMove					= {0};

WORD			gwIndicateMsgID				= 0xFFFF;
GTCHAR			*gpgtIndicateMsg			= NULL;
WORD			gwIndicateImageID			= 0;

void			*gpTxtConfigHostNameCtrl	= NULL;

BOOL			gbChangeGraphDraw			= FALSE;

/**************************************************/
/***	遷移前画面保存・取得					***/
/**************************************************/
long	getSaveScreenNo(void)			{return(glSaveScreenNo);	};
void	setSaveScreenNo(long lScrNo)	{glSaveScreenNo = lScrNo;	};

BOOL	getFirstStartFlg(void)			{return(gbFirstStartFlg);	};
void	setFirstStartFlg(BOOL bVal)		{gbFirstStartFlg = bVal;	};

long	chgScreenNo(long lScrNo)
{
	long	lChgScr = lScrNo;
	/*戻り先画面と設定点数をﾁｪｯｸ*/
	if (GPanel00000_ScrNo == lScrNo) {		/*戻り先が接点ｱﾄﾞﾚｽ*/
		/*設定ｱﾄﾞﾚｽ数ﾁｪｯｸ*/
		if ((0 >= getBitAddrCount()) && (0 < getChannelAddrCount())) {
			lChgScr = GPanel00005_ScrNo;	/*接点ｱﾄﾞﾚｽ設定がないので戻り先をﾁｬﾈﾙに設定*/
		}
	}
	else {									/*戻り先がﾁｬﾈﾙｱﾄﾞﾚｽ*/
		/*設定ｱﾄﾞﾚｽ数ﾁｪｯｸ*/
		if ((0 >= getChannelAddrCount()) && (0 < getBitAddrCount())) {
			lChgScr = GPanel00000_ScrNo;	/*ﾁｬﾈﾙｱﾄﾞﾚｽ設定がないので戻り先を接点に設定*/
		}
	}
	return(lChgScr);
}

unsigned long	getConfirmEvent(void)					{return(gulSaveConfirmEvent);	};
void			setConfirmEvent(unsigned long ulEvent)	{gulSaveConfirmEvent = ulEvent;	};

short	getConfirmMode(void)			{return(gnSaveConfirmMode);	};
void	setConfirmMode(short nMode)		{gnSaveConfirmMode = nMode;	};

/******************************************/
/***	状態遷移用						***/
/******************************************/
/*状態遷移状態取得			*/
WORD			GetDTCtrlNowStatus(void)	{return((GetDTCtrlHandle())->nowSt);	};
/*状態遷移ｲﾍﾞﾝﾄ発行用		*/
GEventMessage	CreateStateEventMsg(unsigned long ulMessage, short nTaskID, void *pvTarget, long lLParam, long lUParam)
{
	GEventMessage gemMsg={0};

	gemMsg.ulMessage      = ulMessage;
	gemMsg.nLogicalTaskID = nTaskID;
	gemMsg.pvTarget       = pvTarget;
	gemMsg.lLParam        = lLParam;
	gemMsg.lUParam        = lUParam;

	return gemMsg;
}

/**************************************************/
/***	数値入力用								***/
/**************************************************/
WORD	getNumInputType(void)			{return(gwNumInputType);	};
void	setNumInputType(WORD wVal)		{gwNumInputType = wVal;		};
float	getNumInputMax(void)			{return(gfNumInputMax);		};
void	setNumInputMax(float fVal)		{gfNumInputMax = fVal;		};
float	getNumInputMin(void)			{return(gfNumInputMin);		};
void	setNumInputMin(float fVal)		{gfNumInputMin = fVal;		};
float	getNumInputVal(void)			{return(gfNumInputVal);		};
void	setNumInputVal(float fVal)		{gfNumInputVal = fVal;		};
GTCHAR*	getNumInputStr(void)			{return(ggtNumInput);		};
void	setNumInputStr(GTCHAR *pgszVal)
{
	memset(ggtNumInput, NULL, (sizeof(GTCHAR) * DATATRACE_MAX_BUFF));
	_gtsncpy(ggtNumInput, pgszVal, (DATATRACE_MAX_BUFF - 1));
};

WORD	getNumInputKind(WORD wIndex)				{return(gstNumInputTable[wIndex].wKind);	};
WORD	getNumInputDigit(WORD wType)				{return(gstNumInputTable[wType].wDigit);	};
void	setNumInputDigit(WORD wType, WORD wDigit)	{gstNumInputTable[wType].wDigit = wDigit;	};
char*	getNumInputFormat(WORD wType)				{return(gstNumInputTable[wType].szFormat);	};

/*ﾃﾝｷｰ表示*/
short	Tenkey(WORD wType, float fNowVal, float fMaxVal, float fMinVal)
{
	short	sRet = RET_CANCEL;
	/*ﾀｲﾌﾟ設定*/
	setNumInputType(wType);
	/*現在値保存*/
	setNumInputVal(fNowVal);
	/*最小値設定*/
	setNumInputMin(fMinVal);
	/*最大値設定*/
	setNumInputMax(fMaxVal);
	/*数値入力画面表示*/
	sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWNumInput_ScrNo);
	/*入力値異常の場合、異常ﾒｯｾｰｼﾞ表示*/
	if ((RET_MAXSCALE_ERROR == sRet) || (RET_MINSCALE_ERROR == sRet)) {
		WORD		wMsgID = 0;
		float		fScale = 0,
					fInput = 0;
		GTCHAR		gtTextBuf[DATATRACE_MAX_BUFF] = {0};
		char		szScale[DATATRACE_MAX_BUFF] = {0},
					szInput[DATATRACE_MAX_BUFF] = {0},
					szFormat[DATATRACE_MAX_BUFF] = {0},
					szMessage[DATATRACE_MAX_BUFF] = {0};
		/*入力値取得*/
//		fInput = getNumInputVal();
#ifdef _UNICODE
		WideCharToMultiByte(0, 0, getNumInputStr(), -1, szInput, sizeof(szInput), NULL, NULL);
#else	/*#ifdef _UNICODE*/
		strcpy(szInput, getNumInputStr());
#endif	/*#ifdef _UNICODE*/
		/*表示するﾒｯｾｰｼﾞID、ｽｹｰﾙ取得*/
		if (RET_MAXSCALE_ERROR == sRet) {	/*上限値ｴﾗｰ*/
			wMsgID = ID_STRING00143;
			fScale = getNumInputMax();
		}
		else {								/*下限値ｴﾗｰ*/
			wMsgID = ID_STRING00144;
			fScale = getNumInputMin();
		}
		/*表示文字列ﾌｫｰﾏｯﾄ取得*/
#ifdef _UNICODE
		WideCharToMultiByte(0, 0, GRCLoadString(wMsgID), -1, szFormat, sizeof(szFormat), NULL, NULL);
#else	/*#ifdef _UNICODE*/
		strcpy(szFormat, GRCLoadString(wMsgID));
#endif	/*#ifdef _UNICODE*/
		/*ﾀｲﾌﾟ別に表示データ編集*/
		switch (wType) {
		case INPUTTYPE_WORD:		/*10進数	*/
		case INPUTTYPE_ADDR:		/*ｱﾄﾞﾚｽ		*/
		case INPUTTYPE_BIT:			/*ﾋﾞｯﾄ位置	*/
			{
				sprintf(szScale, getNumInputFormat(wType), (WORD)fScale);
//				sprintf(szInput, getNumInputFormat(wType), (WORD)fInput);
			}
			break;
		case INPUTTYPE_REAL:		/*実数		*/
		case INPUTTYPE_CUR:			/*ｻﾝﾌﾟﾘﾝｸﾞ時間専用	*/
			{
				char	szTemp[DATATRACE_MAX_BUFF] = {0};
				sprintf(szTemp, getNumInputFormat(wType), fScale);
				EraseSpace(szScale, szTemp, sizeof(szTemp));
//				sprintf(szTemp, getNumInputFormat(wType), fInput);
//				EraseSpace(szInput, szTemp, sizeof(szTemp));
			}
			break;
		case INPUTTYPE_SHORT:		/*符号付き10進数*/
		default:
			{
				sprintf(szScale, getNumInputFormat(wType), (short)fScale);
//				sprintf(szInput, getNumInputFormat(wType), (short)fInput);
			}
			break;
		}
		/*表示文字列編集*/
		sprintf(szMessage, szFormat, szInput, szScale);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szMessage, -1, gtTextBuf, sizeof(gtTextBuf)/sizeof(gtTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(gtTextBuf, szMessage);
#endif	/*#ifdef _UNICODE*/
		MessageBoxByStr(MB_OK, gtTextBuf);
	}
	return(sRet);
}

/*ﾃﾝｷｰ表示*/
short	TenkeyHEX(WORD wType, float fNowVal, float fMaxVal, float fMinVal)
{
	short	sRet = RET_CANCEL;
	/*ﾀｲﾌﾟ設定*/
	setNumInputType(wType);
	/*現在値保存*/
	setNumInputVal(fNowVal);
	/*最小値設定*/
	setNumInputMin(fMinVal);
	/*最大値設定*/
	setNumInputMax(fMaxVal);
	/*数値入力画面表示*/
	sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWNumHexInput_ScrNo);
	/*入力値異常の場合、異常ﾒｯｾｰｼﾞ表示*/
	if ((RET_MAXSCALE_ERROR == sRet) || (RET_MINSCALE_ERROR == sRet)) {
		WORD		wMsgID = 0;
		float		fScale = 0,
					fInput = 0;
		GTCHAR		gtTextBuf[DATATRACE_MAX_BUFF] = {0};
		char		szScale[DATATRACE_MAX_BUFF] = {0},
					szInput[DATATRACE_MAX_BUFF] = {0},
					szFormat[DATATRACE_MAX_BUFF] = {0},
					szMessage[DATATRACE_MAX_BUFF] = {0};
		/*入力値取得*/
//		fInput = getNumInputVal();
#ifdef _UNICODE
		WideCharToMultiByte(0, 0, getNumInputStr(), -1, szInput, sizeof(szInput), NULL, NULL);
#else	/*#ifdef _UNICODE*/
		strcpy(szInput, getNumInputStr());
#endif	/*#ifdef _UNICODE*/
		/*表示するﾒｯｾｰｼﾞID、ｽｹｰﾙ取得*/
		if (RET_MAXSCALE_ERROR == sRet) {	/*上限値ｴﾗｰ*/
			wMsgID = ID_STRING00143;
			fScale = getNumInputMax();
		}
		else {								/*下限値ｴﾗｰ*/
			wMsgID = ID_STRING00144;
			fScale = getNumInputMin();
		}
		/*表示文字列ﾌｫｰﾏｯﾄ取得*/
#ifdef _UNICODE
		WideCharToMultiByte(0, 0, GRCLoadString(wMsgID), -1, szFormat, sizeof(szFormat), NULL, NULL);
#else	/*#ifdef _UNICODE*/
		strcpy(szFormat, GRCLoadString(wMsgID));
#endif	/*#ifdef _UNICODE*/
		/*ﾀｲﾌﾟ別に表示データ編集*/
		switch (wType) {
		case INPUTTYPE_WORD:		/*10進数	*/
		case INPUTTYPE_ADDR:		/*ｱﾄﾞﾚｽ		*/
		case INPUTTYPE_BIT:			/*ﾋﾞｯﾄ位置	*/
			{
				sprintf(szScale, getNumInputFormat(wType), (WORD)fScale);
//				sprintf(szInput, getNumInputFormat(wType), (WORD)fInput);
			}
			break;
		case INPUTTYPE_REAL:		/*実数		*/
		case INPUTTYPE_CUR:			/*ｻﾝﾌﾟﾘﾝｸﾞ時間専用	*/
			{
				char	szTemp[DATATRACE_MAX_BUFF] = {0};
				sprintf(szTemp, getNumInputFormat(wType), fScale);
				EraseSpace(szScale, szTemp, sizeof(szTemp));
//				sprintf(szTemp, getNumInputFormat(wType), fInput);
//				EraseSpace(szInput, szTemp, sizeof(szTemp));
			}
			break;
		case INPUTTYPE_SHORT:		/*符号付き10進数*/
		default:
			{
				sprintf(szScale, getNumInputFormat(wType), (short)fScale);
//				sprintf(szInput, getNumInputFormat(wType), (short)fInput);
			}
			break;
		}
		/*表示文字列編集*/
		sprintf(szMessage, szFormat, szInput, szScale);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szMessage, -1, gtTextBuf, sizeof(gtTextBuf)/sizeof(gtTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(gtTextBuf, szMessage);
#endif	/*#ifdef _UNICODE*/
		MessageBoxByStr(MB_OK, gtTextBuf);
	}
	return(sRet);
}

/**************************************************/
/***	状態遷移のｲﾍﾞﾝﾄﾊﾝﾄﾞﾗでの画面制御用		***/
/**************************************************/
BOOL	getInitializeFlg(void)					{return(gbInitialize);				};
void	setInitializeFlg(BOOL bVal)				{gbInitialize = bVal;				};
void*	getCtrlPanel(void)						{return(gpCtrlPanel);				};
void	setCtrlPanel(void* pVal)				{gpCtrlPanel = pVal;				};
/*ﾄﾚｰｽ制御ﾎﾞﾀﾝ*/
void*	getCtrlBtn(WORD wIndex)					{return(gpCtrlBtn[wIndex]);			};
void	setCtrlBtn(void* pVal, WORD wIndex)		{gpCtrlBtn[wIndex] = (GButton*)pVal;};
/*ﾄﾚｰｽ状態表示*/
void*	getCtrlStatic(void)						{return(gpCtrlStatic);				};
void	setCtrlStatic(void* pVal)				{gpCtrlStatic = (GStaticText*)pVal;	};
/*接点ﾃﾞｰﾀﾄﾚｰｽ*/
void*	getConfigReadCtrl(WORD wIndex)						{return(gpConfigReadCtrl[wIndex]);		};
void	setConfigReadCtrl(void* pVal, WORD wIndex)			{gpConfigReadCtrl[wIndex] = pVal;		};
void*	getConfigReadVisCtrl(WORD wIndex)					{return(gpConfigReadVisCtrl[wIndex]);	};
void	setConfigReadVisCtrl(void* pVal, WORD wIndex)		{gpConfigReadVisCtrl[wIndex] = pVal;	};
/*ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ*/
void*	getConfigReadChlCtrl(WORD wIndex)					{return(gpConfigReadChlCtrl[wIndex]);		};
void	setConfigReadChlCtrl(void* pVal, WORD wIndex)		{gpConfigReadChlCtrl[wIndex] = pVal;		};
void*	getConfigReadChlVisCtrl(WORD wIndex)				{return(gpConfigReadChlVisCtrl[wIndex]);	};
void	setConfigReadChlVisCtrl(void* pVal, WORD wIndex)	{gpConfigReadChlVisCtrl[wIndex] = pVal;	};

/**************************************************/
/***	ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動制御用					***/
/**************************************************/
BOOL	getMoveMode(void)				{return(gbMoveMode);		};
void	setMoveMode(BOOL bVal)			{gbMoveMode = bVal;			};
void*	getMovePopupObject(void)		{return(gpMoveObject);		};
void	setMovePopupObject(void *pVal)	{gpMoveObject = pVal;		};
/*ﾎﾟｯﾌﾟｱｯﾌﾟ移動*/
void	MovePopup(long lX, long lY)
{
	GWindow			*pWin = NULL;
	GBaseWindow		*pParent = NULL;
	GRect			rectR = {0}, rectP = {0};
	USHORT			usLen = 0;
	/*対象ﾁｪｯｸ*/
	if (NULL != getMovePopupObject()) {
		/*Windowｵﾌﾞｼﾞｪｸﾄ取得*/
		pWin = (GWindow*)GWindow_GetParent(getMovePopupObject());
		if (NULL != pWin) {
			/*ﾍﾞｰｽ画面ｵﾌﾞｼﾞｪｸﾄ取得*/
			pParent = GWindow_GetParent(pWin);
			if (NULL != pParent) {
				/*ﾍﾞｰｽ画面の座標取得	*/
				GBaseWindow_GetBounds(pParent, &rectP);
				/*移動対象のｵﾌﾞｼﾞｪｸﾄの座標取得	*/
				GWindow_GetBounds(pWin, &rectR);
				/*移動先X座標取得	*/
				if (rectR.nXmin < lX) {
					usLen = lX - rectR.nXmin;
					rectR.nXmin = lX;
					rectR.nXmax += usLen;
				}
				else {
					usLen = rectR.nXmin - lX;
					rectR.nXmin = lX;
					rectR.nXmax -= usLen;
				}
				/*移動先Y座標取得		*/
				if (rectR.nYmin < lY) {
					usLen = lY - rectR.nYmin;
					rectR.nYmin = lY;
					rectR.nYmax += usLen;
				}
				else {
					usLen = rectR.nYmin - lY;
					rectR.nYmin = lY;
					rectR.nYmax -= usLen;
				}
				/*表示範囲内ﾁｪｯｸ*/
				if (rectP.nXmax < rectR.nXmax) {
					usLen = rectR.nXmax - rectP.nXmax;
					rectR.nXmin -= usLen;
					rectR.nXmax = rectP.nXmax;
				}
				if (rectP.nYmax < rectR.nYmax) {
					usLen = rectR.nYmax - rectP.nYmax;
					rectR.nYmin -= usLen;
					rectR.nYmax = rectP.nYmax;
				}
				/*移動			*/
				GWindow_SetBounds(pWin, &rectR);
				/*再描画に登録	*/
				GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);
			}
		}
	}
}
/*ﾎﾟｯﾌﾟｱｯﾌﾟｾﾝﾀﾘﾝｸﾞ*/
void	CenteringWindow(void)
{
	GWindow			*pWin = NULL;
	GBaseWindow		*pParent = NULL;
	GRect			rectWin = {0}, rectParent = {0};
	short			sWLen = 0, sPLen = 0, sLen = 0;
	short			sXPos = 0, sYPos = 0;
	/*対象ﾁｪｯｸ*/
	if (NULL != getMovePopupObject()) {
		/*Windowｵﾌﾞｼﾞｪｸﾄ取得*/
		pWin = (GWindow*)GWindow_GetParent(getMovePopupObject());
		if (NULL != pWin) {
			/*ﾍﾞｰｽ画面ｵﾌﾞｼﾞｪｸﾄ取得*/
			pParent = GWindow_GetParent(pWin);
			if (NULL != pParent) {
				/*ﾍﾞｰｽ画面の座標取得*/
				GBaseWindow_GetBounds(pParent, &rectParent);
				/*自身の座標取得*/
				GWindow_GetBounds(pWin, &rectWin);
				/*ﾍﾞｰｽ画面の幅取得*/
				sPLen = rectParent.nXmax - rectParent.nXmin;
				/*自身の幅取得*/
				sWLen = rectWin.nXmax - rectWin.nXmin;
				/*幅ﾁｪｯｸ*/
				if (sPLen > sWLen) {
					/*X座標取得*/
					sXPos = (sPLen - sWLen) / 2;
					/*移動量取得*/
					sLen = (rectWin.nXmin - sXPos) * -1;
					/*移動先座標設定*/
					rectWin.nXmin += sLen;
					rectWin.nXmax += sLen;
				}
				else {
					sXPos = 0;
				}
				/*ﾍﾞｰｽ画面の高さ取得*/
				sPLen = rectParent.nYmax - rectParent.nYmin;
				/*自身の高さ取得*/
				sWLen = rectWin.nYmax - rectWin.nYmin;
				/*高さﾁｪｯｸ*/
				if (sPLen > sWLen) {
					/*Y座標取得*/
					sYPos = (sPLen - sWLen) / 2;
					/*移動量取得*/
					sLen = (rectWin.nYmin - sYPos) * -1;
					/*移動先座標設定*/
					rectWin.nYmin += sLen;
					rectWin.nYmax += sLen;
				}
				else {
					sYPos = 0;
				}
				/*移動実行ﾁｪｯｸ*/
				if ((0 != sXPos) || (0 != sYPos)) {
					/*移動			*/
					GWindow_SetBounds(pWin, &rectWin);
					/*再描画に登録	*/
					GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);
				}
			}
		}
	}
}
void*	getMoveCtrlObject(void)			{return(gpMoveCtrlObject);	};
void	setMoveCtrlObject(void *pVal)	{gpMoveCtrlObject = pVal;	};
void	setMoveCtrlRect(void)
{
	GRect		rectR = {0};
	if (NULL != getMoveCtrlObject()) {
		/*ｺﾝﾄﾛｰﾙの座標取得*/
		GBaseWindow_GetBounds((GBaseWindow*)getMoveCtrlObject(), &rectR);
		/*座標を0起点に変更する*/
		rectR.nXmax -= rectR.nXmin;
		rectR.nXmin = 0;
		rectR.nYmax -= rectR.nYmin;
		rectR.nYmin = 0;
		/*ｸﾗｲｱﾝﾄ座標に変換*/
		GBaseWindow_ClientToScreen((GBaseWindow*)getMoveCtrlObject(), &rectR);
	}
	setMoveRect(rectR);
};
GRect	getMoveRect(void)				{return(grectMove);			};
void	setMoveRect(GRect rectR)		{grectMove = rectR;			};
void	InitMoveRect(void)
{
	memset(&grectMove, '\0', sizeof(GRect));
};
BOOL	IsMoveRect(void)
{
	if (grectMove.nXmax == 0 && grectMove.nYmax == 0) {
		return(FALSE);
	}
	else {
		return(TRUE);
	}
};

/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ関連処理用*/
WORD	getIndicateMsgID(void)			{return(gwIndicateMsgID);	};
void	setIndicateMsgID(WORD wID)		{gwIndicateMsgID = wID;		};
void	InitIndicateMsgID(void)			{gwIndicateMsgID = 0xFFFF;	}
BOOL	IsIndicateMsgID(void)
{
	if (0xFFFF != getIndicateMsgID()) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
};

GTCHAR*	getIndicateMsg(void)			{return(gpgtIndicateMsg);	};
void	setIndicateMsg(GTCHAR* pgtMsg)	{gpgtIndicateMsg = pgtMsg;	};
void	InitIndicateMsg(void)			{gpgtIndicateMsg = NULL;	}
BOOL	IsIndicateMsg(void)
{
	if (NULL != getIndicateMsg()) {
		return(TRUE);
	}
	else {
		return(FALSE);
	}
};

void	setIndicateImageID(WORD wID)	{gwIndicateImageID = wID;};
WORD	getIndicateImageID()			{return(gwIndicateImageID);};

void	InitializeMsg(void)
{
	InitIndicateMsgID();
	InitIndicateMsg();
}

/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示（ﾒｯｾｰｼﾞID）*/
short	MessageBoxByID(WORD wMsgKind, WORD wMsgID)
{
	short	sRet = RET_CANCEL;
	WORD	wKind = GWOKMsg_ScrNo;		/*OKﾎﾞﾀﾝのみ表示用*/
	/*表示画面ﾁｪｯｸ*/
	if (MB_YESNO == wMsgKind) {
		wKind = GWYesNoMsg_ScrNo;		/*はい・いいえ用画面番号設定*/
	}
	/*表示ﾒｯｾｰｼﾞID設定*/
	setIndicateMsgID(wMsgID);
	/*ﾒｯｾｰｼﾞ画面表示*/
	sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), wKind);
	/*終了*/
	return(sRet);
}

/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示（ﾒｯｾｰｼﾞID）*/
short	MessageBoxByStr(WORD wMsgKind, GTCHAR *pgtMsg)
{
	short	sRet = RET_CANCEL;
	WORD	wKind = GWOKMsg_ScrNo;		/*OKﾎﾞﾀﾝのみ表示用*/
	/*表示画面ﾁｪｯｸ*/
	if (MB_YESNO == wMsgKind) {
		wKind = GWYesNoMsg_ScrNo;		/*はい・いいえ用画面番号設定*/
	}
	/*表示ﾒｯｾｰｼﾞID設定*/
	setIndicateMsg(pgtMsg);
	/*ﾒｯｾｰｼﾞ画面表示*/
	sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), wKind);
	/*終了*/
	return(sRet);
}

/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示（ﾒｯｾｰｼﾞID）*/
short	MessageBox(void* phWnd, GTCHAR *pgtMsg, GTCHAR *pgtTitle, WORD wFlg)
{
	short	sRet = RET_CANCEL;
	WORD	wKind = GWOKMsg_ScrNo;		/*OKﾎﾞﾀﾝのみ表示用*/
	/*表示画面ﾁｪｯｸ*/
	if (0 != (wFlg & 0x00000001)) {
		wKind = GWYesNoMsg_ScrNo;		/*はい・いいえ用画面番号設定*/
	}
	/*表示ｲﾒｰｼﾞ取得*/
	WORD	wImageID = 0;
	switch((wFlg & 0x000000F0)) {
	case MB_ICONERROR:
		wImageID = ID_IMAGE00196;	/*MB_ICONERROR*/
		break;
	case MB_ICONQUESTION:
		wImageID = ID_IMAGE00001;	/*MB_ICONQUESTION*/
		break;
	case MB_ICONWARNING:
		wImageID = ID_IMAGE00195;	/*MB_ICONWARNING*/
		break;
	case MB_ICONINFORMATION:
		wImageID = ID_IMAGE00194;	/*MB_ICONINFORMATION*/
		break;
	default:
		wImageID = 0;
		break;
	}
	setIndicateImageID(wImageID);
	/*表示ﾒｯｾｰｼﾞID設定*/
	setIndicateMsg(pgtMsg);
	/*ﾒｯｾｰｼﾞ画面表示*/
	sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), wKind);
	/*ｲﾒｰｼﾞIDｸﾘｱ*/
	setIndicateImageID(0);
	/*終了*/
	return(sRet);
}

int		LoadString(HANDLE hInstance, UINT uID, GTCHAR *lpBuffer, int nBufferMax)
{
	if (NULL == lpBuffer) {
		return(-1);
	}
	/*指定ﾘｿｰｽ文字列ﾎﾟｲﾝﾀ取得*/
	GTCHAR*	pStr = GRCLoadString(uID);
	if (NULL == pStr) {
		return(-2);
	}
	/*ﾊﾞｯﾌｧ初期化*/
	memset(lpBuffer, '\0', nBufferMax);
#ifdef _UNICODE
	/*ﾊﾞｯﾌｧへのｺﾋﾟｰ可能文字数取得*/
	int		nLen = nBufferMax / sizeof(GTCHAR);
	/*取得したﾘｿｰｽ文字列をｺﾋﾟｰ*/
	if (wcslen(pStr) >= nLen) {
		memcpy(lpBuffer, pStr, (nLen - 1) * sizeof(GTCHAR));
		return((nLen - 1) * sizeof(GTCHAR));
	}
	else {
		wcscpy(lpBuffer, pStr);
		return(wcslen(pStr) * sizeof(GTCHAR));
	}
#else	/*#ifdef _UNICODE*/
	/*ﾊﾞｯﾌｧｻｲｽﾞ取得*/
	int		nLen = nBufferMax / sizeof(GTCHAR);
	/*取得したﾘｿｰｽ文字列をｺﾋﾟｰ*/
	if (strlen(pStr) >= nLen) {
		memcpy(lpBuffer, pStr, (nLen - 1) * sizeof(GTCHAR));
		return((nLen - 1) * sizeof(GTCHAR));
	}
	else {
		strcpy(lpBuffer, pStr);
		return(strlen(pStr) * sizeof(GTCHAR));
	}
#endif	/*#ifdef _UNICODE*/
}

/******************************************************/
/***	ｺﾝﾌｨｸﾞﾚｰｼｮﾝ画面　ﾎｽﾄ選択・ﾍﾞｰｽ画面間制御用	***/
/******************************************************/
void*	getConfigHostNameCtrl(void)			{return(gpTxtConfigHostNameCtrl);	};
void	setConfigHostNameCtrl(void *pVal)	{gpTxtConfigHostNameCtrl = pVal;	};

/******************************************************/
/***	ﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ再描画制御用					***/
/******************************************************/
BOOL	getChangeGraphDraw(void)			{return(gbChangeGraphDraw);			};
void	setChangeGraphDraw(BOOL bVal)		{gbChangeGraphDraw = bVal;			};

/****************************************************************************/
/*	新規追加分	<<<															*/
/****************************************************************************/


//{{FUNCTION_TABLE_TABLE
static const GPLC_DATATRACE_XGA_GUIStateScreen_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPLC_DATATRACE_XGA_GUIStateScreen_MessageProcedure,
	GPLC_DATATRACE_XGA_GUIStateScreen_CallBackMessageProcedure,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetType,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetID,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetXPosition,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetYPosition,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetPosition,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetWidth,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetHeight,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetSize,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetBounds,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetBounds,
	GPLC_DATATRACE_XGA_GUIStateScreen_CalcClientRect,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetClientRect,
	GPLC_DATATRACE_XGA_GUIStateScreen_ClientToScreen,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetStyle,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetVisibleStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetVisibleStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetEnableStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetEnableStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetConsumableStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetConsumableStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetCaptionStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetCaptionStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetFocusStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetFocusStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetStyleStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetStyleStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetParent,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetParent,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetFocusInformation,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetFocusInformation,
	GPLC_DATATRACE_XGA_GUIStateScreen_Create,
	GPLC_DATATRACE_XGA_GUIStateScreen_Delete,
	GPLC_DATATRACE_XGA_GUIStateScreen_ImportProperty,
	GPLC_DATATRACE_XGA_GUIStateScreen_ExportProperty,
	GPLC_DATATRACE_XGA_GUIStateScreen_Paint,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnDraw,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnNcDraw,
	GPLC_DATATRACE_XGA_GUIStateScreen_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPLC_DATATRACE_XGA_GUIStateScreen_MouseMove,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnMouseMove,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPLC_DATATRACE_XGA_GUIStateScreen_LButtonPress,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnLButtonPress,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnNcLButtonPress,
	GPLC_DATATRACE_XGA_GUIStateScreen_LButtonRelease,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnLButtonRelease,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPLC_DATATRACE_XGA_GUIStateScreen_RButtonPress,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnRButtonPress,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnNcRButtonPress,
	GPLC_DATATRACE_XGA_GUIStateScreen_RButtonRelease,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnRButtonRelease,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPLC_DATATRACE_XGA_GUIStateScreen_KeyPress,
	GPLC_DATATRACE_XGA_GUIStateScreen_KeyRelease,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetFocus,
	GPLC_DATATRACE_XGA_GUIStateScreen_KillFocus,
	GPLC_DATATRACE_XGA_GUIStateScreen_Timer,
	GPLC_DATATRACE_XGA_GUIStateScreen_User,
	GPLC_DATATRACE_XGA_GUIStateScreen_Char,
	GPLC_DATATRACE_XGA_GUIStateScreen_Close,
	GPLC_DATATRACE_XGA_GUIStateScreen_DeleteChild,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetMemorySpace,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetMemorySpace,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetDrawForceStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetDrawForceStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetRedrawStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetRedrawStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_ClearDrawStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_AddDirtyRect,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetPrevTimerObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetPrevTimerObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetNextTimerObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPLC_DATATRACE_XGA_GUIStateScreen_AddDirtyRectLayer,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetDrawForceStatusLayer,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetDrawForceStatusLayer,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetRedrawStatusLayer,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetRedrawStatusLayer,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetLayerID,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GPLC_DATATRACE_XGA_GUIStateScreen_HoldImageData,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetImageData,
	GPLC_DATATRACE_XGA_GUIStateScreen_CleanImageData,
	GPLC_DATATRACE_XGA_GUIStateScreen_Active,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnActive,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetActiveStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetActiveStatus,

	GPLC_DATATRACE_XGA_GUIStateScreen_OnCreate,
	GPLC_DATATRACE_XGA_GUIStateScreen_PreDelete,
	GPLC_DATATRACE_XGA_GUIStateScreen_PreKeyPress,
	GPLC_DATATRACE_XGA_GUIStateScreen_PreKeyRelease,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnUser,
	GPLC_DATATRACE_XGA_GUIStateScreen_PrePress,
	GPLC_DATATRACE_XGA_GUIStateScreen_PreRelease,
	GPLC_DATATRACE_XGA_GUIStateScreen_PrePaint,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPLC_DATATRACE_XGA_GUIStateScreen_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPLC_DATATRACE_XGA_GUIStateScreen_OnUpdateDB,
	GPLC_DATATRACE_XGA_GUIStateScreen_IsMousePointInBounds,

	GPLC_DATATRACE_XGA_GUIStateScreen_CreateInstance,
	GPLC_DATATRACE_XGA_GUIStateScreen_ShowPanel,
	GPLC_DATATRACE_XGA_GUIStateScreen_CreateGWindow,
	GPLC_DATATRACE_XGA_GUIStateScreen_DispatchMessage,
	GPLC_DATATRACE_XGA_GUIStateScreen_AttachPanel,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetPanel,
#ifndef _DISABLE_POINTING_DEVICE_
	GPLC_DATATRACE_XGA_GUIStateScreen_LButtonPressPanel,
#ifdef _ENABLE_RBUTTON_
	GPLC_DATATRACE_XGA_GUIStateScreen_RButtonPressPanel,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPLC_DATATRACE_XGA_GUIStateScreen_DrawPanel,
	GPLC_DATATRACE_XGA_GUIStateScreen_DrawBackGround,
	GPLC_DATATRACE_XGA_GUIStateScreen_ChangeFocus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetFocus,
	GPLC_DATATRACE_XGA_GUIStateScreen_DrawFrame,
#ifndef _DISABLE_POINTING_DEVICE_
	GPLC_DATATRACE_XGA_GUIStateScreen_LButtonPressFrame,
#ifdef _ENABLE_RBUTTON_
	GPLC_DATATRACE_XGA_GUIStateScreen_RButtonPressFrame,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPLC_DATATRACE_XGA_GUIStateScreen_AddWindow,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetFrame,

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPLC_DATATRACE_XGA_GUIStateScreen_MouseMoveFrame,
	GPLC_DATATRACE_XGA_GUIStateScreen_MouseMovePanel,
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	GPLC_DATATRACE_XGA_GUIStateScreen_SetBackGroundDesign,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetBackGroundDesign,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemFontID,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemFontID,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemBorderID,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemBorderID,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemForeColor,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemForeColor,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemBackColor,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemBackColor,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemActiveColor,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemActiveColor,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemInactiveColor,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemInactiveColor,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetWDC,
	GPLC_DATATRACE_XGA_GUIStateScreen_ModalGWindow,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetPanelPlane,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetPanelPlane,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetWindowPlane,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetWindowPlane,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetExitStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetExitStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_LoadGWindow,
	GPLC_DATATRACE_XGA_GUIStateScreen_DoModal,
	GPLC_DATATRACE_XGA_GUIStateScreen_OnDrawWindow,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetPaletteStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetPaletteStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemPaletteID,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemPaletteID,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetPaletteColors,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetPaletteColors,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemPalette,
	GPLC_DATATRACE_XGA_GUIStateScreen_AddTimerObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_RemoveTimerObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetEventSearchStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetEventSearchStatus,
#ifndef	_DISABLE_GLAYER_
	GPLC_DATATRACE_XGA_GUIStateScreen_SetLayerStatus,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetLayerStatus,
#endif /* _DISABLE_GLAYER_ */
	GPLC_DATATRACE_XGA_GUIStateScreen_CheckTransparentWindow,
	GPLC_DATATRACE_XGA_GUIStateScreen_AddBaseTimerControl,
	GPLC_DATATRACE_XGA_GUIStateScreen_RemoveBaseTimerControl,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPLC_DATATRACE_XGA_GUIStateScreen_GetActiveCoordinate,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetNumCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPLC_DATATRACE_XGA_GUIStateScreen_OnRequestUpdataDB,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetBaseTimerInterval,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetReleaseType,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetReleaseType,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetLButtonPressObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetLButtonPressObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetPrevLButtonPressObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetPrevLButtonPressObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetKeyPressObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_ChangeKeyPressObject,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetDBChgMgr,
	GPLC_DATATRACE_XGA_GUIStateScreen_SetCursorType,
	GPLC_DATATRACE_XGA_GUIStateScreen_GetCursorType,
	GPLC_DATATRACE_XGA_GUIStateScreen_GUIScriptDispatcher
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPLC_DATATRACE_XGA_GUIStateScreen_VMT *GWGetGPLC_DATATRACE_XGA_GUIStateScreenVMT( void )
{
	return &vmt;
}
/*
 *	<summary>		:	オブジェクト生成。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<Explanation>	:	GPLC_DATATRACE_XGA_GUIStateScreenオブジェクトのメモリを確保し、初期化を実施する。
 */
GPLC_DATATRACE_XGA_GUIStateScreen* GWNewGPLC_DATATRACE_XGA_GUIStateScreen( void )
{
	GPLC_DATATRACE_XGA_GUIStateScreen *pNewObject;

	pNewObject = (GPLC_DATATRACE_XGA_GUIStateScreen*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(GPLC_DATATRACE_XGA_GUIStateScreen));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPLC_DATATRACE_XGA_GUIStateScreen) );
	GWInitGPLC_DATATRACE_XGA_GUIStateScreen( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPLC_DATATRACE_XGA_GUIStateScreen* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPLC_DATATRACE_XGA_GUIStateScreenオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPLC_DATATRACE_XGA_GUIStateScreen( GPLC_DATATRACE_XGA_GUIStateScreen* pSelf )
{
	if(pSelf == NULL){
		return FALSE;
	}

	GWInitGScreen( (GScreen*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;
	return TRUE;
}

GClassMP( GPLC_DATATRACE_XGA_GUIStateScreen )
//{{MESSAGEPROCEDURE
//}}MESSAGEPROCEDURE
	GDefMsg( GPLC_DATATRACE_XGA_GUIStateScreen, GM_SCENARIO_EXEC, GUIScriptDispatcher )
GInheritMP( GScreen )

GClassGUIScriptMP( GPLC_DATATRACE_XGA_GUIStateScreen )
//{{GUI_SCRIPT_MESSAGEPROCEDURE
	GDefGUIScript( ID_GSCRSCRIPT00000, GSCRScript00000 )
	GDefGUIScript( ID_GSCRSCRIPT00001, GSCRScript00001 )
	GDefGUIScript( ID_GSCRSCRIPT00002, GSCRScript00002 )
	GDefGUIScript( ID_GSCRSCRIPT00003, GSCRScript00003 )
	GDefGUIScript( ID_GSCRSCRIPT00004, GSCRScript00004 )
	GDefGUIScript( ID_GSCRSCRIPT00005, GSCRScript00005 )
	GDefGUIScript( ID_GSCRSCRIPT00006, GSCRScript00006 )
//}}GUI_SCRIPT_MESSAGEPROCEDURE
GEndClassGUIScriptMP()

#ifdef __cplusplus
extern "C" {
#endif
extern const unsigned char cFillPatterns[][8];
extern const unsigned char cLinePatterns[][8];
#ifdef __cplusplus
};
#endif
/*
 *	<summary>		:	生成処理。
 *
 *	<parameter>		:	(i)GScreen *pSelf;		:オブジェクト
 *						(i)GBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<Explanation>	:	オブジェクトの生成処理を行う。
 */
short GPLC_DATATRACE_XGA_GUIStateScreen_Create( void *pSelf, GBaseWindow *pParent )
{
	short idx;

	if( !(GWGetGScreenVMT()->Create( pSelf, pParent )) ){
		return FALSE;
	}

	for( idx = 0; idx < NUM_FILL_PATS; idx++ ){ 
		GDDefineFillPattern( ((GScreen*)pSelf)->hDraw, idx, (char*)cFillPatterns[idx] );
	}
	for( idx = 0; idx < NUM_DASH_PATS; idx++ ){ 
		GDDefinePenDash( ((GScreen*)pSelf)->hDraw, (short)(idx+1), (char*)cLinePatterns[idx] );
	}

	//{{INITIAL_LOCALE
	GRCSetLocale( ID_LOC_LOCALE0 );
	//}}INITIAL_LOCALE

	/*初期処理で取得したﾛｹｰﾙをｾｯﾄ*/
	GRCSetLocale(getLocaleSetting());

	/*起動時表示画面ﾁｪｯｸ*/
	long	lScrNo = GPanel00000_ScrNo;		/*初期表示画面の接点ﾃﾞｰﾀﾄﾚｰｽをﾁｪｯｸ*/
	if (INITSCR_DATATRACE == getInitializeScr()) {	/*ﾃﾞｰﾀﾄﾚｰｽ*/
		/*前回接続情報取得*/
		ReadHostInfo();
		/*初期表示画面ﾁｪｯｸ*/
		if (GPanel00000_ScrNo != chgScreenNo(lScrNo) && getInitializeConfigData()) {
			lScrNo = GPanel00005_ScrNo;
		}
		/*初期化時PLC接続確認*/
		if (getInitializeConfigData()) {
#if		(GUISTATE_USE != 0)
			/*設定初期化ｲﾍﾞﾝﾄ送信*/
			GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_BTN_SET, ID_DTCTRL, NULL, 0, 0) , FALSE);
#endif/*(GUISTATE_USE != 0)*/
		}
	}
	else {
		if (INITSCR_DEVMON_SWITCHBOX == getInitializeScr()) {
			lScrNo = GPanel00009_ScrNo;		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：ｽｲｯﾁﾎﾞｯｸｽ*/
		}
		else {
			lScrNo = GPanel00006_ScrNo;		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：登録ﾓﾆﾀ*/
		}
	}
	//{{INITIAL_PANEL
	GWGetVmt(GPLC_DATATRACE_XGA_GUIStateScreen_VMT,(GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen())->ShowPanel( pSelf, lScrNo );
	//}}INITIAL_PANEL

	return TRUE;
}


#ifdef __cplusplus
};
#endif

