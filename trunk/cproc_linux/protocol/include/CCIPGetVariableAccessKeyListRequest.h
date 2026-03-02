/** @file
	@brief プロトコルレイヤ・CCIPGetVariableAddressList送信要求コマンドクラス・宣言部
*/
#ifndef __CCIP_GETVARIABLEACCESSKEYLIST_REQUEST_H__
#define __CCIP_GETVARIABLEACCESSKEYLIST_REQUEST_H__ 

#include "nsconst.h"
#include "CCIPRequest.h"
using namespace configdata;

#define BINDING_VAR_STRING_SIZE 6
#define MAX_TAG_STRING_SIZE ( 256 + 100 )
#define	VARIABLE_PREFIX_VAR	("VAR://")
#define	VARIABLE_PREFIX_IOM	("IOM://")

/** @class
	@brief プロトコルレイヤ・CIPGetVariableAccessKeyList送信要求コマンドクラス・宣言部
*/

class CCIPGetVariableAccessKeyListRequest : public CCIPRequest {
public:
	/// コンストラクタ
	CCIPGetVariableAccessKeyListRequest();
	/// コンストラクタ
	CCIPGetVariableAccessKeyListRequest(CNSPort *_port);
	/// デストラクタ
	virtual ~CCIPGetVariableAccessKeyListRequest(){};

	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.getCIPFrameSize());
		CCIPRequest::setHostInfo(_plc);
	}
	/// 優先処理対象アドレスとそれ以外のアドレスのセット	
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);
	virtual bool call();
	virtual void clear();
	/// 書き込みデータをレスポンスバッファにセット
	virtual bool setWriteResponseData(BYTE buf[], const short data[], int dataNum){return true;}
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum){return true;}
	
protected:	
	bool call( int &nTagCmpNum, BYTE *recBuf, size_t recBufSize, int *recSize );
	int GetTagCmpInfo( int nCmdNo, int &nStartNo, int &nTagCmpNum );
	bool SetVariableName( const char* pTagName, DWORD &dwVarSize, const BYTE* pVarsData, DWORD &dwVarsSize );

private:
	bool makeCmd( int nFrameMaxSize, int nFrameMaxNum );

private:
	const	char *cVarString;		///ネイティブエリアのタグ解決時にタグ名の前に付加する文字列
	const	char *cIomString;		///CJ互換エリアのタグ解決時にエリア名の前に付加する文字列（taglistには、既に付加されている）
	const int 	responseSize;		///< レスポンスバッファのサイズ
	CBinBuff 	nowCmdData;			///< 送信したチャネルデータ(Optimize)1Request(DWORD単位)
	CBinBuff 	reserveKeyData;		///< 送信したチャネルデータ(Optimize)全Request(CIP_ADDRESS_OFFSET単位)
	CBinBuff	reserveKeyPos;		///<reserveCmdDataの1Requestの開始位置(WORD単位)
};
#endif //__CCIP_GETVARIABLEACCESSKEYLIST_REQUEST_H__
