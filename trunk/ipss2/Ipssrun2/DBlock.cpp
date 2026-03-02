// ============================================================================
// @(h) DBlock.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#define PANEL_RUN
#include "DBlock.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/***************************************************************************/
//*** ブロック情報 ***
typedef struct _PANEL_DBLOCK_ITEM_END {
	short	nBitFld1;
	unsigned long ulMaxRecord;				// レコード最大数
	ADDRESS_NUM addressInterLock;			// インターロックアドレス
	TCHAR szTitle[DBLOCK_NAME_LEN+1];		// ブロック名
	TCHAR szFname[DBLOCK_FNAME_LEN+1];		// ファイル名
	short nRecordCommentNum;				// ﾚｺｰﾄﾞｺﾒﾝﾄの文字数(1-32)
	short nRecordCommentFormat;				// ﾚｺｰﾄﾞｺﾒﾝﾄの文字形式(0=Multibyte,1=Unicode)
} PANEL_DBLOCK_ITEM_END , *PPANEL_DBLOCK_ITEM_END;

//NSv3 porting : for DataBlock dump in nvs exit
#pragma pack(1)	
//*** ?t?B?[???h??? ***
typedef struct _PANEL_DBLOCK_SET_END {
	TCHAR szField[DBLOCK_NAME_LEN+1];		// フィールド名
	ADDRESS_NUM addressWrite;				// 書込アドレス
	ADDRESS_NUM addressRead;				// 読出アドレス
	short	nBitFld1;
	WORD wFieldSize;						// フィールドバイトサイズ
	union {									// フィールド
		void *pDat;
		PDBLK_NUM pNum;						//0:数値
		PDBLK_STR pStr;						//1:文字列
		PDBLK_ONOFF pOnoff;					//2:ON/OFF
	} dataField;
	WORD wKeyNo;							//  [ｷｰ割付]  ﾎｯﾄｷｰ
} PANEL_DBLOCK_SET_END , *PPANEL_DBLOCK_SET_END;
#pragma pack()
/***************************************************************************/


void cpy_DBLK_NUM( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PDBLK_NUM pOS9 = (PDBLK_NUM)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressUnit, (void *)&pOrg[0] );
	cpy_NUM_NUM( &pOS9->numProp, (void *)&pOrg[12] );
	cpy_NUM_NUM( &pOS9->numOfst, (void *)&pOrg[22] );
	char *pWk;
	pWk = (char *)&pOS9->wUnitNo;
	pWk -= 4;
	memcpy( (void *)pWk, (void *)&pOrg[32], 16 );
	cpy_ADDRESS_NUM( &pOS9->addressUVal, (void *)&pOrg[48] );
	cpy_ADDRESS_NUM( &pOS9->addressLVal, (void *)&pOrg[60] );
} /* DBLK_NUM ( Size = 72 ) */


void cpy_DBLK_STR( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PDBLK_STR pOS9 = (PDBLK_STR)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wLen, (void *)&pOrg[0], 10 );
} /* DBLK_STR ( Size = 10 ) */


void cpy_DBLK_ONOFF( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PDBLK_ONOFF pOS9 = (PDBLK_ONOFF)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->pCaptionOn, (void *)&pOrg[6], 4 );
} /* DBLK_ONOFF ( Size = 10 ) */


void cpy_PANEL_DBLOCK( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DBLOCK pOS9 = (PPANEL_DBLOCK)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->lItemNum, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->bCCode, (void *)&pOrg[6], 1 );
	memcpy( (void *)&pOS9->bIconStatus, (void *)&pOrg[7], 1 );
} /* PANEL_DBLOCK ( Size = 128 ) */


/* ===== Ver6.0までのデータ構造コピー ====================================== */
void cpy_PANEL_DBLOCK_ITEM_V6( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DBLOCK_ITEM pOS9 = (PPANEL_DBLOCK_ITEM)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->ulMaxRecord, (void *)&pOrg[2], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressInterLock, (void *)&pOrg[6] );
	memcpy( (void *)&pOS9->szTitle[0], (void *)&pOrg[18], 66 );
	memcpy( (void *)&pOS9->szFname[0], (void *)&pOrg[84], 26 );
	pOS9->nRecordCommentNum = 0x2000;	/* ｴﾝﾃﾞｨｱﾝ変換後の値を32とする */
	pOS9->nRecordCommentFormat = 0;		/* ﾃﾞﾌｫﾙﾄはMultibyteとする */
} /* PANEL_DBLOCK_ITEM ( Size = 114 ) */


/* ===== Ver6.2以降のデータ構造コピー ====================================== */
void cpy_PANEL_DBLOCK_ITEM( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DBLOCK_ITEM pOS9 = (PPANEL_DBLOCK_ITEM)pTo;
	char *pOrg = (char *)pFrom;

	cpy_PANEL_DBLOCK_ITEM_V6( pTo, pFrom );
	memcpy( (void *)&pOS9->nRecordCommentNum, (void *)&pOrg[110], 2 );
	memcpy( (void *)&pOS9->nRecordCommentFormat, (void *)&pOrg[112], 2 );
} /* PANEL_DBLOCK_ITEM ( Size = 114 ) */


void cpy_PANEL_DBLOCK_SET( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DBLOCK_SET_END pOS9 = (PPANEL_DBLOCK_SET_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szField[0], (void *)&pOrg[0], 66 );
	cpy_ADDRESS_NUM( &pOS9->addressWrite, (void *)&pOrg[66] );
	cpy_ADDRESS_NUM( &pOS9->addressRead, (void *)&pOrg[78] );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[90], 2 );	/* BitField */
	memcpy( (void *)&pOS9->wFieldSize, (void *)&pOrg[92], 2 );
	memcpy( (void *)&pOS9->wKeyNo, (void *)&pOrg[98], 2 );
} /* PANEL_DBLOCK_SET ( Size = 100 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_DBLK_NUM( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_DBLK_NUM);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_DBLK_NUM,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_DBLK_NUM( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}
short get_DBLK_STR( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_DBLK_STR);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_DBLK_STR,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_DBLK_STR( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}
short get_DBLK_ONOFF( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_DBLK_ONOFF);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_DBLK_ONOFF,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_DBLK_ONOFF( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}
short get_PANEL_DBLK_FIELD( void *pTo, short nType, FILE *fp )
{
	short	nret;
	if ( nType == DBLOCK_FIELD_NUM ){
		nret = get_DBLK_NUM( pTo, fp );
	} else if ( nType == DBLOCK_FIELD_STR ){
		nret = get_DBLK_STR( pTo, fp );
	} else {
		nret = get_DBLK_ONOFF( pTo, fp );
	}
	return( nret );
}

short get_PANEL_DBLOCK( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DBLOCK);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DBLOCK,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DBLOCK( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/* ===== Ver6までのデータ構造取得 ======================================== */
short get_PANEL_DBLOCK_ITEM_V6( void *pTo, FILE *fp, char *pOrg )
{
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DBLOCK_ITEM_V6,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DBLOCK_ITEM_V6( (void *)pTo, (void *)pOrg );
	return( 1 );
}

/* ===== Ver6.2以降のデータ構造取得 ====================================== */
short get_PANEL_DBLOCK_ITEM( void *pTo, FILE *fp, WORD wVersion )
{
	short nRet;
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DBLOCK_ITEM);
	if(pOrg == NULL) return( -1 );

	/* Ver6.0まで */
	if( wVersion <  0x0620 ){
		nRet = get_PANEL_DBLOCK_ITEM_V6( pTo, fp, pOrg );
		return( nRet );
	}

	/* Ver6.2以降 */
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DBLOCK_ITEM,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DBLOCK_ITEM( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

short get_PANEL_DBLOCK_SET( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DBLOCK_SET);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DBLOCK_SET,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DBLOCK_SET( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_DBLK_NUM( void *pBuf )
{
	ASSERT(pBuf != NULL);

	DBLK_NUM	BufWk;
	char 		*pWk;
	memcpy( &BufWk, pBuf, sizeof(DBLK_NUM) );

	IPSSChgEndianAdr( &BufWk.addressUnit );
	IPSSChgEndianAdr( (ADDRESS_NUM *)&BufWk.numProp );
	IPSSChgEndianAdr( (ADDRESS_NUM *)&BufWk.numOfst );
	pWk = (char *)&BufWk.wUnitNo;
	pWk -= 4;
	IPSSChgEndian16( (short *)pWk );
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );	/* wUnitNo */
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );	/* wPadPage */
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );	/* wXpos */
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );	/* wYpos */
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );	/* BitFiled */

	IPSSChgEndianAdr( &BufWk.addressUVal );
	IPSSChgEndianAdr( &BufWk.addressLVal );

	memcpy( pBuf, &BufWk, sizeof(DBLK_NUM) );
}
void chg_DBLK_STR( void *pBuf )
{
	ASSERT(pBuf != NULL);

	DBLK_STR	BufWk;
	char 		*pWk;
	memcpy( &BufWk, pBuf, sizeof(DBLK_STR) );
	pWk = (char *)&BufWk.wLen;
	IPSSChgEndian16( (short *)pWk );
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );	/* wPadPage */
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );	/* wXpos */
	pWk += 2;
	IPSSChgEndian16( (short *)pWk );	/* wYpos */
	memcpy( pBuf, &BufWk, sizeof(DBLK_STR) );
}
void chg_DBLK_ONOFF( void *pBuf )
{
	ASSERT(pBuf != NULL);

	DBLK_ONOFF	BufWk;
	memcpy( &BufWk, pBuf, sizeof(DBLK_ONOFF) );
	IPSSChgEndian16( (short *)&BufWk );
	memcpy( pBuf, &BufWk, sizeof(DBLK_ONOFF) );
}

void chg_PANEL_DBLOCK( void *pBuf )
{
	PANEL_DBLOCK	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_DBLOCK) );
	IPSSChgEndian16( (short *)&BufWk.wVersion );
	IPSSChgEndian32( (long *)&BufWk.lItemNum );
	memcpy( pBuf, &BufWk, sizeof(PANEL_DBLOCK) );
}

void chg_PANEL_DBLOCK_ITEM( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_DBLOCK_ITEM_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_DBLOCK_ITEM) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian32( (long *)&BufWk.ulMaxRecord );
	IPSSChgEndianAdr( &BufWk.addressInterLock );
	for( i=0 ; i<DBLOCK_NAME_LEN ; i++ ){
		if( BufWk.szTitle[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szTitle[i] );
	}
	for( i=0 ; i<DBLOCK_FNAME_LEN ; i++ ){
		if ( BufWk.szFname[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szFname[i] );
	}
	IPSSChgEndian16( (short *)&BufWk.nRecordCommentNum );
	IPSSChgEndian16( (short *)&BufWk.nRecordCommentFormat );
	memcpy( pBuf, &BufWk, sizeof(PANEL_DBLOCK_ITEM) );
}

void chg_PANEL_DBLOCK_SET( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_DBLOCK_SET_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_DBLOCK_SET) );
	for( i=0 ; i<DBLOCK_NAME_LEN ; i++ ){
		if( BufWk.szField[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szField[i] );
	}
	IPSSChgEndianAdr( &BufWk.addressWrite );
	IPSSChgEndianAdr( &BufWk.addressRead );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( (short *)&BufWk.wFieldSize );
	IPSSChgEndian16( (short *)&BufWk.wKeyNo );
	memcpy( pBuf, &BufWk, sizeof(PANEL_DBLOCK_SET) );
}
