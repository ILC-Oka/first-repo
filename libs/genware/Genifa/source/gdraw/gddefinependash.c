#include <string.h>
#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00          インタフェース作成	
*　			1.00        実体作成作成
*
*	<summary>:	線パターンの定義
*
*	<parameter>:	(i/o) HGDRAW　hDraw;	: 描画ハンドル
*					(i)	short nPenDash;		: 線パターン番号指定
*					(i) char *pcDash;		: 線パターン	 	
*
*	<return>:	なし
*
*	<description>:	nPenDash番号の線パターンにpcDashを設定する。
*					nPenDashは0番は実線固定のため1番以降を指定する。
*
*	<in/out>:		in:
*						hDraw:
*
*						nPenDash:
*
*						pcDash:	
*					out:
*						hDraw:						
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pcDashがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					範囲外の線パターン番号を設定した場合:
*						線パターン番号異常(エラーコードGERROR_BAD_DASH_NUM)
*						戻り値なし
*
*	履歴
*					作成/改定日	担当者	改定内容
*					----------------------------------------------------------------------
*					'05.05.20	松尾	線パターン1に対してパターンが設定できない件を修正
*
*/
void	GDDefinePenDash( HGDRAW hDraw, short nPenDash, char *pcDash )
{
	short i;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pcDash == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

#ifdef CHECK_DASH_NUM
	if (nPenDash < 1 || nPenDash > NUM_DASH_PATS) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DASH_NUM);
		GDSetError (hDraw, GERROR_BAD_DASH_NUM);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if(nPenDash < 1)
		return;
	i = (short)((nPenDash-1) % (NUM_DASH_PATS+1));
	memcpy(&pgdDraw->cDashPatterns[i][0],pcDash,DASH_PAT_SIZE);
}
