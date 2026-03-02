/** @file
	@brief プロトコルレイヤ・受信処理実行クラス
*/

#ifndef ___CCIP_RESPONSE_H___
#define ___CCIP_RESPONSE_H___

#include "CCIPResponseIF.h"
#include "MutexLock.h"

//[taglist]
//#include "TagListUse.h"

/** @class
	@brief プロトコルレイヤ・受信処理実行クラス
*/
class CCIPResponse : public CCIPResponseIF {
public:
	/// コンストラクタ
		CCIPResponse(int proc, int cmd) : procNo(proc), cmdNo(cmd), CCIPResponseIF(&dataSetBuf){}
	/// CIPコマンドのレスポンスを共有メモリにセットする
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL){
		return  respAnalyze(_host, buf, size, _cmdType, finsAddr, procNo);
	}
	/// デストラクタ
	virtual ~CCIPResponse(){}
	
protected:
/**
	@brief レスポンスデータのセット
	@param [in] ID番号
	@param [in] セットするデータ（チャネルデータ）
	@return 成功/失敗
*/
	bool setNext(unsigned short id, WORD data){
		Thread_Unsuspendable lock;
		return (bool)dataSetBuf.write(id, (BYTE*)&data, cmdNo, procNo);
	}
	bool setBit(unsigned short id, short place, WORD data){
		Thread_Unsuspendable lock;
		return (bool)dataSetBuf.writeBit(id, place, data, cmdNo, procNo);
	}
	bool setChannelRMW(unsigned short id, unsigned short bitMask, WORD data){
			Thread_Unsuspendable lock;
			CIP_DEBUG_PRINT("setChannelRMW bitMask = %d\n",bitMask);
			return dataSetBuf.writeBitMulti(id, bitMask, data, cmdNo, procNo);
		}
	
protected:
	int procNo;  ///< プロセス番号
	int cmdNo;   ///< コマンドID
	
private:
	CCIPResponseBuf   dataSetBuf;  ///< レスポンスを返すバッファクラス
};

#endif //___CCIP_RESPONSE_H___




