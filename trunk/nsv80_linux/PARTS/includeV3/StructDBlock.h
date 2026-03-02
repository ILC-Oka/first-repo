#ifndef __STRUCT_DBLOCK_H
#define __STRUCT_DBLOCK_H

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

#define MAC_NUM 4	//ﾏｸﾛの種類

#define DBLOCK_FIELD_NAME_LEN	(32)		// 名前の文字列長
#define DBLOCK_FIELD_WIDTH		80			// 幅のデフォルト
#define		UPARROW				0
#define		DOWNARROW			1
#define		DOUBLEUPARROW		2
#define		DOUBLEDOWNARROW		3
#define		ARROW_COLOR			0			// 矢印の表示色
#define		FILL_PATTERN		0			// 塗込みパーターン（全般）
#define		BLANK_PATTERN		-1			// 塗込みパーターン（全般）
#define MAX_3DROWS				40			// 3D表示時の最大行数

//  ==== 基数タイプ ====
#define CARDINAL_10					0			//  10進数 
#define CARDINAL_16					1			//  16進数 
#define CARDINAL_2					2			//  2進数(Ver3) 注)構造体には格納しない
#define CARDINAL_8					3			//  8進数(Ver3) 注)構造体には格納しない
#define CARDINAL_MAX	CARDINAL_8				//  最大 

// フィールド情報構造体(BLD用)
//  銘板指定構造体(文字列あり) 
typedef struct _PANEL_CAPTION_FIELD {
    WORD nStrlen;                               //  フィールドタイトル文字列長 
	TCHAR pszCaption[(DBLOCK_FIELD_NAME_LEN + 1) * CHAR_SIZE];
    unsigned short nCaptionAlign;				//  タイトル位置
    unsigned short nCaptionWidth;				//  フィールド幅
    unsigned short nCaptionOffset;				//  フィールド表示オフセット
    PANEL_FONT font;                            //  フォント情報 
} PANEL_CAPTION_FIELD, *PPANEL_CAPTION_FIELD;

#if 1
typedef PANEL_CAPTION_FIELD DBLOCK_FIELD_ATTR, *PDBLOCK_FIELD_ATTR;
#else
typedef struct {
	TCHAR szFieldName[(DBLOCK_FIELD_NAME_LEN + 1) * CHAR_SIZE];
	int nAlign;
	int nWidth;
	int nOffset;
} DBLOCK_FIELD_ATTR, *PDBLOCK_FIELD_ATTR;
#endif

typedef struct {
	DBLOCK_FIELD_ATTR *normal;
	DBLOCK_FIELD_ATTR type3d[MAX_3DROWS];
} DBLOCK_FIELD_LANG, *PDBLOCK_FIELD_LANG;


//  機能部品構造体(BLD用)
typedef struct _PARTS_STRUCT_VER3 {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	unsigned short n3D			:1;				//           1=3Dﾀｲﾌﾟ
	unsigned short nDispRec		:7;				//           表示ﾚｺｰﾄﾞ数(1-40)
	unsigned short nIconLdCsv	:1;				//           ｱｲｺﾝ有無 CSVﾛｰﾄﾞ
	unsigned short nIconSvCsv	:1;				//                    CSVｾｰﾌﾞ
	unsigned short nIconWr		:1;				//                    通信ｱﾄﾞﾚｽ書き込み
	unsigned short nIconRd		:1;				//                    通信ｱﾄﾞﾚｽ読み込み
	unsigned short nIconAddRec	:1;				//                    ﾚｺｰﾄﾞ追加
	unsigned short nIconDelRec	:1;				//                    ﾚｺｰﾄﾞ削除
    unsigned short xxx1         :2;				//           予約(0固定)
	unsigned short nIconLdCsvMsg:1;				//           ｱｲｺﾝ有無 CSVﾛｰﾄﾞ確認
	unsigned short nIconSvCsvMsg:1;				//                    CSVｾｰﾌﾞ確認
	unsigned short nIconWrMsg	:1;				//                    通信ｱﾄﾞﾚｽ書き込み確認
	unsigned short nIconRdMsg	:1;				//                    通信ｱﾄﾞﾚｽ読み込み確認
	unsigned short nIconAddRecMsg:1;			//                    ﾚｺｰﾄﾞ追加確認
	unsigned short nIconDelRecMsg:1;			//                    ﾚｺｰﾄﾞ削除確認
    unsigned short xxx11        :2;				//           予約(0固定)
	unsigned short nBlockNo:8;					//           データブロック番号
	WORD nField;								//			 ﾌｨｰﾙﾄﾞ数
	WORD nFieldLf;								//           折り返しﾌｨｰﾙﾄﾞ数(1～DBLOCK_FIELD_MAX)

	unsigned short nDispScroll:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nOneLineScroll:1;			// (縦)      1=1行スクロールボタン有無
	unsigned short nMultiLineScroll:1;			//           1=指定行スクロールボタン有無
	unsigned short nScrollType:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
    unsigned short xxx8         :1;				//           予約(0固定)
	unsigned short nBarWidth:8;					//           ボタン横サイズ
	unsigned short nButtonHeight:8;				//           ボタン縦サイズ
	WORD wScrollSize;							//           スクロール指定行数

	unsigned short nDispScroll2:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nOneLineScroll2:1;			// (横)      1=1行スクロールボタン有無
	unsigned short nMultiLineScroll2:1;			//           1=指定行スクロールボタン有無
	unsigned short nScrollType2:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
    unsigned short xxx9         :1;				//           予約(0固定)
	unsigned short nBarWidth2:8;				//           ボタン横サイズ
	unsigned short nButtonHeight2:8;			//           ボタン縦サイズ
	WORD wScrollSize2;							//           スクロール指定行数

    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
    unsigned short xxx2         :15;			//           予約(0固定)
    BYTE nBackCol1;		                        //           色1直接指定
    BYTE nBackCol2;		                        //           色2直接指定
    BYTE nBackCol3;		                        //           色3直接指定
    BYTE nBackCol4;		                        //           色4直接指定
    BYTE nBackCol5;		                        //           色5直接指定
    BYTE nBackCol6;		                        //           空き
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
	
	// フィールド属性
	PPANEL_CAPTION_FIELD *ppFieldAttributes;
	PPANEL_CAPTION_FIELD *ppFieldAttributes3d;

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
} PARTS_STRUCT_VER3, *PPARTS_STRUCT_VER3;

typedef struct _PARTS_STRUCT {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	unsigned short n3D			:1;				//           1=3Dﾀｲﾌﾟ
	unsigned short nDispRec		:7;				//           表示ﾚｺｰﾄﾞ数(1-40)
	unsigned short nIconLdCsv	:1;				//           ｱｲｺﾝ有無 CSVﾛｰﾄﾞ
	unsigned short nIconSvCsv	:1;				//                    CSVｾｰﾌﾞ
	unsigned short nIconWr		:1;				//                    通信ｱﾄﾞﾚｽ書き込み
	unsigned short nIconRd		:1;				//                    通信ｱﾄﾞﾚｽ読み込み
	unsigned short nIconAddRec	:1;				//                    ﾚｺｰﾄﾞ追加
	unsigned short nIconDelRec	:1;				//                    ﾚｺｰﾄﾞ削除
    unsigned short xxx1         :2;				//           予約(0固定)
	unsigned short nIconLdCsvMsg:1;				//           ｱｲｺﾝ有無 CSVﾛｰﾄﾞ確認
	unsigned short nIconSvCsvMsg:1;				//                    CSVｾｰﾌﾞ確認
	unsigned short nIconWrMsg	:1;				//                    通信ｱﾄﾞﾚｽ書き込み確認
	unsigned short nIconRdMsg	:1;				//                    通信ｱﾄﾞﾚｽ読み込み確認
	unsigned short nIconAddRecMsg:1;			//                    ﾚｺｰﾄﾞ追加確認
	unsigned short nIconDelRecMsg:1;			//                    ﾚｺｰﾄﾞ削除確認
    unsigned short nIndirectInput	:1;			//			 Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//			 Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nBlockNo:8;					//           データブロック番号
	WORD nField;								//			 ﾌｨｰﾙﾄﾞ数
	WORD nFieldLf;								//           折り返しﾌｨｰﾙﾄﾞ数(1～DBLOCK_FIELD_MAX)

	unsigned short nDispScroll:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nOneLineScroll:1;			// (縦)      1=1行スクロールボタン有無
	unsigned short nMultiLineScroll:1;			//           1=指定行スクロールボタン有無
	unsigned short nScrollType:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
    unsigned short xxx8         :1;				//           予約(0固定)
	unsigned short nBarWidth:8;					//           ボタン横サイズ
	unsigned short nButtonHeight:8;				//           ボタン縦サイズ
	WORD wScrollSize;							//           スクロール指定行数

	unsigned short nDispScroll2:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nOneLineScroll2:1;			// (横)      1=1行スクロールボタン有無
	unsigned short nMultiLineScroll2:1;			//           1=指定行スクロールボタン有無
	unsigned short nScrollType2:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
    unsigned short xxx9         :1;				//           予約(0固定)
	unsigned short nBarWidth2:8;				//           ボタン横サイズ
	unsigned short nButtonHeight2:8;			//           ボタン縦サイズ
	WORD wScrollSize2;							//           スクロール指定行数

    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
    unsigned short xxx2         :15;			//           予約(0固定)
    BYTE nBackCol1;		                        //           色1直接指定
    BYTE nBackCol2;		                        //           色2直接指定
    BYTE nBackCol3;		                        //           色3直接指定
    BYTE nBackCol4;		                        //           色4直接指定
    BYTE nBackCol5;		                        //           色5直接指定
    BYTE nBackCol6;		                        //           空き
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
	
	// フィールド属性
	PPANEL_CAPTION_FIELD *ppFieldAttributes;
	PPANEL_CAPTION_FIELD *ppFieldAttributes3d;

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
	//2000/2/23
	ADDRESS_NUM addressCtrlValid;
	//2000/2/23
} PARTS_STRUCT, *PPARTS_STRUCT;

#ifdef PANEL_RUN
//  機能部品構造体(RUN用)
typedef struct _PARTS_STRUCT_RUN {
    //  ﾋﾞﾙﾀﾞの情報↓
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short n3D			:1;				//           1=3Dﾀｲﾌﾟ
	unsigned short nDispRec		:7;				//           表示ﾚｺｰﾄﾞ数(1-40)
	unsigned short nIconLdCsv	:1;				//           ｱｲｺﾝ有無 CSVﾛｰﾄﾞ
	unsigned short nIconSvCsv	:1;				//                    CSVｾｰﾌﾞ
	unsigned short nIconWr		:1;				//                    通信ｱﾄﾞﾚｽ書き込み
	unsigned short nIconRd		:1;				//                    通信ｱﾄﾞﾚｽ読み込み
	unsigned short nIconAddRec	:1;				//                    ﾚｺｰﾄﾞ追加
	unsigned short nIconDelRec	:1;				//                    ﾚｺｰﾄﾞ削除
    unsigned short xxx1         :2;				//           予約(0固定)
	unsigned short nIconLdCsvMsg:1;				//           ｱｲｺﾝ有無 CSVﾛｰﾄﾞ確認
	unsigned short nIconSvCsvMsg:1;				//                    CSVｾｰﾌﾞ確認
	unsigned short nIconWrMsg	:1;				//                    通信ｱﾄﾞﾚｽ書き込み確認
	unsigned short nIconRdMsg	:1;				//                    通信ｱﾄﾞﾚｽ読み込み確認
	unsigned short nIconAddRecMsg:1;			//                    ﾚｺｰﾄﾞ追加確認
	unsigned short nIconDelRecMsg:1;			//                    ﾚｺｰﾄﾞ削除確認
	unsigned short nIndirectInput	:1;			//			 Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//			 Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nBlockNo:8;					//           データブロック番号
#else /* SH系 (上位から)*/
    unsigned short xxx1         :2;				//           予約(0固定)
	unsigned short nIconDelRec	:1;				//                    ﾚｺｰﾄﾞ削除
	unsigned short nIconAddRec	:1;				//                    ﾚｺｰﾄﾞ追加
	unsigned short nIconRd		:1;				//                    通信ｱﾄﾞﾚｽ読み込み
	unsigned short nIconWr		:1;				//                    通信ｱﾄﾞﾚｽ書き込み
	unsigned short nIconSvCsv	:1;				//                    CSVｾｰﾌﾞ
	unsigned short nIconLdCsv	:1;				//           ｱｲｺﾝ有無 CSVﾛｰﾄﾞ
	unsigned short nDispRec		:7;				//           表示ﾚｺｰﾄﾞ数(1-40)
	unsigned short n3D			:1;				//           1=3Dﾀｲﾌﾟ
	unsigned short nBlockNo:8;					//           データブロック番号
	unsigned short nIndirectDisp	:1;			//			 Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//			 Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIconDelRecMsg:1;			//                    ﾚｺｰﾄﾞ削除確認
	unsigned short nIconAddRecMsg:1;			//                    ﾚｺｰﾄﾞ追加確認
	unsigned short nIconRdMsg	:1;				//                    通信ｱﾄﾞﾚｽ読み込み確認
	unsigned short nIconWrMsg	:1;				//                    通信ｱﾄﾞﾚｽ書き込み確認
	unsigned short nIconSvCsvMsg:1;				//                    CSVｾｰﾌﾞ確認
	unsigned short nIconLdCsvMsg:1;				//           ｱｲｺﾝ有無 CSVﾛｰﾄﾞ確認
#endif /* CPU_BIGEND */
	WORD nField;								//			 ﾌｨｰﾙﾄﾞ数
	WORD nFieldLf;								//           折り返しﾌｨｰﾙﾄﾞ数(1～DBLOCK_FIELD_MAX)

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nDispScroll:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nOneLineScroll:1;			// (縦)      1=1行スクロールボタン有無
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
	unsigned short nOneLineScroll:1;			// (縦)      1=1行スクロールボタン有無
	unsigned short nDispScroll:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nDmyBit1:8;
	unsigned short nButtonHeight:8;				//           ボタン縦サイズ
#endif /* CPU_BIGEND */
	WORD wScrollSize;							//           スクロール指定行数

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nDispScroll2:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nOneLineScroll2:1;			// (横)      1=1行スクロールボタン有無
	unsigned short nMultiLineScroll2:1;			//           1=指定行スクロールボタン有無
	unsigned short nScrollType2:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
    unsigned short xxx9         :1;				//           予約(0固定)
	unsigned short nBarWidth2:8;				//           ボタン横サイズ
	unsigned short nButtonHeight2:8;			//           ボタン縦サイズ
#else /* SH系 (上位から)*/
	unsigned short nBarWidth2:8;				//           ボタン横サイズ
    unsigned short xxx9         :1;				//           予約(0固定)
	unsigned short nScrollType2:4;				//           スクロール量タイプ(0:１ﾍﾟｰｼﾞ 1:半ﾍﾟｰｼﾞ 2:指定行)
	unsigned short nMultiLineScroll2:1;			//           1=指定行スクロールボタン有無
	unsigned short nOneLineScroll2:1;			// (横)      1=1行スクロールボタン有無
	unsigned short nDispScroll2:1;				//[ｽｸﾛｰﾙﾊﾞｰ]:1=スクロールバー有無
	unsigned short nDmyBit2:8;
	unsigned short nButtonHeight2:8;			//           ボタン縦サイズ
#endif /* CPU_BIGEND */
	WORD wScrollSize2;							//           スクロール指定行数

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
    unsigned short xxx2         :15;			//           予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx2         :15;			//           予約(0固定)
    unsigned short bBackCol		:1;             //[背景]    :背景の塗り潰し有無
#endif /* CPU_BIGEND */
    BYTE nBackCol1;		                        //           背景色直接指定
    BYTE nBackCol2;		                        //           背景色直接指定
    BYTE nBackCol3;		                        //           背景色直接指定
    BYTE nBackCol4;		                        //           背景色直接指定
    BYTE nBackCol5;		                        //           色5直接指定
    BYTE nBackCol6;		                        //           空き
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
	
	// フィールド属性
	PPANEL_CAPTION_FIELD *ppFieldAttributes;
	PPANEL_CAPTION_FIELD *ppFieldAttributes3d;

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
	//2000/2/23
	ADDRESS_NUM addressCtrlValid;
	//2000/2/23
    //  ﾋﾞﾙﾀﾞの情報↑

    //  RUNの情報↓
	PPANEL_DBLOCK_FILE pFile;			/* data block data */	
	PPANEL_DBLOCK_SET pField;			/* field data */
	PPANEL_DBLOCK_FIELD_RUN pRun;		/* run data */
    NUM_NUM_RUN numrCtrlInput;			/*  制御：入力可/不可  */
    NUM_NUM_RUN numrCtrlDisp;			/*  制御：表示/非表示  */
	NUM_NUM_RUN numrCtrlValid;			/*  制御：有効／無効  */
    NUM_NUM_RUN numrFlicker; 	 		/*  フリッカ開始ﾀｲﾐﾝｸﾞ */
	NUM_NUM_RUN *pnumrUnit;				/*  [数値]   単位データ用	*/
    NUM_NUM_RUN *pnumrUVal;             /*           上限値			*/
    NUM_NUM_RUN *pnumrLVal;             /*           下限値			*/
    NUM_NUM_RUN numrCol;                /*  高度な設定 文字色 */
    NUM_NUM_RUN numrNotice;             /*  高度な設定 設定通知 */
    unsigned short nChanged:1;	          
	unsigned short nOverlap:2;			//	重なり描画	 0:他部品 1or2:自部品
										//    1=描画しない、2=重なり描画終了
    unsigned short nDisp:1;				
    unsigned short nBlink:1;	          
	unsigned short nState:1;
	unsigned short nNotDisped:1;		/*  1:表示されなかった 0:表示された */
	unsigned short nChangeFactor:2;				
	unsigned short zzz:7;
	short *nFontNum;
	long lTop;							/* 表示先頭レコード */
	long lTopX;							/* 表示先頭列 */
	long lInpX;							/* 入力中の列 */
	long lInpY;							/* 入力中の行 */
	long lPrevRecord;					/* 前回の表示レコード位置 */
	long lPrevRecordCnt;				/* 前回の表示レコード数 */
	short nDispColumn;					/* 表示列数 */
	short nIndexWidth;					/* index no.の幅 */
#ifdef _LINUX
	unsigned short nStartInput	:1;		/* 数値入力開始フラグ  */
	unsigned short NS_Dmy		:15;	/* 予約				   */
	/* NSV2 入力中フィールドのみ描画する　2002.03.18 T.Shimizu */
	short nInputOn;						/* 入力中状態             */
	rect rInput;						/* 入力中フィールドサイズ */
#endif
    //  RUNの情報↑
} PARTS_STRUCT_RUN, *PPARTS_STRUCT_RUN;
#endif

/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_DBLOCKT_END {
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //[一般]    :コメント 
	short	nBitFld1;
	short	nBitFld2;
	WORD nField;								//			 ﾌｨｰﾙﾄﾞ数
	WORD nFieldLf;								//           折り返しﾌｨｰﾙﾄﾞ数(1～DBLOCK_FIELD_MAX)
	short	nBitFld3;
	short	nBitFld4;
	WORD wScrollSize;							//           スクロール指定行数
	short	nBitFld5;
	short	nBitFld6;
	WORD wScrollSize2;							//           スクロール指定行数
	short	nBitFld7;
    BYTE nBackCol1;		                        //           色1直接指定
    BYTE nBackCol2;		                        //           色2直接指定
    BYTE nBackCol3;		                        //           色3直接指定
    BYTE nBackCol4;		                        //           色4直接指定
    BYTE nBackCol5;		                        //           色5直接指定
    BYTE nBackCol6;		                        //           空き
	short	nBitFld8;
    PPANEL_CAPTION2 pCaption;                   //           文字属性情報のポインタ 
    ADDRESS_NUM addressCol;                     //           文字色間接指定
	WORD wFlickerIndex;							//[ﾌﾘｯｶ]    :フリッカ番号
    ADDRESS_NUM addressFlicker;                 //           フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
	short	nBitFld9;
	WORD wMsgID;								//           書込確認メッセージID
    ADDRESS_NUM addressNotice;                  //           書込み通知ｱﾄﾞﾚｽ
	short	nBitFld10;
	short	nBitFld11;
    BYTE bOutlineCol[3];                        //           周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
    ADDRESS_NUM addressCtrlInput;               //[制御ﾌﾗｸﾞ]:制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //           制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	IPSS_MACRO dMacro[MAC_NUM][2];				//[ﾏｸﾛ]     :[0][*] ON  [1][*] OFF  [*][0] Text [*][1] Obj
	short sUseFlag[MAC_NUM];					//           有効無効フラグ
	
	// フィールド属性
	PPANEL_CAPTION_FIELD *ppFieldAttributes;
	PPANEL_CAPTION_FIELD *ppFieldAttributes3d;

	//高度な設定
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //[ﾕｰｻﾞ関数]:ライブラリ名 
    DWORD dwUserDataSize;									//           ユーザデータサイズ
    void *pvUserData;									    //           ユーザデータポインタ
	//2000/2/23
	ADDRESS_NUM addressCtrlValid;
	//2000/2/23
} PANEL_DBLOCKT_END, *PPANEL_DBLOCKT_END;

#pragma pack()

#endif // __STRUCT_DBLOCK_H
