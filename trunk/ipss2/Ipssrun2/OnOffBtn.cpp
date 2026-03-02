// ============================================================================
// @(h) OnOffBtn.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート

	OnOffBtn.Cpp

*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructOnOffBtn.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
 * ON/OFFボタン拡張情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void cpy_PANEL_BUTTON1_OPTION_END( void* pTo, void* pFrom )
{
	PPANEL_BUTTON1_OPTION_END	pOS9 = ( PPANEL_BUTTON1_OPTION_END )pTo;
	char* pOrg = ( char* )pFrom;

	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wTxtIndexOn, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->wTxtIndexOff, (void *)&pOrg[6], 2 );	
	cpy_ADDRESS_NUM( &pOS9->addrTxtChangeOff, (void *)&pOrg[8] );
	cpy_ADDRESS_NUM( &pOS9->addrTxtChangeOn, (void *)&pOrg[20] );
}

void cpy_PANEL_BUTTON1_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_BUTTON1_END pOS9 = (PPANEL_BUTTON1_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wConfID, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->bColor[0], (void *)&pOrg[6], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressWrite, (void *)&pOrg[10] );
	cpy_ADDRESS_NUM( &pOS9->addressDisp, (void *)&pOrg[22] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[34] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[46] );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[58], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[62], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[114], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[118], 4 );
	memcpy( (void *)&pOS9->pCaptionOn, (void *)&pOrg[122], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlParts, (void *)&pOrg[126] );
	cpy_ADDRESS_NUM( &pOS9->addressDisp2, (void *)&pOrg[138] );
	cpy_ADDRESS_NUM( &pOS9->addressCapSel, (void *)&pOrg[150] );
	cpy_ADDRESS_NUM( &pOS9->addressCol1, (void *)&pOrg[162] );
	cpy_ADDRESS_NUM( &pOS9->addressCol2, (void *)&pOrg[174] );
	cpy_ADDRESS_NUM( &pOS9->addressCol3, (void *)&pOrg[186] );
	cpy_ADDRESS_NUM( &pOS9->addressCol4, (void *)&pOrg[198] );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[210], 66 );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[276], 3 );
	memcpy( (void *)&pOS9->bDmy, (void *)&pOrg[279], 1 );
	memcpy( (void *)&pOS9->wKey, (void *)&pOrg[280], 2 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[282], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[284] );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[296], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[298], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressCol, (void *)&pOrg[300] );
	cpy_ADDRESS_NUM( &pOS9->addressFrame, (void *)&pOrg[312] );
	for(short i=0;i<2;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[324+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[356], 2 );
	memcpy( (void *)&pOS9->wFileCount, (void *)&pOrg[358], 2 );
//	memcpy( (void *)&pOS9->pImageFile, (void *)&pOrg[360], 4 );
} /* PANEL_BUTTON1_END ( Size = 364 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_BUTTON1( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_BUTTON1);
	if(pOrg == NULL) return( -1 );
#ifdef CHK_TIM
    {
        time_t			tTime;
        u_int32			tTick;
        _os_getime( &tTime, &tTick );
        tTick &= 0x0000FFFF;
        printf( "Read OnOffBtn Data Start (%ld.%02ld)\n", tTime%100000, tTick );
    }
#endif
	if ( IPSSfread(pOrg,SZ_PANEL_BUTTON1,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}
#ifdef CHK_TIM
    {
        time_t			tTime;
        u_int32			tTick;
        _os_getime( &tTime, &tTick );
        tTick &= 0x0000FFFF;
        printf( "Read End & Change Start  (%ld.%02ld)\n", tTime%100000, tTick );
    }
#endif

	cpy_PANEL_BUTTON1_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/**
 * ON/OFFボタン拡張情報構造体の読出処理 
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
short get_PANEL_BUTTON1_OPTION( void* pTo, FILE* fp )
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

	cpy_PANEL_BUTTON1_OPTION_END( ( void* )pTo, ( void* )pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;

}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_BUTTON1( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_BUTTON1_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_BUTTON1) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( (short *)&BufWk.wConfID );
	IPSSChgEndianAdr( &BufWk.addressWrite );
	IPSSChgEndianAdr( &BufWk.addressDisp );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressCtrlParts );
	IPSSChgEndianAdr( &BufWk.addressDisp2 );
	IPSSChgEndianAdr( &BufWk.addressCapSel );
	IPSSChgEndianAdr( &BufWk.addressCol1 );
	IPSSChgEndianAdr( &BufWk.addressCol2 );
	IPSSChgEndianAdr( &BufWk.addressCol3 );
	IPSSChgEndianAdr( &BufWk.addressCol4 );
	IPSSChgEndian16( (short *)&BufWk.wKey );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndianAdr( &BufWk.addressCol );
	IPSSChgEndianAdr( &BufWk.addressFrame );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if ( BufWk.szLibName[i] == 0x0000 ) break;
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
	IPSSChgEndian16( (short *)&BufWk.wFileCount );
	memcpy( pBuf, &BufWk, sizeof(PANEL_BUTTON1) );
}

/**
 * ON/OFFボタン拡張情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void chg_PANEL_BUTTON1_OPTION( void *pBuf )
{
	PANEL_BUTTON1_OPTION_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof( PANEL_BUTTON1_OPTION ) );
	IPSSChgEndian16( ( short* )&BufWk.wStructSize );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld );
	IPSSChgEndian16( ( short* )&BufWk.wTxtIndexOn );
	IPSSChgEndian16( ( short* )&BufWk.wTxtIndexOff );
	IPSSChgEndianAdr( &BufWk.addrTxtChangeOff );
	IPSSChgEndianAdr( &BufWk.addrTxtChangeOn );
	memcpy( pBuf , &BufWk, sizeof( PANEL_BUTTON1_OPTION ) );
}
