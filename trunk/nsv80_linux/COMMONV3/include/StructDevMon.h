// ==========================================================================
// @(h) StructDevMon.h 			ver 03.00 ( 2002.07.30 清水　剛 )
// @(h) StructDevMon.h 			ver 01.01 ( 2000.09.20 清水　剛 )
// @(h) StructDevMon.h 			ver 01.00 ( 2000.02.08 清水　剛 )

// @(s)
// デバイスモニタ機能用ヘッダー
// 本ファイルはデバイスモニタ画面で使用する
// 構造体に関するヘッダーファイルである。

//
// ==========================================================================

// 2000.09.20	通信異常時に前の状態に戻すための情報追加   [UF_DMON_INFO]
// 2000.10.05	登録モニタで同一ホストの判別用ホストID追加 [UF_DMON_INFO]
// 2000.10.06	通信異常時リトライ処理関連情報追加
// 2002.07.30	SwitchBox機能用情報追加
/// [NSV800] 20080324 デバイスモニタのCJ2対応

// ==========================================================================

#ifndef _STRUCTDEVMONCOMM_H_INC
#define _STRUCTDEVMONCOMM_H_INC 1

#include	<tchar.h>

#include	"pnlcomm.h"					// INTACORE ʃCN[hwb_
#include	"Apt_CommRun.h"

// ==========================================================================
//	ユーザー関数定義
// ==========================================================================
BOOL Dm_MemInit();
VOID Dm_MemTerm();					// 2003.10.23 NSVer6:RUN終了処理対応


// ==========================================================================
//	ユーザー定数定義
// ==========================================================================
//#define	PLC_CNT				8		///< ホスト選択１画面最大表示数
#define WAIT_DISP			2		///< 画面切り換え時タイマーパス回数

#define CNT_ERRTYPEMAX		36		///< 故障情報エラーメッセージ数

// 通信方式

//#define DMON_NTLINK			1		///< NT Link
//#define DMON_ETN			2		///< Ethernet

// 表示中のベース画面
#define MONDSP_ENTRY		1		///< 登録モニタ画面
#define MONDSP_MON100		2		///< 連続モニタ画面
#define MONDSP_ERROR		3		///< 故障情報画面
#define MONDSP_CHANGE		4		///< 値変更画面
#define MONDSP_SWBOX		5		///< スイッチボックス画面

// 画面内モニタ点数
#define DMON_ENTRYCNT_S		14		///< 登録モニタ (SVGA)
#define DMON_ENTRYCNT_V		12		///< 登録モニタ (VGA)
#define DMON_ENTRYCNT_Q		7		///< 登録モニタ (QVGA)
#define DMON_100CNT_S		100		///< 連続モニタ（SVGA : １項目モニタ数）

#define DMON_100CNT_V		50		///< 連続モニタ（VGA  : １項目モニタ数）

#define DMON_100CNT_Q		25		///< 連続モニタ（QVGA : １項目モニタ数）

#define DMON_100ADR			2		///< 連続モニタ（指定数）

#define DMON_100ADR_Q		1		///< 連続モニタ（QVGA : 指定アドレス数）

#define DMON_100_STEP_S		10		///< 連続モニタ（SVGA,VGA : ｱﾄﾞﾚｽ表示step）

#define DMON_100_STEP_Q		5		///< 連続モニタ（SVGA : ｱﾄﾞﾚｽ表示step）

#define DMON_ERRCNT			1		///< 故障情報
#define DMON_SBOX_S			2		///< SwitchBox（SVGA : １画面モニタ数）

#define DMON_SBOX_V			1		///< SwitchBox（VGA  : １画面モニタ数）

#define DMON_SBOX_Q			1		///< SwitchBox（QVGA : １画面モニタ数）


// 変更画面での書き込みモード

#define DMCHG_WORD			0		///< ワード

#define DMCHG_BIT			1		///< ビット

#define DMCHG_SET			2		///< 強制セット
#define DMCHG_RESET			3		///< 強制リセット
#define DMCHG_CANCEL		4		///< 強制解除

// エラー情報
#define DMERR_RETRYCNT		3		///< リトライ回数

#define DMERR_RETRY			0xFF	///< リトライ実施
#define DMERR_HOSTCLR		0xFE	///< ホスト設定クリア
#define DMERR_DEVCLR		0xF0	///< CH選択情報(ﾃﾞﾊﾞｲｽ)クリア
#define DMERR_HOSTCLR_CHECK	0xF8	///< ホスト設定クリア実施のチェック用

// SBTファイル 取得情報
#define MAX_GROUP_CNT		100
#define MAX_BITMON			6
#define MAX_WATCHMON		16
#define SBT_END				(-1)	///< ファイル終了

#define SBT_NOUSE			(0)		///< 無効情報（コメント行、空行)
#define SBT_STRING			(1)		///< 文字列情報（SBTファイルのデータ文字列）

#define SBT_GROUPCNT		(2)		///< グループ数セクション
#define SBT_GROUPNAME		(3)		///< グループ名称セクション
#define SBT_GROUPCMNT		(4)		///< グループコメント

#define SBT_GROUPSTART		(5)		///< グループ情報開始セクション
#define SBT_BITMON_CNT		(6)		///< ビットモニタ数セクション
#define SBT_BITMON_DATA		(7)		///< ビットモニタ情報セクション
#define SBT_WATCHBIT_CNT	(8)		///< ウォッチモニタBit数セクション
#define SBT_WATCHCH_CNT		(9)		///< ウォッチモニタCH数セクション
#define SBT_WATCHBIT_DATA	(10)	///< ウォッチモニタBit情報セクション
#define SBT_WATCHCH_DATA	(11)	///< ウォッチモニタCH情報セクション
#define SBT_BITMON			(12)	///< ビットモニタセクション
#define SBT_WATCHMON		(13)	///< ウォッチモニタセクション
#define SBT_CBEGIN			(14)	///< コメント開始

#define SBT_CEND			(15)	///< コメント終了

#define SBT_NO_NS 			(99)	///< NSには無関係のセクション

#define SBX_KEEP_NOT		0
#define SBX_KEEP_SBT		1
#define SBX_KEEP_GROUP		2

#define PATH_SBTLIST		"/r0/SBT.lst"
#define PATH_GRPLIST		"/r0/Group.lst"
#define PATH_CMNTLIST		"/r0/Comment.lst"

/* ＰＬＣモード */
#define PLCMODE_PRG			0x01	///< /* プログラム */
#define PLCMODE_MON			0x02	///< /* モニタ     */
#define PLCMODE_RUN			0x04	///< /* 運転       */

/* PLC種別 */
#define PLCTYPE_CS1			"CS1"		///< SYSMAC-CS
#define PLCTYPE_CV			"CV"		///< SYSMAC-CV
#define PLCTYPE_C200H		"C200H"		///< C200H
#define PLCTYPE_CQM1		"CQM1"		///< CQM1
#define PLCTYPE_CQM1H		"CQM1H"		///< CQM1H
#define PLCTYPE_CJ1			"CJ1"		///< SYSMAC-CJ			/* V1.1より */
#define PLCTYPE_CPM			"CPM"		///< CPM				/* V1.1より */
#define PLCTYPE_NSJ			"NSJ"		///< NSJ コントローラ	/* V6.5より */
#define PLCTYPE_CJ2			"CJ2"		///< CJ2				/* V8.0より */
#define PLCTYPE_CP1L		"CP1L"		///< CP1L				/* V8.0より */
#define PLCTYPE_CP1LL		"CP1L-L"	///< CP1L-L				/* V8.0より */
#define PLCTYPE_CP1H		"CP1H"		///< CP1H				/* V8.0より */
#define PLCTYPE_NJ1			"NJ"		///< NEX-NJ				/* V8.5より */
///< デバイスモニタでのＰＬＣ機種シリーズ群
///< デバイスモニタ非対応の機種群は、負の値とする
enum{
		OMPLC_CV		= -1			///< CV/CVM1シリーズ
	,	OMPLC_NOUSE		= -1			///< ホスト未設定

	,	OMPLC_CS1		= 1				///< SYSMAC-CS1/CJ1シリーズ/CP1L-M/CP1H
	,	OMPLC_C			= 3				///< SYSMAC-Cシリーズ(C200HX/HG/HE αシリーズを除く)
	,	OMPLC_CA		= 4				///< SYSMAC-C200HX/HG/HE αシリーズ
	,	OMPLC_CQM1		= 5				///< SYSMAC-CQM1(CQM1Hを除く)
	,	OMPLC_CQM1H		= 6				///< SYSMAC-CQM1H
	,	OMPLC_CP1LL		= 7				///< SYSMAC-CP1L-L(CS1共通だが,DM10000からDM31999が無い)
	,	OMPLC_CJ2		= 8				///< SYSMAC-CJ2/CS2シリーズ
	,	OMPLC_NJ1		= 9				///< SYSMAC-NJ1シリーズ
};

/* デバイスモニタでのデバイス種別 */
enum{
		LDEV_NON			//	0
	,	LDEV_DM				//	1
	,	LDEV_CH				//	2
	,	LDEV_TIM			//	3
	,	LDEV_CNT			//	4
	,	LDEV_HR				//	5
	,	LDEV_AR				//	6
	,	LDEV_LR				//	7	**** C200Cα以外のＣｼﾘｰｽﾞはここまで
	,	LDEV_WR				//	8
	,	LDEV_EM				//	9
	,	LDEV_EM0			//	10
	,	LDEV_EM1			//	11
	,	LDEV_EM2			//	12
	,	LDEV_EM3			//	13
	,	LDEV_EM4			//	14
	,	LDEV_EM5			//	15
	,	LDEV_EM6			//	16
	,	LDEV_EM7			//	17
	,	LDEV_EM8			//	18
	,	LDEV_EM9			//	19
	,	LDEV_EMA			//	20
	,	LDEV_EMB			//	21
	,	LDEV_EMC			//	22
	,	LDEV_EMD			//	23
	,	LDEV_EME			//	24
	,	LDEV_EMF			//	25	**** CS1/CJ1/CP1L, C200αはここまで
	,	LDEV_EM10			//	26
	,	LDEV_EM11			//	27
	,	LDEV_EM12			//	28
	,	LDEV_EM13			//	29
	,	LDEV_EM14			//	30
	,	LDEV_EM15			//	31
	,	LDEV_EM16			//	32
	,	LDEV_EM17			//	33
	,	LDEV_EM18			//	34	**** CJ2/CS2はここまで

	,	LDEV_TU				//	35	///< SwitchBox用 TU		元は26
	,	LDEV_CU				//	36	///< SwtichBox用 CU		元は27

	
//	,	LDEV_EMCNT	=		LDEV_EM0	// デバイスMAXのEMバンク数
};

/* PLC　接続形態／プロトコル */
// 　１の位	 ： 0=Ethernet/CLK/CIP-FINSカプセル, 1=NTLink1:1, 2=NTLink1:N, 3=C200HX/HG/HEのNTLink1:1, 4=C200HX/HG/HEのNTLink1:N
// 　１０の位：	1=MailBox,NTLKの非CSモード  2=FINS,NTLKのCSモード

// 動作上は、これらの実際の値のルールは意味を持たないが、SRAMに保存されているため、継承する
enum {
		PLC_NO_SELECT	= 0
	,	PLC_MBOX_NT11	= 11	//	PLC_C_NT11	// αシリーズ以外のＣシリーズで、NTLK1:1接続

	,	PLC_MBOX_NT1N	= 12	//	PLC_C_NT1N	// αシリーズ以外のＣシリーズで、NTLK1:N接続

	,	PLC_MBOX_NTA1	= 13	//	PLC_C_NTA1	// αシリーズで、NTLK1:1接続

	,	PLC_MBOX_NTAN	= 14	//	PLC_C_NTAN	// αシリーズで、NTLK1:N接続

	,	PLC_FINS_ETN	= 20	//	PLC_CS1_ETN	// CS1/CJ1/CP1L/CJ2で、NTLK以外で接続(Ethernet/CLK/CIP-FINSカプセル化など、FINS直接実行可能な環境), αシリーズのCLKも含む
	,	PLC_FINS_NT1N	= 21	//	PLC_CS1_NT1N// CS1/CJ1/CP1L/CJ2で、NTLK1:N接続(一部FINSコマンドのみ透過で、それ以外のFINSコマンドはNTLK-FINSカプセル化が必要)
	,	PLC_FINS_NT11	= 22	//	PLC_CS1_NT11// CS1/CJ1/CP1L/CJ2で、NTLK1:1接続(プロコン機能の場合のみ使用)
//	,	PLC_CV_ETN
//	,	PLC_CV_NT11
//	,	PLC_CV_NT1N
};

// nPlcType が SYSMAC-C seriesであればtrueを返す
// PLC_MBOX_NT11, PLC_MBOX_NT1N, PLC_MBOX_NTA1, or PLC_MBOX_NTAN
static inline bool isPLC_C_series( int nPLC ){
	return	(nPLC < PLC_FINS_ETN);
}

// デバイスモニタのモニタ対象アドレスで、途中に飛びがある部分の境界値
enum{
		/// CP1L-LのDM10000-31999
		RANGE_PLC_CP1LL_DM_L0		=     0
	,	RANGE_PLC_CP1LL_DM_H0		=  9999
	,	RANGE_PLC_CP1LL_DM_L1		= 32000
	,	RANGE_PLC_CP1LL_DM_H1		= 32767

		/// CJ2のAR1472-9999
	,	RANGE_PLC_CJ2_AR_L0			=     0
	,	RANGE_PLC_CJ2_AR_H0			=  1471
	,	RANGE_PLC_CJ2_AR_L1			= 10000
	,	RANGE_PLC_CJ2_AR_H1			= 11535

		/// [NSV800] CB/195: CJ2のHR上限は511→1535
	,	RANGE_PLC_CJ2_HR_H0			=  1535
};

/// 強制SET/強制RESET/強制解除
enum {
		bBitForceSet      = 0x05
	,	bBitForceReset    = 0x04
	,	bBitForceCancel   = 0x08
};


// ==========================================================================
//	構造体定義
// ==========================================================================
/// ホスト情報（ホスト名とFinsアドレス情報）

typedef struct _UF_DMON_ADR {		// ＰＬＣ名称登録情報
	char			cHostName[CNT_HOSTNAME];	///< ホスト名称
	short			nNet;						///< ネットワーク番号
	short			nNode;						///< ノード番号
	short			nUnit;						///< ユニット番号
} UF_DMON_ADR, *PUF_DMON_ADR;

// <<<<<<<<<<<<<<<<<<<<< SwitchBox 用構造体 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>↓

/// ビットモニタ情報（全アドレス分のデータを保持する）

/**
* SBTファイルの仕様としては、ビットモニタの登録数がMAX６アドレスであるたえめ、\n
* 選択したグループの全ての情報をこの構造体に保持しておく。\n
* この構造体はSwitchBox画面が表示している間のみ保持する\n
*
*/
typedef struct _SWBOX_BIT {
	short			nKeepTopNo;						///< 読込み済みデータ先頭番号
	short			nDispTopNo;						///< CH連続情報テーブル内の表示データ番号
	BYTE			bComuFlg[MAX_BITMON];			///< モニタ済みフラグ\n
													///< 0=モニタ未，1=モニタ済\n
													//   --- Addr ---------------
	WORD			wDev[MAX_BITMON];				///< デバイス種別
	WORD			wAddrIOM[MAX_BITMON];			///< 通信用アドレス
	char			cDispAddr[MAX_BITMON][18];		///< CH用表示アドレス文字列
	TCHAR			szCommentAddr[MAX_BITMON][23];	///< CH用表示コメント文字列
	WORD			wData[MAX_BITMON];				///< モニタ結果
	BYTE			bTUCU[MAX_BITMON];				///< TUCU情報
													//   --- Bit ----------------
	char			cDispBit[MAX_BITMON*16][18];	///< 各ビット用アドレス文字列
	TCHAR			szCommentBit[MAX_BITMON*16][23];///< 各ビット用コメント文字列
} SWBOX_BIT, *PSWBOX_BIT;

/// ウォッチモニタ情報（全アドレス分のデータを保持する）

/**
* SBTファイルの仕様としては、グループ毎にビットアドレス、チャネルアドレスの\n
* MAX数が各々１６アドレスであるため、選択したグループの全ての情報をこの\n
* 構造体に保持しておく。\n
* この構造体はSwitchBox画面が表示している間のみ保持する\n
*
*/
typedef struct _SWBOX_WATCH {
	short			nDispTopNo;						///< ウォッチモニタの表示データ番号
	BYTE			bComuFlg[2];					///< モニタ済みフラグ\n
													///< 0=モニタ未，1=モニタ済\n
													///< [0]:ビットモニタ用\n
													///< [1]:ウォッチモニタ用
													//   --- Bit ----------------
	WORD			wDevBit[MAX_WATCHMON];			///< ビット用デバイス種別
	WORD			wAddrIOMBit[MAX_WATCHMON];		///< ビット用通信アドレス
	short			nDispBitNo[MAX_WATCHMON];		///< ビット用表示ビットNo
	char			cDispAddrBit[MAX_WATCHMON][18];	///< ビット用表示アドレス文字列
	TCHAR			szCommentBit[MAX_WATCHMON][23];	///< ビット用コメント文字列
	WORD			wDataBit[MAX_WATCHMON];			///< ビット用モニタ結果
													//   --- CH -----------------
	WORD			wDevCH[MAX_WATCHMON];			///< ＣＨ用デバイス種別
	WORD			wAddrIOMCH[MAX_WATCHMON];		///< ＣＨ用通信アドレス
	char			cDispAddrCH[MAX_WATCHMON][18];	///< ＣＨ用アドレス文字列
	TCHAR			szCommentCH[MAX_WATCHMON][23];	///< ＣＨ用コメント文字列
	WORD			wDataCH[MAX_WATCHMON];			///< ＣＨ用モニタ結果
} SWBOX_WATCH, *PSWBOX_WATCH;

/// スイッチボックス用情報
/**
* SwtichBox画面を再表示した時に必要な情報を保持する。\n
* 但し、/at0のファイル数についてはCFの抜き差しにより変化している場合がある。\n
* 各項目はファイル選択、グループ選択、スクロールといった作業を行なうことで\n
* 更新される。\n
* この構造体はRUN起動中保持され続ける。\n
*
*/
typedef struct _SWBOX_INFO {
	short			nFrom1Cnt;					///< /fr1のSBTファイル数
	short			nFrom2Cnt;					///< /fr2のSBTファイル数
	short			nMemCardCnt;				///< /at0のSBTファイル数
	char			cSbtFilePath[52];			///< 選択したSBTファイルのパス
	short			nSbtNo;						///< 選択したSBTファイル番号
	short			nGroupCnt;					///< 選択したSBTファイル内のグループ数
	short			nGroupNo;					///< 選択したグループ番号
	TCHAR			szGroup[65];				///< 選択したグループ名称
	short			nMonitorType;				///< 表示中のモニタタイプ\n
												///< 0:ビットモニタ  
												///< 1:ウォッチモニタ
	short			nBitCnt;					///< ビットモニタ　のデータ数
	short			nWatchBCnt;					///< ウォッチモニタのデータ数
	short			nWatchCCnt;					///< ウォッチモニタのデータ数
	short			nPageBit;					///< ビットモニタ　の表示中ページ番号
	short			nPageWatch;					///< ウォッチモニタの表示中ページ番号
	short			nPageBitMax;				///< ビットモニタ　の最大ページ番号
	short			nPageWatchMax;				///< ウォッチモニタの最大ページ番号
	SWBOX_BIT		*pBit_Monitor;				///< ビットモニタ情報
	SWBOX_WATCH		*pWatch_Monitor;			///< ウォッチモニタ情報
} SWBOX_INFO, *PSWBOX_INFO;
// <<<<<<<<<<<<<<<<<<<<< SwitchBox 用構造体 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>↑


/// 選択したモニタ対象の情報
/**
* モニタを行なう対象として選択したホストのPLC種別、モード、通信方法 \n
* デバイス種別、アドレス、ステータス情報を保持する
* （UF_DMON_CONFの一部として、$Lに保持される）

*/
typedef struct _UF_DMON_INFO {		///< モニタ表示用情報
	short			nFlg;			///< 機種読み出し済みフラグ
	short			nPlcType;		///< PLC種別 ( OMPLC_*** ) : デバイスネット使用不可機種は負値
	short			nPlcMode;		///< PLCステータスモード ( PLCMODE_*** )
	UF_DMON_ADR		uf_Adr;			///< ホスト情報
	short			nComu;			///< プロトコル種別 ( PRT_*** )
	short			nPrtType;		///< 通信プロトコル種別(FINS/MailBox) + 通信経路情報 ( PLC_X_YYY )
	short			nRetry;			///< リトライカウンタ
	short			nErr;			///< エラー発生中フラグ
	short			nDevType;		///< デバイスタイプ ( DEV_*** )
	WORD			wDevAdr;		///< モニタアドレス（通信用 IOM）

	WORD			wMonAdr;		///< モニタアドレス（表示用 Fins）

	short			nErrCnt;		///< 故障情報数
	WORD			wHostTblID;		///< wErr1: 故障情報１(未使用)  → wHostTblIDとして転用(S-RAM保存のため位置/サイズ変更不可のため)
	WORD			wErr2;			///< 故障情報２(未使用)
/* エラー時の戻り用種別とアドレスを追加 2000.09.20 */
	short			nDevKeep;		///< 保存用デバイスタイプ ( DEV_XXX ) (nDevTypeと同じ形式)
	WORD			wAdrKeep;		///< 保存用モニタアドレス（通信）

	WORD			wMonKeep;		///< 保存用モニタアドレス（表示）

/* BIN表示で[S][R]表示情報保持領域を追加 2000.09.20 */
	BYTE			bBitData[16];	///< ビット状態保持用文字列
	BYTE			bFlgData[2];	///< TU/CU用状態フラグ
/* ホスト番号保持 2000.10.04 */
	WORD			wDevMax[10];	///< デバイスＭＡＸ値データ
	WORD			wDevMaxEmBankCnt;	///< ＥＭ最大バンク数
	short			nHostID;		///< ホストＩＤ
	unsigned short	nStatRead:1;	///< ステータス読み出し済み
	unsigned short	nDataRead:1;	///< データ読み出し済み
	unsigned short	nSwBoxMes:1;	///< スイッチボックス用メッセージ表示
	unsigned short	nDmy:13;		///< 予約

} UF_DMON_INFO, *PUF_DMON_INFO;

/// デバイスモニタ用管理情報（外部変数として常時保持する）（$Lに保持される）

typedef struct _UF_DMON_CONF {		///< デバイスモニタ共通情報
	HOST			HostInf[CNT_HOSTDISP];		///< ホスト情報テーブル

	UF_DMON_INFO	uf_DmEntry[DMON_ENTRYCNT_S];///< 登録モニタのモニタ情報
	UF_DMON_INFO	uf_DmMon100[DMON_100ADR];	///< 連続モニタのモニタ情報
	UF_DMON_INFO	uf_DmErrInf;				///< 故障情報モニタのモニタ情報
	UF_DMON_INFO	uf_DmSwitchBox;				///< スイッチボックスのモニタ情報

	UF_DMON_INFO*	uf_wk;						///< 選択中モニタ情報: 上の４つのモニタ情報のいずれかのポインタを格納


	short			nDmonCnt;					///< 現在のモニタ数
	short			nDmonDisp;					///< 表示中画面種別
	short			nDispTopNo;					///< 選択画面で表示中のPLCの先頭番号
	short			nEndNo;						///< 選択可能PLC最終番号（登録数）

	short			nSelectNo;					///< 選択画面で選択したPLC番号
	short			nEntryNo;					///< 各画面でのデータ番号
	short			nChgMode;					///< 変更画面での変更モード

	BYTE			bBitData[32];				///< ビット単位での状態

	WORD			wChgData;					///< 変更用データ
	short			nPrtType;					///< デバイス選択画面でのPLC+プロトコル種別
	short			nDevType;					///< デバイス選択画面でのデバイス番号

	short			nSrvCnt;					///< サービス数
	short			nSerialA;					///< シリアルＡ使用有無: enum値 PRT_HLK,PRT_NTLK,PRT_*** を返す
	short			nSerialB;					///< シリアルＢ使用有無: enum値 PRT_HLK,PRT_NTLK,PRT_*** を返す
	short			nEtn;						///< イーサネット使用有無： 0:未使用, 1:使用中

	short			nPLCA;						///< 1:n時優先登録PLC種別＜未使用＞

	short			nPLCB;						///< 1:n時優先登録PLC種別＜未使用＞

	short			nRcvWait;					///< 受信待ちフラグ (モニタコマンド発行中は[1])
	WORD			nCntWait;					///< モニタパス回数 (モニタタイマを無視する回数)
	short			nDlgOpen;					///< 設定ダイアログオープン中＜未使用＞


	short			nRetryFlg;					///< リトライ有無フラグ： 0:リトライ無し, 1:リトライ有り
	short			nStartMon;					///< リトライ用先頭位置

	short			nEntMonCnt;					///< 登録モニタのモニタ数
	short			n100MonCnt;					///< 連続モニタのアドレス毎のCH数
	short			n100MonAdr;					///< 連続モニタの設定可能アドレス数
	short			nSboxCnt;					///< SwitchBoxの１画面表示情報数
	SWBOX_INFO		SboxInfo;					///< SwitchBox専用情報

	short			nRetPage;					///< デバイスモニタの戻り先ページ番号
	short			nMonitorOnly;				///< モニタオンリーモード（1=ﾓﾆﾀｵﾝﾘｰ）

	short			nQVGAindex;					///< QVGA用ｳｫｯﾁﾓﾆﾀﾍﾟｰｼﾞ位置
} UF_DMON_CONF, *PUF_DMON_CONF;					// (2498Byte)

/// 故障情報の種別用構造体

typedef struct _EERINFO {						///< Finsエラーメッセージ
	short			nErrNo;						///< エラー番号
} DMONERRINFO, *PDMONERRINFO;


void	Dm_round_unlinearAddr( short nPlc, short nDevNo, WORD& nStart, WORD& nRangeMax, bool sw );
short	Dm_modeMon_Disp(PUF_DMON_INFO, BYTE*, BYTE*, short, char* );
short	Dm_SetPlcType( PUF_DMON_INFO, short );
void	Dm_ChgAdrCol( PUF_DMON_INFO, short );
short	FinsSndRcv( PUF_DMON_INFO, BYTE *, short, BYTE * );
WORD	Dm_GetDevMax( PUF_DMON_INFO, short );
WORD	Fs_MboxAddr( short nPrtType, short nDevType, short nDevAdr );

/* ----- Fins3225.cpp ----- */
short Fr_3225Stat( char * );
unsigned long Fs_FinsAddr( short, short, WORD, BYTE );
short Fs_CS1Reset( char *, short );
short Fs_PlcEntry( char *, short );
short Fs_PlcRelease( char *, short );
short Fs_StatRead( char *, short );
short Fr_StatRead( char *, short *, short );
void  Fr_ErrData( char *, WORD *, WORD *, short );
short Fs_StatChange( char *, short, short );
short Fs_GetPlcInfo( BYTE *, short );
void  Fr_GetPlcInfo( BYTE *, WORD *, WORD *, short );
short Fs_SetReset( char *, PUF_DMON_INFO, BYTE*, BYTE );
short Fs_ErrCancel( char *, short );
short Fs_TUCUSetReset( BYTE *, short, short, WORD, BYTE );
short Fs_TUCUMonitor( BYTE *, short, short, WORD );
short Fr_TUCUMonitor( BYTE *, short, WORD *, BYTE * );
short Fs_EmMonitor( BYTE *, short, short, WORD, WORD );
short Fr_EmMonitor( BYTE *, short, WORD *, WORD );
short Fs_EmWrite( BYTE *, short, short, WORD, WORD );
short Fs_0104Monitor( BYTE *, short, WORD *, WORD *, short );
short Fr_0104Monitor( BYTE *, short, WORD *, WORD *, short );

short Fs_RUT_ConnectF( char *, short, short, short );
short Fs_RUT_DisconnectF( char * );
short Fs_RUT_ChgPrcnbus( char *, short );
short Fs_EndPrcnbus( char * );
short Fs_ChgPrcnbus( char * );
short Fr_ChgPrcnbus( char *, short );
short Fs_RUT_Connect( char * );
short Fs_RUT_SendModeChg( char *, short );
short Fs_PrcnCmd( char *, BYTE, char *, short );
short Fs_RUT_Disconnect( char * );


#pragma pack(2)

#pragma pack()

#endif								// _STRUCTDEVMON_H_INC
