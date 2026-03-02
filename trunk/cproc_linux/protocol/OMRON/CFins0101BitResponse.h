/** @file
	[NSV821C] 2009.07.31 Modbusビット読出し対応 新規作成 kajikawa
	@brief プロトコルレイヤ・0101コマンド受信要求実行のインターフェイス・宣言部
*/

#ifndef ___CFINS_0101_BIT_Response___
#define ___CFINS_0101_BIT_Response___

#include "CFins0101Response.h"
#include "AddressDataType.h"
#include "CBinBuff.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CFins0101BitResponse : public CFins0101Response {
public:
	/// コンストラクタ
	CFins0101BitResponse(AddressDataType &_type, int proc, int cmd, CBinBuff *_chnlData, CBinBuff *_cmdData) :
	CFins0101Response(_type,proc,cmd,_chnlData,_cmdData){};
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr);
	
	/// デストラクタ
	virtual ~CFins0101BitResponse(){}
};

#endif //___CFINS_0101_BIT_Response___

