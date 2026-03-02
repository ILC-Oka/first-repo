/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#ifndef _NTLK_COMMON_H_
#define _NTLK_COMMON_H_

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>

#ifdef __cplusplus
extern "C" {
#endif							/* __cplusplus */

#define cFINSCOMMAND_BACKUP   0x0001
#define cFINSRESPONSE_BACKUP  0x0002
#define cSERIALCOMMAND_BACKUP 0x0004
#define cSERIALRESPONSE_BACKUP  0x0008
#define cNODEP_BACKUP     0x0010
#define cALL_FINS_BACKUP    cFINSCOMMAND_BACKUP | cFINSRESPONSE_BACKUP
#define cALL_SERIAL_BACKUP    cSERIALCOMMAND_BACKUP | cSERIALRESPONSE_BACKUP
#define cALL_BACKUP       cALL_FINS_BACKUP | cALL_SERIAL_BACKUP | cNODEP_BACKUP

/*----------------------------------------------------------------
 *
 *----------------------------------------------------------------*/
	enum {
		cSEND_NONE,				/* 送信バッファになにもない */
		cRECV_TERMINATOR,
		cRECV_NONE,
		cRECV_PASS,
		cRECV_TIMERRESET,
		cRECV_ACK,
		cRECV_TIMEOUT		/* タイムアウト（指定時間内にデータ来ず） */
	};
/*--------------------------------------------------------------------*/
/* 
* トークン判定用 
* NTLK_RecvOwnTokenData内で使用                             
*/
/*--------------------------------------------------------------------*/
	enum {						/* DTA */
			ERROR_TOKEN,		/* DTA */
		NORMAL_TOKEN,			/* DTA */
		TEAGE_TOKEN				/* DTA */
	};
/*-------------------------------------------------------------
 * FINS Parameter format
 *-------------------------------------------------------------*/
	typedef struct {
		BYTE type;				/* area kind    */
		tChannelOffset offset;	/* area offset  */
		BYTE bit;				/* BIT position   */
		tChannelSize size;		/* area size    */
	} tFinsParameter, *pFinsParameter;

/* FINS Parameter format */
	typedef struct {
		BYTE type;				/* area kind    */
		tChannelOffset offset;	/* area offset    */
		BYTE bit;				/* BIT position   */
	} tFinsVariable, *pFinsVariable;

/*-------------------------------------------------------------
 * FINS -> IOMAddress ConvertTable Type
 *-------------------------------------------------------------*/

#ifdef READ_CVTTBL_FROM_FILE	//NB_V1

	typedef struct {
		BYTE offset[4];			/* area offset    */
	} tNtlVariable, *pNtlVariable;

	typedef struct {
		tFinsVariable finsVar;
		tChannelSize size;
		tNtlVariable ntlVar;
	} tFinsNtlVarConvertRec, *pFinsNtlVarConvertRec;

#define PLCTYPEMAXLEN   20
#define CONVERTVARMAX   160
	typedef struct {
		tBigEndian NumRecs;
		BYTE plcType[PLCTYPEMAXLEN];
		tFinsNtlVarConvertRec ConverInfo[CONVERTVARMAX];
	} tFinsNtlVarConvertInfo, *pFinsNtlVarConvertInfo;

	typedef struct {
		WORD numTables;
		tFinsNtlVarConvertInfo ConvertTable;
	} tFinsNtlVarConvertTable, *pFinsNtlVarConvertTable;
#else

#define PLCTYPEMAXLEN   20
#define CONVERTVARMAX   160

	typedef struct {
		BYTE					fins_typ;			/* area kind    */
		WORD					fins_ofs;			/* area offset  */
		WORD					fins_siz;			/* area size    */
		DWORD					ntl_ofs;			/* area offset    */
	} tFinsNtlVarConvertRec, *pFinsNtlVarConvertRec;

	typedef struct {
		WORD					NumRecs;
		char					code;
		char					plcType[PLCTYPEMAXLEN];
		tFinsNtlVarConvertRec	ConverInfo[92];
	} tFinsNtlVarConvertInfoCS1;

	typedef struct {
		WORD					NumRecs;
		char					code;
		char					plcType[PLCTYPEMAXLEN];
		tFinsNtlVarConvertRec	ConverInfo[CONVERTVARMAX];
	} tFinsNtlVarConvertInfo, *pFinsNtlVarConvertInfo;

	typedef struct {
		WORD					numTables;
		tFinsNtlVarConvertInfo	ConvertTable[13];
	} tFinsNtlVarConvertTable, *pFinsNtlVarConvertTable;
#endif

/*-------------------------------------------------------------
 *
 *-------------------------------------------------------------*/
	typedef struct {
		BYTE M_Code;
		BYTE M_Info[40];
	} tNTLTypeCodeInfo, *pNTLTypeCodeInfo;

/*-------------------------------------------------------------
 * 0x0501 (SerialUnit宛用)
 *-------------------------------------------------------------*/
/* #define cMODELNAME       "01234567890123456789" */
#define cMODELNAME          "NTLinkUnit/NS-Series"
#define cVERSIONNAME        "V2.00               "

/*-------------------------------------------------------------
 * 0x0801 (SerialUnit宛用)
 *-------------------------------------------------------------*/
#define FINS_ECHOBACK_MAX ( 2048 - sizeof( tFinsPduResponseCode ) )

/*-------------------------------------------------------------
 * SPMAタイムアウト対応
 *-------------------------------------------------------------*/
#define	SPMA_TRANSFER_IS_DISABLED		(0)			/* 通常NTLK通信中 */
#define	SPMA_TRANSFER_IS_ENABLED		(1)			/* SPMA通信中 */
#define	SPMA_TRANSFER_TIMEOUT			(29900)		/* 30秒(29900ms) */

#ifndef NB_V1
/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
	EXPORT DWORD NTLK_ConvIomAddrFromFile(WORD rwType, pNodeInfo nodep,	/* current Node information structure pointer */
										  pFinsParameter pParam,	/* FINS parameter area definition data      */
										  /* (parameter type,start address,size)      */
										  BYTE * pIomAddr	/* IOM Address Set pointer            */
		);
	EXPORT long NTLK_CheckResponse(pHlkMsg pSendMsg, pHlkMsg pRecvMsg);
	EXPORT long NTLK_CheckCommand(pHlkMsg pRecvMsg);	/* DTA */
	EXPORT WORD NTLK_SumCalc(BYTE * calcaddr, DWORD calcsize);
	EXPORT DWORD NTLK_RecvSerialData(pConvertBuffer pConvBuf, DWORD dwTimeOut);
	EXPORT DWORD NTLK_RecvOwnTokenData(pUnitSharedInfo sd, pHlkMsg pRecvMsg);	/* DTA */
	/*EXPORT BOOL  NTLK_RecvOwnTokenData( pUnitSharedInfo sd, pHlkMsg pRecvMsg );*//* DTA */
	EXPORT DWORD InterfaceMethod(pFinsMsg pComFins, pConvertBuffer pConvBuf, pFinsMsg pResFins);
	EXPORT DWORD ControllerInfo(pFinsMsg pComFins, pFinsMsg pResFins);
	EXPORT DWORD EchoBack(pFinsMsg pComFins, pFinsMsg pResFins);
	EXPORT DWORD TimeOutChage(pFinsMsg pComFins, pFinsMsg pResFins);

	EXPORT void	setSpmaTransferFlag(int flagValue);
	EXPORT int	getSpmaTransferFlag();
#else
	EXPORT DWORD NTLK_ConvIomAddrFromFile(WORD rwType, pNodeInfo nodep,	/* current Node information structure pointer */
										  pFinsParameter pParam,	/* FINS parameter area definition data      */
										  /* (parameter type,start address,size)      */
										  BYTE * pIomAddr	/* IOM Address Set pointer            */
		);
	EXPORT WORD NTLK_SumCalc(BYTE * calcaddr, DWORD calcsize);
#endif

#ifdef __cplusplus
};
#endif							/* __cplusplus */

#endif							/* _NTLK_COMMON_H_ */
