/** @file
	@brief プロトコルレイヤ・送信処理実行クラス・宣言部
*/
#ifndef  __CCIP_REQUEST_H__
#define  __CCIP_REQUEST_H__

#include "CNSRequest.h"
#include "CCmdRequest.h"
#include "CCIPResponse.h"
#include "CCIPMacroResponse.h"

#include "CIPObject.h"
#include "TagListUse.h"

using namespace nsconst;

/** @class
	@brief プロトコルレイヤ・送信処理実行クラス
*/
class CCIPRequest : public CNSRequest, public CCmdRequest {
public:
	/// コンストラクタ
	CCIPRequest();
	/// コンストラクタ
	CCIPRequest(unsigned long offset, CNSPort *_port = NULL);
	/// デストラクタ
	virtual ~CCIPRequest();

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
 	//とりあえず何もしない
		return true;
	}
	///アドレス情報のセット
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


protected:
	int  getHostNo(){return getHostInfo().getHostNo();}
	/// レスポンスバッファのセット
	bool  setRespData(CNSResponseSetter*  setObj, BYTE* resBuf, int size, BYTE* addrInfo = NULL);
	/// コマンド送受信(指定コマンド行)
	int sendCommandBuf(const BYTE* _buf, int size, BYTE* recBuf, int recSize );
	/// レスポンスオブジェクトの生成(書き込みコマンド用)
	bool getWriteRespObj(CNSResponseSetter** _obj, int _cmdType){
		if(NULL != (*_obj)) return true;
		if(_cmdType == MACRO_CMD){
			(*_obj) = new CCIPMacroResponse;
		}else{
			(*_obj) = new CCIPResponse(getProcessID(), getCommandID());
		}
		if(NULL == (*_obj)) return false;
		return true;
	}

	/// 書き込みデータをレスポンスバッファにセット
	bool setWriteResponseData(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData, AddressDataType &type);
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum, CBinBuff &channelData, AddressDataType &type);
	void sendResetCmd();

	bool call(BYTE *recBuf, size_t recBufSize, int *recSize, BYTE* addrInf, int recBuf_AddrOffsetPos );
	bool call(const BYTE* _sndBuf, int sndSize, BYTE *recBuf, size_t recBufSize, int *recSize, BYTE* addrInf, int recBuf_AddrOffsetPos );

	/// 文字列アドレスとshort値に変換する
	unsigned short getAddressToShort(const BYTE* address){
		unsigned short parm;
		parm = (unsigned short)(address[1] << 8);
		parm += (unsigned short)address[2];
		return parm;
	}
	
	/// アドレスの差を取得する(チャネル単位)
	unsigned short getGap(const BYTE* src, const BYTE* dst){
		unsigned short srcAdd =  getAddressToShort(src);
		unsigned short dstAdd =  getAddressToShort(dst);
		return dstAdd - srcAdd;
	}
	
	//FINSアドレスフォーマットをCIPアドレスフォーマットに変換する
	bool ConvFINStoCIP( const BYTE* pFinsDev, BYTE* pCIPdev );
	//CIPアドレスフォーマットをFINSアドレスフォーマットに変換する
	void ConvCIPtoFINS( const BYTE* pCIPdev, BYTE* pFinsDev );

	/// CIPフレームで送使用可能なデータ用バッファのサイズを求めます。
	int getCIPFrameDataAreaSize()
	{
		PLCConfig& _plc = getHostInfo();	/// フレームサイズ等の情報を得るため、PLCの情報を取得します。
		int dataAreaSize = _plc.getCIPFrameSize();		/// 送信フレームの最大サイズを求めます。
		dataAreaSize -=	_plc.getCIP_PathSize();			/// size_t→intに変換していますがMaxでも2048とかなので問題ないと思います。
		return dataAreaSize;
	}

	//TagRevisionIDの取得
	void GetTagRevisionID( int nHostNo, BYTE tagDataRevision[TAGREVISION_SIZE] );
	
protected:
	CBinBuff		channelData; ///< データ保持用バッファ
	AddressDataType type;  ///< アドレス情報

	CTagListUse		tagList;	///< タグリスト
};

#endif //__CCIP_REQUEST_H__

