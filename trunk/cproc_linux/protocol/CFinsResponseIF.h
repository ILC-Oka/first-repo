/** @file
	@brief プロトコルレイヤ・受信処理実行クラス
*/

#ifndef ___CFINS_RESPONSE_IF_H___
#define ___CFINS_RESPONSE_IF_H___

#include "CNSResponseSetter.h"
#include "CFinsResponseBuf.h"

/**
	定数定義
*/
const BYTE NOMAL_RESPCODE[] = {0x00, 0x00};

/** @class
	@brief プロトコルレイヤ・受信処理実行クラス
*/
class CFinsResponseIF : public CNSResponseSetter {
public:
	/// コンストラクタ
	CFinsResponseIF(CNSResponseBuf* _buf): resBuf(_buf){}
	/// Finsコマンドのレスポンスを共有メモリにセットする
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL) = 0;
	/// デストラクタ
	virtual ~CFinsResponseIF(){}
protected:
/**
	@brief コマンド応答解析
	@param buf [in] レスポンスコードのバッファ
	@return 正常応答(true)/エラー応答(false)
*/
	bool respAnalyze(BYTE *buf)
	{
		if( buf == NULL ) return false;
		if( memcmp(&buf[2],NOMAL_RESPCODE, 2) == 0 ) return true;
		return false;
	}

/**
	@brief コマンド応答解析エラー情報をセットする
	@param _host [in] ホスト番号
	@param buf [in] レスポンスコードのバッファ
	@param size [in] レスポンスコードのサイズ
	@param _cmdType [in] コマンド種別
	@param finsAddr [in] コマンド送信時のFinsアドレス
	@param proc [in] プロセス番号
	@return 正常応答(true)/エラー応答(false)
*/
	bool respAnalyze(short _host, BYTE *buf, int size, int _cmdType, BYTE* finsAddr, int proc)
	{
		if(buf==NULL) return false;
		int _cmd = 0;
		if(size <= 0){
			_cmd = size;
		}else{
			_cmd = _cmdType;
		}
		if(true == respAnalyze(buf)) return true;
		// エラーを送信
		
		BYTE bBuf[RESPCODE_ENDCODE_SIZE];
		memset( bBuf, 0x00, sizeof(bBuf) );
		memcpy( bBuf, buf, 4 );	//FINSのエラーコードは、先頭4バイトのみのため4バイト分コピーする。 
		if(finsAddr == NULL){
			resBuf->setError(_cmd, _host, bBuf, proc);
		}else{
			resBuf->setError(_cmd, _host, bBuf, finsAddr, proc);
		}
		return false;
	}
private:
	CNSResponseBuf* resBuf;  ///< レスポンスバッファ
};

#endif //___CFINS_RESPONSE_H___
