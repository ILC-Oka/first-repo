/** @file
@brief CCIPMacroReadNEXResponse応答解析部・宣言部
*/

#ifndef ___CCIP_READMACRO_NEXRESPONSE___
#define ___CCIP_READMACRO_NEXRESPONSE___

#include "CFinsResponse.h"
#include "CCIPMacroResponse.h"
#include "AddressDataType.h"

//CIPでは、エンディアンを反転する必要があるため、ReadMacroResponseからコピペして作成

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CCIPMacroReadNEXResponse : public CCIPMacroResponse {
public:
	CCIPMacroReadNEXResponse(AddressDataType &_type, CBinBuff *_sendcmdData, CBinBuff *_cmdCipBoolChk):type(_type),sendcmdData(_sendcmdData),cmdCipBoolChk(_cmdCipBoolChk){}
	virtual ~CCIPMacroReadNEXResponse(){}
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
private:
	AddressDataType &type;  ///< 共有メモリへのレスポンス位置情報
	
	//バイト数を格納するメンバ変数追加
	CBinBuff *sendcmdData;	///< 送信コマンドデータ
	CBinBuff *cmdCipBoolChk;	///< BOOL型変数レスポンスデータ補正情報
private:
	bool  setData(BYTE *buf, int size,int cntSize);
	bool  setBitData(BYTE *buf, int size);
};

#endif //___CCIP_READMACRO_NEXRESPONSE___


