//#ifndef _PNLCOMM_INC
//#define _PNLCOMM_INC 1

//#include <genifa.h>

#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif


#pragma pack(1)

/////////////////////////////////////////////////////////////////////////
//	共通ヘッダに入れるべき物
/////////////////////////////////////////////////////////////////////////
#define	MY_VERSION					300			// Ver3.00（モニタ対応）
#define NAM_DEFFILE		_T("LevelParts.Def")
#define MAX_MESSAGE					128			// メッセージ長最大
#define MAX_ADDR_STR				64			// アドレス文字列最大長
#define CHK_DEVICE					IPSSCHK_CB | \
									IPSSCHK_CW | \
									IPSSCHK_LD | \
									IPSSCHK_SB | \
									IPSSCHK_SW

#define CHK_DEVICEL					IPSSCHK_CWL | \
									IPSSCHK_SWL | \
									IPSSCHK_LDL
#define CHK_NUMSHORT				IPSSCHK_NS | IPSSCHK_PN
#define CHK_NUMUSHORT				IPSSCHK_NS
#define CHK_NUMLONG					IPSSCHK_NL | IPSSCHK_PN
#define CHK_NUMULONG				IPSSCHK_NL
#define CHK_NUMFLOAT				IPSSCHK_NF | IPSSCHK_PN
#define CHK_NUMNFLOAT				IPSSCHK_NF 

#define	DEF_BACKCOL					7
#define	DEF_RNG1COL					12
#define	DEF_RNG2COL					14
#define	DEF_RNG3COL					9

//  レベル表示USER動画構造体(BLDR)
typedef struct _PANEL_LEVEL {
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];       //  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];       //  コメント 
#endif
	short		nDir;							//  表示方向
    unsigned short nDivied		: 8;            //  分割数
    unsigned short nMemSize		: 8;            //  目盛り横ｻｲｽﾞ
    unsigned short nMemCol		: 8;            //  目盛り線色
    unsigned short bMemOn       : 1;            //  1:目盛り有り
    unsigned short mmm          : 7;            //  予約(0固定)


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
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short nDraw		: 1;            //  1:背景塗りつぶし
    unsigned short bBlink		: 1;            //  フリッカータイミング
    unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short zzz          : 12;           //  予約(0固定)
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
    ADDRESS_NUM addrMonita;						//  モニタ値		  (	Add Ver2.01	)
	short		nBackCol;						//	背景サンプル色	  (	Add Ver2.01	)
	short		nRngCol1;						//	レンジ１サンプル色(	Add Ver2.01	)
	short		nRngCol2;						//	レンジ２サンプル色(	Add Ver2.01	)
	short		nRngCol3;						//	レンジ３サンプル色(	Add Ver2.01	)

//	->> Ver3
	unsigned short bTest		: 1;
 	unsigned short bStartPoint	: 1;			//	メータ中央位置として塗りつぶしを開始する
	unsigned short nDataFormate	: 6;			//	格納形式
	unsigned short lll			: 8;
	ADDRESS_NUM addrBackCol1;					//	レンジ１背景色(	Add Ver3	)
	ADDRESS_NUM addrBackCol2;					//	レンジ２背景色(	Add Ver3	)
	ADDRESS_NUM addrBackCol3;					//	レンジ３背景色(	Add Ver3	)
	short		nBackCol1;						//	レンジ１背景色(	Add Ver3	)
	short		nBackCol2;						//	レンジ２背景色(	Add Ver3	)
	short		nBackCol3;						//	レンジ３背景色(	Add Ver3	)
//	Ver3 <<-	
} PANEL_LEVEL, *PPANEL_LEVEL;

typedef struct _PANEL_LEVEL_V2 {
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];       //  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];       //  コメント 
#endif
	short nDir	;								//  表示方向
    unsigned short nDivied		: 8;            //  分割数
    unsigned short nMemSize		: 8;            //  目盛り横ｻｲｽﾞ
    unsigned short nMemCol		: 8;            //  目盛り線色
    unsigned short bMemOn       : 1;            //  1:目盛り有り
    unsigned short mmm          : 7;            //  予約(0固定)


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
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short nDraw		: 1;            //  1:背景塗りつぶし
    unsigned short bBlink		: 1;            //  フリッカータイミング
    unsigned short zzz          : 13;           //  予約(0固定)
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
    ADDRESS_NUM addrMonita;						//  モニタ値		  (	Add Ver2.01	)
	short		nBackCol;						//	背景サンプル色	  (	Add Ver2.01	)
	short		nRngCol1;						//	レンジ１サンプル色(	Add Ver2.01	)
	short		nRngCol2;						//	レンジ２サンプル色(	Add Ver2.01	)
	short		nRngCol3;						//	レンジ３サンプル色(	Add Ver2.01	)
} PANEL_LEVEL_V2, *PPANEL_LEVEL_V2;


//  レベル表示USER動画構造体(RUN)
typedef struct _PANEL_LEVEL_RUN {
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];       //  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];       //  コメント 
#endif
	short		nDir;							//  表示方向
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nDivied		: 8;            //  分割数
    unsigned short nMemSize		: 8;            //  目盛り横ｻｲｽﾞ
    unsigned short nMemCol		: 8;            //  目盛り線色
    unsigned short bMemOn       : 1;            //  1:目盛り有り
    unsigned short mmm          : 7;            //  1:目盛り有り
#else /* SH系 (上位から)*/
    unsigned short nMemSize		: 8;            //  目盛り横ｻｲｽﾞ
    unsigned short nDivied		: 8;            //  分割数
    unsigned short mmm          : 7;            //  1:目盛り有り
    unsigned short bMemOn       : 1;            //  1:目盛り有り
    unsigned short nMemCol		: 8;            //  目盛り線色
#endif /* CPU_BIGEND */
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
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short nDraw		: 1;            //  1:背景塗りつぶし
    unsigned short bBlink		: 1;            //  フリッカータイミング
    unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short zzz          : 12;           //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short zzz          : 12;           //  予約(0固定)
    unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
    unsigned short bBlink		: 1;            //  フリッカータイミング
    unsigned short nDraw		: 1;            //  1:背景塗りつぶし
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
#endif /* CPU_BIGEND */
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
    ADDRESS_NUM addrMonita;						//  モニタ値		  (	Add Ver2.01	)
	short		nBackCol;						//	背景サンプル色	  (	Add Ver2.01	)
	short		nRngCol1;						//	レンジ１サンプル色(	Add Ver2.01	)
	short		nRngCol2;						//	レンジ２サンプル色(	Add	Ver2.01 )
	short		nRngCol3;						//	レンジ３サンプル色(	Add Ver2.01	)
//	RUN --->
	NUM_NUM_RUN	numrRngMax;						//	最大値
	NUM_NUM_RUN numrRngBrd1;					//	１－２境界値
	NUM_NUM_RUN numrRngBrd2;					//	２－３境界値
	NUM_NUM_RUN numrRngMin;						//	最小値
	NUM_NUM_RUN numrRngCol1;					//	レンジ１色
	NUM_NUM_RUN numrRngCol2;					//	レンジ２色
	NUM_NUM_RUN numrRngCol3;					//	レンジ３色
	NUM_NUM_RUN numrBackCol;					//	背景色
    NUM_NUM_RUN numrBlink;						//  フリッカータイミング
    NUM_NUM_RUN numrOnOff;						//  アドレス値で凹凸する
    NUM_NUM_RUN numrCtrlDisp;					//  制御：表示用 
    NUM_NUM_RUN numrMonita;						//  モニタ値 
    unsigned short bReDraw		: 1;            //  再描画フラグ
    unsigned short bDelete		: 1;            //  消去フラグ
    unsigned short bDisp		: 1;            //  表示中フラグ
    unsigned short bOverlap		: 1;            //  自部品以外の重なり再描画
    unsigned short bBlinkOn		: 1;            //  再描画フラグ
	unsigned short nDrawInside  : 1;			// 00.7.1 枠内のみ表示するフラグ
    unsigned short fff			: 10;           //  予約(0固定)
	short *nFontNum;
//	->> Ver3
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short bTest		: 1;
 	unsigned short bStartPoint	: 1;			//	メータ中央位置として塗りつぶしを開始する
	unsigned short nDataFormate	: 6;			//	格納形式
	unsigned short lll			: 8;
#else /* SH系 (上位から)*/
	unsigned short lll			: 8;
	unsigned short nDataFormate	: 6;			//	格納形式
 	unsigned short bStartPoint	: 1;			//	メータ中央位置として塗りつぶしを開始する
	unsigned short bTest		: 1;
#endif /* CPU_BIGEND */
	ADDRESS_NUM addrBackCol1;					//	レンジ１背景色(	Add Ver3	)
	ADDRESS_NUM addrBackCol2;					//	レンジ２背景色(	Add Ver3	)
	ADDRESS_NUM addrBackCol3;					//	レンジ３背景色(	Add Ver3	)
	short		nBackCol1;						//	レンジ１背景色(	Add Ver3	)
	short		nBackCol2;						//	レンジ２背景色(	Add Ver3	)
	short		nBackCol3;						//	レンジ３背景色(	Add Ver3	)
//	Ver3 <<-	
	NUM_NUM_RUN numrBackCol1;
	NUM_NUM_RUN numrBackCol2;
	NUM_NUM_RUN numrBackCol3;
} PANEL_LEVEL_RUN, *PPANEL_LEVEL_RUN;


// =========================  RUN  ↓====================================== //
/////////////////////////////////////////////////////////////////////////
//	ラン用関数宣言
long LEV_PartsInfoSet( LPVOID pHandle, FILE *fp );
long LEV_PartsDataInit( LPVOID pHandle );
long LEV_PartsDataQuit( LPVOID pHandle );
void LEV_PartsDeviceInit( LPVOID pHandle );
void LEV_PartsLocalInit( LPVOID pHandle );
long LEV_PartsDataGet( LPVOID pHandle );

#ifndef _LINUX
BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawParts( void* pHandle, void* lParam, PPANEL_LEVEL_RUN pData);
#endif //_LINUX

BOOL EventParts( void* pHandle, int wParam, void* lParam, void* pResult);

// =========================  RUN  ↑====================================== //

/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_LEVEL_END {
    WORD		szComment[MAX_COMMENT+1];       //  コメント 
	short		nDir;							//  表示方向
	short	nBitFld1;
	short	nBitFld2;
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
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
    ADDRESS_NUM addrMonita;						//  モニタ値		  (	Add Ver2.01	)
	short		nBackCol;						//	背景サンプル色	  (	Add Ver2.01	)
	short		nRngCol1;						//	レンジ１サンプル色(	Add Ver2.01	)
	short		nRngCol2;						//	レンジ２サンプル色(	Add Ver2.01	)
	short		nRngCol3;						//	レンジ３サンプル色(	Add Ver2.01	)
//	->> Ver3
	short	nBitFld6;
	ADDRESS_NUM addrBackCol1;					//	レンジ１背景色(	Add Ver3	)
	ADDRESS_NUM addrBackCol2;					//	レンジ２背景色(	Add Ver3	)
	ADDRESS_NUM addrBackCol3;					//	レンジ３背景色(	Add Ver3	)
	short		nBackCol1;						//	レンジ１背景色(	Add Ver3	)
	short		nBackCol2;						//	レンジ２背景色(	Add Ver3	)
	short		nBackCol3;						//	レンジ３背景色(	Add Ver3	)
//	Ver3 <<-	
} PANEL_LEVEL_END, *PPANEL_LEVEL_END;

#pragma pack()

//#endif 											//	#ifdef _PNLCOMM_INC
