/// DevDataTrance.h
///
/// NSV820　ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応ﾍｯﾀﾞﾌｧｲﾙ
///

#ifndef _DEV_DATA_TRANCE_H_
#define _DEV_DATA_TRANCE_H_ 1

#define	DEVDATATRANCE_NOSTRING			1	/*ｸﾞﾙｰﾌﾟ名称、ｱｲﾃﾑｺﾒﾝﾄ読込なし*/
#define	DEVDATATRANCE_NO_SIZECHECK		1	/*転送元先のﾃﾞﾊﾞｲｽｻｲｽﾞﾁｪｯｸなし*/
#define	DEVDATATRANCE_MEMCOPY			1	/*転送ﾃﾞｰﾀ型、要素数にに従ってmemcpyする*/

/****************************************************************************/
/*	define																	*/
/****************************************************************************/
#ifdef _LINUX
#define	MAKE_DEVDATA_MNG_PATH_FNAME		TEXT("DevDataTable.cfg")			/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送管理ﾌｧｲﾙ*/
#define	MAKE_DEVDATA_ITEM_FNAME_FORMAT	TEXT("DevDataGroup%03x.cfg")		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱﾃﾑ設定ﾌｧｲﾙ*/
#else	/*#ifdef _LINUX*/
#define	MAKE_DEVDATA_MNG_PATH_FNAME		TEXT("%s\\DevDataTable.cfg")		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送管理ﾌｧｲﾙ*/
#define	MAKE_DEVDATA_ITEM_FNAME_FORMAT	TEXT("%s\\DevDataGroup%03x.cfg")	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱﾃﾑ設定ﾌｧｲﾙ*/
#endif	/*#ifdef _LINUX*/

#define	DEVDATA_INIT_INDEX					0xFFFF		/*転送中ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ初期値*/

#define	DEVDATA_DEF_TRANCEMAX				32			/*最大転送要素数のﾃﾞﾌｫﾙﾄ*/
#define	DEVDATA_DEF_TRANCECYCLE				1			/*転送ｻｲｸﾙのﾃﾞﾌｫﾙﾄ*/

#define	SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE	2			/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定構造体ｻｲｽﾞ領域のｻｲｽﾞ*/
#define	SZ_PANEL_DEVDATA_WCHAR_BUFF_SIZE	2			/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定文字列ﾊﾞｯﾌｧ変数のｻｲｽﾞ*/
#define	SZ_PANEL_DEVDATA_GROUP_HEAD			6			/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ﾃｰﾌﾞﾙﾍｯﾀﾞｻｲｽﾞ*/
#define	SZ_PANEL_DEVDATA_GROUP_INFO_NOSTR	48			/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ﾃｰﾌﾞﾙｻｲｽﾞ（文字列分除く）*/
#define	SZ_PANEL_DEVDATA_GROUP_INFO_RUN		50			/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ﾃｰﾌﾞﾙｻｲｽﾞ*/
#define	SZ_PANEL_DEVDATA_ITEM_HEAD			4			/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ﾃｰﾌﾞﾙﾍｯﾀﾞｻｲｽﾞ*/
#define	SZ_PANEL_DEVDATA_ITEM_INFO_NOSTR	34			/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ﾃｰﾌﾞﾙｻｲｽﾞ（文字列分除く）*/
#define	SZ_PANEL_DEVDATA_ITEM_INFO_RUN		36			/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ﾃｰﾌﾞﾙｻｲｽﾞ*/

#define	DEVDATA_ERROR_DEVSIZE				-100		/*通信ｴﾗｰ*/
#define	DEVDATA_ERROR_COMM					-101		/*ﾃﾞﾊﾞｲｽｻｲｽﾞｴﾗｰ*/
#define	DEVDATA_ERROR_GETMEMORY				-5			/*ﾒﾓﾘ確保ｴﾗｰ*/

#ifndef _LINUX
/// AddrUnitの型定義
#define UNIT_TYPE_BYTE		1
#define UNIT_TYPE_WORD		2
#define UNIT_TYPE_DWORD		4
#endif	/*#ifndef _LINUX*/


/****************************************************************************/
/*	enum																	*/
/****************************************************************************/
/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送操作ﾛｸﾞ指定ID*/
enum DEVDATA_OPELOG_ITEM_ID {
	DEVDATA_ITEM_ERROR = 0,	/*転送エラー*/
	DEVDATA_ITEM_MAX
};
/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送操作ﾛｸﾞ用ｴﾗｰ種別*/
enum DEVDATA_OPELOG_ERROR_ID {
	DEVDATA_OPELOG_COMM = 0,	/*通信エラー*/
	DEVDATA_OPELOG_DEVSIZE,		/*指定デバイスのサイズエラー*/
	DEVDATA_OPELOG_MAX
};
/*ﾓﾆﾀ実行種別*/
enum DEVDATA_MONITOR_TYPE {
	DEVDATA_MONITOR_REGIST = 0,	/*ﾓﾆﾀ登録*/
	DEVDATA_MONITOR_INIT,		/*ﾓﾆﾀ情報初期化*/
	DEVDATA_MONITOR_MAX
};
/*ﾌﾗｸﾞ状態*/
enum DEVDATA_FLG_STATUS {
	DEVDATA_FLG_OFF = 0,	/*OFF*/
	DEVDATA_FLG_ON,			/*ON*/
	DEVDATA_FLG_MAX
};
/*ﾄﾘｶﾞ種別*/
enum DEVDATA_TRIGGER_TYPE {
	DEVDATA_TRIGGER_UP = 0,	/*立上り*/
	DEVDATA_TRIGGER_DOWN,	/*立下り*/
	DEVDATA_TRIGGER_CYCLE,	/*周期*/
	DEVDATA_TRIGGER_MAX
};
/*読出/書込状況*/
enum DEVDATA_RW_STATUS {
	DEVDATA_RW_INIT = 0,	/*未実施*/
	DEVDATA_RW_READ,		/*読出*/
	DEVDATA_RW_WRITE,		/*書込*/
	DEVDATA_RW_MAX
};
/*転送状況*/
enum DEVDATA_TRANCE_STATUS {
	DEVDATA_TRANCE_END = 0,		/*転送完了*/
	DEVDATA_TRANCE_EXEC,		/*転送中*/
	DEVDATA_TRANCE_MAX
};
/*信号書込種別*/
enum DEVDATA_WRITE_SIGNAL_TYPE {
	DEVDATA_SIGNAL_RUNNING = 0,	/*運転中信号通知ﾌﾗｸﾞ*/
	DEVDATA_SIGNAL_ERROR,		/*ｴﾗｰ信号通知ﾌﾗｸﾞ*/
	DEVDATA_SIGNAL_MAX
};
/*ﾃﾞｰﾀ型*/
enum DEVDATA_DATA_TYPE {
	DEVDATA_DATA_TYPE_BIT = 0,	/*BIT*/
	DEVDATA_DATA_TYPE_BYTE,		/*BYTE*/
	DEVDATA_DATA_TYPE_EMPTY,	/*空き*/
	DEVDATA_DATA_TYPE_WORD,		/*WORD*/
	DEVDATA_DATA_TYPE_DWORD,	/*DWORD*/
	DEVDATA_DATA_TYPE_MAX
};
/*ﾃﾞｰﾀｻｲｽﾞ*/
enum DEVDATA_DATA_SIZE {
	DEVDATA_DATA_SIZE_BIT = 0,	/*BIT:0*/
	DEVDATA_DATA_SIZE_BYTE,		/*BYTE:1*/
	DEVDATA_DATA_SIZE_WORD,		/*WORD:2*/
	DEVDATA_DATA_SIZE_EMPTY,	/*空き*/
	DEVDATA_DATA_SIZE_DWORD,	/*DWORD:4*/
	DEVDATA_DATA_SIZE_MAX
};
/****************************************************************************/
/*	構造体定義																*/
/****************************************************************************/
#pragma pack(2)

/*------------------------------------------*/
/*デバイスデータ転送設定テーブルヘッダ情報	*/
/*------------------------------------------*/
typedef struct _PANEL_DEV_GROUP_HEAD {
	WORD			wProjectVersion;	/*ファイルバージョン=0x0900*/
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nOpelog:1;			/*操作ログ有無*/
	unsigned short	nReserve:15;
#else	/* SH系 (上位から)*/
	unsigned short	nReserve:15;
	unsigned short	nOpelog:1;			/*操作ログ有無*/
#endif	/*#ifndef CPU_BIGEND*/
	WORD			wGroupNum;			/*デバイスデータ転送グループの個数(1～255)*/
} PANEL_DEV_GROUP_HEAD, *PPANEL_DEV_GROUP_HEAD;

/*RUN*/
typedef struct _PANEL_DEV_GROUP_HEAD_RUN {
	WORD			wProjectVersion;	/*ファイルバージョン=0x0900*/
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nOpelog:1;			/*操作ログ有無*/
	unsigned short	nReserve:15;
#else	/* SH系 (上位から)*/
	unsigned short	nReserve:15;
	unsigned short	nOpelog:1;			/*操作ログ有無*/
#endif	/*#ifndef CPU_BIGEND*/
	WORD			wGroupNum;			/*デバイスデータ転送グループの個数(1～255)*/
} PANEL_DEV_GROUP_HEAD_RUN, *PPANEL_DEV_GROUP_HEAD_RUN;

/*エンディアン変換用*/
typedef struct _PANEL_DEV_GROUP_HEAD_END {
	WORD			wProjectVersion;	/*ファイルバージョン=0x0900*/
	unsigned short	nBitField;
	WORD			wGroupNum;			/*デバイスデータ転送グループの個数(1～255)*/
} PANEL_DEV_GROUP_HEAD_END, *PPANEL_DEV_GROUP_HEAD_END;

/*------------------------------------------*/
/*デバイスデータ転送設定グループ情報		*/
/*------------------------------------------*/
typedef struct _PANEL_DEV_GROUP_INFO {
	WORD			wStructSize;		/*本構造体のサイズ（可変長部分の実サイズを含む）*/
	WORD			wGroupID;			/*デバイスデータ転送設定グループのID*/
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nTrigger:8;				/*トリガ種別 0:立上り、1:立下り、2:周期*/
	unsigned short	nRunningSingnal:1;		/*運転中信号通知フラグ*/
	unsigned short	nErrorSingnal:1;		/*エラー信号通知フラグ*/
	unsigned short	nTranceComplete:1;		/*転送完了フラグ*/
	unsigned short	nReserve:5;				/*予約*/
#else	/* SH系 (上位から)*/
	unsigned short	nReserve:5;				/*予約*/
	unsigned short	nTranceComplete:1;		/*転送完了フラグ*/
	unsigned short	nErrorSingnal:1;		/*エラー信号通知フラグ*/
	unsigned short	nRunningSingnal:1;		/*運転中信号通知フラグ*/
	unsigned short	nTrigger:8;				/*トリガ種別 0:立上り、1:立下り、2:周期*/
#endif	/*#ifndef CPU_BIGEND*/
	DWORD			dwCycleTime;		/*周期間隔 （1～36000秒）*/
	ADDRESS_NUM		addrTrigger;		/*トリガアドレス*/
	ADDRESS_NUM		addrRunningSingnal;	/*運転中信号通知アドレス*/
	ADDRESS_NUM		addrErrorSingnal;	/*エラー信号通知アドレス*/
	WORD			wGroupNameNum;		/*名称文字数*/
	WCHAR			*pszGroupName;		/*名称 (可変長）*/
} PANEL_DEV_GROUP_INFO, *PPANEL_DEV_GROUP_INFO;

/*RUN用*/
typedef struct _PANEL_DEV_GROUP_INFO_RUN {
	WORD			wGroupID;				/*デバイスデータ転送設定グループのID*/
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nTrigger:8;				/*トリガ種別 0:立上り、1:立下り、2:周期*/
	unsigned short	nRunningSingnal:1;		/*運転中信号通知フラグ*/
	unsigned short	nErrorSingnal:1;		/*エラー信号通知フラグ*/
	unsigned short	nTranceComplete:1;		/*転送完了フラグ*/
	unsigned short	nFirst:1;				/*ﾛｰﾄﾞﾌﾗｸﾞ（ﾃﾞｰﾀﾛｰﾄﾞ時にON）*/
	unsigned short	nReserve:4;				/*予約*/
#else	/* SH系 (上位から)*/
	unsigned short	nReserve:4;				/*予約*/
	unsigned short	nFirst:1;				/*ﾛｰﾄﾞﾌﾗｸﾞ（ﾃﾞｰﾀﾛｰﾄﾞ時にON）*/
	unsigned short	nTranceComplete:1;		/*転送完了フラグ*/
	unsigned short	nErrorSingnal:1;		/*エラー信号通知フラグ*/
	unsigned short	nRunningSingnal:1;		/*運転中信号通知フラグ*/
	unsigned short	nTrigger:8;				/*トリガ種別 0:立上り、1:立下り、2:周期*/
#endif	/*#ifndef CPU_BIGEND*/
	DWORD			dwCycleTime;			/*周期間隔 （1～36000秒）*/
	ADDRESS_NUM		addrTrigger;			/*トリガアドレス*/
	ADDRESS_NUM		addrRunningSingnal;		/*運転中信号通知アドレス*/
	ADDRESS_NUM		addrErrorSingnal;		/*エラー信号通知アドレス*/
	WORD			wGroupNameNum;			/*名称文字数*/
#ifndef	DEVDATATRANCE_NOSTRING
	WCHAR			*pszGroupName;			/*名称 (可変長、NULL文字は含まない,2×wGroupNameNum)*/
#endif	/*#ifndef	DEVDATATRANCE_NOSTRING*/
	NUM_NUM_RUN		numrTrigger;			/*トリガアドレスのモニタ値格納用バッファ*/
#ifdef FILETIME_VERSTION
	FILETIME		timeExec;				/*トリガ種別が周期だった場合の、前回実行日時*/
#else	/*#ifdef FILETIME_VERSTION*/
	TIMESTAMP		timeExec;				/*トリガ種別が周期だった場合の、前回実行日時*/
#endif	/*#ifdef FILETIME_VERSTION*/
} PANEL_DEV_GROUP_INFO_RUN, *PPANEL_DEV_GROUP_INFO_RUN;

/*ｴﾝﾃﾞｨｱﾝ変換用*/
typedef struct _PANEL_DEV_GROUP_INFO_RUN_END {
	WORD			wGroupID;				/*デバイスデータ転送設定グループのID*/
	unsigned short	nBitField;
	DWORD			dwCycleTime;			/*周期間隔 （1～36000秒）*/
	ADDRESS_NUM		addrTrigger;			/*トリガアドレス*/
	ADDRESS_NUM		addrRunningSingnal;		/*運転中信号通知アドレス*/
	ADDRESS_NUM		addrErrorSingnal;		/*エラー信号通知アドレス*/
	WORD			wGroupNameNum;			/*名称文字数*/
#ifndef	DEVDATATRANCE_NOSTRING
	WCHAR			*pszGroupName;			/*名称 (可変長、NULL文字は含まない,2×wGroupNameNum)*/
#endif	/*#ifndef	DEVDATATRANCE_NOSTRING*/
} PANEL_DEV_GROUP_INFO_RUN_END, *PPANEL_DEV_GROUP_INFO_RUN_END;


/*------------------------------------------*/
/*デバイスデータ転送設定アイテム情報ヘッダ	*/
/*------------------------------------------*/
typedef struct _PANEL_DEV_ITEM_HEAD {
	WORD			wProjectVersion;		/*ファイルバージョン=0x0900*/
	WORD			wItemNum;				/*デバイスデータ転送設定アイテムの個数(1から255)*/
} PANEL_DEV_ITEM_HEAD, *PPANEL_DEV_ITEM_HEAD;

/*RUＮ用*/
typedef struct _PANEL_DEV_ITEM_HEAD_RUN {
	WORD			wProjectVersion;		/*ファイルバージョン=0x0900*/
	WORD			wItemNum;				/*デバイスデータ転送設定アイテムの個数(1から255)*/
} PANEL_DEV_ITEM_HEAD_RUN, *PPANEL_DEV_ITEM_HEAD_RUN;

/*ｴﾝﾃﾞｨｱﾝ変換用*/
typedef struct _PANEL_DEV_ITEM_HEAD_END {
	WORD			wProjectVersion;		/*ファイルバージョン=0x0900*/
	WORD			wItemNum;				/*デバイスデータ転送設定アイテムの個数(1から255)*/
} PANEL_DEV_ITEM_HEAD_END, *PPANEL_DEV_ITEM_HEAD_END;

/*------------------------------------------*/
/*デバイスデータ転送設定アイテム情報		*/
/*------------------------------------------*/
typedef struct _PANEL_DEV_ITEM_INFO {
	WORD			wStructSize;	/*本構造体のサイズ（可変長部分の実サイズを含む）*/
	WORD			wID;			/*ブロック数（1～1024）*/
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nDataType:8;	/*データ型（0：BIT／1：BYTE／3：WORD／4：DWORD）*/
	unsigned short	wEndian:1;		/*エンディアン変換の有無(0:無、1:有)*/
	unsigned short	wReserve:7;		/*予約*/
#else	/* SH系 (上位から)*/
	unsigned short	wReserve:7;		/*予約*/
	unsigned short	wEndian:1;		/*エンディアン変換の有無(0:無、1:有)*/
	unsigned short	nDataType:8;	/*データ型（0：BIT／1：BYTE／3：WORD／4：DWORD）*/
#endif	/*#ifndef CPU_BIGEND*/
	WORD			wElementNum;	/*要素数*/
	ADDRESS_NUM		addrTransSrc;	/*転送元アドレス*/
	ADDRESS_NUM		addrTransDst;	/*転送先アドレス*/
	WORD			wCommentNum;	/*コメント設定文字数(0～32)*/
	WCHAR			*pszComment;	/*コメント(可変長、NULL文字は含まない。最大32文字、 wCommentNumが0のときは存在しない）*/
} PANEL_DEV_ITEM_INFO, *PPANEL_DEV_ITEM_INFO;

/*RUＮ用*/
typedef struct _PANEL_DEV_ITEM_INFO_RUN {
	WORD			wID;			/*ブロック数（1～1024）*/
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nDataType:8;	/*データ型（0：BIT／1：BYTE／3：WORD／4：DWORD）*/
	unsigned short	wEndian:1;		/*エンディアン変換の有無(0:無、1:有)*/
	unsigned short	wReserve:7;		/*予約*/
#else	/* SH系 (上位から)*/
	unsigned short	wReserve:7;		/*予約*/
	unsigned short	wEndian:1;		/*エンディアン変換の有無(0:無、1:有)*/
	unsigned short	nDataType:8;	/*データ型（0：BIT／1：BYTE／3：WORD／4：DWORD）*/
#endif	/*#ifndef CPU_BIGEND*/
	WORD			wElementNum;	/*要素数*/
	ADDRESS_NUM		addrTransSrc;	/*転送元アドレス*/
	ADDRESS_NUM		addrTransDst;	/*転送先アドレス*/
	WORD			wCommentNum;	/*コメント設定文字数(0～32)*/
#ifndef	DEVDATATRANCE_NOSTRING
	WCHAR			*pszComment;	/*コメント(可変長、NULL文字は含まない。最大32文字、 wCommentNumが0のときは存在しない）*/
#endif	/*#ifndef	DEVDATATRANCE_NOSTRING*/
} PANEL_DEV_ITEM_INFO_RUN, *PPANEL_DEV_ITEM_INFO_RUN;

/*ｴﾝﾃﾞｨｱﾝ変換用*/
typedef struct _PANEL_DEV_ITEM_INFO_RUN_END {
	WORD			wID;			/*ブロック数（1～1024）*/
	unsigned short	nBitField;
	WORD			wElementNum;	/*要素数*/
	ADDRESS_NUM		addrTransSrc;	/*転送元アドレス*/
	ADDRESS_NUM		addrTransDst;	/*転送先アドレス*/
	WORD			wCommentNum;	/*コメント設定文字数(0～32)*/
#ifndef	DEVDATATRANCE_NOSTRING
	TCHAR			*pszComment;	/*コメント(可変長、NULL文字は含まない。最大32文字、 wCommentNumが0のときは存在しない）*/
#endif	/*#ifndef	DEVDATATRANCE_NOSTRING*/
} PANEL_DEV_ITEM_INFO_RUN_END, *PPANEL_DEV_ITEM_INFO_RUN_END;

/*------------------------------------------*/
/*RUN_GLOBAL保持用ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定情報	*/
/*------------------------------------------*/
/*デバイスデータ転送設定アイテム情報*/
typedef struct _PANEL_DEV_ITEM_DATA_RUN {
	PANEL_DEV_ITEM_HEAD_RUN		pnlDevItemHead;		/*デバイスデータ転送設定アイテム情報ヘッダ*/
	PANEL_DEV_ITEM_INFO_RUN**	pppnlDevItemInfo;	/*デバイスデータ転送設定アイテム情報*/
} PANEL_DEV_ITEM_DATA_RUN, *PPANEL_DEV_ITEM_DATA_RUN;

/*デバイスデータ転送設定情報*/
typedef struct _DEVICE_DATA_TRANCE_INFO {
	PANEL_DEV_GROUP_HEAD_RUN	pnlDevGroupHead;	/*デバイスデータ転送設定テーブルヘッダ情報*/
	PANEL_DEV_GROUP_INFO_RUN**	pppnlDevGroupInfo;	/*デバイスデータ転送設定グループ情報（可変）*/
													/*デバイスデータ転送設定テーブルヘッダ情報のグループ数分保持する。*/
													/*ただし、トリガ種別をキーにソートしたものを保持する。*/
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short				nTranceExec:1;		/*データ転送実行中フラグ 0:実行なし、1:実行中あり*/
	unsigned short				nReserve:15;		/*予約*/
#else	/* SH系 (上位から)*/
	unsigned short				nReserve:15;		/*予約*/
	unsigned short				nTranceExec:1;		/*データ転送実行中フラグ 0:実行なし、1:実行中あり*/
#endif	/*#ifndef CPU_BIGEND*/
	WORD						wExecGroupIndex;	/*実行中グループインデックス*/
													/*ソートされたグループ情報のインデックスを保持する*/
	WORD						wExecItemIndex;		/*実行中アイテムインデックス*/
													/*実行中アイテムのインデックスを保持する*/
	WORD						wReadWrite;			/*読出/書込状況 0：未実施、1：読出、2：書込*/
	long						lAllExecuted;		/*読出/書込実行済みﾊﾞｲﾄ数(ｸﾞﾙｰﾌﾟ全体)*/
	WORD						wExecutedNum;		/*読出/書込実行済み要素数*/
	WORD						wCycleNum;			/*読出/書込実行サイクル*/
	void*						pTranceData;		/*転送するデータのバッファ*/
	PANEL_DEV_ITEM_DATA_RUN**	pppnlDevItemData;	/*各デバイスデータ転送グループのアイテム情報をグループ数分保持する*/
} DEVICE_DATA_TRANCE_INFO, *PDEVICE_DATA_TRANCE_INFO;

#pragma pack()

/****************************************************************************/
/*	関数定義																*/
/****************************************************************************/
class _PANEL_RUN_GLOBAL;
typedef class _PANEL_RUN_GLOBAL PANEL_RUN_GLOBAL, *PPANEL_RUN_GLOBAL;


class _PANEL_RUN_WINDOW;
typedef class _PANEL_RUN_WINDOW PANEL_RUN_WINDOW, *PPANEL_RUN_WINDOW;

class _PANEL_USER_DLL;
typedef class _PANEL_USER_DLL PANEL_USER_DLL, *PPANEL_USER_DLL;

#ifdef	_LINUX
short	DevDataTranceInit(void *pHandle);
short	LoadDevDataTranceFile(PPANEL_RUN_GLOBAL pprgGlobal);
short	DevDataTranceSetAddress(void *pHandle, short nType, short nMode);
short	DevDataTranceQuit(void *pHandle);
void	DevDataTranceCheck(void *pHandle);
#else	/*#ifdef	_LINUX*/
__declspec(dllexport) short	DevDataTranceInit(void *pHandle);
__declspec(dllexport) short	LoadDevDataTranceFile(PPANEL_RUN_GLOBAL pprgGlobal);
__declspec(dllexport) short	DevDataTranceSetAddress(void *pHandle, short nType, short nMode);
__declspec(dllexport) short	DevDataTranceQuit(void *pHandle);
__declspec(dllexport) void	DevDataTranceCheck(void *pHandle);
#endif	/*#ifdef	_LINUX*/

#endif /* _DEV_DATA_TRANCE_H_ */
