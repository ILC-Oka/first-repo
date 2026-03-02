/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <ctype.h>

#include <finspdu.h>
#include <FinsResp.h>

#include "Multi_Unit.h"
#include "Multi_Trans.h"
#include "Multi_Common.h"
#include "Multi_Trans.h"
#include "errmsg.h"
#include "HMI_Trans.h"

#include	"mcl_trans.h"
#include	"mcl_common.h"
#include	"mcl_conv.h"



static 	int		GetItemLenFromArea(pFinsMsg pComFins);

tMqtable		gMqtable;				/* 複合読出登録情報 */
tMcl_FinsMsg	g_MclSpCommand={0,0,0,0,0,0,0,0,0};	/* 0:分割なし、1:分割送信中、2:分割最後の送信 */

extern	tMCAL_Profile	gMCAL_Profile;	/* INIファイル読込情報 */

static	WORD	MCL_calc_bcc( BYTE *msg, int len);
static	DWORD MCL_FINStoSerial0101(	pFinsMsg pComFins,pMultiMsg pSendMsg);
static	DWORD MCL_FINStoSerial0102(	pFinsMsg pComFins,pMultiMsg pSendMsg);
static	DWORD MCL_FINStoSerial0110(	pFinsMsg pComFins,pMultiMsg pSendMsg);
static	DWORD MCL_FINStoSerial0111(	pFinsMsg pComFins,pMultiMsg pSendMsg);
static	DWORD MCL_FINStoSerial2301(	pFinsMsg pComFins,pMultiMsg pSendMsg);
static	DWORD MCL_FINStoSerial0501(	pFinsMsg pComFins,pMultiMsg pSendMsg);

static	DWORD MCL_SerialtoFINS0101(	pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);
static	DWORD MCL_SerialtoFINS0501(	pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);
static	DWORD MCL_SerialtoFINSXXXX(	pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);


/*************************************************************
 *	FINSコマンドフレームからMCLコマンドフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCL_FINStoSerial( void )
{
	pFinsMsg			pComFins;		/* FINS command Massege							*/
	pMultiMsg			pSendMsg;		/* Multi Send Massage								*/
	DWORD				dwRet;


	/* 初期設定 */
	pComFins	= &(sd.finsCommand);		/* CProcからのFINS受信データ	*/
	pSendMsg	= &(sd.serialCommand);	/* RUTへ送信するシリアルデータ	*/

	/* 中継ネットワーク使用の確認	*/
	if( mTestProperty(pComFins->head.gwPci, C_PROPERTY_TO_OTHER_NET) == TRUE ){
		return	mMakeFinishCode( (MRES_BIT_RELAYERROR | MRES_ROUTE_ERR), SRES_RT_TBL_ERR);	/* 8501 */
	}

	DBGP(("MCL_FINStoSerial:cmd=%04X\n", mMakeCommandCode(pComFins->data[0], pComFins->data[1])));

	/* 計算機リンクでサポートするコマンド群 */
	switch (mMakeCommandCode(pComFins->data[0], pComFins->data[1])) {
		case FINS0101:
		/* 読出し */
			dwRet = MCL_FINStoSerial0101(pComFins, pSendMsg);
			break;
		case FINS0102:
		/* 書き込み */
			dwRet = MCL_FINStoSerial0102(pComFins, pSendMsg);
			break;
		case FINS2301:
		/* 強制ON/OFF */
			dwRet = MCL_FINStoSerial2301(pComFins, pSendMsg);
			break;
		case FINS0110:
		/* 複合登録読出し */
			dwRet = MCL_FINStoSerial0110(pComFins, pSendMsg);
			break;
		case FINS0111:
		/* 複合読出し登録 */
			dwRet = MCL_FINStoSerial0111(pComFins, pSendMsg);
			break;
		case FINS0501:
		/* 機種情報読み出し */
			dwRet = MCL_FINStoSerial0501(pComFins, pSendMsg);
			break;
		default:
			dwRet = mMakeFinishCode(MRES_NO_DEF_ERR, SRES_NO_DEF_COM);
			break;
	}

	return( dwRet );
}

#define		READ_TS_CS_CH_CNT	3
#define		LAST_CHNO_S_OF_FX01	62

/*************************************************************
 *	0101：変数エリアの読出
 *		：FINS command → 計算機リンク command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCL_FINStoSerial0101(
	pFinsMsg	pComFins,		/* FINSコマンド			*/
	pMultiMsg		pSendMsg		/* MBLKコマンド			*/
	)
{
	DWORD	dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ	*/
	WORD	wStartNo;							/* 開始番号				*/
	WORD	wReadNum,wReadNumMax;	/* 読み出し数			*/
	WORD	wCheckSum;							/* CRC値				*/
	WORD	wSize;
	BYTE	bComBuf[20];
	BYTE	bAccSize;
//	int		ItemLen;

	/****************************/
	/* エラーチェック			*/
	/****************************/
	/* コマンド長の確認 */
	DBGP(("MCL_FINStoSerial0101:%d==%lu\n", MCL_CMDLEN0101, dwDataSize ));
	if (dwDataSize < MCL_CMDLEN0101) {	/* 8バイト未満 */
		return (mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS));	/* 0x1002	コマンド長不足	*/
	}
	if (dwDataSize > MCL_CMDLEN0101) {	/* 8バイト越える */
		return (mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER));	/* 0x1001	コマンド長オーバー	*/
	}

	wStartNo = ((WORD)pComFins->data[3] << 8) + pComFins->data[4];
	wReadNum = ((WORD)pComFins->data[6] << 8) + pComFins->data[7];
	DBGP(("MCL_FINStoSerial0101:%02X: %u,%u\n", pComFins->data[2], wStartNo, wReadNum ));
	/* FINS0101で許可されている変数種別か確認 */
	switch (pComFins->data[2]) {
		/* WORD DEVICE */
		case 0xB1:		/* C	*/
			if(wStartNo >= DWORD_COUNTER_START_ADDR){
				return(mMakeFinishCode(MRES_PARA_ERR,SRES_ADDR_RANGE_ERR));		/* 0x110B	最大値を越える*/
			}
		case 0xB0:		/* D(CS) */
		case 0x80:		/* D(CV) */
		case 0xA2:		/* R(CS) */
		case 0x92:		/* R(CV) */
		case 0xA3:		/* T(CS) */
		case 0x93:		/* T(CV) */
		case 0xa4:		/* D(CS)(8000以降)*/
		case 0x94:		/* D(CV)(8000以降)*/
			/* WORDデバイスへのWORDアクセス */
			bAccSize = MCL_acWORD;
//			ItemLen  = (sizeof(WORD) * 2);
			wReadNumMax = MCL_RCH_NUM_MAX;
			break;
		case 0x82:		/* X	*/
		case 0xA0:		/* Y(CS)*/
		case 0x90:		/* Y(CV)*/
		case 0xB2:		/* M	*/
		case 0xA1:		/* S	*/
		case 0x91:		/* S(CV)*/
		case 0xa5:		/* M(CS)*/
		case 0x95:		/* M(CV)*/
		case 0xa7:		/* TS(CS)*/
		case 0x97:		/* TS(CV)*/
		case 0xa8:		/* CS(CS)*/
		case 0x98:		/* CS(CV)*/
			/* BITデバイスへのWORDアクセス */
			bAccSize = MCL_acBIT;
//			ItemLen  = (sizeof(WORD) * 2);
			wReadNumMax = MCL_RBW_NUM_MAX;
			break;
		case 0xa6:		/* CN (200以降)32bit*/
		case 0x96:		/* CN (200以降)32bit*/
			/* DWORDデバイスへのアクセス */
			if(wStartNo < (DWORD_COUNTER_START_ADDR * 2)){
				return(mMakeFinishCode(MRES_PARA_ERR,SRES_ADDR_RANGE_ERR));			/* 0x1104	最小値を下回る*/
			}
			bAccSize = MCL_acDWORD;
			wReadNum = ((wReadNum + 1) >> 1);/* 16BitUnit ->32BitUnit */
			wStartNo = wStartNo / 2;
			bAccSize = MCL_acDWORD;
//			ItemLen  = (sizeof(DWORD) *2);
			wReadNumMax = MCL_DWCH_NUM_MAX;
			break;
		default:
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));		/* 0x1101	エリア種別なし*/
	}
	
	if(wReadNum == 0){
		return(mMakeFinishCode(MRES_PARA_ERR,SRES_NO_KIND)); 			/* 0x1101	エリア種別なし*/
	}
	/* 読み出し数0 or 最大読出し数を越えるとエラーリターン */
	if(wReadNum > wReadNumMax){
		return (mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR));		/* 0x1104	最大値を越える*/
	}
#if 0
	/* 最終範囲チェックはシーケンサ側で行う */
	/* 読出し開始＋読出し数が、最大数を超えるとエラー */
	if((ReadNum+wStartNo)>wReadNumMax){
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR));		/* 0x110B	最大値を越える*/
	}
#endif

	/* Sエリアの最後が62CH目の場合、61CHまでをワードで読出し62CH目をびビットで読み出す。 */
	/* 機種情報が3(FX1 or FX2)でSエリアへの読出しで63CHまでの読出し */
	if( ( gMCAL_Profile.MCAL_Type == MCAL_SS_SERIES ) &&
		( pComFins->data[2] == 0xA1 || pComFins->data[2] == 0x91 ) &&
		( ( wStartNo + wReadNum ) == ( LAST_CHNO_S_OF_FX01 + 1 ) )
	){
		if( g_MclSpCommand.wSpComMode == NON_SPLIT ){	/* 分割なし */
			if( wReadNum > 1 ){	/* 読出チャネル数が2以上の場合 */
				g_MclSpCommand.wLoopCnt = 1;
				g_MclSpCommand.wOffset = wReadNum - 1;
				g_MclSpCommand.wStartAddress = wStartNo;
				g_MclSpCommand.wAllReadCnt = wReadNum;
				g_MclSpCommand.wSpComMode = DRV_SPLIT;		/* 分割送信中 */
				g_MclSpCommand.wSpecial_S = 0;				/* 通常読出 */
				wReadNum --;								/* 読出チャネル数-1 */
				pComFins->data[6] = (wReadNum >> 8);		/* 読出チャネル数をFINSに反映 */
				pComFins->data[7] = wReadNum;
			}else{
				g_MclSpCommand.wSpecial_S = 1;				/* 特殊S読出 */
			}
		}else if( g_MclSpCommand.wSpComMode == DRV_SPLIT ){
			g_MclSpCommand.wSpComMode = END_SPLIT;		/* 分割終了 */
			wReadNum = 1;								/* 読出チャネル数1 */
			pComFins->data[6] = 0;						/* 読出チャネル数をFINSに反映 */
			pComFins->data[7] = 1;
			wStartNo = LAST_CHNO_S_OF_FX01;				/* 読出開始アドレス数62 */
			pComFins->data[3] = 0;						/* 読出開始アドレス数をFINSに反映 */
			pComFins->data[4] = LAST_CHNO_S_OF_FX01;
			g_MclSpCommand.wNumber += 1;
			g_MclSpCommand.wSpecial_S = 1;				/* 特殊S読出 */
		}
	}
	/* TS,CSエリアの場合、4CH以上の場合は3CH毎の分割読出しとする */
	if( ( pComFins->data[2] == 0xA7 ) || ( pComFins->data[2] == 0x97 ) ||	/* TS */
		( pComFins->data[2] == 0xA8 ) || ( pComFins->data[2] == 0x98 ) 		/* CS */
	){
		if( g_MclSpCommand.wSpComMode == NON_SPLIT ){	/* 分割なし */
			if( wReadNum > READ_TS_CS_CH_CNT ){	/* 読出チャネル数が4以上の場合 */
				g_MclSpCommand.wStartAddress = wStartNo;	/* 先頭アドレス */
				g_MclSpCommand.wAllReadCnt = wReadNum;		/* 全読出チャネル数 */
				g_MclSpCommand.wOffset = READ_TS_CS_CH_CNT;					/* 1回に読出チャネル数 */
				g_MclSpCommand.wLoopCnt = wReadNum/READ_TS_CS_CH_CNT;		/* 読出回数 */
				g_MclSpCommand.wLastReadCnt = wReadNum%READ_TS_CS_CH_CNT;	/* 最終読出チャネル数 */
				if( g_MclSpCommand.wLastReadCnt ){
					g_MclSpCommand.wLoopCnt += 1;
				}else{
					g_MclSpCommand.wLastReadCnt = g_MclSpCommand.wOffset;
				}
				g_MclSpCommand.wNumber = 0;					/* 分割番号 */
				g_MclSpCommand.wSpComMode = DRV_SPLIT;		/* 分割送信中 */
				pComFins->data[6] = (g_MclSpCommand.wOffset >> 8);	/* 読出チャネル数をFINSに反映 */
				pComFins->data[7] = g_MclSpCommand.wOffset;
				wReadNum = g_MclSpCommand.wOffset;
			}
		}else if( g_MclSpCommand.wSpComMode == DRV_SPLIT ){	/* 分割中 */
			g_MclSpCommand.wNumber += 1;					/* 分割番号インクリメント */
			if( ( g_MclSpCommand.wLoopCnt - 1 ) == g_MclSpCommand.wNumber ){	/* 最終コマンド送信? */
				g_MclSpCommand.wSpComMode = END_SPLIT;		/* 分割終了 */
				wReadNum = g_MclSpCommand.wLastReadCnt;		/* 読出チャネル数 */
				pComFins->data[6] = (g_MclSpCommand.wLastReadCnt >> 8);	/* 読出チャネル数をFINSに反映 */
				pComFins->data[7] = g_MclSpCommand.wLastReadCnt;
			}else{											/* 中間コマンド */
				wReadNum = g_MclSpCommand.wOffset;		/* 読出チャネル数 */
				pComFins->data[6] = (g_MclSpCommand.wOffset >> 8);	/* 読出チャネル数をFINSに反映 */
				pComFins->data[7] = g_MclSpCommand.wOffset;
			}
			/* 読出開始アドレス */
			wStartNo = g_MclSpCommand.wStartAddress + ( g_MclSpCommand.wNumber * g_MclSpCommand.wOffset );
			pComFins->data[3] = (wStartNo >> 8);		/* 読出開始アドレス数をFINSに反映 */
			pComFins->data[4] = wStartNo;
		}
		g_MclSpCommand.wSpecial_TSCS = 1;				/* TS,CS読出 */
	}

	/********************************************/
	/* シリアルコマンドへの変換 				*/
	/********************************************/
	/********************************************/
	/* I/Fでの最大値を越えたものは分割処理する	*/
	/********************************************/
	while (wReadNum) {
		/* ワーク領域初期化 */
		memset(&bComBuf[0],0x00,sizeof(bComBuf));

		/* 接続機種情報の読出し */

		/* ENQ 格納				*/
		bComBuf[0] = MCODE_ENQ;

		/* 局番号格納			*/
		memcpy(&bComBuf[1],&gMCAL_Profile.MCAL_PLC,sizeof(gMCAL_Profile.MCAL_PLC));
		
		/* PC番号格納			*/
		memcpy(&bComBuf[3],&gMCAL_Profile.PC_No,sizeof(gMCAL_Profile.PC_No));

		/* 伝送WAIT時間格納		*/
		bComBuf[7] = (BYTE)gMCAL_Profile.Send_Wait;

		/* コマンド作成	*/
		if(GetMCommand(&bComBuf[5],&wSize,gMCAL_Profile.MCAL_Type,MCL_acWORD,MCL_COMMAND_READ) < 0){
		/* 変数種別なし */
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし	*/
		}
		if(wSize ==0){
			/* アクセス異常 */
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし	*/
		}
		if( g_MclSpCommand.wSpecial_S || g_MclSpCommand.wSpecial_TSCS ){	/* Sの最後,TS/CSフラグの場合はBRを使う */
			memcpy(&bComBuf[5],"BR",2);										/* "BR"を使用する */
			wSize = 5;														/* コマンド長は5固定 */
		}
		if(GetMDvice((BYTE *)&bComBuf[8],pComFins->data[2],wStartNo,gMCAL_Profile.MCAL_Type) < 0){
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし	*/
		}
		/* デバイス点数		*/
		if (wReadNum > wReadNumMax) {
			/*最大数を越える場合 */
			if((bAccSize == MCL_acBIT)){
				putHex2( &bComBuf[8+wSize], 0x00); 
			}
			else{
				putHex2( &bComBuf[8+wSize], wReadNumMax); 
			}
			/* 次フレームの為更新 */
			wReadNum -= wReadNumMax;
			wStartNo += wReadNumMax;
		}
		else{
			/* 最終フレーム（完結フレームを含む） */
			if((bAccSize == MCL_acBIT)&&(wReadNum == 256)){
				/* BIT and 256byteの時は、00 */
				putHex2( &bComBuf[8+wSize], 0x00); 
			}
			else{
				putHex2( &bComBuf[8+wSize], wReadNum); 
				if( g_MclSpCommand.wSpecial_S ){
					putHex2( &bComBuf[8+wSize], wReadNum * 16 - 8); 
				}
				else if( g_MclSpCommand.wSpecial_TSCS ){
					putHex2( &bComBuf[8+wSize], wReadNum * 16 ); 
				}
			}
			wReadNum = 0;	/* 処理完了：次回の処理をしないため */
		}

		/* チェックサムコード算出と格納	*/
		wCheckSum = MCL_calc_bcc(&bComBuf[1],(int)(wSize+9));
		memcpy(&bComBuf[10+wSize],&wCheckSum,sizeof(WORD));

		/****************************/
		/* 	メッセージの格納		*/
		/****************************/
		memcpy(&pSendMsg->msg,&bComBuf[0],12+wSize);
		/********************************/
		/* 送信バッファへキューを積む	*/
		/********************************/
		pSendMsg->msgLen = 12+wSize;
		Multi_WriteSendSerialData(pSendMsg);
	}

	return (mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	0102：変数エリアの書込み
 *		：FINS command → 計算機リンク command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD  MCL_FINStoSerial0102(
	pFinsMsg	pComFins,		/* FINSコマンド		*/
	pMultiMsg		pSendMsg		/* MBLKコマンド		*/
	)
{
	DWORD	dwDataSize = pComFins->dataSize;/* FINSコマンドデータ長	*/
	BYTE	*pFins     = pComFins->data;	/* FINSコマンドデータ	*/
	int		nHeaderSize;					/* FINS変数エリアの書込みヘッダ長(コマンドコード〜書込み要素数まで) */
	WORD	wStartNo;						/* 開始番号		*/
	WORD	wWriteNumOrg,wWriteNum;			/* 書き込み数	*/
	WORD	wWriteNumMax;					/* 最大書き込み数	*/
	WORD	wWriteNumTmp;
	WORD	wCheckSum;
	WORD	wSize;
	BYTE	bComBuf[512];
	BYTE	bAccSize;
	WORD	wDoffset;
	int		i,j,ItemLen;
	WORD	wCntWord,wData,wMask;

	nHeaderSize = sizeof(tFinsPduCommandCode) + sizeof(tFinsPduVarInfo) + sizeof(tNumberOfFactor);
	if (dwDataSize <= nHeaderSize){
		return (mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS));	/* 0x1002	*/
	}
	/* 書込要素数の取得 */
	pFins += 2;
	wWriteNum = (*(pFins + 4) << 8) + *(pFins + 5);
	wWriteNumOrg = wWriteNum;
	/* 開始番号の取得	*/
	wStartNo = ((WORD)*(pFins + 1) << 8) + *(pFins + 2);

	/****************************/
	/* エラーチェック			*/
	/****************************/
	/* 0102はワードアクセスのみ　ビットがセットされているとエラー */
	if( *(pFins+3) != 0){
		return (mMakeFinishCode(MRES_PARA_ERR, SRES_SZ_ERR));		/* 0x1102	アクセスサイズエラー*/
	}
	/* FINS0102で許可されている変数種別か確認 */
	switch(*pFins){
		case 0xB1:		/* C	*/
			if(wStartNo >= DWORD_COUNTER_START_ADDR){
				return(mMakeFinishCode(MRES_PARA_ERR,SRES_ADDR_RANGE_ERR));
			}
		case 0xB0:		/* D(CS) */
		case 0x80:		/* D(CV) */
		case 0xA2:		/* R(CS) */
		case 0x92:		/* R(CV) */
		case 0xA3:		/* T(CS) */
		case 0x93:		/* T(CV) */
		case 0xa4:		/* D(CS)(8000以降)*/
		case 0x94:		/* D(CV)(8000以降)*/
			/* WORDデバイスへのWORDアクセス */
			bAccSize = MCL_acWORD;
			ItemLen     = (sizeof(WORD) * 2);/* 16bit変数の表現長は4 ex. FFFF */
			wWriteNumMax = MCL_WCH_NUM_MAX;
			break;
		case 0x82:		/* X	*/
		case 0xA0:		/* Y	*/
		case 0x90:		/* Y(CV)*/
		case 0xB2:		/* M	*/
		case 0xA1:		/* S	*/
		case 0x91:		/* S(CV)*/
		case 0xa5:		/* M(CS)*/
		case 0x95:		/* M(CV)*/
			/* BITデバイスへのWORDアクセス */
			bAccSize = MCL_acBIT;
			ItemLen     = (sizeof(WORD) * 2);/* 16bit変数の表現長は4 ex. FFFF */
			wWriteNumMax = MCL_WBW_NUM_MAX;
			break;
		case 0xa6:		/* CN (200以降)32bit*/
		case 0x96:		/* CN (200以降)32bit*/
			/* DWORDデバイスへのアクセス */
			if(wStartNo < (DWORD_COUNTER_START_ADDR * 2)){
				return(mMakeFinishCode(MRES_PARA_ERR,SRES_ADDR_RANGE_ERR));
			}
			wWriteNum = ((wWriteNum + 1) >> 1);/* 16BitUnit ->32BitUnit */
			wStartNo = wStartNo / 2;
			bAccSize = MCL_acDWORD;
			ItemLen     = (sizeof(DWORD) * 2);/*32bit数の表現長は8 ex. FFFFFFFF */
			wWriteNumMax = MCL_DWCH_NUM_MAX;
			break;
		default:
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし*/
	}

	/* 要素数とデータ長の確認 */
	/* 書込み数0,書込み最大数を越えるとエラーリターン */
	if(wWriteNum == 0){	
		return(mMakeFinishCode(MRES_PARA_ERR,SRES_NO_KIND)); /* 0x1101 */
	}else	if((wWriteNum > wWriteNumMax)){ 
		return (mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR));		/* 0x110B	最大値を越える*/
	}
	if (dwDataSize != (((DWORD)wWriteNumOrg << 1) + nHeaderSize)) {
		return (mMakeFinishCode(MRES_FORM_ERR, SRES_CNT_NO_MATCH));			/* 0x1003	*/
	}
#if 0
	/* 最終範囲チェックはシーケンサ側で行う */
	/* 読出し開始＋読出し数が、最大数を超えるとエラー */
	if((wWriteNum+wStartNo)>wWriteNumMax){
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_RES_LEN_OVER));		/* 0x110B	最大値を越える*/
	}
#endif
	/* ADD:MOGAMI */
	/* 機種情報が3(FX1 or FX2)でSエリアへの書込みで63CHまでの書込み */
	if( ( gMCAL_Profile.MCAL_Type == MCAL_SS_SERIES ) &&
		( pComFins->data[2] == 0xA1 || pComFins->data[2] == 0x91 ) &&
		( ( wStartNo + wWriteNum ) == 63 )
	){
		if( g_MclSpCommand.wSpComMode == NON_SPLIT ){	/* 分割なし */
			if( wWriteNum > 1 ){	/* 読出チャネル数が2以上の場合 */
				g_MclSpCommand.wLoopCnt = 1;
				g_MclSpCommand.wOffset = wWriteNum - 1;
				g_MclSpCommand.wStartAddress = wStartNo;
				g_MclSpCommand.wAllReadCnt = wWriteNum;
				g_MclSpCommand.wSpComMode = DRV_SPLIT;		/* 分割送信中 */
				g_MclSpCommand.wSpecial_S = 0;				/* 通常書込 */
				wWriteNum --;								/* 書込チャネル数-1 */
				pComFins->data[6] = (wWriteNum >> 8);		/* 書込チャネル数をFINSに反映 */
				pComFins->data[7] = wWriteNum;
			}else{
				g_MclSpCommand.wSpecial_S = 1;				/* 特殊S読出 */
			}
		}else if( g_MclSpCommand.wSpComMode == DRV_SPLIT ){
			g_MclSpCommand.wSpComMode = END_SPLIT;		/* 分割終了 */
			wWriteNum = 1;								/* 書込チャネル数1 */
			pComFins->data[6] = 0;						/* 書込チャネル数をFINSに反映 */
			pComFins->data[7] = 1;
			wStartNo = 62;								/* 読出開始アドレス数62 */
			pComFins->data[3] = 0;						/* 読出開始アドレス数をFINSに反映 */
			pComFins->data[4] = 62;
			pComFins->data[8] = pComFins->data[8+(g_MclSpCommand.wAllReadCnt-1)*2];	/* 書込データをFINSに反映 */
			pComFins->data[9] = pComFins->data[9+(g_MclSpCommand.wAllReadCnt-1)*2];
			g_MclSpCommand.wNumber += 1;
			g_MclSpCommand.wSpecial_S = 1;				/* 特殊S読出 */
		}
	}
	/********************************************/
	/* シリアルコマンドへの変換 				*/
	/********************************************/
	/********************************************/
	/* I/Fでの最大値を越えたものは分割処理する	*/
	/* 機能を実装しておく（設定で未使用）		*/
	/********************************************/

	while (wWriteNum) {
		/* ワーク領域初期化 */
		memset(&bComBuf[0],0x00,sizeof(bComBuf));

		/* 接続機種情報の読出し */

		/* ENQ 格納				*/
		bComBuf[0] = MCODE_ENQ;

		/* 局番号格納			*/
		memcpy(&bComBuf[1],&gMCAL_Profile.MCAL_PLC,sizeof(gMCAL_Profile.MCAL_PLC));
		
		/* PC番号格納			*/
		memcpy(&bComBuf[3],&gMCAL_Profile.PC_No,sizeof(gMCAL_Profile.PC_No));

		/* 伝送WAIT時間格納		*/
		bComBuf[7] = (BYTE)gMCAL_Profile.Send_Wait;

		/* コマンド作成	*/
		if(GetMCommand(&bComBuf[5],&wSize,gMCAL_Profile.MCAL_Type,MCL_acWORD,MCL_COMMAND_WRITE) < 0){
		/* 変数種別なし */
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし	*/
		}
		if(wSize ==0){
			/* アクセス異常 */
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし	*/
		}
		if( g_MclSpCommand.wSpecial_S || g_MclSpCommand.wSpecial_TSCS ){	/* 特殊フラグの場合はBRを使う *//* ADD:MOGAMI */
			memcpy(&bComBuf[5],"BW",2);
		}
		if(GetMDvice(&bComBuf[8],pComFins->data[2],wStartNo,gMCAL_Profile.MCAL_Type) < 0){
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし	*/
		}

		/* デバイス点数		*/
		if (wWriteNum > wWriteNumMax) {
			/*最大数を越える場合次フレームの為更新 */
			wWriteNumTmp = wWriteNumMax;
			wWriteNum -= wWriteNumTmp;
			wStartNo += wWriteNumTmp;
		}else {
			/* 最終フレーム（完結フレームを含む） */
			wWriteNumTmp = wWriteNum;
			if( g_MclSpCommand.wSpecial_S ){		/* ADD:MOGAMI */
				wWriteNumTmp = wWriteNum * 16 - 8;
			}
			wWriteNum = 0;
		}

		/* デバイス点数の書込み 		*/
		putHex2( &bComBuf[8+wSize],  wWriteNumTmp); 

		wDoffset = wSize+10;

		if((bAccSize == MCL_acWORD)||(bAccSize == MCL_acBIT)){		/* 書込データの格納(１件4byte) */

			if( ! g_MclSpCommand.wSpecial_S ){
				for( i = 0; i<  wWriteNumTmp;i++){
					/* HEX->ASCII	*/
					putHex2(&bComBuf[ wDoffset ],(WORD)pComFins->data[8+(i*2)]); 
					putHex2(&bComBuf[wDoffset+2],(WORD)pComFins->data[9+(i*2)]); 
					wDoffset += ItemLen;
				}
			}else{
				wCntWord = ( wWriteNumTmp / 16);
				for( i = 0; i < wCntWord; i ++){
					wMask = 0x0001;
					wData = ( pComFins->data[8+(i*2)] << 8 ) | pComFins->data[9+(i*2)];
					for( j = 0; j < 16; j ++){
						if( wData & wMask ){
							bComBuf[ wDoffset ] = 0x31;		/* '1' */
						}else{
							bComBuf[ wDoffset ] = 0x30;		/* '0' */
						}
						wMask <<= 1;
						wDoffset ++;
					}
				}
				/* 最後の8ビット操作 */
				wMask = 0x0001;
				wData = ( pComFins->data[8+(i*2)] << 8 ) | pComFins->data[9+(i*2)];
				for( i = 0; i < 8; i ++){
					if( wData & wMask ){
						bComBuf[ wDoffset ] = 0x31;		/* '1' */
					}else{
						bComBuf[ wDoffset ] = 0x30;		/* '0' */
					}
					wMask <<= 1;
					wDoffset ++;
				}
				ItemLen = 1;
			}
		}else if(bAccSize == MCL_acDWORD){
#if 1
			if(wWriteNumOrg % 2){
				for( i = 0; i < (wWriteNumTmp-1); i++){
					putHex2(&bComBuf[ wDoffset ],(WORD)pComFins->data[10 +(i*4)]); 
					putHex2(&bComBuf[wDoffset+2],(WORD)pComFins->data[11 +(i*4)]);
					putHex2(&bComBuf[wDoffset+4],(WORD)pComFins->data[8+(i*4)]); 
					putHex2(&bComBuf[wDoffset+6],(WORD)pComFins->data[9+(i*4)]);  
					wDoffset += ItemLen;
				}
				putHex2(&bComBuf[ wDoffset ],(WORD)0); 
				putHex2(&bComBuf[wDoffset+2],(WORD)0);
				putHex2(&bComBuf[wDoffset+4],(WORD)pComFins->data[8+(i*4)]); 
				putHex2(&bComBuf[wDoffset+6],(WORD)pComFins->data[9+(i*4)]);  
				wDoffset += ItemLen;
			}else{
				for( i = 0; i < wWriteNumTmp; i++){
					putHex2(&bComBuf[ wDoffset ],(WORD)pComFins->data[10 +(i*4)]); 
					putHex2(&bComBuf[wDoffset+2],(WORD)pComFins->data[11 +(i*4)]);
					putHex2(&bComBuf[wDoffset+4],(WORD)pComFins->data[8+(i*4)]); 
					putHex2(&bComBuf[wDoffset+6],(WORD)pComFins->data[9+(i*4)]);  
					wDoffset += ItemLen;
				}
			}
#else
			if(wWriteNumOrg % 2){
				for( i = 0; i < (wWriteNumTmp-1); i++){
					putHex2(&bComBuf[ wDoffset ],(WORD)pComFins->data[8 +(i*4)]); 
					putHex2(&bComBuf[wDoffset+2],(WORD)pComFins->data[9 +(i*4)]);
					putHex2(&bComBuf[wDoffset+4],(WORD)pComFins->data[10+(i*4)]); 
					putHex2(&bComBuf[wDoffset+6],(WORD)pComFins->data[11+(i*4)]);  
					wDoffset += ItemLen;
				}
				putHex2(&bComBuf[ wDoffset ],(WORD)0); 
				putHex2(&bComBuf[wDoffset+2],(WORD)0);
				putHex2(&bComBuf[wDoffset+4],(WORD)pComFins->data[8+(i*4)]); 
				putHex2(&bComBuf[wDoffset+6],(WORD)pComFins->data[9+(i*4)]);  
				wDoffset += ItemLen;
			}else{
				for( i = 0; i < wWriteNumTmp; i++){
					putHex2(&bComBuf[ wDoffset ],(WORD)pComFins->data[8 +(i*4)]); 
					putHex2(&bComBuf[wDoffset+2],(WORD)pComFins->data[9 +(i*4)]);
					putHex2(&bComBuf[wDoffset+4],(WORD)pComFins->data[10+(i*4)]); 
					putHex2(&bComBuf[wDoffset+6],(WORD)pComFins->data[11+(i*4)]);  
					wDoffset += ItemLen;
				}
			}
#endif
		}
		
		/* チェックサムコード算出と格納	*/
		wCheckSum = MCL_calc_bcc(&bComBuf[1],(wSize+9+wWriteNumTmp*ItemLen));
		memcpy(&bComBuf[10+wSize+wWriteNumTmp*ItemLen],&wCheckSum,sizeof(WORD));

		/****************************/
		/* 	メッセージの格納		*/
		/****************************/
		wDoffset = (wWriteNumTmp*ItemLen)+wSize+12;	/* フレーム長の算出 */
		
		memcpy(&pSendMsg->msg,&bComBuf[0],wDoffset);

		/****************************/
		/* 	メッセージの格納		*/
		/****************************/
		/* メッセージ長の格納 */
		pSendMsg->msgLen = (DWORD)wDoffset;
		Multi_WriteSendSerialData(pSendMsg);
	}

	return (mMakeFinishCode(MRES_OK, SRES_OK));
}


/*************************************************************
 *	2301：強制ON/OFF
 *		：FINS command → 計算機リンク command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCL_FINStoSerial2301(
	pFinsMsg	pComFins,		/* FINSコマンド		*/
	pMultiMsg		pSendMsg		/* MBLKコマンド		*/
	)
{
	BYTE		*pData;								/* MBLKコマンドバッファのポインタ		*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ					*/
	tFins2301Command	command;					/* 強制セット/ リセットコマンドバッファ */
	WORD		wStartNo;							/* 開始番号								*/
	WORD		wSetReset;							/* セット/リセット状態					*/
	WORD		wCheckSum;								/* CRC値								*/
	WORD		wReadNum;
	tFins2301Data	*pFins2301Data;
 	WORD		wSize;
	WORD		wLoopCnt;

	if (dwDataSize > sizeof(command)){
		return (mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR));	/* 0x1104 */
	}

	/* FINSコマンドのデータ保持 */
	memcpy(&command, pComFins->data, dwDataSize);

	/* 要素数の確認 */
	wReadNum = GETCHANNEL(command.num);
	if(wReadNum == 0){
		return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));	/* 0x1101 */	
	}
	if(wReadNum >FINS2301_VARINFO_MAX ){
		return (mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR));	/* 0x1104 */
	}

	/* コマンド長の確認 								  */
	/* 要素数とデータ長の確認 */
	if( dwDataSize < wReadNum*sizeof(tFins2301Data)+sizeof(tFinsPduCommandCode)){
		return (mMakeFinishCode(MRES_FORM_ERR, SRES_CNT_NO_MATCH));	/* 0x1003 */
	}
	/********************************************/
	/* シリアルコマンドへの変換 				*/
	/********************************************/
	/* ヘッダ作成	*/
	pData = pSendMsg->msg;

	/* ENQ 格納				*/
	*pData = MCODE_ENQ;
	pData ++;
	
	/* 局番号格納			*/
	memcpy(pData,&gMCAL_Profile.MCAL_PLC,sizeof(gMCAL_Profile.MCAL_PLC));
	pData +=2;
	
	/* PC番号格納			*/
	memcpy(pData,&gMCAL_Profile.PC_No,sizeof(gMCAL_Profile.PC_No));
	pData +=2;

	/* コマンド格納(BT) */
	if(GetMCommand(pData,&wSize,gMCAL_Profile.MCAL_Type,MCL_acBIT,MCL_COMMAND_SET) < 0){
	/* 変数種別なし */
		return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし	*/
	}
	if(wSize ==0){
		/* アクセス異常 */
		return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし	*/
	}
	pData +=2;

	/* 伝送WAIT時間格納		*/
	*pData = (BYTE)gMCAL_Profile.Send_Wait;
	pData++;

	/* デバイス点数 */
	putHex2( pData, wReadNum); 
	pData +=2;

	pFins2301Data = (tFins2301Data *)command.com;

	/* 書込みデータ作成			*/
	/* 複数の指令が同時に来る 	*/
	for( wLoopCnt =0;wLoopCnt<wReadNum;wLoopCnt++){
		/* 変数種別の確認	*/
		/* FINS2301で許可されている変数種別か確認 */
		switch(pFins2301Data->varInfo.type){
			case 0x02:		/* X	*/
			case 0x20:		/* Y	*/
			case 0x32:		/* M	*/
			case 0x25:		/* 特M  */
			case 0x21:		/* S	*/
			case 0x23:		/* T	*/
			case 0x31:		/* C	*/
				/* BITデバイスへのBITアクセス */
				/* 特殊エラーチェック */
				break;
 		default:
				return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし*/
		}
		/* 書込み番号の取出	*/
		wStartNo = (WORD)GETCHANNEL(pFins2301Data->varInfo.offset)*16;
		wStartNo += pFins2301Data->varInfo.relay & 0x0f;
		
		/* デバイス情報作成	*/
		if(GetMDvice(pData,pFins2301Data->varInfo.type,wStartNo,gMCAL_Profile.MCAL_Type) < 0){
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));			/* 0x1101	エリア種別なし	*/
		}
		pData +=5;

		/* 指定状態（セット／リセット）の格納 */
		wSetReset = GETCHANNEL(pFins2301Data->setReset);
		switch(wSetReset) {
		case MCL_QQ_KRST:	/* 強制リセット */
		case MCL_QQ_NRST:	/* リセット */
			*pData = 0x30;
			pData++;
			break;
		case MCL_QQ_KSET:	/* 強制セット */
		case MCL_QQ_NSET:	/* セット */
			*pData = 0x31;
			pData++;
			break;
		default:
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));			/* 0x110C	*/
		}
		pFins2301Data++;
	}

	/* チェックサムコード算出と格納	*/
	wCheckSum = MCL_calc_bcc(&pSendMsg->msg[1],pData-pSendMsg->msg);
	memcpy(pData,&wCheckSum,sizeof(WORD));
	pData +=2;

	/* メッセージ長の格納 */
	pSendMsg->msgLen = pData-pSendMsg->msg;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData(pSendMsg);

	return (mMakeFinishCode(MRES_OK, SRES_OK));
}


/*************************************************************
 *	0110：複合登録読出し
 *		：FINS command → 計算機リンク command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCL_FINStoSerial0110(
	pFinsMsg	pComFins,		/* FINSコマンド			*/
	pMultiMsg		pSendMsg		/* MBLKコマンド		*/
	)
{
	/****************************/
	/* 対応機種					*/
	/* Aシリーズ以外は非対応	*/
	/****************************/
	return( mMakeFinishCode( MRES_NO_DEF_ERR, SRES_NO_DEF_PORT ));	/* 0x0402	*/
}

/*************************************************************
 *	0111：変数エリアの複合読出登録
 *		：FINS command → 計算機リンク command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCL_FINStoSerial0111(
	pFinsMsg	pComFins,		/* FINSコマンド			*/
	pMultiMsg	pSendMsg		/* MBLKモードコマンド		*/
	)
{
	/****************************/
	/* 対応機種					*/
	/* Aシリーズ以外は非対応	*/
	/****************************/
	return( mMakeFinishCode( MRES_NO_DEF_ERR, SRES_NO_DEF_PORT ));	/* 0x0402	*/
}

/*************************************************************
 *	0501：機種情報読み出し
 *		：FINS command → 計算機リンク command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCL_FINStoSerial0501(
	pFinsMsg	pComFins,		/* FINSコマンド			*/
	pMultiMsg	pSendMsg		/* 機種情報読出コマンド	*/
	)
{
	BYTE	*pData;									/* MBLKコマンドバッファのポインタ	*/
	DWORD	dwDataSize 		= pComFins->dataSize;	/* FINSコマンドデータ	*/
	BYTE	readDevCmd[]	= {0x50,0x43};			/* 機種情報読出CMD "PC"	*/
	int		iCheckLen		= 0;					/* CRC算出範囲			*/
	WORD	wCheckSum;								/* CRC値				*/


	/****************************/
	/* エラーチェック			*/
	/****************************/
	/* 2バイト未満 */
	if( dwDataSize < MCL_CMDLEN0501 ){
		/* 0x1002 コマンド長不足 */
		return( mMakeFinishCode(MRES_FORM_ERR,SRES_COM_LEN_LESS) );
	}
	/* 2バイト越える */
	if( dwDataSize > MCL_CMDLEN0501 ){
		/* 0x1001 コマンド長オーバー */
		return( mMakeFinishCode(MRES_FORM_ERR,SRES_COM_LEN_OVER) );
	}


	/********************************************/
	/* シリアルコマンドへの変換 				*/
	/********************************************/
	/* 格納先ポインタを取得 */
	pData = pSendMsg->msg;

	/* ENQ 格納 */
	*pData++ = MCODE_ENQ;
	/* 局番号格納 */
	*pData++ = gMCAL_Profile.MCAL_PLC[0];
	*pData++ = gMCAL_Profile.MCAL_PLC[1];
	/* PC番号格納 */
	*pData++ = gMCAL_Profile.PC_No[0];
	*pData++ = gMCAL_Profile.PC_No[1];
	/* 機種情報読み出しコマンド格納 */
	*pData++ = readDevCmd[0];
	*pData++ = readDevCmd[1];
	/* 伝送WAIT時間格納 */
	*pData++ = (BYTE)gMCAL_Profile.Send_Wait;
	/* チェックサムコード算出 (範囲7byte) */
	iCheckLen =   sizeof(gMCAL_Profile.MCAL_PLC)
	            + sizeof(gMCAL_Profile.PC_No)
	            + sizeof(readDevCmd)
	            + sizeof(gMCAL_Profile.Send_Wait);
	wCheckSum = MCL_calc_bcc( &pSendMsg->msg[1], iCheckLen );
	/* チェックサムコード格納 */
	*pData++ = (BYTE)(wCheckSum >> 8);	/* 上位ビット	*/
	*pData++ = (BYTE)wCheckSum;			/* 下位ビット	*/

	/********************************/
	/* 送信バッファへキューを積む	*/
	/********************************/
	/* コマンド長10Byte=ENQ~CRC */
	pSendMsg->msgLen = sizeof(BYTE) + iCheckLen + sizeof(wCheckSum);
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );


	return( mMakeFinishCode(MRES_OK,SRES_OK) );
}

/*************************************************************
 *	BCC値算出
 *------------------------------------------------------------
 *	戻り値 : BCC値(データの加算値)
 *------------------------------------------------------------
 *	補足説明：BCC is SUM of all bytes after STX upto BCC
 **************************************************************/
WORD MCL_calc_bcc(
	BYTE *msg, 			/* messageの開始位置 */
	int len 			/* BCCバイト数 */
	)
{
	int	i	= 0;		/* ループ変数		*/
	BYTE	sum = 0;		/* サム値計算用		*/
	union{
		WORD	wSum;
		BYTE	bSum[2];
	}uSum;

	if((len == 0)||(msg == NULL)){
		return(0);
	}

	for( i=0; i<len; i++ )sum += msg[i];

	/* ascii変換 */
	if((sum/16)< 0x0a){
		/* HEX ->ASCII CODE (Base 30) numeric only*/
		uSum.bSum[0] = 0x30|(sum/16);
	}else{
		/* HEX ->ASCII CODE (Base 37) alphabet only*/
		uSum.bSum[0] = 0x37+(sum/16);
	}

	if((sum%16)< 0x0a){
		/* HEX ->ASCII CODE (Base 30) */
		uSum.bSum[1] = 0x30|(sum%16);
	}else{
		/* HEX ->ASCII CODE (Base 37) */
		uSum.bSum[1] = 0x37+(sum%16);
	}

	return( uSum.wSum );
}

/*************************************************************
 *	計算機リンクレスポンスフレームからFINSレスポンスフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 上記以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCL_SerialtoFINS( void )
{
	pFinsMsg	pComFins;		/* Fins	command	massege		*/
	pFinsMsg	pResFins;		/* Fins response massege	*/
	pMultiMsg	pRecvMsg;		/* Multi receive massage		*/
	DWORD		dwRet;			/* 戻り値										*/
	tFinsPduCommandCode	tCmd;


	/* 初期設定	*/
	pComFins = &(sd.finsCommand);		/* CProcからのFINS受信データ	*/
	pResFins = &(sd.finsResponse);		/* CProcへ返すFINSデータ		*/
	pRecvMsg = &(sd.serialResponse);		/* RUTからのシリアル受信データ	*/

	/* 先頭24Byteを取得 */
	memcpy( &tCmd, pComFins->data, sizeof(tFinsPduCommandCode) );


	/* レスポンスフレームの生成処理 */
	/* 要求を分析 (23~24byte目) */
	switch( mMakeCommandCode(tCmd.MRC, tCmd.SRC) ){
		/* 変数エリアの読出 */
		case FINS0101:
			dwRet = MCL_SerialtoFINS0101( pComFins, pResFins, pRecvMsg );
			break;
		/* 機種情報読み出し */
		case FINS0501:
			dwRet = MCL_SerialtoFINS0501( pComFins, pResFins, pRecvMsg );
			break;
		case FINS0102:		/* 変数エリアの書込み */
		case FINS2301:		/* 強制セット・リセット */
			dwRet = MCL_SerialtoFINSXXXX( pComFins, pResFins, pRecvMsg );
			break;
		/* 未定義コマンド */
		default:
			dwRet = mMakeFinishCode(MRES_NO_DEF_ERR, SRES_NO_DEF_COM);
			break;
	}

#ifdef __DEBUG__
	{
		int	iLoop;
		DBGP(("FINSSendData(%d):",pResFins->dataSize));
		for( iLoop=0; iLoop<pResFins->dataSize; iLoop++ ){
			DBGP(("%02X ",pResFins->data[iLoop]);)
		}
		DBGP(("\n"));
	}
#endif

	return (dwRet);
}

static 	int  GetItemLenFromArea(
	pFinsMsg pComFins
){
	switch (pComFins->data[2]) {
		/* WORD DEVICE */
		case 0xa6:		/* CN (200以降)32bit*/
		case 0x96:		/* CN (200以降)32bit*/
			/* DWORDデバイスへのアクセス */
			return (8);
			break;
		default:
			return (4);
	}
}
/*************************************************************
 *	0101：変数エリアの読出
 *		：計算機リンク response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
DWORD MCL_SerialtoFINS0101(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* Multiレスポンス			*/
){
	BYTE	*pData;									/* MBLKレスポンスバッファのポインタ		*/
	BYTE	*pResData;						 		/* 読出しデータ格納領域					*/
	int		nReadCnt;								/* 読出要素数							*/
	int		nReadLen;								/* 読出要素数							*/
	int		nCnvData;								/* チャネルデータコンバート用バッファ	*/
	int		nIndex;									/* MBLKレスポンスフレーム番号			*/
	int		i,ItemLen;
	BYTE	eCode;				/* NAKエラーコード	*/

	tMclFinsPduReadVariableCommand	*command;	/* 変数エリアの読出しコマンドバッファ	*/
	tMclFinsPduReadVariableResponse	*response; 	/* 変数エリアの読出しレスポンスバッファ	*/

	/* MRC, SRCの格納 */
	command  = (tMclFinsPduReadVariableCommand *)pComFins->data;
	response = (tMclFinsPduReadVariableResponse*)pResFins->data, 
	response->responseCode.command.MRC = command->commandCode.MRC;
	response->responseCode.command.SRC = command->commandCode.SRC;

	/* 受信データ長の判定 */
	for (nIndex = 0; nIndex < pRecvMsg->frameCount; nIndex++) {
		pData = pRecvMsg->frame[nIndex];

		/* メモリ読出の応答はデータフレーム */
		switch(*pData){
			case MCODE_STX:
				break;
			case MCODE_NAK:
				eCode = getHex2( pData+5 );
				switch( eCode ){
					case MSumError:
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_FOR_EXEC);/* 0x2201 */
					case MProError:			/* プロトコルエラー */
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_FOR_STOP);/* 0x2202 */
					case MChrError:			/* キャラクタ部エラー */
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_DIFF_MODE1);/*0x2203*/
					case MChrHexDecError:	/* キャラクタ部エラー16進文字以外*/
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_DIFF_MODE2);/*0x2204*/
					case MPNoError:			/* PC番号エラー */
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_DIFF_MODE3);/*0x2205*/
					case MPNoError2:		/* PC番号エラー */
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_DIFF_MODE4);/*0x2206*/
					case MRemoteError:		/* リモートエラー*/
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_NODE_ERR);/*0x2207*/
					default:
						/* 伝送路異常 */
						return mMakeFinishCode( MRES_NO_MATCH,SRES_INACT_STATE);/*0x2208 */
				}
			default:
				/* 伝送路異常 */
				return mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );
		}

		/* 受信すべきデータ長の算出 */
		if( ( ! g_MclSpCommand.wSpecial_S ) && ( ! g_MclSpCommand.wSpecial_TSCS ) ){
			/* nReadLen = sizeof(tMcl_DataResponse) +GETCHANNEL( command->factor)*4 + 3; */
			ItemLen  = GetItemLenFromArea(pComFins);
			nReadLen = GETCHANNEL(command->factor);
			if(ItemLen == 8){nReadLen = (nReadLen+1) >> 1;}
			nReadLen *= ItemLen;
			nReadLen += (sizeof(tMcl_DataResponse) + 3);

			nReadCnt = pRecvMsg->frameLen[nIndex] - 8;
			/* 受信データは4文字単位⇒４で割り切れる文字数でないと異常 */
			if( nReadCnt%4 != 0){
				/* Nak応答を行う */
				MCL_SendNaktoRut( MChrError );
				return mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );
			}
			nReadCnt /= 4;	/* 受信要素数へ変換 */
			/* 受信データ長が不足	*/
			if( pRecvMsg->frameLen[nIndex] != nReadLen){  /*2006/2/9 < -> != 判定条件変更 HS */
				/* Nak応答を行う */
				MCL_SendNaktoRut( MProError );
				return mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );
			}

			pData += sizeof(tMcl_DataResponse);
			pResData = response->data;
			if((GETCHANNEL(command->factor) % 2) && (ItemLen == 8)){
				for(i=0;i<(nReadCnt-2);i++) {
					nCnvData = getHex4( pData );
					*pResData++ = (nCnvData >> 8) & 0x00FF;
					*pResData++ =  nCnvData       & 0x00FF;
					pData += 4;
				}
				pData += 4;
				nCnvData = getHex4( pData );
				*pResData++ = (nCnvData >> 8) & 0x00FF;
				*pResData++ =  nCnvData       & 0x00FF;
			}else{
				/* 読出データの格納 */
				for(i=0;i<nReadCnt;i++) {
					nCnvData = getHex4( pData );
					*pResData++ = (nCnvData >> 8) & 0x00FF;
					*pResData++ =  nCnvData       & 0x00FF;
					pData += 4;
				}
			}
			{   /* Cproc Word Order 対応*/
				WORD *pWdata,lmax;
				if(ItemLen == 8){/* 特C対応*/
					pWdata = (WORD *)response->data;
					lmax   = nReadCnt/2;
					if((GETCHANNEL(command->factor) %2)){
						lmax -= 1;
					}
					for(i=0; i< lmax; i++,pWdata += 2 ){
						WORD	tmpW = *(pWdata);
						*(pWdata) = *(pWdata+1);
						*(pWdata+1) = tmpW;
					}
				}
			}
		}else{
			nReadLen = GETCHANNEL(command->factor);		/* nReadLen:読出しチャネル数(FINS) */
			nReadCnt = pRecvMsg->frameLen[nIndex] - 8;	/* nReadCnt:読出しデータ長(Serial) */
			if( g_MclSpCommand.wSpecial_S && ( nReadLen*16-8 != nReadCnt) ){	/* S8ビットのチェック */
				/* 受信データは、FINS指定チャネル数*16-8のはず */
				/* Nak応答を行う */
				MCL_SendNaktoRut( MChrError );
				return mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );
			}
			if( g_MclSpCommand.wSpecial_TSCS && ( nReadLen*16 != nReadCnt) ){	/* TSCSビットのチェック */
				/* 受信データは、FINS指定チャネル数*16のはず */
				/* Nak応答を行う */
				MCL_SendNaktoRut( MChrError );
				return mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );
			}

			pData += sizeof(tMcl_DataResponse);
			pResData = response->data;
			pResData += ( g_MclSpCommand.wNumber * 2 * g_MclSpCommand.wOffset);

			while( nReadCnt >= 16 ){
				nCnvData = (( pData[0] & 0x01 ) | ( ( pData[1] & 0x01) << 1 ) |
							( ( pData[2] & 0x01) << 2 ) | ( ( pData[3] & 0x01 ) << 3 ) |
							( ( pData[4] & 0x01) << 4 ) | ( ( pData[5] & 0x01 ) << 5 ) |
							( ( pData[6] & 0x01) << 6 ) | ( ( pData[7] & 0x01 ) << 7 ) |
							( ( pData[8] & 0x01) << 8 ) | ( ( pData[9] & 0x01 ) << 9 ) |
							( ( pData[10] & 0x01) << 10 ) | ( ( pData[11] & 0x01 ) << 11 ) |
							( ( pData[12] & 0x01) << 12 ) | ( ( pData[13] & 0x01 ) << 13 ) |
							( ( pData[14] & 0x01) << 14 ) | ( ( pData[15] & 0x01 ) << 15 ));
				*pResData++ = (nCnvData >> 8) & 0x00FF;
				*pResData++ =  nCnvData       & 0x00FF;
				pData += 16;
				nReadCnt -= 16;
				nCnvData = 0;
			}
			if( nReadCnt ){
				nCnvData = (( pData[0] & 0x01 ) | ( ( pData[1] & 0x01) << 1 ) |
							( ( pData[2] & 0x01) << 2 ) | ( ( pData[3] & 0x01 ) << 3 ) |
							( ( pData[4] & 0x01) << 4 ) | ( ( pData[5] & 0x01 ) << 5 ) |
							( ( pData[6] & 0x01) << 6 ) | ( ( pData[7] & 0x01 ) << 7 ));
				*pResData++ = (nCnvData >> 8) & 0x00FF;
				*pResData++ =  nCnvData       & 0x00FF;
			}
			if( g_MclSpCommand.wSpecial_S ){
				nReadCnt = (( pRecvMsg->frameLen[nIndex] - 8) / 16) + 1;	/* nReadCnt:読出しデータ長(Serial) */
			}else{
				nReadCnt = (( pRecvMsg->frameLen[nIndex] - 8) / 16);	/* nReadCnt:読出しデータ長(Serial) */
			}
		}
	}
	/* ACK応答を行う */
	MCL_SendAcktoRut();

	if( g_MclSpCommand.wSpComMode == END_SPLIT ){
		/* メッセージ長の格納 */
		if((GETCHANNEL(command->factor) % 2) && (ItemLen == 8)){
			pResFins->dataSize = sizeof(BYTE)*(g_MclSpCommand.wAllReadCnt-1)*2;
		}else{
			pResFins->dataSize = sizeof(BYTE)*g_MclSpCommand.wAllReadCnt*2;	/* 読出データ長=読出件数×2Byte */
		}
	}else{
		/* メッセージ長の格納 */
		if((GETCHANNEL(command->factor) % 2) && (ItemLen == 8)){
			pResFins->dataSize = sizeof(BYTE)*(nReadCnt-1)*2;
		}else{
			pResFins->dataSize = sizeof(BYTE)*nReadCnt*2;			/* 読出データ長=読出件数×2Byte */
		}
	}
	pResFins->dataSize += sizeof(tFinsPduResponseCode);		/* ヘッダ部データ長	*/

	return	mMakeFinishCode( MRES_OK, SRES_OK );
}


/*************************************************************
 *	0102：変数エリアの書込み
 *	0110：複合読出し登録
 *	2301：強制セットリセット
 *		：計算機リンク response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
DWORD MCL_SerialtoFINSXXXX(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* Multiレスポンス			*/
){

	BYTE	*pData;									/* MBLKレスポンスバッファのポインタ		*/
	int		nIndex;									/* MBLKレスポンスフレーム番号			*/
 	BYTE		eCode;				/* NAKエラーコード	*/

	tMclFinsPduWriteVariableCommand		*command;	/* 変数エリアの読出しコマンドバッファ	*/
	tMclFinsPduWriteVariableResponse	*response; 	/* 変数エリアの読出しレスポンスバッファ	*/

	/* MRC, SRCの格納 */
	command  = (tMclFinsPduWriteVariableCommand *)pComFins->data;
	response = (tMclFinsPduWriteVariableResponse *)pResFins->data, 
	response->responseCode.command.MRC = command->commandCode.MRC;
	response->responseCode.command.SRC = command->commandCode.SRC;

	/* 受信データ長の判定 */
	for (nIndex = 0; nIndex < pRecvMsg->frameCount; nIndex++) {
		pData = pRecvMsg->frame[nIndex];

		/* メモリ書込みの応答はACK/NAK */
		switch(*pData){
			case MCODE_ACK:
				response->responseCode.MRES = 0x00;
				response->responseCode.SRES = 0x00;
				break;
			case MCODE_NAK:
				eCode = getHex2( pData+5 );
				switch( eCode ){
					case MSumError:
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_FOR_EXEC);/* 0x2201 */
					case MProError:			/* プロトコルエラー */
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_FOR_STOP);/* 0x2202 */
					case MChrError:			/* キャラクタ部エラー */
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_DIFF_MODE1);/*0x2203*/
					case MChrHexDecError:	/* キャラクタ部エラー16進文字以外*/
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_DIFF_MODE2);/*0x2204*/
					case MPNoError:			/* PC番号エラー */
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_DIFF_MODE3);/*0x2205*/
					case MPNoError2:		/* PC番号エラー */
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_DIFF_MODE4);/*0x2206*/
					case MRemoteError:		/* リモートエラー*/
						return mMakeFinishCode( MRES_NO_MATCH ,SRES_NODE_ERR);/*0x2207*/
					default:
						/* 伝送路異常 */
						return mMakeFinishCode( MRES_NO_MATCH,SRES_INACT_STATE);/*0x2208 */
				}
				break;
			case MCODE_STX:
			default:
				/* 伝送路異常 */
				return mMakeFinishCode( MRES_NO_MATCH, SRES_INACT_STATE ); /* 0x2208 */
		}
	}

	/* 応答別処理 */
	switch( mMakeCommandCode(command->commandCode.MRC, command->commandCode.SRC)){
		case FINS0111:
			/* 読出登録テーブルを有効にする */
			gMqtable.Set_flag = TRUE;
			break;
		case FINS0102:
		case FINS2301:
		default:
			break;
	}

	/* メッセージ長の格納 */
	pResFins->dataSize = sizeof(tMulti_FinsPduWriteVarRes);

	return	mMakeFinishCode( MRES_OK, SRES_OK );
}

/***********************************************************************
 * RUTからFINSコマンド受信時のデータ格納
 *------------------------------------------------------------
 *	戻り値 : 受信データの末端が何であるか
 *         : デリミタ(cRECV_DERIMITOR)
 *         : ターミネータ(cRECV_TERMINATOR)
 *         : それ以外(0)
 ***********************************************************************/
EXPORT DWORD MCL_RecvSerialData(
	pMultiMsg	pResponseMsg		/* RUTからの受信コマンド	*/
){
	DWORD	dwIndex;
	DWORD	dwMsgLen;
	DWORD	dwRet	= cRECV_NONE;
	int	i;

		
	/* 受信データ格納位置の取得 */
	dwMsgLen = pResponseMsg->msgLen;
	
	if ( dwMsgLen >= 5 ){
		/* レスポンスの最短は５バイト */
		/* 先頭受信バイトで終端チェック方法が変化する */
		switch( pResponseMsg->msg[0] ){
		case MCODE_ACK:	/* 全部で５バイト */
			dwRet = cRECV_TERMINATOR;
			break;
		case MCODE_NAK:	/* 全部で７バイト */
			if ( dwMsgLen >= 7 ){
				dwRet = cRECV_TERMINATOR;
				break;
			}
			break;
		case MCODE_STX:	/* ETXの後に２バイト:最短で８バイト */
			if ( dwMsgLen >= 8 ){
				for(i=0;i<dwMsgLen ;i++){
					if ( pResponseMsg->msg[i] == MCODE_ETX ){
						if( dwMsgLen > i+2 ){ 
							dwRet = cRECV_TERMINATOR;
							break;
						}
					}
				}
			}
			break;
		}
		/* 有効データ受信により、フレームバッファに格納する */
		if( dwRet == cRECV_TERMINATOR){
			dwIndex = pResponseMsg->frameCount;
			memcpy(&pResponseMsg->frame[dwIndex], pResponseMsg->msg, (int)dwMsgLen);
			pResponseMsg->frameLen[dwIndex] = dwMsgLen;
			pResponseMsg->frameCount++;
			/* メッセージエリアの初期化 */
			memset((BYTE *)pResponseMsg->msg, 0, pResponseMsg->msgLen);
			pResponseMsg->msgLen = 0;
		}
	}
	else {
		/* その他の場合は有効受信データなしで終了 */
		dwRet = cRECV_NONE;
	}

	return	( dwRet );
}

/*************************************************************
 *	計算機リンクレスポンスフレームをチェックする。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : -1(コマンド内容が不正)
 *				  : -2(アボートが必要)
 *------------------------------------------------------------
 *	補足説明：不正なフレームの場合、FINSのエラーレスポンスを返す。
 **************************************************************/
long MCL_CheckResponse(
	pMultiMsg pSendMsg,			/* Cモードコマンド			*/
	pMultiMsg pRecvMsg 			/* Cモードレスポンス		*/
	)
{
	tMcl_DataResponse	tRecvHead;		/* 受信ヘッダ						*/
	DWORD		dwRecvIndex;	/* 受信Frameカレントインデックス	*/
	DWORD		dwRecvLen;		/* 受信バイト数						*/
	WORD		wCheckSum;		/* BCC値							*/
	WORD		wLoop;
	BYTE		bWkno[2];
	
	/* 受信Frameカレントインデックス取得 */
	dwRecvIndex = pRecvMsg->frameIndex;

	/* 受信バイト数の取得 */
	dwRecvLen = pRecvMsg->frameLen[dwRecvIndex];

	memcpy( &tRecvHead, &pRecvMsg->frame[dwRecvIndex][0], sizeof(tMcl_DataResponse) );

	/* ヘッダ部確認 */
	/* 局アドレス・PC番号の判定 */

	bWkno[0]= (BYTE)toupper(tRecvHead.kyoku_no[0]);	
	bWkno[1]= (BYTE)toupper(tRecvHead.kyoku_no[1]);	
	if( memcmp(&bWkno,&gMCAL_Profile.MCAL_PLC,sizeof(WORD)) != 0){
			return(-1L);
	}
	bWkno[0]= (BYTE)toupper(tRecvHead.pc_no[0]);	
	bWkno[1]= (BYTE)toupper(tRecvHead.pc_no[1]);	
	if( memcmp(&bWkno,&gMCAL_Profile.PC_No,sizeof(WORD)) != 0){
			return(-1L);
	}

	switch( tRecvHead.stx_code ){
		/* データフレーム */
		case MCODE_STX:
			/* BCC確認 */
			wCheckSum = MCL_calc_bcc( &pRecvMsg->frame[dwRecvIndex][1], (pRecvMsg->frameLen[dwRecvIndex]-3));
			if( memcmp( &wCheckSum,&pRecvMsg->frame[dwRecvIndex][dwRecvLen-2],sizeof(WORD)) != 0){
				/* NAK応答 */
				MCL_SendNaktoRut( MSumError );
				return( -2L );
			}
			/* 小文字が含まれる場合大文字へ変換 */
			for( wLoop=0;wLoop<pRecvMsg->frameLen[dwRecvIndex];wLoop++){
				pRecvMsg->frame[dwRecvIndex][wLoop]= (BYTE)toupper(pRecvMsg->frame[dwRecvIndex][wLoop]);
			}
			
			break;
		/* ACK応答 */
		case MCODE_ACK:
			return(0L);
			break;
		/* NAK応答 */
		case MCODE_NAK:
			return(0L);
			break;
	}

	return( 0L );
}

/*************************************************************
 *	0501：機種情報読み出し
 *		：FINS command → 計算機リンク command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCL_SerialtoFINS0501(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* MCLレスポンス			*/
){
	BYTE					*pData;			/* MBLKレスポンスバッファのポインタ	*/
	DWORD					dwRet;			/* 機種情報				*/
	BOOL					bFlg = FALSE;	/* 送信コマンド($05$01)	*/
	tFinsPduCommandCode		command;		/* 送信コマンド($05$01)	*/
	tMcl_readDevResponseCmd	response; 		/* MCLレスポンス		*/
	tMcl_readDevFinsResCmd	resFins; 		/* FINSレスポンス		*/


	/* 送信コマンドを取得 */
	memcpy( &command, pComFins->data, sizeof(tFinsPduCommandCode) );
	/* 受信コマンドを取得 */
	memcpy( &response, pRecvMsg->frame[0], sizeof(tMcl_readDevResponseCmd) );
	/* FINSレスポンスCMDを初期化 */
	memset( &resFins, 0x00, sizeof(tMcl_readDevFinsResCmd) );

	/* MRC, SRCの格納 */
	resFins.cmd.command.MRC = command.MRC;
	resFins.cmd.command.SRC = command.SRC;

	/* 機種情報読み出しCMDは複数Frameは対応しない→処理対象は先頭Frameのみ */
	pData = pRecvMsg->frame[0];
	/* メモリ読出の応答はデータフレーム */
	switch(*pData){
		/* 期待データ */
		case MCODE_STX:
			/* 終了コード(正常)を設定 */
			resFins.cmd.MRES = MRES_OK;
			resFins.cmd.SRES = SRES_OK;
			bFlg = TRUE;
			break;

		case MCODE_NAK:
		default:
			/* 終了コード(伝送路異常)を設定 */
			resFins.cmd.MRES = MRES_NO_MATCH;
			resFins.cmd.SRES = SRES_INACT_STATE;
			break;
	}

	if( bFlg == TRUE ){
		/* 機種情報を取得 */
		dwRet = MCL_GetDeviceKind( response.pcName );
		/* 機種情報を設定 */
		resFins.devKind[0] = (BYTE)(dwRet >> 8);	/* 上位ビット	*/
		resFins.devKind[1] = (BYTE)dwRet;			/* 下位ビット	*/
		/* メッセージ長の格納 */
		pResFins->dataSize = sizeof(tMcl_readDevFinsResCmd);
	}
	else{
		/* メッセージ長の格納 */
		pResFins->dataSize = sizeof(tMcl_readDevFinsResCmd)-sizeof(resFins.devKind);
	}

	/* FINSレスポンスの格納 */
	memcpy(pResFins->data, &resFins, pResFins->dataSize);

	if( bFlg == TRUE ){
		/* ACK応答を行う */
		MCL_SendAcktoRut();
	}
	return( mMakeFinishCode(MRES_OK,SRES_OK) );

}

/*************************************************************
 *	PC形名から機種情報に変換する
 *------------------------------------------------------------
 *	戻り値 : 機種情報
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD MCL_GetDeviceKind(
	BYTE *pcName		/* PC形名		*/
	)
{
	DWORD	dwRet = 0;	/* 戻り値		*/


	/* return valueをUSHORT型に変換 */
	switch( mMakeCommandCode(pcName[0], pcName[1]) ){
		/* Aシリーズ */
		case MCL_CPU_AOJ2HCPU:
		case MCL_CPU_A1CPU:
		case MCL_CPU_A2CPU:
		case MCL_CPU_A2ACPU:
		case MCL_CPU_A2ACPUS1:
		case MCL_CPU_A2CCPU:
		case MCL_CPU_A2USCPU:
		case MCL_CPU_A2CPUS1:
		case MCL_CPU_A3CPU:
		case MCL_CPU_A3ACPU:
		case MCL_CPU_A3HCPU:
		case MCL_CPU_A3UCPU:
		case MCL_CPU_A4UCPU:
		case MCL_CPU_AJ72P25:
		case MCL_CPU_AJ72LP25:
			dwRet = MCAL_A_SERIES;
			break;

		/* Fxシリーズ */
		case MCL_CPU_FX1S:
		case MCL_CPU_FXON:
			dwRet = MCAL_FX_SERIES;
			break;

		/* Fx3シリーズ */
		case MCL_CPU_FX3U:
			dwRet = MCAL_FX3_SERIES;
			break;

		/* FxSSシリーズ *//* ADD:MOGAMI */
		case MCL_CPU_FX2:
		case MCL_CPU_FX2N:
		case MCL_CPU_FX1N:
			dwRet = MCAL_SS_SERIES;
			break;

		default:
			dwRet = MCAL_FX3_SERIES;
			break;
	}
	return( dwRet );
}


