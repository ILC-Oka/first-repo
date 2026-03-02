#ifndef __ILC_INTAPANEL_STRUCTDATALOG_H__
#define __ILC_INTAPANEL_STRUCTDATALOG_H__

#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#ifdef _UNICODE
#define CHAR_SIZE 1	//UNICODE
#else
#define CHAR_SIZE 2	//MBCS
#endif

/*[NSV800]ﾃﾞｰﾀﾛｸﾞ改善 >>*/
/*CSVﾌｧｲﾙ読出ﾃﾞｰﾀ種別*/
enum {
	CSV_LOGDATA_TYPE = 0,	/*ﾛｸﾞﾃﾞｰﾀ*/
	CSV_MARKDATA_TYPE,		/*開始・停止ﾏｰｸﾃﾞｰﾀ*/
	CSV_DATATYPE_MAX
};

#define TIMEOVER_STRING_MSEC	_T("--------")
#define TIMEOVER_STRING_SEC		_T("-----")
#define UNIT_STRING_MSEC		_T("ms")
#define UNIT_STRING_SEC			_T("s")

/*[NSV800]ﾃﾞｰﾀﾛｸﾞ改善 <<*/

#pragma pack(1)
#define MAX_COMMENT	32
#define MY_PARTS_VERSION	301
#define MY_FILE_VERSION		MY_PARTS_VERSION

#define MAX_LINES			256

// 表示属性定義
#define UpLeftCol				15
#define DownRightCol			0
#define BackCol1				254
#define BackCol2				7
#define CAPTION_ATTR_CENTER		0			//  中央 
#define CAPTION_ATTR_TOP		1			//  上寄せ 
#define CAPTION_ATTR_BOTTOM		2			//  下 
#define CAPTION_ATTR_LEFT		1			//  左 
#define CAPTION_ATTR_RIGHT		2			//  右 
#define FONT_STYLE_NORMAL		0x0000		//  標準 
#define FONT_STYLE_ITALIC		0x0001		//  斜体 
#define FONT_STYLE_BOLD			0x0002		//  太字 

// 矢印、アイコンタイプ定義（TrendDrawArrowBox用）
#define		ARROW_COLOR			0			// 矢印の表示色
#define		ASSISLINECOL		255
#define		FILEICONCOL			14
#define		FILL_PATTERN		0			// 塗込みパーターン（全般）
#define		UPARROW				0
#define		DOWNARROW			1
#define		DOUBLEUPARROW		2
#define		DOUBLEDOWNARROW		3
#define		LEFTARROW			4
#define		RIGHTARROW			5
#define		DOUBLELEFTARROW		6
#define		DOUBLERIGHTARROW	7
#define		START				8
#define		STOP				9
#define		PAUSE				10
#define		CLEAR				11
#define		LOGCLEAR			12
#define		SAVE				13
#define		CURSORLEFT			14
#define		CURSORRIGHT			15
#define		CURSORUP			16
#define		CURSORDOWN			17
#define		CURSOR1				18
#define		CURSOR2				19

//  CSVロード状態
#define CSV_LOAD_NONE			0				//  部品に関連付いているCSVファイルがあるかの確認未実施
#define CSV_LOAD_UNCOMPLETE		1				//  CSVファイルロード中
#define CSV_LOAD_COMPLETE		2				//  CSVファイルロード完了

// 2007.07.19 データログの数値軸文字用の倍率
const double DATALOG_DISP_MAG = 1.2;

//  目盛り構造体 //////////////////////////////////////////////////////////////
typedef struct _PARTS_LGGRAD {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nValid		:1;             //  目盛りの有無
	unsigned short nAuxValid	:1;				//	補助目盛の有無
	unsigned short nDrawLine	:1;				//	目盛り線表示
	unsigned short nDrawAuxLine	:1;				//	補助目盛線表示
    unsigned short aaa          :4;             //  予約(0固定)
	unsigned short nCol			:8;				//  目盛り線の色
#else /* SH系 (上位から)*/
	unsigned short nCol			:8;				//  目盛り線の色
    unsigned short aaa          :4;             //  予約(0固定)
	unsigned short nDrawAuxLine	:1;				//	補助目盛線表示
	unsigned short nDrawLine	:1;				//	目盛り線表示
	unsigned short nAuxValid	:1;				//	補助目盛の有無
    unsigned short nValid		:1;             //  目盛りの有無
#endif /* CPU_BIGEND */
	WORD wDivision;								//  分割数
	WORD wWidth;								//  横サイズ
	WORD wAuxDivision;							//	補助目盛り分割数
} PARTS_LGGRAD;

//  グラフ線構造体 ////////////////////////////////////////////////////////////
typedef struct _LINE_ATTR{
	unsigned short nOffset;						//  表示オフセット
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nStepDraw	:1;				//  ステップ表示有り無し
	unsigned short nDraw		:1;				//  表示有り無し
	unsigned short nMarkerType	:3;				//  マーカタイプ(0:無 1:□ 2:○ 3:＋ 4:×)
	unsigned short nLineType	:3;				//  線の種類(0:実線 1:点線 2:破線 3:1点鎖線 4:2点鎖線)
	unsigned short nMarkerSize	:2;				//  マーカサイズ(0:大 1:中 2:小)			
	unsigned short aaa			:6;				//  予約
	unsigned short nMarkerCol	:8;				//  マーカ色
	unsigned short nLineCol		:8;				//  線の色
#else /* SH系 (上位から)*/
	unsigned short aaa			:6;				//  予約
	unsigned short nMarkerSize	:2;				//  マーカサイズ(0:大 1:中 2:小)			
	unsigned short nLineType	:3;				//  線の種類(0:実線 1:点線 2:破線 3:1点鎖線 4:2点鎖線)
	unsigned short nMarkerType	:3;				//  マーカタイプ(0:無 1:□ 2:○ 3:＋ 4:×)
	unsigned short nDraw		:1;				//  表示有り無し
	unsigned short nStepDraw	:1;				//  ステップ表示有り無し
	unsigned short nLineCol		:8;				//  線の色
	unsigned short nMarkerCol	:8;				//  マーカ色
#endif /* CPU_BIGEND */
} LINE_ATTR,PLINE_ATTR;

//	Ver6以降用のオプション構造体 //////////////////////////////////////////////
typedef struct _DLOG_OPTION {
	ADDRESS_NUM		addressTranTime;			//  時間軸ｶｰｿﾙ時刻ﾃﾞｰﾀ転送先先頭ｱﾄﾞﾚｽ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nNumAxisUseScale	:1;		//  数値軸ｽｹｰﾙ設定を使用する
	unsigned short	nNumAxisDispValue	:1;		//  数値軸に値を表示する
	unsigned short	nNumAxisScroll		:1;		//  数値軸ｽｸﾛｰﾙ設定を有効にする
	unsigned short	nTimeDataSend		:1;		//  時刻データ転送転送先ｱﾄﾞﾚｽを有効にする
	unsigned short	nInputDataOnGraph	:1;		//  ﾌｧｲﾙ入力ﾃﾞｰﾀをｸﾞﾗﾌに重ねて表示するを有効にする
	unsigned short	nDispHHLLOption		:1;		//  しきい値ｵﾌﾟｼｮﾝ使用する
	unsigned short  nStatusIcon			:1;		//  ｽﾃｰﾀｽｱｲｺﾝ
	unsigned short  nEndScroll			:1;		//  ｽｸﾛｰﾙの終了点をｸﾞﾗﾌ中心位置にする
	unsigned short  nOffsetTimeTrans	:1;		//  ｵﾌｾｯﾄ時刻形式で転送する
	unsigned short	nDataType			:4;		//  格納形式(0:INT,1:UINT,2:DINT,3:UDINT)
	unsigned short	xxx					:3;		//  予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short	xxx					:3;		//  予約(0固定)
	unsigned short	nDataType			:4;		//  格納形式(0:INT,1:UINT,2:DINT,3:UDINT)
	unsigned short  nOffsetTimeTrans	:1;		//  ｵﾌｾｯﾄ時刻形式で転送する
	unsigned short  nEndScroll			:1;		//  ｽｸﾛｰﾙの終了点をｸﾞﾗﾌ中心位置にする
	unsigned short  nStatusIcon			:1;		//  ｽﾃｰﾀｽｱｲｺﾝ
    unsigned short  nDispHHLLOption		:1;     //  1:しきい値ｵﾌﾟｼｮﾝ使用する
    unsigned short  nInputDataOnGraph	:1;     //  1: ﾌｧｲﾙ入力ﾃﾞｰﾀをｸﾞﾗﾌに重ねて表示するを有効にする
    unsigned short  nTimeDataSend		:1;     //  1:時刻データ転送転送先ｱﾄﾞﾚｽを有効にする
    unsigned short  nNumAxisScroll		:1;     //  1:数値軸ｽｸﾛｰﾙ設定を有効にする
    unsigned short  nNumAxisDispValue	:1;     //  1:数値軸に値を表示する
    unsigned short  nNumAxisUseScale	:1;     //  1:数値軸スケール設定を使用する
#endif /* CPU_BIGEND */
	ADDRESS_NUM		addressNumAxisDispMax;		//  数値軸ｽｹｰﾙ最大値
	ADDRESS_NUM		addressNumAxisDispMin;		//  数値軸ｽｹｰﾙ最小値
	ADDRESS_NUM		addressNumAxisLevelHH;		//  数値軸ｽｹｰﾙしきい値H
	ADDRESS_NUM		addressNumAxisLevelLL;		//  数値軸ｽｹｰﾙしきい値L
	LINE_ATTR		StandLineProp[DLOG_ADDRESS_MAX];			//  ｸﾞﾙｰﾌﾟ内の線の設定情報（16本分を保持）
	LINE_ATTR LevelLineProp;					//  しきい値の線の設定情報
	PPANEL_CAPTION2	pCaptionNum;				//  数値軸銘板情報ﾎﾟｲﾝﾀ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nDisp				:4;		//  表示桁数
	unsigned short	nTimeUnit			:2;		//  ｽｸﾛｰﾙ時間単位(0:秒 1:分 2:時)
	unsigned short	xxxx				:2;		//  予約
	unsigned short	nLevelLColor		:8;		//  しきい値Ｌの色
#else /* SH系 (上位から)*/
	unsigned short	nLevelLColor		:8;		//  しきい値Ｌの色
	unsigned short	xxxx				:2;		//  予約
	unsigned short	nTimeUnit			:2;		//  ｽｸﾛｰﾙ時間単位(0:秒 1:分 2:時)
	unsigned short	nDisp				:4;		//  表示桁数
#endif /* CPU_BIGEND */
	ADDRESS_NUM		addressNumAxisScroll;		//  数値軸ｽｸﾛｰﾙ値(未使用)
} DLOG_OPTION,*PDLOG_OPTION;

//	Ver3までの部品構造体 //////////////////////////////////////////////////////
typedef struct _PARTS_STRUCT_VER3 {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //  コメント 
	unsigned short nDirection	:2;             //  表示方向
				//  0:下から上 1:上から下 2:左から右 3:右から左
	unsigned short nRefresh     :1;            //  表示更新ビット
	unsigned short bInitFlag	:1;
	unsigned short bDispData    :1;            //  予約(0固定)
	unsigned short aaa          :11;            //  予約(0固定)
	PARTS_LGGRAD lggrad[2];						//  目盛り*2
	//  [0]モニタ方向 [1]値方向
	ADDRESS_NUM addressRefresh;					//  表示更新ビット
	ADDRESS_NUM addressDispPos;					//  表示位置
	//  [0]モニタ方向 [1]値方向
    unsigned short	nLang       :8;		        //  言語数 
	unsigned short	nShowDate	:1;				//  日付表示有り無し
	unsigned short	nShowTime	:1;				//  時刻表示有り無し
	unsigned short	nCursor		:1;				//	ｶｰｿﾙ有り無し
	unsigned short	nTimeUnit	:2;				//	時間単位(0:秒 1:分 2:時)
	unsigned short	nDrawOver	:1;				//	範囲以外の値を描画する
	unsigned short	bbb			:2;				//  予約
	unsigned short nLangNo;						//	言語番号
	WORD			*pDateFormat;
	WORD			*pTimeFormat;
	BYTE			bCursorCol;					//  カーソルの色
	BYTE			bGroupNo;					//  データロググループ番号
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ 
	ADDRESS_NUM addressTranDev;					//	転送先
	ADDRESS_NUM addressBitDev;					//	有効/無効ﾋﾞｰﾄ
	ADDRESS_NUM addressDispTime;				//  表示時間
	//------------------------------------------------------------    
	LINE_ATTR LineProp[DLOG_ADDRESS_MAX];
	//------------------------------------------------------------    
	unsigned short nStopIcon		:1;
	unsigned short nRestartIcon		:1;
	unsigned short nClearIcon		:1;
	unsigned short nLogClearIcon	:1;
	unsigned short nPauseIcon		:1;
	unsigned short nFileIcon		:1;
	unsigned short nFileConfirm		:1;
	unsigned short nLogClrConfirm	:1;
	unsigned short nStopConfirm		:1;
	unsigned short nRestartConfirm	:1;
	unsigned short nPauseConfirm	:1;
	unsigned short nUseScroll		:1;
	unsigned short nOneLine			:1;
	unsigned short nMultiLine		:1;
	unsigned short xxx				:2;
	unsigned short nIconSizeW;
	unsigned short nIconSizeH;
	//------------------------------------------------------------    
	
	//------------------------------------------------------------    
	short nScrollValue;
	short nScrollRange;
	short nWidthSize;
	short nHeightSize;
	//------------------------------------------------------------    
	WORD wReserve;							    //	予約
    unsigned short bBackCol		:1;             //  背景の塗り潰し有無
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short yyy          :8;             //  予約(0固定)
    BYTE nBackCol;		                        //  背景色直接指定
    ADDRESS_NUM addressBackCol;                 //        間接指定
    BYTE bOutlineCol[3];                        //  周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
	
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    ADDRESS_NUM addressCtrlInput;               //  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	//高度な設定
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //  ライブラリ名 
	DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;                           //  ユーザデータポインタ
} PARTS_STRUCT_VER3, *PPARTS_STRUCT_VER3;

//	現在の部品構造体 //////////////////////////////////////////////////////////
typedef struct _PARTS_STRUCT {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //  コメント 
	unsigned short nDirection	:2;             //  表示方向
				//  0:下から上 1:上から下 2:左から右 3:右から左
	unsigned short nRefresh     :1;            //  表示更新ビット
	unsigned short bInitFlag	:1;
	unsigned short bDispData    :1;            //  予約(0固定)
	unsigned short nOption    :1;            //  NSV6以降の設定オプション有無
	unsigned short aaa          :10;           //  予約(0固定)
	PARTS_LGGRAD lggrad[2];						//  目盛り*2
	//  [0]モニタ方向 [1]値方向
	ADDRESS_NUM addressRefresh;					//  表示更新ビット
	ADDRESS_NUM addressDispPos;					//  表示位置
	//  [0]モニタ方向 [1]値方向
    unsigned short	nLang       :8;		        //  言語数 
	unsigned short	nShowDate	:1;				//  日付表示有り無し
	unsigned short	nShowTime	:1;				//  時刻表示有り無し
	unsigned short	nCursor		:1;				//	ｶｰｿﾙ有り無し
	unsigned short	nTimeUnit	:2;				//	時間単位(0:秒 1:分 2:時)
	unsigned short	nDrawOver	:1;				//	範囲以外の値を描画する
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nLangNo;						//	言語番号
	WORD			*pDateFormat;
	WORD			*pTimeFormat;
	BYTE			bCursorCol;					//  カーソルの色
	BYTE			bGroupNo;					//  データロググループ番号
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ 
	ADDRESS_NUM addressTranDev;					//	転送先
	ADDRESS_NUM addressBitDev;					//	有効/無効ﾋﾞｰﾄ
	ADDRESS_NUM addressDispTime;				//  表示時間
	//------------------------------------------------------------    
	LINE_ATTR LineProp[DLOG_ADDRESS_MAX];
	//------------------------------------------------------------    
	unsigned short nStopIcon		:1;
	unsigned short nRestartIcon		:1;
	unsigned short nClearIcon		:1;
	unsigned short nLogClearIcon	:1;
	unsigned short nPauseIcon		:1;
	unsigned short nFileIcon		:1;
	unsigned short nFileConfirm		:1;
	unsigned short nLogClrConfirm	:1;
	unsigned short nStopConfirm		:1;
	unsigned short nRestartConfirm	:1;
	unsigned short nPauseConfirm	:1;
	unsigned short nUseScroll		:1;
	unsigned short nOneLine			:1;
	unsigned short nMultiLine		:1;
	///Ver6.0 ﾃﾞｰﾀﾛｸﾞ機能強化
	unsigned short nFileLoadIcon	:1;			//  ﾌｧｲﾙ読出ｱｲｺﾝを表示する
	unsigned short nFileLoadConfirm	:1;			//  ﾌｧｲﾙ読出時に確認ﾒｯｾｰｼﾞを表示する
	unsigned short nIconSizeW;
	unsigned short nIconSizeH;
	//------------------------------------------------------------    
	
	//------------------------------------------------------------    
	short nScrollValue;
	short nScrollRange;
	short nWidthSize;
	short nHeightSize;
	//------------------------------------------------------------    
	WORD wReserve;							    //	予約
    unsigned short bBackCol		:1;             //  背景の塗り潰し有無
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short yyy          :8;             //  予約(0固定)
    BYTE nBackCol;		                        //  背景色直接指定
    ADDRESS_NUM addressBackCol;                 //        間接指定
    BYTE bOutlineCol[3];                        //  周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
	
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    ADDRESS_NUM addressCtrlInput;               //  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	//高度な設定
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //  ライブラリ名 
	DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;                           //  ユーザデータポインタ
	//	2000/2/23追加
	ADDRESS_NUM addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
	//	2000/2/23 END
} PARTS_STRUCT, *PPARTS_STRUCT;

/// 最新データ値
typedef struct _VALID_TABLE{
	long lVal;
	short nValid;
}VALID_TABLE, *PVALID_TABLE;

//  データロググラフ動画構造体(RUN用) /////////////////////////////////////////
typedef struct _PARTS_STRUCT_RUN {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //  コメント 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nDirection	:2;             //  表示方向
				//  0:下から上 1:上から下 2:左から右 3:右から左
	unsigned short nRefresh     :1;            //  表示更新ビット
	unsigned short bInitFlag	:1;
	unsigned short bDispData    :1;            //  予約(0固定)
	unsigned short nOption      :1;            //  NSV6以降の設定オプション有無
	unsigned short aaa          :10;           //  予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short aaa          :10;           //  予約(0固定)
	unsigned short nOption      :1;            //  NSV6以降の設定オプション有無
	unsigned short bDispData    :1;            //  予約(0固定)
	unsigned short bInitFlag	:1;
	unsigned short nRefresh     :1;            //  表示更新ビット
	unsigned short nDirection	:2;             //  表示方向
#endif /* CPU_BIGEND */
	PARTS_LGGRAD lggrad[2];						//  目盛り*2
	//  [0]モニタ方向 [1]値方向
	ADDRESS_NUM addressRefresh;					//  表示更新ビット
	ADDRESS_NUM addressDispPos;					//  表示位置
	//  [0]モニタ方向 [1]値方向
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short	nLang       :8;		        //  言語数 
	unsigned short	nShowDate	:1;				//  日付表示有り無し
	unsigned short	nShowTime	:1;				//  時刻表示有り無し
	unsigned short	nCursor		:1;				//	ｶｰｿﾙ有り無し
	unsigned short	nTimeUnit	:2;				//	時間単位(0:秒 1:分 2:時)
	unsigned short	nDrawOver	:1;				//	範囲以外の値を描画する
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
#else /* SH系 (上位から)*/
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short	nDrawOver	:1;				//	範囲以外の値を描画する
	unsigned short	nTimeUnit	:2;				//	時間単位(0:秒 1:分 2:時)
	unsigned short	nCursor		:1;				//	ｶｰｿﾙ有り無し
	unsigned short	nShowTime	:1;				//  時刻表示有り無し
	unsigned short	nShowDate	:1;				//  日付表示有り無し
    unsigned short	nLang       :8;		        //  言語数 
#endif /* CPU_BIGEND */
	unsigned short nLangNo;						//	言語番号
	WORD			*pDateFormat;
	WORD			*pTimeFormat;
	BYTE			bCursorCol;					//  カーソルの色
	BYTE			bGroupNo;					//  データロググループ番号
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ 
	ADDRESS_NUM addressTranDev;					//	転送先
	ADDRESS_NUM addressBitDev;					//	有効/無効ﾋﾞｰﾄ
	ADDRESS_NUM addressDispTime;				//  表示時間
	//------------------------------------------------------------    
	LINE_ATTR LineProp[DLOG_ADDRESS_MAX];
	//------------------------------------------------------------    
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nStopIcon		:1;
	unsigned short nRestartIcon		:1;
	unsigned short nClearIcon		:1;
	unsigned short nLogClearIcon	:1;
	unsigned short nPauseIcon		:1;
	unsigned short nFileIcon		:1;
	unsigned short nFileConfirm		:1;
	unsigned short nLogClrConfirm	:1;
	unsigned short nStopConfirm		:1;
	unsigned short nRestartConfirm	:1;
	unsigned short nPauseConfirm	:1;
	unsigned short nUseScroll		:1;
	unsigned short nOneLine			:1;
	unsigned short nMultiLine		:1;
	unsigned short nFileLoadIcon	:1;
	unsigned short nFileLoadConfirm	:1;
#else /* SH系 (上位から)*/
	unsigned short nFileLoadConfirm	:1;
	unsigned short nFileLoadIcon	:1;
	unsigned short nMultiLine		:1;
	unsigned short nOneLine			:1;
	unsigned short nUseScroll		:1;
	unsigned short nPauseConfirm	:1;
	unsigned short nRestartConfirm	:1;
	unsigned short nStopConfirm		:1;
	unsigned short nLogClrConfirm	:1;
	unsigned short nFileConfirm		:1;
	unsigned short nFileIcon		:1;
	unsigned short nPauseIcon		:1;
	unsigned short nLogClearIcon	:1;
	unsigned short nClearIcon		:1;
	unsigned short nRestartIcon		:1;
	unsigned short nStopIcon		:1;
#endif /* CPU_BIGEND */
	unsigned short nIconSizeW;
	unsigned short nIconSizeH;
	//------------------------------------------------------------    
	
	//------------------------------------------------------------    
	short nScrollValue;
	short nScrollRange;
	short nWidthSize;
	short nHeightSize;
	//------------------------------------------------------------    
	WORD wReserve;							    //	予約
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short bBackCol		:1;             //  背景の塗り潰し有無
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short yyy          :8;             //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short yyy          :8;             //  予約(0固定)
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short bBackCol		:1;             //  背景の塗り潰し有無
#endif /* CPU_BIGEND */
    BYTE nBackCol;		                        //  背景色直接指定
    ADDRESS_NUM addressBackCol;                 //        間接指定
    BYTE bOutlineCol[3];                        //  周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
	
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    ADDRESS_NUM addressCtrlInput;               //  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	//高度な設定
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //  ライブラリ名 
	DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;                           //  ユーザデータポインタ
	//	2000/2/23追加
	ADDRESS_NUM addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
	//	2000/2/23 END
    //  ここから RUNの情報
	NUM_NUM_RUN numrRefresh;					//  表示更新ビット
	NUM_NUM_RUN numrDispPos;					//  表示位置
	NUM_NUM_RUN numrTranDev;					//	転送先
	NUM_NUM_RUN numrBitDev;						//	有効/無効ﾋﾞｰﾄ
	NUM_NUM_RUN numrDispTime;					//  表示時間
    NUM_NUM_RUN numrBackCol;					//  背景色間接指定
    NUM_NUM_RUN numrFlicker;					//  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    NUM_NUM_RUN numrCtrlInput;					//  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    NUM_NUM_RUN numrCtrlDisp;					//  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	NUM_NUM_RUN numrCtrlValid;					//  制御ﾌﾗｸﾞ:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    unsigned short nChanged:1;	                //  
	unsigned short nOverlap:2;					//	重なり描画	 0:他部品 1or2:自部品
	//    1=描画しない、2=重なり描画終了
    unsigned short nDisp:1;						//  
    unsigned short nBlink:1;	                //  
	unsigned short nPaused:1;					//  Pause中
	unsigned short nDrawInside:1;				// 00.7.1 枠内のみ表示するフラグ
	unsigned short nDrawAll:1;					// 00.7.1 全部表示するフラグ
	unsigned short nOrgStop:1;					// 00.11.16 前回のRUN/STOP flag
	//初回(nDispAll==1)は全て描画する
	unsigned short nDispAll:1;					// 全体描画要求フラグ
	unsigned short nCursorSearch:3;				//  [NSV6]ｶｰｿﾙｻｰﾁﾌﾗｸﾞ(0:ｻｰﾁなし 1:前方ｻｰﾁあり 2:後方ｻｰﾁあり）
	unsigned short zzz:3;						//  予約
	short *nFontNum;
	time_t tmDispNew;							//  表示最新時刻
	time_t tmDispOld;							//  表示最古時刻
	time_t tmDataNew;							//  最新データ時刻
	time_t tmDataOld;							//  最古データ時刻
	time_t tmPaused;							//  ポーズした時刻
	time_t tmNew;								//  表示最新時刻ワーク領域
	time_t tmCursor;							//  カーソル位置の時刻
	time_t tmCursorOld;							//  前回カーソル位置の時刻
	double fScale;								//  表示エリア時間長/ログ時間長
	long lCursorPos;							//  時間軸カーソル位置
	long lDispTime;								//  表示時間長
	PANEL_DLOG_ITEM_RUN pSaveData;				//  復元用ﾃﾞｰﾀ
	DLOG_CSV	DlogCsv;						//  ＣＳＶ読出しデータ領域
	PDLOG_OPTION	pOption;					//  V6以降のデータ
	double nWidth;								//  スライダーバーの幅
	double nHeight;								//  スライダーバーの高さ
	double nAuxWidth;							//  補助線の幅
	double nAuxHeight;							//  補助線の高さ
	long DivLineSize0;							//  分割線サイズ（時間軸）
	long DivLineSize1;							//  分割線サイズ（数値軸）
	RECT rCursor;
	NUM_NUM_RUN numrAxisDispMax;				//  数値軸スケール最大値
	NUM_NUM_RUN numrAxisDispMin;				//  数値軸スケール最小値
	NUM_NUM_RUN numrAxisLevelHH;				//  数値軸しきい値H
	NUM_NUM_RUN numrAxisLevelLL;				//  数値軸しきい値L
	short *pnFontNum;							//  数値軸の数値表示用フォント番号
	NUM_NUM_RUN numrTranTime;					//  日時転送先
	WORD wtkNew;								//  表示最新ティック値
	WORD wtkOld;								//  最古データティック値
	WORD wtkPaused;								//  ポーズした時刻のティック値
	WORD wtkCursor;								//  カーソル位置のティック値	
	WORD wtkCursorOld;							//  前回カーソル位置のティック値	
	short nTimingAddressData;					//  タイミング入力アドレスの値保存用　2004-04-08
	time_t tmCsvOldTime;						//	CSV読み出し時の補正の修正用	2004-04-19
	long lCursorHead;							//  [NSV6]時間軸カーソルデータロギング位置
	long lwkCursorPos;							//  [NSV6]時間軸カーソル座標位置
	short nCSVstate;							//  CSVロード状態(0:確認要,1:ロード未実施,2:ロード完了)
	short nLoadFont;							//  CSVロード中表示用フォント番号
	time_t tmHeadTime;							//  最古データの時間
	long lScrollValue;							//  スクロール時の時間変更量
	long lPausePos;								/*[NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善 一時停止時点のﾛｸﾞ位置*/
	long lDispNow;								/*[NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善 表示最新ﾛｸﾞ位置*/
	long lDispHead;								/*[NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善 表示最古ﾛｸﾞ位置*/
	time_t tmOffset;							/*[NSV800]ﾃﾞｰﾀﾄﾚｰｽ改善 表示最古位置からのｶｰｿﾙ日時ｵﾌｾｯﾄ*/
	VALID_TABLE findTb[DLOG_ADDRESS_MAX][3];	//	値通知比較の現在値テーブル（カーソル）
	VALID_TABLE CheckTb[DLOG_ADDRESS_MAX];		//	値通知比較の前回値テーブル（カーソル）
} PARTS_STRUCT_RUN, *PPARTS_STRUCT_RUN;

/*****************************************************************************/
/* 関数宣言 */
void GetGroupNum(PPANEL_DLOG pDlog,void* pHandle);
void GetDlogAllItem(PPANEL_DLOG_ITEM pItem,PPANEL_DLOG pDlog,void* pHandle);

BOOL DrawTrend( void*, int, void*, void*);
void TrendDrawArrowBox(void*,HWND,AGSWINDOW_SYS *,RECT *,BYTE,WORD);
void TrendDrawMark(AGSWINDOW_SYS *,short,short,RECT *,LINE_ATTR *,unsigned short);
int	GetGraphPoint(short,point *,long,long,RECT *,NUM_NUM *,unsigned short,NUM_NUM_RUN *,NUM_NUM_RUN *,short,long *);
short GetSecFormat( void* phandle, PPARTS_STRUCT_RUN pMem, WORD wTimeFormat, long lDispTime, time_t tmOld, time_t tmDispOld, short nDivision, short nIndex, TCHAR* pSpend );
BOOL GetGraphScale( void* pHandle, PPARTS_STRUCT_RUN pMem, long lDispTime, time_t tmOff, WORD wtkOff, WORD wtkOld, time_t tmDispOld, long* pOff, long* pDispTime );
void set_pause_time( void* pHandle, PPARTS_STRUCT_RUN pMem );

long DrawTrendTime( void*, void*, AGSWINDOW_SYS*, PARTS_STRUCT_RUN*, RECT*, long );

int CalcTrendNum( void*, PARTS_STRUCT_RUN*, RECT*, RECT* );
int DrawTrendNum( void*, AGSWINDOW_SYS*, PARTS_STRUCT_RUN*, RECT, RECT );
void DrawTrendLevel( void*, AGSWINDOW_SYS*, PARTS_STRUCT_RUN*, RECT );
BOOL TrendCursorScroll(	void *pHandle,PARTS_STRUCT_RUN *pMem,RECT *prBox,int nType,long lPos);
BOOL SetTrendCursorDispPos(	void *pHandle,	PARTS_STRUCT_RUN *pMem,	long lTime);

//PPANEL_DLOG_ITEM GetDlogCurItem(CString szTitle);

/*****************************************************************************/
/* Endian変換 */
#ifdef _LINUX
typedef struct _PARTS_LGGRAD_END {
	short	nBitFld1;
	WORD wDivision;								//  分割数
	WORD wWidth;								//  横サイズ
	WORD wAuxDivision;							//	補助目盛り分割数
} PARTS_LGGRAD_END;

typedef struct _LINE_ATTR_END{
	unsigned short nOffset;						//  表示オフセット
	short	nBitFld1;
	short	nBitFld2;
} LINE_ATTR_END;

typedef struct _PANEL_DATALOG_END {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //  コメント 
	short	nBitFld1;
	PARTS_LGGRAD_END lggrad[2];						//  目盛り*2
	//  [0]モニタ方向 [1]値方向
	ADDRESS_NUM addressRefresh;					//  表示更新ビット
	ADDRESS_NUM addressDispPos;					//  表示位置
	//  [0]モニタ方向 [1]値方向
	short	nBitFld2;
	unsigned short nLangNo;						//	言語番号
	WORD			*pDateFormat;
	WORD			*pTimeFormat;
	BYTE			bCursorCol;					//  カーソルの色
	BYTE			bGroupNo;					//  データロググループ番号
    PPANEL_CAPTION2 pCaption;                   //  銘板情報へのポインタ 
	ADDRESS_NUM addressTranDev;					//	転送先
	ADDRESS_NUM addressBitDev;					//	有効/無効ﾋﾞｰﾄ
	ADDRESS_NUM addressDispTime;				//  表示時間
	//------------------------------------------------------------    
	LINE_ATTR_END LineProp[DLOG_ADDRESS_MAX];
	//------------------------------------------------------------    
	short	nBitFld3;
	unsigned short nIconSizeW;
	unsigned short nIconSizeH;
	//------------------------------------------------------------    
	
	//------------------------------------------------------------    
	short nScrollValue;
	short nScrollRange;
	short nWidthSize;
	short nHeightSize;
	//------------------------------------------------------------    
	WORD wReserve;							    //	予約
	short	nBitFld4;
    BYTE nBackCol;		                        //  背景色直接指定
    ADDRESS_NUM addressBackCol;                 //        間接指定
    BYTE bOutlineCol[3];                        //  周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    ADDRESS_NUM addressCtrlInput;               //  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	//高度な設定
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //  ライブラリ名 
	DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;                           //  ユーザデータポインタ
	//	2000/2/23追加
	ADDRESS_NUM addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
	//	2000/2/23 END
} PANEL_DATALOG_END, *PPANEL_DATALOG_END;

typedef struct _DLOG_OPTION_END {
	ADDRESS_NUM addressTranTime;				//  時間軸カーソル時刻データ転送先先頭アドレス
	short	nBitFld1;
	ADDRESS_NUM addressNumAxisDispMax;			//  数値軸スケール最大値
	ADDRESS_NUM addressNumAxisDispMin;			//  数値軸スケール最小値
	ADDRESS_NUM addressNumAxisDispHH;			//  数値軸しきい値H
	ADDRESS_NUM addressNumAxisDispLL;			//  数値軸しきい値L
	LINE_ATTR_END StandLineProp[DLOG_ADDRESS_MAX];	//  グループ内の線の設定情報
	LINE_ATTR_END LevelLineProp;				//  しきい値の線の設定情報
	PPANEL_CAPTION2 pCaptionNum;				//  数値軸属性オプション
	short	nBitFld2;
	ADDRESS_NUM addressNumAxisScroll;			//  数値軸スクロール値
} DLOG_OPTION_END,*PDLOG_OPTION_END;

#endif /* CPU_BIGEND */

/*[NSV802]ﾃﾞｰﾀﾛｸﾞ改善 >>*/
/*関数定義*/
/*TrendDrawUtil.cpp*/
int DTL_PNLConvBin2Bcd(WORD *wData,short nSign,short nFlag);
int DTL_PNLConvDBin2Bcd(ULONG *ulData,short nSign,short nFlag);
BOOL	IsGraph4StopLogOpt(void	*pHandle);
BOOL	IsMarkLogData(PPANEL_DLOG_ITEM_RUN	pItemR, long lLogCnt);
BOOL	IsMarkCsvLogData(DLOG_CSV* pDlog, long lLogCnt);
BOOL	IsInvalidCsvLogData(DLOG_CSV* pDlog, long lLogCnt);
long TimeAxisGraphScaleSeekSeconds(
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR,
									PARTS_STRUCT_RUN		*pMem
									);
long	GetLogSamplingTime(
							PPANEL_DLOG_ITEM		pItem,
							PPANEL_DLOG_ITEM_RUN	pItemR
							);
WORD	GetTimeAxisScaleDivision(
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR,
									long					lTimeScale
									);
short GetSecFormat4StopLogOpt(
								WORD				wTimeFormat,
								time_t				tmOld,
								time_t				tmTime,
								TCHAR *				pSpend
								);
short	GetOffsetDateTime(
								BOOL					bMustCheckRing,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long					lDispHead,
								long					lSearchEnd,
								long					lDispTime,
								long					lDivision,
								time_t					*ptmOffset
							);
long	GetEffectiveLogDataCount(
									BOOL					bMustCheckRing,
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR,
									long					lSearchStart,
									long					lSearchEnd
								);
BOOL	GetEffectiveLogDataPos(
								long					lPos,
								long					lEffectiveCnt,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long *					plResultPos
								);
BOOL	GetEffectiveLogDataPosUpper(
									long					lPos,
									long					lEffectiveCnt,
									long					lMaxPos,
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR,
									long *					plResultPos
									);
BOOL	GetLogDataPosByDateTime(
								long					lPos,
								time_t					tmSearch,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long *					plResultPos
								);
long	GetEffectiveLogDataCountFromCsv(
										DLOG_CSV *	pDlog,
										long		lSearchStart,
										long		lSearchEnd
										);
BOOL	GetEffectiveLogDataPosFromCsv(
										long					lPos,
										long					lEffectiveCnt,
										DLOG_CSV *				pDlog,
										long *					plResultPos
										);
BOOL	GetEffectiveLogDataPosUpperFromCsv(
											long					lPos,
											long					lEffectiveCnt,
											long					lMaxPos,
											DLOG_CSV *				pDlog,
											long *					plResultPos
											);
BOOL	GetLogDataPosByDateTimeFromCsv(
										long					lPos,
										time_t					tmSearch,
										DLOG_CSV *				pDlog,
										long *					plResultPos
										);
long	GetNewEffectiveLogDataPos(
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR
									);
long	GetOldEffectiveLogDataPos(
									long					lMaxPos,
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR
									);
void NotificationCursorValue(
							void					*pHandle,
							PARTS_STRUCT_RUN		*pMem,
							PPANEL_DLOG_ITEM		pItem,
							PPANEL_DLOG_ITEM_RUN	pItemR,
							time_t					tmCursor,
							WORD					wtkCursor,
							long					nIndex
							);
/*GetTrendDrawTime4StopLogOpt.cpp*/
long	GetTrendDrawTime4StopLogOpt(					/*ﾃﾞｰﾀﾛｸﾞ時間情報取得*/
									void					*pHandle,
									PARTS_STRUCT_RUN		*pMem,
									long					*plDispTime,
									long					*plLogTime,
									BOOL					*bMustCheckRing,
									PPANEL_DLOG_ITEM		pItem,
									PPANEL_DLOG_ITEM_RUN	pItemR,
									BOOL					bSPU
									);
/*DrawTrendTime4StopLogOpt.cpp*/
long	DrawTrendTime4StopLogOpt(						/*ﾃﾞｰﾀﾛｸﾞ日時描画*/
									void				*pHandle,
									void				*lParam,
									AGSWINDOW_SYS		*agsGS,
									PARTS_STRUCT_RUN	*pMem,
									RECT				*prBox,
									long				lDispHead,
									long				lDispTime,
									BOOL				bMustCheckRing
									);
/*DrawTrendGraph4StopLogOpt.cpp*/
void DrawTrendGraph4StopLogOpt(							/*ﾃﾞｰﾀﾛｸﾞｸﾞﾗﾌ描画*/
								void					*pHandle,
								AGSWINDOW_SYS			*agsGS,
								PARTS_STRUCT_RUN		*pMem,
								RECT					*prBox,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long					lDispHead,
								long					lDispTime,
								BOOL					bMustCheckRing
								);
/*GetTrendCursorScroll4StopLogOpt.cpp*/
BOOL GetTrendCursorScroll4StopLogOpt(
										void				*pHandle,
										PARTS_STRUCT_RUN	*pMem,
										RECT				*prBox,
										int					nType,
										long				lPos
										);
/*DrawTrendCursor4StopLogOpt.cpp*/
void DrawTrendCursor4StopLogOpt(
								void				*pHandle,
								void				*lParam,
								AGSWINDOW_SYS		*agsGS,
								PARTS_STRUCT_RUN	*pMem,
								RECT				*prBox,
								PPANEL_DLOG_ITEM	pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long				lDispHead,
								long				lDispTime,
								BOOL				bMustCheckRing
								);
/*DrawCsvGraph4StopLogOpt.cpp*/
void DrawCsvGraph4StopLogOpt(
								void				*pHandle,
								AGSWINDOW_SYS		*agsGS,
								PARTS_STRUCT_RUN	*pMem,
								RECT				*prBox,
								PPANEL_DLOG_ITEM	pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long				lDispTime
								);
/*DrawTrendScroll4StopLogOpt.cpp*/
BOOL DrawTrendScroll4StopLogOpt(
								void					*pHandle,
								void					*lParam,
								AGSWINDOW_SYS			*agsGS,
								PARTS_STRUCT_RUN		*pMem,
								RECT					*prInside,
								RECT					*prBox,
								long					lDispTime,
								long					lLogTime,
								PPANEL_DLOG_ITEM		pItem,
								PPANEL_DLOG_ITEM_RUN	pItemR,
								long					lDispHead,
								BOOL					bMustCheckRing
								);

/*[NSV802]ﾃﾞｰﾀﾛｸﾞ改善 <<*/

#pragma pack()

#endif	//__ILC_INTAPANEL_STRUCTDATALOG_H__
