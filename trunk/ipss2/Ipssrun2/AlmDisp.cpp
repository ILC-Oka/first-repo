// ============================================================================
// @(h) AlmDisp.cpp

/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */
#include "IPSSCommonInclude.h"
#include "StructAlmDisp.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void cpy_PANEL_ALMDISP_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_ALMDISP_END pOS9 = (PPANEL_ALMDISP_END)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addrCtrlAll, (void *)&pOrg[24] );
	cpy_ADDRESS_NUM( &pOS9->addrColor, (void *)&pOrg[36] );
	cpy_ADDRESS_NUM( &pOS9->addrBlink, (void *)&pOrg[48] );
	cpy_ADDRESS_NUM( &pOS9->addrLine, (void *)&pOrg[60] );
	cpy_ADDRESS_NUM( &pOS9->addrOnOff, (void *)&pOrg[72] );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[84], 66 );
	memcpy( (void *)&pOS9->nLangNo, (void *)&pOrg[150], 2 );
	memcpy( (void *)&pOS9->nBlink, (void *)&pOrg[152], 2 );
	memcpy( (void *)&pOS9->nPassWord, (void *)&pOrg[154], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[156], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[158], 2 );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[160], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[162], 2 );
	memcpy( (void *)&pOS9->wDateFormat, (void *)&pOrg[164], 4 );
	memcpy( (void *)&pOS9->wTimeFormat, (void *)&pOrg[168], 4 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[172], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[176], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[228], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[232], 4 );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[236], 2 );
	memcpy( (void *)&pOS9->wGroupSelect, (void *)&pOrg[238], 2 );
	memcpy( (void *)&pOS9->wFlowRange, (void *)&pOrg[240], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrFlowOn, (void *)&pOrg[242] );
	for(short i=0;i<2;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[254+(i*16)+(j*8)] );
		}
	}
} /* PANEL_ALMDISP_END ( Size = 286 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_ALMDISP( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_ALMDISP);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_ALMDISP,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_ALMDISP_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_ALMDISP( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_ALMDISP_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_ALMDISP_USER) );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndianAdr( &BufWk.addrCtrlAll );
	IPSSChgEndianAdr( &BufWk.addrColor );
	IPSSChgEndianAdr( &BufWk.addrBlink );
	IPSSChgEndianAdr( &BufWk.addrLine );
	IPSSChgEndianAdr( &BufWk.addrOnOff );
	IPSSChgEndian16( &BufWk.nLangNo );
	IPSSChgEndian16( &BufWk.nBlink );
	IPSSChgEndian16( &BufWk.nPassWord );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndian16( (short *)&BufWk.wGroupSelect );
	IPSSChgEndian16( (short *)&BufWk.wFlowRange );
	IPSSChgEndianAdr( &BufWk.addrFlowOn );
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
	memcpy( pBuf, &BufWk, sizeof(PANEL_ALMDISP_USER) );
}
