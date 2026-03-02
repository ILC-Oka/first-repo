// ============================================================================
// @(h) InpurOption.cpp		NS_Ver6.0	( 2004.04.16 Z.Jiang )

// ============================================================================
// @(s) NS-Dの入力文字色・入力欄背景色データバージョン情報を取得する
//  

// ============================================================================
/**
 * @file InputOption.cpp
 * NS-Dの入力文字色・入力欄背景色を取得する\n
 *
*/

// ============================================================================
#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//////////////////////////////////////////////////////////////////////////////
/**
 * 数値・文字列入力中の文字色の色番号を取得する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @return short 文字・数値を入力中の文字の色\n
 * （0:Ver6以前のプロジェクトもしくは、範囲外／1-255：正常）
 * @see  
 * @note Ver6.0 文字列入力改善時追加
 * @todo 1.	2006.07.01	CB/473対応
 */
short WINAPI IPSSGetInputStringColor( 
							void *pHandle ) // 部品ハンドル
{
	short sStringColor;
	/* パラメータチェック */
	if( pHandle == NULL ){
		return 0 ;
	}
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	memcpy( &sStringColor, &pprgGlobal->getprojectdata()->cOemPara[3054], sizeof(short) );
	IPSSChgEndian16( (short *)&sStringColor );
#else
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
	memcpy( &sStringColor, &pprgGlobal->pprjfileData->cOemPara[3054], sizeof(short) );
#endif
	if((sStringColor < 0) || (sStringColor > 255) || (IPSSGetVersionInfo(pHandle) < 0x600) || ( pprgGlobal->getrunwindow()->getcrntpage() >= IDOL_PANEL_NO )){
		return 0;
	}

	return( sStringColor );
}

/**
 * 数値・文字列入力中の入力欄背景色の色番号を取得する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @return short 文字・数値を入力中の背景色\n
 * （0:Ver6以前のプロジェクトもしくは、範囲外／1-255：正常）
 * @see  
 * @note Ver6.0 文字列入力改善時追加
 * @todo 1.	2006.07.01	CB/473対応
 */
short WINAPI IPSSGetInputBackColor( 
							void *pHandle ) // 部品ハンドル
{
	short sBackColor;
	/* パラメータチェック */
	if( pHandle == NULL ){
		return 0 ;
	}
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	memcpy( &sBackColor, &pprgGlobal->getprojectdata()->cOemPara[3056], sizeof(short) );
	IPSSChgEndian16( (short *)&sBackColor );
#else
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
	memcpy( &sBackColor, &pprgGlobal->pprjfileData->cOemPara[3056], sizeof(short) );
#endif
	if((sBackColor < 0) || (sBackColor > 255) || (IPSSGetVersionInfo(pHandle) < 0x600) || ( pprgGlobal->getrunwindow()->getcrntpage() >= IDOL_PANEL_NO )){
		return 15;
	}
	return( sBackColor );
}

/**
 * 入力モード後未入力フラグを取得する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル\n
 *		   I: 入力モードの表示オプション　0:現在の文字列に追加\n
 *										1:新たに文字を入力するまで現在の文字列を表示する\n
 *										2:現在の文字列をクリアする　	
 * @return short 入力モード後未入力フラグ\n
 * （0:Ver6以前のプロジェクトもしくは、入力があった／1：未入力）
 * @see  
 * @note Ver6.0 文字列入力改善時追加
 */
short WINAPI IPSSGetNoInputFlag( 
							void *pHandle,		// 部品ハンドル
							short nInputClear)	// 入力クリアオプション
{
	short sNoInput;
	/* パラメータチェック */
	if( pHandle == NULL ){
		return 0 ;
	}
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	sNoInput = pprwGlobal->get_nNoInput();
	if((nInputClear == 1) && (sNoInput == 1) && (_tcslen(pprwGlobal->getinput()) == 0)){
#else
	PPANEL_RUN_WINDOW pprwGlobal = pudData->pprwGlobal;
	sNoInput = pprwGlobal->nNoInput;
	if((nInputClear == 1) && (sNoInput == 1) && (_tcslen(pprwGlobal->szInput) == 0)){
#endif
		return 1;
	}else{
		return 0;
	}
}

/**
 * 数値入力モードの設定値を取得する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @return short 数値入力モードの設定値\n
 * （0:Ver6以前のプロジェクトもしくは、範囲外／0,1：正常）
 * @see  
 * @note Ver6.0 数値入力改善時追加
 * @todo 1.	2006.07.01	CB/473対応
 */
short WINAPI IPSSGetNumInputMode( 
							void *pHandle ) // 部品ハンドル
{
	short sNumInputMode;
	/* パラメータチェック */
	if( pHandle == NULL ){
		return 0 ;
	}
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	memcpy( &sNumInputMode, &pprgGlobal->getprojectdata()->cOemPara[3052], sizeof(short) );
	IPSSChgEndian16( (short *)&sNumInputMode );
#else
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
	memcpy( &sNumInputMode, &pprgGlobal->pprjfileData->cOemPara[3052], sizeof(short) );
#endif
	if(((sNumInputMode != 0) && (sNumInputMode != 1))|| (IPSSGetVersionInfo(pHandle) < 0x600) || ( pprgGlobal->getrunwindow()->getcrntpage() >= IDOL_PANEL_NO )){
		return 0;
	}
	return( sNumInputMode );
}

/**
 * 文字列入力中のカーソル位置を設定する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param int index \n
 *         I: カーソル位置
 * @return 無し\n
 * @see  
 * @note [NSV9.0]文字列入力改善	新規作成
 */
void WINAPI IPSSSetInputCurPos(
							   void *pHandle,  // (i)部品ハンドル
							   int index		 // カーソル位置
							   )
{
	/* XXX */
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	if (NULL != pprwGlobal) {
		if (index > pprwGlobal->getinputlen()) {
			index = pprwGlobal->getinputlen();
		}
		/*ｶｰｿﾙ位置を設定*/
		pprwGlobal->setcursorpos(index);
		/* NSV6:ﾃﾝﾎﾟﾗﾘ入力用のｶｰｿﾙ位置保存 */
		pprwGlobal->getrunglobal()->set_wCursor( pprwGlobal->getcursorpos() );
	}
}

/**
 * 文字列入力通知フラグを設定する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param short flag \n
 *         I: 入力通知フラグ
 * @return 無し\n
 * @see  
 * @note [NSV9.0]文字列入力改善	新規作成
 */
void WINAPI IPSSSetStrIOInput(
							  void* pHandle,	// (i)部品ハンドル
							  short flag		// 入力通知フラグ
							  )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if (NULL != pprgGlobal) {
		pprgGlobal->setStrIOInput(flag);	// 入力通知フラグを設定する
	}
	
}

/**
 * 文字列入力通知フラグを取得する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @return short flag \n
 *         O: 入力通知フラグ
 * @see  
 * @note [NSV9.0]文字列入力改善	新規作成
 */
short WINAPI IPSSGetStrIOInput(
							   void* pHandle	// (i)部品ハンドル
							   )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if (NULL != pprgGlobal) {
		return pprgGlobal->getStrIOInput();	// 入力通知フラグを取得する
	}
	
	return 0;
}
