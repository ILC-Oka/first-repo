#ifndef _GCSHAPE_HPP_
#define _GCSHAPE_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcwdc.hpp"
#include "string.h"
#include "gcbasewindow.hpp"

/* 図形コントロール */
class GCShape : public GCBaseWindow
{
public:
	GCShape();			/* コンストラクタ 	*/
	virtual ~GCShape();	/* デストラクタ		*/

	virtual void SetPenColor( GColor gcColor );				/* 設定 */
	virtual GColor GetPenColor();							/* 取得 */

	virtual void SetPenDash( unsigned short usPenDash );	/* 設定 */
	virtual unsigned short GetPenDash();					/* 取得 */
	
	virtual void SetPenSize( unsigned short usPenSize );	/* 設定 */
	virtual unsigned short GetPenSize();					/* 取得 */

	virtual void SetBrush( GBrush *pBrush );				/* 設定 */
	virtual GBrush* GetBrush();								/* 取得 */

	/* オブジェクト属性取込/排出 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
															/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
															/* 取得 */
	virtual void Paint( GCWDC *pDC );						/* 描画	*/

	/* 描画処理	*/
	virtual void SetDrawAttribute(  GCWDC *pDC );			/* 設定 */

	virtual void AddRefreshRect(	GRect *pRefreshRect, short fErase );
										/* 再描画領域登録					*/

#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
	virtual long MouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */

#if		(_USE_OUTPUT_SELECT_ != 0)
	virtual short SetOutputSelect( short nOutput, short nEnable );
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

protected:
#if		(_USE_OUTPUT_SELECT_ != 0)
	unsigned short m_usOutputSelect;		/* 出力先選択		*/
											/*	0x0001:出力①	*/
											/*	0x0002:出力②	*/
											/*	0x0004:出力③	*/
											/*	:				*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
	GColor m_gcPenColor;					/* 線色			*/
	unsigned short m_usPenDash;				/* 線種			*/
	unsigned short m_usPenSize;				/* 線幅			*/
	GBrush m_gbFillBrush;					/* 塗潰しブラシ	*/

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSHAPE_HPP_ */
