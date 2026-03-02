// 2008.02.18 [NSV800] CIP-FINSカプセル化 setSegment2を削除、setSegment⇒SetMessageに改名
// 2008.01.31 [NSV800] CIP通信テスト対応　新規作成
/** @file
@brief CPROC→RUN応答時プロセス間通信用OS-9共有メモリ(ユーザコマンド用)処理クラス・実装部
///		CPROC→RUN方向にユーザコマンドのレスポンスを返すための共有メモリ dataUserCmd を操作するためのクラス
///		セマフォは、マクロ用のものを共用する。
*/
#include "CprocCommonInclude.h"

#include "UserCmdMemory.h"
#include "sema.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/** 
	@brief データセット
	@param  id [in] データ番号(１～)
	@param  data [in] セットするデータ
	@return true/false
*/
bool UserCmdMemory::hasResult()
{
	///先頭のデータがセットされているかをチェックする
	return (getUpdateLength() > 0);
}

/** 
	@brief データセット
	@param  data [in] セットするデータ
	@param  len  [in] データ長
	@return true/false
*/
bool UserCmdMemory::setMessage( const BYTE* data, size_t len )
{
	if( data == NULL ) return false;
	Sema sem(mem_point->userCmdSem);
	memcpy((void*)&(mem_point->dataUserCmd), data, len );
	return true;
}


/** 
	@brief データ取得
	@param  data [in] 取得するデータ
	@param  len  [in] データ長
	@return true/false
*/
bool UserCmdMemory::getMessage( BYTE* data, size_t len)
{
	if( data == NULL ) return false;
	Sema sem(mem_point->userCmdSem);
	memcpy(data, static_cast<void*>(&mem_point->dataUserCmd), len );
	return true;
}


/** 
	@brief  データエリア長格納
	@param  _len [in] データ長
*/
void    UserCmdMemory::setUpdateLength(int _len)
{
	Sema sem(mem_point->userCmdSem);
	mem_point->userCmdLen = _len;
}

/** 
	@brief  データエリア長取得
	@return legth
*/
int    UserCmdMemory::getUpdateLength()
{
	Sema  sem(mem_point->userCmdSem);
	return mem_point->userCmdLen;
}

/** 
	@brief メモリエリアセマフォロック
	@return true/false
*/
bool UserCmdMemory::areaLock()
{
	if (_os_sema_p(&mem_point->userCmdSem) != 0){
		/// 2008.02.28 [NSV800]播戸 UserCmdMemoryのレスポンスはCNSErrorではない
#if 0
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,MRES_COM_ERR,0x22, 0x00,0x00,0x00,0x00};
		err.set(0, res, 0);
#endif
		return false;
	}
	return true;
}

/** 
	@brief  メモリエリアセマフォ開放
	@return true/false
*/
bool UserCmdMemory::areaUnlock()
{
	if (_os_sema_v(&mem_point->userCmdSem) != 0){
		/// 2008.02.28 [NSV800]播戸 UserCmdMemoryのレスポンスはCNSErrorではない
#if 0
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,MRES_COM_ERR,0x23, 0x00,0x00,0x00,0x00 };
		err.set(0, res, 0);
#endif
		return false;
	}
	return true;
}
/** 
	@brief データクリア
	@return なし
*/
void UserCmdMemory::clear(void)
{
	memset(static_cast<void*>(&mem_point->dataUserCmd), 0, NSSHARE_USERCMD_SZ);
}
