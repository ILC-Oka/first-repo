/** @file
	@brief TAG照合/アドレス変換用クラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CTagService.h"
#include "CCIPRequestBuf.h"
#include "ccipcommon.h"
#include "AptComDef.h"
#include "RunMemory.h"
#include "MacroResponse.h"
#include "CCIPNEXRequestBuf.h"

using namespace CprocMessage;

#define TAG_COMP_NEED( HostType , ProtocolType) ((HostType == configdata::CJ2) || (HostType == configdata::NEX_NJ)) 	\
														&& ((ProtocolType == configdata::EIP) )

int TagCmpFormat = 0;

/**
	@brief リクエスト情報セット用オブジェクトを作成する。
	@param hostInfo [i/o] ホスト情報
	@return リクエスト情報セット用オブジェクトへのポインタ
*/
CNSRequestBuf* createRequestBuf( PLCConfig &hostInfo )
{

	if( TAG_COMP_NEED( hostInfo.getHostType() , hostInfo.getProtocol()) != true){
	 	CIP_DEBUG_PRINT("CTagService TAG_COMP_NO_NEED\n");
		return NULL;
	}

	CNSRequestBuf* requestBuf = NULL;
	if( hostInfo.getHostType() == configdata::NEX_NJ){
		TagCmpFormat = configdata::CIP_GET_VARIABLE_ACCESS_KEY_LIST;
		requestBuf = new CCIPNEXRequestBuf( TagCmpFormat, hostInfo.getProtocolType());
	}else{//CJ2
		TagCmpFormat = configdata::CIP_GET_VARIABLE_ADDRESS_LIST;
		requestBuf = new CCIPRequestBuf( TagCmpFormat, hostInfo.getProtocolType());
	}
	if( requestBuf != NULL ){
		requestBuf->setHostNo(hostInfo.getHostNo());
	}
	
	return requestBuf;
}

/**
	@brief エラー送信
	@param  code [in] エラーコード
	@param  host [in] ホスト番号
	@return true/false
*/
bool TagService::sendError(int code, short host)
{
	Thread_Unsuspendable lock;
	if( code == UNKNOWN_HOST ){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x0,0x0,0x00,0x00,0x00,0x00};
		err.set( HOST_FILE_ERROR_CONFIRM, host, res, 0);
	}else if( code == COMMAND_NOTFOUND ){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x11,0x03,0x00,0x00,0x00,0x00};
		err.set((int)CHECKTAG_CMD, host, res, 0);
	}
	return true;
}

/**
	@brief リクエスト情報用オブジェクトを作成する。
	@param nHostNo [in] ホスト番号
	@param reqBuf [i/o]リクエスト情報用オブジェクト格納配列へのポインタ
	@param maxCount [in] 配列の最大数
	@return 今回対象となるリクエスト情報セット用オブジェクトへのポインタ
	同一ホスト同一コマンドの場合は新しくオブジェクトを作成しない。
*/
CNSRequestBuf* TagService::getRequestBuf( short nHostNo, CNSRequestBuf *reqBuf[], int maxCount )
{
	if( reqBuf == NULL || maxCount == 0) return NULL;
	CIP_DEBUG_PRINT("TagService::getRequestBu nHostNo(%d)\n", nHostNo );

	//ホスト情報作成
	PLCConfig  hostInfo(nHostNo);
	for(int regNo = 0; regNo < maxCount; regNo++ ){
		if( reqBuf[regNo] == NULL ){
			reqBuf[regNo] = createRequestBuf(hostInfo);
			return reqBuf[regNo];
		}

		if( reqBuf[regNo]->getHostNo() == nHostNo && reqBuf[regNo]->getCommandKind() == TagCmpFormat ){
			return reqBuf[regNo];
		}
	}
	return NULL;
}

/**
	@brief バッファクラスからリクエストオブジェクトを作成する
	@param serviceKind [in] サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@param request [in] リクエストオブジェクトへのポインタ
	@param reqBuf [in] リクエスト作成用オブジェクトへのポインタ
	@param maxCount [in] 配列の最大数
 @return 作成コマンド数
*/
int TagService::createRequest(unsigned long serviceKind, CNSRequest *request[], CNSRequestBuf *reqBuf[],int maxCount)
{
	if( request == NULL || reqBuf == NULL ) return 0;
	
	int i = 0;
	int cmdCnt = 0;

	CIP_DEBUG_PRINT("TagService::createRequest(%d)\n", reqBuf[i]->getHostNo() );
	while( reqBuf[i] != NULL ){
		PLCConfig  hostInfo(reqBuf[i]->getHostNo());
		if( request[i] == NULL ){
			request[i] = mngr.get( serviceKind, reqBuf[i]->getCommandKind(),reqBuf[i]->getHostNo(), hostInfo.getProtocol());
		}

		CIP_DEBUG_PRINT("TagService::createRequest(%x)\n", request[i] );
		if( request[i] != NULL ){
			request[i]->setHostInfo(hostInfo);
			//プロセスIDとコマンドIDをセットする
			request[i]->setProcessID(getProcessID());
			request[i]->setCommandID(getCommandID());
			request[i]->setOptimizedData( NULL, NULL, NULL);	//コマンドを作成する。
			cmdCnt++;
		}else{
			sendError( COMMAND_NOTFOUND, reqBuf[i]->getHostNo() );
		}
		
		//RequestBufのdeleteはここで行っているので注意
		delete reqBuf[i];
		reqBuf[i] = NULL;
		i++;
		if( i >= maxCount ) break;
	}
	return cmdCnt;
}

/**
	@brief リクエストBuf作成
	@param nHostNo [in] ホスト番号
	@return リクエストバッファへのポインタ
*/
CNSRequestBuf* TagService::makeRequestBuf( short nHostNo )
{
	CNSRequestBuf* theRequest = NULL;

	theRequest = getRequestBuf( nHostNo, p_RequestBuf, p_MaxCount);
	CIP_DEBUG_PRINT("TagService::makeRequestBuf (%x)\n", theRequest );
	if (theRequest == NULL){
		//該当コマンドナシ
		CIP_DEBUG_PRINT("TagService::makeRequestBuf sendError\n");
		sendError( COMMAND_NOTFOUND, nHostNo );
	}
	return theRequest;
}

/**
	@brief リクエストオブジェクト作成
	@param serviceKind [in] サービス種別
	@return オブジェクトの数
*/

int TagService::createRequestObj(unsigned long serviceKind)
{
	return createRequest(serviceKind, p_Request, p_RequestBuf, p_MaxCount);
}
/**
	@brief リクエスト作成用バッファクラス削除
	@param なし
*/
void TagService::deleteRequestBuf()
{
	for( int i = 0; i < p_MaxCount; i++ )
	{
		if(p_RequestBuf[i] != NULL){
			delete p_RequestBuf[i];
			p_RequestBuf[i] = NULL;
		}
	}
}
/**
	@brief リクエストBuf／リクエスト格納配列用メモリ確保
	@param count [in] 要求チャネル数
*/
bool TagService::setMaxRequestCount(int count)
{
	if( count <= 0 ) return false;
	
	bool res = false;
	p_Request = (CNSRequest**)calloc(count, sizeof(CNSRequest*));
	if( p_Request != NULL ){
		p_RequestBuf = (CNSRequestBuf**)calloc(count, sizeof(CNSRequestBuf*));
		if( p_RequestBuf == NULL ){
			free(p_Request);
		}else{
			p_MaxCount = count;
			res = true;
		}
	}
	return res;
}

/** 
	@brief リクエスト作成用情報の作成
	@param serviceKind [in] サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@param pcSend [in] Runから送信されるアドレス情報群
	@param bufNum [in] 登録数
	@return 作成したFINSコマンドの数
*/
int TagService::makeRequest(unsigned long serviceKind, char *pcSend, unsigned short bufNum)
{
	int dataCount = 0;
	BYTE hostNo;
	BYTE* buf = (BYTE*)pcSend;

	CIP_DEBUG_PRINT("TagService::makeRequest serviceKind(%d) bufNum(%d)\n", serviceKind, bufNum );
	for (int i = 0; i < bufNum; i++){
		hostNo = (BYTE)buf[i];

		CIP_DEBUG_PRINT("TagService::makeRequest host(%d)\n", hostNo );
		if ( 0 > hostNo ){
			sendError(UNKNOWN_HOST, hostNo );
			return -1;
		}
		
		CNSRequestBuf* theRequest = makeRequestBuf( hostNo );
		if (theRequest == NULL){
			deleteRequestBuf();
			return -1;
		}
	}

	CIP_DEBUG_PRINT("TagService::makeRequest createRequestObj\n");
	
	//リクエスト作成
	int count = 0;
	if( (count = createRequestObj(serviceKind)) > 0 ){
		//エンキュー
		CFinsMessageQueue q;  ///< ネットワークレイヤへの送信キュー
		for( int j = 0; j < count; j++ ){
			if( !q.enqueue(p_Request[j])){
				sendError( ENQUEUE_EORROR, hostNo );
				return -1;
			}
		}
	}else{
		deleteRequestBuf();
		sendError(REQUEST_MAKE_ERROR, hostNo );
	}
	return (int)count;
}

/** 
	@brief 複合文字列デコード処理
	@param pcSend [in] コマンド文字列
	@param bufSize [in] pcSendのバッファサイズ
	@param kind サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@return モニタ登録したチャネル数
*/
int TagService::exec(char* pcSend, unsigned long bufSize, unsigned long serviceKind )
{
	CIP_DEBUG_PRINT("TagService::exec\n");

	if( p_MaxCount == 0 ){
		ConfigData config;
		if( !setMaxRequestCount( config.getHostNum())){
			return -1;
		}
	}

	int code = bufSize; 
	if( ( code = makeRequest( serviceKind, pcSend, bufSize )) < 0 )
	{
		///エラー処理;
	}
	
	memset(p_Request, 0, sizeof(CNSRequest*) * p_MaxCount);
	memset(p_RequestBuf, 0, sizeof(CNSRequestBuf*) * p_MaxCount);

	return (int)code;
}

