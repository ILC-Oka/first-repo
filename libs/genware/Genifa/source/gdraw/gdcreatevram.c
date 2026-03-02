#include <stdlib.h>
#include <string.h>
#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成
*				1.00			関数作成			
*
*	<summary>:	仮想VRAMの作成
*
*	<parameter>:	(i) GVram *pVram;	:VRAM構造体
*
*	<return>:	VRAMハンドル
*
*	<description>:	VRAM構造体で設定した
*
*	<in/out>:		in:
*						pVram:
*							VRAMハンドル
*					out:
*						戻り値:
*							NULL:
*								(1)GVram構造体取得失敗時
*								(2)フレームバッファ取得失敗時
*							VRAMハンドル:
*								VRAM情報の設定値
*
*	<exception>:	メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値:NULL
*						すでに領域を確保しているものは開放する
*/
HGVRAM	GDCreateVram( GVram *pVram )
{
	GVram *pgvVram;
	char *pcFrameBuffer;
	char *pcAlphaFrameBuffer;
	short nBytesPerLine;
	short nAlphaBytesPerLine;
	long lSize;
	long lAlphaPlaneSize;

	/*  引数の確認 */
	if( pVram == NULL ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return NULL;
	}

	/*  幅と高さの確認 */
	if( pVram->nWidth == 0 || pVram->nHeight == 0 ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return NULL;
	}

	if( pVram->nWidth > GVRAM_MAX_WIDTH || pVram->nHeight > GVRAM_MAX_WIDTH ){
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return NULL;
	}

	/*  1ピクセルあたりのビット数確認 */
	if( pVram->nBitsPerPixel != 8  &&
		pVram->nBitsPerPixel != 16 &&
		pVram->nBitsPerPixel != 24 )
	{
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return NULL;
	}

	/* GVram構造体を取得し初期化を実施 */
	pgvVram = ( GVram* )GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, sizeof(GVram) );
	if (pgvVram == NULL) {
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return NULL;
	}

	GDMZeroClear( pgvVram, sizeof(GVram) );

	/*======================================================================*/
	/* RGBバッファの確保および初期化 */
	/*======================================================================*/
	/* 1ラインあたりのバイト数を算出 */
	nBytesPerLine = (short)((pVram->nBitsPerPixel >> 3) * pVram->nWidth);

	/* フレームバッファサイズを取得 */
	lSize = nBytesPerLine * pVram->nHeight * sizeof(char);

	/* フレームバッファを取得し初期化を実施 */
	pcFrameBuffer = ( char* )GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, lSize );
	if (pcFrameBuffer == NULL) {
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pgvVram );
		return NULL;
	}
	GDMZeroClear( pcFrameBuffer, lSize );


	/*======================================================================*/
	/* α値バッファの確保および初期化 */
	/*======================================================================*/
	/* 1ラインあたりのバイト数を算出 */
	nAlphaBytesPerLine = pVram->nWidth;

	/* フレームバッファサイズを取得 */
	lAlphaPlaneSize = nAlphaBytesPerLine * pVram->nHeight * sizeof(char);

	/* フレームバッファを取得し初期化を実施 */
	pcAlphaFrameBuffer = ( char* )GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, lAlphaPlaneSize );
	/* 2005.02.01 H.Matsuo NULL判定対象が不正なため修正 */
	/* if (pcFrameBuffer == NULL) { */
	if (pcAlphaFrameBuffer == NULL) {
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pgvVram );
		return NULL;
	}
	GDMZeroClear( pcAlphaFrameBuffer, lAlphaPlaneSize );

	/* Vramの情報を設定 */
	pgvVram->nWidth = pVram->nWidth;
	pgvVram->nHeight = pVram->nHeight;
	pgvVram->nBitsPerPixel = pVram->nBitsPerPixel;
	pgvVram->nBytesPerLine = nBytesPerLine;
	pgvVram->pcFrameBuffer = pcFrameBuffer;
	pgvVram->nType = MEMORY_SCREEN;
	pgvVram->pvData = NULL;
	
	pgvVram->ucColorMode = pVram->ucColorMode;
	pgvVram->gcRedMask = pVram->gcRedMask;
	pgvVram->gcGreenMask = pVram->gcGreenMask;
	pgvVram->gcBlueMask = pVram->gcBlueMask;

	pgvVram->nAlphaBytesPerLine = nAlphaBytesPerLine;
	pgvVram->nAlphaBitsPerPixel = pVram->nAlphaBitsPerPixel;
	pgvVram->pcAlphaFrameBuffer = pcAlphaFrameBuffer;

	return pgvVram;
}

