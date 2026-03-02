/*
 * $(s)
 * ファイル名
 *			ConfigDataTrace.c
 *
 * 機能
 *			ﾃﾞｰﾀﾄﾚｰｽｺﾝﾌｨｸﾞﾚｰｼｮﾝに関連する関数群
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
//#include <process.h>

#define _OPT_PROTOS
//#include <modes.h>

#include "genifa.h"
#include "gtchar.h"
#include "gprivate.h"

// #include "extfont.h"

#include "CommonDataTrace.h"

#include "LPRstart.h"
#include "CFfuncs.h"

#include "apt2api.h"

/*#define	CONFIGDATATRACE_DEBUG_TRACE	1	*////< エラー情報出力用
#if CONFIGDATATRACE_DEBUG_TRACE
#define CONFIG_DEBUG_TRACE printf
#else
#define CONFIG_DEBUG_TRACE noFunc
#endif

/*---------------------------------------------------------------------------
    ﾌﾟﾘﾌﾟﾛｾｯｻ
----------------------------------------------------------------------------*/
#ifndef NB_V1
#define SH_4
#define CPU_BIGEND
#endif

/***	ﾃﾞﾊﾞｯｸﾞ用	****/
//#define DEBUG_DUMP				1  ///< エラー情報出力用
#if DEBUG_DUMP
#define DEBUG_PRINT printf
#else
#define DEBUG_PRINT noFunc
#endif

/*---------------------------------------------------------------------------
	変数の定義
----------------------------------------------------------------------------*/
/*ｼｽﾃﾑ情報	*/
static	BYTE					gucLocale = LANGUAGE_J;
/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定情報	*/
static	DATATRACE_CONFIG		gstConfigData;
static	DATATRACE_CONFIG		gstTempConfigData;
static	BOOL					gbPLCReadData = FALSE;
static	WORD					gwCurFramePage = 0;
static	WORD					gwMaxHostOfPage = HOST_DISPCOUNT_MAX;
/*ｱﾄﾞﾚｽ設定ﾜｰｸﾊﾞｯﾌｧ		*/
static	ADDR_VARIABLE_INFO		gstAddrWork;
/*ﾄﾚｰｽﾃﾞｰﾀ読出日時*/
static	SYSTEMTIME				gstReadTime = {0};

/*起動時表示画面*/
static	WORD					gwInitializeScr = INITSCR_DATATRACE;

/*変数種別設定（変数名、FINSｺﾏﾝﾄﾞでの指定種別（ﾋﾞｯﾄ、ﾁｬﾈﾙ））*/
static ADDR_VARIABLE_TABLE		gstAddrVariableTable[] =
{
	{ADDRKIND_CIO,	"CIO",	ID_STRING00123,		0x30,	0xB0},
	{ADDRKIND_WR,	"WR",	ID_STRING00124,		0x31,	0xB1},
	{ADDRKIND_HR,	"HR",	ID_STRING00125,		0x32,	0xB2},
	{ADDRKIND_AR,	"AR",	ID_STRING00126,		0x33,	0xB3},
	{ADDRKIND_TU,	"TU",	ID_STRING00127,		0x09,	0x00},
	{ADDRKIND_TIM,	"TIM",	ID_STRING00171,		0x00,	0x89},
	{ADDRKIND_CU,	"CU",	ID_STRING00128,		0x09,	0x00},
	{ADDRKIND_CNT,	"CNT",	ID_STRING00172,		0x00,	0x89},
	{ADDRKIND_DM,	"DM",	ID_STRING00173,		0x02,	0x82},
	{ADDRKIND_EM,	"EM",	ID_STRING00174,		0x0A,	0x98},
	{ADDRKIND_EM0,	"EM0",	ID_STRING00175,		0x20,	0xA0},
	{ADDRKIND_EM1,	"EM1",	ID_STRING00176,		0x21,	0xA1},
	{ADDRKIND_EM2,	"EM2",	ID_STRING00177,		0x22,	0xA2},
	{ADDRKIND_EM3,	"EM3",	ID_STRING00178,		0x23,	0xA3},
	{ADDRKIND_EM4,	"EM4",	ID_STRING00179,		0x24,	0xA4},
	{ADDRKIND_EM5,	"EM5",	ID_STRING00180,		0x25,	0xA5},
	{ADDRKIND_EM6,	"EM6",	ID_STRING00181,		0x26,	0xA6},
	{ADDRKIND_EM7,	"EM7",	ID_STRING00182,		0x27,	0xA7},
	{ADDRKIND_EM8,	"EM8",	ID_STRING00183,		0x28,	0xA8},
	{ADDRKIND_EM9,	"EM9",	ID_STRING00184,		0x29,	0xA9},
	{ADDRKIND_EMA,	"EMA",	ID_STRING00185,		0x2A,	0xAA},
	{ADDRKIND_EMB,	"EMB",	ID_STRING00186,		0x2B,	0xAB},
	{ADDRKIND_EMC,	"EMC",	ID_STRING00187,		0x2C,	0xAC},
	{ADDRKIND_EMD,	"EMD",	ID_STRING00211,		0x2D,	0xAD},
	{ADDRKIND_EME,	"EME",	ID_STRING00212,		0x2E,	0xAE},
	{ADDRKIND_EMF,	"EMF",	ID_STRING00213,		0x2F,	0xAF},
	{ADDRKIND_EM10,	"EM10",	ID_STRING00214,		0xE0,	0x60},
	{ADDRKIND_EM11,	"EM11",	ID_STRING00215,		0xE1,	0x61},
	{ADDRKIND_EM12,	"EM12",	ID_STRING00216,		0xE2,	0x62},
	{ADDRKIND_EM13,	"EM13",	ID_STRING00217,		0xE3,	0x63},
	{ADDRKIND_EM14,	"EM14",	ID_STRING00218,		0xE4,	0x64},
	{ADDRKIND_EM15,	"EM15",	ID_STRING00219,		0xE5,	0x65},
	{ADDRKIND_EM16,	"EM16",	ID_STRING00220,		0xE6,	0x66},
	{ADDRKIND_EM17,	"EM17",	ID_STRING00221,		0xE7,	0x67},
	{ADDRKIND_EM18,	"EM18",	ID_STRING00222,		0xE8,	0x68},
	{ADDRKIND_CF,	"CF",	ID_STRING00129,		0x07,	0x00},
	{ADDRKIND_MAX,	NULL,	0xFFFF,				0x00,	0x00}
};

/*ﾄﾘｶﾞｱﾄﾞﾚｽに指定できる変数*/
static WORD	gwTriggerAddrSetting[] =
{
	ADDRKIND_CIO,	ADDRKIND_WR,	ADDRKIND_HR,	ADDRKIND_AR,
	ADDRKIND_TU,	ADDRKIND_CU,	ADDRKIND_MAX,
};
static WORD	gwTriggerAddrSettingCJ2[] =
{
	ADDRKIND_CIO,	ADDRKIND_WR,	ADDRKIND_HR,	ADDRKIND_AR,
	ADDRKIND_DM,	ADDRKIND_EM,	ADDRKIND_EM0,	ADDRKIND_EM1,
	ADDRKIND_EM2,	ADDRKIND_EM3,	ADDRKIND_EM4,	ADDRKIND_EM5,	
	ADDRKIND_EM6,	ADDRKIND_EM7,	ADDRKIND_EM8,	ADDRKIND_EM9,
	ADDRKIND_EMA,	ADDRKIND_EMB,	ADDRKIND_EMC,	ADDRKIND_EMD,
	ADDRKIND_EME,	ADDRKIND_EMF,	ADDRKIND_EM10,	ADDRKIND_EM11,
	ADDRKIND_EM12,	ADDRKIND_EM13,	ADDRKIND_EM14,	ADDRKIND_EM15,
	ADDRKIND_EM16,	ADDRKIND_EM17,	ADDRKIND_EM18,	ADDRKIND_TU,
	ADDRKIND_CU,	ADDRKIND_MAX,
};

/*接点ｱﾄﾞﾚｽに指定できる変数*/
static WORD	gwBitAddrSetting[] =
{
	ADDRKIND_CIO,	ADDRKIND_WR,	ADDRKIND_HR,	ADDRKIND_AR,
	ADDRKIND_TU,	ADDRKIND_CU,	ADDRKIND_CF,	ADDRKIND_MAX,
};
static WORD	gwBitAddrSettingCJ2[] =
{
	ADDRKIND_CIO,	ADDRKIND_WR,	ADDRKIND_HR,	ADDRKIND_AR,
	ADDRKIND_DM,	ADDRKIND_EM,	ADDRKIND_EM0,	ADDRKIND_EM1,
	ADDRKIND_EM2,	ADDRKIND_EM3,	ADDRKIND_EM4,	ADDRKIND_EM5,	
	ADDRKIND_EM6,	ADDRKIND_EM7,	ADDRKIND_EM8,	ADDRKIND_EM9,
	ADDRKIND_EMA,	ADDRKIND_EMB,	ADDRKIND_EMC,	ADDRKIND_EMD,
	ADDRKIND_EME,	ADDRKIND_EMF,	ADDRKIND_EM10,	ADDRKIND_EM11,
	ADDRKIND_EM12,	ADDRKIND_EM13,	ADDRKIND_EM14,	ADDRKIND_EM15,
	ADDRKIND_EM16,	ADDRKIND_EM17,	ADDRKIND_EM18,	ADDRKIND_TU,
	ADDRKIND_CU,	ADDRKIND_CF,	ADDRKIND_MAX,
};

/*接点にCFを選択した場合に指定できるｱﾄﾞﾚｽ*/
static WORD	gwCFAddr[] =
{
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 100, 101, 102, 103, 104, 113, 114, 0xFFFF
};

/*ﾁｬﾈﾙｱﾄﾞﾚｽに指定できる変数*/
static WORD	gwChannelAddrSetting[] =
{
	ADDRKIND_CIO,	ADDRKIND_WR,	ADDRKIND_HR,	ADDRKIND_AR,
	ADDRKIND_TIM,	ADDRKIND_CNT,	ADDRKIND_DM,	ADDRKIND_EM,
	ADDRKIND_EM0,	ADDRKIND_EM1,	ADDRKIND_EM2,	ADDRKIND_EM3,
	ADDRKIND_EM4,	ADDRKIND_EM5,	ADDRKIND_EM6,	ADDRKIND_EM7,
	ADDRKIND_EM8,	ADDRKIND_EM9,	ADDRKIND_EMA,	ADDRKIND_EMB,
	ADDRKIND_EMC,	ADDRKIND_MAX,
};
static WORD	gwChannelAddrSettingCJ2[] =
{
	ADDRKIND_CIO,	ADDRKIND_WR,	ADDRKIND_HR,	ADDRKIND_AR,
	ADDRKIND_TIM,	ADDRKIND_CNT,	ADDRKIND_DM,	ADDRKIND_EM,
	ADDRKIND_EM0,	ADDRKIND_EM1,	ADDRKIND_EM2,	ADDRKIND_EM3,
	ADDRKIND_EM4,	ADDRKIND_EM5,	ADDRKIND_EM6,	ADDRKIND_EM7,
	ADDRKIND_EM8,	ADDRKIND_EM9,	ADDRKIND_EMA,	ADDRKIND_EMB,
	ADDRKIND_EMC,	ADDRKIND_EMD,	ADDRKIND_EME,	ADDRKIND_EMF,
	ADDRKIND_EM10,	ADDRKIND_EM11,	ADDRKIND_EM12,	ADDRKIND_EM13,
	ADDRKIND_EM14,	ADDRKIND_EM15,	ADDRKIND_EM16,	ADDRKIND_EM17,
	ADDRKIND_EM18,	ADDRKIND_MAX,
};

static ITEM_VALUE_SCALE		gstDelayScaleTable[] =
{
	{-1999,	2000},			/*登録ﾁｬﾈﾙ数が 0 の場合	*/
	{-1332,	1333},			/*登録ﾁｬﾈﾙ数が 1 の場合	*/
	{-999,	1000},			/*登録ﾁｬﾈﾙ数が 2 の場合	*/
	{-799,	800},			/*登録ﾁｬﾈﾙ数が 3 の場合	*/
	{-665,	666},			/*登録ﾁｬﾈﾙ数が 4 の場合	*/
	{-570,	571},			/*登録ﾁｬﾈﾙ数が 5 の場合	*/
	{-499,	500},			/*登録ﾁｬﾈﾙ数が 6 の場合	*/
};
static ITEM_VALUE_SCALE		gstDelayScaleTableCJ2[] =
{
	{-32768,	32767},
	{-32768,	32767},
	{-32768,	32767},
	{-32768,	32767},
	{-32768,	32767},
	{-32768,	32767},
	{-32768,	32767},
};

static ITEM_VALUE_SCALE		gstSamplingScaleTable[] =
{
	{10,	2550},
};
static ITEM_VALUE_SCALE		gstSamplingScaleTableCJ2[] =
{
	{1,		2550},
};

static HOST_PLC_MOEL			gstHostPlcModelTable[] = 
{
	{PLC_MODEL_CJ1,	"CJ1",	3},		/*CJ1		*/
	{PLC_MODEL_CJ1,	"CS",	2},		/*CS		*/
	{PLC_MODEL_CJ2,	"CJ2",	3},		/*CJ2		*/
};
#define	HOST_PLC_MOEL_COUNT		(sizeof(gstHostPlcModelTable)/sizeof(HOST_PLC_MOEL))

static HOST_CPU_MOEL			gstHostCPUModelTable[] = 
{
#if 1			/* 2008/03/18 仕様書が間違っている？？？？？  */
	{CPU_MODEL_78,	"CPU68"},
	{CPU_MODEL_77,	"CPU67"},
	{CPU_MODEL_76,	"CPU66"},
	{CPU_MODEL_75,	"CPU65"},
	{CPU_MODEL_74,	"CPU64"},
#else
	{CPU_MODEL_78,	"CPU78"},
	{CPU_MODEL_77,	"CPU77"},
	{CPU_MODEL_76,	"CPU76"},
	{CPU_MODEL_75,	"CPU75"},
	{CPU_MODEL_74,	"CPU74"},
#endif
};
#define	HOST_CPU_MOEL_COUNT		(sizeof(gstHostCPUModelTable)/sizeof(HOST_CPU_MOEL))

static HOST_CPU_MEMSIZE		gstHostCPUMemSizeTable[] = 
{
	{CPU_MODEL_78,	32000,	0x18},
	{CPU_MODEL_77,	32000,	0x0E},
	{CPU_MODEL_76,	16000,	0x09},
	{CPU_MODEL_75,	8000,	0x03},
	{CPU_MODEL_74,	8000,	0x03},
	{CPU_MODEL_MAX,	4000,	0x00},		/*CJ1相当*/
};

static ERRIDTOSTRID_CONV_TABLE		gwErrorIDTable[] =
{
	{ERRID_NO_HOST,					ID_STRING00140},
	{ERRID_NO_ADDR,					ID_STRING00203},
	{ERRID_NOT_SUPPORT,				ID_STRING00136},
	{ERRID_SET_TRACEPARAM_ERR,		ID_STRING00141},
	{ERRID_READ_TRACEAREA_ERR,		ID_STRING00134},
	{ERRID_EXEC_TRACE_ERR,			ID_STRING00131},
	{ERRID_STOP_TRACE_ERR,			ID_STRING00132},
	{ERRID_TRIGGER_TRACE_ERR,		ID_STRING00133},
	{ERRID_READ_TRACE_ERR,			ID_STRING00135},
	{ERRID_ADDR_ADD_ERR,			ID_STRING00137},
	{ERRID_ADDR_DEL_SELECTED_ERR,	ID_STRING00138},
	{ERRID_SAVE_DATA_ERR,			ID_STRING00204},
	{ERRID_NO_READ_DATA_ERR,		ID_STRING00205},
	{ERRID_CF_OPEN_ERR,				ID_STRING00206},
	{ERRID_CF_WRITE_ERR,			ID_STRING00207},
	{ERRID_IOCOM_NOT_SUPPORT_ERR,	ID_STRING00208},
	{ERRID_IOCOM_READ_ERR,			ID_STRING00209},
	{ERRID_MEMORYCARD_OPEN_ERR,		ID_STRING00210},
	{ERRID_MAX,						0},
};

static ITEMTOSTRID_CONV_TABLE		gstItemConvTable[] =
{
	{CSV_ITEM_TRACE_PROPERTY,	ID_STRING00228},
	{CSV_ITEM_TRACE_MODE,		ID_STRING00229},
	{CSV_ITEM_READ_TIME,		ID_STRING00231},
	{CSV_ITEM_HOST,				ID_STRING00232},
	{CSV_ITEM_CPU,				ID_STRING00233},
	{CSV_ITEM_TRIGGER,			ID_STRING00234},
	{CSV_ITEM_TRIGGER_ADDR,		ID_STRING00067},
	{CSV_ITEM_TCFLG,			ID_STRING00235},
	{CSV_ITEM_EDGE,				ID_STRING00068},
	{CSV_ITEM_DELAY,			ID_STRING00069},
	{CSV_ITEM_SAMPLING,			ID_STRING00236},
	{CSV_ITEM_SAMP_KIND,		ID_STRING00072},
	{CSV_ITEM_DATA_SIZE,		ID_STRING00237},
	{CSV_ITEM_EMPTY_1,			DATATRACE_SELECT_INIT},
	{CSV_ITEM_TRACE_FORMAT,		ID_STRING00240},
	{CSV_ITEM_BIT_FORMAT,		ID_STRING00241},
	{CSV_ITEM_CHANNEL_FORMAT,	ID_STRING00244},
	{CSV_ITEM_EMPTY_2,			DATATRACE_SELECT_INIT},
	{CSV_ITEM_TRACE_DATA,		ID_STRING00245},
	{CSV_ITEM_SAMP_UNIT,		DATATRACE_SELECT_INIT},
	{CSV_ITEM_MAX,				DATATRACE_SELECT_INIT},
};

/*---------------------------------------------------------------------------
	WinDraw.c
----------------------------------------------------------------------------*/
// extern	DRW_CONTEXT_ID	drwctx;				/* Drawing context */
// extern	BLT_CONTEXT_ID	bctx_off;			/* Blt context src: dmap dst: dmap_offscreen */
// extern	BLT_CONTEXT_ID	bctx_mag;			/* BLT context src: dmap_offscreen dst: dmap */
// extern	GFX_DMAP		*dmap;				/* Visible drawmap */
// extern	GFX_DMAP		*dmap_offscreen;	/* Offscree drawmap */
// extern	GFX_VPORT_ID	vport;				/* Viewport ID */
extern	GFX_DEV_ID		gfxdev;				/* Graphics device ID */
// extern	GFX_PIXEL		winpix[];			/* Pixel values for default colors */

/*---------------------------------------------------------------------------
	関数の定義
----------------------------------------------------------------------------*/
void cpy_HOST_TABLE(void *pTo, void *pFrom);
void chg_HOST_TABLE(void *pBuf);

WORD GetCFAddrPLC2PDT(WORD wAddr);
WORD GetCFAddrPDT2PLC(WORD wAddr);

static	int	ConvWtoM(WCHAR *pwszSrc, char *pszDst, int nBuffSize);

#ifndef NB_V1 //暫定 ：ビルドが通らない、動かないため
/*VLA_msg.cpp*/
bool VLA_IsResetHost(int hostNo);
bool VLA_IsCJ2Host(int hostNo);
#endif


#ifdef __cplusplus
extern "C" {
#endif

/*FgwGenlib.h*/
int GetPrivateProfileString(
	const char*,			/*in :section,*/
	const char*,			/*in :entry,*/
	const char*,			/*in :defaultString,*/
	char *,				/*out:userbuf,*/
	int,				/*in :userbuflen,*/
	const char*			/*in :filename*/
);

#ifdef __cplusplus
};
#endif

/*---------------------------------------------------------------------------
	各設定ﾃﾞｰﾀの取得・保存
----------------------------------------------------------------------------*/
WORD	getErrStringID(WORD wErr)			{return(gwErrorIDTable[wErr].wStrID);		};
WORD	getItemNameToStringID(WORD wItem)	{return(gstItemConvTable[wItem].wStrID);	};

/*起動時表示画面*/
WORD	getInitializeScr()					{return(gwInitializeScr);};
void	setInitializeScr(WORD wNo)			{gwInitializeScr = wNo;};

WORD	getAddrTableKind(WORD wIndex)		{return(gstAddrVariableTable[wIndex].wDev);};		/*変数種別*/
char*	getAddrTableName(WORD wIndex)		{return(gstAddrVariableTable[wIndex].szName);};		/*変数名*/
WORD	getAddrTableID(WORD wIndex)			{return(gstAddrVariableTable[wIndex].wID);};		/*変数名文字列ID*/
WORD	getAddrTableBit(WORD wIndex)		{return(gstAddrVariableTable[wIndex].wBit);};		/*接点ｱﾄﾞﾚｽ種別*/
WORD	getAddrTableChannel(WORD wIndex)	{return(gstAddrVariableTable[wIndex].wChannel);};	/*ﾁｬﾈﾙｱﾄﾞﾚｽ種別*/

void	getReadTime(SYSTEMTIME *pstTime)	{*pstTime = gstReadTime;};
void	setReadTime(SYSTEMTIME stTime)		{gstReadTime = stTime;};
void	setNowTime()						{GetLocalTime(&gstReadTime);};

BYTE	getLocaleSetting()					{return(gucLocale);							};
void	setLocaleSetting(BYTE bVal)
{
	gucLocale = bVal;
	setWinEmuLocaleSetting(gucLocale);
};
void*	getConfigData()						{return((void*)&gstConfigData);				};
void*	getTempConfigData()					{return((void*)&gstTempConfigData);			};
void	SaveConfigData()					{memcpy(&gstTempConfigData, &gstConfigData, sizeof(DATATRACE_CONFIG));};
void	BackConfigData()
{
	/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報を元に戻す*/
	memcpy(&gstConfigData, &gstTempConfigData, sizeof(DATATRACE_CONFIG));
	/*ﾎｽﾄ情報再設定*/
	setSelectedHostNo(getSelectedHostNo());
};

WORD	getCurrentFramePage()				{return(gwCurFramePage);};
void	setCurrentFramePage(WORD wPage)		{gwCurFramePage = wPage;};

WORD	getCurrentCPUState()				{return(gstConfigData.wCPUState);			};
void	setCurrentCPUState(WORD wState)		{gstConfigData.wCPUState = wState;			};

WORD	getCurrentPDTState()				{return(gstConfigData.wDtataTraceState);		};
void	setCurrentPDTState(WORD wState)		{gstConfigData.wDtataTraceState = wState;	};

unsigned short	getInitializeConfigData()						{return(gstConfigData.unInitState);};
void			setInitializeConfigData(unsigned short unVal)	{gstConfigData.unInitState = unVal;};
BOOL	getReadConfigData()					{return(gbPLCReadData);						};
void	setReadConfigData(BOOL bVal)		{gbPLCReadData = bVal;						};

WORD	getTriggerEdge()					{return(gstConfigData.stTrigger.wEdge);		};
void	setTriggerEdge(WORD wVal)			{gstConfigData.stTrigger.wEdge = wVal;		};

short	getTriggerDelay()					{return(gstConfigData.stTrigger.nDelay);	};
void	setTriggerDelay(short nVal)			{gstConfigData.stTrigger.nDelay = nVal;		};

WORD	getStartSetting()					{return(gstConfigData.wStartSetting);		};
void	setStartSetting(WORD wVal)			{gstConfigData.wStartSetting = wVal;		};
void	setStartSettingDisable()			{setStartSetting(DATATRACE_SELECT_INIT);	};
BOOL	IsStartSettingEnable()
{
	if (DATATRACE_SELECT_INIT != getStartSetting())	{return(TRUE);	}
	else											{return(FALSE);	}
};

WORD	getTraceArea()						{return(gstConfigData.wTraceArea);			};
void	setTraceArea(WORD wVal)				{gstConfigData.wTraceArea = wVal;			};
void	setInitTraceArea()					{gstConfigData.wTraceArea = TRACEAREA_INIT;	};
WORD	getTraceBlock()						{return(gstConfigData.wTraceBlock);			};
void	setTraceBlock(WORD wVal)			{gstConfigData.wTraceBlock = wVal;			};
void	setInitTraceBlock()					{gstConfigData.wTraceBlock = TRACEBLOCK_INIT;};

WORD	getSamplingKind()					{return(gstConfigData.stSampling.wKind);	};
void	setSamplingKind(WORD wVal)			{gstConfigData.stSampling.wKind = wVal;		};

WORD	getSamplingInterval()				{return(gstConfigData.stSampling.wInterval);};
void	setSamplingInterval(WORD wVal)		{gstConfigData.stSampling.wInterval = wVal;	};

WORD	getHostCount()						{return(gstConfigData.stRegHost.wHostCount);};
void	setHostCount(WORD wVal)				{gstConfigData.stRegHost.wHostCount = wVal;	};
WORD	getSelectedHostNo()					{return(gstConfigData.stRegHost.wSelect);	};
void	setSelectedHostNo(WORD wVal)
{
	gstConfigData.stRegHost.wSelect = wVal;
	if ((DATATRACE_SELECT_INIT != wVal) && (getHostCount() > wVal)) {
		/*ﾎｽﾄの通信設定保存*/
		setUnitAddr(0);						/*ﾕﾆｯﾄNo.	*/
		setNodeAddr(getHostNode(wVal));		/*ﾉｰﾄﾞNo.	*/
		setNetAddr(getHostNet(wVal));		/*ﾈｯﾄﾜｰｸNo.	*/
		/*ﾄﾚｰｽﾒﾓﾘ割り当てｴﾘｱ初期化*/
		setInitTraceArea();
		/*ﾎｽﾄがｼﾘｱﾙかﾁｪｯｸ*/
#ifndef NB_V1 //暫定 ：ビルドが通らない、動かないため
		if (true == VLA_IsResetHost(getHostID(wVal))) {
			/*ﾎｽﾄがｼﾘｱﾙの場合、機種確認のため、機種名取得ｺﾏﾝﾄﾞで確認*/
			if (0 != setSelectedHostType(wVal)) {
				/*機種読み失敗時はCJ1とする*/
				initHostCPUName();
				setHostModel(PLC_MODEL_CJ1);
				setHostCPUModel(CPU_MODEL_MAX);
				setInitTraceBlock();				/*ﾄﾚｰｽﾌﾞﾛｯｸ数*/
			}
		}
		else {
			/*CJ2ﾁｪｯｸ*/
			if (true == VLA_IsCJ2Host(getHostID(wVal))) {
				/*CJ2ﾎｽﾄ*/
				initHostCPUName();
				setHostModel(PLC_MODEL_CJ2);
				setHostCPUModel(CPU_MODEL_MAX);
				setInitTraceBlock();				/*ﾄﾚｰｽﾌﾞﾛｯｸ数*/
			}
			else {
				/*CJ1ﾎｽﾄ*/
				initHostCPUName();
				setHostModel(PLC_MODEL_CJ1);
				setHostCPUModel(CPU_MODEL_MAX);
				setInitTraceBlock();				/*ﾄﾚｰｽﾌﾞﾛｯｸ数*/
			}
		}
#endif
	}
}

short	setSelectedHostType(WORD wVal)
{
	short	nRet = 0;
	/*引数ﾁｪｯｸ*/
	if ((DATATRACE_SELECT_INIT == wVal) || (getHostCount() <= wVal)) {
		nRet = -1;
	}
	else {
		/*機種取得*/
		char	szBuffer[DATATRACE_MAX_BUFF] = {0};
		if (0 == GetCPUNameCom(szBuffer)) {
			/*ﾎｽﾄの通信設定保存*/
			setUnitAddr(0);						/*ﾕﾆｯﾄNo.	*/
			setNodeAddr(getHostNode(wVal));		/*ﾉｰﾄﾞNo.	*/
			setNetAddr(getHostNet(wVal));		/*ﾈｯﾄﾜｰｸNo.	*/
			/*ﾄﾚｰｽﾒﾓﾘ割り当てｴﾘｱ初期化*/
			setInitTraceArea();
			/*機種名保存*/
			setHostCPUName(szBuffer);
			/*機種判別*/
			setHostModel(GetPlcModel(szBuffer));
			/*CJ2ﾁｪｯｸ*/
			if (PLC_MODEL_CJ2 == getHostModel()) {
				/*CPU機種判別*/
				setHostCPUModel(GetCPUModel(szBuffer));
				setTraceBlock(GetCPUMemSize(getHostCPUModel()) / TRACEDATA_1BLOCK_WORD);				/*ﾄﾚｰｽﾌﾞﾛｯｸ数*/
			}
			else {
				/*CJ1*/
				setHostCPUModel(CPU_MODEL_MAX);
				setInitTraceBlock();				/*ﾄﾚｰｽﾌﾞﾛｯｸ数*/
			}
		}
		else {
			nRet = -2;
		}
	}
	return(nRet);
}
/*機種名からPLC機種取得*/
WORD	GetPlcModel(char *pszPlc)
{
	WORD	i		= 0,
			wModel	= PLC_MODEL_CJ1;
	/*設定ﾃｰﾌﾞﾙ検索*/
	for (i = 0; i < HOST_PLC_MOEL_COUNT; i++) {
		DEBUG_PRINT("GetPlcModel pszPlc[%s],gstHostPlcModelTable[%d]:[%s]\n",pszPlc,i,gstHostPlcModelTable[i].szModel);
		if (0 == strncmp(pszPlc, gstHostPlcModelTable[i].szModel, gstHostPlcModelTable[i].wCompLen)) {
			wModel = gstHostPlcModelTable[i].wModel;
			break;
		}
	}
	DEBUG_PRINT("GetPlcModel wModel[%d]\n",wModel);
	return(wModel);
}
/*機種名からCPU機種取得*/
WORD	GetCPUModel(char *pszPlc)
{
	WORD	i		= 0,
			wModel	= CPU_MODEL_74;
	/*設定ﾃｰﾌﾞﾙ検索*/
	for (i = 0; i < HOST_CPU_MOEL_COUNT; i++) {
		DEBUG_PRINT("GetCPUModel pszPlc[%s],gstHostCPUModelTable[%d]:[%s]\n",pszPlc,i,gstHostCPUModelTable[i].szModel);
		if (NULL != strstr(pszPlc, gstHostCPUModelTable[i].szModel)) {
			wModel = gstHostCPUModelTable[i].wModel;
			break;
		}
	}
	DEBUG_PRINT("GetCPUModel wModel[%d]\n",wModel);
	return(wModel);
}
/*PLC機種からﾄﾚｰｽﾒﾓﾘｻｲｽﾞ取得*/
WORD	GetCPUMemSize(WORD wCPU)			{return(gstHostCPUMemSizeTable[wCPU].wSize);};
WORD	GetCPUMaxBank(WORD wCPU)			{return(gstHostCPUMemSizeTable[wCPU].wMaxBank);};

WORD	getTopHostNo()						{return(gstConfigData.stRegHost.wTop);		};
void	setTopHostNo(WORD wVal)				{gstConfigData.stRegHost.wTop = wVal;		};
BOOL	IncPageTopHost()
{
	WORD	wTemp = getTopHostNo(),
			wCount = getHostCount();
	if (wCount <= (wTemp + getMaxHostCountOfPage())) {
		return(FALSE);
	}
	else if ((wCount - (wTemp + getMaxHostCountOfPage())) < getMaxHostCountOfPage()) {
		setTopHostNo((wCount - getMaxHostCountOfPage()));
		return(TRUE);
	}
	else {
		setTopHostNo((wTemp + getMaxHostCountOfPage()));
		return(TRUE);
	}
};
BOOL	DecPageTopHost()
{
	WORD	wTemp = getTopHostNo();
	if (0 >= wTemp) {
		return(FALSE);
	}
	else if (wTemp >= getMaxHostCountOfPage()) {
		setTopHostNo((wTemp - getMaxHostCountOfPage()));
		return(TRUE);
	}
	else {
		setTopHostNo(0);
		return(TRUE);
	}
};
WORD	getHostID(WORD wIndex)
{
	if (NULL != gstConfigData.stRegHost.pstHostInfo) {
		if (getHostCount() >= (wIndex + 1)) {
			return(gstConfigData.stRegHost.pstHostInfo[wIndex].wHostID);
		}
	}
	return(DATATRACE_SELECT_INIT);
}
GTCHAR*	getHostName(WORD wIndex)
{
	if (NULL != gstConfigData.stRegHost.pstHostInfo) {
		if (getHostCount() > wIndex) {
			return(gstConfigData.stRegHost.pstHostInfo[wIndex].szHostName);
		}
	}
	return(NULL);
}
WORD	getHostNet(WORD wIndex)
{
	if (NULL != gstConfigData.stRegHost.pstHostInfo) {
		if (getHostCount() >= wIndex) {
			return(gstConfigData.stRegHost.pstHostInfo[wIndex].wNetwork);
		}
	}
	return(DATATRACE_SELECT_INIT);
}
WORD	getHostNode(WORD wIndex)
{
	if (NULL != gstConfigData.stRegHost.pstHostInfo) {
		if (getHostCount() >= wIndex) {
			return(gstConfigData.stRegHost.pstHostInfo[wIndex].wNode);
		}
	}
	return(DATATRACE_SELECT_INIT);
}
WORD	getMaxHostCountOfPage()				{return(gwMaxHostOfPage);};
void	setMaxHostCountOfPage(WORD wVal)	{gwMaxHostOfPage = wVal;};
WORD	getHostModel()						{return(gstConfigData.stRegHost.wModel);};
void	setHostModel(WORD wVal)				{gstConfigData.stRegHost.wModel = wVal;	};
WORD	getHostCPUModel()					{return(gstConfigData.stRegHost.wCPU);};
void	setHostCPUModel(WORD wVal)			{gstConfigData.stRegHost.wCPU = wVal;	};
char*	getHostCPUName()					{return(gstConfigData.stRegHost.szCPUName);};
void	setHostCPUName(char *pszName)		{strncpy(gstConfigData.stRegHost.szCPUName, pszName, CPU_NAME_MAX);	};
void	initHostCPUName()					{memset(gstConfigData.stRegHost.szCPUName, NULL, (CPU_NAME_MAX + 1));};

WORD*	getTriggerAddrSetting(void)
{
	WORD	*pwRet = NULL;
	switch (getHostModel()) {
	case PLC_MODEL_CJ1:
		pwRet = gwTriggerAddrSetting;
		break;
	case PLC_MODEL_CJ2:
	default:
		pwRet = gwTriggerAddrSettingCJ2;
		break;
	}
	return(pwRet);
}

WORD*	getBitAddrSetting(void)
{
	WORD	*pwRet = NULL;
	switch (getHostModel()) {
	case PLC_MODEL_CJ1:
		pwRet =gwBitAddrSetting;
		break;
	case PLC_MODEL_CJ2:
	default:
		pwRet = gwBitAddrSettingCJ2;
		break;
	}
	return(pwRet);
}

WORD*	getChannelAddrSetting(void)
{
	WORD	*pwRet = NULL;
	switch (getHostModel()) {
	case PLC_MODEL_CJ1:
		pwRet = gwChannelAddrSetting;
		break;
	case PLC_MODEL_CJ2:
	default:
		pwRet = gwChannelAddrSettingCJ2;
		break;
	}
	return(pwRet);
}

ITEM_VALUE_SCALE*	getDelayScaleTable(void)
{
	ITEM_VALUE_SCALE	*pRet = NULL;
	switch (getHostModel()) {
	case PLC_MODEL_CJ1:
		pRet = gstDelayScaleTable;
		break;
	case PLC_MODEL_CJ2:
	default:
		pRet = gstDelayScaleTableCJ2;
		break;
	}
	return(pRet);
}

ITEM_VALUE_SCALE*	getSamplingScaleTable(void)
{
	ITEM_VALUE_SCALE	*pRet = NULL;
	switch (getHostModel()) {
	case PLC_MODEL_CJ1:
		pRet = gstSamplingScaleTable;
		break;
	case PLC_MODEL_CJ2:
	default:
		pRet = gstSamplingScaleTableCJ2;
		break;
	}
	return(pRet);
}

WORD	getTriggerAddrSettingSize(void)
{
	WORD	wRet = NULL;
	switch (getHostModel()) {
	case PLC_MODEL_CJ1:
		wRet = sizeof(gwTriggerAddrSetting);
		break;
	case PLC_MODEL_CJ2:
	default:
		wRet = sizeof(gwTriggerAddrSettingCJ2);
		break;
	}
	return(wRet);
}

WORD	getBitAddrSettingSize(void)
{
	WORD	wRet = NULL;
	switch (getHostModel()) {
	case PLC_MODEL_CJ1:
		wRet = sizeof(gwBitAddrSetting);
		break;
	case PLC_MODEL_CJ2:
	default:
		wRet = sizeof(gwBitAddrSettingCJ2);
		break;
	}
	return(wRet);
}

WORD	getChannelAddrSettingSize(void)
{
	WORD	wRet = NULL;
	switch (getHostModel()) {
	case PLC_MODEL_CJ1:
		wRet = sizeof(gwChannelAddrSetting);
		break;
	case PLC_MODEL_CJ2:
	default:
		wRet = sizeof(gwChannelAddrSettingCJ2);
		break;
	}
	return(wRet);
}

/*---------------------------------------------------------------------------
	共通
----------------------------------------------------------------------------*/
/*
   @brief	ﾃｰﾌﾞﾙのｲﾝﾃﾞｯｸｽ取得
   @param	WORD *pwTable	：検索対象ﾃｰﾌﾞﾙ
   			WORD wTarget	：検索する値
   @return	なし
*/
WORD getTableOffset(WORD *pwTable, WORD wTarget)
{
	WORD	i, wRet = DATATRACE_SELECT_INIT;
	for (i = 0; pwTable[i] != ADDRKIND_MAX; i++) {
		if (wTarget == pwTable[i]) {
			wRet = i;
			break;
		}
	}
	return(wRet);
}

/*
   @brief	ﾜｰｸﾊﾞｯﾌｧのｱﾄﾞﾚｽ種別文字列ID取得
   @param	なし
   @return	なし
*/
WORD getAddrKindStrID()
{
	return(getAddrTableID(gstAddrWork.wKind));
}

/*
   @brief	ﾜｰｸﾊﾞｯﾌｧのｱﾄﾞﾚｽ種別文字列ID取得
   @param	なし
   @return	なし
*/
GTCHAR*	getAddrKindName()
{
	return(GRCLoadString(getAddrTableID(getAddrKind())));
}

/*
   @brief	ﾜｰｸﾊﾞｯﾌｧのｱﾄﾞﾚｽ番号取得
   @param	なし
   @return	なし
*/
WORD getAddrKind()
{
	return(gstAddrWork.wKind);
}

/*
   @brief	ﾜｰｸﾊﾞｯﾌｧのｱﾄﾞﾚｽ番号取得
   @param	なし
   @return	なし
*/
void setAddrKind(WORD wKind)
{
	gstAddrWork.wKind = wKind;
}

/*
   @brief	ﾜｰｸﾊﾞｯﾌｧのｱﾄﾞﾚｽ番号取得
   @param	なし
   @return	なし
*/
WORD getAddrNo()
{
	return(gstAddrWork.wAddr);
}

/*
   @brief	ﾜｰｸﾊﾞｯﾌｧにｱﾄﾞﾚｽ番号設定
   @param	なし
   @return	なし
*/
void setAddrNo(WORD wVal)
{
	gstAddrWork.wAddr = wVal;
}

/*
   @brief	ﾜｰｸﾊﾞｯﾌｧのｱﾄﾞﾚｽﾋﾞｯﾄ位置取得
   @param	なし
   @return	なし
*/
WORD getAddrBitPos()
{
	return(gstAddrWork.wBit);
}

/*
   @brief	ﾜｰｸﾊﾞｯﾌｧにｱﾄﾞﾚｽﾋﾞｯﾄ位置設定
   @param	なし
   @return	なし
*/
void setAddrBitPos(WORD wVal)
{
	gstAddrWork.wBit = wVal;
}

/*
   @brief	ﾜｰｸﾊﾞｯﾌｧ初期化
   @param	なし
   @return	なし
*/
void	InitializeWorkAddr()
{
	memset(&gstAddrWork, '\0', sizeof(ADDR_VARIABLE_INFO));
	gstAddrWork.wKind	= ADDRKIND_CIO;
	gstAddrWork.wAddr	= 0;
	gstAddrWork.wBit	= 0;
}

BOOL	IsTUAddr()
{
	if (ADDRKIND_TU == gstAddrWork.wKind) {
		return TRUE;
	}
	else {
		return FALSE;
	}
}

BOOL	IsCUAddr()
{
	if (ADDRKIND_CU == gstAddrWork.wKind) {
		return TRUE;
	}
	else {
		return FALSE;
	}
}

BOOL	IsCFAddr()
{
	if (ADDRKIND_CF == gstAddrWork.wKind) {
		return TRUE;
	}
	else {
		return FALSE;
	}
}

WORD	getCFAddrCount(void)
{
	return((sizeof(gwCFAddr) / sizeof(WORD)));
}

WORD	getCFAddr(WORD wIndex)
{
	return(gwCFAddr[wIndex]);
}

WORD	SearchCFAddr(WORD wAddr)
{
	WORD	i;
	for (i = 0; i < getCFAddrCount(); i++) {
		if (wAddr == getCFAddr(i)) {
			return(i);
		}
	}
	/*見つからなければ先頭を返す*/
	return(0);
}

/*---------------------------------------------------------------------------
	ﾄﾘｶﾞ編集
----------------------------------------------------------------------------*/
WORD	getTriggerAddrKind()				{return(gstConfigData.stTrigger.stAddr.wKind);}
void	setTriggerAddrKind(WORD wVal)		{gstConfigData.stTrigger.stAddr.wKind = wVal;}
WORD	getTriggerAddrNo()					{return(gstConfigData.stTrigger.stAddr.wAddr);}
void	setTriggerAddrNo(WORD wVal)			{gstConfigData.stTrigger.stAddr.wAddr = wVal;}
WORD	getTriggerAddrBitPos()				{return(gstConfigData.stTrigger.stAddr.wBit);}
void	setTriggerAddrBitPos(WORD wVal)		{gstConfigData.stTrigger.stAddr.wBit = wVal;}

/*
   @brief	選択されたﾄﾘｶﾞｱﾄﾞﾚｽ情報をﾜｰｸﾊﾞｯﾌｧにｺﾋﾟｰする
   @param	なし
   @return	なし
*/
void CopySelectedTriggerAddr()
{
	/*ﾜｰｸﾊﾞｯﾌｧ初期化*/
	memset(&gstAddrWork, '\0', sizeof(ADDR_VARIABLE_INFO));
	gstAddrWork.wKind = DATATRACE_SELECT_INIT;
	/*選択ｱﾄﾞﾚｽ情報をﾜｰｸﾊﾞｯﾌｧにｺﾋﾟｰ*/
	memcpy(&gstAddrWork, &gstConfigData.stTrigger.stAddr, sizeof(ADDR_VARIABLE_INFO));
}

/*
   @brief	選択されたﾄﾘｶﾞｱﾄﾞﾚｽ情報をｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報に保存する
   @param	なし
   @return	なし
*/
void SaveSelectedTriggerAddr()
{
	/*保存先ﾊﾞｯﾌｧ初期化*/
	memset(&gstConfigData.stTrigger.stAddr, '\0', sizeof(ADDR_VARIABLE_INFO));
	/*選択ｱﾄﾞﾚｽ情報をﾜｰｸﾊﾞｯﾌｧにｺﾋﾟｰ*/
	memcpy(&gstConfigData.stTrigger.stAddr, &gstAddrWork, sizeof(ADDR_VARIABLE_INFO));
}

/*
   @brief	ﾄﾘｶﾞｱﾄﾞﾚｽ種別ｲﾝｸﾘﾒﾝﾄ
   @param	なし
   @return	なし
*/
void IncTriggerAddrKind()
{
	WORD	widx = 0;
	/*選択ｱﾄﾞﾚｽ種別ｲﾝﾃﾞｯｸｽ取得*/
	widx = getTableOffset(getTriggerAddrSetting(), gstAddrWork.wKind);
	/*選択ｱﾄﾞﾚｽ種別ｲﾝｸﾘﾒﾝﾄ*/
	widx += 1;
	if ((getTriggerAddrSetting())[widx] == ADDRKIND_MAX) {
		widx = 0;
	}
	gstAddrWork.wKind = (getTriggerAddrSetting())[widx];
}

/*
   @brief	ﾄﾘｶﾞｱﾄﾞﾚｽ種別ﾃﾞｸﾘﾒﾝﾄ
   @param	なし
   @return	なし
*/
void DecTriggerAddrKind()
{
	WORD	widx = 0;
	/*選択ｱﾄﾞﾚｽ種別ｲﾝﾃﾞｯｸｽ取得*/
	widx = getTableOffset(getTriggerAddrSetting(), gstAddrWork.wKind);
	/*選択ｱﾄﾞﾚｽ種別ﾃﾞｸﾘﾒﾝﾄ*/
	if (0 == widx) {
		widx = (getTriggerAddrSettingSize() / sizeof(WORD)) - 2;	/*配列の最後がﾀｰﾐﾈｰﾀだから-2する*/
	}
	else {
		widx -= 1;
	}
	gstAddrWork.wKind = (getTriggerAddrSetting())[widx];
}

#define DELAY_SCALE_BY_TRACEPARAM

/*
   @brief	ﾄﾚｰｽﾒﾓﾘ割り当てｴﾘｱにEMﾒﾓﾘが使用されているか判断する
   			機種がCJ2の場合にのみ使用すること
   @param	WORD	wArea	I:ﾄﾚｰｽﾊﾟﾗﾒｰﾀの割り当てｴﾘｱ
   @return	TRUE:	EM使用
   			FALSE:	ﾄﾚｰｽﾒﾓﾘ
*/
BOOL	IsTraceMemoryUseEM(WORD wArea)
{
	if (TRACEAREA_INIT == wArea) {	/*0xFFFFがﾄﾚｰｽﾒﾓﾘ*/
		return(FALSE);
	}
	else {
		return(TRUE);				/*0x0000～0x001FがEM*/
	}
}

/*
   @brief	ﾃﾞｨﾚｲの範囲を取得する
   @param	short	*psMax	:O:最大値
   			short	*psMin	:O:最小値
   @return	なし
*/
void	GetDelayScale(short *psMin, short *psMax)
{
	/*範囲取得*/
	/*機種ﾁｪｯｸ*/
	if (PLC_MODEL_CJ2 != getHostModel()) {			/*CJ2以外*/
		if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
			*psMin = (getDelayScaleTable())[getChannelAddrCount()].sMin;
			*psMax = (getDelayScaleTable())[getChannelAddrCount()].sMax;
		}
		else {											/*2WORD*/
			*psMin = (getDelayScaleTable())[(getChannelAddrCount() * 2)].sMin;
			*psMax = (getDelayScaleTable())[(getChannelAddrCount() * 2)].sMax;
		}
	}
	else {											/*CJ2*/
#ifdef DELAY_SCALE_BY_TRACEPARAM
		/*ひとまず設定範囲を固定で設定*/
		*psMin = (getDelayScaleTable())[getChannelAddrCount()].sMin;
		*psMax = (getDelayScaleTable())[getChannelAddrCount()].sMax;
		/*機種読み*/
		int		nRet = 0;
		char	szBuffer[DATATRACE_MAX_BUFF] = {0};
		nRet = GetCPUNameCom(szBuffer);
		if (0 != nRet) {
			return;
		}
		/*CPU機種判別*/
		setHostCPUModel(GetCPUModel(szBuffer));
		/*ﾄﾚｰｽﾊﾟﾗﾒｰﾀ読出*/
		BYTE	bParam[DATATRACE_MAX_BUFF] = {0};
		/*ﾄﾚｰｽﾊﾟﾗﾒｰﾀ読出*/
		nRet = ReadTraceParamComCJ2(bParam);
		if (0 != nRet) {
			return;
		}
		/*ﾚｽﾎﾟﾝｽから各ﾊﾟﾗﾒｰﾀ取得*/
		WORD	wArea = 0, wPrmBlockNum = 0;
		WORD	wCHNum = 0;
		DWORD	dwAmari = 0, dwAllMem = 0, dwRecSize = 0, dwSamp = 0;
		short	sSamp = 0;
		/*ﾁｬﾈﾙ数取得*/
		if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
			wCHNum = getChannelAddrCount();
		}
		else {											/*2WORD*/
			wCHNum = getChannelAddrCount() * 2;
		}
		/*ﾄﾚｰｽｴﾘｱ割り当てｴﾘｱ取得*/
		memcpy(&wArea, &bParam[4 + 60], sizeof(WORD));
		/*ﾚｽﾎﾟﾝｽから読出ﾌﾞﾛｯｸ数取得*/
		memcpy(&wPrmBlockNum, &bParam[4 + 62], sizeof(WORD));
		/*割り当てｴﾘｱ別にﾄﾚｰｽﾒﾓﾘｻｲｽﾞ取得*/
		if (IsTraceMemoryUseEM(wArea)) {
			WORD	wMaxBank = GetCPUMaxBank(getHostCPUModel());
			/*EM使用より、EM数からﾄﾚｰｽﾒﾓﾘ量取得*/
			dwAllMem = (DWORD)(TRACEDATA_CJ2_1BANK_WORD * (wMaxBank - wArea + 1));
		}
		else {
			if (wPrmBlockNum <= 0) {			/* ﾄﾚｰｽﾌﾞﾛｯｸ数なし */
				return;
			}
			/*ﾌﾞﾛｯｸ数からﾄﾚｰｽﾒﾓﾘ量取得*/
			dwAllMem = (DWORD)(TRACEDATA_1BLOCK_WORD * wPrmBlockNum);
		}
		/*ﾚｺｰﾄﾞｻｲｽﾞ取得*/
		dwRecSize = (DWORD)(4 + 2 + wCHNum);	/*4(4は予約)+接点数(2WORD固定)+ﾁｬﾈﾙ数*/
		/*ﾚｺｰﾄﾞ数での端数取得*/
		dwAmari = dwAllMem % dwRecSize;
		/*現在の設定でのｻﾝﾌﾟﾘﾝｸﾞ数取得*/
		dwSamp = (dwAllMem - dwAmari) / dwRecSize;
		if (dwSamp >= (DWORD)((getDelayScaleTable())[getChannelAddrCount()].sMax)) {
			/*設定範囲取得*/
			*psMin = (getDelayScaleTable())[getChannelAddrCount()].sMin;
			*psMax = (getDelayScaleTable())[getChannelAddrCount()].sMax;
		}
		else {
			sSamp = (short)dwSamp;
			/*設定範囲取得*/
			*psMin = sSamp * (-1);
			*psMax = sSamp;
		}
#else	/*#ifdef DELAY_SCALE_BY_TRACEPARAM*/
		/*設定範囲固定(-32768～32767)*/
		*psMin = (getDelayScaleTable())[getChannelAddrCount()].sMin;
		*psMax = (getDelayScaleTable())[getChannelAddrCount()].sMax;
#endif	/*#ifdef DELAY_SCALE_BY_TRACEPARAM*/
	}
}

/*
   @brief	ｻﾝﾌﾟﾘﾝｸﾞの範囲を取得する
   @param	short	*psMax	:O:最大値
   			short	*psMin	:O:最小値
   @return	なし
*/
void	GetSamplingScale(short *psMin, short *psMax)
{
	/*範囲取得*/
	*psMin = (getSamplingScaleTable())[0].sMin;
	*psMax = (getSamplingScaleTable())[0].sMax;
}


/*---------------------------------------------------------------------------
	接点ｱﾄﾞﾚｽ編集
----------------------------------------------------------------------------*/
WORD	getBitAddrKind(WORD wIndex)					{return(gstConfigData.stBitAddr.stAddr[wIndex].wKind);}
void	setBitAddrKind(WORD wIndex, WORD wVal)		{gstConfigData.stBitAddr.stAddr[wIndex].wKind = wVal;}
WORD	getBitAddrNo(WORD wIndex)					{return(gstConfigData.stBitAddr.stAddr[wIndex].wAddr);}
void	setBitAddrNo(WORD wIndex, WORD wVal)		{gstConfigData.stBitAddr.stAddr[wIndex].wAddr = wVal;}
WORD	getBitAddrBitPos(WORD wIndex)				{return(gstConfigData.stBitAddr.stAddr[wIndex].wBit);}
void	setBitAddrBitPos(WORD wIndex, WORD wVal)	{gstConfigData.stBitAddr.stAddr[wIndex].wBit = wVal;}

/*
   @brief	選択された接点ｱﾄﾞﾚｽ情報をﾜｰｸﾊﾞｯﾌｧにｺﾋﾟｰする
   @param	WORD	wIndex	：指定ﾊﾞｯﾌｧのｲﾝﾃﾞｯｸｽ
   @return	なし
*/
void CopySelectedBitAddr(WORD wIndex)
{
	/*ﾜｰｸﾊﾞｯﾌｧ初期化*/
	memset(&gstAddrWork, '\0', sizeof(ADDR_VARIABLE_INFO));
	gstAddrWork.wKind = DATATRACE_SELECT_INIT;
	/*選択ｱﾄﾞﾚｽ情報をﾜｰｸﾊﾞｯﾌｧにｺﾋﾟｰ*/
	memcpy(&gstAddrWork, &gstConfigData.stBitAddr.stAddr[wIndex], sizeof(ADDR_VARIABLE_INFO));
}

/*
   @brief	選択された接点ｱﾄﾞﾚｽ情報をｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報に保存する
   @param	WORD	wIndex	：指定ﾊﾞｯﾌｧのｲﾝﾃﾞｯｸｽ
   @return	なし
*/
void SaveSelectedBitAddr(WORD wIndex)
{
	/*保存先ﾊﾞｯﾌｧ初期化*/
	memset(&gstConfigData.stBitAddr.stAddr[wIndex], '\0', sizeof(ADDR_VARIABLE_INFO));
	/*選択ｱﾄﾞﾚｽ情報をﾜｰｸﾊﾞｯﾌｧにｺﾋﾟｰ*/
	memcpy(&gstConfigData.stBitAddr.stAddr[wIndex], &gstAddrWork, sizeof(ADDR_VARIABLE_INFO));
}

/*
   @brief	接点ｱﾄﾞﾚｽｲﾝｸﾘﾒﾝﾄ
   @param	なし
   @return	なし
*/
void IncBitAddrKind()
{
	WORD	widx = 0;
	/*選択ｱﾄﾞﾚｽ種別ｲﾝﾃﾞｯｸｽ取得*/
	widx = getTableOffset(getBitAddrSetting(), gstAddrWork.wKind);
	/*選択ｱﾄﾞﾚｽ種別ｲﾝｸﾘﾒﾝﾄ*/
	widx += 1;
	if ((getBitAddrSetting())[widx] == ADDRKIND_MAX) {
		widx = 0;
	}
	gstAddrWork.wKind = (getBitAddrSetting())[widx];
}

/*
   @brief	接点ｱﾄﾞﾚｽﾃﾞｸﾘﾒﾝﾄ
   @param	なし
   @return	なし
*/
void DecBitAddrKind()
{
	WORD	widx = 0;
	/*選択ｱﾄﾞﾚｽ種別ｲﾝﾃﾞｯｸｽ取得*/
	widx = getTableOffset(getBitAddrSetting(), gstAddrWork.wKind);
	/*選択ｱﾄﾞﾚｽ種別ﾃﾞｸﾘﾒﾝﾄ*/
	if (0 == widx) {
		widx = (getBitAddrSettingSize() / sizeof(WORD)) - 2;	/*配列の最後がﾀｰﾐﾈｰﾀだから-2する*/
	}
	else {
		widx -= 1;
	}
	gstAddrWork.wKind = (getBitAddrSetting())[widx];
}

/*
   @brief	空き接点ｱﾄﾞﾚｽ検索
   @param	なし
   @return	0xFFFF		：設定なし
   			0xFFFF以外	：空きｲﾝﾃﾞｯｸｽ
*/
WORD SearchEmptyBitAddr()
{
	WORD	widx = DATATRACE_SELECT_INIT,
			i;;
	if (getInitializeConfigData()) {
		for (i = 0; i < getBitAddrMaxCount(); i++) {
			if (0 != gstConfigData.stBitAddr.stAddr[i].wKind) {
				widx = i;
				break;
			}
		}
	}
	return(widx);
}

/*
   @brief	指定ｱﾄﾞﾚｽ設定初期化
   @param	WORD	wIndex	：指定ﾊﾞｯﾌｧのｲﾝﾃﾞｯｸｽ
   @return	なし
*/
void InitializeBitAddr(WORD wIndex)
{
	memset(&gstConfigData.stBitAddr.stAddr[wIndex], '\0', sizeof(ADDR_VARIABLE_INFO));
	gstConfigData.stBitAddr.stAddr[wIndex].wKind	= ADDRKIND_CIO;
	gstConfigData.stBitAddr.stAddr[wIndex].wAddr	= 0;
	gstConfigData.stBitAddr.stAddr[wIndex].wBit		= 0;
}

/*
   @brief	ｱﾄﾞﾚｽ設定ﾃﾞｰﾀを1つ前詰めする
   @param	WORD	wIndex	：ずらす元ｱﾄﾞﾚｽｲﾝﾃﾞｯｸｽ
   @return	なし
*/
void SlideBitAddrBuffer(WORD wIndex)
{
	/*ﾊﾞｯﾌｧ前詰め*/
	if ((wIndex + 1) < getBitAddrCount()) {
		memcpy(
				&gstConfigData.stBitAddr.stAddr[wIndex],
				&gstConfigData.stBitAddr.stAddr[wIndex + 1],
				sizeof(ADDR_VARIABLE_INFO) * (getBitAddrCount() - (wIndex + 1))
				);
	}
	/*終端ｸﾘｱ*/
	InitializeBitAddr((getBitAddrCount() - 1));
	/*登録数ﾃﾞｸﾘﾒﾝﾄ*/
	setBitAddrCount((getBitAddrCount() - 1));
}

WORD	getSelectedBitAddr()				{return(gstConfigData.stBitAddr.wSelect);		};
void	setSelectedBitAddr(WORD wVal)		{gstConfigData.stBitAddr.wSelect = wVal;		};
WORD	getBitAddrCount()					{return(gstConfigData.stBitAddr.wAddrCount);	};
void	setBitAddrCount(WORD wVal)			{gstConfigData.stBitAddr.wAddrCount = wVal;		};
WORD	getBitAddrMaxCount()				{return(BIT_ADDR_COUNT_MAX);					};

WORD	getBitAddrKindFromList(WORD wIndex)		{return(gstConfigData.stBitAddr.stAddr[wIndex].wKind);					};
GTCHAR*	getBitAddrKindNameFromList(WORD wIndex)	{return(GRCLoadString(getAddrTableID(getBitAddrKindFromList(wIndex))));	};
WORD	getBitAddrNoFromList(WORD wIndex)		{return(gstConfigData.stBitAddr.stAddr[wIndex].wAddr);					};
WORD	getBitAddrBitPosFromList(WORD wIndex)	{return(gstConfigData.stBitAddr.stAddr[wIndex].wBit);					};

/*---------------------------------------------------------------------------
	ﾁｬﾈﾙｱﾄﾞﾚｽ編集
----------------------------------------------------------------------------*/
WORD	getChannelAddrKind(WORD wIndex)					{return(gstConfigData.stChannelAddr.stAddr[wIndex].wKind);}
void	setChannelAddrKind(WORD wIndex, WORD wVal)		{gstConfigData.stChannelAddr.stAddr[wIndex].wKind = wVal;}
WORD	getChannelAddrNo(WORD wIndex)					{return(gstConfigData.stChannelAddr.stAddr[wIndex].wAddr);}
void	setChannelAddrNo(WORD wIndex, WORD wVal)		{gstConfigData.stChannelAddr.stAddr[wIndex].wAddr = wVal;}

/*
   @brief	選択されたﾁｬﾈﾙｱﾄﾞﾚｽ情報をﾜｰｸﾊﾞｯﾌｧにｺﾋﾟｰする
   @param	なし
   @return	なし
*/
void CopySelectedChannelAddr(WORD wIndex)
{
	/*ﾜｰｸﾊﾞｯﾌｧ初期化*/
	memset(&gstAddrWork, '\0', sizeof(ADDR_VARIABLE_INFO));
	gstAddrWork.wKind = DATATRACE_SELECT_INIT;
	/*選択ｱﾄﾞﾚｽ情報をﾜｰｸﾊﾞｯﾌｧにｺﾋﾟｰ*/
	memcpy(&gstAddrWork, &gstConfigData.stChannelAddr.stAddr[wIndex], sizeof(ADDR_VARIABLE_INFO));
}

/*
   @brief	選択された接点ｱﾄﾞﾚｽ情報をｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報に保存する
   @param	なし
   @return	なし
*/
void SaveSelectedChannelAddr(WORD wIndex)
{
	/*保存先ﾊﾞｯﾌｧ初期化*/
	memset(&gstConfigData.stChannelAddr.stAddr[wIndex], '\0', sizeof(ADDR_VARIABLE_INFO));
	/*選択ｱﾄﾞﾚｽ情報をﾜｰｸﾊﾞｯﾌｧにｺﾋﾟｰ*/
	memcpy(&gstConfigData.stChannelAddr.stAddr[wIndex], &gstAddrWork, sizeof(ADDR_VARIABLE_INFO));
}

/*
   @brief	ﾁｬﾈﾙｱﾄﾞﾚｽｲﾝｸﾘﾒﾝﾄ
   @param	なし
   @return	なし
*/
void IncChannelAddrKind()
{
	WORD	widx = 0;
	/*選択ｱﾄﾞﾚｽ種別ｲﾝﾃﾞｯｸｽ取得*/
	widx = getTableOffset(getChannelAddrSetting(), gstAddrWork.wKind);
	/*選択ｱﾄﾞﾚｽ種別ｲﾝｸﾘﾒﾝﾄ*/
	widx += 1;
	if ((getChannelAddrSetting())[widx] == ADDRKIND_MAX) {
		widx = 0;
	}
	gstAddrWork.wKind = (getChannelAddrSetting())[widx];
}

/*
   @brief	ﾁｬﾈﾙｱﾄﾞﾚｽﾃﾞｸﾘﾒﾝﾄ
   @param	なし
   @return	なし
*/
void DecChannelAddrKind()
{
	WORD	widx = 0;
	/*選択ｱﾄﾞﾚｽ種別ｲﾝﾃﾞｯｸｽ取得*/
	widx = getTableOffset(getChannelAddrSetting(), gstAddrWork.wKind);
	/*選択ｱﾄﾞﾚｽ種別ﾃﾞｸﾘﾒﾝﾄ*/
	if (0 == widx) {
		widx = (getChannelAddrSettingSize() / sizeof(WORD)) - 2;	/*配列の最後がﾀｰﾐﾈｰﾀだから-2する*/
	}
	else {
		widx -= 1;
	}
	gstAddrWork.wKind = (getChannelAddrSetting())[widx];
}

/*
   @brief	空きﾁｬﾈﾙｱﾄﾞﾚｽ検索
   @param	なし
   @return	0xFFFF		：設定なし
   			0xFFFF以外	：空きｲﾝﾃﾞｯｸｽ
*/
WORD SearchEmptyChannelAddr()
{
	WORD	widx = DATATRACE_SELECT_INIT,
			i;;
	if (getInitializeConfigData()) {
		for (i = 0; i < getChannelAddrMaxCount(); i++) {
			if (0 != gstConfigData.stChannelAddr.stAddr[i].wKind) {
				widx = i;
				break;
			}
		}
	}
	return(widx);
}

/*
   @brief	指定ｱﾄﾞﾚｽ設定初期化
   @param	WORD	wIndex	：指定ﾊﾞｯﾌｧのｲﾝﾃﾞｯｸｽ
   @return	なし
*/
void InitializeChannelAddr(WORD wIndex)
{
	memset(&gstConfigData.stChannelAddr.stAddr[wIndex], '\0', sizeof(ADDR_VARIABLE_INFO));
	gstConfigData.stChannelAddr.stAddr[wIndex].wKind	= ADDRKIND_CIO;
	gstConfigData.stChannelAddr.stAddr[wIndex].wAddr	= 0;
	gstConfigData.stChannelAddr.stAddr[wIndex].wBit		= 0;
}

/*
   @brief	ｱﾄﾞﾚｽ設定ﾃﾞｰﾀを1つ前詰めする
   @param	WORD	wIndex	：ずらす元ｱﾄﾞﾚｽｲﾝﾃﾞｯｸｽ
   @return	なし
*/
void SlideChannelAddrBuffer(WORD wIndex)
{
	/*ﾊﾞｯﾌｧ前詰め*/
	if ((wIndex + 1) < getChannelAddrCount()) {
		memcpy(
				&gstConfigData.stChannelAddr.stAddr[wIndex],
				&gstConfigData.stChannelAddr.stAddr[wIndex + 1],
				sizeof(ADDR_VARIABLE_INFO) * (getChannelAddrCount() - (wIndex + 1))
				);
	}
	/*終端ｸﾘｱ*/
	InitializeChannelAddr((getChannelAddrCount() - 1));
	/*登録数ﾃﾞｸﾘﾒﾝﾄ*/
	setChannelAddrCount((getChannelAddrCount() - 1));
}

WORD	getSelectedChannelAddr()				{return(gstConfigData.stChannelAddr.wSelect);	};
void	setSelectedChannelAddr(WORD wVal)		{gstConfigData.stChannelAddr.wSelect = wVal;	};
WORD	getChannelAddrCount()					{return(gstConfigData.stChannelAddr.wAddrCount);};
void	setChannelAddrCount(WORD wVal)			{gstConfigData.stChannelAddr.wAddrCount = wVal;	};
WORD	getChannelAddrMaxCount()				{return(CHANNEL_ADDR_COUNT_MAX);				};
WORD	getChannelAddrUnit()					{return(gstConfigData.stChannelAddr.wUnitKind);	};
void	setChannelAddrUnit(WORD wVal)			{gstConfigData.stChannelAddr.wUnitKind = wVal;	};

WORD	getChannelAddrKindFromList(WORD wIndex)		{return(gstConfigData.stChannelAddr.stAddr[wIndex].wKind);					};
GTCHAR*	getChannelAddrKindNameFromList(WORD wIndex)	{return(GRCLoadString(getAddrTableID(getChannelAddrKindFromList(wIndex))));	};
WORD	getChannelAddrNoFromList(WORD wIndex)		{return(gstConfigData.stChannelAddr.stAddr[wIndex].wAddr);					};
WORD	getChannelAddrBitPosFromList(WORD wIndex)	{return(gstConfigData.stChannelAddr.stAddr[wIndex].wBit);					};


/*****************************************************************************/
/*
// MODULE   : IPSSChgEndian32
// ABSTRACT : 32ビット変数のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-20 T.Shimizu
// UPDATE   : none
*/
void	IPSSChgEndian32(long *Num)
{
	long	lWk = SWAPLONG( *Num );;
	*Num = lWk;
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndian16
// ABSTRACT : 16ビット変数のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-20 T.Shimizu
// UPDATE   : none
*/
void	IPSSChgEndian16(short *Num)
{

	short	nWk = SWAPWORD( *Num );
	*Num = nWk;
}

/*****************************************************************************/
/*
// MODULE   : cpy_HOST_TABLE
// ABSTRACT : ホスト情報の読込
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 
// UPDATE   : none
*/
void cpy_HOST_TABLE( void *pTo, void *pFrom )
{
	HOST_INFO	*pOS9 = (HOST_INFO*)pTo;
	char		*pOrg = (char*)pFrom;

	memcpy( (void *)&pOS9->wHostID, (void *)&pOrg[0], 2 );
	/* 2002.03.01 mod by S.Nakata : 16文字でｺﾞﾐが表示される件対策 */
	memcpy( (void *)&pOS9->szHostName[0], (void *)&pOrg[2], (16+1)*2 );
	memcpy( (void *)&pOS9->wNetwork, (void *)&pOrg[36], 2 );
	memcpy( (void *)&pOS9->wNode, (void *)&pOrg[38], 2 );
	memcpy( (void *)&pOS9->wTarget, (void *)&pOrg[40], 2 );
} /* HOST ( Size = 46 ) */

/*****************************************************************************/
/*
// MODULE   : Chg_HOST_TABLE
// ABSTRACT : ホスト情報のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-12-06 S.Nakata
// UPDATE   : none
*/
void chg_HOST_TABLE( void *pBuf )
{
	HOST_INFO *phData = (HOST_INFO*)pBuf;
	short				i;

	IPSSChgEndian16( (short *)&phData->wHostID );
	for( i=0 ; i<MAX_HOST_NAME ; i++ ){
#ifdef _UNICODE
		IPSSChgEndian16( (short *)&phData->szHostName[i] );
#else	/*#ifdef _UNICODE*/
		IPSSChgEndian16( (short *)&phData->szHostName[(i * 2)] );
#endif	/*#ifdef _UNICODE*/
	}
	IPSSChgEndian16( (short *)&phData->wNetwork );
	IPSSChgEndian16( (short *)&phData->wNode );
	IPSSChgEndian16( (short *)&phData->wTarget );

}


///////////////////////////////////////////////////////////////////////////
/**
 * GetAllHostData関数の説明\n
 * ホスト登録情報からデータ取得 \n
 * ホスト登録情報（OMRON.HST）から登録データをメモリー領域へ展開する\n
 *
 * @param	REGIST_HOST_INFO*	pHost \n
 *							O: 取得したﾎｽﾄ情報\n
 *
 * @return	BOOL TRUE：正常／FALSE：エラー
 *
 * @see		InitializeDataTraceConfig()
 * @note	PNLLD.cppより抜粋
*/
BOOL	GetAllHostData(REGIST_HOST_INFO *pHost)
{
	size_t				ret;
	BOOL				bRet = TRUE;
	FILE				*fp = NULL;
	HOST_FILE_HEADER	hfHeader;
	HOST_INFO			*pHostDataGlobal = NULL;
	char				szSubProjectPath[64] = {0};
	char				szConv[(MAX_HOST_NAME + 1) * 2] = {0};
	int					i;
	WORD				wTotalHost = 0;
#ifdef SH_4
	char				*phData_dmy = NULL;
#endif	/*#ifdef SH_4*/
	/*ﾎｽﾄ設定ﾌｧｲﾙ(omron.hst)ｵｰﾌﾟﾝ*/
	sprintf(szSubProjectPath, "%s", HOST_PROJ_FNAME);
	fp = fopen(szSubProjectPath, "rb");
	if (fp == NULL) {
		/*omron.hstが無い場合はﾃﾞﾌｫﾙﾄﾌｧｲﾙを開いてみる*/
		fp = fopen(HOST_NSJ_DEFNAME, "rb");
	}
	if (fp != NULL) {
		ret = fread(&hfHeader, sizeof(HOST_FILE_HEADER), 1, fp);
		if (ret != 1) {	/*error*/
			bRet = FALSE;
			goto GETALLHOST_EXIT;
		}
		/*ﾌｧｲﾙIDﾁｪｯｸ*/
#ifdef CPU_BIGEND
		IPSSChgEndian32((long *)&hfHeader.dwFileID);
#endif /* CPU_BIGEND */
		if (hfHeader.dwFileID != HOST_FILE_ID) {
			bRet = FALSE;
			goto GETALLHOST_EXIT;
		}
		/*ﾌｧｲﾙﾊﾞｰｼﾞｮﾝﾁｪｯｸ*/
#ifdef CPU_BIGEND
		IPSSChgEndian16((short *)&hfHeader.wFileVersion);
#endif /* CPU_BIGEND */
		if (hfHeader.wFileVersion != HOST_FILE_VERSION) {
			bRet = FALSE;
			goto GETALLHOST_EXIT;
		}
		/*登録ﾎｽﾄ数取得*/
#ifdef CPU_BIGEND
		IPSSChgEndian16((short *)&hfHeader.wTotalHost);
#ifdef SH_4
		phData_dmy = (char *)calloc(1, SZ_HOST_INFO);
		if (phData_dmy == NULL) {			/* 00/10/13 異常確認追加 */
			bRet = FALSE;
			goto GETALLHOST_EXIT;
		}
#endif /* SH_4 */
#endif /* CPU_BIGEND */
	    wTotalHost = hfHeader.wTotalHost;
	    if (wTotalHost == 0) {						/* 00/10/16 登録数０でも正常 */
			bRet = TRUE;
			goto GETALLHOST_EXIT;
	    }
		/*ﾎｽﾄ情報ﾊﾞｯﾌｧ取得*/
		pHostDataGlobal = (HOST_INFO *)calloc(1, sizeof(HOST_INFO) * wTotalHost);
		if (pHostDataGlobal == NULL) {			/* 00/10/13 異常確認追加 */
			bRet = FALSE;
			goto GETALLHOST_EXIT;
		}
		/*登録ﾎｽﾄ数保存*/
		pHost->wHostCount = wTotalHost;
		/*取得した登録ﾎｽﾄ情報ﾊﾞｯﾌｧをｸﾞﾛｰﾊﾞﾙに保存*/
		pHost->pstHostInfo = pHostDataGlobal;
		/*登録ﾎｽﾄ数分ﾃﾞｰﾀ読込*/
		for (i = 0; i < hfHeader.wTotalHost; i++) {
#ifdef SH_4
			ret = fread(phData_dmy, SZ_HOST_INFO, 1, fp);
			if (ret != 1) {			/* 00/10/13 異常確認追加 */
				bRet = FALSE;
				goto GETALLHOST_EXIT;
			}
			cpy_HOST_TABLE((void *)pHostDataGlobal, (void *)phData_dmy);
#ifdef CPU_BIGEND
			chg_HOST_TABLE((void *)pHostDataGlobal);
#endif /* CPU_BIGEND */

/********************************************* >> ***/
//			///todo 1.	2006.10.12 [NSV670]PLCのエンディアンをHostTable.iniから取得する。
//			///※2006/10/25 Ver6.7では読み出しに対応しない。次バージョンのため仮にVer6.8 としておく。
//			if( IPSSGetVersionInfo( pHandle ) >= 0x680 ){
//				if( !GetHostEndian( pHost ) ) {
//					bRet = FALSE;
//					goto GETALLHOST_EXIT;
//				}
//			}
/********************************************* << ***/
#ifdef _UNICODE
			;	/*nop*/
#else	/*#ifdef _UNICODE*/
			/*ﾎｽﾄ名をﾏﾙﾁﾊﾞｲﾄ変換*/
			memset(szConv, '\0', sizeof(szConv));
			WideCharToMultiByte(0, 0, (LPCWSTR)pHostDataGlobal->szHostName, -1, szConv, sizeof(szConv), NULL, NULL);
			/*ﾎｽﾄ名をﾏﾙﾁﾊﾞｲﾄで保存*/
			memset(pHostDataGlobal->szHostName, '\0', sizeof(pHostDataGlobal->szHostName));
			strcpy(pHostDataGlobal->szHostName, szConv);
#endif	/*#ifdef _UNICODE*/
			/*保存先ﾊﾞｯﾌｧｲﾝｸﾘﾒﾝﾄ*/
			pHostDataGlobal++;
#else /* SH_4 */
			ret = fread(pHostDataGlobal, sizeof(HOST_INFO) * wTotalHost, 1, fp);
			if (ret != 1) {			/* 00/10/13 異常確認追加 */
				bRet = FALSE;
				goto GETALLHOST_EXIT;
			}
			break;
#endif /* SH_4 */
		}
	}
	else {
		bRet = FALSE;
	}

GETALLHOST_EXIT:;
#ifdef SH_4
	memory_free(phData_dmy);
#endif /* SH_4 */
	if (NULL != fp) {
		fclose(fp);
	}

	return(bRet);
}

/*
 *	<summary>		:	ｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報初期化処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽに必要な各変数を初期化する
 */
short InitializeDataTraceConfig()
{
	short	nRet = 0, i;
	int		nNo = 0;
	char	szBuff[DATATRACE_MAX_BUFF] = {0};
	BYTE	ucLocale = LANGUAGE_J;
	BOOL	bRet = FALSE;
	char	cResolution = 0;						/* 解像度識別用*/
	/*FINS初期化*/
	InitCom();
	/*言語情報取得		*/
	GetPrivateProfileString(
							LANGUAGE_INFO_SECTON,		/*in :section,*/
							LANGUAGE_INFO_KEY,			/*in :entry,*/
							LANGUAGE_INFO_DEFAULT,		/*in :defaultString,*/
							szBuff,						/*out:userbuf,*/
							sizeof(szBuff),				/*in :userbuflen,*/
							SYSTEM_INI_FILE				/*in :filename*/
							);
	/*言語番号変換		*/
	nNo = atoi(szBuff);
	if ((LANGUAGE_J > nNo) || (LANGUAGE_MAX <= nNo)) {
		nNo = LANGUAGE_J;
	}
	ucLocale = (BYTE)(nNo & 0x00FF);
	setLocaleSetting(ucLocale);				/*ﾛｹｰﾙ保存*/
	/*ﾃﾞｰﾀﾓｼﾞｭｰﾙﾛｰﾄﾞ*/
	LoadConvMBWC((int)getLocaleSetting());
	/*設定ﾃﾞｰﾀおよび保存情報初期化*/
	memset(&gstConfigData, '\0', sizeof(DATATRACE_CONFIG));	/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定ﾃﾞｰﾀ	*/
	setCurrentCPUState(CPU_STATE_OFFLINE);					/*CPU状態(ｵﾌﾗｲﾝ)		*/
	setCurrentPDTState(PDT_STATE_OFFLINE);					/*ﾃﾞｰﾀﾄﾚｰｽ状態(ｵﾌﾗｲﾝ)	*/
	setHostModel(PLC_MODEL_CJ1);							/*PLC機種：CJ1			*/
	setStartSettingDisable();								/*運転開始時の動作設定 不可*/
	setInitTraceArea();										/*ﾄﾚｰｽﾒﾓﾘ割り当てｴﾘｱ*/
	setInitTraceBlock();									/*ﾄﾚｰｽﾌﾞﾛｯｸ数*/
	/*HW情報から画面ｻｲｽﾞ取得*/
	cResolution = getResolution();
	/*各画面ｻｲｽﾞの1画面当りのﾎｽﾄ情報表示最大数設定*/
	switch (cResolution) {
	case NS_RESOLUTION_XGA:				/*XGA*/
		setMaxHostCountOfPage(HOSTINFO_DISP_COUNT_XGA);		/*16本*/
		break;
	case NS_RESOLUTION_VGA:				/*VGA*/
		setMaxHostCountOfPage(HOSTINFO_DISP_COUNT_VGA);		/*8本*/
		break;
	case NS_RESOLUTION_SVGA:			/*SVGA*/
	default:
		setMaxHostCountOfPage(HOSTINFO_DISP_COUNT_SVGA);	/*8本*/
		break;
	}
	/*ﾎｽﾄ情報取得*/
	setSelectedHostNo(DATATRACE_SELECT_INIT);
	bRet = GetAllHostData(&gstConfigData.stRegHost);
	if (!bRet) {
		nRet = -1;
		goto INIT_EXIT;
	}
	/*選択ﾎｽﾄ初期化			*/
	if (0 < getHostCount()) {
		setSelectedHostNo(0);
	}
	/*表示先頭ﾎｽﾄ初期化		*/
	gstConfigData.stRegHost.wTop = 0;
	/*ｻﾝﾌﾟﾘﾝｸﾞ初期値設定	*/
	setSamplingInterval(DEFAULT_SAMPLING_INTERVAL);
	/*接点ｱﾄﾞﾚｽ情報初期化*/
	for (i = 0; i < (sizeof(gstConfigData.stBitAddr.stAddr) / sizeof(ADDR_VARIABLE_INFO)); i++) {
		gstConfigData.stBitAddr.stAddr[i].wKind = DATATRACE_SELECT_INIT;
		gstConfigData.stBitAddr.stAddr[i].wAddr = 0;
		gstConfigData.stBitAddr.stAddr[i].wBit = 0;
	}
	/*ﾁｬﾈﾙｱﾄﾞﾚｽ情報初期化*/
	for (i = 0; i < (sizeof(gstConfigData.stChannelAddr.stAddr) / sizeof(ADDR_VARIABLE_INFO)); i++) {
		gstConfigData.stChannelAddr.stAddr[i].wKind = DATATRACE_SELECT_INIT;
		gstConfigData.stChannelAddr.stAddr[i].wAddr = 0;
		gstConfigData.stChannelAddr.stAddr[i].wBit = 0;
	}
	/*初期化ﾌﾗｸﾞOFF*/
	setInitializeConfigData(BIT_OFF);
#if 0
	/*→　GPLC_DATATRACE_XXXX_GUIStateScreen.c:GPLC_DATATRACE_XXXX_GUIStateScreen_Create()に移動*/
	/*前回接続情報取得*/
	ReadHostInfo();
#endif	/*#if 0*/

INIT_EXIT:;
	return(nRet);
}

/*
 *	<summary>		:	ｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報解放処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽに必要な各変数を初期化する
 */
short TermDataTraceConfig()
{
	/*ﾃﾞｰﾀﾓｼﾞｭｰﾙｱﾝﾛｰﾄﾞ*/
	UnloadConvMBWC();
	/*ﾎｽﾄ情報保存*/
	if (getInitializeConfigData()) {
		if (DATATRACE_SELECT_INIT != getSelectedHostNo()) {
			SaveHostInfo();
		}
	}
	/*ﾎｽﾄ情報解放*/
	memory_free(gstConfigData.stRegHost.pstHostInfo);
	/*FINS終了*/
	TermCom();
}

/*
 *	<summary>		:	ﾎｽﾄ情報保存
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	
 */
void	SaveHostInfo()
{
	FILE				*fp = NULL;
	SAVE_HOST_INFO_FILE	stHost = {0};

	fp = fopen(PDT_HOST_INFO_FILE, "wb");
	if (fp != NULL) {
		/*現在選択されているﾎｽﾄ情報取得*/
		memset(&stHost, '\0', sizeof(SAVE_HOST_INFO_FILE));
		memcpy(&stHost,
				&gstConfigData.stRegHost.pstHostInfo[getSelectedHostNo()],
				sizeof(HOST_INFO)
				);
		/*表示書式保存*/
		stHost.gwBitFormat = getBitAddrValFmt();		/*接点表示書式*/
		stHost.gwChannelFormat = getChannelFormat();	/*ﾁｬﾈﾙ表示書式*/
		/*ﾌｧｲﾙに書き込み*/
		fwrite(&stHost, sizeof(SAVE_HOST_INFO_FILE), 1, fp);
		fclose(fp);
	}
}

/*
 *	<summary>		:	ﾎｽﾄ情報取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	
 */
void	ReadHostInfo()
{
	WORD				i;
	short				nRet = 0;
	FILE				*fp = NULL;
	SAVE_HOST_INFO_FILE	stHost = {0};

	fp = fopen(PDT_HOST_INFO_FILE, "rb");
	if (fp != NULL) {
		/*前回接続情報取得*/
		memset(&stHost, '\0', sizeof(SAVE_HOST_INFO_FILE));
		fread(&stHost, sizeof(SAVE_HOST_INFO_FILE), 1, fp);
		/*ﾌｧｲﾙｸﾛｰｽﾞ*/
		fclose(fp);
		/*読み込んだﾌｧｲﾙを削除する*/
		remove(PDT_HOST_INFO_FILE);
		/*ﾎｽﾄ情報検索*/
		for (i = 0; i < getHostCount(); i++) {
			/*ﾎｽﾄIDでﾁｪｯｸ*/
			if (stHost.wHostID == getHostID(i)) {
				break;
			}
		}
		if (i < getHostCount()) {
			/*ﾎｽﾄ選択*/
			setSelectedHostNo(i);
			/*PLCよりﾄﾚｰｽﾊﾟﾗﾒｰﾀ読込*/
			nRet = GetTraceParam();
			if (0 == nRet) {
				/*初期化済みﾌﾗｸﾞON*/
				setInitializeConfigData(BIT_ON);
			}
			/*表示書式設定*/
			setBitAddrValFmt(stHost.gwBitFormat);		/*接点表示書式*/
			setChannelFormat(stHost.gwChannelFormat);	/*ﾁｬﾈﾙ表示書式*/
		}
	}
}

/*
 *	<summary>		:	ﾄﾚｰｽﾊﾟﾗﾒｰﾀのCFｱﾄﾞﾚｽをﾃﾞｰﾀﾄﾚｰｽ用に変換する
 *
 *	<parameter>		:	WORD wAddr	:変換元ｱﾄﾞﾚｽ
 *
 *	<return>		:	変換済みｱﾄﾞﾚｽ
 *
 * 	<description>	:
 */
WORD GetCFAddrPLC2PDT(WORD wAddr)
{
	WORD	wRet = 0;

	if ((wAddr >= 4104) && (wAddr <= 4106)) {
		wRet = wAddr - 4104;
	}
	else if ((wAddr >= 4096) && (wAddr <= 4103)) {
		wRet = wAddr - 4096 + 3;
	}
	else if (wAddr == 8193) {
		wRet = 11;
	}
	else if (wAddr == 3) {
		wRet = 100;
	}
	else if (wAddr == 2) {
		wRet = 101;
	}
	else if (wAddr == 1) {
		wRet = 102;
	}
	else if (wAddr == 4) {
		wRet = 103;
	}
	else if (wAddr == 0) {
		wRet = 104;
	}
	else if (wAddr == 4111) {
		wRet = 113;
	}
	else if (wAddr == 4110) {
		wRet = 114;
	}
	else {
		wRet = 0xFFFF;
	}

	return(wRet);
}

/*
 *	<summary>		:	ﾃﾞｰﾀﾄﾚｰｽのCFｱﾄﾞﾚｽをﾄﾚｰｽﾊﾟﾗﾒｰﾀ用に変換する
 *
 *	<parameter>		:	WORD wAddr	:変換元ｱﾄﾞﾚｽ
 *
 *	<return>		:	変換済みｱﾄﾞﾚｽ
 *
 * 	<description>	:
 */
WORD GetCFAddrPDT2PLC(WORD wAddr)
{
	WORD	wRet = 0;

	if ((wAddr >= 0) && (wAddr <= 2)) {
		wRet = wAddr + 4104;
	}
	else if ((wAddr > 2) && (wAddr <= 10)) {
		wRet = wAddr + 4096 - 3;
	}
	else if (wAddr == 11) {
		wRet = 8193;
	}
	else if (wAddr == 100) {
		wRet = 3;
	}
	else if (wAddr == 101) {
		wRet = 2;
	}
	else if (wAddr == 102) {
		wRet = 1;
	}
	else if (wAddr == 103) {
		wRet = 4;
	}
	else if (wAddr == 104) {
		wRet = 0;
	}
	else if (wAddr == 113) {
		wRet = 4111;
	}
	else if (wAddr == 114) {
		wRet = 4110;
	}
	return(wRet);
}

/*
 *	<summary>		:	ﾄﾚｰｽﾃﾞｰﾀ読出処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	
 */
int	ReadTraceData()
{
	int		nRet = 0;
	/*機種ﾁｪｯｸ*/
	if (PLC_MODEL_CJ2 == getHostModel()) {	/*CJ2*/
		nRet = SendReceiveReadComCJ2();
	}
	else {									/*CJ2以外*/
		nRet = SendReceiveReadComCJ1();
	}
	if (0 != nRet) {
		nRet = ERRID_READ_TRACE_ERR;
	}
	/*読み出しに成功したので、読出し日時保存*/
	setNowTime();

	return(nRet);
}

/*
 *	<summary>		:	ﾄﾚｰｽﾊﾟﾗﾒｰﾀ読出処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽに必要な各変数を初期化する
 */
short GetTraceParam()
{
	/*機種判別*/
	if (0 != setSelectedHostType(getSelectedHostNo())) {
		return(ERRID_READ_TRACEAREA_ERR);
	}
	/*機種ﾁｪｯｸ*/
	if (PLC_MODEL_CJ2 == getHostModel()) {	/*CJ2*/
		return(GetTraceParamCJ2());
	}
	else {									/*CJ2以外*/
		return(GetTraceParamCJ1());
	}
}

/*
 *	<summary>		:	ﾄﾚｰｽﾊﾟﾗﾒｰﾀ読出処理(CS・CJ1用)
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽに必要な各変数を初期化する
 */
short GetTraceParamCJ1()
{
	int		nRet = 0;
	WORD	i = 0, j = 0;
	WORD	wWork = 0, wKind = 0;
	WORD	wAddr = 0, wBit = 0;
	short	sTemp = 0;
	BYTE	bParam[DATATRACE_MAX_BUFF] = {0};
	WORD	*pwRecvRet = NULL;
	DATATRACE_CONFIG		stWorkCfg;
	/*ﾜｰｸﾊﾞｯﾌｧに現在の設定を保存*/
	memset(&stWorkCfg,	'\0',			sizeof(DATATRACE_CONFIG));
	memcpy(&stWorkCfg,	getConfigData(),	sizeof(DATATRACE_CONFIG));
	/******************************/
	/*** ﾄﾚｰｽﾊﾟﾗﾒｰﾀ読出			***/
	/******************************/
	nRet = ReadTraceParamComCJ1(bParam);
	if (0 != nRet) {
		nRet = ERRID_READ_TRACEAREA_ERR;
		goto ERROR_EXIT;
	}
	/*BYTEﾊﾞｯﾌｧ→WORDﾊﾞｯﾌｧに変換*/
	pwRecvRet = (WORD*)bParam;
	/*ﾄﾚｰｽ種別ﾁｪｯｸ*/
	wWork = (pwRecvRet[2] & 0xF000);
	if (0x05 != (wWork >> 12)) {			/*ﾃﾞｰﾀﾄﾚｰｽﾁｪｯｸ*/
		nRet = ERRID_NOT_SUPPORT;
		goto ERROR_EXIT;
	}
	/*ﾄﾘｶﾞ種別ﾁｪｯｸ*/
	wWork = (pwRecvRet[2] & 0x0F00);
	if (0x01 != (wWork >> 8)) {				/*接点・フラグの立上り・立下りﾁｪｯｸ*/
		nRet = ERRID_NOT_SUPPORT;
		goto ERROR_EXIT;
	}
	/******************************/
	/*** ﾃﾞｰﾀ保存				***/
	/******************************/
	/*ｻﾝﾌﾟﾘﾝｸﾞ周期*/
	if (0 == pwRecvRet[5]) {
		nRet = ERRID_NOT_SUPPORT;
		goto ERROR_EXIT;
	}
	else {
		if (0xFFFF == pwRecvRet[5]) {							/*ｻｲｸﾙ毎*/
			setSamplingKind(SAMPKIND_CYCLE);
			setSamplingInterval(10);
		}
		else {													/*固定間隔*/
			setSamplingKind(SAMPKIND_FIXED);
			setSamplingInterval(pwRecvRet[5]);
		}
	}
	/*ﾁｬﾈﾙｱﾄﾞﾚｽ*/
	wWork = ((pwRecvRet[2] >> 5) & 0x07);						/*登録ｱﾄﾞﾚｽ数取得*/
	if (wWork > getChannelAddrMaxCount()) {
		nRet = ERRID_NOT_SUPPORT;
		goto ERROR_EXIT;
	}
	else {
		/*登録ｱﾄﾞﾚｽ数保存*/
		setChannelAddrCount(wWork);
		/*登録ｱﾄﾞﾚｽ保存*/
		for (i = 0; i < wWork; i++) {
			/*種別*/
			wKind = (pwRecvRet[11 + (i * 2)] >> 8);
			/*ｱﾄﾞﾚｽ*/
			wAddr = ((pwRecvRet[11 + (i * 2)] & 0xFF) << 8) | ((pwRecvRet[12 + (i * 2)] >> 8) & 0xFF);
			/*ﾋﾞｯﾄ位置*/
			wBit = 0;
			/*種別ﾁｪｯｸ*/
			for (j = 0; (getChannelAddrSetting())[j] != ADDRKIND_MAX; j++) {
				if (getAddrTableChannel((getChannelAddrSetting())[j]) == wKind) {
					wKind = getAddrTableKind((getChannelAddrSetting())[j]);
					break;
				}
			}
			if (ADDRKIND_MAX == (getChannelAddrSetting())[j]) {
				nRet = ERRID_NOT_SUPPORT;
				goto ERROR_EXIT;
			}
			/*TIM,CNTﾁｪｯｸ*/
			if (ADDRKIND_TIM == wKind) {
				/*TIMの場合、CNTのﾁｪｯｸ*/
				if ((wAddr & 0x8000) == 0x8000) {
					wAddr = (wAddr & 0x0FFF);
					wKind = ADDRKIND_CNT;
				}
			}
			/*ｱﾄﾞﾚｽ情報保存*/
			setChannelAddrKind(i, wKind);
			setChannelAddrNo(i, wAddr);
		}
		/*登録ｱﾄﾞﾚｽがある場合、ﾁｬﾈﾙｻｲｽﾞは1WORDにする*/
		setChannelAddrUnit(GRAPHDATA_ONE);
		/*選択初期値設定*/
		setSelectedChannelAddr(getChannelAddrCount());
	}
	/*接点ｱﾄﾞﾚｽ*/
	wWork = (pwRecvRet[2] & 0x1F);								/*登録ｱﾄﾞﾚｽ数取得*/
	if (wWork > getBitAddrMaxCount()) {
		nRet = ERRID_NOT_SUPPORT;
		goto ERROR_EXIT;
	}
	else {
		/*登録ｱﾄﾞﾚｽ数保存*/
		setBitAddrCount(wWork);
		/*登録ｱﾄﾞﾚｽ保存*/
		for (i = 0; i < wWork; i++) {
			/*種別*/
			wKind = (pwRecvRet[23 + (i * 2)] >> 8);
			/*ｱﾄﾞﾚｽ*/
			wAddr = ((pwRecvRet[23 + (i * 2)] & 0xFF) << 8) | ((pwRecvRet[24 + (i * 2)] >> 8) & 0xFF);
			/*ﾋﾞｯﾄ位置*/
			wBit = pwRecvRet[24 + (i * 2)] & 0xFF;
			/*種別ﾁｪｯｸ*/
			for (j = 0; (getBitAddrSetting())[j] != ADDRKIND_MAX; j++) {
				if (getAddrTableBit((getBitAddrSetting())[j]) == wKind) {
					wKind = getAddrTableKind((getBitAddrSetting())[j]);
					break;
				}
			}
			if (ADDRKIND_MAX == (getBitAddrSetting())[j]) {
				nRet = ERRID_NOT_SUPPORT;
				goto ERROR_EXIT;
			}
			/*TU,CUﾁｪｯｸ*/
			if (ADDRKIND_TU == wKind) {
				/*TUの場合、CUのﾁｪｯｸ*/
				if ((wAddr & 0x8000) == 0x8000) {
					wAddr = (wAddr & 0x0FFF);
					wKind = ADDRKIND_CU;
				}
			}
			else {
				if (ADDRKIND_CF == wKind) {
					wAddr = GetCFAddrPLC2PDT(wAddr);
					if (0xFFFF == wAddr) {
						/*ｴﾗｰ対象外*/
						nRet = ERRID_NOT_SUPPORT;
						goto ERROR_EXIT;
					}
				}
			}
			/*ｱﾄﾞﾚｽ情報保存*/
			setBitAddrKind(i, wKind);
			setBitAddrNo(i, wAddr);
			setBitAddrBitPos(i, wBit);
		}
		/*選択初期値設定*/
		setSelectedBitAddr(getBitAddrCount());
	}
	/*ﾃﾞｨﾚｲ回数*/
	sTemp = (pwRecvRet[4] & 0x7FFF);
	if (0 != (pwRecvRet[4] & 0x8000)) {
		sTemp = sTemp * (-1);
	}
	setTriggerDelay(sTemp);
	/*読出後計算用に保存	*/
	setDelayTime(sTemp);
	/*ﾄﾘｶﾞ設定*/
	wWork = (pwRecvRet[6] >> 8);
	for (i = 0; (getTriggerAddrSetting())[i] != ADDRKIND_MAX; i++) {
		if (getAddrTableBit((getTriggerAddrSetting())[i]) == wWork) {
			wKind = getAddrTableKind((getTriggerAddrSetting())[i]);
			break;
		}
	}
	if (ADDRKIND_MAX == (getTriggerAddrSetting())[i]) {
		nRet = ERRID_NOT_SUPPORT;
		goto ERROR_EXIT;
	}
	/*ｴｯｼﾞ*/
	if (EDGEKIND_UP == (pwRecvRet[8] >> 8)) {	/*0:立上り、1:立下り*/
		setTriggerEdge(EDGEKIND_UP);			/*立上り*/
	}
	else {
		setTriggerEdge(EDGEKIND_DOWN);			/*立下り*/
	}
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ保存*/
	wAddr = (pwRecvRet[6] << 8) | ((pwRecvRet[7] >> 8) & 0xFF);
	/*ﾄﾘｶﾞｱﾄﾞﾚｽﾋﾞｯﾄ位置保存*/
	wBit = pwRecvRet[7] & 0xFF;
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ種別ﾁｪｯｸ*/
	if (ADDRKIND_TU == wKind) {
		/*TUの場合、CUのﾁｪｯｸ*/
		if ((wAddr & 0x8000) == 0x8000) {
			wAddr = (wAddr & 0x0FFF);
			wKind = ADDRKIND_CU;
		}
	}
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ種別保存*/
	setTriggerAddrKind(wKind);
	setTriggerAddrNo(wAddr);
	setTriggerAddrBitPos(wBit);

	/*PLC読出ﾌﾗｸﾞON	*/
	setReadConfigData(TRUE);

	return(0);

ERROR_EXIT:;
	/*設定を元に戻す*/
	memset(getConfigData(),	'\0',		sizeof(DATATRACE_CONFIG));
	memcpy(getConfigData(),	&stWorkCfg,	sizeof(DATATRACE_CONFIG));

	return(nRet);
}

/*
 *	<summary>		:	ﾄﾚｰｽﾊﾟﾗﾒｰﾀ読出処理(CJ2用)
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽに必要な各変数を初期化する
 */
static void cpy_GET_TRACE_PARAM_DATA_CJ2( void *pTo, void *pFrom )
{

	PTRACE_PARAM_DATA_CJ2 pOS9 = (PTRACE_PARAM_DATA_CJ2)pTo;
	BYTE *pOrg = (BYTE *)pFrom;
	
	memcpy( (void *)&pOS9->wTraceKind, (void *)&pOrg[0], 2 );			/*WORD					wTraceKind;      (2Byte)*/
	memcpy( (void *)&pOS9->wTriggerKind, (void *)&pOrg[2], 2 ); 		/*WORD					wTriggerKind;    (2Byte)*/
	memcpy( (void *)&pOS9->wBitCount, (void *)&pOrg[4], 2 );			/*WORD					wBitCount;       (2Byte)*/
	memcpy( (void *)&pOS9->wChannelCount, (void *)&pOrg[6], 2 );		/*WORD					wChannelCount;   (2Byte)*/
	memcpy( (void *)&pOS9->wTaskID, (void *)&pOrg[8], 2 );				/*WORD					wTaskID;         (2Byte)*/
	memcpy( (void *)&pOS9->dwDelay, (void *)&pOrg[10], 4 ); 			/*DWORD					dwDelay;         (4Byte)*/
	memcpy( (void *)&pOS9->dwSampling, (void *)&pOrg[14], 4 );			/*DWORD					dwSampling;      (4Byte)*/
	memcpy( (void *)&pOS9->wTrigger, (void *)&pOrg[18], 16 ); 			/*WORD					wTrigger[8];     (16Byte)*/
	memcpy( (void *)&pOS9->wStart, (void *)&pOrg[34], 2 ); 				/*WORD					wStart;          (2Byte)*/
	memcpy( (void *)&pOS9->dwSamplingCount, (void *)&pOrg[36], 4 ); 	/*DWORD					dwSamplingCount; (4Byte)*/
	memcpy( (void *)&pOS9->wReserve1, (void *)&pOrg[40], 20 );			/*WORD					wReserve1[10];(20Byte)*/
	memcpy( (void *)&pOS9->wTraceArea, (void *)&pOrg[60], 2 ); 			/*WORD					wTraceArea;   (2Byte)*/
	memcpy( (void *)&pOS9->wTraceBlock, (void *)&pOrg[62], 2 );			/*WORD					wTraceBlock;  (2Byte)*/
	memcpy( (void *)&pOS9->stBit, (void *)&pOrg[64], (6*31) );	 		/*TRACE_ADDR_INFO_CJ2	stBit[31];    (186Byte)*/
	memcpy( (void *)&pOS9->wReserve2, (void *)&pOrg[250], (2*3) ); 		/*WORD					wReserve2[3]; (6Byte)*/
	memcpy( (void *)&pOS9->stChannel, (void *)&pOrg[256], (6*16) ); 	/*TRACE_ADDR_INFO_CJ2	stChannel[16];(96Byte)*/
	memcpy( (void *)&pOS9->wReserve3, (void *)&pOrg[352], (2*74) );		/*WORD					wReserve3[74];(148Byte)*/
	
} /* TRACE_PARAM_DATA_CJ2 ( Size = 500 ) */

short GetTraceParamCJ2()
{
	int		nRet = 0;
	WORD	i = 0, j = 0, wTemp = 0;
	WORD	wKind = 0, wAddr = 0, wBit = 0;
	short	sTemp = 0;
	BYTE	bParam[DATATRACE_MAX_BUFF] = {0};
	TRACE_PARAM_DATA_CJ2	*pstParam = NULL;
	DATATRACE_CONFIG		stWorkCfg;
	/*ﾜｰｸﾊﾞｯﾌｧに現在の設定を保存*/
	memset(&stWorkCfg,	'\0',			sizeof(DATATRACE_CONFIG));
	memcpy(&stWorkCfg,	getConfigData(),	sizeof(DATATRACE_CONFIG));
	/******************************/
	/*** ﾄﾚｰｽﾊﾟﾗﾒｰﾀ読出			***/
	/******************************/
	nRet = ReadTraceParamComCJ2(bParam);
	if (0 != nRet) {
		nRet = ERRID_READ_TRACEAREA_ERR;
		goto GetTraceParamCJ2_EXIT;
	}
	pstParam = (TRACE_PARAM_DATA_CJ2*)calloc(sizeof(TRACE_PARAM_DATA_CJ2),1);
	if(!pstParam) {
		return ERRID_READ_TRACEAREA_ERR;
	}
	cpy_GET_TRACE_PARAM_DATA_CJ2(pstParam, &bParam[4]);
	/*ﾄﾚｰｽ種別ﾁｪｯｸ*/
	if (0x0005 != pstParam->wTraceKind) {		/*ﾃﾞｰﾀﾄﾚｰｽﾁｪｯｸ*/
		nRet = ERRID_NOT_SUPPORT;
		goto GetTraceParamCJ2_EXIT;
	}
	/*ﾄﾘｶﾞ種別ﾁｪｯｸ*/
	if (0x0001 != pstParam->wTriggerKind) {		/*接点・フラグの立上り・立下りﾁｪｯｸ*/
		nRet = ERRID_NOT_SUPPORT;
		goto GetTraceParamCJ2_EXIT;
	}
	/******************************/
	/*** ﾃﾞｰﾀ保存				***/
	/******************************/
	/*接点数*/
	if (pstParam->wBitCount > getBitAddrMaxCount()) {
		nRet = ERRID_NOT_SUPPORT;
		goto GetTraceParamCJ2_EXIT;
	}
	else {
		/*登録ｱﾄﾞﾚｽ数保存*/
		setBitAddrCount(pstParam->wBitCount);
	}
	/*ﾁｬﾈﾙ数*/
	if (pstParam->wChannelCount > getChannelAddrMaxCount()) {
		nRet = ERRID_NOT_SUPPORT;
		goto GetTraceParamCJ2_EXIT;
	}
	else {
		/*登録ｱﾄﾞﾚｽ数保存*/
		setChannelAddrCount(pstParam->wChannelCount);
	}
	/*ﾃﾞｨﾚｲ回数*/
	sTemp = (pstParam->dwDelay & 0x0000FFFF);
	setTriggerDelay(sTemp);
	/*読出後計算用に保存	*/
	setDelayTime(sTemp);
	/*ｻﾝﾌﾟﾘﾝｸﾞ周期*/
	if (0 == pstParam->dwSampling) {
		nRet = ERRID_NOT_SUPPORT;
		goto GetTraceParamCJ2_EXIT;
	}
	else {
		if (0xFFFFFFFF == pstParam->dwSampling) {				/*ｻｲｸﾙ毎*/
			setSamplingKind(SAMPKIND_CYCLE);
			setSamplingInterval(10);
		}
		else {													/*固定間隔*/
			setSamplingKind(SAMPKIND_FIXED);
			/*CJ2ではPLCには10倍した値で設定されているため、読み出した値を10で割る*/
			setSamplingInterval((WORD)(pstParam->dwSampling / 10));
		}
	}
	/*ﾄﾘｶﾞ設定*/
	wTemp = (pstParam->wTrigger[1] >> 8);
	for (i = 0; (getTriggerAddrSetting())[i] != ADDRKIND_MAX; i++) {
		if (getAddrTableBit((getTriggerAddrSetting())[i]) == wTemp) {
			wKind = getAddrTableKind((getTriggerAddrSetting())[i]);
			break;
		}
	}
	if (ADDRKIND_MAX == (getTriggerAddrSetting())[i]) {
		nRet = ERRID_NOT_SUPPORT;
		goto GetTraceParamCJ2_EXIT;
	}
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ保存*/
	wAddr = (pstParam->wTrigger[1] << 8) | ((pstParam->wTrigger[2] >> 8) & 0xFF);
	/*ﾄﾘｶﾞｱﾄﾞﾚｽﾋﾞｯﾄ位置保存*/
	wBit = pstParam->wTrigger[2] & 0xFF;
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ種別ﾁｪｯｸ*/
	if (ADDRKIND_TU == wKind) {
		/*TUの場合、CUのﾁｪｯｸ*/
		if ((wAddr & 0x8000) == 0x8000) {
			wAddr = (wAddr & 0x0FFF);
			wKind = ADDRKIND_CU;
		}
	}
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ種別保存*/
	setTriggerAddrKind(wKind);
	setTriggerAddrNo(wAddr);
	setTriggerAddrBitPos(wBit);
	/*ｴｯｼﾞ*/
	if (0 != pstParam->wTrigger[3]) {			/*1:立上り、0:立下り*/
		setTriggerEdge(EDGEKIND_UP);			/*立上り*/
	}
	else {
		setTriggerEdge(EDGEKIND_DOWN);			/*立下り*/
	}
	/*運転開始時の動作設定(CJ2専用)*/
	setStartSetting(pstParam->wStart);
	/*ﾄﾚｰｽﾒﾓﾘ割り当てｴﾘｱ*/
	setTraceArea(pstParam->wTraceArea);
	/*ﾄﾚｰｽﾌﾞﾛｯｸ数*/
	setTraceBlock(pstParam->wTraceBlock);
	/*接点ｱﾄﾞﾚｽ*/
	for (i = 0; i < getBitAddrCount(); i++) {
		/*種別*/
		wKind = (pstParam->stBit[i].wAddr[1] >> 8);
		/*ｱﾄﾞﾚｽ*/
		wAddr = ((pstParam->stBit[i].wAddr[1] & 0xFF) << 8) | ((pstParam->stBit[i].wAddr[2] >> 8) & 0xFF);
		/*ﾋﾞｯﾄ位置*/
		wBit = pstParam->stBit[i].wAddr[2] & 0xFF;
		/*種別ﾁｪｯｸ*/
		for (j = 0; (getBitAddrSetting())[j] != ADDRKIND_MAX; j++) {
			if (getAddrTableBit((getBitAddrSetting())[j]) == wKind) {
				wKind = getAddrTableKind((getBitAddrSetting())[j]);
				break;
			}
		}
		if (ADDRKIND_MAX == (getBitAddrSetting())[j]) {
			nRet = ERRID_NOT_SUPPORT;
			goto GetTraceParamCJ2_EXIT;
		}
		/*TU,CUﾁｪｯｸ*/
		if (ADDRKIND_TU == wKind) {
			/*TUの場合、CUのﾁｪｯｸ*/
			if ((wAddr & 0x8000) == 0x8000) {
				wAddr = (wAddr & 0x0FFF);
				wKind = ADDRKIND_CU;
			}
		}
		else {
			if (ADDRKIND_CF == wKind) {
				wAddr = GetCFAddrPLC2PDT(wAddr);
				if (0xFFFF == wAddr) {
					/*ｴﾗｰ対象外*/
					nRet = ERRID_NOT_SUPPORT;
					goto GetTraceParamCJ2_EXIT;
				}
			}
		}
		/*ｱﾄﾞﾚｽ情報保存*/
		setBitAddrKind(i, wKind);
		setBitAddrNo(i, wAddr);
		setBitAddrBitPos(i, wBit);
	}
	/*選択初期値設定*/
	setSelectedBitAddr(getBitAddrCount());
	/*ﾁｬﾈﾙｱﾄﾞﾚｽ*/
	for (i = 0; i < getChannelAddrCount(); i++) {
		if (0 == i) {
			/*ﾁｬﾈﾙｻｲｽﾞ取得*/
			if (pstParam->stChannel[i].wAddr[0] & 0x0001) {			/*1CH*/
				setChannelAddrUnit(GRAPHDATA_ONE);
			}
			else if (pstParam->stChannel[i].wAddr[0] & 0x0002) {	/*2CH*/
				setChannelAddrUnit(GRAPHDATA_DOUBLE);
			}
			else {													/*4CH、BOOL*/
				nRet = ERRID_NOT_SUPPORT;							/*ｻﾎﾟｰﾄ外*/
				goto GetTraceParamCJ2_EXIT;
			}
		}
		else {
			WORD	wChlSize = 0;
			/*ﾁｬﾈﾙｻｲｽﾞ取得*/
			if (pstParam->stChannel[i].wAddr[0] & 0x0001) {			/*1CH*/
				wChlSize = GRAPHDATA_ONE;
			}
			else if (pstParam->stChannel[i].wAddr[0] & 0x0002) {	/*2CH*/
				wChlSize = GRAPHDATA_DOUBLE;
			}
			else {
				wChlSize = GRAPHDATA_MAX;
			}
			/*ﾁｬﾈﾙｻｲｽﾞ設定ﾁｪｯｸ*/
			if (wChlSize != getChannelAddrUnit()) {					/*ﾁｬﾈﾙｻｲｽﾞが異なる*/
				nRet = ERRID_NOT_SUPPORT;							/*ｻﾎﾟｰﾄ外*/
				goto GetTraceParamCJ2_EXIT;
			}
		}
		/*種別*/
		wKind = (pstParam->stChannel[i].wAddr[1] >> 8);
		/*ｱﾄﾞﾚｽ*/
		wAddr = ((pstParam->stChannel[i].wAddr[1] & 0xFF) << 8) | ((pstParam->stChannel[i].wAddr[2] >> 8) & 0xFF);
		/*ﾋﾞｯﾄ位置*/
		wBit = 0;
		/*種別ﾁｪｯｸ*/
		for (j = 0; (getChannelAddrSetting())[j] != ADDRKIND_MAX; j++) {
			if (getAddrTableChannel((getChannelAddrSetting())[j]) == wKind) {
				wKind = getAddrTableKind((getChannelAddrSetting())[j]);
				break;
			}
		}
		if (ADDRKIND_MAX == (getChannelAddrSetting())[j]) {
			nRet = ERRID_NOT_SUPPORT;
			goto GetTraceParamCJ2_EXIT;
		}
		/*TIM,CNTﾁｪｯｸ*/
		if (ADDRKIND_TIM == wKind) {
			/*TIMの場合、CNTのﾁｪｯｸ*/
			if ((wAddr & 0x8000) == 0x8000) {
				wAddr = (wAddr & 0x0FFF);
				wKind = ADDRKIND_CNT;
			}
		}
		/*ｱﾄﾞﾚｽ情報保存*/
		setChannelAddrKind(i, wKind);
		setChannelAddrNo(i, wAddr);
	}
	/*選択初期値設定*/
	setSelectedChannelAddr(getChannelAddrCount());

	/*PLC読出ﾌﾗｸﾞON	*/
	setReadConfigData(TRUE);

	memory_free(pstParam);

	return(0);

GetTraceParamCJ2_EXIT:;
	/*設定を元に戻す*/
	memset(getConfigData(),	'\0',		sizeof(DATATRACE_CONFIG));
	memcpy(getConfigData(),	&stWorkCfg,	sizeof(DATATRACE_CONFIG));

	memory_free(pstParam);

	return(nRet);
}

/*
 *	<summary>		:	ﾄﾚｰｽﾊﾟﾗﾒｰﾀ設定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	
 */
short SetTraceParam()
{
	/*ｱﾄﾞﾚｽ設定ﾁｪｯｸ*/
	if ((0 == getBitAddrCount()) && (0 == getChannelAddrCount())) {
		return(ERRID_NO_ADDR);				/*ｱﾄﾞﾚｽなしｴﾗｰ*/
	}
	/*機種判別*/
	if (0 != setSelectedHostType(getSelectedHostNo())) {
		return(ERRID_SET_TRACEPARAM_ERR);
	}
	/*機種ﾁｪｯｸ*/
	if (PLC_MODEL_CJ2 == getHostModel()) {	/*CJ2*/
		return(SetTraceParamCJ2());
	}
	else {									/*CJ2以外*/
		return(SetTraceParamCJ1());
	}
}

/*
 *	<summary>		:	ﾄﾚｰｽﾊﾟﾗﾒｰﾀ設定処理(CS・CJ1用)
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	PLCにﾄﾚｰｽﾊﾟﾗﾒｰﾀを設定する
 */
short SetTraceParamCJ1()
{
	int		nRet = 0;
	WORD	i = 0, j = 0;
	WORD	wWork = 0, wKind = 0;
	WORD	wAddr = 0, wBit = 0;
	BYTE	bParam[DATATRACE_MAX_BUFF] = {0};
	WORD	*pwRecvRet = NULL;
	/*変化があるかどうかﾁｪｯｸ*/
	/*通信可能かどうかﾁｪｯｸ*/
	DEBUG_PRINT("SetTraceParamCJ1 (S)\n");
	if (DATATRACE_SELECT_INIT == getSelectedHostNo()) {
		return(ERRID_NO_HOST);
	}
	/*ﾊﾞｯﾌｧ初期化*/
	memset(bParam, '\0', sizeof(bParam));
	/*ｱﾄﾞﾚｽ設定ﾁｪｯｸ*/
	if (
		(0 == getBitAddrCount())		&&
		(0 == getChannelAddrCount())
		) {
		return(ERRID_NO_ADDR);
	}
	/******************************/
	/*** ﾄﾚｰｽﾊﾟﾗﾒｰﾀ作成			***/
	/******************************/
	pwRecvRet = (WORD*)bParam;
	/*ﾊﾟﾗﾒｰﾀ*/
	pwRecvRet[0] = 0x2305;
	pwRecvRet[1] = 0x5100;
	if (GRAPHDATA_ONE == getChannelAddrUnit()) {							/*登録ﾁｬﾈﾙｱﾄﾞﾚｽ数*/
		/*1WORD*/
		pwRecvRet[1] = pwRecvRet[1] | (getChannelAddrCount() << 5);
	}
	else {
		/*2WORD*/
		pwRecvRet[1] = pwRecvRet[1] | ((getChannelAddrCount() * 2) << 5);
	}
	pwRecvRet[1] = pwRecvRet[1] | getBitAddrCount();						/*登録接点ｱﾄﾞﾚｽ数*/
	/*ﾃﾞｨﾚｲ回数*/
	if (0 > getTriggerDelay()) {
		wWork = (WORD)(getTriggerDelay() * (-1));
		wWork = (wWork | 0x8000);
	}
	else {
		wWork = (WORD)getTriggerDelay();
	}
	pwRecvRet[3] = wWork;
	/*読出後計算用に保存	*/
	setDelayTime(getTriggerDelay());
	/*ｻﾝﾌﾟﾘﾝｸﾞ*/
	if (SAMPKIND_CYCLE == getSamplingKind()) {				/*ｻｲｸﾙ毎*/
		pwRecvRet[4] = 0xFFFF;
	}
	else {													/*固定間隔*/
		pwRecvRet[4] = getSamplingInterval();
	}
	/*ﾄﾘｶﾞ設定*/
	wKind = getTriggerAddrKind();
	wAddr = getTriggerAddrNo();
	wBit = getTriggerAddrBitPos();
	/*ﾄﾘｶﾞ種別設定*/
	pwRecvRet[5] = (getAddrTableBit(wKind) << 8) | (wAddr >> 8);
	/*CUﾁｪｯｸ*/
	if (ADDRKIND_CU == wKind) {
		/*CUの場合0x8000足しておく*/
		pwRecvRet[5] = pwRecvRet[5] | 0x0080;
	}
	pwRecvRet[6] = (wAddr << 8) | wBit;
	/*ｴｯｼﾞ*/
	if (EDGEKIND_UP == getTriggerEdge()) {		/*0:立上り、1:立下り*/
		pwRecvRet[7] = 0x00;					/*立上り*/
	}
	else {
		pwRecvRet[7] = (0x01 << 8);				/*立下り*/
	}
	/*ﾁｬﾈﾙｱﾄﾞﾚｽ*/
	for (i = 0; i < getChannelAddrCount(); i++) {
		/*ﾁｬﾈﾙﾃﾞｰﾀｻｲｽﾞﾁｪｯｸ*/
		if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
			/*設定取得*/
			wKind = getChannelAddrKind(i);		/*種別		*/
			wAddr = getChannelAddrNo(i);		/*ｱﾄﾞﾚｽ		*/
			wWork = getAddrTableChannel(wKind);	/*種別設定値*/
			/*種別、ｱﾄﾞﾚｽ(上位2バイト)設定*/
			pwRecvRet[10 + (i * 2)] = (wWork << 8) | (wAddr >> 8);
			if (ADDRKIND_CNT == wKind) {
				/*CNTの場合ｱﾄﾞﾚｽに0x8000足しておく*/
				pwRecvRet[10 + (i * 2)] = pwRecvRet[10 + (i * 2)] | 0x0080;
			}
			/*ｱﾄﾞﾚｽ(下位2バイト)、ﾋﾞｯﾄ位置設定*/
			pwRecvRet[11 + (i * 2)] = (wAddr << 8);
		}
		else {											/*2WORD*/
			/*設定取得*/
			wKind = getChannelAddrKind(i);		/*種別		*/
			wAddr = getChannelAddrNo(i);		/*ｱﾄﾞﾚｽ		*/
			wWork = getAddrTableChannel(wKind);	/*種別設定値*/
			/*------------------*/
			/*1WORD目ｱﾄﾞﾚｽ設定	*/
			/*------------------*/
			/*種別、ｱﾄﾞﾚｽ(上位2バイト)設定*/
			pwRecvRet[10 + (i * 4)] = (wWork << 8) | (wAddr >> 8);
			if (ADDRKIND_CNT == wKind) {
				/*CNTの場合ｱﾄﾞﾚｽに0x8000足しておく*/
				pwRecvRet[10 + (i * 4)] = pwRecvRet[10 + (i * 4)] | 0x0080;
			}
			/*ｱﾄﾞﾚｽ(下位2バイト)、ﾋﾞｯﾄ位置設定*/
			pwRecvRet[11 + (i * 4)] = (wAddr << 8);
			/*------------------*/
			/*2WORD目ｱﾄﾞﾚｽ設定	*/
			/*------------------*/
			/*ｱﾄﾞﾚｽ番号ｲﾝｸﾘﾒﾝﾄ*/
			wAddr += 1;
			/*種別、ｱﾄﾞﾚｽ(上位2バイト)設定*/
			pwRecvRet[10 + (i * 4) + 2] = (wWork << 8) | (wAddr >> 8);
			if (ADDRKIND_CNT == wKind) {
				/*CNTの場合ｱﾄﾞﾚｽに0x8000足しておく*/
				pwRecvRet[10 + (i * 4) + 2] = pwRecvRet[10 + (i * 4) + 2] | 0x0080;
			}
			/*ｱﾄﾞﾚｽ(下位2バイト)、ﾋﾞｯﾄ位置設定*/
			pwRecvRet[11 + (i * 4) + 2] = (wAddr << 8);
		}
	}
	/*接点ｱﾄﾞﾚｽ*/
	for (i = 0; i < getBitAddrCount(); i++) {
		/*設定取得*/
		wKind = getBitAddrKind(i);		/*種別		*/
		wAddr = getBitAddrNo(i);		/*ｱﾄﾞﾚｽ		*/
		wBit = getBitAddrBitPos(i);		/*ﾋﾞｯﾄ位置	*/
		wWork = getAddrTableBit(wKind);	/*種別設定値*/
		/*種別ﾁｪｯｸ*/
		if (ADDRKIND_CF == wKind) {				/*種別がCFの場合*/
			wAddr = GetCFAddrPDT2PLC(wAddr);
		}
		/*種別、ｱﾄﾞﾚｽ(上位2バイト)設定*/
		pwRecvRet[22 + (i * 2)] = (wWork << 8) | (wAddr >> 8);
		/*CUﾁｪｯｸ*/
		if (ADDRKIND_CU == wKind) {
			/*CUの場合ｱﾄﾞﾚｽに0x8000足しておく*/
			pwRecvRet[22 + (i * 2)] = pwRecvRet[22 + (i * 2)] | 0x0080;
		}
		/*ｱﾄﾞﾚｽ(下位2バイト)、ﾋﾞｯﾄ位置設定*/
		pwRecvRet[23 + (i * 2)] = (wAddr << 8) | (wBit & 0xFF);
	}
	/******************************/
	/*** ﾄﾚｰｽﾊﾟﾗﾒｰﾀ設定ｺﾏﾝﾄﾞ発行***/
	/******************************/
	nRet = WriteTraceParamComCJ1(bParam);
	if (0 != nRet) {
		return(ERRID_SET_TRACEPARAM_ERR);
	}
	/*初期化済みﾌﾗｸﾞON*/
	setInitializeConfigData(BIT_ON);

	return(0);
}

/*
 *	<summary>		:	ﾄﾚｰｽﾊﾟﾗﾒｰﾀ設定処理(CJ2用)
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	PLCにﾄﾚｰｽﾊﾟﾗﾒｰﾀを設定する
 */
static void cpy_TRACE_PARAM_DATA_CJ2( void *pTo, void *pFrom )
{

	PTRACE_PARAM_DATA_CJ2 pOS9 = (PTRACE_PARAM_DATA_CJ2)pFrom;
	BYTE *pOrg = (BYTE *)pTo;
	
	
	memcpy( (void *)&pOrg[0], (void *)&pOS9->wTraceKind, 2 );			/*WORD					wTraceKind;      (2Byte)*/
	memcpy( (void *)&pOrg[2], (void *)&pOS9->wTriggerKind, 2 ); 		/*WORD					wTriggerKind;    (2Byte)*/
	memcpy( (void *)&pOrg[4], (void *)&pOS9->wBitCount, 2 );			/*WORD					wBitCount;       (2Byte)*/
	memcpy( (void *)&pOrg[6], (void *)&pOS9->wChannelCount, 2 );		/*WORD					wChannelCount;   (2Byte)*/
	memcpy( (void *)&pOrg[8], (void *)&pOS9->wTaskID, 2 );				/*WORD					wTaskID;         (2Byte)*/
	memcpy( (void *)&pOrg[10], (void *)&pOS9->dwDelay, 4 ); 			/*DWORD					dwDelay;         (4Byte)*/
	memcpy( (void *)&pOrg[14], (void *)&pOS9->dwSampling, 4 );			/*DWORD					dwSampling;      (4Byte)*/
	memcpy( (void *)&pOrg[18], (void *)&pOS9->wTrigger, 16 ); 			/*WORD					wTrigger[8];     (16Byte)*/
	memcpy( (void *)&pOrg[34], (void *)&pOS9->wStart, 2 ); 				/*WORD					wStart;          (2Byte)*/
	memcpy( (void *)&pOrg[36], (void *)&pOS9->dwSamplingCount, 4 ); 	/*DWORD					dwSamplingCount; (4Byte)*/
	memcpy( (void *)&pOrg[40], (void *)&pOS9->wReserve1, 20 );			/*WORD					wReserve1[10];(20Byte)*/
	memcpy( (void *)&pOrg[60], (void *)&pOS9->wTraceArea, 2 ); 			/*WORD					wTraceArea;   (2Byte)*/
	memcpy( (void *)&pOrg[62], (void *)&pOS9->wTraceBlock, 2 );			/*WORD					wTraceBlock;  (2Byte)*/
	memcpy( (void *)&pOrg[64], (void *)&pOS9->stBit, (6*31) );	 		/*TRACE_ADDR_INFO_CJ2	stBit[31];    (186Byte)*/
	memcpy( (void *)&pOrg[250], (void *)&pOS9->wReserve2, (2*3) ); 		/*WORD					wReserve2[3]; (6Byte)*/
	memcpy( (void *)&pOrg[256], (void *)&pOS9->stChannel, (6*16) ); 	/*TRACE_ADDR_INFO_CJ2	stChannel[16];(96Byte)*/
	memcpy( (void *)&pOrg[352], (void *)&pOS9->wReserve3, (2*74) );		/*WORD					wReserve3[74];(148Byte)*/
	
} /* TRACE_PARAM_DATA_CJ2 ( Size = 500 ) */


short SetTraceParamCJ2()
{
	int		nRet = 0;
	WORD	i = 0, j = 0;
	WORD	wWork = 0;
	WORD	wKind = 0, wAddr = 0, wBit = 0;
	DWORD	dwTemp = 0;
	BYTE	bParam[DATATRACE_MAX_BUFF] = "";
	TRACE_PARAM_DATA_CJ2	*pstParam = NULL;
	/*変化があるかどうかﾁｪｯｸ*/
	/*通信可能かどうかﾁｪｯｸ*/
	DEBUG_PRINT("SetTraceParamCJ2 (S)\n");
	if (DATATRACE_SELECT_INIT == getSelectedHostNo()) {
		return(ERRID_NO_HOST);
	}
	memset(bParam, '\0', sizeof(bParam));
	/*ｱﾄﾞﾚｽ設定ﾁｪｯｸ*/
	if (
		(0 == getBitAddrCount())		&&
		(0 == getChannelAddrCount())
		) {
		return(ERRID_NO_ADDR);
	}
	pstParam = (TRACE_PARAM_DATA_CJ2*)calloc(sizeof(TRACE_PARAM_DATA_CJ2),1);
	if(!pstParam) {
		return ERRID_SET_TRACEPARAM_ERR;
	}
	/******************************/
	/*** ﾄﾚｰｽﾊﾟﾗﾒｰﾀ作成			***/
	/******************************/
	/*ﾊﾟﾗﾒｰﾀ*/
	bParam[0] = 0x23;
	bParam[1] = 0x85;
	pstParam->wTraceKind = 0x0005;						/*ﾄﾚｰｽ種別：ﾃﾞｰﾀﾄﾚｰｽ*/
	pstParam->wTriggerKind = 0x0001;					/*ﾄﾘｶﾞ種別：接点立上り/立下り*/
	pstParam->wBitCount = getBitAddrCount();			/*接点数*/
	pstParam->wChannelCount = getChannelAddrCount();	/*ﾁｬﾈﾙ数*/
	/*ﾃﾞｨﾚｲ回数*/
	if (0 > getTriggerDelay()) {
		dwTemp = (getTriggerDelay() | 0xFFFF0000);
	}
	else {
		dwTemp = (DWORD)getTriggerDelay();
	}
	pstParam->dwDelay = dwTemp;
	/*読出後計算用に保存	*/
	setDelayTime(getTriggerDelay());
	/*ｻﾝﾌﾟﾘﾝｸﾞ*/
	if (SAMPKIND_CYCLE == getSamplingKind()) {				/*ｻｲｸﾙ毎*/
		pstParam->dwSampling = 0xFFFFFFFF;
	}
	else {													/*固定間隔*/
		/*CJ2ではPLCには10倍した値で設定されているため、読み出した値を10倍する*/
		pstParam->dwSampling = (DWORD)getSamplingInterval()*10;
	}
	/*ﾄﾘｶﾞ設定*/
	wKind = getTriggerAddrKind();
	wAddr = getTriggerAddrNo();
	wBit = getTriggerAddrBitPos();
	/*ﾄﾘｶﾞ種別設定*/
	pstParam->wTrigger[0] = 0x00;	/*ﾃﾞｰﾀ型*/
	pstParam->wTrigger[1] = (getAddrTableBit(wKind) << 8) | (wAddr >> 8);
	/*CUﾁｪｯｸ*/
	if (ADDRKIND_CU == wKind) {
		/*CUの場合0x8000足しておく*/
		pstParam->wTrigger[1] = pstParam->wTrigger[1] | 0x0080;
	}
	pstParam->wTrigger[2] = (wAddr << 8) | wBit;
	/*ｴｯｼﾞ*/
	if (EDGEKIND_UP == getTriggerEdge()) {		/*0:立上り、1:立下り*/
		pstParam->wTrigger[3] = 0x01;			/*立上り*/
	}
	else {
		pstParam->wTrigger[3] = 0x00;			/*立下り*/
	}
	/*運転開始時の動作設定(CJ2専用)*/
	if (FALSE == IsStartSettingEnable()) {		/*初期値のままの場合*/
		pstParam->wStart = 0x00;				/*停止にする*/
	}
	else {
		pstParam->wStart = getStartSetting();
	}
	/*ﾄﾚｰｽﾒﾓﾘ割り当てｴﾘｱ 書込み時=0*/
	pstParam->wTraceArea = 0x0000;
	/*ﾄﾚｰｽﾌﾞﾛｯｸ数 書込み時=0*/
	pstParam->wTraceBlock = 0x0000;
	/*接点ｱﾄﾞﾚｽ*/
	for (i = 0; i < getBitAddrCount(); i++) {
		/*ﾃﾞｰﾀ型*/
		pstParam->stBit[i].wAddr[0] = 0x00;
		/*設定取得*/
		wKind = getBitAddrKind(i);		/*種別		*/
		wAddr = getBitAddrNo(i);		/*ｱﾄﾞﾚｽ		*/
		wBit = getBitAddrBitPos(i);		/*ﾋﾞｯﾄ位置	*/
		wWork = getAddrTableBit(wKind);	/*種別設定値*/
		/*種別ﾁｪｯｸ*/
		if (ADDRKIND_CF == wKind) {				/*種別がCFの場合*/
			wAddr = GetCFAddrPDT2PLC(wAddr);
		}
		/*種別、ｱﾄﾞﾚｽ(上位2バイト)設定*/
		pstParam->stBit[i].wAddr[1] = (wWork << 8) | (wAddr >> 8);
		/*CUﾁｪｯｸ*/
		if (ADDRKIND_CU == wKind) {
			/*CUの場合ｱﾄﾞﾚｽに0x8000足しておく*/
			pstParam->stBit[i].wAddr[1] = pstParam->stBit[i].wAddr[1] | 0x0080;
		}
		/*ｱﾄﾞﾚｽ(下位2バイト)、ﾋﾞｯﾄ位置設定*/
		pstParam->stBit[i].wAddr[2] = (wAddr << 8) | (wBit & 0xFF);
	}
	/*ﾁｬﾈﾙｱﾄﾞﾚｽ*/
	for (i = 0; i < getChannelAddrCount(); i++) {
		/*ﾃﾞｰﾀ型*/
		if (GRAPHDATA_ONE == getChannelAddrUnit()) {
			pstParam->stChannel[i].wAddr[0] = 0x0201;
		}
		else {
			pstParam->stChannel[i].wAddr[0] = 0x0202;
		}
		/*設定取得*/
		wKind = getChannelAddrKind(i);		/*種別		*/
		wAddr = getChannelAddrNo(i);		/*ｱﾄﾞﾚｽ		*/
		wWork = getAddrTableChannel(wKind);	/*種別設定値*/
		/*種別、ｱﾄﾞﾚｽ(上位2バイト)設定*/
		pstParam->stChannel[i].wAddr[1] = (wWork << 8) | (wAddr >> 8);
		if (ADDRKIND_CNT == wKind) {
			/*CNTの場合ｱﾄﾞﾚｽに0x8000足しておく*/
			pstParam->stChannel[i].wAddr[1] = pstParam->stChannel[i].wAddr[1] | 0x0080;
		}
		/*ｱﾄﾞﾚｽ(下位2バイト)、ﾋﾞｯﾄ位置設定*/
		pstParam->stChannel[i].wAddr[2] = (wAddr << 8);
	}
	/******************************/
	/*** ﾄﾚｰｽﾊﾟﾗﾒｰﾀ設定ｺﾏﾝﾄﾞ発行***/
	/******************************/
	cpy_TRACE_PARAM_DATA_CJ2( &bParam[2], pstParam );
	nRet = WriteTraceParamComCJ2(bParam);
	if (0 != nRet) {
		return(ERRID_SET_TRACEPARAM_ERR);
	}
	/*初期化済みﾌﾗｸﾞON*/
	setInitializeConfigData(BIT_ON);

	memory_free(pstParam);
	return(0);
}

/*
 *	<summary>		:	ﾒｯｾｰｼﾞ行数、ｻｲｽﾞ取得
 *
 *	<parameter>		:	int *len		:O:表示ｻｲｽﾞ（横幅）単位はByte
 *						int *lines		:O:表示行数
 *						GTCHAR* pszMsg	:I:元ﾒｯｾｰｼﾞ
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽに必要な各変数を初期化する
 */
void	GetMessageCount(int *len, int *lines, GTCHAR* pszMsg)
{
	int			i, count, line, size;
	GTCHAR		*pszText = pszMsg;

	/* 行数のカウント */
	count = line = size= *len = *lines = 0;

	DEBUG_PRINT("GetMessageCount pszMsg[%s]\n",pszMsg);

	for (i = 0; *pszText != '\0'; pszText++) {
		/* 改行コード確認 '\r\n'で改行*/
		if (((0 != i) && (*(pszText - 1) == 0x0d)) && (*pszText == 0x0a)) {
			if (size < count) {
				size = count;
			}
			line++;
			i = 0;
			count = 0;
			continue;
		}
		else {
			i++;
		}
/**************************************************************************/
/***ﾃﾞｰﾀﾓｼﾞｭｰﾙからﾒｯｾｰｼﾞを取得する場合、取得したﾃﾞｰﾀをそのまま使用		***/
/***（ﾕﾆｺｰﾄﾞのまま）する場合、以下の処理が必要							***/
/***ﾏﾙﾁﾊﾞｲﾄ変換した後にこの関数を呼ぶなら不要							***/
/**************************************************************************/
#ifdef _UNICODE
		/// 全角／半角ｺｰﾄﾞか判断しﾊﾞｲﾄ数をそれぞれｲﾝｸﾘﾒﾝﾄする
		/// APT02-121 影響範囲としてシステム言語が英語を考慮
		if (LANGUAGE_J == GRCGetLocale()) {
			/// システム言語が日本語：SJISコードで確認
			if (
				(*pszText <  0x00A0) || (*pszText == 0xF8F0)  ||	/* 半角バイト数カウントアップ   */
#ifdef __FONT_CHECK__ /* NSV4では修正しないが将来対応するかもしれない */
				(*pszText == 0x00B4) || (*pszText == 0x00A8)  ||	/* [´],[¨] */
				(*pszText == 0x00B1) || (*pszText == 0x00D7)  ||	/* [±],[×] */
				(*pszText == 0x00F7) || (*pszText == 0x00B0)  ||	/* [÷],[°] */
				(*pszText == 0x00A7) ||								/* [§] */
#endif
			    ((*pszText >= 0xFF61) && (*pszText <= 0xFF9F))
				) {
				count += 1;	/* 半角 */
			}
			else {
				count += 2;	/* 全角 */
			}
		}
		else {
			/// システム言語が英語：Latin1と全角コード範囲で確認
			if (
				*pszText <= 0x00FF ||	/* Latin1は半角 */
				*pszText == 0xF8F0 ||	/* 半角バイト数カウントアップ   */
				(*pszText >= 0xFF61 && *pszText <= 0xFF9F)
				) {
				count += 1;	/* 半角 */
			}
			else {
				count += 2;	/* 全角 */
			}
		}
#else	/*#ifdef _UNICODE*/
		count += 1;
#endif	/*#ifdef _UNICODE*/
	}

	/// 2002.12.19 mod by S.Nakata
	/// JCCE不具合：pszText[i-1]となっておりﾎﾟｲﾝﾀが進んだところから参照して
	/// いたため、不正アクセスを起こしていた。現在の位置から確認するように修正
	if ((i > 0) && (*(pszText - 1) != 0x0d)) {	
//	if ((i > 0) && (*(pszText - 1) != '\n')) {	
		// 最後が0dでない時は行数を増やす
		line++;
	}
	if (size < count) {
		size = count;
	}

	*lines = line;
	*len = size;
}

/*
 *	<summary>		:	ﾄﾚｰｽ状態読出処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽの状態を取得する
 */
int		ReadTraceStatus(WORD* pwStatus)
{
	int		nRet = 0;
	/*機種ﾁｪｯｸ*/
	if (PLC_MODEL_CJ2 == getHostModel()) {	/*CJ2*/
		nRet = ReadTraceStatusComCJ2(pwStatus);
	}
	else {									/*CJ2以外*/
		nRet = ReadTraceStatusComCJ1(pwStatus);
	}
	if (0 != nRet) {
		nRet = ERRID_READ_TRACEAREA_ERR;
	}
	return(nRet);
}

/*
 *	<summary>		:	ﾃﾞｰﾀﾄﾚｰｽ実行処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽを実行する
 */
int		ExecDataTrace()
{
	int		nRet = 0;
	/*機種ﾁｪｯｸ*/
	if (PLC_MODEL_CJ2 == getHostModel()) {	/*CJ2*/
		/*nRet = SendReceiveExecComCJ2();*/
		nRet = SendReceiveExecComCJ1();
	}
	else {									/*CJ2以外*/
		nRet = SendReceiveExecComCJ1();
	}
	if (0 != nRet) {
		nRet = ERRID_EXEC_TRACE_ERR;
	}
	return(nRet);
}

/*
 *	<summary>		:	ﾃﾞｰﾀﾄﾚｰｽ停止処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽを停止する
 */
int		StopDataTrace()
{
	int		nRet = 0;
	/*機種ﾁｪｯｸ*/
	if (PLC_MODEL_CJ2 == getHostModel()) {	/*CJ2*/
		nRet = SendReceiveStopCom();
	}
	else {									/*CJ2以外*/
		nRet = SendReceiveStopCom();
	}
	if (0 != nRet) {
		nRet = ERRID_STOP_TRACE_ERR;
	}
	return(nRet);
}

/*
 *	<summary>		:	ﾃﾞｰﾀﾄﾚｰｽﾄﾘｶﾞON処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0未満	:異常終了
 *
 * 	<description>	:	ﾃﾞｰﾀﾄﾚｰｽのﾄﾘｶﾞをONする
 */
int		TriggerDataTrace()
{
	int		nRet = 0;
	/*機種ﾁｪｯｸ*/
	if (PLC_MODEL_CJ2 == getHostModel()) {	/*CJ2*/
		nRet = SendReceiveTriggerCom();
	}
	else {									/*CJ2以外*/
		nRet = SendReceiveTriggerCom();
	}
	if (0 != nRet) {
		nRet = ERRID_TRIGGER_TRACE_ERR;
	}
	return(nRet);
}

/*
 *	<summary>		:	画面ｷｬﾌﾟﾁｬ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0以外	:異常終了
 *
 * 	<description>	:	API.lの画面ｷｬﾌﾟﾁｬ関数を使用して、
 *						CFに画面ｲﾒｰｼﾞをﾋﾞｯﾄﾏｯﾌﾟで保存する
 */
int	ScreenCapture()
{
	int				nRet = 0;
	error_code		nCFState = 0;		// CF状態
	LPRSTFLGS		PrtFlags = {0};		// Ver4:プリンタ用構造体
	LPRSTATUS		PrtStatus = {0};	// Ver4:プリンタ稼動状況
	const	short	sWaitCount = 5;		/*BUSYﾁｪｯｸ数(暫定)*/
	/*ｽﾃｰﾀｽﾁｪｯｸ*/
	checkLPR_BSY(&PrtStatus);
	if (PrtStatus.busy_PrintOut) {
		nRet = ERRID_MEMORYCARD_OPEN_ERR;
		goto EXIT_ScreenCapture;
	}
	/*ﾒﾓﾘｶｰﾄﾞの状態取得*/
	nCFState = CF_PullState();
	/*ﾒﾓﾘｶｰﾄﾞﾁｪｯｸ*/
	if (CF_PULLSTATE_NOCF == nCFState) {
		/*ﾒﾓﾘｶｰﾄﾞが差さっていない場合,または未使用の状態*/
		nRet = ERRID_MEMORYCARD_OPEN_ERR;
		goto EXIT_ScreenCapture;
	}
	/*引数設定*/
	PrtFlags.start_HardCopy		= LPR_START_UP;
	PrtFlags.stop_HardCopy		= LPR_START_DOWN;
	PrtFlags.start_TestPrint	= LPR_START_DOWN;
	PrtFlags.start_HeadClean	= LPR_START_DOWN;
	PrtFlags.start_StatRead		= LPR_START_DOWN;
	PrtFlags.sw_Copy2File		= LPR_SW_FILE;		/*保存先はﾌｧｲﾙ*/
	PrtFlags.sw_FileSavePath	= LPR_SW_CAPTURE;	/*[/at0/log/capture]*/
	/*画面ｷｬﾌﾟﾁｬ実行*/
	nRet = startLPR_TSK(PrtFlags, gfxdev);
	if (LPRTSK_START_SUCCESS != nRet) {
		/*ｷｬﾌﾟﾁｬ実行失敗*/
		nRet = ERRID_MEMORYCARD_OPEN_ERR;
	}
	else {
		/*busyが落ちるまで待つ(最大2.5秒)*/
		for (short i = 0; i < sWaitCount; i++) {
			/*500ms待つ*/
			Sleep(500);
			/*ｽﾃｰﾀｽﾁｪｯｸ*/
			checkLPR_BSY(&PrtStatus);
			if (!PrtStatus.busy_PrintOut) {		/*busyﾁｪｯｸ*/
				break;							/*busyが落ちたので終了*/
			}
		}
	}
EXIT_ScreenCapture:;
	return(nRet);
}

/*
 *	<summary>		:	画面ｷｬﾌﾟﾁｬ結果ﾁｪｯｸ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0以外	:異常終了
 *
 * 	<description>	:	API.lの画面ｷｬﾌﾟﾁｬ関数の実行結果ﾁｪｯｸ
 */
int		CheckScreenCapture()
{
	int			nRet= 0;
	LPRSTATUS	PrtStatus = {0};	// Ver4:プリンタ稼動状況
	/*ｽﾃｰﾀｽﾁｪｯｸ*/
	checkLPR_BSY(&PrtStatus);
	if (0 != PrtStatus.error_Printer) {			/*ｴﾗｰ発生*/
		nRet = ERRID_CF_WRITE_ERR;
	}
	return(nRet);
}

/*
 *	<summary>		:	WCHAR→MultiByte変換
 *
 *	<parameter>		:	WCHAR	*pwszSrc
 *						char	*pszDst
 *						int		nBuffSize
 *
 *	<return>		:	変換後のﾏﾙﾁﾊﾞｲﾄ文字列のﾊﾞｲﾄ数
 *
 * 	<description>	:
 */
static	int	ConvWtoM(WCHAR *pwszSrc, char *pszDst, int nBuffSize)
{
	return(WideCharToMultiByte(0, 0, pwszSrc, -1, pszDst, nBuffSize, NULL, NULL));
}

/*
 *	<summary>		:	ﾄﾚｰｽﾊﾟﾗﾒｰﾀおよびﾃﾞｰﾀCSV保存
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0		:正常終了
 *						0以外	:異常終了
 *
 * 	<description>	:	保持しているﾄﾚｰｽﾊﾟﾗﾒｰﾀおよびﾃﾞｰﾀを
 *						CFにCSVﾌｧｲﾙ保存する
 */
int	SaveCSVFile()
{
	int				nRet = 0, rc = 0;
	long			i = 0, j = 0;
	char			szFname[MAX_PATH + 1] = {0};
	char			szData[128] = {0}, szItem[128] = {0}, szBuf[128] = {0};
	char			szWrite[DATATRACE_MAX_BUFF] = {0};
	error_code		nCFState = 0;	// CF状態
	WORD			wStrID = 0;
	FILE			*fp = NULL;
	SYSTEMTIME		stRead = {0};
	SYSTEMTIME		stNow = {0};

	const	WORD	wStrID_TraceMode	=	ID_STRING00230;
	const	WORD	wStrID_ItemTCflg[]	=	{ID_STRING00045, ID_STRING00046};
	const	WORD	wStrID_Edge[]		=	{ID_STRING00188, ID_STRING00189};
	const	WORD	wStrID_Samp[]		=	{ID_STRING00072, ID_STRING00073};
	const	WORD	wStrID_Unit[]		=	{ID_STRING00238, ID_STRING00239};
	const	WORD	wStrID_BitFormat[]	=	{ID_STRING00242, ID_STRING00243};
	const	WORD	wStrID_SampUnit[]	=	{ID_STRING00051, ID_STRING00050};

	/*読込ﾃﾞｰﾀがあるかﾁｪｯｸ*/
	if ((0 < getBitAddrCount()) || (0 < getChannelAddrCount())) {	/*登録ｱﾄﾞﾚｽがあるか？*/
		if ((0 == getBitDataCount()) && (0 == getChannelDataCount())) {
			/*ﾃﾞｰﾀなしｴﾗｰ*/
			nRet = ERRID_NO_READ_DATA_ERR;
			goto EXIT_SaveCSVFile;
		}
	}
	else {
		/*ﾃﾞｰﾀなしｴﾗｰ*/
		nRet = ERRID_NO_READ_DATA_ERR;
		goto EXIT_SaveCSVFile;
	}
	/*ﾒﾓﾘｶｰﾄﾞの状態取得*/
	nCFState = CF_PullState();
	/*ﾒﾓﾘｶｰﾄﾞﾁｪｯｸ*/
	if (CF_PULLSTATE_NOCF == nCFState) {
		/*ﾒﾓﾘｶｰﾄﾞが差さっていない場合,または未使用の状態*/
		nRet = ERRID_SAVE_DATA_ERR;
		goto EXIT_SaveCSVFile;
	}
	/*ﾌｫﾙﾀﾞﾁｪｯｸ "/at0/Log/Trace"*/
#ifndef _LINUX //[NSV3 Porting] にならう
	if (access(SAVE_CSV_PATH, S_IFDIR)) {
#else
	if (access(SAVE_CSV_PATH, 0)) {
#endif
		/*ﾌｫﾙﾀﾞﾁｪｯｸ "/at0/Log"*/
#ifndef _LINUX //[NSV3 Porting] にならう
		if (access(SAVE_CSV_ROOT_PATH, S_IFDIR)) {
#else
		if (access(SAVE_CSV_ROOT_PATH, 0)) {
#endif
			/*ﾌｫﾙﾀﾞ作成 "/at0/Log"*/
			if (CF_makdir(SAVE_CSV_ROOT_PATH, 0, 0) != 0) {
				/*フォルダ作成で失敗したらここで抜ける(CFが無い場合CF_openでﾒﾓﾘﾘｰｸ?)*/
				nRet = ERRID_CF_OPEN_ERR;
				goto EXIT_SaveCSVFile;
			}
		}
		/*ﾌｫﾙﾀﾞ作成 "/at0/Log/Trace"*/
		if (CF_makdir(SAVE_CSV_PATH, 0, 0) != 0) {
			/*フォルダ作成で失敗したらここで抜ける(CFが無い場合CF_openでﾒﾓﾘﾘｰｸ?)*/
			nRet = ERRID_CF_OPEN_ERR;
			goto EXIT_SaveCSVFile;
		}
	}
	/*読出し取得*/
	getReadTime(&stRead);
	/*現在日時取得*/
	GetLocalTime(&stNow);
	/*ﾌｧｲﾙ名取得*/
	sprintf(
			szFname,
			"%s/PTD_%02d%02d%02d_%02d%02d%02d.csv",
			SAVE_CSV_PATH,			/*"/at0/Log/Trace"*/
			(stNow.wYear % 100),	/*年(下2桁)*/
			stNow.wMonth,			/*月*/
			stNow.wDay,				/*日*/
			stNow.wHour,			/*時*/
			stNow.wMinute,			/*分*/
			stNow.wSecond			/*秒*/
			);
	/*ﾌｧｲﾙｵｰﾌﾟﾝ*/
	fp = CF_open(szFname, "w");
	if (NULL == fp) {
		/*CFｵｰﾌﾟﾝｴﾗｰ*/
		nRet = ERRID_CF_OPEN_ERR;
		goto EXIT_SaveCSVFile;
	}
	/************************************/
	/*ﾍｯﾀﾞ部出力						*/
	/************************************/
	for (i = 0; gstItemConvTable[i].wItem != CSV_ITEM_MAX; i++) {
		/*項目名用文字列ID取得*/
		wStrID = getItemNameToStringID(i);
		/*ﾊﾞｯﾌｧｸﾘｱ*/
		memset(szItem, 0x00, sizeof(szItem));
		memset(szBuf, 0x00, sizeof(szBuf));
		memset(szData, 0x00, sizeof(szData));
		/*空き行ﾁｪｯｸ*/
		if (DATATRACE_SELECT_INIT != wStrID) {
			/*項目名取得*/
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(wStrID), szBuf, sizeof(szBuf));
			strcpy(szItem, szBuf);
#else	/*#ifdef _UNICODE*/
			strcpy(szItem, GRCLoadString(wStrID));
#endif	/*#ifdef _UNICODE*/
		}
		/*各項目保存*/
		switch (i) {
		case CSV_ITEM_TRACE_PROPERTY:	/*ﾄﾚｰｽﾌﾟﾛﾊﾟﾃｨ*/
			sprintf(szItem, "[%s]", szBuf);
			break;
		case CSV_ITEM_TRACE_MODE:		/*ﾄﾚｰｽﾓｰﾄﾞ*/
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(wStrID_TraceMode), szData, sizeof(szData));
#else	/*#ifdef _UNICODE*/
			strcpy(szData, GRCLoadString(wStrID_TraceMode));
#endif	/*#ifdef _UNICODE*/
			break;
		case CSV_ITEM_READ_TIME:		/*読出し日時*/
			sprintf(
					szData,
					"%02d/%02d/%02d %02d:%02d:%02d",
					(stRead.wYear % 100),	/*年(下2桁)*/
					stRead.wMonth,			/*月*/
					stRead.wDay,			/*日*/
					stRead.wHour,			/*時*/
					stRead.wMinute,			/*分*/
					stRead.wSecond			/*秒*/
					);
			break;
		case CSV_ITEM_HOST:				/*ﾎｽﾄ名*/
#ifdef _UNICODE
			ConvWtoM(getHostName(getSelectedHostNo()), szData, sizeof(szData));
#else	/*#ifdef _UNICODE*/
			strcpy(szData, getHostName(getSelectedHostNo()));
#endif	/*#ifdef _UNICODE*/
			break;
		case CSV_ITEM_CPU:				/*接続先機種*/
			strcpy(szData, getHostCPUName());
			break;
		case CSV_ITEM_TRIGGER:
			break;
		case CSV_ITEM_TRIGGER_ADDR:	/*ﾄﾘｶﾞｱﾄﾞﾚｽ*/
			memset(szBuf, 0x00, sizeof(szBuf));
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(getAddrTableID(getTriggerAddrKind())), szBuf, sizeof(szBuf));
#else	/*#ifdef _UNICODE*/
			strcpy(szBuf, GRCLoadString(getAddrTableID(getTriggerAddrKind()));
#endif	/*#ifdef _UNICODE*/
			if (
				(ADDRKIND_TU == getTriggerAddrKind()) ||	/*TU,CU,CFはﾋﾞｯﾄ位置なし*/
				(ADDRKIND_CU == getTriggerAddrKind()) ||
				(ADDRKIND_CF == getTriggerAddrKind())
				) {
				sprintf(szData, "%s%05d", szBuf, getTriggerAddrNo());
			}
			else {
				sprintf(szData, "%s%05d%02d", szBuf, getTriggerAddrNo(), getTriggerAddrBitPos());
			}
			break;
		case CSV_ITEM_TCFLG:		/*TIM/CNTﾌﾗｸﾞ(OFF固定)*/
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(wStrID_ItemTCflg[0]), szData, sizeof(szData));
#else	/*#ifdef _UNICODE*/
			strcpy(szData, GRCLoadString(wStrID_ItemTCflg[0]));
#endif	/*#ifdef _UNICODE*/
			break;
		case CSV_ITEM_EDGE:			/*ﾄﾘｶﾞ　ｴｯｼﾞ*/
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(wStrID_Edge[getTriggerEdge()]), szData, sizeof(szData));
#else	/*#ifdef _UNICODE*/
			strcpy(szData, GRCLoadString(wStrID_Edge[getTriggerEdge()]));
#endif	/*#ifdef _UNICODE*/
			break;
		case CSV_ITEM_DELAY:		/*ﾄﾘｶﾞ　ﾃﾞｨﾚｲ*/
			sprintf(szData, "%d", getTriggerDelay());
			break;
		case CSV_ITEM_SAMPLING:
			break;
		case CSV_ITEM_SAMP_KIND:	/*ｻﾝﾌﾟﾘﾝｸﾞ*/
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(wStrID_Samp[getSamplingKind()]), szItem, sizeof(szItem));
#else	/*#ifdef _UNICODE*/
			strcpy(szItem, GRCLoadString(wStrID_Samp[getSamplingKind()]));
#endif	/*#ifdef _UNICODE*/
			if (SAMPKIND_CYCLE == getSamplingKind()) {				/*ｻｲｸﾙ毎*/
				szData[0] = 'C';
			}
			else {													/*固定間隔*/
				sprintf(szData, "%d", getSamplingInterval());
			}
			break;
		case CSV_ITEM_DATA_SIZE:		/*ﾁｬﾈﾙｻｲｽﾞ*/
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(wStrID_Unit[getChannelAddrUnit()]), szData, sizeof(szData));
#else	/*#ifdef _UNICODE*/
			strcpy(szData, GRCLoadString(wStrID_Unit[getChannelAddrUnit()]));
#endif	/*#ifdef _UNICODE*/
			break;
		case CSV_ITEM_EMPTY_1:
			break;
		case CSV_ITEM_TRACE_FORMAT:
			sprintf(szItem, "[%s]", szBuf);
			break;
		case CSV_ITEM_BIT_FORMAT:
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(wStrID_BitFormat[getBitAddrValFmt()]), szData, sizeof(szData));
#else	/*#ifdef _UNICODE*/
			strcpy(szData, GRCLoadString(wStrID_BitFormat[getBitAddrValFmt()]));
#endif	/*#ifdef _UNICODE*/
			break;
		case CSV_ITEM_CHANNEL_FORMAT:
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(getChannelFormatStrID(getChannelFormat())), szData, sizeof(szData));
#else	/*#ifdef _UNICODE*/
			strcpy(szData, GRCLoadString(getChannelFormatStrID(getChannelFormat())));
#endif	/*#ifdef _UNICODE*/
			break;
		case CSV_ITEM_EMPTY_2:
			break;
		case CSV_ITEM_TRACE_DATA:
			sprintf(szItem, "[%s]", szBuf);
			break;
		}
		rc = fprintf(fp, "%s,%s\n", szItem, szData);
		if (0 >= rc) {
			nRet = ERRID_CF_WRITE_ERR;
			goto EXIT_SaveCSVFile;
		}
	}
	/************************************/
	/*ﾃﾞｰﾀ部項目名出力					*/
	/************************************/
	/*ｻﾝﾌﾟﾘﾝｸﾞ設定*/
	memset(szData, 0x00, sizeof(szData));
#ifdef _UNICODE
	ConvWtoM(GRCLoadString(wStrID_SampUnit[getSamplingKind()]), szData, sizeof(szData));
#else	/*#ifdef _UNICODE*/
	strcpy(szData, GRCLoadString(wStrID_SampUnit[getSamplingKind()]));
#endif	/*#ifdef _UNICODE*/
	sprintf(szWrite, "%s,", szData);
	/*接点ｱﾄﾞﾚｽ*/
	for (i = 0; i < getBitAddrCount(); i++) {
		memset(szBuf, 0x00, sizeof(szBuf));
		memset(szData, 0x00, sizeof(szData));
#ifdef _UNICODE
		ConvWtoM(GRCLoadString(getAddrTableID(getBitAddrKind(i))), szBuf, sizeof(szBuf));
#else	/*#ifdef _UNICODE*/
		strcpy(szBuf, GRCLoadString(getAddrTableID(getBitAddrKind(i)));
#endif	/*#ifdef _UNICODE*/
		if (
			(ADDRKIND_TU == getBitAddrKind(i)) ||	/*TU,CU,CFはﾋﾞｯﾄ位置なし*/
			(ADDRKIND_CU == getBitAddrKind(i)) ||
			(ADDRKIND_CF == getBitAddrKind(i))
			) {
			sprintf(szData, "%s%05d%,", szBuf, getBitAddrNo(i));
		}
		else {
			sprintf(szData, "%s%05d%02d,", szBuf, getBitAddrNo(i), getBitAddrBitPos(i));
		}
		strcat(szWrite, szData);
	}
	/*ﾁｬﾈﾙｱﾄﾞﾚｽ*/
	for (i = 0; i < getChannelAddrCount(); i++) {
		memset(szBuf, 0x00, sizeof(szBuf));
		memset(szData, 0x00, sizeof(szData));
#ifdef _UNICODE
		ConvWtoM(GRCLoadString(getAddrTableID(getChannelAddrKind(i))), szBuf, sizeof(szBuf));
#else	/*#ifdef _UNICODE*/
		strcpy(szBuf, GRCLoadString(getAddrTableID(getChannelAddrKind(i)));
#endif	/*#ifdef _UNICODE*/
		sprintf(szData, "%s%05d,", szBuf, getChannelAddrNo(i));
		strcat(szWrite, szData);
	}
	/*ﾌｧｲﾙに書き込み*/
	rc = fprintf(fp, "%s\n", szWrite);
	if (0 >= rc) {
		nRet = ERRID_CF_WRITE_ERR;
		goto EXIT_SaveCSVFile;
	}
	/************************************/
	/*ﾃﾞｰﾀ部出力						*/
	/************************************/
	/*ﾃﾞｰﾀ出力*/
	for (i = 0; i < getBitDataCount(); i++) {	/*接点とﾁｬﾈﾙのﾃﾞｰﾀ点数は必ず同じなので、接点で見る*/
		/*ﾊﾞｯﾌｧｸﾘｱ*/
		memset(szWrite, 0x00, DATATRACE_MAX_BUFF);
		memset(szData, 0x00, sizeof(szData));
		/*ｻﾝﾌﾟﾘﾝｸﾞ設定*/
		GetSetPosTimeStringA(i, szData);
		sprintf(szWrite, "%s,", szData);
		/*接点ｱﾄﾞﾚｽ*/
		BYTE	*pbData = NULL;
		for (j = 0; j < getBitAddrCount(); j++) {
			memset(szBuf, 0x00, sizeof(szBuf));
			memset(szData, 0x00, sizeof(szData));
			/*接点ﾃﾞｰﾀ取得*/
			pbData = getBitTraceData(j);
			/*ﾃﾞｰﾀを書式に合わせて文字列化("ON/OFF"or"1/0")*/
#ifdef _UNICODE
			ConvWtoM(GRCLoadString(getBitValueStrID(pbData[i])), szBuf, sizeof(szBuf));
#else	/*#ifdef _UNICODE*/
			strcpy(szBuf, GRCLoadString(getBitValueStrID(pbData[i]));
#endif	/*#ifdef _UNICODE*/
			/*出力ﾊﾞｯﾌｧに追加*/
			sprintf(szData, "%s,", szBuf);
			strcat(szWrite, szData);
		}
		/*ﾁｬﾈﾙｱﾄﾞﾚｽ*/
		DWORD		dwVal = 0;
		for (j = 0; j < getChannelAddrCount(); j++) {
			/*ﾁｬﾈﾙﾃﾞｰﾀ取得*/
			if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
				dwVal = (DWORD)((getChannelTraceData(j))[i]);
			}
			else {
				WORD	wHigh = 0, wLow = 0;
				/*機種ﾁｪｯｸ*/
				if (PLC_MODEL_CJ2 == getHostModel()) {			/*CJ2*/
					wHigh = (getChannelTraceData(j * 2))[i];
					wLow = (getChannelTraceData((j * 2) + 1))[i];
				}
				else {											/*CJ2以外*/
					wLow = (getChannelTraceData(j * 2))[i];
					wHigh = (getChannelTraceData((j * 2) + 1))[i];
				}
				dwVal = (DWORD)((wHigh << 16) | wLow);
			}
			/*ﾃﾞｰﾀを書式に合わせて文字列化(BIN、10進数、符号あり10進数、HEX)*/
			memset(szBuf, 0x00, sizeof(szBuf));
			GetChannelValString(dwVal, szBuf);
			/*出力ﾊﾞｯﾌｧに追加*/
			memset(szData, 0x00, sizeof(szData));
			sprintf(szData, "%s,", szBuf);
			strcat(szWrite, szData);
		}
		/*ﾌｧｲﾙに書き込み*/
		rc = fprintf(fp, "%s\n", szWrite);
		if (0 >= rc) {
			nRet = ERRID_CF_WRITE_ERR;
			goto EXIT_SaveCSVFile;
		}
	}

EXIT_SaveCSVFile:;
	/*ﾌｧｲﾙｸﾛｰｽﾞ*/
	if (NULL != fp) {
		CF_close(fp, szFname, "w");
	}

	return(nRet);
}

