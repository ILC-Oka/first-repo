/**
* @file CaptionBmp.cpp
*
* <NS System Ver5>\n
* Windowsﾌｫﾝﾄ表示用関数群 \n
* NS-DesignerでWindowsﾌｫﾝﾄ指定時にBMPﾃﾞｰﾀとして保存したものを\n
* 表示するための各関数を提供する\n
* このソースファイルはWindows版と共有する（Windows版は読み飛ばし処理）
*/

#include "IPSSCommonInclude.h"
/*#include "nsbs.h"
#include "MAUI/MAUI.H"
#define	_OPT_PROTOS
#include <modes.h>

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include <windows.h>
#include <tchar.h>
#include <run.h>
#include <ipssrun.h>
*/

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetStrBmpの説明\n
*   ファイルサイズ分のメモリ領域を確保し、ファイルポインタよりBMPデータを\n
*   読み出す\n
*   背景透明で２色BMPの場合は前景色と背景色をチェックし同じ色の場合は背景色を\n
*   異なる色に設定する
*
* @param void			***pBmpTbl	O:BMPデータ領域のポインタ
* @param FILE			*fp			I:ファイルポインタ\n
* @param PPANEL_CAPTION1 pCap		I:文字列情報\n
* @param short			nLang		I:銘板数(BMPﾃﾞｰﾀ数を示す)\n
* @param short			nDraw		I:透明有無(0:透明, 1:背景有り)\n
* @param short			nON			I:ON時銘板読み出しオプション
* @param PPANEL_CAPTION1 pCapOn		I:ON時銘板文字列情報\n
*
* @return	-1 : ﾊﾟﾗﾒｰﾀ異常,ﾒﾓﾘ確保失敗\n
*			他 : BMPデータサイズ\n
*
* @see	vRead(ﾜｰﾄﾞﾎﾞﾀﾝ、ｺﾏﾝﾄﾞﾎﾞﾀﾝ、ﾋﾞｯﾄﾗﾝﾌﾟ、ﾜｰﾄﾞﾗﾝﾌﾟ)
* @note NSV62:パラメータを追加し、２種類の銘板データに対応できるように変更
*/
long WINAPI IPSSGetStrBmp( void ***pBmpTbl, FILE *fp, void *pCap, short nLang, short nDraw, short nON, void *pCapOn )
{
	short	nRet;		/* 戻り値          */
	long	lSize;		/* BMPデータサイズ */
	int		i;			/* カウンタ        */
	void	**ppTemp;	/* 銘版毎のBMP領域保持用ポインタテーブル */
	short	nCnt;		/* 読み出す文字数 */

	PPANEL_CAPTION1 pCaption   = (PPANEL_CAPTION1)pCap;
	PPANEL_CAPTION1 pCaptionOn = (PPANEL_CAPTION1)pCapOn;

	/* ======================================================================*/
	/* パラメータチェック */
#ifdef _LINUX
	if( pBmpTbl == NULL )	{ return(-1); }
#endif /*OS9000*/
	if( fp == NULL )		{ return(-1); }
	if( pCaption == NULL )	{ return(-1); }

	/* ======================================================================*/
	/* NSV62:ON時銘板有無確認 */
	if( nON ){ nCnt = 2; }
	else     { nCnt = 1; }
	/* BMPデータ用テーブル作成 */
#ifdef _LINUX
	ppTemp = (void **)malloc( (nLang * sizeof(void *) * nCnt) );
	if( ppTemp == NULL ){
		return( -1 );
	}
	memset( ppTemp, 0x00, nLang * sizeof(void *) * nCnt );
#endif /*OS9000*/

	/* ======================================================================*/
	/* BMPデータサイズ取得(部品のサイズに依存するのでサイズは１つのみ) */
	IPSSfread( &lSize, sizeof(long), 1, fp );
#ifdef _LINUX
	IPSSChgEndian32( (long *)&lSize );
#endif /*OS9000*/

	/* ======================================================================*/
	/* BMPデータを銘板数読み出す */
	if( lSize > 0 ){
		for( i = 0; i < nLang; i++ ) {
			if( !(pCaption[i].font.nFontPoint & 0x8000) &&
				 (pCaption[i].nStrlen > 0)              ){
				/* NS本体はBMPデータを読み出して保持する、テストランはSEEKする */
#ifdef _LINUX
				nRet = IPSSReadStrBmp( &ppTemp[i*nCnt], lSize, fp, nDraw );
				if( nRet <= 0 ){
					lSize = (long)nRet;
					break;
				}
#else /*OS9000*/
				IPSSfseek( fp, lSize, SEEK_CUR );
#endif
			}
			if( nON ){	/* NSV62:ON時銘版を別で指定した場合 */
				if(	 pCaptionOn &&
					 !(pCaptionOn[i].font.nFontPoint & 0x8000) &&
					 (pCaptionOn[i].nStrlen > 0)              ){
#ifdef _LINUX
					nRet = IPSSReadStrBmp( &ppTemp[i*nCnt+1], lSize, fp, nDraw );
					if( nRet <= 0 ){
						lSize = (long)nRet;
						break;
					}
#else /*OS9000*/
					IPSSfseek( fp, lSize, SEEK_CUR );
#endif
				}
			}
		}
	}

#ifdef _LINUX
	*pBmpTbl = ppTemp;	/* allocしたポインタを返す */
#endif
	return( lSize );
}

#ifdef _LINUX
//////////////////////////////////////////////////////////////////////////////
/**
* IPSSReadStrBmpの説明\n
*   ファイルサイズ分のメモリ領域を確保し、ファイルポインタよりBMPデータを\n
*   読み出す\n
*   背景透明で２色BMPの場合は前景色と背景色をチェックし同じ色の場合は背景色を\n
*   異なる色に設定する
*
* @param void			**pBmpTbl	O:BMPデータ領域のポインタ
* @param FILE			*fp			I:ファイルポインタ\n
* @param short			nDraw		I:透明有無(0:透明, 1:)ファイルポインタ\n
*
* @return	-1 : ﾊﾟﾗﾒｰﾀ異常,ﾌｧｲﾙ読込み異常,領域確保失敗\n
*			 1 : 読み込み成功
*
* @see	vRead(ONOFFﾎﾞﾀﾝ)、IPSSGetStrBmp
*/
short IPSSReadStrBmp( void **pBmpTbl, long lBmpSize, FILE *fp, short nDraw )
{
	char				*pcBuf;									// BMPデータ読込み領域のポインタ
	LABEL_BMP			BmpHead;								// BMPヘッダ
	size_t				nRet;

	/* ======================================================================*/
	/* パラメータチェック */
	if( pBmpTbl == NULL )	{ return(-1); }
	if( lBmpSize == 0 )		{ return(-1); }
	if( fp == NULL )		{ return(-1); }

	/* ======================================================================*/
	/*ファイルのサイズ分メモリを取得する */
	pcBuf = (char *)calloc( 1,lBmpSize );
	if ( pcBuf == NULL ){
		*pBmpTbl = NULL;	
		return( -1 );
	}

	/* ======================================================================*/
	/* 画面データからビットマップを取得する */
	nRet = IPSSfread( pcBuf, lBmpSize, 1, fp );
	if( nRet != 1 ){
		free( pcBuf );
		*pBmpTbl = NULL;
		return(-1);
	}
	/* 2色BMPで前色と背景色が同じ時(背景は非表示)は背景色を変更する */
	/* 0-252 → 背景色Noにパレット番号+1する ／ 253以上 → 0にする  */
	if ( nDraw==0 ){
		memcpy( &BmpHead, pcBuf, sizeof(BmpHead) );
		/* エンディアンの関係で2色BMPを0x0001を0x0100でチェックする */
		if ( BmpHead.BmpBitCnt == 0x0100 ){
			if ( BmpHead.FontCol[3] == BmpHead.BackCol[3] ){
				if ( BmpHead.BackCol[3] >= 253 ){ BmpHead.BackCol[3] =  0; }
				else							{ BmpHead.BackCol[3] += 1; }
				memcpy( pcBuf, &BmpHead, sizeof(BmpHead) );
			}
		}
	}

	/* BMPデータを保持したポインタをセット */
	*pBmpTbl = pcBuf;	
	return( 1 );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSDispStrBmpの説明\n
*   メモリに保持されたBMPデータを表示する\n
*   指定された矩形範囲を超える範囲は描画されない（クリップされる）\n
*   背景は常に透明で表示する。背景色は黒(0)を想定し、文字色が黒の時は白(15)とする\n
*
* @param void			*pHandle	I:部品ハンドル
* @param AGSWINDOW_SYS	*agsGS		I:Genifaハンドル
* @param RECT			*prBounds	I:描画範囲の座標\n
* @param void			*pBmpFile	I:BMPデータ\n
* @param short			nFrame		I:周辺枠有無情報(0:無し、0以外:有り)\n
*
* @return	-1 : ﾊﾟﾗﾒｰﾀ異常\n
*			 1 : 描画成功
*
* @see	DrawParts(ONOFFﾎﾞﾀﾝ、ﾜｰﾄﾞﾎﾞﾀﾝ、ｺﾏﾝﾄﾞﾎﾞﾀﾝ、ﾋﾞｯﾄﾗﾝﾌﾟ、ﾜｰﾄﾞﾗﾝﾌﾟ)
*/
short IPSSDispStrBmp( void *pHandle, AGSWINDOW_SYS *agsGS, short nFontCol, RECT *prBounds, void *pBmpFile, short nFrame )
{
	RECT	rDisp;			// 描画範囲用矩形
	short	nBackCol = 0;	// 背景色

	/* ======================================================================*/
	/* パラメータチェック */
	if( pHandle == NULL )	{ return(-1); }
	if( agsGS == NULL )		{ return(-1); }
	if( prBounds == NULL)	{ return(-1); }
	if( pBmpFile == NULL)	{ return(-1); }

	/* 縁取り線１ドット分描画開始位置をずらす */
	rDisp = *prBounds;
	if ( nFrame ){				/* 縁取り有り */
		rDisp.left++;
		rDisp.top++;
	}

	/* 文字色と背景色をセットする→各々は必ず別の色とする */
	if ( nFontCol == nBackCol ){
		nBackCol = 15;
	}
	Set2Color( agsGS, nFontCol, nBackCol );		/* 文字色と背景色設定   */
	SetTrans(  agsGS, nBackCol );				/* 背景色を透過処理する */
	/* pBmpFileのBMPﾃﾞｰﾀをrDispの矩形内に描画する */
	IPSSDispMemBmp( pHandle, agsGS, pBmpFile, &rDisp, 0, 0, 0 ); 
	ResetTrans(agsGS);							/* BMP転送の透過処理を無効にする */

	return( 1 );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSFreeStrBmpの説明\n
*   部品のWinodwsフォント表示用に確保した領域を解放する\n
*   現状はfree関数と同様の処理を行うのみ\n
*
* @param void			*pBmpFile	I:BMPデータ\n
*
* @return	無し
*
* @see	XXX_IPPIDeleteParts(ONOFFﾎﾞﾀﾝ、ﾜｰﾄﾞﾎﾞﾀﾝ、ｺﾏﾝﾄﾞﾎﾞﾀﾝ、ﾋﾞｯﾄﾗﾝﾌﾟ、ﾜｰﾄﾞﾗﾝﾌﾟ)
*/
void IPSSFreeStrBmp( void *pBmpFile )
{
	if ( pBmpFile ){
		free( pBmpFile );
	}
}
#endif /*OS9000*/
