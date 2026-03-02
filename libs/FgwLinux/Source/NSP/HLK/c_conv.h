/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _C_CONV_H_
#define _C_CONV_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*-------------------------------------------------------------
 * ＱＱテーブルバックアップエリア指定
 *-------------------------------------------------------------*/
#define	cNODE_QQTABLE_CLEAR			1
#define cALL_QQTABLE_CLEAR			2

/*-------------------------------------------------------------
 * QQコマンド用テーブル
 *-------------------------------------------------------------*/
typedef	struct	{
	BYTE	operation[4];		/* Operation */
	BYTE	channel[4];		/* Channel */
	BYTE	operand[2];		/* Operand */
	BYTE	separate;			/* Separate */
} tQQTable, *pQQTable;


/* コマンド用ヘッダ(QQ以外) */
typedef	struct	{
	BYTE	STCODE;		/* ＠			*/
	BYTE	UNIT[2];	/* 号機番号		*/
	BYTE	HEAD[2];	/* ヘッダコード	*/
} tHlkHead, *pHlkHead;

/* QQコマンド用ヘッダ */
typedef	struct	{
	BYTE	STCODE;		/* ＠			*/
	BYTE	UNIT[2];	/* 号機番号		*/
	BYTE	HEAD[2];	/* ヘッダコード	*/
	BYTE	SUBHEAD[2];	/* サブヘッダコード	*/
} tHlkQQHead, *pHlkQQHead;


/*-------------------------------------------------------------
 * 変数エリアの読出 (0101) / 書込 (0102)
 *-------------------------------------------------------------*/
#define	FINS_READVARIABLE_MAX	( 2048 - sizeof( tFinsPduResponseCode ) )
#define	FINS_WRITEVARIABLE_MAX	( 2048 - sizeof( tFinsPduResponseCode ) )
#define READ_VARIABLE			0		/* 変数読出 */
#define WRITE_VARIABLE			1		/* 変数書込 */
#define HLK_PARA_CHANNEL_MAX	9999	/* 読出開始チャネル最大値	*/
#define HLK_PARA_SIZE_MAX		9999	/* 読出要素数最大値			*/
#define HLK_CHANNEL_SIZE		4		/* チャネルデータサイズ		*/
#define	PARA_WRITE_FIRST		29		/* 先頭フレーム最大CH数		*/
#define	PARA_WRITE_NONFIRST		31		/* 先頭以外フレーム最大CH数	*/
#define CMDLEN010X_MAX			497		/* データ要素数最大値		*/

typedef struct {
	tFinsPduCommandCode	commandCode;	/* MRC SRC*/
	tFinsPduVarInfo	varInfo;			/* 変数種別, オフセット */
	tNumberOfFactor	factor;				/* 要素数 */
} tSwayFinsPduReadVariableCommand, *pSwayFinsPduReadVariableCommand;

typedef struct {
	tFinsPduResponseCode responseCode;
	BYTE data[FINS_READVARIABLE_MAX];
} tSwayFinsPduReadVariableResponse, *pSwayFinsPduReadVariableResponse;

typedef struct {
	tFinsPduCommandCode	commandCode;	/* MRC SRC*/
	tFinsPduVarInfo	varInfo;			/* 変数種別, オフセット */
	tNumberOfFactor	factor;				/* 要素数 */
	BYTE  data[FINS_WRITEVARIABLE_MAX]; /* データ */
} tSwayFinsPduWriteVariableCommand, *pSwayFinsPduWriteVariableCommand;

typedef struct {
	tFinsPduResponseCode responseCode;
} tSwayFinsPduWriteVariableResponse, *pSwayFinsPduWriteVariableResponse;

/*-------------------------------------------------------------
 * 0x0110, 0x0111
 *-------------------------------------------------------------*/
#define	FINS_QQ_VARINFO_MAX			128
#define	PARA_QQ_WRITE_FIRST			11		/* 先頭フレーム最大CH数		*/
#define	PARA_QQ_WRITE_NONFIRST		11		/* 先頭以外フレーム最大CH数	*/

/*-------------------------------------------------------------
 * 0x0401, 0x0402
 *-------------------------------------------------------------*/
/* FINS */
#define	FINS_PROGRAM_MODE	0x0000
#define	FINS_DEBUG_MODE		0x0001
#define	FINS_MONITOR_MODE	0x0002
#define	FINS_RUN_MODE		0x0004

/* C Mode */
#define	HLK_PROGRAM_MODE	'0'
#define	HLK_DEBUG_MODE		'1'
#define	HLK_MONITOR_MODE	'2'
#define	HLK_RUN_MODE		'3'

/*-------------------------------------------------------------
 * 0x0801
 *-------------------------------------------------------------*/
#define	C_MODE_ECHOBACK_BYTE_MAX		122
#define	C_MODE_ECHOBACK_CHAR_MAX		(C_MODE_ECHOBACK_BYTE_MAX / 2)		/* 最大キャラクタ数 */

/* 0801 command format */
typedef struct {
	tFinsPduCommandCode commandCode;
	BYTE testData[C_MODE_ECHOBACK_CHAR_MAX];
} tSwayFinsPduEchoBackCommand, *pSwayFinsPduEchoBackCommand;

typedef struct {
	tFinsPduResponseCode responseCode;
	BYTE testData[C_MODE_ECHOBACK_CHAR_MAX];
} tSwayFinsPduEchoBackResponse, *pSwayFinsPduEchoBackResponse;

/*-------------------------------------------------------------
 * 0x2301
 *-------------------------------------------------------------*/
#define	CNT_START_OFFSET		0x0800
#define	CNT_END_OFFSET			0x0BFF

/*	Terminater*/
#define	cTerminater					0x2A	/*	Terminater[*]	*/
#define	cDelimiter					0x0D	/*	Delimitter[CR]	*/
#define cSpace						0x20	/*	Space[ ]	*/

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT long  C_CheckResponse(void);
EXPORT DWORD HLK_SerialtoFinsEndCode( BYTE *pSerialEnd, BYTE *pFinsEnd );
EXPORT DWORD C_FINStoSerial(void);
EXPORT DWORD C_SerialtoFINS(void);

EXPORT void putDec4( BYTE *ptr, WORD vol);
EXPORT void putDec2( BYTE *ptr, WORD vol);
EXPORT void putHex2( BYTE *ptr, WORD vol);
EXPORT WORD getHex2( BYTE *ptr );
EXPORT WORD getHex4( BYTE *ptr );
EXPORT BYTE WINAPI FgwSysway_calcFcs(	BYTE* data,	DWORD sizeofByte	);

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _C_CONV_H_ */

