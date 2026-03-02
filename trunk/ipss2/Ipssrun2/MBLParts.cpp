// ============================================================================
// @(h) MBLParts.cpp
/*
	INTACORE
		構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

#include "IPSSCommonInclude.h"
#include "StructMBLParts.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_PARTS（マルチファンクション部品情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_STRUCT( char** ppData, WORD* pwStructSize, FILE* fp )
{
	char* pData = NULL;

	if( ppData == NULL || pwStructSize == NULL || fp == NULL ){
		return -2;
	}

	if( IPSSfread_sh( pwStructSize, sizeof( WORD ), 1, fp ) != 1 ){
		return -2;
	}

	IPSSChgEndian16( ( short* )pwStructSize );

	pData = ( char* )calloc( 1, *pwStructSize );
	if( pData == NULL ){
		return -1;
	}
	if( *pwStructSize > sizeof( WORD ) ){
		if( IPSSfread_sh( &pData[sizeof( WORD )], *pwStructSize - sizeof( WORD ), 1, fp ) != 1 ){
			free( pData );
			return -2;
		}
	}
	
	memcpy( pData, pwStructSize, sizeof( WORD ) );
	*ppData = pData;

	return 1;
}


//////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_PARTS（マルチファンクション部品のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_PARTS( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_PARTS_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_PARTS_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->szLibName[0], ( void* )&pOrg[2], 52 );
	memcpy( ( void* )&pOS9->dwUserDataSize, ( void* )&pOrg[54], 4 );
	memcpy( ( void* )&pOS9->pvUserData, ( void* )&pOrg[58], 4 );
	memcpy( ( void* )&pOS9->szComment[0], ( void* )&pOrg[62], 66 );
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[128], 2 );
	memcpy( ( void* )&pOS9->nBitFld2, ( void* )&pOrg[130], 2 );
	memcpy( ( void* )&pOS9->wShapeType, ( void* )&pOrg[132], 2 );
	memcpy( ( void* )&pOS9->wDispType, ( void* )&pOrg[134], 2 );
	memcpy( ( void* )&pOS9->wColorNum, ( void* )&pOrg[136], 2 );
	memcpy( ( void* )&pOS9->wShapeNum, ( void* )&pOrg[138], 2 );
	memcpy( ( void* )&pOS9->wLabelNum, ( void* )&pOrg[140], 2 );
	memcpy( ( void* )&pOS9->wLabelFileNum, ( void* )&pOrg[142], 2 );
	memcpy( ( void* )&pOS9->wShapeFileNum, ( void* )&pOrg[144], 2 );
	memcpy( ( void* )&pOS9->wTxtIndexNum, ( void* )&pOrg[146], 2 );
	memcpy( ( void* )&pOS9->wKey, ( void* )&pOrg[148], 2 );
	memcpy( ( void* )&pOS9->wFlickerIndex, ( void* )&pOrg[150], 2 );
	memcpy( ( void* )&pOS9->wOutlineCol, ( void* )&pOrg[152], 6 );
	memcpy( ( void* )&pOS9->wType, ( void* )&pOrg[158], 2 );
	memcpy( ( void* )&pOS9->wGroupIndex, ( void* )&pOrg[160], 2 );	
	cpy_ADDRESS_NUM( &pOS9->addrDisp1,  (void *)&pOrg[162] );
	cpy_ADDRESS_NUM( &pOS9->addrDisp2,  (void *)&pOrg[174] );
	cpy_ADDRESS_NUM( &pOS9->addrCompare,  (void *)&pOrg[186] );
	cpy_ADDRESS_NUM( &pOS9->addrChangeCaption,  (void *)&pOrg[198] );
	cpy_ADDRESS_NUM( &pOS9->addrCaptionColor,  (void *)&pOrg[210] );
	cpy_ADDRESS_NUM( &pOS9->addrFlicker,  (void *)&pOrg[222] );
	cpy_ADDRESS_NUM( &pOS9->addrInput,  (void *)&pOrg[234] );
	cpy_ADDRESS_NUM( &pOS9->addrDisp,  (void *)&pOrg[246] );
	cpy_ADDRESS_NUM( &pOS9->addrFrame,  (void *)&pOrg[258] );
	memcpy( ( void* )&pOS9->ppnlTouch, ( void* )&pOrg[270], 4 );
	memcpy( ( void* )&pOS9->ppnlTouchOn, ( void* )&pOrg[274], 4 );
	memcpy( ( void* )&pOS9->ppnlTouchOff, ( void* )&pOrg[278], 4 );
	memcpy( ( void* )&pOS9->ppnlValueChange, ( void* )&pOrg[282], 4 );
	memcpy( ( void* )&pOS9->ppnlColor, ( void* )&pOrg[286], 4 );
	memcpy( ( void* )&pOS9->ppnlShapeFile, ( void* )&pOrg[290], 4 );
	memcpy( ( void* )&pOS9->ppnlShape, ( void* )&pOrg[294], 4 );
	memcpy( ( void* )&pOS9->ppnlCaption, ( void* )&pOrg[298], 4 );
	memcpy( ( void* )&pOS9->ppnlCaptionFile, ( void* )&pOrg[302], 4 );
	memcpy( ( void* )&pOS9->ppnlTxtIndex, ( void* )&pOrg[306], 4 );
	memcpy( ( void* )&pOS9->xxx, ( void* )&pOrg[310], 4 );

} /* PANEL_MULTIFUNC_PARTS ( Size = 314 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_PARTS（マルチファンクション部品情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_PARTS( void *pTo, FILE *fp )
{
	char *pOrg;
	WORD wStructSize;
	short nRet;

	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_PARTS( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_PARTS（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_PARTS( void *pBuf )
{
	PANEL_MULTIFUNC_PARTS_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_PARTS_END ) );
	for( i = 0 ; i < BUTTON_LIBNAME_LENGTH; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ){
			break;
		}
		IPSSChgEndian16( ( short* )&BufWk.szLibName[i] );
	}
	IPSSChgEndian32( ( long* )&BufWk.dwUserDataSize );
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld2 );
	IPSSChgEndian16( ( short* )&BufWk.wShapeType );
	IPSSChgEndian16( ( short* )&BufWk.wDispType );
	IPSSChgEndian16( ( short* )&BufWk.wColorNum );
	IPSSChgEndian16( ( short* )&BufWk.wShapeNum );
	IPSSChgEndian16( ( short* )&BufWk.wLabelNum );
	IPSSChgEndian16( ( short* )&BufWk.wLabelFileNum );
	IPSSChgEndian16( ( short* )&BufWk.wShapeFileNum );
	IPSSChgEndian16( ( short* )&BufWk.wTxtIndexNum );
	IPSSChgEndian16( ( short* )&BufWk.wKey );
	IPSSChgEndian16( ( short* )&BufWk.wFlickerIndex );
	for( i = 0; i < 3; i++ ){
		IPSSChgEndian16( ( short* )&BufWk.wOutlineCol[i] );
	}
	IPSSChgEndian16( ( short* )&BufWk.wType );
	IPSSChgEndian16( ( short* )&BufWk.wGroupIndex );
	IPSSChgEndianAdr( &BufWk.addrDisp1 );
	IPSSChgEndianAdr( &BufWk.addrDisp2 );
	IPSSChgEndianAdr( &BufWk.addrCompare );
	IPSSChgEndianAdr( &BufWk.addrChangeCaption );
	IPSSChgEndianAdr( &BufWk.addrCaptionColor );
	IPSSChgEndianAdr( &BufWk.addrFlicker );
	IPSSChgEndianAdr( &BufWk.addrInput );
	IPSSChgEndianAdr( &BufWk.addrDisp );
	IPSSChgEndianAdr( &BufWk.addrFrame );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_PARTS_END ) );

	return;
}



//////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_TOUCH（タッチ情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_TOUCH( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_TOUCH_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_TOUCH_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->nBitFld, ( void* )&pOrg[2], 2 );
	memcpy( ( void* )&pOS9->ulTimeTouchAgainStart, ( void* )&pOrg[4], 4 );
	memcpy( ( void* )&pOS9->ulTimeTouchAgainEnd, ( void* )&pOrg[8], 4 );	

} /* PANEL_MULTIFUNC_TOUCH ( Size = 12 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_TOUCH（タッチ情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_TOUCH( void *pTo, FILE *fp )
{
	char *pOrg;
	WORD wStructSize;
	short nRet;

	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_TOUCH( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_TOUCH（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_TOUCH( void *pBuf )
{
	PANEL_MULTIFUNC_TOUCH_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_TOUCH_END ) );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld );
	IPSSChgEndian32( ( long* )&BufWk.ulTimeTouchAgainStart );
	IPSSChgEndian32( ( long* )&BufWk.ulTimeTouchAgainEnd );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_TOUCH_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_TOUCHON（タッチON情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_TOUCHON( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_TOUCHON_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_TOUCHON_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->nBitFld, ( void* )&pOrg[2], 2 );
	memcpy( ( void* )&pOS9->ulTimeOnDelay, ( void* )&pOrg[4], 4 );
	memcpy( ( void* )&pOS9->wNum, ( void* )&pOrg[8], 2 );	
	memcpy( ( void* )&pOS9->pwFuncID, ( void* )&pOrg[10], 4 );
	memcpy( ( void* )&pOS9->pppnlFunc, ( void* )&pOrg[14], 4 );

} /* PANEL_MULTIFUNC_TOUCHON ( Size = 18 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_TOUCHON（タッチON情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_TOUCHON( void *pTo, FILE *fp )
{
	char *pOrg;
	WORD wStructSize;
	short nRet;

	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_TOUCHON( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_TOUCHON（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_TOUCHON( void *pBuf )
{
	PANEL_MULTIFUNC_TOUCHON_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_TOUCHON_END ) );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld );
	IPSSChgEndian32( ( long* )&BufWk.ulTimeOnDelay );
	IPSSChgEndian16( ( short* )&BufWk.wNum );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_TOUCHON_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_TOUCHOFF（タッチOFF情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_TOUCHOFF( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_TOUCHOFF_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_TOUCHOFF_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->nBitFld, ( void* )&pOrg[2], 2 );
	memcpy( ( void* )&pOS9->ulTimeOffDelay, ( void* )&pOrg[4], 4 );
	memcpy( ( void* )&pOS9->wNum, ( void* )&pOrg[8], 2 );	
	memcpy( ( void* )&pOS9->pwFuncID, ( void* )&pOrg[10], 4 );
	memcpy( ( void* )&pOS9->pppnlFunc, ( void* )&pOrg[14], 4 );
	
} /* PANEL_MULTIFUNC_TOUCHOFF ( Size = 18 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_TOUCHOFF（タッチOFF情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_TOUCHOFF( void *pTo, FILE *fp )
{
	char *pOrg;
	WORD wStructSize;
	short nRet;

	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_TOUCHOFF( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_TOUCHOFF（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_TOUCHOFF( void *pBuf )
{
	PANEL_MULTIFUNC_TOUCHOFF_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_TOUCHOFF_END ) );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld );
	IPSSChgEndian32( ( long* )&BufWk.ulTimeOffDelay );
	IPSSChgEndian16( ( short* )&BufWk.wNum );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_TOUCHOFF_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_VALUECHANGE（値変化時情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_VALUECHANGE( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_VALUECHANGE_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_VALUECHANGE_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->wType, ( void* )&pOrg[2], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrTrigger,  (void *)&pOrg[4] );
	memcpy( ( void* )&pOS9->nBitFld, ( void* )&pOrg[16], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrValue,  (void *)&pOrg[18] );	
	memcpy( ( void* )&pOS9->wNum, ( void* )&pOrg[30], 2 );
	memcpy( ( void* )&pOS9->pwFuncID, ( void* )&pOrg[32], 4 );
	memcpy( ( void* )&pOS9->pppnlFunc, ( void* )&pOrg[36], 4 );
	
} /* PANEL_MULTIFUNC_VALUECHANGE ( Size = 40 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_VALUECHANGE（値変化時情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_VALUECHANGE( void *pTo, FILE *fp )
{
	char *pOrg;
	WORD wStructSize;
	short nRet;

	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_VALUECHANGE( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_VALUECHANGE（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_VALUECHANGE( void *pBuf )
{
	PANEL_MULTIFUNC_VALUECHANGE_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_VALUECHANGE_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wType );
	IPSSChgEndianAdr( &BufWk.addrTrigger );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld );
	IPSSChgEndianAdr( &BufWk.addrValue );
	IPSSChgEndian16( ( short* )&BufWk.wNum );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_VALUECHANGE_END ) );

	return;
}



/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_COLOR（色情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_COLOR( void *pTo, void *pFrom )
{
	PPANEL_MULTIFUNC_COLOR_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_COLOR_END )pTo;
	pOrg = ( char* )pFrom;

	memcpy( ( void* )&pOS9->wIndex, ( void* )&pOrg[0], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrColor,  (void *)&pOrg[2] );	
	
} /* PANEL_MULTIFUNC_COLOR ( Size = 14 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_COLOR（色情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_COLOR( void *pTo, FILE *fp )
{
	char* pOrg = NULL;
	
	pOrg = ( char* )calloc( 1, SZ_MULTIFUNC_COLOR );
	if( pOrg == NULL ){
		return -1;
	}
	if( IPSSfread_sh( pOrg, SZ_MULTIFUNC_COLOR, 1, fp ) != 1 ){
		free( pOrg );
		return -2;
	}

	cpy_PANEL_MULTIFUNC_COLOR( ( void* )pTo, ( void* )pOrg );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_COLOR（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_COLOR( void *pBuf )
{
	PANEL_MULTIFUNC_COLOR_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_COLOR_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wIndex );
	IPSSChgEndianAdr( &BufWk.addrColor );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_COLOR_END ) );

	return;
}

/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_WORDDATA（WORD値情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_WORDDATA( void *pTo, void *pFrom )
{
	PPANEL_MULTIFUNC_WORDDATA_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_WORDDATA_END )pTo;
	pOrg = ( char* )pFrom;

	memcpy( ( void* )&pOS9->wIndex, ( void* )&pOrg[0], 2 );
	memcpy( ( void* )&pOS9->wData, ( void* )&pOrg[2], 2 );

} /* PANEL_MULTIFUNC_WORDATA ( Size = 4 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_WORDDATA（WORD値情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_WORDDATA( void *pTo, FILE *fp )
{
	char* pOrg = NULL;
	
	pOrg = ( char* )calloc( 1, SZ_MULTIFUNC_WORDDATA );
	if( pOrg == NULL ){
		return -1;
	}
	if( IPSSfread_sh( pOrg, SZ_MULTIFUNC_WORDDATA, 1, fp ) != 1 ){
		free( pOrg );
		return -2;
	}

	cpy_PANEL_MULTIFUNC_WORDDATA( ( void* )pTo, ( void* )pOrg );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_WORDDATA（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_WORDDATA( void *pBuf )
{
	PANEL_MULTIFUNC_WORDDATA_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_WORDDATA_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wIndex );
	IPSSChgEndian16( ( short* )&BufWk.wData );	
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_WORDDATA_END ) );

	return;
}

/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_ALARMCTRL（アラーム制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_ALARMCTRL( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_ALARMCTRL_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_ALARMCTRL_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[2], 2 );
	memcpy( ( void* )&pOS9->wPartsID, ( void* )&pOrg[4], 2 );		
	
} /* PANEL_MULTIFUNC_ALARMCTRL ( Size = 6 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_ALARMCTRL（アラーム制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_ALARMCTRL( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_ALARMCTRL( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_ALARMCTRL（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_ALARMCTRL( void *pBuf )
{
	PANEL_MULTIFUNC_ALARMCTRL_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_ALARMCTRL_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	IPSSChgEndian16( ( short* )&BufWk.wPartsID );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_ALARMCTRL_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_BITSET（ビットセット情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_BITSET( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_BITSET_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_BITSET_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[2], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrWrite,  (void *)&pOrg[4] );		
	
} /* PANEL_MULTIFUNC_FILE ( Size = 16 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_BITSET（ビットセット情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_BITSET( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_BITSET( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_BITSET（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_BITSET( void *pBuf )
{
	PANEL_MULTIFUNC_BITSET_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_BITSET_END ) );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addrWrite );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_BITSET_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_BUZZER（ブザー制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_BUZZER( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_BUZZER_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_BUZZER_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[2], 2 );	
	
} /* PANEL_MULTIFUNC_FILE ( Size = 4 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_BUZZER（ビットセット情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_BUZZER( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_BUZZER( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_BUZZER（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_BUZZER( void *pBuf )
{
	PANEL_MULTIFUNC_BUZZER_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_BUZZER_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_BUZZER_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_CONFIRM（確認ダイアログ情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_CONFIRM( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_CONFIRM_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_CONFIRM_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->wConfID, ( void* )&pOrg[2], 2 );	
	
} /* PANEL_MULTIFUNC_CONFIRM ( Size = 4 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_CONFIRM（確認ダイアログ情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_CONFIRM( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_CONFIRM( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_CONFIRM（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_CONFIRM( void *pBuf )
{
	PANEL_MULTIFUNC_CONFIRM_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_CONFIRM_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wConfID );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_CONFIRM_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_DBLKCRL（データブロック制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_DBLKCTRL( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_DBLKCTRL_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_DBLKCTRL_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[2], 2 );	
	
} /* PANEL_MULTIFUNC_DBLKCTRL ( Size = 8 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_DBLKCTRL（データブロック制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_DBLKCTRL( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;

	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}
	cpy_PANEL_MULTIFUNC_DBLKCTRL( ( void* )pTo, ( void* )pOrg, wStructSize );
	
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_DBLKCTRL（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_DBLKCTRL( void *pBuf )
{
	PANEL_MULTIFUNC_DBLKCTRL_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_DBLKCTRL_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_DBLKCTRL_END ) );

	return;
}

/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_DBLK_DIRECT（データブロック制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_DBLK_DIRECT( void *pTo, void *pFrom )
{
	PPANEL_DBLK_DIRECT_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_DBLK_DIRECT_END )pTo;
	pOrg = ( char* )pFrom;

	memcpy( ( void* )&pOS9->nFunc, ( void* )&pOrg[0], 2 );
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[2], 2 );
	memcpy( ( void* )&pOS9->nGroupNo, ( void* )&pOrg[4], 2 );
	memcpy( ( void* )&pOS9->nRecordNo, ( void* )&pOrg[6], 2 );
	memcpy( ( void* )&pOS9->nFilePlace, ( void* )&pOrg[8], 2 );
	memcpy( ( void* )&pOS9->nFileSave, ( void* )&pOrg[10], 2 );
	memcpy( ( void* )&pOS9->pDirectAddress, ( void* )&pOrg[12], 4 );

	
} /* PANEL_MULTIFUNC_DBLK_DIRECT ( Size = 16 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_DBLK_DIRECT（データブロック制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_DBLK_DIRECT( void *pTo, FILE *fp )
{
	char* pOrg = NULL;

	pOrg = ( char* )calloc( 1, SZ_MULTIFUNC_DBLK_DIRECT );
	if( pOrg == NULL ){
		return -1;
	}
	if( IPSSfread_sh( pOrg, SZ_MULTIFUNC_DBLK_DIRECT, 1, fp ) != 1 ){
		free( pOrg );
		return -2;
	}

	cpy_PANEL_MULTIFUNC_DBLK_DIRECT( ( void* )pTo, ( void* )pOrg );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_DBLK_DIRECT（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_DBLK_DIRECT( void *pBuf )
{
	PANEL_DBLK_DIRECT_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_DBLK_DIRECT_END ) );
	IPSSChgEndian16( ( short* )&BufWk.nFunc );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	IPSSChgEndian16( ( short* )&BufWk.nGroupNo );
	IPSSChgEndian16( ( short* )&BufWk.nRecordNo );
	IPSSChgEndian16( ( short* )&BufWk.nFilePlace );
	IPSSChgEndian16( ( short* )&BufWk.nFileSave );
	memcpy( pBuf, &BufWk, sizeof( PANEL_DBLK_DIRECT_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_DBLK_INDIRECT（データブロック制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_DBLK_INDIRECT( void *pTo, void *pFrom )
{
	PPANEL_DBLK_INDIRECT_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_DBLK_INDIRECT_END )pTo;
	pOrg = ( char* )pFrom;

	memcpy( ( void* )&pOS9->nFunc, ( void* )&pOrg[0], 2 );
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[2], 2 );
	memcpy( ( void* )&pOS9->nGroupNo, ( void* )&pOrg[4], 2 );
	memcpy( ( void* )&pOS9->nRecordNo, ( void* )&pOrg[6], 2 );
	memcpy( ( void* )&pOS9->nFilePlace, ( void* )&pOrg[8], 2 );
	memcpy( ( void* )&pOS9->nFileSave, ( void* )&pOrg[10], 2 );
	memcpy( ( void* )&pOS9->pIndirectAddress, ( void* )&pOrg[12], 4 );
	
} /* PANEL_MULTIFUNC_DBLK_INDIRECT ( Size = 16 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_DBLK_INDIRECT（データブロック制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_DBLK_INDIRECT( void *pTo, FILE *fp )
{
	char* pOrg = NULL;

	pOrg = ( char* )calloc( 1, SZ_MULTIFUNC_DBLK_INDIRECT );
	if( pOrg == NULL ){
		return -1;
	}
	/// SZ_MULTIFUNC_DBLK_INDIRECT=16BYTE読出し
	if( IPSSfread_sh( pOrg, SZ_MULTIFUNC_DBLK_INDIRECT, 1, fp ) != 1 ){
		free( pOrg );
		return -2;
	}

	cpy_PANEL_MULTIFUNC_DBLK_INDIRECT( ( void* )pTo, ( void* )pOrg );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_DBLK_INDIRECT（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_DBLK_INDIRECT( void *pBuf )
{
	PANEL_DBLK_INDIRECT_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_DBLK_INDIRECT_END ) );
	IPSSChgEndian16( ( short* )&BufWk.nFunc );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	IPSSChgEndian16( ( short* )&BufWk.nGroupNo );
	IPSSChgEndian16( ( short* )&BufWk.nRecordNo );
	IPSSChgEndian16( ( short* )&BufWk.nFilePlace );
	IPSSChgEndian16( ( short* )&BufWk.nFileSave );
	memcpy( pBuf, &BufWk, sizeof( PANEL_DBLK_INDIRECT_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT（データブロック制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT( void *pTo, void *pFrom )
{
	PPANEL_DBLK_RECORDCOMMENT_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_DBLK_RECORDCOMMENT_END )pTo;
	pOrg = ( char* )pFrom;

	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[0], 2 );
	memcpy( ( void* )&pOS9->nGroupNo, ( void* )&pOrg[2], 2 );
	memcpy( ( void* )&pOS9->nTopRecordNo, ( void* )&pOrg[4], 2 );
	memcpy( ( void* )&pOS9->nReadRecordNum, ( void* )&pOrg[6], 2 );
	memcpy( ( void* )&pOS9->nFilePlace, ( void* )&pOrg[8], 2 );
	memcpy( ( void* )&pOS9->pRecordCommentAddress, ( void* )&pOrg[10], 4 );	
	
} /* PANEL_MULTIFUNC_DBLK_RECORDCOMMENT ( Size = 14 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT（データブロック制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT( void *pTo, FILE *fp )
{
	char* pOrg = NULL;

	pOrg = ( char* )calloc( 1, SZ_MULTIFUNC_DBLK_RECORDCOMMENT );
	if( pOrg == NULL ){
		return -1;
	}
	if( IPSSfread_sh( pOrg, SZ_MULTIFUNC_DBLK_RECORDCOMMENT, 1, fp ) != 1 ){
		free( pOrg );
		return -2;
	}

	cpy_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT( ( void* )pTo, ( void* )pOrg );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT( void *pBuf )
{
	PANEL_DBLK_RECORDCOMMENT_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_DBLK_RECORDCOMMENT_END ) );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	IPSSChgEndian16( ( short* )&BufWk.nGroupNo );
	IPSSChgEndian16( ( short* )&BufWk.nTopRecordNo );
	IPSSChgEndian16( ( short* )&BufWk.nReadRecordNum );
	IPSSChgEndian16( ( short* )&BufWk.nFilePlace );	
	memcpy( pBuf, &BufWk, sizeof( PANEL_DBLK_RECORDCOMMENT_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_DATALOGCTRL（データログ制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_DATALOGCTRL( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_DATALOGCTRL_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_DATALOGCTRL_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[2], 2 );	
	memcpy( ( void* )&pOS9->wGroupID, ( void* )&pOrg[4], 2 );	
	memcpy( ( void* )&pOS9->wPartsID, ( void* )&pOrg[6], 2 );	
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[8], 2 );

	
} /* PANEL_MULTIFUNC_DATALOGCTRL ( Size = 10 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_DATALOGCTRL（データログ制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_DATALOGCTRL( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_DATALOGCTRL( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_DATALOGCTRL（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_DATALOGCTRL( void *pBuf )
{
	PANEL_MULTIFUNC_DATALOGCTRL_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_DATALOGCTRL_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	IPSSChgEndian16( ( short* )&BufWk.wGroupID );
	IPSSChgEndian16( ( short* )&BufWk.wPartsID );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_DATALOGCTRL_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_KEYBTN（キー送信制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_KEYBTN( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_KEYBTN_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_KEYBTN_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[2], 2 );	
	memcpy( ( void* )&pOS9->wNo, ( void* )&pOrg[4], 2 );	
	memcpy( ( void* )&pOS9->wCode, ( void* )&pOrg[6], 2 );
	memcpy( ( void* )&pOS9->wStrLen, ( void* )&pOrg[8], 2 );
	memcpy( ( void* )&pOS9->wBinLen, ( void* )&pOrg[10], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressSendBin,  (void *)&pOrg[12] );
	memcpy( ( void* )&pOS9->szSendStr, ( void* )&pOrg[24], 4 );

} /* PANEL_MULTIFUNC_KEYBTN ( Size = 28 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_KEYBTN（キー送信情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_KEYBTN( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_KEYBTN( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_KEYBTN（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_KEYBTN( void *pBuf )
{
	PANEL_MULTIFUNC_KEYBTN_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_KEYBTN_END ) );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	IPSSChgEndian16( ( short* )&BufWk.wNo );
	IPSSChgEndian16( ( short* )&BufWk.wCode );
	IPSSChgEndian16( ( short* )&BufWk.wStrLen );
	IPSSChgEndian16( ( short* )&BufWk.wBinLen );
	IPSSChgEndianAdr( &BufWk.addressSendBin );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_KEYBTN_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_MACRO（マクロ情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_MACRO( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_MACRO_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_MACRO_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;

	cpy_IPSS_MACRO( &pOS9->dMacro[0],  (void *)&pOrg[2] );
	cpy_IPSS_MACRO( &pOS9->dMacro[1],  (void *)&pOrg[10] );

} /* PANEL_MULTIFUNC_KEYBTN ( Size = 18 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_MACRO（マクロ情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_MACRO( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_MACRO( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_MACRO（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_MACRO( void *pBuf )
{
	PANEL_MULTIFUNC_MACRO BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_MACRO_END ) );
	IPSSChgEndian32( ( long* )&BufWk.dMacro[0].ulByteSize );
	IPSSChgEndian32( ( long* )&BufWk.dMacro[1].ulByteSize );	
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_MACRO_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_NONE（無処理情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_NONE( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_NONE_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_NONE_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	
} /* PANEL_MULTIFUNC_NONE ( Size = 2 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_NONE（無処理情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_NONE( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_NONE( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_NONE（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_NONE( void *pBuf )
{
	PANEL_MULTIFUNC_NONE_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_NONE_END ) );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_NONE_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_PASSWORD（パスワード情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_PASSWORD( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_PASSWORD_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_PASSWORD_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wPassword, ( void* )&pOrg[2], 2 );
	
} /* PANEL_MULTIFUNC_PASSWORD ( Size = 2 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_PASSWORD（パスワード情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_PASSWORD( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_PASSWORD( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_PASSWORD（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_PASSWORD( void *pBuf )
{
	PANEL_MULTIFUNC_PASSWORD_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_PASSWORD_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wPassword );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_PASSWORD_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_POPUPCTRL（ポップアップ画面制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_POPUPCTRL( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_POPUPCTRL_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_POPUPCTRL_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wNo, ( void* )&pOrg[2], 2 );
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[4], 2 );
	
} /* PANEL_MULTIFUNC_POPUPCTRL ( Size = 6 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_POPUPCTRL（ポップアップ画面制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_POPUPCTRL( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_POPUPCTRL( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_POPUPCTRL（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_POPUPCTRL( void *pBuf )
{
	PANEL_MULTIFUNC_POPUPCTRL_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_POPUPCTRL_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wNo );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_POPUPCTRL_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_POPUP_MENU（ポップアップメニュー情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_POPUP_MENU( void *pTo, void *pFrom )
{
	PPANEL_MULTIFUNC_POPUP_MENU pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_POPUP_MENU )pTo;
	pOrg = ( char* )pFrom;

	memcpy( ( void* )&pOS9->szItem, ( void* )&pOrg[0], 130 );
	cpy_ADDRESS_NUM( &pOS9->addrValue, ( void* )&pOrg[130] );
	
} /* PANEL_MULTIFUNC_POPUP_MENU ( Size = 142 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_POPUP_MENU（ポップアップ画面制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_POPUP_MENU( void *pTo, WORD wNum, FILE *fp )
{
	char* pOrg	= NULL;
	char* pDest	= NULL;
	char* pSrc	= NULL;
	int i;
	
	pOrg = ( char* )calloc( wNum, SZ_MULTIFUNC_POPMENU );
	if( pOrg == NULL ){
		return -1;
	}

	if( IPSSfread_sh( pOrg, SZ_MULTIFUNC_POPMENU, wNum, fp ) != wNum ){
		free( pOrg );
		return -2;
	}

	pDest 	= ( char* )pTo;
	pSrc 	= ( char* )pOrg;
	for( i = 0; i < wNum; i++ ){
		cpy_PANEL_MULTIFUNC_POPUP_MENU( ( void* )pDest, ( void* )pSrc );
		pDest 	+= sizeof( PANEL_MULTIFUNC_POPUP_MENU );
		pSrc	+= SZ_MULTIFUNC_POPMENU;
	}

	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_POPUP_MENU（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_POPUP_MENU( void *pBuf )
{
	PANEL_MULTIFUNC_POPUP_MENU BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_POPUP_MENU ) );
	for( i = 0; i < MULTIFUNC_PAGE_COMMENT_SIZE; i++ ){
		IPSSChgEndian16( ( short* )&BufWk.szItem[i] );
	}	
	IPSSChgEndianAdr( &BufWk.addrValue );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_POPUP_MENU ) );

	return;
}

/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_CONTENTSCTRL（コンテンツ制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_CONTENTSCTRL( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_CONTENTSCTRL_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_CONTENTSCTRL_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[2], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrContentsNum, ( void* )&pOrg[4] );
	
} /* PANEL_MULTIFUNC_PASSWORD ( Size = 16 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_CONTENTSCTRL（コンテンツ制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_CONTENTSCTRL( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_CONTENTSCTRL( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_CONTENTSCTRL（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_CONTENTSCTRL( void *pBuf )
{
	PANEL_MULTIFUNC_CONTENTSCTRL_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_CONTENTSCTRL_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	IPSSChgEndianAdr( &BufWk.addrContentsNum );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_CONTENTSCTRL_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_SCREENCHANGE（画面切換情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_SCREENCHANGE( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_SCREENCHANGE_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_SCREENCHANGE_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[2], 2 );	
	cpy_ADDRESS_NUM( &pOS9->addrValue, ( void* )&pOrg[4] );
	cpy_ADDRESS_NUM( &pOS9->addrNotifyNo, ( void* )&pOrg[16] );
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[28], 2 );
	memcpy( ( void* )&pOS9->pPopup, ( void* )&pOrg[30], 4 );
	
} /* PANEL_MULTIFUNC_SCREENCHANGE ( Size = 24 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_SCREENCHANGE（画面切換情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_SCREENCHANGE( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_SCREENCHANGE( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_SCREENCHANGE（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_SCREENCHANGE( void *pBuf )
{
	PANEL_MULTIFUNC_SCREENCHANGE_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_SCREENCHANGE_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	IPSSChgEndianAdr( &BufWk.addrValue );
	IPSSChgEndianAdr( &BufWk.addrNotifyNo );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );	
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_SCREENCHANGE_END ) );

	return;
}



/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_SCROLL（スクロール制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_SCROLL( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_SCROLL_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_SCROLL_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[2], 2 );	
	memcpy( ( void* )&pOS9->wPartsID, ( void* )&pOrg[4], 2 );
	memcpy( ( void* )&pOS9->nScrollType, ( void* )&pOrg[6], 2 );
	memcpy( ( void* )&pOS9->wScrollValue, ( void* )&pOrg[8], 2 );
	
} /* PANEL_MULTIFUNC_SCROLL ( Size = 10 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_SCROLL（スクロール制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_SCROLL( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_SCROLL( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_SCROLL（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_SCROLL( void *pBuf )
{
	PANEL_MULTIFUNC_SCROLL_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_SCROLL_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	IPSSChgEndian16( ( short* )&BufWk.wPartsID );
	IPSSChgEndian16( ( short* )&BufWk.nScrollType );
	IPSSChgEndian16( ( short* )&BufWk.wScrollValue );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_SCROLL_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_SECULITY（セキュリティ制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_SECULITY( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_SECULITY_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_SECULITY_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[2], 2 );	
	
} /* PANEL_MULTIFUNC_SECULITY ( Size = 4 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_SECULITY（セキュリティ制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_SECULITY( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_SECULITY( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_SECULITY（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_SECULITY( void *pBuf )
{
	PANEL_MULTIFUNC_SECULITY_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_SECULITY_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_SECULITY_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_SHUTDOWN（終了情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_SHUTDOWN( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_SHUTDOWN_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_SHUTDOWN_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[2], 2 );	
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[4], 2 );	
	
} /* PANEL_MULTIFUNC_SECULITY ( Size = 6 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_SHUTDOWN（終了情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_SHUTDOWN( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_SHUTDOWN( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_SHUTDOWN（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_SHUTDOWN( void *pBuf )
{
	PANEL_MULTIFUNC_SHUTDOWN_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_SHUTDOWN_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_SHUTDOWN_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_SETSTRING（文字列セット情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_SETSTRING( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_SETSTRING_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_SETSTRING_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	cpy_ADDRESS_NUM( &pOS9->addrStart, ( void* )&pOrg[2] );
	memcpy( ( void* )&pOS9->wStrLen, ( void* )&pOrg[14], 2 );	
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[16], 2 );
	memcpy( ( void* )&pOS9->szSendStr, ( void* )&pOrg[18], 4 );
	
} /* PANEL_MULTIFUNC_SETSTRING ( Size = 22 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_SETSTRING（終了情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_SETSTRING( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_SETSTRING( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_SETSTRING（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_SETSTRING( void *pBuf )
{
	PANEL_MULTIFUNC_SETSTRING_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_SETSTRING_END ) );
	IPSSChgEndianAdr( &BufWk.addrStart );
	IPSSChgEndian16( ( short* )&BufWk.wStrLen );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_SETSTRING_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_VIDEOCTRL（ビデオ表示制御情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_VIDEOCTRL( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_VIDEOCTRL_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_VIDEOCTRL_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wCtrlType, ( void* )&pOrg[2], 2 );	
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[4], 2 );
	memcpy( ( void* )&pOS9->nOption1, ( void* )&pOrg[6], 2 );
	memcpy( ( void* )&pOS9->nOption2, ( void* )&pOrg[8], 2 );
	memcpy( ( void* )&pOS9->pszFileLT, ( void* )&pOrg[10], 4 );
	memcpy( ( void* )&pOS9->pszFileLB, ( void* )&pOrg[14], 4 );
	memcpy( ( void* )&pOS9->pszFileRT, ( void* )&pOrg[18], 4 );
	memcpy( ( void* )&pOS9->pszFileRB, ( void* )&pOrg[22], 4 );
	
} /* PANEL_MULTIFUNC_VIDEOCTRL ( Size = 26 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_VIDEOCTRL（ビデオ表示制御情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_VIDEOCTRL( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_VIDEOCTRL( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_VIDEOCTRL（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_VIDEOCTRL( void *pBuf )
{
	PANEL_MULTIFUNC_VIDEOCTRL_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_VIDEOCTRL_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wCtrlType );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	IPSSChgEndian16( ( short* )&BufWk.nOption1 );
	IPSSChgEndian16( ( short* )&BufWk.nOption2 );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_VIDEOCTRL_END ) );

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_WORDSET（ワードセット情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_MULTIFUNC_WORDSET( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_WORDSET_END pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_WORDSET_END )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )&pOS9->wType, ( void* )&pOrg[2], 2 );	
	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[4], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrWrite, ( void* )&pOrg[6] );
	cpy_ADDRESS_NUM( &pOS9->addrValue, ( void* )&pOrg[18] );
	cpy_ADDRESS_NUM( &pOS9->addressUVal, ( void* )&pOrg[30] );
	cpy_ADDRESS_NUM( &pOS9->addressLVal, ( void* )&pOrg[42] );
	// 2007.04.29不具合48修正→
	memcpy( ( void* )&pOS9->nBitFld1, ( void* )&pOrg[54], 2 );
	memcpy( ( void* )&pOS9->ppnlPopup, ( void* )&pOrg[56], 4 );
	// 2007.04.29不具合48修正←
	
} /* PANEL_MULTIFUNC_VIDEOCTRL ( Size = 60 ) */


//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_WORDSET（ワードセット情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV700] 新規作成
*/
short get_PANEL_MULTIFUNC_WORDSET( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_WORDSET( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_WORDSET（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_MULTIFUNC_WORDSET( void *pBuf )
{
	PANEL_MULTIFUNC_WORDSET_END BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_WORDSET_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wType );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	IPSSChgEndianAdr( &BufWk.addrWrite );
	IPSSChgEndianAdr( &BufWk.addrValue );
	IPSSChgEndianAdr( &BufWk.addressUVal );
	IPSSChgEndianAdr( &BufWk.addressLVal );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld1 );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_WORDSET_END ) );

	return;
}

/*2008.3.4 >>*/
/////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_MULTIFUNC_SYSTEM（操作ログ初期化・保存情報のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV720で新規作成
*/
void cpy_PANEL_MULTIFUNC_SYSMEM( void *pTo, void *pFrom, WORD wStructSize )
{
	PPANEL_MULTIFUNC_SYSMEM pOS9 = NULL;
	char *pOrg = NULL;

	if( ( pTo == NULL ) || ( pFrom == NULL ) ){
		return;
	}

	pOS9 = ( PPANEL_MULTIFUNC_SYSMEM )pTo;
	pOrg = ( char* )pFrom;

	pOS9->wStructSize = wStructSize;
	memcpy( ( void* )((char*)&pOS9->wStructSize + sizeof(WORD)), ( void* )&pOrg[2], 2 );
	memcpy( ( void* )&pOS9->wAction, ( void* )&pOrg[4], 2 );
	
} /* PANEL_MULTIFUNC_SYSMEM ( Size = 6 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_MULTIFUNC_SYSMEM（操作ログ初期化・保存情報読出）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note		[NSV720] 新規作成
*/
short get_PANEL_MULTIFUNC_SYSMEM( void *pTo, FILE *fp )
{
	WORD wStructSize = 0;
	char* pOrg = NULL;
	short nRet;
	
	nRet = get_PANEL_STRUCT( &pOrg, &wStructSize, fp );
	if( nRet != 1 ){
		return nRet;
	}

	cpy_PANEL_MULTIFUNC_SYSMEM( ( void* )pTo, ( void* )pOrg, wStructSize );
		
	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_MULTIFUNC_SYSMEM（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV720で新規作成
*/
void chg_PANEL_MULTIFUNC_SYSMEM( void *pBuf )
{
	PANEL_MULTIFUNC_SYSMEM BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_MULTIFUNC_SYSMEM ) );
 
 	IPSSChgEndian16( ( short* )&BufWk.wStructSize );
	IPSSChgEndian16( ( short* )((char*)&BufWk.wStructSize + sizeof(WORD)) );
	IPSSChgEndian16( ( short* )&BufWk.wAction );
	memcpy( pBuf, &BufWk, sizeof( PANEL_MULTIFUNC_SYSMEM ) );

	return;
}
/*2008.3.4 <<*/

