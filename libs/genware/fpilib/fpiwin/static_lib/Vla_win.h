//==========================================================================
// VLAPI (for Windows) 用 include file
//
// Copyright(C) 1994-2007 by International Laboratory Corporation
// All Rights Reserved.
//
//==========================================================================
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

#define SMEM_ERR_WINAPI					9998	/* WinAPIエラ－							*/
#define SMEM_ERR_LIB					9999	/* 内部エラ－							*/

//-------------------------------------------------------------------
// 関数プロトタイプ宣言
//-------------------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif
ULONG WINAPI VLA_Open(struct VLA_Open_Para *u);
VOID  WINAPI VLA_Close(VOID);
ULONG WINAPI VLA_Read(ULONG,ULONG,ULONG,PSHORT,ULONG);
ULONG WINAPI VLA_ReadMux(ULONG,ULONG *,ULONG *,ULONG *,PSHORT);
ULONG WINAPI VLA_ReadBit(ULONG,ULONG,ULONG,PCHAR,ULONG);
ULONG WINAPI VLA_Write(ULONG,ULONG,ULONG,PSHORT,ULONG);
ULONG WINAPI VLA_WriteBit(ULONG,ULONG,ULONG,PCHAR,ULONG);
ULONG WINAPI VLA_WriteWithFlag(ULONG,ULONG,ULONG,PSHORT,PSHORT,ULONG);
ULONG WINAPI VLA_EntAppName(struct VLA_Open_Para *u);
ULONG WINAPI VLA_ReadApp(PSZ,ULONG,ULONG,PSHORT);
ULONG WINAPI VLA_ReadCmInfo(PCHAR);
ULONG WINAPI VLA_ReadAppInfo(PCHAR);
ULONG WINAPI VLA_WriteApp(PSZ,ULONG,ULONG,PSHORT,ULONG);
ULONG WINAPI VLA_SendMsg(ULONG,ULONG,ULONG,ULONG,ULONG,PCHAR,ULONG);
ULONG WINAPI VLA_RecvMsg(ULONG,ULONG *,ULONG *,ULONG *,PCHAR,ULONG);
ULONG WINAPI VLA_WriteSmem(ULONG,ULONG,ULONG,PSHORT,ULONG);
ULONG WINAPI VLA_WriteSmemBit(ULONG,ULONG,ULONG,PCHAR,ULONG);
ULONG WINAPI VLA_Sleep(ULONG);
ULONG WINAPI VLA_GetOsVersion(ULONG *, ULONG *, ULONG *, ULONG *);

ULONG WINAPI VLA_OpenN(struct VLA_Open_ParaN *,HANDLE *);
VOID  WINAPI VLA_CloseN(HANDLE);
ULONG WINAPI VLA_ReadN(ULONG,ULONG,ULONG,PSHORT,ULONG,HANDLE);
ULONG WINAPI VLA_ReadBitN(ULONG,ULONG,ULONG,PCHAR,ULONG,HANDLE);
ULONG WINAPI VLA_WriteN(ULONG,ULONG,ULONG,PSHORT,ULONG,HANDLE);
ULONG WINAPI VLA_WriteBitN(ULONG,ULONG,ULONG,PCHAR,ULONG,HANDLE);
ULONG WINAPI VLA_ReadMuxN(ULONG,ULONG *,ULONG *,ULONG *,PSHORT,HANDLE);
ULONG WINAPI VLA_SendMsgN(ULONG,ULONG,ULONG,ULONG,ULONG,PCHAR,ULONG,HANDLE);
ULONG WINAPI VLA_RecvMsgN(ULONG,ULONG *,ULONG *,ULONG *,PCHAR,ULONG,HANDLE);

ULONG WINAPI VLA_StartVlinks(PCHAR,PCHAR);
ULONG WINAPI VLA_FindAppTitle(PCHAR,ULONG);

ULONG WINAPI VLA_StartAPP(HANDLE,PCHAR,PCHAR,PCHAR,PCHAR,ULONG,ULONG,ULONG,ULONG,PTMHANDLE);
ULONG WINAPI VLA_SendCloseMsg(HANDLE,PCHAR,ULONG,ULONG,ULONG,PTMHANDLE,ULONG);
ULONG WINAPI VLA_WinTop(HANDLE,PCHAR,ULONG,ULONG,ULONG,PTMHANDLE,ULONG);
ULONG WINAPI VLA_GetReqStatus(HANDLE,TMHANDLE,PULONG);
ULONG WINAPI VLA_CancelReq(HANDLE,TMHANDLE);

ULONG WINAPI VLA_OpenEvQueue(HANDLE hVlinks, ULONG ulEvQueueNum, PULONG pulRetEvQueueNum, CHAR szName[9], HANDLE *pheqEvQueue, ULONG ulFlags);
ULONG WINAPI VLA_CloseEvQueue(HANDLE hEvQueue, ULONG ulFlags);
ULONG WINAPI VLA_ReadEvQueue(HANDLE hEvQueue, PSHORT psType, char *pszAppName, PEVQUEUE_PACK pevqPack, ULONG ulFlags);
ULONG WINAPI VLA_WriteEvQueue(HANDLE hVlinks, ULONG ulEvQueueNum, PEVQUEUE_PACK pevqPack);
ULONG WINAPI VLA_GetNamedEvQueueNum(HANDLE hVlinks, CHAR szName[9], PULONG pulRetEvQueueNum, PULONG pulRetEvQueueNumBuf, ULONG ulFlags);
ULONG WINAPI VLA_GetUsableEvQueueNum(HANDLE hVlinks, PULONG pulRetEvQueueNum, PULONG pulRetEvQueueNumBuf, ULONG ulFlags);
ULONG WINAPI VLA_GetUsedEvQueueNum(HANDLE hVlinks, PULONG pulRetEvQueueNum, PULONG pulRetEvQueueNumBuf, ULONG ulFlags);
ULONG WINAPI VLA_GetEvQueueName(HANDLE hVlinks, ULONG ulEvQueueNum, PCHAR pszName);
ULONG WINAPI VLA_GetMaxEvQueueNum(HANDLE hVlinks, PULONG pulMaxEvQueueNum);
#ifdef __cplusplus
}
#endif

//-------------------------------------------------------------------
// コメント定数
//-------------------------------------------------------------------
#define CMNT_LEN	32			/* コメントデ－タ長 */
#define CMNT_ERR_IFEXIST	0	/* 新規作成時にファイルが存在すればエラ－ */
#define CMNT_CREATE_IFEXIST	1	/* 新規作成時に強制的にファイル作成 */
#define CMNT_DEF_SBSIZE		256	/* SBの点数 */
#define CMNT_DEF_SWSIZE		256	/* SWの点数 */
#define CMNT_HEADER_SIZE	sizeof(long)*4
//-------------------------------------------------------------------
// コメント戻り値
//-------------------------------------------------------------------
#define CMNT_ERR_FILE_NOT_FOUND 300	/* コメントファイルがオ－プンできない */
#define CMNT_ERR_FILE_READ		301	/* コメントファイル読み出しエラ－ */
#define CMNT_ERR_FILE_NOT_OPEN	302	/* コメントファイルがオ－プンされてない */
#define CMNT_ERR_FILE_WRITE		303	/* コメントファイル書込みエラ－ */
#define CMNT_ERR_FILE_EXIST		304 /* コメントファイルが存在する */
#define CMNT_ERR_ILLEGAL_NO		305	/* 指定のサイズ,点数,パラメ－タが不正 */
//-------------------------------------------------------------------
// コメント関数プロトタイプ宣言
//-------------------------------------------------------------------
ULONG WINAPI VLA_CreateCmnt(PSZ pszProjPath,PSZ pszProj,LONG lSizeCB,LONG lSizeCW,PSZ pszSysPath,ULONG ulFlags);
ULONG WINAPI VLA_OpenCmnt(PSZ pszProjPath,PSZ pszProj,PLONG plSizeTb);
VOID WINAPI VLA_CloseCmnt(VOID);
ULONG WINAPI VLA_GetCmnt(ULONG ulType,ULONG ulTop,ULONG ulNum,PCHAR pcCmnt);
ULONG WINAPI VLA_PutCmnt(ULONG ulType,ULONG ulTop,ULONG ulNum,PCHAR pcCmnt);

//-------------------------------------------------------------------
// INTAWORLD定数、戻り値
//-------------------------------------------------------------------
#define SMEM_ERR_FILE_NOT_FOUND	200		/* TAG ファイルがオ－プンできない */
#define SMEM_ERR_FILE_READ	201			/* TAG ファイル読み出しエラ－ */
#define SMEM_ERR_FILE_NOT_OPEN	202		/* TAG ファイルがオ－プンされてない */
#define SMEM_ERR_ILLEGAL_TAG	203		/* 不正なタグ名 */
#define SMEM_ERR_TAG_NOT_FOUND	204		/* 存在しないタグ名 */
#define SMEM_ERR_ILLEGAL_TYPE	205		/* タグタイプが合わない */
//-------------------------------------------------------------------
// INTAWORLD関数プロトタイプ宣言
//-------------------------------------------------------------------
ULONG WINAPI VLA_InitInta(VOID);
VOID WINAPI VLA_EndInta(VOID);
ULONG WINAPI VLA_ReadTag(PSZ ,PULONG,ULONG);
ULONG WINAPI VLA_WriteTag(PSZ ,ULONG,ULONG);

/*-------------------------------------------------------------------
  VLINKS CMメッセージ通信エラーコード
-------------------------------------------------------------------*/
#define CM_FUNCTION_DONE   	0x00000000L	/*	正常に完了						*/
#define CM_CONNECT_OVERFLOW 0x00000FFFL /*	接続可能数を超えた				*/
#define CM_MON_NODATA 	    0x00001000L	/*	モニタするデータがない			*/
#define CM_MON_NOSTART	   	0x00001001L	/*	モニタ中でない					*/
#define CM_MON_OVERFLOW	   	0x00001002L	/*	登録数を超えてモニタ要求した	*/
#define CM_HOST_UNKNOWN     0x00002000L	/*	知らないホストがある(扱えない)	*/
#define CM_HOST_OVERLEN     0x00002001L	/*	lenが長すぎる					*/
#define CM_HOST_OVERFLOW    0x00002FFFL	/*	登録可能数を超えた				*/
#define CM_NO_CONNECT_APP   0x00008000L	/*	接続していない					*/
#define CM_GENERAL_ERROR    0x0000FFFFL	/*	その他のエラー(CM固有など)		*/
#define CM_UNKNOWN_COMMAND  0xFFFFFFFFL	/*	知らないファンクション			*/
