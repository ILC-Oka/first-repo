// ============================================================================
// @(h) WordBtn.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructWordBtn.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


static void cpy_PBW_POPUP_MENU( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_POPUP_MENU pOS9 = (PPANEL_POPUP_MENU)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szItem[0], (void *)&pOrg[0], 130 );
	cpy_NUM_NUM( &pOS9->nVal, (void *)&pOrg[130] );
} /* PANEL_POPUP_MENU ( Size = 140 ) */

/**
 * ワードボタン拡張情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void cpy_PANEL_BUTTON2_OPTION_END( void* pTo, void* pFrom )
{
	PPANEL_BUTTON2_OPTION_END	pOS9 = ( PPANEL_BUTTON2_OPTION_END )pTo;
	char* pOrg = ( char* )pFrom;

	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wTxtIndex, (void *)&pOrg[4], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrTxtChange, (void *)&pOrg[6] );
}

void cpy_PANEL_BUTTON2_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_BUTTON2_END pOS9 = (PPANEL_BUTTON2_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wConfID, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->bColor[0], (void *)&pOrg[6], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressWrite, (void *)&pOrg[10] );
	cpy_ADDRESS_NUM( &pOS9->addressVal, (void *)&pOrg[22] );
	cpy_ADDRESS_NUM( &pOS9->addressUVal, (void *)&pOrg[34] );
	cpy_ADDRESS_NUM( &pOS9->addressLVal, (void *)&pOrg[46] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[58] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[70] );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[82], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[86], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[138], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[142], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlParts, (void *)&pOrg[146] );
	cpy_ADDRESS_NUM( &pOS9->addressCol1, (void *)&pOrg[158] );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[170], 66 );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[236], 3 );
	memcpy( (void *)&pOS9->bDmy, (void *)&pOrg[239], 1 );
	memcpy( (void *)&pOS9->wKey, (void *)&pOrg[240], 2 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[242], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[244] );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[256], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[258], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressCol, (void *)&pOrg[260] );
	cpy_ADDRESS_NUM( &pOS9->addressFrame, (void *)&pOrg[272] );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[284], 2 );
	memcpy( (void *)&pOS9->pPopMenu, (void *)&pOrg[286], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressNotice, (void *)&pOrg[290] );
	for(short i=0;i<2;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[302+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->nBitFld6, (void *)&pOrg[334], 2 );
	memcpy( (void *)&pOS9->wFileCount, (void *)&pOrg[336], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressCol2, (void *)&pOrg[342] );
} /* PANEL_BUTTON2_END ( Size = 354 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PBW_POPMENU( void *pTo, int nCnt, FILE *fp )
{
	char	*pOrg;
	char	*pPop;					/* POPUPメニュー用ワーク 2000.11.29 */
	char	*pTowk = (char *)pTo;
	int		i;
	pOrg = (char *)calloc(1,(SZ_PBW_POPMENU*nCnt));
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PBW_POPMENU*nCnt,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	/* POPUPメニュー取得時にpOrgポインタが変わってfreeできない件修正 2000.11.29 */
	pPop = pOrg;
	for( i=0 ; i<nCnt ; i++ ){
		cpy_PBW_POPUP_MENU( (void *)pTowk, (void *)pPop );
		pTowk += sizeof(PANEL_POPUP_MENU);
		pPop  += SZ_PBW_POPMENU;
	}

	free( pOrg );
	return( 1 );
}

/**
 * ワードボタン拡張情報構造体の読出処理 
 * @param	void*	pTo \n
 *				O : 読み込み先 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ不足 \n
 *				-2: 読出失敗 \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
short get_PANEL_BUTTON2_OPTION( void* pTo, FILE* fp )
{
	char *pOrg = NULL;
	WORD wBuf = 0;
	WORD wStructSize = 0;

	if( IPSSfread( &wBuf, sizeof( WORD ), 1, fp ) != 1 ){
		return -2;
	}
	wStructSize = wBuf;
	IPSSChgEndian16( ( short* )&wStructSize );
	pOrg = ( char* )calloc( 1, wStructSize );
	if( pOrg == NULL ){
		return -1;
	}

	memcpy( pOrg, &wBuf, sizeof( WORD ) );
	if( IPSSfread( &pOrg[sizeof( WORD )], wStructSize - sizeof( WORD ), 1, fp ) != 1 ){
		free( pOrg );
		return -2;
	}

	cpy_PANEL_BUTTON2_OPTION_END( ( void* )pTo, ( void* )pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;

}

short get_PANEL_BUTTON2( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_BUTTON2);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_BUTTON2,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_BUTTON2_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_BUTTON2( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_BUTTON2_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_BUTTON2) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( (short *)&BufWk.wConfID );
	IPSSChgEndianAdr( &BufWk.addressWrite );
	IPSSChgEndianAdr( &BufWk.addressVal );
	IPSSChgEndianAdr( &BufWk.addressUVal );
	IPSSChgEndianAdr( &BufWk.addressLVal );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressCtrlParts );
	IPSSChgEndianAdr( &BufWk.addressCol1 );
	IPSSChgEndian16( (short *)&BufWk.wKey );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndianAdr( &BufWk.addressCol );
	IPSSChgEndianAdr( &BufWk.addressFrame );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndianAdr( &BufWk.addressNotice );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	for(i=0;i<2;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32((long *)&BufWk.dMacro[i][j].ulByteSize);
		}
	}
	IPSSChgEndian16( &BufWk.nBitFld6 );
	IPSSChgEndian16( (short *)&BufWk.wFileCount );
	IPSSChgEndianAdr( &BufWk.addressCol2 );
	memcpy( pBuf, &BufWk, sizeof(PANEL_BUTTON2) );
}

/**
 * ワードボタン拡張情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void chg_PANEL_BUTTON2_OPTION( void *pBuf )
{
	PANEL_BUTTON2_OPTION_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_BUTTON2_OPTION) );
	IPSSChgEndian16( ( short* )&BufWk.wStructSize );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld );
	IPSSChgEndian16( ( short* )&BufWk.wTxtIndex );	
	IPSSChgEndianAdr( &BufWk.addrTxtChange );
	memcpy( pBuf, &BufWk, sizeof(PANEL_BUTTON2_OPTION) );
}
