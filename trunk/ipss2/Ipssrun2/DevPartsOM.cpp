// ============================================================================
// @(h) DevLibOM.cpp

// @(s) 
//	INTACORE for OS-9
//		SH-4の構造体境界問題対策処理
//		Windows構造体(2Pack)のOS-9構造体へのコンバート
//

// 作成     2002.09.09 (RUNﾊﾞｰｼﾞｮﾝ V3.0 S.Nakata)

// 修正履歴
// 2002.09.09 S.Nakata	新規作成

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructDevParts.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/**
 * デバイスリブラリ部品ファイルデータをエンディアン変換する関数です。\n
 *
 * @param void *pTo \n
 *      	O: エンエィアン変換元データのバッファポインタ \n
 * @param void *pTo \n
 *      	O: エンエィアン変換先データのバッファポインタ \n
 *
 * @return 
 * 
 * @see get_PANEL_DEVLIB_OM()
 * @todo 1. 2004.04.26[NSV6]周期実行有無ﾌﾗｸﾞ取得
 *
 */
void cpy_PANEL_DEVPARTS_OM_END( void *pTo, void *pFrom )
{
	PPANEL_DEVPARTS_OM_END pOS9 = (PPANEL_DEVPARTS_OM_END)pTo;
	char *pOrg = (char *)pFrom;
	int	i;

	/// ﾊﾟﾗﾒｰﾀ検査
	if ( pOS9 == NULL ) return;
	if ( pOrg == NULL ) return;

	/// RUNで使用する箇所すべてコピーする。
	memcpy( (void *)&pOS9->cPortNo, 	(void *)&pOrg[ 0], 8 );
	cpy_ADDRESS_NUM( &pOS9->addrStart, 	(void *)&pOrg[ 8] );
	memcpy( (void *)&pOS9->nBitFld1, 	(void *)&pOrg[20], 2 );

	for(i=0;i<MACRO_NUM;i++){
		cpy_ADDRESS_NUM( &pOS9->addressTrigger[i], (void *)&pOrg[(22+(i*12))] );
	}

	/// todo 1. [NSV6]周期実行有無取得
	memcpy( (void *)&pOS9->nBitFld2, 	(void *)&pOrg[142], 2 );

	memcpy( (void *)&pOS9->nOffsetNo, 	(void *)&pOrg[214], 2 );

	for(int i=0;i<MACRO_NUM;i++){
		for(int j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[216+(i*16)+(j*8)] );
		}
	}

	for(int i=0;i<MACRO_NUM;i++){
		memcpy( (void *)&pOS9->Comment[i], 	(void *)&pOrg[376+(i*8)], 8 );
	}

	return;
} /* PANEL_DEVLIB_OM_END ( Size = 456 ) */

/**
 * デバイスリブラリ部品ファイルデータをＳＨ－４用構造体に合わせて取出しを行う関数です。\n
 *
 * @param void *pTo \n
 *      	O: SH-4要構造体に合わせられたバッファポインタ \n
 * @param FILE *fp \n
 * 			I: ファイルオープンハンドル \n
 *
 * @return short 1:正常終了/-1:メモリ不足/-2:ファイル読出し失敗 
 * 
 * @see DEV_PartsInfoSet()
 *
 */
short get_PANEL_DEVPARTS_OM( void *pTo, FILE *fp )
{
	/// １）デバイスリブラリ部品構造体分メモリをアロケートする
	/// ２）IPSSfread_sh関数を使用しファイルからデバイスリブラリ部品データを読み出す
	/// ３）エンディアン変換を行う
	/// ４）アロケートしたメモリを開放する
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DEVPARTS_OM);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DEVPARTS_OM,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DEVPARTS_OM_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/**
 * デバイスリブラリ部品データ構造体をエンディアン変換する関数です。\n
 *
 * @param void *pBuf \n
 *      	O: エンエィアン変換するデータ構造体のポインタ \n
 *
 * @return 
 * 
 * @see DEV_PartsInfoSet()
 * @todo 1. 2004.04.26[NSV6]周期実行有無用変換追加
 *
 */
void chg_PANEL_DEVPARTS_OM( void *pBuf )
{
	ASSERT(pBuf != NULL);

	int	i,j;
	PANEL_DEVPARTS_OM_END	BufWk={ 0 };

	/// ﾊﾟﾗﾒｰﾀ検査
	if ( pBuf == NULL ) return;
	
	/// ｴﾝﾃﾞｨｱﾝ変換用ﾜｰｸにｺﾋﾟｰする
	memcpy( &BufWk, pBuf, sizeof(PANEL_DEVPARTS_OM_END) );

	/// デバイスリブラリ部品データ構造体に対して、エンディアン変換を行う。
	/// RUNで使用するトリガ１-10,トリガの各アドレス
	/// コメントは、RUNで使用しないため行わない。
	/// 型により、IPSSChgEndian16,IPSSChgEndian32、IPSSChgEndianAdr関数を使用する

	/// トリガ１-10ＯＮ時の実行マクロ有無にエンディアン変換
	IPSSChgEndian16( &BufWk.nBitFld1 );

	/// トリガの各アドレスにエンディアン変換
	for(i=0;i<MACRO_NUM;i++){
		IPSSChgEndianAdr( &BufWk.addressTrigger[i] );
	}

	/// todo 1. [NSV6]周期実行有無にエンディアン変換
	IPSSChgEndian16( &BufWk.nBitFld2 );

	/// トリガマクロの各マクロデータのバイト数をエンディアン変換
	for(i=0;i<MACRO_NUM;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32((long *)&BufWk.dMacro[i][j].ulByteSize);
		}
	}

	/// トリガマクロの各コメントデータのバイト数をエンディアン変換
	for(i=0;i<MACRO_NUM;i++){
		IPSSChgEndian32((long *)&BufWk.Comment[i].ulByteSize);
	}
	/// ｴﾝﾃﾞｨｱﾝ変換されたﾜｰｸ用構造体ﾃﾞｰﾀをﾊﾟﾗﾒｰﾀのﾊﾞｯﾌｧにｺﾋﾟｰする
	memcpy( pBuf, &BufWk, sizeof(PANEL_DEVPARTS_OM_END) );

	return ;
}
