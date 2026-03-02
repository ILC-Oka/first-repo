#include "gcblink.h"

/*  ブリンク属性の設定 */
void GCBSetCaptionBlinkProperty(   GCaptionBlink *pCaptionBlink, GCaptionBlinkProperty *gcbpProperty )
{
	pCaptionBlink->gcbpProperty = *gcbpProperty;
}

void GCBGetCaptionBlinkProperty(   GCaptionBlink *pCaptionBlink, GCaptionBlinkProperty *gcbpProperty )
{
	*gcbpProperty = pCaptionBlink->gcbpProperty;
}

/*  ブリンク有無の設定 */
void GCBSetCaptionBlinkEnable( GCaptionBlink *pCaptionBlink,  unsigned char ucBlink )
{
	pCaptionBlink->gcbpProperty.ucBlink = ucBlink;
}

unsigned char GCBGetCaptionBlinkEnable( GCaptionBlink *pCaptionBlink )
{
	return 	pCaptionBlink->gcbpProperty.ucBlink;
}

/*  ブリンク種類の設定 */
void GCBSetCaptionBlinkType( GCaptionBlink *pCaptionBlink, unsigned char ucType )
{
	pCaptionBlink->gcbpProperty.ucBlinkType = ucType;
}

unsigned char GCBGetCaptionBlinkType( GCaptionBlink *pCaptionBlink )
{
	return 	pCaptionBlink->gcbpProperty.ucBlinkType;
}

/*  ブリンク色の設定 */
void GCBSetCaptionBlinkColor( GCaptionBlink *pCaptionBlink, GColor gcColor )
{
	pCaptionBlink->gcbpProperty.gcBlinkColor = gcColor;
}

GColor GCBGetCaptionBlinkColor( GCaptionBlink *pCaptionBlink )
{
	return pCaptionBlink->gcbpProperty.gcBlinkColor;
}

/*  ブリンク状態の設定 */
void GCBSetCaptionBlinkStatus( GCaptionBlink *pCaptionBlink, unsigned char ucStatus )
{
	pCaptionBlink->ucStatus = ucStatus;
}

unsigned char GCBGetCaptionBlinkStatus( GCaptionBlink *pCaptionBlink )
{
	return pCaptionBlink->ucStatus;
}
