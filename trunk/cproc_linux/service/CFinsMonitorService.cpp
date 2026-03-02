/** @file
	@brief  Finsデコード処理クラス実装部
*/
#include "CprocCommonInclude.h"
#include "CFinsMonitorService.h"
#include "CFinsDecoder.h"
#include "CNSError.h"
#include "RunMemory.h"
#include "CFinsRequestManager.h"
#include "MutexLock.h"
#include "AptComDef.h"

/**
	@brief エラー送信
	@param  code [in] エラーコード
	@param  host [in] ホスト番号
	@return true/false
*/
bool CFinsMonitorService::sendError(int code, short host)
{
	return sendError( code, host, NULL );
}

bool CFinsMonitorService::sendError(int code, short host, BYTE* _finsAddr )
{
	Thread_Unsuspendable lock;
	if( code == UNKNOWN_HOST ){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x0,0x0,0x00,0x00,0x00,0x00};
		err.set( HOST_FILE_ERROR_CONFIRM, host, res, 0);
	}else if( code == COMMAND_NOTFOUND ){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x11,0x03,0x00,0x00,0x00,0x00};
		err.set((int)MONITOR_CMD, host, res, 0);
	}else if( code == DATATYPE_ERROR ){
		BYTE finsAddr[RESPCODE_ADDRESS_SIZE];
		memset( finsAddr, 0x00, sizeof(finsAddr) );
		if( _finsAddr != NULL ){
			memcpy( finsAddr, _finsAddr, sizeof(DWORD) );
		}
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x0,0x0,0x00,0x00,0x00,0x00};
		CNSError err;
		err.set( TAGTYPE_ERROR_CONFIRM, host, res, finsAddr,  0);
	}else if( code == NOTAG_ERROR ){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x0,0x0,0x00,0x00,0x00,0x00};
		err.set( TAGLISTCFG_ERROR_CONFIRM, host, res, 0);
	}
		
	return true;
}

/**
	@brief リクエストに対する個別処理
	@param なし
	@return true/false
*/
bool CFinsMonitorService::setAdvanceData()
{
	RunMemory mem;
	for( int i = 0; i < p_MaxCount; i++ )
	{
		if( p_Request[i] != NULL ){
			Thread_Unsuspendable lock;
			if (p_Request[i]->getProcessID() == ID_RUN_FOR_CPROC){
				p_Request[i]->setMonitorID(i);
				mem.setMonitorID(i);
			}else{
				p_Request[i]->setMonitorID(-1);
			}
		}else{
			break;
		}
	}
	return true;
}

/**
	@brief デコードした情報からFINSコマンド形式のバッファを作成する
	@param serviceKind サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@return リクエストバッファへのポインタ
*/
CNSRequestBuf* CFinsMonitorService::makeRequestBuf(unsigned long serviceKind, DecodeInf &decodeInf)
{
	CNSRequestBuf* theRequest = NULL;
	thePreRequest = NULL;

	short host = decodeInf.getHost();
	//ホスト情報作成
	PLCConfig  hostInfo(host);
	if (0 > hostInfo.getHostNo()){
		sendError(UNKNOWN_HOST, host);
	}else{
		if( decodeInf.getPriorMonitorFlg() == 1 ){
			makePriorReqestBuf(decodeInf, hostInfo);
		}
		decodeInf.setPriorMonitorFlg(0);
		theRequest = getRequestBuf(serviceKind, decodeInf, hostInfo, p_RequestBuf, p_MaxCount);
		if (theRequest == NULL){
			//該当コマンドなし
			sendError( COMMAND_NOTFOUND, host);
		}
	}
	return theRequest;
}

/**
	@breif データセットをセットする
	@param inf [in] デコード情報
	@param dataCount [in] トータルセットデータ数
	@param _data [in] データ(未使用)
	@param requestBuf [in] データをセットするリクエスト作成用バッファ
	@return _dataへのポインタ
	@todo 1.	2006.01.16 [NSV660]マルチベンダ(Siemens)対応
*/
BYTE* CFinsMonitorService::setDecodeData(DecodeInf& inf, int dataCount, BYTE* _data, CNSRequestBuf* requestBuf, bool& errorFlag)
{
	if( _data == NULL || requestBuf == NULL) return NULL;

	// 2010.01.18 [NSV840]NEX-NJ対応 サイズを6から拡張 kajikawa
	BYTE command[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE];

	int count = dataCount;
	for( int i = 0; i < inf.getNum(); i++, count++)
	{
// 2006.02.08	[NSV660]Debug
// todo 1.	[NSV660]マルチベンダ(Siemens)対応
		bool bRef = false;
		if(inf.isByte() == true){
			bRef = inf.getCommand(i * 2, command );
		}else{
			bRef = inf.getCommand(i, command );
		}
		if ( bRef == false ){ 
			short host = inf.getHost();
			PLCConfig  hostInfo(host);
			if( !hostInfo.getAutoRevMode() && (false == errorFlag) ){
				//自動復帰なしのときのみエラーメッセージを表示する。
				//アドレス取得失敗エラー(タグ)
				sendError( NOTAG_ERROR, inf.getHost() );
				errorFlag=true;
			}
		}
		
		//アドレス/タグ情報
		requestBuf->setTagFlg( inf.getTagFlg() );
		
		requestBuf->setData(count+1, command, inf.getTypeLen());
		if( thePreRequest != NULL ) thePreRequest->setData(count+1, command, inf.getTypeLen());
	}
	return _data;
}

/**
	@breif リクエストオブジェクト作成
	@param serviceKind [in] 動作種別
	@return 作成コマンド数
*/
int CFinsMonitorService::createRequestObj(unsigned long serviceKind)
{
	//優先読み出しをさきに投入
	priorRequestAct(serviceKind);
	return createRequest(serviceKind, p_Request, p_RequestBuf, p_MaxCount);
}

/**
	@breif 優先処理リクエストオブジェクト作成
	@param serviceKind [in] 動作種別
	@return 作成コマンド数
*/
bool CFinsMonitorService::priorRequestAct(unsigned long serviceKind)
{
	if( preRequestBuf == NULL ) return true;
	if( preRequestBuf[0] == NULL ) return true;

	{
		RunMemory mem;
		Thread_Unsuspendable lock;
		mem.setHlk(true);
	}
	CNSRequest** preReq = (CNSRequest**)calloc(p_MaxCount, sizeof(CNSRequest*));
	if( preReq != NULL ){
		int count = 0;
		if((count = createRequest(serviceKind, preReq, preRequestBuf, p_MaxCount)) > 0){
			for( int j = 0; j < count; j++ )
			{
				preReq[j]->getHostInfo().setAutoRevMode(false);//自動復帰ナシ
				preReq[j]->call(preReq[j]);
				preReq[j]->clear();
			}
		}
		free(preReq);
	}
	free(preRequestBuf);
	preRequestBuf = NULL;
	preReq = NULL;
	_SLEEP(1);
	return true;
}
/**
	@breif 優先読出し用リクエストバッファ作成
	@param inf [in] デコード情報
	@param hostinfo [in] ホスト登録情報
	@return true/false
*/
bool CFinsMonitorService::makePriorReqestBuf(DecodeInf& inf,PLCConfig  &hostInfo)
{
	thePreRequest = NULL;
	//上位リンク時優先読み出し処理(ポップアップ)
	if(hostInfo.getHostNo() == 0 || hostInfo.getProtocol() == configdata::HLK){
		if( preRequestBuf == NULL ){
			preRequestBuf = (CNSRequestBuf**)calloc(p_MaxCount, sizeof(CNSRequestBuf*));
			if( preRequestBuf == NULL ) return false;
		}
		thePreRequest = getRequestBuf(CprocMessage::MONITOR, inf, hostInfo, preRequestBuf,p_MaxCount);
	}
	return true;
}

/** 
	@brief 複合文字列デコード処理
	@param  pcSend [in] コマンド文字列
	@param bufSize [in] pcSendのバッファサイズ
	@param kind サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@return モニタ登録したチャネル数
*/
int CFinsMonitorService::exec(char *pcSend, unsigned long bufSize, unsigned long kind)
{
	if( pcSend == NULL ) return -1;
	if( p_MaxCount == 0 ){
		ConfigData config;
		int count = config.getHostNum() * 3 + 2; //生成されうるコマンド数(0101,0104,0111,SB,SW)
		if( false == setMaxRequestCount(count)){
			return -1;
		}
	}
	unsigned short bufNum;
	bufNum = *((short *)pcSend);
	int code = bufNum; 
	if( (code = makeRequest(kind, (char*)(pcSend+sizeof(short)), bufNum)) < 0 )
	{
		///エラー処理;
	}
	memset(p_Request, 0, sizeof(CNSRequest*) * p_MaxCount);
	memset(p_RequestBuf, 0, sizeof(CNSRequestBuf*) * p_MaxCount);

	return (int)code;
}
