/** @file
	@brief デバイス初期設定値格納クラス・実装部
	Runの構造体を参照する処理（Step2専用）
	@todo このクラス自体がStep2暫定仕様。URL対応後に変更予定
*/

#include "CprocCommonInclude.h"

#include "nsconst.h"

#include "cipcoreapi.h"	// CIPExplicitType_CLASS3,CIPExplicitType_UCMMを使用
#include "ccipcommon.h"
#include "ConfigData.h"	// HOST以外は競合回避対策済みのはず

#define _CHK_NSJ
#include "apt2api.h"	// getNSJ()を使用

#ifdef FGWAPT_INI_FILE	// "C200com.h"と競合しているため、"APTProfile.h"をincludeするために、undefする
	#undef FGWAPT_INI_FILE
#endif

extern const int	sizeof_PANEL_RUN_GLOBAL;

using namespace configdata;


/// [NSV800] 20080324 ConfigData.hostTableを共有メモリ上に移動

/// [NSV670] ﾎﾟｰﾄ使用可能検査
const char INI_SECTION_COM[] ={"Com"};
const char INI_ENTRY_SERIALINCLLUSIVE[] = {"SerialInclusive"};
const char CPROC_INI_PATH[] = {"/fr0/etc/System.ini"};

/**
定数定義
*/
const int HOST_SBSW = 1024;
const int FIXED_FINSADR = 3;
const FINSADR fixDstAddr[FIXED_FINSADR] = {
	{0,   0, 0},	/// PT_MEM
	{111, 1, 0},	/// SerialA
	{112, 1, 0}		/// SerialB
};



/**
外部変数定義
*/
//HOST*	ConfigData::runHostData = NULL;
void*	ConfigData::pprgGlobal = NULL;		//PPANEL_RUN_GLOBAL*をvoid*に変更
WORD*	ConfigData::sbArea = NULL;
WORD*	ConfigData::swArea = NULL;
int		ConfigData::timeOutCycle;
int		ConfigData::retryTimes;
int		ConfigData::monitorInterval;
int		ConfigData::autoRevert;
WORD*	ConfigData::sbUpdateFlag = NULL;
WORD*	ConfigData::swUpdateFlag = NULL;
short	ConfigData::sbUseFlag[SB_DATA_NUM];
short	ConfigData::swUseFlag[SW_DATA_NUM];
hostTableMem*	ConfigData::pHostTable = NULL;
int		ConfigData::memLnk = 0;
int		ConfigData::sbswCycle = 0;
int		ConfigData::pulseInterval = 0;
int		ConfigData::sysMenuNo = 0;
DWORD	ConfigData::generalBit = 0;
int		ConfigData::usualMonitorInterval = 100;
/// [NSV670] ﾎﾟｰﾄ使用可能検査
int		ConfigData::nSerialInclusive = 0;
int		ConfigData::nIsHLK = 0;
/// 2008.02.22 [NSV800] 播戸 CIPホスト有無フラグ
//bool	ConfigData::bCipAvailable = false;


#ifndef STR
#define STR(a) _STR(a)
#define _STR(a) #a
#endif
///<HostTable.ini読出し用
#ifdef NB_V1//暫定
const char HOSTTABLE_INI_PATH[] = {"/fr1/Hosttable.ini"}; ///<iniファイル配置場所
#else
const char HOSTTABLE_INI_PATH[] = {"/fr0/etc/Hosttable.ini"}; ///<iniファイル配置場所
#endif
const char INI_SECTION_HOSTS[] = {"Hosts"}; ///< 登録ホスト数取得用Section
const char INI_ENTRY_HOSTCNT[] = {"Hosts"}; ///< 登録ホスト数

//HostData用
const char INI_SECTION_HOST_HEAD[] = {"HOST"}; ///< ホストテーブル定義用Section
const int HOSTTABLE_ENTRY_KIND_NUM = 17;
//const int HOSTTABLE_ENTRY_KIND_NUM = 18; Ver6.8?で対応予定

//↓↓↓メンバ増やしたときは配列の添字の定数も増やすこと↓↓↓
const char *HOSTTABLE_INI_ENTRY[HOSTTABLE_ENTRY_KIND_NUM] = {
	"HostName",         ///< ホスト名取得用
	"HostNumber",       ///< ホストID取得用
	"TimeOut",          ///< タイムアウト検出時間
	"RetryCnt",         ///< リトライ回数
	"AutoRevert",       ///< 自動復帰有り/なし
	"MessageInterval",  ///< 通信間隔
	"HostType",         ///< ホストタイプ
	"ExclusiveControl", ///< プロトコル種別(シリアル経由か否か)
	"NetAddr",          ///< ネットワークアドレス
	"NodeAddr",         ///< ノードアドレス
	"UnitAddr",         ///< ユニットアドレス
	"0101Max",          ///< 0101コマンド最大要素数
	"0102Max",          ///< 0102コマンド最大要素数
	"0104Max",          ///< 0104コマンド最大要素数
	"2301Max",          ///< 2301コマンド最大要素数
	"0111Max",          ///< 0111コマンド最大要素数
	"Protocol",         ///< プロトコル番号
//	"Endian"			///< PLCのエンディアン種別 Ver6.8?で対応予定
};
//↑↑↑メンバ増やしたときは配列の添字の定数も増やすこと↑↑↑

//[2008/02/01][NSV800][CJ2/EIP対応][植田]
const char CIP_MessageType[] = "CIPMessageType";				///<CIP通信の通信方式 UCMM/Forward/Large Forward
const char CIP_MessageMax[] = "CIP_Max";						//<CIP通信のメッセージ長[Byte]
const char CIP_commuicationPathName[] = "CommunicationPass";	///<CIPの通信パス>
const char CIP_IPAddress[] = "IpAddress";						///<IPアドレス>
const char CIP_CommSettingType[] = "CipCommSettingType";		///通信設定のタイプ

/*[NSV820] 2008.12.23 ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応*/
const char DevDataTranceKeyMax[] = "TransMax";				///<ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送での1ｻｲｸﾙ当りの転送要素数
const char DevDataTranceDefMax[] = "32";					///<ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送での1ｻｲｸﾙ当りの転送要素数ﾃﾞﾌｫﾙﾄ
const char DevDataTranceKeyCycle[] = "TransCycle";			///<ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送での転送実行ｻｲｸﾙ(本変数回数に1回転送する)
const char DevDataTranceDefCycle[] = "1";					///<ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送での転送実行ｻｲｸﾙﾃﾞﾌｫﾙﾄ

/*[NSV821C] 2009.07.31 Modbusビット読出し対応 kajikawa*/
const char FINS0101KeyBitMax[] = "0101BitMax";				///<0101コマンドビット読出し最大要素数
const char FINS0101DefBitMax[] = "320";						///<0101コマンドビット読出し最大要素数ﾃﾞﾌｫﾙﾄ

static inline bool flag_check_NSJ(){
	#ifdef _CHK_NSJ
		return	getNSJ();
	#else
		return	true;
	#endif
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


///PTメモリのホスト情報の設定
static void setPtMemHostTable(hostRegInfo &_host, int cycle, int timeout, int retry, int autoRevert)
{
	CIP_DEBUG_PRINT("set HostTable for PTMEM from the preset data\n" );
	//PTメモリのデータをセットする
	//ホスト名
	memcpy(_host.name, "PTMEM", MAX_HOST_NAME);
	//ホスト番号
	_host.hostId = 0;
	//アドレス
	_host.netAddr = 0x0;
	_host.nodeAddr = 0x0;
	_host.unitAddr = 0x0;
	_host.protocolType = 0;
	_host.max_0101 = 997;
	_host.max_0102 = 100;
	_host.max_0104 = 997;
	_host.max_2301 = 63;
	_host.max_0111 = 0;
	_host.comCycle = cycle;
	_host.comSleepTime = DEFAULT_COM_SLEEPTIME;
	_host.timeOut = timeout;
	_host.retryTime = retry;
	_host.autoRevMode = autoRevert;
	_host.protocol = 0;
}

///メモリリンクのホスト情報の設定
static bool getMemLnkHostTable(hostRegInfo *_host, int cycle, int timeout, int retry, int autoRevert)
{
	CIP_DEBUG_PRINT("set HostTable as MEMLINK host\n" );
	if (NULL == _host) return false;
	if (1 != _host->hostId && 2 != _host->hostId) return false;

	//ホスト名
	memcpy(_host->name, "MEMLINK", MAX_HOST_NAME);

	//アドレス
	_host->netAddr = (1 == _host->hostId) ? 111: 112;
	_host->nodeAddr = 0x1;
	_host->unitAddr = 0x0;
	_host->protocolType = 1;
	_host->max_0101 = 127;
	_host->max_0102 = 127;
	_host->max_0104 = 127;
	_host->max_2301 = 63;
	_host->max_0111 = 127;
	_host->comCycle = cycle;
	_host->comSleepTime = DEFAULT_COM_SLEEPTIME;
	_host->timeOut = timeout;
	_host->retryTime = retry;
	_host->autoRevMode = autoRevert;
	_host->protocol = MEMLINK;
	return true;
}

/**
* Hosttable.iniからホスト設定個数を取得
*/
static int getHostTableSize()
{
	char data[10] = {0};
	if( 0 >= APTProfile_getString(INI_SECTION_HOSTS, INI_ENTRY_HOSTCNT, NULL, data, 10, HOSTTABLE_INI_PATH)){
		return 0;
	}
	int count = atoi(data);
	return	count;
}


/**
* Hosttable.iniからホスト情報を取得
* @todo 1. 2006.01.24 [NSJ654] 温調接続でﾘﾄﾗｲ3回以下の場合3回にする
* @todo 2. 2008.02.01 [CJ2/EIP対応]
* @todo 3. 2008.12.23 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応
*/
static bool readHostTable(hostTableMem* pHostTable)
{
	CIP_DEBUG_PRINT("readHostTable#pHostTable=%X\n", pHostTable);
	if (NULL == pHostTable){
		return false;
	}

	pHostTable->hostCount = 0;
	pHostTable->bCipAvailable = false;

	/// [HostTable.ini]ファイルの存在確認
	if( access((char*)HOSTTABLE_INI_PATH, 0 ) == -1 ){
		CIP_DEBUG_PRINT("readHostTable#HostTable.ini does not exist!\n");
		return false;
	}

	/// [HostTable.ini]の[HOST#]セクションの読出キー情報
	char *buf = (char *)calloc(HOSTTABLE_ENTRY_KIND_NUM, 20);
	if (NULL == buf) {
		CIP_DEBUG_PRINT("readHostTable#calloc error!\n");
		return false;
	}

	/// ホスト設定の登録個数を取得
	int				cnt = getHostTableSize();
	hostRegInfo*	inf = pHostTable->hostTable;

	CIP_DEBUG_PRINT("readHostTable#hostCount=%d, inf=%X\n", cnt, inf);
	memset(buf, 0, 20 * HOSTTABLE_ENTRY_KIND_NUM);
	for (int i = 0; i < cnt; i++){
		char sectionName[20] = {0};
		sprintf(sectionName, "%s%d", INI_SECTION_HOST_HEAD, i+1);
		CIP_DEBUG_PRINT("readHostTable#section[%s]\n", sectionName );
		for (int j = 0; j < HOSTTABLE_ENTRY_KIND_NUM; j++){
			if( 0 >= APTProfile_getString(sectionName, HOSTTABLE_INI_ENTRY[j], NULL, &buf[20*j], 20, HOSTTABLE_INI_PATH)){
				CIP_DEBUG_PRINT("readHostTable#APTProfile_getString error!\n");
				free(buf);
				return false;
			}
		}
		int _protocol = atoi(&buf[320]);
		inf[i].protocol = _protocol;
		if (0 > _protocol){
			CIP_DEBUG_PRINT("readHostTable#this host is not set\n");
			continue;  ///< プロトコル番号0未満は未使用
		}

		strncpy(inf[i].name, &buf[0], 16);
		inf[i].hostId = atoi(&buf[20]);
		inf[i].timeOut = atoi(&buf[40]);
		inf[i].retryTime = atoi(&buf[60]);
		inf[i].autoRevMode = atoi(&buf[80]);
		inf[i].comCycle = atoi(&buf[100]);
		inf[i].hostType = atoi(&buf[120]);
		inf[i].protocolType = atoi(&buf[140]);
		inf[i].netAddr = atoi(&buf[160]);
		inf[i].nodeAddr = atoi(&buf[180]);
		inf[i].unitAddr = atoi(&buf[200]);
		inf[i].max_0101 = atoi(&buf[220]);
		inf[i].max_0102 = atoi(&buf[240]);
		inf[i].max_0104 = atoi(&buf[260]);
		inf[i].max_2301 = atoi(&buf[280]);
		inf[i].max_0111 = atoi(&buf[300]);
		inf[i].frameSize = 0;   ///<後の処理でデコードテーブルから取得

		if( inf[i].comCycle > DEFAULT_COM_SLEEPTIME || 0 >= inf[i].comCycle ){
			inf[i].comSleepTime = DEFAULT_COM_SLEEPTIME;
		}else{
			inf[i].comSleepTime = inf[i].comCycle;
		}

		/// todo 1. [NSJ654] 温調の場合でﾘﾄﾗｲ回数が3回以下の場合, ﾘﾄﾗｲ回数3回にする
		/// todo 2. [NS700] ＮＳＪのときのみ実施する
		if( flag_check_NSJ() ){
			if( (inf[i].hostType == E5ZN || inf[i].hostType == E5A_E_C_GN || inf[i].hostType == E5A_ER) && 
				(inf[i].retryTime < THERMO_DEF_RETRY_TIMES) ) {
				inf[i].retryTime = THERMO_DEF_RETRY_TIMES;
			}
		}

		// 2008.02.22 [NSV800] 播戸 PLC機種に関係なくEIPホストなら取得
		//todo 2.
		if ( inf[i].protocol == configdata::EIP ){
			CIP_DEBUG_PRINT("readHostTable#EIP host\n");
			///CIPコマンド用のMAXフレームサイズを取得する
			/// 2008.02.21 [NSV800] 播戸 : ルートパスの最大長255なので20→256
			char temp[256];
			memset( temp, 0x0, sizeof(temp) );
			APTProfile_getString(sectionName, CIP_MessageMax, NULL, temp, sizeof(temp), HOSTTABLE_INI_PATH);
			inf[i].max_cip =atoi(temp);
			if( inf[i].max_cip <= 0 ){ inf[i].max_cip = CIP_UCMM_MAXSIZE;}

			memset( temp, 0x0, sizeof(temp) );
			APTProfile_getString(sectionName, CIP_MessageType, NULL, temp, sizeof(temp), HOSTTABLE_INI_PATH);
			inf[i].cip_messageType = atoi(temp);
			if( inf[i].cip_messageType != CIPExplicitType_UCMM && inf[i].cip_messageType != CIPExplicitType_CLASS3 ){
				inf[i].cip_messageType = CIPExplicitType_UCMM;
			}

			if( inf[i].cip_messageType == CIPExplicitType_CLASS3 ){
				if( inf[i].max_cip > CIP_LARGEFORWORD_MAXSIZE ){ inf[i].max_cip = CIP_LARGEFORWORD_MAXSIZE; }
			}else{
				if( inf[i].max_cip > CIP_UCMM_MAXSIZE ){ inf[i].max_cip = CIP_UCMM_MAXSIZE;}
			}

			//CIPホストのIPアドレス
			APTProfile_getString(sectionName, CIP_IPAddress, NULL, inf[i].ipAddress, sizeof(inf[i].ipAddress), HOSTTABLE_INI_PATH );

			//通信設定のルートパスの設定方式(IPアドレスからの自動生成 or 任意設定)を取得する
			memset( temp, 0x0, sizeof(temp) );
			APTProfile_getString(sectionName, CIP_CommSettingType, NULL, temp, sizeof(temp), HOSTTABLE_INI_PATH );
			inf[i].cip_commSettingType =atoi(temp);
			if( inf[i].cip_commSettingType != COMMSETTINGTYPE_ROUTEPATH  ){ inf[i].cip_commSettingType = COMMSETTINGTYPE_IPADDRESS;}

			//ルートパス:自動生成 or ユーザ定義値取得
			if( inf[i].cip_commSettingType == COMMSETTINGTYPE_IPADDRESS ){
				//IPアドレスからルートパスを自動生成
				sprintf( inf[i].cip_Path, "tcp:2\\%s\\backplane\\0",  inf[i].ipAddress );
			}else{
				//Iniファイルからルートパスを取得
				APTProfile_getString(sectionName, CIP_commuicationPathName, NULL, inf[i].cip_Path, sizeof(inf[i].cip_Path), HOSTTABLE_INI_PATH);
			}

			//EIPホストが存在するので、EIPホスト有無フラグをtrueにする
			pHostTable->bCipAvailable = true;
		}
		/*todo 3. [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定取得*/
		{
			char	szTmp[256] = {0};
			/*最大転送要素数取得*/
			memset(szTmp, 0x0, sizeof(szTmp));
			APTProfile_getString(sectionName, DevDataTranceKeyMax, NULL, szTmp, sizeof(szTmp), HOSTTABLE_INI_PATH);
			if (0 >= strlen(szTmp)) {
				strcpy(szTmp, DevDataTranceDefMax);
			}
			inf[i].intTranceMax =atoi(szTmp);
			/*転送ｻｲｸﾙ取得*/
			memset(szTmp, 0x0, sizeof(szTmp));
			APTProfile_getString(sectionName, DevDataTranceKeyCycle, NULL, szTmp, sizeof(szTmp), HOSTTABLE_INI_PATH);
			if (0 >= strlen(szTmp)) {
				strcpy(szTmp, DevDataTranceDefCycle);
			}
			inf[i].intTranceCycle =atoi(szTmp);
		}
		// 2009.07.31 [NSV821C] Modbusホストなら取得 kajikawa
		//todo 4.
		if ( inf[i].hostType == MODBUS_MODICON || inf[i].hostType == MODBUS_IEC ){
			char	szTmp[256];
			/*ビット読出し最大要素数取得*/
			memset(szTmp, 0x0, sizeof(szTmp));
			APTProfile_getString(sectionName, FINS0101KeyBitMax, NULL, szTmp, sizeof(szTmp), HOSTTABLE_INI_PATH);
			if (0 >= strlen(szTmp)) {
				strcpy(szTmp, FINS0101DefBitMax);
			}
			inf[i].bitmax_0101 =atoi(szTmp);
		}

	}
	//free(buf); //[NSV3 Porting]: Correct Later
	pHostTable->hostCount = cnt;

	/// [NSV670] ﾎﾟｰﾄ使用可能検査
	ConfigData cfg;
	cfg.setIsHLK(1);
	if(inf[1].protocol != -1){
		if(inf[1].protocol == configdata::HLK){
			cfg.setIsHLK(1);
		}
	}
	if(inf[2].protocol != -1){
		if(inf[2].protocol == configdata::HLK){
			cfg.setIsHLK(1);
		}
	}

	int nWork;
	char data[20];
	if( 0 >= APTProfile_getString(INI_SECTION_COM, INI_ENTRY_SERIALINCLLUSIVE, NULL, data, sizeof(data), CPROC_INI_PATH)){
		cfg.setSerialInclusive(0);
	}else{
		nWork = atoi(data);
		if(nWork == 1){
			cfg.setSerialInclusive(1);
		}else{
			cfg.setSerialInclusive(0);
		}
	}

	return true;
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



/** 
	@brief コンストラクタ
*/
ConfigData::ConfigData()
{
	if (NULL == pprgGlobal){
		// RUN広域データ構造体：データサイズ=sizeof_PANEL_RUN_GLOBAL
		pprgGlobal = static_cast<void *>(getDataModPtr(GLOBAL_DATA));
	}
	if (NULL == sbUpdateFlag){
		// $SBアップデートフラグ：データサイズ=SB_DATA_NUM * sizeof(WORD)
		sbUpdateFlag = static_cast<WORD *>(getDataModPtr(SB_UPFLAG_NAME));
	}
	if (NULL == swUpdateFlag){
		// $SWアップデートフラグ：データサイズ=SW_DATA_NUM * sizeof(WORD)
		swUpdateFlag = static_cast<WORD *>(getDataModPtr(SW_UPFLAG_NAME));
	}
	if (NULL == sbArea){
		// $SB実データ格納領域：データサイズ=(INTA_SB_DATA_NUM + SB_DATA_NUM) * sizeof(WORD)
		sbArea = static_cast<WORD *>(getDataModPtr(SB_DATA_NAME));
	}
	if (NULL == swArea){
		// $SW実データ格納領域：データサイズ=SW_DATA_BUF_SIZE * sizeof(WORD)
		swArea = static_cast<WORD *>(getDataModPtr(SW_DATA_NAME));
	}
	if (NULL == pHostTable){
		// HostTable.ini 上に設定されているホスト個数を読み出す
		int		hostCnt = getHostTableSize();
		CIP_DEBUG_PRINT("ConfigData::ConfigData#Hosts in HostTable.ini=%d\n", hostCnt );
		if ( hostCnt <= 0 ){
			// 設定値が異常な場合(画面データ未格納 または V6以前でHostTable.iniが存在しない場合)
			// OMRON.HST 上に設定されているホスト個数を読み出す
			hostCnt = GetHostNoFromOmronHst();
			CIP_DEBUG_PRINT("ConfigData::ConfigData#Hosts in Omron.hst=%d\n", hostCnt );
			// 設定値が異常な場合は適当な数にしておく(Omron.hstが存在しないか異常な場合)
			if ( (hostCnt <= 0) || (256 < hostCnt) ){
				hostCnt = 8;
			}

			// [NSV800] CB/138関連
			// 通信設定のPT側変更で、シリアルA/B,NSJ_CPUの３ホスト分の追加がありえるため、ホスト数を+3しておく
			hostCnt += 3;

			// [0]にPTMEM、[1]以降にOmron.hstに登録されたデータを格納するので、ホスト数を+1しておく
			hostCnt++;
		}else if ( hostCnt < 5 ){
			// [NSV800] CB/160	？
			hostCnt = 5;
		}

		// [NSV800] FB/11 修正ミス(構造体変更に伴い最後のホストで4バイト不足していた)
		size_t	dataSize = sizeof(hostTableMem) - sizeof(hostRegInfo);
		dataSize += (sizeof(hostRegInfo) * hostCnt);
		CIP_DEBUG_PRINT("ConfigData::ConfigData#adaptedHostCnt=%d, HostTableMem Size=%d\n", hostCnt, dataSize );

		// ホスト情報：データサイズ( <[HostTable.ini]のホスト定義個数> * sizeof(hostRegInfo) )
		pHostTable = static_cast<hostTableMem*>(getNewDataModPtr(HOSTTABLE_AREA, dataSize ));
		if ( NULL != pHostTable ){
			// データモジュールデータ部をゼロクリア
			memset( pHostTable, 0, dataSize );
			// データモジュール上に確保したホスト登録上限を保存
			pHostTable->hostCountMemMod = hostCnt;
			CIP_DEBUG_PRINT("ConfigData::ConfigData#allocate %d hosts entry on data module\n", hostCnt );

			/// ホスト情報を作成
			CIP_DEBUG_PRINT("ConfigData::ConfigData#try making HostTable\n" );
			makeHostTable();
			CIP_DEBUG_PRINT("ConfigData::ConfigData#readHostCnt=%d\n", pHostTable->hostCount );
		}
	}
}

/**
	@brief データモジュールのアンリンク
*/
void ConfigData::unlinkDataMod()
{
	u_int32 tylang = 0;
	_os_unload(HOST_AREA, tylang);
	_os_unload(HOSTTABLE_AREA, tylang);
	_os_unload(SB_UPFLAG_NAME, tylang);
	_os_unload(SW_UPFLAG_NAME, tylang);
	_os_unload(GLOBAL_DATA, tylang);
	_os_unload(SB_DATA_NAME, tylang);
	_os_unload(SW_DATA_NAME, tylang);
}

/*
	@brief ホストテーブルを解放する
	@param なし
*/
void	ConfigData::clearHostTable(){
	if ( NULL != pHostTable ){
		pHostTable->hostCount = 0;
		pHostTable->bCipAvailable = false;
	}
}

void	ConfigData::clear(){
}

/**
	@brief [HostTable.ini]ファイルからホストテーブルを作成する\n
	@brief 再作成する場合は、一旦 clearHostTable() で消去してから行うこと。
*/
bool ConfigData::makeHostTable()
{
	if ( NULL == pHostTable ){
		return false;
	}

	//テーブルがすでに作成済みの場合
	if( pHostTable->hostCount != 0){
		return true;
	}

	// ファイル[HostTable.ini]から読出
	if( false == readHostTable(pHostTable) ){
		CIP_DEBUG_PRINT("failed to read HostTable.ini, so make only PTMEM hostTable\n" );
		// 読出失敗した場合、PTメモリアクセス用のホスト情報だけ生成
		setPtMemHostTable(pHostTable->hostTable[0], 20, 1, 5, 0);
		pHostTable->hostCount = 1;
		return false;
	}
	return true;
}



#if 0	///呼び出し元が存在しない
extern "C" short getPLCno(BYTE net, BYTE node){
	ConfigData data;
	return data.getTargetNo(net, node);
};
#endif




/////////////////////////////////////////////////////////////////////////////
//
//	V6以前の画面データは[HostTable.ini]がないため、
//	[OMRON.hst]を元にRUNからデータでホストテーブルを作成する
//
/////////////////////////////////////////////////////////////////////////////

///@todo メモリリンクのユニット番号？　使用箇所なし
// const BYTE SERIALA_MEMRYLINK_UNIT_NO = 0x2B;
// const BYTE SERIALB_MEMRYLINK_UNIT_NO = 0x30;

/**
 @brief iniファイル(FgwApt.ini)を読み込み上位リンクの設定ある/なしを情報を取得する
	
*/
static bool checkHlkSetUp(int hostID)
{
	///<FgwApt.ini読出用
	const char  FGWAPT_INI_PATH[] = {"/fr0/etc/FgwAPT.ini"}; ///<iniファイル配置場所
	const char INI_SECTION_SERVICE[] = {"Services"}; ///< 上位リンク設定判別箇所
	const char SERIALA_HLK[] = {",HLK0"}; ///< SerialAに上位リンク設定がある場合の設定
	const char SERIALB_HLK[] = {",HLK1"}; ///< SerialBに上位リンク設定がある場合の設定

	int hlkSetUp;
	char data[64] = {0};

	if( 0 >= APTProfile_getString(INI_SECTION_SERVICE, INI_SECTION_SERVICE, NULL, data, sizeof(data), FGWAPT_INI_PATH)){
		return false;
	}
	if( NULL != strstr(data, SERIALA_HLK))
	{
		hlkSetUp |= 0x0001;
	}
	if( NULL != strstr(data, SERIALB_HLK) )
	{
		hlkSetUp |= 0x0002;
	}
	return (hlkSetUp & hostID > 0) ? true : false;
}

/**
	@brief 旧データのHostTypeを新データのHostTypeに変換
	@parm 旧データのホストタイプ
	PTは無い
*/
static int getV6_HostType(int _hostType, short id, int &protocol)
{
	//0：シリアル/1:(予約)/2:Ether_CV1/3:Ether_CS1/4:MelseqA/5:MelseqQ
	//50:E5ZN/51:E5□R/52:E5□N
	
	CIP_DEBUG_PRINT("ConfigData::getV6_HostType#hostType=%d, hostId=%d\n", _hostType, id);
	if (id == 1 || id == 2) {
		if (_hostType < 4) _hostType = 0;
	}
	
	switch(_hostType)
	{
	case 0:
		//NTLK_1_N かNTLK_1_1かの区別は出来ない
		protocol = (checkHlkSetUp(id)) ? configdata::HLK : configdata::NTLK_1_N;
		return configdata::SERIAL_OLD_HOSTTYPE;
	case 1:
		/* 未使用 */
		break;
	case 2:
		protocol = configdata::FINS_ETHER_CLK;
		return configdata::SYSMAC_CV;
	case 3:
		protocol = configdata::FINS_ETHER_CLK;
		return configdata::SYSMAC_CS1;
	case 4:
		protocol = configdata::MITSUBISHI;
		return configdata::MELSEC_A;
	case 5:
		protocol = configdata::MITSUBISHI;
		return configdata::MELSEC_Q;
	case 50:
		protocol = configdata::THERMO;
		return configdata::E5ZN;
	case 51:
		protocol = configdata::THERMO;
		return configdata::E5A_ER;
	case 52:
		protocol = configdata::THERMO;
		return configdata::E5A_E_C_GN;
	default:
		break;
	}
	protocol = -1;
	return -1;
}

/**
	@brief	Runからのデータでホストテーブルを作成する(V600以前の旧画面データ用)
	@brief	****
	@brief	V600以前の画面データでは、ホスト設定情報は、ファイル[OMRON.hst]に格納されている。
	@brief	システムプログラムにファイル[HostTable.ini]が存在するため、常にファイル[HostTable.ini]が
	@brief	存在するが、このファイルは、V600以前のホスト設定情報とは整合されていないデフォルト値でしかない。
	@brief	そこで、Run側でSETCONFIGコマンドによりCPROCにホスト情報の生成を依頼する。
	@brief	この時に、ファイル[OMRON.hst]からホスト設定情報を変換し、パラメータとして付与している。
	@brief	これにより、正しいホスト情報を作成する。
	@brief	それまでの時点で、PTMEMアクセス用の仮のホスト情報が設定されているので、注意すること。
	@brief	****
* 	@todo 1. 2006.01.19 [NSJ654] 温調の場合でﾘﾄﾗｲ回数が3回以下の場合, ﾘﾄﾗｲ回数3回にする
* 	@todo 2. 2008.05.08 [NSV800] CB/138 : V6以前の画面データでホスト情報生成に失敗していたのを修正
*/
bool ConfigData::makeHostTableV5(int _count, const HOST* runHostTable)
{
	if ( NULL == pHostTable ){
		return false;
	}

	/// 指定されたホスト数にはPTメモリ用の１ホストが含まれていないので、PTメモリ用の１ホスト分を追加する
	/// 指定されたホスト数が異常値の場合はPTメモリのホストだけを作成
	int nHostCount = (_count < 0) ? 1 : (_count + 1);
	CIP_DEBUG_PRINT("ConfigData::makeHostTable#nHostCount=%d\n", nHostCount );

	pHostTable->hostCount = nHostCount;

	hostRegInfo* hostTable = pHostTable->hostTable;
	/// ホスト情報の配列部分全体をゼロクリアする
	memset((void*)hostTable, 0, sizeof(hostRegInfo) * nHostCount);

	/// PTメモリのホスト情報は常に作成する
	setPtMemHostTable(hostTable[0], monitorInterval, timeOutCycle, retryTimes, autoRevert);

	/// メモリモジュールに確保されているよりも指定されたホストが多い場合は、格納できないのでエラー
	if ( pHostTable->hostCountMemMod < nHostCount ){
		CIP_DEBUG_PRINT("ConfigData::makeHostTable#over HostCnt:%d>%d\n", nHostCount, pHostTable->hostCountMemMod );
		return false;
	}

	if (runHostTable == NULL){
		/// ここに来ることはない(NSV800時点)
		CIP_DEBUG_PRINT("ConfigData::makeHostTable#parm runHostTable==NULL\n");
		return true;
	}

	/// hostTable[0]にPTメモリ用ホストが格納済みなので、hostTable[1]以降にOmron.hstのホストデータを格納する
	for( int runi= 0, dataNum = 1; dataNum < nHostCount; runi++ , dataNum++)
	{
		//ホスト名
		memcpy(hostTable[dataNum].name, runHostTable[runi].szHostName, MAX_HOST_NAME);
		//ホスト番号
		hostTable[dataNum].hostId = runHostTable[runi].wHostID;
		//アドレス
		hostTable[dataNum].netAddr = runHostTable[runi].wNetwork;
		hostTable[dataNum].nodeAddr = runHostTable[runi].wNode;
		hostTable[dataNum].unitAddr = 0; //0固定？

		///旧画面データ構造では、hostId:1/SerialA  hostId:2/SrialB
		short hostID = hostTable[dataNum].hostId;
		hostTable[dataNum].protocolType = (1 == hostID || 2 == hostID) ? 1 : 0;

		//旧画面データでは共通情報
		//タイムアウト
		hostTable[dataNum].timeOut = timeOutCycle;
		//リトライ回数
		hostTable[dataNum].retryTime = retryTimes;
		//自動復帰
		hostTable[dataNum].autoRevMode = autoRevert;
		//通信間隔
		hostTable[dataNum].comCycle  = monitorInterval;
		hostTable[dataNum].comSleepTime  = DEFAULT_COM_SLEEPTIME;

		//ホストタイプ
		//旧画面データ(V6以前)のHostTypeを、V6以降のHostTypeとprotocolに変換する
		int protocol;
		int hosttype = getV6_HostType(runHostTable[runi].wTarget, hostID, protocol);
		hostTable[dataNum].hostType = hosttype;

		/// todo 1. [NSJ654]温調の場合でﾘﾄﾗｲ回数が3回以下の場合, ﾘﾄﾗｲ回数3回にする
		/// todo 2. [NS700] ＮＳＪのときのみ実施する
		CIP_DEBUG_PRINT("[%d]makeHostTable[%d].retryTime=%d\n",__LINE__,dataNum,hostTable[runi].retryTime);
		#ifdef _CHK_NSJ
		if( getNSJ() ){
		#endif
			if( (hosttype == E5ZN || hosttype == E5A_E_C_GN || hosttype == E5A_ER) && 
				(hostTable[dataNum].retryTime<THERMO_DEF_RETRY_TIMES) ) {
				hostTable[dataNum].retryTime = THERMO_DEF_RETRY_TIMES;
			}
			CIP_DEBUG_PRINT("[%d]THRMO hostTable[%d].retryTime=%d\n",__LINE__,dataNum,hostTable[runi].retryTime);
		#ifdef _CHK_NSJ
		}else {
			CIP_DEBUG_PRINT("[%d]PLC hostTable[%d].retryTime=%d\n",__LINE__,dataNum,hostTable[runi].retryTime);
		}
		#endif

		if (SERIAL_OLD_HOSTTYPE != hosttype 
			&& hostTable[dataNum].protocolType == 1)
		{
			//温調、三菱ユニットのコマンド長
			hostTable[dataNum].max_0101 = 96;
			hostTable[dataNum].max_0111 = 126;
			hostTable[dataNum].max_2301 = 32;
		} else {
			//オムロンPLCのコマンド長
			hostTable[dataNum].max_0101 = getFrameSize(hostTable[dataNum].protocolType);
			hostTable[dataNum].max_0111 = getFrameSize(hostTable[dataNum].protocolType);
			hostTable[dataNum].max_2301 = 63; ///@todo 63固定？
		}
		hostTable[dataNum].max_0102 = getFrameSize(hostTable[dataNum].protocolType);
		hostTable[dataNum].max_0104 = getFrameSize(hostTable[dataNum].protocolType);

		//プロトコル番号
		hostTable[dataNum].protocol = protocol;
		CIP_DEBUG_PRINT("hostID=%d, hostType=%d, porotocol=%d\n", hostID, hosttype, protocol);
	}
	return true;
}





/** 
	@brief FINSアドレスの取得
	@param _host [in] ホスト番号
	@param _addr [out] FINSアドレス
	@return 0:正常 / その他:異常
*/
#define ETHERNET_ADDR_HARDCODE 0
int ConfigData::getFinsAddress(short _host, void* _dstAddr) const
{
	if ( _dstAddr == NULL ) return -2;
	FINSADR*	pDstAddr = (FINSADR*)_dstAddr;
	if (_host < 0 || _host >= nsconst::MAX_HOST_NUM) return -2;
	
	int ret = -1;
	if (_host < FIXED_FINSADR){
		memcpy( _dstAddr, &fixDstAddr[_host], sizeof(FINSADR));
		ret = 0;
	} else {
		if ( NULL != pHostTable ){
			hostRegInfo*	inf    =  pHostTable->hostTable;
			int				runCnt = pHostTable->hostCount;
			for (int runi = 0; runi < runCnt; runi++){
				if (inf[runi].hostId == _host){
					pDstAddr->byNetAddr  = inf[runi].netAddr;
					if( inf[runi].hostType == YOKOGAWA_FA_M3 ){	// 2008.5.21
						pDstAddr->byNodeAddr = inf[runi].nodeAddr;
						pDstAddr->byUnitAddr = inf[runi].unitAddr;
					}else{
					pDstAddr->byNodeAddr = inf[runi].nodeAddr;
					pDstAddr->byUnitAddr = 0;
					}
					ret = 0;
					break;
				}
			}
		}
	}
	return ret;
}

/** 
	@brief コマンド1フレームの最大数を取得する
	@todo ファイルから取得するのか？ハードコードでいいのか？
	@param _host [in] ホスト番号
	@return 1フレームの最大数
*/
int ConfigData::getFrameSize(short _host) const
{
	if (_host == 1 || _host == 2) return 127;
	else return 100;
}

void ConfigData::setSbExtFlag(const short* _sb) {
	memcpy(sbUseFlag, _sb, SB_DATA_NUM * sizeof(short));
}
void ConfigData::setSwExtFlag(const short* _sw) {
	memcpy(swUseFlag, _sw, SW_DATA_NUM * sizeof(short));
}

/* ------------------------------------------------------------------------------- */
/* 汎用設定フラグ内訳 */
/*  BIT0  : (予定)ポートA 上位リンク接続 */
/*  BIT1  : (予定)ポートB 上位リンク接続 */
/*  BIT2  : (予定)ポートA メモリリンク接続 */
/*  BIT3  : (予定)ポートB メモリリンク接続 */
/*  BIT3  : 予約 */
/*  BIT4  : 予約 */
/*  BIT5  : 予約 */
/*  BIT6  : 予約 */
/*  BIT7  : 予約 */
/*  BIT8  : 予約 */
/*  BIT9  : 予約 */
/*  BIT10 : 予約 */
/*  BIT11 : 予約 */
/*  BIT12 : 予約 */
/*  BIT13 : 予約 */
/*  BIT14 : 予約 */
/*  BIT15 : 予約 */
/*  BIT16 : ポートA 三菱ユニット・FX-2PIF有効 */
/*  BIT17 : ポートB 三菱ユニット・FX-2PIF有効 */
/*  BIT18 : 予約 */
/*  BIT19 : 予約 */
/*  BIT20 : 予約 */
/*  BIT21 : 予約 */
/*  BIT22 : 予約 */
/*  BIT23 : 予約 */
/*  BIT24 : 予約 */
/*  BIT25 : 予約 */
/*  BIT26 : 予約 */
/*  BIT27 : 予約 */
/*  BIT28 : 予約 */
/*  BIT29 : 予約 */
/*  BIT30 : 予約 */
/*  BIT31 : 予約 */
/* ------------------------------------------------------------------------------- */

const char FGWHLK_INI_PATH[] = {"/fr0/etc/FgwHlk.Ini"}; ///<iniファイル配置場所
const char INI_SECTION_MPRO0[] = {"MPRO0"}; ///< 三菱ユニット・ポートA
const char INI_SECTION_MPRO1[] = {"MPRO1"}; ///< 三菱ユニット・ポートB
const char INI_ENTRY_FX2PIF[] = {"FX-2PIF"}; ///< 三菱ユニット・FX-2PIF有効/無効
const char INI_RES_DEFAULT[] = {"Disable"}; ///< 三菱ユニット・FX-2PIF有効/無効デフォルト値

enum {
	SYSWAY_PORT_A,
	SYSWAY_PORT_B,
	MEMLNK_PORT_A,
	MEMLNK_PORT_B,
	FX2PIF_PORT_A = 16,
	FX2PIF_PORT_B
};

inline DWORD BIT(DWORD parm)
{
	return 1 << parm;
}

/**
	@brief 汎用フラグ作成
 	@param なし
 	@return true/false
*/
bool ConfigData::makeGeneralBit()
{
	char fx2pif0[11] = {0};
	char fx2pif1[11] = {0};
	if (0 >= APTProfile_getString(INI_SECTION_MPRO0, INI_ENTRY_FX2PIF, INI_RES_DEFAULT, fx2pif0, 10, FGWHLK_INI_PATH)){
		return false;
	}
	if (0 >= APTProfile_getString(INI_SECTION_MPRO1, INI_ENTRY_FX2PIF, INI_RES_DEFAULT, fx2pif1, 10, FGWHLK_INI_PATH)){
		return false;
	}
	if (fx2pif0[0] == 'E') generalBit |= BIT((DWORD)FX2PIF_PORT_A);
	if (fx2pif1[0] == 'E') generalBit |= BIT((DWORD)FX2PIF_PORT_B);

	return true;
}

bool ConfigData::getFx2pifFlag(short host) const
{
	if (host == 1) return generalBit & BIT((DWORD)FX2PIF_PORT_A);
	else if (host == 2) return generalBit & BIT((DWORD)FX2PIF_PORT_B);
	else return false;
}


/*
	@brief 常時ログモニタサイクルをセットする。
	@param _usualCycle モニタサイクル(秒)*10の値(Runから通知される)
*/

void ConfigData::setUsualInterval(int _usualCycle)
{
	if (_usualCycle >= 100) usualMonitorInterval = 1000;
}

/**
 @brief 現在使用設定のある、ホスト数を取得する
	
*/
short ConfigData::getUseHostCount()
{
	short useHostNum = 0;
	for(int i = 0; i < pHostTable->hostCount; i++)
	{
		if( -1 != pHostTable->hostTable[i].protocol){
			useHostNum++;
		}
	}
	return useHostNum;
}

///	ConfigData::searchHostInfo()の引数指定用の検索条件関数：ホスト番号比較
static bool compareHostNo(hostRegInfo* info, hostRegInfo* base)
{
	if( info != NULL && base != NULL ){
		if( info->hostId == base->hostId ){
			return true;
		}
	}
	return false;
}
///	ConfigData::searchHostInfo()の引数指定用の検索条件関数：FINSアドレス比較
static bool compareAddress(hostRegInfo* info, hostRegInfo* base)
{
	if( info != NULL && base != NULL ){
		if( info->netAddr == base->netAddr && info->nodeAddr == base->nodeAddr &&
		info->unitAddr == base->unitAddr ){
			return true;;
		}
	}
	return false;
}
///	ConfigData::searchHostInfo()の引数指定用の検索条件関数：ホスト名比較
static bool compareHostName(hostRegInfo* info, hostRegInfo* base)
{
	if( info != NULL && base != NULL ){
		size_t srclen = strlen((const char *)base->name);
		size_t destlen = strlen((const char *)info->name);
		size_t len = (srclen > destlen ) ? srclen : destlen;
		if (0 == strncmp((const char *)base->name, (const char *)info->name, len)){
			return true;;
		}
	}
	return false;
}

///	指定された検索条件(上の３つの関数ポインタを指定)にしたがってホストテーブルを検索
bool ConfigData::searchHostInfo(hostRegInfo* info, bool (*func)(hostRegInfo* _info, hostRegInfo* _base))
{
	if( pHostTable == NULL ) return false;
	hostRegInfo	temp;
	for(int i = 0; i < pHostTable->hostCount; i++)
	{
		memcpy(&temp, &pHostTable->hostTable[i], sizeof(hostRegInfo));
		if(true == func(info, &pHostTable->hostTable[i])){
			memcpy(info, &pHostTable->hostTable[i], sizeof(hostRegInfo));
			return true;
		}
	}
	return false;
}

/**
 @brief ホスト名称からホストデータを取得する
 @param char* hostName [i/o]
        hostRegInfo &info [i/o]
 @return 
 URLデコード用
*/
bool ConfigData::getHostInfo(char* hostName, hostRegInfo &info)
{
	strcpy((char*)info.name, hostName);
	return searchHostInfo(&info, compareHostName);
}

/**
 @brief Finsアドレスからホストデータを取得する
 @param BYTE netAddr [i/o]
        BYTE nodeAddr [i/o]
		BYTE unitAddr  [i/o]
		hostRegInfo &info  [i/o]
 @return
 旧データSBSW情報取得用
*/
bool ConfigData::getHostInfo(BYTE netAddr, BYTE nodeAddr, BYTE unitAddr, hostRegInfo &info)
{
	info.netAddr = netAddr;
	info.nodeAddr = nodeAddr;
	info.unitAddr = unitAddr;
	return searchHostInfo(&info, compareAddress);
}

/**
 @brief コメント
 @param short hostNo [i/o]
		hostRegInfo &info  [i/o]
 @return 
 旧データモニタ用
*/
bool ConfigData::getHostInfo(short hostNo, hostRegInfo &info)
{
	bool ret;
	if (0 != memLnk && memLnk == hostNo){
		info.hostId = (short)memLnk;
		ret = getMemLnkHostTable(&info, monitorInterval, timeOutCycle, retryTimes, autoRevert);
	} else {
		info.hostId = hostNo;
		if( hostNo == nsconst::SB_HOST_ID || hostNo == nsconst::SW_HOST_ID ){
			ret = true;
		} else {
			ret = searchHostInfo(&info, compareHostNo);
		}
	}
	return ret;
}

/**
 @brief ホストのindexからホスト番号を取得する関数
 		hostIndex：HostTable.ini内の[HOSTX]のkeyのXにあたる値
 		hostNo：[HOSTX]内のHostNumberの値
 @param int	hostIndex [i]
 @return short hostNo
*/
int	ConfigData::getHostNumberByIndex(int hostIndex)
{
	return (int)((hostRegInfo*)(&pHostTable->hostTable[hostIndex])->hostId);
}

