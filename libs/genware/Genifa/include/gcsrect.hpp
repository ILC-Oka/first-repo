#ifndef _GCSRECT_HPP_
#define _GCSRECT_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcwdc.hpp"
#include "string.h"
#include "gcshape.hpp"

/* 矩形図形 */
class GCSRect : public GCShape
{
public:
	GCSRect();				/* コンストラクタ	*/
	virtual ~GCSRect();		/* デストラクタ		*/

	/* 描画処理	*/
	virtual void OnDraw( GCWDC *pDC );

#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */

protected:

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSRECT_HPP_ */
