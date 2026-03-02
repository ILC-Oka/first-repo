#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	イメージ描画
*
*	<parameter>:	(i) HGDRAW hDraw			:	描画ハンドル
*					(i) GImage *pImage			:	イメージ
*					(i) short nX				:	x座標	
*					(i) short nY				:	y座標
*					(i) short nWidth			:	幅
*					(i) short nHeight			:	高さ
*
*	<return>:	なし
*
*	<description>:	GImageの画像を(nX,nY)からnWidth,nHeightの大きさで描画する。
*					GImageはGenifaで標準サポートする画像のいずれかのデータが
*					入っており、画像種類に応じた処理関数を呼び出す。
*					現時点では、GRF(Genifa Raster Format)のみである。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pImageがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					画像データのデコードが異常終了した場合:
*						画像データ異常(エラーコードGERROR_BAD_IMAGE_DATA)
*						戻り値なし
*/
void	GDDrawImage( HGDRAW hDraw, GImage *pImage, short nX, short nY, short nWidth, short nHeight, unsigned short usResourceID )
{
	GImage gDispImage;
	GRFHeader *pGRFHeader;
#ifdef CHECK_IMAGE_DATA
	short retValue;
#endif

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pImage == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pImage->pImage == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pImage == NULL ){
		return;
	}
	if( pImage->pImage == NULL ){
		return;
	}

	gDispImage.pImage = pImage->pImage;
	if( pImage->pImage->nType >= GRF_TYPE_USER ){
		if( gftFunctionTable.fpGPILoadImage == NULL ){
			/* GPILoadImageが未サポート */
			return;
		}

		if( !gftFunctionTable.fpGPILoadImage( pImage->pImage, &pGRFHeader, usResourceID ) ){
			/* GPILoadImageが不正終了 */
			return;
		}

		if( pGRFHeader == NULL ){
			/* 返したアドレスがNULL */
			return;
		}
		gDispImage.pImage = pGRFHeader;
	}

#ifdef CHECK_IMAGE_DATA
	/* retValue = GDDrawGrf( hDraw, pImage->pImage, pImage->pImage->pData, nX, nY, nWidth, nHeight ); */
	retValue = GDDrawGrf( hDraw, gDispImage.pImage, gDispImage.pImage->pData, nX, nY, nWidth, nHeight );
#else
	/* GDDrawGrf( hDraw, pImage->pImage, pImage->pImage->pData, nX, nY, nWidth, nHeight ); */
	GDDrawGrf( hDraw, gDispImage.pImage, gDispImage.pImage->pData, nX, nY, nWidth, nHeight );
#endif

	/*  ユーザフォーマットのGRFデータの解放処理 */
	switch( gDispImage.pImage->nType ){
		case GRF_TYPE_DDBRLE_USER:
		case GRF_TYPE_DIBRLE_USER:
		case GRF_TYPE_DDB_USER:
		case GRF_TYPE_DIB_USER:
			if( gftFunctionTable.fpGPIReleaseImage == NULL ){
				/* GPIReleaseImageが未サポート */
				break;
			}

			if( gftFunctionTable.fpGPIReleaseImage( gDispImage.pImage, usResourceID ) != 1 ){
				/* GPIReleaseImageが不正終了 */
				break;
			}
			break;
		default:
			break;
	}
	
#ifdef CHECK_IMAGE_DATA
	if (!retValue) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_IMAGE_DATA);
		GDSetError (hDraw, GERROR_BAD_IMAGE_DATA);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}
