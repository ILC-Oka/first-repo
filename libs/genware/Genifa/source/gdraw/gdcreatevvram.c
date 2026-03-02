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
*	<parameter>:	(i) short nWidth; 			: 仮想VRAMの幅
*					(i) short nHeight; 			: 仮想VRAMの高さ
*					(i) short nBitsPerPixel	;	: 1ピクセルあたりの必要ビット数
*
*	<return>:	VRAMハンドル
*
*	<description>:	幅nWidth×高さnHeightピクセルの仮想VRAMを作成する。
*					1ピクセルあたりの必要ビット数はnBitsPerPixelをから
*					取得する。
*
*	<in/out>:		in:
*						nWidth:作成する仮想VRAMの幅
*
*						nHeight:作成する仮想VRAMの高さ
*
*						nBitsPerPixel:1ピクセルあたりの必要ビット数	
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
HGVRAM	GDCreateVVram( short nWidth, short nHeight, short nBitsPerPixel )
{
	GVram *pgvVram;
	char *pcFrameBuffer;
	short nBytesPerLine;
	long lSize;

	/* GVram構造体を取得し初期化を実施 */
/* 	pgvVram = ( GVram* )malloc( sizeof(GVram) ); */
	pgvVram = ( GVram* )GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, sizeof(GVram) );
#ifdef CHECK_MEM
	if (pgvVram == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( pgvVram == NULL )
		return NULL;
	GDMZeroClear( pgvVram, sizeof(GVram) );

	/* 1ラインあたりのバイト数を算出 */
	nBytesPerLine = (short)(nBitsPerPixel >> 3);

	/* フレームバッファサイズを取得 */
	lSize = nBytesPerLine * nHeight * sizeof(char);

	/* フレームバッファを取得し初期化を実施 */
/* 	pcFrameBuffer = ( char * )malloc( lSize ); */
	pcFrameBuffer = ( char* )GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, lSize );
#ifdef CHECK_MEM
	if (pcFrameBuffer == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		free (pgvVram); */
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pgvVram );
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( pcFrameBuffer == NULL ) 
		return NULL;
	GDMZeroClear( pcFrameBuffer, lSize );

	/* Vramの情報を設定 */
	pgvVram->nWidth = nWidth;
	pgvVram->nHeight = nHeight;
	pgvVram->nBitsPerPixel = nBitsPerPixel;
	pgvVram->nBytesPerLine = nBytesPerLine;
	pgvVram->pcFrameBuffer = pcFrameBuffer;
	pgvVram->nType = MEMORY_SCREEN;
	pgvVram->pvData = NULL;

	return pgvVram;
}
