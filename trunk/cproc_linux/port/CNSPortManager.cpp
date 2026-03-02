/** @file
	@brief ポートマネージャークラス（インターフェイス）・実装部
*/
#include "CprocCommonInclude.h"

#include "CNSPortManager.h"
CNSPort* CNSPortManager::ports[MAX_HOST_NUM] = {NULL};
/** 
	@brief コンストラクタ
*/
CNSPortManager::CNSPortManager()
{
}

/** 
	@brief Portオブジェクト取得
	@param protcol [in] プロトコル種別識別子
	@param hostNo [in] ホスト番号
	@param portType [in] ポート種別識別し
	@return  Portオブジェクト
*/

CNSPort* CNSPortManager::get(int protcol, int hostNo, int portType)
{
	//プロトコル種別チェック
	if( protcol < 0 || protcol > MAX_PROTCOL_KIND){
		return NULL;
	}
	//ホスト番号チェック
	if(hostNo < 0 || hostNo > MAX_HOST_NUM){
		return NULL;
	}
	///@todo 現在プロトコルはFins限定
	if( ports[hostNo] == NULL ){
		CFinsPortFactory p;
		ports[hostNo] = p.create(portType);
	}
	return ports[hostNo];
}

/** 
	@brief 投入待ちの優先コマンドの数をカウントアップ
	@param hostNo [in] ホスト番号
*/
void CNSPortManager::incrementPriorReqCount(int hostNo)
{
	//ホスト番号チェック
	if(hostNo < 0 || hostNo > MAX_HOST_NUM){
		return;
	}
	if( ports[hostNo] != NULL )
	{
		ports[hostNo]->incrementPriReqCount();
	}
}

/** 
	@brief　ポートを占有する(優先コマンド用)
	@param hostNo [in] ホスト番号
*/
void CNSPortManager::CatchPort(int hostNo)
{
	//ホスト番号チェック
	if(hostNo < 0 || hostNo > MAX_HOST_NUM){
		return;
	}
	if( ports[hostNo] != NULL )
	{
		ports[hostNo]->portLockForPriorReq();
	}
}
/** 
	@brief ポートの占有を開放する(優先コマンド用)
	@param hostNo [in] ホスト番号
	@@@優先コマンドがなくなるまで占有しつづける
*/
void CNSPortManager::ReleasePort(int hostNo)
{
	//ホスト番号チェック
	if(hostNo < 0 || hostNo > MAX_HOST_NUM){
		return;
	}

	if( ports[hostNo] != NULL )
	{
		ports[hostNo]->portUnLockForPriorReq();
	}
}

/** 
	@brief　ポートを占有する(通常コマンド)
	@param hostNo [in] ホスト番号
*/
void CNSPortManager::portLock(int hostNo)
{
	//ホスト番号チェック
	if(hostNo < 0 || hostNo > MAX_HOST_NUM){
		return;
	}

	if( ports[hostNo] != NULL )
	{
		ports[hostNo]->portLock();
	}
}

/** 
	@brief　ポートを占有する(通常コマンド用)
	@param hostNo [in] ホスト番号
*/
void CNSPortManager::portUnLock(int hostNo)
{
	//ホスト番号チェック
	if(hostNo < 0 || hostNo > MAX_HOST_NUM){
		return;
	}

	if( ports[hostNo] != NULL )
	{
		ports[hostNo]->portUnLock();
	}
}

/** 
	@brief デストラクタ
*/
CNSPortManager::~CNSPortManager()
{
}
