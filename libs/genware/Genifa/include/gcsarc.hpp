#ifndef _GCSARC_HPP_
#define _GCSARC_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcwdc.hpp"
#include "string.h"
#include "gclineshape.hpp"

/* 円弧図形 */
class GCSArc : public GCLineShape
{
public:
	GCSArc();			/* コンストラクタ 	*/
	virtual ~GCSArc();	/* デストラクタ		*/

	/* 円弧角度 */
	virtual void SetAngle( short nStartAngle, short nEndAngle );
															/* 設定 */
	virtual void GetAngle( short *nStartAngle, short *nEndAngle );
															/* 取得 */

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
	short m_nStartAngle;							/* 開始角度(*10) */
	short m_nEndAngle;								/* 終了角度(*10) */

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSARC_HPP_ */
