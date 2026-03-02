#ifndef _GSCREEN_H_
#define _GSCREEN_H_
#include <genifa.h>
#include <gwin.h>
#include <gbasewindow.h>
#include <gbasewindowlist.h>
#include <gevent.h>
#include <gpanel.h>
#include <gframe.h>
#include <gwindow.h>
#include <gdirtyrect.h>

/* GUIデータベース対応 */
#include "gdbchgmgr.h"

#define NOT_USE_CASE -1

#ifdef __cplusplus
extern "C" {
#endif

#define GDefCreateInstanceClass(type,classname,newfunc)\
	case type:\
		{\
			classname *pInstance = newfunc();\
			if( pInstance == NULL ) return NULL;\
			GWGetVmt(classname##_VMT,pInstance)->SetMemorySpace( pInstance, ucType, ucPlane );\
			GWGetVmt(classname##_VMT,pInstance)->ImportProperty( pInstance, pImport );\
			return (GBaseWindow*)pInstance;\
		}\

#define GClassCreateInstance(classname)\
GBaseWindow *classname##_CreateInstance(	void *pSelf,\
											unsigned short usType,\
											const GBaseWindowProperty *pImport,\
											GBaseWindow *pParent )\
{\
	unsigned char ucType,ucPlane;\
	if( pSelf == NULL ){\
		return NULL;\
	}\
	GWGetVmt(GBaseWindow_VMT,pParent)->GetMemorySpace( pParent, &ucType, &ucPlane );\
	GWGetVmt(GScreen_VMT,pSelf)->SetMemorySpace( pSelf, ucType, ucPlane );\
	switch(usType){\
		GDefCreateInstanceClass(GBASEWINDOW,GBaseWindow,GWNewGBaseWindow)\
			
#define GEndClassCreateInstance()\
		default:\
			break;\
	}\
	return NULL;\
}\

#define GDefPagePanel(page,type,property)\
	case page:\
		{\
			pPanel = (GPanel*)GWGetVmt(GScreen_VMT,(GScreen*)pSelf)->CreateInstance( (GScreen*)pSelf, type, (const GBaseWindowProperty*)&property, (GBaseWindow*)GWGetScreen() );\
		}\
		break;\

#define GDefPageWindow(page,wintype,winproperty,paneltype,panelproperty)\
	case page:\
		{\
			if( nModal == FALSE ){\
				GFrame *pFrame = GWGetVmt(GScreen_VMT,pSelf)->GetFrame( pSelf );\
				if( (pWindow = (GWindow*)GWGetVmt(GFrame_VMT,pFrame)->GetChild( pFrame, ((const GBaseWindowProperty*)&winproperty)->usID )) != NULL ){\
					nFind = TRUE;\
					break;\
				}\
			}\
			pWindow = (GWindow*)GWGetVmt(GScreen_VMT,(GScreen*)pSelf)->CreateInstance( (GScreen*)pSelf, wintype, (const GBaseWindowProperty*)&winproperty, (GBaseWindow*)GWGetScreen() );\
			pPanel = (GPanel*)GWGetVmt(GScreen_VMT,(GScreen*)pSelf)->CreateInstance( (GScreen*)pSelf, paneltype, (const GBaseWindowProperty*)&panelproperty, (GBaseWindow*)GWGetScreen() );\
		}\
		break;\

#define GClassShowPanel(classname)\
short classname##_ShowPanel( void *pSelf, long lPage )\
{\
	unsigned char i;\
	GPanel *pPanel=NULL,*pOldPanel=NULL;\
	short nReturnValue=TRUE;\
	for( i = 0; i < GMEM_SPACE_GWIN_PANEL_PLANE_NUM; i++ ){\
		if( ((GScreen*)pSelf)->aucPanelPlane[i] == 0 ){\
			GWGetVmt(GScreen_VMT,pSelf)->SetMemorySpace( pSelf, GMEM_SPACE_GWIN_PANEL, i );\
			((GScreen*)pSelf)->aucPanelPlane[i]=1;\
			break;\
		}\
	}\
	if( i == GMEM_SPACE_GWIN_PANEL_PLANE_NUM ){\
		return FALSE;\
	}\
	switch(lPage){\
			
#define GEndClassShowPanel()\
		default:\
			break;\
	}\
	if( pPanel == NULL ){\
		((GScreen*)pSelf)->aucPanelPlane[i]=0;\
		return FALSE;\
	}\
	GWGetVmt(GPanel_VMT,pPanel)->SetMemorySpace( pPanel, GMEM_SPACE_GWIN_PANEL, i );\
	pOldPanel = GWGetVmt(GScreen_VMT,(GScreen*)pSelf)->AttachPanel( (GScreen*)pSelf, pPanel );\
	GWGetVmt(GPanel_VMT,pPanel)->Create( pPanel, (GBaseWindow*)pSelf );\
	GWGetVmt(GPanel_VMT,pPanel)->OnCreate( pPanel, (GBaseWindow*)pSelf, &nReturnValue );\
	if( pOldPanel != NULL ){\
		unsigned char ucType,ucPlane;\
		GRect grBounds;\
		GWGetVmt(GPanel_VMT,pOldPanel)->GetBounds( pOldPanel, &grBounds );\
		GWGetVmt(GPanel_VMT,pOldPanel)->GetMemorySpace( pOldPanel, &ucType, &ucPlane );\
		GWGetVmt(GScreen_VMT,pSelf)->SetMemorySpace( pSelf, ucType,ucPlane );\
		GWGetVmt(GPanel_VMT,pOldPanel)->PreDelete( pOldPanel );\
		GWGetVmt(GPanel_VMT,pOldPanel)->Delete( pOldPanel );\
		GMMemoryFree( ucType, ucPlane, pOldPanel );\
		((GScreen*)pSelf)->aucPanelPlane[ucPlane]=0;\
		GWGetVmt(GScreen_VMT,(GScreen*)pSelf)->AddRefreshRect( (GScreen*)pSelf, &grBounds, TRUE );\
	}\
	if( GWGetVmt(GScreen_VMT,pSelf)->GetFocus( pSelf ) == NULL ){\
		GWGetVmt(GScreen_VMT,pSelf)->ChangeFocus( pSelf, (GBaseWindow*)pPanel );\
	}\
	GWGetVmt(GPanel_VMT,pPanel)->SetVisibleStatus( pPanel, TRUE );\
	return TRUE;\
}\

#define GClassCreateGWindow(classname)\
short classname##_CreateGWindow( void *pSelf, long lPage )\
{\
	unsigned char i;\
	short nModal = FALSE;\
	short nFind = FALSE;\
	GWindow *pWindow=NULL;\
	GPanel *pPanel=NULL;\
	short nReturnValue=TRUE;\
	for( i = 0; i < GMEM_SPACE_GWIN_WINDOW_PLANE_NUM; i++ ){\
		if( ((GScreen*)pSelf)->aucWindowPlane[i] == 0 ){\
			GWGetVmt(GScreen_VMT,pSelf)->SetMemorySpace( pSelf, GMEM_SPACE_GWIN_WINDOW, i );\
			((GScreen*)pSelf)->aucWindowPlane[i]=1;\
			break;\
		}\
	}\
	if( i == GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){\
		return FALSE;\
	}\
	switch(lPage){\
		case -1:\
			if( nModal == FALSE ){\
				break;\
			}\
			break;\
			
#ifdef _GFRAMEANIMATIONSCREEN_H_
#define GEndClassCreateGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return TRUE;\
	}\
	if( pWindow == NULL ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return FALSE;\
	}\
	if( pPanel == NULL ){\
		GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GFrameAnimationScreen*)pSelf)->gfafFrame );\
		GWGetVmt(GWindow_VMT,pWindow)->Delete( pWindow );\
		GMMemoryFree( GMEM_SPACE_GWIN_WINDOW, i, pWindow );\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return FALSE;\
	}\
	GWGetVmt(GWindow_VMT,pWindow)->SetMemorySpace( pWindow, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GPanel_VMT,pPanel)->SetMemorySpace( pPanel, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GFrameAnimationScreen*)pSelf)->gfafFrame );\
	GWGetVmt(GWindow_VMT,pWindow)->AttachPanel( pWindow, pPanel );\
	GWGetVmt(GPanel_VMT,pPanel)->Create( pPanel, (GBaseWindow*)pWindow );\
	GWGetVmt(GScreen_VMT,pSelf)->AddWindow( pSelf, pWindow );\
	GWGetVmt(GPanel_VMT,pPanel)->OnCreate( pPanel, (GBaseWindow*)pWindow, &nReturnValue );\
	GWGetVmt(GPanel_VMT,pPanel)->SetVisibleStatus( pPanel, TRUE );\
	GWGetVmt(GWindow_VMT,pWindow)->SetVisibleStatus( pWindow, TRUE );\
	return TRUE;\
}\

#else /* _GFRAMEANIMATIONSCREEN_H_ */
#define GEndClassCreateGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return TRUE;\
	}\
	if( pWindow == NULL ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return FALSE;\
	}\
	if( pPanel == NULL ){\
		GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GScreen*)pSelf)->gfFrame );\
		GWGetVmt(GWindow_VMT,pWindow)->Delete( pWindow );\
		GMMemoryFree( GMEM_SPACE_GWIN_WINDOW, i, pWindow );\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return FALSE;\
	}\
	GWGetVmt(GWindow_VMT,pWindow)->SetMemorySpace( pWindow, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GPanel_VMT,pPanel)->SetMemorySpace( pPanel, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GScreen*)pSelf)->gfFrame );\
	GWGetVmt(GWindow_VMT,pWindow)->AttachPanel( pWindow, pPanel );\
	GWGetVmt(GPanel_VMT,pPanel)->Create( pPanel, (GBaseWindow*)pWindow );\
	GWGetVmt(GScreen_VMT,pSelf)->AddWindow( pSelf, pWindow );\
	GWGetVmt(GPanel_VMT,pPanel)->OnCreate( pPanel, (GBaseWindow*)pWindow, &nReturnValue );\
	GWGetVmt(GPanel_VMT,pPanel)->SetVisibleStatus( pPanel, TRUE );\
	GWGetVmt(GWindow_VMT,pWindow)->SetVisibleStatus( pWindow, TRUE );\
	return TRUE;\
}\

#endif /* _GFRAMEANIMATIONSCREEN_H_ */

#define GClassModalGWindow(classname)\
short classname##_ModalGWindow( void *pSelf, long lPage )\
{\
	unsigned char i;\
	short nModal = TRUE;\
	short nFind = FALSE;\
	short nRetValue=-1;\
	GBaseWindow *pOldModal=NULL;\
	GBaseWindow *pOldFocus=NULL;\
	GEventMessage msg;\
	GWindow *pWindow=NULL;\
	GPanel *pPanel=NULL;\
	short nReturnValue=TRUE;\
	for( i = 0; i < GMEM_SPACE_GWIN_WINDOW_PLANE_NUM; i++ ){\
		if( ((GScreen*)pSelf)->aucWindowPlane[i] == 0 ){\
			GWGetVmt(GScreen_VMT,pSelf)->SetMemorySpace( pSelf, GMEM_SPACE_GWIN_WINDOW, i );\
			((GScreen*)pSelf)->aucWindowPlane[i]=1;\
			break;\
		}\
	}\
	if( i == GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){\
		return FALSE;\
	}\
	switch(lPage){\
		case -1:\
			if( nModal == FALSE ){\
				break;\
			}\
			break;\

#ifdef _GFRAMEANIMATIONSCREEN_H_
#define GEndClassModalGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return -1;\
	}\
	if( pWindow == NULL ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return -1;\
	}\
	if( pPanel == NULL ){\
		GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GFrameAnimationScreen*)pSelf)->gfafFrame );\
		GWGetVmt(GWindow_VMT,pWindow)->Delete( pWindow );\
		GMMemoryFree( GMEM_SPACE_GWIN_WINDOW, i, pWindow );\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return -1;\
	}\
	GWGetVmt(GWindow_VMT,pWindow)->SetMemorySpace( pWindow, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GPanel_VMT,pPanel)->SetMemorySpace( pPanel, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GFrameAnimationScreen*)pSelf)->gfafFrame );\
	GWGetVmt(GWindow_VMT,pWindow)->AttachPanel( pWindow, pPanel );\
	GWGetVmt(GPanel_VMT,pPanel)->Create( pPanel, (GBaseWindow*)pWindow );\
	GWGetVmt(GScreen_VMT,pSelf)->AddWindow( pSelf, pWindow );\
	GWGetVmt(GPanel_VMT,pPanel)->OnCreate( pPanel, (GBaseWindow*)pWindow, &nReturnValue );\
	GWGetVmt(GPanel_VMT,pPanel)->SetVisibleStatus( pPanel, TRUE );\
	GWGetVmt(GWindow_VMT,pWindow)->SetVisibleStatus( pWindow, TRUE );\
\
	pOldModal = GWGetScreen()->pModal;\
	GWGetScreen()->pModal = (GBaseWindow*)pWindow;\
\
	pOldFocus = GWGetVmt(GScreen_VMT,GWGetScreen())->GetFocus( GWGetScreen() );\
	GWGetVmt(GScreen_VMT,GWGetScreen())->ChangeFocus( GWGetScreen(), (GBaseWindow*)pWindow );\
	((GScreen*)pSelf)->pOnLBPPanel = NULL;\
	((GScreen*)pSelf)->pOnRBPPanel = NULL;\
\
	GWGetVmt(GWindow_VMT,pWindow)->SetModalStatus( pWindow,TRUE );\
	while( GWGetVmt(GScreen_VMT,GWGetScreen())->GetExitStatus(GWGetScreen() ) == FALSE &&\
							GWGetVmt(GWindow_VMT,pWindow)->GetModalStatus( pWindow )){\
		if( GEGetEvent( &msg,-1 ) == FALSE ){\
			continue;\
		}\
		if( msg.ulMessage == GM_QUIT ){\
			GWGetVmt(GScreen_VMT,GWGetScreen())->SetExitStatus( GWGetScreen(), TRUE );\
			break;\
		}\
		GWGetVmt(GScreen_VMT,GWGetScreen())->DispatchMessage( GWGetScreen(),&msg );\
	}\
\
	nRetValue = GWGetVmt(GWindow_VMT,pWindow)->GetRetValue( pWindow );\
	GWGetVmt(GScreen_VMT,GWGetScreen())->ChangeFocus( GWGetScreen(), pOldFocus );\
	GWGetVmt(GFrame_VMT,&((GFrameAnimationScreen*)pSelf)->gfafFrame)->DeleteChild( (GBaseWindow*)&((GFrameAnimationScreen*)pSelf)->gfafFrame, (GBaseWindow*)pWindow );\
	GWGetVmt(GScreen_VMT,GWGetScreen())->Paint( GWGetScreen(), ((GScreen*)pSelf)->pDC );\
	GWGetScreen()->pModal = pOldModal;\
	return nRetValue;\
}\

#else /* _GFRAMEANIMATIONSCREEN_H_ */
#define GEndClassModalGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return -1;\
	}\
	if( pWindow == NULL ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return -1;\
	}\
	if( pPanel == NULL ){\
		GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GScreen*)pSelf)->gfFrame );\
		GWGetVmt(GWindow_VMT,pWindow)->Delete( pWindow );\
		GMMemoryFree( GMEM_SPACE_GWIN_WINDOW, i, pWindow );\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return -1;\
	}\
	GWGetVmt(GWindow_VMT,pWindow)->SetMemorySpace( pWindow, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GPanel_VMT,pPanel)->SetMemorySpace( pPanel, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GScreen*)pSelf)->gfFrame );\
	GWGetVmt(GWindow_VMT,pWindow)->AttachPanel( pWindow, pPanel );\
	GWGetVmt(GPanel_VMT,pPanel)->Create( pPanel, (GBaseWindow*)pWindow );\
	GWGetVmt(GScreen_VMT,pSelf)->AddWindow( pSelf, pWindow );\
	GWGetVmt(GPanel_VMT,pPanel)->OnCreate( pPanel, (GBaseWindow*)pWindow, &nReturnValue );\
	GWGetVmt(GPanel_VMT,pPanel)->SetVisibleStatus( pPanel, TRUE );\
	GWGetVmt(GWindow_VMT,pWindow)->SetVisibleStatus( pWindow, TRUE );\
\
	pOldModal = GWGetScreen()->pModal;\
	GWGetScreen()->pModal = (GBaseWindow*)pWindow;\
\
	pOldFocus = GWGetVmt(GScreen_VMT,GWGetScreen())->GetFocus( GWGetScreen() );\
	GWGetVmt(GScreen_VMT,GWGetScreen())->ChangeFocus( GWGetScreen(), (GBaseWindow*)pWindow );\
	((GScreen*)pSelf)->pOnLBPPanel = NULL;\
	((GScreen*)pSelf)->pOnRBPPanel = NULL;\
\
	GWGetVmt(GWindow_VMT,pWindow)->SetModalStatus( pWindow,TRUE );\
	while( GWGetVmt(GScreen_VMT,GWGetScreen())->GetExitStatus(GWGetScreen() ) == FALSE &&\
							GWGetVmt(GWindow_VMT,pWindow)->GetModalStatus( pWindow )){\
		if( GEGetEvent( &msg,-1 ) == FALSE ){\
			continue;\
		}\
		if( msg.ulMessage == GM_QUIT ){\
			GWGetVmt(GScreen_VMT,GWGetScreen())->SetExitStatus( GWGetScreen(), TRUE );\
			break;\
		}\
		GWGetVmt(GScreen_VMT,GWGetScreen())->DispatchMessage( GWGetScreen(),&msg );\
	}\
\
	nRetValue = GWGetVmt(GWindow_VMT,pWindow)->GetRetValue( pWindow );\
	GWGetVmt(GScreen_VMT,GWGetScreen())->ChangeFocus( GWGetScreen(), pOldFocus );\
	GWGetVmt(GFrame_VMT,&((GScreen*)pSelf)->gfFrame)->DeleteChild( &((GScreen*)pSelf)->gfFrame, (GBaseWindow*)pWindow );\
	GWGetVmt(GScreen_VMT,GWGetScreen())->Paint( GWGetScreen(), ((GScreen*)pSelf)->pDC );\
	GWGetScreen()->pModal = pOldModal;\
	return nRetValue;\
}\

#endif /* _GFRAMEANIMATIONSCREEN_H_ */

#define GClassLoadGWindow(classname)\
GWindow* classname##_LoadGWindow( void *pSelf, long lPage )\
{\
	unsigned char i;\
	short nModal = TRUE;\
	short nFind = FALSE;\
	GWindow *pWindow=NULL;\
	GPanel *pPanel=NULL;\
	short nReturnValue=TRUE;\
	for( i = 0; i < GMEM_SPACE_GWIN_WINDOW_PLANE_NUM; i++ ){\
		if( ((GScreen*)pSelf)->aucWindowPlane[i] == 0 ){\
			GWGetVmt(GScreen_VMT,pSelf)->SetMemorySpace( pSelf, GMEM_SPACE_GWIN_WINDOW, i );\
			((GScreen*)pSelf)->aucWindowPlane[i]=1;\
			break;\
		}\
	}\
	if( i == GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){\
		return NULL;\
	}\
	switch(lPage){\
		case -1:\
			if( nModal == FALSE ){\
				break;\
			}\
			break;\

#ifdef _GFRAMEANIMATIONSCREEN_H_
#define GEndClassLoadGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return NULL;\
	}\
	if( pWindow == NULL ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return NULL;\
	}\
	if( pPanel == NULL ){\
		GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GFrameAnimationScreen*)pSelf)->gfafFrame );\
		GWGetVmt(GWindow_VMT,pWindow)->Delete( pWindow );\
		GMMemoryFree( GMEM_SPACE_GWIN_WINDOW, i, pWindow );\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return NULL;\
	}\
	GWGetVmt(GWindow_VMT,pWindow)->SetMemorySpace( pWindow, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GPanel_VMT,pPanel)->SetMemorySpace( pPanel, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GFrameAnimationScreen*)pSelf)->gfafFrame );\
	GWGetVmt(GWindow_VMT,pWindow)->AttachPanel( pWindow, pPanel );\
	GWGetVmt(GPanel_VMT,pPanel)->Create( pPanel, (GBaseWindow*)pWindow );\
	GWGetVmt(GScreen_VMT,pSelf)->AddWindow( pSelf, pWindow );\
	GWGetVmt(GPanel_VMT,pPanel)->OnCreate( pPanel, (GBaseWindow*)pWindow, &nReturnValue );\
	return pWindow;\
}\

#else /* _GFRAMEANIMATIONSCREEN_H_ */
#define GEndClassLoadGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return NULL;\
	}\
	if( pWindow == NULL ){\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return NULL;\
	}\
	if( pPanel == NULL ){\
		GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GScreen*)pSelf)->gfFrame );\
		GWGetVmt(GWindow_VMT,pWindow)->Delete( pWindow );\
		GMMemoryFree( GMEM_SPACE_GWIN_WINDOW, i, pWindow );\
		((GScreen*)pSelf)->aucWindowPlane[i]=0;\
		return NULL;\
	}\
	GWGetVmt(GWindow_VMT,pWindow)->SetMemorySpace( pWindow, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GPanel_VMT,pPanel)->SetMemorySpace( pPanel, GMEM_SPACE_GWIN_WINDOW, i );\
	GWGetVmt(GWindow_VMT,pWindow)->Create( pWindow, (GBaseWindow*)&((GScreen*)pSelf)->gfFrame );\
	GWGetVmt(GWindow_VMT,pWindow)->AttachPanel( pWindow, pPanel );\
	GWGetVmt(GPanel_VMT,pPanel)->Create( pPanel, (GBaseWindow*)pWindow );\
	GWGetVmt(GScreen_VMT,pSelf)->AddWindow( pSelf, pWindow );\
	GWGetVmt(GPanel_VMT,pPanel)->OnCreate( pPanel, (GBaseWindow*)pWindow, &nReturnValue );\
	return pWindow;\
}\

#endif /* _GFRAMEANIMATIONSCREEN_H_ */

#define _DUMMY_SCENARIO (-1)

#define GClassGUIScriptMP(GClassName)\
long GClassName##_GUIScriptDispatcher( void *pSelf, unsigned short usMessage, long lLParam, long lUParam )\
{\
	if( pSelf == NULL ){\
		return -1;\
	}\
	if( usMessage != GM_SCENARIO_EXEC ){\
		return -1;\
	}\
	switch( lUParam ){\
		case _DUMMY_SCENARIO:\
		break;\

#define GEndClassGUIScriptMP()\
		default:\
			break;\
	}\
	return -1;\
}\

#define GDefGUIScript(scenarioID,method)\
		case scenarioID:\
			method( (void*)lLParam );\
			return 0;\

typedef struct GScreen GScreen;

typedef struct GScreen_VMT{
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	unsigned short (*GetType)( void*  pSelf );
	unsigned short (*GetID)( void*	pSelf );
	short (*GetXPosition)( void*  pSelf );
	short (*GetYPosition)( void*  pSelf );
	void (*GetPosition)( void*	pSelf, GPoint *pPosition );
	short (*GetWidth)( void*  pSelf );
	short (*GetHeight)( void*  pSelf );
	void (*GetSize)( void*	pSelf, GPoint *pSize );
	void (*SetBounds)( void*  pSelf, GRect *pBounds );
	void (*GetBounds)( void*  pSelf, GRect *pBounds );
	void (*CalcClientRect)(  void*	pSelf, GRect *pClient );
	void (*GetClientRect)( void* pSelf, GRect *pClient );
	void (*ClientToScreen)( void* pSelf, GRect *pRect );
	unsigned long (*GetStyle)(	void* pSelf );
	void (*SetVisibleStatus)( void* pSelf, short fStatus );
	short (*GetVisibleStatus)( void* pSelf );
	void (*SetEnableStatus)( void* pSelf, short fStatus );
	short (*GetEnableStatus)( void* pSelf );
	void (*SetConsumableStatus)( void* pSelf, short fStatus );
	short (*GetConsumableStatus)( void* pSelf );
	void (*SetCaptionStatus)( void* pSelf, short fStatus );
	short (*GetCaptionStatus)( void* pSelf );
	void (*SetFocusStatus)( void* pSelf, short fStatus );
	short (*GetFocusStatus)( void* pSelf );
	void (*SetStyleStatus)( void*  pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void*	pSelf, unsigned long ulStyle );
	void (*SetParent)( void*  pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void*  pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
	short (*Create)( void* pSelf, GBaseWindow *pParent );
	void (*Delete)( void* pSelf );
	short (*ImportProperty)( void* pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void* pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)( void* pSelf, GWDC *pDC );
	void (*OnDraw)( void* pSelf, GWDC *pDC );
	void (*OnNcDraw)( void* pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void* pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)( void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)( void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)( void* pSelf );
	void (*KillFocus)( void* pSelf );
	void (*Timer)( void* pSelf, unsigned short usTimerID );
	long (*User)( void* pSelf, long lLParam, long lUParam );
	void (*Char)( void * pSelf, unsigned short usCharCode, unsigned long ulStatus );
	void (*Close)( void * pSelf );
	void (*DeleteChild)( void * pSelf, GBaseWindow *pChild );
	void (*SetMemorySpace)( void *pSelf, unsigned char ucType, unsigned char ucPlane );
	void (*GetMemorySpace)( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
	void (*SetDrawForceStatus)( void *pSelf, short nStatus );
	short (*GetDrawForceStatus)( void *pSelf );	
	void (*SetRedrawStatus)( void *pSelf, short nStatus );
	short (*GetRedrawStatus)( void *pSelf );
	void (*ClearDrawStatus)( void *pSelf );
	void (*AddDirtyRect)(	 void *pSelf, GRect *pRefreshRect, short fErase );
	void (*SetPrevTimerObject)( void *pSelf, GBaseWindow *pbwPrev );
	GBaseWindow* (*GetPrevTimerObject)( void *pSelf );
	void (*SetNextTimerObject)( void *pSelf, GBaseWindow *pbwNext  );
	GBaseWindow* (*GetNextTimerObject)( void *pSelf );

#ifndef	_DISABLE_GLAYER_
	void (*AddDirtyRectLayer)( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
	void (*SetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );		/* 設定	*/
	short (*GetDrawForceStatusLayer)( void *pSelf,	unsigned short usLayerID );						/* 取得	*/
	void (*SetRedrawStatusLayer)( void *pSelf,	unsigned short usLayerID, short nStatus );			/* 設定	*/
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetLayerID)( void *pSelf, unsigned short usLayerID );
	unsigned short (*GetLayerID)( void *pSelf );
#endif /* _DISABLE_GLAYER_ */

	void *(*HoldImageData)(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	void *(*GetImageData)(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	void (*CleanImageData)(void *pSelf);
	void (*Active)( void *pSelf );
	void (*OnActive)( void *pSelf );
	void (*SetActiveStatus)( void *pSelf, short nActive );
	short (*GetActiveStatus)( void *pSelf );
	
	void (*OnCreate)( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
	void (*PreDelete)( void *pSelf );
	short (*PreKeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
	short (*PreKeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*OnUser)( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
	short (*PrePress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
	short (*PreRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
	short (*PrePaint)( void *pSelf, GWDC *pDC );
	void (*OnTimer)( void *pSelf, unsigned short usTimerID );
#if		(_USE_MULTI_COORDINATE_ != 0)
	short (*SetActiveCoordinate)( void *pSelf, short nActive );
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
	void (*OnUpdateDB)( void *pSelf, void* pParam );
/* GUIデータベース対応 << */
	short (*IsMousePointInBounds)( void* pSelf, GPoint gptPoint );
	/* GBaseWindow	<< */

	GBaseWindow *(*CreateInstance)( void* pSelf, unsigned short usType, const GBaseWindowProperty *pImport,	GBaseWindow *pParent );
	short (*ShowPanel)( void* pSelf, long lPage );
	short (*CreateGWindow)( void* pSelf, long lPage );
	long (*DispatchMessage)( void* pSelf, GEventMessage *gemMsg );
	GPanel* (*AttachPanel)( void* pSelf, GPanel *pPanel );
	GPanel* (*GetPanel)( void* pSelf );
#ifndef _DISABLE_POINTING_DEVICE_
	long (*LButtonPressPanel)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPressPanel)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	void (*DrawPanel)( void* pSelf,GWDC *pDC );
	void (*DrawBackGround)( void* pSelf, GWDC *pDC );
	void (*ChangeFocus)( void* pSelf, GBaseWindow *pNewObject );
	GBaseWindow *(*GetFocus)( void* pSelf );
	void (*DrawFrame)( void* pSelf,GWDC *pDC );
#ifndef _DISABLE_POINTING_DEVICE_
	long (*LButtonPressFrame)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPressFrame)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	short (*AddWindow)( void *pSelf, GWindow *pWindow );
	GFrame *(*GetFrame)( void *pSelf );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMoveFrame)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
	long (*MouseMovePanel)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	void (*SetBackGroundDesign)( void *pSelf, GDesign *pDesign );
	GDesign* (*GetBackGroundDesign)( void *pSelf );
	void (*SetSystemFontID)( void *pSelf, unsigned short usID );
	unsigned short (*GetSystemFontID)( void *pSelf );
/* 色環境 2007/06/14 >> */
	void (*SetSystemBorderID)( void *pSelf, unsigned short usLayerID, unsigned short usID );
	unsigned short (*GetSystemBorderID)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemForeColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemForeColor)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemBackColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemBackColor)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemActiveColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemActiveColor)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemInactiveColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemInactiveColor)( void *pSelf, unsigned short usLayerID );
/* 色環境 2007/06/14 << */
	GWDC *(*GetWDC)( void *pSelf);
	short (*ModalGWindow)( void* pSelf, long lPage );
	void (*SetPanelPlane)(	void *pSelf, unsigned char ucIndex, unsigned char ucFlag );
	unsigned char (*GetPanelPlane)( void *pSelf, unsigned char ucIndex );
	void (*SetWindowPlane)( void *pSelf, unsigned char ucIndex, unsigned char ucFlag );
	unsigned char (*GetWindowPlane)( void *pSelf, unsigned char ucIndex );
	void (*SetSystemStatus)( void *pSelf, unsigned long ulSystem, short fStatus );
	short (*GetSystemStatus)( void *pSelf, unsigned long ulSystem );
	void (*SetExitStatus)( void *pSelf, short fStatus );
	short (*GetExitStatus)( void *pSelf );
	GWindow* (*LoadGWindow)( void *pSelf, long lPage );
	short (*DoModal)( void *pSelf, GWindow *pWindow, long lLParam, long lUParam );
	void (*OnDrawWindow)( void *pSelf, GWDC *pDC, long lStart, long lEnd, long lNow, GBaseWindow **pWinArray, GRect *pClip );
	void (*SetPaletteStatus)( void *pSelf, short nStatus );
	short (*GetPaletteStatus)( void *pSelf );
	void (*SetSystemPaletteID)( void *pSelf, unsigned short usID );
	unsigned short (*GetSystemPaletteID)( void *pSelf );
	void (*SetPaletteColors)( void *pSelf, unsigned short usPaletteColors );
	unsigned short (*GetPaletteColors)( void *pSelf );
	void (*SetSystemPalette)( void *pSelf );
	void (*AddTimerObject)( void *pSelf, GBaseWindow *pObject );
	void (*RemoveTimerObject)( void *pSelf, GBaseWindow *pObject );
	void (*SetEventSearchStatus)( void *pSelf, unsigned char ucEventSearch );
	unsigned char (*GetEventSearchStatus)( void *pSelf );
#ifndef	_DISABLE_GLAYER_
	void (*SetLayerStatus)( void *pSelf, short nStatus );		/* 設定	*/
	short (*GetLayerStatus)( void *pSelf );						/* 取得	*/
#endif /* _DISABLE_GLAYER_ */
	short (*CheckTransparentWindow)( void *pSelf, GWindow *pWindow );
	void (*AddBaseTimerControl)( void *pSelf );
	void (*RemoveBaseTimerControl)( void *pSelf );
#if		(_USE_MULTI_COORDINATE_ != 0)
	short (*GetActiveCoordinate)(void *pSelf);
	short (*GetNumCoordinate)(void *pSelf);
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#if		(_USE_OUTPUT_SELECT_ != 0)
	short (*SetBaseOutput)(void *pSelf, short nBaseOutput);
	short (*SetUniqueOutput)(void *pSelf, short nOutput,short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GUIデータベース対応 */
	long (*OnRequestUpdataDB)( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );		/* GUIデータベース更新要求 */
	unsigned long (*GetBaseTimerInterval)( void *pSelf );		/* ベースタイマ更新間隔取得 */
	void (*SetReleaseType) (void *pSelf, unsigned char ucType);
	void (*GetReleaseType) (void *pSelf, unsigned char *ucType );
	void (*SetLButtonPressObject)(void *pSelf, GBaseWindow *pChild );
	GBaseWindow* (*GetLButtonPressObject)( void *pSelf );
	void (*SetPrevLButtonPressObject)(void *pSelf, GBaseWindow *pChild );
	GBaseWindow* (*GetPrevLButtonPressObject)( void *pSelf );
	GBaseWindow* (*GetKeyPressObject)(void *pSelf );			/* 取得 */
	void (*ChangeKeyPressObject)( void *pSelf, GBaseWindow* pObject );/* 切換 */
	GDBChgMgr* (*GetDBChgMgr)(void *pSelf ); /* GUIデータベース変化管理取得 */
	void (*SetCursorType) (void *pSelf, unsigned char ucCursorType);
	void (*GetCursorType) (void *pSelf,unsigned char *ucCursorType);	
}GScreen_VMT;

GDefClass(GScreen,GBaseWindow)
#if		(_USE_MULTI_COORDINATE_ != 0)
	short nNumCoordinate;			/* 座標値数								*/
	short nActiveCoordinate;		/* 現在アクティブな座標値(0～255)		*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#if		(_USE_OUTPUT_SELECT_ != 0)
	short nBaseOutput;				/* 独自出力しない場合に基本とする出力先	*/
									/*	0:出力①							*/
									/*	1:出力②							*/
									/*	:									*/
	unsigned short usUniqueOutput;	/* 出力先毎の独自表示有無				*/
									/*	0x0001:出力①が独自出力				*/
									/*	0x0002:出力②が独自出力				*/
									/*	0x0004:出力③が独自出力				*/
									/*	:									*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
	GDesign	gdBackGroundDesign;		/* 背景									*/
	unsigned short usSystemFontID;
/* 色環境 2007/06/14 >> */
	unsigned short usSystemBorderID[MAX_LAYER_NUM+1];
	GColor gcSystemForeColor[MAX_LAYER_NUM+1];
	GColor gcSystemBackColor[MAX_LAYER_NUM+1];
	GColor gcSystemActiveColor[MAX_LAYER_NUM+1];
	GColor gcSystemInactiveColor[MAX_LAYER_NUM+1];
/* 色環境 2007/06/14 << */
	GPanel *pPanel;
	GFrame gfFrame;
	GPanel *pOnLBPPanel;
	GPanel *pOnRBPPanel;
	GBaseWindow *pFocus;
	GRect grRefresh;
	HGDRAW hDraw;
	GWDC *pDC;
	GBaseWindow *pModal;
	unsigned char aucPanelPlane[GMEM_SPACE_GWIN_PANEL_PLANE_NUM];
	unsigned char aucWindowPlane[GMEM_SPACE_GWIN_WINDOW_PLANE_NUM];
	unsigned long ulSystemStatus;
	unsigned short usPaletteColors;		/* パレット色数 */
	unsigned short usSystemPaletteID;	/* パレットID	*/
	GBaseWindow *pTimerObject;
	char fRefresh;
	unsigned char ucEventSearch;
	unsigned char ucReleaseType;	/* リリース種別 */
#ifndef	_DISABLE_GLAYER_
	unsigned short usMaxLayer;		/* 最大レイヤ数 */
	char fRefreshLayer[16];				/* 再描画フラグ						*/
	GRect grRefreshLayer[16];			/* 再描画領域						*/
#endif /* _DISABLE_GLAYER_ */
	GDirtyRect gdrRefresh;
#ifndef	_DISABLE_GLAYER_
	GDirtyRect gdrRefreshLayer[MAX_LAYER_NUM];
#endif /* _DISABLE_GLAYER_ */
	GBaseWindow *pKeyPress;				/* キーイベントを送ったオブジェクト */
	short nBaseTimerStatus;				/* ベースタイマ動作状態				*/
	short nBaseTimerControl;			/* ベースタイマ使用コントロール数	*/
	
	/* GUIデータベース対応 */
	GDBChgMgr *pDBChgMgr;				/* GUIデータベースChgMgr			*/
	unsigned long ulBaseTimerInterval;

	GBaseWindow *pLBPChild;
	GBaseWindow *pPrevLBPChild;
	unsigned char ucCursorType;			/*カーソル方向*/
GDefEnd

GScreen *GWNewGScreen( void );
const GScreen_VMT *GWGetGScreenVMT( void );
short GWInitGScreen( GScreen* pSelf );

short GScreen_Create( void* pSelf, GBaseWindow *pParent );
void GScreen_Delete( void* pSelf );
short GScreen_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GScreen_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GScreen_Paint(  void* pSelf, GWDC *pDC );
void GScreen_OnDraw(  void* pSelf, GWDC *pDC );
void GScreen_AddRefreshRect( void* pSelf, GRect *pRefresh, short nErase );

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
long GScreen_MouseMove( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
long GScreen_MouseMoveFrame( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
long GScreen_MouseMovePanel( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
long GScreen_OnLButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GScreen_OnLButtonRelease(	void* pSelf, unsigned long ulStatus, GPoint gptPoint );
long GScreen_LButtonPressPanel( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
long GScreen_LButtonPressFrame( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
long GScreen_OnRButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GScreen_OnRButtonRelease(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
long GScreen_RButtonPressPanel( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
long GScreen_RButtonPressFrame( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

void GScreen_Char( void * pSelf, unsigned short usCharCode, unsigned long ulStatus );

long GScreen_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GScreen_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
GBaseWindow *GScreen_CreateInstance( void* pSelf, unsigned short usType, const GBaseWindowProperty *pImport, GBaseWindow *pParent );
short GScreen_ShowPanel( void* pSelf, long lPage );
short GScreen_CreateGWindow( void* pSelf, long lPage );
long GScreen_DispatchMessage(  void* pSelf, GEventMessage *gemMsg );
GPanel* GScreen_AttachPanel(  void* pSelf, GPanel *pNewPanel );
void GScreen_DrawPanel( void* pSelf, GWDC *pDC );
void GScreen_DrawBackGround( void* pSelf, GWDC *pDC );
long GScreen_KeyPress(	void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GScreen_KeyRelease(  void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GScreen_ChangeFocus( void* pSelf, GBaseWindow *pNewObject );
GBaseWindow *GScreen_GetFocus( void* pSelf );
GPanel* GScreen_GetPanel( void* pSelf );
void GScreen_DrawFrame( void* pSelf,GWDC *pDC );
short GScreen_AddWindow( void *pSelf, GWindow *pWindow );
GFrame *GScreen_GetFrame( void *pSelf );

void GScreen_SetBackGroundDesign( void *pSelf, GDesign *pDesign );
GDesign* GScreen_GetBackGroundDesign( void *pSelf );
void GScreen_SetSystemFontID( void *pSelf, unsigned short usID );
unsigned short GScreen_GetSystemFontID( void *pSelf );
/* 色環境 2007/06/14 >> */
void GScreen_SetSystemBorderID( void *pSelf, unsigned short usLayerID, unsigned short usID );
unsigned short GScreen_GetSystemBorderID( void *pSelf, unsigned short usLayerID );
void GScreen_SetSystemForeColor( void *pSelf, unsigned short usLayerID, GColor gcColor );
GColor GScreen_GetSystemForeColor( void *pSelf, unsigned short usLayerID );
void GScreen_SetSystemBackColor( void *pSelf, unsigned short usLayerID, GColor gcColor );
GColor GScreen_GetSystemBackColor( void *pSelf, unsigned short usLayerID );
void GScreen_SetSystemActiveColor( void *pSelf, unsigned short usLayerID, GColor gcColor );
GColor GScreen_GetSystemActiveColor( void *pSelf, unsigned short usLayerID );
void GScreen_SetSystemInactiveColor( void *pSelf, unsigned short usLayerID, GColor gcColor );
GColor GScreen_GetSystemInactiveColor( void *pSelf, unsigned short usLayerID );
/* 色環境 2007/06/14 << */
GWDC *GScreen_GetWDC( void *pSelf);
short GScreen_ModalGWindow( void* pSelf, long lPage );
GWindow* GScreen_LoadGWindow( void* pSelf, long lPage );
short GScreen_DoModal( void* pSelf, GWindow *pWindow, long lLParam, long lUParam );

void GScreen_SetPanelPlane(  void *pSelf, unsigned char ucIndex, unsigned char ucFlag );
unsigned char GScreen_GetPanelPlane( void *pSelf, unsigned char ucIndex );
void GScreen_SetWindowPlane( void *pSelf, unsigned char ucIndex, unsigned char ucFlag );
unsigned char GScreen_GetWindowPlane( void *pSelf, unsigned char ucIndex );
void GScreen_SetSystemStatus( void *pSelf, unsigned long ulSystem, short fStatus );
short GScreen_GetSystemStatus( void *pSelf, unsigned long ulSystem );
void GScreen_SetExitStatus( void *pSelf, short fStatus );
short GScreen_GetExitStatus( void *pSelf );

void GScreen_OnDrawWindow( void *pSelf, GWDC *pDC, long lStart, long lEnd, long lNow, GBaseWindow **pWinArray, GRect *pClip );
void GScreen_AddDirtyRect( void *pSelf, GRect *pRefreshRect, short fErase );
void GScreen_SetPaletteStatus( void *pSelf, short nStatus );
short GScreen_GetPaletteStatus( void *pSelf );
void GScreen_SetSystemPaletteID( void *pSelf, unsigned short usID );
unsigned short GScreen_GetSystemPaletteID( void *pSelf );
void GScreen_SetPaletteColors( void *pSelf, unsigned short usPaletteColors );
unsigned short GScreen_GetPaletteColors( void *pSelf );
void GScreen_SetSystemPalette( void *pSelf );

void GScreen_AddTimerObject( void *pSelf, GBaseWindow *pObject );
void GScreen_RemoveTimerObject( void *pSelf, GBaseWindow *pObject );
void GScreen_Timer( void *pSelf, unsigned short usTimerID );

void GScreen_SetEventSearchStatus( void *pSelf, unsigned char ucEventSearch );
unsigned char GScreen_GetEventSearchStatus( void *pSelf );
void GScreen_SetFocusStatus( void *pSelf, short fStatus );

void GScreen_SetLayerStatus( void *pSelf, short nStatus );
short GScreen_GetLayerStatus( void *pSelf );

void GScreen_AddDirtyRectLayer(	void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
short GScreen_CheckTransparentWindow( void *pSelf, GWindow *pWindow );

void GScreen_Active( void* pSelf );

void GScreen_AddBaseTimerControl( void *pSelf );
void GScreen_RemoveBaseTimerControl( void *pSelf );

void GScreen_SetReleaseType (void *pSelf, unsigned char ucType);
void GScreen_GetReleaseType (void *pSelf, unsigned char *ucType );

#if		(_USE_MULTI_COORDINATE_ != 0)
short GScreen_SetActiveCoordinate(void *pSelf, short nActive);
short GScreen_GetActiveCoordinate(void *pSelf);
short GScreen_GetNumCoordinate(void *pSelf);
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#if		(_USE_OUTPUT_SELECT_ != 0)
short GScreen_SetBaseOutput(void *pSelf, short nBaseOutput);
short GScreen_SetUniqueOutput(void *pSelf, short nOutput,short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
/* GUIデータベース対応 */
long GScreen_OnRequestUpdataDB( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );	/* GUIデータベース更新要求 */
unsigned long GScreen_GetBaseTimerInterval( void *pSelf );		/* ベースタイマ更新間隔取得 */
void GScreen_SetCursorType (void *pSelf, unsigned char ucCursorType);
void GScreen_GetCursorType (void *pSelf,unsigned char *ucCursorType);
void GScreen_SetLButtonPressObject(void *pSelf, GBaseWindow *pChild ); /* LButtonPress受付オブジェクト設定 */
GBaseWindow* GScreen_GetLButtonPressObject( void *pSelf );
void GScreen_SetPrevLButtonPressObject(void *pSelf, GBaseWindow *pChild );
GBaseWindow* GScreen_GetPrevLButtonPressObject( void *pSelf );

/* KeyPressオブジェクト */
GBaseWindow* GScreen_GetKeyPressObject( void *pSelf );			/* 取得 */
void GScreen_ChangeKeyPressObject( void *pSelf, GBaseWindow* pObject );/* 切換 */
GDBChgMgr* GScreen_GetDBChgMgr(void *pSelf ); /* GUIデータベース変化管理取得 */

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GScreen_GetType						GBaseWindow_GetType
#define GScreen_GetID						GBaseWindow_GetID
#define GScreen_GetXPosition				GBaseWindow_GetXPosition
#define GScreen_GetYPosition				GBaseWindow_GetYPosition
#define GScreen_GetPosition					GBaseWindow_GetPosition
#define GScreen_GetWidth					GBaseWindow_GetWidth
#define GScreen_GetHeight					GBaseWindow_GetHeight
#define GScreen_GetSize						GBaseWindow_GetSize
#define GScreen_SetBounds					GBaseWindow_SetBounds
#define GScreen_GetBounds					GBaseWindow_GetBounds
#define GScreen_CalcClientRect				GBaseWindow_CalcClientRect
#define GScreen_GetClientRect				GBaseWindow_GetClientRect
#define GScreen_ClientToScreen				GBaseWindow_ClientToScreen
#define GScreen_GetStyle					GBaseWindow_GetStyle
#define GScreen_SetVisibleStatus			GBaseWindow_SetVisibleStatus
#define GScreen_GetVisibleStatus			GBaseWindow_GetVisibleStatus
#define GScreen_SetEnableStatus				GBaseWindow_SetEnableStatus
#define GScreen_GetEnableStatus				GBaseWindow_GetEnableStatus
#define GScreen_SetConsumableStatus			GBaseWindow_SetConsumableStatus
#define GScreen_GetConsumableStatus			GBaseWindow_GetConsumableStatus
#define GScreen_SetCaptionStatus			GBaseWindow_SetCaptionStatus
#define GScreen_GetCaptionStatus			GBaseWindow_GetCaptionStatus
/* #define GScreen_SetFocusStatus			GBaseWindow_SetFocusStatus */
#define GScreen_GetFocusStatus				GBaseWindow_GetFocusStatus
#define GScreen_SetStyleStatus				GBaseWindow_SetStyleStatus
#define GScreen_GetStyleStatus				GBaseWindow_GetStyleStatus
#define GScreen_SetFocusInformation			GBaseWindow_SetFocusInformation
#define GScreen_GetFocusInformation			GBaseWindow_GetFocusInformation
#define GScreen_SetParent					GBaseWindow_SetParent
#define GScreen_GetParent					GBaseWindow_GetParent
#define GScreen_OnNcDraw					GBaseWindow_OnNcDraw					
#ifndef _ENABLE_MOUSEMOVE_
#define GScreen_MouseMove					GBaseWindow_MouseMove
#endif /* _ENABLE_MOUSEMOVE_ */
#define GScreen_OnMouseMove					GBaseWindow_OnMouseMove
#define GScreen_OnNcMouseMove				GBaseWindow_OnNcMouseMove
#define GScreen_LButtonPress				GBaseWindow_LButtonPress
#define GScreen_OnNcLButtonPress			GBaseWindow_OnNcLButtonPress
#define GScreen_LButtonRelease				GBaseWindow_LButtonRelease
#define GScreen_OnNcLButtonRelease			GBaseWindow_OnNcLButtonRelease
#ifdef _ENABLE_RBUTTON_
#define GScreen_RButtonPress				GBaseWindow_RButtonPress
#define GScreen_OnNcRButtonPress			GBaseWindow_OnNcRButtonPress
#define GScreen_RButtonRelease				GBaseWindow_RButtonRelease
#define GScreen_OnNcRButtonRelease			GBaseWindow_OnNcRButtonRelease
#endif /* _ENABLE_RBUTTON_ */
#define GScreen_SetFocus					GBaseWindow_SetFocus
#define GScreen_KillFocus					GBaseWindow_KillFocus
/* #define GScreen_Timer						GBaseWindow_Timer */
#define GScreen_User						GBaseWindow_User
#define GScreen_Close						GBaseWindow_Close
#define GScreen_DeleteChild					GBaseWindow_DeleteChild
#define GScreen_SetMemorySpace				GBaseWindow_SetMemorySpace
#define GScreen_GetMemorySpace				GBaseWindow_GetMemorySpace
#define GScreen_ClientToScreen				GBaseWindow_ClientToScreen
#define GScreen_SetDrawForceStatus			GBaseWindow_SetDrawForceStatus
#define GScreen_GetDrawForceStatus			GBaseWindow_GetDrawForceStatus
#define GScreen_SetRedrawStatus				GBaseWindow_SetRedrawStatus
#define GScreen_GetRedrawStatus				GBaseWindow_GetRedrawStatus
#define GScreen_ClearDrawStatus				GBaseWindow_ClearDrawStatus
/* #define GScreen_AddDirtyRect				GBaseWindow_AddDirtyRect */
#define GScreen_SetPrevTimerObject			GBaseWindow_SetPrevTimerObject
#define GScreen_GetPrevTimerObject			GBaseWindow_GetPrevTimerObject
#define GScreen_SetNextTimerObject			GBaseWindow_SetNextTimerObject
#define GScreen_GetNextTimerObject			GBaseWindow_GetNextTimerObject

/* #define GScreen_AddDirtyRectLayer			GBaseWindow_AddDirtyRectLayer			 */
#define GScreen_SetDrawForceStatusLayer		GBaseWindow_SetDrawForceStatusLayer
#define GScreen_GetDrawForceStatusLayer		GBaseWindow_GetDrawForceStatusLayer
#define GScreen_SetRedrawStatusLayer		GBaseWindow_SetRedrawStatusLayer
#define GScreen_GetRedrawStatusLayer		GBaseWindow_GetRedrawStatusLayer
#define GScreen_SetLayerID					GBaseWindow_SetLayerID
#define GScreen_GetLayerID					GBaseWindow_GetLayerID
#define GScreen_HoldImageData				GBaseWindow_HoldImageData
#define GScreen_GetImageData				GBaseWindow_GetImageData
#define GScreen_CleanImageData				GBaseWindow_CleanImageData
/* #define GScreen_Active					GBaseWindow_Active */
#define GScreen_OnActive					GBaseWindow_OnActive
#define GScreen_SetActiveStatus				GBaseWindow_SetActiveStatus
#define GScreen_GetActiveStatus				GBaseWindow_GetActiveStatus

#define GScreen_OnCreate					GBaseWindow_OnCreate
#define GScreen_PreDelete					GBaseWindow_PreDelete
#define GScreen_PreKeyPress					GBaseWindow_PreKeyPress
#define GScreen_PreKeyRelease				GBaseWindow_PreKeyRelease
#define GScreen_OnUser						GBaseWindow_OnUser
#define GScreen_PrePress					GBaseWindow_PrePress
#define GScreen_PreRelease					GBaseWindow_PreRelease
#define GScreen_PrePaint					GBaseWindow_PrePaint
#define GScreen_OnTimer						GBaseWindow_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
/* #define	GScreen_SetActiveCoordinate		GBaseWindow_SetActiveCoordinate */
/* #define	GScreen_GetActiveCoordinate		GBaseWindow_GetActiveCoordinate */
/* #define	GScreen_GetNumCoordinate		GBaseWindow_GetNumCoordinate */
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GScreen_OnUpdateDB					GBaseWindow_OnUpdateDB
/* GUIデータベース対応 << */

#define GScreen_IsMousePointInBounds		GBaseWindow_IsMousePointInBounds

GScreen* GWGetScreen( void );
short GWSetActiveCoordinate( short nActive );

#ifdef __cplusplus
};
#endif

#endif /* _GSCREEN_H_ */
