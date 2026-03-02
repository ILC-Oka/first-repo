// ============================================================================
// @(h) PnlDevDataTrance.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート

	PnlDevDataTrance.cpp ( from DevDataTrance.h )

*/

#include "IPSSCommonInclude.h"
#define PANEL_RUN
#include "DevDataTrance.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/****************************************************************************/
/*	ﾃﾞﾊﾞｯｸﾞ用定義															*/
/****************************************************************************/
static	inline	void DevDataTrnce_noFunc(...){}

#define	DEVDATATRANCE_DEBUG_PRINT			1	///< エラー情報出力用

#ifdef DEVDATATRANCE_DEBUG_PRINT
#define	DEVDATATRANCE_TRACE	printf
#else
#define	DEVDATATRANCE_TRACE	DevDataTrnce_noFunc
#endif	/*#ifdef DEVDATATRANCE_DEBUG_PRINT*/

/***************************************************************************/
void	cpy_PANEL_DEV_GROUP_HEAD(void *pTo, void *pFrom)
{
	ASSERT(pTo != NULL);

	PPANEL_DEV_GROUP_HEAD_END	pOS9 = (PPANEL_DEV_GROUP_HEAD_END)pTo;
	char						*pOrg = (char*)pFrom;
	memcpy((void *)&pOS9->wProjectVersion, (void *)&pOrg[0], 2);
	memcpy((void *)&pOS9->nBitField, (void *)&pOrg[2], 2);
	memcpy((void *)&pOS9->wGroupNum, (void *)&pOrg[4], 2);
} /* PANEL_DEV_GROUP_HEAD ( Size = 6) */

void	cpy_PANEL_DEV_GROUP_INFO(void *pTo, void *pFrom)
{
	void	*pStr = NULL;

	ASSERT(pTo != NULL);

	PPANEL_DEV_GROUP_INFO_RUN_END	pOS9 = (PPANEL_DEV_GROUP_INFO_RUN_END)pTo;
	char							*pOrg = (char*)pFrom;
	memcpy((void *)&pOS9->wGroupID, (void *)&pOrg[0], 2);
	memcpy((void *)&pOS9->nBitField, (void *)&pOrg[2], 2);
	memcpy((void *)&pOS9->dwCycleTime, (void *)&pOrg[4], 4);
	cpy_ADDRESS_NUM( &pOS9->addrTrigger, (void *)&pOrg[8] );
	cpy_ADDRESS_NUM( &pOS9->addrRunningSingnal, (void *)&pOrg[20] );
	cpy_ADDRESS_NUM( &pOS9->addrErrorSingnal, (void *)&pOrg[32] );
	memcpy((void *)&pOS9->wGroupNameNum, (void *)&pOrg[44], 2);
} /*PANEL_DEV_GROUP_INFO (Size可変)*/

void	cpy_PANEL_DEV_ITEM_HEAD(void *pTo, void *pFrom)
{
	ASSERT(pTo != NULL);

	PPANEL_DEV_ITEM_HEAD_END	pOS9 = (PPANEL_DEV_ITEM_HEAD_END)pTo;
	char						*pOrg = (char*)pFrom;
	memcpy((void *)&pOS9->wProjectVersion, (void *)&pOrg[0], 2);
	memcpy((void *)&pOS9->wItemNum, (void *)&pOrg[2], 2);
} /* PANEL_DEV_ITEM_HEAD (Size = 4) */

void	cpy_PANEL_DEV_ITEM_INFO(void *pTo, void *pFrom)
{
	void	*pStr = NULL;

	ASSERT(pTo != NULL);

	PPANEL_DEV_ITEM_INFO_RUN_END	pOS9 = (PPANEL_DEV_ITEM_INFO_RUN_END)pTo;
	char							*pOrg = (char*)pFrom;
	memcpy((void *)&pOS9->wID, (void *)&pOrg[0], 2);
	memcpy((void *)&pOS9->nBitField, (void *)&pOrg[2], 2);
	memcpy((void *)&pOS9->wElementNum, (void *)&pOrg[4], 2);
	cpy_ADDRESS_NUM(&pOS9->addrTransSrc, (void *)&pOrg[6]);
	cpy_ADDRESS_NUM(&pOS9->addrTransDst, (void *)&pOrg[18]);
	memcpy((void *)&pOS9->wCommentNum, (void *)&pOrg[30], 2);
} /*PANEL_DEV_ITEM_INFO (Size可変)*/

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short	get_PANEL_DEVDATA_STRUCTSIZE(void *pTo, FILE *fp)
{
	char	*pOrg;
	pOrg = (char *)calloc(1, SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE);
 	if (pOrg == NULL) return(-1);
 	if (IPSSfread_sh(pOrg, SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE, 1, fp) != 1){
		free(pOrg);
		return(-2);
	}
	memcpy((void *)pTo, (void *)pOrg, SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE);
	free(pOrg);
	return(1);
}

short	get_PANEL_DEVDATA_STRING(void *pTo, FILE *fp, WORD wStrCount)
{
	char	*pOrg;
	pOrg = (char *)calloc(1, wStrCount * SZ_PANEL_DEVDATA_WCHAR_BUFF_SIZE);
 	if (pOrg == NULL) return(-1);
 	if (IPSSfread_sh(pOrg, (wStrCount * SZ_PANEL_DEVDATA_WCHAR_BUFF_SIZE), 1, fp) != 1){
		free(pOrg);
		return(-2);
	}
	memcpy((void *)pTo, (void *)pOrg, (wStrCount * SZ_PANEL_DEVDATA_WCHAR_BUFF_SIZE));
	free(pOrg);
	return(1);
}

short	get_PANEL_DEV_GROUP_HEAD(void *pTo, FILE *fp)
{
	char	*pOrg;
	pOrg = (char *)calloc(1, SZ_PANEL_DEVDATA_GROUP_HEAD);
 	if (pOrg == NULL) return(-1);
 	if (IPSSfread_sh(pOrg, SZ_PANEL_DEVDATA_GROUP_HEAD, 1, fp) != 1){
		free(pOrg);
		return(-2);
	}
	cpy_PANEL_DEV_GROUP_HEAD((void *)pTo, (void *)pOrg);
	free(pOrg);
	return(1);
}

short	get_PANEL_DEV_GROUP_INFO(void *pTo, FILE *fp)
{
	char	*pOrg;
	pOrg = (char *)calloc(1, (SZ_PANEL_DEVDATA_GROUP_INFO_NOSTR - SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE));
	if (pOrg == NULL) return(-1);
	if (IPSSfread_sh(pOrg, (SZ_PANEL_DEVDATA_GROUP_INFO_NOSTR - SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE), 1, fp) != 1){
		free(pOrg);
		return(-2);
	}
	cpy_PANEL_DEV_GROUP_INFO((void *)pTo, (void *)pOrg);
	free(pOrg);
	return(1);
}

short	get_PANEL_DEV_ITEM_HEAD(void *pTo, FILE *fp)
{
	char	*pOrg;
	pOrg = (char *)calloc(1, SZ_PANEL_DEVDATA_ITEM_HEAD);
 	if (pOrg == NULL) return(-1);
 	if (IPSSfread_sh(pOrg, SZ_PANEL_DEVDATA_ITEM_HEAD, 1, fp) != 1){
		free(pOrg);
		return(-2);
	}
	cpy_PANEL_DEV_ITEM_HEAD((void *)pTo, (void *)pOrg);
	free(pOrg);
	return(1);
}

short	get_PANEL_DEV_ITEM_INFO(void *pTo, FILE *fp)
{
	char	*pOrg;
	pOrg = (char *)calloc(1, (SZ_PANEL_DEVDATA_ITEM_INFO_NOSTR - SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE));
 	if (pOrg == NULL) return(-1);
	if (IPSSfread_sh(pOrg, (SZ_PANEL_DEVDATA_ITEM_INFO_NOSTR - SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE), 1, fp) != 1){
		free(pOrg);
		return(-2);
	}
	cpy_PANEL_DEV_ITEM_INFO((void *)pTo, (void *)pOrg);
	free(pOrg);
	return(1);
}

/*********************************************************************/
/* エンディアン変換 */
void	chg_PANEL_DEVDATA_STRUCTSIZE(void *pBuf)
{
	ASSERT(pBuf != NULL);

	WORD	BufWk = 0;
	memcpy(&BufWk, pBuf, SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE);
	IPSSChgEndian16((short *)&BufWk);
	memcpy(pBuf, &BufWk, SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE);
}

void	chg_PANEL_DEVDATA_STRING(void *pBuf, WORD wStrCount)
{
	ASSERT(pBuf != NULL);

	WORD	i;
	WCHAR	*pBufWrk = NULL;
	pBufWrk = (WCHAR*)calloc(wStrCount, SZ_PANEL_DEVDATA_WCHAR_BUFF_SIZE);
	if (NULL != pBufWrk) {
		memcpy(pBufWrk, pBuf, (wStrCount * SZ_PANEL_DEVDATA_WCHAR_BUFF_SIZE));
		for (i = 0 ; i < wStrCount; i++) {
			IPSSChgEndian16((short *)&pBufWrk[i]);
		}
		memcpy(pBuf, pBufWrk, (wStrCount * SZ_PANEL_DEVDATA_WCHAR_BUFF_SIZE));
		free(pBufWrk);
	}
}

void	chg_PANEL_DEV_GROUP_HEAD(void *pBuf)
{
	ASSERT(pBuf != NULL);

	PANEL_DEV_GROUP_HEAD_END	BufWk = {0};
	memcpy( &BufWk, pBuf, sizeof(PANEL_DEV_GROUP_HEAD_END));
	IPSSChgEndian16((short *)&BufWk.wProjectVersion);
	IPSSChgEndian16((short *)&BufWk.nBitField);
	IPSSChgEndian16((short *)&BufWk.wGroupNum);
	memcpy(pBuf, &BufWk, sizeof(PANEL_DEV_GROUP_HEAD_END));
}

void	chg_PANEL_DEV_GROUP_INFO(void *pBuf)
{
	ASSERT(pBuf != NULL);

	WORD							i = 0;
	PANEL_DEV_GROUP_INFO_RUN_END	BufWk = {0};
	memcpy(&BufWk, pBuf, sizeof(PANEL_DEV_GROUP_INFO_RUN_END));
	IPSSChgEndian16((short *)&BufWk.wGroupID);
	IPSSChgEndian16((short *)&BufWk.nBitField);
	IPSSChgEndian32((long *)&BufWk.dwCycleTime);
	IPSSChgEndianAdr(&BufWk.addrTrigger);
	IPSSChgEndianAdr(&BufWk.addrRunningSingnal);
	IPSSChgEndianAdr(&BufWk.addrErrorSingnal);
	IPSSChgEndian16((short *)&BufWk.wGroupNameNum);
	memcpy(pBuf, &BufWk, sizeof(PANEL_DEV_GROUP_INFO_RUN_END));
}

void	chg_PANEL_DEV_ITEM_HEAD(void *pBuf)
{
	ASSERT(pBuf != NULL);

	PANEL_DEV_ITEM_HEAD_END	BufWk = {0};
	memcpy( &BufWk, pBuf, sizeof(PANEL_DEV_ITEM_HEAD_END));
	IPSSChgEndian16((short *)&BufWk.wProjectVersion);
	IPSSChgEndian16((short *)&BufWk.wItemNum);
	memcpy(pBuf, &BufWk, sizeof(PANEL_DEV_ITEM_HEAD_END));
}

void	chg_PANEL_DEV_ITEM_INFO(void *pBuf)
{
	ASSERT(pBuf != NULL);

	WORD							i = 0;
	PANEL_DEV_ITEM_INFO_RUN_END		BufWk = {0};
	memcpy(&BufWk, pBuf, sizeof(PANEL_DEV_ITEM_INFO_RUN_END));
	IPSSChgEndian16((short *)&BufWk.wID);
	IPSSChgEndian16((short *)&BufWk.nBitField);
	IPSSChgEndian16((short *)&BufWk.wElementNum);
	IPSSChgEndianAdr(&BufWk.addrTransSrc);
	IPSSChgEndianAdr(&BufWk.addrTransDst);
	IPSSChgEndian16((short *)&BufWk.wCommentNum);
	memcpy(pBuf, &BufWk, sizeof(PANEL_DEV_ITEM_INFO_RUN_END));
}
