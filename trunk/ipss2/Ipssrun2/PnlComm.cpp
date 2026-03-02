// ============================================================================
// @(h) PnlComm.cpp 		ver 01.01 ( 2000.09.09 清水　剛 )
// @(h) PnlComm.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート

	PnlComm.cpp ( from PnlComm.h )

*/

// 2000.09.09	言語番号表示は仕様より削除
/////////////////////////////////////////////////////////////////////////////

/* XXX */

#include "IPSSCommonInclude.h"
#include "EndChg.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void cpy_TIMESTAMP( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	TIMESTAMP *pOS9 = (TIMESTAMP *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->time, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->tick, (void *)&pOrg[4], 4 );
} /* TIMESTAMP ( Size = 8 ) */


void cpy_LOCAL_DEVICE_LIST( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PLOCAL_DEVICE_LIST pOS9 = (PLOCAL_DEVICE_LIST)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->sCmID, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->szCMDLL[0], (void *)&pOrg[2], 26 );
	memcpy( (void *)&pOS9->bDllArg[0], (void *)&pOrg[28], 24 );
} /* LOCAL_DEVICE_LIST ( Size = 52 ) */


void cpy_LOCAL_DEVICE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PLOCAL_DEVICE_END pOS9 = (PLOCAL_DEVICE_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->wNetwork, (void *)&pOrg[2], 2 );	/* BitField */
	memcpy( (void *)&pOS9->wStation, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->lAddress, (void *)&pOrg[6], 4 );
} /* LOCAL_DEVICE ( Size = 10 ) */


void cpy_BIT_CW( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PBIT_CW pOS9 = (PBIT_CW)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->lCW, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->wBit, (void *)&pOrg[4], 2 );
} /* BIT_CW ( Size = 6 ) */


void cpy_CB_INDEX( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PCB_INDEX pOS9 = (PCB_INDEX)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->lCB, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->nIndex, (void *)&pOrg[4], 1 );
} /* CB_INDEX ( Size = 6 ) */


void cpy_CW_INDEX( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PCW_INDEX pOS9 = (PCW_INDEX)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->lCW, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->nIndex, (void *)&pOrg[4], 1 );
} /* CW_INDEX ( Size = 6 ) */


void cpy_BIT_CW_INDEX( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PBIT_CW_INDEX pOS9 = (PBIT_CW_INDEX)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->lCW, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->wBit, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->nIndex, (void *)&pOrg[6], 1 );
} /* BIT_CW_INDEX ( Size = 8 ) */


void cpy_ADDR_NET_VLINKS( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PADDR_NET_VLINKS pOS9 = (PADDR_NET_VLINKS)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nHostID, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->lNum, (void *)&pOrg[2], 4 );
} /* ADDR_NET_VLINKS ( Size = 6 ) */


void cpy_ADDRESS_NUM_FILE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PADDRESS_NUM_FILE pOS9 = (PADDRESS_NUM_FILE)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	switch( pOS9->nType ){
	case TYPE_LOCAL  :
	case TYPE_LOCALL :
	case TYPE_LOCALLL:
	case TYPE_TAGDEVICE:
	case TYPE_TAGDEVICE_BOOL:
	case TYPE_TAGDEVICE_BYTE:
	case TYPE_TAGDEVICE_WORD:
	case TYPE_TAGDEVICE_LONG:
	case TYPE_TAGDEVICE_LONGLONG:
		cpy_LOCAL_DEVICE( (void *)&pOS9->data, (void *)&pOrg[2] );
		break;
	default :
		memcpy( (void *)&pOS9->data, (void *)&pOrg[2], 26 );	/* union */
		break;
	}
} /* ADDRESS_NUM_FILE ( Size = 28 ) */


void cpy_NUM_NUM( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PNUM_NUM pOS9 = (PNUM_NUM)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->data, (void *)&pOrg[2], 8 );	/* union */
} /* NUM_NUM ( Size = 10 ) */


void cpy_NUM_NUM_RUN( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PNUM_NUM_RUN pOS9 = (PNUM_NUM_RUN)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->data, (void *)&pOrg[2], 8 );	/* union */
	memcpy( (void *)&pOS9->wLocalNum, (void *)&pOrg[10], 2 );
} /* NUM_NUM_RUN ( Size = 12 ) */


void cpy_ADDRESS_NUM( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PADDRESS_NUM pOS9 = (PADDRESS_NUM)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	switch( pOS9->nType ){
	case TYPE_LOCAL  :
	case TYPE_LOCALL :
	case TYPE_LOCALLL:
	case TYPE_TAGDEVICE:
	case TYPE_TAGDEVICE_BOOL:
	case TYPE_TAGDEVICE_BYTE:
	case TYPE_TAGDEVICE_WORD:
	case TYPE_TAGDEVICE_LONG:
	case TYPE_TAGDEVICE_LONGLONG:
		cpy_LOCAL_DEVICE( (void *)&pOS9->data, (void *)&pOrg[2] );
		break;
	default :
		memcpy( (void *)&pOS9->data, (void *)&pOrg[2], 10 );	/* union */
		break;
	}

} /* ADDRESS_NUM ( Size = 12 ) */


void cpy_PANEL_BLINK( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_BLINK_END pOS9 = (PPANEL_BLINK_END)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[12], 2 );
	memcpy( (void *)&pOS9->wType, (void *)&pOrg[14], 2 );
} /* PANEL_BLINK ( Size = 16 ) */


void cpy_PANEL_FONT( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_FONT pOS9 = (PPANEL_FONT)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szFontName[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nFontPoint, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->wFontStyle, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->bFontColor, (void *)&pOrg[70], 1 );
} /* PANEL_FONT ( Size = 72 ) */


void cpy_PANEL_CAPTION1( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_CAPTION1_END pOS9 = (PPANEL_CAPTION1_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nStrlen, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->pszCaption, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[6], 2 );	/* BitField */
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[8], 2 );	/* BitField */
	cpy_PANEL_FONT( &pOS9->font, (void *)&pOrg[10] );
} /* PANEL_CAPTION1 ( Size = 82 ) */

short get_PANEL_CAPTION1( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_CAPTION1);
	if(pOrg == NULL) return(-1);
	if(IPSSfread_sh(pOrg,SZ_PANEL_CAPTION1,1,fp) != 1){
		free( pOrg );
		return( -2 );
	}

	cpy_PANEL_CAPTION1( pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}


void cpy_PANEL_CAPTION2( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_CAPTION2_END pOS9 = (PPANEL_CAPTION2_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[2], 2 );	/* BitField */
	cpy_PANEL_FONT( &pOS9->font, (void *)&pOrg[4] );
} /* PANEL_CAPTION2 ( Size = 76 ) */

short get_PANEL_CAPTION2( void *pTo, int nCnt, FILE *fp )
{
	int					i;
	char				*pOrg;
	PPANEL_CAPTION2_END	pCap = (PPANEL_CAPTION2_END)pTo;
	pOrg = (char *)calloc(1,(SZ_PANEL_CAPTION2*nCnt));
	if(pOrg == NULL) return(-1);
	if(IPSSfread_sh(pOrg,SZ_PANEL_CAPTION2*nCnt,1,fp) != 1){
		free( pOrg );
		return( -2 );
	}

	for( i=0 ; i<nCnt ; i++ ){
		cpy_PANEL_CAPTION2( (void *)&pCap[i], (void *)&pOrg[i*SZ_PANEL_CAPTION2] );
	}

	free( pOrg );
	return( 1 );
}


void cpy_PANEL_CAPTION3( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_CAPTION3_END pOS9 = (PPANEL_CAPTION3_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nFormatType, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[2], 2 );	/* BitField */
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[4], 2 );	/* BitField */
	cpy_PANEL_FONT( &pOS9->font, (void *)&pOrg[6] );
} /* PANEL_CAPTION3 ( Size = 78 ) */

short get_PANEL_CAPTION3( void *pTo, int nCnt, FILE *fp )
{
	int					i;
	char				*pOrg;
	PPANEL_CAPTION3_END	pCap = (PPANEL_CAPTION3_END)pTo;
	pOrg = (char *)calloc(1,(SZ_PANEL_CAPTION3*nCnt));
	if(pOrg == NULL) return(-1);
	if(IPSSfread_sh(pOrg,SZ_PANEL_CAPTION3*nCnt,1,fp) != 1){
		free( pOrg );
		return( -2 );
	}

	for( i=0 ; i<nCnt ; i++ ){
		cpy_PANEL_CAPTION3( (void *)&pCap[i], (void *)&pOrg[i*SZ_PANEL_CAPTION3] );
	}

	free( pOrg );
	return( (short)nCnt ); /* この関数の場合は読込数を返す ( for DAT,TIM )*/
}


void cpy_PANEL_CAPTION4( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_CAPTION4_END pOS9 = (PPANEL_CAPTION4_END)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM_FILE( &pOS9->addressList, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[28], 2 );	/* BitField */
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[30], 2 );	/* BitField */
	cpy_PANEL_FONT( &pOS9->font, (void *)&pOrg[32] );
} /* PANEL_CAPTION4 ( Size = 104 ) */

short get_PANEL_CAPTION4( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_CAPTION4);
	if(pOrg == NULL) return(-1);
	if(IPSSfread_sh(pOrg,SZ_PANEL_CAPTION4,1,fp) != 1){
		free( pOrg );
		return( -2 );
	}

	cpy_PANEL_CAPTION4( pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}


void cpy_PANEL_CAPTION5( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_CAPTION5_END pOS9 = (PPANEL_CAPTION5_END)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressData, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[12], 2 );	/* BitField */
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[14], 2 );	/* BitField */
	cpy_PANEL_FONT( &pOS9->font, (void *)&pOrg[16] );
} /* PANEL_CAPTION5 ( Size = 88 ) */

short get_PANEL_CAPTION5( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_CAPTION5);
	if(pOrg == NULL) return(-1);
	if(IPSSfread_sh(pOrg,SZ_PANEL_CAPTION5,1,fp) != 1){
		free( pOrg );
		return( -2 );
	}

	cpy_PANEL_CAPTION5( pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}


void cpy_PANEL_TABLE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_TABLE pOS9 = (PPANEL_TABLE)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wType, (void *)&pOrg[0], 6 );
	memcpy( (void *)&pOS9->lAddressAdd, (void *)&pOrg[6], 4 );
	memcpy( (void *)&pOS9->pppnldataCell, (void *)&pOrg[10], 4 );
} /* PANEL_TABLE ( Size = 14 ) */


void cpy_PANEL_TABLE_RUN( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_TABLE_RUN pOS9 = (PPANEL_TABLE_RUN)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wType, (void *)&pOrg[0], 6 );
	memcpy( (void *)&pOS9->lAddressAdd, (void *)&pOrg[6], 4 );
	memcpy( (void *)&pOS9->pppnldataCell, (void *)&pOrg[10], 4 );
} /* PANEL_TABLE_RUN ( Size = 14 ) */


void cpy_PANEL_TABLE_USER( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_TABLE_USER pOS9 = (PPANEL_TABLE_USER)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wType, (void *)&pOrg[0], 6 );
	memcpy( (void *)&pOS9->lAddressAdd, (void *)&pOrg[6], 4 );
	memcpy( (void *)&pOS9->pppnldataCell, (void *)&pOrg[10], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[14], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[66], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[70], 4 );
} /* PANEL_TABLE_USER ( Size = 74 ) */


void cpy_PANEL_TABLE_USER_RUN( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_TABLE_USER_RUN pOS9 = (PPANEL_TABLE_USER_RUN)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wType, (void *)&pOrg[0], 6 );
	memcpy( (void *)&pOS9->lAddressAdd, (void *)&pOrg[6], 4 );
	memcpy( (void *)&pOS9->pppnldataCell, (void *)&pOrg[10], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[14], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[66], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[70], 4 );
} /* PANEL_TABLE_USER_RUN ( Size = 74 ) */


void cpy_PANEL_USER( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_USER pOS9 = (PPANEL_USER)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[12] );
	memcpy( (void *)&pOS9->wCycle, (void *)&pOrg[24], 2 );
	memcpy( (void *)&pOS9->lCBMin, (void *)&pOrg[26], 4 );
	memcpy( (void *)&pOS9->lCBMax, (void *)&pOrg[30], 4 );
	memcpy( (void *)&pOS9->lCWMin, (void *)&pOrg[34], 4 );
	memcpy( (void *)&pOS9->lCWMax, (void *)&pOrg[38], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[42], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[94], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[98], 4 );
} /* PANEL_USER ( Size = 102 ) */


void cpy_PANEL_USER_RUN( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_USER_RUN pOS9 = (PPANEL_USER_RUN)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[12] );
	memcpy( (void *)&pOS9->wCycle, (void *)&pOrg[24], 2 );
	memcpy( (void *)&pOS9->lCBMin, (void *)&pOrg[26], 4 );
	memcpy( (void *)&pOS9->lCBMax, (void *)&pOrg[30], 4 );
	memcpy( (void *)&pOS9->lCWMin, (void *)&pOrg[34], 4 );
	memcpy( (void *)&pOS9->lCWMax, (void *)&pOrg[38], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[42], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[94], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[98], 4 );
	cpy_NUM_NUM_RUN( &pOS9->numrCtrlInput, (void *)&pOrg[102] );
	cpy_NUM_NUM_RUN( &pOS9->numrCtrlDisp, (void *)&pOrg[114] );
	memcpy( (void *)&pOS9->pbCBData, (void *)&pOrg[126], 4 );
	memcpy( (void *)&pOS9->pbCWData, (void *)&pOrg[130], 4 );
	cpy_TIMESTAMP( &pOS9->tsLast, (void *)&pOrg[134] );
	memcpy( (void *)&pOS9->nPopUpListNum, (void *)&pOrg[142], 6 );
} /* PANEL_USER_RUN ( Size = 148 ) */


void cpy_PANEL_FRAME( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_FRAME pOS9 = (PPANEL_FRAME)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressPage, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[24] );
	memcpy( (void *)&pOS9->wPage, (void *)&pOrg[36], 2 );
	memcpy( (void *)&pOS9->wPageMax, (void *)&pOrg[38], 2 );
	memcpy( (void *)&pOS9->pwActNumInPage, (void *)&pOrg[40], 4 );
	memcpy( (void *)&pOS9->ppppnldataCell, (void *)&pOrg[44], 6 );
} /* PANEL_FRAME ( Size = 50 ) */


void cpy_PANEL_FRAME_RUN( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_FRAME_RUN pOS9 = (PPANEL_FRAME_RUN)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressPage, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[24] );
	memcpy( (void *)&pOS9->wPage, (void *)&pOrg[36], 2 );
	memcpy( (void *)&pOS9->wPageMax, (void *)&pOrg[38], 2 );
	memcpy( (void *)&pOS9->pwActNumInPage, (void *)&pOrg[40], 10 );
	cpy_NUM_NUM_RUN( &pOS9->numrPage, (void *)&pOrg[50] );
	cpy_NUM_NUM_RUN( &pOS9->numrCtrlInput, (void *)&pOrg[62] );
	cpy_NUM_NUM_RUN( &pOS9->numrCtrlDisp, (void *)&pOrg[74] );
	memcpy( (void *)&pOS9->nWaitPage, (void *)&pOrg[86], 4 );
} /* PANEL_FRAME_RUN ( Size = 90 ) */


void cpy_PANEL_FRAME_USER( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_FRAME_USER pOS9 = (PPANEL_FRAME_USER)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressPage, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[24] );
	memcpy( (void *)&pOS9->wPage, (void *)&pOrg[36], 2 );
	memcpy( (void *)&pOS9->wPageMax, (void *)&pOrg[38], 2 );
	memcpy( (void *)&pOS9->pwActNumInPage, (void *)&pOrg[40], 10 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[50], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[102], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[106], 4 );
} /* PANEL_FRAME_USER ( Size = 110 ) */


void cpy_PANEL_FRAME_USER_RUN( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_FRAME_USER_RUN pOS9 = (PPANEL_FRAME_USER_RUN)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressPage, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[24] );
	memcpy( (void *)&pOS9->wPage, (void *)&pOrg[36], 2 );
	memcpy( (void *)&pOS9->wPageMax, (void *)&pOrg[38], 2 );
	memcpy( (void *)&pOS9->pwActNumInPage, (void *)&pOrg[40], 10 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[50], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[102], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[106], 4 );
	cpy_NUM_NUM_RUN( &pOS9->numrPage, (void *)&pOrg[110] );
	cpy_NUM_NUM_RUN( &pOS9->numrCtrlInput, (void *)&pOrg[122] );
	cpy_NUM_NUM_RUN( &pOS9->numrCtrlDisp, (void *)&pOrg[134] );
	memcpy( (void *)&pOS9->nWaitPage, (void *)&pOrg[146], 2 );
} /* PANEL_FRAME_USER_RUN ( Size = 148 ) */


void cpy_PANEL_USER_PROJECT( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_USER_PROJECT pOS9 = (PPANEL_USER_PROJECT)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressCtrlValid, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->wCycle, (void *)&pOrg[12], 2 );
	memcpy( (void *)&pOS9->lCBMin, (void *)&pOrg[14], 4 );
	memcpy( (void *)&pOS9->lCBMax, (void *)&pOrg[18], 4 );
	memcpy( (void *)&pOS9->lCWMin, (void *)&pOrg[22], 4 );
	memcpy( (void *)&pOS9->lCWMax, (void *)&pOrg[26], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[30], 52 );
	memcpy( (void *)&pOS9->xxx[0], (void *)&pOrg[82], 40 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[122], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[126], 4 );
	cpy_NUM_NUM_RUN( &pOS9->numrCtrlInputValid, (void *)&pOrg[130] );
	memcpy( (void *)&pOS9->pbCBData, (void *)&pOrg[142], 4 );
	memcpy( (void *)&pOS9->pbCWData, (void *)&pOrg[146], 4 );
	cpy_TIMESTAMP( &pOS9->tsLast, (void *)&pOrg[150] );
	memcpy( (void *)&pOS9->yyy[0], (void *)&pOrg[158], 40 );
} /* PANEL_USER_PROJECT ( Size = 198 ) */


#if 0 /* PnlCom.hで「#if 0」指定 */
void cpy_PANEL_ALARM_MESSAGE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PANEL_ALARM_MESSAGE *pOS9 = (PANEL_ALARM_MESSAGE *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->pszMessage, (void *)&pOrg[0], 4 );
} /* PANEL_ALARM_MESSAGE ( Size = 4 ) */


void cpy_PANEL_ALARM_INFO( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PANEL_ALARM_INFO *pOS9 = (PANEL_ALARM_INFO *)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressData, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->nAlarmID, (void *)&pOrg[12], 8 );
	cpy_PPANEL_ALARM_MESSAGE( &pOS9->paMessage, (void *)&pOrg[20] );
	memcpy( (void *)&pOS9->zzz[0], (void *)&pOrg[24], 4 );
	cpy_NUM_NUM_RUN( &pOS9->numrData, (void *)&pOrg[28] );
	memcpy( (void *)&pOS9->www[0], (void *)&pOrg[40], 8 );
} /* PANEL_ALARM_INFO ( Size = 48 ) */


void cpy_PANEL_ALARM_LIST( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_ALARM_LIST pOS9 = (PPANEL_ALARM_LIST)pTo;
	char *pOrg = (char *)pFrom;
	cpy_TIMESTAMP( &pOS9->tsStart, (void *)&pOrg[0] );
	cpy_TIMESTAMP( &pOS9->tsEnd, (void *)&pOrg[8] );
	memcpy( (void *)&pOS9->nAlarmID, (void *)&pOrg[16], 4 );
	cpy_PPANEL_ALARM_MESSAGE( &pOS9->paMessage, (void *)&pOrg[20] );
	memcpy( (void *)&pOS9->ppalBefore, (void *)&pOrg[24], 4 );
	memcpy( (void *)&pOS9->ppalNext, (void *)&pOrg[28], 4 );
} /* PANEL_ALARM_LIST ( Size = 32 ) */
#endif /* PnlCom.hで「#if 0」指定 */


void cpy_PANEL_MACRO( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_MACRO pOS9 = (PPANEL_MACRO)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->ulByteSize, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->pBuf, (void *)&pOrg[4], 4 );
} /* PANEL_MACRO ( Size = 8 ) */


void cpy_PROJECT_MACRO( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPROJECT_MACRO pOS9 = (PPROJECT_MACRO)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->ulCyclicTime, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->nHour, (void *)&pOrg[6], 2 );
	memcpy( (void *)&pOS9->nMinute, (void *)&pOrg[8], 2 );
	memcpy( (void *)&pOS9->ulInterval, (void *)&pOrg[10], 4 );
	memcpy( (void *)&pOS9->nValueMacro, (void *)&pOrg[14], 2 );		// [NSV6.1]追加
	memcpy( (void *)&pOS9->nValueComp, (void *)&pOrg[16], 2 );		// [NSV6.1]追加
	memcpy( (void *)&pOS9->nTriggerMacro, (void *)&pOrg[18], 2 );	// [NSV6.1]追加
	memcpy( (void *)&pOS9->nValueChange, (void *)&pOrg[20], 2 );	// [NSV6.1]追加
	memcpy( (void *)&pOS9->nValueSame, (void *)&pOrg[22], 2 );		// [NSV6.1]追加
	memcpy( (void *)&pOS9->nValueUp, (void *)&pOrg[24], 2 );		// [NSV6.1]追加
	memcpy( (void *)&pOS9->nValueDown, (void *)&pOrg[26], 2 );		// [NSV6.1]追加
	memcpy( (void *)&pOS9->dummy[0], (void *)&pOrg[28], 6 );		// [NSV6.1]変更
	for(short i=0;i<8;i++){
		for(short j=0;j<2;j++ ){
			cpy_PANEL_MACRO( &pOS9->data[i][j], (void *)&pOrg[34+(i*16)+(j*8)] );
		}
	}
} /* PROJECT_MACRO ( Size = 162 ) */


void cpy_PAGE_MACRO( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPAGE_MACRO pOS9 = (PPAGE_MACRO)pTo;
	char *pOrg = (char *)pFrom;
    memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->ulCyclicTime, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->dummy[0], (void *)&pOrg[6], 6 );
	for(short i=0;i<4;i++){
		for(short j=0;j<2;j++ ){
			cpy_PANEL_MACRO( &pOS9->data[i][j], (void *)&pOrg[12+(i*16)+(j*8)] );
		}
	}
} /* PAGE_MACRO ( Size = 76 ) */


/* NSV5:図形情報取得(面取りサイズ変数追加) */
void cpy_PANEL_SHAPE_PARA( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_SHAPE_PARA pOS9 = (PPANEL_SHAPE_PARA)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->bPenWidth, (void *)&pOrg[0], 1 );
	memcpy( (void *)&pOS9->bPenPattern, (void *)&pOrg[1], 1 );
	memcpy( (void *)&pOS9->wFgColor, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wBkColor, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->nPenColor, (void *)&pOrg[6], 2 );
	memcpy( (void *)&pOS9->nFill, (void *)&pOrg[8], 10 );
	/* wTypeはコピー不要 */
} /* PANEL_SHAPE_PARA ( Size = 20 ) */


void cpy_PANEL_SHAPE_LINE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_SHAPE_LINE pOS9 = (PPANEL_SHAPE_LINE)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
} /* PANEL_SHAPE_LINE ( Size = 2 ) */


void cpy_poly( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	poly *pOS9 = (poly *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->num_pts, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->pts, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->bounds, (void *)&pOrg[6], 8 );
} /* poly ( Size = 14 ) */


void cpy_PANEL_SHAPE_DATA( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_SHAPE_DATA pOS9 = (PPANEL_SHAPE_DATA)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->p, (void *)&pOrg[0], 4 );
	cpy_PANEL_SHAPE_LINE( &pOS9->is_line, (void *)&pOrg[4] );
	memcpy( (void *)&pOS9->is_arc, (void *)&pOrg[6], 14 );
	cpy_poly( &pOS9->is_poly, (void *)&pOrg[20] );
} /* PANEL_SHAPE_DATA ( Size = 34 ) */

/*****************************************************************************/
/**
* 図形情報（PANEL_SHAPE_ALLOW）の取り出し処理 \n
* (NSV62で新規作成)
* @param void		*pTo		O:取り出し先データのポインタ
* @param void		*pFrom		I:取り出し元データのポインタ
* @return なし
*/
void cpy_PANEL_SHAPE_ALLOW( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_SHAPE_ALLOW pOS9 = (PPANEL_SHAPE_ALLOW)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)pOS9->pts, (void *)&pOrg[2], 24 );
} /* PANEL_SHAPE_ALLOW ( Size = 26 ) */

/*****************************************************************************/
/**
* 図形情報（PANEL_SHAPE）の取り出し処理
* @param void		*pTo		O:取り出し先データのポインタ
* @param void		*pFrom		I:取り出し元データのポインタ
* @return なし
* @note		NSV62:矢印図形追加・図形データ部の共用体化に対応
*/
void cpy_PANEL_SHAPE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_SHAPE pOS9 = (PPANEL_SHAPE)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 2 );
	cpy_PANEL_SHAPE_PARA( &pOS9->para, (void *)&pOrg[2] );
	if( pOS9->para.wType == ACT_ALLOW ){	/* NSV62:矢印図形 */
		cpy_PANEL_SHAPE_ALLOW( &pOS9->shape_data.allow, (void *)&pOrg[22] );
	}else{	/* 直線、扇型、円弧、多角形、連続直線 */
		cpy_PANEL_SHAPE_DATA( &pOS9->shape_data.data, (void *)&pOrg[22] );
	}
} /* PANEL_SHAPE ( Size = 56 ) */


void cpy_PANEL_SYSTEM( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_SYSTEM pOS9 = (PPANEL_SYSTEM)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wRunWindow, (void *)&pOrg[0], 10 );
	memcpy( (void *)&pOS9->szLangName[0][0], (void *)&pOrg[10], 512 );
	memcpy( (void *)&pOS9->lCB, (void *)&pOrg[522], 4 );
	memcpy( (void *)&pOS9->lCW, (void *)&pOrg[526], 4 );
	memcpy( (void *)&pOS9->lCBMin, (void *)&pOrg[530], 4 );
	memcpy( (void *)&pOS9->lCBMax, (void *)&pOrg[534], 4 );
	memcpy( (void *)&pOS9->lCWMin, (void *)&pOrg[538], 4 );
	memcpy( (void *)&pOS9->lCWMax, (void *)&pOrg[542], 4 );
	memcpy( (void *)&pOS9->wVsmemInterval, (void *)&pOrg[546], 2 );
	memcpy( (void *)&pOS9->wCommInterval, (void *)&pOrg[548], 2 );
	memcpy( (void *)&pOS9->ulMsgCommTime, (void *)&pOrg[550], 4 );
	memcpy( (void *)&pOS9->ulMsgTrnsTime, (void *)&pOrg[554], 4 );
	memcpy( (void *)&pOS9->ulVsmemRetry, (void *)&pOrg[558], 4 );
	memcpy( (void *)&pOS9->rectWindow, (void *)&pOrg[562], 16 );
	memcpy( (void *)&pOS9->wStartScreen, (void *)&pOrg[578], 34 );
} /* PANEL_SYSTEM ( Size = 612 ) */


void cpy_PANEL_UNIT( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_UNIT pOS9 = (PPANEL_UNIT)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wId, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->szUniName[0], (void *)&pOrg[2], 18 );
	cpy_NUM_NUM( &pOS9->numProp, (void *)&pOrg[20] );
	cpy_NUM_NUM( &pOS9->numOfst, (void *)&pOrg[30] );
} /* PANEL_UNIT ( Size = 40 ) */


void cpy_PANEL_DATA( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DATA pOS9 = (PPANEL_DATA)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wType, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wID, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->rBounds, (void *)&pOrg[4], 8 );
	memcpy( (void *)&pOS9->wKey, (void *)&pOrg[12], 12 );
	memcpy( (void *)&pOS9->pnlContents, (void *)&pOrg[24], 4 );
#ifndef _LINUX
	memcpy( (void *)&pOS9->szPartsName[0], (void *)&pOrg[28], 34 );
#else //_LINUX
	memset( (void *)&pOS9->szPartsName[0], 0, 17*sizeof(WCHAR_NS) );
	for( int i=0; i<17; i++ ){
		memcpy( (void *)&pOS9->szPartsName[i], (void *)&pOrg[28+i*2], 2 );
	}
#endif //_LINUX
	memcpy( (void *)&pOS9->ulSizeOfData, (void *)&pOrg[62], 4 );
	memcpy( (void *)&pOS9->nVersion, (void *)&pOrg[66], 2 );
	pOS9->cDownUp = 0;		/* タッチがきかなくなる件対策 2000.05.17 */
	pOS9->cDownUpOrg = 0;	/* 2007.07.26 [NSV700] ディレイ用タッチカウンタ保持領域初期化 */
} /* PANEL_DATA ( Size = 78 ) */


void cpy_PANEL_MESSAGE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_MESSAGE pOS9 = (PPANEL_MESSAGE)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->lItemNum, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->lang, (void *)&pOrg[6], 4 );
	for( short i=0 ; i<16 ; i++ ){
		cpy_PANEL_FONT( &pOS9->pFont[i], (void *)&pOrg[10+(i*72)] );
	}
} /* PANEL_MESSAGE ( Size = 1162 ) */


void cpy_PANEL_MESSAGE_CAPTION( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_MESSAGE_CAPTION pOS9 = (PPANEL_MESSAGE_CAPTION)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wTitleLen, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wMessageLen, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->pszTitle, (void *)&pOrg[4], 4 );
	memcpy( (void *)&pOS9->pszMessage, (void *)&pOrg[8], 4 );
} /* PANEL_MESSAGE_CAPTION ( Size = 12 ) */


void cpy_PANEL_MESSAGE_TABLE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_MESSAGE_TABLE pOS9 = (PPANEL_MESSAGE_TABLE)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wMessageID, (void *)&pOrg[0], 8 );
	memcpy( (void *)&pOS9->yyy[0], (void *)&pOrg[8], 6 );
	for( short i=0 ; i<16 ; i++ ){
		cpy_PANEL_MESSAGE_CAPTION( &pOS9->pCaption[i], (void *)&pOrg[14+(i*12)] );
	}
} /* PANEL_MESSAGE_TABLE ( Size = 206 ) */

/*
 * @todo 1. [NSV611]2004.10.27 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞ6-10までの設定分展開
 **/
void cpy_PROJECT_FILE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PROJECT_FILE *pOS9 = (PROJECT_FILE *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->dwProjectID, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->wProjectVer, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->ulHeaderSize, (void *)&pOrg[6], 4 );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[10], 130 );
	memcpy( (void *)&pOS9->szPassword[0][0], (void *)&pOrg[140], 170 );
	cpy_PANEL_SYSTEM( &pOS9->pnlSystem, (void *)&pOrg[310] );
	for( short i=0 ; i<16 ; i++ ){
		cpy_LOCAL_DEVICE_LIST( &pOS9->localDevice[i], (void *)&pOrg[922+(i*52)] );
	}
	memcpy( (void *)&pOS9->nSystemValueValid, (void *)&pOrg[1754], 2 );
	memcpy( (void *)&pOS9->cSystemCB[0], (void *)&pOrg[1756], 32 );
	memcpy( (void *)&pOS9->nSystemCW[0], (void *)&pOrg[1788], 64 );
	for( short i=0 ; i<10 ; i++ ){
		cpy_PANEL_USER_PROJECT( &pOS9->pupUser[i], (void *)&pOrg[1852+(i*198)] );
	}
	memcpy( (void *)&pOS9->nMouseHide, (void *)&pOrg[3832], 4 );
	memcpy( (void *)&pOS9->cDefaultColors[0], (void *)&pOrg[3836], 34 );
	memcpy( (void *)&pOS9->lDefaultSizeX, (void *)&pOrg[3870], 4 );
	memcpy( (void *)&pOS9->lDefaultSizeY, (void *)&pOrg[3874], 4 );
	memcpy( (void *)&pOS9->szExeNameTextEditor[0], (void *)&pOrg[3878], 520 );
	memcpy( (void *)&pOS9->szExeNameImageEditor[0], (void *)&pOrg[4398], 520 );
	memcpy( (void *)&pOS9->nNowLang, (void *)&pOrg[4918], 4 );
	memcpy( (void *)&pOS9->nDefaultBGColor, (void *)&pOrg[4922], 2 );
	memcpy( (void *)&pOS9->sSetSelect, (void *)&pOrg[4924], 2 );
	memcpy( (void *)&pOS9->sSelect[0], (void *)&pOrg[4926], 512 );
	for( short i=0 ; i<2 ; i++ ){
		cpy_ADDRESS_NUM( &pOS9->addressDef[i], (void *)&pOrg[5438+(i*12)] );
	}

	memcpy( (void *)&pOS9->lDefaultPopupSizeX, (void *)&pOrg[5462], 4 );
	memcpy( (void *)&pOS9->lDefaultPopupSizeY, (void *)&pOrg[5466], 4 );
	memcpy( (void *)&pOS9->ulPopupAttr[0], (void *)&pOrg[5470], 512 );
	memcpy( (void *)&pOS9->lPageMax, (void *)&pOrg[5982], 4 );
	cpy_PROJECT_MACRO( &pOS9->dMacro, (void *)&pOrg[5986] );
	memcpy( (void *)&pOS9->ulMacroDevSize[0], (void *)&pOrg[6148], 64 );
	memcpy( (void *)&pOS9->sSheetSelect[0], (void *)&pOrg[6212], 7488 );
	memcpy( (void *)&pOS9->wPartsMax, (void *)&pOrg[13700], 2 );
	memcpy( (void *)&pOS9->wAllPartsMax, (void *)&pOrg[13702], 2 );
	memcpy( (void *)&pOS9->nLogMax, (void *)&pOrg[13704], 2 );
	memcpy( (void *)&pOS9->nScreenSaveType, (void *)&pOrg[13706], 2 );
	memcpy( (void *)&pOS9->nSumCheckType, (void *)&pOrg[13708], 2 );
	memcpy( (void *)&pOS9->dwBldMajorVersion, (void *)&pOrg[13710], 4 );
	memcpy( (void *)&pOS9->dwBldMinorVersion, (void *)&pOrg[13714], 4 );

	/// todo 1. [NSV611]ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞ6-10までの情報を取得(592Byte)
	memcpy( (void *)&pOS9->ProjTrigerInfo2, (void *)&pOrg[13718], 592 );

	//[NSV820] パスワードキーボード改善

//	memcpy( (void *)&pOS9->cWinInfo,					(void *)&pOrg[14310], 2048 );

	memcpy( (void *)&pOS9->PnlCommonProject,			(void *)&pOrg[16358], 12 );
	memcpy( (void *)&pOS9->page_flags,					(void *)&pOrg[16370], 500 );
	memcpy( (void *)&pOS9->AlarmMaintInfo,				(void *)&pOrg[16870], 12 );
	memcpy( (void *)&pOS9->FunctionKeyInfo,				(void *)&pOrg[16882], 36 );

//	memcpy( (void *)&pOS9->xxx[0],						(void *)&pOrg[16918], 2308 );

	memcpy( (void *)&pOS9->cOemPara[0], (void *)&pOrg[19226], 4096 );
	memcpy( (void *)&pOS9->sCmID[0], (void *)&pOrg[23322], 32 );
	for( short i=0 ; i<1000 ; i++ ){
		cpy_PANEL_UNIT( &pOS9->unitData[i], (void *)&pOrg[23354+(i*40)] );
	}
	memcpy( (void *)&pOS9->szNetPC[0][0], (void *)&pOrg[63354], 2048 );
	memcpy( (void *)&pOS9->nDataNormal, (void *)&pOrg[65402], 2 );
	memcpy( (void *)&pOS9->nDataUser, (void *)&pOrg[65404], 2 );
	memcpy( (void *)&pOS9->nModify, (void *)&pOrg[65406], 2 );
	memcpy( (void *)&pOS9->wMaxPage, (void *)&pOrg[65408], 2 );
	memcpy( (void *)&pOS9->wStrType, (void *)&pOrg[65410], 2 );
	memcpy( (void *)&pOS9->ulMaxDll, (void *)&pOrg[65412], 4 );
	memcpy( (void *)&pOS9->ulMaxActInDll, (void *)&pOrg[65416], 4 );
	memcpy( (void *)&pOS9->wMaxAct, (void *)&pOrg[65420], 2 );
	memcpy( (void *)&pOS9->bDummy[0], (void *)&pOrg[65422], 32 );
} /* PROJECT_FILE ( Size = 65454 ) */

/**
*	@note [NSV660] シート３２枚に拡張対応
*/
void cpy_PAGE_FILE_HEAD( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PAGE_FILE_HEAD *pOS9 = (PAGE_FILE_HEAD *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->dwPageID, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->wPageVer, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->ulHeaderSize, (void *)&pOrg[6], 4 );

	memcpy( (void *)&pOS9->nXScreen, (void *)&pOrg[10], 18 );		// [NSV660] nXScreen～nSheetOptionまで
	memcpy( (void *)&pOS9->ulSheetAplly, (void *)&pOrg[28], 4 );	// [NSV660]
	memcpy( (void *)&pOS9->pOption, (void *)&pOrg[32], 218 );		// [NSV660] pOptionn～szDwgNameまで

	pOS9->pOptionRun = NULL;			//	[NSV810]NS15 RUN用画面拡張情報は、RUN専用なので初期化しておく
	
	for( short i=0 ; i<10 ; i++ ){
		cpy_PANEL_BLINK( &pOS9->pnlBlink[i], (void *)&pOrg[250+(i*16)] );
	}
	memcpy( (void *)&pOS9->nModify, (void *)&pOrg[410], 8 );
	memcpy( (void *)&pOS9->lGridX, (void *)&pOrg[418], 28 );
	cpy_PAGE_MACRO( &pOS9->dMacro, (void *)&pOrg[446] );

} /* PAGE_FILE_HEAD ( Size = 522 ) */


/**
*	@note 2007.01.09 [NSV700] フリッカ色情報構造体
*/

void cpy_PANEL_BLINK_COLOR( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_BLINK_COLOR pOS9 = (PPANEL_BLINK_COLOR)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wLabelColorParts, (void *)&pOrg[0], 6 );
} /* PANEL_BLINK_COLOR ( Size = 6 ) */


/**
*	@note [NSV7] ページ拡張対応
*/
void cpy_PAGE_FILE_HEAD_OPT( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PAGE_FILE_HEAD_OPTION_END *pOS9 = (PAGE_FILE_HEAD_OPTION_END *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );

	for( short i=0 ; i<BLINK_NUM ; i++ ){
		cpy_PANEL_BLINK_COLOR( &pOS9->pnlBlinkColor[i], (void *)&pOrg[2+(i*6)] );
	}
	
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[62], 6 );
	cpy_ADDRESS_NUM( &pOS9->addrContents, (void *)&pOrg[68] );
	cpy_ADDRESS_NUM( &pOS9->addrControl, (void *)&pOrg[80] );
} /* PAGE_FILE_HEAD_OPTION ( Size = 92 ) */


/**
*	@note [NSV810] NS15 ページ拡張対応ファンクションキー追加分考慮
*/
void cpy_PAGE_FILE_HEAD_OPT_V810( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PAGE_FILE_HEAD_OPTION_END *pOS9 = (PAGE_FILE_HEAD_OPTION_END *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );

	for( short i=0 ; i<BLINK_NUM ; i++ ){
		cpy_PANEL_BLINK_COLOR( &pOS9->pnlBlinkColor[i], (void *)&pOrg[2+(i*6)] );
	}
	
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[62], 6 );
	cpy_ADDRESS_NUM( &pOS9->addrContents, (void *)&pOrg[68] );
	cpy_ADDRESS_NUM( &pOS9->addrControl, (void *)&pOrg[80] );
	
	/// イネーブルキー分コピー
	cpy_ADDRESS_NUM( &pOS9->addrFunctionKeyF1, (void *)&pOrg[92] );
	cpy_ADDRESS_NUM( &pOS9->addrFunctionKeyF2, (void *)&pOrg[104] );
	cpy_ADDRESS_NUM( &pOS9->addrFunctionKeyF3, (void *)&pOrg[116] );
	
	// Zオーダ順部品ID配列個数をコピー
	memcpy( (void *)&pOS9->wOrderNum, (void *)&pOrg[128], sizeof( WORD ) );
	
} /* PAGE_FILE_HEAD_OPTION ( Size = 130 ) */


void cpy_LD_CM_DATA( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PLD_CM_DATA pOS9 = (PLD_CM_DATA)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szCmName[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->szDllName[0], (void *)&pOrg[66], 26 );
	memcpy( (void *)&pOS9->bDllArg[0], (void *)&pOrg[92], 24 );
	memcpy( (void *)&pOS9->szDllName2[0], (void *)&pOrg[116], 26 );
} /* LD_CM_DATA ( Size = 142 ) */


void cpy_LD_CM_STRUCT( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PLD_CM_STRUCT pOS9 = (PLD_CM_STRUCT)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wNum, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->pCmData, (void *)&pOrg[2], 4 );
} /* LD_CM_STRUCT ( Size = 6 ) */

void cpy_PANEL_FILE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_FILE pOS9 = (PPANEL_FILE)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nStrlen, (void *)&pOrg[0], 2 );
} /* PANEL_FILE ( Size = 6 ) */

/*********************************************************************/
/* アドレス情報を指定個数分読出し */
short get_ADDRESS_INFO( void *pTo, int nCnt, FILE *fp )
{
	char	*pAddr;
	char	*pTowk = (char *)pTo;
	int		i;
	pAddr = (char *)calloc(1,(SZ_ADDRESS_NUM*nCnt));
	if( pAddr == NULL ){ return( -1 ); }
	if( IPSSfread_sh(pAddr,SZ_ADDRESS_NUM*nCnt,1,fp) != 1 ){
		free(pAddr);
		return( -2 );
	}

	for( i=0 ; i<nCnt ; i++ ){
		cpy_ADDRESS_NUM( &pTowk[i*sizeof(ADDRESS_NUM)], (void *)&pAddr[i*SZ_ADDRESS_NUM] );
#ifdef CPU_BIGEND
		IPSSChgEndianAdr( (ADDRESS_NUM *)&pTowk[i*sizeof(ADDRESS_NUM)] );
#endif
	}

	free( pAddr );
	return( 1 );
}

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PROJECT_FILE( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PROJECT_FILE);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PROJECT_FILE,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PROJECT_FILE( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

// ==========================================================================
/**
* put_PROJECT_FILEの説明 \n
* 変更済みプロジェクトデータの保存対象データのみをエンディアン変換して\n
* オリジナルプロジェクトデータに反映してファイルに書き込む\n
* マクロデータがあればプロジェクトデータの後に書き込む\n
* 
* @param	void	*pOrgData	O:オリジナルプロジェクトデータ
* @param	void	*pData		I:書き出し用バッファ
* @param	FILE	*fp			I:ファイルポインタ
* @param	char	*pMacro		I:マクロ情報ポインタ
* @param	long	lMacro		I:マクロサイズ
*
* @return	short	 1 : ファイル書き出し成功\n
*					-2 : ファイル書き出し異常
*
* @see		
*/
// ==========================================================================
short put_PROJECT_FILE( void *pOrgData, void *pData, FILE *fp, char *pMacro, long lMacro )
{
	ASSERT((pOrgData != NULL) && (pData != NULL));
	
	BYTE	bSum;
	long	i;
	long	j;
	char		 *pOrg = (char *)pOrgData;
	PROJECT_FILE *pOS9 = (PROJECT_FILE *)pData;

	/* パスワードと起動画面番号と表示言語番号のみ取り出して変換 */
	for( i=0 ; i<PASSWORD_MAX ; i++ ){
		for( j=0 ; j<PASSWORD_LEN ;	j++ ){
			if ( pOS9->szPassword[i][j] == 0x0000 ) break;
			IPSSChgEndian16( (short *)&pOS9->szPassword[i][j] );
		}
	}
	IPSSChgEndian16( (short *)&pOS9->pnlSystem.wStartScreen );
	/* 起動時銘板番号を変換 2002.09.26 T.Shimizu */
	IPSSChgEndian16( (short *)&pOS9->cOemPara[2982] );
	
	memcpy( (void *)&pOrg[140], (void *)&pOS9->szPassword[0][0], 170 );
	memcpy( (void *)&pOrg[310+578], (void *)&pOS9->pnlSystem.wStartScreen, 2 );
	
	
	//cOemParaがPROJECT_FILEでのoffsetは19226であることを確認済み（2012.02.10現在）
	//(確認方法：ツールでシステム起動待ち時間を変えて、変更前後のIPPファイルをバイナリ比較)
	
	//起動時銘板番号がcOemParaでのoffsetは2982であることを確認済み（2012.02.10現在）
	//(確認方法：ツールで起動時銘板番号を変えて、変更前後のIPPファイルをバイナリ比較)
	
	/* 起動時銘板番号を追加 2002.09.26 T.Shimizu */
	memcpy( (void *)&pOrg[19226+2982], (void *)&pOS9->cOemPara[2982], 2 );

	/* 入力パッド使用時のバーコード入力 */
	memcpy( (void *)&pOrg[19226+OEM_BCR_INPUT_BYTE], (void *)&pOS9->cOemPara[OEM_BCR_INPUT_BYTE], 1 );

	/* NS_V11-080 エラー時には戻していなかったので移動した 2001.06.07 T.Shimizu */
	/* 再度システムメニューで使用できるように戻す */
	for( i=0 ; i<PASSWORD_MAX ; i++ ){
		for( j=0 ; j<PASSWORD_LEN ;	j++ ){
			if ( pOS9->szPassword[i][j] == 0x0000 ) break;
			IPSSChgEndian16( (short *)&pOS9->szPassword[i][j] );
		}
	}
	IPSSChgEndian16( (short *)&pOS9->pnlSystem.wStartScreen );
	/* 起動時銘板番号を変換 2002.09.26 T.Shimizu */
	IPSSChgEndian16( (short *)&pOS9->cOemPara[2982] );
	
	/* オリジナルデータ＋最新パスワード／起動画面／銘板番号で書き込み */
	if ( fwrite(pOrg,SZ_PROJECT_FILE,1,fp) != 1 ){
		return( -2 );
	}

	bSum = 0;
	for( i=0 ; i<SZ_PROJECT_FILE ; i++ ){
		bSum += pOrg[i];
	}

	/* プロジェクトマクロが有れば書き出す 2000.10.16 */
	if ( lMacro != 0 ){
		if ( fwrite(pMacro,lMacro,1,fp) != 1 ){
			return( -2 );
		}
	}
	for( i=0 ; i<lMacro ; i++ ){
		bSum += pMacro[i];
	}

	/* チェックサム書き出し */
	if ( fwrite(&bSum,1,1,fp) != 1 ){
		return( -2 );
	}

	return( 1 );
}

short get_PANEL_MESSAGE( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_MESSAGE);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_MESSAGE,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_MESSAGE( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

short get_PANEL_MESSAGE_TABLE( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_MESSAGE_TABLE);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg+sizeof(WORD),SZ_PANEL_MESSAGE_TABLE-sizeof(WORD),1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_MESSAGE_TABLE( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
/* フォント情報 */
void chg_PANEL_FONT( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_FONT		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_FONT) );
	for( i=0 ; i<FONT_NAME_LENGTH ; i++ ){
		if( BufWk.szFontName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szFontName[i] );
	}
	IPSSChgEndian16( (short *)&BufWk.nFontPoint );
	IPSSChgEndian16( (short *)&BufWk.wFontStyle );
	memcpy( pBuf, &BufWk, sizeof(PANEL_FONT) );
}

/* ユーザー設定メッセージ */
void chg_PANEL_MESSAGE( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_MESSAGE		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_MESSAGE) );
	IPSSChgEndian16( (short *)&BufWk.wVersion );
	IPSSChgEndian32( (long *)&BufWk.lItemNum );
	IPSSChgEndian32( (long *)&BufWk.lang );
	for( short i=0 ; i<BufWk.lang ; i++ ){
		for( j=0 ; j<FONT_NAME_LENGTH ; j++ ){
			IPSSChgEndian16( (short *)&BufWk.pFont[i].szFontName[j] );
		}
		IPSSChgEndian16( &BufWk.pFont[i].nFontPoint );
		IPSSChgEndian16( (short *)&BufWk.pFont[i].wFontStyle );
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_MESSAGE) );
}
void chg_PANEL_MESSAGE_TABLE( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_MESSAGE_TABLE		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_MESSAGE_TABLE) );
	memcpy( pBuf, &BufWk, sizeof(PANEL_MESSAGE_TABLE) );
}
