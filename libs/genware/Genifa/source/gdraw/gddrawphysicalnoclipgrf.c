#include <string.h>
#include <genifa.h>
#include <gprivate.h>
#include <rle.h>
#include <gscreen.h>
/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	BMPを指定座標に描画する クリッピングなしで画像も切れない
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GRFHeader *pGHeader			: BMP情報構造体
*					(i) unsigned char *pData		: BMPデータ
*					(i) short nX					: 表示開始座標 BMPの左上
*					(i) short nY					: 表示開始座標 BMPの左上
*
*	<return>:	FALSE	:描画失敗
*				TRUE	:描画成功
*
*	<descrioption>:	
*				圧縮（あり／なし）×イメージリソースの色（ダイレクトカラー／インデックスカラー）
*				で分けて描画を行う。
*
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:FALSE
*					pGHeaderがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pDataがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short	GDDrawPhysicalNoClipGrf( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY )
{
	if (hDraw == NULL) {
#ifdef CHECK_DRAW_HANDLE
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
#endif
		return(FALSE);
	}
	if (pGHeader == NULL) {
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
#endif
		return(FALSE);
	}
	if (pData == NULL) {
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
#endif
		return(FALSE);
	}

	switch(pGHeader->nType){

	case GRF_TYPE_DIBRLE:/* 圧縮あり＆インデックス（パレット）カラー */
	case GRF_TYPE_DIBRLE_USER:/* ユーザフォーマット展開型圧縮あり＆インデックス（パレット）カラー */
#if		(GD_USE_IMAGE_TRANS != 0)
	case GRF_TYPE_DIBRLE_TRANS:	/* 圧縮あり＆インデックス（パレット）カラー＆透過色あり */
#endif/*(GD_USE_IMAGE_TRANS != 0)*/
		if( ((GRFHeaderDIB*)pGHeader)->pPalette != NULL ){
			/* DIBでパレットありなら */
			return GDDrawPhysicalNoClipGrfDIB( hDraw, (GRFHeaderDIB*)pGHeader, pData, nX, nY );
		}
		break;

	case GRF_TYPE_DDBRLE:/* 圧縮あり＆ダイレクトカラー */
	case GRF_TYPE_DDBRLE_USER:/* ユーザフォーマット展開型圧縮あり＆ダイレクトカラー */
#if		(GD_USE_IMAGE_TRANS != 0)
	case GRF_TYPE_DDBRLE_TRANS:	/* 圧縮あり＆ダイレクトカラー＆透過色あり */
#endif/*(GD_USE_IMAGE_TRANS != 0)*/
		return GDDrawPhysicalNoClipGrfDDB( hDraw, pGHeader, pData, nX, nY );

	case GRF_TYPE_DIB:/* 圧縮なし＆イメージリソースがインデックス（パレット）カラー */
	case GRF_TYPE_DIB_USER:/* ユーザフォーマット展開型圧縮なし＆イメージリソースがインデックス（パレット）カラー */
#if		(GD_USE_IMAGE_TRANS != 0)
	case GRF_TYPE_DIB_TRANS:	/* 圧縮なし＆インデックス（パレット）カラー＆透過色あり */
#endif/*(GD_USE_IMAGE_TRANS != 0)*/
		return GDDrawPhysicalGrfNoClipDIBNoCompress( hDraw, (GRFHeaderDIB*)pGHeader, pData, nX, nY);

	case GRF_TYPE_DDB:/* 圧縮なし＆ダイレクトカラー */
	case GRF_TYPE_DDB_USER:/* ユーザフォーマット展開型圧縮なし＆ダイレクトカラー */
	case GRF_TYPE_DDBALPHA_USER:/* ユーザフォーマット展開型圧縮なしαプレーン付き＆ダイレクトカラー */
#if		(GD_USE_IMAGE_TRANS != 0)
	case GRF_TYPE_DDB_TRANS:	/* 圧縮なし＆ダイレクトカラー＆透過色あり */
#endif/*(GD_USE_IMAGE_TRANS != 0)*/
		return GDDrawPhysicalGrfDDBNoCompress( hDraw, pGHeader, pData, nX, nY, nX, nY,(short)((pGHeader->nWidth+nX)-1), (short)(nY+pGHeader->nHeight-1));

	default:
		break;

	}

	return FALSE;
}
