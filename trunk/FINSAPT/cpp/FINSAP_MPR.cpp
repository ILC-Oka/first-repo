/*	FINS-APT for OS-9
//
//	FileName	:	FinsApt.c
//	Purpose		:	通信タスク
//	Note		:	１．パソコンの要求に従って応答送信を行う。
//					２．転送状況を画面に通知する
//	History		:
//	No.		Ver.	Date			Author			Comment
//	001		1.0		99/10/02		白石 英清
//  002             2019/02/02		Agiliad			NSV3 Porting
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef NB_V1
#include <cstdint>
#endif
#include <time.h>
#include <limits.h>
#include "utl_win.h"
#include "os9000_dummy.h"
#include "maui_dummy.h"

#include "tchar.h"
#include "genifa.h"
#include "gservice.h"

//Finsgateway
#include "finsgateway_dummy.h"
#include "pnlcomm.h"
#include <sys/stat.h>
#include <sys/statvfs.h>
#include "finsgw.h"
#include "EvtMem.h"
#include "IpiRun.h"
#include "APtFinsFmt.h"
#include "portwr_common.h"
#include "UTIME.H"
#include "apt2api.h"
#include "CFfuncs.h"
#include "FileNameUtil.h"
#include "LancRst.h"
#include "FgwProfile.h"
#include <errno.h>
#include <stdio.h>
#include <os9000_dummy.h>
#include "bmp_header.h"
//===================================================================
//[NSV3 Porting] structure copied from nvs80_linux for Memory names
//===================================================================
#ifdef _LINUX
typedef struct _MEMORYNAME{
	HANDLE		hMem;
	CHAR		szMemName[4];
	BOOL		fok;
}MEMORYNAME;

static MEMORYNAME MemName[10] = {
	{ NULL,"$B" ,FALSE }, /* 0 */
	{ NULL,"$W" ,FALSE }, /* 1 */
	{ NULL,"$SB",FALSE }, /* 2 */
	{ NULL,"$SW",FALSE }, /* 3 */
	{ NULL,"$L" ,FALSE }, /* 4 */
	{ NULL,"$TR",FALSE }, /* 5 */
	{ NULL,"$HB",FALSE }, /* 6 */		// NSV6:$HB追加
	{ NULL,"$HW",FALSE }, /* 7 */		// NSV6:$HW追加
	{ NULL,"$GB",FALSE }, /* 8 */		// NSV627:$GB追加
	{ NULL,"$GW",FALSE }, /* 9 */		// NSV627:$GW追加
};
#endif /* _LINUX */

//====================================================
// [NSV3 Porting] use inbuilt utime() declared in utime.h
//====================================================
#ifdef _LINUX
#include <string.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <sys/types.h>
#include <utime.h>
#endif /* _LINUX */
//#include <LIB/appdbg.h>

#undef TRUE				/* FgwGenericType.hで定義済み */
#include "pflash.h"

#define	unsigned long ULONG
extern	int	errno;		/*QAC*/
//	テスト用
#define	PT_CHECK		0	// PT機種取得OK OR NGのテスト用
#define	PT_SYSFG		1	// システムプログラム有り無し 0 なし、１あり その他 エラー

// OS９用定義

// OMRN 提供関数での定義

// 受信タイムアウト値（単位：ｍｓ）
#define RCV_TIMEOUT_MS		   (1000*60*30)			// とりあえず30秒

// イベントメモリ名称定義
#define EVENTMEM_NAME			 "$TR"

// イベントメモリレイアウト定義（ＷＯＲＤオフセット）
#define EVENTMEM_OFFSET_STATUS		   0		// 運転／転送		 (WORD))
#define EVENTMEM_OFFSET_LOADFILENAME   1		// 転送ファイル名称	 (CHAR[32])
#define EVENTMEM_OFFSET_LOAD_OK_NG	1002		// 転送許可／不許可	（WORD）
#define EVENTMEM_OFFSET_LOADPERCENT	  17		// 転送状況（％）	 (WORD)
#define EVENTMEM_OFFSET_RESULT		  18		// 終了コード		 (DWORD)

#define SIZE_EVENTMEM_FILENAME		  32		// 転送ファイル名称のサイズ

// 運転モードの値（イベントメモリの運転／転送にセットする値）
#define RUNMODE_IDLE			0				// 運転中
#define RUNMODE_DOWNLOADING		1				// ダウンロード処理中
#define RUNMODE_UPLOADING		2				// アップロード処理中
#define RUNMODE_PREPARE			3				// 準備中
#define RUNMODE_LOADING_END		4				// 転送完了
#define RUNMODE_RESET			5				// 再起動
#define C_RETURN_CODE_FAILED 	-1
#define EOS_CEF 				0xda
#define EOS_PNNF 				0xd8
//NS10 転送許可／不許可フラグ
#define	LOAD_OK					0				// 転送許可
#define	LOAD_NG					1				// 転送不許可

//ファイルサイズＭＡＸ
#define	FILE_SIZE_MAX		1100000		//ファイルサイズMAX 1MBちょっと
#define	FILE_SIZE_MAX_CF	550000		//ファイルサイズMAX 1MBちょっと(CF用)

//ファイル名ＭＡＸ
#define	MAX_FILENAME_SIZE		42				//ファイル名最大長

//NSV7 パスワード確認（アップロード／ダウンロード）
#define	PASSWORD_OK				0				// パスワードありまたは認証成功
#define PASSWORD_NG				1				// パスワードなしまたは認証失敗
#define	DAT_FILE_NAME			"NSTrans.dat"	// アップロード転送禁止ファイル名
#define NOR_SECTOR_USER 		1663

// INIファイル使用上のグローバル領域
// 画面関係
CHAR	ProjeDir[128];
CHAR	ProjeDir2[128];
CHAR	ProFileDirName[128];
CHAR	CfCurrentDir[128];

// システム関係
CHAR	SysDirName[128];
CHAR	SystemUpdateDirName[128];
CHAR	RunDirName[128];
CHAR	EtcDirName[128];
CHAR	FgwDirName[128];
CHAR	FontDirName[128];
CHAR	OtherDirName[128];
/*NSJ*/
CHAR	DataDirName[128];
CHAR	LdrmtDirName[128];
CHAR	ProconDirName[128];

// ライブラリのOpenハンドル
IPIHandle		ghIPIHandle;
IPIPrjHandle	ghPrj;				/* プロジェクトハンドル				*/

//	extern宣言
extern	BYTE	AptSysFileKindSearch( char * );

// プロトタイプ宣言
void	AptSubMain();
DWORD	AptDwnLoadMakeSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
void	AptDwnLoadInfoFree(BYTE gbAptMode);
void	FileTimeToBCD(WORD wYear,WORD wMth,WORD wDay,WORD wHr,WORD wMnt,WORD wSec,F_BCD_TIME *tm);
DWORD	AptUpLoadMakeSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
VOID	AptUpLoadInfoFree(BYTE gbAptMode);
INT		AptInit();
INT		FinsRvMain(FINSHEAD *receiveHead,BYTE *rvdat);

BOOL	AptAnalysis(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	sendPC(FINSHEAD *sendHead,BYTE *SDat,WORD len);
BOOL	AptVerGetMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptVerGetMain_CF(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptInfoGetMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptMode_check(DWORD dwDispach);
BOOL	AptSysDirInfoMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptSysDirInfoMain_CF(FINSHEAD *receiveHead,BYTE *rvdat);
DWORD	AptSysDirInfoMake();
DWORD	AptCfDirInfoMake();
DWORD	AptCrtDirInfoMake();
INT		AptDirInfoSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
INT		AptDirInfoSend_CF(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
INT		AptCapaInfoGet(path_id *path);

BOOL	AptPrjInfoMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptCrtInfoMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptCrtSizeMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptLanguageSyuMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptDevMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptDevChk(APtDevFmt *buf);
BOOL	AptChkSumMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptChekSum(WORD wtype,CHAR *Fname);
BOOL	AptFileCrtPrjDelMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptResetMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptNsVersionMain(FINSHEAD *receiveHead,BYTE *rvdatt);
BOOL	AptNsTypeMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptNsCommentMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptNsPrjVerMain(FINSHEAD *receiveHead,BYTE *rvdat);
DWORD	AptUpLoadSize(DWORD *TotalSize);
DWORD	AptUpLoadSysSize(DWORD *TotalSize);
DWORD	AptUpLoadSize_CF(DWORD *TotalSize,CHAR *);

BOOL	AptDirInfoFree(BYTE bMode);
BOOL	AptDwnLoadMain(FINSHEAD *receiveHead,BYTE *rvdat);
DWORD	AptDwnLoadMakeSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
DWORD	AptDwnLoadTempFileOpen( void );
DWORD	AptDwnLoadTempFileOpen_CF( void );
/* NS Ver4 */
DWORD	AptDwnLoadTempFileOpen_Data( DWORD dwFileSize );	// ﾕｰｻﾞ画面1.1MB超え対応

INT		AptDwnLoadSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
BOOL	AptDwnLoadSendErr(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode,DWORD dwStatus);
BOOL	AptDwnLoadSendNon(FINSHEAD *receiveHead,BYTE *rvdat);
VOID	AptDwnLoadInfoFree(BYTE gbAptMode);
VOID	FileTimeToBCD(WORD wYear,WORD wMth,WORD wDay,WORD wHr,WORD wMnt,WORD wSec,F_BCD_TIME *tm);
DWORD	AptFileSave(CHAR *cFileName,BYTE *date,BYTE bSyubetu,BYTE *bdat,DWORD dwSize);
void	AptSysFileSave( APtFileDwnLoadFmt2 *, DWORD *, INT *, WORD );
void	AptSysFileSave_Sub( APtFileDwnLoadFmt2 *, DWORD * );
BOOL	AptUpLoadMain(FINSHEAD *receiveHead,BYTE *rvdat);
DWORD	AptUpLoadMakeSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
INT		AptUpLoadSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
INT		AptUpLoadSendNon(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
BOOL	AptUpLoadZokuSendErr(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode,DWORD dwStatus);
BOOL	AptUpLoadDataSendErr(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode,DWORD dwStatus);
VOID	AptUpLoadInfoFree(BYTE gbAptMode);
BOOL	AptUpLoadFileRead(CHAR *cFileName,BYTE *bdat,DWORD Size);
INT		AptDirFileNum(BYTE pathnum);
INT		AptDirFileNum_CF();
INT		AptDirInfoGet(WORD wFileMaxNum,BYTE bPathNum,APFILEINFO *DirList);
INT		AptDirInfoGet_CF(WORD wFileMaxNum,APFILEINFO *DirList);
DWORD	AptUpLoadFileInfomainMake(CHAR *cFileName,BYTE bSyubetu);
DWORD	AptUpLoadSysFileRead( CHAR * );
DWORD	AptUpLoadCfFileRead( CHAR * );
INT		AptCrtInfoSend(BYTE	mode,FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode);
IPIPrjHandle AptIPIOpenPrj(IPIHandle Handle);
BOOL	search_ipp(char *FileDirName,char *PrjName);
BOOL	chk_ipp( char *name,WORD len);
BOOL	AptFileDelete_CF(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptDirControl_CF(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptCheck_Cf(FINSHEAD *receiveHead,BYTE *rvdat,DWORD dipID);
BOOL	AptFreeCheck_Cf(FINSHEAD *receiveHead,BYTE *rvdat);

INT		AptDirInfoMakeErrSend(FINSHEAD *receiveHead,BYTE *rvdat,DWORD dwStatus);
BOOL	chk_ini( char *name,WORD len);
void	AptDwnLoadErr(DWORD dwStatus);
void	AptDwnLoadErr_CF(DWORD dwStatus);
void	AptUpLoadErr(DWORD dwStatus);

// ハード情報取得関数
BOOL	chk_LCD_Size( u_int32 *stat );
BOOL	chk_LANC( u_int32 *stat );
BOOL	chk_fr2_Size( u_int32 *stat );

// イベントメモリアクセス関係
BOOL  AptEventErrSave(INT status );
BOOL  AptEventRunModeSave(WORD wMode);
BOOL  AptEventLoadFileNameSave(CHAR* pFileName);
BOOL  AptEventLoadPercentSave(INT percent);

// ローディング状況表示関係
WORD  AptGetLoadingSizePercent();
void  AptUpdateLoadingSize(WORD wAddSize);
void  AptResetLoadingSize(DWORD dwTotalSize);
int AptGetPrjDispSize(long *SizeX,long *SizeY);

// タイムアウト処理
void AptRcvTimeOut();

//	時刻変換処理
//====================================================
// [NSV3 Porting] use inbuilt utime() declared in utime.h
//====================================================
#ifndef _LINUX
error_code utime( char *path, S_UTIMBUF *times );
#endif /* _LINUX */
time_t bcdtotimet( BYTE *bcd );

int AptIniGet();
void		clear_event_memory();

BOOL	AptEventLoadOkNgRead(int16 *wMode);

int16	getNSTypeNumber(u_int32 *nSize);
int16	getVersionNumber(WORD *nVersion);

// NSV7 セキュリティ対応、パスワード認証、履歴クリア処理
BOOL	AptEventClearMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptSecurityMain(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL	AptPasswordMain(FINSHEAD *receiveHead,BYTE *rvdat);

int GetProjectFileHashcode( BYTE* Hashcode );

/* [NS V9]↓ */
BOOL AptFileListMain(FINSHEAD *receiveHead,BYTE *rvdat);
void AptExtCommand(FINSHEAD *receiveHead,BYTE *rvdat);
/* [NS V9]↑ */

/********************************************************************************/
/* 090114 ishihara	:ホスト情報読み出しコマンド追加のため						*/
#define MAX_NETTBL		30
typedef struct {
	u_char	localnettbl[2][MAX_NETTBL];
	u_char	relaynettbl[2][MAX_NETTBL];
}NetTbl;
void AptHostRdCommand(FINSHEAD *receiveHead,BYTE *rvdat);
BOOL AptHostAddrListMain(FINSHEAD *receiveHead,BYTE *rvdat);
int AptGetHostAddr( u_char *addrbuf );
int GetNetworks( NetTbl *ntbl );
#define SWAPWORD(a) \
		((a>>8)&0xff)|((a<<8)&0xff00)

#define	SWAPLONG(a) \
	    (((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24))
/********************************************************************************/


static void NotifySoftReset(void);

#ifdef __cplusplus
extern "C" {
#endif
void signal_hdl(int sig);
int16 getLanguageNumber_ini(int32 *nLang);
void writeOpeningImage( uint16_t width, uint16_t height, const uint8_t *logo );
int readSector( int start, int sectors, uint8_t *data );
int writeSector( int start, int sectors, const uint8_t *data );
#ifdef __cplusplus
}
#endif
HANDLE	hEventMem;
HNET	handleFins;
LPSTR	UnitName = "Fisendw_1";
#define	MAXRVSIZE	2048
#define EOS_CEF 0xda
#define EOS_PNNF 0xd8
static BYTE gbAptMode;	// APTの動作モード;

APFILEINFO	*gSysFileList;			// システムファイル一覧情報
APFILEINFO	*gCrtFileList;			// 画面ファイル一覧情報
APFILEINFO	*gCfFileList;			// CFファイル一覧情報
DIRINFO		gstSysFileListCtlInfo;	// システムファイル一覧収集情報
DIRINFO		gstCrtFileListCtlInfo;	// 画面ファイル一覧収集情報
DIRINFO		gstCfFileListCtlInfo;	// CFファイル一覧収集情報

CHAR		*gcDwnLoadFile;			// ダウンロードファイル
CHAR		*gcUpLoadFile;			// アップロードファイル
DWNLOADINFO	gstDwnLoadInfo;			// ダウンロード情報
UPLOADINFO	gstUpLoadInfo;			// アップロード情報
WORD		gwFdaLen;				// アップロード送信データサイズ
SENDPCINFO	gstSendPCInfo;			// 送信元アドレス情報

WORD		gwCrtInfoNowCnt;		// 画面情報一覧送信カウンター
WORD		gwCrtInfoNowCnt2;		// 画面情報一覧送信カウンター
static BYTE	gbUuId[16]={0,0,0,0,0,0,0,0};


static	int	gFr2_fg;					// Fr2 対応時１： 未対応０

// ローデイング状況表示のための転送バイト数管理
DWORD		g_TotalLoadingSize;			// 合計転送バイト数
DWORD		g_CurrentLoadingSize;		// 現在の転送済みバイト数

static BYTE	gbFSyubetu[MAXPATH]={APT_OS9,
								APT_OS9ADD,
								APT_RUN,
								APT_ETC,
								APT_FINSGATEWAY,
								APT_FONT,
								APT_OTHER,
								APT_DATA,
								APT_LDRMT,
								APT_PROCON,
								APT_CRTPRG,
								APT_CRTPRG2,
								APT_PROFILE,
								0xff};

static CHAR	*gcPathName[MAXPATH]={	SysDirName,
									SystemUpdateDirName,
									RunDirName,
									EtcDirName,
									FgwDirName,
									FontDirName,
									OtherDirName,
									DataDirName,
									LdrmtDirName,
									ProconDirName,
									ProjeDir,
									ProjeDir2,
									ProFileDirName,
									NULL};

static BYTE	gbSysF_Syubetu[MAXPATH]={APT_OS9,
									APT_OS9ADD,
									APT_RUN,
									APT_ETC,
									APT_FINSGATEWAY,
									APT_FONT,
									APT_OTHER,
									APT_DATA,
									APT_LDRMT,
									APT_PROCON,
									0x00,
									0x00,
									0x00,
									0xff};

// INI ファイルから抽出
int		gGoukiNo;		//

#define		DLCR7			0x10800006		/* コントロールレジスタ２ */
#define		PDTRA			0xFF800030		/* ポートデータレジスタA */
#define		FR2_NONE		0				/* FR2メモリ無し */
#define		FR2_8MB			1				/* FR2メモリ 8MB */
#define		FR2_16MB		2				/* FR2メモリ16MB */
#define		FR2_32MB		3				/* FR2メモリ32MB */
#define		FR2_UNKNOWN		0xFF			/* FR2メモリ未定義 */
#define		DS_800x600		0				/* LCD表示サイズ800x600 */
#define		DS_640x480		1				/* LCD表示サイズ640x480 */
#define		DS_320x240		2				/* LCD表示サイズ320x240 */
#define		DS_UNKNOWN		0xFF			/* LCD表示サイズ未定義 */
#define		LANC_TRUE		0				/* LANC実装 */
#define		LANC_FALSE		1				/* LANC未実装 */
#define		LANC_MISS		2				/* LANC製造ミス */
#define		LANC_UNKNOWN	0xFF			/* LANC未定義 */

char		*NSTransSection = "NSTrans";			/* INIﾌｧｲﾙ内のｾｸｼｮﾝ名	*/
char		*ProFileSection = "Profile";			/* INIﾌｧｲﾙ内のｾｸｼｮﾝ名	*/
char		*UnitIDSection = "UnitID";				/* FgwApt.iniのｾｸｼｮﾝ名 */

char		*IniFileName = "/fr0/other/NSTrans.ini";/* INIﾌｧｲﾙ名			*/
char		*AptIniFileName = "/fr0/etc/FgwAPT.ini";/* INIﾌｧｲﾙ名			*/
char		*IniSystem = "/fr0/etc/System.ini";		/* system.iniﾌｧｲﾙ名		*/
char		*IniApEtn = "/fr0/etc/ApEtn.ini";		/* ApEtn.iniﾌｧｲﾙ名		*/

BYTE	gSendData[1024];
int		glen;
WORD	gSirialNo;

stCrtInfoSDa	*gcNsIpwFile;				/* IPWテーブルファイル情報ポインタ */
WORD			gNumNsIpwFile;				/* IPWテーブルファイル数 */

/* NS Ver3 DTA */
u_int8	gdcDta = 0;

/* NS Ver4		 */
/* ﾌｧｲﾙのMAXｻｲｽﾞの可変 */
u_int32	gMaxFileSize;
u_int8	gWinDataOverMega;

/* NS Ver4 */
#define	START_SRAM_ADD		0x08000000
#define	AREA_L_START		0x08000000
#define	AREA_L_END			0x080737FF
#define	AREA_HBSAP_START	0x08073C00
#define	AREA_HBSAP_END		0x08073FFF
#define	AREA_HWSAP_START	0x08078000
#define	AREA_HWSAP_END		0x0807BFFF
#define	SRAM_AREA_SIZE		0x00080000

/* NS Ver6 */
DWORD gTotalSize;

u_int16	gQuest_Pass = 0;

// [2008/03/27][NSV8][アップロード改善][大貫]
BOOL gbPrepareFlag;		// 転送準備中画面表示フラグ
BOOL gbPrjInfo;
BOOL gbTransModeUploadFlag;	// V8.66 転送モードアップロード用にフラグを追加。

#ifdef	DEBUG
	void	DebugMain(void);
#endif

path_id		io_path_id;	/* u_int32 */
error_code io_read( void *addr, u_int32 *data, u_int32 stsz );
int main()
{
#ifdef	DEBUG
	DebugMain();
#else
	// 初期化処理
	if(AptInit()== 0)
	{
		// 正常の場合
		AptSubMain();
	}
	return 0;
#endif
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptInit()
//	機能		：	初期化処理
//	引数		：	無し
//	戻り値		：	正常：0
//				：	異常：0以外
//	解説		：
//				：
// [2008/03/27][NSV8][アップロード改善][大貫]
//-------------------------------------------------------
INT AptInit()
{
	u_int32 stat;

	FGW_STARTUP();

	// シグナル登録
	signal(SIGUSR1,signal_hdl);
	signal(SIGINT,signal_hdl);
	signal(SIGHUP,signal_hdl);
	signal(SIGABRT,signal_hdl);

	// INI ファイルより抽出
	AptIniGet();

	// INIファイル情報から種別エリアの作成
	handleFins= Fins_new(gGoukiNo,UnitName);
	if(handleFins == NULL) {
		AptEventErrSave(FINS_NEW_ERR);
		return FINS_NEW_ERR;
	}

	// 1送信データ中の転送ファイルの最大数
	gstCrtFileListCtlInfo.wSdFNumMax=(SENDDMAXLEN-sizeof(APtFileInfoFmt)) / sizeof(APFILEINFO);

	// システムデータ一覧の送信ファイルのMAX
	// パケット数の抽出
	gstSysFileListCtlInfo.wSdFNumMax=gstCrtFileListCtlInfo.wSdFNumMax;

	// CF内データ一覧の送信ファイルのMAX
	// パケット数の抽出
	gstCfFileListCtlInfo.wSdFNumMax=1;

	// ダウンロード情報の初期化
	memset(&gstDwnLoadInfo,0,sizeof(gstDwnLoadInfo));

	// アップロード情報の初期化
	memset(&gstUpLoadInfo,0,sizeof(gstUpLoadInfo));

	// 送信元アドレス情報の初期化
	memset(&gstSendPCInfo,0,sizeof(gstSendPCInfo));

	// 送信データサイズ
	gwFdaLen = SENDDMAXLEN-sizeof(APtFileInfoUpFmt)
							- sizeof(APtUpLoadDataHedSdFmt);
	gbAptMode=APTMODE_NON;
	gwCrtInfoNowCnt2=0;
	gwCrtInfoNowCnt = 0;	// 画面一覧現在送信カウンターを初期化

	gcNsIpwFile = NULL;
	gNumNsIpwFile = 0;

	if(chk_fr2_Size(&stat)== TRUE){
		if((stat==FR2_UNKNOWN) || (stat==FR2_NONE)){
			gFr2_fg= 0;
		}
		else{
			gFr2_fg= 1;
		}
	}
	else{
		gFr2_fg= 0;
	}

	// OMRON提供関数の初期処理
	/* 転送処理用ハンドル取得 */
	if((ghIPIHandle=IPIOpen()) == NULL){
		AptEventErrSave(FINS_IPIOPEN_ERR);
		Fins_delete(handleFins);
		return(FINS_IPIOPEN_ERR);
	}
	hEventMem = Em_openMemory(EVENTMEM_NAME, NULL);

	gbPrepareFlag = FALSE;
	gbPrjInfo = FALSE;
	gbTransModeUploadFlag = FALSE;	// V8.66 転送モードアップロード用フラグを初期化。

	return 0;
}

//-------------------------------------------------------
//	@@@
//	関数名		：	void  signal_hdl()
//	機能		：	シグナルハンドル処理
//	引数		：
//	戻り値		：
//	解説		：
//
//-------------------------------------------------------
void signal_hdl(int sig)
{
	int i;

	// FINS ネットワークハンドルの解放
	if(handleFins != 0){
		Fins_delete(handleFins);
	}

	// ライブラリ終了処理
	if(ghIPIHandle != 0){
		IPIClose( ghIPIHandle );
	}

	exit(0);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptIniGet()
//	機能		：	初期化処理
//	引数		：	無し
//	戻り値		：	正常:0
//	解説		：	１．
//					２．
//-------------------------------------------------------

int AptIniGet()
{
	char	EntryValue[32];					/* エントリ値			*/
	int		ValueLen ;						/* 取得したｴﾝﾄﾘ値の長さ	*/
	struct	stat	sbuf;			/*QAC*/

	// 号機番号
	ValueLen = GetPrivateProfileString(UnitIDSection, "FINSAPT", "53",
		 EntryValue, sizeof(EntryValue), AptIniFileName) ;
	gGoukiNo =	atoi(EntryValue);

	/* NS Ver4 */
	// ﾌｧｲﾙｻｲｽﾞMAX値獲得(単位:KB)
	// ﾃﾞﾌｫﾙﾄ値1441は800×600のﾋﾞｯﾄﾏｯﾌﾟのﾌｧｲﾙｻｲｽﾞ
	GetPrivateProfileString(NSTransSection, "MaxFileSize", "1441",
		 EntryValue, sizeof(EntryValue), IniFileName) ;
	// ﾌｧｲﾙｻｲｽﾞMAX値をﾊﾞｲﾄ数に変換する
	gMaxFileSize =	atoi(EntryValue) * 1000;

	// プロジェクトファイル格納ディレクトリ
	strcpy(ProjeDir,APT_CRTPRG_PATH);

	// プロジェクトファイル格納ディレクトリ
	strcpy(ProjeDir2,APT_CRTPRG_PATH2);

	// システムファイル格納ディレクトリ
	strcpy(SysDirName,APT_OS9_PATH);

	// SystemUpdateファイル格納ディレクトリ
	strcpy(SystemUpdateDirName,APT_OS9ADD_PATH);

	// RUNファイル格納ディレクトリ
	strcpy(RunDirName,APT_RUN_PATH);

	// ETCファイル格納ディレクトリ
	strcpy(EtcDirName,APT_ETC_PATH);

	// FGWファイル格納ディレクトリ
	strcpy(FgwDirName,APT_FINSGATEWAY_PATH);

	// FONTファイル格納ディレクトリ
	strcpy(FontDirName,APT_FONT_PATH);

	// OTHERファイル格納ディレクトリ
	strcpy(OtherDirName,APT_OTHER_PATH);

//NSJ
	// DATAファイル格納ディレクトリ
	strcpy(DataDirName,APT_DATA_PATH);
	_os_makdir(DataDirName,S_IREAD | S_IWRITE | S_IEXEC,S_IREAD | S_IWRITE | S_IEXEC);

	_os_makdir("/fr0/TOOL",S_IREAD | S_IWRITE | S_IEXEC,S_IREAD | S_IWRITE | S_IEXEC);
	// TOOL-LDRMTファイル格納ディレクトリ
	strcpy(LdrmtDirName,APT_LDRMT_PATH);
	_os_makdir(LdrmtDirName,S_IREAD | S_IWRITE | S_IEXEC,S_IREAD | S_IWRITE | S_IEXEC);

	// TOOL-PROCONファイル格納ディレクトリ
	strcpy(ProconDirName,APT_PROCON_PATH);
	_os_makdir(ProconDirName,S_IREAD | S_IWRITE | S_IEXEC,S_IREAD | S_IWRITE | S_IEXEC);

	// ProFileDirファイル格納ディレクトリ
	ValueLen = GetPrivateProfileString(ProFileSection, "ProfileDir", PROFILE_PATH,
		 ProFileDirName, sizeof(ProFileDirName), IniFileName) ;

  return( 0 );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	VOID AptSubMain()
//	機能		：	APTサブメイン処理
//	引数		：	無し
//	戻り値		：	無し
//	解説		：	１．
//					２．
//-------------------------------------------------------
VOID AptSubMain()
{
	FINSHEAD receiveHead;
	BYTE	rvdat[MAXRVSIZE];
	int		len;
	while(TRUE)
	{
		// V8.66 転送モードアップロード対応
		// バッファクリアを行わないと、付加情報部分にゴミデータが入っている可能性が有るため、クリア処理を追加。
		memset(rvdat,0,sizeof(rvdat));
		len = FinsRvMain(&receiveHead,rvdat);
		if( len == -1 ){
			// この時にリトライをおこなっても良いが、
			// 現在は、そのまま終了とする
			break;
		}
		AptAnalysis(&receiveHead,rvdat);
	}
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT FinsRvMain()
//	機能		：	Fins受信メイン処理
//	引数		：	OUTPUT:FINS受信ヘッダー
//				：	OUTPUT:受信データ
//	戻り値		：	受信データ長
//	解説		：
//-------------------------------------------------------

INT FinsRvMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	int len;

	len = 0;

	while(len == 0) {
		len = Fins_receiveData( handleFins, receiveHead, rvdat, MAXRVSIZE, RCV_TIMEOUT_MS);
		if(len == C_RETURN_CODE_FAILED){
			// ダウンロード・アップロード・一覧中のタイムアウトの場合、
			// 使用中の領域の解放およびステータスのリセットを行う
			// エラー情報の書込みも行う
			AptRcvTimeOut();
			len = 0;
		}
	}
	return(len);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	void  AptRcvTimeOut()
//	機能		：	受信タイムアウト時の処理
//	引数		：	無し
//	戻り値		：	無し
//	解説		：
//-------------------------------------------------------

void AptRcvTimeOut()
{
	// ダウンロード・アップロード・一覧中のタイムアウトの場合、
	// 使用中の領域の解放およびステータスのリセットを行う

	// 画面ファイル情報一覧中の場合
	if(gbAptMode == APTMODE_CRTLISTREQ) {
		if(gCrtFileList != NULL) {
			free(gCrtFileList);
			gCrtFileList=NULL;
		}
		AptEventErrSave(FINS_DIRLIST_TIMEOUT);
	}

	// システムファイル情報一覧中の場合

	if(gbAptMode == APTMODE_SYSINFOREQ) {
		if(gSysFileList != NULL) {
			free(gSysFileList);
			gSysFileList=NULL;
		}
		AptEventErrSave(FINS_DIRLIST_TIMEOUT);
	}


	// ダウンロード中の場合

	if((gbAptMode == APTMODE_DOWNLOADREQ) || (gbAptMode == APTMODE_DOWN_NEXTFILE)){
		if(gcDwnLoadFile != NULL) {
			free(gcDwnLoadFile);
			gcDwnLoadFile=NULL;
		}
		AptEventErrSave(FINS_DWNLOAD_TIMEOUT);
	}

	// アップロード中の場合

	if((gbAptMode == APTMODE_UPLOADREQ) || (gbAptMode == APTMODE_UP_NEXTFILE)){
		if(gcUpLoadFile != NULL) {
			free(gcUpLoadFile);
			gcUpLoadFile=NULL;
		}
		AptEventErrSave(FINS_UPLOAD_TIMEOUT);
	}

	// 初期状態に戻す
	gbAptMode = APTMODE_NON;
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptAnalysis()
//	機能		：	APT解析処理
//	引数		：	無し
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//
// [2008/03/27][NSV8][アップロード改善][大貫]
//-------------------------------------------------------
BOOL AptAnalysis(FINSHEAD *receiveHead,BYTE *rvdat)
{
	APtIDComFmt	*Id;

	Id= (APtIDComFmt *)rvdat;
//==============================================================================
//[NSV3 Porting] Swap the multi-byte information received
//==============================================================================
#ifdef _LINUX	
	Id->dwDpid = SWAPLONG(Id->dwDpid);
#endif/*_LINUX*/

	// コマンドIDのチェック
	if(!( (Id->bCmd1 == APTFINS_COMID1) && (Id->bCmd2 == APTFINS_COMID2))){
		// エラー処理
		// イベントメモリへ
		AptEventErrSave(FINS_DATA_IDERR);
		// Fins相手側へﾚｽﾎﾟﾝｽ通知
		return( FALSE);
	}

	// ここで処理を分ける
	if( (!gstSendPCInfo.byRcvInfoReq) ||	// 1回も受信していない時
		((gstSendPCInfo.byRcvInfoReq) &&	// 1回受信して今回も同じところからのコマンドだった時
		 (gstSendPCInfo.byNetAddr == receiveHead->finsPci.SNA) &&
		 (gstSendPCInfo.byNodeAddr == receiveHead->finsPci.SA1) &&
		 (gstSendPCInfo.byUnitAddr == receiveHead->finsPci.SA2)))
	{
		AptMode_check(Id->dwDpid);
	}

	switch(Id->dwDpid)
	{
		case	APTFINS_DPH_VERREQ:		// 識別情報の要求
				AptVerGetMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_INFOREQ	:	// A-PT問い合わせ情報の要求
				/* プロジェクトファイルはフルパス指定 */
				AptInfoGetMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_SYSINFOREQ	:	// システムファイルのファイル情報一覧
		case	APTFINS_DPH_CRTLISTREQ	:	// 画面ファイルのファイル情報一覧
					// システムデータの種別により抽出するパスを付加する
				AptSysDirInfoMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_DOWNLOADINFOREQ:	// ダウンロード属性
		case	APTFINS_DPH_DOWNLOADDATAREQ:	// ダウンロードデータ
				// 各タイプによるファイルの格納先のチェック
				AptDwnLoadMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_UPLOADINFOREQ:	// アップロード属性
		case	APTFINS_DPH_UPLOADDATAREQ:	// アップロードデータ
					// 各タイプによるファイルの格納先のチェック
				AptUpLoadMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_PRJINFOREQ:	// 本体内プロジェクト情報取得
				AptPrjInfoMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_CRTINFOREQ:	// 画面情報一覧取得
				AptCrtInfoMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_APTCRTSIZEREQ:	// 本体の画面サイズ情報
				AptCrtSizeMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_APTLANGUINFOREQ:	// 本体の言語種別情報
				AptLanguageSyuMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_APTDEVCHKREQ:	// 通信デバイスの可否
				AptDevMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_APTCHKSUMREQ:	// 通信ファイルのチェックサム
				AptChkSumMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_APTCRTFILEDELREQ:	// 画面ファイルの削除
				AptFileCrtPrjDelMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_RESETREQ:			// リセット
				AptResetMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_APTNSVERSION:		// 本体バージョン情報
				AptNsVersionMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_APTNSTYPE:			// 本体機種情報
				AptNsTypeMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_DOWNLOADINFOREQ_CF:		//	CF用ﾌｧｲﾙﾀﾞｳﾝﾛｰﾄﾞ:ﾌｧｲﾙ属性
				if(AptCheck_Cf(receiveHead,rvdat,Id->dwDpid) == TRUE){
					if(AptFreeCheck_Cf(receiveHead,rvdat) == TRUE){
						AptDwnLoadMain(receiveHead,rvdat);
					}
				}
				break;
		case	APTFINS_DPH_DOWNLOADDATAREQ_CF:		//					:ﾌｧｲﾙﾃﾞｰﾀ
				AptDwnLoadMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_UPLOADINFOREQ_CF:		//	CF用ﾌｧｲﾙｱｯﾌﾟﾛｰﾄﾞ:ﾌｧｲﾙ属性
				if(AptCheck_Cf(receiveHead,rvdat,Id->dwDpid) == TRUE){
					AptUpLoadMain(receiveHead,rvdat);
				}
				break;
		case	APTFINS_DPH_UPLOADDATAREQ_CF:		//					:ﾌｧｲﾙﾃﾞｰﾀ
				AptUpLoadMain(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_VERREQ_CF:	// CF用識別情報の要求
				AptVerGetMain_CF(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_CFINFOREQ	:			// CF用のﾌｧｲﾙ情報一覧
				AptSysDirInfoMain_CF(receiveHead,rvdat);
				break;
		case	APTFINS_DPH_APTCRTFILEDELREQ_CF	:	// CF用のﾌｧｲﾙ削除
				if(AptCheck_Cf(receiveHead,rvdat,Id->dwDpid) == TRUE){
					AptFileDelete_CF(receiveHead,rvdat);
				}
				break;
		case	APTFINS_DPH_APTCRTDIRCRLREQ_CF	:	// CF用のﾃﾞｨﾚｸﾄﾘ操作
				if(AptCheck_Cf(receiveHead,rvdat,Id->dwDpid) == TRUE){
					AptDirControl_CF(receiveHead,rvdat);
				}
				break;
		case	APTFINS_DPH_APTNSCOMMENT:			// 本体機種情報
				AptNsCommentMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_APTNSPRJVER:
				AptNsPrjVerMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_APTSECURITY:			// セキュリティ問い合わせ
				AptSecurityMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_APTPASSWORD:			// パスワード認証
				AptPasswordMain(receiveHead, rvdat);
				break;
		case	APTFINS_DPH_APTEVENTCLEAR:			// 履歴のクリア
				AptEventClearMain(receiveHead, rvdat);
				break;
		/* [NS V9] ↓*/
		case	APTFINS_DPH_EXTCOMMAND:				// 拡張コマンド
				AptExtCommand(receiveHead, rvdat);
				break;
		/* [NS V9] ↑*/
		/************************************************************************/
		/* 090114 ishihara	:ホスト情報読み出しコマンド追加のため				*/
		case	APTFINS_DPH_HOSTINFRD:				// ホスト情報読み出しコマンド
				AptHostRdCommand(receiveHead, rvdat);
				break;
		/************************************************************************/

		default:
				//エラー処理
				// イベントメモリへ
				AptEventErrSave(FINS_DATA_IDERR);
				return( FALSE);
	}
	return TRUE;
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL sendPC()
//	機能		：	送信処理
//	引数		：	FINSHEAD	*sendHead		FINS送信ヘッダー部
//				：	BYTE		*SDat			送信データ
//				：	WORD		len				送信データ長
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：	コマンドによるレスポンス送信
//-------------------------------------------------------
BOOL sendPC(FINSHEAD *sendHead,BYTE *SDat,WORD len)
{
	//送信の実行
	int	sendByte;

	sendByte = Fins_sendData( handleFins, sendHead, SDat, len);

	if(sendByte == C_RETURN_CODE_FAILED){
		return FALSE;
	}

	memset(gSendData,0,sizeof(gSendData));
	memcpy(gSendData,SDat,len);
	glen = len;

	return TRUE;
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptVerGetMain()
//	機能		：	バージョン情報の取得処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
/** AptVerGetMain()の詳細説明です。 \n
  * ・バージョン情報の取得しパソコンへ返す。\n
  * @param (FINSHEAD *receiveHead \n
  *		I: 受信ﾍｯﾀﾞ \n
  * @param BYTE *rvdat \n
  *		I: 受信ﾃﾞｰﾀ \n
  * @return BOOL \n
  *		FALSE:異常終了、TRUE:正常終了 \n
  *
  * [2008/03/27][NSV8][アップロード改善][大貫]
*/
//-------------------------------------------------------
BOOL AptVerGetMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD	stSendHead;
	APtIDComFmt	*stIDRv;
	APtIDRspFmt	stIdRsp;
	DWORD	dwStatus=0;
	WORD	wlen;
	int16	Connect;
	BYTE	hash[20];

	gQuest_Pass = 0;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		return FALSE;
	}

	// バージョン情報の取得の要求を既に受信していて、
	// 保存していた送信元情報と今回の送信元情報が異なっていたときエラーを返す
	if(gstSendPCInfo.byRcvInfoReq && !gbPrjInfo){
		if(	(gstSendPCInfo.byNetAddr != receiveHead->finsPci.SNA) ||	/*QAC*/
			(gstSendPCInfo.byNodeAddr != receiveHead->finsPci.SA1) ||
			(gstSendPCInfo.byUnitAddr != receiveHead->finsPci.SA2)){
			AptEventErrSave(FINS_INFO_NETERR);
			dwStatus = FINS_INFO_NETERR;
		}
	}

	 /* _LINUX end */
	AptEventLoadOkNgRead(&Connect);
	if( Connect == LOAD_NG ){			// 転送中のとき、
		dwStatus = FINS_INFO_NETERR;	// 転送エラーとして返す
	}

	if( ! GetProjectFileHashcode(hash) ){		// ハッシュコードあり？
		gQuest_Pass = 1;							// パスワード確認要
	}

	stIDRv = (APtIDComFmt *)rvdat;
	// データ部作成（
	stIdRsp.bCmd1 = stIDRv->bCmd1;
	stIdRsp.bCmd2 = stIDRv->bCmd2;

	// UUID 設定
	memcpy(stIdRsp.bUuid,stIDRv->bUuid,sizeof(stIdRsp.bUuid));

	// Dispatch ID 設定
	stIdRsp.dwDpid = stIDRv->dwDpid;

	// Status 設定
	stIdRsp.dwStatus = dwStatus;

	stIdRsp.bECode_h=(dwStatus >> 8);
	stIdRsp.bECode_l=dwStatus;

	// 識別キーワード設定
	wlen = (WORD)(sizeof( stIdRsp ));

	// バージョン情報の取得の要求を初めて受信したとき、送信元アドレス情報を保存する
	if((dwStatus == 0) && (!gstSendPCInfo.byRcvInfoReq)){	/*QAC*/
		gstSendPCInfo.byRcvInfoReq = 1;
		gstSendPCInfo.byNetAddr = receiveHead->finsPci.SNA;
		gstSendPCInfo.byNodeAddr = receiveHead->finsPci.SA1;
		gstSendPCInfo.byUnitAddr = receiveHead->finsPci.SA2;
		/* NS Ver3 DTA */
		/* 送信元ユニット番号が34,39の時、gdcDtaフラグを１にする */
		if( gstSendPCInfo.byUnitAddr == 34 || gstSendPCInfo.byUnitAddr == 39 ){
			gdcDta = 1;
		}else{
			gdcDta = 0;
		}
	}

	/* NS Ver3 DTA */
	if(!dwStatus){
		// %表示を0%にする   // Set the% display to 0%
		AptResetLoadingSize(0);

		// 転送準備中画面表示を有効にする  // Enable transfer display screen display
		gbPrepareFlag = TRUE;
	}

	/* V8.66転送モードアップロード用の修正
	ここで付加情報(1WORD)があるかどうかをチェックする。
	付加情報があれば(0以外)、転送モードアップロードのため、フラグを立てる。
	なお、ここで、ゴミデータが入っていると、おかしな動作をする可能性が有るため、受信バッファrvdatは受信前に必ずクリアしておくこと。 */
	BYTE*	pAdditional=rvdat+sizeof(APtIDComFmt);	// rvdatがWORD境界でない可能性が有るので、一旦、分解してWORD変数にセットします。
	WORD	wAdditional=(WORD)pAdditional[0];
	wAdditional <<= 8;
	wAdditional |= ((WORD)pAdditional[1] & 0x00FF);
	if(wAdditional != 0)
	{
		gbTransModeUploadFlag=TRUE;
	}
//==============================================================================
// [NSV3 Porting] Swap the multi-byte information received
//==============================================================================
#ifdef _LINUX
	stIdRsp.dwDpid = SWAPLONG(stIdRsp.dwDpid);
	stIdRsp.dwStatus = SWAPLONG(stIdRsp.dwStatus);
#endif/*_LINUX*/
	if( sendPC(&stSendHead, (BYTE *)&stIdRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_VER_SENDERR);
		return( FALSE);
	}

	return(TRUE);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptVerGetMain_CF()
//	機能		：	CF用バージョン情報の取得処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
/** AptVerGetMain_CF()の詳細説明です。 \n
  * ・バージョン情報の取得しパソコンへ返す(CFアクセス用)。\n
  * @param (FINSHEAD *receiveHead \n
  *		I: 受信ﾍｯﾀﾞ \n
  * @param BYTE *rvdat \n
  *		I: 受信ﾃﾞｰﾀ \n
  * @return BOOL \n
  *		FALSE:異常終了、TRUE:正常終了 \n
*/
//-------------------------------------------------------
BOOL AptVerGetMain_CF(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD	stSendHead;
	APtIDComFmt	*stIDRv;
	APtIDRspFmt	stIdRsp;
	DWORD	dwStatus=0;
	WORD	wlen;
	int16	Connect;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		return FALSE;
	}

	// バージョン情報の取得の要求を既に受信していて、
	// 保存していた送信元情報と今回の送信元情報が異なっていたときエラーを返す
	if(gstSendPCInfo.byRcvInfoReq){
		if(	(gstSendPCInfo.byNetAddr != receiveHead->finsPci.SNA) ||	/*QAC*/
			(gstSendPCInfo.byNodeAddr != receiveHead->finsPci.SA1) ||
			(gstSendPCInfo.byUnitAddr != receiveHead->finsPci.SA2)){
			AptEventErrSave(FINS_INFO_NETERR);
			dwStatus = FINS_INFO_NETERR;
		}
	}

	AptEventLoadOkNgRead(&Connect);
	if( Connect == LOAD_NG ){			// 転送中のとき、
		dwStatus = FINS_INFO_NETERR;	// 転送エラーとして返す
	}

	stIDRv = (APtIDComFmt *)rvdat;
	// データ部作成
	stIdRsp.bCmd1 = stIDRv->bCmd1;
	stIdRsp.bCmd2 = stIDRv->bCmd2;

	// UUID 設定
	memcpy(stIdRsp.bUuid,stIDRv->bUuid,sizeof(stIdRsp.bUuid));

	// Dispatch ID 設定
//==============================================================================
// [NSV3 Porting] Memory card content to show on Memory card Transfer Application
//==============================================================================
#ifdef _LINUX
	stIdRsp.dwDpid = SWAPLONG(stIDRv->dwDpid);
#else
	stIdRsp.dwDpid = stIDRv->dwDpid;
#endif/*_LINUX*/
	// Status 設定
	stIdRsp.dwStatus = dwStatus;

	stIdRsp.bECode_h=(dwStatus >> 8);
	stIdRsp.bECode_l=dwStatus;

	wlen = (WORD)(sizeof( stIdRsp ));

	///////////////////////////////////////////////////////////
	// ↓CFアクセス後の転送を許すため処理を削除する OSK 最上 //
	///////////////////////////////////////////////////////////
	// バージョン情報の取得の要求を初めて受信したとき、送信元アドレス情報を保存する
	
	// 送信元ユニット番号が34,39の時、gdcDtaフラグを１にする
	if( gstSendPCInfo.byUnitAddr == 34 || gstSendPCInfo.byUnitAddr == 39 ){
		gdcDta = 1;
	}else{
		gdcDta = 0;
	}
	
	///////////////////////////////////////////////////////////
	// ↓CFアクセス後の転送を許すため処理を削除した OSK 最上 //
	///////////////////////////////////////////////////////////

	if( sendPC(&stSendHead, (BYTE *)&stIdRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_VER_SENDERR);
		return( FALSE);
	}
	return(TRUE);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptInfoGetMain()
//	機能		：	A-PT問合わせ情報の取得処理
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL AptInfoGetMain(FINSHEAD *receiveHead,BYTE *rvdat)
{

	FINSHEAD	stSendHead;
	APtInfoFmt		*stRv;
	APtInfoRvFmt	stRsp;
	WORD	wlen;
	DWORD	dwStatus=0;
	path_id	pathid;
	INT		Capa;
	WORD	dVersion;
	BYTE	hash[20];

	if( ! GetProjectFileHashcode(hash) ){		// ハッシュコードあり？
		gQuest_Pass = 1;							// パスワード確認要
	}

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		return FALSE;
	}

	stRv = (APtInfoFmt *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = stRv->dwDpid;
	if(getVersionNumber(&dVersion) != -1){
		// Status 設定
		stRsp.dwVersion = (DWORD )dVersion;
		stRsp.dwStatus = 0;
	}else{
		stRsp.dwStatus = FINS_VERSIONTXT_GETERR;
	}

	// path ID を得る処理の追加
	if(dwStatus == 0){
		if( Capa=AptCapaInfoGet(&pathid )>= 0){
			stRsp.dwFRomCapa = Capa;
		}
		else
		{
			AptEventErrSave(FINS_INFO_GETERR);
			dwStatus = FINS_INFO_GETERR;
		}
	}
	wlen = (WORD)(sizeof( stRsp ));

	// エラーコード設定
	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
	// エラーステータスを設定する
	stRsp.dwStatus=dwStatus;
//==============================================================================
// [NSV3 Porting] Swap the multi-byte information received
//==============================================================================
#ifdef _LINUX
	stRsp.dwDpid = stRsp.dwDpid << 8;
	/* Uuid is 18 bytes in request message and 16 bytes in resp.
	 * this has affected how dwDpid is read. This 8 bit shift is  done to compensate it.
	 */
	stRsp.dwStatus = SWAPLONG(stRsp.dwStatus);
	stRsp.dwVersion = SWAPLONG(stRsp.dwVersion);
	stRsp.dwFRomCapa = SWAPLONG(stRsp.dwFRomCapa);
#endif/*_LINUX*/

	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_INFO_SENDERR);
		return( FALSE);
	}

	return( TRUE);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptPrjInfoMain()
//	機能		：	本体内プロジェクト情報の取得処理
//	引数		：	Fins 受信ヘッダー部
//				：	受信データ
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//				：	日本語プロジェクト名称対応要
//-------------------------------------------------------
BOOL AptPrjInfoMain(FINSHEAD *receiveHead,BYTE *rvdat)
{

	FINSHEAD		stSendHead;
	APtInfoFmt		*stRv;
	APtPrjInfoRvFmt	stRsp;
	WORD			wlen;
	DWORD			dwStatus=0;
	IPIPrjData		stPrj;
	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		return FALSE;
	}

	gbPrjInfo = TRUE;
	
	stRv = (APtInfoFmt *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;
	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
//===========================================================================
// [NSV3 Porting] Uuid is 18 bytes in request message and 16 bytes in resp.
// this has affected how dwDpid is read. This 8 bit shift is  done to compensate it.
//===========================================================================
#ifndef _LINUX
	stRsp.dwDpid = stRv->dwDpid;
#else
	stRsp.dwDpid =  stRv->dwDpid << 8;
#endif/*_LINUX*/

	// Status 設定
	stRsp.dwStatus = 0;

	ghPrj = AptIPIOpenPrj( ghIPIHandle );
	if ( ghPrj == NULL ){
		AptEventErrSave(FINS_IPIOPENPRJ_ERR);
		dwStatus= FINS_IPIOPENPRJ_ERR;
		goto PrjInfo_err;
	}

	// 画面タイトルの取得
	if( IPIGetPrjData(ghPrj,&stPrj)!= 0){
		AptEventErrSave(FINS_PRJ_GETERR);
		dwStatus = FINS_PRJ_GETERR;
	}else{
		strcpy(	stRsp.cTittle,stPrj.szTittle);
		//	データバージョン設定
		stRsp.dwDataVersion = stPrj.Ver;	/*QAC*/
//==============================================================================
// [NSV3 Porting] Fix for Planio 320 (when Transfer range is limited, error occured)
//==============================================================================
#ifdef _LINUX
		stRsp.dwDataVersion = SWAPLONG(stRsp.dwDataVersion);
#endif/*_LINUX*/
		//	チェックサム設定
		stRsp.wSum = (DWORD)stPrj.nSum;
//==============================================================================
// [NSV3 Porting] Fix for Planio 320 (when Transfer range is limited, error occured)
//==============================================================================
#ifdef _LINUX
		stRsp.wSum = SWAPLONG(stRsp.wSum);
#endif/*_LINUX*/
		IPIClosePrj( ghPrj );
		ghPrj = NULL;
	}
	memset(stRsp.cPrjName,0,sizeof(stRsp.cPrjName));
	if(search_ipp(ProjeDir,stRsp.cPrjName)!=TRUE){
		search_ipp(ProjeDir2,stRsp.cPrjName);
	}

PrjInfo_err:

	wlen = (WORD)(sizeof( stRsp ));

	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
	// エラーステータスを設定する
	stRsp.dwStatus=dwStatus;
//==============================================================================
// [NSV3 Porting] Fix for Planio 320 (when Transfer range is limited, error occured)
//==============================================================================
#ifdef _LINUX
	stRsp.dwStatus= SWAPLONG(stRsp.dwStatus);
#endif/*_LINUX*/
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_PRJ_SENDERR);
		return( FALSE);
	}

	return( TRUE);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptCrtInfoMain()
//	機能		：	画面情報一覧の取得処理
//	引数		：	Fins 受信ヘッダー部
//				：	受信データ
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		： 画面（プロジェクト）のファイルを取得し、ツール側に
//				： その内容をレスポンス応答する（シーケンスあり）
//-------------------------------------------------------
BOOL AptCrtInfoMain(FINSHEAD *receiveHead,BYTE *rvdat)
{

	APtFileInfoRv	*Id;
	INT	status;

	Id=(APtFileInfoRv *)rvdat;

	if( gbAptMode == APTMODE_CRTINFOREQ){	// 画面情報一覧参照シーケンス中

		if((status=AptCrtInfoSend(APTMODE_CRTINFOREQ,receiveHead,rvdat,Id->dwDpid))== SD_END){
			gbAptMode = APTMODE_NON;		// 終了
		}
		else if(status == SD_CONTINUE){
			// 分割送信の場合：修理モードの設定
			gbAptMode= APTMODE_CRTINFOREQ;
		}
		else	// エラーの場合
		{
			gbAptMode= APTMODE_NON;					// 処理モードの初期化
			gwCrtInfoNowCnt=0;						// 画面情報数現在送信ファイルカウンター
			AptEventErrSave(FINS_CRTINFO_SENDERR);	// イベントメモリーへエラーの通知
		}
	}
	else if(gbAptMode ==APTMODE_NON)			//	無し
	{
		if((status=AptCrtInfoSend(APTMODE_NON,receiveHead,rvdat,Id->dwDpid))== SD_END){
			AptDirInfoFree(gbAptMode);	//
			gbAptMode= APTMODE_NON;
			gwCrtInfoNowCnt=0;						// 画面情報数現在送信ファイルカウンター
		}
		else if(status == SD_CONTINUE){
			// 分割送信の場合：修理モードの設定
			gbAptMode= APTMODE_CRTINFOREQ;
		}
		else	// エラーの場合
		{
			gbAptMode= APTMODE_NON;				// 処理モードの初期化
			AptEventErrSave(FINS_CRTINFO_SENDERR);	// イベントメモリーへエラーの通知
			gwCrtInfoNowCnt=0;						// 画面情報数現在送信ファイルカウンター
		}
	}

   return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptCrtInfoSend()
//	機能		：	画面情報一覧送信処理
//	引数		：
//	戻り値		：
//	解説		：	画面情報一覧の取得処理からコールされ
//-------------------------------------------------------
INT	AptCrtInfoSend(BYTE	mode,FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode)
{

	FINSHEAD			stSendHead;
	APtCrtInfoRspFmt	stS;
	INT					sdMod;
	APtCrtInfoRv		*stRv;
	WORD				wlen;
	IPIPageData			PageDat;			/* 画面データ			*/
	WORD				i;
	WORD				size;
	WORD				d_cnt;
	WORD				ret;
	DWORD				dwStatus=0;
	tm			*stTime;
	F_BCD_TIME Bcdtm;
	IPIFile 	stPrjFile;
	APtFileInfoRv		*Id;

	Id=(APtFileInfoRv *)rvdat;
//==============================================================================
// [NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
	Id->wSidNo = SWAPWORD(Id->wSidNo);
#endif/*_LINUX*/

	sdMod = SD_CONTINUE;		// 送信モードを継続モードに設定する
	d_cnt = 0;

	// 送信データのクリアー
	memset(&stS,0,sizeof(APtCrtInfoRspFmt));

	dwStatus = 0;
	if(mode == APTMODE_NON){
		if(gcNsIpwFile != NULL){
			free(gcNsIpwFile);
		}
		if(ghPrj != NULL){
			IPIClosePrj(ghPrj);
			ghPrj = NULL;
		}
		gcNsIpwFile = NULL;
		gNumNsIpwFile = 0;
		ghPrj = AptIPIOpenPrj( ghIPIHandle );
		if ( ghPrj == NULL ){
			dwStatus = FINS_IPIOPENPRJ_ERR;
			goto CrtInfo_err;
		}
		gcNsIpwFile = (stCrtInfoSDa *)malloc(sizeof(stCrtInfoSDa)*4010);
		if(gcNsIpwFile == NULL){
			dwStatus = FINS_DIRLIST_CRTERR;
			goto CrtInfo_err;
		}
		memset(gcNsIpwFile,0,sizeof(stCrtInfoSDa)*4010);
	}
	d_cnt = 0;
	if(gwCrtInfoNowCnt2 == 0) {
		if(Id->wSidNo <= gNumNsIpwFile){
			stS.stDa[0].dwVersion=gcNsIpwFile[Id->wSidNo-1].dwVersion;	/* データバージョン */
			stS.stDa[0].dwPageNo=gcNsIpwFile[Id->wSidNo-1].dwPageNo;	/* 画面番号 */
																		/* 画面タイトル    */
			memcpy(stS.stDa[0].cTitle,gcNsIpwFile[Id->wSidNo-1].cTitle,sizeof(PageDat.szTittle));
			stS.stDa[0].wSum=gcNsIpwFile[Id->wSidNo-1].wSum;			/* チェックサム */
			stS.stDa[0].bPack=gcNsIpwFile[Id->wSidNo-1].bPack;			/* チェックサム */
			stS.stDa[0].bDate[0]=gcNsIpwFile[Id->wSidNo-1].bDate[0];	// 年
			stS.stDa[0].bDate[1]=gcNsIpwFile[Id->wSidNo-1].bDate[1];	// 年
			stS.stDa[0].bDate[2]=gcNsIpwFile[Id->wSidNo-1].bDate[2];	// 月
			stS.stDa[0].bDate[3]=gcNsIpwFile[Id->wSidNo-1].bDate[3];	// 日
			stS.stDa[0].bDate[4]=gcNsIpwFile[Id->wSidNo-1].bDate[4];	// 時
			stS.stDa[0].bDate[5]=gcNsIpwFile[Id->wSidNo-1].bDate[5];	// 分
			stS.stDa[0].bDate[6]=gcNsIpwFile[Id->wSidNo-1].bDate[6];	// 秒
			d_cnt ++;
		}else{
			if(mode == APTMODE_NON && Id->wSidNo == 1){	// 初回の時
				ret = IPIGetPageDataFirst(ghPrj,&PageDat);
			}
			else{
				ret = IPIGetPageDataNext(ghPrj,&PageDat );
			}
			if( ret != 0){
				d_cnt ++;
				gwCrtInfoNowCnt2=1;			//現在の送信数の初期化
				goto CrtInfo_end;
			}

//==============================================================================
// [NSV3 Porting] swap required to match data with NSV3
//==============================================================================
#ifdef _LINUX
			stS.stDa[0].dwVersion=SWAPLONG(PageDat.Ver);				/* Swap to match data with NVS3:avinash */
#else
			stS.stDa[0].dwVersion=PageDat.Ver;				/* データバージョン */
#endif/*_LINUX*/
#ifndef _LINUX
			stS.stDa[0].dwPageNo=(DWORD)PageDat.nPageNo;	/* 画面番号 */
#else
			stS.stDa[0].dwPageNo=SWAPLONG((DWORD)PageDat.nPageNo);	/* 画面番号 */
#endif
																/* 画面タイトル    */
			memcpy(stS.stDa[d_cnt].cTitle,PageDat.szTittle,sizeof(PageDat.szTittle));
			stS.stDa[0].wSum=(DWORD)PageDat.nSum;			/* チェックサム */
			stS.stDa[0].bPack=(BYTE)PageDat.nPack;			/* チェックサム */
			ret = IPIGetPageRelationFileFirst( ghPrj, &PageDat,&stPrjFile);
			stTime =localtime(&stPrjFile.tTime);
			// 時刻の取り出し
			FileTimeToBCD((WORD)(stTime->tm_year+1900),
				(WORD)(stTime->tm_mon+1),
				(WORD)stTime->tm_mday,
				(WORD)stTime->tm_hour,
				(WORD)stTime->tm_min,
				(WORD)stTime->tm_sec,
				&Bcdtm);
			// 時間の設定
			stS.stDa[0].bDate[0]=Bcdtm.bYear[0];	// 年
			stS.stDa[0].bDate[1]=Bcdtm.bYear[1];	// 年
			stS.stDa[0].bDate[2]=Bcdtm.bMth;		// 月
			stS.stDa[0].bDate[3]=Bcdtm.bDay;		// 日
			stS.stDa[0].bDate[4]=Bcdtm.bHr;			// 時
			stS.stDa[0].bDate[5]=Bcdtm.bMnt;		// 分
			stS.stDa[0].bDate[6]=Bcdtm.bSec;		// 秒
			d_cnt ++;
			memcpy(&gcNsIpwFile[gNumNsIpwFile],&stS.stDa[0],sizeof(stCrtInfoSDa));
			gNumNsIpwFile += 1;
		}
	}

CrtInfo_end:
	if(gwCrtInfoNowCnt2 !=0){
		sdMod = SD_END;				// 送信モードを終了モードに設定する
         gwCrtInfoNowCnt2 = 0;
	  	IPIClosePrj( ghPrj );
		ghPrj=NULL;
		if(gcNsIpwFile != NULL){
			free(gcNsIpwFile);
		}
		gcNsIpwFile = NULL;
		gNumNsIpwFile = 0;
		stS.wNumber = 0;		/*	格納ファイル情報数*/
	}else{
		stS.wNumber = 1;		/*	格納ファイル情報数*/
	}

CrtInfo_err:

	stRv =(APtCrtInfoRv *)rvdat;
	// 送信ヘッダーの作成
	stS.bECode_h=(dwStatus >> 8);
	stS.bECode_l=dwStatus;
	// エラーステータスを設定する
	stS.dwStatus=dwStatus;
	if(dwStatus !=0){
		sdMod =SD_END;
	}
	// 受信したシリアル番号をそのまま設定
	stS.wSno = stRv->wSno;
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		gwCrtInfoNowCnt2=0;			//現在の送信数の初期化
		sdMod = SD_END;				// 送信モードを終了モードに設定する
		return( SD_ERR );
	}

	// データ部作成
	stS.bCmd1 = RSP_CMD1;
	stS.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stS.bUuid,stRv->bUuid,sizeof(stS.bUuid));

	// Dispatch ID 設定
//===================================================================
// [NSV3 Porting] Uuid is 18 bytes in request message and 16 bytes in resp.
// this has affected how dwDpid is read. This 8 bit shift is  done to compensate it.
//===================================================================
#ifdef _LINUX	
	stS.dwDpid = stRv->dwDpid << 8;
#else
	stS.dwDpid = stRv->dwDpid;
#endif/*_LINUX*/
//==============================================================================
//[NSV3 Porting] Swap all the multi-byte information.
//==============================================================================
#ifdef _LINUX
	stS.wNumber = SWAPWORD(stS.wNumber);
#endif/*_LINUX*/
	size = (CRTINFOMAX * sizeof(stCrtInfoSDa)) - (d_cnt * sizeof(stCrtInfoSDa));
	wlen = sizeof(APtCrtInfoRspFmt) - size;
	if( sendPC(&stSendHead,(BYTE *)&stS,wlen)== FALSE){
		gwCrtInfoNowCnt2=0;			//現在の送信数の初期化
		sdMod = SD_END;				// 送信モードを終了モードに設定する
		return( SD_ERR );
	}
	return( sdMod );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptCrtSizeMain()
//	機能		：	画面サイズ情報の取得処理
//	引数		：	Fins 受信ヘッダー部
//				：	受信データ
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL AptCrtSizeMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD		stSendHead;
	APtInfoFmt		*stRv;
	APtCrtSizeRvFmt	stRsp;
	WORD			wlen;
	DWORD			dwStatus=0;
	long			lSizeX,lSizeY;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		dwStatus = FINS_DATA_HEADERERR;
		AptEventErrSave(FINS_DATA_HEADERERR);
		return FALSE;
	}
	stRv = (APtInfoFmt *)rvdat;

	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = stRv->dwDpid;

	// Status 設定
	stRsp.dwStatus = 0;

	// 画面サイズの取得
	if( AptGetPrjDispSize(&lSizeX,&lSizeY)!= 0){
		AptEventErrSave(FINS_CRTSIZE_GETERR);
		dwStatus = FINS_CRTSIZE_GETERR;
	}

	//	画面サイズX軸
	stRsp.wSizeX = (WORD)lSizeX;

	//	画面サイズY軸
	stRsp.wSizeY = (WORD)lSizeY;

	wlen = (WORD)(sizeof( stRsp ));

	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
	// エラーステータスを設定する
	stRsp.dwStatus=dwStatus;
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_CRTSIZE_SENDERR);
		return( FALSE);
	}

	return( TRUE);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptCrtSizeMain()
//	機能		：	本体言語種別情報一覧の取得処理
//	引数		：	Fins 受信ヘッダー部
//				：	受信データ
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL AptLanguageSyuMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD		stSendHead;
	APtInfoFmt		*stRv;
	APtLanguRvFmt	stRsp;
	WORD			wlen;
	DWORD			dwStatus=0;
	INT				i;
	INT				sta;
	WORD			cnt ;
	int32			nLang;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	stRv = (APtInfoFmt *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
//============================================================
// [NSV3 Porting] Uuid is 18 bytes in request message and 16 bytes in resp.
// this has affected how dwDpid is read. This 8 bit shift is  done to compensate it.
//============================================================
#ifdef _LINUX
	stRv->dwDpid = stRv->dwDpid << 8;
#endif/*_LINUX*/
	stRsp.dwDpid = stRv->dwDpid;

	// Status 設定
	stRsp.dwStatus = 0;

	cnt = 1;

	if(getLanguageNumber_ini(&nLang) != 0){	/*NS10*/
		dwStatus = FINS_VERSIONTXT_GETERR;			/*NS10*/
	}
	stRsp.languNo[0] = nLang;
	stRsp.wNumber= cnt;
	stRsp.bECode_h=(dwStatus >> 8);		/*NS10*/
	stRsp.bECode_l=dwStatus;			/*NS10*/
	stRsp.dwStatus=0;
//==============================================================================
// [NSV3 Porting] Swap all the multi-byte information.
//==============================================================================
#ifdef _LINUX
	stRsp.dwStatus = SWAPLONG(stRsp.dwStatus);
	stRsp.wNumber = SWAPWORD(stRsp.wNumber);
#endif/*_LINUX*/
Language_err:

	wlen = (WORD)(sizeof( stRsp ));

	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_LANGUAGE_SENDERR);
		return( FALSE);
	}

	return( TRUE);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptDevMain()
//	機能		：	通信デバイスの可否問合わせ処理
//	引数		：	Fins 受信ヘッダー部
//				：	受信データ
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL AptDevMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD		stSendHead;
	APtDevFmt		*stRv;
	APtDevOkRvFmt	stRsp;
	WORD			wlen;
	DWORD			dwStatus=0;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	stRv = (APtDevFmt *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = stRv->dwDpid;

	// Status 設定
	stRsp.dwStatus = 0;

	// 通信デバイスの可否のチェック処理
	if(AptDevChk(stRv)== TRUE){
		stRsp.bResult=1;
	}
	else{
		stRsp.bResult = 0;
	}
	wlen = (WORD)(sizeof( stRsp ));
	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
	// エラーステータスを設定する
	stRsp.dwStatus=dwStatus;
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE);
	}

	return( TRUE);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptDevChk()
//	機能		：	通信デバイスの可否問合わせ処理
//	引数		：	受信データ
//	戻り値		：
//	解説		：
//-------------------------------------------------------
BOOL AptDevChk(APtDevFmt *buf)
{
	u_int32 stat;

	return(chk_LANC( &stat ));
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptChkSumMain()
//	機能		：	ファイルのチェックサム処理
//	引数		：	Fins 受信ヘッダー部
//				：	受信データ
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL AptChkSumMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtFileChkSumFmt	*stRv;
	APtFileChkSumRvFmt	stRsp;
	WORD				wlen;
	DWORD				dwStatus=0;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	stRv = (APtFileChkSumFmt *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->stCom.bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = stRv->stCom.dwDpid;

	// Status 設定
	stRsp.dwStatus = 0;

	// ファイルのチェックサム処理
	if(AptChekSum(stRv->wFileType,(CHAR *)stRv->cFileName)== TRUE){
		stRsp.wSum=1;
	}
	else{
		stRsp.wSum = 0;
	}
	wlen = (WORD)(sizeof( stRsp ));
	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
	// エラーステータスを設定する
	stRsp.dwStatus=dwStatus;
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_CHKSUM_SENDERR);
		return( FALSE);
	}

	return( TRUE);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptChekSum()
//	機能		：	ファイルのチェックサム
//	引数		：	ファイル種別
//				：	ファイル名
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL AptChekSum(WORD wtype,CHAR *Fname)
{
	return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptFileChekSumMain()
//	機能		：	画面情報の削除要求
//	引数		：	Fins 受信ヘッダー部
//				：	受信データ
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL AptFileCrtPrjDelMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD		stSendHead;
	APtInfoFmt		*stRv;
	APtCrtPrjDelRvFmt	stRsp;
	WORD			wlen;
	DWORD			dwStatus=0;
	int				sta;
	FILE			*fp;
	CHAR			File_Name_Path[128];	/* add 05/06/13 iki */
	BYTE			hash[20];

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	if( gQuest_Pass ){
		if( GetProjectFileHashcode(hash) == 0 ){		// ハッシュコードあり？
			AptDwnLoadSendErr(receiveHead,rvdat,gbAptMode,FINS_DWNLOAD_SNNOERR);
			return FALSE;
		}
		gQuest_Pass = 0;
	}

	stRv = (APtInfoFmt *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = stRv->dwDpid;

	// Status 設定
	stRsp.dwStatus = 0;

	// fr1を削除するときにNSTrans.datも削除する
	memset(File_Name_Path,0,sizeof(File_Name_Path));
	sprintf(File_Name_Path,"%s/%s",PROFILE_PATH,DAT_FILE_NAME);

	if((fp = fopen(File_Name_Path,"r")) != NULL){
		fclose(fp);
//===========================================
// [NSV3 Porting] Not needed.
//===========================================
#ifndef _LINUX
//		_os_delete(File_Name_Path, S_IREAD | S_IWRITE );
#endif/*_LINUX*/
	}

	// 画面（プロジェクト）削除処理
//==================================================
// [NSV3 Porting]  Porting changes to clear /fr1
//==================================================
#ifndef _LINUX 
	sta = system("format /fr1fmt -r -v=\"\" -nv -np");
#else
	sta = system("rm -rf /fr1/*");
#endif/*_LINUX*/
	if( sta == 0){
		if( gFr2_fg==1){
//======================================================
//[NSV3 Porting]  Porting changes to clear /fr2
//======================================================
#ifndef _LINUX
			sta = system("format /fr2fmt -r -v=\"\" -nv -np");
#else
			sta = system("rm -rf /fr2/*");
#endif/*_LINUX*/
			if( sta!= 0){
				dwStatus	= FINS_CRTDEL_DELERR;
			}
		}
	}
	else{
		dwStatus	= FINS_CRTDEL_DELERR;
	}
	wlen = (WORD)(sizeof( stRsp ));

	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
	stRsp.dwStatus=dwStatus;
//==============================================================================
// [NSV3 Porting] Swap all the multi-byte information.
//==============================================================================
#ifdef _LINUX
	stRsp.dwDpid = stRsp.dwDpid << 8;
	/* Uuid is 18 bytes in request message and 16 bytes in resp.
	 * this has affected how dwDpid is read. This 8 bit shift is  done to compensate it.
	 */
	stRsp.dwStatus = SWAPLONG(stRsp.dwStatus);
#endif/*_LINUX*/
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_CRTDEL_SENDERR);
		return( FALSE);
	}

	return( TRUE);
}

BOOL AptMode_check(DWORD dwDispach)
{
	if(gbAptMode == APTMODE_CRTINFOREQ){
		if(!(dwDispach == APTFINS_DPH_CRTINFOREQ)){
			gbAptMode = APTMODE_NON;		// 終了
			if(gwCrtInfoNowCnt2 !=0){
				if(ghPrj != NULL){
					IPIClosePrj( ghPrj );
					ghPrj=NULL;
				}
			}
		}
	}
	else if(gbAptMode == APTMODE_CRTLISTREQ){
		if(!(dwDispach == APTFINS_DPH_CRTLISTREQ)){
			// 画面一覧エリア開放
			if( gCrtFileList != NULL ){
				free(gCrtFileList);
				gCrtFileList=NULL;
			}
		}
	}
	else if(gbAptMode == APTMODE_SYSINFOREQ){
		if(!(dwDispach == APTFINS_DPH_SYSINFOREQ)){
			// システム一覧エリア解放
			if( gSysFileList != NULL ){
				free(gSysFileList);
				gSysFileList=NULL;
			}
		}
	}
	else if((gbAptMode == APTMODE_DOWNLOADREQ)|| (gbAptMode == APTMODE_DOWN_NEXTFILE)){
		if(!(
			(dwDispach == APTFINS_DPH_DOWNLOADINFOREQ)||
			(dwDispach == APTFINS_DPH_DOWNLOADDATAREQ)||
			(dwDispach == APTFINS_DPH_DOWNLOADINFOREQ_CF)||
			(dwDispach == APTFINS_DPH_DOWNLOADDATAREQ_CF)
		)){
			// ダウンロードエリア解放
			memset(&gstDwnLoadInfo,0,sizeof(gstDwnLoadInfo));
			gbAptMode = APTMODE_NON;		// 終了
			if(gcDwnLoadFile != NULL) {
				free(gcDwnLoadFile);
				gcDwnLoadFile=NULL;
			}
		}
	}
	else if((gbAptMode == APTMODE_UPLOADREQ)|| (gbAptMode == APTMODE_UP_NEXTFILE)) {
		if(!(
			(dwDispach == APTFINS_DPH_UPLOADINFOREQ)||
			(dwDispach == APTFINS_DPH_UPLOADDATAREQ)||
			(dwDispach == APTFINS_DPH_UPLOADINFOREQ_CF)||
			(dwDispach == APTFINS_DPH_UPLOADDATAREQ_CF)
		)){
			// アップロードエリア解放
			memset(&gstUpLoadInfo,0,sizeof(gstUpLoadInfo));
			gbAptMode = APTMODE_NON;		// 終了
			if(gcUpLoadFile != NULL) {
				free(gcUpLoadFile);
				gcUpLoadFile=NULL;
			}
		}
	}else{			/*QAC*/
		;
	}
	return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptSysDirInfoMain()
//	機能		：	システムディレクトリー情報の取得送信処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
//[2008/05/20][V3][CB/215(メモリリーク修正)][大貫]
BOOL	AptSysDirInfoMain(FINSHEAD *receiveHead,BYTE *rvdat)
{

	APtFileInfoRv	*Id;
	INT	status;
	INT	i;				/*QAC*/
	DWORD	ret;

	Id=(APtFileInfoRv *)rvdat;

	if( (Id->wSidNo == 0) && (gbAptMode != APTMODE_NON)){
		if(gbAptMode == APTMODE_SYSINFOREQ){
			if( gSysFileList != NULL ){
				free(gSysFileList);
			}
		}
		else if(gbAptMode == APTMODE_CRTLISTREQ){
			if( gCrtFileList != NULL ){
				free(gCrtFileList);
			}
		}
		// 2000/02/25 Yokoo ステータスの初期化はメモリ解放後に行うように修正
		gbAptMode = APTMODE_NON;
	}

	gSirialNo=Id->wSidNo;
	if( (gbAptMode == APTMODE_CRTLISTREQ) || (gbAptMode == APTMODE_SYSINFOREQ)){	// 画面ファイル一覧参照シーケンス中
		if((status=AptDirInfoSend(receiveHead,rvdat,Id->dwDpid))== SD_END){
			/* NS Ver6 */
			if( gbAptMode == APTMODE_CRTLISTREQ ){
				gTotalSize = 0;
				for(i=0;i<gstCrtFileListCtlInfo.wFileNum;i++){
					gTotalSize += gCrtFileList[i].dwSize;
				}
			}else{
				gTotalSize = 0;
				for(i=0;i<gstSysFileListCtlInfo.wFileNum;i++){
					gTotalSize += gSysFileList[i].dwSize;
				}
			}
			AptDirInfoFree(gbAptMode);	//
			gbAptMode = APTMODE_NON;		// 終了
		}
		else	// エラーの場合
		{
			AptDirInfoFree(gbAptMode);				// 送信情報の解放
			gbAptMode= APTMODE_NON;					// 処理モードの初期化
			AptEventErrSave(FINS_DIRLIST_SENDERR);	// イベントメモリーへエラーの通知
		}
	}
	else if(gbAptMode ==APTMODE_NON)			//	無し
	{

		if(Id->dwDpid== APTFINS_DPH_CRTLISTREQ){

			if((ret =AptCrtDirInfoMake())==0){
				if((status=AptDirInfoSend(receiveHead,rvdat,Id->dwDpid))== SD_END){
					AptDirInfoFree(APTMODE_CRTLISTREQ);	//
					gbAptMode= APTMODE_NON;
				}
				else if(status == SD_CONTINUE){
					// 分割送信の場合：修理モードの設定
					gbAptMode= APTMODE_CRTLISTREQ;
				}
				else	// エラーの場合
				{
					AptDirInfoFree(APTMODE_CRTLISTREQ);		// 送信情報の解放
					gbAptMode= APTMODE_NON;					// 処理モードの初期化
					AptEventErrSave(FINS_DIRLIST_SENDERR);	// イベントメモリーへエラーの通知
				}
			}
			else
			{
				AptDirInfoMakeErrSend(receiveHead,rvdat,ret);
				// モードを運転モードへ
				gbAptMode= APTMODE_NON;
			}
		}
		else if(Id->dwDpid== APTFINS_DPH_SYSINFOREQ){
			// 送信データの作成を行う
			if((ret=AptSysDirInfoMake())==0){
				// 送信処理
				status=AptDirInfoSend(receiveHead,rvdat,Id->dwDpid);
				if(status == SD_END){
					// 送信データの終了 OR
					AptDirInfoFree(APTMODE_SYSINFOREQ);	//
					gbAptMode= APTMODE_NON;
				}
				else if(status == SD_CONTINUE){
					// 分割送信の場合：処理モードの設定
					gbAptMode= APTMODE_SYSINFOREQ;
				}
				else	// エラーの場合
				{
					AptDirInfoFree(APTMODE_SYSINFOREQ);		// 送信情報の解放
					gbAptMode= APTMODE_NON;					// 処理モードの初期化
					AptEventErrSave(FINS_DIRLIST_SENDERR);	// イベントメモリーへエラーの通知
				}
			}
			else{
				AptDirInfoMakeErrSend(receiveHead,rvdat,ret);
				// モードを運転モードへ
				gbAptMode= APTMODE_NON;
			}
		}

	}
	return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptSysDirInfoMain_CF()
//	機能		：	CFファイル情報の取得送信処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL	AptSysDirInfoMain_CF(FINSHEAD *receiveHead,BYTE *rvdat)
{
	APtCfInfoRv	*Id;
	INT	status;
	DWORD	ret;

	Id=(APtCfInfoRv *)rvdat;
	if( (Id->wSno == 1) && (gbAptMode != APTMODE_NON)){	// 転送途中でｼﾘｱﾙ番号が0の時
		if(gbAptMode == APTMODE_CFINFOREQ){				// CFﾌｧｲﾙ一覧取得中だった
			if( gCfFileList != NULL ){					// CFﾌｧｲﾙﾘｽﾄｱﾛｹｰﾄﾎﾟｲﾝﾀがNULL以外
				free(gCfFileList);						// ﾌﾘｰする
			}
		}
		gbAptMode = APTMODE_NON;						// CFﾌｧｲﾙ一覧転送中でなくなる
	}
//==================================================================================
// [NSV3 Porting] Memory card content to show on Memory card Transfer Application
//==================================================================================
#ifdef _LINUX
	Id->wSno=SWAPWORD(Id->wSno);
#endif/*_LINUX*/
	gSirialNo=Id->wSno;
	if( gbAptMode == APTMODE_CFINFOREQ ){				// CFﾌｧｲﾙ一覧転送中
		// CFﾌｧｲﾙ一覧転送
		if((status=AptDirInfoSend_CF(receiveHead,rvdat,Id->stCom.dwDpid))== SD_END){
			if( gCfFileList != NULL ){	// 一覧の最後だったらCFﾌｧｲﾙﾘｽﾄｱﾛｹｰﾄｴﾘｱをﾌﾘｰする
				free(gCfFileList);
				gCfFileList=NULL;
			}
			gbAptMode = APTMODE_NON;	// 終了
		}
		else if(status == SD_CONTINUE){
			;
		}
		else	// エラーの場合
		{
			gbAptMode= APTMODE_NON;		// 処理モードの初期化
			if( gCfFileList != NULL ){	// 一覧の最後だったらCFﾌｧｲﾙﾘｽﾄｱﾛｹｰﾄｴﾘｱをﾌﾘｰする
				free(gCfFileList);
				gCfFileList=NULL;
			}
			AptEventErrSave(FINS_DIRLIST_SENDERR);	// イベントメモリーへエラーの通知
		}
	}
	else if(gbAptMode ==APTMODE_NON)			// 転送中でない時
	{
		if(AptCheck_Cf(receiveHead,rvdat,APTFINS_DPH_CFINFOREQ) == FALSE){
			gbAptMode= APTMODE_NON;
			return( TRUE );
		}
		// 送信データの作成を行う
		if((ret=AptCfDirInfoMake())==0){
			// 送信処理
			status=AptDirInfoSend_CF(receiveHead,rvdat,Id->stCom.dwDpid);
			if(status == SD_END){
				// 送信データの終了 OR
				if( gCfFileList != NULL ){	// 一覧の最後だったらCFﾌｧｲﾙﾘｽﾄｱﾛｹｰﾄｴﾘｱをﾌﾘｰする
					free(gCfFileList);
					gCfFileList=NULL;
				}
				gbAptMode= APTMODE_NON;
			}
			else if(status == SD_CONTINUE){
				// 分割送信の場合：処理モードの設定
				gbAptMode= APTMODE_CFINFOREQ;
			}
			else	// エラーの場合
			{
				gbAptMode= APTMODE_NON;				// 処理モードの初期化
				if( gCfFileList != NULL ){	// 一覧の最後だったらCFﾌｧｲﾙﾘｽﾄｱﾛｹｰﾄｴﾘｱをﾌﾘｰする
					free(gCfFileList);
					gCfFileList=NULL;
				}
				AptEventErrSave(FINS_DIRLIST_SENDERR);	// イベントメモリーへエラーの通知
			}
		}
		else{
			AptDirInfoMakeErrSend(receiveHead,rvdat,ret);
			// モードを運転モードへ
			gbAptMode= APTMODE_NON;
		}
	}
	return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	DWORD AptSysDirInfoMake()
//	機能		：	システムディレクトリー情報の取得送信処理
//	引数		：
//	戻り値		：
//	解説		：
//-------------------------------------------------------
DWORD AptSysDirInfoMake()
{
	INT			i;
	WORD		wFile_num;
	WORD		wFile_Sum;
	WORD		offset;
	WORD		num;
	//	  一覧ファイル数の抽出
	char		bNSJ;

	gstSysFileListCtlInfo.wFileNum=0;	//ファイル総数の初期化
	gstSysFileListCtlInfo.wNo=0;			// 現在の送信数の初期化
	i=0;
	wFile_Sum = 0;
	do{
		if( gbSysF_Syubetu[i] == 0xff ){		// 検索対象パス終了
			break;
		}
		else if(gbSysF_Syubetu[i] == 0x00 ){
			i++;
			continue;
		}

		if((wFile_num =AptDirFileNum(gbSysF_Syubetu[i]))== -1){
			// データ数抽出エラー
			//	エラー送信
			AptEventErrSave(FINS_DIRLIST_SYSERR);
			return FINS_DIRLIST_SYSERR;
		}
		fflush(stdout);
		i++;
		wFile_Sum +=wFile_num;
	}while(TRUE);

	gstSysFileListCtlInfo.wFileNum = wFile_Sum;	// ファイル数を設定
	// 情報のアロケーション
	if((gSysFileList = (APFILEINFO *)malloc(wFile_Sum * sizeof(APFILEINFO)))==NULL){
		// エラーの処理
		AptEventErrSave(FINS_DIRLIST_SYSERR);
		return( FINS_DIRLIST_SYSERR );
	}

	// ディレクトリ情報を得る
	offset=0;
	i=0;
	do{
		if( gbSysF_Syubetu[i] == 0xff ){		// 検索対象パス終了
			break;
		}
		else if( gbSysF_Syubetu[i] == 0x00 ){
			i++;
			continue;
		}

		if((num=AptDirInfoGet(gstSysFileListCtlInfo.wFileNum,gbSysF_Syubetu[i],(gSysFileList+offset)))== -1){
			// エラーの処理
		}

		offset +=num;
		i++;
	}while(TRUE);
	return( 0 );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	DWORD AptCfDirInfoMake()
//	機能		：	CF内ﾌｧｲﾙ情報の取得送信処理
//	引数		：
//	戻り値		：
//	解説		：
//-------------------------------------------------------
DWORD AptCfDirInfoMake()
{

	WORD		wFile_num;
	WORD		wFile_Sum;
	WORD		offset;
	WORD		num;
	gstCfFileListCtlInfo.wFileNum=0;		//ファイル総数の初期化
	gstCfFileListCtlInfo.wNo=0;			// 現在の送信数の初期化
	wFile_Sum = 0;

	if((wFile_num =AptDirFileNum_CF())== -1){
		// データ数抽出エラー
		//	エラー送信
		AptEventErrSave(FINS_NOCF);
		return FINS_NOCF;
	}
	wFile_Sum +=wFile_num;

	gstCfFileListCtlInfo.wFileNum = wFile_Sum;	// ファイル数を設定
	if(wFile_Sum == 0){
		return( 0 );
	}
	if((gCfFileList = (APFILEINFO *)malloc(wFile_Sum * sizeof(APFILEINFO)))==NULL){
		// エラーの処理
		AptEventErrSave(FINS_DIRLIST_SYSERR);
		return( FINS_DIRLIST_SYSERR );
	}

	// ディレクトリ情報を得る
	if((num=AptDirInfoGet_CF(gstCfFileListCtlInfo.wFileNum,gCfFileList))== -1){
		// エラーの処理
		//	エラー送信
		AptEventErrSave(FINS_NOCF);
		return FINS_NOCF;
	}
	return( 0 );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	DWORD AptCrtDirInfoMake()
//	機能		：	画面ディレクトリー情報の取得送信処理
//	引数		：
//	戻り値		：
//	解説		：
//-------------------------------------------------------
DWORD AptCrtDirInfoMake()
{
	INT			i;
	INT			File_num1,File_num2,File_num3;
	INT			File_Sum;
	INT			num;
	//	  一覧ファイル数の抽出

	gstCrtFileListCtlInfo.wFileNum=0;	//ファイル総数の初期化
	gstCrtFileListCtlInfo.wNo=0;			// 現在の送信数の初期化

	i=0;
	File_Sum = 0;
	File_num1 = 0;

	if((File_num1 =AptDirFileNum(APT_CRTPRG))== -1){
		AptEventErrSave(FINS_DIRLIST_CRTERR);
		return( FINS_DIRLIST_CRTERR );
	}
	File_Sum =File_num1;

	File_num2=0;
	if(gFr2_fg == 1){
		if((File_num2 =AptDirFileNum(APT_CRTPRG2))== -1){
			AptEventErrSave(FINS_DIRLIST_CRTERR);
			return( FINS_DIRLIST_CRTERR );
		}
		File_Sum +=File_num2;
	}
	File_num3=0;
	if((File_num3 =AptDirFileNum(APT_PROFILE))== -1){
		AptEventErrSave(FINS_DIRLIST_CRTERR);
		return( FINS_DIRLIST_CRTERR );
	}
	File_Sum +=File_num3;

	gstCrtFileListCtlInfo.wFileNum = (WORD)File_Sum;	// ファイル数を設定
	// 情報のアロケーション
	if((gCrtFileList = (APFILEINFO *)malloc(File_Sum * sizeof(APFILEINFO)))==NULL){
		// エラーの処理
		AptEventErrSave(FINS_DIRLIST_CRTERR);
		return( FINS_DIRLIST_CRTERR );
	}

	if((num=AptDirInfoGet((WORD)File_num1,APT_CRTPRG,(gCrtFileList)))== -1){
		// エラーの処理
		AptEventErrSave(FINS_DIRLIST_CRTERR);
		return( FINS_DIRLIST_CRTERR );
	}
	if(gFr2_fg == 1){
		// Fr2対象の場合
		if((num=AptDirInfoGet((WORD)File_num2,APT_CRTPRG2,(gCrtFileList+File_num1)))== -1){
			// エラーの処理
			AptEventErrSave(FINS_DIRLIST_CRTERR);
			return( FINS_DIRLIST_CRTERR );
		}
	}
	if((num=AptDirInfoGet((WORD)File_num3,APT_PROFILE,(gCrtFileList+File_num1+File_num2)))== -1){
		// エラーの処理
		AptEventErrSave(FINS_DIRLIST_CRTERR);
		return( FINS_DIRLIST_CRTERR );
	}
	return( 0 );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDirInfoSend()
//	機能		：	ディレクトリー情報の取得送信処理
//	引数		：
//	戻り値		：
//-------------------------------------------------------
/**
* @todo 1. 2004.10.16 [NSV6.03]一覧表示でﾀｲﾑｱｳﾄが発生するため、不要な処理を削除しﾊﾟﾌｫｰﾏﾝｽを改善する
*/
INT	AptDirInfoSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode)
{
	FINSHEAD		stSendHead;
	APtFileInfoSdFmt	stFileDirInfoSDat;
	DIRINFO	*dt;
	INT	sdMod;
	APtFileInfoRv	*stRv;
	WORD	StNo;
	WORD	Num;
	WORD	wlen;

	sdMod = SD_CONTINUE;		// 送信モードを分割ありに初期化する

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( SD_ERR );
	}

	// 送信データのクリアー
	memset(&stFileDirInfoSDat,0,sizeof(APtFileInfoSdFmt));

	// データ部作成
	stFileDirInfoSDat.stCom.bCmd1 = RSP_CMD1;
	stFileDirInfoSDat.stCom.bCmd2 = RSP_CMD2;

	stRv =(APtFileInfoRv *)rvdat;
	// Dispatch ID 設定
	stFileDirInfoSDat.stCom.dwDpid = stRv->dwDpid;

	// UUID 設定
	memcpy(stFileDirInfoSDat.stCom.bUuid,stRv->bUuid,sizeof(stFileDirInfoSDat.stCom.bUuid));

	// Status 設定
	stFileDirInfoSDat.stCom.dwStatus = 0;

	// 受信したシリアル番号をそのまま設定
	stFileDirInfoSDat.stCom.wSidNo = stRv->wSidNo;

	stFileDirInfoSDat.stCom.bECode_h=0x00;
	stFileDirInfoSDat.stCom.bECode_l=0x00;

	if(wMode == APTFINS_DPH_CRTLISTREQ){
		dt = &gstCrtFileListCtlInfo;		/*QAC*/
	}
	else{
		dt = &gstSysFileListCtlInfo;		/*QAC*/
	}
	// パケット数の抽出

	dt->wNo = (gSirialNo-1) * dt->wSdFNumMax;
	if(dt->wSdFNumMax >= (dt->wFileNum - dt->wNo)){
		StNo = dt->wNo;						// 先頭データ番号(0から）
		Num = (dt->wFileNum - dt->wNo);		//送信件数
		sdMod = SD_CONTINUE;				// 送信モードを終了モードに設定する
	}
	else
	{
		StNo = dt->wNo;						// 先頭データ番号(0から）
		Num =	dt->wSdFNumMax;				//送信件数
		sdMod = SD_CONTINUE;
	}
	if( dt->wFileNum <= dt->wNo){
		Num =	0;							//送信件数0として終了
		sdMod = SD_END;						// 送信モードを終了モードに設定する
	}

	// 送信データ件数の設定
	stFileDirInfoSDat.stCom.wNumber=Num;

	// todo 1. 以下処理追加
	APFILEINFO *pDirList;
	if( wMode == APTFINS_DPH_CRTLISTREQ ){	// 画面データの時
		pDirList = (APFILEINFO*)(gCrtFileList+StNo);
	}else{									// システムの時
		pDirList = (APFILEINFO*)(gSysFileList+StNo);
	}
	if( !pDirList ) {
		Num =	0;							//送信件数0として終了
		sdMod = SD_END;						// 送信モードを終了モードに設定する
	}

	for(int i=0;i<Num;i++,pDirList++){
		struct	stat	sbuf;
		struct tm  *time_write;
		CHAR	name[128];
		F_BCD_TIME Bcdtm;
		memset(name,0,sizeof(name));
		switch( pDirList->bFSyubetu ){
			case APT_OS9:
			sprintf(name,"%s/%s",SysDirName,pDirList->Fname);
			break;
			case APT_OS9ADD:
			sprintf(name,"%s/%s",SystemUpdateDirName,pDirList->Fname);
			break;
			case APT_RUN:
			sprintf(name,"%s/%s",RunDirName,pDirList->Fname);
			break;
			case APT_ETC:
			sprintf(name,"%s/%s",EtcDirName,pDirList->Fname);
			break;
			case APT_FINSGATEWAY:
			sprintf(name,"%s/%s",FgwDirName,pDirList->Fname);
			break;
			case APT_FONT:
			sprintf(name,"%s/%s",FontDirName,pDirList->Fname);
			break;
			case APT_OTHER:
			sprintf(name,"%s/%s",OtherDirName,pDirList->Fname);
			break;
			case APT_DATA:
			sprintf(name,"%s/%s",DataDirName,pDirList->Fname);
			break;
			case APT_LDRMT:
			sprintf(name,"%s/%s",LdrmtDirName,pDirList->Fname);
			break;
			case APT_PROCON:
			sprintf(name,"%s/%s",ProconDirName,pDirList->Fname);
			break;
			case APT_CRTPRG:
			sprintf(name,"%s/%s",ProjeDir,pDirList->Fname);
			break;
			case APT_CRTPRG2:
			sprintf(name,"%s/%s",ProjeDir2,pDirList->Fname);
			break;
			case APT_PROFILE:
			sprintf(name,"%s/%s",ProFileDirName,pDirList->Fname);
			break;
			default:
			sprintf(name,"%s",pDirList->Fname);
			break;
		}
		stat(name,&sbuf);
		// ファイルサイズの設定
		pDirList->dwSize = sbuf.st_size;
		// 時刻のお取り出し
		time_write =localtime( &sbuf.st_mtime );
		FileTimeToBCD((WORD)(time_write->tm_year+1900),
						(WORD)(time_write->tm_mon+1),
						(WORD)time_write->tm_mday,
						(WORD)time_write->tm_hour,
						(WORD)time_write->tm_min,
						(WORD)time_write->tm_sec,
						&Bcdtm);
		// 時間の設定
		pDirList->bDate[0]=Bcdtm.bYear[0];	// 年
		pDirList->bDate[1]=Bcdtm.bYear[1];	// 年
		pDirList->bDate[2]=Bcdtm.bMth;		// 月
		pDirList->bDate[3]=Bcdtm.bDay;		// 日
		pDirList->bDate[4]=Bcdtm.bHr;		// 時
		pDirList->bDate[5]=Bcdtm.bMnt;		// 分
		pDirList->bDate[6]=Bcdtm.bSec;		// 秒
	}

	// 送信データ・データ部の設定
	if(wMode == APTFINS_DPH_CRTLISTREQ){
		memcpy(stFileDirInfoSDat.bDat,(CHAR *)(gCrtFileList+StNo),sizeof(APFILEINFO)*Num);
	}
	else
	{
		if ( Num != 0) {								//	送信データがある時のみデータコピー
			memcpy(stFileDirInfoSDat.bDat,(CHAR *)(gSysFileList+StNo),sizeof(APFILEINFO)*Num);
		}
	}

	wlen = sizeof(APtFileInfoFmt) +sizeof(APFILEINFO)*Num;
	if( sendPC(&stSendHead,(BYTE *)&stFileDirInfoSDat,wlen)== FALSE){
		return( SD_ERR );
	}
	dt->wNo += Num;

	return( sdMod );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDirInfoSend_CF()
//	機能		：	CF内ディレクトリー情報の取得送信処理
//	引数		：
//	戻り値		：
//-------------------------------------------------------
/**
* @todo 1. 2004.09.15 [NSV6.02]CF一覧表示でﾀｲﾑｱｳﾄが発生するため、不要な処理を削除しﾊﾟﾌｫｰﾏﾝｽを改善する(ILC)
*/
INT	AptDirInfoSend_CF(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode)
{

	FINSHEAD		stSendHead;
	APtCfInfoRspFmt	stFileDirInfoSDat;
	DIRINFO	*dt;
	INT	sdMod;
	APtCfInfoRv	*stRv;
	WORD	StNo;
	WORD	Num;
	WORD	wlen;

	sdMod = SD_CONTINUE;		// 送信モードを分割ありに初期化する

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( SD_ERR );
	}

	// 送信データのクリアー
	memset(&stFileDirInfoSDat,0,sizeof(APtCfInfoRspFmt));

	// データ部作成
	stFileDirInfoSDat.bCmd1 = RSP_CMD1;
	stFileDirInfoSDat.bCmd2 = RSP_CMD2;

	stRv =(APtCfInfoRv *)rvdat;
	// Dispatch ID 設定
//==================================================================================
// [NSV3 Porting] Memory card content to show on Memory card Transfer Application
//==================================================================================
#ifdef _LINUX
	stFileDirInfoSDat.dwDpid = SWAPLONG(stRv->stCom.dwDpid);
#else
	stFileDirInfoSDat.dwDpid = stRv->stCom.dwDpid;
#endif/*_LINUX*/
	// UUID 設定
	memcpy(stFileDirInfoSDat.bUuid,stRv->stCom.bUuid,sizeof(stFileDirInfoSDat.bUuid));

	// Status 設定
	stFileDirInfoSDat.dwStatus = 0;

	// 受信したシリアル番号をそのまま設定
//==================================================================
// [NSV3 Porting] Memory card content show on Application
//==================================================================
#ifdef _LINUX
	stFileDirInfoSDat.wSno = SWAPWORD(stRv->wSno);
#else
	stFileDirInfoSDat.wSno = stRv->wSno;
#endif/*_LINUX*/
	stFileDirInfoSDat.bECode_h=0x00;
	stFileDirInfoSDat.bECode_l=0x00;

	dt = &gstCfFileListCtlInfo;

	// パケット数の抽出
	dt->wNo = (gSirialNo-1) * dt->wSdFNumMax;
	if(dt->wSdFNumMax >= (dt->wFileNum - dt->wNo)){
		StNo = dt->wNo;						// 先頭データ番号(0から）
		Num = (dt->wFileNum - dt->wNo);		//送信件数
		sdMod = SD_CONTINUE;				// 送信モードを終了モードに設定する
	}
	else
	{
		StNo = dt->wNo;						// 先頭データ番号(0から）
		Num =	dt->wSdFNumMax;				//送信件数
		sdMod = SD_CONTINUE;
	}
	if( dt->wFileNum <= dt->wNo){			// todo 1. 条件変更 mod by ILC
		Num =	0;							//送信件数0として終了
		sdMod = SD_END;						// 送信モードを終了モードに設定する
	}
	// 最終送信データのファイル情報数の抽出

	// 送信データ件数の設定
	stFileDirInfoSDat.wNumber=Num;
//==================================================================
// [NSV3 Porting] Memory card content show on Application
//==================================================================
#ifdef _LINUX
	stFileDirInfoSDat.wNumber =  SWAPWORD(stFileDirInfoSDat.wNumber);
#endif/*_LINUX*/

	// todo 1. 以下処理追加 mod by ILC
	APFILEINFO *pDirList= (APFILEINFO*)(gCfFileList+StNo);
	if( !pDirList ) {
		Num =	0;							//送信件数0として終了
		sdMod = SD_END;						// 送信モードを終了モードに設定する
	}
	for(int i=0;i<Num;i++){
		struct	stat	sbuf;
		struct tm  *time_write;
		CHAR	name[128];
		F_BCD_TIME Bcdtm;
		pDirList += i;
		memset(name,0,sizeof(name));
		sprintf(name,"%s%s",CfCurrentDir,pDirList->Fname);
		stat(name,&sbuf);
		if( (S_IFDIR  & sbuf.st_mode) ==S_IFDIR)
		{
			pDirList->bFSyubetu = APT_CFDIR;
		}else{
			pDirList->bFSyubetu = APT_CFFILE;
		}
		// ファイルサイズの設定
		pDirList->dwSize = sbuf.st_size;
//====================================================
//[NSV3 Porting] Resolved Planio #705
//Applied swap to size of each file in order to display proper size of files
//in Memory Card Transfer Tool
//====================================================
#ifdef _LINUX
		pDirList->dwSize = SWAPLONG(pDirList->dwSize);
#endif/*_LINUX*/
		// 時刻のお取り出し
		time_write =localtime( &sbuf.st_mtime );
		FileTimeToBCD((WORD)(time_write->tm_year+1900),
						(WORD)(time_write->tm_mon+1),
						(WORD)time_write->tm_mday,
						(WORD)time_write->tm_hour,
						(WORD)time_write->tm_min,
						(WORD)time_write->tm_sec,
						&Bcdtm);
		// 時間の設定
		pDirList->bDate[0]=Bcdtm.bYear[0];	// 年
		pDirList->bDate[1]=Bcdtm.bYear[1];	// 年
		pDirList->bDate[2]=Bcdtm.bMth;		// 月
		pDirList->bDate[3]=Bcdtm.bDay;		// 日
		pDirList->bDate[4]=Bcdtm.bHr;		// 時
		pDirList->bDate[5]=Bcdtm.bMnt;		// 分
		pDirList->bDate[6]=Bcdtm.bSec;		// 秒
	}
	
	// 送信データ・データ部の設定
	memcpy(stFileDirInfoSDat.Data,(CHAR *)(gCfFileList+StNo),sizeof(APFILEINFO)*Num);

	wlen = sizeof(APtCfInfoRspFmt);
	if( sendPC(&stSendHead,(BYTE *)&stFileDirInfoSDat,wlen)== FALSE){
		return( SD_ERR );
	}
	dt->wNo += Num;

	return( sdMod );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDirInfoMakeErrSend()
//	機能		：	ディレクトリー情報エラー送信処理
//	引数		：
//	戻り値		：
//	解説		：
//-------------------------------------------------------
INT	AptDirInfoMakeErrSend(FINSHEAD *receiveHead,BYTE *rvdat,DWORD dwStatus)
{
	FINSHEAD		stSendHead;
	APtFileInfoSdFmt	stFileDirInfoSDat;
	APtFileInfoRv	*stRv;
	WORD	Num;
	WORD	wlen;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( -1 );
	}

	// 送信データのクリアー
	memset(&stFileDirInfoSDat,0,sizeof(APtFileInfoSdFmt));

	// データ部作成
	stFileDirInfoSDat.stCom.bCmd1 = RSP_CMD1;
	stFileDirInfoSDat.stCom.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stFileDirInfoSDat.stCom.bUuid,gbUuId,sizeof(stFileDirInfoSDat.stCom.bUuid));

	stRv =(APtFileInfoRv *)rvdat;
	// Dispatch ID 設定
	stFileDirInfoSDat.stCom.dwDpid = stRv->dwDpid;

	// UUID 設定
	memcpy(stFileDirInfoSDat.stCom.bUuid,stRv->bUuid,
			sizeof(stFileDirInfoSDat.stCom.bUuid));

	// Status 設定
	stFileDirInfoSDat.stCom.dwStatus = dwStatus;

	// 受信したシリアル番号をそのまま設定
	stFileDirInfoSDat.stCom.wSidNo = stRv->wSidNo;

	stFileDirInfoSDat.stCom.bECode_h=(dwStatus >> 8);
	stFileDirInfoSDat.stCom.bECode_l=dwStatus;

	// 送信データ件数の設定
	stFileDirInfoSDat.stCom.wNumber=Num;

	// 送信データ・データ部の設定
	Num =0;

	wlen = sizeof(APtFileInfoFmt) +sizeof(APFILEINFO)*Num;
	if( sendPC(&stSendHead,(BYTE *)&stFileDirInfoSDat,wlen)== FALSE){
		return( -1 );
	}

	return(0);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDirInfoGet_CF()
//	機能		：	ディレクトリー情報の取得処理
//	引数		：
//	戻り値		：
//	解説		：
//-------------------------------------------------------
/**
* @todo 1. 2004.09.15 [NSV6.02]CF一覧表示でﾀｲﾑｱｳﾄが発生するため、不要な処理を削除しﾊﾟﾌｫｰﾏﾝｽを改善する(ILC)
*/
INT AptDirInfoGet_CF(WORD wFileMaxNum,APFILEINFO *DirList)
{
	DIR	*dp;
	struct dirent	*dir;
	struct	stat	sbuf;
	CHAR	name[128];
	F_BCD_TIME Bcdtm;
	int	f_cnt=0;
	int i;
	int	sta,no;

	f_cnt = 0;
	// ディレクトリ情報をOpenする
	memcpy(name,CfCurrentDir,128);
	no = strlen(name);
	if( name[no-1] == '/'){
		name[no-1] = '\0';
	}
	if((dp=opendir(name))==NULL){
		return -1;
	}
	
	// 対象となるディレクトリ情報のファイル情報を得る
	while((dir = readdir(dp))!=NULL){
		if( (!strcmp(".",dir->d_name)) || (!strcmp("..",dir->d_name)) )	//ｶﾚﾝﾄor上位ﾃﾞｨﾚｸﾄﾘはｶｳﾝﾄしない
		{
			continue;
		}
		struct tm  *time_write;
		if( wFileMaxNum <= f_cnt ){
			break;
		}
		// 情報をストアーする
		// todo 1. ここで情報取得やめてAptDirInfoSend_CF関数で行うように変更 mod by ILC
		
		// ファイル名を設定
		strcpy(DirList->Fname,dir->d_name);
		// todo 1. ここで情報取得やめてAptDirInfoSend_CF関数で行うように変更 mod by ILC
		
		DirList ++;	// ポインターをインクリメント
		f_cnt ++;
	}

	// ディレクトリ情報をCloseする
	closedir(dp);
	return f_cnt;
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDirInfoGet()
//	機能		：	ディレクトリー情報の取得処理
//	引数		：
//	戻り値		：
//	解説		：
//-------------------------------------------------------
/**
* @todo 1. 2004.10.16 [NSV6.03]一覧表示でﾀｲﾑｱｳﾄが発生するため、不要な処理を削除しﾊﾟﾌｫｰﾏﾝｽを改善する
* @todo 2. [NS V8.66]転送モードアップロードに対応するため、フォルダ内のファイルサイズを計算するように変更。
* @todo 3. [NS V8.92]ファイルサイズの取得に時間がかかってタイムアウトする場合があるため、処理を高速化。
*/
INT	AptDirInfoGet(WORD wFileMaxNum,BYTE bPathNum,APFILEINFO *DirList)
{
	DIR	*dp;
	struct dirent	*dir;
	struct	stat	sbuf;
	CHAR	name[128];
	F_BCD_TIME Bcdtm;
	int	f_cnt=0;
	int i;
	int	sta,no;

	f_cnt = 0;

	for(i=0;i<MAXPATH;i++){
		if( bPathNum == gbFSyubetu[i]){
			no = i;
			sta = 1;
			break;
		}
	}

	if( sta == 0){
		return( -1 );
	}

	// ディレクトリ情報をOpenする
	if((dp=opendir(gcPathName[no]))==NULL){
		return -1;
	}
	// Openできたらdirent情報を一つずつ、読み出す。
	// もともとはopendirとreaddirを使用していたが、これだとファイル1個1個についてstatで情報を読み出す必要があり、時間がかかってしまう。
	// その結果、SPMAの場合等、タイムアウトを変更できないところでタイムアウトが発生してしまい、アップロードができない不具合が発生した。
	// なお、NTリンク経由のSPMAの場合、D0(B0)トークンに対して20回応答を返せないと、タイムアウトとなってしまう。
	// 時間としては約10秒以上、応答なしの場合、タイムアウトとなる。

	while((dir = readdir(dp))!=NULL){

		struct tm  *time_write;
		if( wFileMaxNum < f_cnt ){
		// Dirent情報からファイル情報を読み出す。
			break;
		}
		if( (!strcmp(".",dir->d_name)) || (!strcmp("..",dir->d_name)) ){	//ｶﾚﾝﾄor上位ﾃﾞｨﾚｸﾄﾘはｶｳﾝﾄしない
			continue;
		}
		// iniファイルかどうかをチェックし、iniファイルならカウントしない。
		if(( bPathNum==APT_PROFILE)&&
		(chk_ini(dir->d_name,strlen(dir->d_name))==FALSE)){
			continue;
		}
		// 指定個数分ファイルを読み出したか確認する。(wFileMaxNumには「.」や「..」やiniファイルはカウントされていないため、この位置でチェックするべき。)
		// ファイル名をセット
		strcpy(DirList->Fname,dir->d_name);
		// ファイルサイズをセット
		DirList->dwSize=sbuf.st_size;
		// フォルダ情報を格納する。AptDirInfoSendで再度変換する。
		DirList->bFSyubetu=gbFSyubetu[no];
		DirList ++;	// ポインターをインクリメント
		f_cnt ++;	// ファイルカウンタインクリメント
	}

	// ディレクトリ情報をCloseする
	closedir(dp);

	return f_cnt;
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDirInfoGet()
//	機能		：	ディレクトリー内のファイル数の抽出処理
//	引数		：	無し
//	戻り値		：	正常 ： データ長
//				：	異常 ：-1
//	解説		：
//-------------------------------------------------------
INT AptDirFileNum(BYTE pathnum)
{

	DIR				*dp;
	struct dirent	*dir;
	struct	stat	sbuf;
	INT				f_cnt=0;
	INT				sta;
	INT				i;
	INT				no;
	size_t			fname_len;										//	add:hirakui[APT3]

	sta = 0;
	for(i=0;i<MAXPATH;i++){
		if( pathnum == gbFSyubetu[i]){
			no = i;
			sta = 1;
			break;
		}
	}
	if( sta == 0){
		return( 0 );
	}
	// ディレクトリ情報をOpenする
	if((dp=opendir(gcPathName[no]))==NULL){
		return 0;
	}
	while((dir = readdir(dp))!=NULL){
		CHAR	name[128];
		// 情報をストアーする
		memset(name,0,sizeof(name));
		sprintf(name,"%s/%s",gcPathName[no],dir->d_name);
		if( (!strcmp(".",dir->d_name)) || (!strcmp("..",dir->d_name)) )	//ｶﾚﾝﾄor上位ﾃﾞｨﾚｸﾄﾘはｶｳﾝﾄしない
		{
			continue;
		}
		else
		{
			fname_len = strlen(dir->d_name);
			if ( fname_len > MAX_FILENAME_SIZE ) {
				//	ありえないので無視(仮に見つけても無関係のファイル)
				continue;
			}
			if(( pathnum==APT_PROFILE)&&
			(chk_ini(dir->d_name,strlen(dir->d_name))==FALSE)){
				continue;
			}
			f_cnt ++;
		}
	}
	// ディレクトリ情報をCloseする
	closedir(dp);
	return( f_cnt );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDirFileNum_CF()
//	機能		：	ディレクトリー内のファイル数の抽出処理
//	引数		：	無し
//	戻り値		：	正常 ： データ長
//				：	異常 ：-1
//	解説		：
//-------------------------------------------------------
/**
* @todo 1. 2004.09.15 [NSV6.02]CF一覧表示でﾀｲﾑｱｳﾄが発生するため、不要な処理を削除しﾊﾟﾌｫｰﾏﾝｽを改善する(ILC)
*/
INT AptDirFileNum_CF()
{
	CHAR			name[128];
	DIR				*dp;
	struct dirent	*dir;
	struct	stat	sbuf;
	INT				f_cnt=0;
	INT				sta;
	INT				i;
	INT				no;
	size_t			fname_len;				//	add:hirakui[APT3]

	memcpy(name,CfCurrentDir,128);
	no = strlen(name);
	if( name[no-1] == '/'){
		name[no-1] = '\0';
	}

	if((dp=opendir(name))==NULL){
		return -1;
	}
	while((dir = readdir(dp))!=NULL){
		CHAR	name[128];
		// 情報をストアーする
		memset(name,0,sizeof(name));
		sprintf(name,"%s%s",CfCurrentDir,dir->d_name);
// todo 1. 不要な情報取得やめる mod by ILC
//		stat(name,&sbuf);
		if( (!strcmp(".",dir->d_name)) || (!strcmp("..",dir->d_name)) )	//ｶﾚﾝﾄor上位ﾃﾞｨﾚｸﾄﾘはｶｳﾝﾄしない
		{
			continue;
		}
		else
		{
			fname_len = strlen(dir->d_name);
			if ( fname_len > MAX_FILENAME_SIZE ) {
				//	ありえないので無視(仮に見つけても無関係のファイル)
				continue;
			}
			f_cnt ++;
		}
	}
	// ディレクトリ情報をCloseする
	closedir(dp);
	return( f_cnt );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptCapaInfoGet()
//	機能		：	空き容量の取得処理
//	引数		：	無し
//	戻り値		：	無し
//	解説		：
//-------------------------------------------------------
INT AptCapaInfoGet(path_id *path)
{
	return(	 0 );
}

BOOL AptDirInfoFree(BYTE bMode)
{
	if(bMode == APTMODE_SYSINFOREQ){
		if( gSysFileList != NULL ){
			free(gSysFileList);
			gSysFileList=NULL;
		}
	}
	else if(bMode == APTMODE_CRTLISTREQ){
		if( gCrtFileList != NULL ){
			free(gCrtFileList);
			gCrtFileList=NULL;
		}
	}
	return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDwnLoadMain()
//	機能		：	システムディレクトリー情報の取得送信処理
//	引数		：	無し
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
/** AptDwnLoadMain()の詳細説明です。 \n
  * ・ﾀﾞｳﾝﾛｰﾄﾞﾃﾞｰﾀを受信してﾌｧｲﾙを作成する。\n
  * @param (FINSHEAD *receiveHead \n
  *		I: 受信ﾍｯﾀﾞ \n
  * @param BYTE *rvdat \n
  *		I: 受信ﾃﾞｰﾀ \n
  * @return BOOL \n
  *		FALSE:異常終了、TRUE:正常終了 \n
  *
  * [2008/03/27][NSV8][アップロード改善][大貫]
*/
//-------------------------------------------------------
BOOL	AptDwnLoadMain(FINSHEAD *receiveHead,BYTE *rvdat)
{

	APtIDComFmt		*rv;
	BOOL	fSta;
	DWORD	dwStatus;
	WORD	wSno=0;
	BYTE			hash[20];
	APtFileDwnLoadFmt1	*dwn1;
	u_int32 waitTicks;
	signal_code sigCode;

	char	cFileName[SIZE_EVENTMEM_FILENAME];

	fSta = TRUE;

	dwStatus=0;
	rv=(APtIDComFmt *)rvdat;

	if (gbPrepareFlag) {
		AptEventRunModeSave(RUNMODE_PREPARE);	// 転送準備中画面表示設定  Transfer preparation screen display setting
//=========================================
//[NSV3 Porting]  not required in LINUX
//=========================================
#ifndef _LINUX
		system("load -d /ro_fr0/sys/deiniz;deiniz ro_fr1");
#endif/*_LINUX*/
		gbPrepareFlag = FALSE;

		// Run側の取りこぼしを防ぐために100ms wait
		waitTicks = CLOCKS_PER_SEC / 10;
//====================================================
// [NSV3 Porting] Porting for _os_sleep
//====================================================
#ifndef _LINUX
		_os_sleep(&waitTicks, &sigCode);
#else
		usleep(100*1000);
#endif/*_LINUX*/
	}

	if( gQuest_Pass ){	// check for password feature.
		if( (rv->dwDpid == APTFINS_DPH_DOWNLOADINFOREQ) || (rv->dwDpid == APTFINS_DPH_DOWNLOADINFOREQ_CF) ){
			dwn1=(APtFileDwnLoadFmt1 *)rvdat;
			if( ( (rv->dwDpid == APTFINS_DPH_DOWNLOADINFOREQ) && (dwn1->bSyubetu == APT_CRTPRG) ) ||
				( (rv->dwDpid == APTFINS_DPH_DOWNLOADINFOREQ_CF) && (strncmp(CfCurrentDir,"/fr1",4) == 0 ) ) ){
				if( GetProjectFileHashcode(hash) == 0 ){		// ハッシュコードあり？    Has a hash code?
					AptDwnLoadErr(FINS_DWNLOAD_SNNOERR);
					AptDwnLoadSendErr(receiveHead,rvdat,gbAptMode,FINS_DWNLOAD_SNNOERR);
					return FALSE;
				}
			}
		}
		gQuest_Pass = 0;
	}

	// ファイル属性コマンドの場合		In the case of the file attribute command
	if( rv->dwDpid == APTFINS_DPH_DOWNLOADINFOREQ || rv->dwDpid == APTFINS_DPH_DOWNLOADINFOREQ_CF )
	{
		dwn1=(APtFileDwnLoadFmt1 *)rvdat;
//==================================================
// [NSV3 Porting] USB Transfer
//==================================================
#ifdef _LINUX
		dwn1->wSno = SWAPWORD(dwn1->wSno);
#endif/*_LINUX*/
		wSno = dwn1->wSno;
		// 内部状態が分割転送中の場合   When the internal state is divided transfer
		if(gbAptMode == APTMODE_DOWNLOADREQ){
			if(dwn1->wSno == 0){
				// 開始の場合   In case of start
				// ダウンロード内部情報データの初期化 	// Initialize download internal information data
				memset(&gstDwnLoadInfo,0,sizeof(gstDwnLoadInfo));
				// 確保エリアの解放 Release secured area
				AptDwnLoadInfoFree(gbAptMode);
				if((dwStatus=AptDwnLoadMakeSend(receiveHead,rvdat,gbAptMode))!=0){
					if( dwn1->wFileType == FTYPE_CF){
						AptDwnLoadErr_CF(dwStatus);
					}else{
						AptDwnLoadErr(dwStatus);
					}
					AptDwnLoadSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
					fSta = FALSE;
				}
				else{
					gbAptMode = APTMODE_DOWNLOADREQ;		// ファイル転送開始 Start file transfer
				}
			}
			else
			{
				AptDwnLoadSendNon(receiveHead,rvdat);
				fSta = FALSE;
			}
		}
		else if(gbAptMode == APTMODE_DOWN_NEXTFILE ){	// ファイルダウンロードシーケンス中   	File download sequence in progress

			// 開始の場合	In case of start
			if(dwn1->wSno == 0){
				// ダウンロード中の情報を初期化	Initialize information being downloaded
				memset(&gstDwnLoadInfo,0,sizeof(gstDwnLoadInfo));
				AptDwnLoadInfoFree(gbAptMode);	//
				if((dwStatus=AptDwnLoadMakeSend(receiveHead,rvdat,gbAptMode))!=0){
					if( dwn1->wFileType == FTYPE_CF){
						AptDwnLoadErr_CF(dwStatus);
					}else{
						AptDwnLoadErr(dwStatus);
					}
					AptDwnLoadSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
					fSta = FALSE;
				}
				else{
					gbAptMode = APTMODE_DOWNLOADREQ;		// ファイル転送開始	Start file transfer
				}
			}
			else{
				//アロケーションしたエリアの解放					Release of allocated area
				if( dwn1->wSno == (gstDwnLoadInfo.wSno+1)){
					//ダウンロード開始処理		Download start processing
					if((dwStatus=AptDwnLoadMakeSend(receiveHead,rvdat,gbAptMode))!=0){
						if( dwn1->wFileType == FTYPE_CF){
							AptDwnLoadErr_CF(dwStatus);
						}else{
							AptDwnLoadErr(dwStatus);
						}
						AptDwnLoadSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
						fSta = FALSE;
					}
					else{
						gbAptMode = APTMODE_DOWNLOADREQ;		// ファイル転送開始
					}
				}
				else
				{
					if( dwn1->wFileType == FTYPE_CF){
						AptDwnLoadErr_CF(FINS_DWNLOAD_SNNOERR);
					}else{
						AptDwnLoadErr(FINS_DWNLOAD_SNNOERR);
					}
					AptDwnLoadSendNon(receiveHead,rvdat);
					fSta = FALSE;
				}
			}
		}
		else if(gbAptMode == APTMODE_NON) {
			//ダウンロード開始処理
			/* NS Ver3 DTA */
			/* ﾀﾞｳﾝﾛｰﾄﾞの時 */
			if( (rv->dwDpid == APTFINS_DPH_DOWNLOADINFOREQ) ){
				memset(cFileName,0x20,SIZE_EVENTMEM_FILENAME);
				AptEventLoadFileNameSave(cFileName);
				AptEventRunModeSave(RUNMODE_DOWNLOADING);

			}
			if((dwStatus=AptDwnLoadMakeSend(receiveHead,rvdat,gbAptMode))!=0){
				if( dwn1->wFileType == FTYPE_CF){
					AptDwnLoadErr_CF(dwStatus);
				}else{
					AptDwnLoadErr(dwStatus);
				}
				AptDwnLoadSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
				fSta = FALSE;
			}
			else{
				gbAptMode = APTMODE_DOWNLOADREQ;		// ファイル転送開始
			}
		}
	}
	else if( rv->dwDpid == APTFINS_DPH_DOWNLOADDATAREQ || rv->dwDpid == APTFINS_DPH_DOWNLOADDATAREQ_CF ){
		APtFileDwnLoadFmt2 *dwn2;
		dwn2=(APtFileDwnLoadFmt2 *)rvdat;
//==============================================================================
// 	[NSV3 Porting]: Applied swap to wSno
//==============================================================================
#ifdef _LINUX
		dwn2->stDwnHedFmt.wSno = SWAPWORD(dwn2->stDwnHedFmt.wSno);
#endif/*_LINUX*/
		wSno = dwn2->stDwnHedFmt.wSno;
		if(gbAptMode == APTMODE_DOWNLOADREQ){
			if( dwn2->stDwnHedFmt.wSno == gstDwnLoadInfo.wSno){
				// リトライ（？）による読み飛ばし  Skipping by retry (?)
				AptDwnLoadSendNon(receiveHead,rvdat);
				fSta = TRUE;
			}
			else if( dwn2->stDwnHedFmt.wSno != (gstDwnLoadInfo.wSno+1)){
				memset(&gstDwnLoadInfo,0,sizeof(gstDwnLoadInfo));
				// シーケンス番号チェック   Sequence number check
				AptEventErrSave(FINS_DWNLOAD_SNNOERR);	// イベントメモリーへエラーの通知  Error notification to event memory
				// シーケンスエラー通知
				AptDwnLoadSendNon(receiveHead,rvdat);
				fSta = FALSE;
			}
			else {
				//ダウンロード開始処理  download start processing
//=====================================
//NSV3 Porting :: Porting changes.
//=====================================
#ifdef _LINUX
				NotifySoftReset();
#endif/*_LINUX*/
				dwStatus=AptDwnLoadSend(receiveHead,rvdat,gbAptMode);
				if(dwStatus== SD_END){
					AptDwnLoadInfoFree(gbAptMode);	//
					// 全送信完了かのチェック
					gbAptMode = APTMODE_NON;		// 終了
				}
				else if(dwStatus== SD_NEXT) {
					AptDwnLoadInfoFree(gbAptMode);	//
					gbAptMode = APTMODE_DOWN_NEXTFILE;		// 終了
				} else if(dwStatus == SD_CONTINUE){
					// 分割送信の場合：モードの設定
					gbAptMode= APTMODE_DOWNLOADREQ;
				}
				else	// エラーの場合
				{
					if( rv->dwDpid == APTFINS_DPH_DOWNLOADDATAREQ_CF){
						AptDwnLoadErr_CF(dwStatus);
					}else{
						AptDwnLoadErr(dwStatus);
					}
					AptDwnLoadSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
					fSta = FALSE;
				}
			}
		}
		else if(gbAptMode == APTMODE_DOWN_NEXTFILE ){	// ファイルダウンロードシーケンス中
			if(gstDwnLoadInfo.wSno != wSno){
				// ファイル情報が到達していない
				if( rv->dwDpid == APTFINS_DPH_DOWNLOADDATAREQ_CF){
					AptDwnLoadErr_CF(FINS_DWNLOAD_FNOERR);
				}else{
					AptDwnLoadErr(FINS_DWNLOAD_FNOERR);
				}
				AptDwnLoadSendErr(receiveHead,rvdat,gbAptMode,FINS_DWNLOAD_FNOERR);
				memset(&gstDwnLoadInfo,0,sizeof(gstDwnLoadInfo));
			}else{			// シリアル番号が同じときはfwrite()中のコマンド
				//正常レスポンスを返す
				AptDwnLoadSendNon(receiveHead,rvdat);
			}
			fSta = FALSE;
		}
		else if(gbAptMode == APTMODE_NON) {
			if(gstDwnLoadInfo.wSno != wSno){
				// ファイル情報が到達していない
				if( rv->dwDpid == APTFINS_DPH_DOWNLOADDATAREQ_CF){
					AptDwnLoadErr_CF(FINS_DWNLOAD_FNOERR);
				}else{
					AptDwnLoadErr(FINS_DWNLOAD_FNOERR);
				}
				AptDwnLoadSendErr(receiveHead,rvdat,gbAptMode,FINS_DWNLOAD_FNOERR);
				memset(&gstDwnLoadInfo,0,sizeof(gstDwnLoadInfo));
			}else{			// シリアル番号が同じときはfwrite()中のコマンド
				//正常レスポンスを返す
				AptDwnLoadSendNon(receiveHead,rvdat);
			}
			fSta = FALSE;
		}
	}
	// 次回のシーケンス番号チェックのために保存
	if(fSta == TRUE){
		 gstDwnLoadInfo.wSno=wSno;
	}
	return( fSta );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDwnLoadMakeSend()
//	機能		：	ダウンロード情報の作成処理
//	引数		：	無し
//	戻り値		：	無し
//	解説		：
//-------------------------------------------------------
DWORD	AptDwnLoadMakeSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode)
{
	APtFileDwnLoadFmt1	*Info;
	APtFileDwnLoadRsp1	stRsp;
	FINSHEAD		stSendHead;
	DWORD			size;
	DWORD			dwStatus = 0;
	error_code		ret;
	int				cmp1,cmp2;
	int				ioc1,ioc2;
	int				cfg1,cfg2;
	int				file_length;
	char			ext[5];

	Info = (APtFileDwnLoadFmt1 *)rvdat;
//==============================================================================
// [NSV3 Porting] Porting changes.
//==============================================================================
#ifdef _LINUX
	Info->dwF_TotalSize 	= SWAPLONG(Info->dwF_TotalSize);
	Info->dwSize 			= SWAPLONG(Info->dwSize);
	Info->wFileNo 			= SWAPWORD(Info->wFileNo);
	Info->wFileSum 			= SWAPWORD(Info->wFileSum);
	Info->wFileType 		= SWAPWORD(Info->wFileType);
	Info->wSno 				= SWAPWORD(Info->wSno);
#endif/*_LINUX*/
	// 受信ファイル名をイベントメモリに設定   	Set received file name in event memory
	AptEventLoadFileNameSave(Info->cFileName);

	// 受信を行うファイルサイズ
	size = Info->dwSize;

	// ファイルサイズをグローバルに保存		Save file size globally
	if(wMode == APTMODE_NON){
		AptResetLoadingSize(Info->dwF_TotalSize);
//=======================================
//[NSV3 Porting] Not needed for in LINUX
//=======================================
#ifndef _LINUX
		ret = _os_makdir("/fr0/ETCSYS",S_IREAD | S_IWRITE | S_IEXEC,S_IREAD | S_IWRITE | S_IEXEC);
		if((ret != 0) && (ret != EOS_CEF)){
			return(FINS_DWNLOAD_FILECRTERR);
		}
#endif/*_LINUX*/
	}

	/* NS Ver4 */
	// ﾕｰｻﾞ画面で許可しているMaxのﾌｧｲﾙｻｲｽﾞを超えたﾌｧｲﾙが指定された時はｴﾗｰを返す
	// When a file exceeding the file size of Max permitted on the user screen is specified, an error is returned
	if ( Info->wFileType != FTYPE_SYS && Info->wFileType != FTYPE_CF ) {// ﾕｰｻﾞ画面で
		if( size > gMaxFileSize ){			// ﾌｧｲﾙｻｲｽﾞが指定を超えた場合
			/*ﾌｧｲﾙ名のﾁｪｯｸ*/
			cmp1 = strcmp(Info->cFileName,"SymbolTable.mdb");	/* "SymbolTable.mdb"と同じか */
			cmp2 = strcmp(Info->cFileName,"symboltable.mdb");	/* "symbolTable.mdb"と同じか */
			memset(ext,0,sizeof(ext));
			file_length = strlen(Info->cFileName);
			if( file_length > 4 ){
				memcpy(ext,&(Info->cFileName[file_length-4]),4);
			}
			ioc1 = strcmp(ext,".ioc");		/* 拡張子がiocか */
			ioc2 = strcmp(ext,".IOC");		/* 拡張子がIOCか */
			cfg1 = strcmp(ext,".cfg");		/* 拡張子がcfgか */
			cfg2 = strcmp(ext,".CFG");		/* 拡張子がCFGか */
			/* 変数ﾃｰﾌﾞﾙでもなく、IOｺﾒﾝﾄでもなく、ｺﾝﾌｨｸﾞﾌｧｲﾙでもない場合 */
			if( (cmp1!=0) && (cmp2!=0) && (ioc1!=0) && (ioc2!=0) && (cfg1!=0) && (cfg2!=0) ){
				return(FINS_DWNLOAD_SIZEERR);	// ｴﾗｰを返す
			}else{
				if( size > FILE_SIZE_MAX ){			// symboltable.mdbでﾌｧｲﾙｻｲｽﾞが1.1MBを超えた場合
					gWinDataOverMega = 1;			// ﾌﾗｸﾞをONする
				}else{								// 画面ﾃﾞｰﾀでﾌｧｲﾙｻｲｽﾞが1.1MBを超えない場合
					gWinDataOverMega = 0;			// ﾌﾗｸﾞをOFFする
				}
			}
		}else if( size > FILE_SIZE_MAX ){	// 画面ﾃﾞｰﾀでﾌｧｲﾙｻｲｽﾞが1.1MBを超えた場合
			gWinDataOverMega = 1;			// ﾌﾗｸﾞをONする
		}else{								// 画面ﾃﾞｰﾀでﾌｧｲﾙｻｲｽﾞが1.1MBを超えない場合
			gWinDataOverMega = 0;			// ﾌﾗｸﾞをOFFする
		}
	}

	/* NS Ver4 */
	// ﾌｧｲﾙｻｲｽﾞが1MBを超えた場合、ｻｲｽﾞは1.1MBにする。(1.1MB毎にﾌｧｲﾙｾｰﾌﾞするため)
	if( size > FILE_SIZE_MAX ){
		size = FILE_SIZE_MAX;
	}

	if(size > 0){
		if((gcDwnLoadFile =(CHAR *)malloc(size))==NULL){
			return( FINS_DWNLOAD_MALLOC );
		}
		else{
			// 受信データの保存
			memcpy((CHAR *)&gstDwnLoadInfo.stSave,Info,sizeof(APtFileDwnLoadFmt1));
			if ( Info->wFileType == FTYPE_SYS ) {		// ｼｽﾃﾑﾌｧｲﾙの場合、ここでTempﾌｧｲﾙをOpenする
				dwStatus = AptDwnLoadTempFileOpen();
			}else if ( Info->wFileType == FTYPE_CF ) {	// CFﾌｧｲﾙの場合
				dwStatus = AptDwnLoadTempFileOpen_CF();
			/* NS Ver4 */
			}else if( gWinDataOverMega ){	// 画面ﾃﾞｰﾀで1.1MB以上のﾌｧｲﾙを送る時
				dwStatus = AptDwnLoadTempFileOpen_Data(Info->dwSize);
			}
			if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
				free(gcDwnLoadFile);
				return( FINS_DATA_HEADERERR );
			}
		}
	}else{
		// 受信データの保存
		memcpy((CHAR *)&gstDwnLoadInfo.stSave,Info,sizeof(APtFileDwnLoadFmt1));
		if ( Info->wFileType == FTYPE_SYS ) {		// ｼｽﾃﾑﾌｧｲﾙの場合、ここでTempﾌｧｲﾙをOpenする
			dwStatus = AptDwnLoadTempFileOpen();
		}else if ( Info->wFileType == FTYPE_CF ) {	// CFﾌｧｲﾙの場合
			dwStatus = AptDwnLoadTempFileOpen_CF();
		/* NS Ver4 */
		}else if( gWinDataOverMega ){	// 画面ﾃﾞｰﾀで1.1MB以上のﾌｧｲﾙを送る時
			dwStatus = AptDwnLoadTempFileOpen_Data(Info->dwSize);
		}
		// 送信ヘッダーの作成
		if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
			return( FINS_DATA_HEADERERR );
		}
		dwStatus = 0;
	}

	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,Info->stCom.bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = Info->stCom.dwDpid;

	// Status 設定
	stRsp.dwStatus = dwStatus;

	stRsp.bECode_h=0x00;
	stRsp.bECode_l=0x00;
//==============================================================================
//[NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
	stRsp.dwDpid = SWAPLONG(stRsp.dwDpid);
	stRsp.dwStatus = SWAPLONG(stRsp.dwStatus);
	stRsp.wFileNo = SWAPWORD(stRsp.wFileNo);
	stRsp.wSno = SWAPWORD(stRsp.wSno);
	stRsp.wflg = SWAPWORD(stRsp.wflg);
#endif/*_LINUX*/
	if( sendPC(&stSendHead,(BYTE *)&stRsp,sizeof(APtFileDwnLoadRsp1)) == FALSE){
		free(gcDwnLoadFile);
		return( FINS_DWNLOAD_SENDERR );
	}
	return( 0 );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDwnLoadTempFileOpen()
//	機能		：	ダウンロード先テンポラリファイルOpen
//	引数		：	無し
//	戻り値		：	正常：0x0000
//				：	異常：0x03A6(ﾀﾞｳﾝﾛｰﾄﾞﾌｧｲﾙ作成ｴﾗｰ)
//				：		：0x03AB(ﾀﾞｳﾝﾛｰﾄﾞﾌｧｲﾙ名ｴﾗｰ)
//	解説		：
//-------------------------------------------------------
//	new:hirakui[APT3]
DWORD	AptDwnLoadTempFileOpen( void )
{
	int		iTblNo;

	//	ﾌｧｲﾙ種別検索
//////////////////////////////////////////////////////////////////////////////
//	gstDwnLoadInfo.stSave.bSyubetu = 0xFF;					//	debug mode	//
//////////////////////////////////////////////////////////////////////////////
	if( gstDwnLoadInfo.stSave.bSyubetu == 0xFF ) {
		gstDwnLoadInfo.stSave.bSyubetu =
			AptSysFileKindSearch( gstDwnLoadInfo.stSave.cFileName );
		if( gstDwnLoadInfo.stSave.bSyubetu == 0xFF ) {
			return( FINS_DWNLOAD_FILENAMEERR );
		}
	}

	//	INIﾌｧｲﾙ ﾁｪｯｸ
	gstDwnLoadInfo.fIniFile = chk_ini( gstDwnLoadInfo.stSave.cFileName,
										strlen( gstDwnLoadInfo.stSave.cFileName ) );
	gstDwnLoadInfo.bKind = gstDwnLoadInfo.stSave.bSyubetu;

	//	保存先ﾌｧｲﾙ ﾊﾟｽ作成
	for( iTblNo = 0 ; iTblNo < MAXPATH ; iTblNo++ ) {
		if( gstDwnLoadInfo.stSave.bSyubetu == gbFSyubetu[iTblNo] ){
			break;
		}
	}
	sprintf( gstDwnLoadInfo.bSavePath, "%s/%s", gcPathName[iTblNo],
			gstDwnLoadInfo.stSave.cFileName );

	/* NS Ver4 */
	/* INIﾌｧｲﾙならばｾｰﾌﾞ先ｱﾄﾞﾚｽを替える */
	if(gstDwnLoadInfo.fIniFile){
		sprintf( gstDwnLoadInfo.bSavePath, "/r0/%s", gstDwnLoadInfo.stSave.cFileName );
	}
	gstDwnLoadInfo.fp = fopen( gstDwnLoadInfo.bSavePath, "w+b" );

	if( gstDwnLoadInfo.fp == NULL ) {
		return ( FINS_DWNLOAD_FILECRTERR );
	}

	//	正常終了
	return ( 0x00 );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDwnLoadTempFileOpen_CF()
//	機能		：	ダウンロード先テンポラリファイルOpen
//	引数		：	無し
//	戻り値		：	正常：0x0000
//				：	異常：0x03A6(ﾀﾞｳﾝﾛｰﾄﾞﾌｧｲﾙ作成ｴﾗｰ)
//				：		：0x03AB(ﾀﾞｳﾝﾛｰﾄﾞﾌｧｲﾙ名ｴﾗｰ)
//	解説		：
//-------------------------------------------------------
DWORD	AptDwnLoadTempFileOpen_CF( void )
{
	int		iTblNo;

	sprintf( gstDwnLoadInfo.bSavePath, "%s%s", CfCurrentDir,
			gstDwnLoadInfo.stSave.cFileName );

	//	Tempﾌｧｲﾙ Open
//===============================================
// [NSV3 porting] to open a file : FinsAPT
//===============================================
#ifdef _LINUX
	gstDwnLoadInfo.fp = fopen( gstDwnLoadInfo.bSavePath, "w+b" );
	if( gstDwnLoadInfo.fp == NULL ) {
		return ( FINS_DWNLOAD_FILECRTERR );
	}
#endif/*_LINUX*/

	//	正常終了
	return ( 0x00 );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDwnLoadTempFileOpen_Data()
//	機能		：	画面ﾃﾞｰﾀが1.1MBを超えるときのﾌｧｲﾙｵｰﾌﾟﾝ処理
//	引数		：	無し
//	戻り値		：	正常：0x0000
//				：	異常：0x03A6(ﾀﾞｳﾝﾛｰﾄﾞﾌｧｲﾙ作成ｴﾗｰ)
//				：		：0x03AB(ﾀﾞｳﾝﾛｰﾄﾞﾌｧｲﾙ名ｴﾗｰ)
//	解説		：
//-------------------------------------------------------
DWORD	AptDwnLoadTempFileOpen_Data( DWORD dwFileSize )
{
	int		iTblNo;
	INT			i,no,sta;
	CHAR		szPath[128];
	CHAR		szFname[128];
	FILE		*fp;
	size_t		size;
	size_t		dest_size;
	size_t		len;
	S_UTIMBUF	sub;
	BYTE		tmp_fg2;
	int			ret;
	size_t		bavail;

	gs_diskfree_pb	freestat;
	path_id			path;
	struct	stat	sbuf;
	CHAR		delPath[128];

	// iniﾌｧｲﾙかどうかﾁｪｯｸする
	if( chk_ini(gstDwnLoadInfo.stSave.cFileName,
				strlen(gstDwnLoadInfo.stSave.cFileName)) == TRUE ){
		// /r0に同一名称のﾌｧｲﾙが存在するかを確認する
		sprintf( gstDwnLoadInfo.bSavePath, "%s%s", "/r0/",gstDwnLoadInfo.stSave.cFileName );
		// /r0に同じﾌｧｲﾙ名が存在していたらﾌｧｲﾙを削除する
		if(stat(szPath,&sbuf)==0){
			// ﾌｧｲﾙ削除
//=============================================
// [NSV3 Porting] Not needed.
//=============================================
#ifndef _LINUX
//			_os_delete(szPath, S_IREAD | S_IWRITE );	TBD
#endif/*_LINUX*/
		}
		gstDwnLoadInfo.fp = fopen( gstDwnLoadInfo.bSavePath, "w+b" );
		if( gstDwnLoadInfo.fp == NULL ) {
			return ( FINS_DWNLOAD_FILECRTERR );	// ﾌｧｲﾙｵｰﾌﾟﾝｴﾗｰ
		}
		return( 0 );	// ﾘﾀｰﾝ OK
	}

	// /fr1に同一名称のﾌｧｲﾙが存在するかを確認する
	sprintf( szPath, "%s%s", "/fr1/",gstDwnLoadInfo.stSave.cFileName );
	// /fr1に同じﾌｧｲﾙ名が存在していたらﾌｧｲﾙを削除する
	if(stat(szPath,&sbuf)==0){
		// ﾌｧｲﾙ削除
//=============================================
// [NSV3 Porting] Not needed.
//=============================================
#ifndef _LINUX
//		_os_delete(szPath, S_IREAD | S_IWRITE );
#endif/*_LINUX*/
	}
//================================================
//[NSV3 Porting] /fr2 is not used.
//================================================
#ifndef _LINUX
	// /fr2に同じﾌｧｲﾙ名が存在していたらﾌｧｲﾙを削除する
	sprintf( szPath, "%s%s", "/fr2/",gstDwnLoadInfo.stSave.cFileName );
	// /fr2に同じﾌｧｲﾙ名が存在していたらﾌｧｲﾙを削除する
	if(stat(szPath,&sbuf)==0){
		// ﾌｧｲﾙ削除
//		_os_delete(szPath, S_IREAD | S_IWRITE );
	}
#endif/*_LINUX*/
	// /fr1の空き容量をﾁｪｯｸし、
//=========================================================
// [NSV3 porting] note required to check free space in /fr1
//=========================================================
#ifndef _LINUX
	freestat.bavail = 0;
	ret = _os_open("/fr1", FAM_DIR, &path);
	if( ret != 0 ){	// 異常終了
		_os_close( path );
		return( FINS_DWNLOAD_MALLOC );
	}else{
		_os_getstat(path,SS_DISKFREE,&freestat);
		_os_close( path );
	}

	// 充分であればｵｰﾌﾟﾝする
	bavail = ( dwFileSize / freestat.bsize) + 3;
	if(freestat.bavail >  bavail){
#endif/*_LINUX*/
		sprintf( gstDwnLoadInfo.bSavePath, "%s%s", "/fr1/",gstDwnLoadInfo.stSave.cFileName );
		gstDwnLoadInfo.fp = fopen( gstDwnLoadInfo.bSavePath, "w+b" );
		return( 0 );	// ﾘﾀｰﾝ OK
#ifndef _LINUX	//[NSV3 Porting]  Not needed
	}
//==============================================
//[NSV3 Porting]  Not needed
//==============================================
#ifndef _LINUX
	// /fr2があるかをﾁｪｯｸし、
	// なければｴﾗｰを返す
	if( !gFr2_fg ){
		return( FINS_DWNLOAD_DISKFULL );
	}
	// /fr2の空き容量をﾁｪｯｸし、
	freestat.bavail = 0;
	ret = _os_open("/fr2", FAM_DIR, &path);
	if( ret != 0 ){	// 異常終了
		_os_close( path );
		return( FINS_DWNLOAD_MALLOC );
	}else{
		_os_getstat(path,SS_DISKFREE,&freestat);
		_os_close( path );
	}

	// 充分であればｵｰﾌﾟﾝする
	bavail = ( dwFileSize / freestat.bsize) + 3;
	if(freestat.bavail >  bavail){
		sprintf( gstDwnLoadInfo.bSavePath, "%s%s", "/fr2/",gstDwnLoadInfo.stSave.cFileName );
		gstDwnLoadInfo.fp = fopen( gstDwnLoadInfo.bSavePath, "w+b" );
		return( 0 );	// ﾘﾀｰﾝ OK
	}
#endif/*_LINUX*/
	// 充分でなければｴﾗｰを返す
	return ( FINS_DWNLOAD_DISKFULL );
#endif
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDwnLoadSend()
//	機能		：	ファイルダウンロード処理		File download processing
//	引数		：
//	戻り値		：
//	解説		：
/** AptDwnLoadSend()の詳細説明です。 \n
  * ・ﾀﾞｳﾝﾛｰﾄﾞの成功失敗をﾊﾟｿｺﾝに送信する。\n
  * @param (FINSHEAD *receiveHead \n
  *		I: 受信ﾍｯﾀﾞ \n
  * @param BYTE *rvdat \n
  *		I: 受信ﾃﾞｰﾀ \n
  * @param WORD wMode \n
  *		I: 未使用 \n
  * @return INT \n
  *		INT:-1:異常終了、1:継続あり終了、0:継続なし終了 \n
*/
//-------------------------------------------------------
INT	AptDwnLoadSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode)
{
	FINSHEAD		stSendHead;
	APtFileDwnLoadFmt2	*Rsv;	// 受信コマンド
	APtFileDwnLoadRsp1	stRsp;
	INT		sdMod;
	APtIDComFmt	*RvCom;
	DWORD dwStatus=0;

	sdMod = SD_CONTINUE;		// 送信モードを分割ありに初期化する  Initialize the transmission mode to be divided

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( SD_ERR );
	}

	Rsv	 = (APtFileDwnLoadFmt2 *)rvdat;

	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,Rsv->stCom.bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	RvCom = (APtIDComFmt *)rvdat;
	stRsp.dwDpid = RvCom->dwDpid;

	// 1ファイル送信完了フラグの折り返し   1 File return completion flag wrapping
//==============================================================================
// 	[NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
	Rsv->stDwnHedFmt.wFlg = SWAPWORD(Rsv->stDwnHedFmt.wFlg);
	Rsv->stDwnHedFmt.wFileNo = SWAPWORD(Rsv->stDwnHedFmt.wFileNo );
	Rsv->stDwnHedFmt.dwSize = SWAPLONG(Rsv->stDwnHedFmt.dwSize);
#endif/*_LINUX*/
	stRsp.wflg =  Rsv->stDwnHedFmt.wFlg;

	// シリアル番号の折り返し
	stRsp.wSno =  Rsv->stDwnHedFmt.wSno;

	/* NS Ver4 */
	// 画面ﾃﾞｰﾀが1.1MBを超えた時もここで保存する   	Also save here when screen data exceeds 1.1 MB
	if ( 	gstDwnLoadInfo.stSave.wFileType == FTYPE_SYS ||	// ｼｽﾃﾑﾌｧｲﾙ
			gstDwnLoadInfo.stSave.wFileType == FTYPE_CF  ||	// CFﾌｧｲﾙ
			gWinDataOverMega ) {							// 画面ﾃﾞｰﾀ1.1MB超え
		// *CF* mogami 01/09/06
		AptSysFileSave( Rsv, &dwStatus, &sdMod, gstDwnLoadInfo.stSave.wFileType);			//	ﾌｧｲﾙ格納処理
		if ( dwStatus ) {									//	異常終了
			sdMod = SD_ERR;
		}
		/* NS Ver3 DTA */
		/* ｼｽﾃﾑﾌｧｲﾙ転送完了の時 */
		/* NS Ver4 */
		if(sdMod == SD_END && gstDwnLoadInfo.stSave.wFileType != FTYPE_CF ){
			AptEventRunModeSave(RUNMODE_LOADING_END);
		}
	}
	else {													//	画面ﾃﾞｰﾀﾌｧｲﾙ    Screen data file
		if((Rsv->stDwnHedFmt.wFlg == 1) && (Rsv->stDwnHedFmt.dwSize == 0)){	// 1ﾌｧｲﾙﾀﾞｳﾝﾛｰﾄﾞ終了の場合  1 When file download is completed
			//ファイルセーブ処理 File save processing
			if( Rsv->stDwnHedFmt.wFileNo == gstDwnLoadInfo.stSave.wFileSum){	// 完了
				/* NS Ver3 DTA */
				sdMod = SD_END;							// シーケンス終了
			}
			else{
				sdMod = SD_NEXT;						// 1ファイル転送終了（次のファイル受信待ち）
			}
			// ファイルの保存
			dwStatus = AptFileSave(gstDwnLoadInfo.stSave.cFileName,gstDwnLoadInfo.stSave.date,
									gstDwnLoadInfo.stSave.bSyubetu,(BYTE *)gcDwnLoadFile,
									gstDwnLoadInfo.stSave.dwSize);
			if(dwStatus != 0){
				sdMod = SD_ERR;
			}
			if(sdMod == SD_END){
				/* NS Ver3 DTA */
				AptEventRunModeSave(RUNMODE_LOADING_END);
			}
			gstDwnLoadInfo.dwOffsetByte=0;
		}
		else {
			// データのセーブ処理 Data save processing
			BYTE	*file;
			file = (BYTE *)gcDwnLoadFile;
			// データのセーブ		Save data
			memcpy((file+gstDwnLoadInfo.dwOffsetByte),Rsv->date,Rsv->stDwnHedFmt.dwSize);
			gstDwnLoadInfo.dwOffsetByte+=Rsv->stDwnHedFmt.dwSize;

			// 受信バイト数の更新
			AptUpdateLoadingSize(Rsv->stDwnHedFmt.dwSize);
		}
	}

	// Status 設定
	stRsp.dwStatus = dwStatus;
	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
//==============================================================================
// [NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
	stRsp.dwDpid = SWAPLONG(stRsp.dwDpid);
	stRsp.dwStatus = SWAPLONG(stRsp.dwStatus);
	stRsp.wFileNo = SWAPWORD(stRsp.wFileNo);
	stRsp.wSno = SWAPWORD(stRsp.wSno);
	stRsp.wflg = SWAPWORD(stRsp.wflg);
#endif/*_LINUX*/
	if( sendPC(&stSendHead,(BYTE *)&stRsp,sizeof(APtFileDwnLoadRsp1))==FALSE){
		return( SD_ERR );
	}

	return( sdMod );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	void AptDwnLoadErr()
//	機能		：	ダウンロードエラー設定処理
//	引数		：	無し
//	戻り値		：	無し
//	解説		：
//-------------------------------------------------------
void AptDwnLoadErr(DWORD dwStatus)
{
	if ( gstDwnLoadInfo.fp != NULL ) {		//	Tempﾌｧｲﾙ 削除
		fclose( gstDwnLoadInfo.fp );
		remove( gstDwnLoadInfo.bTempPath );
	}
	memset(&gstDwnLoadInfo,0,sizeof(gstDwnLoadInfo));
	AptEventErrSave(dwStatus);				// イベントメモリーへエラーの通知
	gbAptMode = APTMODE_NON;		// 終了

}

//-------------------------------------------------------
//	@@@
//	関数名		：	void AptDwnLoadErr_CF()
//	機能		：	ダウンロードエラー設定処理
//	引数		：	無し
//	戻り値		：	無し
//	解説		：
//-------------------------------------------------------
void AptDwnLoadErr_CF(DWORD dwStatus)
{
	if ( gstDwnLoadInfo.fp != NULL ) {		//	Tempﾌｧｲﾙ 削除
		CF_close( gstDwnLoadInfo.fp , gstDwnLoadInfo.bTempPath , "w+b");
		remove( gstDwnLoadInfo.bTempPath );
	}
	memset(&gstDwnLoadInfo,0,sizeof(gstDwnLoadInfo));
	AptEventErrSave(dwStatus);				// イベントメモリーへエラーの通知
	gbAptMode = APTMODE_NON;		// 終了
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptDwnLoadSendNon()
//	機能		：	ダウンロード読み飛ばし送信処理
//	引数		：	無し
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL	AptDwnLoadSendNon(FINSHEAD *receiveHead,BYTE *rvdat)
{

	FINSHEAD		stSendHead;
	APtFileDwnLoadRsp1	stRsp;
	APtIDComFmt	*RvCom;
	APtFileDwnLoadFmt2	*Rsv;	// 受信コマンド

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( FALSE );
	}

	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// Dispatch ID 設定
	RvCom = (APtIDComFmt *)rvdat;
	stRsp.dwDpid = RvCom->dwDpid;
	Rsv	 = (APtFileDwnLoadFmt2 *)rvdat;

	// UUID 設定
	memcpy(stRsp.bUuid,RvCom->bUuid,sizeof(stRsp.bUuid));

	// 1ファイル送信完了フラグの折り返し
//==============================================================================
// [NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
	Rsv->stDwnHedFmt.wFlg = SWAPWORD(Rsv->stDwnHedFmt.wFlg);
#endif/*_LINUX*/
	stRsp.wflg =  Rsv->stDwnHedFmt.wFlg;

	// シリアル番号の折り返し
	stRsp.wSno =  Rsv->stDwnHedFmt.wSno;

	// Status 設定
	stRsp.dwStatus = 0;

	stRsp.bECode_h=0x00;
	stRsp.bECode_l=0x00;
//==============================================================================
// [NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
	stRsp.dwDpid = SWAPLONG(stRsp.dwDpid);
	stRsp.dwStatus = SWAPLONG(stRsp.dwStatus);
	//stRsp.wFileNo = SWAPWORD(stRsp.wFileNo);
	//stRsp.wSno = SWAPWORD(stRsp.wSno);
	stRsp.wflg = SWAPWORD(stRsp.wflg);
#endif/*_LINUX*/
	if( sendPC(&stSendHead,(BYTE *)&stRsp,sizeof(APtFileDwnLoadRsp1))==FALSE){
		return( FALSE );
	}

	return(TRUE);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptDwnLoadSendErr()
//	機能		：	ダウンロードエラー処理
//	引数		：	無し
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL	AptDwnLoadSendErr(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode,DWORD dwStatus)
{
	FINSHEAD		stSendHead;
	APtFileDwnLoadFmt2	Rsv;	// 受信コマンド
	APtFileDwnLoadRsp1	stRsp;
	DIRINFO	*dt;
	APtIDComFmt	*RvCom;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( FALSE );
	}

	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	RvCom = (APtIDComFmt*)rvdat;

	// Dispatch ID 設定
	stRsp.dwDpid = RvCom->dwDpid;

	// UUID 設定
	memcpy(stRsp.bUuid,RvCom->bUuid,sizeof(stRsp.bUuid));

	// Status 設定
	stRsp.dwStatus = dwStatus;

	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
//==============================================================================
// [NSV3 Porting]swap required because of endianess
//==============================================================================
#ifdef _LINUX
	stRsp.dwDpid 	= SWAPLONG(stRsp.dwDpid);
	stRsp.dwStatus 	= SWAPLONG(stRsp.dwStatus);
	stRsp.wFileNo 	= SWAPWORD(stRsp.wFileNo);
	stRsp.wSno 		= SWAPWORD(stRsp.wSno);
	stRsp.wflg 		= SWAPWORD(stRsp.wflg);
#endif/*_LINUX*/
	if( sendPC(&stSendHead,(BYTE *)&stRsp,sizeof(APtFileDwnLoadRsp1))){
		return( FALSE );
	}
	return( TRUE );
}

VOID AptDwnLoadInfoFree(BYTE gbAptMode)
{
	if(gcDwnLoadFile != NULL) {
		free(gcDwnLoadFile);
		gcDwnLoadFile=NULL;
	}
}

VOID FileTimeToBCD(WORD wYear,WORD wMth,WORD wDay,WORD wHr,WORD wMnt,WORD wSec,F_BCD_TIME *tm)
{
	BYTE	bYear,bSet;

	bYear = (BYTE)(wYear /100);
	bSet		= (bYear /10) << 4 ;
	bSet	   |= (bYear % 10);
	tm->bYear[0] = bSet;

	bYear = (BYTE)(wYear %100);
	bSet		= (bYear /10) << 4 ;
	bSet	   |= (bYear % 10);
	tm->bYear[1] = bSet;

	// 月の設定
	bSet		= ((BYTE)wMth /10) << 4 ;
	bSet	   |= ((BYTE)wMth % 10);
	tm->bMth	 = bSet;
	// 日の設定
	bSet		= ((BYTE)wDay /10) << 4 ;
	bSet	   |= ((BYTE)wDay % 10);
	tm->bDay	 = bSet;
	// 時の設定
	bSet		= ((BYTE)wHr /10) << 4 ;
	bSet	   |= ((BYTE)wHr % 10);
	tm->bHr	 = bSet;
	// 分の設定
	bSet		= ((BYTE)wMnt /10) << 4 ;
	bSet	   |= ((BYTE)wMnt % 10);
	tm->bMnt	 = bSet;
	// 秒の設定
	bSet		= ((BYTE)wSec /10) << 4 ;
	bSet	   |= ((BYTE)wSec % 10);
	tm->bSec	 = bSet;

}

DWORD AptFileSave(CHAR *cFileName,BYTE *date,BYTE bSyubetu,BYTE *bdat,DWORD dwSize)
{
	INT			i,no,sta;
	CHAR		szPath[128];
	CHAR		szFname[128];
	CHAR		temp_fpath[128];
	FILE		*fp;
	size_t		size;
	size_t		dest_size;
	size_t		len;
//====================================================
// [NSV3 Porting] use inbuilt utime() in utime.h.
// so use the inbuilt utimbuf struct.
//====================================================
#ifndef _LINUX	
	S_UTIMBUF	sub;
#else
	struct utimbuf sub;
#endif /* _LINUX */
	BYTE		tmp_fg2;
	int			ret;
	size_t		bavail;

	gs_diskfree_pb	freestat;
	path_id				path;			/* パスID */
	struct	stat	sbuf;
	CHAR		delPath[128];
	/* NS Ver4 */
	/* /r0にiniﾌｧｲﾙを作成する時のﾊﾟｽ */
	CHAR		szTmpPath[128];
	CHAR		command[256];
	BYTE norBuf[4096]={0};
	
	//=============================================
	//[NSV3 Porting] Write Startup.bmp to NOR Flash
	//=============================================
	if (strcmp(cFileName,"Startup.bmp") == 0)
	{
		// clear size info
		readSector(NOR_SECTOR_USER, 1, norBuf);
		uint16_t *ptr = (uint16_t *)&norBuf[464];
		*ptr++ = 0xffff;
		*ptr++ = 0xffff;
		writeSector(NOR_SECTOR_USER, 1, norBuf);

		struct bmp_header *header_bmp;
		header_bmp = (struct bmp_header *)bdat;
		memcpy((void *)header_bmp,(void *)bdat,sizeof(bmp_header));
		
		//write image data and size info
		writeOpeningImage(header_bmp->width,header_bmp->height,bdat + sizeof(bmp_header));

	}
	
	tmp_fg2= 0;
	if( bSyubetu == APT_CRTPRG){
		if(chk_ini(cFileName,strlen(cFileName))==TRUE){
			bSyubetu = APT_PROFILE;
		}
	}

	for(i=0;i<MAXPATH;i++){
		if( bSyubetu == gbFSyubetu[i]){
			no = i;
			sta = 1;
			break;
		}
	}

	memset(szPath,0,sizeof(szPath));
	// iniﾌｧｲﾙﾁｪｯｸ
	if(chk_ini(cFileName,strlen(cFileName))==TRUE){
		strcpy(szPath,ProFileDirName);
	}else{
		strcpy(szPath, gcPathName[no]);
	}
	// ﾌｧｲﾙ名ﾌﾙﾊﾟｽ
	sprintf(szFname,"%s/%s",szPath,cFileName);
	// 保存する前にファイルが存在するときには一旦削除する
	/* NS Ver4 */
	// iniﾌｧｲﾙの時
	if(	bSyubetu == APT_PROFILE){
		// /fr0/etcのiniﾌｧｲﾙを削除する  Delete the ini file of /fr0/etc
//=======================================
//[NSV3 Porting] creating command
//=======================================
#ifdef _LINUX 
		memset(temp_fpath, 0, 128);
		sprintf(temp_fpath,"%s %s/%s","rm", szPath,cFileName);
		system(temp_fpath );
		ret = 0;
#else
		ret = _os_delete(szFname, S_IREAD | S_IWRITE ); TBD
#endif/*_LINUX*/
		if( (ret != 0) && (ret != EOS_PNNF) ){
			return FINS_DWNLOAD_FILEDELERR ;
		}
		// /r0にiniﾌｧｲﾙを作成するため、念のため存在する時は削除する
		memset(szTmpPath,0,128);
		sprintf(szTmpPath,"%s%s","/r0/",cFileName);
//=====================================
// [NSV3 Porting] Not needed.
//=====================================
#ifndef _LINUX
		_os_delete(szTmpPath, S_IREAD | S_IWRITE );
#endif/*_LINUX*/
	// iniﾌｧｲﾙ以外の時
	}else{
		// /fr1に同名ﾌｧｲﾙがあるときは削除する   Delete if same name file exists in /fr1
//======================================
// [NSV3 Porting] Porting changes.
//======================================
#ifdef _LINUX
		memset(temp_fpath, 0, 128);
#endif/*_LINUX*/

		memset(delPath,0,128);
		strcpy(delPath,szFname);
		if(stat(delPath,&sbuf)==0){
//====================================================
// [NSV3 Porting] Porting changes. Corrected command
// by adding space between 'rm' and filename.
//====================================================	
#ifndef _LINUX	//NSV3 Porting :: Not needed.
			_os_delete(delPath, S_IREAD | S_IWRITE );
#else
			sprintf(temp_fpath,"%s %s","rm",delPath);
			system(temp_fpath); //NSV3 Porting ::delete file of same name
#endif /* _LINUX */
		}
//========================================
//[NSV3 Porting] We are not using /fr2
//========================================
#ifndef _LINUX
		// /fr2に同名ﾌｧｲﾙがあるときは削除する  	Delete the same name file if it exists in / fr2
		sprintf(delPath,"%s/%s", ProjeDir2,cFileName);
		if(stat(delPath,&sbuf)==0){
//			_os_delete(delPath, S_IREAD | S_IWRITE );
		}
#endif/*_LINUX*/
	}
	// iniﾌｧｲﾙの時
	if(	bSyubetu == APT_PROFILE){
		if( (fp = fopen( szTmpPath, "w+b" )) == NULL ){
			return FINS_DWNLOAD_FILECRTERR ;
		}
	// iniﾌｧｲﾙ以外の時
	}else{
		if( (fp = fopen( szFname, "w+b" )) == NULL )   {
//======================================================
//[NSV3 Porting]  We are not using /fr2
//======================================================
#ifndef _LINUX
			if((gFr2_fg == 1) && ( bSyubetu == APT_CRTPRG)){
				sprintf(szFname,"%s/%s", ProjeDir2,cFileName);
				if( (fp = fopen( szFname, "w+b" )) == NULL )   {
					return FINS_DWNLOAD_FILECRTERR ;
				}
				tmp_fg2 = 1;
			}
			else{
				return FINS_DWNLOAD_FILECRTERR ;
			}
#else
			return FINS_DWNLOAD_FILECRTERR ;
#endif/*_LINUX*/
		} else {
		}
	}

	size = dwSize;			/*QAC*/

	/* 空き容量チェック */  //Free space check                TBD _LINUX
	freestat.bavail = 0;
//==========================================
// [NSV3 Porting] Not needed for now. TBD
//=========================================
#ifndef _LINUX
	ret = _os_open("/fr1", FAM_DIR, &path);
	if( ret != 0 ){
		_os_close( path );
	}else{
		_os_getstat(path,SS_DISKFREE,&freestat);
		_os_close( path );
	}
#endif/*_LINUX*/
	// iniﾌｧｲﾙの時
	if(	bSyubetu == APT_PROFILE)
	{
		char * destbuf;

		if(size > 0){				//↓mogami01/08/28
			/* NS Ver4 */
			// /r0/にiniﾌｧｲﾙをかく
			len = fwrite( bdat, sizeof( char ), size, fp );
			ret = errno;
		}else{
			ret = size = len = 0;
		}							//↑mogami01/08/28
	}
	else{
		if(size > 0){				//↓mogami01/08/28
			bavail = (size / 512) + 3;
#ifndef _LINUX	//TBD
			if(freestat.bavail >  bavail){	// 空き容量-1024 > 書込サイズ    Free space -1024> write size
#else
			if(1){
#endif
				len = fwrite( bdat, sizeof( char ), size, fp );
				ret = errno;
			}else{
				len = 0;
				ret = 0;
			}
		}else{
			ret = size = len = 0;
		}							//↑mogami01/08/28
	}

	if(len !=size){
		fclose(fp);
		// 保存中のファイルを削除する
//======================================================
// [NSV3 Porting] Not needed.
//=====================================================
#ifndef _LINUX
//		if( _os_delete(	szFname, S_IREAD | S_IWRITE ) != 0 ){
#else
		if(false){
#endif/*_LINUX*/
			return FINS_DWNLOAD_FILEDELERR;
		}
//==========================================
//[NSV3 Porting] /fr2/ is not used.
//==========================================
#ifndef _LINUX
		// Fr2がサポートされているか？
		if((gFr2_fg == 1) && (tmp_fg2== 0)&&( bSyubetu == APT_CRTPRG) ){
			if(strcmp(szPath,ProjeDir)==0){
				sprintf(szFname,"%s/%s", ProjeDir2,cFileName);
				if((fp=fopen( szFname,"w+b"))==NULL){
					return FINS_DWNLOAD_FILECRTERR ;
				}
				freestat.bavail = 0;
				ret = _os_open("/fr2", FAM_DIR, &path);
				if( ret != 0 ){
					_os_close( path );
				}else{
					_os_getstat(path,SS_DISKFREE,&freestat);
					_os_close( path );
				}
				bavail = (size / 512) + 3;
				if(freestat.bavail >  bavail){	// 空き容量-1024 > 書込サイズ
					len = fwrite( bdat, sizeof( char ), size, fp );
					ret = errno;
				}else{
					len = 0;
					ret = 0;
				}
				if(len != size){
					fclose(fp);
//					_os_delete(	szFname, S_IREAD | S_IWRITE );
					if(ret == EOS_WRITE){
						return FINS_DWNLOAD_WRTERR;
					}else{
						return FINS_DWNLOAD_DISKFULL;
					}
				}
				// 正常
			}
			else{
				return FINS_DWNLOAD_FILECRTERR;
			}
		}
		else{
			if(ret == EOS_WRITE){
				return FINS_DWNLOAD_WRTERR;
			}else{
				return FINS_DWNLOAD_DISKFULL;
			}
		}
#endif/*_LINUX*/
		// /fr1でエラーで、有った場合/fr2にセーブ
	}
	fclose(fp);

	/* NS Ver4 */
	// iniﾌｧｲﾙの時、/r0から/fr1にｺﾋﾟｰする  Copy from / r0 to / fr1 when ini file
	if(bSyubetu == APT_PROFILE){
		// /r0のiniﾌｧｲﾙを/fr0/etcにｺﾋﾟｰする    Copy the ini file of r0 to / fr0 / etc
//==============================================
//NSV3 Porting :: Porting changes.
//==============================================
#ifdef _LINUX
		sprintf(command,"mv -f %s %s",szTmpPath,szFname); // -f option is to remove existing files (over write).
#else
		sprintf(command,"copy %s %s -cdo",szTmpPath,szFname);
#endif/*_LINUX*/
		system(command);
		// /r0のiniﾌｧｲﾙを削除する   Delete the ini file of r0
//===================================================
//NSV3 Porting :: Not needed.
//===================================================
#ifndef _LINUX
		_os_delete(szTmpPath, S_IREAD | S_IWRITE );
#endif/*_LINUX*/
	}

	sub.actime	= bcdtotimet( date );
//====================================================
// [NSV3 Porting] for inbuilt utime() function, chgtime
// is not defined, so not using here.
//====================================================
#ifndef _LINUX
	sub.chgtime	 = bcdtotimet( date );
#endif /* _LINUX */	
	sub.modtime = bcdtotimet( date );

	if(utime( szFname,	&sub	)!=0){
		return FINS_DWNLOAD_FILEDATEERR;
	}
	
	// モードのリードライトを全て立てる		'03.9.16 OSK山本
	//====================================================
	// [NSV3 Porting] for /fr0/etc to fat format ,chmod() does not work in fat
	// setting read/write permissions while mounting /fr0/etc
	//====================================================
	if(strstr(szFname,"/fr0/etc/") == NULL)
	{
		if(chmod( szFname, 0x0333 )){
			return FINS_DWNLOAD_FILEDATEERR;
		}
	}
	else
	{
		sync();
	}

	
	return( 0 );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	AptSysFileSave()
//	機能		：	ダウンロードファイル格納処理   Download file storage processing
//	引数		：	pCommDt			受信コマンド先頭アドレス
//				：	pdwStatus		ステータス格納アドレス
//				：	psdMod			動作モード格納アドレス
//	戻り値		：	なし
//	解説		：	システムファイルを格納する。
//-------------------------------------------------------
//	new:hirakui[APT3]
void	AptSysFileSave(
		APtFileDwnLoadFmt2	*pCommDt,
		DWORD				*pdwStatus,
		INT					*psdMod,
		WORD				wFlg)
{
	BYTE		*pSaveBuff;			//	受信データ退避領域
	CHAR		bCommLine[128];		//	システムコマンドライン
//====================================================
// [NSV3 Porting] using inbuilt utime() in utime.h.
// so use the inbuilt utimbuf struct.
//====================================================
#ifndef _LINUX	
	S_UTIMBUF	sub;				//	タイムスタンプ設定用
#else
	struct utimbuf sub;
#endif /* _LINUX */
	/* NS Ver4 */
	CHAR		bSavePathIni[256];		//	iniﾌｧｲﾙのｾｰﾌﾞﾊﾟｽ

	pSaveBuff = (BYTE *)gcDwnLoadFile;

	//	バッファ一杯	Full buffer
	if ( (gstDwnLoadInfo.dwOffsetByte + pCommDt->stDwnHedFmt.dwSize) > FILE_SIZE_MAX ) {

		//	ファイル書込   		Write file
		gstDwnLoadInfo.write_size = (size_t)gstDwnLoadInfo.dwOffsetByte;
		AptSysFileSave_Sub( pCommDt, pdwStatus );
		if ( *pdwStatus ) {
			//	異常終了 			Abnormal termination
			return;
		}

		//	受信データ退避 Received data evacuation
		memcpy( pSaveBuff, pCommDt->date, pCommDt->stDwnHedFmt.dwSize );
		gstDwnLoadInfo.dwOffsetByte = pCommDt->stDwnHedFmt.dwSize;

		// 受信バイト数の更新 Update received byte count
		AptUpdateLoadingSize( pCommDt->stDwnHedFmt.dwSize );
	}
	else {
		//	受信データ退避 Received data evacuation
		memcpy( (pSaveBuff + gstDwnLoadInfo.dwOffsetByte), pCommDt->date, pCommDt->stDwnHedFmt.dwSize );
		gstDwnLoadInfo.dwOffsetByte += pCommDt->stDwnHedFmt.dwSize;

		// 受信バイト数の更新 Update received byte count
		AptUpdateLoadingSize( pCommDt->stDwnHedFmt.dwSize );
	}

	//	1ファイルダウンロード完了   1 File download complete
	if( (pCommDt->stDwnHedFmt.wFlg == 1) && (pCommDt->stDwnHedFmt.dwSize == 0) ) {
		if ( pCommDt->stDwnHedFmt.wFileNo == gstDwnLoadInfo.stSave.wFileSum ) {	//	全ファイル完了   Complete all files
			*psdMod = SD_END;								//	シーケンス終了 End sequence
		}
		else{
			*psdMod = SD_NEXT;								//	1ファイル転送終了（次のファイル受信待ち） 1 File transfer end (next file reception wait)
		}
		// ファイルの保存
		gstDwnLoadInfo.write_size = (size_t)gstDwnLoadInfo.dwOffsetByte;
		AptSysFileSave_Sub( pCommDt, pdwStatus );
		if ( !(*pdwStatus) ) {								//	正常終了
			if(gstDwnLoadInfo.stSave.wFileType == FTYPE_CF){
				CF_close( gstDwnLoadInfo.fp , gstDwnLoadInfo.bSavePath , "w+b" );		//	ファイルClose
				chmod( gstDwnLoadInfo.bSavePath, 0x0333 );
			}else{
				fclose( gstDwnLoadInfo.fp );
				/* NS Ver4 */
				// 画面ﾃﾞｰﾀ1.1MB超えﾌﾗｸﾞをｸﾘｱ
				gWinDataOverMega = 0;
				// iniﾌｧｲﾙの時
				if(chk_ini(gstDwnLoadInfo.stSave.cFileName,
							strlen(gstDwnLoadInfo.stSave.cFileName))==TRUE){
					// iniﾌｧｲﾙの保存先ﾊﾟｽ指定
					// 2003/3/5 iniﾌｧｲﾙ保存先ﾊﾟｽ変更
					if( gstDwnLoadInfo.bKind == APT_ETC ){
						sprintf(bSavePathIni,"%s/%s",APT_ETC_PATH,gstDwnLoadInfo.stSave.cFileName);
					}else if( gstDwnLoadInfo.bKind == APT_OTHER ){
						sprintf(bSavePathIni,"%s/%s",APT_OTHER_PATH,gstDwnLoadInfo.stSave.cFileName);
					}else if( gstDwnLoadInfo.bKind == APT_LDRMT ){
						sprintf(bSavePathIni,"%s/%s",APT_LDRMT_PATH,gstDwnLoadInfo.stSave.cFileName);
					}
					// /fr0/etcのiniﾌｧｲﾙを削除する
//=========================================================
//NSV3 Porting :: Not needed.
//=========================================================
#ifndef _LINUX
//					_os_delete(bSavePathIni, S_IREAD | S_IWRITE );
#endif/*_LINUX*/
					// /r0のiniﾌｧｲﾙを/fr0/etcにｺﾋﾟｰする
//============================================
//NSV3 Porting :: Porting changes.
//============================================
#ifdef _LINUX
					sprintf(bCommLine,"cp %s %s -cdo",gstDwnLoadInfo.bSavePath,bSavePathIni);
#else
					sprintf(bCommLine,"copy %s %s -cdo",gstDwnLoadInfo.bSavePath,bSavePathIni);
#endif/*_LINUX*/
					system(bCommLine);
					// /r0のiniﾌｧｲﾙを削除する
//============================================
// [NSV3 Porting] Not needed.
//===========================================
#ifndef _LINUX
//					_os_delete(gstDwnLoadInfo.bSavePath, S_IREAD | S_IWRITE );
#endif/*_LINUX*/
					strcpy(gstDwnLoadInfo.bSavePath,bSavePathIni);
				}
			}

			//	タイムスタンプ変更
			sub.actime	= bcdtotimet( gstDwnLoadInfo.stSave.date );
//====================================================
// [NSV3 Porting] use inbuilt utime() in utime.h.
// chgtime is not defined here.
//====================================================
#ifndef _LINUX				
			sub.chgtime = bcdtotimet( gstDwnLoadInfo.stSave.date );
#endif /* LINUX */			
			sub.modtime = bcdtotimet( gstDwnLoadInfo.stSave.date );

			// mogami 02/03/26
			if(gstDwnLoadInfo.stSave.wFileType != FTYPE_CF){
				if( utime( gstDwnLoadInfo.bSavePath, &sub ) != 0 ) {
					*pdwStatus = FINS_DWNLOAD_FILEDATEERR;
				}
			}else{
			}
			// モードのリードライトを全て立てる		'03.9.16 OSK山本
			//if(gstDwnLoadInfo.bSavePath[1]=='a' && gstDwnLoadInfo.bSavePath[2] == 't' && gstDwnLoadInfo.bSavePath[3] == '0'){
			//	//CFアクセスのときは、変更しない。
			//}else{
				chmod( gstDwnLoadInfo.bSavePath, 0x0333 );
			//}

			//	書込オフセット リセット
			gstDwnLoadInfo.dwOffsetByte = 0;
		}else{
			if(gstDwnLoadInfo.stSave.wFileType == FTYPE_CF){
				CF_close( gstDwnLoadInfo.fp , gstDwnLoadInfo.bSavePath , "w+b" );		//	ファイルClose
				CF_delete(gstDwnLoadInfo.bSavePath,S_IREAD | S_IWRITE | S_IEXEC);
			}else{
				fclose( gstDwnLoadInfo.fp );
//================================
//NSV3 Porting :: Not needed.
//================================
#ifndef _LINUX
//				_os_delete(	gstDwnLoadInfo.bSavePath, S_IREAD | S_IWRITE );
#endif/*_LINUX*/
			}
		}
	}
}

//-------------------------------------------------------
//	@@@
//	関数名		：	AptSysFileSave_Sub()
//	機能		：	ダウンロードファイル格納処理  Download file storage processing
//	引数		：	pCommDt			受信コマンド先頭アドレス
//				：	pdwStatus		ステータス格納アドレス
//	戻り値		：	なし
//	解説		：	システムファイルを格納する。
//-------------------------------------------------------
//	new:hirakui[APT3]
void	AptSysFileSave_Sub(
		APtFileDwnLoadFmt2	*pCommDt,
		DWORD				*pdwStatus )
{
	char		*destbuf;			//	LF削除データ退避領域
	size_t		dest_size;			//	LF削除後データサイズ

	//	*.INIﾌｧｲﾙならLF削除   Delete LF if INI file
	dest_size = gstDwnLoadInfo.stSave.dwSize;
	if(dest_size > 0){				//↓mogami 01/08/28
		if ( gstDwnLoadInfo.fIniFile ) {
			if((destbuf = (char *)malloc((size_t)dest_size)) == NULL){
				*pdwStatus = FINS_DWNLOAD_MALLOC;
				return;
			}

			//LFを削除した後のデータを得る
//==========================================
// [NSV3 Porting] Porting changes.
//==========================================
#ifdef _LINUX
			if ( ERROR == 1){
#else
			if ( ERROR ==
				APT_removeLF( &dest_size, destbuf, (CHAR *)gcDwnLoadFile, gstDwnLoadInfo.stSave.dwSize ) ) {
#endif/*_LINUX*/
				free(destbuf);
				*pdwStatus = FINS_DWNLOAD_MALLOC;
				return;
			}
		}
		else {
			//LFを削除しないデータをそのまま書き込む
			destbuf = (char *)gcDwnLoadFile;
			dest_size = gstDwnLoadInfo.write_size;
		}

		//	ファイル書込
		int errn = fwrite( destbuf, sizeof( char ), dest_size, gstDwnLoadInfo.fp );
		if(errn == 0){	//NSV3 porting: errno not required : FinsAPT
			*pdwStatus = FINS_DWNLOAD_WRTERR;
		}else{
			*pdwStatus = 0;
		}
	}else{
		*pdwStatus = 0;
	}								//↑mogami 01/08/28
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptUpLoadMain()
//	機能		：	アップロードメイン処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
/** AptUpLoadMain()の詳細説明です。 \n
  * ・バージョン情報の取得しパソコンへ返す。\n
  * @param (FINSHEAD *receiveHead \n
  *		I: 受信ﾍｯﾀﾞ \n
  * @param BYTE *rvdat \n
  *		I: 受信ﾃﾞｰﾀ \n
  * @return BOOL \n
  *		FALSE:異常終了、TRUE:正常終了 \n
  *
  * [2008/03/27][NSV8][アップロード改善][大貫]
*/
//-------------------------------------------------------
BOOL	AptUpLoadMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	APtIDComFmt		*rv;
	BOOL	fSta;
	DWORD	dwStatus;
	WORD	wSno=0;
	INT					upload_flg;
	FILE	*fp;
	BYTE	hash[20];
	char	cFileName[SIZE_EVENTMEM_FILENAME];
	APtUpLoadZokuRvFmt	*upZoku;
	int		ret;

	fSta = TRUE;
	dwStatus=0;
	rv=(APtIDComFmt *)rvdat;

	gbPrjInfo = FALSE;
//===========================================
//NSV3 Porting :: Porting changes.
//==========================================
#ifdef _LINUX
	// V8.66 転送モードアップロード対応
	// 転送モードフラグと転送準備画面フラグの両方が立っていれば転送準備画面を表示。
	// 転送準備画面は、初めてAptUpLoadMain関数が呼ばれた時のみ、表示される。
	if (gbTransModeUploadFlag && gbPrepareFlag)
	{
		u_int32 waitTicks;
		signal_code sigCode;

		AptEventRunModeSave(RUNMODE_PREPARE);	// 転送準備中画面表示設定
//==========================================
//[NSV3 Porting] not required in LINUX
//==========================================
#ifndef _LINUX
		system("load -d /ro_fr0/sys/deiniz;deiniz ro_fr1");
#endif/*_LINUX*/
		gbPrepareFlag=FALSE;

		// Run側の取りこぼしを防ぐために100ms wait
		waitTicks = CLOCKS_PER_SEC / 10;
//====================================================
// [NSV3 Porting] Porting for _os_sleep
//====================================================
#ifndef _LINUX
		_os_sleep(&waitTicks, &sigCode);
#else
		usleep(100*1000);
#endif/*_LINUX*/
	}
#endif/*_LINUX*/
	// アップロード転送問い合わせ
	// NSTrans.datファイルの確認
	memset(cFileName,0,sizeof(cFileName));
	sprintf(cFileName,"%s/%s",PROFILE_PATH,DAT_FILE_NAME);

	if( gQuest_Pass ){ /* Password inquiry availability */
		if( (rv->dwDpid == APTFINS_DPH_UPLOADINFOREQ) || (rv->dwDpid == APTFINS_DPH_UPLOADINFOREQ_CF) ){
			upZoku=(APtUpLoadZokuRvFmt *)rvdat;
			if( ( (rv->dwDpid == APTFINS_DPH_UPLOADINFOREQ) && (upZoku->bSyubetu == APT_CRTPRG) ) ||
				( (rv->dwDpid == APTFINS_DPH_UPLOADINFOREQ_CF) && (strncmp(CfCurrentDir,"/fr1",4) == 0 ) ) ){
				if( GetProjectFileHashcode(hash) == 0 ){		// ハッシュコードあり？
					AptUpLoadErr(FINS_UPLOAD_SNNOERR);
					AptUpLoadZokuSendErr(receiveHead,rvdat,gbAptMode,FINS_UPLOAD_SNNOERR);
					return FALSE;
				}
			}
		}
		gQuest_Pass = 0;
	}

	if((fp = fopen(cFileName,"r")) != NULL){
		upload_flg = fgetc(fp);
		if( upload_flg != '0' ){
			AptUpLoadErr(FINS_UPLOAD_SNNOERR);
			AptUpLoadZokuSendErr(receiveHead,rvdat,gbAptMode,FINS_UPLOAD_SNNOERR);
			fclose(fp);
			return FALSE;
		}
		fclose(fp);
	}

	// ファイル属性コマンドの場合   For file attribute command
	// *CF* mogami 01/09/06
	if(rv->dwDpid == APTFINS_DPH_UPLOADINFOREQ || rv->dwDpid == APTFINS_DPH_UPLOADINFOREQ_CF )
	{
		upZoku=(APtUpLoadZokuRvFmt *)rvdat;
		wSno = upZoku->wSno;
		// 内部状態が分割転送中の場合
		if(gbAptMode == APTMODE_UPLOADREQ){
			// 開始の場合
			memset(&gstUpLoadInfo,0,sizeof(gstUpLoadInfo));
			if(upZoku->wSno == 0){
				if((dwStatus=AptUpLoadMakeSend(receiveHead,rvdat,gbAptMode))!=0){
					AptUpLoadErr(dwStatus);
					AptUpLoadZokuSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
					fSta = FALSE;
				}
				else{
					gbAptMode = APTMODE_UPLOADREQ;		// ファイル転送開始
				}
			}
			else
			{
				AptUpLoadErr(dwStatus);
				AptUpLoadZokuSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
				fSta = FALSE;
			}
		}
		else if(gbAptMode == APTMODE_UP_NEXTFILE ){	// ファイルアップロードシーケンス中

			// 開始の場合
			if(upZoku->wSno == 0){
				// シーケンス中にアップロード初期化を行った事をイベントメモリに書く
				memset(&gstUpLoadInfo,0,sizeof(gstUpLoadInfo));
				AptUpLoadInfoFree(gbAptMode);	//

				if((dwStatus=AptUpLoadMakeSend(receiveHead,rvdat,gbAptMode))!=0){
					AptUpLoadErr(dwStatus);
					AptUpLoadZokuSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
					fSta = FALSE;
				}
				else{
					gbAptMode = APTMODE_UPLOADREQ;		// ファイル転送開始
				}
			}
			else{
			//アロケーションしたエリアの解放
				if( upZoku->wSno == (gstUpLoadInfo.wSno+1)){
				//ダウンロード開始処理
					if((dwStatus=AptUpLoadMakeSend(receiveHead,rvdat,gbAptMode))!=0){
						AptUpLoadErr(dwStatus);
						AptUpLoadZokuSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
						fSta = FALSE;
					}
					else{
						gbAptMode = APTMODE_UPLOADREQ;		// ファイル転送開始
					}
				}
				else
				{
					AptUpLoadErr(FINS_DWNLOAD_SNNOERR);
					AptDwnLoadSendNon(receiveHead,rvdat);
					fSta = FALSE;
				}
			}
		}
		else if(gbAptMode == APTMODE_NON) {
			//アップロード開始処理
			/* NS Ver3 DTA */
			/* ｱｯﾌﾟﾛｰﾄﾞ時か、CFｱｯﾌﾟﾛｰﾄﾞでDTAの時 */
//================================================
//NSV3 Porting :: Porting changes.
//================================================
#ifdef _LINUX
			// V8.66 転送モードアップロード対応
			// 転送モードフラグが立っていれば転送中画面を表示。
			// gbAptModeがAPTMODE_NONの時は、初めてアップロードを実行する時のみ。
			if (gbTransModeUploadFlag) {
				AptEventRunModeSave(RUNMODE_UPLOADING);
			}
#endif/*LINUX*/
			if( (rv->dwDpid == APTFINS_DPH_UPLOADINFOREQ) ){
				memset(cFileName,0x20,SIZE_EVENTMEM_FILENAME);
				AptResetLoadingSize(0);
				AptEventLoadFileNameSave(cFileName);
				// V8以降、Runへの通知は行わない
			}
			if((dwStatus=AptUpLoadMakeSend(receiveHead,rvdat,gbAptMode))!=0){
				AptUpLoadErr(dwStatus);
				AptUpLoadZokuSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
				fSta = FALSE;
			}
			else{
				gbAptMode = APTMODE_UPLOADREQ;		// ファイル転送開始
			}
		}
	}
	else if( rv->dwDpid == APTFINS_DPH_UPLOADDATAREQ || rv->dwDpid == APTFINS_DPH_UPLOADDATAREQ_CF ){
		APtUpLoadDataRvFmt *Upda;
		Upda=(APtUpLoadDataRvFmt *)rvdat;
//==============================================================================
// [NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
		Upda->wSno = SWAPWORD(Upda->wSno);
#endif/*_LINUX*/
		wSno = Upda->wSno;
		if(gbAptMode == APTMODE_UPLOADREQ){
			if(Upda->wSno == gstUpLoadInfo.wSno){	//前回のシリアル番号を受けたときはリトライとみる
				gstUpLoadInfo.wBunkatuCnt --;		//送信完了数を１つ戻す
				if ( ( gstUpLoadInfo.stFile.bFSyubetu >= APT_OS9 ) &&
					( gstUpLoadInfo.stFile.bFSyubetu <= APT_OTHER ) ) {
					gstUpLoadInfo.wSendCnt--;
				// *CF* mogami 01/09/06
				}else if(gstUpLoadInfo.stFile.bFSyubetu == APT_CFFILE){
					gstUpLoadInfo.wSendCnt--;
				}
				dwStatus=AptUpLoadSend(receiveHead,rvdat,gbAptMode);
				fSta = FALSE;
			}
			else if( Upda->wSno != (gstUpLoadInfo.wSno+1)){
				memset(&gstUpLoadInfo,0,sizeof(gstUpLoadInfo));
				// シーケンス番号チェック
				// シーケンスエラー通知
				AptUpLoadErr(FINS_UPLOAD_SNNOERR);
				AptUpLoadDataSendErr(receiveHead,rvdat,gbAptMode,FINS_UPLOAD_SNNOERR);
				fSta = FALSE;
			}
			else {
				//アップロード開始処理
				dwStatus=AptUpLoadSend(receiveHead,rvdat,gbAptMode);

				if(dwStatus== SD_END){
					memset(&gstUpLoadInfo,0,sizeof(gstUpLoadInfo));
					AptUpLoadInfoFree(gbAptMode);	//
					// 全送信完了かのチェック
					gbAptMode = APTMODE_NON;		// 終了
//==========================================
//[NSV3 Porting] Porting changes.
//==========================================
#ifdef _LINUX
					// V8.66 転送モードアップロード対応
					// 転送モードフラグが立っていれば転送終了画面を表示。
					// ただし、アップロードはCFアップロード→画面アップロードの順に実行され、
					// CFアップロード（APTFINS_DPH_UPLOADDATAREQ_CF）でもここが呼ばれるので、
					// 画面アップロード（APTFINS_DPH_UPLOADDATAREQ）が終了した時のみ、終了画面を表示する。
					if ((gbTransModeUploadFlag)
					 && (rv->dwDpid == APTFINS_DPH_UPLOADDATAREQ))
					{
						AptEventRunModeSave(RUNMODE_LOADING_END);
						gbTransModeUploadFlag=FALSE;
					}
#endif/*_LINUX*/
				}
				else if(dwStatus== SD_NEXT) {
					AptUpLoadInfoFree(gbAptMode);	//
					gbAptMode = APTMODE_UP_NEXTFILE;		// 終了
				} else if(dwStatus == SD_CONTINUE){
					// 分割送信の場合：モードの設定
					gbAptMode= APTMODE_UPLOADREQ;
				}
				else	// エラーの場合
				{
					AptUpLoadErr(dwStatus);
					AptUpLoadDataSendErr(receiveHead,rvdat,gbAptMode,dwStatus);
					fSta = FALSE;
				}
			}
		}
		else if(gbAptMode == APTMODE_UP_NEXTFILE ){	// ファイルアップロードシーケンス中
			if(Upda->wSno != gstUpLoadInfo.wSno){	//前回のシリアル番号を受けたときはリトライとみる
				// ファイル情報が到達していない
				AptUpLoadErr(FINS_UPLOAD_FNOERR);
				AptUpLoadDataSendErr(receiveHead,rvdat,gbAptMode,FINS_UPLOAD_FNOERR);
			}else{
				AptUpLoadSendNon(receiveHead,rvdat,gbAptMode);
			}
			fSta = FALSE;
		}
		else if(gbAptMode == APTMODE_NON) {
			if(Upda->wSno != gstUpLoadInfo.wSno){	//前回のシリアル番号を受けたときはリトライとみる
				// ファイル情報が到達していない
				AptUpLoadErr(FINS_UPLOAD_FNOERR);
				AptUpLoadDataSendErr(receiveHead,rvdat,gbAptMode,FINS_UPLOAD_FNOERR);
			}else{
				AptUpLoadSendNon(receiveHead,rvdat,gbAptMode);
			}
			fSta = FALSE;
		}
	}
	// 次回のシーケンス番号チェックのために保存
	if(fSta == TRUE){
		 gstUpLoadInfo.wSno=wSno;
	}
	return( fSta );
}

//	@@@
//	関数名		：	INT AptUpLoadMakeSend()
//	機能		：	アップロード情報の作成処理
//	引数		：
//	戻り値		：
//	解説		：
DWORD	 AptUpLoadMakeSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode)
{
	APtUpLoadZokuRvFmt	*RvInfo;
	APtUpLoadZokuSdFmt	stRsp;
	FINSHEAD		stSendHead;
	DWORD	dwStatus;
	WORD	wLastLen;
	RvInfo = (APtUpLoadZokuRvFmt *)rvdat;

	// 受信データの保存
	memcpy((CHAR *)&gstUpLoadInfo.stSave,RvInfo,sizeof(APtUpLoadZokuRvFmt));
	// ファイル情報の獲得
	if((dwStatus = AptUpLoadFileInfomainMake(RvInfo->cFileName,RvInfo->bSyubetu)) !=0 ){
		memset(&gstUpLoadInfo,0,sizeof(gstUpLoadInfo));
		return(dwStatus);
	}
	else
	{
		// １ファイル分割回数をもとめる。
		gstUpLoadInfo.wBunkatuSuu = gstUpLoadInfo.stFile.dwSize / gwFdaLen;

		// ファイルサイズをグローバルに保存
		if(gbAptMode == APTMODE_NON) {
			DWORD	TotalSize;
			// *CF* mogami 01/09/06
			if ( RvInfo->bSyubetu == APT_CFFILE ){
				dwStatus = AptUpLoadSize_CF(&TotalSize,RvInfo->cFileName);			//	CFﾌｧｲﾙ
			}else if ( ( RvInfo->bSyubetu >= APT_OS9 ) && ( RvInfo->bSyubetu <= APT_OTHER ) ) {
				dwStatus = AptUpLoadSysSize(&TotalSize);			//	ｼｽﾃﾑﾌｧｲﾙ
				/* NS Ver6 */
				TotalSize = gTotalSize;
			} else {
				dwStatus = AptUpLoadSize(&TotalSize);				//	画面データ
				/* NS Ver6 */
//==============================================
// [NSV3 Porting] Porting changes.
//===============================================
#ifdef _LINUX
				// V8.66 転送モードアップロード対応
				// 転送モードフラグが立っている時のみ、ファイルから集めた全ファイルサイズを使用する。
				// ここでサイズを取得すると、プログレスバーを進めることができるようになる。
				// 転送モードフラグが立っていない場合は、既存同等の動作（グローバル変数gTotalSizeから取得）。
				// このグローバル変数gTotalSizeはAptSysDirInfoMain関数にてセットされるため、
				// APTFINS_DPH_SYSINFOREQまたは、APTFINS_DPH_CRTLISTREQが呼ばれた時のみ、有効となる。
				// V8.0より前のバージョンのシステムの場合、APTFINS_DPH_CRTLISTREQがアップロード前に呼ばれる。
				// V8.0以降のバージョンでは、APTFINS_DPH_CRTLISTREQが呼ばれないので、今回の修正が必要。
				// 通常はgTotalSizeには0がセットされているが、運転モードアップロードの場合、
				// プログレスバーを表示する必要がないため、動作的には問題ない。
				if (!gbTransModeUploadFlag) {
				TotalSize = gTotalSize;
			}
#endif/*_LINUX*/
			}
			if(dwStatus != 0){
				return(dwStatus);
			}
			AptResetLoadingSize(TotalSize);
		}

		wLastLen = (gstUpLoadInfo.stFile.dwSize % gwFdaLen);

		if( wLastLen != 0){
			gstUpLoadInfo.wBunkatuSuu ++;
		}

		// ファイル名称の設定
		strcpy(gstUpLoadInfo.stFile.Fname,RvInfo->cFileName);

		// 送信ファイル名をイベントメモリに設定
		AptEventLoadFileNameSave(RvInfo->cFileName);

		// １ファイル分割送信カウンターをクリアー
		gstUpLoadInfo.wBunkatuCnt = 0;

		// ステータスを正常とする
		dwStatus = 0;

		stRsp.stCom.bECode_h=0x00;
		stRsp.stCom.bECode_l=0x00;
	}

	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		if(gcUpLoadFile !=NULL){
			free(gcUpLoadFile);
			gcUpLoadFile=NULL;
		}
		return( 0 );
	}
		// データ部作成
	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.stCom.bUuid,RvInfo->stCom.bUuid,sizeof(stRsp.stCom.bUuid));

	// Dispatch ID 設定
	stRsp.stCom.dwDpid = RvInfo->stCom.dwDpid;

	// Status 設定
	stRsp.stCom.dwStatus = dwStatus;
//====================================================
// [NSV3 Porting] Porting changes. Swap multibyte 
// parameter values.
//====================================================
#ifdef _LINUX
	stRsp.stCom.dwStatus = SWAPLONG(stRsp.stCom.dwStatus);
#endif /* _LINUX */	
	//受信したシリアル番号を設定
	stRsp.wSno=RvInfo->wSno;
#ifdef _LINUX
	stRsp.wSno=SWAPWORD(stRsp.wSno);
#endif /* _LINUX */	
	// ファイル名称の再設定
	strcpy(stRsp.cFileName,RvInfo->cFileName);

	// ファイルサイズの設定
	stRsp.dwSize=gstUpLoadInfo.stFile.dwSize;
#ifdef _LINUX
	stRsp.dwSize= SWAPLONG(stRsp.dwSize);
#endif /* _LINUX */	
	// ファイル日付の設定
	memcpy(stRsp.date,gstUpLoadInfo.stFile.bDate,sizeof(gstUpLoadInfo.stFile.bDate));

	// ファイルの種別の設定
	stRsp.bSyubetu=RvInfo->bSyubetu;
//==============================================================================
// 		[NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
	stRsp.stCom.dwDpid = SWAPLONG(stRsp.stCom.dwDpid);
#endif/*_LINUX*/
	if( sendPC(&stSendHead,(BYTE *)&stRsp,sizeof(APtUpLoadZokuSdFmt)) == FALSE){
		if(gcUpLoadFile !=NULL){
			free(gcUpLoadFile);
			gcUpLoadFile=NULL;
		}
	}
	return( dwStatus );

}

DWORD AptUpLoadSize(DWORD *TotalSize)
{
	INT			i;
	INT			File_num1,File_num2,File_num3;
	INT			File_Sum;
	INT			num;

	i=0;
	File_Sum = 0;
	File_num1 = 0;
	if((File_num1 =AptDirFileNum(APT_CRTPRG))== -1){
		AptEventErrSave(FINS_DIRLIST_CRTERR);
		return( FINS_DIRLIST_CRTERR );
	}
	File_Sum =File_num1;

	File_num2=0;
	if(gFr2_fg == 1){
		if((File_num2 =AptDirFileNum(APT_CRTPRG2))== -1){
			AptEventErrSave(FINS_DIRLIST_CRTERR);
			return( FINS_DIRLIST_CRTERR );
		}
		File_Sum +=File_num2;
	}
	File_num3=0;
	if((File_num3 =AptDirFileNum(APT_PROFILE))== -1){
		AptEventErrSave(FINS_DIRLIST_CRTERR);
		return( FINS_DIRLIST_CRTERR );
	}
	File_Sum +=File_num3;

	if((gCrtFileList = (APFILEINFO *)malloc(File_Sum * sizeof(APFILEINFO)))==NULL){
		// エラーの処理
		AptEventErrSave(FINS_UPLOAD_MALLOC);
		return( FINS_UPLOAD_MALLOC );
	}

	if((num=AptDirInfoGet((WORD)File_num1,APT_CRTPRG,(gCrtFileList)))== -1){
		// エラーの処理
		AptEventErrSave(FINS_DIRLIST_CRTERR);
		return( FINS_DIRLIST_CRTERR );
	}
	if(gFr2_fg == 1){
		// Fr2対象の場合
		if((num=AptDirInfoGet((WORD)File_num2,APT_CRTPRG2,(gCrtFileList+File_num1)))== -1){
			// エラーの処理
			AptEventErrSave(FINS_DIRLIST_CRTERR);
			return( FINS_DIRLIST_CRTERR );
		}
	}
	if((num=AptDirInfoGet((WORD)File_num3,APT_PROFILE,(gCrtFileList+File_num1+File_num2)))== -1){
		// エラーの処理
		AptEventErrSave(FINS_DIRLIST_CRTERR);
		return( FINS_DIRLIST_CRTERR );
	}

	*TotalSize=0;

	for(i=0;i<File_Sum;i++){
		*TotalSize += (gCrtFileList+i)->dwSize;
	}

	if( gCrtFileList!=0){
		free(gCrtFileList);
	}
	return( 0 );
}

DWORD AptUpLoadSize_CF(DWORD *TotalSize,CHAR *cFileName)
{
	struct	stat	sbuf;
	CHAR	FullPath[256];

	sprintf(FullPath,"%s%s",CfCurrentDir,cFileName);
	if(stat(FullPath,&sbuf)!=0){
		return( FINS_DIRLIST_CRTERR );
	}
	*TotalSize=sbuf.st_size;
	return( 0 );
}

//	@@@
//	関数名		：	DWORD AptUpLoadSysSize()
//	機能		：	アップロードファイルサイズ計算(システム)
//	引数		：	なし
//	戻り値		：	アップロードファイル総容量
//	解説		：	アップロードするシステムファイルの総容量を計算する。
DWORD AptUpLoadSysSize(DWORD *TotalSize)
{
	BOOL	fInfo = 0;
	DWORD	dwSize = 0;
	DWORD	ret;
	WORD	wCnt;

	//	システムファイル情報取得
	if ( gSysFileList == NULL ) {
		ret = AptSysDirInfoMake();
		if ( ret != 0 ) {
			return( ret );
		}
		fInfo = 1;
	}

	//	システムファイル総容量計算
	for ( wCnt = 0 ; wCnt < gstSysFileListCtlInfo.wFileNum ; wCnt++ ) {
		dwSize += gSysFileList[wCnt].dwSize;
	}

	//	総容量を返す
	*TotalSize = dwSize;

	if ( fInfo ) {
		free( gSysFileList );
		gSysFileList = NULL;
	}

	return( 0 );
}

//	@@@
//	関数名		：	INT AptUpLoadSend()
//	機能		：	アップロード送信処理
//	引数		：	Finsヘッダー部、データ部、モード
//	戻り値		：
//	解説		：
/*
 * アップロード送信
 * @param (FINSHEAD *receiveHead
 *		I: 受信ヘッダ\n
 * @param BYTE *rvdat
 *		I: 受信データ\n
 * @param WORD wMode
 *		I: モード\n
 * @return INT
 *		SD_CONTINUE / SD_NEXT / SD_END / SD_ERR\n
 *
 * [2008/03/27][NSV8][アップロード改善][大貫]
 * [2008/04/24][NSV8][CB/79][大貫]
 */
INT	AptUpLoadSend(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode)
{
	FINSHEAD		stSendHead;
	APtUpLoadDataRvFmt	*Rsv;	// 受信コマンド
	APtUpLoadDataSdFmt	stRsp;
	INT		sdMod;
	APtIDComFmt	*RvCom;
	DWORD		len;
	DWORD		dwStatus;

	sdMod = SD_CONTINUE;		// 送信モードを分割ありに初期化する

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( SD_ERR );
	}

	// データ部作成
	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;

	// Dispatch ID 設定
	RvCom = (APtIDComFmt *)rvdat;
	stRsp.stCom.dwDpid = RvCom->dwDpid;

	// Status 設定
	stRsp.stCom.dwStatus = 0;

	stRsp.stCom.bECode_h=0x00;
	stRsp.stCom.bECode_l=0x00;

	Rsv	 = (APtUpLoadDataRvFmt *)rvdat;
//====================================================
// [NSV3 Porting] Porting changes.
//====================================================
#ifdef _LINUX
	Rsv->wFileNo = SWAPWORD(Rsv->wFileNo);
#endif/*_LINUX*/
	// UUID 設定
	memcpy(stRsp.stCom.bUuid,RvCom->bUuid,sizeof(stRsp.stCom.bUuid));

	if(gstUpLoadInfo.wBunkatuCnt == gstUpLoadInfo.wBunkatuSuu) {	// 1ファイルアップロード終了の場合
		// 転送ファイル番号をインクリメント
		gstUpLoadInfo.wNo ++;
//====================================================
// [NSV3 Porting] Porting changes.
//====================================================
#ifdef _LINUX		
		stRsp.stUpHedFmt.wFileNo = SWAPWORD(stRsp.stUpHedFmt.wFileNo);
#endif/*_LINUX*/
		stRsp.stUpHedFmt.wFileNo++;
		//ファイルセーブ処理
		if( Rsv->wFileNo == gstUpLoadInfo.stSave.wFileSum){	// 完了
			sdMod = SD_END;							// シーケンス終了
			// V8以降、Runへの通知は行わない
			// 経路を変更してのアップロードを可能とするために、送信元アドレスを無効にする
			gstSendPCInfo.byRcvInfoReq = 0;
		}
		else{
			// 転送ファイル番号の設定
			gstUpLoadInfo.wNo=stRsp.stUpHedFmt.wFileNo;
			sdMod = SD_NEXT;						// 1ファイル転送終了（次のファイル受信まち）
		}
		// １ファイル送信終了
		// 受信したシリアル番号を設定
		stRsp.stUpHedFmt.wSno= Rsv->wSno;
		// １ファイル送信完了
		stRsp.stUpHedFmt.wFlg=1;
		// 送信データ長
		stRsp.stUpHedFmt.dwSize=0;
	}
	else {
		// ファイルのロード処理
		BYTE	*file;
		DWORD	Offset;

		file = (BYTE *)gcUpLoadFile;
		// データの最終送信か？
		if( (gstUpLoadInfo.wBunkatuSuu-1) == (gstUpLoadInfo.wBunkatuCnt)){
			// 残りのデータ長を設定
			len = gstUpLoadInfo.stFile.dwSize - (gstUpLoadInfo.wBunkatuCnt * gwFdaLen);
		}
		else{
			// 送信データ長
			len = gwFdaLen;
		}

		// 送信バイト数の更新
		AptUpdateLoadingSize((WORD)len);

		//	システムファイル転送
		if ( ( gstUpLoadInfo.stFile.bFSyubetu >= APT_OS9 ) &&
			( gstUpLoadInfo.stFile.bFSyubetu <= APT_OTHER ) ) {
			//	１回読み出し分のデータ転送終了
			if ( gstUpLoadInfo.wSendNum == gstUpLoadInfo.wSendCnt ) {
				//	次の読み出しデータあり
				if ( gstUpLoadInfo.wReadNum ) {
					dwStatus = AptUpLoadSysFileRead( gstUpLoadInfo.stSave.cFileName );
					if ( dwStatus != 0 ) {
						free( gcUpLoadFile );
						gcUpLoadFile = NULL;
						return( dwStatus );
					}
				}
			}
			Offset = (gstUpLoadInfo.wSendCnt * gwFdaLen);
		}
		else if( gstUpLoadInfo.stFile.bFSyubetu == APT_CFFILE ){
			//	１回読み出し分のデータ転送終了
			if ( gstUpLoadInfo.wSendNum == gstUpLoadInfo.wSendCnt ) {
				//	次の読み出しデータあり
				if ( gstUpLoadInfo.wReadNum ) {
					dwStatus = AptUpLoadCfFileRead( gstUpLoadInfo.stSave.cFileName );
					if ( dwStatus != 0 ) {
						free( gcUpLoadFile );
						gcUpLoadFile = NULL;
						return( dwStatus );
					}
				}
			}
			Offset = (gstUpLoadInfo.wSendCnt * gwFdaLen);
		}
		else {
			Offset = (gstUpLoadInfo.wBunkatuCnt * gwFdaLen);
		}
		//	送信データコピー
		memcpy(stRsp.date,(file+Offset),len);

		//	送信回数カウントアップ
		gstUpLoadInfo.wBunkatuCnt++;
		if ( ( gstUpLoadInfo.stFile.bFSyubetu >= APT_OS9 ) &&
			( gstUpLoadInfo.stFile.bFSyubetu <= APT_OTHER ) ) {
			gstUpLoadInfo.wSendCnt++;
		}
		if(gstUpLoadInfo.stFile.bFSyubetu == APT_CFFILE){
			gstUpLoadInfo.wSendCnt++;
		}

		// 受信したシリアル番号を設定
		stRsp.stUpHedFmt.wSno= Rsv->wSno;
		// １ファイル送信継続
		stRsp.stUpHedFmt.wFlg=0;
		// 受信したファイル番号の設定
		stRsp.stUpHedFmt.wFileNo=Rsv->wFileNo;
		// 送信データ長
		stRsp.stUpHedFmt.dwSize=len;
	}
	len = sizeof(APtSdComFmt)+sizeof(APtUpLoadDataHedSdFmt)+stRsp.stUpHedFmt.dwSize;
//====================================================
// [NSV3 Porting] Porting changes. Swap all multibyte
// variable values.
//====================================================
#ifdef _LINUX
	stRsp.stCom.dwDpid = SWAPLONG(stRsp.stCom.dwDpid);			//NSV3 porting: swap : FinsAPT
	stRsp.stUpHedFmt.wSno = SWAPWORD(stRsp.stUpHedFmt.wSno);
	stRsp.stUpHedFmt.dwSize = SWAPLONG(stRsp.stUpHedFmt.dwSize);
	stRsp.stCom.dwStatus = SWAPLONG(stRsp.stCom.dwStatus);
	stRsp.stUpHedFmt.dummy = SWAPWORD(stRsp.stUpHedFmt.dummy);
	stRsp.stUpHedFmt.wFileNo = SWAPWORD(stRsp.stUpHedFmt.wFileNo);
	stRsp.stUpHedFmt.wFlg = SWAPWORD(stRsp.stUpHedFmt.wFlg);
#endif/*LINUX*/
	if( sendPC(&stSendHead,(BYTE *)&stRsp,(WORD)len)==FALSE){
		return( SD_ERR );
	}

	return( sdMod );
}

//	@@@
//	関数名		：	INT AptUpLoadSendNon()
//	機能		：	アップロード送信処理
//	引数		：	Finsヘッダー部、データ部、モード
//	戻り値		：
//	解説		：
/** AptUpLoadSendNon()の詳細説明です。 \n
  * ・ｱｯﾌﾟﾛｰﾄﾞのﾘﾄﾗｲ処理に対するﾊﾟｿｺﾝへのﾚｽﾎﾟﾝｽを返す。\n
  * @param (FINSHEAD *receiveHead \n
  *		I: 受信ﾍｯﾀﾞ \n
  * @param BYTE *rvdat \n
  *		I: 受信ﾃﾞｰﾀ \n
  * @param WORD wMode \n
  *		I: 未使用 \n
  * @return INT \n
  *		INT:-1:異常終了、1:継続あり終了、0:継続なし終了 \n
*/

INT	AptUpLoadSendNon(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode)
{

	FINSHEAD		stSendHead;
	APtUpLoadDataRvFmt	*Rsv;	// 受信コマンド
	APtUpLoadDataSdFmt	stRsp;
	INT		sdMod;
	APtIDComFmt	*RvCom;
	DWORD		len;

	sdMod = SD_CONTINUE;		// 送信モードを分割ありに初期化する

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( SD_ERR );
	}

	// データ部作成
	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;


	// Dispatch ID 設定
	RvCom = (APtIDComFmt *)rvdat;
	stRsp.stCom.dwDpid = RvCom->dwDpid;

	// Status 設定
	stRsp.stCom.dwStatus = 0;

	stRsp.stCom.bECode_h=0x00;
	stRsp.stCom.bECode_l=0x00;

	Rsv	 = (APtUpLoadDataRvFmt *)rvdat;
	// UUID 設定
	memcpy(stRsp.stCom.bUuid,RvCom->bUuid,sizeof(stRsp.stCom.bUuid));

	//ファイルセーブ処理
	if( Rsv->wFileNo == gstUpLoadInfo.stSave.wFileSum){	// 完了
		sdMod = SD_END;							// シーケンス終了
	}
	else{
		// 転送ファイル番号の設定
		gstUpLoadInfo.wNo=stRsp.stUpHedFmt.wFileNo;
		sdMod = SD_NEXT;						// 1ファイル転送終了（次のファイル受信まち）
	}
	// 受信したシリアル番号を設定
	stRsp.stUpHedFmt.wSno= Rsv->wSno;
	// １ファイル送信完了
	stRsp.stUpHedFmt.wFlg=1;
	// 送信データ長
	stRsp.stUpHedFmt.dwSize=0;

	len = sizeof(APtSdComFmt)+sizeof(APtUpLoadDataHedSdFmt)+stRsp.stUpHedFmt.dwSize;

	if( sendPC(&stSendHead,(BYTE *)&stRsp,(WORD)len)==FALSE){
		return( SD_ERR );
	}

	return( sdMod );
}

//	@@@
//	関数名		：	void AptUpLoadErr()
//	機能		：	アップロードエラー設定処理
//	引数		：	無し
//	戻り値		：	無し
//	解説		：
void AptUpLoadErr(DWORD dwStatus)
{
	memset(&gstUpLoadInfo,0,sizeof(gstUpLoadInfo));
	AptEventErrSave(dwStatus);				// イベントメモリーへエラーの通知
	gbAptMode = APTMODE_NON;				// 終了
}

//	@@@
//	関数名		：	BOOL AptUpLoadZokuSendErr()
//	機能		：	アップロード属性応答エラー処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
BOOL	AptUpLoadZokuSendErr(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode,DWORD dwStatus)
{
	FINSHEAD		stSendHead;
	APtUpLoadZokuRvFmt	*Rsv;	// 受信コマンド
	APtUpLoadZokuSdFmt	stRsp;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( FALSE );
	}

	Rsv = (APtUpLoadZokuRvFmt *)rvdat;
	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.stCom.bUuid,stRsp.stCom.bUuid,sizeof(stRsp.stCom.bUuid));

	// Dispatch ID 設定
	stRsp.stCom.dwDpid = Rsv->stCom.dwDpid;

	// Status 設定
	stRsp.stCom.dwStatus = dwStatus;

	stRsp.stCom.bECode_h=(dwStatus >> 8);
	stRsp.stCom.bECode_l=dwStatus;

	//受信したシリアル番号を設定
	stRsp.wSno=Rsv->wSno;

	if( sendPC(&stSendHead,(BYTE *)&stRsp,sizeof(APtUpLoadZokuSdFmt))){
		return( FALSE );
	}
	return( TRUE );
}

//	@@@
//	関数名		：	BOOL AptUpLoadDataSendErr()
//	機能		：	アップロード属性応答エラー処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
BOOL	AptUpLoadDataSendErr(FINSHEAD *receiveHead,BYTE *rvdat,WORD wMode,DWORD dwStatus)
{

	FINSHEAD		stSendHead;
	APtUpLoadDataRvFmt	*Rsv;	// 受信コマンド
	APtUpLoadDataSdFmt	stRsp;
	WORD		wlen;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return( FALSE );
	}

	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;

	Rsv = (APtUpLoadDataRvFmt *)rvdat;

	// UUID 設定
	memcpy(stRsp.stCom.bUuid,stRsp.stCom.bUuid,sizeof(stRsp.stCom.bUuid));

	// Dispatch ID 設定
	stRsp.stCom.dwDpid = Rsv->stCom.dwDpid;

	// Status 設定
	stRsp.stCom.dwStatus = dwStatus;

	stRsp.stCom.bECode_h=(dwStatus >> 8);
	stRsp.stCom.bECode_l=dwStatus;

	//受信したファイル番号を設定
	stRsp.stUpHedFmt.wFileNo=Rsv->wFileNo;

	//1ファイル転送完了フラグを０に設定
	stRsp.stUpHedFmt.wFlg=0;

	//受信したシリアル番号を設定
	stRsp.stUpHedFmt.wSno=Rsv->wSno;

	wlen = sizeof(APtFileInfoUpFmt)+ sizeof(APtUpLoadDataHedSdFmt);
	if( sendPC(&stSendHead,(BYTE *)&stRsp,wlen)){
		return( FALSE );
	}
	return( TRUE );
}

VOID AptUpLoadInfoFree(BYTE gbAptMode)
{
	if(gcUpLoadFile != NULL ){
		free(gcUpLoadFile);
		gcUpLoadFile=NULL;
	}
}

//-------------------------------------------------------
//	@@@
//	関数名		：	DWORD AptUpLoadFileInfomainMake()
//	機能		：	アップロード要求ファイル情報取得処理
//	引数		：	ファイル名、種別
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
DWORD AptUpLoadFileInfomainMake(CHAR *cFileName,BYTE bSyubetu)
{
	INT	i,no,sta;
	CHAR	szPath[128];
	CHAR	szFname[128];
	struct	stat	sbuf;
	DWORD	dwStatus;			//	add:hirakui[PAT3]

	if(bSyubetu != APT_CFFILE){
		if( bSyubetu == APT_CRTPRG){
			if(chk_ini(cFileName,strlen(cFileName))==TRUE){
				bSyubetu = APT_PROFILE;
			}
		}

		for(i=0;i<MAXPATH;i++){
			if( bSyubetu == gbFSyubetu[i]){
				no = i;
				sta = 1;
				break;
			}
		}
		memset(szPath,0,sizeof(szPath));
		// iniﾌｧｲﾙをｱｯﾌﾟﾛｰﾄﾞする時は、/r0/etcからｱｯﾌﾟﾛｰﾄﾞする
		strcpy(szPath, gcPathName[no]);
		memset(szFname,0,sizeof(szFname));

		sprintf(szFname,"%s/%s", szPath,cFileName);
	}else{
		sprintf(szFname,"%s%s",CfCurrentDir,cFileName);
	}
	if(stat(szFname,&sbuf)!=0){
		if(strcmp(szPath,ProjeDir)==0){

			if( gFr2_fg == 1){
				memset(szPath,0,sizeof(szPath));
				strcpy(szPath,ProjeDir2);
				memset(szFname,0,sizeof(szFname));
				sprintf(szFname,"%s/%s", szPath,cFileName);
				memset(&sbuf,0,sizeof(sbuf));
				if(stat(szFname,&sbuf)!=0){
				}
			}
		}
	}
	// ファイル情報の作成
	struct tm  *time_write;
	F_BCD_TIME Bcdtm;

	// ファイル名の保存
	strcpy(gstUpLoadInfo.stFile.Fname,cFileName);
	// ファイルサイズの保存
	gstUpLoadInfo.stFile.dwSize=sbuf.st_size;
//====================================================
// [NSV3 Porting] use tv_sec variable name instead
// of macro name 'st_mtime'
//====================================================
#ifdef _LINUX
	time_write =localtime( &sbuf.st_mtim.tv_sec  );
#else
	time_write =localtime( &sbuf.st_mtime  );
#endif/*_LINUX*/
	FileTimeToBCD((WORD)(time_write->tm_year+1900),
							(WORD)(time_write->tm_mon+1),
							(WORD)time_write->tm_mday,
							(WORD)time_write->tm_hour,
							(WORD)time_write->tm_min,
							(WORD)time_write->tm_sec,
							&Bcdtm);
	gstUpLoadInfo.stFile.bDate[0]=Bcdtm.bYear[0];	// 年
	gstUpLoadInfo.stFile.bDate[1]=Bcdtm.bYear[1];	// 年
	gstUpLoadInfo.stFile.bDate[2]=Bcdtm.bMth;		// 月
	gstUpLoadInfo.stFile.bDate[3]=Bcdtm.bDay;		// 日
	gstUpLoadInfo.stFile.bDate[4]=Bcdtm.bHr;		// 時
	gstUpLoadInfo.stFile.bDate[5]=Bcdtm.bMnt;		// 分
	gstUpLoadInfo.stFile.bDate[6]=Bcdtm.bSec;		// 秒
	// ファイル種別の保存
	gstUpLoadInfo.stFile.bFSyubetu=bSyubetu;

	//	アップロード対象ファイルがシステムファイル
	if ( ( bSyubetu >= APT_OS9 ) && ( bSyubetu <= APT_OTHER ) ) {
		//	システムファイルOpen
		dwStatus = AptUpLoadSysFileRead( szFname );
		if ( dwStatus != 0 ) {
			free( gcUpLoadFile );
			gcUpLoadFile=NULL;
		}
		return( dwStatus );
	}else if(bSyubetu == APT_CFFILE){
		//	システムファイルOpen
		dwStatus = AptUpLoadCfFileRead( szFname );
		if ( dwStatus != 0 ) {
			free( gcUpLoadFile );
			gcUpLoadFile=NULL;
		}
		return( dwStatus );
	}

	// ファイルデータの確保
	// アロケーション

	if(sbuf.st_size > 0){					//↓mogami01/08/28
		if((gcUpLoadFile = (CHAR *)malloc(sbuf.st_size))==NULL){
			return( FINS_UPLOAD_MALLOC );
		}
		if(AptUpLoadFileRead(szFname,(BYTE *)gcUpLoadFile,sbuf.st_size)==FALSE){
			free(gcUpLoadFile);
			gcUpLoadFile=NULL;
			return( FINS_UPLOAD_FILEGETERR );
		}
//=========================================================================
//NSV3 porting: not required this if block as APT lib not used : FinsAPT
//=========================================================================
#if 0
		if(	bSyubetu == APT_PROFILE)
		{
			char * destbuf;
			size_t dest_size;
//=============================================
//NSV3 Porting :: Porting changes.
//============================================
#ifdef _LINUX
			dest_size = 0;
#else
			dest_size = APT_getLFbufsiz( gcUpLoadFile, sbuf.st_size );	/*QAC*/
#endif/*_LINUX*/
			if((destbuf = (char *)malloc(dest_size)) == NULL){
				free(gcUpLoadFile);
				gcUpLoadFile=NULL;
				return( FINS_UPLOAD_MALLOC );
			}
//==============================================
//NSV3 Porting :: Porting changes.
//==============================================
#ifdef _LINUX
			if (ERROR == 1){//APT_addLF(&dest_size, destbuf, gcUpLoadFile, (size_t)sbuf.st_size)) {
#else
			if (ERROR == APT_addLF(&dest_size, destbuf, gcUpLoadFile, (size_t)sbuf.st_size)) {
#endif/*_LINUX*/
				free(gcUpLoadFile);
				gcUpLoadFile=NULL;
				free(destbuf);
				return( FINS_UPLOAD_MALLOC );
			}
			// 変換後のファイルサイズの保存
			gstUpLoadInfo.stFile.dwSize= dest_size;
			// アップロードファイルの変換前データのアロケーションを解放する
			free( gcUpLoadFile);
			// 再度アロケーションする
			if((gcUpLoadFile = (CHAR *)malloc(dest_size))==NULL){
				free( destbuf);
				return( FINS_UPLOAD_MALLOC );
			}
			memcpy((CHAR *)gcUpLoadFile,destbuf,dest_size);
			free( destbuf);
		}
#endif/*_LINUX*/
	}
	return( 0 );
}

//	@@@
//	関数名		：	BOOL AptUpLoadFileRead()
//	機能		：	フィル読み込み処理
//	引数		：	無し
//	戻り値		：	無し
//	解説		：	ファイルを読み込みあらかじめファイルサイズで
//					アロケーションしたエリアに書き込む
//					ファイルサイズのチェックをした方がベストかも？
BOOL AptUpLoadFileRead(CHAR *cFileName,BYTE *bdat,DWORD Size)
{
	INT		no;			/*QAC*/
	FILE	*fp;
	WORD	len;		/*QAC*/
	int		ret;
	int		offset;
	char	buf[256];

	// ファイルを読み込む
	if( (fp = fopen(cFileName, "rb")) != NULL )
	{
		offset = 0;
		while( !feof( fp ) )
		{
			ret = fread( buf, sizeof( char ), 256, fp );
			if( ret < 0 ){
				fclose(fp);
				return( FALSE);
			}
			else {
				memcpy(&bdat[offset],buf,ret);
				offset += ret;
			}
		}
		fclose(fp);
	}
	return( TRUE );
}

//	@@@
//	関数名		：	DWORD	AptUpLoadSysFileRead()
//	機能		：	システムファイルOpen処理
//	引数		：	Openファイルパス
//	戻り値		：	無し
//	解説		：	指定されたシステムファイルをOpenし、
//					アロケーションしたエリアに読み込む。
//					ファイルサイズが1MB以下なら、全データを読み込み、
//					ファイルはCloseする。
//	new:hirakui[APT3]
DWORD	AptUpLoadSysFileRead(
		CHAR	*pcFileName )
{
	int		iCnt, iRead, iRd_ret, iOffset;
	char	*destbuf;
	size_t	dest_size;
	size_t	amari_size;
	DWORD	dwAlloc_size;
	char	buf[256];

	if ( gcUpLoadFile == NULL ) {
		//	INIﾌｧｲﾙ ﾁｪｯｸ
		gstUpLoadInfo.fIniFile = chk_ini( pcFileName, strlen( pcFileName ) );

		//	アロケーションサイズとファイル読出回数を求める
		gstUpLoadInfo.wSendNum = FILE_SIZE_MAX / gwFdaLen;
		gstUpLoadInfo.dwRead_size = gwFdaLen * gstUpLoadInfo.wSendNum;
		//	ファイルサイズ 1MB Over
		if ( gstUpLoadInfo.stFile.dwSize > gstUpLoadInfo.dwRead_size ) {
			gstUpLoadInfo.wReadNum = gstUpLoadInfo.stFile.dwSize / gstUpLoadInfo.dwRead_size;
			if ( gstUpLoadInfo.stFile.dwSize % gstUpLoadInfo.dwRead_size ) {
				gstUpLoadInfo.wReadNum++;
			}
		}
		//	ファイルサイズ 1MB Under
		else {
			gstUpLoadInfo.dwRead_size = gstUpLoadInfo.stFile.dwSize;
			gstUpLoadInfo.wReadNum = 1;
			gstUpLoadInfo.wSendNum = gstUpLoadInfo.stFile.dwSize / gwFdaLen;
			if ( gstUpLoadInfo.stFile.dwSize % gwFdaLen ) {
				gstUpLoadInfo.wSendNum++;
			}
		}
		if(gstUpLoadInfo.dwRead_size > 0){			//↓mogami01/08/28
			//	アロケーションする
			gcUpLoadFile = (CHAR *)malloc( gstUpLoadInfo.dwRead_size );
			if ( gcUpLoadFile == NULL ) {
				return( FINS_UPLOAD_MALLOC );
			}
		}else{
			gcUpLoadFile = NULL;
		}											//↑mogami01/08/28
		//	ファイルOpen
		if ( ( gstUpLoadInfo.fp = fopen( pcFileName, "rb" ) ) == NULL ) {
			return( FINS_UPLOAD_FILEGETERR );
		}
	}

	//	ファイルRead
	iOffset = 0;
	iRead = gstUpLoadInfo.dwRead_size >> 8;
	for ( iCnt = 0 ; iCnt < iRead ; iCnt++ ) {
		iRd_ret = fread( buf, sizeof( char ), 256, gstUpLoadInfo.fp );
		if ( iRd_ret < 0 ) {
			fclose( gstUpLoadInfo.fp );
			return( FINS_UPLOAD_FILEGETERR );
		}
		else {
			memcpy( &(gcUpLoadFile[iOffset]), buf, iRd_ret );
			iOffset += iRd_ret;
		}
	}
	//	余り読み出し
	amari_size = gstUpLoadInfo.dwRead_size & 0xFF;
	if ( amari_size ) {
		iRd_ret = fread( buf, sizeof( char ), amari_size, gstUpLoadInfo.fp );
		if ( iRd_ret < 0 ) {
			fclose( gstUpLoadInfo.fp );
			return( FINS_UPLOAD_FILEGETERR );
		}
		else {
			memcpy( &(gcUpLoadFile[iOffset]), buf, iRd_ret );
		}
	}

	//	全データ読出終了
	if ( gstUpLoadInfo.wReadNum == 1 ) {
		fclose( gstUpLoadInfo.fp );
	}

	if(gstUpLoadInfo.dwRead_size > 0){			//↓mogami01/08/28
		//	INIファイル LF追加（INIファイルが1MB を超える事はありえない）
		if ( gstUpLoadInfo.fIniFile == TRUE ) {
//========================================
//NSV3 Porting :: Porting changes.
//========================================
#ifdef _LINUX
			dest_size = 0;
#else
			dest_size = APT_getLFbufsiz( gcUpLoadFile, gstUpLoadInfo.stFile.dwSize );
#endif/*_LINUX*/
			destbuf = (char *)malloc(dest_size);
			if ( destbuf == NULL ) {
				fclose( gstUpLoadInfo.fp );
				free( gcUpLoadFile );
				gcUpLoadFile = NULL;
				return( FINS_UPLOAD_MALLOC );
			}
//==================================
//NSV3 Porting :: Porting changes.
//==================================
#ifdef _LINUX
			if (ERROR == 1){
#else
			if (ERROR == APT_addLF(&dest_size, destbuf, gcUpLoadFile,
									(size_t)gstUpLoadInfo.stFile.dwSize )) {

#endif/*_LINUX*/
				fclose( gstUpLoadInfo.fp );
				free( gcUpLoadFile );
				gcUpLoadFile = NULL;
				free( destbuf );
				return( FINS_UPLOAD_MALLOC );
			}

			//	変換後のファイルサイズ/送信回数の保存
			gstUpLoadInfo.stFile.dwSize = dest_size;
			gstUpLoadInfo.wSendNum = gstUpLoadInfo.stFile.dwSize / gwFdaLen;
			if ( gstUpLoadInfo.stFile.dwSize % gwFdaLen ) {
				gstUpLoadInfo.wSendNum++;
			}

			//	再度アロケーションする
			gcUpLoadFile = (CHAR *)realloc( gcUpLoadFile, dest_size );
			if ( gcUpLoadFile == NULL ) {
				fclose( gstUpLoadInfo.fp );
				free( destbuf);
				return( FINS_UPLOAD_MALLOC );
			}
			memcpy( (CHAR *)gcUpLoadFile, destbuf, dest_size );
			free( destbuf );
		}
	}

	//	送信回数リセット
	gstUpLoadInfo.wSendCnt = 0;

	//	読出回数カウントダウン
	gstUpLoadInfo.wReadNum--;

	//	最終読み出しデータ長 更新
	if ( gstUpLoadInfo.wReadNum == 1 ) {
		gstUpLoadInfo.dwRead_size = gstUpLoadInfo.stFile.dwSize % gstUpLoadInfo.dwRead_size;
	}

	return( 0x00 );
}

//	@@@
//	関数名		：	DWORD	AptUpLoadCfFileRead()
//	機能		：	システムファイルOpen処理
//	引数		：	Openファイルパス
//	戻り値		：	無し
//	解説		：	指定されたシステムファイルをOpenし、
//					アロケーションしたエリアに読み込む。
//					ファイルサイズが1MB以下なら、全データを読み込み、
//					ファイルはCloseする。
DWORD	AptUpLoadCfFileRead(
		CHAR	*pcFileName )
{
	int		iCnt, iRead, iRd_ret, iOffset;
	char	*destbuf;
	size_t	dest_size;
	size_t	amari_size;
	DWORD	dwAlloc_size;
	char	buf[256];

	if ( gcUpLoadFile == NULL ) {
		//	アロケーションサイズとファイル読出回数を求める
		// NS Ver3 DTA 02/10/18
		gstUpLoadInfo.wSendNum = FILE_SIZE_MAX_CF / gwFdaLen;
		gstUpLoadInfo.dwRead_size = gwFdaLen * gstUpLoadInfo.wSendNum;
		//	ファイルサイズ 1MB Over
		if ( gstUpLoadInfo.stFile.dwSize > gstUpLoadInfo.dwRead_size ) {
			gstUpLoadInfo.wReadNum = gstUpLoadInfo.stFile.dwSize / gstUpLoadInfo.dwRead_size;
			if ( gstUpLoadInfo.stFile.dwSize % gstUpLoadInfo.dwRead_size ) {
				gstUpLoadInfo.wReadNum++;
			}
		}
		//	ファイルサイズ 1MB Under
		else {
			gstUpLoadInfo.dwRead_size = gstUpLoadInfo.stFile.dwSize;
			gstUpLoadInfo.wReadNum = 1;
			gstUpLoadInfo.wSendNum = gstUpLoadInfo.stFile.dwSize / gwFdaLen;
			if ( gstUpLoadInfo.stFile.dwSize % gwFdaLen ) {
				gstUpLoadInfo.wSendNum++;
			}
		}
		if(gstUpLoadInfo.dwRead_size > 0){			//↓mogami01/08/28
			//	アロケーションする
			gcUpLoadFile = (CHAR *)malloc( gstUpLoadInfo.dwRead_size );
			if ( gcUpLoadFile == NULL ) {
				return( FINS_UPLOAD_MALLOC );
			}
		}else{
			gcUpLoadFile = NULL;
		}											//↑mogami01/08/28
		//	ファイルOpen
		if ( ( gstUpLoadInfo.fp = CF_open( pcFileName, "rb" ) ) == NULL ) {
			return( FINS_UPLOAD_FILEGETERR );
		}
	}

	//	ファイルRead
	iOffset = 0;
	iRead = gstUpLoadInfo.dwRead_size >> 8;
	for ( iCnt = 0 ; iCnt < iRead ; iCnt++ ) {
		iRd_ret = fread( buf, sizeof( char ), 256, gstUpLoadInfo.fp );
		if ( iRd_ret < 0 ) {
			CF_close( gstUpLoadInfo.fp , pcFileName, "rb" );
			return( FINS_UPLOAD_FILEGETERR );
		}
		else {
			memcpy( &(gcUpLoadFile[iOffset]), buf, iRd_ret );
			iOffset += iRd_ret;
		}
	}
	//	余り読み出し
	amari_size = gstUpLoadInfo.dwRead_size & 0xFF;
	if ( amari_size ) {
		iRd_ret = fread( buf, sizeof( char ), amari_size, gstUpLoadInfo.fp );
		if ( iRd_ret < 0 ) {
			CF_close( gstUpLoadInfo.fp , pcFileName, "rb" );
			return( FINS_UPLOAD_FILEGETERR );
		}
		else {
			memcpy( &(gcUpLoadFile[iOffset]), buf, iRd_ret );
		}
	}

	//	全データ読出終了
	if ( gstUpLoadInfo.wReadNum == 1 ) {
		CF_close( gstUpLoadInfo.fp , pcFileName, "rb" );
	}

	//	送信回数リセット
	gstUpLoadInfo.wSendCnt = 0;

	//	読出回数カウントダウン
	gstUpLoadInfo.wReadNum--;

	//	最終読み出しデータ長 更新
	if ( gstUpLoadInfo.wReadNum == 1 ) {
		gstUpLoadInfo.dwRead_size = gstUpLoadInfo.stFile.dwSize % gstUpLoadInfo.dwRead_size;
	}

	return( 0x00 );
}

//	@@@
//	関数名		：	IPIPrjHandle AptIPIOpenPrj()
//	機能		：	プロジェクトファイルOPEN共通処理
//	引数		：	IPIハンドル
//	戻り値		：	OPENハンドル
//	解説		：
IPIPrjHandle AptIPIOpenPrj(IPIHandle Handle)
{

	IPIPrjHandle Prj;
	CHAR	prjname[128];
	CHAR	fname[128];

	memset(prjname,0,sizeof(prjname));
	memset(fname,0,sizeof(fname));

	Prj=NULL;
	if(search_ipp(ProjeDir,fname)==TRUE){
		sprintf(prjname,"%s/%s",ProjeDir,fname);
		Prj = IPIOpenPrj( Handle, prjname );
	}
	if ( (Prj == NULL) && (gFr2_fg== 1) ){
		memset(prjname,0,sizeof(prjname));
		memset(fname,0,sizeof(fname));
		if(search_ipp(ProjeDir2,fname)==TRUE){
			sprintf(prjname,"%s/%s",ProjeDir2,fname);
			Prj = IPIOpenPrj( Handle, prjname );
		}
	}
	return( Prj );
}

//	@@@
//	関数名		：	int AptGetPrjDispSize()
//	機能		：	ディスプレイサイズ情報取得処理
//	引数		：	OUTPUT:画面X、Y座標
//	戻り値		：	正常：０
//				：	異常：－1
//	解説		：
int AptGetPrjDispSize(long *SizeX,long *SizeY)
{
	u_int32		   stat;
	int				ret;

	*SizeX = 0;
	*SizeY = 0;
	ret = 0;
	if(chk_LCD_Size( &stat )== TRUE){
		if( stat == DS_800x600){
			*SizeX = 800;
			*SizeY = 600;
		}
		else if(stat == DS_640x480){
			*SizeX = 640;
			*SizeY = 480;
		}
		else if(stat == DS_320x240){
			*SizeX = 320;
			*SizeY = 240;
		}
		else{
			ret = -1;
		}
	}
	else{
		ret = -1;
	}
	 return( ret );
}

//　@@@
//　関数名		：	chk_LCD_Size()
//　機能		：　LCD表示サイズ判別
//　引数		：　u_int32 *stat　：　返却値ポインタ
//						・戻り値がTRUEの時　：　LCD表示サイズコード
//													DS_800x600	0	/* LCD表示サイズ800x600 */
//													DS_640x480	1	/* LCD表示サイズ640x480 */
//													DS_320x240	2	/* LCD表示サイズ320x240 */
//													DS_UNKNOWN	0xFF /* LCD表示サイズ未定義 */
//						・戻り値がFALSEの時　：　デバイス情報取得エラーコード
//　戻り値		：　TRUE	：　正常終了
//					FALSE	：　異常終了
//　解説		：
BOOL	chk_LCD_Size( u_int32 *stat )
{
	path_id				path;			/* パスID */
	struct ss_pt_prm	gs_port;
	WORD				gs_bit = 0;		/* ポートデータ用*/

	gs_port.addr = PDTRA;				/* 読み出しアドレス指定 */
	gs_port.data = 0;					/* 読み出しポートデータ */
	gs_port.size = 2;					/* 読み出しバイト数指定 */

	/* デバイス情報取得 */
	*stat = _os_open("/po0", FAM_READ, &path);
	if( !*stat )
	{
		*stat = _os_getstat(path, GS_PORTGET, &gs_port);	/* ポートリード */
		if( !*stat )
		{
			_os_close( path );
		}
		else
		{
			_os_close( path );
			return( FALSE );
		}
	}
	else
	{
		return( FALSE );
	}

	/* LCD表示サイズ判別 */
	gs_bit = gs_port.data & 0x0018;		/* PORT3とPORT4のみ抽出 */

	if( gs_bit == 0x0000 )				/* LCD表示サイズ800x600 */
	{
		*stat = DS_800x600;
	}
	else if( gs_bit == 0x0008 )			/* LCD表示サイズ640x480 */
	{
		*stat = DS_640x480;
	}
	else if( gs_bit == 0x0010 )			/* LCD表示サイズ320x240 */
	{
		*stat = DS_320x240;
	}
	else
	{
		*stat = DS_UNKNOWN;
	}

	return( TRUE );
}

//　@@@
//　関数名		：	chk_LANC()
//　機能		：　LANコントローラ有無判別
//　引数		：　u_int32 *stat　：　返却値ポインタ
//						・戻り値がTRUEの時　：　LANコントローラ有無コード
//													LANC_TRUE	0	/* LANC実装 */
//													LANC_FALSE	1	/* LANC未実装 */
//													LANC_MISS	2	/* LANC製造ミス */
//													LANC_UNKNOWN 0xFF /* LANC未定義 */
//						・戻り値がFALSEの時　：　デバイス情報取得エラーコード
//　戻り値		：　TRUE	：　正常終了
//					FALSE	：　異常終了
//　解説		：
BOOL	chk_LANC( u_int32 *stat )
{
	path_id				path;			/* パスID */
	struct ss_pt_prm	gs_port;
	WORD				gs_bit = 0;		/* ポートデータ用*/

	gs_port.addr = DLCR7;				/* 読み出しアドレス指定 */
	gs_port.data = 0;					/* 読み出しポートデータ */
	gs_port.size = 2;					/* 読み出しバイト数指定 */

	/* デバイス情報取得 */
	*stat = _os_open("/po0", FAM_READ, &path);
	if( !*stat )
	{
		*stat = _os_getstat(path, GS_PORTGET, &gs_port);	/* ポートリード */
		if( !*stat )
		{
			_os_close( path );
		}
		else
		{
			return( FALSE );
		}
	}
	else
	{
		return( FALSE );
	}

	/* LANコントローラ有無判別 */
	gs_bit = gs_port.data & 0x00c0;		/* PORT6とPORT7のみ抽出 */

	if(( gs_bit == 0x0000 )||( gs_bit == 0x0080 ))	/* LANC製造ミス */
	{
		*stat = LANC_MISS;
	}
	else if( gs_bit == 0x0040 )			/* LANC実装 */
	{
		*stat = LANC_TRUE;
	}
	else if( gs_bit == 0x00c0 )			/* LANC未実装 */
	{
		*stat = LANC_FALSE;
	}
	else
	{
		*stat = LANC_UNKNOWN;
	}

	return( TRUE );
}

//　@@@
//　関数名		：	chk_fr2_Size()
//　機能		：　/fr2サイズ判別
//　引数		：　u_int32 *stat　：　返却値ポインタ
//						・戻り値がTRUEの時　：　/fr2サイズコード
//													FR2_NONE	0	/* FR2メモリ無し */
//													FR2_8MB		1	/* FR2メモリ 8MB */
//													FR2_16MB	2	/* FR2メモリ16MB */
//													FR2_32MB	3	/* FR2メモリ32MB */
//													FR2_UNKNOWN	0xFF/* FR2メモリ未定義 */
//						・戻り値がFALSEの時　：　デバイス情報取得エラーコード
//　戻り値		：　TRUE	：　正常終了
//					FALSE	：　異常終了
//　解説		：
BOOL	chk_fr2_Size( u_int32 *stat )
{
	DIR				*dp;

	if((dp=opendir("/fr2"))==NULL){
		*stat = FR2_NONE;
	}else{
		*stat = FR2_8MB;
		closedir(dp);
	}
	return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL  AptEventErrSave(INT status)
//	機能		：	イベントメモリにエラーステータスを書込む
//	引数		：	status	エラーステータス
//	戻り値		：	書込み結果(TRUE, FALSE)
//	解説		：
//-------------------------------------------------------
BOOL  AptEventErrSave(INT status )
{
	EM_ADDRESS	stAddr;
	DWORD		dwStatus;
	BOOL		bResult;

	// イベントメモリにエラーステータスを書込む
	dwStatus = (DWORD)status;
	bResult	 = FALSE;

	if(hEventMem != NULL) {
		stAddr.byTypeOfFactor	 = EM_DWORD_TYPE;
		stAddr.byLocateOnWord	 = 0;
		stAddr.dwWordOffset		 = EVENTMEM_OFFSET_RESULT;
		stAddr.dwNumberOfFactors = 1;
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&dwStatus, sizeof(dwStatus));
	}

	return(bResult);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL  AptEventRunModeSave(WORD	wMode)
//	機能		：	イベントメモリに運転状況（転送中か）を書込む
//	引数		：	wMode  状況	   0:運転中	 1:転送処理中
//	戻り値		：	書込み結果(TRUE, FALSE)
//	解説		：
/** AptEventRunModeSave()の詳細説明です。 \n
  * ・ｲﾍﾞﾝﾄﾒﾓﾘに運転状況を書き込む。\n
  * @param WORD	wMode \n
  *		I: 書込ﾃﾞｰﾀ \n
  * @return BOOL \n
  *		FALSE:異常終了、TRUE:正常終了 \n
*/
//-------------------------------------------------------
BOOL  AptEventRunModeSave(WORD	wMode)
{
	EM_ADDRESS	stAddr;
	BOOL		bResult;
	/* NS Ver3 DTA */
	u_int32		ticks;
	signal_code	signal;

	// イベントメモリに運転状況を書込む
	bResult	 = FALSE;
	if(hEventMem != NULL) {
		stAddr.byTypeOfFactor	 = EM_WORD_TYPE;
		stAddr.byLocateOnWord	 = 0;
		stAddr.dwWordOffset		 = EVENTMEM_OFFSET_STATUS;
		stAddr.dwNumberOfFactors = 1;
		WORD wmode_tmp = SWAPWORD(wMode);
#ifndef _LINUX
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wMode, sizeof(wMode));
#else
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wmode_tmp, sizeof(wmode_tmp));
#endif
	}
	/* NS Ver3 DTA */
	if( gdcDta == 1 ){
		ticks = ( 0x80000000 | 256 );
		_os_sleep( &ticks, &signal);
	}
	return(bResult);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL  AptEventLoadFileNameSave(CHAR* pFileName)
//	機能		：	イベントメモリにローデイング処理中ファイル名を書込む   Writing file name under loading process to event memory
//	引数		：	pFileName  ファイル名
//	戻り値		：	書込み結果(TRUE, FALSE)
//	解説		：
//-------------------------------------------------------
BOOL  AptEventLoadFileNameSave(CHAR* pFileName)
{
	EM_ADDRESS	 stAddr;
	static u_int16	 cShortFileName[SIZE_EVENTMEM_FILENAME+1];	// 2000/01/25 Yokoo StaticでないとWriteでエラーとなるため
	static u_int16	 cShortFileName_byteswap[SIZE_EVENTMEM_FILENAME+1];
	BOOL		 bResult;
	int i;

	// イベントメモリにローディング中ファイル名を書込む

	bResult	 = FALSE;

	// ファイル名をコピー
	memset(cShortFileName, 0, SIZE_EVENTMEM_FILENAME);
	ToOrgFileName( pFileName , (u_int8 *)cShortFileName );
	cShortFileName[(SIZE_EVENTMEM_FILENAME/2) - 1] = '\0';	// 念のため

	if(hEventMem != NULL) {
		stAddr.byTypeOfFactor	 = EM_BYTE_TYPE;
		stAddr.byLocateOnWord	 = 0;
		stAddr.dwWordOffset		 = EVENTMEM_OFFSET_LOADFILENAME;
		stAddr.dwNumberOfFactors = SIZE_EVENTMEM_FILENAME;

#ifdef NB_V1
		bResult = Em_writeMemory(hEventMem, &stAddr, cShortFileName, SIZE_EVENTMEM_FILENAME);
#else
		for (i =0;i<SIZE_EVENTMEM_FILENAME/2;i++)
		{
			cShortFileName_byteswap[i] = SWAPWORD(cShortFileName[i]);
		}
		bResult = Em_writeMemory(hEventMem, &stAddr, cShortFileName_byteswap, SIZE_EVENTMEM_FILENAME);
#endif
	}

	return(bResult);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL  AptEventLoadPercentSave(INT percent)
//	機能		：	イベントメモリにローデイング状況（％）を書込む
//	引数		：	percent	 処理済みパーセント
//	戻り値		：	書込み結果(TRUE, FALSE)
//	解説		：
//-------------------------------------------------------
BOOL  AptEventLoadPercentSave(INT percent)
{
	EM_ADDRESS	stAddr;
	WORD		wPercent;
	BOOL		bResult;

	// イベントメモリにローディング状況（％）を書込む

	wPercent = (WORD)percent;
	bResult	 = FALSE;

	if(hEventMem != NULL) {
		stAddr.byTypeOfFactor	 = EM_WORD_TYPE;
		stAddr.byLocateOnWord	 = 0;
		stAddr.dwWordOffset		 = EVENTMEM_OFFSET_LOADPERCENT;
		stAddr.dwNumberOfFactors = 1;
		WORD wPercent_tmp = SWAPWORD(wPercent);
#ifdef NB_V1
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wPercent, sizeof(wPercent));
#else
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wPercent_tmp, sizeof(wPercent));
#endif
	}

	return(bResult);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	WORD   AptGetLoadingSizePercent()
//	機能		：	ローディング状況（％）を取得する
//	引数		：	無し
//	戻り値		：	ローディング状況（％）を返す
//	解説		：	イベントメモリに現在の状況設定も行う
//-------------------------------------------------------
WORD   AptGetLoadingSizePercent()
{
	DWORD  percent;
	DWORD  amari;

	// 分母（総バイト数）が未設定の場合、０％を返す

	if(g_TotalLoadingSize != 0) {
		percent = (g_CurrentLoadingSize * 50) / g_TotalLoadingSize;
		percent *= 2;
		amari = (g_CurrentLoadingSize * 50) % g_TotalLoadingSize;
		if( amari > ( g_TotalLoadingSize / 2 ) ){
			percent += 1;
		}
	}
	else {
		percent = 0;
	}
	return((WORD)percent);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	void  AptUpdateLoadingSize(WORD wAddSize)
//	機能		：	転送済みバイト数を更新（足し込み）する
//	引数		：	wAddSize  この値が現在のバイト数に足される
//	戻り値		：	無し
//	解説		：	イベントメモリに現在の状況設定も行う
//-------------------------------------------------------
void  AptUpdateLoadingSize(WORD wAddSize)
{
	WORD  percent;

	g_CurrentLoadingSize = g_CurrentLoadingSize + wAddSize;

	// イベントメモリのローデイング状況更新
	percent = AptGetLoadingSizePercent();
	AptEventLoadPercentSave(percent);
}

//-------------------------------------------------------
//	@@@
//	関数名		：	AptResetLoadingSize(DWORD dwTotalSize)
//	機能		：	ローディング状況管理用のバイト数を初期化する
//	引数		：	dwTotalSize	 総転送バイト数を指定する
//	戻り値		：	無し
//	解説		：
//-------------------------------------------------------
void  AptResetLoadingSize(DWORD dwTotalSize)
{
	WORD  percent;

	// カレント転送バイト数のクリア
	// 総転送バイト数の初期設定を行う

	g_CurrentLoadingSize = 0;
	g_TotalLoadingSize = dwTotalSize;

	// イベントメモリのローデイング状況更新
	percent = AptGetLoadingSizePercent();
	AptEventLoadPercentSave(percent);
}

#define INIMAXLINE	(1024)		// max line buffer size
//====================================================
// [NSV3 Porting] use inbuilt utime() function instead.
//====================================================
#ifndef _LINUX
/* access and modify time-stamp update service */
error_code utime( char *path, S_UTIMBUF *times )
{
	error_code		err;			/* for retuen				*/
	path_id			pi;				/* path id					*/
#ifdef _LINUX	//NSV3 Porting :: Porting changes.
	//fd_stats		fs;				/* file descriptor status	*/
struct stat stat;
	/* open path */
	err = _os_open( path, (S_IREAD | S_IWRITE), &pi );
	if( err == SUCCESS )
	{
		/* get file descriptor */
		//err = _os_gs_fd( pi, sizeof(fs), &fs );
		err =	fstat(pi,&stat);//[NSV3 Porting]
		if( err == SUCCESS )
		{
			/* update time stamp */
			stat.st_atime	= times->actime;
			stat.st_mtime	= times->modtime;
			stat.st_ctime	= times->chgtime;

			/* set file descriptor */
			/*err = _os_ss_fd( pi, &fs ); //[NSV3 Porting] :: might not require
			if( err == SUCCESS )
			{*/
				/* close path */
				err = _os_close( pi );
			//}
#else
	fd_stats		fs;				/* file descriptor status	*/

	/* open path */
	err = _os_open( path, (S_IREAD | S_IWRITE), &pi );
	if( err == SUCCESS )
	{
		/* get file descriptor */
		err = _os_gs_fd( pi, sizeof(fs), &fs );
		if( err == SUCCESS )
		{
			/* update time stamp */
			fs.fd_atime	= times->actime;
			fs.fd_mtime	= times->modtime;
			fs.fd_utime	= times->chgtime;

			/* set file descriptor */
			err = _os_ss_fd( pi, &fs );
			if( err == SUCCESS )
			{
				/* close path */
				err = _os_close( pi );
			}
#endif
		}
	}
	return err;
}
#endif /* _LINUX */
/* convert 7bytes bcd to time_t	service */
time_t bcdtotimet( BYTE *bcd )
{
	struct tm		wtm;			/* work time structure		*/
	time_t			wtt;			/* work time_t				*/

	wtt = mktime( &wtm );		/* convert */

	memset(&wtm,0,sizeof(wtm));
	wtm.tm_year		= (((bcd[0] >> 4) & 0x0f) * 1000)
					+ ((bcd[0] & 0x0f) * 100)
					+ (((bcd[1] >> 4) & 0x0f) * 10)
					+ (bcd[1] & 0x0f) - 1900;
	wtm.tm_mon		= (((bcd[2] >> 4) & 0x0f) * 10)
					+ (bcd[2] & 0x0f) - 1;
	wtm.tm_mday		= (((bcd[3] >> 4) & 0x0f) * 10)
					+ (bcd[3] & 0x0f);
	wtm.tm_hour		= (((bcd[4] >> 4) & 0x0f) * 10)
					+ (bcd[4] & 0x0f);
	wtm.tm_min		= (((bcd[5] >> 4) & 0x0f) * 10)
					+ (bcd[5] & 0x0f);
	wtm.tm_sec		= (((bcd[6] >> 4) & 0x0f) * 10)
					+ (bcd[6] & 0x0f);
	wtm.tm_isdst = 0;			/* non DST */

	wtt = mktime( &wtm );		/* convert */

	return wtt;
}

BOOL chk_ini( char *name,WORD len)
{
 BOOL sta;

	sta = FALSE;

	if( len >= 5){
		if((strcmp(&name[len-4],".ini")== 0) || (strcmp(&name[len-4],".INI")== 0)){
			  sta = TRUE;
		}
	}
	return( sta );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL search_ipp()
//	機能		：	Ipp拡張子ファイル（プロジェクトファイル）サーチ処理
//	引数		：	IN:パス名
//				：	OUT:プロジェクトファイル名
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL search_ipp(char *FileDirName,char *PrjName)
{
	DIR				*dp;
	struct dirent	*dir;
	struct	stat	sbuf;
	BOOL			ret;
	char			name[128];

	ret = FALSE;
	if((dp=opendir(FileDirName))==NULL){
		return ret;
	}
	while((dir = readdir(dp))!=NULL){
//		memset(name,0,sizeof(name));
//		sprintf(name,"%s/%s",FileDirName,dir->d_name);
//		stat(name,&sbuf);
//		if( (S_IFDIR  & sbuf.st_mode) ==S_IFDIR)
//		{
//			continue;
//		}
//		else
//		{
			if(chk_ipp(dir->d_name,strlen(dir->d_name))==TRUE){
				strcpy(PrjName,	dir->d_name);
				ret = TRUE;
				break;
			}
//		}
	}
	// ディレクトリ情報をOpenする
	closedir(dp);
	return( ret );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL chk_ipp()
//	機能		：	Ipp拡張子ファイル判別処理
//	引数		：	ファイル名、長さ
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL chk_ipp( char *name,WORD len)
{
 BOOL sta;

	sta = FALSE;

	if( len >= 5){
		if((strcmp(&name[len-4],".ipp")== 0) || (strcmp(&name[len-4],".IPP")== 0)){
			  sta = TRUE;
		}
	}
	return( sta );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptResetMain()
//	機能		：	APTリセット要求処理
//	引数		：	ファイル名、長さ
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
/** AptResetMain()の詳細説明です。 \n
  * ・ﾘｾｯﾄｺﾏﾝﾄﾞを受信したときの処理を行なう\n
  * @param (FINSHEAD *receiveHead \n
  *		I: 受信ﾍｯﾀﾞ \n
  * @param BYTE *rvdat \n
  *		I: 受信ﾃﾞｰﾀ \n
  * @return BOOL \n
  *		FALSE:異常終了、TRUE:正常終了 \n
*/
//-------------------------------------------------------
BOOL AptResetMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD		stSendHead;
	APtResetFrm		*stRv;
	APtResetOkFrm	stRsp;
	WORD			wlen;
	DWORD			dwStatus=0;
	volatile	int	i;
	/* NS Ver3 DTA */
	u_int32		ticks;
	signal_code	signal;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	stRv = (APtResetFrm *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = stRv->dwDpid;

	// Status 設定
	stRsp.dwStatus = 0;

	stRsp.bECode_h = 0;
	stRsp.bECode_l = 0;

	wlen = sizeof(stRsp);
//==============================================================================
// [NSV3 Porting] Uuid is 18 bytes in request message and 16 bytes in resp.
// this has affected how dwDpid is read. This 8 bit shift is  done to compensate it.
//==============================================================================
#ifdef _LINUX
	stRsp.dwDpid = stRsp.dwDpid << 8;
	stRsp.dwStatus = SWAPLONG(stRsp.dwStatus);
#endif/*_LINUX*/
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE);
	}

	/* NS Ver3 DTA */
	ticks = 1000*CLOCKS_PER_SEC/1000;
//====================================================
// [NSV3 Porting] Porting for _os_sleep
//====================================================
#ifndef _LINUX
	_os_sleep( &ticks, &signal);
#else
	usleep(CLOCKS_PER_SEC);
#endif/*_LINUX*/
	AptEventRunModeSave(RUNMODE_RESET);
	i=1000;
	while(i > 0){
		i --;
	}
//	system("load -d /ro_fr0/sys/reset;reset");
	execute_reset();

	return( TRUE );
}

/*------------------------------------------------------*/
/*関数名	：clear_event_memory()						*/
/*機能		：イベントメモリ0うめ						*/
/*引数		：なし										*/
/*------------------------------------------------------*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* A	 :		: OSK	最上  :03/01/23:SRAMｸﾘｱ領域指定変更					*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void clear_event_memory()
{
	u_int16	*addr;
	error_code	ec;
	int	pid;
//==========================================
//[NSV3 Porting] some variable declarations 
//==========================================
#ifdef _LINUX
	bool 		bret;			//to check function return status
	HANDLE		hMem;			//Handler for memory location
	EM_ADDRESS	adr;			//structure variable
	SHORT 		sSend[1024] = {0};		//value to set 
	DWORD 		size = 0;		//To receive size of byte buffer
	u_int16		cnt = 0;		//To count bits
#endif/*_LINUX*/

	pid = getpid();
	addr = (u_int16 *)START_SRAM_ADD;
	ec = _os_permit(addr,SRAM_AREA_SIZE,0x0003,pid);
	if( ec ){
		return;
	}
//=================================================================================
//[NSV3 Porting] code for cleaning $L, $HB and $HW memory by History clear setting 
//=================================================================================
#ifdef _LINUX
	//[NSV3 Porting] cleaning $L memory 
	MemName[4].hMem = Em_openMemory( MemName[4].szMemName, NULL );
	if(MemName[4].hMem == NULL){
		MemName[4].fok = FALSE;
		return;
	}
	MemName[4].fok = TRUE;
	hMem = MemName[4].hMem;

	//[NSV3 Porting] loop for clening all $L memory area
	for(int i=0;i<231;i++){
		adr.byTypeOfFactor 	= EM_WORD_TYPE;
		adr.byLocateOnWord 	= 0;
		adr.dwNumberOfFactors 	= 1024;
		adr.dwWordOffset		= 0+(i*1024);

		bret = Em_getBytesBuffer(&adr, &size);
		if ( !bret )
		{
			return;
		}

		bret = Em_writeMemory( hMem, &adr, sSend, size );
		if(!bret)
		{
			return;
		}
	}

	//[NSV3 Porting] cleaning $HB memory 
	MemName[6].hMem = Em_openMemory( MemName[6].szMemName, NULL );
	if(MemName[6].hMem == NULL){
		MemName[6].fok = FALSE;
		return;
	}
	MemName[6].fok = TRUE;
	hMem = MemName[6].hMem;
	cnt =(1024/16);			

	adr.byTypeOfFactor 	= EM_WORD_TYPE;
	adr.byLocateOnWord 	= 0;
	adr.dwNumberOfFactors 	= 512;
	adr.dwWordOffset		= cnt;

	bret = Em_getBytesBuffer(&adr, &size);
	if ( !bret )
	{
		return;
	}
	
	bret = Em_writeMemory( hMem, &adr, sSend, size );
	if(!bret)
	{
		return;
	}

	//[NSV3 Porting] cleaning $HW memory 
	MemName[7].hMem = Em_openMemory( MemName[7].szMemName, NULL );
	if(MemName[7].hMem == NULL){
		MemName[7].fok = FALSE;
		return;
	}
	MemName[7].fok = TRUE;
	hMem = MemName[7].hMem;

	//[NSV3 Porting] loop for clening all $HW memory area
	for(int i=0;i<8;i++){
		adr.byTypeOfFactor 	= EM_WORD_TYPE;
		adr.byLocateOnWord 	= 0;
		adr.dwNumberOfFactors 	= 1024;
		adr.dwWordOffset		= 8192+(i*1024);

		bret = Em_getBytesBuffer(&adr, &size);
		if ( !bret )
		{
			return;
		}

		bret = Em_writeMemory( hMem, &adr, sSend, size );
		if(!bret)
		{
			return;
		}
	}
#else
	memset((char *)AREA_L_START,0,AREA_L_END-AREA_L_START+1);				// $L初期化
	memset((char *)AREA_HBSAP_START,0,AREA_HBSAP_END-AREA_HBSAP_START+1);	// $HB SAP領域初期化
	memset((char *)AREA_HWSAP_START,0,AREA_HWSAP_END-AREA_HWSAP_START+1);	// $HW SAP領域初期化
#endif/*_LINUX*/
	return;
}

/****************************************************************************/
/*モジュール名称: getNSTypeNumber											*/
/*モジュール説明: ﾊﾞｰｼﾞｮﾝﾌｧｲﾙから画面ｻｲｽﾞを返す								*/
/*--------------------------------------------------------------------------*/
/*引		  数: OUT:nSize:画面ｻｲｽﾞ										*/
/*リ タ ー ン 値: 0:正常,負:ｴﾗｰ												*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :01/02/23:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
int16	getNSTypeNumber(u_int32 *nSize)
{
	char	pNSType[16];

	/* ﾊﾞｰｼﾞｮﾝﾌｧｲﾙから機種情報を得る */
	if(getNSType(pNSType) == NULL){
		/*ｴﾗｰだったらﾘﾀｰﾝ*/
		return(-1);
	}
	if(strncmp(pNSType,"NS12",4) == 0){
		*nSize = 0;
	}else if(strncmp(pNSType,"NS10",4) == 0){
		*nSize = 1;
	}else if(strncmp(pNSType,"NS7",3) == 0){
		*nSize = 2;
	}else{
		return(-1);
	}
	return(0);
}

/****************************************************************************/
/*モジュール名称: getVersionNumber											*/
/*モジュール説明: ﾊﾞｰｼﾞｮﾝﾌｧｲﾙからﾊﾞｰｼﾞｮﾝ番号を返す							*/
/*--------------------------------------------------------------------------*/
/*引		  数: OUT:nVersion:ﾊﾞｰｼﾞｮﾝ番号									*/
/*リ タ ー ン 値: 0:正常,負:ｴﾗｰ												*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :01/02/23:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
int16	getVersionNumber(WORD *nVersion)
{
	char	pVersion[16];
	int16	i;
	u_int32	ret=0;

	/* ﾊﾞｰｼﾞｮﾝﾌｧｲﾙからﾊﾞｰｼﾞｮﾝ情報を得る */
	if(getVersion(pVersion) == NULL){
		/*ｴﾗｰだったらﾘﾀｰﾝ*/
		return(-1);
	}
	/* IPIGetPrjData()の仕様を確認しないとできないが */
//==============================================
// [NSV3 porting] to read version string of 5 char also (i.e. 10.00)
//==============================================
#ifndef _LINUX
	for( i=0 ; i<4 ; i++){
#else
	for(i=0 ;i<5; i++){
#endif/*_LINUX*/
		if((pVersion[i] >= '0') && (pVersion[i] <= '9')){	/*QAC*/
			ret *= 16;
			ret += (u_int32)(pVersion[i] - 0x30);
		}
	}
	*nVersion = ret;
	return(0);
}

/****************************************************************************/
/*モジュール名称: AptEventLoadOkNgRead										*/
/*モジュール説明: 転送許可／不許可フラグを読み込む							*/
/*--------------------------------------------------------------------------*/
/*引		  数: OUT:0:許可、1:不許可										*/
/*リ タ ー ン 値: 0:正常,負:ｴﾗｰ												*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :01/02/23:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL  AptEventLoadOkNgRead(int16  *wMode)
{
	EM_ADDRESS	stAddr;
	BOOL		bResult;

	// イベントメモリから運転許可／不許可フラグを読み込む

	bResult	 = FALSE;

	if(hEventMem != NULL) {
		stAddr.byTypeOfFactor	 = EM_WORD_TYPE;
		stAddr.byLocateOnWord	 = 0;
		stAddr.dwWordOffset		 = EVENTMEM_OFFSET_LOAD_OK_NG;
		stAddr.dwNumberOfFactors = 1;
		bResult = Em_readMemory(hEventMem, &stAddr, (PVOID)wMode, 2);
	}
	return(bResult);
}

/****************************************************************************/
/*モジュール名称: AptNsVersionMain											*/
/*モジュール説明: NS本体バージョン獲得関数									*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:受信ﾍｯﾀﾞ、rvdat:受信ﾃﾞｰﾀ					*/
/*戻り値		: 正常：TRUE、異常：FALSE
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :01/03/13:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL	AptNsVersionMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtNsVersionFrm		*stRv;
	APtNsVersionOkFrm	stRsp;
	WORD				wlen;
	DWORD				dwStatus=0;
	INT					i;
	WORD	dVersion;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	stRv = (APtNsVersionFrm *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
//==================================================
// [NSV3 Porting] Uuid is 18 bytes in request message and 16 bytes in resp.
// this has affected how dwDpid is read. This 8 bit shift is  done to compensate it.
//==================================================
#ifdef _LINUX
	stRv->dwDpid = stRv->dwDpid << 8;
#endif/*_LINUX*/
	stRsp.dwDpid = stRv->dwDpid;

	if(getVersionNumber(&dVersion) != -1){
		// Status 設定
		stRsp.dVersion = dVersion;
		stRsp.dwStatus = 0;
	}else{
		stRsp.dwStatus = FINS_VERSIONTXT_GETERR;
	}
	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
	wlen = sizeof(stRsp);
//==============================================================================
// [NSV3 Porting] swap required
//==============================================================================
#ifdef _LINUX
	stRsp.dwStatus = SWAPLONG(stRsp.dwStatus);
	stRsp.dVersion = SWAPWORD(stRsp.dVersion);
#endif/*_LINUX*/

	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE);
	}
	return( TRUE );
}

/****************************************************************************/
/*モジュール名称: AptNsTypeMain												*/
/*モジュール説明: NS本体機種獲得関数										*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:受信ﾍｯﾀﾞ、rvdat:受信ﾃﾞｰﾀ					*/
/*戻り値		: 正常：TRUE、異常：FALSE									*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :01/02/23:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
// [2008/04/24][NSV8][新NS5対応][大貫]
BOOL	AptNsTypeMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtNsTypeFrm		*stRv;
	APtNsTypeOkFrm		stRsp;
	WORD				wlen;
	DWORD				dwStatus=0;
	char	EntryValue[32];				/* ｴﾝﾄﾘ値 */
	char	EntryValue2[32];			/* ｴﾝﾄﾘ値(NSH用) */
	char	cRamAreaInfo;
	char	*pTmp;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	stRv = (APtNsTypeFrm *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = stRv->dwDpid;

	if(getNSType((char *)stRsp.bNsType) != NULL){
		// Status 設定
		stRsp.dwStatus = 0;
		stRsp.bNsType[5] = getLCDCOLtype();

		// NS5のRAMタイプチェックと設定
		if (stRsp.bNsType[2] == '5') {
			stRsp.bNsType[7] = getRamAreaInfo();
		}

		// NSJ設定読み込み
		EntryValue[0] = getNSJ();
		if( EntryValue[0] ){
			if( stRsp.bNsType[3] == ' ' ){
				stRsp.bNsType[3] = stRsp.bNsType[2];
			}else{
				stRsp.bNsType[6] = stRsp.bNsType[5];
				stRsp.bNsType[5] = stRsp.bNsType[4];
				stRsp.bNsType[4] = stRsp.bNsType[3];
				stRsp.bNsType[3] = stRsp.bNsType[2];
			}
			stRsp.bNsType[2] = 'J';
		}
		else {
			// NSH設定読み込み
//================================================
// [NSV3 Porting]  Not needed.
//================================================
#ifndef _LINUX
			getNSHtype(EntryValue2);
#endif/*_LINUX*/
			if( EntryValue2[2] == 'H' ){
				if( stRsp.bNsType[3] == ' ' ){
					stRsp.bNsType[3] = stRsp.bNsType[2];
				}else{
					stRsp.bNsType[6] = stRsp.bNsType[5];
					stRsp.bNsType[5] = stRsp.bNsType[4];
					stRsp.bNsType[4] = stRsp.bNsType[3];
					stRsp.bNsType[3] = stRsp.bNsType[2];
				}
				stRsp.bNsType[2] = 'H';
			}
		}
		wlen = strlen((char *)stRsp.bNsType);
		stRsp.bNsType[wlen-1] = getHWver();
	}else{
		stRsp.dwStatus = FINS_VERSIONTXT_GETERR;
	}

	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
//==============================================================================
// [NSV3 Porting] Uuid is 18 bytes in request message and 16 bytes in resp.
// this has affected how dwDpid is read. This 8 bit shift is  done to compensate it.
//==============================================================================
#ifdef _LINUX
	stRsp.dwDpid = stRsp.dwDpid << 8;
	stRsp.dwStatus = SWAPLONG(stRsp.dwStatus);
#endif/*_LINUX*/
	wlen = sizeof(stRsp);
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE);
	}
	return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptFileDelete_CF()
//	機能		：	CFファイル削除処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL	AptFileDelete_CF(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtCfDeleteFileRvFmt *stRv;
	APtCfDeleteFileSdFmt stRsp;
	DWORD				dwStatus=0;
	char				cFileName[256];
	error_code			ret;
	WORD	wlen;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	stRv = (APtCfDeleteFileRvFmt *)rvdat;
	// データ部作成
	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.stCom.bUuid,stRv->stCom.bUuid,sizeof(stRsp.stCom.bUuid));

	// Dispatch ID 設定
	stRsp.stCom.dwDpid = stRv->stCom.dwDpid;

	sprintf(cFileName,"%s%s",CfCurrentDir,stRv->cFileName);
//=========================================================
//[NSV3 Porting] Resolved Planio #703
//Made changes to to delete the file from SDCard, when there is delete command 
//received from Memory Card Transfer Tool
//=========================================================
#ifndef _LINUX
	ret = strncmp(CfCurrentDir,"/at0",4);

	if( ret != 0 ){
//===================================================
// [NSV3 Porting] Porting changes.
//===================================================
#ifdef _LINUX
		ret = 0;
#else
		_os_delete( cFileName,S_IREAD | S_IWRITE );
#endif/*_LINUX*/
	}else{
		ret = CF_delete(cFileName,S_IREAD | S_IWRITE | S_IEXEC);
	}
#else
	ret =  remove(cFileName); //removes specified file or directory
#endif/*_LINUX*/

	if(ret == 0){
		stRsp.stCom.dwStatus = 0;
	}else{
		stRsp.stCom.dwStatus = FINS_CF_DELERR;
		dwStatus = FINS_CF_DELERR;
	}

	stRsp.stCom.bECode_h=(dwStatus >> 8);
	stRsp.stCom.bECode_l=dwStatus;
	wlen = sizeof(stRsp);
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE);
	}
	return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	INT AptDirControl_CF()
//	機能		：	CFﾃﾞｨﾚｸﾄﾘ操作処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL	AptDirControl_CF(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD		stSendHead;
	APtCfDirCrlRvFmt *stRv;
	APtCfDirCrlSdFmt stRsp;
	DWORD			dwStatus=0;
	char			cFileName[256];
	error_code		ret;
	WORD	wlen;

	DIR				*dp;
	struct dirent	*dir;
	struct	stat	sbuf;
	BOOL			fExist=FALSE;
	char			name[128];
	INT				no;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	stRv = (APtCfDirCrlRvFmt *)rvdat;
	// データ部作成
	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.stCom.bUuid,stRv->stCom.bUuid,sizeof(stRsp.stCom.bUuid));

	// Dispatch ID 設定
	stRsp.stCom.dwDpid = stRv->stCom.dwDpid;

	stRsp.stCom.dwStatus = 0;
	dwStatus = 0;
	if(stRv->bSyubetu == 0){			// 移動

		memcpy(name,stRv->cFileName,128);
		no = strlen(name);
		if( name[no-1] == '/'){
			name[no-1] = '\0';
		}
		if((dp=opendir(name))==NULL){
			stRsp.stCom.dwStatus = FINS_CF_DIRNOEXST;
			dwStatus = FINS_CF_DIRNOEXST;
		}else{
			memcpy(CfCurrentDir,stRv->cFileName,128);
			closedir(dp);
		}
	}else if(stRv->bSyubetu == 1){		//作成
		ret = CF_makdir(stRv->cFileName, S_IREAD | S_IWRITE | S_IEXEC, S_IREAD | S_IWRITE | S_IEXEC);
		if(ret != 0){
			stRsp.stCom.dwStatus = FINS_CF_DIRMAKERR;
			dwStatus = FINS_CF_DIRMAKERR;
		}
	}else if(stRv->bSyubetu == 2){		//削除
		if((dp=opendir(stRv->cFileName))==NULL){
			stRsp.stCom.dwStatus = FINS_CF_DIRDELERR;
			dwStatus = FINS_CF_DIRDELERR;
			fExist = TRUE;
		}else{
			while((dir = readdir(dp))!=NULL){
				memset(name,0,sizeof(name));
				sprintf(name,"%s/%s",stRv->cFileName,dir->d_name);
				stat(name,&sbuf);
				if( (!strcmp(".",dir->d_name)) || (!strcmp("..",dir->d_name)) )	//ｶﾚﾝﾄor上位ﾃﾞｨﾚｸﾄﾘはｶｳﾝﾄしない
				{
					continue;
				}
				else
				{
					stRsp.stCom.dwStatus = FINS_CF_DIRFILEXT;
					dwStatus = FINS_CF_DIRFILEXT;
					fExist = TRUE;
					break;
				}
			}
			// ディレクトリ情報をOpenする
			closedir(dp);
		}
		if(fExist == FALSE){
//=============================================
//NSV3 Porting :: Porting changes.
//=============================================
#ifdef _LINUX
			ret = remove(stRv->cFileName);
#else
			ret = CF_deldir(stRv->cFileName);
#endif/*_LINUX*/
			if(ret != 0){
				stRsp.stCom.dwStatus = FINS_CF_DIRDELERR;
				dwStatus = FINS_CF_DIRDELERR;
			}
		}
	}else{
	}
	stRsp.stCom.bECode_h=(dwStatus >> 8);
	stRsp.stCom.bECode_l=dwStatus;
	wlen = sizeof(stRsp);
//==============================================================================
// [NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
	stRsp.stCom.dwDpid = SWAPLONG(stRsp.stCom.dwDpid);
#endif/*_LINUX*/
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE);
	}
	return( TRUE );
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptCheck_Cf()
//	機能		：	CFありなしチェック処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL	AptCheck_Cf(FINSHEAD *receiveHead,BYTE *rvdat,DWORD dipID)
{
	FINSHEAD			stSendHead;		//レスポンスヘッダ
	DIR					*dp;			//ディレクトリディスクリプタ
	APtFileDwnLoadRsp1	stRsp180;		//180,181レスポンス
	APtUpLoadZokuSdFmt	stRsp190;		//190レスポンス
	APtUpLoadDataSdFmt	stRsp191;		//191レスポンス
	APtCfInfoRspFmt		stRsp170;		//170レスポンス
	APtCfDeleteFileSdFmt stRsp200;		//200レスポンス
	APtCfDirCrlSdFmt 	stRsp230;		//230レスポンス
	APtIDComFmt			*stCom;			//コマンドフォーマット
	BOOL				bRet;
	CHAR				name[128];
	INT					no;
	APtCfDirCrlRvFmt	*stRv;


	if( dipID == APTFINS_DPH_APTCRTDIRCRLREQ_CF ){
		stRv = (APtCfDirCrlRvFmt *)rvdat;
		if( stRv->bSyubetu == 0 ){	// 移動の時
			memcpy(name,stRv->cFileName,128);
		}else{
			memcpy(name,CfCurrentDir,128);
		}
	}else{
		memcpy(name,CfCurrentDir,128);
	}
	no = strlen(name);
	if( name[no-1] == '/'){
		name[no-1] = '\0';
	}
	//CFありの時はTRUEを返す
	if((dp=opendir(name))!=NULL){
		//正常
		closedir(dp);
		return TRUE;
	}
	// エラーレスポンスの作成
	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return FALSE;
	}
	stCom = (APtIDComFmt *)rvdat;
	switch(dipID){
		case	APTFINS_DPH_DOWNLOADINFOREQ_CF:			//CF用ﾌｧｲﾙﾀﾞｳﾝﾛｰﾄﾞ:ﾌｧｲﾙ属性
		case	APTFINS_DPH_DOWNLOADDATAREQ_CF:			//					:ﾌｧｲﾙﾃﾞｰﾀ
		memset(&stRsp180,0,sizeof(APtFileDwnLoadRsp1));	//レスポンスクリア
		stRsp180.bCmd1 = RSP_CMD1;						//コマンドコード
		stRsp180.bCmd2 = RSP_CMD2;
		stRsp180.bECode_h = (BYTE)(FINS_NOCF >> 8);
		stRsp180.bECode_l = (BYTE)FINS_NOCF;
		memcpy(stRsp180.bUuid,stCom->bUuid,16);			//ＵＵＩＤ
		stRsp180.dwDpid = stCom->dwDpid;				//ディスパッチＩＤ
		bRet = sendPC( &stSendHead, (BYTE *)&stRsp180, sizeof(stRsp180));	//送信
		break;

		case	APTFINS_DPH_UPLOADINFOREQ_CF:			//CF用ﾌｧｲﾙｱｯﾌﾟﾛｰﾄﾞ:ﾌｧｲﾙ属性
		memset(&stRsp190,0,sizeof(APtUpLoadZokuSdFmt));	//レスポンスクリア
		stRsp190.stCom.bCmd1 = RSP_CMD1;				//コマンドコード
		stRsp190.stCom.bCmd2 = RSP_CMD2;
		stRsp190.stCom.bECode_h = (BYTE)(FINS_NOCF >> 8);
		stRsp190.stCom.bECode_l = (BYTE)FINS_NOCF;
		memcpy(stRsp190.stCom.bUuid,stCom->bUuid,16);			//ＵＵＩＤ
		stRsp190.stCom.dwDpid = stCom->dwDpid;				//ディスパッチＩＤ
		bRet = sendPC( &stSendHead, (BYTE *)&stRsp190, sizeof(stRsp190));	//送信
		break;

		case	APTFINS_DPH_UPLOADDATAREQ_CF:			//					:ﾌｧｲﾙﾃﾞｰﾀ
		memset(&stRsp190,0,sizeof(APtUpLoadDataSdFmt));	//レスポンスクリア
		stRsp191.stCom.bCmd1 = RSP_CMD1;				//コマンドコード
		stRsp191.stCom.bCmd2 = RSP_CMD2;
		stRsp191.stCom.bECode_h = (BYTE)(FINS_NOCF >> 8);
		stRsp191.stCom.bECode_l = (BYTE)FINS_NOCF;
		memcpy(stRsp191.stCom.bUuid,stCom->bUuid,16);			//ＵＵＩＤ
		stRsp191.stCom.dwDpid = stCom->dwDpid;				//ディスパッチＩＤ
		bRet = sendPC( &stSendHead, (BYTE *)&stRsp191, sizeof(stRsp191));	//送信
		break;

		case	APTFINS_DPH_CFINFOREQ:				// CF用のﾌｧｲﾙ情報一覧
		memset(&stRsp170,0,sizeof(APtCfInfoRspFmt));	//レスポンスクリア
		stRsp170.bCmd1 = RSP_CMD1;					//コマンドコード
		stRsp170.bCmd2 = RSP_CMD2;
		stRsp170.bECode_h = (BYTE)(FINS_NOCF >> 8);
		stRsp170.bECode_l = (BYTE)FINS_NOCF;
		memcpy(stRsp170.bUuid,stCom->bUuid,16);			//ＵＵＩＤ
		stRsp170.dwDpid = stCom->dwDpid;				//ディスパッチＩＤ
		bRet = sendPC( &stSendHead, (BYTE *)&stRsp170, sizeof(stRsp170));	//送信
		break;

		case	APTFINS_DPH_APTCRTFILEDELREQ_CF:	// CF用のﾌｧｲﾙ削除
		memset(&stRsp200,0,sizeof(APtCfDeleteFileSdFmt));	//レスポンスクリア
		stRsp200.stCom.bCmd1 = RSP_CMD1;					//コマンドコード
		stRsp200.stCom.bCmd2 = RSP_CMD2;
		stRsp200.stCom.bECode_h = (BYTE)(FINS_NOCF >> 8);
		stRsp200.stCom.bECode_l = (BYTE)FINS_NOCF;
		memcpy(stRsp200.stCom.bUuid,stCom->bUuid,16);			//ＵＵＩＤ
		stRsp200.stCom.dwDpid = stCom->dwDpid;				//ディスパッチＩＤ
		bRet = sendPC( &stSendHead, (BYTE *)&stRsp200, sizeof(stRsp200));	//送信
		break;

		case	APTFINS_DPH_APTCRTDIRCRLREQ_CF:		// CF用のﾃﾞｨﾚｸﾄﾘ操作
		memset(&stRsp230,0,sizeof(APtCfDirCrlSdFmt));	//レスポンスクリア
		stRsp230.stCom.bCmd1 = RSP_CMD1;					//コマンドコード
		stRsp230.stCom.bCmd2 = RSP_CMD2;
		stRsp230.stCom.bECode_h = (BYTE)(FINS_NOCF >> 8);
		stRsp230.stCom.bECode_l = (BYTE)FINS_NOCF;
		memcpy(stRsp230.stCom.bUuid,stCom->bUuid,16);			//ＵＵＩＤ
		stRsp230.stCom.dwDpid = stCom->dwDpid;				//ディスパッチＩＤ
		bRet = sendPC( &stSendHead, (BYTE *)&stRsp230, sizeof(stRsp230));	//送信
		break;

	}
	return FALSE ;
}

//-------------------------------------------------------
//	@@@
//	関数名		：	BOOL AptFreeCheck_Cf()
//	機能		：	CF空きエリアチェック処理
//	引数		：
//	戻り値		：	正常：TRUE
//				：	異常：FALSE
//	解説		：
//-------------------------------------------------------
BOOL	AptFreeCheck_Cf(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;		//レスポンスヘッダ
	DIR					*dp;			//ディレクトリディスクリプタ
	APtFileDwnLoadRsp1	stRsp180;		//180,181レスポンス
	gs_diskfree_pb		freestat;
	path_id				path;			/* パスID */
	size_t				bavail;
	int					ret;
	APtFileDwnLoadFmt1	*Info;
	char				cDownloadPath[256];
	struct	stat		sbuf;
	size_t				dDeleteFileSize = 0;
	CHAR				name[128];
	INT					i;
//=========================================
//[NSV3 Porting] Resolved Planio #704
//Added variable to get avaialable free space of given directory
//=========================================
#ifdef _LINUX
	struct statvfs st1;
#endif/*_LINUX*/	

	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		return FALSE;
	}
	Info = (APtFileDwnLoadFmt1 *)rvdat;
	memset(&stRsp180,0,sizeof(APtFileDwnLoadRsp1));	//レスポンスクリア
	freestat.bavail = 0;
	memcpy(name,CfCurrentDir,128);
	ret = strlen(name);
	for(i=1;i<ret;i++){
		if( name[i] == '/' ){
			name[i] = '\0';
			break;
		}
	}
//==========================================
//[NSV3 Porting] Resolved Planio #704
//Removed _os_open() call and added directory checking using opendir() function
//==========================================
#ifndef _LINUX
	ret = _os_open(name, FAM_DIR, &path);
	if( ret != 0 )
#else
	if((dp=opendir(name)) == NULL)
#endif/*_LINUX*/
	{
//==========================================
//[NSV3 Porting] Resolved Planio #704
//Removed since not required
//==========================================
#ifndef _LINUX
		_os_close( path );
#endif/*_LINUX	*/
		stRsp180.bCmd1 = RSP_CMD1;						//コマンドコード
		stRsp180.bCmd2 = RSP_CMD2;
		stRsp180.bECode_h = (BYTE)(FINS_NOCF >> 8);
		stRsp180.bECode_l = (BYTE)FINS_NOCF;
		memcpy(stRsp180.bUuid,Info->stCom.bUuid,16);			//ＵＵＩＤ
		stRsp180.dwDpid = Info->stCom.dwDpid;				//ディスパッチＩＤ
		ret = sendPC( &stSendHead, (BYTE *)&stRsp180, sizeof(stRsp180));	//送信
		return FALSE;
	}else{
//==========================================
//[NSV3 Porting] Resolved Planio #704
//Removed _os_open() and _os_close() function
//added statvfs() to get the free space and closedir() to close the opened directory
//==========================================
#ifndef _LINUX
		_os_getstat(path,SS_DISKFREE,&freestat);
		_os_close( path );
#else
		statvfs(name,&st1);
		closedir(dp);
#endif/*_LINUX*/
	}

	sprintf( cDownloadPath, "%s%s", CfCurrentDir,Info->cFileName );
	ret = stat(cDownloadPath,&sbuf);
	if(ret == 0){
//==========================================
//[NSV3 Porting] Resolved Planio #704
//calculating total blocks required to store the file
//==========================================
#ifndef _LINUX
		dDeleteFileSize = sbuf.st_size / freestat.bsize;
#else
		dDeleteFileSize = sbuf.st_size / st1.f_bsize; //calculating total blocks required to store the file
#endif/*_LINUX*/
	}
	
//==========================================
//[NSV3 Porting] Resolved Planio #704
//Checking if either file can be downloaded to SDCard or not
//==========================================
#ifndef _LINUX
	bavail = ( Info->dwSize / freestat.bsize ) + 3;
	if((freestat.bavail + dDeleteFileSize) >  bavail){	// 空き容量-1024 > 書込サイズ
		return TRUE;
	}
#else
	DWORD dwSize = ((Info->dwSize & 0xFF000000) >> 24) | ((Info->dwSize & 0x00FF0000) >> 8) | ((Info->dwSize & 0xFF00)<< 8) | ((Info->dwSize & 0xFF)<< 24);
	bavail = ( dwSize / st1.f_bsize ) + 3;
	if((st1.f_bavail + dDeleteFileSize) >  bavail){	// 空き容量-1024 > 書込サイズ
		return TRUE;
	}
#endif/*_LINUX*/

	stRsp180.bCmd1 = RSP_CMD1;						//コマンドコード
	stRsp180.bCmd2 = RSP_CMD2;
	stRsp180.bECode_h = (BYTE)(FINS_DWNLOAD_DISKFULL >> 8);
	stRsp180.bECode_l = (BYTE)FINS_DWNLOAD_DISKFULL;
	memcpy(stRsp180.bUuid,Info->stCom.bUuid,16);			//ＵＵＩＤ
	stRsp180.dwDpid = Info->stCom.dwDpid;				//ディスパッチＩＤ
	ret = sendPC( &stSendHead, (BYTE *)&stRsp180, sizeof(stRsp180));	//送信
	return FALSE;
}

/****************************************************************************/
/*モジュール名称: AptNsCommentMain												*/
/*モジュール説明: NS本体機種獲得関数										*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:受信ﾍｯﾀﾞ、rvdat:受信ﾃﾞｰﾀ					*/
/*戻り値		: 正常：TRUE、異常：FALSE									*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :01/02/23:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL	AptNsCommentMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtNsCommentTypeFrm	*stRv;
	APtNsCommentOkFrm	stRsp;
	WORD				wlen;
	DWORD				dwStatus=0;
	FILE				*fp;
	char				pBuf[128];

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	memset(&stRsp,0,sizeof(APtNsCommentOkFrm));
	stRv = (APtNsCommentTypeFrm *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = stRv->dwDpid;

	if((fp = fopen("/fr0/sys/Version","r")) == NULL){	/*A*/		//NSV3 porting: correct path : FinsAPT
		stRsp.dwStatus = FINS_VERSIONTXT_GETERR;
		dwStatus = FINS_VERSIONTXT_GETERR;
	}else{
		while(feof(fp) == 0){
			memset(pBuf,0,128);
			fgets(pBuf,128,fp);
			if(strncmp(pBuf,"Comment=",8) == 0){
				memcpy(stRsp.bNsComment,pBuf+8,strlen(pBuf)-9);
				break;
			}
		}
		fclose(fp);
	}
	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
	wlen = sizeof(stRsp);
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
	}
	return( TRUE );
}

/****************************************************************************/
/*モジュール名称: AptNsPrjVerMain											*/
/*モジュール説明: NS内プロジェクトバージョン取得							*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:受信ﾍｯﾀﾞ、rvdat:受信ﾃﾞｰﾀ					*/
/*戻り値		: 正常：TRUE、異常：FALSE									*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :01/02/23:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL	AptNsPrjVerMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtNsPrjVerTypeFrm	*stRv;
	APtNsPrjVerOkFrm	stRsp;
	WORD				wlen;
	DWORD				dwStatus=0;
	IPINSINFO	Ipiinfo;
	int32				SysLang;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}

	memset(&stRsp,0,sizeof(APtNsPrjVerOkFrm));
	stRv = (APtNsPrjVerTypeFrm *)rvdat;
	// データ部作成
	stRsp.bCmd1 = RSP_CMD1;
	stRsp.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.bUuid,stRv->bUuid,sizeof(stRsp.bUuid));

	// Dispatch ID 設定
	stRsp.dwDpid = stRv->dwDpid;

	ghPrj = AptIPIOpenPrj( ghIPIHandle );
	if( ghPrj == NULL ){
		stRsp.dExist = 0;
	}else{
		stRsp.dExist = 1;
		if(IPIGetNSInfo(ghPrj,&Ipiinfo) == 0){
			stRsp.dVersion = Ipiinfo.nVersion;
			getLanguageNumber_ini((int32 *)&SysLang);
			stRsp.dLang = SysLang;
			strcpy(stRsp.bType,Ipiinfo.szType);
		}
		IPIClosePrj( ghPrj );
		ghPrj = NULL;
	}
	stRsp.bECode_h=(dwStatus >> 8);
	stRsp.bECode_l=dwStatus;
//==============================================================================
// [NSV3 Porting] Porting changes.
//==============================================================================
#ifdef _LINUX
	stRsp.dwDpid = stRsp.dwDpid << 8;
	/* Uuid is 18 bytes in request message and 16 bytes in resp.
	 * this has affected how dwDpid is read. This 8 bit shift is  done to compensate it.
	 */
	stRsp.dExist 	= SWAPWORD(stRsp.dExist);
	stRsp.dLang 	= SWAPWORD(stRsp.dLang);
	stRsp.dVersion 	= SWAPWORD(stRsp.dVersion);
	stRsp.dwStatus 	= SWAPLONG(stRsp.dwStatus);
#endif/*_LINUX*/
	wlen = sizeof(stRsp);
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE);
	}
	return( TRUE );
}

/****************************************************************************/
/*モジュール名称: AptSecurityMain											*/
/*モジュール説明: セキュリティ問い合わせ									*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:受信ﾍｯﾀﾞ、rvdat:受信ﾃﾞｰﾀ					*/
/*戻り値		: 正常：TRUE、異常：FALSE									*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	井城  :05/04/06:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL	AptSecurityMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtSecurityFrm		*stRv;
	APtSecurityRspFrm	stRsp;
	FILE 				*fp;
	DWORD				dwStatus=0;
	WORD				wlen;
	INT					upload_flg;
	char				File_Name_Path[128];
	BYTE				hash[20];

	gQuest_Pass = 0;		/* パスワード問い合わせ有無 */	 //Password inquiry availability

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead) == C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}
	
	memset(&stRsp,0,sizeof(APtSecurityRspFrm));
	stRv = (APtSecurityFrm *)rvdat;
	
	// データ部作成
	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.stCom.bUuid,stRv->stCom.bUuid,sizeof(stRsp.stCom.bUuid));

	// Dispatch ID 設定
	stRsp.stCom.dwDpid = stRv->stCom.dwDpid;

	// ダウンロード転送問い合わせ
	if( GetProjectFileHashcode(hash) ){		// ハッシュコードあり？
		stRsp.dDownPassExist = PASSWORD_NG;
	}else{
		stRsp.dDownPassExist = PASSWORD_OK;
	}

	// アップロード転送問い合わせ
	// NSTrans.datファイルの確認
	memset(File_Name_Path,0,sizeof(File_Name_Path));
	sprintf(File_Name_Path,"%s/%s",PROFILE_PATH,DAT_FILE_NAME);

	if((fp = fopen(File_Name_Path,"r")) != NULL){
		upload_flg = fgetc(fp);
		if( upload_flg != '0' ){
			stRsp.dUpPassExist = PASSWORD_OK;			// アップロード転送可能
		}
		else {
			stRsp.dUpPassExist = PASSWORD_NG;			// アップロード転送禁止
		}
		fclose(fp);
	}
	// ファイルOPEN不可
	else {
		stRsp.dUpPassExist = PASSWORD_NG;				// アップロード転送可能
	}

	// 終了コード作成
	stRsp.stCom.bECode_h = (dwStatus >> 8);
	stRsp.stCom.bECode_l = dwStatus;
//====================================================
// [NSV3 Porting] Porting changes. Swap all multibyte
// variable values.
//====================================================
#ifdef _LINUX
	stRsp.stCom.dwDpid = SWAPLONG(stRsp.stCom.dwDpid);
	stRsp.dDownPassExist = SWAPWORD(stRsp.dDownPassExist);
	stRsp.dUpPassExist = SWAPWORD(stRsp.dUpPassExist);
#endif/*_LINUX*/
	// 送信処理
	wlen = sizeof(stRsp);
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen) != TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE );
	}
	
	return( TRUE );
}

/****************************************************************************/
/*モジュール名称: AptPasswordMain											*/
/*モジュール説明: パスワード認証											*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:受信ﾍｯﾀﾞ、rvdat:受信ﾃﾞｰﾀ					*/
/*戻り値		: 正常：TRUE、異常：FALSE									*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	井城  :05/04/06:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL	AptPasswordMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtPasswordFrm		*stRv;
	APtPasswordRspFrm	stRsp;
	FILE 				*fp;
	DWORD				dwStatus=0;
	WORD				wlen;
	char				buf[16];	// アップロード、ダウンロード用のパスワード
	BYTE				hash[20];
	int					i;
	BYTE				bUdata,bDdata;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead) == C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}
	
	memset(&stRsp,0,sizeof(APtPasswordRspFrm));
	stRv = (APtPasswordFrm *)rvdat;
	
	// データ部作成
	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.stCom.bUuid,stRv->stCom.bUuid,sizeof(stRsp.stCom.bUuid));

	// Dispatch ID 設定
	stRsp.stCom.dwDpid = stRv->stCom.dwDpid;
	
	// パスワード認証
	memset(buf, 0, sizeof(buf));
	
	if( GetProjectFileHashcode(hash) ){		// ハッシュコードあり？
		stRsp.dPassword = PASSWORD_OK;
	}else{
		for(i=0;i<16;i++){
			bUdata = 0;
			if( (stRv->cPassword[i*2] >= '0') && (stRv->cPassword[i*2] <= '9') ){
				bUdata = stRv->cPassword[i*2] - '0';
			}else if( (stRv->cPassword[i*2] >= 'A') && (stRv->cPassword[i*2] <= 'F') ){
				bUdata = stRv->cPassword[i*2] - 0x37;
			}else if( (stRv->cPassword[i*2] >= 'a') && (stRv->cPassword[i*2] <= 'f') ){
				bUdata = stRv->cPassword[i*2] - 0x57;
			}
			bDdata = 0;
			if( (stRv->cPassword[i*2+1] >= '0') && (stRv->cPassword[i*2+1] <= '9') ){
				bDdata = stRv->cPassword[i*2+1] - '0';
			}else if( (stRv->cPassword[i*2+1] >= 'A') && (stRv->cPassword[i*2+1] <= 'F') ){
				bDdata = stRv->cPassword[i*2+1] - 0x37;
			}else if( (stRv->cPassword[i*2+1] >= 'a') && (stRv->cPassword[i*2+1] <= 'f') ){
				bDdata = stRv->cPassword[i*2+1] - 0x57;
			}
			buf[i] = ( bUdata << 4 ) | bDdata;
		}
		if( memcmp( hash , buf , 16) == 0 ){
			stRsp.dPassword = PASSWORD_OK;
		}else{
			stRsp.dPassword = PASSWORD_NG;
		}
	}

	// 終了コード作成
	stRsp.stCom.bECode_h = (dwStatus >> 8);
	stRsp.stCom.bECode_l = dwStatus;

	// 送信処理
	wlen = sizeof(stRsp);
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen) != TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE );
	}

	return( TRUE );
}

/****************************************************************************/
/*モジュール名称: AptEventClearMain											*/
/*モジュール説明: 履歴クリア												*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:受信ﾍｯﾀﾞ、rvdat:受信ﾃﾞｰﾀ					*/
/*戻り値		: 正常：TRUE、異常：FALSE									*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	井城  :05/04/06:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL	AptEventClearMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtEventClearFrm	*stRv;
	APtEventClearRspFrm	stRsp;
	DWORD				dwStatus=0;
	WORD				wlen;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead) == C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		dwStatus = FINS_DATA_HEADERERR;
		return FALSE;
	}
	
	memset(&stRsp,0,sizeof(APtEventClearRspFrm));
	stRv = (APtEventClearFrm *)rvdat;
	
	// データ部作成
	stRsp.stCom.bCmd1 = RSP_CMD1;
	stRsp.stCom.bCmd2 = RSP_CMD2;

	// UUID 設定
	memcpy(stRsp.stCom.bUuid,stRv->stCom.bUuid,sizeof(stRsp.stCom.bUuid));

	// Dispatch ID 設定
	stRsp.stCom.dwDpid = stRv->stCom.dwDpid;

	// イベントメモリクリア
	clear_event_memory();

	// 終了コード作成
	stRsp.stCom.bECode_h = (dwStatus >> 8);
	stRsp.stCom.bECode_l = dwStatus;

	// 送信処理
	wlen = sizeof(stRsp);
//==============================================================================
// [NSV3 Porting] swap required
//==============================================================================
#ifdef _LINUX
	stRsp.stCom.dwDpid = SWAPLONG(stRsp.stCom.dwDpid);
	stRsp.stCom.dwStatus = SWAPLONG(stRsp.stCom.dwStatus);
#endif/*_LINUX*/
	if( sendPC( &stSendHead, (BYTE *)&stRsp, wlen) != TRUE){
		AptEventErrSave(FINS_COMDEV_SENDERR);
		return( FALSE );
	}
	
	return( TRUE );
}

/****************************************************************************/
/*モジュール名称: AptExtCommand												*/
/*モジュール説明: 拡張コマンド判定処理										*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:受信ﾍｯﾀﾞ、rvdat:受信ﾃﾞｰﾀ					*/
/*戻り値		: 正常：TRUE、異常：FALSE									*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/29:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void AptExtCommand(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD	stSendHead;
	DWORD	dwStatus=0;
	WORD	wlen;
	CHAR	stName[42];
	APtExtFrm	*stExtRv;

	stExtRv = (APtExtFrm *)rvdat;
//==============================================================================
// [NSV3 Porting] swap required
//==============================================================================
#ifdef _LINUX
	stExtRv->wParam = SWAPWORD(stExtRv->wParam);
#endif/*_LINUX*/
	switch(stExtRv->wParam){
		case	0x0001:		/* 画面ﾃﾞｰﾀﾌｧｲﾙﾘｽﾄ作成処理 */
			AptFileListMain(receiveHead, rvdat);
			break;
		default:
			break;
	}
	return;
}
/****************************************************************************/
/*モジュール名称: Apt_MakeFileList_Dir										*/
/*モジュール説明: 指定ﾃﾞｨﾚｸﾄﾘのﾌｧｲﾙﾘｽﾄ作成									*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:file_p:出力ﾌｧｲﾙﾎﾟｲﾝﾀ、dir_name:ﾃﾞｨﾚｸﾄﾘ、kind:種別		*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/07:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static error_code Apt_MakeFileList_Dir( FILE *file_p , char *dir_name , u_int8 kind )
{
	DIR				*dir;
	struct dirent	*dp;
	path_id		f_path_i;			/* ﾊﾟｽID */
	int			ret_code;			/* ﾘﾀｰﾝ値 */
	struct tm	loctime;
	//fd_stats	fdbuf;
//====================================================
// [NSV3 Porting] Porting changes. rename 'stat' to 
// stat1 to avoid confusion with function stat().
//====================================================
#ifndef _LINUX	
	struct stat stat;
#else
	struct stat stat1;
#endif/*_LINUX*/
	F_BCD_TIME	Bcdtm;
#ifndef _LINUX	
	int32		tempsize = sizeof(stat);
#else
	int32		tempsize = sizeof(stat1);
#endif	

	/*** 引数ﾁｪｯｸ ***/
	if( file_p == NULL ){	/* ﾌｧｲﾙﾎﾟｲﾝﾀがNULL */
		return( ERROR );	/* ｴﾗｰﾘﾀｰﾝ */
	}

	/*** 指定ﾃﾞｨﾚｸﾄﾘのﾌｧｲﾙ一覧作成処理 ***/
	dir = opendir( dir_name );	/* ﾃﾞｨﾚｸﾄﾘｵｰﾌﾟﾝ */
	if( dir == NULL ){
		return( ERROR );	/* ｴﾗｰﾘﾀｰﾝ */
	}
#ifndef _LINUX
	ret_code = _os_open( dir_name , S_IREAD|S_IFDIR, &f_path_i);	/* ﾊﾟｽID取得 */
	if( ret_code != 0 ){
		closedir( dir );
		return( ERROR );	/* ｴﾗｰﾘﾀｰﾝ */
	}
#endif
	for ( dp = readdir( dir ); dp != NULL; dp = readdir( dir ) ){	/* ﾌｧｲﾙ名取得 */
		if ( dp->d_name[0] == '.' ){	/* 自ﾃﾞｨﾚｸﾄﾘは登録しない */
			continue;
		}
//=========================================================
//[NSV3 Porting] using linux's 'stat' instead of 'fdbuf'.
//=========================================================
#ifdef _LINUX
		if ((kind == APT_PROFILE) && (chk_ini(dp->d_name, strlen(dp->d_name)) == FALSE)) {
			continue;	/* /fr0/etcはiniファイルだけが対象 */
		}
#endif/*_LINUX*/
//====================================================
// [NSV3 Porting] Porting changes. Get details from file.
//====================================================
#ifndef _LINUX
		ret_code = _os_gs_fdinf(f_path_i, tempsize, dp->d_addr, &fdbuf);	/* ﾌｧｲﾙ更新日付取得 */
		if( ret_code < 0 ){
			_os_close(f_path_i);
			closedir( dir );
			return( ERROR );	/* ｴﾗｰﾘﾀｰﾝ */
		}
		loctime = *localtime(&(stat.st_mtime));	/* 日付変換 */		
#else
		char tmp[50] = {0};
		sprintf(tmp,"%s/%s",dir_name,dp->d_name);
		int ret1 = stat(tmp,&stat1);
		if(ret1 != 0)
		{
			return( ERROR );
		} 
		loctime = *localtime(&(stat1.st_mtim.tv_sec));	/* 日付変換 */
#endif /* LINUX */
		FileTimeToBCD((u_int16)(loctime.tm_year+1900),
								(u_int16)(loctime.tm_mon+1),
								(u_int16)loctime.tm_mday,
								(u_int16)loctime.tm_hour,
								(u_int16)loctime.tm_min,
								(u_int16)loctime.tm_sec,
								&Bcdtm);
		/* ﾌｧｲﾙ保存 */
		/* ﾌｫｰﾏｯﾄ:	ﾌｧｲﾙ名(可変長),
					ﾌｧｲﾙｻｲｽﾞ(16進8桁),
					ﾌｧｲﾙ西暦上位(BCD2桁),
					ﾌｧｲﾙ西暦下位(BCD2桁),
					ﾌｧｲﾙ月(BCD2桁),
					ﾌｧｲﾙ日(BCD2桁),
					ﾌｧｲﾙ時(BCD2桁),
					ﾌｧｲﾙ分(BCD2桁),
					ﾌｧｲﾙ秒(BCD2桁),
					ﾌｧｲﾙ種別(16進2桁)		*/
//====================================================
// [NSV3 Porting] Porting changes. rename 'stat' to 
// stat1 to avoid confusion with function stat().
//====================================================					
#ifndef _LINUX					
		ret_code = fprintf(file_p,"%s,%08X,%02X%02X%02X%02X%02X%02X%02X,%02X\n",
									dp->d_name,stat.st_size,Bcdtm.bYear[0],Bcdtm.bYear[1],Bcdtm.bMth,
													Bcdtm.bDay,Bcdtm.bHr,Bcdtm.bMnt,Bcdtm.bSec,kind);
#else
		ret_code = fprintf(file_p,"%s,%08X,%02X%02X%02X%02X%02X%02X%02X,%02X\n",
									dp->d_name,stat1.st_size,Bcdtm.bYear[0],Bcdtm.bYear[1],Bcdtm.bMth,
													Bcdtm.bDay,Bcdtm.bHr,Bcdtm.bMnt,Bcdtm.bSec,kind);
#endif/*_LINUX*/
		if( ret_code < 0 ){
//====================================================
// [NSV3 Porting] Not needed
//====================================================
#ifndef _LINUX	
			_os_close(f_path_i);
#endif/*_LINUX*/
			closedir( dir );
			return( ERROR );	/* ｴﾗｰﾘﾀｰﾝ */
		}
	}
//====================================================
// [NSV3 Porting] Not needed
//====================================================
#ifndef _LINUX	
	_os_close(f_path_i);
#endif/*_LINUX*/
	closedir( dir );

	return( SUCCESS );	/* 正常ﾘﾀｰﾝ */
}

/****************************************************************************/
/*モジュール名称: Apt_MakeFileList											*/
/*モジュール説明: 画面ﾃﾞｰﾀﾌｧｲﾙﾘｽﾄ作成ﾒｲﾝ									*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:なし													*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/07:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static DWORD Apt_MakeFileList(CHAR *name)
{
	FILE		*file_p = NULL;		/* 画面ﾃﾞｰﾀﾌｧｲﾙﾘｽﾄﾎﾟｲﾝﾀ */
	error_code	func_ret = 0;
	CHAR		stName[50];

	strcpy(stName,"/r0/");
	strcat(stName,name);
//============================================
// [NSV3 Porting] Not needed.
//============================================
#ifndef _LINUX
//	_os_delete( stName , S_IREAD | S_IWRITE );		/* /r0ﾌｧｲﾙ削除 */
#else
	remove(stName);			//NSV3 Porting: remove existing file: FinsAPT
#endif/*_LINUX*/
	file_p = fopen( stName ,"a+");					/* ﾌｧｲﾙｵｰﾌﾟﾝ */
	if( file_p == NULL ){									/* ﾌｧｲﾙｵｰﾌﾟﾝ失敗 */
		return ( FINS_DIRLIST_CRTERR );						/* ﾌｧｲﾙｵｰﾌﾟﾝｴﾗｰ */
	}

	/*** /fr1のﾌｧｲﾙﾘｽﾄ作成 ***/
	func_ret = Apt_MakeFileList_Dir( file_p , APT_CRTPRG_PATH , APT_CRTPRG );
	if( func_ret != SUCCESS ){
		fclose(file_p);
		/* ﾌｧｲﾙｸﾛｰｽﾞ */
//========================================
// [NSV3 Porting] Not needed.
//========================================
#ifndef _LINUX
		_os_delete( stName , S_IREAD | S_IWRITE );	/* ﾌｧｲﾙ削除 */
#endif/*_LINUX*/
		return( FINS_DIRLIST_CRTERR );
	}

//====================================================
// [NSV3 Porting] :: currently not supporting fr2.
//====================================================
#ifndef _LINUX
	/*** /fr2のﾌｧｲﾙﾘｽﾄ作成 ***/
	if( gFr2_fg ){	/* /fr2搭載版 */
		func_ret = Apt_MakeFileList_Dir( file_p , APT_CRTPRG_PATH2 , APT_CRTPRG2 );
		if( func_ret != SUCCESS ){
			fclose(file_p);										/* ﾌｧｲﾙｸﾛｰｽﾞ */
#ifndef _LINUX	//NSV3 Porting :: Not needed.
			_os_delete( stName , S_IREAD | S_IWRITE );	/* ﾌｧｲﾙ削除 */
#endif/*_LINUX*/
			return( FINS_DIRLIST_CRTERR );
		}
	}
#endif /* _LINUX */
	/*** /fr0/etcのﾌｧｲﾙﾘｽﾄ作成 ***/
	func_ret = Apt_MakeFileList_Dir( file_p , PROFILE_PATH , APT_PROFILE );
	if( func_ret != SUCCESS ){
		fclose(file_p);										/*ﾌｧｲﾙｸﾛｰｽﾞ */
//=========================================
// [NSV3 Porting] Not needed.
//=========================================
#ifndef _LINUX
		_os_delete( stName , S_IREAD | S_IWRITE );	/* ﾌｧｲﾙ削除 */
#endif/*_LINUX*/
		return( FINS_DIRLIST_CRTERR );
	}

	fclose(file_p);										/* ﾌｧｲﾙｸﾛｰｽﾞ */
	return( 0 );
}

/****************************************************************************/
/*モジュール名称: Apt_GetCapa												*/
/*モジュール説明: ﾃﾞｨﾚｸﾄﾘ空き容量算出ﾒｲﾝ									*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:dir_name:ﾃﾞｨﾚｸﾄﾘ名称、capa_size:空き容量ｻｲｽﾞへのﾎﾟｲﾝﾀ	*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/07:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
DWORD	Apt_GetCapa( char *dir_name , DWORD *capa_size )
{
	int				ret;
	size_t			bavail;
	gs_diskfree_pb	freestat;
	path_id			path;			/* パスID */
	struct	stat	sbuf;

	// ﾃﾞｨﾚｸﾄﾘの空き容量を算出する
	freestat.bavail = 0;
	ret = _os_open( dir_name , FAM_DIR , &path );
	if( ret != 0 ){	// 異常終了
		return( FINS_DWNLOAD_MALLOC );
	}else{
		ret = _os_getstat(path,SS_DISKFREE,&freestat);
		if( ret != 0 ){	// 異常終了
			_os_close( path );
			return( FINS_DWNLOAD_MALLOC );
		}
		_os_close( path );
	}
	// freestat.bsize:1ﾌﾞﾛｯｸあたりのｻｲｽﾞ
	// freestat.bavail:空きﾌﾞﾛｯｸ

	*capa_size = freestat.bavail * freestat.bsize;
	return( 0 );
}

/****************************************************************************/
/*モジュール名称: Apt_SaveEtcToR0											*/
/*モジュール説明: /fr0/etcのﾌｧｲﾙを/r0/etcsaveにｺﾋﾟｰする						*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:なし													*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/07:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
#define		FILE_SAVE_DIR	"/r0/etcsave"
#define		FILE_FR0_ETC	"/fr0/etc"

static error_code Apt_SaveEtcToR0()
{
	int	ret;
	char command[64];

	/*** ﾃﾞｨﾚｸﾄﾘ作成 ***/
	ret = _os_makdir( FILE_SAVE_DIR , S_IREAD | S_IWRITE | S_IEXEC , S_IREAD | S_IWRITE | S_IEXEC);
	if((ret != 0) && (ret != EOS_CEF)){
		return( ERROR );
	}
	/*** ﾌｧｲﾙｺﾋﾟｰ処理 ***/
	memset( command , 0 , sizeof(command) );
//===============================================
// [NSV3 Porting] Porting changes.
//===============================================
#ifdef _LINUX
	sprintf( command ,"cp -r %s/* %s", FILE_FR0_ETC , FILE_SAVE_DIR );
#else
	sprintf( command ,"copy -r %s/* %s", FILE_FR0_ETC , FILE_SAVE_DIR );
#endif/*_LINUX*/
	ret = system(command);
	if( ret != 0 ){
		return( ERROR );
	}
	return( SUCCESS );
}

/****************************************************************************/
/*モジュール名称: Apt_SaveR0ToEtc											*/
/*モジュール説明: /r0/etcsaveのﾌｧｲﾙを/fr0/etcにｺﾋﾟｰする						*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:なし													*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/07:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static error_code Apt_SaveR0ToEtc()
{
	int	ret;
	char command[64];

	/*** ﾃﾞｨﾚｸﾄﾘ作成 ***/
	ret = _os_makdir( PROFILE_PATH , S_IREAD | S_IWRITE | S_IEXEC , S_IREAD | S_IWRITE | S_IEXEC);
	if((ret != 0) && (ret != EOS_CEF)){
		return( ERROR );
	}

	/*** ﾌｧｲﾙｺﾋﾟｰ処理 ***/
	memset( command , 0 , sizeof(command) );
//=========================================
// [NSV3 Porting] changes copy command to linux equivalent
//=========================================
#ifdef _LINUX
	sprintf( command ,"cp -r %s/* %s", FILE_SAVE_DIR , FILE_FR0_ETC );
#else
	sprintf( command ,"copy -r %s/* %s", FILE_SAVE_DIR , FILE_FR0_ETC );
#endif/*_LINUX*/
	ret = system( command );
	if( ret != 0 ){
		return( ERROR );
	}
	return( SUCCESS );
}

/****************************************************************************/
/*モジュール名称: Apt_FormatSystem											*/
/*モジュール説明: ｼｽﾃﾑ領域をﾌｫｰﾏｯﾄする										*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:なし													*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/07:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static error_code Apt_FormatSystem()
{
	int				sta;
//=========================================
// [NSV3 Porting] cleaning /fr0
//=========================================
#ifndef _LINUX
	sta = system("format /fr0fmt -r -v=\"\" -nv -np");
#else
	sta = system("rm -rf /fr0/*");
#endif/*_LINUX*/
	if( sta != 0){
		return( ERROR );
	}
	return( SUCCESS );
}

/****************************************************************************/
/*モジュール名称: verify													*/
/*モジュール説明: ｼｽﾃﾑ領域のOSｱｯﾌﾟﾃﾞｰﾄﾍﾞﾘﾌｧｲ								*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:なし													*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/10:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static error_code verify(flash_param *fpar)
{
	u_int32				*src;
	volatile	u_int32	*dst;
	u_int32		i,data_L;
	error_code	ec;

	src = (u_int32 *)fpar->src;
	dst = (u_int32 *)fpar->start_pa;
	for (i = ( fpar->size / 4 ) ; i > 0; --i)
	{
		ec = io_read( (void *)dst , &data_L , 4 );
		if( ec != SUCCESS ){
			return( ec );
		}
		dst ++;
		if (*src++ != data_L)
		{
			--src;
			--dst;
			return ERROR;
		}
	}
	return SUCCESS;
}

/****************************************************************************/
/*モジュール名称: prog														*/
/*モジュール説明: ｼｽﾃﾑ領域のOSｱｯﾌﾟﾃﾞｰﾄ実行									*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:なし													*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/10:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static error_code prog(flash_param *fpar)
{
	error_code	err;

	if (fpar->bus_width != 32 || fpar->dev_width != 8)
	{
		return ERROR;
	}

	if ((err = flash_devid(fpar)) != SUCCESS)
	{
		return err;
	}

	if ((err = flash_program(fpar)) != SUCCESS)
	{
		return err;
	}

	return verify(fpar);
}

/****************************************************************************/
/*モジュール名称: Apt_Pflash												*/
/*モジュール説明: ｼｽﾃﾑ領域のOSｱｯﾌﾟﾃﾞｰﾄ実行処理ﾒｲﾝ							*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:なし													*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/10:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
#define BOOTFILE_SIZE	0x1f0000
#define BOOTFILE_START	0xa0010000
#define SECTOR_SIZE		0x10000
#define MAX_SIZE		0x400000

#define	START_ADDR	0xa0000000
#define	END_ADDR	0xa0200000
#define	DEV_WIDTH	8
#define	BUS_WIDTH	32
#define	PAGE_SIZE	256
const u_char	*modname = "romimg";

static error_code Apt_Pflash()
{
	flash_param	fparam;
	mh_com		*mod_hd;
	u_char		*mod_exec;
	u_int16		tl, ar;
	error_code	err;

	error_code	ec;
	int	pid;

	fparam.start_pa  = (u_char *)START_ADDR;
	fparam.end_pa    = (u_char *)END_ADDR;
	fparam.dev_width = DEV_WIDTH;
	fparam.bus_width = BUS_WIDTH;
	fparam.page_size = PAGE_SIZE;

	/*	I/Oﾎﾟｰﾄ出力のｵｰﾌﾟﾝ	*/
	err = _os_open( "/po0", S_IREAD | S_IWRITE, &io_path_id );
	if( err != SUCCESS ){
		return ERROR;
	}

	fparam.start_pa = (u_char *)(BOOTFILE_START);
	fparam.end_pa = (u_char *)(fparam.start_pa + SECTOR_SIZE);

	while((u_int32)fparam.start_pa < BOOTFILE_SIZE + BOOTFILE_START)
	{
		err = flash_erase_blk( &fparam );
		if( err != SUCCESS ){
			_os_close( io_path_id );
			return ERROR;
		}
		fparam.start_pa = (u_char *)(fparam.start_pa + SECTOR_SIZE);
		fparam.end_pa = (u_char *)(fparam.end_pa + SECTOR_SIZE);
	}
	fparam.start_pa = (u_char *)(BOOTFILE_START);

	tl = mktypelang(MT_DATA, ML_ANY);
	if ((err = _os_link((char **)&modname, &mod_hd, (void **) &mod_exec, &tl, &ar)) != SUCCESS)
	{
		_os_close( io_path_id );
		return ERROR;
	}

	fparam.src = mod_exec;
	fparam.size = 
		((u_int32)mod_hd + (u_int32)mod_hd->m_size - sizeof(u_int32)) - (u_int32)mod_exec;

	if (fparam.size > MAX_SIZE) fparam.size = MAX_SIZE;

	fparam.end_pa = fparam.start_pa + fparam.size;

	err = prog(&fparam);

	_os_unlink(mod_hd);
	_os_close( io_path_id );

	return err;
}

/****************************************************************************/
/*モジュール名称: AptFileListMain											*/
/*モジュール説明: 画面ﾃﾞｰﾀﾌｧｲﾙ作成ｺﾏﾝﾄﾞ受信処理								*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:FINSﾍｯﾄﾞ,rvdat:FINSﾃﾞｰﾀ					*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/10:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL AptFileListMain(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD	stSendHead;
	APtIDComFmt	*stIDRv;		/* ｺﾏﾝﾄﾞﾌｫｰﾏｯﾄ */
	APtExtRspFrm stIdRsp;		/* ﾚｽﾎﾟﾝｽﾌｫｰﾏｯﾄ */
	DWORD	dwStatus=0;
	WORD	wlen;
	CHAR	stName[42];
	APtExtFrm	*stExtRv;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		return FALSE;
	}
	stIDRv = (APtIDComFmt *)rvdat;
	// データ部作成（
	stIdRsp.stCom.bCmd1 = stIDRv->bCmd1;
	stIdRsp.stCom.bCmd2 = stIDRv->bCmd2;

	stExtRv = (APtExtFrm *)rvdat;
	strcpy(stName,stExtRv->cName);
	dwStatus = Apt_MakeFileList(stName);	/* ﾌｧｲﾙ作成処理 */

	// UUID 設定
	memcpy(stIdRsp.stCom.bUuid,stIDRv->bUuid,sizeof(stIdRsp.stCom.bUuid));

	// Dispatch ID 設定
	stIdRsp.stCom.dwDpid = stIDRv->dwDpid;

	// Status 設定
	stIdRsp.stCom.dwStatus = dwStatus;

	stIdRsp.stCom.bECode_h=(dwStatus >> 8);
	stIdRsp.stCom.bECode_l=dwStatus;

	// 識別キーワード設定
	wlen = (WORD)(sizeof( stIdRsp ));
//==============================================================================
// [NSV3 Porting] swap required because of endianess
//==============================================================================
#ifdef _LINUX
	stIdRsp.stCom.dwDpid = SWAPLONG(stIdRsp.stCom.dwDpid);
	stIdRsp.stCom.dwStatus = SWAPLONG(stIdRsp.stCom.dwStatus);
#endif/*_LINUX*/

	if( sendPC(&stSendHead, (BYTE *)&stIdRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_VER_SENDERR);
		return( FALSE);
	}

	return(TRUE);
}

#define		FILE_FR0	"/fr0"
/****************************************************************************/
/*モジュール名称: AptGetCapa												*/
/*モジュール説明: 空き容量取得ｺﾏﾝﾄﾞ受信処理									*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:FINSﾍｯﾄﾞ,rvdat:FINSﾃﾞｰﾀ					*/
/*戻り値		: 正常：0、異常：0以外										*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	最上  :08/11/10:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL AptGetCapa(FINSHEAD *receiveHead,BYTE *rvdat)
{
	FINSHEAD	stSendHead;
	APtIDComFmt	*stIDRv;		/* ｺﾏﾝﾄﾞﾌｫｰﾏｯﾄ */
	APtIDRspFmt	stIdRsp;		/* ﾚｽﾎﾟﾝｽﾌｫｰﾏｯﾄ */
	DWORD	dwStatus=0;
	WORD	wlen;
	char	dir_name[64];
	DWORD	size=0;

	// 送信ヘッダーの作成
	if(FinsHead_composeResponse(&stSendHead,receiveHead)== C_RETURN_CODE_FAILED){
		AptEventErrSave(FINS_DATA_HEADERERR);
		return FALSE;
	}

	strcpy(dir_name,FILE_FR0);
	dwStatus = Apt_GetCapa( dir_name , &size );	/* 空き容量算出処理 */

	stIDRv = (APtIDComFmt *)rvdat;
	// データ部作成（
	stIdRsp.bCmd1 = stIDRv->bCmd1;
	stIdRsp.bCmd2 = stIDRv->bCmd2;

	// UUID 設定
	memcpy(stIdRsp.bUuid,stIDRv->bUuid,sizeof(stIdRsp.bUuid));

	// Dispatch ID 設定
	stIdRsp.dwDpid = stIDRv->dwDpid;

	// Status 設定
	stIdRsp.dwStatus = dwStatus;

	stIdRsp.bECode_h=(dwStatus >> 8);
	stIdRsp.bECode_l=dwStatus;

	// 識別キーワード設定
	wlen = (WORD)(sizeof( stIdRsp ));

	if( sendPC(&stSendHead, (BYTE *)&stIdRsp, wlen)!=TRUE){
		AptEventErrSave(FINS_VER_SENDERR);
		return( FALSE);
	}

	return(TRUE);
}

/****************************************************************************/
/* 090114 ishihara	:ホスト情報読み出しコマンド追加のため					*/

/****************************************************************************/
/*モジュール名称: AptHostRdCommand											*/
/*モジュール説明: ホスト情報読み出しコマンド判定処理						*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:receiveHead:受信ﾍｯﾀﾞ、rvdat:受信ﾃﾞｰﾀ					*/
/*戻り値		: 正常：TRUE、異常：FALSE									*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: PLC2	石原  :09/01/14:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void AptHostRdCommand(FINSHEAD *receiveHead, BYTE *rvdat)
{
	FINSHEAD			stSendHead;
	APtHostRdRspFrm		stIdRsp;		/* ﾚｽﾎﾟﾝｽﾌｫｰﾏｯﾄ */
	APtHostRdFrm		*stHostRdRv;
	int					argsBytes;
	u_char				addrbuf[1024];
	WORD				wlen;
	WORD				wEndcode;
	int					TotalHosts;
	int					HostEndNo;
	int					RdStartNo;
	int					RdEndNo;

	// 送信ヘッダーの作成
	if( FinsHead_composeResponse(&stSendHead,receiveHead) == C_RETURN_CODE_FAILED ){
		AptEventErrSave(FINS_DATA_HEADERERR);
		return;
	}
	stHostRdRv = (APtHostRdFrm *)rvdat;
	// コマンドコード部の作成(3225)
	stIdRsp.stCom.bCmd1 = stHostRdRv->stCom.bCmd1;
	stIdRsp.stCom.bCmd2 = stHostRdRv->stCom.bCmd2;
	// UUID設定
	memcpy( stIdRsp.stCom.bUuid, stHostRdRv->stCom.bUuid, sizeof(stIdRsp.stCom.bUuid) );
	// Dispatch ID設定
	stIdRsp.stCom.dwDpid = stHostRdRv->stCom.dwDpid;
	// Status設定
	stIdRsp.stCom.dwStatus = STATUS_RES_SUCCESS;
	// Statusまでのレスポンス長
	wlen = (WORD)( sizeof( APtSdComFmt ) );
	
	switch( stHostRdRv->wDetReq ){
	case	0x0001:		/* 登録ホストアドレス読み出し */
		argsBytes = AptGetHostAddr( addrbuf );	/* ホストアドレス一覧作成処理 */
		if ( argsBytes < 0 ) {
			// Status設定(エラー)
			stIdRsp.stCom.dwStatus = STATUS_RES_ERROR;
		}else if ( argsBytes == 0 ) {
			// Status設定(正常)
			// NSにホスト設定がない場合
			stIdRsp.wTotalHosts = 0;
			stIdRsp.wRdHosts = 0;
			stIdRsp.wEndFlag = 1;
			stIdRsp.wRdBytes = 0;
			wlen += (WORD)( sizeof( stIdRsp.wTotalHosts ) );
			wlen += (WORD)( sizeof( stIdRsp.wRdHosts ) );
			wlen += (WORD)( sizeof( stIdRsp.wEndFlag ) );
			wlen += (WORD)( sizeof( stIdRsp.wRdBytes ) );
		}else {
			// Status設定(正常)
			TotalHosts = argsBytes / 5;
			HostEndNo = TotalHosts - 1;
			RdStartNo = stHostRdRv->wRdStart;
			RdEndNo = RdStartNo + stHostRdRv->wRdLength - 1;
			stIdRsp.wTotalHosts = TotalHosts;
			if ( stHostRdRv->wRdLength == 0 ) {
				// 読み出し要素数=0の場合
				stIdRsp.wRdHosts = 0;
				stIdRsp.wEndFlag = 1;
				stIdRsp.wRdBytes = 0;
			}else if ( RdStartNo > HostEndNo ) {
				// 読み出し開始要素Noが上限を超える場合
				stIdRsp.wRdHosts = 0;
				stIdRsp.wEndFlag = 1;
				stIdRsp.wRdBytes = 0;
			}else if ( RdEndNo >= HostEndNo ) {
				// 読み出しが終端を含む場合
				stIdRsp.wRdHosts = TotalHosts - RdStartNo;
				stIdRsp.wEndFlag = 1;
				stIdRsp.wRdBytes = stIdRsp.wRdHosts * 5;
				memcpy( stIdRsp.args, &addrbuf[RdStartNo * 5], stIdRsp.wRdBytes );
			}else if ( RdEndNo < HostEndNo ) {
				// 読み出しが終端を含まない場合
				stIdRsp.wRdHosts = stHostRdRv->wRdLength;
				stIdRsp.wEndFlag = 0;
				stIdRsp.wRdBytes = stIdRsp.wRdHosts * 5;
				memcpy( stIdRsp.args, &addrbuf[RdStartNo * 5], stIdRsp.wRdBytes );
			}
			wlen += (WORD)( sizeof( stIdRsp.wTotalHosts ) );
			wlen += (WORD)( sizeof( stIdRsp.wRdHosts ) );
			wlen += (WORD)( sizeof( stIdRsp.wEndFlag ) );
			wlen += (WORD)( sizeof( stIdRsp.wRdBytes ) );
			wlen += stIdRsp.wRdBytes;
		}
		wEndcode = FINS_NONERR_SUCCESS;
		break;
	default:
		// エラー(詳細リクエスト範囲外)
		wEndcode = FINS_SERVICE_NOTEXE;
		break;
	}
	// 終了コード設定
	stIdRsp.stCom.bECode_h = (BYTE)(wEndcode >> 8);
	stIdRsp.stCom.bECode_l = (BYTE)(wEndcode);

	// レスポンス送信
	if( sendPC( &stSendHead, (BYTE *)&stIdRsp, wlen ) != TRUE ) {
		AptEventErrSave(FINS_VER_SENDERR);
	}
	return;
}

/****************************************************************************/
/*モジュール名称: AptGetHostAddr											*/
/*モジュール説明: NSホストアドレス一覧作成									*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN:addrbuf:アドレス一覧作成エリアポインタ					*/
/*戻り値		: 正常：作成したデータサイズ(byte数)、異常：(-1)			*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: PLC2	石原  :09/01/14:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
/* NSの画面データに設定されているホストに対して一覧を作成する。          	*/
/* ひとつのホストに対して5byteのデータで構成する。                       	*/
/* +0:接続種別(0:NSJ,1:serialA,2:serialB,3:Ethernet,4:CLK)               	*/
/* +1:プロトコル種別(0:FINS)                                             	*/
/* +2:ホストステータス(将来拡張用0固定)                                    	*/
/* +3:ネットワークアドレス(0～255)                                       	*/
/* +4:ノードアドレス(0～255)                                             	*/
/* 一覧に組み込む対象は、次の条件を全て満たしたものとする。              	*/
/* ・HostType=1(CS1/CJ1),31(CJ2)                                         	*/
/* ・Protocol=2(NTlink),3(FINS)                                          	*/
/* NSにホスト登録されているものを対象とする                             	*/
/****************************************************************************/
static int AptGetHostAddr( u_char *addrbuf )
{

#define HOSTTABLE		"/r0/etc/hosttable.ini"
#define eINSECT			1
#define eOUTSECT		0


	
	NetTbl		ntbl;
	path_id		fp;
	int			inSect = eOUTSECT;
	int			addrsize = 0;
	int			err;
	u_int32		count;
	char		findcnt = 0;
	u_char		HostType;
	u_char		Protocol;
	u_char		NetAddr;
	u_char		NodeAddr;
	u_char		CntType;
	u_char		i;
	char		buff[300];
	char		*ptr;

	/* NSJならコントローラ部をリストに追加 */
	if ( getNSJ() == 1 ) {
		addrbuf[addrsize++] = 0;
		addrbuf[addrsize++] = 0;
		addrbuf[addrsize++] = 0;
		addrbuf[addrsize++] = 0;
		addrbuf[addrsize++] = 0;
	}
	
	/* ネットワークアドレスと種別の生成 */
	err = GetNetworks( &ntbl );
	if ( err != 0 ) {
		return -1;
	}

	/*--------------------------------------------------------------*/
	/*hosttableに登録されている各ホストを調べて条件に一致するホスト */
	/*を出力の対象とする                                            */
	/*--------------------------------------------------------------*/
	/* hosttable.iniファイルを開く */
	err = _os_open( HOSTTABLE, FAM_READ, &fp );
	if ( err != 0 ) {
		return -1;
	}

	for ( ; ; ) {
		/* 一行分を読み出し */
		count = sizeof(buff) - 1;
//=====================================
// [NSV3 Porting] Not needed.
//=====================================
#ifndef _LINUX
		_os_readln( fp, buff, &count );
#endif/*_LINUX*/
		if ( count == 0 ) {
			/* ファイル終端 */
			break;
		}
		buff[count] = 0;
		/* コメント行ならば次の行に進む */
		if ( buff[0] = ';' ) {
			continue;
		}
		/* HOSTセクション内を検索中 */
		if ( inSect == eINSECT ) {
			if ( ptr = strstr( buff, "NetAddr=" ) ) {			/* NetAddr発見 */
				NetAddr = (u_char)atoi( ptr + sizeof("NetAddr=") - 1 );
				findcnt |= 0x04;
			}else if ( ptr = strstr( buff, "NodeAddr=" ) ) {	/* NodeAddr発見 */
				NodeAddr = (u_char)atoi( ptr + sizeof("NodeAddr=") - 1 );
				findcnt |= 0x08;
			}else if ( ptr = strstr( buff, "HostType=" ) ) {	/* HostType発見 */
				HostType = (u_char)atoi( ptr + sizeof("HostType=") - 1 );
				if ( (HostType == 1)||(HostType == 31) ) {
					findcnt |= 0x01;
				}else{
					/* HostTypeがCS1/CJ1/CJ2以外なら次のホストを捜す */
					inSect = eOUTSECT;
					findcnt = 0;
				}
			}else if ( ptr = strstr( buff, "Protocol=" ) ) {	/* Protocol発見 */
				Protocol = (u_char)atoi( ptr+ sizeof("Protocol=") - 1 );
				if ( (Protocol == 2)||(Protocol == 3) ) {
					findcnt |= 0x02;
				}else{
					/* ProtocolがNTlink,FINS以外なら次のホストを捜す */
					inSect = eOUTSECT;
					findcnt = 0;
				}
			}else if ( strstr( buff, "[HOST" ) ) {			/* 検索中に次のHOST発見 */
				/* 各キーを最初から検索 */
				findcnt = 0;
			}else if ( strstr( buff, "[" ) ) {				/* 検索中に別のセクション発見 */
				/* 次のHOSTセクションを検索 */
				inSect = eOUTSECT;
				findcnt = 0;
			}
			/* HostType,Protocolが条件一致しかつ各Addrも全て見つかった */
			if ( findcnt == 0x0F ) {
				/* 情報出力 */
				/* ローカルアドレスの中に一致するものがあるか */
				CntType = 0;
				for ( i = 0; ntbl.localnettbl[0][i] != 255; i++ ) {
					if ( ntbl.localnettbl[0][i] == NetAddr ) {
						CntType = ntbl.localnettbl[1][i];
						break;
					}
				}
				/* 中継アドレスの中に一致するものがあるか */
				if ( CntType == 0 ) {
					for ( i = 0; ntbl.relaynettbl[0][i] != 255; i++ ) {
						if ( ntbl.relaynettbl[0][i] == NetAddr ) {
							/* 中継の場合は接続種別の最上位ビットをON */
							CntType = ntbl.relaynettbl[1][i] | 0x80;
							break;
						}
					}
				}
				/* 一致するアドレスがある場合は出力 */
				if ( CntType != 0 ) {
					addrbuf[addrsize++] = CntType;
					addrbuf[addrsize++] = 0;
					addrbuf[addrsize++] = 0;
					addrbuf[addrsize++] = NetAddr;
					addrbuf[addrsize++] = NodeAddr;
				}
				/* 次のHOSTセクションを検索 */
				inSect = eOUTSECT;
				findcnt = 0;
			}
		/* HOSTセクションを検索 */
		}else{
			if ( strstr( buff, "[HOST" ) ) {
				inSect = eINSECT;
			}
		}
	}
	/* hosttable.iniファイルを閉じる */
	_os_close(fp);
	/* 出力エリアのデータ長を出力 */
	return addrsize;
}
/****************************************************************************/
/*モジュール名称: GetNetworks												*/
/*モジュール説明: NSネットワークアドレス取得								*/
/*--------------------------------------------------------------------------*/
/*引		  数: IN: localnettbl:ローカルネット作成エリアポインタ			*/
/*				:     relaynettbl:中継ネット作成エリアポインタ				*/
/*				: OUT:localnettbl:ローカルネット作成エリアポインタ			*/
/*				:     relaynettbl:中継ネット作成エリアポインタ				*/
/*戻り値		: 正常：正常(0)、異常：(-1)									*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: なし														*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: PLC2	石原  :09/01/30:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
/* FgwAPT.ini内のLocalNetworksとRelayNetworksを参照して接続種別を生成する。 */
/* 手順:                                                                    */
/* servicesからETN/CLK/NTLKの使用有無をチェック。使用ありなら各ユニットIDを */
/* 読み出す。                                                               */
/* LocalNetworksの各要素(x,y)のyがユニットIDと一致するものを探し、そのxを   */
/* 該当接続種別のローカルネットアドレスとする。                             */
/* RelayNetworksの各要素(a,b,c)のbがローカルネットアドレスと一致するものを  */
/* 探し、そのaを該当接続種別の中継ネットアドレスとする。                    */
/* 入出力データの仕様:                                                      */
/* localnettbl                                                              */
/*   [0][x]=ローカルネットアドレス(終端は255)                               */
/*   [1][x]=接続種別(1:SerialA,2:SerialB,3:Ethernet,4:ControllerLink)       */
/* relaynettbl                                                              */
/*   [0][x]=中継ネットアドレス(終端は255)                                   */
/*   [1][x]=接続種別(1:SerialA,2:SerialB,3:Ethernet,4:ControllerLink)       */
/****************************************************************************/

static int GetNetworks( NetTbl *ntbl )
{

#define FGWAPT			"/r0/etc/FgwAPT.ini"
#define TYPE_SER0			1	/* 接続種別:SerialA */
#define TYPE_SER1			2	/* 接続種別:SerialB */
#define TYPE_ETN			3	/* 接続種別:Ethernet */
#define TYPE_CLK			4	/* 接続種別:CLK */

	path_id		fp;
	char		buff[300];
	u_char		CLK_UnitID = 0;
	u_char		ETN_UnitID = 0;
	u_char		NTLK0_UnitID = 0;
	u_char		NTLK1_UnitID = 0;
	u_char		CLK_Use = 0;
	u_char		ETN_Use = 0;
	u_char		NTLK0_Use = 0;
	u_char		NTLK1_Use = 0;
	u_char		CLK_Net = 0;
	u_char		ETN_Net = 0;
	u_char		NTLK0_Net = 0;
	u_char		NTLK1_Net = 0;
	u_char		findcnt = 0;
	int			start;
	int			i;
	u_char		cnt;
	u_char		cnt2;
	u_char		dtc;
	u_char		j;
	char		tmp[4];
	u_char		t_net;
	u_char		t_id;
	u_int32		count;
	int			err;
	u_char		brkcnt=0;
	char		*ptr;

	/* 各テーブルを初期化(先頭を終端) */
	ntbl->localnettbl[0][0] = 255;
	ntbl->relaynettbl[0][0] = 255;
	/* FgwAPT.iniファイルを開く */
	err = _os_open( FGWAPT, FAM_READ, &fp );
	if ( err != 0 ) {
		return -1;
	}
	for ( ; ; ) {
		/* 一行分を読み出し */
		count = sizeof( buff ) - 1;
//==========================================
// [NSV3 Porting] Not needed.
//==========================================
#ifndef _LINUX
		_os_readln( fp, buff, &count );
#endif/*_LINUX*/
		if ( count == 0 ) {
			/* ファイル終端 */
			break;
		}
		buff[count] = 0;

		/* コメント行ならば次の行に進む */
		if ( buff[0] = ';' ) {
			continue;
		}
		/* 各セクションを探す */
		if ( strstr( buff, "[Services]" ) ) {
			findcnt = 1;
			continue;
		}else if ( strstr( buff, "[UnitID]" ) ) {
			findcnt = 2;
			continue;
		}else if ( strstr( buff, "[RouteTable]" ) ) {
			findcnt = 3;
			continue;
		}else if ( strstr( buff, "[" ) ) {	/* 上記以外のセクション */
			findcnt = 0;
			continue;
		}
		/* 各セクション内で必要な情報を検索・データ生成する */
		/* Servicesセクション内 */
		if ( findcnt == 1 ) {
			if ( ptr = strstr( buff, "Services=" ) ) {
				ptr += (sizeof("Services=") - 1);
				if ( strstr( ptr, "CLK" ) ) {	/* CLK使用 */
					CLK_Use = 1;
				}
				if ( strstr( ptr, "ETN" ) ) {	/* ETN使用 */
					ETN_Use = 1;
				}
				if ( strstr( ptr, "NTLK0" ) ) {	/* NTLK0使用 */
					NTLK0_Use = 1;
				}
				if ( strstr( ptr, "NTLK1" ) ) {	/* NTLK1使用 */
					NTLK1_Use = 1;
				}
				/* 全て未使用なら終了 */
				if ( ((CLK_Use)||(ETN_Use)||(NTLK0_Use)||(NTLK1_Use)) == 0 ) {
					/* FgwAPT.iniファイルを閉じる */
					_os_close(fp);
					return 0;
				}
				findcnt = 0;
			}
		/* UnitIDセクション内 */
		}else if ( findcnt == 2 ) {
			if ( ptr = strstr( buff, "CLK=" ) ) {			/* CLKユニットID読み出し */
				CLK_UnitID = (u_char)atoi( ptr + sizeof("CLK=") - 1 );
			}else if ( ptr = strstr( buff, "ETN=" ) ) {	/* ETNユニットID読み出し */
				ETN_UnitID = (u_char)atoi( ptr + sizeof("ETN=") - 1 );
			}else if ( ptr = strstr( buff, "NTLK0=" ) ) {	/* NTLK0ユニットID読み出し */
				NTLK0_UnitID = (u_char)atoi( ptr + sizeof("NTLK0=") - 1 );
			}else if ( ptr = strstr( buff, "NTLK1=" ) ) {	/* NTLK1ユニットID読み出し */
				NTLK1_UnitID = (u_char)atoi( ptr + sizeof("NTLK1=") - 1 );
			}
		/* RouteTableセクション内 */
		}else if ( findcnt == 3 ) {
			/* LocalNetworksの各要素を検索しネットアドレスを生成 */
			if ( strstr( buff, "LocalNetworks=" ) ) {
				cnt2 = 0;
				for( i = sizeof("LocalNetworks=") - 2; i < count; i++ ) {
					if ( buff[i] == '(' ) {
						start = i + 1;
						cnt = 0;
					}else if ( buff[i] == ',' ) {
						/* '('から','までをネットアドレスとして取得 */
						memcpy( &tmp, &buff[start], cnt );
						tmp[cnt] = 0;
						t_net = (u_char)atoi(tmp);
						start = i + 1;
						cnt = 0;
					}else if ( buff[i] == ')' ) {
						/* ','から')'までをUnitIDとして取得 */
						memcpy( &tmp, &buff[start], cnt );
						tmp[cnt] = 0;
						t_id = (u_char)atoi(tmp);
						/* UnitIDがSerial(NTLK),ETN,CLKと一致するものを探す */
						if ( (CLK_Use == 1)&&(t_id == CLK_UnitID) ) {
							ntbl->localnettbl[0][cnt2] = t_net;
							ntbl->localnettbl[1][cnt2] = TYPE_CLK;
							cnt2++;
						}else if ( (ETN_Use == 1)&&(t_id == ETN_UnitID) ) {
							ntbl->localnettbl[0][cnt2] = t_net;
							ntbl->localnettbl[1][cnt2] = TYPE_ETN;
							cnt2++;
						}else if ( (NTLK0_Use == 1)&&(t_id == NTLK0_UnitID) ) {
							ntbl->localnettbl[0][cnt2] = t_net;
							ntbl->localnettbl[1][cnt2] = TYPE_SER0;
							cnt2++;
						}else if ( (NTLK1_Use == 1)&&(t_id == NTLK1_UnitID) ) {
							ntbl->localnettbl[0][cnt2] = t_net;
							ntbl->localnettbl[1][cnt2] = TYPE_SER1;
							cnt2++;
						}
					}else{
						cnt++;
					}
					if ( cnt2 >= MAX_NETTBL ) {
						break;
					}
				}
				ntbl->localnettbl[0][cnt2] = 255;	/* 終端を書き込み */
				brkcnt++;
			}else if ( strstr( buff, "RelayNetworks=" ) ) {
				cnt2 = 0;
				for( i = sizeof("RelayNetworks=") - 2; i < count; i++ ) {
					if ( buff[i] == '(' ) {
						dtc = 0;
						start = i + 1;
						cnt = 0;
					}else if ( buff[i] == ',' ) {
						memcpy( &tmp, &buff[start], cnt );
						tmp[cnt] = 0;
						t_net = (u_char)atoi(tmp);
						if ( dtc == 0 ) {
							/* '('から最初の','までをネットアドレスとして取得 */
							ntbl->relaynettbl[0][cnt2] = t_net;
							dtc = 1;
							start = i + 1;
							cnt = 0;
						}else{
							/* 最初の','から次の','までを中継ネットとして取得 */
							ntbl->relaynettbl[1][cnt2] = t_net;
							cnt2++;
						}
					}else{
						cnt++;
					}
					if ( cnt2 >= MAX_NETTBL ) {
						break;
					}
				}
				ntbl->relaynettbl[0][cnt2] = 255;	/* 終端を書き込み */
				brkcnt++;
			}
			if ( brkcnt == 2 ) {
				break;
			}
		}
	}
	/* FgwAPT.iniファイルを閉じる */
	_os_close(fp);

	/* 中継テーブルに接続種別を設定する(ローカルテーブルを参照) */
	for ( i = 0; ntbl->relaynettbl[0][i] != 255; i++ ) {
		for ( j = 0; ntbl->localnettbl[0][j] != 255; j++ ) {
			/* 中継ネットとローカルネットアドレスが一致する場合、接続種別を設定 */
			if ( ntbl->relaynettbl[1][i] == ntbl->localnettbl[0][j] ) {
				ntbl->relaynettbl[1][i] = ntbl->localnettbl[1][j];
				break;
			}
		}
	}
	
	return 0;
}
#ifdef _LINUX	//NSV3 Porting :: Porting changes.
/* ↓↓↓ダウンロード時に通信ユニットに通知する処理↓↓↓ 張 2012.06.25*/
//static bool isApetnExist          (void);
static char GetApetnUnitID        (void);
static void SendFinsCmd           (char unitID);
static void NotifySoftReset_APETN (void);

/*
  	ソフトウェアリセットを通信ユニットに通知する。

  	目的：ユニットにTCPコネクションをクローズする機会を与えるため
  	行わないと、NSからの接続要求がPLCに何度も拒否されるため、
  	リセット後TCP通信が確立するまで時間がかかってしまう。

  	本来なら全てのTCP通信ユニットにこの処理を入れるべきだが、現状ModbusTCP
  	対応のユニット（APETN）しか支障が出ていないため、APENTだけに実施する。
*/
static void NotifySoftReset(void)
{
	NotifySoftReset_APETN();

	//ほかの通信ユニットにソフトリセットタイミングを通知する場合
	//NotifySoftReset_xxx();
}

static void NotifySoftReset_APETN(void)
{
	//ApEtn.iniファイルがなければ通知しないつもりだったが、
	//ダウンロード(クイック転送)中にファイル操作をすると、CS-D上で「NS本体の画面ファイルを削除できません。（2108）」
	//というエラーが発生するので、無条件でAPETNにFinsコマンドを送信するようにした。レスポンス不要なのでAPETNが
	//存在しなくても特に問題ないと考えられる。
	//if (!isApetnExist()){ return ; }

	/* 送信は一回のみ */
	static bool bFirstTime = true;
	if (bFirstTime)
	{
		char apetnUnitID = GetApetnUnitID();
		SendFinsCmd(apetnUnitID);

		bFirstTime = false;
	}
}

static char GetApetnUnitID(void)
{
	char ret = 0xFF;

	char	EntryValue[32];					/* エントリ値			*/
	int		ValueLen ;						/* 取得したｴﾝﾄﾘ値の長さ	*/

	// 号機番号
	ValueLen = GetPrivateProfileString(UnitIDSection, "APETN", "40",
		                               EntryValue, sizeof(EntryValue), AptIniFileName) ;
	ret =	atoi(EntryValue);

	return ret;
}

static void SendFinsCmd(char unitID)
{
	FINSADR dstAddr;
	dstAddr.byNetAddr = 0;
	dstAddr.byNodeAddr = 0;
	dstAddr.byUnitAddr = unitID;

	FINSHEAD finsHead;
	finsHead.finsPci.ICF = 129;         /* b10000001 レスポンス不要 */
	finsHead.finsPci.RSV = 0;
	finsHead.finsPci.GCT = 2;
	finsHead.finsPci.DNA = 0;           /* 自ネットワーク */
	finsHead.finsPci.DA1 = 0;           /* 自ノード内通信 */
	finsHead.finsPci.DA2 = unitID;
	finsHead.finsPci.SNA = 0;           /* 自ネットワーク */
	finsHead.finsPci.SA1 = 0;           /* 自ノード内通信 */
	finsHead.finsPci.SA2 = gGoukiNo;
	finsHead.finsPci.SID = 0;

	// リセットコマンド
	// 転送プログラムがファイルをダウンロードする前は以下のFinsコマンド・コードを送る
	// APETNがこれを受信したら、TCPコネクションをクローズする
	BYTE sendBuf[2] = { 0x32, 0x25 };
	int sid = FinsHead_compose(&finsHead, C_FINS_PCI_ICF_DEFAULT_VALUE, (LPFINSADDR)&dstAddr, -1);
	int nWcnt = Fins_sendData(handleFins,
					  (LPFINSHEAD)&finsHead,
					  (LPVOID)sendBuf,
					  2);
}
/* ↑↑↑ダウンロード時に通信ユニットに通知する処理↑↑↑ */
#endif
/* 090114 ishihara															*/
/****************************************************************************/


#ifdef DEBUG
void DebugMain()
{
	int	ddd=6;
	DWORD	size=0,ret=0;
	char	name[50];

	while(ddd){
		switch(ddd){
			case	1:
				ret = Apt_MakeFileList(name);
				break;
			case	2:
				ret = Apt_GetCapa("/fr0",&size);
				break;
			case	3:
				ret = Apt_SaveEtcToR0();
				ddd = 0;
				break;
			case	4:
				ret = Apt_SaveEtcToR0();
				ret = Apt_SaveR0ToEtc();
				ddd = 0;
				break;
			case	5:
				ret = Apt_FormatSystem();
				ret = Apt_GetCapa("/fr0",&size);
printf("size=%d\n",size);
				ddd = 0;
				break;
			case	6:
				ret = Apt_Pflash();
printf("ret=%d\n",ret);
				ddd = 0;
				break;
		}
	}
}
#endif
