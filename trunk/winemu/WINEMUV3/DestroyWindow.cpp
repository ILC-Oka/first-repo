// @(h) DestroyWindw.C        ver 1.0 ( '99.08.16 S.Nakata )
// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
/*KIMURA 2000/09/08 OFFスクリーンを一つにする*/
/*K.Konomi 00.9.11 Postmessageを別の位置に移動 */


#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


#define IMG_MEM_COLOR		0x8000			///< MemColor:画像情報保持領域
#define LOG_MEM_COLOR		0x8001			///< MemColor:データログ情報保持領域
#define IMG_SHADE_ID		0x8000			///< MemShade:画像情報用

extern COMMON_DATA *wincmn;

//
//  機能     : カラーパレットを開放する
//  
//  機能説明 : カラーパレットを開放する
//
//  返り値   : 1 ： 成功 ／ 0：失敗
//  
//  備考     : 
//  
static void FreeColorRGB(HWND hWnd)
{
	return;
}


//
//  機能     : ウィンドウ削除（OS9000対応）
//  
//  機能説明 : hWndが表示しているウィンドウを削除します。
//
//  返り値   : TRUE ： 成功 ／ FALSE：失敗
//  
//  備考     : 
//  
/**
 * ウィンドウを削除する関数です。\n
 * 指定されたＨＷＮＤに従い、フレーム／ベース／子画面をそれぞれ削除する
 * @param HWND hWnd \n
 *         I: ウィンドウハンドル
 * @return BOOL TRUE:正常終了
 * @see PNLCloseProjConfirm(),PNLCheckCmStatus(),MessageBoxW(),TrackPopupMenu()
 * @note 2003.10.23 NSV6:フレーム画面およびＭＡＵＩ終了処理の組込みを行う
*/
BOOL	DestroyWindow(HWND hWnd)
{
	int 	i;

	if ( !hWnd ) { return FALSE;}

	TRACE3(("DestroyWindow win=%p\n", hWnd->win));

	if( wincmn->getroot_hwnd() == hWnd ) {
// End of frame screen (only at the end of RUN)
// Move to WinEmuTerm () to do at the end
		;
	} else {

		if ( hWnd->win.get() ) {
// Destroy child window (do not discard the root window)
			hWnd->win.DestroyWindow();
		}

		TRACE0(("DestroyWindow child_cnt=%p (hWnd=%08X)\n",
				wincmn->getchild_cnt(), hWnd));
		for ( i=0; i < wincmn->getchild_wc_cnt(); i++) {
			if ( wincmn->getChild_Dataaddr(i)->child_hwnd == hWnd ) {
				TRACE3(("DestroyWindow hWnd Close i=%d, hObject=%p\n",
						i, wincmn->getChild_Dataaddr(i)->hObject));
			    // [NSv3 porting] if drag win is destroyed, set it NULL in wincmn Planio : 650
				if (wincmn->getdrag_win() != NULL)
				{
					if(hWnd->win == *(wincmn->getdrag_win()))
					{
						wincmn->setdrag_win(NULL);
					}
				}
				//free(hWnd);
				delete(hWnd);
/* Array 0 is the base window */
				CloseHandle(wincmn->getChild_Dataaddr(i)->hObject);
				wincmn->getChild_Dataaddr(i)->nstatus = WINDISP_OFF;
				wincmn->getChild_Dataaddr(i)->hObject = NULL;
				wincmn->getChild_Dataaddr(i)->child_hwnd= NULL;
				if (wincmn-> getChild_Dataaddr (i) -> lpString) // 00.11.25 K. Konomi free forget
					free((void*)wincmn->getChild_Dataaddr(i)->lpString);
				wincmn->getChild_Dataaddr(i)->lpString 	= NULL;
				break;
			}
		}
	}
	return( TRUE );
}

/* ======================================================================== */
/**
* WinEmuTermの説明\n
* Windowsエミュレート終了処理およびMAUIの終了処理を行う\n
* @param なし
* @return int wincmn->nExitCode()にセットされている値
* @see main() 
* @note 2003.10.24 NSV6:ラン終了処理対応時新規作成
*/
int WinEmuTerm( void )
{
	return (SUCCESS);
}
/* ======================================================================== */
