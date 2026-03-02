/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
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

#define NODE_NUMBER 126
#define UNIT_NUMBER_RUN 51

extern tNTLTypeCodeInfo gNTLTypeCodeArray[];	/* 機種コード変換テーブル */
extern INT gNTLQQEntryNum;
extern tFinsVariable gNTLQQEntryTable[];
extern pUnitLocalInfo gUnitLocalInfo;	/* DTA */

/************************************************************/
/*  Make FINS command frame from NT command frame on Teage  */
/*                                                          */
/*  return : normal : TRUE                                  */
/*           error  : FALSE                                 */
/************************************************************/
/* DTA */
DWORD NTCS1_TSerialtoFINS(pHlkMsg pRecvMsg,	/* NTLink Recv Massage */
						  pFinsMsg pCmdFins	/* Fins   Cmnd Massege */
	)
{
	BYTE cmd;
	FINSADDR adr;

	/* NTリンクのCEコマンドに梱包されたFINSコマンドを取り出す */
	cmd = pRecvMsg->frame[0][0];
	if (0xCE != cmd) {
		/* CEコマンドではない */
		return FALSE;
	}
	pCmdFins->dataSize = pRecvMsg->frameLen[0] - 10 - 3 - 2;
	FinsHead_compose(&(pCmdFins->head), pRecvMsg->frame[0][3], &adr, -1);
	memcpy(&(pCmdFins->head.finsPci), pRecvMsg->frame[0] + 3,
		   sizeof(FINSPCI));
	memcpy(pCmdFins->data, pRecvMsg->frame[0] + 3 + sizeof(FINSPCI),
		   pCmdFins->dataSize);

#if 0
	{
		int o;
		printf("[NTCS1_TSerialtoFINS] toApp cmd(size=%d) is",
			   pCmdFins->dataSize);
		for (o = 0; o < pCmdFins->dataSize; o++) {
			printf(" %02X", pCmdFins->data[o]);
		}
		printf("\n");
	}
#endif

	return TRUE;
}

/**************************************************************/
/*  Make NT response frame from FINS response frame on Teage  */
/*                                                            */
/*  return : normal : 0                                       */
/*           error  : error code                              */
/**************************************************************/
/* DTA */
DWORD NTCS1_TFINStoSerial(pFinsMsg pResFins,	/* Fins   command Massege */
						  pFinsMsg pSendMsg	/* NTLink Send  Massage */
	)
{
	short len;
	short sum;

#ifdef DEBUG_PRINT2
	dispBufDump(pResFins->data, pResFins->dataSize);	/* DTA */
#endif
#ifdef DEBUG_PRINT
	printf("※NTCS1_TFINStoSerial App返信→Ser手上げ返信※\n");
#endif


	/* AppからのFINSレスポンスをNTリンクのCEコマンドに梱包する */
	pSendMsg->data[0] = 0x0E;

	memcpy(pSendMsg->data + 3, &(pResFins->head.finsPci), sizeof(FINSPCI));
	memcpy(pSendMsg->data + 3 + sizeof(FINSPCI), pResFins->data,
		   pResFins->dataSize);
	pSendMsg->dataSize = len =
		3 + sizeof(FINSPCI) + pResFins->dataSize + 2;
	len -= 3;
	pSendMsg->data[1] = len >> 8;
	pSendMsg->data[2] = len & 0xFF;
	sum = NTLK_SumCalc(pSendMsg->data, ++len);
	pSendMsg->data[len] = sum >> 8;
	pSendMsg->data[len + 1] = sum & 0xFF;

#ifdef DEBUG_PRINT_DUMP
	printf
		("****************** FINS to NTLinkCS1 Start *************************\n");
	dispBufDump(pSendMsg->data, pSendMsg->dataSize);
	printf
		("****************** FINS to NTLinkCS1 End ***************************\n");
#endif
	return 0;
}

/**************************************************************/
/*  Make NTLink command frame from FINS command frame         */
/*                                                            */
/*  return : normal : 0                                       */
/*  error  : error code                                       */
/**************************************************************/
/*--------------------------------------------------------------------*/
/* FinsコマンドフレームをNTリンクコマンドフレームに変換               */
/*  DTA(NS中継)対応    パソコン---NS---PLC                            */
/*  CX-Pからの送信されたFinsコマンドをNS内でIOM変換せずに、           */
/*  CEコマンドで送信するように改造。その送信側の処理。                */
/*--------------------------------------------------------------------*/
/**
* FinsコマンドフレームをNTリンクコマンドフレームに変換します。\n
* 正常に変換ができた場合、0を返します。\n
* 変換できなかった場合、エラーコードを返します。
*
* @param pConvertBuffer pConvBuf  I:送受信用Buffer（この中にFinsコマンド/レスポンス、NTリンクコマンド/レスポンスが格納されている。）
* @return DWORD
*/
/*--------------------------------------------------------------------*/
/* DTA */
DWORD NTCS1_FINStoSerial(pConvertBuffer pConvBuf)
{
	DWORD dwRet;
	pFinsMsg pComFins;			/* Fins   command Massege */
	pHlkMsg pSendMsg;			/* NTLink Send  Massage */
	pNodeInfo nodep;			/* current Node information structure pointer */
	pUnitLocalInfo ld = gUnitLocalInfo;	/* DTA *//* 自ネット番号取得のため追加 */

	pComFins = &(pConvBuf->finsCommand);
	pSendMsg = &(pConvBuf->serialCommand);
	nodep = pConvBuf->nodep;

	/* 中継ネットワーク使用の確認 */
	/* 他ネットワーク宛ての場合はNTLink CEコマンドで発行 */
	if (mTestProperty(pComFins->head.gwPci, C_PROPERTY_TO_OTHER_NET) ==
		TRUE) {
		DBG_LOGP(("Ntlk: NTCS1_FINStoSerial 1\n"));
		dwRet = NTCS1_FINStoSerialOther(pComFins, pSendMsg);
	} else if (pComFins->head.finsPci.SNA !=
			   ld->pSharedUnitInfo->MyAddr.byNetAddr) {
		DBG_LOGP(("Ntlk: NTCS1_FINStoSerial 2\n"));
		setSpmaTransferFlag(SPMA_TRANSFER_IS_ENABLED);	/* SPMA通信フラグを立てます(ETN)。 */
		dwRet = NTCS1_FINStoSerialOther(pComFins, pSendMsg);
/*<start> 2008.12.16石原 */
	} else if (pComFins->head.finsPci.SA2 == ld->pSharedUnitInfo->UsbAddr.byUnitAddr) {
		DBG_LOGP(("Ntlk: NTCS1_FINStoSerial 3\n"));
		setSpmaTransferFlag(SPMA_TRANSFER_IS_ENABLED);	/* SPMA通信フラグを立てます(USB)。 */
		dwRet = NTCS1_FINStoSerialOther(pComFins, pSendMsg);
/*<end> 2008.12.16石原 */
	} else {
		DBG_LOGP(("Ntlk: NTCS1_FINStoSerial 4 pComFins->data[0][1] = 0x%04X\n", mMakeCommandCode(pComFins->data[0], pComFins->data[1])));
		setSpmaTransferFlag(SPMA_TRANSFER_IS_DISABLED);	/* SPMA通信フラグを落とします。 */
		switch (mMakeCommandCode(pComFins->data[0], pComFins->data[1])) {
		case 0x0101:
			dwRet = NTCS1_FINStoSerial0101(pComFins, pSendMsg, nodep);
			break;
		case 0x0102:
			dwRet = NTCS1_FINStoSerial0102(pComFins, pSendMsg, nodep);
			break;
		case 0x0104:
#ifndef CS1_CECOMMAND_FOR_READ
			dwRet = NTCS1_FINStoSerial0104(pComFins, pSendMsg, nodep);
#else
#error CS1_CECOMMAND_FOR_READ
			dwRet = NTCS1_FINStoSerialOther(pComFins, pSendMsg);
#endif
			break;
		case 0x0111:
			dwRet = NTCS1_FINStoSerial0111(pComFins, pSendMsg, nodep);
			break;
		case 0x2301:
			dwRet = NTCS1_FINStoSerial2301(pComFins, pSendMsg, nodep);
			break;
		case 0x0110:
			dwRet = NTCS1_FINStoSerial0110(pComFins, pSendMsg);
			break;
		case 0x3225:
			dwRet = NTCS1_FINStoSerial3225(pComFins, pSendMsg);
			break;
#ifdef NB_V1	//暫定 cs1にきまっていても0501コマンドが発行できるように
		case 0x0501:
			dwRet = NTCS1_FINStoSerial0501(pComFins, pSendMsg);
			break;
#endif
		default:
			dwRet = NTCS1_FINStoSerialOther(pComFins, pSendMsg);
			break;
		}
	}
#ifdef DEBUG_PRINT
	printf
		("****************** FINS to NTLinkCS1 Start *************************\n");
	dispBufDump(pSendMsg->frame[0], pSendMsg->frameLen[0]);
	printf
		("****************** FINS to NTLinkCS1 End ***************************\n");
#endif
	return dwRet;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0101          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCS1_FINStoSerial0101(pFinsMsg pComFins,	/* Fins   command Massege */
							 pHlkMsg pSendMsg,	/* NTLink Send  Massage */
							 pNodeInfo nodep	/* current Node information structure pointer */
	)
{
	pFinsPduReadCommand pFins_Frame = (pFinsPduReadCommand) pComFins->data;
	pNTLinkCS1FrameC3 pNTL_Frame = (pNTLinkCS1FrameC3) pSendMsg->msg;

	tFinsParameter FinsParam;
	DWORD dwRet;
	DWORD dataSize = pComFins->dataSize;
	WORD wntlLen;
	INT Ch_num;
	BYTE IomSet[4];
	WORD Sum;
	/*<V6.70>画面切替高速化対応 2006.09.08  */
	WORD wRwType;

	if (dataSize < CMDLEN0101) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}
	if (dataSize > CMDLEN0101) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}

	pNTL_Frame->Head = 0xC3;
	wntlLen = 6;
	SETCHANNEL(pNTL_Frame->Lengs, wntlLen);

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
	/*<V6.70>画面切替高速化対応 2006.09.08(↓) */
	/*V8*/
	if ( ((FinsParam.type & 0xC0) == FINS_VARTYPE_CH) || ((FinsParam.type & 0xC0) == FINS_VARTYPE_CH_UPPER_EM) ) {
		wRwType = 0;
	} else if (FinsParam.type == 0x01 || FinsParam.type == 0x09) {
		wRwType = 2;
	} else {
		return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
	}

	dwRet = NTLK_ConvIomAddrFromFile(wRwType,/* R/W flag == Channel READ       */
									 nodep,	/* Node information structure pointer */
									 &FinsParam,	/* FinsParameter            */
									 IomSet	/* Iom Address Set Area pointer     */
		);
	/*<V6.70>画面切替高速化対応 2006.09.08(↑) */

	if (dwRet) {
		return dwRet;
	}
	/*  IomAddress Set          */
	pNTL_Frame->IomAddr[0] = IomSet[1];	/*IomSet LowWord Set      */
	pNTL_Frame->IomAddr[1] = IomSet[2];
	pNTL_Frame->IomAddr[2] = IomSet[3];

	pNTL_Frame->ReadNum = (BYTE) Ch_num;

  /************************************/
	/*  Calculate Sum         */
  /************************************/
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, wntlLen + 1);
	pNTL_Frame->Sum[0] = HIBYTE(Sum);
	pNTL_Frame->Sum[1] = LOBYTE(Sum);

	pSendMsg->msgLen = wntlLen + 3;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0102          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCS1_FINStoSerial0102(pFinsMsg pComFins,	/* Fins   command Massege */
							 pHlkMsg pSendMsg,	/* NTLink Send  Massage */
							 pNodeInfo nodep	/* current Node information structure pointer */
	)
{
	pFinsPduWriteCommand pFins_Frame =
		(pFinsPduWriteCommand) pComFins->data;
	pNTLinkCS1FrameC5 pNTL_Frame = (pNTLinkCS1FrameC5) pSendMsg->msg;

	INT i;
	tFinsParameter FinsParam;
	DWORD dwRet;
	DWORD dataSize = pComFins->dataSize;
	WORD wntlLen;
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

	pNTL_Frame->Head = 0xC5;
	wntlLen = Ch_num * 2 + 5;
	SETCHANNEL(pNTL_Frame->Lengs, wntlLen);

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
	pNTL_Frame->IomAddr[0] = IomSet[1];	/* IomSet LowWord Set       */
	pNTL_Frame->IomAddr[1] = IomSet[2];
	pNTL_Frame->IomAddr[2] = IomSet[3];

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
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, wntlLen + 1);
	*pDist++ = HIBYTE(Sum);
	*pDist = LOBYTE(Sum);

	pSendMsg->msgLen = wntlLen + 3;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0104          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCS1_FINStoSerial0104(pFinsMsg pComFins,	/* Fins   command Massege */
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

	dwRet = NTCS1_FINStoSerial0111(&finsDummyMsg, pSendMsg, nodep);
	if (dwRet) {
		return dwRet;
	}

	finsDummyMsg.data[0] = 0x01;
	finsDummyMsg.data[1] = 0x10;
	finsDummyMsg.dataSize = 2;

	dwRet = NTCS1_FINStoSerial0110(&finsDummyMsg, pSendMsg);
	return dwRet;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0110          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCS1_FINStoSerial0110(pFinsMsg pComFins,	/* Fins   command Massege */
							 pHlkMsg pSendMsg	/* NTLink Send  Massage */
	)
{
	pNTLinkCS1FrameC1 pNTL_Frame = (pNTLinkCS1FrameC1) pSendMsg->msg;

	DWORD dataSize = pComFins->dataSize;
	DWORD wntlLen;

	if (dataSize < CMDLEN0110) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}
	if (dataSize > CMDLEN0110) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}

	if (gNTLQQEntryNum == 0) {
		return mMakeFinishCode(MRES_DIS_READ, SRES_NO_TBL);	/* 0x2003 */
	}

	pNTL_Frame->Head = 0xC1;
	wntlLen = 2;
	SETCHANNEL(pNTL_Frame->Lengs, wntlLen);
	pNTL_Frame->Sum[0] = 0x00;
	pNTL_Frame->Sum[1] = 0xC3;

	pSendMsg->msgLen = wntlLen + 3;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 0111          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCS1_FINStoSerial0111(pFinsMsg pComFins,	/* Fins   command Massege */
							 pHlkMsg pSendMsg,	/* NTLink Send  Massage */
							 pNodeInfo nodep	/* current Node information structure pointer */
	)
{
	pFinsComFrame0111 pFins_Frame = (pFinsComFrame0111) pComFins->data;
	pNTLinkCS1FrameC0 pNTL_Frame = (pNTLinkCS1FrameC0) pSendMsg->msg;

	INT i;
	pFinsVariable pFinsVar;
	tFinsParameter FinsParam;
	pFinsVariable pQQTbl;
	DWORD dwRet;
	DWORD dataSize = pComFins->dataSize;
	DWORD wntlLen;
	INT Ch_num;
	BYTE *pDist;
	BYTE IomSet[4];
	WORD Sum;
	WORD wRwType;

	DBG_LOGP(("Ntlk: NTCS1_FINStoSerial0111 dataSize=%d CMDLEN0111=%d\n", dataSize, CMDLEN0111));
	if (dataSize < CMDLEN0111) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}
	Ch_num = (dataSize - 2) / 4;
	DBG_LOGP(("Ntlk: NTCS1_FINStoSerial0111 Ch_num=%d\n", Ch_num));
	if (127 < Ch_num) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}

	pNTL_Frame->Head = 0xC0;
	wntlLen = (Ch_num * 3) + 2;
	SETCHANNEL(pNTL_Frame->Lengs, wntlLen);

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
		DBG_LOGP(("Ntlk: NTCS1_FINStoSerial0111 FinsParam.type=0x%02X FinsParam.offset=%d FinsParam.bit=%d\n", FinsParam.type, FinsParam.offset, FinsParam.bit));

		/*  Convert to IomAddress     */
		/*V8*/
		if ( ((FinsParam.type & 0xC0) == FINS_VARTYPE_CH) || ((FinsParam.type & 0xC0) == FINS_VARTYPE_CH_UPPER_EM) ) {
			wRwType = 0;		/* CH Read                */
		} else if (FinsParam.type == 0x01 || FinsParam.type == 0x09) {
			wRwType = 2;		/* Bit Read               */
		} else {
			gNTLQQEntryNum = 0;	/* QQ Table Disable           */
			return mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND);
		}

		dwRet = NTLK_ConvIomAddrFromFile(wRwType,	/* R/W flag               */
										 nodep,	/* Node information structure pointer */
										 &FinsParam,	/* FinsParameter            */
										 IomSet	/* Iom Address Set Area pointer     */
			);
		if (dwRet) {
			gNTLQQEntryNum = 0;	/* QQ Table Disable           */
	DBG_LOGP(("Ntlk: NTCS1_FINStoSerial0111 dwRet=%d\n", dwRet));
			return dwRet;
		}

		/* Make QQEntry Table */
		pQQTbl->type = pFinsVar->type;
		pQQTbl->offset = pFinsVar->offset;
		pQQTbl->bit = pFinsVar->bit;

		/*  IomAddress Set          */
		*pDist++ = IomSet[1];	/* IomSet LowWord Set         */
		*pDist++ = IomSet[2];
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
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, wntlLen + 1);
	*pDist++ = HIBYTE(Sum);
	*pDist++ = LOBYTE(Sum);

	pSendMsg->msgLen = wntlLen + 3;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 2301          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCS1_FINStoSerial2301(pFinsMsg pComFins,	/* Fins   command Massege */
							 pHlkMsg pSendMsg,	/* NTLink Send  Massage */
							 pNodeInfo nodep	/* current Node information structure pointer */
	)
{
	INT i;
	pFinsComFrame2301 pFins_Frame = (pFinsComFrame2301) pComFins->data;
	pNTLinkCS1FrameC4 pNTL_Frame = (pNTLinkCS1FrameC4) pSendMsg->msg;

	DWORD dataSize = pComFins->dataSize;
	pBitSetResetInfo pFins_SRValue;
	BYTE *pDist;
	INT SRInfo_Num;
	tFinsParameter FinsParam;
	DWORD wntlLen;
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

	pNTL_Frame->Head = 0xC4;
	wntlLen = (BYTE) SRInfo_Num *5 + 2;
	SETCHANNEL(pNTL_Frame->Lengs, wntlLen);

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
		*pDist++ = IomSet[1];	/* IomSet LowWord Set         */
		*pDist++ = IomSet[2];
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
			return dwRet;
		}

		/*  Set BitPosition Infomation  */
		*pDist++ = pFins_SRValue->finsVar.bit;

		pFins_SRValue++;
	}

  /************************************/
	/*  Calculate Sum         */
  /************************************/
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, wntlLen + 1);
	*pDist++ = HIBYTE(Sum);
	*pDist = LOBYTE(Sum);

	pSendMsg->msgLen = wntlLen + 3;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/**************************************************************/
/*  Make NTLink command from FINS command 3225          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCS1_FINStoSerial3225(pFinsMsg pComFins,	/* Fins   command Massege */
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
		} else {
			return mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR);	/* 0x110C */
		}
	} else {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x110C */
	}
	return 0;
}

#ifdef NB_V1
/**************************************************************/
/*  Make NTLink command from FINS command 0501          */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCS1_FINStoSerial0501(pFinsMsg pComFins,	/* Fins   command Massege */
						   pHlkMsg pSendMsg	/* NTLink Send  Massage */
	)
{
	pNTLinkCS1FrameC2 pNTL_Frame = (pNTLinkCS1FrameC2) pSendMsg->msg;
	DWORD dataSize = pComFins->dataSize;
	DWORD dwntlLen;

	if (dataSize < CMDLEN0501) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS);	/* 0x1002 */
	}
	if (dataSize > CMDLEN0501) {
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}

	pNTL_Frame->Head = 0xC2;
	dwntlLen = 3;
	pNTL_Frame->Lengs = dwntlLen;
	pNTL_Frame->Zero = 0;
	pNTL_Frame->Sum[0] = 0x00;
	pNTL_Frame->Sum[1] = 0xC5;

	pSendMsg->msgLen = dwntlLen + 2;
	WriteSendSerialData(pSendMsg);
	return 0;
}
#endif

/**************************************************************/
/*  Make NTLink command from FINS 'Other' command         */
/*                                */
/*  return : normal : 0                     */
/*       error  : error code                */
/**************************************************************/
DWORD NTCS1_FINStoSerialOther(pFinsMsg pComFins,	/* Fins   command Massege */
							  pHlkMsg pSendMsg	/* NTLink Send  Massage */
	)
{
	pNTLinkCS1FrameCE pNTL_Frame = (pNTLinkCS1FrameCE) pSendMsg->msg;

	LPFINSPCI pFpci;			/* FINS header                  */
	DWORD dataSize = pComFins->dataSize;
	DWORD wntlLen;
	WORD Sum;

	if (dataSize > 1006) {
		/* NTリンクコマンド(CS1モード)MAX長を超える場合 */
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);	/* 0x1001 */
	}

	pFpci = &(pComFins->head.finsPci);
	pNTL_Frame->Head = 0xCE;
	wntlLen = dataSize + sizeof(FINSPCI) + 2;
	SETCHANNEL(pNTL_Frame->Lengs, wntlLen);

	/* ヘッダの格納 */
	/* NTリンクの仕様の制限により、必ずレスポンス要にする */
	pNTL_Frame->FinsPci.ICF =
		(pFpci->ICF & ~C_FINS_PCI_ICF_NO_ACK_RESPONSE);
	pNTL_Frame->FinsPci.RSV = pFpci->RSV;
	pNTL_Frame->FinsPci.GCT = pFpci->GCT;

	if (mTestProperty(pComFins->head.gwPci, C_PROPERTY_TO_OTHER_NODE)) {
		pNTL_Frame->FinsPci.DNA = 0;
		pNTL_Frame->FinsPci.DA1 = 0;
	} else {
		pNTL_Frame->FinsPci.DNA = pFpci->DNA;
		pNTL_Frame->FinsPci.DA1 = pFpci->DA1;
	}
	pNTL_Frame->FinsPci.DA2 = pFpci->DA2;
	pNTL_Frame->FinsPci.SNA = 0;
	pNTL_Frame->FinsPci.SA1 = 0;
	pNTL_Frame->FinsPci.SA2 = 0;
	pNTL_Frame->FinsPci.SID = 0;
	memcpy(pNTL_Frame->Data, pComFins->data, dataSize);
	Sum = NTLK_SumCalc(&pNTL_Frame->Head, dataSize + sizeof(FINSPCI) + 3);
	pNTL_Frame->Data[dataSize] = HIBYTE(Sum);
	pNTL_Frame->Data[dataSize + 1] = LOBYTE(Sum);
	pSendMsg->msgLen = dataSize + sizeof(FINSPCI) + 5;
	WriteSendSerialData(pSendMsg);
	return 0;
}

/************************************************************/
/*  Make FINS response frame from NTLink response frame     */
/*                                                          */
/*  return : normal : TRUE                                  */
/*           error  : FALSE                                 */
/************************************************************/
/*--------------------------------------------------------------------*/
/* NTリンクコマンドフレームをFinsコマンドフレームに変換               */
/*  DTA(NS中継)対応    パソコン---NS---PLC                            */
/*  CX-Pからの送信されたFinsコマンドをNS内でIOM変換せずに、           */
/*  CEコマンドで送信するように改造。その受信側の処理。                */
/*--------------------------------------------------------------------*/
/**
* NTリンクコマンドフレームをFinsコマンドフレームに変換します。\n
* 正常に変換ができた場合、0を返します。\n
* 変換できなかった場合、エラーコードを返します。
*
* @param pConvertBuffer pConvBuf  I:送受信用Buffer（この中にFinsコマンド/レスポンス、NTリンクコマンド/レスポンスが格納されている。）
* @return DWORD
*/
/*--------------------------------------------------------------------*/
DWORD NTCS1_SerialtoFINS(pConvertBuffer pConvBuf)
{
	DWORD dwRet;
	pFinsMsg pComFins;			/* Fins   command Massege */
	pFinsMsg pResFins;			/* Fins   command Massege */
	pHlkMsg pRecvMsg;			/* NTLink Recv  Massage */
	pUnitLocalInfo ld = gUnitLocalInfo;	/* DTA *//* 自ネット番号取得のため追加 */

	pComFins = &(pConvBuf->finsCommand);
	pResFins = &(pConvBuf->finsResponse);
	pRecvMsg = &(pConvBuf->serialResponse);

	/* 中継ネットワーク使用の確認 */
	if (mTestProperty(pComFins->head.gwPci, C_PROPERTY_TO_OTHER_NET) ==
		TRUE) {
		dwRet = NTCS1_SerialtoFINSOther(pComFins, pResFins, pRecvMsg);
	} else if (pComFins->head.finsPci.SNA !=
		ld->pSharedUnitInfo->MyAddr.byNetAddr) {
/*
    if( ( pComFins->head.finsPci.SA1 != NODE_NUMBER ) || ( pComFins->head.finsPci.SA2 != UNIT_NUMBER_RUN ) )
    {
      dwRet = NTCS1_SerialtoFINSOther( pComFins, pResFins, pRecvMsg );
    }
*/
		dwRet = NTCS1_SerialtoFINSOther(pComFins, pResFins, pRecvMsg);
/*<start> 2008.12.16石原 */
	} else if (pComFins->head.finsPci.SA2 == ld->pSharedUnitInfo->UsbAddr.byUnitAddr) {
		dwRet = NTCS1_SerialtoFINSOther(pComFins, pResFins, pRecvMsg);
/*<end> 2008.12.16石原 */
	} else {
		switch (mMakeCommandCode(pComFins->data[0], pComFins->data[1])) {
		case 0x0101:
			/*<V6.70>画面切替高速化対応 2006.09.08  */
			dwRet = NTCS1_SerialtoFINS0101(pComFins, pResFins, pRecvMsg);
			break;
		case 0x0110:
			dwRet = NTCS1_SerialtoFINS0110(pResFins, pRecvMsg);
			break;
		case 0x0111:
			dwRet = NTCS1_SerialtoFINS0111(pResFins, pRecvMsg);
			break;
		case 0x3225:
			dwRet = NTCS1_SerialtoFINS3225(pResFins, pRecvMsg);
			break;
		case 0x0104:
#ifndef CS1_CECOMMAND_FOR_READ
			dwRet = NTCS1_SerialtoFINS0104(pComFins, pResFins, pRecvMsg);
#else
			dwRet = NTCS1_SerialtoFINSOther(pComFins, pResFins, pRecvMsg);
#endif
			break;
		case 0x0102:
		case 0x2301:
			dwRet = NTCS1_SerialtoFINSXXXX(pComFins, pResFins, pRecvMsg);
			break;
#ifdef NB_V1	//暫定 cs1にきまっていても0501コマンドが発行できるように
		case 0x0501:
			dwRet = NTCS1_SerialtoFINS0501(pResFins, pRecvMsg);
			break;
#endif
		default:
			dwRet = NTCS1_SerialtoFINSOther(pComFins, pResFins, pRecvMsg);
			break;
		}
	}
	return dwRet;
}

/************************************************************/
/*  Make FINS 0101 response from NTLink C3 response frame */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
/*<V6.70>画面切替高速化対応 2006.09.08  */
DWORD NTCS1_SerialtoFINS0101(pFinsMsg pComFins,	/* Fins command Massege   */
							 pFinsMsg pResFins,	/* Fins Response Massage  */
							 pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	INT i;
	pNTLinkCS1ResFrameC3 pNTL_ResFrame =
		(pNTLinkCS1ResFrameC3) pRecvMsg->frame[0];
	pFinsPduReadResponse pFins_ResFrame =
		(pFinsPduReadResponse) pResFins->data;
	BYTE *pDist;
	BYTE *pSrce;
	INT Ch_num;
	DWORD dwRet = 0;
	WORD wntlLen;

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
	wntlLen = GETCHANNEL(pNTL_ResFrame->Lengs);
	if (wntlLen) {
		Ch_num = (wntlLen - 2) / 2;
		/*<V6.70>画面切替高速化対応 2006.09.08(↓) */
		if (pComFins->data[2] == 0x01 || pComFins->data[2] == 0x09) {
			for (i = 0; i < Ch_num; i++) {
				if (*pSrce++ & 0x80) {
					*pDist++ = 0x01;
				} else {
					*pDist++ = 0x00;
				}
				pSrce++;
			}
		} else {
			for (i = 0; i < Ch_num; i++) {
				*pDist++ = *pSrce++;
				*pDist++ = *pSrce++;
			}
		}
		/*<V6.70>画面切替高速化対応 2006.09.08(↑) */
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
DWORD NTCS1_SerialtoFINS0104(pFinsMsg pComFins,	/* Fins command Massege   */
							 pFinsMsg pResFins,	/* Fins Response Massage  */
							 pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	INT i;
	pNTLinkCS1ResFrameCX pNTL_ResFrame1 =
		(pNTLinkCS1ResFrameCX) pRecvMsg->frame[0];
	pNTLinkCS1ResFrameC1 pNTL_ResFrame2 =
		(pNTLinkCS1ResFrameC1) pRecvMsg->frame[1];
	pFinsResFrame0110 pFins_ResFrame = (pFinsResFrame0110) pResFins->data;
	pFinsComFrame0110 pFins_Frame = (pFinsComFrame0110) pComFins->data;
	BYTE *pDist;
	BYTE *pSrce;
	pFinsVariable pType;
	DWORD dwRet = 0;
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

	for (i = 0; i < gNTLQQEntryNum; i++) {
		*pDist++ = pType->type;
		if (pType->type == 0x01 || pType->type == 0x09) {
			if (*pSrce++ & 0x80) {
				*pDist++ = 0x01;
			} else {
				*pDist++ = 0x00;
			}
			pSrce++;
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
DWORD NTCS1_SerialtoFINS0110(pFinsMsg pResFins,	/* Fins Response Massage  */
							 pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	int i;
	pNTLinkCS1ResFrameC1 pNTL_ResFrame =
		(pNTLinkCS1ResFrameC1) pRecvMsg->frame[0];
	pFinsResFrame0110 pFins_ResFrame = (pFinsResFrame0110) pResFins->data;
	BYTE *pDist;
	BYTE *pSrce;
	tFinsVariable *pType;
	DWORD dwRet = 0;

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
	if (GETCHANNEL(pNTL_ResFrame->Lengs) != (2 + 2 * gNTLQQEntryNum)) {
		return mMakeFinishCode(MRES_DIS_READ, SRES_NO_TBL);
	}

	pFins_ResFrame->MRES = MRES_OK;
	pFins_ResFrame->SRES = SRES_OK;

  /************************************/
	/*  Read Data Set         */
  /************************************/
	pDist = (BYTE *) pFins_ResFrame->Ch_Value;
	pSrce = pNTL_ResFrame->Data;
	pType = gNTLQQEntryTable;

	for (i = 0; i < gNTLQQEntryNum; i++) {
		*pDist++ = pType->type;
		if (pType->type == 0x01 || pType->type == 0x09) {
			if (*pSrce++ & 0x80) {
				*pDist++ = 0x01;
			} else {
				*pDist++ = 0x00;
			}
			pSrce++;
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
/*  Make FINS 0111 response from NTLink C2 response frame */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTCS1_SerialtoFINS0111(pFinsMsg pResFins,	/* Fins Response Massage  */
							 pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	pNTLinkCS1ResFrameCX pNTL_ResFrame =
		(pNTLinkCS1ResFrameCX) pRecvMsg->frame[0];
	pFinsResFrameXXXX pFins_ResFrame = (pFinsResFrameXXXX) pResFins->data;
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
/*  Make FINS response frame from NTLink response frame   */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTCS1_SerialtoFINSXXXX(pFinsMsg pComFins,	/* Fins command Massege   */
							 pFinsMsg pResFins,	/* Fins Response Massage  */
							 pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	pNTLinkCS1ResFrameCX pNTL_ResFrame =
		(pNTLinkCS1ResFrameCX) pRecvMsg->frame[0];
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
			dwRet = mMakeFinishCode(MRES_DIS_WRITE, SRES_READ_ONLY);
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
DWORD NTCS1_SerialtoFINS3225(pFinsMsg pResFins,	/* Fins Response Massage  */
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

#ifdef NB_V1
/************************************************************/
/*  Make FINS 0501 response from NTLink C2 response frame */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTCS1_SerialtoFINS0501(pFinsMsg pResFins,	/* Fins Response Massage  */
						   pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	INT i;
	INT j;
	pNTLinkCS1ResFrameC2 pNTL_ResFrame =
		(pNTLinkCS1ResFrameC2) pRecvMsg->frame[0];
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
#endif

/************************************************************/
/*  Make FINS response frame from NTLink response frame   */
/*                              */
/*  return : normal : TRUE                  */
/*       error  : FALSE                 */
/************************************************************/
DWORD NTCS1_SerialtoFINSOther(pFinsMsg pComFins,	/* Fins command Massege   */
							  pFinsMsg pResFins,	/* Fins Response Massage  */
							  pHlkMsg pRecvMsg	/* NTLink Receive Massage */
	)
{
	pNTLinkCS1ResFrameCE pNTL_ResFrame =
		(pNTLinkCS1ResFrameCE) pRecvMsg->frame[0];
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
	pResFins->dataSize = pRecvMsg->frameLen[0] - 15;
	memcpy(pResFins->data, pNTL_ResFrame->Data, pResFins->dataSize);
	return dwRet;
}
