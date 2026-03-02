#include "runv3commoninclude.h"
#include "ConfigData.h"
#include "CprocCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


///<HostTable.ini読出し用
const char HOSTTABLE_INI_PATH[] = {"/fr0/etc/Hosttable.ini"}; ///<iniファイル配置場所
const char INI_SECTION_HOSTS[] = {"Hosts"}; ///< 登録ホスト数取得用Section
const char INI_ENTRY_HOSTCNT[] = {"Hosts"}; ///< 登録ホスト数

void*	ConfigData::pprgGlobal = NULL;		//PPANEL_RUN_GLOBAL*をvoid*に変更
hostTableMem*	ConfigData::pHostTable;
WORD*			ConfigData::sbUpdateFlag = NULL;
WORD*			ConfigData::swUpdateFlag = NULL;
WORD*			ConfigData::sbArea = NULL;
WORD*			ConfigData::swArea = NULL;

/**
* Hosttable.iniからホスト設定個数を取得
*/
static int getHostTableSize()
{
	char data[10] = {0};
	if( 0 >= APTProfile_getString(INI_SECTION_HOSTS, INI_ENTRY_HOSTCNT, NULL, data, 10, HOSTTABLE_INI_PATH) )
	{
		return 0;
	}
	int count = atoi(data);
	return	count;
}

///////////////////////////////////////////////////////////////////////////
/**
**	通常は、HostTable.iniからホスト登録個数を求める。
**	しかし、V600以前のデータでは、HostTable.iniがなく、RUN起動後に再作成する。
**	メモリモジュールのサイズを前もって確保しておきたいため、
**	Omron.hstファイル読出処理 PNLLD_GetHostInfo.cppのGetHostAllData(void*)関数
**	より、ホスト個数を取り出す処理を切り出す。
*/
static int GetHostNoFromOmronHst()
{
	const char*			szSubProjectPath= "/fr1/" HOST_PROJ_FNAME;
	FILE* fp = fopen( szSubProjectPath, "rb" );
	
	if( fp == NULL ){		/* V650:NSJ対応→omron.hstが無い場合はﾃﾞﾌｫﾙﾄﾌｧｲﾙを開いてみる */
		fp = fopen( HOST_NSJ_DEFNAME, "rb" );
	}
	
	if( fp == NULL ){
		return	0;
	}

	HOST_FILE_HEADER	hfHeader = {0};
	size_t	ret = fread( &hfHeader,sizeof(HOST_FILE_HEADER),1,fp );
	fclose(fp);

	if (ret != 1) {
		return 0;
	}

	#ifdef CPU_BIGEND

	#define	SWAPLONG(a)		(((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24)) 
	#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)

	hfHeader.dwFileID		= SWAPLONG(hfHeader.dwFileID);
	hfHeader.wFileVersion	= SWAPWORD(hfHeader.wFileVersion);
	hfHeader.wTotalHost		= SWAPWORD(hfHeader.wTotalHost);

	#endif

	if( hfHeader.dwFileID != HOST_FILE_ID ){
		return 0;
	}

	if( hfHeader.wFileVersion != HOST_FILE_VERSION ){
		return 0;
	}

	return	hfHeader.wTotalHost;
}

/** 
	@brief Run側にプールされている設定データへのポインタを取得する
	非メンバ関数
*/
static void *getDataModPtr(char *_name)
{
	u_int32 *mod_exec = NULL;
	mh_com  *mod_head;
	u_int16 attrev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16 tylang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char* name = _name;

	error_code ec = _os_link(&name, &mod_head, (void**)&mod_exec, &tylang, &attrev);
	if( 0 != ec ){
		printf("link error:%s(%d)\n", name, ec );
		exit(-5);
	}
	return mod_exec;
}

/** 
	@brief ホストテーブル設定データをメモリモジュールとして確保し、そのポインタを取得する
	非メンバ関数
*/
static void* getNewDataModPtr(char *_name, size_t size){
	u_int32 *mod_exec = NULL;
	mh_com  *mod_head;
	u_int16 attrev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16 tylang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char* name = _name;

	error_code ec = _os_link(&name, &mod_head, (void**)&mod_exec, &tylang, &attrev);
	if ( ec != 0 ){
		// データモジュールをリンクできない場合は、作成を試みる
		error_code ec = _os_datmod(name, size, &attrev, &tylang, MP_WORLD_ACCESS, (void**)&mod_exec, &mod_head);
		if ( ec == 0 && NULL != mod_exec ){
			memset(mod_exec, 0, size);
		}
	}
	return mod_exec;
}



ConfigData::ConfigData()
{
	// RUN広域データ構造体：データサイズ=sizeof_PANEL_RUN_GLOBAL
	if (NULL == pprgGlobal){
		pprgGlobal = static_cast<void *>(getDataModPtr(GLOBAL_DATA));
	}
	
	// $SBアップデートフラグ：データサイズ=SB_DATA_NUM * sizeof(WORD)
	if (NULL == sbUpdateFlag){
		sbUpdateFlag = static_cast<WORD *>(getDataModPtr(SB_UPFLAG_NAME));
	}
	
	// $SWアップデートフラグ：データサイズ=SW_DATA_NUM * sizeof(WORD)
	if (NULL == swUpdateFlag){	
		swUpdateFlag = static_cast<WORD *>(getDataModPtr(SW_UPFLAG_NAME));
	}
	
	// $SB実データ格納領域：データサイズ=(INTA_SB_DATA_NUM + SB_DATA_NUM) * sizeof(WORD)
	if (NULL == sbArea){
		sbArea = static_cast<WORD *>(getDataModPtr(SB_DATA_NAME));
	}
	
	// $SW実データ格納領域：データサイズ=SW_DATA_BUF_SIZE * sizeof(WORD)
	if (NULL == swArea){
		swArea = static_cast<WORD *>(getDataModPtr(SW_DATA_NAME));
	}
	
	// HostTable.ini 上に設定されているホスト個数を読み出す
	if (NULL == pHostTable)
	{
		int		hostCnt = getHostTableSize();
		if ( hostCnt <= 0 )
		{
			// 設定値が異常な場合(画面データ未格納 または V6以前でHostTable.iniが存在しない場合)
			// OMRON.HST 上に設定されているホスト個数を読み出す
			hostCnt = GetHostNoFromOmronHst();
			
			// 設定値が異常な場合は適当な数にしておく(Omron.hstが存在しないか異常な場合)
			if ( (hostCnt <= 0) || (256 < hostCnt) ){
				hostCnt = 8;
			}

			// [NSV800] CB/138関連
			// 通信設定のPT側変更で、シリアルA/B,NSJ_CPUの３ホスト分の追加がありえるため、ホスト数を+3しておく
			hostCnt += 3;

			// [0]にPTMEM、[1]以降にOmron.hstに登録されたデータを格納するので、ホスト数を+1しておく
			hostCnt++;
		}
		else if ( hostCnt < 5 )
		{
			// [NSV800] CB/160	？
			hostCnt = 5;
		}

		// [NSV800] FB/11 修正ミス(構造体変更に伴い最後のホストで4バイト不足していた)
		size_t	dataSize = sizeof(hostTableMem) - sizeof(hostRegInfo);
		dataSize += (sizeof(hostRegInfo) * hostCnt);

		// ホスト情報：データサイズ( <[HostTable.ini]のホスト定義個数> * sizeof(hostRegInfo) )
		pHostTable = static_cast<hostTableMem*>(getNewDataModPtr(HOSTTABLE_AREA, dataSize ));
		if ( NULL != pHostTable )
		{
			// データモジュールデータ部をゼロクリア
			memset( pHostTable, 0, dataSize );
			
			// データモジュール上に確保したホスト登録上限を保存
			pHostTable->hostCountMemMod = hostCnt;

			/// ホスト情報を作成
			makeHostTable();
		}
	}
}

bool	ConfigData::getHostInfo(char* hostName, hostRegInfo &info)
{
	return 0;
}

bool	ConfigData::getHostInfo(short hostNo, hostRegInfo &info)
{
	return 0;
}
	
bool	ConfigData::getHostInfo(BYTE netAddr, BYTE nodeAddr, BYTE unitAddr, hostRegInfo &info)
{
	return 0;
}

bool	ConfigData::makeHostTable()
{
	return 0;
}

void	ConfigData::unlinkDataMod()
{
	return ;
}
