/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#ifndef _NSP_COMMON_H_
#define _NSP_COMMON_H_

#ifndef NB_V1
#include <RutMethodDefs.h>
#endif
#include "NtlkUnit.h"

#ifdef __cplusplus
extern "C" {
#endif							/* __cplusplus */

/* finshead.hへ登録可能? */
#define __mTestAckResponseBit(pHead)  ((pHead)->finsPci.ICF & C_FINS_PCI_ICF_NO_ACK_RESPONSE)
#define mIsNeedResponse(pHead)  (__mTestAckResponseBit(pHead) == 0x00)

#define   FINSBUF_MAX 10		/* DTA DUAL */
/*-----------------------------------------------------
 *
 *-----------------------------------------------------*/
#define cFINSCOMMAND_BACKUP     0x0001
#define cFINSRESPONSE_BACKUP    0x0002
#define cSERIALCOMMAND_BACKUP   0x0004
#define cSERIALRESPONSE_BACKUP    0x0008
#define cNODEP_BACKUP       0x0010
#define cALL_FINS_BACKUP      cFINSCOMMAND_BACKUP | cFINSRESPONSE_BACKUP
#define cALL_SERIAL_BACKUP      cSERIALCOMMAND_BACKUP | cSERIALRESPONSE_BACKUP
#define cALL_BACKUP         cALL_FINS_BACKUP | cALL_SERIAL_BACKUP | cNODEP_BACKUP
#define cTALL_BACKUP         cALL_FINS_BACKUP | cALL_SERIAL_BACKUP

/*----------------------------------------------------------------
 * イベント(状態遷移のトリガ)
 *----------------------------------------------------------------*/
	enum {
		cEVENT_RECV_SIGNAL,		/*  0 : シグナルを受信               */
		cEVENT_RECV_TIMEOUT,	/*  1 : タイムアウト                 */
		cEVENT_OWN_COMMAND,		/*  2 : 受信データが自宛てコマンド   */
		cEVENT_OWN_COMMAND_0501,	/*  3 : 0501コマンド                 */
		cEVENT_OWN_COMMAND_0801,	/*  4 : 0801コマンド                 */
		cEVENT_OWN_COMMAND_3225_WRITE,	/*  5 : 3225(Write)コマンド          */
		cEVENT_OWN_COMMAND_3225_CONNECTED,	/*  6 : 3225(Connected)通知          */
		cEVENT_OWN_COMMAND_3225_DISCONNECTED,	/*  7 : 3225(Disconnected)通知       */
		cEVENT_OWN_COMMAND_3225_LINESTAT,	/*  8 : 3225(Linestat)通知           */
		cEVENT_OWN_RESPONSE,	/*  9 : 受信データが自宛てレスポンス */
		cEVENT_OWN_RESPONSE_SUCCESS,	/* 10 : 正常レスポンス               */
		cEVENT_OWN_RESPONSE_ERROR,	/* 11 : エラーレスポンス             */
		cEVENT_OTHER_COMMAND,	/* 12 : 受信データが他宛てコマンド   */
		cEVENT_OTHER_RESPONSE,	/* 13 : 受信データが他宛てレスポンス */
		cEVENT_OWN_COMMAND_3225_ERRORINFO,	/* 14 : 3225(ErrorInfo)コマンド      *//* RUTエラー通知対応 */
		cEVENT_OWN_COMMAND_3225_TEAGE,	/* 15 : 手上げ                       *//* DTA */
		cEVENT_OWN_COMMAND_3225_CHANGE_TIMEOUT	/* 16 : タイムアウト監視時間変更 */
	};

/*----------------------------------------------------------------
 * 汎用マクロ
 *----------------------------------------------------------------*/
/* 終了コード生成マクロ */
#define mMakeFinishCode(x, y) ((x) << 8 | (y))

/* DWORD値 → BYTE配列(4)への変換 */
#define mDwordToBytearray(x, y){                \
  BYTE *pByteArray = (x);                   \
  DWORD dwDword = (y);                  \
  DWORD dwMask = 0xFF000000;                \
  int nBitShift = 24;                   \
  int cnt;                        \
  for(cnt = 0 ; nBitShift >= 0 ; ++cnt){          \
    pByteArray[cnt] = (BYTE)((dwDword & dwMask) >> nBitShift);  \
    nBitShift -= 8;                   \
    dwMask >>= 8;                   \
  }                           \
}

/* BYTE配列(4) → DWORD値への変換 */
#define mBytearrayToDword(y, x){                \
  BYTE *pByteArray = (x);                   \
  DWORD *pDword = (y);                  \
  int nBitShift = 24;                   \
  int cnt;                        \
  *pDword=0;                        \
  for(cnt = 0 ; nBitShift >= 0 ; ++cnt){          \
    *pDword += (DWORD)(pByteArray[cnt]) << nBitShift; \
    nBitShift -= 8;                   \
  }                           \
}

/* バイトスワップ */
#define SWAB(x, y, z){    \
  char *Src = x;        \
  char *Des = y;        \
  int cnt = z / 2;    \
  char tmp;       \
  for( ; cnt--; ){    \
    tmp = *(Src+1);   \
    *(Des+1) = *Src;  \
    *Des = tmp;     \
    Src+=2; Des+=2;   \
  }           \
}

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
/* 一時待避バッファ操作関数 */
	EXPORT void ClearConvertBuffer(pConvertBuffer pConvBuf, int nArea);
	EXPORT void SetFinsCommand(pConvertBuffer pConvBuf, pFinsMsg pComFins);

/* 送信中フラグ操作関数 */
	EXPORT void SetDuringSend(BOOL flag);	/* BOOLはNSではFgwGenericType.hでFGWBOOLに置き換えられています。 */
	EXPORT BOOL GetDuringSend(void);

/* APP,RUT間送受信関数 */
	EXPORT DWORD RecvCommandFromApp(pConvertBuffer pConvBuf);
	EXPORT DWORD RecvResponseFromRut(int commandType, BYTE * outputBuffer,
									 size_t outputSize);
	EXPORT DWORD RecvCommandFromRut(DWORD dwTimeOut);
	EXPORT int SendResponseToApp(pConvertBuffer pConvBuf);
	EXPORT int SendCommandToRut(BYTE sendType, int commandType,
								BYTE * inputBuffer, size_t inputSize);

	EXPORT DWORD RecvResponseFromApp(void);	/* DTA */
	EXPORT int SendCommandToApp(pFinsMsg pComFins);	/* DTA */
	EXPORT int SendResponseToRut(BYTE sendType, int commandType, BYTE * inputBuffer, size_t inputSize);	/* DTA */


/* 自宛てコマンド/レスポンス関数 */
	EXPORT DWORD FinsOwnResponse(pFinsMsg RecvFins, int commandType,
								 BYTE * outputBuffer, size_t outputSize);

/* Fins受信関数 */
	EXPORT DWORD FinsReceiver(pFinsMsg RecvFins, DWORD dwTimeOut);

/* レスポンスヘッダ生成関数 */
	EXPORT void MakeResponseHeader(pFinsMsg pComFins, pFinsMsg pResFins,
								   DWORD dwEndCode);

/* RUT-NSP間送受信データ書込関数 */
	EXPORT void WriteRecvSerialData(pConvertBuffer pConvBuf,
									BYTE * recvData, size_t size);
	EXPORT void WriteSendSerialData(pHlkMsg pMsg);

	EXPORT BOOL PushFinsCommand(pFinsMsg pFinsMessage, DWORD dwEvent);
	EXPORT BOOL PopFinsCommand(pFinsMsg pFinsMessage, DWORD * dwEvent);

#ifdef __FGW_DETAIL_MESSAGE__
	EXPORT void dispBufDump(BYTE * buf, int len);
#endif

#ifdef __cplusplus
};
#endif							/* __cplusplus */

#endif							/* _NSP_COMMON_H_ */
