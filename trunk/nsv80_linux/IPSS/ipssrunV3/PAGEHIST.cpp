// ============================================================================
// @(h) PAGEHIST.cpp

//	
//	ページヒストリ
//	
//

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
#include "PnlDlog.h"


// MODULE   : PNLSetHistory
// ABSTRACT : ヒストリに登録
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-14    普家浩文
// UPDATE   : none
void WINAPI PNLSetHistory(PPANEL_RUN_WINDOW pprwGlobal, WORD wNewPage)
{
	if(wNewPage >= IDOL_PANEL_NO)
		return;				// 00.9.25 K.Konomi システム画面No.は履歴にはセットしない
	if(pprwGlobal->getrunglobal()->getchildrunwindow(0)->getcrntpage() >= IDOL_PANEL_NO)
		return;				// 00.9.25 K.Konomi システム画面表示中は履歴はセットしない

	// 00.11.1 K.Konomi popupは登録しない
	if( (PNLIsPopupPage(pprwGlobal->getrunglobal()->getprojectdata(),wNewPage)>0) ){
		return;
	}
	pprwGlobal = pprwGlobal->getrunglobal()->getchildrunwindow(0);	// base windowのtableにｾｯﾄ
	if(pprwGlobal==NULL) return;

	if ( pprwGlobal->getpagehistpos() != 0 )
	{
		if ( pprwGlobal->getpagehist(pprwGlobal->getpagehistpos()-1)
								== wNewPage )
		{
			//	同じなので登録しない
			return;
		}
	}

	if(pprwGlobal->getpagehistpos() == 0)
		PNLAddDatalog(pprwGlobal->getrunglobal(),PAGECHANGE_LOG_TYPE,-1,wNewPage,0,0,0);
	else
		PNLAddDatalog(pprwGlobal->getrunglobal(),PAGECHANGE_LOG_TYPE,pprwGlobal->getpagehist(pprwGlobal->getpagehistpos()-1),wNewPage,0,0,0);

	if ( pprwGlobal->getpagehistpos() >= MAX_PAGE_HIST )
	{
		//	もう最後まで来ているので、バッファをずらす(vaka)
		pprwGlobal->pushpagehist(wNewPage);
		return;
	}
	
	pprwGlobal->setpagehist(pprwGlobal->getpagehistpos(), wNewPage);
	pprwGlobal->incrementpagehistpos();
	pprwGlobal->setpagehistmaxpos(pprwGlobal->getpagehistpos());
}



// MODULE   : PNLGetLastHistory
// ABSTRACT : １つ前のヒストリを取得
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-14    普家浩文
// UPDATE   : none
int WINAPI PNLGetLastHistory(PPANEL_RUN_WINDOW pprwGlobal)
{
	pprwGlobal = pprwGlobal->getrunglobal()->getchildrunwindow(0);	// base windowのtableにｾｯﾄ
	if(pprwGlobal==NULL) return(-1);

	if ( pprwGlobal->getpagehistpos() <= 1 )
		return(-1);
	
	pprwGlobal->decrementpagehistpos();
	return(pprwGlobal->getpagehist(pprwGlobal->getpagehistpos()-1));
}




// MODULE   : PNLGetNextHistory
// ABSTRACT : １つ次のヒストリを取得
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-14    普家浩文
// UPDATE   : none
int WINAPI PNLGetNextHistory(PPANEL_RUN_WINDOW pprwGlobal)
{
	pprwGlobal = pprwGlobal->getrunglobal()->getchildrunwindow(0);	// base windowのtableにｾｯﾄ
	if(pprwGlobal==NULL) return(-1);

	if ( pprwGlobal->getpagehistpos() >= pprwGlobal->getpagehistmaxpos() )
		return(-1);
	
	pprwGlobal->incrementpagehistpos();
	return(pprwGlobal->getpagehist(pprwGlobal->getpagehistpos()-1));
}

/**
 * 画面履歴情報の最後の画面番号を取得する関数 \n
 * 
 * @param PPANEL_RUN_WINDOW   pprwGlobal \n
 *         I:PNL Window毎Global構造体のポインタ\n
 *
 * @return int	履歴情報の最後に登録されている画面番号\n
 *				   ＞０ : 画面番号\n
 *				   ＜０ : 未登録（初期起動時）\n
 * @see PNLSelectPage() \n
 *
 * @note 03/01/15 画面切替$SW0通知対応 \n
 *       PNLGetLastHistory関数では、履歴位置情報を更新するが本関数は保持したままとする\n
 *
 */
int WINAPI PNLGetLastScreenNumberHistory(PPANEL_RUN_WINDOW pprwGlobal)
{
#ifdef PANEL_VER3
	/// ベースWindowのテーブルのものを使用する。（すべてベースのテーブルで管理されているため）
	pprwGlobal = pprwGlobal->getrunglobal()->getchildrunwindow(0);
	if(pprwGlobal==NULL) return(-1);
#endif
	if ( pprwGlobal->getpagehistpos() <= 1 ){
		/// まだ未登録
		return(-1);
	}
	return(pprwGlobal->getpagehist(pprwGlobal->getpagehistpos()-2));
}


