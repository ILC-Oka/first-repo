/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <errno.h>
#include <stddef.h>
//#include <sysglob.h>
#include <string.h>
#include <sys/types.h>
#include <time.h>	/*CLOCKS_PER_SEC*/
#include <sys/time.h>	/*gettimeofday()*/

#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>

#include "HlkUnit.h"
#include "NspCommon.h"
#include "HlkCommon.h"
#include "errmsg.h"
#include "c_conv.h"
#include "fa_conv.h"

/* GetSendSerialData()の戻り値 */
enum{
	cSEND_NONE,				/* 0: 送信バッファになにもない */
	cSEND_DELIMITER,		// 1
	cSEND_TERMINATOR,		// 2
	cSEND_ABORT,			// 3
	cRECV_DELIMITER,		// 4
	cRECV_TERMINATOR		// 5
};

/* SwayTransaction()の状態番号 */
enum{
	M_INITIAL,			//ユニット起動・RUT接続・RUT設定

	M_RECV_FINS,		//FINSコマンド受信 (内部宛はこの中でFINS応答し状態維持)
	M_CONV_SERIAL,		//FINSコマンド->Syswayコマンド

	M_SEND_SERIAL,		//Syswayコマンド送信
	M_RECV_DELIMITER,	//Syswayコマンド送信：マルチフレームの途中フレーム送信後のデリミタ受信

	M_RECV_SERIAL,		//Syswayレスポンス受信

	M_ABORT,			//Sysway：アボートコマンド送信(FINSレスポンス要)
	M_ERR_ABORT,		//Sysway：アボートコマンド送信(FINSレスポンス不要)

	M_CONV_FINS,		//Syswayレスポンス->FINSレスポンス
	M_SEND_FINS,		//FINSレスポンス送信

	M_TERMINATE,		//ユニット終了
	M_END				//終了
};

extern pUnitLocalInfo	ld;		/* ユニット情報 */
extern pUnitSharedInfo	sd;

#define C_FINS_REQRSP	 C_FINS_PCI_ICF_USE_BRIDGE
#define C_FINS_NO_RSP	(C_FINS_PCI_ICF_USE_BRIDGE|C_FINS_PCI_ICF_NO_ACK_RESPONSE)

//----------------------------------

extern	int rut_start(int nNo, int spd, int daw, int stw, int par );
extern	int rut_comm_close(void);
extern	void wait_ms(int msec);
extern	void rut_rFlush(void);
extern	int rut_recvT(int usec);
extern	int rut_send(char* ptr, int len);
extern	char* rut_rbuf(void);


//----------------------------------

BYTE WINAPI FgwSysway_calcFcs(BYTE* data, DWORD sizeofByte)
{
	BYTE	fcs = 0;
	while( sizeofByte-- ){
		fcs ^= *data++;
	}

	return	fcs;
}

DWORD getTicks(void)
{
	DWORD	ticks;
	struct timeval now;
	gettimeofday(&now, NULL);

	now.tv_sec &= 0xFFFF;
	now.tv_usec /= 1000;

	ticks = (now.tv_sec * 1000) + now.tv_usec;

	return	ticks;
}

int checkTicks(DWORD old, DWORD now, DWORD diff)
{
	long	tc;

	if ( now < old ){
		tc = old - now;
		tc %= 100000000L;
	}else{
		tc = now - old;
	}

	return ( tc >= diff );
}

/***********************************************************************
 * RUTからFINSコマンド受信時のデータ格納
 *------------------------------------------------------------
 *	戻り値 : 受信データの末端が何であるか
 *         : デリミタ(cRECV_DERIMITOR)
 *         : ターミネータ(cRECV_TERMINATOR)
 *         : それ以外(0)
 ***********************************************************************/
static DWORD HLK_RecvSerialData( void )
{
	DWORD	dwIndex;
	DWORD	dwMsgLen;
	BYTE*	pMsg;
	DWORD	dwRet = 0;

	/* 受信データ格納位置の取得 */
	dwMsgLen = ComResBuf.serialResponse.msgLen;
	if ( dwMsgLen < 2 ){
		DBG_PRINT2("HLK_RecvSerialData:%d<2\n", dwMsgLen);
		return dwRet;
	}

	/* データ最終文字の確認 */
	pMsg = &ComResBuf.serialResponse.msg[dwMsgLen-1];
	if ( *pMsg == cDelimiter ){
		if(*(pMsg - 1 ) != cTerminater){	/* '*'がない場合、デリミタと判断 */
			dwRet = cRECV_DELIMITER;
			DBG_PRINT("_DLM\n");
		} else {							/* '*'がある場合、ターミネータと判断 */
			dwRet = cRECV_TERMINATOR;
			DBG_PRINT("_TRM\n");
		}
	}else{
			DBG_PRINT3("_YET[%02x:%02x]\n", *(pMsg-1), *pMsg );
	}

	if ( dwRet ){
		/* デリミタ or ターミネータの場合 */
		/* メッセージをframeに分割する		*/
		dwIndex = ComResBuf.serialResponse.frameCount;
		memcpy( &ComResBuf.serialResponse.frame[dwIndex], ComResBuf.serialResponse.msg, (int)dwMsgLen );
		ComResBuf.serialResponse.frameLen[dwIndex] = dwMsgLen;
		ComResBuf.serialResponse.frameCount++;
		/* メッセージエリアの初期化 */
		memset( (BYTE *)ComResBuf.serialResponse.msg, 0, ComResBuf.serialResponse.msgLen );
		ComResBuf.serialResponse.msgLen = 0;
	}

	return dwRet;
}

/****************************************************************************/
/*	Abortコマンド後のウェイト												*/
/****************************************************************************/
static void SleepForAbort(	DWORD timeoutMiliseconds	)
{
	wait_ms( timeoutMiliseconds );
}

EXPORT DWORD C_SerialtoFINS2301(void);

/****************************************************************************/
/*	RUTへの送信データ取得関数												*/
/****************************************************************************/
static DWORD GetSendSerialData(	BYTE**	sendData,	size_t*	size	)
{
	DWORD	index;
	DWORD	dwRet;

	index = ComResBuf.serialCommand.frameIndex;
	if(index < ComResBuf.serialCommand.frameCount){

		*size     = ComResBuf.serialCommand.frameLen[index];
		*sendData = ComResBuf.serialCommand.frame[index];

		if((*sendData)[*size - 2] != cTerminater){
			DBG_PRINT2("GetSS(%d)DLM\n",index);
			dwRet = cSEND_DELIMITER;
		} else {
			DBG_PRINT2("GetSS(%d)TRM\n",index);
			dwRet = cSEND_TERMINATOR;

			/* アボートコマンドの確認 */
			if( memcmp(&(*sendData)[3], "XZ", 2) == 0 ){
				DBG_PRINT("GetSS()ABORT\n");
				dwRet = cSEND_ABORT;
			}
		}
	} else {
		DBG_PRINT2("GetSS(%d)NON\n",index);
		*sendData = NULL;
		*size = 0;
		dwRet = cSEND_NONE;
	}

	return dwRet;
}

/****************************************************************************/
/*	アボートコマンド作成関数												*/
/****************************************************************************/
static void MakeAbortCommand(	char*	sendData,	size_t*	size	)
{
	pHlkHead	Errframe;
	pHlkHead	Newframe;
	char*		pSerialData;
	char		byFCS;

	Errframe = (pHlkHead)(ComResBuf.serialCommand.frame[ ComResBuf.serialCommand.frameIndex ]);
	Newframe = (pHlkHead)sendData;

	/* XZコマンド(アボート)の格納 */
	memcpy( Newframe, Errframe, sizeof(tHlkHead));
	memcpy( Newframe->HEAD, "XZ", 2);
	pSerialData = sendData + sizeof(tHlkHead);

	/* FCSデータの格納 */
	byFCS = FgwSysway_calcFcs((BYTE *)sendData, sizeof(tHlkHead));
	putHex2( (BYTE *)pSerialData, byFCS );
	pSerialData += 2;

	/* ターミネータ格納 */
	*pSerialData++ = cTerminater;
	*pSerialData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	*size = sizeof(tHlkHead) + 4;
}



/****************************************************************************/
/*	モニタモード切換コマンド作成関数										*/
/****************************************************************************/
static void MakeSCMONCommand( void )
{
	pHlkHead	pHead; 			/* Cモードコマンドバッファ(ヘッダ部)	*/
	BYTE*		pData;			/* Cモードコマンドバッファのポインタ	*/
	WORD		wFCSData;		/* FCSデータ 		*/

	/* ＠、号機No.の格納 */
	pHead = (pHlkHead)ComResBuf.serialCommand.msg;
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki );

	/* SCコマンド(ステータス書込)の格納 */
	pHead->HEAD[0] = 'S';
	pHead->HEAD[1] = 'C';

	/* モードデータの格納 */
	pData = ComResBuf.serialCommand.msg + sizeof( tHlkHead );
	*pData++ = '0';
	*pData++ = HLK_MONITOR_MODE;

	/* データ長の格納 */
	ComResBuf.serialCommand.msgLen = sizeof( tHlkHead ) + 2;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( ComResBuf.serialCommand.msg, ComResBuf.serialCommand.msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータ格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	ComResBuf.serialCommand.msgLen += 4;
	WriteSendSerialData();
}


/****************************************************************************/
/*	Sway_SendDelimiter(デリミタコード送信(to RUT))							*/
/****************************************************************************/
static void Sway_SendDelimiter( void ){
	char	cDelim[1] = { cDelimiter };

	/* デリミタの送信 */
	rut_send( cDelim, 1 );
}

/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

/****************************************************************************
 *	Sway_Initial(Sway初期化処理)
 ****************************************************************************/
static WORD Sway_Initial( void ){
	/* 次状態(RUT接続処理)へ遷移 */
	_FgwLogRepo1( LOG_INFO, InfoStartReceiver, ld->cUnitProcName );
	//always connected directry to COMM port
	DBG_PRINT( "HLK: rut_start()\n" );
	rut_start( sd->nDeviceNo, 
				sd->ComStat.baudRate,
				sd->ComStat.dataBits,
				sd->ComStat.stopBits,
				sd->ComStat.parity
	);
	return	M_RECV_FINS;
}

/****************************************************************************/
/*	Sway_Terminate(SWAY終了処理)											*/
/****************************************************************************/
static WORD Sway_Terminate( void ){
	/* 終了状態へ遷移 */
	_FgwLogRepo1(  LOG_INFO, InfoDisconnectRut, ld->cUnitProcName );
	rut_comm_close();
	return M_END;
}

/****************************************************************************/
/*	Sway_RecvFins(Fins送信(from App))										*/
/****************************************************************************/
static WORD Sway_RecvFins( void ){
	WORD	wNextMode;
	DWORD	dwEvent;

	/* アプリケーションからのコマンド受信 */
	dwEvent = RecvCommandFromApp();

	if (cEVENT_OTHER_COMMAND == dwEvent ) {	/* 他宛てコマンド */
		_FgwLogRepo1(  LOG_INFO, InfoRecvFins, ld->cUnitProcName );
		/* 次状態(正常により上位リンクコマンドへの変換)へ遷移 */
		wNextMode = M_CONV_SERIAL;
		DBG_PRINT("Sway_RecvFins: M_CONV_SERIAL\n");
	}else if ( cEVENT_RECV_SIGNAL == dwEvent ){	/* シグナル受信 */
		/* 次状態(異常によりRUT切断処理)へ遷移 */
		wNextMode = M_TERMINATE;
		DBG_PRINT("Sway_RecvFins: M_TERMINATE\n");
	}else{
		wNextMode = M_RECV_FINS;
	}

	return wNextMode;
}

/****************************************************************************/
/*	Sway_ConvFins(Finsに変換)												*/
/****************************************************************************/
static WORD Sway_ConvFins( void ){
	WORD	dwRet = 0;

	/* シリアルからFINSへの変換 */
	if ( ComResBuf.nodep->protocol == PROTOTYPE_SYSWAY_NUM ){
		dwRet = C_SerialtoFINS();
	}else if ( ComResBuf.nodep->protocol == PROTOTYPE_SYSWAYCV_NUM ){
		dwRet = FA_SerialtoFINS();
	}

	if ( dwRet == mMakeFinishCode(MRES_NO_MATCH,SRES_DIFF_MODE4) ){
		pHlkHead	pHead = (pHlkHead)(ComResBuf.serialCommand.frame[0]);

		_FgwLogRepo( LOG_INFO, InfoModeToMonitor );
		if ( (pHead->HEAD[0] != 'S') || (pHead->HEAD[1] != 'C') ){
			/* まだRUN→MON切換のリトライ処理をしてないなら、モード切換コマンドをフレーム０に挿入 */
			DBG_PRINT("Sway_ConvFins: 3\n");

			/* 2301コマンド処理時のフレーム１のCH書込コマンドは、CH読出のレスポンス受信時に再作成するので、廃棄 */

			/* フレーム０のコマンドをフレーム１に移動 */
			memcpy( ComResBuf.serialCommand.frame[1], ComResBuf.serialCommand.frame[0], cFINSMSG_SIZE );
			ComResBuf.serialCommand.frameLen[1] = ComResBuf.serialCommand.frameLen[0];

			/* フレーム０にモニタモード切替コマンドを作成 */
			ComResBuf.serialCommand.frameCount = 0;
			MakeSCMONCommand();
			ComResBuf.serialCommand.frameCount = 2;
			ComResBuf.serialCommand.frameIndex = 0;
			ComResBuf.serialResponse.frameCount = 0;
			ComResBuf.serialResponse.frameIndex = 0;

			/* RUT送信に遷移する */
			return M_SEND_SERIAL;
		}
	}

	// コマンド５回目で死亡する問題への対策
	ComResBuf.serialCommand.frameIndex = 0;
	ComResBuf.serialResponse.frameIndex = 0;

	/* FINSヘッダ生成 */
	MakeResponseHeader( &ComResBuf.finsCommand, &ComResBuf.finsResponse, dwRet );

	/* 次状態(Fins送信(to App))へ遷移 */
	return M_SEND_FINS;
}

/****************************************************************************/
/*	Sway_ConvSerial(上位リンクコマンドに変換)								*/
/****************************************************************************/
static WORD Sway_ConvSerial( void ){
	WORD	dwRet;

	/* FINSコマンドから上位リンクコマンドへの変換 */
	if ( ComResBuf.nodep->protocol == PROTOTYPE_SYSWAY_NUM ){
		dwRet = C_FINStoSerial();
	}else if ( ComResBuf.nodep->protocol == PROTOTYPE_SYSWAYCV_NUM ) {
		dwRet = FA_FINStoSerial();
	}

	if(dwRet != 0){
		/* dwRetにエラーレスポンス用の終了コードが格納されている */
		MakeResponseHeader( &ComResBuf.finsCommand,  &ComResBuf.finsResponse, dwRet );
		if ( dwRet == 0x8080 ){
			/* Sysway-CVで0x0111コマンドの場合は正常レスポンスを返す */
		}

		/* 次状態(異常によりFINS送信(to App))へ遷移 */
		return	M_SEND_FINS;
	}

	_FgwLogRepo1(  LOG_INFO, InfoConvFinsToSerial, ld->cUnitProcName );
	/* 次状態(正常により上位リンクコマンドを送信(to RUT))へ遷移 */
	return	M_SEND_SERIAL;
}

/****************************************************************************/
/*	Sway_SendSerial(上位リンクコマンド送信(to RUT))							*/
/****************************************************************************/
static WORD Sway_SendSerial( void ){
	WORD	wNextMode;
	WORD	dwRet;
	BYTE*	sendData;
	size_t	size;

	/* 次の送信データを取得する。 */
	dwRet = GetSendSerialData( &sendData, &size);	
	if ( sendData ){
		DBG_PRINT5( "GetSS()[%c%c]sz=%3d dwRet=%2d\n", sendData[3], sendData[4], size, dwRet );
	}else{
		DBG_PRINT2( "GetSS()=%d\n", dwRet );
	}

	// flush a receive buffer before sending a command
	rut_rFlush();

	/* 送信するデータに応じた次の状態を決定する。 */
	switch(dwRet){
	case cSEND_DELIMITER:
		/* 終端がデリミタのデータを送信 */
		rut_send( (char*)sendData, size );
		_FgwLogRepo1(  LOG_INFO, InfoSendDelimiter, ld->cUnitProcName );
		/* 外部へのコマンド発行時のTicksを更新 */
		sd->startTicks = getTicks();
		/* デリミタコード受信(from RUT)へ遷移 */
		wNextMode = M_RECV_DELIMITER;
		break;

	case cSEND_TERMINATOR:
		/* 終端がターミネータのデータ(アボートを除く)を送信 */
		rut_send( (char*)sendData, size );
		_FgwLogRepo1(  LOG_INFO, InfoSendSerial, ld->cUnitProcName );
		/* 外部へのコマンド発行時のTicksを更新 */
		sd->startTicks = getTicks();
		/* 次状態(上位リンクレスポンス受信(from RUT))へ遷移 */
		wNextMode = M_RECV_SERIAL;
		break;

	case cSEND_ABORT:
		/* アボートのデータを送信のため別状態へ遷移 */
		/* アボート送信(to RUT)へ遷移 */
		wNextMode = M_ABORT;
		break;

	case cSEND_NONE:
	default:
		/* 送信/受信を繰返し、送信データが存在しないため、	*/
		/* 既にレスポンスがある状態に遷移している			*/

		if ( ! ComResBuf.serialResponse.frameCount ){
			/* 2301の複数書込要素の２回目以降のコマンド送信前エラー対応 */
			/* その書込要素に対しては送受信していない状態で、ここに来る */

			/* FINS送信(to App)へ遷移 */
			wNextMode = M_SEND_FINS;
		}else{
			/* FINS変換へ遷移 */
			wNextMode = M_CONV_FINS;
		}
		break;
	}

	return wNextMode;
}

/****************************************************************************/
/*	Sway_RecvDelimiter(デリミタコード受信(from RUT))						*/
/****************************************************************************/
static WORD Sway_RecvDelimiter( void ){
	WORD	wNextMode;
	int		len;

	/* RUTからのデリミタ受信(CRコード１文字だけのはず) */
	len = rut_recvT( 30000 );
	if ( len > 0 ){
		int		i;
		char*	p = rut_rbuf();
		for ( i = 0; i < len; i++ ){
			if ( *p == cDelimiter ){
				len = -1;
			}
		}

		rut_rFlush();

		if ( len < 0 ){
			/* 次フレームへ */
			(ComResBuf.serialCommand.frameIndex)++;

			/* 次状態(上位リンクコマンド送信(to RUT))へ遷移 */
			wNextMode = M_SEND_SERIAL;
		}else{
			/* 受け取った電文にデリミタが無かったので受け取るまで状態維持 */
			wNextMode = M_RECV_DELIMITER;
		}
	}else{
		{
			DWORD	now = getTicks();
			if ( checkTicks( sd->startTicks, now, sd->timeOut ) ){
				DBG_PRINT1("Sway_RecvDelimiter: timeout!\n");
				return M_ERR_ABORT;
			}
		}

		//タイムアウトまでは待つ
		wNextMode = M_RECV_DELIMITER;
	}

	return wNextMode;
}

/****************************************************************************/
/*	Sway_RecvSerial(上位リンクレスポンス受信(from RUT))						*/
/****************************************************************************/
static WORD Sway_RecvSerial( void ){
	DWORD	dwRet;
	long	lRet;
	int		len;
	WORD	wNextMode;

	/* 状態遷移の初期化 */
	wNextMode = M_RECV_SERIAL;

	/* RUTからのレスポンス受信 */
	len = rut_recvT( 30000 );
	if ( len > 0 ){
		WriteRecvSerialData( (BYTE*)rut_rbuf(), len );
		rut_rFlush();
	}

	{
		DWORD	now = getTicks();
		if ( checkTicks( sd->startTicks, now, sd->timeOut ) ){
			DBG_PRINT1("Sway_RecvSerial: timeout!\n");
			return M_ERR_ABORT;
		}
	}

	_FgwLogRepo1(  LOG_INFO, InfoRecvSerial, ld->cUnitProcName );

	dwRet = HLK_RecvSerialData();

	switch(dwRet){
	case cRECV_DELIMITER:
		/* 終端がデリミタのデータを受信 */
		/* 次状態(デリミタコード送信(to RUT))へ遷移 */
		Sway_SendDelimiter();
		wNextMode = M_RECV_SERIAL;
		break;

	case cRECV_TERMINATOR:	/* ターミネータ受信 */
		/* 終端がターミネータのデータを受信 */
		if ( ComResBuf.nodep->protocol == PROTOTYPE_SYSWAY_NUM ){
			lRet = C_CheckResponse();
		}else if ( ComResBuf.nodep->protocol == PROTOTYPE_SYSWAYCV_NUM ){
			lRet = FA_CheckResponse();
		}

		if(lRet == 0){
			/* 正常に受信を完了したため、次フレームへ */
			(ComResBuf.serialCommand.frameIndex)++;

			/* 次状態(上位リンクコマンド送信(to RUT))へ遷移 */
			if ( (ComResBuf.finsCommand.data[0] == 0x23) && (ComResBuf.finsCommand.data[1] == 0x01) ){
				/* 2301コマンドの場合は２個目のコマンドフレームのコマンドに対するレスポンスで３個目のコマンドを作成 */
				DBG_PRINT3( "2301cmd:frameIndex=%d/%d\n", ComResBuf.serialCommand.frameIndex, ComResBuf.serialCommand.frameCount );
				dwRet = C_SerialtoFINS2301();
				if ( dwRet ){
					/* FINSヘッダ生成 */
					MakeResponseHeader( &ComResBuf.finsCommand,  &ComResBuf.finsResponse, dwRet );
					return	M_SEND_FINS;
				}
			}
			wNextMode = M_SEND_SERIAL;
		} else if ( lRet == -3 ){
			/* コマンド未定義異常をAppに通知 */
			MakeResponseHeader( &ComResBuf.finsCommand,
								&ComResBuf.finsResponse,
								mMakeFinishCode( MRES_NO_DEF_ERR, SRES_NO_DEF_COM ) );
			/* 次状態(Fins送信(to App))へ遷移 */
			wNextMode = M_SEND_FINS;
		} else if ( lRet == -2 ) {
			/* 不正コマンド(FCSエラー)を受信した */
			/* 次状態(エラー時アボート送信(to RUT))へ遷移 */
			wNextMode = M_ERR_ABORT;
		}else{
			/* lRet == -1の場合 */
			/* @00 部分が無い or 送信したコマンドと異なるレスポンス */
			/* 自発行コマンドのレスポンスを待つため、状態維持 */
		}
		break;

	default:
		break;
	}

	return wNextMode;
}

/****************************************************************************/
/*	Sway_SendFins(Fins送信(to App))											*/
/****************************************************************************/
static WORD Sway_SendFins( void ){
	int		nRet;

	/* アプリケーションへのレスポンス送信 */
	nRet = SendResponseToApp();
	if ( nRet < 0 ){
		/* 次状態(異常においてもFins受信(from App))へ遷移 */
		_FgwLogRepo1(  LOG_WARNING, WarnResponseFinsSend, ld->cUnitProcName );
	}else{
		/* 次状態(Fins受信(from App))へ遷移 */
		_FgwLogRepo1(  LOG_INFO, InfoSendFins, ld->cUnitProcName );
	}

	return M_RECV_FINS;
}

/****************************************************************************/
/*	Sway_Abort(アボート送信(to RUT))										*/
/****************************************************************************/
static WORD Sway_Abort( void ){
	char	sendData[cABORTCMND_SIZE];
	size_t	size;

	/* アボートコマンド送信 */
	MakeAbortCommand( sendData, &size);
	if ( size ){
		rut_send( sendData, size );
	}

	/* アボート送信後、200ms待つ必要あり */
	SleepForAbort(200);

	ClearConvertBuffer( cALL_BACKUP );
	SetDuringSend( FALSE );

	/* 次状態(Fins受信(from App))へ遷移 */
	return M_RECV_FINS;
}

/****************************************************************************/
/*	Sway_ErrAbort(エラー時アボート送信(to RUT))								*/
/****************************************************************************/
static WORD Sway_ErrAbort( void ){
	DWORD	wNextMode;
	char	sendData[cABORTCMND_SIZE];
	size_t	size;

	/* 状態遷移の初期化 */
	wNextMode = sd->nspMode;

	/* アボートコマンド送信 */
	MakeAbortCommand( sendData, &size );
	if ( size ){
		rut_send( sendData, size );
	}

	/* アボート送信後、200ms待つ必要あり */
	SleepForAbort(200);

	if(sd->retryCnt >= sd->retryMax){
		_FgwLogRepo2(  LOG_WARNING, WarnRetryOver, ld->cUnitProcName , sd->retryCnt );
		/* レスポンスタイムアウトをAppに通知 */
		MakeResponseHeader( &ComResBuf.finsCommand,
							&ComResBuf.finsResponse,
							mMakeFinishCode( MRES_OTHER_ERR, SRES_RES_TOUT ) ); /* 0205 */
		/* 次状態(Fins送信(to App))へ遷移 */
		wNextMode = M_SEND_FINS;
	} else {
		/* リトライ回数のインクリメント */
		sd->retryCnt++;
		/* 途中までの受信データが残る可能性があるため、シリアルからの受信バッファをクリア */
		ClearConvertBuffer( cSERIALRESPONSE_BACKUP );

		/* 外部へのコマンド発行時のTicksを更新 */
		sd->startTicks = getTicks();

		/* 次状態(上位リンクコマンド送信(to RUT))へ遷移 */
		wNextMode = M_SEND_SERIAL;
	}

	return wNextMode;
}



/****************************************************************************/
/*	SWAY transaction														*/
/****************************************************************************/
typedef struct {
	WORD	(*func)( void );
} tFuncTable, *pFuncTable;

static	tFuncTable	gFuncTable[M_END+1] = {
	//開始処理
	{ Sway_Initial			},	/* 00:M_INITIAL,		Sway初期化処理						*/

	//FINS受信
	{ Sway_RecvFins			},	/* 01:M_RECV_FINS,		Fins受信(from App)					*/
	{ Sway_ConvSerial		},	/* 02:M_CONV_SERIAL,	FINS->Sysway コマンド変換			*/

	//Syswayコマンド送信
	{ Sway_SendSerial		},	/* 03:M_SEND_SERIAL,	Syswayコマンド送信					*/
	{ Sway_RecvDelimiter	},	/* 04:M_RECV_DELIMITER,	Syswayマルチフレームのデリミタ受信	*/

	//Syswayレスポンス受信
	{ Sway_RecvSerial		},	/* 05:M_RECV_SERIAL,	Syswayレスポンス受信				*/

	//Syswayアボート送信(Syswayはレスポンス無し・FINSレスポンスは要否あり)
	{ Sway_Abort			},	/* 06:M_ABORT,			アボート送信(FINS0B01コマンド)		*/
	{ Sway_ErrAbort			},	/* 07:M_ERR_ABORT,		アボート送信：エラー時・FINS応答要	*/

	//FINSレスポンス処理
	{ Sway_ConvFins			},	/* 08:M_CONV_FINS,		Sysway->Fins レスポンス変換			*/
	{ Sway_SendFins			},	/* 09:M_SEND_FINS,		Fins送信(to App)					*/

	//終了処理
	{ Sway_Terminate		},	/* 10:M_TERMINATE,		SWAY終了処理						*/
	{ NULL					}	/* 11:M_END,												*/
};



/* 状態遷移 */
EXPORT void SwayTransaction(void)
{
	sd->nspMode = M_INITIAL;
	while ( sd->nspMode < M_END  ){
		sd->nspMode = gFuncTable[sd->nspMode].func();
	}
}

