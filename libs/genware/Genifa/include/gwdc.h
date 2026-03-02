#ifndef _GWDC_H_
#define _GWDC_H_
#include "gobject.h"
#include "genifa.h"
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#include "gdirtyrect.h"
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GWDC GWDC;

typedef struct GWDC_VMT{
	/* GObjectのメソッド */
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	/* GWDCのメソッド */
	HGDRAW (*GetHGDRAW)( void* pSelf );
	void (*OffsetOrigin)( void* pSelf, short nX, short nY );
	void (*SetClipRect)( void* pSelf, GRect *pClip );
	short (*InceptClipRect)( void* pSelf, GRect *pClip, GRect *pOldClip );
	void (*BeginDraw)( void* pSelf, GRect *pRefreshRect );
	void (*EndDraw)( void* pSelf );
	void (*GetClipRect)( void *pSelf, GRect *pRect );
#ifndef	_DISABLE_GLAYER_
	void (*SetMaxLayer)( void *pSelf, unsigned short usMaxLayer );
	unsigned short (*GetMaxLayer)( void *pSelf );
	void (*SetLayer)( void *pSelf, unsigned short usLayer );
	unsigned short (*GetLayer)( void *pSelf );
	short (*InitLayer)( void *pSelf );
	void (*BeginDrawLayer)( void* pSelf, char *pRefresh, GRect *pRefreshRect );
	void (*EndDrawLayer)( void* pSelf );
#endif /* _DISABLE_GLAYER_ */
	/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
	void (*BeginDrawDirtyRect)( void* pSelf, GRect *pRefreshRect, GDirtyRect *pDirtyRect );
	void (*EndDrawDirtyRect)( void* pSelf );
#ifndef	_DISABLE_GLAYER_
	void (*BeginDrawDirtyRectLayer)( void* pSelf, char *pRefresh, GRect *pRefreshRect, GDirtyRect *pDirtyRect );
	void (*EndDrawDirtyRectLayer)( void* pSelf );
#endif /* _DISABLE_GLAYER_ */
	/*  2004.08.17 mod by ILC GEN2ALL-43 << */
}GWDC_VMT;

GDefClass( GWDC, GObject )
	HGDRAW hDraw;					/* 描画ハンドル		*/
	GRect grClip;					/* クリップ領域		*/
#ifndef	_DISABLE_GLAYER_
	unsigned short usLayer;			/* 現在のレイヤID	*/
	unsigned short usMaxLayer;		/* 最大レイヤ数		*/
	char cRefresh[16];				/* 再描画フラグ		*/
	GRect grClipLayer[16];			/* クリップ領域		*/
#endif /* _DISABLE_GLAYER_ */
	GDirtyRect gdrRefresh;			/* 再描画領域		*/
#ifndef	_DISABLE_GLAYER_
	GDirtyRect gdrRefreshLayer[16];	/* 再描画領域		*/
#endif /* _DISABLE_GLAYER_ */
GDefEnd

/* GWDC生成初期化関数群 */
GWDC* GWNewGWDC( HGDRAW hDraw );
const GWDC_VMT *GWGetGWDCVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGWDC( GWDC* pSelf, HGDRAW hDraw );

HGDRAW GWDC_GetHGDRAW( void* pSelf );
void GWDC_OffsetOrigin( void* pSelf, short nX, short nY );
void GWDC_SetClipRect( void* pSelf, GRect *pClip );
short GWDC_InceptClipRect( void* pSelf, GRect *pClip, GRect *pOldClip );
void GWDC_BeginDraw( void* pSelf, GRect *pRefreshRect );
void GWDC_EndDraw( void* pSelf );
void GWDC_GetClipRect( void *pSelf, GRect *pRect );
void GWDC_SetMaxLayer( void *pSelf, unsigned short usMaxLayer );
unsigned short GWDC_GetMaxLayer( void *pSelf );
void GWDC_SetLayer(  void *pSelf, unsigned short usLayer );
unsigned short GWDC_GetLayer( void *pSelf );
short GWDC_InitLayer( void *pSelf );
void GWDC_BeginDrawLayer( void* pSelf, char *pRefresh, GRect *pRefreshRect );
void GWDC_EndDrawLayer( void* pSelf );
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
void GWDC_BeginDrawDirtyRect( void* pSelf, GRect *pRefreshRect, GDirtyRect *pDirtyRect );
void GWDC_EndDrawDirtyRect( void* pSelf );
void GWDC_BeginDrawDirtyRectLayer( void* pSelf, char *pRefresh, GRect *pRefreshRect, GDirtyRect *pDirtyRect );
void GWDC_EndDrawDirtyRectLayer( void* pSelf );
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

#define GWDC_MessageProcedure				GObject_MessageProcedure
#define GWDC_CallBackMessageProcedure		GObject_CallBackMessageProcedure


#ifdef __cplusplus
};
#endif

#endif /* _GWDC_H_ */

