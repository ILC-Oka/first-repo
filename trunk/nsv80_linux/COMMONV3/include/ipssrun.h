/** 
	@file	IPSSRUN.h
	@brief	ランのIPSS I/F関数群
			RUNの動作における全ての共通処理を行うI/F処理・定義部
						
	@note	2008.03.07
*/

#ifndef _LINUX
	#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
		#define _TCHAR TCHAR
	#else
		#include <dos.h>
	#endif
#endif// _LINUX

#ifndef _IPSS_RUN_H
#define _IPSS_RUN_H

#include "RCDLLH.h"
#include <genifa.h>

#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	#include <time.h>
#endif

#define IPSS_RECT_GROUP 0x0100 // 矩形
#define IPSS_OVAL_GROUP 0x0200 // 丸形
#define IPSS_INSIDE_ONLY 0x8000 // 内側のみ描くフラグ
#define IPSS_GROUP_MASK 0x7f00 // 
#define IPSS_RECT1 (IPSS_RECT_GROUP | 0x00) // 標準矩形
#define IPSS_RECT2 (IPSS_RECT_GROUP | 0x01) // 矩形内部2色
#define IPSS_RECT3 (IPSS_RECT_GROUP | 0x02) // 矩形内部2色(左上円形)
#define IPSS_OVAL1 (IPSS_OVAL_GROUP | 0x00) // 標準丸形

// NSV6:描画イベントに対する戻り値
#define RET_UNDER_DISP		(20)		// 重なり描画時に自分まで来た
										//	 →下側の重なり部品描画完了を示す

#define WM_USER_ONDELAY		(WM_USER+0x08000000)	///< 2006.10.16 ONディレイ要求
#define WM_USER_OFFDELAY	(WM_USER+0x09000000)	///< 2006.10.16 OFFディレイ要求

// 画面データ確認時、アドレス文字列格納用の配列のサイズ
#define 	SZ_ADD_STRING	(256+100)//最長タグ名+多次元配列対応（[]と要素番号5桁の段数分の余裕も確保）

#ifndef _PNLCOMM_INC


////////////////////////////////////////////////////////////////////////////////
// 構造体定義
////////////////////////////////////////////////////////////////////////////////

#pragma pack(2)

// ADDRESS_NUMおよびNUM_NUM_RUNで、CHANNEL型にBYTE/CHAR型を格納するための共用体
// LittleEndianではbData==(char)wDataが成り立つのに対し、
// BigEndianではbData==(char)(wData>>8)となる。そのため、bDataの代わりにwDataの下位バイトにバイト値を格納する
typedef union _CHNL_BYTE {
	char	c[2];
	BYTE	b[2];
	WORD	w;
	short	s;
} CHNL_BYTE;

//	ネットワークVLINKS共有メモリ構造体
typedef struct _ADDR_NET_VLINKS{
	short nHostID;								//	ホストコンピュータID
	long  lNum;									//	共有メモリ番号
}ADDR_NET_VLINKS, *PADDR_NET_VLINKS;

//	ローカルデバイス構造体
typedef struct _LOCAL_DEVICE{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nNetworkFg:1;				//	1:ネットワーク指定あり
	unsigned short nStationFg:1;				//	1:局番指定あり
	unsigned short nCmNo:4;						//	CM NO.(0:CM1 ～ 15:CM16)
	unsigned short nDev:8;						//	デバイス種類
	unsigned short xxx:2;						//	予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short xxx:2;						//	予約(0固定)
	unsigned short nDev:8;						//	デバイス種類
	unsigned short nCmNo:4;						//	CM NO.(0:CM1 ～ 15:CM16)
	unsigned short nStationFg:1;				//	1:局番指定あり
	unsigned short nNetworkFg:1;				//	1:ネットワーク指定あり
#endif /* CPU_BIGEND */
	WORD wNetwork;								//	ネットワーク番号
	WORD wStation;								//	局番
	long lAddress;								//	アドレス
}LOCAL_DEVICE, *PLOCAL_DEVICE;

//	アドレス or 数値共用体
typedef struct _ADDRESS_NUM{
	unsigned short nType:8;						//	アドレスタイプ
	unsigned short nValid:1;					//	1:データ値が有効(RUN)
	unsigned short xxx:7;						//	アドレスタイプ
	union _DATA3{
		char			cData;					//	char型
		BYTE			bData;					//	byte(unsigned char)型
		short			sData;					//	short型
		WORD			wData;					//	WORD(unsigned short)型
		long			lData;					//	long型
		unsigned long	ulData;					//	unsigned long型
		float			fData;					//	float型
		double			dData;					//	double型
		LONGLONG		llData;					//  long long型
		ULONGLONG		ullData;				//  unsigned long long型
		long			lCB;					//	共有メモリCB
		long			lCW;					//	共有メモリCW
        ADDR_NET_VLINKS addrnetAddr;            //  ネットワークVLINKS
		LOCAL_DEVICE	localdevDev;			//	ローカルデバイス
		CHNL_BYTE		uCHN_B;					//	WORD_BYTE変換
	} data;
}ADDRESS_NUM, *PADDRESS_NUM;


//	数値共用体(ラン専用)
typedef struct _NUM_NUM_RUN{
	unsigned short nType:8;						//	アドレスタイプ
	unsigned short nValid:1;					//	1:データ値が有効(RUN)
	unsigned short nInit:1;						//	1:初期化済み
	unsigned short nNum:1;						//	1:定数 NSV603X
	unsigned short xxx:5;						//	予備
	union _DATA4{
		char			cData;					//	char型
		BYTE			bData;					//	byte(unsigned char)型
		short			sData;					//	short型
		WORD			wData;					//	WORD(unsigned short)型
		long			lData;					//	long型
		unsigned long	ulData;					//	unsigned long型
		float			fData;					//	float型
		double			dData;					//	double型
		LONGLONG		llData;					//  long long型
		ULONGLONG		ullData;				//  unsigned long long型
		long			lCB;					//	共有メモリCB
		long			lCW;					//	共有メモリCW
		CHNL_BYTE		uCHN_B;					//	WORD_BYTE変換
	} data;
	WORD wLocalNum;								//	ローカルDVの登録番号
}NUM_NUM_RUN, *PNUM_NUM_RUN;


//	数値共用体
typedef struct _NUM_NUM{
	unsigned short nType:8;						//	アドレスタイプ
	unsigned short nValid:1;					//	1:データ値が有効(RUN)
	unsigned short nInit:1;						//	1:初期化済み(RUN)
	unsigned short nNum:1;						//	1:定数 NSV603X(RUN)
	unsigned short xxx:5;						//	予備
	union _DATA2{
		char			cData;					//	char型
		BYTE			bData;					//	byte(unsigned char)型
		short			sData;					//	short型
		WORD			wData;					//	WORD(unsigned short)型
		long			lData;					//	long型
		unsigned long	ulData;					//	unsigned long型
		float			fData;					//	float型
		double			dData;					//	double型
		LONGLONG		llData;					//  long long型
		ULONGLONG		ullData;				//  unsigned long long型
		long			lCB;					//	共有メモリCB
		long			lCW;					//	共有メモリCW
		CHNL_BYTE		uCHN_B;					//	WORD_BYTE変換
	} data;
}NUM_NUM, *PNUM_NUM;

//	==== フォント ====
#define FONT_NAME_LENGTH			32			//	フォント名の長さ

#pragma pack()

#endif	//!_PNLCOMM_INC



#pragma pack(2)
//	フォント指定構造体
typedef struct _IPSS_FONT {
#ifdef _UNICODE
	TCHAR szFontName[FONT_NAME_LENGTH+1];		 //	 フォント名
#else
	TCHAR szFontName[(FONT_NAME_LENGTH+1)*2];		 //	 フォント名
#endif
	short nFontPoint;							//	フォントのポイント数
	WORD wFontStyle;							//	フォントスタイル
	BYTE bFontColor;							//	フォントの色
} IPSS_FONT, *PIPSS_FONT;

typedef struct _IPSS_CAPTION{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short yyy : 4;						//	予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short yyy : 4;						//	予約(0固定)
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
#endif /* CPU_BIGEND */
	IPSS_FONT font;							   //  フォント情報
}IPSS_CAPTION,*PIPSS_CAPTION;

typedef struct _ISS_MACRO {
	ULONG ulByteSize;			// pDataのバイトサイズ
	void *pBuf;					// データ格納エリア
}IPSS_MACRO,*PIPSS_MACRO;



#ifdef _LINUX
/*****************************************************************************/
/* NS_V11-111対策 BMPヘッダー情報 2001.06.11 T.Shimizu */
typedef struct _LABEL_BMP {
	BYTE	BMPHEAD[14];
	BYTE	BMPSIZE[14];
	WORD	BmpBitCnt;
	BYTE	BMPINFO[24];
	BYTE	FontCol[4];
	BYTE	BackCol[4];
} LABEL_BMP, *PLABEL_BMP;
/*****************************************************************************/

/*****************************************************************************/
/* Fins Macro入力パラメータ用構造体定義(V3.0) 2002.09.24 add by S.Nakata	*/
/*****************************************************************************/
typedef struct _FINS_INPUT {
	BYTE	bSlaveFlag		;		///< DeviceNetｽﾚｰﾌﾞﾌﾗｸﾞ
	BYTE	nSlaveNodeAddr;			///< デバイスネットスレーブノードアドレス（０～６３）
} FINS_INPUT, *PFINS_INPUT;
#endif /* LINUX */

// Macro実行位置
#define IPSS_MACRO_PROJECT_LOAD			0
#define IPSS_MACRO_PROJECT_UNLOAD		1
#define IPSS_MACRO_PROJECT_CYCLIC		2
#define IPSS_MACRO_PROJECT_TIMEEVENT	3
#define IPSS_MACRO_PROJECT_ALARMON		4
#define IPSS_MACRO_PROJECT_ALARMOFF		5
#define IPSS_MACRO_PAPGE_LOAD			10
#define IPSS_MACRO_PAGE_UNLOAD			11
#define IPSS_MACRO_PAGE_CYCLIC			12
#define IPSS_MACRO_CLICK_ON				20	// Click ON時実行マクロ
#define IPSS_MACRO_CLICK_OFF			21	// Click OFF時実行マクロ
#define IPSS_MACRO_BEFORE_INPUT			22	// 数値・文字入力前実行マクロ
#define IPSS_MACRO_BEFORE_WRITE			23	// 数値・文字書込み前実行マクロ
#define IPSS_MACRO_AFTER_WRITE			24	// 数値・文字書込み後実行マクロ
#define IPSS_MACRO_VALUE_CHANGE			25	// 数値・文字値変化時実行マクロ
#define IPSS_MACRO_LIST_SELECT			26	// リスト選択実行マクロ
#define IPSS_MACRO_ALARM_CLICK			30	// アラーム表示クリック実行マクロ
#define IPSS_MACRO_ALARM_SELECT			31	// アラームリスト選択実行マクロ
#define IPSS_MACRO_ADDRESS_ON			40	// [NSV720]アドレス ON時 2008.2.19
#define IPSS_MACRO_ADDRESS_OFF			41	// [NSV720]アドレス OFF時 2008.2.19

#define IPSS_EVENT_ADDRESS_ON			40	// [NSV720]アドレス ON時 2008.2.19
#define IPSS_EVENT_ADDRESS_OFF			41	// [NSV720]アドレス OFF時 2008.2.19

///////////////////////////////////
/// [NSV820] デバイスデータ転送時エラー定義
enum e_TransError {
		IPSS_DEVTRANS_NO_ERROR=0			// 正常
	,	IPSS_DEVTRANS_ERROR_COMMREAD=50		// データ読み込み時エラー
	,	IPSS_DEVTRANS_ERROR_COMMWRITE		// データ書込み時エラー
	,	IPSS_DEVTRANS_ERROR_DATASIZE		// 指定デバイスのサイズエラー
	,	IPSS_DEVTRANS_ERROR__MAX			//
};

#pragma pack()

////////////////////////////////////////////////////////////////////////////////
// IPSS 便利関数・マクロ定義
////////////////////////////////////////////////////////////////////////////////

/// アロケートメモリ開放用マクロ
#define IPSS_MEM_FREE( p ) if( p ){ free( ( void* )p ); p = NULL;}
/// ファイルクローズ用マクロ
#define IPSS_FILE_CLOSE( p ) if( p ){ fclose( p ); p = NULL;}
/// delete用マクロ
#define IPSS_MEM_DELETE( p ) if( p ){ delete( p ); p = NULL;}

#ifndef _LINUX
	/// レジストリクローズ用マクロ
	#define IPSS_REG_CLOSE( p ) if( p ){ RegCloseKey( p ); p = NULL;}
#endif	// _LINUX


////////////////////////////////////////////////////////////////////////////////
// IPSS関数定義
////////////////////////////////////////////////////////////////////////////////

void* WINAPI IPSSGetMyData( void *pHandle );
int WINAPI IPSSGetCurrentLanguage( void *pHandle );
int WINAPI IPSSGetLanguageNum( void *pHandle );
void WINAPI IPSSDeviceAdrCopy2NumDefault( void *pHandle, PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV);
void WINAPI IPSSDeviceAdrCopy2NumDefaultEx( void *pHandle, PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV,long lCnt);
int WINAPI IPSSIsNumrSet( PNUM_NUM_RUN pnumrV);
short WINAPI IPSSIsNumrData( PNUM_NUM_RUN pnumrV, void *pvData);
short WINAPI IPSSSetNumrData( void *pHandle, PADDRESS_NUM paddressV, PNUM_NUM_RUN pnumrV,  WORD wType);

/// [NSV800] モニタ登録時にデータ型を渡す（1ワードか、2ワードか）
void WINAPI IPSSDeviceAdr2Local( void *pHandle, PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV, int nDataType );
void WINAPI IPSSDeviceAdr2LocalEx( void *pHandle,PNUM_NUM_RUN pnumrV,PADDRESS_NUM paddressV ,long lOffset, int nDataType );

WORD WINAPI IPSSIsNumrDisp( PNUM_NUM_RUN pnumrV );
WORD WINAPI IPSSIsNumrValid( PNUM_NUM_RUN pnumrV );
void WINAPI IPSSGetMyRect( void *pHandle, RECT *pRect );

#ifndef _LINUX
int WINAPI IPSSVsmSetCWStringU( void *pHandle, long lAdrs, unsigned long ulLen,	_TCHAR *pszData, int nPC);
int WINAPI IPSSVsmSetCWStringM( void *pHandle, long lAdrs, unsigned long ulLen,	char *pszData, int nPC); 
#endif

int WINAPI IPSSPnlCommandButton( void *pHandle, int nAction,int nNewPage);
int WINAPI IPSSPnlCommandButtonNew( void *pHandle, int nAction,int nNewPage,int nPara1,int nPara2);

#ifndef _LINUX
WORD WINAPI IPSSVsmGetSB( void *pHandle, long lAdrs, int nPC);
WORD WINAPI IPSSVsmGetSW( void *pHandle, long lAdrs, int nPC);
WORD WINAPI IPSSVsmGetCB( void *pHandle, long lAdrs, int nPC);
void WINAPI IPSSVsmGetCW(void *pHandle, long lAdrs, unsigned long ulSize, void *pData, int nPC);
WORD WINAPI IPSSVsmGetCWWord( void *pHandle, long lAdrs, int nPC);
short WINAPI IPSSVsmGetCWShort(void *pHandle, long lAdrs, int nPC);
long WINAPI IPSSVsmGetCWLong( void *pHandle, long lAdrs, int nPC);
unsigned long WINAPI IPSSVsmGetCWULong( void *pHandle, long lAdrs, int nPC);
float WINAPI ISPPVsmGetCWFloat( void *pHandle, long lAdrs, int nPC);
void WINAPI IPSSVsmGetCWStringU( void *pHandle, long lAdrs, long lLen, _TCHAR *pszData, int nPC);
void WINAPI IPSSVsmGetCWStringM( void *pHandle, long lAdrs, long lLen, char *pszData, int nPC);
#endif

int WINAPI IPSSVsmSetSB( void *pHandle, long lAdrs, WORD wData, int nPC);
int WINAPI IPSSVsmSetSW( void *pHandle, long lAdrs,	WORD wData, int nPC);

#ifndef _LINUX
int WINAPI IPSSVsmSetCB( void *pHandle, long lAdrs, WORD wData, int nPC);
#endif

int WINAPI IPSSVsmSetCW( void *pHandle,	long lAdrs,	unsigned long ulSize, void *pData, int nPC);
int WINAPI IPSSVsmSetCWWord( void *pHandle,	long lAdrs,	WORD wData,	int nPC);
int WINAPI IPSSVsmSetCWShort( void *pHandle, long lAdrs, short sData, int nPC);

#ifndef _LINUX
int WINAPI IPSSVsmSetCWLong( void *pHandle, long lAdrs, long lData, int nPC);
int WINAPI IPSSVsmSetCWULong( void *pHandle, long lAdrs, ULONG ulData, int nPC);
int WINAPI IPSSVsmSetCWFloat( void *pHandle, long lAdrs, float fData, int nPC);
#endif

int WINAPI IPSSInputTime( void *pHandle,  WORD wType, WORD wKeyboard, SYSTEMTIME *stNew, RECT *prBounds,	RECT *prectFrame);
int WINAPI IPSSInputPassword( void *pHandle, WORD nPassword, RECT *rBounds, RECT *prectFrame);
bool WINAPI IPSSPnlisUsingPWD_DLG( void* pHandle );
bool WINAPI IPSSPnlisPartsPWD_DLG( void* pHandle );
bool WINAPI IPSSPnlisUsingPWD_POP( void* pHandle );
bool WINAPI IPSSPnlisUsingPWD_POP();
bool WINAPI IPSSKeyIgnorePWD_POP(short nWcnt);

#ifndef _LINUX
void WINAPI IPSSPNLReadAndDraw( void *pHandle );
int WINAPI IPSSVsmGetAndResetCB( void *pHandle, long lAdrs, int nPC);
int WINAPI IPSSVsmReverseCB( void *pHandle,	long lAdrs, int nPC);
#endif

WORD WINAPI IPSSIsNumrValid( PNUM_NUM_RUN pnumrV);
WORD WINAPI IPSSIsNumrDisp( PNUM_NUM_RUN pnumrV);
short WINAPI IPSSIsNumrData( PNUM_NUM_RUN pnumrV, void *pvData);
short WINAPI IPSSIsNumData( PNUM_NUM pnumV, void *pvData);
double WINAPI IPSSIsNumrDouble(	PNUM_NUM_RUN pnumrV);
double WINAPI IPSSIsNumDouble( PNUM_NUM pnumV);
double WINAPI IPSSIsNumrDoubleByte( PNUM_NUM_RUN pnumrV, unsigned short);
double WINAPI IPSSIsNumrDoubleINT64( PNUM_NUM_RUN pnumrV, unsigned short);
double WINAPI IPSSIsNumrDoubleLREAL( PNUM_NUM_RUN pnumrV);
int WINAPI IPSSIsNumrSet( PNUM_NUM_RUN pnumrV);
int WINAPI IPSSDeviceWriteAddress( void *pHandle, PADDRESS_NUM paddressV, ULONG ulData, WORD wNum);
int WINAPI IPSSDeviceWriteAddressNum( void *pHandle, PADDRESS_NUM paddressV, PNUM_NUM pnumV, WORD wNum);
void* WINAPI IPSSSYSGetGlobalHandle( void *hWindow );
void* WINAPI IPSSSYSGetWindowHandle( void *hGlobal );
void WINAPI IPSSDispBack( void *pHandle,  RECT *rBounds, RECT *prectFrame);
void WINAPI IPSSDispAllPageRect( void *pHandle,	 RECT *rBounds, RECT *prectFrame,long lDispIndex);
void WINAPI IPSSDispAllPage( void *pHandle,	 int nType, RECT *prectFrame);
void WINAPI IPSSPartsSetRadio( void *pHandle, WORD wIndex);
void WINAPI IPSSPartsStartFlicker( void *pHandle, WORD wType);
void WINAPI IPSSPartsEndFlicker( void *pHandle );
void WINAPI IPSSDispFlicker( void *pHandle,AGSWINDOW_SYS *agsGS,RECT *rBounds,RECT *pInside, RECT *prectFrame,int nType,WORD wFlickerIndex);
int WINAPI IPSSPasswordStringCheck( void *pHandle, WORD nPassword);
void WINAPI IPSSGetMyRect( void *pHandle, RECT *pRect );
void WINAPI IPSSGetMyFrame( void *pHandle, RECT *pRect );
void WINAPI IPSSDispAllPageRect( void *pHandle, HWND hWnd,	RECT *rBounds, RECT *prectFrame);
int WINAPI IPSSGenifaGetAgs( void *pHandle, AGSWINDOW_SYS **agsGS);
void WINAPI IPSSReadAndDraw( void *pHandle );
int WINAPI IPSSGetDrawPreference( void *pHandle );
int WINAPI IPSSGetSignalError( void *pHandle );
int WINAPI IPSSGetAtDraw( void *pHandle );
int WINAPI IPSSMsbYesNoID( void *pHandle, ULONG dwMsg);
int WINAPI IPSSMsbYesNoString( void *pHandle, _TCHAR *pszString);
int WINAPI IPSSMsbYesNoID1String( void *pHandle, ULONG dwMsg, _TCHAR *pszString);
void WINAPI IPSSMsbContinueID2String( void *pHandle, ULONG dwMsg,
							_TCHAR *pszString1, 	_TCHAR *pszString2);
void WINAPI IPSSMsbContinueID( void *pHandle, ULONG dwMsg );
int WINAPI IPSSLoadString( void *pHandle, ULONG dwMsg, _TCHAR *pszString );
void WINAPI IPSSDrawBox( void *pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS,
						RECT *r, RECT *Inside, short nType, short nMainColor,
						short nSubColor, short nFrameSize, short nUpperLeftColor,
						short nLowerRightColor, short nEdgeColor );
void WINAPI	 IPSSDrawCaption( void *pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS,
						RECT *r, IPSS_CAPTION *pCaption, TCHAR *pszString );
int WINAPI IPSSKeyboard( HWND hWnd, void *pHandle, WORD wType, WORD wPosition,
							WORD wXpos,WORD wYpos,RECT *pBounds, RECT *pFrame);
int WINAPI IPSSTenKeyboard( HWND hWnd, void *pHandle, WORD wType,
							WORD wPosition,WORD wXpos,WORD wYpos, RECT *pBounds, RECT *pFrame, 
							_TCHAR *pszUpper, _TCHAR *pszLower,_TCHAR *pszVal);
int WINAPI IPSSEntryCursorParts( void *pHandle );
int WINAPI IPSSCancelCursorParts( void *pHandle );
int WINAPI IPSSEntryAlarmParts( void *pHandle );
int WINAPI IPSSCancelAlarmParts( void *pHandle );
int WINAPI IPSSEntryGroupParts( void *pHandle, WORD wGroupNo );
int WINAPI IPSSCancelGroupParts( void *pHandle );
void WINAPI IPSSDispClip( void *pHandle,AGSWINDOW_SYS *agsGS,RECT *pFrame);
int WINAPI IPSSGetUnitData(void *pHandle,WORD wUnitNo,NUM_NUM *numProp,NUM_NUM *numOfst,TCHAR *szUnitName);
int WINAPI IPSSStartInputMode(void *pHandle, int nType,int nSubType,int nMax);
int WINAPI IPSSIsInputMode(void *pHandle );
void WINAPI IPSSGetInputData(void *pHandle,TCHAR *szBuf,WORD *wCursorPos);
void WINAPI IPSSDrawInputArea(void *pHandle,short nType);
int WINAPI IPSSGetCaptionMode(void *pHandle);
void WINAPI IPSSChangeDeviceString(void *pHandle,ADDRESS_NUM *addr,TCHAR *szDev,int szAddString); // アドレス文字列のサイズ情報引数を追加 2008.01.28
int WINAPI IPSSMsbConfirmID( void *pHandle, short nID );
void WINAPI IPSSGetMousePosition(void *pHandle,WORD *wX,WORD *wY);
void WINAPI IPSSEndInputMode(void *pHandle);

// 2004-06-01	データログの読み出しのポップアップ高速化
//int WINAPI IPSSPopUpMenu(void *pHandle,int nMenuCnt,int nDirection,LPCTSTR *szItem,RECT *pBounds,RECT *pFrame);
int WINAPI IPSSPopUpMenu(void *pHandle,int nMenuCnt,int nDirection,LPCTSTR *szItem,RECT *pBounds,RECT *pFrame, int nExtFunc = 0, void *pExtFunc = NULL);

/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない start*/
int WINAPI IPSSPopUpMenuSel(void *pHandle,int nMenuCnt,int nDirection,LPCTSTR *szItem,RECT *pBounds,RECT *pFrame,int nFlags[]);
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/
int WINAPI IPSSCallUserDllFunc(void *pHandle,short nCommand,TCHAR *pszDll,WORD wDrawType);
int WINAPI IPSSHardCopy(void *pHandle,TCHAR *szTitle,TCHAR *szDateTime);
void* WINAPI IPSSGetAlarmData(void *pHandle);
TCHAR* WINAPI IPSSGetProjectPath( void *pHandle );
int WINAPI IPSSGetAlarmString( void *pHandle, WORD wID, WORD wLang, TCHAR *pszString);
// 2007.05.08 きれいなフォント対応 背景色を渡すように変更
void WINAPI IPSSDrawCaptionEx( void *pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *r, IPSS_CAPTION *pCaption,	 TCHAR *pszString, short *nFont, short nBackColor );
void WINAPI IPSSDrawCaptionEx2( void *pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *r, IPSS_CAPTION *pCaption,  TCHAR *pszString, short *nFont, short nBackColor);
int WINAPI IPSSIsTestMode(void *pHandle );
_TCHAR* WINAPI IPSSGetProjectFileName( void *pHandle );
int WINAPI IPSSChangeDeviceAddress(void*,TCHAR*,WORD,ADDRESS_NUM* );
HANDLE* WINAPI IPSSGetVlapiHandle( void *pHandle );
void WINAPI IPSSSetBarPosition( void *pHandle, short sOld, short sTemp );
void WINAPI IPSSWaitForSingleObject( void *pHandle );
void WINAPI IPSSReleaseMutex( void *pHandle );

#ifndef	_LINUX
ULONG WINAPI IPSSVsmRead(void *pHandle, ULONG ulType, ULONG ulTop, ULONG ulNum, short *psRet, int nPC);
#endif

void WINAPI IPSSGetSystemAddress( void *pHandle, LONG *lCB, LONG *lCW );
FILE* WINAPI IPSSfopen( TCHAR *pszFileName, TCHAR *pszMode );
int WINAPI IPSSfclose( FILE *fp);
size_t WINAPI IPSSfread( void *buffer, size_t size, size_t count, FILE *fp);
int WINAPI IPSSfseek( FILE *fp, long offset, DWORD origin );
void WINAPI IPSSSetBackImageFile( void *pHandle, TCHAR *pszImageFile );
void WINAPI IPSSSetExtData( void *pHandle, short nSize, ULONG *lData );
void WINAPI IPSSGetExtData( void *pHandle, short *nSize, ULONG *lData );
int WINAPI IPSSGetGenifaHandle( void *pHandle, AGSWINDOW_SYS **agsGS );
void WINAPI IPSSGetBackImageFile( void *pHandle, TCHAR *pszImageFile );
void WINAPI IPSSSetMyExUsrData( void* pHandle , DWORD dwLength , void* vpBuff );
void* WINAPI IPSSGetMyExUsrData( void* pHandle , DWORD *dwLength , void** vpBuff );
HWND WINAPI IPSSGetWindowsHandle( void *pHandle );

int WINAPI IPSSCallMacroProgram(void *pHandle,void *pMacro,short nPage,short nID,short nEvenNo,void *inpData);
int WINAPI IPSSMacroError(void *pHandle,int nErrorNo,int nEventNo);
short WINAPI IPSSGetMemData(void *pHandle,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, int nDataType, bool noRetry );
//short WINAPI IPSSGetMemAddressData(void *pHandle,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry);
//short WINAPI IPSSGetMemTagData(void *pHandle,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry );
short WINAPI IPSSSetMemData(void *pHandle,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, int nDataType, bool noRetry );
//short WINAPI IPSSSetMemAddressData(void *pHandle,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry);
//short WINAPI IPSSSetMemTagData(void *pHandle,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry);
short WINAPI IPSSGetPartsRectByID(void *pHandle,short nID,rect *r);
short WINAPI IPSSSetPartsRectByID(void *pHandle,short nID,rect *r);
short WINAPI IPSSSetPolyPointsByID(void *pHandle,short nID,short nPoints,short *nPts);
HWND WINAPI IPSSGetHwnd(void *pHandle);
long WINAPI IPSSSendData2Parts(void *pHandle,short nWindow,short nAction,void *pDat);
long WINAPI IPSSSetFocus(void *pHandle,short nID);
void WINAPI IPSSCountLocalDev(void *pHandle,PADDRESS_NUM pAddressV);
BOOL WINAPI IPSSIsPopupWindow(void *pHandle,short nPage);
int WINAPI IPSSSetViewPos(void *pHandle,long x,long y);
int WINAPI IPSSClearLog(void *pHandle,int nType);
void* WINAPI IPSSGetTrendData(void *pHandle);
void* WINAPI IPSSGetDBlockData(void *pHandle);
int WINAPI IPSSAccessTrendData(void *pHandle,short nType,short nGroup);
long WINAPI IPSSSendClick(void *pHandle,short nPage,long x,long y);

void IPSSSetOverDrawType( void* pHandle, int nOverDrawType );

/// WCHAR用画像表示関数
void WINAPI IPSSDispImageFile( void *pHandle, AGSWINDOW_SYS *agsGS, TCHAR *pszFileName, RECT *rBox, WORD wOption, short nVPos, short nHPos );
/// char用画像表示関数
void WINAPI IPSSDispImageFile( void *pHandle, AGSWINDOW_SYS *agsGS, char* pszFileName, RECT *rBox, WORD wOption, short nVPos, short nHPos );

void WINAPI IPSSDispMemBmp( void *pHandle, AGSWINDOW_SYS *agsGS, void *pData, RECT *rBox, BOOL bRealSize, short nVPos, short nHPos );
void WINAPI IPSSTimeToSystemTime(time_t *t,LPSYSTEMTIME st);
int WINAPI IPSSSaveDataLog(void *pHandle,short nType);
int WINAPI IPSSAccessDBlock(void *pHandle,short nType,short nNo);
int WINAPI IPSSControlBuzzer(void *pHandle,int nOnOff);		// 2000.2.15
int WINAPI IPSSGetMyID(void *pHandle);
int WINAPI IPSSChangeDeviceStringOffset( void *pHandle, ADDRESS_NUM *padnumData, TCHAR *pszBuf, long lOffset);
BOOL WINAPI IPSSStartClip(void* pHandle,AGSWINDOW_SYS *agsGS,RECT *rBox,rect *rOrgClip);			//(o)クリップされる前の領域
int WINAPI IPSSGetMyPageNo(void *pHandle);
// 2007.05.09 きれいなフォント対応 描画する文字列を渡す
int WINAPI IPSSGetFontHeight( void* pHandle, IPSS_CAPTION* pCaption, TCHAR* szString );
int WINAPI IPSSMessageBox(void *hWindow,_TCHAR *pszMessage,_TCHAR *pszTitle,UINT flag);
void WINAPI IPSSSetInputPopwPosition(void *pHandle,WORD wPosition,WORD wXpos,WORD wYpos);
int WINAPI IPSSIsLocalAddress(unsigned short nType);
int WINAPI IPSSIsLocalDevice(void *pHandle, ADDRESS_NUM *aNum);
void WINAPI IPSSInitInputStrings(void *pHandle,_TCHAR *szStr);
void WINAPI IPSSSetInputCurPos(void *pHandle, int index);
void WINAPI IPSSSetStrIOInput(void* pHandle, short flag);
short WINAPI IPSSGetStrIOInput(void* pHandle);
bool WINAPI	IPSSIsByteAddressNum( PADDRESS_NUM paddressV );
bool WINAPI IPSSIsWordAddressNum( PADDRESS_NUM paddressV );
bool WINAPI IPSSIsLongAddressNum( PADDRESS_NUM paddressV );
bool WINAPI	IPSSIsLongLongAddressNum( PADDRESS_NUM paddressV );
short WINAPI IPSSCheckDataType( void *pHandle, PADDRESS_NUM paddressV, long lPoints, long lOffset, int nDataType );
void WINAPI IPSSConfirmDataTypeError( PADDRESS_NUM paddressV );

int WINAPI	IPSSCheckHostType(int hostId);
BOOL WINAPI IPSSCheckNexHost(WORD wHostId);
int WINAPI IPSSGetTagName(void *pHandle, PADDRESS_NUM paddressV, char* tagName, int tagNameSize);
int WINAPI IPSSGetTagType(void *pHandle, PADDRESS_NUM paddressV, int &nDataType, DWORD &dwArrayElementNum);
int WINAPI IPSSChangeDataTypeToDataSize(void *pHandle, int nDataType);

#ifdef _LINUX
long CheckCheckSum(CHAR *pszFileName);	//CheckSum
#else /* _LINUX */
long CheckCheckSum(_TCHAR *pszFileName);	//CheckSum
#endif /* _LINUX */

/* Endian変換 */
void IPSSChgEndian32( long *Num );
void IPSSChgEndian16( short *Num );
void IPSSChgEndianAdr( ADDRESS_NUM *Adr );


#ifdef _PNLCOMM_INC
void IPSSChgEndianTbl( PANEL_TABLE_USER *Tbl, short nFlg );
void IPSSChgEndianPnl( PANEL_DATA *Pnl );
void IPSSChgEndianPag( PAGE_FILE_HEAD *Pag );
void IPSSChgEndianPageOption(PAGE_FILE_HEAD_OPTION *Pag);	// 2007.01.08 [NSV700] Added by zzl 
void IPSSChgEndianOverLapParts( void *pBuf );				// 2008.07.15 [NSV810]NS15画面切換性能改善対応
void IPSSChgEndianPageFileParts( void *pBuf, WORD nNum );	// 2008.08.04 [NSV810]NS15画面切換性能改善対応
void IPSSChgEndianPrj( PROJECT_FILE *Prj );
void IPSSChgEndianShape( PANEL_SHAPE *Shpae );
void IPSSChgEndianCap1( PANEL_CAPTION1 *Cap1 );
void IPSSChgEndianCap2( PANEL_CAPTION2 *Cap2 );
void IPSSChgEndianCap3( PANEL_CAPTION3 *Cap3 );
void IPSSChgEndianCap4( PANEL_CAPTION4 *Cap4 );
void IPSSChgEndianCap5( PANEL_CAPTION5 *Cap5 );
#endif

/* 仮想キー関連 */
void FK_ChangeKey( HWND hwnd );
BOOL FK_GetKeyCaption( TCHAR *szBuf, WORD wKeyID );
void FK_SetAndSendKey( HWND hwnd, WPARAM wParam, WORD wType );
void TK_ChangeKey( HWND hwnd );
BOOL TK_GetKeyCaption( TCHAR *szBuf, WORD wKeyID );
void TK_SetAndSendKey( HWND hwnd, WPARAM wParam, WORD wType );
void KK_Init( void );
void KK_ChangeDisp( HWND hwnd );
BOOL KK_GetKeyCaption( TCHAR *szBuf, WORD wKeyID );
void KK_SetAndSendKey( HWND hwnd, WPARAM wParam, WORD wType );
BOOL KK_KeyOn( HWND hwnd, WORD nID );

/* 画面番号チェック */
/* --- ChekPage.ipp --- */
short IPSSIsSystemMenu( void* pHandle, int nPage );
short IPSSIsPopupPage( void* pHandle, int nPage );

/* SW BCD変換 */
/* --- ipssapi.ipp --- */
short IPSSPNLConvBcd2BinShortForSW(WORD wBCD, short *psResult);
short IPSSPNLConvBin2BcdShortForSW(short sBIN, WORD *pwResult);
short IPSSPNLConvBcd2BinLongForSW(DWORD dwBCD, long *plResult);
short IPSSPNLConvBin2BcdLongForSW(long lBIN, DWORD *pdwResult);
short IPSSGetSwBcdBinMode(void* pHandle);

/* check file existance 2000.10.6 s.nakamura */
/* --- ipssapi.ipp --- */
short IPSSChkScreenExist(short nNumber);

/* 00.10.16 K.Konomi 追加 */
int WINAPI IPSSCheckTenkeyInput(void *pHandle);
/* 00.10.31 K.Konomi 追加 */
BOOL WINAPI IPSSPopupOpened(void *pHandle);

/// WORD型のBCD → バイナリ変換処理
short WINAPI IPSSConvBcd2Bin(WORD wBCD,short nSign,short nFlag, short *fErr,short nKeta);
/// ULONG型のBCD → バイナリ変換処理
long WINAPI IPSSConvDBcd2Bin(unsigned long ulBCD,short nSign,short nFlag,short *fErr,short nKeta);

#ifdef _LINUX
/* 00.12.1 K.Konomi 追加 */
short WINAPI IPSSCheckMyRectClipped(void* pHandle,RECT *rBox);
/* 01.06.27 add by S.Nakata(S)	*/
long WINAPI IPSSGetInputUnicode(void *pHandle);
/* 01.06.27 add by S.Nakata(E)	*/

/* 以降、Ver2.00用に追加 */
/*****************************************************************************/
/* ビデオ制御情報 */
/*****************************************************************************/

												// 画質調整 : nOption1
#define VIDEO_DISP_INTENCITY	0				// 輝度
#define VIDEO_DISP_BRIGHT		1				// 明るさ
#define VIDEO_DISP_DENSITY		2				// 色の濃さ
#define VIDEO_DISP_CLEARITY		3				// 色合い
#define VIDEO_DISP_OUTLINE		4				// 輪郭
#define VIDEO_DISP_RGB_R		11				// RGB調整(赤)
#define VIDEO_DISP_RGB_G		12				// RGB調整(緑)
#define VIDEO_DISP_RGB_B		13				// RGB調整(青)

												// 画質調整 : nOption2
#define VIDEO_CHANGE_P10		0				// +10
#define VIDEO_CHANGE_P1			1				// +1
#define VIDEO_CHANGE_M1			2				// -1
#define VIDEO_CHANGE_M10		3				// -10
#define VIDEO_CHANGE_ON			4				// ON
#define VIDEO_CHANGE_OFF		5				// OFF

#define VIDEO_CNS_ENT			0				//	Enter
#define VIDEO_CNS_TRIG			1				//	トリガー
#define VIDEO_CNS_ESC			2				//	Escape
#define VIDEO_CNS_RIGHT			3				//	右
#define VIDEO_CNS_UP			4				//	上
#define VIDEO_CNS_DOWN			5				//	下
#define VIDEO_CNS_LEFT			6				//	左
#define VIDEO_CNS_SHIFT			7				//	Shift
#define VIDEO_CNS_F1			8				//	F1

#define VIDEO_TYPE_4CH			1				// 4ch(RGB無し)ﾎﾞｰﾄﾞ
#define VIDEO_TYPE_2CH			3				// 2ch(RGB付き)ﾎﾞｰﾄﾞ

/*****************************************************************************/
/* ビデオ制御戻り値 */
/*****************************************************************************/
#define ERR_VIDEO_NOBORD	10
#define ERR_VIDEO_PARAM		11
#define ERR_VIDEO_NOBORD2	12
#define ERR_VIDEO_NOPRG		20
#define ERR_VIDEO_CFOPEN	21
#define ERR_VIDEO_CFWRITE	22
#define ERR_VIDEO_ANIM		23
#define ERR_VIDEO_CAPMEM	24
#define ERR_VIDEO_CAPPART	25
#define ERR_VIDEO_CAPTURE	99

/*****************************************************************************/
/* 時間フォーマット文字列のオフセット */
/*****************************************************************************/
#define TIMEOFFSET			45
#define DATE_STARTID			24000

/*****************************************************************************/
/* NSV6:テンポラリ入力中状態 */
/*****************************************************************************/
#define TMPIN_NOSET			0								///< テンポラリ入力中では無い
#define TMPIN_SET			1								///< テンポラリ入力中だが表示部品が無い
#define TMPIN_PARTS			2								///< テンポラリ入力中で表示部品有り
#define TMPIN_INPUT			3								///< テンポラリ入力中で文字入力有り(入力中表示のみ)
#define TMPIN_CALCEL		4								///< テンポラリ入力状態終了要求
/* NSV6:テンポラリ入力タイプ */
#define TMPTYPE_INPUT		1								///< 入力中文字列
#define TMPTYPE_MAX			2								///< 入力最大値
#define TMPTYPE_MIN			3								///< 入力最小値

/* NSV6:テンポラリ入力変更種別 */
#define TMPCHG_START		1								///< テンポラリ入力開始
#define TMPCHG_INPUT		2								///< 文字列入力あり
#define TMPCHG_END			3								///< テンポラリ入力終了
#define TMPCHG_INIT			4								///< テンポラリ入力初期化（この時はキャンセル処理しない）


////////////////////////////////////////////////////////////////////////////////
//	IPSS関数追加分１
////////////////////////////////////////////////////////////////////////////////
void IPSSDrawAddress(HWND hWnd,AGSWINDOW_SYS *agsGS, RECT *r,TCHAR *pszString );
ULONG IPSSGetTenKeybordID(VOID *PnlHandle,WORD wType,_TCHAR *pszVal);
void* IPSSTempKeyInputString(void *pHandle, IPSS_CAPTION *Caption, _TCHAR *szNum);

short IPSSVideoError(void *pHandle, short nErrCode, short nCtrl);
short IPSSVideoCaption(void *pHandle, WORD wCmdType, short nCapMode, short nFileMode,
					  TCHAR *pFileA, TCHAR *pFileB, TCHAR *pFileC, TCHAR *pFileD );
short IPSSVideoDispControl(void *pHandle, WORD wCmdType, short nVtrlType, short nData );
short IPSSSensorConsoleOutput(void *pHandle, WORD wCmdType, short nType );
int IPSSVideoInputType(void *pHandle);

short WINAPI IPSSIsPartsChanged(void *pHandle);

short WINAPI IPSSSendReciveCommand(void *pHandle,void *pString);
short IPSSFinsMacroStructToStr( void *pHandle,
short sNet,	 short sNode,  short sUnit,	 void * pVal,  short sS_leng,short sSource,short sRes_offset,
short sRes_Leng,  PADDRESS_NUM paddressV,  BOOL bIcf, void *pString );

// 2003-02-26	add by S.Nakata
int IPSSStrToEchoAsta(	void	*pHandle,_TCHAR		*pszString,_TCHAR	*pszInput,size_t	nStrLen );
// 2003-02-26	End

////////////////////////////////////////////////////////////////////////////////
//	数値の型定数定義
////////////////////////////////////////////////////////////////////////////////

// NSV5
#define IPSS_NUM_SEL_INT		0		/* 0:符号付きﾜｰﾄﾞ */
#define IPSS_NUM_SEL_UINT		1		/* 1:符号なしﾜｰﾄﾞ */
#define IPSS_NUM_SEL_DINT		2		/* 2:符号付き2ﾜｰﾄﾞ */
#define IPSS_NUM_SEL_UDINT		3		/* 3:符号なし2ﾜｰﾄﾞ */
#define IPSS_NUM_SEL_REAL		4		/* 4:実数 */
#define IPSS_NUM_SEL_BCD2		5		/* 5:BCD */
#define IPSS_NUM_SEL_BCD2L		6		/* 6:BCD2ﾜｰﾄﾞ */
#define IPSS_NUM_SEL_BCD1S		7		/* 7:符号付きBCD(F) */
#define IPSS_NUM_SEL_BCD1SL		8		/* 8:符号付きBCD2ﾜｰﾄﾞ(F) */
#define IPSS_NUM_SEL_BCD2S		9		/* 9:符号付きBCD(1) */
#define IPSS_NUM_SEL_BCD2SL		10		/* 10:符号付きBCD2ﾜｰﾄﾞ(1) */
#define IPSS_NUM_SEL_SINT		11		/* 11:符号付き1バイトワード */
#define IPSS_NUM_SEL_USINT		12		/* 12:符号なし1バイトワード */
#define IPSS_NUM_SEL_LINT		13		/* 13:符号付き8バイトワード */
#define IPSS_NUM_SEL_ULINT		14		/* 14:符号なし8バイトワード */
#define IPSS_NUM_SEL_LREAL		15		/* 15:符号付き8バイト実数 */

inline bool isnDataTypeBCD(WORD nDataType){
	return	((IPSS_NUM_SEL_BCD2 <= nDataType) && (nDataType <= IPSS_NUM_SEL_BCD2SL));
}

#define ADDR_CLEAR_BMP_TR		1900		// BMPｷｬｯｼｭ領域開放用監視ｱﾄﾞﾚｽ

////////////////////////////////////////////////////////////////////////////////
//	IPSS関数追加2
////////////////////////////////////////////////////////////////////////////////

long IPSSGetStrBmp( void ***pBmpTbl, FILE *fp, void *pCap, short nLang, short nDraw, short nON=0, void *pCapOn=NULL );
short IPSSReadStrBmp( void **pBmpTbl, long lBmpSize, FILE *fp, short nDraw );
short IPSSDispStrBmp( void *pHandle, AGSWINDOW_SYS *agsGS, short nFontCol, RECT *prBounds, void *pBmpFile, short nFrame );
void IPSSFreeStrBmp( void *pBmpFile );
int WINAPI IPSSIsWindowOnInput( void *pHandle );
short IPSSDrawCursor(void *pHandle, AGSWINDOW_SYS *agsGS, TCHAR *szInput, IPSS_CAPTION *pCaption, RECT rInside, short nAsta);
WORD PNLGetNsdVersion(void *pGlobal);
WORD IPSSGetVersionInfo(void *pHandle);
WORD IPSSGetProjectVersion(void *pHandle);
WORD IPSSGetProjectVersion();
short WINAPI IPSSIsCtrlFlag( PNUM_NUM_RUN pnumrV, WORD wABflag);
int IPSSNumericalForm(	void *pHandle,int nDataType,PNUM_NUM_RUN pnumrV,PNUM_NUM pnumInp);
int IPSSGetScaleFactor( void *pHandle,WORD wUnitNo,double *pdProp,double *pdOfst,_TCHAR *pszUnit );
void IPSSFlashImageMemory( void );
DWORD IPSSGetBmpTrans( TCHAR * );
// 2007.05.08 きれいなフォント対応 描画文字列を渡す
int WINAPI IPSSGetFontWidthForFlowString( void*, IPSS_CAPTION*, TCHAR* );

/* NS Ver5.1 追加IPSS関数 */
int WINAPI IPSSGetVideoColor(void *pHandle, short nOption);
short WINAPI IPSSGetVideoBoard(void *pHandle);
void WINAPI IPSSSetVideoDisp(void *pHandle, short nFlg);

/* NS Ver6 追加IPSS関数 */
short WINAPI IPSSOffsetRect(RECT *rSrc, RECT *rDst, RECT *rOffset );
void IPSSVECTBL_free( void );
short IPSSHostNoToNameOM( TCHAR *pszDev );
int IPSSSelectLogList( void *, short, RECT *, WCHAR *, WCHAR * );
long IPSSTrendLoad( void *, short, short, WCHAR *, void * );
long IPSSTrendLoadCsv( void *, short, short, RECT *, WCHAR *, WCHAR *, void * );
void IPSSTrendFreeCsv( void * );

short IPSSSetTempInput( void *, short, short );
short IPSSGetTempInput( void *, short );
short IPSSSetTempMyData( void *, short );
short IPSSSetTempChange( void *, short );
short IPSSGetTempChange( void * );
short IPSSSetTempStr( void *, TCHAR *, TCHAR *, TCHAR *, short );
short IPSSGetTempStr( void *, short, TCHAR *, WORD *, short * );
void  IPSSSetTempCursor( void *, WORD );
short IPSSSerchTempInput( void * );
short IPSSCheckTempFrame( void * );

short WINAPI IPSSGetInputBackColor( void * );
short WINAPI IPSSGetInputStringColor( void * );
short WINAPI IPSSGetNoInputFlag( void *, short );
short WINAPI IPSSGetNumInputMode( void * );

void PNLInitBcdBin(void *pprg);
int PNLCnvSWBcdBin(void *pprg, int nType, int nCnvType, void *pnNum);
int IPSSCnvSWBcdBin(void *pHandle, int nType, int nCnvType, void *pnNum);
int PNLCnvIndirectBcdBin(void *pprg, int nType, int nCnvType, void *pNum);
int IPSSCnvIndirectBcdBin(void *pHandle, int nType, int nCnvType, void *pNum);
int IPSSCnvIndirectBcdBinLong(void *pHandle, int nType, int nCnvType, void *pNum);

/// BCDBINARYコンバートタイプ
typedef enum {
	CNVTYPE_BCD2BIN = 0,
	CNVTYPE_BIN2BCD,
} BCDBIN_CONV_TYPE;

/// BCD/バイナリの区別
typedef enum {
	TYPE_DISP = 0,
	TYPE_POPUP,
	TYPE_PT,
	TYPE_DATE,
	TYPE_ALARM,
	TYPE_MACRO,
	TYPE_INDEX,
	TYPE_DATALOG,
	TYPE_PAGENO,
	TYPE_FILELINE,			/* リストの選択行 */
	TYPE_ALARMID,
	TYPE_ALARMOPT,
	TYPE_DATALOGCUR,
	TYPE_MACROINDIRECT,
	TYPE_DATABLOCK,
	TYPE_LINEDRAW,			/* NSV63:連続線部品 */
	TYPE_LOGIN,				/* NSV66:ﾛｸﾞｲﾝﾚﾍﾞﾙ */
	TYPE_SETTIME,			/* NSV660C:時刻合わせ */
	TYPE_CONTENTS,			/* NSV70: マルチコンテンツ部品 */
	TYPE_SCREENSAVER,
	TYPE_ALARMCLEAR,		/* NSV70:ｱﾗｰﾑｸﾘｱ */
} BCDBIN_PARTS_TYPE;

void IPSSDoCyclicMacroStart( void *pHandle, int nMode);
void IPSSDoCyclicMacroEnd( void *pHandle, int nMode );
BOOL IPSSDoCyclicMacroExec( void *pHandle );

short IPSSFsPlcEntrySend(  void *pHandle, short sHostID, char *cNTLK, short dataSize);
short IPSSCFPullOut( void* pHandle, BOOL bSysMenu );
#ifdef _LINUX
//====================================================
// [NSV3 Porting] USB hub implementation
// device[20] device path which is being linked
// key tells the validity of link
//====================================================
typedef struct IPSS_USB_DICT {
	char device[20];
	bool key;
}IPSS_USB_DICT;
short IPSSUSBPullOut( void* pHandle, BOOL bSysMenu );
void link_device(int count);
void remove_device(int count);
#endif
//====================================================
// [NSV3 Porting] added for mouse USB mouse detection
//====================================================
#ifdef _LINUX
void IPSSMouseDetection();
#endif /*_LINUX*/
//====================================================
// [NSV3 Porting] added for mouse USB keyboard detection
//====================================================
#ifdef _LINUX
void IPSSIsKeyboard();
void setKeymap(bool);
#endif /*_LINUX*/
void IPSSCheckCFRemain( void* pHandle );
void IPSSSetInputPopupType( void* pHandle, WORD wPos, short x, short y );

_TCHAR* WINAPI IPSSGetAlmIconFile(void *pHandle,unsigned short nID); 
_TCHAR* WINAPI IPSSGetTrendIconFile(void *pHandle,unsigned short nID); 
_TCHAR* WINAPI IPSSGetDBlkIconFile(void *pHandle,unsigned short nID); 

int IPSSSetReadyWriteAddress(void *pHandle, PNUM_NUM_RUN pnumInp);
void WINAPI IPSSMsbContinueIDUlong( void *pHandle,	ULONG dwMsg, ULONG dwPlace);

short IPSSSetCSVInfo( void* pHandle, WORD wID, WCHAR* pCSVpath );
short IPSSGetCSVInfo( void* pHandle, WORD wID, WCHAR* pCSVpath );

short IPSSGetPartsInMaster( void* pHandle );
int IPSSSetPlcData(void *pHandle, short h, short ch, long addr, short r, short n, short nFlag, void *pVal, int *mres, int *sres);
int IPSSGetPlcData(void *pHandle, short h, short ch, long addr, short r, short n, short nFlag, void *pVal, int *mres, int *sres);

void IPSSSetFinsErrorMode( void* pHandle, int nMode );
int IPSSGetFinsErrorMode( void* pHandle );
void IPSSGetFinsResponse( void* pHandle, int* mres, int* sres );
int IPSSGetDeviceWriteWaiting( void *pHandle, int *pMax, int *pNow );

/* NS Ver6.21 追加関数 */
short GetTcharCntW( WCHAR *pStr );
short GetTcharCnt( TCHAR *pStr );

/* NS Ver6.243A 追加関数 */
int IPSSPrepareSysPage( void *pHandle, short nPage, short nCallType);

/* NS Ver6.26 追加IPSS関数 */
int IPSSGetPrivateProfileString( const char*, const char*, const char*, char *, int, const char* );

/* NS Ver6.5 追加IPSS関数 */
short IPSSDblkCmd( void *, void * );
void WINAPI IPSSSetDispDatalogEntry(void *pHandle,int nGroupNo,int nType);

/* NS Ver6.4 追加関数IPSS */
#define LGRAPH_RUN
#include "LGraph.h"
BOOL IPSSLGraphCmd( void *pHandle, short message, PPANEL_LGRAPH_PARAM pParam, PPANEL_LGRAPH_PARAM pResult );
unsigned short IPSSGetUseSRAM( void *pHandle );

/* NSV6.60 追加IPSS関数 */
int IPSSCheckLoginLevel(void *pHandle,WORD nPassword);
int IPSSSetLoginLevel(void *pHandle,WORD nPassword);
int IPSSLogoutCheck(void *pHandle);
int IPSSLogout(void *pHandle);
void IPSSSetLogoutLastTime(void *pHandle);
WORD IPSSGetLoginLevel(void *pHandle);

/// PLCのエンディアンがリトルエンディアンかどうか判定する
BOOL IPSSIsCpuLittleEnd(void *pHandle, PADDRESS_NUM pAddrNum);
/// PLCのエンディアンがビッグエンディアンかどうか判定する
BOOL IPSSIsCPUBigEnd( void* pHandle, PADDRESS_NUM pAddrNum );

int PNLLDStructFromLDPara2( void *pHandle, short h, short nModel, long block, short ch, long addr, short r, ADDRESS_NUM *pAddrNum);

/* NSV6.70 追加IPSS関数 */
short IPSSSetLangResource( void* pHandle, int nLangType );

////////////////////////////////////////////////////////////////////////////////
//	IPSS関数追加 V7以降
////////////////////////////////////////////////////////////////////////////////

/* NS Ver7.00 追加関数 */
int IPSSSetPlcAreaList(void *pHandle, void *pAreaData);
void* IPSSGetPlcAreaList(void *pHandle, WORD *pTotal);
HINSTANCE IPSSGetDefaultResourceInstance( void* pHandle );	///<デフォルト言語リソースインスタンスの取得
HINSTANCE WINAPI IPSSGetInstanceRC(void *pHandle);
int WINAPI IPSSGetDateFormat(void *pHandle, LCID Locale, DWORD dwFlags, CONST SYSTEMTIME *lpDate,  LPCTSTR lpFormat, LPTSTR lpDateStr, int cchDate);
int WINAPI IPSSGetTimeFormat(void *pHandle, LCID Locale, DWORD dwFlags, CONST SYSTEMTIME *lpTime,  LPCTSTR lpFormat, LPTSTR lpTimeStr, int cchTime);
TCHAR * WINAPI IPSSGetDateDispFormat(void *pHandle, int nNo);
TCHAR * WINAPI IPSSGetTimeDispFormat(void *pHandle, int nNo);
int WINAPI IPSSGetRcLang(void *pHandle);


/* NSRuntime 製品化対応 */
BOOL IPSSIsNSASeries();
void IPSSScreenSaverControl(void *pHandle, int nType);

// 2007.03.23 [NSV700] ベクタフォント対応
#include "extfont.h"
UNIFONT IPSSGetFontHandle( TCHAR* szFontName );
// 2007.01.09 [NSV700] Added by langxj 
/*NS Ver7.0フリッカ機能改善*/
WORD IPSSGetFlickerType( void *pHandle, WORD wFlickerIndex );
WORD IPSSGetFlickerColor( void *pHandle, WORD wFlickerIndex );
WORD IPSSGetLabelFlickerColor( void *pHandle, WORD wFlickerIndex );
WORD IPSSGetBackColorPartsFlag( void *pHandle, WORD wFlickerIndex );
WORD IPSSGetLabelColorPartsFlag( void *pHandle, WORD wFlickerIndex );
WORD IPSSGetDispType( void *pHandle, WORD wFlickerIndex );
void IPSSSetFlickerMessageType( void *pHandle, int nMessageType );
int IPSSGetFlickerMessageType( void *pHandle );
int WINAPI IPSSGetScreenBackColor( void *pHandle );

/*NS Ver7.0 マルチファンクション*/
void IPSSDispShape( void* pHandle, RECT* r, WORD wShapeType, void* pPnl, short sDispMode );
void IPSSSetKeepOnStatus( void* pHandle, short nKeepOn );
short IPSSGetKeepOnStatus( void* pHandle );
short IPSSChkTouchOnParts( void* pHandle, short nInclude );
short IPSSPlusMinusTouchCount( void* pHandle, short nPlusMinus, bool bSave );
BOOL IPSSPostMessage( void* pHandle, UINT Msg, WPARAM wParam, LPARAM lParam );
//[APT10-018] Add
BOOL IPSSSendMessage( void* pHandle, UINT Msg, WPARAM wParam, LPARAM lParam );
void IPSSGetBuzzerStatus( void* pHandle, short* pnBeep, short* pnNowErrorBeep );
BOOL IPSSGetHostName(void *pHandle, WORD wHostID, TCHAR *pszHostName);

/*NS Ver7.0マルチコンテンツ*/
short IPSSOpenContents( void* pHandle, WORD nTableType, WORD nPage );
short IPSSCloseContents( void* pHandle, WORD nTableType, WORD nPage );
short IPSSOffsetContents( void* pHandle, DWORD* pdwOffset, WORD nContentsType, WORD nTableType,
						 WORD wID, WORD wType, WORD wLang, WORD nPage );
/// コンテンツのオフセット情報を読み直す
short IPSSReadAgainContents ( void* pHandle, const WORD nLangNum );
TCHAR* IPSSGetContents( void* pHandle, short nContentsType, short nTableType, 
					   WORD wID, WORD wType, WORD wLang, WORD nPage );
void IPSSReleaseContents( void* pHandle, void** pContents );
void IPSSGetContentsInfo( void* pHandle, WORD wPage, void* pContentsIf );
BOOL IPSSGetContentsImageSize( void* pHandle, TCHAR* szPath, RECT* r );
BOOL IPSSGetContentsBmpSize( void* pHandle, TCHAR* szPath, RECT* r );
BOOL IPSSGetContentsJpegSize( void* pHandle, TCHAR* szPath, RECT* r );
// 2007.05.08 きれいなフォント 描画文字列を渡す
int IPSSGetFontWidth(void* pHandle, IPSS_CAPTION* pCaption, TCHAR* szString );
void WINAPI IPSSDrawExtFontString(void* pHandle,AGSWINDOW_SYS *agsGS,RECT *rsrc,IPSS_CAPTION *pCaption,TCHAR *pszString);
int IPSSGetpdDataBlink( void* pHandle );
void IPSSSetpdDataBlink( void* pHandle, int nBlink );

// [NSV700] マルチコンテンツ用
BOOL IPSSGetContentsInfo4Alarm(void* pHandle, WORD* pwPage, WORD* pwAlarmContents, PADDRESS_NUM pAddrNum);

//[NSV700] マルチファンクション用
int IPSSEventCompulsionRelease(void* pHandle );

// [NSV700] 1列の文字列の幅をライブラリに渡して求める。
unsigned int WINAPI IPSSGetStringWidth( void* pHandle, IPSS_CAPTION* pCaption, TCHAR* szString );

// [NSV700] 半角か全角かチェックする。
BOOL IPSSCheckEmSize( void* pHandle, TCHAR szChar );

///////////////////////////////////////////////////////////////////////////////////
/* NS Ver7.00E RockWell DF1対応 追加関数 */

#include "multivendor.h"
// [NSV700E] マルチベンダDF1　ST判定用
BOOL WINAPI IPSSCheckExistenceSTAdreess( void* pHandle, PADDRESS_NUM pAddrNum );
// [NSV700E] マルチベンダDF1 2ワードデバイスのアドレス判定用
short WINAPI IPSSGetDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum );
short WINAPI IPSSIsDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum );

// [NSV800] マルチベンダ 指定デバイスのエリアリスト位置を返す。
PAREA_LIST_FILE_DATA IPSSGetAreaListPosition( void* pHandle, POMRON_DEVICE pOmDev );
// [NSV800] マルチベンダ 指定デバイスのエリアリスト位置を返す。
// 検索キー指定タイプ
PAREA_LIST_FILE_DATA IPSSGetAreaListPosition( void* pHandle, WORD nKeyType, WORD wTarget, WORD nFinsKind );

/// Hosttable.iniのセクション番号を返す
int IPSSGetHostSectionID( HOST* Host );

/// RUN用のホストの情報を取得する関数
int IPSSGetRunHostInfo( void *pHandle, PADDRESS_NUM pAddrNum, HOST_RUN* pHost );

/////////////////////////////////////////////////////////////////////////////////
/* NSV800 追加IPSS関数 */
//IPSSLaddrMonitor.cpp
short IPSSGetAlarmMentenancePartsID(void *pHandle);
short IPSSResetAlarmMentenanceInfo(void *pHandle);
short IPSSSetLaddrMonitorOption(void *pHandle, ADDRESS_NUM *pAddressAlarm);
short IPSSSetAlarmInfoAlmHist(void *pHandle);
short IPSSSetAlarmInfoAllAlmHist(void *pHandle);
BOOL IPSSIsIndicateParts(void *pHandle, WORD wPartsID);
//IPSSUtil.cpp
BOOL IPSSIsQVGA();
short IPSSGetLdrMonChange(void *pHandle);

// [NSV800] DF1用アドレス計算用関数
short IPSSGetElementNumber( OMRON_DEVICE* pOmDev, WORD wTarget, int& nWord, int& nElement, int& nBitPos );
short IPSSSetElementNumber( OMRON_DEVICE* pOmDev, WORD wTarget, int nWord, int nElement, int nBitPos );

/// システムメモリSBの共有メモリアドレスを取得する
long IPSSGetSystemSBAddr( void *pHandle );
/// システムメモリSWの共有メモリアドレスを取得する
long IPSSGetSystemSWAddr( void *pHandle );

#ifdef _LINUX
long WINAPI PNLTimeMillisecond(TIMESTAMP *ptsLast, TIMESTAMP *ptsNow);
#else //_LINUX
__int64 WINAPI PNLTimeMillisecond(FILETIME *pftLast, FILETIME *pftNow);
#endif//_LINUX

#define CHG_SYSMENU_CMDBTN	(3)				// コマンドボタン


/////////////////////////////////////////////////////////////////////////////////
/* NSV810 追加IPSS関数 */
BOOL IPSSIsAnalogTouchPanel();

/////////////////////////////////////////////////////////////////////////////////
/* NSV820 追加IPSS関数 */
bool IPSSisInputingOtherWin(void* pHandle );
u_int32 getGlobalTicks();
u_int32 diffGlobalTicks( u_int32 con_tick, u_int32 gen_tick );
void WINAPI IPSSDrawNotInputArea(void* pHandle);

/////////////////////////////////////////////////////////////////////////////////
/* NSV823B 追加IPSS関数 */
/// 表示中の画面番号を取得する。
WORD WINAPI IPSSGetWindowPage( void* const pHandle );

/////////////////////////////////////////////////////////////////////////////////
//描画ステータス
#define DRAWSTATUS_PREFERENCEDRAW_1ST		1		//枠優先描画_1回目
#define DRAWSTATUS_PREFERENCEDRAW_2ND		2		//枠優先描画_2回目
#define DRAWSTATUS_DRAW_1ST					3		//一斉描画_1回目
#define DRAWSTATUS_POPUP_1ST				4		//ポップアップ画面_1回目
#define DRAWSTATUS_SYSTEMPOPUP_1ST			5		//システムポップアップ画面_1回目
#define DRAWSTATUS_PREFERENCEDRAW_FORCEUPDATE	6		//枠優先描画_強制描画(枠優先描画_1回目の方法で描画し直す)
#define DRAWSTATUS_NORMAL						7		//定常運転

/* NSV820 追加IPSS関数 */
int IPSSGetDrawStatus(void *pHandle);

/* NSV830 BCR入力改善 */
void WINAPI IPSSSetLimitOtherInput(PVOID pHandle, short nLimitOtherInput);

#define LMT_OTHER_INP_NO_CTRL				0		//制限なし(既存動作)
#define LMT_OTHER_INP_ONLY_BCR				1		// 機能部品で入力＝禁止、BCR入力＝許可
#define LMT_OTHER_INP_ONLY_TSW				2		// 機能部品で入力＝許可、BCR入力＝禁止

/* NSV84x 2009/11/06 重なり描画１ドット問題対策 */
void IPSSRect2GenRect( RECT *r2, rect *r1 );

// APT10-015 日付・時刻でのパスワード表示後フラグセット処理
void IPSSSetTimeflag( void *pHandle, BOOL setTimeFlag);

#endif	//_LINUX

// NSV840 変数型SINT/USINT対応
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	#define	ifcBYTEonCHANNEL(dst)		(dst.bData)
	#define	ifcCHARonCHANNEL(dst)		(dst.cData)
#else
	#define	ifcBYTEonCHANNEL(dst)		(dst.uCHN_B.b[1])
	#define	ifcCHARonCHANNEL(dst)		(dst.uCHN_B.c[1])
#endif

/////////////////////////////////////////////////////////////////////////////////
/* NSV850 追加IPSS関数 */
/// トラブルシュータと接続するホスト情報を保持する
void WINAPI IPSSSetConnectTSHostNo( void *pHandle, WORD HostNo );

// APT11-031 LREAL型数値表示で整数部の表示桁数設定が3桁でも4桁で表示される場合がある
void IPSSModifyNumberDigit( double dData, TCHAR *pszStringDisp );
#endif	//!_IPSS_RUN_H
