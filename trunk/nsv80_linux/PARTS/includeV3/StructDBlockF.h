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

#define MAC_NUM 3	//ﾏｸﾛの種類

//  機能部品構造体(BLD用)
typedef struct _PARTS_STRUCT_VER3 {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	short nBlockNo;								//           データブロック番号(0～)
	short nBlockFieldNo;						//           フィールド番号(0～)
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
    unsigned short bWrCheck		:1;             //[書込確認]:書込確認ﾀﾞｲｱﾛｸﾞ表示有無 
	unsigned short bNotice		:1;				//           書込み通知有無(0:なし 1:あり)
	unsigned short bLog			:1;				//           操作ﾛｸﾞ履歴有無(0:なし 1:あり)	
    unsigned short xxx5         :13;			//           予約(0固定)
	WORD wMsgID;								//           書込確認メッセージID
    ADDRESS_NUM addressNotice;                  //           書込み通知ｱﾄﾞﾚｽ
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
	short nBlockNo;								//           データブロック番号(0～)
	short nBlockFieldNo;						//           フィールド番号(0～)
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
    unsigned short bWrCheck		:1;             //[書込確認]:書込確認ﾀﾞｲｱﾛｸﾞ表示有無 
	unsigned short bNotice		:1;				//           書込み通知有無(0:なし 1:あり)
	unsigned short bLog			:1;				//           操作ﾛｸﾞ履歴有無(0:なし 1:あり)	
    unsigned short xxx5         :13;			//           予約(0固定)
	WORD wMsgID;								//           書込確認メッセージID
    ADDRESS_NUM addressNotice;                  //           書込み通知ｱﾄﾞﾚｽ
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

#ifdef PANEL_RUN 
//  機能部品構造体(RUN用)
typedef struct _PARTS_STRUCT_RUN {
    //  ﾋﾞﾙﾀﾞの情報↓
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	short nBlockNo;								//           データブロック番号(0～)
	short nBlockFieldNo;						//           フィールド番号(0～)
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
    unsigned short bWrCheck		:1;             //[書込確認]:書込確認ﾀﾞｲｱﾛｸﾞ表示有無 
	unsigned short bNotice		:1;				//           書込み通知有無(0:なし 1:あり)
	unsigned short bLog			:1;				//           操作ﾛｸﾞ履歴有無(0:なし 1:あり)	
    unsigned short xxx5         :13;			//           予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx5         :13;			//           予約(0固定)
	unsigned short bLog			:1;				//           操作ﾛｸﾞ履歴有無(0:なし 1:あり)	
	unsigned short bNotice		:1;				//           書込み通知有無(0:なし 1:あり)
    unsigned short bWrCheck		:1;             //[書込確認]:書込確認ﾀﾞｲｱﾛｸﾞ表示有無 
#endif /* CPU_BIGEND */
	WORD wMsgID;								//           書込確認メッセージID
    ADDRESS_NUM addressNotice;                  //           書込み通知ｱﾄﾞﾚｽ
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
	PPANEL_DBLOCK_FILE pFile;			/* data block data */	
	PPANEL_DBLOCK_SET pField;			/* field data */
	PPANEL_DBLOCK_FIELD_RUN pRun;		/* run data */
	NUM_NUM_RUN numrUnit;				/*  [数値]   単位データ用	*/
    NUM_NUM_RUN numrUVal;               /*           上限値			*/
    NUM_NUM_RUN numrLVal;               /*           下限値			*/
    NUM_NUM_RUN numrBackCol;					//           背景色指定アドレス
    NUM_NUM_RUN numrCol;						//           文字色間接指定
    NUM_NUM_RUN numrFlicker;					//           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    NUM_NUM_RUN numrNotice;                     //           書込み通知ｱﾄﾞﾚｽ
    NUM_NUM_RUN numrCtrlInput;					//[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    NUM_NUM_RUN numrCtrlDisp;					//           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	NUM_NUM_RUN numrCtrlValid;					//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    unsigned short nChanged:1;	                //  
    unsigned short nOverlap:1;	                //  
    unsigned short nDisp:1;						//  
    unsigned short nBlink:1;	                //
	unsigned short nState:1;
	unsigned short nNotDisped:1;				//  1:表示されなかった 0:表示された
	unsigned short nChangeFactor:2;				
	unsigned short zzz:8;
	short *nFontNum;
	long lPrevRecord;							// 前回の表示レコード位置
	long lPrevRecordCnt;						// 前回の表示レコード数 2000.2.7
	union {
		long lData;
		double dData;
		void *pData;
	} vBuf;										// 現在のデータ
    //  RUNの情報↑
} PARTS_STRUCT_RUN, *PPARTS_STRUCT_RUN;

/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_DBLOCKF_END {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	short nBlockNo;								//           データブロック番号(0～)
	short nBlockFieldNo;						//           フィールド番号(0～)
	short	nBitFld1;
    BYTE nBackCol1;		                        //           背景色直接指定
    ADDRESS_NUM addressBackCol;					//           背景色指定アドレス
	short	nBitFld2;
    PPANEL_CAPTION2 pCaption;                   //           文字属性情報のポインタ 
    ADDRESS_NUM addressCol;                     //           文字色間接指定
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
	short	nBitFld3;
	WORD wMsgID;								//           書込確認メッセージID
    ADDRESS_NUM addressNotice;                  //           書込み通知ｱﾄﾞﾚｽ
	short	nBitFld4;
	short	nBitFld5;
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
} PANEL_DBLOCKF_END, *PPANEL_DBLOCKF_END;

#endif /* PANEL_RUN */

#pragma pack()
