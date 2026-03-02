// ============================================================================
// @(h) Hw_Check.cpp 		ver 01.10 ( 2001.03.09 清水　剛 )
// @(h) Hw_Check.cpp 		ver 01.01 ( 2000.09.04 清水　剛 )
// @(h) Hw_Check.cpp 		ver 01.00 ( 1999.11.17 上原　智良 )

// @(s)
// ハードウェアチェック画面用関数群
// 本ファイルはハードウェアチェック画面用の
// ラン用関数を集めたものである。
//
// ============================================================================

// 2000.09.04	ブザー、ＬＥＤ、バックライトの各チェック処理は削除
// 2000.11.15	タッチチェックの開始位置４ﾄﾞｯﾄのずれを補正
// 2001.03.09	小型版対応
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include <string.h>
//#include "Genifa.h"
//#include "GService.h"
//#include "Run.h"
//#include "IPSSRun.h"
#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "apthwchk.h"
#include "apt2api.h"	/* コントラスト調整用     2001.03.09 */

// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	定数宣言
// ==========================================================================
#define	SZ_VGA_X	640
#define	SZ_VGA_Y	480
#define	SZ_SVGA_X	800
#define	SZ_SVGA_Y	600
#define	SZ_XVGA_X	1024
#define	SZ_XVGA_Y	768
#define	SZ_QVGA_X	320
#define	SZ_QVGA_Y	240

// ==========================================================================
//	変数宣言
// ==========================================================================
//extern PROFILE_INF	AptCfg[];
//====================================================
// [NSV3 Porting] added for line Black line color 
//====================================================
#ifndef _LINUX
#define TSW_EDGE_COL	15				// メッシュの縁の色
#else/*_LINUX*/
#define TSW_EDGE_COL	0
#endif/*_LINUX*/
static short	mnMeshCol[2] = { 0, 0};	// メッシュ内の色（通常メッシュ）
static short	mnMeshColEnd[2] = { 14, 9 };	// メッシュ内の色（終了メッシュ）

//====================================================
// [NSV3 Porting] setting matrix size as per display resolution
//====================================================
#ifndef _LINUX
char	mcTswMesh[64][48];				// 各メッシュのステータス
#else/*_LINUX*/
char	mcTswMesh[640][480];
#endif/*_LINUX*/
long	mlXPos, mlYPos;					// クリックされたメッシュ位置
RECT	mClkRect;						// クリックされたメッシュ位置（矩形）

/* 小型版対応 2001.03.09 T.Shimizu */
static short	nScreenX;
static short	nScreenY;
static short	nMeshX;
static short	nMeshY;
static short	nMeshOffsetX;
static short	nMeshOffsetY;
//====================================================
// [NSV3 Porting] added for checking first buttonpress check and
// getting storing the previous mouse points coordinates
//====================================================
#ifdef _LINUX
extern	bool    bHFirstCheck; //added for checking first buttonpress check
long 	mlXPosPrev, mlYPosPrev;//for storing the previous mouse points coordinates
#endif/*_LINUX*/
// ==========================================================================
//
// 機能		:	TSW画面初期化
//
// 返り値	:	０固定
//
// 機能説明	:	タッチスイッチチェック画面の初期化処理を行います。
//
// ==========================================================================
int		InitTSW(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	char cResolution;

	/// 各種パラメータを初期化する
	memset(mcTswMesh, 0, sizeof(mcTswMesh));
	mlXPos = -1;
	mlYPos = -1;

	// メッシュ情報を初期化する 2001.03.09
	// 解像度を取得し画面サイズを設定
	cResolution = getResolution();
	switch ( cResolution ){
		case 'V' :
			nScreenX = SZ_VGA_X;
			nScreenY = SZ_VGA_Y;
			break;
		case 'X' :
			nScreenX = SZ_XVGA_X;
			nScreenY = SZ_XVGA_Y;
			break;
		case 'Q' :
			nScreenX = SZ_QVGA_X;
			nScreenY = SZ_QVGA_Y;
			break;
		default :
			nScreenX = SZ_SVGA_X;
			nScreenY = SZ_SVGA_Y;
			break;
	}
	// メッシュ情報を取得
//	nMeshX		 = (short)getTouchPanelSizeX();
//	nMeshY		 = (short)getTouchPanelSizeY();
//	nMeshOffsetX = (short)getTouchPanelOfsX();
//	nMeshOffsetY = (short)getTouchPanelOfsY();
	nMeshX = 1;
	nMeshY = 1;
	nMeshOffsetX = 1;
	nMeshOffsetY = 1;

	return (0);
}

// ==========================================================================
//
// 機能		:	TSW画面クリック処理
//
// 返り値	:	０固定
//
// 機能説明	:	タッチスイッチチェック画面のクリック処理を行います。
//
// ==========================================================================
int		ClickTSWRect(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	RECT			MyRect;

	/// 自部品の矩形エリアを取得する
	IPSSGetMyRect((void *)pvPnlHndl, &MyRect);
//====================================================
// [NSV3 Porting] added for checking first buttonpress check 
// and storing the coordinates values
//====================================================
#ifdef _LINUX
	if(bHFirstCheck){
		mlXPos = pPnlData->getx();
		mlYPos = pPnlData->gety();
		mlXPosPrev = mlXPos;
		mlYPosPrev = mlYPos;
		bHFirstCheck = false;
	}
	else{
		mlXPosPrev = mlXPos;
		mlYPosPrev = mlYPos;
	}
#endif/*_LINUX*/

	/// クリックされたメッシュ位置を算出する
	/// 定数をversionファイルから取得した変数に変更 2001.03.09 T.Shimizu */
	mlXPos = pPnlData->getx() / nMeshX;
	mlYPos = pPnlData->gety() / nMeshY;
	mClkRect.left   = mlXPos * nMeshX;
	mClkRect.top    = mlYPos * nMeshY;
	mClkRect.left  -= nMeshOffsetX;			/* 右下算出より前に左上を確定させる 2001.05.07 T.Shimizu */
	mClkRect.top   -= nMeshOffsetY;
	mClkRect.right  = mClkRect.left + nMeshX + 1;
	mClkRect.bottom = mClkRect.top  + nMeshY + 1;

	/// メッシュステータスを変更する
	mcTswMesh[mlXPos][mlYPos] ^= 0x01;

	return (0);
}

// ==========================================================================
//
// 機能		:	TSW画面描画処理
//
// 返り値	:	０固定
//
// 機能説明	:	タッチスイッチチェック画面のメッシュを描画します。
//
// ==========================================================================
int		DrawTSW(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	AGSWINDOW_SYS	*agsGS;

	/// GENIFA 描画ハンドルを取得する
	IPSSGenifaGetAgs((void *)pvPnlHndl, &agsGS);

	/// 最初は白を前面に描画
	if ( mlXPos == -1 ){
		TRACE1(("TSW Start\n")); 
		DrawTSWRect2( pvPnlHndl, agsGS );
		return( 0 );
	}

	/// メッシュを描画する。
	if ( mlXPos >= 0 && mlYPos >= 0 )
		DrawTSWRect( pvPnlHndl, agsGS, mlXPos, mlYPos, mClkRect);

	return (0);
}

// ==========================================================================
//
// 機能		:	TSW画面指定メッシュ描画処理
//
// 返り値	:	０固定
//
// 機能説明	:	タッチスイッチチェック画面の指定されたメッシュを描画します。
//
// ==========================================================================
void	DrawTSWRect(
		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		AGSWINDOW_SYS	*agsGS,			// Genifa描画ハンドル
		long			lXCul,			// 
		long			lYCul,			// 
		RECT			DrwMesh)		// 
{
	ASSERT(pvPnlHndl != NULL);
	ASSERT(lXCul >= 0);
	ASSERT(lYCul >= 0);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	RECT			InSide;
	short			nCol;

	/// 終了ボタンかを判定する。
	/// 定数をversionファイルから取得した変数に変更 2001.03.09 T.Shimizu */
	if (lXCul >= ( nScreenX / nMeshX - 2) && lYCul <= 1 ) {
		return;
	}
	else {
#ifndef _LINUX
		nCol = mnMeshCol[mcTswMesh[lXCul][lYCul]];
#else
		nCol = mnMeshColEnd[mcTswMesh[lXCul][lYCul]];
#endif
	}
//====================================================
// [NSV3 Porting] added for drawing the line for 
// LCD Hardware check
//====================================================	
#ifdef _LINUX
	/* NSV6:OFFｽｸﾘｰﾝ対応 */
	GsLockDctx( agsGS, 1, DrwMesh.left, DrwMesh.top,
				DrwMesh.right-DrwMesh.left, DrwMesh.bottom-DrwMesh.top );

	PenColorSet(agsGS, TSW_EDGE_COL);
	pen_size(agsGS, 1, 1);
	if((mlXPos == mlXPosPrev) && (mlYPos == mlYPosPrev))
		agsGS->drwctx().FillRect(mlXPos,mlYPos,1,1);
	else
		agsGS->drwctx().DrawLine(mlXPosPrev,mlYPosPrev,mlXPos,mlYPos);

	/* NSV6:OFFｽｸﾘｰﾝ対応 */
	GsUnlockDctx( agsGS );
#else /*_LINUX*/
	/* NSV6:OFFｽｸﾘｰﾝ対応 */
	GsLockDctx( agsGS, 1, DrwMesh.left, DrwMesh.top,
				DrwMesh.right-DrwMesh.left, DrwMesh.bottom-DrwMesh.top );

	/// Boxを描画する。
	IPSSDrawBox(pvPnlHndl,			// 部品ハンドル
				pPnlData->getwnd(),		// Window handle
				agsGS,				// GENIFA 描画ハンドル
				&DrwMesh,			// 描画矩形領域
				&InSide,			// 内部矩形領域格納用
				IPSS_RECT1,			// 描画タイプ
				nCol,				// メインカラー
				nCol,				// サブカラー
				nCol,					// 枠の幅
				nCol,				// 左上描画色
				nCol,				// 右下描画色
				TSW_EDGE_COL);		// 縁描画色

	/* NSV6:OFFｽｸﾘｰﾝ対応 */
	GsUnlockDctx( agsGS );
#endif/*_LINUX*/

}

// 初期処理用としてはじめに全面を白で塗る
void	DrawTSWRect2(
		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		AGSWINDOW_SYS	*agsGS )		// Genifa描画ハンドル
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	RECT			InSide;
	RECT			MyRect;
	short			nOffscreen_temp;

	IPSSGetMyRect( pvPnlHndl, &MyRect );

	/* NSV6:ｺﾏﾝﾄﾞﾎﾞﾀﾝのOFFｽｸﾘｰﾝ対応によりﾕｰｻﾞ拡張部品にも反映 */
	nOffscreen_temp = agsGS->do_offscreen;
	agsGS->do_offscreen = 1;
	GsLockDctx( agsGS, 1, MyRect.left, MyRect.top,
				MyRect.right-MyRect.left, MyRect.bottom-MyRect.top );

	/// Boxを描画する。
	IPSSDrawBox(pvPnlHndl,			// 部品ハンドル
				pPnlData->getwnd(),		// Window handle
				agsGS,				// GENIFA 描画ハンドル
				&MyRect,			// 描画矩形領域
				&InSide,			// 内部矩形領域格納用
				IPSS_RECT1,			// 描画タイプ
				15,				// メインカラー
				15,				// サブカラー
				15,					// 枠の幅
				15,				// 左上描画色
				15,				// 右下描画色
				15);			// 縁描画色

	/* NSV6:OFFｽｸﾘｰﾝ対応 */
	GsUnlockDctx( agsGS );
	agsGS->do_offscreen = nOffscreen_temp;

}

