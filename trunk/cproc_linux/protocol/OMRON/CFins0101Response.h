/** @file
	@brief プロトコルレイヤ・0101コマンド受信要求実行のインターフェイス・宣言部
*/

#ifndef ___CFINS_0101_Response___
#define ___CFINS_0101_Response___

#include "CFinsResponse.h"
#include "AddressDataType.h"
#include "CBinBuff.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CFins0101Response : public CFinsResponse {
public:
	/// コンストラクタ
	CFins0101Response(AddressDataType &_type, int proc, int cmd, CBinBuff *_chnlData, CBinBuff *_cmdData) :
	type(_type), chnlData(_chnlData), cmdData(_cmdData),makeResponse(NULL),CFinsResponse(proc,cmd){};
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr);
	bool  setSBSWData(BYTE* buf, int bufSize, short _host);
	/// デストラクタ
	virtual ~CFins0101Response(){}
private:
//==================================================
//NSV3 porting : Added to resolve building issues
//==================================================
#ifndef _LINUX
	bool setReadData(BYTE* buf, int bufSize);
#endif
	void selectDataFunc();
protected:
	bool setReadData(BYTE* buf, int bufSize);
private:
	AddressDataType &type;
	CBinBuff *chnlData; ///< 要求コマンドデータ
//==================================================
//NSV3 porting : Added to resolve building issues
//==================================================
#ifndef _LINUX
	CBinBuff *cmdData; ///< 送信したデータ(ヘッダ除く)
	bool (*makeResponse)(BYTE*, int, WORD, int, WORD&);
#endif
protected:
	CBinBuff *cmdData;
	bool (*makeResponse)(BYTE*, int, WORD, int, WORD&);
};

#endif //___CFINS_0101_Response___

