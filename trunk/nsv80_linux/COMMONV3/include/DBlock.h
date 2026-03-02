//
//	データブロック(プロジェクト保存形式)
//	+-----------------------------------------------+
//	|ﾃﾞｰﾀﾌﾞﾛｯｸ･ﾌｧｲﾙﾍｯﾀﾞ(PANEL_DBLOCK)				|
//	+-----------------------------------------------+
//	|ﾃﾞｰﾀﾌﾞﾛｯｸ設定ﾃﾞｰﾀ(0番目)(PANEL_DBLOCK_ITEM)	|
//	+-----------------------------------------------+
//	|		ﾌｨｰﾙﾄﾞﾃﾞｰﾀ(PANEL_DBLOCK_SET)			|
//	+-----------------------------------------------+
//	|					:							|
//	+-----------------------------------------------+
//	|		ﾌｨｰﾙﾄﾞﾃﾞｰﾀ(PANEL_DBLOCK_SET)			|
//	+-----------------------------------------------+
//	|ﾃﾞｰﾀﾌﾞﾛｯｸ設定ﾃﾞｰﾀ(1番目)(PANEL_DBLOCK_ITEM)	|
//	+-----------------------------------------------+
//	|		ﾌｨｰﾙﾄﾞﾃﾞｰﾀ(PANEL_DBLOCK_SET)			|
//	+-----------------------------------------------+
//	|					:							|
//	+-----------------------------------------------+
//	|		ﾌｨｰﾙﾄﾞﾃﾞｰﾀ(PANEL_DBLOCK_SET)			|
//	+-----------------------------------------------+
//
//	データブロック(編集時テンポラリ形式)
//	"datablk00.$$$" (0番目)
//	+-----------------------------------------------+
//	|ﾃﾞｰﾀﾌﾞﾛｯｸ設定ﾃﾞｰﾀ(PANEL_DBLOCK_ITEM)			|
//	+-----------------------------------------------+
//	|		ﾌｨｰﾙﾄﾞﾃﾞｰﾀ(PANEL_DBLOCK_SET)			|
//	+-----------------------------------------------+
//	|					:							|
//	+-----------------------------------------------+
//	|		ﾌｨｰﾙﾄﾞﾃﾞｰﾀ(PANEL_DBLOCK_SET)			|
//	+-----------------------------------------------+
//	"datablk01.$$$" (1番目)
//	+-----------------------------------------------+
//	|ﾃﾞｰﾀﾌﾞﾛｯｸ設定ﾃﾞｰﾀ(PANEL_DBLOCK_ITEM)			|
//	+-----------------------------------------------+
//	|		ﾌｨｰﾙﾄﾞﾃﾞｰﾀ(PANEL_DBLOCK_SET)			|
//	+-----------------------------------------------+
//	|					:							|
//	+-----------------------------------------------+
//	|		ﾌｨｰﾙﾄﾞﾃﾞｰﾀ(PANEL_DBLOCK_SET)			|
//	+-----------------------------------------------+
//

#pragma pack(1)

#define DBLOCK_MAX	100				// データブロック最大数
#define DBLOCK_NAME_LEN	32			// データブロック名長
#define DBLOCK_FNAME_LEN	12		// データブロックファイル名長

// 2001-07-19	Start	H.Ishii
// NS-Dようにフィールドサイズを500に変更
// #define DBLOCK_FIELD_MAX	1024	// データブロックフィールド最大数
#define DBLOCK_FIELD_MAX	500		// データブロックフィールド最大数
// 2001-07-19	End

//#define DBLOCK_RECORD_MAX	32767	// データブロックレコード最大数

// 2001-08-10	Start	H.Ishii
// レコード数を1000とする
//#define DBLOCK_RECORD_MAX	1024	// データブロックレコード最大数
#define DBLOCK_RECORD_MAX	1000	// データブロックレコード最大数
// 2001-08-10	End

#define DBLOCK_MAX_LABEL_LEN	32	// データブロックラベル名最大長
#define DBLOCK_DEF_RECORD		100	// データブロックDefaultレコード長

#define DATA_FILE_HEADER _T("dblk.cfg")
#define DATA_FILE_BLOCK _T("dblk%03d")
#define DATA_FILE_EXT _T(".CFG")
#define DATA_FILE_EXT_TMP _T(".$$$")

// NS-D Ver3 ユーザ要望 >>
#define DATA_FILE_BLOCK_PATH		_T("%sDBlk%03d.cfg")
#define DATA_FILE_BLOCK_PATH_TMP	_T("%sDBlk%03d.$$$")
// NS-D Ver3 ユーザ要望 <<

#define DBLOCK_FIELD_NUM 0					//0:数値
#define DBLOCK_FIELD_STR 1					//1:文字列
#define DBLOCK_FIELDONOFF 2					//2:ON/OFF

#define DBLOCK_ICON_NUM		6				//Ver5 アイコン数

//*** フィールド構造 ***
// ** 数値
typedef struct _DBLK_NUM {
	ADDRESS_NUM addressUnit;					//  [数値]   単位データ用 
	NUM_NUM numProp;							//           倍率用 
	NUM_NUM numOfst;							//           オフセット用 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nCardinal		:4;			//           基数(0:10進 1:16進 2:8進 3:2進)
	unsigned short nDataType		:5;			//           格納形式(0:INT 1:UINT 2:DINT ...)
	unsigned short nType			:3;			//           数値の型(Builderではセットされていない)
	unsigned short nInt				:4;			//           整数部桁数
	unsigned short nDec				:4;			//           小数部桁数
	unsigned short nComma			:1;			//           1:コンマ表記する
	unsigned short nZeroSuppress	:1;			//	         1: 0を桁数までつける
	unsigned short nKetaMask		:1;			//           指定桁以上無視する(1:無視する)
	unsigned short nUnit			:1;			//           1:単位とスケールＮｏをアドレス間接指定する
	unsigned short nUnitCheck		:1;			//           1:上下限範囲はスケール変換後の値に対して実施
	unsigned short xxx				:7;			//  予約（０固定）
#else /* SH系 (上位から)*/
	unsigned short nInt				:4;			//           整数部桁数
	unsigned short nType			:3;			//           数値の型(Builderではセットされていない)
	unsigned short nDataType		:5;			//           格納形式(0:INT 1:UINT 2:DINT ...)
	unsigned short nCardinal		:4;			//           基数(0:10進 1:16進 2:8進 3:2進)
	unsigned short xxx				:7;			//  予約（０固定）
	unsigned short nUnitCheck		:1;			//           1:上下限範囲はスケール変換後の値に対して実施
	unsigned short nUnit			:1;			//           1:単位とスケールＮｏをアドレス間接指定する
	unsigned short nKetaMask		:1;			//           指定桁以上無視する(1:無視する)
	unsigned short nZeroSuppress	:1;			//	         1: 0を桁数までつける
	unsigned short nComma			:1;			//           1:コンマ表記する
	unsigned short nDec				:4;			//           小数部桁数
#endif /* CPU_BIGEND */
	WORD wUnitNo;								//           単位とスケールＮｏ

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nFocusType		:1;			//  [ﾌｫｰｶｽ]  1:フォーカス移動時に入力確定する
	unsigned short nInpType			:3;			//  [入力ﾊﾟｯﾄﾞ] 入力方法
	unsigned short nPadType			:4;			//              ｷｰﾎﾞｰﾄﾞの種類
	unsigned short nKeyPos			:5;			//              仮想キー表示位置
    unsigned short yyy				:3;			//  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short yyy				:3;			//  予約(0固定)
	unsigned short nKeyPos			:5;			//              仮想キー表示位置
	unsigned short nPadType			:4;			//              ｷｰﾎﾞｰﾄﾞの種類
	unsigned short nInpType			:3;			//  [入力ﾊﾟｯﾄﾞ] 入力方法
	unsigned short nFocusType		:1;			//  [ﾌｫｰｶｽ]  1:フォーカス移動時に入力確定する
#endif /* CPU_BIGEND */
	WORD wPadPage;								//              ﾎﾟｯﾌﾟｱｯﾌﾟﾍﾟｰｼﾞ番号
	WORD wXpos;									//              仮想キー表示位置X座標
	WORD wYpos;									//              仮想キー表示位置Y座標

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nInpUpperFg		:1;			//  [上下限] 1:入力上限チェックする 
	unsigned short nInpUnderFg		:1;			//           1:入力下限チェックする 
	unsigned short zzz				:14;		//  予約（０固定）
#else /* SH系 (上位から)*/
	unsigned short zzz				:14;		//  予約（０固定）
	unsigned short nInpUnderFg		:1;			//           1:入力下限チェックする 
	unsigned short nInpUpperFg		:1;			//  [上下限] 1:入力上限チェックする 
#endif /* CPU_BIGEND */
    ADDRESS_NUM addressUVal;                    //           上限値
    ADDRESS_NUM addressLVal;                    //           下限値
} DBLK_NUM, *PDBLK_NUM;

// ** 文字列
typedef struct _DBLK_STR {
    WORD wLen;                                  //  [文字列] 文字列長 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nUnicode			:1;         //           1:リソースはunicode
	unsigned short nFocusType		:1;			//  [ﾌｫｰｶｽ]  1:フォーカス移動時に入力確定する
	unsigned short nInpType			:3;			//  [入力ﾊﾟｯﾄﾞ] 入力方法
	unsigned short nPadType			:4;			//              ｷｰﾎﾞｰﾄﾞの種類
	unsigned short nKeyPos			:5;			//              仮想キー表示位置
    unsigned short xxx				:2;        //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx				:2;        //  予約(0固定)
	unsigned short nKeyPos			:5;			//              仮想キー表示位置
	unsigned short nPadType			:4;			//              ｷｰﾎﾞｰﾄﾞの種類
	unsigned short nInpType			:3;			//  [入力ﾊﾟｯﾄﾞ] 入力方法
	unsigned short nFocusType		:1;			//  [ﾌｫｰｶｽ]  1:フォーカス移動時に入力確定する
    unsigned short nUnicode			:1;         //           1:リソースはunicode
#endif /* CPU_BIGEND */
	WORD wPadPage;								//              ﾎﾟｯﾌﾟｱｯﾌﾟﾍﾟｰｼﾞ番号
	WORD wXpos;									//              仮想キー表示位置X座標
	WORD wYpos;									//              仮想キー表示位置Y座標
}DBLK_STR, *PDBLK_STR;

// ** ON/OFF
typedef struct _DBLK_ONOFF {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short bCapChange :1;               //  銘板切換え有無
	unsigned short nLang:5;						//  銘板情報数
	unsigned short xxx:10;						//  空き
#else /* SH系 (上位から)*/
	unsigned short xxx:10;						//  空き
	unsigned short nLang:5;						//  銘板情報数
    unsigned short bCapChange :1;               //  銘板切換え有無
#endif /* CPU_BIGEND */
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
    PPANEL_CAPTION1 pCaptionOn;                 //  ON銘板情報へのポインタ 
} DBLK_ONOFF, *PDBLK_ONOFF;


//*** ファイルヘッダ ***
typedef struct _PANEL_DBLOCK {
	WORD wVersion;							//バージョン
	int lItemNum;							//登録ブロック数(0-100)
	BYTE bCCode;							//文字コード
	BYTE bIconStatus;						//Ver5 アイコン指定フラグ
	char xxx[120];							//空き
} PANEL_DBLOCK , *PPANEL_DBLOCK;

//*** ブロック情報 ***
typedef struct _PANEL_DBLOCK_ITEM {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nFieldSize:15;			// フィールド数
	unsigned short nInterLock:1;			// インターロック有り無し
#else /* SH系 (上位から)*/
	unsigned short nInterLock:1;			// インターロック有り無し
	unsigned short nFieldSize:15;			// フィールド数
#endif /* CPU_BIGEND */
	unsigned long ulMaxRecord;				// レコード最大数
	ADDRESS_NUM addressInterLock;			// インターロックアドレス
#ifdef  _UNICODE
	TCHAR szTitle[DBLOCK_NAME_LEN+1];		// ブロック名
	TCHAR szFname[DBLOCK_FNAME_LEN+1];		// ファイル名
#else
	TCHAR szTitle[(DBLOCK_NAME_LEN+1)*2];	// ブロック名
	TCHAR szFname[(DBLOCK_FNAME_LEN+1)*2];	// ファイル名
#endif
	short nRecordCommentNum;				/* ﾚｺｰﾄﾞｺﾒﾝﾄの文字数(1-32) */
	short nRecordCommentFormat;				/* ﾚｺｰﾄﾞｺﾒﾝﾄの文字形式(0=Multibyte,1=Unicode) */
} PANEL_DBLOCK_ITEM , *PPANEL_DBLOCK_ITEM;

//*** フィールド情報 ***
typedef struct _PANEL_DBLOCK_SET {
#ifdef _UNICODE
	TCHAR szField[DBLOCK_NAME_LEN+1];		// フィールド名
#else
	TCHAR szField[(DBLOCK_NAME_LEN+1)*2];		// フィールド名
#endif
	ADDRESS_NUM addressWrite;				// 書込アドレス
	ADDRESS_NUM addressRead;				// 読出アドレス
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nFieldType:8;			// フィールド形式(0:数値 1:文字列 2:ON/OFF)
	unsigned short xxx:8;					// 空き
#else /* SH系 (上位から)*/
	unsigned short xxx:8;					// 空き
	unsigned short nFieldType:8;			// フィールド形式(0:数値 1:文字列 2:ON/OFF)
#endif /* CPU_BIGEND */
	WORD wFieldSize;						// フィールドバイトサイズ
	union {									// フィールド
		void *pDat;
		PDBLK_NUM pNum;						//0:数値
		PDBLK_STR pStr;						//1:文字列
		PDBLK_ONOFF pOnoff;					//2:ON/OFF
	} dataField;
	WORD wKeyNo;							//  [ｷｰ割付]  ﾎｯﾄｷｰ
} PANEL_DBLOCK_SET , *PPANEL_DBLOCK_SET;

#pragma pack()

