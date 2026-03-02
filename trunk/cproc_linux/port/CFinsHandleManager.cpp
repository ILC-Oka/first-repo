/** @file
	@brief  Finsハンドル受け渡し用キュークラス・実装部
*/
#include "CprocCommonInclude.h"

#include  "CFinsHandleManager.h"
#include  "MutexLock.h"

/**
	外部変数宣言
*/
static pthread_mutex_t handleMutex = PTHREAD_MUTEX_INITIALIZER;  ///< Finsハンドルキュー操作時のmutex変数
/// @todo 必要？
static pthread_mutex_t finsNewMutex = PTHREAD_MUTEX_INITIALIZER; ///< Finsハンドル取得時のmutex変数

/** 
	@brief  Fins_new（排他制御）
	@return Finsハンドル
*/
inline  HNET finsNew(void)
{
	MutexLock mutex(&finsNewMutex);

#ifdef _FgwDummy
	return (HNET)1;
#else //_FgwDummy
	return Fins_newReservedUnit(RUN_UNIT_NAME);
#endif //_FgwDummy
}
/** 
	@brief  Finsハンドル取得(占有)
	@return Finsハンドル
*/
HNET   CFinsHandleManager::handleGet(void)
{
	MutexLock mutex(&handleMutex);
	return handleQ.dequeue();
}

/** 
	@brief  Finsハンドル取得
	@return Finsハンドル
*/
HNET   CFinsHandleManager::get(void)
{
	HNET   h;
	///使用できるFinsハンドルが取得できるまで待つ
	for( ; ; )
	{
		h = handleGet();
		if ( h != NULL ) return h;
		if ( handleNum >= MAX_HANDLE_NUM ){
			///最大までnewしている場合はハンドルが空くまで待つ。
			_SLEEP(5);
			continue;
		}
		///最大まで達していない時は新規にFins_newする
		h = finsNew();
		if( h != NULL ){
			handleNum++;
			return h;
		}
		_SLEEP(5);
	}
}
/** 
	@brief  Finsハンドルセット(開放)
	@param Finsハンドル
	@return true : 開放 / false : 開放失敗
*/
bool   CFinsHandleManager::set(HNET _handle)
{
	bool  res;
	if(_handle == NULL )return false;
	
	MutexLock mutex(&handleMutex);
	res = handleQ.enqueue(_handle);
	return res;
}
/** 
	@brief デストラクタ
*/
CFinsHandleManager::~CFinsHandleManager()
{
	HNET h;
	for(int i = 0; i < handleNum; i++)
	{
		///FinsコマンドAPIのFinsハンドル作成
		h = handleGet();
		if( h == NULL ){
		}else{
			Fins_delete(h);
		}
	}
}
