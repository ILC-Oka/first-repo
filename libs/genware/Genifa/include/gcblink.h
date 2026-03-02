#ifndef _CBLINK_H_
#define _CBLINK_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "gwin.h"

/* ブリンク状態 */
#define GCBLINK_BLINK_OFF	0
#define GCBLINK_BLINK_ON	1

typedef struct _GCaptionBlink{
	GCaptionBlinkProperty gcbpProperty;
	unsigned char ucStatus;
	void *pvPrev;
	void *pvNext;
}GCaptionBlink;

#define GCSCROLL_STATUS_STOP	0
#define GCSCROLL_STATUS_PLAY	1
#define GCSCROLL_STATUS_PAUSE	2

#define GCSCROLL_ACTION_STOP	0
#define GCSCROLL_ACTION_WAIT	1
#define GCSCROLL_ACTION_BEFORE	2
#define GCSCROLL_ACTION_SCROLL	3
#define GCSCROLL_ACTION_END		4

typedef struct _GCaptionScroll{
	GCaptionScrollProperty gcspProperty;
	unsigned char ucStatus;
	unsigned char ucAction;
	long lScrollPosition;
	GSystemTime stPrev;
	void *pvPrev;
	void *pvNext;
}GCaptionScroll;

/*  ブリンク属性の設定 */
void GCBSetCaptionBlinkProperty(   GCaptionBlink *pCaptionBlink, GCaptionBlinkProperty *gcbpProperty );
void GCBGetCaptionBlinkProperty(   GCaptionBlink *pCaptionBlink, GCaptionBlinkProperty *gcbpProperty );
/*  ブリンク有無の設定 */
void GCBSetCaptionBlinkEnable( GCaptionBlink *pCaptionBlink,  unsigned char ucBlink );
unsigned char GCBGetCaptionBlinkEnable( GCaptionBlink *pCaptionBlink );
/*  ブリンク種類の設定 */
void GCBSetCaptionBlinkType( GCaptionBlink *pCaptionBlink, unsigned char ucType );
unsigned char GCBGetCaptionBlinkType( GCaptionBlink *pCaptionBlink );
/*  ブリンク色の設定 */
void GCBSetCaptionBlinkColor( GCaptionBlink *pCaptionBlink, GColor gcColor );
GColor GCBGetCaptionBlinkColor( GCaptionBlink *pCaptionBlink );
/*  ブリンク状態の設定 */
void GCBSetCaptionBlinkStatus( GCaptionBlink *pCaptionBlink, unsigned char ucStatus );
unsigned char GCBGetCaptionBlinkStatus( GCaptionBlink *pCaptionBlink );

#ifdef __cplusplus
};
#endif

#endif /*  _CBLINK_H_ */
