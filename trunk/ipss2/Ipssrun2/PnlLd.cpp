// ============================================================================
// @(h) PnlLd.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "EndChg.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void cpy_HOST_TABLE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	HOST *pOS9 = (HOST *)pTo;
	char *pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wHostID, (void *)&pOrg[0], 2 );
	/* 2002.03.01 mod by S.Nakata : 16文字でｺﾞﾐが表示される件対策 */
	memcpy( (void *)&pOS9->szHostName[0], (void *)&pOrg[2], (16+1)*2 );
	memcpy( (void *)&pOS9->wNetwork, (void *)&pOrg[36], 2 );
	memcpy( (void *)&pOS9->wNode, (void *)&pOrg[38], 2 );
	memcpy( (void *)&pOS9->wTarget, (void *)&pOrg[40], 2 );
} /* HOST ( Size = 46 ) */

/*****************************************************************************/
/*
// MODULE   : Chg_HOST_TABLE
// ABSTRACT : ホスト情報のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-12-06 S.Nakata
// UPDATE   : none
*/
void chg_HOST_TABLE( void *pBuf )
{
	HOST *phData = (HOST *)pBuf;					 
	short				i;

	IPSSChgEndian16( (short *)&phData->wHostID );
	for( i=0 ; i<MAX_HOST_NAME ; i++ ){
		IPSSChgEndian16( (short *)&phData->szHostName[i] );
	}
	IPSSChgEndian16( (short *)&phData->wNetwork );
	IPSSChgEndian16( (short *)&phData->wNode );
	IPSSChgEndian16( (short *)&phData->wTarget );

}

/**
 * デバイスデコード情報ファイルデータをエンディアン変換する関数です。\n
 *
 * @param void *pTo \n
 *      	O: エンエィアン変換元データのバッファポインタ \n
 * @param void *pTo \n
 *      	O: エンエィアン変換先データのバッファポインタ \n
 *
 * @return 
 * 
 * @see		PNLLDGetAreaList()
 * @note	2005.03.04[NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 *
 * @todo 1.	2007.09.26 [NSV800] エリアリスト拡張 \n
 * @todo 2.	2008.01.11 [NSV800] エリアリスト拡張 表示用フォーマット追加\n
 */
void cpy_AREA_LIST_TABLE( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PAREA_LIST_FILE_DATA 	pOS9 = (PAREA_LIST_FILE_DATA)pTo;
	char 					*pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wPlcType, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wAreaTypeID, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->szAreaType[0], (void *)&pOrg[4], (16*2) );
	memcpy( (void *)&pOS9->szDataPoint[0], (void *)&pOrg[36], (16*2) );
	memcpy( (void *)&pOS9->wMin, (void *)&pOrg[68], 2 );

	memcpy( (void *)&pOS9->wMax, (void *)&pOrg[70], 2 );
	memcpy( (void *)&pOS9->wDeviceType, (void *)&pOrg[72], 2 );
	memcpy( (void *)&pOS9->szBitDataType[0], (void *)&pOrg[74], (16*2) );
	memcpy( (void *)&pOS9->szWordDataType[0], (void *)&pOrg[106], (16*2) );
	memcpy( (void *)&pOS9->wProtocol, (void *)&pOrg[138], 2 );
	// todo 1. 追加分
	memcpy( (void *)&pOS9->FinsBitKind, (void *)&pOrg[140], 2 );
	memcpy( (void *)&pOS9->FinsWordKind, (void *)&pOrg[142], 2 );
	memcpy( (void *)&pOS9->AddrUnit, (void *)&pOrg[144], 2 );
	memcpy( (void *)&pOS9->AddAdr, (void *)&pOrg[146], 2 );
	memcpy( (void *)&pOS9->SysAddr[0], (void *)&pOrg[148], (16*2) );
	// todo 2. 
	memcpy( (void *)&pOS9->szWordFormat[0], (void *)&pOrg[180], (40*2) );
	memcpy( (void *)&pOS9->szBitFormat[0], (void *)&pOrg[260], (40*2) );

} /* PAREA_LIST_FILE_DATA ( Size = 340 ) */

/**
 * デバイスデコード情報ファイルデータをエンディアン変換する関数です。\n
 *
 * @param void *pBuf \n
 *      	O: エンエィアン変換するデータ構造体のポインタ \n
 *
 * @return 
 * 
 * @see PNLLDGetAreaList()
 * @note  2005.03.04[NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 *
 * @todo 1.	2007.09.26 [NSV800] エリアリスト拡張 \n
 * @todo 2.	2008.01.11 [NSV800] エリアリスト拡張 表示用フォーマット追加\n
 */
void chg_AREA_LIST_TABLE( void *pBuf )
{
	PAREA_LIST_FILE_DATA paData = (PAREA_LIST_FILE_DATA)pBuf;
	short				i;

	IPSSChgEndian16( (short *)&paData->wPlcType );
	IPSSChgEndian16( (short *)&paData->wAreaTypeID );
	for( i=0 ; i<AREA_NAME_SIZE ; i++ ){
		IPSSChgEndian16( (short *)&paData->szAreaType[i] );
		IPSSChgEndian16( (short *)&paData->szDataPoint[i] );
	}
	IPSSChgEndian16( (short *)&paData->wMin );
	// todo 1.
	IPSSChgEndian16( (short *)&paData->wMax );
	IPSSChgEndian16( (short *)&paData->wDeviceType );
	for( i=0 ; i<DATA_NAME_SIZE ; i++ ){
		IPSSChgEndian16( (short *)&paData->szBitDataType[i] );
		IPSSChgEndian16( (short *)&paData->szWordDataType[i] );
	}
	IPSSChgEndian16( (short *)&paData->wProtocol );
	
	// todo 1. 
	IPSSChgEndian16( (short *)&paData->FinsBitKind );
	IPSSChgEndian16( (short *)&paData->FinsWordKind );
	IPSSChgEndian16( (short *)&paData->AddrUnit );
	IPSSChgEndian16( (short *)&paData->AddAdr );
	for( i=0 ; i<DATA_NAME_SIZE ; i++ ){
		IPSSChgEndian16( (short *)&paData->SysAddr[i] );
	}
	// todo 2. 
	for( i=0 ; i<AREA_SET_SIZE ; i++ ){
		IPSSChgEndian16( (short *)&paData->szWordFormat[i] );
	}
	for( i=0 ; i<AREA_SET_SIZE ; i++ ){
		IPSSChgEndian16( (short *)&paData->szBitFormat[i] );
	}
}
