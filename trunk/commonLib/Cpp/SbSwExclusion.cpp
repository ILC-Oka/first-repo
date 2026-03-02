/** @file
	@brief 排他制御クラス
*/
#include "CprocCommonInclude.h"

#include "SbSwExclusion.h"
#include "CNSError.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
外部変数定義
*/
semaphore * SbExclusion::sbsem = NULL;  ///< SBデータ用セマフォ変数へのポインタ
semaphore * SwExclusion::swsem = NULL;  ///< SWデータ用セマフォ変数へのポインタ
semaphore * SbUpFlgExclusion::sbFlgsem = NULL;  ///< SB更新フラグ用セマフォ変数へのポインタ
semaphore * SwUpFlgExclusion::swFlgsem = NULL;  ///< 更新フラグ用SWセマフォ変数へのポインタ

/** 
	@brief コンストラクタ(Exclusion)
	共有メモリ獲得/リンク
	@param _name [in] セマフォ名称
	@param _sem [in/out] セマフォオブジェクト
*/
Exclusion::Exclusion(char *_name, semaphore **_sem){
	if (NULL == *_sem){
		mh_com  *mod_head;
		u_int16 attrev = mkattrevs(MA_REENT,1);
		u_int16 tylang = mktypelang(MT_DATA,ML_ANY);
		char* name = _name;
//		int size = sizeof(semaphore);
		if(_os_link(&name, &mod_head, (void**)_sem, &tylang, &attrev) != 0){
			exit( -1);
		}
	}

	sem = *_sem;
	error_code err;
	///シグナルを受信した場合はセマフォの取得をやりなおす
	do {
		err =_os_sema_p(sem);
	} while(EOS_BSIG == err);
	if (0 != err){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x26,0x20, 0x00, 0x00, 0x00, 0x00};
		err.set(0, res, 0);
	}
}

/** 
	@brief リソースの破棄
*/
void Exclusion::destroy()
{
	u_int32 tylang = 0;
	_os_unload(SB_SEMAPHORE_NAME, tylang);
	_os_unload(SW_SEMAPHORE_NAME, tylang);
	_os_unload(SB_UPDATE_FLG_SEMAPHORE_NAME, tylang);
	_os_unload(SW_UPDATE_FLG_SEMAPHORE_NAME, tylang);
}

/** 
	@brief セマフォの開放
*/
void Exclusion::semFree()
{
	error_code err;
	if ((err =  _os_sema_v(sem)) != 0){
	}
}
/** 
	@brief デストラクタ
*/
Exclusion::~Exclusion()
{
}
