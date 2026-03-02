// @(h) RegisterClass.C        ver 1.0 ( '99.08.16 S.Nakata )
// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
// 修正履歴: 99/xx/xx 新規
// 修正履歴: 00/12/14 ｼｸﾞﾅﾙｷｭｰの最大個数を100に設定する

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

COMMON_DATA 	*wincmn= NULL;					/* RUN専用データモジュール  */

extern void *LinkData2Common( int *lpmode );


/*--------------------------------------------------------------------------
//
//  機能     : ウィンドウクラス作成（OS9000対応）
//  
//  機能説明 : ウィンドウの作成に使用できるクラスを作成する
//
//  返り値   : アトム ： 成功 ／ 0：失敗
//  
//  備考     : １番最初に呼び出されたとき、データ・モジュールを作成する
//  
----------------------------------------------------------------------------*/
/**
 * @note [NSV670] ﾏﾙﾁﾊﾞｲﾄ/ﾕﾆｺｰﾄﾞ変換ﾃﾞｰﾀﾓｼﾞｭｰﾙ化
 */
ATOM RegisterClassW(CONST WNDCLASSW *wc)
{
		error_code	ec;						// OS-9ｴﾗｰｺｰﾄﾞ
	MSG_MBOX_ID mbox;					// Mailbox ID 
	PEMU_HANDLE	pHandle;				// ﾊﾝﾄﾞﾙﾃﾞｨｽｸﾘﾌﾟﾀ用
	int		i;
    
	/// 親ウィンドウを作成するのか、子ウィンドウを作成するのか判断する
	/// 新規登録時 
	/// ﾍﾞｰｽ	：ROOT:NS
	// [NSV670] 条件変更
	if ( wincmn->getroot_wc_cnt() == 0 )
	{		
 		wincmn->copyroot_wcpointer(wc);
 		wincmn->setroot_wc_cnt(1);	// ﾙｰﾄ用ｸﾗｽ登録完了
	 	wincmn->setchild_wc_cnt(0);

	}
	else
	{
		/// チャイルドウィンドウ管理 (同じレジスタ登録しない) 2000.06.15↓
		/// 2回目移行登録時 
		/// 子親	：0:NS_CHILD
		/// 子画面	：1:NS_CHILD1～3:NS_CHLD3
		/// ｼｽﾃﾑ関連：4:NS_CHILDTK,5:NS_CHILDFULL,6:MSGBOX,7:POPMENU,8:SYSDLG
		for( i=0 ; i < wincmn->getchild_wc_cnt() ; i++ )
		{
			if( !(lstrcmpiW( wincmn->getChild_Dataaddr(i)->child_wc.lpszClassName, wc->lpszClassName )) )	// 00/07/29 mod by naka
			{
	    		break;
	    	}
	    }
	    
		if ( i == wincmn->getchild_wc_cnt() )
		{
			memcpy( &wincmn->getChild_Dataaddr( wincmn->incrementchild_wc_cnt() )->child_wc, wc, sizeof(WNDCLASS));// 00/07/29 mod by naka
		}
// チャイルドウィンドウ管理 2000.06.15↑
	}

	return( 1 );
}

/**
 * 終了要求通知処理を行う関数です。\n
 * SIGQUITシグナルをランに送る。
 * @param int nExitCode \n
 *         I: 終了コード
 * @return none
 * @see FrameWndProc()
 * @note 2003.10.23 NSV6:ラン終了処理対応により、新規にエミュレート関数として追加する。
 * @todo 1. 2005.09.29 : TrendProcに対して終了イベントをあげて終了させる。
*/
VOID PostQuitMessage(int nExitCode)
{
	return ;
}
