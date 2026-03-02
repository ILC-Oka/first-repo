/** @file
	@brief ポート使用許可・禁止制御クラス・実装部
*/

//[NSV3 Porting]: File to be removed(present in commonlib): TBD

#if 0
#include "CprocCommonInclude.h"

#include "CNSPortPermit.h"
#include "CNSError.h"

#include "CFinsPort.h"

/**
外部変数宣言
*/
semaphore * CNSPortPermit::sem = NULL;
semaphore * CNSPortPermit::ev_sem = NULL;

/** 
	@brief 排他制御が必要なホストかどうか(SerialA/B)チェックする
	@param  host [in] ホストID
*/
inline bool checkHostNo(short host)
{
//	return (1 == host || 2 == host) ? true : false;
	//ホストIDには依存しない！
	return true;
}

/** 
	@brief コンストラクタ
*/
CNSPortPermit::CNSPortPermit()
{
	if (NULL != sem && NULL != ev_sem) return;

	u_int32 *mod_exec = NULL;
	mh_com  *mod_head;
	u_int16 attrev = mkattrevs(MA_REENT,1);			// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16 tylang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char* name = CNS_PORT_PERMIT;
	char* name1 = CNS_EV_PORT_PERMIT;

	if(_os_link(&name, &mod_head, (void**)&mod_exec, &tylang, &attrev) == 0 ){
		sem = (semaphore *)mod_exec;
	}else{
		exit(-1);
	}
	if(_os_link(&name1, &mod_head, (void**)&mod_exec, &tylang, &attrev) == 0 ){
		ev_sem = (semaphore *)mod_exec;
	}else{
		exit(-1);
	}

}
/** 
	@brief ポート使用禁止にする(ロックする)
	@todo 1. 2006.09.06 [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
*/
#ifdef NSV600
bool CNSPortPermit::lock()
#else
bool CNSPortPermit::lock(short host)
#endif
{
	error_code err1;

	/// todo 1. 上位ﾘﾝｸのときはA/Bで排他する
	short nHostWork = 0;
//	PLCConfig  hostInfo(host);
	ConfigData cfg;
	if(cfg.getSerialInclusive() == 1){
		if(cfg.getIsHLK() != 1){
			;
		}else{
			nHostWork = host;
		}
	}

	do{
		/// todo 1. [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
//		err1 = _os_sema_p(&sem[0]);		///< V6対応。シリアルA/B同時通信を認めない
		err1 = _os_sema_p(&sem[nHostWork]);  ///< V6対応。シリアルA/B同時通信を認める
//printf("loc err=%d,host=%d\n",err1,host);

	} while(EOS_BSIG == err1);
	if (0 != err1){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x26,0x24,0x00,0x00,0x00,0x00};
		err.set(0, res, 0);
		return false;
	}
	return true;
}
/** 
	@brief ポート使用可能にする(アンロックする)
	@todo 1. 2006.09.06 [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
*/
#ifdef NSV600
bool CNSPortPermit::unLock()
#else
bool CNSPortPermit::unLock(short host)
#endif
{
	/// todo 1. [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
//	PLCConfig  hostInfo(host);
	ConfigData cfg;
	short nHostWork = 0;
	if(cfg.getSerialInclusive() == 1){
		if(cfg.getIsHLK() != 1){
			;
		}else{
			nHostWork = host;
		}
	}
//	if(0 != _os_sema_v(&sem[0])){		///< V6対応。シリアルA/B同時通信を認めない
	if(0 != _os_sema_v(&sem[nHostWork])){  	///< V6対応。シリアルA/B同時通信を認める

#if 0
		CNSError err;
		const BYTE res[4] = {0,0,0x26,0x25};
		err.set(0, res, 0);
		return false;
#endif
//printf("unloc error host=%d\n",host);
	}
//printf("unloc OK host=%d\n",host);
	return true;
}

/** 
	@brief ポート使用禁止にする(ロックする)
	@param  host [in] ホストID
	@see  VLA_ExSendMsg()
	@todo 1. 2006.09.06 [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
	//RUN専用(FINSﾏｸﾛ実行時)
*/
bool CNSPortPermit::prohibit(short host)
{
	if (false == checkHostNo(host)) return false;
	/// todo 1. [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
#ifdef NSV600
	return lock();
#else
	return lock(host);
#endif
}

/** 
	@brief ポート使用許可にする(ロック解除する)
	@param  host [in] ホストID
	@see  VLA_ExSendMsg()
	//RUN専用(FINSﾏｸﾛ実行時)
	@todo 1. 2006.09.06 [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
*/
bool CNSPortPermit::permit(short host)
{
	if (false == checkHostNo(host)) return false;
	/// todo 1. [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
#ifdef NSV600
	return unLock();
#else
	return unLock(host);
#endif
}

/** 
	@brief ポートが使用可能かどうかチェックする
	@param  host [in] ホストID
*/
bool CNSPortPermit::check(short host)
{
	if (false == prohibit(host)){
		return false;
	}
	return permit(host);
}

/** 
	@brief ポート使用禁止にする(ロックする)
	@param  host [in] ホストID
	@param  serialFlg[in] シリアルホストフラグ
	@todo 1. 2006.09.06 [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
	//Cproc専用
*/
bool CNSPortPermit::prohibit(short host, short serialFlg)
{
	if( serialFlg == 0 ) return false;
	/// todo 1. [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
#ifdef NSV600
	return lock();
#else
	return lock(host);
#endif
}
/** 
	@brief ポート使用許可にする(ロック解除する)
	@param  host [in] ホストID
	@param  serialFlg[in] シリアルホストフラグ
	@todo 1. 2006.09.06 [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
	//Cproc専用
**/
bool CNSPortPermit::permit(short host, short serialFlg)
{
	if( serialFlg == 0 ) return false;
	/// todo 1. [NSV670] ｼﾘｱﾙA,Bﾎﾟｰﾄ排他制御なし
#ifdef NSV600
	return unLock();
#else
	return unLock(host);
#endif
}

/**
	@brief リソースの破棄
*/
void CNSPortPermit::destroy()
{
	char* name = CNS_PORT_PERMIT;
	char* name1 = CNS_EV_PORT_PERMIT;
	u_int32 tylang = 0;
	_os_unload(name, tylang);
	_os_unload(name1, tylang);
}

bool CNSPortPermit::ev_prohibit()
{
	error_code err1;
	do{
		err1 = _os_sema_p(ev_sem);
	} while(EOS_BSIG == err1);
	if (0 != err1){
		return false;
	}
	return true;
}

bool CNSPortPermit::ev_permit()
{
	_os_sema_v(ev_sem);
	return true;
}

#endif
