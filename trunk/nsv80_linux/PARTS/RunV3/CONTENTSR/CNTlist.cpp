  // @(h) CNTlist.cpp

// @(s) 
//		マルチコンテンツ部品のメンバ関数群
//		双方向リスト作成処理
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructContents.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
 * CNTAddListDataの説明 \n
 * リスト情報をリストに追加する \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	TRUE  : 正常 \n
 *			FALSE : 異常発生 \n
 *
 */
BOOL CNTAddListData( PPANEL_CONTENTS_SPLIT* ppHead, PPANEL_CONTENTS_SPLIT* ppTail, PPANEL_CONTENTS_SPLIT pData )
{
	if ( pData == NULL ) {
		return FALSE;
	}

	// リスト先頭
	if ((*ppHead) == NULL) {
		*ppHead = pData;
		*ppTail = pData;
		pData->pPrev = NULL;
		pData->pNext = NULL;
	} else {
		(*ppTail)->pNext = pData;
		pData->pPrev = *ppTail;
		pData->pNext = NULL;
		*ppTail = pData;
	}
	
	return TRUE;
}

/**
 * CNTDeleteListDataの説明 \n
 * リスト情報をリストから削除する \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	TRUE  : 正常 \n
 *			FALSE : 異常発生 \n
 *
 */
BOOL CNTDeleteListData( PPANEL_CONTENTS_SPLIT* ppHead, PPANEL_CONTENTS_SPLIT* ppTail, PPANEL_CONTENTS_SPLIT pData )
{
	PPANEL_CONTENTS_SPLIT pSplitTemp;

	if ( pData == NULL ) {
		return FALSE;
	}

	pSplitTemp = *ppHead;

	while ( pSplitTemp ) {
		if ( pSplitTemp == pData ) {
			//リストのカレント位置の文字列のポインタのメモリをリリースする。
			if ( pSplitTemp->pPos ) {
				free( pSplitTemp->pPos );
			}

			//ポインタは次の位置に当たる。
			if (pSplitTemp->pPrev == NULL) {
				if ( pSplitTemp->pNext == NULL ) {
					*ppHead = NULL;
					*ppTail = NULL;
					return TRUE;
				}
				pSplitTemp->pNext->pPrev = NULL;
				ppHead = &(pSplitTemp->pNext);
				return TRUE;
			}

			if ( pSplitTemp->pNext == NULL ) {
				pSplitTemp->pPrev->pNext = NULL;
				ppTail = &(pSplitTemp->pPrev);
			} else {
				pSplitTemp->pPrev->pNext = pSplitTemp->pNext;
			}
			
			return TRUE;
		}

		pSplitTemp = pSplitTemp->pNext;
	}

	return FALSE;
}

/**
 * CNTDeleteListDataの説明 \n
 * リストを削除する \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 *
 * @return	TRUE  : 正常 \n
 *			FALSE : 異常発生 \n
 *
 * @todo 1. 2007.12.13 [NSV701]複数行の最終行がﾌﾘｰされていない
 */
BOOL CNTDeleteAllListData( PPANEL_CONTENTS_SPLIT* pHead, PPANEL_CONTENTS_SPLIT* pTail )
{
	PPANEL_CONTENTS_SPLIT pSplitTemp = *pHead;
	if ( *pHead == NULL || *pTail == NULL ) {
		return TRUE;
	}
	
	if (*pHead == *pTail) {
		IPSS_MEM_FREE(*pHead);
		*pTail = NULL;
	} else {
		while ( *pHead != *pTail) {
			//リストのカレント位置の文字列のポインタのメモリをリリースする。
			PPANEL_CONTENTS_SPLIT pNext = (*pHead)->pNext;
			free(*pHead);
			*pHead = pNext;
		}
		/*todo 1. pTailを開放していない*/
		IPSS_MEM_FREE( *pTail );
		*pHead = NULL;
	}


	return  TRUE;
}

