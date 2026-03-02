/*
	Opelog.cfg include file
*/

#ifndef _OPELOGCFG

#define _OPELOGCFG
//===============================================================
//[NSV3 Porting]:: PAth file name corrections
//===============================================================

#define OPELOGCFG_PROJECT_PATH	"/fr1/Opelog.cfg"				//[NSV3 Porting]: correcting path
#define OPELOGCFG_SCREEN_PATH	"/fr1/Opelog%3.3X.cfg"
#define OPELOGCFG_SHEET_PATH	"/fr1/Opelog%4.4X.cfg"

#define OPELOG_MESSAGE_LEN	66
#define OPELOG_MESSAGE_STRUCT_LEN	18
#define OPELOG_HEAD_STRUCT_LEN	6

#pragma pack(2)

typedef struct _PANEL_OPELOG_HEAD {
	WORD		wVersion;
	WORD		wRegistNum;
	WORD		wSwitchCount;
} PANEL_OPELOG_HEAD;

typedef struct _PANEL_OPELOG_MESSAGE {
	WORD		wMessageId;
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short wType:1;
	unsigned short nOpelogMsgTxtTable:1;
	unsigned short nSetOpelogMsgTxtTable:1;
	unsigned short wReserve:13;
#else /* SH系 (上位から)*/
	unsigned short wReserve:13;
	unsigned short nSetOpelogMsgTxtTable:1;
	unsigned short nOpelogMsgTxtTable:1;
	unsigned short wType:1;
#endif
	WORD		nOpelogMsgTxtIndex;
	ADDRESS_NUM	address;
} PANEL_OPELOG_MESSAGE;

#pragma pack()

#endif

