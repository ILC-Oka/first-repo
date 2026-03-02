#include "CprocCommonInclude.h"

#include "CCipFinsCapsuleRequest.h"
#include "UserCmdMemory.h"
#include "cproccipfinscapsule.h"

#include "CprocUserCmdService.h"
#include "CFinsRequestManager.h"
#include "ccipcommon.h"

/** @class
	@brief プロトコルレイヤ・CCipUserCmdService CIP-FINSカプセル送受信要求 レスポンスクラス・実装部
*/
/*
//CIPレスポンスは、AdditionalStatusのワードサイズにより、<params>の位置が変化する
// <Gen> <00> <WordSizeOfAdditionalStatus> [<Additional Status>..] <params>
struct cip_send_capsule_packet_rsp {
	WORD		sessionID;				//セッションID
	WORD		handleNo;				//ハンドルNo
	WORD		sequentialNo;			//シーケンシャルNo
	FINSPCI_L	finsPci;				//FINSヘッダ
	BYTE		finsMsg[2048]			//FINSメッセージ
};
*/
/**	
	@brief 受信データの通知
	@param _host [in] ホスト番号		(未使用)
	@param buf   [in] 通知データ先頭ポインタ
	@param size  [in] 通知データのバイト数
	@param _cmdType [in] コマンド種別	(未使用)
	@param hostType [in] ホスト種別		(未使用)
	@param finsAddr [in] アドレス情報	(未使用)
	@return 成功／失敗
	隣り合っているデータについては連続書き込み発行
*/
bool CCipFinsCapsuleResponse::set(short _hostNo, unsigned char *buf, int size, int _cmdType, int hostType, unsigned char* finsAddr)
{
	CUSERCMD_DEBUG_PRINT("CCipFinsCapsuleResponse::set(buf=%X,size=%d,*)\n", buf, size );
	// CIP-FINSカプセルのCIPレスポンスメッセージからFINSレスポンスを取り出す

	/// FINSヘッダ		: buf[14..23]
	/// FINSメッセージ	: buf[24..27](MRC,SRC,MRES,SRES) buf[28..] SRES以降
	/// 正常なFINSレスポンスには、少なくとも28バイト必要
	if ( size < 28 ){
		CUSERCMD_DEBUG_PRINT("CCipFinsCapsuleResponse:set#makeCipFinsError: size=%d\n", size );
		makeCipFinsError( 0 );
		return true;
	}

	/// FINSヘッダのポインタと、FINSヘッダ以降のデータサイズを求める
	FINSPCI_L*	pFinsPci = (FINSPCI_L*)(buf+14);
	char*		pFinsMsg = (char*)(buf+24);
	size -= 24;
	CUSERCMD_DEBUG_PRINT("CCipFinsCapsuleResponse:set#FinsResponse:size=%d,MRC/SRC[%02X%02X]MRES/SRES[%02X%02X]\n"
		, size, pFinsMsg[0], pFinsMsg[1], pFinsMsg[2], pFinsMsg[3] );

	/// RUNに返すレスポンスを格納する
	UserCmdMemory	userCmdMem;
	CprocCipFinsCapsule	capsuleResp( userCmdMem.getMessagePtr() );
	capsuleResp.setHostNo( _hostNo )	;	// ホスト番号
	capsuleResp.setMsgLen( size );			// FINSメッセージ長
	capsuleResp.setFinsPci( pFinsPci );		// FINSヘッダ
	capsuleResp.setMsg( pFinsMsg, size );	// FINSメッセージ

	// データ長をセットし、RUNに受信完了を通知する
	size = capsuleResp.getSize();
	CUSERCMD_DEBUG_PRINT("CCipFinsCapsuleResponse:set#userCmdMem.setUpdateLength(%d)\n", size );
	userCmdMem.setUpdateLength( size );

	return true;
}



//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//	//
static inline WORD chgEndian16( const WORD value){
	return ((value >> 8) & 0xFF) | ((value & 0xFF)<< 8);
}

/** @class
	@brief プロトコルレイヤ・CCipUserCmdService CIP-FINSカプセル送受信要求 コマンドクラス・宣言部
*/

const BYTE	CAP_HEAD[] = {	/// Send_Capsule_Packetコマンド用のCIP Headerです。詳細についてはCIP仕様書を確認してください。
		0x4D			//0: ServiceCode: Send_Capsule_Packet ID
	,	0x03			//1: IOISize(WordSize): 3 (LogicalSegment（1byte）とID（1byte）で1単位（Word）)
	,	0x21			//2: LogicalSegment/ClassID/8bit   : 001 000 01 詳細は仕様書参照。
	,	0x00			//3:
	,	0x05			//4: ClassID: Low_Byte: CIP Capsule Object: $405 (Class指定しない場合は0)
	,	0x04			//5: ClassID: HighByte: CIP Capsule Object: $405 (Class指定しない場合は0)
	,	0x24			//6: LogicalSegment/InstanceID/8bit: 001 001 00 詳細は仕様書参照。
	,	0x01			//7: InstanceID(値は可変なので、constデータをコピーした先で変更すること)
};


struct cip_send_capsule_packet_cmd {
	BYTE		head[sizeof(CAP_HEAD)];	//ヘッダ
	WORD		sessionID;				//セッションID
	WORD		handleNo;				//ハンドルNo
	WORD		sequentialNo;			//シーケンシャルNo
	WORD		accessWatchTimer;		//アクセス監視タイマ
	WORD		protocolType;			//プロトコル種別
	FINSPCI_L	finsPci;				//FINSヘッダ
	BYTE		finsMsg[2048];			//FINSメッセージ
};


/**
	@brief コンストラクタ
*/
CCipFinsCapsuleRequest::CCipFinsCapsuleRequest() : CCIPRequest(0){}

/**
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CCipFinsCapsuleRequest::CCipFinsCapsuleRequest(CNSPort *_port) : CCIPRequest(0, _port){}

/**
	@brief コマンドクリア
*/
void CCipFinsCapsuleRequest::clear()
{
	type.dataClear();
	CCIPRequest::clear();
}



/**
	@brief CipFinsCapsule Serviceコマンドメッセージを送信バッファにセットします。
	@param pcSend [in] 送信メッセージ生成情報
	@param pcSLen [in] 送信メッセージ生成情報のバイト長
	@return true/false
*/
bool CCipFinsCapsuleRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	CUSERCMD_DEBUG_PRINT("CCipFinsCapsuleRequest::setData(_data=%X,len=%d,*)\n", _data, len );

	if( (_data == NULL) || (len <= 0) ){
		return false;
	}

	// ホストの通信タイムアウト時間を取得
	PLCConfig& _plc = getHostInfo();
	WORD nTimeout = _plc.getTimeOut();

	CprocCipFinsCapsule	capsuleCmd( (char*)_data );
	size_t	cipLen = capsuleCmd.getMsgLen();
	CUSERCMD_DEBUG_PRINT("CCipFinsCapsuleRequest::setData#FinsMsgLen=%d\n", cipLen );

	struct cip_send_capsule_packet_cmd	packet;
	memcpy( packet.head, CAP_HEAD, sizeof(CAP_HEAD) );
	packet.sessionID = 0;
	packet.handleNo = 0;
//====================================================
// [NSV3 Porting] <send data to cproc was swapped>
//====================================================
#ifndef _LINUX
	packet.sequentialNo = 0x0080;
	packet.accessWatchTimer = chgEndian16( nTimeout/100 );	//100msec?P??
	packet.protocolType = 0x0100;
#else
	packet.sequentialNo = 0x8000;
	packet.accessWatchTimer = ( nTimeout/100 );
	packet.protocolType = 0x0001;
#endif/*_LINUX*/
	capsuleCmd.getFinsPci( &packet.finsPci );
	memcpy( packet.finsMsg, capsuleCmd.getMsg(), cipLen );
	CUSERCMD_DEBUG_PRINT( "CCipFinsCapsuleRequest::setData#FINSADDR(%d.%d.%d):CMD[%02X%02X]...Len=%d\n"
		, packet.finsPci.DNA, packet.finsPci.DA1, packet.finsPci.DA2, packet.finsMsg[0], packet.finsMsg[1], cipLen );

	cipLen += offsetof( cip_send_capsule_packet_cmd, finsMsg );

	/// フレームバッファに収まるか確認
	if( CCIPRequest::getFrameSize() < cipLen ){
		CUSERCMD_DEBUG_PRINT("CCipFinsCapsuleRequest::setData#buffer[size=%d] > available(%d)\n", cipLen, CCIPRequest::getFrameSize() );
		return false;
	}

	CUSERCMD_DEBUG_PRINT("CCipFinsCapsuleRequest::setData#CipMsgLen=%d\n", cipLen );
	CUSERCMD_DEBUG_PRINT("CCipFinsCapsuleRequest::setData#CipMsg[\n" );
	for( int iii = 0; iii < cipLen; iii++ ){ CUSERCMD_DEBUG_PRINT("%02X.",((const BYTE*)&packet)[iii]); }
	CUSERCMD_DEBUG_PRINT("]\n");

	return	set( (const BYTE*)&packet, cipLen );
}

/**
	@brief コマンドを送信してそのレスポンスデータを共有メモリに渡す処理
	@param なし
	@return true/false
*/
bool CCipFinsCapsuleRequest::call()
{
	int  recSize=0;						/// レスポンスデータサイズ
	BYTE recBuf[RECEIVE_BUF_SIZE]={0};	/// レスポンスデータ用バッファ
	BYTE addrInfo[6] = {0};				/// デバイスアドレス情報(アドレス情報は、セットしない)

	CIP_DEBUG_PRINT("CCipFinsCapsuleRequest::call_1\n");

	/// レスポンスバッファの初期化を行います。
	memset(static_cast<void*>(recBuf), 0, sizeof(recBuf));

	/// コマンド送信して、そのレスポンスデータを取得します。
	if(false != CCIPRequest::call(recBuf, sizeof(recBuf), &recSize, addrInfo, 0)){
		CIP_DEBUG_PRINT("CCipFinsCapsuleRequest::call_2\n");
		CCipFinsCapsuleResponse		resObj(type, getProcessID(), getCommandID(), 0, 0 );
		return	CCIPRequest::setRespData( &resObj, recBuf, recSize, 0 );
	}

	CIP_DEBUG_PRINT("CCipFinsCapsuleRequest::call_3\n");

	return false;
}
