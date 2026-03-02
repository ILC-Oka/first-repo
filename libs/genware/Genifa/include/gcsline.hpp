#ifndef _GCSLINE_HPP_
#define _GCSLINE_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcwdc.hpp"
#include "string.h"
#include "gclineshape.hpp"

/* 直線図形 */
class GCSLine : public GCLineShape
{
public:
	GCSLine();				/* コンストラクタ 	*/
	virtual ~GCSLine();		/* デストラクタ		*/

	/* 始点 */
	virtual void SetStartPoint( GPoint *pPoint );			/* 設定 */
	virtual void GetStartPoint( GPoint *pPoint);			/* 取得 */

	/* 終点 */
	virtual void SetEndPoint( GPoint *pPoint );				/* 設定 */
	virtual void GetEndPoint( GPoint *pPoint );				/* 取得 */

	virtual void SetBounds( GRect *pBounds );				/* 設定 */

	/* オブジェクト属性取込/排出 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
															/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
															/* 取得 */

	/* 描画処理	*/
	virtual void OnDraw( GCWDC *pDC );

#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */

protected:
	GLine m_glLine;										/* 直線座標 */

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSLINE_HPP_ */
