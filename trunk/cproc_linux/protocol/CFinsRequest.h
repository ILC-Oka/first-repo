/** @file
	@brief プロトコルレイヤ・送信処理実行クラス・宣言部
*/
#ifndef  __CFINS_REQUEST_H__
#define  __CFINS_REQUEST_H__

#include "CNSRequest.h"
#include "CFins.h"
#include "CFinsResponse.h"
#include "MacroResponse.h"
using namespace nsconst;

const int DEFAULT_COMMAND_LEN = 63;

/** @class
	@brief プロトコルレイヤ・送信処理実行クラス
*/
class CFinsRequest : public CNSRequest {
public:
	/// コンストラクタ
	CFinsRequest() : binCommand(0, 0){ setPort(NULL); }
	/// コンストラクタ
	CFinsRequest(unsigned long offset, CNSPort *_port = NULL)
			: binCommand(offset, 1){ setPort(_port); }
	/// コマンド送受信実行可/不可チェック
	virtual bool canRun();
	/// コマンド送受信実行
	virtual bool call(CNSRequest* request);
	/// コマンド送受信
	virtual bool call() = 0;
	virtual void setHostInfo(PLCConfig& _plc){
		if( _plc.getHostNo() == DEVICE_INIT_ERR ){
			_plc.setFrameSize(0);
		}
		CNSRequest::setHostInfo(_plc);
		binCommand.setMaxCh(_plc.getFrameSize());
	}
	/// 自オブジェクトの情報をクリアする
	virtual void clear() { 
		channelData.clear();
		type.dataClear();
		CNSRequest::clear();
		clearBuf();
	}
	/// 優先処理対象アドレスとそれ以外のアドレスのセット
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf){
		if( getFrameSize() <= 0 ) return false;
		//とりあえず何もしない
		return true;
	}
	///　アドレス情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);
	/// コマンド投入順序の変更要求をセット
	virtual bool setCmdOrderChangeRequest(int hostId, BYTE* chnlData);
	/// 書き込みデータをレスポンスバッファにセット
	virtual bool setWriteResponseData(BYTE buf[], const short data[], int dataNum){
		if( buf == NULL || data == NULL) return false;
		if( dataNum == 0 ) return true;
		return true;
	};
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum){
		if( buf == NULL || data == NULL) return false;
		if( dataNum == 0 ) return true;
		return true;
	};

	/// 文字列アドレスとshort値に変換する
	unsigned short getAddressToShort(const BYTE* address){
		unsigned short parm;
		parm = (unsigned short)(address[1] << 8);
		parm += (unsigned short)address[2];
		return parm;
	}
// 2006.02.01	[NSV660]マルチベンダ対応(Siemens)
// CSiemens0101Requestでオーバーライドするためにvirtual関数にする
	/// アドレス値にoffset値を加算したアドレスを文字列に変換する
	virtual void getNextAddress(BYTE* address,int offset){
		if( offset == 0 ) return;
		unsigned short parm = getAddressToShort(address);
		parm += offset;
		address[1] = (parm >> 8) & 0xff;
		address[2] = parm & 0xff;
	}
// 2006.02.01	[NSV660]マルチベンダ対応(Siemens)
// CSiemens0101Requestでオーバーライドするためにvirtual関数にする
	/// アドレスの差を取得する(チャネル単位)
	virtual unsigned short getGap(const BYTE* src, const BYTE* dst){
		unsigned short srcAdd =  getAddressToShort(src);
		unsigned short dstAdd =  getAddressToShort(dst);
		return dstAdd - srcAdd;
	}
	/// デストラクタ
	virtual ~CFinsRequest(){}
	virtual void dumpCommand(){
		int size;
		for( int i = 0; i < getCmdCount(); i++ )
		{
			char* command = (char*)getNext(&size);
			if( size <= 0 ) command = (char*)getBegin(&size);
			debug_dump((char*)command, size);
		}
	}

protected:
	/// バッファに繰り返しデータをセットする
	bool  setRepeatData(const BYTE *_data, const BYTE* head, int headSize);
	/// コマンド送受信(コマンドバッファ内)
	bool call(BYTE *buf, size_t size, int *recSize, BYTE* addrInf = NULL);
	/// コマンド送受信(指定コマンド行)
	int sendCommandBuf(const BYTE* _buf, int size, BYTE* recBuf, int recSize );
	/// レスポンスオブジェクトの生成(書き込みコマンド用)
	bool getWriteRespObj(CNSResponseSetter** _obj, int _cmdType){
		if(NULL != (*_obj)) return true;
		if(_cmdType == MACRO_CMD){
			(*_obj) = new MacroResponse;
		}else{
			(*_obj) = new CFinsResponse(getProcessID(), getCommandID());
		}
		if(NULL == (*_obj)) return false;
		return true;
	}
	/// レスポンスバッファのセット
	bool  setRespData(CNSResponseSetter*  setObj, BYTE* resBuf, int size, BYTE* addrInfo = NULL);
	/// バッファにデータをセットする
	bool set(const BYTE *data){ return binCommand.setData(data); }
	/// バッファにデータをセットする
	bool set(const BYTE *data, int size){ return binCommand.setData(data, size); }
	/// バッファにデータをセットする
	bool replaceBuf(int pnt, const BYTE *data, int size){return binCommand.setData(pnt, data, size);}
	/// 登録された最初のFinsコマンドを取得
	const BYTE *getBegin(int *size){
		return binCommand.getBegin(*size);
	}
	/// 最後に取得したFinsコマンドの次のFinsコマンドを取得
	const BYTE *getNext(int *size){ return binCommand.getNext(*size); }
	/// バッファにコマンド行を追加し、指定されたヘッダをセットする
	bool add(const BYTE* _headStr, int size){
		if( 0 >= getFrameSize() ) return false;
		if( false == binCommand.add() ) return false;
		if( size <= 0 || NULL == _headStr ) return true;
		return set(_headStr, size);
	}
	/// 作成されたコマンドの数を取得する
	int getCmdCount() { return binCommand.getCount(); }
	/// 登録されたFinsアドレスの数を取得する
	WORD getDataCnt() { return binCommand.getChCnt(); }
	int  getHostNo(){return getHostInfo().getHostNo();}
	/// バッファのクリア
	void clearBuf(){ binCommand.clear(); }
	/// コマンドの1フレームのサイズを取得する
	const int getFrameSize(){return binCommand.getFrameSize();}
	/// セットするコマンド文字列のサイズを指定する
	void setCmdSize(unsigned long  size){
		binCommand.setDataSize(size);
	}
	bool changeCmdOrder(BYTE* chnlData){
		return binCommand.changeCmdOrder(chnlData);
	}
	/// 現在扱われているバッファを取得する
	const BYTE * getCmd() {return binCommand.get();}
	/// 書き込みデータをレスポンスバッファにセット
	bool setWriteResponseData(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData, AddressDataType &type);
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData, AddressDataType &type);
	void  sendResetCmd();

protected:
	CBinBuff  channelData; ///< データ保持用バッファ
	AddressDataType type;  ///< アドレス情報

private:
	CFins binCommand;  ///< 送信するFinsコマンド
};

#endif //__CFINS_REQUEST_H__

