#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#ifdef _UNICODE
#define CHAR_SIZE 1	//UNICODE
#else
#define CHAR_SIZE 2	//MBCS
#endif

#pragma pack(2)

#if 0
#define NUM_CMB_SEL_INT				0			// 符号付きﾜｰﾄﾞ
#define NUM_CMB_SEL_UINT			1			// 符号なしﾜｰﾄﾞ
#define NUM_CMB_SEL_DINT			2			// 符号付き2ﾜｰﾄﾞ
#define NUM_CMB_SEL_UDINT			3			// 符号なし2ﾜｰﾄﾞ
#define NUM_CMB_SEL_BCD1			4			// BCD
#define NUM_CMB_SEL_BCD2			5			// BCD2ﾜｰﾄﾞ
#define NUM_CMB_SEL_BCD1S1			6			// 符号付きBCD(F)
#define NUM_CMB_SEL_BCD2S1			7			// 符号付きBCD2ﾜｰﾄﾞ(F)
#define NUM_CMB_SEL_BCD1S2			8			// 符号付きBCD(1)
#define NUM_CMB_SEL_BCD2S2			9			// 符号付きBCD2ﾜｰﾄﾞ(1)
#define NUM_CMB_SEL_REAL			10			// 実数
#endif
//  ==== 数値動画数値サイズタイプ ====
#define NUM_SIZE_SHORT				0			//  １ワード
#define NUM_SIZE_LONG				1			//  ２ワード
#define NUM_SIZE_FLOAT				2			//  実数
#define NUM_SIZE_BCD_SHORT			3			//  ＢＣＤ１ワード
#define NUM_SIZE_BCD_LONG			4			//  ＢＣＤ２ワード
#define NUM_SIZE_OB_SHORT			5			//  OCT/BIN １ワード
#define NUM_SIZE_OB_LONG			6			//  OCT/BIN ２ワード
#define NUM_SIZE_MAX NUM_SIZE_BCD_LONG			//  

//  ==== 基数タイプ ====
#define CARDINAL_10					0			//  10進数 
#define CARDINAL_16					1			//  16進数 
#define CARDINAL_2					2			//  2進数(Ver3) 注)構造体には格納しない
#define CARDINAL_8					3			//  8進数(Ver3) 注)構造体には格納しない
#define CARDINAL_MAX	CARDINAL_8				//  最大 

#define MY_PARTS_VERSION	301
#define MY_FILE_VERSION		301

//  機能部品構造体(BLD用)
typedef struct _PARTS_STRUCT_VER3 {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	unsigned short nCardinal	:4;				//           基数(0:10進 1:16進  (nType=5,6の時 0:OCT 1:BIN))
	unsigned short nInt			:4;				//           整数部桁数
	unsigned short nDec			:4;				//           小数部桁数
	unsigned short nSign		:1;				//           符号有無(0:無し 1:付き)
	unsigned short nType		:3;				//           数値の型(0:Short,1:Long,2:Float,3:BCD(2bytes),4:BCD(4bytes))
												//                   (5:OCT/BIN(short) 6:OCT/BIN(long))
	unsigned short nUnit		:1;				//           1:単位とスケールＮｏをアドレス間接指定する
	unsigned short nUnitCheck	:1;				//           1:上下限範囲はスケール変換後の値に対して実施
	unsigned short nKetaMask	:1;				//           指定桁以上無視する(1:無視する)
	unsigned short nZeroSuppress:1;				//           1:0を桁数までつける
	unsigned short nDataType	:5;				//           格納形式(RUNでは使用しなくてOK)
	unsigned short nBtnPos		:1;				//           ＋/－位置(0:－上＋下、1:＋上－下)
	unsigned short nIndirectInput	:1;			//			 Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//			 Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short xxx1         :4;				//           予約(0固定)
	WORD wUnitNo;								//           単位とスケールＮｏ
	ADDRESS_NUM addressData;					//           表示データ用 
	ADDRESS_NUM addressUnit;					//           単位データ用 
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
    unsigned short xxx2         :15;			//           予約(0固定)
    BYTE nBackCol;		                        //           背景色直接指定
    ADDRESS_NUM addressBackCol;                 //           背景色間接指定
    unsigned short nLang		:5;             //[文字属性]:銘板数
    unsigned short bIndirectFCol:1;	            //           文字色間接指定有無
    unsigned short xxx3         :10;			//           予約(0固定)
    PPANEL_CAPTION2 pCaption;                   //           文字属性情報のポインタ 
    ADDRESS_NUM addressCol;                     //           文字色間接指定
	unsigned short nUwrap		:1;				//[上下限]  :上限値折り返し有無
	unsigned short nLwrap		:1;				//           下限値折り返し有無
    unsigned short xxx4         :14;			//           予約(0固定)
    ADDRESS_NUM addressUVal;                    //           上限値
    ADDRESS_NUM addressLVal;                    //           下限値
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    unsigned short bWrCheck		:1;             //[書込確認]:書込確認ﾀﾞｲｱﾛｸﾞ表示有無 
    unsigned short xxx5         :15;			//           予約(0固定)
	WORD wMsgID;								//           書込確認メッセージID
    unsigned short nPassword	:5;             //[ﾊﾟｽﾜｰﾄﾞ] :パスワード番号
    unsigned short xxx6         :11;            //           予約(0固定)
    unsigned short nOutline     :1;             //[周辺枠]  :枠の縁取り有無
    unsigned short nOutlineSize :6;             //           枠の太さ
    unsigned short xxx7         :9;             //           予約(0固定)
    BYTE bOutlineCol[3];                        //           周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
    ADDRESS_NUM addressCtrlInput;               //[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
//  WORD wKey;                                  //[ｷｰ割付]  :キー割付番号 

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
// VER3 -->
	ADDRESS_NUM addressNotice;					//  設定通知
	unsigned short nNotice			:1;			//  1:値確定時に指定アドレスをONする
	unsigned short nMacroBeforeWrite:1;			//  数値書込み前のマクロ有り無し
	unsigned short nMacroAfterWrite :1;			//  数値書込み後のマクロ有り無し
	unsigned short nMacroChange		:1;			//  値変化時のマクロ有り無し
	unsigned short nOpenPopup		:1;			//  1:Popup Windowを開く
	unsigned short zzz				:11;			//  予約（０固定）
	IPSS_MACRO dMacro[3][2];					//	[0][*] before write [1][*] after write [2][*] change  [*][0] Text [*][1] Obj
// VER3 <--
} PARTS_STRUCT_VER3, *PPARTS_STRUCT_VER3;

//  機能部品構造体(BLD用)
typedef struct _PARTS_STRUCT {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	unsigned short nCardinal	:4;				//           基数(0:10進 1:16進  (nType=5,6の時 0:OCT 1:BIN))
	unsigned short nInt			:4;				//           整数部桁数
	unsigned short nDec			:4;				//           小数部桁数
	unsigned short nSign		:1;				//           符号有無(0:無し 1:付き)
	unsigned short nType		:3;				//           数値の型(0:Short,1:Long,2:Float,3:BCD(2bytes),4:BCD(4bytes))
												//                   (5:OCT/BIN(short) 6:OCT/BIN(long))
	unsigned short nUnit		:1;				//           1:単位とスケールＮｏをアドレス間接指定する
	unsigned short nUnitCheck	:1;				//           1:上下限範囲はスケール変換後の値に対して実施
	unsigned short nKetaMask	:1;				//           指定桁以上無視する(1:無視する)
	unsigned short nZeroSuppress:1;				//           1:0を桁数までつける
	unsigned short nDataType	:5;				//           格納形式(RUNでは使用しなくてOK)
	unsigned short nBtnPos		:1;				//           ＋/－位置(0:－上＋下、1:＋上－下)
    unsigned short xxx1         :6;				//           予約(0固定)
	WORD wUnitNo;								//           単位とスケールＮｏ
	ADDRESS_NUM addressData;					//           表示データ用 
	ADDRESS_NUM addressUnit;					//           単位データ用 
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
    unsigned short xxx2         :15;			//           予約(0固定)
    BYTE nBackCol;		                        //           背景色直接指定
#ifdef _LINUX
	BYTE bDmy1;
#endif
    ADDRESS_NUM addressBackCol;                 //           背景色間接指定
    unsigned short nLang		:5;             //[文字属性]:銘板数
    unsigned short bIndirectFCol:1;	            //           文字色間接指定有無
    unsigned short xxx3         :10;			//           予約(0固定)
    PPANEL_CAPTION2 pCaption;                   //           文字属性情報のポインタ 
    ADDRESS_NUM addressCol;                     //           文字色間接指定
	unsigned short nUwrap		:1;				//[上下限]  :上限値折り返し有無
	unsigned short nLwrap		:1;				//           下限値折り返し有無
    unsigned short xxx4         :14;			//           予約(0固定)
    ADDRESS_NUM addressUVal;                    //           上限値
    ADDRESS_NUM addressLVal;                    //           下限値
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    unsigned short bWrCheck		:1;             //[書込確認]:書込確認ﾀﾞｲｱﾛｸﾞ表示有無 
    unsigned short xxx5         :15;			//           予約(0固定)
	WORD wMsgID;								//           書込確認メッセージID
    unsigned short nPassword	:5;             //[ﾊﾟｽﾜｰﾄﾞ] :パスワード番号
    unsigned short xxx6         :11;            //           予約(0固定)
    unsigned short nOutline     :1;             //[周辺枠]  :枠の縁取り有無
    unsigned short nOutlineSize :6;             //           枠の太さ
    unsigned short xxx7         :9;             //           予約(0固定)
    BYTE bOutlineCol[3];                        //           周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
#ifdef _LINUX
	BYTE bDmy2;
#endif
    ADDRESS_NUM addressCtrlInput;               //[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
//  WORD wKey;                                  //[ｷｰ割付]  :キー割付番号 

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
// VER3 -->
	ADDRESS_NUM addressNotice;					//  設定通知
	unsigned short nNotice			:1;			//  1:値確定時に指定アドレスをONする
	unsigned short nMacroBeforeWrite:1;			//  数値書込み前のマクロ有り無し
	unsigned short nMacroAfterWrite :1;			//  数値書込み後のマクロ有り無し
	unsigned short nMacroChange		:1;			//  値変化時のマクロ有り無し
	unsigned short nOpenPopup		:1;			//  1:Popup Windowを開く
	unsigned short zzz				:11;			//  予約（０固定）
	IPSS_MACRO dMacro[3][2];					//	[0][*] before write [1][*] after write [2][*] change  [*][0] Text [*][1] Obj
// VER3 <--
// VER3.01 -->
	ADDRESS_NUM	addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
// VER3.01 <--
} PARTS_STRUCT, *PPARTS_STRUCT;

//  機能部品構造体(RUN用)
typedef struct _PARTS_STRUCT_RUN {
    //  ﾋﾞﾙﾀﾞの情報↓
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nCardinal	:4;				//           基数(0:10進 1:16進  (nType=5,6の時 0:OCT 1:BIN))
	unsigned short nInt			:4;				//           整数部桁数
	unsigned short nDec			:4;				//           小数部桁数
	unsigned short nSign		:1;				//           符号有無(0:無し 1:付き)
	unsigned short nType		:3;				//           数値の型(0:Short,1:Long,2:Float,3:BCD(2bytes),4:BCD(4bytes))
												//                   (5:OCT/BIN(short) 6:OCT/BIN(long))
	unsigned short nUnit		:1;				//           1:単位とスケールＮｏをアドレス間接指定する
	unsigned short nUnitCheck	:1;				//           1:上下限範囲はスケール変換後の値に対して実施
	unsigned short nKetaMask	:1;				//           指定桁以上無視する(1:無視する)
	unsigned short nZeroSuppress:1;				//           1:0を桁数までつける
	unsigned short nDataType	:5;				//           格納形式(RUNでは使用しなくてOK)
	unsigned short nBtnPos		:1;				//           ＋/－位置(0:－上＋下、1:＋上－下)
	unsigned short nIndirectInput	:1;			//			 Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//			 Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short xxx1         :4;				//           予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short nType		:3;				//           数値の型(0:Short,1:Long,2:Float,3:BCD(2bytes),4:BCD(4bytes))
	unsigned short nSign		:1;				//           符号有無(0:無し 1:付き)
	unsigned short nDec			:4;				//           小数部桁数
	unsigned short nInt			:4;				//           整数部桁数
	unsigned short nCardinal	:4;				//           基数(0:10進 1:16進  (nType=5,6の時 0:OCT 1:BIN))
    unsigned short xxx1         :4;				//           予約(0固定)
	unsigned short nIndirectDisp	:1;			//			 Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//			 Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nBtnPos		:1;				//           ＋/－位置(0:－上＋下、1:＋上－下)
	unsigned short nDataType	:5;				//           格納形式(RUNでは使用しなくてOK)
	unsigned short nZeroSuppress:1;				//           1:0を桁数までつける
	unsigned short nKetaMask	:1;				//           指定桁以上無視する(1:無視する)
	unsigned short nUnitCheck	:1;				//           1:上下限範囲はスケール変換後の値に対して実施
	unsigned short nUnit		:1;				//           1:単位とスケールＮｏをアドレス間接指定する
#endif /* CPU_BIGEND */
	WORD wUnitNo;								//           単位とスケールＮｏ
	ADDRESS_NUM addressData;					//           表示データ用 
	ADDRESS_NUM addressUnit;					//           単位データ用 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
    unsigned short xxx2         :15;			//           予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx2         :15;			//           予約(0固定)
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
#endif /* CPU_BIGEND */
    BYTE nBackCol;		                        //           背景色直接指定
#ifdef _LINUX
	BYTE bDmy1;
#endif
    ADDRESS_NUM addressBackCol;                 //           背景色間接指定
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
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nUwrap		:1;				//[上下限]  :上限値折り返し有無
	unsigned short nLwrap		:1;				//           下限値折り返し有無
	unsigned short nLimitType	:1;				//           上下限値の種別(0:直値;1:現在値との差)[NS] 2014.09.18 入力上下限の改善対応
    unsigned short xxx4         :13;			//           予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx4         :13;			//           予約(0固定)
	unsigned short nLimitType	:1;				//           上下限値の種別(0:直値;1:現在値との差)[NS] 2014.09.18 入力上下限の改善対応
	unsigned short nLwrap		:1;				//           下限値折り返し有無
	unsigned short nUwrap		:1;				//[上下限]  :上限値折り返し有無
#endif /* CPU_BIGEND */
    ADDRESS_NUM addressUVal;                    //           上限値
    ADDRESS_NUM addressLVal;                    //           下限値
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short bWrCheck		:1;             //[書込確認]:書込確認ﾀﾞｲｱﾛｸﾞ表示有無 
    unsigned short xxx5         :15;			//           予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx5         :15;			//           予約(0固定)
    unsigned short bWrCheck		:1;             //[書込確認]:書込確認ﾀﾞｲｱﾛｸﾞ表示有無 
#endif /* CPU_BIGEND */
	WORD wMsgID;								//           書込確認メッセージID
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
#ifdef _LINUX
	BYTE bDmy2;
#endif
    ADDRESS_NUM addressCtrlInput;               //[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
//  WORD wKey;                                  //[ｷｰ割付]  :キー割付番号 

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
// VER3 -->
	ADDRESS_NUM addressNotice;					//  設定通知
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nNotice			:1;			//  1:値確定時に指定アドレスをONする
	unsigned short nMacroBeforeWrite:1;			//  数値書込み前のマクロ有り無し
	unsigned short nMacroAfterWrite :1;			//  数値書込み後のマクロ有り無し
	unsigned short nMacroChange		:1;			//  値変化時のマクロ有り無し
	unsigned short nOpenPopup		:1;			//  1:Popup Windowを開く
	unsigned short zzz				:11;			//  予約（０固定）
#else /* SH系 (上位から)*/
	unsigned short zzz				:11;			//  予約（０固定）
	unsigned short nOpenPopup		:1;			//  1:Popup Windowを開く
	unsigned short nMacroChange		:1;			//  値変化時のマクロ有り無し
	unsigned short nMacroAfterWrite :1;			//  数値書込み後のマクロ有り無し
	unsigned short nMacroBeforeWrite:1;			//  数値書込み前のマクロ有り無し
	unsigned short nNotice			:1;			//  1:値確定時に指定アドレスをONする
#endif /* CPU_BIGEND */
	IPSS_MACRO dMacro[3][2];					//	[0][*] before write [1][*] after write [2][*] change  [*][0] Text [*][1] Obj
// VER3 <--
// VER3.01 -->
	ADDRESS_NUM	addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
// VER3.01 <--
    //  ﾋﾞﾙﾀﾞの情報↑

    //  RUNの情報↓
    NUM_NUM_RUN numrData;	                    //  書込み用 
    NUM_NUM_RUN numrUnit; 	 				    //  色1用(間接指定でない場合は未使用)
    NUM_NUM_RUN numrBackCol; 	 				    //  色1用(間接指定でない場合は未使用)
    NUM_NUM_RUN numrCol; 	 				    //  色1用(間接指定でない場合は未使用)
    NUM_NUM_RUN numrUVal;		                //  上限値用 
    NUM_NUM_RUN numrLVal;		                //  下限値用 
    NUM_NUM_RUN numrFlicker; 	 				//  フリッカ開始ﾀｲﾐﾝｸﾞ
    NUM_NUM_RUN numrCtrlInput;					//  制御：入力可/不可 
    NUM_NUM_RUN numrCtrlDisp;					//  制御：表示/非表示 
	NUM_NUM_RUN	numrCtrlValid;					//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    NUM_NUM_RUN numrNotice;                     //  高度な設定 設定通知
    unsigned short nChanged:1;	                //  
	unsigned short nOverlap:2;					//	重なり描画	 0:他部品 1or2:自部品
												//    1=描画しない、2=重なり描画終了
    unsigned short nDisp:1;	                //  
    unsigned short nBlink:1;	                //  
	unsigned short nNotDisped:1;
	unsigned short nChangeFactor:1;
	unsigned short nDispAll:1;                  // 全体表示要求フラグ 2000.11.28
	unsigned short nSpare1:8;
	short *nFontNum;
	short nDigit;
    //  RUNの情報↑
} PARTS_STRUCT_RUN, *PPARTS_STRUCT_RUN;

/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_SUMROT_END {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	short	nBitFld1;
	short	nBitFld2;
	WORD wUnitNo;								//           単位とスケールＮｏ
	ADDRESS_NUM addressData;					//           表示データ用 
	ADDRESS_NUM addressUnit;					//           単位データ用 
	short	nBitFld3;
    BYTE nBackCol;		                        //           背景色直接指定
#ifdef _LINUX
	BYTE bDmy1;
#endif
    ADDRESS_NUM addressBackCol;                 //           背景色間接指定
	short	nBitFld4;
    PPANEL_CAPTION2 pCaption;                   //           文字属性情報のポインタ 
    ADDRESS_NUM addressCol;                     //           文字色間接指定
	short	nBitFld5;
    ADDRESS_NUM addressUVal;                    //           上限値
    ADDRESS_NUM addressLVal;                    //           下限値
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
	short	nBitFld6;
	WORD wMsgID;								//           書込確認メッセージID
	short	nBitFld7;
	short	nBitFld8;
    BYTE bOutlineCol[3];                        //           周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
#ifdef _LINUX
	BYTE bDmy2;
#endif
    ADDRESS_NUM addressCtrlInput;               //[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
//  WORD wKey;                                  //[ｷｰ割付]  :キー割付番号 

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
// VER3 -->
	ADDRESS_NUM addressNotice;					//  設定通知
	short	nBitFld9;
	IPSS_MACRO dMacro[3][2];					//	[0][*] before write [1][*] after write [2][*] change  [*][0] Text [*][1] Obj
// VER3 <--
// VER3.01 -->
	ADDRESS_NUM	addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
// VER3.01 <--
} PANEL_SUMROT_END, *PPANEL_SUMROT_END;

#pragma pack()
