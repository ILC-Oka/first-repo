/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _HLK_UNIT_H_
#define _HLK_UNIT_H_

#include <finsgw.h>
#include <FgwShmem.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

//#define	DEBUG

/*-----------------------------------------------------
 * HLK Common Information
 *-----------------------------------------------------*/
#define cNETTABLENAME_SIZE			128
#define cSYSWAYCONVFILENAME_SIZE	cNETTABLENAME_SIZE
#define	cPROCESSNAME_SIZE			32
#define cPROTOCOLNAME_SIZE			128
#define cCONTROLLERNAME_SIZE		128

/*-----------------------------------------------------
 * HLK Shard Memory Information
 *-----------------------------------------------------*/
#define cHLK_SHMEM_NAME				"FgwSegment"

/*-----------------------------------------------------
 * Process Name
 *-----------------------------------------------------*/
#define cHLKUNIT_NAME				"HLK"		/* HLK Unit name			*/
#define cHLKUNIT_PROCNAME			"HLK%d"		/* HLK Unit process name	*/
#define cHLKUNIT_LOGNAME			"FGW-HLK"	/* HLK Unit log name		*/

/*-----------------------------------------------------
 * Start
 *-----------------------------------------------------*/
#define MAX_COMRECEIVE		(2048)

/*-----------------------------------------------------
 * protocol type
 *-----------------------------------------------------*/
#define PROTOTYPE_SYSWAY		"SYSWAY"
#define PROTOTYPE_SYSWAYCV		"SYSWAY-CV"
#define PROTOTYPE_SYSWAY_NUM	1
#define PROTOTYPE_SYSWAYCV_NUM	2

/*-----------------------------------------------------
 * NodeID:MIN-MAX    UnitID:MIN-MAX    GokiID:MIN-MAX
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
    BYTE    dataBits;		/* データビット長	*/
    BYTE    stopBits;		/* ストップビット長	*/
    BYTE	parity;			/* パリティ			*/
} tCOMStat, *pCOMStat;

typedef	struct {
	BYTE	finsNode;							/* ノード番号(HlkNetTbl.ini 1桁目)	*/
	BYTE	goki;								/* 号機番号  (HlkNetTbl.ini 2桁目)	*/
	int		protocol;							/* プロトコル番号		*/
	char	controller[cCONTROLLERNAME_SIZE];	/* コントローラ名称		*/
	void   *pAreaInfo;							/* エリア変換テーブルへのポインタ	*/
} tNodeInfo, *pNodeInfo;


/*-----------------------------------------------------
 * data length
 *-----------------------------------------------------*/
#define	cFINS_CMD_LENMAX		2000		/* FinsGW command len max(2000byte)		*/
#define	cFINS_RES_LENMAX		2000		/* FinsGW receive len max(2000byte)		*/
#define	cCOMRECEIVELENMAX   	4096		/* maximum size of receive data					*/
#define	cFRAME_MAX				32			/* maximum size of receive data					*/
#define cFINSMSG_SIZE			2048
#define cSERIALMSG_SIZE			2048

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
} tHlkMsg, *pHlkMsg;

/*-------------------------------------------------------------
 * FINS command/response data frame
 *-------------------------------------------------------------*/
typedef struct {
	FINSHEAD	head;					/* Fins Header		*/
	BYTE		data[cFINSMSG_SIZE];  	/* Message			*/
	int			dataSize;				/* Message Size		*/
} tFinsMsg, *pFinsMsg;

/* structure for convert SYSWAY command	*/
typedef struct {
	tFinsMsg	finsCommand;
	tFinsMsg	finsResponse;
	tHlkMsg		serialCommand;
	tHlkMsg		serialResponse;
	pNodeInfo	nodep;
} tConvertBuffer, *pConvertBuffer;

typedef struct {
	char		cNetTblFileName[cNETTABLENAME_SIZE];		/* ネットワークテーブル名称		*/
   	char		cSwayConvFileName[cSYSWAYCONVFILENAME_SIZE];/* SYSWAYコンバートファイル名称	*/
	HNET		hFinsReceiver;					/* FINSネットワークハンドル	*/
	FINSADDR	MyAddr;							/* SYSWAYユニットアドレス	*/
	tCOMStat    ComStat;						/* COM設定パラメータ		*/
	DWORD		timeOut;						/* タイムアウト				*/
	DWORD		startTicks;						/* 送信時のTick数			*/
	int			retryCnt;						/* リトライ回数				*/
	int			retryMax;						/* リトライ最大数			*/
	int			initialRetryCnt;
	int			nDeviceNo;
	WORD		nspMode;						/* 現在のNSP状態遷移		*/
	BOOL		signalOccurred;					/* 終了シグナルフラグ		*/
	BOOL		trans;							/* 送信中フラグ				*/
	BYTE		nodeNum;						/* 登録ノード数				*/
	tNodeInfo	NodeInfo[sGOKIID_MAX_NUM]; 		/* 接続ノード情報			*/
	pConvertBuffer	pComResBuf;
	BOOL		messageLog;
} tUnitSharedInfo, *pUnitSharedInfo;

typedef struct {
	char			cUnitProcName[cPROCESSNAME_SIZE];	/* ユニットプロセス名称	*/
	HANDLE			hLog;								/* FINSログハンドル	  	*/
} tUnitLocalInfo, *pUnitLocalInfo;

/*----------------------------------------------------------------
 * RUT - NSP Frame structure
 *----------------------------------------------------------------*/
extern tConvertBuffer	ComResBuf;					/* 送受信用バッファ			*/

#define cABORTCMND_SIZE		64		/* アボートコマンドバッファサイズ */
#define cABORT_WAIT_TIME	20		/* ABORT送信後のWait時間 */

/*-------------------------------------------------------------
 * プロトタイプ宣言(HlkTrans.c)
 *-------------------------------------------------------------*/
EXPORT void SwayTransaction( void );

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _HLK_UNIT_H_ */

