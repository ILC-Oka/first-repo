#ifndef _GCSVFRAME_HPP_
#define _GCSVFRAME_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcframe.hpp"

/* ビューフレーム */
class GCSVFrame : public GCFrame
{
public:
	GCSVFrame();			/* コンストラクタ	*/
	virtual ~GCSVFrame();	/* デストラクタ		*/

	/* 初期化処理 */
	virtual short Create( GCBaseWindow *pParent );

	/* 子オブジェクト追加処理 */
	virtual short AddChild( GCBaseWindow *pChild );

	/* フレーム切替処理 */
	virtual short ShowPanel( long lPage );

	/* 子オブジェクト描画処理	*/
	virtual void DrawChildren( GCWDC *pDC );
	
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
	virtual long MouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	/* 左マウスボタンプレス処理	*/
	virtual long LButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );	
										/* プレス処理 					*/
	virtual long OnLButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
#ifdef _ENABLE_RBUTTON_
	/* 右マウスボタンプレス処理	*/
	virtual long RButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* プレス処理					*/
	virtual long OnRButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	/* 表示原点移動 >> */
	virtual void SetViewPosition( GPoint *pPosition );
	virtual void GetViewPosition( GPoint *pPosition );
	virtual void AddDirtyRect(	GRect *pRefreshRect, short fErase );
#ifndef	_DISABLE_GLAYER_
	virtual void AddDirtyRectLayer(	unsigned short usLayerID, GRect *pRefreshRect, short fErase );
#endif /* _DISABLE_GLAYER_ */
	/* 表示原点移動 << */

	virtual void Active();
protected:
	long m_lPanel;						/* 表示中のパネル番号	*/
	long m_lTotalPanel;					/* 管理しているパネル数	*/

	GCBaseWindow *m_pShowChild;			/* 表示中のパネル		*/

	/* 表示原点移動 >> */
	short m_nViewX;						/* 表示原点横位置 */
	short m_nViewY;						/* 表示原点縦位置 */
	/* 表示原点移動 << */

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSVFRAME_HPP_ */
