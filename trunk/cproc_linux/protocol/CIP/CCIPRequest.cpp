/** @file
	@brief プロトコルレイヤ・送信要求実行のインターフェイス・実装部
*/
#include "CprocCommonInclude.h"

#include "ccipcommon.h"
#include "CCIPRequest.h"
#include "CNSPortPermit.h"
#include "CCIPGetMemoryMultipleResponse.h"
#include "CCIPGetVariableMultipleByAccessKeyResponse.h"
#include "CIPCommonFunction.h"

/**
	定数定義
*/
/**
	@brief  エラー応答チェック
	@param  _respBuf [in] 応答内容
	@return true/false
*/
inline  bool checkError(BYTE* respBuf)
{
	if(respBuf==NULL) return	false;

	if( !memcmp(&respBuf[ERROROFFSET_CIPRESPONSE],CIP_TIMEOUT_ERROR_RESPCODE, sizeof(CIP_TIMEOUT_ERROR_RESPCODE) ) ){
		CIP_DEBUG_PRINT("CCIPRequest::checkTimeOut\n" );
		return	true;
	}

//[確認][植田]一時的にはずす。
//	if( !memcmp(&respBuf[ERROROFFSET_CIPRESPONSE], CIP_COREDIRECT_ERROR_RESPCODE, sizeof(CIP_COREDIRECT_ERROR_RESPCODE) ) ){
//		CIP_DEBUG_PRINT("CCIPRequest::cipcore error\n" );
//		return	true;
//	}
	return	false;
}

inline  bool checkDownloadError(BYTE* respBuf)
{
	if(respBuf==NULL) return	false;

	if( !memcmp(&respBuf[ERROROFFSET_CIPRESPONSE],CIP_TAGDOWNLOAD_ERROR_RESPCODE, sizeof(CIP_TAGDOWNLOAD_ERROR_RESPCODE) ) ){
		CIP_DEBUG_PRINT("CCIPRequest::on download\n" );
		return	true;
	}
	return	false;
}

CCIPRequest::CCIPRequest()
{
	setPort(NULL);
}

/// コンストラクタ
CCIPRequest::CCIPRequest(unsigned long offset, CNSPort *_port) : CCmdRequest(offset)
{
	setPort(_port);
}

/// デストラクタ
CCIPRequest::~CCIPRequest()
{
}

/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 登録情報
	@return true/false
*/
bool CCIPRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	CIP_DEBUG_PRINT("CCIPRequest::setData _data(%d) len(%d) getFrameSize(%d)\n", _data, len, getFrameSize() );
	if( _data == NULL || len <= 0 ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	type = regData;
	channelData.append(_data, len);

	return true;
}

/**	
	@brief コマンド送信実行確認
	@param なし
	@return true/false
*/
bool CCIPRequest::canRun()
{
	if(getPort() == NULL){
		return false;
	}
	if (getPort()->canFraming() == true && getCmdCount() > 0){
		return true;
	}
	return false;
}
/**	
	@brief 総コマンド送信受信処理実行
	サブクラスのcall関数をコマンド数分連続で処理する場合に使用する
	@param request [in] コマンドオブジェクト
	@param recBufSize [in] 最大受信サイズ
	@return true/false
*/
bool CCIPRequest::call(CNSRequest* request)
{
	CIP_DEBUG_PRINT("CCIPRequest::call\n");

	int cnt;
	if((cnt = getCmdCount()) <= 0) return false;
	bool ret = true;
	for(int i=0; i < cnt ; i++)
	{
		if( getCmdType() == MONITOR_CMD && request->getComMode() != protocolstate::PRIOR){
			//モニタの時はコマンド送受信のたびにロックを繰り返す(コマンド送信中に書き込みが割り込めるように)
			if( getPort() != NULL )		getPort()->portLock();
		}
		{
			Thread_Unsuspendable lock;
			CNSPortPermit permit;
			permit.prohibit(getHostInfo().getHostNo(), getHostInfo().getProtocolType());
			ret = request->call();
			permit.permit(getHostInfo().getHostNo(), getHostInfo().getProtocolType());
		}
		if( getCmdType() == MONITOR_CMD && request->getComMode() != protocolstate::PRIOR){
			if( getPort() != NULL )	getPort()->portUnLock();
			_SLEEP(getHostInfo().getComSleepTime());
		}

		if(ret == false ){
			break;
		}
	}
	
	if(getCmdType() == MACRO_CMD){
		CIP_DEBUG_PRINT("CCIPRequest::call(MACRO_CMD)\n");
		Thread_Unsuspendable lock;
		CCIPMacroResponse  macroArea;
		macroArea.setUpdateFlag(true);
	} else if (getCmdType() == MONITOR_CMD){
		CIP_DEBUG_PRINT("CCIPRequest::call(MONITOR_CMD)\n");
		if (request->getMonitorID() > -1 && request->getComMode() != protocolstate::TRASH){
			RunMemory mem;
			Thread_Unsuspendable lock;
			mem.setGotSign(request->getMonitorID());  /// 1リクエスト終了を通知する
		}
	}else if(getCmdType() == WRITE_CMD){
		CIP_DEBUG_PRINT("CCIPRequest::call(WRITE_CMD)\n");
		CNSError event;
		event.sendEventToRun(); //書込みの終了を通知する
	}
	else if(getCmdType() == CHECKTAG_CMD){
		CIP_DEBUG_PRINT("CCIPRequest::call(CHECKTAG_CMD)\n");
		CNSError event;
		event.sendEventToRun(); //書込みの終了を通知する

		RunMemory mem;
		Thread_Unsuspendable lock;
		mem.setTagCmpStartSignal( true );
	}
	return ret;
}

/**
	@brief コマンド送信実行
	@param recBuf [out] コマンド応答受信用バッファ
	@param recBufSize [in] 最大受信サイズ
	@param recSize   [out] 実データサイズ
	@param addrInf   [out] アドレス情報(NULLの場合はアドレス情報取得しない)
	@return true/false
*/
bool CCIPRequest::call(BYTE *recBuf, size_t recBufSize, int *recSize, BYTE* addrInf, int recBuf_AddrOffsetPos )
{
	if (canRun() == false){
		*recSize = 0;
		return false;
	}

	int size;
	const BYTE *buf;
	buf = getNext(&size);
	CIP_DEBUG_PRINT("CCIPRequest::call_2 size(%d) getCmdCount(%d)\n", size, getCmdCount() );
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		buf = getBegin(&size);
	}

	return call( buf, size, recBuf, recBufSize, recSize, addrInf, recBuf_AddrOffsetPos );
}

bool CCIPRequest::call(const BYTE* _sndBuf, int sndSize, BYTE *recBuf, size_t recBufSize, int *recSize, BYTE* addrInf, int recBuf_AddrOffsetPos )
{
	CIP_DEBUG_PRINT("CCIPRequest::call_ \n");

	if( addrInf != NULL && recBuf_AddrOffsetPos != 0 ){
		//書込みはエラー時に先頭アドレスを表示する
		getAddressTag(addrInf);
		
		//NEX-NJ??AR?G???A??IO??????уA?h???X??I?t?Z?b?g?????????????????
		if( (getHostInfo().getHostType() == configdata::NEX_NJ)){
			WORD wAddr =  (WORD)addrInf[2] | ( (WORD)addrInf[1] << 8 );
			CIP_DEBUG_PRINT("wAddr=%d \n",wAddr);
			if( ( addrInf[0] == 0x33 || addrInf[0] == 0xB3 ) && wAddr < 447){
				addrInf[0] ^= 0x33;//0x33??0x00 0xB3??0x80????
				wAddr += 0x0B00;//???????????
				getWORD_ValueToBYTE_HL( wAddr, &addrInf[1] );
			}
		}
		CIP_DEBUG_DUMP( (char*)addrInf, RESPCODE_ADDRESS_SIZE );
	}

	if (sndSize > 0){
		*recSize = sendCommandBuf( _sndBuf, sndSize, recBuf, recBufSize);
		CIP_DEBUG_PRINT("CCIPRequest::call_4\n");
		return (*recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}
	
	return false;
}

/**
 @brief コマンド投入順序の変更要求をセット
	@param hostId [i/o] ホスト番号
	@param chnlData [i/o] 検索アドレス
	@param @return true/false
*/
bool CCIPRequest::setCmdOrderChangeRequest(int hostId, BYTE* chnlData)
{
	return true;
}

/**
	@brief コマンド送信実行
	@param _buf [in] コマンド文字列
	@param size [in] コマンドサイズ
	@param recBuf [out] コマンド応答受信用バッファ
	@param recSize   [out] 受信バッファサイズ
	@return 受信バッファサイズ(バイト)
	自動復帰あり無しの判定を行う。コマンドオブジェクトが破棄されたら
	送信を止める。
*/
int CCIPRequest::sendCommandBuf(const BYTE* _buf, int size, BYTE* recBuf, int recSize )
{
	int receivSize;
	bool autoRev = getHostInfo().getAutoRevMode();
	do {
		//破棄モードの時はコマンドを送信しない(自動復帰も停止する！)
		if( getComMode() == protocolstate::TRASH || getComMode() == protocolstate::STOP ) return 0;
		if (binCommand.getPriorRequest() > -1) return 0;
		
		CIP_DEBUG_PRINT("CCIPRequest::sendCommandBuf_1\n");
		receivSize = getPort()->call(_buf, size, recBuf, recSize, getHostInfo());
		CIP_DEBUG_PRINT("CCIPRequest::sendCommandBuf_2 (%d)\n", receivSize);

		RunMemory mem;
		Thread_Unsuspendable lock;
		if( ( getCmdType() == WRITE_CMD || getCmdType() == MACRO_CMD )
			&& getHostInfo().getProtocol() == EIP
			&& getHostInfo().getAutoRevMode()
			&& mem.getHostStatus( getHostNo() )){
			return receivSize;
		}
		autoRev = false;
		if( true == checkError(recBuf)){
//			RunMemory mem;
//			Thread_Unsuspendable lock;
			if (getCmdType() == MONITOR_CMD){
				mem.setAllGotSign();  /// 1サイクルフラグを全てON
				if( getHostInfo().getAutoRevMode() ){
					//自動復帰有りのモニタはエラー通知なしでスケジューリング
					//(receivSizeを異常値にしとく)
					receivSize = -1;
					sendResetCmd();//リセットコマンド送信
				}
			}else if(getCmdType() == WRITE_CMD && getHostInfo().getAutoRevMode()){
				sendResetCmd();//リセットコマンド送信
				if( true != mem.getStopCommandFlag() ){
					//コマンド停止要求が無い時のみ自動復帰
					autoRev = true;
					CNSError event;
					event.sendEventToRun(); //書込みの終了を通知する
				}
			}
		}

		// 送信したコマンドがタグ解決コマンドの場合のみ、ホストが転送中かどうかを確認します。
		if(CHECKTAG_CMD == getCmdType())
		{
			// ホスト側ダウンロード中エラーかどうかを確認します。
			if( true == checkDownloadError(recBuf))
			{
				// タグ照合が終了しないようにフラグを立てます。
				autoRev = true;
				// ホストが転送中であることをRUNに知らせます。
				tagList.SetOnDownloadFlg(getHostNo(),true);
				_SLEEP(1000);
			}
			else
			{
				// autoRevは上で既にfalseに設定されているはずです。
				// ホストが転送中でないことをRUNに知らせます。
				tagList.SetOnDownloadFlg(getHostNo(),false);
			}
		}

	}while(autoRev);

	return receivSize;
}

/**
	@brief  応答の解析、データセット
	@param  respObj [in] データセット用オブジェクト
	@param  resBuf [in] 応答内容
	@param  size   [in] 応答サイズ
	@param  address[in] アドレス情報
*/
bool  CCIPRequest::setRespData( CNSResponseSetter*  setObj, BYTE* resBuf, int size, BYTE* addrInfo)
{
	if (binCommand.getPriorRequest() > -1) return true;

	// コマンドが破棄・停止モードの時は応答を書き込まずに戻る
	bool ret = true;
	const int state = getComMode();

	CIP_DEBUG_PRINT("CCIPRequest::setRespData_3 state(%d), (%d)(%d)\n", state, protocolstate::TRASH, protocolstate::STOP );

	RunMemory	mem;
	{
		if(state != protocolstate::TRASH && state != protocolstate::STOP){
			ret = setObj->set( getHostNo(), resBuf, size, getCmdType(), getHostInfo().getHostType(), addrInfo );
		}
	}
	if(false == ret){
		if( true == checkError(resBuf) ){
			sendResetCmd();//リセットコマンド送信
		}
	}
	return ret;
}

const int RESPONSEDATA_OFFSET = 2;

/**
 @brief 書き込みデータを共有メモリに反映させる(チャネル)
	@param buf [in] 書き込みアドレス値群((IO種別+アドレス)*データ数)
	@param data [in] 書き込みデータ群(アドレス群と対応)
	@param dataNum [in] 書き込みデータ数
	@param channelData [in] モニタ用データ
	@param type [in] Run-Cproc共有メモリ格納情報
	@return true/false
*/
bool CCIPRequest::setWriteResponseData(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData, AddressDataType &type)
{
	if( buf == NULL || data == NULL) return false;
	if( dataNum == 0 ) return true;

	int len = CIP_ADDRESS_OFFSET * dataNum;
		if(getHostInfo().getHostType() == configdata::NEX_NJ){	// NEX_NJ???
			len = CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE * dataNum;
		}

		CBinBuff binbuf(len);
		binbuf.append(buf, len);

		bool ret = false;
		int resBufSize;
		BYTE *resBuf,*tmpBuf,swapBuf;

		//????????f?[?^???f?p???X?|???X?o?b?t?@??
		if(getHostInfo().getHostType() == configdata::NEX_NJ){	// NEX_NJ???
			//CCIPGetVariableMultipleByAccessKeyResponse?p????X?|???X?f?[?^????????B
			CIP_DEBUG_PRINT("CCIPRequest::setWriteResponseData NEX_NJ dataNum(%d)\n",dataNum);

			//(?f?[?^?T?C?Y???? + ????????f?[?^????) * ?f?[?^???? + ?w?b?_????(4) + ?f?[?^????????(2) + ???U?[?u????(2)
			resBufSize = (RESPONSEDATA_OFFSET + RESPONSEDATA_OFFSET) * dataNum +  HEADEROFFSET_CIPRESPONSE + RESPONSEDATA_OFFSET + RESPONSEDATA_OFFSET;
			resBuf = (BYTE *)malloc(resBufSize);
			if ( resBuf == NULL ){
				return false;
			}
			CIP_DEBUG_PRINT("CCIPRequest::setWriteResponseData NEX_NJ resBufSize(%d)\n",resBufSize);
			tmpBuf = resBuf;
			memset( tmpBuf, 0, HEADEROFFSET_CIPRESPONSE );		//?w?b?_????
			tmpBuf += HEADEROFFSET_CIPRESPONSE;
			getWORD_ValueToBYTE_LH( dataNum, tmpBuf );			//?f?[?^????????
			tmpBuf += RESPONSEDATA_OFFSET;
			memset( tmpBuf, 0, RESPONSEDATA_OFFSET );			//???U?[?u????
			tmpBuf += RESPONSEDATA_OFFSET;
			memset( tmpBuf, 0, RESPONSEDATA_OFFSET * dataNum );	//?f?[?^?T?C?Y????
			tmpBuf += (RESPONSEDATA_OFFSET * dataNum);
			memcpy( tmpBuf, data, sizeof(short)*dataNum );		//????????f?[?^????
		
			if ( 1 < dataNum && IsBYTEType( buf[CIP_ACCESSKEY_SIZE])){//1BYTE?n?z?????????????f?[?^??
				int datasize = dataNum;
				for(int j = 0; j < dataNum; j++){
					CIP_DEBUG_PRINT("j = %d\n",j);
					memmove(tmpBuf + 1 , tmpBuf, datasize );
					tmpBuf[1] = 0;	//CIP??2byte?l??ALH???????????? 2byte?l???????H??????????B
					tmpBuf += RESPONSEDATA_OFFSET;
					datasize--;
				}
			}else if ( IsNEXStringType( buf[CIP_ACCESSKEY_SIZE] ) ){//STRING?^????????????f?[?^??
				CIP_DEBUG_PRINT( "write string data\n" );
				for(int j = 0; j < dataNum; j++){
					swapBuf = tmpBuf[1];
					tmpBuf[1] = tmpBuf[0];
					tmpBuf[0] = swapBuf;
					tmpBuf += RESPONSEDATA_OFFSET;
				}
			}

			CIP_DEBUG_DUMP( (char*)resBuf, resBufSize );

			CCIPGetVariableMultipleByAccessKeyResponse resObj(type, getProcessID(), getCommandID(), &channelData, &binbuf, NULL, NULL, NULL );
			ret = CCIPRequest::setRespData(&resObj, resBuf, resBufSize);
		}else{//CJ2
			//CCIPGetMemoryMultipleResponse?p????X?|???X?f?[?^????????B
			resBufSize = RESPONSEDATA_OFFSET * dataNum +  HEADEROFFSET_CIPRESPONSE;
			resBuf = (BYTE *)malloc(resBufSize);
	if ( resBuf == NULL ){
		return false;
	}
			tmpBuf = resBuf;
	memset( tmpBuf, 0, HEADEROFFSET_CIPRESPONSE );
	tmpBuf += HEADEROFFSET_CIPRESPONSE;
	memcpy( tmpBuf, data, sizeof(short)*dataNum );

	CCIPGetMemoryMultipleResponse resObj(type, getProcessID(), getCommandID(), &channelData, &binbuf, NULL );
	ret = CCIPRequest::setRespData(&resObj, resBuf, resBufSize);
		}
	free(resBuf);

	return ret;
}

/**
 @brief 書き込みデータを共有メモリに反映させる(ビット)
	@param buf [in]
	@param data [ino]
	@param dataNum [in]
	@param channelData [in]
	@param type [in] Run-Cproc共有メモリ格納情報
	@return true/false
*/
bool CCIPRequest::setWriteResponseBit(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData,AddressDataType &type)
{
	if( buf == NULL || data == NULL) return false;
	if( dataNum == 0 ) return true;
	
	bool ret;
	RunMemory mem;
	if(getHostInfo().getHostType() == configdata::NEX_NJ){	// NEX_NJ???
		CCIPGetVariableMultipleByAccessKeyResponse resObj(type, getProcessID(), getCommandID(), &channelData, NULL, NULL );
		ret = resObj.set(buf, dataNum, data);
	}else{//CJ2
		CCIPGetMemoryMultipleResponse resObj(type, getProcessID(), getCommandID(), &channelData, NULL, NULL );
		ret = resObj.set(buf, dataNum, data);
	}
	return ret;
}
/**
	@brief  リセットコマンドの送信
*/
void  CCIPRequest::sendResetCmd()
{
	return;
}

void CCIPRequest::GetTagRevisionID( int nHostNo, BYTE tagDataRevision[TAGREVISION_SIZE] )
{
	CIP_DEBUG_PRINT("GetTagRevisionID %d\n", getTagInfo() );
	if( getTagInfo() || getHostInfo().getHostType() == configdata::NEX_NJ){
		//タグ変数が存在する。
	 	DWORD TagRevH = 0;
		DWORD TagRevL = 0;
		bool bRef = tagList.GetTagListRevision( nHostNo, TagRevH, TagRevL );
		if( bRef ){
			CIP_DEBUG_PRINT("TagRevL %08x\n", TagRevL );
			CIP_DEBUG_PRINT("TagRevH %08x\n", TagRevH );
			memcpy( &tagDataRevision[0], &TagRevL, sizeof(DWORD) );
			memcpy( &tagDataRevision[4], &TagRevH, sizeof(DWORD) );
			return;
		}
	}
	
	//タグ変数が存在しない。
	CIP_DEBUG_PRINT("TagRevision 00000000\n");
	memset( tagDataRevision, 0x00, sizeof(tagDataRevision) );
}

/**
    FINSアドレス表記からCIPアドレス表記(CJ2用）に変換
    すべてのIO種別番号をCVモードをCSモードに変換している。

  [FINS]アドレスフォーマット 4byte
	0 : Area
	1 : アドレス(H)
	2 : アドレス(L)
	3 : bit

  [CIP(CJ2用)]アドレスフォーマット 6byte
	0 :  Area
	1 :  bit
	2 : アドレス(LL)
	3 : アドレス(LH)
	4 : アドレス(HL)
	5 : アドレス(HH)
*/
bool CCIPRequest::ConvFINStoCIP( const BYTE* pFinsDev, BYTE* pCIPdev )
{
	CIP_DEBUG_PRINT("Fins#[%02x]%02x%02x.%02x \n", pFinsDev[0],pFinsDev[1],pFinsDev[2],pFinsDev[3]);

	if( pCIPdev == NULL || pFinsDev == NULL ){
		return false;
	}

	pCIPdev[1] = pFinsDev[3];		//bit offset
	pCIPdev[4] = 0;					//word offset:HL
	pCIPdev[5] = 0;					//word offset:HH

	BYTE	bw = pFinsDev[0] & 0xC0;
	switch( pFinsDev[0] & 0x3F ){
	//CVモード→CSモードに変換
	case 0x00:	//CIO/AR
		if ( pFinsDev[1] < 0x0B ){	// CIO
			pCIPdev[0] = 0x30 | bw;					//device id
			pCIPdev[3] = pFinsDev[1];				//word offset:LH
		}else{	// AR
			pCIPdev[0] = 0x33 | bw;					//device id
			pCIPdev[3] = pFinsDev[1] - 0x0B;		//word offset:LH
		}
		pCIPdev[2] = pFinsDev[2];					//word offset:LL
		break;
	case 0x01:	//TIM/CNT
		pCIPdev[0] = 0x09 | bw;						//device id
		if ( pFinsDev[1] < 0x08 ){
			// TIM
			pCIPdev[3] = pFinsDev[1];				//word offset:LL
		}else{
			// CNT
			pCIPdev[3] = 0x80 + pFinsDev[1] - 0x08;	//word offset:LL
		}
		pCIPdev[2] = pFinsDev[2];					//word offset:LH
		break;
	case 0x10:	//EM0_
	case 0x11:	//EM1_
	case 0x12:	//EM2_
	case 0x13:	//EM3_
	case 0x14:	//EM4_
	case 0x15:	//EM5_
	case 0x16:	//EM6_
	case 0x17:	//EM7_
		pCIPdev[0] = (pFinsDev[0] + 0x10) | bw;		//device id
		pCIPdev[3] =  pFinsDev[1];					//word offset:LH
		pCIPdev[2] =  pFinsDev[2];					//word offset:LL
		break;
	
	//CSモード
	default:
		pCIPdev[0] =  pFinsDev[0] | bw;				//device id
		pCIPdev[3] =  pFinsDev[1];					//word offset:LH
		pCIPdev[2] =  pFinsDev[2];					//word offset:LL
		break;
	}

	CIP_DEBUG_PRINT("CCIPRequest::ConvFINStoCIP\n");
	CIP_DEBUG_PRINT("Fins#[%02x]%02x%02x.%02x \n", pFinsDev[0],pFinsDev[1],pFinsDev[2],pFinsDev[3]);
	CIP_DEBUG_PRINT("CIP #[%02x]%02x%02x%02x%02x.%02x \n", pCIPdev[0],pCIPdev[5],pCIPdev[4],pCIPdev[3],pCIPdev[2],pCIPdev[1] );

	return true;
}

//CJ2用(CIP→FINS)アドレスフォーマット変更
//CIP(CSモード)
//FINS(CSモード)
void CCIPRequest::ConvCIPtoFINS( const BYTE* pCIPdev, BYTE* pFinsDev )
{
	if( pCIPdev == NULL || pFinsDev == NULL ){
		return;
	}
	
	pFinsDev[0] = pCIPdev[0];	//Area
	pFinsDev[1] = pCIPdev[3];	//(LH)
	pFinsDev[2] = pCIPdev[2];	//(LL)
	pFinsDev[3] = pCIPdev[1];	//bit
}

