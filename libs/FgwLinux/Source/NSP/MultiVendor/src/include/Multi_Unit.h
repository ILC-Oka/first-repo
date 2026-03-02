/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MULTI_UNIT_H_
#define _MULTI_UNIT_H_

#define		__DEBUG__

#include <finsgw.h>
#include <FgwShmem.h>

#include "debug_p.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

typedef BYTE BOOL;

extern int gDeviceNo; /**< @see Multi_Unit.c */

/** 指定のネットアドレスが、MVENが現在動作しているポートのホストアドレスかどうかを判定するマクロ */
#define IS_NET_ADDR_FOR_THIS_PORT(netaddr) ((gDeviceNo==0&&netaddr==111)||(gDeviceNo==1&&netaddr==112))

/*-----------------------------------------------------
 * MULTI Common Information
 *-----------------------------------------------------*/
#define cNETTABLENAME_SIZE			128
#define cMULTICONVFILENAME_SIZE		cNETTABLENAME_SIZE
#define	cPROCESSNAME_SIZE			32
#define cPROTOCOLNAME_SIZE			128
#define cCONTROLLERNAME_SIZE		128

/*-----------------------------------------------------
 * MULTI Shard Memory Information
 *-----------------------------------------------------*/
#define cMULTI_SHMEM_NAME			"FgwSegment"

/*-----------------------------------------------------
 * Process Name
 *-----------------------------------------------------*/
#define cMULTIUNIT_NAME				"MVEN"			/* MultiVendor Unit name			*/
#define cMULTIUNIT_PROCNAME			"MVEN%d"		/* MultiVendor Unit process name	*/
#define cMULTIUNIT_LOGNAME			"FGW-MVEN"		/* MultiVendor Unit log name		*/

/*-----------------------------------------------------
 * Start
 *-----------------------------------------------------*/
#define MAX_COMRECEIVE		(2048)

/*-----------------------------------------------------
 * protocol type
 *-----------------------------------------------------*/
#define PROTOTYPE_MULTI			"MULTI"
#define PROTOTYPE_MULTICV		"MULTI-CV"
#define PROTOTYPE_MULTI_NUM		1
#define PROTOTYPE_MULTICV_NUM	2 

/*-----------------------------------------------------
 * NodeID:MIN-MAX    UnitID:MIN-MAX    GokiID:MIN-MAX
 *-----------------------------------------------------*/
#define mNODEID_MIN		1		/* my NodeNo（MIN）		*/
#define	mNODEID_MAX		254		/* my NodeNo（MAX）		*/
#define	mUNITID_MIN		1		/* my UnitNo（MIN）		*/
#define	mUNITID_MAX		253		/* my UnitNo（MAX）		*/
#define	tNODEID_MIN		1		/* to NodeNo（MIN）		*/
#define	tNODEID_MAX		253		/* to NodeNo（MAX）		*/
#define	sGOKIID_MIN		0		/* MULTI Goki No.(MIN)	*/
#define	sGOKIID_MAX		31		/* MULTI Goki No.(MAX)	*/
#define	sGOKIID_MAX_NUM	32		/* MULTI Node nums(connect Serial network) */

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
#define	cCOMRECEIVELENMAX   	4096		/* maximum size of receive data			*/
#define	cFRAME_MAX				32			/* maximum size of receive data			*/
#define cFINSMSG_SIZE			2048
#define cSERIALMSG_SIZE			2048

#if 0 /* 2005.12.21 nomura 削除 カスタマイズ(GE)仕様と思われる為 */
#define	cSNPX_DATA_SIZE			1024		/* SNP-X書き込みデータ格納サイズ	*/
#endif

/*-------------------------------------------------------------
 * Multi command data frame (structure)
 *-------------------------------------------------------------*/
typedef struct {
	DWORD		msgLen;								/* メッセージ長			*/
	BYTE		msg[cCOMRECEIVELENMAX];				/* メッセージ			*/
	DWORD		frameCount;							/* フレーム数			*/
	DWORD		frameIndex;							/* カレントフレーム番号	*/
	DWORD		frameLen[cFRAME_MAX];				/* フレーム長			*/
	BYTE		frame[cFRAME_MAX][cFINSMSG_SIZE];	/* フレーム			 	*/
} tMultiMsg, *pMultiMsg;

/*-------------------------------------------------------------
 * FINS command/response data frame
 *-------------------------------------------------------------*/
typedef struct {
	FINSHEAD	head;					/* Fins Header		*/
	BYTE		data[cFINSMSG_SIZE];  	/* Message			*/
	int			dataSize;				/* Message Size		*/
} tFinsMsg, *pFinsMsg;

typedef struct {
	char			cNetTblFileName[cNETTABLENAME_SIZE];			/* ネットワークテーブル名称		*/
   	char			cMultiConvFileName[cMULTICONVFILENAME_SIZE];	/* MULTIコンバートファイル名称	*/
	BOOL			signalOccurred;									/* 終了シグナルフラグ			*/
	BOOL			trans;											/* 送信中フラグ					*/
	BOOL			messageLog;
	HNET			hFinsReceiver;									/* FINSネットワークハンドル		*/
	DWORD			nspMode;										/* 現在のNSP状態遷移			*/
	FINSADDR		MyAddr;											/* MULTIユニットアドレス		*/
    tCOMStat    	ComStat;										/* COM設定パラメータ			*/
	DWORD			timeOut;										/* タイムアウト					*/
	DWORD			startTicks;										/* 送信時のTick数				*/
	int				retryCnt;										/* リトライ回数					*/
	int				retryMax;										/* リトライ最大数				*/
	int				initialRetryCnt;
	WORD			SlaveAddr;										/* MBLKスレーブアドレス			*/
	BYTE			nodeNum;										/* 登録ノード数					*/
	tNodeInfo		NodeInfo[sGOKIID_MAX_NUM]; 						/* 接続ノード情報				*/
	pNodeInfo		nodep;

	tFinsMsg		finsCommand;									/* 送受信用バッファ				*/
	tFinsMsg		finsResponse;
	tMultiMsg		serialCommand;
	tMultiMsg		serialResponse;
} tUnitSharedInfo, *pUnitSharedInfo;

typedef struct {
	char			cUnitProcName[cPROCESSNAME_SIZE];	/* ユニットプロセス名称	*/
	HANDLE			hLog;								/* FINSログハンドル	  	*/
	pFgwShmemHandle	hSharedUnitData;					/* 共有メモリハンドル	*/
	pUnitSharedInfo	pSharedUnitInfo;					/* 共有メモリデータ		*/
} tUnitLocalInfo, *pUnitLocalInfo;

extern tUnitLocalInfo		ld;
extern tUnitSharedInfo		sd;

/*----------------------------------------------------------------
 * RUT - NSP Frame structure
 *----------------------------------------------------------------*/
#define cUUID_SIZE		16

/* 2005.12.21 nomura 追加 start */
#define	FINS_READVARIABLE_MAX	( cFINSMSG_SIZE - sizeof( tFinsPduResponseCode ) )	/* FINS読込データサイズ最大値	*/
#define	FINS_WRITEVARIABLE_MAX	( cFINSMSG_SIZE - sizeof( tFinsWriteCmdHeader ) )	/* FINS書込みデータサイズ最大値	*/

/*-------------------------------------------------------------
 * FINSコマンド構造体
 *-------------------------------------------------------------*/
/* FINS0101 Command Format */
typedef struct {
	tFinsPduCommandCode	code;		/* $01$01				*/
	BYTE				type;		/* 変数種別				*/
	tChannelOffset		offset;		/* 読出開始Address		*/
	BYTE				relay;		/* 読出開始Address(bit)	*/
	tNumberOfFactor		factor;		/* 読出要素数			*/
} tMulti_FinsPduReadCmd, *pMulti_FinsPduReadCmd;

/* 書込データより前部分のコマンド長が欲しい為に外出ししています */
typedef struct {
	tFinsPduCommandCode	code;		/* $01$02				*/
	BYTE				type;		/* 変数種別				*/
	tChannelOffset		offset;		/* 書込開始Address		*/
	BYTE				relay;		/* 書込開始Address(bit)	*/
	tNumberOfFactor		factor;		/* 書込要素数			*/
} tFinsWriteCmdHeader;

/* FIN0102 Command Format */
typedef struct {
	tFinsWriteCmdHeader	header;							/* $01$02~書込要素数まで	*/
	BYTE  				data[FINS_WRITEVARIABLE_MAX];	/* 書込data					*/
} tMulti_FinsPduWriteCmd, *pMulti_FinsPduWriteCmd;


/* FINS0104 Command Format
struct {
	tFinsPduCommandCode	code;
	tMulti_FinsComplexReadElement[n];
}*/
typedef struct {
	BYTE				type;		/* 変数種別				*/
	tChannelOffset		offset;		/* 書込開始Address		*/
	BYTE				relay;		/* 書込開始Address(bit)	*/
} tMulti_FinsComplexReadElement;


/* FINS2301 Command Format */
typedef struct {
	tFinsPduCommandCode	code;		/* $23$01				*/
	tNumberOfFactor		factor;		/* 要素数				*/
	tSetReset			setReset;	/* Set/Reset指定		*/
	BYTE				type;		/* 変数種別				*/
	tChannelOffset		offset;		/* 強制位置Address		*/
	BYTE				relay;		/* 強制位置Address(bit)	*/
} tMulti_FinsPduSetResetCmd, *pMulti_FinsPduSetResetCmd;

/*-------------------------------------------------------------
 * FINSレスポンスコマンド構造体
 *-------------------------------------------------------------*/
/* FINS0101 Response Format */
typedef struct {
	tFinsPduResponseCode	responseCode;						/* コマンドコード+終了コード	*/
	BYTE					data[FINS_READVARIABLE_MAX];		/* 読出データ					*/
} tMulti_FinsPduReadVarRes, *pMulti_FinsPduReadVarRes;

/* FINS0102 Response Format */
#define	tMulti_FinsPduWriteVarRes		tFinsPduResponseCode	/* コマンドコード+終了コード	*/
/* FINS2301 Response Format */
#define	tMulti_FinsPduSetResetVarRes	tFinsPduResponseCode	/* コマンドコード+終了コード	*/
/* 2005.12.21 nomura 追加 end */
/* FINS0501 Response Format */
#define	tMulti_FinsPduConnectVarRes		tFinsPduResponseCode	/* コマンドコード+終了コード	*/
/* 2006.7.24 wakamori 追加 end */
/* FINS0104 Response Format Element*/
typedef struct {
	BYTE	type;
	BYTE	bdata;
}ByteElement;

typedef struct {
	BYTE	type;
	tBigEndian wdata;
}WordElement;

typedef struct	{
	BYTE	type;
	DWORD	dwdata;
}DwordElement;
	

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT	void	Multi_StartUnit( void );

EXPORT	int		rut_send(unsigned char* ptr, int len);
EXPORT	int		rut_recv(void);
EXPORT	int 	rut_recvOne(char* ch);
EXPORT	int		rut_setRS485flag(int sw);
EXPORT	char*	rut_rbuf(void);
EXPORT	void	rut_rFlush(void);

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MULTI_UNIT_H_ */

