#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#ifdef _UNICODE
#define CHAR_SIZE 1	//UNICODE
#else
#define CHAR_SIZE 2	//MBCS
#endif

#include "LGraph.h"

#pragma pack(2)

#define MY_PARTS_VERSION	301
#define MY_FILE_VERSION		MY_PARTS_VERSION


#define MAX_LINES			256			// グラフの最大本数
#define MAX_POINTS			1000		// 各グラフの最大表示点数
//#define MAX_POINTS			256			// 各グラフの最大表示点数


//  折れ線グラフ目盛り構造体
typedef struct _PARTS_LGGRAD {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nValid		:1;             //  目盛りの有無
    unsigned short aaa          :15;			//  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short aaa          :15;			//  予約(0固定)
    unsigned short nValid		:1;             //  目盛りの有無
#endif /* CPU_BIGEND */
	WORD wDivision;								//  分割数
	WORD wWidth;								//  横サイズ
    BYTE nCol;			                        //  目盛り線の色
	unsigned short bDrawLine;					//	目盛り線表示
} PARTS_LGGRAD;

// [NSV640]折れ線グラフ動画構造体拡張情報(BLDR用)
typedef struct _PARTS_STRUCT_OPTION {
	WORD			wStructSize;				//  PARTS_STRUCT_OPTION構造体のｻｲｽﾞ
	unsigned short	nGroup;						//  折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ番号
												//   0:折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟのｸﾞﾗﾌを表示しない 1～16:折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ番号
	unsigned short	nLineTypeX;					//  目盛り線の種類(横方向)
												//	 0:実線1:破線2:実線3:１点鎖線4:2点鎖線
	unsigned short	nLineTypeY;					//  目盛り線の種類(縦方向)
												//   0:実線1:破線2:実線3:１点鎖線4:2点鎖線
	ADDRESS_NUM		addrGrabIndirectX;			//  目盛り線表示間接指定ｱﾄﾞﾚｽ(横方向)
	ADDRESS_NUM		addrGrabIndirectY;			//  目盛り線表示間接指定ｱﾄﾞﾚｽ(縦方向)
	ADDRESS_NUM		addrTopPosition;			//  先頭表示位置

} PARTS_STRUCT_OPTION, *PPARTS_STRUCT_OPTION;


// [NSV640]折れ線グラフ動画構造体拡張情報(RUN用)
typedef struct _PARTS_STRUCT_OPTION_RUN {
	WORD			wStructSize;				//  PARTS_STRUCT_OPTION構造体のｻｲｽﾞ
	unsigned short	nGroup;						//  折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ番号
												//   0:折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟのｸﾞﾗﾌを表示しない 1～16:折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ番号
	unsigned short	nLineTypeX;					//  目盛り線の種類(横方向)
												//	 0:実線1:破線2:実線3:１点鎖線4:2点鎖線
	unsigned short	nLineTypeY;					//  目盛り線の種類(縦方向)
												//   0:実線1:破線2:実線3:１点鎖線4:2点鎖線
	ADDRESS_NUM		addrGrabIndirectX;			//  目盛り線表示間接指定ｱﾄﾞﾚｽ(横方向)
	ADDRESS_NUM		addrGrabIndirectY;			//  目盛り線表示間接指定ｱﾄﾞﾚｽ(縦方向)
	ADDRESS_NUM		addrTopPosition;			//  先頭表示位置

	///RUN ->
	NUM_NUM_RUN		numrGrabIndirectX;			//  目盛り線表示間接指定ｱﾄﾞﾚｽ(横方向)
	NUM_NUM_RUN		numrGrabIndirectY;			//  目盛り線表示間接指定ｱﾄﾞﾚｽ(縦方向)
	NUM_NUM_RUN		numrTopPosition;			//  先頭表示位置
	NUM_NUM_RUN		numrTrigger;				//  一括読出ﾄﾘｶﾞｱﾄﾞﾚｽ(ｸﾞﾙｰﾌﾟ情報)
	NUM_NUM_RUN		numrComplete;				//  一括読出完了通知ｱﾄﾞﾚｽ(ｸﾞﾙｰﾌﾟ情報)
	NUM_NUM_RUN		numrClearHistory;			//  履歴ｸﾘｱﾄﾘｶﾞｱﾄﾞﾚｽ(ｸﾞﾙｰﾌﾟ情報)
	PPANEL_SAVEGRAPH_GROUP_RUN	pGroupInfo;		//  折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ情報
	void*			pHistory;					//  履歴ｸﾞﾗﾌﾃﾞｰﾀ

} PARTS_STRUCT_OPTION_RUN, *PPARTS_STRUCT_OPTION_RUN;


//  折れ線グラフ動画構造体(BLDR用)
typedef struct _PARTS_STRUCT {
	unsigned short nDirection	:2;             //  表示方向
				//  0:下から上 1:上から下 2:左から右 3:右から左
	unsigned short nCsvIcon     :1;				//  CSVアイコン表示有無
	unsigned short nRefresh     :1;            //  表示更新ビット
	unsigned short nRefreshCnt  :1;            //  表示更新点数
	unsigned short nDrawOver	:1;				//	範囲以外の値が描画する
	unsigned short nUseScroll	:1;
	unsigned short nOneLine		:1;
	unsigned short nMultiLine	:1;
	unsigned short nIndirectInput:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp:1;				//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nOption		:1;				//  拡張情報有無(Ver6.4以降有り)
	unsigned short aaa          :4;             //  予約(0固定)
	
	PARTS_LGGRAD lggrad[2];						//  目盛り*2
								//  [0]モニタ方向 [1]値方向

	ADDRESS_NUM addressRefresh;					//  表示更新ビット
	ADDRESS_NUM addressRefreshCnt;				//  表示更新点数

//------------------------------------------------------------    
	
	WORD wLineCnt;								//  線データの数
	PARTS_LGLINE* plgline;						//  線データへのポインタ

	ADDRESS_NUM addrVisible;					//  表示数
	WORD wMonitor;								//  モニタ数
	WORD wNumType;								//  格納形式

//------------------------------------------------------------    
	short nScrollValue;
	short nScrollRange;
	short nWidthSize;
	short nHeightSize;
//------------------------------------------------------------    
	WORD wReserve;							//	予約
	


    unsigned short bBackCol		:1;             //  背景の塗り潰し有無
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short xxx          :8;            //  予約(0固定)

    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //  コメント 
    BYTE nBackCol;		                        //  背景色直接指定
    ADDRESS_NUM addressBackCol;                 //        間接指定
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    BYTE bOutlineCol[3];                        //  周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
    ADDRESS_NUM addressCtrlInput;               //  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)

	//高度な設定
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //  ライブラリ名 
	DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;                           //  ユーザデータポインタ
    ADDRESS_NUM addressOutline;                 //  周辺枠の凹凸指定ﾃﾞﾊﾞｲｽ
//	2000/2/23追加
	ADDRESS_NUM addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
//	2000/2/23 END
#ifndef LGRAPH_RUN
	PPARTS_STRUCT_OPTION	pOption;
#endif

} PARTS_STRUCT, *PPARTS_STRUCT;

//  折れ線グラフ動画構造体(RUN用)
typedef struct _PARTS_STRUCT_RUN {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nDirection	:2;             //  表示方向
				//  0:下から上 1:上から下 2:左から右 3:右から左
	unsigned short nCsvIcon     :1;				//  CSVアイコン表示有無
	unsigned short nRefresh     :1;             //  表示更新ビット
	unsigned short nRefreshCnt  :1;             //  表示更新点数
	unsigned short nDrawOver	:1;				//	範囲以外の値が描画する
	unsigned short nUseScroll	:1;
	unsigned short nOneLine		:1;
	unsigned short nMultiLine	:1;
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nOption		:1;				//  拡張情報有無(Ver6.4以降有り)
	unsigned short aaa          :4;             //  予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short aaa          :4;             //  予約(0固定)
	unsigned short nOption		:1;				//  拡張情報有無(Ver6.4以降有り)
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nMultiLine	:1;
	unsigned short nOneLine		:1;
	unsigned short nUseScroll	:1;
	unsigned short nDrawOver	:1;				//	範囲以外の値が描画する
	unsigned short nRefreshCnt  :1;             //  表示更新点数
	unsigned short nRefresh     :1;             //  表示更新ビット
	unsigned short nCsvIcon     :1;				//  CSVアイコン表示有無
	unsigned short nDirection	:2;             //  表示方向
#endif /* CPU_BIGEND */
	PARTS_LGGRAD lggrad[2];						//  目盛り*2
								//  [0]モニタ方向 [1]値方向

	ADDRESS_NUM addressRefresh;					//  表示更新ビット
	ADDRESS_NUM addressRefreshCnt;				//  表示更新点数

//------------------------------------------------------------    
	
	WORD wLineCnt;								//  線データの数
	PARTS_LGLINE_RUN* plgline;						//  線データへのポインタ

	ADDRESS_NUM addrVisible;					//  表示数
	WORD wMonitor;								//  モニタ数
	WORD wNumType;								//  格納形式

//------------------------------------------------------------    
	short nScrollValue;
	short nScrollRange;
	short nWidthSize;
	short nHeightSize;
//------------------------------------------------------------    
	WORD wReserve;							//	予約
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short bBackCol		:1;             //  背景の塗り潰し有無
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short xxx          :8;            //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short xxx          :8;            //  予約(0固定)
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short bBackCol		:1;             //  背景の塗り潰し有無
#endif /* CPU_BIGEND */

    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //  コメント 
    BYTE nBackCol;		                        //  背景色直接指定
    ADDRESS_NUM addressBackCol;                 //        間接指定
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    BYTE bOutlineCol[3];                        //  周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
    ADDRESS_NUM addressCtrlInput;               //  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)

	//高度な設定
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //  ライブラリ名 
	DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;                           //  ユーザデータポインタ
    ADDRESS_NUM addressOutline;                 //  周辺枠の凹凸指定ﾃﾞﾊﾞｲｽ
//	2000/2/23追加
	ADDRESS_NUM addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
//	2000/2/23 END

	NUM_NUM_RUN numrRefresh;					//  表示更新ビット
	NUM_NUM_RUN numrRefreshCnt;				//  表示更新点数
	NUM_NUM_RUN numrVisible;					//  表示数
    NUM_NUM_RUN numrBackCol;                 //        間接指定
    NUM_NUM_RUN numrFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    NUM_NUM_RUN numrCtrlInput;               //  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    NUM_NUM_RUN numrCtrlDisp;                //  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	NUM_NUM_RUN numrCtrlValid;				 //[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    NUM_NUM_RUN numrOutline;                 //  周辺枠の凹凸指定ﾃﾞﾊﾞｲｽ
	unsigned short nChanged:1;
	unsigned short nOverlap:2;					//	重なり描画	 0:他部品 1or2:自部品
												//    1=描画しない、2=重なり描画終了
	unsigned short nDisp:1;
	unsigned short nBlink:1;
	unsigned short nState:1;
	unsigned short nDrawInside:1;				// 00.7.1 枠内のみ表示するフラグ
	unsigned short nLocalAddress:1;				// 00.7.8 Local addressがグラフに登録されているか
	unsigned short nInitDisp:1;					// 00.10.23 K.Konomi 初期表示フラグ追加
	unsigned short nValidGraph:1;				// 00.10.25 K.Konomi 有効フラグ追加
	unsigned short nDispAll:1;					// 00.11.28 全体描画要求フラグ
	unsigned short nSprae1:5;
	WORD wPos;									// グラフ先頭位置
	WORD wPosOrg;								// グラフ先頭位置(前回値)
	WORD wMonCnt;								// グラフモニタ点数

	///[NSV640]折れ線グラフ改善編
	PPARTS_STRUCT_OPTION_RUN	pOption;		// 拡張情報
	BOOL		   bInitTrigger;				// 一括読出実施有無ﾌﾗｸﾞ

} PARTS_STRUCT_RUN, *PPARTS_STRUCT_RUN;

/*****************************************************************************/
/* Endian変換 */
typedef struct _PARTS_LGGRAD_END {
	short	nBitFld1;
	WORD wDivision;								//  分割数
	WORD wWidth;								//  横サイズ
    BYTE nCol;			                        //  目盛り線の色
	unsigned short bDrawLine;					//	目盛り線表示
} PARTS_LGGRAD_END, *PPARTS_LGGRAD_END;

typedef struct _PANEL_LGRAPH_OPTION_END {
	WORD			wStructSize;				//  PARTS_STRUCT_OPTION構造体のｻｲｽﾞ
	unsigned short	nGroup;						//  折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ番号
												//   0:折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟのｸﾞﾗﾌを表示しない 1～16:折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ番号
	unsigned short	nLineTypeX;					//  目盛り線の種類(横方向)
												//	 0:実線1:破線2:実線3:１点鎖線4:2点鎖線
	unsigned short	nLineTypeY;					//  目盛り線の種類(縦方向)
												//   0:実線1:破線2:実線3:１点鎖線4:2点鎖線
	ADDRESS_NUM		addrGrabIndirectX;			//  目盛り線表示間接指定ｱﾄﾞﾚｽ(横方向)
	ADDRESS_NUM		addrGrabIndirectY;			//  目盛り線表示間接指定ｱﾄﾞﾚｽ(縦方向)
	ADDRESS_NUM		addrTopPosition;			//  先頭表示位置

} PARTS_LGRAPH_OPTION_END, *PPARTS_LGRAPH_OPTION_END;

typedef struct _PANEL_LGRAPH_END {
	short	nBitFld1;
	PARTS_LGGRAD_END lggrad[2];						//  目盛り*2
	ADDRESS_NUM addressRefresh;					//  表示更新ビット
	ADDRESS_NUM addressRefreshCnt;				//  表示更新点数
//------------------------------------------------------------    
	WORD wLineCnt;								//  線データの数
	PARTS_LGLINE* plgline;						//  線データへのポインタ
	ADDRESS_NUM addrVisible;					//  表示数
	WORD wMonitor;								//  モニタ数
	WORD wNumType;								//  格納形式
//------------------------------------------------------------    
	short nScrollValue;
	short nScrollRange;
	short nWidthSize;
	short nHeightSize;
//------------------------------------------------------------    
	WORD wReserve;							//	予約
	short	nBitFld2;
    TCHAR szComment[(MAX_COMMENT+1)*CHAR_SIZE]; //  コメント 
    BYTE nBackCol;		                        //  背景色直接指定
	char	cDmy1;
    ADDRESS_NUM addressBackCol;                 //        間接指定
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
    BYTE bOutlineCol[3];                        //  周辺枠の色([0]:左と上 [1]:右と下 [2]:枠の縁取り色)
	char	cDmy2;
    ADDRESS_NUM addressCtrlInput;               //  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
    ADDRESS_NUM addressCtrlDisp;                //  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	//高度な設定
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*CHAR_SIZE];   //  ライブラリ名 
	DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;                           //  ユーザデータポインタ
    ADDRESS_NUM addressOutline;                 //  周辺枠の凹凸指定ﾃﾞﾊﾞｲｽ
	ADDRESS_NUM addressCtrlValid;				//[制御ﾌﾗｸﾞ]:制御フラグ：有効/無効(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
} PANEL_LGRAPH_END, *PPANEL_LGRAPH_END;

#pragma pack()
