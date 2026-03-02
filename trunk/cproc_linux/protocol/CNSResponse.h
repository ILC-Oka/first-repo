/** @file
	@brief 通信プロセスからモニター結果を受信するクラス・宣言部
*/
#ifndef __CNS_RESPONSE_H__
#define __CNS_RESPONSE_H__


#include "CNSResponseGetter.h" 
#include "RunResponseBuf.h" 

/** @class
	@brief 通信プロセスから結果を受信するクラス・宣言部
*/
class CNSResponse : public CNSResponseGetter {
public:
	/// コンストラクタ
	CNSResponse(){}
	/// レスポンスデータの有無のチェック
	virtual bool hasResult() {return true;}
	/// レスポンスD-タの取得
	virtual bool result(unsigned short _id, unsigned char *_buf, int proc)
		{ return buf.read(_id, _buf, proc); }
	/// デストラクタ
	virtual ~CNSResponse(){}
private:
	RunResponseBuf buf;  ///< 共有メモリ読み出しオブジェクト
};

#endif //__CNS_RESPONSE_H__
