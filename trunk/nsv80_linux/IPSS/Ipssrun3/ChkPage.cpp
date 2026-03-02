// ============================================================================
// @(h) ChkPage.cpp		NS_Ver7.0	2005.03.17 新規作成

// ============================================================================
// @(s) 画面番号により画面種別情報を取得する関数郡を集めたもの
//  


// ============================================================================
//	インクルードファイル定義
// ============================================================================

#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"

/*
#include "nsbs.h"
#include <events.h>
#include <dexec.h>
#define	_OPT_PROTOS
#include <types.h>
#include <windows.h>
#include <tchar.h>

#include <stdlib.h>
#include <string.h>
#include <modes.h>

#include <run.h>
*/

#include "apt2api.h"	/* 解像度取得用 */

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;

///////////////////////////////////////////////////////////////////////////////
/**
 * IPSSIsSystemMenu()
 * システムメニュー画面チェック処理を行う関数です
 * @param void* pHandle \n
 *         I: 部品ハンドル
 * @param int nPage \n
 *         I: 画面番号(-1:ｶﾚﾝﾄ画面番号/0以上:指定画面で検査)
 *
 * @return short  0(ﾕｰｻﾞ画面 or ｼｰﾄ or ｼｽﾃﾑのﾎﾟｯﾌﾟｱｯﾌﾟ画面)\n
 *								  :0～3999,4046～4085,4086～4095,4096～4399\n
 * @return short  1(ｼｽﾃﾑ画面)     :4000～4045\n
 * @return short  2(新ｼｽﾃﾑ画面)   :4400～4699\n
 * @return short -1               :異常
 * @see 
 * @note 
 * @todo 1. 2005.03.15 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
 *
 */
short IPSSIsSystemMenu( void* pHandle, int nPage )
{
	ASSERT(pHandle != NULL);

	if( !pHandle ) {
		return -1;
	}
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return( PNLIsSystemMenu( pprgGlobal, nPage ) );
}

///////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsSystemMenu()
 * システムメニュー画面チェック処理を行う関数です
 * (IPSSIsSystemMenuの実体関数、pHandleが無い関数からpprgGlobalを引数に呼び出す)
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: プロジェクトデータのポインタ
 * @param int nPage \n
 *         I: 画面番号(-1:ｶﾚﾝﾄ画面番号/0以上:指定画面で検査)
 *
 * @return short  0(ﾕｰｻﾞ画面 or ｼｰﾄ or ｼｽﾃﾑのﾎﾟｯﾌﾟｱｯﾌﾟ画面)\n
 *								  :0～3999,4046～4085,4086～4095,4096～4399\n
 * @return short  1(ｼｽﾃﾑ画面)     :4000～4045\n
 * @return short  2(新ｼｽﾃﾑ画面)   :4400～4699\n
 * @return short -1               :異常
 * @see 
 * @note 
 * @todo 1. 2005.03.22 NSV650(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
 * @todo 2. 2006.01.17 [NSV660]:拡張ｼｰﾄ対応(ｼｰﾄは、4096～4127まで使用する)
 *
 */
short PNLIsSystemMenu( PPANEL_RUN_GLOBAL pprgGlobal, int nPage )
{
	if( !pprgGlobal ) {
		return -1;
	}
	/// todo 1. [NSV7]拡張ｼｽﾃﾑﾒﾆｭｰ画面追加したため範囲変更
	if( nPage < 0 ) {
		if( pprgGlobal->getchildrunwindow(0) ){
			nPage = pprgGlobal->getchildrunwindow(0)->getcrntpage();
		}else{
			return -1;
		}
	}else{
		/* No operate. */
	}

	if( (nPage>= PAGE_SYSMENU_MIN) && (nPage <= PAGE_SYSMENU_MAX) ){
		/// ﾃﾝｷｰ等のﾎﾟｯﾌﾟｱｯﾌﾟ画面は、ｼｽﾃﾑﾒﾆｭｰ画面としない
		if( pprgGlobal->getprojectdata() && 
			PNLIsPopupPage(pprgGlobal->getprojectdata(),nPage)==0 ) {
			/// 既存ｼｽﾃﾑ画面
			return 1;
		} else {
			return 0;
		}
	} else if( (nPage >= PAGE_EXTSYSMENU_MIN) && (nPage <= PAGE_EXTSYSMENU_MAX) ) {
		/// 拡張ｼｽﾃﾑﾒﾆｭｰ画面
		return 2;
	} else if( (nPage >= 0) && (nPage <= PAGE_USER_MAX) ) {
		/// ﾕｰｻﾞ画面(0～3999)
		return 0;
	} else if( (nPage >= PAGE_SHEET_MIN) && (nPage <= PAGE_SHEET_MAX) ) {
		/// Ver6.6以下のｼｰﾄ画面(4086～4095)
		return 0;
	} else if( (nPage >= PAGE_EXTSHEET_MIN) && (nPage <= PAGE_EXTSHEET_MAX) ) {
		/// todo 2. [NSV660]拡張ｼｽﾃﾑﾒﾆｭｰ(4096～4127)
		return 0;
	} else {
		return -1;
	}
}

///////////////////////////////////////////////////////////////////////////////
/**
 * IPSSIsPopupPage()
 * ポップアップ画面かどうかを返す関数です
 * @param void* pHandle \n
 *         I: 部品ハンドル
 * @param int nPage \n
 *         I: 画面番号
 *
 * @return short  0 : ﾍﾞｰｽ画面
 * @return short  1 : ﾕｰｻﾞのﾎﾟｯﾌﾟｱｯﾌﾟ画面
 * @return short  2 : ｼｽﾃﾑのﾎﾟｯﾌﾟｱｯﾌﾟ画面
 * @return short -1 : 異常
 * @see 
 * @note 2005.03.15 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
 *
 */
short IPSSIsPopupPage( void* pHandle, int nPage )
{
	PPANEL_RUN_GLOBAL pprgGlobal;

	if( !pHandle ) {
		return -1;
	}
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if( !pHandle ) {
		return -1;
	}
	return( PNLIsPopupPage( pprgGlobal->getprojectdata(), nPage ) );
}

///////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsPopupPage()
 * ポップアップ画面かどうかのチェック処理を行う関数です
 * (IPSSIsPopupPageの実体関数、pHandleが無い関数からﾌﾟﾛｼﾞｪｸﾄﾃﾞｰﾀを引数に呼び出す)
 * @param PROJECT_FILE *pProj \n
 *         I: プロジェクトデータのポインタ
 * @param int nPage \n
 *         I: 画面番号(-1:ｶﾚﾝﾄ画面番号/0以上:指定画面で検査)
 *
 * @return short  0 : ﾍﾞｰｽ画面
 * @return short  1 : ﾕｰｻﾞのﾎﾟｯﾌﾟｱｯﾌﾟ画面
 * @return short  2 : ｼｽﾃﾑのﾎﾟｯﾌﾟｱｯﾌﾟ画面
 * @return short -1 : 異常
 * @see 
 * @note 
 * @todo 1. 2005.03.22 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
 *
 */
short PNLIsPopupPage( PROJECT_FILE *pProj, int nPage )
{
	if( !pProj ) {
		return -1;
	}

	if( (nPage>= PAGE_SYSMENU_MIN) && (nPage <= PAGE_SYSMENU_MAX) ){
		if( (pProj->ulPopupAttr[nPage/32] & (1 << (nPage%32))) ) {
			/// ﾃﾝｷｰ等のﾎﾟｯﾌﾟｱｯﾌﾟ画面
			return 2;
		} else {
			return 0;
		}
	} else if( (nPage >= PAGE_EXTSYSMENU_MIN) && (nPage <= PAGE_EXTSYSMENU_MAX) ) {
		/// 拡張ｼｽﾃﾑﾒﾆｭｰ画面は、ﾍﾞｰｽのみ
		return 0;
	} else if( (nPage >= 0) && (nPage <= PAGE_USER_MAX) ) {
		if( (pProj->ulPopupAttr[nPage/32] & (1 << (nPage%32))) ) {
			/// ﾕｰｻﾞﾎﾟｯﾌﾟｱｯﾌﾟ画面
			return 1;
		} else {
			return 0;
		}
	} else {
		return -1;
	}
}

///////////////////////////////////////////////////////////////////////////////
/**
  PNLChkChgSysPage(Ver6.25)
  システム画面への切り換えが可能かどうかのチェックを行う
  @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
  @param short nPage		I: 画面番号
  @param short nCallType	I: 呼び出しタイプ \n
 							 (0=ｼｽﾃﾑﾒﾆｭｰ, 1=2点押し, 2=$SW0,  3=ｺﾏﾝﾄﾞﾎﾞﾀﾝ, 4以降=無効)
 
  @return short  0 : 切り換え禁止
  @return short  1 : 切り換え許可
  @see 
  @note	2006.02.07 [NSV660] ﾌﾟﾛｺﾝ画面追加(=4037)
  @todo 1.	2007.04.29 [NSV700] ﾏﾙﾁﾌｧﾝｸｼｮﾝでの切替追加
  @todo 2. 2008.04.16 [NSV800] NS5の拡張メモリ版は、内蔵ﾌﾟﾛｺﾝを起動するように変更する
  @todo 3. 2008.08.19 [NSV810] NS15ｷｬﾘﾌﾞﾚｰｼｮﾝ設定画面切替機能追加
  @todo 4. 2010.09.27 [NSV850] NEXトラブルシュータ対応
 */
short PNLChkChgSysPage( 
	PPANEL_RUN_GLOBAL	pprgGlobal,	short nPage, short nCallType )
{
	char		cResolution = 0;			/* 解像度(QVGAとそれ以外の識別用) */
	short		nRet = 0;					/* 戻り値 */

	cResolution = getResolution();

	switch( nCallType ){
	case CHG_SYSMENU_SYSTEM :	/* システムメニュー内 */
		nRet = 1;
		break;

	case CHG_SYSMENU_2TOUCH : 	/* ２点押し */
		if( cResolution == 'Q' ){		/* QVGAの場合 */
			if( nPage == SYS_MENU_PAGE ){
				nRet = 1;
			}
		}else{							/* VGA,SVGAの場合 */
			if( nPage == SYS_MENU_SPECIAL ){
				nRet = 1;
			}
		}
		break;

	case CHG_SYSMENU_SW0 :		/* $SW0で切り換え */
		if( cResolution == 'Q' ){		/* QVGAの場合 */
			if( (nPage == SYS_MENU_PAGE) ){
				nRet = 1;
			} else 
			// todo 2. SWによる切換でNS5-V2の64MiB拡張版のみ認める
			if(	(nPage == SYS_PROCON_CS) || (nPage == SYS_PROCON_C) ){	// [NSV800]ﾌﾟﾛｺﾝ(CS,C)追加
				if( '1' == getRamAreaInfo() && (PNLPrepareSysPage( pprgGlobal, nPage, nCallType ) >= 0) ) {
					nRet = 1;
				}
			}
		}else{							/* VGA,SVGAの場合 */
			if( (nPage == SYS_MENU_PAGE) ||
				(nPage == SYS_LADDERMON) || 
				(nPage == SYS_PROCON_CS) || (nPage == SYS_PROCON_C) ){	// [NSV660]ﾌﾟﾛｺﾝ(CS,C)追加
				if( PNLPrepareSysPage( pprgGlobal, nPage, nCallType ) >= 0 ) {
					nRet = 1;
				}
			} else if (nPage == SYS_DATATRACE) {
				/* $GB/GWにｱｸｾｽできるか確認する */
				if( PNLPrepareSysPage( pprgGlobal, nPage, nCallType ) >= 0 ) {
					nRet = 1;
				}
			}
		}
		break;

	case CHG_SYSMENU_CMDBTN :	/* コマンドボタンで切り換え */
		/// システムメニュー内は、すべて許可する
		if( wincmn->getnSysMenuFlag() !=  0) {
			return 1;
		}
		if( (nPage == SYS_MENU_PAGE)   ||	/* ﾃﾞｰﾀ初期化画面 */
			(nPage == SYS_SWITCHBOX)   ||	/* SwirchBox      */
			(nPage == SYS_CAPTUREDISP) ||	/* ｷｬﾌﾟﾁｬﾃﾞｰﾀ表示 */
			(nPage == SYS_TROUBLESHOOT) ){	/* トラブルシュータ */
			return 1;
		}
		/// 2007.04.29 [NSV700] ﾏﾙﾁﾌｧﾝｸｼｮﾝ機能での切替対応
		if( cResolution == 'Q' ){		/* QVGAの場合 */
			/// [NSV700] QVGAは、CF起動を認める
			if( (nPage == SYS_MENU_PAGE) ||
				(nPage == SYS_PROCON_CS) ||
				(nPage == SYS_PROCON_C)  ||		// [NSV660]ﾌﾟﾛｺﾝ(CS,C)追加
				// todo 4. NS5のV2はNEXTSを起動する
				(nPage == SYS_NEX_TS_USER_ERROR) ||
				(nPage == SYS_NEX_TS_USER_LOG) ||
				(nPage == SYS_NEX_TS_CTRL_ERROR_MODULE) ||
				(nPage == SYS_NEX_TS_CTRL_LOG) ||
				(nPage == SYS_NEX_TS_USER_ERROR_NODE) )
			{
				if( PNLPrepareSysPage( pprgGlobal, nPage, nCallType ) >= 0 ) {
					nRet = 1;
				}
			}
		}else{							/* VGA,SVGAの場合 */
			if( (nPage == SYS_MENU_PAGE) ||
				(nPage == SYS_LADDERMON) || 
				(nPage == SYS_PROCON_CS) || (nPage == SYS_PROCON_C) ){	// [NSV660]ﾌﾟﾛｺﾝ(CS,C)追加
				if( PNLPrepareSysPage( pprgGlobal, nPage, nCallType ) >= 0 ) {
					nRet = 1;
				}
			} else if (nPage == SYS_DATATRACE) {
				/* $GB/GWにｱｸｾｽできるか確認する */
				if( PNLPrepareSysPage( pprgGlobal, nPage, nCallType ) >= 0 ) {
					nRet = 1;
				}
			/// todo 3. 2008.08.19 [NSV810] ｷｬﾘﾌﾞﾚｰｼｮﾝ設定切替対応
			} else if(nPage == SYS_CALIBRATION_TOOL) {
					nRet = 1;

			// todo 4.
			}else if( nPage == SYS_NEX_TS_USER_ERROR
			|| nPage == SYS_NEX_TS_USER_LOG
			|| nPage == SYS_NEX_TS_CTRL_ERROR_MODULE
			|| nPage == SYS_NEX_TS_CTRL_LOG
			|| nPage == SYS_NEX_TS_USER_ERROR_NODE ){
				nRet = 1;
			}
			
		}
		break;

	default :
		break;
	}

	return nRet;
}

