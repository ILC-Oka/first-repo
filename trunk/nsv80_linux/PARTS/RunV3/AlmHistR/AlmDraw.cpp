// ============================================================================

// @(h) AlmDraw.cpp



//	

//	アラームサマリ履歴描画関連の関数群

//	



#include "partscommoninclude.h"

#include "StructAlmHist.h"

#include "RCDLLH.h"



#ifdef DMALLOC

#include "dmalloc.h"

#endif



extern COMMON_DATA *wincmn;	/* APT20-218対応 2002.03.06 T.Shimizu */



// 2007.07.18 アラーム情報の幅設定用倍率

const double ALARM_DISP_MAG = 1.2;





/***********************************************************/

/* 関数定義													*/

/***********************************************************/





static void DrawArrowBox(void *pHandle, HWND hWnd, rect *box, BYTE isUp,AGSWINDOW_SYS *agsGS)

{



	point	xyPoints[8];						// 矢印頂点座標

	poly	xyArrow;							// 矢印描画データ

	WORD wHeight = box->Ymax - box->Ymin + 1;	//矩形の高さ

	WORD wWidth = box->Xmax - box->Xmin + 1;	//矩形の幅



	//矩形は部品とほぼ同じ

	RECT rBox;

	SetRect(&rBox, box->Xmin, box->Ymin, box->Xmax, box->Ymax);



	// 矢印の座標設定

	xyArrow.num_pts	= 4;								// 矢印の頂点数

	xyArrow.pts		= xyPoints;							// 縁の頂点数

	switch(isUp){

		case UPARROW:

			xyPoints[0].X = box->Xmin + wWidth / 2;

			xyPoints[0].Y = box->Ymin + wHeight / 3-1;

			xyPoints[1].X = box->Xmin + wWidth / 4;

			xyPoints[1].Y = box->Ymax - wHeight / 3;

			xyPoints[2].X = box->Xmax - wWidth / 4;

			xyPoints[2].Y = box->Ymax - wHeight / 3;

			xyPoints[3].X = box->Xmin + wWidth / 2;

			xyPoints[3].Y = box->Ymin + wHeight / 3-1;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			break;

		case DOWNARROW:

			xyPoints[0].X = box->Xmin + wWidth / 2;

			xyPoints[0].Y = box->Ymax - wHeight / 3;

			xyPoints[1].X = box->Xmin + wWidth / 4;

			xyPoints[1].Y = box->Ymin + wHeight / 3-1;

			xyPoints[2].X = box->Xmax - wWidth / 4;

			xyPoints[2].Y = box->Ymin + wHeight / 3-1;

			xyPoints[3].X = box->Xmin + wWidth / 2;

			xyPoints[3].Y = box->Ymax - wHeight / 3;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			break;

		case DOUBLEUPARROW:

			xyPoints[0].X = box->Xmin + wWidth / 2;

			xyPoints[0].Y = box->Ymin + wHeight / 4-1;

			xyPoints[1].X = box->Xmin + wWidth / 4;

			xyPoints[1].Y = box->Ymin + wHeight / 2-1;

			xyPoints[2].X = box->Xmax - wWidth / 4;

			xyPoints[2].Y = box->Ymin + wHeight / 2-1;

			xyPoints[3].X = box->Xmin + wWidth / 2;

			xyPoints[3].Y = box->Ymin + wHeight / 4-1;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			xyPoints[0].X = box->Xmin + wWidth / 2;

			xyPoints[0].Y = box->Ymin + wHeight / 2-1;

			xyPoints[1].X = box->Xmin + wWidth / 4;

			xyPoints[1].Y = box->Ymax - wHeight / 4;

			xyPoints[2].X = box->Xmax - wWidth / 4;

			xyPoints[2].Y = box->Ymax - wHeight / 4;

			xyPoints[3].X = box->Xmin + wWidth / 2;

			xyPoints[3].Y = box->Ymin + wHeight / 2-1;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			break;

		case DOUBLEDOWNARROW:

			xyPoints[0].X = box->Xmin + wWidth / 2;

			xyPoints[0].Y = box->Ymax - wHeight / 4;

			xyPoints[1].X = box->Xmin + wWidth / 4;

			xyPoints[1].Y = box->Ymin + wHeight / 2-1;

			xyPoints[2].X = box->Xmax - wWidth / 4;

			xyPoints[2].Y = box->Ymin + wHeight / 2-1;

			xyPoints[3].X = box->Xmin + wWidth / 2;

			xyPoints[3].Y = box->Ymax - wHeight / 4;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);



			xyPoints[0].X = box->Xmin + wWidth / 2;

			xyPoints[0].Y = box->Ymin + wHeight / 2-1;

			xyPoints[1].X = box->Xmin + wWidth / 4;

			xyPoints[1].Y = box->Ymin + wHeight / 4-1;

			xyPoints[2].X = box->Xmax - wWidth / 4;

			xyPoints[2].Y = box->Ymin + wHeight / 4-1;

			xyPoints[3].X = box->Xmin + wWidth / 2;

			xyPoints[3].Y = box->Ymin + wHeight / 2-1;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			break;

		case LEFTARROW:

			xyPoints[0].X = box->Xmin + wWidth /3-1;

			xyPoints[0].Y = box->Ymin + wHeight /2;

			xyPoints[1].X = box->Xmax - wWidth /3-1;

			xyPoints[1].Y = box->Ymax - wHeight /4;

			xyPoints[2].X = box->Xmax - wWidth /3-1;

			xyPoints[2].Y = box->Ymin + wHeight /4-1;

			xyPoints[3].X = box->Xmin + wWidth /3-1;

			xyPoints[3].Y = box->Ymin + wHeight /2;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			break;

		case RIGHTARROW:

			xyPoints[0].X = box->Xmax - wWidth /3-1;

			xyPoints[0].Y = box->Ymax - wHeight /2;

			xyPoints[1].X = box->Xmin + wWidth /3-1;

			xyPoints[1].Y = box->Ymin + wHeight /4;

			xyPoints[2].X = box->Xmin + wWidth /3-1;

			xyPoints[2].Y = box->Ymax - wHeight /4-1;

			xyPoints[3].X = box->Xmax - wWidth /3-1;

			xyPoints[3].Y = box->Ymax - wHeight /2;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			break;

		case DOUBLELEFTARROW:

			xyPoints[0].X = box->Xmin + wWidth /4-1;

			xyPoints[0].Y = box->Ymin + wHeight /2-1;

			xyPoints[1].X = box->Xmin + wWidth /2-1;

			xyPoints[1].Y = box->Ymin + wHeight /4-1;

			xyPoints[2].X = box->Xmin + wWidth /2-1;

			xyPoints[2].Y = box->Ymax - wHeight /4-1;

			xyPoints[3].X = box->Xmin + wWidth /4-1;

			xyPoints[3].Y = box->Ymin + wHeight /2-1;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			xyPoints[0].X = box->Xmin + wWidth /2-1;

			xyPoints[0].Y = box->Ymin + wHeight /2-1;

			xyPoints[1].X = box->Xmax - wWidth /4-1;

			xyPoints[1].Y = box->Ymax - wHeight /4-1;

			xyPoints[2].X = box->Xmax - wWidth /4-1;

			xyPoints[2].Y = box->Ymin + wHeight /4-1;

			xyPoints[3].X = box->Xmin + wWidth /2-1;

			xyPoints[3].Y = box->Ymin + wHeight /2-1;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			break;

		case DOUBLERIGHTARROW:

			xyPoints[0].X = box->Xmax - wWidth /4+1;

			xyPoints[0].Y = box->Ymin + wHeight /2-1;

			xyPoints[1].X = box->Xmax - wWidth /2+1;

			xyPoints[1].Y = box->Ymin + wHeight /4-1;

			xyPoints[2].X = box->Xmax - wWidth /2+1;

			xyPoints[2].Y = box->Ymax - wHeight /4-1;

			xyPoints[3].X = box->Xmax - wWidth /4+1;

			xyPoints[3].Y = box->Ymin + wHeight /2-1;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			xyPoints[0].X = box->Xmin + wWidth /2+1;

			xyPoints[0].Y = box->Ymin + wHeight /2-1;

			xyPoints[1].X = box->Xmin + wWidth /4+1;

			xyPoints[1].Y = box->Ymin + wHeight /4-1;

			xyPoints[2].X = box->Xmin + wWidth /4+1;

			xyPoints[2].Y = box->Ymax - wHeight /4-1;

			xyPoints[3].X = box->Xmin + wWidth /2+1;

			xyPoints[3].Y = box->Ymin + wHeight /2-1;

			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			break;

	}

	return;

}





static void GenRect2Rect( rect *r1, RECT *r2 )

{

	r2->left = r1->Xmin;

	r2->right = r1->Xmax;

	r2->top = r1->Ymin;

	r2->bottom = r1->Ymax;

}

static void Rect2GenRect( RECT *r2, rect *r1 )

{

	r1->Xmin = (short)r2->left;

	r1->Xmax = (short)r2->right;

	r1->Ymin = (short)r2->top;

	r1->Ymax = (short)r2->bottom;

}



/**

 * アラーム解除状態を取得する関数です \n

 * アイテムの解除時刻を確認し状態を返す。

 * @param	void		*pHandle		I:部品ハンドル

 * @param	int			nDispAlarm		I:画面表示上のアラームデータINDEX (履歴時のみ指定)

 * @param	int			nd				I:発生／解除別で表示時の発生行(=0)／解除行(=1) (履歴時のみ指定)

 * @param	int			nCurPos			I:表示するアイテム番号

 * @param	PALARM_SORT	AlarmData		I:表示するアラーム／イベント情報のポインタ

 *

 * @return int  0 : 解除なし \n

 *		        1 : 解除あり \n

 *

 * @see DrawAlarmParts() \n

 * @note 2003.05.30 NSV5よりアラーム発生色／解除色をそれぞれ表示するために追加する。(但し、V5ﾃﾞｰﾀのみ) \n

 *       

 * @todo 1.	2008.05.26 [APT08-009] アラームサマリ履歴部品上のアイコンでソートするとロックする場合がある

 */

int WINAPI GetAlarmReleaseStatus(

								void*		pHandle,

								int 		nDispAlarm,

								int 		nd,

								int 		nCurPos,

								PALARM_SORT pAlarmData)

{

	PPANEL_ALMHIST_RUN pMem;

	PPANEL_ALARM_RUN pparData;

	static int	nAlarmOff = 0;

	nAlarmOff = 0;



	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );

	if( pMem == NULL ){

		return 0;

	}

	pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );

	if( pparData == NULL ){

		return 0;

	}

	// V5ﾃﾞｰﾀ以下の場合は、解除色を使わない

	if ( IPSSGetVersionInfo(pHandle) < ALARM_VERSION_5 ) {

		return 0;

	}



	if( IsAlmDispOccurrence( pMem ) ){

		// 発生中アラーム

		if( pparData->pItem[nCurPos].fTimeOff != 0 ){

			nAlarmOff = 1;

		}

	// アラーム履歴

	} else if( IsAlmDispHistory( pMem ) ){

		// todo 1. 同行表示の場合、発生中データをチェックする

		if( IsSameLineDispNow( pMem ) ){

			if( pparData->pItem[nCurPos].fTimeOff != 0 ){

				nAlarmOff = 1;

			}

		}else{

			if( pparData->pData[nd][nCurPos].fTimeOff != 0 ){

				nAlarmOff = 1;

			}

		}

		if(pMem->nDispHistFormat==1){

			// 履歴表示で発生／解除を別別に表示する場合

			if(!pAlarmData[nDispAlarm].bOff) {

				nAlarmOff = 0;

			}

		}

	}

	return nAlarmOff;

}



/**

 * アラームの状態を取得し、状態表示するかどうかを返す関数です \n

 * 但し、Ver5以下のデータは常に表示するで返す。\n

 * @param	void		*pHandle		I:部品ハンドル\n

 * @return int  0 : 状態表示なし \n

 *		        1 : 状態表示あり（*､SP表示のみ） \n

 *		        2 : 状態表示あり（通常表示：矩形状態表示色付き） \n

 *

 * @see DrawAlarmParts() \n

 * @note 2003.05.30 NSV5より状態表示矩形の表示制御するために追加する。(但し、V5ﾃﾞｰﾀのみ) \n

 *

 */

int WINAPI GetAlarmStatus(void*	pHandle)

{

	PPANEL_ALMHIST_RUN pMem;

	int	nDispStatus=DISP_ALM_STATUS;

	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );

	if( pMem == NULL ){

		return nDispStatus;

	}

	// Ver5(=0x500)以下のバージョンは、常に表示する

	if ( IPSSGetVersionInfo(pHandle) < ALARM_VERSION_5 ) {

		return nDispStatus;

	}

	// NSV5 以下の条件では、表示しない。

	// 1.ｱﾗｰﾑｲﾍﾞﾝﾄ設定の表示色/ﾌｫﾝﾄで表示する且つ、確認ｱｲｺﾝ表示なし

	// 2.ｱﾗｰﾑｲﾍﾞﾝﾄ設定の表示色/ﾌｫﾝﾄで表示する且つ、確認ｱｲｺﾝ表示あり時は、*かSPのみ表示

	// 3.上記以外表示する

	if(pMem->nFontColorType &&

		(!pMem->nIconConfirm && !pMem->nIconAllSelect) ) {

		// 表示なし

		nDispStatus = NO_DISP_ALM_STATUS1;

	} else if(pMem->nFontColorType &&

		(pMem->nIconConfirm || pMem->nIconAllSelect) ) {

		// *,SPで表示

		nDispStatus = NO_DISP_ALM_STATUS2;

	} else {

		// 通常表示

		nDispStatus = DISP_ALM_STATUS;

	}

	return nDispStatus;

}



/**

 アラームサマリ履歴部品表示処理

 

 @param	void	*pHandle \n

			I : 部品ハンドル

 @param	int		wParam \n

			I : IPPIイベント種別

 @param	void	*lParam \n

			I : IPPIイベントパラメータ

 @param	void	*pResult \n

			O : 結果格納エリア（未使用）

 @return	BOOL \n

			FALSE : 表示処理完了（常にこれを返す）

 @see DrawParts() \n



 @note 2003.05.30 NSV50:よりAlmHist.cppからAlmDraw.cppに移動する

 @note 2004.10.25 NSV62:ﾀｲﾄﾙ行表示・ｱﾗｰﾑﾒｯｾｰｼﾞ全体表示処理追加

 @note 2006.07.12 NSV67:多言語化：時刻/日付をﾃｽﾄﾗﾝに合わせてﾘｿｰｽ化する



 @todo 1. 2004.06.03 [NSV6]ｿｰﾄ用ﾜｰｸ領域を5000点対応に拡張(No6103不具合対応)

 @todo 2. 2007.04.13 [NSV700]V7以降はアラーム/イベント設定のフォントは使用しない。\n

 @todo 3. 2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n

 @todo 4. 2007.10.15 [NSV700M]アラームクリアされた場合に先頭行、選択行がクリアされない件対応 \n

 @todo 5. 2010.01.25 [NSV823B]アラーム・コンテンツ連動改善

 @todo 6. 2010.07.22 [NSV823B]アラーム・コンテンツ連動改善(枠優先描画時の対処処理追加)

*/

BOOL DrawAlarmParts(

			void*	pHandle,	//(i)部品ハンドル

			int		wParam,		//(i)メッセージ番号

			void*	lParam,		//(i)メッセージのパラメータ格納エリア

			void*	pResult)	//(o)結果格納エリア（未使用）

{

	PPANEL_ALMHIST_RUN pMem;

	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );

	short nMainColor;

	short nULColor, nLRColor;

	short nEdgeCol;

	RECT rInside = {0},rDummy = {0},RUpDown = {0},rHInsideBox = {0},RLeftRight = {0};

	rect rUpDown = {0},rLeftRight = {0};

	short nOne,nIconCleared;

	short nIcon = 0;	// アイコンの設定があるかどうか、および横スクロールバーがあるかどうかの設定

	int i,j,nd;

	AGSWINDOW_SYS *agsGS = NULL;

	int	nlen;

	int nLenOn=0;	/* 発生日時表示の文字数 */

	int nLenOff=0;	/* 解除日時表示の文字数 */

	int nLenChk=0;	/* 確認日時表示の文字数 */



#ifdef _LINUX

	HINSTANCE hInst = IPSSGetDefaultResourceInstance( pHandle );

#else

	HINSTANCE hInst = ((PIPPI_DRAW_PARTS)lParam)->hInst;

#endif

#ifdef _LINUX

	char	cDat[32];

	char	cTim[32];

#endif /*LINUX*/



	IPSSGenifaGetAgs( pHandle, &agsGS ); 

	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );

	nd = (pMem->nDispEvent)? 1:0;



	// todo 5. バージョン情報の取得

	const WORD wVersion = IPSSGetVersionInfo( pHandle );



	//2007-03-19



	if ( hasHScroll(pMem) == 1 ) {

		pMem->nDispOnDtTime		= pMem->nColDispFlag[0];

		pMem->nDispOffDtTime	= pMem->nColDispFlag[1];

		pMem->nDispConfirmTime	= pMem->nColDispFlag[2];

		pMem->nDispGroupNo		= pMem->nColDispFlag[3];

		pMem->nDispClass		= pMem->nColDispFlag[4];

		pMem->nDispPriority		= pMem->nColDispFlag[5];

		pMem->nDispCount		= pMem->nColDispFlag[6];

		pMem->nDispOption1		= pMem->nColDispFlag[7];

		pMem->nDispOption2		= pMem->nColDispFlag[8];

		pMem->nDispOption3		= pMem->nColDispFlag[9];

	}



	/* 

	// =======================================================================

	// 立体枠の色を設定する

	// =======================================================================

	*/

	if( pMem->nDraw == 0 ) nMainColor = -1;

	else{

		if( pMem->addrColor.nType == TYPE_WORD )

			nMainColor = pMem->nBkColor;

		else

			nMainColor = (short)IPSSIsNumrDouble( &pMem->numrColor );

	}

	if( pMem->nLineOut == 0 ) nEdgeCol = -1;

	else nEdgeCol = pMem->nLineOutCol;

	

	if( pMem->nState == 1 ){

		nULColor = pMem->nLineRBCol;

		nLRColor = pMem->nLineLTCol;

	}else if( pMem->nState == 0 ){

		nULColor = pMem->nLineLTCol;

		nLRColor = pMem->nLineRBCol;

	}



	/* 

	// =======================================================================

	// 立体枠を描画する

	// =======================================================================

	*/

	nIconCleared = TRUE;

	/* モニタ値変更のみの場合は必要分のみ再描画 2000.07.07 */

	/* 全部表示済みかどうかをnDispAllでチェック 2000.11.28 */

	if ( wParam ==IPPI_REFRESH_CHANGED && pMem->nDraw && pMem->nDrawInside &&

	     pMem->nDispAll == 0 ){

		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

				NULL, &((IPPI_DRAW_PARTS*)lParam)->r,

			   &rInside, IPSS_RECT1 , nMainColor,	-1,

				pMem->nLineSize, nULColor, nLRColor, nEdgeCol);

		rect r0;

		//2000/09/20 R-589 行を削除すると部品上にごみが残る Modified by Y.Tsuji.

		set_rect(&r0,(short)rInside.left, (short)rInside.top, (short)rInside.right, (short)rInside.bottom);



		if( pMem->nIconNew || pMem->nIconOld || pMem->nIconHighPriority || pMem->nIconLowPriority || pMem->nIconHighTimes ||

			pMem->nIconLowTimes || pMem->nIconDel || pMem->nIconPrint || pMem->nIconConfirm || pMem->nIconAllSelect || 

			pMem->nIconCancel || pMem->nIconSelectType){

			if(r0.Ymin < r0.Ymax-pMem->nIconHeight){		// ICON areaは消さない

				r0.Ymax -= pMem->nIconHeight;

				nIconCleared = FALSE;

			}

		}



		if(pMem->nLineOut == 1){

			r0.Xmin += 1;

			r0.Ymin += 1;

			r0.Xmax -= 1;

			r0.Ymax -= 1;

		}



#ifdef _LINUX

		// OFFスクリーン設定 2000.07.09

		GsLockDctx( agsGS, 1, r0.Xmin, r0.Ymin, r0.Xmax-r0.Xmin, r0.Ymax-r0.Ymin );

#endif

		draw_rect( agsGS, &r0,nMainColor , nMainColor, nMainColor, 1, agsREP );

	} else {

#ifdef _LINUX

		// OFFスクリーン設定 2000.07.09

		if(pMem->nDraw && wParam != IPPI_REFRESH_DRAW){		// 00.11.28 K.Konomi 背景無しの時対応

			GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,

					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,

					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );

		} else if(!(pMem->nDraw==0 && wParam==IPPI_REFRESH_CHANGED)){

			GsLockDctx( agsGS, 0, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,

					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,

					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );

		}

#endif

		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

				agsGS, &((IPPI_DRAW_PARTS*)lParam)->r,

			   &rInside, IPSS_RECT1, nMainColor,	-1,

				pMem->nLineSize, nULColor, nLRColor, nEdgeCol);

	}

	nULColor = pMem->nLineLTCol;

	nLRColor = pMem->nLineRBCol;



	nULColor   = UpLeftCol;	//スクロールバーの表示色を各部品で統一

	nLRColor   = DownRightCol;

	nMainColor = BackCol2;

	nEdgeCol   = BackCol2;



	/* 

	// =======================================================================

	// アイコンを表示する

	// =======================================================================

	*/

	nIcon = AlmDrawIcon( pHandle, lParam, agsGS, rInside, nIconCleared );



	/* 

	// =======================================================================

	// 縦スクロールボタンを描画する

	// =======================================================================

	*/

	rect rBox,rScrollBox;

	if( pMem->nDispScroll ){

		rBox.Xmin = (short)(rInside.right - pMem->nScrollBarWidth);

		rBox.Xmax = (short)rInside.right;

		rBox.Ymin = (short)rInside.top + 1;					/* 上端補正 2000.12.15 */

		rBox.Ymax = (short)(rInside.bottom - pMem->nIconHeight*nIcon);



		/// [NSV700]横スクロール設定がある場合縦スクロール位置を左下まで下げる

		if ( hasHScroll(pMem) == 1 ) {

			rBox.Ymax = (short)rInside.bottom;

		}



		rScrollBox = rBox;

		if( nOne = pMem->nOneLineScroll ){



			ALM_GetButtonRect(pHandle, rUpDown, rBox, UPARROW );

			GenRect2Rect( &rUpDown, &RUpDown );

			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

						agsGS, &RUpDown,&rDummy, IPSS_RECT1,

						nMainColor,	-1,	1, nULColor, nLRColor, nEdgeCol);

			Rect2GenRect( &rDummy, &rUpDown );

			DrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, &rUpDown, UPARROW,agsGS);

			rScrollBox.Ymin = rUpDown.Ymax;

			ALM_GetButtonRect(pHandle, rUpDown, rBox, DOWNARROW );

			GenRect2Rect( &rUpDown, &RUpDown );

			IPSSDrawBox(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

						agsGS, &RUpDown,

					   &rDummy, IPSS_RECT1, nMainColor,	-1,

						1, nULColor, nLRColor, nEdgeCol);

			Rect2GenRect( &rDummy, &rUpDown );

			DrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, &rUpDown, DOWNARROW,agsGS);

			rScrollBox.Ymax = rUpDown.Ymin;



		}

		if( pMem->nMultiLineScroll ){



			ALM_GetButtonRect(pHandle, rUpDown, rBox, DOUBLEUPARROW );

			GenRect2Rect( &rUpDown, &RUpDown );

			IPSSDrawBox(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

							agsGS, &RUpDown,

						   &rDummy, IPSS_RECT1, nMainColor,	-1,

							1, nULColor, nLRColor, nEdgeCol);

			Rect2GenRect( &rDummy, &rUpDown );

			DrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, &rUpDown, DOUBLEUPARROW,agsGS);

			rScrollBox.Ymin = rUpDown.Ymax;



			ALM_GetButtonRect(pHandle, rUpDown, rBox, DOUBLEDOWNARROW );

			GenRect2Rect( &rUpDown, &RUpDown );

			IPSSDrawBox(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

						agsGS, &RUpDown,

					   &rDummy, IPSS_RECT1, nMainColor,	-1,

						1, nULColor, nLRColor, nEdgeCol);

			Rect2GenRect( &rDummy, &rUpDown );

			DrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, &rUpDown, DOUBLEDOWNARROW,agsGS);

			rScrollBox.Ymax = rUpDown.Ymin;

		}

	}



	PPANEL_ALARM_RUN pparData;

	if( pMem->nAlarmType != 2 ){

		pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );

		if( pparData == NULL ){

#ifdef _LINUX

	// lock-unlockは部品単位で行う 2000.07.05

			GsUnlockDctx( agsGS );

#endif

			return 0;

		}

	}



	/* 

	// =======================================================================

	// 表示行数を求める

	// =======================================================================

	*/

	short nLines;

	RECT rLine;

	TCHAR szString1[100],szString2[100],szBuffer1[4][100],szBuffer2[100];

	IPSS_CAPTION pCaption;

#ifdef _LINUX

	char cString1[100];

	char cTimeForm[16];						/* NSV62:日付表示最適化 */

	_TCHAR szSpace[4]={0};

#endif



	TCHAR szStringOff[100],szStringChk[100];	/* NSV62:日付表示最適化 */

	TCHAR szTimeForm[16];						/* NSV62:日付表示最適化 */

	RECT rBoxOff, rBoxChk;						/* NSV62:日付表示最適化 */

	short nDispDate = pMem->nDispDate;			/* NSV62:日付表示最適化 */



	WORD wLangNum = IPSSGetCurrentLanguage( pHandle );

#ifdef _LINUX /* APT20-218対応 システム言語擬似日本語化 2002.03.06 T.Shimizu */

	if( IPSSIsSystemMenu(pHandle,-1) > 0 ) {

		/// システムメニューでのアラーム履歴表示は、日本語を強制的に表示させる

		wLangNum=LANG_JPN;

	}

#endif /*LINUX*/

	memcpy(&pCaption,&pMem->pCaption[wLangNum],sizeof(IPSS_CAPTION));

	if(pMem->nFontColorType && pMem->nAlarmType != 2){

		// todo 2. 2007.04.13

		if( IPSSGetVersionInfo( pHandle ) < 0x700 ){

			_tcscpy(pCaption.font.szFontName,pparData->pFont[wLangNum].szFontName);		// ｱﾗｰﾑ設定のﾌｫﾝﾄを使う

		}

	}

	// todo 3.

	short nCharHeight = ( short )(IPSSGetFontHeight( pHandle, &pCaption, szString1 ) * ALARM_DISP_MAG );	//ariyoshi

	if(pMem->bLineHeight > 0){

		nLines = (short)((rInside.bottom - rInside.top - pMem->nIconHeight*nIcon )/pMem->bLineHeight);

	} else {

		nLines = (short)((rInside.bottom - rInside.top - pMem->nIconHeight*nIcon )/nCharHeight);

	}



	/* 

	// =======================================================================

	// 各列の表示幅を求める

	// =======================================================================

	*/

	HFONT hFont, hOldFont;

	LOGFONT lf;

	RECT rBox2,rConf,rInfo[4],rConfBox;

	UINT	uFormat;

//	HDC hDC = GetDC( ((IPPI_DRAW_PARTS*)lParam)->hWnd );



// 00.12.14 K.Konomi ラスタの計算方法を修正

#ifdef _WIN32_WCE

	#include "CE_AlmWidthCalc.h"

#else			/* _WIN32_WCE */

	lf.lfHeight = nCharHeight;

	SYSTEMTIME 	stTime;

	GetLocalTime( &stTime );



	/* 日付描画有りの場合は日付文字列作成 */

	if(pMem->nDispDate){

		LoadString( hInst, IDS_DATE0+pMem->wDateFormat[wLangNum],szBuffer2, 100 );

		if(IPSSGetVersionInfo(pHandle) ==0x110 && IPSSGetRcLang(pHandle) == 1){

			IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetDateDispFormat(pHandle, pMem->wDateFormat[wLangNum]), szBuffer1[0], 100 );

			IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetDateDispFormat(pHandle, pMem->wDateFormat[wLangNum]), szBuffer1[2], 100 );

		}else{

			IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[0], 100 );

			IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[2], 100 );

		}

	} else {

		szBuffer1[0][0]=0;

		szBuffer1[2][0]=0;

	}



	/* 時刻文字列作成 */

	LoadString( hInst, IDS_TIME0+pMem->wTimeFormat[wLangNum],szBuffer2, 100 );



	if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){

		IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetTimeDispFormat(pHandle, pMem->wTimeFormat[wLangNum]), szBuffer1[1], 100 );

		IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetTimeDispFormat(pHandle, pMem->wTimeFormat[wLangNum]), szBuffer1[3], 100 );

	}else{

		IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[1], 100 );

		IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[3], 100 );

	}

#ifdef _LINUX

	/* 日付・時刻をMultibyteに変換 */

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuffer1[0], -1, cDat, 31, NULL, NULL);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuffer1[1], -1, cTim, 31, NULL, NULL);

#endif

	if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

		_stprintf( szString1, (" %%s %%s  ") );

	}

	else {							// Ver2.24A 表示をつめる

		if (pMem->nDispDate) {

			_stprintf( szString1, ("%%s %%s") );

		}

		else {

			_stprintf( szString1, ("%%s%%s") );

		}

	}

#ifdef _LINUX

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString1, -1, cString1, 100, NULL, NULL);

	_stprintf(szString2,cString1,cDat,cTim);

#endif



	/* NSV62:日付表示最適化･･･発生/解除/確認用のﾌｫｰﾏｯﾄを分ける */

	_tcscpy( szStringOff, szString2 );

	_tcscpy( szStringChk, szString2 );

	if( pMem->nOptDisp==0 ){

		if( pMem->nDispDate ){

			_stprintf(szTimeForm,(" %%s "));

		}else{

			_stprintf(szTimeForm,("  %%s  "));

		}

	}else{

		_stprintf(szTimeForm,("%%s"));

	}

	if( pMem->nDispDate && pMem->nDateOption ){

		// 発生日時表示項目有り

		if(pMem->nDispOnDtTime == 0){

			nDispDate = 0;

		}

		// 解除日時表示項目有り

		if((( IsAlmDispOccurrence( pMem ) ) || (pMem->nDispHistFormat==0)) && (pMem->nDispOffDtTime == 0)){

			if( nDispDate==0 ){

#ifdef _LINUX

				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTimeForm, -1, cTimeForm, 16, NULL, NULL);

				_stprintf(szStringOff,cTimeForm,cTim);

#else

				_stprintf(szStringOff,(const char*)szTimeForm,szBuffer1[1]);

#endif

			}else{

				nDispDate = 0;

			}

		}

		// 確認日時表示項目有り

		if(!nDispDate && pMem->nDispConfirmTime){

#ifdef _LINUX

			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTimeForm, -1, cTimeForm, 16, NULL, NULL);

			_stprintf(szStringChk,cTimeForm,cTim);

#else

			_stprintf(szStringChk,(const char*)szTimeForm,szBuffer1[1]);

#endif

		}

	}



	if(pCaption.font.nFontPoint & 0x8000){		// ラスター



		BYTE temp[2] = {0};

		long wid_sz = 0,hi_sz = 0,wid_1wd = 0;

		char cTemp[256+1] = {0};

		UNIFONT font = IPSSGetFontHandle( pCaption.font.szFontName );



		// 2007.07.13 ライブラリからの取得に変更

		TCHAR szStringAsta[10] = {0};

		if( ext_txt_get_unifont_type( font ) == EXT_TXT_GUT_ARPHIC_MOBILE ){

			szStringAsta[0] = '8';	// スケーラブルフォントは＊の幅が狭すぎるので、幅のある8を渡す。

		}else{

			szStringAsta[0] = '*';	// *をセット

		}

		wid_sz = static_cast<long>( IPSSGetFontWidth( pHandle, &pCaption, szStringAsta ) * ALARM_DISP_MAG );

		hi_sz  = static_cast<long>( IPSSGetFontHeight( pHandle, &pCaption, szStringAsta ) * ALARM_DISP_MAG );



		/* ==== 発生日時 === */

#ifdef _UNICODE

		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szString2, -1, cTemp, 256, NULL, NULL);

#else

		_tcscpy(cTemp,szString2);

#endif

		nlen = (short)strlen(cTemp);

		nLenOn = nlen;

		rBox2.left = rBox2.top = 0;

		rBox2.right  = nlen * wid_sz;

		rBox2.bottom = hi_sz;



		/* ==== 解除日時 === */

#ifdef _UNICODE

		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szStringOff, -1, cTemp, 256, NULL, NULL);

#else

		_tcscpy(cTemp,szStringOff);

#endif

		nlen = (short)strlen(cTemp);

		nLenOff = nlen;

		rBoxOff.left   = rBoxOff.top = 0;

		rBoxOff.right  = nlen * wid_sz;

		rBoxOff.bottom = hi_sz;



		/* ==== 確認日時 === */

#ifdef _UNICODE

		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szStringChk, -1, cTemp, 256, NULL, NULL);

#else

		_tcscpy(cTemp,szStringChk);

#endif

		nlen = (short)strlen(cTemp);

		nLenChk = nlen;

		rBoxChk.left   = rBoxChk.top = 0;

		rBoxChk.right  = nlen * wid_sz;

		rBoxChk.bottom = hi_sz;



		/* ==== rConf=" * " ==== */

		rConf.left   = rConf.top = 0;

		// 2003.05.30 NSV5 *表示するしない制御

		if ( GetAlarmStatus(pHandle) == NO_DISP_ALM_STATUS1 ) {

			rConf.right  = 	rConf.bottom = 0;

		} else {

			rConf.right  = (short)(3 * wid_sz/1.5);		// 00.10.24 K.Konomi 補正

			rConf.bottom = hi_sz;

		}

		/* ==== rInfo[0]=" 1234 "  : priority ==== */

		rInfo[0].left   = rInfo[0].top = 0;

		if (pMem->nOptDisp == 0) {

			rInfo[0].right  = 6 * wid_sz;

		}

		else {							// Ver2.24A 表示をつめる

			rInfo[0].right  = 4 * wid_sz;

		}

		rInfo[0].bottom = hi_sz;

		/* ==== rInfo[1]=" H "     : class   ==== */

		rInfo[1].left   = rInfo[1].top = 0;

		if (pMem->nOptDisp == 0) {

			rInfo[1].right  = 3 * wid_sz;

		}

		else {							// Ver2.24A 表示をつめる

			rInfo[1].right  = (1 * wid_sz) + (wid_sz / 2);

		}

		rInfo[1].bottom = hi_sz;

		/* ==== rInfo[2]=" 12345 " : count   ==== */

		rInfo[2].left   = rInfo[2].top = 0;

		if (pMem->nOptDisp == 0) {

			rInfo[2].right  = 7 * wid_sz;

		}

		else {							// Ver2.24A 表示をつめる

			rInfo[2].right  = 5 * wid_sz;

		}

		rInfo[2].bottom = hi_sz;



#ifndef _LINUX /* LINUX */

		ReleaseDC(((IPPI_DRAW_PARTS*)lParam)->hWnd,hDC);

	} else {			/* Windowsフォントの場合（NSではこのパスは通らない） */

		lf.lfWidth = nCharHeight/2;

		lf.lfEscapement     = 0;

		lf.lfOrientation    = 0;

		lf.lfWeight = ((pCaption.font.wFontStyle & 0x02)>>1) == 1 ? FW_BOLD : FW_NORMAL;

		lf.lfItalic = pCaption.font.wFontStyle & 0x01;

		lf.lfUnderline = FALSE;

		lf.lfStrikeOut = FALSE;

		lf.lfCharSet = DEFAULT_CHARSET;

		lf.lfOutPrecision   = OUT_DEFAULT_PRECIS;

		lf.lfClipPrecision  = CLIP_DEFAULT_PRECIS;

		lf.lfQuality        = DEFAULT_QUALITY;

		lf.lfPitchAndFamily = DEFAULT_PITCH;

		lstrcpy(lf.lfFaceName, pCaption.font.szFontName);

		hFont = CreateFontIndirect( &lf );

		hOldFont = (HFONT)SelectObject(hDC, hFont);



		uFormat	= DT_CALCRECT | DT_LEFT | DT_SINGLELINE;



		DrawText( hDC, szString2, -1, &rBox2, uFormat );

		DrawText( hDC, TEXT(" * "),-1,&rConf,uFormat );

		DrawText( hDC, TEXT(" 1234 "),-1,&rInfo[0],uFormat );	// priority,group

		DrawText( hDC, TEXT(" H "),-1,&rInfo[1],uFormat );		// class

		DrawText( hDC, TEXT(" 12345 "),-1,&rInfo[2],uFormat );	// count

		DPtoLP( hDC, (LPPOINT)&rBox2,2);

		DPtoLP( hDC, (LPPOINT)&rConf,2);

		DPtoLP( hDC, (LPPOINT)&rInfo[0],2);

		DPtoLP( hDC, (LPPOINT)&rInfo[1],2);

		DPtoLP( hDC, (LPPOINT)&rInfo[2],2);

		SelectObject( hDC, hOldFont );

		ReleaseDC(((IPPI_DRAW_PARTS*)lParam)->hWnd,hDC);

		DeleteObject( hFont );

#endif /* LINUX */

	}

#endif/* _WIN32_WCE */

	int nAlarmNum = 0;

	PPANEL_ALARM_DATA ppadAlarm;



	int nDispAlarm,nDat,nPosx[20],nPosCnt,nLineHeight;

	BOOL bDisp,bAlarmOff;

	PALARM_SORT pAlarmData;							// [NSV6]5000点対応とするためｱﾛｹｰｼｮﾝするように変更

	long	lSortSize=MAX_ALARMSIZE;

	TCHAR szMessage[128]={0},szWk[128]={0};

	PANEL_ALARM_DATA padData = {0};

	PANEL_ALARM_ITEM_RUN pItem = {0};



	// todo 1. [NSV6]ALARM_SORT用領域をｱﾛｹｰｼｮﾝする

	if(MAX_ALARMSIZE<pparData->lItemNum) {			// 点数以下の場合、履歴の最大とする

		lSortSize=pparData->lItemNum;

	}

	pAlarmData = ( PALARM_SORT )calloc( lSortSize * 4, sizeof( ALARM_SORT ) );

	if(!pAlarmData) {

#ifdef _LINUX

		IPSSMsbContinueIDUlong( pHandle, IDS_OUTOF_MEMORY, 2200);

#endif /*LINUX*/

		return(FALSE);

	}

	if( pMem->nAlarmType != 2 ){

		nAlarmNum = GetSummaryArray( pHandle, pAlarmData, nAlarmNum, pMem->nSortOrder ,nd);	

		ppadAlarm = pparData->pData[nd];

		pMem->wMaxLines = nAlarmNum;

	}else{

		nAlarmNum = pMem->wMaxLines;

	}



	//2007-03-19

	pMem->rcInside = rInside;

	/* 

	// =======================================================================

	// 横スクロールバーを描画する。

	// =======================================================================

	*/

	if ( hasHScroll(pMem) == 1 ) {



		rect rHBox,rHScrollBox;

		rHBox.Xmin = (short)(rInside.left + 1);

		rHBox.Ymin =  (short)(rInside.bottom - pMem->nIconHeight);

		rHBox.Xmax =  (short)(rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll);

		rHBox.Ymax = static_cast<short>( rInside.bottom );

		rHScrollBox = rHBox;



		if ( pMem->pOption->nHOneScroll == 1 ) {

			ALM_GetButtonRect(pHandle, rLeftRight, rHBox, LEFTARROW );

			GenRect2Rect( &rLeftRight, &RLeftRight );

			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

				agsGS, &RLeftRight,&rDummy, IPSS_RECT1,

				nMainColor,	-1,	1, nULColor, nLRColor, nEdgeCol);

			Rect2GenRect( &rDummy, &rLeftRight );

			DrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, &rLeftRight, LEFTARROW, agsGS);

			//rHScrollBox.Xmin = rLeftRight.Xmax;



			ALM_GetButtonRect(pHandle, rLeftRight, rHBox, RIGHTARROW );

			GenRect2Rect( &rLeftRight, &RLeftRight );

			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

				agsGS, &RLeftRight,&rDummy, IPSS_RECT1,

				nMainColor,	-1,	1, nULColor, nLRColor, nEdgeCol);

			Rect2GenRect( &rDummy, &rLeftRight );

			DrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, &rLeftRight, RIGHTARROW, agsGS);

			//rHScrollBox.Xmax = rLeftRight.Xmin;

		}



		if ( pMem->pOption->nHMultiScroll == 1 ) {

			ALM_GetButtonRect(pHandle, rLeftRight, rHBox, DOUBLELEFTARROW );

			GenRect2Rect( &rLeftRight, &RLeftRight );

			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

				agsGS, &RLeftRight,&rDummy, IPSS_RECT1,

				nMainColor,	-1,	1, nULColor, nLRColor, nEdgeCol);

			Rect2GenRect( &rDummy, &rLeftRight );

			DrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, &rLeftRight, DOUBLELEFTARROW, agsGS);

			//rHScrollBox.Xmin = rLeftRight.Xmax;

			ALM_GetButtonRect(pHandle, rLeftRight, rHBox, DOUBLERIGHTARROW );

			GenRect2Rect( &rLeftRight, &RLeftRight );

			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

				agsGS, &RLeftRight,&rDummy, IPSS_RECT1,

				nMainColor,	-1,	1, nULColor, nLRColor, nEdgeCol);

			Rect2GenRect( &rDummy, &rLeftRight );

			DrawArrowBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, &rLeftRight, DOUBLERIGHTARROW, agsGS);

			//rHScrollBox.Xmax = rLeftRight.Xmin;

		}



		//HScroll Process

		if ( pMem->nLeftColDisp != 1 ) {



			int nColIndex = 0;

			int nLeftColIndex = 0;

	

			for ( nColIndex = 0; nColIndex < 10; nColIndex++ ) {

				if ( nColIndex == 0 || nColIndex == 1 ) {

					if ( pMem->nColDispFlag[nColIndex] == 0 ) {

						nLeftColIndex++;

					}

				} else {

					if ( pMem->nColDispFlag[nColIndex] == 1 ) {

						nLeftColIndex++;

					}

				}



				if ( nLeftColIndex != pMem->nLeftColDisp) {

					if ( nColIndex == 0 ) {

						pMem->nDispOnDtTime = 1;

					} else if ( nColIndex == 1 ) {

						pMem->nDispOffDtTime = 1;

					} else {

						switch( nColIndex ) {

						case 2:

							pMem->nDispConfirmTime = 0;

							break;

						case 3:

							pMem->nDispGroupNo = 0;

							break;

						case 4:

							pMem->nDispClass = 0;

							break;

						case 5:

							pMem->nDispPriority = 0;

							break;

						case 6:

							pMem->nDispCount = 0;

							break;

						case 7:

							pMem->nDispOption1 = 0;

							break;

						case 8:

							pMem->nDispOption2 = 0;

							break;

						case 9:

							pMem->nDispOption3 = 0;

							break;

						}

					}

				} else {

					break;

				}

			}

		}

	}



	/*

	// -----------------------------------------------------------------

	// 罫線の表示位置を計算する

	// -----------------------------------------------------------------

	*/

	nPosCnt = 0;				/* 罫線を引く数をこの変数にカウントする */

	/* ステータス表示 */

	rLine.left = rInside.left;

	rLine.right = (rLine.left + rConf.right - rConf.left < rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll) ? rLine.left + rConf.right - rConf.left :rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll;

	// 2003.05.30 NSV5 *表示するしな制御

	if ( GetAlarmStatus(pHandle) != NO_DISP_ALM_STATUS1 ) {

		nPosx[nPosCnt++] = rLine.right-1; 

	}

	/* 発生日時 */

	if (pMem->nDispOnDtTime == 0) {	/* Ver2.24A 発生日時あり? */

	rLine.left = rLine.right+1;

	rLine.right = (rLine.left + rBox2.right - rBox2.left < rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll) ? rLine.left + rBox2.right - rBox2.left :rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll;

	nPosx[nPosCnt++] = rLine.right-1; 

	}

	/* 解除日時 */

	if (((IsAlmDispOccurrence( pMem )) || (pMem->nDispHistFormat==0)) && (pMem->nDispOffDtTime == 0)) { /* Ver2.24A 復旧日時表示あり? */

		rLine.left = rLine.right+1;

		rLine.right = (rLine.left + rBoxOff.right - rBoxOff.left < rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll) ? rLine.left + rBoxOff.right - rBoxOff.left :rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll ;

		nPosx[nPosCnt++] = rLine.right-1; 

	}

	rLine.left = rLine.right+1;

	/* 確認日時 */

	if(pMem->nDispConfirmTime){

		rLine.left = rLine.right+1;

		rLine.right = (rLine.left + rBoxChk.right - rBoxChk.left < rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll) ? rLine.left + rBoxChk.right - rBoxChk.left :rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll ;

		nPosx[nPosCnt++] = rLine.right-1; 

	}



	if(pMem->nAlarmType != 2 && pMem->nDispGroupNo){

		rLine.left = rLine.right+1;

		rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[0].right - rInfo[0].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[0].right - rInfo[0].left;

		nPosx[nPosCnt++] = rLine.right-1; 

	}

	if(pMem->nAlarmType != 2 && pMem->nDispClass){

		rLine.left = rLine.right+1;

		rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[1].right - rInfo[1].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[1].right - rInfo[1].left;

		nPosx[nPosCnt++] = rLine.right-1; 

	}

	if(pMem->nAlarmType != 2 && pMem->nDispPriority){

		rLine.left = rLine.right+1;

		rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[0].right - rInfo[0].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[0].right - rInfo[0].left;

		nPosx[nPosCnt++] = rLine.right-1; 

	}

	if(pMem->nDispCount){

		rLine.left = rLine.right+1;

		rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[2].right - rInfo[2].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[2].right - rInfo[2].left;

		nPosx[nPosCnt++] = rLine.right-1; 

	}

	if(pMem->nDispOption1){

		rLine.left = rLine.right+1;

		rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[2].right - rInfo[2].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[2].right - rInfo[2].left;

		nPosx[nPosCnt++] = rLine.right-1; 

	}

	if(pMem->nDispOption2){

		rLine.left = rLine.right+1;

		rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[2].right - rInfo[2].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[2].right - rInfo[2].left;

		nPosx[nPosCnt++] = rLine.right-1; 

	}

	if(pMem->nDispOption3){

		rLine.left = rLine.right+1;

		rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[2].right - rInfo[2].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[2].right - rInfo[2].left;

		nPosx[nPosCnt++] = rLine.right-1; 

	}



	if ( hasHScroll(pMem) == 1 ) {

		memcpy( pMem->nLinePosx, nPosx, sizeof( pMem->nLinePosx ) );

	}



#ifdef _WIN32_WCE

	nLineHeight = (pMem->bLineHeight > 0)? pMem->bLineHeight:nCharHeight;

#else

	nLineHeight = (pMem->bLineHeight > 0)? pMem->bLineHeight:nCharHeight;

#endif



	int nCurPos,nCol,nCheckType;



	/* 履歴データ種別確認 */

	if(IsAlmDispHistory( pMem ) && pMem->nDispEvent && (pMem->nDispAlarmH || pMem->nDispAlarmM || pMem->nDispAlarmL)){

		nCheckType = BOTH_TYPE;

	}else{

		nCheckType = 0;

	}



	/*

	// -----------------------------------------------------------------

	// NSV62:アラーム履歴のタイトル行描画 (Fontがﾗｽﾀﾌｫﾝﾄの場合のみ対応)

	// -----------------------------------------------------------------

	*/

	if( pMem->nTitleDisp ){

		DrawAlmTitle( pHandle, lParam, agsGS, &pCaption, nPosx, &rInside, nLenOn, nLenOff, nLenChk );

		rInside.top += nLineHeight;	/* データ用の矩形を１行分減らす */

		nLines -= 1;				/* データ用の行数を１減らす     */

	}



	//todo 4. 2007.10.15 

	/*

	// -----------------------------------------------------------------

	// NSV700M:選択状態により、選択ｱﾗｰﾑ情報を更新する

	// -----------------------------------------------------------------

	*/

	UpdateAlarmMaintenanceInfo(pHandle, wParam, pAlarmData, nAlarmNum, nLines);



	/*

	// -----------------------------------------------------------------

	// アラーム部品内のステータスと文字列を表示する

	// -----------------------------------------------------------------

	*/

	bool bCursolDisp = false;		// todo 5. カーソル描画したかどうかのフラグ

	for( i = 0; i < nLines; i++ ){

		if( pMem->nTop + i >= nAlarmNum ){

			break;

		}

		

		nDispAlarm = pMem->nTop + i;



		rLine.left = rInside.left+1;

		rLine.right = rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll-1;

		rLine.top = rInside.top + i * nLineHeight+1;

		rLine.bottom = rInside.top + (i + 1) * nLineHeight;

		

		// 選択されている位置のカーソルバーを描画する。

		if( pMem->nAlarmType != 2 ){

			if( pMem->nTop + i == pMem->nSelect || pMem->nSelect == ALLSELECT ){

				// todo 5. 選択されているアラーム履歴に設定されているコンテンツを表示する。

				if( pMem->nSelect != ALLSELECT ){

					short nSelectedID = GetSelectedID( pHandle, pAlarmData, nAlarmNum );

					if( IsAlarmHistUseContents( pMem ) && !IsAlmV7AutoContentsChange( wVersion, pparData, nSelectedID ) ){

						WORD ContentsID = 0;

						PANEL_CONTENTS_IF pnlContentsInfo = {0};

						IPSSGetContentsInfo( pHandle, IPSSGetWindowPage( pHandle ), &pnlContentsInfo );

						

						IPSSSetNumrData( pHandle, &pnlContentsInfo.addrContents, &pMem->numrContents, TYPE_NON );

						// todo 6. コンテンツ制御アドレスのモニタ値が有効でない場合は、再度描画を行わせる

						if( IPSSIsNumrValid(&pMem->numrContents) == 0 ){

							pMem->bCursolReDraw = true;

						} else {

							// コンテンツ制御アドレスのモニタ値が有効となったため、値を取得し、変化を確認する

							IPSSIsNumrData( &pMem->numrContents, (void*)&ContentsID );

						

							// 性能劣化を防ぐため、設定値が違う場合のみセット

							if( ContentsID != pparData->pItemV700[nSelectedID].wContents ){

								IPSSSetMemData( pHandle, &pnlContentsInfo.addrContents, 

									&pparData->pItemV700[nSelectedID].wContents, 1, 0, CHECK_CHANNEL, false );

							}

						}

					}

				}else{

					// NOP

				}

				

				RECT rLine1;			// 00.11.27 K.Konomi サイズ補正

				rLine1 = rLine;

				rLine1.left++;

				rLine1.top++;
//================================================================
// [NSV3 Porting] <common changes regarding border issues>
//================================================================
 #ifndef _LINUX
				rLine1.bottom++;
 #endif/*_LINUX*/
				IPSSDrawBox(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

								agsGS, &rLine1,

							   &rDummy, IPSS_RECT1, pMem->nBarColor,-1,

								-1, nULColor, nLRColor, -1);

				

				// カーソルを描画したかどうかを保持

				bCursolDisp = true;

			}

		}

		rLine.right = (rLine.left + rConf.right - rConf.left < rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll) ? rLine.left + rConf.right - rConf.left :rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll;

		rLine.top -= 1;

		rLine.bottom += 1;

		nCurPos = pAlarmData[nDispAlarm].nIndex;	

		if( IsAlmDispOccurrence( pMem ) ){			// 発生中アラーム表示

			memcpy( &pItem,&pparData->pItem[nCurPos],sizeof(PANEL_ALARM_ITEM_RUN)); 

			bDisp = pItem.nConfirmed;

			// 2003.05.30 NSV5 ｱﾗｰﾑｲﾍﾞﾝﾄ設定の表示色を使う場合、発生/解除で文字色を変える

			if(pMem->nFontColorType) {

				if ( GetAlarmReleaseStatus(pHandle,0, 0, nCurPos, pAlarmData) == 1 ) {

					pCaption.font.bFontColor = (BYTE)pparData->pItemV5[nCurPos].wCancelColor;

				} else {

					pCaption.font.bFontColor = (BYTE)pparData->pItem[nCurPos].wColor;

				}

			}

		} else if(IsAlmDispHistory( pMem )) {		// 履歴のとき

			if ( IsSameLineDispNow(pMem) == 1 ) {	// 同一行表示

				memcpy( &pItem,&pparData->pItem[nCurPos],sizeof(PANEL_ALARM_ITEM_RUN)); 

				bDisp = pItem.nConfirmed;

				// 2003.05.30 NSV5 ｱﾗｰﾑｲﾍﾞﾝﾄ設定の表示色を使う場合、発生/解除で文字色を変える

				if(pMem->nFontColorType) {

					if ( GetAlarmReleaseStatus(pHandle,0, 0, nCurPos, pAlarmData) == 1 ) {

						pCaption.font.bFontColor = (BYTE)pparData->pItemV5[nCurPos].wCancelColor;

					} else {

						pCaption.font.bFontColor = (BYTE)pparData->pItem[nCurPos].wColor;

					}

				}

			} else {

				if(nCheckType){		// 両方の表示の時

					if(nCurPos >= MAX_ALARMSIZE){

						nCurPos -= MAX_ALARMSIZE;

						nd = 0;

					} else {

						nd = 1;

					}

				} 

				memcpy( &padData,&pparData->pData[nd][nCurPos],sizeof(PANEL_ALARM_DATA)); 

				bDisp = padData.nConfirmed;

				// 2003.05.30 NSV5 ｱﾗｰﾑｲﾍﾞﾝﾄ設定の表示色を使う場合、発生/解除で文字色を変える

				if(pMem->nFontColorType) {

					if ( GetAlarmReleaseStatus(pHandle, nDispAlarm, nd, nCurPos, pAlarmData) == 1 ) {

						pCaption.font.bFontColor = (BYTE)pparData->pItemV5[pparData->pData[nd][nCurPos].wID].wCancelColor;

					} else {

						pCaption.font.bFontColor = (BYTE)pparData->pItem[pparData->pData[nd][nCurPos].wID].wColor;

					}

				}

			}

		}else if(pMem->nAlarmType == 2){

			if(pMem->pCsvAlarm == NULL) break;

			bDisp = pMem->pCsvAlarm[nDispAlarm].nConfirmed;

		}



		/*

		// 発生時間の表示 ----------------------------

		*/

		nDispDate = pMem->nDispDate;

		nCol = bDisp;

		rConfBox = rLine;

		rConfBox.top++;

		rConfBox.right--;
//================================================================
// [NSV3 Porting] <common changes regarding border issues>
//================================================================
#ifdef _LINUX
		rConfBox.bottom--;
#endif/*_LINUX*/

		rLine.left = rConfBox.right+1;

		rLine.right = (rLine.left + rBox2.right - rBox2.left < rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll) ? rLine.left + rBox2.right - rBox2.left :rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll;



#ifdef FILETIME_VERSTION

		FILETIME ftLocal;

		FILETIME fTemp;

		if( IsAlmDispOccurrence( pMem ) )

			memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeOn,sizeof(FILETIME));			

		else if( IsAlmDispHistory( pMem )){

			//2007-03-19

			if ( IsSameLineDispNow(pMem) == 1 ) {

				memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeOn,sizeof(FILETIME));

			} else {

				if(pMem->nDispHistFormat && pAlarmData[nDispAlarm].bOff)

					memcpy( &fTemp,	&pparData->pData[nd][nCurPos].fTimeOff,sizeof(FILETIME));			

				else

					memcpy( &fTemp,	&pparData->pData[nd][nCurPos].fTimeOn,sizeof(FILETIME));			

				}

			} else if( pMem->nAlarmType == 2 ) {

				memcpy( &fTemp,	&pMem->pCsvAlarm[nDispAlarm].fTimeOn,sizeof(FILETIME));			

			}

			FileTimeToLocalFileTime( &fTemp, &ftLocal );



			FileTimeToSystemTime( &ftLocal, &stTime ); 

#else

			time_t fTemp;

		if( IsAlmDispOccurrence( pMem ) )

				memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeOn,sizeof(time_t));			

		else if( IsAlmDispHistory( pMem )){

			if ( IsSameLineDispNow(pMem) == 1 ) {

				memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeOn,sizeof(time_t));

			} else {

				if(pMem->nDispHistFormat && pAlarmData[nDispAlarm].bOff)

					memcpy( &fTemp,	&pparData->pData[nd][nCurPos].fTimeOff,sizeof(time_t));			

				else

					memcpy( &fTemp,	&pparData->pData[nd][nCurPos].fTimeOn,sizeof(time_t));			

			}

		} else if( pMem->nAlarmType == 2 ) {

			memcpy( &fTemp,	&pMem->pCsvAlarm[nDispAlarm].fTimeOn,sizeof(time_t));			

		}

		IPSSTimeToSystemTime( &fTemp, &stTime ); 

#endif

		if(nDispDate){

			LoadString( hInst, IDS_DATE0+pMem->wDateFormat[wLangNum],szBuffer2, 100 );

// 日付・時間フォーマットの仕様変更に対応

			if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle)){

				IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetDateDispFormat(pHandle, pMem->wDateFormat[wLangNum]), szBuffer1[0], 100 );

			}else{

				IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[0], 100 );

			}

		} else {

			szBuffer1[0][0]=0;

		}

		LoadString( hInst, IDS_TIME0+pMem->wTimeFormat[wLangNum],szBuffer2, 100 );

		if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle)){

			IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetTimeDispFormat(pHandle, pMem->wTimeFormat[wLangNum]), szBuffer1[1], 100 );

		}else{

			IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[1], 100 );

		}

#ifdef _LINUX

		/// 2007.07.06 [NSV700] アラームイベント表示部品の処理を移植(システム言語が英語のとき漢字が文字化けする)

		/* APT20-218 全ての文字列はMultiByte変換しないで_tcscpy or _tcsrcatする 2002.03.06 T.Shimizu(S) */

		/* APT20-238 メッセージはMultiByte変換しないで_tcscatする 2002.02.06 T.Shimizu(S) */

		_stprintf( szSpace, (" ") );

		if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

			_tcscpy( szString2, szSpace );

			_tcscat( szString2, szBuffer1[0] );

			_tcscat( szString2, szSpace );

			_tcscat( szString2, szBuffer1[1] );

			_tcscat( szString2, szSpace );

			_tcscat( szString2, szSpace );

		}

		else {							// Ver2.24A 表示をつめる

			if (pMem->nDispDate) {

				_tcscpy( szString2, szBuffer1[0] );

				_tcscat( szString2, szSpace );

				_tcscat( szString2, szBuffer1[1] );

			}

			else {

				_tcscpy( szString2, szBuffer1[0] );

				_tcscat( szString2, szBuffer1[1] );

			}

		}

#else /* LINUX */

		_stprintf(szString2,szString1,szBuffer1[0],szBuffer1[1]);

#endif /*LINUX*/

		if (pMem->nDispOnDtTime == 0) {						/* Ver2.24A 発生日時あり? */

			// todo 3. 

			IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

								agsGS, &rLine,	&pCaption,

								szString2,&pMem->nFontNum[wLangNum], nMainColor );

			rLine.left = rLine.right+1;

			if( pMem->nDateOption ){ nDispDate = 0; }	/* NSV62:日付表示済み */

		}



		/*

		// 解除時間の表示 ----------------------------

		*/

		if ((( IsAlmDispOccurrence( pMem ) ) || (pMem->nDispHistFormat==0)) && (pMem->nDispOffDtTime == 0)) {

			rLine.right = (rLine.left + rBoxOff.right - rBoxOff.left < rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll) ? rLine.left + rBoxOff.right - rBoxOff.left :rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll ;

		}

		bDisp = FALSE;

		bAlarmOff = FALSE;

#ifdef FILETIME_VERSTION

		if( IsAlmDispOccurrence( pMem ) ){

			if( pparData->pItem[nCurPos].fTimeOff.dwLowDateTime != 0 ){

				memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeOff,sizeof(FILETIME));

				bDisp = TRUE;

				bAlarmOff = TRUE;

			}

		} else if( IsAlmDispHistory( pMem )){

			if ( IsSameLineDispNow(pMem) == 1 ) {

				if( pparData->pItem[nCurPos].fTimeOff.dwLowDateTime != 0 ){

					memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeOff,sizeof(FILETIME));

					bDisp = TRUE;

					bAlarmOff = TRUE;

				}

			} else {

				if( pparData->pData[nd][nCurPos].fTimeOff.dwLowDateTime != 0 ){

					memcpy( &fTemp,	&pparData->pData[nd][nCurPos].fTimeOff,sizeof(FILETIME));			

					bDisp = TRUE;

					bAlarmOff = TRUE;

				}

				if(pMem->nDispHistFormat==1) bDisp = FALSE;		// 発生・解除を別の行

			}

		} else if( pMem->nAlarmType == 2 ){

			if( pMem->pCsvAlarm[nDispAlarm].fTimeOff.dwLowDateTime != 0 ){

				memcpy( &fTemp,	&pMem->pCsvAlarm[nDispAlarm].fTimeOff,sizeof(FILETIME));			

				bDisp = TRUE;

				bAlarmOff = TRUE;

			}

		}

#else

		if( IsAlmDispOccurrence( pMem ) ){

			if( pparData->pItem[nCurPos].fTimeOff != 0 ){

				memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeOff,sizeof(time_t));

				bDisp = TRUE;

				bAlarmOff = TRUE;

			}

		} else if( IsAlmDispHistory( pMem )){

			if ( IsSameLineDispNow(pMem) == 1 ) {

				if( pparData->pItem[nCurPos].fTimeOff != 0 ){

					memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeOff,sizeof(time_t));

					bDisp = TRUE;

					bAlarmOff = TRUE;

				}

			} else {

				if( pparData->pData[nd][nCurPos].fTimeOff != 0 ){

					memcpy( &fTemp,	&pparData->pData[nd][nCurPos].fTimeOff,sizeof(time_t));			

					bDisp = TRUE;

					bAlarmOff = TRUE;

				}

				if(pMem->nDispHistFormat==1){

					bDisp = FALSE;		// 発生・解除を別の行

					if(!pAlarmData[nDispAlarm].bOff)

						bAlarmOff = FALSE;

				}

			}

		} else if( pMem->nAlarmType == 2 ){

			if( pMem->pCsvAlarm[nDispAlarm].fTimeOff != 0 ){

				memcpy( &fTemp,	&pMem->pCsvAlarm[nDispAlarm].fTimeOff,sizeof(time_t));			

				bDisp = TRUE;

				bAlarmOff = TRUE;

			}

		}

#endif

		// Ver2.24A  解除時間を表示しないがチェックされている場合

		if (pMem->nDispOffDtTime == 1) {

			bDisp = FALSE;

		}



		if(bDisp){

#ifdef FILETIME_VERSTION

			FileTimeToLocalFileTime( &fTemp, &ftLocal );

			FileTimeToSystemTime( &ftLocal, &stTime ); 

#else

			IPSSTimeToSystemTime( &fTemp, &stTime ); 

#endif

			if(nDispDate){

				LoadString( hInst, IDS_DATE0+pMem->wDateFormat[wLangNum],szBuffer2, 100 );

				if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){

					IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetDateDispFormat(pHandle, pMem->wDateFormat[wLangNum]), szBuffer1[0], 100 );

				}else{

					IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[0], 100 );

				}

			} else {

				szBuffer1[0][0]=0;

			}

			LoadString( hInst, IDS_TIME0+pMem->wTimeFormat[wLangNum],szBuffer2, 100 );

			if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){

				IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetTimeDispFormat(pHandle, pMem->wTimeFormat[wLangNum]), szBuffer1[1], 100 );

			}else{

				IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[1], 100 );

			}

#ifdef _LINUX

			/// 2007.07.06 [NSV700] アラームイベント表示部品の処理を移植(システム言語が英語のとき漢字が文字化けする)

			/* APT20-218 全ての文字列はMultiByte変換しないで_tcscpy or _tcsrcatする 2002.03.06 T.Shimizu(S) */

			/* APT20-238 メッセージはMultiByte変換しないで_tcscatする 2002.02.06 T.Shimizu(S) */

			if( pMem->nDispDate && pMem->nDateOption && nDispDate==0 ){

				if( pMem->nOptDisp==0 ){

					if( pMem->nDispDate ){

						_tcscpy( szStringOff, szSpace );

						_tcscat( szStringOff, szBuffer1[1] );

						_tcscat( szStringOff, szSpace );

					}else{

						_tcscpy( szStringOff, szSpace );

						_tcscat( szStringOff, szSpace );

						_tcscat( szStringOff, szBuffer1[1] );

						_tcscat( szStringOff, szSpace );

						_tcscat( szStringOff, szSpace );

					}

				}else{

					_tcscpy( szStringOff, szBuffer1[1] );

				}

			}else{

				/// 2007.07.06 [NSV700] アラームイベント表示部品の処理を移植(システム言語が英語のとき漢字が文字化けする)

				/* APT20-218 全ての文字列はMultiByte変換しないで_tcscpy or _tcsrcatする 2002.03.06 T.Shimizu(S) */

				/* APT20-238 メッセージはMultiByte変換しないで_tcscatする 2002.02.06 T.Shimizu(S) */

				_stprintf( szSpace, (" ") );

				if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

					_tcscpy( szStringOff, szSpace );

					_tcscat( szStringOff, szBuffer1[0] );

					_tcscat( szStringOff, szSpace );

					_tcscat( szStringOff, szBuffer1[1] );

					_tcscat( szStringOff, szSpace );

					_tcscat( szStringOff, szSpace );

				}

				else {							// Ver2.24A 表示をつめる

					if (pMem->nDispDate) {

						_tcscpy( szStringOff, szBuffer1[0] );

						_tcscat( szStringOff, szSpace );

						_tcscat( szStringOff, szBuffer1[1] );

					}

					else {

						_tcscpy( szStringOff, szBuffer1[0] );

						_tcscat( szStringOff, szBuffer1[1] );

					}

				}

			}

#endif /* LINUX */

			// todo 3. 

			IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

					agsGS, &rLine,	&pCaption,

					szStringOff,&pMem->nFontNum[wLangNum], nMainColor);

			if( pMem->nDateOption ){ nDispDate = 0; }	/* NSV62:日付表示済み */

		}



		/*

		// ステータス（一番左の矩形部）の表示 ----------------------------

		// 2003.05.30 NSV5 以下の条件では、表示しない。

		// 1.ｱﾗｰﾑｲﾍﾞﾝﾄ設定の表示色/ﾌｫﾝﾄで表示する且つ、確認ｱｲｺﾝ表示⇒なし

		// 2.ｱﾗｰﾑｲﾍﾞﾝﾄ設定の表示色/ﾌｫﾝﾄで表示する且つ、確認ｱｲｺﾝ表示あり⇒*かSPのみ表示

		// 3.上記以外表示する

		*/

		int	nDispStatus=GetAlarmStatus(pHandle);

		

		if(bAlarmOff) nCol += 2;		/* 解除 */

		if( nDispStatus==DISP_ALM_STATUS ) {

			IPSSDrawBox(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

							agsGS, &rConfBox,

						   &rDummy, IPSS_RECT1, pMem->bStatusCol[nCol],-1,

							0, 0, 0, -1);			// 00.10.24 K.Konomi frame size -1 -> 0

		}



		if( (nDispStatus==NO_DISP_ALM_STATUS2) || (nDispStatus==DISP_ALM_STATUS)) {

			if(nCol % 2){	/* 確認済み */

				short nAttrH = pCaption.nCaptionAttrH;

				pCaption.nCaptionAttrH = GS_TEXT_POSITION_CENTER;	/* ｽﾃｰﾀｽは中央寄せ */

#ifdef _LINUX

				WCHAR szWide[128+1];

				MultiByteToWideChar( CP_ACP, 0, (LPSTR)"*", 3, szWide, sizeof(szWide) );

				// todo 3. 

				IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

							agsGS, &rConfBox,(IPSS_CAPTION *)&pCaption,

							szWide,&pMem->nFontNum[wLangNum], nMainColor );

#else /* _LINUX */

				// todo 3. 

				IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

							agsGS, &rConfBox,(IPSS_CAPTION *)&pCaption,

							TEXT("*"),&pMem->nFontNum[wLangNum], nMainColor );

#endif /* _LINUX */

				pCaption.nCaptionAttrH = nAttrH;	/* 横位置を戻す */

			}

		}



		// 発生・解除を別の行(復旧日時欄なし)またはVer2.24Aの復旧日時表示なし

		if (((pMem->nAlarmType == 1) && (pMem->nDispHistFormat==1)) || (pMem->nDispOffDtTime == 1)) {

			;

		}

		else {

			rLine.left = rLine.right+1;	// 表示したので表示位置を次列に進める

		}



		/*

		// 確認時間の表示 ----------------------------

		*/

		if(pMem->nDispConfirmTime){

			rLine.right = (rLine.left + rBoxChk.right - rBoxChk.left < rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll) ? rLine.left + rBoxChk.right - rBoxChk.left :rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll ;

			bDisp = FALSE;

#ifdef FILETIME_VERSTION

			if( IsAlmDispOccurrence( pMem ) ){

				if( pparData->pItem[nCurPos].fTimeConfirm.dwLowDateTime != 0 ){

					memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeConfirm,sizeof(FILETIME));

					bDisp = TRUE;

				}

			} else if(IsAlmDispHistory( pMem )){

				if ( IsSameLineDispNow(pMem) == 1 ) {

					if( pparData->pItem[nCurPos].fTimeConfirm.dwLowDateTime != 0 ){

						memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeConfirm,sizeof(FILETIME));

						bDisp = TRUE;

					}

				} else {

					if( pparData->pData[nd][nCurPos].fTimeConfirm.dwLowDateTime != 0 ){

						memcpy( &fTemp,	&pparData->pData[nd][nCurPos].fTimeConfirm,sizeof(FILETIME));			

						bDisp = TRUE;

					}

				}

			} else if(pMem->nAlarmType == 2){

				if( pMem->pCsvAlarm[nDispAlarm].fTimeConfirm.dwLowDateTime != 0 ){

					memcpy( &fTemp,	&pMem->pCsvAlarm[nDispAlarm].fTimeConfirm,sizeof(FILETIME));			

					bDisp = TRUE;

				}

			}

#else

			if( IsAlmDispOccurrence( pMem ) ){

				if( pparData->pItem[nCurPos].fTimeConfirm != 0 ){

					memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeConfirm,sizeof(time_t));

					bDisp = TRUE;

				}

			} else if(IsAlmDispHistory( pMem )){

				if ( IsSameLineDispNow(pMem) == 1 ) {

					if( pparData->pItem[nCurPos].fTimeConfirm != 0 ){

						memcpy( &fTemp,	&pparData->pItem[nCurPos].fTimeConfirm,sizeof(time_t));

						bDisp = TRUE;

					}

				} else {

					if( pparData->pData[nd][nCurPos].fTimeConfirm != 0 ){

						memcpy( &fTemp,	&pparData->pData[nd][nCurPos].fTimeConfirm,sizeof(time_t));			

						bDisp = TRUE;

					}

				}

			} else if(pMem->nAlarmType == 2){

				if( pMem->pCsvAlarm[nDispAlarm].fTimeConfirm != 0 ){

					memcpy( &fTemp,	&pMem->pCsvAlarm[nDispAlarm].fTimeConfirm,sizeof(time_t));			

					bDisp = TRUE;

				}

			}

#endif

			if(bDisp){

#ifdef FILETIME_VERSTION

				FileTimeToLocalFileTime( &fTemp, &ftLocal );

				FileTimeToSystemTime( &ftLocal, &stTime ); 

#else

				IPSSTimeToSystemTime( &fTemp, &stTime ); 

#endif

				if(pMem->nDispDate){

					LoadString( hInst, IDS_DATE0+pMem->wDateFormat[wLangNum],szBuffer2, 100 );

					if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){

						IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetDateDispFormat(pHandle, pMem->wDateFormat[wLangNum]), szBuffer1[0], 100 );

					}else{

						IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[0], 100 );

					}

				} else {

					szBuffer1[0][0]=0;

				}

				LoadString( hInst, IDS_TIME0+pMem->wTimeFormat[wLangNum],szBuffer2, 100 );

				if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){

					IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, IPSSGetTimeDispFormat(pHandle, pMem->wTimeFormat[wLangNum]), szBuffer1[1], 100 );

				}else{

					IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, 0, &stTime, szBuffer2, szBuffer1[1], 100 );

				}

#ifdef _LINUX

				/// 2007.07.06 [NSV700] アラームイベント表示部品の処理を移植(システム言語が英語のとき漢字が文字化けする)

				/* APT20-218 全ての文字列はMultiByte変換しないで_tcscpy or _tcsrcatする 2002.03.06 T.Shimizu(S) */

				/* APT20-238 メッセージはMultiByte変換しないで_tcscatする 2002.02.06 T.Shimizu(S) */

				if( pMem->nDispDate && pMem->nDateOption && nDispDate==0 ){

					if( pMem->nOptDisp==0 ){

						if( pMem->nDispDate ){

							_tcscpy( szStringChk, szSpace );

							_tcscat( szStringChk, szBuffer1[1] );

							_tcscat( szStringChk, szSpace );

						}else{

							_tcscpy( szStringChk, szSpace );

							_tcscat( szStringChk, szSpace );

							_tcscat( szStringChk, szBuffer1[1] );

							_tcscat( szStringChk, szSpace );

							_tcscat( szStringChk, szSpace );

						}

					}else{

						_tcscpy( szStringChk, szBuffer1[1] );

					}

				}else{

					_stprintf( szSpace, (" ") );

					if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

						_tcscpy( szStringChk, szSpace );

						_tcscat( szStringChk, szBuffer1[0] );

						_tcscat( szStringChk, szSpace );

						_tcscat( szStringChk, szBuffer1[1] );

						_tcscat( szStringChk, szSpace );

						_tcscat( szStringChk, szSpace );

					}

					else {							// Ver2.24A 表示をつめる

						if (pMem->nDispDate) {

							_tcscpy( szStringChk, szBuffer1[0] );

							_tcscat( szStringChk, szSpace );

							_tcscat( szStringChk, szBuffer1[1] );

						}

						else {

							_tcscpy( szStringChk, szBuffer1[0] );

							_tcscat( szStringChk, szBuffer1[1] );

						}

					}

				}

#else // _LINUX

				if( pMem->nDispDate && pMem->nDateOption && nDispDate==0 ){

					_stprintf(szStringChk,szTimeForm,szBuffer1[1]);

				}else{

					_stprintf(szStringChk,szString1,szBuffer1[0],szBuffer1[1]);

				}

#endif // _LINUX

				// todo 3.

				IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

						agsGS, &rLine,	&pCaption,

						szStringChk,&pMem->nFontNum[wLangNum], nMainColor );

			}

			rLine.left = rLine.right+1;

		}



		if( pMem->nAlarmType != 2){

			/*

			// グループ番号の表示 ----------------------------

			*/

			if(pMem->nDispGroupNo){

				if( IsAlmDispOccurrence( pMem ) ) {

					nDat = pparData->pItem[nCurPos].nGroup;

				}

				else if (IsAlmDispHistory( pMem )) {

					if ( IsSameLineDispNow(pMem) == 1 ) {

						nDat = pparData->pItem[nCurPos].nGroup;

					} else {

						nDat = pparData->pItem[pparData->pData[nd][nCurPos].wID].nGroup;

					}

				}else{

					nDat = pparData->pItem[pparData->pData[nd][nCurPos].wID].nGroup;

				}

				if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

					_stprintf(szWk,(" %4d "),nDat);

				}

				else {							// Ver2.24A 表示をつめる

					_stprintf(szWk,("%4d"),nDat);

				}

				rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[0].right - rInfo[0].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[0].right - rInfo[0].left;

				// todo 3.

				IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

							agsGS, &rLine,	&pCaption,

							szWk,&pMem->nFontNum[wLangNum], nMainColor );

				rLine.left = rLine.right+1;

			}

			/*

			// 表示種別の表示 ----------------------------

			*/

			if(pMem->nDispClass){

				if( IsAlmDispOccurrence( pMem ) ) {

					nDat = pparData->pItem[nCurPos].nClass;

				} else if (IsAlmDispHistory( pMem )) {

					if ( IsSameLineDispNow(pMem) == 1 ) {

						nDat = pparData->pItem[nCurPos].nClass;

					} else {

						nDat = pparData->pItem[pparData->pData[nd][nCurPos].wID].nClass;

					}

				} else {

					nDat = pparData->pItem[pparData->pData[nd][nCurPos].wID].nClass;

				}

				if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

					switch(nDat){

					case 0:

						_stprintf(szWk,(" H "));

						break;

					case 1:

						_stprintf(szWk,(" M "));

						break;

					case 2:

						_stprintf(szWk,(" L "));

						break;

					case 3:

						_stprintf(szWk,(" E "));

						break;

					default:

						_stprintf(szWk,(""));

						break;

					}

				}

				else {							// Ver2.24A 表示をつめる

					switch(nDat){

					case 0:

						_stprintf(szWk,("H"));

						break;

					case 1:

						_stprintf(szWk,("M"));

						break;

					case 2:

						_stprintf(szWk,("L"));

						break;

					case 3:

						_stprintf(szWk,("E"));

						break;

					default:

						szWk[0] = ('\0');

						break;

					}

				}

				rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[1].right - rInfo[1].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[1].right - rInfo[1].left;

				// todo 3.

				IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

							agsGS, &rLine,	&pCaption,

							szWk,&pMem->nFontNum[wLangNum], nMainColor );

				rLine.left = rLine.right+1;

			}

			/*

			// 優先度の表示 ----------------------------

			*/

			if(pMem->nDispPriority){

				if( IsAlmDispOccurrence( pMem ) ) {

					nDat = pparData->pItem[nCurPos].wPriority;

				} else if (IsAlmDispHistory( pMem )) {

					if ( IsSameLineDispNow(pMem) == 1 ) {

						nDat = pparData->pItem[nCurPos].wPriority;

					} else {

						nDat = pparData->pItem[pparData->pData[nd][nCurPos].wID].wPriority;

					}

				} else {

					nDat = pparData->pItem[pparData->pData[nd][nCurPos].wID].wPriority;

				}

				if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

					_stprintf(szWk,(" %4d "),nDat);

				}

				else {							/* Ver2.24A 表示をつめる */

					_stprintf(szWk,("%4d"),nDat);

				}

				rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[0].right - rInfo[0].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[0].right - rInfo[0].left;

				// todo 3.

				IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

							agsGS, &rLine,	&pCaption,

							szWk,&pMem->nFontNum[wLangNum], nMainColor );

				rLine.left = rLine.right+1;

			}

		}

		/*

		// 発生回数の表示 ----------------------------

		*/

		if(pMem->nDispCount){

			if( IsAlmDispOccurrence( pMem ) ) {

				nDat = pparData->pItem[nCurPos].ulOnCnt;

			} else if(IsAlmDispHistory( pMem )) {

				if ( IsSameLineDispNow(pMem) == 1 ) {

					nDat = pparData->pItem[nCurPos].ulOnCnt;

				} else {

					nDat = pparData->pData[nd][nCurPos].ulOnCnt;

				}

			}else if(pMem->nAlarmType == 2) {

				nDat = pMem->pCsvAlarm[nDispAlarm].ulOnCnt;

			}

			if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

				_stprintf(szWk,(" %5d "),nDat);

			}

			else {							// Ver2.24A 表示をつめる

				_stprintf(szWk,("%5d"),nDat);

			}

			rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[2].right - rInfo[2].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[2].right - rInfo[2].left;

			// todo 3.

			IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

						agsGS, &rLine,	&pCaption,

						szWk,&pMem->nFontNum[wLangNum], nMainColor );

			rLine.left = rLine.right+1;

		}

		/*

		// 付属情報の表示 ----------------------------

		*/

		for(j=0;j<3;j++){

			switch(j){

			case 0:

				if(!pMem->nDispOption1) continue;

				break;

			case 1:

				if(!pMem->nDispOption2) continue;

				break;

			case 2:

				if(!pMem->nDispOption3) continue;

				break;

			}

			if( IsAlmDispOccurrence( pMem ) ) {

				nDat = pparData->pItem[nCurPos].dOpt[j].data.sData;

			}

			else if( IsAlmDispHistory( pMem )) {

				if ( IsSameLineDispNow(pMem) == 1 ) {

					nDat = pparData->pItem[nCurPos].dOpt[j].data.sData;

				} else {

					nDat = pparData->pData[nd][nCurPos].dOpt[j].data.sData;

				}

			}

			else if(pMem->nAlarmType == 2) {

				nDat = pMem->pCsvAlarm[nDispAlarm].dOpt[j].data.sData;

			}



			short sNum = (short)nDat;

			short sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_ALARMOPT, CNVTYPE_BCD2BIN, &sNum);

			nDat = sNum;

			if(sRet == 0){

				if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

					_stprintf(szWk,(" ##### "),nDat);

				}

				else {							// Ver2.24A 表示をつめる

					_stprintf(szWk,("#####"),nDat);

				}

			}else{

				if (pMem->nOptDisp == 0) {		// Ver2.24A 表示をつめない

					_stprintf(szWk,(" %5d "),nDat);

				}

				else {							// Ver2.24A 表示をつめる

					_stprintf(szWk,("%5d"),nDat);

				}

			}

			rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll < rLine.left + rInfo[2].right - rInfo[2].left ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left + rInfo[2].right - rInfo[2].left;

			// todo 3.

			IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

						agsGS, &rLine,	&pCaption,

						szWk,&pMem->nFontNum[wLangNum], nMainColor );

			rLine.left = rLine.right+1;

		}

		rLine.right = (rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll > 0 ) ? rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll : rLine.left;

	

		/*

		// アラームメッセージの表示 ----------------------------

		*/

		if( IsAlmDispOccurrence( pMem ) ) {

			IPSSGetAlarmString( pHandle, nCurPos, wLangNum, szMessage );

		} else if( IsAlmDispHistory( pMem )) {

			if ( IsSameLineDispNow(pMem) == 1 ) {

				IPSSGetAlarmString( pHandle, nCurPos, wLangNum, szMessage );

			} else {

				IPSSGetAlarmString( pHandle, pparData->pData[nd][nCurPos].wID, wLangNum, szMessage );

			}

		} else if( pMem->nAlarmType == 2) {

			_tcscpy( szMessage, pMem->pCsvAlarm[nDispAlarm].szMessage);

		}

		// todo 3.

		IPSSDrawCaptionEx(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

					agsGS, &rLine,	&pCaption,

					szMessage,&pMem->nFontNum[wLangNum], nMainColor );



		/* NSV62:ﾒｯｾｰｼﾞ表示領域の左端座標を保存 */

		if( pMem->nAlarmFull && (rLine.left < rLine.right) ){

			pMem->nMessagePosX = (short)rLine.left;

		}

	}



	/*

	// -----------------------------------------------------------------

	// 罫線を表示する

	// -----------------------------------------------------------------

	*/

	if(pMem->nDispGrid){

		/* NSV62:タイトル行を描画していたら罫線用に矩形サイズと行数を戻す */

		if( pMem->nTitleDisp ){

			rInside.top -= nLineHeight;

			nLines += 1;

		}



		pen_color(agsGS,pMem->bGridColor);

		for(i=0;i<nPosCnt;i++){

			if(nPosx[i] >=rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll) break;

			move_to(agsGS,(short)nPosx[i],(short)rInside.top);

			line_to(agsGS,(short)nPosx[i],(short)(rInside.top+nLines* nLineHeight));

		}

		for( i = 0; i < nLines; i++ ){

			move_to(agsGS,(short)rInside.left+1,(short)(rInside.top+(i + 1) * nLineHeight));

			line_to(agsGS,(short)(rInside.right - pMem->nScrollBarWidth*pMem->nDispScroll),(short)(rInside.top+(i + 1) * nLineHeight));

		}

	}



	/*

	// -----------------------------------------------------------------

	// 縦スクロールバーを表示する

	// -----------------------------------------------------------------

	*/

	if( pMem->nDispScroll && rScrollBox.Ymin+4 < rScrollBox.Ymax && nLines < nAlarmNum && nAlarmNum != 0){

		short nLen = 0;

		RECT r = {0};

		RECT rOut = {0},rIn = {0};

		rOut.left   = (short)rScrollBox.Xmin;

		rOut.top    = (short)rScrollBox.Ymin;

		rOut.right  = (short)rScrollBox.Xmax;

		rOut.bottom = (short)rScrollBox.Ymax;

		IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rOut, &rIn, IPSS_RECT1, BackCol1, -1, 1, nLRColor, nULColor, -1);

		rScrollBox.Xmin +=1 ;

		rScrollBox.Xmax -=1 ;

		rScrollBox.Ymax -= 2;

		rScrollBox.Ymin += 2;

		rScrollBox.Xmin++;

		nLen = rScrollBox.Ymax-rScrollBox.Ymin;

		rScrollBox.Ymin += (nLen*pMem->nTop/nAlarmNum);

		nLen = nLen*nLines/nAlarmNum;

		if ( nLen < 4 ) nLen = 4;							/* 高さ補正 2000.12.15 */

		if(rScrollBox.Ymax > rScrollBox.Ymin+nLen)

			rScrollBox.Ymax = rScrollBox.Ymin+nLen;

		else if(rScrollBox.Ymin+4 >= rScrollBox.Ymax)

			rScrollBox.Ymin = rScrollBox.Ymax-4;

		GenRect2Rect(&rScrollBox,&r);

		IPSSDrawBox(  pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,

						agsGS, &r,

					   &rDummy, IPSS_RECT1, nMainColor,-1,

						1, nULColor, nLRColor, -1);

	}



	// todo 5. アラームの履歴が０になっていないか確認する。(SB32でのアラーム削除対応)

	// 確認して条件があっていれば未発生のコンテンツを表示するようにする。

	if( pMem->nLastAlarmNum != nAlarmNum && nAlarmNum == 0 ){

		SetUnSelectContents( pHandle, pMem );

	}

	

	// 0になっているか確認するため、前回のアラーム総数を保持

	pMem->nLastAlarmNum = nAlarmNum;	

	

	// todo 5. カーソルを描画せず、選択位置がアラーム総数より多い場合カーソルを先頭へ

	if( !bCursolDisp && nLines > 0 && nAlarmNum != 0 ){

		if( pMem->nSelect != ALLSELECT && pMem->nSelect != ALLCANCEL ){

			short nSelectedID = GetSelectedID( pHandle, pAlarmData, nAlarmNum );

			if( IsAlarmHistUseContents( pMem ) && !IsAlmV7AutoContentsChange( wVersion, pparData, nSelectedID ) ){

				pMem->nSelect = 0;

				pMem->bCursolReDraw = true;

			}

		}else if( pMem->bCursolInitial ){

			// アラームがあるのにカーソルが描画されない場合、先頭に設定する

			if( IsAlarmHistUseContents( pMem ) ){

				pMem->nSelect = 0;

				pMem->bCursolReDraw = true;

			}

		}

		pMem->bCursolInitial = false;

		

	// アラーム履歴がない場合の初回描画時、コンテンツは未発生を表示する

	}else if( !bCursolDisp && pMem->bCursolInitial ){

		if( IsAlarmHistUseContents( pMem ) ){

			SetUnSelectContents( pHandle, pMem );

		}

		pMem->bCursolInitial = false;

	}

	

#ifdef _LINUX

	// lock-unlockは部品単位で行う 2000.07.05

	RECT rFrame = {0};

	rect rClip = {0}, rClip1 = {0};

	IPSSGetMyFrame( pHandle, &rFrame );

	if(rFrame.left || rFrame.top || rFrame.right || rFrame.bottom){

		rClip = agsGS->agsUser.cliprect;

		IPSSStartClip( pHandle, agsGS, &agsGS->agsUser.rectClip,&rClip1 );	// 00.12.7 K.Konomi Clipのかけ方を変更

		GsUnlockDctx( agsGS );

		clip_rect(agsGS,&rClip);

	} else {

		GsUnlockDctx( agsGS );

	}

#endif

	// todo 1. [NSV6]ALARM_SORT用領域を開放する

	IPSS_MEM_FREE( pAlarmData );

	return 0;

}



/**

* 同一ｱﾗｰﾑ/ｲﾍﾞﾝﾄは同一行に表示させる必要があるかを返す関数です \n

* @param	PPANEL_ALMHIST_RUN	pMem	I:アラーム表示動画構造体のポインタ \n

* @return	int							0  : 同一行表示アイコン操作していない

*										1  : 同一行表示アイコン操作した

*										-1 : パラメータエラー

* @see  DrawAlarmParts() \n

* @note 2007.03.23	[NSV700]アラーム表示改善 新規作成 \n

*

*/

short IsSameLineDispNow(PPANEL_ALMHIST_RUN pMem)

{

	if ( pMem == NULL ) {

		return -1;

	}



	if ( (pMem->nOption == 1) && (pMem->pOption != NULL) ) {

		/// 発生頻度順に高い状態でソートしている場合

		if ( (pMem->pOption->nSameDefault == 1) && ( pMem->nSortOrder == SORT_MANY ) ) {

			/// todo 1. 2007.08.01:同一ｱﾗｰﾑ/ｲﾍﾞﾝﾄは同一行に表示&表示順が高い順に表示アイコン操作

			return 1;

		}

		/// 発生頻度順に低い状態でソートしている場合

		else if ( (pMem->pOption->nSameDefault == 1) && (pMem->nSortOrder == SORT_FEW) ) {

			/// todo 1. 2007.08.01:同一ｱﾗｰﾑ/ｲﾍﾞﾝﾄは同一行に表示&表示順が低い順に表示アイコン操作

			return 1;

		} else {

			;		/// その他のソート表示時は、無処理とする

		}

	}



	return 0;

}





/**

* 横スクロールバーは取得関数があるか \n

* 横スクロールバーがあるかを返す。\n

* @param	PPANEL_ALMHIST_RUN	pMem	I:アラーム表示動画構造体のポインタ \n

*

* @return	int							0  : 横スクロールバーがない \n

*										1  : 横スクロールバーがある \n

*										-1 : エラーになる \n

*

* @see DrawAlarmParts() \n

* @note		2007.03.23	[NSV700]アラーム表示改善 新規作成 \n

*

*/

short hasHScroll(PPANEL_ALMHIST_RUN pMem)

{

	if ( pMem == NULL ) {

		return -1;

	}



	if ( (pMem->nOption == 1) && (pMem->pOption != NULL) ) {

		if ( pMem->pOption->nHScroll == 1 ) {

			return 1;

		}

	}



	return 0;

}



/**

* 横スクロールボタンを押下する処理の関数です \n

* スクロールする必要があるかを返す。\n

* @param	PPANEL_ALMHIST_RUN	pMem		I:アラーム表示動画構造体のポインタ \n

* @param	int					nDirection	I: 0:左スクロール 1:右スクロール \n

*

* @return	int								0  : スクロールしない \n

*											1  : スクロールする\n

*											-1 : エラーになる \n

*

* @see EventParts() \n

* @note		2007.03.23	[NSV700]アラーム表示改善 新規作成 \n

*

*/

int multiLineScroll(PPANEL_ALMHIST_RUN pMem, int nDirection)

{

	if ( pMem == NULL ) {

		return -1;

	}



	int i = 0;

	int nCnt = 0;



	//右スクロール

	if ( nDirection == 1 ) {

		//last line

		if ( pMem->nLeftColDisp == pMem->nColDispCnt+1 ) {

			return 0;

		}



		//１頁

		if ( pMem->pOption->nHMultiScrollType == 0 ) {

			for (i = 0; i <= pMem->nColDispCnt; i++) {

				if ( pMem->nLinePosx[i] >= (pMem->rcInside.right-(pMem->nDispScroll*pMem->nScrollBarWidth)-1) ) {

					break;

				}



				if ( pMem->nLinePosx[i] == 0 ) {

					break;

				}

			}



			if ( (i-1) > 0 ) {

				if ( pMem->nLinePosx[i] == 0 ) {

					 pMem->nLeftColDisp = pMem->nColDispCnt+1;

				} else {

					 pMem->nLeftColDisp += (i-1);

				}

			} else {

				 pMem->nLeftColDisp++;

			}



		//半頁

		} else if ( pMem->pOption->nHMultiScrollType == 1 ) {

			for (i = 0; i <= pMem->nColDispCnt; i++) {

				if ( pMem->nLinePosx[i] >= (pMem->rcInside.right-(pMem->nDispScroll*pMem->nScrollBarWidth)-1) ) {

					break;

				}



				if ( pMem->nLinePosx[i] == 0 ) {

					break;

				}

			}



			if ( ((i-1)/2) == 0 ) {

				i++;

			} else {

				i--;

			}



			if ( i/2 > 0 ) {

				 pMem->nLeftColDisp += i/2;

			} else {

				 pMem->nLeftColDisp++;

			}



		//指定行

		} else if ( pMem->pOption->nHMultiScrollType == 2 ) {

			 pMem->nLeftColDisp += pMem->pOption->wHScrollValue;

		}



		if ( pMem->nLeftColDisp > pMem->nColDispCnt+1 ) {

			 pMem->nLeftColDisp = pMem->nColDispCnt+1;

		}



		return 1;

	} 

	//左スクロール

	else {

		//first line

		if (  pMem->nLeftColDisp == 1 ) {

			return 0;

		}



		//１頁

		if ( pMem->pOption->nHMultiScrollType == 0 ) {

			for (i = 0; i <= pMem->nColDispCnt; i++) {

				if ( pMem->nLinePosx[i] >= (pMem->rcInside.right-(pMem->nDispScroll*pMem->nScrollBarWidth)-1) ) {

					break;

				}



				if ( pMem->nLinePosx[i] == 0 ) {

					break;

				}

			}



			if ( (i - 1) == 0) {

				 pMem->nLeftColDisp--;

			} else if ( (i - 1) > 0 ) {

				if ( pMem->nLinePosx[i] == 0 ) {

					 pMem->nLeftColDisp -= (i-1);

				} else {

					if ( pMem->nLeftColDisp > i ) {

						 pMem->nLeftColDisp -= i;

					} else {

						 pMem->nLeftColDisp = 1;

					}

				}

			}



		//半頁

		} else if ( pMem->pOption->nHMultiScrollType == 1 ) {

			for (i = 0; i <= pMem->nColDispCnt; i++) {

				if ( pMem->nLinePosx[i] >= (pMem->rcInside.right-(pMem->nDispScroll*pMem->nScrollBarWidth)-1) ) {

					break;

				}



				if ( pMem->nLinePosx[i] == 0 ) {

					break;

				}

			}



			if ( ((i-1)/2) == 0 ) {

				i++;

			} else {

				i--;

			}



			if ( i/2 > 0 ) {

				 pMem->nLeftColDisp -= i/2;

			} else {

				 pMem->nLeftColDisp--;

			}



		//指定行

		} else if ( pMem->pOption->nHMultiScrollType == 2 ) {

			 pMem->nLeftColDisp -= pMem->pOption->wHScrollValue;

		}



		if ( pMem->nLeftColDisp < 1 ) {

			 pMem->nLeftColDisp = 1;

		}



		return 1;

	}



	return 0;

}



