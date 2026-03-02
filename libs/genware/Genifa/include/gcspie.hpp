#ifndef _GCSPIE_HPP_
#define _GCSPIE_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcwdc.hpp"
#include "string.h"
#include "gcshape.hpp"

/* 扇形図形 */
class GCSPie : public GCShape
{
public:
	GCSPie();			/* コンストラクタ	*/
	virtual ~GCSPie();	/* デストラクタ		*/

	/* 扇形角度 */
	virtual void SetAngle( short nStartAngle, short nEndAngle );
															/* 設定 */
	virtual void GetAngle( short *nStartAngle, short *nEndAngle );
															/* 取得 */

	/* オブジェクト属性関係 */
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
	short m_nStartAngle;							/* 開始角度(*10) */
	short m_nEndAngle;								/* 終了角度(*10) */

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSPIE_HPP_ */
