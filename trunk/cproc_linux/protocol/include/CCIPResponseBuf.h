/** @file
	@brief CIPレスポンスバッファクラス・宣言部
*/

#ifndef  ___CCIP_RESOPNSE_BUF_H___
#define  ___CCIP_RESOPNSE_BUF_H___

#include "CFinsResponseBuf.h"
#include "RunMemory.h"
#include "CNSError.h"


/** @class
	@brief レスポンスバッファクラス(インターフェース)
*/

/** @class
	@brief レスポンスバッファクラス(通常)
*/
class CCIPResponseBuf : public CNSResponseBuf{
public:
	///コンストラクタ
	CCIPResponseBuf():CNSResponseBuf(&runMemory, &err){}
	virtual ~CCIPResponseBuf(){}
private:
	RunMemory runMemory;  ///< Run-Cproc間共有メモリ
	CNSError  err;  ///<  Run-Cproc間エラー情報共有インターフェイス
};


#endif //___CCIP_RESOPNSE_BUF_H___
