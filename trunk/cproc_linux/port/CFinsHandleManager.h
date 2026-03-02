/** @file
	@brief  Finsハンドル受け渡し管理クラス・宣言部
*/
#ifndef __CFINS_HANDLE_MANAGER_H__
#define __CFINS_HANDLE_MANAGER_H__

#include "CFinsHandleQueue.h"
/**
	定数定義
*/
const  int  MAX_HANDLE_NUM = 30;  ///< 最大ハンドル数

/** @class
	@brief メッセージオブジェクト受け渡し用キュークラス
	扱えるFinsハンドルに限りがあるので、必要に応じて空きハンドルを渡す
	（ホスト単位でFinsハンドルを取得できない）
*/
class CFinsHandleManager{
public:
	/// コンストラクタ
	CFinsHandleManager():handleNum(0){}
	/// デストラクタ
	virtual ~CFinsHandleManager();
	HNET   get(void);
	HNET   handleGet(void);
	bool   set(HNET _handle);
private:
	CFinsHandleQueue handleQ;  ///< 空きハンドル格納キュー
	int handleNum;  ///< 使用中のハンドル数
};
#endif //__CFINS_HANDLE_MANAGER_H__
