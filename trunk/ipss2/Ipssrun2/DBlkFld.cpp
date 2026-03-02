// ============================================================================
// @(h) DBlkFld.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#define PANEL_RUN
#include "DBlock.h"
#include "DBlkRun.h"
#include "StructDBlockF.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_DBLOCKF_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DBLOCKF_END pOS9 = (PPANEL_DBLOCKF_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nBlockNo, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->nBlockFieldNo, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[70], 2 );
	memcpy( (void *)&pOS9->nBackCol1, (void *)&pOrg[72], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressBackCol, (void *)&pOrg[73] );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[85], 2 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[87], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCol, (void *)&pOrg[91] );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[103], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[105] );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[117], 2 );
	memcpy( (void *)&pOS9->wMsgID, (void *)&pOrg[119], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressNotice, (void *)&pOrg[121] );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[133], 2 );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[135], 2 );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[137], 3 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[140] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[152] );
	for(short i=0;i<3;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[164+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->sUseFlag[0], (void *)&pOrg[212], 6 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[218], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[270], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[274], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlValid, (void *)&pOrg[278] );
} /* PANEL_DBLOCKF_END ( Size = 290 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_DBLOCKF( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DBFLD);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DBFLD,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DBLOCKF_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_DBLOCKF( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_DBLOCKF_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PARTS_STRUCT) );

	IPSSChgEndian16( &BufWk.nBlockNo );
	IPSSChgEndian16( &BufWk.nBlockFieldNo );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addressBackCol );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndianAdr( &BufWk.addressCol );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( (short *)&BufWk.wMsgID );
	IPSSChgEndianAdr( &BufWk.addressNotice );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	for(i=0;i<MAC_NUM;i++){
		IPSSChgEndian16( &BufWk.sUseFlag[i] );
	}
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	for(i=0;i<MAC_NUM;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32((long *)&BufWk.dMacro[i][j].ulByteSize);
		}
	}
	IPSSChgEndianAdr( &BufWk.addressCtrlValid );

	memcpy( pBuf, &BufWk, sizeof(PARTS_STRUCT) );
}
