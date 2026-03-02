#ifndef _GCCACHETEXT_HPP_
#define _GCCACHETEXT_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

/* ボタンコントロール */
class GCCacheText : public GCControl
{
public:	
		GCCacheText();				/* コンストラクタ 	*/
		virtual ~GCCacheText();	/* デストラクタ		*/

		/* オブジェクト属性関係 */
		virtual short ImportProperty( const GBaseWindowProperty *pImport );		/* 設定 */
		virtual void ExportProperty( GBaseWindowProperty *pExport );			/* 取得 */
		/* 描画処理	*/
		virtual void DrawControl( GCWDC *pDC );
	
		virtual long CreateFontCacheManager( void );
		virtual long CreateFontCache( GSimpleFont *pgsFont, char** pCache , short nWidth );
		
		virtual short SetString( GTCHAR *pString );
		virtual short GetString( GTCHAR *pString, long lMaxCount );
		virtual short SetStringID( unsigned short usID );
		virtual unsigned short GetStringID( void );
		virtual short SetCaptionColor( GColor gcColor );
		virtual GColor GetCaptionColor( void );
		virtual short SetCacheMode( unsigned short usCacheMode );
		virtual unsigned short GetCacheMode( void );
		virtual unsigned short GetCacheStatus( void );
		virtual unsigned short SetStringAndID( GTCHAR *pString, unsigned short usID );
		
		virtual short RefreshCache( void );
		virtual short IsCaptionOutOfBounds( void );
		virtual short IsCaptionScrollFinish( void );
		virtual long CallBackMessage( unsigned short usMessage, long lLParam, long lUParam );
		virtual short Create( GCBaseWindow *pParent );
		virtual void Delete(void);
		virtual void Timer(unsigned short usTimerID);
		
		/* スクロール関連処理 */
		virtual void SetPrevScrollControl( GCControl *pvPrev );
		virtual GCControl* GetPrevScrollControl( void );
		virtual void SetNextScrollControl( GCControl *pvNext );
		virtual GCControl* GetNextScrollControl( void );
		virtual void StartCaptionScroll( void );
		virtual void StopCaptionScroll( void );
		virtual void PauseCaptionScroll( void );
		virtual void RestartCaptionScroll( void );
		virtual void SetCaptionScrollStatus( unsigned char ucStatus );
		virtual unsigned char GetCaptionScrollStatus( void );
		virtual void SetCaptionScrollDelayTime( unsigned long ulTime );
		virtual unsigned long GetCaptionScrollDelayTime( void );
		virtual void SetCaptionScrollRefreshTime( unsigned long ulTime );
		virtual unsigned long GetCaptionScrollRefreshTime( void );
		virtual void SetCaptionScrollMovementValue( unsigned short usMovementValue );
		virtual unsigned short  GetCaptionScrollMovementValue( void );
		virtual void SetCaptionScrollStartPosition( unsigned char ucStartPosition );
		unsigned char GetCaptionScrollStartPosition( void );
		virtual void SetCaptionScrollPosition( long lPosition );
		virtual long GetCaptionScrollPosition( void );
		virtual void UpdateScroll( void );
		virtual void SetCaptionScrollEnable( unsigned char ucEnable );
		virtual unsigned char GetCaptionScrollEnable( void );
protected:
	
	/* GCacheTextのメンバ変数 */
	unsigned short m_usCacheType;				/* キャッシュ方式 */
	unsigned long m_ulLimitLength;			/* 最大文字数 */
	GColor m_gcColor;							/* 文字色 */
	unsigned short m_usStringID;				/* 文字列リソースID */
	unsigned short m_usFontID;				/* フォントリソースID */
	GTCHAR *m_pString;						/* 表示文字列 */
	unsigned short m_usCacheStatus;			/* キャッシュ領域確保状態 */
	GCacheTextManager m_gcCacheMng;			/* キャッシュマネージャ */
	unsigned short m_usIsScrollFinished;		/* スクロール完了判定フラグ */
	unsigned short m_usIsRefreshCache;		/* スクロール完了判定フラグ */

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
	
};

#endif /* _GCBUTTON_HPP_ */