/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2005
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <time.h>
#include <stddef.h>
//#include <sysglob.h>
#include <string.h>

#include <finspdu.h>
#include <FinsResp.h>
#include <FgwGenlib.h>
#include <FgwProfile.h>

#include "Multi_Unit.h"
#include "Multi_Common.h"
#include "Multi_Trans.h"
#include "errmsg.h"
#include "HMI_Proc.h"
#include "HMI_Error.h"

typedef	unsigned long	u_int32;
typedef	long			int32;

/* INIファイル読込情報 */
tHMI_Profile			g_HMIProfile;

/* 接続確認コマンドのリトライ情報 */
tHMI_ConnectRetryTbl	g_HMICntRetryInfo;


extern	void	wait_ms(int msec);
extern	int		rut_param(int spd, int wid, int stp, int par);


static	BYTE	HMI_calc_bcc( BYTE *msg, int len );
static	long	HMI_CheckResponse( pMultiMsg pSendMsg, pMultiMsg pRecvMsg );
static	DWORD	HMI_SerialtoFinsEndCode( BYTE *pSerialEnd );
static	DWORD	HMI_FINStoSerial0101(pFinsMsg pComFins, pMultiMsg pSendMsg);
static	DWORD	HMI_FINStoSerial0102(pFinsMsg pComFins, pMultiMsg pSendMsg);
static	DWORD	HMI_FINStoSerial2301(pFinsMsg pComFins, pMultiMsg pSendMsg);
static	DWORD	HMI_FINStoSerial0501(pFinsMsg pComFins, pMultiMsg pSendMsg);
static	DWORD	HMI_SerialtoFINS0101(pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);
static	DWORD	HMI_SerialtoFINS0102(pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);
static	DWORD	HMI_SerialtoFINS2301(pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);
static	DWORD	HMI_SerialtoFINS0501(pFinsMsg pComFins, pFinsMsg pResFins, pMultiMsg pRecvMsg);
static	DWORD	HMI_SetConnectCmd1( pMultiMsg pSendMsg );
static	DWORD	HMI_SetConnectCmd2( pMultiMsg pSendMsg );
static	DWORD	HMI_SetConnectCmd3( pMultiMsg pSendMsg );
static	DWORD	HMI_SetConnectCmd4( pMultiMsg pSendMsg );
static	BOOL	HMI_ConnectCmdProc( BYTE *pMsg );
static	BOOL	HMI_IsProhibitionData( const BYTE *data, int iSize );
static	void	HMI_ClearTmpFinsMsg( void );
static	void	HMI_BackupFinsMsg( tFinsPduCommandCode *code, pFinsMsg pComFins );
static	BOOL	HMI_IsIgnoreMsg( BYTE *pRecvMsg );
static	BOOL	HMI_IsConnectCmd( BYTE *pMsg );
static	BOOL	HMI_DelMsgInFrame( pMultiMsg pResponseMsg );
static	BOOL	HMI_DelConnectMsg( pMultiMsg pMsg );
static	BYTE	HMI_GetPTMpiAddr( void );
static	BYTE	HMI_GetPLCMpiAddr( void );
static	BYTE	HMI_GetCPUSlotNo( void );
static	BYTE	HMI_GetPLCRackNo( void );
static	BOOL	HMI_GetResponseResult( BYTE *pSendMsg, BYTE *pRecvMsg );

static	HMI_SpeedType		HMI_GetMySpeed( void );
static	HMI_MaxMpiAddrType	HMI_GetMaxMpiAddr( void );
static	HMI_DeviceType		HMI_DeviceCheck( BYTE bFinsCode );


/*************************************************************
 *	HMI終了コードをFINS終了コードに変換する
 *------------------------------------------------------------
 *	戻り値 : FINS終了コード
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD HMI_SerialtoFinsEndCode(
	BYTE *pSerialEnd	/* HMIの終了コード		*/
	)
{
	DWORD	dwRet;		/* 戻り値		*/

	/* return valueをUSHORT型に変換 */
	switch( mMakeCommandCode(pSerialEnd[0], pSerialEnd[1]) ){
		/* 正常レスポンス */
		case HMI_OK:			dwRet = mMakeFinishCode( MRES_OK, SRES_OK );	break;

		/* HMI Adapterのエラーコード */				/*	byMRES		bySRES	*/
		case HMI_ADPERR_0101:	dwRet = mMakeFinishCode( 0x01, 0x01 );	break;/* 通信接続が有効でない					*/
		case HMI_ADPERR_0200:	dwRet = mMakeFinishCode( 0x01, 0x02 );	break;/* これ以上有効な手段がない				*/
		case HMI_ADPERR_0201:	dwRet = mMakeFinishCode( 0x01, 0x03 );	break;/* 与えられたインターフェイスが正しくない	*/
		case HMI_ADPERR_0202:	dwRet = mMakeFinishCode( 0x01, 0x04 );	break;/* 与えられたインターフェイスが多い		*/
		case HMI_ADPERR_0204:	dwRet = mMakeFinishCode( 0x01, 0x05 );	break;/* すでに接続されている					*/
		case HMI_ADPERR_0381:	dwRet = mMakeFinishCode( 0x01, 0x06 );	break;/* adapterの重大な内部エラー				*/
		case HMI_ADPERR_0800:	dwRet = mMakeFinishCode( 0x01, 0x07 );	break;/* adapter busy							*/
		case HMI_ADPERR_4001:	dwRet = mMakeFinishCode( 0x02, 0x01 );	break;/* 無効な処理である						*/
		case HMI_ADPERR_4002:	dwRet = mMakeFinishCode( 0x02, 0x02 );	break;/* 通信接続が有効でない					*/
		case HMI_ADPERR_4004:	dwRet = mMakeFinishCode( 0x02, 0x03 );	break;/* MPI接続が破壊されている					*/
		case HMI_ADPERR_8105:	dwRet = mMakeFinishCode( 0x02, 0x04 );	break;/* 無効なアドレスである					*/
		case HMI_ADPERR_8500:	dwRet = mMakeFinishCode( 0x03, 0x01 );	break;/* 正しくないPDUサイズである				*/
		case HMI_ADPERR_D802:	dwRet = mMakeFinishCode( 0x03, 0x02 );	break;/* 作業が存在しない						*/
		case HMI_ADPERR_FFCF:	dwRet = mMakeFinishCode( 0x03, 0x03 );	break;/* functionパラメータが無効である			*/
		case HMI_ADPERR_FFFD:	dwRet = mMakeFinishCode( 0x03, 0x04 );	break;/* 不明なfunctionである					*/
		case HMI_ADPERR_FFFE:	dwRet = mMakeFinishCode( 0x04, 0x01 );	break;/* 不明なエラーである						*/
		case HMI_ADPERR_FFFF:	dwRet = mMakeFinishCode( 0x02, 0x05 );	break;/* タイムアウト							*/

		/* start_toolコマンド独自ののエラーコード */
		case HMI_TOOLERR_0313:	dwRet = mMakeFinishCode( 0x20, 0x01 );	break;/* ボーレートが正しくない					*/
		case HMI_TOOLERR_0314:	dwRet = mMakeFinishCode( 0x20, 0x02 );	break;/* HASが正しくない						*/
		case HMI_TOOLERR_0315:	dwRet = mMakeFinishCode( 0x20, 0x03 );	break;/* MPI/Profibusエラー						*/
		case HMI_TOOLERR_031A:	dwRet = mMakeFinishCode( 0x20, 0x04 );	break;/* MPI/Profibusに接続されていない			*/
		case HMI_TOOLERR_031B:	dwRet = mMakeFinishCode( 0x20, 0x05 );	break;/* MPI/Profibusエラー						*/
		case HMI_TOOLERR_031E:	dwRet = mMakeFinishCode( 0x20, 0x06 );	break;/* profileが見つからない					*/
		case HMI_TOOLERR_03FF:	dwRet = mMakeFinishCode( 0x20, 0x07 );	break;/* 検索中busprofileの最後である			*/

		/* S7-CPUのエラーコード */
		case HMI_CPUERR_8001:	dwRet = mMakeFinishCode( 0x22, 0x01 );	break;/* このモード中で許されない操作である		*/
		case HMI_CPUERR_8100:	dwRet = mMakeFinishCode( 0x22, 0x02 );	break;/* remote stationのための作業が不明である	*/
		case HMI_CPUERR_8101:	dwRet = mMakeFinishCode( 0x22, 0x03 );	break;/* CPUハードウェアエラー					*/
		case HMI_CPUERR_8103:	dwRet = mMakeFinishCode( 0x22, 0x04 );	break;/* 許されていないオブジェクトにアクセスした	*/
		case HMI_CPUERR_8104:	dwRet = mMakeFinishCode( 0x22, 0x05 );	break;/* 前後の関係がサポートされていない		*/
		case HMI_CPUERR_8106:	dwRet = mMakeFinishCode( 0x22, 0x06 );	break;/* データタイプがサポートされていない		*/
		case HMI_CPUERR_8107:	dwRet = mMakeFinishCode( 0x22, 0x07 );	break;/* データタイプが無効である				*/
		case HMI_CPUERR_810A:	dwRet = mMakeFinishCode( 0x22, 0x08 );	break;/* オブジェクトが存在しない				*/
		case HMI_CPUERR_8301:	dwRet = mMakeFinishCode( 0x23, 0x01 );	break;/* CPU中にこれ以上有効なメモリがない		*/
		case HMI_CPUERR_8404:	dwRet = mMakeFinishCode( 0x23, 0x02 );	break;/* 重大エラー								*/
		case HMI_CPUERR_8702:	dwRet = mMakeFinishCode( 0x23, 0x03 );	break;/* オブジェクトアクセスが拒否された		*/
		case HMI_CPUERR_D201:	dwRet = mMakeFinishCode( 0x23, 0x04 );	break;/* block nameによるSyntax error			*/
		case HMI_CPUERR_D202:	dwRet = mMakeFinishCode( 0x23, 0x05 );	break;/* function parameterによるSyntax error	*/
		case HMI_CPUERR_D203:	dwRet = mMakeFinishCode( 0x23, 0x06 );	break;/* block typeによるSyntax error			*/
		case HMI_CPUERR_D204:	dwRet = mMakeFinishCode( 0x23, 0x07 );	break;/* 有効なデータブロックに接続できない		*/
		case HMI_CPUERR_D209:	dwRet = mMakeFinishCode( 0x23, 0x08 );	break;/* ブロックが存在しない					*/
		case HMI_CPUERR_D20E:	dwRet = mMakeFinishCode( 0x23, 0x09 );	break;/* さらに先のブロックが無効である			*/
		case HMI_CPUERR_D210:	dwRet = mMakeFinishCode( 0x23, 0x0A );	break;/* ブロック番号が無効である				*/
		case HMI_CPUERR_D241:	dwRet = mMakeFinishCode( 0x23, 0x0B );	break;/* 保護レベルが小さすぎる					*/
		case HMI_CPUERR_D406:	dwRet = mMakeFinishCode( 0x23, 0x0C );	break;/* 情報が存在しない						*/
		case HMI_CPUERR_DC01:	dwRet = mMakeFinishCode( 0x23, 0x0D );	break;/* Time & Dataのフォーマットが正しくない	*/

		default:				dwRet = mMakeFinishCode( MRES_CTRL_ERR, SRES_COM_CTRL_ERR );	break;/* 通信コントローラ異常(0x0301) */
	}

	/* 終了コード生成	*/
	return	dwRet;
}

/*************************************************************
 *	HMIレスポンスフレームをチェックする。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : -1(コマンド内容が不正)
 *				  : -2(アボートが必要)
 *------------------------------------------------------------
 *	補足説明：不正なフレームの場合、FINSのエラーレスポンスを返す。
 **************************************************************/
long HMI_CheckResponse(
	pMultiMsg pSendMsg,			/* Cモードコマンド			*/
	pMultiMsg pRecvMsg 			/* Cモードレスポンス		*/
	)
{
	tHMIHead	tSendHead;		/* 送信ヘッダ						*/
	tHMIHead	tRecvHead;		/* 受信ヘッダ						*/
	DWORD		dwSendIndex;	/* 送信Frameカレントインデックス	*/
	DWORD		dwRecvIndex;	/* 受信Frameカレントインデックス	*/
	DWORD		dwRecvLen;		/* 受信バイト数						*/
	BYTE		calc;			/* 格納データからBCC算出			*/
	BYTE		bcc;			/* BCC値							*/


	/* 受信Frameカレントインデックス取得 */
	dwRecvIndex = pRecvMsg->frameIndex;
	/* 送信Frameカレントインデックス取得 */
	dwSendIndex = pSendMsg->frameIndex;

	/* ヘッダ部確認 */
	memcpy( &tSendHead, &pSendMsg->frame[dwSendIndex][0], sizeof(tHMIHead) );
	memcpy( &tRecvHead, &pRecvMsg->frame[dwRecvIndex][0], sizeof(tHMIHead) );

	/* 送信Msgに対するレスポンスであるかCheck */
	if( tSendHead.protocolId != tRecvHead.protocolId ){
		return( -1L );
	}
	/* 受信バイト数の取得 */
	dwRecvLen = pRecvMsg->frameLen[dwRecvIndex];

	/* BCC確認 */
	calc = HMI_calc_bcc( pRecvMsg->frame[dwRecvIndex], dwRecvLen-1 );
	bcc = (BYTE)pRecvMsg->frame[dwRecvIndex][dwRecvLen-1];
	if(calc != bcc ){
		return( -2L );
	}

	return( 0L );
}

/*************************************************************
 *	FINSコマンドフレームからHMIコマンドフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD HMI_FINStoSerial( void )
{
	pFinsMsg			pComFins;		/* FINS command Massege		*/
	pMultiMsg			pSendMsg;		/* HMI Send Massage			*/
	DWORD				dwRet;
	tFinsPduCommandCode	code;			/* コマンドコード			*/


	/* 初期設定 */
	pComFins	= &(sd.finsCommand);		/* CProcからのFINS受信データ	*/
	pSendMsg	= &(sd.serialCommand);	/* RUTへ送信するシリアルデータ	*/
	/* コマンドコードを取得 */
	memcpy( &code, pComFins->data, sizeof(tFinsPduCommandCode) );


	/* 通信エラー中に要求がきた場合 */
	if( g_HMICntRetryInfo.bErrFlg == TRUE ){
		/* 通信エラー中に、接続確認コマンド以外を要求された場合、	*/
		/* 一旦その要求を退避させ、FINS0501コマンドにすり代える		*/
		HMI_BackupFinsMsg( &code, pComFins );
	}


	/* 要求を分析 (1~2byte目) */
	switch( mMakeCommandCode(code.MRC, code.SRC) ){
		/* 変数エリアの読出 */
		case FINS0101:
			dwRet = HMI_FINStoSerial0101( pComFins, pSendMsg );
			break;

		/* 変数エリアの書込み */
		case FINS0102:
			dwRet = HMI_FINStoSerial0102( pComFins, pSendMsg );
			break;

		/* 強制Set/Reset */
		case FINS2301:
			dwRet = HMI_FINStoSerial2301( pComFins, pSendMsg );
			break;

		/* 接続確認コマンド */
		case FINS0501:
			dwRet = HMI_FINStoSerial0501( pComFins, pSendMsg );
			break;

		/* 未定義コマンド */
		default:
			dwRet = mMakeFinishCode( MRES_NO_DEF_ERR, SRES_NO_DEF_COM );
			break;
	}


	return( dwRet );
}

/*************************************************************
 *	HMIレスポンスフレームからFINSレスポンスフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 FINS0102のデータ書込を送信する場合：-1
 *			 異常 : 上記以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD HMI_SerialtoFINS( void )
{
	pFinsMsg	pComFins;		/* Fins	command	massege					*/
	pFinsMsg	pResFins;		/* Fins response massege				*/
	pMultiMsg	pRecvMsg;		/* HMI receive massage					*/
	DWORD		dwRet;			/* 戻り値								*/
	tFinsPduCommandCode	tCmd;


	/* 初期設定	*/
	pComFins = &(sd.finsCommand);		/* CProcからのFINS受信データ	*/
	pResFins = &(sd.finsResponse);		/* CProcへ返すFINSデータ		*/
	pRecvMsg = &(sd.serialResponse);		/* RUTからのシリアル受信データ	*/
	/* 先頭24Byteを取得 */
	memcpy( &tCmd, pComFins->data, sizeof(tFinsPduCommandCode) );


	/* CProcからの退避データがある場合 */
	if( g_HMICntRetryInfo.finsMsg.bFlg == TRUE ){
		/* FINS0501のレスポンスデータをCheckする */
		tCmd.MRC = (BYTE)(FINS0501 >> 8);	tCmd.SRC = (BYTE)FINS0501;
	}

	/* レスポンスフレームの生成処理(HMI→FINS) */
	/* 要求を分析 */
	switch( mMakeCommandCode(tCmd.MRC, tCmd.SRC) ){
		/* 変数エリアの読出 */
		case FINS0101:
			dwRet = HMI_SerialtoFINS0101( pComFins, pResFins, pRecvMsg );
			break;

		/* 変数エリアの書込み */
		case FINS0102:
			dwRet = HMI_SerialtoFINS0102( pComFins, pResFins, pRecvMsg );
			break;

		/* 強制セット・リセット */
		case FINS2301:
			dwRet = HMI_SerialtoFINS2301( pComFins, pResFins, pRecvMsg );
			break;

		/* 接続確認コマンド */
		case FINS0501:
			dwRet = HMI_SerialtoFINS0501( pComFins, pResFins, pRecvMsg );
			break;

		/* 0401 未定義コマンド */
		default:
			dwRet = mMakeFinishCode(MRES_NO_DEF_ERR, SRES_NO_DEF_COM);
			break;
	}


#ifdef MVEN_MSG_DUMP
	{
		int	iLoop;
		DBGPRN(("FINSSendData(%d):",pResFins->dataSize));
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
 *		：FINS command → HMI command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD HMI_FINStoSerial0101(
	pFinsMsg	pComFins,		/* FINSコマンド			*/
	pMultiMsg	pSendMsg		/* HMIコマンド			*/
	)
{
	BYTE	*pData;								/* HMIコマンドバッファのポインタ	*/
	BYTE	bBCC;								/* BCC値							*/
	BYTE	bFinsCode;							/* FINSコマンドの変数種別			*/
	BYTE	bFCode;								/* ファンクションコード				*/
	DWORD	dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ				*/
	WORD	wStartNo;							/* 開始番号							*/
	WORD	wReadNum;							/* 読み出し数						*/
	WORD	wBlockNo;							/* ブロック番号格納用				*/
	int		i;									/* ループ回数カウント用				*/
	int		iSkip;								/* コマンド内にDLEと同値がある数	*/
	HMI_DeviceType		devType;				/* HMIデバイスタイプ				*/
	tHMI_FinsPduReadCmd	command;				/* 読出コマンドバッファ				*/


	DBGP(("Line:%d FINS0101 called.\n",__LINE__));

	/* コマンド長の確認 */
	if( dwDataSize < FINS_CMDLEN0101 ){	/* 10バイト未満 		*/
		DBGP(("Line:%d Err:0x1002\n",__LINE__));
		return (mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS));	/* 0x1002	*/
	}
	if( dwDataSize > FINS_CMDLEN0101 ){	/* 10バイト越える 	*/
		DBGP(("Line:%d Err:0x1001\n",__LINE__));
		return (mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER));	/* 0x1001	*/
	}

	/* FINSコマンドのデータ取り出し */
	memcpy( &command, pComFins->data, sizeof(tHMI_FinsPduReadCmd) );

	/* FINSの変数種別を格納 */
	bFinsCode = command.type;
	/* ブロック番号取得 */
	wBlockNo = (WORD)GETCHANNEL( command.blockId );
	/* 読出開始アドレス取得 */
	wStartNo = (WORD)GETCHANNEL( command.offset );
	/* 読出要素数取得 */
	wReadNum = (WORD)GETCHANNEL( command.factor );


	/* FINSの変数種別からデバイスタイプを特定する */
	devType = HMI_DeviceCheck( bFinsCode );
	/* FINS種別エラーの場合 */
	if( devType == HMI_DEVICE_UNKNOWN ){
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND) );					/* 0x1101	*/
	}

	/* デバイスタイプで処理分け */
	switch( devType ){
		case HMI_DEVICE_BYTE:	/* バイトデバイス */
		case HMI_DEVICE_WORD:	/* ワードデバイス */
			/* 読出し最大数が期待範囲外だった場合 */
			if( wReadNum > HMI_READ_NUM_MAX ){
				/* アドレス範囲オーバー */
				return( mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR) );	/* 0x1104	*/
			}
			/* 読出し数がゼロの場合 */
			if( wReadNum == 0 ){
				/* パラメ-タ異常 種別なし */
				return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND) );			/* 0x1101	*/
			}
			break;

		case HMI_DEVICE_BIT:	/* ビットデバイス */
		default:
			/* BITデバイスは0101では対応外のためエラーとする */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND) );				/* 0x1101	*/
			break;
	}

	/* FINSコマンド→HMIコマンドフレームを作成 */
	pData = pSendMsg->msg;

	/* HMIプロトコルIDを格納(0x21) */
	*pData++ = HMI_PROTOCOL_ID_CMD;

	/* 変数種別で処理分け */
	switch( bFinsCode ){
		case HMI_CSMODE_IW:
		case HMI_CVMODE_IW:
			bFCode = HMI_FUNC_0101_I;
			break;

		case HMI_CSMODE_QW:
			bFCode = HMI_FUNC_0101_Q;
			break;

		case HMI_CSMODE_M_WORD:
		case HMI_CVMODE_M_WORD:
			bFCode = HMI_FUNC_0101_M;
			break;

		case HMI_CSMODE_T:
			bFCode = HMI_FUNC_0101_T;
			break;

		case HMI_CSMODE_C:	/* HMI_CVMODE_Cと同値 */
			bFCode = HMI_FUNC_0101_C;
			break;

		case HMI_CSMODE_DB:	/* HMI_CVMODE_DBと同値 */
			bFCode = HMI_FUNC_0101_DB;
			break;

		default:
			/* 0x1101 パラメータ異常 */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND) );
			break;
	}
	/* ファンクションコードを格納(0x1A) */
	*pData++ = bFCode;

	/* return valueを格納(2Byte) */
	for( i=0; i<2; i++ ){
		*pData++ = 0x00;
	}

	/* Data Blockとそれ以外ではlength of PDUの値が異なる */
	/* Data Blockの場合 */
	if( (bFinsCode==HMI_CSMODE_DB) || (bFinsCode==HMI_CVMODE_DB) ){
		/* length of PDUを格納 */
		*pData++ = 0x00;
		*pData++ = 0x06;
	}
	/* Data Block以外 */
	else{
		/* length of PDUを格納 */
		*pData++ = 0x00;
		*pData++ = 0x04;
	}

	/* Number of Connectionを格納 */
	*pData++ = HMI_NUM_OF_CON_CMD;
	/* Count of Data Blockを格納 */
	*pData++ = HMI_COUNT_OF_DB_CMD;
	/* Number of Current Data Blockを格納 */
	*pData++ = HMI_NUM_OF_CUR_DB_CMD;
	/* ID2を格納 */
	*pData++ = HMI_ID2_CMD;

	/* Data Blockの場合 */
	if( (bFinsCode==HMI_CSMODE_DB) || (bFinsCode==HMI_CVMODE_DB) ){
		/* ブロック番号を格納 */
		*pData++ = (BYTE)(wBlockNo >> 8);		/* 上位BYTE		*/
		*pData++ = (BYTE)wBlockNo;				/* 下位BYTE		*/
	}

	/* チャネル番号(読込み開始アドレス)を格納 */
	*pData++ = (BYTE)(wStartNo >> 8);			/* 上位BYTE		*/
	*pData++ = (BYTE)wStartNo;					/* 下位BYTE		*/

	/* BYTEデバイス時 */
	if( devType == HMI_DEVICE_BYTE ){
		/* チャネル数は、要素数+1byte */
		wReadNum = wReadNum + 1;
	}
	/* WORDデバイス時 */
	else{
		/* チャネル数は、要素数の2倍 */
		wReadNum = wReadNum*2;
	}
	/* チャネル数を格納 */
	*pData++ = (BYTE)(wReadNum >> 8);		/* 上位BYTE		*/
	*pData++ = (BYTE)wReadNum;				/* 下位BYTE		*/


	/* DEL文字($10)と同じ値が含まれている場合、文字を重ねる($10$10) */
	if( (bFinsCode==HMI_CSMODE_DB) || (bFinsCode==HMI_CVMODE_DB) ){
		/* プロトコルIDからチャネル数までのコマンド内に含まれる$10コードを変換 */
		iSkip = HMI_convDLECmd( pSendMsg->msg, HMI_READ_DB_CMDLEN-3 );
	}
	else{
		/* プロトコルIDからチャネル数までのコマンド内に含まれる$10コードを変換 */
		iSkip = HMI_convDLECmd( pSendMsg->msg, HMI_READ_CMDLEN-3 );
	}

	/* DLEと同値が見つかった数分スキップする */
	pData += iSkip;

	/* DLEを格納 */
	*pData++ = HMI_DLE_CMD;
	/* ETXを格納 */
	*pData++ = HMI_ETX_CMD;

	/* BCCの算出と格納 */
	if( (bFinsCode==HMI_CSMODE_DB) || (bFinsCode==HMI_CVMODE_DB) ){
		/* メッセージ長の格納	*/
		pSendMsg->msgLen = HMI_READ_DB_CMDLEN + iSkip;
	}
	else{
		/* メッセージ長の格納	*/
		pSendMsg->msgLen = HMI_READ_CMDLEN + iSkip;
	}
	/* BCC算出 */
	bBCC = HMI_calc_bcc( pSendMsg->msg, pSendMsg->msgLen-1 );	/* BCCのコマンド長を差し引く */
	/* BCC格納 */
	*pData++ = bBCC;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );


	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/*************************************************************
 *	0102：変数エリアの書込み
 *		：FINS command → HMI command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD HMI_FINStoSerial0102(
	pFinsMsg	pComFins,		/* FINSコマンド		*/
	pMultiMsg	pSendMsg		/* HMIコマンド		*/
	)
{
	DWORD	dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ長				*/
	WORD	wStartNo;							/* 開始番号							*/
	WORD	wWriteNum;							/* 書き込み数						*/
	WORD	wWriteNumTmp;						/* 書き込みデータ数(調整用)			*/
	WORD	wBlockNo;							/* ブロック番号格納用				*/
	BYTE	*pData;								/* HMIコマンドバッファのポインタ	*/
	BYTE	bFCode;								/* ファンクションコード				*/
	BYTE	bFinsCode;							/* FINSコマンドの変数種別			*/
	BYTE	bBCC;								/* BCC値							*/
	int		i;									/* ループ回数カウント用				*/
	int		nWriteDataLen;						/* 書込データ長						*/
	int		iSkip;								/* コマンド内にDLEと同値がある数	*/
	HMI_DeviceType			devType;			/* HMIデバイスタイプ				*/
	tHMI_FinsPduWriteCmd	command;			/* 書き込みコマンドバッファ			*/


#ifdef __OPLOG__
	DBGP(("Line:%d FINS0102 called.\n",__LINE__);
#endif


	/* コマンド長の確認 */
	if( dwDataSize < FINS_CMDLEN0102 ){	/* 10バイト未満 		*/
#ifdef __ERRDEBUG__
		DBGP(("Line:%d Command Size Err:0x1002\n",__LINE__);
#endif
		return( mMakeFinishCode(MRES_FORM_ERR,SRES_COM_LEN_LESS) );		/* 0x1002	*/
	}


	/* FINSコマンドのデータ取り出し */
	memcpy( &command, pComFins->data, sizeof(tHMI_FinsPduWriteCmd) );
	/* FINSの変数種別を格納 */
	bFinsCode = command.header.type;
	/* ブロック番号取得 */
	wBlockNo = (WORD)GETCHANNEL( command.header.blockId );
	/* 書込開始アドレス取得 */
	wStartNo = (WORD)GETCHANNEL( command.header.offset );
	/* 書込要素数取得 */
	wWriteNum = (WORD)GETCHANNEL( command.header.factor );


	/* 書込要素数がゼロの場合 */
	if( wWriteNum == 0 ){
		DBGP(("Line:%d Write Data Num Err:0x1101\n",__LINE__));
		return( mMakeFinishCode(MRES_PARA_ERR,SRES_NO_KIND) );			/* 0x1101	*/
	}

	/* 書込要素と書込データサイズが一致しているか確認 */
	if( (wWriteNum*2) != (dwDataSize-FINS_CMDLEN0102) ){
		DBGP(("Line:%d Write Data No Match Err:0x1003\n",__LINE__));
		return( mMakeFinishCode(MRES_FORM_ERR,SRES_CNT_NO_MATCH) );		/* 0x1003	*/
	}

	/* FINSの変数種別からデバイスタイプを特定する */
	devType = HMI_DeviceCheck( bFinsCode );
	/* FINS種別エラーの場合 */
	if( devType == HMI_DEVICE_UNKNOWN ){
		DBGP(("Line:%d Device Kind Err:0x1003\n",__LINE__));
		return( mMakeFinishCode(MRES_PARA_ERR,SRES_NO_KIND) );			/* 0x1101	*/
	}

	/* デバイスタイプで処理分け */
	switch( devType ){
		case HMI_DEVICE_BYTE:
		case HMI_DEVICE_WORD:
			/* 書込最大数が期待範囲外だった場合 */
			if( wWriteNum > HMI_WRITE_NUM_MAX ){
				/* アドレス範囲オーバー */
				return( mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR) );	/* 0x1104	*/
			}
			break;
		case HMI_DEVICE_BIT:
		default:
			/* BITデバイスは0102では対応外のためエラーとする */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND) );				/* 0x1101	*/
			break;
	}


	/* WORDデバイス(Timer,Counter)の場合 */
	if( (bFinsCode==HMI_CSMODE_T) || (bFinsCode==HMI_CSMODE_C) ){
			/* 書き込む値に文字部分(A~F)が含まれているか確認 */
		if( HMI_IsProhibitionData(command.data,wWriteNum*2) == TRUE ){
			DBGP(("Line:%d Err:Prohibition Data.\n",__LINE__));
			/* 0x230Eを返す */
			return( HMI_BCDERR_230E );
		}
	}

	/* FINSコマンド→HMIコマンドフレームを作成 */
	pData = pSendMsg->msg;

	/* HMIプロトコルIDを格納(0x21) */
	*pData++ = HMI_PROTOCOL_ID_CMD;

	/* 変数種別で処理分け */
	switch( bFinsCode ){
		case HMI_CSMODE_M_WORD:
		case HMI_CVMODE_M_WORD:
			bFCode = HMI_FUNC_0102_M;
			break;

		case HMI_CSMODE_T:
			bFCode = HMI_FUNC_0102_T;
			break;

		case HMI_CSMODE_C:	/* HMI_CVMODE_Cと同値 */
			bFCode = HMI_FUNC_0102_C;
			break;

		case HMI_CSMODE_DB:	/* HMI_CVMODE_DBと同値 */
			bFCode = HMI_FUNC_0102_DB;
			break;

		default:
			/* 0x1101 パラメータ異常 */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND) );
			break;
	}

	/* ファンクションコードを格納 */
	*pData++ = bFCode;

	/* return valueを格納(2Byte) */
	for( i=0; i<2; i++ ){
		*pData++ = 0x00;
	}

	/* Data Blockとそれ以外ではlength of PDUの値が異なる */
	/* Data Blockの場合 */
	if( (bFinsCode==HMI_CSMODE_DB) || (bFinsCode==HMI_CVMODE_DB) ){
		/* length of PDUを格納 */
		*pData++ = 0x00;
		*pData++ = wWriteNum*2 + 6;		/* 書込要素数×2+6 */
	}
	/* Data Block以外 */
	else{
		/* length of PDUを格納 */
		*pData++ = 0x00;
		*pData++ = wWriteNum*2 + 4;		/* 書込要素数×2+4 */
	}

	/* Number of Connectionを格納 */
	*pData++ = HMI_NUM_OF_CON_CMD;
	/* Count of Data Blockを格納 */
	*pData++ = HMI_COUNT_OF_DB_CMD;
	/* Number of Current Data Blockを格納 */
	*pData++ = HMI_NUM_OF_CUR_DB_CMD;
	/* ID2を格納 */
	*pData++ = HMI_ID2_CMD;

	/* Data Blockの場合 */
	if( (bFinsCode==HMI_CSMODE_DB) || (bFinsCode==HMI_CVMODE_DB) ){
		/* ブロック番号を格納 */
		*pData++ = (BYTE)(wBlockNo >> 8);	/* 上位BYTE		*/
		*pData++ = (BYTE)wBlockNo;			/* 下位BYTE		*/
	}

	/* チャネル番号(書込み開始アドレス)を格納 */
	*pData++ = (BYTE)(wStartNo >> 8);		/* 上位BYTE		*/
	*pData++ = (BYTE)wStartNo;				/* 下位BYTE		*/

		/* 書込データ長取得 (要素数×2byte) */
		nWriteDataLen = wWriteNum*2;
		/* チャネル数は、要素数の2倍 */
		wWriteNumTmp = wWriteNum*2;
		/* チャネル数を格納 */
		*pData++ = (BYTE)(wWriteNumTmp >> 8);	/* 上位BYTE	*/
		*pData++ = (BYTE)wWriteNumTmp;			/* 下位BYTE	*/

		/* 書込データを格納 */
		for( i=0; i<wWriteNum; i++ ){
			*pData++ = command.data[(i*2)];
			*pData++ = command.data[(i*2)+1];
		}


	/* DEL文字($10)と同じ値が含まれている場合、文字を重ねる($10$10) */
	if( (bFinsCode==HMI_CSMODE_DB) || (bFinsCode==HMI_CVMODE_DB) ){
		/* プロトコルIDから書込データまでのコマンド内に含まれる$10コードを変換 */
		iSkip = HMI_convDLECmd( pSendMsg->msg, HMI_WRITE_DB_CMDLEN+nWriteDataLen-3 );
	}
	else{
		/* プロトコルIDから書込データまでのコマンド内に含まれる$10コードを変換 */
		iSkip = HMI_convDLECmd( pSendMsg->msg, HMI_WRITE_CMDLEN+nWriteDataLen-3 );
	}

	/* DLEと同値が見つかった数分スキップする */
	pData += iSkip;

	/* DLEを格納 */
	*pData++ = HMI_DLE_CMD;
	/* ETXを格納 */
	*pData++ = HMI_ETX_CMD;

	/* BCCの算出と格納 */
	if( (bFinsCode==HMI_CSMODE_DB) || (bFinsCode==HMI_CVMODE_DB) ){
		/* メッセージ長の格納 */
		pSendMsg->msgLen = HMI_WRITE_DB_CMDLEN + nWriteDataLen + iSkip;
	}
	else{
		/* メッセージ長の格納 */
		pSendMsg->msgLen = HMI_WRITE_CMDLEN + nWriteDataLen + iSkip;
	}
	/* BCC算出 */
	bBCC = HMI_calc_bcc( pSendMsg->msg, pSendMsg->msgLen-1 );
	/* BCC格納 */
	*pData++ = bBCC;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData(pSendMsg);


	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/*************************************************************
 *	2301：強制セット・リセット
 *		：FINS command → HMI command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD HMI_FINStoSerial2301(
	pFinsMsg	pComFins,		/* FINSコマンド		*/
	pMultiMsg	pSendMsg		/* HMIコマンド		*/
	)
{
	BYTE	*pData;								/* HMIコマンドバッファのポインタ		*/
	BYTE	bFinsCode;							/* FINSコマンドの変数種別				*/
	BYTE	bBCC;								/* BCC値								*/
	BYTE	bBitPos;							/* 強制書込ビット位置					*/
	DWORD	dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ					*/
	WORD	wStartNo;							/* 開始番号								*/
	WORD	wSetReset;							/* Set/Rest状態							*/
	int		i;									/* ループ回数							*/
	int		iSkip;								/* コマンド内にDLEと同値がある数		*/
	HMI_DeviceType			devType;			/* HMIデバイスタイプ					*/
	tHMI_FinsPduSetResetCmd	command;			/* 強制Set/Restコマンドバッファ			*/

	DBGP(("Line:%d FINS2301 called.\n",__LINE__));

	/* コマンド長の確認 */
	if( dwDataSize > FINS_CMDLEN2301 ){									/* 12byte越える */
		DBGP(("Line:%d Err:0x1001\n",__LINE__));
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER) );	/* 0x1001		*/
	}
	if( dwDataSize < FINS_CMDLEN2301 ){									/* 12byte未満 	*/
		DBGP(("Line:%d Err:0x1002\n",__LINE__));
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS) );	/* 0x1002		*/
	}

	/* FINSコマンドのデータ取り出し */
	memcpy( &command, pComFins->data, sizeof(tHMI_FinsPduSetResetCmd) );

	/* 要素数の確認 */
	if( GETCHANNEL(command.factor) != HMI_BIT_NUM_MAX ){
		/* 要素数が1でない場合、パラメータ異常とする */
		return (mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));	/* 0x1101	*/
	}

	/* 指定状態(Set/Rest)の格納 */
	wSetReset = (WORD)GETCHANNEL( command.setReset );
	/* FINSの変数種別を格納 */
	bFinsCode = command.type;
	/* 強制書込ビット位置の取得 */
	bBitPos = command.relay;
	/* 強制書込アドレス取得 */
	wStartNo = (WORD)GETCHANNEL( command.offset );


	/* 変数種別の確認	*/
	devType = HMI_DeviceCheck( bFinsCode );
	/* FINS種別エラーの場合 */
	if( devType == HMI_DEVICE_UNKNOWN ){
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND) );			/* 0x1101	*/
	}

	/* デバイスタイプで処理分け */
	switch( devType ){
		case HMI_DEVICE_BIT:	/* ビットデバイス */
			/* ビットデバイス以外はエラー */
			break;
		default:
			DBGP(("Line:%d DEVICE ERR\n",__LINE__));
			/* 0x2301ではBITデバイスのみ対応するため、WORD/BYTEデバイスはエラーとする */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND) );		/* 0x1101	*/
			break;
	}
	/* %M(bit)以外が指定された場合はエラー */
	if( bFinsCode != HMI_CSMODE_M_BIT ){
		DBGP(("Line:%d FUNCTIONCODE ERR\n",__LINE__));
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND) );		/* 0x1101	*/
	}

	/* FINSコマンド→HMIコマンドフレームを作成 */
	pData = pSendMsg->msg;

	/* HMIプロトコルIDを格納(0x21) */
	*pData++ = HMI_PROTOCOL_ID_CMD;

	/* 指定状態(Set/Rest)で処理分け */
	switch( wSetReset ){
		case HMI_RESET_CMD:
			/* ファンクションコードを格納(0x05) */
			*pData++ = HMI_FUNC_2301_R;
			break;
		case HMI_SET_CMD:
			/* ファンクションコードを格納(0x06) */
			*pData++ = HMI_FUNC_2301_S;
			break;
		default:
			DBGP(("Line:%d PRAM ERR\n",__LINE__));
			return (mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));		/* 0x110C	*/
			break;
	}

	/* return valueを格納(2Byte) */
	for( i=0; i<2; i++ ){
		*pData++ = 0x00;
	}
	/* length of PDUを格納 */
	*pData++ = 0x00;
	*pData++ = 0x03;

	/* Number of Connectionを格納(0x01) */
	*pData++ = HMI_NUM_OF_CON_CMD;
	/* Count of Data Blockを格納(0x01) */
	*pData++ = HMI_COUNT_OF_DB_CMD;
	/* Number of Current Data Blockを格納(0x00) */
	*pData++ = HMI_NUM_OF_CUR_DB_CMD;
	/* ID2を格納(0x00) */
	*pData++ = HMI_ID2_CMD;

	/* チャネル番号を格納 */
	*pData++ = (BYTE)(wStartNo >> 8);			/* 上位BYTE		*/
	*pData++ = (BYTE)wStartNo;					/* 下位BYTE		*/
	/* 強制書込ビット位置を格納 */
	*pData++ = bBitPos;


	/* DEL文字($10)と同じ値が含まれている場合、文字を重ねる($10$10) */
	/* プロトコルIDから強制書込ビット位置までのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( pSendMsg->msg, HMI_SETRESET_CMDLEN-3 );

	/* DLEと同値が見つかった数分スキップする */
	pData += iSkip;

	/* DLEを格納 */
	*pData++ = HMI_DLE_CMD;
	/* ETXを格納 */
	*pData++ = HMI_ETX_CMD;

	/* メッセージ長の格納 */
	pSendMsg->msgLen = HMI_SETRESET_CMDLEN + iSkip;

	/* BCC算出 */
	bBCC = HMI_calc_bcc( pSendMsg->msg, pSendMsg->msgLen-1 );	/* BCCのコマンド長を差し引く */
	/* BCC格納 */
	*pData++ = bBCC;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );

	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/*************************************************************
 *	0501：接続確認コマンド×4
 *		：FINS command → HMI command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：4つのコマンドをフレームにセットする
 **************************************************************/
DWORD HMI_FINStoSerial0501(
	pFinsMsg	pComFins,		/* FINSコマンド		*/
	pMultiMsg	pSendMsg		/* HMIコマンド		*/
	)
{
	DWORD	dwRet;

	DBGP(("Line:%d FINS0501 called.\n",__LINE__));

	/* 接続確認コマンド1をフレームにセット */
	dwRet = HMI_SetConnectCmd1( pSendMsg );
	/* 接続確認コマンド2をフレームにセット */
	dwRet = HMI_SetConnectCmd2( pSendMsg );
	/* 接続確認コマンド3をフレームにセット */
	dwRet = HMI_SetConnectCmd3( pSendMsg );
	/* 接続確認コマンド4をフレームにセット */
	dwRet = HMI_SetConnectCmd4( pSendMsg );


	return( dwRet );
}

/*************************************************************
 *	0501：接続確認コマンド1をフレームにセットする
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD HMI_SetConnectCmd1(
	pMultiMsg	pSendMsg		/* HMIコマンド		*/
)
{
	BYTE		*pData;		/* HMIコマンドバッファのポインタ	*/
	BYTE		bBCC;		/* BCC値							*/
	int			i;			/* ループ回数						*/
	int			iSkip;		/* コマンド内にDLEと同値がある数	*/
	const int	CMDLEN=10;	/* DLE探査コマンド長				*/


	/* 接続確認コマンドフレームを作成 */
	pData = pSendMsg->msg;

	/* HMIプロトコルIDを格納(0x21) */
	*pData++ = HMI_PROTOCOL_ID_CMD;
	/* ファンクションコードを格納(0x81) */
	*pData++ = HMI_FUNC_CONNECT1;
	/* return valueを格納(2Byte) */
	for( i=0; i<2; i++ ){
		*pData++ = 0x00;
	}
	/* length of PDUを格納 */
	for( i=0; i<2; i++ ){
		*pData++ = 0x00;
	}
	/* Number of Connectionを格納(0x00) */
	*pData++ = 0x00;
	/* Count of Data Blockを格納(0x01) */
	*pData++ = HMI_COUNT_OF_DB_CMD;
	/* Number of Current Data Blockを格納(0x00) */
	*pData++ = HMI_NUM_OF_CUR_DB_CMD;
	/* ID2を格納(0x00) */
	*pData++ = HMI_ID2_CMD;

	/* プロトコルIDからID2までのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( pSendMsg->msg, CMDLEN );
	DBGP(("Line:%d HMI_SetConnectCmd1 0x10 skip count: %d\n",__LINE__,iSkip));

	/* DLEと同値が見つかった数分スキップする */
	pData += iSkip;

	/* DLEを格納 */
	*pData++ = HMI_DLE_CMD;
	/* ETXを格納 */
	*pData++ = HMI_ETX_CMD;

	/* BCCの算出と格納 コマンド長=12byte(DLE重複しない場合) */
	bBCC = HMI_calc_bcc( pSendMsg->msg, HMI_CONNECT1_CMDLEN - sizeof(BYTE) + iSkip );
	*pData++ = bBCC;

	/* メッセージ長の格納 */
	pSendMsg->msgLen = HMI_CONNECT1_CMDLEN + iSkip;
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );

	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/*************************************************************
 *	0501：接続確認コマンド2をフレームにセットする
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD HMI_SetConnectCmd2(
	pMultiMsg	pSendMsg		/* HMIコマンド		*/
)
{
	BYTE			*pData;		/* HMIコマンドバッファのポインタ	*/
	BYTE			bBCC;		/* BCC値							*/
	int				i;			/* ループ回数						*/
	int				iSkip;		/* コマンド内にDLEと同値がある数	*/
	const int		CMDLEN=11;	/* DLE探査コマンド長				*/


	/* 接続確認コマンドフレームを作成 */
	pData = pSendMsg->msg;

	/* HMIプロトコルIDを格納(0x21) */
	*pData++ = HMI_PROTOCOL_ID_CMD;
	/* ファンクションコードを格納(0x83) */
	*pData++ = HMI_FUNC_CONNECT2;
	/* return valueを格納(2Byte) */
	for( i=0; i<2; i++ ){
		*pData++ = 0x00;
	}
	/* length of PDUを格納 */
	*pData++ = 0x00;
	*pData++ = 0x01;
	/* Number of Connectionを格納(0x00) */
	*pData++ = 0x00;
	/* Count of Data Blockを格納(0x01) */
	*pData++ = HMI_COUNT_OF_DB_CMD;
	/* Number of Current Data Blockを格納(0x00) */
	*pData++ = HMI_NUM_OF_CUR_DB_CMD;
	/* ID2を格納(0x00) */
	*pData++ = HMI_ID2_CMD;

	/* 通信速度を格納(INIファイルからの読込値) */
	switch( HMI_GetMySpeed() ){
		case HMI_9600BPS:	*pData++ = 0x02;	break;
		case HMI_19200BPS:	*pData++ = 0x03;	break;
		case HMI_38400BPS:	*pData++ = 0x04;	break;
		case HMI_57600BPS:	*pData++ = 0x85;	break;
		case HMI_115200BPS:	*pData++ = 0x87;	break;
		default:			*pData++ = 0x02;	break;
	}

	/* プロトコルIDから通信速度までのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( pSendMsg->msg, CMDLEN );
	DBGP(("Line:%d HMI_SetConnectCmd2 0x10 skip count: %d\n",__LINE__,iSkip));

	/* DLEと同値が見つかった数分スキップする */
	pData += iSkip;

	/* DLEを格納 */
	*pData++ = HMI_DLE_CMD;
	/* ETXを格納 */
	*pData++ = HMI_ETX_CMD;

	/* BCCの算出と格納 コマンド長=13byte(DLE重複しない場合) */
	bBCC = HMI_calc_bcc( pSendMsg->msg, HMI_CONNECT2_CMDLEN - sizeof(BYTE) + iSkip );
	*pData++ = bBCC;

	/* メッセージ長の格納 */
	pSendMsg->msgLen = HMI_CONNECT2_CMDLEN + iSkip;
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );

	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/*************************************************************
 *	0501：接続確認コマンド3をフレームにセットする
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD HMI_SetConnectCmd3(
	pMultiMsg	pSendMsg		/* HMIコマンド		*/
)
{
	BYTE			*pData;		/* HMIコマンドバッファのポインタ	*/
	BYTE			bBCC;		/* BCC値							*/
	int				iSkip;		/* コマンド内にDLEと同値がある数	*/
	const int		CMDLEN=23;	/* DLE探査コマンド長				*/


	/* 接続確認コマンドフレームを作成 */
	pData = pSendMsg->msg;

	/* HMIプロトコルIDを格納(0x01) */
	*pData++ = HMI_CON3_PROTOCOL_ID_CMD;
	/* ファンクションコードを格納(0x03) */
	*pData++ = HMI_FUNC_CONNECT3;
	/* ステータスバイトを格納(0x02) */
	*pData++ = 0x02;
	/* Highest Addressを格納(0x17,0x00) */
	*pData++ = 0x17;
	*pData++ = 0x00;
	/* Word1を格納(0x9F,0x01) */
	*pData++ = 0x9F;
	*pData++ = 0x01;
	/* Word2を格納(0x3C,0x00) */
	*pData++ = 0x3C;
	*pData++ = 0x00;
	/* Word3を格納(0x90,0x01) */
	*pData++ = 0x90;
	*pData++ = 0x01;
	/* Word4を格納(0x14,0x00) */
	*pData++ = 0x14;
	*pData++ = 0x00;
	/* Byte10を格納(0x00) */
	*pData++ = 0x00;
	/* Byte11を格納(0x14) */
	*pData++ = 0x14;
	/* MPI Baud Rate=18700Baud を格納(0x02) */
	*pData++ = 0x02;

	/* PT MPI Addressを格納(INIファイルからの読込値) */
	*pData++ = HMI_GetPTMpiAddr();

	/* MAX MPI Addressを格納(INIファイルからの読込値) */
	switch( HMI_GetMaxMpiAddr() ){
		case HMI_MPIADDR_15:	*pData++ = 0x0F;	break;
		case HMI_MPIADDR_31:	*pData++ = 0x1F;	break;
		case HMI_MPIADDR_63:	*pData++ = 0x3F;	break;
		case HMI_MPIADDR_126:	*pData++ = 0x7E;	break;
		default:				*pData++ = 0x7E;	break;
	}

	*pData++ = 0x05;
	*pData++ = 0x01;
	*pData++ = 0x01;
	*pData++ = 0x03;
	*pData++ = 0x81;

	/* コマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( pSendMsg->msg, CMDLEN );
	DBGP(("Line:%d HMI_SetConnectCmd3 0x10 skip count: %d\n",__LINE__,iSkip));

	/* DLEと同値が見つかった数分スキップする */
	pData += iSkip;

	/* DLEを格納 */
	*pData++ = HMI_DLE_CMD;
	/* ETXを格納 */
	*pData++ = HMI_ETX_CMD;

	/* BCCの算出と格納 コマンド長=25byte(DLE重複しない場合) */
	/* BCCの算出範囲 = コマンド長 - BCC + DLE重複分 */
	bBCC = HMI_calc_bcc( pSendMsg->msg, HMI_CONNECT3_CMDLEN - sizeof(BYTE) + iSkip );
	*pData++ = bBCC;

	/* メッセージ長の格納 */
	pSendMsg->msgLen = HMI_CONNECT3_CMDLEN + iSkip;
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );

	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/*************************************************************
 *	0501：接続確認コマンド4をフレームにセットする
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD HMI_SetConnectCmd4(
	pMultiMsg	pSendMsg		/* HMIコマンド		*/
)
{
	BYTE			*pData;		/* HMIコマンドバッファのポインタ	*/
	BYTE			bBCC;		/* BCC値							*/
	int				i;			/* ループ回数						*/
	int				iSkip;		/* コマンド内にDLEと同値がある数	*/
	const int		CMDLEN=26;	/* DLE探査コマンド長				*/


	/* 接続確認コマンドフレームを作成 */
	pData = pSendMsg->msg;

	/* HMIプロトコルIDを格納(0x21) */
	*pData++ = HMI_PROTOCOL_ID_CMD;
	/* ファンクションコードを格納(0x80) */
	*pData++ = HMI_FUNC_CONNECT4;
	/* return valueを格納(2Byte) */
	for( i=0; i<2; i++ ){
		*pData++ = 0x00;
	}
	/* length of PDUを格納 */
	*pData++ = 0x00;
	*pData++ = 0x10;
#if 0
	/* Ackと混在しないように0x10はエスケープ文字ようのよう重ねる必要がある */
	*pData++ = 0x10;
#endif
	/* Number of Connectionを格納(0x00) */
	*pData++ = 0x00;
	/* Count of Data Blockを格納(0x01) */
	*pData++ = HMI_COUNT_OF_DB_CMD;
	/* Number of Current Data Blockを格納(0x00) */
	*pData++ = HMI_NUM_OF_CUR_DB_CMD;
	/* ID2を格納(0x00) */
	*pData++ = HMI_ID2_CMD;

	/* PLC MPI Addressを格納(INIファイルからの読込値) */
	*pData++ = HMI_GetPLCMpiAddr();
	/* セグメントIDを格納(0x00) */
	*pData++ = 0x00;
	/* CPU Slot Noを格納(INIファイルからの読込値) */
	*pData++ = HMI_GetCPUSlotNo();
	/* PLC Rack Noを格納(INIファイルからの読込値) */
	*pData++ = HMI_GetPLCRackNo();

	/* Fillを格納(0x00) */
	for( i=0; i<12; i++ ){
		*pData++ = 0x00;
	}

	/* プロトコルIDからFillまでのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( pSendMsg->msg, CMDLEN );
	DBGP(("Line:%d HMI_SetConnectCmd4 0x10 skip count: %d\n",__LINE__,iSkip));

	/* DLEと同値が見つかった数分スキップする */
	pData += iSkip;

	/* DLEを格納 */
	*pData++ = HMI_DLE_CMD;
	/* ETXを格納 */
	*pData++ = HMI_ETX_CMD;

	/* BCCの算出と格納 コマンド長=28byte(DLE重複しない場合) */
	/* BCCの算出範囲 = コマンド長 - BCC + DLE重複分 */
	bBCC = HMI_calc_bcc( pSendMsg->msg, HMI_CONNECT4_CMDLEN - sizeof(BYTE) + iSkip );
	*pData++ = bBCC;

	/* メッセージ長の格納 */
	pSendMsg->msgLen = HMI_CONNECT4_CMDLEN + iSkip;
	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( pSendMsg );

	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/*************************************************************
 *	0101：変数エリアの読出
 *		：HMI response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD HMI_SerialtoFINS0101(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* HMIレスポンス			*/
	)
{
	BYTE	*pResData;							/* 読み出しデータポインタ				*/
	BYTE	bFinsCode;							/* FINSコマンドの変数種別				*/
	int		nReadCnt;							/* 読出要素数							*/
	int		nIndex;								/* HMIレスポンスフレーム番号			*/
	int		i;									/* ループ回数カウント用					*/
	DWORD	dwRet;								/* FINS終了コード						*/
	tHMI_FinsPduReadCmd			command;		/* 変数エリアの読出コマンドバッファ		*/
	tMulti_FinsPduReadVarRes	response; 		/* 変数エリアの読出レスポンスバッファ	*/
	tHMI_ReadResCmd				recvData;		/* HMIレスポンスバッファ				*/
	HMI_DeviceType				devType;		/* HMIデバイスタイプ					*/


	/* CProcからのFINS受信データを取り出す FINS0101 */
	memcpy(&command, pComFins->data, sizeof(tHMI_FinsPduReadCmd) );

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	response.responseCode.command.MRC = command.code.MRC;
	response.responseCode.command.SRC = command.code.SRC;

	/* 読み出した情報が複数フレームに分割され送信されてきた場合に対応 */
	for( nIndex=0; nIndex<pRecvMsg->frameCount; nIndex++ ){
		/* プロトコルIDから読込データまでのコマンド内に含まれる$10コードを1byte削除 */
		HMI_delDLECmd( pRecvMsg->frame[nIndex], pRecvMsg->frameLen[nIndex]-3 );

		/* 受信バッファを取得 */
		memcpy( &recvData, pRecvMsg->frame[nIndex], sizeof(tHMI_ReadResCmd) );

		/* 終了コード変換（HMIのステータスコードから変換）*/
		dwRet = HMI_SerialtoFinsEndCode( (BYTE*)&recvData.retHead.retValue );
		/* FINS終了コードをセット */
		response.responseCode.MRES = (BYTE)(dwRet >> 8);		/* 上位BYTE		*/
		response.responseCode.SRES = (BYTE)dwRet;				/* 下位BYTE		*/

		/* 異常コードの場合は読出しデータ部は作成しない */
		if( dwRet != mMakeFinishCode(MRES_OK, SRES_OK) ){
			nReadCnt = 0;
			continue;
		}

		/* 読出しデータの変換 */
		/* 読み出し要素数を取得(送信時のデータを参照) */
		nReadCnt = (WORD)GETCHANNEL( command.factor );
		/* FINSの変数種別を格納 */
		bFinsCode = command.type;
		/* デバイス種別の確認 */
		devType = HMI_DeviceCheck( bFinsCode );

#if 0
		/* BYTE/WORDデバイスの場合(BITデバイスは想定なし) */
		/* FinsGateway受信最大長確認(2000byte) */
		if( nReadCnt*2 >= cFINS_RES_LENMAX ){
			/* メッセージ長の格納(BYTE単位) */
			pResFins->dataSize = nReadCnt;
			dwRet = mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );	/*	0x0206	*/
			return( dwRet );
		}
#endif

		/* 格納先ポインタ */
		pResData = response.data;

		/* BYTEデバイス時 */
		if( devType == HMI_DEVICE_BYTE ){
			/* 読み出しデータを格納する */
			for( i=0; i<nReadCnt; i++ ){
				*pResData++ = recvData.data[i];
				*pResData++ = recvData.data[i+1];
			}
		}
		/* WORDデバイス時 */
		else{
			/* 読み出しデータを格納する */
			for( i=0; i<nReadCnt; i++ ){
				*pResData++ = recvData.data[i*2];		/* 上位BYTE		*/
				*pResData++ = recvData.data[(i*2)+1];	/* 下位BYTE		*/
			}
		}
	}

	/* メッセージ長の格納 */
	pResFins->dataSize = sizeof(BYTE)*nReadCnt*2;			/* 読出データ長=読出件数×2Byte */
	pResFins->dataSize += sizeof(tFinsPduResponseCode);		/* ヘッダ部データ長	*/

	/* FINSレスポンスの格納 */
	memcpy(pResFins->data, &response, pResFins->dataSize);


	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/*************************************************************
 *	0102：変数エリアの書込
 *		：HMI response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD HMI_SerialtoFINS0102(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* HMIレスポンス			*/
	)
{
	DWORD	dwRet;							/* FINS終了コード						*/
	tHMI_FinsPduWriteCmd		command;	/* 変数エリアの書込コマンドバッファ		*/
	tMulti_FinsPduWriteVarRes	response;	/* FINSレスポンスバッファ				*/
	tHMI_ResponseCmd			recvData;	/* HMIレスポンスバッファ先頭4Byte		*/


	/* CProcからのFINS受信データを取り出す FINS0102 */
	memcpy( &command, pComFins->data, sizeof(tHMI_FinsPduWriteCmd) );

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	response.command.MRC = command.header.code.MRC;
	response.command.SRC = command.header.code.SRC;


	/* プロトコルIDからID2までのコマンド内に含まれる$10コードを1byte削除 */
	/* 但し、書込コマンドのレスポンスで$10が乗る事は有り得ない → 一応処理を入れておく */
	HMI_delDLECmd( pRecvMsg->frame[0], pRecvMsg->frameLen[0]-3 );

	/* 受信バッファを取得(複数フレームはサポート外) */
	memcpy( &recvData, pRecvMsg->frame[0], sizeof(tHMI_ResponseCmd) );

	/* 終了コード変換（HMIのステータスコードから変換）*/
	dwRet = HMI_SerialtoFinsEndCode( (BYTE*)&recvData.retValue );
	/* FINS終了コードをセット */
	response.MRES = (BYTE)(dwRet >> 8);		/* 上位BYTE		*/
	response.SRES = (BYTE)dwRet;			/* 下位BYTE		*/

	/* メッセージ長の格納 */
	pResFins->dataSize = sizeof(tMulti_FinsPduWriteVarRes);
	/* FINSレスポンスの格納 */
	memcpy(pResFins->data, &response, pResFins->dataSize);

	return (mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	2301：強制セット・リセット
 *		：HMI response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD HMI_SerialtoFINS2301(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* HMIレスポンス			*/
	)
{
	DWORD	dwRet;								/* FINS終了コード						*/
	tHMI_FinsPduSetResetCmd			command;	/* 接点書込みコマンドバッファ			*/
	tMulti_FinsPduSetResetVarRes	response;	/* FINSレスポンスバッファ				*/
	tHMI_ResponseCmd				recvData;	/* HMIレスポンスバッファ先頭4Byte		*/


	/* CProcからのFINS受信データを取り出す FINS2301 */
	memcpy( &command, pComFins->data, sizeof(tHMI_FinsPduSetResetCmd) );

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	response.command.MRC = command.code.MRC;
	response.command.SRC = command.code.SRC;


	/* プロトコルIDからID2までのコマンド内に含まれる$10コードを1byte削除 */
	/* 但し、set/resetコマンドのレスポンスで$10が乗る事は有り得ない → 一応処理を入れておく */
	HMI_delDLECmd( pRecvMsg->frame[0], pRecvMsg->frameLen[0]-3 );

	/* 受信バッファを取得(複数フレームはサポート外) */
	memcpy( &recvData, pRecvMsg->frame[0], sizeof(tHMI_ResponseCmd) );

	/* 終了コード変換（HMIのステータスコードから変換）*/
	dwRet = HMI_SerialtoFinsEndCode( (BYTE*)&recvData.retValue );
	/* FINS終了コードをセット */
	response.MRES = (BYTE)(dwRet >> 8);		/* 上位BYTE		*/
	response.SRES = (BYTE)dwRet;			/* 下位BYTE		*/

	/* メッセージ長の格納 */
	pResFins->dataSize = sizeof(tMulti_FinsPduSetResetVarRes);
	/* FINSレスポンスの格納 */
	memcpy(pResFins->data, &response, pResFins->dataSize);

	return (mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	0501：接続確認コマンド
 *		：HMI response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD HMI_SerialtoFINS0501(
	pFinsMsg	pComFins,		/* FINSコマンド				*/
	pFinsMsg	pResFins,		/* FINSレスポンス			*/
	pMultiMsg	pRecvMsg		/* HMIレスポンス			*/
	)
{
	DWORD	dwRet;							/* FINS終了コード						*/
	BOOL	bRet;							/* 接続確認コマンドのレスポンス結果		*/
	BYTE	funcCode;						/* FunctionCode							*/
	tMulti_FinsPduSetResetCmd	command;	/* コマンドバッファ						*/
	tFinsPduResponseCode		response;	/* コマンドコード+終了コード			*/
	tHMI_ResponseCmd			recvData;	/* HMIレスポンス(先頭4Byte)				*/
	tHMI_Connect3ResCmd			recvData3;	/* HMIレスポンス(エラー情報まで)		*/


	/* CProcからのFINS受信データを取り出す FINS0501 */
	memcpy( &command, pComFins->data, sizeof(tMulti_FinsPduSetResetCmd) );

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	response.command.MRC = command.code.MRC;
	response.command.SRC = command.code.SRC;


	/* ファンクションコード取得(複数フレームはサポート外) */
	funcCode = pRecvMsg->frame[0][1];

	/* 接続確認コマンド3の場合は特殊フォーマット */
	if( funcCode == HMI_FUNC_CONNECT3 ){
		/* 接続確認コマンドのレスポンス結果を取得(複数フレームはサポート外) */
		bRet = HMI_GetResponseResult( pRecvMsg->frame[0], pRecvMsg->frame[0] );
		/* 接続確認コマンド3が正常終了 */
		if( bRet == TRUE ){		///$/$/$/$/$/ NS-V2 bug: if( bRet = TRUE )
			/* FINS終了コードをセット(この処理内に入る事は基本的にあり得ない) */
			dwRet = mMakeCommandCode( MRES_OK, SRES_OK );
		}
		/* 接続確認コマンド3がレスポンス異常 */
		else{
			/* レスポンス先頭9Byteをローカルにコピー */
			memcpy( &recvData3, pRecvMsg->frame[0], sizeof(tHMI_Connect3ResCmd) );
			/* 終了コード変換（HMIのステータスコードから変換）下位2Byteのみ参照*/
			dwRet = HMI_SerialtoFinsEndCode( (BYTE*)&recvData3.retValue.ErrCode[2] );
		}
	}

	/* 接続確認コマンド1,2,4は定型フォーマット */
	else{
		/* レスポンス先頭4Byteをローカルにコピー */
		memcpy( &recvData, pRecvMsg->frame[0], sizeof(tHMI_ResponseCmd) );
		/* 終了コード変換（HMIのステータスコードから変換）*/
		dwRet = HMI_SerialtoFinsEndCode( (BYTE*)&recvData.retValue );
	}

	/* FINS終了コードをセット */
	response.MRES = (BYTE)(dwRet >> 8);		/* 上位BYTE		*/
	response.SRES = (BYTE)dwRet;			/* 下位BYTE		*/

	/* FINS0501が正常終了した場合 */
	if( dwRet == mMakeCommandCode(MRES_OK,SRES_OK) ){
		/* 通信エラー中FLGをOFF */
		g_HMICntRetryInfo.bErrFlg = FALSE;
		DBGP(("Line:%d FINS0501 OK.\n",__LINE__));
	}
	else{
		DBGP(("Line:%d FINS0501 NG.\n",__LINE__));
	}


	/* メッセージ長の格納 */
	pResFins->dataSize = sizeof(tFinsPduResponseCode);
	/* FINSレスポンスの格納 */
	memcpy(pResFins->data, &response, pResFins->dataSize);


	return( mMakeFinishCode(MRES_OK, SRES_OK) );
}

/***********************************************************************
 * RUTからの受信コマンドをフレームに格納する
 *------------------------------------------------------------
 *	戻り値 : 受信予測データ数分受信済み(cRECV_TERMINATOR)
 *		   : それ以外(0)
 ***********************************************************************/
DWORD HMI_RecvSerialData(
	pMultiMsg	pResponseMsg		/* RUTからの受信コマンド	*/
	)
{
	DWORD	dwIndex;
	DWORD	dwMsgLen;
	DWORD	dwRet	= cRECV_NONE;


	/* 受信データ格納位置の取得 */
	dwMsgLen = pResponseMsg->msgLen;

	/* ３バイト以上受信するまでは、受信完了のチェックはしない	*/
	if( dwMsgLen >= 3 ){
		/* レスポンス受信成功 */
		dwRet = cRECV_TERMINATOR;

		/* 全受信予定バイト数を受信完了した場合 */
		/* メッセージをframeに分割する */
		dwIndex = pResponseMsg->frameCount;
		memcpy(&pResponseMsg->frame[dwIndex], pResponseMsg->msg, (int)dwMsgLen);
		pResponseMsg->frameLen[dwIndex] = dwMsgLen;
		pResponseMsg->frameCount++;
		/* メッセージエリアの初期化 */
		memset((BYTE *)pResponseMsg->msg, 0, pResponseMsg->msgLen);
		pResponseMsg->msgLen = 0;
	}
	else {
		/* その他の場合は有効受信データなしで終了 */
		dwRet = cRECV_NONE;
	}

	return( dwRet );
}

/*************************************************************
 *	FINSの変数種別からHMIデバイスタイプに変換
 *------------------------------------------------------------
 *	戻り値 : 	デバイスタイプ
 *					HMI_DEVICE_BIT
 *					HMI_DEVICE_BYTE
 *					HMI_DEVICE_WORD
 *------------------------------------------------------------
 *	補足説明：  BYTEデバイス→奇数アドレスを許す
 *	        ：  WORDデバイス→偶数アドレスのみを想定
 **************************************************************/
HMI_DeviceType HMI_DeviceCheck(
	BYTE	bFinsCode		/* FINSの変数種別 */
	)
{
	HMI_DeviceType devType = HMI_DEVICE_UNKNOWN;


	/* FINSの変数種別で処理分け */
	switch( bFinsCode ){
		/* %I */
		case HMI_CSMODE_I:
		case HMI_CVMODE_I:
			devType = HMI_DEVICE_BIT;
			break;	

		/* %Q */
		case HMI_CSMODE_Q:
			devType = HMI_DEVICE_BIT;
			break;

		/* %M(Bit)*/
		case HMI_CSMODE_M_BIT:
			devType = HMI_DEVICE_BIT;
			break;

		/* %M(WORD) */
		case HMI_CSMODE_M_WORD:	
		case HMI_CVMODE_M_WORD:
			devType = HMI_DEVICE_BYTE;
			break;

		/* %T */
		case HMI_CSMODE_T:
			devType = HMI_DEVICE_WORD;
			break;

		/* %C */
		case HMI_CSMODE_C:	/* HMI_CVMODE_Cと同値 */
			devType = HMI_DEVICE_WORD;
			break;

		/* %DB */
		case HMI_CSMODE_DB:	/* HMI_CVMODE_DBと同値 */
			devType = HMI_DEVICE_BYTE;
			break;

		/* %IW */
		case HMI_CSMODE_IW:
		case HMI_CVMODE_IW:
			devType = HMI_DEVICE_BYTE;
			break;

		/* %QW	*/
		case HMI_CSMODE_QW:
			devType = HMI_DEVICE_BYTE;
			break;

		default:
			devType = HMI_DEVICE_UNKNOWN;
			break;
	}

	return( devType );
}

/*************************************************************
 *	BCC値算出
 *------------------------------------------------------------
 *	戻り値 : BCC値
 *------------------------------------------------------------
 *	補足説明：BCC is XOR of all bytes after STX upto BCC
 **************************************************************/
BYTE HMI_calc_bcc(
	BYTE *msg, 			/* messageの開始位置 */
	int len 			/* BCCバイト数 */
	)
{
	int	i	= 0;		/* ループ変数		*/
	int	sum = 0;		/* サム値計算用		*/


	for( i=0; i<len; i++ ){
	 	sum = ( (msg[i]&0x00ff)^(sum) );
	}

	return( (BYTE)sum );
}

/*************************************************************
 *	RUTへコマンド送信
 *------------------------------------------------------------
 *	戻り値 : 遷移する次状態
 *------------------------------------------------------------
 *	補足説明：STX送信→Ack受信→コマンド送信→Ack受信
 **************************************************************/
DWORD HMI_SendCmdToRut(
	BYTE	*pSendData,		/* 送信コマンド		*/
	size_t	size			/* 送信コマンド長	*/
	)
{
	int				nRet;						/* 送信バイト数 */
	unsigned char	stx[1] = {0x02};
	char			ch;
	int				len;

	/* 送信コマンドが接続確認コマンドか確認 */
	if( HMI_IsConnectCmd(pSendData) ){
		DBGP(("Line:%d HMI_IsConnectCmd==true\n",__LINE__));
		/* 接続確認コマンドを送信するまえに行う前処理(ボーレート再設定&スリープ) */
		HMI_ConnectCmdProc( pSendData );
	}

	/* RUTにSTXを送信 */
	DBGP(("Line:%d send STX\n",__LINE__));
	rut_send( stx, 1);

	/* RUTからのAck(DLE)待ち */
	DBGP(("Line:%d wait ACX\n",__LINE__));
	do{
		len = rut_recvOne( &ch );
	} while ( (len == 0) && Multi_CheckRutTime() );

	if ( len == 0 ){
		DBGP(("Line:%d dwEvent=cEVENT_RECV_TIMEOUT\n",__LINE__));
		/* 次状態(エラー時処理)へ遷移 */
		return( M_ERROR );
	}

	DBGP(("Line:%d received ACX\n",__LINE__));

#ifdef MVEN_MSG_DUMP
	{
		int	iLoop;
		DBGPRN(("SerialSendData(%d):",size));
		for( iLoop=0; iLoop<size; iLoop++ ){
			DBGPRN(("%02X ",pSendData[iLoop]));
		}
		DBGPRN(("\n"));
	}
#endif

	/* RUTにコマンドを送信 */
	nRet = rut_send( pSendData, size);
	if( nRet != size ){
		DBGP(("Line:%d SENDCMD ERR\n",__LINE__));
		/* 次状態(エラー時処理)へ遷移 */
		return( M_ERROR );
	}

	/* RUTからのAck(DLE)待ち */
	do{
		len = rut_recvOne( &ch );
	} while ( (len == 0) && Multi_CheckRutTime() );

	if ( len == 0 ){
		DBGP(("Line:%d dwEvent=cEVENT_RECV_TIMEOUT\n",__LINE__));
		/* 次状態(エラー時処理)へ遷移 */
		return( M_ERROR );
	}

	/* 正常終了 */
	return( M_RECV_SERIAL );
}

/*************************************************************
 *	RUTからのレスポンスをCheck
 *------------------------------------------------------------
 *	戻り値 : 遷移する次状態
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD HMI_SetResponseCmd(void)
{
	DWORD			dwNextMode;				/* 遷移する次状態 		*/
	DWORD			dwRet;
	long			lRet;
	BOOL			bRet		= FALSE;	/* レスポンス結果					*/
	DWORD			dwRecvIndex;			/* 受信Frameカレントインデックス	*/
	DWORD			dwSendIndex;			/* 送信Frameカレントインデックス	*/
	pMultiMsg		pSendMsg;				/* serialCommand					*/
	pMultiMsg		pRecvMsg;				/* serialResponse					*/

	/* 戻り値を初期化 */
	dwNextMode = sd.nspMode;
	/* ポインタ取得 */
	pSendMsg = &sd.serialCommand;
	pRecvMsg = &sd.serialResponse;
	/* 受信Frameカレントインデックス取得 */
	dwRecvIndex = pRecvMsg->frameCount;
	/* 送信Frameカレントインデックス取得 */
	dwSendIndex = pSendMsg->frameIndex;

	/* レスポンスデータをフレームへ移す */
	dwRet = HMI_RecvSerialData( pRecvMsg );


	switch( dwRet ){
		/* ターミネータ受信 */
		case cRECV_TERMINATOR:
			/* レスポンスコードの正常、異常を確認 */
			bRet = HMI_GetResponseResult( pSendMsg->frame[dwSendIndex], pRecvMsg->frame[dwRecvIndex] );

			/* 正常レスポンスのみ整合性Check */
			if( bRet == TRUE ){
				/* 受信したレスポンスの整合性check */
				lRet = HMI_CheckResponse( pSendMsg, pRecvMsg );

				/* コマンドとして整合性OKな場合 */
				if( lRet == 0 ){
					/* 且つ、読み捨てメッセージだった場合 */
					if( HMI_IsIgnoreMsg(pRecvMsg->frame[dwRecvIndex]) == TRUE ){
						/* 読み捨てMsgならフレームから削除する */
						HMI_DelMsgInFrame( pRecvMsg );
					}
				}
				/* コマンドフォーマット異常 */
				else{
					/* コマンドフォーマット異常をAppに通知 */
					Multi_MakeResponseHeader( &sd.finsCommand, &sd.finsResponse, mMakeFinishCode(MRES_FORM_ERR,SRES_FORM_ERR) );
					/* 接続確認コマンドを検索し、フレームから削除 */
					HMI_DelConnectMsg( pSendMsg );

					/* FINSコマンド送信状態に遷移 */
					dwNextMode = M_SEND_FINS;
					return( dwNextMode );
				}
			}
			/* 異常レスポンスだった場合 */
			else{
				DBGP(("Line:%d ErrResponse.\n",__LINE__));
				/* 接続確認コマンドを検索し、フレームから削除 */
				HMI_DelConnectMsg( pSendMsg );
			}

			/* 正常に受信を完了したため、次フレーム抽出 */
			Multi_NextSendSerialData();
			/* 次のシリアルコマンドをRUTに送信 */
			dwNextMode = M_SEND_SERIAL;
			break;

		default:
			/* 受信がターミネータで場合継続して受信待ちを行う(受信バッファへ蓄積) */
			break;
	}

	return( dwNextMode );
}

/*************************************************************
 *	RUTからのコマンド受信
 *------------------------------------------------------------
 *	戻り値 : 受信文字列長	（０はタイムアウト）
 *------------------------------------------------------------
 *	補足説明：STX受信→Ack送信→コマンド受信→Ack送信
 **************************************************************/
DWORD HMI_RutReceiver(void)
{
	unsigned char	dle[1] = { 0x10 };
	char			ch;
	BOOL			bRet = FALSE;
	int				len;

	/* STX受信待ち */
	do{
		len = rut_recvOne( &ch );
	} while ( (len == 0) && Multi_CheckRutTime() );

	if ( len == 0 || (ch != 0x02) ){
		DBGP(("Line:%d TIMEOUT\n",__LINE__));
		/* エラー処理へ */
		return	0;
	}

	/* Ack(DLE)を送信 */
	rut_send( dle, 1 );

	DBGP(("Line:%d I sended Ack data.\n",__LINE__));

	/* 現時点の残り時間を再取得 */
	if (0 == Multi_CheckRutTime() ){
		/* タイムアウトの場合 */
		DBGP(("Line:%d TIMEOUT\n",__LINE__));
		return	0;	
	}

	/* RUTからのレスポンスコマンド受信(分割受信に対応) */
	sd.serialResponse.msgLen = 0;
	do{
		len = Multi_RecvSerialData();
		if ( len > 0 ){
			/* 受信完了確認 */
			bRet = HMI_CheckRecvData();
		}		
		if (0 == Multi_CheckRutTime() ){
			/* タイムアウト */
			DBGP(("Line:%d TIMEOUT\n",__LINE__));
			/* エラー処理へ */
			return	0;
		}
	}while( ! bRet );

	/* Ack(DLE)を送信 */
	rut_send( dle, 1 );

	/* 現時点の残り時間を再取得 */
	if (0 == Multi_CheckRutTime() ){
		/* タイムアウトの場合 */
		DBGP(("Line:%d TIMEOUT\n",__LINE__));
		return	0;
	}

	/* Multi_FinsReceiver()の戻り値を返す */
	return	len;
}

/*************************************************************
 *	自ユニット通信速度取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : 通信速度 列挙型
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
HMI_SpeedType HMI_GetMySpeed( void )
{
	HMI_SpeedType	eRet	= HMI_9600BPS;


	/* 通信ボーレートを判定 */
	switch( sd.ComStat.baudRate ){
		case 9600:		eRet = HMI_9600BPS;		break;
		case 19200:		eRet = HMI_19200BPS;	break;
		case 38400:		eRet = HMI_38400BPS;	break;
		case 57600:		eRet = HMI_57600BPS;	break;
		case 115200:	eRet = HMI_115200BPS;	break;
		default:		eRet = HMI_9600BPS;		break;
	}

	return( eRet );
}

/*************************************************************
 *	PT MPIアドレス設定値取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : PTメモリスイッチ設定値
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
BYTE HMI_GetPTMpiAddr( void )
{
	/* INIファイルから一度も読込んでいない場合 */
	if( g_HMIProfile.readFlg == FALSE ){
		/* INIファイル読込 */
		HMI_ReadProfile();
	}

	/* PT MPIアドレス設定値 */
	return( g_HMIProfile.MPIAddr_PT );
}

/*************************************************************
 *	PLC MPIアドレス設定値取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : PLC MPIアドレス設定値
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
BYTE HMI_GetPLCMpiAddr( void )
{
	/* INIファイルから一度も読込んでいない場合 */
	if( g_HMIProfile.readFlg == FALSE ){
		/* INIファイル読込 */
		HMI_ReadProfile();
	}

	/* PLC MPIアドレス設定値 */
	return( g_HMIProfile.MPIAddr_PLC );
}

/*************************************************************
 *	MAX MPI Address取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : MAX MPI Address種別
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
HMI_MaxMpiAddrType HMI_GetMaxMpiAddr( void )
{
	HMI_MaxMpiAddrType	eRet;


	/* INIファイルから一度も読込んでいない場合 */
	if( g_HMIProfile.readFlg == FALSE ){
		/* INIファイル読込 */
		HMI_ReadProfile();
	}

	/* MAX MPI Address値を判定 */
	switch( g_HMIProfile.MPIAddr_Max ){
		case 15:	eRet = HMI_MPIADDR_15;	break;
		case 31:	eRet = HMI_MPIADDR_31;	break;
		case 63:	eRet = HMI_MPIADDR_63;	break;
		case 126:	eRet = HMI_MPIADDR_126;	break;
		default:	eRet = HMI_MPIADDR_15;	break;
	}

	/* MAX MPI Address種別 */
	return( eRet );
}

/*************************************************************
 *	CPUスロット番号設定値取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : CPUスロット番号設定値
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
BYTE HMI_GetCPUSlotNo( void )
{
	/* INIファイルから一度も読込んでいない場合 */
	if( g_HMIProfile.readFlg == FALSE ){
		/* INIファイル読込 */
		HMI_ReadProfile();
	}

	/* CPUスロット番号設定値 */
	return( g_HMIProfile.SlotNo_CPU );
}

/*************************************************************
 *	PLC Rack番号設定値取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : PLC Rack番号設定値
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
BYTE HMI_GetPLCRackNo( void )
{
	/* INIファイルから一度も読込んでいない場合 */
	if( g_HMIProfile.readFlg == FALSE ){
		/* INIファイル読込 */
		HMI_ReadProfile();
	}

	/* PLC Rack番号設定値 */
	return( g_HMIProfile.RackNo_PLC );
}

/*************************************************************
 *	RUTから受信したレスポンスの正常、異常を取得する
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 *------------------------------------------------------------
 *	補足説明：異常の場合、何の異常であるかはここでは問わない
 **************************************************************/
BOOL HMI_GetResponseResult(
	BYTE	*pSendMsg,			/* RUTへの送信コマンド		*/
	BYTE	*pRecvMsg			/* RUTからの受信コマンド	*/
	)
{
	BOOL	bRet = FALSE;			/* 戻り値		*/
	BYTE	funcCode;				/* FunctionCode	*/
	tHMI_ResponseCmd	recvData;	/* 接続確認コマンド以外のレスポンス	*/
	tHMI_Connect3ResCmd	con3Cmd;	/* 接続確認コマンド3フォーマット	*/


	funcCode = pSendMsg[1];
	/* ファンクションコードで処理分け */
	switch( funcCode ){
		/* 接続確認コマンド3の場合(汎用フォーマットでない為、個別にCheckする) */
		case HMI_FUNC_CONNECT3:
			/* 接続確認コマンド3の型にハメる */
			memcpy( &con3Cmd, pRecvMsg, sizeof(tHMI_Connect3ResCmd) );
			/* 異常レスポンスの場合、[3][4]に"E="という文字列が入る */
			if( (con3Cmd.retValue.head[0]!=0x45) || (con3Cmd.retValue.head[0]!=0x3D) ){
				/* 正常レスポンス */
				bRet = TRUE;
			}
			break;

		/* 接続確認コマンド1,2,4 & エリア読出,エリア書込,接点書込の場合 */
		default:
			/* レスポンスコードを型にハメる */
			memcpy( &recvData, pRecvMsg, sizeof(tHMI_ResponseCmd) );
			/* [2]~[3]にreturn valueがある */
			if( mMakeCommandCode(recvData.retValue.high, recvData.retValue.low) == HMI_OK ){
				/* 正常レスポンス */
				bRet = TRUE;
			}
			break;
	}

	return	bRet;
}

/*************************************************************
 *	受信したMsgを読み捨てすべきメッセージかcheck
 *------------------------------------------------------------
 *	戻り値 : 正常 : 読み捨てMsg
 *			 異常 : 有効なMsg
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
BOOL HMI_IsIgnoreMsg(
	BYTE	*pRecvMsg				/*  受信メッセージ	*/
	)
{
	BOOL	bRet		= FALSE;	/* 戻り値			*/
	BYTE	funcCode;				/* FunctionCode		*/


	/* コマンドを特定するためのファンクションコード */
	funcCode = pRecvMsg[1];

	switch( funcCode ){
		/* HMI接続確認コマンド1〜3のレスポンスは捨てる */
		case HMI_FUNC_CONNECT1:	/* 接続確認コマンド1	*/
		case HMI_FUNC_CONNECT2:	/* 接続確認コマンド2	*/
		case HMI_FUNC_CONNECT3:	/* 接続確認コマンド3	*/
			/* 読み捨てMsg */
			bRet = TRUE;
			break;

		default:
			/* 有効なMsg */
			bRet = FALSE;
			break;
	}

	return	bRet;
}

/*************************************************************
 *	接続確認コマンドであるか確認する
 *------------------------------------------------------------
 *	戻り値 : 正常 : 接続確認コマンド
 *			 異常 : 接続確認コマンド以外のコマンド
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
BOOL HMI_IsConnectCmd(
	BYTE	*pMsg					/*  メッセージ		*/
	)
{
	BOOL	bRet;				/* 戻り値			*/
	BYTE	funcCode;			/* FunctionCode		*/


	/* コマンドを特定するためのファンクションコード */
	funcCode = pMsg[1];

	switch( funcCode ){
		case HMI_FUNC_CONNECT1:	/* 接続確認コマンド1	*/
		case HMI_FUNC_CONNECT2:	/* 接続確認コマンド2	*/
		case HMI_FUNC_CONNECT3:	/* 接続確認コマンド3	*/
		case HMI_FUNC_CONNECT4:	/* 接続確認コマンド4	*/
			/* 接続確認コマンド */
			bRet = TRUE;
			break;

		default:
			/* 接続確認コマンド以外のコマンド */
			bRet = FALSE;
			break;
	}

	return( bRet );
}

/*************************************************************
 *	読み捨てMsgならフレームから削除する
 *------------------------------------------------------------
 *	戻り値 : 正常 : 正常
 *			 異常 : 異常
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
BOOL HMI_DelMsgInFrame(
	pMultiMsg pResponseMsg
	)
{
	DWORD	dwIndex;


	/* カレントインデックスを取得 */
	dwIndex = pResponseMsg->frameCount;
	if( dwIndex <= 0 ){
		return( FALSE );
	}

	/* 直前のメッセージを削除 */
	memset(&pResponseMsg->frame[dwIndex-1], 0x00, sizeof(BYTE)*cFINSMSG_SIZE );
	pResponseMsg->frameLen[dwIndex-1] = 0;
	pResponseMsg->frameCount--;

	return( TRUE );
}

/*************************************************************
 *	Frame内から接続確認コマンドを検索し、全て削除
 *------------------------------------------------------------
 *	戻り値 : 正常 : 正常
 *			 異常 : 異常
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
BOOL HMI_DelConnectMsg(
	pMultiMsg pMsg
	)
{
	DWORD	dwFrameCnt;
	int		iCount;			/* ループ回数カウント用	*/
	BYTE	funcCode;		/* FunctionCode			*/


	/* フレーム数を取得 */
	dwFrameCnt = pMsg->frameCount;
	if( dwFrameCnt <= 0 ){
		/* 無処理で正常終了 */
		return( TRUE );
	}

	/* 未送信メッセージの中から検索 */
	for( iCount=pMsg->frameIndex+1; iCount<=dwFrameCnt-1; iCount++ ){
		if( pMsg->frame[iCount][0] == HMI_PROTOCOL_ID_CMD ){
			/* ファンクションコード取得 */
			funcCode = pMsg->frame[iCount][1];
			switch( funcCode ){
				/* HMI接続確認コマンド1〜4 */
				case HMI_FUNC_CONNECT1:	/* 接続確認コマンド1	*/
				case HMI_FUNC_CONNECT2:	/* 接続確認コマンド2	*/
				case HMI_FUNC_CONNECT3:	/* 接続確認コマンド3	*/
				case HMI_FUNC_CONNECT4:	/* 接続確認コマンド4	*/

					/* 接続確認コマンドを見つけた場合は、それ以降のメッセージは全削除する				*/
					/* 接続確認コマンドの後ろに異なるメッセージがセットされていたとしても				*/
					/* CProcに対してレスポンスを返した時点でフレームが全削除されるので結局同じとなる為	*/

					/* 以降のMsgを全削除 */
					pMsg->frameCount = iCount;
					for(; iCount<=cFRAME_MAX-1; iCount++ ){
						memset( &pMsg->frame[iCount], 0x00, sizeof(BYTE)*cFINSMSG_SIZE );
						pMsg->frameLen[iCount] = 0;
					}
					break;
			}
		}
	}


	return( TRUE );
}

/*************************************************************
 *	Serialデータの受信完了チェック
 *------------------------------------------------------------
 *	戻り値 : TRUE  : 受信完了
 *			 FALSE : 受信途中
 *------------------------------------------------------------
 *	補足説明：DLE,ETX(,BCC)を受信完了チェックの対象とする
 **************************************************************/
BOOL HMI_CheckRecvData(void)
{
	BYTE	tail[3];		/* DLE,ETX,BCC						*/
	int		iCount	= 0;	/* Forループ用						*/
	int		iDLECnt = 0;	/* 連続した"0x10"の個数カウント用	*/
	BOOL	bRet	= FALSE;
	DWORD	msgLen = sd.serialResponse.msgLen;

	/* DLE,ETX,BCCが存在しない場合 */
	if( msgLen < 3 ){
		/* 受信完了とはしない */
		return( bRet );
	}


	/* コマンド後ろ3BYTEを取り出す */
	memcpy( tail, &(sd.serialResponse.msg[msgLen-3]), sizeof(BYTE)*3 );

	/* 末尾がDLE=0x10,ETX=0x03,BCCだった場合 */
	if( (tail[0]==HMI_DLE_CMD) && (tail[1]==HMI_ETX_CMD) ){

		DBGP(("SerialReceiv Tail=DLE+ETX+BCC come.\n"));

		/* 末尾ETXより前部分のコマンド中にある連続したDEL"0x10"をカウントする */
		for( iCount=0; iCount<=msgLen-1; iCount++ ){
			/* DLE or DLE同様コマンドの場合 */
			if( sd.serialResponse.msg[iCount] == HMI_DLE_CMD ){
				/* インクリメント */
				iDLECnt++;
			}
			/* ETX or ETX同様コマンドの場合 */
			else if( sd.serialResponse.msg[iCount] == HMI_ETX_CMD ){
				/* 末尾のETXの場合 */
				if( iCount == (msgLen - 2) ){
					/* 連続DLEのカウントを終了 */
					break;
				}
				/* コマンド中にETXと同様のコマンドが乗っていた場合 */
				else{
					/* カウンタを初期化 */
					iDLECnt = 0;
				}
			}
			/* DLEでもETXでもない場合 */
			else{
				/* カウンタを初期化 */
				iDLECnt = 0;
			}
		}

		DBGP(("Line:%d DLE CAHR COUNT=%d\n", __LINE__,iDLECnt));

		/* カウントが奇数か偶数か */
		if( iDLECnt != 0 ){
			/* 2で割った余りがゼロでない→奇数の場合 */
			if( iDLECnt%2 != 0 ){
				/* DEL,ETXを含む3バイトが末尾に見つかった場合、受信完了とする */
				bRet = TRUE;
			}
		}
	}

	return( bRet );
}

/*************************************************************
 *	HMI(Siemens)特定のINIファイル設定値を読み込む
 *------------------------------------------------------------
 *	戻り値 : 
 *------------------------------------------------------------
 *	補足説明：読み込んだ情報はグローバルで管理する
 **************************************************************/
void HMI_ReadProfile( void )
{
	char	bySection[64];		/* .ini セクション名		*/
	char	byValue[50];		/* キーに対する値(文字列)	*/
	int		nValue;				/* キーに対する値(数値)		*/
	int		nRet;				/* 戻り値					*/


	/* INIファイルから一度も読込んでいない場合 */
	if( g_HMIProfile.readFlg == TRUE ){
		return;
	}

	/* セクション名の決定 */
	Multi_GetMySection( bySection );

	/* PTメモリスイッチ値をINIファイルから読み込む */
	nRet = FgwProfile_getString( bySection, HMI_PROFILE_MPIADDR_PT, HMI_PROFILE_MPIADDR_PT_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if( nRet==FALSE || nValue<0 ){
		FgwStringToNumeric( HMI_PROFILE_MPIADDR_PT_DEFAULT, &nValue, 0 );
	}
	g_HMIProfile.MPIAddr_PT = (BYTE)nValue;

	/* PLCメモリスイッチ値をINIファイルから読み込む */
	nRet = FgwProfile_getString( bySection, HMI_PROFILE_MPIADDR_PLC, HMI_PROFILE_MPIADDR_PLC_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if( nRet==FALSE || nValue<0 ){
		FgwStringToNumeric( HMI_PROFILE_MPIADDR_PLC_DEFAULT, &nValue, 0 );
	}
	g_HMIProfile.MPIAddr_PLC = (BYTE)nValue;

	/* メモリスイッチ最大値をINIファイルから読み込む */
	nRet = FgwProfile_getString( bySection, HMI_PROFILE_MPIADDR_MAX, HMI_PROFILE_MPIADDR_MAX_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if( nRet==FALSE || nValue<0 ){
		FgwStringToNumeric( HMI_PROFILE_MPIADDR_MAX_DEFAULT, &nValue, 0 );
	}
	g_HMIProfile.MPIAddr_Max = (BYTE)nValue;

	/* CPUスロット番号をINIファイルから読み込む */
	nRet = FgwProfile_getString( bySection, HMI_PROFILE_SLOTNO_CPU, HMI_PROFILE_SLOTNO_CPU_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if( nRet==FALSE || nValue<0 ){
		FgwStringToNumeric( HMI_PROFILE_SLOTNO_CPU_DEFAULT, &nValue, 0 );
	}
	g_HMIProfile.SlotNo_CPU = (BYTE)nValue;

	/* PLC Rack番号をINIファイルから読み込む */
	nRet = FgwProfile_getString( bySection, HMI_PROFILE_RACKNO_PLC, HMI_PROFILE_RACKNO_PLC_DEFAULT, byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if( nRet==FALSE || nValue<0 ){
		FgwStringToNumeric( HMI_PROFILE_RACKNO_PLC_DEFAULT, &nValue, 0 );
	}
	g_HMIProfile.RackNo_PLC = (BYTE)nValue;


	/* 重複読込防止の為、フラグ管理を行う */
	g_HMIProfile.readFlg = TRUE;
}

/*************************************************************
 *	接続確認コマンドを送信する前に行う前処理
 *------------------------------------------------------------
 *	戻り値 : 
 *------------------------------------------------------------
 *	補足説明：ボーレート再設定、及び、スリープ処理
 **************************************************************/
BOOL HMI_ConnectCmdProc(
	BYTE	*pMsg					/*  メッセージ	*/
	)
{
	BYTE			funcCode;		/* FunctionCode	*/

	/* コマンドを特定するためのファンクションコード */
	funcCode = pMsg[1];

	/* 接続確認コマンド1を送信する場合 */
	if( funcCode == HMI_FUNC_CONNECT1 ){
		/* ボーレートを9600,8,1,Oに設定 */
		if( sd.ComStat.baudRate != HMI_BAUDRATE_DEFAULT ){
			DBGP(("HMI_ConnectCmdProc: CONNECT1: set 9600bps\n"));
			rut_param( HMI_BAUDRATE_DEFAULT, HMI_DATABITS_DEFAULT, HMI_STOPBITS_DEFAULT, HMI_PARITY_DEFAULT );
		}
	}
	/* 接続確認コマンド3を送信する場合 */
	else if( funcCode == HMI_FUNC_CONNECT3 ){
		/* INIファイルで定義されたボーレト値が9600bpsでない場合 */
		if( sd.ComStat.baudRate != HMI_BAUDRATE_DEFAULT ){
			/* INIファイルで定義されたボーレト値に変更 */
			DBGP(("HMI_ConnectCmdProc: CONNECT3: set %lu bps\n", sd.ComStat.baudRate));
			rut_param( sd.ComStat.baudRate, HMI_DATABITS_DEFAULT, HMI_STOPBITS_DEFAULT, HMI_PARITY_DEFAULT );
		}
	}
	/* 接続確認コマンド2と4の場合 */
	else{
		/* ボーレート変更処理はナシ */
	}

	/* 接続確認コマンド1~4は、間を空けてから送信する(スリープ処理60msec) */
	wait_ms( HMI_CONNECTCMD_SLEEP );

	return ( TRUE );
}

/*************************************************************
 *	コマンド内に含まれるDLE($10)コードを変換
 *------------------------------------------------------------
 *	戻り値 : DLE($10)と同値コマンドが見つかった数
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
int HMI_convDLECmd(
	BYTE	*data,
	int		iSize
	)
{
	int		iSkip = 0;		/* 戻り値	*/
	int		iLoop = 0;		/* loop用	*/


	/* コマンドを舐める */
	for( iLoop=0; iLoop<iSize; iLoop++ ){
		/* DLE($10)と同値のコマンドがHITした場合 */
		if( data[iLoop] == HMI_DLE_CMD ){
			/* 1バイト後ろにずらす */
			memmove( &(data[iLoop+2]), &(data[iLoop+1]), iSize-iLoop-1 );
			/* $10を重ねる */
			data[iLoop+1] = HMI_DLE_CMD;
			/* 重ねたコマンドを検索対象としないように一つ進める */
			iLoop++;
			/* 重ねた分、LOOP回数を延長 */
			iSize++;
			/* HITした数をカウント */
			iSkip++;
		}
	}

	return( iSkip );
}

/*************************************************************
 *	コマンド内に含まれるDLE($10)コードを1byte削除
 *------------------------------------------------------------
 *	戻り値 : DLE($10)と同値コマンドが見つかった数
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
int HMI_delDLECmd(
	BYTE	*data,
	int		iSize
	)
{
	int		iSkip = 0;		/* 戻り値	*/
	int		iLoop = 0;		/* loop用	*/


	/* コマンドを舐める */
	for( iLoop=0; iLoop<iSize; iLoop++ ){
		/* DLE($10)と同値のコマンドがHITした場合 */
		if( data[iLoop] == HMI_DLE_CMD ){
			/* 1バイト前に詰める($10を削除) */
			memmove( &(data[iLoop+1]), &(data[iLoop+2]), iSize-iLoop-2 );
			/* 削除した分、LOOP回数をカット */
			iSize--;
			/* HITした数をカウント */
			iSkip++;
		}
	}

	return( iSkip );
}

/*************************************************************
 *	データ内に禁止データが含まれているか確認
 *------------------------------------------------------------
 *	戻り値 : TRUE :禁止データを含む
 *	       : FALSE:禁止データを含まない
 *------------------------------------------------------------
 *	補足説明：Timer,Counterが10進値しか書き込めない為の対応
 **************************************************************/
BOOL HMI_IsProhibitionData(
	const BYTE	*data,
	int		iSize
	)
{
	int		iLoop	= 0;		/* loop用	*/
	int		iLoop2	= 0;		/* loop用	*/
	BYTE	tmp		= 0x00;		/* 上位BIT	*/
	BYTE	tmp2	= 0x00;		/* 下位BIT	*/
	BYTE	prohibition[] = {0x0A,0x0B,0x0C,0x0D,0x0E,0x0F};	/* 禁止データ */


	/* コマンドを舐める */
	for( iLoop=0; iLoop<iSize; iLoop++ ){
		/* 上位BIT値を取得 */
		tmp = data[iLoop] >> 4;
		/* 下位BIT値を取得 */
		tmp2 = data[iLoop] & 0x0F;

		/* 禁止データを含むか検索する */
		for( iLoop2=0; iLoop2<sizeof(prohibition); iLoop2++ ){
			if( (prohibition[iLoop2]==tmp) || (prohibition[iLoop2]==tmp2) ){
				/* 禁止データを含む場合は、即リターン */
				return( TRUE );
			}
		}
	}

	return( FALSE );
}

/*************************************************************
 *	FINS0501の処理後、FINS0101,0102,2301を処理する
 *------------------------------------------------------------
 *	戻り値 : 次遷移する状態
 *------------------------------------------------------------
 *	補足説明：FINS0101,0102,2301の前にFINS0501を実行している場合
 *			：FINS0501の結果によって次遷移状態が異なる
 **************************************************************/
DWORD HMI_SetBackFinsMsg( void )
{
	DWORD			dwNextMode;


	/* FINS0501の結果、通信が復旧した場合 */
	if( g_HMICntRetryInfo.bErrFlg == FALSE ){
		/* 全バッファ削除 */
		Multi_ClearConvertBuffer( cALL_BACKUP );
		/* CProcからの要求Msgを復旧 */
		memcpy( &sd.finsCommand, &(g_HMICntRetryInfo.finsMsg.tmpMsg), sizeof(tFinsMsg) );

		/* CProc退避Msgを初期化 */
		HMI_ClearTmpFinsMsg();

		/* 外部へのコマンド発行時のTicksを更新 */
		Multi_StartRutTime();

		/* CProcからの要求Msgを実行する */
		dwNextMode = M_CONV_SERIAL;
	}else{
		/* FINS0501の結果、通信が復旧できなかった場合 */

		/* 復旧できなかった場合は、HMI_Error()に遷移する為、*/
		/* このケースに入ることは有り得ない。				*/
		/* 一応、正常系シーケンスに戻るようにしておく		*/
		dwNextMode = M_SEND_FINS;

		/* 全バッファ削除 */
		Multi_ClearConvertBuffer( cALL_BACKUP );
		/* CProc退避Msgを初期化 */
		HMI_ClearTmpFinsMsg();
	}

	return( dwNextMode );
}

/*************************************************************
 *	CProcからの要求MsgをFINS0501にすり返る
 *------------------------------------------------------------
 *	戻り値 : 
 *------------------------------------------------------------
 *	補足説明：通信エラー中にFINS0101,0102,2301を受信した場合
 *			：接続確認コマンドを送信する
 **************************************************************/
void HMI_BackupFinsMsg(
	tFinsPduCommandCode	*code,
	pFinsMsg			pComFins )
{

	/* 通信エラー中に、接続確認コマンド以外を要求された場合 */
	if( mMakeCommandCode(code->MRC, code->SRC) != FINS0501 ){

		DBGP(("Line:%d FINS%02d%02d -> FINS0501 changed.\n",__LINE__,code->MRC,code->SRC));

		/* 一旦、CProc要求Msgを退避 */
		g_HMICntRetryInfo.finsMsg.bFlg = TRUE;
		memcpy( &(g_HMICntRetryInfo.finsMsg.tmpMsg), pComFins, sizeof(tFinsMsg) );

		/* 接続確認コマンドに乗っ取る */
		code->MRC = (BYTE)(FINS0501 >> 8);
		code->SRC = (BYTE)FINS0501;
	}
}

/*************************************************************
 *	CProcからの要求Msg 退避エリアを初期化
 *------------------------------------------------------------
 *	戻り値 : 
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
void HMI_ClearTmpFinsMsg( void )
{
	/* CProc退避Msgを初期化 */
	g_HMICntRetryInfo.finsMsg.bFlg = FALSE;
	memset( &(g_HMICntRetryInfo.finsMsg.tmpMsg), 0x00, sizeof(tFinsMsg) );
}

