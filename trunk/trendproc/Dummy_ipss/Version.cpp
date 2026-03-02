// ============================================================================
// @(h) Version.cpp		NS_Ver5.0	( 2003.05.27 T.Shimizu )

// ============================================================================
// @(s) NS-Dのデータバージョン情報を取得する
//  

// ============================================================================
/**
 * @file Versoin.cpp
 * NS-Dのデータバージョンを取得する\n
 *
*/

// ============================================================================
#include <ctype.h>
#include "IPSSCommonInclude.h"

#include "apt2api.h"		/* コントラスト調整用     2001.03.07 */
#include "LancRst.h"		// getLANcinfo()

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetNsdVersionの説明\n
 * OMRON_OEM情報のNS-Designerデータバージョンを取得する
 *
 * @param	void	*pGlobal	I:ラン共通外部変数のポインタ
 *
 * @return WORD : バージョン番号\n
 *
 * @see \n
 */
WORD PNLGetNsdVersion(
	void	*pGlobal)			// 部品ハンドル
{
	WORD				wNSDVer=0;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	/* パラメータチェック */
	if( pGlobal == NULL ){
		return( 0 );
	}
	/* NS-Designerのデータバージョン取得 */
	pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
#ifdef _LINUX
	if( pprgGlobal->getprojectdata() ){
		memcpy( &wNSDVer, &pprgGlobal->getprojectdata()->cOemPara[2806], sizeof(WORD) );
		IPSSChgEndian16( (short *)&wNSDVer );
	}
#else
	if( pprgGlobal->pprjfileData ){
		memcpy( &wNSDVer, &pprgGlobal->pprjfileData->cOemPara[2806], sizeof(WORD) );
	}
#endif
	return( wNSDVer );
}

/**
 * digi_to_xの説明\n
 * 本関数は、１６進数値文字列を数値に変換する関数である。
 * @param char *buf	I:数値文字列(１６進数値文字列)
 * @param WORD *no	O:変換した数値
 * @exception なし
 * @see IPSSGetVersionInfo
 * @todo 1. 2006.06.02 [NSV660] CB/325:ﾃﾞｰﾀﾄﾚｰｽがV620以下のﾌﾟﾛｼﾞｪｸﾄでﾛｯｸする件対策
*/
static void digi_to_x(char *buf,			/* 変換元文字列ﾊﾞｯﾌｧ 	*/
					  WORD *no)				/* 変換数値				*/
{
	unsigned char moji;
	long tmpnum;
	tmpnum = 0L;
	*no = 0;
	while (1) {
		if (isdigit(*buf)) {
			tmpnum = tmpnum * 16L + (long)((*buf) - '0');
		} else if (isxdigit(*buf)) {
			moji = (unsigned char)toupper((int)(*buf));
			tmpnum = tmpnum * 16L + (long)((moji - 'A') + 10);
		} else {
			if (*buf == '.') {
				;
			} else {
				break;
			}
		}
		buf++;
	}
	*no = (WORD)tmpnum;
}

/**
 * IPSSGetVersionInfoの説明\n
 * 本関数は、プロジェクトデータバージョンを取得する関数である。
 * @param void *pHandle \n
 *						I:部品ハンドル
 * @exception なし
 * @return WORD : バージョン番号\n
 * @see なし
 * @todo 1. 2006.06.02 [NSV660] CB/325:ﾃﾞｰﾀﾄﾚｰｽがV620以下のﾌﾟﾛｼﾞｪｸﾄでﾛｯｸする件対策
*/
WORD IPSSGetVersionInfo(
	void	*pHandle)			// 部品ハンドル
{
	/* パラメータチェック */
	if( pHandle == NULL ){
		return 0 ;
	}
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	char	cVerNo[16];		/* バージョン       */
	char	*pVerNo;		/* バージョン文字列 */
	WORD 	wVerNo;
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
#else
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
#endif
	/// ｼｽﾃﾑﾒﾆｭｰ拡張画面は、部品に拡張機能が設定されているため最新ｼｽﾃﾑﾊﾞｰｼﾞｮﾝを返す。
	if(	pprgGlobal && pprgGlobal->getchildrunwindow(0) && (IPSSIsSystemMenu(pHandle, -1) != 0) ) {
		pVerNo  = getVersion(cVerNo);
		if ( pVerNo != NULL ){
//====================================================
//[NSV3 Porting] not required for NSV3 - 10.00 version
//====================================================
#ifndef _LINUX
			pVerNo[3]='0'; pVerNo[4]=('\0');
#endif
			digi_to_x(pVerNo, &wVerNo);	// 文字列→16進数変換
			return wVerNo;
		} else {
			return 0x660;				// 通常ありえないが一応今の最新ﾊﾞｰｼﾞｮﾝ入れておく。
		}
	} else {
		return PNLGetNsdVersion( (void *)pprgGlobal ) ;
	}
}

/**
 * IPSSGetProjectVersionの説明\n
 * 本関数は、システムメニュー専用のプロジェクトデータバージョンを取得する関数である。
 * @param void *pHandle \n
 *						I:部品ハンドル
 * @exception なし
 * @return WORD : バージョン番号\n
 * @see なし
 * @todo 1. 2006.06.26 [NSV660] CB/325,425:ﾃﾞｰﾀﾄﾚｰｽがV620以下のﾌﾟﾛｼﾞｪｸﾄでﾛｯｸする件対策
*/
WORD IPSSGetProjectVersion(
	void	*pHandle)			// 部品ハンドル
{
	/* パラメータチェック */
	if( pHandle == NULL ){
		return 0 ;
	}
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
#else
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
#endif
	return PNLGetNsdVersion( (void *)pprgGlobal ) ;
}

WORD IPSSGetProjectVersion()
{
#ifdef _LINUX
	extern PPANEL_RUN_GLOBAL pprgGlobalData;
	return PNLGetNsdVersion( (void *)pprgGlobalData ) ;
#endif
}


//////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetNsTypeの説明\n
 * OMRON_OEM情報のNSシリーズの種別を取得する
 *
 * @param	void	*pGlobal	I:ラン共通外部変数のポインタ
 *
 * @return WORD : 種別番号\n
 *
 * @see \n
 */
short PNLGetNsType(
	void	*pGlobal)			// RUN共通構造体
{
	short				nNsType=0;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	/* パラメータチェック */
	if( pGlobal == NULL ){
		return( 0 );
	}
	/* NS-Designerで設定したNSの機種番号を取得 */
	pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
#ifdef _LINUX
	if( pprgGlobal->getprojectdata() ){
		memcpy( &nNsType, &pprgGlobal->getprojectdata()->cOemPara[2810], sizeof(WORD) );
		IPSSChgEndian16( (short *)&nNsType );
	}
#else
	if( pprgGlobal->pprjfileData ){
		memcpy( &nNsType, &pprgGlobal->pprjfileData->cOemPara[2810], sizeof(WORD) );
	}
#endif
	return( nNsType );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetSysLangNumの説明\n
 * ハードにより使用できる最大言語数を返す
 *
 * @param	NONE
 *
 * @return short : V1ハード=2／V1ハード=8
 *
 * @see \n
 * @note 2006.07.14 [NSV670] 多言語化により新規追加
 */
short PNLGetSysLangNum(void)
{
	char	cHWver;			/* ﾊｰﾄﾞｳｪｱﾊﾞｰｼﾞｮﾝ	*/
	cHWver = getHWver();
	if( cHWver != ( char )NULL ){
		if( cHWver == '1' ) {			/* V1ハード */
			return SYS_LANG_NUM_V1;		/* 2個 */
		} else {						/* V2ハード */
			return SYS_LANG_NUM_V2;		/* 8個 */
		}
	}
	return SYS_LANG_NUM_V1;
}


//////////////////////////////////////////////////////////////////////////////
/*
 *	CIP接続が使用可能なNS本体機種かどうかを返す
 *
 *	① CIPのうち、EtherNet/IPのみの対応であるため、EthernetポートがないNS本体はfalse
 *		これによりEthernetポートを持つNSだけに絞られる
 *			NS*-**00-V1/V2	→ false
 *			NSJ5-**00-***	→ false
 *			NSH5-**00-V1/V2	→ false
 *	② NS5-32MiBメモリ標準版はfalse
 *	③ NS5-64MiBメモリ拡張版はtrue
 *		ここまででNS5は判定完了
 *	③ 
 *
 *
 * @param	NONE
 *
 * @return bool : true: CIP接続使用可能H/W, false: CIP接続未対応H/W
 *
 * @see \n
 * @note 2008.04.07 [NSV800] CIP対応、NS5 64MiB拡張版対応により追加
 */
bool isNSHWtypeCipAvailable(){
	// EtherNet/IPは、Ethernetポートがないと使えない
	u_int8	bLANType = getLANcinfo();
	TRACE4(("isNSHWtypeCipAvailable:LAN=%X\n", bLANType));
	if(bLANType!=1){
		return	false;
	}

	int	NS_HWtype = getNStypeID();
	TRACE4(("isNSHWtypeCipAvailable:NSHW=%X\n", NS_HWtype));

	// NS5/NSJ5には、メモリ32MiB標準版とメモリ64MiB拡張版が存在するので場合分け
	// NS5/NSJ5 メモリ32MiBは使用不可
	// getRamAreaInfo()の戻り値は0/1ではなく'0'/'1'
	if ( (eNStype_NS5 == NS_HWtype) && ('0' == getRamAreaInfo()) ){
		return	false;
	}

	// NSJ(NSJ5-32MiBメモリ標準版は除く) はCIP使用可能
	if ( getNSJ() == 1 ){
		return	true;
	}

	// [NSV8] SYSPROバージョンではなくHWバージョンを参照すべきなので、getVersion()→getHWver()に修正
	// NS8/10/12-V2以降 (NS15は未実装) はCIP使用可能
	char	cHWver  = getHWver();
	TRACE4(("isNSHWtypeCipAvailable:-V*=%X\n", cHWver));
	if ( cHWver >= '2' ){
		return	true;
	}

	// それ以外のH/WはCIP使用不可
	return	false;
}
