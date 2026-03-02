/** @file
	@brief プロトコルレイヤ・0101コマンド受信要求実行のインターフェイス・宣言部
*/

#ifndef ___CFINS_SIEMENS0101_Response___
#define ___CFINS_SIEMENS0101_Response___

#include "CFinsResponse.h"
#include "AddressDataType.h"
#include "CBinBuff.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CFinsSiemens0101Response : public CFinsResponse {
public:
	/// コンストラクタ
	CFinsSiemens0101Response(AddressDataType &_type, int proc, int cmd, CBinBuff *_chnlData, CBinBuff *_cmdData) :
	type(_type), chnlData(_chnlData), cmdData(_cmdData),makeResponse(NULL),CFinsResponse(proc,cmd){};
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr);
	bool  setSBSWData(BYTE* buf, int bufSize, short _host);
	/// デストラクタ
	virtual ~CFinsSiemens0101Response(){}
private:
	bool setReadData(BYTE* buf, int bufSize);
	void selectDataFunc();
private:
	AddressDataType &type;
	CBinBuff *chnlData; ///< 要求コマンドデータ
	CBinBuff *cmdData; ///< 送信したデータ(ヘッダ除く)
	bool (*makeResponse)(BYTE*, int, WORD, int, WORD&);
};

#endif //___CFINS_SIEMENS0101_Response___

