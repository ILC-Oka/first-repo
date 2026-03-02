#include <genifa.h>
#include <gprivate.h>
#include <gwin.h>



static GBitBltSrc gbSrcParam;
static GBitBltDest gbDestParam;

typedef struct _GDZoom{
	GRect rSrc;			/*  init時指定必要 */
	GRect rSrcClip;		/*  init時指定必要 */
	GRect rDst;			/*  init時指定必要 */
	GRect rDstClip;		/*  init時指定必要 */

	/* 内部計算で使用する変数 */
	short sa_yA, sa_xA;
	short sa_yB, sa_xB;

	long inc_y, inc_x;
	long dec_y, dec_x;
	long e_y, e_x;

	short saki_y, saki_x;
	short moto_y, moto_x;
	short mae_moto_y, mae_moto_x;
	short n_work;
}GDZoom;

static void GDZoomInit( GDZoom *param );
static int GDZoomGetData( GDZoom *param, GRect *rSrcData, short *nDstX, short *nDstY );

/* ワーク用バッファ領域 */
/* static unsigned short nWorkArea[MAX_WIDTH_RESOLUTION * MAX_HEIGHT_RESOLUTION * 2]; */
static unsigned short nWorkArea[MAX_WIDTH_RESOLUTION * MAX_HEIGHT_RESOLUTION];


void GDEffectParamInit(GBitBltSrc *gbSrc) {
	memcpy(&gbSrcParam, gbSrc, sizeof(GBitBltSrc));
	GDMZeroClear(&gbDestParam, sizeof(GBitBltDest));
}

void GDEffectParamSetMove(short nX, short nY, short nWidth, short nHeight) {
	gbDestParam.nX = nX;
	gbDestParam.nY = nY;
	gbDestParam.nWidth = nWidth;
	gbDestParam.nHeight = nHeight;
}

void GDEffectParamSetStretch(short nWidth, short nHeight) {
	gbDestParam.nWidth = nWidth;
	gbDestParam.nHeight = nHeight;
}

void GDEffectParamSetResize(short nWidth, short nHeight) {
	gbDestParam.nWidth = nWidth;
	gbDestParam.nHeight = nHeight;
}

void GDEffectParamViewChange(short nX, short nY, short nWidth, short nHeight) {
	gbSrcParam.nX = nX;
	gbSrcParam.nY = nY;
	gbSrcParam.nWidth = nWidth;
	gbSrcParam.nHeight = nHeight;
}

void GDEffectParamSetRotate(short nAngle, unsigned char ucCenter) {
	if(nAngle != 0) {
		gbDestParam.ucIsRotate = 1;
		gbDestParam.geRotate.nAngle = nAngle;
		gbDestParam.geRotate.ucCenter = ucCenter;
	} else {
		gbDestParam.ucIsRotate = 0;
		gbDestParam.geRotate.nAngle = 0;
		gbDestParam.geRotate.ucCenter = 0;
	}
}

void GDEffectParamSetSlant(short nHorizonAngle, short nVerticalAngle) {
	if((nHorizonAngle != 0) || (nVerticalAngle != 0)) {
		gbDestParam.ucIsSlant = 1;
		gbDestParam.geSlant.nHorizontalAngle = nHorizonAngle;
		gbDestParam.geSlant.nVerticalAngle = nVerticalAngle;
	} else {
		gbDestParam.ucIsSlant = 0;
		gbDestParam.geSlant.nHorizontalAngle = 0;
		gbDestParam.geSlant.nVerticalAngle = 0;
	}
}

void GDEffectParamSetAlpha(unsigned char ucStatus) {
	gbDestParam.ucIsUseAlpha = ucStatus;
}

void GDEffectParamGet(GBitBltSrc *gbSrc, GBitBltDest *gbDest) {
	memcpy(gbSrc, &gbSrcParam, sizeof(GBitBltSrc));
	memcpy(gbDest, &gbDestParam, sizeof(GBitBltDest));
}

void GDEffectParamSet(GBitBltSrc *gbSrc, GBitBltDest *gbDest) {
	memcpy(&gbSrcParam, gbSrc, sizeof(GBitBltSrc));
	memcpy(&gbDestParam, gbDest, sizeof(GBitBltDest));
}

static int	GDEffectGetColorMaskOffset(GColor gcMask)
{
	int		nOffset;

	for(nOffset = 0; nOffset < 32; nOffset++) {
		if(gcMask & 0x00000001) {
			break;
		}
		gcMask >>= 1;
	}

	return nOffset;
}


static int	GDEffectGetColorMaskBits(GColor gcMask)
{
	int		nOffset;
	int		nBits  = 0;

	for(nOffset = 0; nOffset < 32; nOffset++) {
		if(gcMask & 0x00000001) {
			break;
		}
		gcMask >>= 1;
	}
	for(nBits = 0; nBits < 32; nBits++) {
		if(!(gcMask & 0x00000001)) {
			break;
		}
		gcMask >>= 1;
	}

	return nBits;
}


/*
*
*   <histroy>:  0.00       インタフェース作成日
*				1.00       実体作成作成
*
*	<summary>:	カラーモードエフェクト
*
*	<parameter>:	(i) HGVRAM hVram;				: VRAMハンドル
*					(i) GRect pgrRect;				: エフェクト適用矩形
*					(i) unsigned char ucColorMode;	: カラーモード
*							GEFFECT_COLORMODE_GRAYSCALE : グレースケール
*							GEFFECT_COLORMODE_PARAM     : パラメータ指定
*					(i) unsigned char ucRParam;		: 色パラメータ(赤)
*					(i) unsigned char ucGParam;		: 色パラメータ(緑)
*					(i) unsigned char ucBParam;		: 色パラメータ(青)
*
*	<return>:	なし
*
*	<description>:	指定したVRAMハンドルの仮想VRAMの、grAreaの領域に対して
*					指定したカラーモード効果を適用する。
*
*/
void GDEffectColorMode( HGDRAW hDraw, GRect *pgrRect, unsigned char ucColorMode,
					                                  unsigned char ucRParam,
					                                  unsigned char ucGParam,
					                                  unsigned char ucBParam)
{
	short nY,nX;
	short nXmin;
	short nYmin;
	short nXmax;
	short nYmax;
	GVram *pVram;
	int nScreenWidth;
	unsigned long	gcYVal;										/*  GColor */
	unsigned long	gcRedVal, gcGreenVal, gcBlueVal;			/*  GColor */
	unsigned long	gcRedMask , gcGreenMask , gcBlueMask;		/*  GColor */
	int		nRedOffset, nGreenOffset, nBlueOffset;
	int		nRedBits  , nGreenBits  , nBlueBits;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pVram = (GVram*)hDraw->hDrawVram;
	nScreenWidth = pVram->nWidth;

	nXmax = pgrRect->nXmax;
	nYmax = pgrRect->nYmax;
	nXmin = pgrRect->nXmin;
	nYmin = pgrRect->nYmin;

	/*  色要素毎のマスク情報 */
	gcRedMask   = pVram->gcRedMask;							/*  */
	gcGreenMask = pVram->gcGreenMask;						/*  */
	gcBlueMask  = pVram->gcBlueMask;						/*  */
	/*  色要素毎のLSBからのオフセット位置 */
	nRedOffset   = GDEffectGetColorMaskOffset(gcRedMask  );	/*  */
	nGreenOffset = GDEffectGetColorMaskOffset(gcGreenMask);	/*  */
	nBlueOffset  = GDEffectGetColorMaskOffset(gcBlueMask );	/*  */
	/*  色要素毎の使用ビット数 */
	nRedBits   = GDEffectGetColorMaskBits(gcRedMask  );		/*  */
	nGreenBits = GDEffectGetColorMaskBits(gcGreenMask);		/*  */
	nBlueBits  = GDEffectGetColorMaskBits(gcBlueMask );		/*  */

	switch(pVram->nBitsPerPixel) {
		case 8:
		default:
			/* 8BPPでは色絡みのエフェクトは効果が無いので未対応とする	*/
			break;

		case 16:
			for(nY = nYmin ; nY<=nYmax; nY++ ){
				unsigned short *	pusSrc;

				pusSrc = (unsigned short *)pVram->pcFrameBuffer;
				pusSrc += ((nY * pVram->nWidth) + nXmin);
				for( nX = nXmin; nX<=nXmax; nX++ ){
					GColor	gcSrc = (GColor)(*pusSrc);
					gcRedVal   = ((gcSrc & gcRedMask  ) >> nRedOffset  ) << (8 - nRedBits  );
					gcGreenVal = ((gcSrc & gcGreenMask) >> nGreenOffset) << (8 - nGreenBits);
					gcBlueVal  = ((gcSrc & gcBlueMask ) >> nBlueOffset ) << (8 - nBlueBits );

					/* Y = 0.298912*R + 0.586611*G + 0.114478*B */
					/*  0.298912 * 65536 = 19589 */
					/*  0.586611 * 65536 = 38444 */
					/*  0.114478 * 65536 = 7502 */
					gcYVal = (gcRedVal * 19589) + (gcGreenVal * 38444) + (gcBlueVal * 7502);

					switch(ucColorMode) {
						case GEFFECT_COLORMODE_GRAYSCALE:
							gcRedVal   = gcYVal >> 16;
							gcGreenVal = gcYVal >> 16;
							gcBlueVal  = gcYVal >> 16;
							break;

						case GEFFECT_COLORMODE_PARAM:
							gcRedVal   = (gcYVal * ucRParam) >> 24;
							gcGreenVal = (gcYVal * ucGParam) >> 24;
							gcBlueVal  = (gcYVal * ucBParam) >> 24;
							break;

						default:
							break;
					}

					*pusSrc = (unsigned short)(
							(gcRedVal   >> (8 - nRedBits  ) << nRedOffset  ) |
							(gcGreenVal >> (8 - nGreenBits) << nGreenOffset) |
							(gcBlueVal  >> (8 - nBlueBits ) << nBlueOffset ));

					pusSrc++;
				}
			}
			break;

		case 24:
			for(nY = nYmin ; nY<=nYmax; nY++ ){
				unsigned char *	pucSrc;

				pucSrc = (unsigned char *)pVram->pcFrameBuffer;
				pucSrc += ((nY * pVram->nWidth) + nXmin ) * 3;
				for( nX = nXmin; nX<=nXmax; nX++ ){
					GColor	gcColor = 0x0000;
#ifdef WIN32
					if(gdfEndianBig) {
						unsigned char *	pucColor = (unsigned char *)&gcColor;
						pucColor[1] = pucSrc[0];
						pucColor[2] = pucSrc[1];
						pucColor[3] = pucSrc[2];
					} else {
#endif
						memcpy(&gcColor, pucSrc, 3);
#ifdef WIN32
					}
#endif

					gcRedVal   = ((gcColor & gcRedMask  ) >> nRedOffset  ) << (8 - nRedBits  );
					gcGreenVal = ((gcColor & gcGreenMask) >> nGreenOffset) << (8 - nGreenBits);
					gcBlueVal  = ((gcColor & gcBlueMask ) >> nBlueOffset ) << (8 - nBlueBits );

					/* Y = 0.298912*R + 0.586611*G + 0.114478*B */
					/*  0.298912 * 65536 = 19589 */
					/*  0.586611 * 65536 = 38444 */
					/*  0.114478 * 65536 = 7502 */
					gcYVal = (gcRedVal * 19589) + (gcGreenVal * 38444) + (gcBlueVal * 7502);

					switch(ucColorMode) {
						case GEFFECT_COLORMODE_GRAYSCALE:
							gcRedVal   = gcYVal >> 16;
							gcGreenVal = gcYVal >> 16;
							gcBlueVal  = gcYVal >> 16;
							break;

						case GEFFECT_COLORMODE_PARAM:
							gcRedVal   = (gcYVal * ucRParam) >> 24;
							gcGreenVal = (gcYVal * ucGParam) >> 24;
							gcBlueVal  = (gcYVal * ucBParam) >> 24;
							break;

						default:
							break;
					}

					gcColor = (unsigned long)(
							(gcRedVal   >> (8 - nRedBits  ) << nRedOffset  ) |
							(gcGreenVal >> (8 - nGreenBits) << nGreenOffset) |
							(gcBlueVal  >> (8 - nBlueBits ) << nBlueOffset ));

#ifdef WIN32
					if(gdfEndianBig) {

						unsigned char *	pucColor = (unsigned char *)&gcColor;
						pucSrc[0] = pucColor[1];
						pucSrc[1] = pucColor[2];
						pucSrc[2] = pucColor[3];
					} else {
#endif
						memcpy(pucSrc, &gcColor, 3);
#ifdef WIN32
					}
#endif
					pucSrc += 3;
				}
			}
			break;
	}

	return;
}

/*
*
*   <histroy>:  0.00       インタフェース作成日
*				1.00       実体作成作成
*
*	<summary>:	半透明エフェクト
*
*	<parameter>:	(i) HGVRAM hVram;			: VRAMハンドル
*					(i) GRect grArea;			: エフェクト適用矩形エリア
*					(i) unsigned char ucAlpha;	: 半透明設定値
*
*	<return>:	なし
*
*	<description>:	指定したVRAMハンドルの仮想VRAMの、grAreaの領域のα値を
*					一律でucAlphaとする。
*
*/
void GDEffectAlpha( HGDRAW hDraw, GRect *pgrRect, unsigned char ucAlpha)
{
	short nY,nX;
	short nYmax;
	unsigned char *pPlotPositionAlphaPast;
	unsigned char *pPlotPositionAlpha;
	GVram *pVram;
	int nAlpha = ucAlpha*256/100;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pVram = (GVram*)hDraw->hDrawVram;

	nYmax = min(pgrRect->nYmax, (pVram->nHeight - 1));
	nX = pgrRect->nXmin;
	nY = pgrRect->nYmin;

	pPlotPositionAlphaPast = pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer + (nY * pVram->nAlphaBytesPerLine + nX ));
	for( ; nY<=nYmax; nY++ ){
		for( nX = pgrRect->nXmin; nX<=pgrRect->nXmax; nX++ ){
			if((*pPlotPositionAlpha & 0x80) == 0) {
				*pPlotPositionAlpha = (unsigned char)((short)((*pPlotPositionAlpha) * nAlpha) >> 8);
			}
			pPlotPositionAlpha++;
		}
		pPlotPositionAlphaPast += pVram->nAlphaBytesPerLine;
		pPlotPositionAlpha = pPlotPositionAlphaPast;
	}

	/* α値使用フラグをONとする */
	GDEffectParamSetAlpha(1);
}

#define ALPHA_GRADATION_WORK 200
/*
*
*   <histroy>:  0.00       インタフェース作成日
*				1.00       実体作成作成
*
*	<summary>:	透明グラデーションエフェクト
*
*	<parameter>:	(i) HGVRAM hVram;				: VRAMハンドル
*					(i) GRect grArea;				: エフェクト適用矩形エリア
*					(i) unsigned char ucType;		: グラデーション方向種別
*					(i) unsigned char ucBgnAlpha;	: α値(開始)
*					(i) unsigned char ucEndAlpha;	: α値(終了)
*
*	<return>:	なし
*
*	<description>:	指定したVRAMハンドルの仮想VRAMの、grAreaの領域のα値を
*					一律でucAlphaとする。
*
*/
void GDEffectAlphaGradation( HGDRAW hDraw, GRect *pgrRect, unsigned char ucType, unsigned char ucBgnAlpha, unsigned char ucEndAlpha)
{
/* 	short nYmax; */
/* 	unsigned char *pPlotPositionAlphaPast; */
	unsigned char *pPlotPositionAlpha;
	GVram *pVram;
	unsigned char *ucWorkArea;
	GDZoom zParam;
	GRect rSrcData;
	short nDstX;
	short nDstY;
	unsigned short ucAlpha;

	static unsigned char ucGradationArray[ALPHA_GRADATION_WORK];
	int i;
	int x, y;
	unsigned char ucGradationLevel;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* α値の差分の算出 */
	if(ucEndAlpha >= ucBgnAlpha) {
		ucGradationLevel = (unsigned char)(ucEndAlpha - ucBgnAlpha);
	} else {
		ucGradationLevel = (unsigned char)(ucBgnAlpha - ucEndAlpha);
	}

	/* グラデーションパターンの作成 */
	switch(ucType) {

		case GEFFECT_GRADATION_B_TO_T:			/* 下から上						*/
		case GEFFECT_GRADATION_T_TO_B:			/* 上から下						*/
		case GEFFECT_GRADATION_L_TO_R:			/* 左から右						*/
		case GEFFECT_GRADATION_R_TO_L:			/* 右から左						*/
		case GEFFECT_GRADATION_LT_TO_RB:		/* 左上から右下					*/
		case GEFFECT_GRADATION_RB_TO_LT:		/* 右下から左上					*/
		case GEFFECT_GRADATION_RT_TO_LB:		/* 右上から左下					*/
		case GEFFECT_GRADATION_LB_TO_RT:		/* 左下から右上					*/
		case GEFFECT_GRADATION_LT_TO_ALL:		/* 左上から四方へ				*/
		case GEFFECT_GRADATION_RT_TO_ALL:		/* 右上から四方へ				*/
		case GEFFECT_GRADATION_LB_TO_ALL:		/* 左下から四方へ				*/
		case GEFFECT_GRADATION_RB_TO_ALL:		/* 右下から四方へ				*/
			for(i=0; i<ALPHA_GRADATION_WORK; i++) {
				if(ucEndAlpha >= ucBgnAlpha) {
					ucGradationArray[i] = (unsigned char)(ucBgnAlpha + ucGradationLevel * i / ALPHA_GRADATION_WORK);
				} else {
					ucGradationArray[ALPHA_GRADATION_WORK - i - 1] = (unsigned char)(ucEndAlpha + ucGradationLevel * i / ALPHA_GRADATION_WORK);
				}
			}
			break;

		case GEFFECT_GRADATION_TAB_TO_C:		/* 上と下から中央				*/
		case GEFFECT_GRADATION_LAR_TO_C:		/* 左と右から中央				*/
		case GEFFECT_GRADATION_LTARB_TO_C:		/* 左上と右下から中央			*/
		case GEFFECT_GRADATION_RTALB_TO_C:		/* 右上と左下から中央			*/
		case GEFFECT_GRADATION_ALL_TO_C:		/* 右下から四方へ				*/
			for(i=0; i<(ALPHA_GRADATION_WORK/2); i++) {
				if(ucEndAlpha >= ucBgnAlpha) {
					ucGradationArray[i] = (unsigned char)(ucBgnAlpha + ucGradationLevel * i / (ALPHA_GRADATION_WORK/2));
					ucGradationArray[ALPHA_GRADATION_WORK - i - 1] = (unsigned char)(ucBgnAlpha + ucGradationLevel * i / (ALPHA_GRADATION_WORK/2));
				} else {
					ucGradationArray[(ALPHA_GRADATION_WORK / 2) - i - 1] = (unsigned char)(ucEndAlpha + ucGradationLevel * i / (ALPHA_GRADATION_WORK/2));
					ucGradationArray[(ALPHA_GRADATION_WORK / 2) + i] = (unsigned char)(ucEndAlpha + ucGradationLevel * i / (ALPHA_GRADATION_WORK/2));
				}
			}
			break;

		case GEFFECT_GRADATION_C_TO_TAB:		/* 中央から上と下				*/
		case GEFFECT_GRADATION_C_TO_LAR:		/* 中央から左と右				*/
		case GEFFECT_GRADATION_C_TO_LTARB:		/* 中央から左上と右下			*/
		case GEFFECT_GRADATION_C_TO_RTALB:		/* 中央から右上と左下			*/
		case GEFFECT_GRADATION_C_TO_ALL:		/* 右下から四方へ				*/
			for(i=0; i<(ALPHA_GRADATION_WORK/2); i++) {
				if(ucEndAlpha >= ucBgnAlpha) {
					ucGradationArray[(ALPHA_GRADATION_WORK / 2) - i - 1] = (unsigned char)(ucBgnAlpha + ucGradationLevel * i / (ALPHA_GRADATION_WORK/2));
					ucGradationArray[(ALPHA_GRADATION_WORK / 2) + i] = (unsigned char)(ucBgnAlpha + ucGradationLevel * i / (ALPHA_GRADATION_WORK/2));
				} else {
					ucGradationArray[i] = (unsigned char)(ucEndAlpha + ucGradationLevel * i / (ALPHA_GRADATION_WORK/2));
					ucGradationArray[ALPHA_GRADATION_WORK - i - 1] = (unsigned char)(ucEndAlpha + ucGradationLevel * i / (ALPHA_GRADATION_WORK/2));
				}
			}
			break;

		default:
			break;
	}

	ucWorkArea = (unsigned char *)nWorkArea;

	switch(ucType) {
		case GEFFECT_GRADATION_T_TO_B:			/* 上から下						*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[y];
				}
			}
			break;
			
		case GEFFECT_GRADATION_B_TO_T:			/* 下から上						*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - y - 1];
				}
			}
			break;

		case GEFFECT_GRADATION_TAB_TO_C:		/* 上と下から中央				*/
		case GEFFECT_GRADATION_C_TO_TAB:		/* 中央から上と下				*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[y];
				}
			}
			break;

		case GEFFECT_GRADATION_L_TO_R:			/* 左から右						*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[x];
				}
			}
			break;

		case GEFFECT_GRADATION_R_TO_L:			/* 右から左						*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - x - 1];
				}
			}
			break;

		case GEFFECT_GRADATION_LAR_TO_C:		/* 左と右から中央				*/
		case GEFFECT_GRADATION_C_TO_LAR:		/* 中央から左と右				*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[x];
				}
			}
			break;

		case GEFFECT_GRADATION_LTARB_TO_C:		/* 左上と右下から中央			*/
		case GEFFECT_GRADATION_LT_TO_RB:		/* 左上から右下					*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[y/2+x/2];
				}
			}
			break;
			
		case GEFFECT_GRADATION_C_TO_LTARB:		/* 中央から左上と右下			*/
		case GEFFECT_GRADATION_RB_TO_LT:		/* 右下から左上					*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[(ALPHA_GRADATION_WORK - y - 1)/2 + (ALPHA_GRADATION_WORK - x - 1)/2];
				}
			}
			break;

		case GEFFECT_GRADATION_RT_TO_LB:		/* 右上から左下					*/
		case GEFFECT_GRADATION_RTALB_TO_C:		/* 右上と左下から中央			*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[y/2 + (ALPHA_GRADATION_WORK - x - 1)/2];
				}
			}
			break;
			
		case GEFFECT_GRADATION_LB_TO_RT:		/* 左下から右上					*/
		case GEFFECT_GRADATION_C_TO_RTALB:		/* 中央から右上と左下			*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[(ALPHA_GRADATION_WORK - y - 1)/2 + x/2];
				}
			}
			break;

		case GEFFECT_GRADATION_LT_TO_ALL:		/* 左上から四方へ				*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					if(x >= y) {
						ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[x];
					} else {
						ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[y];
					}
				}
			}
			break;

		case GEFFECT_GRADATION_RT_TO_ALL:		/* 右上から四方へ				*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					if((ALPHA_GRADATION_WORK - x - 1) >= y) {
						ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - x - 1];
					} else {
						ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[y];
					}
				}
			}
			break;

		case GEFFECT_GRADATION_LB_TO_ALL:		/* 左下から四方へ				*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					if(x >= (ALPHA_GRADATION_WORK - y - 1)) {
						ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[x];
					} else {
						ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - y - 1];
					}
				}
			}
			break;

		case GEFFECT_GRADATION_RB_TO_ALL:		/* 右下から四方へ				*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					if((ALPHA_GRADATION_WORK - x - 1) >= (ALPHA_GRADATION_WORK - y - 1)) {
						ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - x - 1];
					} else {
						ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - y - 1];
					}
				}
			}
			break;

		case GEFFECT_GRADATION_ALL_TO_C:		/* 四方から中央へ				*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					if(x >= y) {
						if((ALPHA_GRADATION_WORK - x - 1) >= y) {
							ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[y];
						} else {
							ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[x];
						}
					} else {
						if((ALPHA_GRADATION_WORK - x - 1) >= y) {
							ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[x];
						} else {
							ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[y];
						}
					}
				}
			}
			break;

		case GEFFECT_GRADATION_C_TO_ALL:		/* 中央から四方へ				*/
			for(y=0; y<ALPHA_GRADATION_WORK; y++) {
				for(x=0; x<ALPHA_GRADATION_WORK; x++) {
					if(x >= y) {
						if((ALPHA_GRADATION_WORK - x - 1) >= y) {
							ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - y - 1];
						} else {
							ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - x - 1];
						}
					} else {
						if((ALPHA_GRADATION_WORK - x - 1) >= y) {
							ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - x - 1];
						} else {
							ucWorkArea[ALPHA_GRADATION_WORK * y + x] = ucGradationArray[ALPHA_GRADATION_WORK - y - 1];
						}
					}
				}
			}
			break;

		default:
			break;
	}

	pVram = (GVram*)hDraw->hDrawVram;

	zParam.rSrcClip.nXmin = 0;
	zParam.rSrcClip.nXmax = ALPHA_GRADATION_WORK - 1;
	zParam.rSrcClip.nYmin = 0;
	zParam.rSrcClip.nYmax = ALPHA_GRADATION_WORK - 1;

	zParam.rSrc.nXmin = 0;
	zParam.rSrc.nXmax = ALPHA_GRADATION_WORK - 1;
	zParam.rSrc.nYmin = 0;
	zParam.rSrc.nYmax = ALPHA_GRADATION_WORK - 1;

	zParam.rDstClip.nXmin = 0;
	zParam.rDstClip.nXmax = (short)(pVram->nWidth - 1);
	zParam.rDstClip.nYmin = 0;
	zParam.rDstClip.nYmax = (short)(pVram->nHeight - 1);

	zParam.rDst = *pgrRect;

	GDZoomInit( &zParam );

	/* ワーク領域のデータを、フレームバッファにコピーする */
/* 	nXmax = pgrRect->nXmax; */
/* 	nYmax = pgrRect->nYmax; */
/* 	nX = nXmin = pgrRect->nXmin; */
/* 	nY = nYmin = pgrRect->nYmin; */
/* 	nWidth = (short)(nXmax - nXmin + 1); */
/* 	nHeight = (short)(nYmax - nYmin + 1); */

	pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer);

	for(;;){
		/* 転送データがなくなるまでループ */
		if( !GDZoomGetData( &zParam, &rSrcData, &nDstX, &nDstY ) ){
			break;
		}

/* 		ucAlpha = pMask->pImage->pData[ pMask->pImage->nWidth * rSrcData.nYmin + rSrcData.nXmin]; */
		ucAlpha = ucWorkArea[ ALPHA_GRADATION_WORK * rSrcData.nYmin + rSrcData.nXmin];

		pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer + (nDstY * pVram->nAlphaBytesPerLine + nDstX ));
		if((*pPlotPositionAlpha & 0x80) == 0) {
			*pPlotPositionAlpha = (unsigned char)((short)((*pPlotPositionAlpha) * ucAlpha) / 100);
		}
	}

	/* α値使用フラグをONとする */
	GDEffectParamSetAlpha(1);
}

#define EDGESHADE_WIDTH_MAX 64
/*
*
*   <histroy>:  0.00       インタフェース作成日
*				1.00       実体作成作成
*
*	<summary>:	フチぼかしエフェクト
*
*	<parameter>:	(i) HGVRAM hVram;			: VRAMハンドル
*					(i) GRect grArea;			: エフェクト適用矩形エリア
*					(i) unsigned char ucAlpha;	: 半透明設定値
*
*	<return>:	なし
*
*	<description>:	指定したVRAMハンドルの仮想VRAMの、grAreaの領域のα値を
*					一律でucAlphaとする。
*
*/
void GDEffectEdgeShade( HGDRAW hDraw, GRect *pgrRect, unsigned short nW, unsigned char ucDirection)
{
	short nY,nX;
	short nXmin;
	short nXmax;
	short nYmin;
	short nYmax;
	short nWidth;
	short nHeight;
	unsigned char *pPlotPositionAlphaPast;
	unsigned char *pPlotPositionAlpha;
	GVram *pVram;
/* 	int nAlpha; */
/* 	int nEdgeWidth; */
	int i;

	/* フチぼかしグラデーション管理用一次元配列 */
	static unsigned char ucGradationArray[EDGESHADE_WIDTH_MAX];

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* パラメータの取得処理 */
	pVram = (GVram*)hDraw->hDrawVram;

	nXmin = pgrRect->nXmin;
	nXmax = pgrRect->nXmax;
	nYmin = pgrRect->nYmin;
	nYmax = pgrRect->nYmax;
	nWidth = (short)(nXmax - nXmin + 1);
	nHeight = (short)(nYmax - nYmin + 1);

	/* コントロールの高さ・幅のどちらかが、ぼかし幅*2を下回る場合、ぼかし幅を調整する */
	if((nW * 2) > nWidth) {
		nW = (unsigned short)(nWidth / 2);
	} else if((nW * 2) > nHeight) {
		nW = (unsigned short)(nHeight / 2);
	}

	/* フチぼかし用グラデーション情報作成 */
	for(i=0; i < nW; i++) {
		ucGradationArray[i] = (unsigned char)(256 / nW * i);
	}

	/* 左右方向のフチぼかし処理 */
	if(ucDirection != GEFFECT_SHADE_DIRECTION_UP_AND_DOWN) {
		pPlotPositionAlphaPast = pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer + (nYmin * pVram->nAlphaBytesPerLine + nXmin ));
		for(nY=nYmin; nY <= nYmax; nY++ ) {
			for(nX=0; nX < nW; nX++ ) {
				if((*pPlotPositionAlpha & 0x80) == 0) {
					*pPlotPositionAlpha = (unsigned char)((short)((*pPlotPositionAlpha) * ucGradationArray[nX]) >> 8);
				}
				pPlotPositionAlpha++;
			}

			pPlotPositionAlpha += (nWidth - nW - nW);

			for(nX=0; nX < nW; nX++ ) {
				if((*pPlotPositionAlpha & 0x80) == 0) {
					*pPlotPositionAlpha = (unsigned char)((short)((*pPlotPositionAlpha) * ucGradationArray[nW - nX - 1]) >> 8);
				}
				pPlotPositionAlpha++;
			}

			pPlotPositionAlphaPast += pVram->nAlphaBytesPerLine;
			pPlotPositionAlpha = pPlotPositionAlphaPast;
		}
	}

	/* 上下方向のフチぼかし処理 */
	if(ucDirection != GEFFECT_SHADE_DIRECTION_LEFT_AND_RIGHT) {
		pPlotPositionAlphaPast = pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer + (nYmin * pVram->nAlphaBytesPerLine + nXmin ));
		for(nY=0; nY < nW; nY++ ) {
			for(nX=nXmin; nX <= nXmax; nX++ ) {
				if((*pPlotPositionAlpha & 0x80) == 0) {
					*pPlotPositionAlpha = (unsigned char)((short)((*pPlotPositionAlpha) * ucGradationArray[nY]) >> 8);
				}
				pPlotPositionAlpha++;
			}
			pPlotPositionAlphaPast += pVram->nAlphaBytesPerLine;
			pPlotPositionAlpha = pPlotPositionAlphaPast;
		}

		pPlotPositionAlphaPast = pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer + ((nYmax - nW + 1) * pVram->nAlphaBytesPerLine + nXmin ));
		for(nY=0; nY < nW; nY++ ) {
			for(nX=nXmin; nX <= nXmax; nX++ ) {
				if((*pPlotPositionAlpha & 0x80) == 0) {
					*pPlotPositionAlpha = (unsigned char)((short)((*pPlotPositionAlpha) * ucGradationArray[nW - nY - 1]) >> 8);
				}
				pPlotPositionAlpha++;
			}
			pPlotPositionAlphaPast += pVram->nAlphaBytesPerLine;
			pPlotPositionAlpha = pPlotPositionAlphaPast;
		}
	}

	/* α値使用フラグをONとする */
	GDEffectParamSetAlpha(1);

/*
	pPlotPositionAlphaPast = pPlotPositionAlpha = (unsigned char *)(pVram->pcAlphaFrameBuffer + (nY * pVram->nAlphaBytesPerLine + nX ));
	for( ; nY<=nYmax; nY++ ){
		for( nX = pgrRect->nXmin; nX<=pgrRect->nXmax; nX++ ){

			if((*pPlotPositionAlpha & 0x80) == 0) {
				*pPlotPositionAlpha = (unsigned char)((short)((*pPlotPositionAlpha) * nAlpha) >> 8);
			}
			pPlotPositionAlpha++;
		}
		pPlotPositionAlphaPast += pVram->nAlphaBytesPerLine;
		pPlotPositionAlpha = pPlotPositionAlphaPast;
	}
*/
}

/*
*
*   <histroy>:  0.00       インタフェース作成日
*				1.00       実体作成作成
*
*	<summary>:	ピントぼかしエフェクト
*
*	<parameter>:	(i) HGVRAM hVram;			: VRAMハンドル
*					(i) GRect grArea;			: エフェクト適用矩形エリア
*					(i) unsigned char ucAlpha;	: 半透明設定値
*
*	<return>:	なし
*
*	<description>:	指定したVRAMハンドルの仮想VRAMの、grAreaの領域のα値を
*					一律でucAlphaとする。
*
*/
void GDEffectFocusShade( HGDRAW hDraw, GRect *pgrRect, short nW)
{
	short nY,nX;
	short nXmin;
	short nYmin;
	short nXmax;
	short nYmax;
	short nWidth;
/* 	short nHeight; */
	int nPlotPositionPast;
	int nPlotPosition;
	unsigned short *pSrc;
	GVram *pVram;
	short nShadeNum;
	int nScreenWidth;
	unsigned int nSumR;
	unsigned int nSumG;
	unsigned int nSumB;

	GColor	gcRedMask , gcGreenMask , gcBlueMask;
	GColor	gcRedVal, gcGreenVal, gcBlueVal;
	int		nRedOffset, nGreenOffset, nBlueOffset;
	int		nRedBits  , nGreenBits  , nBlueBits;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pVram = (GVram*)hDraw->hDrawVram;
	nScreenWidth = pVram->nWidth;

	nXmax = pgrRect->nXmax;
	nYmax = pgrRect->nYmax;
	nX = nXmin = pgrRect->nXmin;
	nY = nYmin = pgrRect->nYmin;
	nWidth = (short)(nXmax - nXmin + 1);
/* 	nHeight = (short)(nYmax - nYmin + 1); */

	/*  色要素毎のマスク情報 */
	gcRedMask   = pVram->gcRedMask;							/*  */
	gcGreenMask = pVram->gcGreenMask;						/*  */
	gcBlueMask  = pVram->gcBlueMask;						/*  */
	/*  色要素毎のLSBからのオフセット位置 */
	nRedOffset   = GDEffectGetColorMaskOffset(gcRedMask  );	/*  */
	nGreenOffset = GDEffectGetColorMaskOffset(gcGreenMask);	/*  */
	nBlueOffset  = GDEffectGetColorMaskOffset(gcBlueMask );	/*  */
	/*  色要素毎の使用ビット数 */
	nRedBits   = GDEffectGetColorMaskBits(gcRedMask  );		/*  */
	nGreenBits = GDEffectGetColorMaskBits(gcGreenMask);		/*  */
	nBlueBits  = GDEffectGetColorMaskBits(gcBlueMask );		/*  */

	pSrc = (unsigned short*)pVram->pcFrameBuffer;

	for(nShadeNum = 0; nShadeNum < nW; nShadeNum++) {
		
		nPlotPositionPast = nPlotPosition = nYmin * nScreenWidth + nXmin;
		for(nY = nYmin ; nY<=nYmax; nY++ ){
			for( nX = nXmin; nX<=nXmax; nX++ ){
				nSumR = nSumG = nSumB = 0;

				/* 矩形の左端でなければ、１つ左の色を加算 */
				if(nX != 0) {
					nSumR += (pSrc[nPlotPosition - 1] & gcRedMask);
					nSumG += (pSrc[nPlotPosition - 1] & gcGreenMask);
					nSumB += (pSrc[nPlotPosition - 1] & gcBlueMask);
				} else {
					nSumR += (pSrc[nPlotPosition] & gcRedMask);
					nSumG += (pSrc[nPlotPosition] & gcGreenMask);
					nSumB += (pSrc[nPlotPosition] & gcBlueMask);
				}

				/* 矩形の上端でなければ、１つ上の色を加算 */
				if(nY != 0) {
					nSumR += (pSrc[nPlotPosition - nScreenWidth] & gcRedMask);
					nSumG += (pSrc[nPlotPosition - nScreenWidth] & gcGreenMask);
					nSumB += (pSrc[nPlotPosition - nScreenWidth] & gcBlueMask);
				} else {
					nSumR += (pSrc[nPlotPosition] & gcRedMask);
					nSumG += (pSrc[nPlotPosition] & gcGreenMask);
					nSumB += (pSrc[nPlotPosition] & gcBlueMask);
				}

				/* 矩形の右端でなければ、１つ右の色を加算 */
				if(nX != nXmax) {
					nSumR += (pSrc[nPlotPosition + 1] & gcRedMask);
					nSumG += (pSrc[nPlotPosition + 1] & gcGreenMask);
					nSumB += (pSrc[nPlotPosition + 1] & gcBlueMask);
				} else {
					nSumR += (pSrc[nPlotPosition] & gcRedMask);
					nSumG += (pSrc[nPlotPosition] & gcGreenMask);
					nSumB += (pSrc[nPlotPosition] & gcBlueMask);
				}

				/* 矩形の下端でなければ、１つ下の色を加算 */
				if(nY != nYmax) {
					nSumR += (pSrc[nPlotPosition + nScreenWidth] & gcRedMask);
					nSumG += (pSrc[nPlotPosition + nScreenWidth] & gcGreenMask);
					nSumB += (pSrc[nPlotPosition + nScreenWidth] & gcBlueMask);
				} else {
					nSumR += (pSrc[nPlotPosition] & gcRedMask);
					nSumG += (pSrc[nPlotPosition] & gcGreenMask);
					nSumB += (pSrc[nPlotPosition] & gcBlueMask);
				}

				/* 4で割るため、補正用に各色要素の下位2ビット目に1を足す */
				gcRedVal = (gcRedMask >> (nRedOffset+(nRedBits-1))<< (nRedOffset+1));
				gcGreenVal = (gcGreenMask >> (nGreenOffset+(nGreenBits-1))<< (nGreenOffset+1));
				gcBlueVal = (gcBlueMask >> (nBlueOffset+(nBlueBits-1))<< (nBlueOffset+1));

				/* 隣接する４ピクセルの色の平均色を算出して、ワーク領域に書き込む */
				nWorkArea[nPlotPosition] = (unsigned short)(
											(((nSumR + gcRedVal) & (gcRedMask << 2)) >> 2) |
											(((nSumG + gcGreenVal) & (gcGreenMask << 2)) >> 2) |
											(((nSumB + gcBlueVal) & (gcBlueMask << 2)) >> 2)
										   );
				nPlotPosition++;
			}
			nPlotPositionPast += nScreenWidth;
			nPlotPosition = nPlotPositionPast;
		}
		
		/* ワーク領域のデータを、フレームバッファにコピーする */
		nPlotPosition = nYmin * nScreenWidth + nXmin;
		for(nY = nYmin ; nY<=nYmax; nY++ ){
			GDMMemCopy(&pSrc[nPlotPosition], &nWorkArea[nPlotPosition], sizeof(unsigned short) * nWidth);
			nPlotPosition += nScreenWidth;
		}
	}
}

/*
*
*   <histroy>:  0.00       インタフェース作成日
*				1.00       実体作成作成
*
*	<summary>:	文字ぼかしエフェクト
*
*	<parameter>:	(i) HGVRAM hVram;				: VRAMハンドル
*					(i) GRect grArea;				: エフェクト適用矩形エリア
*					(i) unsigned char ucPhase;		: 描画前・後識別フラグ(0 : BeforePaint / 1 : AfterPaint)
*					(i) short nWidth;				: ぼかし幅
*					(i) unsigned char ucDirection;	: ぼかし方向
*					(i) GColor gcShadeColor;		: ぼかし色
*
*	<return>:	なし
*
*	<description>:	指定したVRAMハンドルの仮想VRAMの、grAreaの領域のα値を
*					一律でucAlphaとする。
*
*	<history>:	2005/02/15	K. Hara
*				・文字ぼかしと文字αを同時に指定した際に文字αが無視されてしまう不具合を対策
*				　-MEMORY_SCREENに事前に格納されているα値をそのまま演算に使用するように変更
*				　-α値の上限が無条件に100%になっていたので、文字α値が設定されている場合には
*				　 その値を上限値とするように変更
*/
void GDEffectTextShade( HGDRAW hDraw, GRect *pgrRect, unsigned char ucPhase, short nW, unsigned char ucDirection, GColor gcShadeColor)
{
	short nY,nX;
	short nXmin;
	short nYmin;
	short nXmax;
	short nYmax;
	short nWidth;
/* 	short nHeight; */
	int nPlotPositionPast;
	int nPlotPosition;
	unsigned short *pSrcRGB;
	unsigned char *pSrcAlpha;
	unsigned char *pWorkAreaAlpha = (unsigned char *)nWorkArea;
	GVram *pVram;
	short nShadeNum;
	int nScreenWidth;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if(nW == 0) {
		return;
	}

	pVram = (GVram*)hDraw->hDrawVram;
	nScreenWidth = pVram->nWidth;

	nXmax = pgrRect->nXmax;
	nYmax = pgrRect->nYmax;
	nX = nXmin = pgrRect->nXmin;
	nY = nYmin = pgrRect->nYmin;
	nWidth = (short)(nXmax - nXmin + 1);

	pSrcRGB = (unsigned short*)pVram->pcFrameBuffer;
	pSrcAlpha = (unsigned char*)pVram->pcAlphaFrameBuffer;

	if(ucPhase == 0) {
/* 文字ぼかし対応 2004/10/19 >> */
		hDraw->ucHasTextShade = 1;
/* 文字ぼかし対応 2004/10/19 << */
		/*=== 描画前処理 ===*/
		nPlotPositionPast = nPlotPosition = nYmin * nScreenWidth + nXmin;
		for(nY = nYmin ; nY<=nYmax; nY++ ){
			for( nX = nXmin; nX<=nXmax; nX++ ){
				pSrcRGB[nPlotPosition] = (unsigned short)gcShadeColor;
				pSrcAlpha[nPlotPosition] = 0;
				pWorkAreaAlpha[nPlotPosition] = 0;
				nPlotPosition++;
			}
			nPlotPositionPast += nScreenWidth;
			nPlotPosition = nPlotPositionPast;
		}
	} else {
		int nAdd;
		
	/* 　GENIFA-17	ぼかし幅変化がリニアでない(1/2)	2005/02/17	Y.Myoi	>> */
#if 0
		if(ucDirection == GEFFECT_SHADE_DIRECTION_ALL) {
			nAdd = 32 / nW;
		} else {
			nAdd = 32 / nW * 2;
		}
		if(nAdd == 0) {
			nAdd = 1;
		}
#endif
	/* 　GENIFA-17	ぼかし幅変化がリニアでない(1/2)	2005/02/17	Y.Myoi	<< */
		/*=== 描画前処理 ===*/
		nPlotPositionPast = nPlotPosition = nYmin * nScreenWidth + nXmin;
		for(nY = nYmin ; nY<=nYmax; nY++ ){
			for( nX = nXmin; nX<=nXmax; nX++ ){
				/*  VRAM内のα値をワークバッファにコピー */
				/*  (ついでに演算に邪魔なのでMSBを落とす) */
				pWorkAreaAlpha[nPlotPosition] = pSrcAlpha[nPlotPosition]&0x7f;
				nPlotPosition++;
			}
			nPlotPositionPast += nScreenWidth;
			nPlotPosition = nPlotPositionPast;
		}

		/*=== 描画後処理 ===*/
		for(nShadeNum = 0; nShadeNum < nW; nShadeNum++) {

			nPlotPositionPast = nPlotPosition = nYmin * nScreenWidth + nXmin;
			for(nY = nYmin ; nY<=nYmax; nY++ ){
				for( nX = nXmin; nX<=nXmax; nX++ ){

					int nCnt = 0;
					
					/* 矩形の左端でなければ、１つ左の色を加算 */
					if(nX != 0) {
						if((pSrcAlpha[nPlotPosition - 1] != 0) && (ucDirection != GEFFECT_SHADE_DIRECTION_UP_AND_DOWN)) {
							nCnt++;
						}
					}
					/* 矩形の上端でなければ、１つ上の色を加算 */
					if(nY != 0) {
						if((pSrcAlpha[nPlotPosition - nScreenWidth] != 0) && (ucDirection != GEFFECT_SHADE_DIRECTION_LEFT_AND_RIGHT)) {
							nCnt++;
						}
					}
					/* 矩形の右端でなければ、１つ右の色を加算 */
					if(nX != nXmax) {
						if((pSrcAlpha[nPlotPosition + 1] != 0) && (ucDirection != GEFFECT_SHADE_DIRECTION_UP_AND_DOWN)) {
							nCnt++;
						}
					}
					/* 矩形の下端でなければ、１つ下の色を加算 */
					if(nY != nYmax) {
						if((pSrcAlpha[nPlotPosition + nScreenWidth] != 0) && (ucDirection != GEFFECT_SHADE_DIRECTION_LEFT_AND_RIGHT)) {
							nCnt++;
						}
					}

			/* 　GENIFA-17	ぼかし幅変化がリニアでない(2/2)	2005/02/17	Y.Myoi	>> */
					if(ucDirection == GEFFECT_SHADE_DIRECTION_ALL) {
						if(nShadeNum == 0)
						{
							nAdd = 1;
						}else{
							nAdd = 32 / nShadeNum;
						}
					} else {
						if(nShadeNum == 0)
						{
							nAdd = 1;
						}else{
							nAdd = 32 / nShadeNum * 2;
						}
					}
					if(nAdd == 0) {
						nAdd = 1;
					}
			/* 　GENIFA-17	ぼかし幅変化がリニアでない(2/2)	2005/02/17	Y.Myoi	<< */
					pWorkAreaAlpha[nPlotPosition] = (unsigned char)(pWorkAreaAlpha[nPlotPosition] + nAdd * nCnt);
/* 					if((80 < pWorkAreaAlpha[nPlotPosition]) && (pWorkAreaAlpha[nPlotPosition] < 100)) { */
/* 						pWorkAreaAlpha[nPlotPosition] = 50; */
/* 					} */
					if(	hDraw->ucHasTextAlpha) {
						/*  文字α値が指定されている場合 */
						/*  ぼかしの上限を文字α値とする */
						if(pWorkAreaAlpha[nPlotPosition] >= hDraw->ucTextAlpha) {	
							pWorkAreaAlpha[nPlotPosition] = hDraw->ucTextAlpha;
						}
					}
					else {
						/*  文字α値が指定されていない場合 */
						/*  ぼかしの上限を100%とする */
						if(pWorkAreaAlpha[nPlotPosition] >= 100) {
							pWorkAreaAlpha[nPlotPosition] = 100;
						}
					}

/* 					if(pSrcAlpha[nPlotPosition] == 100) { */
/* 						pSrcRGB[nPlotPosition] = 0xf0f0; */
/* 					} */
					nPlotPosition++;
				}
				nPlotPositionPast += nScreenWidth;
				nPlotPosition = nPlotPositionPast;
			}

			/* ワーク領域のデータを、フレームバッファにコピーする */
			nPlotPosition = nYmin * nScreenWidth + nXmin;
			for(nY = nYmin ; nY<=nYmax; nY++ ){
				GDMMemCopy(&pSrcAlpha[nPlotPosition], &pWorkAreaAlpha[nPlotPosition], sizeof(unsigned char) * nWidth);
				nPlotPosition += nScreenWidth;
			}
		}
	}

	/* α値使用フラグをONとする */
	GDEffectParamSetAlpha(1);
}


/* >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> */
/* GPIにも同じ処理があるので修正する場合は横展開必要 */
/* できればひとつにまとめたい */

/*
*
*   <histroy>:  1.00       実体作成
*
*	<summary>:	ズーム処理
*
*	<parameter>:	(i) HGVRAM hVram;			: VRAMハンドル
*					(i) GRect grArea;			: エフェクト適用矩形エリア
*					(i) unsigned char ucAlpha;	: 半透明設定値
*
*	<return>:	なし
*
*	<description>:	汎用ズーム処理　座標値のみ計算する
*
*/
static void GDZoomInit( GDZoom *param )
{
	param->sa_xA = (short)(param->rSrc.nXmax - param->rSrc.nXmin + 1);
	param->sa_yA = (short)(param->rSrc.nYmax - param->rSrc.nYmin + 1);
	param->sa_xB = (short)(param->rDst.nXmax - param->rDst.nXmin + 1);
	param->sa_yB = (short)(param->rDst.nYmax - param->rDst.nYmin + 1);
	param->inc_x = param->sa_xA * 2;					/* X方向増分値 */
	param->inc_y = param->sa_yA * 2;					/* Y方向増分値 */
	param->dec_x = param->sa_xB * 2;					/* X方向補正値 */
	param->dec_y = param->sa_yB * 2;					/* Y方向補正値 */
	param->moto_x = param->mae_moto_x = param->rSrc.nXmin;
	param->moto_y = param->mae_moto_y = param->rSrc.nYmin;
	param->e_x = param->sa_xB * -1;					/* X方向誤差 */
	param->e_y = param->sa_yB * -1;					/* Y方向誤差 */

	param->saki_y = param->rDst.nYmin;
	param->saki_x = param->rDst.nXmin;

}

static int GDZoomGetData( GDZoom *param, GRect *rSrcData, short *nDstX, short *nDstY )
{
	GPoint p;
	short in_rect;
	GRect rWork;
	GRect rNew;
	int iRet;
	iRet = 0;

	/*** 縦ループ ***/
	for( ; param->saki_y <= param->rDst.nYmax; param->saki_y++ ){
		/*** 横ループ ***/
		for( ; param->saki_x <= param->rDst.nXmax; param->saki_x++ ){
			if( iRet != 0 ){
				return 1;
			}

			/* 転送先はクリップ範囲内か */
			GPTSetPoint( &p, param->saki_x, param->saki_y );
			in_rect = GRPointInRect( &p, &param->rDstClip );
			if( in_rect ){
				GRSetRect( &rWork,
					param->mae_moto_x,
					param->mae_moto_y,
					param->moto_x,
					param->moto_y );
				/* 転送元もクリップ範囲内か */
				if( GRInceptRect( &rWork, &param->rSrcClip, &rNew ) ){
					*rSrcData = rNew;
					*nDstX = param->saki_x;
					*nDstY = param->saki_y;
					iRet = 1;
				}
			}

			
			param->n_work = param->moto_x;
			param->e_x += param->inc_x;
			if( param->dec_x > 0 ){
				for( ;param->e_x > 0; ){
					param->moto_x++;
					param->e_x -= param->dec_x;
				}
			}
			if( param->n_work != param->moto_x ){
				param->mae_moto_x = (short)(param->n_work + 1);
			}
		}

		param->e_x = param->sa_xB * -1;					/* X方向誤差 */
		param->moto_x = param->mae_moto_x = 0;

		param->n_work = param->moto_y;
		param->e_y += param->inc_y;
		if( param->dec_y > 0 ){
			for( ;param->e_y > 0; ){
				param->moto_y++;
				param->e_y -= param->dec_y;
			}
		}
		if( param->n_work != param->moto_y ){
			param->mae_moto_y = (short)(param->n_work + 1);
		}

		/*  */
		param->saki_x = param->rDst.nXmin;
	}
	return 0;
}
/* GPIにも同じ処理があるので修正する場合は横展開必要 */
/* <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< */


