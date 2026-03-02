// @(h) fputws.c

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
 * 入力ストリーム (stream) から文字列を読み込んで、string に格納します \n
 * @param const wchar_t *string \n
 *      	I: 出力する文字列 \n
 * @param FILE *stream \n
 * 			I:FILE 構造体へのポインタ  \n
 *
 * @return int >0：成功 WEOF：エラー発生 \n
 *
 */
int fputws( const WCHAR *string, FILE *stream )
{
	int i = 0;							//カウンター
	WCHAR *pBuffer = NULL;				//エンディアン変換用バッファ
	int nSize = wcslen( string );		//書き込む文字列のサイズ

	//バッファの領域を取得
	pBuffer = ( WCHAR* )malloc( (sizeof( WCHAR ) * (nSize + 1)) );
	if( pBuffer == NULL ){
		return WEOF;
	}

	wcscpy(pBuffer,string);

#ifdef CPU_BIGEND
	//エンディアン変換
	for ( i=0; i<nSize; i++ ){
		IPSSChgEndian16( (short*)&pBuffer[i] );
	}
#endif /*CPU_BIGEND*/

	//ファイル書き込み
	if ( fwrite( pBuffer,sizeof( WCHAR ),nSize,stream ) != nSize ){
		free( pBuffer );
		return WEOF;
	}

	free( pBuffer );
	return nSize;
}


