/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MLK_UNIT_H_
#define _MLK_UNIT_H_

#include <finsgw.h>
#include <FgwShmem.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*-----------------------------------------------------
 * MLK Common Information
 *-----------------------------------------------------*/
#define	cPROCESSNAME_SIZE			32
#ifdef NB_V1 //暫定
#define cCONTROLLERNAME_SIZE		128
#endif

/*-----------------------------------------------------
 * MLK Shard Memory Information
 *-----------------------------------------------------*/
#define cMLK_SHMEM_NAME				"FgwSegment"

/*-----------------------------------------------------
 * Process Name
 *-----------------------------------------------------*/
#define cMLKUNIT_NAME				"MEMLINK"		/* MLK Unit name			*/
#define cMLKUNIT_PROCNAME			"MEMLINK%d"		/* MLK Unit process name	*/
#define cMLKUNIT_LOGNAME			"FGW-MEMLINK"	/* MLK Unit log name		*/

/*-----------------------------------------------------
 * NodeID:MIN-MAX	 UnitID:MIN-MAX    GokiID:MIN-MAX
 *-----------------------------------------------------*/
#define mNODEID_MIN		1		/* my NodeNo（MIN）		*/
#define	mNODEID_MAX		254		/* my NodeNo（MAX）		*/
#define	mUNITID_MIN		1		/* my UnitNo（MIN）		*/
#define	mUNITID_MAX		253		/* my UnitNo（MAX）		*/
#define	tNODEID_MIN		1		/* to NodeNo（MIN）		*/
#define	tNODEID_MAX		253		/* to NodeNo（MAX）		*/
#define	sGOKIID_MIN		0		/* SYSWAY Goki No.(MIN)	*/
#define	sGOKIID_MAX		31		/* SYSWAY Goki No.(MAX) */
#define	sGOKIID_MAX_NUM	32		/* SYSWAY Node nums(connect Serial network) */

/*-----------------------------------------------------
 * End
 *-----------------------------------------------------*/
typedef struct {
	DWORD	baudRate;		/* ボーレート 		*/
	BYTE	dataBits;		/* データビット長	*/
	BYTE	stopBits;		/* ストップビット長	*/
	BYTE	parity;		/* パリティ			*/
} tCOMStat, *pCOMStat;

#ifdef NB_V1 //暫定
typedef	struct {
	BYTE	finsNode;							/* ノード番号(MlkNetTbl.ini 1桁目)	*/
	BYTE	goki;								/* 号機番号  (MlkNetTbl.ini 2桁目)	*/
	int		protocol;							/* プロトコル番号		*/
/*	char	protocol[cPROTOCOLNAME_SIZE];		/* プロトコル名称		*/
	char	controller[cCONTROLLERNAME_SIZE];	/* コントローラ名称		*/
	void   *pAreaInfo;							/* エリア変換テーブルへのポインタ	*/
} tNodeInfo, *pNodeInfo;
#endif

/*-----------------------------------------------------
 * data length
 *-----------------------------------------------------*/
#define	cFINS_CMD_LENMAX		2000		/* FinsGW command len max(2000byte)		*/
#define	cFINS_RES_LENMAX		2000		/* FinsGW receive len max(2000byte)		*/
#define	cCOMRECEIVELENMAX		4096		/* maximum size of receive data					*/
#ifdef NB_V1 //暫定
#define	cFRAME_MAX				32			/* maximum size of receive data					*/
#define cFINSMSG_SIZE			2048
#define cSERIALMSG_SIZE			2048
#else
#define cFINSMSG_SIZE			2048
#define cSERIALMSG_SIZE			521			/* 100CH分の書込コマンドにて最大521バイト */
#endif

#ifdef NB_V1 //暫定
/*-------------------------------------------------------------
 * SYSWAY command data frame (structure)
 *-------------------------------------------------------------*/
typedef struct {
	DWORD	msgLen;								/* メッセージ長			*/
	BYTE	msg[cCOMRECEIVELENMAX];				/* メッセージ			*/
	DWORD	frameCount;							/* フレーム数			*/
	DWORD	frameIndex;							/* カレントフレーム番号	*/
	DWORD	frameLen[cFRAME_MAX];				/* フレーム長			*/
	BYTE	frame[cFRAME_MAX][cFINSMSG_SIZE];	/* フレーム			 	*/
} tMlkMsg, *pMlkMsg;
#endif

/*-------------------------------------------------------------
 * FINS command/response data frame
 *-------------------------------------------------------------*/
typedef struct {
	FINSHEAD	head;					/* Fins Header		*/
	BYTE		data[cFINSMSG_SIZE];  	/* Message			*/
	int			dataSize;				/* Message Size		*/
} tFinsMsg, *pFinsMsg;

#ifdef NB_V1 //暫定
/* structure for convert SYSWAY command	*/
typedef struct {
	tFinsMsg	finsCommand;
	tFinsMsg	finsResponse;
	tMlkMsg		serialCommand;
	tMlkMsg		serialResponse;
	pNodeInfo	nodep;
} tConvertBuffer, *pConvertBuffer;
#endif

typedef struct {
	BOOL		signalOccurred;					/* 終了シグナルフラグ		*/
	HNET		hFinsReceiver;					/* FINSネットワークハンドル	*/
	DWORD		nspMode;						/* 現在のNSP状態遷移		*/
	DWORD		startTicks;						/* 送信時のTick数			*/

	int			sr_msgInp;						/* リングバッファ書込位置	*/
	int			sr_msgOut;						/* リングバッファ読出位置(フレーム読み出し先頭)	*/
	int			sr_msgScn;						/* リングバッファ読出位置(フレーム読み出しのためのスキャン用)	*/
	int			sr_msgLen;						/* リングバッファ有効長		*/
	int			sr_ESC;							/* リングバッファ取り出し時にESCを見つけた場所 */
	BYTE		sr_msg[cCOMRECEIVELENMAX];		/* リングバッファ領域		*/
	BYTE		sr_str[cSERIALMSG_SIZE];		/* リングバッファからストレートバッファに展開 */

	FINSADDR	MyAddr;							/* 設定：SYSWAYユニットアドレス	*/
	tCOMStat	ComStat;						/* 設定：COM設定パラメータ		*/
	DWORD		timeOut;						/* 設定：タイムアウト				*/
	int			retryMax;						/* 設定：リトライ最大数			*/
	BOOL		messageLog;						/* 設定：FGW messageLog出力フラグ */
	BOOL		Response;						/* 設定：レスポンスを返す設定かどうか */
	WORD		FlowControl;					/* 設定：0:None 1:Hard 2:Soft		*/
	WORD		SBNotify;						/* 設定：$B変更を通知する範囲 */
	WORD		SWNotify;						/* 設定：$W変更を通知する範囲 */
	WORD		SHBNotify;						/* 設定：$HB変更を通知する範囲 */
	WORD		SHWNotify;						/* 設定：$HW変更を通知する範囲 */

#ifdef NB_V1 //暫定
	FINSADDR	RutAddr;						/* RemoteUARTユニットアドレス	*/
	BYTE		nodeNum;						/* 登録ノード数				*/
	tNodeInfo	NodeInfo[sGOKIID_MAX_NUM]; 		/* 接続ノード情報			*/
	tConvertBuffer	ComResBuf;					/* 送受信用バッファ			*/
	int			initialRetryCnt;
#endif
} tUnitSharedInfo, *pUnitSharedInfo;

typedef struct {
	char				cUnitProcName[cPROCESSNAME_SIZE];	/* ユニットプロセス名称	*/
	HANDLE				hLog;								/* FINSログハンドル	  	*/
	pFgwShmemHandle		hSharedUnitData;					/* 共有メモリハンドル	*/
	pUnitSharedInfo		pSharedUnitInfo;					/* 共有メモリデータ		*/
	int					nPortNo;
} tUnitLocalInfo, *pUnitLocalInfo;


/*----------------------------------------------------------------
 * RUT - NSP Frame structure
 *----------------------------------------------------------------*/
#define cUUID_SIZE		16
#define	cUUID			0x03,0x7f,0xAD,0x20,0xD0,0x86,0x11,0xD2,0x99,0x36,0x00,0x20,0x18,0x2C,0x7E,0x2D
#ifdef NB_V1
static BYTE gUUID[cUUID_SIZE] = {0x03,0x7f,0xAD,0x20,0xD0,0x86,0x11,0xD2,
			 					0x99,0x36,0x00,0x20,0x18,0x2C,0x7E,0x2D};
#else
#define	gUUID			(HEAD3225_RUT+2)
extern	const char		HEAD3225_RUT[22];
#endif

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT void StartUnit( void );


#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MLK_UNIT_H_ */

