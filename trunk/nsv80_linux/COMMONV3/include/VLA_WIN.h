//==========================================================================
// VLAPI (for Windows) 用 include file
//
// Copyright(C) 1994-1997 by International Laboratory Corporation
// All Rights Reserved.
//
//==========================================================================
#ifndef ___VLA_WIN_H___
#define ___VLA_WIN_H___


#ifdef	_OS9000
#include <inet/socket.h>
typedef	int	SOCKET;

#endif//_OS9000
//-------------------------------------------------------------------
// structure
//-------------------------------------------------------------------
struct VLA_Open_Para {
	LONG lAppBufWsize;	/* アプリケ－ション専用バッファサイズ (word) */
	LONG lRxMsgBsize;	/* メッセ－ジ通信バッファサイズ(CM->APP) (byte) */
	CHAR szName[9];		/* APP NAME文字列(max 8 char) */
};

// net-vlapi 
#define MAX_HOST_NAME_NUM	(15+1)
struct VLA_Open_ParaN {
	LONG lAppBufWsize;		/* アプリケ－ション専用バッファサイズ (word) */
	LONG lRxMsgBsize;		/* メッセ－ジ通信バッファサイズ(CM->APP) (byte) */
	CHAR szName[9];			/* APP NAME文字列(max 8 char) */
	CHAR szServerName[MAX_HOST_NAME_NUM];	/* サーバ名 */
};
struct VLA_Open_ParaS {
	LONG lAppBufWsize;		/* アプリケ－ション専用バッファサイズ (word) */
	LONG lRxMsgBsize;		/* メッセ－ジ通信バッファサイズ(CM->APP) (byte) */
	CHAR szName[9];			/* APP NAME文字列(max 8 char) */
	CHAR szServerName[MAX_HOST_NAME_NUM];	/* サーバ名 */
	ULONG ulPortNo;			/* ポート番号 */
	SHORT sRetryCount;		/* (接続時の)リトライ回数 */
};
struct VLA_Remote_Para {
	CHAR szServerName[MAX_HOST_NAME_NUM];	/* サーバ名 */
	ULONG ulPortNo;			/* ポート番号 */
	SHORT sRetryCount;		/* (接続時の)リトライ回数 */
};

// ev queue 
typedef struct _evQueuePack {
	ULONG	ulID;			/* イベントID							*/
	ULONG	ulSize;			/* 付属データ(pData)バイト数			*/
	void	*pData;			/* 付属データ							*/
} EVQUEUE_PACK;
typedef EVQUEUE_PACK * PEVQUEUE_PACK;

// TaskManager
typedef ULONG TMHANDLE;							// 処理要求番号
typedef ULONG *PTMHANDLE;						// 
#define TM_STARTAPP_HIDE				(0UL)	// Ｗｉｎｄｏｗ形状(SW_HIDE)
#define TM_STARTAPP_MINIMIZE			(1UL)	// Ｗｉｎｄｏｗ形状(SW_MINIMIZE)
#define TM_STARTAPP_RESTORE				(2UL)	// Ｗｉｎｄｏｗ形状(SW_RESTORE)
#define TM_STARTAPP_SHOW				(3UL)	// Ｗｉｎｄｏｗ形状(SW_SHOW)
#define TM_STARTAPP_SHOWDEFAULT			(4UL)	// Ｗｉｎｄｏｗ形状(SW_SHOWDEFAULT)
#define TM_STARTAPP_SHOWMAXIMIZED		(5UL)	// Ｗｉｎｄｏｗ形状(SW_SHOWMAXIMIZED)
#define TM_STARTAPP_SHOWMINIMIZED		(6UL)	// Ｗｉｎｄｏｗ形状(SW_SHOWMINIMIZED)
#define TM_STARTAPP_SHOWMINNOACTIVE		(7UL)	// Ｗｉｎｄｏｗ形状(SW_SHOWMINNOACTIVE)
#define TM_STARTAPP_SHOWNA				(8UL)	// Ｗｉｎｄｏｗ形状(SW_SHOWNA)
#define TM_STARTAPP_SHOWNOACTIVATE		(9UL)	// Ｗｉｎｄｏｗ形状(SW_SHOWNOACTIVATE)
#define TM_STARTAPP_SHOWNORMAL			(10UL)	// Ｗｉｎｄｏｗ形状(SW_SHOWNORMAL)
#define TM_STARTAPP_WINCHG				(0UL)	// 動作指示：同名有の場合、該当タスクを最前面に
#define TM_STARTAPP_NOWINCHG			(1UL)	// 動作指示：同名有の場合、正常終了する
#define TM_STARTAPP_NEWAPP				(2UL)	// 動作指示：同名有の場合も新たなアプリを起動する
#define TM_GETREQSTAT_NO_DATA			800		/* タスクマネージングデータ無し */
#define TM_GETREQSTAT_TM_WAIT			801		/* タスクマネージング待機中 */

// FindTitle
#define FIND_APP_UL						(0x10)	// 大文字小文字を区別しない
#define FIND_APP_IG						(0x20)	// 大文字小文字を区別する
#define FIND_APP_WHOLE					(0x01)	// 完全一致 
#define FIND_APP_TOP					(0x02)	// タイトル先頭を比較 
#define FIND_APP_TAIL					(0x04)	// タイトル最後を比較 
#define FIND_APP_ANY					(0x08)	// タイトルの一部を比較 

//-------------------------------------------------------------------
// モ－ドフラグ
//-------------------------------------------------------------------
#define SMEM_NORMAL_MODE	0x0000	/* Semaphore を使用するモ－ド */
#define SMEM_NOANS_MODE		0x0001	/* write without answer モ－ド */
#define SMEM_NOSEM_MODE		0x0002	/* Semaphore をしない使用モ－ド */

// VLA_OpenN 
#define SMEM_APPNAME_DOCHECK	0	/* Open時、APPNAMEをチェックする */
#define SMEM_APPNAME_NOCHECK	1	/* Open時、APPNAMEをチェックしない */

// ReadEvQueue 
#define EVQUEUE_BLOCK_READ			0x00000000
#define EVQUEUE_NOBLOCK_READ		0x00000001

// Get*EvQueueNum 
#define GET_QUEUE_NUM_NUMBER		0x00000000
#define GET_QUEUE_NUM_ARRAY			0x00000001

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
#define SMEM_TRB	100				/* transient buffer */
#define CM_INFO		1000			/* CM information */
#define APP_INFO	1001			/* App information */

/// 2003.02.20 APT40P-040不具合対応
/// SMEM TYPE定義 モニタ用$B/$Wタイプ追加
enum SMEM_OM_TYPE {
/*  $B=0       $W=1       $SB=2       $SW=3       $L=4       $TR=5     */
	SMEM_OM_B, SMEM_OM_W, SMEM_OM_SB, SMEM_OM_SW, SMEM_OM_L, SMEM_OM_TR,
/*  $HB=6          $HW=7      */
	SMEM_OM_HB, SMEM_OM_HW, 
/*  $GB=8          $GW=9      */
	SMEM_OM_GB, SMEM_OM_GW, 
/*  ﾓﾆﾀ$B=10        ﾓﾆﾀ$W=11      */
	SMEM_OM_MON_B, SMEM_OM_MON_W, 
/*  ﾓﾆﾀ$HB=12      $HW=13      */
	SMEM_OM_MON_HB, SMEM_OM_MON_HW, 
};

#define CB_MAX_SIZE	(32*1024)		/* CBの最大点数 */
#define CW_MAX_SIZE (512*1024)		/* CWの最大点数 */
#define SB_MAX_SIZE	256				/* SBの最大点数 */
#define SW_MAX_SIZE 256				/* SWの最大点数 */

#ifndef OSTYPE_UNKNOWN
#define OSTYPE_UNKNOWN 0			/* 知らないOS */
#endif
#ifndef OSTYPE_Win32sOnWin31
#define OSTYPE_Win32sOnWin31 1		/* Win32s on Windows3.1 */
#endif
#ifndef OSTYPE_Win32OnWin95
#define OSTYPE_Win32OnWin95 2		/* Win32s on Windows 95 */
#endif
#ifndef OSTYPE_Win32OnWinNT
#define OSTYPE_Win32OnWinNT 3		/* Win32s on Windows NT */
#endif

// event queue 
#define EVQUEUE_AUTONUM		100000	/* search ev-queue # automatically	*/
#define EVQUEUE_NODATA		0
#define EVQUEUE_AUTO		1
#define EVQUEUE_WRITE		2

#define SMEM_ERR_HANDLE 				-1		/* オ－プンエラ－ハンドル */

//-------------------------------------------------------------------
// 戻り値
//-------------------------------------------------------------------
#ifndef NO_ERROR
#define NO_ERROR 0						/* エラ－無し */
#endif
#define SMEM_ERR_BUSY					2		/* ビジ－エラ－							*/
#define SMEM_ERR_RANGE					6		/* 指定範囲エラ－						*/
#define SMEM_ERR_PIPEOVER				7		/* PIPE接続数オ－バ						*/
#define SMEM_ERR_NO_MEM_SVR				8		/* 共有メモリサ－バ側メモリ不足			*/
#define SMEM_ERR_NOENTRY				9		/* 共有メモリサ－バに未登録				*/
#define	SMEM_ERR_CMID_NOT_USED			10		/* CM ID NO.指定エラ－					*/
#define SMEM_ERR_APP_ALREADY_USED		11		/* ｱﾌﾟﾘｹ-ｼｮﾝ名重複指定ｴﾗ-				*/
#define SMEM_ERR_REC_NODATA				12		/* RecvMsgでの受信ﾀｲﾑｱｳﾄ				*/
#define SMEM_ERR_EMPTY_DATA				13		/* No Data avaliable */

#define SMEM_ERR_NOT_OPEN				50		/* 共有メモリに未接続					*/
#define SMEM_ERR_CANNOT_OPEN			51		/* 共有メモリに接続不能					*/
#define SMEM_ERR_NO_MEM					100		/* メモリ不足							*/
#define SMEM_ERR_TX_FAULT				101		/* 共有メモリサ－バへの送信エラ－		*/
#define SMEM_ERR_RX_FAULT				102		/* 共有メモリサ－バからの受信エラ－		*/
#define SMEM_ERR_INVALID_HANDLE 		103		/* VLINKSハンドルが不正					*/

#define SMEM_ERR_CREATE_PROCESS			200		/* CreateProcessエラー					*/
#define SMEM_ERR_NOT_FOUND				201		/* ＶＬＩＮＫＳ．ＥＸＥが無い			*/
#define SMEM_ERR_ALREADY_EXTC			202		/* 既に起動済み							*/

#define SMEM_ERR_CANNOT_EVQUEUE_ENV		400		/* イベントキューに接続不能				*/
#define SMEM_ERR_INVALID_EVQUEUE_HANDLE	401		/* イベントキューハンドル番号に誤りあり	*/
#define SMEM_ERR_ALREADY_USED_EVQUEUE	402		/* 他で使用中のイベントキュー番号		*/
#define SMEM_ERR_NOT_EMPTY_EVQUEUE		403		/* イベントキュー番号に開きが無い		*/
#define SMEM_ERR_EVQUEUE_NORIGHT		404		/* イベントキュー番号にアクセスする権利がない	*/
#define SMEM_ERR_EVQUEUE_NOREAD			405		/* 受け取り側が開設されていません		*/
#define SMEM_ERR_EVQUEUE_BUSY			406		/* イベントキュービジー					*/
#define SMEM_ERR_EVQUEUE_FAIL_WR		407		/* イベントキューWriteエラー			*/
#define SMEM_ERR_EVQUEUE_FAIL_RD		408		/* イベントキューReadエラー				*/
#define SMEM_ERR_EVQUEUE_NODATA			450		/* イベントキューReadでデータなし		*/
#define SMEM_ERR_INVALID_EVPACK_SIZE	451		/* EVQUEUE_PACKのulSizeが不足			*/
#define SMEM_ERR_INVALID_EVPACK_DATA	452		/* EVQUEUE_PACKのpData指定なし			*/
#define SMEM_ERR_ALREADY_OPENED_EVQUEUE	453		/* すでにオープン済み					*/
#define SMEM_ERR_EVQUEUE_BAD_ENV		499		/* イベントキュー環境不正				*/
#define SMEM_ERR_TM_NO_DATA				800		/* タスクマネージングデータ無し			*/
#define SMEM_TM_WAIT					801		/* タスクマネージング待機中				*/
#define SMEM_TM_COMPLETE				802		/* タスクマネージング完了				*/
#define SMEM_ERR_TM_FAIL_STARTAPP		803		/* タスクマネージングタスク起動失敗		*/
#define SMEM_ERR_TM_NOT_FOUND_STARTAPP	804		/* タスクマネージングタスクが無い		*/
#define SMEM_ERR_TM_NOT_FOUND_WINTITLE	805		/* タスクマネージングタイトルが見つけられない */
#define SMEM_ERR_TM_NO_MEM				806		/* タスクマネージングメモリ不足			*/
#define SMEM_ERR_TM_INVALID_HANDLE		807		/* 要求ハンドル不正						*/

#define	SMEM_ERR_RF_DEST_BADCOMM		900		/* 転送先で不正なコマンドコードを受信しました*/
#define	SMEM_ERR_RF_DEST_SYSCALL		901		/* 転送先システムでエラーが発生しました		*/
#define	SMEM_ERR_RF_DEST_NOTDIR			902		/* 転送先パスの構成要素がディレクトリでない	*/
#define	SMEM_ERR_RF_DEST_ACCESS			903		/* 転送先パスにアクセスが許可されていません	*/
#define	SMEM_ERR_RF_BADCOMM				920		/* 不正なコマンドコードを受信しました		*/

#define SMEM_ERR_WINAPI					9998	/* WinAPIエラ－							*/
#define SMEM_ERR_LIB					9999	/* 内部エラ－							*/

///2004/02/03 add m.abe
#define SMEM_ERR_CPROC					1024

//-------------------------------------------------------------------
// 関数プロトタイプ宣言
//-------------------------------------------------------------------

#define DLLExport


DLLExport ULONG WINAPI VLA_SendMsg(ULONG,ULONG,ULONG,ULONG,ULONG,PCHAR,ULONG);
DLLExport ULONG WINAPI VLA_RecvMsg(ULONG,ULONG *,ULONG *,ULONG *,PCHAR,ULONG);

DLLExport ULONG WINAPI VLA_OpenN(struct VLA_Open_ParaN *,HANDLE *);
DLLExport VOID  WINAPI VLA_CloseN(HANDLE);
DLLExport ULONG WINAPI VLA_ReadN(ULONG,ULONG,ULONG,PSHORT,ULONG,HANDLE);
DLLExport ULONG WINAPI VLA_ReadBitN(ULONG,ULONG,ULONG,PCHAR,ULONG,HANDLE);
DLLExport ULONG WINAPI VLA_WriteN(ULONG,ULONG,ULONG,PSHORT,ULONG,HANDLE);
DLLExport ULONG WINAPI VLA_WriteBitN(ULONG,ULONG,ULONG,PCHAR,ULONG,HANDLE);
DLLExport ULONG WINAPI VLA_ReadMuxN(ULONG,ULONG *,ULONG *,ULONG *,PSHORT,HANDLE);
DLLExport ULONG WINAPI VLA_SendMsgN(ULONG,ULONG,ULONG,ULONG,ULONG,PCHAR,ULONG,HANDLE);
DLLExport ULONG WINAPI VLA_RecvMsgN(ULONG,ULONG *,ULONG *,ULONG *,PCHAR,ULONG,HANDLE);

DLLExport ULONG WINAPI VLA_ReadBitS(ULONG ulMtype,ULONG ulTop, ULONG ulNum,PCHAR pcValue,ULONG ulFlags,HANDLE hHandle);

SHORT WINAPI VLA_EvntOpen(SHORT no);
VOID WINAPI VLA_EvntClose( SHORT no );
SHORT WINAPI VLA_EvntRead(ULONG ulMtype,ULONG ulTop, ULONG ulNum,PSHORT psValue);
SHORT WINAPI VLA_EvntReadBit(ULONG ulMtype,ULONG ulTop, ULONG ulNum,PCHAR pcValue);
SHORT WINAPI VLA_EvntReadMux(ULONG ulReqn,ULONG *ulType,ULONG *ulTop, ULONG *ulNum,PSHORT psRet);
SHORT WINAPI VLA_EvntWrite(ULONG ulType,ULONG ulTop, ULONG ulNum,PSHORT psSend);
SHORT WINAPI VLA_EvntWriteBit(ULONG ulType,ULONG ulTop, ULONG ulNum,PCHAR pcSend);
WORD WINAPI VLA_EvntLInfo(ULONG wType, ULONG *wTop, ULONG *wMax, ULONG wMode);

#endif	//___VLA_WIN_H___

