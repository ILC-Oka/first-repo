// ============================================================================
// @(h) CmdBtn.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructCmdBtn.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static void cpy_PBC_POPUP_MENU( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_POPUP_MENU pOS9 = (PPANEL_POPUP_MENU)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szItem[0], (void *)&pOrg[0], 130 );
	memcpy( (void *)&pOS9->nPage, (void *)&pOrg[130], 2 );
} /* PANEL_POPUP_MENU ( Size = 132 ) */

static void cpy_PANEL_HCOPY( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_HCOPY pOS9 = (PPANEL_HCOPY)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->szItem[0], (void *)&pOrg[2], 130 );
	memcpy( (void *)&pOS9->nDateFormatType, (void *)&pOrg[132], 2 );
	memcpy( (void *)&pOS9->nTimeFormatType, (void *)&pOrg[134], 2 );
} /* PANEL_HCOPY ( Size = 136 ) */

static void cpy_PANEL_KEYBTN( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_KEYBTN pOS9 = (PPANEL_KEYBTN)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->wNo, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wCode, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->wStrLen, (void *)&pOrg[6], 2 );
	memcpy( (void *)&pOS9->szSendStr, (void *)&pOrg[8], 4 );
	memcpy( (void *)&pOS9->wBinLen, (void *)&pOrg[12], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressSendBin, (void *)&pOrg[14] );
} /* PANEL_KETBTN ( Size = 26 ) */

static void cpy_PANEL_MEMCPY( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_MEMCPY pOS9 = (PPANEL_MEMCPY)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wLen, (void *)&pOrg[0], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressSrc, (void *)&pOrg[2] );
	cpy_ADDRESS_NUM( &pOS9->addressDes, (void *)&pOrg[14] );
} /* PANEL_MEMCPY ( Size = 26 ) */


static void cpy_PANEL_POPUPCTRL( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_POPUPCTRL pOS9 = (PPANEL_POPUPCTRL)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wNo, (void *)&pOrg[0], 4 );
} /* PANEL_POPUPCTRL ( Size = 4 ) */


static void cpy_PANEL_VIDEO_CONTROL( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_VIDEO_CONTROL_END pOS9 = (PPANEL_VIDEO_CONTROL_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wCtrlType, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[2], 2 );	/* BitField */
	memcpy( (void *)&pOS9->nOption1, (void *)&pOrg[20], 2 );
	memcpy( (void *)&pOS9->nOption2, (void *)&pOrg[22], 2 );
} /* PANEL_VIDEO_CONTROL ( Size = 24 ) */


//////////////////////////////////////////////////////////////////////////////
void cpy_PANEL_BUTTON3_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_BUTTON3_END pOS9 = (PPANEL_BUTTON3_END)pTo;
	char *pOrg = (char *)pFrom;
	short	nAction;
	memcpy( (void *)&nAction, (void *)&pOrg[0], 2 );
	nAction &= 0x0F00;
	nAction >>= 8;
	
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wConfID, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->bColor, (void *)&pOrg[4], 1 );
	memcpy( (void *)&pOS9->zzz, (void *)&pOrg[5], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[6] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[18] );
	memcpy( (void *)&pOS9->pnlButton3Data, (void *)&pOrg[30], 2 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[32], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[36], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[88], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[92], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlParts, (void *)&pOrg[96] );
	cpy_ADDRESS_NUM( &pOS9->addressCol1, (void *)&pOrg[108] );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[120], 66 );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[186], 3 );
	memcpy( (void *)&pOS9->bDmy, (void *)&pOrg[189], 1 );
	memcpy( (void *)&pOS9->wKey, (void *)&pOrg[190], 2 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[192], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[194] );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[206], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressCol, (void *)&pOrg[208] );
	cpy_ADDRESS_NUM( &pOS9->addressFrame, (void *)&pOrg[220] );
	cpy_ADDRESS_NUM( &pOS9->addressPage, (void *)&pOrg[232] );
	cpy_ADDRESS_NUM( &pOS9->addressPageNo, (void *)&pOrg[244] );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[256], 2 );
	memcpy( (void *)&pOS9->pPopMenu, (void *)&pOrg[258], 4 );
	memcpy( (void *)&pOS9->pHcopy, (void *)&pOrg[262], 4 );

	/* NSV62:データブロック操作用設定のコピー処理追加 */
	memcpy( (void *)&pOS9->nAction2, (void *)&pOrg[331], 1 );
	if ( nAction == SPBUTTON_ACTION_KEYBUTTON ){
		memcpy( (void *)&pOS9->func.KeyBtn, (void *)&pOrg[266], 8 );
		memcpy( (void *)&pOS9->func.KeyBtn.wBinLen, (void *)&pOrg[278], 2 );
		cpy_ADDRESS_NUM( &pOS9->func.KeyBtn.addressSendBin, (void *)&pOrg[280] );
	}
	else if ( nAction == SPBUTTON_ACTION_DATATRANS ){
		memcpy( (void *)&pOS9->func.MemCpy, (void *)&pOrg[266], 2 );
		cpy_ADDRESS_NUM( &pOS9->func.MemCpy.addressSrc, (void *)&pOrg[268] );
		cpy_ADDRESS_NUM( &pOS9->func.MemCpy.addressDes, (void *)&pOrg[280] );
	}
	else if ( (nAction == SPBUTTON_ACTION_VIDEO_CAPTURE) ||
			  (nAction == SPBUTTON_ACTION_VIDEO_CONTROL) ||
			  (nAction == SPBUTTON_ACTION_VIDEO_OUTPUT)  ){
		cpy_PANEL_VIDEO_CONTROL( &pOS9->func.VideoCtrl, (void *)&pOrg[266] );
	}
	else{
		memcpy( (void *)&pOS9->func, (void *)&pOrg[266], 26 );	/* union */
	}
	for(short i=0;i<2;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[292+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->wFileCount, (void *)&pOrg[324], 2 );
	memcpy( (void *)&pOS9->bColor2, (void *)&pOrg[330], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressCol2, (void *)&pOrg[332] );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[344], 2 );
} /* PANEL_BUTTON3_END ( Size = 346 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PBC_POPMENU( void *pTo, int nCnt, FILE *fp )
{
	char	*pOrg;
	char	*pPop;					/* POPUPメニュー用ワーク 2000.11.29 */
	char	*pTowk = (char *)pTo;
	int		i;
	pOrg = (char *)calloc(1,SZ_PBC_POPMENU*nCnt);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PBC_POPMENU*nCnt,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	/* POPUPメニュー取得時にpOrgポインタが変わってfreeできない件修正 2000.11.29 */
	pPop = pOrg;
	for( i=0 ; i<nCnt ; i++ ){
		cpy_PBC_POPUP_MENU( (void *)pTowk, (void *)pPop );
		pTowk += sizeof(PANEL_POPUP_MENU);
		pPop  += SZ_PBC_POPMENU;
	}

	free( pOrg );
	return( 1 );
}

/* コマンドボタン部品のコピー */
short get_PANEL_BUTTON3( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_BUTTON3);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_BUTTON3,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_BUTTON3_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_BUTTON3( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_BUTTON3_END	BufWk;
	short	nAction;
	memcpy( &BufWk, pBuf, sizeof(PANEL_BUTTON3) );
	nAction = BufWk.nBitFld1 & 0x0F00;
	nAction >>= 8;

	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( (short *)&BufWk.wConfID );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian16( &BufWk.pnlButton3Data.nPage );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressCtrlParts );
	IPSSChgEndianAdr( &BufWk.addressCol1 );
	IPSSChgEndian16( (short *)&BufWk.wKey );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndianAdr( &BufWk.addressCol );
	IPSSChgEndianAdr( &BufWk.addressFrame );
	IPSSChgEndianAdr( &BufWk.addressPage );
	IPSSChgEndianAdr( &BufWk.addressPageNo );
	IPSSChgEndian16( &BufWk.nBitFld3 );

	if ( nAction == SPBUTTON_ACTION_KEYBUTTON ){
		IPSSChgEndian16( (short *)&BufWk.func.KeyBtn );
		IPSSChgEndian16( (short *)&BufWk.func.KeyBtn.wNo );
		IPSSChgEndian16( (short *)&BufWk.func.KeyBtn.wCode );
		IPSSChgEndian16( (short *)&BufWk.func.KeyBtn.wStrLen );
		IPSSChgEndian16( (short *)&BufWk.func.KeyBtn.wBinLen );
		IPSSChgEndianAdr( &BufWk.func.KeyBtn.addressSendBin );
	}
	else if ( nAction == SPBUTTON_ACTION_DATATRANS ){
		IPSSChgEndian16( (short *)&BufWk.func.MemCpy.wLen );
		IPSSChgEndianAdr( &BufWk.func.MemCpy.addressSrc );
		IPSSChgEndianAdr( &BufWk.func.MemCpy.addressDes );
	}
	else{
		short	*pnwk = (short *)&BufWk.func;
		for( i=0 ; i<13 ; i++ ){
			IPSSChgEndian16( &pnwk[i] );
		}
	}

	IPSSChgEndian16( (short *)&BufWk.wFileCount );
	IPSSChgEndianAdr( &BufWk.addressCol2 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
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
	memcpy( pBuf, &BufWk, sizeof(PANEL_BUTTON3) );
}


//////////////////////////////////////////////////////////////////////////////
void cpy_PANEL_BUTTON3_OPTION_END( void *pTo, void *pFrom )
{
	PPANEL_BUTTON3_OPTION_END pOS9 = (PPANEL_BUTTON3_OPTION_END)pTo;
	char *pOrg = (char *)pFrom;
	
	memcpy( (void *)&pOS9->nBitFld, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wTxtIndex, (void *)&pOrg[4], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrTxtChange, (void *)&pOrg[6] );
	
} /* PANEL_BUTTON3_OPTION_END ( Size = 18 ) */


short get_PANEL_BUTTON3_OPTION( void* pTo, FILE* fp )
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

	cpy_PANEL_BUTTON3_OPTION_END( ( void* )pTo, ( void* )pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;

}

void chg_PANEL_BUTTON3_OPTION( void *pBuf )
{
	PANEL_BUTTON3_OPTION_END	BufWk;

	memcpy( &BufWk, pBuf, sizeof(PANEL_BUTTON3_OPTION_END) );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld );
	IPSSChgEndian16( ( short* )&BufWk.wTxtIndex );
	IPSSChgEndianAdr( &BufWk.addrTxtChange );
	memcpy( pBuf, &BufWk, sizeof(PANEL_BUTTON3_OPTION_END) );
}
