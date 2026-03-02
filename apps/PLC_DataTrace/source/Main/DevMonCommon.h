/*
 * $(s)
 * ファイル名
 *			DevMonCommon.h
 *
 * 機能
 *			ﾃﾞﾊﾞｲｽﾓﾆﾀに関連する共通定義用ﾍｯﾀﾞﾌｧｲﾙ
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.00  ( 2008.07.23   向山       )
 *				- 新規作成
 *
 */


#include "gbasiccontrol.h"
#include "gtchar.h"
#include "gbutton.h"
/***
#include "gcheckbox.h"
***/
#include "glabel.h"
#include "glist.h"
#include "gpicture.h"
/***
#include "gprogressbar.h"
#include "gradiobutton.h"
***/
#include "gtextbox.h"
/***
#include "gtextboxex.h"
#include "gscrollbarex.h"
#include "ggrid.h"
***/
#include "gstatictext.h"
#include "GResource.h"

#include "StructDevMonForGen.h"
#ifndef NB_V1
#include "VlaEvnt.h"
#else
#include "VLA_WIN.h"
#endif

#define READ_DIRECT		0

/*---------------------------------------------------------------------------
    enum
----------------------------------------------------------------------------*/
/******************************************/
/***	ﾃﾞﾊﾞｲｽﾓﾆﾀ						***/
/******************************************/
/*登録ﾓﾆﾀ表示項目*/
enum {
	DEVMON_REGIST_ITEM_HOST = 0,
	DEVMON_REGIST_ITEM_MODE,
	DEVMON_REGIST_ITEM_CH,
	DEVMON_REGIST_ITEM_ADDR,
	DEVMON_REGIST_ITEM_FLG,
	DEVMON_REGIST_ITEM_HEX,
	DEVMON_REGIST_ITEM_BIN,
	DEVMON_REGIST_ITEM_STR,
	DEVMON_REGIST_ITEM_MAX
};

enum {
	REGIST_SELECT_INDEX_0 = 0,
	REGIST_SELECT_INDEX_1,
	REGIST_SELECT_INDEX_2,
	REGIST_SELECT_INDEX_3,
	REGIST_SELECT_INDEX_4,
	REGIST_SELECT_INDEX_5,
	REGIST_SELECT_INDEX_6,
	REGIST_SELECT_INDEX_7,
	REGIST_SELECT_INDEX_8,
	REGIST_SELECT_INDEX_9,
	REGIST_SELECT_INDEX_10,
	REGIST_SELECT_INDEX_11,
	REGIST_SELECT_INDEX_12,
	REGIST_SELECT_INDEX_13,
	REGIST_SELECT_INDEX_14,
	REGIST_SELECT_INDEX_15,
	REGIST_SELECT_INDEX_16,
	REGIST_SELECT_INDEX_17,
	REGIST_SELECT_INDEX_18,
	REGIST_SELECT_INDEX_19,
	REGIST_SELECT_INDEX_MAX
};

/*連続ﾓﾆﾀ表示項目*/
enum {
	DEVMON_CONT_ITEM_HOST = 0,
	DEVMON_CONT_ITEM_MODE,
	DEVMON_CONT_ITEM_DEV,
	DEVMON_CONT_ITEM_MAX
};

enum {
	DEVMON_CONT_DATA_ADDR = 0,
	DEVMON_CONT_DATA_VAL,
	DEVMON_CONT_DATA_STR,
	DEVMON_CONT_DATA_MAX
};

enum {
	CONT_SELECT_INDEX_0 = 0,
	CONT_SELECT_INDEX_1,
	CONT_SELECT_INDEX_MAX
};

/*故障表示項目*/
enum {
	DEVMON_ERRINFO_ITEM_HOST = 0,
	DEVMON_ERRINFO_ITEM_MODE,
	DEVMON_ERRINFO_ITEM_MAX
};

/*ｽｲｯﾁﾎﾞｯｸｽ表示項目*/
enum {
	DEVMON_SWBOX_ITEM_FILE = 0,
	DEVMON_SWBOX_ITEM_GROUP,
	DEVMON_SWBOX_ITEM_HOST,
	DEVMON_SWBOX_ITEM_MODE,
	DEVMON_SWBOX_ITEM_MAX
};

/*ｽｲｯﾁﾎﾞｯｸｽ-ﾌｧｲﾙ選択書込項目*/
enum {
	DEVMON_SWBOX_WRITE_FILE_NO = 0,
	DEVMON_SWBOX_WRITE_FILE_NAME,
	DEVMON_SWBOX_WRITE_FILE_MAX
};

/*ｽｲｯﾁﾎﾞｯｸｽ-ｸﾞﾙｰﾌﾟ選択書込項目*/
enum {
	DEVMON_SWBOX_WRITE_GROUP_NO = 0,
	DEVMON_SWBOX_WRITE_GROUP_NAME,
	DEVMON_SWBOX_WRITE_GROUP_MAX
};

/*ｽｲｯﾁﾎﾞｯｸｽ-表示ﾀｲﾌﾟ項目*/
enum {
	DEVMON_SWBOX_TYPE_NAME = 0,
	DEVMON_SWBOX_TYPE_PAGE,
	DEVMON_SWBOX_TYPE_ALL,
	DEVMON_SWBOX_TYPE_MAX
};

/*ｽｲｯﾁﾎﾞｯｸｽ-ﾓﾆﾀ結果項目*/
enum {
	DEVMON_SWBOX_DATA_DEV = 0,
	DEVMON_SWBOX_DATA_VAL,
	DEVMON_SWBOX_DATA_COMM,
	DEVMON_SWBOX_DATA_LIST_ADDR,
	DEVMON_SWBOX_DATA_LIST_COMM,
	DEVMON_SWBOX_DATA_LIST_COLOR,
	DEVMON_SWBOX_DATA_MAX
};

/*ﾓｰﾄﾞ変更項目*/
enum {
	DEVMON_MODE_RUN = 0,
	DEVMON_MODE_MONITOR,
	DEVMON_MODE_PROGRAM,
	DEVMON_MODE_MAX
};

/*ﾎｽﾄ選択項目*/
enum {
	DEVMON_HOST_ITEM_SELECT = 0,
	DEVMON_HOST_ITEM_NO,
	DEVMON_HOST_ITEM_NAME,
	DEVMON_HOST_ITEM_NET,
	DEVMON_HOST_ITEM_NODE,
	DEVMON_HOST_ITEM_MAX
};

/*---------------------------------------------------------------------------
	定数・defineの定義
----------------------------------------------------------------------------*/
/******************************************/
/***	ﾃﾞﾊﾞｲｽﾓﾆﾀ共通					***/
/******************************************/
#define DEVMON_CTRLID_TERMINATOR			0xFFFF	/*表示ｺﾝﾄﾛｰﾙIDﾃｰﾌﾞﾙﾀｰﾐﾈｰﾀ*/

#define TIMER_ID_DEVMON_REGIST				0x1001	/*登録ﾓﾆﾀﾀｲﾏID*/
#define TIMER_ID_DEVMON_CONTINUOUS			0x1002	/*連続ﾓﾆﾀﾀｲﾏID*/
#define TIMER_ID_DEVMON_ERRINFO				0x1003	/*故障情報ﾀｲﾏID*/
#define TIMER_ID_DEVMON_SWITCHBOX			0x1004	/*ｽｲｯﾁﾎﾞｯｸｽﾀｲﾏID*/
#define TIMER_INTERVAL_DEVMON_REGIST		200		/*登録ﾓﾆﾀﾀｲﾏｲﾝﾀｰﾊﾞﾙ		200ms*/
#define TIMER_INTERVAL_DEVMON_CONTINUOUS	600		/*連続ﾓﾆﾀﾀｲﾏｲﾝﾀｰﾊﾞﾙ		600ms*/
#define TIMER_INTERVAL_DEVMON_ERRINFO		1000	/*故障情報ﾀｲﾏｲﾝﾀｰﾊﾞﾙ	1000ms*/
#define TIMER_INTERVAL_DEVMON_SWITCHBOX		200		/*ｽｲｯﾁﾎﾞｯｸｽﾀｲﾏｲﾝﾀｰﾊﾞﾙ	200ms*/

#define DEVMON_WORD_VALUE_MAX				0xFFFF	/*WORD設定値最大*/
#define DEVMON_WORD_VALUE_MIN				0x0000	/*WORD設定値最小*/

/******************************************/
/***	登録ﾓﾆﾀ							***/
/******************************************/
#define REGIST_ITEM_LINE_NUM_MAX			32		/*登録ﾓﾆﾀ表示行数*/

/******************************************/
/***	連続ﾓﾆﾀ							***/
/******************************************/
#define CONT_ITEM_LINE_NUM_MAX				(DMON_100CNT_X / DMON_100_STEP_X)		/*連続ﾓﾆﾀ1項目表示行数(15行)*/

/******************************************/
/***	故障情報						***/
/******************************************/
#define ERRINFO_ITEM_NUM_MAX				40		/*故障情報表示最大数(40行)*/

/******************************************/
/***	ｽｲｯﾁﾎﾞｯｸｽ						***/
/******************************************/
#define SWBOX_ITEM_LINE_NUM_MAX				16		/*ｽｲｯﾁﾎﾞｯｸｽ1項目の表示行数(16行)*/

/*---------------------------------------------------------------------------
    構造体の定義
----------------------------------------------------------------------------*/
/******************************************/
/***	連続ﾓﾆﾀIDﾃｰﾌﾞﾙ					***/
/******************************************/
typedef	struct	_tagCONTDATA_ID_TABLE_X {
	WORD	wDev;
	WORD	wData;
	WORD	wStr;
} CONTDATA_ID_TABLE_X;

/******************************************/
/***	ｽｲｯﾁﾎﾞｯｸｽIDﾃｰﾌﾞﾙ				***/
/******************************************/
typedef	struct	_tagSWBOX_DATA_ID_TABLE {
	WORD	wCH;
	WORD	wVal;
	WORD	wComm;
	WORD	wState[MAX_WATCHMON];
	WORD	wData[MAX_WATCHMON];
} SWBOX_DATA_ID_TABLE;

/*---------------------------------------------------------------------------
	関数のプロトタイプ宣言
----------------------------------------------------------------------------*/
/**************************/
/***	DevMonCommon.c	***/
/**************************/
/*ﾃﾞﾊﾞｲｽﾓﾆﾀ初期化済みﾌﾗｸﾞ*/
void	setInitializeDevMon(bool bVal);
bool	getInitializeDevMon();

/*変更画面用ｴﾝﾄﾘNo.*/
void	setEntryNo(WORD wVal);
WORD	getEntryNo();

/******************************************/
/***	登録ﾓﾆﾀ							***/
/******************************************/
/*登録ﾓﾆﾀ数*/
WORD	getRegistMonCnt();
void	setRegistMonCnt(WORD wVal);
void	saveRegistMonCnt();
/*登録表示ｺﾝﾄﾛｰﾙ*/
void	setRegistItemPtr(void *pCtrl, WORD wLine, WORD wIndex);
void*	getRegistItemPtr(WORD wLine, WORD wIndex);

/******************************************/
/***	連続ﾓﾆﾀ							***/
/******************************************/
/*設定数*/
WORD	getContAddrCnt();
void	setContAddrCnt(WORD wVal);
void	saveContAddrCnt();
WORD	getContMonCnt();
void	setContMonCnt(WORD wVal);
void	saveContMonCnt();
WORD	getContStepCnt();
void	setContStepCnt(WORD wVal);
void	saveContStepCnt();

/*連続ﾓﾆﾀ表示項目ｺﾝﾄﾛｰﾙ*/
void	setContItemPtr(void *pCtrl, WORD wItem, WORD wIndex);
void*	getContItemPtr(WORD wItem, WORD wIndex);
/*連続ﾓﾆﾀ表示ﾃﾞｰﾀｺﾝﾄﾛｰﾙ*/
void	setContDevPtr(void *pCtrl, WORD wItem, WORD wLine);
void*	getContDevPtr(WORD wItem, WORD wLine);
void	setContDataPtr(void *pCtrl, WORD wItem, WORD wLine);
void*	getContDataPtr(WORD wItem, WORD wLine);
void	setContStrPtr(void *pCtrl, WORD wItem, WORD wLine);
void*	getContStrPtr(WORD wItem, WORD wLine);

void	ContJumpBtnOnRelease(void *pSelf, WORD wIndex);
void	ContScrollUpBtnOnRelease(void *pSelf, WORD wIndex);
void	ContScrollDownBtnOnRelease(void *pSelf, WORD wIndex);

/******************************************/
/***	故障情報						***/
/******************************************/
/*表示ｴﾗｰ最大数*/
WORD	getErrInfoMaxCnt();
WORD	getErrInfoTypeMax();

/*表示項目(ﾎｽﾄ、ﾓｰﾄﾞ)ｺﾝﾄﾛｰﾙ*/
void	setErrInfoItemPtr(void *pCtrl, WORD wIndex);
void*	getErrInfoItemPtr(WORD wIndex);
/*表示ﾃﾞｰﾀｺﾝﾄﾛｰﾙ*/
void	setErrInfoDataPtr(void *pCtrl, WORD wIndex);
void*	getErrInfoDataPtr(WORD wIndex);

void	ErrCancelBtnOnRelease(void *pSelf);

/******************************************/
/***	ｽｲｯﾁﾎﾞｯｸｽ						***/
/******************************************/
/*ﾓﾆﾀ数*/
WORD	getSWBoxMonCnt();
void	setSWBoxMonCnt(WORD wVal);
void	saveSWBoxMonCnt();

/*表示項目(ﾌｧｲﾙ、ｸﾞﾙｰﾌﾟ、ﾎｽﾄ、ﾓｰﾄﾞ)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxItemPtr(void *pCtrl, WORD wIndex);
void*	getSWBoxItemPtr(WORD wIndex);
/*表示ﾀｲﾌﾟ(ﾀｲﾌﾟ、ﾍﾟｰｼﾞ、全ﾊﾟｰｼﾞ数)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxTypePtr(void *pCtrl, WORD wIndex);
void*	getSWBoxTypePtr(WORD wIndex);
/*表示ﾃﾞｰﾀ(ﾁｬﾈﾙ)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxCHPtr(void *pCtrl, WORD wNo);
void*	getSWBoxCHPtr(WORD wNo);
/*表示ﾃﾞｰﾀ(値)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxValPtr(void *pCtrl, WORD wNo);
void*	getSWBoxValPtr(WORD wNo);
/*表示ﾃﾞｰﾀ(ｺﾒﾝﾄ)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxCommPtr(void *pCtrl, WORD wNo);
void*	getSWBoxCommPtr(WORD wNo);
/*表示ﾃﾞｰﾀ(ｱﾄﾞﾚｽ一覧)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxListAddrPtr(void *pCtrl, WORD wNo, WORD wLine);
void*	getSWBoxListAddrPtr(WORD wNo, WORD wLine);
/*表示ﾃﾞｰﾀ(ｺﾒﾝﾄ一覧)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxListCommPtr(void *pCtrl, WORD wNo, WORD wLine);
void*	getSWBoxListCommPtr(WORD wNo, WORD wLine);

void	SBXChangeMonitorTypeOnRelease(void *pSelf);
void	SBXFileListOnRelease(void *pSelf, WORD wScrNo);
void	SBXGroupListOnRelease(void *pSelf, WORD wScrNo);
void	SBXChangeStateOnRelease(void *pSelf, WORD wIndex);
void	SBXChangeValueOnRelease(void *pSelf, WORD wIndex, WORD wScrNo);
void	SBXScrollLeftOnRelease(void *pSelf);
void	SBXScrollRightOnRelease(void *pSelf);
void	SBXGroupCommentOnRelease(void *pSelf, WORD wScrNo);

/******************************************/
/***	ﾓｰﾄﾞ変更						***/
/******************************************/
void	ModeChangeBtnOnRelease(void *pSelf, WORD wItem);

/******************************************/
/***	ﾃﾞﾊﾞｲｽﾓﾆﾀ共通					***/
/******************************************/
short	InitializeDeviceMonitor();
void	TermDeviceMonitor();
void	ReleaseAllHostData(REGIST_HOST_INFO *pHost);
BOOL	ExtGetHostData(WORD, HOST*);

BOOL	RegistMonBtnOnRelease(void *pSelf, WORD wScrNo);
BOOL	ContMonBtnOnRelease(void *pSelf, WORD wScrNo);
BOOL	ErrorInfoBtnOnRelease(void *pSelf, WORD wScrNo);
BOOL	SwitchBoxBtnOnRelease(void *pSelf, WORD wScrNo);
BOOL	EndDevMonBtnOnRelease(void *pSelf, WORD wScrNo);

void	ChangeChannelValue(void *pSelf, WORD wIndex, WORD wScrNo);
void	InitializePanel(void *pSelf);
void	SelectHost(void *pSelf, WORD wIndex, WORD wScrNo);
void	SelectHostCont(void *pSelf, WORD wIndex, WORD wScrNo);
void	SelectMode(void *pSelf, WORD wIndex, WORD wScrNo);
void	SelectModeCont(void *pSelf, WORD wIndex, WORD wScrNo);
void	SelectChannel(void *pSelf, WORD wIndex, WORD wScrNo);
void	SelectChannelCont(void *pSelf, WORD wIndex, WORD wScrNo);

void	OnCreateDevMonProc(void *pSelf, WORD wScrNo);
void	PreDeleteDevMonProc(void *pSelf, WORD wScrNo);
void	OnTimerDevMonProc(void *pSelf, unsigned short usTimerID);
void	StartDevMonTimer(void *pSelf, WORD wScrNo);
void	StopDevMonTimer(void *pSelf, WORD wScrNo);

void	RegistTimerProc(void *pSelf);
void	ContinuousTimerProc(void *pSelf);
void	ErrInfoTimerProc(void *pSelf);
void	SwitchBoxTimerProc(void *pSelf);

void	TitleBarBtnOnRelease(void *pSelf);
void	CenteringPopup(void *pSelf);
WORD	ConvFlgStr2StrID(BYTE bStr);

#ifdef __cplusplus
extern "C" {
#endif

void	GetMessageCount(int *len, int *lines, GTCHAR* pszMsg);
void	EraseSpace(char *pszDst, char *pszSrc, short sMax);

#ifdef __cplusplus
};
#endif


