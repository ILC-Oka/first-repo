#ifndef _GCSRRECT_HPP_
#define _GCSRRECT_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcwdc.hpp"
#include "string.h"
#include "gcshape.hpp"

/* 矩形図形 */
class GCSRRect : public GCShape
{
public:
	GCSRRect();				/* コンストラクタ	*/
	virtual ~GCSRRect();		/* デストラクタ		*/

	void SetRoundX( short nRoundX );
	void SetRoundY( short nRoundY );
	short GetRoundX();
	short GetRoundY();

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
	short m_nRoundX;
	short m_nRoundY;

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSRRECT_HPP_ */
