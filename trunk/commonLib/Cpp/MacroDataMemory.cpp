/** @file
@brief OS-9共有メモリ処理クラス(マクロ用)・実装部
*/
#include "CprocCommonInclude.h"

#include "MacroDataMemory.h"
#include "sema.h"
#include "CNSError.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/** 
	@brief データセット
	@param  id [in] データ番号(１～)
	@param  data [in] セットするデータ
	@return true/false
*/
bool MacroDataMemory::hasResult()
{
	///先頭のデータがセットされているかをチェックする
	return getUpdateFlag();
}

/** 
	@brief データセット
	@param  id [in] データ番号(１～)
	@param  data [in] セットするデータ
	@param  proc [in] プロセスID
	@return true/false
*/
bool MacroDataMemory::set( unsigned short id, const BYTE* data, int proc)
{
	if( data == NULL ) return false;
	mem_point->dataMacro[id-1].id = id;
	memcpy((void*)&(mem_point->dataMacro[id-1].areaInf), data, 2);
	return true;
}

/** 
	@brief データ取得
	@param  id [in] データ番号(１～)
	@param  data [in] 取得するデータ
	@param  proc [in] プロセスID
	@return true/false
*/
bool MacroDataMemory::get( unsigned short id, BYTE* data, int proc)
{
	if( data == NULL ) return false;
	if( mem_point->dataMacro[id-1].id  != id ) return false;
	memcpy(data, static_cast<void*>(&mem_point->dataMacro[id-1].areaInf), 2);
	///@todo データ取得後はクリアする必要ある？
	memset(static_cast<void*>(&mem_point->dataMacro[id-1]), 0, sizeof(inf_data));
	return true;
}

/** 
	@brief  マクロデータエリア更新フラグ設定
	@param  _flg [in] フラグ(true/false)
*/
void    MacroDataMemory::setUpdateFlag(bool _flg)
{
	Sema sem(mem_point->macroSem);
	mem_point->macroUpdateFlag = _flg;
}

/** 
	@brief  マクロデータエリア更新フラグ取得
	@return true/false
*/
bool    MacroDataMemory::getUpdateFlag()
{
	Sema  sem(mem_point->macroSem);
	return mem_point->macroUpdateFlag;
}

/** 
	@brief メモリエリアセマフォロック
	@return true/false
*/
bool MacroDataMemory::areaLock()
{
	if (_os_sema_p(&mem_point->macroSem) != 0){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,MRES_COM_ERR,0x22, 0x00, 0x00, 0x00, 0x00};
		err.set(0, res, 0);
		return false;
	}
	return true;
}

/** 
	@brief  メモリエリアセマフォ開放
	@return true/false
*/
bool MacroDataMemory::areaUnlock()
{
	if (_os_sema_v(&mem_point->macroSem) != 0){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,MRES_COM_ERR,0x23, 0x00, 0x00, 0x00, 0x00};
		err.set(0, res, 0);
		return false;
	}
	return true;
}
/** 
	@brief データクリア
	@return なし
*/
void MacroDataMemory::clear(void)
{
	memset(static_cast<void*>(&mem_point->dataMacro),
		0,
		MAX_AREADATA_NUM * sizeof(inf_data));
}
