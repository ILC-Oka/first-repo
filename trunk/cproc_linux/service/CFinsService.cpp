/** @file
	@brief  Finsデバイスサービスクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsService.h"
#include "CFinsRequestBuf.h"
#include "CFinsOmRequestBuf.h"

// 2006.01.17	[NSV660]マルチベンダ(Siemens)対応
#include "CFinsSiemensRequestBuf.h"

// 2008.05.29   [NSV700]FA-M3対応
#include "CFinsFA_M3RequestBuf.h"

// 2006.03.28	[NSV660]新温調ユニット(EJ1/E5CN)対応 \n
#include "CFinsExRequestBuf.h"

// 2006.03.28	[NSV800]CJ2/EIP対応 \n
#include "CCIPRequestBuf.h"

// 2010.03.04	[NSV840]NEX-NJ対応 \n
#include "CCIPNEXRequestBuf.h"

#include "RunMemory.h"
#include "MacroResponse.h"
//====================================================
// [NSV3 Porting] Macro for swapping a word. Fix for 11623
//====================================================
#ifdef _LINUX
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
#endif /* _LINUX */
using namespace CprocMessage;

/**
	@brief リクエスト情報セット用オブジェクトを作成する。
	@param serviceKind [in] サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@param inf [i/o] デコード情報
	@param hostInfo [i/o] ホスト情報
	@return リクエスト情報セット用オブジェクトへのポインタ
	
	@todo 1.	2006.01.17 [NSV660]マルチベンダ(Siemens)対応 \n
	@todo 2.	2006.03.24 [NSV660]新温調ユニット(EJ1/E5CN)対応 \n
	@todo 3.	2006.06.19 [NSV660]三菱計算機リンク対応 \n
	@todo 4.	2007.08.06 [NSV700]三菱Qシリーズ対応 \n
	@todo 5.	2007.**.** [NSV800]CJ2/EIP対応 \n
	@todo 6.	2008.02.29 [NSV700]横河FA-M3対応 \n
*/
CNSRequestBuf* createRequestBuf(unsigned long serviceKind, DecodeInf &inf, PLCConfig &hostInfo)
{
	CFinsRequestManager mngr; ///< リクエスト
	
	int cmdFormat = mngr.selectCmdFormat(inf, hostInfo.getProtocol(), hostInfo.getProtocolType(), serviceKind, hostInfo.getAutoRevMode() );
	if( cmdFormat < 0 ){
		return NULL;
	}
	CNSRequestBuf* requestBuf = NULL;

	// 2008.02.29 [NSV800] CJ2_EIP対応
	// 2010.03.04 [NSV840] NEX-NJ対応
	if( hostInfo.getProtocol() == configdata::EIP ){
		if( hostInfo.getHostType() == configdata::NEX_NJ ){
			requestBuf = new CCIPNEXRequestBuf(cmdFormat, hostInfo.getProtocolType());
		}else{
			requestBuf = new CCIPRequestBuf(cmdFormat, hostInfo.getProtocolType());
		}
	// todo 1.	[NSV660]マルチベンダ(Siemens)対応
	}else if( IS_SIEMENS_REQUEST( hostInfo.getHostType() ) ){
		// todo 6. 2008.05.29   [NSV700]FA-M3対応
		if( hostInfo.getHostType() == configdata::YOKOGAWA_FA_M3 ){
			requestBuf = new CFinsFA_M3RequestBuf(cmdFormat, hostInfo.getProtocolType());
		}else{
			requestBuf = new CFinsSiemensRequestBuf(cmdFormat, hostInfo.getProtocolType());
		}

	// 2006.03.27	todo 2.
	// 2006.06.19	todo 3.
	// todo 4.	[NSV700]三菱Qシリーズ対応
	}else if( IS_EXT_REQUEST( hostInfo.getHostType() ) ){
		requestBuf = new CFinsExRequestBuf(cmdFormat, hostInfo.getProtocolType());
	}else if( hostInfo.getHostType() < MULTI_VENDOR_HOST_BIT
		   || hostInfo.getHostType() == configdata::CJ2 ){
		//Omron系依存処理アリ
		requestBuf = new CFinsOmRequestBuf(cmdFormat, hostInfo.getProtocolType());
		
	}else{
		requestBuf = new CFinsRequestBuf(cmdFormat, hostInfo.getProtocolType());
	}
		
	requestBuf->setHostNo(hostInfo.getHostNo());
	return requestBuf;
}


//優先モニタ対象データ登録
bool CFinsService::setPriorMonitorChnl(int hostID, BYTE* chnlData)
{
	return mngr.setPriorMonitorChnl(hostID, chnlData);
}

/**
	@brief リクエスト情報用オブジェクトを作成する。
	@param serviceKind サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@param inf [in] デコード情報
	@param hostInfo [in] ホスト情報
	@param reqBuf [i/o]リクエスト情報用オブジェクト格納配列へのポインタ
	@param maxCount [in] 配列の最大数
	@return 今回対象となるリクエスト情報セット用オブジェクトへのポインタ
	同一ホスト同一コマンドの場合は新しくオブジェクトを作成しない。
*/
CNSRequestBuf* CFinsService::getRequestBuf(
	unsigned long serviceKind,
	DecodeInf &inf,
	PLCConfig &hostInfo,
	CNSRequestBuf *reqBuf[],
	int maxCount
)
{
	if( reqBuf == NULL || maxCount == 0) return NULL;
	int cmdFormat = mngr.selectCmdFormat(inf, hostInfo.getProtocol(), hostInfo.getProtocolType(), serviceKind, hostInfo.getAutoRevMode() );
	if( cmdFormat < 0 ) return NULL;
	short hostNo = hostInfo.getHostNo();
	
	for(int regNo = 0; regNo < maxCount; regNo++ )
	{
		if( reqBuf[regNo] == NULL ){
			reqBuf[regNo] = createRequestBuf(serviceKind, inf, hostInfo);
			return reqBuf[regNo];
		}
		if( reqBuf[regNo]->getHostNo() == hostNo && 
		reqBuf[regNo]->getCommandKind() == cmdFormat){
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
 	@todo 1. 2009/02/09 [NSV820] ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲしない仕様に変更
*/
int CFinsService::createRequest(unsigned long serviceKind, CNSRequest *request[], CNSRequestBuf *reqBuf[],int maxCount)
{
	if( request == NULL || reqBuf == NULL ) return 0;
	int i = 0;
	int cmdCnt = 0;
	BYTE temp_AddressTag[RESPCODE_ADDRESS_SIZE];
	
	while( reqBuf[i] != NULL )
	{
		if(reqBuf[i]->getDataLen() > 0){
			PLCConfig  hostInfo(reqBuf[i]->getHostNo());
			if( request[i] == NULL ){
				request[i] = mngr.get(serviceKind, reqBuf[i]->getCommandKind(),reqBuf[i]->getHostNo(), hostInfo.getProtocol());
			}
			if( request[i] != NULL ){
				/// todo 1. [NSV820] ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送
				/// READCMEM/WRITECMEM且リトライ無指示ｺﾏﾝﾄﾞID番号であれば、ﾘﾄﾗｲ無ﾌﾗｸﾞONにする
				if( (serviceKind==READ || serviceKind==WRITECMEM) && getCommandID()==RUN_NORETRY_ID ) {
					hostInfo.setnoRetryTime(true);		// ﾘﾄﾗｲしない
					setCommandID( getCommandID()^RUN_NORETRY_ID );	// RUN_NORETRY_IDﾋﾞｯﾄのみ落としておく
				}else {
					hostInfo.setnoRetryTime(false);		// ﾘﾄﾗｲする
				}
				
				request[i]->setHostInfo(hostInfo);
				//プロセスIDとコマンドIDをセットする
				request[i]->setProcessID(getProcessID());
				request[i]->setCommandID(getCommandID());
				request[i]->setTagInfo(reqBuf[i]->getTagFlg());
				
				//[NSV840]NEX-NJ対応 エラーダイアログにタグ名を表示させる
				reqBuf[i]->getAddressTag(temp_AddressTag);
				request[i]->setAddressTag(temp_AddressTag, sizeof(temp_AddressTag));
				
				
				if(false == request[i]->setData(reqBuf[i]->getDataBuf(),reqBuf[i]->getDataLen(),reqBuf[i]->getRegAddressInfo())){
					sendError( COMMAND_NOTFOUND, reqBuf[i]->getHostNo());
				}
				request[i]->setOptimizedData(reqBuf[i]->getPriorAddressBuf(), reqBuf[i]->getNomarlAddressBuf(),reqBuf[i]->getDwordAddressBuf());
				cmdCnt++;
			}else{
				sendError( COMMAND_NOTFOUND, reqBuf[i]->getHostNo());
			}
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
	@breif デコード処理
	@param _host [in] デコード対象文字列
	@param inf [out]デコード情報
	@return 次のデコード対象文字列(MON_CONTENT)
*/
BYTE* CFinsService::decode(BYTE* _host,DecodeInf& inf)
{
	if( _host == NULL ){
		return (BYTE*)false;
	}
	CFinsDecoder decoder;
	MON_CONTENS *buf = (MON_CONTENS *)_host;
	
	// RUNからの要求指定数をセット
	inf.setNum( buf->len / 2 );
	// アドレス文字列デコード処理
	decoder.decode( ( BYTE* )buf->host, inf );
	
	inf.setPriorMonitorFlg( buf->spare );
	buf++;
	
	return ( BYTE* )buf;
}

/**
	@breif データセットをセットする
	@param inf [in] デコード情報
	@param dataCount [in] トータルセットデータ数
	@param _data [in] データ
	@param requestBuf [in] データをセットするリクエスト作成用バッファ
	@return 
	@todo 1.	2006.01.16	[NSV660]マルチベンダ(Siemens)対応
*/
BYTE* CFinsService::setDecodeData(DecodeInf& inf, int dataCount, BYTE* _data, CNSRequestBuf* requestBuf, bool& errorFlag)
{
	if( _data == NULL || requestBuf == NULL) return NULL;

	// 2010.01.18 [NSV840]NEX-NJ対応 サイズを6から拡張 kajikawa
	BYTE command[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE] = {0};

	int count = dataCount;
//====================================================
// [NSV3 Porting] Fix for Device data transfer failure.
//====================================================
#ifdef _LINUX
	short temp = inf.getNum();
	temp = SWAPWORD(temp);
	for( int i = 0; i < temp; i++, count++)
#else /* _LINUX */
	for( int i = 0; i < inf.getNum(); i++, count++)
#endif /* _LINUX */
	{
		// todo 1.	[NSV660]マルチベンダ(Siemens)対応
		bool bRef = false;
		if(inf.isByte() == TRUE){
			bRef = inf.getCommand(i * 2, command );
		}else{
			bRef = inf.getCommand(i, command );
		}
		if ( bRef == false ){
			short host = inf.getHost();
			PLCConfig  hostInfo(host);
			if( !hostInfo.getAutoRevMode()  && (false == errorFlag) ){
				//自動復帰なしのときのみエラーメッセージを表示する。
				//アドレス取得失敗エラー(タグ)
				sendError( NOTAG_ERROR, inf.getHost() );
				errorFlag=true;
			}
		}

		//アドレス/タグ情報
		requestBuf->setTagFlg( inf.getTagFlg() );
		
		requestBuf->setData(count+1, command, inf.getTypeLen());
	}	
	return _data;
}

/**
	@brief リクエストBuf作成
	@param serviceKind [in] サービス種別
	@param decodeInf [in] デコード情報
	@return リクエストバッファへのポインタ
*/
CNSRequestBuf* CFinsService::makeRequestBuf(unsigned long serviceKind, DecodeInf &decodeInf)
{
	CNSRequestBuf* theRequest = NULL;
	short host = decodeInf.getHost();
	//ホスト情報作成
	PLCConfig  hostInfo(host);
	if (0 > hostInfo.getHostNo()){
		sendError(UNKNOWN_HOST, host);
	}else{
		theRequest = getRequestBuf(serviceKind, decodeInf, hostInfo, p_RequestBuf, p_MaxCount);
		if (theRequest == NULL){
			//該当コマンドナシ
			sendError( COMMAND_NOTFOUND, host);
		}
	}
	return theRequest;
}

/**
	@brief リクエストオブジェクト作成
	@param serviceKind [in] サービス種別
	@param decodeInf [in] デコード情報
	@return オブジェクトの数
*/

int CFinsService::createRequestObj(unsigned long serviceKind)
{
	return createRequest(serviceKind, p_Request, p_RequestBuf, p_MaxCount);
}
/**
	@brief リクエスト作成用バッファクラス削除
	@param なし
*/
void CFinsService::deleteRequestBuf()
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
bool CFinsService::setMaxRequestCount(int count)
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

	@todo 1. 2011.02.15 [APT10-043] EIP/Ethernet接続時、通信エラーが発生した状態では書き込みリクエストを破棄する
	@todo 2. 2011.12.24 [APT11-041] EIP接続で通信エラー時にマクロの処理がおかしくなる件を修正
	@todo 3. 2012.07.03 [APT12-013] READHOSTWがエラーとなる件に際し処理の見直し、修正
	@todo 4. 2012.09.11 [APT12-027] 2ワードのデバイスデータ転送時に通信がずれる件を修正
*/
int CFinsService::makeRequest(unsigned long serviceKind, char *pcSend, unsigned short bufNum)
{
	int dataCount = 0;
	short host;
	BYTE* buf = (BYTE*)pcSend;

	bool	errorFlag=false;
	for (int i = 0; i < bufNum; i++)
	{
		// RUNからの文字列(3:DM100など)をデコードし、デバイスの各情報をDecodeInfに保持し、
		// それらの情報からCPROC内で扱うリクエストクラスを作成する
		DecodeInf decodeInf;
		buf = decode((BYTE *)buf, decodeInf);
		host = decodeInf.getHost();

		// todo 3. hostがエラーになった場合の領域外アクセス例外の防止処理
		if( DECODER_DATATYPE_ERROR == host ){
			short sHostID = decodeInf.getHostID();
			//データ型不一致エラー
			BYTE finsAddr[RESPCODE_ADDRESS_SIZE];
			DWORD addr = decodeInf.getAddr();
			memcpy( finsAddr, &addr, sizeof(DWORD) );
			CIP_DEBUG_PRINT( "CFinsService DATATYPE_ERROR host(%d) %02x %02x %02x %02x\n", sHostID, finsAddr[0], finsAddr[1], finsAddr[2], finsAddr[3] );
			sendError( DATATYPE_ERROR, sHostID, finsAddr );
			return -1;
		
		// $SB,$SWでも無く、異常なホストIDの場合
		}else if( ( 0 > host || host > MAX_HOST_NUM ) && ( host != SB_HOST_ID && host != SW_HOST_ID ) ){
			sendError( UNKNOWN_HOST, host );
			return -1;
		}
		
		// todo 1. 書き込みリクエストの破棄
		// todo 2. 処理シーケンスが崩れてしまう処理を修正
		// todo 3. 対象ホストに対してモニタ登録されているかをチェックする
		int Ret = CheckHostErrorStatus( serviceKind, host, decodeInf.getHostID(), bufNum, i );
		switch( Ret ){
		case OK_SERVICE_REQUEST:
			// 通常処理→デコードが完了したので、makeRequestbufを実行します。
			break;
		case GET_NEXT_SERVICE_REQUEST:
			// 次の書き込みリクエストをチェックするため、ポインタを進める
			// todo 4. 2ワード(4ワード)の場合、通信バッファデータが長い
		  	buf += ( sizeof( MON_CONTENS ) + sizeof( short ) * ( decodeInf.getNum() - 1 ) );

			// forの先頭へ→要求が連続しているので、次の要求を取得しデコードします。
			continue;
		case NG_SERVICE_REQUEST:
			// 上位関数に戻る→全ての要求を捨てきったので戻ります。
		default:
			// 上位関数に戻る→通常ありえないケース。
			return 0;
		}
		
		CNSRequestBuf* theRequest = makeRequestBuf( serviceKind, decodeInf );
		if( theRequest == NULL ){
			deleteRequestBuf();
			return -1;
		}

		//データセット
		buf = setDecodeData( decodeInf, dataCount, ( BYTE* )buf, theRequest, errorFlag );
		dataCount += decodeInf.getNum();							  
		if( buf == NULL ){
			break;
		}
	}

	//リクエスト作成
	int count = 0;
	if( (count = createRequestObj(serviceKind)) > 0 ){
		//個別情報セット
		setAdvanceData();
		//エンキュー
		CFinsMessageQueue q;  ///< ネットワークレイヤへの送信キュー
		for( int j = 0; j < count; j++ )
		{
			if( !q.enqueue(p_Request[j])){
				sendError( ENQUEUE_EORROR, host);
				return -1;
			}
		}
	}else{
		deleteRequestBuf();
		sendError(REQUEST_MAKE_ERROR, host);
	}
	return (int)count;
}


/** 
	@brief	ホストのエラー状態チェック処理
			通信自動復帰有り設定のとき、ETN,CLKで、モニタ登録がされているホスト、
			通信エラーが発生しているホストの場合はリクエストを破棄する。
	
	@param serviceKind			[in] サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@param host					[in] ホスト番号
	@param hostID				[in] ホストID	
	@param bufNum				[in] 登録数
	@param _index				[in] カレントホストインデックス
	
	@return 結果(0:チェックOK／1:リクエスト作成終了／2:次の書き込みリクエストへ)
	
	@note	2012.07.03 [APT12-013] READHOSTWがエラーとなる件に際し修正、メソッド化し新規作成
	@todo 1.	2012.09.07 [APT12-027] 2ワードのデバイスデータ転送時に通信がずれる件を修正
*/
int CFinsService::CheckHostErrorStatus( unsigned long serviceKind, short host, short hostID, unsigned short bufNum, int _index )
{
	// $SB,$SWはチェック不要
	if( host == SB_HOST_ID || host == SW_HOST_ID ){ return 0; }
	if( bufNum < 0 || _index < 0 ){ return 0; }

	RunMemory mem;
	Thread_Unsuspendable lock;
	PLCConfig hostInfo( host );

	switch( serviceKind ){
	// 通常モニタもしくは常時ログが登録されているかをチェックし保持しておく
	case CprocMessage::MONITOR:
		mem.setMonitorRegistFlag( hostID );
		break;
	case USUALMONITOR:
		mem.setUsualMonitorRegistFlag( hostID );
		break;
		
	case WRITE:
	case READ:
	case WRITECMEM:
		// 通信エラーが発生しているかどうかは、通信してみないとわからないため、
		// 通常モニタおよび常時ログにてモニタされていれば、通信リクエストを捨てる機能を有効とする
		if( mem.getAllMonitorRegistFlag( hostID )
			// 通信エラー発生中、自動復帰あり、プロトコルEthernet,CLKの場合
			&& mem.getHostStatus( hostID ) && hostInfo.getAutoRevMode()
			&& ( hostInfo.getProtocol() == FINS_ETHER_CLK || hostInfo.getProtocol() == EIP ) ){

			// todo 1. 2ワードの場合、2回setUpdateFlagしてしまうので、最後の通信の場合のみ処理する
			if( _index == bufNum - 1 ){
				if( serviceKind == WRITE ){
					CNSError event;
					event.sendEventToRun(); // 書込みの終了を通知する
				}else if( serviceKind == WRITECMEM || serviceKind == READ ){
					Thread_Unsuspendable lock;
					CNSMacroError err;
					const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x02,0x05,0x00,0x00,0x00,0x00};
					err.set( MACRO_CMD, hostID, res, 0 );
					MacroResponse  macroArea;
					macroArea.setUpdateFlag(true);
				}
				
				// todo 2. 
				// ここで正常として返しておかないと、seterrorにて再度macroArea.setUpdateFlag( true )が呼ばれて、
				// 同期通信の送受信結果がずれてしまう。
				return NG_SERVICE_REQUEST;
			}

			return GET_NEXT_SERVICE_REQUEST;
		}
		break;
		
	default:
		break;
	}
	
	return OK_SERVICE_REQUEST;
}
