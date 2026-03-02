//#ifndef _PNLCOMM_INC
//#define _PNLCOMM_INC 1

//#include <genifa.h>

#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif


#pragma pack(2)
#define MAX_COMMENT	32
/////////////////////////////////////////////////////////////////////////
//	共通ヘッダに入れるべき物
/////////////////////////////////////////////////////////////////////////
#define	MY_VERSION					300			// Ver2.01（モニタ対応）
#define NAM_DEFFILE		_T("AnalogMeterParts.Def")
#define MAX_MESSAGE					128			// メッセージ長最大
#define MAX_ADDR_STR				64			// アドレス文字列最大長
#define CHK_DEVICE					IPSSCHK_CB | \
									IPSSCHK_CW | \
									IPSSCHK_LD | \
									IPSSCHK_SB | \
									IPSSCHK_SW

#define	DEF_BACKCOL					7
#define	DEF_RNG1COL					12
#define	DEF_RNG2COL					14
#define	DEF_RNG3COL					9

//メータ表示形式
#define METER_DISPTYPE_PAINT	0	// 塗りつぶし
#define METER_DISPTYPE_NEEDLE	1	// 針

//メータ形状
#define METER_TYPE_QUATER		0	// 1/4円
#define METER_TYPE_SEMI			1	// 半円
#define METER_TYPE_FULL			2	// 円

//メータ表示方向
#define METER_DIRECTION_UP		0	// 上
#define METER_DIRECTION_DOWN	1	// 下
#define METER_DIRECTION_LEFT	2	// 左
#define METER_DIRECTION_RIGHT	3	// 右

//針の描き方
#define POINTER_TYPE_HALF		0	//中心の円に重ならない
#define POINTER_TYPE_FULL		1	//中心の円に重なる

//針の種類
#define NEEDLE_TYPE_STICK		0	//棒状針
#define NEEDLE_TYPE_ALLOW		1	//矢印針
#define NEEDLE_TYPE_DELTA		2	//三角針

//定数
#define COS30		0.866025
#define SIN30		0.5
#define PI			3.1415926
#define NEEDLE_LENGTH_MIN		15	//三角針の底辺の長さが1ドットより小さくならないようにするため
#define RIGHT_ANGLE		3600
#define UP_ANGLE		900
#define LEFT_ANGLE		1800
#define DOWN_ANGLE		2700
#define SHIFT_ANGLE		10			// 針が最小値・最大値を示す際に、メータ枠に隠れないよう補正する角度の余裕幅
#define AMETER_FRAME_WIDTH	2		// メータ枠線の太さ
#define FILL_PATTERN		0		// 塗込みパターン（全般）
#define NEEDLE_HEAD_LENGTH_BASIS	8		// 矢印針のやじりの長さの基準値（線幅の設定値によって2ドットづつ長くする）
#define NEEDLE_HEAD_LENGTH_UNIT		2		// 矢印針のやじりの長さの増分基準値（線幅の設定値によって2ドットづつ長くする）

//  ｱﾅﾛｸﾞﾒｰﾀ動画構造体(BLDR)
typedef struct _PANEL_AMETER {
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];       //  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];       //  コメント 
#endif
	short		nShape;							//	メータ形状
	short		nDir;							//  表示方向
	short		nRoundDir;						//	増分方向
	short		nMeterWidth;					//	メータ幅
    unsigned short nDivNum		: 8;            //  分割数
    short		nDivLineSize		: 8;        //  目盛り線の長さ
    unsigned short nDivLineColr		: 8;        //  目盛り線色
    unsigned short bDivLine       : 1;          //  1:目盛り有り
    unsigned short mmm          : 7;			//  予約(0固定)
	short		nDataFormate;					//	格納形式	  
 	short		nDispType;						//	表示形式
 	short		nDivPos;						//	目盛りの位置
	ADDRESS_NUM addrMonita;						//  モニタ値
	ADDRESS_NUM	addrRngMax;						//	最大値
	ADDRESS_NUM addrRngBrd1;					//	１－２境界値
	ADDRESS_NUM addrRngBrd2;					//	２－３境界値
	ADDRESS_NUM addrRngMin;						//	最小値
	ADDRESS_NUM addrRngCol1;					//	レンジ１色
	ADDRESS_NUM addrRngCol2;					//	レンジ２色
	ADDRESS_NUM addrRngCol3;					//	レンジ３色
	ADDRESS_NUM addrBackCol;					//	背景色
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short zzz          : 12;           //  予約(0固定)
    unsigned short bBlink		: 1;            //  フリッカータイミング
    unsigned short nDraw		: 1;            //  1:背景塗りつぶし
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
	unsigned short	nWidth;						//	部品の幅
	unsigned short	nHeight;					//	部品の高さ
	unsigned short	nOffsetX;					
	unsigned short	nOffsetY;	
	unsigned short	nReserver[10];				//	予約
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
	short		nBackCol;						//	背景サンプル色	  (	Add Ver2.01	)
	short		nRngCol1;						//	レンジ１サンプル色(	Add Ver2.01	)
	short		nRngCol2;						//	レンジ２サンプル色(	Add Ver2.01	)
	short		nRngCol3;						//	レンジ３サンプル色(	Add Ver2.01	)
//	99/8/30	追加
	unsigned short	nMeterOuterCol;				//	ﾒｰﾀ枠色
	unsigned short	nMeterInnerCol;				//	ﾒｰﾀ内側色
	unsigned short	nPointerCol;				//	針の色
	unsigned short	nPointerType;				//	針の描き方
	unsigned short	nNeedleLength;				//	針の長さ	//	09/1/6	追加 kajikawa 仕様変更のためV8.2時点では使用しない
	unsigned short	nNeedleType:8;				//	針の種類	//	09/1/6	追加 kajikawa
	unsigned short	nNeedleWidth:8;				//	針の幅		//	09/1/6	追加 kajikawa
	unsigned short	aaa[8]	;						//	予約
	ADDRESS_NUM		addrBackCol1;				//	レンジ１の背景色
	ADDRESS_NUM		addrBackCol2;				//	レンジ２の背景色
	ADDRESS_NUM		addrBackCol3;				//	レンジ３の背景色
	short			nBackCol1;
	short			nBackCol2;
	short			nBackCol3;
	unsigned short	bStartPos;					//	塗りつぶし開始位置 (bStartPos==1: 原点)
	BOOL			bTest;
	unsigned short	xxx[10];					//	予約
//	99/8/30 追加	End
} PANEL_AMETER, *PPANEL_AMETER;


//  レベル表示USER動画構造体(RUN)
typedef struct _PANEL_AMETER_RUN {
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];       //  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];       //  コメント 
#endif
	short		nShape;							//	メータ形状
	short		nDir;							//  表示方向
	short		nRoundDir;						//	増分方向
	short		nMeterWidth;					//	メータ幅
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nDivNum		: 8;            //  分割数
    short		nDivLineSize		: 8;        //  目盛り線の長さ
    unsigned short nDivLineColr		: 8;        //  目盛り線色
    unsigned short bDivLine       : 1;          //  1:目盛り有り
    unsigned short mmm          : 7;			//  予約(0固定)
#else /* SH系 (上位から)*/
    short		nDivLineSize		: 8;        //  目盛り線の長さ
    unsigned short nDivNum		: 8;            //  分割数
    unsigned short mmm          : 7;			//  予約(0固定)
    unsigned short bDivLine       : 1;          //  1:目盛り有り
    unsigned short nDivLineColr		: 8;        //  目盛り線色
#endif /* CPU_BIGEND */
	short		nDataFormate;					//	格納形式	  
 	short		nDispType;						//	表示形式
 	short		nDivPos;						//	目盛りの位置
	ADDRESS_NUM addrMonita;						//  モニタ値
	ADDRESS_NUM	addrRngMax;						//	最大値
	ADDRESS_NUM addrRngBrd1;					//	１－２境界値
	ADDRESS_NUM addrRngBrd2;					//	２－３境界値
	ADDRESS_NUM addrRngMin;						//	最小値
	ADDRESS_NUM addrRngCol1;					//	レンジ１色
	ADDRESS_NUM addrRngCol2;					//	レンジ２色
	ADDRESS_NUM addrRngCol3;					//	レンジ３色
	ADDRESS_NUM addrBackCol;					//	背景色
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short zzz          : 12;           //  予約(0固定)
    unsigned short bBlink		: 1;            //  フリッカータイミング
    unsigned short nDraw		: 1;            //  1:背景塗りつぶし
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
#else /* SH系 (上位から)*/
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short nDraw		: 1;            //  1:背景塗りつぶし
    unsigned short bBlink		: 1;            //  フリッカータイミング
    unsigned short zzz          : 12;           //  予約(0固定)
    unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
#endif /* CPU_BIGEND */
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
	unsigned short	nWidth;						//	部品の幅
	unsigned short	nHeight;					//	部品の高さ
	unsigned short	nOffsetX;					
	unsigned short	nOffsetY;	
	unsigned short	nReserver[10];				//	予約
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
	short		nBackCol;						//	背景サンプル色	  (	Add Ver2.01	)
	short		nRngCol1;						//	レンジ１サンプル色(	Add Ver2.01	)
	short		nRngCol2;						//	レンジ２サンプル色(	Add Ver2.01	)
	short		nRngCol3;						//	レンジ３サンプル色(	Add Ver2.01	)
//	99/8/30	追加
	unsigned short	nMeterOuterCol;				//	ﾒｰﾀ枠色
	unsigned short	nMeterInnerCol;				//	ﾒｰﾀ内側色
	unsigned short	nPointerCol;				//	針の色
	unsigned short	nPointerType;				//	針の描き方
	unsigned short	nNeedleLength;				//	針の長さ	//	09/1/6	追加 kajikawa 仕様変更のためV8.2時点では使用しない
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short	nNeedleType:8;				//	針の種類	//	09/1/6	追加 kajikawa
	unsigned short	nNeedleWidth:8;				//	針の幅		//	09/1/6	追加 kajikawa
#else /* SH系 (上位から)*/
	unsigned short	nNeedleWidth:8;				//	針の幅		//	09/1/6	追加 kajikawa
	unsigned short	nNeedleType:8;				//	針の種類	//	09/1/6	追加 kajikawa
#endif /* CPU_BIGEND */
	unsigned short	aaa[8]	;						//	予約
	ADDRESS_NUM		addrBackCol1;				//	レンジ１の背景色
	ADDRESS_NUM		addrBackCol2;				//	レンジ２の背景色
	ADDRESS_NUM		addrBackCol3;				//	レンジ３の背景色
	short			nBackCol1;
	short			nBackCol2;
	short			nBackCol3;
	unsigned short	bStartPos;					//	塗りつぶし開始位置 (bStartPos==1: 原点)
	BOOL			bTest;
	unsigned short	xxx[10];					//	予約
//	RUN --->
    NUM_NUM_RUN numrMonita;						//  モニタ値 
	NUM_NUM_RUN	numrRngMax;						//	最大値
	NUM_NUM_RUN numrRngBrd1;					//	１－２境界値
	NUM_NUM_RUN numrRngBrd2;					//	２－３境界値
	NUM_NUM_RUN numrRngMin;						//	最小値
	NUM_NUM_RUN numrRngCol1;					//	レンジ１色
	NUM_NUM_RUN numrRngCol2;					//	レンジ２色
	NUM_NUM_RUN numrRngCol3;					//	レンジ３色
	NUM_NUM_RUN numrBackCol;					//	背景色
	NUM_NUM_RUN numrBackCol1;					//	背景色1
	NUM_NUM_RUN numrBackCol2;					//	背景色2
	NUM_NUM_RUN numrBackCol3;					//	背景色3
    NUM_NUM_RUN numrBlink;						//  フリッカータイミング
    NUM_NUM_RUN numrOnOff;						//  アドレス値で凹凸する
    NUM_NUM_RUN numrCtrlDisp;					//  制御：表示用 
    unsigned short bReDraw		: 1;            //  再描画フラグ
    unsigned short bDelete		: 1;            //  消去フラグ
    unsigned short bDisp		: 1;            //  表示中フラグ
    unsigned short bOverlap		: 1;            //  自部品以外の重なり再描画
    unsigned short bBlinkOn		: 1;            //  再描画フラグ
	unsigned short nDrawInside  : 1;			// 00.7.1 枠内のみ表示するフラグ
    unsigned short fff			: 10;           //  予約(0固定)
	short *nFontNum;
//	RUN <---
} PANEL_AMETER_RUN, *PPANEL_AMETER_RUN;


// =========================  BLD  ↑====================================== //

// =========================  RUN  ↓====================================== //

/////////////////////////////////////////////////////////////////////////
//	ラン用関数宣言
long ANA_PartsInfoSet( LPVOID pHandle, FILE *fp );
long ANA_PartsDataInit( LPVOID pHandle );
long ANA_PartsDataQuit( LPVOID pHandle );
void ANA_PartsDeviceInit( LPVOID pHandle );
void ANA_PartsLocalInit( LPVOID pHandle );
long ANA_PartsDataGet( LPVOID pHandle );

#ifndef _LINUX
BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
BOOL DrawParts( void* pHandle, void* lParam, PPANEL_AMETER_RUN pData);

BOOL EventParts( void* pHandle, int wParam, void* lParam, void* pResult);

// =========================  RUN  ↑====================================== //

/*****************************************************************************/
/* Endian変換 */
#ifdef _LINUX
typedef struct _PANEL_AMETER_END {
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];       //  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];       //  コメント 
#endif
	short		nShape;							//	メータ形状
	short		nDir;							//  表示方向
	short		nRoundDir;						//	増分方向
	short		nMeterWidth;					//	メータ幅
	short	nBitFld1;
	short	nBitFld2;
	short		nDataFormate;					//	格納形式	  
 	short		nDispType;						//	表示形式
 	short		nDivPos;						//	目盛りの位置
	ADDRESS_NUM addrMonita;						//  モニタ値
	ADDRESS_NUM	addrRngMax;						//	最大値
	ADDRESS_NUM addrRngBrd1;					//	１－２境界値
	ADDRESS_NUM addrRngBrd2;					//	２－３境界値
	ADDRESS_NUM addrRngMin;						//	最小値
	ADDRESS_NUM addrRngCol1;					//	レンジ１色
	ADDRESS_NUM addrRngCol2;					//	レンジ２色
	ADDRESS_NUM addrRngCol3;					//	レンジ３色
	ADDRESS_NUM addrBackCol;					//	背景色
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
	short	nBitFld3;
	short	nBitFld4;
	short	nBitFld5;
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
	unsigned short	nWidth;						//	部品の幅
	unsigned short	nHeight;					//	部品の高さ
	unsigned short	nOffsetX;					
	unsigned short	nOffsetY;	
	unsigned short	nReserver[10];				//	予約
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
	short		nBackCol;						//	背景サンプル色	  (	Add Ver2.01	)
	short		nRngCol1;						//	レンジ１サンプル色(	Add Ver2.01	)
	short		nRngCol2;						//	レンジ２サンプル色(	Add Ver2.01	)
	short		nRngCol3;						//	レンジ３サンプル色(	Add Ver2.01	)
//	99/8/30	追加
	unsigned short	nMeterOuterCol;				//	ﾒｰﾀ枠色
	unsigned short	nMeterInnerCol;				//	ﾒｰﾀ内側色
	unsigned short	nPointerCol;				//	針の色
	unsigned short	nPointerType;				//	針の描き方
	unsigned short	nNeedleLength;				//	針の長さ		//	09/1/6	追加 kajikawa 仕様変更のためV8.2時点では使用しない
	short	nBitFld6;							//	針の種類と幅	//	09/1/6	追加 kajikawa		
	unsigned short	aaa[8]	;						//	予約
	ADDRESS_NUM		addrBackCol1;				//	レンジ１の背景色
	ADDRESS_NUM		addrBackCol2;				//	レンジ２の背景色
	ADDRESS_NUM		addrBackCol3;				//	レンジ３の背景色
	short			nBackCol1;
	short			nBackCol2;
	short			nBackCol3;
	unsigned short	bStartPos;					//	塗りつぶし開始位置 (bStartPos==1: 原点)
	BOOL			bTest;
	unsigned short	xxx[10];					//	予約
//	99/8/30 追加	End
} PANEL_AMETER_END, *PPANEL_AMETER_END;
#endif /* CPU_BIGEND */


#pragma pack()

//#endif 											//	#ifdef _PNLCOMM_INC
