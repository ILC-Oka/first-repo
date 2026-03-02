/** @file
	@brief Readマクロ用0101コマンド応答解析部・宣言部
*/

#ifndef ___SIEMENSREAD_MACRO_RESPONSE___
#define ___SIEMENSREAD_MACRO_RESPONSE___

#include "CFinsResponse.h"
#include "MacroResponse.h"
#include "AddressDataType.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class SiemensReadMacroResponse : public MacroResponse {
public:
	SiemensReadMacroResponse(AddressDataType &_type, BYTE ioKind):type(_type)
	{
		m_ioKind = ioKind;
	}
	virtual ~SiemensReadMacroResponse(){}
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
private:
	AddressDataType &type;  ///< 共有メモリへのレスポンス位置情報
private:
	bool  setData(BYTE *buf, int size,int cntSize);
	bool  setBitData(BYTE *buf, int size);
	BYTE m_ioKind;
};

#endif //___SIEMENSREAD_MACRO_RESPONSE___


