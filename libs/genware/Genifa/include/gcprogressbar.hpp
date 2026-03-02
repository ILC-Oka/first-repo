#ifndef _GCPROGRESSBAR_HPP_
#define _GCPROGRESSBAR_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

/* プログレスバーコントロール */
class GCProgressBar : public GCControl
{
public:
	GCProgressBar();			/* コンストラクタ 	*/
	virtual ~GCProgressBar();	/* デストラクタ		*/

	/* 背景デザイン */
	virtual void SetBackGroundDesign( GDesign *pDesign );
														/* 設定 */
	virtual GDesign* GetBackGroundDesign();				/* 取得 */
	
	/* バーデザイン	*/
	virtual void SetBarDesign( GDesign *pDesign );		/* 設定 */
	virtual GDesign* GetBarDesign();					/* 取得 */
	
	/* 塗潰し方向	*/
	virtual void SetDirection( unsigned char ucDirection );
														/* 設定 */
	virtual unsigned char GetDirection();				/* 取得 */

	/* 範囲 */
	virtual void SetRange( short nMin, short nMax );		/* 設定 */
	virtual void GetRange( short *pMin, short *pMax ); 	/* 取得 */

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
														/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
														/* 取得 */

	/* 現在値 */
	virtual void SetValue( short nValue );				/* 設定 */
	virtual short GetValue();							/* 取得 */

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */

protected:
	GDesign m_gdBackGroundDesign;	/* プログレスバー背景デザイン 	*/
	GDesign m_gdBarDesign;			/* プログレスバーデザイン		*/
	unsigned char m_ucDirection;	/* プログレスバー塗潰し方向		*/

	long m_lMin;					/* プログレスバー最小値 		*/
	long m_lMax;					/* プログレスバー最大値 		*/

	long m_lValue;					/* プログレスバー現在値			*/

	short CheckBGEraseStatus();

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCPROGRESSBAR_HPP_ */
