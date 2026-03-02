/** @file
	@brief Readマクロ用0101コマンド応答解析部・宣言部
*/

#ifndef ___READ_MACRO_RESPONSE___
#define ___READ_MACRO_RESPONSE___

#include "CFinsResponse.h"
#include "MacroResponse.h"
#include "AddressDataType.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class ReadMacroResponse : public MacroResponse {
public:
	ReadMacroResponse(AddressDataType &_type):type(_type){}
	virtual ~ReadMacroResponse(){}
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
private:
	AddressDataType &type;  ///< 共有メモリへのレスポンス位置情報
private:
	bool  setData(BYTE *buf, int size,int cntSize);
	bool  setBitData(BYTE *buf, int size);
};

#endif //___READ_MACRO_RESPONSE___


