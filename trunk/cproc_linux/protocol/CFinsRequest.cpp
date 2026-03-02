/** @file
	@brief プロトコルレイヤ・送信要求実行のインターフェイス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsRequest.h"
#include "CFins0104Response.h"
#include "CNSPortPermit.h"

#if		!defined(TRACE4)
		#define		TRACE4(x)		printf	x
#endif

#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)

const int IO_KIND_PLACE = 0;
const int BIT_PLACE = 3;
const int RESPONSEDATA_OFFSET = 3;
const int RESPONSE_HEAD_SIZE = 4;
//==============================================================================
//[NSV3 Porting] flag for Internal memory mapping with System Memory [$W -> $SW]
//==============================================================================
#ifdef _LINUX
extern int INT_MAP_MEM;
#endif/*_LINUX*/
//==============================================================
//[NSV3 Porting] flag to differenciate Internal and Host mapping
//==============================================================
#ifdef _LINUX
static int SW_FLAG = 0;
static int SW_FLAG_2 = 0;
#endif

/**
	定数定義
*/
const BYTE TIMEOUT_RESPCODE[] = {0x02, 0x05};
const BYTE TIMEOUT_RESPCODE2[] = {0x02, 0x06};



/**
	@brief  タイムアウト応答チェック
	@param  _respBuf [in] 応答内容
	@return true/false
*/
inline  bool checkTimeOut(BYTE* respBuf)
{
	if(respBuf==NULL) return false;
	if( memcmp(&respBuf[2],TIMEOUT_RESPCODE, 2) == 0 ){
		return true;
	}
#if 0	/// @todo [NSV660] 0206異常はｴﾗｰとしない。
	if( memcmp(&respBuf[2],TIMEOUT_RESPCODE2, 2) == 0 ){
		return true;
	}
#endif
	return false;
}

/**	
	@brief コマンド行内の繰り返しデータをセットする
	@param data [in] 繰り返しデータ
	@param head [in] コマンドの先頭にセットするヘッダ用データ
	@param hoadSize [in] headのサイズ
	@return true/false
*/
bool CFinsRequest::setRepeatData(const BYTE *_data, const BYTE* head, int headSize)
{
	if (_data == NULL){
		return false;
	}
	if( false == set(_data) ){
		///一杯になったらバッファを追加する
		if( getCmdCount() <= 0 ) return false;
		if( add(head, headSize) == false )	return false;
		if( set(_data) == false )		return false;
	}
	return true;
}

/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 登録情報
	@return true/false
*/
bool CFinsRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
{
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
bool CFinsRequest::canRun()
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
bool CFinsRequest::call(CNSRequest* request)
{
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
			_SLEEP(10);
		}

		if(ret == false ){
			break;
		}
	}
	if(getCmdType() == MACRO_CMD){
		Thread_Unsuspendable lock;
		MacroResponse  macroArea;
		macroArea.setUpdateFlag(true);
	} else if (getCmdType() == MONITOR_CMD){
		if (request->getMonitorID() > -1 && request->getComMode() != protocolstate::TRASH){
			RunMemory mem;
			Thread_Unsuspendable lock;
			mem.setGotSign(request->getMonitorID());  /// 1リクエスト終了を通知する
		}
	}else if(getCmdType() == WRITE_CMD){
		CNSError event;
		event.sendEventToRun(); //書込みの終了を通知する
	}
	return ret;
}

/**
	@brief コマンド送信実行
	@param recBuf [out] コマンド応答受信用バッファ
	@param recBufSize [in] 最大受信サイズ
	@param recSize   [out] 実データサイズ
	@param addrInf   [out] アドレス情報(NULLの場合はアドレス情報取得しない)(この引数は省略可能で、省略時はNULL)
	@return true/false
*/
bool CFinsRequest::call(BYTE *recBuf, size_t recBufSize, int *recSize, BYTE* addrInf)
{
	if (canRun() == false){
		*recSize = 0;
		return false;
	}
	int size;
	const BYTE *buf;
	buf = getNext(&size);
//================================================================================
//NSV3 porting : Swap required Fix planio 219 (swap for no of bytes to be wrtten)
//================================================================================
#ifdef _LINUX
	if(((buf[0]==01)&&(buf[1]==02)&&(buf[6]!=00)&&(buf[7]==00))||((buf[0]==1)&&(buf[1]==1)&&(buf[2]==0x82))){
		BYTE *temp=buf;
		int var=0;
		var=temp[6];
		temp[6]=temp[7];
		temp[7]=var;

	}
#endif
//==============================================================================================
//NSV3 porting : Swap required Fix planio 547
//==============================================================================================
#ifdef _LINUX
	if(((buf[0]==01)&&(buf[1]==01)&&(buf[6]!=00)&&(buf[7]==00))&&((buf[0]==1)&&(buf[1]==1)&&(buf[6]==0x0a))){
		BYTE *temp=buf;
		int var=0;
		var=temp[6];
		temp[6]=temp[7];
		temp[7]=var;

	}
#endif
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		buf = getBegin(&size);
	}
	if( addrInf != NULL ){
		///コマンド文字列の3～6バイトのアドレス情報を取得する
		memcpy(addrInf, &buf[2], 4);
	}
//===================================================================================================
// [NSV3 Porting] swap for mapping Internal memory $W with System memory $SW : TBD : have side effect
//===================================================================================================
#ifdef _LINUX
if((buf[0]==0x23)&&(buf[1]==0x01))
	SW_FLAG=1;
if(SW_FLAG==0 && INT_MAP_MEM==1)
{
	PSHORT temp_buf = (PSHORT)buf;
	if(temp_buf[0]==0x0201 && buf[2]==0x82 && buf[7]!=0x00){
		for(int i=0;i<buf[7];i++)
			temp_buf[4+i] = SWAPWORD(temp_buf[4+i]);
	}
	SW_FLAG_2=0;
}
if(SW_FLAG==0 && INT_MAP_MEM==0)
{
	if(buf[4]==0x04 || buf[4]==0x07){
		SW_FLAG_2++;
	}
	if(SW_FLAG_2==2){
		PSHORT temp_buf = (PSHORT)buf;
		if(temp_buf[0]==0x0201 && buf[2]==0x82 && buf[7]!=0x00){
			for(int i=0;i<buf[7];i++)
				temp_buf[4+i] = SWAPWORD(temp_buf[4+i]);
		}
	}
}
INT_MAP_MEM=0;
SW_FLAG = 0;
#endif
	if (size > 0){
		*recSize = sendCommandBuf(buf, size, recBuf, recBufSize);
		return (*recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}
	return false;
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
int CFinsRequest::sendCommandBuf(const BYTE* _buf, int size, BYTE* recBuf, int recSize )
{
	int receivSize;
	/// [NSV800] 2008/05/07 : 自動復帰あり設定で、USER_CMD時にループを抜けない
//	bool autoRev = getHostInfo().getAutoRevMode();
	bool autoRev = false;
	do {
		//破棄モードの時はコマンドを送信しない(自動復帰も停止する！)
		if( getComMode() == protocolstate::TRASH ||
			getComMode() == protocolstate::STOP ) return 0;
		if (binCommand.getPriorRequest() > -1) return 0;
		
		/// [NSV800] 20080324 FINSもCPROC経由通信
		if (getCmdType() == USER_CMD){
			// 任意ホスト宛てFINSコマンド送受信(送信先はFINSPCIによる)
			TRACE4(("CFinsRequest::sendCommandBuf#USER_CMD\n"));
			receivSize = getPort()->callOnce( _buf, size, recBuf, recSize, getHostInfo());
		}else{
			TRACE4(("CFinsRequest::sendCommandBuf# %d\n", getCmdType()));
			receivSize = getPort()->call(_buf, size, recBuf, recSize, getHostInfo());
			//コマンド応答を解析して、タイムアウトだった時
			autoRev = false;
			if( true == checkTimeOut(recBuf)){
				RunMemory mem;
				Thread_Unsuspendable lock;
				if (getCmdType() == MONITOR_CMD){
					mem.setAllGotSign();  /// 1サイクルフラグを全てON
					if( getHostInfo().getAutoRevMode() ){
						//自動復帰有りのモニタはエラー通知なしでスケジューリング
						//(receivSizeを異常値にしとく)
						receivSize = -1;
						sendResetCmd();//リセットコマンド送信
					}
				}else if(getCmdType() == WRITE_CMD && getHostInfo().getAutoRevMode())
				{
					sendResetCmd();//リセットコマンド送信
					if( true != mem.getStopCommandFlag() ){
						//コマンド停止要求が無い時のみ自動復帰
						autoRev = true;
						CNSError event;
						event.sendEventToRun(); //書込みの終了を通知する
					}
				}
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
bool  CFinsRequest::setRespData(CNSResponseSetter*  setObj, BYTE* resBuf, int size, BYTE* addrInfo)
{
	if (binCommand.getPriorRequest() > -1) return true;
	// コマンドが破棄・停止モードの時は応答を書き込まずに戻る
	bool ret = true;
	const int state = getComMode();
	RunMemory mem;	
	{
		if(state != protocolstate::TRASH && state != protocolstate::STOP){
			ret = setObj->set(getHostNo(), resBuf, size, getCmdType(), getHostInfo().getHostType(), addrInfo);
		}
	}
	if(false == ret){
		if( true == checkTimeOut(resBuf) ){
			sendResetCmd();//リセットコマンド送信
		}
	}
	return ret;
}

/**
 @brief コマンド投入順序の変更要求をセット
	@param hostId [i/o] ホスト番号
	@param chnlData [i/o] 検索アドレス
	@param @return true/false
*/
bool CFinsRequest::setCmdOrderChangeRequest(int hostId, BYTE* chnlData)
{
	if(hostId != getHostNo()) return false;
	BYTE info[4];
	changeCmdOrder(info);
	//コマンドバッファ内に無くても一応TRUE
	return true;
}

/**
 @brief 書き込みデータを共有メモリに反映させる(チャネル)
	@param buf [in] 書き込みアドレス値群((IO種別+アドレス)*データ数)
	@param data [in] 書き込みデータ群(アドレス群と対応)
	@param dataNum [in] 書き込みデータ数
	@param channelData [in] モニタ用データ
	@param type [in] Run-Cproc共有メモリ格納情報
	@return true/false
*/
bool CFinsRequest::setWriteResponseData(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData, AddressDataType &type)
{
	if( buf == NULL || data == NULL) return false;
	if( dataNum == 0 ) return true;
	int len = ADDRESS_OFFSET * dataNum;
	CBinBuff binbuf(len);
	binbuf.append(buf, len);

	bool ret = false;
	int resBufSize = RESPONSEDATA_OFFSET * dataNum + RESPONSE_HEAD_SIZE;
	BYTE *resBuf = (BYTE *)malloc(resBufSize);
	if (resBuf){
		BYTE *tmpBuf = resBuf;
		memset(tmpBuf, 0, RESPONSE_HEAD_SIZE);
		tmpBuf += RESPONSE_HEAD_SIZE;
		for (int i = 0; i < dataNum; i++){
			*tmpBuf++ = buf[0];  //// I/O Kind
			memcpy(tmpBuf, data++, sizeof(short));  /// response data
			tmpBuf += 2;
			buf += ADDRESS_OFFSET;
		}
		CFins0104Response resObj(type, getProcessID(), getCommandID(), &channelData, &binbuf);
		ret = CFinsRequest::setRespData(&resObj, resBuf, resBufSize);
		free(resBuf);
	}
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
bool CFinsRequest::setWriteResponseBit(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData,AddressDataType &type)
{
	if( buf == NULL || data == NULL) return false;
	if( dataNum == 0 ) return true;
	CFins0104Response resObj(type, getProcessID(), getCommandID(), &channelData, NULL);
	RunMemory mem;
	bool ret = resObj.set(buf, dataNum, data);
	return ret;
}
/**
	@brief  リセットコマンドの送信
*/
void  CFinsRequest::sendResetCmd()
{
	const BYTE resetCmd[27] = {	0x32, 0x25,
					0x24, 0x27, 0x86, 0x40, 0x9B, 0x1A, 0x11, 0xD3,
					0x83, 0x1F, 0x00, 0x00, 0xF4, 0x90, 0x31, 0x26,
					0x00, 0x00, 0x00, 0x06, 0xC2, 0x03, 0x00, 0x00, 0xC5 };

// 2006.02.01	[NSV660]マルチベンダ対応(Siemens)
	const BYTE c0501Cmd[2] = {	0x05, 0x01	};

	BYTE  recvBuf[50];
	//リセットコマンドはSerialAとSerialBのみ
	//@todo　ホストIDで判別

// 2006.02.01	[NSV660]マルチベンダ対応(Siemens)
// シーメンスPLCに対してはリセットコマンドではなく、0501コマンドを投げる
// 2006.02.06	[NSV660]Debug
	if(getHostInfo().getHostType() == configdata::SIEMENS_S7){
		//0501コマンドはリトライしない
		int retryCnt = getHostInfo().getRetryTime();
		getHostInfo().setRetryTime(0);
		//コマンド送信
		getPort()->call(c0501Cmd, sizeof(c0501Cmd), recvBuf, 50, getHostInfo());
		//応答解析なども行わない
		//リトライ回数を元に戻しておく
		getHostInfo().setRetryTime(retryCnt);
	}else if( getHostInfo().getProtocol() <= configdata::SMART_SEN &&
		getHostInfo().getProtocol() != configdata::FINS_ETHER_CLK)
	{
		//リセットコマンドはリトライしない
		int retryCnt = getHostInfo().getRetryTime();
		getHostInfo().setRetryTime(0);
		//コマンド送信
		getPort()->call(resetCmd, sizeof(resetCmd), recvBuf, 50, getHostInfo());
		//応答解析なども行わない
		//リトライ回数を元に戻しておく
		getHostInfo().setRetryTime(retryCnt);
	}
	return;
}
