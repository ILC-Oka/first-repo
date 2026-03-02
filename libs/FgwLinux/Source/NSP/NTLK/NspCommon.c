/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#include <stddef.h>
#include <stdlib.h>
#ifndef NB_V1
#include <sysglob.h>
#include <types.h>
#endif
#include <time.h>				/*CLOCKS_PER_SEC */

#include <finsgw.h>
#include <FgwConfig.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>
#include <vardata.h>

#include "NspCommon.h"
#include "NtlkCommon.h"
#include "NtlkTrans.h"
#include "nt_conv.h"
#include "errmsg.h"
#ifdef NB_V1
#include "rut.h"
#endif

extern pUnitLocalInfo gUnitLocalInfo;	/* ユニット情報 */

BYTE gUUID[cUUID_SIZE] =
	{ 0x03, 0x7f, 0xAD, 0x20, 0xD0, 0x86, 0x11, 0xD2, 0x99, 0x36, 0x00,
0x20, 0x18, 0x2C, 0x7E, 0x2D };

/* DTA DUAL */
tFinsMsg FinsBuf[FINSBUF_MAX];	/* FINSバッファ */
DWORD dwFinsBufEvent[FINSBUF_MAX];	/* FINSメッセージイベント */
DWORD dwFinsBufIndex = 0;		/* FINSバッファ先頭のインデックス */
DWORD dwFinsBufCount = 0;		/* FINSバッファカウント */
DWORD gdwEvent;

static	int	gSpmaFlag=SPMA_TRANSFER_IS_DISABLED;			/* SPMA(USB)通信中フラグ（0：通常通信） */
void	setSpmaTransferFlag(int flagValue){gSpmaFlag=flagValue;}
int		getSpmaTransferFlag(){return gSpmaFlag;}

/* ローカル関数のプロトタイプ定義 */
/*  ノード情報取得関数 */
static BOOL GetCurrentNodeInfo(pConvertBuffer pConvBuf);
static DWORD FinsOwnCommand(pFinsMsg pComFins, pFinsMsg pResFins);

/*--------------------------------------------------------------------*/
/* Finsメッセージ格納処理                                             */
/*  DTA(NS中継)対応    パソコン---NS---PLC                            */
/*  外部からのFins処理中にRUNがビジーダイアログを出さないように       */
/*  10個分のBufferを設けた。そのBufferへの格納関数。                  */
/*  Bufferサイズを変更するには FINSBUF_MAX を変更する。               */
/*--------------------------------------------------------------------*/
/**
* Finsメッセージを格納します。\n
* Bufferがフルの場合、TRUEを返します。\n
* Bufferに空きがある場合、pFinsMessageをBufferに格納し、FALSEを返します。
*
* @param pFinsMsg pFinsMessage  I:Finsメッセージ
* @param DWORD dwEvent  I:イベント
* @return BOOL
* @see RecvResponseFromApp()
* @see RecvResponseFromRut()
* @see RecvCommandFromRut()
*/
/*--------------------------------------------------------------------*/
BOOL PushFinsCommand(pFinsMsg pFinsMessage, DWORD dwEvent)
{
	DWORD dwDistIndex;

	if (FINSBUF_MAX <= dwFinsBufCount) {	/* バッファフルの場合、TRUE(エラー)RET */
		return (TRUE);
	}

	/* 格納先インデックスを求める */
	dwDistIndex = (dwFinsBufIndex + dwFinsBufCount) % FINSBUF_MAX;

	/* カウント更新 */
	dwFinsBufCount++;

	/* バッファに格納 */
	memcpy(&FinsBuf[dwDistIndex], pFinsMessage, sizeof(tFinsMsg));
	dwFinsBufEvent[dwDistIndex] = dwEvent;

	return (FALSE);
}

/*--------------------------------------------------------------------*/
/* Finsメッセージ取り出し処理                                         */
/*  DTA(NS中継)対応    パソコン---NS---PLC                            */
/*  外部からのFins処理中にRUNがビジーダイアログを出さないように       */
/*  10個分のBufferを設けた。そのBufferからの取り出し関数。            */
/*  Bufferサイズを変更するには FINSBUF_MAX を変更する。               */
/*--------------------------------------------------------------------*/
/**
* Finsメッセージを取り出します。\n
* Bufferが空の場合、TRUEを返します。\n
* BufferにFinsメッセージがある場合、pFinsMessageにBuffer内のFinsメッセージをコピーし、FALSEを返します。
*
* @param pFinsMsg pFinsMessage  I:Finsメッセージ
* @param DWORD *dwEvent  I:イベント
* @return BOOL
* @see RecvCommandFromApp()
* @see RecvResponseFromApp()
*/
/*--------------------------------------------------------------------*/
BOOL PopFinsCommand(pFinsMsg pFinsMessage, DWORD * dwEvent)
{
	if (0 == dwFinsBufCount) {	/* バッファなしの場合、TRUE RET */
		return (TRUE);
	}

	/* バッファから取り出し */
	memcpy(pFinsMessage, &FinsBuf[dwFinsBufIndex], sizeof(tFinsMsg));
	*dwEvent = dwFinsBufEvent[dwFinsBufIndex];

	dwFinsBufIndex = (dwFinsBufIndex + 1) % FINSBUF_MAX;

	/* カウント更新 */
	dwFinsBufCount--;

	return (FALSE);
}

/*************************************************************
 *  送受信用データ領域(一時記憶エリア)のクリア
 **************************************************************/
void ClearConvertBuffer(pConvertBuffer pConvBuf, int nArea)
{
	if (nArea & cFINSCOMMAND_BACKUP)
		memset((char *) &(pConvBuf->finsCommand), 0, sizeof(tFinsMsg));
	if (nArea & cFINSRESPONSE_BACKUP)
		memset((char *) &(pConvBuf->finsResponse), 0, sizeof(tFinsMsg));
	if (nArea & cSERIALCOMMAND_BACKUP)
		memset((char *) &(pConvBuf->serialCommand), 0, sizeof(tHlkMsg));
	if (nArea & cSERIALRESPONSE_BACKUP)
		memset((char *) &(pConvBuf->serialResponse), 0, sizeof(tHlkMsg));
}

/*************************************************************
 *  Finsコマンドデータ領域(一時記憶エリア)の設定
 **************************************************************/
void SetFinsCommand(pConvertBuffer pConvBuf, pFinsMsg pComFins)
{
	memcpy(&(pConvBuf->finsCommand), pComFins, sizeof(tFinsMsg));
}

/*************************************************************
 *  送信中フラグの設定
 **************************************************************/
void SetDuringSend(BOOL flag	/* TRUE:送信中 FALSE:送信中でない */
	)
{
	gUnitLocalInfo->pSharedUnitInfo->trans = flag;
}

/*************************************************************
 *  送信中フラグの取得
 **************************************************************/
BOOL GetDuringSend()
{
	/* TRUE:送信中   FALSE:送信中でない */
	return gUnitLocalInfo->pSharedUnitInfo->trans;
}

/****************************************************************************
 *  Appからのコマンド受信
 ****************************************************************************/
DWORD RecvCommandFromApp(pConvertBuffer pConvBuf)
{
	tFinsMsg RecvFins;			/* 受信バッファ     */
	tFinsMsg SendFins;			/* 送信バッファ     */
	BOOL bLoop = FALSE;			/* ループ条件     */
	DWORD dwEvent;				/* イベント変数(受信した際のイベント) */
#ifndef NB_V1	//暫定
	glob_buff ticksBuf;			/* コマンド発行時のTicksを格納      */
#endif
	BOOL bNeedResponse;			/* レスポンス必要 / 不必要判定フラグ  */
	BOOL bRet;
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;

	while (bLoop == FALSE) {
		/* メッセージ格納エリアの初期化 */
		RecvFins.dataSize = 0;
		SendFins.dataSize = 0;

		/* バッファ格納メッセージがあれば、取り出す。無ければ、通常受信処理 *//* DTA DUAL */
		if (PopFinsCommand(&RecvFins, &dwEvent)) {
			dwEvent = FinsReceiver(&RecvFins, INFINITE);	/* Appからのコマンド要求を期待 */
		}
		gdwEvent = dwEvent;
		DBG_LOGP(("Ntlk: RecvCommandFromApp 1 dwEvent=%d\n", dwEvent));
		switch (dwEvent) {
		case cEVENT_OWN_COMMAND:	/* 自宛てコマンド */
			/* 自宛てコマンド処理 */
			dwEvent = FinsOwnCommand(&RecvFins, &SendFins);
			if (dwEvent == cEVENT_OWN_COMMAND_3225_CONNECTED) {	/* 再接続通知 */
				bLoop = TRUE;
			}
			/* DTA 追加ここから */
			if (dwEvent == cEVENT_OWN_COMMAND_3225_TEAGE) {	/* DTA 手上げトークン受信の場合 */
				bLoop = TRUE;
			}
			/* DTA 追加ここまで */

#ifndef NB_V1	//暫定
			if (_os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) == 0) {	/* 外部へのコマンド発行時のTicksを格納 */
				sd->startTicks = ticksBuf.lng;
			} else {
				sd->startTicks = 0;
			}
#endif
			break;

		case cEVENT_OTHER_COMMAND:	/* 他宛てコマンド */
			ClearConvertBuffer(pConvBuf, cALL_BACKUP);	/* レスポンス生成時に使用するためコマンドを待避 */
			SetFinsCommand(pConvBuf, &RecvFins);
			bRet = GetCurrentNodeInfo(pConvBuf);	/* 送信先のノード情報取得 */
			DBG_LOGP(("Ntlk: RecvCommandFromApp 2 bRet=%d\n", bRet));
			if (bRet == TRUE) {
				sd->retryCnt = 0;	/* リトライ回数の初期化 */
				sd->retryCnt2 = 0;	/* リトライ回数の初期化 */
#ifndef NB_V1	//暫定
				if (_os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) == 0) {	/* 外部へのコマンド発行時のTicksを格納 */
					sd->startTicks = ticksBuf.lng;
				} else {
					sd->startTicks = 0;
				}
#endif
				/* 送信中とする */
				SetDuringSend(TRUE);
				bLoop = TRUE;	/* 次の状態遷移(Fins → Serial変換)へ */
			} else {
				bNeedResponse = mIsNeedResponse(&(RecvFins.head));	/* レスポンス必要 / 不必要確認 */
				if (bNeedResponse == TRUE) {
					/* 相手ノードネットワーク未加入レスポンス生成 */
					MakeResponseHeader(&RecvFins, &SendFins, mMakeFinishCode(MRES_OTHER_ERR, SRES_YOU_NOT_ADD));	/* 0x0201 */
					/* Fins送信 */
					Fins_sendData(sd->hFinsReceiver, &(SendFins.head),
								  SendFins.data, SendFins.dataSize);
					/* (※)Appへのエラーレスポンス送信エラーの場合、Appからの受信待ちとする */
				}
			}
			break;
		case cEVENT_RECV_SIGNAL:	/* シグナル発生 */
			bLoop = TRUE;
			break;
		default:				/* その他は、無処理 */
			break;
		}
	}
	return dwEvent;
}

/****************************************************************************
 *  Appからのレスポンス受信
 *   受け取り終わるまで、手上げトークンに対し、パスを返す
 *   受け取り終わると、次に来た手上げトークンに対し、レスポンスを返す
 ****************************************************************************/
/* DTA */
DWORD RecvResponseFromApp(void)
{
	tFinsMsg RecvFins;			/* 受信バッファ     */
	tFinsMsg SendFins;			/* 送信バッファ     */
	tFinsMsg SendMsg;			/* NTLレスポンス送信バッファ */
	BOOL bLoop = FALSE;			/* ループ条件     */
	DWORD dwEvent;				/* イベント変数(受信した際のイベント) */
#ifndef NB_V1	//暫定
	glob_buff ticksBuf;			/* コマンド発行時のTicksを格納      */
#endif
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	BYTE PassData = 0xF1;
	DWORD passCount;
	BOOL bRecvResponse;
	BOOL bNeedResponse;			/* レスポンス必要 / 不必要判定フラグ  */

	bRecvResponse = FALSE;
	passCount = 256;

	while (bLoop == FALSE) {
		RecvFins.dataSize = 0;	/* メッセージ格納エリアの初期化 */
		SendFins.dataSize = 0;	/* メッセージ格納エリアの初期化 */

		/* バッファ格納メッセージがあれば、取り出す。無ければ、通常受信処理 *//* DTA DUAL */
/*  if(PopFinsCommand( &RecvFins , &dwEvent)){*/
		dwEvent = FinsReceiver(&RecvFins, INFINITE);	/* Appからのコマンド要求を期待 */
/*  }*/

		switch (dwEvent) {
		case cEVENT_OWN_COMMAND:	/* 自宛てコマンド */

			dwEvent = FinsOwnCommand(&RecvFins, &SendFins);	/* 自宛てコマンド処理 */
			if (dwEvent == cEVENT_OWN_COMMAND_3225_CONNECTED) {	/* 再接続通知 */
				bLoop = TRUE;
			}
#ifndef NB_V1	//暫定 手あげトークン関連は保留
			/* DTA 追加ここから */
			if (dwEvent == cEVENT_OWN_COMMAND_3225_TEAGE) {	/* DTA */
				/* 手上げトークン受信の場合 */
				if (bRecvResponse == TRUE) {	/* レスポンスを送信する準備ができている場合、レスポンスをRUTへ送信する */
					SendCommandToRut(FALSE, cRUT_DISPID_NTLKWRITE, SendMsg.data, SendMsg.dataSize);	/*レスポンスを返す */
					SetComStatParity(sd, cRUT_PARITY_EVEN, cRUTNTLKMODESET_ERRORHANDLINGOFF);	/*パリティを戻す */

					bLoop = TRUE;
				} else {
					if (--passCount > 0) {
						SendCommandToRut(FALSE, cRUT_DISPID_NTLKWRITE, &PassData, 1);	/*パスを返す */
						SetComStatParity(sd, cRUT_PARITY_EVEN, cRUTNTLKMODESET_ERRORHANDLINGOFF);	/*パリティを戻す */
#ifndef NB_V1	//暫定
						/*タイムアウトの時間を延長する */
						if (_os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) == 0) {	/* 外部へのコマンド発行時のTicksを格納 */
							sd->startTicks = ticksBuf.lng;
						} else {
							sd->startTicks = 0;
						}
#endif
					} else {
						bLoop = TRUE;
					}
				}

			}
			/* DTA ここまで */
#endif

			break;

		case cEVENT_OWN_RESPONSE:	/* 自宛てレスポンス */
			/* FINSコマンドのアドレス情報を戻す */
			RecvFins.head.finsPci.DNA = sd->Tsrc.byNetAddr;
			RecvFins.head.finsPci.DA1 = sd->Tsrc.byNodeAddr;
			RecvFins.head.finsPci.DA2 = sd->Tsrc.byUnitAddr;
			RecvFins.head.finsPci.SNA = sd->Tdst.byNetAddr;
			RecvFins.head.finsPci.SA1 = sd->Tdst.byNodeAddr;
			RecvFins.head.finsPci.SA2 = sd->Tdst.byUnitAddr;

			/* 上位アプリからのレスポンスをFINSからNTリンクに変換 */
			NTCS1_TFINStoSerial(&RecvFins, &SendMsg);
			bRecvResponse = TRUE;
			break;

		case cEVENT_OTHER_COMMAND:
			/* RUTからのレスポンスで無い場合、レシーブメッセージをバッファに格納する *//* DTA DUAL */
			if (PushFinsCommand(&RecvFins, dwEvent)) {
				/* TRUE リターンのとき、格納失敗、ビジーを返信する */
				bNeedResponse = mIsNeedResponse(&(RecvFins.head));	/* レスポンス必要 / 不必要確認 */
				if (bNeedResponse == TRUE) {
					MakeResponseHeader(&RecvFins, &SendFins, mMakeFinishCode(MRES_OTHER_ERR, SRES_BUF_BUSY));	/* ビジーレスポンス生成 */
					Fins_sendData(sd->hFinsReceiver, &(SendFins.head), SendFins.data, SendFins.dataSize);	/* Fins送信 */
				}
			}
			break;

		case cEVENT_RECV_SIGNAL:	/* シグナル発生 */
			bLoop = TRUE;
			break;

		default:				/* その他は、無処理 */
			break;
		}
	}
	return dwEvent;
}

/****************************************************************************
 *  Appへレスポンス送信
 ****************************************************************************/
int SendResponseToApp(pConvertBuffer pConvBuf)
{
	BOOL bNeedResponse;			/* レスポンス必要 / 不必要判定フラグ */
	int nRet = 0;
	pFinsMsg pResFins = &pConvBuf->finsResponse;
	pFinsMsg pComFins = &pConvBuf->finsCommand;
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;

	/* レスポンス必要 / 不必要確認 */
	bNeedResponse = mIsNeedResponse(&(pComFins->head));
	if (bNeedResponse == TRUE) {
		/* Finsレスポンスの送信 */
		nRet =
			Fins_sendData(sd->hFinsReceiver, &(pResFins->head),
						  pResFins->data, pResFins->dataSize);
		if (nRet != pResFins->dataSize) {
			nRet = -1;			/* 送信サイズが一致しない場合、エラーとする */
		}
	}

	/* 一時待避用バッファのクリア */
	ClearConvertBuffer(pConvBuf, cALL_BACKUP);

	/* 送信中解除 */
	SetDuringSend(FALSE);
	return nRet;
}

/****************************************************************************
 *  Appへコマンド送信
 ****************************************************************************/
/* DTA */
int SendCommandToApp(pFinsMsg pComFins)
{
	int nRet = 0;
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;

	/* 編集前のFINSアドレス情報を保存する */
	sd->Tdst.byNetAddr = pComFins->head.finsPci.DNA;
	sd->Tdst.byNodeAddr = pComFins->head.finsPci.DA1;
	sd->Tdst.byUnitAddr = pComFins->head.finsPci.DA2;
	sd->Tsrc.byNetAddr = pComFins->head.finsPci.SNA;
	sd->Tsrc.byNodeAddr = pComFins->head.finsPci.SA1;
	sd->Tsrc.byUnitAddr = pComFins->head.finsPci.SA2;

#ifdef DEBUG_PRINT_DTA
	printf("手上げ→変換前(%d,%d,%d)NTLK(%d,%d,%d)\n",
		   pComFins->head.finsPci.DNA, pComFins->head.finsPci.DA1,
		   pComFins->head.finsPci.DA2, pComFins->head.finsPci.SNA,
		   pComFins->head.finsPci.SA1, pComFins->head.finsPci.SA2);
#endif

	/* 発行先をNS内部ユニット宛にする */
	pComFins->head.finsPci.DNA = 0;
	pComFins->head.finsPci.DA1 = 0;
	/* 発行元をNTLKにする */
	pComFins->head.finsPci.SNA = sd->MyAddr.byNetAddr;
	pComFins->head.finsPci.SA1 = sd->MyAddr.byNodeAddr;
	pComFins->head.finsPci.SA2 = sd->MyAddr.byUnitAddr;

#ifdef DEBUG_PRINT_DTA
	printf("手上げ→App 宛(%d,%d,%d)NTLK(%d,%d,%d)\n",
		   pComFins->head.finsPci.DNA, pComFins->head.finsPci.DA1,
		   pComFins->head.finsPci.DA2, pComFins->head.finsPci.SNA,
		   pComFins->head.finsPci.SA1, pComFins->head.finsPci.SA2);
#endif

	/* Finsコマンドの送信 */
	nRet =
		Fins_sendData(sd->hFinsReceiver, &(pComFins->head), pComFins->data,
					  pComFins->dataSize);
	if (nRet != pComFins->dataSize) {
		nRet = -1;				/* 送信サイズが一致しない場合、エラーとする */
	}

	/* 一時待避用バッファのクリア */
/*  ClearConvertBuffer( pConvBuf, cALL_BACKUP ); */

	return nRet;
}

/****************************************************************************
 *  RUTへコマンド送信
 ****************************************************************************/
int SendCommandToRut(BYTE sendType,	/* レスポンス要ならTRUEにする */
					 int commandType, BYTE * inputBuffer, size_t inputSize)
{
	int nRet;
	tFinsMsg ComFins;
	tFinsPduExecuteMethodCommand *CmdBuf;
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;

	/* RUTに対するコマンド生成(3225コマンドのヘッダ生成) */
	CmdBuf = (tFinsPduExecuteMethodCommand *) (ComFins.data);
	CmdBuf->code.MRC = 0x32;
	CmdBuf->code.SRC = 0x25;
	memcpy(CmdBuf->uuid, gUUID, cUUID_SIZE);
	mDwordToBytearray((BYTE *) & CmdBuf->dispId, commandType);
	ComFins.dataSize = 22;

	if (inputSize) {
		memcpy(CmdBuf->args, inputBuffer, inputSize);
		ComFins.dataSize += inputSize;
	}

	if (sendType == FALSE) {
		sendType =
			C_FINS_PCI_ICF_USE_BRIDGE | C_FINS_PCI_ICF_NO_ACK_RESPONSE;
	} else {
		sendType = C_FINS_PCI_ICF_USE_BRIDGE;
	}

	/* Finsヘッダの生成 */
	FinsHead_compose(&(ComFins.head), sendType, &sd->RutAddr, -1);
	ComFins.head.finsPci.SNA = sd->MyAddr.byNetAddr;
	ComFins.head.finsPci.SA1 = sd->MyAddr.byNodeAddr;
	ComFins.head.finsPci.SA2 = sd->MyAddr.byUnitAddr;
	/* Finsコマンド送信 */
	nRet =
		Fins_sendData(sd->hFinsReceiver, &(ComFins.head), ComFins.data,
					  ComFins.dataSize);
	if (nRet != ComFins.dataSize) {
		nRet = -1;				/* 送信サイズが一致しない場合、エラーとする */
	}
	return nRet;
}

/****************************************************************************
 *  RUTへレスポンス送信
 ****************************************************************************/
/* DTA */
int SendResponseToRut(BYTE sendType,
					  int commandType,
					  BYTE * inputBuffer, size_t inputSize)
{
	int nRet;
	tFinsMsg ComFins;
	tFinsPduExecuteMethodCommand *CmdBuf;
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;

	/* RUTに対するコマンド生成(3225コマンドのヘッダ生成) */
	CmdBuf = (tFinsPduExecuteMethodCommand *) (ComFins.data);
	CmdBuf->code.MRC = 0x32;
	CmdBuf->code.SRC = 0x25;
	memcpy(CmdBuf->uuid, gUUID, cUUID_SIZE);
	mDwordToBytearray((BYTE *) & CmdBuf->dispId, commandType);
	ComFins.dataSize = 22;

	if (inputSize) {
		memcpy(CmdBuf->args, inputBuffer, inputSize);
		ComFins.dataSize += inputSize;
	}

	/* Finsヘッダの生成 */
	FinsHead_compose(&(ComFins.head), sendType, &sd->RutAddr, -1);
	ComFins.head.finsPci.SNA = sd->MyAddr.byNetAddr;
	ComFins.head.finsPci.SA1 = sd->MyAddr.byNodeAddr;
	ComFins.head.finsPci.SA2 = sd->MyAddr.byUnitAddr;
	/* Finsコマンド送信 */
	nRet =
		Fins_sendData(sd->hFinsReceiver, &(ComFins.head), ComFins.data,
					  ComFins.dataSize);
	if (nRet != ComFins.dataSize) {
		nRet = -1;				/* 送信サイズが一致しない場合、エラーとする */
	}
	return nRet;
}

/****************************************************************************
 *  RUTからのレスポンス受信
 ****************************************************************************/
DWORD RecvResponseFromRut(int commandType,
						  BYTE * outputBuffer, size_t outputSize)
{
	tFinsMsg RecvFins;			/* 受信バッファ */
	tFinsMsg SendFins;			/* 送信バッファ */
	BOOL bLoop = FALSE;			/* ループ条件 */
	DWORD dwEvent;				/* イベント変数(受信した際のイベント) */
	BOOL bNeedResponse;			/* レスポンス必要 / 不必要判定フラグ  */
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;

	while (bLoop == FALSE) {
		/* メッセージ格納エリアの初期化 */
		RecvFins.dataSize = 0;
		SendFins.dataSize = 0;

		/* RUTからのレスポンス待ち                */
		/* CONNECT, DISCONNECT, COMMPARAMのレスポンスを期待 */
		dwEvent = FinsReceiver(&RecvFins, sd->timeOut);
		switch (dwEvent) {
		case cEVENT_OWN_COMMAND:
			dwEvent = FinsOwnCommand(&RecvFins, &SendFins);
			if (dwEvent == cEVENT_OWN_COMMAND_3225_CONNECTED) {	/* 再接続通知 */
				bLoop = TRUE;
			}
			break;
		case cEVENT_OWN_RESPONSE:
			dwEvent =
				FinsOwnResponse(&RecvFins, commandType, outputBuffer,
								outputSize);
			bLoop = TRUE;
			break;
		case cEVENT_OTHER_COMMAND:

			/* RUTからのレスポンスで無い場合、レシーブメッセージをバッファに格納する *//* DTA DUAL */
			if (PushFinsCommand(&RecvFins, dwEvent)) {
				/* TRUE リターンのとき、格納失敗、ビジーを返信する */
				bNeedResponse = mIsNeedResponse(&(RecvFins.head));	/* レスポンス必要 / 不必要確認 */
				if (bNeedResponse == TRUE) {
					MakeResponseHeader(&RecvFins, &SendFins, mMakeFinishCode(MRES_OTHER_ERR, SRES_BUF_BUSY));	/* ビジーレスポンス生成 */
					Fins_sendData(sd->hFinsReceiver, &(SendFins.head), SendFins.data, SendFins.dataSize);	/* Fins送信 */
				}
			}
			break;

		case cEVENT_RECV_TIMEOUT:
		case cEVENT_RECV_SIGNAL:
			bLoop = TRUE;
			break;
		default:				/* その他は、無処理 */
			break;
		}
	}
	return dwEvent;
}

/****************************************************************************
 *  RUTからのコマンド受信
 ****************************************************************************/
DWORD RecvCommandFromRut(DWORD dwTimeOut	/* タイムアウト値(ms) */
	)
{
	tFinsMsg RecvFins;			/* 受信バッファ */
	tFinsMsg SendFins;			/* 送信バッファ */
	BOOL bLoop = FALSE;			/* ループ条件 */
#ifndef NB_V1	//暫定
	glob_buff ticksBuf;			/* 現在のTicksを格納      */
#endif
	DWORD dwRutTime;			/* RUT間のタイムアウト値(ms)  */
	DWORD dwEvent;				/* イベント変数(受信した際のイベント) */
	BOOL bNeedResponse;			/* レスポンス必要 / 不必要判定フラグ  */
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;

	while (bLoop == FALSE) {
		/* メッセージ格納エリアの初期化 */
		RecvFins.dataSize = 0;
		SendFins.dataSize = 0;

#ifndef NB_V1	//暫定
		/* 外部へのコマンド発行時からの経過Ticksでタイムアウトを判断 */
		if ((_os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) != 0)
			|| (sd->startTicks == 0)) {
			dwRutTime = dwTimeOut;
		} else {
			dwRutTime =
				(ticksBuf.lng - sd->startTicks) / CLOCKS_PER_SEC * 1000;
			if (dwRutTime >= dwTimeOut) {
				return cEVENT_RECV_TIMEOUT;
			} else {
				dwRutTime = dwTimeOut - dwRutTime;
			}
		}
#else
		dwRutTime = dwTimeOut;
#endif
		/* RUTからのコマンド待ち */
		/* SERIAL受信(WRITEコマンド)を期待  */
		dwEvent = FinsReceiver(&RecvFins, dwRutTime);
		switch (dwEvent) {
		case cEVENT_OWN_COMMAND:
			dwEvent = FinsOwnCommand(&RecvFins, &SendFins);
			if ((dwEvent == cEVENT_OWN_COMMAND_3225_CONNECTED)	/* 再接続通知 */
				||(dwEvent == cEVENT_OWN_COMMAND_3225_WRITE)	/* Write要求  */
				||(dwEvent == cEVENT_OWN_COMMAND_3225_ERRORINFO)) {	/* Error通知  */
				bLoop = TRUE;
			}
			break;
		case cEVENT_OTHER_COMMAND:
			/* RUTからのレスポンスで無い場合、レシーブメッセージをバッファに格納する *//* DTA DUAL */
			if (PushFinsCommand(&RecvFins, dwEvent)) {
				/* TRUE リターンのとき、格納失敗、ビジーを返信する */
				bNeedResponse = mIsNeedResponse(&(RecvFins.head));	/* レスポンス必要 / 不必要確認 */
				if (bNeedResponse == TRUE) {
					MakeResponseHeader(&RecvFins, &SendFins, mMakeFinishCode(MRES_OTHER_ERR, SRES_BUF_BUSY));	/* ビジーレスポンス生成 */
					Fins_sendData(sd->hFinsReceiver, &(SendFins.head), SendFins.data, SendFins.dataSize);	/* Fins送信 */
				}
			}
			break;
		case cEVENT_RECV_TIMEOUT:
		case cEVENT_RECV_SIGNAL:
			bLoop = TRUE;
			break;
		default:				/* その他は、無処理 */
			break;
		}
	}
	return dwEvent;
}

/*--------------------------------------------------------------------*/
/*  FinsReceiver(Finsを受信し、その内容を返す)                        */
/*--------------------------------------------------------------------*/
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>機能概要</td>  <td>Finsを受信し、その内容を返す。</td></tr>
*   <tr><td>コール関数</td><td>Fins_receiveData(),Fins_IsOwnMessage(),mIsFinsCommand()</td></tr>
* </table>
*
* @param pFinsMsg pRecvFins  I:Finsメッセージ
* @param DWORD dwTimeOut  I:タイムアウト値
* @return DWORD dwEvent\n
*         cEVENT_OWN_COMMAND    : 自宛てコマンド受信
*         cEVENT_OWN_RESPONSE   : 自宛てレスポンス受信
*         cEVENT_OTHER_COMMAND  : 他宛てコマンド受信
*         cEVENT_OTHER_RESPONSE : 他宛てレスポンス受信
*         cEVENT_RECV_TIMEOUT   : タイムアウト受信
*         cEVENT_RECV_SIGNAL    : シグナル受信
*
* @see Fins_receiveData()
* @see Fins_IsOwnMessage()
* @see mIsFinsCommand()
*/
/*--------------------------------------------------------------------*/
DWORD FinsReceiver(pFinsMsg pRecvFins, DWORD dwTimeOut)
{
	DWORD dwEvent = 0;
	BOOL bOwn = FALSE;
	BOOL bCommand = FALSE;
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;

	pRecvFins->dataSize =
		Fins_receiveData(sd->hFinsReceiver, &(pRecvFins->head),
						 pRecvFins->data, sizeof(pRecvFins->data),
						 dwTimeOut);
	sd->bSendUnitNo = pRecvFins->head.finsPci.SA2;
	/* シグナル発生確認 */
	if (sd->signalOccurred == TRUE) {
		dwEvent = cEVENT_RECV_SIGNAL;
		sd->signalOccurred = FALSE;
	} else {
		if (pRecvFins->dataSize > 0) {
			switch (pRecvFins->head.gwPci.usProtoType) {
			case C_PROTOCOL_FINS:
				bOwn =
					Fins_IsOwnMessage(sd->hFinsReceiver,
									  &(pRecvFins->head));
				bCommand = mIsFinsCommand(&(pRecvFins->head));
				if ((bOwn == TRUE) && (bCommand == TRUE)) {
					dwEvent = cEVENT_OWN_COMMAND;
				}
				if ((bOwn == TRUE) && (bCommand == FALSE)) {
					dwEvent = cEVENT_OWN_RESPONSE;
				}
				if ((bOwn == FALSE) && (bCommand == TRUE)) {
					dwEvent = cEVENT_OTHER_COMMAND;
				}
				if ((bOwn == FALSE) && (bCommand == FALSE)) {
					dwEvent = cEVENT_OTHER_RESPONSE;
				}
				break;
			default:
				break;
			}
		} else {
			/* タイムアウト発生 */
			dwEvent = cEVENT_RECV_TIMEOUT;
		}
	}
	return dwEvent;
}

/****************************************************************************
 *  自宛てコマンド受信処理
 * 戻り値 : TRUE  : 送信必要(自宛てコマンド)
 *          FALSE : 送信不要(自宛てレスポンス)
 * レスポンスが必要かを判断mIsNeedResponse()
 * コマンドコード0501、0801、3225を判断
 ****************************************************************************/
static DWORD FinsOwnCommand(pFinsMsg pComFins, pFinsMsg pResFins)
{
	BYTE *command = pComFins->data;
	DWORD dwEvent = 0;			/* 完了処理内容 */
	BOOL bNeedResponse = FALSE;
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(sd->ComResBuf);

	/* レスポンス必要 / 不必要確認 */
	bNeedResponse = mIsNeedResponse(&(pComFins->head));

	switch (mMakeCommandCode(command[0], command[1])) {
	case 0x0501:				/* Appからの受信 */
		dwEvent = ControllerInfo(pComFins, pResFins);
		break;
	case 0x0801:				/* Appからの受信 */
		dwEvent = EchoBack(pComFins, pResFins);
		break;
	case 0x3225:				/* RUTからの受信 */
		dwEvent = InterfaceMethod(pComFins, pConvBuf, pResFins);	/* DTA 手上げトークン受信処理はここ */
		break;
	default:
		pResFins->dataSize =
			FgwMsgManip_makeResponse(pComFins->data, pResFins->data,
									 MRES_NO_DEF_ERR, SRES_NO_DEF_COM);
		break;
	}

	if (bNeedResponse == TRUE) {
		/* レスポンス生成 */
		FinsHead_composeResponse(&(pComFins->head), &(pComFins->head));
		memcpy(&(pResFins->head), &(pComFins->head), sizeof(FINSHEAD));
		if (pResFins->head.finsPci.SA1 == C_FINS_PCI_DA1_BROADCAST) {
			pResFins->head.finsPci.SA1 = sd->MyAddr.byNodeAddr;
		}
		/* FINS送信 */
		Fins_sendData(sd->hFinsReceiver, &(pResFins->head),
						pResFins->data, pResFins->dataSize);
		/* (※)Appへの正常レスポンス(0501,0801)送信エラーの場合、現在の処理を継続する */
	}
	return dwEvent;
}

/****************************************************************************
 *  自宛てレスポンス処理
 * 戻り値 : cEVENT_OWN_RESPONSE_SUCCESS  : 正常レスポンス
 *          cEVENT_OWN_RESPONSE_ERROR    : 異常レスポンス
 ****************************************************************************/
DWORD FinsOwnResponse(pFinsMsg pRecvFins,
					  int commandType,
					  BYTE * outputBuffer, size_t outputSize)
{
	tFinsPduExecuteMethodResponse *ResBuf;
	DWORD dwEvent = cEVENT_OWN_RESPONSE_ERROR;	/* 完了処理内容 */
	DWORD dwDispID;

	ResBuf = (tFinsPduExecuteMethodResponse *) (pRecvFins->data);
	/* RUTからのレスポンスであるかの確認 */
	if ((ResBuf->code.command.MRC == 0x32)
		&& (ResBuf->code.command.SRC == 0x25)) {
		/* 正常確認 */
		if ((ResBuf->code.MRES == 0x00) && (ResBuf->code.SRES == 0x00)) {
			/* ステータス確認 */
			if ((GETCHANNEL(ResBuf->status.status1) == 0x00)
				&& (GETCHANNEL(ResBuf->status.status2) == 0x00)) {
				/* UUID確認 */
				if (memcmp(ResBuf->uuid, gUUID, cUUID_SIZE) == 0) {
					mBytearrayToDword(&dwDispID,
									  (BYTE *) & ResBuf->dispId);
					/* 送信したコマンドに対するレスポンスであるかの確認 */
					if (dwDispID == commandType) {
						dwEvent = cEVENT_OWN_RESPONSE_SUCCESS;
						if (outputSize) {
							memcpy(outputBuffer, ResBuf->args, outputSize);
						}
					}
				}
			}
		}
	}
	return dwEvent;
}

/****************************************************************************
 *  RUTへの送信データ書込関数
 *  (※)msg → frameへ格納する。
 ****************************************************************************/
void WriteSendSerialData(pHlkMsg pSerialMsg)
{
	DWORD dwIndex;
	DWORD dwTotalLen;

	/* 現在格納されているフレーム数の取得 */
	dwIndex = pSerialMsg->frameCount;

	/* 送信コマンド長の取得(ターミネータまで含む) */
	dwTotalLen = pSerialMsg->msgLen;
	if (dwIndex < cFRAME_MAX) {
		pSerialMsg->frameLen[dwIndex] = dwTotalLen;	/* 送信コマンド長の格納 */
		/* 送信コマンドの格納 */
		memcpy(pSerialMsg->frame[dwIndex], pSerialMsg->msg, dwTotalLen);
// #ifdef NB_V1
// 		rut_clr_rspLenN();
// 		rut_sendN(dwTotalLen, pSerialMsg->frame[dwIndex]);
// #endif
		pSerialMsg->frameCount = ++dwIndex;	/* 送信コマンド数のインクリメント */
	}

	/* メッセージバッファのクリア */
	memset(pSerialMsg->msg, 0, pSerialMsg->msgLen);
	pSerialMsg->msgLen = 0;
}

/****************************************************************************/
/*  RUTからの受信データ書込関数                       */
/****************************************************************************/
void WriteRecvSerialData(pConvertBuffer pConvBuf,
							BYTE * recvData, size_t size)
{
	DWORD dwIndex;

	/* 格納済メッセージ長の取得 */
	dwIndex = pConvBuf->serialResponse.msgLen;

	/* 格納済メッセージの直後に連結 */
	memcpy(&pConvBuf->serialResponse.msg[dwIndex], recvData, size);

	/* メッセージ長の更新 */
	pConvBuf->serialResponse.msgLen = dwIndex + size;
}

/*************************************************************
 *  ノード情報の取得
 **************************************************************/
static BOOL GetCurrentNodeInfo(pConvertBuffer pConvBuf)
{
	NODEID nodeId;				/* 送信先ノードアドレス */
	LPFINSHEAD pHead;			/* FINSヘッダ */
	BYTE byCnt;
	BOOL bRet = FALSE;
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pNodeInfo nodep = (pNodeInfo) & (sd->NodeInfo[0]);
#ifdef __FGW_LOG_REPORT__
	int i = 0;
#endif

	/* 送信先ノードアドレスの格納(中継の場合、中継ノードアドレスを取得) */
	pHead = &pConvBuf->finsCommand.head;
	nodeId =
		mTestProperty(pHead->gwPci,
					  C_PROPERTY_TO_OTHER_NET) ? pHead->gwPci.u.relay.
		byNodeAddr : pHead->finsPci.DA1;

	for (byCnt = 0; byCnt < sd->nodeNum; byCnt++, nodep++) {
		if (nodep->finsNode == nodeId) {
			pConvBuf->nodep = nodep;
			bRet = TRUE;
#ifdef __FGW_LOG_REPORT__
			if (++i > 1) {
				FgwLog_report(ld->hLog, LOG_WARNING, WarnNodeDuplicate,
							  gLogForms, NULL, 0, ld->cUnitProcName,
							  nodep->finsNode);
			}
#endif
		}
	}
	return bRet;
}

/****************************************************************************
 *  レスポンス生成
 ****************************************************************************/
void MakeResponseHeader(pFinsMsg pComFins,
						pFinsMsg pResFins, DWORD dwEndCode)
{
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;

	if (dwEndCode) {
		/* 異常レスポンス生成 */
		pResFins->data[0] = pComFins->data[0];	/* MRC */
		pResFins->data[1] = pComFins->data[1];	/* SRC */
		/* データ長を格納 */
		pResFins->dataSize =
			FgwMsgManip_makeResponse2(pResFins->data, pResFins->data,
									  dwEndCode);
		/* 中継異常時の処理 */
		if (MRES_BIT_RELAYERROR & HIWORD(dwEndCode)) {
			pResFins->data[4] = sd->MyAddr.byNetAddr;
			pResFins->data[5] = sd->MyAddr.byNodeAddr;
			pResFins->dataSize += 2;
		}
	}
	FinsHead_composeResponse(&(pComFins->head), &(pComFins->head));
	memcpy(&(pResFins->head), &(pComFins->head), sizeof(FINSHEAD));
	if (mIsBroadcast(&pResFins->head)) {
		pResFins->head.finsPci.SA1 = sd->MyAddr.byNodeAddr;
	}
}

#ifdef __FGW_DETAIL_MESSAGE__
/****************************************************************************
 *  バッファダンプ
 ****************************************************************************/
void dispBufDump(BYTE * buf, int len)
{
	BYTE c;
	int i, j;

	puts("ADDR  0  1  2  3  4  5  6  7   8  9  A  B  C  D  E  F      ASCII");
	puts("-----------------------------------------------------------------------");
	for (i = 0; i < len; i += 16) {
		printf("%04X:", i);
		for (j = 0; j < 16; j++) {
			if (i + j >= len) {
				break;
			}
			printf("%02X ", *(buf + j));
			if (j == 7)
				printf(" ");
		}
		for (j = 0; j < 16; j++) {
			if (i + j >= len) {
				break;
			}
			c = *(buf + j);
			if (c < 0x20 || c > 0x7f) {
				printf(".");
			} else {
				printf("%c", c);
			}
		}
		buf += 16;
		puts("");
	}
}
#endif
