#ifndef _GCSPOLY_HPP_
#define _GCSPOLY_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcwdc.hpp"
#include "string.h"
#include "gcshape.hpp"

/* 多角形図形 */
class GCSPoly : public GCShape
{
public:
	GCSPoly();			/* コンストラクタ	*/
	virtual ~GCSPoly();	/* デストラクタ		*/	

	/* 多角形 */
	virtual short SetPoly( GPoly *pPoly );					/* 設定 */
	virtual GPoly* GetPoly();								/* 取得 */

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
	GPoly m_gpPoly;								/* 多角形			*/

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSRECT_HPP_ */
