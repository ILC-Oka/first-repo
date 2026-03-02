// ============================================================================
// @(h) CtrlCheck.cpp		NS_Ver5.0	( 2003.06.06 T.Shimizu )

// ============================================================================
// @(s) 制御フラグとA/B接点フラグからON/OFF状態を返す
//  

// ============================================================================
/**
 * @file CtrlCheck.cpp
 * 制御フラグのON/OFF状態を返す\n
 *
*/

// ============================================================================

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSIsCtrlFlagの説明\n
 *   NUM_NUM_RUN構造体とA/B接フラグからON状態かOFF状態を判断して返す\n
 *   フレーム内専用版
 *
 * @param PNUM_NUM_RUN	pnumrV	値を参照するNUM_NUM_RUNへのポインタ
 * @param WORD			wABflag	A接／B接を示すフラグ
 * @return	WORD \n
 *			0 : 接点はOFF状態 ( [無効]or[非表示]or[入力禁止]を示す ) \n
 *				又はpnumrVの通信結果が無効 \n
 *			1 : 接点はON状態  ( [有効]or[表示]or[入力許可]を示す )
 * @see \n
 */
short WINAPI IPSSIsCtrlFlag(
	PNUM_NUM_RUN pnumrV,
	WORD wABflag)
{
	char cData[10] = {0};
	WORD wData = 0;

	/* パラメータチェック */
	if( pnumrV == NULL ){ return(0); }
	if( pnumrV->nType == TYPE_NON ){ return(0); }

	/* 定数か確認 */
	/* PNLAdrCopy2NumDefault関数で定数の場合はnNumに1をｾｯﾄしている */
	if( pnumrV->nValid == 0 ){
		/* NSV603W 定数か間接指定かを確認する */
		if(pnumrV->nNum == 1){
			pnumrV->nValid = 1;		// 定数の時はValidフラグをON
		}
	}
	/* APT04-145:定数か間接指定かを確認する */
	if(pnumrV->nNum == 1){
		wABflag = 0;				// 定数の時はA接扱い
	}

	/* モニタ結果を取得する */
	if ( PNLIsNumrData(pnumrV, cData) <= 0 ){
		return(0);								// 通信結果が無効
	}
	wData = *((WORD *)cData) & 0x01;

	/* ON/OFF状態を判断する */
	if( (wData == 1) && (wABflag == 0) ){
		return(1);								// モニタ結果1でA接 : ON状態
	}else if( (wData == 0) && (wABflag == 1) ){
		return(1);								// モニタ結果0でB接 : ON状態
	}else{
		return(0);								// その他 : OFF状態
	}
}
