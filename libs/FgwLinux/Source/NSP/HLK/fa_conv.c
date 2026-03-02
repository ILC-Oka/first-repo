/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <sys/types.h>

#include <finspdu.h>
#include <FinsResp.h>

#include "HlkUnit.h"
#include "NspCommon.h"
#include "HlkCommon.h"
#include "c_conv.h"
#include "fa_conv.h"
#include "errmsg.h"

#define	BINtoASC(x)		(((x) < 0x0a)?((x) | '0'):((x)-0x0a+'A'))
#define	ASCtoBIN(x,y)	( ( ( ((x) < 'A') ? ((x) & 0x0f) : ((x)-'A'+0x0a) ) << 4) | \
						  ( ((y) < 'A') ? ((y) & 0x0f) : ((y)-'A'+0x0a) ) )



tCplx	sCplx = { 0, "\0" };

/*************************************************************
 *	FINSコマンドフレームからSYSWAY/CVコマンドフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *  補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
EXPORT DWORD FA_FINStoSerial (void)
{
	pSyswayFAcom	pFacom;			/* SYSWAY-FA command frame						*/
	BYTE*			pFcmd;			/* FINS command buffer pointer					*/
	BYTE*			pData;			/* FINS(SYSWAY/CV) data buffer pointer			*/
	DWORD			i;
	WORD			wFCSData;							/* FCSデータ */

	/* コマンド長の確認                                   */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	if ( ComResBuf.finsCommand.dataSize > SYSWAY_FA_COMMAND_MAX_LEN ) {
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER ); /* 0x1001 */
	}

	pFacom = (pSyswayFAcom)(ComResBuf.serialCommand.msg);
//	DBG_PRINT2("FA_FINStoSerial(): pFacom=%x\n", pFacom);
//	DBG_PRINT2("FA_FINStoSerial(): goki=%x\n", ComResBuf.nodep->goki);
//	DBG_PRINT2("FA_FINStoSerial(): unit=%x\n", pFacom->unit);

	/* ＠、号機No.の格納 */
	pFacom->stx = '@';
	putDec2( pFacom->unit, ComResBuf.nodep->goki);

	/* ヘッダコードの格納 */
	pFacom->header[0] = 'F';
	pFacom->header[1] = 'A';

	/* レスポンスウェイト時間の格納(０固定) */
	pFacom->res_wait  = '0';

	/* ヘッダの格納 */
	putHex2( pFacom->ICF, ComResBuf.finsCommand.head.finsPci.ICF);
	putHex2( pFacom->RSV, ComResBuf.finsCommand.head.finsPci.RSV);
	putHex2( pFacom->GCT, ComResBuf.finsCommand.head.finsPci.GCT);

	if ( mTestProperty( ComResBuf.finsCommand.head.gwPci, C_PROPERTY_TO_OTHER_NODE ) ) {
		putHex2( pFacom->DNA, 0);
		putHex2( pFacom->DA1, 0);
	} else {
		putHex2( pFacom->DNA, ComResBuf.finsCommand.head.finsPci.DNA);
		putHex2( pFacom->DA1, ComResBuf.finsCommand.head.finsPci.DA1);
	}
	putHex2( pFacom->DA2, ComResBuf.finsCommand.head.finsPci.DA2);
	putHex2( pFacom->SNA, 0);
	putHex2( pFacom->SA1, 0);
	putHex2( pFacom->SA2, 0);
	putHex2( pFacom->SID, 0);

	/* データの格納(MRC以降) */
	pFcmd  = ComResBuf.finsCommand.data;		/* FINS command buffer pointer					*/
	pData = &pFacom->MRC[0];		/* FA command data pointer（after command code）*/
	for ( i = 0; i < ComResBuf.finsCommand.dataSize; i++, pFcmd++ ) {
		putHex2( pData, *pFcmd );
		pData += 2;
	}

#if 0
	switch( mMakeCommandCode( ComResBuf.finsCommand.data[0], ComResBuf.finsCommand.data[1] ) ){
	case 0x0110:	/* 複合登録読出 */
		/* 0x0111の登録内容を貼り付けて、0x0104コマンドとして送信 */
		if ( sCplx.len <= 0 ){
			/* 複合登録が未登録の場合 */
			return mMakeFinishCode( MRES_UNIT_ERR, SRES_MEM_ERR );	/* 0x250F */
		}
		memcpy( pData, sCplx.msg, sCplx.len );
		pData += sCplx.len;
		pFacom->MRC[2] = 0x30;
		pFacom->MRC[3] = 0x34;
		break;

	case 0x0111:	/* 複合登録 */
		/* PLCへの送信は行なわず、登録内容の保存だけ行う */
		sCplx.len = (ComResBuf.finsCommand.dataSize*2) - 4;
		memcpy( sCplx.msg, &pFacom->MRC[4], sCplx.len );
		return 0x8080;
	}
#endif

	/* メッセージ長の格納 */
	ComResBuf.serialCommand.msgLen = (DWORD)pData - (DWORD)ComResBuf.serialCommand.msg;
	DBG_PRINT2("FA_FINStoSerial(): msgLen=%d\n", ComResBuf.serialCommand.msgLen);

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( ComResBuf.serialCommand.msg, ComResBuf.serialCommand.msgLen );
	putHex2( pData, wFCSData);
	pData += 2;

	/* ターミネータの格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	ComResBuf.serialCommand.msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode ( MRES_OK, SRES_OK );
}

/*************************************************************
 *	SYSWAY-CVレスポンスフレームをチェックする。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : -1		(コマンド内容が不正)
 *			      : -2		(アボートが必要)
 *			      : -3		(コマンド未定義)
 *			      :  0x0104	(レスポンス長超過)
 **************************************************************/
EXPORT long FA_CheckResponse ( void )
{
	DWORD		dwRecvLen;			/* 受信バイト数						*/
	BYTE		calc;				/* 格納データからFCS算出			*/
	int			fcs;				/* 格納されているFCSデータ			*/
	BYTE		icf;				/* ICF(information control field)	*/
	pSyswayFAcom	pFacom = (pSyswayFAcom)ComResBuf.serialCommand.frame[0];	/* SYSWAY FA command frame			*/
	pSyswayFAres	pFares = (pSyswayFAres)ComResBuf.serialResponse.frame[0];	/* SYSWAY FA response frame			*/

	/* レスポンス長の確認 */
	if ( ComResBuf.serialResponse.frameLen[0] > RECEIVELENMAX) {
		return mMakeFinishCode( MRES_SELF_ERR, SRES_FRAME_OVER );
	}

	/* ＠確認 */
	if ( pFares->stx != '@' ) {
		return -1L;
	}

	/* 号機番号・ヘッダコード確認 */
	if ( (pFacom->unit[0]	!= pFares->unit[0])	  ||
		 (pFacom->unit[1]	!= pFares->unit[1])	  ||
		 (pFacom->header[0] != pFares->header[0]) ||
		 (pFacom->header[1] != pFares->header[1]) ) {
		return -1L;
	}

	/* 予約領域(０固定) */
	if ( (pFares->dummy[0] != '0') || (pFares->dummy[1] != '0') ) {
		return -1L;
	}

	/* ICF確認 */
	icf = ASCtoBIN(pFares->ICF[0], pFares->ICF[1]);
	if ( ( icf & C_FINS_PCI_ICF_RESPONSE_DATA ) == 0 ) {
		return -1L;
	}

	/* 送受信コマンド確認(SID含む) */
	if ( (pFacom->SID[0] != pFares->SID[0]) ||
		 (pFacom->SID[1] != pFares->SID[1]) ||
		 (pFacom->MRC[0] != pFares->MRC[0]) ||
		 (pFacom->MRC[1] != pFares->MRC[1]) ||
		 (pFacom->SRC[0] != pFares->SRC[0]) ||
		 (pFacom->SRC[1] != pFares->SRC[1]) ) {
		return -1L;
	}

	/* 受信バイト数の取得 */
	dwRecvLen = ComResBuf.serialResponse.frameLen[0];

	/* ターミネータ確認 */
	if ( ( ComResBuf.serialResponse.frame[0][dwRecvLen-2] != cTerminater ) ||
		 ( ComResBuf.serialResponse.frame[0][dwRecvLen-1] != cDelimiter ) ) {
		return -1L;
	}

	/* FCS確認 */
	calc = FgwSysway_calcFcs( ComResBuf.serialResponse.frame[0], (dwRecvLen - 4) );
	fcs = getHex2( &ComResBuf.serialResponse.frame[0][dwRecvLen - 4] );
	if ( calc != fcs ) {
		return -2L;
	}

	return 0L;
}

/*************************************************************
 *	SYSWAY/CVレスポンスフレームからFINSレスポンスフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 0 : (正常)
 *------------------------------------------------------------
 *  補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
EXPORT DWORD FA_SerialtoFINS(void)
{
	DWORD	dwDataSize = ComResBuf.serialResponse.frameLen[0] - ( (DWORD)sizeof(tSyswayFAres) -4 ) - 4;

	DBG_PRINT2("FA_SerialtoFINS:%lu\n", dwDataSize );
	if ( dwDataSize > (cFINSMSG_SIZE - 27) ){
		DBG_PRINT("FA_SerialtoFINS:too Long\n" );
		ComResBuf.finsResponse.dataSize = 4;
		return	0x1101;
	}

	{
		DWORD	i;
		BYTE*	pData = &( ((pSyswayFAres)(ComResBuf.serialResponse.frame[0]))->MRC[0] );
		BYTE*	pFres = ComResBuf.finsResponse.data;	   		/* FINS response buffer pointer		*/
		for ( i = 0; i < dwDataSize; i += 2, pData += 2 ) {
			*pFres++ = ASCtoBIN( pData[0], pData[1] );
		}
	}

#if 0
	if ( (sCplx.len > 0)
	  && (ComResBuf.finsResponse.data[0]==0x01)
	  && (ComResBuf.finsResponse.data[1]==0x04) ){
		ComResBuf.finsResponse.data[1] = 0x11;
	}
#endif

	ComResBuf.finsResponse.dataSize = dwDataSize / 2;
	return 0;
}

