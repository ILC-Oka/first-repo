/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _NSP_COMMON_H_
#define _NSP_COMMON_H_

#include	<stddef.h>
#include	<stdio.h>
#include <RutMethodDefs.h>
#include "MlkUnit.h"

/* finshead.hへ登録可能? */
#define __mTestAckResponseBit(pHead)	((pHead)->finsPci.ICF & C_FINS_PCI_ICF_NO_ACK_RESPONSE)
#define mIsNeedResponse(pHead)			(__mTestAckResponseBit(pHead) == 0x00)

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

#define	ERRTYPE0801_INVADDR			(1)	/* アドレス異常		*/
#define	ERRTYPE0801_TIMEOUT			(2)	/* 受信タイムアウト	*/

/*----------------------------------------------------------------
 * イベント(状態遷移のトリガ)
 *----------------------------------------------------------------*/
enum{
	cEVENT_RECV_SIGNAL,			/* シグナルを受信				*/
	cEVENT_RECV_TIMEOUT,		/* タイムアウト					*/
	cEVENT_OWN_COMMAND,			/* 受信データが自宛てコマンド  	*/
	cEVENT_OWN_COMMAND_0501,				/* 0501コマンド  			*/
	cEVENT_OWN_COMMAND_0801,				/* 0801コマンド  			*/
	cEVENT_OWN_COMMAND_3225_WRITE,			/* 3225(Write)コマンド  	*/
	cEVENT_OWN_COMMAND_3225_CONNECTED,		/* 3225(Connected)通知  	*/
	cEVENT_OWN_COMMAND_3225_DISCONNECTED,	/* 3225(Disconnected)通知	*/
	cEVENT_OWN_COMMAND_3225_LINESTAT,		/* 3225(Linestat)通知  		*/
	cEVENT_OWN_RESPONSE, 		/* 受信データが自宛てレスポンス	*/
	cEVENT_OWN_RESPONSE_SUCCESS,			/* 正常レスポンス 			*/
	cEVENT_OWN_RESPONSE_ERROR,				/* エラーレスポンス			*/
	cEVENT_OTHER_COMMAND,		/* 受信データが他宛てコマンド	*/
	cEVENT_OTHER_RESPONSE,		/* 受信データが他宛てレスポンス	*/
	cEVENT_STATUS_QUO,			/* 現状維持						*/
	cEVENT_FAILED				/* 失敗							*/
};

#ifdef NB_V1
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

#endif


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _NSP_COMMON_H_ */
