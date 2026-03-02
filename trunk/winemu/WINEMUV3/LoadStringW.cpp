//#define DEBUGMASK	0x1
// @(h) LoadStringW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// LoadString 
//	The function loads a string resource from the executable file associated 
//	with a specified module, copies the string into a buffer, and appends a 
//	terminating null character. 
//===========================================================================
/* KIMURA 2000/09/22 2000-mm-22となる */

#include "runv3commoninclude.h"
#include "RCDLLH.h"
#include<stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>
#include <cerrno>
#include <cstdlib>

using namespace std;
#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;
#define	SWAPLONG(a)		(((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24))
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
///NS本体用リソースデータヘッダ
typedef struct tagRC_INDEX{
	ULONG	ulID;
	ULONG	ulIndex;
}RC_INDEX;
typedef RC_INDEX*	PRC_INDEX;


// ==========================================================================
/**
* LoadStrincpyとは違う。)\n
* source の最初の \n
* ※coun
* Vest の長さ以下の場合は、コピーした文字列の最後に自動的に NULL 文字 (\n
* 
* @param	HINSTANCE	hInstance		I:コピー先文字列 \n
* @param	con
* @param	LPWSTR		lpBuffer		O:コピー元文字列 \n
* @param	int			nBufferMax		I:コピー元文字列 \n
*
* @return	int		コピー先の文字列 (dest) を返します。 \n
*
*/
// ==========================================================================

static WCHAR *wcscpyEx( WCHAR *dest, const WCHAR *source, size_t count )
{
	const WCHAR *	pSrc;
	      WCHAR *	pDst;

	ASSERT(dest != NULL);
	ASSERT(source != NULL);

	for( pDst = dest, pSrc = source; *pSrc != '\0' && count ; pDst++, pSrc++ ) {
		*pDst = *pSrc;
		count--;
	}
	*pDst = '\0';

	return( dest );

}


// ==========================================================================
/**
* LoadStringWの説明 \n
* IDに対応する文字列を取得する \n
* システム言語（日／英）にあわせた文字列を取得する\n
* Ver5:画面サイズにあわせた文字列を取得できるようにする\n
*
* @param	HINSTANCE	hInstance		I:インスタンスハンドル \n
* @param	UINT		uID				I:取得文字列のID \n
* @param	LPWSTR		lpBuffer		O:文字列を格納するバッファのポインタ \n
* @param	int			nBufferMax		I:バッファのサイズ \n
*
* @return	int		取得した文字数\n
*
*/
// ==========================================================================
int	LoadStringW(HINSTANCE hInstance, UINT uID, LPWSTR lpBuffer, int nBufferMax)
{

	int			i					= 0;
	long*		pAllResourceNum		= 0;		///< リソースの全個数
	int			nRet				= 0;
	BYTE*		pFileIndexTop		= NULL;		///< データモジュールのインデックス
	BYTE*		pFileTop			= NULL;		///< データモジュールの先頭ポインタ
	PRC_INDEX	prcIndex			= NULL;		///< 本体用リソースデータヘッダ
#ifdef NB_V1
	long temp_pAllResourceNum;
	ULONG temp_ulID;
	ULONG temp_ulIndex;
#endif

	//引数NULLチェック
	if( hInstance == NULL && wincmn ) {	// NULLの場合は、現在のﾘｿｰｽﾊﾝﾄﾞﾙをｾｯﾄする(既存処理対応)
		hInstance = (HINSTANCE)wincmn->getresourceinstance( );
		TRACE0(("LoadStringW ulID = %d hInstance=%p set!!!!\n", uID,hInstance));
	}
	if( hInstance == NULL || lpBuffer == NULL ){
		TRACE0(("LoadStringW ulID = %d hInstance=%p, lpBuffer=%p error!!!!\n", uID,hInstance,lpBuffer));
		return nRet;
	}

	/// TESTとNSでｿｰｽ共有しているﾘｿｰｽIDをNS特有のところを使用する
	switch(uID){
	case IDS_APPNAME:				// ID=1(共通)
		uID=IDS_APPNAME_NS;			// ID=5001にする
		break;
	case IDS_TITLE:					// ID=2(未使用)
	case IDS_CHILDNAME:				// ID=7(共通)
		uID=IDS_CHILDNAME_NS;		// ID=5002にする
		break;
	case POP_MENU_NO: 				/* ID=6 */
		uID = POPMENU_ID_NO;		/* ID=5006にする */
		break;
	/// 以下、起動時日本語で登録が必要なため特殊処理を行う。
	case IDS_FUNC_NAME1:	swprintf(lpBuffer,(LPCSTR)"システムメニュー用ユーザー関数"); 	goto END_PROC; break;
	case IDS_FUNC_NAME2: 	swprintf(lpBuffer,(LPCSTR)"プロコン画面用ユーザー関数");  		goto END_PROC; break;
	case IDS_FUNC_NAME3: 	swprintf(lpBuffer,(LPCSTR)"デバイスモニタ画面用ユーザー関数");  goto END_PROC; break;
	default :
		break;
	}

	//データモジュール先頭ポインタ取得
	pFileTop = ( BYTE* )( wincmn->get_hInstance_DataPoint( hInstance ) );
	if( pFileTop == NULL ){
		TRACE0(("LoadStringW ulID = %d pFileTop=%p error!!!!\n", uID,pFileTop));
		return nRet;
	}
	pFileIndexTop = pFileTop;

	pAllResourceNum = ( long* )pFileIndexTop;
//=======================================================================================
// [NSV3 Porting] Swapping required for correct value as we are reading from RC_%d.dat file
//=======================================================================================
#ifdef NB_V1
temp_pAllResourceNum=SWAPLONG(*pAllResourceNum);
#else
long temp_pAllResourceNum=SWAPLONG(*pAllResourceNum);
#endif

	//ポインタをリソース登録数の大きさ（ long ）分進める
	prcIndex = 	( PRC_INDEX )( pFileIndexTop + sizeof( long ) );
	*lpBuffer = NULL;
	for( i = 0; i < temp_pAllResourceNum; i++ ){

//=======================================================================================
// [NSV3 Porting] Swapping required for correct value as we are reading from RC_%d.dat file
//=======================================================================================
#ifdef NB_V1
		temp_ulID = SWAPLONG(prcIndex->ulID);		
#else
		ULONG temp_ulID = SWAPLONG(prcIndex->ulID);		
#endif
		if( temp_ulID == uID) {
		
//=======================================================================================
// [NSV3 Porting] Swapping required for correct value as we are reading from RC_%d.dat file
//=======================================================================================
#ifdef NB_V1
			temp_ulIndex = SWAPLONG(prcIndex->ulIndex);
#else
			ULONG temp_ulIndex = SWAPLONG(prcIndex->ulIndex);
#endif
			pFileIndexTop = pFileTop + ( temp_ulIndex );
			wcscpyEx(lpBuffer, ( WCHAR* )( pFileIndexTop ), nBufferMax );
			
//=======================================================================================
// [NSV3 Porting] Swapping required for correct value as we are reading from RC_%d.dat file
//=======================================================================================
			for(int i=0;i<wcslen(lpBuffer);i++)
				lpBuffer[i]=SWAPWORD(lpBuffer[i]);
			goto END_PROC;
			break;
		}
		else{
			prcIndex++;
		}
	}

#ifndef _DEBUG
	/// 見つからない！！！
	if(nRet==0) {
		swprintf(lpBuffer, (LPCSTR)"%s (MessageID=%ld)", (LPCSTR)"MessageID Nothing", uID );
	}

#endif

END_PROC:
	nRet = lstrlenW( lpBuffer );

#ifndef _DEBUG
if( nRet>0) {
	char		cTemp[256] = {0};
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)lpBuffer, -1, cTemp, 256, NULL, NULL);
	if(prcIndex)
		TRACE0(("LoadStringW ulID = %d prcIndex->ulIndex = %d, nRet:[%d], lpBuffer:[%s], nBufferMax:[%d]\n", uID, prcIndex->ulIndex,nRet,cTemp,nBufferMax));
	else
		TRACE0(("LoadStringW ulID = %d nRet:[%d], lpBuffer:[%s], nBufferMax:[%d]\n",uID,nRet,cTemp,nBufferMax));
}
#endif
	return( nRet );
}
