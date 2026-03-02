//#ifndef _PNLCOMM_INC
//#define _PNLCOMM_INC 1

//#include <genifa.h>

#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

//	VER2	--->
//	VER2マークがあるものはVer.2.00で変更・追加した内容である。
//	ただし、_TCHARについてはVER2では、TCHARに変更した。
//	これについてはVER2マークをつけていないので注意のこと。
//	*** 構造体追加時の注意 ***
//	構造体にメンバを追加するときは、これまでと互換性がなくならないように
//	注意すること。特に、ユーザDLLは現在の構造体を基に作成しており、
//	現在の構造体のメンバ位置をずらすことはできない
//	以下の構造体は、旧データとの互換のため、既存の範囲にメンバを追加せず、
//	構造体の最後に追加している。これらの構造体では、標準部品とユーザ部品で
//	コーディングの簡単のため、標準部品の構造体で、ユーザ部品の処理も実施する
//	ことはできない。特に注意すること。
//		数値部品、文字部品、リスト、特殊ボタン
//	*** S/W作成の注意 ***
//	プロジェクトファイルヘッダに、メッセージテーブル情報を記録すること
//	ただし、この構造体はプロジェクトヘッダ構造体には含まれない。
//	背景の色(リスト)と枠の色(文字、数値、リスト、ラベル、日付、時刻)を
//	追加したが、これらは、Ver1->Ver2への変換時にデフォルト色をセットすること
//	VER2	<---

#pragma pack(2)

/////////////////////////////////////////////////////////////////////////
//	共通ヘッダに入れるべき物
/////////////////////////////////////////////////////////////////////////
#define	MY_VERSION					300			// Ver2.00
#define NAM_DEFFILE		_T("BitMapParts.Def")
#define MAX_MESSAGE					128			// メッセージ長最大
#define MAX_ADDR_STR				64			// アドレス文字列最大長
#define CHK_DEVICE					IPSSCHK_CB | \
									IPSSCHK_CW | \
									IPSSCHK_LD | \
									IPSSCHK_SB | \
									IPSSCHK_SW

//  ビットマップUSER動画構造体(BLDR)
typedef struct _PANEL_BMP {
#ifdef _UNICODE
    TCHAR szBmpName[BUTTON_LIBNAME_LENGTH+1];  //  ビットマップ名 
#else
    TCHAR szBmpName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ビットマップ名 
#endif
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
//	VER2	--->
//	これは新規追加のため、ファイル読み出し注意(構造体サイズ変更)
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];       //  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];       //  コメント 
#endif
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short bBlink       : 1;            //  フリッカータイミング
    unsigned short zzz          : 14;           //  予約(0固定)
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
//	VER2	<---
//	VER3	--->
#ifdef _UNICODE
	TCHAR szFileName[13];
#else
	TCHAR szFileName[26];
#endif
    ADDRESS_NUM addressFile;					//  ファイル参照アドレス
	unsigned short nIndirectFile: 1;
	unsigned short nRealSize	: 1;
	unsigned short nClear		: 1;
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nSpare1		:12;
//	VER3	<---
} PANEL_BMP, *PPANEL_BMP;


//  ビットマップUSER動画構造体(RUN)
typedef struct _PANEL_BMP_RUN {
#ifdef _UNICODE
    TCHAR szBmpName[BUTTON_LIBNAME_LENGTH+1];  //  ビットマップ名 
#else
    TCHAR szBmpName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ビットマップ名 
#endif
    ADDRESS_NUM addressCtrlDisp;                //  表示用 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリボタン名 ->
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
												//	ラン実行中は管理ポインタ
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
    //  ここにRUNでのみ使用する変数を必要に応じて追加する
    NUM_NUM_RUN numrCtrlDisp;                	//  制御：表示用 
//	VER2	--->
//	これは新規追加のため、ファイル読み出し注意(構造体サイズ変更)
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];       //  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];       //  コメント 
#endif
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short bBlink       : 1;            //  フリッカータイミング
    unsigned short zzz          : 14;           //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short zzz          : 14;           //  予約(0固定)
    unsigned short bBlink       : 1;            //  フリッカータイミング
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
#endif /* CPU_BIGEND */
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
//	VER2	<---
//	VER2 RUN --->
    NUM_NUM_RUN numrBlink;						//  フリッカータイミング
    NUM_NUM_RUN numrLine;						//  周辺枠有無の間接参照
    NUM_NUM_RUN numrOnOff;						//  アドレス値で凹凸する
    unsigned short bReDraw		: 1;            //  再描画フラグ
    unsigned short bDelete		: 1;            //  消去フラグ
    unsigned short bDisp		: 1;            //  表示中フラグ
    unsigned short bOverlap		: 2;            //  自部品以外の重なり再描画
												//    1=描画しない、2=重なり描画終了
    unsigned short bBlinkOn		: 1;            //  再描画フラグ
	unsigned short nDrawInside  : 1;			// 00.7.1 枠内のみ表示するフラグ
    unsigned short fff			: 9;           //  予約(0固定)

	short *nFontNum;
//	VER2 RUN <---
//	VER3	--->
#ifdef _UNICODE
	TCHAR szFileName[13];
#else
	TCHAR szFileName[26];
#endif
    ADDRESS_NUM addressFile;					//  ファイル参照アドレス
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nIndirectFile: 1;
	unsigned short nRealSize	: 1;
	unsigned short nClear		: 1;
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nSpare1		:12;
#else /* SH系 (上位から)*/
	unsigned short nSpare1		:12;
	unsigned short nIndirectDisp	:1;			//  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nClear		: 1;
	unsigned short nRealSize	: 1;
	unsigned short nIndirectFile: 1;
#endif /* CPU_BIGEND */

	NUM_NUM_RUN numrFile;
	TCHAR *pszDispFile;
//	VER3	<---
} PANEL_BMP_RUN, *PPANEL_BMP_RUN;

typedef struct _PANEL_BMP_V2 {
#ifdef _UNICODE
    TCHAR szBmpName[BUTTON_LIBNAME_LENGTH+1];  //  ビットマップ名 
#else
    TCHAR szBmpName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ビットマップ名 
#endif
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
//	VER2	--->
//	これは新規追加のため、ファイル読み出し注意(構造体サイズ変更)
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];       //  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];       //  コメント 
#endif
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
    unsigned short nLineLTCol	: 8;            //  外枠色（左上）
    unsigned short nLineRBCol	: 8;            //  外枠色（右下）
    unsigned short nLineSize	: 7;            //  枠サイズ
    unsigned short bLineOut		: 1;            //  縁取り有無
    unsigned short nLineOutCol	: 8;            //  縁取り色
    unsigned short bOnOff       : 1;            //  1:アドレス値で凹凸する
    unsigned short bBlink       : 1;            //  フリッカータイミング
    unsigned short zzz          : 14;           //  予約(0固定)
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
//	VER2	<---
//	VER3	--->
	unsigned short nIndirectFile: 1;
	unsigned short nRealSize	: 1;
	unsigned short nClear		: 1;
	unsigned short nSpare1		:13;
#ifdef _UNICODE
	TCHAR szFileName[13];
#else
	TCHAR szFileName[26];
#endif
    ADDRESS_NUM addressFile;					//  ファイル参照アドレス
//	VER3	<---
} PANEL_BMP_V2, *PPANEL_BMP_V2;

//  ビットマップ動画構造体(VER1)
typedef struct _P_BMP_V1 {
#ifdef _UNICODE
    TCHAR szBmpName[BUTTON_LIBNAME_LENGTH+1];  //  ビットマップ名 
#else
    TCHAR szBmpName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ビットマップ名 
#endif
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
} P_BMP_V1, *PP_BMP_V1;

typedef struct _P_BMP_USER_V1 {
#ifdef _UNICODE
    TCHAR szBmpName[BUTTON_LIBNAME_LENGTH+1];  //  ビットマップ名 
#else
    TCHAR szBmpName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ビットマップ名 
#endif
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];  //  ライブラリ名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
} P_BMP_USER_V1, *PP_BMP_USER_V1;


// =========================  RUN  ↓====================================== //

/////////////////////////////////////////////////////////////////////////
//	ラン用関数宣言
long BMP_PartsInfoSet( LPVOID pHandle, FILE *fp );
long BMP_PartsDataInit( LPVOID pHandle );
long BMP_PartsDataQuit( LPVOID pHandle );
void BMP_PartsDeviceInit( LPVOID pHandle );
void BMP_PartsLocalInit( LPVOID pHandle );
long BMP_PartsDataGet( LPVOID pHandle );

#ifndef _LINUX
BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawParts( void* pHandle, void* lParam, PPANEL_BMP_RUN pData);

BOOL EventParts( void* pHandle, int wParam, void* lParam, void* pResult);

// =========================  RUN  ↑====================================== //

/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_BMP_END {
#ifdef UNICODE
    TCHAR szBmpName[BUTTON_LIBNAME_LENGTH+1];  //  ビットマップ名 
#else
    TCHAR szBmpName[(BUTTON_LIBNAME_LENGTH+1)*2];
#endif
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
#ifdef UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];  //  ライブラリ名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
//	VER2	--->
//	これは新規追加のため、ファイル読み出し注意(構造体サイズ変更)
    WORD		szComment[MAX_COMMENT+1];       //  コメント 
	short		nBlink;							//  フリッカー番号
    ADDRESS_NUM addrBlink;						//  フリッカータイミング
	short	nBitFld1;
	short	nBitFld2;
	short	nBitFld3;
    ADDRESS_NUM addrOnOff;						//  アドレス値で凹凸する
//	VER2	<---
//	VER3	--->
#ifdef _UNICODE
	TCHAR szFileName[13];
#else
	TCHAR szFileName[26];
#endif
    ADDRESS_NUM addressFile;					//  ファイル参照アドレス
	short	nBitFld4;
//	VER3	<---
} PANEL_BMP_END, *PPANEL_BMP_END;


#pragma pack()

//#endif 											//	#ifdef _PNLCOMM_INC
