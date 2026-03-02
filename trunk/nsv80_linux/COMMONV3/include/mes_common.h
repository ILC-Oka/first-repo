/** @file
	@brief メッセージ通信用定義
	@brief (Run⇔Cprocプロセス間通信I/F)
*/
#ifndef ___MESCOMMON_H___
#define ___MESCOMMON_H___

#include "ConfigData.h"
//#include <MAUI/maui_msg.h>
//#include <MAUI/maui.h>

namespace CprocMessage{

/**
定数宣言
*/
const int FINSMSG_SIZE = 156672;  ///< メッセージバッファサイズ

const int toRunMbox = 0;   ///< Run側へのメッセージ送信用メッセージID
const int toFinsMbox = 1;  ///< Cproc側へのメッセージ送信用メッセージID
const int toComSMbox = 2;  ///< Coms側へのメッセージ送信用メッセージID
const int SB_SW_KIND_NUM = 3;	///< システムメモリ種別数（SB,SW,SE）

const int MAX_SBSW_SIZE = 64;  ///< SB/SW用メッセージデータバッファサイズ
const int MAX_SB_CNT = SB_DATA_NUM;      ///< SBデータ領域サイズ（ワード単位）
const int MAX_SW_CNT = SW_DATA_NUM;     ///< SWデータ領域サイズ（ワード単位）
const int MAX_SE_CNT = SE_DATA_NUM;     ///< SE(NT互換・ウインドウ制御エリア)データ領域サイズ（ワード単位）

const int RUN_PROC_ID = 0;     ///< プロセス識別用ID(RUN用)

#define TAGDEVICENO 	255		   //タグのデバイス番号

/// システムメモリの種類
typedef enum {
	TYPE_SYS_SB,
	TYPE_SYS_SW,
	TYPE_SYS_SE
} SYSTEM_MEM_KIND;

/// Run側からのメッセージ種別
typedef enum {  
	MONITOR,        ///<  0: モニタ登録(通常コマンド)
	WRITE,          ///<  1: 書き込み
	READ,           ///<  2: 一括読み出し
	WRITECMEM,      ///<  3: WriteCmem
	MONSTART,       ///<  4: モニタスタート(現在はSB/SW監視をストップさせる)
	MONSTOP,        ///<  5: モニタストップ
	SETCONFIG,      ///<  6: プロセス登録(V6まで)
	DUMMY1,			///<  7:
	SBSWCONFIG,     ///<  8: SBSW登録情報等の共通設定取得(旧データ用)
	DUMMY2,			///<  9:
	USUALMONITOR,   ///< 10: 常時コマンド
	DELETECMD,      ///< 11: 指定コマンド削除
	USERCMD,		///< 12: ユーザ指定コマンド(NTLK_1:Nの優先登録解除,CIP-FINSカプセルに使用)
	USUALCYCLE,     ///< 13: 常時ログ監視サイクル間隔設定
	DUMMY3,			///< 14:
	DUMMY4,			///< 15:
	DELETEPROC,     ///< 16: プロセス削除
	CHECKTAG,		///< 17: タグ照合、タグアドレス変換処理
	COMMTEST,		///< 18: 通信テスト(任意コマンド送信＋レスポンス無加工受信)
	RESERVE         ///< 19: 予備（デバッグなどで使用するかも
} TO_FINS_MSG_KIND;
//DUMMYとしてあるのは、以前URLが設定されていたところを指す。

/// Run/Trend側からのコマンド要求種別
typedef enum {  
	RUN_COMMAND_ID=0,			///< 0:RUN側からのコマンド要求
	TREND_COMMAND_ID,			///< 1:TRENDPROCからのコマンド要求
	RUN_NORETRY_ID=0x8000		///< 0x8000:RUN側からのリトライ無コマンド要求
} TO_FINS_MSG_COMMAD_ID;
	
/**
Run側から通信側へのメッセージ構造体
*/
typedef struct {
	MSG_COMMON head;         ///< MAUIメッセージヘッダ
	TO_FINS_MSG_KIND kind;   ///< コマンド種別
	int   proc_ID;           ///< プロセス識別ID
	unsigned long cmd_ID;    ///< コマンドID
	unsigned long bufSize;   ///< バッファサイズ
}CPROC_MSG;
typedef struct _messagebuf {
	CPROC_MSG inf;           ///< メッセージ情報
	char buf[FINSMSG_SIZE];  ///< バッファ
} MESSAGE_BUF;


///< 登録モニタ内容構造体定義
///< RUN本体から通信に対するﾎｽﾄ登録要求および書込み要求用のﾃﾞｰﾀ構造として使用する
typedef struct _MON_CONTENS{
	char host[20];					///< ﾎｽﾄｱﾄﾞﾚｽ(「1:DM00000」の形式で格納)
	short len;						///< ﾎｽﾄ長さ（ﾎｽﾄｱﾄﾞﾚｽのﾊﾞｲﾄ数）
	short spare;					///< 予約
}MON_CONTENS;


/**
 ホスト情報構造体定義
V5以前のプロジェクトの場合はRunからCprocに
対してここで定義する情報を渡す。
*/
typedef struct {
	int timeout;  ///タイムアウト時間
	int retry;  ///リトライ回数
	int interval;  ///モニタ通信間隔
	int autoRevert;  ///自動復帰あり/なし(0：なし、1：あり)
	short hostCount;  ///登録ホスト数
	HOST hosts[100];  ///ホスト情報
	int memLnkKind;  ///メモリリンク種別(0： 使用しない、1：SerialA、2：SerialB)
}MSG_HOST_INFO;

/**
システムメモリ通信用構造体定義
通信処理でのシステムメモリ処理でモニタおよび書込み通知を行うために
必用なデバイス割付情報のデータ構造として使用する
*/
typedef struct _SB_SW_Data {
	short sb_sw;              ///< SB/SWスイッチ(0:SB 1:SW)
	short sSNA;               ///< PLCネットワークアドレス
	short sSA1;               ///< PLCノード番号 
	short sSA2;               ///< PLC号機番号 
	unsigned short uDevType;  ///< デバイスタイプ(FINSアドレス種別)

// 2006.01.17	[NSV660]マルチベンダ(Siemens)対応
	unsigned short nBlockNo;  ///< ブロック番号(0, 1-4095(Siemens_S7以外は0))

	unsigned short uLen;      ///< モニタデバイス点数(0-36)
	unsigned long uAddress;   ///< モニタ先頭アドレス(0-32767)
	int monitorCycle;         ///< モニタサイクル回数
	int pulseInterval;        ///< 運転信号サイクル
	char chStr[17];           ///< デバイス名

// 2006.09.14	[NSV660]NT互換標準化
	short nNTCompatible;	  ///< NT互換(0:なし 1:NT30/620ｼﾘｰｽﾞ(NT30/620モード含む) 2:NT31/631ｼﾘｰｽﾞ)
	short nWindowCtlArea;	  ///< ウインドウ制御エリアの設定（0:なし 1:あり）

// 2008.02.23	[NSV800]CJ2EIP対応
	unsigned long	uListNo;   ///< 配列の先頭の要素番号(0-4294967295)
	short			nHostID;	///< ホストID
	short			nTagFlag;	///< 0：タグ無し、1：タグ有り。
} SB_SW_Data;

/**
共通データ通信用構造体
*/
typedef struct _Com_Config{
	short sbExgFlag[SB_DATA_NUM];
	short swExgFlag[SW_DATA_NUM];
	int bcdbinFlag;              ///< $SW0のBCD/バイナリ判別フラグ(0: BCD / 1: bin)
}Com_Config;

/**
SB/SW書き込み情報取得用構造体
*/
typedef struct  _SB_SW_WData{
	short sbswflg;  ///< SB/SWスイッチ 0:SB 1:SW
	unsigned short UpBitInf[MAX_SBSW_SIZE];  ///< 更新ビットフラグ情報
	unsigned short chgData[MAX_SBSW_SIZE];   ///< 全データ
}SB_SW_WData;

/// SBSWおよび通信用構造体(CPROCに渡す)
typedef struct  _CONFIG_INFO{
	SB_SW_Data    sbswData[SB_SW_KIND_NUM];
	Com_Config    comData;
}CONFIG_INFO;

}
#endif /* MESCOMMON_H */
