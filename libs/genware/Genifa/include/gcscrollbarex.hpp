#ifndef _GCSCROLLBAR_EX_HPP_
#define _GCSCROLLBAR_EX_HPP_

#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"
#include "gcstringlist.hpp"
#include "gcscrollbar.hpp"

class GCScrollBarEx : public GCScrollBar  
{
public:
	GCScrollBarEx();
	virtual ~GCScrollBarEx();

	/* スクロールバーの方向 */
	virtual void SetDirection( unsigned char ucDirection );	/* 設定 */
	virtual unsigned char GetDirection();					/* 取得 */

#ifndef __GDELETE_PROP_DESIGN__
	/* 表示タイプ */
	virtual void SetDisplay( unsigned char ucDisplay );	/* 設定 */
	virtual unsigned char GetDisplay();					/* 取得 */
#endif//__GDELETE_PROP_DESIGN__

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

	/* ページサイズ */
	virtual void SetPageSize( unsigned long ulPageSize );	/* 設定 */
	virtual unsigned long GetPageSize();					/* 取得 */

	/* 背景色 */
	virtual void SetBackGroundColor( GColor gcColor );		/* 設定 */
	virtual GColor GetBackGroundColor();					/* 取得 */

	/* スクロール矢印色 */
	virtual void SetScrollArrowColor( GColor gcColor );		/* 設定 */
	virtual GColor GetScrollArrowColor();					/* 取得 */

#ifndef __GDELETE_PROP_DESIGN__
	/* ボタン意匠（上）リソース	*/
	virtual void SetPrevBtnOnImgID( unsigned short usID );		/* 設定 */
	virtual void SetPrevBtnOffImgID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetPrevBtnOnImgID();					/* 取得 */
	virtual unsigned short GetPrevBtnOffImgID();				/* 取得 */

	/* ボタン意匠（下）リソース	*/
	virtual void SetNextBtnOnImgID( unsigned short usID );		/* 設定 */
	virtual void SetNextBtnOffImgID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetNextBtnOnImgID();					/* 取得 */
	virtual unsigned short GetNextBtnOffImgID();					/* 取得 */
#endif//__GDELETE_PROP_DESIGN__

	/* スクロール位置 */ 
	virtual void SetScrollPosition( long lPosition);		/* 設定 */

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
															/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
															/* 取得 */
	/* コールバック処理 */
	virtual long CallBackMessage( unsigned short usMessage, long lLParam, long lUParam );

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

	/**/
	void SetupPageSize(unsigned long ulPageSize) {m_ulPageSize = ulPageSize;}
	long GetScrollRangeMax(void) {return m_lMax;}
	long GetScrollRangeMin(void) {return m_lMin;}

protected:
	unsigned char m_ucDirection;			/* スクロールバーの方向	*/
#ifndef __GDELETE_PROP_DESIGN__
	unsigned char m_ucDisplay;				/* 表示タイプ			*/

	unsigned short m_usPrevBtnOnImgID;		/* ボタンON時意匠（上）	*/
	unsigned short m_usPrevBtnOffImgID;		/* ボタンOFF時意匠（上）*/
	unsigned short m_usNextBtnOnImgID;		/* ボタンON時意匠（下）	*/
	unsigned short m_usNextBtnOffImgID;		/* ボタンOFF時意匠（下）*/
#endif//__GDELETE_PROP_DESIGN__

	GColor m_gcBackGroundColor;				/* 背景色	*/
	GColor m_gcScrollArrowColor;			/* スクロール矢印色	*/

	GColor m_gcOutLineColor;

	unsigned long m_ulPageSize;						/* ページサイズ */

	void GetScrollPartsRect( GRect *pInside, GRect *pPrevButton, 
									GRect *pNextButton, GRect *pBar );
								/* スクロールバーのパート矩形取得 	*/

	unsigned char GetPart( GPoint *pPosition );
											/* 座標位置のパート取得	*/
	void DrawArrowMark( GCWDC *pDC, unsigned char usPart, GRect *pRect );
											/* 矢印マーク描画		*/
	void DragMoveScrollBar( short sDrop );


};

#endif /* _GCSCROLLBAR_EX_HPP_ */
