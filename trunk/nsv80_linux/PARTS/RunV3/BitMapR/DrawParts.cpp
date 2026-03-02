// @(h) DrawParts.cpp

// @(s) 
//		時間部品の描画関数群
//		本ファイルはINTAPANELの
//		時間部品に関する関数群を集めたものである。
//


#include "partscommoninclude.h"
#include "StructBmp.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
/**
* ビットマップ部品の画像表示処理\n
*   部品サイズを指定してBMP/JPEGの表示を行う\n
*
* @param LPVOID		pHandle		I:部品ハンドル
* @param LPVOID		pGenifa		I:Genifaハンドル
* @param _rect		*pRect		I:部品サイズ
* @param LPTSTR		pBmpFile	O:画像ファイル名
*
* @return なし
*
* @see	DrawParts(BmpDraw.cpp)
* @note [NSV5]周辺枠・縁取り無しの場合は背景透過ｵﾌﾟｼｮﾝONで画像表示関数を呼び出す
*/
void GenifaDrawBmp(
	LPVOID			pHandle,
	LPVOID			pGenifa,
	_rect			*pRect,
	LPTSTR			pBmpFile )
{
	ASSERT(pRect != NULL);

	PPANEL_BMP_RUN		pData;
	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );

	AGSWINDOW_SYS	*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	_rect			gr;

	memcpy( &gr, pRect, sizeof(_rect) );
//===========================================================================
// [NSV3 Porting] <common changes regarding border issues>
//===========================================================================
#ifndef _LINUX /* NSV3 Porting:: fix for bitmap overlapping the frame border. Redmine #10241 */
	gr.Xmin = gr.Xmin+1;
	gr.Ymin = gr.Ymin+1;
#endif/*_LINUX*/
	if ( pBmpFile[0] == ('\0') ){
		/* NSV5:周辺枠と縁取りが無ければ灰色の矩形を描画しない */
		if( pData->nRealSize &&
			((pData->nLineSize!=0) || (pData->bLineOut!=0)) ){	// 2000.2.16
			draw_rect( agsGS, &gr, NOLINE, 7, 7, 0, agsREP );
		}
	}else{
		RECT rBox;
		rBox.left = gr.Xmin;
		rBox.top = gr.Ymin;
//===========================================================================
// [NSV3 Porting] <common changes regarding border issues>
//===========================================================================
#ifndef _LINUX /* NSV3 Porting:: fix for bitmap overlapping the frame border. Redmine #10241 */
		rBox.right = gr.Xmax -1;
		rBox.bottom = gr.Ymax-1;
#else
		rBox.right = gr.Xmax;
		rBox.bottom = gr.Ymax;
#endif	/*_LINUX*/
		/* NSV5:周辺枠と縁取りが無ければ灰色の矩形を描画しないで */
		/*      透過処理ありで画像表示する                       */
		if( pData->nRealSize &&
			((pData->nLineSize!=0) || (pData->bLineOut!=0)) ){	// 2000.2.16
			draw_rect( agsGS, &gr, NOLINE, 7, 7, 0, agsREP );
			IPSSDispImageFile( pHandle, agsGS, pBmpFile, &rBox, pData->nRealSize, 0, 0 ); 
		}else{
			IPSSDispImageFile( pHandle, agsGS, pBmpFile, &rBox,
								pData->nRealSize|IMG_DRAW_TRANS, 0, 0 ); 
		}
	}
}

