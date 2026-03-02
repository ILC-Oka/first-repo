/*
 *@file ReadReq.cpp
 *Communication Manager 一括読出し0101ｺﾏﾝﾄﾞ通信処理部(SPU対応)
*/
// ============================================================================
// @(h) ReadReq.cpp		   ver 1.00 ( 2006.01.11 S.Nakata )

// @(s) Communication Manager 一括読出し0101ｺﾏﾝﾄﾞ通信処理部

/****************************************************************************/
/* 	FinsGatewayインクルード													*/
/****************************************************************************/
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad

#include "VlaCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/****************************************************************************/
/* 	UltraC及びMAUIインクルード												*/
/****************************************************************************/
// FinsGW用のdefine宣言 <<

/****************************************************************************/
/* 	RUN及び通信専用インクルード												*/
/****************************************************************************/
//#include "AptComDef.h"			/// APT通信用共通定義  2002.06.27 S.Nakata 
#define WMIN_VL 1							///< ﾌﾟﾛｾｽをｱｸﾃｨﾌﾞにする最小値
#define WMAX_VL 1000						///< 〃					最大値
#define MAX_FGW_DATASIZE		1024	/* FINSコマンド最大要求バイト数 */
#define DATA_BIT			0						/* ﾃﾞｰﾀﾋﾞｯﾄ処理			*/
#define DATA_SHORT			1						/* ﾃﾞｰﾀﾜｰﾄﾞ処理			*/
#define MAX_HOST_NAME 		16

///////////////////////////////////////
///ホスト情報構造体
/*
typedef struct _HOST{
	WORD wHostID;
#ifdef _UNICODE
	TCHAR szHostName[MAX_HOST_NAME+1];
#else // _UNICODE
	TCHAR szHostName[(MAX_HOST_NAME+1)*2];
#endif // _UNICODE
	WORD wNetwork;					///< ネットワークID
	WORD wNode;						///< ノード
	WORD wTarget;					///< ホスト種別
	WORD wEndian;					///< 2006.10.12 [NSV670]エンディアン種別(0:ビッグエンディアン 1:リトルエンディアン)
	_HOST *hNextHost;
}HOST,*PHOST;
*/

typedef struct _MON_CONTENS{
	char host[20];					///< ﾎｽﾄｱﾄﾞﾚｽ(「1:DM00000」の形式で格納)
	short len;						///< ﾎｽﾄ長さ（ﾎｽﾄｱﾄﾞﾚｽのﾊﾞｲﾄ数）
	short spare;					///< 予約
}MON_CONTENS;

typedef struct _FCMDHED{
		BYTE		ucCmd1;
		BYTE		ucCmd2;
		BYTE		ucType;
		WORD		wAddr;
		BYTE		ucBit;
		WORD		wCnt;
} FCMDHED;
extern short DecodeHostId(char *host, short len, short *stn, char *cDev, char *cDev2,
		unsigned long *uAdd, short *DevType, short *AddType, char *cBit);
extern BOOL ExtGetHostName( WORD wHostID, HOST *hData );

/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/
extern HANDLE hfCom;

/****************************************************************************/
/*	ローカル変数定義														*/
/****************************************************************************/
static	short	nSIDwk;

static event_id FinsGetEventId(void)
{
	return ( (event_id)Fins_getEventHandle((LPVOID)hfCom) );
}

static error_code Event_Wait()
{
	error_code	ret;
	int32		i32Value=0;
	signal_code	SignalCode=0;

	ret = _os_ev_wait(FinsGetEventId(),
					  &i32Value,
					  &SignalCode,
					  WMIN_VL,
					  WMAX_VL);
	/* ｼｸﾞﾅﾙをﾏｽｸする */
	_os_sigmask(1);				/* 00/11/30 add by Nakata */
	// 2003.08.21 i32Valueが範囲内に入っていなかれば、FGWの受信処理しないようにする。（念のため）
	if( ret== SUCCESS ) {
		if(WMIN_VL<=i32Value && i32Value<=WMAX_VL) {
			;
		} else {
			// 無効なためSIGNAL受信したことで返す
			ret = EOS_SIGNAL;
		}
	} else 
// 00/09/04 add by naka(S) : シグナルでもイベント受信されている場合がある
    if( ret == EOS_SIGNAL &&
        WMIN_VL<=i32Value && i32Value<=WMAX_VL ) {
    	ret=SUCCESS;
    }
// 00/09/04 add by naka(E)

	return( ret );
}

/* 00/11/30 add by Nakata
//
//  機能     : イベント終了処理
//  
//  機能説明 : OS-9のos_ev_wait関数後にシグナルを開放する
//  
*/  
/**
 * イベント終了処理を関数です。\n
 * Event_Wait()関数でシグナルをマスクしたものをリセットする
 * 
 * @see SendReceiveData(),GetReceivedSid(),UnpackReceivedData(),PNLWriteLocalDev(),ReadFinsCoomand()
 *
 */
static void Event_End()
{
	/* ｼｸﾞﾅﾙﾏｽｸをﾘｾｯﾄする */
	_os_sigmask(0);
}


/*引		  数: char cDev1				: デバイス１					*/
/*				: char cDev2				: デバイス２					*/
/*				: char cDevType				: ビット/ワードタイプ			*/
/*				: short stn					: 局番							*/
/*				: char uBit 				: ビット位置					*/
/*				: unsigned long *uAddr		: アドレス						*/
static BYTE c200h_header(char cDev1, char cDev2, char cDevType, short stn, char uBit,
							unsigned long *uAddr, FINSADR *finsAddr)
{
	HOST	hostData;					// ホスト情報
	BOOL	bRet;
	BYTE	cRet;


	// ホスト情報取得
	bRet = ExtGetHostName(stn, &hostData);
	if (bRet == FALSE) {						// ホスト情報取得失敗
		hostData.wHostID = 0;					// PTメモリ
		return 0x80;
	}
	else {
		finsAddr->byNetAddr  = (BYTE)hostData.wNetwork;	// ネットワーク番号
		finsAddr->byNodeAddr = (BYTE)hostData.wNode; 		// ノード番号
		finsAddr->byUnitAddr = 0x00;				// ユニット番号 = CPU UNIT
	}
	switch (cDev1 ){
	case 'N':	/* 0 入出力リレー  */
		if ( cDevType == DATA_BIT ) {
			if(*uAddr < 2556)		return ( 0x00 );
			else 					return ( 0x30 );
		} else {
			if(*uAddr < 2556)		return ( 0x80 );
			else					return ( 0xB0 );
		}
	case 'H': 	/* 'R' 保持リレー */
		if ( cDevType == DATA_BIT )
									return ( 0x32 );
		else 						return ( 0xB2 );
	case 'A': 	/* 'R' 補助記憶リレー */
		if(*uAddr <= 447)	{	//CVモード
			*uAddr += 2816;				/* 0B00.00分下駄をはかしてあげる */
			if ( cDevType == DATA_BIT)		return ( 0x00 );
			else 							return ( 0x80 );
		}else{						//CJ2拡張部分CSモード
			if ( cDevType == DATA_BIT)		return ( 0x33 );
			else 							return ( 0xB3 );
		}
	case 'L': 	/* 'R' リンクリレー/ 'M' ＳＰＵ収集用 */
		switch (cDev2){
		case 'M':	/* LM:SPU収集用 */
			if ( cDevType == DATA_BIT)	return ( 0x19 );
			else 						return ( 0x99 );
		default :
			*uAddr += 1000;				/* 03E8.00分下駄をはかしてあげる */
			if ( cDevType == DATA_BIT)	return ( 0x00 );
			else 						return ( 0x80 );
		}
	case 'D': 	/* 'D' データメモリ(読み書きＯＫ) */
		if ( cDevType == DATA_BIT )	return ( 0x02 );
		else 						return ( 0x82 );
	case 'E':	/* 'E' 拡張ﾃﾞｰﾀﾒﾓﾘ */
		switch (cDev2){
		case '0':	/* EM_0 */
			if ( cDevType == DATA_BIT )	return ( 0x20 );
			else 						return ( 0x90 );
		case '1': 	/* EM_1 */
			if ( cDevType == DATA_BIT)	return ( 0x21 );
			else 						return ( 0x91 );
		case '2': 	/* EM_2 */
			if ( cDevType == DATA_BIT )	return ( 0x22 );
			else 						return ( 0x92 );
		case '3': 	/* EM_3 */
			if ( cDevType == DATA_BIT)	return ( 0x23 );
			else 						return ( 0x93 );
		case '4': 	/* EM_4 */
			if ( cDevType == DATA_BIT )	return ( 0x24 );
			else 						return ( 0x94 );
		case '5': 	/* EM_5 */
			if ( cDevType == DATA_BIT)	return ( 0x25 );
			else 						return ( 0x95 );
		case '6': 	/* EM_6 */
			if ( cDevType == DATA_BIT )	return ( 0x26 );
			else 						return ( 0x96 );
		case '7': 	/* EM_7 */
			if ( cDevType == DATA_BIT)	return ( 0x27 );
			else 						return ( 0x97 );
		case '8': 	/* EM_8 */
			if ( cDevType == DATA_BIT )	return ( 0x28 );
			else 						return ( 0xA8 );
		case '9': 	/* EM_9 */
			if ( cDevType == DATA_BIT )	return ( 0x29 );
			else 						return ( 0xA9 );
		case 'A': 	/* EM_A */
			if ( cDevType == DATA_BIT)	return ( 0x2A );
			else 						return ( 0xAA );
		case 'B': 	/* EM_B */
			if ( cDevType == DATA_BIT )	return ( 0x2B );
			else 						return ( 0xAB );
		case 'C': 	/* EM_C */
			if ( cDevType == DATA_BIT )	return ( 0x2C );
			else 						return ( 0xAC );
		case 'D': 	/* EM_D */
			if ( cDevType == DATA_BIT)	return ( 0x2D );
			else 						return ( 0xAD );
		case 'E': 	/* EM_E */
			if ( cDevType == DATA_BIT)	return ( 0x2E );
			else 						return ( 0xAE );
		case 'F': 	/* EM_F */
			if ( cDevType == DATA_BIT)	return ( 0x2F );
			else 						return ( 0xAF );
		case 'G': 	/* EM_10 */
			if ( cDevType == DATA_BIT)	return ( 0xE0 );
			else 						return ( 0x60 );
		case 'H': 	/* EM_11 */
			if ( cDevType == DATA_BIT)	return ( 0xE1 );
			else 						return ( 0x61 );
		case 'I': 	/* EM_12 */
			if ( cDevType == DATA_BIT)	return ( 0xE2 );
			else 						return ( 0x62 );
		case 'J': 	/* EM_13 */
			if ( cDevType == DATA_BIT)	return ( 0xE3 );
			else 						return ( 0x63 );
		case 'K': 	/* EM_14 */
			if ( cDevType == DATA_BIT)	return ( 0xE4 );
			else 						return ( 0x64 );
		case 'L': 	/* EM_15 */
			if ( cDevType == DATA_BIT)	return ( 0xE5 );
			else 						return ( 0x65 );
		case 'N': 	/* EM_16 */
			if ( cDevType == DATA_BIT)	return ( 0xE6 );
			else 						return ( 0x66 );
		case 'O': 	/* EM_17 */
			if ( cDevType == DATA_BIT)	return ( 0xE7 );
			else 						return ( 0x67 );
		case 'P': 	/* EM_18 */
			if ( cDevType == DATA_BIT)	return ( 0xE8 );
			else 						return ( 0x68 );
		default :	/* EM	*/
			return ( 0x98 );
		}
	case 'C':  		/* 'CNT' カウンタ 	*/
		switch(cDev2){
		case 'U':	/*	CU	*/
			if(*uAddr < 2048)	{
				// 00/06/09 ビットとして扱う場合ここで足し込むと変になる
				*uAddr += 2048;				/* 0x0800.00分下駄をはかしてあげる */
				return ( 0x01);
			}
			else{
				// 00/06/09 ビットとして扱う場合ここで足し込むと変になる
				*uAddr += 32768;			/* 0x8000.00分下駄をはかしてあげる */
				return( 0x09);
			}
		default:	/* CNT */
			if(*uAddr < 2048)	{
				*uAddr += 2048;				/* 0x0800.00分下駄をはかしてあげる */
				return ( 0x81 );
			}
			else {
				*uAddr += 32768;			/* 0x8000.00分下駄をはかしてあげる */
				return ( 0x89 );
			}
		}
	case 'T':  		/* 'TIM' タイマ 	*/
		switch (cDev2){
		case 'K':	/* 'K' タスクフラグ */
			return ( 0x06 );
		case 'U':	/*	TU	*/
			if(*uAddr < 2048)		return ( 0x01);
			else					return ( 0x09);
		default:	/* 'I' タイマ */
			if(*uAddr < 2048)		return ( 0x81 );
			else					return ( 0x89 );
		}
	case 'W':	/*'R' 内部補助リレー */
		if ( cDevType == DATA_BIT )	return ( 0x31 );
		else 						return ( 0xB1 );
	default:
		return 0x80;
	}
}

/**
 * マクロからの一括読み出し要求処理（ＲＥＡＤＣＭＥＭ）を行う関数です。
 * ＦＩＮＳコマンドを作成し、ＦＩＮＳコマンド送信を行う。
 * @param ULONG  ulRNum \n
 *         I: 登録個数（１～）
 * @param char *szBuf \n
 *         I:  ﾃﾞﾊﾞｲｽ登録情報ﾊﾞｯﾌｧ
 * @return short	メッセージより結果\n
 *				   0 : 正常終了\n
 *				  -1 : 異常終了（送信エラー発生）\n
 * @see PNLVLA_SendMsgN() 
 *
 */
/* XXX */
short ReadRequest(	ULONG ulRNum,			// 登録個数
				  	char *szBuf)			// ﾃﾞﾊﾞｲｽ登録情報ﾊﾞｯﾌｧ
{
	MON_CONTENS *mc;
	short 	sNum=0;
	char 	dev,dev2,cbit;
	unsigned long add;	// 2000.06.10 add : short -> long
	short 	stn;
	short 	DevType, AddType;
	short 	count =0;
	int		nWcnt;

	FINSHEAD		FinsHead;
	FCMDHED			FCmdHed;		/* Finsｺﾏﾝﾄﾞ	*/
	FINSADR 		FAddr;			/* Finsｱﾄﾞﾚｽ	*/
	unsigned char 	*op_buf;

	short	sRetryCount=0;			/* ﾘﾄﾗｲｶｲｳﾝﾀｲﾝｸﾘﾒﾝﾄ 					*/
	char 	cFinsCmdBuf[(MAX_FGW_DATASIZE+1)]="";	/// 1025サイズ分

	TRACE0(("ReadReq szBuf=%s\n", szBuf));
	/************************************************************************/
	/*	書込み用情報を作成													*/
	/************************************************************************/
	op_buf = (unsigned char 	*)&cFinsCmdBuf;
	
	mc = (MON_CONTENS *)szBuf;

	/*	ホストテキストをバイナリ変換(J:\Apt_SH4\FINS\VlaExV3-2\mvDecode.cpp)		*/
	DecodeHostId(mc->host, 1, &stn, &dev, &dev2, &add, &DevType, &AddType, &cbit);

	/************************************************************************/
	/*	先頭デバイス・コマンド・その他のセット								*/
	/************************************************************************/
	/***** FGW 読み出しコマンドコード *****/
	FCmdHed.ucCmd1 = 0x01;
	FCmdHed.ucCmd2 = 0x01;

	/***** デバイス種別による変数種別設定(J:\APT_SH4\Cproc\device\CFinsDecoder.cpp) *****/
	FCmdHed.ucType = c200h_header(dev, dev2, (char)DevType, (char)stn, 0, &add, &FAddr);	//[NSV3 Porting]

	/***** アドレス／ビット取得 *****/
	FCmdHed.wAddr = (WORD)add ;	//[NSV3 Porting]
	FCmdHed.ucBit = 0x00;
	
	/*****	点数のセット	*****/
    if(mc->len > 0){
		/*** 読み出しデータ数をセット ***/
		count = (SHORT)(mc->len/2);
		FCmdHed.wCnt = count;
	}

	/************************************************************************/
	/*	FINSコマンド送信用バッファ作成										*/
	/************************************************************************/
	*(op_buf+0) = FCmdHed.ucCmd1;			/* ｺﾏﾝﾄﾞｺｰﾄﾞ					*/
	*(op_buf+1) = FCmdHed.ucCmd2;
	*(op_buf+2) = FCmdHed.ucType;			/* 変数種別						*/
	if ( DevType == DATA_BIT ) {			/*	ビットのとき				*/
		*(op_buf+3) = HIBYTE(FCmdHed.wAddr);		/* ｱﾄﾞﾚｽ						*/
		*(op_buf+4) = LOBYTE(FCmdHed.wAddr);
		*(op_buf+5) = FCmdHed.ucBit;		/* ﾋﾞｯﾄ位置						*/
		*(op_buf+6) = HIBYTE(FCmdHed.wCnt);			/* 読み出し要素数				*/
		*(op_buf+7) = LOBYTE(FCmdHed.wCnt);
	}
	else {									/* ワードのとき					*/
		*(op_buf+3) = HIBYTE(FCmdHed.wAddr);/* ｱﾄﾞﾚｽ						*/
		*(op_buf+4) = LOBYTE(FCmdHed.wAddr);
		*(op_buf+5) = FCmdHed.ucBit;		/* ﾋﾞｯﾄ位置=0					*/
		*(op_buf+6) = HIBYTE(FCmdHed.wCnt);	/* 読み出し要素数				*/
		*(op_buf+7) = LOBYTE(FCmdHed.wCnt);
	}
					
	/************************************************************************/
	/*	FINSコマンド発行													*/
	/************************************************************************/
	op_buf[8] = '\0';
	sRetryCount=0;							/* ﾘﾄﾗｲｶｲｳﾝﾀｲﾝｸﾘﾒﾝﾄ 			*/
ReqRetry:
	/* ｺﾏﾝﾄﾞ送信 */
	FinsHead_compose(&FinsHead, C_FINS_PCI_ICF_DEFAULT_VALUE, &FAddr, -1);
	nSIDwk = FinsHead.finsPci.SID;

#if DBG_DUMP
	{
		printf( "\nSEND addr(%d.%d.%d) [", FAddr.byNetAddr,FAddr.byNodeAddr,FAddr.byUnitAddr);
		for ( int ii = 0 ; ii < 8 ; ii++ )
			printf("0x%02X ", op_buf[ii]);
		printf("]\n");
	}
#endif
	nWcnt = Fins_sendData( (HNET)hfCom,
						   (LPFINSHEAD)&FinsHead,
						   (LPVOID)op_buf,
						   (DWORD)8 );
	if ( nWcnt <= 0 ) {
		/*
		/// 送信異常(SIDを再設定する)
		*/
		if(5 > sRetryCount){	/* ﾘﾄﾗｲｵｰﾊﾞｰ? 					*/
			sRetryCount++;					/* ﾘﾄﾗｲｶｲｳﾝﾀｲﾝｸﾘﾒﾝﾄ 			*/
			goto ReqRetry;					/* ﾘﾄﾗｲ実行 					*/
		} else {
			return(-1);
		}
	}
	/************************************************************************/
	/*	終了処理															*/
	/************************************************************************/
	return(0);

}

/**
 * マクロからの一括読み出し受信処理（ＲＥＡＤＣＭＥＭ）を行う関数です。
 * イベント待ちを行いＦＩＮＳコマンド受信を行う。
 * @param char *szBuf \n
 *         O: ＦＩＮＳコマンド読出しバッファ
 * @param short  *sRetNum \n
 *         O: ＦＩＮＳコマンド読出し要素数
 * @return long 受信サイズ
 * @see PNLVLA_SendMsgN() 
 * @note 一括受信データがビットの場合はUnpackする。
 *
 */
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/17: SetAdrStrのI/F変更					*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
/**
 * FINSレスポンスタイムアウトを監視する関数です。\n
 * ※開始時刻が現在時刻より後になった場合、開始時刻を再セットする
 * @param time_t *dtStartTime \n
 *      	I: 開始時刻 
 * @param long lTimeOut \n
 * 			I: タイムアウト（秒）
 *
 * @return short １：指定時間経過／０：まだ／－１：開始時刻再設定
 * 
 * @see ReadFinsCmmmand()
 *
 */
static short TimeOutCheck(time_t *dtStartTime, long lTimeOut)
{
	u_int32 dtTick;
	time_t dtNowTime;
	
	_os_getime(&dtNowTime,&dtTick);
	dtTick &= 0x0000FFFF;
	dtNowTime *= 1000;
	dtNowTime += dtTick;
	dtNowTime &= 0x7FFFFFFF;
	if ( dtNowTime<*dtStartTime ){
		*dtStartTime = dtNowTime;
		return -1;						// 開始時刻が逆転してしまった
	}

	if ( lTimeOut <= (dtNowTime-*dtStartTime) ){
		return 1;						// 時間が来た
	}
	return 0;							// まだ	
}
ULONG UnpackReceivedData(char *pcSend,
						 ULONG ulRNum )
{
	error_code  ret = 0;
	FINSHEAD	FinsHead; 
	char 		cFinsRecvBuf[(MAX_FGW_DATASIZE+1)]="";	/// 1025サイズ分
	short 		sSize;
	time_t 		dtStartTime	= 0L;
	u_int32 	dtTick     	= 0L;
	short 		sBatchRetry=0;
	BYTE		MRES=0,SRES	= 0;

   _os_getime( &dtStartTime,&dtTick);
	dtTick &= 0x0000FFFF;
	dtStartTime *= 1000;
	dtStartTime += dtTick;
	dtStartTime &= 0x7FFFFFFF;
	sBatchRetry = 0;
 	for(;;){

		ret = Event_Wait();
		if ( ret == SUCCESS ) { 
			/***************************************************************************
				ＦＧＷからの受信待機なしでデータを取り込む
			 ***************************************************************************/
//==================================================================
//[NSV3 Porting]: using different function to receive data from Fins
//==================================================================
#ifdef _LINUX
			sSize = Fins_receiveData( (HNET)hfCom,
									  (LPFINSHEAD)&FinsHead,
									  (LPVOID)cFinsRecvBuf,
									  (DWORD)MAX_FGW_DATASIZE, 0 );
#else
			sSize = Fins_getAndRemoveReceivedDataWithNoWait(
									  (HNET)hfCom,
									  (LPFINSHEAD)&FinsHead,
									  (LPVOID)cFinsRecvBuf,
									  (DWORD)MAX_FGW_DATASIZE );
#endif
			Event_End();
			/// 受信サイズ検査
			if( sSize <=0 ) {
				/// レスポンスがない（FGWがなんらかおかしい。通常ありえない）
				return (ULONG)-1;	//[NSV3 Porting]
			}
			if( nSIDwk != FinsHead.finsPci.SID ) {
				continue;
			}

#if DBG_DUMP
			{
				PBYTE pp = (PBYTE)&cFinsRecvBuf[0];
				printf("[%02X%02X %02X%02X ", pp[0], pp[1], pp[2], pp[3]);
				for (int ii = 4; ii < sSize-4; ii++ ) {
					printf( "%02X ", pp[ii] );
				}
				printf( "]\n" );
			}
#endif
			/// メインレスポンスおよびサブレスポンスをワークに保持しイベント待機を抜ける
			MRES = (cFinsRecvBuf[2] & 0x7f);				/* MRES_BIT_RELAYERROR(0x80)	*/
			SRES = (cFinsRecvBuf[3] & 0x3f);				/* SRES_BIT_CONTINUANCE(0x40)	*/
			if(MRES != MRES_OK ){ 
				if( (MRES == MRES_OTHER_ERR && SRES == SRES_RES_TOUT) ) {
					if(5 > sBatchRetry){
						/// リトライ回数以下なのでリトライ実施
						sBatchRetry++;
					} else {
						return (ULONG)-1;	//[NSV3 Porting]
					}
				} else {
					return (ULONG)-1;	//[NSV3 Porting]
				}
			}
			/// 正常受信！！！
			break;
		} else {
			/// イーサネットの場合、自分でタイムアウト処理を行う必要あり
			Event_End();
			if( TimeOutCheck(&dtStartTime,
						  3000) == 1 ) {
				if(5 > sBatchRetry){
					/// リトライ回数以下なのでリトライ実施
					sBatchRetry++;
				} else {
					return (ULONG)-1;	//[NSV3 Porting]
				}
			}
		} 
	}

	memcpy(pcSend ,&cFinsRecvBuf[4], (ulRNum*2));	/* ﾊﾞｯﾌｧへｺﾋﾟｰ 	*/

	return (ulRNum*2);

}
