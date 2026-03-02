// ============================================================================
// @(h) PNLLD.cpp		   ver 1.03 ( '00.10.10 S.Nakata )
// @(h) PNLLD.cpp		   ver 1.02 ( '00.09.29 S.Nakata )
// @(h) PNLLD.cpp		   ver 1.01 ( '00.09.05 S.Nakata )
// @(h) PNLLD.cpp

// @(s) Communication Manager メイン処理

// 修正履歴: 00/09/05 画面切替／マクロ処理開始等で受信データを捨てる処理修正
// 修正履歴: 00/09/29 ビット関数マクロ処理不具合対応
// 修正履歴: 00/10/10 インデックスビット処理不具合修正
// 修正履歴: 00/12/22 空どり処理の条件修正(プロジェクトロード時マクロのReadCMem不具合修正)
// 修正履歴: 02/12/19 三菱対応追加	*A*
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
// FinsGatewayインクルード


#define	 _OPT_PROTOS
#include "VlaCommonInclude.h"
#include "PNLLD.h"
#include "PNLLD_.h"
#include "AptComDef.h"

#undef IPSSChgEndianAdr

// 2008.02.18 [NSV800] 播戸:CIP通信テスト対応
/* ConfigData.hより*/
#include "VLC_WIN.h"
#include "VLCM.h"
/* ConfigData.hより*/

#include "ConfigData.h"
#include "Encode.h"		/// PNLLDStructFromLDPara2用エンコードテーブル定義ファイル
#include "mes_common.h"

#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

using namespace CprocMessage;

/// 2006.09.13 [NSV670] NT互換対応 sbswDataの配列数を2から３へ
/// およびconfigInfoのグローバル変数化
CONFIG_INFO configInfo = {0};

//#include <LIB/appdbg.h>
//#define PRINTF appdbg_printf

/****************************************************************************/
/*	外部参照定義関数														*/
/****************************************************************************/
extern void IPSSChgEndianAdr( ADDRESS_NUM *Adr );
extern WORD IPSSGetVersionInfo(void *pHandle);

/****************************************************************************/
/*	ローカル変数定義														*/
/****************************************************************************/
PPANEL_RUN_GLOBAL pprgData = NULL;	///< 2006.09.20 アプリケーション共通外部変数

/****************************************************************************/
/*	定数定義																*/
/****************************************************************************/
#define FGW_SERVICE		11
#define MLK0			"MEMLINK0"
#define MLK1			"MEMLINK1"

/// アドレスのタイプ
//typedef enum _ADDRESS_UNIT_TYPE{				//[NSV3 Porting]: to resolve redeclaration error
	//BIT_F = 1,	/* Bit OM */
	//WORD_F,		/* Word OM */
	//LONG_F,		/* Long OM */
//};

/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/
/// プロジェクトに登録されているホスト数
WORD  g_wTotalHostNum			= 0;
/// プロジェクトに登録されているホストの情報
HOST* pHostDataGlobal		= NULL;
/// プロジェクトに登録されているホストの情報（RUN専用）
HOST_RUN* pHostDataRunGlobal	= NULL;
/// NSV6:OMRON.HST有無ﾌﾗｸﾞ (1=有り、0=無し)
short nOmronHost			= 1;	

/****************************************************************************/
/*	関数定義																*/
/****************************************************************************/
// PNLLD_SysMemAddress.cppに移動
extern int PNLLDGetSysAddress( PPANEL_RUN_GLOBAL pprgGlobal, char *pcDev, short nType, short nFlag );
extern bool PNLLDGetSystemMemoryInfo( PPANEL_RUN_GLOBAL pprgGlobal, int nType, SB_SW_Data *sbswData );
bool PNLLDGetSystemMemoryAddress( PPANEL_RUN_GLOBAL pprgGlobal, int nType, SB_SW_Data *sbswData );
// PNLLD_GetSBSWConfig.cppに移動
extern int getNSBBasic();
extern int GetHostID( PLOCAL_DEVICE pLocDev );
extern void SetNTCompatibleMode( SB_SW_Data *sbswData );

/****************************************************************************/
/*	構造体定義																*/
/****************************************************************************/

static BOOL GetHostData (void *pHandle, TCHAR *pszString, HOST *pHostData, HOST *hData, short *nPos)
{
	int i;
	
	*nPos = 0;
	
	// ホスト名称とアドレスの区切りとなるコロンを検索する
#ifdef _LINUX
	int iLen = (int)_tcslen( pszString );		//[NSV3 Porting]
	int iColon = -1;
	for( i = 0; i < iLen; i++ ){
		if( pszString[i] == ':' ){
			iColon++;
			if( *nPos == 0 ){*nPos = i;}
		}
	}
	if (iColon == -1) {						// コロンが見つからなかった（内部メモリ）
		memset (hData, 0, sizeof (HOST));
		return TRUE;
	} else if (iColon == 0&& *nPos == 0) {	// コロンが文字列の先頭にある
		return FALSE;
	} else if (iColon>=2) {
		return FALSE;						// コロンが二つ以上見つかった
	}
#else
	LPTSTR szColon;
	szColon = _tcschr (pszString, _T(':'));
	if (szColon == NULL) {					// コロンが見つからなかった（内部メモリ）
		memset (hData, 0, sizeof (HOST));
		return TRUE;
	} else if (pszString == szColon) {		// コロンが文字列の先頭にある
		return FALSE;
		
	} else if (_tcsrchr (pszString, _T(':')) != szColon) {
		return FALSE;						// コロンが二つ以上見つかった
	}
	pszString[*nPos] = NULL;
	*nPos = szColon - pszString + 1;
	*szColon = _T('\0');
#endif
	
	
	for( i = 0; i < g_wTotalHostNum; i++ ){
		if( _tcscmp( pHostData[i].szHostName,pszString ) == 0 ){
			memcpy( hData,&pHostData[i],sizeof(HOST) );
			return TRUE;
			break;
		}
	}
	return FALSE;
}

static BOOL GetChannelData( void *pHandle, TCHAR *pszString, HOST *hData, WORD *wChannel, short *nPos )/**/
{
	ASSERT((wChannel!=NULL)&&(nPos!=NULL));
	
	int nStrlen;
	long lLen;
#ifdef _LINUX
	char szMultiString[256];
#endif /*_LINUX */
	
	lLen = (long)_tcslen( pszString );		//[NSV3 Porting]
	
	if( lLen == 0 ) return FALSE;
	
	for( nStrlen = 0; nStrlen < lLen; nStrlen++ ){
		if( _istdigit( pszString[nStrlen] ) ) break;
	}
	
#ifdef _LINUX
	WideCharToMultiByte( CP_ACP, 0,pszString, -1, 
		szMultiString, 256, NULL, NULL );
#endif /*_LINUX */
	TRACE0(("GetChannelData strlen=%d,len=%d Str=%s\n",
		nStrlen, lLen, szMultiString));
	
	int i;
	WORD wTotal=0;
	PAREA_LIST_FILE_DATA	pAreaList=NULL;
	
	pAreaList=(PAREA_LIST_FILE_DATA)IPSSGetPlcAreaList(pHandle,&wTotal);
	if( !pAreaList ) {
		return (FALSE);
	}
	
	/// 該当するデバイス文字列からデバイス種別取得
	for (i = 0; i < wTotal; i++,pAreaList++)	{
		if(nStrlen == _tcslen(pAreaList[i].szDataPoint)) {
			if( _tcscmp(pszString, pAreaList[i].szDataPoint) == 0) {
				*wChannel = pAreaList->wAreaTypeID;
				*nPos += nStrlen;
				return TRUE;
			}
		}
	}
	return FALSE;	
}
/*
* @todo 1. 2005.10.07 NSV6243A:GB/GW追加
**/
static BOOL GetPTMemoryData( void *pHandle, TCHAR *pszString, HOST *hData, WORD *wPTMemory, short *nPos )
{
	ASSERT((wPTMemory!=NULL)&&(nPos!=NULL));
	
	int nStrlen;
	long lLen;
#ifdef _LINUX
	char szMultiString[256];
#endif /*_LINUX */
	
	lLen = (long)_tcslen( pszString );		//[NSV3 Porting]
	if( lLen == 0 ) return FALSE;
	
	for( nStrlen = 0; nStrlen < lLen; nStrlen++ ){
		if( _istdigit( pszString[nStrlen] ) ) break;
	}
	
#ifdef _LINUX
	WideCharToMultiByte( CP_ACP, 0,pszString, -1, 
		szMultiString, 256, NULL, NULL );
#endif /*_LINUX */
	TRACE0(("GetPTMemoryData len=%d Str=%s\n", lLen, szMultiString));
	
	switch( nStrlen ){
	case 2:
		if( strncmp( szMultiString, "$B", 2 ) == 0 ){		//[NSV3 Porting]
#ifdef _LINUX
			*wPTMemory = DEV_B;
#else
			*wPTMemory = $B;
#endif
			*nPos += 2;
			return TRUE;
		}
		if( strncmp( szMultiString, "$W", 2 ) == 0 ){		//[NSV3 Porting]
#ifdef _LINUX
			*wPTMemory = DEV_W;
#else
			*wPTMemory = $W;
#endif
			*nPos += 2;
			return TRUE;
		}
		break;
	case 3:
		if( strncmp( szMultiString, "$SB", 3 ) == 0 ){		//[NSV3 Porting]
#ifdef _LINUX
			*wPTMemory = DEV_SB;
#else
			*wPTMemory = $SB;
#endif
			*nPos += 3;
			return TRUE;
		}
		if( strncmp( szMultiString, "$SW", 3 ) == 0 ){		//[NSV3 Porting]
#ifdef _LINUX
			*wPTMemory = DEV_SW;
#else
			*wPTMemory = $SW;
#endif
			*nPos += 3;
			return TRUE;
		}
		if( strncmp(szMultiString, "$TR", 3) == 0) {		//[NSV3 Porting]
#ifdef _LINUX
			*wPTMemory = DEV_TR;
#else
			*wPTMemory = $TR;
#endif
			*nPos += 3;
			return TRUE;
		}
		if( strncmp(szMultiString, "$HB", 3) == 0) {		//[NSV3 Porting]
#ifdef _LINUX
			*wPTMemory = DEV_HB;
#else
			*wPTMemory = $HB;
#endif
			*nPos += 3;
			return TRUE;
		}
		if( strncmp(szMultiString, "$HW", 3) == 0) {		//[NSV3 Porting]
#ifdef _LINUX
			*wPTMemory = DEV_HW;
#else
			*wPTMemory = $HW;
#endif
			*nPos += 3;
			return TRUE;
		}
		/// todo 1. 2005.10.07 NSV6243A:GB/GW追加
		if( strncmp(szMultiString, "$GB", 3) == 0) {		//[NSV3 Porting]
#ifdef _LINUX
			*wPTMemory = DEV_GB;
#else
			*wPTMemory = $GB;
#endif
			*nPos += 3;
			return TRUE;
		}
		if( strncmp(szMultiString, "$GW", 3) == 0) {		//[NSV3 Porting]
#ifdef _LINUX
			*wPTMemory = DEV_GW;
#else
			*wPTMemory = $GW;
#endif
			*nPos += 3;
			return TRUE;
		}
		break;
	}
	return FALSE;
}

/****************************************************************************/
/*モジュール名称: GetAddress												*/
/*モジュール説明: アドレス取得												*/
/*呼 出 し 形 式: BOOL GetAddress (pHandle, pszString, hData, wChannel,		*/
/*				:								&nChannel, &nRelay, &nPos)	*/
/*--------------------------------------------------------------------------*/
/*引		  数: void	*pHandle		: 部品データへのハンドル			*/
/*				: TCHAR	*pszString		: 解析文字列						*/
/*				: HOST	*hData			: ホストデータ						*/
/*				: WORD	wChannel		: チャネル種別						*/
/*				: short	*nChannel		: チャネル番号						*/
/*				: short	*nRelay			: リレー番号						*/
/*				: short	*nPos			: 解析文字数						*/
/*リ タ ー ン 値: BOOL = TRUE (解析成功) / FALSE (不正な文字列)				*/
/*機		  能: 文字列からアドレス数値部分を取り出し解析する.				*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: 															*/
/*				: 															*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/19: NS-Dでの変更を移植					*/
/*-------:------:-------------:--------:------------------------------------*/
/* 		 :		: 			  :		   : 									*/
/****************************************************************************/
BOOL GetAddress(void *pHandle, TCHAR * pszString, HOST * hData, WORD wChannel,
				long *nChannel, short *nRelay, short *nPos)
{
	ASSERT((pszString!=NULL)&&(nChannel!=NULL)&&(nPos!=NULL));
	
	int i, j;
	
	int len;
	if((len = (int)_tcslen(pszString)) == 0) {		//[NSV3 Porting]
		return (FALSE);
	}
	
	// デバイス種別の特定 *A*
#ifdef _LINUX
	int nDeviceIndex = DEV_RELAY;
#else
	int nDeviceIndex = RELAY;
#endif
	WORD wTotal=0;
	PAREA_LIST_FILE_DATA	pAreaList=NULL;
	
	pAreaList=(PAREA_LIST_FILE_DATA)IPSSGetPlcAreaList(pHandle,&wTotal);
	if( !pAreaList ) {
		return (FALSE);
	}
	if (hData->wHostID != 0) {
		// チャンネルをリストから検索する
		nDeviceIndex = -1;
		for (i = 0; i < wTotal; i++)	{
			if (wChannel == pAreaList[i].wAreaTypeID) {
				nDeviceIndex = i;
				break;
			}
		}
		if (nDeviceIndex == -1) {
			return (FALSE); // 見つからなかった
		}
	}
	int nInputType = (pAreaList[nDeviceIndex].wDeviceType >> 4) & 0xf;
	
	// 有効な数値部分をカウントする
	switch (nInputType) {
	case TYPE_IN_DEC:
		for(i = 0; i < len; i++) {
			if (! _istdigit(pszString[i])) {
				break;
			}
		}
		break;
		
	case TYPE_IN_HEX:  // *A*
		for(i = 0; i < len; i++) {
			if (! _istxdigit(pszString[i])) {
				break;
			}
		}
		break;
		
	default:
		return (FALSE);
	}
	
	if (i == 0) {
		return (FALSE);
	}
	
	// 文字列処理用の一時バッファ
	TCHAR szVal [256];
	memcpy(szVal, pszString, i * sizeof(TCHAR));
	szVal[i] = _T('\0');
	
	// 文字列→数値
	unsigned int uiVal;
	switch (nInputType) {
	case TYPE_IN_DEC:
		if (swscanf(szVal, ("%u"), &uiVal) != 1) {
			return (FALSE);
		}
		break;
		
	case TYPE_IN_HEX: // *A*
		if (swscanf(szVal, ("%x"), &uiVal) != 1) {
			return (FALSE);
		}
		break;
		
	default:
		return (FALSE);
	}
	
	// ワードより大きな値は格納できない
	if (0xFFFF < uiVal) {
		return (FALSE);
	}
	
	// ベンダで処理が異なる	*A*
	int nVendor = (pAreaList[nDeviceIndex].wDeviceType >> 12) & 0xf;
	int nDeviceType = (pAreaList[nDeviceIndex].wDeviceType >> 8) & 0xf;
#ifndef _LINUX
	// 2004.06.30 このｺｰﾄﾞがあると65535を越えるｱﾄﾞﾚｽが入ってしまうため
	// とりあえず三菱以外は、通さないようにする
	if( nVendor && ( hData->wTarget==4 || hData->wTarget==5) ) {
		// MELSEC-A or  MELSEC-Q
		/*
		* 16進ｱﾄﾞﾚｽ表記で2ﾜｰﾄﾞ指定時のﾁｪｯｸ回避のため1回だけ通す
		* 上流ｺｰﾄﾞで16進数を認識できないのが原因
		*/
		if (0xFFFF < uiVal)
			uiVal >>= 4;
	}
	// ワードより大きな値は格納できない
	if (0xFFFF < uiVal)
		return FALSE;
#endif
	*nChannel = (WORD)(uiVal & 0xFFFF);
	*nPos += i;
	
	// ビットデバイスをワードデバイスとして認識させるフラグ	*A*
	BOOL bBitDevAsWordDev = FALSE;
	
	// ビットデバイスをワードアドレスとして解釈させるオプションを新設	*A*
	if ((pszString[i] == _T('W')) || (pszString[i] == _T('w'))) {
		bBitDevAsWordDev = TRUE;
		*nRelay = -1;
		
		// 素でワードデバイスです *A*
		if (nDeviceType == 0) {
			return (FALSE);
		}
		*nPos += 1;
	}
#ifndef _LINUX
	else if (pszString[i+1] == _T('1'))
	{
		wBoreOffset = 16; // 1ﾜｰﾄﾞ分のｵﾌｾｯﾄが発生
		*nPos += 1;
	}
	}
#endif
	else if (pszString[i] == _T('.')) {		// ピリオドがくればリレー指定
		// ビットデバイスに*更に*リレー指定はできないです *A*
		if (nDeviceType == 1) {
			return (FALSE);
		}
#ifndef _LINUX
		// 2005.01.11 change by T.Matsuoka リレー部16進入力/表示対応 [s]
		// 16進入力/表示モードかつ｢SYSMAC-PLC｣の場合は16進で検査
		if(( HEX_EDIT_MODE == HEX_EDIT_MODE_ON ) &&
			(( hData->wTarget==0 )||( hData->wTarget==2 )||( hData->wTarget==3 ))){
			for (j = 0; j < len - i; j++)
				if (! _istxdigit (pszString[i + 1 + j]))
					break;
				if (j == 0)
					return FALSE;
				
				memcpy (szVal, pszString + i + 1, j * sizeof(TCHAR));
				
				szVal[j] = _T('\0');
				if (_stscanf (szVal, _T("%x"), nRelay) != 1)
					return FALSE;
				
		} else {
#endif
			for(j = 0; j < len - i; j++) {
				if (! _istdigit(pszString[i + 1 + j])) {
					break;
				}
			}
			if (j == 0) {
				return (FALSE);
			}
			
			memcpy(szVal, pszString + i + 1, j * sizeof(TCHAR));
			szVal[j] = _T('\0');
			
			*nRelay = _ttoi(szVal);
#ifndef _LINUX
		}
		// 2005.01.11 change by T.Matsuoka リレー部16進入力/表示対応 [s]
#endif
		// リレーの範囲が間違っている
		if ((*nRelay < 0) || (15 < *nRelay)) {
			return (FALSE);
		}
		*nPos += j + 1;
	}
	else {
		// リレー指定はされていない
		*nRelay = -1;
	}
	
	/* PTメモリなのでＯＫ */
	if (hData->wHostID == 0) {
		if (*nRelay >= 0) {
			return (FALSE);		// PTメモリにはリレー指定できない
		}
#ifndef _LINUX		
		/// PTメモリ種別をしらべて、それぞれ最小、最大アドレス範囲を調べる
		/// V3.0版では、通常機能部品であれば、最大アドレスをPT_B_USER_MAX、
		/// PT_B_USER_MAXのサイスで確認するように変更する
		/// ※デバイスライブラリ構成部品かどうかの判断は、IPSSGeMyPartsDevLibFlag関数
		/// で確認する。また、デバイスライブラリ部品の最大値は、PT_B_MAX,
		/// PT_W_MAX値を使用する。
		switch (wChannel)
		{
		case $B:
#if defined(RUN)
			if (PT_B_MIN <= *lChannel && *lChannel <= PT_B_MAX)
				return TRUE;
#else
			if (IPSSGeMyPartsDevLibFlag (pHandle) == 1)
			{
				if (PT_B_MIN <= *lChannel && *lChannel <= PT_B_MAX)
					return TRUE;
			}
			else {
				if (PT_B_MIN <= *lChannel && *lChannel <= PT_B_USER_MAX)
					return TRUE;
			}
#endif
			break;
			
		case $W:
#if defined(RUN)
			if (PT_W_MIN <= *lChannel && *lChannel <= PT_W_MAX)
				return TRUE;
#else
			if (IPSSGeMyPartsDevLibFlag (pHandle) == 1)
			{
				if (PT_W_MIN <= *lChannel && *lChannel <= PT_W_MAX)
					return TRUE;
			}
			else {
				if (PT_W_MIN <= *lChannel && *lChannel <= PT_W_USER_MAX)
					return TRUE;
			}
#endif
			break;
			
		case $SB:
			// todo 3.	$SB追加
#if defined(RUN)
			if (PT_SB_MIN <= *lChannel && *lChannel <= PT_SB_MAX_V6){
				return TRUE;
			}
#else
			if( IPSSGetVersionInfo(pHandle) >= 0x600 ) {
				if (PT_SB_MIN <= *lChannel && *lChannel <= PT_SB_MAX_V6){
					return TRUE;
				}
			}else{
				if (PT_SB_MIN <= *lChannel && *lChannel <= PT_SB_MAX){
					return TRUE;
				}
			}
#endif
			break;
		case $SW:
			// todo 2. NSV620:SW38拡張
#if defined(RUN)
			if (PT_SW_MIN <= *lChannel && *lChannel <= PT_SW_MAX_V620){
				return TRUE;
			}
#else
			if( IPSSGetVersionInfo(pHandle) >= 0x620 ) {
				if (PT_SW_MIN <= *lChannel && *lChannel <= PT_SW_MAX_V620){
					return TRUE;
				}
			}else if( IPSSGetVersionInfo(pHandle) >= 0x600 ) {
				if (PT_SW_MIN <= *lChannel && *lChannel <= PT_SW_MAX_V6){
					return TRUE;
				}
			} else {
				if (PT_SW_MIN <= *lChannel && *lChannel <= PT_SW_MAX){
					return TRUE;
				}
			}
#endif
			break;
			
			//2000/03/02 $TRをフラグによって追加する Add by Y.Tsuji
		case $TR:
			if (TR_visible_flag
				&& PT_TR_MIN <= *lChannel && *lChannel <= PT_TR_MAX)
				return TRUE;
			break;
			/// todo 1. NSV6:$HB/$HW追加
		case $HB:
#if defined(RUN)
			if (PT_HB_MIN <= *lChannel && *lChannel <= PT_HB_MAX)
				return TRUE;
#else
			if (IPSSGeMyPartsDevLibFlag (pHandle) == 1)
			{
				if (PT_HB_MIN <= *lChannel && *lChannel <= PT_HB_MAX)
					return TRUE;
			}
			else {
				if (PT_HB_MIN <= *lChannel && *lChannel <= PT_HB_USER_MAX)
					return TRUE;
			}
#endif
			break;
			
		case $HW:
#if defined(RUN)
			if (PT_HW_MIN <= *lChannel && *lChannel <= PT_HW_MAX)
				return TRUE;
#else
			if (IPSSGeMyPartsDevLibFlag (pHandle) == 1)
			{
				if (PT_HW_MIN <= *lChannel && *lChannel <= PT_HW_MAX)
					return TRUE;
			}
			else {
				if (PT_HW_MIN <= *lChannel && *lChannel <= PT_HW_USER_MAX)
					return TRUE;
			}
#endif
			break;
		}
		
		return FALSE;
#else
		return (TRUE);
#endif	
        }
#ifndef _LINUX
		// 値の範囲チェック
		if (*lChannel < (INT) ChannelList[nDeviceIndex].uiMin
			|| (INT) ChannelList[nDeviceIndex].uiMax < (*lChannel + wBoreOffset))
			return FALSE;
#endif
		// MITSUBISHI && BIT && リレー指定無し	*A*
		if ((nVendor == 1) && (nDeviceType == 1) && (*nRelay == -1)) {
			*nRelay = (short)(*nChannel % 16);		//[NSV3 Porting]
			*nChannel = *nChannel / 16;
			
			if (bBitDevAsWordDev) {
				// ビットデバイスをワードデバイスとして認識するには16接点単位での指定が必要
				if (*nRelay) {
					return FALSE;
				}
				*nRelay = -1; // ワードデバイスでは指定があってはならない
			}
		}
#ifndef _LINUX
		// リレー指定できないデバイス
		if (! ChannelList[nDeviceIndex].bUseRelay && 0 <= *nRelay)
			return FALSE;
#endif
		return TRUE;
}


//2000/03/31 インデックスの指定機能を追加 Add by Y.Tsuji.
BOOL GetIndex(void *pHandle, TCHAR *pszString, HOST *hData, short *nIndex, short *nPos)
{
	ASSERT((pszString!=NULL)&&(nIndex!=NULL)&&(nPos!=NULL));
	
	int i, len;
	unsigned int uiVal;
	TCHAR szVal[256];
	
	*nIndex = -1;
	
	if((len = (int)_tcslen(pszString)) == 0) {		//[NSV3 Porting]
		/* インデックスが指定されていなかった */
		return TRUE;
	}
	
	if (pszString[0] != _T('I')) {
		/* インデックスではない */
		return FALSE;
	}
	
	(*nPos)++;
	
	/* 数値部分をカウントする */
	for(i = 1; i < len; i++) {
		if(!_istdigit(pszString[i])) break;
	}
	if(i == 1) return FALSE;
	
	memcpy(szVal, pszString + 1, (i - 1) * sizeof(TCHAR));
	szVal[i] = _T('\0');
	if (_stscanf((const char*)szVal, ("%u"), &uiVal) != 1) {		//[NSV3 Porting]
		return FALSE;
	}
	
	if (!(0 <= uiVal && uiVal <= 9)) {
		/* インデックスの範囲が間違っている */
		return FALSE;
	}
	
	*nPos += i - 1;
	*nIndex = (WORD)uiVal;
	
	return TRUE;
}


/**
* ﾃﾞﾊﾞｲｽ文字列を構造体に変換する
* ラン ○(必須) / ビルダ ○(必須)
*
* @retval		true		正常
* @retval		false		エラーあり（変換不可）
*
* @date		'99.05.01
* @author		有吉 健一
*/
int PNLLDStructFromLDStrings(
							 void *pHandle,			// (i)部品ハンドル
							 _TCHAR *pszString,		// (i)デバイス文字列
							 PLOCAL_DEVICE pLocDev,	// (o)変換結果
							 void *nPlcType)			// (i)任意引数
{
	POMRON_DEVICE pOmDev;
	pOmDev = (POMRON_DEVICE)pLocDev;
	
	long lLen;
	if ((lLen = (long)_tcslen (pszString)) == 0)		//[NSV3 Porting]
		return (FALSE);
	
	TCHAR szString [257];
	_tcscpy( szString,pszString );
	//[NSV3 Porting]:: Changed szString to pszString
	// ホストデータファイルの読込み
	short 	nPos = 0;
#ifdef _LINUX
	HOST hData;
	memset (&hData, 0, sizeof (hData));
	if( GetHostData( pHandle, pszString, pHostDataGlobal, &hData, &nPos ) == FALSE ){
		return (FALSE);
	}
#else
	HOST *pHostData;
	pHostData = LoadHostDataFile (pHandle);
	// ホスト名文字列の検索(簡単な文法チェック？)
	HOST hData;
	memset (&hData, 0, sizeof (hData));	//ariyoshi
	if (pHostData){
		if (! GetHostData (pHandle, szString, pHostData, &hData, &nPos)){
			return (FALSE);
		}
	}
#endif
	
	WORD 	wChannel = 0;
	long	lAddress = 0;
	short 	nRelay, nIndex;
	
	if( hData.wHostID != 0 ){
		/// 本体ランでは、未使用
		if( GetChannelData( pHandle, &pszString[nPos], &hData, &wChannel, &nPos ) == FALSE ) return FALSE;
	}else{
		/// Finsマクロのレスポンス時に使用
		if( GetPTMemoryData( pHandle, &pszString[nPos], &hData, &wChannel, &nPos ) == FALSE ) return FALSE;
	}
	
	// アドレス数値文字列の解析
	if (! GetAddress (pHandle, &pszString[nPos], &hData, wChannel, &lAddress, &nRelay, &nPos)){
		return (FALSE);
	}
	
	// インデックスの指定機能
	if (! GetIndex (pHandle, &pszString[nPos], &hData, &nIndex, &nPos)) {
		return (FALSE);
	}
	
	pOmDev->wHostID = hData.wHostID;
	pOmDev->nDev = wChannel;
	if (nRelay != -1) {
		pOmDev->bBit = 1;
		pOmDev->nBitPos = nRelay;
	} else {
		pOmDev->bBit = 0;
		pOmDev->nBitPos = 0;
	}
	// インデックスの指定機能
	if (nIndex < 0) {
		pOmDev->bIndex = 0;
		pOmDev->nIndexNo = 0;
	} else {
		pOmDev->bIndex = 1;
		pOmDev->nIndexNo = nIndex;
	}
	
	/// NS Ver3.0 PTﾒﾓﾘ最大65536まで拡張したため short->longに変更
	pOmDev->lAddress = lAddress;

	return(TRUE);
}

int GetHostID( PLOCAL_DEVICE pLocDev )
{
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )pLocDev;
	if( pOmDev->nDev == TAGDEVICENO ){	//タグ変数
		PTAG_DEVICE pTagDev = ( PTAG_DEVICE )pLocDev;
		return pTagDev->wHostID;		
	}else{
		return pOmDev->wHostID;		
	}
}

///////////////////////////////////////////////////////////////////////////////
/**
* 構造体→ユーザ入力イメージの文字列に変換する関数です。 \n
* ホストに応じたアドレス文字列作成関数を呼び出します。
*
* @param void *pHandle \n
*         I: 部品ハンドルのポインタ
* @param PLOCAL_DEVICE pLocDev \n
*         I: 変換結果を格納するローカルデバイス構造体のポインタ
* @param _TCHAR *pszString \n
*         O: 変換された文字列を格納するバッファのポインタ([SerialA:DM00000.00])
* @param WORD nType \n
*         I: 変換形式(0=通信I/F形式/1=ﾕｰｻﾞ入力ｲﾒｰｼﾞ形式/2=デバイス種別のみ）
*
* @return int true  :正常
*			   false :結果がデバイス範囲外（アドレスが３２７６７以上となり、変換不可）
*
* @see PNLLDStringFromLDStructIndex()
* @note 
* @todo 1. 2003.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
* @todo 2.	2007.08.10 [NSV700] 三菱Qシリーズ対応(MCプロトコル)
* @todo 3.	2007.09.19 [NSV800] RockWell DF1対応
* @todo 4.	2008.01.09 [NSV800] Modbus RTU対応
*
*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/19: NS-Dでの変更を移植					*/
/*-------:------:-------------:--------:------------------------------------*/
/* 		 :		: 			  :		   : 									*/
/****************************************************************************/
int PNLLDStringFromLDStruct(
							void *pHandle,			// (i)部品ハンドル
							PLOCAL_DEVICE pLocDev,	// (i)デバイス文字列
							_TCHAR *pszString,		// (o)変換文字列
							WORD nType )			// (i)変換形式
{
	ASSERT(pszString!=NULL);
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )pLocDev;;
	*pszString = NULL;
	
	////////////////////////////////////////
	// ホスト種別ごとに振り分け…
	if( GetHostID(pLocDev) == 0 ){	
		// PTメモリ
		return PNLLDStringFromLDStruct_PT( pHandle, pLocDev, pszString );
		
	} else {

		HOST hData ;
		/// ホスト名が見つからなかった場合は仮に”???”としておく
		if ( !GetHostName( pHandle, GetHostID(pLocDev), &hData ) ){
			memset( &hData, 0, sizeof( HOST ) );		//[NSV3 Porting]
			_stprintf( hData.szHostName, (const char*)EMSG_MISSING_HOST_MESSAGE );		//[NSV3 Porting]
		}
		////////////////////////////////////////
		// hData.wTargetでホスト型の振り分け
		switch( hData.wTarget ){
		case PLC_TYPE_SERIAL: 		// SERIAL
		case PLC_TYPE_CV:			// SYSMAC-CV
		case PLC_TYPE_CS1:			// SYSMAC-CS1
			
		case PLC_TYPE_MIA:			// MELSEC-A
		case PLC_TYPE_MIQ:			// MELSEC-Q
		case PLC_TYPE_RTU_MP:		// YASUKAWA_MP
			return PNLLDStringFromLDStruct_PLC( pHandle, &hData, pOmDev, pszString, nType );
			break;
			
		// todo 2. 
		case PLC_TYPE_MIQ_MC:		//MELSEC-Q,QnA(MC Protocol)
			return PNLLDStringFromLDStruct_MelsecQ_MC( pHandle, &hData, pOmDev, pszString, nType );
			break;
		// todo 3. 
		case PLC_TYPE_DF1_SLC:		// DF1 SLC
		case PLC_TYPE_DF1_PLC5:		// DF1 PLC5
			return PNLLDStringFromLDStruct_DF1_typeSLC( pHandle, &hData, pOmDev, pszString, nType );
			break;
		case PLC_TYPE_DF1_CTRL_COMPACT:		// DF1 ControlLogix/CompactLogix
			return PNLLDStringFromLDStruct_DF1_typeCTRL( pHandle, &hData, pOmDev, pszString, nType );
			break;
		// todo 4.  
		case PLC_TYPE_MODBUS_MODICON:		// Modbus (Modiconアドレス)
		case PLC_TYPE_MODBUS_IEC61131:		// Modbus (IEC61131アドレス)
			return PNLLDStringFromLDStruct_Modbus( pHandle, &hData, pOmDev, pszString, nType );
			break;
			
		case PLC_TYPE_E5ZN: 		// E5ZN
		case PLC_TYPE_E5xN: 		// E5A/E/C/GN
		case PLC_TYPE_E5xR: 		// E5A/ER
			return PNLLDStringFromLDStruct_Thermo( pHandle, &hData, pOmDev, pszString, nType );
			break;
		case PLC_TYPE_CJ2:
		case PLC_TYPE_NJ:
			return PNLLDStringFromLDStruct_CJ2 (pHandle,&hData, pOmDev, pszString, nType);
		// 2008.04.17 [NSV700]横河FA-M3対応
		case PLC_TYPE_FA_M3:		// 横河FA-M3
			return PNLLDStringFromLDStruct_FA_M3( pHandle, &hData, pOmDev, pszString, nType );
			break;
		default:
			return PNLLDStringFromLDStruct_PLC( pHandle, &hData, pOmDev, pszString, nType );
			break;
		}
	}
	
	return FALSE;
}

///////////////////////////////////////////////////////////////////////////////
/**
* 構造体→ユーザ入力イメージの文字列に変換する関数です(CJ2用)。 \n
* ホストに応じたアドレス文字列作成関数を呼び出します。
*
* @param void *pHandle \n
*         I: 部品ハンドルのポインタ
* @param PLOCAL_DEVICE pLocDev \n
*         I: 変換結果を格納するローカルデバイス構造体のポインタ
* @param _TCHAR *pszString \n
*         O: 変換された文字列を格納するバッファのポインタ([SerialA:DM00000.00])
* @param WORD nType \n
*         I: 変換形式(0=通信I/F形式/1=ﾕｰｻﾞ入力ｲﾒｰｼﾞ形式/2=デバイス種別のみ）
*
* @return int true  :正常
*			   false :結果がデバイス範囲外（アドレスが３２７６７以上となり、変換不可）
*
* [2008/1/25][CJ2対応EIP対応][植田]
*/
int PNLLDStringFromLDStruct_CJ2(
		void 			*pHandle,	// (i)部品ハンドル
		HOST			*pHost,		// (i)ホスト情報ハンドル
		POMRON_DEVICE	pOmDev,		// (i)デバイス文字列
		_TCHAR			*pszString,	// (o)変換文字列
		WORD			nType)		// (i)変換フラグ
{
	if( pOmDev->nDev == TAGDEVICENO ){	//タグ変数
		return PNLLDStringFromLDStruct_TAG (pHandle,pHost, (PTAG_DEVICE)pOmDev, pszString, nType);
	}else{	   
		return PNLLDStringFromLDStruct_PLC( pHandle, pHost, pOmDev, pszString, nType );
	}
}

///////////////////////////////////////////////////////////////////////////////
/**
* 構造体→ユーザ入力イメージの文字列に変換する関数です。(INDEX付き） \n
* TYPE_LOCAL/TYPE_LOCALLとTYPE_TAGDECICEと分岐する関数
* 実装	:ラン ○(必須) / ビルダ ×(不要) \n
*
* @param void *pHandle \n
*         I: 部品ハンドルのポインタ
* @param PLOCAL_DEVICE pLocDev \n
*         I: 変換結果を格納するローカルデバイス構造体のポインタ
* @param _TCHAR *pszString \n
*         O: 変換された文字列を格納するバッファのポインタ([SerialA:DM00000i0])
* @param short sIndex \n
*         I: インデックス値(0-9)
* @param WORD nType \n
*         I: 変換形式(0=通信I/F形式/1=ﾕｰｻﾞ入力ｲﾒｰｼﾞ形式/2=デバイス種別のみ）
*
* @return int true  :正常
*			   false :結果がデバイス範囲外（アドレスが３２７６７以上となり、変換不可）
*				-1	 :引数チェックエラー
*
* @todo 1.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる
*/
int PNLLDStringFromLDStructIndex(
								 void *pHandle,			// (i)部品ハンドル
								 PLOCAL_DEVICE pLocDev,	// (i)デバイス文字列
								 _TCHAR *pszString ,		// (o)変換文字列
								 long sIndex,			// (i)インデックス値 todo 1.
								 WORD nType )			// (i)変換形式
{
	if( ((POMRON_DEVICE)pLocDev)->nDev == TAGDEVICENO ){
		return PNLLDStringFromLDStructTagIndex( pHandle, pLocDev, pszString, sIndex, nType );
	}else{
		return PNLLDStringFromLDStructAddressIndex( pHandle, pLocDev, pszString, sIndex, nType );
	}
}
	
///////////////////////////////////////////////////////////////////////////////
/**
* 構造体→ユーザ入力イメージの文字列に変換する関数です。(INDEX付き） \n
* 実装	:ラン ○(必須) / ビルダ ×(不要) \n
*
* @param void *pHandle \n
*         I: 部品ハンドルのポインタ
* @param PLOCAL_DEVICE pLocDev \n
*         I: 変換結果を格納するローカルデバイス構造体のポインタ
* @param _TCHAR *pszString \n
*         O: 変換された文字列を格納するバッファのポインタ([SerialA:DM00000i0])
* @param short sIndex \n
*         I: インデックス値(0-9)
* @param WORD nType \n
*         I: 変換形式(0=通信I/F形式/1=ﾕｰｻﾞ入力ｲﾒｰｼﾞ形式/2=デバイス種別のみ）
*
* @return int true  :正常
*			   false :結果がデバイス範囲外（アドレスが３２７６７以上となり、変換不可）
*				-1	 :引数チェックエラー
*
* @see 
* @note Indexを展開した文字列にし、ﾋﾞｯﾄ指定は文字列に反映しない。
* @todo 1. 2003.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応\n
* @todo 2.	2006.05.19 [NSV660]温調インデックス対応\n
* @todo 3.	2006.12.08 [APT06-064]温調でWRITECMEMができない件 不具合修正\n
* @todo 4.	2007.01.09 [NSV671_CX-D V203A CB9]Trajexiaの2ワードデバイス（TBR,VRR）は温調と同様のインデックス仕様とする。\n
* @todo 5.	2007.06.20 [NSV700] XtraDriveの2ワードデバイス（SYS）は温調と同様のインデックス仕様とする。\n
* @todo 6.	2007.09.19 [NSV700E] RockWell DF1対応 \n	
* @todo 7.	2007.11.09 [NSV700E] インデックス付きアドレスの場合、アドレス表示時にはi0をそのまま表示する。
* @todo 8.	2008.04.08 [NSV800] ｱﾄﾞﾚｽが負の値となった場合、すべて-1としてﾓﾆﾀ登録し、モニタ開始後エラーにする。
* @todo 9.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる
*
*/
int PNLLDStringFromLDStructAddressIndex(
								 void *pHandle,			// (i)部品ハンドル
								 PLOCAL_DEVICE pLocDev,	// (i)デバイス文字列
								 _TCHAR *pszString ,		// (o)変換文字列
								 long sIndex,			// (i)インデックス値 todo 9.
								 WORD nType )			// (i)変換形式
{
	/// todo 3. 引数チェック追加
	if( pHandle == NULL || pLocDev == NULL ){
		return -1;
	}
	
	POMRON_DEVICE ppdLocDev		 = NULL;
	OMRON_DEVICE DevTmp			 = {0};
	long  laddr					 = 0;
	int   nBitPos				 = 0;
	short sCh					 = 0; 
	short sBit					 = 0;
	PPANEL_USER_DLL	pudData;		/// 書込みタイプ取得用
	PPANEL_RUN_GLOBAL pprgGrobal;	/// RUN共通外部変数
	
	pudData = ( PPANEL_USER_DLL )pHandle;
	pprgGrobal = pudData->getprgGlobal();
	ppdLocDev = (POMRON_DEVICE)pLocDev;
	
	pszString[0] = '\0';
	
	memcpy( &DevTmp, pLocDev, sizeof( OMRON_DEVICE ) );
	laddr 	= DevTmp.lAddress;
	nBitPos = DevTmp.nBitPos;

	BOOL bDevTR = FALSE;
	BOOL bDF1BitElmentDevice = FALSE;		// エレメント番号をインデックスするデバイス
	
	HOST hostInfo = {0};
	GetHostFromHostID( DevTmp.wHostID, &hostInfo );

	// todo 7. アドレス表示の場合はインデックスをそのまま表示する。
	if( nType == PNLLD_USER_IMAGE ){
		return PNLLDStringFromLDStruct( pHandle, ( PLOCAL_DEVICE )&DevTmp, pszString, nType );			
	}

	// todo 6. 指定アドレスのエリアリスト位置を取得
	PAREA_LIST_FILE_DATA pAreaList = NULL;
	int nWord = 0;
	int nElement = 0;
	int nBitPosition = 0;
	
	// 2007.09.29 現状はDF1のみ処理を通す。
	if( ISDF1( hostInfo.wTarget ) ){
		pAreaList = IPSSGetAreaListPosition( pHandle, &DevTmp );
		if( !pAreaList ){
			return -1;
		}
		
		if( IS_DF1_WORD_NUM( DevTmp.nDev ) ){
			// WRITECMEMはワード、ビット単位でインデックスする
			if( pprgGrobal->getAddrIndexType() != WRITE_TYPE_SYNC ){
				
				// T,C,R,STはエレメント番号をインデックスする
				IPSSGetElementNumber( &DevTmp, hostInfo.wTarget, nWord, nElement, nBitPosition );
				laddr = nElement;
				nBitPos = nBitPosition;
				// T,C,Rはビット指定の場合でもインデックスするのはエレメント番号のため、
				// ビットの場合の処理をしないよう、ビットフラグを落としておく。STはビット指定なし。
				if( DevTmp.bBit ){
					DevTmp.bBit = 0;
					bDF1BitElmentDevice = TRUE;
				}
			}
		}
	}
	
	
	/* $TRの場合、チャネルにもかかわらずDevTmp.bBitの値が入っている不具合回避(00/10/03)  */
	if(DevTmp.bIndex) {
		/// todo 2. 2006.05.19	[NSV660]新温調対応
		if( DevTmp.nDev == DEV_TR ) {		/* 00/10/03 ＄TRは無効とする */
			if(hostInfo.wTarget == 0){
				bDevTR = TRUE;
			}
		}
		if(bDevTR == FALSE){
			/// 00/09/27 ﾏｸﾛからの呼び出し時対応(ﾋﾞｯﾄ指定)
			if(DevTmp.bBit) {
				// 従来処理
				sCh = sIndex / 16;		/* ﾁｬﾈﾙ部 					*/
				sBit = sIndex % 16;		/* ﾋﾞｯﾄ部 					*/
				laddr += sCh;			/* ﾁｬﾈﾙ部にINDEXﾁｬﾈﾙ分足す 	*/
				nBitPos += sBit;		/* ﾋﾞｯﾄ部にINDEXﾋﾞｯﾄ分足す 	*/
				if(nBitPos >= 16){		/* INDEXﾋﾞｯﾄ部が16以上は、	*/
					nBitPos -= 16;		/* ﾁｬﾈﾙ部もﾌﾟﾗｽ１			*/
					laddr ++;
				}
				else if(nBitPos < 0){	/* INDEXﾋﾞｯﾄ部が0以下は、	*/
					nBitPos += 16;		/* ﾁｬﾈﾙ部もﾏｲﾅｽ１			*/
					laddr --;
				}
			}else{
				// 2007.09.29 現状はDF1のみエリアリストを使用した処理を通す。
				if( ISDF1( hostInfo.wTarget ) ){
					if( !( pAreaList->AddrUnit == UNIT_TYPE_DWORD ) ){	
						// チャネル指定時は、そのまま計算
						laddr += sIndex;
					}else {
						// 2ワードの場合 通常処理
						if( pprgGrobal->getWriteType() != WRITE_TYPE_SYNC ){
							laddr += (sIndex * 2);		
						}else{
							// WRITECMEMのときは2倍しない
							laddr += sIndex;
						}
					}
					
				}else{
					/// todo 2. 2006.05.19	[NSV660]新温調 アドレスインデックス指定対応
					if( !( ( hostInfo.wTarget >= PLC_TYPE_EJ1 && hostInfo.wTarget <= PLC_TYPE_E5xR_New ) || 
						( hostInfo.wTarget >= PLC_TYPE_E5ZN && hostInfo.wTarget <= PLC_TYPE_E5xR ) 	 ||
						/// todo 4.	2007.01.09 Trajexia2ワードデバイス
						( hostInfo.wTarget == PLC_TYPE_TRAJEXIA && ( DevTmp.nDev == 11 || DevTmp.nDev == 25 ) ) || 
						// todo 5.XtraDrive
						( hostInfo.wTarget == PLC_TYPE_XTRADRIVE && DevTmp.nDev == 11 ) ) ){
						/// チャネル指定時は、そのまま計算
						laddr += sIndex;		
					}else {
						/// 温調通常処理（ WRITECMEM以外の場合 ）
						if( pprgGrobal->getWriteType() != WRITE_TYPE_SYNC ){
							laddr += (sIndex * 2);		
						}else{
							/// todo 3. 2006.12.08	[APT06-064]WRITECMEMのときは2倍しない
							laddr += sIndex;
						}
					}
				}
			}
		} else {
			/* $TR指定の場合 */
			nBitPos = 0;
			laddr += sIndex;
		}
	}
	
	// todo 6. DF1の特殊インデックスアドレス
	if( ISDF1( hostInfo.wTarget ) && IS_DF1_WORD_NUM( DevTmp.nDev ) ){
		// WRITECMEMはワード、ビット単位でインデックスする
		if( pprgGrobal->getAddrIndexType() != WRITE_TYPE_SYNC ){
			// T,C,R,ST
			// インデックスしたエレメント番号をセット
			DevTmp.bIndex = 0;
			
			// ビット指定の場合、再度ビットフラグをセット
			if( bDF1BitElmentDevice ){
				DevTmp.bBit = 1;
				bDF1BitElmentDevice = FALSE;
			}
			IPSSSetElementNumber( &DevTmp, hostInfo.wTarget, nWord, laddr, nBitPos );
			
		// WRITECMEM時はワード単位でインデックス
		}else{
			DevTmp.bIndex = 0;
			DevTmp.lAddress = laddr;
			DevTmp.nBitPos = nBitPos;
		}
	}else{
		DevTmp.bIndex = 0;
		DevTmp.lAddress = laddr;
		DevTmp.nBitPos = nBitPos;
	}
	
	/// todo 8. [NSV800] アドレスが負の場合、-1をセットしておく。
	///                  CPROCでアドレスが-1の場合、アドレス異常にする。
	if( DevTmp.lAddress < 0 ) {
		DevTmp.lAddress = -1;
	}
	
	return PNLLDStringFromLDStruct( pHandle, ( PLOCAL_DEVICE )&DevTmp, pszString, nType );
}

///////////////////////////////////////////////////////////////////////////////
/**
* 構造体→ユーザ入力イメージの文字列に変換する関数です。タグ変数版(INDEX付き） \n
* 実装	:ラン ○(必須) / ビルダ ×(不要) \n
*
* @param void *pHandle \n
*         I: 部品ハンドルのポインタ
* @param PLOCAL_DEVICE pLocDev \n
*         I: 変換結果を格納するローカルデバイス構造体のポインタ
* @param _TCHAR *pszString \n
*         O: 変換された文字列を格納するバッファのポインタ([SerialA:DM00000i0])
* @param short sIndex \n
*         I: オフセット値
* @param WORD nType \n
*         I: 変換形式(0=通信I/F形式/1=ﾕｰｻﾞ入力ｲﾒｰｼﾞ形式/2=デバイス種別のみ）
*
* @return int true  :正常
*			   false :結果がデバイス範囲外（アドレスが３２７６７以上となり、変換不可）
*				-1	 :引数チェックエラー
*
*/
int PNLLDStringFromLDStructTagIndex(
								 void *pHandle,			// (i)部品ハンドル
								 PLOCAL_DEVICE pLocDev,	// (i)デバイス文字列
								 _TCHAR *pszString ,		// (o)変換文字列
								 long sIndex,			// (i)インデックス値
								 WORD nType )			// (i)変換形式
{
	if( pHandle == NULL || pLocDev == NULL ){
		return -1;
	}

	TAG_DEVICE DevTmp		= {0};
	memcpy( &DevTmp, pLocDev, sizeof( TAG_DEVICE ) );
	
	pszString[0] = '\0';

	if( nType == PNLLD_USER_IMAGE ){
		// アドレス表示の場合はインデックスをそのまま表示する。
		return PNLLDStringFromLDStruct( pHandle, ( PLOCAL_DEVICE )&DevTmp, pszString, nType );			
	}

	DWORD lListNo = GetTagDeviceToListNo( (WORD)DevTmp.lListNo1, (WORD)DevTmp.lListNo2 );
	//すでにエラーになってなければオフセット計算を行う。
	if( !IsDataTypeCheckError( DevTmp.lListNo1 ) ){
		lListNo += (DWORD)sIndex;
	}
	WORD	tempListNo2=0;	// lListNo2はビットフィールドのため、参照型引数として指定できない。そのため、テンポラリ変数を定義する。
	GetListNoToTagDevice( lListNo, DevTmp.lListNo1, tempListNo2 );
	DevTmp.lListNo2=tempListNo2;
	return PNLLDStringFromLDStruct( pHandle, ( PLOCAL_DEVICE )&DevTmp, pszString, nType );
}

/**
* 指定されたパラメータからアドレスＮＵＭ構造体を生成する関数です。\n
* 
* @param void *pHandle 	I: 部品ハンドル
* @param short h  			I: Host番号(0:内部ﾒﾓﾘ,1:SerialA,2:SerialB,3以降:ETN,CLK) 
* @param short ch   		I: ﾎｽﾄｱﾄﾞﾚｽ種別 
* @param long addr   		I: ｱﾄﾞﾚｽ(0-32767) 
* @param short r	 		I: ﾘﾚｰ番号(0-15) 
* @param short nFlag 		I: ﾏｸﾛObjﾌﾗｸﾞ(1=Bit OM,2=Word OM,3=Long OM)
* @param ADDRESS_NUM pAddrNum	O: 変換結果
*
* @return int 1:正常終了／-1:変換失敗
*
* @see IPSSGetPlcData
* @note NSV6.1 YKK対応で追加
* @todo 1. 2005.10.07 NSV627:GB/GW追加
*  @todo 2. 2005.07.15 [NSV650]無効な種別(999)の場合ｴﾗｰにならない(ﾗﾝﾀｲﾑから指摘)
*
*/
int PNLLDStructFromLDPara(  void *pHandle, short h, short ch, long addr, short r, short nFlag,
						  ADDRESS_NUM *pAddrNum)
{
	long lLen;
	short nPos = -1;
	long	lChannel = 0;	/// NS Ver3.0で65535まで拡張したため short->longに変更
	WORD 	wChannel = 0;
	short 	nRelay, nIndex;
	POMRON_DEVICE pOmDev;
	int	i;
	/*  PTメモリアドレス種別番号対応表 
	0	1	2	3	4	5	6   7   8
	$B,	$W, $SB,$SW,$TR,$HB,$HW,$GB,$GW
	$B		:0->0(B)
	$W		:1->1(W)
	$SB		:2->2(B)
	$SW		:3->3(W)
	$HB		:4->5(B)
	$HW		:5->6(W)
	$GB		:6->7(B) todo 1.
	$GW		:7->8(W) todo 1.
	*/
	int PtAddrKndToDevB[9] = {
		/*  0     1     2     3     4     5     6     7     8    9  */
		0,99999,    2,99999,99999,	4,99999,   6, 99999,
	};
	int PtAddrKndToDevW[9] = {
		/*  0     1     2     3     4     5     6     7     8    9  */
		99999,    1,99999,    3,99999,99999,    5, 99999,    7,
	};
	
	/*  ＰＬＣメモリアドレス種別番号対応表 
	0			1			2			3			4		5		6
	DEV_RELAY, DEV_HRELAY, DEV_ARELAY, DEV_LRELAY, DEV_TIM, DEV_CNT,DEV_DM,
	7		8		9		10		11		12		13		14		15
	DEV_EM, DEV_EM0,DEV_EM1,DEV_EM2,DEV_EM3,DEV_EM4,DEV_EM5,DEV_EM6,DEV_EM7,
	16		17		18		19		20		21		22		23		24
	DEV_EM8,DEV_EM9,DEV_EMA,DEV_EMB,DEV_EMC,DEV_WR, DEV_TK, DEV_TU, DEV_CU,
	リレー(CIO)			: 100->0
	保持リレー(HR) 		: 101->1
	補助記憶リレー(AR)	: 102->2
	リンクリレー(LR)	: 103->3
	内部補助リレー(WR)	: 104->21
	タイムアップフラグ(TU)/タイマ(TIM)	: 200->23/4
	カウントアップフラ(CU)/カウンタ(CNT): 201->24/5
	データメモリ(DM)		: 300->6
	拡張データメモリ(EM)	: 301->7
	拡張データメモリ0(EM0)	: 302->8
	拡張データメモリ1(EM1)	: 303->9
	拡張データメモリ2(EM2)	: 304->10
	拡張データメモリ3(EM3)	: 305->11
	拡張データメモリ4(EM4)	: 306->12
	拡張データメモリ5(EM5)	: 307->13
	拡張データメモリ6(EM6)	: 308->14
	拡張データメモリ7(EM7)	: 309->15
	拡張データメモリ8(EM8)	: 310->16
	拡張データメモリ9(EM9)	: 311->17
	拡張データメモリA(EMA)	: 312->18
	拡張データメモリB(EMB)	: 313->19
	拡張データメモリC(EMC)	: 314->20
	拡張データメモリC(EMD)	: 315->21
	拡張データメモリC(EME)	: 316->22
	拡張データメモリC(EMF)	: 317->23
	拡張データメモリC(EM10)	: 318->24
	拡張データメモリC(EM11)	: 319->25
	拡張データメモリC(EM12)	: 320->26
	拡張データメモリC(EM13)	: 321->27
	拡張データメモリC(EM14)	: 322->28
	拡張データメモリC(EM15)	: 323->29
	拡張データメモリC(EM16)	: 324->30
	拡張データメモリC(EM17)	: 325->31
	拡張データメモリC(EM18)	: 326->32
	*/
	int AddrKndToDevB[] = {
	 	  /*  0     1     2     3     4     5     6     7     8     9  */
			100,  101,  102,  103,99999,99999,  300,  301,  302,  303,	/* 0 */
			304,  305,  306,  307,  308,  309,  310,  311,  312,  313,	/* 10 */
			314,  104,99999,  200,  201,99999,99999,99999,99999,99999,	/* 20 */
		  99999,99999,99999,99999,99999,99999,99999,99999,99999,99999,	/* 30 */
			315,  316,  317,  318,  319,  320,  321,  322,  323,  324,	/* 40 */
			325,  326, 													/* 50 */
			};
	int AddrKndToDevW[] = {
	 	  /*  0     1     2     3     4     5     6     7     8    9  */
			100,  101,  102,  103,  200,  201,  300,  301,  302, 303,	/* 0 */
			304,  305,  306,  307,  308,  309,  310,  311,  312, 313,	/* 10 */
			314,  104,99999,  200,  201,99999,99999,99999,99999,99999,	/* 20 */
		  99999,99999,99999,99999,99999,99999,99999,99999,99999,99999,	/* 30 */
			315,  316,  317,  318,  319,  320,  321,  322,  323,  324,	/* 40 */
			325,  326, 													/* 50 */
			};

	if(!pAddrNum) {
		return -1;
	}
	memset(pAddrNum,0,sizeof(ADDRESS_NUM));
	if( nFlag == LONG_F ) {
		pAddrNum->nType = TYPE_LOCALL;
	} else {
		pAddrNum->nType = TYPE_LOCAL;
	}
	
	pOmDev = (POMRON_DEVICE)&pAddrNum->data.localdevDev;
	memset(pOmDev,0,sizeof(OMRON_DEVICE));
	
	/* V650:拡張ｼｽﾃﾑﾒﾆｭｰ中はﾎｽﾄ番号が254の場合にNSJ専用処理とする 2005.10.06 */
	if( ( IPSSIsSystemMenu( pHandle,-1 ) == 2 ) && h == NSJ_HOST_ID ){
		pOmDev->wHostID = h;
	}else{
		/// todo 1. 2004/09/21 hは、ﾎｽﾄID→ﾎｽﾄ番号に変更する。
		pOmDev->wHostID = PNLCheckHostNo( pHandle, h );		
		if( pOmDev->wHostID == 0xFFFF ){
			pOmDev->wHostID = 0;	///ﾎｽﾄが無い場合は内部ﾒﾓﾘをｾｯﾄしておく
		}		
	}	
	if( h!=0 && pOmDev->wHostID==0 ) {
#if 0		// ﾎｽﾄの有無は、PNLCheckHostNoで確認する
		return -1;
#endif
	}
	if (nFlag == BIT_F) {
		if( h==0 ) {
			pOmDev->nDev = 255;		// todo 2.
			for(i = 0; i < (sizeof(PtAddrKndToDevB)/sizeof(int)); i++) {
				if( PtAddrKndToDevB[i] == ch ) {
					pOmDev->nDev = i;
					break;
				}
			}
			if(pOmDev->nDev==255) {	// todo 2.
				return -1;
			}
			if( pOmDev->nDev==SMEM_OM_SB && addr>MAX_SB_OM_NUM) {
				return -1;
			}
		} else {
			pOmDev->nDev = 255;		// todo 2.
			for(i = 0; i < (sizeof(AddrKndToDevB)/sizeof(int)); i++) {
				if( AddrKndToDevB[i] == ch ) {
					pOmDev->nDev = i;
					break;
				}
			}
			if(pOmDev->nDev==255) {	// todo 2.
				return -1;
			}
		}
		pOmDev->bBit = 1;
		pOmDev->nBitPos = r;
	} else {
		if( h==0 ) {
			pOmDev->nDev = 255;		// todo 2.
			for(i = 0; i < (sizeof(PtAddrKndToDevW)/sizeof(int)); i++) {
				if( PtAddrKndToDevW[i] == ch ) {
					pOmDev->nDev = i;
					break;
				}
			}
			if(pOmDev->nDev==255) {	// todo 2.
				return -1;
			}
			if( pOmDev->nDev==SMEM_OM_SW && addr>MAX_SW_OM_NUM) {
				return -1;
			}
		} else {
			pOmDev->nDev = 255;		// todo 2.
			for(i = 0; i < (sizeof(AddrKndToDevW)/sizeof(int)); i++) {
				if( AddrKndToDevW[i] == ch ) {
					pOmDev->nDev = i;
					break;
				}
			}
			if(pOmDev->nDev==255) {	// todo 2.
				return -1;
			}
		}
		pOmDev->bBit = 0;
		pOmDev->nBitPos = 0;
	}
	pOmDev->bIndex = 0;
	pOmDev->nIndexNo = 0;
	pOmDev->lAddress = addr;
	
	return 1;
}
	
/////////////////////////////////////////////////////////////////////
// ＣＳＶ文字列から指定順の項目を取り出す
//   cSrc : 元のＣＳＶ文字列
//   cRcv : 取り出した項目の受け取りバッファ
//   nNo  : 取り出す項目の番号
//   nflg : スペース処理フラグ ( 0:半角ｽﾍﾟｰｽ抜く  他:そのまま )
// 戻り値　正数:正常，　その他:異常
static long GetCsvDat( char *cSrc, char *cRcv, short nNo, short nflg )
{
    short nCnt = 0;
    short i,j;
	
    if ( cSrc == NULL ) return( -1 );
    if ( cRcv == NULL ) return( -1 );
    if ( nNo  <  1    ) return( -1 );
	
    for( i=j=0 ; ; i++ ){
        if ( cSrc[i] == 0x0D ) break;   // 改行コード→終了
        if ( cSrc[i] == 0x0A ) break;   // 改行コード→終了
        if ( cSrc[i] == 0x00 ) break;   // NULLを発見→終了
		
        if ( cSrc[i] == ',' ){          // [,]で次の項目
            nCnt += 1;
            if ( nCnt == nNo ) break;
        }
        else if ( nCnt == nNo-1 ){      // 指定順の項目を取得
            if ( nflg == 0 && cSrc[i] == 0x20 ) continue;
            cRcv[j] = cSrc[i];
            j++;
        }
		
    }
    cRcv[j] = 0x00;                     // 受け側の最後にNULL設定
	
    return( j );
}

///////////////////////////////////////////////////////////////////
/**
* getComConfig
* @param	MSG_HOST_INFO *comData\n
* 			I:
* @param	int nVersion \n
* 			I:
* @return	1:成功/0:失敗 \n
* @see		getSbSwConfigV6() \n
*
*/		
static void getComConfig(MSG_HOST_INFO *comData, int nVersion)
{
	char 	szBuf[256],cRcv[32],szIniData[256];
	int		n;
	long	lret;
	int 	i,nsize;
	
	if( nVersion < 0x600 ) {
		/// 通信周期取得
		n = GetPrivateProfileString(SysIni_key[0].szKey1,SysIni_key[0].szKey2,
			SysIni_key[0].szDefault,
			szBuf,256,
			SysIni_key[0].szFileName);
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		if(n==0) 	comData->interval=20;
		else 		comData->interval=atoi(szBuf);
		/// タイムアウト時間
		n = GetPrivateProfileString(SysIni_key[1].szKey1,SysIni_key[1].szKey2,
			SysIni_key[1].szDefault,
			szBuf,256,
			SysIni_key[1].szFileName);
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		if(n==0) 	comData->timeout=3000;
		else 		comData->timeout=atoi(szBuf)*1000;
		/// リトライ回数
		n = GetPrivateProfileString(SysIni_key[2].szKey1,SysIni_key[2].szKey2,
			SysIni_key[2].szDefault,
			szBuf,256,
			SysIni_key[2].szFileName);
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		if(n==0) 	comData->retry=5;
		else		comData->retry=atoi(szBuf);
		/// 自動復帰
		n= GetPrivateProfileString(SysIni_key[3].szKey1,SysIni_key[3].szKey2,
			SysIni_key[3].szDefault,
			szBuf,256,
			SysIni_key[3].szFileName);
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		if(n==0) { comData->autoRevert=0; }
		else{
			if ( !strcmp(szBuf,"False") ) comData->autoRevert=0;
			else						  comData->autoRevert=1;
		}
		/// OMRON.HOST 情報ｾｯﾄ
		comData->hostCount = g_wTotalHostNum;
		memcpy(&comData->hosts, pHostDataGlobal, comData->hostCount * sizeof(HOST));
	} else {
		comData->hostCount = -1;
	}
	
	/// メモリリンク設定
	comData->memLnkKind = 0;
	n = GetPrivateProfileString(FgwApt_key[12].szKey1,FgwApt_key[12].szKey2,
								FgwApt_key[12].szDefault,
								szBuf,256,FgwApt_key[12].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n) {						/* $SBｱﾄﾞﾚｽ	*/
		for( i=1; i<=FGW_SERVICE; i++ ) {
			lret = GetCsvDat( szBuf, cRcv, i, 0);
			if( lret != 0 ) {
				if ( strcmp(cRcv, MLK0) == 0 ) {
					comData->memLnkKind = 1;		// SerialAがﾒﾓﾘﾘﾝｸ接続
				}
				if ( strcmp(cRcv, MLK1) == 0 ) {
					comData->memLnkKind = 2;		// SerialBがﾒﾓﾘﾘﾝｸ接続
				}
			}
		}
	}
	///For debug start
	//	printf("timeout[%d],retry[%d],interval[%d],autoRevert[%d],hostCount[%d],memLnkKind[%d]\n",
	//			comData->timeout,comData->retry,comData->interval,comData->autoRevert,comData->hostCount,comData->memLnkKind);
	///For debug end
	
}

///////////////////////////////////////////////////////////////////
/**
* PNLLDStartCM
* 登録内容を通信プロセスに通知し通信開始状態にする関数です。\n
* 
* @param void *pHandle\n
*         I:部品ハンドル
* @param short sCmNo \n
*         I:CM番号（0固定）
* @param short Func \n
*         I:0:SB/SW情報付きで登録開始/1:SB/SW情報なしで登録開始
* @return int  ０:成功 / １:失敗
* @see 
* @note プロジェクト選択時、CMが選択されていた場合,コールされる。(CM起動する。)
*
* @todo 1. 2004.02.12 NSV6:通信ﾀｽｸ処理を開始させるために実装する \n
* @todo 2.	2006.09.13	[NSV670] NT互換標準化対応 \n
*/
int PNLLDStartCM(
				 void *pHandle,			// (i)部品ハンドル
				 short sCmNo,			// (i)CM NO.
				 short Func)			// (i)0:SB/SWなしで通信開始 1:SB/SWありで通信開始
{
	PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
	if(!ppudData) {return (1);}

	PPANEL_RUN_GLOBAL pprgGlobal = ppudData->getprgGlobal();
	if( !pprgGlobal ){ return 1; }
	///todo 2.	2006.09.13 グローバル変数に格納
	pprgData = ppudData->getprgGlobal();

	/// SETCONFIG送信
	if( 0 != PNLLDSetCommunicationConfigurationCM(pHandle, sCmNo, Func) )
	{
		return 1;
	}

	if( Func == 0 ) {// SB/SW開始チェック
		///SBSWCONFIG送信
		if( 0 != PNLLDRegisterSBSWConfigurationCM(pHandle, sCmNo, Func) )
		{
			return 1;
		}
	} 
	
	return 0;
}

///////////////////////////////////////////////////////////////////
/**
* PNLLDSetCommunicationConfigurationCM
* SETCONFIGコマンドを送信します。\n
* V600以前の場合、hosttable.iniが存在していなかったため、自分でデータをセットします。
* ただし、現在は全て同じ処理になっています。意味が異なることを示すためだけに、if分岐しています。
* 
* @param void *pHandle\n
*         I:部品ハンドル
* @param short sCmNo \n
*         I:CM番号（0固定）
* @param short Func \n
*         I:0:SB/SW情報付きで登録開始/1:SB/SW情報なしで登録開始
* @return int  ０:成功 / １:失敗（常時0を返す）
* @see 
* @note プロジェクト選択時、CMが選択されていた場合,コールされる。(CM起動する。)
*		NSではCMは0固定。
*
*/
int PNLLDSetCommunicationConfigurationCM(void *pHandle,short sCmNo, short Func)
{
	PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
	if(!ppudData) {return 1;}

	PPANEL_RUN_GLOBAL pprgGlobal = ppudData->getprgGlobal();
	if( !pprgGlobal ){ return 1; }

	//登録内容を通信プロセスに通知
	MSG_HOST_INFO *comData = (MSG_HOST_INFO *)malloc(sizeof(MSG_HOST_INFO));
	memset(comData, 0, sizeof(MSG_HOST_INFO));
	if( IPSSGetVersionInfo(pHandle) < 0x600 ) {
		/// Ver6以前は、ホスト情報付きで接続要求発行
		if( Func == 1 ) {						// ﾓﾆﾀのみ
			//（処理的にはelseの方と同じですが、Funcの値が異なるので最終的に処理内容は異なってきます。それを明示するため、意図してif文を分けていると思われます。）
			getComConfig(comData,IPSSGetVersionInfo(pHandle) );
			VLA_ExSendMsg(0, 0, SETCONFIG, SETCONFIG, 0, sizeof(MSG_HOST_INFO), (CHAR *)comData, Func, 2);
		}else {
			/// RUN側はとりあえず接続要求発行しておく
			getComConfig(comData,IPSSGetVersionInfo(pHandle) );
			VLA_ExSendMsg(0, 0, SETCONFIG, SETCONFIG, 0, sizeof(MSG_HOST_INFO), (CHAR *)comData, Func, 2);
		}
	} else {
		/// Ver6以降は、接続要求のみ(CPROCは、HostTable.ini参照する)
		getComConfig(comData,IPSSGetVersionInfo(pHandle) );
		VLA_ExSendMsg(0, 0, SETCONFIG, SETCONFIG, 0, sizeof(MSG_HOST_INFO), (CHAR *)comData, Func, 2);
	}

	/// ﾒﾓﾘﾘﾝｸ接続ﾌﾗｸﾞをｾｯﾄする
	pprgGlobal->setwPCState(0, comData->memLnkKind);

	free(comData);
	return 0;
}

///////////////////////////////////////////////////////////////////
/**
* PNLLDRegisterSBSWConfigurationCM
* SBSWCONFIGコマンドを送信します。\n
* V600以前の場合、hosttable.iniが存在していなかったため、自分でデータをセットします。
* 
* @param void *pHandle\n
*         I:部品ハンドル
* @param short sCmNo \n
*         I:CM番号（0固定）
* @param short Func \n
*         I:0:SB/SW情報付きで登録開始/1:SB/SW情報なしで登録開始
* @return int  ０:成功 / １:失敗（常時0を返す）
* @see 
* @note プロジェクト選択時、CMが選択されていた場合,コールされる。(CM起動する。)
*		NSではCMは0固定。
*
*/
int PNLLDRegisterSBSWConfigurationCM(void *pHandle,short sCmNo, short Func)
{
	PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
	if(!ppudData) {return 1;}

	PPANEL_RUN_GLOBAL pprgGlobal = ppudData->getprgGlobal();
	if( !pprgGlobal ){ return 1; }

	if( IPSSGetVersionInfo(pHandle) < 0x600 ) {
		PNLLDGetSystemMemoryInfo( pprgGlobal, TYPE_SYS_SB, &configInfo.sbswData[TYPE_SYS_SB]);
		PNLLDGetSystemMemoryInfo( pprgGlobal, TYPE_SYS_SW, &configInfo.sbswData[TYPE_SYS_SW]);

		/// Ver6以前は、既存カテゴリで登録する
		getSbSwConfig(configInfo.sbswData,&configInfo.comData);
	}else{
		// NT互換モードの確認を行い設定データを取得する。
		SetNTCompatibleMode( configInfo.sbswData );

		//タグ変数情報は、IPPから取得する
		PNLLDGetSystemMemoryInfo( pprgGlobal, TYPE_SYS_SB, &configInfo.sbswData[TYPE_SYS_SB]);
		PNLLDGetSystemMemoryInfo( pprgGlobal, TYPE_SYS_SW, &configInfo.sbswData[TYPE_SYS_SW]);
		if( configInfo.sbswData[0].nNTCompatible > 0 && configInfo.sbswData[0].nWindowCtlArea > 0 ){
			PNLLDGetSystemMemoryInfo( pprgGlobal, TYPE_SYS_SE, &configInfo.sbswData[TYPE_SYS_SE]);
		}

		/// Ver6以降は、新カテゴリ版となる
		getSbSwConfigV6( configInfo.sbswData,&configInfo.comData );
		/// $SW0のBCD/バイナリ判別フラグ(0: BCD / 1: bin)
		configInfo.comData.bcdbinFlag=pprgGlobal->getbcdbinflag(0);
	}

	//2008.9.2 [植田] 不具合対応(APT08-034)
	//システムバージョンに関係なく
	//本来は、すべてIPPファイルから$SB/$SWのアドレス情報を取得すべきであるが、
	//全マルチベンダの検証を行う必要があるため、一時対応として$SBに割り付けたアドレスが
	//$B(0x00),$HB(0x0C)のときのみ対応を行う。
	if( configInfo.sbswData[TYPE_SYS_SB].nHostID == 0
		&& ( configInfo.sbswData[TYPE_SYS_SB].uDevType == 0x00 || configInfo.sbswData[TYPE_SYS_SB].uDevType == 0x0C ) ){
		PNLLDGetSystemMemoryAddress( pprgGlobal, TYPE_SYS_SB, &configInfo.sbswData[TYPE_SYS_SB] );
		configInfo.sbswData[TYPE_SYS_SB].uAddress /= 16;		//IPPファイルの$Bの値は、ビット単位のためチャネル換算する。
	}

	PNLLDGetSysAddress( pprgGlobal,configInfo.sbswData[TYPE_SYS_SB].chStr, TYPE_SYS_SB, 2 );
	PNLLDGetSysAddress( pprgGlobal,configInfo.sbswData[TYPE_SYS_SW].chStr, TYPE_SYS_SW, 2 );
	///todo2. 2006.09.16 ウインドウ制御エリア 割付アドレス取得
	if( configInfo.sbswData[TYPE_SYS_SB].nNTCompatible > 0 && configInfo.sbswData[TYPE_SYS_SB].nWindowCtlArea > 0 ){
		PNLLDGetSysAddress( pprgGlobal, configInfo.sbswData[TYPE_SYS_SE].chStr, TYPE_SYS_SE, 2 );
	}

	// タグがSBSW領域に設定されているかどうかをチェックします。
	if( (0 == configInfo.sbswData[TYPE_SYS_SB].nTagFlag) && (0 == configInfo.sbswData[TYPE_SYS_SW].nTagFlag) )
	{	// 設定されて無い場合のみ、SBSWCONFIGをここで送信します。
		///不必要な引数には0を入れて送信
		VLA_ExSendMsg(0, 0, SBSWCONFIG, SBSWCONFIG, 0, sizeof(configInfo), (CHAR *)&configInfo, Func, 2);
	}
	else
	{	// 設定されている場合は、TagCheckの終了後にコマンドを送信するため、ここでは何もしません。
	}
	return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////
/**
* 指定されたパラメータからADDRESS_NUM構造体を生成する関数です。\n
* 
* @param	void *pHandle \n
*			 	I: 部品ハンドル \n
* @param	short h \n
*  				I: ホストID \n
* @param	short nModel \n
*  				I: ホスト機種番号(host.hに定義) \n
* @param	long block \n
*  				I: ブロック(Siemens:11、新温調:14～17 三菱A:13 時に使用。それ以外は0) \n
* @param	short ch \n
*   			I: FINS種別番号\n
* @param	long addr \n
*   			I: アドレス\n
* @param	short r \n
*	 			I: ビット位置 \n
* @param	ADDRESS_NUM pAddrNum \n
*			 	O: 変換結果 \n
* @return	int 1:正常終了／-1:変換失敗 \n
*
* @see		PNLRetryConfirmOM(), PNLLDCreateSysAddress()※未使用 \n
*
* @note		2006.05.21	[NSV660]CB291対応 \n
*			2006.12.05	[NSV670]関数内で定義されていたエンコードテーブルをEncode.h(新規作成)にまとめた。 \n
*			※マルチベンダで使用していくのでこの関数が大きくなってしまう。AreaListからの取得にするなど対策が必要。\n
*
*			※※2007.10.04現在 通信エラー発生時にアドレスを表示する場合のみに使用
*
* @todo 1. 2006.06.20	[NSV660] 三菱計算機リンク対応 \n
* @todo 2. 2006.08.24	[NSV670] YASKAWA Memobus RTU対応 \n
* @todo 3. 2006.12.05	[NSV670] YASKAWA Memobus RTU対応(MPシリーズ対応) \n
* @todo 4. 2007.01.05	[NSV670] Trajexia対応\n
* @todo 5. 2007.06.20	[NSV700] XtraDrive対応\n
* @todo 6. 2007.08.03	[NSV700] 三菱Qシリーズ（MCプロトコル）対応\n
* @todo 7. 2007.09.19	[NSV800] RockWell DF1対応\n
* @todo 8. 2007.10.16	[NSV700G] Siemensのシステムメモリ設定がおかしい。\n
* @todo 9. 2008.01.10	[NSV800] Modbus RTU対応\n
* @todo 10. 2008.03.17	[NSV700] 横河FA-M3対応\n
*/
int PNLLDStructFromLDPara2( void *pHandle, short h, short nModel, long block, short ch, long addr, short r, ADDRESS_NUM *pAddrNum )
{
	if( !pAddrNum || !pHandle || !pAddrNum ) {
		return -1;
	}

	int		i			= 0;			// ループカウンタ
	int 	nNum		= 0;			// 機種ごとのデバイスの数
	long	lChannel	= 0;			// NS Ver3.0で65535まで拡張したため short->longに変更

	POMRON_DEVICE pOmDev = NULL;		// OMRONデバイス
	PDF1_DEVICE pDF1Dev = NULL;			// DF1用デバイス
	PENCODE_TABLE pEnco = NULL;			// エンコード用テーブル
	
	// todo 7. 指定アドレスのエリアリスト位置を取得
	PAREA_LIST_FILE_DATA pAreaList = NULL;
	// 2007.09.29 現状はDF1のみ処理を通す。
	if( ISDF1( nModel ) ){
		// FINS種別をキーにエリアリストを検索する。
		pAreaList = IPSSGetAreaListPosition( pHandle, KEY_TYPE_FINS_KIND, nModel, ch );
		if( !pAreaList ){
			return -1;
		}
		pAddrNum->nType = TYPE_LOCAL;
		pDF1Dev = ( PDF1_DEVICE )&pAddrNum->data.localdevDev;
		pDF1Dev->wHostID = h;
		pDF1Dev->nDev = pAreaList->wAreaTypeID;
		pDF1Dev->nElement = addr;
		pDF1Dev->nFileNumber = block;
		pDF1Dev->nBitPos = r;
		
		return 1;
	// todo 9. Modbus RTU対応 ※今後はすべてこの処理とする
	}else if( ISMODBUS( nModel ) ){
		// コイルの場合エリアリストには0x30で記載されているため、0x00の場合0x30とする
		if( addr < CIO_FINS_CHANGE_OFFSET && ( ch == 0x00 || ch == 0x80 ) ){
			ch = 0x30;
		}
		// FINS種別をキーにエリアリストを検索する。
		pAreaList = IPSSGetAreaListPosition( pHandle, KEY_TYPE_FINS_KIND, nModel, ch );
		if( !pAreaList ){
			return -1;
		}
		
		pAddrNum->nType = TYPE_LOCAL;
		pOmDev = ( POMRON_DEVICE )&pAddrNum->data.localdevDev;
		pOmDev->wHostID = h;
		pOmDev->nDev = pAreaList->wAreaTypeID;
		pOmDev->lAddress = addr;
		pOmDev->nBitPos = r;
		return 1;
	// todo 10. 2008.03.17 [NSV700]横河FA-M3対応
	}else if( ISFA_M3( nModel ) ){
		// FINS種別をキーにエリアリストを検索する。
		pAreaList = IPSSGetAreaListPosition( pHandle, KEY_TYPE_FINS_KIND, nModel, ch );
		if( !pAreaList ){
			return -1;
		}
		
		pAddrNum->nType = TYPE_LOCAL;
		pOmDev = ( POMRON_DEVICE )&pAddrNum->data.localdevDev;
		pOmDev->wHostID = h;
		pOmDev->nDev = pAreaList->wAreaTypeID;
		pOmDev->lAddress =  (block << 21) + addr;
		pOmDev->nBitPos = r;
		return 1;
	}
	
	
	// 2008.1.10 下記の処理は今後の対応では使用しない。
	/// ホストのターゲットNoによるエンコードテーブルの選択
	switch(nModel){
	case 0:		// PTMEM
		pEnco = PtmemEncodeTable;
		nNum = sizeof( PtmemEncodeTable )/sizeof( ENCODE_TABLE ); //9
		break;
		
	case PLC_TYPE_CV:		// CV
	case PLC_TYPE_CS1:		// CS1
	case PLC_TYPE_CJ2:		// CJ2
	case PLC_TYPE_NJ:		// NEX-NJ
	case PLC_TYPE_NJ_CLK:	// NEX-NJ_CLK
	case PLC_TYPE_E5ZN:	// E5ZN
	case PLC_TYPE_E5xN:	// E5xN
	case PLC_TYPE_E5xR:	// E5xR
	case PLC_TYPE_MIFX:	// MelsecFX
	case PLC_TYPE_RTU:	// todo 2. [NSV670]Memobus RTU
		pEnco = OmronEncodeTable;
		nNum = sizeof( OmronEncodeTable )/sizeof( ENCODE_TABLE ); //29
		break;
		
	case PLC_TYPE_MIA:		// MelsecA
	case PLC_TYPE_MIQ:		// MelsecQ
		pEnco = MelsecAEncodeTable;
		nNum = sizeof( MelsecAEncodeTable )/sizeof( ENCODE_TABLE ); //9
		break;
		
	case PLC_TYPE_SS7:	// Siemens
		pEnco = SiemensEncodeTable;
		nNum = sizeof( SiemensEncodeTable )/sizeof( ENCODE_TABLE ); //6
		break;
		
	case PLC_TYPE_EJ1:	// EJ1
	case PLC_TYPE_E5CN:	// E5xN
	case PLC_TYPE_E5ZN_New:	// E5ZN
	case PLC_TYPE_E5xR_New:	// E5xR
		pEnco = NewThermoEncodeTable;
		nNum = sizeof( NewThermoEncodeTable )/sizeof( ENCODE_TABLE ); //64
		break;
		
		// todo 1. 2006.06.19	
	case PLC_TYPE_MIC24:	// 三菱計算機リンク
		pEnco = MelsecAC24EncodeTable;
		nNum = sizeof( MelsecAC24EncodeTable )/sizeof( ENCODE_TABLE ); //19
		break;
		
		// todo 3. 2006.12.05
	case PLC_TYPE_RTU_MP:	// 安川MP9xx
		pEnco = YasukawaMPEncodeTable;
		nNum = sizeof( YasukawaMPEncodeTable )/sizeof( ENCODE_TABLE ); //8
		break;
		
		// todo 4. 2007.01.05(CX-DV2.03A CB1)
	case PLC_TYPE_TRAJEXIA:	// Trajexia
		pEnco = TrajexiaEncodeTable;
		nNum = sizeof( TrajexiaEncodeTable )/sizeof( ENCODE_TABLE ); //5
		break;
		
		// todo 5. 2007.06.20 
	case PLC_TYPE_XTRADRIVE:	// XtraDrive
		pEnco = XtraDriveEncodeTable;
		nNum = sizeof( XtraDriveEncodeTable )/sizeof( ENCODE_TABLE );
		break;
		
		// todo 6. 2007.08.10
	case PLC_TYPE_MIQ_MC:	// 三菱Qシリーズ（MCプロトコル）
		pEnco = MelsecQ_MCEncodeTable;
		nNum = sizeof( MelsecQ_MCEncodeTable )/sizeof( ENCODE_TABLE );
		break;
		
	default:
		return -1;
		break;
	}
	
	memset( pAddrNum, 0, sizeof( ADDRESS_NUM ) );
	pAddrNum->nType = TYPE_LOCAL;
	
	/// 引数のADDRESS_NUMのアドレスをpOmDevにセットし0クリアする
	pOmDev = ( POMRON_DEVICE )&pAddrNum->data.localdevDev;
	memset( pOmDev, 0, sizeof( OMRON_DEVICE ) );
	
	pOmDev->wHostID = h;
	
	BOOL bBit = FALSE;
	BOOL bWord = FALSE;
	BOOL bFind = FALSE;
	
	/// エンコードテーブル検索
	for( i = 0; i < nNum; i++ ){
		if( pEnco->bitKind != 0xFF ){
			if( pEnco->bitKind == ch ){
				bBit = TRUE;
				bFind = TRUE;
			}
		}
		if( pEnco->wordKind != 0xFF ){
			if( pEnco->wordKind == ch ){
				bWord = TRUE;
				bFind = TRUE;
			}
		}
		if( bFind ){
			if( ( ( long )( addr - pEnco->addAdr ) ) >= 0  && ( addr - pEnco->addAdr ) >= pEnco->topAdr ){
				break;
			}else{
				bBit = FALSE;
				bWord = FALSE;
				bFind = FALSE;
			}
		}
		pEnco++;
	}
	
	// 見つからなかった場合エラー
	if( i == nNum ){
		return -1;
	}
	
	// 機種別特殊処理
	switch( nModel ){
	case PLC_TYPE_SS7:	// Siemens
		// todo 8. Siemensは特殊フォーマットで格納 
#ifdef NB_V1
		{
#endif
		PSIEMENS_DEVICE psDevice = ( PSIEMENS_DEVICE )pOmDev;
		
		// DBデバイス
		if( pEnco->ioKind == 46 ){
			psDevice->nDev = pEnco->ioKind + block - 1;
		}else{
			psDevice->nDev = pEnco->ioKind;
		}
#ifdef NB_V1
		}
#endif
		break;
		
		// todo 1. 2006.06.19
		// todo 6. 2007.08.10
	case PLC_TYPE_MIC24:	// 三菱計算機リンク
	case PLC_TYPE_MIQ_MC:	// 三菱Qシリーズ（MCプロトコル）
		pOmDev->nDev = pEnco->ioKind + block;
		break;		
		
		// 温調
	case PLC_TYPE_EJ1:	// EJ1
	case PLC_TYPE_E5CN:	// E5xN
	case PLC_TYPE_E5ZN_New:	// E5ZN
	case PLC_TYPE_E5xR_New:	// E5xR
		pOmDev->nSpare1 = ((pEnco->ioKind << 7) | block) & 0x01;
		pOmDev->nCmNo = (((pEnco->ioKind << 7) | block) >> 1) & 0x0F;
		pOmDev->nDev = (((pEnco->ioKind << 7) | block) >> 5) & 0xFF;
		break;
		
		// OMRONタイプ
	case PLC_TYPE_RTU:			// 安川インバータ
	case PLC_TYPE_RTU_MP:		// 安川MP9xxシリーズ
	case PLC_TYPE_TRAJEXIA:		// Trajexia
	case PLC_TYPE_XTRADRIVE:	// XtraDrive
	default:
		pOmDev->nDev = pEnco->ioKind;
		break;
	}
	
	// アドレスをセット
	pOmDev->lAddress = addr;
	
	// 下駄を履いているデバイスは下駄を脱がす
	if( pEnco->addAdr != 0 ){
		pOmDev->lAddress -= pEnco->addAdr;	
	}
	
	// ビットデバイスの場合はリレーをセット
	if( bBit ){
		pOmDev->nBitPos = r;
		pOmDev->bBit = 1;		
	}

	return 1;
}

///////////////////////////////////////////////////////////////////////////////////////////
/**
 * GetTagToAddressOffset関数
 * 指定されたFINSコマンドからエンコード用構造体を生成する関数です。\n
 * @param	const char* cAddr \n
 *		 	I: 変換元FINSコマンド \n
 * @param	unsigned long listNo \n
 *		 	I: 配列番号
 * @param	int nDataType \n
 *		 	I: データ種別
 * @param	PADDRESS_ENC pAddrEnc \n
 *		 	O: 変換結果
 * @return	bool	true:正常終了
 * @see		GetTagToAddress() \n
 * @note	[NSV801] 松下PDP要望：ラダーモニタタグ対応用により追加
 */
#include	"ccipcommon.h"
static bool GetTagToAddressOffset( const char* cAddr, unsigned long listNo, int nDataType, PADDRESS_ENC pAddrEnc )
{
	/// dd aaaa bb 4Byte
	BYTE _cmd[4]="";
	memcpy( _cmd, cAddr, sizeof(_cmd) );
	unsigned long dwAddr = (((unsigned long)_cmd[1]) << 12 ) + (((unsigned long)_cmd[2]) << 4 ) + (unsigned long)_cmd[3];

	if( listNo == 0 ){
		//オフセット計算をしない。
		pAddrEnc->ioKind	= _cmd[0];						// ｱﾄﾞﾚｽ種別をｾｯﾄ
		pAddrEnc->ulAddress	= ((dwAddr >> 4) & 0x0000FFFF) ;// アドレス
		pAddrEnc->nBit		= (dwAddr & 0x000000F) ;		// ﾋﾞｯﾄ位置(0～15)
		return true;
	}
	
	if( nDataType == CIP_DATATYPECODE_BOOL ){//BOOL型
		dwAddr += listNo;
	}else{	//Channel型
		dwAddr += (listNo*16);
	}
	pAddrEnc->ioKind	= _cmd[0];						// ｱﾄﾞﾚｽ種別をｾｯﾄ
	pAddrEnc->ulAddress	= ((dwAddr >> 4) & 0x0000FFFF) ;// アドレス
	pAddrEnc->nBit		= (dwAddr & 0x000000F) ;		// ﾋﾞｯﾄ位置(0～15)
	
	return true;
}
	
///////////////////////////////////////////////////////////////////////////////////////////
/**
 * GetTagToAddress関数
 * 指定されたタグ情報が格納されたADDRESS_NUM構造体からエンコード用構造体を生成する関数です。\n
 * @param	ADDRESS_NUM pAddrNum \n
 *		 	I: 変換元アドレス \n
 * @param	PADDRESS_ENC pAddrEnc \n
 *		 	O: 変換結果 \n
 * @return	int	-1:変換失敗 \n
 *				0:正常終了 \n
 * @see		PNLLDEncodeFromLDStruct() \n
 * @note	[NSV801] 松下PDP要望：ラダーモニタタグ対応用により追加
 */
static int GetTagToAddress( PADDRESS_NUM paddressV, PADDRESS_ENC pAddrEnc)
{
	const char	*pTag;

	PTAG_DEVICE pTagDev = ( PTAG_DEVICE )&(paddressV->data.localdevDev);
	
	//配列要素の計算
	DWORD dwListNo = GetTagDeviceToListNo( (WORD)pTagDev->lListNo1, (WORD)pTagDev->lListNo2 );

	//すでにエラーになっているかを確認する。
	if( IsDataTypeCheckError( (WORD)pTagDev->lListNo1 ) ){
		return -1;
	}
	
	int		nTagDataType = 0;
	int		nType = 0;
	DWORD	dwTagArrayNum = 0;
	
//	printf("GetTagToAddress::GetTagToAddress:VM[%08x][%08x]\n", pTagDev->dwKey, dwListNo );
	pTag =g_TagListUse.FindTag( pTagDev->wHostID, pTagDev->dwKey, nTagDataType, dwTagArrayNum, nType );

	if( pTag != NULL && nType == TYPE_ADDRESS ){
		HOST_RUN		stHostData	= {0};
		/// ＰＬＣ用のホスト情報取得
		if(!PNLLDGetHostRunData(pTagDev->wHostID, &stHostData)){
			return -1;
		}
		pAddrEnc->wHostID	= stHostData.wHostID;		// ﾎｽﾄID(0:PT内部)
		pAddrEnc->wNetwork	= stHostData.wNetwork;		// ネットワークID
		pAddrEnc->wNode		= stHostData.wNode;			// ノード
		pAddrEnc->wTarget	= stHostData.wTarget;		// ホスト種別
		pAddrEnc->wEndian	= stHostData.wEndian;		// エンディアン種別(0:ビッグエンディアン 1:リトルエンディアン)
		
		GetTagToAddressOffset( pTag, dwListNo, nTagDataType, pAddrEnc );
//		printf("GetTagToAddress::GetTagToAddress:VM[0x%02X]%02X.%02X\n",pAddrEnc->ioKind,pAddrEnc->ulAddress,pAddrEnc->nBit );
		return 0;
	
	}else{
		//タグ解決したアドレスが存在しない。
///		printf("GetTagToAddress::GetTagToAddress: NotVM ERROR!!!!\n" );
		return -1;
	}
}

///////////////////////////////////////////////////////////////////////////////////////////
/**
 * PNLLDEncodeFromLDStruct関数
 * 指定されたADDRESS_NUM構造体からエンコード用構造体を生成する関数です。\n
 * 
 * @param	PPANEL_RUN_GLOBAL	*pprgGlobal \n
 *			I : 共通管理情報 \n
 * @param	ADDRESS_NUM pAddrNum \n
 *		 	I: 変換元アドレス \n
 * @param	PADDRESS_ENC pAddrEnc \n
 *		 	O: 変換結果 \n
 * @return	int	-1:変換失敗 \n
 *				0:正常終了 \n
 *				1:対象が内部メモリ \n
 *				2:対象外デバイス \n
 *
 * @see		PNLSetLaddrMonitorOption() \n
 *
 * @note	[NSV800] 松下PDP要望：オムロンPLC(CS/CJ,C/CVのみ)のみ対応
 * @todo 1. 2006.07.03 [NSV801] 松下PDP要望：ラダーモニタタグ対応用に処理追加
 */
int PNLLDEncodeFromLDStruct(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddrNum, PADDRESS_ENC pAddrEnc )
{
	POMRON_DEVICE 	pOmDev 		= NULL;
	HOST_RUN		stHostData	= {0};
	PENCODE_TABLE 	pEnco 		= NULL;
	int 			nNum 		= 0;
	int				i 			= 0;

	if( !pAddrNum || !pprgGlobal || !pAddrEnc ) {
		return -1;
	}

	memset( pAddrEnc, 0, sizeof(ADDRESS_ENC));

	pOmDev = (POMRON_DEVICE)&pAddrNum->data.localdevDev;
	if (pOmDev->wHostID == 0) {
		/// PTメモリは対象外とする
		return 1;
	}
	else {
		/// todo 1. 2008/07/03 [NSV801] タグ対応処理組み込み
		if ( IsTagDevice( pAddrNum->nType ) ){
			/// タグ変数アドレスを検索用アドレス(FINSアドレス)に変換して返す
			return GetTagToAddress( pAddrNum,pAddrEnc);
		}

		/// ＰＬＣ用のホスト情報取得
		if(!PNLLDGetHostRunData(pOmDev->wHostID, &stHostData)){
			return -1;
		}
		
		/// ホストのターゲットNoによるエンコードテーブルの選択
		switch( stHostData.wTarget ){
		case PLC_TYPE_SERIAL:	// シリアル接続
		case PLC_TYPE_CV:		// CV
		case PLC_TYPE_CS1:		// CS1
		case PLC_TYPE_CJ2:		// CJ2
			pEnco = OmronEncodeTableForLddrMon;
			nNum = sizeof(OmronEncodeTableForLddrMon) / sizeof(ENCODE_TABLE);
			break;
		//SYSMAC-PLC以外は対象外とする
		default:
			return 2;
			break;
		}
	}

	/// エンコードテーブル検索
	pEnco += (nNum - 1);		/// 最後から検索する
	for(i = 0; i < nNum; i++){
		/// 該当するﾃﾞﾊﾞｲｽ種別を検索
		if( pEnco->ioKind == pOmDev->nDev ){
			/// 特殊なﾃﾞﾊﾞｲｽ(ｱﾄﾞﾚｽにより種別が変わるものCIO等)
			if( pOmDev->lAddress >= pEnco->topAdr) {
				break;
			}
		}
		pEnco--;
	}
	if(i == nNum){
		return -1;
	}

	/// 検索して見つかったFINSチャネル種別など構造体にセットする
	pAddrEnc->wHostID	= stHostData.wHostID;		// ﾎｽﾄID(0:PT内部)
	pAddrEnc->wNetwork	= stHostData.wNetwork;		// ネットワークID
	pAddrEnc->wNode		= stHostData.wNode;			// ノード
	pAddrEnc->wTarget	= stHostData.wTarget;		// ホスト種別
	pAddrEnc->wEndian	= stHostData.wEndian;		// エンディアン種別(0:ビッグエンディアン 1:リトルエンディアン)
	if( pOmDev->bBit ) {							// FINSチャネル種別
		pAddrEnc->ioKind	= pEnco->bitKind;		// ﾋﾞｯﾄ種別をｾｯﾄ
		pAddrEnc->nBit		= pOmDev->nBitPos ;		// ﾋﾞｯﾄ位置(0～15)
	} else {
		pAddrEnc->ioKind	= pEnco->wordKind;		// ﾜｰﾄﾞ種別をｾｯﾄ
		pAddrEnc->nBit		= 0 ;					// ﾋﾞｯﾄ位置(0固定)
	}
	pAddrEnc->ulAddress	= pOmDev->lAddress ;		// アドレス
	// 下駄を履いているデバイスは下駄をはかす
	if(pEnco->addAdr != 0){
		pAddrEnc->ulAddress += pEnco->addAdr;
	}

	return 0;
}

