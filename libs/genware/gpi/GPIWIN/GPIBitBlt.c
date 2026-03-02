/*
 * $(s)
 * ファイル名
 *			gpibitblt.c
 *
 * 機能
 *			フレームアニメーションに関連するGPI関数群
 *
 * 主関数
 *			GPIGetTransformRect()	- エフェクト後の矩形座標算出
 *			GPIBitBltTransform()	- エフェクト付きブロック転送
 *
 * 著作権
 *			Copyright(c) 2004-2005 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.60  ( '05.06.05   原          )
 *				- ディスプレイ系GPI関数群の改定にあわせてソースを整理
 *				- RGB565に特化したコードを他形式にも対応するように修正
 * 		    ver 1.60  ( '06.05.10   仲野        )
 *				- RGB888環境で正常に表示が出来ない不具合を修正　
 */
#include <windows.h>
#include <stdio.h>

#include "genifa.h"
#include "gwin.h"

// GPIの関数は全てC言語で作成する
#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

#include "gpidefine.h"

//=============================================================================
// カラーマスク用変数
//=============================================================================
static GColor			s_gcSrcMaskRed , s_gcSrcMaskGreen , s_gcSrcMaskBlue ;	//
static GColor			s_gcDstMaskRed , s_gcDstMaskGreen , s_gcDstMaskBlue ;	//
static unsigned char	s_ucSrcShiftRed, s_ucSrcShiftGreen, s_ucSrcShiftBlue;	//
static unsigned char	s_ucDstShiftRed, s_ucDstShiftGreen, s_ucDstShiftBlue;	//
static GColor			s_gcSrcMLBRed  , s_gcSrcMLBGreen  , s_gcSrcMLBBlue  ;	//
static GColor			s_gcDstMLBRed  , s_gcDstMLBGreen  , s_gcDstMLBBlue  ;	//
static GColor			s_gcSrcFillRed , s_gcSrcFillGreen , s_gcSrcFillBlue ;	//
static GColor			s_gcDstFillRed , s_gcDstFillGreen , s_gcDstFillBlue ;	//
static GColor			s_gcDstFullRed , s_gcDstFullGreen , s_gcDstFullBlue ;	//


//=============================================================================
// エフェクト中の頂点座標を各フェーズ毎に保存(逆エフェクト時に使用)
//	※計算順番：拡大縮小⇒水平傾斜⇒垂直傾斜⇒回転⇒移動
//=============================================================================
static int	s_nVX[6/*第１要素*/][9/*第２要素*/];
static int	s_nVY[6            ][9            ];	//	第１要素
													//		0:エフェクト前
													//		1:拡大縮小後
													//		2:水平傾斜後
													//		3:垂直傾斜後
													//		4:回転後
													//		5:移動後
													//	第２要素
													//		0:中央
													//		1:左上原点
													//		2:右上原点
													//		3:右下原点
													//		4:左下原点
													//		5:左上頂点
													//		6:右上頂点
													//		7:右下頂点
													//		8:左下頂点

//=============================================================================
// 高速化の為にGetReverseVertex内で使用するsin/cos値を事前算出しておく
//=============================================================================
static long	s_lRotateSin, s_lRotateCos;				// 回転
static long	s_lVSlantSin, s_lVSlantCos;				// 垂直傾斜
static long	s_lHSlantSin, s_lHSlantCos;				// 水平傾斜


//=============================================================================
// ローカルな関数のプロトタイプ宣言
//=============================================================================
static long	LocalSin(int nDegree);
static long	LocalCos(int nDegree);
static void	CalcRotatePos(int nOX, int nOY, int *pnX, int *pnY, int nDegree);
static void	CalcStretchPos(int nOX, int nOY, int *pnX, int *pnY,
						   int nOrgDX, int nOrgDY, int nNewDX, int nNewDY);
static int GetTransformVertex(
							GBitBltSrc tSrcParam,
							GBitBltDest tDstParam,
							int nX[], int nY[], GRect *pResultRect);
static int	GetReverseVertex(
							GBitBltSrc *pSrcParam,
							GBitBltDest *pDstParam,
							int *pnPX, int *pnPY);
static GColor ColorBlend(	GColor gcBackColor,
							GColor gcForeColor,
							unsigned char ucAlpha);
static GColor ColorDrawingMode(
							GColor gcBackColor,
							GColor gcForeColor,
							unsigned char ucMode);
static void	BitBltSoftAlphaNoEffect_8Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect);
static void	BitBltSoftAlphaNoEffect_16Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect);
static void	BitBltSoftAlphaNoEffect_24Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect);
static void	BitBltSoftAlpha_8Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect);
static void	BitBltSoftAlpha_16Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect);
static void	BitBltSoftAlpha_24Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect);
static void	BitBltSoftAlphaStretchOnly_8Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect);
static void	BitBltSoftAlphaStretchOnly_16Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect);
static void	BitBltSoftAlphaStretchOnly_24Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect);
static void GPIMakeColorParamFull( GColor gcMask, GColor *pFull, GColor gcMLB );

/*
 *	<summary>		:	矩形領域の変形結果領域取得
 *
 *	<parameter>		:	GBitBltSrc	tSrcParam;		- 転送元パラメータ
 *						GBitBltDest	tDstParam;		- 転送先パラメータ
 *						GRect *		ptResultRect;	- 結果矩形
 *
 *	<return>		:	TRUE	- 正常終了
 *						FALSE	- 異常終了(引数不正)
 *
 *	<description>	:	
 *
 *
 */
void	GPIGetTransformRect(GBitBltSrc tSrcParam, GBitBltDest tDstParam, GRect *ptResultRect)
{
	int		nX[9], nY[9];

	(void)GetTransformVertex(tSrcParam, tDstParam, &nX[0], &nY[0], ptResultRect);
}

/*
 *	<summary>		:	RGB各色の最大値取得
 *
 *	<parameter>		:	GColor gcMask;				- カラーマスク値
 *						GColor *pFull;				- 色最大値
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *
 *
 */
void GPIMakeColorParamFull( GColor gcMask, GColor *pFull, GColor gcMLB )
{
	int		i;
	GColor	gcResult;

	gcResult = gcMask;
	for(i=0; (i < 32) && ((gcResult & 1) == 0); i++) {
		gcResult = gcResult >> 1;
	}
	for(i=0; (i < 32) && (gcMLB != 1); i++) {
		gcMLB = gcMLB >> 1;
		gcResult = gcResult << 1;
	}
	*pFull = gcResult;
}

/*
 *	<summary>		:	エフェクト付きブロック転送
 *
 *	<parameter>		:	
 *
 *	<return>		:	TRUE	- 正常終了
 *						FALSE	- 異常終了(引数不正)
 *
 *	<description>	:	
 *
 *
 */
void	GPIBitBltTransform(HGDRAW hSrcGDraw, GBitBltSrc tSrcParam, HGDRAW hDstGDraw, GBitBltDest tDstParam)
{
	GDraw *				pSrcGDraw = (GDraw *)hSrcGDraw;
	GDraw *				pDstGDraw = (GDraw *)hDstGDraw;
	GVram *				pSrcVram;		//
	GVram *				pDstVram;		//
	GRect				tClipRect;		//
	GRect				tBoundRect;		//
	int					nX[9], nY[9];	//
	int					nAngle;			//

	// 引数確認
	if(pSrcGDraw == (GDraw *)NULL || pDstGDraw == (GDraw *)NULL) {
		// 引数不正
		return;
	}
	// VRAMハンドル取得
	pSrcVram = (GVram *)pSrcGDraw->hDrawVram;
	pDstVram = (GVram *)pDstGDraw->hDrawVram;
	if(pSrcVram == (GVram *)NULL || pDstVram == (GVram *)NULL) {
		// 引数不正
		return;
	}

	// クリッピング矩形を解像度範囲内に
	tClipRect = tDstParam.grClip;
	if(tClipRect.nXmin < 0                    )	tClipRect.nXmin = 0;
	if(tClipRect.nYmin < 0                    )	tClipRect.nYmin = 0;
	if(tClipRect.nXmax > (pDstVram->nWidth -1))	tClipRect.nXmax = (pDstVram->nWidth -1);
	if(tClipRect.nYmax > (pDstVram->nHeight-1))	tClipRect.nYmax = (pDstVram->nHeight-1);

	// 色マスクから各種パラメータ取得
	s_gcSrcMaskRed   = pSrcVram->gcRedMask  ;
	s_gcSrcMaskGreen = pSrcVram->gcGreenMask;
	s_gcSrcMaskBlue  = pSrcVram->gcBlueMask ;
	GPIMakeColorParam(s_gcSrcMaskRed  , (char *)&s_ucSrcShiftRed  , &s_gcSrcMLBRed  , &s_gcSrcFillRed  );
	GPIMakeColorParam(s_gcSrcMaskGreen, (char *)&s_ucSrcShiftGreen, &s_gcSrcMLBGreen, &s_gcSrcFillGreen);
	GPIMakeColorParam(s_gcSrcMaskBlue , (char *)&s_ucSrcShiftBlue , &s_gcSrcMLBBlue , &s_gcSrcFillBlue );

	// 色マスクから各種パラメータ取得
	s_gcDstMaskRed   = pDstVram->gcRedMask  ;
	s_gcDstMaskGreen = pDstVram->gcGreenMask;
	s_gcDstMaskBlue  = pDstVram->gcBlueMask ;
	GPIMakeColorParam(s_gcDstMaskRed  , (char *)&s_ucDstShiftRed  , &s_gcDstMLBRed  , &s_gcDstFillRed  );
	GPIMakeColorParam(s_gcDstMaskGreen, (char *)&s_ucDstShiftGreen, &s_gcDstMLBGreen, &s_gcDstFillGreen);
	GPIMakeColorParam(s_gcDstMaskBlue , (char *)&s_ucDstShiftBlue , &s_gcDstMLBBlue , &s_gcDstFillBlue );

	GPIMakeColorParamFull(s_gcDstMaskRed  , &s_gcDstFullRed  , s_gcDstMLBRed  );
	GPIMakeColorParamFull(s_gcDstMaskGreen, &s_gcDstFullGreen, s_gcDstMLBGreen);
	GPIMakeColorParamFull(s_gcDstMaskBlue , &s_gcDstFullBlue , s_gcDstMLBBlue );
	
	//---------------
	// エフェクト無し
	if((tSrcParam.nWidth == tDstParam.nWidth && tSrcParam.nHeight == tDstParam.nHeight) &&	// 拡大・縮小無し
		!tDstParam.ucIsRotate && !tDstParam.ucIsSlant) {									// 回転・傾斜無し
		// 外周線の幅を考慮した描画範囲矩形を準備
		tBoundRect.nXmin = tDstParam.nX-(tSrcParam.nOriginX-tSrcParam.nX);
		tBoundRect.nYmin = tDstParam.nY-(tSrcParam.nOriginY-tSrcParam.nY);
		tBoundRect.nXmax = tBoundRect.nXmin+tSrcParam.nDrawWidth -1;
		tBoundRect.nYmax = tBoundRect.nYmin+tSrcParam.nDrawHeight-1;

		//-------------------
		// 8bitの場合
		if(     pSrcVram->nBitsPerPixel ==  8) {
			BitBltSoftAlphaNoEffect_8Bit(pSrcVram, tSrcParam, pDstVram, tDstParam, tBoundRect, tClipRect);
		}
		//-------------------
		// 16bitの場合
		else if(pSrcVram->nBitsPerPixel == 16) {
			BitBltSoftAlphaNoEffect_16Bit(pSrcVram, tSrcParam, pDstVram, tDstParam, tBoundRect, tClipRect);
		}
		//-------------------
		// 24 or 32 bitの場合
		else {
			BitBltSoftAlphaNoEffect_24Bit(pSrcVram, tSrcParam, pDstVram, tDstParam, tBoundRect, tClipRect);
		}
	}
	//---------------
	// エフェクト有り
	else {
		//---------------
		// 回転・傾斜あり
		if(tDstParam.ucIsRotate || tDstParam.ucIsSlant) {
			// 変形後の描画範囲矩形を算出
			if(!GetTransformVertex(tSrcParam, tDstParam, &nX[0], &nY[0], &tBoundRect)) {
				// 引数不正
				return;
			}
			// 範囲矩形にクリッピングを反映
			if(tBoundRect.nXmin < tClipRect.nXmin)	tBoundRect.nXmin = tClipRect.nXmin;
			if(tBoundRect.nXmax > tClipRect.nXmax)	tBoundRect.nXmax = tClipRect.nXmax;
			if(tBoundRect.nYmin < tClipRect.nYmin)	tBoundRect.nYmin = tClipRect.nYmin;
			if(tBoundRect.nYmax > tClipRect.nYmax)	tBoundRect.nYmax = tClipRect.nYmax;

			// 高速化の為に必要なsin/cos値を事前算出しておく
			nAngle = 360-(((int)tDstParam.geRotate.nAngle)%360);	// 回転
			s_lRotateSin = LocalSin(nAngle);
			s_lRotateCos = LocalCos(nAngle);
			nAngle = 360-tDstParam.geSlant.nVerticalAngle;			// 垂直傾斜
			s_lVSlantSin = LocalSin(nAngle);
			s_lVSlantCos = LocalCos(nAngle);
			nAngle = 360-tDstParam.geSlant.nHorizontalAngle;		// 水平傾斜
			s_lHSlantSin = LocalSin(nAngle);
			s_lHSlantCos = LocalCos(nAngle);

			//-------------------
			// 8bitの場合
			if(pSrcVram->nBitsPerPixel ==  8) {
				BitBltSoftAlpha_8Bit(pSrcVram, tSrcParam, pDstVram, tDstParam, tBoundRect);
			}
			//-------------------
			// 16bitの場合
			else if(pSrcVram->nBitsPerPixel == 16) {
				BitBltSoftAlpha_16Bit(pSrcVram, tSrcParam, pDstVram, tDstParam, tBoundRect);
			}
			//-------------------
			// 24 or 32 bitの場合
			else {
				BitBltSoftAlpha_24Bit(pSrcVram, tSrcParam, pDstVram, tDstParam, tBoundRect);
			}
		}
		//---------------
		// 拡大・縮小のみ
		else {
			// 描画範囲矩形を準備
			tBoundRect.nXmin = tDstParam.nX;
			tBoundRect.nYmin = tDstParam.nY;
			tBoundRect.nXmax = tDstParam.nX+tDstParam.nWidth -1;
			tBoundRect.nYmax = tDstParam.nY+tDstParam.nHeight-1;

			//-------------------
			// 8bitの場合
			if(pSrcVram->nBitsPerPixel ==  8) {
				BitBltSoftAlphaStretchOnly_8Bit(pSrcVram, tSrcParam, pDstVram, tDstParam, tBoundRect, tClipRect);
			}
			//-------------------
			// 16bitの場合
			else if(pSrcVram->nBitsPerPixel == 16) {
				BitBltSoftAlphaStretchOnly_16Bit(pSrcVram, tSrcParam, pDstVram, tDstParam, tBoundRect, tClipRect);
			}
			//-------------------
			// 24 or 32 bitの場合
			else {
				BitBltSoftAlphaStretchOnly_24Bit(pSrcVram, tSrcParam, pDstVram, tDstParam, tBoundRect, tClipRect);

			}
		}
	}

	return;
}

//=============================================================================
// 0°から90°までのsin/cosテーブル(処理速度優先とするために浮動小数点を使用
// せず整数値[×10000]で値を取る）
//=============================================================================
static const struct tagTrigonometric {
	long	lSin;	// sin
	long	lCos;	// cos
} tTrigonometric[] = {	//[°(radian)]
	{    0L, 10000L},	//  0(0.00000)
	{  175L,  9999L},	//  1(0.01745)
	{  349L,  9994L},	//  2(0.03491)
	{  523L,  9986L},	//  3(0.05236)
	{  698L,  9976L},	//  4(0.06981)
	{  872L,  9962L},	//  5(0.08727)
	{ 1045L,  9945L},	//  6(0.10472)
	{ 1219L,  9926L},	//  7(0.12217)
	{ 1392L,  9903L},	//  8(0.13963)
	{ 1564L,  9877L},	//  9(0.15708)
	{ 1737L,  9848L},	// 10(0.17453)
	{ 1908L,  9816L},	// 11(0.19199)
	{ 2079L,  9782L},	// 12(0.20944)
	{ 2250L,  9744L},	// 13(0.22689)
	{ 2419L,  9703L},	// 14(0.24435)
	{ 2588L,  9659L},	// 15(0.26180)
	{ 2756L,  9613L},	// 16(0.27925)
	{ 2924L,  9563L},	// 17(0.29671)
	{ 3090L,  9511L},	// 18(0.31416)
	{ 3256L,  9455L},	// 19(0.33161)
	{ 3420L,  9397L},	// 20(0.34907)
	{ 3584L,  9336L},	// 21(0.36652)
	{ 3746L,  9272L},	// 22(0.38397)
	{ 3907L,  9205L},	// 23(0.40143)
	{ 4067L,  9136L},	// 24(0.41888)
	{ 4226L,  9063L},	// 25(0.43633)
	{ 4384L,  8988L},	// 26(0.45379)
	{ 4540L,  8910L},	// 27(0.47124)
	{ 4695L,  8830L},	// 28(0.48869)
	{ 4848L,  8746L},	// 29(0.50615)
	{ 5000L,  8660L},	// 30(0.52360)
	{ 5150L,  8572L},	// 31(0.54105)
	{ 5299L,  8481L},	// 32(0.55851)
	{ 5446L,  8387L},	// 33(0.57596)
	{ 5592L,  8290L},	// 34(0.59341)
	{ 5736L,  8192L},	// 35(0.61087)
	{ 5878L,  8090L},	// 36(0.62832)
	{ 6018L,  7986L},	// 37(0.64577)
	{ 6157L,  7880L},	// 38(0.66323)
	{ 6293L,  7772L},	// 39(0.68068)
	{ 6428L,  7660L},	// 40(0.69813)
	{ 6561L,  7547L},	// 41(0.71558)
	{ 6691L,  7431L},	// 42(0.73304)
	{ 6820L,  7314L},	// 43(0.75049)
	{ 6947L,  7193L},	// 44(0.76794)
	{ 7071L,  7071L},	// 45(0.78540)
	{ 7193L,  6947L},	// 46(0.80285)
	{ 7314L,  6820L},	// 47(0.82030)
	{ 7431L,  6691L},	// 48(0.83776)
	{ 7547L,  6561L},	// 49(0.85521)
	{ 7660L,  6428L},	// 50(0.87266)
	{ 7772L,  6293L},	// 51(0.89012)
	{ 7880L,  6157L},	// 52(0.90757)
	{ 7986L,  6018L},	// 53(0.92502)
	{ 8090L,  5878L},	// 54(0.94248)
	{ 8192L,  5736L},	// 55(0.95993)
	{ 8290L,  5592L},	// 56(0.97738)
	{ 8387L,  5446L},	// 57(0.99484)
	{ 8481L,  5299L},	// 58(1.01229)
	{ 8572L,  5150L},	// 59(1.02974)
	{ 8660L,  5000L},	// 60(1.04720)
	{ 8746L,  4848L},	// 61(1.06465)
	{ 8830L,  4695L},	// 62(1.08210)
	{ 8910L,  4540L},	// 63(1.09956)
	{ 8988L,  4384L},	// 64(1.11701)
	{ 9063L,  4226L},	// 65(1.13446)
	{ 9136L,  4067L},	// 66(1.15192)
	{ 9205L,  3907L},	// 67(1.16937)
	{ 9272L,  3746L},	// 68(1.18682)
	{ 9336L,  3584L},	// 69(1.20428)
	{ 9397L,  3420L},	// 70(1.22173)
	{ 9455L,  3256L},	// 71(1.23918)
	{ 9511L,  3090L},	// 72(1.25664)
	{ 9563L,  2924L},	// 73(1.27409)
	{ 9613L,  2756L},	// 74(1.29154)
	{ 9659L,  2588L},	// 75(1.30900)
	{ 9703L,  2419L},	// 76(1.32645)
	{ 9744L,  2250L},	// 77(1.34390)
	{ 9782L,  2079L},	// 78(1.36136)
	{ 9816L,  1908L},	// 79(1.37881)
	{ 9848L,  1737L},	// 80(1.39626)
	{ 9877L,  1564L},	// 81(1.41372)
	{ 9903L,  1392L},	// 82(1.43117)
	{ 9926L,  1218L},	// 83(1.44862)
	{ 9945L,  1045L},	// 84(1.46608)
	{ 9962L,   872L},	// 85(1.48353)
	{ 9976L,   698L},	// 86(1.50098)
	{ 9986L,   523L},	// 87(1.51844)
	{ 9994L,   349L},	// 88(1.53589)
	{ 9999L,   175L},	// 89(1.55334)
	{10000L,     0L},	// 90(1.57080)
};

/*---------------------------------------------------------------------------
    LocalSin
---------------------------------------------------------------------------*/
/*
 *	<summary>	:	角度[°]からsin値を算出
 *
 *	<parameter>	:	(i) int nDegree;	:角度[°](時計回り)
 *
 *	<return>	:	sin値[×10000](小数点4桁以下四捨五入)
 *
 */
static long	LocalSin(int nDegree)
{
	long	lSin;

	// マイナス値を補正
	nDegree %= 360;
	if(nDegree < 0) {
		nDegree += 360;
	}

	switch(nDegree/90) {
		case 0:	//   0°～ 89°
			lSin =  tTrigonometric[   (nDegree%90)].lSin;
			break;
		case 1:	//  90°～179°
			lSin =  tTrigonometric[90-(nDegree%90)].lSin;
			break;
		case 2:	// 180°～269°
			lSin = -tTrigonometric[   (nDegree%90)].lSin;
			break;
		case 3:	// 270°～359°
			lSin = -tTrigonometric[90-(nDegree%90)].lSin;
			break;
	}

	return lSin;
}

/*---------------------------------------------------------------------------
    LocalCos
---------------------------------------------------------------------------*/
/*
 *	<summary>	:	角度[°]からcos値を算出
 *
 *	<parameter>	:	(i) int nDegree;	:角度[°](時計回り)
 *
 *	<return>	:	cos値[×10000](小数点4桁以下四捨五入)
 *
 */
static long	LocalCos(int nDegree)
{
	long	lCos;

	// マイナス値を補正
	nDegree %= 360;
	if(nDegree < 0) {
		nDegree += 360;
	}

	switch(nDegree/90) {
		case 0:	//   0°～ 89°
			lCos =  tTrigonometric[   (nDegree%90)].lCos;
			break;
		case 1:	//  90°～179°
			lCos = -tTrigonometric[90-(nDegree%90)].lCos;
			break;
		case 2:	// 180°～269°
			lCos = -tTrigonometric[   (nDegree%90)].lCos;
			break;
		case 3:	// 270°～359°
			lCos =  tTrigonometric[90-(nDegree%90)].lCos;
			break;
	}

	return lCos;
}

/*---------------------------------------------------------------------------
    CalcRotatePos
---------------------------------------------------------------------------*/
/*
 *	<summary>	:	回転位置座標算出
 *
 *	<parameter>	:	(i)   int  nOX;		:回転原点座標
 *					(i)   int  nOY;		:〃
 *					(i/o) int *pnX;		:ターゲット座標および算出結果格納領域
 *					(i/o) int *pnY;		:〃
 *					(i)   int  nDegree;	:角度[°](時計回り)
 *
 *	<return>	:	無し
 *
 */
static void	CalcRotatePos(int nOX, int nOY, int *pnX, int *pnY, int nDegree)
{
	long	lDX, lDY;
	long	lSin, lCos;

	// 中心座標からの距離を算出
	lDX = (long)((*pnX)-nOX);
	lDY = (long)((*pnY)-nOY);
	if(lDX == 0 && lDY == 0) {
		return;
	}

	// sin/cos値を取得
	lSin = LocalSin(nDegree);
	lCos = LocalCos(nDegree);

	// 回転後の座標値を算出
	*pnX = nOX+((int)((lDX*lCos)-(lDY*lSin))/10000L);
	*pnY = nOY+((int)((lDX*lSin)+(lDY*lCos))/10000L);

	return;
}

/*---------------------------------------------------------------------------
    CalcRotatePos2(インライン)
---------------------------------------------------------------------------*/
/*
 *	<summary>	:	回転位置座標算出
 *
 *	<parameter>	:	(i)   int  nOX;		:回転原点座標
 *					(i)   int  nOY;		:〃
 *					(i/o) int  nX;		:ターゲット座標および算出結果格納領域
 *					(i/o) int  nY;		:〃
 *					(i)   long lSin;	:sin値
 *					(i)   long lCos;	:cos値
 *
 *	<return>	:	無し
 *
 */
#define	CalcRotatePos2(nOX, nOY, nX, nY, lSin, lCos) \
{\
	long	lDX, lDY;\
	/* 中心座標からの距離を算出 */\
	lDX = (long)((nX)-nOX);\
	lDY = (long)((nY)-nOY);\
	/* 回転後の座標値を算出 */\
	if(lDX != 0 || lDY != 0) {\
		nX = nOX+((int)((lDX*lCos)-(lDY*lSin))/10000L);\
		nY = nOY+((int)((lDX*lSin)+(lDY*lCos))/10000L);\
	}\
}

/*---------------------------------------------------------------------------
    CalcStretchPos
---------------------------------------------------------------------------*/
/*
 *	<summary>	:	拡大縮小位置座標算出
 *
 *	<parameter>	:	(i)   int  nOX;		:拡大縮小原点座標
 *					(i)   int  nOY;		:〃
 *					(i/o) int *pnX;		:ターゲット座標および算出結果格納領域
 *					(i/o) int *pnY;		:〃
 *					(i)   int  nOrgDX;	:オリジナルサイズ
 *					(i)   int  nOrgDY;	:〃
 *					(i)   int  nNewDX;	:拡大縮小後サイズ
 *					(i)   int  nNewDY;	:〃
 *
 *	<return>	:	無し
 *
 *	<hisyory>	:	2005.03.24	K. Hara
 *					- 拡大縮小原点からの距離が無い場合、算出結果がずれる
 *					  不具合を対策
 *
 */
static void	CalcStretchPos(int nOX, int nOY, int *pnX, int *pnY, int nOrgDX, int nOrgDY, int nNewDX, int nNewDY)
{
	int		nDX;	// 原点からの距離
	int		nDY;	// 〃

	// 原点からの距離を算出
	nDX = (*pnX) - nOX;
	if(     nDX < 0)	nDX -= 1;
	else if(nDX > 0)	nDX += 1;
	// 拡大縮小後の座標値を算出
	if(nOrgDX == 0) {
		// 座標の移動なし
	} else {
		*pnX = nOX + (nDX * nNewDX / nOrgDX);
	}

	// 原点からの距離を算出
	nDY = (*pnY) - nOY;
	if(     nDY < 0)	nDY -= 1;
	else if(nDY > 0)	nDY += 1;
	// 拡大縮小後の座標値を算出
	if(nOrgDY == 0) {
		// 座標の移動なし
	} else {
		*pnY = nOY + (nDY * nNewDY / nOrgDY);
	}

	return;
}

/*---------------------------------------------------------------------------
    CalcStretchPos2(インライン)
---------------------------------------------------------------------------*/
/*
 *	<summary>	:	拡大縮小位置座標算出
 *
 *	<parameter>	:	(i)   int  nOX;		:拡大縮小原点座標
 *					(i)   int  nOY;		:〃
 *					(i/o) int  nX;		:ターゲット座標および算出結果格納領域
 *					(i/o) int  nY;		:〃
 *					(i)   int  nOrgDX;	:オリジナルサイズ
 *					(i)   int  nOrgDY;	:〃
 *					(i)   int  nNewDX;	:拡大縮小後サイズ
 *					(i)   int  nNewDY;	:〃
 *
 *	<return>	:	無し
 *
 *	<hisyory>	:	2005.03.24	K. Hara
 *					- 拡大縮小原点からの距離が無い場合、算出結果がずれる
 *					  不具合を対策
 *
 */
#define	CalcStretchPos2(nOX, nOY, nX, nY, nOrgDX, nOrgDY, nNewDX, nNewDY)\
{\
	register int	nDX;	/* 原点からの距離 */\
	register int	nDY;	/* 〃             */\
\
	/* 原点からの距離を算出 */\
	nDX = nX - (nOX);\
	if(     nDX < 0)	nDX -= 1;\
	else if(nDX > 0)	nDX += 1;\
	/* 拡大縮小後の座標値を算出 */\
	if((nOrgDX) == 0) {\
		/* 座標の移動なし */\
	} else {\
		nX = (nOX) + (nDX * (nNewDX) / (nOrgDX));\
	}\
\
	/* 原点からの距離を算出 */\
	nDY = nY - (nOY);\
	if(     nDY < 0)	nDY -= 1;\
	else if(nDY > 0)	nDY += 1;\
	/* 拡大縮小後の座標値を算出 */\
	if((nOrgDY) == 0) {\
		/* 座標の移動なし */\
	} else {\
		nY = (nOY) + (nDY * (nNewDY) / (nOrgDY));\
	}\
}

/*---------------------------------------------------------------------------
    GetTransformVertex
---------------------------------------------------------------------------*/
/*
 *	<summary>	:	矩形頂点のエフェクト後の座標値を算出
 *
 *	<parameter>	:	(i) GBitBltSrc  tSrcParam;	:
 *					(i) GBitBltDest tDstParam;	:
 *					(o) int nX[5];				:
 *					(o) int nY[5];				:
 *					(o) GRect *pResultRect;		:
 *
 *	<return>	:	TRUE :算出成功
 *					FALSE:算出失敗（パラメータ不正）
 */
static int GetTransformVertex(GBitBltSrc tSrcParam, GBitBltDest tDstParam, int nX[], int nY[], GRect *pResultRect)
{
	int		nOX, nOY;			//
	int		nDX, nDY;			//
	int		nAngle;				// 回転角度

	// 変更前の頂点座標を準備
	//(nX[5],nY[5]             (nX[6],nY[6])
	//  +--------------------------------+
	//	| (nX[1],nY[1])    (nX[2],nY[2]) |
	//  |   +------------------------+   |
	//	|	|      (nX[0],nY[0])     |   |
	//	|   |            +           | ⇔|(外周線の幅/2)
	//	|   |                        |   |
	//	|   +------------------------+   |
	//	| (nX[4],nY[4])    (nX[3],nY[3]) |
	//	+--------------------------------+
	//(nX[8],nY[8]             (nX[7],nY[7])
	//
	nX[0] = (tSrcParam.nOriginX+(tSrcParam.nWidth /2))-1;	// 中央
	nY[0] = (tSrcParam.nOriginY+(tSrcParam.nHeight/2))-1;	//
	nX[1] = tSrcParam.nOriginX;								// 左上原点
	nY[1] = tSrcParam.nOriginY;								//
	nX[2] = tSrcParam.nOriginX+tSrcParam.nWidth -1;			// 右上原点
	nY[2] = tSrcParam.nOriginY;								//
	nX[3] = tSrcParam.nOriginX+tSrcParam.nWidth -1;			// 右下原点
	nY[3] = tSrcParam.nOriginY+tSrcParam.nHeight-1;			//
	nX[4] = tSrcParam.nOriginX;								// 左下原点
	nY[4] = tSrcParam.nOriginY+tSrcParam.nHeight-1;			//
	nX[5] = tSrcParam.nX;									// 左上頂点
	nY[5] = tSrcParam.nY;									//
	nX[6] = tSrcParam.nX+tSrcParam.nDrawWidth -1;			// 右上頂点
	nY[6] = tSrcParam.nY;									//
	nX[7] = tSrcParam.nX+tSrcParam.nDrawWidth -1;			// 右下頂点
	nY[7] = tSrcParam.nY+tSrcParam.nDrawHeight-1;			//
	nX[8] = tSrcParam.nX;									// 左下頂点
	nY[8] = tSrcParam.nY+tSrcParam.nDrawHeight-1;			//
	memcpy(&s_nVX[0][0], &nX[0], sizeof(s_nVX[0]));			// 結果を保持
	memcpy(&s_nVY[0][0], &nY[0], sizeof(s_nVY[0]));

	//-------------------
	// 拡大・縮小
	if(tSrcParam.nWidth != tDstParam.nWidth || tSrcParam.nHeight != tDstParam.nHeight) {
		// 左上頂点(nX1, nY1)を原点に頂点座標を拡大
		nOX = nX[1];
		nOY = nY[1];
		CalcStretchPos(nOX, nOY, &nX[0], &nY[0], tSrcParam.nWidth, tSrcParam.nHeight, tDstParam.nWidth, tDstParam.nHeight);	// 中央
		//																													// 左上原点
		CalcStretchPos(nOX, nOY, &nX[2], &nY[2], tSrcParam.nWidth, tSrcParam.nHeight, tDstParam.nWidth, tDstParam.nHeight);	// 右上原点
		CalcStretchPos(nOX, nOY, &nX[3], &nY[3], tSrcParam.nWidth, tSrcParam.nHeight, tDstParam.nWidth, tDstParam.nHeight);	// 右下原点
		CalcStretchPos(nOX, nOY, &nX[4], &nY[4], tSrcParam.nWidth, tSrcParam.nHeight, tDstParam.nWidth, tDstParam.nHeight);	// 左下原点
		CalcStretchPos(nOX, nOY, &nX[5], &nY[5], tSrcParam.nWidth, tSrcParam.nHeight, tDstParam.nWidth, tDstParam.nHeight);	// 左上頂点
		CalcStretchPos(nOX, nOY, &nX[6], &nY[6], tSrcParam.nWidth, tSrcParam.nHeight, tDstParam.nWidth, tDstParam.nHeight);	// 右上頂点
		CalcStretchPos(nOX, nOY, &nX[7], &nY[7], tSrcParam.nWidth, tSrcParam.nHeight, tDstParam.nWidth, tDstParam.nHeight);	// 右下頂点
		CalcStretchPos(nOX, nOY, &nX[8], &nY[8], tSrcParam.nWidth, tSrcParam.nHeight, tDstParam.nWidth, tDstParam.nHeight);	// 左下頂点
	}
	memcpy(&s_nVX[1][0], &nX[0], sizeof(s_nVX[1]));		// 結果を保持
	memcpy(&s_nVY[1][0], &nY[0], sizeof(s_nVY[1]));

	//-------------------
	// 水平傾斜
	if(tDstParam.ucIsSlant) {	// 傾斜あり
		// 引数判定
		if(tDstParam.geSlant.nHorizontalAngle < -90 || tDstParam.geSlant.nHorizontalAngle > 90) {
			// 傾斜角度範囲外
			return FALSE;
		}
		// 水平
		if(tDstParam.geSlant.nHorizontalAngle != 0) {
			// 底辺をベースに水平傾斜
			nAngle = tDstParam.geSlant.nHorizontalAngle;
			//
			CalcRotatePos(nX[0], nY[4], &nX[0], &nY[0], nAngle);	// 中央
			//
			CalcRotatePos(nX[4], nY[4], &nX[1], &nY[1], nAngle);	// 左上原点
			CalcRotatePos(nX[8], nY[4], &nX[5], &nY[5], nAngle);	// 左上頂点
			CalcRotatePos(nX[8], nY[4], &nX[8], &nY[8], nAngle);	// 左下頂点
			//
			CalcRotatePos(nX[3], nY[3], &nX[2], &nY[2], nAngle);	// 右上原点
			CalcRotatePos(nX[7], nY[3], &nX[6], &nY[6], nAngle);	// 右上頂点
			CalcRotatePos(nX[7], nY[3], &nX[7], &nY[7], nAngle);	// 右下頂点
		}
	}
	memcpy(&s_nVX[2][0], &nX[0], sizeof(s_nVX[2]));		// 結果を保持
	memcpy(&s_nVY[2][0], &nY[0], sizeof(s_nVX[2]));

	//-------------------
	// 垂直傾斜
	if(tDstParam.ucIsSlant) {	// 傾斜あり
		// 引数判定
		if(tDstParam.geSlant.nVerticalAngle < -90 || tDstParam.geSlant.nVerticalAngle > 90) {
			// 傾斜角度範囲外
			return FALSE;
		}
		// 垂直
		if(tDstParam.geSlant.nVerticalAngle != 0 && tDstParam.geSlant.nHorizontalAngle == 0) {
			// 左辺をベースに垂直傾斜
			nAngle = tDstParam.geSlant.nVerticalAngle;
			//
			CalcRotatePos(nX[4], nY[4], &nX[0], &nY[0], nAngle);	// 中央
			// 
			CalcRotatePos(nX[1], nY[1], &nX[2], &nY[2], nAngle);	// 左上原点
			CalcRotatePos(nX[1], nY[5], &nX[6], &nY[6], nAngle);	// 右上頂点
			CalcRotatePos(nX[1], nY[5], &nX[5], &nY[5], nAngle);	// 左上頂点
			//
			CalcRotatePos(nX[4], nY[4], &nX[3], &nY[3], nAngle);	// 右下原点
			CalcRotatePos(nX[4], nY[8], &nX[7], &nY[7], nAngle);	// 右下頂点
			CalcRotatePos(nX[4], nY[8], &nX[8], &nY[8], nAngle);	// 左下頂点
		}
	}
	memcpy(&s_nVX[3][0], &nX[0], sizeof(s_nVX[3]));		// 結果を保持
	memcpy(&s_nVY[3][0], &nY[0], sizeof(s_nVX[3]));

	//-------------------
	// 回転
	if(tDstParam.ucIsRotate) {	// 回転あり
		if(tDstParam.geRotate.nAngle != 0) {
			// 引数判定
			if(tDstParam.geRotate.nAngle < -MAX_ROTATE_ANGLE || tDstParam.geRotate.nAngle > MAX_ROTATE_ANGLE) {
				// 回転角度範囲外
				return FALSE;
			}
			// 中心位置座標を決定
			switch(tDstParam.geRotate.ucCenter) {
				case GEFFECT_ROTATE_CENTER_CENTER:		// 中央
					nOX = nX[0];
					nOY = nY[0];
					break;
				case GEFFECT_ROTATE_CENTER_LEFTTOP:		// 左上
					nOX = nX[1];
					nOY = nY[1];
					break;
				case GEFFECT_ROTATE_CENTER_RIGHTTOP:	// 右上
					nOX = nX[2];
					nOY = nY[2];
					break;
				case GEFFECT_ROTATE_CENTER_RIGHTBOTTOM:	// 右下
					nOX = nX[3];
					nOY = nY[3];
					break;
				case GEFFECT_ROTATE_CENTER_LEFTBOTTOM:	// 左下
					nOX = nX[4];
					nOY = nY[4];
					break;
				default:
					// 中心位置指定不正
					return FALSE;
			}
			// 回転角度を取得
			nAngle = ((int)tDstParam.geRotate.nAngle)%360;
			// 頂点座標を回転
			CalcRotatePos(nOX, nOY, &nX[0], &nY[0], nAngle);	// 中央
			CalcRotatePos(nOX, nOY, &nX[1], &nY[1], nAngle);	// 左上原点
			CalcRotatePos(nOX, nOY, &nX[2], &nY[2], nAngle);	// 右上原点
			CalcRotatePos(nOX, nOY, &nX[3], &nY[3], nAngle);	// 右下原点
			CalcRotatePos(nOX, nOY, &nX[4], &nY[4], nAngle);	// 左下原点
			CalcRotatePos(nOX, nOY, &nX[5], &nY[5], nAngle);	// 左上頂点
			CalcRotatePos(nOX, nOY, &nX[6], &nY[6], nAngle);	// 右上頂点
			CalcRotatePos(nOX, nOY, &nX[7], &nY[7], nAngle);	// 右下頂点
			CalcRotatePos(nOX, nOY, &nX[8], &nY[8], nAngle);	// 左下頂点
		}
	}
	memcpy(&s_nVX[4][0], &nX[0], sizeof(s_nVX[4]));		// 結果を保持
	memcpy(&s_nVY[4][0], &nY[0], sizeof(s_nVX[4]));

	//-------------------
	// 移動
	if(tSrcParam.nOriginX != tDstParam.nX || tSrcParam.nOriginY != tDstParam.nY) {
		// 移動距離を算出
		nDX = tDstParam.nX-tSrcParam.nOriginX;
		nDY = tDstParam.nY-tSrcParam.nOriginY;
		// 頂点座標を移動
		nX[0] += nDX;	nY[0] += nDY;		// 中央
		nX[1] += nDX;	nY[1] += nDY;		// 左上原点
		nX[2] += nDX;	nY[2] += nDY;		// 右上原点
		nX[3] += nDX;	nY[3] += nDY;		// 右下原点
		nX[4] += nDX;	nY[4] += nDY;		// 左下原点
		nX[5] += nDX;	nY[5] += nDY;		// 左上頂点
		nX[6] += nDX;	nY[6] += nDY;		// 右上頂点
		nX[7] += nDX;	nY[7] += nDY;		// 右下頂点
		nX[8] += nDX;	nY[8] += nDY;		// 左下頂点
	}
	memcpy(&s_nVX[5][0], &nX[0], sizeof(s_nVX[5]));		// 結果を保持
	memcpy(&s_nVY[5][0], &nY[0], sizeof(s_nVX[5]));

	//-------------------
	// 戻り値を算出
	pResultRect->nXmin = pResultRect->nXmax = nX[5];
	if(     pResultRect->nXmin > nX[6])	pResultRect->nXmin = nX[6];
	else if(pResultRect->nXmax < nX[6])	pResultRect->nXmax = nX[6];
	if(     pResultRect->nXmin > nX[7])	pResultRect->nXmin = nX[7];
	else if(pResultRect->nXmax < nX[7])	pResultRect->nXmax = nX[7];
	if(     pResultRect->nXmin > nX[8])	pResultRect->nXmin = nX[8];
	else if(pResultRect->nXmax < nX[8])	pResultRect->nXmax = nX[8];
	pResultRect->nYmin = pResultRect->nYmax = nY[5];
	if(     pResultRect->nYmin > nY[6])	pResultRect->nYmin = nY[6];
	else if(pResultRect->nYmax < nY[6])	pResultRect->nYmax = nY[6];
	if(     pResultRect->nYmin > nY[7])	pResultRect->nYmin = nY[7];
	else if(pResultRect->nYmax < nY[7])	pResultRect->nYmax = nY[7];
	if(     pResultRect->nYmin > nY[8])	pResultRect->nYmin = nY[8];
	else if(pResultRect->nYmax < nY[8])	pResultRect->nYmax = nY[8];
	// 計算誤差を考慮して1ピクセル広げる
	pResultRect->nXmin -= 1;
	pResultRect->nYmin -= 1;
	pResultRect->nXmax += 1;
	pResultRect->nYmax += 1;

	return TRUE;
}

/*---------------------------------------------------------------------------
    GetReverseVertex
---------------------------------------------------------------------------*/
/*
 *	<summary>	:	指定座標値をエフェクト前の値に戻す
 *
 *	<parameter>	:	(i) GBitBltSrc  *pSrcParam;	:
 *					(i) GBitBltDest *pDstParam;	:
 *					(i/o) int *pnPX;			:
 *					(i/o) int *pnPY;			:
 *
 *	<return>	:	TRUE :算出成功
 *					FALSE:算出失敗（パラメータ不正）
 */
static int	GetReverseVertex(GBitBltSrc *pSrcParam, GBitBltDest *pDstParam, int *pnPX, int *pnPY)
{
	int		nPX, nPY;		// ターゲット座標(コピー)
	int		nDX, nDY;		// 移動量
	int		nOX, nOY;		// 回転原点

	// ターゲット座標をコピーする
	nPX = *pnPX;
	nPY = *pnPY;

	//-------------------
	// 移動
	if(pSrcParam->nOriginX != pDstParam->nX || pSrcParam->nOriginY != pDstParam->nY) {
		// ターゲット座標を逆移動
		nPX += (pSrcParam->nOriginX-pDstParam->nX);
		nPY += (pSrcParam->nOriginY-pDstParam->nY);
	}

	//-------------------
	// 回転
	if(pDstParam->ucIsRotate) {	// 回転あり
//	 	if(pDstParam->geRotate.nAngle != 0) {
 			// 中心位置座標を決定
			switch(pDstParam->geRotate.ucCenter) {
				default:
				case GEFFECT_ROTATE_CENTER_CENTER:		// 中央
					nOX = s_nVX[3][0];
					nOY = s_nVY[3][0];
					break;
				case GEFFECT_ROTATE_CENTER_LEFTTOP:		// 左上
					nOX = s_nVX[3][1];
					nOY = s_nVY[3][1];
					break;
				case GEFFECT_ROTATE_CENTER_RIGHTTOP:	// 右上
					nOX = s_nVX[3][2];
					nOY = s_nVY[3][2];
					break;
				case GEFFECT_ROTATE_CENTER_RIGHTBOTTOM:	// 右下
					nOX = s_nVX[3][3];
					nOY = s_nVY[3][3];
					break;
				case GEFFECT_ROTATE_CENTER_LEFTBOTTOM:	// 左下
					nOX = s_nVX[3][4];
					nOY = s_nVY[3][4];
					break;
			}
			// ターゲット座標を逆回転
			CalcRotatePos2(nOX, nOY, nPX, nPY, s_lRotateSin, s_lRotateCos);
//		}
	}

	//-------------------
	// 垂直傾斜
	if(pDstParam->ucIsSlant) {	// 傾斜あり
		if(pDstParam->geSlant.nVerticalAngle != 0 && pDstParam->geSlant.nHorizontalAngle == 0) {
			// 左辺をベースに右上頂点を逆傾斜させ移動量を算出
			if((s_nVX[3][3]-s_nVX[3][4]) == 0) {
				nDY = 0;
			}
			else {
				nDY = (s_nVY[3][3]-s_nVY[2][3])*(nPX-s_nVX[3][4])/(s_nVX[3][3]-s_nVX[3][4]);
			}
			nOX = s_nVX[2][4];
			nOY = nPY-nDY;
			CalcRotatePos2(nOX, nOY, nPX, nPY, s_lVSlantSin, s_lVSlantCos);
		}
	}

	//-------------------
	// 水平傾斜
	if(pDstParam->ucIsSlant) {	// 傾斜あり
		if(pDstParam->geSlant.nHorizontalAngle != 0) {
			// 底辺をベースに左上頂点を逆傾斜させ移動量を算出
			if((s_nVY[2][4]-s_nVY[2][1]) == 0 ) {
				nDX = 0;
			}
			else {
				nDX = (s_nVX[2][1]-s_nVX[1][1])*(s_nVY[2][4]-nPY)/(s_nVY[2][4]-s_nVY[2][1]);
			}
			nOX = nPX-nDX;
			nOY = s_nVY[1][4];
			CalcRotatePos2(nOX, nOY, nPX, nPY, s_lHSlantSin, s_lHSlantCos);
		}
	}

	//-------------------
	// 拡大・縮小
	if(pSrcParam->nWidth != pDstParam->nWidth || pSrcParam->nHeight != pDstParam->nHeight) {
		// 左上頂点(nX[1],nX[1])を原点にターゲット座標を逆ストレッチ
		CalcStretchPos2(s_nVX[0][1], s_nVY[0][1], nPX, nPY, pDstParam->nWidth, pDstParam->nHeight,
															pSrcParam->nWidth, pSrcParam->nHeight);
	}

	// 表示範囲内か否かを確認
	if((nPX < pSrcParam->nX || nPX > pSrcParam->nX+pSrcParam->nDrawWidth -1) ||
	   (nPY < pSrcParam->nY || nPY > pSrcParam->nY+pSrcParam->nDrawHeight-1)) {
		// 表示範囲外
		return FALSE;
	}

	//
	*pnPX = nPX;
	*pnPY = nPY;
	return TRUE;
}

/*---------------------------------------------------------------------------
    ColorBlend	- α値を使用した背景色と前景色の混色
---------------------------------------------------------------------------*/
static GColor ColorBlend(GColor gcBackColor, GColor gcForeColor, unsigned char ucAlpha)
{
	GColor	gcForeRed, gcForeGreen, gcForeBlue;	// 前景色色成分
	GColor	gcBackRed, gcBackGreen, gcBackBlue;	// 背景色色成分

	if(     ucAlpha == ALPHA_RANGE_HIGH)	return gcForeColor;	// 非透過
	else if(ucAlpha == ALPHA_RANGE_LOW )	return gcBackColor;	// 透過

	// 前景色の色成分を抽出
	gcForeRed   = GPIGetColorValue(gcForeColor, s_gcSrcMaskRed  , s_ucSrcShiftRed  , s_gcSrcMLBRed  , s_gcSrcFillRed  );
	gcForeGreen = GPIGetColorValue(gcForeColor, s_gcSrcMaskGreen, s_ucSrcShiftGreen, s_gcSrcMLBGreen, s_gcSrcFillGreen);
	gcForeBlue  = GPIGetColorValue(gcForeColor, s_gcSrcMaskBlue , s_ucSrcShiftBlue , s_gcSrcMLBBlue , s_gcSrcFillBlue );

	// 背景色の色成分を抽出
	gcBackRed   = GPIGetColorValue(gcBackColor, s_gcDstMaskRed  , s_ucDstShiftRed  , s_gcDstMLBRed  , s_gcDstFillRed  );
	gcBackGreen = GPIGetColorValue(gcBackColor, s_gcDstMaskGreen, s_ucDstShiftGreen, s_gcDstMLBGreen, s_gcDstFillGreen);
	gcBackBlue  = GPIGetColorValue(gcBackColor, s_gcDstMaskBlue , s_ucDstShiftBlue , s_gcDstMLBBlue , s_gcDstFillBlue );

	// 色成分毎に混色
	gcBackRed   = ((gcForeRed   * ucAlpha) + (gcBackRed   * (100 - ucAlpha))) / 100;
	gcBackGreen = ((gcForeGreen * ucAlpha) + (gcBackGreen * (100 - ucAlpha))) / 100;
	gcBackBlue  = ((gcForeBlue  * ucAlpha) + (gcBackBlue  * (100 - ucAlpha))) / 100;

	// 色成分を合成
	return (GPISetColorValue(gcBackRed  , s_gcDstMaskRed  , s_ucDstShiftRed  ) |
			GPISetColorValue(gcBackGreen, s_gcDstMaskGreen, s_ucDstShiftGreen) |
			GPISetColorValue(gcBackBlue , s_gcDstMaskBlue , s_ucDstShiftBlue ));
}

/*---------------------------------------------------------------------------
    ColorDrawingMode	- 
---------------------------------------------------------------------------*/
static GColor ColorDrawingMode(GColor gcBackColor, GColor gcForeColor, unsigned char ucMode)
{
	GColor	gcResultColor;						// 演算結果
	GColor	gcBackRed, gcBackGreen, gcBackBlue;	// 背景色色成分
	GColor	gcForeRed, gcForeGreen, gcForeBlue;	// 前景色色成分

	switch(ucMode) {
	default:
	case GRASTER_OPERATION_COPY:
		gcResultColor = gcForeColor;
		break;

	case GRASTER_OPERATION_BG_TRANSPARENT:
		break;

	case GRASTER_OPERATION_TRANSPARENT:
		gcResultColor = gcBackColor&gcForeColor;
		break;

	case GRASTER_OPERATION_REVERSE:
		gcResultColor = gcBackColor^gcForeColor;
		break;

	case GRASTER_OPERATION_GHOST:
		gcResultColor = gcBackColor|(~gcForeColor);
		break;

	case GRASTER_OPERATION_NOT_COPY:
		gcResultColor = ~gcForeColor;
		break;

	case GRASTER_OPERATION_NOT_TRANSPARENT:
		gcResultColor = gcBackColor&(~gcForeColor);
		break;

	case GRASTER_OPERATION_NOT_REVERSE:
		gcResultColor = gcBackColor^(~gcForeColor);
		break;

	case GRASTER_OPERATION_NOT_GHOST:
		gcResultColor = gcBackColor|gcForeColor;
		break;

	case GRASTER_OPERATION_DARKEST:
		// 背景色からRGB値抽出
		gcBackRed   = GPIGetColorValue(gcBackColor, s_gcDstMaskRed  , s_ucDstShiftRed  , s_gcDstMLBRed  , s_gcDstFillRed  );
		gcBackGreen = GPIGetColorValue(gcBackColor, s_gcDstMaskGreen, s_ucDstShiftGreen, s_gcDstMLBGreen, s_gcDstFillGreen);
		gcBackBlue  = GPIGetColorValue(gcBackColor, s_gcDstMaskBlue , s_ucDstShiftBlue , s_gcDstMLBBlue , s_gcDstFillBlue );
		// 前景色からRGB値抽出
		gcForeRed   = GPIGetColorValue(gcForeColor, s_gcSrcMaskRed  , s_ucSrcShiftRed  , s_gcSrcMLBRed  , s_gcSrcFillRed  );
		gcForeGreen = GPIGetColorValue(gcForeColor, s_gcSrcMaskGreen, s_ucSrcShiftGreen, s_gcSrcMLBGreen, s_gcSrcFillGreen);
		gcForeBlue  = GPIGetColorValue(gcForeColor, s_gcSrcMaskBlue , s_ucSrcShiftBlue , s_gcSrcMLBBlue , s_gcSrcFillBlue );
		// RGB毎にブレンド処理
		gcBackRed   = (gcBackRed   > gcForeRed  )? gcForeRed  : gcBackRed  ;
		gcBackGreen = (gcBackGreen > gcForeGreen)? gcForeGreen: gcBackGreen;
		gcBackBlue  = (gcBackBlue  > gcForeBlue )? gcForeBlue : gcBackBlue ;

		gcResultColor = (GPISetColorValue(gcBackRed  , s_gcDstMaskRed  , s_ucDstShiftRed  ) |
						 GPISetColorValue(gcBackGreen, s_gcDstMaskGreen, s_ucDstShiftGreen) |
						 GPISetColorValue(gcBackBlue , s_gcDstMaskBlue , s_ucDstShiftBlue ));
		break;

	case GRASTER_OPERATION_LIGHTEST:
		// 背景色からRGB値抽出
		gcBackRed   = GPIGetColorValue(gcBackColor, s_gcDstMaskRed  , s_ucDstShiftRed  , s_gcDstMLBRed  , s_gcDstFillRed  );
		gcBackGreen = GPIGetColorValue(gcBackColor, s_gcDstMaskGreen, s_ucDstShiftGreen, s_gcDstMLBGreen, s_gcDstFillGreen);
		gcBackBlue  = GPIGetColorValue(gcBackColor, s_gcDstMaskBlue , s_ucDstShiftBlue , s_gcDstMLBBlue , s_gcDstFillBlue );
		// 前景色からRGB値抽出
		gcForeRed   = GPIGetColorValue(gcForeColor, s_gcSrcMaskRed  , s_ucSrcShiftRed  , s_gcSrcMLBRed  , s_gcSrcFillRed  );
		gcForeGreen = GPIGetColorValue(gcForeColor, s_gcSrcMaskGreen, s_ucSrcShiftGreen, s_gcSrcMLBGreen, s_gcSrcFillGreen);
		gcForeBlue  = GPIGetColorValue(gcForeColor, s_gcSrcMaskBlue , s_ucSrcShiftBlue , s_gcSrcMLBBlue , s_gcSrcFillBlue );
		// RGB毎にブレンド処理
		gcBackRed   = (gcBackRed   < gcForeRed  )? gcForeRed  : gcBackRed  ;
		gcBackGreen = (gcBackGreen < gcForeGreen)? gcForeGreen: gcBackGreen;
		gcBackBlue  = (gcBackBlue  < gcForeBlue )? gcForeBlue : gcBackBlue ;

		gcResultColor = (GPISetColorValue(gcBackRed  , s_gcDstMaskRed  , s_ucDstShiftRed  ) |
						 GPISetColorValue(gcBackGreen, s_gcDstMaskGreen, s_ucDstShiftGreen) |
						 GPISetColorValue(gcBackBlue , s_gcDstMaskBlue , s_ucDstShiftBlue ));
		break;

	case GRASTER_OPERATION_ADD:
		// 背景色からRGB値抽出
		gcBackRed   = GPIGetColorValue(gcBackColor, s_gcDstMaskRed  , s_ucDstShiftRed  , s_gcDstMLBRed  , s_gcDstFillRed  );
		gcBackGreen = GPIGetColorValue(gcBackColor, s_gcDstMaskGreen, s_ucDstShiftGreen, s_gcDstMLBGreen, s_gcDstFillGreen);
		gcBackBlue  = GPIGetColorValue(gcBackColor, s_gcDstMaskBlue , s_ucDstShiftBlue , s_gcDstMLBBlue , s_gcDstFillBlue );
		// 前景色からRGB値抽出
		gcForeRed   = GPIGetColorValue(gcForeColor, s_gcSrcMaskRed  , s_ucSrcShiftRed  , s_gcSrcMLBRed  , s_gcSrcFillRed  );
		gcForeGreen = GPIGetColorValue(gcForeColor, s_gcSrcMaskGreen, s_ucSrcShiftGreen, s_gcSrcMLBGreen, s_gcSrcFillGreen);
		gcForeBlue  = GPIGetColorValue(gcForeColor, s_gcSrcMaskBlue , s_ucSrcShiftBlue , s_gcSrcMLBBlue , s_gcSrcFillBlue );
		// RGB毎にブレンド処理
		gcBackRed   = gcBackRed  +gcForeRed  ;
		gcBackGreen = gcBackGreen+gcForeGreen;
		gcBackBlue  = gcBackBlue +gcForeBlue ;

		gcResultColor = (GPISetColorValue(gcBackRed  , s_gcDstMaskRed  , s_ucDstShiftRed  ) |
						 GPISetColorValue(gcBackGreen, s_gcDstMaskGreen, s_ucDstShiftGreen) |
						 GPISetColorValue(gcBackBlue , s_gcDstMaskBlue , s_ucDstShiftBlue ));
		break;

	case GRASTER_OPERATION_ADD_PIN:
		// 背景色からRGB値抽出
		gcBackRed   = GPIGetColorValue(gcBackColor, s_gcDstMaskRed  , s_ucDstShiftRed  , s_gcDstMLBRed  , s_gcDstFillRed  );
		gcBackGreen = GPIGetColorValue(gcBackColor, s_gcDstMaskGreen, s_ucDstShiftGreen, s_gcDstMLBGreen, s_gcDstFillGreen);
		gcBackBlue  = GPIGetColorValue(gcBackColor, s_gcDstMaskBlue , s_ucDstShiftBlue , s_gcDstMLBBlue , s_gcDstFillBlue );
		// 前景色からRGB値抽出
		gcForeRed   = GPIGetColorValue(gcForeColor, s_gcSrcMaskRed  , s_ucSrcShiftRed  , s_gcSrcMLBRed  , s_gcSrcFillRed  );
		gcForeGreen = GPIGetColorValue(gcForeColor, s_gcSrcMaskGreen, s_ucSrcShiftGreen, s_gcSrcMLBGreen, s_gcSrcFillGreen);
		gcForeBlue  = GPIGetColorValue(gcForeColor, s_gcSrcMaskBlue , s_ucSrcShiftBlue , s_gcSrcMLBBlue , s_gcSrcFillBlue );
		// RGB毎にブレンド処理
		gcBackRed   = gcBackRed  +gcForeRed  ;	gcBackRed   = (gcBackRed   > s_gcDstFullRed  ) ? s_gcDstFullRed:   gcBackRed  ;
		gcBackGreen = gcBackGreen+gcForeGreen;	gcBackGreen = (gcBackGreen > s_gcDstFullGreen) ? s_gcDstFullGreen: gcBackGreen;
		gcBackBlue  = gcBackBlue +gcForeBlue ;	gcBackBlue  = (gcBackBlue  > s_gcDstFullBlue ) ? s_gcDstFullBlue:  gcBackBlue ;

		gcResultColor = (GPISetColorValue(gcBackRed  , s_gcDstMaskRed  , s_ucDstShiftRed  ) |
						 GPISetColorValue(gcBackGreen, s_gcDstMaskGreen, s_ucDstShiftGreen) |
						 GPISetColorValue(gcBackBlue , s_gcDstMaskBlue , s_ucDstShiftBlue ));
		break;

	case GRASTER_OPERATION_SUBTRACT:
		// 背景色からRGB値抽出
		gcBackRed   = GPIGetColorValue(gcBackColor, s_gcDstMaskRed  , s_ucDstShiftRed  , s_gcDstMLBRed  , s_gcDstFillRed  );
		gcBackGreen = GPIGetColorValue(gcBackColor, s_gcDstMaskGreen, s_ucDstShiftGreen, s_gcDstMLBGreen, s_gcDstFillGreen);
		gcBackBlue  = GPIGetColorValue(gcBackColor, s_gcDstMaskBlue , s_ucDstShiftBlue , s_gcDstMLBBlue , s_gcDstFillBlue );
		// 前景色からRGB値抽出
		gcForeRed   = GPIGetColorValue(gcForeColor, s_gcSrcMaskRed  , s_ucSrcShiftRed  , s_gcSrcMLBRed  , s_gcSrcFillRed  );
		gcForeGreen = GPIGetColorValue(gcForeColor, s_gcSrcMaskGreen, s_ucSrcShiftGreen, s_gcSrcMLBGreen, s_gcSrcFillGreen);
		gcForeBlue  = GPIGetColorValue(gcForeColor, s_gcSrcMaskBlue , s_ucSrcShiftBlue , s_gcSrcMLBBlue , s_gcSrcFillBlue );
		// RGB毎にブレンド処理
		gcBackRed   = (gcBackRed  >= gcForeRed) ? (gcBackRed  - gcForeRed  ): gcBackRed + 0x100 - gcForeRed;
		gcBackGreen = (gcBackGreen >= gcForeGreen) ? (gcBackGreen - gcForeGreen): gcBackGreen + 0x100 - gcForeGreen;
		gcBackBlue  = (gcBackBlue >= gcForeBlue ) ? (gcBackBlue - gcForeBlue): gcBackBlue + 0x100  - gcForeBlue;

		gcResultColor = (GPISetColorValue(gcBackRed  , s_gcDstMaskRed  , s_ucDstShiftRed  ) |
						 GPISetColorValue(gcBackGreen, s_gcDstMaskGreen, s_ucDstShiftGreen) |
						 GPISetColorValue(gcBackBlue , s_gcDstMaskBlue , s_ucDstShiftBlue ));
		break;

	case GRASTER_OPERATION_SUBTRACT_PIN:
		// 背景色からRGB値抽出
		gcBackRed   = GPIGetColorValue(gcBackColor, s_gcDstMaskRed  , s_ucDstShiftRed  , s_gcDstMLBRed  , s_gcDstFillRed  );
		gcBackGreen = GPIGetColorValue(gcBackColor, s_gcDstMaskGreen, s_ucDstShiftGreen, s_gcDstMLBGreen, s_gcDstFillGreen);
		gcBackBlue  = GPIGetColorValue(gcBackColor, s_gcDstMaskBlue , s_ucDstShiftBlue , s_gcDstMLBBlue , s_gcDstFillBlue );
		// 前景色からRGB値抽出
		gcForeRed   = GPIGetColorValue(gcForeColor, s_gcSrcMaskRed  , s_ucSrcShiftRed  , s_gcSrcMLBRed  , s_gcSrcFillRed  );
		gcForeGreen = GPIGetColorValue(gcForeColor, s_gcSrcMaskGreen, s_ucSrcShiftGreen, s_gcSrcMLBGreen, s_gcSrcFillGreen);
		gcForeBlue  = GPIGetColorValue(gcForeColor, s_gcSrcMaskBlue , s_ucSrcShiftBlue , s_gcSrcMLBBlue , s_gcSrcFillBlue );
		// RGB毎にブレンド処理
		gcBackRed   = (gcBackRed   > gcForeRed  ) ? (gcBackRed   - gcForeRed)   : 0 ;
		gcBackGreen = (gcBackGreen > gcForeGreen) ? (gcBackGreen - gcForeGreen) : 0 ;
		gcBackBlue  = (gcBackBlue  > gcForeBlue ) ? (gcBackBlue  - gcForeBlue)  : 0 ;

		gcResultColor = (GPISetColorValue(gcBackRed  , s_gcDstMaskRed  , s_ucDstShiftRed  ) |
						 GPISetColorValue(gcBackGreen, s_gcDstMaskGreen, s_ucDstShiftGreen) |
						 GPISetColorValue(gcBackBlue , s_gcDstMaskBlue , s_ucDstShiftBlue ));
		break;
	}

	return gcResultColor;
}

/*---------------------------------------------------------------------------
    BitBltSoftAlphaNoEffect_8Bit	- 矩形の転送
---------------------------------------------------------------------------*/
static void	BitBltSoftAlphaNoEffect_8Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect)
{
	register int	x, y;				//
	unsigned char *	pucSrcAlphaFB;		//
	unsigned char *	pucSrcFB;			//
	unsigned char *	pucDstFB;			//
	unsigned char	ucSrcAlpha;			//
	int		nOffsetX, nOffsetY;			//
	int		nSrcOffset, nDstOffset;		//
	int		nWidth, nHeight;			//

	// クリッピングを考慮したフレームバッファ内のオフセット量を算出
	nOffsetX = tClipRect.nXmin-tBoundRect.nXmin;
	if(nOffsetX < 0)	nOffsetX = 0;		// クリッピング範囲内ならばオフセット量なし
	nOffsetY = tClipRect.nYmin-tBoundRect.nYmin;
	if(nOffsetY < 0)	nOffsetY = 0;		// 〃
	nSrcOffset = (tSrcParam.nY    +nOffsetY)*pSrcVram->nWidth+(tSrcParam.nX    +nOffsetX);
	nDstOffset = (tBoundRect.nYmin+nOffsetY)*pDstVram->nWidth+(tBoundRect.nXmin+nOffsetX);

	// フレームバッファ上の転送開始位置ポインタを準備
	pucSrcAlphaFB = ((unsigned char *)pSrcVram->pcAlphaFrameBuffer)+nSrcOffset;
	pucSrcFB      = ((unsigned char *)pSrcVram->pcFrameBuffer     )+nSrcOffset;
	pucDstFB      = ((unsigned char *)pDstVram->pcFrameBuffer     )+nDstOffset;

	// 描画範囲矩形にクリッピングを反映
	if(tBoundRect.nXmin < tClipRect.nXmin)	tBoundRect.nXmin = tClipRect.nXmin;
	if(tBoundRect.nXmax > tClipRect.nXmax)	tBoundRect.nXmax = tClipRect.nXmax;
	if(tBoundRect.nYmin < tClipRect.nYmin)	tBoundRect.nYmin = tClipRect.nYmin;
	if(tBoundRect.nYmax > tClipRect.nYmax)	tBoundRect.nYmax = tClipRect.nYmax;

	// ループ回数算出
	nWidth  = tBoundRect.nXmax-tBoundRect.nXmin+1;
	nHeight = tBoundRect.nYmax-tBoundRect.nYmin+1;

	// 8BPPでは描画モードおよび0%以外の未透明度は未対応!!

	for(y = 0; y < nHeight; y++) {
		for(x = 0; x < nWidth; x++) {
			// 透明色ならば未処理で次のピクセルへ
			if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)*pucSrcFB)) {
				// 非透明度0%以外ならば未処理で次のピクセルへ
				if((ucSrcAlpha = (*pucSrcAlphaFB&0x7F)) != ALPHA_RANGE_LOW) {
					// ピクセル描画
					*pucDstFB = *pucSrcFB;
				}
			}
			// 次のピクセルへポインタを移動
			pucSrcAlphaFB++;
			pucSrcFB++;
			pucDstFB++;
		}
		// 次のラスタへポインタを移動
		pucSrcAlphaFB += (pSrcVram->nWidth-nWidth);
		pucSrcFB      += (pSrcVram->nWidth-nWidth);
		pucDstFB      += (pDstVram->nWidth-nWidth);
	}

	return;
}

/*---------------------------------------------------------------------------
    BitBltSoftAlphaNoEffect	- 矩形の転送
---------------------------------------------------------------------------*/
static void	BitBltSoftAlphaNoEffect_16Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect)
{
	register int	x, y;				//
	unsigned char  *pucSrcAlphaFB;		//
	unsigned short *pusSrcFB;			//
	unsigned short *pusDstFB;			//
	unsigned char	ucSrcAlpha;			//
	int		nOffsetX, nOffsetY;			//
	int		nSrcOffset, nDstOffset;		//
	int		nWidth, nHeight;			//

	// クリッピングを考慮したフレームバッファ内のオフセット量を算出
	nOffsetX = tClipRect.nXmin-tBoundRect.nXmin;
	if(nOffsetX < 0)	nOffsetX = 0;		// クリッピング範囲内ならばオフセット量なし
	nOffsetY = tClipRect.nYmin-tBoundRect.nYmin;
	if(nOffsetY < 0)	nOffsetY = 0;		// 〃
	nSrcOffset = (tSrcParam.nY    +nOffsetY)*pSrcVram->nWidth+(tSrcParam.nX    +nOffsetX);
	nDstOffset = (tBoundRect.nYmin+nOffsetY)*pDstVram->nWidth+(tBoundRect.nXmin+nOffsetX);

	// フレームバッファ上の転送開始位置ポインタを準備
	pucSrcAlphaFB = ((unsigned char  *)pSrcVram->pcAlphaFrameBuffer)+nSrcOffset;
	pusSrcFB      = ((unsigned short *)pSrcVram->pcFrameBuffer     )+nSrcOffset;
	pusDstFB      = ((unsigned short *)pDstVram->pcFrameBuffer     )+nDstOffset;

	// 描画範囲矩形にクリッピングを反映
	if(tBoundRect.nXmin < tClipRect.nXmin)	tBoundRect.nXmin = tClipRect.nXmin;
	if(tBoundRect.nXmax > tClipRect.nXmax)	tBoundRect.nXmax = tClipRect.nXmax;
	if(tBoundRect.nYmin < tClipRect.nYmin)	tBoundRect.nYmin = tClipRect.nYmin;
	if(tBoundRect.nYmax > tClipRect.nYmax)	tBoundRect.nYmax = tClipRect.nYmax;

	// ループ回数算出
	nWidth  = tBoundRect.nXmax-tBoundRect.nXmin+1;
	nHeight = tBoundRect.nYmax-tBoundRect.nYmin+1;

	// 描画モードがリプレス(GRASTER_OPERATION_COPY)ならばαブレンディングを優先
	if(tDstParam.geDrawMode.ucDrawingMode == GRASTER_OPERATION_COPY) {
		for(y = 0; y < nHeight; y++) {
			for(x = 0; x < nWidth; x++) {
				// 透明色ならば未処理で次のピクセルへ
				if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)*pusSrcFB)) {
					// 非透明度0%以外ならば未処理で次のピクセルへ
					if((ucSrcAlpha = (*pucSrcAlphaFB&0x7F)) != ALPHA_RANGE_LOW) {
						// ピクセル描画
						*pusDstFB = (unsigned short)ColorBlend(*pusDstFB, *pusSrcFB, ucSrcAlpha);
					}
				}
				// 次のピクセルへポインタを移動
				pucSrcAlphaFB++;
				pusSrcFB++;
				pusDstFB++;
			}
			// 次のラスタへポインタを移動
			pucSrcAlphaFB += (pSrcVram->nWidth-nWidth);
			pusSrcFB      += (pSrcVram->nWidth-nWidth);
			pusDstFB      += (pDstVram->nWidth-nWidth);
		}
	}
	// 描画モードがリプレス以外ならば描画モードを優先
	else {
		for(y = 0; y < nHeight; y++) {
			for(x = 0; x < nWidth; x++) {
				// 透明色ならば未処理で次のピクセルへ移動
				if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)*pusSrcFB)) {
					// 非透明度0%以外ならば未処理で次のピクセルへ
					if((*pucSrcAlphaFB&0x7F) != ALPHA_RANGE_LOW) {
						// ピクセル描画(&ポインタ移動)
						*pusDstFB = (unsigned short)ColorDrawingMode(*pusDstFB, *pusSrcFB, tDstParam.geDrawMode.ucDrawingMode);
					}
				}
				// 次のピクセルへポインタを移動
				pucSrcAlphaFB++;
				pusSrcFB++;
				pusDstFB++;
			}
			// 次のラスタへポインタを移動
			pucSrcAlphaFB += (pSrcVram->nWidth-nWidth);
			pusSrcFB += (pSrcVram->nWidth-nWidth);
			pusDstFB += (pDstVram->nWidth-nWidth);
		}
	}

	return;
}

/*---------------------------------------------------------------------------
    BitBltSoftAlphaNoEffect	- 矩形の転送
---------------------------------------------------------------------------*/
static void	BitBltSoftAlphaNoEffect_24Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect)
{
	register int	x, y;				//
	unsigned char  *pucSrcAlphaFB;		//
	unsigned char *	pucSrcFB;			//
	unsigned char *	pucDstFB;			//
	unsigned char	ucSrcAlpha;			//
	int		nOffsetX, nOffsetY;			//
	int		nSrcOffset, nDstOffset;		//
	int		nWidth, nHeight;			//
	int		nBytesPerPixel;				//
	int		nBitsPerPixel;				//
	GColor	gcColorSrc;					//
	GColor	gcColorDst;					//

	nBitsPerPixel = pSrcVram->nBitsPerPixel;
	nBytesPerPixel = ( pSrcVram->nBitsPerPixel + 7 ) / 8;

	// クリッピングを考慮したフレームバッファ内のオフセット量を算出
	nOffsetX = tClipRect.nXmin-tBoundRect.nXmin;
	if(nOffsetX < 0)	nOffsetX = 0;		// クリッピング範囲内ならばオフセット量なし
	nOffsetY = tClipRect.nYmin-tBoundRect.nYmin;
	if(nOffsetY < 0)	nOffsetY = 0;		// 〃
	nSrcOffset = (tSrcParam.nY    +nOffsetY)*pSrcVram->nWidth+(tSrcParam.nX    +nOffsetX);
	nDstOffset = (tBoundRect.nYmin+nOffsetY)*pDstVram->nWidth+(tBoundRect.nXmin+nOffsetX);

	// フレームバッファ上の転送開始位置ポインタを準備
	pucSrcAlphaFB = ((unsigned char *)pSrcVram->pcAlphaFrameBuffer)+nSrcOffset;
	pucSrcFB      = ((unsigned char *)pSrcVram->pcFrameBuffer     )+(nSrcOffset*nBytesPerPixel);
	pucDstFB      = ((unsigned char *)pDstVram->pcFrameBuffer     )+(nDstOffset*nBytesPerPixel);

	// 描画範囲矩形にクリッピングを反映
	if(tBoundRect.nXmin < tClipRect.nXmin)	tBoundRect.nXmin = tClipRect.nXmin;
	if(tBoundRect.nXmax > tClipRect.nXmax)	tBoundRect.nXmax = tClipRect.nXmax;
	if(tBoundRect.nYmin < tClipRect.nYmin)	tBoundRect.nYmin = tClipRect.nYmin;
	if(tBoundRect.nYmax > tClipRect.nYmax)	tBoundRect.nYmax = tClipRect.nYmax;

	// ループ回数算出
	nWidth  = tBoundRect.nXmax-tBoundRect.nXmin+1;
	nHeight = tBoundRect.nYmax-tBoundRect.nYmin+1;

	// 描画モードがリプレス(GRASTER_OPERATION_COPY)ならばαブレンディングを優先
	if(tDstParam.geDrawMode.ucDrawingMode == GRASTER_OPERATION_COPY) {
		for(y = 0; y < nHeight; y++) {
			for(x = 0; x < nWidth; x++) {
				// 透明色ならば未処理で次のピクセルへ
				GET_FB_TO_COLOR( pucSrcFB, nBitsPerPixel, gcColorSrc );
				if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)gcColorSrc)) {
					// 非透明度0%以外ならば未処理で次のピクセルへ
					if((ucSrcAlpha = (*pucSrcAlphaFB&0x7F)) != ALPHA_RANGE_LOW) {
						// ピクセル描画
						GET_FB_TO_COLOR( pucDstFB, nBitsPerPixel, gcColorDst );
						gcColorDst = (GColor)ColorBlend(gcColorDst, gcColorSrc, ucSrcAlpha);
						SET_COLOR_TO_FB(pucDstFB, nBitsPerPixel, gcColorDst );
					}
				}
				// 次のピクセルへポインタを移動
				pucSrcAlphaFB ++;
				pucSrcFB += nBytesPerPixel;
				pucDstFB += nBytesPerPixel;
			}
			// 次のラスタへポインタを移動
			pucSrcAlphaFB += (pSrcVram->nWidth-nWidth);
			pucSrcFB      += (pSrcVram->nWidth-nWidth) * nBytesPerPixel;
			pucDstFB      += (pDstVram->nWidth-nWidth) * nBytesPerPixel;
		}
	}
	// 描画モードがリプレス以外ならば描画モードを優先
	else {
		for(y = 0; y < nHeight; y++) {
			for(x = 0; x < nWidth; x++) {
				// 透明色ならば未処理で次のピクセルへ移動
				GET_FB_TO_COLOR( pucSrcFB, nBitsPerPixel, gcColorSrc );
				if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)gcColorSrc)) {
					// 非透明度0%以外ならば未処理で次のピクセルへ
					if((*pucSrcAlphaFB&0x7F) != ALPHA_RANGE_LOW) {
						// ピクセル描画(&ポインタ移動)
						GET_FB_TO_COLOR( pucDstFB, nBitsPerPixel, gcColorDst );
						gcColorDst = (GColor)ColorDrawingMode(gcColorDst, gcColorSrc, tDstParam.geDrawMode.ucDrawingMode);
						SET_COLOR_TO_FB(pucDstFB, nBitsPerPixel, gcColorDst );
					}
				}
				// 次のピクセルへポインタを移動
				pucSrcAlphaFB++;
				pucSrcFB += nBytesPerPixel;
				pucDstFB += nBytesPerPixel;
			}
			// 次のラスタへポインタを移動
			pucSrcAlphaFB += (pSrcVram->nWidth-nWidth);
			pucSrcFB      += (pSrcVram->nWidth-nWidth) * nBytesPerPixel;
			pucDstFB      += (pDstVram->nWidth-nWidth) * nBytesPerPixel;
		}
	}

	return;
}

/*---------------------------------------------------------------------------
    BitBltSoftAlpha	- 独自アルゴリズムを使用した矩形の傾斜・回転・拡大縮小
---------------------------------------------------------------------------*/
static void	BitBltSoftAlpha_8Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect)
{
	register int	x, y;			//
	unsigned char  *pucSrcAlphaFB;	//
	unsigned char *pucSrcFB;		//
	unsigned char *pucDstFB;		//
	unsigned char	ucSrcAlpha;		//
	unsigned char	ucSrcColor;		//
	int				nPX, nPY;		//
	int				nWidth;			//

	// 8BPPでは描画モードおよび0%以外の未透明度は未対応!!

	// 転送元フレームバッファ先頭アドレス
	pucSrcAlphaFB = (unsigned char  *)pSrcVram->pcAlphaFrameBuffer;	// 
	pucSrcFB      = (unsigned char *)pSrcVram->pcFrameBuffer;		// 
	pucDstFB      = ((unsigned char *)pDstVram->pcFrameBuffer)+(tBoundRect.nYmin*pDstVram->nWidth+tBoundRect.nXmin);

	//
	nWidth = tBoundRect.nXmax-tBoundRect.nXmin+1;

	for(y = tBoundRect.nYmin; y <= tBoundRect.nYmax; y++) {
		for(x = tBoundRect.nXmin; x <= tBoundRect.nXmax; x++) {
			// 転送元座標を再計算
			nPX = x;
			nPY = y;
			if(GetReverseVertex(&tSrcParam, &tDstParam, &nPX, &nPY)) {
				// 透明色ならば描画せず次のピクセルへ移動
				ucSrcColor = *(pucSrcFB+(nPY*pSrcVram->nWidth+nPX));	// 転送元のカラー値を取得
				if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)ucSrcColor)) {
					// 非透明度0%以外ならば未処理で次のピクセルへ
					if((ucSrcAlpha = *(pucSrcAlphaFB+(nPY*pSrcVram->nWidth+nPX))) != ALPHA_RANGE_LOW) {
						*pucDstFB = (unsigned char)ColorBlend(*pucDstFB, ucSrcColor, ucSrcAlpha);
					}
				}
			}
			// 次のピクセルにポインタを移動
			pucDstFB++;
		}
		// 次のラスタにポインタを移動
		pucDstFB += (pDstVram->nWidth-nWidth);
	}

	return;
}

/*---------------------------------------------------------------------------
    BitBltSoftAlpha	- 独自アルゴリズムを使用した矩形の傾斜・回転・拡大縮小
---------------------------------------------------------------------------*/
static void	BitBltSoftAlpha_16Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect)
{
	register int	x, y;			//
	unsigned char  *pucSrcAlphaFB;	//
	unsigned short *pusSrcFB;		//
	unsigned short *pusDstFB;		//
	unsigned char	ucSrcAlpha;		//
	unsigned short	usSrcColor;		//
	int				nPX, nPY;		//
	int				nWidth;			//

	// 転送元フレームバッファ先頭アドレス
	pucSrcAlphaFB = (unsigned char  *)pSrcVram->pcAlphaFrameBuffer;	// 
	pusSrcFB      = (unsigned short *)pSrcVram->pcFrameBuffer;		// 
	pusDstFB      = ((unsigned short *)pDstVram->pcFrameBuffer)+(tBoundRect.nYmin*pDstVram->nWidth+tBoundRect.nXmin);

	//
	nWidth = tBoundRect.nXmax-tBoundRect.nXmin+1;

	// 描画モードがリプレス(GRASTER_OPERATION_COPY)ならばαブレンディングを優先
	if(tDstParam.geDrawMode.ucDrawingMode == GRASTER_OPERATION_COPY) {
		for(y = tBoundRect.nYmin; y <= tBoundRect.nYmax; y++) {
			for(x = tBoundRect.nXmin; x <= tBoundRect.nXmax; x++) {
				// 転送元座標を再計算
				nPX = x;
				nPY = y;
				if(GetReverseVertex(&tSrcParam, &tDstParam, &nPX, &nPY)) {
					// 透明色ならば描画せず次のピクセルへ移動
					usSrcColor = *(pusSrcFB+(nPY*pSrcVram->nWidth+nPX));	// 転送元のカラー値を取得
					if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)usSrcColor)) {
						// 非透明度0%以外ならば未処理で次のピクセルへ
						if((ucSrcAlpha = *(pucSrcAlphaFB+(nPY*pSrcVram->nWidth+nPX))) != ALPHA_RANGE_LOW) {
							*pusDstFB = (unsigned short)ColorBlend(*pusDstFB, usSrcColor, ucSrcAlpha);
						}
					}
				}
				// 次のピクセルにポインタを移動
				pusDstFB++;
			}
			// 次のラスタにポインタを移動
			pusDstFB += (pDstVram->nWidth-nWidth);
		}
	}
	// 描画モードがリプレス以外ならば描画モードを優先
	else {
		for(y = tBoundRect.nYmin; y <= tBoundRect.nYmax; y++) {
			for(x = tBoundRect.nXmin; x <= tBoundRect.nXmax; x++) {
				// 転送元座標を再計算
				nPX = x;
				nPY = y;
				if(GetReverseVertex(&tSrcParam, &tDstParam, &nPX, &nPY)) {
					// 透明色ならば描画せず次のピクセルへ移動
					usSrcColor = *(pusSrcFB+(nPY*pSrcVram->nWidth+nPX));	// 転送元のカラー値を取得
					if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)usSrcColor)) {
						// α値が"完全透明"ならばピクセル描画をパスする
						if((*(pucSrcAlphaFB+(nPY*pSrcVram->nWidth+nPX))) != ALPHA_RANGE_LOW) {
							// 描画
							*pusDstFB = (unsigned short)ColorDrawingMode(*pusDstFB, usSrcColor, tDstParam.geDrawMode.ucDrawingMode);
						}
					}
				}
				// 次のピクセルにポインタを移動
				pusDstFB++;
			}
			// 次のラスタにポインタを移動
			pusDstFB += (pDstVram->nWidth-nWidth);
		}
	}

	return;
}

/*---------------------------------------------------------------------------
    BitBltSoftAlpha	- 独自アルゴリズムを使用した矩形の傾斜・回転・拡大縮小
---------------------------------------------------------------------------*/
static void	BitBltSoftAlpha_24Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect)
{
	register int	x, y;			//
	unsigned char  *pucSrcAlphaFB;	//
	unsigned char *	pucSrcFB;		//
	unsigned char *	pucDstFB;		//
	unsigned char	ucSrcAlpha;		//
	int				nPX, nPY;		//
	int				nWidth;			//
	int		nBytesPerPixel;			//
	int		nBitsPerPixel;			//
	GColor	gcColorSrc;				//
	GColor	gcColorDst;				//

	nBitsPerPixel = pSrcVram->nBitsPerPixel;
	nBytesPerPixel = ( pSrcVram->nBitsPerPixel + 7 ) / 8;

	// 転送元フレームバッファ先頭アドレス
	pucSrcAlphaFB =  (unsigned char *)pSrcVram->pcAlphaFrameBuffer;	// 
	pucSrcFB      =  (unsigned char *)pSrcVram->pcFrameBuffer;		// 
	pucDstFB      = ((unsigned char *)pDstVram->pcFrameBuffer)+(tBoundRect.nYmin*pDstVram->nWidth+tBoundRect.nXmin)*nBytesPerPixel;

	//
	nWidth = tBoundRect.nXmax-tBoundRect.nXmin+1;

	// 描画モードがリプレス(GRASTER_OPERATION_COPY)ならばαブレンディングを優先
	if(tDstParam.geDrawMode.ucDrawingMode == GRASTER_OPERATION_COPY) {
		for(y = tBoundRect.nYmin; y <= tBoundRect.nYmax; y++) {
			for(x = tBoundRect.nXmin; x <= tBoundRect.nXmax; x++) {
				// 転送元座標を再計算
				nPX = x;
				nPY = y;
				if(GetReverseVertex(&tSrcParam, &tDstParam, &nPX, &nPY)) {
					// 透明色ならば描画せず次のピクセルへ移動
					GET_FB_TO_COLOR( pucSrcFB+(nPY*pSrcVram->nWidth+nPX)*nBytesPerPixel, nBitsPerPixel, gcColorSrc );
					if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)gcColorSrc)) {
						// 非透明度0%以外ならば未処理で次のピクセルへ
						if((ucSrcAlpha = *(pucSrcAlphaFB+(nPY*pSrcVram->nWidth+nPX))) != ALPHA_RANGE_LOW) {
							GET_FB_TO_COLOR( pucDstFB, nBitsPerPixel, gcColorDst );
							gcColorDst = (GColor)ColorBlend(gcColorDst, gcColorSrc, ucSrcAlpha);
							SET_COLOR_TO_FB(pucDstFB, nBitsPerPixel, gcColorDst );
						}
					}
				}
				// 次のピクセルにポインタを移動
				pucDstFB += nBytesPerPixel;
			}
			// 次のラスタにポインタを移動
			pucDstFB += (pDstVram->nWidth-nWidth) * nBytesPerPixel;
		}
	}
	// 描画モードがリプレス以外ならば描画モードを優先
	else {
		for(y = tBoundRect.nYmin; y <= tBoundRect.nYmax; y++) {
			for(x = tBoundRect.nXmin; x <= tBoundRect.nXmax; x++) {
				// 転送元座標を再計算
				nPX = x;
				nPY = y;
				if(GetReverseVertex(&tSrcParam, &tDstParam, &nPX, &nPY)) {
					// 透明色ならば描画せず次のピクセルへ移動
					GET_FB_TO_COLOR( pucSrcFB+(nPY*pSrcVram->nWidth+nPX)*nBytesPerPixel, nBitsPerPixel, gcColorSrc );
					if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)gcColorSrc)) {
						// α値が"完全透明"ならばピクセル描画をパスする
						if((*(pucSrcAlphaFB+(nPY*pSrcVram->nWidth+nPX))) != ALPHA_RANGE_LOW) {
							GET_FB_TO_COLOR( pucDstFB, nBitsPerPixel, gcColorDst );
							gcColorDst = (GColor)ColorDrawingMode(gcColorDst, gcColorSrc, tDstParam.geDrawMode.ucDrawingMode);
							SET_COLOR_TO_FB(pucDstFB, nBitsPerPixel, gcColorDst );
						}
					}
				}
				// 次のピクセルにポインタを移動
				pucDstFB += nBytesPerPixel;
			}
			// 次のラスタにポインタを移動
			pucDstFB += (pDstVram->nWidth-nWidth) * nBytesPerPixel;
		}
	}

	return;
}

/*---------------------------------------------------------------------------
	BitBltSoftAlphaStretchOnly - Bresenham法を使用した矩形の拡大縮小
---------------------------------------------------------------------------*/
/*
 * <history>	:	2005.03.22	K. Hara
 *					- ソース側描画開始位置が必ず(0,0)を原点にするようになって
 *					  いた不具合を対策
 *					- ソースデータを範囲外
 *
 */
static void	BitBltSoftAlphaStretchOnly_8Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect)
{
	int		x, y;					//
	int		nDX1, nDY1;				// 転送元(拡大縮小前)の矩形サイズ
	int		nDX2, nDY2;				// 転送先(拡大縮小後)の矩形サイズ
	int		nError;					// 誤差項
	int		nClipX;					// １ラスタ分の増分値
	int		nAddX[MAX_RES_WIDTH+1];	// 各ピクセルのX成分の増分値
	int		nWidth, nHeight;		//
	int		nOffsetX;				// 
	int		nOffsetY;				// 
	unsigned char *	pucSrcAlphaFB;	//
	unsigned char *	pucSrcFB;		//
	unsigned char *	pucDstFB;		//
	unsigned char	ucSrcAlpha;		//
	int		nOrgXmin;				//
	int		nOrgYmin;				//
	int		nLeft, nRight;			//
	int		nTop, nBottom;			//
	int		nLeftMod;				//
	int		nTopMod;				//
	int		nPX;					//
	int		nPY;					//

	// 転送元フレームバッファ先頭アドレス
	pucSrcAlphaFB  = ((unsigned char *)pSrcVram->pcAlphaFrameBuffer)
			+ ((tSrcParam.nY * pSrcVram->nWidth) + tSrcParam.nX);
	pucSrcFB       = ((unsigned char *)pSrcVram->pcFrameBuffer)
			+ ((tSrcParam.nY * pSrcVram->nWidth) + tSrcParam.nX);

	// 縮尺率を求める
	nDX1 = tSrcParam.nWidth;		// (nDX1, nDX2)	転送元サイズ
	nDY1 = tSrcParam.nHeight;		//
	nDX2 = tDstParam.nWidth;		// (nDX2, nDY2)	転送先サイズ
	nDY2 = tDstParam.nHeight;		//
	// 縮尺率0の場合は未処理で返る
	if(nDX1 == 0 || nDY1 == 0 ||
	   nDX2 == 0 || nDY2 == 0) {
		return;
	}

	// 外周線の幅を抽出
	nLeft   = tSrcParam.nOriginX-tSrcParam.nX;				//
	nRight  = (tSrcParam.nDrawWidth -tSrcParam.nWidth)-nLeft;	//
	nTop    = tSrcParam.nOriginY-tSrcParam.nY;				//
	nBottom = (tSrcParam.nDrawHeight-tSrcParam.nHeight)-nTop;	//
	// 外周線の幅に縮尺率を反映
	nLeftMod = (nLeft  * nDX2) % nDX1;		// 左辺の桁落ち分を事前に算出しておく
	nTopMod  = (nTop   * nDY2) % nDY1;		// 上辺の桁落ち分を事前に算出しておく
	nLeft    = (nLeft  * nDX2) / nDX1;		//
	nRight   = (nRight * nDX2) / nDX1;		//
	nTop     = (nTop   * nDY2) / nDY1;		//
	nBottom  = (nBottom* nDY2) / nDY1;		//
	// 描画範囲矩形を外周線の幅分広げる
	tBoundRect.nXmin -= nLeft;				//
	tBoundRect.nXmax += nRight;				//
	tBoundRect.nYmin -= nTop;				//
	tBoundRect.nYmax += nBottom;			//

	// クリッピング前の描画範囲矩形左上座標を保持
	nOrgXmin = tBoundRect.nXmin;
	nOrgYmin = tBoundRect.nYmin;

	// クリッピング処理
	// クリッピングを描画範囲矩形に反映
	if(tBoundRect.nYmin < tClipRect.nYmin) {
		// クリッピング後のオフセット値を算出
		//	(nTop算出時の桁落ち分(nTopMod)を反映)
		nOffsetY = ((tClipRect.nYmin - tBoundRect.nYmin) * nDY1 + nTopMod) / nDY2;
		pucSrcAlphaFB += (nOffsetY * pSrcVram->nWidth);
		pucSrcFB      += (nOffsetY * pSrcVram->nWidth);
		tBoundRect.nYmin = tClipRect.nYmin;
	} else {
		nOffsetY = 0;
	}
	if(tBoundRect.nXmin < tClipRect.nXmin) {
		// クリッピング後のオフセット値を算出
		//	(nLeft算出時の桁落ち分(nLeftMod)を反映)
		nOffsetX = ((tClipRect.nXmin - tBoundRect.nXmin) * nDX1 + nLeftMod) / nDX2;
		pucSrcAlphaFB += nOffsetX;
		pucSrcFB      += nOffsetX;
		tBoundRect.nXmin = tClipRect.nXmin;
	} else {
		nOffsetX = 0;
	}
	if(tBoundRect.nXmax > tClipRect.nXmax)	tBoundRect.nXmax = tClipRect.nXmax;
	if(tBoundRect.nYmax > tClipRect.nYmax)	tBoundRect.nYmax = tClipRect.nYmax;

	// ループ回数算出
	nWidth  = tBoundRect.nXmax-tBoundRect.nXmin+1;
	nHeight = tBoundRect.nYmax-tBoundRect.nYmin+1;

	// 先にX方向のループで増加分を計算
	nClipX = 0;
	nError = -(2*nDX2);
	for(x = nOrgXmin; x < tBoundRect.nXmin; x++) {	// クリッピング分移動
		nError += (2*nDX1);
		while(nError >= 0) {
			nError -= (2*nDX2);
		}
	}
	for(x = 0; x < nWidth; x++) {
		nError += (2*nDX1);
		nAddX[x] = 0;
		while(nError >= 0) {
			nAddX[x]++;
			nClipX++;
			nError -= (2*nDX2);
		}
	}

	// 描画処理
	pucDstFB = ((unsigned char *)pDstVram->pcFrameBuffer)
		+ ((tBoundRect.nYmin * pDstVram->nWidth) + tBoundRect.nXmin);
	nError = -(2*nDY2);
	for(y = nOrgYmin; y < tBoundRect.nYmin; y++) {	// クリッピング分移動
		nError += (2*nDY1);
		while(nError >= 0) {
			nError -= (2*nDY2);
		}
	}

	nPY = nOffsetY;
	for(y = 0; y < nHeight; y++) {
		nPX = nOffsetX;
		for(x = 0; x < nWidth; x++) {
			// 透明色ならば未処理で次のピクセルへ
			if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)*pucSrcFB)) {
				// 非透明度0%以外ならば未処理で次のピクセルへ
				if((ucSrcAlpha = (*pucSrcAlphaFB&0x7F)) != ALPHA_RANGE_LOW) {
					// ピクセル描画
					*pucDstFB = *pucSrcFB;
				}
			}
			// 次のピクセルへポインタを移動
			nPX           += nAddX[x];
			pucSrcAlphaFB += nAddX[x];
			pucSrcFB	  += nAddX[x];
			pucDstFB++;
		}

		// 移動分を一旦元に戻す
		pucSrcAlphaFB -= nClipX;
		pucSrcFB      -= nClipX;
		// 次のラスタへポインタを移動
		nError += (2*nDY1);
		while(nError >= 0) {
			nPY           += 1;
			pucSrcAlphaFB += (pSrcVram->nWidth);
			pucSrcFB      += (pSrcVram->nWidth);
			nError -= (2*nDY2);
		}
		pucDstFB += (pDstVram->nWidth-nWidth);

		// ソースデータ外ならば処理終了
		if(nPY > (tSrcParam.nDrawHeight - 1)) {
			break;
		}
	}
}

/*---------------------------------------------------------------------------
	BitBltSoftAlphaStretchOnly - Bresenham法を使用した矩形の拡大縮小
---------------------------------------------------------------------------*/
/*
 * <history>	:	2005.03.22	K. Hara
 *					- ソース側描画開始位置が必ず(0,0)を原点にするようになって
 *					  いた不具合を対策
 *					- ソースデータを範囲外
 *
 */
static void	BitBltSoftAlphaStretchOnly_16Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect)
{
	int		x, y;					//
	int		nDX1, nDY1;				// 転送元(拡大縮小前)の矩形サイズ
	int		nDX2, nDY2;				// 転送先(拡大縮小後)の矩形サイズ
	int		nError;					// 誤差項
	int		nClipX;					// １ラスタ分の増分値
	static int		nAddX[MAX_RES_WIDTH+1];	// 各ピクセルのX成分の増分値
	int		nWidth, nHeight;		//
	int		nOffsetX;				// 
	int		nOffsetY;				// 
	unsigned char  *pucSrcAlphaFB;	//
	unsigned short *pusSrcFB;		//
	unsigned short *pusDstFB;		//
	unsigned char	ucSrcAlpha;		//
	int		nOrgXmin;				//
	int		nOrgYmin;				//
	int		nLeft, nRight;			//
	int		nTop, nBottom;			//
	int		nLeftMod;				//
	int		nTopMod;				//
	int		nPX;					//
	int		nPY;					//

	// 転送元フレームバッファ先頭アドレス
	pucSrcAlphaFB  = ((unsigned char  *)pSrcVram->pcAlphaFrameBuffer)
			+ ((tSrcParam.nY * pSrcVram->nWidth) + tSrcParam.nX);
	pusSrcFB       = ((unsigned short *)pSrcVram->pcFrameBuffer)
			+ ((tSrcParam.nY * pSrcVram->nWidth) + tSrcParam.nX);

	// 縮尺率を求める
	nDX1 = tSrcParam.nWidth;		// (nDX1, nDX2)	転送元サイズ
	nDY1 = tSrcParam.nHeight;		//
	nDX2 = tDstParam.nWidth;		// (nDX2, nDY2)	転送先サイズ
	nDY2 = tDstParam.nHeight;		//
	// 縮尺率0の場合は未処理で返る
	if(nDX1 == 0 || nDY1 == 0 ||
	   nDX2 == 0 || nDY2 == 0) {
		return;
	}

	// 外周線の幅を抽出
	nLeft   = tSrcParam.nOriginX-tSrcParam.nX;				//
	nRight  = (tSrcParam.nDrawWidth -tSrcParam.nWidth)-nLeft;	//
	nTop    = tSrcParam.nOriginY-tSrcParam.nY;				//
	nBottom = (tSrcParam.nDrawHeight-tSrcParam.nHeight)-nTop;	//
	// 外周線の幅に縮尺率を反映
	nLeftMod = (nLeft  * nDX2) % nDX1;		// 左辺の桁落ち分を事前に算出しておく
	nTopMod  = (nTop   * nDY2) % nDY1;		// 上辺の桁落ち分を事前に算出しておく
	nLeft    = (nLeft  * nDX2) / nDX1;		//
	nRight   = (nRight * nDX2) / nDX1;		//
	nTop     = (nTop   * nDY2) / nDY1;		//
	nBottom  = (nBottom* nDY2) / nDY1;		//
	// 描画範囲矩形を外周線の幅分広げる
	tBoundRect.nXmin -= nLeft;				//
	tBoundRect.nXmax += nRight;				//
	tBoundRect.nYmin -= nTop;				//
	tBoundRect.nYmax += nBottom;			//

	// クリッピング前の描画範囲矩形左上座標を保持
	nOrgXmin = tBoundRect.nXmin;
	nOrgYmin = tBoundRect.nYmin;

	// クリッピング処理
	// クリッピングを描画範囲矩形に反映
	if(tBoundRect.nYmin < tClipRect.nYmin) {
		// クリッピング後のオフセット値を算出
		//	(nTop算出時の桁落ち分(nTopMod)を反映)
		nOffsetY = ((tClipRect.nYmin - tBoundRect.nYmin) * nDY1 + nTopMod) / nDY2;
		pucSrcAlphaFB += (nOffsetY * pSrcVram->nWidth);
		pusSrcFB      += (nOffsetY * pSrcVram->nWidth);
		tBoundRect.nYmin = tClipRect.nYmin;
	} else {
		nOffsetY = 0;
	}
	if(tBoundRect.nXmin < tClipRect.nXmin) {
		// クリッピング後のオフセット値を算出
		//	(nLeft算出時の桁落ち分(nLeftMod)を反映)
		nOffsetX = ((tClipRect.nXmin - tBoundRect.nXmin) * nDX1 + nLeftMod) / nDX2;
		pucSrcAlphaFB += nOffsetX;
		pusSrcFB      += nOffsetX;
		tBoundRect.nXmin = tClipRect.nXmin;
	} else {
		nOffsetX = 0;
	}
	if(tBoundRect.nXmax > tClipRect.nXmax)	tBoundRect.nXmax = tClipRect.nXmax;
	if(tBoundRect.nYmax > tClipRect.nYmax)	tBoundRect.nYmax = tClipRect.nYmax;

	// ループ回数算出
	nWidth  = tBoundRect.nXmax-tBoundRect.nXmin+1;
	nHeight = tBoundRect.nYmax-tBoundRect.nYmin+1;

	// 先にX方向のループで増加分を計算
	nClipX = 0;
	nError = -(2*nDX2);
	for(x = nOrgXmin; x < tBoundRect.nXmin; x++) {	// クリッピング分移動
		nError += (2*nDX1);
		while(nError >= 0) {
			nError -= (2*nDX2);
		}
	}
	for(x = 0; x < nWidth; x++) {
		nError += (2*nDX1);
		nAddX[x] = 0;
		while(nError >= 0) {
			nAddX[x]++;
			nClipX++;
			nError -= (2*nDX2);
		}
	}

	// 描画処理
	pusDstFB = ((unsigned short *)pDstVram->pcFrameBuffer)
		+ ((tBoundRect.nYmin * pDstVram->nWidth) + tBoundRect.nXmin);
	nError = -(2*nDY2);
	for(y = nOrgYmin; y < tBoundRect.nYmin; y++) {	// クリッピング分移動
		nError += (2*nDY1);
		while(nError >= 0) {
			nError -= (2*nDY2);
		}
	}

	// 描画モードがリプレス(GRASTER_OPERATION_COPY)ならばαブレンディングを優先
	if(tDstParam.geDrawMode.ucDrawingMode == GRASTER_OPERATION_COPY) {

		nPY = nOffsetY;
		for(y = 0; y < nHeight; y++) {
			nPX = nOffsetX;
			for(x = 0; x < nWidth; x++) {
				// 透明色ならば未処理で次のピクセルへ
				if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)*pusSrcFB)) {
					// 非透明度0%以外ならば未処理で次のピクセルへ
					if((ucSrcAlpha = (*pucSrcAlphaFB&0x7F)) != ALPHA_RANGE_LOW) {
						// ピクセル描画
						*pusDstFB = (unsigned short)ColorBlend(*pusDstFB, *pusSrcFB, ucSrcAlpha);
					}
				}
				// 次のピクセルへポインタを移動
				nPX           += nAddX[x];
				pucSrcAlphaFB += nAddX[x];
				pusSrcFB	  += nAddX[x];
				pusDstFB++;
			}

			// 移動分を一旦元に戻す
			pucSrcAlphaFB -= nClipX;
			pusSrcFB      -= nClipX;
			// 次のラスタへポインタを移動
			nError += (2*nDY1);
			while(nError >= 0) {
				nPY           += 1;
				pucSrcAlphaFB += (pSrcVram->nWidth);
				pusSrcFB      += (pSrcVram->nWidth);
				nError -= (2*nDY2);
			}
			pusDstFB += (pDstVram->nWidth-nWidth);

			// ソースデータ外ならば処理終了
			if(nPY > (tSrcParam.nDrawHeight - 1)) {
				break;
			}
		}
	} else {
		nPY = nOffsetY;
		for(y = 0; y < nHeight; y++) {
			nPX = nOffsetX;
			for(x = 0; x < nWidth; x++) {
				// ソースデータ内ならば描画
				if(nPX <= (tSrcParam.nDrawWidth - 1)) {	// 計算誤差で範囲外になってしまう場合があるので...
					// 透明色ならば未処理で次のピクセルへ
					if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)*pusSrcFB)) {
						// α値が"完全透明"ならばピクセル描画をパスする
						if(((*pucSrcAlphaFB&0x7F)) != ALPHA_RANGE_LOW) {
							// ピクセル描画
							*pusDstFB = (unsigned short)ColorDrawingMode(*pusDstFB, *pusSrcFB, tDstParam.geDrawMode.ucDrawingMode);
						}
					}
				}
				// 次のピクセルへポインタを移動
				nPX           += nAddX[x];
				pucSrcAlphaFB += nAddX[x];
				pusSrcFB      += nAddX[x];
				pusDstFB++;
			}

			// 移動分を一旦元に戻す
			pucSrcAlphaFB -= nClipX;
			pusSrcFB      -= nClipX;
			// 次のラスタへポインタを移動
			nError += (2*nDY1);
			while(nError >= 0) {
				nPY           += 1;
				pucSrcAlphaFB += (pSrcVram->nWidth);
				pusSrcFB      += (pSrcVram->nWidth);
				nError -= (2*nDY2);
			}
			pusDstFB += (pDstVram->nWidth-nWidth);

			// ソースデータ外ならば処理終了
			if(nPY > (tSrcParam.nDrawHeight - 1)) {
				break;
			}
		}
	}
}

/*---------------------------------------------------------------------------
	BitBltSoftAlphaStretchOnly - Bresenham法を使用した矩形の拡大縮小
---------------------------------------------------------------------------*/
/*
 * <history>	:	2005.03.22	K. Hara
 *					- ソース側描画開始位置が必ず(0,0)を原点にするようになって
 *					  いた不具合を対策
 *					- ソースデータを範囲外
 *
 */
static void	BitBltSoftAlphaStretchOnly_24Bit(
							GVram *pSrcVram, GBitBltSrc  tSrcParam,
							GVram *pDstVram, GBitBltDest tDstParam,
							GRect tBoundRect, GRect tClipRect)
{
	int		x, y;					//
	int		nDX1, nDY1;				// 転送元(拡大縮小前)の矩形サイズ
	int		nDX2, nDY2;				// 転送先(拡大縮小後)の矩形サイズ
	int		nError;					// 誤差項
	int		nClipX;					// １ラスタ分の増分値
	static int		nAddX[MAX_RES_WIDTH+1];	// 各ピクセルのX成分の増分値
	int		nWidth, nHeight;		//
	int		nOffsetX;				// 
	int		nOffsetY;				// 
	unsigned char *	pucSrcAlphaFB;	//
	unsigned char *	pucSrcFB;		//
	unsigned char *	pucDstFB;		//
	unsigned char	ucSrcAlpha;		//
	int		nOrgXmin;				//
	int		nOrgYmin;				//
	int		nLeft, nRight;			//
	int		nTop, nBottom;			//
	int		nLeftMod;				//
	int		nTopMod;				//
	int		nPX;					//
	int		nPY;					//
	int		nBytesPerPixel;			//
	int		nBitsPerPixel;			//
	GColor	gcColorSrc;				//
	GColor	gcColorDst;				//

	nBitsPerPixel = pSrcVram->nBitsPerPixel;
	nBytesPerPixel = ( pSrcVram->nBitsPerPixel + 7 ) / 8;

	// 転送元フレームバッファ先頭アドレス
	pucSrcAlphaFB  = ((unsigned char *)pSrcVram->pcAlphaFrameBuffer)
			+ ((tSrcParam.nY * pSrcVram->nWidth) + tSrcParam.nX);
	pucSrcFB       = ((unsigned char *)pSrcVram->pcFrameBuffer)
			+ ((tSrcParam.nY * pSrcVram->nWidth) + tSrcParam.nX) * nBytesPerPixel;

	// 縮尺率を求める
	nDX1 = tSrcParam.nWidth;		// (nDX1, nDX2)	転送元サイズ
	nDY1 = tSrcParam.nHeight;		//
	nDX2 = tDstParam.nWidth;		// (nDX2, nDY2)	転送先サイズ
	nDY2 = tDstParam.nHeight;		//
	// 縮尺率0の場合は未処理で返る
	if(nDX1 == 0 || nDY1 == 0 ||
	   nDX2 == 0 || nDY2 == 0) {
		return;
	}

	// 外周線の幅を抽出
	nLeft   = tSrcParam.nOriginX-tSrcParam.nX;				//
	nRight  = (tSrcParam.nDrawWidth -tSrcParam.nWidth)-nLeft;	//
	nTop    = tSrcParam.nOriginY-tSrcParam.nY;				//
	nBottom = (tSrcParam.nDrawHeight-tSrcParam.nHeight)-nTop;	//
	// 外周線の幅に縮尺率を反映
	nLeftMod = (nLeft  * nDX2) % nDX1;		// 左辺の桁落ち分を事前に算出しておく
	nTopMod  = (nTop   * nDY2) % nDY1;		// 上辺の桁落ち分を事前に算出しておく
	nLeft    = (nLeft  * nDX2) / nDX1;		//
	nRight   = (nRight * nDX2) / nDX1;		//
	nTop     = (nTop   * nDY2) / nDY1;		//
	nBottom  = (nBottom* nDY2) / nDY1;		//
	// 描画範囲矩形を外周線の幅分広げる
	tBoundRect.nXmin -= nLeft;				//
	tBoundRect.nXmax += nRight;				//
	tBoundRect.nYmin -= nTop;				//
	tBoundRect.nYmax += nBottom;			//

	// クリッピング前の描画範囲矩形左上座標を保持
	nOrgXmin = tBoundRect.nXmin;
	nOrgYmin = tBoundRect.nYmin;

	// クリッピング処理
	// クリッピングを描画範囲矩形に反映
	if(tBoundRect.nYmin < tClipRect.nYmin) {
		// クリッピング後のオフセット値を算出
		//	(nTop算出時の桁落ち分(nTopMod)を反映)
		nOffsetY = ((tClipRect.nYmin - tBoundRect.nYmin) * nDY1 + nTopMod) / nDY2;
		pucSrcAlphaFB += (nOffsetY * pSrcVram->nWidth);
		pucSrcFB      += (nOffsetY * pSrcVram->nWidth) * nBytesPerPixel;
		tBoundRect.nYmin = tClipRect.nYmin;
	} else {
		nOffsetY = 0;
	}
	if(tBoundRect.nXmin < tClipRect.nXmin) {
		// クリッピング後のオフセット値を算出
		//	(nLeft算出時の桁落ち分(nLeftMod)を反映)
		nOffsetX = ((tClipRect.nXmin - tBoundRect.nXmin) * nDX1 + nLeftMod) / nDX2;
		pucSrcAlphaFB += nOffsetX;
		pucSrcFB      += nOffsetX * nBytesPerPixel;
		tBoundRect.nXmin = tClipRect.nXmin;
	} else {
		nOffsetX = 0;
	}
	if(tBoundRect.nXmax > tClipRect.nXmax)	tBoundRect.nXmax = tClipRect.nXmax;
	if(tBoundRect.nYmax > tClipRect.nYmax)	tBoundRect.nYmax = tClipRect.nYmax;

	// ループ回数算出
	nWidth  = tBoundRect.nXmax-tBoundRect.nXmin+1;
	nHeight = tBoundRect.nYmax-tBoundRect.nYmin+1;

	// 先にX方向のループで増加分を計算
	nClipX = 0;
	nError = -(2*nDX2);
	for(x = nOrgXmin; x < tBoundRect.nXmin; x++) {	// クリッピング分移動
		nError += (2*nDX1);
		while(nError >= 0) {
			nError -= (2*nDX2);
		}
	}
	for(x = 0; x < nWidth; x++) {
		nError += (2*nDX1);
		nAddX[x] = 0;
		while(nError >= 0) {
			nAddX[x]++;
			nClipX++;
			nError -= (2*nDX2);
		}
	}

	// 描画処理
	pucDstFB = ((unsigned char *)pDstVram->pcFrameBuffer)
		+ ((tBoundRect.nYmin * pDstVram->nWidth) + tBoundRect.nXmin) * nBytesPerPixel;
	nError = -(2*nDY2);
	for(y = nOrgYmin; y < tBoundRect.nYmin; y++) {	// クリッピング分移動
		nError += (2*nDY1);
		while(nError >= 0) {
			nError -= (2*nDY2);
		}
	}

	// 描画モードがリプレス(GRASTER_OPERATION_COPY)ならばαブレンディングを優先
	if(tDstParam.geDrawMode.ucDrawingMode == GRASTER_OPERATION_COPY) {

		nPY = nOffsetY;
		for(y = 0; y < nHeight; y++) {
			nPX = nOffsetX;
			for(x = 0; x < nWidth; x++) {
				// 透明色ならば未処理で次のピクセルへ
				GET_FB_TO_COLOR( pucSrcFB, nBitsPerPixel, gcColorSrc );
				if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)gcColorSrc)) {
					// 非透明度0%以外ならば未処理で次のピクセルへ
					if((ucSrcAlpha = (*pucSrcAlphaFB&0x7F)) != ALPHA_RANGE_LOW) {
						// ピクセル描画
						GET_FB_TO_COLOR( pucDstFB, nBitsPerPixel, gcColorDst );
						gcColorDst = (GColor)ColorBlend(gcColorDst, gcColorSrc, ucSrcAlpha);
						SET_COLOR_TO_FB(pucDstFB, nBitsPerPixel, gcColorDst );
					}
				}
				// 次のピクセルへポインタを移動
				nPX           += nAddX[x];
				pucSrcAlphaFB += nAddX[x];
				pucSrcFB	  += nAddX[x] * nBytesPerPixel;
				pucDstFB	  += nBytesPerPixel;
			}

			// 移動分を一旦元に戻す
			pucSrcAlphaFB -= nClipX;
			pucSrcFB      -= nClipX * nBytesPerPixel;
			// 次のラスタへポインタを移動
			nError += (2*nDY1);
			while(nError >= 0) {
				nPY           += 1;
				pucSrcAlphaFB += (pSrcVram->nWidth);
				pucSrcFB      += (pSrcVram->nWidth) * nBytesPerPixel;
				nError -= (2*nDY2);
			}
			pucDstFB += (pDstVram->nWidth-nWidth) * nBytesPerPixel;

			// ソースデータ外ならば処理終了
			if(nPY > (tSrcParam.nDrawHeight - 1)) {
				break;
			}
		}
	} else {
		nPY = nOffsetY;
		for(y = 0; y < nHeight; y++) {
			nPX = nOffsetX;
			for(x = 0; x < nWidth; x++) {
				// ソースデータ内ならば描画
				if(nPX <= (tSrcParam.nDrawWidth - 1)) {	// 計算誤差で範囲外になってしまう場合があるので...
					// 透明色ならば未処理で次のピクセルへ
					GET_FB_TO_COLOR( pucSrcFB, nBitsPerPixel, gcColorSrc );
					if(!tSrcParam.geTrnsColor.ucEnable || (tSrcParam.geTrnsColor.gcColor != (GColor)gcColorSrc)) {
						// α値が"完全透明"ならばピクセル描画をパスする
						if(((*pucSrcAlphaFB&0x7F)) != ALPHA_RANGE_LOW) {
							// ピクセル描画
							GET_FB_TO_COLOR( pucDstFB, nBitsPerPixel, gcColorDst );
							gcColorDst = (GColor)ColorDrawingMode(gcColorDst, gcColorSrc, tDstParam.geDrawMode.ucDrawingMode);
							SET_COLOR_TO_FB(pucDstFB, nBitsPerPixel, gcColorDst );
						}
					}
				}
				// 次のピクセルへポインタを移動
				nPX           += nAddX[x];
				pucSrcAlphaFB += nAddX[x];
				pucSrcFB	  += nAddX[x] * nBytesPerPixel;
				pucDstFB	  += nBytesPerPixel;
			}

			// 移動分を一旦元に戻す
			pucSrcAlphaFB -= nClipX;
			pucSrcFB      -= nClipX * nBytesPerPixel;
			// 次のラスタへポインタを移動
			nError += (2*nDY1);
			while(nError >= 0) {
				nPY           += 1;
				pucSrcAlphaFB += (pSrcVram->nWidth);
				pucSrcFB      += (pSrcVram->nWidth) * nBytesPerPixel;
				nError -= (2*nDY2);
			}
			pucDstFB += (pDstVram->nWidth-nWidth) * nBytesPerPixel;

			// ソースデータ外ならば処理終了
			if(nPY > (tSrcParam.nDrawHeight - 1)) {
				break;
			}
		}
	}
}
#ifdef	__cplusplus
};
#endif//__cplusplus
