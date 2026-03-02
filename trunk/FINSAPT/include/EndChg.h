/*	
//	INTAPANEL �G���f�B�A���ϊ��p�\����
*/	

#include "ipss_endian.h"

#ifndef _LINUX
#define	SWAPLONG(a) \
	    (((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24)) 
#define SWAPWORD(a) \
		((a>>8)&0xff)|((a<<8)&0xff00)
#endif
#pragma pack(2)
/*****************************************************************************/
/* ローカルデバイス構造体 */
typedef struct _LOCAL_DEVICE_END{
	short	nBitFld1;
	WORD 	wNetwork;							/*	ネットワーク番号		 */
	WORD 	wStation;							/*	局番					 */
    long 	lAddress;							/*  アドレス				 */
}LOCAL_DEVICE_END, *PLOCAL_DEVICE_END;

/*****************************************************************************/
/* テーブルデータ構造体 */
typedef struct _PANEL_TABLE_END {
    WORD wType;                                 /*  動画のタイプ 			 */
	short	nBitFld1;
	short	nBitFld2;
    long lAddressAdd;                           /*  アドレス加算数 			 */
    struct _PANEL_DATA **pppnldataCell;         /*  動画毎のpointer-pointer  */
#ifdef UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   /*  ライブラリボタン名 		 */
#else  /*_UNICODE*/
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   /*  ライブラリボタン名 	 */
#endif /*_UNICODE*/
    DWORD dwUserDataSize;                       /*  ユーザデータサイズ		 */
    void *pvUserData;                           /*  ユーザデータポインタ	 */
} PANEL_TABLE_END, *PPANEL_TABLE_END;

/*****************************************************************************/
/* 部品データ（ﾍｯﾀﾞ）構造体 */
typedef struct _PANEL_DATA_END {
    WORD wType;                                 //  動画のタイプ 
    WORD wID;                                   //  動画のID(画面毎に一意)
    rect rBounds;                               //  動画の位置と大きさ 
    WORD wKey;                                  //  キー番号 
	short	nBitFld1;
    WORD wFlickerIndex;                         //  フリッカ番号 
	short	nBitFld2;
	WORD wTableID;								//	表内部部品時表ID
	short	nBitFld3;
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 

//	VER2	--->
//KIMURA 99/07/07 MBCS対応
#ifdef UNICODE
	WCHAR szPartsName[MAX_PARTSDLL_NAME+1];	//DLLの識別名
#else	//_UNICODE
	TCHAR szPartsName[(MAX_PARTSDLL_NAME+1)*2];	//DLLの識別名
#endif	//_UNICODE
	ULONG ulSizeOfData;//pdataのサイズ ファイル上はこの構造体の後に続きます

	short nVersion;                             //部品バージョン
	char cReserve[10];                          // 予約(0)
//	VER2	<---
}PANEL_DATA_END, *PPANEL_DATA_END;

/*****************************************************************************/
/* プロジェクトマクロ、ページマクロ */
typedef struct _PROJECT_MACRO_END {
	short nBitFld1;
	ULONG ulCyclicTime;			// 定周期実行マクロ実行間隔(ms)
	short nHour;				// 指定時刻毎の実行マクロの時間(0-23)
	short nMinute;				// 指定時刻毎の実行マクロの分(0-59)
	ULONG ulInterval;			// 指定時刻毎の実行マクロ実行間隔(min)
	unsigned short	nValueMacro;	// [NSV6.1]値変化時マクロ1-5の設定有無(RUN未使用)
	unsigned short	nValueComp;		// [NSV6.1]値比較マクロ1-5の設定有無(RUN未使用)
	unsigned short	nTriggerMacro;	// [NSV6.1]トリガマクロ設定有無
	unsigned short	nValueChange;	// [NSV6.1]値変化時マクロ1-5の有無
	unsigned short	nValueSame;		// [NSV6.1]値 = 設定致マクロ1-5の有無
	unsigned short	nValueUp;		// [NSV6.1]値 > 設定致マクロ1-5の有無
	unsigned short	nValueDown;		// [NSV6.1]値 < 設定致マクロ1-5の有無
	short dummy[3];				// 予約(0固定) [NSV6.1]10->3
	PANEL_MACRO data[8][2];		// マクロ  0-5を使用 [][0]:Text [][1]:Object
}PROJECT_MACRO_END,*PPROJECT_MACRO_END;

typedef struct _PAGE_MACRO_END {
	short nBitFld1;
	ULONG ulCyclicTime;			// 定周期実行マクロ実行間隔(ms)
	short dummy[3];				// 予約(0固定)
	PANEL_MACRO data[4][2];		// マクロ  0-2を使用 [][0]:Text [][1]:Object
}PAGE_MACRO_END,*PPAGE_MACRO_END;

/*****************************************************************************/
/* 文字列構造体１ */
typedef struct _PANEL_CAPTION1_END {
    WORD nStrlen;                               //  銘板文字列長 
    TCHAR *pszCaption;                          //  銘板文字列へのポインタ 
	short	nBitFld1;
	short	nBitFld2;
    PANEL_FONT font;                            //  フォント情報 
} PANEL_CAPTION1_END, *PPANEL_CAPTION1_END;

/*****************************************************************************/
/* 文字列構造体２ */
typedef struct _PANEL_CAPTION2_END {
	short	nBitFld1;
	short	nBitFld2;
    PANEL_FONT font;                            //  フォント情報 
} PANEL_CAPTION2_END, *PPANEL_CAPTION2_END;

/*****************************************************************************/
/* 文字列構造体３ */
typedef struct _PANEL_CAPTION3_END {
    short nFormatType;                          //  銘板の種類(番号) 
	short	nBitFld1;
	short	nBitFld2;
    PANEL_FONT font;                            //  フォント情報 
} PANEL_CAPTION3_END, *PPANEL_CAPTION3_END;

/*****************************************************************************/
/* 文字列構造体４ */
typedef struct _PANEL_CAPTION4_END {
    ADDRESS_NUM_FILE addressList;               //  リストデータ(SMEM/FILE)
	short	nBitFld1;
	short	nBitFld2;
    PANEL_FONT font;                            //  フォント情報 
} PANEL_CAPTION4_END, *PPANEL_CAPTION4_END;

/*****************************************************************************/
/* 文字列構造体５ */
typedef struct _PANEL_CAPTION5_END {
    ADDRESS_NUM addressData;                    //  表示データ用 
	short	nBitFld1;
	short	nBitFld2;
    PANEL_FONT font;                            //  フォント情報 
} PANEL_CAPTION5_END, *PPANEL_CAPTION5_END;

/*****************************************************************************/
/* 画面ヘッダ拡張構造体 */
typedef struct _PAGE_FILE_HEAD_OPTION_END {
	WORD	wStructSize;							// 本構造体のサイズ
	PANEL_BLINK_COLOR	pnlBlinkColor[BLINK_NUM];	// フリッカ色情報

	short	nBitFld1;
	WORD	wContentsNum;							// 最大コンテンツ数
	WORD	wAlarmContents;							// アラーム解除時／未選択時に使用するコンテンツ番号
	ADDRESS_NUM	addrContents;						// コンテンツ切換アドレス
	ADDRESS_NUM	addrControl;						// コンテンツ外部制御アドレス

	/// [NSV810]NS15用定義追加。NV810未満、NS15でない場合は格納されない
	ADDRESS_NUM	addrFunctionKeyF1;					// [NSV810]画面/シート設定用ファンクションキーＦ１
	ADDRESS_NUM	addrFunctionKeyF2;					// [NSV810]画面/シート設定用ファンクションキーＦ２
	ADDRESS_NUM	addrFunctionKeyF3;					// [NSV810]画面/シート設定用ファンクションキーＦ３
	WORD wOrderNum;									// [NSV810]Zオーダ順部品ID配列個数（0から1024）
}PAGE_FILE_HEAD_OPTION_END, *PPAGE_FILE_HEAD_OPTION_END;

/*****************************************************************************/
/* 部品IDとZオーダーの構造体 */
typedef struct _PAGE_FILE_PARTS_END {
	unsigned short	nBitField;
	WORD			wPartsID;					// 部品ID
}PAGE_FILE_PARTS_END, *PPAGE_FILE_PARTS_END;


/*****************************************************************************/
/* フリッカ情報構造体 */
typedef struct _PANEL_BLINK_END {
	ADDRESS_NUM	addressCtrlDisp;	    // フリッカ制御
	short	nBitFld1;
	WORD	wType;	                    // フリッカタイプ 0:1ﾄﾞｯﾄ 1:3ﾄﾞｯﾄ 2:5ﾄﾞｯﾄ3:全体 4:全体（枠除く）
}PANEL_BLINK_END, *PPANEL_BLINK_END;
#pragma pack()
