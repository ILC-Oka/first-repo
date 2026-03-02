#ifdef WIN32
#include "windows.h"
#endif/*WIN32*/
#include "genifa.h"
#include "gevent.h"
#include "GPLC_DATATRACE_XGA_GUIState.h"
#include "GPLC_DATATRACE_XGA_GUIStateScreen.h"
#include "GResource.h"
//#ifdef  _RD_DEBUG_
#include <stdio.h>
//#endif/*_RD_DEBUG_*/

//{{GUISTATE_CONDITION
#define GUISTATE_USE 1
//}}GUISTATE_CONDITION

#if		(GUISTATE_USE != 0)
#include "RDState.h"
#include "GUIState/DTCtrl/DTCtrl.h"
#include "GUIState/Protocol/Protocol.h"
#include "GUIState/DTCtrl/DataTraceCtrlMain.h"
#include "GUIState/DTCtrl/DataTraceCtrlMain_def.h"
#include "GUIState/Protocol/ProtocolMain.h"
#include "GUIState/Protocol/ProtocolMain_def.h"
#endif/*(GUISTATE_USE != 0)*/
#include "GDBObject.h"
#include "GDBObject.prc"

static long acMemory0[GMEM_GDRAW_SIZE/4];
static long acMemory1[GMEM_GEVENT_SIZE/4];
static long acMemory2[GMEM_GRESOURCE_SIZE/4];
static long acMemory3[GMEM_GPI_SIZE/4];
static long acMemory4[GMEM_GWIN_SIZE/4];
static long acMemory5[GMEM_GWIN_PANEL_SIZE/4];
static long acMemory6[GMEM_GWIN_PANEL_SIZE/4];
static long acMemory7[GMEM_GWIN_WINDOW_SIZE0/4];
static long acMemory8[GMEM_GWIN_WINDOW_SIZE1/4];
static long acMemory9[GMEM_GWIN_WINDOW_SIZE2/4];
static long acMemory10[GMEM_GWIN_WINDOW_SIZE3/4];
static long acMemory11[GMEM_GWIN_WINDOW_SIZE4/4];
static long acMemory12[GMEM_GWIN_WINDOW_SIZE5/4];
static long acMemory13[GMEM_GWIN_WINDOW_SIZE6/4];
static long acMemory14[GMEM_GWIN_WINDOW_SIZE7/4];
static long acMemory15[GMEM_GWIN_WINDOW_SIZE8/4];
static long acMemory16[GMEM_GWIN_WINDOW_SIZE9/4];
static long acMemory17[GMEM_USER_SIZE/4];

#if		(GUISTATE_USE != 0)
static RDSTATE thisState;
static HRDSTATE hThisState = NULL;
#endif/*(GUISTATE_USE != 0)*/

#include "CommonDataTrace.h"
#include "DevMonCommon.h"

#ifdef WIN32
int APIENTRY WinMain(HINSTANCE hInstance,
                     HINSTANCE hPrevInstance,
                     LPSTR     lpCmdLine,
                     int       nCmdShow )
#else/*WIN32*/
void WinMain(void)
#endif/*WIN32*/
{
 	// TODO: この位置にコードを記述してください。
	GEventMessage msg;
//{{SCREEN_PROPERTY_INFO
GScreenProperty gpScreen={{GSCREEN,1,0,0,1024,768,GW_STYLE_VISIBLE|GW_STYLE_ENABLE|GW_STYLE_CONSUMABLE|GSCREEN_USE_LAYER,NULL,ID_PLANE1},{{FILL_BACK_COLOR,0,0},0},ID_FONT00000,0,NO_DRAW,NO_DRAW,NO_DRAW,NO_DRAW,256,ID_PALETTE00000,1,80,GSCREEN_CURSOR_TYPE_H1};
//}}SCREEN_PROPERTY_INFO

	GMemorySpaceInformation gmsiMemory[18]=
	{
		{GMEM_SPACE_GDRAW,0,{0,0},(char*)acMemory0,GMEM_GDRAW_SIZE,NULL},
		{GMEM_SPACE_GEVENT,0,{0,0},(char*)acMemory1,GMEM_GEVENT_SIZE,NULL},
		{GMEM_SPACE_GRESOURCE,0,{0,0},(char*)acMemory2,GMEM_GRESOURCE_SIZE,NULL},
		{GMEM_SPACE_GPI,0,{0,0},(char*)acMemory3,GMEM_GPI_SIZE,NULL},
		{GMEM_SPACE_GWIN,0,{0,0},(char*)acMemory4,GMEM_GWIN_SIZE,NULL},
		{GMEM_SPACE_GWIN_PANEL,0,{0,0},(char*)acMemory5,GMEM_GWIN_PANEL_SIZE,NULL},
		{GMEM_SPACE_GWIN_PANEL,1,{0,0},(char*)acMemory6,GMEM_GWIN_PANEL_SIZE,NULL},
		{GMEM_SPACE_GWIN_WINDOW,0,{0,0},(char*)acMemory7,GMEM_GWIN_WINDOW_SIZE0,NULL},
		{GMEM_SPACE_GWIN_WINDOW,1,{0,0},(char*)acMemory8,GMEM_GWIN_WINDOW_SIZE1,NULL},
		{GMEM_SPACE_GWIN_WINDOW,2,{0,0},(char*)acMemory9,GMEM_GWIN_WINDOW_SIZE2,NULL},
		{GMEM_SPACE_GWIN_WINDOW,3,{0,0},(char*)acMemory10,GMEM_GWIN_WINDOW_SIZE3,NULL},
		{GMEM_SPACE_GWIN_WINDOW,4,{0,0},(char*)acMemory11,GMEM_GWIN_WINDOW_SIZE4,NULL},
		{GMEM_SPACE_GWIN_WINDOW,5,{0,0},(char*)acMemory12,GMEM_GWIN_WINDOW_SIZE5,NULL},
		{GMEM_SPACE_GWIN_WINDOW,6,{0,0},(char*)acMemory13,GMEM_GWIN_WINDOW_SIZE6,NULL},
		{GMEM_SPACE_GWIN_WINDOW,7,{0,0},(char*)acMemory14,GMEM_GWIN_WINDOW_SIZE7,NULL},
		{GMEM_SPACE_GWIN_WINDOW,8,{0,0},(char*)acMemory15,GMEM_GWIN_WINDOW_SIZE8,NULL},
		{GMEM_SPACE_GWIN_WINDOW,9,{0,0},(char*)acMemory16,GMEM_GWIN_WINDOW_SIZE9,NULL},
		{GMEM_SPACE_USER,0,{0,0},(char*)acMemory17,GMEM_USER_SIZE,NULL}
	};

#if		(GUISTATE_USE != 0)
	static RDST_HANDLER_RET oldState = 0;
#ifdef  _RD_DEBUG_
	static RDST_HANDLER_RET nowState = 0;
	static UINT32 nCnt = 0;
#endif/*_RD_DEBUG_*/
#endif/*(GUISTATE_USE != 0)*/

	GMSetMemorySpace( 18, gmsiMemory );
#ifdef WIN32
	GDInitPlatform( hInstance );
#else/*WIN32*/
	GDInitPlatform( NULL );
#endif/*WIN32*/
	GEInitEvent();
	
//{{GUIDATABASE_INIT
//}}GUIDATABASE_INIT

#if		(GUISTATE_USE != 0)
#ifdef  _RD_DEBUG_
	RDInitDebug(NULL);
#endif/*_RD_DEBUG_*/
	DTCtrlStMachineInit( &thisState );
    hThisState = &thisState;
	SetDTCtrlStateHandle( &thisState );
	oldState = RDSTGetState( hThisState );
#endif/*(GUISTATE_USE != 0)*/

	GWInitGPLC_DATATRACE_XGA_GUIStateScreen( (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen() );
	GWGetVmt( GPLC_DATATRACE_XGA_GUIStateScreen_VMT, (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen())->ImportProperty( (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen(),(GBaseWindowProperty*)&gpScreen );
	GWGetVmt( GPLC_DATATRACE_XGA_GUIStateScreen_VMT, (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen())->Create( (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen(),NULL );

	GWGetVmt( GPLC_DATATRACE_XGA_GUIStateScreen_VMT, (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen())->SetVisibleStatus( (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen(),TRUE );
	while(GWGetVmt( GPLC_DATATRACE_XGA_GUIStateScreen_VMT, (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen())->GetExitStatus(GWGetScreen()) == FALSE){
		if( !GEGetEvent( &msg,-1 ) ){
			continue;
		}
#if		(GUISTATE_USE != 0)
		if( msg.ulMessage >= GM_STATE_EVENT ){
			RDSTDoEvent( hThisState, msg.ulMessage, (RDST_LPARAM)msg.lLParam, (RDST_UPARAM)msg.lUParam );
#ifdef  _RD_DEBUG_
			/* 状態遷移ログ出力処理 */
			nowState = RDSTGetState( hThisState );
			RDOutputDebug( (UINT8*)"DTCtrl", nCnt, oldState, nowState, msg.ulMessage, (RDST_LPARAM)msg.lLParam, (RDST_UPARAM)msg.lUParam, hThisState->divInfo, hThisState->divInfoEntry, hThisState->divInfoExit );
			nCnt++;
			oldState = nowState;
#endif/*_RD_DEBUG_*/
			continue;
		}
#endif/*(GUISTATE_USE != 0)*/
		if( msg.ulMessage == GM_QUIT ){
			GWGetVmt( GPLC_DATATRACE_XGA_GUIStateScreen_VMT, (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen())->SetExitStatus( GWGetScreen(), TRUE );
			break;
		}
		GWGetVmt( GPLC_DATATRACE_XGA_GUIStateScreen_VMT, (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen())->DispatchMessage( (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen(),&msg );
	}

	GWGetVmt( GPLC_DATATRACE_XGA_GUIStateScreen_VMT, (GPLC_DATATRACE_XGA_GUIStateScreen*)GWGetScreen())->Delete( GWGetScreen() );

#if		(GUISTATE_USE != 0)
	RDSTQuit( hThisState );
#ifdef  _RD_DEBUG_
	RDQuitDebug(NULL);
#endif/*_RD_DEBUG_*/
#endif/*(GUISTATE_USE != 0)*/

//{{GUIDATABASE_QUIT
//}}GUIDATABASE_QUIT
	
	GEQuitEvent();
	GDQuitPlatform();

#ifdef WIN32
	return 0;
#endif/*WIN32*/
}

#if		(GUISTATE_USE != 0)
void sendEventToStateMachine(char *szRcvString)
{
#ifdef  _RD_DEBUG_
	unsigned long eventID;
	sscanf(szRcvString, "rdevPost %x", &eventID);

	GESetEvent( GECreateEventMessage( eventID, NULL,  0, 0 ) , FALSE );
#endif/*_RD_DEBUG_*/
}
#endif/*(GUISTATE_USE != 0)*/
