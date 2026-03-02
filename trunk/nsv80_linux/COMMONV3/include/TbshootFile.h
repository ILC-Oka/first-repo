/*! @file TbshootFile.h
 @brief tbshootファイルの読出し、書込みを行う。
*/
#ifndef _TBSHOOT_FILE_H_
#define _TBSHOOT_FILE_H_


#ifdef _OS9000
#else/*_OS9000*/
#include <tchar.h>
#endif/*_OS9000*/



/* 表示画面番号 */
#define NEX_TS_USER_ERROR_PAGE        4  /* トラブルシュータ(ユーザ異常) */
#define NEX_TS_USER_LOG_PAGE          6  /* トラブルシュータ(ユーザイベントログ) */
#define NEX_TS_CTRL_ERROR_MODULE_PAGE 8  /* トラブルシュータ(コントローラ異常機能モジュール) */
#define NEX_TS_CTRL_LOG_PAGE          11 /* トラブルシュータ(コントローライベントログ) */
#define NEX_TS_USER_ERROR_NODE_PAGE   0  /* トラブルシュータ(ユーザ異常ノード一覧) */

/* 表示画面番号(NS5) */
#define NEX_TS_USER_ERROR_PAGE_NS5        4  /* トラブルシュータ(ユーザ異常) */
#define NEX_TS_USER_LOG_PAGE_NS5          6  /* トラブルシュータ(ユーザイベントログ) */
#define NEX_TS_CTRL_ERROR_MODULE_PAGE_NS5 8  /* トラブルシュータ(コントローラ異常機能モジュール) */
#define NEX_TS_CTRL_LOG_PAGE_NS5          11 /* トラブルシュータ(コントローライベントログ) */
#define NEX_TS_USER_ERROR_NODE_PAGE_NS5   0  /* トラブルシュータ(ユーザ異常ノード一覧) */

#define IPADDRESS_STRNUM 16*100 + 100 /* IPアドレスの文字数+カンマ数 */

#define TBSHOOT_INI_PATH "/r0/etc/TbShoot.ini"	/* TbShoot.iniのフルパス */
#define TS_LIMITOPE_MAX 5	/* 操作制限の数 */

/* 異常監視用設定 */
#define	NEX_TS_CONTROLLER_ERROR_STATUS_VARIABLE_KEY		(0xFFFF0023)	/* コントローラ異常システム変数（タグ）のキー */
#define	NEX_TS_USER_ERROR_STATUS_VARIABLE_KEY			(0xFFFF0024)	/* ユーザ異常システム変数（タグ）のキー */
#define	NEX_TS_SYSTEM_VARIABLE_OFFSET					(0x80)			/* 固定システム変数のキーオフセット */
#define	NEX_TS_CONTROLLER_ERROR_FLAG					(0x00E0)		/* コントローラ異常が発生している時に立つビット */
#define	NEX_TS_USER_ERROR_FLAG							(0x00FF)		/* ユーザ異常が発生している時に立つビット */

#ifdef _LINUX
#if 1 //nawa test
/* トラブルシュータ設定ファイル名 */
//const char TBSHOOT_CFG_FILE[] = {"/r0/etc/tbshoot.cfg"};
const char TBSHOOT_CFG_FILE[] = {"/fr1/tbshoot.cfg"};

#endif //nawa test
/* トラブルシュータiniファイル名 */
const char TBSHOOT_INI_FILE[] = {"/r0/etc/TbShoot.ini"};

/* トラブルシュータiniファイルのセクション */
const char INI_SECTION_COMMON[] = {"Common"};
const char INI_SECTION_USERPANEL[] = {"UserPanel"};
const char INI_SECTION_SYSMENU[] = {"SystemMenu"};

/* トラブルシュータiniファイルのキー */
const char INI_KEY_SYSLANG[] = {"SystemLang"};
const char INI_KEY_APPLANG[] = {"ApplicationLang"};
const char INI_KEY_BINDLANGFLG[] = {"BindLangFlag"};
const char INI_KEY_LIMITOPE[] = {"LimitOperation"};
const char INI_KEY_PANELID[] = {"PanelID"};
const char INI_KEY_RUNID[] = {"RunID"};
const char INI_KEY_IPADDRESS[] = {"IPAddress"};
#else/*_LINUX*/
/* トラブルシュータ設定ファイル名 */
const TCHAR TBSHOOT_CFG_FILE[] = {_T( "tbshoot.cfg" )};
/* トラブルシュータiniファイル名 */
const TCHAR TBSHOOT_INI_FILE[] = {_T( "tbshoot.ini" )};

/* トラブルシュータiniファイルのセクション */
const TCHAR INI_SECTION_COMMON[] = {_T( "Common" )};
const TCHAR INI_SECTION_USERPANEL[] = {_T( "UserPanel" )};
const TCHAR INI_SECTION_SYSMENU[] = {_T( "SystemMenu" )};

/* トラブルシュータiniファイルのキー */
const TCHAR INI_KEY_SYSLANG[] = {_T( "SystemLang" )};
const TCHAR INI_KEY_APPLANG[] = {_T( "ApplicationLang" )};
const TCHAR INI_KEY_BINDLANGFLG[] = {_T( "BindLangFlag" )};
const TCHAR INI_KEY_LIMITOPE[] = {_T( "LimitOperation" )};
const TCHAR INI_KEY_PANELID[] = {_T( "PanelID" )};
const TCHAR INI_KEY_RUNID[] = {_T( "RunID" )};
const TCHAR INI_KEY_IPADDRESS[] = {_T( "IPAddress" )};
#endif/*_LINUX*/

#define INIFILE_READ_NUM 256 /* iniファイルからの最大読出し文字数 */


#pragma pack(2)

/* ホスト情報の構造体 */
typedef struct _TS_HOST_INFO{
	unsigned short observerFlag; /*!< 監視対象異常*/
	unsigned short hostId;       /*!< ホストID*/
}TS_HOST_INFO, *PTS_HOST_INFO;

/* 異常監視設定の構造体 */
typedef struct _OBSERVE_RUN{
	unsigned long numOfHosts; /*!< 登録ホストの個数*/
	PTS_HOST_INFO hostInfo;   /*!< 可変長ホスト情報*/
}TS_OBSERVE_RUN;

/* 操作制限機能テーブルの構造体 */
typedef struct _TS_LIMITOPE_TABLE{
	unsigned short operationFlag;  /*!< 操作制限モード*/
	unsigned short operationLevel; /*!< 操作制限レベル*/
}TS_LIMITOPE_TABLE, *PTS_LIMITOPE_TABLE;

/* 操作制限設定の構造体 */
typedef struct _LIMITOPE_RUN{
	unsigned long numOfOperation;      /*!< 操作制限を行う機能数*/
	PTS_LIMITOPE_TABLE operationTable; /*!< 操作制限機能テーブル*/
}TS_LIMITOPE_RUN;

/* 言語テーブル情報の構造体 */
typedef struct _TS_LANG_TABLE{
	unsigned short userLangId;    /*!< ユーザ言語ID*/
	unsigned char appFaultLangId; /*!< ユーザ異常言語ID*/
	unsigned char sysytemLangId;  /*!< コントローラ異常ID*/
}TS_LANG_TABLE, *PTS_LANG_TABLE;

/* 言語設定の構造体 */
typedef struct _MULTILANG_RUN{
	unsigned long numOfTables;      /*!< 登録言語テーブル数*/
	unsigned short relatedLangFlag; /*!< 連動設定*/
	unsigned short reserved;        /*!< 予約*/
	PTS_LANG_TABLE langTable;       /*!< 言語テーブル情報*/
}TS_MULTILANG_RUN;

/* テーマ情報の構造体 */
typedef struct _TS_THEME_CONFIG{
	unsigned char checkSum;     /*!< テーマファイルチェックサム*/
	unsigned char reserved[3];  /*!< 予約*/
}TS_THEME_CONFIG, *PTS_THEME_CONFIG;

/* テーマ設定の構造体 */
typedef struct _TS_THEME_RUN{
	unsigned long numOfThemes;        /*!< 登録テーマ数（0：無し or 1：有り）*/
	PTS_THEME_CONFIG themeAttribute;  /*!< テーマ情報*/
}TS_THEME_RUN;

/* ユーザ異常と画面番号の紐付けテーブルの構造体 */
typedef struct _TS_PANELRELATE_TABLE{
	unsigned long appFaultId; /*!< ユーザ異常のイベントコード*/
	unsigned long panelId;    /*!< イベントコードに対応する画面番号*/
}TS_PANELRELATE_TABLE, *PTS_PANELRELATE_TABLE;

/* 画面割付設定の構造体 */
typedef struct _PANELRELATE_RUN{
	unsigned long numOfTables;           /*!< 登録イベント-画面関連付けテーブル数*/
	PTS_PANELRELATE_TABLE rerationTable; /*!< ユーザ異常と画面番号の紐付けテーブル*/
}TS_PANELRELATE_RUN;

/* トラブルシュータ設定ヘッダ情報の構造体 */
typedef struct _TS_HEADER_INFO{
	unsigned short tbshootVer;        /*!< tbshoot.cfgのバージョン*/
	unsigned short reserved;          /*!< 予約*/
	unsigned long tbshootConfigSize;  /*!< 設定ファイルの全体のサイズ*/
	unsigned long observeFaultSize;   /*!< 異常監視設定データのサイズ*/
	unsigned long limitOperationSize; /*!< 操作制限設定データのサイズ*/
	unsigned long multiLanguageSize;  /*!< 言語設定データのサイズ*/
	unsigned long themeConfigSize;	  /*!< テーマ設定データのサイズ*/
	unsigned long panelRelationSize;  /*!< 画面割付設定データのサイズ*/
}TS_HEADER_INFO;

/* トラブルシュータ設定の構造体 */
typedef struct _TBSHOOT_CONFIG{
	TS_HEADER_INFO tbshootHeader;     /*!< tbshoot.cfgのヘッダ情報*/
	TS_OBSERVE_RUN observeFault;      /*!< 異常監視設定データの実体*/
	TS_LIMITOPE_RUN limitOperation;   /*!< 操作制限設定データの実体*/
	TS_MULTILANG_RUN multiLanguage;   /*!< 言語設定データの実体*/
	TS_THEME_RUN themeConfig;         /*!< テーマ設定データの実体*/
	TS_PANELRELATE_RUN panelRelation; /*!< 画面割付設定データの実体*/
}TBSHOOT_CONFIG;


/* 起動共通データの構造体 */
typedef struct _TS_COMMON_START{
	unsigned short systemLang;   /*!< システム言語*/
	unsigned short userLang;     /*!< ユーザ言語*/
	unsigned short bindLangFlag; /*!< 言語連動フラグ*/
	unsigned short reserved;     /*!< 予約*/
	unsigned long limitOpe;      /*!< 機能制限*/
	                             /*0bit目:異常解除*/
	                             /*1bit目:ログクリア*/
	                             /*2bit目:ログ画面切り替え)*/
	                             /*3bit目:画面キャプチャ)*/
	                             /*4bit目:CSV保存制限)*/
	unsigned short sw0Value;     /*!< 起動前のSW0の値*/
	unsigned short sw10Value;    /*!< 起動前のSW10の値(銘板番号)*/
	unsigned short PassLevel;    /*!< 起動前のパスワードレベル*/
}TS_COMMON_START;

/* ユーザ画面からの起動データの構造体 */
typedef struct _TS_USERPANEL_START{
	unsigned short panelId;            /*!< 初期起動画面*/
#ifdef _LINUX
	char ipAddress[IPADDRESS_STRNUM];  /*!< IPアドレス*/
#else/*_LINUX*/
	TCHAR ipAddress[IPADDRESS_STRNUM]; /*!< IPアドレス*/
#endif/*_LINUX*/
}TS_USERPANEL_START;

/* システムメニューからの起動データの構造体 */
typedef struct _TS_SYSTEMMENU_START{
	unsigned short panelId;            /*!< 初期起動画面*/
#ifdef _LINUX
	char ipAddress[IPADDRESS_STRNUM];  /*!< IPアドレス*/
#else/*_LINUX*/
	TCHAR ipAddress[IPADDRESS_STRNUM]; /*!< IPアドレス*/
#endif/*_LINUX*/
}TS_SYSTEMMENU_START;

/* トラブルシュータiniの構造体 */
typedef struct _TBSHOOT_INI{
	TS_COMMON_START tbshootCommon;  /*!< 起動共通データ*/
	TS_USERPANEL_START userPanel;   /*!< ユーザ画面からの起動データ*/
	TS_SYSTEMMENU_START systemMenu; /*!< システムメニューからの起動データ*/
}TBSHOOT_INI;


extern int loadTbshootCfg( TBSHOOT_CONFIG *tsConfigData, int buffSize );
extern int loadTbshootIni( TBSHOOT_INI *tsIniData, int buffSize );
extern void deleteTbshootIniPageId( void );
extern void UnloadTbshootCfg( TBSHOOT_CONFIG *tsConfigData );

#pragma pack()

#endif/*_TBSHOOT_FILE_H_*/
