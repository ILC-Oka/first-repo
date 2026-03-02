/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2005
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <time.h>
#include <stddef.h>
//#include <sysglob.h>
#include <string.h>

typedef	long			int32;

#include <finspdu.h>
#include <FinsResp.h>
#include <FgwGenlib.h>
#include <FgwProfile.h>

#include "Multi_Unit.h"
#include "Multi_Common.h"
#include "Multi_Trans.h"
#include "errmsg.h"
#include "MBS_Proc.h"
#include "MBS_Error.h"
#include "MBS_Trans.h"

extern int 			gDeviceNo;


long	g_MBSCmdDelay = 0;	/* コマンド送信ディレイ */

tMBS_ConvertAddr	g_ConvertAddr;
tMBS_MaxDataLength	gMBS_MaxDataLength[255];
BYTE				gMBS_NODEADDR;			/* ノードアドレス			*/
BYTE				gRecvOTHER_FINS2804 = 0;/* FINS2804他宛て受信フラグ */


/*-------------------------------------------------------------
 * MBS_CRCコード詳細
 *-------------------------------------------------------------*/
/*CRC値上位バイト算出テーブル*/
const unsigned char auchCRCHi[256] = {	/* Table of CRC values for high-order byte */
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40 
};


/*CRC値下位バイト算出テーブル*/
const unsigned char auchCRCLo[256] = {	/* Table of CRC values for low-order byte */
0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04,
0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8,
0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC,
0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3, 0x11, 0xD1, 0xD0, 0x10,
0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38,
0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C,
0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26, 0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0,
0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4,
0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C,
0xB4, 0x74, 0x75, 0xB5, 0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0,
0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54,
0x9C, 0x5C, 0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98,
0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80, 0x40 
};


static	DWORD			MBS_SerialtoFinsEndCode( BYTE errCode );
static	DWORD			MBS_FINStoSerial0101(pFinsMsg pComFins, pMultiMsg pSendMsg);
static	DWORD			MBS_FINStoSerial0102(pFinsMsg pComFins, pMultiMsg pSendMsg);
static	DWORD			MBS_FINStoSerial2301(pFinsMsg pComFins, pMultiMsg pSendMsg);
static	DWORD			MBS_FINStoSerial0501(pFinsMsg pComFins, pMultiMsg pSendMsg);
static	DWORD			MBS_FINStoSerial2804(pFinsMsg pComFins, pMultiMsg pSendMsg);	/* <MD> */
static	DWORD			MBS_SerialtoFINS0101(pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);
static	DWORD			MBS_SerialtoFINS0102(pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);
static	DWORD			MBS_SerialtoFINS2301(pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);
static	DWORD			MBS_SerialtoFINS0501(pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);		/* <MD> */
static	DWORD			MBS_SerialtoFINS2804(pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);		/* <MD> */
static	WORD			MBS_GetCrcCode(unsigned char *puchMsg, unsigned short usDataLen);
static	BYTE			MBS_GetFuncCode( BYTE type, WORD cmd );
static	MBS_DeviceType	MBS_GetDeviceType( BYTE bFinsCode );
static	short			MBS_CheckRecvComp( MBS_SerCmdCode CmdCode, DWORD msgLen );		/* <MD> */
static	short			MBS_GetResponseLen( MBS_SerCmdCode CmdCode );					/* <MD> */
static	BYTE			MBS_GetNodeAddr( pFinsMsg	pComFins );
static	WORD			MBS_DeviceCheck( BYTE type, WORD cmd );
static	int32			MBS_GetConvertInfo( BYTE bSlave, BYTE bType, WORD *pFinsAddr);
static	DWORD			MBS_FinsReceiver(pFinsMsg RecvFins, DWORD dwTimeOut);

WORD MBS_GetCrcCode(
	unsigned char *puchMsg, 
	unsigned short usDataLen
	)
{
	/* CRC is XOR of all bytes after Slave Address upto Data */
		unsigned char uchCRCHi = 0xFF ;
		unsigned char uchCRCLo = 0xFF ;
		unsigned uIndex ;

		while (usDataLen--){
		uIndex = uchCRCHi ^ *puchMsg++ ;
		uchCRCHi = uchCRCLo ^ auchCRCHi[uIndex] ;
		uchCRCLo = auchCRCLo[uIndex] ;
	}
	return( (WORD)(uchCRCHi<<8|uchCRCLo) );
}

/*************************************************************
 * 2009.07.31	[NSV821C] Modbusビット読出し対応 kajikawa	
 * FINSアドレス種別によりビット読出しの処理を切り替える
 *------------------------------------------------------------
 *	戻り値 : TRUE  : FINSアドレス種別が0x30,0x00,0x31,0x01のどれか
 *			 FALSE : 上記以外
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
BOOL IS_BITREAD(
		BYTE type		/* FINSアドレス種別コード	*/
	)
{

	switch( type ){
		case MBS_TYPE_CB_BIT:
		case MBS_TYPE_CB_BIT2:
		case MBS_TYPE_IB_BIT:
		case MBS_TYPE_IB_BIT2:
			return TRUE;

		default:
			break;
	}
	return FALSE;
}

/*************************************************************
 *	MBS終了コードをFINS終了コードに変換する
 *------------------------------------------------------------
 *	戻り値 : FINS終了コード
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD MBS_SerialtoFinsEndCode(
	BYTE errCode		/* MBSの終了コード	*/
	)
{
	BYTE	byMRES;		/* FINSのMRES 	*/
	BYTE	bySRES;		/* FINSのSRES 	*/
	DWORD	dwRet;		/* 戻り値		*/

#ifdef __OPLOG__
		DBGP(("Line:%d Serial to FinsEndCode called.\n",__LINE__));
#endif

	/* return valueをUSHORT型に変換 */
	switch( errCode ){
		/* エラーコード */
		case MBS_FUNC_ERR:		/* ファンクションコードエラー			*/
			byMRES = MRES_FORM_ERR;	bySRES = SRES_FORM_ERR;			/* コマンドフォーマットエラー	*/
			break;
		case MBS_REGISTER_ERR:	/* レジスタ番号不良エラー				*/
			byMRES = MRES_PARA_ERR;	bySRES = SRES_START_ADDR_ERR;	/* アドレス範囲外指定エラー		*/
			break;
		case MBS_FACTOR_ERR:	/* 個数不良エラー						*/
			byMRES = MRES_PARA_ERR;	bySRES = SRES_ADDR_RANGE_ERR;	/* コマンド長オーバー			*/
			break;
		case MBS_DATA_ERR:		/* データ設定エラー						*/
			byMRES = MRES_NO_UNIT;	bySRES = SRES_BASE_NO_NEED;		/* 書込エラー					*/
			break;
		case MBS_WRITE_ERR:		/* 書込モードエラー						*/
			byMRES = MRES_NO_MATCH;	bySRES = SRES_DIFF_MODE3;		/* 動作モードエラー				*/
			break;
		case MBS_MAINCIRCUIT_ERR:/* 主回路低電圧中書込エラー			*/
			byMRES = MRES_UNIT_ERR;	bySRES = SRES_APPO_UNIT_ERR;	/* 指定ユニットの異常			*/
			break;
		case MBS_NUMBER_ERR:	/* 定数処理中の書込エラー				*/
			byMRES = MRES_OTHER_ERR;bySRES = SRES_BUF_BUSY;			/* 相手ノードビジー				*/
			break;

		default:
			/* 通信コントローラ異常(0x0301) */
			byMRES = MRES_CTRL_ERR;
			bySRES = SRES_COM_CTRL_ERR;
			break;
	}

	/* 終了コード生成	*/
	dwRet = mMakeFinishCode( byMRES, bySRES );

#ifdef __OPLOG__
	DBGP(("Line:%d Return Endcode=%X\n",__LINE__,dwRet);
#endif

	return (dwRet);
}
/*************************************************************
 *	FINSコマンドフレームからMBSコマンドフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/11* Modbus対応						TCS 若森
 **************************************************************/
DWORD MBS_FINStoSerial( void )
{
	pFinsMsg			pComFins;		/* FINS command Massege		*/
	pMultiMsg			pSendMsg;		/* MBS Send Massage			*/
	DWORD				dwRet;
	tFinsPduCommandCode	code;			/* コマンドコード			*/

#ifdef __OPLOG__
		DBGP(("Line:%d FINStoSerial called.\n",__LINE__));
#endif

	/* 初期設定 */
	pComFins	= &(sd.finsCommand);		/* CProcからのFINS受信データ	*/
	pSendMsg	= &(sd.serialCommand);	/* RUTへ送信するシリアルデータ	*/
	/* コマンドコードを取得 */
	memcpy( &code, pComFins->data, sizeof(tFinsPduCommandCode) );

	/* 要求を分析 (1~2byte目) */
	switch( mMakeCommandCode(code.MRC, code.SRC) ){
		/* 変数エリアの読出 */
		case FINS0101:
			dwRet = MBS_FINStoSerial0101( pComFins, pSendMsg );
			break;

		/* 変数エリアの書込 */
		case FINS0102:
			dwRet = MBS_FINStoSerial0102( pComFins, pSendMsg );
			break;

		/* 強制Set/Reset */
		case FINS2301:
			dwRet = MBS_FINStoSerial2301( pComFins, pSendMsg );
			break;

		/* コントローラ情報読出 */
		case FINS0501:
			dwRet = MBS_FINStoSerial0501( pComFins, pSendMsg );		/* <MD> */
			break;

/* <MD> ↓ */
		/* シリアルゲートウェイ(Modbus)コマンド */
		case FINS2804:
			dwRet = MBS_FINStoSerial2804( pComFins, pSendMsg );
			break;
/* <MD> ↑ */

		/* 未定義コマンド */
		default:
			dwRet = mMakeFinishCode( MRES_NO_DEF_ERR, SRES_NO_DEF_COM );
			break;
	}

	return( dwRet );
}
/*************************************************************
 *	MBSレスポンスフレームからFINSレスポンスフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 FINS0102のデータ書込を送信する場合：-1
 *			 異常 : 上記以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/18* Modbus対応						TCS 若森
 **************************************************************/
DWORD MBS_SerialtoFINS( void )
{
	pFinsMsg	pComFins;		/* Fins	command	massege					*/
	pFinsMsg	pResFins;		/* Fins response massege				*/
	pMultiMsg	pRecvMsg;		/* MBS receive massage					*/
	DWORD		dwRet;			/* 戻り値								*/
	tFinsPduCommandCode	tCmd;	/* コマンドコード						*/

#ifdef __OPLOG__
	DBGP(("Line:%d SerialtoFINS called.\n",__LINE__));
#endif

	/* 初期設定	*/
	pComFins = &(sd.finsCommand);		/* CProcからのFINS受信データ	*/
	pResFins = &(sd.finsResponse);		/* CProcへ返すFINSデータ		*/
	pRecvMsg = &(sd.serialResponse);	/* RUTからのシリアル受信データ	*/

	/* 先頭24Byteを取得 */
	memcpy(&tCmd, pComFins->data, sizeof(tFinsPduCommandCode));

	/* レスポンスフレームの生成処理(MBS→FINS) */
	/* 要求を分析 */
	switch( mMakeCommandCode(tCmd.MRC, tCmd.SRC) ){
		/* 変数エリアの読出 */
		case FINS0101:
			dwRet = MBS_SerialtoFINS0101( pComFins, pResFins, pRecvMsg );
			break;

		/* 変数エリアの書込 */
		case FINS0102:
			dwRet = MBS_SerialtoFINS0102( pComFins, pResFins, pRecvMsg );
			break;

		/* 強制セット・リセット */
		case FINS2301:
			dwRet = MBS_SerialtoFINS2301( pComFins, pResFins, pRecvMsg );
			break;

		/* コントローラ情報読出 */
		case FINS0501:
			dwRet = MBS_SerialtoFINS0501( pComFins, pResFins, pRecvMsg );	/* <MD> */
			break;

/* <MD> ↓ */
		/* シリアルゲートウェイ(Modbus)コマンド */
		case FINS2804:
			dwRet = MBS_SerialtoFINS2804( pComFins, pResFins, pRecvMsg );
			break;
/* <MD> ↑ */

		/* 0401 未定義コマンド */
		default:
			dwRet = mMakeFinishCode( MRES_NO_DEF_ERR, SRES_NO_DEF_COM );
			break;
	}

#ifdef MVEN_MSG_DUMP
	{
		int	iLoop;

		DBGPRN(("Line:%d FINSSendData(%d):",pResFins->dataSize,__LINE__));
		for( iLoop=0; iLoop<pResFins->dataSize; iLoop++ ){
			DBGPRN(("%02X ",pResFins->data[iLoop]));
		}
		DBGPRN(("\n"));
	}
#endif

	return( dwRet );
}
/*************************************************************
 *	0101：変数エリアの読出
 *		：FINS command → MBS command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/11* Modbus対応						TCS 若森
 **************************************************************/
DWORD MBS_FINStoSerial0101(
	pFinsMsg	pComFins,						/* FINSコマンド						*/
	pMultiMsg	pSendMsg						/* MBSコマンド						*/
	)
{
	MBS_DeviceType		 	devType;			/* MBSデバイスタイプ			 	*/
	pMulti_FinsPduReadCmd	pFinsCommand;		/* FINSコマンドバッファのポインタ	*/
	pMBS_SerReadCmd			pSerCommand;		/* Serialコマンドバッファのポインタ	*/
	WORD					wAddress;			/* 読出開始アドレス					*/
	WORD					wfactor;			/* 読出要素数(WORD型)				*/
	WORD					wCrc;				/* CRCコード(WORD型)				*/
	WORD					wErrCode;			/* FINSエラーコード					*/
	DWORD	dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ				*/
	BYTE					bfuncCode;			/* ファンクションコード				*/
	WORD					wFactorMAX;			/* Modbus要素数MAX					*/	/* <MD> */

	DBGP(("Line:%d FINStoSerial0101(Read) called.\n",__LINE__));

	/* FINSコマンド取り出し */
	pFinsCommand = (pMulti_FinsPduReadCmd)pComFins->data;
	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMBS_SerReadCmd)pSendMsg->msg;

	/* コマンド長の確認 */
	if( dwDataSize > MBS_FINS_CMDLEN0101 ){								/* 8バイト越える */
		DBGP(("Line:%d Command Size Over Err:0x1001\n",__LINE__));
		return ( mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER ));	/* 0x1001 */
	}
	else if( dwDataSize < MBS_FINS_CMDLEN0101 ){						/* 8バイト未満 */
		DBGP(("Line:%d Command Size Under Err:0x1002\n",__LINE__));
		return ( mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS ));	/* 0x1002 */
	}

/* <MD> ↓ */
	/* ノードアドレスからスレーブアドレスを取得する */
	gMBS_NODEADDR = MBS_GetNodeAddr( pComFins );
	/* スレーブアドレスはFINSヘッダのノードアドレスから-1する */
	gMBS_NODEADDR = gMBS_NODEADDR - 1;

	/* FINS0101のスレーブアドレス0はサポート外 */
	/* またはノードアドレスが範囲外(254以上)の場合 */
	if((!gMBS_NODEADDR) || (MBS_NODE_MAX < gMBS_NODEADDR)){
		/* ノードアドレス範囲外エラー : 0x2001 */
		return( mMakeFinishCode(MRES_DIS_READ,SRES_WRITE_ONLY) );
	}
	else{
		/* HostTypeチェック */
		/* ホストタイプがModbus機器(32、33)の場合か */
		if((gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_Modicon) ||
		   (gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
			if( 247 < gMBS_NODEADDR ){
				/* ノードアドレス範囲外エラー : 0x2001 */
				return( mMakeFinishCode(MRES_DIS_READ,SRES_WRITE_ONLY) );
			}
			else{
				/* スレーブアドレス格納 */
				pSerCommand->slaveId = gMBS_NODEADDR;
			}
		}
		else{	/* Modbus機器以外 */
			/* スレーブアドレス格納 */
			pSerCommand->slaveId = gMBS_NODEADDR;
		}
	}

	/* 読出最大数が期待範囲外だった場合 */
	wfactor = (WORD)GETCHANNEL(pFinsCommand->factor);

	/* HostTypeチェック */
	/* ホストタイプがModbus機器(32、33)の場合か */
	if((gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_Modicon) ||
	   (gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
		/* Hosttable.iniから取り出した要素数MAXをセットする */
	   	/* ModBusビット読出し対応 kajikawa */
		/* FINSアドレス種別が0x30,0x00,0x31,0x01のどれか */
		if(IS_BITREAD(pFinsCommand->type)) {
			wFactorMAX = gMBS_MaxDataLength[gMBS_NODEADDR].w0101BITMAX;
		}else{
			wFactorMAX = gMBS_MaxDataLength[gMBS_NODEADDR].by0101MAX;
		}
		if( wfactor > wFactorMAX ){
		/* 要素数オーバー */
			DBGP(("Line:%d factor Size Over Err:0x1104\n",__LINE__));
			return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));	/* 0x1104	*/
		/* 要素数がゼロの場合→ パラメータ異常 : 0x110C */
		}else if( wfactor == 0 ){
			DBGP(("Line:%d Read Data Num Err:0x110C\n",__LINE__));
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
		}
	}
	else{	/* Modbus機器以外 */
		if( wfactor > MBS_READ_NUM_MAX ){
		/* 要素数オーバー */
			DBGP(("Line:%d factor Size Over Err:0x1104\n",__LINE__));
			return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));	/* 0x1104	*/
		/* 要素数がゼロの場合→ パラメータ異常 : 0x110C */
		}else if( wfactor == 0 ){
			DBGP(("Line:%d Read Data Num Err:0x110C\n",__LINE__));
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
		}
	}
/* <MD> ↑ */ 

 	/*FINSの変数種別とコマンドコードが対応するデバイスをチェック */
	wErrCode = MBS_DeviceCheck( pFinsCommand->type, FINS0101 );
	/* サポートしない変数種別が指定されていた場合 */
	if( wErrCode != mMakeFinishCode(MRES_OK,SRES_OK) ){
		/* エラー復帰 */
		return( wErrCode );
	}

	/* FINSの変数種別からデバイスタイプを特定する */
	devType = MBS_GetDeviceType( pFinsCommand->type );
	/* FINS種別エラーの場合 */
	if( devType == MBS_DEVICE_UNKNOWN ){
		DBGP(("Line:%d Device Kind Err:0x1101\n",__LINE__));
		/* パラメータ異常: 0x1101 */
		return( mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND ));
	}

	/* FINSの変数種別を特定する */
	bfuncCode = MBS_GetFuncCode( pFinsCommand->type, FINS0101 );
	/* ファンクションコードエラーの場合 */
	if( !bfuncCode ){	/* <MD> */
		DBGP(("Line:%d Function Code Err\n",__LINE__));
		/* パラメータ異常: 0x1101 */
		return( mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND ));
	}

	/* FINSの変数種別を格納 */
	pSerCommand->funcCode = bfuncCode;

	/* BITデバイス時 */
	if( devType == MBS_DEVICE_BIT ){
		/* 読出開始アドレス格納 */
		wAddress = (WORD)GETCHANNEL(pFinsCommand->offset);
		/*2006.10.03 最上 安川MP対応*/
		if( MBS_GetConvertInfo( pSerCommand->slaveId, pFinsCommand->type, &wAddress) < 0){
			/* パラメータ異常: 0x1104 */
			return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));
		}
		
		/* ModBusビット読出し対応 kajikawa */
		/* FINSアドレス種別が0x30,0x00,0x31,0x01のどれか */
		if(IS_BITREAD(pFinsCommand->type)) {
			wAddress = wAddress * 16 + pFinsCommand -> relay;
		}else{
			wAddress = wAddress*16;
			/* BITデバイスの時、要素数は要素数×16 */
			wfactor = wfactor*16;
		}
		SETCHANNEL(pSerCommand->addr, wAddress);
		
		DBGP(("Line:%d Case:BIT Make a Factor*16\n",__LINE__));
		DBGP(("Line:%d Result Factor = 0x%02X\n",__LINE__,wfactor));
	}else{
		/* 読出開始アドレス格納 */
		wAddress = (WORD)GETCHANNEL(pFinsCommand->offset);
		/*2006.10.03 最上 安川MP対応*/
		if( MBS_GetConvertInfo( pSerCommand->slaveId, pFinsCommand->type, &wAddress) < 0){
			/* パラメータ異常: 0x1104 */
			return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));
		}
		SETCHANNEL(pSerCommand->addr, wAddress);
		/* WORDデバイスの時は値を変更する必要なし */
		DBGP(("Line:%d Case:WORD StayFactor\n",__LINE__));
	}

	/* 要素数を格納 */
	SETCHANNEL(pSerCommand->readNum, wfactor);
	DBGP(("Line:%d CRC called\n",__LINE__));
	/*巡回冗長検査データCRCを算出*/
	wCrc = (WORD)MBS_GetCrcCode( (unsigned char*)&pSerCommand->slaveId, (unsigned short)CRCLEN0101 );
	/*CRCを格納*/
	SETCHANNEL(pSerCommand->crc, wCrc);
	DBGP(("Line:%d CRC value = %02X\n",__LINE__,wCrc));

	/* シリアルコマンド長を格納 */
	pSendMsg->msgLen = sizeof(tMBS_SerReadCmd);
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );
	DBGP(("Line:%d FINStoSerial0101 Exit.\n",__LINE__));
	return( mMakeFinishCode( MRES_OK, SRES_OK ));
}

/*************************************************************
 *	FINSの変数種別からMBSファンクションコードに変換
 *------------------------------------------------------------
 *	戻り値 : 	ファンクションコード
 *					MBS_FUNC_0101_IB
 *					MBS_FUNC_0101_CB
 *					MBS_FUNC_0101_IR
 *					MBS_FUNC_0101_HR
 *					MBS_FUNC_0102_CB
 *					MBS_FUNC_0102_HR
 *					MBS_FUNC_0102_SINGLE_HR
 *					MBS_FUNC_0102_2301_CB
 *					MBS_FUNC_0501_normal
 *				エラーコード
 *					-1
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/11* Modbus対応						TCS 若森
 **************************************************************/
BYTE MBS_GetFuncCode( BYTE type, WORD cmd )
{
	BYTE bFCode; /* ファンクションコード */

	DBGP(("Line:%d GetFuncCode called.\n",__LINE__));

	/* FINS0101 */
	if( cmd == FINS0101 ){
		switch( type ){
			case MBS_TYPE_IB:				/* InputBit					*/
			case MBS_TYPE_IB_ABS:			/* InputBit					*/

			/* 2009.07.31	[NSV821C] Modbusビット読出し対応 kajikawa */
			case MBS_TYPE_IB_BIT:			/* InputBit					*/
			case MBS_TYPE_IB_BIT2:			/* InputBit					*/
				bFCode = MBS_FUNC_0101_IB;	/* MBS読出Input Bit			*/
				break;

			case MBS_TYPE_CB_WORD:			/* Coil Word Access 		*/
			case MBS_TYPE_CB_WORD_ABS:
			case MBS_TYPE_CB_WORD2:			/* Coil Word Access 		*/
/* <MD> ↓ */
			case MBS_TYPE_CB_BIT:			/* Coil Bit Access			*/
			case MBS_TYPE_CB_BIT_ABS:
			case MBS_TYPE_CB_BIT2:			/* Coil Bit Access			*/
/* <MD> ↑ */
				bFCode = MBS_FUNC_0101_CB;	/* MBS読出Coil Bit			*/
				break;

			case MBS_TYPE_IR:				/* Input Register			*/
			case MBS_TYPE_IR_ABS:			/* Input Register			*/
				bFCode = MBS_FUNC_0101_IR;	/* MBS読出Input Register	*/
				break;

			case MBS_TYPE_HR_WORD:			/* Holding Register			*/
			case MBS_TYPE_HR_WORD_ABS:
/* <MD> ↓ */
			case MBS_TYPE_HR_BIT:			/* Holding Register			*/
/* <MD> ↑ */
				bFCode = MBS_FUNC_0101_HR;	/* MBS読出Holding Register	*/
				break;

			default:
				/* エラーコードを返す */
				bFCode = 0;
				break;
		}
	}

	/* FINS0102 */
	if( cmd == FINS0102 ){
		switch( type ){
			case MBS_TYPE_CB_WORD:			/* Coil Word Access 		*/
			case MBS_TYPE_CB_WORD_ABS:
			case MBS_TYPE_CB_WORD2:			/* Coil Word Access 		*/
				bFCode = MBS_FUNC_0102_CB;		/* MBS書込Coil Bit			*/
				break;

/* <MD> ↓ */
			case MBS_TYPE_CB_BIT:			/* Coil Bit Access 		*/
			case MBS_TYPE_CB_BIT_ABS:
			case MBS_TYPE_CB_BIT2:			/* Coil Bit Access 		*/
				/* HostTypeチェック */
				/* ホストタイプがModbus機器(32、33)の場合か */
				if((gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_Modicon) ||
				   (gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
					/* Modbusサポートデバイス */
					if( 1 == gMBS_MaxDataLength[gMBS_NODEADDR].w0102BITMAX ){
						/* 要素数が1の場合 */
						bFCode = MBS_FUNC_0102_2301_CB;	/* MBS1ch書込Coil Bit		*/
					}
					else{
						bFCode = MBS_FUNC_0102_CB;		/* MBS書込Coil Bit			*/
					
					}
				}
				else{	/* Modbus機器以外 */
					/* エラーコードを返す */
					bFCode = 0;
				}
				break;
/* <MD> ↑ */

/* <MD> ↓ */
			case MBS_TYPE_HR_WORD:			/* Holding Register			*/
			case MBS_TYPE_HR_WORD_ABS:
			case MBS_TYPE_HR_BIT:			/* Holding Register			*/
				/* HostTypeチェック */
				/* ホストタイプがModbus機器(32、33)の場合か */
				if((gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_Modicon) ||
				   (gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
					/* Modbusサポートデバイス */
					if( 1 == gMBS_MaxDataLength[gMBS_NODEADDR].by0102MAX ){
						/* 要素数が1の場合 */
						bFCode = MBS_FUNC_0102_SINGLE_HR;	/* MBS1ch書込Holding Register	*/
					}
					else{
						bFCode = MBS_FUNC_0102_HR;			/* MBS書込Holding Register		*/
					
					}
				}
				else{	/* Modbus機器以外 */
					if( type==MBS_TYPE_HR_BIT ){	/* Holding Register(BIT) */
						/* エラーコードを返す */
						bFCode = 0;
					}else{
						bFCode = MBS_FUNC_0102_HR;			/* MBS書込Holding Register		*/
					}
				}
/* <MD> ↑ */
				break;

			default:
				/* エラーコードを返す */
				bFCode = 0;
				break;
		}
	}

	/* FINS2301 */
	if( cmd == FINS2301 ){
		/* Coil(bit accress)のみ */
		if( (type==MBS_TYPE_CB_BIT) || (type==MBS_TYPE_CB_BIT2) || (type==MBS_TYPE_CB_BIT_ABS) ){
			/* MBS接点書込Input Bit */
/* <MD> ↓ */
			bFCode = MBS_FUNC_0102_2301_CB;
/* <MD> ↑ */
		}else{
		/* エラーコードを返す */
			bFCode = 0;
		}
	}

	/* FINS0501 */
	if( cmd == FINS0501 ){
		bFCode = MBS_FUNC_0501_normal;		/* MBS機種情報読出		*/
	}

	DBGP(("Line:%d Return Function Code = 0x%02X\n",__LINE__,bFCode));


	return( bFCode );
}
/*************************************************************
 *FINSの変数種別とコマンドコードが対応するデバイスをチェック
 *------------------------------------------------------------
 *	戻り値 : 終了コード
 *		mMakeFinishCode( MRES_OK, SRES_OK )		
 *		mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND )
 *		mMakeFinishCode(MRES_DIS_WRITE, SRES_READ_ONLY )
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/11* Modbus対応						TCS 若森
 **************************************************************/
WORD MBS_DeviceCheck( BYTE type, WORD cmd )
{
	WORD wRet = 0;	/* 戻り値 */


	DBGP(("Line:%d DeviceCheck called.\n",__LINE__));

	/* FINS0101 */
	if( cmd == FINS0101 ){
		switch( type ){
			/* サポートデバイスの一覧 */
			case MBS_TYPE_IB:				/* InputBit					*/
			case MBS_TYPE_IB_ABS:			/* InputBit					*/
			case MBS_TYPE_CB_WORD:			/* Coil Word Access 		*/
			case MBS_TYPE_CB_WORD_ABS:
			case MBS_TYPE_CB_WORD2:			/* Coil Word Access 		*/
			case MBS_TYPE_IR:				/* Input Register			*/
			case MBS_TYPE_IR_ABS:			/* Input Register			*/
			case MBS_TYPE_HR_WORD:			/* Holding Register			*/
			case MBS_TYPE_HR_WORD_ABS:
				/* サポート範囲内 */
				wRet = mMakeFinishCode( MRES_OK, SRES_OK );
				break;

/* <MD> ↓ */
			/* 2009.07.31	[NSV821C] Modbusビット読出し対応 kajikawa */
			case MBS_TYPE_IB_BIT:			/* Input Bit Access			*/
			case MBS_TYPE_IB_BIT2:			/* Input Bit Access			*/

			case MBS_TYPE_CB_BIT:			/* Coil Bit Access			*/
			case MBS_TYPE_CB_BIT_ABS:
			case MBS_TYPE_CB_BIT2:			/* Coil Bit Access 			*/
			case MBS_TYPE_HR_BIT:			/* Holding Register			*/
				/* HostTypeチェック */
				/* ホストタイプがModbus機器(32、33)の場合か */
				if((gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_Modicon) ||
				   (gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
					/* Modbusサポートデバイス */
					/* サポート範囲内 */
					wRet = mMakeFinishCode( MRES_OK, SRES_OK );
				}
				else{	/* Modbus機器以外 */
					/* サポート外デバイス → パラメータ異常: 0x1101 */
					wRet = mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );
				}
				break;
/* <MD> ↑ */

			/* サポート外デバイス */
			default:
				DBGP(("Line:%d type = %X: unsupport type.[FINS0101]\n",__LINE__,type));
				/* パラメータ異常: 0x1101 */
				wRet = mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );
				break;
		}
	}

	/* FINS0102 */
	if( cmd == FINS0102 ){
		switch( type ){
			/* サポートデバイスの一覧 */
			case MBS_TYPE_CB_WORD:
			case MBS_TYPE_CB_WORD_ABS:
			case MBS_TYPE_CB_WORD2:
			case MBS_TYPE_HR_WORD:
			case MBS_TYPE_HR_WORD_ABS:
				/* サポート範囲内 */
				wRet = mMakeFinishCode( MRES_OK, SRES_OK );
				break;

/* <MD> ↓ */
			case MBS_TYPE_CB_BIT:
			case MBS_TYPE_CB_BIT_ABS:
			case MBS_TYPE_CB_BIT2:
			case MBS_TYPE_HR_BIT:
				/* HostTypeチェック */
				/* ホストタイプがModbus機器(32、33)の場合か */
				if((gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_Modicon) ||
				   (gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
					/* Modbusサポートデバイス */
					/* サポート範囲内 */
					wRet = mMakeFinishCode( MRES_OK, SRES_OK );
				}
				else{	/* Modbus機器以外 */
					/* サポート外デバイス → パラメータ異常: 0x1101 */
					wRet = mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );
				}
				break;
/* <MD> ↑ */

			/* Read Onlyデバイスの一覧 */
			case MBS_TYPE_IB:
			case MBS_TYPE_IB_ABS:
			case MBS_TYPE_IR:
			case MBS_TYPE_IR_ABS:
				DBGP(("Line:%d type = %X: read only type.[FINS0102]\n",__LINE__,type));
				/* Read Onlyエラー: 0x2101 */
				wRet = mMakeFinishCode( MRES_DIS_WRITE, SRES_READ_ONLY );
				break;

			/* サポート外デバイス */
			default:
				DBGP(("Line:%d type = %X: unsupport type.[FINS0102]\n",__LINE__,type));
				/* パラメータ異常: 0x1101 */
				wRet = mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );
				break;
		}
	}

	/* FINS2301 */
	if( cmd == FINS2301 ){
		/* サポートデバイスはCoil(bit accress)のみ */
		if( (type==MBS_TYPE_CB_BIT) || (type==MBS_TYPE_CB_BIT2) || (type==MBS_TYPE_CB_BIT_ABS) ){
			/* サポート範囲内 */
			wRet = mMakeFinishCode( MRES_OK, SRES_OK );
		}
		/* サポート外デバイス */
		else{
				DBGP(("Line:%d type = %X: unsupport type.[FINS2301]\n",__LINE__,type));
			/* パラメータ異常: 0x1101 */
			wRet = mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );
		}
	}

	/* FINS0501 */
	if( cmd == FINS0501 ){
	/* 0501は全デバイスに対応する */
		wRet = mMakeFinishCode( MRES_OK, SRES_OK );
	}

	/* 終了コードを戻り値とする */
	return( wRet );
}

/*************************************************************
 *	FINSの変数種別からMBSデバイスタイプに変換
 *------------------------------------------------------------
 *	戻り値 : 	デバイスタイプ
 *					MBS_DEVICE_BIT
 *					MBS_DEVICE_WORD
 *					MBS_DEVICE_UNKNOWN
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/11* Modbus対応						TCS 若森
 **************************************************************/
MBS_DeviceType MBS_GetDeviceType( BYTE bFinsCode )
{
	MBS_DeviceType ret;

	DBGP(("Line:%d GetDeviceType called.\n",__LINE__));

	/* FINSの変数種別で処理分け */
	switch( bFinsCode ){
		/* 2009.07.31	[NSV821C] Modbusビット読出し対応 kajikawa */
		case MBS_TYPE_IB_BIT:
		case MBS_TYPE_IB_BIT2:

		case MBS_TYPE_IB:
		case MBS_TYPE_IB_ABS:
		case MBS_TYPE_CB_BIT:
		case MBS_TYPE_CB_BIT_ABS:
		case MBS_TYPE_CB_BIT2:
		case MBS_TYPE_CB_WORD:
		case MBS_TYPE_CB_WORD_ABS:
		case MBS_TYPE_CB_WORD2:
			ret = MBS_DEVICE_BIT;
			DBGP(("Line:%d Return DeviceType = MBS_DEVICE_BIT\n",__LINE__));
			break;

		case MBS_TYPE_IR:
		case MBS_TYPE_IR_ABS:
		case MBS_TYPE_HR_WORD:
		case MBS_TYPE_HR_WORD_ABS:
		case MBS_TYPE_HR_BIT:		/* <MD> */
			ret = MBS_DEVICE_WORD;
			DBGP(("Line:%d Return DeviceType = MBS_DEVICE_WORD\n",__LINE__));
			break;

		default:
			ret = MBS_DEVICE_UNKNOWN;
			DBGP(("Line:%d Return DeviceType = MBS_DEVICE_UNKNOWN\n",__LINE__));
			break;
	}

	return( ret );
}
/*************************************************************
 *	0101：変数エリアの読出
 *		：MBS response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MBS_SerialtoFINS0101(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* MBSレスポンス			*/
	)
{
	DWORD						dwRet;				/* FINS終了コード							*/
	pMulti_FinsPduReadCmd		pFinsCommand;		/* FINSコマンドバッファのポインタ			*/
	pMulti_FinsPduReadVarRes	pFinsResCmd; 		/* 変数エリアの読出レスポンスバッファ		*/
	pMBS_SerReadCmdNormal		pSerCmdNormal;		/* Serialコマンドレスポンス(正常)バッファ	*/
	pMBS_SerReadCmdNor			pSerCmdNor;			/* Serialコマンドレスポンス(正常)レスポンスデータ分ありバッファ*/
	pMBS_SerCmderr				pSerCmderr;			/* Serialコマンドレスポンス(異常)バッファ	*/
	const BYTE					*pStartNo;			/* 読出データ先頭アドレス 					*/
	BYTE						*pSerialStartNo;	/* シリアルコマンド読出データ先頭アドレス	*/
	BYTE 						loopCount;			/* ループ回数カウント用 					*/
	BYTE						data1;				/* 読出データ格納場所(下位8ビット)			*/
	BYTE						data2;				/* 読出データ格納場所(上位8ビット)			*/
	WORD						wfactor;			/* 読出要素数(WORD型)						*/
	MBS_DeviceType				devType;			/* MBSデバイスタイプ						*/

	DBGP(("Line:%d SerialtoFINS0101(Read) called.\n",__LINE__));

	/*FINSレスポンスのポインタを取得*/
	pFinsResCmd = (pMulti_FinsPduReadVarRes)pResFins->data;
	/* FINSコマンド取り出し */
	pFinsCommand = (pMulti_FinsPduReadCmd)pComFins->data;
	/*レスポンスの判定を行う（正常レスポンス or 異常レスポンス）*/
	pSerCmdNormal = (pMBS_SerReadCmdNormal)pRecvMsg->frame[0];

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->responseCode.command.MRC = pFinsCommand->code.MRC;
	pFinsResCmd->responseCode.command.SRC = pFinsCommand->code.SRC;


	/* 先頭Bitが立っているか確認 */
	/* MASK結果がゼロ→正常 */
	DBGP(("Line:%d Head of Bit is FuncMASK\n",__LINE__));

	if( (pSerCmdNormal->funcCode & MBS_FUNCMASK) == 0 ){
		DBGP(("Line:%d FuncMASK Result is OK → RUT NormalResponse\n",__LINE__));
		/* 正常系レスポンスフォーマットにキャスト */
		pSerCmdNor = (pMBS_SerReadCmdNor)pRecvMsg->frame[0];

		/* FINSの変数種別からデバイスタイプを特定する */
		devType = MBS_GetDeviceType( pFinsCommand->type );
		/* FINS種別エラーの場合 */
		if( devType == MBS_DEVICE_UNKNOWN ){
			/* 0x1101 */
			DBGP(("Line:%d DeviceType Err\n",__LINE__));
			return( mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND ));
		}

		/* 読出要素数格納 */
		wfactor = (WORD)GETCHANNEL(pFinsCommand->factor);
		/* 読出開始アドレス格納 */
		pStartNo = pSerCmdNor->data;
		pSerialStartNo = pFinsResCmd->data;
		
		/* ModBusビット読出し対応 kajikawa */
		/* FINSアドレス種別が0x30,0x00,0x31,0x01のどれか */
		if(IS_BITREAD(pFinsCommand->type)) {
			WORD remaining_bits = wfactor; /*<処理しなければいけないデータの残ビット数*/
			/* 処理しなければならないデータが8ビット以上ある間は8ビットずつ処理する */
			while ( remaining_bits >= 8 ) {
				const BYTE current_byte = *(pStartNo++);
				*(pSerialStartNo++) = (current_byte & 0x01) ? 1 : 0;
				*(pSerialStartNo++) = (current_byte & 0x02) ? 1 : 0;
				*(pSerialStartNo++) = (current_byte & 0x04) ? 1 : 0;
				*(pSerialStartNo++) = (current_byte & 0x08) ? 1 : 0;
				*(pSerialStartNo++) = (current_byte & 0x10) ? 1 : 0;
				*(pSerialStartNo++) = (current_byte & 0x20) ? 1 : 0;
				*(pSerialStartNo++) = (current_byte & 0x40) ? 1 : 0;
				*(pSerialStartNo++) = (current_byte & 0x80) ? 1 : 0;
				remaining_bits -= 8;
			}
			/* 端数のビットがあれば処理する */
			if ( remaining_bits != 0 ){
				BYTE current_byte = *pStartNo;
				for( loopCount=0; loopCount<remaining_bits; ++loopCount )
				{
					*(pSerialStartNo++) = (current_byte & 0x01) ? 1 : 0;
					current_byte >>= 1;
				}
			}
			pResFins->dataSize = sizeof(tFinsPduResponseCode)+wfactor;
		} else {
			/* 読出要素数分ループ */
			for( loopCount=0; loopCount<wfactor; ++loopCount ){
				data1 = *(pStartNo++);		/* BYTEデータ取り出し	*/
				data2 = *(pStartNo++);		/* 次BYTEデータ取り出し	*/

				/* BITデバイスの場合 */
				if( devType == MBS_DEVICE_BIT ){
					/* Endian変換する */
					*pSerialStartNo++ = data2;
					*pSerialStartNo++ = data1;
					DBGP(("Line:%d convert to big endian\n",__LINE__));
				}
				/* WORDデバイスの場合 */
				else{
					/* 取得したEndianを維持 */
					*pSerialStartNo++ = data1;
					*pSerialStartNo++ = data2;
				}
			}
			pResFins->dataSize = sizeof(tFinsPduResponseCode)+wfactor*2;
		}

		/* FINS終了コードをセット */
		pFinsResCmd->responseCode.MRES = MRES_OK;	/* 上位BYTE		*/
		pFinsResCmd->responseCode.SRES = SRES_OK;	/* 下位BYTE		*/
		/* FINSレスポンスのコマンドメッセージ長の格納 */
		/* ※高橋注: 上のif---elseの中に移動 */
		/* pResFins->dataSize = sizeof(tFinsPduResponseCode)+wfactor*2;*/ 
	}

	/* MASK結果がゼロでない→異常 */
	/* 異常系レスポンスフォーマットにキャスト */
	else{
		DBGP(("Line:%d FuncMASK Result is Err → RUT ErrResponse\n",__LINE__));
		pSerCmderr = (pMBS_SerCmderr)pRecvMsg->frame[0];

		/* 終了コード変換（MBSのステータスコードから変換）*/
		dwRet = MBS_SerialtoFinsEndCode( pSerCmderr->errCode );
		/* FINS終了コードをセット */
		pFinsResCmd->responseCode.MRES = (BYTE)(dwRet >> 8);		/* 上位BYTE		*/
		pFinsResCmd->responseCode.SRES = (BYTE)dwRet;				/* 下位BYTE		*/
		/* FINSレスポンスのコマンドメッセージ長の格納 */
		pResFins->dataSize = sizeof(tFinsPduResponseCode);

	}
	DBGP(("Line:%d SerialtoFINS0101 Exit.\n",__LINE__));

	return( mMakeFinishCode( MRES_OK, SRES_OK ));
}

/*************************************************************
 *	0102：変数エリアの書込
 *		：FINS command → MBS command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/15* Modbus対応						TCS 若森
 **************************************************************/
DWORD MBS_FINStoSerial0102(
	pFinsMsg	pComFins,		/* FINSコマンド		*/
	pMultiMsg	pSendMsg		/* MBSコマンド		*/
	)
{
	MBS_DeviceType				devType;			/* MBSデバイスタイプ									*/
	pMulti_FinsPduWriteCmd		pFinsCommand;		/* FINSコマンドバッファのポインタ						*/
	pMBS_SerWriteCommand		pSerCommand;		/* Serialコマンドバッファのポインタ(書込データ分あり)	*/
	pMBS_SerWriteCommandNum1	pSerCommandNum1;	/* Serialコマンドバッファのポインタ(要素数MAX設定1)		*/	/* <MD> */
	BYTE						*pStartNo;			/* 書込データ先頭アドレス 								*/
	BYTE						*pSerialStartNo;	/* シリアルコマンド読出データ先頭アドレス				*/
	BYTE 						loopCount;			/* ループ回数カウント用 								*/
	BYTE						data1;				/* 書込データ格納場所(下位8ビット)						*/
	BYTE						data2;				/* 書込データ格納場所(上位8ビット)						*/
	WORD						wAddress;			/* 書込開始アドレス										*/
	WORD						wfactor;			/* 書込要素数(WORD型)									*/
	WORD						wfactorDev;			/* 書込要素数(WORD型)デバイス用							*/
	WORD						wCrc;				/* CRCコード(WORD型)									*/
	WORD						wErrCode;			/* FINSエラーコード										*/
	DWORD	dwDataSize = pComFins->dataSize;		/* FINSコマンドデータ									*/
	WORD						wCommandLen;		/* 総コマンド長											*/
	BYTE						bfuncCode;			/* ファンクションコード									*/
	WORD						wFactorMAX;			/* Modbus要素数MAX										*/	/* <MD> */
	BYTE						byStatus;			/* Modbusビットデバイス要素数1書込ステータス			*/	/* <MD> */
	WORD						wMask;				/* Modbusビット演算用マスク								*/	/* <MD> */
	WORD						wDataBuf = 0;		/* Modbusビット演算結果格納バッファ						*/	/* <MD> */
	WORD						wCntWord;			/* Modbus書込チャネル数									*/	/* <MD> */
	WORD						wAmari;				/* Modbus要素数余り										*/	/* <MD> */
	WORD						wByteNum;			/* Modbusバイト数										*/	/* <MD> */
	int							iCnt, iDataCnt;		/* Modbusループカウント									*/	/* <MD> */
	BYTE						by0102BitFlg = 0;	/* 0102Bit書込フラグ									*/	/* <MD> */
	BYTE						byWrite1Flg = 0;	/* MAX要素数1書込フラグ									*/	/* <MD> */


	DBGP(("Line:%d FINStoSerial0102(Write) called.\n",__LINE__));

	/* FINSコマンド取り出し */
	pFinsCommand = (pMulti_FinsPduWriteCmd)pComFins->data;

/* <MD> ↓ */
	/* ノードアドレスからスレーブアドレスを取得する */
	gMBS_NODEADDR = MBS_GetNodeAddr( pComFins );
	/* スレーブアドレスはFINSヘッダのノードアドレスから-1する */
	gMBS_NODEADDR = gMBS_NODEADDR - 1;

	/* ノードアドレスが範囲外(254以上)の場合 */
	if( MBS_NODE_MAX < gMBS_NODEADDR ){
		/* ノードアドレス範囲外エラー : 0x2001 */
		return( mMakeFinishCode(MRES_DIS_READ,SRES_WRITE_ONLY) );
	}
	else{
		/* HostTypeチェック */
		/* ホストタイプがModbus機器(32、33)の場合か */
		if((gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_Modicon) ||
		   (gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
			if( 247 < gMBS_NODEADDR ){
				/* ノードアドレス範囲外エラー : 0x2001 */
				return( mMakeFinishCode(MRES_DIS_READ,SRES_WRITE_ONLY) );
			}
			else{
				/* スレーブアドレスは後で格納 */
			}
		}
		else{	/* Modbus機器以外 */
			/* スレーブアドレスは後で格納 */
		}
	}

	/*FINSの変数種別とコマンドコードが対応するデバイスをチェック */
	wErrCode = MBS_DeviceCheck( pFinsCommand->header.type, FINS0102 );
	/* サポートしない変数種別が指定されていた場合 */
	if( wErrCode != mMakeFinishCode(MRES_OK,SRES_OK) ){
		/* エラー復帰 */
		return( wErrCode );
	}

	/* FINSの変数種別からデバイスタイプを特定する */
	devType = MBS_GetDeviceType( pFinsCommand->header.type );
	/* FINS種別エラーの場合 */
	if( devType == MBS_DEVICE_UNKNOWN ){
		DBGP(("Line:%d Device Kind Err:0x1101\n",__LINE__));
		/* パラメータ異常: 0x1101 */
		return( mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND ));			/* 0x1101 */
	}

	/* 書込要素数格納 */
	wfactor = (WORD)GETCHANNEL(pFinsCommand->header.factor);

	/* HostTypeチェック */
	/* ホストタイプがModbus機器(32、33)の場合か */
	if((gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_Modicon) ||
	   (gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
		switch( pFinsCommand->header.type ){
			case MBS_TYPE_CB_BIT:			/* Coil Bit Access */
			case MBS_TYPE_CB_BIT_ABS:
			case MBS_TYPE_CB_BIT2:
				/* Hosttable.iniから取り出した要素数MAXをセットする */
				wFactorMAX = gMBS_MaxDataLength[gMBS_NODEADDR].w0102BITMAX;
				/* 0102Bit書込フラグを立てる */
				by0102BitFlg = 1;
				if( 1 == gMBS_MaxDataLength[gMBS_NODEADDR].w0102BITMAX ){
					/* MAX要素数1書込フラグを立てる */
					byWrite1Flg = 1;
					/* シリアルコマンドのポインタを取得 */
					pSerCommandNum1 = (pMBS_SerWriteCommandNum1)pSendMsg->msg;
				}
				else{
					/* シリアルコマンドのポインタを取得 */
					pSerCommand = (pMBS_SerWriteCommand)pSendMsg->msg;
				}
				/* コマンド長の確認 */
				if( dwDataSize < MBS_FINS_CMDLEN0102BIT ){
					/* 9バイト未満 : 0x1002 */
					DBGP(("Line:%d Command Size Err:0x1002\n",__LINE__));
					return ( mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS ));
				}
				break;

			default:			/* Coil Bit Access以外 */
				/* Hosttable.iniから取り出した要素数MAXをセットする */
				wFactorMAX = (WORD)gMBS_MaxDataLength[gMBS_NODEADDR].by0102MAX;
				if( 1 == gMBS_MaxDataLength[gMBS_NODEADDR].by0102MAX ){
					switch( pFinsCommand->header.type ){
						case MBS_TYPE_HR_WORD:
						case MBS_TYPE_HR_WORD_ABS:
						case MBS_TYPE_HR_BIT:
							/* 保持レジスタの場合 */
							/* MAX要素数1書込フラグを立てる */
							byWrite1Flg = 1;
							/* シリアルコマンドのポインタを取得 */
							pSerCommandNum1 = (pMBS_SerWriteCommandNum1)pSendMsg->msg;
						break;

						default:
							/* シリアルコマンドのポインタを取得 */
							pSerCommand = (pMBS_SerWriteCommand)pSendMsg->msg;
						break;
					}
				}
				else{
					/* シリアルコマンドのポインタを取得 */
					pSerCommand = (pMBS_SerWriteCommand)pSendMsg->msg;
				}
				/* コマンド長の確認 */
				if( dwDataSize < MBS_FINS_CMDLEN0102 ){
					/* 10バイト未満 : 0x1002 */
					DBGP(("Line:%d Command Size Err:0x1002\n",__LINE__));
					return ( mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS ));
				}
				break;
		}

		if( wfactor > wFactorMAX ){
			/* 要素数オーバー */
			DBGP(("Line:%d factor Size Over Err:0x1104\n",__LINE__));
			return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));	/* 0x1104	*/
		}
		else if( wfactor == 0 ){
			/* 要素数がゼロの場合→ パラメータ異常 : 0x110C */
			DBGP(("Line:%d Read Data Num Err:0x110C\n",__LINE__));
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
		}

		if( by0102BitFlg ){
			/* 0102Bit書込の場合 */
			if( dwDataSize != sizeof(tFinsWriteCmdHeader) + wfactor ){
				/* 書込要素数と書込データサイズが一致していない : 0x1003 */
				DBGP(("Line:%d Write Data No Match Err:0x1003\n",__LINE__));
				return ( mMakeFinishCode( MRES_FORM_ERR, SRES_CNT_NO_MATCH ));
			}
		}
		else{
			/* 0102Word書込の場合 */
			if( dwDataSize != sizeof(tFinsWriteCmdHeader) + wfactor * 2 ){
				/* 書込要素数と書込データサイズが一致していない : 0x1003 */
				DBGP(("Line:%d Write Data No Match Err:0x1003\n",__LINE__));
				return ( mMakeFinishCode( MRES_FORM_ERR, SRES_CNT_NO_MATCH ));
			}
		}
	}
	else{	/* Modbus機器以外 */
		/* シリアルコマンドのポインタを取得 */
		pSerCommand = (pMBS_SerWriteCommand)pSendMsg->msg;

		/* コマンド長の確認 */
		if( dwDataSize < MBS_FINS_CMDLEN0102 ){
			/* 10バイト未満 : 0x1002 */
			DBGP(("Line:%d Command Size Err:0x1002\n",__LINE__));
			return ( mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS ));
		}
		else if( wfactor > MBS_WRITE_NUM_MAX ){
			/* 要素数オーバー :  0x1104 */
			DBGP(("Line:%d factor Size Over Err:0x1104\n",__LINE__));
			return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));
		}
		else if( wfactor == 0 ){
			/* 書込要素数がゼロの場合→ パラメータ異常 : 0x110C */
			DBGP(("Line:%d Write Data Num Err:0x1101\n",__LINE__));
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
		}
		else if( dwDataSize != sizeof(tFinsWriteCmdHeader)+wfactor*2 ){
			/* 書込要素数と書込データサイズが一致していない : 0x1003 */
			DBGP(("Line:%d Write Data No Match Err:0x1003\n",__LINE__));
			return ( mMakeFinishCode( MRES_FORM_ERR, SRES_CNT_NO_MATCH ));
		}
	}

	/* FINSの変数種別を特定する */
	bfuncCode = MBS_GetFuncCode( pFinsCommand->header.type, FINS0102 );
	/* ファンクションコードエラーの場合 */
	if( !bfuncCode ){	/* <MD> */
		DBGP(("Line:%d Function Code Err:0x1101\n",__LINE__));
		/* パラメータ異常: 0x1101 */
		return( mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND ));
	}

	/* 書込開始アドレスを格納 */
	wAddress = (WORD)GETCHANNEL(pFinsCommand->header.offset);

	if( byWrite1Flg ){		/* MAX要素数1書込フォーマット使用(Modbus) */
		/* FINSの変数種別を格納 */
		pSerCommandNum1->funcCode = bfuncCode;
		/* スレーブアドレス格納 */
		pSerCommandNum1->slaveId = gMBS_NODEADDR;

		if( devType == MBS_DEVICE_BIT ){	/* BITデバイス時 */
			/*2006.10.03 最上 安川MP対応*/
			if( MBS_GetConvertInfo( pSerCommandNum1->slaveId, pFinsCommand->header.type, &wAddress) < 0){
				/* パラメータ異常: 0x1104 */
				return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));
			}
			/* 開始アドレス2BYTE+ビット1BYTE→開始アドレス2BYTE */
			wAddress = wAddress*16+pFinsCommand->header.relay;
			/* 書込開始アドレス格納 */
			SETCHANNEL(pSerCommandNum1->addr, wAddress);
			/* ステータス状態(On/Off)で処理分け */
			byStatus = pFinsCommand->data[0];
			switch( byStatus ){
				case MBS_ON_CMD:
					/* ONを格納(0xFF,0x00) */
					pSerCommandNum1->WriteData.high = (BYTE)MBS_ON;
					pSerCommandNum1->WriteData.low = (BYTE)MBS_FIX;
					break;

				case MBS_OFF_CMD:
					/* OFFを格納(0x00,0x00) */
					pSerCommandNum1->WriteData.high = (BYTE)MBS_OFF;
					pSerCommandNum1->WriteData.low = (BYTE)MBS_FIX;
					break;

				default:	
					return ( mMakeFinishCode( MRES_PARA_ERR, SRES_PARA_ERR ));	/* 0x110C */
					break;
			}
		}
		else{	/* WORDデバイス時 */
			/*2006.10.03 最上 安川MP対応*/
			if( MBS_GetConvertInfo( pSerCommandNum1->slaveId, pFinsCommand->header.type, &wAddress) < 0){
				/* パラメータ異常: 0x1104 */
				return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));
			}
			SETCHANNEL(pSerCommandNum1->addr, wAddress);
			/* WORDデバイスの時は値を変更する必要なし */

			/* 書込開始アドレスを格納 */
			pStartNo = pFinsCommand->data;

			/* 書込データを格納 */
			pSerCommandNum1->WriteData.high = pStartNo[0];			/* 上位データ */
			pSerCommandNum1->WriteData.low = pStartNo[1];			/* 下位データ */
		}

		/* 総コマンド長*/
		wCommandLen = sizeof(tMBS_SerWriteCommandNum1);

		DBGP(("Line:%d CRC called\n",__LINE__));
		/*巡回冗長検査データCRCを算出*/
		wCrc = (WORD)MBS_GetCrcCode( (unsigned char*)&pSerCommandNum1->slaveId, (unsigned short)(wCommandLen-sizeof(tCRC)) );
		/*CRCを格納*/
		SETCHANNEL(pSerCommandNum1->crc, wCrc);
		DBGP(("Line:%d CRC value = %02X\n",__LINE__,wCrc));
	}
	else{		/* それ以外は共通書込フォーマット使用(Memobus,Modbus,V7F7) */
		/* FINSの変数種別を格納 */
		pSerCommand->writeCmd.funcCode = bfuncCode;
		/* スレーブアドレス格納 */
		pSerCommand->writeCmd.slaveId = gMBS_NODEADDR;

		if( by0102BitFlg ){		/* 0102Bit書込の場合 */
			/*2006.10.03 最上 安川MP対応*/
			if( MBS_GetConvertInfo( pSerCommand->writeCmd.slaveId, pFinsCommand->header.type, &wAddress) < 0){
				/* パラメータ異常: 0x1104 */
				return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));
			}
			/* 開始アドレス2BYTE+ビット1BYTE→開始アドレス2BYTE */
			wAddress = wAddress*16+pFinsCommand->header.relay;
			/* 書込開始アドレス格納 */
			SETCHANNEL( pSerCommand->writeCmd.addr, wAddress );

			/* 要素数を格納 */
			SETCHANNEL( pSerCommand->writeCmd.writeNum, wfactor );

			/* 書込バイト数を求める */
			if( wfactor % 8 ){
				wByteNum = wfactor / 8;
				wByteNum += 1;
			}
			else{
				wByteNum = wfactor / 8;
			}
			/* 書込バイト数を格納 */
			pSerCommand->writeCmd.dataSize = (BYTE)wByteNum;

			/* 書込開始アドレスを格納 */
			pStartNo = pFinsCommand->data;
			pSerialStartNo = pSerCommand->data;

			wMask = 0x0001;
			iDataCnt = 0;
			wCntWord = wfactor / 16;
			wAmari = wfactor % 16;

			for( iCnt = 0; iCnt < wCntWord; iCnt++ ){
				for( loopCount = 0; loopCount < 16; loopCount++ ){	
					if((pStartNo[iDataCnt] != 1) && (pStartNo[iDataCnt] != 0)){
						/* パラメータ異常 : 0x110C */
						return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
					}
					if( pStartNo[iDataCnt] == 1 ){
						wDataBuf |= wMask;
					}
					wMask <<= 1;
					iDataCnt++;
				}
				/* Endian変換してデータをセット */
				*pSerialStartNo++ = (BYTE)wDataBuf;				/* 下位BYTE		*/
				*pSerialStartNo++ = (BYTE)(wDataBuf >> 8);		/* 上位BYTE		*/

				wMask = 0x0001;
				wDataBuf = 0;
			}
			/* 余りがある場合 */
			if( wAmari ){
				for( loopCount = 0; loopCount < wAmari; loopCount++ ){
					if((pStartNo[iDataCnt] != 1) && (pStartNo[iDataCnt] != 0)){
						/* パラメータ異常 : 0x110C */
						return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
					}
					if( pStartNo[iDataCnt] == 1 ){
						wDataBuf |= wMask;
					}
					wMask <<= 1;
					iDataCnt++;
				}
				if( wAmari <= 8 ){
					/* データをセット */
					*pSerialStartNo++ = (BYTE)wDataBuf;				/* 下位BYTE		*/
				}
				else{
					/* Endian変換してデータをセット */
					*pSerialStartNo++ = (BYTE)wDataBuf;				/* 下位BYTE		*/
					*pSerialStartNo++ = (BYTE)(wDataBuf >> 8);		/* 上位BYTE		*/
				}
			}
			/* 総コマンド長*/
			wCommandLen = sizeof(tMBS_SerWriteCmd) + wByteNum + sizeof(tCRC);
		}
		else{		/* 0102WORD書込の場合 */
			if( devType == MBS_DEVICE_BIT ){	/* BITデバイス時 */
				/*2006.10.03 最上 安川MP対応*/
				if( MBS_GetConvertInfo( pSerCommand->writeCmd.slaveId, pFinsCommand->header.type, &wAddress) < 0){
					/* パラメータ異常: 0x1104 */
					return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));
				}
				wAddress = wAddress*16;
				SETCHANNEL( pSerCommand->writeCmd.addr, wAddress );
				/* BITデバイスの時、要素数は要素数×16 */
				wfactorDev = wfactor*16;
				DBGP(("Line:%d Case:BIT Make a Factor*16\n",__LINE__));
				DBGP(("Line:%d Result Factor = 0x%02X\n",__LINE__,wfactorDev));
			}else{	/* WORDデバイス時 */
				/*2006.10.03 最上 安川MP対応*/
				if( MBS_GetConvertInfo( pSerCommand->writeCmd.slaveId, pFinsCommand->header.type, &wAddress) < 0){
					/* パラメータ異常: 0x1104 */
					return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));
				}
				SETCHANNEL( pSerCommand->writeCmd.addr, wAddress );
				/* WORDデバイスの時は値を変更する必要なし */
				wfactorDev = wfactor;
				DBGP(("Line:%d Case:WORD StayFactor\n",__LINE__));
			}

			/* 要素数を格納 */
			SETCHANNEL( pSerCommand->writeCmd.writeNum, wfactorDev );

			/* 書込バイト数を格納(要素数×2) */
			pSerCommand->writeCmd.dataSize = (BYTE)wfactor*2;

			/* 書込開始アドレスを格納 */
			pStartNo = pFinsCommand->data;
			pSerialStartNo = pSerCommand->data;
			/* 書込要素数分ループ */
			for( loopCount=0; loopCount<wfactor; loopCount++ ){
				data1 = *(pStartNo++);		/* BYTEデータ取り出し	*/
				data2 = *(pStartNo++);		/* 次BYTEデータ取り出し	*/

				/* BITデバイスの場合 */
				if( devType == MBS_DEVICE_BIT ){
					/* Endian変換する */
					*pSerialStartNo++ = data2;
					*pSerialStartNo++ = data1;
					DBGP(("Line:%d convert to big endian\n",__LINE__));
				}
				/* WORDデバイスの場合 */
				else{
					/* 取得したEndianを維持 */
					*pSerialStartNo++ = data1;
					*pSerialStartNo++ = data2;
				}
			}
			/* 総コマンド長*/
			wCommandLen = sizeof(tMBS_SerWriteCmd) + wfactor*2 + sizeof(tCRC);
		}

		DBGP(("Line:%d CRC called\n",__LINE__));

		/*巡回冗長検査データCRCを算出*/
		wCrc = (WORD)MBS_GetCrcCode( (unsigned char*)&pSerCommand->writeCmd.slaveId, (unsigned short)(wCommandLen-sizeof(tCRC)) );
		/*CRCを格納*/
		*pSerialStartNo++ = (BYTE)(wCrc>>8);	/* 上位 */
		*pSerialStartNo = (BYTE)wCrc;			/* 下位 */
		DBGP(("Line:%d CRC value = %02X\n",__LINE__,wCrc));
	}
/* <MD> ↑ */

	/* シリアルコマンド長を格納 */
	pSendMsg->msgLen = wCommandLen;
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );
	DBGP(("Line:%d MBS_FINStoSerial0102 Exit.\n",__LINE__));
	return( mMakeFinishCode(MRES_OK, SRES_OK) );

}

/*************************************************************
 *	0102：変数エリアの書込
 *		：MBS response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MBS_SerialtoFINS0102(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* MBSレスポンス			*/
	)
{
	DWORD	dwRet;									/* FINS終了コード							*/
	pMulti_FinsPduWriteCmd		pFinsCommand;		/* FINSコマンドバッファのポインタ			*/
	tMulti_FinsPduWriteVarRes	*pFinsResCmd; 		/* 変数エリアの書込レスポンスバッファ		*/
	pMBS_SerCmderr				pSerCmderr;			/* Serialコマンドレスポンス(異常)バッファ	*/

	DBGP(("Line:%d SerialtoFINS0102(Write) called.\n",__LINE__));

	/*FINSレスポンスのポインタを取得*/
	pFinsResCmd = (tMulti_FinsPduWriteVarRes*)pResFins->data;
	/* FINSコマンド取り出し */
	pFinsCommand = (pMulti_FinsPduWriteCmd)pComFins->data;
	/*レスポンスの判定を行う（正常レスポンス or 異常レスポンス）*/
	pSerCmderr = (pMBS_SerCmderr)pRecvMsg->frame[0];

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->command.MRC = pFinsCommand->header.code.MRC;
	pFinsResCmd->command.SRC = pFinsCommand->header.code.SRC;


	/* 先頭Bitが立っているか確認 */
	DBGP(("Line:%d Head of Bit is FuncMASK\n",__LINE__));
	/* MASK結果がゼロ→正常 */
	if( (pSerCmderr->funcCode & MBS_FUNCMASK) == 0 ){
		/* FINS終了コードをセット */
		pFinsResCmd->MRES = MRES_OK;	/* 上位BYTE		*/
		pFinsResCmd->SRES = SRES_OK;	/* 下位BYTE		*/
		/* FINSレスポンスのコマンドメッセージ長の格納 */
		pResFins->dataSize = sizeof(tMulti_FinsPduWriteVarRes);
		DBGP(("Line:%d FuncMASK Result is OK → RUT NormalResponse\n",__LINE__));
	}

	/* MASK結果がゼロでない→異常 */
	else{
		/* 終了コード変換（MBSのエラーコードをFINSの終了コードに変換）*/
		dwRet = MBS_SerialtoFinsEndCode( pSerCmderr->errCode );
		/* FINS終了コードをセット */
		pFinsResCmd->MRES = (BYTE)(dwRet >> 8);		/* 上位BYTE		*/
		pFinsResCmd->SRES = (BYTE)dwRet;			/* 下位BYTE		*/
		/* FINSレスポンスのコマンドメッセージ長の格納 */
		pResFins->dataSize = sizeof(tMulti_FinsPduWriteVarRes);
		DBGP(("Line:%d FuncMASK Result is Err → RUT ErrResponse\n",__LINE__));
	}

	DBGP(("Line:%d SerialtoFINS0102 Exit.\n",__LINE__));

	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}
/*************************************************************
 *	2301：変数エリアの強制セット・リセット
 *		：FINS command → MBS command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MBS_FINStoSerial2301(
	pFinsMsg	pComFins,								/* FINSコマンド						*/
	pMultiMsg	pSendMsg								/* MBSコマンド						*/
	)
{
	pMulti_FinsPduSetResetCmd	pFinsCommand;			/* FINSコマンドバッファのポインタ	*/
	pMBS_SerSetResetCmd			pSerCommand;			/* Serialコマンドバッファのポインタ	*/
	WORD						wfactor;				/* 要素数(WORD型)					*/
	WORD						wCrc;					/* CRCコード(WORD型)				*/
	WORD						wSetReset;				/* コイルアドレス(WORD型)			*/
	WORD						wErrCode;				/* FINSエラーコード					*/
	DWORD		dwDataSize = pComFins->dataSize;		/* FINSコマンドデータ				*/
	WORD						wSetResetCase;			/* 強制セット・リセット条件文用		*/
	BYTE						Ret;					/* 戻り値							*/
	BYTE						bfuncCode;				/* ファンクションコード				*/

	DBGP(("Line:%d FINStoSerial2301(SetReset) called.\n",__LINE__));

	/* FINSコマンド取り出し */
	pFinsCommand = (pMulti_FinsPduSetResetCmd)pComFins->data;
	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMBS_SerSetResetCmd)pSendMsg->msg;

	/* コマンド長の確認 */
	if( dwDataSize > MBS_FINS_CMDLEN2301 ){								/* 10バイト越える	*/
		DBGP(("Line:%d Command Size Over Err:0x1001\n",__LINE__));
		return ( mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER ));	/* 0x1001 */
	}
	else if( dwDataSize < MBS_FINS_CMDLEN2301 ){						/* 10バイト未満 	*/
		DBGP(("Line:%d Command Size Under Err:0x1002\n",__LINE__));
		return ( mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS ));	/* 0x1002 */
	}

	/* 要素数が期待範囲外だった場合 */
	wfactor = (WORD)GETCHANNEL(pFinsCommand->factor);
	/* 要素数の確認 */
	if( wfactor != MBS_BIT_NUM_MAX ){
		/* 要素数が1でない場合、パラメータ異常とする */
		DBGP(("Line:%d SetReset Data Num Err:0x1101\n",__LINE__));
		return ( mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND ));		/* 0x1101 */
	}


	/*FINSの変数種別とコマンドコードが対応するデバイスをチェック */
	wErrCode = MBS_DeviceCheck( pFinsCommand->type, FINS2301 );
	/* サポートしない変数種別が指定されていた場合 */
	if( wErrCode != mMakeFinishCode(MRES_OK,SRES_OK) ){
		/* エラー復帰 */
		return( wErrCode );
	}

	/* ノードアドレスからスレーブアドレスを取得する */
	Ret = MBS_GetNodeAddr( pComFins );
	/* スレーブアドレス格納(スレーブアドレス-1)*/
	pSerCommand->slaveId = Ret-1;
	DBGP(("Line:%d SlaveId = %02X\n",__LINE__,pSerCommand->slaveId));

	/* FINSの変数種別を特定する */
	bfuncCode = MBS_GetFuncCode( pFinsCommand->type, FINS2301 );
	/* ファンクションコードエラーの場合 */
	if( !bfuncCode ){	/* <MD> */
		DBGP(("Line:%d Function Code Err:0x1101\n",__LINE__));
		/* パラメータ異常: 0x1101 */
		return( mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND ));		/* 0x1101	*/
	}

	/* FINSの変数種別を格納 */
	pSerCommand->funcCode = bfuncCode;

	/* コイルアドレス計算(強制位置アドレス2BYTE+ビット1BYTE→コイルアドレス2BYTE) */
	wSetReset = (WORD)GETCHANNEL(pFinsCommand->offset);
	/*2006.10.03 最上 安川MP対応*/
	if( MBS_GetConvertInfo( pSerCommand->slaveId, pFinsCommand->type, &wSetReset) < 0){
		/* パラメータ異常: 0x1104 */
		return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR ));
	}
	wSetReset = wSetReset*16+pFinsCommand->relay;
	DBGP(("Line:%d CilAdrr Make a Adrr*16+relay\n",__LINE__));
	DBGP(("Line:%d Result CilAddr = 0x%02X\n",__LINE__,wSetReset));
	/* コイルアドレス格納 */
	SETCHANNEL(pSerCommand->addr, wSetReset);

	/* 指定状態(Set/Rest)で処理分け */
	wSetResetCase = (WORD)GETCHANNEL(pFinsCommand->setReset);
	switch( wSetResetCase ){
		case MBS_RESET_CMD:
			/* Resetを格納(0x0000) */
			pSerCommand->setReset.low = (BYTE)MBS_RESET;
			pSerCommand->setReset.high = (BYTE)MBS_STAY;
			DBGP(("Line:%d Reset(0000)\n",__LINE__));
			break;

		case MBS_SET_CMD:
			/* Setを格納(0x0001) */
			pSerCommand->setReset.low = (BYTE)MBS_SET;
			pSerCommand->setReset.high = (BYTE)MBS_STAY;
			DBGP(("Line:%d Set(0001)\n",__LINE__));
			break;

		default:	
			DBGP(("Line:%d PRAM ERR\n",__LINE__ ));
			return ( mMakeFinishCode( MRES_PARA_ERR, SRES_PARA_ERR ));	/* 0x110C */
	}
	DBGP(("Line:%d CRC called\n",__LINE__));

	/*巡回冗長検査データCRCを算出*/
	wCrc = (WORD)MBS_GetCrcCode( (unsigned char*)&pSerCommand->slaveId, (unsigned short)CRCLEN2301 );
	/*CRCを格納*/
	SETCHANNEL(pSerCommand->crc, wCrc);
	DBGP(("Line:%d CRC value = %02X\n",__LINE__,wCrc));

	/* シリアルコマンド長を格納 */
	pSendMsg->msgLen = sizeof(tMBS_SerSetResetCmd);
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );
	DBGP(("Line:%d MBS_FINStoSerial2301 Exit.\n",__LINE__));
	return( mMakeFinishCode( MRES_OK, SRES_OK ));
}

/*************************************************************
 *	2301：変数エリアの強制セット・リセット
 *		：MBS response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MBS_SerialtoFINS2301(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* MBSレスポンス			*/
	)
{
	DWORD	dwRet;										/* FINS終了コード							*/
	pMulti_FinsPduSetResetCmd		pFinsCommand;		/* FINSコマンドバッファのポインタ			*/
	tMulti_FinsPduSetResetVarRes	*pFinsResCmd; 		/* 変数エリアの書込レスポンスバッファ		*/
	pMBS_SerCmderr					pSerCmderr;			/* Serialコマンドレスポンス(異常)バッファ	*/

	DBGP(("Line:%d SerialtoFINS2301(SetReset) called.\n",__LINE__));

	/*FINSレスポンスのポインタを取得*/
	pFinsResCmd = (tMulti_FinsPduSetResetVarRes*)pResFins->data;
	/* FINSコマンド取り出し */
	pFinsCommand = (pMulti_FinsPduSetResetCmd)pComFins->data;
	/*レスポンスの判定を行う（正常レスポンス or 異常レスポンス）*/
	pSerCmderr = (pMBS_SerCmderr)pRecvMsg->frame[0];

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->command.MRC = pFinsCommand->code.MRC;
	pFinsResCmd->command.SRC = pFinsCommand->code.SRC;

	DBGP(("Line:%d Head of Bit is FuncMASK\n",__LINE__));

	/* 先頭Bitが立っているか確認 */
	/* MASK結果がゼロ→正常 */
	if( (pSerCmderr->funcCode & MBS_FUNCMASK) == 0 ){
		/* FINS終了コードをセット */
		pFinsResCmd->MRES = MRES_OK;	/* 上位BYTE		*/
		pFinsResCmd->SRES = SRES_OK;	/* 下位BYTE		*/
		/* FINSレスポンスのコマンドメッセージ長の格納 */
		pResFins->dataSize = sizeof(tMulti_FinsPduSetResetVarRes);
		DBGP(("Line:%d FuncMASK Result is OK → RUT NormalResponse\n",__LINE__));
	}

	/* MASK結果がゼロでない→異常 */
	else{
		/* 終了コード変換（MBSのエラーコードをFINSの終了コードに変換）*/
		dwRet = MBS_SerialtoFinsEndCode( pSerCmderr->errCode );
		/* FINS終了コードをセット */
		pFinsResCmd->MRES = (BYTE)(dwRet >> 8);			/* 上位BYTE		*/
		pFinsResCmd->SRES = (BYTE)dwRet;				/* 下位BYTE		*/
		/* FINSレスポンスのコマンドメッセージ長の格納 */
		pResFins->dataSize = sizeof(tMulti_FinsPduSetResetVarRes);
		DBGP(("Line:%d FuncMASK Result is Err → RUT ErrResponse\n",__LINE__));
	}
	DBGP(("Line:%d SerialtoFINS2301 Exit.\n",__LINE__));

	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}
/*************************************************************
 *	0501：コントローラ情報読出
 *		：FINS command → MBS command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *    *2008/01/17* Modbus対応						TCS 若森
 **************************************************************/
DWORD MBS_FINStoSerial0501(
	pFinsMsg	pComFins,		/* FINSコマンド						*/
	pMultiMsg	pSendMsg		/* MBSコマンド						*/
	)
{
	pMBS_SerReadDevCmd		pSerCommand;			/* Serialコマンドバッファのポインタ	*/
	WORD					wCrc;					/* CRCコード(WORD型)				*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ				*/
	BYTE					bfuncCode;				/* ファンクションコード				*/
	WORD					wErrCode;				/* FINSエラーコード					*/

	DBGP(("Line:%d FINStoSerial0501 called.\n",__LINE__));

	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMBS_SerReadDevCmd)pSendMsg->msg;

	/* コマンド長の確認 */
	if( dwDataSize > MBS_FINS_CMDLEN0501 ){								/* 2バイト越える */
		DBGP(("Line:%d Command Size Over Err:0x1001\n",__LINE__));
		return ( mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER ));	/* 0x1001 */
	}
	else if( dwDataSize < MBS_FINS_CMDLEN0501 ){						/* 2バイト未満	 */
		DBGP(("Line:%d Command Size Under Err:0x1002\n",__LINE__));
		return ( mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS ));	/* 0x1002 */
	}

	/*コマンドコードが対応するデバイスをチェック */
	wErrCode = MBS_DeviceCheck( 0, FINS0501 );
	/* サポートしない変数種別が指定されていた場合 */
	if( wErrCode != mMakeFinishCode(MRES_OK,SRES_OK) ){
		/* エラー復帰 */
		return( wErrCode );
	}

	/* ノードアドレスからスレーブアドレスを取得する */
	gMBS_NODEADDR = MBS_GetNodeAddr( pComFins );
	/* スレーブアドレスはFINSヘッダのノードアドレスから-1する */
	gMBS_NODEADDR = gMBS_NODEADDR - 1;

	/* FINS0501のスレーブアドレス0はサポート外 */
	/* またはノードアドレスが範囲外(254以上)の場合 */
	if((!gMBS_NODEADDR) || (MBS_NODE_MAX < gMBS_NODEADDR)){
		/* ノードアドレス範囲外エラー : 0x2001 */
		return( mMakeFinishCode(MRES_DIS_READ,SRES_WRITE_ONLY) );
	}
	else{
		/* HostTypeチェック */
		/* ホストタイプがModbus機器(32、33)の場合か */
		if((gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_Modicon) ||
		   (gMBS_MaxDataLength[gMBS_NODEADDR].byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
			if( 247 < gMBS_NODEADDR ){
				/* ノードアドレス範囲外エラー : 0x2001 */
				return( mMakeFinishCode(MRES_DIS_READ,SRES_WRITE_ONLY) );
			}
			else{
				/* スレーブアドレス格納 */
				pSerCommand->slaveId = gMBS_NODEADDR;
			}
		}
		else{	/* Modbus機器以外 */
			/* スレーブアドレス格納 */
			pSerCommand->slaveId = gMBS_NODEADDR;
		}
	}

	DBGP(("Line:%d SlaveId = %02X\n",__LINE__,pSerCommand->slaveId));

	/* FINSの変数種別を特定する */
	bfuncCode = MBS_GetFuncCode( 0, FINS0501 );
	/* ファンクションコードエラーの場合 */
	if( !bfuncCode ){	/* <MD> */
		DBGP(("Line:%d Function Code Err:0x1101\n",__LINE__));
		/* パラメータ異常: 0x1101 */
		return( mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND ));		/* 0x1101	*/
	}

	/* FINSの変数種別を格納 */
	pSerCommand->funcCode = bfuncCode;

	/* MEITypeを格納 */
	pSerCommand->MEIType = MBS_MEITYPE;

	/* Read Dev ID Codeを格納 */
	pSerCommand->IDCode = MBS_IDCODE;

	/* オブジェクトIDを格納 */
	pSerCommand->ObjectID = MBS_OBJECTID_00;

	DBGP(("Line:%d CRC called\n",__LINE__));
	/*巡回冗長検査データCRCを算出*/
	wCrc = (WORD)MBS_GetCrcCode( (unsigned char*)&pSerCommand->slaveId, (unsigned short)CRCLEN0501 );
	/*CRCを格納*/
	SETCHANNEL(pSerCommand->crc, wCrc);
	DBGP(("Line:%d CRC value = %02X\n",__LINE__,wCrc));

	/* シリアルコマンド長を格納 */
	pSendMsg->msgLen = sizeof(tMBS_SerReadDevCmd);
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );

	/***********************************/
	/* 2つ目のシリアルコマンド作成 */
	/***********************************/
	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMBS_SerReadDevCmd)pSendMsg->msg;

	/* スレーブアドレス格納 */
	pSerCommand->slaveId = gMBS_NODEADDR;
	DBGP(("Line:%d SlaveId = %02X\n",__LINE__,pSerCommand->slaveId));

	/* FINSの変数種別を格納 */
	pSerCommand->funcCode = bfuncCode;

	/* MEITypeを格納 */
	pSerCommand->MEIType = MBS_MEITYPE;

	/* Read Dev ID Codeを格納 */
	pSerCommand->IDCode = MBS_IDCODE;

	/* オブジェクトIDを格納 */
	pSerCommand->ObjectID = MBS_OBJECTID_01;

#ifdef __OPLOG__
		DBGP(("Line:%d CRC called\n",__LINE__));
#endif
	/*巡回冗長検査データCRCを算出*/
	wCrc = (WORD)MBS_GetCrcCode( (unsigned char*)&pSerCommand->slaveId, (unsigned short)CRCLEN0501 );
	/*CRCを格納*/
	SETCHANNEL(pSerCommand->crc, wCrc);
#ifdef __OPLOG__
		DBGP(("Line:%d CRC value = %02X\n",__LINE__,wCrc));
#endif

	/* シリアルコマンド長を格納 */
	pSendMsg->msgLen = sizeof(tMBS_SerReadDevCmd);
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );

	/***********************************/
	/* 3つ目のシリアルコマンド作成 */
	/***********************************/
	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMBS_SerReadDevCmd)pSendMsg->msg;

	/* スレーブアドレス格納 */
	pSerCommand->slaveId = gMBS_NODEADDR;
#ifdef __OPLOG__
		DBGP(("Line:%d SlaveId = %02X\n",__LINE__,pSerCommand->slaveId));
#endif

	/* FINSの変数種別を格納 */
	pSerCommand->funcCode = bfuncCode;

	/* MEITypeを格納 */
	pSerCommand->MEIType = MBS_MEITYPE;

	/* Read Dev ID Codeを格納 */
	pSerCommand->IDCode = MBS_IDCODE;

	/* オブジェクトIDを格納 */
	pSerCommand->ObjectID = MBS_OBJECTID_02;

	DBGP(("Line:%d CRC called\n",__LINE__));
	/*巡回冗長検査データCRCを算出*/
	wCrc = (WORD)MBS_GetCrcCode( (unsigned char*)&pSerCommand->slaveId, (unsigned short)CRCLEN0501 );
	/*CRCを格納*/
	SETCHANNEL(pSerCommand->crc, wCrc);
	DBGP(("Line:%d CRC value = %02X\n",__LINE__,wCrc));

	/* シリアルコマンド長を格納 */
	pSendMsg->msgLen = sizeof(tMBS_SerReadDevCmd);
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );

	DBGP(("Line:%d MBS_FINStoSerial0501 Exit.\n",__LINE__));
	return( mMakeFinishCode( MRES_OK, SRES_OK ));

}

/*************************************************************
 *	0501：コントローラ情報読出
 *		：MBS response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *    *2008/01/18* Modbus対応						TCS 若森
 **************************************************************/
DWORD MBS_SerialtoFINS0501(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* MBSレスポンス			*/
	)
{
	DWORD							dwRet;				/* FINS終了コード							*/
	pFinsPduControllerInfoCommand	pFinsCommand;		/* FINSコマンドバッファのポインタ			*/
	pFinsPduControllerInfoResponse	pFinsResCmd; 		/* 変数エリアの読出レスポンスバッファ */
	pMBS_SerCmderr					pSerCmderr;			/* Serialコマンドレスポンス(異常)バッファ	*/
	pMBS_SerReadDevCmdNor			pSerResCmd;			/* Serialコマンドレスポンス(正常)バッファ	*/
	BYTE							byNextObjID;		/* Next Object ID							*/	/* <MD> */
	BYTE							byObjectLen;		/* オブジェクト長							*/	/* <MD> */
	BYTE							byObjectID;			/* オブジェクトID							*/	/* <MD> */
	BYTE							byMoreFollows;		/* More Follows								*/	/* <MD> */
	short							sLen;				/* 戻り値									*/	/* <MD> */

	DBGP(("Line:%d SerialtoFINS0501(EcoBack) called.\n",__LINE__));

	/*FINSレスポンスのポインタを取得*/
	pFinsResCmd = (pFinsPduControllerInfoResponse)pResFins->data;
	/* FINSコマンド取り出し */
	pFinsCommand = (pFinsPduControllerInfoCommand)pComFins->data;
	/*レスポンスの判定を行う（正常レスポンス or 異常レスポンス）*/
	pSerCmderr = (pMBS_SerCmderr)pRecvMsg->frame[0];

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->responseCode.command.MRC = pFinsCommand->commandCode.MRC;
	pFinsResCmd->responseCode.command.SRC = pFinsCommand->commandCode.SRC;

	/* 先頭Bitが立っているか確認 */
	/* MASK結果がゼロ→正常 */
	if( (pSerCmderr->funcCode & MBS_FUNCMASK) == 0 ){
		/* FINS終了コードをセット */
		pFinsResCmd->responseCode.MRES = MRES_OK;	/* 上位BYTE */
		pFinsResCmd->responseCode.SRES = SRES_OK;	/* 下位BYTE */

		/* 形式とバージョン部分をスペース(0x20)で全て初期化 */
		memset( &pFinsResCmd->machineInfo, 0x20, sizeof(tFinsPduMachineInfo));

		/* Serialレスポンスのポインタを取得 */
		pSerResCmd = (pMBS_SerReadDevCmdNor)pRecvMsg->frame[0];
		/* More Followsを取り出す */
		byMoreFollows = pSerResCmd->CmdNormal.Follows;
		/* オブジェクトデータ長を取り出す */
		byObjectLen = pSerResCmd->CmdNormal.ObjectLen;

		/* 分割受信かどうか */
		if( byMoreFollows == 0x00 ){
			/* オブジェクトIDデータを3つ受信している */	
			/* 分割なし → 現在のフレームからObjectID_01とObjectID_02のデータを取り出す */
			/* オブジェクト1つ分を含めたコマンド長 */
			sLen = sizeof(tMBS_SerReadDevCmdNormal) + byObjectLen;

			/* 2つ目のオブジェクトを取り出す */
			/* オブジェクトIDを取り出す */
			byObjectID = pRecvMsg->frame[0][sLen+1];
			if( byObjectID == MBS_OBJECTID_01 ){
				/* オブジェクト長を取り出す */
				byObjectLen = pRecvMsg->frame[0][sLen+2];
				if( byObjectLen > 20 ){
					/* 20BYTEを超える分は破棄する */
					/* オブジェクトデータをFINSレスポンスの形式にコピーする */
					memcpy( pFinsResCmd->machineInfo.szMachineType, &pRecvMsg->frame[0][sLen+3], (sizeof(BYTE)*20));
				}
				else{
					/* オブジェクトデータをFINSレスポンスの形式にコピーする */
					memcpy( pFinsResCmd->machineInfo.szMachineType, &pRecvMsg->frame[0][sLen+3], (sizeof(BYTE)*byObjectLen));
				}
				/* オブジェクト2つ分を含めたコマンド長 */
				sLen = sLen + 2 + byObjectLen;		/* 2 = ObjectID(1BYTE)+Object Length(1BYTE) */

				/* 3つ目のオブジェクトデータ長を取り出す為 */
				/* オブジェクトIDを取り出す */
				byObjectID = pRecvMsg->frame[0][sLen+1];
				if( byObjectID == MBS_OBJECTID_02 ){
					/* オブジェクト長を取り出す */
					byObjectLen = pRecvMsg->frame[0][sLen+2];
					if( byObjectLen > 20 ){
						/* 20BYTEを超える分は破棄する */
						/* オブジェクトデータをFINSレスポンスの形名コードにコピーする */
						memcpy( pFinsResCmd->machineInfo.szMachineVersion, &pRecvMsg->frame[0][sLen+3], (sizeof(BYTE)*20));
					}
					else{
						/* オブジェクトデータをFINSレスポンスの形名コードにコピーする */
						memcpy( pFinsResCmd->machineInfo.szMachineVersion, &pRecvMsg->frame[0][sLen+3], (sizeof(BYTE)*byObjectLen));
					}
				}
				else{
					/* 異常レスポンス : コマンドフォーマットエラー */
					dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
				}
			}
			else{
				/* 異常レスポンス : コマンドフォーマットエラー */
				dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
			}
		}
		else if( byMoreFollows == 0xFF ){
			/* 分割受信 → Next Object IDを取り出す */
			byNextObjID = pSerResCmd->CmdNormal.NextObjID;
			if( byNextObjID == 0x02 ){
				/* 現在のフレームからObjectID_01のデータを取り出す */
				/* オブジェクト1つ分を含めたコマンド長 */
				sLen = sizeof(tMBS_SerReadDevCmdNormal) + byObjectLen;

				/* 2つ目のオブジェクトを取り出す */
				/* オブジェクトIDを取り出す */
				byObjectID = pRecvMsg->frame[0][sLen+1];
				if( byObjectID == MBS_OBJECTID_01 ){
					/* オブジェクト長を取り出す */
					byObjectLen = pRecvMsg->frame[0][sLen+2];
					if( byObjectLen > 20 ){
						/* 20BYTEを超える分は破棄する */
						/* オブジェクトデータをFINSレスポンスの形式にコピーする */
						memcpy( pFinsResCmd->machineInfo.szMachineType, &pRecvMsg->frame[0][sLen+3], (sizeof(BYTE)*20));
					}
					else{
						/* オブジェクトデータをFINSレスポンスの形式にコピーする */
						memcpy( pFinsResCmd->machineInfo.szMachineType, &pRecvMsg->frame[0][sLen+3], (sizeof(BYTE)*byObjectLen));
					}
				}
				else{
					/* 異常レスポンス : コマンドフォーマットエラー */
					dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
				}

				/* 次のフレームを取り出す */
				pSerResCmd = (pMBS_SerReadDevCmdNor)pRecvMsg->frame[1];
				/* ObjectID_02のデータを取り出す */
				/* オブジェクトIDを取り出す */
				byObjectID = pSerResCmd->CmdNormal.ObjectID;
				if( byObjectID == MBS_OBJECTID_02 ){
					/* オブジェクト長を取り出す */
					byObjectLen = pSerResCmd->CmdNormal.ObjectLen;
					if( byObjectLen > 20 ){
						/* 20BYTEを超える分は破棄する */
						/* オブジェクトデータをFINSレスポンスの形名コードにコピーする */
						memcpy( pFinsResCmd->machineInfo.szMachineVersion, pSerResCmd->data, (sizeof(BYTE)*20));
					}
					else{
						/* オブジェクトデータをFINSレスポンスの形名コードにコピーする */
						memcpy( pFinsResCmd->machineInfo.szMachineVersion, pSerResCmd->data, (sizeof(BYTE)*byObjectLen));
					}
				}
				else{
					/* 異常レスポンス : コマンドフォーマットエラー */
					dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
				}
			}
			else if( byNextObjID == 0x01 ){
				/* 現在のフレームには必要な読出データはなし、次のフレームを取り出す */
				pSerResCmd = (pMBS_SerReadDevCmdNor)pRecvMsg->frame[1];
				/* More Followsを取り出す */
				byMoreFollows = pSerResCmd->CmdNormal.Follows;

				/* 分割受信かどうか */
				if( byMoreFollows == 0x00 ){
					/* 分割なし → ObjectID_01とObjectID_02のデータを取り出す */
					/* オブジェクトIDを取り出す */
					byObjectID = pSerResCmd->CmdNormal.ObjectID;
					if( byObjectID == MBS_OBJECTID_01 ){
						/* オブジェクト長を取り出す */
						byObjectLen = pSerResCmd->CmdNormal.ObjectLen;
						if( byObjectLen > 20 ){
							/* 20BYTEを超える分は破棄する */
							/* オブジェクトデータをFINSレスポンスの形式にコピーする */
							memcpy( pFinsResCmd->machineInfo.szMachineType, pSerResCmd->data, (sizeof(BYTE)*20));
						}
						else{
							/* オブジェクトデータをFINSレスポンスの形式にコピーする */
							memcpy( pFinsResCmd->machineInfo.szMachineType, pSerResCmd->data, (sizeof(BYTE)*byObjectLen));
						}
						/* オブジェクト1つ分を含めたコマンド長 */
						sLen = sizeof(tMBS_SerReadDevCmdNormal) + byObjectLen;

						/* 2つ目のオブジェクトデータ長を取り出す */
						/* オブジェクトIDを取り出す */
						byObjectID = pRecvMsg->frame[1][sLen+1];
						if( byObjectID == MBS_OBJECTID_02 ){
							/* オブジェクト長を取り出す */
							byObjectLen = pRecvMsg->frame[1][sLen+2];
							if( byObjectLen > 20 ){
								/* 20BYTEを超える分は破棄する */
								/* オブジェクトデータをFINSレスポンスの形名コードにコピーする */
								memcpy( pFinsResCmd->machineInfo.szMachineVersion, &pRecvMsg->frame[1][sLen+3], (sizeof(BYTE)*20));
							}
							else{
								/* オブジェクトデータをFINSレスポンスの形名コードにコピーする */
								memcpy( pFinsResCmd->machineInfo.szMachineVersion, &pRecvMsg->frame[1][sLen+3], (sizeof(BYTE)*byObjectLen));
							}
						}
						else{
							/* 異常レスポンス : コマンドフォーマットエラー */
							dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
						}
					}
					else{
						/* 異常レスポンス : コマンドフォーマットエラー */
						dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
					}
				}
				else if( byMoreFollows == 0xFF ){
					/* 分割受信 → Next Object IDを取り出す */
					byNextObjID = pSerResCmd->CmdNormal.NextObjID;
					if( byNextObjID == 0x02 ){
						/* 現在のフレームからObjectID_01のデータを取り出す */
						/* オブジェクトIDを取り出す */
						byObjectID = pSerResCmd->CmdNormal.ObjectID;
						if( byObjectID == MBS_OBJECTID_01 ){
							/* オブジェクト長を取り出す */
							byObjectLen = pSerResCmd->CmdNormal.ObjectLen;
							if( byObjectLen > 20 ){
								/* 20BYTEを超える分は破棄する */
								/* オブジェクトデータをFINSレスポンスの形式にコピーする */
								memcpy( pFinsResCmd->machineInfo.szMachineType, pSerResCmd->data, (sizeof(BYTE)*20));
							}
							else{
								/* オブジェクトデータをFINSレスポンスの形式にコピーする */
								memcpy( pFinsResCmd->machineInfo.szMachineType, pSerResCmd->data, (sizeof(BYTE)*byObjectLen));
							}
						}
						else{
							/* 異常レスポンス : コマンドフォーマットエラー */
							dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
						}

						/* 次のフレームを取り出す */
						pSerResCmd = (pMBS_SerReadDevCmdNor)pRecvMsg->frame[2];
						/* ObjectID_02のデータを取り出す */
						/* オブジェクトIDを取り出す */
						byObjectID = pSerResCmd->CmdNormal.ObjectID;
						if( byObjectID == MBS_OBJECTID_02 ){
							/* オブジェクト長を取り出す */
							byObjectLen = pSerResCmd->CmdNormal.ObjectLen;
							if( byObjectLen > 20 ){
								/* 20BYTEを超える分は破棄する */
								/* オブジェクトデータをFINSレスポンスの形名コードにコピーする */
								memcpy( pFinsResCmd->machineInfo.szMachineVersion, pSerResCmd->data, (sizeof(BYTE)*20));
							}
							else{
								/* オブジェクトデータをFINSレスポンスの形名コードにコピーする */
								memcpy( pFinsResCmd->machineInfo.szMachineVersion, pSerResCmd->data, (sizeof(BYTE)*byObjectLen));
							}
						}
						else{
							/* 異常レスポンス : コマンドフォーマットエラー */
							dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
						}
					}
					else{
						/* 異常レスポンス : コマンドフォーマットエラー */
						dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
					}
				}
				else{
					/* 無処理 */
				}
			}
			else{
				/* 異常レスポンス : コマンドフォーマットエラー */
				dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
			}
		}
		else{
			/* 無処理 */
		}

		/* FINSレスポンスのコマンドメッセージ長の格納 */
		pResFins->dataSize = sizeof(tFinsPduControllerInfoResponse);
		DBGP(("Line:%d RUT NormalResponse\n",__LINE__));
	}
	/* ファンクションコードが不一致→異常 */
	else{
		/* 終了コード変換（MBSのエラーコードをFINSの終了コードに変換）*/
		dwRet = MBS_SerialtoFinsEndCode( pSerCmderr->errCode );
		/* FINS終了コードをセット */
		pFinsResCmd->responseCode.MRES = (BYTE)(dwRet >> 8);	/* 上位BYTE */
		pFinsResCmd->responseCode.SRES = (BYTE)dwRet;	/* 下位BYTE */
		/* FINSレスポンスのコマンドメッセージ長の格納 */
		pResFins->dataSize = sizeof(tFinsPduResponseCode);
		DBGP(("Line:%d RUT ErrResponse\n",__LINE__));
	}

	DBGP(("Line:%d SerialtoFINS0501 Exit.\n",__LINE__));

	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/*************************************************************
 *	2804：シリアルゲートウェイ(Modbus)
 *		：FINS command → MBS command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *    *2008/01/18* 新規		Modbus対応					TCS 若森
 **************************************************************/
DWORD MBS_FINStoSerial2804(
	pFinsMsg	pComFins,						/* FINSコマンド						*/
	pMultiMsg	pSendMsg						/* MBSコマンド						*/
	)
{
	DWORD	dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ				*/
	WORD					wCrc;				/* CRCコード(WORD型)				*/


	/* シリアルコマンド長を格納 */
	pSendMsg->msgLen = dwDataSize - sizeof(tFinsPduCommandCode) + sizeof(tCRC);

	/* コマンドコード(2804)を除いてFINSコマンドを格納 */
	memcpy( pSendMsg->msg, &pComFins->data[2], pSendMsg->msgLen - sizeof(tCRC));

	/*巡回冗長検査データCRCを算出*/
	wCrc = (WORD)MBS_GetCrcCode((unsigned char*)pSendMsg->msg, (unsigned short)pSendMsg->msgLen - sizeof(tCRC));
	/*CRCを格納*/
	pSendMsg->msg[pSendMsg->msgLen - sizeof(tCRC)] = (BYTE)(wCrc>>8);		/* 上位 */
	pSendMsg->msg[(pSendMsg->msgLen - sizeof(tCRC))+1] = (BYTE)wCrc;		/* 下位 */

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );

	return( mMakeFinishCode( MRES_OK, SRES_OK ));
}

/*************************************************************
 *	2804：シリアルゲートウェイ(Modbus)
 *		：MBS response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *    *2008/01/18* 新規		Modbus対応					TCS 若森
 **************************************************************/
DWORD MBS_SerialtoFINS2804(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* MBSレスポンス			*/
	)
{

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	memcpy( pResFins->data, pComFins->data, sizeof(tFinsPduCommandCode));

	/* FINS終了コードをセット */
	pResFins->data[2] = MRES_OK;	/* 上位BYTE		*/
	pResFins->data[3] = SRES_OK;	/* 下位BYTE		*/

	/* FINSレスポンスにシリアルデータを格納 */
	memcpy( &pResFins->data[4], pRecvMsg->frame[0], pRecvMsg->frameLen[0] - sizeof(tCRC));

	/* FINSレスポンスのコマンドメッセージ長の格納 */
	pResFins->dataSize = pRecvMsg->frameLen[0] + sizeof(tFinsPduResponseCode) - sizeof(tCRC);


	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/***********************************************************************
 * RUTからFINSコマンド受信時のデータ格納
 *------------------------------------------------------------
 *	戻り値 : 	受信完了   : TRUE
 *				受信未完了 : FALSE
 ***********************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/17* Modbus対応						TCS 若森
 **************************************************************/
DWORD MBS_RecvSerialData(	/* <MD> */
	pMultiMsg	pRecvMsg,		/* RUTからのシリアル受信データ	*/
	pMultiMsg	pSendMsg		/* RUTに送信したシリアルデータ	*/
){
	DWORD					dwMsgLen;			/* 受信データ格納位置						*/
	MBS_SerCmdCode			CmdCode;			/* コマンドコード							*/
	DWORD					dwRet = 0;			/* 戻り値									*/	/* <MD> */
	pMBS_SerCmderr			pSerCmdRecv;		/* Serialコマンドレスポンス(異常)バッファ	*/
	pMBS_SerCmderr			pSerCmdMsg;			/* Serialコマンドレスポンス(異常)バッファ	*/
	DWORD					dwIndex;
	short					sRet; 				/* 戻り値									*/	/* <MD> */

	DBGP(("Line:%d Storage serial data from RUT.\n",__LINE__));

	/* シリアルコマンドのポインタを取得 */
	pSerCmdMsg = (pMBS_SerCmderr)pSendMsg->frame[0];
	/*レスポンスの判定を行う（正常レスポンス or 異常レスポンス）*/
	pSerCmdRecv = (pMBS_SerCmderr)pRecvMsg->msg;

	/* 受信データ格納位置の取得 */
	dwMsgLen = pRecvMsg->msgLen;

	/* レスポンスの最短は5バイト */
	if ( dwMsgLen >= sizeof(tMBS_SerCmderr) ){
		/* 正常か異常かファンクションコードで確認 */
		CmdCode = MBS_GetResponseType( pSerCmdRecv->funcCode, pSerCmdMsg->funcCode );
/* <MD> ↓ */
		if ( CmdCode == MBS_READDEV ){
			/* FINS0501の正常レスポンスの最短は13バイト */
			if ( dwMsgLen >= sizeof(tMBS_SerReadDevCmdNormal) + 1 + sizeof(tCRC)){
				/* 受信が完了したかチェック */
				sRet = MBS_CheckRecvComp( CmdCode, pRecvMsg->msgLen );	/* <MD> */
				if( sRet == -1){
					/* 異常レスポンス : コマンドフォーマットエラー */
					dwRet = mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );
				}
				else if( !sRet ){
					/* 受信未完了 */
					dwRet = sRet;
				}
			}
			else{
				dwRet = 0;	/* <MD> */
			}
		}
/* <MD> ↑ */
		else{
			/* 受信が完了したかチェック */
			sRet = MBS_CheckRecvComp( CmdCode, pRecvMsg->msgLen );	/* <MD> */
			if( !sRet ){
				/* 受信未完了 */
				dwRet = sRet;
			}
		}
	}else{
		dwRet = 0;	/* <MD> */
		DBGP(("Line:%d Less than 5bytes: NotComp\n",__LINE__));
	}

	/* 有効データ受信により、フレームバッファに格納する */
	if( sRet == 1){	/* <MD> */
		dwIndex = pRecvMsg->frameCount;
		memcpy(&pRecvMsg->frame[dwIndex], pRecvMsg->msg, (int)dwMsgLen);
		pRecvMsg->frameLen[dwIndex] = dwMsgLen;
		pRecvMsg->frameCount++;
		/* メッセージエリアの初期化 */
		memset((BYTE *)pRecvMsg->msg, 0, pRecvMsg->msgLen);
		pRecvMsg->msgLen = 0;

#ifdef	MVEN_MSG_DUMP
		{
			int	iLoop;
			DBGPRN(("Line:%d SendResponseToApp(%lu):",__LINE__,dwMsgLen));
			for( iLoop=0; iLoop<dwMsgLen; iLoop++ ){
				DBGPRN(("%02X ", pRecvMsg->frame[dwIndex][iLoop]));
			}
			DBGPRN(("\n"));
		}
#endif

/* <MD> ↓ */
		/* 戻り値に受信完了の1を格納 */
		dwRet = 1;
/* <MD> ↑ */
	}

	return ( dwRet );	/* <MD> */

}
/*************************************************************
 *	送信したコマンド種別をとる(同時に正常か異常か判定)
 *------------------------------------------------------------
 *	戻り値 : 	正常:MBS_READ
 *					 MBS_WRITE
 *					 MBS_SETRESET
 *					 MBS_ECHOBACK
 *				異常:MBS_ERR
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/11* Modbus対応						TCS 若森
 **************************************************************/
MBS_SerCmdCode MBS_GetResponseType( BYTE ResfuncCode, BYTE SerfuncCode )
{
	MBS_SerCmdCode	CmdCode; 			/* 戻り値  */

	DBGP(("Line:%d 5bytes or more.\n",__LINE__));

	/* 正常か異常かファンクションコードで確認 */
	/* ファンクションコードが一致→正常 */
	/* ファンクションコードが不一致→異常  */
	if( ResfuncCode == SerfuncCode ){
		/* 正常 */
		DBGP(("Line:%d FunctionCode = %02X Response OK.\n",__LINE__,ResfuncCode));
		/* コマンドコードを確認 */
		switch( ResfuncCode ){
			case MBS_FUNC_0101_CB:
			case MBS_FUNC_0101_IB:
			case MBS_FUNC_0101_HR:
			case MBS_FUNC_0101_IR:
				CmdCode = MBS_READ;
				DBGP(("Line:%d Return CmdCode = MBS_READ\n",__LINE__));
				break;

			case MBS_FUNC_0102_CB:
			case MBS_FUNC_0102_HR:
			case MBS_FUNC_0102_SINGLE_HR:
				CmdCode = MBS_WRITE;
				DBGP(("Line:%d Return CmdCode = MBS_WRITE\n",__LINE__));
				break;

/* <MD> ↓ */
			case MBS_FUNC_0102_2301_CB:
/* <MD> ↑ */
				CmdCode = MBS_SETRESET;
				DBGP(("Line:%d Return CmdCode = MBS_SETRESET\n",__LINE__));
				break;

			case MBS_FUNC_0501_normal:
/* <MD> ↓ */
				CmdCode = MBS_READDEV;
/* <MD> ↑ */
				DBGP(("Line:%d Return CmdCode = MBS_READDEV\n",__LINE__));
				break;

			default:/* 異常 */
				CmdCode = MBS_ERR;
				DBGP(("Line:%d Return CmdCode = MBS_ERR\n",__LINE__));
				break;
		}
	}else{	/* 異常 */
		CmdCode = MBS_ERR;
		DBGP(("Line:%d FunctionCode Response Err\n",__LINE__));
		DBGP(("Line:%d Return CmdCode = MBS_ERR\n",__LINE__));
	}

	return( CmdCode );
}

/*************************************************************
 *	受信が完了したかをチェック
 *------------------------------------------------------------
 *	戻り値 : 	受信完了   : TRUE
 *				受信未完了 : FALSE
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *    *2008/01/18* 新規		Modbus対応					TCS 若森
 **************************************************************/
BOOL MBS_CheckRecvComp_2804( 
	pMultiMsg	pRecvMsg		/* RUTからのシリアル受信データ	*/
){

	DWORD						dwMsgLen;		/* 受信データ格納位置				*/
	WORD						wCrcLen;		/* CRCまでの総コマンド長			*/
	WORD						wCrc;			/* CRCコード(WORD型)				*/
	WORD						wRecvCrc;		/* CRCコード受信(WORD型)			*/
	tCRC						crc;
	BOOL						bRet = FALSE;	/* 戻り値 */
	DWORD					dwIndex;


	/* 受信データ格納位置の取得 */
	dwMsgLen = pRecvMsg->msgLen;

	/* レスポンスの最短は4バイト */
	if ( dwMsgLen >= 4 ){
		/* FINS2304コマンドによって送られたシリアルコマンドは期待長が可変長の為、CRCで確認 */
		wCrcLen = dwMsgLen - sizeof(tCRC);
		/*巡回冗長検査データCRCを算出*/
		wCrc = (WORD)MBS_GetCrcCode( (unsigned char*)pRecvMsg->msg, (unsigned short)wCrcLen );
		/* 受信したコマンドに付与されているCRC(後ろ2BYTE)を抜き出す */
		memcpy( &crc, &pRecvMsg->msg[dwMsgLen-2], sizeof(tCRC) );
		/* 数値化 */
		wRecvCrc = (WORD)GETCHANNEL( crc );

		if( wCrc == wRecvCrc){
			/* 受信完了 */
			bRet = TRUE;

			/* 有効データ受信により、フレームバッファに格納する */
			dwIndex = pRecvMsg->frameCount;
			memcpy(&pRecvMsg->frame[dwIndex], pRecvMsg->msg, (int)dwMsgLen);
			pRecvMsg->frameLen[dwIndex] = dwMsgLen;
			pRecvMsg->frameCount++;
			/* メッセージエリアの初期化 */
			memset((BYTE *)pRecvMsg->msg, 0, pRecvMsg->msgLen);
			pRecvMsg->msgLen = 0;
		}
		else{
			/* 受信未完了 */
			bRet = FALSE;
		}
	}
	else{
		/* 受信未完了 */
		bRet = FALSE;
	}

	return( bRet );
}

/*************************************************************
 *	受信が完了したかをチェック
 *------------------------------------------------------------
 *	戻り値 : 	受信完了   : TRUE
 *				受信未完了 : FALSE
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/17* Modbus対応						TCS 若森
 **************************************************************/
short MBS_CheckRecvComp( MBS_SerCmdCode CmdCode, DWORD msgLen )	/* <MD> */
{
	short			sRet; 				/* 戻り値			*/	/* <MD> */
	short			sLength;			/* 総コマンド長		*/	/* <MD> */

	/* シリアルコマンドの期待値を取得する */
/* <MD> ↓ */
	sLength = MBS_GetResponseLen( CmdCode );
	if( sLength == -1 ){
		sRet = sLength;
		return( sRet );
	}
/* <MD> ↑ */

	/* 総コマンド長に達しているかを判定 */
/* <MD> ↓ */
	if( msgLen >= sLength ){
		sRet = 1;
/* <MD> ↑ */
	}
	else{
		sRet = 0;	/* <MD> */
		DBGP(("Line:%d Less than HopeLength: NotComp\n",__LINE__));
	}

	return( sRet );	/* <MD> */
}
/*************************************************************
 *	シリアルコマンドの期待値を取得する
 *------------------------------------------------------------
 *	戻り値 : 	wLen
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/17* Modbus対応						TCS 若森
 **************************************************************/
short MBS_GetResponseLen( MBS_SerCmdCode CmdCode )
{
	pMBS_SerReadCmdNormal		pSerCmdNormal;		/* Serialコマンドレスポンス(正常)バッファ	*/
	pMBS_SerReadDevCmdNormal	pSerCmdNorReadDev;	/* Serialコマンドレスポンス(正常)バッファ	*/	/* <MD> */
	pMultiMsg					pRecvMsg;			/* MBSレスポンス							*/
	WORD						wDataSize;			/* 読出しバイト数(WORD型)					*/
	BYTE						byNextObjID;		/* Next Object ID							*/	/* <MD> */
	BYTE						byObjectLen;		/* オブジェクト長							*/	/* <MD> */
	short						sLen;				/* 戻り値									*/	/* <MD> */
	DWORD						dwSendIndex;		/* 送信Frameカレントインデックス			*/	/* <MD> */

	DBGP(("Line:%d Get Hope ResponseLen called.\n",__LINE__));

	/* 総コマンド長を取得する */
	switch( CmdCode ){
		case MBS_READ:
			/* RUTからのシリアル受信データ */
			pRecvMsg = &(sd.serialResponse);	
			/* 読出バイト数を取り出す */
			pSerCmdNormal = (pMBS_SerReadCmdNormal)pRecvMsg->msg;
			wDataSize = pSerCmdNormal->dataSize;
			sLen = sizeof(tMBS_SerReadCmdNormal) + wDataSize + sizeof(tCRC);	/* 総コマンド長 */	/* <MD> */
			DBGP(("Line:%d Reading data size = %d\n",__LINE__,wDataSize));
			DBGP(("Line:%d HopeLength = sizeof(tMBS_SerReadCmdNormal:to ReadData) + %d + sizeof(tCRC)\n",__LINE__,wDataSize));
			break;

		case MBS_WRITE:
		case MBS_SETRESET:
			sLen = sizeof(tMBS_SerWriteCmdNor);	/* <MD> */
			break;

/* <MD> ↓ */
		case MBS_READDEV:
			/* RUTからのシリアル受信データ */
			pRecvMsg = &(sd.serialResponse);	
			pSerCmdNorReadDev = (pMBS_SerReadDevCmdNormal)pRecvMsg->msg;
			/* Next Object IDを取り出す */
			byNextObjID = pSerCmdNorReadDev->NextObjID;
			/* オブジェクトデータ長を取り出す */
			byObjectLen = pSerCmdNorReadDev->ObjectLen;

			/* 送信Frameカレントインデックス取得 */
			dwSendIndex = sd.serialCommand.frameIndex;

			switch( dwSendIndex ){
				case 0:
					if( byNextObjID == 0x00 ){
						/* オブジェクトIDデータを3つ受信している */	
						/* オブジェクト1つ分を含めたコマンド長 */
						sLen = sizeof(tMBS_SerReadDevCmdNormal) + byObjectLen;

						/* 2つ目のオブジェクトデータ長を取り出す為、コマンド長を調整 */
						sLen += 2;		/* 2 = ObjectID(1BYTE)+Object Length(1BYTE) */
						/* オブジェクト長を取り出す */
						byObjectLen = pRecvMsg->msg[sLen];
						sLen = sLen + byObjectLen;					/* オブジェクト2つ分を含めたコマンド長 */

						/* 3つ目のオブジェクトデータ長を取り出す為、コマンド長を調整 */
						sLen += 2;		/* 2 = ObjectID(1BYTE)+Object Length(1BYTE) */
						/* オブジェクト長を取り出す */
						byObjectLen = pRecvMsg->msg[sLen];
						sLen = sLen + byObjectLen + sizeof(tCRC);	/* 総コマンド長 */
					}
					else if( byNextObjID == 0x01 ){
						/* オブジェクトIDデータを1つ受信している */	
						sLen = sizeof(tMBS_SerReadDevCmdNormal) + byObjectLen + sizeof(tCRC);	/* 総コマンド長 */
					}
					else if( byNextObjID == 0x02 ){
						/* オブジェクトIDデータを2つ受信している */	
						/* オブジェクト1つ分を含めたコマンド長 */
						sLen = sizeof(tMBS_SerReadDevCmdNormal) + byObjectLen;

						/* 2つ目のオブジェクトデータ長を取り出す為、コマンド長を調整 */
						sLen += 2;		/* 2 = ObjectID(1BYTE)+Object Length(1BYTE) */
						/* オブジェクト長を取り出す */
						byObjectLen = pRecvMsg->msg[sLen];
						sLen = sLen + byObjectLen + sizeof(tCRC);	/* 総コマンド長 */
					}
					else{
						sLen = -1;
					}
					break;

				case 1:
					if( byNextObjID == 0x02 ){
						/* オブジェクトIDデータを1つ受信している */	
						sLen = sizeof(tMBS_SerReadDevCmdNormal) + byObjectLen + sizeof(tCRC);	/* 総コマンド長 */
					}
					else{
						sLen = -1;
					}
					break;

				case 2:
					if( byNextObjID == 0x00 ){
						/* オブジェクトIDデータを1つ受信している */	
						sLen = sizeof(tMBS_SerReadDevCmdNormal) + byObjectLen + sizeof(tCRC);	/* 総コマンド長 */
					}
					else{
						sLen = -1;
					}
					break;

				default:
					/* 無処理 */
					break;
			}
			break;
/* <MD> ↑ */

		case MBS_ERR:
		default:
			sLen = sizeof(tMBS_SerCmderr);	/* <MD> */
			break;
	}

	DBGP(("Line:%d Return HopeLength = %02X\n",__LINE__,sLen));

	return( sLen );	/* <MD> */
}
/*************************************************************
 *	CRCチェック
 *------------------------------------------------------------
 *	戻り値 : 	CRC一致   : TRUE
 *				CRC不一致 : FALSE
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/17* Modbus対応						TCS 若森
 **************************************************************/
BOOL MBS_CheckResponse( 
	pMultiMsg	pRecvMsg		/* RUTからのシリアル受信データ	*/
){

	WORD						wCrcLen;		/* CRCまでの総コマンド長			*/
	DWORD						dwRecvIndex;	/* 受信Frameカレントインデックス	*/
	DWORD						dwSendIndex;	/* 送信Frameカレントインデックス	*/ /* <MD> */
	DWORD						dwRecvLen;		/* 受信バイト数						*/
	WORD						wCrc;			/* CRCコード(WORD型)				*/
	WORD						wRecvCrc;		/* CRCコード受信(WORD型)			*/
	tCRC						crc;
	BOOL						bRet;			/* 戻り値 */
	BYTE						byFuncCode;		/* ファンクションコード				*/ /* <MD> */
	pMBS_SerReadDevCmdNormal	pSerResCmd;		/* Serialレスポンス(正常)バッファ	*/ /* <MD> */
	BYTE						byMoreFollows;	/* More Follows						*/ /* <MD> */
	BYTE						byNextObjID;	/* Next Object ID					*/ /* <MD> */
	int							iIndex;			/* ループカウント					*/ /* <MD> */

	DBGP(("Line:%d CRC Check Response called.\n",__LINE__));

	/* 送信Frameカレントインデックス取得 */
	dwSendIndex = sd.serialCommand.frameIndex;
	/* 受信Frameカレントインデックス取得 */
	dwRecvIndex = pRecvMsg->frameIndex;
	/* 受信バイト数の取得 */
	dwRecvLen = pRecvMsg->frameLen[dwRecvIndex];

	wCrcLen = dwRecvLen - sizeof(tCRC);

	/*巡回冗長検査データCRCを算出*/
	wCrc = (WORD)MBS_GetCrcCode( (unsigned char*)&pRecvMsg->frame[dwRecvIndex][0], (unsigned short)wCrcLen );
	/* 受信したコマンドに付与されているCRC(後ろ2BYTE)を抜き出す */
	memcpy( &crc, &(pRecvMsg->frame[dwRecvIndex][dwRecvLen-2]), sizeof(tCRC) );
	/* 数値化 */
	wRecvCrc = (WORD)GETCHANNEL( crc );

	DBGP(("Line:%d Get CRC = %02X\n",__LINE__,wCrc));
	DBGP(("Line:%d RecvCRC = %02X\n",__LINE__,wRecvCrc));

	if( wCrc == wRecvCrc){
		DBGP(("Line:%d CRC called \n",__LINE__));
		DBGP(("Line:%d Return = CRC is Accord\n",__LINE__));
		bRet = TRUE;

/* <MD> ↓ */
		/* ファンクションコードから機種情報読出コマンドを取り出す */
		byFuncCode = pRecvMsg->frame[dwRecvIndex][2];
		if( byFuncCode == MBS_FUNC_0501_normal ){
			/* Serialレスポンスのポインタを取得 */
			pSerResCmd = (pMBS_SerReadDevCmdNormal)pRecvMsg->frame[dwRecvIndex];
			/* More Followsを取り出す */
			byMoreFollows = pSerResCmd->Follows;

			/* 分割送信が必要かどうか */
			if( byMoreFollows == 0x00 ){
				/* 分割送信必要なし → 残りのフレームをクリアする */
				/* 送信Frameカレントインデックスを見る */
				switch( dwSendIndex ){
					case 0:
						/* 不要となったシリアルメッセージを削除 */
						for( iIndex = 1; iIndex < 3; iIndex++ ){
							memset(& sd.serialCommand.frame[iIndex], 0x00, sizeof(BYTE)*cFINSMSG_SIZE );
							sd.serialCommand.frameLen[iIndex] = 0;
							sd.serialCommand.frameCount--;
						}
						break;

					case 1:
						/* 不要となったシリアルメッセージを削除 */
						memset(& sd.serialCommand.frame[2], 0x00, sizeof(BYTE)*cFINSMSG_SIZE );
						sd.serialCommand.frameLen[2] = 0;
						sd.serialCommand.frameCount--;
						break;

					case 2:
					default:
						/* 無処理 */
						break;
				}
			}
			else if( byMoreFollows == 0xFF ){
				/* 分割送信必要 → Next Object IDを取り出す */
				byNextObjID = pSerResCmd->NextObjID;
				if( byNextObjID == 0x02 ){
					/* 送信Frameカレントインデックスを見る */
					if( !dwSendIndex ){
						/* 現在受信したレスポンスは分割送信最初のフレームである為、次フレーム抽出調整 */
						/* このあとMulti_NextSendSerialDataでも次フレームを抽出しているが、フレームを2つ進めたい為、ここで調整を行う */
						(sd.serialCommand.frameIndex)++;
					}
				}
			}
		}
/* <MD> ↑ */
	}else{
		DBGP(("Line:%d Return CRC is NotAccord\n",__LINE__));
		bRet = FALSE;

	}
	return( bRet );

}

/*************************************************************
 *	ノードアドレスを取り出す
 *------------------------------------------------------------
 *	戻り値 : 	
 **************************************************************/
BYTE MBS_GetNodeAddr( pFinsMsg	pComFins )
{
	DBGP(("Line:%d GetNodeAddr Return Node Addr = %02X\n",__LINE__, pComFins->head.finsPci.DA1));

	return	pComFins->head.finsPci.DA1;
}

/*************************************************************
 *	シリアル送信したコマンドのスレーブアドレスを取得する
 *------------------------------------------------------------
 *	戻り値 : スレーブアドレス
 *------------------------------------------------------------
 *	補足説明：SlaveIdが0の場合のみ特殊処理が発生する為
 **************************************************************/
BYTE MBS_GetSlaveAddr( pMultiMsg pSendMsg )
{
	return	pSendMsg->frame[ pSendMsg->frameIndex ][ 0 ];
}

/*************************************************************
 *	指定した終了コードでFINS返信領域にコマンドを作成する
 *------------------------------------------------------------
 *	戻り値 : void
 *------------------------------------------------------------
 *	補足説明：Multi版では異常コードのみしか対応していない為
 **************************************************************/
void MBS_MakeResponseHeader(
	pFinsMsg	pComFins,
	pFinsMsg	pResFins,
	DWORD dwEndCode
	)
{
	/* 異常レスポンス生成 */
	pResFins->data[0] = pComFins->data[0];	/* MRC */
	pResFins->data[1] = pComFins->data[1];	/* SRC */

	/* データ長を格納 */
	pResFins->dataSize = FgwMsgManip_makeResponse2( pResFins->data, pResFins->data, dwEndCode );

	/* 中継異常時の処理 */
	if ( MRES_BIT_RELAYERROR & HIWORD(dwEndCode) ){
		pResFins->data[4] = sd.MyAddr.byNetAddr;
		pResFins->data[5] = sd.MyAddr.byNodeAddr;
		pResFins->dataSize += 2;
	}

	FinsHead_composeResponse( &(pComFins->head), &(pComFins->head) );
	memcpy( &(pResFins->head), &(pComFins->head), sizeof( FINSHEAD ));
	if ( mIsBroadcast( &pResFins->head )) {
		pResFins->head.finsPci.SA1 = sd.MyAddr.byNodeAddr;
	}
}

/*************************************************************
 *	MBSコマンド送信ディレイ時間を算出する。
 *------------------------------------------------------------
 *	戻り値 : コマンド送信ディレイ
 *------------------------------------------------------------
 *	補足説明：24ビット分+10msのディレイが必要(マニュアル参照)
 **************************************************************/
long MBS_GetCmdDelay( void )
{
	long lRet = 0; /* 戻り値 */


	/* 24bit分の時間を算出 */
	/* 24bit÷ボーレート×1000 = msec */
	lRet =	( MBS_WAIT_BIT*1000 / sd.ComStat.baudRate ) + 1	/* +1 → 小数点以下の切捨て分を切り上げに変更 */
			+ MBS_WAIT_BASE
			- MBS_WAIT_CONTROL;

	DBGP(("Line:%d wait baudRate = %lu\n",__LINE__,sd.ComStat.baudRate));
	DBGP(("Line:%d wait Base     = %d\n",__LINE__,MBS_WAIT_BASE));
	DBGP(("Line:%d wait control  = %d\n",__LINE__,MBS_WAIT_CONTROL));

	return( lRet );
}

/*************************************************************
 *	指定されたiniファイルから、指定されたセクション-メンバの
 *	値を取出し数値に変換して返す。
 *------------------------------------------------------------
 *	戻り値 : なし
 *------------------------------------------------------------
 *	補足説明：ここで設定したオフセットテーブルは
 *			  MBS_GetConvertInfo()で使用する
 **************************************************************/
static int GetSection_Int(
	char	*pbFileName,		/* ファイル名称 */
	char	*pbSection,			/* セクション名称 */
	char	*pbMember,			/* メンバ名称 */
	char	*pbDefault,			/* デフォルト */
	int		wbase,				/* 変換方法 0:10進、16:16進 */
	int		*pwValue			/* リターン値 */
)
{
	char	byValue[50];		/* キーに対する値(文字列)	*/

	*pwValue = 0;
	FgwProfile_getString( pbSection, pbMember, pbDefault, byValue, sizeof(byValue), pbFileName );
	return	FgwStringToNumeric( byValue, pwValue, wbase );
}

/*************************************************************
 *	HostTable.iniからチャネル種別毎のオフセットを取得する。
 *------------------------------------------------------------
 *	戻り値 : なし
 *------------------------------------------------------------
 *	補足説明：ここで設定したオフセットテーブルは
 *			  MBS_GetConvertInfo()で使用する
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *<MD>*2008/01/10* Modbus対応						TCS 若森
 **************************************************************/
void MBS_SetConvertInfo(void)
{
	int		i;
	int		nRet;
	int		nHost;
	int		nTable;
	int		nValue;
	int		dwPort;				/* ポートを判定する数値 */
	pMBS_ConvertAddr	ptbl_conv = &g_ConvertAddr;
	char	byKey[50];			/* キー(文字列)	*/

	/*** アドレス変換テーブル初期化 ***/
	memset(ptbl_conv,0,sizeof(tMBS_ConvertAddr));
	memset(ptbl_conv->bNodeToTbl,0xFF,256);

	/*** Hosttbl.iniから(nHostに)ホスト数を取り出す ***/
	/*** 取り出したホスト数はホストテーブル検索処理で使用する ***/
	nRet = GetSection_Int(cPROFILE_FNAME_HOSTTABLE,cPROFILE_HOSTSNUM, cPROFILE_HOSTSNUM,"0",0,&nHost);
	if ( ( nRet == FALSE ) || ( nHost < cPROFILE_HOSTSNUMMIN ) ) {
		/* 数字(10進)に変換できない時と(nHostが)マイナスの時は登録ホストなし */
		nHost = 0;
	}else if ( ( nHost > cPROFILE_HOSTSNUMMAX ) ){
		/* (nHostが)仕様MAX(101)を超えた時101とする */
		nHost = cPROFILE_HOSTSNUMMAX;
	}

	/* ポートＡ or ポートＢ文字列設定(ホストテーブル検索時に使用する) */
	if( gDeviceNo ){
		dwPort = cPROFILE_NETISPORTB;	/* 112 */
	}else{
		dwPort = cPROFILE_NETISPORTA;	/* 111 */
	}

	/* ホストテーブル検索 */
	for( i=1 ; i<=nHost ; i++ ){
		sprintf(byKey,cPROFILE_HOSTNAME,i);		/* byKey = "HOSTn"(n:1〜101) */
		nRet = GetSection_Int(cPROFILE_FNAME_HOSTTABLE,byKey,cPROFILE_HOSTTYPE,	"0",0,&nValue);
		if((nRet && (nValue == cPROFILE_HOSTTYPEISMP)) ||		/* ホストタイプが安川MP(20),Modbus機器(32、33)の場合か */
		   (nRet && (nValue == cPROFILE_HOSTTYPEMod_Modicon)) || (nRet && (nValue == cPROFILE_HOSTTYPEMod_IEC))){	/* <MD> */
													/* cPROFILE_NETADDR = "NetAddr" */
			nRet = GetSection_Int(cPROFILE_FNAME_HOSTTABLE,byKey,cPROFILE_NETADDR, "0",0,&nValue);
			/* ネットワーク番号がシリアルＡ or シリアルＢ */
			if( nRet && (nValue == dwPort) ){
				nTable = ptbl_conv->bHostNum;	/* 現在のテーブル登録数を取得 */
				/* IWオフセットを獲得する。 cPROFILE_IWOFFSET = "InputRegisterOffset" */
				nRet = GetSection_Int(cPROFILE_FNAME_HOSTTABLE,byKey,cPROFILE_IWOFFSET,"0",0,&nValue);
				if ( (nRet == FALSE) || (nValue < cPROFILE_IWMIN) || (nValue > cPROFILE_IWMAX) ) {
					/* 変換できない時、マイナスの時、ＭＡＸ超えは０ */
					ptbl_conv->tHostInfo[nTable].dIWoffset = 0;
				}else{
					ptbl_conv->tHostInfo[nTable].dIWoffset = nValue;
				}

				/* IBオフセットを獲得する。 cPROFILE_IBOFFSET = "InputRelayOffset" */
				nRet = GetSection_Int(cPROFILE_FNAME_HOSTTABLE,byKey,cPROFILE_IBOFFSET,"0",0,&nValue);
				if ( (nRet == FALSE) || (nValue < cPROFILE_IBMIN) || (nValue > cPROFILE_IBMAX) ) {
					/* 変換できない時、マイナスの時、ＭＡＸ超えは０ */
					ptbl_conv->tHostInfo[nTable].dIBoffset = 0;
				}else{
					ptbl_conv->tHostInfo[nTable].dIBoffset = nValue;
				}

				/* MWオフセットを獲得する。 cPROFILE_MWOFFSET = "HoldingRegisterOffset" */
				nRet = GetSection_Int(cPROFILE_FNAME_HOSTTABLE,byKey,cPROFILE_MWOFFSET,"0",0,&nValue);
				if ( (nRet == FALSE) || (nValue < cPROFILE_MWMIN) || (nValue > cPROFILE_MWMAX) ) {
					/* 変換できない時、マイナスの時、ＭＡＸ超えは０ */
					ptbl_conv->tHostInfo[nTable].dMWoffset = 0;
				}else{
					ptbl_conv->tHostInfo[nTable].dMWoffset = nValue;
				}

				/* MBオフセットを獲得する。 cPROFILE_MBOFFSET = "CoilOffset" */
				nRet = GetSection_Int(cPROFILE_FNAME_HOSTTABLE,byKey,cPROFILE_MBOFFSET,"0",0,&nValue);
				if ( (nRet == FALSE) || (nValue < cPROFILE_MBMIN) || (nValue > cPROFILE_MBMAX) ) {
					/* 変換できない時、マイナスの時、ＭＡＸ超えは０ */
					ptbl_conv->tHostInfo[nTable].dMBoffset = 0;
				}else{
					ptbl_conv->tHostInfo[nTable].dMBoffset = nValue;
				}
				/* どれかが0以外の場合は登録数インクリメント、ノードアドレス設定 */
				if( ptbl_conv->tHostInfo[nTable].dIWoffset != 0 ||
					ptbl_conv->tHostInfo[nTable].dIBoffset != 0 ||
					ptbl_conv->tHostInfo[nTable].dMWoffset != 0 ||
					ptbl_conv->tHostInfo[nTable].dMBoffset != 0 ){
					nRet = GetSection_Int(cPROFILE_FNAME_HOSTTABLE,byKey,cPROFILE_NODEADDR,"0",0,&nTable);
					if ( nRet == FALSE || nTable < mNODEID_MIN || nTable > mNODEID_MAX ) {
						/* ノードアドレスが不正な場合登録しない */
						ptbl_conv->tHostInfo[nTable].dIWoffset = 0;
						ptbl_conv->tHostInfo[nTable].dIBoffset = 0;
						ptbl_conv->tHostInfo[nTable].dMWoffset = 0;
						ptbl_conv->tHostInfo[nTable].dMBoffset = 0;
					}else{
						ptbl_conv->bNodeToTbl[nTable] = ptbl_conv->bHostNum;
						ptbl_conv->bHostNum ++;
					}
				}
			}
		}
	}

	DBGP(("bHostNum=%d\n",ptbl_conv->bHostNum));
	DBGP(("1 dIWoffset=%d dIBoffset=%d dMWoffset=%d dMBoffset=%d \n",
			ptbl_conv->tHostInfo[0].dIWoffset,ptbl_conv->tHostInfo[0].dIBoffset,
			ptbl_conv->tHostInfo[0].dMWoffset,ptbl_conv->tHostInfo[0].dMBoffset));
	DBGP(("2 dIWoffset=%d dIBoffset=%d dMWoffset=%d dMBoffset=%d \n",
			ptbl_conv->tHostInfo[1].dIWoffset,ptbl_conv->tHostInfo[1].dIBoffset,
			ptbl_conv->tHostInfo[1].dMWoffset,ptbl_conv->tHostInfo[1].dMBoffset));
	DBGP(("3 dIWoffset=%d dIBoffset=%d dMWoffset=%d dMBoffset=%d \n",
			ptbl_conv->tHostInfo[2].dIWoffset,ptbl_conv->tHostInfo[2].dIBoffset,
			ptbl_conv->tHostInfo[2].dMWoffset,ptbl_conv->tHostInfo[2].dMBoffset));
	DBGP(("4 dIWoffset=%d dIBoffset=%d dMWoffset=%d dMBoffset=%d \n",
			ptbl_conv->tHostInfo[3].dIWoffset,ptbl_conv->tHostInfo[3].dIBoffset,
			ptbl_conv->tHostInfo[3].dMWoffset,ptbl_conv->tHostInfo[3].dMBoffset));
	DBGP(("5 dIWoffset=%d dIBoffset=%d dMWoffset=%d dMBoffset=%d \n",
			ptbl_conv->tHostInfo[4].dIWoffset,ptbl_conv->tHostInfo[4].dIBoffset,
			ptbl_conv->tHostInfo[4].dMWoffset,ptbl_conv->tHostInfo[4].dMBoffset));
	DBGP(("1 bNodeToTbl=%02X %02X %02X %02X %02X %02X %02X %02X %02X %02X\n",
			ptbl_conv->bNodeToTbl[0],ptbl_conv->bNodeToTbl[1],ptbl_conv->bNodeToTbl[2],
			ptbl_conv->bNodeToTbl[3],ptbl_conv->bNodeToTbl[4],ptbl_conv->bNodeToTbl[5],
			ptbl_conv->bNodeToTbl[6],ptbl_conv->bNodeToTbl[7],ptbl_conv->bNodeToTbl[8],
			ptbl_conv->bNodeToTbl[9]));
	DBGP(("2 bNodeToTbl=%02X %02X %02X %02X %02X %02X %02X %02X %02X %02X\n",
			ptbl_conv->bNodeToTbl[10],ptbl_conv->bNodeToTbl[11],ptbl_conv->bNodeToTbl[12],
			ptbl_conv->bNodeToTbl[13],ptbl_conv->bNodeToTbl[14],ptbl_conv->bNodeToTbl[15],
			ptbl_conv->bNodeToTbl[16],ptbl_conv->bNodeToTbl[17],ptbl_conv->bNodeToTbl[18],
			ptbl_conv->bNodeToTbl[19]));
}

/*************************************************************
 *	ノード番号とチャネル種別からオフセットを返す。
 *------------------------------------------------------------
 *	戻り値 : FINSアドレス−オフセット値
 *			 (マイナスの場合、上位モジュールで1104をCprocに返す。)
 *------------------------------------------------------------
 *	補足説明：MBS_SetConvertInfo()で設定したオフセットテーブルから
 *			  オフセットを算出する
 **************************************************************/
int32 MBS_GetConvertInfo( BYTE bSlave, BYTE bType, WORD *pFinsAddr)
{
	int32				ret;
	DWORD				tmp;
	int					tblno;
	pMBS_ConvertAddr	ptbl_conv = &g_ConvertAddr;

	tmp = (DWORD) *pFinsAddr;		/* 16bit->32bitに0拡張 */

	DBGP(("(1) bSlave=%d bType=%X tmp=%lu\n",bSlave,bType,tmp));

	/* テーブルが全くなしの場合は変換せずにアドレスを返す */
	if( ! ptbl_conv->bHostNum ){
		return tmp;
	}

	/* ノードに対するテーブルがない場合は変換せずにアドレスを返す */
	if( ptbl_conv->bNodeToTbl[bSlave+1] == 0xFF ){
		return tmp;
	}

	tblno = ptbl_conv->bNodeToTbl[bSlave+1];

	/* ノードを検索する */
	switch(bType){
	case	MBS_TYPE_IR_ABS:		ret = tmp - ptbl_conv->tHostInfo[tblno].dIWoffset;	break;
	case	MBS_TYPE_IB_ABS:		ret = tmp - ptbl_conv->tHostInfo[tblno].dIBoffset;	break;
	case	MBS_TYPE_HR_WORD_ABS:	ret = tmp - ptbl_conv->tHostInfo[tblno].dMWoffset;	break;

	case	MBS_TYPE_CB_BIT_ABS:
	case	MBS_TYPE_CB_WORD_ABS:	ret = tmp - ptbl_conv->tHostInfo[tblno].dMBoffset;	break;

	default:						ret = tmp;											break;
	}

	*pFinsAddr = ret & 0x0000ffff;

	DBGP(("(2) ret=%ld *pFinsAddr=%d\n\n",ret,*pFinsAddr));

	return ret;
}

/**************************************************************
 *	INIファイル設定値読込(Hosttable.ini)
 *------------------------------------------------------------
 *	補足説明：読み込んだ情報はグローバルで管理する
 **************************************************************/
/* rv * date     * reason
 **************************************************************
 *    *2008/01/11* 新規		Modbus対応				TCS 若森
 **************************************************************/
void MBS_ReadProfile_Hosttbl(void)
{
	int		cnt;				/* ループカウンタ			*/
	int		nValue;				/* キーに対する値(数値)		*/
	char	byValue[50];		/* キーに対する値(文字列)	*/
	int		nRet;				/* 戻り値					*/
	BYTE	byHosts;			/* Hosts値					*/
	char	cHost[10];			/* Host[?]値				*/
	BYTE	byHosttype;			/* ホストタイプ				*/
	BYTE	byNode = 0;			/* ノードアドレス			*/
	pMBS_MaxDataLength	ptbl_MaxLen = gMBS_MaxDataLength;

	/*** テーブル初期化 ***/
	memset(ptbl_MaxLen,0,255);

	/*-------------------------------*/
 	/* [Hosts]						 */
	/* Hosts = ???					 */
	/*-------------------------------*/
	/* Hostsを取り出す */
	FgwProfile_getString(
			cPROFILE_HOSTSNUM,
			cPROFILE_HOSTSNUM,
			"0",
			byValue,
			sizeof(byValue),
			cPROFILE_FNAME_HOSTTABLE
			);
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if((nRet == FALSE ) || ( nValue < cPROFILE_HOSTSNUMMIN)){
		/* 数字(10進)に変換できない時と(nValueが)マイナスの時は登録ホストなし */
		byHosts = 0;
	}
	else if ( ( nValue > cPROFILE_HOSTSNUMMAX ) ){
		/* (nValueが)仕様MAX(101)を超えた時101とする */
		byHosts = cPROFILE_HOSTSNUMMAX;
	}
	else{
		byHosts = (BYTE)nValue;
	}

	/* Hostsの値分ループ */
	for( cnt = 1; cnt <= byHosts; cnt++ ){
		sprintf(cHost, cPROFILE_HOSTNAME, cnt);
		/*-------------------------------*/
		/* [Host?]						 */
		/* HostType = ???				 */
		/*-------------------------------*/
		/* HostTypeを取り出す */
		FgwProfile_getString(
				cHost,
				cPROFILE_HOSTTYPE,
				"0",
				byValue,
				sizeof(byValue),
				cPROFILE_FNAME_HOSTTABLE
				);
		nRet = FgwStringToNumeric( byValue, &nValue, 0 );
		if( nRet == FALSE ) {
			FgwStringToNumeric( "0", &nValue, 0 );
		}
		byHosttype = (BYTE)nValue;

		/* HostTypeチェック */
		/* ホストタイプがModbus機器(32、33)の場合か */
		if((byHosttype == cPROFILE_HOSTTYPEMod_Modicon) || (byHosttype == cPROFILE_HOSTTYPEMod_IEC)){
			/*-------------------------------*/
			/* [Host?]						 */
			/* NodeAddr = ???				 */
			/*-------------------------------*/
			/* ネットアドレスを取り出す NSV8.2 CB73修正 */
			FgwProfile_getString( cHost, cPROFILE_NETADDR, cPROFILE_ENTRY_NET_DEFAULT, byValue, sizeof(byValue), cPROFILE_FNAME_HOSTTABLE );
			nRet = FgwStringToNumeric( byValue, &nValue, 0 );
			/* ネットアドレスがこのシリアルポートのものである場合だけホスト種別をチェックする NSV8.2 CB73修正 */
			if ( (nRet!=FALSE) && IS_NET_ADDR_FOR_THIS_PORT(nValue) )
			{
				/* ノードアドレスを取り出す */
				FgwProfile_getString(cHost, cPROFILE_NODEADDR, "0", byValue, sizeof(byValue), cPROFILE_FNAME_HOSTTABLE);
				nRet = FgwStringToNumeric( byValue, &nValue, 0 );
				if((nRet == FALSE) || (nValue < 1) || (248 < nValue)) {
					/* ノードアドレスが不正な場合登録しない */
					/* 無処理 */
				}
				else{
					/* MBSのノードアドレスは−１する */
					byNode = (BYTE)nValue - 1;

					/* byNodeをgMBS_HostType_Tableに格納しHostTypeをセット */
					ptbl_MaxLen[byNode].byHosttype = byHosttype;

					/*-------------------------------*/
					/* [Host?]						 */
					/* 0101MAX = ???				 */
					/*-------------------------------*/
					/* 1コマンドあたり最大データ長(読出)を取り出す cPROFILE_0101MAX = "0101MAX" */
					FgwProfile_getString(cHost, cPROFILE_0101MAX, "40", byValue, sizeof(byValue), cPROFILE_FNAME_HOSTTABLE );
					nRet = FgwStringToNumeric( byValue, &nValue, 0 );
					if ( (nRet == FALSE) || (nValue < cPROFILE_0101DataMIN) || (nValue > cPROFILE_0101DataMAX) ) {
						/* 変換できない時、マイナスの時、ＭＡＸ超えはデフォルト設定 40 */
						ptbl_MaxLen[byNode].by0101MAX = 40;
					}else{
						ptbl_MaxLen[byNode].by0101MAX = (BYTE)nValue;
					}

					/*-------------------------------*/
					/* [Host?]						 */
					/* 0102MAX = ???				 */
					/*-------------------------------*/
					/* 1コマンドあたり最大データ長(ワード書込)を取り出す cPROFILE_0102MAX = "0102MAX" */
					FgwProfile_getString(cHost, cPROFILE_0102MAX, "40", byValue, sizeof(byValue), cPROFILE_FNAME_HOSTTABLE );
					nRet = FgwStringToNumeric( byValue, &nValue, 0 );
					if ( (nRet == FALSE) || (nValue < cPROFILE_0102DataMIN) || (nValue > cPROFILE_0102DataMAX) ) {
						/* 変換できない時、マイナスの時、ＭＡＸ超えはデフォルト設定 40 */
						ptbl_MaxLen[byNode].by0102MAX = 40;
					}else{
						ptbl_MaxLen[byNode].by0102MAX = (BYTE)nValue;
					}

					/*-------------------------------*/
					/* [Host?]						 */
					/* 0102BITMAX = ???				 */
					/*-------------------------------*/
					/* 1コマンドあたり最大データ長(ビット書込)を取り出す cPROFILE_0102BITMAX = "0102BITMAX" */
					FgwProfile_getString(cHost, cPROFILE_0102BITMAX, "320", byValue, sizeof(byValue), cPROFILE_FNAME_HOSTTABLE);
					nRet = FgwStringToNumeric( byValue, &nValue, 0 );
					if ( (nRet == FALSE) || (nValue < cPROFILE_0102BitDataMIN) || (nValue > cPROFILE_0102BitDataMAX) ) {
						/* 変換できない時、マイナスの時、ＭＡＸ超えはデフォルト設定 320 */
						ptbl_MaxLen[byNode].w0102BITMAX = 320;
					}else{
						ptbl_MaxLen[byNode].w0102BITMAX = (WORD)nValue;
					}
					
					/*-------------------------------*/
					/* [Host?]						 */
					/* 0101BITMAX = ???				 */
					/*-------------------------------*/
					/* 1コマンドあたり最大データ長(ビット読出)を取り出す cPROFILE_0101BITMAX = "0101BITMAX" */
					FgwProfile_getString(cHost, cPROFILE_0101BITMAX, "320", byValue, sizeof(byValue), cPROFILE_FNAME_HOSTTABLE);
					nRet = FgwStringToNumeric( byValue, &nValue, 0 );
					if ( (nRet == FALSE) || (nValue < cPROFILE_0101BitDataMIN) || (nValue > cPROFILE_0101BitDataMAX) ) {
						/* 変換できない時、マイナスの時、ＭＡＸ超えはデフォルト設定 320 */
						ptbl_MaxLen[byNode].w0101BITMAX = 320;
					}else{
						ptbl_MaxLen[byNode].w0101BITMAX = (WORD)nValue;
					}
				} /* if ( (nRet!=FALSE) && IS_NET_ADDR_FOR_THIS_PORT(nValue) ) */
			}
		}else{
			/* 上記のHostType以外 */
			/* 無処理 */
		}
	}
}

/****************************************************************************
 *	Appからのコマンド受信
 ****************************************************************************/
/* rv * date     * reason
 ****************************************************************************
 *    *2008/01/21* 新規		Modbus対応								TCS 若森
 ****************************************************************************/
DWORD MBS_RecvCommandFromApp( void )
{
	tFinsMsg		RecvFins;			/* 受信バッファ							*/
	tFinsMsg		SendFins;			/* 送信バッファ							*/
	BOOL			bLoop	= FALSE;	/* ループ条件							*/
	DWORD			dwEvent;			/* イベント変数(受信した際のイベント)	*/


	while ( bLoop == FALSE ) {
		/* メッセージ格納エリアの初期化 */
		RecvFins.dataSize = 0;
		SendFins.dataSize = 0;

		/* Appからのコマンド要求を期待 */
		dwEvent = MBS_FinsReceiver( &RecvFins, INFINITE );

#ifdef MVEN_MSG_DUMP
		{
			int				iLoop;
			DBGPRN(("Line:%d RecvFromApp(%d):",__LINE__,RecvFins.dataSize));
			for( iLoop=0; iLoop<RecvFins.dataSize; iLoop++ ){
				DBGPRN(("%02X ",RecvFins.data[iLoop]));
			}
			DBGPRN(("\n"));
		}
#endif

		switch( dwEvent ){
		/* 自宛てコマンド */
		case cEVENT_OWN_COMMAND:
			/* 自宛てコマンド処理 */
			dwEvent = Multi_FinsOwnCommand( &RecvFins, &SendFins );
			break;

		/* 他宛てコマンド */
		case cEVENT_OTHER_COMMAND:
			/* レスポンス生成時に使用するためコマンドを待避	*/
			Multi_ClearConvertBuffer( cALL_BACKUP );
			Multi_SetFinsCommand( &RecvFins );
			/* リトライ回数の初期化 */
			sd.retryCnt = 0;
			/* 送信中とする */
			Multi_SetDuringSend( TRUE );
			/* 外部へのコマンド発行時のTicksを格納 */
			Multi_StartRutTime();
			bLoop = TRUE;	/* 次の状態遷移(Fins → Serial変換)へ */
			break;
		case cEVENT_RECV_SIGNAL:	/* シグナル発生 */
			bLoop = TRUE;
			break;
		default:					/* その他は、無処理 */
			break;
		}
	}

	return ( dwEvent );
}

/****************************************************************************
 *	FINS受信(Finsを受信し、その内容を返す)
 * 戻り値 : cEVENT_OWN_COMMAND	  : 自宛てコマンド受信
 *			cEVENT_OWN_RESPONSE   : 自宛てレスポンス受信
 *			cEVENT_OTHER_COMMAND  : 他宛てコマンド受信
 *			cEVENT_OTHER_RESPONSE : 他宛てレスポンス受信
 *			cEVENT_OTHER_RESPONSE : 他宛てレスポンス受信
 *			cEVENT_RECV_TIMEOUT   : タイムアウト受信
 *			cEVENT_RECV_SIGNAL	  : シグナル受信
 ****************************************************************************/
/* rv * date     * reason
 ****************************************************************************
 *    *2008/01/21* 新規		Modbus対応								TCS 若森
 ****************************************************************************/
DWORD MBS_FinsReceiver(
	pFinsMsg	pRecvFins,
	DWORD		dwTimeOut
	)
{
	DWORD		dwEvent = 0;
	BOOL		bOwn = FALSE;
	BOOL		bCommand = FALSE;

	/* FINS2804他宛て受信フラグリセット */
	gRecvOTHER_FINS2804 = 0;

	pRecvFins->dataSize = Fins_receiveData(	sd.hFinsReceiver, &(pRecvFins->head), pRecvFins->data, sizeof(pRecvFins->data), dwTimeOut );
	/* シグナル発生確認 */
	if(sd.signalOccurred == TRUE){
		dwEvent = cEVENT_RECV_SIGNAL;
		sd.signalOccurred = FALSE;
		DBGP(("[FinsReceiver] exitFlag ON.\n"));
	} else {
		if ( pRecvFins->dataSize > 0 ){
			switch ( pRecvFins->head.gwPci.usProtoType ) {
			case C_PROTOCOL_FINS:
				bOwn = Fins_IsOwnMessage( sd.hFinsReceiver, &(pRecvFins->head) );
				bCommand = mIsFinsCommand( &(pRecvFins->head) );
				if (( bOwn == TRUE ) && ( bCommand == TRUE)){
					if((pRecvFins->data[0] == 0x28) && (pRecvFins->data[1] == 0x04)){
						/* FINS2804の場合は自宛てコマンドではなく、他宛てコマンドとして処理する */
						dwEvent = cEVENT_OTHER_COMMAND;
					}
					else{
						dwEvent = cEVENT_OWN_COMMAND;
					}
				}
				if (( bOwn == TRUE ) && ( bCommand == FALSE)){
					if((pRecvFins->data[0] == 0x28) && (pRecvFins->data[1] == 0x04)){
						/* FINS2804の場合は自宛てコマンドではなく、他宛てコマンドとして処理する */
						dwEvent = cEVENT_OTHER_RESPONSE;
					}
					else{
						dwEvent = cEVENT_OWN_RESPONSE;
					}
				}

				if (( bOwn == FALSE ) && ( bCommand == TRUE)){
					dwEvent = cEVENT_OTHER_COMMAND;
					if((pRecvFins->data[0] == 0x28) && (pRecvFins->data[1] == 0x04)){
						/* 他宛てコマンドで受信したFINS2804コマンドはMBS_RecvFinsでエラーを返す為、フラグに1をセットする */
						gRecvOTHER_FINS2804 = 1;
					}
				}

				if (( bOwn == FALSE ) && ( bCommand == FALSE)){
					dwEvent = cEVENT_OTHER_RESPONSE;
					if((pRecvFins->data[0] == 0x28) && (pRecvFins->data[1] == 0x04)){
						/* 他宛てコマンドで受信したFINS2804コマンドはMBS_RecvFinsでエラーを返す為、フラグに1をセットする */
						gRecvOTHER_FINS2804 = 1;
					}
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
	return ( dwEvent );
}

