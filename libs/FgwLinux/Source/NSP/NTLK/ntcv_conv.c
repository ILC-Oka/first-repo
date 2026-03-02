/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#include <stdio.h>
#ifndef NB_V1
#include <types.h>
#endif

#include <finspdu.h>
#include <FinsResp.h>

#include "NspCommon.h"
#include "NtlkCommon.h"
#include "nt_conv.h"
#ifdef NB_V1
#include "errmsg.h"
#endif

extern tNTLTypeCodeInfo gNTLTypeCodeArray[];	/* 機種コード変換テーブル */
extern INT gNTLQQEntryNum;
extern tFinsVariable gNTLQQEntryTable[];

/**************************************************************/
/*  Make NTLink command frame from FINS command frame     */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCV_FINStoSerial(pConvertBuffer pConvBuf)
{
	pFinsMsg pComFins;			/* Fins   command Massege */
	pHlkMsg pSendMsg;			/* NTLink Send  Massage */
	pNodeInfo nodep;			/* current Node information structure pointer */
	DWORD dwRet;

	pComFins = &(pConvBuf->finsCommand);
	pSendMsg = &(pConvBuf->serialCommand);
	nodep = pConvBuf->nodep;

	if (mTestProperty(pComFins->head.gwPci, C_PROPERTY_TO_OTHER_NET) == TRUE){
		return mMakeFinishCode(MRES_NO_DEF_ERR, SRES_NO_DEF_PORT);
	}
	DBG_LOGP(("Ntlk: NTCV_FINStoSerial pComFins->data[0][1] = 0x%04X\n", mMakeCommandCode(pComFins->data[0], pComFins->data[1])));
	switch (mMakeCommandCode(pComFins->data[0], pComFins->data[1])) {
	case 0x0101:
		dwRet = NTC_FINStoSerial0101(pComFins, pSendMsg, nodep);
		break;
	case 0x0102:
		dwRet = NTC_FINStoSerial0102(pComFins, pSendMsg, nodep);
		break;
	case 0x0104:
		dwRet = NTC_FINStoSerial0104(pComFins, pSendMsg, nodep);
		break;
	case 0x0110:
		dwRet = NTC_FINStoSerial0110(pComFins, pSendMsg);
		break;
	case 0x0111:
		dwRet = NTC_FINStoSerial0111(pComFins, pSendMsg, nodep);
		break;
	case 0x2301:
		dwRet = NTC_FINStoSerial2301(pComFins, pSendMsg, nodep);
		break;
	case 0x3225:
		dwRet = NTC_FINStoSerial3225(pComFins, pSendMsg);
		break;
#ifdef NB_V1	//暫定 cvにきまっていても0501コマンドが発行できるように
	case 0x0501:
		dwRet = NTC_FINStoSerial0501(pComFins, pSendMsg);
		break;
#endif
	default:
		dwRet = NTC_FINStoSerialOther(pComFins, pSendMsg);
		break;
	}
#ifdef DEBUG_PRINT
	printf
		("****************** FINS to NTLinkCV Start *************************\n");
	dispBufDump(pSendMsg->frame[0], pSendMsg->frameLen[0]);
	printf
		("****************** FINS to NTLinkCV End ***************************\n");
#endif
	return dwRet;
}

/************************************************************/
/*  Make FINS response frame from NTLink response frame   */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTCV_SerialtoFINS(pConvertBuffer pConvBuf)
{
	pFinsMsg pComFins;			/* Fins   command Massege */
	pFinsMsg pResFins;			/* Fins   command Massege */
	pHlkMsg pRecvMsg;			/* NTLink Recv  Massage */
	DWORD dwRet;

	pComFins = &(pConvBuf->finsCommand);
	pResFins = &(pConvBuf->finsResponse);
	pRecvMsg = &(pConvBuf->serialResponse);

	switch (mMakeCommandCode(pComFins->data[0], pComFins->data[1])) {
	case 0x0101:
		dwRet = NTC_SerialtoFINS0101(pResFins, pRecvMsg);
		break;
	case 0x0104:
		dwRet = NTC_SerialtoFINS0104(pComFins, pResFins, pRecvMsg);
		break;
	case 0x0110:
		dwRet = NTC_SerialtoFINS0110(pResFins, pRecvMsg);
		break;
	case 0x0111:
		dwRet = NTC_SerialtoFINS0111(pResFins, pRecvMsg);
		break;
	case 0x3225:
		dwRet = NTC_SerialtoFINS3225(pResFins, pRecvMsg);
		break;
	case 0x0102:
	case 0x2301:
		dwRet = NTC_SerialtoFINSXXXX(pComFins, pResFins, pRecvMsg);
		break;
	default:
		dwRet = NTC_SerialtoFINSOther(pComFins, pResFins, pRecvMsg);
		break;
	}
#ifdef DEBUG_PRINT
	printf
		("****************** NTLinkCV to FINS Start *************************\n");
	dispBufDump(pRecvMsg->frame[0], pRecvMsg->frameLen[0]);
	printf
		("****************** NTLinkCV to FINS End ***************************\n");
#endif
	return dwRet;
}
