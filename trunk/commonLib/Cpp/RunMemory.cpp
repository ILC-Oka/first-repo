/** @file
	@brief OS-9共有メモリ処理クラス・実装部
*/
#include "CprocCommonInclude.h"

#include "RunMemory.h"
#include "nsconst.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

using namespace nsconst;
/** 
	@brief モニターデータ領域のクリア
*/
void RunMemory::clear()
{
	Sema sem(getPoint()->sem);
	data_area->hlk = false;
	memset( static_cast<void *>(&data_area->data),
			0,
			MAX_MONITOR_CANNELS * sizeof(inf_data));
	memset(data_area->registedHost, 0 , MONITOR_REQUEST_PER_BIT * sizeof(WORD));
}

/** 
	@brief データセット
	@param  id [in] データ番号
	@param  data[in] セットするデータへのポインタ
	@param  proc[in] プロセス番号
	@return true/false
*/
bool RunMemory::set(unsigned short id, const BYTE* pdata, int proc)
{
	if( pdata == NULL ){
		return false;
	}
	if( id <= 0 || id > MAX_AREADATA_NUM ){
		return false;
	}
	if( proc < 0 || proc >= MAX_PROC_NUM ){
		return false;
	}
	int parm = MEM_AREA_POINT[proc] + id;
	if( parm < 0 || parm > MAX_AREADATA_NUM ){
		return false;
	}
	Sema sem(getPoint()->sem);
	///データセット
	data_area->data[parm-1].id = id;
	memcpy(static_cast<void*>(&data_area->data[parm-1].areaInf),pdata, sizeof(WORD));
	return true;
}

/** 
	@brief データセット
	@param  id [in] データ番号
	@param  data[in] セットするデータへのポインタ
	@param  cmd[in] コマンドID
	@param  proc[in] プロセス番号
	@return true/false
*/
bool RunMemory::set(unsigned short id, const BYTE* pdata, int cmd, int proc)
{
	if( pdata == NULL ){
		return false;
	}
	if( id <= 0 || id > MAX_AREADATA_NUM ){
		return false;
	}
	if( proc < 0 || proc >= MAX_PROC_NUM ){
		return false;
	}
	int parm = MEM_AREA_POINT[proc] + id;
	if( parm < 0 || parm > MAX_AREADATA_NUM ){
		return false;
	}

	Sema sem(getPoint()->sem);
	if (proc == ID_RUN_FOR_CPROC && cmd != data_area->commandID) return false;
	///データセット
	data_area->data[parm-1].id = id;
	memcpy(static_cast<void*>(&data_area->data[parm-1].areaInf),pdata, sizeof(WORD));
	return true;
}

/** 
	@brief データ取得
	@param  id [in] 取得するデータ番号
	@param  data[out] 取得するデータへのポインタ
	@param  proc[in] プロセス番号
	@return true/false
*/
bool RunMemory::get(unsigned short id, BYTE* pdata, int proc)
{
	if( pdata == NULL ){
		return false;
	}
	if( id <= 0 || id > MAX_AREADATA_NUM ){
		return false;
	}
	if( proc < 0 || proc >= MAX_PROC_NUM ){
		return false;
	}
	int parm = MEM_AREA_POINT[proc] + id;
	if( parm < 0 || parm > MAX_AREADATA_NUM ){
		return false;
	}
	if( data_area->data[parm-1].id != id ){
		return false;
	}

	Sema sem(getPoint()->sem);
	memcpy(pdata,static_cast<void*>(&data_area->data[parm-1].areaInf), sizeof(WORD));
	return true;
}

/**
	@brief 常時モニタ共有メモリ情報格納
	@param proc[in] プロセス番号
	@param num[in] チャネル数
	@return true/false
*/
bool RunMemory::registUsualMonitor(int proc, int num)
{
	if (proc != ID_RUN_FOR_CPROC){
		info[proc-1].proc = proc;
		info[proc-1].channelNum = num;
		return true;
	} else {
		return false;
	}
}

/**
	@brief モニタID登録
	@param _id[in] モニタID
*/
void RunMemory::setMonitorID(short _id)
{
	if (MAX_MONITOROBJ_NUM > _id && -1 < _id){
		Sema sem(getPoint()->sem);
		div_t d = div(_id, 16);
		data_area->registedHost[d.quot] |= BIT((unsigned short)d.rem);
	}
}

/**
	@brief モニタ取得終了フラグのセット
	@param _id[in] モニタID
*/
void RunMemory::setGotSign(short _id)
{
	if (MAX_MONITOROBJ_NUM > _id && -1 < _id){
		Sema sem(getPoint()->sem);
		div_t d = div(_id, 16);
		data_area->monotorHost[d.quot] |= BIT((unsigned short)d.rem);
	}
}

/**
	@brief 全コマンドのモニタ終了チェック
	@return true/false
*/
bool RunMemory::hasAllResult()
{
	if (getHlk()) return true;
	if (!isRegist()) return false;

	Sema sem(data_area->sem);
	if (data_area->registedHost[0] != 0){
		for (int i = 0; i<MONITOR_REQUEST_PER_BIT; i++){
			if (data_area->registedHost[i] == 0) break;
			data_area->monotorHost[i] &= data_area->registedHost[i];
			if (data_area->monotorHost[i] ^ data_area->registedHost[i]){
				return false;
			}
		}
	}
	return true;
}

/**
	@brief モニタID全セット
	@return true/false
	通信エラー発生時などに全モニタ完了扱いにする
*/
void RunMemory::setAllGotSign()
{
	Sema sem(data_area->sem);
	for (int i = 0; i<MONITOR_REQUEST_PER_BIT; i++){
		if (data_area->registedHost[i] == 0) break;
		data_area->monotorHost[i] |= data_area->registedHost[i];
	}
}


/**
	@brief	モニタ登録有無フラグのセット
			※ホストIDはチェックした上でこのメソッドに渡すこと
	@param _id[in]	ホストID
	@note. 2012.07.04 [APT12-013] 新規作成 READHOSTWがエラーとなる件に際しRunMemoryクラスへのホスト登録情報追加
*/
void RunMemory::setMonitorRegistFlag( short hostID )
{
	Sema sem( getPoint()->MonitorRegisterdSem );
	div_t HostIDdiv = div( hostID, 16 );
	data_area->MonitorRegisterdFlag[HostIDdiv.quot] |= BIT( ( unsigned short )HostIDdiv.rem );
}

/**
	@brief	モニタ登録有無フラグの取得
			※ホストIDはチェックした上でこのメソッドに渡すこと
	@param _id[in]	ホストID
	@note. 2012.07.04 [APT12-013] 新規作成 READHOSTWがエラーとなる件に際しRunMemoryクラスへのホスト登録情報追加
*/
bool RunMemory::getMonitorRegistFlag( short hostID )
{
	Sema sem( getPoint()->MonitorRegisterdSem );
	div_t HostIDdiv = div( hostID, 16 );
	return data_area->MonitorRegisterdFlag[HostIDdiv.quot] & BIT( ( unsigned short )HostIDdiv.rem );
}

/**
	@brief	モニタ登録有無フラグの初期化
	@note. 2012.07.04 [APT12-013] 新規作成 READHOSTWがエラーとなる件に際しRunMemoryクラスへのホスト登録情報追加
*/
void RunMemory::resetMonitorRegistFlag( void )
{
	Sema sem( getPoint()->MonitorRegisterdSem );
	memset( data_area->MonitorRegisterdFlag, 0, sizeof( data_area->MonitorRegisterdFlag ) );
}

/**
	@brief	常時ログ登録有無フラグのセット
			※ホストIDはチェックした上でこのメソッドに渡すこと
	@param _id[in]	ホストID
	@note. 2012.07.04 [APT12-013] 新規作成 READHOSTWがエラーとなる件に際しRunMemoryクラスへのホスト登録情報追加
*/
void RunMemory::setUsualMonitorRegistFlag( short hostID )
{
	Sema sem( getPoint()->UsualMonitorRegisterdSem );
	div_t HostIDdiv = div( hostID, 16 );
	data_area->UsualMonitorRegisterdFlag[HostIDdiv.quot] |= BIT( ( unsigned short )HostIDdiv.rem );
}

/**
	@brief	常時ログ登録有無フラグの取得
			※ホストIDはチェックした上でこのメソッドに渡すこと
	@param _id[in]	ホストID
	@note. 2012.07.04 [APT12-013] 新規作成 READHOSTWがエラーとなる件に際しRunMemoryクラスへのホスト登録情報追加
*/
bool RunMemory::getUsualMonitorRegistFlag( short hostID )
{
	Sema sem( getPoint()->UsualMonitorRegisterdSem );
	div_t HostIDdiv = div( hostID, 16 );
	return data_area->UsualMonitorRegisterdFlag[HostIDdiv.quot] & BIT( ( unsigned short )HostIDdiv.rem );
}

/**
	@brief	常時ログ登録有無フラグの初期化
	@note. 2012.07.04 [APT12-013] 新規作成 READHOSTWがエラーとなる件に際しRunMemoryクラスへのホスト登録情報追加
*/
void RunMemory::resetUsualMonitorRegistFlag( void )
{
	Sema sem( getPoint()->MonitorRegisterdSem );
	memset( data_area->UsualMonitorRegisterdFlag, 0, sizeof( data_area->UsualMonitorRegisterdFlag ) );
}

/**
	@brief	指定ホストのモニタが登録されているかをチェック
			※ホストIDはチェックした上でこのメソッドに渡すこと
	@param _id[in]	ホストID
	@return			true：モニタ登録あり
					false：モニタ登録なし
	@note. 2012.07.04 [APT12-013] 新規作成 READHOSTWがエラーとなる件に際しRunMemoryクラスへのホスト登録情報追加
*/
bool RunMemory::getAllMonitorRegistFlag( short hostID )
{
	return getUsualMonitorRegistFlag( hostID ) || getMonitorRegistFlag( hostID );
}

