// ============================================================================
// @(h) IPSSDlogUtil.cpp		NS_Ver6.0	( 2003.10.22 T.Shimizu )

// ============================================================================
// @(s) データログ専用IPSSXXXの汎用的な関数を記述する
//  

// ============================================================================
/**
 * @file IPSSDlogUtil.cpp
 * データログ専用IPSSXXXの汎用的な関数を記述する
 *
*/

// ============================================================================




#include "IPSSCommonInclude.h"
#include <pnltrend.h>
#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLCountDlogLocalDevの説明\n
 *   データログ設定でモニタ登録されたデバイス個数を返す関数です。\n
 *
 * @param void *pHandle \n
 *         I:ハンドル（PANEL_USER_DLL情報）
 * @param short nType \n
 *         I: 処理ﾀｲﾌﾟ \n
 *            nType =	0:常時用　：ローカルデバイスの個数取得 \n
 *                      1:表示中用：ローカルデバイスの個数取得(Ver6未使用) \n
 * @return	WORD ローカルデバイス個数
 * @see PNLSelectPage(),PNLStartMonitor()
 * @note 2004.02.02 NSV6:新規作成
 */
WORD WINAPI PNLCountDlogLocalDev( void *pHandle, short nType )
{
	WORD wLocalDevNum=0;			///<	ローカルデバイス数
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;			/// ﾃﾞｰﾀﾛｸﾞ設定情報（ﾌｧｲﾙ設定情報）
	PPANEL_DLOG_ITEM_RUN pItemR;	/// RUN専用ﾃﾞｰﾀﾛｸﾞ情報(ﾒﾓﾘ)
	int i,j;

	/// ﾃﾞﾞｰﾀﾛｸﾞ設定があるか確認する。設定がなければ０を返す
	if(!pData) {return (0);}
	//===============================================================
	//[NSV3 Porting]:: Datalog pointer offset
	//===============================================================
	if(!((char *)pData+(pData->offSetItem)) || !((char *)pData+(pData->offSetItemR)) ) { return(0); }		//[NSV3 Porting]

	for(i=0;i<pData->head.lItemNum;i++){
		//pItem = &pData->pItem[i];
		//pItemR = &pData->pItemR[i];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+i ;//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+i ;//[NSV3 Porting]
		///ﾃﾞｰﾀﾛｸﾞ設定登録数が０の場合は、次のﾃﾞｰﾀﾘｸﾞｸﾞﾙｰﾌﾟの確認へ
		if(pItem->nNum == 0) {continue;}
 		if( pItem->nType == 1 ) {				// ｲﾍﾞﾝﾄ毎設定があるときのみ
	 		if(nType == 0){						// 0:常時のみ
				if(pItem->nSave == 0){			// ｲﾍﾞﾝﾄｱﾄﾞﾚｽの登録数をｶｳﾝﾄする
	 				if( IPSSIsLocalDevice( pHandle, &pItem->addressTrigger ) ){
						wLocalDevNum ++;
					}
				}
			} else {							// 1:表示中のみ
				if(pItem->nSave != 0 && pItemR->nEntry){	// ｲﾍﾞﾝﾄｱﾄﾞﾚｽの登録数をｶｳﾝﾄする
	 				if( IPSSIsLocalDevice( pHandle, &pItem->addressTrigger ) ){
						wLocalDevNum ++;
					}
				}
			}
		}
		///ﾃﾞｰﾀﾛｸﾞｱﾄﾞﾚｽ設定数分ﾙｰﾌﾟ
		for(j=0;j<pItem->nNum;j++){
			if(nType == 0){			// 0:常時ﾛｸﾞ
				if(pItem->nSave == 0){
					/// ﾃﾞｰﾀﾛｸﾞｱﾄﾞﾚｽ、最大（間接指定ｱﾄﾞﾚｽ）、最小（間接指定ｱﾄﾞﾚｽ）のﾃﾞﾊﾞｲｽ登録数をｶｳﾝﾄする
	 				if( IPSSIsLocalDevice( pHandle, &pItem->data[j].addressLog ) ){
						wLocalDevNum ++;
					}
	 				if( IPSSIsLocalDevice( pHandle, &pItem->data[j].addressMax ) ){
						wLocalDevNum ++;
					}
	 				if( IPSSIsLocalDevice( pHandle, &pItem->data[j].addressMin ) ){
						wLocalDevNum ++;
					}
				}
			} else {				// 1:表示中のみ
				if( (pItem->nSave!=0 && pItemR->nEntry) ){
					/// ﾃﾞｰﾀﾛｸﾞｱﾄﾞﾚｽ、最大（間接指定ｱﾄﾞﾚｽ）、最小（間接指定ｱﾄﾞﾚｽ）のﾃﾞﾊﾞｲｽ登録数をｶｳﾝﾄする
	 				if( IPSSIsLocalDevice( pHandle, &pItem->data[j].addressLog ) ){
						wLocalDevNum ++;
					}
	 				if( IPSSIsLocalDevice( pHandle, &pItem->data[j].addressMax ) ){
						wLocalDevNum ++;
					}
	 				if( IPSSIsLocalDevice( pHandle, &pItem->data[j].addressMin ) ){
						wLocalDevNum ++;
					}
				}
			}
		}
	}
	return (wLocalDevNum);
}

