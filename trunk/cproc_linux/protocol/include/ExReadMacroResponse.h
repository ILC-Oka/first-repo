/** @file
	@brief Readマクロ用0101コマンド応答解析部・宣言部
*/

#ifndef ___EX_READ_MACRO_RESPONSE___
#define ___EX_READ_MACRO_RESPONSE___

#include "CFinsResponse.h"
#include "MacroResponse.h"
#include "AddressDataType.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class ExReadMacroResponse : public MacroResponse {
public:
	ExReadMacroResponse(AddressDataType &_type):type(_type){}
	virtual ~ExReadMacroResponse(){}
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
private:
	AddressDataType &type;  ///< 共有メモリへのレスポンス位置情報
private:
	bool  setData(BYTE *buf, int size,int cntSize);
	bool  setBitData(BYTE *buf, int size);
};

#endif //___EX_READ_MACRO_RESPONSE___


