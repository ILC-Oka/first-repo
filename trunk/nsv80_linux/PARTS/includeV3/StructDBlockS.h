#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#ifdef _UNICODE
#define CHAR_SIZE 1	//UNICODE
#else
#define CHAR_SIZE 2	//MBCS
#endif

#pragma pack(1)

#define MY_PARTS_VERSION	301
#define MY_FILE_VERSION		301

#define MAC_NUM 1	//ﾏｸﾛの種類

#define		UPARROW				0
#define		DOWNARROW			1
#define		DOUBLEUPARROW		2
#define		DOUBLEDOWNARROW		3
#define		SCROLL				4
#define		ARROW_COLOR			0			// 矢印の表示色
#define		FILL_PATTERN		0			// 塗込みパーターン（全般）
#define		BLANK_PATTERN		-1			// 塗込みパーターン（全般）

//  機能部品構造体(BLD用)
typedef struct _PARTS_STRUCT_VER3 {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	short nBlockNo;								//           データブロック番号
    unsigned short bSelBarCol   :1;             //[選択ﾊﾞｰ] :選択ﾊﾞｰ表示有無
    unsigned short bWrRecNo     :1;				//           選択ﾚｺｰﾄﾞ番号をアドレスに格納
    unsigned short bWrRecStr    :1;				//           選択ﾚｺｰﾄﾞ名をアドレスに格納
    unsigned short xxx10        :14;			//           予約(0固定)
    BYTE nSelBarCol;		                    //           選択ﾊﾞｰ色
    ADDRESS_NUM addressWrRecNo;					//           ﾚｺｰﾄﾞ番号書込アドレス
    ADDRESS_NUM addressWrRecStr;				//           ﾚｺｰﾄﾞ名書込アドレス
	unsigned short nDispScroll:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nOneLineScroll:1;			//           1=1行スクロールボタン有無
	unsigned short nMultiLineScroll:1;			//           1=指定行スクロールボタン有無
	unsigned short nScrollType:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
    unsigned short xxx8         :1;				//           予約(0固定)
	unsigned short nBarWidth:8;					//           ボタン横サイズ
	unsigned short nButtonHeight:8;				//           ボタン縦サイズ
	WORD wScrollSize;							//           スクロール指定行数
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
    unsigned short xxx2         :15;			//           予約(0固定)
    BYTE nBackCol1;		                        //           背景色直接指定
    ADDRESS_NUM addressBackCol;					//           背景色指定アドレス
    unsigned short nLang		:5;             //[文字属性]:銘板数
    unsigned short bIndirectFCol:1;	            //           文字色間接指定有無
    unsigned short xxx3         :10;			//           予約(0固定)
    PPANEL_CAPTION2 pCaption;                   //           文字属性情報のポインタ 
    ADDRESS_NUM addressCol;                     //           文字色間接指定
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    unsigned short nPassword	:5;             //[ﾊﾟｽﾜｰﾄﾞ] :パスワード番号
    unsigned short xxx6         :11;            //           予約(0固定)
    unsigned short nOutline     :1;             //[周辺枠]  :枠の縁取り有無
    unsigned short nOutlineSize :6;             //           枠の太さ
    unsigned short xxx7         :9;             //           予約(0固定)
    BYTE bOutlineCol[3];                        //           周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
    ADDRESS_NUM addressCtrlInput;               //[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	IPSS_MACRO dMacro[MAC_NUM][2];				//[ﾏｸﾛ]     :[0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
	short sUseFlag[MAC_NUM];					//           有効無効フラグ

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
} PARTS_STRUCT_VER3, *PPARTS_STRUCT_VER3;

//  機能部品構造体(BLD用)
typedef struct _PARTS_STRUCT {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	short nBlockNo;								//           データブロック番号
    unsigned short bSelBarCol   :1;             //[選択ﾊﾞｰ] :選択ﾊﾞｰ表示有無
    unsigned short bWrRecNo     :1;				//           選択ﾚｺｰﾄﾞ番号をアドレスに格納
    unsigned short bWrRecStr    :1;				//           選択ﾚｺｰﾄﾞ名をアドレスに格納
    unsigned short xxx10        :14;			//           予約(0固定)
    BYTE nSelBarCol;		                    //           選択ﾊﾞｰ色
    ADDRESS_NUM addressWrRecNo;					//           ﾚｺｰﾄﾞ番号書込アドレス
    ADDRESS_NUM addressWrRecStr;				//           ﾚｺｰﾄﾞ名書込アドレス
	unsigned short nDispScroll:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nOneLineScroll:1;			//           1=1行スクロールボタン有無
	unsigned short nMultiLineScroll:1;			//           1=指定行スクロールボタン有無
	unsigned short nScrollType:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
    unsigned short xxx8         :1;				//           予約(0固定)
	unsigned short nBarWidth:8;					//           ボタン横サイズ
	unsigned short nButtonHeight:8;				//           ボタン縦サイズ
	WORD wScrollSize;							//           スクロール指定行数
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
    unsigned short xxx2         :15;			//           予約(0固定)
    BYTE nBackCol1;		                        //           背景色直接指定
    ADDRESS_NUM addressBackCol;					//           背景色指定アドレス
    unsigned short nLang		:5;             //[文字属性]:銘板数
    unsigned short bIndirectFCol:1;	            //           文字色間接指定有無
    unsigned short xxx3         :10;			//           予約(0固定)
    PPANEL_CAPTION2 pCaption;                   //           文字属性情報のポインタ 
    ADDRESS_NUM addressCol;                     //           文字色間接指定
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    unsigned short nPassword	:5;             //[ﾊﾟｽﾜｰﾄﾞ] :パスワード番号
    unsigned short xxx6         :11;            //           予約(0固定)
    unsigned short nOutline     :1;             //[周辺枠]  :枠の縁取り有無
    unsigned short nOutlineSize :6;             //           枠の太さ
    unsigned short xxx7         :9;             //           予約(0固定)
    BYTE bOutlineCol[3];                        //           周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
    ADDRESS_NUM addressCtrlInput;               //[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	IPSS_MACRO dMacro[MAC_NUM][2];				//[ﾏｸﾛ]     :[0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
	short sUseFlag[MAC_NUM];					//           有効無効フラグ

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
//	2000/2/23追加
	ADDRESS_NUM addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
//	2000/2/23 END
} PARTS_STRUCT, *PPARTS_STRUCT;

//  機能部品構造体(RUN用)
typedef struct _PARTS_STRUCT_RUN {
    //  ﾋﾞﾙﾀﾞの情報↓
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	short nBlockNo;								//           データブロック番号
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short bSelBarCol   :1;             //[選択ﾊﾞｰ] :選択ﾊﾞｰ表示有無
    unsigned short bWrRecNo     :1;				//           選択ﾚｺｰﾄﾞ番号をアドレスに格納
    unsigned short bWrRecStr    :1;				//           選択ﾚｺｰﾄﾞ名をアドレスに格納
    unsigned short xxx10        :14;			//           予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx10dmy1:13;
    unsigned short bWrRecStr    :1;				//           選択ﾚｺｰﾄﾞ名をアドレスに格納
    unsigned short bWrRecNo     :1;				//           選択ﾚｺｰﾄﾞ番号をアドレスに格納
    unsigned short bSelBarCol   :1;             //[選択ﾊﾞｰ] :選択ﾊﾞｰ表示有無
    unsigned short xxx10dmy2:2;
    unsigned short xxx10        :14;			//           予約(0固定)
#endif /* CPU_BIGEND */
    BYTE nSelBarCol;		                    //           選択ﾊﾞｰ色
    ADDRESS_NUM addressWrRecNo;					//           ﾚｺｰﾄﾞ番号書込アドレス
    ADDRESS_NUM addressWrRecStr;				//           ﾚｺｰﾄﾞ名書込アドレス
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nDispScroll:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nOneLineScroll:1;			//           1=1行スクロールボタン有無
	unsigned short nMultiLineScroll:1;			//           1=指定行スクロールボタン有無
	unsigned short nScrollType:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
    unsigned short xxx8         :1;				//           予約(0固定)
	unsigned short nBarWidth:8;					//           ボタン横サイズ
	unsigned short nButtonHeight:8;				//           ボタン縦サイズ
#else /* SH系 (上位から)*/
	unsigned short nBarWidth:8;					//           ボタン横サイズ
    unsigned short xxx8         :1;				//           予約(0固定)
	unsigned short nScrollType:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
	unsigned short nMultiLineScroll:1;			//           1=指定行スクロールボタン有無
	unsigned short nOneLineScroll:1;			//           1=1行スクロールボタン有無
	unsigned short nDispScroll:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nDmyBit1:8;
	unsigned short nButtonHeight:8;				//           ボタン縦サイズ
#endif /* CPU_BIGEND */
	WORD wScrollSize;							//           スクロール指定行数
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
    unsigned short xxx2         :15;			//           予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx2         :15;			//           予約(0固定)
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
#endif /* CPU_BIGEND */
    BYTE nBackCol1;		                        //           背景色直接指定
    ADDRESS_NUM addressBackCol;					//           背景色指定アドレス
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nLang		:5;             //[文字属性]:銘板数
    unsigned short bIndirectFCol:1;	            //           文字色間接指定有無
    unsigned short xxx3         :10;			//           予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx3         :10;			//           予約(0固定)
    unsigned short bIndirectFCol:1;	            //           文字色間接指定有無
    unsigned short nLang		:5;             //[文字属性]:銘板数
#endif /* CPU_BIGEND */
    PPANEL_CAPTION2 pCaption;                   //           文字属性情報のポインタ 
    ADDRESS_NUM addressCol;                     //           文字色間接指定
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nPassword	:5;             //[ﾊﾟｽﾜｰﾄﾞ] :パスワード番号
    unsigned short xxx6         :11;            //           予約(0固定)
    unsigned short nOutline     :1;             //[周辺枠]  :枠の縁取り有無
    unsigned short nOutlineSize :6;             //           枠の太さ
    unsigned short xxx7         :9;             //           予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx6         :11;            //           予約(0固定)
    unsigned short nPassword	:5;             //[ﾊﾟｽﾜｰﾄﾞ] :パスワード番号
    unsigned short xxx7         :9;             //           予約(0固定)
    unsigned short nOutlineSize :6;             //           枠の太さ
    unsigned short nOutline     :1;             //[周辺枠]  :枠の縁取り有無
#endif /* CPU_BIGEND */
    BYTE bOutlineCol[3];                        //           周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
    ADDRESS_NUM addressCtrlInput;               //[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	IPSS_MACRO dMacro[MAC_NUM][2];				//[ﾏｸﾛ]     :[0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
	short sUseFlag[MAC_NUM];					//           有効無効フラグ

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
//	2000/2/23追加
	ADDRESS_NUM addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
//	2000/2/23 END
    //  ﾋﾞﾙﾀﾞの情報↑

    //  RUNの情報↓
    NUM_NUM_RUN numrWrRecNo;					//           ﾚｺｰﾄﾞ番号書込アドレス
    NUM_NUM_RUN numrWrRecStr;					//           ﾚｺｰﾄﾞ名書込アドレス
    NUM_NUM_RUN numrBackCol;					//           背景色指定アドレス
    NUM_NUM_RUN numrCol;						//           文字色間接指定
    NUM_NUM_RUN numrFlicker;					//           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    NUM_NUM_RUN numrCtrlInput;					//[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    NUM_NUM_RUN numrCtrlDisp;					//           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	NUM_NUM_RUN numrCtrlValid;					//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    unsigned short nChanged:1;	                //  
    unsigned short nOverlap:1;	                //  
    unsigned short nDisp:1;						//  
    unsigned short nBlink:1;	                //
	unsigned short nState:1;
	unsigned short nInit:1;
	unsigned short nDrawInside:1;				// 00.7.1 枠内のみ表示するフラグ
	unsigned short zzz:9;
	short *nFontNum;
	long nTop;									// 表示先頭位置
	long lPrevRecord;							// 前回の表示レコード位置
	long lPrevRecordCnt;						// 前回の表示レコード数 2000.2.7
	WORD wMaxLen;								// 1行の長さ
	WORD wDispLines;							// 表示行数
    //  RUNの情報↑
} PARTS_STRUCT_RUN, *PPARTS_STRUCT_RUN;

/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_DBLOCKS_END {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	short nBlockNo;								//           データブロック番号
	short	nBitFld1;
	short	nBitFldDmy;
    BYTE nSelBarCol;		                    //           選択ﾊﾞｰ色
    ADDRESS_NUM addressWrRecNo;					//           ﾚｺｰﾄﾞ番号書込アドレス
    ADDRESS_NUM addressWrRecStr;				//           ﾚｺｰﾄﾞ名書込アドレス
	short	nBitFld2;
	short	nBitFld3;
	WORD wScrollSize;							//           スクロール指定行数
	short	nBitFld4;
    BYTE nBackCol1;		                        //           背景色直接指定
    ADDRESS_NUM addressBackCol;					//           背景色指定アドレス
	short	nBitFld5;
    PPANEL_CAPTION2 pCaption;                   //           文字属性情報のポインタ 
    ADDRESS_NUM addressCol;                     //           文字色間接指定
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
	short	nBitFld6;
	short	nBitFld7;
    BYTE bOutlineCol[3];                        //           周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
    ADDRESS_NUM addressCtrlInput;               //[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	IPSS_MACRO dMacro[MAC_NUM][2];				//[ﾏｸﾛ]     :[0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
	short sUseFlag[MAC_NUM];					//           有効無効フラグ

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
//	2000/2/23追加
	ADDRESS_NUM addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
//	2000/2/23 END
} PANEL_DBLOCKS_END, *PPANEL_DBLOCKS_END;

#pragma pack()
