#ifndef _GCWDC_HPP_
#define _GCWDC_HPP_
#include "genifa.h"
#include "gdirtyrect.h"		/* クリッピング分割用	*/

/* 描画コンテキスト */
class GCWDC
{
public:
	GCWDC( HGDRAW hDraw );	/* コンストラクタ	*/
	virtual ~GCWDC();		/* デストラクタ		*/

	/* 描画ハンドルを取得する */
	virtual HGDRAW GetHGDRAW();

	/* オフセット位置をずらす */
	virtual void OffsetOrigin( short nX, short nY );

	/* クリッピング */
	virtual void SetClipRect( GRect *pClip );

	/* 現在とのクリップ領域との交わり部分に対してクリップ */
	virtual short InceptClipRect( GRect *pClip, GRect *pOldClip );

	/* 描画開始 */
	virtual void BeginDraw( GRect *pRefreshRect );

	/* 描画終了 */
	virtual void EndDraw();

	/* new/delete */
#ifdef ENABLE_EXCEPTION
	void* operator new( size_t stAllocateBlock  ) throw();
#else
	void* operator new( size_t stAllocateBlock  );
#endif
	void operator delete( void *pvMem ); 

	virtual void GetClipRect( GRect *pRect );

#ifndef	_DISABLE_GLAYER_
	virtual void SetMaxLayer( unsigned short usMaxLayer );
	virtual unsigned short GetMaxLayer();

	virtual void SetLayer( unsigned short usLayer );
	virtual unsigned short GetLayer();

	virtual short InitLayer();

	virtual void BeginDrawLayer( char *pRefresh, GRect *pRefreshRect );
	virtual void EndDrawLayer();
#endif /* _DISABLE_GLAYER_ */

	/* クリッピング分割用	*/
	virtual void BeginDrawDirtyRect( GRect *pRefreshRect,
													GDirtyRect *pDirtyRect );
	virtual void EndDrawDirtyRect( void );
#ifndef	_DISABLE_GLAYER_
	virtual void BeginDrawDirtyRectLayer( char *pRefresh,
								GRect *pRefreshRect, GDirtyRect *pDirtyRect );
	virtual void EndDrawDirtyRectLayer( void );

	unsigned short m_usLayer;				/* 現在のレイヤID	*/
#endif /* _DISABLE_GLAYER_ */

	HGDRAW m_hDraw;							/* 描画ハンドル */
protected:
	GRect m_grClip;							/* クリップ領域	*/
#ifndef	_DISABLE_GLAYER_
	unsigned short m_usMaxLayer;			/* 最大レイヤ数		*/
	char m_cRefresh[MAX_LAYER_NUM];			/* 再描画フラグ */
	GRect m_grClipLayer[MAX_LAYER_NUM];		/* クリップ領域	*/
#endif /* _DISABLE_GLAYER_ */

	/* クリッピング分割用	*/
	GDirtyRect m_gdrRefresh;
#ifndef	_DISABLE_GLAYER_
	GDirtyRect m_gdrRefreshLayer[MAX_LAYER_NUM];
#endif /* _DISABLE_GLAYER_ */
};

#endif /* _GCWDC_HPP_ */
