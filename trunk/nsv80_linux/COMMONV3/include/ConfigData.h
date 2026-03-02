/** @file
	@brief デバイス初期設定値格納クラス・宣言部
	Runの構造体を参照する処理（Step2）
*/
/// [NSV800] 20080324 ConfigData.hostTableを共有メモリ上に移動
#ifndef ___CONFIG_DATA_H___
#define ___CONFIG_DATA_H___

/// [NSV800] 2008.02.18 播戸 includeファイル競合回避
#if !defined( MAX_HOST_NAME )
	#define MAX_HOST_NAME 		16
#endif

/// [NSV800] 2008.05.09 ﾃﾞｰﾀﾄﾚｰｽとの共有対応
#if !defined(_VlaMsg_h_)
/// 依存関係	型定義:	BYTE, WORD, DWORD
#ifdef _OS9000
#include "windef.h"
#endif
#endif	/*#if !defined(_VlaMsg_h_)*/

/// 依存関係	構造体:	HOST
#include "host.h"


/**
定数定義
*/
const int SB_DATA_NUM = 4;
const int SW_DATA_NUM = 41;		// [NSV700] 40->41:ｱﾗｰﾑｵﾌﾟｼｮﾝ追加
const int SE_DATA_NUM = 9;		///2006.09.16 ウインドウ制御エリア

///INTAのシステムメモリ領域の大きさ(チャネル単位)
#define INTA_SB_DATA_NUM 3
#define INTA_SW_DATA_NUM 37
#define SW_DATA_BUF_SIZE 128

///2006.01.24 NSJ温調接続時デフォルトリトライ回数定義
#define THERMO_DEF_RETRY_TIMES 	3

#define HOST_AREA			"HOST_INFO"
#define HOSTTABLE_AREA		"HOSTTABLE_INFO"
#define SB_UPFLAG_NAME		"SB_UPDATE_FLAG"
#define SW_UPFLAG_NAME		"SW_UPDATE_FLAG"
#define GLOBAL_DATA			"PANEL_RUN_GLOBAL"
#define SB_DATA_NAME		"SB_GLOBALS"
#define SW_DATA_NAME		"SW_GLOBALS"
#define RUN_CPROC_Q_NAME	"RUN_CPROC"

///2007.01.24 [NSV680] CIP対応 デフォルトネットワークパスサイズ
#define CIP_PATH_MAXSIZE	256
#define EIP_IPADDRESS_SIZE  25

#define COMMSETTINGTYPE_IPADDRESS 0	//IPアドレスを参照してルートパスを生成する。
#define COMMSETTINGTYPE_ROUTEPATH 1	//直接設定されてルートパスを利用する。
#define DEFAULT_COM_SLEEPTIME 10
///
///< ホスト登録情報構造体
///
typedef struct _hostRegInfo{
	char		name[MAX_HOST_NAME+1];		///< ホスト名称
	int			hostId;						///< ホスト番号
	int			timeOut;					///< タイムアウト監視時間
	int			retryTime;					///< リトライ回数
	bool		autoRevMode;				///< 自動復帰設定
	int			comCycle;					///< メッセージ通信間隔
	int			comSleepTime;
	int			hostType;					///< ホストタイプ(PLC機種)
	BYTE		netAddr;					///< ネットワークアドレス(FINS)
	BYTE		nodeAddr;					///< ノードアドレス(FINS)
	BYTE		unitAddr;					///< ユニットアドレス(FINS)
	int			protocolType;				///< プロトコル種別(シリアル経由か否か)
	int			protocol;					///< プロトコル番号
	int			frameSize;					///< フレームサイズ(読み出し/書き込みのどちらかをセット)
	int			max_0101;					///< 0101最大コマンド要素数
	int			max_0102;					///< 0102最大コマンド要素数
	int			max_0104;					///< 0104最大コマンド要素数
	int			max_2301;					///< 02301最大コマンド要素数
	int			max_0111;					///< 0111最大コマンド要素数
	//[2008/2/1][CJ2/EIP対応][植田]
	int			max_cip;					///< CIP通信の最大メッセージ長
	int			cip_messageType;			///< CIP通信のmessageType
	int			cip_commSettingType;		//通信経路情報の選択（0:IPアドレス,1:ルートパス)
	char		ipAddress[EIP_IPADDRESS_SIZE];	//IPアドレス
	char		cip_Path[CIP_PATH_MAXSIZE];	//CIPルートパス
	/*[NSV820] 2008.12.23 ÃÞÊÞ²½ÃÞ°À“]‘—‘Î‰ž*/
	int			intTranceMax;				///< ÃÞÊÞ²½ÃÞ°À“]‘—‚Å‚Ì1»²¸Ù“–‚è‚Ì“]‘——v‘f”
	int			intTranceCycle;				///< ÃÞÊÞ²½ÃÞ°À“]‘—‚Å‚Ì“]‘—ŽÀs»²¸Ù(–{•Ï”‰ñ”‚É1‰ñ“]‘—‚·‚é)
	bool		noRetryTime;				///< ØÄ×²—L–³ƒtƒ‰ƒO
	/*[NSV821C] 2009.07.31 Modbusƒrƒbƒg“Ç‚Ýo‚µ‘Î‰ž kajikawa*/
	int			bitmax_0101;				///< 0101Modbusƒrƒbƒg“Ço‚µÅ‘åƒRƒ}ƒ“ƒh—v‘f”
}hostRegInfo;

/// [NSV800] 2008.05.08 CB/138関連 : hostCountMemModを追加
/// [NSV800] 2008.02.27 播戸 EIPホスト有効フラグをホストテーブル共有メモリ上に移動
/// [NSV800] 2008.02.22 播戸 EIPホスト有効フラグ
typedef struct _hostTableMem {
	int				hostCount;				///< hostTable[]配列のデータとして有効な配列インデックス最大値+1
	int				hostCountMemMod;		///< データメモリ上に確保したhostTable[]配列の配列個数(プロセス間共有の都合上後で増やせない)
	bool			bCipAvailable;			///< EIPホスト有効フラグ
	hostRegInfo		hostTable[1];			///< ホスト情報の配列：メモリ上には可変長の実体配列が格納される
} hostTableMem;

/** @class
	@brief デバイス初期設定値格納クラス
*/
class ConfigData {
public:
	ConfigData();

	void	unlinkDataMod();
	void	init();

	int		getFinsAddress(short _host, void* _addr) const;
	int		getFrameSize(short _host) const;
//	short	getHostNo(BYTE netAddr, BYTE nodeAddr) const;
//	short	getTargetNo(BYTE netAddr, BYTE nodeAddr) const;
	short	getHostNum() const {return (NULL != pHostTable) ? pHostTable->hostCount : 0;}

	void	setTimoutCycle(int cycle) { timeOutCycle = cycle;}
	int		getTimoutCycle() const {return timeOutCycle;}
	void	setRetryTimes(int times) {retryTimes = times;}
	int		getRetryTimes() const {return retryTimes;}
	void	setMonitorInterval(int interval) {monitorInterval = interval;}
	int		getMonitorInterval() const {return monitorInterval;}
	void	setAutoRevert(int mode){autoRevert = mode;}
	int		getAutoRevert() const{return autoRevert;}
	void	setUsualInterval(int _usualCycle);
	int		getUsualInterval(){ return usualMonitorInterval; }

	static void	setPulseInterval(int _cycle) {pulseInterval = _cycle;}
	static int	getPulseInterval() {return pulseInterval;}
	static void	setSbSwCycle(int _cycle) {sbswCycle = _cycle;}
	static int	getSbSwCycle() {return sbswCycle;}
	static void	setSysMenuNo(int _no) {sysMenuNo = _no;}
	static int	getSysMenuNo() {return sysMenuNo;}

	void			setSbExtFlag(const short* _sb);
	void			setSwExtFlag(const short* _sw);
	const short*	getSbExtFlag() const {return sbUseFlag;}
	const short*	getSwExtFlag() const {return swUseFlag;}
	WORD*	getSbUpdateFlag() const {return sbUpdateFlag;}
	WORD*	getSwUpdateFlag() const {return swUpdateFlag;}
	WORD*	getSbArea() const {return sbArea;}
	WORD*	getSwArea() const {return swArea;}

	const hostRegInfo*	getHostTable() const {return pHostTable->hostTable;};
	void*	getPPANEL_RUN_GLOBAL() const {return pprgGlobal;}
//	HOST*	getHOSTptr() const {return runHostData;}

	/// [NSV670] ﾎﾟｰﾄ使用可能検査
	int		getSerialInclusive(){ return nSerialInclusive; }
	void	setSerialInclusive(int nNum){ nSerialInclusive = nNum; }
	int		getIsHLK() { return nIsHLK; }
	void	setIsHLK(int nNum) { nIsHLK = nNum; }
	bool	getFx2pifFlag(short host) const;

	/// [NSV800] 2008.02.22 播戸 EIPホスト有効フラグ
	/// HostTable.iniにEIPホストがあるかどうかを示す
	bool	getCipAvailable(){
		if (NULL == pHostTable){
			return	false;
		}
		return pHostTable->bCipAvailable;
	}
	void	setCipAvailable( bool flag ){
		if (pHostTable){
			pHostTable->bCipAvailable = flag;
		}
	}

	/// 汎用ビットテーブル作成
	static bool makeGeneralBit();

	//ホストデータ取得部分
	bool	getHostInfo(char* hostName, hostRegInfo &info);
	bool	getHostInfo(short hostNo, hostRegInfo &info);
	bool	getHostInfo(BYTE netAddr, BYTE nodeAddr, BYTE unitAddr, hostRegInfo &info);
	int		getHostNumberByIndex(int hostIndex);

	/// ホストテーブル作成
	bool	makeHostTableV5(int _count, const HOST* runHostTable);	///	NSV6以前用(OMRON.hst)
	bool	makeHostTable();										///	NSV6以降用(HostTable.ini)

	short	getUseHostCount();
	void	setMemoryLinkInfo(int parm) {memLnk = parm;}
	int		getMemoryLinkInfo() {return memLnk;}
	void	clear();
	void	clearHostTable();

	~ConfigData(){}

private:
	static void*			pprgGlobal;				///< 共用メモリモジュールへのポインタ：RUN全体クラスのデータ部分
	static WORD*			sbUpdateFlag;			///< 共用メモリモジュールへのポインタ：システムメモリ $SBのアップデートフラグ
	static WORD*			swUpdateFlag;			///< 共用メモリモジュールへのポインタ：システムメモリ $SWのアップデートフラグ
	static WORD*			sbArea;					///< 共用メモリモジュールへのポインタ：システムメモリ $SBデータ
	static WORD*			swArea;					///< 共用メモリモジュールへのポインタ：システムメモリ $SWデータ
	static hostTableMem*	pHostTable;				///< 共用メモリモジュールへのポインタ：HostTable.iniによるホスト登録情報

	static short			sbUseFlag[SB_DATA_NUM];	///< システムメモリ $SBの割付有効フラグ
	static short			swUseFlag[SW_DATA_NUM];	///< システムメモリ $SWの割付有効フラグ

	static int				timeOutCycle;			///< タイムアウト監視時間設定
	static int				retryTimes;				///< リトライ回数設定
	static int				monitorInterval;		///< 通信間隔設定
	static int				autoRevert;				///< 自動復帰設定
	static int				sbswCycle;				///< サイクル間隔
	static int				pulseInterval;			///< 運転信号間隔
	static int				sysMenuNo;				///< システムメニューの画面番号(先頭)
	static int				usualMonitorInterval;	///< 常時モニタサイクル
	static int				memLnk;					///< メモリリンク接続情報 0：未使用、1：SerialA使用、2：lSerialB使用
	static DWORD			generalBit;				///< 汎用ビット(V6.03では三菱2ポートIF使用フラグのみ)

	/// [NSV670] ﾎﾟｰﾄ使用可能検査
	static int				nSerialInclusive;		///< シリアル接続の排他制御なしフラグ
	static int				nIsHLK;					///< 上位リンクありフラグ

private:
	bool searchHostInfo(hostRegInfo* info, bool (*func)(hostRegInfo* _info, hostRegInfo* _base));
};

#endif //___CONFIG_DATA_H___
