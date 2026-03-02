//==========================================================================
// VLCMI (for Windows) 用 include file
//
// Copyright(C) 1994-1997 by International Laboratory Corporation
// All Rights Reserved.
//
//==========================================================================
#ifndef ___VLC_WIN_H___
#define ___VLC_WIN_H___

struct VLC_Open_Para {
		LONG lCmId;			/* CM ID NO. (1-16) */
		LONG lCbHead;		/* 通信用CB 先頭番号(16の倍数) */
		LONG lCbWsize;		/* 通信用CB ワ－ドサイズ */
		LONG lCwHead;		/* 通信用CW 先頭番号 */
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
#define SMEM_CMEVENT_MODE   0x0004	/* CM にイベントをPOSTする */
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
#define SMEM_TRB	100				/* Transizent buffer (Tx) */

#define SMEM_SB_TYPE		0		/* $SB */
#define SMEM_SW_TYPE		1		/* $SW */

#define TR0000		   0			/* 転送監視用アドレス 	 */
#define TR1001		1001			/* FGW同期監視用アドレス */

#define MAX_B_NUM  2047				   /*	$Bｶﾃｺﾞﾘｰ登録最大個数			*/
#define MAX_W_NUM  2047				   /*	$Wｶﾃｺﾞﾘｰ登録最大個数			*/

#define BIT_READ_SIZE	16			/* 要素数 					*/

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

#define EM_MEM_ERROR	0x7F		// イベントメモリー内部エラー
#define EM_MEM_OVER		0x2B		// イベントメモリー内部エラー（範囲オーバー）

#define EM_USERMAX_ADDR_B	2047	// ユーザ使用の最大アドレス値($BのCH番号)
#define EM_USERMAX_ADDR		32767	// ユーザ使用の最大アドレス値($B/$Wのアドレス)
#define EM_USERMAX_ADDR_HB	511		// ユーザ使用の最大アドレス値($HBのCHｱﾄﾞﾚｽ)
#define EM_USERMAX_ADDR_HW	8191	// ユーザ使用の最大アドレス値($HWのCHｱﾄﾞﾚｽ)
//-------------------------------------------------------------------
// 関数プロトタイプ宣言
//-------------------------------------------------------------------
extern ULONG WINAPI VLC_Open(struct VLC_Open_Para *);
extern VOID WINAPI VLC_Close(VOID);
extern ULONG WINAPI VLC_Comm(ULONG,ULONG,ULONG,PVOID,PVOID,ULONG);
extern ULONG WINAPI VLC_Comm_BW(PULONG,PULONG,PVOID,PVOID,ULONG);
extern ULONG WINAPI VLC_RecvMsg(PULONG,PULONG,PULONG,PULONG,PVOID,
									PSHORT,ULONG);
extern ULONG WINAPI VLC_SendMsg(ULONG,ULONG,ULONG,PVOID,SHORT);
extern ULONG WINAPI VLC_WriteSmem(ULONG ulMtype,ULONG ulTop, ULONG ulNum, 
					PSHORT psValue,ULONG ulFlags);
extern ULONG WINAPI VLC_WriteSmemBit(ULONG ulMtype,ULONG ulTop, 
					ULONG ulNum, PCHAR pcValue,ULONG ulFlags);
extern ULONG WINAPI VLC_ReadSmem(ULONG ulMtype,ULONG ulTop, ULONG ulNum,
					 PSHORT psValue,ULONG ulFlags);
extern ULONG WINAPI VLC_ReadSmemBit(ULONG ulMtype,ULONG ulTop, ULONG ulNum,
					PCHAR pcValue,ULONG ulFlags);
extern ULONG WINAPI VLA_SBSWDataSet(USHORT ulType,SHORT nMonType,ULONG ulTop,	ULONG ulNum,
                    PBYTE pcSend, BOOL bFlag);
extern SHORT WINAPI VLA_SbSwWrite(SHORT  nType,SHORT  nMonType,ULONG  uDevType,ULONG  uAddress,
						   ULONG  uLen,ULONG  ulTop,ULONG  ulNum,PBYTE  op_buf);
extern SHORT WINAPI VLA_TR0000( VOID );
extern SHORT WINAPI VLA_TR1001( VOID );
extern VOID  WINAPI VLA_EV_SET( ULONG ulMtype );
extern SHORT SetSBSWTempData( short sType, short sPos);
extern PWORD VLA_GetPrgGlobalData( SHORT stype, short npc );
extern short CheckSystemMemoryMap( short sType, short sPos);
extern SHORT SetSBSWMemData( short sType, short sPos);
/* 2001.5.18 add by S.Nakata (S) :SB/SWマップ1本化 */
extern ULONG WINAPI VLA_SBSWDataSet2(short, short, short );
/* 2001.5.18 add by S.Nakata (E) :SB/SWマップ1本化 */


#endif //___VLC_WIN_H___
