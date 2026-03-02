/// ScreenSaver.h
///
/// スクリーンセーバ情報
///

#ifndef _SCREENSAVER_
#define _SCREENSAVER_ 1

///***** 定義 *****///
#define SCREENSVAER_BUFFER_SIZE		32

/// スクリーンセーバＩＮＩキー
enum SCREENSAVER_KEY_ID{
	SCREENSAVER_INDIRECT_KEY = 0,
	SCREENSAVER_FINSADDR_KEY,
	SCREENSAVER_PTBIN_KEY,
	SCREENSAVER_ADDRDUMP_KEY,

	SCREENSAVER_KEY_NUM,			/* 最後に置くこと */
};

/// スクリーンセーバ状態フラグ定義(0：監視無し、１：監視中、２：ｽｸﾘｰﾝｾｰﾊﾞ中)
enum SCREENSAVER_STATE{
	STATE_SCREENSAVER_NONE = 0,
	STATE_SCREENSAVER_WATCH,
	STATE_IN_SCREENSAVER,

	STATE_SCREENSAVER_NUM,			/* 最後に置くこと */
};

#define SCREENSVAER_MIN_TIME		1
#define SCREENSVAER_MAX_TIME		255

///***** 構造体定義 *****///
#pragma pack(2)

typedef struct _PANEL_SCREENSAVER_INFO{
	bool			bIndirect;		/* スクリーンセーバ間接指定有無	*/
										/*  0:間接指定なし				*/
										/*  1:間接指定あり				*/
	short			nBcdBin;			/* 格納形式						*/
										/*	0:BCD						*/
										/*  1:BIN						*/
	ADDRESS_NUM		AddrScreenSaver;	/* 間接指定アドレス 			*/
	NUM_NUM_RUN		numrScreenSaver;	/* 間接指定モニタ値格納用ワーク	*/
}PANEL_SCREENSAVER_INFO, *PPANEL_SCREENSAVER_INFO;

#pragma pack()

#endif /* _SCREENSAVER_ */
