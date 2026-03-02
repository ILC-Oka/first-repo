/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MULTI_COMMON_H_
#define _MULTI_COMMON_H_

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>
#include "Multi_Unit.h"
#include "debug_p.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* finshead.hへ登録可能? */
#define __mTestAckResponseBit(pHead)	((pHead)->finsPci.ICF & C_FINS_PCI_ICF_NO_ACK_RESPONSE)
#define mIsNeedResponse(pHead)	(__mTestAckResponseBit(pHead) == 0x00)

/*-----------------------------------------------------
 * 
 *-----------------------------------------------------*/
#define	cFINSCOMMAND_BACKUP			0x0001
#define cFINSRESPONSE_BACKUP		0x0002
#define	cSERIALCOMMAND_BACKUP		0x0004
#define	cSERIALRESPONSE_BACKUP		0x0008
#define	cNODEP_BACKUP				0x0010
#define cALL_FINS_BACKUP			cFINSCOMMAND_BACKUP | cFINSRESPONSE_BACKUP
#define cALL_SERIAL_BACKUP			cSERIALCOMMAND_BACKUP | cSERIALRESPONSE_BACKUP
#define cALL_BACKUP					cALL_FINS_BACKUP | cALL_SERIAL_BACKUP | cNODEP_BACKUP

/*----------------------------------------------------------------
 * イベント(状態遷移のトリガ)
 *----------------------------------------------------------------*/
enum{
	cEVENT_RECV_SIGNAL,						/* シグナルを受信				*/
	cEVENT_RECV_TIMEOUT,					/* タイムアウト					*/
	cEVENT_OWN_COMMAND,						/* 受信データが自宛てコマンド  	*/
	cEVENT_OWN_COMMAND_0501,				/* 0501コマンド					*/
	cEVENT_OWN_COMMAND_0801,				/* 0801コマンド					*/
	cEVENT_OWN_RESPONSE, 					/* 受信データが自宛てレスポンス	*/
	cEVENT_OWN_RESPONSE_SUCCESS,			/* 正常レスポンス				*/
	cEVENT_OWN_RESPONSE_ERROR,				/* エラーレスポンス				*/
	cEVENT_OTHER_COMMAND,					/* 受信データが他宛てコマンド	*/
	cEVENT_OTHER_RESPONSE					/* 受信データが他宛てレスポンス	*/
};

/*----------------------------------------------------------------
 * 汎用マクロ
 *----------------------------------------------------------------*/
/* 終了コード生成マクロ */
#define mMakeFinishCode(x, y)	((x) << 8 | (y))

/* DWORD値 → BYTE配列(4)への変換 */
#define mDwordToBytearray(x, y){  							\
	BYTE *pByteArray = (x);	  								\
	DWORD dwDword = (y);									\
	DWORD dwMask = 0xFF000000;								\
	int nBitShift = 24;										\
	int cnt;												\
	for(cnt = 0 ; nBitShift >= 0 ; ++cnt){					\
		pByteArray[cnt] = (BYTE)((dwDword & dwMask) >> nBitShift);	\
		nBitShift -= 8;										\
		dwMask >>= 8;										\
	}														\
}

/* BYTE配列(4) → DWORD値への変換 */
#define mBytearrayToDword(y, x){  							\
	BYTE *pByteArray = (x);	  								\
	DWORD *pDword = (y);									\
	int nBitShift = 24;										\
	int cnt;												\
	*pDword=0;												\
	for(cnt = 0 ; nBitShift >= 0 ; ++cnt){					\
		*pDword += (DWORD)(pByteArray[cnt]) << nBitShift;	\
		nBitShift -= 8;										\
	}														\
}

/* バイトスワップ */
#define SWAB(x, y, z){  	\
	char *Src = x;		   	\
	char *Des = y;		   	\
	int cnt = z / 2;		\
	char tmp;				\
	for( ; cnt--; ){		\
		tmp = *(Src+1);		\
		*(Des+1) = *Src;	\
		*Des = tmp;			\
		Src+=2; Des+=2;		\
	}						\
}

enum{
	cSEND_NONE,				/* 送信バッファになにもない */
	cSEND_DELIMITOR,
	cSEND_TERMINATOR,
	cSEND_ABORT,
	cRECV_NONE,
	cRECV_TERMINATOR,
};

/* コマンド用ヘッダ(QQ以外) */
typedef	struct	{
	BYTE	STCODE;		/* ＠			*/
	BYTE	UNIT[2];	/* 号機番号		*/
	BYTE	HEAD[2];	/* ヘッダコード	*/
} tMultiHead, *pMultiHead;

/* QQコマンド用ヘッダ */
typedef	struct	{
	BYTE	STCODE;		/* ＠			*/
	BYTE	UNIT[2];	/* 号機番号		*/
	BYTE	HEAD[2];	/* ヘッダコード	*/
	BYTE	SUBHEAD[2];	/* サブヘッダコード	*/
} tMultiQQHead, *pMultiQQHead;

/* MEMOBUSコマンド用ヘッダ	*/
typedef	struct {
	BYTE	SADDRESS;	/* スレーブアドレス		*/
	BYTE	FCODE;		/* ファンクションコード	*/
} tMblkHead, *pMblkHead;

/*-------------------------------------------------------------
 * swaycnvt.dat [1record]
 *-------------------------------------------------------------*/
/* FINS Parameter format */
typedef struct	{
	tFinsPduVarInfo	var;		/*var info*/
	tNumberOfFactor	factor;		/*num elements*/
} tFinsVariable, *pFinsVariable;

/*	Multi Parameter format		*/
typedef struct	{
	BYTE			readCmnd[4];	/* Multi READ command		*/
	BYTE			writeCmnd[4];	/* Multi WRITE command		*/
	tChannelOffset	offset;	/* area offset 				*/
	tChannelSize	size;	/* area size				*/
	BYTE			areaName[4];	/* area name */
} tMultiVariable, *pMultiVariable;

/*	Convert Data 	*/
typedef struct	{
	tFinsVariable	FinsVar;
	tMultiVariable	MultiVar;
} tFinsMultiVarConvertRec;

/*-------------------------------------------------------------
 * swaycnvt.dat [1section(PLC)]
 *-------------------------------------------------------------*/
#define	PLCTYPEMAXLEN		20
#define	CONVERTVARMAX		64
typedef struct	{
	tBigEndian					numRecs;					/* レコード数	*/
	BYTE						plcType[PLCTYPEMAXLEN];		/* PLC型式		*/
	tFinsMultiVarConvertRec		ConverInfo[CONVERTVARMAX];
} tFinsMultiVarConvertInfo, *pFinsMultiVarConvertInfo;

/*-------------------------------------------------------------
 * swaycnvt.dat
 *-------------------------------------------------------------*/
typedef struct	{
	WORD						numTables;		/* section数 */
	tFinsMultiVarConvertInfo	ConvertTable;
} tFinsMultiVarConvertTable, *pFinsMultiVarConvertTable;

/*-------------------------------------------------------------
 * QQコマンド用テーブル
 *-------------------------------------------------------------*/
typedef struct	{
	BYTE	operation[4];			/* Operation	*/
	BYTE	channel[4];				/* Channel		*/
	BYTE	operand[2];				/* Operand		*/
	BYTE	separate;				/* Separate		*/
} tQQTable, *pQQTable;

/*-------------------------------------------------------------
 * 0x0501 (SerialUnit宛用)
 *-------------------------------------------------------------*/
/*#define cMODELNAME				"01234567890123456789"*/
/*#define cMODELNAME				"MBLKUnit/NS-Series  "*/
#define cMODELNAME					"MultiUnit/NS-Series "
#define cVERSIONNAME				"V1.00               "

/*-------------------------------------------------------------
 * 0x0801 (SerialUnit宛用)
 *-------------------------------------------------------------*/
#define	FINS_ECHOBACK_MAX	( 2048 - sizeof( tFinsPduResponseCode ) )

/*-------------------------------------------------------------
 * FINSコマンド
 *-------------------------------------------------------------*/
#define	FINS0101	0x0101
#define	FINS0102	0x0102
#define FINS0104	0x0104
#define	FINS2301	0x2301
#define	FINS0501	0x0501
#define	FINS0110	0x0110
#define	FINS0111	0x0111
#define	FINS0401	0x0401
#define	FINS0402	0x0402
#define	FINS2804	0x2804	/* <MD> */

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
/* 一時待避バッファ操作関数 */
EXPORT	void	Multi_ClearConvertBuffer( int nArea );
EXPORT	void	Multi_SetFinsCommand( pFinsMsg pComFins );
EXPORT	void	Multi_SetFinsResponse( pFinsMsg pResFins );
EXPORT	void	Multi_SetSerialCommand( pMultiMsg pComMsg );
EXPORT	void	Multi_SetSerialResponse( pMultiMsg pResMsg );
/* 送信中フラグ操作関数 */
EXPORT	void	Multi_SetDuringSend( BOOL flag );
EXPORT	BOOL	Multi_GetDuringSend( void );
/* APP,RUT間送受信関数 */
EXPORT	DWORD	Multi_RecvCommandFromApp( void );
EXPORT	DWORD	Multi_RecvSerialData(void);
EXPORT	int		Multi_SendResponseToApp( void );
/* 自宛てコマンド/レスポンス関数 */
EXPORT	DWORD	Multi_FinsOwnCommand( pFinsMsg pComFins, pFinsMsg pResFins );
/* Fins受信関数 */
EXPORT	DWORD	Multi_FinsReceiver(pFinsMsg RecvFins, DWORD dwTimeOut);
/* レスポンスヘッダ生成関数 */
EXPORT	void	Multi_MakeResponseHeader( pFinsMsg pComFins, pFinsMsg pResFins, DWORD dwEndCode );
/* RUT-NSP間送受信データ書込関数 */
EXPORT	void	Multi_WriteRecvSerialData( BYTE *recvData, size_t size );
EXPORT	void	Multi_WriteSendSerialData( pMultiMsg pMsg );
/* RUT間のタイムアウト値(ms)の取得関数 */
EXPORT	DWORD	Multi_CheckRutTime( void );
EXPORT	void	Multi_StartRutTime( void );
/* RUTからのコマンドを自分宛か他人宛てを判定、処理する */
EXPORT	BOOL	Multi_RecvProcFromRut( pFinsMsg pRecvFins, DWORD dwRecvEvent, DWORD *dwRetEvent );

/* 自宛てコマンド/レスポンス関数 */
EXPORT	DWORD	Multi_InterfaceMethod( pFinsMsg pComFins, pFinsMsg pResFins );
EXPORT	DWORD	Multi_ControllerInfo( pFinsMsg pComFins, pFinsMsg pResFins );
EXPORT	DWORD	Multi_EchoBack( pFinsMsg pComFins, pFinsMsg pResFins );

#ifdef __FGW_DETAIL_MESSAGE__
EXPORT	void	Multi_dispBufDump( BYTE *buf,int len );
#endif

EXPORT	void	Multi_GetMySection( char* bySection );


#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MULTI_COMMON_H_ */

