/** @file
	@brief  Finsハンドル受け渡し用キュークラス・宣言部
*/
#ifndef __CFINS_HANDLE_QUEUE_H__
#define __CFINS_HANDLE_QUEUE_H__

#include "CNSBaseQueue.h"

/**
	定数定義
*/
const LPCSTR RUN_UNIT_NAME = "HMI_RUN_FINS";   ///< FinsAPIに渡すユニット名

/** @class
	@brief メッセージオブジェクト受け渡し用キュークラス・宣言部
	Finsコマンド通信用のハンドルの空きを管理するためのバッファ（キュー）
*/
class CFinsHandleQueue : public CNSBaseQueue{
public:
	/// コンストラクタ
	CFinsHandleQueue(){}
	/// エンキュー
	bool enqueue(HNET _handle){ return CNSBaseQueue::enqueue(static_cast<void*>(_handle)); }
	/// デキュー
	HNET dequeue(){ return static_cast<HNET>(CNSBaseQueue::dequeue()); }
	/// デストラクタ
	virtual ~CFinsHandleQueue(){}
};



#endif //__CFINS_HANDLE_QUEUE_H__
