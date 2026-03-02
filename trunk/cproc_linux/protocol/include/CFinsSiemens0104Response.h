/** @file
	@brief プロトコルレイヤ・0104コマンド受信要求実行のインターフェイス・宣言部
*/

#ifndef ___CFINS_SIEMENS0104_Response___
#define ___CFINS_SIEMENS0104_Response___

#include "CFinsResponse.h"
#include "CBinBuff.h"
#include "AddressDataType.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CFinsSiemens0104Response : public CFinsResponse {
public:
	/// コンストラクタ
	CFinsSiemens0104Response(AddressDataType &_type, int proc, int cmd)
	: type(_type), chnlData(NULL), cmdData(NULL),CFinsResponse(proc, cmd){ };
	CFinsSiemens0104Response(AddressDataType &_type, int proc, int cmd, CBinBuff *_chnlData, CBinBuff *_cmdData)
	: type(_type), chnlData(_chnlData), cmdData(_cmdData),CFinsResponse(proc, cmd){ };
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
	bool  setSBSWData(BYTE* buf, int bufSize, short _host);
	/// ビット値を共有メモリに複合セット
	bool set(BYTE cmd[], int num, const short data[]);
	/// デストラクタ
	virtual ~CFinsSiemens0104Response(){};
private:
	bool  setReadData(BYTE* buf, int bufSize);
	bool  setOptData(BYTE* buf, int bufSize);
	bool  setData(BYTE* buf, int id);
private:
	AddressDataType &type; ///< 要求コマンド情報
	CBinBuff *chnlData; ///< 要求コマンドデータ
	CBinBuff *cmdData; ///< 送信したデータ(ヘッダ除く)
};

#endif //___CFINS_SIEMENS0104_Response___

