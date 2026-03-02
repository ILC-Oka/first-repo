/** @file
	@brief プロトコルレイヤ・受信処理実行クラス
*/

#ifndef ___CFINS_RESPONSE_H___
#define ___CFINS_RESPONSE_H___

#include "CFinsResponseIF.h"
#include "MutexLock.h"

/** @class
	@brief プロトコルレイヤ・受信処理実行クラス
*/
class CFinsResponse : public CFinsResponseIF {
public:
	/// コンストラクタ
		CFinsResponse(int proc, int cmd) : procNo(proc), cmdNo(cmd), CFinsResponseIF(&dataSetBuf){}
	/// Finsコマンドのレスポンスを共有メモリにセットする
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL){
		return  respAnalyze(_host, buf, size, _cmdType, finsAddr, procNo);
	}
/**
	@brief QQ未登録/登録チェック
	@param _host [in] ホスト番号
	@param buf [in] レスポンスコードのバッファ
	@param size [in] レスポンスコードのサイズ
	@return OK/NG
	エラーのセットは行わない
*/
	bool checkQQEntry(BYTE *buf, int size){
		if(false == respAnalyze(buf)){
			//エラーのセットは行わない
			return true;
		}
		//正常応答でデータが無い場合
		if( size == 4 ) return false;
		return true;
	}
	/// デストラクタ
	virtual ~CFinsResponse(){}
protected:
/**
	@brief レスポンスデータのセット
	@param [in] ID番号
	@param [in] セットするデータ（チャネルデータ）
	@return 成功/失敗
*/
	bool setNext(unsigned short id, WORD data){
		Thread_Unsuspendable lock;
		return dataSetBuf.write(id, (BYTE*)&data, cmdNo, procNo);
	}
	bool setBit(unsigned short id, short place, WORD data){
		Thread_Unsuspendable lock;
		return dataSetBuf.writeBit(id, place, data, cmdNo, procNo);
	}
protected:
	int procNo;  ///< プロセス番号
	int cmdNo;   ///< コマンドID
private:
	CFinsResponseBuf   dataSetBuf;  ///< レスポンスを返すバッファクラス
};

#endif //___CFINS_RESPONSE_H___




