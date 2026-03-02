/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>

#include <finspdu.h>
#include <FinsResp.h>
#include <FgwGenlib.h>
#include <FgwProfile.h>

#include "Multi_Unit.h"
#include "Multi_Trans.h"
#include "Multi_Common.h"
#include "Multi_Trans.h"
#include "errmsg.h"

#include "mclQ_Trans.h"
#include "mclQ_conv.h"

#include "HMI_Proc.h"

/*------------------------------------------------------------------------
 * global data
 *------------------------------------------------------------------------*/
BYTE				gMCLQ_HostStnNo = 0;	/* 自局番号							*/
tMCLQ_Profile		gHostTable[32];			/* ネットワークアドレステーブル情報 */
BYTE				gNodeTable[255];		/* ノードアドレステーブル情報		*/
static BYTE			gQQEntryComReqNumber = 0;						/* QQ登録数(コマンド要求) */
static BYTE			gQQEntryComSuccessNumber = 0;					/* QQ登録数(レスポンス受信) */
static BYTE			gQQEntryComReqChannelKind[MCLQ_READ_NUM_MAX];	/* QQ登録チャネル種別(コマンド要求) */
static BYTE			gQQEntryComSuccessChannelKind[MCLQ_READ_NUM_MAX];/* QQ登録チャネル種別(レスポンス受信) */


static short	MCLQ_SetNetParameter( char *pStr );

static	DWORD			MCLQ_FINStoSerial0101( void );
static	DWORD			MCLQ_FINStoSerial0102( void );
static	DWORD			MCLQ_FINStoSerial0110( void );	/* 複合エリア読出(FINS->Serial) */
static	DWORD			MCLQ_FINStoSerial0111( void );	/* 複合エリア登録(FINS->Serial) */
static	DWORD			MCLQ_FINStoSerial2301( void );
static	DWORD			MCLQ_FINStoSerial0501( void );
static	DWORD			MCLQ_SerialtoFINS0101( void );
static	DWORD			MCLQ_SerialtoFINS0102( void );
static	DWORD			MCLQ_SerialtoFINS0110( void );	/* 複合エリア読出(Serial->FINS) */
static	DWORD			MCLQ_SerialtoFINS0111( void );						/* 複合エリア登録(Serial->FINS) */
static	DWORD			MCLQ_SerialtoFINS2301( void );
static	DWORD			MCLQ_SerialtoFINS0501( void );

static	BOOL			MCLQ_DeviceCheck( BYTE type, WORD cmd );
static	MCLQ_DeviceType MCLQ_GetDeviceType( BYTE bFinsCode );
static	BYTE			MCLQ_GetDeviceCode( BYTE type );
static	BYTE			MCLQ_GetNodeAddr( void );
static	BYTE			MCLQ_calc_Sum( BYTE *msg, int len );
static	DWORD			MCLQ_SerialtoFinsEndCode( WORD wErrCode );
static	int				MCLQ_delDLECmd( BYTE *data, int iSize );



/*************************************************************
 *	計算機リンクのINIファイル設定値を読み込む(FgwHlk.ini)
 *------------------------------------------------------------
 *	補足説明：読み込んだ情報はグローバルで管理する
 **************************************************************/
void MCLQ_ReadProfile( void )
{
	char	bySection[64];		/* .ini セクション名		*/
	char	byValue[50];		/* キーに対する値(文字列)	*/
	int		nValue;				/* キーに対する値(数値)		*/
	int		nRet;				/* 戻り値					*/


	/* セクション名の決定 */
	Multi_GetMySection( bySection );

	/*-------------------------------*/
	/* [MVEN?]						 */
	/* MHostStnNo =??? 				 */
	/*-------------------------------*/
	/* FgwHlk.iniからMHostStnNoを読み込む */
	nRet = FgwProfile_getString( bySection,
	                             MCLQ_PROFILE_MHostStnNo,
	                             MCLQ_PROFILE_MHostStnNo_DEFAULT,
	                             byValue,
	                             sizeof(byValue),
	                             cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if((nRet == FALSE) || (nValue < 0) || (31 < nValue)){
		FgwStringToNumeric( MCLQ_PROFILE_MHostStnNo_DEFAULT, &nValue, 0 );
	}
	/* 自局番号をグローバル変数に格納 */
	gMCLQ_HostStnNo = (BYTE)nValue;


	return;
}

/*************************************************************
 *	計算機リンクのINIファイル設定値を読み込む(Hosttable.ini)
 *------------------------------------------------------------
 *	補足説明：読み込んだ情報はグローバルで管理する
 **************************************************************/
void MCLQ_ReadNetworkAddr(void)
{
	int		cnt;				/* ループカウンタ			*/
	int		nValue;				/* キーに対する値(数値)		*/
	char	byValue[50];		/* キーに対する値(文字列)	*/
	char	byHostName[10];		/* Host[?]値				*/
	BYTE	byHosts;			/* Hosts値					*/
	BYTE	byHosttype;			/* ホストタイプ				*/
	BYTE	byNodeAddr;			/* ノードアドレス			*/
	int		nRet;				/* 戻り値					*/
	short	sRet;				/* 戻り値					*/

	/* テーブル初期化 */
	memset(gHostTable,0x00,sizeof(gHostTable));
	memset(gNodeTable,0xFF,sizeof(gNodeTable));

	/*-------------------------------*/
 	/* [Hosts]						 */
	/* Hosts = ???					 */
	/*-------------------------------*/
	/* Hostsを取り出す */
	nRet = FgwProfile_getString( cPROFILE_HOSTSNUM,
								 cPROFILE_HOSTSNUM,
								 cPROFILE_HOSTSNUM_DEFAULT,
								 byValue,
								 sizeof(byValue),
								 cPROFILE_FILENAME_HOSTTABLE );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if( nRet == FALSE ){
		FgwStringToNumeric( cPROFILE_HOSTSNUM_DEFAULT, &nValue, 0 );
	}
	byHosts = (BYTE)nValue;

	/* Hostsの値分ループ */
	for( cnt = 1; cnt <= byHosts; cnt++ ){
		sprintf(byHostName, cPROFILE_HOSTNAME, cnt);
		/*-------------------------------*/
		/* [Host?]						 */
		/* HostType = ???				 */
		/*-------------------------------*/
		/* HostTypeを取り出す */
		nRet = FgwProfile_getString( byHostName,
									 cPROFILE_HOSTTYPE,
									 cPROFILE_HOSTTYPE_DEFAULT,
									 byValue,
									 sizeof(byValue),
									 cPROFILE_FILENAME_HOSTTABLE );
		nRet = FgwStringToNumeric( byValue, &nValue, 0 );
		if( nRet == FALSE ){
			FgwStringToNumeric( cPROFILE_HOSTTYPE_DEFAULT, &nValue, 0 );
		}
		byHosttype = (BYTE)nValue;

		/* HostTypeチェック */
		if( byHosttype == MCLQ_HOSTTYPE ){
			/* ネットアドレスを取り出す NSV8.2 CB73修正 */
			FgwProfile_getString( byHostName, cPROFILE_NETADDR, cPROFILE_NETADDR_DEFAULT, byValue, sizeof(byValue), cPROFILE_FILENAME_HOSTTABLE );
			nRet = FgwStringToNumeric( byValue, &nValue, 0 );
			/* ネットアドレスがこのシリアルポートのものである場合だけホスト種別をチェックする NSV8.2 CB73修正 */
			if ( (nRet!=FALSE) && IS_NET_ADDR_FOR_THIS_PORT(nValue) )
			{
				/*-------------------------------*/
				/* [Host?]						 */
				/* NodeAddr = ???				 */
				/*-------------------------------*/
				/* Hosttable.iniからNodeAddrを読み込む */
				nRet = FgwProfile_getString( byHostName, cPROFILE_NODEADDR, cPROFILE_NODEADDR_DEFAULT, byValue, sizeof(byValue), cPROFILE_FILENAME_HOSTTABLE );
				nRet = FgwStringToNumeric( byValue, &nValue, 0 );
				if((nRet == FALSE) || (nValue < MCLQ_NODE_MIN) || (MCLQ_NODE_MAX < nValue)) {
					FgwStringToNumeric( cPROFILE_NODEADDR_DEFAULT, &nValue, 0 );
				}
				/* MCLQのノードアドレスを格納 */
				byNodeAddr = (BYTE)nValue;

				/*-------------------------------*/
				/* [Host?]						 */
				/* MiNetworkAddr = ???			 */
				/*-------------------------------*/
				/* Hosttable.iniからMiNetworkAddrを読み込む */
				nRet = FgwProfile_getString( byHostName, MCLQ_PROFILE_MINETWORKADDR, MCLQ_PROFILE_MINETWORKADDR_DEFAULT, byValue, sizeof(byValue), cPROFILE_FILENAME_HOSTTABLE );
				/* 通信設定情報の格納 */
				sRet = MCLQ_SetNetParameter( byValue );
				if(sRet == -1 ){
					/* デフォルト設定 */
					sRet = MCLQ_SetNetParameter( MCLQ_PROFILE_MINETWORKADDR_DEFAULT );
				}

				if( sRet != -1 ){
					/* ノードアドレステーブルに局番号を格納 */
					 gNodeTable[byNodeAddr] = sRet;
				}
			}/* if ( (nRet!=FALSE) && IS_NET_ADDR_FOR_THIS_PORT(nValue) ) */
		}
		else{
			/* 上記のHostType以外 */
			/* 無処理 */
		}
	}
}

/*************************************************************
 *	通信設定情報の格納
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 *------------------------------------------------------------
 *	補足説明：読み込んだ情報はグローバルで管理する
 **************************************************************/
static short MCLQ_SetNetParameter( char *pStr )
{
	char	*tok;
	int		nStnNo;
	int 	nNetWorkNo;
	int		nPCNo;
	int 	nModuleIONo;
	int		nModuleStnNo;
	int		nRet;
	short	sRet = -1;


	tok = (char *)strtok(pStr, ".");
	if( tok == NULL ){
		return( sRet );
	}

	/* 0.0.255.1023.0 など */
	nRet = FgwStringToNumeric( tok, &nStnNo, 0 );
	if((nRet == FALSE) || (nStnNo < 0) || (31 < nStnNo)){
		FgwStringToNumeric( MCLQ_PROFILE_StnNo_DEFAULT, &nStnNo, 0 );
	}

	tok = (char *)strtok(NULL, ".");
	nRet = FgwStringToNumeric( tok, &nNetWorkNo, 0 );
	if((nRet == FALSE) || (nNetWorkNo < 0) || (255 < nNetWorkNo)){
		FgwStringToNumeric( MCLQ_PROFILE_NetWorkNo_DEFAULT, &nNetWorkNo, 0 );
	}

	tok = (char *)strtok(NULL, ".");
	nRet = FgwStringToNumeric( tok, &nPCNo, 0 );
	if((nRet == FALSE) || (nPCNo < 0) || (255 < nPCNo)){
		FgwStringToNumeric( MCLQ_PROFILE_PCNo_DEFAULT, &nPCNo, 0 );
	}

	tok = (char *)strtok(NULL, ".");
	nRet = FgwStringToNumeric( tok, &nModuleIONo, 0 );
	if((nRet == FALSE) || (nModuleIONo < 0) || (1023 < nModuleIONo)){
		FgwStringToNumeric( MCLQ_PROFILE_ModuleIONo_DEFAULT, &nModuleIONo, 0 );
	}

	tok = (char *)strtok(NULL, ".");
	nRet = FgwStringToNumeric( tok, &nModuleStnNo, 0 );
	if((nRet == FALSE) || (nModuleStnNo < 0) || (31 < nModuleStnNo)){
		FgwStringToNumeric( MCLQ_PROFILE_ModuleStnNo_DEFAULT, &nModuleStnNo, 0 );
	}


	/* グローバルテーブルに格納(添字は局番号) */
	gHostTable[nStnNo].MCLQ_NetWorkNo	 = (BYTE)nNetWorkNo;	/* ネットワーク番号		 */
	gHostTable[nStnNo].MCLQ_PCNo		 = (BYTE)nPCNo;			/* PC番号				 */
	gHostTable[nStnNo].MCLQ_ModuleIONo	 = (WORD)nModuleIONo;	/* 要求先ユニットI/O番号 */
	gHostTable[nStnNo].MCLQ_ModuleStnNo	 = (BYTE)nModuleStnNo;	/* 要求先ユニット局番号	 */

	sRet = (BYTE)nStnNo;	/* 局番号 */

	return( sRet );
}

/*************************************************************
 *	FINSコマンドフレームからMCLQコマンドフレームを生成する
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_FINStoSerial( void )
{
	DWORD				dwRet;

	/* 計算機リンクでサポートするコマンド群 */
	switch( mMakeCommandCode(sd.finsCommand.data[0], sd.finsCommand.data[1])){
		case FINS0101:
			/* 変数エリアの読出 */
			dwRet = MCLQ_FINStoSerial0101();
			break;

		case FINS0102:
			/* 変数エリアの書込 */
			dwRet = MCLQ_FINStoSerial0102();
			break;

		case FINS0110:
			/* 複合エリア読出 */
			dwRet = MCLQ_FINStoSerial0110();
			break;

		case FINS0111:
			/* 複合エリア登録 */
			dwRet = MCLQ_FINStoSerial0111();
			break;

		case FINS2301:
			/* 強制ON/OFF */
			dwRet = MCLQ_FINStoSerial2301();
			break;

		case FINS0501:
			/* コントローラ情報読出 */
			dwRet = MCLQ_FINStoSerial0501();
			break;

			/* 0401 未定義コマンド */
		default:
			dwRet = mMakeFinishCode(MRES_NO_DEF_ERR, SRES_NO_DEF_COM);
			break;
	}

	return( dwRet );
}

/*************************************************************
 *	MCLQレスポンスフレームからFINSレスポンスフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_SerialtoFINS( void )
{
	DWORD				dwRet;			/* 戻り値								*/
	tFinsPduCommandCode	tCmd;			/* コマンドコード						*/


	/* 先頭24Byteを取得 */
	memcpy( &tCmd, sd.finsCommand.data, sizeof(tFinsPduCommandCode));

	/* レスポンスフレームの生成処理(MCLQ→FINS) */
	/* 要求を分析 */
	switch( mMakeCommandCode(tCmd.MRC, tCmd.SRC)){
		case FINS0101:
			/* 変数エリアの読出 */
			dwRet = MCLQ_SerialtoFINS0101();
			break;

		case FINS0102:
			/* 変数エリアの書込 */
			dwRet = MCLQ_SerialtoFINS0102();
			break;

		case FINS0110:
			/* 複合エリア読出 */
			dwRet = MCLQ_SerialtoFINS0110();
			break;

		case FINS0111:
			/* 複合エリア登録 */
			dwRet = MCLQ_SerialtoFINS0111();
			break;

		case FINS2301:
			/* 強制ON/OFF */
			dwRet = MCLQ_SerialtoFINS2301();
			break;

		case FINS0501:
			/* コントローラ情報読出 */
			dwRet = MCLQ_SerialtoFINS0501();
			break;

			/* 0401 未定義コマンド */
		default:
			dwRet = mMakeFinishCode(MRES_NO_DEF_ERR, SRES_NO_DEF_COM);
			break;
	}


	return( dwRet );
}

/*************************************************************
 *	0101：変数エリアの読出
 *		：FINS command → MCLQ command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_FINStoSerial0101(void)
{
	pMclQ_FinsPduReadCommand		pFinsCommand;	/* FINSコマンドバッファのポインタ	*/
	pMclQ_SerReadCommand			pSerCommand;	/* Serialコマンドバッファのポインタ	*/
	WORD							wAddress;		/* オフセット(WORD型)				*/
	WORD							wfactor;		/* 読出要素数(WORD型)				*/
	BYTE							bySum;			/* サム値(BYTE型)					*/
	BYTE							byNodeNo;		/* ノード番号						*/
	BYTE							byStationNo;	/* ステーション番号					*/
	BYTE							byDeviceCode;	/* デバイスコード					*/
	WORD							wDataByteNum;	/* データバイト数					*/
	BOOL							bDevice;		/* デバイスチェック戻り値		    */
	DWORD	dwDataSize = sd.finsCommand.dataSize;		/* FINSコマンドデータ				*/
	WORD							wBlockNo;		/* ブロック番号						*/
	int								iSkip;			/* コマンド内にDLEと同値がある数	*/
	BYTE							*pSerCmdData;	/* 残りデータ 最後のDLE〜サム値		*/
	MCLQ_DeviceType					devType;		/* デバイスタイプ					*/


	/* FINSコマンド取り出し */
	pFinsCommand = (pMclQ_FinsPduReadCommand)sd.finsCommand.data;
	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMclQ_SerReadCommand)sd.serialCommand.msg;

	/* コマンド長の確認 */
	if( dwDataSize > MCLQ_CMDLEN0101 ){
		/* 10バイト越える : 0x1001 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER));
	}
	else if( dwDataSize < MCLQ_CMDLEN0101 ){
		/* 10バイト未満 : 0x1002 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS));
	}

	/* 読出最大数が期待範囲外だった場合 */
	wfactor = (WORD)GETCHANNEL(pFinsCommand->factor);
	if( wfactor > MCLQ_READ_NUM_MAX ){
		/* 要素数オーバー : 0x1104 */
		return( mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR));
	}else if( wfactor == 0 ){
		/* 読出要素数がゼロ → パラメータ異常 : 0x110C */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
	}

 	/*FINSの変数種別とコマンドコードが対応するデバイスをチェック */
	bDevice = MCLQ_DeviceCheck( pFinsCommand->varInfo.type, FINS0101 );
	/* サポートしない変数種別が指定されていた場合 */
	if( !bDevice ){
		/* パラメータ異常 種別なし : 0x1101 */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
	}

	/* FINSの変数種別からデバイスタイプを特定する */
	devType = MCLQ_GetDeviceType( pFinsCommand->varInfo.type );
	/* FINS種別エラーの場合 */
	if( devType == MCLQ_DEVICE_UNKNOWN ){
		/* パラメータ異常 種別なし : 0x1101 */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
	}

	/* ノードアドレスを取得する */
	byNodeNo = MCLQ_GetNodeAddr();
	/* ノードアドレスが範囲外の場合 */
	if((byNodeNo < MCLQ_NODE_MIN) || (MCLQ_NODE_MAX < byNodeNo) || (gNodeTable[byNodeNo] == 0xFF)){
		/* ノードアドレス範囲外エラー : 0x2001 */
		return( mMakeFinishCode(MRES_DIS_READ, SRES_WRITE_ONLY));
	}
	else{
		byStationNo = gNodeTable[byNodeNo];
	}

	/* FINSの変数種別からデバイスコードを特定する */
	byDeviceCode = MCLQ_GetDeviceCode( pFinsCommand->varInfo.type );
	/* デバイスコードエラーの場合 */
	if( byDeviceCode < 0 ){
		/* パラメータ異常 種別なし : 0x1101 */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
	}
	/* デバイスコード格納 */
	pSerCommand->SerReadCmd.DeviceCode = byDeviceCode;

	/* 固定値格納 */
	/* DLE格納 */
	pSerCommand->SerReadCmd.Dle1 = MCLQ_DLE_CODE;

	/* STX格納 */
	pSerCommand->SerReadCmd.Stx = MCLQ_STX_CODE;

	/* フレーム識別番号格納 */
	pSerCommand->SerReadCmd.FrameNo = MCLQ_FRAME_NO;

	/* 局番号格納 */
	pSerCommand->SerReadCmd.StationNo = byStationNo;

	/* ネットワーク番号格納 */
	pSerCommand->SerReadCmd.NetworkNo = gHostTable[byStationNo].MCLQ_NetWorkNo;

	/* PC番号格納 */
	pSerCommand->SerReadCmd.PCNo = gHostTable[byStationNo].MCLQ_PCNo;

	/* 要求先ユニットI/O番号格納 */
	pSerCommand->SerReadCmd.ModuleIONo.high = (BYTE)gHostTable[byStationNo].MCLQ_ModuleIONo;			/* 下位BYTE */
	pSerCommand->SerReadCmd.ModuleIONo.low = (BYTE)(gHostTable[byStationNo].MCLQ_ModuleIONo >> 8);		/* 上位BYTE */

	/* 要求先ユニット局番号格納 */
	pSerCommand->SerReadCmd.ModuleStnNo = gHostTable[byStationNo].MCLQ_ModuleStnNo;

	/* 自局番号格納 */
	pSerCommand->SerReadCmd.HostStationNo = gMCLQ_HostStnNo;

	/* コマンドコード格納 */
	pSerCommand->SerReadCmd.CmdCode.high = (BYTE)MCLQ_CMDCODE0101;									/* 下位BYTE */
	pSerCommand->SerReadCmd.CmdCode.low = (BYTE)(MCLQ_CMDCODE0101 >> 8);							/* 上位BYTE */

	/* サブコマンドコード格納 */
	pSerCommand->SerReadCmd.SCmdCode.high = (BYTE)MCLQ_SUBCMDCODE_READ_WRITE_CTRL;					/* 下位BYTE */
	pSerCommand->SerReadCmd.SCmdCode.low = (BYTE)(MCLQ_SUBCMDCODE_READ_WRITE_CTRL >> 8);			/* 上位BYTE */

	/* デバイスが拡張ファイルレジスタの場合 */
	if( byDeviceCode == MCLQ_DEVCODE_ExtR ){
		/* ブロック番号を取得する */
		wBlockNo = (WORD)GETCHANNEL(pFinsCommand->varInfo.BlockNo);
		/* 範囲チェック */
		if( wBlockNo > MCLQ_BLOCKNO_MAX ){
			/* ブロック番号が範囲外 → パラメータ異常 : 0x110C */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
		}
		/* 先頭デバイス格納 */
		wAddress = (WORD)GETCHANNEL(pFinsCommand->varInfo.offset);
		wAddress |= (wBlockNo << 15);
		pSerCommand->SerReadCmd.Offset[0] = (BYTE)wAddress;											/* 下位BYTE		*/
		pSerCommand->SerReadCmd.Offset[1] = (BYTE)(wAddress >> 8);									/* 上位BYTE		*/
		pSerCommand->SerReadCmd.Offset[2] = (BYTE)(wBlockNo >> 1);									/* ブロック番号 */
	}
	else{
		if( devType == MCLQ_DEVICE_BIT ){
			/* ビットデバイスの場合はアドレス*16をする */
			wAddress = (WORD)GETCHANNEL(pFinsCommand->varInfo.offset);
			wAddress = wAddress*16;
			/* 先頭デバイス格納 */
			pSerCommand->SerReadCmd.Offset[0] = (BYTE)wAddress;											/* 下位BYTE */
			pSerCommand->SerReadCmd.Offset[1] = (BYTE)(wAddress >> 8);									/* 上位BYTE */
			pSerCommand->SerReadCmd.Offset[2] = 0x00;													/* 固定		*/
		}
		else{
			/* 先頭デバイス格納 */
			wAddress = (WORD)GETCHANNEL(pFinsCommand->varInfo.offset);
			pSerCommand->SerReadCmd.Offset[0] = (BYTE)wAddress;											/* 下位BYTE */
			pSerCommand->SerReadCmd.Offset[1] = (BYTE)(wAddress >> 8);									/* 上位BYTE */
			pSerCommand->SerReadCmd.Offset[2] = 0x00;													/* 固定		*/
		}
	}

	/* デバイス点数を格納 */
	pSerCommand->SerReadCmd.DeviceNum.high = (BYTE)wfactor;											/* 下位BYTE */
	pSerCommand->SerReadCmd.DeviceNum.low = (BYTE)(wfactor >> 8);									/* 上位BYTE */

	/* シリアルコマンド長を格納する(エスケープする$10を除く総コマンド長) */
	sd.serialCommand.msgLen = sizeof(tMclQ_SerReadCmd) + 4;

	/* $10を除く総コマンド長のフレーム識別番号からデータ部までのバイト数を取得する */
	wDataByteNum = (WORD)sd.serialCommand.msgLen - 8;
	/* データバイト数を格納する */
	pSerCommand->SerReadCmd.DataByteNum.high = (BYTE)wDataByteNum;									/* 下位BYTE */
	pSerCommand->SerReadCmd.DataByteNum.low = (BYTE)(wDataByteNum >> 8);							/* 上位BYTE */

	/* 残りのデータはコマンドフォーマットが不変の為、先頭ポインタを設定する */
	/* 格納先ポインタ */
	pSerCmdData = pSerCommand->SerCmdData;

	/*サムチェック*/
	bySum = MCLQ_calc_Sum( &pSerCommand->SerReadCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DEL文字($10)と同じ値が含まれている場合、文字を重ねる($10$10) */
	/* データバイト数からデバイス点数までのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( &pSerCommand->SerReadCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DLEと同値が見つかった数分スキップする */
	pSerCmdData += iSkip;

	/* 終端DLE格納 */
	*pSerCmdData++ = MCLQ_DLE_CODE;
	/* ETX格納 */
	*pSerCmdData++ = MCLQ_ETX_CODE;
	/* サムチェックコードはASCIIコード化して格納 */
	*pSerCmdData++ = BINtoASC((bySum & 0xF0) >> 4);													/* 上位BYTE */
	*pSerCmdData++ = BINtoASC((bySum & 0x0F));														/* 下位BYTE */

	/* 総シリアルコマンド長の格納 */
	sd.serialCommand.msgLen = sd.serialCommand.msgLen + iSkip;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( &sd.serialCommand );


	return( mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	0102：変数エリアの書込み
 *		：FINS command → MCLQ command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD  MCLQ_FINStoSerial0102(void)
{
	pMclQ_FinsPduWriteCommand		pFinsCommand;	/* FINSコマンドバッファのポインタ	*/
	pMclQ_SerWriteCommand			pSerCommand;	/* Serialコマンドバッファのポインタ	*/
	BYTE							*pStartNo;		/* 書込データ先頭アドレス 			*/
	int 							iCount;			/* ループ回数カウント用 			*/
	WORD							wAddress;		/* オフセット(WORD型)				*/
	WORD							wfactor;		/* 読出要素数(WORD型)				*/
	BYTE							bySum;			/* サム値(BYTE型)					*/
	BYTE							byNodeNo;		/* ノード番号						*/
	BYTE							byStationNo;	/* ステーション番号					*/
	BYTE							byDeviceCode;	/* デバイスコード					*/
	WORD							wDataByteNum;	/* データバイト数					*/
	BOOL							bDevice;		/* デバイスチェック戻り値		    */
	DWORD	dwDataSize = sd.finsCommand.dataSize;		/* FINSコマンドデータ				*/
	WORD							wBlockNo;		/* ブロック番号						*/
	int								iSkip;			/* コマンド内にDLEと同値がある数	*/
	BYTE							*pSerCmdData;	/* 残りデータ 最後のDLE〜サム値		*/
	MCLQ_DeviceType					devType;		/* デバイスタイプ					*/


	/* FINSコマンド取り出し */
	pFinsCommand = (pMclQ_FinsPduWriteCommand)sd.finsCommand.data;
	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMclQ_SerWriteCommand)sd.serialCommand.msg;

	/* 書込要素数取得 */
	wfactor = (WORD)GETCHANNEL(pFinsCommand->header.factor);

	/* コマンド長の確認 */
	if( dwDataSize < MCLQ_CMDLEN0102 ){
		/* 12バイト未満 : 0x1002 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS));
	}
	else if( wfactor > MCLQ_WRITE_NUM_MAX ){
		/* 要素数オーバー : 0x1104 */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR));
	}
	else if( wfactor == 0 ){
		/* 書込要素数がゼロ → パラメータ異常 : 0x110C */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
	}
	else if( dwDataSize != sizeof(tMclQ_FinsWriteCmdHeader)+wfactor*2 ){
		/* 書込要素数と書込データサイズが不一致 : 0x1003 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_CNT_NO_MATCH));
	}

 	/*FINSの変数種別とコマンドコードが対応するデバイスをチェック */
	bDevice = MCLQ_DeviceCheck( pFinsCommand->header.varInfo.type, FINS0101 );
	/* サポートしない変数種別が指定されていた場合 */
	if( !bDevice ){
		/* パラメータ異常 種別なし : 0x1101 */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
	}

	/* FINSの変数種別からデバイスタイプを特定する */
	devType = MCLQ_GetDeviceType( pFinsCommand->header.varInfo.type );
	/* FINS種別エラーの場合 */
	if( devType == MCLQ_DEVICE_UNKNOWN ){
		/* パラメータ異常 種別なし : 0x1101 */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
	}

	/* ノードアドレスを取得する */
	byNodeNo = MCLQ_GetNodeAddr();
	/* ノードアドレスが範囲外の場合 */
	if((byNodeNo < MCLQ_NODE_MIN) || (MCLQ_NODE_MAX < byNodeNo) || (gNodeTable[byNodeNo] == 0xFF)) {
		/* ノードアドレス範囲外エラー : 0x2001 */
		return( mMakeFinishCode(MRES_DIS_READ, SRES_WRITE_ONLY));
	}
	else{
		byStationNo = gNodeTable[byNodeNo];
	}

	/* FINSの変数種別からデバイスコードを特定する */
	byDeviceCode = MCLQ_GetDeviceCode( pFinsCommand->header.varInfo.type );
	/* デバイスコードエラーの場合 */
	if( byDeviceCode < 0 ){
		/* パラメータ異常 種別なし : 0x1101 */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
	}
	/* デバイスコード格納 */
	pSerCommand->SerWriteCmd.DeviceCode = byDeviceCode;

	/* 固定値格納 */
	/* DLE格納 */
	pSerCommand->SerWriteCmd.Dle1 = MCLQ_DLE_CODE;

	/* STX格納 */
	pSerCommand->SerWriteCmd.Stx = MCLQ_STX_CODE;

	/* フレーム識別番号格納 */
	pSerCommand->SerWriteCmd.FrameNo = MCLQ_FRAME_NO;

	/* 局番号格納 */
	pSerCommand->SerWriteCmd.StationNo = byStationNo;

	/* ネットワーク番号格納 */
	pSerCommand->SerWriteCmd.NetworkNo = gHostTable[byStationNo].MCLQ_NetWorkNo;

	/* PC番号格納 */
	pSerCommand->SerWriteCmd.PCNo = gHostTable[byStationNo].MCLQ_PCNo;

	/* 要求先ユニットI/O番号格納 */
	pSerCommand->SerWriteCmd.ModuleIONo.high = (BYTE)gHostTable[byStationNo].MCLQ_ModuleIONo;			/* 下位BYTE */
	pSerCommand->SerWriteCmd.ModuleIONo.low = (BYTE)(gHostTable[byStationNo].MCLQ_ModuleIONo >> 8);		/* 上位BYTE */

	/* 要求先ユニット局番号格納 */
	pSerCommand->SerWriteCmd.ModuleStnNo = gHostTable[byStationNo].MCLQ_ModuleStnNo;

	/* 自局番号格納 */
	pSerCommand->SerWriteCmd.HostStationNo = gMCLQ_HostStnNo;

	/* コマンドコード格納 */
	pSerCommand->SerWriteCmd.CmdCode.high = (BYTE)MCLQ_CMDCODE0102;									/* 下位BYTE */
	pSerCommand->SerWriteCmd.CmdCode.low = (BYTE)(MCLQ_CMDCODE0102 >> 8);							/* 上位BYTE */

	/* サブコマンドコード格納 */
	pSerCommand->SerWriteCmd.SCmdCode.high = (BYTE)MCLQ_SUBCMDCODE_READ_WRITE_CTRL;					/* 下位BYTE */
	pSerCommand->SerWriteCmd.SCmdCode.low = (BYTE)(MCLQ_SUBCMDCODE_READ_WRITE_CTRL >> 8);			/* 上位BYTE */

	/* デバイスが拡張ファイルレジスタの場合 */
	if( byDeviceCode == MCLQ_DEVCODE_ExtR ){
		/* ブロック番号を取得する */
		wBlockNo = (WORD)GETCHANNEL(pFinsCommand->header.varInfo.BlockNo);
		/* 範囲チェック */
		if( wBlockNo > MCLQ_BLOCKNO_MAX ){
			/* ブロック番号が範囲外 → パラメータ異常 : 0x110C */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
		}
		/* 先頭デバイス格納 */
		wAddress = (WORD)GETCHANNEL(pFinsCommand->header.varInfo.offset);
		wAddress |= (wBlockNo << 15);
		pSerCommand->SerWriteCmd.Offset[0] = (BYTE)wAddress;										/* 下位BYTE		*/
		pSerCommand->SerWriteCmd.Offset[1] = (BYTE)(wAddress >> 8);									/* 上位BYTE		*/
		pSerCommand->SerWriteCmd.Offset[2] = (BYTE)(wBlockNo >> 1);									/* ブロック番号 */
	}
	else{
		if( devType == MCLQ_DEVICE_BIT ){
			/* ビットデバイスの場合はアドレス*16をする */
			wAddress = (WORD)GETCHANNEL(pFinsCommand->header.varInfo.offset);
			wAddress = wAddress*16;
			/* 先頭デバイス格納 */
			pSerCommand->SerWriteCmd.Offset[0] = (BYTE)wAddress;									/* 下位BYTE */
			pSerCommand->SerWriteCmd.Offset[1] = (BYTE)(wAddress >> 8);								/* 上位BYTE */
			pSerCommand->SerWriteCmd.Offset[2] = 0x00;												/* 固定		*/
		}
		else{
			/* 先頭デバイス格納 */
			wAddress = (WORD)GETCHANNEL(pFinsCommand->header.varInfo.offset);
			pSerCommand->SerWriteCmd.Offset[0] = (BYTE)wAddress;									/* 下位BYTE */
			pSerCommand->SerWriteCmd.Offset[1] = (BYTE)(wAddress >> 8);								/* 上位BYTE */
			pSerCommand->SerWriteCmd.Offset[2] = 0x00;												/* 固定		*/
		}
	}

	/* デバイス点数を格納 */
	pSerCommand->SerWriteCmd.DeviceNum.high = (BYTE)wfactor;										/* 下位BYTE */
	pSerCommand->SerWriteCmd.DeviceNum.low = (BYTE)(wfactor >> 8);									/* 上位BYTE */

	/* 残りのデータはコマンドフォーマットが不変の為、先頭ポインタを設定する */
	/* 格納先ポインタ */
	pSerCmdData = pSerCommand->SerCmdData;

	/* 書込開始アドレスを格納 */
	pStartNo = pFinsCommand->data;

	/* 書込要素数分ループ */
	/* 書込データを格納する */
	for( iCount=0; iCount<wfactor; iCount++ ){
		/* Endian変換する */
		*pSerCmdData++ = pStartNo[(iCount*2)+1];		/* BYTEデータ取り出し */
		*pSerCmdData++ = pStartNo[iCount*2];			/* BYTEデータ取り出し */
	}

	/* シリアルコマンド長を格納する(エスケープする$10を除く総コマンド長) */
	sd.serialCommand.msgLen = sizeof(tMclQ_SerWriteCmd) + (wfactor*2) + 4;

	/* $10を除く総コマンド長のフレーム識別番号からデータ部までのバイト数を取得する */
	wDataByteNum = (WORD)sd.serialCommand.msgLen - 8;
	/* データバイト数を格納する */
	pSerCommand->SerWriteCmd.DataByteNum.high = (BYTE)wDataByteNum;									/* 下位BYTE */
	pSerCommand->SerWriteCmd.DataByteNum.low = (BYTE)(wDataByteNum >> 8);							/* 上位BYTE */

	/*サムチェック*/
	bySum = MCLQ_calc_Sum( &pSerCommand->SerWriteCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DEL文字($10)と同じ値が含まれている場合、文字を重ねる($10$10) */
	/* データバイト数からデバイス点数までのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( &pSerCommand->SerWriteCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DLEと同値が見つかった数分スキップする */
	pSerCmdData += iSkip;

	/* 終端DLE格納 */
	*pSerCmdData++ = MCLQ_DLE_CODE;
	/* ETX格納 */
	*pSerCmdData++ = MCLQ_ETX_CODE;
	/* サムチェックコードはASCIIコード化して格納 */
	*pSerCmdData++ = BINtoASC((bySum & 0xF0) >> 4);													/* 上位BYTE */
	*pSerCmdData++ = BINtoASC((bySum & 0x0F));														/* 下位BYTE */

	/* 総シリアルコマンド長の格納 */
	sd.serialCommand.msgLen = sd.serialCommand.msgLen + iSkip;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( &sd.serialCommand );


	return( mMakeFinishCode(MRES_OK, SRES_OK));

}

/*************************************************************
 *	0110：複合エリア読出
 *		：FINS command → MCLQ command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD  MCLQ_FINStoSerial0110(void)
{
	pMclQ_SerMonCommand				pSerCommand;	/* Serialコマンドバッファのポインタ	*/
	BYTE							bySum;			/* サム値(BYTE型)					*/
	BYTE							byNodeNo;		/* ノード番号						*/
	BYTE							byStationNo;	/* ステーション番号					*/
	DWORD	dwDataSize = sd.finsCommand.dataSize;		/* FINSコマンドデータ				*/
	int								iSkip;			/* コマンド内にDLEと同値がある数	*/
	BYTE							*pSerCmdData;	/* 残りデータ 最後のDLE〜サム値		*/

	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMclQ_SerMonCommand)sd.serialCommand.msg;

	/* コマンド長の確認 */
	if( dwDataSize > sizeof(tFinsPduCommandCode) ){
		/* 2バイト越える : 0x1001 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER));
	}
	else if( dwDataSize < sizeof(tFinsPduCommandCode) ){
		/* 2バイト未満 : 0x1002 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS));
	}

	/* ノードアドレスを取得する */
	byNodeNo = MCLQ_GetNodeAddr();
	/* ノードアドレスが範囲外の場合 */
	if((byNodeNo < MCLQ_NODE_MIN) || (MCLQ_NODE_MAX < byNodeNo) || (gNodeTable[byNodeNo] == 0xFF)) {
		/* ノードアドレス範囲外エラー : 0x2001 */
		return( mMakeFinishCode(MRES_DIS_READ, SRES_WRITE_ONLY));
	}
	else{
		byStationNo = gNodeTable[byNodeNo];
	}

	/* 固定値格納 */
	/* DLE格納 */
	pSerCommand->SerMonCmd.Dle1 = MCLQ_DLE_CODE;

	/* STX格納 */
	pSerCommand->SerMonCmd.Stx = MCLQ_STX_CODE;

	/* フレーム識別番号格納 */
	pSerCommand->SerMonCmd.FrameNo = MCLQ_FRAME_NO;

	/* 局番号格納 */
	pSerCommand->SerMonCmd.StationNo = byStationNo;

	/* ネットワーク番号格納 */
	pSerCommand->SerMonCmd.NetworkNo = gHostTable[byStationNo].MCLQ_NetWorkNo;

	/* PC番号格納 */
	pSerCommand->SerMonCmd.PCNo = gHostTable[byStationNo].MCLQ_PCNo;

	/* 要求先ユニットI/O番号格納 */
	pSerCommand->SerMonCmd.ModuleIONo.high = (BYTE)gHostTable[byStationNo].MCLQ_ModuleIONo;			/* 下位BYTE */
	pSerCommand->SerMonCmd.ModuleIONo.low = (BYTE)(gHostTable[byStationNo].MCLQ_ModuleIONo >> 8);		/* 上位BYTE */

	/* 要求先ユニット局番号格納 */
	pSerCommand->SerMonCmd.ModuleStnNo = gHostTable[byStationNo].MCLQ_ModuleStnNo;

	/* 自局番号格納 */
	pSerCommand->SerMonCmd.HostStationNo = gMCLQ_HostStnNo;

	/* コマンドコード格納 */
	pSerCommand->SerMonCmd.CmdCode.high = (BYTE)MCLQ_CMDCODE0110;									/* 下位BYTE */
	pSerCommand->SerMonCmd.CmdCode.low = (BYTE)(MCLQ_CMDCODE0110 >> 8);							/* 上位BYTE */

	/* サブコマンドコード格納 */
	pSerCommand->SerMonCmd.SCmdCode.high = (BYTE)MCLQ_SUBCMDCODE_READ_WRITE_CTRL;					/* 下位BYTE */
	pSerCommand->SerMonCmd.SCmdCode.low = (BYTE)(MCLQ_SUBCMDCODE_READ_WRITE_CTRL >> 8);			/* 上位BYTE */

	/* 残りのデータはコマンドフォーマットが不変の為、先頭ポインタを設定する */
	/* 格納先ポインタ */
	pSerCmdData = pSerCommand->SerCmdData;

	/* シリアルコマンド長を格納する(エスケープする$10を除く総コマンド長) */
	sd.serialCommand.msgLen = sizeof(tMclQ_SerMonCmd) + 4;

	/*サムチェック*/
	bySum = MCLQ_calc_Sum( &pSerCommand->SerMonCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DEL文字($10)と同じ値が含まれている場合、文字を重ねる($10$10) */
	/* データバイト数からサブコマンドコードまでのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( &pSerCommand->SerMonCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DLEと同値が見つかった数分スキップする */
	pSerCmdData += iSkip;

	/* 終端DLE格納 */
	*pSerCmdData++ = MCLQ_DLE_CODE;
	/* ETX格納 */
	*pSerCmdData++ = MCLQ_ETX_CODE;
	/* サムチェックコードはASCIIコード化して格納 */
	*pSerCmdData++ = BINtoASC((bySum & 0xF0) >> 4);													/* 上位BYTE */
	*pSerCmdData++ = BINtoASC((bySum & 0x0F));														/* 下位BYTE */

	/* 総シリアルコマンド長の格納 */
	sd.serialCommand.msgLen = sd.serialCommand.msgLen + iSkip;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( &sd.serialCommand );

	return( mMakeFinishCode(MRES_OK, SRES_OK));

}

/*************************************************************
 *	0111：複合エリア登録
 *		：FINS command → MCLQ command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD  MCLQ_FINStoSerial0111(void)
{
	pMclQ_FinsQQEntryCmdHeader		pFinsCommand;	/* FINSコマンドバッファのポインタ	*/
	pMclQFinsPduVarInfo				pFinsVarInfo;	/* FINSコマンドチャネル種別			*/
	pMclQ_SerMonEntryCommand		pSerCommand;	/* Serialコマンドバッファのポインタ	*/
	WORD							wAddress;		/* オフセット(WORD型)				*/
	WORD							wfactor;		/* 読出要素数(WORD型)				*/
	BYTE							bySum;			/* サム値(BYTE型)					*/
	BYTE							byNodeNo;		/* ノード番号						*/
	BYTE							byStationNo;	/* ステーション番号					*/
	BYTE							byDeviceCode;	/* デバイスコード					*/
	WORD							wDataByteNum;	/* データバイト数					*/
	BOOL							bDevice;		/* デバイスチェック戻り値		    */
	DWORD	dwDataSize = sd.finsCommand.dataSize;		/* FINSコマンドデータ				*/
	WORD							wBlockNo;		/* ブロック番号						*/
	int								iCount;			/* ループ回数カウント用				*/
	int								iSkip;			/* コマンド内にDLEと同値がある数	*/
	BYTE							*pSerCmdData;	/* 残りデータ 最後のDLE〜サム値		*/
	MCLQ_DeviceType					devType;		/* デバイスタイプ					*/
	pMclQ_SerDeviceInfo				pSerDeviceInfo;

	/* FINSコマンド取り出し */
	pFinsCommand = (pMclQ_FinsQQEntryCmdHeader)sd.finsCommand.data;
	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMclQ_SerMonEntryCommand)sd.serialCommand.msg;

	/* コマンド長の確認 */
	if( dwDataSize < sizeof(tFinsPduCommandCode) ){
		/* 2バイト未満 : 0x1002 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS));
	}

	/* コマンド長のフォーマット確認 */
	if( (dwDataSize-sizeof(tFinsPduCommandCode)) % sizeof(tMclQFinsPduVarInfo) ){
		/* アドレス部分が6の倍数でない : 0x1004 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_FORM_ERR));
	}

	/* モニタ登録数 */
	wfactor = (WORD)( ( dwDataSize-sizeof(tFinsPduCommandCode) ) / sizeof(tMclQFinsPduVarInfo) );

	/* モニタ登録数の確認 */
	if( wfactor > MCLQ_READ_NUM_MAX ){
		/* モニタ登録数が128を超えている : 0x1001 */
		return mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER);
	}else if( wfactor == 0 ){
		/* 読出要素数がゼロ → パラメータ異常 : 0x110C */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
	}

	/* チャネル種別チェック */

	pFinsVarInfo = &(pFinsCommand->varInfo);
	pSerDeviceInfo = (pMclQ_SerDeviceInfo)(pSerCommand->SerCmdData);

	for( iCount=0; iCount<wfactor; iCount++){
	 	/* FINSの変数種別とコマンドコードが対応するデバイスをチェック */
		bDevice = MCLQ_DeviceCheck( pFinsVarInfo->type, FINS0111 );
		/* サポートしない変数種別が指定されていた場合 */
		if( !bDevice ){
			/* パラメータ異常 種別なし : 0x1101 */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
		}

		/* FINSの変数種別からデバイスタイプを特定する */
		devType = MCLQ_GetDeviceType( pFinsVarInfo->type );
		/* FINS種別エラーの場合 */
		if( devType == MCLQ_DEVICE_UNKNOWN ){
			/* パラメータ異常 種別なし : 0x1101 */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
		}

		/* FINSの変数種別からデバイスコードを特定する */
		byDeviceCode = MCLQ_GetDeviceCode( pFinsVarInfo->type );
		/* デバイスコードエラーの場合 */
		if( byDeviceCode < 0 ){
			/* パラメータ異常 種別なし : 0x1101 */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
		}
		/* デバイスコード格納 */
		pSerDeviceInfo->DeviceCode = byDeviceCode;

		/* デバイスが拡張ファイルレジスタの場合 */
		if( byDeviceCode == MCLQ_DEVCODE_ExtR ){
			/* ブロック番号を取得する */
			wBlockNo = (WORD)GETCHANNEL(pFinsVarInfo->BlockNo);
			/* 範囲チェック */
			if( wBlockNo > MCLQ_BLOCKNO_MAX ){
				/* ブロック番号が範囲外 → パラメータ異常 : 0x110C */
				return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
			}
			/* 先頭デバイス格納 */
			wAddress = (WORD)GETCHANNEL(pFinsVarInfo->offset);
			wAddress |= (wBlockNo << 15);
			pSerDeviceInfo->Offset[0] = (BYTE)wAddress;											/* 下位BYTE		*/
			pSerDeviceInfo->Offset[1] = (BYTE)(wAddress >> 8);									/* 上位BYTE		*/
			pSerDeviceInfo->Offset[2] = (BYTE)(wBlockNo >> 1);									/* ブロック番号 */
		}
		else{
			if( devType == MCLQ_DEVICE_BIT ){
				/* ビットデバイスの場合はアドレス*16をする */
				wAddress = (WORD)GETCHANNEL(pFinsVarInfo->offset);
				wAddress = wAddress*16;
				/* 先頭デバイス格納 */
				pSerDeviceInfo->Offset[0] = (BYTE)wAddress;											/* 下位BYTE */
				pSerDeviceInfo->Offset[1] = (BYTE)(wAddress >> 8);									/* 上位BYTE */
				pSerDeviceInfo->Offset[2] = 0x00;													/* 固定		*/
			}
			else{
				/* 先頭デバイス格納 */
				wAddress = (WORD)GETCHANNEL(pFinsVarInfo->offset);
				pSerDeviceInfo->Offset[0] = (BYTE)wAddress;											/* 下位BYTE */
				pSerDeviceInfo->Offset[1] = (BYTE)(wAddress >> 8);									/* 上位BYTE */
				pSerDeviceInfo->Offset[2] = 0x00;													/* 固定		*/
			}
		}
		gQQEntryComReqChannelKind[iCount] = pFinsVarInfo->type;
		pFinsVarInfo ++;
		pSerDeviceInfo ++;
	}

	/* ノードアドレスを取得する */
	byNodeNo = MCLQ_GetNodeAddr();
	/* ノードアドレスが範囲外の場合 */
	if((byNodeNo < MCLQ_NODE_MIN) || (MCLQ_NODE_MAX < byNodeNo) || (gNodeTable[byNodeNo] == 0xFF)){
		/* ノードアドレス範囲外エラー : 0x2001 */
		return( mMakeFinishCode(MRES_DIS_READ, SRES_WRITE_ONLY));
	}
	else{
		byStationNo = gNodeTable[byNodeNo];
	}

	/* 固定値格納 */
	/* DLE格納 */
	pSerCommand->SerMonEntryCmd.Dle1 = MCLQ_DLE_CODE;

	/* STX格納 */
	pSerCommand->SerMonEntryCmd.Stx = MCLQ_STX_CODE;

	/* フレーム識別番号格納 */
	pSerCommand->SerMonEntryCmd.FrameNo = MCLQ_FRAME_NO;

	/* 局番号格納 */
	pSerCommand->SerMonEntryCmd.StationNo = byStationNo;

	/* ネットワーク番号格納 */
	pSerCommand->SerMonEntryCmd.NetworkNo = gHostTable[byStationNo].MCLQ_NetWorkNo;

	/* PC番号格納 */
	pSerCommand->SerMonEntryCmd.PCNo = gHostTable[byStationNo].MCLQ_PCNo;

	/* 要求先ユニットI/O番号格納 */
	pSerCommand->SerMonEntryCmd.ModuleIONo.high = (BYTE)gHostTable[byStationNo].MCLQ_ModuleIONo;			/* 下位BYTE */
	pSerCommand->SerMonEntryCmd.ModuleIONo.low = (BYTE)(gHostTable[byStationNo].MCLQ_ModuleIONo >> 8);		/* 上位BYTE */

	/* 要求先ユニット局番号格納 */
	pSerCommand->SerMonEntryCmd.ModuleStnNo = gHostTable[byStationNo].MCLQ_ModuleStnNo;

	/* 自局番号格納 */
	pSerCommand->SerMonEntryCmd.HostStationNo = gMCLQ_HostStnNo;

	/* コマンドコード格納 */
	pSerCommand->SerMonEntryCmd.CmdCode.high = (BYTE)MCLQ_CMDCODE0111;									/* 下位BYTE */
	pSerCommand->SerMonEntryCmd.CmdCode.low = (BYTE)(MCLQ_CMDCODE0111 >> 8);							/* 上位BYTE */

	/* サブコマンドコード格納 */
	pSerCommand->SerMonEntryCmd.SCmdCode.high = (BYTE)MCLQ_SUBCMDCODE_READ_WRITE_CTRL;					/* 下位BYTE */
	pSerCommand->SerMonEntryCmd.SCmdCode.low = (BYTE)(MCLQ_SUBCMDCODE_READ_WRITE_CTRL >> 8);			/* 上位BYTE */

	/* ワードアクセス点数を格納 */
	pSerCommand->SerMonEntryCmd.NumOfWord = (BYTE)wfactor;
	/* ダブルワードアクセス点数を格納 */
	pSerCommand->SerMonEntryCmd.NumOfDWord = 0;

	/* シリアルコマンド長を格納する(エスケープする$10を除く総コマンド長) */
	sd.serialCommand.msgLen = sizeof(tMclQ_SerMonEntryCmd) + ( (wfactor) * sizeof(tMclQ_SerDeviceInfo) ) + 4;

	/* $10を除く総コマンド長のフレーム識別番号からデータ部までのバイト数を取得する */
	wDataByteNum = (WORD)sd.serialCommand.msgLen - 8;
	/* データバイト数を格納する */
	pSerCommand->SerMonEntryCmd.DataByteNum.high = (BYTE)wDataByteNum;									/* 下位BYTE */
	pSerCommand->SerMonEntryCmd.DataByteNum.low = (BYTE)(wDataByteNum >> 8);							/* 上位BYTE */

	/* 残りのデータはコマンドフォーマットが不変の為、先頭ポインタを設定する */
	/* 格納先ポインタ */
	pSerCmdData = pSerCommand->SerCmdData + sizeof(tMclQ_SerDeviceInfo) * wfactor;

	/*サムチェック*/
	bySum = MCLQ_calc_Sum( &pSerCommand->SerMonEntryCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DEL文字($10)と同じ値が含まれている場合、文字を重ねる($10$10) */
	/* データバイト数からダブルワードアクセス点数までのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( &pSerCommand->SerMonEntryCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DLEと同値が見つかった数分スキップする */
	pSerCmdData += iSkip;

	/* 終端DLE格納 */
	*pSerCmdData++ = MCLQ_DLE_CODE;
	/* ETX格納 */
	*pSerCmdData++ = MCLQ_ETX_CODE;
	/* サムチェックコードはASCIIコード化して格納 */
	*pSerCmdData++ = BINtoASC((bySum & 0xF0) >> 4);													/* 上位BYTE */
	*pSerCmdData++ = BINtoASC((bySum & 0x0F));														/* 下位BYTE */

	/* 総シリアルコマンド長の格納 */
	sd.serialCommand.msgLen = sd.serialCommand.msgLen + iSkip;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( &sd.serialCommand );

	gQQEntryComReqNumber = wfactor;		/* QQ登録数(コマンド要求) */

	return( mMakeFinishCode(MRES_OK, SRES_OK));

}

/*************************************************************
 *	2301：変数エリアの強制セット・リセット
 *		：FINS command → MCLQ command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_FINStoSerial2301(void)
{
	pMclQ_FinsPduSetResetCommand	pFinsCommand;	/* FINSコマンドバッファのポインタ	*/
	pMclQ_SerSetResetCommand		pSerCommand;	/* Serialコマンドバッファのポインタ	*/
	tMCLQ_FinsSetResetData			*pFins2301Data;	/* 書込データバッファ				*/
	long							lAddress;		/* オフセット(WORD型)				*/
	WORD							wfactor;		/* 読出要素数(WORD型)				*/
	BYTE							bySum;			/* サム値(BYTE型)					*/
	BYTE							byNodeNo;		/* ノード番号						*/
	BYTE							byStationNo;	/* ステーション番号					*/
	BYTE							byDeviceCode;	/* デバイスコード					*/
	WORD							wDataByteNum;	/* データバイト数					*/
	BOOL							bDevice;		/* デバイスチェック戻り値		    */
	DWORD	dwDataSize = sd.finsCommand.dataSize;		/* FINSコマンドデータ				*/
	int								iSkip;			/* コマンド内にDLEと同値がある数	*/
	BYTE							*pSerCmdData;	/* 残りデータ 書込データ〜サム値	*/
	MCLQ_DeviceType					devType;		/* デバイスタイプ					*/
	WORD							wLoopCnt;		/* ループ回数カウント用				*/
	WORD							wSetReset;		/* セット/リセット状態				*/


	/* FINSコマンド取り出し */
	pFinsCommand = (pMclQ_FinsPduSetResetCommand)sd.finsCommand.data;
	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMclQ_SerSetResetCommand)sd.serialCommand.msg;

	/* 書込要素数取得 */
	wfactor = (WORD)GETCHANNEL(pFinsCommand->factor);

	/* コマンド長の確認 */
	if( dwDataSize < MCLQ_CMDLEN2301 ){
		/* 12バイト未満 : 0x1002 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS));
	}
	else if( wfactor > MCLQ_SETRESET_NUM_MAX ){
		/* 要素数オーバー : 0x1104 */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_ADDR_RANGE_ERR));
	}
	else if( wfactor == 0 ){
		/* 書込要素数がゼロ → パラメータ異常 : 0x110C */
		return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
	}
	else if( dwDataSize != (wfactor*sizeof(tMCLQ_FinsSetResetData)) + sizeof(tFinsPduCommandCode) + sizeof(tNumberOfFactor)){
		/* 書込要素数と書込データサイズが不一致 : 0x1003 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_CNT_NO_MATCH));
	}

	/* ノードアドレスを取得する */
	byNodeNo = MCLQ_GetNodeAddr();
	/* ノードアドレスが範囲外の場合 */
	if((byNodeNo < MCLQ_NODE_MIN) || (MCLQ_NODE_MAX < byNodeNo) || (gNodeTable[byNodeNo] == 0xFF)) {
		/* ノードアドレス範囲外エラー : 0x2001 */
		return( mMakeFinishCode(MRES_DIS_READ, SRES_WRITE_ONLY));
	}
	else{
		byStationNo = gNodeTable[byNodeNo];
	}

	/* 固定値格納 */
	/* DLE格納 */
	pSerCommand->SerSetResetCmd.Dle1 = MCLQ_DLE_CODE;

	/* STX格納 */
	pSerCommand->SerSetResetCmd.Stx = MCLQ_STX_CODE;

	/* フレーム識別番号格納 */
	pSerCommand->SerSetResetCmd.FrameNo = MCLQ_FRAME_NO;

	/* 局番号格納 */
	pSerCommand->SerSetResetCmd.StationNo = byStationNo;

	/* ネットワーク番号格納 */
	pSerCommand->SerSetResetCmd.NetworkNo = gHostTable[byStationNo].MCLQ_NetWorkNo;

	/* PC番号格納 */
	pSerCommand->SerSetResetCmd.PCNo = gHostTable[byStationNo].MCLQ_PCNo;

	/* 要求先ユニットI/O番号格納 */
	pSerCommand->SerSetResetCmd.ModuleIONo.high = (BYTE)gHostTable[byStationNo].MCLQ_ModuleIONo;		/* 下位BYTE */
	pSerCommand->SerSetResetCmd.ModuleIONo.low = (BYTE)(gHostTable[byStationNo].MCLQ_ModuleIONo >> 8);	/* 上位BYTE */

	/* 要求先ユニット局番号格納 */
	pSerCommand->SerSetResetCmd.ModuleStnNo = gHostTable[byStationNo].MCLQ_ModuleStnNo;

	/* 自局番号格納 */
	pSerCommand->SerSetResetCmd.HostStationNo = gMCLQ_HostStnNo;

	/* コマンドコード格納 */
	pSerCommand->SerSetResetCmd.CmdCode.high = (BYTE)MCLQ_CMDCODE2301;								/* 下位BYTE */
	pSerCommand->SerSetResetCmd.CmdCode.low = (BYTE)(MCLQ_CMDCODE2301 >> 8);						/* 上位BYTE */

	/* サブコマンドコード格納 */
	pSerCommand->SerSetResetCmd.SCmdCode.high = (BYTE)MCLQ_SUBCMDCODE_SETRESET;						/* 下位BYTE */
	pSerCommand->SerSetResetCmd.SCmdCode.low = (BYTE)(MCLQ_SUBCMDCODE_SETRESET >> 8);				/* 上位BYTE */

	/* ビットアクセス点数を格納 */
	pSerCommand->SerSetResetCmd.DeviceNum = (BYTE)wfactor;

	/* 書込みデータ作成			*/
	/* 複数の指令が同時に来る 	*/
	pFins2301Data = (tMCLQ_FinsSetResetData *)pFinsCommand->data;
	/* 残りのデータはコマンドフォーマットが不変の為、先頭ポインタを設定する */
	/* 格納先ポインタ */
	pSerCmdData = pSerCommand->SerCmdData;


	for( wLoopCnt =0; wLoopCnt<wfactor; wLoopCnt++ ){
		/*FINSの変数種別とコマンドコードが対応するデバイスをチェック */
		bDevice = MCLQ_DeviceCheck( pFins2301Data->varInfo.type, FINS2301 );
		/* サポートしない変数種別が指定されていた場合 */
		if( !bDevice ){
			/* パラメータ異常 種別なし : 0x1101 */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
		}

		/* FINSの変数種別からデバイスタイプを特定する */
		devType = MCLQ_GetDeviceType( pFins2301Data->varInfo.type );
		/* FINS種別エラーの場合 */
		if((devType == MCLQ_DEVICE_WORD) || (devType == MCLQ_DEVICE_UNKNOWN)){
			/* パラメータ異常 種別なし : 0x1101 */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
		}

		/* FINSの変数種別からデバイスコードを特定する */
		byDeviceCode = MCLQ_GetDeviceCode( pFins2301Data->varInfo.type );
		/* デバイスコードエラーの場合 */
		if( byDeviceCode < 0 ){
			/* パラメータ異常 種別なし : 0x1101 */
			return( mMakeFinishCode(MRES_PARA_ERR, SRES_NO_KIND));
		}

		/* デバイス取出	*/
		lAddress = (WORD)GETCHANNEL(pFins2301Data->varInfo.offset);
		lAddress = lAddress*16 + pFins2301Data->varInfo.relay;

		/* デバイス格納 */
		*pSerCmdData++ = (BYTE)lAddress;					/* BYTEデータ取り出し */
		*pSerCmdData++ = (BYTE)(lAddress >> 8);				/* BYTEデータ取り出し */
		*pSerCmdData++ = (BYTE)(lAddress >> 16);			/* BYTEデータ取り出し */

		/* デバイスコード格納 */
		*pSerCmdData++ = byDeviceCode;

		/* 指定状態（セット／リセット）の格納 */
		wSetReset = GETCHANNEL(pFins2301Data->setReset);
		switch(wSetReset) {
			case MCLQ_RESET_CMD4000:	/* 強制リセット */
			case MCLQ_RESET_CMD0000:	/* リセット		*/
				*pSerCmdData = MCLQ_RESET;
				pSerCmdData++;
				break;
			case MCLQ_SET_CMD4001:		/* 強制セット */
			case MCLQ_SET_CMD0001:		/* セット	  */
				*pSerCmdData = MCLQ_SET;
				pSerCmdData++;
				break;
			default:
				/* パラメータ異常 : 0x110C */
				return( mMakeFinishCode(MRES_PARA_ERR, SRES_PARA_ERR));
		}

		pFins2301Data++;
	}

	/* シリアルコマンド長を格納する(エスケープする$10を除く総コマンド長) */
	sd.serialCommand.msgLen = pSerCmdData - pSerCommand->SerCmdData;
	sd.serialCommand.msgLen += sizeof(tMclQ_SerSetResetCmd) + 4;

	/* $10を除く総コマンド長のフレーム識別番号からデータ部までのバイト数を取得する */
	wDataByteNum = (WORD)sd.serialCommand.msgLen - 8;
	/* データバイト数を格納する */
	pSerCommand->SerSetResetCmd.DataByteNum.high = (BYTE)wDataByteNum;								/* 下位BYTE */
	pSerCommand->SerSetResetCmd.DataByteNum.low = (BYTE)(wDataByteNum >> 8);						/* 上位BYTE */

	/*サムチェック*/
	bySum = MCLQ_calc_Sum( &pSerCommand->SerSetResetCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DEL文字($10)と同じ値が含まれている場合、文字を重ねる($10$10) */
	/* データバイト数からデバイス点数までのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( &pSerCommand->SerSetResetCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DLEと同値が見つかった数分スキップする */
	pSerCmdData += iSkip;

	/* 終端DLE格納 */
	*pSerCmdData++ = MCLQ_DLE_CODE;
	/* ETX格納 */
	*pSerCmdData++ = MCLQ_ETX_CODE;
	/* サムチェックコードはASCIIコード化して格納 */
	*pSerCmdData++ = BINtoASC((bySum & 0xF0) >> 4);													/* 上位BYTE */
	*pSerCmdData++ = BINtoASC((bySum & 0x0F));														/* 下位BYTE */

	/* 総シリアルコマンド長の格納 */
	sd.serialCommand.msgLen = sd.serialCommand.msgLen + iSkip;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( &sd.serialCommand );


	return( mMakeFinishCode(MRES_OK, SRES_OK));

}

/*************************************************************
 *	0501：コントローラ情報読出
 *		：FINS command → MCLQ command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_FINStoSerial0501(void)
{
	pMclQ_SerCtrlInfoCommand		pSerCommand;	/* Serialコマンドバッファのポインタ	*/
	BYTE							bySum;			/* サム値(BYTE型)					*/
	BYTE							byNodeNo;		/* ノード番号						*/
	BYTE							byStationNo;	/* ステーション番号					*/
	WORD							wDataByteNum;	/* データバイト数					*/
	DWORD	dwDataSize = sd.finsCommand.dataSize;		/* FINSコマンドデータ				*/
	int								iSkip;			/* コマンド内にDLEと同値がある数	*/
	BYTE							*pSerCmdData;	/* 残りデータ 最後のDLE〜サム値		*/


	/* シリアルコマンドのポインタを取得 */
	pSerCommand = (pMclQ_SerCtrlInfoCommand)sd.serialCommand.msg;

	/* コマンド長の確認 */
	if( dwDataSize > MCLQ_CMDLEN0501 ){
		/* 2バイト越える : 0x1001 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_OVER));
	}
	else if( dwDataSize < MCLQ_CMDLEN0501 ){
		/* 2バイト未満 : 0x1002 */
		return( mMakeFinishCode(MRES_FORM_ERR, SRES_COM_LEN_LESS));
	}

	/* ノードアドレスを取得する */
	byNodeNo = MCLQ_GetNodeAddr();
	/* ノードアドレスが範囲外の場合 */
	if((byNodeNo < MCLQ_NODE_MIN) || (MCLQ_NODE_MAX < byNodeNo) || (gNodeTable[byNodeNo] == 0xFF)) {
		/* ノードアドレス範囲外エラー : 0x2001 */
		return( mMakeFinishCode(MRES_DIS_READ, SRES_WRITE_ONLY));
	}
	else{
		byStationNo = gNodeTable[byNodeNo];
	}

	/* 固定値格納 */
	/* DLE格納 */
	pSerCommand->SerCtrlInfoCmd.Dle1 = MCLQ_DLE_CODE;

	/* STX格納 */
	pSerCommand->SerCtrlInfoCmd.Stx = MCLQ_STX_CODE;

	/* フレーム識別番号格納 */
	pSerCommand->SerCtrlInfoCmd.FrameNo = MCLQ_FRAME_NO;

	/* 局番号格納 */
	pSerCommand->SerCtrlInfoCmd.StationNo = byStationNo;

	/* ネットワーク番号格納 */
	pSerCommand->SerCtrlInfoCmd.NetworkNo = gHostTable[byStationNo].MCLQ_NetWorkNo;

	/* PC番号格納 */
	pSerCommand->SerCtrlInfoCmd.PCNo = gHostTable[byStationNo].MCLQ_PCNo;

	/* 要求先ユニットI/O番号格納 */
	pSerCommand->SerCtrlInfoCmd.ModuleIONo.high = (BYTE)gHostTable[byStationNo].MCLQ_ModuleIONo;		/* 下位BYTE */
	pSerCommand->SerCtrlInfoCmd.ModuleIONo.low = (BYTE)(gHostTable[byStationNo].MCLQ_ModuleIONo >> 8);	/* 上位BYTE */

	/* 要求先ユニット局番号格納 */
	pSerCommand->SerCtrlInfoCmd.ModuleStnNo = gHostTable[byStationNo].MCLQ_ModuleStnNo;

	/* 自局番号格納 */
	pSerCommand->SerCtrlInfoCmd.HostStationNo = gMCLQ_HostStnNo;

	/* コマンドコード格納 */
	pSerCommand->SerCtrlInfoCmd.CmdCode.high = (BYTE)MCLQ_CMDCODE0501;								/* 下位BYTE */
	pSerCommand->SerCtrlInfoCmd.CmdCode.low = (BYTE)(MCLQ_CMDCODE0501 >> 8);						/* 上位BYTE */

	/* サブコマンドコード格納 */
	pSerCommand->SerCtrlInfoCmd.SCmdCode.high = (BYTE)MCLQ_SUBCMDCODE_READ_WRITE_CTRL;				/* 下位BYTE */
	pSerCommand->SerCtrlInfoCmd.SCmdCode.low = (BYTE)(MCLQ_SUBCMDCODE_READ_WRITE_CTRL >> 8);		/* 上位BYTE */

	/* シリアルコマンド長を格納する(エスケープする$10を除く総コマンド長) */
	sd.serialCommand.msgLen = sizeof(tMclQ_SerCtrlInfoCmd) + 4;

	/* $10を除く総コマンド長のフレーム識別番号からデータ部までのバイト数を取得する */
	wDataByteNum = (WORD)sd.serialCommand.msgLen - 8;
	/* データバイト数を格納する */
	pSerCommand->SerCtrlInfoCmd.DataByteNum.high = (BYTE)wDataByteNum;								/* 下位BYTE */
	pSerCommand->SerCtrlInfoCmd.DataByteNum.low = (BYTE)(wDataByteNum >> 8);						/* 上位BYTE */

	/* 残りのデータはコマンドフォーマットが不変の為、先頭ポインタを設定する */
	/* 格納先ポインタ */
	pSerCmdData = pSerCommand->SerCmdData;

	/*サムチェック*/
	bySum = MCLQ_calc_Sum( &pSerCommand->SerCtrlInfoCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DEL文字($10)と同じ値が含まれている場合、文字を重ねる($10$10) */
	/* データバイト数からデバイス点数までのコマンド内に含まれる$10コードを変換 */
	iSkip = HMI_convDLECmd( &pSerCommand->SerCtrlInfoCmd.DataByteNum.high, (int)sd.serialCommand.msgLen - 6 );

	/* DLEと同値が見つかった数分スキップする */
	pSerCmdData += iSkip;

	/* 終端DLE格納 */
	*pSerCmdData++ = MCLQ_DLE_CODE;
	/* ETX格納 */
	*pSerCmdData++ = MCLQ_ETX_CODE;
	/* サムチェックコードはASCIIコード化して格納 */
	*pSerCmdData++ = BINtoASC((bySum & 0xF0) >> 4);													/* 上位BYTE */
	*pSerCmdData++ = BINtoASC((bySum & 0x0F));														/* 下位BYTE */

	/* 総シリアルコマンド長の格納 */
	sd.serialCommand.msgLen = sd.serialCommand.msgLen + iSkip;

	/* 送信バッファへのデータコピー */
	Multi_WriteSendSerialData( &sd.serialCommand );


	return( mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	0101：変数エリアの読出
 *		：MCLQ response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_SerialtoFINS0101(void)
{
	pMclQ_FinsPduReadCommand		pFinsCommand;	/* FINSコマンドバッファのポインタ		  */
	pMulti_FinsPduReadVarRes		pFinsResCmd; 	/* 変数エリアの読出レスポンスバッファ	  */
	pMclQ_SerResReadCommand			pSerResCmd;		/* Serialコマンドレスポンスバッファ		  */
	BYTE							*pStartNo;		/* 読出データ先頭アドレス 				  */
	BYTE							*pSerialStartNo;/* シリアルコマンド読出データ先頭アドレス */
	int 							iCount;			/* ループ回数カウント用 				  */
	WORD							wfactor;		/* 読出要素数(WORD型)					  */


	/* FINSコマンド取り出し */
	pFinsCommand = (pMclQ_FinsPduReadCommand)sd.finsCommand.data;
	/* FINSレスポンスのポインタを取得*/
	pFinsResCmd = (pMulti_FinsPduReadVarRes)sd.finsResponse.data;
	/* Serialレスポンスのポインタを取得 */
	pSerResCmd = (pMclQ_SerResReadCommand)sd.serialResponse.frame[0];

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->responseCode.command.MRC = pFinsCommand->commandCode.MRC;
	pFinsResCmd->responseCode.command.SRC = pFinsCommand->commandCode.SRC;

	/* 終了コード(MRES,SRES)格納 */
	pFinsResCmd->responseCode.MRES = MRES_OK;	/* 上位BYTE */
	pFinsResCmd->responseCode.SRES = SRES_OK;	/* 下位BYTE */

	/* 読出要素数格納 */
	wfactor = (WORD)GETCHANNEL(pFinsCommand->factor);
	/* 読出開始アドレス格納 */
	pStartNo = pSerResCmd->data;
	/* 格納先ポインタ */
	pSerialStartNo = pFinsResCmd->data;

	/* 読出要素数分ループ */
	/* 読出データを格納する */
	for( iCount=0; iCount<wfactor; iCount++ ){
		/* Endian変換する */
		*pSerialStartNo++ = pStartNo[(iCount*2)+1];		/* BYTEデータ取り出し */
		*pSerialStartNo++ = pStartNo[iCount*2];			/* BYTEデータ取り出し */
	}

	/* FINSレスポンスのコマンドメッセージ長の格納 */
	sd.finsResponse.dataSize = sizeof(tFinsPduResponseCode)+wfactor*2;


	return( mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	0102：変数エリアの書込
 *		：MCLQ response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_SerialtoFINS0102(void)
{
	pMclQ_FinsPduWriteCommand		pFinsCommand;	/* FINSコマンドバッファのポインタ	  */
	tMulti_FinsPduWriteVarRes		*pFinsResCmd; 	/* 変数エリアの書込レスポンスバッファ */


	/* FINSコマンド取り出し */
	pFinsCommand = (pMclQ_FinsPduWriteCommand)sd.finsCommand.data;
	/*FINSレスポンスのポインタを取得*/
	pFinsResCmd = (tMulti_FinsPduWriteVarRes*)sd.finsResponse.data;

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->command.MRC = pFinsCommand->header.commandCode.MRC;
	pFinsResCmd->command.SRC = pFinsCommand->header.commandCode.SRC;

	/* 終了コード(MRES,SRES)格納 */
	pFinsResCmd->MRES = MRES_OK;				/* 上位BYTE */
	pFinsResCmd->SRES = SRES_OK;				/* 下位BYTE */

	/* FINSレスポンスのコマンドメッセージ長の格納 */
	sd.finsResponse.dataSize = sizeof(tMulti_FinsPduWriteVarRes);


	return( mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	0110：複合エリア読出
 *		：MCLQ response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_SerialtoFINS0110(void)
{
	pMclQ_FinsPduReadCommand		pFinsCommand;	/* FINSコマンドバッファのポインタ		  */
	pMulti_FinsPduReadVarRes		pFinsResCmd; 	/* 変数エリアの読出レスポンスバッファ	  */
	pMclQ_SerResReadCommand			pSerResCmd;		/* Serialコマンドレスポンスバッファ		  */
	BYTE							*pStartNo;		/* 読出データ先頭アドレス 				  */
	BYTE							*pSerialStartNo;/* シリアルコマンド読出データ先頭アドレス */
	int 							iCount;			/* ループ回数カウント用 				  */
	WORD							wfactor;		/* 読出要素数(WORD型)					  */

	/* FINSコマンド取り出し */
	pFinsCommand = (pMclQ_FinsPduReadCommand)sd.finsCommand.data;
	/* FINSレスポンスのポインタを取得*/
	pFinsResCmd = (pMulti_FinsPduReadVarRes)sd.finsResponse.data;
	/* Serialレスポンスのポインタを取得 */
	pSerResCmd = (pMclQ_SerResReadCommand)sd.serialResponse.frame[0];

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->responseCode.command.MRC = pFinsCommand->commandCode.MRC;
	pFinsResCmd->responseCode.command.SRC = pFinsCommand->commandCode.SRC;

	/* 終了コード(MRES,SRES)格納 */
	pFinsResCmd->responseCode.MRES = MRES_OK;	/* 上位BYTE */
	pFinsResCmd->responseCode.SRES = SRES_OK;	/* 下位BYTE */

	/* 読出要素数格納 */
	wfactor = gQQEntryComSuccessNumber;
	/* 読出開始アドレス格納 */
	pStartNo = pSerResCmd->data;
	/* 格納先ポインタ */
	pSerialStartNo = pFinsResCmd->data;

	/* 読出要素数分ループ */
	/* 読出データを格納する */
	for( iCount=0; iCount<wfactor; iCount++ ){
		*pSerialStartNo++ = gQQEntryComSuccessChannelKind[iCount];
		/* Endian変換する */
		*pSerialStartNo++ = pStartNo[(iCount*2)+1];		/* BYTEデータ取り出し */
		*pSerialStartNo++ = pStartNo[iCount*2];			/* BYTEデータ取り出し */
	}

	/* FINSレスポンスのコマンドメッセージ長の格納 */
	sd.finsResponse.dataSize = sizeof(tFinsPduResponseCode)+wfactor*3;

	return( mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	0111：複合エリア登録
 *		：MCLQ response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_SerialtoFINS0111(void)
{
	pMclQ_FinsPduWriteCommand		pFinsCommand;	/* FINSコマンドバッファのポインタ	  */
	tMulti_FinsPduWriteVarRes		*pFinsResCmd; 	/* 変数エリアの書込レスポンスバッファ */


	/* FINSコマンド取り出し */
	pFinsCommand = (pMclQ_FinsPduWriteCommand)sd.finsCommand.data;
	/*FINSレスポンスのポインタを取得*/
	pFinsResCmd = (tMulti_FinsPduWriteVarRes*)sd.finsResponse.data;

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->command.MRC = pFinsCommand->header.commandCode.MRC;
	pFinsResCmd->command.SRC = pFinsCommand->header.commandCode.SRC;

	/* 終了コード(MRES,SRES)格納 */
	pFinsResCmd->MRES = MRES_OK;				/* 上位BYTE */
	pFinsResCmd->SRES = SRES_OK;				/* 下位BYTE */

	/* FINSレスポンスのコマンドメッセージ長の格納 */
	sd.finsResponse.dataSize = sizeof(tMulti_FinsPduWriteVarRes);

	gQQEntryComSuccessNumber = gQQEntryComReqNumber;	/* QQ登録数(レスポンス受信) */

	memcpy( gQQEntryComSuccessChannelKind, gQQEntryComReqChannelKind, gQQEntryComSuccessNumber);

	return( mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	2301：変数エリアの強制セット・リセット
 *		：MCLQ response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_SerialtoFINS2301(void)
{
	pMclQ_FinsPduWriteCommand		pFinsCommand;	/* FINSコマンドバッファのポインタ	  */
	tMulti_FinsPduWriteVarRes		*pFinsResCmd; 	/* 変数エリアの書込レスポンスバッファ */


	/* FINSコマンド取り出し */
	pFinsCommand = (pMclQ_FinsPduWriteCommand)sd.finsCommand.data;
	/*FINSレスポンスのポインタを取得*/
	pFinsResCmd = (tMulti_FinsPduWriteVarRes*)sd.finsResponse.data;

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->command.MRC = pFinsCommand->header.commandCode.MRC;
	pFinsResCmd->command.SRC = pFinsCommand->header.commandCode.SRC;

	/* 終了コード(MRES,SRES)格納 */
	pFinsResCmd->MRES = MRES_OK;				/* 上位BYTE */
	pFinsResCmd->SRES = SRES_OK;				/* 下位BYTE */

	/* FINSレスポンスのコマンドメッセージ長の格納 */
	sd.finsResponse.dataSize = sizeof(tMulti_FinsPduWriteVarRes);


	return( mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *	0501：コントローラ情報読出
 *		：MCLQ response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外
 *------------------------------------------------------------
 *	補足説明：フレーム生成ができない場合、FINSのエラーレスポンスを返す。
 **************************************************************/
DWORD MCLQ_SerialtoFINS0501(void)
{
	pFinsPduControllerInfoCommand	pFinsCommand;	/* FINSコマンドバッファのポインタ	  */
	pFinsPduControllerInfoResponse	pFinsResCmd; 	/* 変数エリアの読出レスポンスバッファ */
	pMclQ_SerResCtrlInfoCommand		pSerResCmd;		/* Serialコマンドレスポンスバッファ	  */


	/* FINSコマンド取り出し */
	pFinsCommand = (pFinsPduControllerInfoCommand)sd.finsCommand.data;
	/* FINSレスポンスのポインタを取得*/
	pFinsResCmd = (pFinsPduControllerInfoResponse)sd.finsResponse.data;
	/* Serialレスポンスのポインタを取得 */
	pSerResCmd = (pMclQ_SerResCtrlInfoCommand)sd.serialResponse.frame[0];

	/* CProcからのFINS受信データと同じMRC,SRCをセットする */
	pFinsResCmd->responseCode.command.MRC = pFinsCommand->commandCode.MRC;
	pFinsResCmd->responseCode.command.SRC = pFinsCommand->commandCode.SRC;

	/* 終了コード(MRES,SRES)格納 */
	pFinsResCmd->responseCode.MRES = MRES_OK;	/* 上位BYTE */
	pFinsResCmd->responseCode.SRES = SRES_OK;	/* 下位BYTE */

	/* 形式とバージョン部分をスペース(0x20)で全て初期化 */
	memset( &pFinsResCmd->machineInfo, 0x20, sizeof(tFinsPduMachineInfo));

	/* 形名バッファ(16バイト分)をFINSレスポンスの形式にコピーする */
	memcpy( pFinsResCmd->machineInfo.szMachineType, pSerResCmd->CtrlType, (sizeof(BYTE)*16));

	/* 形名コードをアスキー化し,エンディアン変換して格納する */
	pFinsResCmd->machineInfo.szMachineVersion[0] = BINtoASC((pSerResCmd->CtrlCode.low & 0xF0) >> 4);
	pFinsResCmd->machineInfo.szMachineVersion[1] = BINtoASC((pSerResCmd->CtrlCode.low & 0x0F));	
	pFinsResCmd->machineInfo.szMachineVersion[2] = BINtoASC((pSerResCmd->CtrlCode.high & 0xF0) >> 4);
	pFinsResCmd->machineInfo.szMachineVersion[3] = BINtoASC((pSerResCmd->CtrlCode.high & 0x0F));

	/* FINSレスポンスのコマンドメッセージ長の格納 */
	sd.finsResponse.dataSize = sizeof(tFinsPduControllerInfoResponse);


	return( mMakeFinishCode(MRES_OK, SRES_OK));
}

/*************************************************************
 *FINSの変数種別とコマンドコードが対応するデバイスをチェック
 *------------------------------------------------------------
 *	戻り値 : 終了コード
 *		mMakeFinishCode( MRES_OK, SRES_OK )		
 *		mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND )
 **************************************************************/
BOOL MCLQ_DeviceCheck( BYTE type, WORD cmd )
{
	BOOL	bRet;				/* 戻り値 */


	/* FINS0101,FINS0102,FINS0111 */
	if((cmd == FINS0101) || (cmd == FINS0102) || (cmd == FINS0111)){
		switch( type ){
			/* サポートデバイスの一覧 */
			/* ワードアクセス */
			case MCLQ_BIT_WORD_X:				/* 入力リレー(WORD) 		  */
			case MCLQ_BIT_WORD_Y:				/* 出力リレー(WORD) 		  */
			case MCLQ_BIT_WORD_M:				/* 補助リレー(WORD)			  */
			case MCLQ_BIT_WORD_SM:				/* 特殊補助リレー(WORD)		  */
			case MCLQ_BIT_WORD_L:				/* ラッチリレー(WORD) 		  */
			case MCLQ_BIT_WORD_S:				/* ステップリレー(WORD)		  */
			case MCLQ_BIT_WORD_V:				/* エッジリレー(WORD)		  */
			case MCLQ_BIT_WORD_B:				/* リンクリレー(WORD)		  */
			case MCLQ_BIT_WORD_SB:				/* 特殊リンクリレー(WORD)	  */
			case MCLQ_BIT_WORD_F:				/* アナンシェータ(WORD)		  */
			case MCLQ_BIT_WORD_TS:				/* タイマ接点(WORD)			  */
			case MCLQ_BIT_WORD_TC:				/* タイマコイル(WORD) 		  */
			case MCLQ_BIT_WORD_CS:				/* カウンタ接点(WORD)		  */
			case MCLQ_BIT_WORD_CC:				/* カウンタコイル(WORD)		  */
			case MCLQ_BIT_WORD_SS:				/* 積算タイマ接点(WORD) 	  */
			case MCLQ_BIT_WORD_SC:				/* 積算タイマコイル(WORD)	  */
			case MCLQ_WORD_D:					/* データレジスタ(WORD)		  */
			case MCLQ_WORD_SD:					/* 特殊データレジスタ(WORD)	  */
			case MCLQ_WORD_W:					/* リンクレジスタ(WORD)		  */
			case MCLQ_WORD_SW:					/* 特殊リンクレジスタ(WORD)	  */
			case MCLQ_WORD_R:					/* ファイルレジスタ(WORD)	  */
			case MCLQ_WORD_ExtR:				/* 拡張ファイルレジスタ(WORD) */
			case MCLQ_WORD_TN:					/* タイマ現在値(WORD)		  */
			case MCLQ_WORD_CN:					/* カウンタ現在値(WORD)		  */
			case MCLQ_WORD_SN:					/* 積算タイマ現在値(WORD) 	  */

			/* ビットアクセス */
			case MCLQ_BIT_X:					/* 入力リレー(BIT)			  */
			case MCLQ_BIT_Y:					/* 出力リレー(BIT)			  */
			case MCLQ_BIT_M:					/* 補助リレー(BIT)			  */
			case MCLQ_BIT_SM:					/* 特殊補助リレー(BIT)		  */
			case MCLQ_BIT_L:					/* ラッチリレー(BIT)		  */
			case MCLQ_BIT_S:					/* ステップリレー(BIT)		  */
			case MCLQ_BIT_V:					/* エッジリレー(BIT) 		  */
			case MCLQ_BIT_B:					/* リンクリレー(BIT)		  */
			case MCLQ_BIT_SB:					/* 特殊リンクリレー(BIT)	  */
			case MCLQ_BIT_F:					/* アナンシェータ(BIT) 		  */
			case MCLQ_BIT_TS:					/* タイマ接点(BIT)			  */
			case MCLQ_BIT_TC:					/* タイマコイル(BIT)		  */
			case MCLQ_BIT_CS:					/* カウンタ接点(BIT)		  */
			case MCLQ_BIT_CC:					/* カウンタコイル(BIT)		  */
			case MCLQ_BIT_SS:					/* 積算タイマ接点(BIT)		  */
			case MCLQ_BIT_SC:					/* 積算タイマコイル(BIT)	  */
			case MCLQ_WORD_BIT_D:				/* データレジスタ(BIT)		  */
			case MCLQ_WORD_BIT_SD:				/* 特殊データレジスタ(BIT)	  */
			case MCLQ_WORD_BIT_W:				/* リンクレジスタ(BIT)		  */
			case MCLQ_WORD_BIT_SW:				/* 特殊リンクレジスタ(BIT)	  */
			case MCLQ_WORD_BIT_R:				/* ファイルレジスタ(BIT)	  */
			case MCLQ_WORD_BIT_ExtR:			/* 拡張ファイルレジスタ(BIT)  */

				/* サポート範囲内 */
				bRet = TRUE;
				break;

			/* サポート外デバイス */
			default:
				bRet = FALSE;
				break;
		}
	}

	/* FINS2301 */
	if( cmd == FINS2301 ){
		switch( type ){
			/* サポートデバイスの一覧 */
			/* ワードアクセス */
			case MCLQ_BIT_WORD_X:				/* 入力リレー(WORD) 		  */
			case MCLQ_BIT_WORD_Y:				/* 出力リレー(WORD) 		  */
			case MCLQ_BIT_WORD_M:				/* 補助リレー(WORD)			  */
			case MCLQ_BIT_WORD_SM:				/* 特殊補助リレー(WORD)		  */
			case MCLQ_BIT_WORD_L:				/* ラッチリレー(WORD) 		  */
			case MCLQ_BIT_WORD_S:				/* ステップリレー(WORD)		  */
			case MCLQ_BIT_WORD_V:				/* エッジリレー(WORD)		  */
			case MCLQ_BIT_WORD_B:				/* リンクリレー(WORD)		  */
			case MCLQ_BIT_WORD_SB:				/* 特殊リンクリレー(WORD)	  */
			case MCLQ_BIT_WORD_F:				/* アナンシェータ(WORD)		  */
			case MCLQ_BIT_WORD_TC:				/* タイマコイル(WORD) 		  */
			case MCLQ_BIT_WORD_CC:				/* カウンタコイル(WORD)		  */
			case MCLQ_BIT_WORD_SC:				/* 積算タイマコイル(WORD)	  */

			/* ビットアクセス */
			case MCLQ_BIT_X:					/* 入力リレー(BIT)			  */
			case MCLQ_BIT_Y:					/* 出力リレー(BIT)			  */
			case MCLQ_BIT_M:					/* 補助リレー(BIT)			  */
			case MCLQ_BIT_SM:					/* 特殊補助リレー(BIT)		  */
			case MCLQ_BIT_L:					/* ラッチリレー(BIT)		  */
			case MCLQ_BIT_S:					/* ステップリレー(BIT)		  */
			case MCLQ_BIT_V:					/* エッジリレー(BIT) 		  */
			case MCLQ_BIT_B:					/* リンクリレー(BIT)		  */
			case MCLQ_BIT_SB:					/* 特殊リンクリレー(BIT)	  */
			case MCLQ_BIT_F:					/* アナンシェータ(BIT) 		  */
			case MCLQ_BIT_TC:					/* タイマコイル(BIT)		  */
			case MCLQ_BIT_CC:					/* カウンタコイル(BIT)		  */
			case MCLQ_BIT_SC:					/* 積算タイマコイル(BIT)	  */

				/* サポート範囲内 */
				bRet = TRUE;
				break;

			/* サポート外デバイス */
			default:
				bRet = FALSE;
				break;
		}
	}


	return( bRet );
}


/*************************************************************
 *	FINSの変数種別からMCLQデバイスタイプに変換
 *------------------------------------------------------------
 *	戻り値 : 	デバイスタイプ
 *					MCLQ_DEVICE_BIT
 *					MCLQ_DEVICE_WORD
 *					MCLQ_DEVICE_UNKNOWN
 **************************************************************/
MCLQ_DeviceType MCLQ_GetDeviceType( BYTE bFinsCode )
{
	MCLQ_DeviceType		ret;


	/* FINSの変数種別で処理分け */
	switch( bFinsCode ){
		case MCLQ_BIT_WORD_X:				/* 入力リレー(WORD) 		  */
		case MCLQ_BIT_X:					/* 入力リレー(BIT)			  */
		case MCLQ_BIT_WORD_Y:				/* 出力リレー(WORD) 		  */
		case MCLQ_BIT_Y:					/* 出力リレー(BIT)			  */
		case MCLQ_BIT_WORD_M:				/* 補助リレー(WORD)			  */
		case MCLQ_BIT_M:					/* 補助リレー(BIT)			  */
		case MCLQ_BIT_WORD_SM:				/* 特殊補助リレー(WORD)		  */
		case MCLQ_BIT_SM:					/* 特殊補助リレー(BIT)		  */
		case MCLQ_BIT_WORD_L:				/* ラッチリレー(WORD) 		  */
		case MCLQ_BIT_L:					/* ラッチリレー(BIT)		  */
		case MCLQ_BIT_WORD_S:				/* ステップリレー(WORD)		  */
		case MCLQ_BIT_S:					/* ステップリレー(BIT)		  */
		case MCLQ_BIT_WORD_V:				/* エッジリレー(WORD)		  */
		case MCLQ_BIT_V:					/* エッジリレー(BIT) 		  */
		case MCLQ_BIT_WORD_B:				/* リンクリレー(WORD)		  */
		case MCLQ_BIT_B:					/* リンクリレー(BIT)		  */
		case MCLQ_BIT_WORD_SB:				/* 特殊リンクリレー(WORD)	  */
		case MCLQ_BIT_SB:					/* 特殊リンクリレー(BIT)	  */
		case MCLQ_BIT_WORD_F:				/* アナンシェータ(WORD)		  */
		case MCLQ_BIT_F:					/* アナンシェータ(BIT) 		  */
		case MCLQ_BIT_WORD_TS:				/* タイマ接点(WORD)			  */
		case MCLQ_BIT_TS:					/* タイマ接点(BIT)			  */
		case MCLQ_BIT_WORD_TC:				/* タイマコイル(WORD) 		  */
		case MCLQ_BIT_TC:					/* タイマコイル(BIT)		  */
		case MCLQ_BIT_WORD_CS:				/* カウンタ接点(WORD)		  */
		case MCLQ_BIT_CS:					/* カウンタ接点(BIT)		  */
		case MCLQ_BIT_WORD_CC:				/* カウンタコイル(WORD)		  */
		case MCLQ_BIT_CC:					/* カウンタコイル(BIT)		  */
		case MCLQ_BIT_WORD_SS:				/* 積算タイマ接点(WORD) 	  */
		case MCLQ_BIT_SS:					/* 積算タイマ接点(BIT)		  */
		case MCLQ_BIT_WORD_SC:				/* 積算タイマコイル(WORD)	  */
		case MCLQ_BIT_SC:					/* 積算タイマコイル(BIT)	  */

			/* ビットデバイス */
			ret = MCLQ_DEVICE_BIT;
			break;

		case MCLQ_WORD_D:					/* データレジスタ(WORD)		  */
		case MCLQ_WORD_BIT_D:				/* データレジスタ(BIT)		  */
		case MCLQ_WORD_SD:					/* 特殊データレジスタ(WORD)	  */
		case MCLQ_WORD_BIT_SD:				/* 特殊データレジスタ(BIT)	  */
		case MCLQ_WORD_W:					/* リンクレジスタ(WORD)		  */
		case MCLQ_WORD_BIT_W:				/* リンクレジスタ(BIT)		  */
		case MCLQ_WORD_SW:					/* 特殊リンクレジスタ(WORD)	  */
		case MCLQ_WORD_BIT_SW:				/* 特殊リンクレジスタ(BIT)	  */
		case MCLQ_WORD_R:					/* ファイルレジスタ(WORD)	  */
		case MCLQ_WORD_BIT_R:				/* ファイルレジスタ(BIT)	  */
		case MCLQ_WORD_ExtR:				/* 拡張ファイルレジスタ(WORD) */
		case MCLQ_WORD_BIT_ExtR:			/* 拡張ファイルレジスタ(BIT)  */
		case MCLQ_WORD_TN:					/* タイマ現在値(WORD)		  */
		case MCLQ_WORD_CN:					/* カウンタ現在値(WORD)		  */
		case MCLQ_WORD_SN:					/* 積算タイマ現在値(WORD) 	  */

			/* ワードデバイス */
			ret = MCLQ_DEVICE_WORD;
			break;

		default:
			ret = MCLQ_DEVICE_UNKNOWN;
			break;
	}

	return( ret );
}

/*************************************************************
 *	FINSの変数種別からMCLQデバイスコードに変換
 *------------------------------------------------------------
 *	戻り値 : 正常 : デバイスコード
 *			 異常 : エラーコード ( -1 )
 **************************************************************/
BYTE MCLQ_GetDeviceCode( BYTE type )
{
	BYTE	byDeviceCode;		 /* デバイスコード */


	switch( type ){
		case MCLQ_BIT_WORD_X:				 /* 入力リレー(WORD)		   */
		case MCLQ_BIT_X:					 /* 入力リレー(BIT)			   */
			byDeviceCode = MCLQ_DEVCODE_X;	 /* 入力リレー				   */
			break;

		case MCLQ_BIT_WORD_Y:				 /* 出力リレー(WORD) 		   */
		case MCLQ_BIT_Y:					 /* 出力リレー(BIT)			   */
			byDeviceCode = MCLQ_DEVCODE_Y;	 /* 出力リレー				   */
			break;

		case MCLQ_BIT_WORD_M:				 /* 補助リレー(WORD)		   */
		case MCLQ_BIT_M:					 /* 補助リレー(BIT)			   */
			byDeviceCode = MCLQ_DEVCODE_M;	 /* 補助リレー				   */
			break;

		case MCLQ_BIT_WORD_SM:				 /* 特殊補助リレー(WORD)	   */
		case MCLQ_BIT_SM:					 /* 特殊補助リレー(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_SM;	 /* 特殊補助リレー			   */
			break;

		case MCLQ_BIT_WORD_L:				 /* ラッチリレー(WORD)		   */
		case MCLQ_BIT_L:					 /* ラッチリレー(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_L;	 /* ラッチリレー			   */
			break;

		case MCLQ_BIT_WORD_S:				 /* ステップリレー(WORD) 	   */
		case MCLQ_BIT_S:					 /* ステップリレー(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_S;	 /* ステップリレー			   */
			break;

		case MCLQ_BIT_WORD_V:				 /* エッジリレー(WORD)		   */
		case MCLQ_BIT_V:					 /* エッジリレー(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_V;	 /* エッジリレー			   */
			break;

		case MCLQ_BIT_WORD_B:				 /* リンクリレー(WORD)		   */
		case MCLQ_BIT_B:					 /* リンクリレー(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_B;	 /* リンクリレー			   */
			break;

		case MCLQ_BIT_WORD_SB:				 /* 特殊リンクリレー(WORD)	   */
		case MCLQ_BIT_SB:					 /* 特殊リンクリレー(BIT)	   */
			byDeviceCode = MCLQ_DEVCODE_SB;	 /* 特殊リンクリレー		   */
			break;

		case MCLQ_BIT_WORD_F:				 /* アナンシェータ(WORD) 	   */
		case MCLQ_BIT_F:					 /* アナンシェータ(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_F;	 /* アナンシェータ			   */
			break;

		case MCLQ_BIT_WORD_TS:				 /* タイマ接点(WORD)		   */
		case MCLQ_BIT_TS:					 /* タイマ接点(BIT)			   */
			byDeviceCode = MCLQ_DEVCODE_TS;	 /* タイマ接点				   */
			break;

		case MCLQ_BIT_WORD_TC:				 /* タイマコイル(WORD)		   */
		case MCLQ_BIT_TC:					 /* タイマコイル(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_TC;	 /* タイマコイル			   */
			break;

		case MCLQ_BIT_WORD_CS:				 /* カウンタ接点(WORD)		   */
		case MCLQ_BIT_CS:					 /* カウンタ接点(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_CS;	 /* カウンタ接点			   */
			break;

		case MCLQ_BIT_WORD_CC:				 /* カウンタコイル(WORD) 	   */
		case MCLQ_BIT_CC:					 /* カウンタコイル(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_CC;	 /* カウンタコイル			   */
			break;

		case MCLQ_BIT_WORD_SS:				 /* 積算タイマ接点(WORD)	   */
		case MCLQ_BIT_SS:					 /* 積算タイマ接点(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_SS;	 /* 積算タイマ接点			   */
			break;

		case MCLQ_BIT_WORD_SC:				 /* 積算タイマコイル(WORD)	   */
		case MCLQ_BIT_SC:					 /* 積算タイマコイル(BIT)	   */
			byDeviceCode = MCLQ_DEVCODE_SC;	 /* 積算タイマコイル		   */
			break;

		case MCLQ_WORD_D:					 /* データレジスタ(WORD)	   */
		case MCLQ_WORD_BIT_D:				 /* データレジスタ(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_D;	 /* データレジスタ			   */
			break;

		case MCLQ_WORD_SD:					 /* 特殊データレジスタ(WORD)   */
		case MCLQ_WORD_BIT_SD:				 /* 特殊データレジスタ(BIT)	   */
			byDeviceCode = MCLQ_DEVCODE_SD;	 /* 特殊データレジスタ		   */
			break;

		case MCLQ_WORD_W:					 /* リンクレジスタ(WORD) 	   */
		case MCLQ_WORD_BIT_W:				 /* リンクレジスタ(BIT)		   */
			byDeviceCode = MCLQ_DEVCODE_W;	 /* リンクレジスタ			   */
			break;

		case MCLQ_WORD_SW:					 /* 特殊リンクレジスタ(WORD)   */
		case MCLQ_WORD_BIT_SW:				 /* 特殊リンクレジスタ(BIT)	   */
			byDeviceCode = MCLQ_DEVCODE_SW;	 /* 特殊リンクレジスタ		   */
			break;

		case MCLQ_WORD_R:					 /* ファイルレジスタ(WORD)	   */
		case MCLQ_WORD_BIT_R:				 /* ファイルレジスタ(BIT)	   */
			byDeviceCode = MCLQ_DEVCODE_R;	 /* ファイルレジスタ		   */
			break;

		case MCLQ_WORD_ExtR:				 /* 拡張ファイルレジスタ(WORD) */
		case MCLQ_WORD_BIT_ExtR:			 /* 拡張ファイルレジスタ(BIT)  */
			byDeviceCode = MCLQ_DEVCODE_ExtR;/* 拡張ファイルレジスタ	   */
			break;

		case MCLQ_WORD_TN:					 /* タイマ現在値(WORD)		   */
			byDeviceCode = MCLQ_DEVCODE_TN;	 /* タイマ現在値			   */
			break;

		case MCLQ_WORD_CN:					 /* カウンタ現在値(WORD)	   */
			byDeviceCode = MCLQ_DEVCODE_CN;	 /* カウンタ現在値			   */
			break;

		case MCLQ_WORD_SN:					 /* 積算タイマ現在値(WORD)	   */
			byDeviceCode = MCLQ_DEVCODE_SN;	 /* 積算タイマ現在値		   */
			break;

		default:
			/* エラーコードを返す */
			byDeviceCode = -1;
			break;
		}


	return( byDeviceCode );
}

/*************************************************************
 *	ノードアドレスを取り出す
 *------------------------------------------------------------
 *	戻り値 : ノードアドレス
 **************************************************************/
BYTE MCLQ_GetNodeAddr( void )
{
	return	sd.finsCommand.head.finsPci.DA1;
}

/*************************************************************
 *	サム値算出
 *------------------------------------------------------------
 *	戻り値 : サム値(データの加算値)
 **************************************************************/
BYTE MCLQ_calc_Sum(
	BYTE	*msg, 				/* messageの開始位置	*/
	int		len 				/* サムチェックバイト数 */
	)
{
	int		i;					/* ループ変数		 */
	WORD	wSum = 0;			/* サム値計算用		 */
	BYTE	bySum =0;			/* 下位1バイトサム値 */


	for( i=0; i<len; i++ ){
		wSum +=(unsigned short)(msg[i]&0x00ff);
	}

	/* MCLQのサムチェックコードは下位1バイトを使用 */
	bySum = (BYTE)wSum;		/* 下位BYTE */

	return( bySum );
}

/*************************************************************
 * RUTからFINSコマンド受信時のデータ格納
 *------------------------------------------------------------
 *	戻り値 : 	受信完了   		 : 1
 *				受信未完了		 : 0
 *				エラーレスポンス : エラーコード
 **************************************************************/
DWORD MCLQ_RecvSerialData(
	pMultiMsg	pRecvMsg		/* RUTからのシリアル受信データ	*/
	)
{
	DWORD					dwMsgLen;			/* 受信データ格納位置						*/
	DWORD					dwRet = cRECV_NONE;	/* 戻り値									*/
	DWORD					dwIndex;			/* 受信Frameカレントインデックス			*/
	BOOL					bEnd;				/* 戻り値									*/


	/* 現在の受信コマンド長を取得 */
	dwMsgLen = pRecvMsg->msgLen;

	/* レスポンスの最短は20バイト */
	if( dwMsgLen >= sizeof(tMclQ_SerResCommonCommand)){
		/* 受信が完了したか末尾チェック */
		bEnd = MCLQ_CheckRecvData((int)pRecvMsg->msgLen, pRecvMsg->msg );
		if( bEnd ){
			/* １フレーム受信完了 */
			dwRet = cRECV_TERMINATOR;

			/* メッセージをframeに分割する */
			dwIndex  = pRecvMsg->frameCount;
			memcpy( &pRecvMsg->frame[dwIndex], pRecvMsg->msg, (int)dwMsgLen );
			pRecvMsg->frameLen[dwIndex] = dwMsgLen;
			pRecvMsg->frameCount++;

			/* メッセージエリアの初期化 */
			memset((BYTE *)pRecvMsg->msg, 0, pRecvMsg->msgLen );
			pRecvMsg->msgLen = 0;
		}
		else{
			/* 受信未完了 */
		}
	}
	else{
		/* 20バイト受信していない → 受信未完了 */
	}

	return( dwRet );

}

/*************************************************************
 *	Serialデータの受信完了チェック
 *------------------------------------------------------------
 *	戻り値 : 	受信完了   : TRUE
 *				受信未完了 : FALSE
 *------------------------------------------------------------
 *	補足説明：DLE,ETX,サムチェックコードを受信完了チェックの対象とする
 **************************************************************/
BOOL MCLQ_CheckRecvData(
	int			iLength,		/* 受信データ長 */
	BYTE		*msg			/* 受信データ	*/
	)
{
	BYTE					tail[4];			/* DLE,ETX,BCC/CRC				  */
	int						iCount;				/* Forループ用					  */
	int						iDLECnt = 0;		/* 連続した"0x10"の個数カウント用 */
	BOOL					bRet	= FALSE;	/* 戻り値						  */


	/* コマンド後ろ4BYTEを取り出す */
	memcpy( tail, &(msg[iLength - 4]), sizeof(BYTE)*4 );

	/* 末尾がDLE=0x10,ETX=0x03,サム値だった場合 */
	if((tail[0] == MCLQ_DLE_CODE) && (tail[1] == MCLQ_ETX_CODE)){
		/* 末尾ETXより前部分のコマンド中にある連続したDEL"0x10"をカウントする */
		for( iCount = 0; iCount <= iLength - 3; iCount++ ){
			/* DLE or DLE同様コマンドの場合 */
			if( msg[iCount] == MCLQ_DLE_CODE ){
				/* インクリメント */
				iDLECnt++;
			}
			/* ETX or ETX同様コマンドの場合 */
			else if( msg[iCount] == MCLQ_ETX_CODE ){
				/* 末尾のETXの場合 */
				if( iCount == iLength - 3 ){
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

		/* カウントが奇数か偶数か */
		if( iDLECnt != 0 ){
			/* 2で割った余りがゼロでない→奇数の場合 */
			if( iDLECnt%2 != 0 ){
				/* DEL,ETXを含む4BYTEが末尾に見つかった場合、受信完了とする */
				bRet = TRUE;
			}
		}
	}
	else{
		/* 受信未完了 */
		return( bRet );
	}

	return( bRet );
}

/*************************************************************
 *	受信コマンドチェック
 *------------------------------------------------------------
 *	戻り値 : 	サム値が一致		: 正常コード
 *				サム値が不一致		: エラーコード
 **************************************************************/
DWORD MCLQ_CheckResponse( 
	pMultiMsg	pRecvMsg		/* RUTからの受信コマンド	   */
	)
{
	DWORD						dwRecvIndex;	/* 受信Frameカレントインデックス */
	DWORD						dwRecvLen;		/* 受信バイト数					 */
	BYTE						bySUM;			/* サム値						 */
	BYTE						bysum;			/* サム値 						 */
	BYTE						tail[4];		/* DLE,ETX,SUM					 */
	int							iCut;			/* 受信コマンド内にDLEと同値がある数 */
	WORD						wResCode;		/* レスポンスコード				 */


	/* 受信Frameカレントインデックス取得 */
	dwRecvIndex = pRecvMsg->frameIndex;
	/* 受信バイト数の取得 */
	dwRecvLen = pRecvMsg->frameLen[dwRecvIndex];

	/* 末尾4BYTEを取り出す */
	memcpy( tail, &(pRecvMsg->frame[dwRecvIndex][dwRecvLen - 4]), sizeof(BYTE)*4 );

	/* データバイト数からDLE手前までのコマンド内に含まれる$10コードを1byte削除 */
	/* また、レスポンスコマンド内にDLE($10),STX($02)が見つかった時の処理	   */
	iCut = MCLQ_delDLECmd( &pRecvMsg->frame[dwRecvIndex][2], (int)dwRecvLen - 6 );

	/* シリアルレスポンスコマンド長 = 受信バイト数 - DLEと同値が見つかった数(iCut) */
	dwRecvLen -= iCut;

	/* 取り出した末尾データを格納 */
	pRecvMsg->frame[dwRecvIndex][dwRecvLen - 4] = tail[0];
	pRecvMsg->frame[dwRecvIndex][dwRecvLen - 3] = tail[1];
	pRecvMsg->frame[dwRecvIndex][dwRecvLen - 2] = tail[2];
	pRecvMsg->frame[dwRecvIndex][dwRecvLen - 1] = tail[3];

	/* 終了コード/エラーコードを取り出す */
	wResCode = (WORD)MAKESHORT(pRecvMsg->frame[dwRecvIndex][15], pRecvMsg->frame[dwRecvIndex][14]);
	if( wResCode != 0x0000 ){
		return( MCLQ_SerialtoFinsEndCode( wResCode ));
	}
	else{	/* サム値算出 */
		bySUM = MCLQ_calc_Sum(&pRecvMsg->frame[dwRecvIndex][2], (int)dwRecvLen - 6 );

		/* 受信したコマンドに付与されているSUM(後ろ2BYTE)をアスキーからバイナリに変換 */
		bysum = ASCtoBIN( pRecvMsg->frame[dwRecvIndex][dwRecvLen - 2], pRecvMsg->frame[dwRecvIndex][dwRecvLen - 1] );

		/* SUMが一致しているかチェック */
		if( bySUM == bysum ){
			/* レスポンスのフレーム長チェック */
			short len = MAKESHORT(pRecvMsg->frame[dwRecvIndex][3], pRecvMsg->frame[dwRecvIndex][2]);
			/* 受信したフレーム長から8byte（コマンドヘッダ4byte＋ターミネーター（チェックサム）4byte）
			を引いた数がレスポンスコード内のデータ長（len）と一致していなければエラー */
			if (dwRecvLen - 8 != len) {
				return( mMakeFinishCode(MRES_UNIT_ERR, SRES_CHK_ERR));
			}
			return( mMakeFinishCode(MRES_OK, SRES_OK));
		}
		else{	/* サムチェックエラー : 0x2502*/
			return( mMakeFinishCode(MRES_UNIT_ERR, SRES_CHK_ERR));
		}
	}
}

/*************************************************************
 *	MCLQエラーコードをFINS終了コードに変換する
 *------------------------------------------------------------
 *	戻り値 : FINS終了コード
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
DWORD MCLQ_SerialtoFinsEndCode(
	WORD	wErrCode				/* MCLQのエラーコード */
	)
{
	BYTE	byMRES;		/* FINSのMRES 	*/
	BYTE	bySRES;		/* FINSのSRES 	*/
	DWORD	dwRet;		/* 戻り値		*/


	switch( wErrCode ){
		case 0x4000:	/* サムエラー		  */
			byMRES = MRES_NO_MATCH;		bySRES = SRES_FOR_EXEC;		/* 0x2201 */
			break;

		case 0x4001:
		case 0x4002:
		case 0x4003:	/* プロトコルエラー	  */
			byMRES = MRES_NO_MATCH;		bySRES = SRES_FOR_STOP;		/* 0x2202 */
			break;

		case 0x4030:
		case 0x4032:	/* チャネルエラー	  */
			byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE1;	/* 0x2203 */
			break;

		case 0x4031:	/* チャネル番号エラー */
			byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE2;	/* 0x2204 */
			break;

		case 0x4A02:	/* PC番号エラー		  */
			byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE3;	/* 0x2205 */
			break;

		case 0x7F22:	/* 未定義コマンド	  */
			byMRES = MRES_NO_DEF_ERR;	bySRES = SRES_NO_DEF_COM;	/* 0x0401 */
			break;

		case 0x7155:	/* モニタ未登録	  */
			byMRES = MRES_DIS_READ;	bySRES = SRES_NO_TBL;	/* 0x2003 */
			break;

		default:		/* その他 */
			byMRES = MRES_NO_MATCH;
			bySRES = SRES_INACT_STATE;								/* 0x2208 */
			break;
	}

	/* 終了コード生成	*/
	dwRet = mMakeFinishCode(byMRES, bySRES);

	return( dwRet );

}

/*************************************************************
 *	コマンド内に含まれるDLE($10)コードを1byte削除
 *	また、コマンド内にDLE($10),STX($02)が見つかった時の処理
 *------------------------------------------------------------
 *	戻り値 : バッファを詰めた分のバイト数
 *------------------------------------------------------------
 *	補足説明：
 **************************************************************/
int MCLQ_delDLECmd(
	BYTE	*data,
	int		iSize
	)
{
	int		iSkip = 0;		/* 戻り値	*/
	int		iLoop = 0;		/* loop用	*/


	/* コマンドを舐める */
	for( iLoop = 0; iLoop < iSize; ){
		/* DLE($10)と同値のコマンドがHITした場合 */
		if( data[iLoop] == 0x10 ){
			if( data[iLoop+1] == 0x10 ){
				/* 1バイト前に詰める($10を削除) */
				memmove( &(data[iLoop+1]), &(data[iLoop+2]), iSize-iLoop-2 );
				/* 削除した分、LOOP回数をカット */
				iSize--;
				/* HITした数をカウント */
				iSkip++;
			}
			else if( data[iLoop+1] == 0x02 ){
				/* レスポンスを2つ受信している可能性がある */
				/* $10$02以降の受信データをバッファの最初まで詰める */
				memmove( data, &(data[iLoop+2]), iSize-iLoop-2 );
				/* 削除した分、LOOP回数をカット */
				iSize -= (iLoop + 2);
				/* 詰めたバイト数をカウント */
				iSkip += (iLoop + 2);
				/* LOOPカウンタをリセットする */
				iLoop = 0;

				continue;
			}
		}
		else{
			/* 無処理 */
		}

		/* LOOPカウンタをインクリメントする */
		iLoop++;
	}


	return( iSkip );
}

