//==========================================================================
// VLCMI (for DOS) 用 include file
//
// Copyright(C) 1994-1995 by International Laboratory Corporation
// All Rights Reserved.
//
//==========================================================================
//-------------------------------------------------------------------
// 型定義
//-------------------------------------------------------------------
typedef int HNPIPE;
typedef int * PHNPIPE;

#ifndef	VOID
typedef void VOID;
#endif
typedef void * PVOID;

typedef char CHAR;
typedef char * PCHAR;
typedef unsigned char UCHAR;
typedef unsigned char * PUCHAR;

typedef short SHORT;
typedef short * PSHORT;
typedef unsigned short USHORT;
typedef unsigned short * PUSHORT;

typedef long LONG;
typedef long * PLONG;
typedef unsigned long ULONG;
typedef unsigned long * PULONG;

typedef PCHAR PSZ;

struct VLC_Open_Para {
		LONG lCmId;			/* CM ID NO. (1-16) */
		LONG lCbHead;		/* 通信用CB 先頭番号(16の倍数) */
		LONG lCbWsize;		/* 通信用CB ワ－ドサイズ */
		LONG lCwHead;		/* 通信用CW 先頭番号(16の倍数) */
		LONG lCwWsize;		/* 通信用CW ワ－ドサイズ */
		LONG lRxMsgBsize;	/* トランジェント通信(APP->CM)バッファサイズ */
							/*                            (バイト長) */
		CHAR szName[9];		/* CM NAME 文字列(max 8 char) */
};
//-------------------------------------------------------------------
// モ－ドフラグ
//-------------------------------------------------------------------
#define SMEM_NORMAL_MODE	0x0000	/* 通常のread,writeモ－ド */
#define SMEM_NOANS_MODE		0x0001	/* write without answerモ－ド */
//-------------------------------------------------------------------
// 定数
//-------------------------------------------------------------------
#define SMEM_APP_NAME	8			/* アプリケ－ション名長 */
									/* memory type */
#define SMEM_CB		0				/* CB */
#define SMEM_CW		1				/* CW */
#define SMEM_SB		2				/* SB */
#define SMEM_SW		3				/* SW */
#define SMEM_LGP	4				/* LOGIPRO */
#define SMEM_VTM	5				/* VTM */
#define SMEM_TRB	100				/* Transient buffer */
//-------------------------------------------------------------------
// 戻り値
//-------------------------------------------------------------------
#ifndef NO_ERROR
#define NO_ERROR 0						/* エラ－無し */
#endif
#define SMEM_ERR_HANDLE 		-1		/* オ－プンエラ－ハンドル */
#define SMEM_ERR_BUSY			2		/* ビジ－エラ－ */
#define SMEM_ERR_RANGE			6		/* 指定範囲エラ－ */
#define SMEM_ERR_PIPEOVER		7		/* PIPE接続数オ－バ */
#define SMEM_ERR_NO_MEM_SVR		8		/* 共有メモリサ－バ側メモリ不足 */
#define SMEM_ERR_NOENTRY		9		/* 共有メモリサ－バに未登録 */
#define	SMEM_ERR_CMID_NOT_USED	10		/* CM ID NO.指定エラ－ */

#define SMEM_ERR_NOT_OPEN		50		/* 共有メモリサ－バに未接続 */
#define SMEM_ERR_CANNOT_OPEN	51		/* 共有メモリサ－バに接続不能 */
#define SMEM_ERR_NO_MEM			100		/* メモリ不足 */
#define SMEM_ERR_TX_FAULT		101		/* 共有メモリサ－バへの送信エラ－ */
#define SMEM_ERR_RX_FAULT		102		/* 共有メモリサ－バからの受信エラ－ */
#define SMEM_ERR_CMID_ALREADY_USED 1000	/* CM ID NO.重複指定エラ－ */
#define SMEM_ERR_INVALID_CMPARA	   1001	/* CM PARAMETERが不正 */
#define SMEM_ERR_LIB			9999	/* 内部エラ－ */

//-------------------------------------------------------------------
// 関数プロトタイプ宣言
//-------------------------------------------------------------------
ULONG VLC_Open(struct VLC_Open_Para *);
VOID VLC_Close(VOID);
ULONG VLC_Comm(ULONG,ULONG,ULONG,PSHORT,PSHORT,ULONG);

ULONG VLC_Read(ULONG,ULONG,ULONG,PSHORT,ULONG);
ULONG VLC_ReadBit(ULONG,ULONG,ULONG,PCHAR,ULONG);
ULONG VLC_Write(ULONG,ULONG,ULONG,PSHORT,ULONG);
ULONG VLC_WriteBit(ULONG,ULONG,ULONG,PCHAR,ULONG);
ULONG VLC_Sleep(USHORT);
