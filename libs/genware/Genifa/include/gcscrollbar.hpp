#ifndef _GCSCROLLBAR_HPP_
#define _GCSCROLLBAR_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"
#include "gcstringlist.hpp"

#define ARROW_COLOR	0

/* スクロールバーコントロール */
class GCScrollBar : public GCControl
{
public:
	GCScrollBar();			/* コンストラクタ 	*/
	virtual ~GCScrollBar();	/* デストラクタ		*/

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠リソース	*/
	virtual void SetBorderID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetBorderID();					/* 取得 */
#endif//__GDELETE_PROP_BORDER__

	/* スクロールボタン色	*/
	virtual void SetScrollButtonColor( GColor gcColor );	/* 設定 */
	virtual GColor GetScrollButtonColor();					/* 取得 */
	
	/* スクロールバー色		*/
	virtual void SetScrollBarColor( GColor gcColor );		/* 設定 */
	virtual GColor GetScrollBarColor();						/* 取得 */
	
	/* 範囲設定 */
	virtual void SetRange( long lMin, long lMax );			/* 設定 */
	virtual void GetRange( long *lMin, long *lMax );		/* 取得 */
	
	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
															/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
															/* 取得 */

	/* 描画処理	*/
	virtual void DrawControl( GCWDC *pDC );

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	/* 左マウスボタンプレス処理	*/
	virtual long OnLButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
	/* 左マウスボタンリリース処理 */
	virtual void OnLButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
#ifdef _ENABLE_RBUTTON_
	/* 右マウスボタンプレス処理	*/
	virtual long OnRButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
	/* 右マウスボタンリリース処理 */
	virtual void OnRButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	
	/* スクロール位置 */ 
	virtual void SetScrollPosition( long lPosition);		/* 設定 */
	virtual long GetScrollPosition();						/* 取得 */

protected:
	GColor m_gcScrollButtonColor;			/* スクロールボタン色 	*/
	GColor m_gcScrollBarColor;				/* スクロールバー色		*/

	long m_lMin;							/* 最小値				*/
	long m_lMax;							/* 最大値				*/
	long m_lPos;							/* スクロール位置		*/

	short m_ucPressParts;
#ifndef __GDELETE_PROP_BORDER__
	unsigned short m_usBorderID;			/* 立体枠リソースID 	*/
#endif//__GDELETE_PROP_BORDER__

	void GetScrollPartsRect( GRect *pInside, GRect *pPrevButton, 
									GRect *pNextButton, GRect *pBar );
								/* スクロールバーのパート矩形取得 	*/
	unsigned char GetPart( GPoint *pPosition );
											/* 座標位置のパート取得	*/
	void DrawArrowMark( GCWDC *pDC, unsigned char usPart, GRect *pRect );
											/* 矢印マーク描画		*/

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSCROLLBAR_HPP_ */
