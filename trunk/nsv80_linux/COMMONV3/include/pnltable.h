//
//	PnlTable.h
//
//  2007.02.08 s.okui 新規作成
//

#ifndef __PNLTABLE_H__
#define __PNLTABLE_H__

#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#pragma pack(2)

/*****************************************************************************/
/* 定数定義																	*/
/*****************************************************************************/

/*** プロジェクトの文字列／画像テーブル ***/
#define CONTENTS_TXT_PATH_FNAME TEXT("txttable.cfg")

/*** 画面の文字列／画像テーブル ***/
// %Xには画面番号が入る。
#define CONTENTS_SCREEN_TXT_PATH_FNAME TEXT("CNT%03X.cfg")

/*** IPSSコンテンツ関数 引数パラメータ ***/
#define PANEL_CONTENTS_STRING 0
#define PANEL_CONTENTS_IMAGE  1

#define PANEL_CONTENTS_PROJECT 0
#define PANEL_CONTENTS_SCREEN  1

/// コンテンツの最大登録数
#define PANEL_CONTENTS_MAX_NUM 10000


/*****************************************************************************/
/* 構造体定義																*/
/*****************************************************************************/

/*** テーブルヘッダ情報構造体 ***/
typedef struct _PANEL_CONTENTS_HEAD{
	WORD			wVersion;
	DWORD			dwNum;
} PANEL_CONTENTS_HEAD, *PPANEL_CONTENTS_HEAD;

/*** テーブルヘッダ情報エンディアン変換用構造体 ***/
typedef struct _PANEL_CONTENTS_HEAD_END{
	WORD			wVersion;
	DWORD			dwNum;
} PANEL_CONTENTS_HEAD_END, *PPANEL_CONTENTS_HEAD_END;

/*** コンテンツオフセット情報構造体 ***/
typedef struct _PANEL_CONTENTS_OFFSET{
	WORD			wNo;
	WORD			wLangNo;
	DWORD			dwOffset;
} PANEL_CONTENTS_OFFSET, *PPANEL_CONTENTS_OFFSET;

/*** コンテンツオフセット情報エンディアン変換用構造体 ***/
typedef struct _PANEL_CONTENTS_OFFSET_END{
	WORD			wNo;
	WORD			wLangNo;
	DWORD			dwOffset;
} PANEL_CONTENTS_OFFSET_END, *PPANEL_CONTENTS_OFFSET_END;

/*** コンテンツ情報構造体 ***/
typedef struct _PANEL_CONTENTS_INFO{
	WORD			wType;
	WORD			wStrLen;
} PANEL_CONTENTS_INFO, *PPANEL_CONTENTS_INFO;

/*** コンテンツ情報エンディアン変換用構造体 ***/
typedef struct _PANEL_CONTENTS_INFO_END{
	WORD			wType;
	WORD			wStrLen;
} PANEL_CONTENTS_INFO_END, *PPANEL_CONTENTS_INFO_END;

/*** コンテンツ情報I/F構造体 ***/
typedef struct _PANEL_CONTENTS_IF{
	WORD			wContents;
	WORD			wAlarm;
	WORD			wContentsControl;
	WORD			wContentsNum;
	WORD			wAlarmContents;
	ADDRESS_NUM		addrContents;
	ADDRESS_NUM		addrControl;
} PANEL_CONTENTS_IF, *PPANEL_CONTENTS_IF;

/*** コンテンツ情報読み出し高速化用構造体 ***/
typedef struct _PANEL_CONTENTSID_OFFSETINFO{
	WORD wID;				// コンテンツID
	DWORD dwOffset;			// 表示中銘板におけるコンテンツ情報へのオフセット
	DWORD dwTopOffset;		// コンテンツIDごとの先頭オフセット
	WORD wContentsNum;		// コンテンツIDに対応するコンテンツの登録数(銘板による)
}PANEL_CONTENTSID_OFFSETINFO, *PPANEL_CONTENTSID_OFFSETINFO;
#pragma pack()

#endif //__PNLTABLE_H__
