/** @file
	@brief プロトコルレイヤ・0104コマンド受信要求実行のインターフェイス・宣言部
*/

#ifndef ___CCIP_CCIPGETMEMORYMULTIPLE_RESPONSE___
#define ___CCIP_CCIPGETMEMORYMULTIPLE_RESPONSE___

#include "CCIPResponse.h"
#include "CBinBuff.h"
#include "AddressDataType.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CCIPGetMemoryMultipleResponse : public CCIPResponse {
public:
	/// コンストラクタ
	CCIPGetMemoryMultipleResponse(AddressDataType &_type, int proc, int cmd, CBinBuff *_chnlData, CBinBuff *_cmdData, CBinBuff *_cmdCipData )
	: type(_type), chnlData(_chnlData), cmdData(_cmdData), cmdCipData(_cmdCipData), CCIPResponse(proc, cmd){ };

	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
	/// デストラクタ
	virtual ~CCIPGetMemoryMultipleResponse(){};

	bool 	set(BYTE cmd[], int num, const short data[]);

private:
	bool	setReadData(BYTE* buf, int bufSize);
	bool	setOptData(BYTE* buf, int bufSize);
	bool	setData(BYTE* buf, int id);
	bool	setSBSWData(BYTE* buf, int bufSize, short _host);
	int 	measureTU_CU(int size, BYTE *buf, int dataSize);
	
private:
	AddressDataType &type;	///< 要求コマンド情報
	CBinBuff *chnlData; 	///< 要求コマンドデータ
	CBinBuff *cmdData; 		///< FINS送信したデータ(ヘッダ除く)
	CBinBuff *cmdCipData;	///< CIP送信したデータ(ヘッダ除く)
};

#endif //___CCIP_CCIPGETMEMORYMULTIPLE_RESPONSE___

