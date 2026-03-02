#ifndef _GPLC_DATATRACE_XGA_GUIStateSCREEN_H_
#define _GPLC_DATATRACE_XGA_GUIStateSCREEN_H_
#include <genifa.h>
#include <gwin.h>
#include <gscreen.h>
#include <gevent.h>
#include <gpanel.h>
#include "GUserEvent.h"
#include "GScript_def.h"

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************/
/*	新規追加分定義	>>															*/
/****************************************************************************/
/*遷移前画面保存・取得*/
enum {
	GPanel00000_ScrNo = 0,		/*接点ﾃﾞｰﾀﾄﾚｰｽ*/
	GPanel00001_ScrNo,			/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ*/
	GWNumInput_ScrNo,			/*ﾃﾝｷｰ*/
	GWYesNoMsg_ScrNo,			/*YES・NOﾒｯｾｰｼﾞﾎﾞｯｸｽ*/
	GWOKMsg_ScrNo,				/*OKﾒｯｾｰｼﾞﾎﾞｯｸｽ*/
	GPanel00005_ScrNo,			/*ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ*/
	GPanel00006_ScrNo,			/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：登録ﾓﾆﾀ*/
	GPanel00007_ScrNo,			/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：連続ﾓﾆﾀ*/
	GPanel00008_ScrNo,			/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：故障情報*/
	GPanel00009_ScrNo,			/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：ｽｲｯﾁﾎﾞｯｸｽ*/
	GWChangeValue_ScrNo,		/*変更画面*/
	GWSelectHost_ScrNo,			/*ﾎｽﾄ選択画面*/
	GWSelectMode_ScrNo,			/*ﾓｰﾄﾞ選択画面*/
	GWSelectCH_ScrNo,			/*CH種別選択画面*/
	GWJump_ScrNo,				/*JUMP画面*/
	GWSelectFile_ScrNo,			/*ﾌｧｲﾙ選択画面*/
	GWSelectGroup_ScrNo,		/*ｸﾞﾙｰﾌﾟ選択画面*/
	GWGroupComment_ScrNo,		/*ｸﾞﾙｰﾌﾟｺﾒﾝﾄ画面*/
	GWNumHexInput_ScrNo,		/*ﾃﾝｷｰ(HEX)*/
};
long	getSaveScreenNo(void);
void	setSaveScreenNo(long lScrNo);
long	chgScreenNo(long lScrNo);

BOOL	getFirstStartFlg(void);
void	setFirstStartFlg(BOOL bVal);

#if 0	//utl_win.hに定義済み
/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ用*/
enum {
	MB_OK = 0,
	MB_YESNO,
};

#define MB_ICONHAND                 0x00000010L
#define MB_ICONQUESTION             0x00000020L
#define MB_ICONEXCLAMATION          0x00000030L
#define MB_ICONASTERISK             0x00000040L
#define MB_USERICON                 0x00000080L
#define MB_ICONWARNING              MB_ICONEXCLAMATION
#define MB_ICONERROR                MB_ICONHAND
#define MB_ICONINFORMATION          MB_ICONASTERISK
#define MB_ICONSTOP                 MB_ICONHAND
#endif

/*確認画面送信ｲﾍﾞﾝﾄ*/
enum {
	RDEvent_Init = 0xFFFFFFFF,
};
unsigned long	getConfirmEvent(void);
void			setConfirmEvent(unsigned long ulEvent);

/*確認画面送信ｲﾍﾞﾝﾄ送信先*/
enum {
	RDMode_Init = 0xFFFF,
};
short	getConfirmMode(void);
void	setConfirmMode(short nMode);

/******************************************/
/***	状態遷移用						***/
/******************************************/
GEventMessage	CreateStateEventMsg(unsigned long ulMessage, short nTaskID, void *pvTarget, long lLParam, long lUParam);
WORD			GetDTCtrlNowStatus(void);

/******************************************/
/***	ﾓｰﾀﾞﾙ画面用						***/
/******************************************/
/*終了時戻り値*/
enum {
	RET_CANCEL = 0,
	RET_OK,
	RET_ERROR,
	RET_MAXSCALE_ERROR,
	RET_MINSCALE_ERROR,
	RET_VAL_MAX
};

// utl_win.hに定義してあるので、置き換える
#undef IDYES
#undef IDNO

#define	IDYES						RET_OK
#define	IDNO						RET_CANCEL

/******************************************/
/***	数値入力用						***/
/******************************************/
#define		ADDR_INPUT_MAX			32767
#define		ADDR_INPUT_MIN			0
#define		BIT_INPUT_MAX			15
#define		BIT_INPUT_MIN			0

#define		WORD_INPUT_MAX_DIGIT	5
#define		SHORT_INPUT_MAX_DIGIT	5

typedef struct _NUMINPUT_TYPE_TABLE {
	WORD		wKind;				/*種別			*/
	WORD		wDigit;				/*桁数			*/
	char		szFormat[16];		/*表示ﾌｫｰﾏｯﾄ	*/
} NUMINPUT_TYPE_TABLE, *PNUMINPUT_TYPE_TABLE;

enum {
	INPUTTYPE_WORD = 0,
	INPUTTYPE_SHORT,
	INPUTTYPE_REAL,
	INPUTTYPE_CUR,
	INPUTTYPE_ADDR,
	INPUTTYPE_BIT,
};

WORD	getNumInputType(void);
void	setNumInputType(WORD wVal);
float	getNumInputMax(void);
void	setNumInputMax(float fVal);
float	getNumInputMin(void);
void	setNumInputMin(float fVal);
float	getNumInputVal(void);
void	setNumInputVal(float fVal);
GTCHAR*	getNumInputStr(void);
void	setNumInputStr(GTCHAR *pgszVal);

WORD	getNumInputKind(WORD wIndex);
WORD	getNumInputDigit(WORD wType);
void	setNumInputDigit(WORD wType, WORD wDigit);
char*	getNumInputFormat(WORD wType);

short	Tenkey(WORD wType, float fNowVal, float fMaxVal, float fMinVal);
short	TenkeyHEX(WORD wType, float fNowVal, float fMaxVal, float fMinVal);

/******************************************/
/***	ｲﾍﾞﾝﾄﾊﾝﾄﾞﾗでの画面制御用		***/
/******************************************/
/*接点・ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ共通制御用*/
enum {
	CTRL_EXEC_BTN = 0,					/*ﾄﾚｰｽ制御*/
	CTRL_STOP_BTN,
	CTRL_TRIGGER_BTN,
	CTRL_READ_BTN,
	CTRL_BTN_MAX,
};

/*接点ﾃﾞｰﾀﾄﾚｰｽ制御用*/
enum {
	CONFIGREAD_CTRL_GL = 0,	/*ｸﾞﾗﾌ表示移動制御ﾎﾞﾀﾝ		*/
	CONFIGREAD_CTRL_GLL,
	CONFIGREAD_CTRL_GRR,
	CONFIGREAD_CTRL_GR,
	CONFIGREAD_CTRL_CL,		/*ｶｰｿﾙ移動制御ﾎﾞﾀﾝ			*/
	CONFIGREAD_CTRL_CLL,
	CONFIGREAD_CTRL_CRR,
	CONFIGREAD_CTRL_CR,
	CONFIGREAD_CTRL_UP,		/*表示ｱﾄﾞﾚｽ制御ﾎﾞﾀﾝ			*/
	CONFIGREAD_CTRL_DOWN,
	CONFIGREAD_CTRL_INIT,	/*表示点数制御ﾎﾞﾀﾝ			*/
	CONFIGREAD_CTRL_ZOOM,
	CONFIGREAD_CTRL_FAR,
	CONFIGREAD_CTRL_ONOFF,	/*接点表示方法制御ﾎﾞﾀﾝ		*/
	CONFIGREAD_CTRL_CVAL,	/*ｶｰｿﾙ現在位置時間表示ﾃｷｽﾄ	*/
	CONFIGREAD_CTRL_MAX,
};

enum {
	CONFIGREAD_VISCTRL_TIME_1 = 0,	/*ｻﾝﾌﾟﾘﾝｸﾞ時間目盛	*/
	CONFIGREAD_VISCTRL_TIME_2,
	CONFIGREAD_VISCTRL_TIME_3,
	CONFIGREAD_VISCTRL_TIME_4,
	CONFIGREAD_VISCTRL_TIME_5,
	CONFIGREAD_VISCTRL_TIME_UNIT,	/*ｻﾝﾌﾟﾘﾝｸﾞ単位		*/
	CONFIGREAD_VISCTRL_MAX,
};

/*ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ制御用*/
enum {
	CONFIGREAD_CHLCTRL_GL = 0,	/*ｸﾞﾗﾌ表示移動制御ﾎﾞﾀﾝ		*/
	CONFIGREAD_CHLCTRL_GLL,
	CONFIGREAD_CHLCTRL_GRR,
	CONFIGREAD_CHLCTRL_GR,
	CONFIGREAD_CHLCTRL_CL,		/*ｶｰｿﾙ移動制御ﾎﾞﾀﾝ			*/
	CONFIGREAD_CHLCTRL_CLL,
	CONFIGREAD_CHLCTRL_CRR,
	CONFIGREAD_CHLCTRL_CR,
	CONFIGREAD_CHLCTRL_UP,		/*Y軸表示ｽｹｰﾙ制御ﾎﾞﾀﾝ*/
	CONFIGREAD_CHLCTRL_DOWN,
	CONFIGREAD_CHLCTRL_PAGEUP,
	CONFIGREAD_CHLCTRL_PAGEDOWN,
	CONFIGREAD_CHLCTRL_XINIT,	/*表示点数制御ﾎﾞﾀﾝ			*/
	CONFIGREAD_CHLCTRL_XZOOM,
	CONFIGREAD_CHLCTRL_XFAR,
	CONFIGREAD_CHLCTRL_YINIT,	/*表示範囲制御ﾎﾞﾀﾝ			*/
	CONFIGREAD_CHLCTRL_YZOOM,
	CONFIGREAD_CHLCTRL_YFAR,
	CONFIGREAD_CHLCTRL_FORM,	/*ﾁｬﾈﾙ表示書式ﾎﾞﾀﾝ			*/
	CONFIGREAD_CHLCTRL_FORMLIST,/*ﾁｬﾈﾙ表示書式ﾘｽﾄ			*/
	CONFIGREAD_CHLCTRL_CVAL,	/*ｶｰｿﾙ現在位置時間表示ﾃｷｽﾄ	*/
	CONFIGREAD_CHLCTRL_MAX,
};

enum {
	CONFIGREAD_CHLVISCTRL_TIME_1 = 0,	/*ｻﾝﾌﾟﾘﾝｸﾞ時間目盛	*/
	CONFIGREAD_CHLVISCTRL_TIME_2,
	CONFIGREAD_CHLVISCTRL_TIME_3,
	CONFIGREAD_CHLVISCTRL_TIME_4,
	CONFIGREAD_CHLVISCTRL_TIME_5,
	CONFIGREAD_CHLVISCTRL_TIME_UNIT,	/*ｻﾝﾌﾟﾘﾝｸﾞ単位		*/
	CONFIGREAD_CHLVISCTRL_MAXVAL,		/*最大値表示		*/
	CONFIGREAD_CHLVISCTRL_MINVAL,		/*最小値表示		*/
	CONFIGREAD_CHLVISCTRL_MAX,
};

/*ﾃﾞﾊﾞｲｽﾓﾆﾀ用ﾒｯｾｰｼﾞID*/
#define	IDS_APPNAME				ID_STRING00192A
#define	IDS_DMON_NO_WRT			ID_STRING00556
#define	IDS_DMON_WRT_RUN		ID_STRING00557
#define	IDS_DMON_NO_2301		ID_STRING00558
#define	IDS_DMON_NO_PLC			ID_STRING00559
#define	IDS_DMON_DEV_OVER		ID_STRING00560
#define	IDS_DMON_MONONLY		ID_STRING00561
#define	IDS_DMON_MONONLY2		ID_STRING00562
#define	IDS_DMON_TITLE			ID_STRING00563
#define	IDS_DMON_SWITCHBOX		ID_STRING00545
#define	IDS_DMON_CHGMODE		ID_STRING00564
#define	IDS_DMON_SBXBITMON		ID_STRING00565
#define	IDS_DMON_SBXWATCHMON	ID_STRING00566
#define	IDS_DMON_SWBOXERR		ID_STRING00567
#define	IDS_DMON_SBTERR			ID_STRING00568
#define	IDS_DMON_DMONBITCHG		ID_STRING00569
#define	IDS_DMON_ERRMES1		ID_STRING00570
#define	IDS_DMON_ERRMES2		ID_STRING00571
#define	IDS_DMON_ERRMES3		ID_STRING00572
#define	IDS_DMON_FINS_0			ID_STRING00573
#define	IDS_DMON_FINS_1			ID_STRING00574
#define	IDS_DMON_FINS_2			ID_STRING00575
#define	IDS_DMON_FINS_3			ID_STRING00576
#define	IDS_DMON_FINS_4			ID_STRING00577
#define	IDS_DMON_FINS_5			ID_STRING00578
#define	IDS_DMON_FINS_6			ID_STRING00579
#define	IDS_DMON_FINS_7			ID_STRING00580
#define	IDS_DMON_FINS_8			ID_STRING00581
#define	IDS_PLC_ERR0006			ID_STRING00582
#define	IDS_PLC_ERR0008			ID_STRING00583
#define	IDS_PLC_ERR0009			ID_STRING00584
#define	IDS_PLC_ERR0010			ID_STRING00585
#define	IDS_PLC_ERR0011			ID_STRING00586
#define	IDS_PLC_ERR0012			ID_STRING00587
#define	IDS_PLC_ERR0013			ID_STRING00588
#define	IDS_PLC_ERR0014			ID_STRING00589
#define	IDS_PLC_ERR0015			ID_STRING00590
#define	IDS_PLC_ERR0052			ID_STRING00591
#define	IDS_PLC_ERR0053			ID_STRING00592
#define	IDS_PLC_ERR0054			ID_STRING00593
#define	IDS_PLC_ERR0055			ID_STRING00594
#define	IDS_PLC_ERR0056			ID_STRING00595
#define	IDS_PLC_ERR0057			ID_STRING00596
#define	IDS_PLC_ERR0058			ID_STRING00597
#define	IDS_PLC_ERR0059			ID_STRING00598
#define	IDS_PLC_ERR0060			ID_STRING00599
#define	IDS_PLC_ERR0062			ID_STRING00600
#define	IDS_PLC_ERR0064			ID_STRING00601
#define	IDS_PLC_ERR0065			ID_STRING00602
#define	IDS_PLC_ERR0101			ID_STRING00603
#define	IDS_PLC_ERR0102			ID_STRING00604
#define	IDS_PLC_ERR0103			ID_STRING00605
#define	IDS_PLC_ERR0104			ID_STRING00606
#define	IDS_PLC_ERR0105			ID_STRING00607
#define	IDS_PLC_ERR0106			ID_STRING00608
#define	IDS_PLC_ERR0107			ID_STRING00609
#define	IDS_PLC_ERR0150			ID_STRING00610
#define	IDS_PLC_ERR0151			ID_STRING00611
#define	IDS_PLC_ERR0152			ID_STRING00612
#define	IDS_PLC_ERR0153			ID_STRING00613
#define	IDS_PLC_ERR0154			ID_STRING00614
#define	IDS_PLC_ERR0155			ID_STRING00615
#define	IDS_PLC_ERR0156			ID_STRING00616
#define	IDS_PLC_ERR0157			ID_STRING00617

BOOL	getInitializeFlg(void);
void	setInitializeFlg(BOOL bVal);
void*	getCtrlPanel(void);
void	setCtrlPanel(void* pVal);
/*接点・ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ共通*/
void*	getCtrlBtn(WORD wIndex);
void	setCtrlBtn(void* pVal, WORD wIndex);
void*	getConfigReadItemVisCtrl(WORD wIndex);
void	setConfigReadItemVisCtrl(void* pVal, WORD wIndex);
void*	getCtrlStatic(void);
void	setCtrlStatic(void* pVal);

/*接点ﾃﾞｰﾀﾄﾚｰｽ*/
void*	getConfigReadCtrl(WORD wIndex);
void	setConfigReadCtrl(void* pVal, WORD wIndex);
void*	getConfigReadVisCtrl(WORD wIndex);
void	setConfigReadVisCtrl(void* pVal, WORD wIndex);

/*ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽ*/
void*	getConfigReadChlCtrl(WORD wIndex);
void	setConfigReadChlCtrl(void* pVal, WORD wIndex);
void*	getConfigReadChlVisCtrl(WORD wIndex);
void	setConfigReadChlVisCtrl(void* pVal, WORD wIndex);
void*	getConfigReadColorCtrl(WORD wItem, WORD wIndex);
void	setConfigReadColorCtrl(void* pVal, WORD wItem, WORD wIndex);

/******************************************/
/***	ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動制御用			***/
/******************************************/
BOOL	getMoveMode(void);
void	setMoveMode(BOOL bVal);
void*	getMovePopupObject(void);
void	setMovePopupObject(void *pVal);
void	MovePopup(long lX, long lY);
void	CenteringWindow(void);

void*	getMoveCtrlObject(void);
void	setMoveCtrlObject(void *pVal);
void	setMoveCtrlRect(void);
GRect	getMoveRect(void);
void	setMoveRect(GRect rectR);
void	InitMoveRect(void);
BOOL	IsMoveRect(void);

/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ用*/
WORD	getIndicateMsgID(void);
void	setIndicateMsgID(WORD wID);
void	InitIndicateMsgID(void);
BOOL	IsIndicateMsgID(void);

void	setIndicateImageID(WORD wID);
WORD	getIndicateImageID();

GTCHAR*	getIndicateMsg(void);
void	setIndicateMsg(GTCHAR* pgtMsg);
void	InitIndicateMsg(void);
BOOL	IsIndicateMsg(void);

void	InitializeMsg(void);
short	MessageBoxByID(WORD wMsgKind, WORD wMsgID);
short	MessageBoxByStr(WORD wMsgKind, GTCHAR *pgtMsg);
short	MessageBox(void* phWnd, GTCHAR *pgtMsg, GTCHAR *pgtTitle, WORD wFlg);

int		LoadString(HANDLE hInstance, UINT uID, GTCHAR *lpBuffer, int nBufferMax);

/******************************************************/
/***	ｺﾝﾌｨｸﾞﾚｰｼｮﾝ画面　ﾎｽﾄ選択・ﾍﾞｰｽ画面間制御用	***/
/******************************************************/
void*	getConfigHostNameCtrl(void);
void	setConfigHostNameCtrl(void *pVal);

/******************************************************/
/***	ﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ再描画制御用					***/
/******************************************************/
BOOL	getChangeGraphDraw(void);
void	setChangeGraphDraw(BOOL bVal);

/****************************************************************************/
/*	新規追加分定義	<<															*/
/****************************************************************************/

//{{OBJECT_TYPE
#define GPANEL00000 GUSERWINDOW_BASE+0
#define GPANEL00001 GUSERWINDOW_BASE+1
#define GWINDOW00002 GUSERWINDOW_BASE+2
#define GWINDOW00003 GUSERWINDOW_BASE+3
#define GWINDOW00004 GUSERWINDOW_BASE+4
#define GPANEL00005 GUSERWINDOW_BASE+5
#define GPANEL00006 GUSERWINDOW_BASE+6
#define GPANEL00007 GUSERWINDOW_BASE+7
#define GPANEL00008 GUSERWINDOW_BASE+8
#define GPANEL00009 GUSERWINDOW_BASE+9
#define GWINDOW00010 GUSERWINDOW_BASE+10
#define GWINDOW00011 GUSERWINDOW_BASE+11
#define GWINDOW00012 GUSERWINDOW_BASE+12
#define GWINDOW00013 GUSERWINDOW_BASE+13
#define GWINDOW00014 GUSERWINDOW_BASE+14
#define GWINDOW00015 GUSERWINDOW_BASE+15
#define GWINDOW00016 GUSERWINDOW_BASE+16
#define GWINDOW00017 GUSERWINDOW_BASE+17
#define GWINDOW00018 GUSERWINDOW_BASE+18
#define GPANEL00001FRAME00001 GUSERWINDOW_BASE+19
#define GPANEL00001FRAME00001PANEL000 GUSERWINDOW_BASE+20
#define GPANEL00001FRAME00001PANEL001 GUSERWINDOW_BASE+21
#define GPANEL00001FRAME00001PANEL002 GUSERWINDOW_BASE+22
#define GPANEL00001FRAME00001PANEL003 GUSERWINDOW_BASE+23
//}}OBJECT_TYPE

//{{PAGE_ID
//}}PAGE_ID

//{{MULTI_OUTPUT_ID
// Display output ID define.
//}}MULTI_OUTPUT_ID

typedef struct GPLC_DATATRACE_XGA_GUIStateScreen_VMT{
	//{{FUNCTION_TABLE
	//GBaseWindow	>>
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	unsigned short (*GetType)( void* pSelf );
	unsigned short (*GetID)( void* pSelf );
	short (*GetXPosition)( void* pSelf );
	short (*GetYPosition)( void* pSelf );
	void (*GetPosition)( void* pSelf, GPoint *pPosition );
	short (*GetWidth)( void* pSelf );
	short (*GetHeight)( void* pSelf );
	void (*GetSize)( void* pSelf, GPoint *pSize );
	void (*SetBounds)( void* pSelf, GRect *pBounds );
	void (*GetBounds)( void* pSelf, GRect *pBounds );
	void (*CalcClientRect)(  void*  pSelf, GRect *pClient );
	void (*GetClientRect)( void *pSelf, GRect *pClient );
	void (*ClientToScreen)( void *pSelf, GRect *pRect );
	unsigned long (*GetStyle)(  void *pSelf );
	void (*SetVisibleStatus)( void *pSelf, short fStatus );
	short (*GetVisibleStatus)( void *pSelf );
	void (*SetEnableStatus)( void *pSelf, short fStatus );
	short (*GetEnableStatus)( void *pSelf );
	void (*SetConsumableStatus)( void *pSelf, short fStatus );
	short (*GetConsumableStatus)( void *pSelf );
	void (*SetCaptionStatus)( void *pSelf, short fStatus );
	short (*GetCaptionStatus)( void *pSelf );
	void (*SetFocusStatus)( void *pSelf, short fStatus );
	short (*GetFocusStatus)( void *pSelf );
	void (*SetStyleStatus)( void* pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void* pSelf, unsigned long ulStyle );
	void (*SetParent)( void* pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void* pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
	short (*Create)( void *pSelf, GBaseWindow *pParent );
	void (*Delete)( void *pSelf );
	short (*ImportProperty)( void *pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void *pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)( void *pSelf, GWDC *pDC );
	void (*OnDraw)( void *pSelf, GWDC *pDC );
	void (*OnNcDraw)( void *pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void *pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)( void *pSelf );
	void (*KillFocus)( void *pSelf );
	void (*Timer)( void *pSelf, unsigned short usTimerID );
	long (*User)( void *pSelf, long lLParam, long lUParam );
	void (*Char)( void * pSelf, unsigned short usCharCode, unsigned long ulStatus );
	void (*Close)( void * pSelf );
	void (*DeleteChild)( void * pSelf, GBaseWindow *pChild );
	void (*SetMemorySpace)( void *pSelf, unsigned char ucType, unsigned char ucPlane );
	void (*GetMemorySpace)( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
	void (*SetDrawForceStatus)( void *pSelf, short nStatus );
	short (*GetDrawForceStatus)( void *pSelf );	
	void (*SetRedrawStatus)( void *pSelf, short nStatus );
	short (*GetRedrawStatus)( void *pSelf );
	void (*ClearDrawStatus)( void *pSelf );
	void (*AddDirtyRect)(	 void *pSelf, GRect *pRefreshRect, short fErase );
	void (*SetPrevTimerObject)( void *pSelf, GBaseWindow *pbwPrev );
	GBaseWindow* (*GetPrevTimerObject)( void *pSelf );
	void (*SetNextTimerObject)( void *pSelf, GBaseWindow *pbwNext  );
	GBaseWindow* (*GetNextTimerObject)( void *pSelf );

#ifndef	_DISABLE_GLAYER_
	void (*AddDirtyRectLayer)( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
	void (*SetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );		/* 設定	*/
	short (*GetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );			/* 設定	*/
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetLayerID)( void *pSelf, unsigned short usLayerID );
	unsigned short (*GetLayerID)( void *pSelf );
#endif /* _DISABLE_GLAYER_ */

	void *(*HoldImageData)(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	void *(*GetImageData)(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	void (*CleanImageData)(void *pSelf);
	void (*Active)( void *pSelf );
	void (*OnActive)( void *pSelf );
	void (*SetActiveStatus)( void *pSelf, short nActive );
	short (*GetActiveStatus)( void *pSelf );
	
	void (*OnCreate)( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
	void (*PreDelete)( void *pSelf );
	short (*PreKeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
	short (*PreKeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*OnUser)( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
	short (*PrePress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
	short (*PreRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
	short (*PrePaint)( void *pSelf, GWDC *pDC );
	void (*OnTimer)( void *pSelf, unsigned short usTimerID );
#if		(_USE_MULTI_COORDINATE_ != 0)
	short (*SetActiveCoordinate)(void *pSelf, short nActive);
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	void (*OnUpdateDB)( void *pSelf, void* pParam );
	short (*IsMousePointInBounds)( void* pSelf, GPoint gptPoint );
	//GBaseWindow	<<

	GBaseWindow *(*CreateInstance)( void *pSelf, unsigned short usType, const GBaseWindowProperty *pImport,	GBaseWindow *pParent );
	short (*ShowPanel)( void *pSelf, long lPage );
	short (*CreateGWindow)( void* pSelf, long lPage );
	long (*DispatchMessage)( void *pSelf, GEventMessage *gemMsg );
	GPanel* (*AttachPanel)( void *pSelf, GPanel *pPanel );
	GPanel* (*GetPanel)( void *pSelf );
#ifndef _DISABLE_POINTING_DEVICE_
	long (*LButtonPressPanel)( void *pSelf,unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPressPanel)( void *pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	void (*DrawPanel)( void *pSelf,GWDC *pDC );
	void (*DrawBackGround)( void *pSelf, GWDC *pDC );
	void (*ChangeFocus)( void *pSelf, GBaseWindow *pNewObject );
	GBaseWindow *(*GetFocus)( void *pSelf );
	void (*DrawFrame)( void* pSelf,GWDC *pDC );
#ifndef _DISABLE_POINTING_DEVICE_
	long (*LButtonPressFrame)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPressFrame)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	short (*AddWindow)( void *pSelf, GWindow *pWindow );
	GFrame *(*GetFrame)( void *pSelf );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMoveFrame)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
	long (*MouseMovePanel)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	void (*SetBackGroundDesign)( void *pSelf, GDesign *pDesign );
	GDesign* (*GetBackGroundDesign)( void *pSelf );
	void (*SetSystemFontID)( void *pSelf, unsigned short usID );
	unsigned short (*GetSystemFontID)( void *pSelf );
/* 色環境 2007/06/14 >> */
	void (*SetSystemBorderID)( void *pSelf, unsigned short usLayerID, unsigned short usID );
	unsigned short (*GetSystemBorderID)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemForeColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemForeColor)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemBackColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemBackColor)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemActiveColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemActiveColor)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemInactiveColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemInactiveColor)( void *pSelf, unsigned short usLayerID );
/* 色環境 2007/06/14 << */
	GWDC *(*GetWDC)( void *pSelf);
	short (*ModalGWindow)( void* pSelf, long lPage );
	void (*SetPanelPlane)(  void *pSelf, unsigned char ucIndex, unsigned char ucFlag );
	unsigned char (*GetPanelPlane)( void *pSelf, unsigned char ucIndex );
	void (*SetWindowPlane)( void *pSelf, unsigned char ucIndex, unsigned char ucFlag );
	unsigned char (*GetWindowPlane)( void *pSelf, unsigned char ucIndex );
	void (*SetSystemStatus)( void *pSelf, unsigned long ulSystem, short fStatus );
	short (*GetSystemStatus)( void *pSelf, unsigned long ulSystem );
	void (*SetExitStatus)( void *pSelf, short fStatus );
	short (*GetExitStatus)( void *pSelf );
	GWindow* (*LoadGWindow)( void *pSelf, long lPage );
	short (*DoModal)( void *pSelf, GWindow *pWindow, long lLParam, long lUParam );
	void (*OnDrawWindow)( void *pSelf, GWDC *pDC, long lStart, long lEnd, long lNow, GBaseWindow **pWinArray, GRect *pClip );
	void (*SetPaletteStatus)( void *pSelf, short nStatus );
	short (*GetPaletteStatus)( void *pSelf );
	void (*SetSystemPaletteID)( void *pSelf, unsigned short usID );
	unsigned short (*GetSystemPaletteID)( void *pSelf );
	void (*SetPaletteColors)( void *pSelf, unsigned short usPaletteColors );
	unsigned short (*GetPaletteColors)( void *pSelf );
	void (*SetSystemPalette)( void *pSelf );
	void (*AddTimerObject)( void *pSelf, GBaseWindow *pObject );
	void (*RemoveTimerObject)( void *pSelf, GBaseWindow *pObject );
	void (*SetEventSearchStatus)( void *pSelf, unsigned char ucEventSearch );
	unsigned char (*GetEventSearchStatus)( void *pSelf );
#ifndef	_DISABLE_GLAYER_
	void (*SetLayerStatus)( void *pSelf, short nStatus );		/* 設定	*/
	short (*GetLayerStatus)( void *pSelf );						/* 取得	*/
#endif /* _DISABLE_GLAYER_ */
	short (*CheckTransparentWindow)( void *pSelf, GWindow *pWindow );
	void (*AddBaseTimerControl)( void *pSelf );
	void (*RemoveBaseTimerControl)( void *pSelf );
#if		(_USE_MULTI_COORDINATE_ != 0)
	short (*GetActiveCoordinate)(void *pSelf);
	short (*GetNumCoordinate)(void *pSelf);
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	long (*OnRequestUpdataDB)( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
	unsigned long (*GetBaseTimerInterval)( void *pSelf );		/* ベースタイマ更新間隔取得 */
	void (*SetReleaseType) (void *pSelf, unsigned char ucType);
	void (*GetReleaseType) (void *pSelf, unsigned char *ucType );
	void (*SetLButtonPressObject)(void *pSelf, GBaseWindow *pChild );
	GBaseWindow* (*GetLButtonPressObject)(void *pSelf );
	void (*SetPrevLButtonPressObject)(void *pSelf, GBaseWindow *pChild );
	GBaseWindow* (*GetPrevLButtonPressObject)(void *pSelf );
	GBaseWindow* (*GetKeyPressObject)(void *pSelf );			/* 取得 */
	void (*ChangeKeyPressObject)( void *pSelf, GBaseWindow* pObject );/* 切換 */
	GDBChgMgr* (*GetDBChgMgr)(void *pSelf ); /* GUIデータベース変化管理取得 */
	void (*SetCursorType) (void *pSelf, unsigned char ucCursorType);
	void (*GetCursorType) (void *pSelf,unsigned char* ucCursorType);
	long (*GUIScriptDispatcher)( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
	//}}FUNCTION_TABLE
}GPLC_DATATRACE_XGA_GUIStateScreen_VMT;

GDefClass( GPLC_DATATRACE_XGA_GUIStateScreen, GScreen )
GDefEnd

typedef struct GPLC_DATATRACE_XGA_GUIStateScreen GPLC_DATATRACE_XGA_GUIStateScreen;

//{{PUBLIC_METHOD
GPLC_DATATRACE_XGA_GUIStateScreen *GWNewGPLC_DATATRACE_XGA_GUIStateScreen( void );
const GPLC_DATATRACE_XGA_GUIStateScreen_VMT *GWGetGPLC_DATATRACE_XGA_GUIStateScreenVMT( void );
short GWInitGPLC_DATATRACE_XGA_GUIStateScreen( GPLC_DATATRACE_XGA_GUIStateScreen* pSelf );
short GPLC_DATATRACE_XGA_GUIStateScreen_Create( void *pSelf, GBaseWindow *pParent );
GBaseWindow *GPLC_DATATRACE_XGA_GUIStateScreen_CreateInstance( void *pSelf, unsigned short usType, const GBaseWindowProperty *pImport, GBaseWindow *pParent );
short GPLC_DATATRACE_XGA_GUIStateScreen_ShowPanel( void *pSelf, long lPage );
short GPLC_DATATRACE_XGA_GUIStateScreen_CreateGWindow( void* pSelf, long lPage );
short GPLC_DATATRACE_XGA_GUIStateScreen_ModalGWindow( void* pSelf, long lPage );
GWindow *GPLC_DATATRACE_XGA_GUIStateScreen_LoadGWindow( void* pSelf, long lPage );
long GPLC_DATATRACE_XGA_GUIStateScreen_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPLC_DATATRACE_XGA_GUIStateScreen_GUIScriptDispatcher( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
//}}PUBLIC_METHOD

//{{CALLBACK_METHOD
//}}CALLBACK_METHOD


//{{OVERRIDE_CONDITION
//}}OVERRIDE_CONDITION

//{{OVERRIDE_METHOD
#ifdef PreKeyPress_USE
short GPLC_DATATRACE_XGA_GUIStateScreen_PreKeyPress ( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
#endif
#ifdef PreKeyRelease_USE
short GPLC_DATATRACE_XGA_GUIStateScreen_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
#endif
#ifdef OnUser_USE
void GPLC_DATATRACE_XGA_GUIStateScreen_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
#endif
#ifdef PrePress_USE
short GPLC_DATATRACE_XGA_GUIStateScreen_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
#endif
#ifdef PreRelease_USE
short GPLC_DATATRACE_XGA_GUIStateScreen_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#ifdef PrePaint_USE
short GPLC_DATATRACE_XGA_GUIStateScreen_PrePaint( void *pSelf, GWDC *pDC );
#endif
#ifdef OnTimer_USE
void GPLC_DATATRACE_XGA_GUIStateScreen_OnTimer( void *pSelf, unsigned short usTimerID );
#endif
#ifdef OnUpdateDB_USE
void GPLC_DATATRACE_XGA_GUIStateScreen_OnUpdateDB( void *pSelf, void* pParam );
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_	// 2006.03.20 マウス移動イベント対応>>
#ifdef OnMouseMove_USE
long GPLC_DATATRACE_XGA_GUIStateScreen_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#endif /* _ENABLE_MOUSEMOVE_ */	// 2006.03.20 マウス移動イベント対応<<
#endif /* _DISABLE_POINTING_DEVICE_ */
//}}OVERRIDE_METHOD

//{{PROTECTED_METHOD
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
//#define GPLC_DATATRACE_XGA_GUIStateScreen_MessageProcedure		GScreen_MessageProcedure
#define GPLC_DATATRACE_XGA_GUIStateScreen_CallBackMessageProcedure	GScreen_CallBackMessageProcedure
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetType					GScreen_GetType
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetID						GScreen_GetID
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetXPosition				GScreen_GetXPosition
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetYPosition				GScreen_GetYPosition
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetPosition				GScreen_GetPosition
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetWidth					GScreen_GetWidth
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetHeight					GScreen_GetHeight
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetSize					GScreen_GetSize
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetBounds					GScreen_SetBounds
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetBounds					GScreen_GetBounds
#define GPLC_DATATRACE_XGA_GUIStateScreen_CalcClientRect			GScreen_CalcClientRect
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetClientRect				GScreen_GetClientRect
#define GPLC_DATATRACE_XGA_GUIStateScreen_ClientToScreen			GScreen_ClientToScreen
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetStyle					GScreen_GetStyle
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetVisibleStatus			GScreen_SetVisibleStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetVisibleStatus			GScreen_GetVisibleStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetEnableStatus			GScreen_SetEnableStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetEnableStatus			GScreen_GetEnableStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetConsumableStatus		GScreen_SetConsumableStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetConsumableStatus		GScreen_GetConsumableStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetCaptionStatus			GScreen_SetCaptionStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetCaptionStatus			GScreen_GetCaptionStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetFocusStatus			GScreen_SetFocusStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetFocusStatus			GScreen_GetFocusStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetStyleStatus			GScreen_SetStyleStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetStyleStatus			GScreen_GetStyleStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_ImportProperty			GScreen_ImportProperty
#define GPLC_DATATRACE_XGA_GUIStateScreen_ExportProperty			GScreen_ExportProperty
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetParent					GScreen_SetParent
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetParent					GScreen_GetParent
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetFocusInformation		GScreen_SetFocusInformation
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetFocusInformation		GScreen_GetFocusInformation
#define GPLC_DATATRACE_XGA_GUIStateScreen_Delete					GScreen_Delete
#define GPLC_DATATRACE_XGA_GUIStateScreen_Paint						GScreen_Paint
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnDraw					GScreen_OnDraw
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnNcDraw					GScreen_OnNcDraw
#define GPLC_DATATRACE_XGA_GUIStateScreen_AddRefreshRect			GScreen_AddRefreshRect
#define GPLC_DATATRACE_XGA_GUIStateScreen_MouseMove					GScreen_MouseMove
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnNcMouseMove				GScreen_OnNcMouseMove
#define GPLC_DATATRACE_XGA_GUIStateScreen_LButtonPress				GScreen_LButtonPress
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnLButtonPress			GScreen_OnLButtonPress
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnNcLButtonPress			GScreen_OnNcLButtonPress
#define GPLC_DATATRACE_XGA_GUIStateScreen_LButtonRelease			GScreen_LButtonRelease
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnLButtonRelease			GScreen_OnLButtonRelease
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnNcLButtonRelease		GScreen_OnNcLButtonRelease
#define GPLC_DATATRACE_XGA_GUIStateScreen_RButtonPress				GScreen_RButtonPress
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnRButtonPress			GScreen_OnRButtonPress
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnNcRButtonPress			GScreen_OnNcRButtonPress
#define GPLC_DATATRACE_XGA_GUIStateScreen_RButtonRelease			GScreen_RButtonRelease
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnRButtonRelease			GScreen_OnRButtonRelease
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnNcRButtonRelease		GScreen_OnNcRButtonRelease
#define GPLC_DATATRACE_XGA_GUIStateScreen_KeyPress					GScreen_KeyPress
#define GPLC_DATATRACE_XGA_GUIStateScreen_KeyRelease				GScreen_KeyRelease
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetFocus					GScreen_SetFocus
#define GPLC_DATATRACE_XGA_GUIStateScreen_KillFocus					GScreen_KillFocus
#define GPLC_DATATRACE_XGA_GUIStateScreen_Timer						GScreen_Timer
#define GPLC_DATATRACE_XGA_GUIStateScreen_User						GScreen_User
#define GPLC_DATATRACE_XGA_GUIStateScreen_Char						GScreen_Char
#define GPLC_DATATRACE_XGA_GUIStateScreen_Close						GScreen_Close
#define GPLC_DATATRACE_XGA_GUIStateScreen_DeleteChild				GScreen_DeleteChild
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetClientRect				GScreen_GetClientRect
#define GPLC_DATATRACE_XGA_GUIStateScreen_ClientToScreen			GScreen_ClientToScreen
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetMemorySpace			GScreen_SetMemorySpace
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetMemorySpace			GScreen_GetMemorySpace
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetDrawForceStatus 		GScreen_SetDrawForceStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetDrawForceStatus 		GScreen_GetDrawForceStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetRedrawStatus 			GScreen_SetRedrawStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetRedrawStatus 			GScreen_GetRedrawStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_ClearDrawStatus 			GScreen_ClearDrawStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_AddDirtyRect 				GScreen_AddDirtyRect
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetPrevTimerObject		GScreen_SetPrevTimerObject
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetPrevTimerObject		GScreen_GetPrevTimerObject
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetNextTimerObject		GScreen_SetNextTimerObject
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetNextTimerObject		GScreen_GetNextTimerObject

#define	GPLC_DATATRACE_XGA_GUIStateScreen_DispatchMessage			GScreen_DispatchMessage
#define	GPLC_DATATRACE_XGA_GUIStateScreen_AttachPanel				GScreen_AttachPanel
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetPanel					GScreen_GetPanel
#define	GPLC_DATATRACE_XGA_GUIStateScreen_LButtonPressPanel			GScreen_LButtonPressPanel
#define	GPLC_DATATRACE_XGA_GUIStateScreen_LButtonReleasePanel		GScreen_LButtonReleasePanel
#define	GPLC_DATATRACE_XGA_GUIStateScreen_RButtonPressPanel			GScreen_RButtonPressPanel
#define	GPLC_DATATRACE_XGA_GUIStateScreen_RButtonReleasePanel		GScreen_RButtonReleasePanel
#define	GPLC_DATATRACE_XGA_GUIStateScreen_DrawPanel					GScreen_DrawPanel
#define	GPLC_DATATRACE_XGA_GUIStateScreen_DrawBackGround			GScreen_DrawBackGround
#define	GPLC_DATATRACE_XGA_GUIStateScreen_ChangeFocus				GScreen_ChangeFocus
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetFocus					GScreen_GetFocus
#define	GPLC_DATATRACE_XGA_GUIStateScreen_DrawFrame 				GScreen_DrawFrame
#define	GPLC_DATATRACE_XGA_GUIStateScreen_LButtonPressFrame 		GScreen_LButtonPressFrame
#define	GPLC_DATATRACE_XGA_GUIStateScreen_RButtonPressFrame 		GScreen_RButtonPressFrame
#define	GPLC_DATATRACE_XGA_GUIStateScreen_AddWindow 				GScreen_AddWindow
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetFrame 					GScreen_GetFrame
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetBackGroundDesign 		GScreen_SetBackGroundDesign
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetBackGroundDesign 		GScreen_GetBackGroundDesign
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemFontID 			GScreen_SetSystemFontID
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemFontID 			GScreen_GetSystemFontID
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemBorderID 		GScreen_SetSystemBorderID
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemBorderID 		GScreen_GetSystemBorderID
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemForeColor 		GScreen_SetSystemForeColor
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemForeColor		GScreen_GetSystemForeColor
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemBackColor 		GScreen_SetSystemBackColor
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemBackColor 		GScreen_GetSystemBackColor
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemActiveColor 		GScreen_SetSystemActiveColor
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemActiveColor 		GScreen_GetSystemActiveColor
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemInactiveColor 	GScreen_SetSystemInactiveColor
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemInactiveColor 	GScreen_GetSystemInactiveColor
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetWDC 					GScreen_GetWDC
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetPanelPlane				GScreen_SetPanelPlane
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetPanelPlane				GScreen_GetPanelPlane
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetWindowPlane			GScreen_SetWindowPlane
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetWindowPlane			GScreen_GetWindowPlane
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemStatus			GScreen_SetSystemStatus
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemStatus			GScreen_GetSystemStatus
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetExitStatus				GScreen_SetExitStatus
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetExitStatus				GScreen_GetExitStatus
#define	GPLC_DATATRACE_XGA_GUIStateScreen_DoModal					GScreen_DoModal
#define	GPLC_DATATRACE_XGA_GUIStateScreen_OnDrawWindow				GScreen_OnDrawWindow
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetPaletteStatus			GScreen_SetPaletteStatus
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetPaletteStatus			GScreen_GetPaletteStatus
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemPaletteID		GScreen_SetSystemPaletteID
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetSystemPaletteID		GScreen_GetSystemPaletteID
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetPaletteColors			GScreen_SetPaletteColors
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetPaletteColors			GScreen_GetPaletteColors
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetSystemPalette			GScreen_SetSystemPalette
#define	GPLC_DATATRACE_XGA_GUIStateScreen_AddTimerObject			GScreen_AddTimerObject
#define	GPLC_DATATRACE_XGA_GUIStateScreen_RemoveTimerObject			GScreen_RemoveTimerObject
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetEventSearchStatus		GScreen_SetEventSearchStatus
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetEventSearchStatus		GScreen_GetEventSearchStatus

#define	GPLC_DATATRACE_XGA_GUIStateScreen_MouseMoveFrame			GScreen_MouseMoveFrame
#define	GPLC_DATATRACE_XGA_GUIStateScreen_MouseMovePanel			GScreen_MouseMovePanel

#ifndef	_DISABLE_GLAYER_
	// レイヤ対応 >>
#define GPLC_DATATRACE_XGA_GUIStateScreen_AddDirtyRectLayer			GScreen_AddDirtyRectLayer
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetDrawForceStatusLayer	GScreen_SetDrawForceStatusLayer
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetDrawForceStatusLayer	GScreen_GetDrawForceStatusLayer
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetRedrawStatusLayer		GScreen_SetRedrawStatusLayer
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetRedrawStatusLayer		GScreen_GetRedrawStatusLayer
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetLayerID				GScreen_SetLayerID
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetLayerID				GScreen_GetLayerID
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetLayerStatus			GScreen_SetLayerStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetLayerStatus			GScreen_GetLayerStatus
	// レイヤ対応 <<
#endif /* _DISABLE_GLAYER_ */
#define GPLC_DATATRACE_XGA_GUIStateScreen_HoldImageData				GScreen_HoldImageData
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetImageData				GScreen_GetImageData
#define GPLC_DATATRACE_XGA_GUIStateScreen_CleanImageData			GScreen_CleanImageData
#define GPLC_DATATRACE_XGA_GUIStateScreen_Active					GScreen_Active
#ifndef OnActive_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnActive					GScreen_OnActive
#endif
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetActiveStatus			GScreen_SetActiveStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetActiveStatus			GScreen_GetActiveStatus
#define GPLC_DATATRACE_XGA_GUIStateScreen_CheckTransparentWindow	GScreen_CheckTransparentWindow
#define GPLC_DATATRACE_XGA_GUIStateScreen_AddBaseTimerControl		GScreen_AddBaseTimerControl	
#define GPLC_DATATRACE_XGA_GUIStateScreen_RemoveBaseTimerControl	GScreen_RemoveBaseTimerControl	
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnCreate					GScreen_OnCreate
#define GPLC_DATATRACE_XGA_GUIStateScreen_PreDelete					GScreen_PreDelete

#ifndef PreKeyPress_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_PreKeyPress				GScreen_PreKeyPress
#endif
#ifndef PreKeyRelease_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_PreKeyRelease				GScreen_PreKeyRelease
#endif
#ifndef OnUser_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnUser					GScreen_OnUser
#endif
#ifndef PrePress_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_PrePress					GScreen_PrePress
#endif
#ifndef PreRelease_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_PreRelease				GScreen_PreRelease
#endif
#ifndef PrePaint_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_PrePaint					GScreen_PrePaint
#endif
#ifndef OnTimer_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnTimer					GScreen_OnTimer
#endif
#ifndef OnUpdateDB_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnUpdateDB					GScreen_OnUpdateDB
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_	// 2006.03.20 マウス移動イベント対応>>
#ifndef OnMouseMove_USE
#define GPLC_DATATRACE_XGA_GUIStateScreen_OnMouseMove					GScreen_OnMouseMove
#endif
#endif /* _ENABLE_MOUSEMOVE_ */	// 2006.03.20 マウス移動イベント対応<<
#endif /* _DISABLE_POINTING_DEVICE_ */
#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GPLC_DATATRACE_XGA_GUIStateScreen_SetActiveCoordinate		GScreen_SetActiveCoordinate
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetActiveCoordinate		GScreen_GetActiveCoordinate
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetNumCoordinate		GScreen_GetNumCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#define	GPLC_DATATRACE_XGA_GUIStateScreen_OnRequestUpdataDB			GScreen_OnRequestUpdataDB
#define	GPLC_DATATRACE_XGA_GUIStateScreen_GetBaseTimerInterval			GScreen_GetBaseTimerInterval
#define GPLC_DATATRACE_XGA_GUIStateScreen_IsMousePointInBounds		GScreen_IsMousePointInBounds
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetReleaseType		GScreen_SetReleaseType
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetReleaseType		GScreen_GetReleaseType
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetLButtonPressObject	GScreen_SetLButtonPressObject
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetLButtonPressObject	GScreen_GetLButtonPressObject
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetPrevLButtonPressObject	GScreen_SetPrevLButtonPressObject
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetPrevLButtonPressObject	GScreen_GetPrevLButtonPressObject

#define GPLC_DATATRACE_XGA_GUIStateScreen_GetKeyPressObject			GScreen_GetKeyPressObject
#define GPLC_DATATRACE_XGA_GUIStateScreen_ChangeKeyPressObject		GScreen_ChangeKeyPressObject
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetDBChgMgr 		GScreen_GetDBChgMgr
#define GPLC_DATATRACE_XGA_GUIStateScreen_SetCursorType	GScreen_SetCursorType
#define GPLC_DATATRACE_XGA_GUIStateScreen_GetCursorType	GScreen_GetCursorType
//}}PROTECTED_METHOD

//{{UNDEF_OVERRIDE_CONDITION
#undef PreKeyPress_USE
#undef PreKeyRelease_USE
#undef OnUser_USE
#undef PrePress_USE
#undef PreRelease_USE
#undef PrePaint_USE
#undef OnTimer_USE
#undef OnUpdateDB_USE
#undef OnMouseMove_USE
//}}UNDEF_OVERRIDE_CONDITION
#ifdef __cplusplus
};
#endif

#endif /* _GPLC_DATATRACE_XGA_GUIStateSCREEN_H_ */
