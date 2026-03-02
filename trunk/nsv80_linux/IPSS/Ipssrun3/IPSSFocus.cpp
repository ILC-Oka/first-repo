/*
 *@file IPSSFocus.cpp
 *フォーカス制御関連共通関数群を集めたもの
 *2003.04.30 RUN Ver 5.00  S.Nakata
*/
// ============================================================================
// @(h) IPSSFocus.cpp		   ver 1.00 ( RUN ﾘﾘｰｽﾊﾞｰｼﾞｮﾝ 5.00 20003.04.30 S.Nakata )

// @(s) フォーカス制御関連共通関数群を集めたもの
//  

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
/*
#include "nsbs.h"
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <modes.h>

#include <run.h>
#include <ipssrun.h>
#include <resource.h>
*/
#include "PnlDlog.h"

#include "EndChg.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
 * ウィンドウのどこかで数値もしくは文字列入力中かどうかを調べる関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @return short 0:入力なし／1:入力中
 * @see ExecSETFOCUS() 
 * @note Ver5.0 SetFocusﾏｸﾛ作成時追加
 * @todo 1. 2007.04.10 [NSV6711] 値変化時でﾌｫｰｶｽが外れる件対策
 */
int WINAPI IPSSIsWindowOnInput( void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	if( !pHandle ) {
		return 0;
	}

	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	if( !pprwGlobal ) {
		return 0;
	}

	/// todo 1. ﾌｫｰｶｽがはずれた場合、以下の条件にしなければ正しく判断できない
	/// 入力中条件として
	/// pprwGlobal：nOnInput=1でppdCursorの部品が入力中　nOnCursor=1でppdCursorの部品がｶｰｿﾙ表示中
	/// pprwGlobal：ppdCursorに部品ﾎﾟｲﾝﾀが入っている場合、入力中部品があることを意味している。
	/// 更に部品にも同様のﾌﾗｸﾞを持っておりppdCursor->nInput=1で部品が入力中,nCursor=1でｶｰｿﾙ表示中
	/// ※他の部品をﾀｯﾁした場合、ppdCursor->nInputがOFFとなっている
	if( pprwGlobal->getcursor() && pprwGlobal->getcursor()->nInput==1 ){
		return 1;
	}
	return 0;
}

/**
 * 指定した部品IDがシートデータかどうか調べる調べる関数です。 \n
 * 表、フレーム内すべて確認し、該当する部品がシートにあれば１を返す。\n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param WORD nID \n
 *         I: 部品ID(0～32767)
 * @return int 0:ｼｰﾄ内部品IDではない(存在しない場合も含む)／1:ｼｰﾄ内部品IDである \n
 * @see ExecSETFOCUS() 
 * @note Ver5.0 SetFocusﾏｸﾛ作成時追加。 \n
 */
int WINAPI PNLIsMasterData(void *pHandle, WORD nID ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_DATA *pppdPage = pudData->getpppdPage();
	PANEL_CONTENTS pnlContents;                 //  動画のデータポインタ 
	PPANEL_DATA *pppdTemp;
	short i,j;
	WORD wPage,wMax;
	int	nMaster=0;
	if( nID < 0 || nID > 32767 ) {return 0;}
	if(pppdPage){
		for(i=0;pppdPage[i] != NULL;i++){
			if(pppdPage[i]->wID == nID){
				// マスタページ部品フラグをセットしておく
				if(!nMaster && pppdPage[i]->nMaster){
					nMaster=pppdPage[i]->nMaster;
				}
			}
			if(pppdPage[i]->wType == ACT_FRAME){
    			PPANEL_FRAME_RUN ppnlFrameRun;          			//  フレーム動画データ 
			    pnlContents = pppdPage[i]->pnlContents;
				ppnlFrameRun = pnlContents.ppnlFrameRun;
				wPage = PNLGetFramePage(pppdPage[i],pprwGlobal,0);
				if ( wPage >= ppnlFrameRun->wPageMax ) continue;
				wMax = ppnlFrameRun->pwActNumInPage[wPage];
				pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
				if ( pppdTemp == NULL ) {continue;}
				for ( j = 0 ; j < wMax ; j++ ){
					if(pppdTemp[j] == NULL ) break;
					if(pppdTemp[j]->wID == nID){
						// フレームのマスタページ部品フラグをセットしておく
						if(!nMaster && pppdPage[i]->nMaster){
							nMaster=pppdPage[i]->nMaster;
						}
					}
				}
			} else if (pppdPage[i]->wType == ACT_TABLE){
    			PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ 
				pnlContents = pppdPage[i]->pnlContents;
				ppnlTableRun = pnlContents.ppnlTableRun;
	
				//	表内部の部品表示
				wMax = (int)ppnlTableRun->nXCell * (int)ppnlTableRun->nYCell;
				pppdTemp = ppnlTableRun->pppnldataCell;
				if ( pppdTemp == NULL ) {continue;}
				for ( j = 0 ; j < wMax ; j++ ){
					if ( pppdTemp[j] == NULL )
						break;
					if(pppdTemp[j]->wID == nID){
						// 表のマスタページ部品フラグをセットしておく
						if(!nMaster && pppdPage[i]->nMaster){
							nMaster=pppdPage[i]->nMaster;
						}
					}
				}
			}
		}
	}
	return nMaster;

}
