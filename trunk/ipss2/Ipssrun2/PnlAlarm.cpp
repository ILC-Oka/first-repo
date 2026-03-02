// ============================================================================
// @(h) PnlAlarm.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート

	PnlAlram.cpp ( from PnlComm.h + PnlAlram.h )

*/

#include "IPSSCommonInclude.h"
#include "pnlalarm.h"
#include "EndChg.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// Alarm file 構造
typedef struct _PANEL_ALARM_ITEM_END {
	ADDRESS_NUM adrressAlarm;	//アラームアドレス
	WORD wPriority;				//優先順位0～9999
	WORD wPage;					//ページ切換えページ
	WORD wColor;				//アラーム文字色
	unsigned short nBitFld1;	//ビットフィールド１
#ifdef UNICODE
	_TCHAR szAlarm[16][64];		//アラーム文字列
#else
	_TCHAR szAlarm[16][64*2];	//アラーム文字列
#endif
} PANEL_ALARM_ITEM_END,*PPANEL_ALARM_ITEM_END;

/// 2003.04.14 add NS Ver5.00対応
typedef struct _PANEL_ALARM_ITEM_V5_END {
	ADDRESS_NUM adrressAlarm;	///<アラームアドレス
	WORD wPriority;				///<優先順位0～9999
	WORD wPage;					///<ページ切換えページ
	WORD wColor;				///<アラーム文字色
	unsigned short nBitFld1;	///<ビットフィールド１
	short nMode;				///< 接点モード(0:A接/1:B接)
	WORD wCancelColor;			///< アラーム解除時文字色
	short nStringCnt[16];		///< アラーム文字列の銘板別サイズ(単位：バイト)
} PANEL_ALARM_ITEM_V5_END,*PPANEL_ALARM_ITEM_V5_END;

typedef struct _PANEL_ALARM_ITEM_V660_END {
	WORD nDocDisp;				//ドキュメント表示設定の有無
	WORD nDocNo;				//ドキュメント番号
} PANEL_ALARM_ITEM_V660_END,*PPANEL_ALARM_ITEM_V660_END;

typedef struct _PANEL_ALARM_ITEM_V700_END {
	unsigned short	nBitFld;	///<ビットフィールド
	WORD			wContents;	// 切換コンテンツ番号
} PANEL_ALARM_ITEM_V700_END,*PPANEL_ALARM_ITEM_V700_END;

/*[NSV710]2007.12.19 日本電産キョーリ対応*/
typedef struct _PANEL_ALARM_ITEM_V710_END {
	WORD			wTxtIndex;			/*表示文字列番号*/
} PANEL_ALARM_ITEM_V710_END,*PPANEL_ALARM_ITEM_V710_END;

/***************************************************************************/
void cpy_PANEL_ALARM_ITEM( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_ALARM_ITEM pOS9 = (PPANEL_ALARM_ITEM)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->adrressAlarm, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->wPriority, (void *)&pOrg[12], 2056 );
} /* PANEL_ALARM_ITEM ( Size = 2068 ) */

// 2003.04.14 add NS Ver5.0 対応
void cpy_PANEL_ALARM_ITEM_V5( void *pTo, void *pFrom ){

	ASSERT(pTo != NULL);

	PPANEL_ALARM_ITEM_V5 pOS9 = (PPANEL_ALARM_ITEM_V5)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->adrressAlarm, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->wPriority, (void *)&pOrg[12], 44 );
} /* PANEL_ALARM_ITEM_V5 ( Size = 56 ) */

void cpy_PANEL_ALARM_ITEM_V660(void *pTo, void *pFrom)
{
	ASSERT(pTo != NULL);

	PPANEL_ALARM_ITEM_RUN_V660 pOS9 = (PPANEL_ALARM_ITEM_RUN_V660)pTo;
	char *pOrg = (char *)pFrom;
	memcpy((void *)pOS9, (void *)pOrg, SZ_PANEL_ALARM_ITEM_V660);
} /* PANEL_ALARM_ITEM_RUN_V660 (Size = 4) */

void cpy_PANEL_ALARM_ITEM_V700(void *pTo, void *pFrom)
{
	ASSERT(pTo != NULL);

	PPANEL_ALARM_ITEM_RUN_V700 pOS9 = (PPANEL_ALARM_ITEM_RUN_V700)pTo;
	char *pOrg = (char *)pFrom;
	memcpy((void *)pOS9, (void *)pOrg, SZ_PANEL_ALARM_ITEM_V700);
} /* PANEL_ALARM_ITEM_RUN_V700 (Size = 4) */

/*[NSV710]2007.12.20 日本電産キョーリ対応*/
void cpy_PANEL_ALARM_ITEM_V710(void *pTo, void *pFrom)
{
	ASSERT(pTo != NULL);

	PPANEL_ALARM_ITEM_FILE_V710 pOS9 = (PPANEL_ALARM_ITEM_FILE_V710)pTo;
	char *pOrg = (char *)pFrom;
	memcpy((void *)pOS9, (void *)pOrg, SZ_PANEL_ALARM_ITEM_FILE_V710);
} /* PANEL_ALARM_ITEM_RUN_V710 (Size = 2) */

void cpy_PANEL_ALARM( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_ALARM pOS9 = (PPANEL_ALARM)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->lItemNum, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->lang, (void *)&pOrg[6], 4 );
	for( short i=0 ; i<16 ; i++ ){
		cpy_PANEL_FONT( &pOS9->pFont[i], (void *)&pOrg[10+(i*72)] );
	}
} /* PANEL_ALARM ( Size = 1162 ) */

/// 2003.04.14 add NS Ver5対応(ﾌｫﾝﾄ情報前まで)
void cpy_PANEL_ALARM_V5_1( void *pTo, void *pFrom ){

	ASSERT(pTo != NULL);

	PPANEL_ALARM_V5 pOS9 = (PPANEL_ALARM_V5)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->lItemNum, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->lang, (void *)&pOrg[6], 4 );
} /* PANEL_ALARM_V5 ( Size = 10 ) */

/// 2003.04.15 add NS Ver5対応(ﾌｫﾝﾄ情報以降)
void cpy_PANEL_ALARM_V5_2( void *pTo, void *pFrom, long lItemNum, long lang ){
	PPANEL_ALARM_V5 pOS9 = (PPANEL_ALARM_V5)pTo;
	char *pOrg = (char *)pFrom;
	for( short i=0 ; i<lang ; i++ ){
		cpy_PANEL_FONT( &pOS9->pFont[i], (void *)&pOrg[10+(i*72)] );
	}
	memcpy( (void *)&pOS9->lIndex, (void *)&pOrg[1162], (4*lItemNum) );
} /* PANEL_ALARM_V5 ( Size = 72*lang(0-16)+4*lItemNum(0-500) ) */


void cpy_PANEL_ALARM_DATA( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_ALARM_DATA pOS9 = (PPANEL_ALARM_DATA)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wID, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->fTimeOn, (void *)&pOrg[2], 14 );
	memcpy( (void *)&pOS9->ulOnCnt, (void *)&pOrg[16], 4 );
	for( short i=0 ; i<3 ; i++ ){
		cpy_NUM_NUM( &pOS9->dOpt[i], (void *)&pOrg[20+(i*10)] );
	}
} /* PANEL_ALARM_DATA ( Size = 50 ) */


void cpy_PANEL_ALARM_ITEM_RUN( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_ALARM_ITEM_RUN pOS9 = (PPANEL_ALARM_ITEM_RUN)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressAlarm, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->wPriority, (void *)&pOrg[12], 10 );
	memcpy( (void *)&pOS9->ulOnCnt, (void *)&pOrg[22], 4 );
	memcpy( (void *)&pOS9->fTimeOn, (void *)&pOrg[26], 4 );
	memcpy( (void *)&pOS9->fTimeOff, (void *)&pOrg[30], 4 );
	memcpy( (void *)&pOS9->fTimeConfirm, (void *)&pOrg[34], 4 );
	cpy_NUM_NUM_RUN( &pOS9->numrAlarm, (void *)&pOrg[38] );
	for( short i=0 ; i<3 ; i++ ){
		cpy_NUM_NUM( &pOS9->dOpt[i], (void *)&pOrg[50+(i*10)] );
	}
} /* PANEL_ALARM_ITEM_RUN ( Size = 80 ) */


void cpy_PANEL_ALARM_RUN( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_ALARM_RUN pOS9 = (PPANEL_ALARM_RUN)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->lItemNum, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->lang, (void *)&pOrg[6], 4 );
	for( short i=0 ; i<16 ; i++ ){
		cpy_PANEL_FONT( &pOS9->pFont[i], (void *)&pOrg[10+(i*72)] );
	}
	memcpy( (void *)&pOS9->pItem, (void *)&pOrg[1162], 4 );
	memcpy( (void *)&pOS9->nHeadAlarm[0], (void *)&pOrg[1166], 4 );
	memcpy( (void *)&pOS9->nMaxAlarm[0], (void *)&pOrg[1170], 4 );
	memcpy( (void *)&pOS9->nAlarmCnt[0], (void *)&pOrg[1174], 4 );
	memcpy( (void *)&pOS9->wFlag, (void *)&pOrg[1178], 2 );
	for( short i=0 ; i<3 ; i++ ){
		cpy_ADDRESS_NUM( &pOS9->addrOpt[i], (void *)&pOrg[1180+(i*12)] );
	}
	for( short i=0 ; i<3 ; i++ ){
		cpy_NUM_NUM_RUN( &pOS9->numrOpt[i], (void *)&pOrg[1216+(i*12)] );
	}
	for( short i=0 ; i<2 ; i++ ){
		memcpy( (void *)&pOS9->pData[i], (void *)&pOrg[1252+(i*4)], 4 );
	}
	cpy_ADDRESS_NUM( &pOS9->addressSaveCtrl, (void *)&pOrg[1260] );
	cpy_NUM_NUM_RUN( &pOS9->numrSaveCtrl, (void *)&pOrg[1272] );
} /* PANEL_ALARM_RUN ( Size = 1284 ) */


void cpy_PANEL_ALARM_PARAMETER( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PANEL_ALARM_PARAMETER *pOS9 = (PANEL_ALARM_PARAMETER *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
} /* PANEL_ALARM_PARAMETER ( Size = 2 ) */


/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_ALARM( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_ALARM);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_ALARM,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_ALARM( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

short get_PANEL_ALARM_ITEM( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_ALARM_ITEM);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_ALARM_ITEM,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_ALARM_ITEM( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

// 2003.04.14 add V5ﾃﾞｰﾀﾌｫｰﾏｯﾄ用(ﾌｫﾝﾄ情報前まで)
short get_PANEL_ALARM_V5_1( void *pTo, FILE *fp )
{
	ASSERT(pTo != NULL);

	char *pOrg;
	long lang,lItemNum;
	int		i;
	pOrg = (char *)calloc(1,SZ_PANEL_ALARM_V5);
	if(pOrg == NULL) return( -1 );

	/// ヘッダ部を読み出す(言語数のところまで）
	if ( IPSSfread_sh(pOrg,2,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}
	if ( IPSSfread_sh(&pOrg[2],8,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}
	cpy_PANEL_ALARM_V5_1( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

// 2003.04.14 add V5ﾃﾞｰﾀﾌｫｰﾏｯﾄ用(ﾌｫﾝﾄ情報以降)
short get_PANEL_ALARM_V5_2( void *pTo, FILE *fp, long lItemNum, long lang )
{
	ASSERT(pTo != NULL);

	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_ALARM_V5);
	if(pOrg == NULL) return( -1 );

	if ( IPSSfread_sh(&pOrg[10],72,lang,fp) != (unsigned int)lang ){
		free(pOrg);
		return( -2 );
	}

	if ( IPSSfread_sh(&pOrg[1162],4,lItemNum,fp) != (unsigned int)lItemNum ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_ALARM_V5_2( (void *)pTo, (void *)pOrg, lItemNum, lang );

	free( pOrg );
	return( 1 );
}


// 2003.04.14 add V5ﾃﾞｰﾀﾌｫｰﾏｯﾄ用
short get_PANEL_ALARM_ITEM_V5( void *pTo, FILE *fp )
{
	ASSERT(pTo != NULL);

	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_ALARM_ITEM_V5);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_ALARM_ITEM_V5,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_ALARM_ITEM_V5( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

short get_PANEL_ALARM_ITEM_V660(void *pTo, FILE *fp)
{
	ASSERT(pTo != NULL);

	char	*pOrg = NULL;
	//バッファ確保
	pOrg = (char *)calloc(1,SZ_PANEL_ALARM_ITEM_V660);
	if (pOrg == NULL) return( -1 );
	//バッファ初期化
	memset(pOrg, '\0', SZ_PANEL_ALARM_ITEM_V660);
	//ファイルからデータ読み込み
	if (IPSSfread_sh(pOrg, SZ_PANEL_ALARM_ITEM_V660, 1, fp) != 1)
	{
		free(pOrg);
		return( -2 );
	}
	//バッファにデータコピー
	cpy_PANEL_ALARM_ITEM_V660((void *)pTo, (void *)pOrg);
	//確保したバッファを解放
	free( pOrg );

	return( 1 );
}

short get_PANEL_ALARM_ITEM_V700( void *pTo, FILE *fp )
{
	ASSERT(pTo != NULL);

	char	*pOrg = NULL;
	//バッファ確保
	pOrg = (char *)calloc(1,SZ_PANEL_ALARM_ITEM_V700);
	if(pOrg == NULL) return( -1 );
	//バッファ初期化
	memset(pOrg, '\0', SZ_PANEL_ALARM_ITEM_V700);
	//ファイルからデータ読み込み
	if (IPSSfread_sh(pOrg, SZ_PANEL_ALARM_ITEM_V700, 1, fp) != 1)
	{
		free(pOrg);
		return( -2 );
	}
	//バッファにデータコピー
	cpy_PANEL_ALARM_ITEM_V700( (void *)pTo, (void *)pOrg );
	//確保したバッファを解放
	free( pOrg );

	return( 1 );
}

/*[NSV710]2007.12.20 日本電産キョーリ対応*/
short get_PANEL_ALARM_ITEM_V710(void *pTo, FILE *fp)
{
	ASSERT(pTo != NULL);

	char	*pOrg = NULL;
	//バッファ確保
	pOrg = (char *)calloc(1, SZ_PANEL_ALARM_ITEM_FILE_V710);
	if (pOrg == NULL) {
		return(-1);
	}
	//バッファ初期化
	memset(pOrg, '\0', SZ_PANEL_ALARM_ITEM_FILE_V710);
	//ファイルからデータ読み込み
	if (IPSSfread_sh(pOrg, SZ_PANEL_ALARM_ITEM_FILE_V710, 1, fp) != 1)
	{
		free(pOrg);
		return(-2);
	}
	//バッファにデータコピー
	cpy_PANEL_ALARM_ITEM_V710((void *)pTo, (void *)pOrg);
	//確保したバッファを解放
	free(pOrg);

	return(1);
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_ALARM( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short i;
	short j;
	PANEL_ALARM	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_ALARM) );
	IPSSChgEndian16( (short *)&BufWk.wVersion );
	IPSSChgEndian32( (long *)&BufWk.lItemNum );
	IPSSChgEndian32( (long *)&BufWk.lang );
	for( i=0 ; i<BufWk.lang ; i++ ){
		for( short j=0 ; j<FONT_NAME_LENGTH ; j++ ){
			IPSSChgEndian16( (short *)&BufWk.pFont[i].szFontName[j] );
		}
		IPSSChgEndian16( &BufWk.pFont[i].nFontPoint );
		IPSSChgEndian16( (short *)&BufWk.pFont[i].wFontStyle );
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_ALARM) );
}

/// 2003.04.14 add NS Ver5対応
void chg_PANEL_ALARM_V5_1( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short i;
	short j;
	PANEL_ALARM_V5	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_ALARM_V5) );
	IPSSChgEndian16( (short *)&BufWk.wVersion );
	IPSSChgEndian32( (long *)&BufWk.lItemNum );
	IPSSChgEndian32( (long *)&BufWk.lang );
	
	memcpy( pBuf, &BufWk, sizeof(PANEL_ALARM_V5) );
}

/// 2003.04.14 add NS Ver5対応
void chg_PANEL_ALARM_V5_2( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short i;
	short j;
	PANEL_ALARM_V5	*p=(PPANEL_ALARM_V5)pBuf;
	PANEL_ALARM_V5	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_ALARM_V5) );
	for( i=0 ; i<BufWk.lang ; i++ ){
		for( short j=0 ; j<FONT_NAME_LENGTH ; j++ ){
			IPSSChgEndian16( (short *)&BufWk.pFont[i].szFontName[j] );
		}
		IPSSChgEndian16( &BufWk.pFont[i].nFontPoint );
		IPSSChgEndian16( (short *)&BufWk.pFont[i].wFontStyle );
	}
	for( i=0 ; i<BufWk.lItemNum ; i++ ){
		IPSSChgEndian32( (long *)&BufWk.lIndex[i] );
	}
	
	memcpy( p->pFont, &BufWk.pFont, sizeof(PANEL_ALARM_V5)-10 );
}

void cpy_PANEL_ALARM_LOGHEADER( void *pTo, void *pFrom ){
	PPANEL_ALARM_LOGHEADER pOS9 = (PPANEL_ALARM_LOGHEADER)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->lSize[0], (void *)&pOrg[4], 8 );
	memcpy( (void *)&pOS9->lOneRecordSize, (void *)&pOrg[12], 4 );
	memcpy( (void *)&pOS9->wFlag, (void *)&pOrg[16], 4 );
	memcpy( (void *)&pOS9->dummy[0], (void *)&pOrg[20], 12 );
} /* PANEL_ALARM_LOGHEADER ( Size = 32 ) */

void chg_PANEL_ALARM_ITEM( void *pBuf ){
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_ALARM_ITEM_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_ALARM_ITEM) );
	IPSSChgEndianAdr( &BufWk.adrressAlarm );
	IPSSChgEndian16( (short *)&BufWk.wPriority );
	IPSSChgEndian16( (short *)&BufWk.wPage );
	IPSSChgEndian16( (short *)&BufWk.wColor );
	IPSSChgEndian16( (short *)&BufWk.nBitFld1 );
	for( i=0 ; i<16 ; i++ ){
		for( j=0 ; j<64 ; j++ ){
			IPSSChgEndian16( (short *)&BufWk.szAlarm[i][j] );
		}
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_ALARM_ITEM) );
}

/// 2003.04.14 add NS Ver5.00 対応
void chg_PANEL_ALARM_ITEM_V5( void *pBuf ){

	ASSERT(pBuf != NULL);

	short	i;
	PANEL_ALARM_ITEM_V5_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_ALARM_ITEM_V5_END) );
	IPSSChgEndianAdr( &BufWk.adrressAlarm );
	IPSSChgEndian16( (short *)&BufWk.wPriority );
	IPSSChgEndian16( (short *)&BufWk.wPage );
	IPSSChgEndian16( (short *)&BufWk.wColor );
	IPSSChgEndian16( (short *)&BufWk.nBitFld1 );
	IPSSChgEndian16( (short *)&BufWk.nMode );
	IPSSChgEndian16( (short *)&BufWk.wCancelColor );
	for(i=0;i<16;i++){
		IPSSChgEndian16( (short *)&BufWk.nStringCnt[i] );
	}
	
	memcpy( pBuf, &BufWk, sizeof(PANEL_ALARM_ITEM_V5_END) );
}

void chg_PANEL_ALARM_ITEM_V660(void *pBuf)
{
	ASSERT(pBuf != NULL);

	PANEL_ALARM_ITEM_V660_END		BufWk;
	memcpy(&BufWk, pBuf, sizeof(PANEL_ALARM_ITEM_V660_END));
	IPSSChgEndian16((short *)&BufWk.nDocDisp);
	IPSSChgEndian16((short *)&BufWk.nDocNo);
	memcpy(pBuf, &BufWk, sizeof(PANEL_ALARM_ITEM_V660_END));
}

void chg_PANEL_ALARM_ITEM_V700(void *pBuf)
{
	ASSERT(pBuf != NULL);

	PANEL_ALARM_ITEM_V700_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_ALARM_ITEM_V700_END) );
	IPSSChgEndian16((short *)&BufWk.nBitFld);
	IPSSChgEndian16( (short *)&BufWk.wContents );
	memcpy( pBuf, &BufWk, sizeof(PANEL_ALARM_ITEM_V700_END) );
}

/*[NSV710]2007.12.20 日本電産キョーリ対応*/
void chg_PANEL_ALARM_ITEM_V710(void *pBuf)
{
	ASSERT(pBuf != NULL);

	PANEL_ALARM_ITEM_V710_END	BufWk;
	memcpy(&BufWk, pBuf, sizeof(PANEL_ALARM_ITEM_V710_END));
	IPSSChgEndian16((short *)&BufWk.wTxtIndex);
	memcpy(pBuf, &BufWk, sizeof(PANEL_ALARM_ITEM_V710_END));
}

