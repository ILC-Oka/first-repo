/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#include <stdio.h>
#ifndef NB_V1
#include <types.h>
#endif
#include <string.h>
#ifdef NB_V1
#include <time.h>	/* clock_gettime(タイムアウト計測用) */
#endif

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>
#include <FinsResp.h>
#ifndef NB_V1
#include <FgwSerialUtil.h>
#include <RutMethodDefs.h>
#endif

#include "NtlkUnit.h"
#include "NspCommon.h"
#include "NtlkCommon.h"
#include "NtlkTrans.h"
#include "nt_conv.h"
#include "errmsg.h"
#ifdef NB_V1
#include "rut.h"
#endif

#ifdef __FGW_LOG_REPORT__
extern pUnitLocalInfo gUnitLocalInfo;
#endif

extern pUnitLocalInfo gUnitLocalInfo;	/* ユニット情報 */

/****************************************************/
/*  static variables                */
/****************************************************/
INT gNTLQQEntryNum = 0;
tFinsVariable gNTLQQEntryTable[127];

tNTLTypeCodeInfo gNTLTypeCodeArray[] = {
	{0x10, "C1000H                                  "},
	{0x11, "C2000H                                  "},
	{0x12, "C200H                                   "},
	{0x13, "CQM1                                    "},
	{0x14, "C200HS                                  "},
	{0x15, "C200HX/HE/HG                            "},
	{0x16, "CPM1                                    "},
	{0x17, "SRM1                                    "},
	{0x18, "CPM2                                    "},
	{0x19, "CQM1H                                   "},
	{0x20, "CV500                                   "},
	{0x21, "CV1000                                  "},
	{0x22, "CV2000                                  "},
	{0x30, "CS1                                     "},
	{0x40, "CVM1-CPU01                              "},
	{0x41, "CVM1-CPU11                              "},
	{0x42, "CVM1-CPU21                              "},
	{0xFF, "SYSMAC NTLink PLC-                      "}
};

#ifdef NB_V1	//変換テーブル（conbtbl.c FINS -> IOMAddress ConvertTable Type）は内部保持にするので不要な処理は削除
/******************************************************/
/*  Make IOMAddress from file             */
/******************************************************/
DWORD NTLK_ConvIomAddrFromFile(WORD rwType, pNodeInfo nodep,	/* current Node information structure pointer */
							   pFinsParameter pParam,	/* FINS parameter area definition data      */
							   /* (parameter type,start address,size)      */
							   BYTE * pIomAddr	/* IOM Address(high) Set pointer        */
	)
{
	pFinsNtlVarConvertInfo pInfo;
	pFinsNtlVarConvertRec pVarRec;
	WORD wCount;
	WORD wParamOffset;			/*     オフセット     */
	WORD wParamSize;			/*     サイズ       */
	WORD wFinsOffset;			/*     オフセット     */
	WORD wFinsSize;				/*     サイズ       */
	WORD wAddr;					/* アドレス格納領域(終了アドレス) */
	WORD wNumRecs;
	DWORD dIomAddr;
	BYTE FinsVarType;
	BOOL bStartAddress = FALSE;	/* 開始アドレス範囲外判定用フラグ */
	BOOL bTypeMatch = FALSE;	/* 変数種別判定用フラグ   */

	pInfo = nodep->pAreaInfo;
	if ((void *) pInfo == NULL) {
		return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);	/*0x1101 */
	}

	pVarRec = pInfo->ConverInfo;
#ifdef NB_V1	//変換テーブル（conbtbl.c FINS -> IOMAddress ConvertTable Type）は内部保持にするので不要な処理は削除
	wNumRecs     = pInfo->NumRecs;
	wParamOffset = GETCHANNEL(pParam->offset);
	wParamSize = GETCHANNEL(pParam->size);
	#define		mFINS_TYP		pVarRec->fins_typ
	#define		mFINS_OFS		pVarRec->fins_ofs
	#define		mFINS_SIZ		pVarRec->fins_siz	// this value is calculated in advance as the end offset (area_offset + area_size - 1)

	for (wCount = 0; wCount < wNumRecs; wCount++) {
		/* check address type */
		if (pParam->type == mFINS_TYP) {
			wFinsOffset = mFINS_OFS;
			wFinsSize   = mFINS_SIZ;
			bTypeMatch  = TRUE;

			DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile_V2 match! pParam->type=0x%02X wFinsOffset=%d wFinsSize=%d wParamOffset=%d\n", pParam->type, wFinsOffset, wFinsSize, wParamOffset));

			/* check start address */
			if ( (wFinsOffset <= wParamOffset) && (wParamOffset < wFinsSize) ) {
				bStartAddress = TRUE;
				break;
			}
		}
		pVarRec++;
	}
#else
	wNumRecs = MAKESHORT(pInfo->NumRecs.low, pInfo->NumRecs.high);
	wParamOffset = GETCHANNEL(pParam->offset);
	wParamSize = GETCHANNEL(pParam->size);
	for (wCount = 0; wCount < wNumRecs; wCount++) {
		/* 変数種別の確認 */
		if (pParam->type == pVarRec->finsVar.type) {
			bTypeMatch = TRUE;
			wFinsOffset = GETCHANNEL(pVarRec->finsVar.offset);
			wFinsSize = GETCHANNEL(pVarRec->size);
			/* 開始アドレスチェック */
			if ((wParamOffset >= wFinsOffset) &&
				(wParamOffset < (wFinsOffset + wFinsSize))) {
				bStartAddress = TRUE;
				break;
			}
		}
		pVarRec++;
	}
#endif
	if (bTypeMatch == FALSE) {	/* 変数種別なし */
		DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile_V2 1 bTypeMatch=%d\n", bTypeMatch));
		return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);	/* 0x1101 */
	}

	if (bStartAddress == FALSE) {	/* 開始アドレス範囲外 */
		DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile_V2 2 bStartAddress=%d\n", bStartAddress));
		return mMakeFinishCode(MRES_PARA_ERR, SRES_START_ADDR_ERR);	/* 0x1103 */
	}

	/* 終了アドレスチェック */
	wAddr = wParamOffset + wParamSize;
	if ((wAddr < wFinsOffset) || (wAddr > (wFinsOffset + wFinsSize))) {
		DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile_V2 wAddr=%d wFinsOffset=%d wFinsSize=%d\n", wAddr, wFinsOffset, wFinsSize));
		return mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR);	/* 0x1104 */
	}

#ifdef NB_V1	//変換テーブル（conbtbl.c FINS -> IOMAddress ConvertTable Type）は内部保持にするので不要な処理は削除
	FinsVarType = mFINS_TYP & 0xC0;
	DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile_V2 mFINS_TYP=0x%02X FinsVarType=0x%02X\n", mFINS_TYP, FinsVarType));
	dIomAddr = pVarRec->ntl_ofs;
#else
	FinsVarType = pInfo->ConverInfo[wCount].finsVar.type;
	mBytearrayToDword(&dIomAddr, pInfo->ConverInfo[wCount].ntlVar.offset);
#endif
	/* convert address  */
	switch (rwType) {
	case 0:					/* CH_READ    */
	case 1:					/* CH_WRITE   */
		/*V8*/
		if ( ( (FinsVarType & 0xC0) == FINS_VARTYPE_CH ) || ( (FinsVarType & 0xC0) == FINS_VARTYPE_CH_UPPER_EM ) ) {
			/* 変数種別がCH単位である */
			if (nodep->protocol == PROTOTYPE_NTLK_C_NUM) {
				/* Cシリーズの場合、FINSオフセットをバイトアドレス化(×２)する */
				dIomAddr = (wParamOffset - wFinsOffset) * 2 + dIomAddr;
			} else {
				dIomAddr = (wParamOffset - wFinsOffset) + dIomAddr;
			}
			mDwordToBytearray(pIomAddr, dIomAddr)
		} else {
			/* 変数種別がCH単位でない */
			DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile_V2 1 FinsVarType=%d\n", FinsVarType));
			return mMakeFinishCode(MRES_PARA_ERR, SRES_SZ_ERR);
		}
		break;
	case 2:					/* BIT_READ   */
	case 3:					/* BIT_WRITE  */
		/*V8*/
		if ( (FinsVarType & 0xC0) == FINS_VARTYPE_BIT || (FinsVarType & 0xC0) == FINS_VARTYPE_BIT_UPPER_EM ) {
			/* 変数種別がBIT単位である */
			if (nodep->protocol == PROTOTYPE_NTLK_C_NUM) {
				/* Cシリーズの場合、FINSオフセットをバイトアドレス化(×２)する */
				dIomAddr = (wParamOffset - wFinsOffset) * 2 + dIomAddr;
			} else {
				dIomAddr = (wParamOffset - wFinsOffset) + dIomAddr;
			}
			mDwordToBytearray(pIomAddr, dIomAddr)
		} else {
			/* 変数種別がBIT単位でない */
			DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile_V2 2 FinsVarType=%d\n", FinsVarType));
			return mMakeFinishCode(MRES_PARA_ERR, SRES_SZ_ERR);
		}
		break;
	default:
		DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile_V2 rwType=%d\n", rwType));
		return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
	}
	return 0;
}
#else

#ifdef NB_V1//NS-V3コードからNS-V2コードへの合わせこみ
DWORD NTLK_ConvIomAddrFromFile(
	WORD rwType, 			/* 0:CH_READ, 1:CH_WRITE, 2:BIT_READ, 3:BIT_WRITE */
	pNodeInfo nodep,
	pFinsParameter pParam,	/* FINS parameter area definition data (parameter type,start address,size)      */
	BYTE * pIomAddr			/* IOM Address(high) Set pointer        */
	)
{
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */
	pFinsNtlVarConvertInfo pInfo = nodep->pAreaInfo;	/* common among C/CV/CS */
#else
WORD NTLK_ConvIomAddrFromFile(
	WORD rwType, 			/* 0:CH_READ, 1:CH_WRITE, 2:BIT_READ, 3:BIT_WRITE */
	pFinsParameter pParam,	/* FINS parameter area definition data (parameter type,start address,size)      */
	BYTE * pIomAddr			/* IOM Address(high) Set pointer        */
	)
{
	pFinsNtlVarConvertInfo pInfo = sd->pAreaInfo;	/* common among C/CV/CS */
#endif
	pFinsNtlVarConvertRec pVarRec;
	WORD wCount;
	WORD wParamOffset;			/*     Offset   */
	WORD wParamSize;			/*     Size       */
	WORD wFinsOffset;			/*     Offset   */
	WORD wFinsSize;				/*     Offet + size    */
	WORD wAddr;					/* Address(End address) */
	WORD wNumRecs;
	DWORD dIomAddr;
	BYTE FinsVarType;
	BOOL bStartAddress = FALSE;	/* check flag for start address */
	BOOL bTypeMatch = FALSE;	/* flag for checking address type   */

	DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile 1 \n"));
	if ((void *)pInfo == NULL) {
#ifdef	DEBUG_PRINT_CONV_CS
		printf("pFinsNtlVarConvertInfo is NULL!->0x1101\n");
#endif
		DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile 2 pInfo=%p \n", pInfo));
		return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);	/*0x1101 */
	}

	wParamOffset = GETCHANNEL(pParam->offset);
	wParamSize   = GETCHANNEL(pParam->size);

	pVarRec = pInfo->ConverInfo;
#ifdef READ_CVTTBL_FROM_FILE	//NB_V1
	wNumRecs     = MAKESHORT(pInfo->NumRecs.low, pInfo->NumRecs.high);
	#define		mFINS_TYP		pVarRec->finsVar.type
	#define		mFINS_OFS		GETCHANNEL(pVarRec->finsVar.offset)
	#define		mFINS_SIZ		GETCHANNEL(pVarRec->size) + mFINS_OFS
#else
	wNumRecs     = pInfo->NumRecs;
	#define		mFINS_TYP		pVarRec->fins_typ
	#define		mFINS_OFS		pVarRec->fins_ofs
	#define		mFINS_SIZ		pVarRec->fins_siz	// this value is calculated in advance as the end offset (area_offset + area_size - 1)
#endif

	for (wCount = 0; wCount < wNumRecs; wCount++) {
		/* check address type */
		if (pParam->type == mFINS_TYP) {
			wFinsOffset = mFINS_OFS;
			wFinsSize   = mFINS_SIZ;
			bTypeMatch  = TRUE;

			DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile match! pParam->type=0x%02X \n", pParam->type));

			/* check start address */
			if ( (wFinsOffset <= wParamOffset) && (wParamOffset < wFinsSize) ) {
				bStartAddress = TRUE;
				break;
			}
		}
		pVarRec++;
	}

	if (! bTypeMatch) {	/* no address type */
#ifdef	DEBUG_PRINT_CONV_CS
		printf("bTypeMatch missed!(%02X)->0x1101\n", pParam->type );
#endif
		DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile bTypeMatch missed!(%02X)->0x1101 \n", pParam->type));
		return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);	/* 0x1101 */
	}

	if (! bStartAddress) {	/* start address is out of address range */
		DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile bStartAddress bStartAddress=%d \n", bStartAddress));
		return mMakeFinishCode(MRES_PARA_ERR, SRES_START_ADDR_ERR);	/* 0x1103 */
	}

	/* check end address */
	wAddr = wParamOffset + wParamSize;
	if ( (wAddr < wFinsOffset) || (wFinsSize < wAddr) ) {
		DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile wAddr=%d wFinsOffset=%d wFinsSize=%d\n", wAddr, wFinsOffset, wFinsSize));
		return mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR);	/* 0x1104 */
	}

	FinsVarType = mFINS_TYP & 0xC0;
	DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile mFINS_TYP=0x%02X FinsVarType=0x%02X\n", mFINS_TYP, FinsVarType));

#ifdef READ_CVTTBL_FROM_FILE	//NB_V1
	mBytearrayToDword(&dIomAddr, pVarRec->ntlVar.offset);
#else
	dIomAddr = pVarRec->ntl_ofs;
#endif

	/* convert address  */
	switch (rwType) {
	case 0:					/* CH_READ    */
	case 1:					/* CH_WRITE   */
		/*V8*/
		if ( (FinsVarType == FINS_VARTYPE_CH ) || (FinsVarType == FINS_VARTYPE_CH_UPPER_EM ) ) {
			/* Address type is channel type */
#ifdef NB_V1
			if (pConvBuf->nodep->protocol == PROTOTYPE_NTLK_C_NUM) {
#else
			if (sd->protocol == PROTOTYPE_NTLK_C_NUM) {
#endif
				/* For C-series, IOM address is the obtained value by doubling the FINS offset */
				dIomAddr = (wParamOffset - wFinsOffset) * 2 + dIomAddr;
			} else {
				dIomAddr = (wParamOffset - wFinsOffset) + dIomAddr;
			}
			mDwordToBytearray(pIomAddr, dIomAddr)
		} else {
			/* Address type is not in channel unit */
			DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile 1 FinsVarType=%d\n", FinsVarType));
			return mMakeFinishCode(MRES_PARA_ERR, SRES_SZ_ERR);	/* 0x1102 */
		}
		break;
	case 2:					/* BIT_READ   */
	case 3:					/* BIT_WRITE  */
		/*V8*/
		if ( (FinsVarType == FINS_VARTYPE_BIT) || (FinsVarType == FINS_VARTYPE_BIT_UPPER_EM ) ) {
			/* Address type is in bit unit */
#ifdef NB_V1
			if (pConvBuf->nodep->protocol == PROTOTYPE_NTLK_C_NUM) {
#else
			if (sd->protocol == PROTOTYPE_NTLK_C_NUM) {
#endif
				/* For C-series, IOM address is the obtained value by doubling the FINS offset */
				dIomAddr = (wParamOffset - wFinsOffset) * 2 + dIomAddr;
			} else {
				dIomAddr = (wParamOffset - wFinsOffset) + dIomAddr;
			}
			mDwordToBytearray(pIomAddr, dIomAddr)
		} else {
			/* Address type is not in bit unit */
			DBG_LOGP((" FinsVarType=%d\n", FinsVarType));
			return mMakeFinishCode(MRES_PARA_ERR, SRES_SZ_ERR);	/* 0x1102 */
		}
		break;
	default:
#ifdef	DEBUG_PRINT_CONV_CS
		printf("rwType missed!(%02X)->0x1101\n", rwType );
#endif
		DBG_LOGP(("Ntlk: NTLK_ConvIomAddrFromFile rwType=%d\n", rwType));
		return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);	/* 0x1101 */
	}
	return 0;
}


#endif

/*************************************************************
 *  NTlinkレスポンスフレームをチェックする。
 *------------------------------------------------------------
 *  戻り値 : 正常 : 0
 *           異常 : -1(コマンド内容が不正)
 *------------------------------------------------------------
 **************************************************************/
long NTLK_CheckResponse(pHlkMsg pSendMsg, pHlkMsg pRecvMsg	){
	DWORD		idx;		/* 受信フレーム数 */
	DWORD		dwRecvLen;
	WORD		CalcSum;
	BYTE		ComHead;
	BYTE		ResHead;

	DBG_LOGP(("Ntlk: NTLK_CheckResponse 1 \n"));
	/* コマンドとレスポンスが一致しているかどうかのチェック */
	idx = pSendMsg->frameIndex;
	ComHead = pSendMsg->frame[idx][0];
	ResHead = pRecvMsg->frame[idx][0];
	if (0 == (ResHead & 0x80)) {	/* レスポンスの最上位ビットが0 */
		if ((ComHead & 0x0F) != (ResHead & 0x0F)) {
			/* コマンドの下位 4bitと、レスポンスの下位4bitが等しくない */
			/* 送信したものと異なるレスポンスを受信した */
			DBG_LOGP(("Ntlk: NTLK_CheckResponse Cmd/Res mismatch ComHead=0x%02X ResHead=0x%02X\n", ComHead, ResHead));
			return -1L;
		}
	}

	/* SUMチェック */
	dwRecvLen = pRecvMsg->frameLen[idx] - 2;	/* 受信バイト数＝（全受信データ数－サム値(2byte)分） */
	CalcSum = NTLK_SumCalc( pRecvMsg->frame[idx], dwRecvLen);
	if ((HIBYTE(CalcSum) != pRecvMsg->frame[idx][dwRecvLen    ])
	 || (LOBYTE(CalcSum) !=	pRecvMsg->frame[idx][dwRecvLen + 1]) ) {
		DBGPRN_RUTC_S(("Ntlk: NTLK_CheckResponse Sum Error! CalcSum=%04X RecvSum=%02X%02X Len=%ld\n", 
			CalcSum, pRecvMsg->frame[idx][dwRecvLen], pRecvMsg->frame[idx][dwRecvLen + 1], dwRecvLen));
		return -2L;
	}
	return 0L;
}

/*************************************************************
 *  NTlinkコマンドフレームをチェックする。
 *------------------------------------------------------------
 *  戻り値 : 正常 : 0
 *       異常 : -1(コマンド内容が不正)
 *------------------------------------------------------------
 **************************************************************/
/* DTA */
long NTLK_CheckCommand(pHlkMsg pRecvMsg	/* COM receive data structure pointer */
	)
{
	DWORD dwRecvFrameCnt;		/* 受信フレーム数 */
	DWORD dwRecvFrameIndex;
	DWORD dwRecvLen;
	WORD CalcSum;

	/* 格納フレーム数の取得 */
	dwRecvFrameCnt = pRecvMsg->frameCount;

	for (dwRecvFrameIndex = 0; dwRecvFrameIndex < dwRecvFrameCnt;
		 dwRecvFrameIndex++) {

		/* 受信バイト数の取得（全受信データ数－サム値分(2byte)） */
		dwRecvLen = pRecvMsg->frameLen[dwRecvFrameIndex] - 2;

		/* SUMチェック */
		CalcSum =
			NTLK_SumCalc(pRecvMsg->frame[dwRecvFrameIndex], dwRecvLen);
		if ((HIBYTE(CalcSum) !=
			 pRecvMsg->frame[dwRecvFrameIndex][dwRecvLen])
			|| (LOBYTE(CalcSum) !=
				pRecvMsg->frame[dwRecvFrameIndex][dwRecvLen + 1])) {
			return -1L;
		}
	}
	return 0L;
}

/****************************************************************/
/*    Calculate Sum Check Data                */
/*                                */
/*  return :  Sum Data                      */
/****************************************************************/
WORD NTLK_SumCalc(BYTE * calcaddr,	/* start address of frame */
				  DWORD calcsize	/* datasize of frame    */
	)
{
	WORD sumdata = 0;			/* Sum data(result)     */
	DWORD count;				/* caluculation counter   */

	/* Sum Calc */
	for (count = 0; count < calcsize; count++) {
		sumdata += *calcaddr++;
	}
	return sumdata;
}

/***********************************************************************
 * RUTからFINSコマンド受信時のデータ格納
 *------------------------------------------------------------
 *  戻り値 : 受信予測データ数分受信済み(cRECV_TERMINATOR)
 *       : それ以外(0)
 ***********************************************************************/
DWORD NTLK_RecvSerialData(pConvertBuffer pConvBuf, DWORD dwTimeOut)
{
	pHlkMsg pRecvMsg;
	BYTE *sendData;
	DWORD dwIndex;
	DWORD dwMsgLen;
	DWORD bFrameLen;
	DWORD dwRet = cRECV_NONE;
	size_t size;

	pRecvMsg = &pConvBuf->serialResponse;

#ifdef NB_V1	//RUTがいない、内蔵rut.cで対応
	{
		int rspLenN = 0;
		long elapsed_ms;
		struct timespec ts_start, ts_now;

		/* dwTimeOut ms 経過するまで ~10ms 間隔でポーリング */
		clock_gettime(CLOCK_MONOTONIC, &ts_start);
		do {
			wait_msW();	/* ~10ms スリープ (gRUT.fdWait の select) */
			rspLenN = rut_rspLenN();
			if (rspLenN > 0) {
				break;
			}
			clock_gettime(CLOCK_MONOTONIC, &ts_now);
			elapsed_ms = (ts_now.tv_sec  - ts_start.tv_sec)  * 1000L
			           + (ts_now.tv_nsec - ts_start.tv_nsec) / 1000000L;
		} while (elapsed_ms < (long)dwTimeOut);

		if (rspLenN > 0) {
			pRecvMsg->msgLen = rspLenN;
			memcpy(pRecvMsg->msg, rut_rspN(), rspLenN);
		} else {
			DBGPRN_RUTC_S(("NTLK_RecvSerialData: Timeout (%lu ms).\n", (unsigned long)dwTimeOut));
			return cRECV_TIMEOUT;
		}
	}
#endif
	/* 受信データ格納位置の取得 */
	dwMsgLen = pRecvMsg->msgLen;

	if ((1 == dwMsgLen) || (2 == dwMsgLen)) {
		/* １バイト受信の場合   */
		if (pRecvMsg->msg[0] == 0xF1) {	/*	OSK-Shimoda 2008.3.27 */  
			dwRet = cRECV_PASS;
			/* メッセージエリアの初期化 */
			memset((BYTE *) pRecvMsg->msg, 0, pRecvMsg->msgLen);
			pRecvMsg->msgLen = 0;
		}else if(pRecvMsg->msg[0] == 0xFF){/* NSV850 レスポンス監視時間リセット(サーバおよびクライアントから発行)(0xFF)対応 */
			/* 0xFFの場合はdefaultのcRECV_NONEを返す */
			/* メッセージエリアの初期化 */
			memset((BYTE *) pRecvMsg->msg, 0, pRecvMsg->msgLen);
			pRecvMsg->msgLen = 0;
#ifdef NB_V1
		}else if(pRecvMsg->msg[0] == 0xEE){ /* rut.c set EE on error */
			/* エラー通知 */
			/* メッセージエリアの初期化 */
			DBGPRN_RUTC_S(("Ntlk: NTLK_RecvSerialData: Recv 0xEE (Error from rut.c). Returning cRECV_NONE.\n"));
			memset((BYTE *) pRecvMsg->msg, 0, pRecvMsg->msgLen);
			pRecvMsg->msgLen = 0;
#endif
		}else {
			GetSendSerialData(pConvBuf, &sendData, &size);
			if (*sendData == 0xCA) {
				/* 発行コマンドがプロコンバス切り替えコマンドの場合 */
				/* ACK受信かチェック(0x0*受信でACKとみなす) */
				if (!(pRecvMsg->msg[0] & 0xF0)) {
					dwIndex = pRecvMsg->frameCount;
					pRecvMsg->frame[dwIndex][0] = pRecvMsg->msg[0];
					pRecvMsg->frameLen[dwIndex] = 1;
					pRecvMsg->frameCount++;
					dwRet = cRECV_ACK;
					/* メッセージエリアの初期化 */
					memset((BYTE *) pRecvMsg->msg, 0, pRecvMsg->msgLen);
					pRecvMsg->msgLen = 0;
				}
			}
#ifdef NB_V1
			else {
				DBGPRN_RUTC_S(("Ntlk: NTLK_RecvSerialData: Short/Invalid packet. Len=%d Data=%02X\n", dwMsgLen, pRecvMsg->msg[0]));
			}
#endif
		}
	} else if (3 <= dwMsgLen) {
		/* ２バイト以上受信の場合   */
		/* 送信データを取得     */
		GetSendSerialData(pConvBuf, &sendData, &size);

		/* 受信予定バイト数の取得 */
		if ((pConvBuf->nodep->protocol != PROTOTYPE_NTLK_CS1_NUM)
			|| (*sendData == 0xC2)) {
			/* CS1フォーマット以外か送信したデータが"C2(機種読み出し)"コマンドの場合 */
			bFrameLen = (DWORD) pRecvMsg->msg[1];
			if (bFrameLen == 0) {
				bFrameLen = 256;
			}
			/* 受信予定バイト数 = フレームレングス+NTリンクヘッダ */
			bFrameLen += 2;
		} else {
			/* CS1フォーマットの場合(C2コマンドを除く) */
			/* 受信バイト数は1word            */
			bFrameLen =
				(DWORD) MAKESHORT(pRecvMsg->msg[1], pRecvMsg->msg[2]);
			/* 受信予定バイト数 = フレームレングス+NTリンクヘッダ */
			bFrameLen += 3;
		}

		DBG_LOGP(("Ntlk: NTLK_RecvSerialData 3 dwMsgLen=%d bFrameLen=%d\n", dwMsgLen, bFrameLen));
		if (dwMsgLen >= bFrameLen) {
			/* 全受信予定バイト数を受信完了した場合 */
			dwRet = cRECV_TERMINATOR;
			/* メッセージをframeに分割する    */
			dwIndex = pRecvMsg->frameCount;
			memcpy(pRecvMsg->frame[dwIndex], pRecvMsg->msg,
				   (int) bFrameLen);
			pRecvMsg->frameLen[dwIndex] = bFrameLen;
			pRecvMsg->frameCount++;
			/* メッセージエリアの初期化 */
			memset((BYTE *) pRecvMsg->msg, 0, pRecvMsg->msgLen);
			pRecvMsg->msgLen = 0;
		}
	} else {
		/* その他の場合は有効受信データなしで終了 */
	}
	// DBG_LOGP(("Ntlk: NTLK_RecvSerialData 2 done dwRet=%d\n", dwRet));
	return dwRet;
}

/*--------------------------------------------------------------------*/
/* RemoteUARTからの自号機あてトークン処理                             */
/*--------------------------------------------------------------------*/
/**
* 通常のトークン(D0～D7)と手上げトークン(B0～B7)を判定する。\n
* 通常トークンの場合は、NORMAL_TOKEN(1)を返す。\n
* 手上げトークンの場合は、TEAGE_TOKEN(2)を返す。\n
* 自号機あてでない場合は、ERROR_TOKEN(0)を返す。\n
* トークン判定後、トークンを含んだメッセージを破棄する。\n
*
* SerialDriverでは、自号機あてのトークンのみRemoteUARTにあげるので、
* NTLKが受信するトークンは、自号機トークンのみである。\n
* 備考：通常トークンE*も受信可能でありD*受信時と同じ動作となる。
* 備考：SerialDriverは、ゴミトークンをRUT宛にあげてしまう。
*
* @param pUnitSharedInfo sd  I:ユニット情報
* @param pHlkMsg pRecvMsg  I:受信メッセージ
* @return DWORD dwRet  次の状態
*/
/*--------------------------------------------------------------------*/
/*BOOL NTLK_RecvOwnTokenData(*//* DTA 手上げトークンを判定するためBOOL型からDWORDへ */
DWORD NTLK_RecvOwnTokenData(pUnitSharedInfo sd, pHlkMsg pRecvMsg	/* COM receive data structure pointer */
	)
{
	DWORD dwMsgLen;
	BYTE bRecvData;
	DWORD dwRet = ERROR_TOKEN;	/* DTA */
	/*  BOOL  bRet = FALSE; *//* DTA */

	dwMsgLen = pRecvMsg->msgLen;	/* 受信データ格納位置の取得 */
	if (dwMsgLen < 1) {			/* 異常系 */
		return dwRet;
	}

	if (dwMsgLen == 1) {
		bRecvData = (DWORD) pRecvMsg->msg[0];	/* トークン取り出し   */

		/* DTA 手上げトークンを識別 */
		if (bRecvData == 0xB0 + sd->NodeInfo[0].goki) {
			dwRet = TEAGE_TOKEN;	/* DTA */
		}
		/* αのNTリンク(1:N)でデバイスモニタが使用できない(APT40P-057) */
		/* CFコマンド送信後のトークンD8-DFに対応 2003.03.04 T.Ohtani */
		else if( ((bRecvData & 0xF0) == 0xD0) || ((bRecvData & 0xF0) == 0xE0) ) {
			if( (bRecvData & 0x07) == sd->NodeInfo[0].goki ) { /* トークンD8-DF に対応するため 0x07 でマスクする*/
				dwRet = NORMAL_TOKEN;
			}
		}
	}

	/* メッセージエリアの初期化 */
	memset((BYTE *) pRecvMsg->msg, 0, pRecvMsg->msgLen);
	pRecvMsg->msgLen = 0;
	return dwRet;
}


/****************************************************************************
 *  自宛て(0501:コントローラ情報の読出し)
 *------------------------------------------------------------
 *  戻り値 : 処理完了イベント(cEVENT_OWN_COMMAND_0501固定)
 ****************************************************************************/
DWORD ControllerInfo(pFinsMsg pComFins, pFinsMsg pResFins)
{
	DWORD dwDataSize = (DWORD) pComFins->dataSize;	/* コマンド長 */
	pFinsPduControllerInfoResponse response =
		(pFinsPduControllerInfoResponse) pResFins->data;
	/* コントローラ情報読出しレスポンスバッファ */
	pFinsPduControllerInfoCommand command =
		(pFinsPduControllerInfoCommand) pComFins->data;
	/* コントローラ情報読出しコマンドバッファ */

	/* コマンド長の確認 */
	if (dwDataSize != sizeof(tFinsPduCommandCode)) {	/* 2Byte以外 */
		pResFins->dataSize = FgwMsgManip_makeResponse(pComFins->data, pResFins->data, MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
		return cEVENT_OWN_COMMAND_0501;
	}

	/* MRC, SRCの格納 */
	response->responseCode.command.MRC = command->commandCode.MRC;
	response->responseCode.command.SRC = command->commandCode.SRC;

	/* 終了コードの格納 */
	response->responseCode.MRES = MRES_OK;
	response->responseCode.SRES = SRES_OK;

	/* 型式、バージョンのコピー */
	memcpy(response->machineInfo.szMachineType, cMODELNAME,
		   sizeof(response->machineInfo.szMachineType));
	memcpy(response->machineInfo.szMachineVersion, cVERSIONNAME,
		   sizeof(response->machineInfo.szMachineVersion));

	/* データ長の格納 */
	pResFins->dataSize = sizeof(tFinsPduControllerInfoResponse);

	return cEVENT_OWN_COMMAND_0501;	/* ControllerInfo処理完了 */

}

/****************************************************************************
 *  自宛て(0801:エコーバックテスト)
 *------------------------------------------------------------
 *  戻り値 : 処理完了イベント(cEVENT_OWN_COMMAND_0801固定)
 ****************************************************************************/
DWORD EchoBack(pFinsMsg pComFins, pFinsMsg pResFins)
{
	tFinsPduEchoBackCommand command;	/* エコーバックテストコマンドバッファ */
	tFinsPduEchoBackResponse response;	/* エコーバックテストレスポンスバッファ */
	DWORD dwDataSize = (DWORD) pComFins->dataSize;	/* コマンド長 */
	BYTE data[FINS_ECHOBACK_MAX];	/* エコーバックテストデータ */
	int nTestDataSize;			/* テストデータ長 */

	/* コマンド長の確認 */
	if (dwDataSize > FINS_ECHOBACK_MAX) {	/* 2044Byte越える */
		pResFins->dataSize = FgwMsgManip_makeResponse(pComFins->data, pResFins->data, MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 1001 */
		return cEVENT_OWN_COMMAND_0801;
	}
	if (dwDataSize <= sizeof(tFinsPduCommandCode)) {	/* 2Byte未満 */
		pResFins->dataSize = FgwMsgManip_makeResponse(pComFins->data, pResFins->data, MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 1002 */
		return cEVENT_OWN_COMMAND_0801;
	}

	/* FINSコマンドのデータ保持 */
	memcpy(&command, pComFins->data, sizeof(tFinsPduCommandCode));	/* MRC, SRC */
	nTestDataSize = dwDataSize - sizeof(tFinsPduCommandCode);
	memcpy(data, &pComFins->data[2], nTestDataSize);	/* エコーバックデータ */

	/* MRC, SRCの格納 */
	response.responseCode.command.MRC = command.commandCode.MRC;
	response.responseCode.command.SRC = command.commandCode.SRC;

	/* 終了コードの格納 */
	response.responseCode.MRES = MRES_OK;
	response.responseCode.SRES = SRES_OK;

	/* データ長の格納 */
	pResFins->dataSize = nTestDataSize + sizeof(tFinsPduResponseCode);

	/* FINSレスポンスの格納 */
	memcpy(pResFins->data, &response, pResFins->dataSize);
	memcpy(&pResFins->data[4], data, nTestDataSize);

	return cEVENT_OWN_COMMAND_0801;	/* EchoBack処理完了 */

}

/****************************************************************************
 *  自宛て(3225:固有インタフェースのメソッド実行)
 *------------------------------------------------------------
 *  戻り値 : 処理完了イベント
 *       : ■AppNotifyの通知コード
 *       :   再接続通知(cRUT_APPNOTIFY_CONNECTED)
 *       :   切断通知  (cRUT_APPNOTIFY_DISCONNECTED)
 *       :   ラインステータス変更通知(cRUT_APPNOTIFY_LINESTAT) (※)ありえない
 *       : ■その他のDispID
 *       :   Write要求(cRUT_WRITE)
 ****************************************************************************/
/* DTA */
DWORD InterfaceMethod(pFinsMsg pComFins, pConvertBuffer pConvBuf, pFinsMsg pResFins)
{
#ifdef NB_V1	//内蔵RUT(rut_thread1N())で処理するため実装不要
	DWORD dwEvent = 0;			/* 発生イベント   */
#else
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	tFinsPduExecuteMethodCommand *pCmdBuf;
	pRutAppNotifyParameter pNotifyParam;
	DWORD dwDispId;
	WORD wNotifyCode = 0;		/* 通知コード番号 */
	DWORD dwEvent = 0;			/* 発生イベント   */
	DWORD length;
	BOOL bRet = FALSE;			/* DTA 手上げトークン受信を判別 */
	DWORD dwRet = ERROR_TOKEN;	/* DTA 手上げトークン受信を判別 */
	static int passCnt = 0;

	pCmdBuf = (tFinsPduExecuteMethodCommand *) (pComFins->data);


	/* UUID確認 */
	if (memcmp(pCmdBuf->uuid, gUUID, cUUID_SIZE) == 0) {
		mBytearrayToDword(&dwDispId, (BYTE *) & pCmdBuf->dispId);

		/* DispID確認 */
		switch (dwDispId) {
		case cRUT_DISPID_WRITE:	/* Write */
			length = pComFins->dataSize - cUUID_SIZE - sizeof(DWORD) - 2;
			if (GetDuringSend() == TRUE) {
				/* コマンド／レスポンス／パスの受信 */
				WriteRecvSerialData(pConvBuf, pCmdBuf->args, length);
			} else {
				/* ＮＴリンク１：Ｎのトークン受信 */
				if (sd->NodeInfo[0].connectionType ==
					CONNECTION_TYPE_N_NUM) {
					/* トークン判定は先頭１バイトのみで判定するので、 */
					/* 最後に受信した１バイトだけ読出した状態にする。 */
					pConvBuf->serialResponse.msg[0] =
						pCmdBuf->args[length - 1];
					pConvBuf->serialResponse.msgLen = 1;
					dwRet = NTLK_RecvOwnTokenData(sd, &pConvBuf->serialResponse);	/* DTA 手上げトークン受信を判別 */
					if (dwRet == TEAGE_TOKEN) {	/* DTA 手上げトークン受信を判別 */
						bRet = TRUE;
					}
					if (dwRet == NORMAL_TOKEN) {
#if 0 /* 20030421 passPass=0でかならずパスを送信するよう変更。if側がv3オリジナル */
						if (++passCnt > sd->passPass)
#else							
						if (++passCnt >= sd->passPass)
#endif
						{
							passCnt = 0;

							SendCommandToRut(FALSE, cRUT_DISPID_SENDPASS, NULL, 0);	/* パスの送信 */
#ifdef __FGW_LOG_REPORT__
							FgwLog_report(gUnitLocalInfo->hLog, LOG_INFO,
										  InfoSendSerial, gLogForms, NULL,
										  0,
										  gUnitLocalInfo->cUnitProcName);
#endif
						}
					}
				}
			}
			if (bRet == TRUE) {	/* DTA 手上げトークンの場合 */
				dwEvent = cEVENT_OWN_COMMAND_3225_TEAGE;
			} else {
				dwEvent = cEVENT_OWN_COMMAND_3225_WRITE;
			}
			break;

		case cRUT_DISPID_APPNOTIFY:	/* App Notify */

#ifdef __FGW_LOG_REPORT__
			FgwLog_report(gUnitLocalInfo->hLog, LOG_INFO, InfoAppNotify,
						  gLogForms, NULL, 0,
						  gUnitLocalInfo->cUnitProcName);
#endif
			pNotifyParam = (pRutAppNotifyParameter) pCmdBuf->args;
			wNotifyCode = GETCHANNEL(pNotifyParam->param1);
			switch (wNotifyCode) {
			case cRUT_NOTIFY_CONNECTED:	/* 0x0001 */
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(gUnitLocalInfo->hLog, LOG_INFO,
							  InfoAppNotifyConnected, gLogForms, NULL, 0,
							  gUnitLocalInfo->cUnitProcName);
#endif
				dwEvent = cEVENT_OWN_COMMAND_3225_CONNECTED;
				break;
			case cRUT_NOTIFY_DISCONNECTED:	/* 0x0002 */
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(gUnitLocalInfo->hLog, LOG_INFO,
							  InfoAppNotifyDisconnected, gLogForms, NULL,
							  0, gUnitLocalInfo->cUnitProcName);
#endif
				dwEvent = cEVENT_OWN_COMMAND_3225_DISCONNECTED;
				break;
			case cRUT_NOTIFY_LINESTAT:	/* 0x0003 */
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(gUnitLocalInfo->hLog, LOG_INFO,
							  InfoAppNotifyLinestat, gLogForms, NULL, 0,
							  gUnitLocalInfo->cUnitProcName,
							  GETCHANNEL(pNotifyParam->param2));
#endif
				dwEvent = cEVENT_OWN_COMMAND_3225_LINESTAT;
				break;
			case cRUT_NOTIFY_NTLKERROR:	/* 0x0005 */
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(gUnitLocalInfo->hLog, LOG_INFO,
							  InfoAppNotifyNTLKError, gLogForms, NULL, 0,
							  gUnitLocalInfo->cUnitProcName,
							  GETCHANNEL(pNotifyParam->param2));
#endif
				dwEvent = cEVENT_OWN_COMMAND_3225_ERRORINFO;
				break;
			default:
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(gUnitLocalInfo->hLog, LOG_WARNING,
							  WarnAppNotifyCode, gLogForms, NULL, 0,
							  gUnitLocalInfo->cUnitProcName,
							  (int) wNotifyCode);
#endif
				break;
			}
			break;
		default:
#ifdef __FGW_LOG_REPORT__
			FgwLog_report(gUnitLocalInfo->hLog, LOG_WARNING, WarnDispID,
						  gLogForms, NULL, 0,
						  gUnitLocalInfo->cUnitProcName, (int) dwDispId);
#endif
			break;
		}
	}
	else if (memcmp(pCmdBuf->uuid, gNtlkUUID, cUUID_SIZE) == 0) {
		mBytearrayToDword(&dwDispId, (BYTE *) & pCmdBuf->dispId);

		/* DispID確認 */
		switch (dwDispId) {
		case cRUT_DISPID_SETNTLKSTAT:	/* 0x0011 */
#ifdef __FGW_LOG_REPORT__
			FgwLog_report(gUnitLocalInfo->hLog, LOG_INFO,
						  InfoAppNotifyConnected, gLogForms, NULL, 0,
						  gUnitLocalInfo->cUnitProcName);
#endif
			dwEvent = TimeOutChage(pComFins, pResFins);
			break;
		default:
#ifdef __FGW_LOG_REPORT__
			FgwLog_report(gUnitLocalInfo->hLog, LOG_WARNING, WarnDispID,
						  gLogForms, NULL, 0,
						  gUnitLocalInfo->cUnitProcName, (int) dwDispId);
#endif
			break;
		}
	}
#endif
	return dwEvent;
}

DWORD TimeOutChage(pFinsMsg pComFins, pFinsMsg pResFins)
{
	BOOL bRet = TRUE;
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	tFinsPduExecuteMethodCommand* pCmdBuf =
					(tFinsPduExecuteMethodCommand*)(pComFins->data);
	pFinsPduModeChangeResponse response =
		(pFinsPduModeChangeResponse)(pResFins->data);
	pFinsPduControllerInfoCommand command =
		(pFinsPduControllerInfoCommand) pComFins->data;
	DWORD dwTimeOut;
	
	mBytearrayToDword(&dwTimeOut, (BYTE*)&pCmdBuf->args);
	bRet = SetExTimeOut(sd->bSendUnitNo, dwTimeOut);

	/* MRC, SRCの格納 */
	response->responseCode.command.MRC = command->commandCode.MRC;
	response->responseCode.command.SRC = command->commandCode.SRC;

	/* 終了コードの格納 */
	if (bRet == TRUE) {
		response->responseCode.MRES = MRES_OK;
		response->responseCode.SRES = SRES_OK;
	}
	else {
		response->responseCode.MRES = MRES_OK;	/* 後で何かに変える */
		response->responseCode.SRES = SRES_OK;
	}

	/* データ長の格納 */
	pResFins->dataSize = sizeof(pFinsPduModeChangeResponse);

	return cEVENT_OWN_COMMAND_3225_CHANGE_TIMEOUT;
}
