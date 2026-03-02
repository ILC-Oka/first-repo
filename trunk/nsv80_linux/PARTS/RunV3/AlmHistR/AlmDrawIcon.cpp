// ============================================================================
// @(h) AlmDrawIcon.cpp

//	
//	アラームサマリ履歴部品のアイコン描画関数
//	

#include "partscommoninclude.h"
#include "StructAlmHist.h"
#include "resource.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX
	#define MAKE_ICON_PATH "/fr0/run"
#endif

short IsSameLineDispNow(PPANEL_ALMHIST_RUN pMem);
short hasHScroll(PPANEL_ALMHIST_RUN pMem);

/**
 * アイコンを描画する関数です 
 * @param	void		*pHandle		I:部品ハンドル
 * @param	HWND		hWnd			I:ウインドウハンドル
 * @param	HINSTANCE	hInst			I:現在のアプリケーションのインスタンスへのハンドル
 * @param	HDC			hDC				I:デバイス コンテキストに設定されているハンドル
 * @param	AGSWINDOW_SYS *agsGS		I:Genifa描画ハンドル
 * @param	int			i				I:アイコンのIndex
 * @param	RECT		rIconBox		I:アイコンの描画領域
 * @param	UINT		nID				I:アイコンID
 * @param	short		nMainColor		I:アイコン色
 * @param	short		nULColor		I:左上色
 * @param	short		nLRColor		I:右下色
 * @param	short		nEdgeCol		I:枠の線の色
 *
 * @return なし
 *
 * @see DrawAlarmParts() \n
 * @note 2004.05.11 NSV6アイコンのユーザ編集機能を追加する。 \n
 *       
 */
static void DrawFuncIcon( void *pHandle, HWND hWnd, HINSTANCE hInst, HDC hDC, AGSWINDOW_SYS *agsGS, int i, RECT rIconBox, UINT nID, 
					  short nMainColor, short nULColor, short nLRColor, short nEdgeCol )
{
	PPANEL_ALMHIST_RUN pMem;
	RECT rUpDown, rDummy;
	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	
	rIconBox.left += 1;								/* 左端補正 2000.12.15 */
	rUpDown.left = rIconBox.left+ pMem->nIconWidth*(i - 1);
	rUpDown.right = rIconBox.left + pMem->nIconWidth*i;
	rUpDown.top = rIconBox.bottom - pMem->nIconHeight;
	rUpDown.bottom = rIconBox.bottom;

	// 2000.2.9 
	if( rUpDown.left > rIconBox.right - pMem->nLineSize - pMem->nLineOut*2 ) return;
	if( rUpDown.right > rIconBox.right - pMem->nLineSize - pMem->nLineOut*2 ) rUpDown.right = rIconBox.right - pMem->nLineSize - pMem->nLineOut*2 ;
	if( rUpDown.top < rIconBox.top + pMem->nLineSize + pMem->nLineOut*2 ) rUpDown.top = rIconBox.top + pMem->nLineSize + pMem->nLineOut*2 ;

	IPSSDrawBox( pHandle, hWnd,	agsGS, &rUpDown,
					   &rDummy, IPSS_RECT1, nMainColor,	-1,
							1, nULColor, nLRColor, nEdgeCol);

/*@ OS-9 ICON描画処理が必要 */
#ifdef _LINUX
{
	/* 2004/5/7アイコンのユーザ編集*/
	BOOL bCurProject = FALSE;
	TCHAR	szVecFName[50];
	char	cFileName[50];
	TCHAR	szIconFile[50];
	rect	r;
	RECT	gr;
	set_rect( &r, (short)rDummy.left, (short)rDummy.top, (short)rDummy.right, (short)rDummy.bottom );
	switch(nID){
	case IDI_ACAN:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_ADEL) == NULL){
			_stprintf( szIconFile, "%s/acan.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_ADEL));
			bCurProject = TRUE;
		}
		break;
	case IDI_ASEL:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_ACONF) == NULL){
			_stprintf( szIconFile, "%s/asel.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_ACONF));
			bCurProject = TRUE;
		}
		break;
	case IDI_CONF:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_CONF) == NULL){
			_stprintf( szIconFile, "%s/conf.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_CONF));
			bCurProject = TRUE;
		}
		break;
	case IDI_DEL:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_DEL) == NULL){
			_stprintf( szIconFile, "%s/del.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_DEL));
			bCurProject = TRUE;
		}
		break;
	case IDI_HIGHP:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_HIGHP) == NULL){
			_stprintf( szIconFile, "%s/highp.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_HIGHP));
			bCurProject = TRUE;
		}
		break;
	case IDI_HIGHT:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_HIGHT) == NULL){
			_stprintf( szIconFile, "%s/hight.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_HIGHT));
			bCurProject = TRUE;
		}
		break;
	case IDI_LOWP:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_LOWP) == NULL){
			_stprintf( szIconFile, "%s/lowp.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_LOWP));
			bCurProject = TRUE;
		}
		break;
	case IDI_LOWT:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_LOWT) == NULL){
			_stprintf( szIconFile, "%s/lowt.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_LOWT));
			bCurProject = TRUE;
		}
		break;
	case IDI_MDOWN:
		_stprintf( szIconFile, "%s/mdown.vec", MAKE_ICON_PATH );
		break;
	case IDI_MUP:
		_stprintf( szIconFile, "%s/mup.vec", MAKE_ICON_PATH );
		break;
	case IDI_NEW:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_NEW) == NULL){
			_stprintf( szIconFile, "%s/new.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_NEW));
			bCurProject = TRUE;
		}
		break;
	case IDI_ODOWN:
		_stprintf( szIconFile, "%s/odown.vec", MAKE_ICON_PATH );
		break;
	case IDI_OLD:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_OLD) == NULL){
			_stprintf( szIconFile, "%s/old.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_OLD));
			bCurProject = TRUE;
		}
		break;
	case IDI_OUP:
		_stprintf( szIconFile, "%s/oup.vec", MAKE_ICON_PATH );
		break;
	case IDI_PRINT:
		_stprintf( szIconFile, "%s/print.vec", MAKE_ICON_PATH );
		break;
	case IDI_SELECTTYPE:
		if(IPSSGetAlmIconFile(pHandle,ICON_ALM_TYPE) == NULL){
			_stprintf( szIconFile, "%s/selecttype.vec", MAKE_ICON_PATH );
		}else{
			_tcscpy(szVecFName,IPSSGetAlmIconFile(pHandle,ICON_ALM_TYPE));
			bCurProject = TRUE;
		}
		break;
	}
	SetRect( &gr, r.Xmin, r.Ymin, r.Xmax, r.Ymax );
	if( bCurProject ){	/* bCurProjectがONの時はユーザ指定のアイコンを表示する */
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szVecFName, -1,
								cFileName, sizeof(cFileName), NULL, NULL);
			_stprintf(szIconFile,"%s", FromPathCheck( cFileName, -1 ) );
	}

	IPSSDispImageFile( pHandle, agsGS, szIconFile, &gr, 0, 0, 0 );
}
#else /* LINUX */
	/* 注意：テストラン処理を記述すると長くなりすぎるので本体ラン側ソースから削除 */
#endif /* _LINUX */
}

/**
* アラームサマリ履歴部品表示処理
* @param	void			*pHandle \n
*			I : 部品ハンドル
* @param	void			*lParam \n
*			I : IPPIイベントパラメータ
* @param	AGSWINDOW_SYS	*agsGS \n
*			I : 描画ハンドル
* @param	RECT			rInside \n
*			I : アイコン描画可能範囲
* @param	short			nIconCleared \n
*			I : アイコン描画有無
*
* @return	short \n
*			アイコン有無（0=アイコン無し、1=アイコン有り）
*
* @see DrawAlarmParts() \n
* @todo 1. 2007/6/13 [NSV700] 横スクロール対応
*
* @note 2004.10.26 NSV62:DrawAlarmPartsから分離
*/
short AlmDrawIcon(
			void*			pHandle,	//(i)部品ハンドル
			void*			lParam,		//(i)メッセージのパラメータ格納エリア
			AGSWINDOW_SYS	*agsGS,
			RECT			rInside,
			short			nIconCleared )
{
	PPANEL_ALMHIST_RUN pMem;
	HINSTANCE hInst;
	short nULColor;
	short nLRColor;
	short nMainColor;
	short nEdgeCol;
	short nIcon;
	int nIndex;

	if( (pHandle==NULL) || (lParam==NULL) || (agsGS==NULL) ){ return 0; }
#ifdef _LINUX
	hInst = IPSSGetDefaultResourceInstance( pHandle );
#else
	hInst = ((PIPPI_DRAW_PARTS)lParam)->hInst;
#endif

	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );

	nULColor   = UpLeftCol;		//表示色を各部品で統一
	nLRColor   = DownRightCol;
	nMainColor = BackCol2;
	nEdgeCol   = BackCol2;

	//2007-03-19
	if ( hasHScroll(pMem) == 1 ) {
		if (pMem->pOption->nHOneScroll == 1 && pMem->pOption->nHMultiScroll == 1) {
			rInside.left += pMem->nIconWidth;
			rInside.left += pMem->nIconWidth;
		} else if (pMem->pOption->nHOneScroll == 1 || pMem->pOption->nHMultiScroll == 1) {
			rInside.left += pMem->nIconWidth;
		}
	}

	/* 
	// =======================================================================
	// アイコンを表示する
	// =======================================================================
	*/
	nIcon = 0;
	nIndex = 1;
	if( pMem->nIconNew ){
		nIcon = pMem->nIconNew;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst, NULL, agsGS, nIndex++, rInside, IDI_NEW, nMainColor, nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconOld ){
		nIcon = pMem->nIconOld;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS,nIndex++, rInside, IDI_OLD, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconHighPriority ){
		nIcon = pMem->nIconHighPriority;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS,nIndex++, rInside, IDI_HIGHP, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconLowPriority ){
		nIcon = pMem->nIconLowPriority;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS,nIndex++, rInside, IDI_LOWP, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconHighTimes ){
		nIcon = pMem->nIconHighTimes;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS,nIndex++, rInside, IDI_HIGHT, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconLowTimes ){
		nIcon = pMem->nIconLowTimes;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS,nIndex++, rInside, IDI_LOWT, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconDel ){
		nIcon = pMem->nIconDel;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS,nIndex++, rInside, IDI_DEL, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconPrint ){
		nIcon = pMem->nIconPrint;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS,nIndex++, rInside, IDI_PRINT, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconConfirm ){
		nIcon = pMem->nIconConfirm;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS,nIndex++, rInside, IDI_CONF, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconAllSelect ){
		nIcon = pMem->nIconAllSelect;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS,nIndex++, rInside, IDI_ASEL, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconCancel ){
		nIcon = pMem->nIconCancel;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS, nIndex++, rInside, IDI_ACAN, nMainColor,nULColor, nLRColor, nEdgeCol );
	}
	if( pMem->nIconSelectType){
		nIcon = pMem->nIconSelectType;
		if(nIconCleared)
			DrawFuncIcon( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, hInst,  NULL, agsGS, nIndex++, rInside, IDI_SELECTTYPE, nMainColor,nULColor, nLRColor, nEdgeCol);
	}

	/// todo 1. 横スクロール表示時、アイコン表示欄に表示させる
	if ( hasHScroll(pMem) == 1 ) {
		nIcon = 1;
	}

	return( nIcon );
}
