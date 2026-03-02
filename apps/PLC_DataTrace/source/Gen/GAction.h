#ifndef _GACTION_H_
#define _GACTION_H_

#include "gscreen.h"
#include "gpanel.h"

/*{{GUI_ACTION_FUNC_DECLARE_*/
void GActSetVisibleStatus(void* pObject);
void GActSetHiddenStatus(void* pObject);
void GActSetSize(void* pObject, short param1, short param2);
void GActSetPosition(void* pObject, short param1, short param2);
void GActPanelSetBackGroundImageID(void* pObject, unsigned short param1);
void GActWindowSetBackGroundImageID(void* pObject, unsigned short param1);
void GActPictureSetStatus(void* pObject, unsigned char param1);
void GActButtonSetStringID(void* pObject, unsigned short param1);
void GActCacheTextSetStringID(void* pObject, unsigned short param1);
void GActCheckBoxSetStringID(void* pObject, unsigned short param1);
void GActLabelSetStringID(void* pObject, unsigned short param1);
void GActPictureSetStringID(void* pObject, unsigned short param1);
void GActRadioButtonSetStringID(void* pObject, unsigned short param1);
void GActStaticTextSetStringID(void* pObject, unsigned short param1);
void GActCacheTextSetString(void* pObject, GTCHAR* param1);
void GActNumBitMapSetString(void* pObject, GTCHAR* param1);
void GActStaticTextSetString(void* pObject, GTCHAR* param1);
void GActTextBoxExSetString(void* pObject, GTCHAR* param1);
void GActTextSetString(void* pObject, GTCHAR* param1);
void GActProgressBarSetValue(void* pObject, short param1);
void GActTextBoxSetValue(void* pObject, unsigned char param1, unsigned char param2, long param3);
void GActPanelSetBackGroundColor(void* pObject, unsigned long param1);
void GActWindowSetBackGroundColor(void* pObject, unsigned long param1);
void GActSVFrameShowPanel(void* pObject, unsigned char param1);
void GActScreenShowPanel(void* pObject, long param1);
void GActScreenOpenWindow(void* pObject, long param1);
void GActScreenCloseWindow(void* pObject, unsigned short param1);
void GActScreenCloseAllWindow(void* pObject);
void GActSetLocale(void* pObject, unsigned char param1);
void GActButtonSetBorderID(void* pObject, unsigned short param1);
void GActCheckBoxSetBorderID(void* pObject, unsigned short param1);
void GActGridSetBorderID(void* pObject, unsigned short param1);
void GActHScrollSetBorderID(void* pObject, unsigned short param1);
void GActListSetBorderID(void* pObject, unsigned short param1);
void GActPictureSetBorderID(void* pObject, unsigned short param1);
void GActRadioButtonSetBorderID(void* pObject, unsigned short param1);
void GActStaticTextSetBorderID(void* pObject, unsigned short param1);
void GActTextBoxExSetBorderID(void* pObject, unsigned short param1);
void GActTextBoxSetBorderID(void* pObject, unsigned short param1);
void GActVScrollSetBorderID(void* pObject, unsigned short param1);
void GActSetEnableStatus(void* pObject);
void GActSetDisableStatus(void* pObject);
void GActDiectWrite(void* pObject, GTCHAR* param1);
void GActButtonSetStringColor(void* pObject, unsigned long param1);
void GActCheckBoxSetStringColor(void* pObject, unsigned long param1);
void GActLabelSetStringColor(void* pObject, unsigned long param1);
void GActPictureSetStringColor(void* pObject, unsigned long param1);
void GActRadioButtonSetStringColor(void* pObject, unsigned long param1);
void GActStaticTextSetStringColor(void* pObject, unsigned long param1);
void GActTextBoxExSetStringColor(void* pObject, unsigned long param1);
void GActTextSetStringColor(void* pObject, unsigned long param1);
void GActControlStartTimer(void* pObject, unsigned short param1, unsigned long param2);
void GActControlStopTimer(void* pObject, short param1);
void GActPanelStopTimer(void* pObject, short param1);
void GActWindowStopTimer(void* pObject, short param1);
void GActPanelStartTimer(void* pObject, unsigned short param1, unsigned long param2);
void GActWindowStartTimer(void* pObject, unsigned short param1, unsigned long param2);
void GActScreenStopTimer(void* pObject, short param1);
void GActScreenStartTimer(void* pObject, unsigned short param1, unsigned long param2);
void GActButtonSetStatus(void* pObject, unsigned char param1);
/*}}GUI_ACTION_FUNC_DECLARE_*/


GPanel* GSGetFramePanel( GPanel* pPanel ,short usFrameid,unsigned short usFramePageNo );
GBaseWindow* GSGetPageChild( unsigned short usPageNo,short usFrameid,unsigned short usFramePageNo, unsigned short usChild );
GPanel* GSGetPageNo( unsigned short usPageNo,short usFrameid,unsigned short usFramePageNo);
GPanel* GSGetPanel( unsigned short usPageNo,short usFrameid,unsigned short usFramePageNo);
GPanel* GSGetWindow( unsigned short usPageNo,short usFrameid,unsigned short usFramePageNo);
GScreen* GSGetScreen( void );


#endif/*_GACTION_H_*/
