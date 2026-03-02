/** @file
	@brief	ユーザ指定コマンド用サービスクラス・定義部
	@brief	FINS / CIP共通
*/
#include "CprocCommonInclude.h"

#include "CprocUserCmdService.h"
#include "CprocInfoSegments.h"
#include "UserCmdMemory.h"
#include "CCipFinsCapsuleRequest.h"
#include "SBSWDataMemory.h"

/*
** ext_prog
**	|
**	+---->	setMaxRequestCount()
**	|
**	+---->	makeRequest()
**				|
**	★			+->	decode()
**				|
**	★			+->	sendError()
**				|
**				+->	makeRequestBuf()
**				|		+->	getRequestBuf()
**				|				+->	createRequestBuf()
**				|
**	★			+->	setDecodeData()
**				|
**				+->	createRequestObj()
**				|		+->	createRequest()
**				|
**	★			+->	setAdvanceData()
**				|
**				+->	deleteRequestBuf()
**
**	CFinsRequestManager		mngr;
*/

inline bool checkSysMenu()
{
	SWDataMemory mem;
	BYTE data[2];
	mem.get(0, data);
	ConfigData cfg;
	bool ret;
	if (BIN2SHORT((char *)data) >= cfg.getSysMenuNo()){
		ret = true;
	} else {
		ret = false;
	}
	return ret;
}

/// CIP-FINSカプセル化時のCPROC内エラー応答向けに、コマンド要求情報を保存する領域
static char		svc_reqBuf[sizeof(CIPCMD_FINSCAPSULE)+4];

/// RUNにCIP-FINSカプセル化コマンドに対するエラーレスポンスを返す
/// CPROC内で発生したエラー専用
void makeCipFinsError( int code )
{
	const int	msgLen = 4;	// FINSエラーレスポンス(MRC,SRC,MRES,SRES)
	CIPCMD_FINSCAPSULE*	finsResp = (CIPCMD_FINSCAPSULE*)svc_reqBuf;

	// FINSヘッダのRSV,GCT,SIDはコマンドと同じ値を維持

	// FINSヘッダのICFをレスポンスメッセージ用ICFにする
	finsResp->finsPci.ICF = 0xC0;

	// FINSヘッダのFINSADDRを送信側/受信側で交換する
	BYTE	Nnu[3];
	Nnu[0] = finsResp->finsPci.DNA;
	Nnu[1] = finsResp->finsPci.DA1;
	Nnu[2] = finsResp->finsPci.DA2;
	finsResp->finsPci.DNA = finsResp->finsPci.SNA;
	finsResp->finsPci.DA1 = finsResp->finsPci.SA1;
	finsResp->finsPci.DA2 = finsResp->finsPci.SA2;
	finsResp->finsPci.SNA = Nnu[0];
	finsResp->finsPci.SA1 = Nnu[1];
	finsResp->finsPci.SA2 = Nnu[2];

	// MRC,SRCには、RUNからの要求時のものをそのまま用いる
	// MRES,SRESには、エラー番号codeに従ってエラーを格納
	// todo:	codeに関係なく同じエラー(0x110B)を返す
	BYTE MRES = 0x02;
	BYTE SRES = 0x05;
	if ( code < 0 ){
		MRES = 0x26;
		SRES = code;
	}else if ( code == 0 ){
		MRES = 0x11;
		SRES = 0x0B;
	}
	svc_reqBuf[sizeof(CIPCMD_FINSCAPSULE) + 2] = MRES;
	svc_reqBuf[sizeof(CIPCMD_FINSCAPSULE) + 3] = SRES;

	// 受信結果をRunに通知する
	UserCmdMemory	userCmdMem;
	CprocCipFinsCapsule	capsuleResp( userCmdMem.getMessagePtr() );
	capsuleResp.setMsgLen( msgLen );
	capsuleResp.setMsg( svc_reqBuf, 4 );

	// データ長をセットし、Runに受信完了を通知する
	userCmdMem.setUpdateLength( capsuleResp.getSize() );
}


/// [NSV800] 20080324 FINSもCPROC経由通信
/// RUNからのコマンドデータをデコードし、デコード情報にセット
/// 		pcSendの先頭ワード　：	ホスト番号
/// 		pcSendの第２ワード　：	メッセージ長
/// 		pcSendの第３ワード～：	FINSヘッダ(FINSPCI部分のみで、FGW用ヘッダは含まない)
/// 		pcSendの第８ワード～：	FINSメッセージ
BYTE* CprocUserCmdService::decode(BYTE* pcSend, DecodeInf& inf){
	short hostNo = *(short*)pcSend;

	CIP_DEBUG_PRINT("CprocUserCmdService::decode# hostNo=%d\n", hostNo );

	ConfigData cfg;
	if (hostNo == cfg.getMemoryLinkInfo()){
		///メモリリンク宛て
		CIP_DEBUG_PRINT("CprocUserCmdService::decode# Memlink\n" );
		inf.setHost(-2);	/// hostNoを-2にすると、requestBufに積まずに捨てる
		return pcSend;	///@todo メモリリンクには投げない(改善したい)
	}

	///エラーを返すために、コマンドを覚えておく
	memcpy( svc_reqBuf, pcSend, sizeof(svc_reqBuf) );

	CprocCipFinsCapsule	capsuleCmd( (char*)pcSend );

	int	len = capsuleCmd.getSizeRef();
	inf.setNum( len );
	inf.setHost(hostNo);
	inf.setTypeLen( len );
	return	pcSend;
}


/// リクエストバッファにリクエスト情報(送信するコマンド文字列など)を格納
/// FINSポート宛ての場合、_data == decode()で取り出したFINSメッセージ
/// EIP ポート宛ての場合、_data == RUNからの要求データ(ホスト番号～FINSメッセージの連なり)
BYTE* CprocUserCmdService::setDecodeData(DecodeInf& inf, int dataCount, BYTE* _data, CNSRequestBuf* request, bool& errorFlag){
	if( request == NULL ){
		CIP_DEBUG_PRINT("CprocUserCmdService::setDecodeData# request==NULL\n");
		return _data;
	}
	request->setData(inf.getNum(), (const BYTE*)_data, inf.getTypeLen());
	CIP_DEBUG_PRINT("CprocUserCmdService::setDecodeData# setData() size=%d\n", inf.getTypeLen() );
	return _data;
}



/// リクエストバッファにリトライ無し設定をセットする
bool CprocUserCmdService::setAdvanceData()
{
	CIP_DEBUG_PRINT("CprocUserCmdService::setAdvanceData\n");
	if( p_Request != NULL && p_Request[0] != NULL ){
		p_Request[0]->getHostInfo().setAutoRevMode(false);
		p_Request[0]->getHostInfo().setRetryTime(0);
	}
	return true;
}


/// [NSV800] 20080324 FINSもCPROC経由通信
/// CPROC内で発生したエラーをRUN/TrendProcに送信
bool CprocUserCmdService::sendError(int code, short hostNo){
	CIP_DEBUG_PRINT("CprocUserCmdService::sendError(code=%d,host=%d)\n", code, hostNo );
	makeCipFinsError( code );
	return true;
}


/// サービスの実行(CPROCのメイン関数より呼び出される)
int CprocUserCmdService::exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind)
{
	CIP_DEBUG_PRINT("CprocUserCmdService::exec(pcSend=%X,siz=%d,serviceKind=%d)\n", pcSend, bufSize, serviceKind );
	if( pcSend == NULL ) return -1;
	if( false == setMaxRequestCount(1)){
		return -1;
	}

	CIP_DEBUG_PRINT("CprocUserCmdService::exec#makeRequest(one_command)\n" );
	if ( makeRequest(serviceKind, pcSend, 1) < 0 ){
		///エラー処理;
	}

	p_MaxCount = 0;
	free(p_Request);
	free(p_RequestBuf);
	CIP_DEBUG_PRINT("CprocUserCmdService::exec#end\n" );
	return 0;
}
