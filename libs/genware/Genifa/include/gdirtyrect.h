/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifndef _GDIRTYRECT_H_
#define _GDIRTYRECT_H_

#include <genifa.h>
#include <gwin.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GW_MAX_DIRTY_RECT_NUM	5

typedef struct _GDirtyRect{
	GRect agrDirtyRect[GW_MAX_DIRTY_RECT_NUM+1];
	int anDirtyRectArea[GW_MAX_DIRTY_RECT_NUM+1];
	int nRectLast;
	int anDrawForce[GW_MAX_DIRTY_RECT_NUM+1];
}GDirtyRect;

void GDRAddDirtyRect( GDirtyRect *pDirtyRect, GRect *pRefreshRect, int nDrawForce );
void GDRRefreshDirtyRect( GDirtyRect *pDirtyRect );
void GDRClearDirtyRect( GDirtyRect *pDirtyRect );
int GDRGetDirtyRectNum( GDirtyRect *pDirtyRect );
GRect* GDRGetDirtyRect( GDirtyRect *pDirtyRect );
int* GDRGetDrawForce( GDirtyRect *pDirtyRect );
void GDRDuplicateDirtyRect( GDirtyRect *pSrc, GDirtyRect *pDest );

#ifdef __cplusplus
};
#endif

#endif /* _GDIRTYRECT_H_ */
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
