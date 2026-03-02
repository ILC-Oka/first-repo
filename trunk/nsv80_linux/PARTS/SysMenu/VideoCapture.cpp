// ============================================================================
// @(h) VideoCapture.cpp	 	ver 06.00 ( 2004.04.01 奥井　智 )

// @(s)
// キャプチャデータ表示関数群
//
// ============================================================================

/**
 * @file VideoCapture.cpp
 * キャプチャデータ表示処理 \n
 * 
 */


// ============================================================================
#include "runv3commoninclude.h"
//#include "nsbs.h"
#ifdef _OS9000
#define	_OPT_PROTOS
#include <modes.h>
#include "string.h"
#include <windows.h>
#include <tchar.h>
#include <winemu.h>

#include "stdio.h"
#include "stdlib.h"
#include "dir.h"
#undef DM_COPY					/* windef.hで定義されている */
#include <sg_codes.h>
#include <srvcb.h>	 
#include <ctype.h>	 
#include "unix\stat.h"
#include "CFfuncs.h"

//#else /*OS9000*/
//#include <tchar.h>
//#include <windows.h>
//#include <windowsx.h>
//#include <winuser.h>
#endif /*OS9000*/

#include "CFfuncs.h"
#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "sys/stat.h"
#include <fcntl.h>



// ==========================================================================
//	関数宣言
// ==========================================================================
void	SetCaptureTable( void* pTbl );
void*	GetCaptureTable();
void	FreeCaptureTable();
void	SetLastDispData();
void	GetLastDispData( void* pLastData, short* pLastSort );
void	SetNowSort( short nSortType );
short	GetNowSort();
void	SetLoadMode( short nLoadMode );
short	GetLoadMode();
short	LoadCaptureData( void* pvPnlHndl );
short	GetCaptureData();
short	SetCaptureData( void* pvPnlHndl, short nType );
short	DeleteCaptureData( void* pvPnlHndl, void* pTbl, short nIndex );
short	SetGuidanceMsg( short nType );
void	SearchInitDispData( void* pTbl, void* pLastdata );
void	SetPageInfo();
short	SortCaptureData( void* pTbl, short nType, short nMode );

// ==========================================================================
//	変数宣言
// ==========================================================================
typedef struct _CAPTURE_DATA{
	TCHAR	szFileName[ MAXNAMLEN + 1 ];	/// ﾌｧｲﾙ名
	time_t	tmTimeStamp;					/// ﾀｲﾑｽﾀﾝﾌﾟ
	short	nDir;							/// ｲﾒｰｼﾞ格納ﾌｫﾙﾀﾞ(0:/at0/Log/capture, 1:/at0/Log)
}CAPTURE_DATA,*PCAPTURE_DATA;

static PCAPTURE_DATA pCaptureTable;		/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
static short nCaptureNum;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ数
static rect rDrawArea;					/// 描画領域
static short nNowSort;					/// 現在の並べ方
static short nLoadMode;					/// ﾛｰﾄﾞ状態
//========================================================================================
//  [NSV3 Porting] : USB support
//========================================================================================
#ifdef _LINUX						// NSV3 Porting: USB support
extern int IsUSBDestination(char* str);
#endif
// **************************************************************************
extern "C" {
/**
 * compare_fileupの説明 \n
 * ファイル名で昇順の比較ルーチン \n
 * @param	void*	arg1 \n
 *						I : 要素1 \n
 * @param	void*	arg2 \n
 *						I : 要素2 \n
 * @return	int		<0 : arg1 < arg2 \n
 *					 0 : arg1 = arg2 \n
 *					>0 : arg1 > arg2 \n
 */
static int compare_fileup( const void* arg1, const void* arg2 )
{
	PCAPTURE_DATA	pArg1;
	PCAPTURE_DATA	pArg2;
	char			szArg1[256];
	char			szArg2[256];
	int				i;

	if( arg1 == NULL || arg2 == NULL ){
		return 0;
	}
	pArg1 = ( PCAPTURE_DATA )arg1;
	pArg2 = ( PCAPTURE_DATA )arg2;

	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, pArg1->szFileName, -1, ( char* )szArg1, sizeof( szArg1 ) / sizeof( char ), NULL, NULL );
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, pArg2->szFileName, -1, ( char* )szArg2, sizeof( szArg2 ) / sizeof( char ), NULL, NULL );

	for( i = 0; i < strlen( szArg1 ) || i < strlen( szArg2 ); i++ ){
		if( i < strlen( szArg1 ) ){ 
			szArg1[i] = toupper( szArg1[i] );
		}else{
			szArg1[i] = 0x00;
		}			
		if( i < strlen( szArg2 ) ){ 
			szArg2[i] = toupper( szArg2[i] );
		}else{
			szArg2[i] = 0x00;
		}
	}

	return strcmp( szArg1, szArg2 );
	
}

/**
 * compare_filedownの説明 \n
 * ファイル名で降順の比較ルーチン \n
 * @param	void*	arg1 \n
 *						I : 要素1 \n
 * @param	void*	arg2 \n
 *						I : 要素2 \n
 * @return	int		<0 : arg1 < arg2 \n
 *					 0 : arg1 = arg2 \n
 *					>0 : arg1 > arg2 \n
 */
static int compare_filedown( const void* arg1, const void* arg2 )
{
	PCAPTURE_DATA	pArg1;
	PCAPTURE_DATA	pArg2;
	char			szArg1[256];
	char			szArg2[256];
	int				i;

	if( arg1 == NULL || arg2 == NULL ){
		return 0;
	}
	pArg1 = ( PCAPTURE_DATA )arg1;
	pArg2 = ( PCAPTURE_DATA )arg2;

	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, pArg1->szFileName, -1, ( char* )szArg1, sizeof( szArg1 ) / sizeof( char ), NULL, NULL );
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, pArg2->szFileName, -1, ( char* )szArg2, sizeof( szArg2 ) / sizeof( char ), NULL, NULL );

	for( i = 0; i < strlen( szArg1 ) || i < strlen( szArg2 ); i++ ){
		if( i < strlen( szArg1 ) ){ 
			szArg1[i] = toupper( szArg1[i] );
		}else{
			szArg1[i] = 0x00;
		}			
		if( i < strlen( szArg2 ) ){ 
			szArg2[i] = toupper( szArg2[i] );
		}else{
			szArg2[i] = 0x00;
		}
	}

	return strcmp( szArg2, szArg1 );

}

/**
 * compare_timeupの説明 \n
 * 日付の古い順の比較ルーチン \n
 * @param	void*	arg1 \n
 *						I : 要素1 \n
 * @param	void*	arg2 \n
 *						I : 要素2 \n
 * @return	int		<0 : arg1 < arg2 \n
 *					 0 : arg1 = arg2 \n
 *					>0 : arg1 > arg2 \n
 */
static int compare_timeup( const void* arg1, const void* arg2 )
{
	PCAPTURE_DATA pArg1;
	PCAPTURE_DATA pArg2;

	if( arg1 == NULL || arg2 == NULL ){
		return 0;
	}
	pArg1 = ( PCAPTURE_DATA )arg1;
	pArg2 = ( PCAPTURE_DATA )arg2;

	return pArg1->tmTimeStamp - pArg2->tmTimeStamp;
}

/**
 * compare_timedownの説明 \n
 * 日付の新しい順の比較ルーチン \n
 * @param	void*	arg1 \n
 *						I : 要素1 \n
 * @param	void*	arg2 \n
 *						I : 要素2 \n
 * @return	int		<0 : arg1 < arg2 \n
 *					 0 : arg1 = arg2 \n
 *					>0 : arg1 > arg2 \n
 */
static int compare_timedown( const void* arg1, const void* arg2 )
{
	PCAPTURE_DATA pArg1;
	PCAPTURE_DATA pArg2;

	if( arg1 == NULL || arg2 == NULL ){
		return 0;
	}
	pArg1 = ( PCAPTURE_DATA )arg1;
	pArg2 = ( PCAPTURE_DATA )arg2;

	return pArg2->tmTimeStamp - pArg1->tmTimeStamp;
}

}//extern "C"

/**
 * SetCaptureTableの説明 \n
 * キャプチャーデータテーブルを外部変数pCapTblに設定する \n
 * @param	void*	pCapTbl \n
 *						I : キャプチャデータテーブル \n
 * @return	NONE \n
 * @see		VideoCap_Init \n
 */
void SetCaptureTable( void* pTbl )
{
	pCaptureTable = ( PCAPTURE_DATA )pTbl;
}

/**
 * GetCaptureTableの説明 \n
 * 外部変数pCaptureTable(キャプチャデータテーブル)を取得する \n
 * @param	NONE \n
 * @return	void*	キャプチャデータテーブル \n
 * @see		SetCaptureData, FreeCaptureTable,
 *			SetCaptureData, CaptureDataEvent, DispCaptureData \n
 */
void* GetCaptureTable()
{
	return ( void* )pCaptureTable;
}

/**
 * FreeCaptureTableの説明 \n
 * 外部変数pCaptureTable(キャプチャデータテーブル)が保持する領域を解放する \n
 * @param	NONE \n
 * @return	NONE \n
 * @see		VideoCap_Quit \n
 */
void FreeCaptureTable()
{
	PCAPTURE_DATA pCapTbl;

	pCapTbl = ( PCAPTURE_DATA )GetCaptureTable();
	if( pCapTbl ){
		free( pCapTbl );
		pCapTbl = NULL;
		SetCaptureTable( NULL );
	}
}

/**
 * SetCaptureDataNumの説明 \n
 * 外部変数nCaptureNumにキャプチャデータ数を設定する \n
 * @param	short nNum \n
 *					I : キャプチャデータ数 \n
 * @return	NONE \n
 */
void SetCaptureDataNum( short nNum )
{
	nCaptureNum = nNum;
}

/**
 * GetCaptureDataNumの説明 \n
 * キャプチャデータ数を取得する(外部変数nCaptureNumを返す) \n
 * @param	NONE \n
 * @return	short : キャプチャデータ数 \n
 */
short GetCaptureDataNum()
{
	return nCaptureNum;
}

/**
 * SetDrawAreaの説明 \n
 * 描画領域を外部変数rDrawAreaに設定する \n
 * @param		rect* r \n
 *					I : 描画領域 \n
 * @return		NONE \n
 */
void SetDrawArea( rect* r )
{
	memcpy( &rDrawArea, r, sizeof( rect ) );
}

/**
 * GetDrawAreaの説明 \n
 * 描画領域を外部変数rDrawAreaから取得する \n
 * @param		rect* r \n
 *					O : 描画領域 \n
 * @return		NONE \n
 */
void GetDrawArea( rect* r )
{
	memcpy( r, &rDrawArea, sizeof( rect ) );
}

/**
 * UnionDrawAreaの説明 \n
 * 描画領域を更新する \n
 * データ表示(左上),(右上),(左下),(右下)機能が設定された部品の初期化時に呼ばれる \n
 * @param	void*	pvPnlHndl \n
 *						I : ユーザ部品インタフェース構造体 \n
 * @param	short	nType \n
 *						I : イベント種類 \n
 * @return	NONE \n
 */
void UnionDrawArea( void* pvPnlHndl, short nType )
{
	PPANEL_USER_DLL		pPnlData = NULL;	/// 部品ﾊﾝﾄﾞﾙ
	rect				r;					/// 描画領域
	rect				rParts;				/// 部品領域
	rect				rZero = {0};		/// ﾜｰｸ(ｾﾞﾛ)
	RECT				rWk;				/// ﾜｰｸ

	
	if( pvPnlHndl == NULL ){
		return;
	}
	///部品領域取得
	pPnlData = ( PPANEL_USER_DLL )pvPnlHndl;
	IPSSGetMyRect( pPnlData, &rWk );
	set_rect( &rParts, ( short )rWk.left, ( short )rWk.top, ( short )rWk.right, ( short )rWk.bottom ); 

	///描画領域更新
	GetDrawArea( &r );
	if( memcmp( &r, &rZero, sizeof( rect ) ) == 0 ){
		memcpy( &r, &rParts, sizeof( rect ) );
	}else{
		union_rect( &r, &rParts, &r );
	}	
	SetDrawArea( &r );
}

/**
 * SetNowSortの説明 \n
 * 並べ順を外部変数nNowSortに設定する \n
 * @param		short nSortType \n
 *					I : ソート種別 \n
 * @return		NONE \n
 */
void SetNowSort( short nSortType )
{
	nNowSort = nSortType;
}

/**
 * GetNowSortの説明 \n
 * 並べ順を外部変数nNowSortから取得する \n
 * @param		NONE \n
 * @return		short \n
 *					ソート種別 \n
 */
short GetNowSort()
{
	return nNowSort;
}

/**
 * SetLoadModeの説明 \n
 * ロード状態(キャプチャデータテーブル作成実施有無)を外部変数nLoadModeに設定する \n
 * @param		short nMode \n
 *					I : ソート種別 \n
 * @return		NONE \n
 */
void SetLoadMode( short nMode )
{
	TCHAR			szMsg[256] = {0};
	short			nDispMode;
	short			nLen;
	
	nLoadMode = nMode;
	///ﾒｯｾｰｼﾞ表示
	if( nMode == VCAP_LOAD_COMPLETE ){
		nDispMode = VCAP_DIVISION_MODE;
		VLA_EvntWrite( SMEM_OM_TR, AD_VCAPDISP, 1, ( short* )&nDispMode );
	}else if( nMode == VCAP_LOAD_NOTCOMPLETE ){
		nDispMode = VCAP_LOAD_MODE;
		VLA_EvntWrite( SMEM_OM_TR, AD_VCAPDISP, 1, ( short* )&nDispMode );		
	}
}

/**
 * GetLoadModeの説明 \n
 * ロード状態(キャプチャデータテーブル作成実施有無)を外部変数nLoadModeから取得する \n
 * @param		NONE \n
 * @return		short \n
 *					ソート種別 \n
 */
short GetLoadMode()
{
	return nLoadMode;
}

/**
 * VideoCap_Initの説明 \n
 * キャプチャデータ表示の初期化処理 \n
 * @param	void	*pvPnlHndl \n
 *					I : ユーザ部品インターフェース構造体のポインタ \n
 * @param	short nPage \n
 *					I : キャプチャデータ表示画面切り換え元画面番号 \n
 *						キャプチャデータ表示後,この画面に切り替わる \n
 * @return	short	1 : success \n
 *					<0: error \n
 * @see		SysDoExtProg, EventParts( CmdBtn ) \n
 */
short VideoCap_Init( void* pvPnlHndl, short nPage )
{
	PPANEL_USER_DLL		pPnlData;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	rect				r = {0};		/// 描画領域
	short				nPrtMode;		/// 印刷方法(1:画面ｷｬﾌﾟﾁｬ,1以外:画面印刷)
	long 				lAdrCB = PANEL_SYSMEM_OM_OFFSET;
	int					nPC = 0;

	if( pvPnlHndl == NULL ){ return -1; }
	pPnlData = (PPANEL_USER_DLL)pvPnlHndl;
	pprgGlobal = pPnlData->getprgGlobal();

	///$TRｸﾘｱ
	Refresh_Sysmem();

	///描画領域ﾘｾｯﾄ
	SetDrawArea( &r );

	///ﾛｰﾄﾞ未実施状態をｾｯﾄ
	SetLoadMode( VCAP_LOAD_NOTCOMPLETE );

	///拡大のｶﾞｲﾀﾞﾝｽ表示
	SetGuidanceMsg( VCAP_EVENT_REALSIZE );

	///戻り先の画面番号を$TRに書き込む
	VLA_EvntWrite( SMEM_OM_TR, AD_VCAPRETURN, 1, ( short* )&nPage );

	///印刷方法(画面印刷/画面ｷｬﾌﾟﾁｬ)を$TRに保持しておき,画面印刷にする
	nPrtMode = PNLGetCWShort( pprgGlobal, lAdrCB + PANEL_SYSCW_PRINTMODE, nPC );
	VLA_EvntWrite( SMEM_OM_TR, AD_VCAPPRINTMODE, 1, ( short* )&nPrtMode );
	nPrtMode = 0;
	PNLSetCWShort( pprgGlobal, lAdrCB + PANEL_SYSCW_PRINTMODE, nPrtMode, nPC );	

	return 1;
}

/**
 * LoadCaptureDataの説明 \n
 * キャプチャデータロード処理 \n
 * @param	void	*pvPnlHndl \n
 *					I : ユーザ部品インターフェース構造体のポインタ \n
 * @return	short \n
 *				1 : success \n
 *				<0: error \n
 * @see		DispCaptureData \n
 */
short LoadCaptureData( void* pvPnlHndl )
{
	PCAPTURE_DATA	pCapTbl = NULL;		/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
	short			nNum;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ数
	CAPTURE_DATA	lastdata = {0};		/// 前回表示ｷｬﾌﾟﾁｬﾃﾞｰﾀ情報
	short			nLastSort = 0;		/// 前回表示時の並べ方	
	short			nRet;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ作成結果
	rect			r;					/// 描画領域
	RECT			rDraw;				/// 描画領域
	RECT			rFrame;				/// ﾌﾚｰﾑ領域
	
	///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ作成
	nRet = GetCaptureData();
	if( nRet < 0 ){
		///ﾛｰﾄﾞ完了状態
		SetLoadMode( VCAP_LOAD_COMPLETE );
		return nRet;
	}

	///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ取得
	pCapTbl = ( PCAPTURE_DATA )GetCaptureTable();

	///前回表示時の情報を$Lから取得
	GetLastDispData( &lastdata, &nLastSort );

	///並び替え
	SortCaptureData( pCapTbl, nLastSort, 1 );	

	///初期表示するｷｬﾌﾟﾁｬﾃﾞｰﾀがあるかﾁｪｯｸ
	SearchInitDispData( pCapTbl, &lastdata );	

	///$TRに表示するｷｬﾌﾟﾁｬﾃﾞｰﾀの番号を書き込む
	SetCaptureData( pvPnlHndl, VCAP_SETTYPE_NORMAL );

	///ﾛｰﾄﾞ完了状態
	SetLoadMode( VCAP_LOAD_COMPLETE );

	return nRet;
}

/**
 * VideoCap_Quitの説明 \n
 * キャプチャデータ表示の終了処理 \n
 * @param	void	*pvPnlHndl \n
 *					I : ユーザ部品インターフェース構造体のポインタ \n
 * @return	short	1 : success \n
 *					<0: error \n
 * @see		SYSTMENUQuit \n
 */
short VideoCap_Quit( void* pvPnlHndl )
{
	PPANEL_USER_DLL		pPnlData;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	short				nPrtMode;		/// 印刷方法(1:画面ｷｬﾌﾟﾁｬ,1以外:画面印刷)
	long 				lAdrCB = PANEL_SYSMEM_OM_OFFSET;
	int					nPC = 0;

	if( pvPnlHndl == NULL ){ return -1; }
	pPnlData = (PPANEL_USER_DLL)pvPnlHndl;
	pprgGlobal = pPnlData->getprgGlobal();

	///前回表示ﾃﾞｰﾀとして左上のｷｬﾌﾟﾁｬﾃﾞｰﾀとｿｰﾄ種別を$Lに書き込む
	SetLastDispData();

	///$TRに保持してある印刷方法(画面印刷/画面ｷｬﾌﾟﾁｬ)を$SWに戻す
	VLA_EvntRead( SMEM_OM_TR, AD_VCAPPRINTMODE, 1, ( short* )&nPrtMode );
	PNLSetCWShort( pprgGlobal, lAdrCB + PANEL_SYSCW_PRINTMODE, nPrtMode, nPC );
	
	///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ解放
	FreeCaptureTable();

	return 1;
}

/**
 * GetCaptureDataの説明 \n
 * メモリカード(/at0/Log,/at0/Log/capture)からビットマップファイルを検索し, \n
 * ファイル名とタイムスタンプを一組にしたキャプチャデータを作成する. \n
 * @param	NONE \n
 * @return	short	1 : success \n
 *					<0: error \n
 * @see		VideoCap_Init \n
 */
short GetCaptureData()
{
	PCAPTURE_DATA	pCapTbl = NULL;			/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
	short			nNum = 0;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ数
	short			nRet;					/// ﾌｧｲﾙ検索結果
	char			szFileName[MAX_PATH];	/// 検索したﾌｧｲﾙ名
	WCHAR			szFileNameW[MAX_PATH];	/// 検索したﾌｧｲﾙ名(ﾜｰｸ)
	char			szPath[MAX_PATH];		/// 検索したﾌｧｲﾙのﾊﾟｽ	
	struct stat		statFile;				/// 検索したﾌｧｲﾙのｽﾃｰﾀｽ
	int				fh;						/// ﾌｧｲﾙﾊﾝﾄﾞﾙ
	short			nFileNo;				/// ﾌｧｲﾙ検索数
	short			nSts = 1;				/// 戻り値
	
	///BMPﾌｧｲﾙ検索開始
	//========================================================================================
	//  [NSV3 Porting] : File name pat correction
	//========================================================================================
	for( int i = 0; i < 2; i++ ){	///0:/at0/Log/Capture, 1:/at0/Log
		nFileNo = 0;
		nRet = SerchFile( nFileNo, ( i == 0 ) ? 4 : 5, "bmp", szFileName );			//[NSV3 Porting]: to match extension of image file
		while( nRet == 1 ){			
#ifdef _LINUX						// NSV3 Porting: USB support
			if(IsUSBDestination("ScreenCapture")){
				sprintf( szPath,"/uat0/log/capture/%s", szFileName );
			}else{
				sprintf( szPath,"/at0/log/capture/%s", szFileName );
			}
#else
			sprintf( szPath, ( i == 0 ) ? "/at0/log/capture/%s" : "/at0/log/%s", szFileName );
#endif
			if( ( fh = open( szPath, O_RDWR ) ) != -1 ){
				nRet = fstat( fh, &statFile );
				close( fh );

				///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ作成
				if( nNum == 0 ){
					pCapTbl = ( PCAPTURE_DATA )calloc( 1, sizeof( CAPTURE_DATA ) );
				///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙに追加
				}else{
					pCapTbl = ( PCAPTURE_DATA )realloc( pCapTbl, sizeof( CAPTURE_DATA ) * ( nNum + 1 ) );
				}
				if( pCapTbl == NULL ){
					nSts = -1;
					break;
				}
				///ｷｬﾌﾟﾁｬﾃﾞｰﾀｾｯﾄ
				memset( &pCapTbl[nNum], 0, sizeof( CAPTURE_DATA ) );
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, szFileName, -1, szFileNameW, (sizeof( szFileNameW ) / sizeof( WCHAR ))+1 );
				_tcscpy( pCapTbl[nNum].szFileName, szFileNameW );
				pCapTbl[nNum].szFileName[MAXNAMLEN] = 0;
				pCapTbl[nNum].tmTimeStamp = statFile.st_mtime;
				pCapTbl[nNum].nDir = i;

				///ｷｬﾌﾟﾁｬﾃﾞｰﾀ,検索ﾌｧｲﾙ数をｲﾝｸﾘﾒﾝﾄ
				nNum++;

			///ﾌｧｲﾙ読出しｴﾗｰの場合は無処理とし,次ﾌｧｲﾙの検索にうつる
			}else{
				;
			}
			///ﾌｧｲﾙ検索数ｲﾝｸﾘﾒﾝﾄ			
			nFileNo++;

			///次ﾌｧｲﾙ検索
			nRet = SerchFile( nFileNo, ( i == 0 ) ? 4 : 5, "bmp", szFileName );			//[NSV3 Porting]: to match extension of image file
		}

		///ｴﾗｰ発生
		if( nSts == -1 ){
//			CloseDir();	//TBD
			if( pCapTbl ){
				free( pCapTbl );
				pCapTbl = NULL;
			}
			nNum = 0;
		}
	}

	///外部変数にｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙとｷｬﾌﾟﾁｬﾃﾞｰﾀ数をｾｯﾄ
	SetCaptureTable( pCapTbl );
	SetCaptureDataNum( nNum );

	return nSts;
}

/**
 * SetCaptureDataの説明 \n
 * 表示するキャプチャデータのインデックスを$TRにセットする. \n
 * ソート,並び替えについても行う. \n
 * --------------------------------------------------
 *	$TR100:左上,$TR200:右上,$TR300:左下,$TR400:右下 
 * --------------------------------------------------
 * @param	short	nType \n
 *						I : イベント種類 \n
 * @return	short	1 : success \n
 *					<0: error \n
 * @see		VideoCap_Init, CaptureDataEvent \n
 */
short SetCaptureData( void* pvPnlHndl, short nType )
{
	PCAPTURE_DATA	pCapTbl;			///	ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
	short			nNum;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ数
	SYSTEMTIME		stTime;				/// ﾀｲﾑｽﾀﾝﾌﾟのｼｽﾃﾑﾀｲﾑ形式
	rect			r;					/// 描画領域
	RECT			rDraw;				/// 描画領域
	RECT			rFrame;				/// ﾌﾚｰﾑ領域
	short			nWk = 0;			/// ｢0｣書き込み用ﾜｰｸ
	short			nTR100 = 0;			/// $TR100の値
	short			nLeftTop = 0;		/// 左上ｷｬﾌﾟﾁｬﾃﾞｰﾀ表示ｲﾝﾃﾞｯｸｽ
	short			nIndex;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ表示ｲﾝﾃﾞｯｸｽ
	short			nLen;				/// 文字長
	TCHAR			szMsg[256];			/// BMPなしﾒｯｾｰｼﾞ
	TCHAR			szTimeStamp[256];	/// ﾀｲﾑｽﾀﾝﾌﾟ
	TCHAR			szTimeFormatW[256];	/// ﾀｲﾑｽﾀﾝﾌﾟﾌｫｰﾏｯﾄ
	TCHAR			szWk[256];			/// ﾜｰｸ
	char			szTimeFormat[256*2];/// ﾀｲﾑｽﾀﾝﾌﾟﾌｫｰﾏｯﾄ
	int				i;

	///外部変数からｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ,ｷｬﾌﾟﾁｬﾃﾞｰﾀ数を取得
	pCapTbl = ( PCAPTURE_DATA )GetCaptureTable();
	nNum = GetCaptureDataNum();

	///ﾃﾞｰﾀ有りの場合,左上に表示するｷｬﾌﾟﾁｬﾃﾞｰﾀを決定
	if( pCapTbl && nNum ){
		VLA_EvntRead( SMEM_OM_TR, AD_VCAPLEFTTOP, 1, ( short* )&nTR100 );
		VLA_EvntWrite( SMEM_OM_TR, AD_VCAPNOBMP, 1, ( short* )&nWk );
		switch( nType ){
		case VCAP_SETTYPE_NORMAL:		/// 切り換えなし
			nLeftTop = ( nTR100 == -1 ) ? 0 : nTR100;
			break;
		case VCAP_SETTYPE_LASTPAGE:		/// 前ﾍﾟｰｼﾞ
			nLeftTop = nTR100 - 4;
			break;
		case VCAP_SETTYPE_NEXTPAGE:		/// 次ﾍﾟｰｼﾞ
			nLeftTop = ( nTR100 + 4 >= nNum ) ? 0 : nTR100 + 4;
			break;
		case VCAP_SETTYPE_LASTPAGES:	/// 前数ﾍﾟｰｼﾞ
			if( 0 <= nTR100 && nTR100 < 4 ){
				nLeftTop = -1;
			}else if( nTR100 < 4 * VCAP_CHANGEPAGES ){
				nLeftTop = 0;
			}else{
				nLeftTop = nTR100 - 4 * VCAP_CHANGEPAGES;
			}		
			break;
		case VCAP_SETTYPE_NEXTPAGES:	/// 次数ﾍﾟｰｼﾞ
			if( nNum - 4 <= nTR100 && nTR100 < nNum ){
				nLeftTop = 0;
			}else if( nTR100 + 4 * VCAP_CHANGEPAGES >= nNum ){
				nLeftTop = -1;
			}else{
				nLeftTop = nTR100 + 4 * VCAP_CHANGEPAGES;
			}
			break;
		case VCAP_SETTYPE_FILEUP:		/// ﾌｧｲﾙ名で昇順
		case VCAP_SETTYPE_FILEDOWN:		/// ﾌｧｲﾙ名で降順
		case VCAP_SETTYPE_TIMEUP:		/// 日付の古い順
		case VCAP_SETTYPE_TIMEDOWN:		/// 日付の新しい順
			if( SortCaptureData( pCapTbl, nType, 0 ) == 1 ){
				nLeftTop = 0;
			}else{
				return 1;
			}
			break;
		default:
			break;
		}
		///表示するｷｬﾌﾟﾁｬﾃﾞｰﾀを最後のﾍﾟｰｼﾞにする
		if( nLeftTop < 0 ){
			nLeftTop = nNum / 4 * 4;
			if( nNum % 4 == 0 ){ nLeftTop -= 4; }
		}
	///ﾒﾓﾘｶｰﾄﾞがささっていない場合｢ﾒﾓﾘｶｰﾄﾞが挿入されていません｣を表示
	///ﾒﾓﾘｶｰﾄﾞがささっている場合「BMPﾃﾞｰﾀがありません」を表示
	}else{		
		nLeftTop = 0;
		LoadString( 0, ( CF_PullState() == CF_PULLSTATE_NOCF ) ? IDS_VCAP_NOCF : IDS_VCAP_NOBMP, szMsg, sizeof( szMsg ) );
		nLen = _tcslen( szMsg );		
		VLA_EvntWrite( SMEM_OM_TR, AD_VCAPNOBMP, nLen + 1, ( short* )szMsg );
	}

	///$TRに表示するｷｬﾌﾟﾁｬﾃﾞｰﾀの情報をｾｯﾄ
	for( i = 0; i < 4; i++ ){
		if( nLeftTop + i < nNum ){
			if( pCapTbl == NULL ){ break; }
			nIndex = nLeftTop + i;
			///ﾌｧｲﾙ名
			nLen = _tcslen( pCapTbl[nIndex].szFileName );
			VLA_EvntWrite( SMEM_OM_TR, ( AD_VCAPLEFTTOP + 1 ) + i * 100, nLen + 1, ( short* )pCapTbl[nIndex].szFileName );

			///ﾀｲﾑｽﾀﾝﾌﾟ
			IPSSTimeToSystemTime( &pCapTbl[nIndex].tmTimeStamp, &stTime );
			LoadString( 0, IDS_VCAP_DATEFORMAT, szTimeFormatW, sizeof( szTimeFormatW ) );				/// 日付
			GetDateFormat( LOCALE_SYSTEM_DEFAULT, 0, &stTime, szTimeFormatW, szWk, sizeof( szWk ) );
			_tcscpy( szTimeStamp, szWk );
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, ( LPSTR )" ", 1, szWk, sizeof( szWk ) );
			_tcscat( szTimeStamp, szWk );
			LoadString( 0, IDS_VCAP_TIMEFORMAT, szTimeFormatW, sizeof( szTimeFormatW ) );
			GetTimeFormat( LOCALE_SYSTEM_DEFAULT, 0, &stTime, szTimeFormatW, szWk, sizeof( szWk ) );	/// 時間
			_tcscat( szTimeStamp, szWk );
			nLen = _tcslen( szTimeStamp );
			VLA_EvntWrite( SMEM_OM_TR, ( AD_VCAPLEFTTOP + 50 ) + i * 100, nLen + 1, ( short* )szTimeStamp );

			///ｷｬﾌﾟﾁｬﾃﾞｰﾀｲﾝﾃﾞｯｸｽ
			VLA_EvntWrite( SMEM_OM_TR, AD_VCAPLEFTTOP + i * 100, 1, ( short* )&nIndex );
		}else{
			nIndex = -1;
			///ﾌｧｲﾙ名
			VLA_EvntWrite( SMEM_OM_TR, ( AD_VCAPLEFTTOP + 1 ) + i * 100, 1, ( short* )&nWk );
			///ﾀｲﾑｽﾀﾝﾌﾟ
			VLA_EvntWrite( SMEM_OM_TR, ( AD_VCAPLEFTTOP + 50 ) + i * 100, 1, ( short* )&nWk );
			///ｷｬﾌﾟﾁｬﾃﾞｰﾀｲﾝﾃﾞｯｸｽ
			VLA_EvntWrite( SMEM_OM_TR, AD_VCAPLEFTTOP + i * 100, 1, ( short* )&nIndex );
		}
	}
	///ﾍﾟｰｼﾞ情報更新
	SetPageInfo();

	///描画
	if( ( nType == VCAP_SETTYPE_NORMAL )   ||
		( nType == VCAP_SETTYPE_LASTPAGE  && nLeftTop != nTR100 ) ||
		( nType == VCAP_SETTYPE_NEXTPAGE  && nLeftTop != nTR100 ) ||
		( nType == VCAP_SETTYPE_LASTPAGES && nLeftTop != nTR100 ) ||
		( nType == VCAP_SETTYPE_NEXTPAGES && nLeftTop != nTR100 ) ||
		( nType == VCAP_SETTYPE_FILEUP    && nNum > 0 ) ||
		( nType == VCAP_SETTYPE_FILEDOWN  && nNum > 0 ) ||
		( nType == VCAP_SETTYPE_TIMEUP    && nNum > 0 ) ||
		( nType == VCAP_SETTYPE_TIMEDOWN  && nNum > 0 ) ){
		GetDrawArea( &r );
		SetRect( &rDraw, r.Xmin, r.Ymin, r.Xmax + 1, r.Ymax + 1 );
		IPSSGetMyFrame( pvPnlHndl, &rFrame );
		IPSSDispAllPageRect( pvPnlHndl, &rDraw, &rFrame, 0 );
	}

	return 1;
}

/**
 * DeleteCaptureDataの説明\n
 * キャプチャデータ削除処理 \n
 * ファイルの削除及びキャプチャデータテーブルから除く処理 \n
 * @param	void*	pvPnlHndl \n
 *						I : ユーザ部品インタフェース構造体 \n
 * @param	void*	pTbl \n
 *						I/O : キャプチャデータテーブル \n
 * @param	short	nIndex \n
 *						I : 削除対象データのインデックス \n
 * @return	short	1 : success \n
 *					<0 : error \n
 * @see		CaptureDataEvent \n
 */
short DeleteCaptureData( void* pvPnlHndl, void* pTbl, short nIndex )
{
	PCAPTURE_DATA		pCapTbl = NULL;		/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
	short				nNum;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ数
	PPANEL_USER_DLL		pPnlData = NULL;	/// 部品ﾊﾝﾄﾞﾙ
	PPANEL_RUN_GLOBAL	pprgGlobal;			/// ﾗﾝ共通外部変数
	SYSTEMTIME			stTime;				/// ﾀｲﾑｽﾀﾝﾌﾟのｼｽﾃﾑﾀｲﾑ形式
	rect				r;					/// 描画領域
	RECT				rDraw;				/// 描画領域
	RECT				rFrame;				/// ﾌﾚｰﾑ領域
	TCHAR				szTimeStamp[256];	/// ﾀｲﾑｽﾀﾝﾌﾟ
	TCHAR				szTit[32];			/// ﾒｯｾｰｼﾞﾎﾞｯｸｽのﾀｲﾄﾙ
	TCHAR				szMsg[256];			/// ﾒｯｾｰｼﾞﾎﾞｯｸｽのﾒｯｾｰｼﾞ
	TCHAR				szFormatW[256];		/// ﾒｯｾｰｼﾞ取得用ﾜｰｸ
	TCHAR				szTimeFormatW[256];	/// ﾀｲﾑｽﾀﾝﾌﾟﾌｫｰﾏｯﾄ
	TCHAR				szWk[256];			/// ﾜｰｸ
	char				szFormat[256*2];	/// ﾒｯｾｰｼﾞ取得用ﾜｰｸ
	char				szTimeFormat[256*2];/// ﾀｲﾑｽﾀﾝﾌﾟﾌｫｰﾏｯﾄ
	char				szPath[MAX_PATH];	/// ﾌｧｲﾙﾊﾟｽ
	char				szBuf1[MAX_PATH];	/// ﾜｰｸ
	char				szBuf2[MAX_PATH];	/// ﾜｰｸ
	short				nEditMode;			/// 拡大機能
	int					nSts;				/// ﾒｯｾｰｼﾞﾎﾞｯｸｽ選択結果
	int					i;
	
	///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ,ｷｬﾌﾟﾁｬﾃﾞｰﾀ数取得
	pCapTbl = ( PCAPTURE_DATA )pTbl;
	nNum = GetCaptureDataNum();
	pPnlData = (PPANEL_USER_DLL)pvPnlHndl;

	if( pvPnlHndl == NULL || nIndex >= nNum ){ return -1; }
	///ﾃﾞｰﾀ無し
	if( pCapTbl == NULL || nNum == 0 || nIndex < 0 ){ return 1; }

	pprgGlobal = pPnlData->getprgGlobal();

	///削除確認ﾒｯｾｰｼﾞ
	LoadString( 0, IDS_VCAP_TITLE, szTit, sizeof( szTit ) );
	LoadString( 0, IDS_VCAP_DELETEMSG, szFormatW, sizeof( szFormatW ) );
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szFormatW, -1, ( char* )szFormat, sizeof( szFormat ) / sizeof( char ), NULL, NULL );

	///ﾀｲﾑｽﾀﾝﾌﾟ作成
	IPSSTimeToSystemTime( &pCapTbl[nIndex].tmTimeStamp, &stTime );
	LoadString( 0, IDS_VCAP_DATEFORMAT, szTimeFormatW, sizeof( szTimeFormatW ) );				/// 日付
	GetDateFormat( LOCALE_SYSTEM_DEFAULT, 0, &stTime, szTimeFormatW, szWk, sizeof( szWk ) );
	_tcscpy( szTimeStamp, szWk );
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, ( LPSTR )" ", 1, szWk, sizeof( szWk ) );
	_tcscat( szTimeStamp, szWk );
	LoadString( 0, IDS_VCAP_TIMEFORMAT, szTimeFormatW, sizeof( szTimeFormatW ) );
	GetTimeFormat( LOCALE_SYSTEM_DEFAULT, 0, &stTime, szTimeFormatW, szWk, sizeof( szWk ) );	/// 時間
	_tcscat( szTimeStamp, szWk );

	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, pCapTbl[nIndex].szFileName, -1, ( char* )szBuf1, sizeof( szBuf1 ) / sizeof( char ), NULL, NULL );
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szTimeStamp, -1, ( char* )szBuf2, sizeof( szBuf2 ) / sizeof( char ), NULL, NULL );
	_stprintf( szMsg, szFormat, szBuf1, szBuf2 );

	nSts = MessageBox( pPnlData->getwnd(), szMsg, szTit, MB_YESNO | MB_ICONQUESTION );
	if( nSts != IDYES ){ return 1; }

	///削除実施
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, pCapTbl[nIndex].szFileName, -1, ( char* )szBuf1, sizeof( szBuf1 ) / sizeof( char ), NULL, NULL );
	//========================================================================================
	//  [NSV3 Porting] : USB support
	//========================================================================================
#ifdef _LINUX						// NSV3 Porting: USB support	
	if(IsUSBDestination("ScreenCapture")){
				if(!access("/uat0/",F_OK))
					sprintf( szPath,"/uat0/log/capture/%s",szBuf1);
				else
					return 0;
				}else{
					sprintf( szPath,"/at0/log/capture/%s",szBuf1);
				}
#else
	sprintf( szPath, ( pCapTbl[nIndex].nDir ) ? "/at0/log/%s" : "/at0/log/capture/%s", szBuf1 );
#endif

	//========================================================================================
	//  [NSV3 Porting] :Scren capture delete
	//========================================================================================
#ifndef _LINUX
	if( CF_delete( szPath, S_IWRITE ) != SUCCESS ){	
#else
	if( remove( szPath ) != SUCCESS ){			//[NSV3 Porting]: to delete screen capture image
#endif
		LoadString( 0, IDS_VCAP_TITLE, szTit, sizeof( szTit ) );
 		LoadString( 0, IDS_VCAP_DELETEERROR, szMsg, sizeof( szMsg ) );
		MessageBox( pPnlData->getwnd(), szMsg, szTit, MB_OK | MB_ICONERROR );
		return -1;
	}
	for( i = nIndex + 1; i < nNum; i++ ){
		memcpy( &pCapTbl[i-1], &pCapTbl[i], sizeof( CAPTURE_DATA ) );
	}
	nNum--;
	memset( &pCapTbl[nNum], 0, sizeof( CAPTURE_DATA ) );

	SetCaptureDataNum( nNum );
	if( nNum == 0 ){ FreeCaptureTable(); }
	///最後のﾍﾟｰｼﾞが1個表示でそれを削除した場合,前ﾍﾟｰｼﾞを表示する
	if( ( nNum % 4 == 0 ) && ( nIndex = nNum ) ){
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_LASTPAGE );
	}else{
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_NORMAL );
	}

	///拡大機能にする
	nEditMode = VCAP_EVENT_REALSIZE;
	VLA_EvntWrite( SMEM_OM_TR, AD_VCAPEDIT, 1, ( short* )&nEditMode );
	SetGuidanceMsg( VCAP_EVENT_REALSIZE );

	return 1;
}

/**
 * DispCaptureDataの説明 \n
 * キャプチャデータ描画処理 \n
 * $TRからインデックスを読み出し,インデックスを基にキャプチャデータテーブルから, \n
 * キャプチャデータテーブルから表示するファイル名を取得する. 
 * インデックスの値が｢-1｣の場合,部品領域の塗り潰しを行う. \n
 * @param	void*	pvPnlHndl	ユーザ部品インタフェース構造体 \n
 * @param	short	nPos		表示位置\n
 * @return	short	1 : success \n
 *					0 : error \n
 * @see		SYSTMENURefresh \n
 */
short DispCaptureData( void* pvPnlHndl, short nPos )
{
	PCAPTURE_DATA		pCapTbl = NULL;		/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
	short				nNum;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ数
	PPANEL_USER_DLL		pPnlData = NULL;	/// 部品ﾊﾝﾄﾞﾙ
	AGSWINDOW_SYS		*agsGS;				/// GENIFA描画ﾊﾝﾄﾞﾙ
	TCHAR				szPath[MAX_PATH];	/// ﾌｧｲﾙﾊﾟｽ
	TCHAR				szMsg[256];			/// ﾛｰﾄﾞｴﾗｰ
	RECT				rect,rDummy;		/// 描画領域,ﾀﾞﾐｰ
	short				nIndex;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ表示ｲﾝﾃﾞｯｸｽ
	short				nDispMode;			/// 表示方法(0:分割表示,1:拡大表示,2:ﾛｰﾄﾞ中)
	short				nMode;				/// ﾛｰﾄﾞ状態
	short				nLen;				/// 文字長	
	short				nRet;				/// 戻り値
	WORD				wOption;			/// BMP表示オプション

	if( pvPnlHndl == NULL ){
		return -1;
	}

	///ﾛｰﾄﾞ未実施の場合ﾛｰﾄﾞ中ﾓｰﾄﾞにしてにして，ﾛｰﾄﾞ処理を呼び出す
	///ﾛｰﾄﾞ中の場合無処理
	///ﾛｰﾄﾞ完了の場合描画実施
	nMode = GetLoadMode();
	if( nMode == VCAP_LOAD_NOTCOMPLETE ){
		SetLoadMode( VCAP_LOAD_DURING );
		nRet = LoadCaptureData( pvPnlHndl );
		if( nRet < 0 ){
			return nRet;
		}
	}else if( nMode == VCAP_LOAD_DURING ){
		return 1;
	}

	///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ,ｷｬﾌﾟﾁｬﾃﾞｰﾀ数取得
	pCapTbl = ( PCAPTURE_DATA )GetCaptureTable();
	nNum = GetCaptureDataNum();
	pPnlData = ( PPANEL_USER_DLL )pvPnlHndl;

	///描画開始
	IPSSGenifaGetAgs( ( void* )pvPnlHndl, &agsGS );
	if( agsGS == NULL ){
		return -1;
	}
	IPSSGetMyRect( pPnlData, &rect );

	///表示ﾃﾞｰﾀのｲﾝﾃﾞｯｸｽ取得
	switch( nPos ){
	case VCAP_DISP_ALLPAGE:			/// ﾃﾞｰﾀ表示(全画面)
		VLA_EvntRead( SMEM_OM_TR, AD_VCAPALLPAGE, 1, &nIndex );
		break;
	case VCAP_DISP_REALSIZE:		/// ﾃﾞｰﾀ表示(原寸)
		VLA_EvntRead( SMEM_OM_TR, AD_VCAPALLPAGE, 1, &nIndex );
		break;
	case VCAP_DISP_LEFTTOP:			/// ﾃﾞｰﾀ表示(左上)
		VLA_EvntRead( SMEM_OM_TR, AD_VCAPLEFTTOP, 1, &nIndex );
		break;
	case VCAP_DISP_RIGHTTOP:		/// ﾃﾞｰﾀ表示(右上)
		VLA_EvntRead( SMEM_OM_TR, AD_VCAPRIGHTTOP, 1, &nIndex );
		break;
	case VCAP_DISP_LEFTBOTTOM:		/// ﾃﾞｰﾀ表示(左下)
		VLA_EvntRead( SMEM_OM_TR, AD_VCAPLEFTBOTTOM, 1, &nIndex );
		break;
	case VCAP_DISP_RIGHTBOTTOM:		/// ﾃﾞｰﾀ表示(右下)
		VLA_EvntRead( SMEM_OM_TR, AD_VCAPRIGHTBOTTOM, 1, &nIndex );
		break;
	}

	///分割画面で原寸表示,全画面表示はしない
	VLA_EvntRead( SMEM_OM_TR, AD_VCAPDISP, 1, ( short* )&nDispMode );
	if( ( nDispMode == VCAP_DIVISION_MODE ) &&
		( nPos == VCAP_DISP_REALSIZE || nPos == VCAP_DISP_ALLPAGE ) ){	
		return -1;
	}

	///表示ﾃﾞｰﾀ無し(枠のみ描画)
	if( pCapTbl == NULL || nIndex < 0 || nIndex >= nNum ){
		IPSSDrawBox( pPnlData, pPnlData->getwnd(), agsGS, &rect, &rDummy, IPSS_RECT1, 0, 0, 0, 0, 0, 7 );
	///表示ﾃﾞｰﾀ有り(BMP描画)
	}else{
#ifdef _LINUX						// NSV3 Porting: USB support
		if(IsUSBDestination("ScreenCapture")){
			if(!access("/uat0/",F_OK))
				_stprintf( szPath,"/uat0/log/capture/");
			else
				return 0;
			}else{
				_stprintf( szPath,"/at0/log/capture/");
			}
#else
		_stprintf( szPath, ( pCapTbl[nIndex].nDir ) ? _T("/at0/log/") : _T("/at0/log/capture/") );
#endif
		_tcscat( szPath, pCapTbl[nIndex].szFileName );		
		/// 画面によって画像表示方法を変更する
		if( nPos == VCAP_DISP_ALLPAGE ){					/// 全画面表示
			wOption = IMG_DRAW_CENTER | IMG_DRAW_REALSIZE;	///	  中央表示ではみ出したら切れる
		}else if( nPos == VCAP_DISP_REALSIZE ){				/// 原寸表示
			wOption = IMG_DRAW_CENTER;						///   中央表示ではみ出したら伸縮表示
		}else{												/// サムネイル表示
			wOption = 0;									///   指定ｻｲｽﾞに伸縮表示
		}
		IPSSDispImageFile( pPnlData, agsGS, szPath, &rect, wOption, 0, 0 );
	}

	return 1;
}

/**
 * CaptureDataEventの説明 \n
 * キャプチャデータタッチイベント処理 \n
 * 拡大,削除,ソート,ページ切り換えを行う \n
 * @param	void*	pvPnlHndl \n
 *						I : ユーザ部品インタフェース構造体 \n
 * @param	short	nType \n
 *						I : イベント種別 \n
 * @return	short	1 : 標準の描画処理を行う \n
 *					0 : 標準の描画処理を行わない \n
 * @see		SYSTMENUOffEvent \n
 */
short CaptureDataEvent( void* pvPnlHndl, short nType )
{
	PCAPTURE_DATA		pCapTbl = NULL;		/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
	SYSTEMTIME			stTime;				/// ﾀｲﾑｽﾀﾝﾌﾟのｼｽﾃﾑﾀｲﾑ形式
	TCHAR				szTimeStamp[256];	/// ﾀｲﾑｽﾀﾝﾌﾟ
	TCHAR				szTimeFormatW[256];	/// ﾀｲﾑｽﾀﾝﾌﾟﾌｫｰﾏｯﾄ
	TCHAR				szWk[256];			/// ﾜｰｸ
	char				szTimeFormat[256*2];/// ﾀｲﾑｽﾀﾝﾌﾟﾌｫｰﾏｯﾄ
	short				nDispMode;			/// 表示方法(0:分割表示,1:拡大表示,2:ﾛ-ﾄﾞ中)
	short				nEditMode;			/// 選択機能(0:拡大機能,1:削除機能)
	short				nIndex;				/// 表示するｷｬﾌﾟﾁｬﾃﾞｰﾀのｲﾝﾃﾞｯｸｽ
	short				nLen;				/// 文字長
	short				nSts = 1;			/// 戻り値
	
	///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ取得
	pCapTbl = ( PCAPTURE_DATA )GetCaptureTable();
	if( pvPnlHndl == NULL ){ return nSts; }

	///ｲﾍﾞﾝﾄ応答
	switch( nType ){
	case SMN_CAPTURE_REALDISP:			/// 原寸表示
		SetGuidanceMsg( VCAP_EVENT_REALSIZE );
		break;
	case SMN_CAPTURE_DELETE:			/// 削除
		SetGuidanceMsg( VCAP_EVENT_DELETE );
		break;
	case SMN_CAPTURE_FILEUP:			/// ﾌｧｲﾙ名で昇順
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_FILEUP );
		break;
	case SMN_CAPTURE_FILEDOWN:			/// ﾌｧｲﾙ名で降順
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_FILEDOWN );
		break;
	case SMN_CAPTURE_TIMEUP:			/// 日付の古い順
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_TIMEUP );
		break;
	case SMN_CAPTURE_TIMEDOWN:			/// 日付の新しい順
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_TIMEDOWN );
		break;
	case SMN_CAPTURE_LASTPAGE:			/// 前ﾍﾟｰｼﾞ
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_LASTPAGE );
		break;
	case SMN_CAPTURE_NEXTPAGE:			/// 次ﾍﾟｰｼﾞ
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_NEXTPAGE );
		break;
	case SMN_CAPTURE_LASTPAGES:			/// 前数ﾍﾟｰｼﾞ
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_LASTPAGES );
		break;
	case SMN_CAPTURE_NEXTPAGES:			/// 次数ﾍﾟｰｼﾞ
		SetCaptureData( pvPnlHndl, VCAP_SETTYPE_NEXTPAGES );
		break;
	case SMN_CAPTURE_ALLPAGE:			/// ﾃﾞｰﾀ表示(全画面)
		nSts = 0;
		nDispMode = VCAP_REALSIZE_MODE;	/// 原寸表示に切換
		VLA_EvntWrite( SMEM_OM_TR, AD_VCAPDISP, 1, ( short* )&nDispMode );
		break;
	case SMN_CAPTURE_REALSIZE:			/// ﾃﾞｰﾀ表示(原寸)
	case SMN_CAPTURE_LEFTTOP:			/// ﾃﾞｰﾀ表示(左上)
	case SMN_CAPTURE_RIGHTTOP:			/// ﾃﾞｰﾀ表示(右上)
	case SMN_CAPTURE_LEFTBOTTOM:		/// ﾃﾞｰﾀ表示(左下)
	case SMN_CAPTURE_RIGHTBOTTOM:		/// ﾃﾞｰﾀ表示(右下)
		nSts = 0;	/// 標準部品の描画を行わない
		if( pCapTbl == NULL ){ return nSts; }
		VLA_EvntRead( SMEM_OM_TR, AD_VCAPDISP, 1, ( short* )&nDispMode );
		if( nDispMode == VCAP_REALSIZE_MODE ){			/// 原寸表示中
			;
		}else if( nDispMode ==  VCAP_DIVISION_MODE ){	/// 分割表示中
			VLA_EvntRead( SMEM_OM_TR, AD_VCAPEDIT, 1, ( short* )&nEditMode );
			switch( nType ){
			case SMN_CAPTURE_LEFTTOP:			/// ﾃﾞｰﾀ表示(左上)
				VLA_EvntRead( SMEM_OM_TR, AD_VCAPLEFTTOP, 1, ( short* )&nIndex );
				break;
			case SMN_CAPTURE_RIGHTTOP:			/// ﾃﾞｰﾀ表示(右上)
				VLA_EvntRead( SMEM_OM_TR, AD_VCAPRIGHTTOP, 1, ( short* )&nIndex );
				break;
			case SMN_CAPTURE_LEFTBOTTOM:		/// ﾃﾞｰﾀ表示(左下)
				VLA_EvntRead( SMEM_OM_TR, AD_VCAPLEFTBOTTOM, 1, ( short* )&nIndex );
				break;
			case SMN_CAPTURE_RIGHTBOTTOM:		/// ﾃﾞｰﾀ表示(右下)
				VLA_EvntRead( SMEM_OM_TR, AD_VCAPRIGHTBOTTOM, 1, ( short* )&nIndex );
				break;
			}
			if( nEditMode == VCAP_EVENT_DELETE ){	/// 削除
				DeleteCaptureData( pvPnlHndl, pCapTbl, nIndex );
			}else{									/// 拡大
				if( nIndex >= 0 ){
					///ｲﾝﾃﾞｯｸｽ
					VLA_EvntWrite( SMEM_OM_TR, AD_VCAPALLPAGE, 1, ( short* )&nIndex );
					///ﾌｧｲﾙ名
					nLen = _tcslen( pCapTbl[nIndex].szFileName );
					VLA_EvntWrite( SMEM_OM_TR, AD_VCAPALLPAGE + 1, nLen + 1, ( short* )pCapTbl[nIndex].szFileName );
					///ﾀｲﾑｽﾀﾝﾌﾟ
					IPSSTimeToSystemTime( &pCapTbl[nIndex].tmTimeStamp, &stTime );
					LoadString( 0, IDS_VCAP_DATEFORMAT, szTimeFormatW, sizeof( szTimeFormatW ) );				/// 日付
					GetDateFormat( LOCALE_SYSTEM_DEFAULT, 0, &stTime, szTimeFormatW, szWk, sizeof( szWk ) );
					_tcscpy( szTimeStamp, szWk );
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, ( LPSTR )" ", 1, szWk, sizeof( szWk ) );
					_tcscat( szTimeStamp, szWk );
					LoadString( 0, IDS_VCAP_TIMEFORMAT, szTimeFormatW, sizeof( szTimeFormatW ) );
					GetTimeFormat( LOCALE_SYSTEM_DEFAULT, 0, &stTime, szTimeFormatW, szWk, sizeof( szWk ) );	/// 時間
					_tcscat( szTimeStamp, szWk );
					nLen = _tcslen( szTimeStamp );
					VLA_EvntWrite( SMEM_OM_TR, AD_VCAPALLPAGE + 50, nLen + 1, ( short* )szTimeStamp );
					///原寸表示に切換
					nDispMode = VCAP_REALSIZE_MODE;
					VLA_EvntWrite( SMEM_OM_TR, AD_VCAPDISP, 1, ( short* )&nDispMode );
				}
			}
		}
		break;
	case SMN_CAPTURE_REALSIZEEND:			/// 原寸表示終了
		nDispMode = VCAP_DIVISION_MODE;
		VLA_EvntWrite( SMEM_OM_SYS, AD_VCAPDISP, 1, ( short* )&nDispMode );
		break;
	case SMN_CAPTURE_ALLPAGECHANGE:			/// 全画面表示切換
		nDispMode = VCAP_ALLPAGE_MODE;
		VLA_EvntWrite( SMEM_OM_SYS, AD_VCAPDISP, 1, ( short* )&nDispMode );
		break;
	default:
		break;
	}

	return nSts;
}

/**
 * SetLastDispDataの説明 \n
 * 左上のキャプチャデータとソート種別を前回表示情報として$Lに書き込む. \n
 * == $L ===============================================================
 *	|					|
 *	|-------------------|
 *	| ファイル名 - 20CH |
 *	| (拡張子を除く)	|
 *	|-------------------|
 *	| タイムスタンプ	|
 *	|	2CH				|
 *	|-------------------|
 *	| 並べ方			|
 *	|	1CH				|
 *	|-------------------|
 *	| イメージ格納　	|
 *	|	フォルダ　1CH	|
 *	|-------------------|
 *	|					|
 * =====================================================================
 * @param	NONE \n
 * @return	NONE \n
 * @see		VideoCap_Quit \n
 */
void SetLastDispData()
{
	PCAPTURE_DATA		pCapTbl;					/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
	short				nIndex;						///	左上のｷｬﾌﾟﾁｬﾃﾞｰﾀｲﾝﾃﾞｯｸｽ
	short				nSortType;					/// ｿｰﾄ種別
	TCHAR				szFileNameW[MAXNAMLEN+1] = {0};	/// ﾌｧｲﾙ名(ﾜｰｸ,拡張子なし)
	char				szFileName[(MAXNAMLEN+1)*2] = {0};	/// ﾌｧｲﾙ名(ﾜｰｸ,拡張子なし)
	ULONG				ulTop,ulMax;				/// $L内のｷｬﾌﾟﾁｬﾃﾞｰﾀ格納位置

	///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ取得
	pCapTbl = ( PCAPTURE_DATA )GetCaptureTable();
	if( pCapTbl == NULL ){
		return;
	}

	///ｷｬﾌﾟﾁｬﾃﾞｰﾀ格納位置($L)取得
	VLA_EvntLInfo( 5, &ulTop, &ulMax, 0 );

	///ｷｬﾌﾟﾁｬﾃﾞｰﾀのｲﾝﾃﾞｯｸｽとｿｰﾄ種別を取得
	VLA_EvntRead( SMEM_OM_TR, AD_VCAPLEFTTOP, 1, &nIndex );
	VLA_EvntRead( SMEM_OM_TR, AD_VCAPSORT, 1, &nSortType );

	///ﾌｧｲﾙ名から｢.bmp｣を除く(末端4文字が｢.bmp｣であることはSerchFile()で検査済み)
	if( nIndex >= 0 ){
		_tcsncpy( szFileNameW, pCapTbl[nIndex].szFileName, _tcslen( pCapTbl[nIndex].szFileName ) - 4 );
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szFileNameW, -1, ( char* )szFileName, sizeof( szFileName ) / sizeof( char ), NULL, NULL );
	}

	///$Lに書き込み
	VLA_EvntWrite( SMEM_OM_L, ulTop, 20, ( short* )szFileName );						///ﾌｧｲﾙ名
	VLA_EvntWrite( SMEM_OM_L, ulTop + 20, 2, ( short* )&pCapTbl[nIndex].tmTimeStamp );	///ﾀｲﾑｽﾀﾝﾝﾌﾟ
	VLA_EvntWrite( SMEM_OM_L, ulTop + 22, 1, ( short* )&nSortType );					///ｿｰﾄ種別
	VLA_EvntWrite( SMEM_OM_L, ulTop + 23, 1, ( short* )&pCapTbl[nIndex].nDir );			///ｲﾒｰｼﾞ格納ﾌｫﾙﾀﾞ

}

/**
 * GetLastDispDataの説明 \n
 * 前回表示していたキャプチャデータを$Lから取得する. \n
 * == $L ===============================================================
 *	|					|
 *	|-------------------|
 *	| ファイル名 - 20CH |
 *	| (拡張子を除く)	|
 *	|-------------------|
 *	| タイムスタンプ	|
 *	|	2CH				|
 *	|-------------------|
 *	| 並べ方			|
 *	|	1CH				|
 *	|-------------------|
 *	| イメージ格納　	|
 *	|	フォルダ　1CH	|
 *	|-------------------|
 *	|					|
 * =====================================================================
 * @param	void* pLastData \n
 *					O : 前回表示したキャプチャデータ \n
 * @param	short* pLastSort \n
 *					O : 前回表示時の並び順 \n
 * @return	NONE \n
 * @see		VideoCap_Init \n
 */
void GetLastDispData( void* pLastData, short* pLastSort )
{
	PCAPTURE_DATA		pCapData;					///ｷｬﾌﾟﾁｬﾃﾞｰﾀ
	char				szFileName[MAXNAMLEN+1] = {0};		///ﾌｧｲﾙ名
	ULONG				ulTop,ulMax;				/// $L内のｷｬﾌﾟﾁｬﾃﾞｰﾀ格納位置

	if( pLastData == NULL || pLastSort == NULL ){
		return;
	}
	pCapData = ( PCAPTURE_DATA )pLastData;

	///ｷｬﾌﾟﾁｬﾃﾞｰﾀ格納位置($L)取得
	VLA_EvntLInfo( 5, &ulTop, &ulMax, 0 );

	///$Lから読み込む
	//========================================================================================
	//  [NSV3 Porting] : File name extension
	//========================================================================================
	VLA_EvntRead( SMEM_OM_L, ulTop, 20, ( short* )szFileName );							///ﾌｧｲﾙ名
	strcat( szFileName, ".bmp" );			//[NSV3 Porting]: to match extension of image file
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, szFileName, -1, pCapData->szFileName, sizeof( pCapData->szFileName ) / sizeof( WCHAR ) );
	VLA_EvntRead( SMEM_OM_L, ulTop + 20, 2, ( short* )&pCapData->tmTimeStamp );			///ﾀｲﾑｽﾀﾝﾝﾌﾟ
	VLA_EvntRead( SMEM_OM_L, ulTop + 22, 1, ( short* )pLastSort );						///ｿｰﾄ種別
	VLA_EvntRead( SMEM_OM_L, ulTop + 23, 1, ( short* )&pCapData->nDir );				///ｲﾒｰｼﾞ格納ﾌｫﾙﾀﾞ

	if( ( *pLastSort < VCAP_SETTYPE_FILEUP ) || ( *pLastSort > VCAP_SETTYPE_TIMEDOWN ) ){
		*pLastSort = VCAP_SETTYPE_FILEUP;
	}

	VLA_EvntWrite( SMEM_OM_TR, AD_VCAPSORT, 1, ( short* )pLastSort );
	
}

/**
 * SearchInitDispDataの説明 \n
 * 前回表示したキャプチャデータが, \n
 * 今回表示するキャプチャデータテーブルに存在するかチェックする. \n
 * 一致したデータがあれば$TR100にそのインデックスを書き込む. \n
 * @param	void* pTbl \n
 *					I : キャプチャデータテーブル \n
 * @param	void* pLastData \n
 *					O : 前回表示したキャプチャデータ \n
 * @return	NONE \n
 * @see		VideoCap_Init();
 */
void SearchInitDispData( void* pTbl, void* pLastData )
{
	PCAPTURE_DATA	pCapData;			/// 前回表示ｷｬﾌﾟﾁｬﾃﾞｰﾀ
	PCAPTURE_DATA	pCapTbl = NULL;		/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
	short			nNum;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ数
	short			nInit = -1;			/// 初期表示するｷｬﾌﾟﾁｬﾃﾞｰﾀのｲﾝﾃﾞｯｸｽ
										///	(前回表示ﾃﾞｰﾀ)	
	int				i;					/// ｶｳﾝﾀ

	pCapData = ( PCAPTURE_DATA )pLastData;
	///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ,ｷｬﾌﾟﾁｬﾃﾞｰﾀ数取得
	pCapTbl = ( PCAPTURE_DATA )pTbl;
	nNum = GetCaptureDataNum();

	if( pTbl == NULL || nNum == 0 || pLastData == NULL ){
		;
	}else{
		///前回表示したﾃﾞｰﾀと一致するﾃﾞｰﾀがあるかﾁｪｯｸ
		for( i = 0; i < nNum; i++ ){
			if( ( _tcsicmp( pCapTbl[i].szFileName, pCapData->szFileName ) == 0 ) &&	/// ﾌｧｲﾙ名
				( pCapTbl[i].tmTimeStamp == pCapData->tmTimeStamp ) &&				/// ﾀｲﾑｽﾀﾝﾌﾟ
				( pCapTbl[i].nDir == pCapData->nDir ) ){							/// ｲﾒｰｼﾞ格納ﾌｫﾙﾀﾞ
				nInit = i;
				break;
			}
		}
	}
	///左上位置に表示されるｲﾝﾃﾞｯｸｽを計算
	nInit = nInit / 4 * 4;
	VLA_EvntWrite( SMEM_OM_TR, AD_VCAPLEFTTOP, 1, ( short* )&nInit );

}

/**
 * SetGuidanceMsgの説明 \n
 * 拡大,削除のガイダンスを表示するために,$TRに文字列を書き込む \n
 * @param	short	nType \n
 *						I : イベント種別 \n
 * @return	short	1 : success \n
 * @see		VideoCap_Init, CaptureDataEvent \n
 */
short SetGuidanceMsg( short nType )
{
	TCHAR		szMsg[256];			/// ｶﾞｲﾀﾞﾝｽﾒｯｾｰｼﾞ
	short		nLen;				/// 文字長
	int			i;					/// ｶｳﾝﾀ

	for( i = 0; i < 3; i++ ){
		if( nType == VCAP_EVENT_REALSIZE ){				/// 拡大
			LoadString( 0, IDS_VCAP_ZOOM1 + i, szMsg, sizeof( szMsg ) );
		}else if( nType == VCAP_EVENT_DELETE ){		/// 削除
			LoadString( 0, IDS_VCAP_DELETE1 + i, szMsg, sizeof( szMsg ) );
		}
		nLen = _tcslen( szMsg );
		VLA_EvntWrite( SMEM_OM_TR, AD_VCAPGUIDANCE + i * 50, nLen + 1, ( short* )szMsg );
	}

	return 1;
}

/**
 * SetPageInfoの説明 \n
 * 総ページ数と表示中のページ番号を$TRにセットする. \n
 * @param	NONE \n
 * @return	NONE \n
 * @see		SetCaptureData, DeleteCaptureData
 */
void SetPageInfo()
{
	short nNum;			/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ数
	short nIndex;		/// 左上ｷｬﾌﾟﾁｬﾃﾞｰﾀのｲﾝﾃﾞｯｸｽ
	short nAllPage;		/// 総ﾍﾟｰｼﾞ数
	short nPage;		/// 表示中ﾍﾟｰｼﾞ番号

	nNum = GetCaptureDataNum();
	VLA_EvntRead( SMEM_OM_TR, AD_VCAPLEFTTOP, 1, &nIndex );	

	nAllPage = nNum / 4;
	if( nNum != 0 && nNum % 4 ){ nAllPage++; }
	nPage = nIndex / 4;
	if( nIndex != -1 ){ nPage++; }

	VLA_EvntWrite( SMEM_OM_TR, AD_VCAPPAGENUM, 1, ( short* )&nAllPage );
	VLA_EvntWrite( SMEM_OM_TR, AD_VCAPPAGENO, 1, ( short* )&nPage );

}

/**
 * SortCaptureDataの説明 \n
 * キャプチャデータの並び替えを行う処理 \n
 * @param	void*	pTbl \n
 *						I/O : キャプチャデータテーブル \n
 * @param	short	nType \n
 *						I : ソート種別 \n
 * @param	short	nMode \n
 *						I : 強制モード \n
 *							0 : 表示の並び順と並び変える順番が同じ場合ソートしない \n
 *							1 : 強制的にソートする \n
 * @return	short	1 : success \n
 *					0 : allready \n
 *					<0: error \n
 * @see		SetCaptureData \n
 */
short SortCaptureData( void* pTbl, short nType, short nMode )
{
	PCAPTURE_DATA	pCapTbl = NULL;		/// ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ
	short			nNum;				/// ｷｬﾌﾟﾁｬﾃﾞｰﾀ数
	short			nNowType;			/// 表示中ﾃﾞｰﾀの並び順
	
	///ｷｬﾌﾟﾁｬﾃﾞｰﾀﾃｰﾌﾞﾙ,ｷｬﾌﾟﾁｬﾃﾞｰﾀ数を取得
	pCapTbl = ( PCAPTURE_DATA )pTbl;
	nNum = GetCaptureDataNum();
	if( pTbl == NULL || nNum == 0 ){ 
		return 0;
	}

	///現在の並べ方を取得
	nNowType = GetNowSort();
	///ｿｰﾄ不要の場合ｿｰﾄしない
	if( ( nMode == 0 ) && ( nNowType == nType ) ){
		return 0;
	}
	///知らないｿｰﾄ種別の場合｢ﾌｧｲﾙ名で昇順｣にする
	if( ( nType < VCAP_SETTYPE_FILEUP ) || ( nType > VCAP_SETTYPE_TIMEDOWN ) ){
		nType = VCAP_SETTYPE_FILEUP;
	}
	///ｿｰﾄ処理
	switch( nType ){
	case VCAP_SETTYPE_FILEUP :		/// ﾌｧｲﾙ名で昇順
		qsort( ( void* )pCapTbl, ( size_t )nNum, sizeof( CAPTURE_DATA ), compare_fileup );
		break;
	case VCAP_SETTYPE_FILEDOWN :	/// ﾌｧｲﾙ名で降順
		qsort( ( void* )pCapTbl, ( size_t )nNum, sizeof( CAPTURE_DATA ), compare_filedown );
		break;
	case VCAP_SETTYPE_TIMEUP :		/// 日付の古い順
		qsort( ( void* )pCapTbl, ( size_t )nNum, sizeof( CAPTURE_DATA ), compare_timeup );
		break;
	case VCAP_SETTYPE_TIMEDOWN :	/// 日付の新しい順
		qsort( ( void* )pCapTbl, ( size_t )nNum, sizeof( CAPTURE_DATA ), compare_timedown );
		break;
	default:
		break;
	}

	///現在の並べ方を更新
	SetNowSort( nType );

	return 1;
}
