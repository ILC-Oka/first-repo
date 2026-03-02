/*
 *	(c) Copyright OMRON Corporation 1998-1999
 *		All Rights Reserved
 */
#ifdef __USAGE
%C

%C is The USB_UNIT of FinsGatewayQNX
#endif

#define	DEBUG_PRINT

#include <stdio.h>
#include <stdlib.h>
//#include <io.h>
//#include <modes.h>
#include <sys/types.h>
#include <time.h>
//#include <process.h>

#include <string.h>
#include <errno.h>
#include <signal.h>

#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <linux/ioctl.h>

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwShmem.h>
#include <FgwMsgLog.h>
#include <FgwGenlib.h>
#include "FgwProfile.h"

/* BOOLでエラーが出る場合、/MWOS/PROJECTS/APT_SH4/FINSS/Release/SH4/include/FgwGenericType.hに
typedef BYTE BOOL;
を追加してください。
 */

extern	int 	getpid(void);
extern	int 	kill(int,int);
extern	int 	wait(int);
extern	int		close(int);
extern	void 	DumpDataPrint2( FILE*, void *, int );

static int open_usb_device( void );
static int close_usb_device( void );

#if 0
	#define		DPR(a)		printf	a

	#define		DEBUG_DUMP
#else
	#define		DPR(a)		
#endif


#define cSIGNAL_RECEIVEFROMUSB			0x1101

#define	cFGWMSG_MESSAGEMAXLENGTH		4096

#define cUSBPROFILE_SECTIONNAME			"USB"
#define cUSBPROFILE_ENTRYNAME			cUSBPROFILE_SECTIONNAME
#define cUSBPROFILE_FINSSECTION			"USB/FINS"
#define	cFGWPROFILE_MESSAGELOGENTRY		"FgwMsgLog"
#define	cPROFILE_DISCONNECTTIME			"DisconnectTime"

#define		OK							0
#define		NG							-1
#define 	SPMA_HEADER					0xAB
#define		cREAD_SZ					2400
#define		cCXDCOM_IS_CONNECTED		1021
#define		cCXDCOM_CONNECTED_SW		0

#define		szHead_Norm					4
#define		szHead_SPMA					3
#define		szUUID						16

#define		cUSB_DEVICE					"/dev/cxdcom"

//USB送受信データ最大長(領域確保用)
#define		szMaxUSBsend	szHead_Norm + sizeof(FINSPCI) + cFGWMSG_MESSAGEMAXLENGTH + 2
#define		szMaxUSBrecv	szHead_Norm + cFGWMSG_MESSAGEMAXLENGTH + sizeof(FINSPCI) + 2

//全スレッドで共有するグローバル変数
typedef struct _tagFgwUSBGlobalData{
	int				hPath_id;

	pthread_t		senderProcess;
	pthread_t		watchProcess;

	WORD			wDisconnectTime;	/* FGWAPT.ini [USB]DisconnectTime*/
	BOOL			messageLog;
	BOOL			exitFlag;
	UNITID			unitId;
	NODEID			nodeId;
	HNET			hFinsSender;
	HNET			hFinsReceiver;

	char			iNowMode;
	char			gConnected;

	sem_t			semaUSB;
	BYTE			sendData[szMaxUSBsend];		//USBsend()はsender/receiver共に使用
} tFgwUSBGlobalData;

//senderスレッドでのみ使用するグローバル変数
struct sender_var {
	size_t 			csize;			// USB受信済みバイト数
	size_t			packet_size;	// USB受信パケットのバイト数
	size_t			uHeadSize;		// USBパケットのバイト数(中継=3,通常=4)
	int				iCmdSize;		// USBパケット内のFINSコマンドのバイト数
	int				iNowMode;		// SPMA(中継転送)モード / 通常転送モード
	BOOL			bNotRead;		// パケット処理後にパケット１回分がバッファにあればread省略
	struct timeval	tv;

	FINSHEAD		head;
	BYTE*			dataPtr;
	BYTE			data[szMaxUSBrecv + cREAD_SZ*2];
	BYTE			sResData[20];
};

tFgwUSBGlobalData	gD;
struct sender_var	sv;


//-----------------------------------------------------
// for Debugging
//-----------------------------------------------------
#ifdef DEBUG_DUMP

#define DBG_DUMP2_SZ	32
void DBG_DUMP2(char* title, BYTE* data, int len )
{
	char	szBuff2[DBG_DUMP2_SZ*3+4];
	int		i;

	for( i = 0; i < len; i++ ){
		sprintf( szBuff2 + i*2, "%02X", data[i]);
	}
	printf( "%s", title );
	printf( "%s", szBuff2 );
	printf( "\n" );
}

void DBG_DUMP(char* title, BYTE* data, int len )
{
	if(0)
//	while( len > 0 )
	{
		int sz = ( len > DBG_DUMP2_SZ ) ? DBG_DUMP2_SZ : len;
		DBG_DUMP2( title, data, sz);
		data += DBG_DUMP2_SZ;
		len -= DBG_DUMP2_SZ;
	}
}

void dump3225cmd(void)
{
	if ( (sv.dataPtr[0] == 0x32) && (sv.dataPtr[1] == 0x25) ){
		DPR(( "x%02X%02X:", sv.dataPtr[22], sv.dataPtr[23] ));
		if ( sv.iCmdSize > 24 ){
			DBG_DUMP( ":", sv.dataPtr + 24, sv.iCmdSize - 24);
		}
	}else{
		DBG_DUMP( "=", sv.dataPtr, sv.iCmdSize);
	}
}

#else

#define		DBG_DUMP(a,b,c)
#define		dump3225cmd()

#endif


/*----------------------------------------------------*/

// USB送信時のUSBパケットの内容
//  ** FINS3225コマンドのレスポンスメッセージのみ扱う
// USBヘッダ  [ 4 bytes] packet size in BigEndian (HH HL LH LL)
// FINSPCI    [10 bytes]
// 3225       [ 2 bytes]
//  FINS err  [ 2 bytes]
//  UUID      [16 bytes]
//  dispathID [ 4 bytes]
//  dispathErr[ 2 bytes]
//  parameters[0 - 4KB ]


/*----------------------------------------------------*/
static int USB_send( FINSPCI* finsPci, BYTE* data, int datalen, int iMode )
{
	int		sent = 0;

	// 接続状態確認し、接続状態なら
	if ( !gD.gConnected )
		return 0;

	if ( datalen < szHead_Norm )
		return 0;

	if ( sem_wait( &gD.semaUSB ) != 0 )
		return 0;

	if( iMode == 0 ){
		/* 通常モードのレスポンス */
		size_t	count = datalen + sizeof(FINSPCI);
		gD.sendData[0] = 0;
		gD.sendData[1] = 0;
		gD.sendData[2] = count >> 8;
		gD.sendData[3] = count;
		memcpy(gD.sendData + szHead_Norm, finsPci, sizeof(FINSPCI));
		memcpy(gD.sendData + szHead_Norm + sizeof(FINSPCI), data, datalen);
	}else{
		/* SPMAモードのレスポンス */
		size_t	i;
		WORD	wSum;

		/*先頭ヘッダ*/
		size_t	count = datalen + sizeof(FINSPCI);
		WORD	count2 = (WORD)count;
		count2 += 2;/*SUM Length Add 2007.4.24 */
		gD.sendData[0] = SPMA_HEADER;
		gD.sendData[1] = count2 >> 8;
		gD.sendData[2] = count2;
		memcpy(gD.sendData + szHead_SPMA, finsPci, sizeof(FINSPCI));
		memcpy(gD.sendData + szHead_SPMA + sizeof(FINSPCI), data, datalen);
		/*ＳＵＭ値付加*/
		count += szHead_SPMA;
		wSum = 0;
		for( i = 0; i < count; i++ ){
			wSum += gD.sendData[i];
		}
		gD.sendData[count  ]= wSum >> 8;
		gD.sendData[count+1]= wSum;
	}

	/*-----------------------------------------------*/
	/* send a FINS message on USB(SCF)*/
	/*-----------------------------------------------*/
//	DBG_DUMP("USBw=", gD.sendData, datalen+sizeof(FINSPCI)+4);

	{
		size_t	count = datalen;
		if( iMode == 0 ){
			count += (szHead_Norm + sizeof(FINSPCI));
		}else{
			count += (szHead_SPMA + 2 + sizeof(FINSPCI));
		}
		if( open_usb_device() ){
			sent = write(gD.hPath_id, gD.sendData, count);
			close_usb_device();
		}
	}

	sem_post( &gD.semaUSB );

	return	sent;
}

/*----------------------------------------------------
 * receiver:
 *	1) receive response from FGW
 *	2) send to USB
 *----------------------------------------------------*/
void receiver( void )
{
	FINSHEAD	head;
	BYTE		data[cFGWMSG_MESSAGEMAXLENGTH+10];
	int 		len;
	DWORD		dispID;

	DPR(("R:Start\n"));

	while ( !gD.exitFlag ){
		/*-----------------------------------------------*/
		/* Waiting for receive a data from FGW*/
		/*-----------------------------------------------*/
		DPR(( "R:...\n" ));	
		len = Fins_receiveData( gD.hFinsReceiver, &head, data, sizeof(data), INFINITE );
		if ( len <= 0 ){
			DPR(( "R:len=%d", len ));
			continue;
		}

		/* レスポンスメッセージであることを確認 */
		if ( !(head.finsPci.ICF & 0x40) ){
			DBG_DUMP( "R:notRsp:Fins=", data, len );
			continue;
		}

		/* FINS3225レスポンスであることを確認 */
		if ( (data[0] == 0x32) && (data[1] == 0x25) ){
			DPR(("R:3225_%02X%02X_disp[%02X%02X]", data[2], data[3], data[22], data[23] ));
			if ( len > 24 ){
				DBG_DUMP( ":", data + 24, len - 24);
			}else{
				DPR(("!\n"));
			}
		}else {
			DBG_DUMP( "R:FinsOther=", data, len );
		}
			
		// 別の原因かもしれないが、
		// dispatch ID == 0x96 (150) : 本体のバージョン問い合わせ
		// のレスポンスで、２バイト少なくて、その先に進まない様に見える現象があるため、
		// 苦肉の策で
		dispID = ((DWORD)data[20] << 24) | ((DWORD)data[21] << 16) | ((DWORD)data[22] << 8) | (DWORD)data[23]; 
	//	DPR(( "R:dispID=%02X%02X(%lu)\n", data[22], data[23], dispID ));
		switch ( dispID ){
		case 10:
			break;
		default:
			DPR(( "R:len+=2\n" ));
			data[len] = data[len+1] = 0;
			len += 2;
			break;
		}

		if( C_PROTOCOL_FINS == head.gwPci.usProtoType ){
			DPR(("R:USBw=%d\n", len ));
			USB_send( &head.finsPci, data, len, gD.iNowMode );
		}
	}

	DPR(("R:End\n"));
}

/*----------------------------------------------------*/
/*----------------------------------------------------
 * FinsService0501
 *----------------------------------------------------
 *						"01234567890123456789"*/
#define cMODELNAME 		"USB_UNIT/NS-Series  "
#define cVERSIONNAME	"V1.00               "
struct _resp0501 {
	tFinsPduResponseCode	code;
	tFinsPduMachineInfo		info;
};
#define	cRSPLEN_FINS0501	sizeof(struct _resp0501)

DWORD FinsService0501(	/*return value - response Size*/
	BYTE* command,
	BYTE* response
	)
{
	struct _resp0501 *resp = (struct _resp0501 *)response;

	memset(response, 0, cRSPLEN_FINS0501);
	memcpy(&resp->code, command, sizeof(tFinsPduCommandCode));
	memcpy(resp->info.szMachineType, cMODELNAME, sizeof(resp->info.szMachineType));
	memcpy(resp->info.szMachineVersion, cVERSIONNAME, sizeof(resp->info.szMachineVersion));

	return cRSPLEN_FINS0501;
}

static void FinsService(
	LPFINSHEAD head,
	BYTE* command
	)
{
	BYTE  response[cRSPLEN_FINS0501];
	DWORD responseSize;
	pFinsPduCommandCode cmd = (pFinsPduCommandCode)command;

	if( 0x0501 == mMakeCommandCode(cmd->MRC, cmd->SRC)){
		responseSize = FinsService0501( command, response );
	}else{
		responseSize = FgwMsgManip_makeResponse( command, response, MRES_NO_DEF_ERR, SRES_NO_DEF_COM );
	}

	FinsHead_composeResponse(head, head);
	if ( head->finsPci.SA1 == C_FINS_PCI_DA1_BROADCAST){
		head->finsPci.SA1 = gD.nodeId;
	}

	USB_send( &(head->finsPci), response, responseSize, 0 );
}

static inline size_t		byte2size(BYTE* p){
	size_t	a;

	a = *p++;
	a <<= 8;
	a |= *p;
	return	a;
}

static inline size_t		byte4size(BYTE* p){
	size_t	a;

	a = *p++;
	a <<= 8;
	a |= *p++;
	a <<= 8;
	a |= *p++;
	a <<= 8;
	a |= *p;
	return	a;
}

static void sendChgModeCmd(int sw)
{
	BYTE	rsp[24];

	rsp[0] = 0x32;
	rsp[1] = 0x25;
	rsp[2] = 0x00;
	rsp[3] = 0x00;
	memcpy(rsp+4,  &sv.data[15], szUUID );	//UUID
	rsp[20] = 0x00;							//dispatchID
	rsp[21] = 0x00;
	rsp[22] = 0x01;
	rsp[23] = sw ? 0xF5 : 0xF4;
	USB_send( &sv.head.finsPci, rsp, 24, sw );
}

// 通信モード切替コマンドの判定とその処理
static int chkChgModeCmd(void)
{
	/*Command change Extra*/
	if( sv.iNowMode == 0 ){
		if( (sv.data[14] == 0x32) && (sv.data[15] == 0x25)		/* 3225 command */
		&&	(sv.data[34] == 0x00) && (sv.data[35] == 0x00)
		&&	(sv.data[36] == 0x01) && (sv.data[37] == 0xF4) ){	/* 000001F4 (500) */
			DPR(("S:ChgMode_SPMA\n"));
			gD.iNowMode = 1;
			sendChgModeCmd(0);	// to SPMA mode
			return	1;
		}
	}else{
		/*Command change Normal*/
		if( (sv.data[0] == SPMA_HEADER)
		&&  (sv.data[13] == 0x32) && (sv.data[14] == 0x25)		/* 3225 command */
		&&	(sv.data[33] == 0x00) && (sv.data[34] == 0x00)
		&&	(sv.data[35] == 0x01) && (sv.data[36] == 0xF4) ){	/* 000001F5 (501) */
			DPR(("S:ChgMode_FINS\n"));
			gD.iNowMode = 0;
			sendChgModeCmd(1);	//to FINS mode
			return	1;
		}
	}

	return	0;
}

// USB受信時のUSBパケットの内容
// USBヘッダ  [ 4 bytes(通常) or 3 bytes(中継転送時)]
// FINSPCI    [10 bytes]
// 3225       [ 2 bytes]
//  UUID      [16 bytes]
//  dispathID [ 6 bytes]
//  parameters[0 - 4KB ]

//USBヘッダは
// 通常転送時： 4bytes: HH HL LH LL		packet_size(DWORD)
// 最大長より： 4bytes: 00 00 LH LL		packet_size(WORD)
// 中継転送時： 3bytes: AB LH LL			packet_size(WORD)
// packet_sizeはbig endianで格納。最大約5000。
// 通常転送時の上位２バイトは実質0x0000固定

//USBパケット先頭のヘッダのバイト数
static inline size_t getUSBheadSize(void)
{
	if( sv.data[0] != SPMA_HEADER ){
		return szHead_Norm;		//4
	}else{
		return 3;
	}
}

//USBパケットから判断したUSBパケットのバイト数
static inline size_t getUSBpacketSize(void)
{
	if( sv.data[0] != SPMA_HEADER ){
		return byte4size( sv.data );
	}else{
		return byte2size( &sv.data[1] ) + 3;
	}
}

//USBコマンドの最大パケットサイズ
static inline size_t getUSBmaxSize(void)
{
	if( sv.data[0] != SPMA_HEADER ){
		return szHead_Norm + sizeof(FINSPCI) + cFGWMSG_MESSAGEMAXLENGTH;
	}else{
		return szHead_SPMA + sizeof(FINSPCI) + cFGWMSG_MESSAGEMAXLENGTH + 2;
	}
}

//USBコマンドの最小パケットサイズ
//FINS3225コマンドのみ扱う
static inline size_t getUSBminSize(void)
{
	if( sv.data[0] != SPMA_HEADER ){
		return szHead_Norm + sizeof(FINSPCI) + 2 + szUUID + 2 + 4;
	}else{
		return szHead_SPMA + sizeof(FINSPCI) + 2 + szUUID + 2 + 4 + 2;
	}
}

static BOOL bCheckSumMatch(void)
{
	/* in SPMA mode, do SUM CHECK*/
	if( sv.data[0] == SPMA_HEADER ){
		/* RcvString SUM */
		WORD	wStrSum = byte2size( &sv.data[sv.packet_size - 2] );
		WORD	wRcvSum = 0;
		size_t	i;
		for( i = 0; i < sv.csize; i++ ){
			wRcvSum += (BYTE)sv.data[i];
		}

		if( wStrSum != wRcvSum ){
			/* SUM mismatch */
			DPR(("S:SUM_mismatch:%04X:%04X\n", wStrSum, wRcvSum));
			return	FALSE;
		}
	}

	return	TRUE;
}

static void checkCmdInPacket(void)
{
	memset(&sv.head, 0, sizeof(sv.head));
	sv.head.gwPci.usProtoType = C_PROTOCOL_FINS;
	sv.head.finsPci = *((FINSPCI*)( sv.data + sv.uHeadSize ));

	sv.dataPtr = sv.data + sv.uHeadSize + sizeof(FINSPCI);
	sv.iCmdSize = sv.packet_size - sizeof(FINSPCI) - sv.uHeadSize;

#ifdef DEBUG_PRINT
//	DPR(("S:U:md:%02X\n", sv.data[0]));
//	DPR(("S:U:Sz:%u\n", sv.packet_size));
//	DPR(("S:F:sr:%d.%d.%d\n",sv.head.finsPci.SNA, sv.head.finsPci.SA1, sv.head.finsPci.SA2));
//	DPR(("S:F:ds:%d.%d.%d\n",sv.head.finsPci.DNA, sv.head.finsPci.DA1, sv.head.finsPci.DA2));
	DBG_DUMP("S:h:", (BYTE*)&sv.head.finsPci, sizeof(sv.head.finsPci));
	if ( sv.iCmdSize > 0 ){
		DPR(("S:c=%d::", sv.iCmdSize));
		dump3225cmd();
	}
#endif

	if ( ! chkChgModeCmd() && bCheckSumMatch() ){
		if ( Fins_IsOwnMessage(gD.hFinsSender, &sv.head) ){
			/* only supported 0501 command */
			FinsService( &sv.head, sv.dataPtr );
		}else {
			/* send a FINS message to FGW*/
			DPR(("S:FinsSend=%d\n", sv.iCmdSize));
			sv.head.finsPci.SA2 = gD.unitId;		/*A*/
			Fins_sendData( gD.hFinsSender, &sv.head, sv.dataPtr, sv.iCmdSize );
		}
	}
}

static inline size_t	getUSB_readSize(void)
{
	if ( sv.csize < szHead_Norm ){
		//まだUSBヘッダを読み出せていないならUSBヘッダ分を読み出す
		return	szHead_Norm;
	}else{
		//USBヘッダを読み出せたあとはUSBパケットサイズに応じて読み出す
		size_t	sz = getUSBpacketSize() - sv.csize;
		if ( sz > cREAD_SZ )
			sz = cREAD_SZ;
		return	sz;
	}
}

// USBからはFINSコマンド単位に届く訳ではないので、FINSコマンドに集約する必要がある。
// USB読出が「AAAA」「ABBCC」「CCDD」の様になると、AAAA+AA, BB、CC+CC、DD・・・の様に
// FINSメッセージの区切りを認識して、FINS送信を行う。

/*-----------------------------------------------------------
 * sender:
 *	1) duplicate handle for sending FINS message
 *	2) receive from USB
 *	3) send to FGW
 *-----------------------------------------------------------*/
void* sender( void )
{
	size_t		readlen;
	ssize_t		fromlen;
	//fd_set		org_set;
	//fd_set		read_set;

	DPR(("S:Start\n"));
	memset( &sv, 0, sizeof(sv) );

	//FD_ZERO( &org_set );
	//FD_SET( gD.hPath_id, &org_set );

	DPR(("S:Loop Start\n"));

	while ( !gD.exitFlag ){
		if ( ! gD.gConnected ){
			// PCと接続されていなければ、接続されるまで待機
			usleep( 100000 );	// 100ms
			continue;
		}

		/* コマンドモード取得 */
		sv.iNowMode = gD.iNowMode;

		//wait max. 2sec until receive data from USB
		//sv.tv.tv_sec = 2;
		//sv.tv.tv_usec = 0;
		//read_set = org_set;
		//DPR(("S:sel\n"));
		//if ( select( gD.hPath_id+1, &read_set, NULL, NULL, &sv.tv ) < 0 ){
		//	DPR(("S:Err/select()\n"));
		//}

		//今の実装は(意図せず)非ブロッキングモード
		{
			if( open_usb_device() ){
				readlen = getUSB_readSize();
				fromlen = read(gD.hPath_id, &sv.data[sv.csize], readlen );
				close_usb_device();

				if(fromlen < 0){
					DPR(("S:USBread(%d):Err=%d\n", readlen, fromlen ));
					break;
				}
				if(fromlen == 0){
					usleep( 10000 );	//TODO:本来はselect()待ちにすべき。
					continue;			//実動作で4ms NG, 5ms OK, mergin 2倍で10ms
				}
			}else{
				continue;				//fail to open usb device
			}	

		    /* OK処理 */
			DPR(( "S:Urd(%d)=%d+%d\n\r", readlen, sv.csize, fromlen ));
			sv.csize += fromlen;
		}

#if 0
		//TODO:
		/* 受信終了時は必ず内部状態を確認する       */
	    /* (OVERRUNが発生している可能性があるため)  */
		if( ioctl( gD.hPath_id, TIOCSERGETLSR, &state ) < 0){
			break;
		}
        if(state.drverr == TRUE){
            continue;
        }
#endif

		// 少なくともUSBパケットヘッダ分までないとUSBパケット長(sv.packet_size)が確定できない
		if ( sv.csize < szHead_Norm ){
			DPR(("."));
			continue;
		}

		sv.packet_size = getUSBpacketSize();
		sv.uHeadSize   = getUSBheadSize();

		/* コマンド長が異常 */
		if( (sv.packet_size < getUSBminSize() )
		||  (sv.packet_size > getUSBmaxSize() ) ){
			DPR(("S:BadCmdSz=%d!flush\n", sv.packet_size ));
			DBG_DUMP("S:cmd:", sv.data, sv.csize);
			//TODO:この異常ケースではどこまで読み飛ばせばよいか不明なため、受信済データを全破棄
			sv.csize = 0;
			continue;
		}

		if( sv.packet_size < (sizeof(FINSPCI) + sv.uHeadSize + 2) ){
			DPR(("S:BadCmdSz=%d\n", sv.packet_size));
			DBG_DUMP("S:cmnd:", sv.data, sv.csize);
			//TODO:この異常ケースではpacket_size分の読み飛ばしで対応。
		}

		if( sv.csize < sv.packet_size ){
			DPR(("S:cs=%d<pa=%d,more\n", sv.csize, sv.packet_size));
			continue;
		}

		// USBパケットを受信できた(USBパケットヘッダで指定されたバイト数以上)

		// USBパケット内のFINSコマンドの処置
		checkCmdInPacket();

		sv.csize = 0;
	}

	DPR(("S:End\n"));
	pthread_exit(NULL);
	return	0;
}

/*-----------------------------------------------
 * watcher: watch whether USB Cable is online
 *-----------------------------------------------*/
static int isDisconnected(void)
{
	if (open_usb_device()){
		int ret = ioctl( gD.hPath_id, cCXDCOM_IS_CONNECTED, cCXDCOM_CONNECTED_SW );
		close_usb_device();
		if(ret){
			return 0;
		}
	}	
	return	1;
}

void* watcher( void )
{
	int		count = 0;

	DPR(("W:Start\n"));

	while (!gD.exitFlag) {
		/* USB接続状態読み出し */
		if ( isDisconnected() ) {
			/* USBケーブル抜け検出 */
			if ( count >= gD.wDisconnectTime ) {
				if ( gD.gConnected ){
					DPR(("W:D\n"));
					gD.gConnected = 0;
				}
			}else{
				count++;
			}
		}else{
			/* USBケーブル正常 */
			if ( !gD.gConnected ){
				DPR(("W:C\n"));
				gD.gConnected = 1;
			}
			count = 0;
		}
		
		sleep(1);
	}

	DPR(("W:End\n"));
	pthread_exit(NULL);
	return	0;
}


/*------------------------------------------------*/
void signal_handler(int signalNumber)
{
	DPR(("H:Sig=0x%x\n", signalNumber));
	if ( (signalNumber == SIGINT) || (signalNumber == SIGTERM) ) {
		gD.exitFlag = TRUE;
		if ( ( gD.senderProcess > 0 ) && (gD.senderProcess != (pthread_t)getpid()) ){
			DPR(("H:Parent will kill his child(%lu)\n", gD.senderProcess));
			kill(gD.senderProcess, SIGTERM);
		}
		if ( ( gD.watchProcess > 0 ) && (gD.watchProcess != (pthread_t)getpid()) ){
			DPR(("H:Parent will kill his child(%lu)\n", gD.watchProcess));
			kill(gD.watchProcess, SIGTERM);
		}
	}
}

static BOOL openFins( void )
{
	/*------------------------------
	 * get UnitID from Profile
	 *------------------------------*/
	{
		int		unitId;
		BOOL	bResult;

		bResult = FgwProfile_getUnitId( cFGWMSGPROFILE_FILENAME, cUSBPROFILE_ENTRYNAME, &unitId);
		if ( ! bResult )
		{
			unitId = 19;
		}
		gD.unitId = unitId;
		DPR(("P:UnitID=%d\n", unitId));
	}

	/*------------------------------
	 * get NodeID from Profile
	 *------------------------------*/
	{
		char	nodeIdStr[50];
		int		nodeId;

		FgwProfile_getString( cUSBPROFILE_FINSSECTION, cPROFILE_NODEID, "40", nodeIdStr, sizeof(nodeIdStr), cFGWMSGPROFILE_FILENAME );
		FgwStringToNumeric(nodeIdStr, &nodeId, 0);
		gD.nodeId = nodeId;
		DPR(("P:NodeID=%d\n", nodeId));
	}

	/*---------------------------------
	 * get DisconnectTime from Profile
	 *---------------------------------*/
	{
		char	DisconnectStr[50];
		int		DisconnectTime;

		FgwProfile_getString( cUSBPROFILE_SECTIONNAME, cPROFILE_DISCONNECTTIME, "3000", DisconnectStr, sizeof(DisconnectStr), cFGWMSGPROFILE_FILENAME );
		FgwStringToNumeric(DisconnectStr, &DisconnectTime, 0);
		gD.wDisconnectTime = DisconnectTime / 1000;
	}

	/*-----------------------------------------*/
	/* open FinsMsg port as UnitID			   */
	/*-----------------------------------------*/
	gD.hFinsReceiver = Fins_new(gD.unitId, "USB");
	if ( gD.hFinsReceiver == NULL ){
		DPR(("P:Error_hFinsReceiver\n"));
		return FALSE;
	}
	gD.hFinsSender = Fins_duplicateHandleForSender( gD.unitId, "USB");
	if ( gD.hFinsSender == NULL ){
		DPR(("P:Error_hFinsSender\n"));
		return FALSE;
	}

	/*---------------------------*/
	/* for Message Log			 */
	/*---------------------------*/
	{
		char tmpString[64];

		gD.messageLog = FALSE;
		GetPrivateProfileString( cUSBPROFILE_ENTRYNAME, cFGWPROFILE_MESSAGELOGENTRY, "FALSE", tmpString, sizeof(tmpString), cFGWMSGPROFILE_FILENAME );
		if ( strcmp(tmpString, "TRUE") == 0 ) {
			if ( FgwMsgLog_new() != NULL ) {
				FgwMsgLog_addCaptureUnit(gD.unitId);
				gD.messageLog = TRUE;
			}
		}
		DPR(("P:MessageLog=%d\n", gD.messageLog));
	}
	return TRUE;
}

static void closeFins( HNET hFins )
{
	if ( gD.messageLog ) {
		FgwMsgLog_delete();
	}
	if ( hFins != NULL ) {
		Fins_delete(hFins);
	}
}

static int open_usb_device( void )
{
	int		r;

	for ( r = 0; r < 1000; r++ ){
		gD.hPath_id = open( cUSB_DEVICE, O_RDWR);
		if ( gD.hPath_id > 0 ) {
			break;
		}
		DPR(("P:Cannot open USB device. retry after 0.1 second!\n"));
			usleep( 100000 );	//100ms
	}

	if ( gD.hPath_id < 0 ) {
		DPR(("P:Cannot open USB device. retry over\n"));
	}
	return gD.hPath_id;
}

static int close_usb_device( void )
{
	int ret=0;

	if ( gD.hPath_id > 0 ){
		ret = close(gD.hPath_id);
	}
	return ret;
}

static BOOL startupParent( void )
{
	memset( &gD, 0, sizeof(gD) );
	gD.exitFlag = FALSE;

	signal(SIGINT,  signal_handler);
	signal(SIGTERM, signal_handler);

	// usb deviceをopenできたら先に進む
	if( open_usb_device() < 0) {
		DPR(("P:Cannot open USB\n"));
		return FALSE;
	}
	close_usb_device();

	if ( ! openFins() ){
		DPR(("P:Cannot open Fins\n"));
		//close_usb_device();
		return FALSE;
	}

	sem_init( &gD.semaUSB, 0, 1 );
	DPR(("P:startupParent:OK\n"));
	return TRUE;
}

static void terminateParent( void )
{
	if ( gD.senderProcess )
		pthread_join( gD.senderProcess, NULL );

	if ( gD.watchProcess )
		pthread_join( gD.watchProcess,  NULL );

	closeFins(gD.hFinsReceiver);
	closeFins(gD.hFinsSender);
	close_usb_device();
}


void *senderTask(void *arg_nouse){		return	sender();	}
void *watcherTask(void *arg_nouse){		return	watcher();	}

int main(int ac_nouse, char* av_nouse[])
{
	DPR(("P:start\n"));
	if ( ! startupParent() ){
		DPR(("P:Error:startupParent\n"));
		terminateParent();
		return 2;
	}

	{
		int				ret;

		DPR(("P:Launch Sender\n"));
		ret = pthread_create(&gD.senderProcess, NULL, senderTask, NULL);
		if ( ret < 0 ){
			DPR(("P:Error:Launch Sender:%d\n", ret));
			terminateParent();
			return 3;
		}

		DPR(("P:Launch Watcher\n"));
		ret = pthread_create(&gD.watchProcess, NULL, watcherTask, NULL);
		if ( ret < 0 ){
			DPR(("P:Error:Launch Watcher:%d\n", ret));
			terminateParent();
			return 4;
		}
	}

	DPR(("P:start Receiver\n"));

	receiver();

	/* Terminate */
	DPR(("P:terminating...\n"));
	terminateParent();
	DPR(("P:terminated\n"));
	return 0;
}

