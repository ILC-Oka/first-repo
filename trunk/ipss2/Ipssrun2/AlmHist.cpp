// ============================================================================
// @(h) AlmHist.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructAlmHist.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_ALARM_SORT( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PALARM_SORT pOS9 = (PALARM_SORT)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nIndex, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->fTime, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->lData, (void *)&pOrg[6], 4 );
} /* ALARM_SORT ( Size = 10 ) */

void cpy_PANEL_ALMHIST_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_ALMHIST_END pOS9 = (PPANEL_ALMHIST_END)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addrCtrlAll, (void *)&pOrg[24] );
	cpy_ADDRESS_NUM( &pOS9->addrWrite, (void *)&pOrg[36] );
	cpy_ADDRESS_NUM( &pOS9->addrColor, (void *)&pOrg[48] );
	cpy_ADDRESS_NUM( &pOS9->addrBlink, (void *)&pOrg[60] );
	cpy_ADDRESS_NUM( &pOS9->addrLine, (void *)&pOrg[72] );
	cpy_ADDRESS_NUM( &pOS9->addrOnOff, (void *)&pOrg[84] );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[96], 66 );
	memcpy( (void *)&pOS9->nBlink, (void *)&pOrg[162], 2 );
	memcpy( (void *)&pOS9->nPassWord, (void *)&pOrg[164], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[166], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[168], 2 );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[170], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[172], 2 );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[174], 2 );
	memcpy( (void *)&pOS9->nBitFld6, (void *)&pOrg[176], 2 );
	memcpy( (void *)&pOS9->nBitFld7, (void *)&pOrg[178], 2 );
	memcpy( (void *)&pOS9->nScrollRange, (void *)&pOrg[180], 2 );
	memcpy( (void *)&pOS9->nBitFld8, (void *)&pOrg[182], 2 );
	memcpy( (void *)&pOS9->wDateFormat, (void *)&pOrg[184], 4 );
	memcpy( (void *)&pOS9->wTimeFormat, (void *)&pOrg[188], 4 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[192], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[196], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[248], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[252], 4 );
	memcpy( (void *)&pOS9->nBitFld9, (void *)&pOrg[256], 2 );
	memcpy( (void *)&pOS9->nBitFld10, (void *)&pOrg[258], 2 );
	memcpy( (void *)&pOS9->nBitFld11, (void *)&pOrg[260], 2 );
	memcpy( (void *)&pOS9->nBitFld12, (void *)&pOrg[262], 2 );
	memcpy( (void *)&pOS9->wGroupSelect, (void *)&pOrg[264], 2 );
	memcpy( (void *)&pOS9->bStatusCol[0], (void *)&pOrg[266], 4 );
	for(short i=0;i<2;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[270+(i*16)+(j*8)] );
		}
	}
} /* PANEL_ALMHIST_END ( Size = 302 ) */

/**
 * ƒAƒ‰[ƒ€^ƒCƒxƒ“ƒgƒTƒ}ƒŠE—š—ð•”•iŠg’£î•ñ\‘¢‘Ì‚ÌƒRƒs[ˆ— 
 * @param	void*	pTo \n
 *				O : ƒRƒs[æ \n
 * @param	void*	pFrom \n
 *				I : ƒRƒs[Œ³ \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] V‹Kì¬ \n
 */
void cpy_PANEL_ALMHIST_OPTION_END( void *pTo, void *pFrom )
{
	PPANEL_ALMHIST_OPTION_END pOS9 = ( PPANEL_ALMHIST_OPTION_END )pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wHScrollValue, (void *)&pOrg[4], 2 );	
} /* PANEL_ALMHIST_OPTION_END ( Size = 6 ) */

/*********************************************************************/
/* ‚r‚g|‚S—p\‘¢‘Ì‚É‡‚í‚¹‚ÄŽæo‚µ */
short get_PANEL_ALMHIST( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_ALMHIST);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_ALMHIST,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_ALMHIST_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/**
 * ƒAƒ‰[ƒ€^ƒCƒxƒ“ƒgƒTƒ}ƒŠE—š—ð•”•iŠg’£î•ñ\‘¢‘Ì‚Ì“Çoˆ— 
 * @param	void*	pTo \n
 *				O : “Ç‚Ýž‚Ýæ \n
 * @param	FILE*	fp \n
 *				I : ƒtƒ@ƒCƒ‹ƒ|ƒCƒ“ƒ^ \n
 * @return	short \n
 *				1 : ³íI—¹ \n
 *				-1: ƒƒ‚ƒŠ•s‘« \n
 *				-2: “ÇoŽ¸”s \n
 * @todo1.	2007.01.16 [NSV700] V‹Kì¬ \n
 */
short get_PANEL_ALMHIST_OPTION( void* pTo, FILE* fp )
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

	cpy_PANEL_ALMHIST_OPTION_END( ( void* )pTo, ( void* )pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;

}


/*********************************************************************/
/* ƒGƒ“ƒfƒBƒAƒ“•ÏŠ· */
void chg_PANEL_ALMHIST( void *pBuf )
{
	ASSERT(pBuf != NULL);
	
	short	i;
	short	j;
	PANEL_ALMHIST_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_ALMHIST) );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndianAdr( &BufWk.addrCtrlAll );
	IPSSChgEndianAdr( &BufWk.addrWrite );
	IPSSChgEndianAdr( &BufWk.addrColor );
	IPSSChgEndianAdr( &BufWk.addrBlink );
	IPSSChgEndianAdr( &BufWk.addrLine );
	IPSSChgEndianAdr( &BufWk.addrOnOff );
	IPSSChgEndian16( &BufWk.nBlink );
	IPSSChgEndian16( &BufWk.nPassWord );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndian16( &BufWk.nBitFld6 );
	IPSSChgEndian16( &BufWk.nBitFld7 );
	IPSSChgEndian16( &BufWk.nScrollRange );
	IPSSChgEndian16( &BufWk.nBitFld8 );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndian16( &BufWk.nBitFld9 );
	IPSSChgEndian16( &BufWk.nBitFld10 );
	IPSSChgEndian16( &BufWk.nBitFld11 );
	IPSSChgEndian16( &BufWk.nBitFld12 );
	IPSSChgEndian16( (short *)&BufWk.wGroupSelect );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	for(i=0;i<2;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32( (long *)&BufWk.dMacro[i][j].ulByteSize );
		}
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_ALMHIST) );
}

/**
 * ƒAƒ‰[ƒ€^ƒCƒxƒ“ƒgƒTƒ}ƒŠE—š—ð•”•iŠg’£î•ñ\‘¢‘Ì‚ÌƒGƒ“ƒfƒBƒAƒ“•ÏŠ·ˆ— 
 * @param	void*	pBuf \n
 *				I/O : •ÏŠ·‘ÎÛ \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] V‹Kì¬ \n
 */
void chg_PANEL_ALMHIST_OPTION( void *pBuf )
{
	PANEL_ALMHIST_OPTION_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_ALMHIST_OPTION) );
	IPSSChgEndian16( ( short* )&BufWk.wStructSize );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld );
	IPSSChgEndian16( ( short* )&BufWk.wHScrollValue );
	memcpy( pBuf, &BufWk,  sizeof(PANEL_ALMHIST_OPTION) );
}
