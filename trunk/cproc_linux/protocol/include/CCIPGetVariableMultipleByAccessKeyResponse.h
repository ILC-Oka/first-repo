/** @file
	@brief プロトコルレイヤ・0104コマンド受信要求実行のインターフェイス・宣言部
*/

#ifndef ___CCIP_CCIPGETVARIABLEMULTIPLEBYACCESSKEY_RESPONSE___
#define ___CCIP_CCIPGETVARIABLEMULTIPLEBYACCESSKEY_RESPONSE___

#include "CCIPResponse.h"
#include "CBinBuff.h"
#include "AddressDataType.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CCIPGetVariableMultipleByAccessKeyResponse : public CCIPResponse {
public:
	/// コンストラクタ
	CCIPGetVariableMultipleByAccessKeyResponse(AddressDataType &_type, int proc, int cmd, CBinBuff *_chnlData, CBinBuff *_cmdData, CBinBuff *_cmdCipDataType )
	: type(_type), chnlData(_chnlData), cmdData(_cmdData), cmdCipDataType(_cmdCipDataType), CCIPResponse(proc, cmd){ };

	///送信コマンドデータのメンバ変数を増やしたコンストラクタ追加
	CCIPGetVariableMultipleByAccessKeyResponse(AddressDataType &_type, int proc, int cmd, CBinBuff *_chnlData, CBinBuff *_cmdData, CBinBuff *_cmdCipDataType, CBinBuff *_sendcmdData, CBinBuff *_cmdCipBoolChk )
	: type(_type), chnlData(_chnlData), cmdData(_cmdData), cmdCipDataType(_cmdCipDataType),sendcmdData(_sendcmdData), cmdCipBoolChk(_cmdCipBoolChk), CCIPResponse(proc, cmd){
	}

	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
	/// デストラクタ
	virtual ~CCIPGetVariableMultipleByAccessKeyResponse(){};

	bool 	set(BYTE cmd[], int num, const short data[]);

private:
	bool	setReadData(BYTE* buf, int bufSize);
	bool	setOptData(BYTE* buf, int bufSize);
	bool	setData(BYTE* buf, int id);
	bool	setSBSWData(BYTE* buf, int bufSize, short _host);
	int 	measure_SINT(int size, BYTE *buf, int dataSize);
	
private:
	AddressDataType &type;	///< 要求コマンド情報
	CBinBuff *chnlData; 	///< 要求コマンドデータ
	CBinBuff *cmdData; 		///< FINS送信したデータ(ヘッダ除く)
	CBinBuff *cmdCipDataType;	///< 変数の型情報
	CBinBuff *cmdCipBoolChk;	///< BOOL変数のレスポンスデータ補正情報
	CBinBuff *sendcmdData;	///< 送信コマンドデータ(ヘッダ含む)
};

#endif //___CCIP_CCIPGETVARIABLEMULTIPLEBYACCESSKEY_RESPONSE___

