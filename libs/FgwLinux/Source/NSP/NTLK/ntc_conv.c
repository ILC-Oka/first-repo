/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#include <stdio.h>
#ifndef NB_V1
#include <types.h>
#endif
#include <string.h>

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

BYTE gNtlkUUID[cUUID_SIZE] =
	{ 0x24, 0x27, 0x86, 0x40, 0x9b, 0x1a, 0x11, 0xD3, 0x83, 0x1f, 0x00,
0x00, 0xf4, 0x90, 0x31, 0x26 };

/**************************************************************/
/*  Make NTLink command frame from FINS command frame     */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerial(pConvertBuffer pConvBuf)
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
	DBG_LOGP(("Ntlk: NTC_FINStoSerial pComFins->data[0][1] = 0x%04X\n", mMakeCommandCode(pComFins->data[0], pComFins->data[1])));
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
	case 0x0501:
		dwRet = NTC_FINStoSerial0501(pComFins, pSendMsg);
		break;
	case 0x2301:
		dwRet = NTC_FINStoSerial2301(pComFins, pSendMsg, nodep);
		break;
	case 0x3225:
		dwRet = NTC_FINStoSerial3225(pComFins, pSendMsg);
		break;
	default:
		dwRet = mMakeFinishCode(MRES_NO_DEF_ERR, SRES_NO_DEF_COM);
		break;
	}
#ifdef DEBUG_PRINT
	printf
		("****************** FINS to NTLink Start *************************\n");
	dispBufDump(pSendMsg->frame[0], pSendMsg->frameLen[0]);
	printf
		("****************** FINS to NTLink End ***************************\n");
#endif
	return dwRet;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0101          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerial0101(pFinsMsg pComFins,	/* Fins   command Massege */
						   pHlkMsg pSendMsg,	/* NTLink Send  Massage */
						   pNodeInfo nodep	/* current Node information structure pointer */
	)
{
	pFinsPduReadCommand pFins_Frame = (pFinsPduReadCommand) pComFins->data;
	pNTLinkFrameC3 pNTL_Frame = (pNTLinkFrameC3) pSendMsg->msg;
	tFinsParameter FinsParam;
	DWORD dwRet;
	DWORD dataSize = pComFins->dataSize;
	DWORD dwntlLen;
	INT Ch_num;
	BYTE IomSet[4];
	WORD Sum;

	if (dataSize < CMDLEN0101) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}
	if (dataSize > CMDLEN0101) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}

	pNTL_Frame->Head = 0xC3;
	dwntlLen = 5;
	pNTL_Frame->Lengs = (BYTE) dwntlLen;

	Ch_num = (GETCHANNEL(pFins_Frame->factor)) * 2;

	if (254 < Ch_num) {
		return mMakeFinishCode(MRES_PARA_ERR, SRES_RES_LEN_OVER);	/* 0x110B */
	}

  /****************************************************/
	/*  Convert Address from FinsVariable to IomAddress */
  /****************************************************/
	/*  Make Finsparameter        */
	FinsParam.type = pFins_Frame->var.type;
	FinsParam.offset = pFins_Frame->var.offset;
	FinsParam.bit = pFins_Frame->var.relay;
	FinsParam.size = pFins_Frame->factor;

	/*  Convert to IomAddress     */
	dwRet = NTLK_ConvIomAddrFromFile(0,	/* R/W flag == Channel READ       */
									 nodep,	/* Node information structure pointer */
									 &FinsParam,	/* FinsParameter            */
									 IomSet	/* Iom Address Set Area pointer     */
		);
	if (dwRet) {
		return dwRet;
	}
	/*  IomAddress Set          */
	pNTL_Frame->IomAddr[0] = IomSet[2];	/*IomSet LowWord Set      */
	pNTL_Frame->IomAddr[1] = IomSet[3];
	pNTL_Frame->ReadNum = (BYTE) Ch_num;

  /************************************/
	/*  Calculate Sum         */
  /************************************/
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, dwntlLen);
	pNTL_Frame->Sum[0] = HIBYTE(Sum);
	pNTL_Frame->Sum[1] = LOBYTE(Sum);
	pSendMsg->msgLen = dwntlLen + 2;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0102          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerial0102(pFinsMsg pComFins,	/* Fins   command Massege */
						   pHlkMsg pSendMsg,	/* NTLink Send  Massage */
						   pNodeInfo nodep	/* current Node information structure pointer */
	)
{
	pFinsPduWriteCommand pFins_Frame = (pFinsPduWriteCommand) pComFins->data;	/* FINS command buffer pointer */
	pNTLinkFrameC5 pNTL_Frame = (pNTLinkFrameC5) pSendMsg->msg;

	INT i;
	tFinsParameter FinsParam;
	DWORD dwRet;
	DWORD dataSize = pComFins->dataSize;
	DWORD dwntlLen;
	INT Ch_num;
	BYTE IomSet[4];
	WORD Sum;
	BYTE *pDist;
	BYTE *pSrce;

	if (dataSize < CMDLEN0102) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}

	Ch_num = GETCHANNEL(pFins_Frame->factor);
	if (126 < Ch_num) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}
	if ((dataSize - 8) != (Ch_num * 2)) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_CNT_NO_MATCH);	/* 0x1003 */
	}

	pNTL_Frame->Head = 0xC5;
	dwntlLen = Ch_num * 2 + 4;
	pNTL_Frame->Lengs = (BYTE) dwntlLen;

  /****************************************************/
	/*  Convert Address from FinsVariable to IomAddress */
  /****************************************************/

	/*  Make Finsparameter        */
	FinsParam.type = pFins_Frame->var.type;
	FinsParam.offset = pFins_Frame->var.offset;
	FinsParam.bit = pFins_Frame->var.relay;
	FinsParam.size = pFins_Frame->factor;

	/*  Convert to IomAddress     */
	dwRet = NTLK_ConvIomAddrFromFile(1,	/* R/W flag == Channel Write      */
									 nodep,	/* Node information structure pointer */
									 &FinsParam,	/* FinsParameter            */
									 IomSet	/* Iom Address Set Area pointer     */
		);
	if (dwRet) {
		return dwRet;
	}
	/*  IomAddress Set          */
	pNTL_Frame->IomAddr[0] = IomSet[2];	/* IomSet LowWord Set       */
	pNTL_Frame->IomAddr[1] = IomSet[3];

  /************************************/
	/*  Write Data Set          */
  /************************************/
	pDist = pNTL_Frame->Data;
	pSrce = (BYTE *) pFins_Frame->data;

	for (i = 0; i < Ch_num; i++) {
		*pDist++ = *pSrce++;
		*pDist++ = *pSrce++;
	}

  /************************************/
	/*  Calculate Sum         */
  /************************************/
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, dwntlLen);
	*pDist++ = HIBYTE(Sum);
	*pDist = LOBYTE(Sum);

	pSendMsg->msgLen = dwntlLen + 2;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0104          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerial0104(pFinsMsg pComFins,	/* Fins   command Massege */
						   pHlkMsg pSendMsg,	/* NTLink Send  Massage */
						   pNodeInfo nodep	/* current Node information structure pointer */
	)
{
	DWORD dwRet = 0;
	tFinsMsg finsDummyMsg;

	memcpy(&finsDummyMsg.head, &pComFins->head, sizeof(FINSHEAD));
	memcpy(&finsDummyMsg.data, &pComFins->data, pComFins->dataSize);
	finsDummyMsg.data[0] = 0x01;
	finsDummyMsg.data[1] = 0x11;
	finsDummyMsg.dataSize = pComFins->dataSize;

	dwRet = NTC_FINStoSerial0111(&finsDummyMsg, pSendMsg, nodep);
	if (dwRet) {
		return dwRet;
	}

	finsDummyMsg.data[0] = 0x01;
	finsDummyMsg.data[1] = 0x10;
	finsDummyMsg.dataSize = 2;

	dwRet = NTC_FINStoSerial0110(&finsDummyMsg, pSendMsg);
	return dwRet;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0110          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerial0110(pFinsMsg pComFins,	/* Fins   command Massege */
						   pHlkMsg pSendMsg	/* NTLink Send  Massage */
	)
{
	pNTLinkFrameC1 pNTL_Frame = (pNTLinkFrameC1) pSendMsg->msg;
	DWORD dataSize = pComFins->dataSize;
	DWORD dwntlLen;

	if (dataSize < CMDLEN0110) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}
	if (dataSize > CMDLEN0110) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}

	if (gNTLQQEntryNum == 0) {
		return mMakeFinishCode(MRES_DIS_READ, SRES_NO_TBL);	/* 0x2003 */
	}

	pNTL_Frame->Head = 0xC1;
	dwntlLen = 2;
	pNTL_Frame->Lengs = (BYTE) dwntlLen;
	pNTL_Frame->Sum[0] = 0x00;
	pNTL_Frame->Sum[1] = 0xC3;

	pSendMsg->msgLen = dwntlLen + 2;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0111          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerial0111(pFinsMsg pComFins,	/* Fins   command Massege */
						   pHlkMsg pSendMsg,	/* NTLink Send  Massage */
						   pNodeInfo nodep	/* current Node information structure pointer */
	)
{
	pFinsComFrame0111 pFins_Frame = (pFinsComFrame0111) pComFins->data;
	pNTLinkFrameC0 pNTL_Frame = (pNTLinkFrameC0) pSendMsg->msg;

	INT i;
	pFinsVariable pFinsVar;
	tFinsParameter FinsParam;
	pFinsVariable pQQTbl;
	DWORD dwRet;
	DWORD dataSize = pComFins->dataSize;
	DWORD dwntlLen;
	INT Ch_num;
	BYTE *pDist;
	BYTE IomSet[4];
	WORD Sum;
	WORD wRwType;
/*  INT   Mask_data;  */

	if (dataSize < CMDLEN0111) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}

	Ch_num = dataSize - 2;
	if (Ch_num & 3) {			/* 4の倍数チェック */
		return mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR);	/* 0x1004 */
	}

	Ch_num /= 4;
	if (127 < Ch_num) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}

	pNTL_Frame->Head = 0xC0;
	dwntlLen = (Ch_num * 2) + 2;
	pNTL_Frame->Lengs = (BYTE) dwntlLen;

  /****************************************************/
	/*  Convert Address from FinsVariable to IomAddress */
  /****************************************************/
	pFinsVar = pFins_Frame->FinsVar;
	pDist = pNTL_Frame->Data;
	pQQTbl = gNTLQQEntryTable;

	for (i = 0; i < Ch_num; i++) {
		/*  Make Finsparameter        */
		FinsParam.type = pFinsVar->type;
		FinsParam.offset = pFinsVar->offset;
		FinsParam.bit = pFinsVar->bit;
		SETCHANNEL(FinsParam.size, 1);

		/*  Convert to IomAddress     */
		/* V8 */
		if ( ((FinsParam.type & 0xC0) == FINS_VARTYPE_CH) || ((FinsParam.type & 0xC0) == FINS_VARTYPE_CH_UPPER_EM) ) {
			wRwType = 0;		/* CH Read                */
		} else {
			if (FinsParam.type == 0x01 || FinsParam.type == 0x09) {
				wRwType = 2;	/* Bit Read               */
			} else {
				return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);	/*0x1101 */
			}
		}

		dwRet = NTLK_ConvIomAddrFromFile(wRwType,	/* R/W flag               */
										 nodep,	/* Node information structure pointer */
										 &FinsParam,	/* FinsParameter            */
										 IomSet	/* Iom Address Set Area pointer     */
			);
		if (dwRet) {
			gNTLQQEntryNum = 0;	/* QQ Table Disable           */
			return dwRet;
		}

		/* Make QQEntry Table */
		pQQTbl->type = pFinsVar->type;
		pQQTbl->offset = pFinsVar->offset;
		pQQTbl->bit = pFinsVar->bit;

		/*  IomAddress Set          */
		*pDist++ = IomSet[2];	/* IomSet LowWord Set         */
		*pDist++ = IomSet[3];

		/*  FinsVariable & QQ Table Pointer Increment */
		pFinsVar++;
		pQQTbl++;
	}

	/* Set QQEntry Number */
	gNTLQQEntryNum = Ch_num;

  /************************************/
	/*  Calculate Sum         */
  /************************************/
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, dwntlLen);
	*pDist++ = HIBYTE(Sum);
	*pDist++ = LOBYTE(Sum);

	pSendMsg->msgLen = dwntlLen + 2;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0501          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerial0501(pFinsMsg pComFins,	/* Fins   command Massege */
						   pHlkMsg pSendMsg	/* NTLink Send  Massage */
	)
{
	pNTLinkFrameC2 pNTL_Frame = (pNTLinkFrameC2) pSendMsg->msg;

	DWORD dataSize = pComFins->dataSize;
	DWORD dwntlLen;

	if (dataSize < CMDLEN0501) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}
	if (dataSize > CMDLEN0501) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}

	pNTL_Frame->Head = 0xC2;
	dwntlLen = 2;
	pNTL_Frame->Lengs = (BYTE) dwntlLen;
	pNTL_Frame->Sum[0] = 0x00;
	pNTL_Frame->Sum[1] = 0xC4;

	pSendMsg->msgLen = dwntlLen + 2;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 2301          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerial2301(pFinsMsg pComFins,	/* Fins   command Massege */
						   pHlkMsg pSendMsg,	/* NTLink Send  Massage */
						   pNodeInfo nodep	/* current Node information structure pointer */
	)
{

	INT i;
	pFinsComFrame2301 pFins_Frame = (pFinsComFrame2301) pComFins->data;
	pNTLinkFrameC4 pNTL_Frame = (pNTLinkFrameC4) pSendMsg->msg;

	DWORD dataSize = pComFins->dataSize;
	pBitSetResetInfo pFins_SRValue;
	BYTE *pDist;
	INT SRInfo_Num;
	tFinsParameter FinsParam;
	DWORD dwntlLen;
	DWORD dwRet;
	BYTE IomSet[4];
	WORD Sum;

	if (dataSize < CMDLEN2301) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}

	SRInfo_Num = GETCHANNEL(pFins_Frame->Size);
	if (63 < SRInfo_Num) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}
	if ((dataSize - 4) != (SRInfo_Num * 6)) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_CNT_NO_MATCH);	/* 0x1003 */
	}

	pNTL_Frame->Head = 0xC4;
	dwntlLen = (BYTE) SRInfo_Num *4 + 2;
	pNTL_Frame->Lengs = (BYTE) dwntlLen;

  /****************************************************/
	/*  Convert Address from FinsVariable to IomAddress */
  /****************************************************/
	pFins_SRValue = pFins_Frame->SetResetInfo;
	pDist = (BYTE *) pNTL_Frame->SRInfo;

	for (i = 0; i < SRInfo_Num; i++) {
		/*  Make Finsparameter        */
		FinsParam.type = pFins_SRValue->finsVar.type;
		FinsParam.offset = pFins_SRValue->finsVar.offset;
		FinsParam.bit = pFins_SRValue->finsVar.bit;
		SETCHANNEL(FinsParam.size, 1);

		/*  Convert to IomAddress     */
		dwRet = NTLK_ConvIomAddrFromFile(3,	/* R/W flag == Bit Write        */
										 nodep,	/* Node information structure pointer */
										 &FinsParam,	/* FinsParameter            */
										 IomSet	/* Iom Address Set Area pointer     */
			);
		if (dwRet) {
			return dwRet;
		}
		*pDist++ = IomSet[2];	/* IomSet LowWord Set         */
		*pDist++ = IomSet[3];

		/*  Make SetReset Infomation  */
		switch (GETCHANNEL(pFins_SRValue->setResetValue)) {
		case 0x4001:
			*pDist++ = 0x80;
			break;
		case 0x4000:
			*pDist++ = 0x00;
			break;
		default:
			return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);	/* 0x1101 */
		}

		/*  Set BitPosition Infomation  */
		*pDist++ = pFins_SRValue->finsVar.bit;

		pFins_SRValue++;
	}

  /************************************/
	/*  Calculate Sum         */
  /************************************/
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, dwntlLen);
	*pDist++ = HIBYTE(Sum);
	*pDist = LOBYTE(Sum);
	pSendMsg->msgLen = dwntlLen + 2;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 3225          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerial3225(pFinsMsg pComFins,	/* Fins   command Massege */
						   pHlkMsg pSendMsg	/* NTLink Send  Massage */
	)
{
	tFinsPduExecuteMethodCommand *pCmdBuf;
	DWORD dwDispId;
	DWORD length;

	pCmdBuf = (tFinsPduExecuteMethodCommand *) (pComFins->data);
	if (memcmp(pCmdBuf->uuid, gNtlkUUID, cUUID_SIZE) == 0) {
		mBytearrayToDword(&dwDispId, (BYTE *) & pCmdBuf->dispId);
		if (dwDispId == 6) {
			length = pComFins->dataSize - (cUUID_SIZE + sizeof(DWORD) + 2);
			memcpy(pSendMsg->msg, pCmdBuf->args, length);
			pSendMsg->msgLen = length;
			WriteSendSerialData(pSendMsg);
		}
	}
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS 'Other' command         */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTC_FINStoSerialOther(pFinsMsg pComFins,	/* Fins   command Massege */
							pHlkMsg pSendMsg	/* NTLink Send  Massage */
	)
{
	/* NTLink command buffer pointer */
	pNTLinkFrameCX pNTL_Frame = (pNTLinkFrameCX) pSendMsg->msg;
	DWORD dataSize = pComFins->dataSize;
	WORD Sum;

	if (dataSize > 254) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}
	pNTL_Frame->Head = 0xCF;
	pNTL_Frame->Lengs = dataSize + 2;
	memcpy(pNTL_Frame->Data, pComFins->data, dataSize);
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, dataSize + 2);
	pNTL_Frame->Data[dataSize] = HIBYTE(Sum);
	pNTL_Frame->Data[dataSize + 1] = LOBYTE(Sum);
	pSendMsg->msgLen = dataSize + 4;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/************************************************************/
/*  Make FINS response frame from NTLink response frame   */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTC_SerialtoFINS(pConvertBuffer pConvBuf)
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
	case 0x0501:
		dwRet = NTC_SerialtoFINS0501(pResFins, pRecvMsg);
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
		("****************** NTLink to FINS Start *************************\n");
	dispBufDump(pRecvMsg->frame[0], pRecvMsg->frameLen[0]);
	printf
		("****************** NTLink to FINS End ***************************\n");
#endif
	return dwRet;
}

/************************************************************/
/*  Make FINS 0101 response from NTLink C3 response frame */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTC_SerialtoFINS0101(pFinsMsg pResFins,	/* Fins Response Massage  */
						   pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	INT i;
	pNTLinkResFrameC3 pNTL_ResFrame =
		(pNTLinkResFrameC3) pRecvMsg->frame[0];
	pFinsPduReadResponse pFins_ResFrame =
		(pFinsPduReadResponse) pResFins->data;
	BYTE *pDist;
	BYTE *pSrce;
	INT Ch_num;
	DWORD dwRet = 0;
	DWORD dwntlLen;

	pFins_ResFrame->code.command.MRC = 0x01;
	pFins_ResFrame->code.command.SRC = 0x01;

	if (pNTL_ResFrame->Head & 0x80) {	/* if( Error Response ) */
		switch (pNTL_ResFrame->Head & 0x0F) {
		case 0x00:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		case 0x03:
			dwRet = mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR);
			break;
		case 0x05:
			dwRet = mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
			break;
		case 0x07:
			dwRet = mMakeFinishCode(MRES_DIS_READ, SRES_PROTECT);
			break;
		default:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		}
		return dwRet;
	}

	pFins_ResFrame->code.MRES = MRES_OK;
	pFins_ResFrame->code.SRES = SRES_OK;

  /************************************/
	/*  Read Data Set         */
  /************************************/
	pDist = (BYTE *) pFins_ResFrame->data;
	pSrce = pNTL_ResFrame->Data;
	dwntlLen = pNTL_ResFrame->Lengs;
	if (dwntlLen == 0) {
		dwntlLen = 256;
	}
	Ch_num = (dwntlLen - 2) / 2;
	for (i = 0; i < Ch_num; i++) {
		*pDist++ = *pSrce++;
		*pDist++ = *pSrce++;
	}
	pResFins->dataSize = pDist - pResFins->data;
	return dwRet;
}

/************************************************************/
/*  Make FINS 0104 response from NTLink C0&C1 response frame*/
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTC_SerialtoFINS0104(pFinsMsg pComFins,	/* Fins command Massege   */
						   pFinsMsg pResFins,	/* Fins Response Massage  */
						   pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	INT i;
	pNTLinkResFrameCX pNTL_ResFrame1 =
		(pNTLinkResFrameCX) pRecvMsg->frame[0];
	pNTLinkResFrameC1 pNTL_ResFrame2 =
		(pNTLinkResFrameC1) pRecvMsg->frame[1];
	pFinsResFrame0110 pFins_ResFrame = (pFinsResFrame0110) pResFins->data;
	pFinsComFrame0110 pFins_Frame = (pFinsComFrame0110) pComFins->data;
	BYTE *pDist;
	BYTE *pSrce;
	pFinsVariable pType;
	DWORD dwRet = 0;
	DWORD dwntlLen;
	BYTE bNtlErrCode;

	pFins_ResFrame->MRC = pFins_Frame->MRC;
	pFins_ResFrame->SRC = pFins_Frame->SRC;

	if (pNTL_ResFrame1->Head & 0x80 || pNTL_ResFrame2->Head & 0x80) {
		if (pNTL_ResFrame1->Head & 0x80) {	/* if( Error Response ) */
			bNtlErrCode = pNTL_ResFrame1->Head & 0x0F;
		} else if (pNTL_ResFrame2->Head & 0x80) {
			bNtlErrCode = pNTL_ResFrame2->Head & 0x0F;
		}
		switch (bNtlErrCode) {
		case 0x00:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		case 0x03:
			dwRet = mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR);
			break;
		case 0x05:
			dwRet = mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
			break;
		case 0x07:
			dwRet = mMakeFinishCode(MRES_DIS_READ, SRES_NO_TBL);
			break;
		default:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		}
		gNTLQQEntryNum = 0;
		return dwRet;
	}

	pFins_ResFrame->MRES = MRES_OK;
	pFins_ResFrame->SRES = SRES_OK;

  /************************************/
	/*  Read Data Set         */
  /************************************/
	pDist = (BYTE *) pFins_ResFrame->Ch_Value;
	pSrce = pNTL_ResFrame2->Data;
	pType = gNTLQQEntryTable;

	dwntlLen = pNTL_ResFrame2->Lengs;
	if (dwntlLen == 0) {
		dwntlLen = 256;
	}
	for (i = 0; i < gNTLQQEntryNum; i++) {
		*pDist++ = pType->type;
		if (pType->type == 0x01 || pType->type == 0x09) {
			pSrce += 2;
			if (*pSrce++ & 0x80) {
				*pDist++ = 0x01;
			} else {
				*pDist++ = 0x00;
			}
			pSrce++;
		} else if (pType->type == 0x81 || pType->type == 0x89) {
			*pDist++ = *pSrce++;
			*pDist++ = *pSrce++;
			pSrce += 2;
		} else {
			*pDist++ = *pSrce++;
			*pDist++ = *pSrce++;
		}
		pType++;
	}
	pResFins->dataSize = pDist - pResFins->data;
	return dwRet;
}

/************************************************************/
/*  Make FINS 0110 response from NTLink C1 response frame */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTC_SerialtoFINS0110(pFinsMsg pResFins,	/* Fins Response Massage  */
						   pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{

	INT i;
	pNTLinkResFrameC1 pNTL_ResFrame =
		(pNTLinkResFrameC1) pRecvMsg->frame[0];
	pFinsResFrame0110 pFins_ResFrame = (pFinsResFrame0110) pResFins->data;
/*  pFinsComFrame0110 pFins_Frame    = (pFinsComFrame0110)pComFins->data; */
	BYTE *pDist;
	BYTE *pSrce;
	tFinsVariable *pType;
	DWORD dwRet = 0;
	DWORD dwntlLen;
	DWORD dwForcastLen;

	pFins_ResFrame->MRC = 0x01;
	pFins_ResFrame->SRC = 0x10;

	if (pNTL_ResFrame->Head & 0x80) {	/* if( Error Response ) */
		switch (pNTL_ResFrame->Head & 0x0F) {
		case 0x00:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		case 0x03:
			dwRet = mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR);
			break;
		case 0x05:
			dwRet = mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
			break;
		case 0x07:
			dwRet = mMakeFinishCode(MRES_DIS_READ, SRES_NO_TBL);
			break;
		default:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		}
		return dwRet;
	}

	pFins_ResFrame->MRES = MRES_OK;
	pFins_ResFrame->SRES = SRES_OK;

  /************************************/
	/*  Read Data Set         */
  /************************************/
	pDist = (BYTE *) pFins_ResFrame->Ch_Value;
	pSrce = pNTL_ResFrame->Data;
	pType = gNTLQQEntryTable;

	dwntlLen = pNTL_ResFrame->Lengs;
	if (dwntlLen == 0) {
		dwntlLen = 256;
	}

	dwForcastLen = 2;
	for (i = 0; i < gNTLQQEntryNum; i++) {
		*pDist++ = pType->type;
		if (pType->type == 0x01) {
			pSrce += 2;
			if (*pSrce++ & 0x80) {
				*pDist++ = 0x01;
			} else {
				*pDist++ = 0x00;
			}
			pSrce++;
			dwForcastLen += 4;
		} else if (pType->type == 0x81) {
			*pDist++ = *pSrce++;
			*pDist++ = *pSrce++;
			pSrce += 2;
			dwForcastLen += 4;
		} else {
			*pDist++ = *pSrce++;
			*pDist++ = *pSrce++;
			dwForcastLen += 2;
		}
		pType++;
	}
	if (dwForcastLen != dwntlLen) {
		return mMakeFinishCode(MRES_DIS_READ, SRES_NO_TBL);
	}
	pResFins->dataSize = pDist - pResFins->data;
	return dwRet;
}

/************************************************************/
/*  Make FINS 0111 response from NTLink C0 response frame */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTC_SerialtoFINS0111(pFinsMsg pResFins,	/* Fins Response Massage  */
						   pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
/*  INT         i;  */
	pNTLinkResFrameCX pNTL_ResFrame =
		(pNTLinkResFrameCX) pRecvMsg->frame[0];
	pFinsResFrameXXXX pFins_ResFrame = (pFinsResFrameXXXX) pResFins->data;
/*  pFinsComFrame0111   pFins_Frame = (pFinsComFrame0111)pComFins->data;  */
	DWORD dwRet = 0;

	pFins_ResFrame->MRC = 0x01;
	pFins_ResFrame->SRC = 0x11;

	if (pNTL_ResFrame->Head & 0x80) {	/* if( Error Response ) */
		switch (pNTL_ResFrame->Head & 0x0F) {
		case 0x00:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		case 0x03:
			dwRet = mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR);
			break;
		case 0x05:
			dwRet = mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
			break;
		case 0x07:
			dwRet = mMakeFinishCode(MRES_DIS_READ, SRES_NO_TBL);
			break;
		default:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		}

		gNTLQQEntryNum = 0;
		pResFins->dataSize = 4;
		return dwRet;
	}

	pFins_ResFrame->MRES = MRES_OK;
	pFins_ResFrame->SRES = SRES_OK;

	pResFins->dataSize = 4;
	return dwRet;

}

/************************************************************/
/*  Make FINS 0501 response from NTLink C2 response frame */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTC_SerialtoFINS0501(pFinsMsg pResFins,	/* Fins Response Massage  */
						   pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	INT i;
	INT j;
	pNTLinkResFrameC2 pNTL_ResFrame =
		(pNTLinkResFrameC2) pRecvMsg->frame[0];
	pFinsResFrame0501 pFins_ResFrame = (pFinsResFrame0501) pResFins->data;
	pNTLTypeCodeInfo pTypeCode;
	BYTE *pDist;
	BYTE *pSrce;
	DWORD dwRet = 0;

	pFins_ResFrame->MRC = 0x05;
	pFins_ResFrame->SRC = 0x01;
	if (pNTL_ResFrame->Head & 0x80) {	/* if( Error Response ) */
		switch (pNTL_ResFrame->Head & 0x0F) {
		case 0x00:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		case 0x03:
			dwRet = mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR);
			break;
		case 0x05:
			dwRet = mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
			break;
		case 0x07:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		default:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		}
		return dwRet;
	}

	pFins_ResFrame->MRES = MRES_OK;
	pFins_ResFrame->SRES = SRES_OK;

	/* Set Code Infomation    */
	pTypeCode = gNTLTypeCodeArray;

	for (i = 0; pTypeCode->M_Code != 0xFF; i++) {
		if (pTypeCode->M_Code == pNTL_ResFrame->Code) {
			break;
		}
		pTypeCode++;
	}
	pDist = pFins_ResFrame->M_Info;
	pSrce = pTypeCode->M_Info;
	for (j = 0; j < 40; j++) {
		*pDist++ = *pSrce++;
	}
	pResFins->dataSize = pDist - pResFins->data;
	return dwRet;
}

/************************************************************/
/*  Make FINS response frame from NTLink response frame   */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTC_SerialtoFINSXXXX(pFinsMsg pComFins,	/* Fins command Massege   */
						   pFinsMsg pResFins,	/* Fins Response Massage  */
						   pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	pNTLinkResFrameCX pNTL_ResFrame =
		(pNTLinkResFrameCX) pRecvMsg->frame[0];
	pFinsResFrameXXXX pFins_ResFrame = (pFinsResFrameXXXX) pResFins->data;
	pFinsComFrameXXXX pFins_Frame = (pFinsComFrameXXXX) pComFins->data;
	DWORD dwRet = 0;

	pFins_ResFrame->MRC = pFins_Frame->MRC;
	pFins_ResFrame->SRC = pFins_Frame->SRC;

	if (pNTL_ResFrame->Head & 0x80) {	/* if( Error Response ) */
		switch (pNTL_ResFrame->Head & 0x0F) {
		case 0x00:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		case 0x03:
			dwRet = mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR);
			break;
		case 0x05:
			dwRet = mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
			break;
		case 0x07:
			dwRet = mMakeFinishCode(MRES_DIS_READ, SRES_NO_TBL);
			break;
		default:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		}
		return dwRet;
	}
	pFins_ResFrame->MRES = MRES_OK;
	pFins_ResFrame->SRES = SRES_OK;
	pResFins->dataSize = 4;
	return dwRet;
}

/************************************************************/
/*  Make FINS response frame from NTLink response frame   */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTC_SerialtoFINS3225(pFinsMsg pResFins,	/* Fins Response Massage  */
						   pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	tFinsPduExecuteMethodResponse *pResBuf;
	pResBuf = (tFinsPduExecuteMethodResponse *) pResFins->data;
	pResBuf->code.command.MRC = 0x32;
	pResBuf->code.command.SRC = 0x25;
	pResBuf->code.MRES = 0x00;
	pResBuf->code.SRES = 0x00;
	memcpy(pResBuf->uuid, gNtlkUUID, cUUID_SIZE);
	SETDCHANNEL(pResBuf->dispId.dispId2, pResBuf->dispId.dispId1, 6);
	SETDCHANNEL(pResBuf->status.status2, pResBuf->status.status1, 0);
	memcpy(pResBuf->args, pRecvMsg->frame[0], pRecvMsg->frameLen[0]);
	pResFins->dataSize =
		pRecvMsg->frameLen[0] + (2 + 2 + cUUID_SIZE + 4 + 4);
	return 0;
}

/************************************************************/
/*  Make FINS response frame from NTLink response frame   */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTC_SerialtoFINSOther(pFinsMsg pComFins,	/* Fins command Massege   */
							pFinsMsg pResFins,	/* Fins Response Massage  */
							pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	pNTLinkFrameCX pNTL_ResFrame = (pNTLinkFrameCX) pRecvMsg->frame[0];
	pFinsResFrameXXXX pFins_ResFrame = (pFinsResFrameXXXX) pResFins->data;
	pFinsComFrameXXXX pFins_Frame = (pFinsComFrameXXXX) pComFins->data;
	DWORD dwRet = 0;

	pFins_ResFrame->MRC = pFins_Frame->MRC;
	pFins_ResFrame->SRC = pFins_Frame->SRC;

	if (pNTL_ResFrame->Head & 0x80) {	/* if( Error Response ) */
		switch (pNTL_ResFrame->Head & 0x0F) {
		case 0x00:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		case 0x03:
			dwRet = mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR);
			break;
		case 0x05:
			dwRet = mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
			break;
		case 0x07:
			dwRet = mMakeFinishCode(MRES_DIS_READ, SRES_NO_TBL);
			break;
		default:
			dwRet = mMakeFinishCode(MRES_CTRL_ERR, SRES_COM_CTRL_ERR);
			break;
		}
		return dwRet;
	}
	pResFins->dataSize = pRecvMsg->frameLen[0] - 4;
	memcpy(pResFins->data, pNTL_ResFrame->Data, pResFins->dataSize);
	return dwRet;
}
