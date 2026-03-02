/** @file
	@brief CIPマクロ用コマンド応答解析部・宣言部
*/

#ifndef ___CIP_MACRO_RESPONSE___
#define ___CIP_MACRO_RESPONSE___

#include "CCIPResponseIF.h"
#include "MacroResponseBuf.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CCIPMacroResponse : public CCIPResponseIF {
public:
	CCIPMacroResponse():CCIPResponseIF(&macroBuf){}
	virtual ~CCIPMacroResponse(){}
/**
	@brief レスポンスバッファのエラーチェック
	@param _host [in] ホストID
	@param buf [in] レスポンスバッファ
	@param size [in] レスポンスバッファのサイズ
	@param _cmdType [in] コマンド種別
	@param hostType [in] ホストタイプ
	@param finsAddr [in] Finsアドレス
	@return true/false
*/
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL)
	{
		return respAnalyze(_host, buf, size, _cmdType, finsAddr, 0);
	}
/**
	@brief 共有メモリエリア規制フラグセット
	@param _flg [in] セットするフラグ(true/false)
	@return なし
*/
	void setUpdateFlag(bool _flg){
		macroBuf.setUpdateFlag(_flg);
	}
protected:
/**
	@brief レスポンスデータのセット
	@param id [in] ID番号
	@param data [in] セットするデータ（チャネルデータ）
	@return treu/false
*/
	bool setNext(unsigned short id, WORD data){
		return macroBuf.write(id, (BYTE*)&data, 0);  ///< @todo 0はRun マクロはRun固定でいいか？
	}
/**
	@brief レスポンスデータのセット
	@param [in] ID番号
	@param [in] セットするデータ（チャネルデータ）
	@return true/false
*/
	bool setNext(unsigned short id, BYTE* data){
		return (bool)macroBuf.write(id, data, 0);  ///< @todo 0はRun マクロはRun固定でいいか？
	}
/**
	@brief 共有メモリエリアロック
*/
	void areaLock(){
		macroBuf.areaLock();
	}
/**
	@brief 共有メモリエリアロック解除
*/
	void areaUnlock(){
		macroBuf.areaUnlock();
	}
private:
	MacroResponseBuf  macroBuf;  ///< データとエラー内容セット
};

#endif //___CIP_MACRO_RESPONSE___


