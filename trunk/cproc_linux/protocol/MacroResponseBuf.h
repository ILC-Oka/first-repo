/** @file
	@brief マクロレスポンスバッファクラス・宣言部
*/

#ifndef  ___MACRO_RESOPNSE_BUF_H___
#define  ___MACRO_RESOPNSE_BUF_H___

#include "CFinsResponseBuf.h"
#include "CNSError.h"
#include "MacroDataMemory.h"


/** @class
	@brief レスポンスバッファクラス(マクロ用)
*/
class MacroResponseBuf : public CNSResponseBuf{
public:
	/// コンストラクタ
	MacroResponseBuf():CNSResponseBuf(&macroMemory, &macroErr){}
	/// 共有メモリエリアロック
	bool areaLock(){return macroMemory.areaLock();}
	/// 共有メモリエリアロック解除
	bool areaUnlock(){return macroMemory.areaUnlock();}
	/// データエリア更新フラグセット
	void setUpdateFlag(bool _flg){macroMemory.setUpdateFlag(_flg);}
	virtual ~MacroResponseBuf(){}
private:
	MacroDataMemory macroMemory;  ///< マクロレスポンス用メモリ領域
	CNSMacroError   macroErr;  ///< マクロエラーレスポンス用メモリ領域
};

#endif //___MACRO_RESOPNSE_BUF_H___
