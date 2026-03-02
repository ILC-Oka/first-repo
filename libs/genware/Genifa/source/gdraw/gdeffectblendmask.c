#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00       インタフェース作成日
*				1.00       実体作成作成
*
*	<summary>:	ブレンドマスクエフェクト
*
*	<parameter>:	(i) HGDRAW hDraw;				: Drawハンドル
*					(i) GRect *pgrRect; 			: コントロールのサイズ
*					(i) unsigned short usMaskID;	: マスクID
*					(i) short nOffsetX; 			: マスクのオフセット値
*					(i) short nOffsetY; 			: マスクのオフセット値
*					(i) short nMaskWidth; 			: マスクイメージの幅
*					(i) short nMaskHeight;			: マスクイメージの高さ
*					(i) unsigned char ucOutOfBoundsEffect; : ブレンドマスクの背景処理フラグ
*
*	<return>:	なし
*
*	<description>:	ブレンドマスクリソースを仮想VRAMの、grAreaの領域に読み込む
*
*/
unsigned char *GDEffectBlendMask(HGDRAW hDraw,
					   GRect *pgrRect, 
					   unsigned short usMaskID,
					   unsigned char *pucMaskPattern,
					   short nOffsetX, 
					   short nOffsetY, 
					   short nMaskWidth, 
					   short nMaskHeight,
					   unsigned char ucOutOfBoundsEffect)
{
	GVram			*pDstVram;		// VRAM領域へのポインタ
	GImage			*pMask;			// マスクデータへのポインタ
	GRect			tDstParam;		// 転送先座標
	short			nWidth;			// ピクチャ矩形幅

	unsigned char	*pucSrcAlpha;	// マスク値
	unsigned char	*pucDstAlphaFB;	// フレームバッファのアドレス
	unsigned char	*pucDstAlphaFBPast;	// フレームバッファテンポラリ
	int				nDX1, nDY1;		// 転送元(拡大縮小前)の矩形サイズ
	int				nDX2, nDY2;		// 転送先(拡大縮小後)の矩形サイズ
	int				nOffset;		// オフセット値
	int				nError;			// 誤差項
	int				nClipX;			// 1ラスタ分の増分値
	int				nAddX[MAX_WIDTH_RESOLUTION];
									// 各ピクセルのX成分の増分値

	GRect			grRest[4];		// 背景処理矩形座標
	short			nRestRect;		// 背景処理矩形数

	short			nXLoop, nYLoop;	// ループカウンタ
	short			nLoop;			//
	unsigned char	*pMaskPattern;	// マスクパターンポインタ
	unsigned char	*pSrcAlphaOlg;

	memset( nAddX, 0, sizeof(int)*MAX_WIDTH_RESOLUTION );

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
//		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) 
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
//		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止
	}
#endif

	/* ブレンドマスクの読み込み */
	pMask = GRCLoadBlendMask( usMaskID );

	/* ブレンドマスクデータの内容有無判定 */
	if( pMask->pImage->pData == NULL ) {
		/* ブレンドマスクデータが無ければ、無処理で終了する */
		return NULL;
	}

	pMaskPattern = NULL;

	//VRAMへのポインタ設定
	pDstVram = (GVram*)hDraw->hDrawVram;

	//パラメータ定義
	//転送先
	tDstParam.nXmin = nOffsetX, 
	tDstParam.nXmax = (short)(nOffsetX + nMaskWidth - 1);
	tDstParam.nYmin = nOffsetY, 
	tDstParam.nYmax = (short)(nOffsetY + nMaskHeight - 1);

	// マスクパターンの拡大縮小処理の必要性の判定
	if( (pMask->pImage->nWidth == nMaskWidth)
	 && (pMask->pImage->nHeight == nMaskHeight)
	 && (nOffsetX == 0)
	 && (nOffsetY == 0))
	{
		//マスクデータへのポインタ
		pucSrcAlpha = (unsigned char*)pMask->pImage->pData;
	} 
	else 
	{
		//コントロールの幅
		nWidth = (short)(pgrRect->nXmax - pgrRect->nXmin + 1);	//イメージの幅

		//縮尺率を求める
		nDX1 = (short)pMask->pImage->nWidth;	//(nDX1, nDY1)	転送元サイズ
		nDY1 = (short)pMask->pImage->nHeight;	//
		nDX2 = (short)nMaskWidth;				//(nDX2, nDY2)	転送先サイズ
		nDY2 = (short)nMaskHeight;				//

		/* マスクパターンが未設定のため拡大・縮小処理を行う */
		if(pucMaskPattern == NULL)
		{
			/* マスクパターン保持領域確保 */
			pMaskPattern = (unsigned char*)GMMemoryAlloc(GMEM_SPACE_USER, 0, pMask->pImage->nHeight * pDstVram->nAlphaBytesPerLine);
			if(pMaskPattern == NULL)
			{
#ifdef CHECK_MEM
				int nCondition = 1;
				GABORTERROR (nCondition, GERROR_NO_MEM);
				GDSetGlobalError (GERROR_NO_MEM);
#endif
				/* 既存のブレンド処理を実行(バッファを使用しない) */
				GDEffectBlendMaskNoBuffer(hDraw, pgrRect, usMaskID, nOffsetX, nOffsetY, nMaskWidth, nMaskHeight, ucOutOfBoundsEffect);
				return NULL;
			}
			pucMaskPattern = pMaskPattern;

			//マスクデータ先頭アドレス
			pucSrcAlpha = (unsigned char*)pMask->pImage->pData;

			//X方向のループで増分を計算
			nClipX = 0;
			nError = -(2*nDX2);
			for( nXLoop = 0; nXLoop < nMaskWidth; nXLoop++) {
				nError += (2 * nDX1);
				nAddX[ nXLoop ] = 0;
				while(nError >= 0) {
					nAddX[ nXLoop ]++;
					nClipX++;
					nError -= (2 * nDX2);
				}
			}

			nError = -(2*nDY2);
			for( nYLoop = 0; nYLoop < nMaskHeight; nYLoop++)
			{
				for( nXLoop = 0; nXLoop < nMaskWidth; nXLoop++)
				{
					*pMaskPattern = *pucSrcAlpha;
					// 次のピクセルへポインタを移動
					pucSrcAlpha += nAddX[ nXLoop ];
					pMaskPattern++;
				}

				// 移動分を一旦元に戻す
				pucSrcAlpha   -= nClipX;

				// 次のラスタへポインタを移動
				nError += (2*nDY1);
				while(nError >= 0)
				{
					//マスクサイズ分加算
					pucSrcAlpha   += pMask->pImage->nWidth;
					nError -= (2*nDY2);
				}
			}
		}

		//マスクデータへのポインタ
		pucSrcAlpha = pucMaskPattern;

		//クリッピング処理
		if ( tDstParam.nYmin < pgrRect->nYmin )
		{
			//オフセット値を求める
			//コントロールの幅分
			nOffset = ((pgrRect->nYmin - tDstParam.nYmin)*nDY1/nDY2) * nWidth;
			pucSrcAlpha += nOffset;				//オフセット分アドレスをずらす
			tDstParam.nYmin = pgrRect->nYmin;	//クリッピングされた位置を最小値とする。
		}

		if ( tDstParam.nXmin < pgrRect->nXmin)
		{
			//オフセット値を求める
			nOffset = ((pgrRect->nXmin - tDstParam.nXmin)*nDX1/nDX2);
			pucSrcAlpha += nOffset;				//オフセット分アドレスをずらす
			tDstParam.nXmin = pgrRect->nXmin;	//クリッピングされた位置を最小値とする。
		}

		if ( tDstParam.nXmax > pgrRect->nXmax )
		{
			tDstParam.nXmax = pgrRect->nXmax;
		}
		if ( tDstParam.nYmax > pgrRect->nYmax )
		{
			tDstParam.nYmax = pgrRect->nYmax;
		}
	}

	//アルファチャネル用VRAMのアドレス
	pucDstAlphaFB = (unsigned char *)(pDstVram->pcAlphaFrameBuffer 
										+ (tDstParam.nYmin * pDstVram->nAlphaBytesPerLine 
										+  tDstParam.nXmin));

	pucDstAlphaFBPast = pucDstAlphaFB;
	pSrcAlphaOlg = pucSrcAlpha;

	for( nYLoop = tDstParam.nYmin; nYLoop <= tDstParam.nYmax; nYLoop++ )
	{
		nOffset = ((nYLoop - tDstParam.nYmin)* nMaskWidth);
		pucSrcAlpha = pSrcAlphaOlg + nOffset;	//オフセット分アドレスをずらす

		for( nXLoop = tDstParam.nXmin; nXLoop <= tDstParam.nXmax; nXLoop++ )
		{
			if((*pucDstAlphaFB & 0x80) == 0) 
			{
				//アルファ値とマスクデータ値の合成
				*pucDstAlphaFB = (unsigned char)((*pucDstAlphaFB) 
													* (*pucSrcAlpha) / 100);
			}
			pucDstAlphaFB++;
			pucSrcAlpha++;
		}
		pucDstAlphaFBPast += pDstVram->nAlphaBytesPerLine;
		pucDstAlphaFB = pucDstAlphaFBPast;
	}

	/* ブレンドマスク背景処理 */
	if( ucOutOfBoundsEffect == GEFFECT_BLENDMASK_DISP_BACK )
	{
		nRestRect = GRRestRect( pgrRect, &tDstParam, grRest );
		for( nLoop = 0; nLoop < nRestRect; nLoop++ )
		{
			GDEffectAlpha( hDraw, &grRest[nLoop], 0 );
		}
	}

	return pucMaskPattern;
}

/*
*
*   <histroy>:  0.00       インタフェース作成日
*				1.00       実体作成作成
*
*	<summary>:	ブレンドマスクエフェクト
*
*	<parameter>:	(i) HGDRAW hDraw;				: Drawハンドル
*					(i) GRect *pgrRect; 			: コントロールのサイズ
*					(i) unsigned short usMaskID;	: マスクID
*					(i) short nOffsetX; 			: マスクのオフセット値
*					(i) short nOffsetY; 			: マスクのオフセット値
*					(i) short nMaskWidth; 			: マスクイメージの幅
*					(i) short nMaskHeight;			: マスクイメージの高さ
*					(i) unsigned char ucOutOfBoundsEffect; : ブレンドマスクの背景処理フラグ
*
*	<return>:	なし
*
*	<description>:	ブレンドマスクリソースを仮想VRAMの、grAreaの領域に読み込む
*
*/
void GDEffectBlendMaskNoBuffer(HGDRAW hDraw,
					   GRect *pgrRect, 
					   unsigned short usMaskID,
					   short nOffsetX, 
					   short nOffsetY, 
					   short nMaskWidth, 
					   short nMaskHeight,
					   unsigned char ucOutOfBoundsEffect)
{
	GVram			*pDstVram;				// VRAM領域へのポインタ
	GImage			*pMask;					// マスクデータへのポインタ
	GRect			tDstParam;				// 転送先座標
	short			nWidth;					// ピクチャ矩形幅
	unsigned char	*pucSrcAlpha;			// マスク値
	unsigned char	*pucDstAlphaFB;			// フレームバッファのアドレス
	int				nDX1, nDY1;				// 転送元(拡大縮小前)の矩形サイズ
	int				nDX2, nDY2;				// 転送先(拡大縮小後)の矩形サイズ
	int				nOffset;				// オフセット値
	int				nError;					// 誤差項
	int				nClipX;					// 1ラスタ分の増分値
	int				nAddX[MAX_WIDTH_RESOLUTION];
											// 各ピクセルのX成分の増分値
	short			nXLoop, nYLoop;			// ループカウンタ
	int				nOrgXmin;				//
	int				nOrgYmin;				//
	GRect			grRest[4];				// 背景処理矩形座標
	short			nRestRect;				// 背景処理矩形数
	short			nLoop;					// ループカウンタ

	memset( nAddX, 0, sizeof(int)*MAX_WIDTH_RESOLUTION );

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
//		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) 
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
//		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止
	}
#endif

	/* ブレンドマスクの読み込み */
	pMask = GRCLoadBlendMask( usMaskID );

	/* ブレンドマスクデータの内容有無判定 */
	if( pMask->pImage->pData == NULL ) {
		/* ブレンドマスクデータが無ければ、無処理で終了する */
		return;
	}

	//VRAMへのポインタ設定
	pDstVram = (GVram*)hDraw->hDrawVram;

	//パラメータ定義
	//転送先
	tDstParam.nXmin = nOffsetX, 
	tDstParam.nXmax = (short)(nOffsetX + nMaskWidth - 1);
	tDstParam.nYmin = nOffsetY, 
	tDstParam.nYmax = (short)(nOffsetY + nMaskHeight - 1);

	// クリッピング反映前の表示開始座標を保持
	nOrgXmin = tDstParam.nXmin;		//
	nOrgYmin = tDstParam.nYmin;		//

	//マスクデータ先頭アドレス
	pucSrcAlpha = (unsigned char*)pMask->pImage->pData;

	//コントロールの幅
	nWidth = (short)(pgrRect->nXmax - pgrRect->nXmin + 1);	//イメージの幅

	//縮尺率を求める
	nDX1 = (short)pMask->pImage->nWidth;	//(nDX1, nDY1)	転送元サイズ
	nDY1 = (short)pMask->pImage->nHeight;	//
	nDX2 = (short)nMaskWidth;				//(nDX2, nDY2)	転送先サイズ
	nDY2 = (short)nMaskHeight;				//

	//クリッピング処理
	if ( tDstParam.nYmin < pgrRect->nYmin )
	{
		//オフセット値を求める
		//コントロールの幅分
		nOffset = ((pgrRect->nYmin - tDstParam.nYmin )*nDY1/nDY2) * nWidth;
		pucSrcAlpha      += nOffset;		//オフセット分アドレスをずらす
		tDstParam.nYmin = pgrRect->nYmin;	//クリッピングされた位置を最小値とする。
	}
	if ( tDstParam.nXmin < pgrRect->nXmin)
	{
		//オフセット値を求める
		nOffset = ((pgrRect->nXmin - tDstParam.nXmin)*nDX1/nDX2);
		pucSrcAlpha      += nOffset;		//オフセット分アドレスをずらす
		tDstParam.nXmin = pgrRect->nXmin;	//クリッピングされた位置を最小値とする。
	}
	if ( tDstParam.nXmax > pgrRect->nXmax )
	{
		tDstParam.nXmax = pgrRect->nXmax;
	}
	if ( tDstParam.nYmax > pgrRect->nYmax )
	{
		tDstParam.nYmax = pgrRect->nYmax;
	}

	// ループ回数算出
	nMaskWidth	= tDstParam.nXmax-tDstParam.nXmin+1;
	nMaskHeight = tDstParam.nYmax-tDstParam.nYmin+1;

	//X方向のループで増分を計算
	nClipX = 0;
	nError = -(2*nDX2);
	for(nXLoop = nOrgXmin; nXLoop < tDstParam.nXmin; nXLoop++) {	// クリッピング分移動
		nError += (2*nDX1);
		while(nError >= 0) {
			nError -= (2*nDX2);
		}
	}
	for( nXLoop = 0; nXLoop < nMaskWidth; nXLoop++) {
		nError += (2 * nDX1);
		nAddX[ nXLoop ] = 0;
		while(nError >= 0) {
			nAddX[ nXLoop ]++;
			nClipX++;
			nError -= (2 * nDX2);
		}
	}

	//描画処理
	//描画用フレームバッファのサイズはパネルサイズを意識する必要がある。
	nOffset = (tDstParam.nYmin * pDstVram->nWidth ) + tDstParam.nXmin;
	pucDstAlphaFB = ((unsigned char*)pDstVram->pcAlphaFrameBuffer) + nOffset;

	nError = -(2*nDY2);
	for(nYLoop = nOrgYmin; nYLoop < tDstParam.nYmin; nYLoop++) {	// クリッピング分移動
		nError += (2*nDY1);
		while(nError >= 0) {
			nError -= (2*nDY2);
		}
	}
	for( nYLoop = 0; nYLoop < nMaskHeight; nYLoop++)
	{
		for( nXLoop = 0; nXLoop < nMaskWidth; nXLoop++)
		{
			//最上位ビットが立っていない場合にα値を反映する
			if((*pucDstAlphaFB & 0x80) == 0) {
				if( *pucDstAlphaFB == 0 ){
					//0ならなにも変えなくていい
					;
				}else if( *pucDstAlphaFB == 100 ){
					//現在値が100ならコピーでいい
					*pucDstAlphaFB = *pucSrcAlpha;
				}else{
					*pucDstAlphaFB = (unsigned char)((*pucDstAlphaFB) * (*pucSrcAlpha) / 100);
				}
			}
			// 次のピクセルへポインタを移動
			pucSrcAlpha   += nAddX[ nXLoop ];
			pucDstAlphaFB++;
		}

		// 移動分を一旦元に戻す
		pucSrcAlpha   -= nClipX;

		// 次のラスタへポインタを移動
		nError += (2*nDY1);
		while(nError >= 0)
		{
			//マスクサイズ分加算
			pucSrcAlpha   += pMask->pImage->nWidth;
			nError -= (2*nDY2);
		}

		pucDstAlphaFB += (pDstVram->nWidth - nMaskWidth);
	}

	/* ブレンドマスク背景処理 */
	if( ucOutOfBoundsEffect == GEFFECT_BLENDMASK_DISP_BACK )
	{
		nRestRect = GRRestRect( pgrRect, &tDstParam, grRest );
		for( nLoop = 0; nLoop < nRestRect; nLoop++ )
		{
			GDEffectAlpha( hDraw, &grRest[nLoop], 0 );
		}
	}

}
