// ============================================================================
// @(h) LGraph.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#define LGRAPH_RUN
#include "StructLGraph.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PARTS_LGLINE_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPARTS_LGLINE_END pOS9 = (PPARTS_LGLINE_END)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressStart, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[12], 2 );	/* BitField */
	cpy_ADDRESS_NUM( &pOS9->addressMin, (void *)&pOrg[14] );
	cpy_ADDRESS_NUM( &pOS9->addressMax, (void *)&pOrg[26] );
	memcpy( (void *)&pOS9->nNormalCol, (void *)&pOrg[38], 1 );
	memcpy( (void *)&pOS9->nOutCol, (void *)&pOrg[39], 1 );
	memcpy( (void *)&pOS9->nOffset, (void *)&pOrg[40], 2 );
	memcpy( (void *)&pOS9->nMarkerCol, (void *)&pOrg[42], 2 );
	memcpy( (void *)&pOS9->nMarkerSize, (void *)&pOrg[44], 2 );
} /* PARTS_LGLINE ( Size = 46 ) */


void cpy_PARTS_LGGRAD( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPARTS_LGGRAD_END pOS9 = (PPARTS_LGGRAD_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->wDivision, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wWidth, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->nCol, (void *)&pOrg[6], 1 );
	memcpy( (void *)&pOS9->bDrawLine, (void *)&pOrg[8], 2 );
} /* PARTS_LGGRAD ( Size = 10 ) */


void cpy_PANEL_LGRAPH_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_LGRAPH_END pOS9 = (PPANEL_LGRAPH_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );
	for( short i=0 ; i<2 ; i++ ){
		cpy_PARTS_LGGRAD( &pOS9->lggrad[i], (void *)&pOrg[2+(i*10)] );
	}
	cpy_ADDRESS_NUM( &pOS9->addressRefresh, (void *)&pOrg[22] );
	cpy_ADDRESS_NUM( &pOS9->addressRefreshCnt, (void *)&pOrg[34] );
	memcpy( (void *)&pOS9->wLineCnt, (void *)&pOrg[46], 2 );
/*
	cpy_PARTS_LGLINE( &pOS9->plgline, (void *)&pOrg[48] );
*/
	cpy_ADDRESS_NUM( &pOS9->addrVisible, (void *)&pOrg[52] );
	memcpy( (void *)&pOS9->wMonitor, (void *)&pOrg[64], 2 );
	memcpy( (void *)&pOS9->wNumType, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->nScrollValue, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->nScrollRange, (void *)&pOrg[70], 2 );
	memcpy( (void *)&pOS9->nWidthSize, (void *)&pOrg[72], 2 );
	memcpy( (void *)&pOS9->nHeightSize, (void *)&pOrg[74], 2 );
	memcpy( (void *)&pOS9->wReserve, (void *)&pOrg[76], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[78], 2 );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[80], 66 );
	memcpy( (void *)&pOS9->nBackCol, (void *)&pOrg[146], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressBackCol, (void *)&pOrg[148] );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[160], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[162] );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[174], 3 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[178] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[190] );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[202], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[254], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[258], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressOutline, (void *)&pOrg[262] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlValid, (void *)&pOrg[274] );
} /* PANEL_LGRAPH_END ( Size = 286 ) */

/**
 * cpy_PANEL_LGRAPH_OPTION \n
 * 折れ線グラフ部品拡張情報コピー処理 \n
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pSrc \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
void cpy_PANEL_LGRAPH_OPTION( void* pTo, void* pFrom )
{
	ASSERT(pTo != NULL);

	PPARTS_LGRAPH_OPTION_END pOS9 = (PPARTS_LGRAPH_OPTION_END)pTo;
	char *pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nGroup, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->nLineTypeX, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->nLineTypeY, (void *)&pOrg[6], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrGrabIndirectX, (void *)&pOrg[8] );
	cpy_ADDRESS_NUM( &pOS9->addrGrabIndirectY, (void *)&pOrg[20] );
	cpy_ADDRESS_NUM( &pOS9->addrTopPosition, (void *)&pOrg[32] );
} /* PARTS_LGRAPH_OPTION ( Size = 44 ) */

/**
 * cpy_PARTS_LGLINE_OPTION \n
 * 線張情報コピー処理 \n
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pSrc \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
void cpy_PARTS_LGLINE_OPTION( void* pTo, void* pFrom )
{
	ASSERT(pTo != NULL);

	PPARTS_LGLINE_OPTION_END pOS9 = (PPARTS_LGLINE_OPTION_END)pTo;
	char *pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->nNormalColHistory, (void *)&pOrg[4], 1 );
	memcpy( (void *)&pOS9->nOutColHistory, (void *)&pOrg[5], 1 );
	cpy_ADDRESS_NUM( &pOS9->addrIndirectOverlap, (void *)&pOrg[6] );
	cpy_ADDRESS_NUM( &pOS9->addrIndirectDisp, (void *)&pOrg[18] );
} /* PARTS_LGLINE_OPTION ( Size = 30 ) */

/**
 * cpy_PANEL_SAVEGRAPH_HEAD \n
 * 折れ線グラフグループヘッダ情報コピー処理 \n
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pSrc \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
void cpy_PANEL_SAVEGRAPH_HEAD( void* pTo, void* pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_SAVEGRAPH_HEAD_END pOS9 = (PPANEL_SAVEGRAPH_HEAD_END)pTo;
	char *pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wNum, (void *)&pOrg[2], 2 );	
} /* PANEL_SAVEGRAPH_HEAD ( Size = 4 ) */

/**
 * cpy_PANEL_SAVEGRAPH_GROUP \n
 * 折れ線グラフグループ情報コピー処理 \n
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pSrc \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
void cpy_PANEL_SAVEGRAPH_GROUP( void* pTo, void* pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_SAVEGRAPH_GROUP_END pOS9 = (PPANEL_SAVEGRAPH_GROUP_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szGroupName[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->wLineCnt, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->wMonitor, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->lHistory, (void *)&pOrg[70], 4 );
	memcpy( (void *)&pOS9->wNumType, (void *)&pOrg[74], 2 );
	memcpy( (void *)&pOS9->wNum, (void *)&pOrg[76], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[78], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrTrigger, (void *)&pOrg[80] );
	cpy_ADDRESS_NUM( &pOS9->addrComplete, (void *)&pOrg[92] );
	cpy_ADDRESS_NUM( &pOS9->addrClearHistory, (void *)&pOrg[104] );

} /* PANEL_SAVEGRAPH_GROUP ( Size = 116 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PARTS_LGLINE( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PARTS_LGLINE);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PARTS_LGLINE,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PARTS_LGLINE_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

short get_PANEL_LGRAPH( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_LGRAPH);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_LGRAPH,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_LGRAPH_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/**
 * get_PANEL_LGRAPH_OPTION \n
 * 折れ線グラフ部品拡張情報読出し処理 \n
 * @param	void*	pTo \n
 *				O : 読み出した情報 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ確保失敗 \n
 *				-2: ファイル操作失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
short get_PANEL_LGRAPH_OPTION( void* pTo, FILE* fp )
{
	short nSize;
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_LGRAPH_OPTION);
	if(pOrg == NULL) return( -1 );

	/* まず、拡張構造体のサイズを読み出す */
	if ( IPSSfread_sh(&nSize,2,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( &nSize );
#endif
	nSize -= 2;
	if ( IPSSfread_sh(&pOrg[2],nSize,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_LGRAPH_OPTION( (void *)pTo, (void *)pOrg );

	free( pOrg );

	return( 1 );
}

/**
 * get_PARTS_LGLINE_OPTION \n
 * 線拡張情報読出し処理 \n
 * @param	void*	pTo \n
 *				O : 読み出した情報 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ確保失敗 \n
 *				-2: ファイル操作失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
short get_PARTS_LGLINE_OPTION( void* pTo, FILE* fp )
{
	short nSize;
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PARTS_LGLINE_OPTION);
	if(pOrg == NULL) return( -1 );

	/* まず、拡張構造体のサイズを読み出す */
	if ( IPSSfread_sh(&nSize,2,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( &nSize );
#endif
	nSize -= 2;
	if ( IPSSfread_sh(&pOrg[2],nSize,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PARTS_LGLINE_OPTION( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );

}

/**
 * get_PANEL_SAVEGRAPH_HEAD \n
 * 折れ線グラフグループヘッダ情報読出し処理 \n
 * @param	void*	pTo \n
 *				O : 読み出した情報 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ確保失敗 \n
 *				-2: ファイル操作失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
short get_PANEL_SAVEGRAPH_HEAD( void* pTo, FILE* fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_SAVEGRAPH_HEAD);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_SAVEGRAPH_HEAD,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_SAVEGRAPH_HEAD( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/**
 * get_PANEL_SAVEGRAPH_GROUP \n
 * 折れ線グラフグループ情報読出し処理 \n
 * @param	void*	pTo \n
 *				O : 読み出した情報 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ確保失敗 \n
 *				-2: ファイル操作失敗 \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
short get_PANEL_SAVEGRAPH_GROUP( void* pTo, FILE* fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_SAVEGRAPH_GROUP);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_SAVEGRAPH_GROUP,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_SAVEGRAPH_GROUP( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PARTS_LGLINE( void *pBuf )
{
	ASSERT(pBuf != NULL);

	PARTS_LGLINE_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PARTS_LGLINE) );
	IPSSChgEndianAdr( &BufWk.addressStart );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addressMin );
	IPSSChgEndianAdr( &BufWk.addressMax );
	IPSSChgEndian16( (short *)&BufWk.nOffset );
	IPSSChgEndian16( (short *)&BufWk.nMarkerCol );
	IPSSChgEndian16( (short *)&BufWk.nMarkerSize );
	memcpy( pBuf, &BufWk, sizeof(PARTS_LGLINE) );
}

void chg_PANEL_LGRAPH( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_LGRAPH_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PARTS_STRUCT) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	for( i=0 ; i<2 ; i++ ){
		IPSSChgEndian16( &BufWk.lggrad[i].nBitFld1 );
		IPSSChgEndian16( (short *)&BufWk.lggrad[i].wDivision );
		IPSSChgEndian16( (short *)&BufWk.lggrad[i].wWidth );
		IPSSChgEndian16( (short *)&BufWk.lggrad[i].bDrawLine );
	}
	IPSSChgEndianAdr( &BufWk.addressRefresh );
	IPSSChgEndianAdr( &BufWk.addressRefreshCnt );
	IPSSChgEndian16( (short *)&BufWk.wLineCnt );
	IPSSChgEndianAdr( &BufWk.addrVisible );
	IPSSChgEndian16( (short *)&BufWk.wMonitor );
	IPSSChgEndian16( (short *)&BufWk.wNumType );
	IPSSChgEndian16( (short *)&BufWk.nScrollValue );
	IPSSChgEndian16( (short *)&BufWk.nScrollRange );
	IPSSChgEndian16( (short *)&BufWk.nWidthSize );
	IPSSChgEndian16( (short *)&BufWk.nHeightSize );
	IPSSChgEndian16( (short *)&BufWk.wReserve );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndianAdr( &BufWk.addressBackCol );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressOutline );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	IPSSChgEndianAdr( &BufWk.addressCtrlValid );
	memcpy( pBuf, &BufWk, sizeof(PARTS_STRUCT) );
}

/**
 * chg_PANEL_LGRAPH_OPTION \n
 * 折れ線グラフ部品拡張情報エンディアン変換処理 \n
 * @param	void*	pBuf \n
 *				I/O : データ \n
 * @rerurn	NONE \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 * 
 */
void chg_PANEL_LGRAPH_OPTION( void* pBuf )
{
	PARTS_LGRAPH_OPTION_END	BufWk;

	memcpy( &BufWk, pBuf, sizeof(PARTS_LGRAPH_OPTION_END) );
	/* wStructSize : ｻｲｽﾞはｴﾝﾃﾞｨｱﾝ変換済み */
	IPSSChgEndian16( (short *)&BufWk.nGroup );
	IPSSChgEndian16( (short *)&BufWk.nLineTypeX );
	IPSSChgEndian16( (short *)&BufWk.nLineTypeY );
	IPSSChgEndianAdr( &BufWk.addrGrabIndirectX );
	IPSSChgEndianAdr( &BufWk.addrGrabIndirectY );
	IPSSChgEndianAdr( &BufWk.addrTopPosition );	
	memcpy( pBuf, &BufWk, sizeof(PARTS_LGRAPH_OPTION_END) );
}

/**
 * chg_PARTS_LGLINE_OPTION \n
 * 線拡張情報エンディアン変換処理 \n
 * @param	void*	pBuf \n
 *				I/O : データ \n
 * @rerurn	NONE \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 * 
 */
void chg_PARTS_LGLINE_OPTION( void* pBuf )
{
	PARTS_LGLINE_OPTION_END	BufWk;

	memcpy( &BufWk, pBuf, sizeof(PARTS_LGLINE_OPTION_END) );
	/* wStructSize : ｻｲｽﾞはｴﾝﾃﾞｨｱﾝ変換済み */
	IPSSChgEndian16( (short *)&BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addrIndirectOverlap );
	IPSSChgEndianAdr( &BufWk.addrIndirectDisp );	
	memcpy( pBuf, &BufWk, sizeof(PARTS_LGLINE_OPTION_END) );
}

/**
 * chg_PANEL_SAVEGRAPH_HEAD \n
 * 折れ線グラフグループヘッダ情報情報エンディアン変換処理 \n
 * @param	void*	pBuf \n
 *				I/O : データ \n
 * @rerurn	NONE \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 * 
 */
void chg_PANEL_SAVEGRAPH_HEAD( void* pBuf )
{
	PANEL_SAVEGRAPH_HEAD_END	BufWk;

	memcpy( &BufWk, pBuf, sizeof(PANEL_SAVEGRAPH_HEAD_END) );	
	IPSSChgEndian16( (short *)&BufWk.wVersion );
	IPSSChgEndian16( (short *)&BufWk.wNum );	
	memcpy( pBuf, &BufWk, sizeof(PANEL_SAVEGRAPH_HEAD_END) );
}

/**
 * chg_PANEL_SAVEGRAPH_GROUP \n
 * 折れ線グラフグループ情報情報エンディアン変換処理 \n
 * @param	void*	pBuf \n
 *				I/O : データ \n
 * @rerurn	NONE \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 * 
 */
void chg_PANEL_SAVEGRAPH_GROUP( void* pBuf )
{
	PANEL_SAVEGRAPH_GROUP_END	BufWk;

	memcpy( &BufWk, pBuf, sizeof(PANEL_SAVEGRAPH_GROUP_END) );	
	for( short i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szGroupName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szGroupName[i] );
	}
	IPSSChgEndian16( (short *)&BufWk.wLineCnt );
	IPSSChgEndian16( (short *)&BufWk.wMonitor );
	IPSSChgEndian32( (long *)&BufWk.lHistory );
	IPSSChgEndian16( (short *)&BufWk.wNumType );
	IPSSChgEndian16( (short *)&BufWk.wNum );
	IPSSChgEndian16( (short *)&BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addrTrigger );
	IPSSChgEndianAdr( &BufWk.addrComplete );
	IPSSChgEndianAdr( &BufWk.addrClearHistory );	
	memcpy( pBuf, &BufWk, sizeof(PANEL_SAVEGRAPH_GROUP_END) );	

}

