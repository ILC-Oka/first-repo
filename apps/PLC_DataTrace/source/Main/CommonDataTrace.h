/*
 * $(s)
 * ファイル名
 *			CommonDataTrace.h
 *
 * 機能
 *			ﾃﾞｰﾀﾄﾚｰｽに関連する共通定義用ﾍｯﾀﾞﾌｧｲﾙ
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.00  ( 2007.11.23   向山       )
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

#define READ_DIRECT		0

#ifndef _LINUX
inline void noFunc(...){}
#endif
/*---------------------------------------------------------------------------
    enum
----------------------------------------------------------------------------*/
/*表示する画面*/
enum {
	INITSCR_DATATRACE = 0,			/*ﾃﾞｰﾀﾄﾚｰｽ*/
	INITSCR_DEVMON_REGISTERED,		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：登録ﾓﾆﾀ画面*/
	INITSCR_DEVMON_CONTINUOUS,		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：連続ﾓﾆﾀ画面*/
	INITSCR_DEVMON_ERRINFO,			/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：故障情報画面*/
	INITSCR_DEVMON_SWITCHBOX,		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：ｽｲｯﾁﾎﾞｯｸｽ*/
	INITSCR_MAX
};

/*言語番号*/
enum {
	LANGUAGE_J = 0,		/*日本語		*/
	LANGUAGE_E,			/*英語			*/
	LANGUAGE_I,			/*ｲﾀﾘｱ語		*/
	LANGUAGE_S,			/*ｽﾍﾟｲﾝ語		*/
	LANGUAGE_G,			/*ﾄﾞｲﾂ語		*/
	LANGUAGE_F,			/*ﾌﾗﾝｽ語		*/
	LANGUAGE_C,			/*中国語(簡体)	*/
	LANGUAGE_T,			/*中国語(繁体)	*/
	LANGUAGE_MAX
};
/*ﾋﾞｯﾄ定数*/
enum {
	BIT_OFF = 0,
	BIT_ON,
	BIT_MAX
};
/*ｱﾄﾞﾚｽ変更*/
enum {
	ADDR_INC = 0,
	ADDR_DEC,
	ADDR_NONE,
};
/*ﾃｰﾌﾞﾙｲﾝﾃﾞｯｸｽ*/
enum {
	TBLIDX_BTN = 0,
	TBLIDX_KIND,
	TBLIDX_ADDR,
	TBLIDX_BIT,
	TBLIDX_MAX
};
enum {
	TBLIDX_HOST_BTN = 0,
	TBLIDX_HOST_NO,
	TBLIDX_HOST_NAME,
	TBLIDX_HOST_NET,
	TBLIDX_HOST_NODE,
	TBLIDX_HOST_MAX
};
/*変数種類				*/
enum {
	ADDRKIND_CIO = 0,
	ADDRKIND_WR,
	ADDRKIND_HR,
	ADDRKIND_AR,
	ADDRKIND_TU,
	ADDRKIND_TIM,
	ADDRKIND_CU,
	ADDRKIND_CNT,
	ADDRKIND_DM,
	ADDRKIND_EM,
	ADDRKIND_EM0,
	ADDRKIND_EM1,
	ADDRKIND_EM2,
	ADDRKIND_EM3,
	ADDRKIND_EM4,
	ADDRKIND_EM5,
	ADDRKIND_EM6,
	ADDRKIND_EM7,
	ADDRKIND_EM8,
	ADDRKIND_EM9,
	ADDRKIND_EMA,
	ADDRKIND_EMB,
	ADDRKIND_EMC,
	ADDRKIND_EMD,
	ADDRKIND_EME,
	ADDRKIND_EMF,
	ADDRKIND_EM10,
	ADDRKIND_EM11,
	ADDRKIND_EM12,
	ADDRKIND_EM13,
	ADDRKIND_EM14,
	ADDRKIND_EM15,
	ADDRKIND_EM16,
	ADDRKIND_EM17,
	ADDRKIND_EM18,
	ADDRKIND_CF,
	ADDRKIND_MAX
};
/*ｴｯｼﾞ*/
enum {
	EDGEKIND_UP = 0,		/*立上り		*/
	EDGEKIND_DOWN,			/*立下り		*/
	EDGEKIND_MAX
};
/*ｻﾝﾌﾟﾘﾝｸﾞ種別*/
enum {
	SAMPKIND_FIXED = 0,		/*固定間隔		*/
	SAMPKIND_CYCLE,			/*ｻｲｸﾙ毎		*/
	SAMPKIND_MAX
};
/*運転開始時の動作設定*/
enum {
	STARTSETTING_STOP = 0,	/*停止*/
	STARTSETTING_START,		/*動作開始*/
	STARTSETTING_MAX,
};
/*ﾁｬﾈﾙｱﾄﾞﾚｽｸﾞﾗﾌﾃﾞｰﾀ単位*/
enum {
	GRAPHDATA_ONE = 0,		/*1WORD			*/
	GRAPHDATA_DOUBLE,		/*2WORD			*/
	GRAPHDATA_MAX
};
/*PLC機種*/
enum {
	PLC_MODEL_CJ1 = 0,		/*CS,CJ1		*/
	PLC_MODEL_CJ2,			/*CJ2			*/
	PLC_MODEL_MAX
};
/*CPU機種(CJ2のみ)*/
enum {
	CPU_MODEL_78 = 0,
	CPU_MODEL_77,
	CPU_MODEL_76,
	CPU_MODEL_75,
	CPU_MODEL_74,
	CPU_MODEL_MAX
};
/*CPU状態*/
enum {
	CPU_STATE_OFFLINE = 0,	/*ｵﾌﾗｲﾝ			*/
	CPU_STATE_PRG,			/*ﾌﾟﾛｸﾞﾗﾑ		*/
	CPU_STATE_MON,			/*ﾓﾆﾀ			*/
	CPU_STATE_RUN,			/*ﾗﾝ			*/
	CPU_STATE_MAX
};
/*ﾃﾞｰﾀﾄﾚｰｽ状態*/
enum {
	PDT_STATE_OFFLINE = 0,	/*ｵﾌﾗｲﾝ			*/
	PDT_STATE_IDLE,			/*ｱｲﾄﾞﾙ			*/
	PDT_STATE_READ,			/*読出中		*/
	PDT_STATE_AUTOREAD,		/*自動読出中	*/
	PDT_STATE_SAMP,			/*ｻﾝﾌﾟﾘﾝｸﾞ		*/
	PDT_STATE_TRIGGER,		/*ﾄﾘｶﾞ済み		*/
	PDT_STATE_END,			/*終了			*/
	PDT_STATE_COMP,			/*完了			*/
	PDT_STATE_MAX
};

/*接点表示方法*/
enum {
	BITADDR_VAL_STR = 0,	/*ON・OFF表示	*/
	BITADDR_VAL_NUM,		/*0・1表示		*/
	BITADDR_VAL_MAX
};

/*ﾁｬﾈﾙ値表示書式*/
enum {
	CHLADDR_FORMAT_BIN = 0,	/*BIN			*/
	CHLADDR_FORMAT_DEC,		/*10進数		*/
	CHLADDR_FORMAT_REAL,	/*符号付10進数	*/
	CHLADDR_FORMAT_HEX,		/*HEX			*/
	CHLADDR_FORMAT_MAX
};

/*ｺﾝﾄﾛｰﾙｲﾝﾃﾞｯｸｽ*/
enum {
	CTRL_IDX_KIND = 0,		/*変数種別*/
	CTRL_IDX_ADDR,			/*ｱﾄﾞﾚｽ(ﾋﾞｯﾄ位置含む)*/
	CTRL_IDX_VALUE,			/*ｶｰｿﾙ位置値*/
	CTRL_IDX_COLOR_1,		/*ﾁｬﾈﾙｸﾞﾗﾌ色-1*/
	CTRL_IDX_COLOR_2,		/*ﾁｬﾈﾙｸﾞﾗﾌ色-2*/
	CTRL_IDX_MAX
};

/*ｻﾝﾌﾟﾘﾝｸﾞ時間・単位ｺﾝﾄﾛｰﾙｲﾝﾃﾞｯｸｽ*/
enum {
	SAMP_IDX_1 = 0,
	SAMP_IDX_2,
	SAMP_IDX_3,
	SAMP_IDX_4,
	SAMP_IDX_5,
	SAMP_IDX_UNIT,
	SAMP_IDX_VALMAX,
	SAMP_IDX_VALMIN,
	SAMP_IDX_MAX
};

/*ｶｰｿﾙｺﾝﾄﾛｰﾙｲﾝﾃﾞｯｸｽ*/
enum {
	CUR_IDX_POLY = 0,		/*多角形		*/
	CUR_IDX_LINE,			/*直線			*/
	CUR_IDX_MAX
};

/*ｺﾝﾌｨｸﾞﾍﾟｰｼﾞ*/
enum {
	CONFIG_PAGE_SAMPTRG = 0,
	CONFIG_PAGE_CHANNEL,
	CONFIG_PAGE_BIT,
	CONFIG_PAGE_HOST,
	CONFIG_PAGE_MAX,
};

enum {
	ERRID_NO_HOST = 0,
	ERRID_NO_ADDR,
	ERRID_NOT_SUPPORT,
	ERRID_SET_TRACEPARAM_ERR,
	ERRID_READ_TRACEAREA_ERR,
	ERRID_EXEC_TRACE_ERR,
	ERRID_STOP_TRACE_ERR,
	ERRID_TRIGGER_TRACE_ERR,
	ERRID_READ_TRACE_ERR,
	ERRID_ADDR_ADD_ERR,
	ERRID_ADDR_DEL_SELECTED_ERR,
	ERRID_SAVE_DATA_ERR,
	ERRID_NO_READ_DATA_ERR,
	ERRID_CF_OPEN_ERR,
	ERRID_CF_WRITE_ERR,
	ERRID_IOCOM_NOT_SUPPORT_ERR,
	ERRID_IOCOM_READ_ERR,
	ERRID_MEMORYCARD_OPEN_ERR,
	ERRID_MAX
};

enum {
	CSV_ITEM_TRACE_PROPERTY = 0,
	CSV_ITEM_TRACE_MODE,
	CSV_ITEM_READ_TIME,
	CSV_ITEM_HOST,
	CSV_ITEM_CPU,
	CSV_ITEM_TRIGGER,
	CSV_ITEM_TRIGGER_ADDR,
	CSV_ITEM_TCFLG,
	CSV_ITEM_EDGE,
	CSV_ITEM_DELAY,
	CSV_ITEM_SAMPLING,
	CSV_ITEM_SAMP_KIND,
	CSV_ITEM_DATA_SIZE,
	CSV_ITEM_EMPTY_1,
	CSV_ITEM_TRACE_FORMAT,
	CSV_ITEM_BIT_FORMAT,
	CSV_ITEM_CHANNEL_FORMAT,
	CSV_ITEM_EMPTY_2,
	CSV_ITEM_TRACE_DATA,
	CSV_ITEM_SAMP_UNIT,
	CSV_ITEM_MAX,
};

/*---------------------------------------------------------------------------
	定数・defineの定義
----------------------------------------------------------------------------*/
/******************************************/
/***	共通							***/
/******************************************/
#define MSG_BASE_LINES				1			/*ﾒｯｾｰｼﾞ表示基準行数			*/
#define MSG_BASE_BYTES				40			/*ﾒｯｾｰｼﾞ表示基準文字ｻｲｽﾞ(Byte)	*/
#define MSG_ADD_HEIGHT				16			/*1行当たりの増加量				*/
#define MSG_ADD_WIDTH				8			/*1Byte当たりの増加量			*/

#define TIMER_ID_PANELTIMERPROC				0x1000		//TIMER ID
#define TIMER_ID_PANELTIMERPROC_INTERVAL	1000		//TIMER INTERVAL(1min)

/*todo 2008.07.18 [NSV810] ﾃﾞﾊﾞｲｽﾓﾆﾀ起動引数*/
/******************************************/
/***	起動引数						***/
/******************************************/
/*起動引数 pdt_xga Kind No	Kind:	0:ﾃﾞｰﾀﾄﾚｰｽ	*/
/*									1:ﾃﾞﾊﾞｲｽﾓﾆﾀ	*/
/*							No:	 	0:登録ﾓﾆﾀ	*/
/*									1:連続ﾓﾆﾀ	*/
/*									2:故障情報	*/
/*									3:ｽｲｯﾁﾎﾞｯｸｽ	*/
#define	LAUNCH_START_DATATRACE			'0'		/*ﾃﾞｰﾀﾄﾚｰｽ起動*/
#define	LAUNCH_START_DEVICEMONITOR		'1'		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ起動*/

#define	LAUNCH_DEVMON_SCR_REGISTERED	'0'		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：登録ﾓﾆﾀ画面*/
#define	LAUNCH_DEVMON_SCR_CONTINUOUS	'1'		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：連続ﾓﾆﾀ画面*/
#define	LAUNCH_DEVMON_SCR_ERRINFO		'2'		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：故障情報画面*/
#define	LAUNCH_DEVMON_SCR_SWITCHBOX		'3'		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：ｽｲｯﾁﾎﾞｯｸｽ*/

/******************************************/
/***	ｺﾝﾌｨｸﾞﾚｰｼｮﾝ						***/
/******************************************/
#define BIT_ADDR_COUNT_MAX			16			/*ﾋﾞｯﾄｱﾄﾞﾚｽ登録最大数		*/
#define CHANNEL_ADDR_COUNT_MAX		6			/*ﾁｬﾈﾙｱﾄﾞﾚｽ登録最大数		*/

#define DEFAULT_SAMPLING_INTERVAL	10			/*ｻﾝﾌﾟﾘﾝｸﾞｲﾝﾀｰﾊﾞﾙﾃﾞﾌｫﾙﾄ値	*/

/******************************************/
/***	ﾎｽﾄ情報							***/
/******************************************/
#define CPU_NAME_MAX				32			/*機種名					*/
#define HOST_DISPCOUNT_MAX			8			/*表示最大ﾎｽﾄ数				*/
#define HOSTINFO_DISP_COUNT_XGA		16			/*XGA表示最大ﾎｽﾄ数			*/
#define HOSTINFO_DISP_COUNT_SVGA	8			/*SVGA表示最大ﾎｽﾄ数			*/
#define HOSTINFO_DISP_COUNT_VGA		8			/*VGA表示最大ﾎｽﾄ数			*/

/*host.hより抜粋*/
#define MAX_HOST_NAME 				16
#define NETWORK_MIN 				1			/*ﾈｯﾄﾜｰｸNo.：最小			*/
#define NETWORK_MAX 				127			/*ﾈｯﾄﾜｰｸNo.：最大			*/
#define NODE_MIN 					1			/*ﾉｰﾄﾞNo.：最小				*/
#define NODE_MAX 					126			/*ﾉｰﾄﾞNo.：最大				*/

#define HOST_FILE_ID				0x19990913	/*ﾎｽﾄ設定ﾌｧｲﾙ：ﾌｧｲﾙID		*/
#define HOST_FILE_VERSION			0x0100		/*ﾎｽﾄ設定ﾌｧｲﾙ：ﾌｧｲﾙﾊﾞｰｼﾞｮﾝ	*/

#define ERR_STN						255			/*ｴﾗｰ時の局番				*/
#define ERR_NET_ADDR				255			/*FGW ERROR のNET番号		*/
#define ERR_NODE_ADDR				255			/*							*/
#define ERR_UNIT_ADDR				255			/*  						*/

#define FINS_SEND_ERR1				0x100		/* Fins_sendData関数ﾒｲﾝﾚｽﾎﾟﾝｽｴﾗｰｺｰﾄﾞ*/
#define FINS_SEND_RESP_ERR			0x100		/* Fins_sendData関数ﾚｽﾎﾟﾝｽ異常		*/
#define FINS_SEND_ERR				0x200		/* Fins_sendData関数異常			*/
#define UNKNOWN_HOST_ERR			0x300		/* 無効なホストアドレス異常			*/

/*#define HOST_PROJ_NAME				"omron"*/
/*#define SUBPROJPATH 				"%s/%s.hst"*/
#define HOST_PROJ_FNAME				"/fr1/omron.hst"
#define HOST_NSJ_DEFNAME			"/fr0/run/omron.hst"

/*WinToOs9.hより抜粋*/
#define SZ_HOST_INFO 				46


/******************************************/
/***	ｺﾝﾌｨｸﾞﾚｰｼｮﾝ共通					***/
/******************************************/
#define PDT_HOST_INFO_FILE			"/r0/etc/PDT_Host.dat"
#define SYSTEM_INI_FILE				"/fr0/ETC/System.ini"
#define LANGUAGE_INFO_SECTON		"Language"
#define LANGUAGE_INFO_KEY			"LangNum"
#define LANGUAGE_INFO_DEFAULT		"0"

#define DATATRACE_MAX_BUFF			512			/*ﾊﾞｯﾌｧ最大数			*/

#define DATATRACE_FORMAT_ADDRESS	"%05d"		/*ｱﾄﾞﾚｽ表示書式			*/
#define DATATRACE_FORMAT_BIT		"%02d"		/*ﾋﾞｯﾄ位置表示書式		*/
#define DATATRACE_FORMAT_ADDRBIT	"%05d%02d"	/*ｱﾄﾞﾚｽ・ﾋﾞｯﾄ表示書式	*/
#define DATATRACE_FORMAT_SAMPTIME	"%8.2f"		/*ｻﾝﾌﾟﾘﾝｸﾞ時間表示書式	*/

#define DATATRACE_ADDR_MAX			32767		/*最大設定ｱﾄﾞﾚｽNo		*/
#define DATATRACE_ADDR_MIN			0			/*最小設定ｱﾄﾞﾚｽNo		*/
#define DATATRACE_BIT_MAX			15			/*最大設定ｱﾄﾞﾚｽNo		*/
#define DATATRACE_BIT_MIN			0			/*最小設定ｱﾄﾞﾚｽNo		*/
#define DATATRACE_SAMP_MAX			2550		/*最大設定ｻﾝﾌﾟﾘﾝｸﾞ間隔	*/
#define DATATRACE_SAMP_MIN			10			/*最小設定ｻﾝﾌﾟﾘﾝｸﾞ間隔	*/

#define DATATRACE_SELECT_INIT		0xFFFF		/*選択ｲﾝﾃﾞｯｸｽ初期値		*/
#define TRACEAREA_INIT				0xFFFF		/*ﾄﾚｰｽｴﾘｱ初期値(ﾄﾚｰｽﾒﾓﾘ)*/
#define TRACEBLOCK_INIT				16			/*ﾄﾚｰｽﾃﾞｰﾀﾌﾞﾛｯｸ数初期値(CJ1)*/
#define TRACEDATA_1BLOCK_WORD		250			/*ﾄﾚｰｽﾃﾞｰﾀ1ﾌﾞﾛｯｸのWORD数*/
#define TRACEDATA_CJ2_1BANK_WORD	(32 * 1024)	/*CJ2の1ﾊﾞﾝｸ指定時のﾒﾓﾘｻｲｽﾞ*/

#define DATATRACE_SAMPTIME_PER		1000		/*ｻﾝﾌﾟﾘﾝｸﾞ時間取得時の分母	*/

/******************************************/
/***	ﾃﾞｰﾀﾄﾚｰｽ画面					***/
/******************************************/
#define GRAPH_DATA_DISP_COUNT		16			/*1画面に描画するｸﾞﾗﾌ最大本数（NS15を考慮）*/
#define GRAPH_DISP_COUNT_SVGA_BIT	8			/*SVGA接点ﾃﾞｰﾀﾄﾚｰｽの1画面に描画するｸﾞﾗﾌ本数*/
#define GRAPH_DISP_COUNT_VGA_BIT	6			/*VGA接点ﾃﾞｰﾀﾄﾚｰｽの1画面に描画するｸﾞﾗﾌ本数*/
#define GRAPH_DISP_COUNT_XGA_BIT	12			/*XGA接点ﾃﾞｰﾀﾄﾚｰｽの1画面に描画するｸﾞﾗﾌ本数*/
#define GRAPH_DISP_COUNT_SVGA_CH	6			/*SVGAﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽの1画面に描画するｸﾞﾗﾌ本数*/
#define GRAPH_DISP_COUNT_VGA_CH		6			/*VGAﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽの1画面に描画するｸﾞﾗﾌ本数*/
#define GRAPH_DISP_COUNT_XGA_CH		6			/*XGAﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽの1画面に描画するｸﾞﾗﾌ本数*/

#define NS_RESOLUTION_VGA			'V'			/*getResolution()関数の戻り値 VGA*/
#define NS_RESOLUTION_SVGA			'S'			/*getResolution()関数の戻り値 SVGA*/
#define NS_RESOLUTION_XGA			'X'			/*getResolution()関数の戻り値 XGA*/

#define GRAPH_DISP_CTRLID_TERMINATOR	0xFFFF	/*表示非表示切換えｺﾝﾄﾛｰﾙIDﾃｰﾌﾞﾙﾀｰﾐﾈｰﾀ*/

#define GRAPH_CTRL_BORDER_WIDTH		3			//ｸﾞﾗﾌを描画するｺﾝﾄﾛｰﾙの立体枠幅
/*ｸﾞﾗﾌX軸*/
#define GRAPH_DATA_DEF_POINT		200			//1画面に描画するｸﾞﾗﾌﾃﾞｰﾀ点数
#define GRAPH_DATA_DEF_POINT_INDEX	5			//1画面に描画するﾃﾞｰﾀ点数のﾃﾞﾌｫﾙﾄ点数のｲﾝﾃﾞｯｸｽ
#define GRAPH_DATA_MAX_POINT		500			//ｸﾞﾗﾌﾃﾞｰﾀ最大表示点数
#define GRAPH_DATA_MIN_POINT		10			//ｸﾞﾗﾌﾃﾞｰﾀ最小表示点数
#define GRAPH_DATA_MAX_X_AXIS		5			//ｸﾞﾗﾌX軸表示最大点数
/*ｸﾞﾗﾌY軸*/
#define GRAPH_DATA_DEF_MAX_1WORD	65535		/*1WORD指定時のY軸最大値*/
#define GRAPH_DATA_DEF_MAX_2WORD	4294967295	/*2WORD指定時のY軸最大値*/
#define GRAPH_DATA_MIN_YSCALE		255			/*Y軸最小範囲*/
#define GRAPH_DATA_MOVE_YSCALE		16			/*Y軸移動量*/

#define DEFAULT_GRAPH_COLOR			18			//ｸﾞﾗﾌ色のﾃﾞﾌｫﾙﾄ(しろ)
#define DEFAULT_GRAPH_BACK_COLOR	0			//ｸﾞﾗﾌ色のﾃﾞﾌｫﾙﾄ(黒)
#define DEFAULT_GRAPH_FRAME			3			//ｸﾞﾗﾌ描画部品の枠ｻｲｽﾞ(640×480画面)
#define DEFAULT_GRAPH_TB_MARGIN		5			//ｸﾞﾗﾌ上下ﾏｰｼﾞﾝ(640×480画面)
#define DEFAULT_GRAPH_LR_MARGIN		8			//ｸﾞﾗﾌ上下ﾏｰｼﾞﾝ(640×480画面)
#define DEFAULT_GRAPH_MARGIN		15			//ｸﾞﾗﾌ間ﾏｰｼﾞﾝ(640×480画面)
#define DEFAULT_GRAPH_HEIGHT		25			//ｸﾞﾗﾌ描画高(640×480画面)
#define DEFAULT_GRAPH_WIDTH			54			//ｸﾞﾗﾌ描画幅(640×480画面)

#define CHANNEL_GRAPH_COLOR_1		18			//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-1(白色)
#define CHANNEL_GRAPH_COLOR_2		12			//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-2(赤色)
#define CHANNEL_GRAPH_COLOR_3		14			//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-3(黄色)
#define CHANNEL_GRAPH_COLOR_4		11			//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-4(水色)
#define CHANNEL_GRAPH_COLOR_5		10			//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-5(緑色)
#define CHANNEL_GRAPH_COLOR_6		9			//ﾁｬﾈﾙﾃﾞｰﾀﾄﾚｰｽｸﾞﾗﾌ色-6(青色)

#define DATATRACE_DRAW_GRAPH		0x0001		/*ｸﾞﾗﾌ描画ｽｲｯﾁ			*/
#define DATATRACE_DRAW_KIND			0x0002		/*変数種別描画ｽｲｯﾁ		*/
#define DATATRACE_DRAW_ADDR			0x0004		/*ｱﾄﾞﾚｽ描画ｽｲｯﾁ			*/
#define DATATRACE_DRAW_VALUE		0x0008		/*ｶｰｿﾙ位置値描画ｽｲｯﾁ	*/
												/*全描画ｽｲｯﾁ			*/
#define DATATRACE_DRAW_ALL			(DATATRACE_DRAW_GRAPH | DATATRACE_DRAW_KIND | DATATRACE_DRAW_ADDR | DATATRACE_DRAW_VALUE)

#define MOVE_CUR_RRLL_SIZE			50			/*ｶｰｿﾙ左右大移動量		*/

/*ﾒﾓﾘｶｰﾄﾞ状態 RUN.Hより抜粋*/
#define CF_PULLSTATE_ENABLE		0			///< ﾒﾓﾘｶｰﾄﾞを抜いてよい状態
#define CF_PULLSTATE_NOUSE		-1			///< 電源OFF状態(挿入後未アクセス)
#define CF_PULLSTATE_DISABLE	-2			///< ﾒﾓﾘｶｰﾄﾞを抜いてはいけない状態
#define CF_PULLSTATE_NOCF		246			///< 未挿入

/******************************************/
/***	ｺﾝﾌｨｸﾞﾚｰｼｮﾝ						***/
/******************************************/
#define SAVE_CF_PATH				"/at0"				/*CFﾊﾟｽ*/
#define SAVE_CSV_ROOT_PATH			"/at0/Log"			/*CSVﾌｧｲﾙ保存ﾙｰﾄﾊﾟｽ*/
#define SAVE_CSV_PATH				"/at0/Log/Trace"	/*CSVﾌｧｲﾙ保存ﾊﾟｽ*/

/*---------------------------------------------------------------------------
    構造体の定義
----------------------------------------------------------------------------*/
/******************************************/
/***	ﾄﾚｰｽﾊﾟﾗﾒｰﾀ関連					***/
/******************************************/
/*ｱﾄﾞﾚｽ情報構造体		*/
typedef struct tagADDR_VARIABLE_INFO {
	WORD				wKind;			/*変数種別	*/
	WORD				wAddr;			/*ｱﾄﾞﾚｽ		*/
	WORD				wBit;			/*ﾋﾞｯﾄ位置	*/
} ADDR_VARIABLE_INFO, *PADDR_VARIABLE_INFO;

/*ﾄﾘｶﾞ情報構造体		*/
typedef struct tagTRIGGER_INFO {
	ADDR_VARIABLE_INFO	stAddr;			/*ｱﾄﾞﾚｽ情報		*/
	WORD				wEdge;			/*ｴｯｼﾞ			*/
	short				nDelay;			/*ﾃﾞｨﾚｲ			*/
} TRIGGER_INFO, *PTRIGGER_INFO;

/*ｻﾝﾌﾟﾘﾝｸﾞ情報構造体	*/
typedef struct tagSAMPLING_INFO {
	WORD				wKind;			/*ｻﾝﾌﾟﾘﾝｸﾞ種別								*/
	WORD				wInterval;		/*ｻﾝﾌﾟﾘﾝｸﾞ間隔（種別が固定の場合のみ有効）	*/
} SAMPLING_INFO, *PSAMPLING_INFO;

/*接点ｱﾄﾞﾚｽ登録情報構造体	*/
typedef struct tagBIT_ADDR_INFO {
	WORD				wAddrCount;							/*登録数				*/
	WORD				wSelect;							/*選択ｱﾄﾞﾚｽ(ｲﾝﾃﾞｯｸｽ)	*/
	ADDR_VARIABLE_INFO	stAddr[BIT_ADDR_COUNT_MAX];			/*ｱﾄﾞﾚｽ情報（最大16点）	*/
} BIT_ADDR_INFO, *PBIT_ADDR_INFO;

/*ﾁｬﾈﾙｱﾄﾞﾚｽ登録情報構造体	*/
typedef struct tagCHANNEL_ADDR_INFO {
	WORD				wAddrCount;							/*登録数				*/
	WORD				wSelect;							/*選択ｱﾄﾞﾚｽ(ｲﾝﾃﾞｯｸｽ)	*/
	ADDR_VARIABLE_INFO	stAddr[CHANNEL_ADDR_COUNT_MAX];		/*ｱﾄﾞﾚｽ情報（最大6点）	*/
	WORD				wUnitKind;							/*単位種別				*/
} CHANNEL_ADDR_INFO, *PCHANNEL_ADDR_INFO;

/*ﾎｽﾄ情報構造体				*/
typedef struct tagHOST_INFO {
	WORD				wHostID;
#ifdef	_UNICODE
	GTCHAR				szHostName[MAX_HOST_NAME + 1];
#else	/*#ifdef	_UNICODE*/
	GTCHAR				szHostName[(MAX_HOST_NAME + 1) * 2];
#endif	/*#ifdef	_UNICODE*/
	WORD				wNetwork;						/*ネットワークID*/
	WORD				wNode;							/* ノード*/
	WORD				wTarget;						/* ホスト種別*/
	WORD				wEndian;						/*エンディアン種別(0:ビッグエンディアン 1:リトルエンディアン) 未使用*/
	WORD				wDummy;							/*ﾀﾞﾐｰ（全体で46ﾊﾞｲﾄになるように調整）*/
} HOST_INFO, *PHOST_INFO;

/*登録ﾎｽﾄ情報構造体			*/
typedef struct tagREGIST_HOST_INFO {
	WORD				wHostCount;							/*登録ﾎｽﾄ数					*/
	HOST_INFO			*pstHostInfo;						/*ﾎｽﾄ情報					*/
	WORD				wTop;								/*表示先頭ﾎｽﾄNo.(ｲﾝﾃﾞｯｸｽ)	*/
	WORD				wSelect;							/*選択ﾎｽﾄNo.(ｲﾝﾃﾞｯｸｽ)		*/
	WORD				wModel;								/*CPU機種ｺｰﾄﾞ	0x00：CJ1,0x01：CJ2*/
	WORD				wCPU;								/*CPUｺｰﾄﾞ	CJ2のみ使用		*/
	char				szCPUName[CPU_NAME_MAX + 1];		/*CPU機種名称				*/
} REGIST_HOST_INFO, *PREGIST_HOST_INFO;

/*ﾃﾞｰﾀﾄﾚｰｽｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報構造体			*/
typedef struct tagDATATRACE_CONFIG {
	TRIGGER_INFO		stTrigger;							/*ﾄﾘｶﾞ情報*/
	SAMPLING_INFO		stSampling;							/*ｻﾝﾌﾟﾘﾝｸﾞ情報*/
	WORD				wStartSetting;						/*運転開始時の動作設定(CJ2専用)*/
	WORD				wTraceArea;							/*ﾄﾚｰｽﾒﾓﾘ割り当てｴﾘｱ*/
	WORD				wTraceBlock;						/*ﾄﾚｰｽﾃﾞｰﾀﾌﾞﾛｯｸ数*/
	BIT_ADDR_INFO		stBitAddr;							/*接点ｱﾄﾞﾚｽ登録情報*/
	CHANNEL_ADDR_INFO	stChannelAddr;						/*ﾁｬﾈﾙｱﾄﾞﾚｽ登録情報*/
	REGIST_HOST_INFO	stRegHost;							/*登録ﾎｽﾄ情報*/
	unsigned short		unInitState:1;						/*初期化状態*/
	unsigned short		unDummy:15;
	WORD				wCPUState;							/*CPU状態*/
	WORD				wDtataTraceState;					/*ﾃﾞｰﾀﾄﾚｰｽ状態*/
} DATATRACE_CONFIG, *PDATATRACE_CONFIG;

/******************************************/
/***	ﾎｽﾄ設定関連						***/
/******************************************/
#pragma pack(2)

/*ﾎｽﾄ設定ﾌｧｲﾙﾍｯﾀﾞ*/
typedef struct tagHOST_FILE_HEADER{
	DWORD				dwFileID;
	WORD				wFileVersion;
	WORD				wTotalHost;
}HOST_FILE_HEADER;

#pragma pack()

/*PLC機種取得用*/
typedef struct tagHOST_PLC_MOEL{
	WORD				wModel;
	char				szModel[8];
	WORD				wCompLen;
}HOST_PLC_MOEL;

/*PLC機種取得用*/
typedef struct tagHOST_CPU_MOEL{
	WORD				wModel;
	char				szModel[8];
}HOST_CPU_MOEL;

/*PLC機種ﾄﾚｰｽﾒﾓﾘｻｲｽﾞ*/
typedef struct tagHOST_CPU_MEMSIZE{
	WORD				wModel;
	WORD				wSize;
	WORD				wMaxBank;
}HOST_CPU_MEMSIZE;

/******************************************/
/***	ﾄﾚｰｽﾊﾟﾗﾒｰﾀ関連					***/
/******************************************/
/*ｱﾄﾞﾚｽ情報構造体		*/
typedef struct tagADDR_VARIABLE_TABLE {
	WORD				wDev;			/*変数種別			*/
	char				szName[8];		/*変数名			*/
	WORD				wID;			/*変数名文字列ID	*/
	WORD				wBit;			/*接点ｱﾄﾞﾚｽ種別		*/
	WORD				wChannel;		/*ﾁｬﾈﾙｱﾄﾞﾚｽ種別		*/
} ADDR_VARIABLE_TABLE, *PADDR_VARIABLE_TABLE;

/*ﾄﾚｰｽﾊﾟﾗﾒｰﾀｱﾄﾞﾚｽ情報構造体(CJ2専用)	*/
typedef struct tagTRACE_ADDR_INFO_CJ2 {
	WORD				wAddr[3];
} TRACE_ADDR_INFO_CJ2, *PTRACE_ADDR_INFO_CJ2;

/*ﾄﾚｰｽﾊﾟﾗﾒｰﾀ情報構造体(CJ2専用)		*/
typedef struct tagTRACE_PARAM_DATA_CJ2 {
	WORD					wTraceKind;
	WORD					wTriggerKind;
	WORD					wBitCount;
	WORD					wChannelCount;
	WORD					wTaskID;
	DWORD					dwDelay;
	DWORD					dwSampling;
	WORD					wTrigger[8];
	WORD					wStart;
	DWORD					dwSamplingCount;
	WORD					wReserve1[10];
	WORD					wTraceArea;
	WORD					wTraceBlock;
	TRACE_ADDR_INFO_CJ2		stBit[31];
	WORD					wReserve2[3];
	TRACE_ADDR_INFO_CJ2		stChannel[16];
	WORD					wReserve3[74];
} TRACE_PARAM_DATA_CJ2, *PTRACE_PARAM_DATA_CJ2;

/*ﾄﾚｰｽﾊﾟﾗﾒｰﾀ取得用構造体(CJ2専用)		*/
typedef struct tagREAD_TRACE_PARAM_CJ2 {
	BYTE					bMR;
	BYTE					bSR;
	WORD					wRes;
	TRACE_PARAM_DATA_CJ2	stParam;
} READ_TRACE_PARAM_CJ2, *PREAD_TRACE_PARAM_CJ2;

/*ﾄﾚｰｽﾊﾟﾗﾒｰﾀ設定用構造体(CJ2専用)		*/
typedef struct tagWRITE_TRACE_PARAM_CJ2 {
	BYTE					bMR;
	BYTE					bSR;
	TRACE_PARAM_DATA_CJ2	stParam;
} WRITE_TRACE_PARAM_CJ2, *PWRITE_TRACE_PARAM_CJ2;

/******************************************/
/***	起動・終了関連					***/
/******************************************/
typedef struct tagSAVE_HOST_INFO_FILE {
	WORD					wHostID;
	WCHAR					szHostName[MAX_HOST_NAME + 1];
	WORD					wNetwork;						/*ネットワークID*/
	WORD					wNode;							/* ノード*/
	WORD					wTarget;						/* ホスト種別*/
	WORD					wEndian;						/*エンディアン種別(0:ビッグエンディアン 1:リトルエンディアン) 未使用*/
	WORD					wDummy;							/*ﾀﾞﾐｰ（全体で46ﾊﾞｲﾄになるように調整）*/
	WORD					wModel;							/*機種ｺｰﾄﾞ 0x00:CJ1、0x01:CJ2*/
	WORD					gwBitFormat;					/*接点表示書式:0x00:ON/OFF、0x01：1/0*/
	WORD					gwChannelFormat;				/*ﾁｬﾈﾙ表示書式:0x00:BIN、0x01：10進数、0x02：符号付き10進数、0x03：HEX*/
} SAVE_HOST_INFO_FILE;

/******************************************/
/***	値範囲関連						***/
/******************************************/
/*ｽｹｰﾙ情報構造体		*/
typedef struct tagITEM_VALUE_SCALE {
	short				sMin;			/*ﾋﾞｯﾄ位置	*/
	short				sMax;			/*ｱﾄﾞﾚｽ		*/
} ITEM_VALUE_SCALE, *PITEM_VALUE_SCALE;

/******************************************/
/***	ﾁｬﾈﾙ表示関連					***/
/******************************************/
/*ｱﾄﾞﾚｽ情報構造体		*/
typedef struct tagCHANNEL_FORMAT_TABLE {
	WORD				wFormat;		/*書式種別			*/
	char				szFormat[8];		/*書式文字列		*/
} CHANNEL_FORMAT_TABLE, *PCHANNEL_FORMAT_TABLE;

/******************************************/
/***	ｴﾗｰﾒｯｾｰｼﾞ関連					***/
/******************************************/
/*ｴﾗｰID→文字列ID変換ﾃｰﾌﾞﾙ*/
typedef struct tagERRIDTOSTRID_CONV_TABLE {
	WORD				wErrID;		/*ｴﾗｰID		*/
	WORD				wStrID;		/*文字列ID	*/
} ERRIDTOSTRID_CONV_TABLE, *PERRIDTOSTRID_CONV_TABLE;

/******************************************/
/***	CSV保存関連					***/
/******************************************/
/*項目→文字列ID変換ﾃｰﾌﾞﾙ*/
typedef struct tagITEMTOSTRID_CONV_TABLE {
	WORD				wItem;		/*項目番号	*/
	WORD				wStrID;		/*文字列ID	*/
} ITEMTOSTRID_CONV_TABLE, *PITEMTOSTRID_CONV_TABLE;


/*---------------------------------------------------------------------------
	ﾏｸﾛの定義
----------------------------------------------------------------------------*/
#define	SWAPLONG(a) \
	    (((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24)) 
#define SWAPWORD(a) \
		((a>>8)&0xff)|((a<<8)&0xff00)

#define	memory_free(p) \
			if (NULL != p) { free(p); p = NULL; }

/*---------------------------------------------------------------------------
	関数のプロトタイプ宣言
----------------------------------------------------------------------------*/
/******************************/
/***	ConfigDataTrace.c	***/
/******************************/
WORD	getErrStringID(WORD wErr);
WORD	getItemNameToStringID(WORD wItem);

/*起動時表示画面*/
WORD	getInitializeScr();
void	setInitializeScr(WORD wNo);

void	getReadTime(SYSTEMTIME *pstTime);
void	setReadTime(SYSTEMTIME stTime);
void	setNowTime();

BYTE	getLocaleSetting();
void	setLocaleSetting(BYTE bVal);
void*	getConfigData();
void*	getTempConfigData();
void	SaveConfigData();
void	BackConfigData();

WORD	getCurrentFramePage();
void	setCurrentFramePage(WORD wPage);

WORD	getCurrentCPUState();
void	setCurrentCPUState(WORD wState);
WORD	getCurrentPDTState();
void	setCurrentPDTState(WORD wState);

unsigned short	getInitializeConfigData();
void			setInitializeConfigData(unsigned short unVal);
BOOL	getReadConfigData(void);
void	setReadConfigData(BOOL bVal);

BOOL	IsTUAddr();
BOOL	IsCUAddr();
BOOL	IsCFAddr();

WORD	getCFAddrCount(void);
WORD	getCFAddr(WORD wIndex);
WORD	SearchCFAddr(WORD wAddr);

WORD	getTriggerEdge();
void	setTriggerEdge(WORD wVal);
short	getTriggerDelay();
void	setTriggerDelay(short nVal);
WORD	getStartSetting();
void	setStartSetting(WORD wVal);
void	setStartSettingDisable();
BOOL	IsStartSettingEnable();
WORD	getSamplingKind();
void	setSamplingKind(WORD wVal);
WORD	getSamplingInterval();
void	setSamplingInterval(WORD wVal);

WORD	getTraceArea();
void	setTraceArea(WORD wVal);
WORD	getTraceBlock();
void	setTraceBlock(WORD wVal);

WORD	getHostCount();
void	setHostCount(WORD wVal);
WORD	getSelectedHostNo();
void	setSelectedHostNo(WORD wVal);
short	setSelectedHostType(WORD wVal);
WORD	GetPlcModel(char *pszPlc);
WORD	GetCPUModel(char *pszPlc);
WORD	GetCPUMemSize(WORD wCPU);
WORD	GetCPUMaxBank(WORD wCPU);
WORD	getTopHostNo();
void	setTopHostNo(WORD wVal);
BOOL	IncPageTopHost();
BOOL	DecPageTopHost();
WORD	getHostID(WORD wIndex);
GTCHAR*	getHostName(WORD wIndex);
WORD	getHostNet(WORD wIndex);
WORD	getHostNode(WORD wIndex);
WORD	getMaxHostCountOfPage();
void	setMaxHostCountOfPage(WORD wVal);
WORD	getHostModel();
void	setHostModel(WORD wVal);
WORD	getHostCPUModel();
void	setHostCPUModel(WORD wVal);
char*	getHostCPUName();
void	setHostCPUName(char *pszName);
void	initHostCPUName();

WORD*	getTriggerAddrSetting(void);
WORD*	getBitAddrSetting(void);
WORD*	getChannelAddrSetting(void);
ITEM_VALUE_SCALE*	getDelayScaleTable(void);
ITEM_VALUE_SCALE*	getSamplingScaleTable(void);

WORD	getTriggerAddrSettingSize(void);
WORD	getBitAddrSettingSize(void);
WORD	getChannelAddrSettingSize(void);

WORD	getTableOffset(WORD *pwTable, WORD wTarget);
WORD	getAddrKindStrID();
GTCHAR*	getAddrKindName();
WORD	getAddrKind();
void	setAddrKind(WORD wKind);
WORD	getAddrNo();
void	setAddrNo(WORD wVal);
WORD	getAddrBitPos();
void	setAddrBitPos(WORD wVal);
void	InitializeWorkAddr();


WORD	getTriggerAddrKind();
void	setTriggerAddrKind(WORD wVal);
WORD	getTriggerAddrNo();
void	setTriggerAddrNo(WORD wVal);
WORD	getTriggerAddrBitPos();
void	setTriggerAddrBitPos(WORD wVal);
void	CopySelectedTriggerAddr();
void	SaveSelectedTriggerAddr();
void	IncTriggerAddrKind();
void	DecTriggerAddrKind();
BOOL	IsTraceMemoryUseEM(WORD wArea);
void	GetDelayScale(short *psMin, short *psMax);
void	GetSamplingScale(short *psMin, short *psMax);

WORD	getBitAddrKind(WORD wIndex);
void	setBitAddrKind(WORD wIndex, WORD wVal);
WORD	getBitAddrNo(WORD wIndex);
void	setBitAddrNo(WORD wIndex, WORD wVal);
WORD	getBitAddrBitPos(WORD wIndex);
void	setBitAddrBitPos(WORD wIndex, WORD wVal);
void	CopySelectedBitAddr(WORD wIndex);
void	SaveSelectedBitAddr(WORD wIndex);
void	IncBitAddrKind();
void	DecBitAddrKind();
WORD	SearchEmptyBitAddr();
void	InitializeBitAddr(WORD wIndex);
void	SlideBitAddrBuffer(WORD wIndex);
WORD	getSelectedBitAddr();
void	setSelectedBitAddr(WORD wVal);
WORD	getBitAddrCount();
void	setBitAddrCount(WORD wVal);
WORD	getBitAddrMaxCount();
WORD	getBitAddrKindFromList(WORD wIndex);
GTCHAR*	getBitAddrKindNameFromList(WORD wIndex);
WORD	getBitAddrNoFromList(WORD wIndex);
WORD	getBitAddrBitPosFromList(WORD wIndex);

WORD	getChannelAddrKind(WORD wIndex);
void	setChannelAddrKind(WORD wIndex, WORD wVal);
WORD	getChannelAddrNo(WORD wIndex);
void	setChannelAddrNo(WORD wIndex, WORD wVal);
void	CopySelectedChannelAddr(WORD wIndex);
void	SaveSelectedChannelAddr(WORD wIndex);
void	IncChannelAddrKind();
void	DecChannelAddrKind();
WORD	SearchEmptyChannelAddr();
void	InitializeChannelAddr(WORD wIndex);
void	SlideChannelAddrBuffer(WORD wIndex);
WORD	getSelectedChannelAddr();
void	setSelectedChannelAddr(WORD wVal);
WORD	getChannelAddrCount();
void	setChannelAddrCount(WORD wVal);
WORD	getChannelAddrMaxCount();
WORD	getChannelAddrUnit();
void	setChannelAddrUnit(WORD wVal);
WORD	getChannelAddrKindFromList(WORD wIndex);
GTCHAR*	getChannelAddrKindNameFromList(WORD wIndex);
WORD	getChannelAddrNoFromList(WORD wIndex);
WORD	getChannelAddrBitPosFromList(WORD wIndex);

unsigned short	getInitializeConfigData();
void			setInitializeConfigData(unsigned short unVal);

short	InitializeDataTraceConfig();
short	TermDataTraceConfig();
void	IPSSChgEndian32(long *Num);
void	IPSSChgEndian16(short *Num);
BOOL	GetAllHostData(REGIST_HOST_INFO *pHost);
void	SaveHostInfo();
void	ReadHostInfo();

int		ReadTraceData();

short	GetTraceParam();
short	GetTraceParamCJ1();
short	GetTraceParamCJ2();

short	SetTraceParam();
short	SetTraceParamCJ1();
short	SetTraceParamCJ2();

int		ReadTraceStatus(WORD* pwStatus);
int		ExecDataTrace();
int		StopDataTrace();
int		TriggerDataTrace();

int		ScreenCapture();
int		CheckScreenCapture();
int		SaveCSVFile();

/******************************/
/***	DrawDataTrace.c		***/
/******************************/
void	setGraphCtrlRect(GRect rectR);
short	getGraphCtrlXmin(void);
short	getGraphCtrlXmax(void);
short	getGraphCtrlYmin(void);
short	getGraphCtrlYmax(void);
short	getGraphCtrlXLen(void);
short	getGraphCtrlYLen(void);
BOOL	IsGraphDraw(WORD wDrawFlg);
BOOL	IsAddrDraw(WORD wDrawFlg);
BOOL	IsValueDraw(WORD wDrawFlg);
BOOL	IsKindDraw(WORD wDrawFlg);
void	setDrawDefaultSetting(void);

void	InitializeDataTraceDraw(void);

void	DrawBitDataTrace(WORD wDrawFlg);
void	DrawBitAddrInfo(WORD wIndex, WORD wDrawFlg);
void	DrawBitAddrKind(WORD wIndex);
void	DrawBitAddr(WORD wIndex);
long	GetCurPosTimeVal(void);
long	GetSetPosTime(long lPos);
WORD	GetCurPosByTime(void);
void	GetCurPosTimeString(GTCHAR *pszTime);
void	GetSetPosTimeString(long lPos, GTCHAR *pszTime);
void	GetSetPosTimeStringA(long lPos, char *pszTime);
void	DrawBitAddrValue(WORD wIndex);
long	GetSamplingTime(WORD wIndex);
void	GetSamplingTimeString(WORD wIndex, GTCHAR *pszTime);
void	DrawSamplingTime(void);

void	DrawChannelDataTrace(WORD wDrawFlg);
void	DrawChannelAddrInfo(WORD wIndex, WORD wDrawFlg);
void	DrawChannelAddrKind(WORD wIndex);
void	DrawChannelAddr(WORD wIndex);
void	DrawChannelAddrValue(WORD wIndex);
void	DrawChannelAddrWORDValue(WORD wIndex);
void	DrawChannelAddrDWORDValue(WORD wIndex);
void	DrawChannelScaleMaxMin(void* pMaxCtrl, void* pMinCtrl);
void	DrawChannelScaleVal(void* pCtrl, DWORD dwVal);
void	GetChannelValString(DWORD dwVal, char *pszVal);
void	ConvWORD2BinString(WORD wSrc, char *pszStr);
void	ConvDWORD2BinString(DWORD dwSrc, char *pszStr);
void	GetChannelScaleValString(DWORD dwVal, char *pszVal);

#ifndef NB_V1
//なんで同じ名前で別の引数の関数があるんだろう？
void	DrawChannelAddrInfo(WORD wIndex);
#endif
void	DrawChannelGraph(WORD wIndex);

short	getGraphXPoint();
short	getDefaultGraphXPoint();
void	setDefaultGraphXPoint();
BOOL	IsMaxZoomXScale();
BOOL	IsMaxFarXScale();
void	FarGraphXScale();
void	ZoomGraphXScale();

DWORD	getChannelMaxScale();
DWORD	getChannelMinScale();
DWORD	getGraphYMaxScale();
void	setGraphYMaxScale(DWORD dwVal);
DWORD	getGraphYMinScale();
void	setGraphYMinScale(DWORD dwVal);
BOOL	IsMaxZoomYScale();
BOOL	IsMaxFarYScale();
void	FarGraphYScale();
void	ZoomGraphYScale();
void	setDefaultGraphYScale();

BOOL	IsMaxYScale();
BOOL	IsMinYScale();
void	IncGraphYScale();
void	DecGraphYScale();
void	IncPageGraphYScale();
void	DecPageGraphYScale();

short	getCursorPos();
void	setCursorPos(short sVal);
BOOL	IsMaxCurPos();
BOOL	IsMinCurPos();
void	MoveRCurPos();
void	MoveRRCurPos();
void	MoveREdgeCurPos();
void	MoveLCurPos();
void	MoveLLCurPos();
void	MoveLEdgeCurPos();

long	getCurPosTime(void);
void	setCurPosTime(long lVal);

BOOL	getExecReadFlg();
void	setExecReadFlg(BOOL bFlg);

void	MoveCursor(void);

void	setGraphDataTop(short nTop);
short	getGraphDataTop();
BOOL	IsMaxGraphDataTop();
BOOL	IsMinGraphDataTop();
void	IncGraphDataTop();
void	DecGraphDataTop();

void	setGraphPointTop(short nTop);
short	getGraphPointTop();
BOOL	IsGraphPointMax();
BOOL	IsGraphPointMin();
void	IncGraphPointTop();
void	DecGraphPointTop();
void	IncPageGraphPointTop();
void	DecPageGraphPointTop();

void	setGraphColor(USHORT unColor);
USHORT	getGraphColor();
USHORT	getChannelGraphColor(WORD wIndex);
void	setGraphBackColor(USHORT unColor);
void	setGraphTBMargin(short sVal);
short	getGraphTBMargin();
USHORT	getGraphBackColor();

void	setGraphMaxCount(short sVal);
short	getGraphMaxCount();
void	setBitGraphCount(short sVal);
short	getBitGraphCount();
void	setChannelGraphCount(short sVal);
short	getChannelGraphCount();

void	setBitAddrValFmt(WORD wVal);
WORD	getBitAddrValFmt(void);

void	setChannelFormat(WORD wVal);
WORD	getChannelFormat(void);
WORD	getChannelFormatStrID(WORD wIndex);

WORD	getBitValueStrID(WORD wVal);

void	setBitAddrInfoCtrl(WORD	wIndex, WORD wCtrl, void *pCtrl);
void*	getBitAddrInfoCtrl(WORD	wIndex, WORD wCtrl);

void	setSampInfoCtrl(WORD wIndex, void *pCtrl);
void*	getSampInfoCtrl(WORD wIndex);
void	setCursorCtrl(WORD wCtrl, void *pCtrl);
void*	getCursorCtrl(WORD wCtrl);
void	setCursorTimeCtrl(void *pCtrl);
void*	getCursorTimeCtrl(void);

char*	getChannelFormatString(WORD wUnit, WORD wIndex);

void	setChannelAddrInfoCtrl(WORD	wIndex, WORD wCtrl, void *pCtrl);
void*	getChannelAddrInfoCtrl(WORD	wIndex, WORD wCtrl);

/******************************/
/***	Fins関連			***/
/******************************/
BYTE*	getBitTraceData(WORD wIndex);
WORD	getBitDataCount(void);
void	setBitDataCount(WORD wCount);
void	IncBitDataCount(void);
void	DecBitDataCount(void);
WORD*	getChannelTraceData(WORD wIndex);
WORD	getChannelDataCount(void);
void	setChannelDataCount(WORD wCount);
void	IncChannelDataCount(void);
void	DecChannelDataCount(void);
BYTE	getUnitAddr(void);
void	setUnitAddr(BYTE bVal);
BYTE	getNodeAddr(void);
void	setNodeAddr(BYTE bVal);
BYTE	getNetAddr(void);
void	setNetAddr(BYTE bVal);

WORD	getDataOffset(void);
void	setDataOffset(WORD wVal);
short	getDelayTime(void);
void	setDelayTime(short sVal);
WORD	getDataPoints(void);
void	setDataPoints(WORD wVal);

WORD	getCommRetryCount(void);
void	setCommRetryCount(WORD wVal);

WORD	InitCom(void);
void	TermCom(void);
int		SendCom(const BYTE* sendBuf, int size);
int		ReceiveCom(BYTE *recBuf, int size);
int		SendReceiveCom(const BYTE* sendBuf, int nSendSize, BYTE *recBuf, int nRecvSize);
int		SendReceiveExecComCJ1(void);
int		SendReceiveExecComCJ2(void);
int		SendReceiveStopCom(void);
int		SendReceiveTriggerCom(void);
int		SendReceiveReadComCJ1(void);
int		SendReceiveReadComCJ2(void);

void	GetTraceData(BYTE* pbData, short nGraphIdx, short nDataIdx, short nCount);

int		ReadTraceParamComCJ1(BYTE* pbParam);
int		ReadTraceParamComCJ2(BYTE* pbParam);
int		WriteTraceParamComCJ1(BYTE* pbParam);
int		WriteTraceParamComCJ2(BYTE* pbParam);

int		GetCPUNameCom(char* pszName);
int		GetContorollerStatusCom(WORD* pwStatus);
int		ReadTraceStatusComCJ1(WORD* pwStatus);
int		ReadTraceStatusComCJ2(WORD* pwStatus);


#ifdef __cplusplus
extern "C" {
#endif

void	GetMessageCount(int *len, int *lines, GTCHAR* pszMsg);
void	EraseSpace(char *pszDst, char *pszSrc, short sMax);

#ifdef __cplusplus
};
#endif


