#include "GAction.h"
#include "gbasiccontrol.h"
#include "gbutton.h"
//#include "gcheckbox.h"
#include "glabel.h"
#include "glist.h"
#include "gpicture.h"
//#include "gprogressbar.h"
//#include "gradiobutton.h"
#include "gtextbox.h"
//#include "gtextboxex.h"
//#include "gscrollbarex.h"
//#include "ggrid.h"
#include "gstatictext.h"
#include "gnumbmp.h"
#include "gcachetext.h"
#include "gpanel.h"
#include "gwindow.h"
#include "gscreen.h"
#include "gsvframe.h"
#include "genifa.h"
#include "gwin.h"

/* NULL チェックマクロ */
#ifdef _DEBUG

#define ACTION_OBJ_CHECK( pObject )						\
{														\
	int	nCondition = 1;									\
	if( pObject == NULL ){								\
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);	\
		GDSetGlobalError (GERROR_BAD_PARAMETER);		\
		return;											\
	}													\
}														\

#else/*_DEBUG*/

#define ACTION_OBJ_CHECK( pObject )						\
{														\
	if( pObject == NULL ){								\
		GDSetGlobalError (GERROR_BAD_PARAMETER);		\
		return;											\
	}													\
}														\

#endif/*_DEBUG*/

/*
 *	<summary>		:	ページポインタとフレームのIDおよび、フレームのパネルNoより、フレームパネルのポインタを返す
 *
 *	<parameter>		:	(i)GPanel* pPanel				:パネル/ウィンドウのポインタ
 *						(i)short usFrameid		 		:フレームID
 *						(i)unsigned short usFramePageNo :フレームのパネルNo
 *
 *	<return>		:	フレームパネルのポインタ(0以外)		:成功
 *						NULL								:失敗(引数不正 or フレームパネルが存在しない)
 *
 *	<description>	:	ページポインタとフレームのIDおよび、フレームのパネルNoより、フレームパネルのポインタを返す
 *						オブジェクトが取得できないときはNULLを返す
 *
 *
 */
GPanel* GSGetFramePanel( GPanel* pPanel ,short usFrameid,unsigned short usFramePageNo )
{
	GSVFrame *pSvFrame; /*ビューフレーム（親）オブジェクト*/
	pSvFrame = (GSVFrame *)GWGetVmt( GPanel_VMT, pPanel )->GetChild( pPanel, usFrameid);
	return (GPanel *)GWGetVmt( GPanel_VMT, pSvFrame )->GetChild( pSvFrame, usFramePageNo);
}

/*
 *	<summary>		:	パネル/ウィンドウNoとコントロールIDから、オブジェクトのポインタを返す
 *
 *	<parameter>		:	(i)unsigned short usPangeId		:パネル/ウィンドウのページ
 *						(i)unsigned short usChild 		:コントロールID
 *
 *	<return>		:	コントロールのポインタ(0以外)		:成功
 *						NULL								:失敗(引数不正 or パネル/ウィンドウが存在しない)
 *
 *	<description>	:	パネル/ウィンドウNoとコントロールIDから、コントロールのポインタを返す
 *						パネル/ウィンドウが存在しないときは、オブジェクトが取得できないので
 *						NULLを返す
 *
 *
 */
GBaseWindow* GSGetPageChild( unsigned short usPageNo,short usFrameid,unsigned short usFramePageNo, unsigned short usChild )
{
	GScreen *	pScreen = (GScreen *)GWGetScreen();
	GFrame *	pFrame;
	GPanel *	pPanel;
	GBaseWindowList *	pWindowList;
	GBaseWindow *		pWindow;
	void *				pvItem;

	/* パネルオブジェクトを取得			*/
	pPanel = GWGetVmt(GScreen_VMT, pScreen)->GetPanel(pScreen);
	if( pPanel == NULL ){
		return NULL;
	}

	/* 現在表示中のパネルかどうか確認 */
	if( GWGetVmt( GPanel_VMT, pPanel)->GetID( pPanel ) == ( usPageNo - GUSERWINDOW_BASE + 1 ) ){
		/* 開いているパネルと一致したので、対応するコントロールを返す */
		if( usFrameid != -1 ){
			pPanel = GSGetFramePanel( pPanel, usFrameid ,usFramePageNo);
		}
		 return (GBaseWindow *)GWGetVmt( GPanel_VMT, pPanel )->GetChildAt( pPanel, usChild);
	}

	/* ウィンドウリストを取得			*/
	pFrame = GWGetVmt(GScreen_VMT, pScreen)->GetFrame(pScreen);
	pWindowList = GWGetVmt(GFrame_VMT, pFrame)->GetChildList(pFrame);
	/* ウィンドウリスト検索				*/
	pvItem = FindLastItemGBaseWindowList(pWindowList);
	if(pvItem != NULL) {
		while((pvItem = FindPrevItemGBaseWindowList(pWindowList, pvItem, &pWindow)) != NULL) {
			pPanel = GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
			if( GWGetVmt( GPanel_VMT, pPanel)->GetType( pPanel ) == usPageNo ){
				pWindow = (GBaseWindow *)GWGetVmt( GWindow_VMT, pWindow )->GetPanel( (GWindow *)pWindow );
				/* 開いているウィンドウと一致したので、対応するコントロールを返す */
				if( usFrameid != -1 ){
					pWindow = (GBaseWindow *)GSGetFramePanel( (GPanel *)pWindow, usFrameid ,usFramePageNo);
				}
				 return (GBaseWindow *)GWGetVmt( GPanel_VMT, pWindow )->GetChildAt( pWindow, usChild);
			}
		}
	}

	/* 対象のパネル・ウィンドウを発見できず */
	return NULL;
}

/*
 *	<summary>		:	パネル/ウィンドウNoから、ページのポインタを返す
 *
 *	<parameter>		:	(i)unsigned short usPangeId		:パネル/ウィンドウのページ
 *
 *	<return>		:	ページのポインタ(0以外)		:成功
 *						NULL								:失敗(引数不正 or パネル/ウィンドウが存在しない)
 *
 *	<description>	:	パネル/ウィンドウNoから、ページのポインタを返す
 *						パネル/ウィンドウが存在しないときは、オブジェクトが取得できないので
 *						NULLを返す
 *
 *
 */
GPanel* GSGetPageNo( unsigned short usPageNo,short usFrameid,unsigned short usFramePageNo)
{
	GScreen *	pScreen = (GScreen *)GWGetScreen();
	GFrame *	pFrame;
	GPanel *	pPanel;
	GBaseWindowList *	pWindowList;
	GBaseWindow *		pWindow;
	void *				pvItem;

	/* パネルオブジェクトを取得			*/
	pPanel = GWGetVmt(GScreen_VMT, pScreen)->GetPanel(pScreen);
	if( pPanel == NULL ){
		return NULL;
	}

	/* 現在表示中のパネルかどうか確認 */
	if( GWGetVmt( GPanel_VMT, pPanel)->GetID( pPanel ) == ( usPageNo - GUSERWINDOW_BASE + 1 ) ){
		/* 開いているパネルと一致したので、対応するコントロールを返す */
		if( usFrameid != -1 ){
			pPanel = GSGetFramePanel( pPanel, usFrameid ,usFramePageNo);
		}
		 return (GPanel *)pPanel;
	}

	/* ウィンドウリストを取得			*/
	pFrame = GWGetVmt(GScreen_VMT, pScreen)->GetFrame(pScreen);
	pWindowList = GWGetVmt(GFrame_VMT, pFrame)->GetChildList(pFrame);
	/* ウィンドウリスト検索				*/
	pvItem = FindLastItemGBaseWindowList(pWindowList);
	if(pvItem != NULL) {
		while((pvItem = FindPrevItemGBaseWindowList(pWindowList, pvItem, &pWindow)) != NULL) {
			pPanel = GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
			if( GWGetVmt( GPanel_VMT, pPanel)->GetType( pPanel ) == usPageNo ){
				/* 開いているウィンドウと一致したので、対応するコントロールを返す */
				if( usFrameid != -1 ){
					pWindow = (GBaseWindow *)GSGetFramePanel( (GPanel *)pWindow, usFrameid ,usFramePageNo);
				}
				 return (GPanel *)pWindow;
			}
		}
	}

	/* 対象のパネル・ウィンドウを発見できず */
	return NULL;
}

/*
 *	<summary>		:	パネル/ビューフレーム情報から、ページのポインタを返す
 *
 *	<parameter>		:	(i)unsigned short usPangeId		:パネル/ウィンドウのページ
 *
 *	<return>		:	ページのポインタ(0以外)		:成功
 *						NULL								:失敗(引数不正 or パネル/ウィンドウが存在しない)
 *
 *	<description>	:	パネル/ウィンドウNoから、ページのポインタを返す
 *						パネル/ウィンドウが存在しないときは、オブジェクトが取得できないので
 *						NULLを返す
 *
 *
 */
GPanel* GSGetPanel( unsigned short usPageNo,short usFrameid,unsigned short usFramePageNo)
{
	GScreen *	pScreen = (GScreen *)GWGetScreen();
	GPanel *	pPanel;

	/* パネルオブジェクトを取得			*/
	pPanel = GWGetVmt(GScreen_VMT, pScreen)->GetPanel(pScreen);
	if( pPanel == NULL ){
		return NULL;
	}

	/* 現在表示中のパネルかどうか確認 */
	if( GWGetVmt( GPanel_VMT, pPanel)->GetID( pPanel ) == ( usPageNo - GUSERWINDOW_BASE + 1 ) ){
		/* 開いているパネルと一致したので、対応するコントロールを返す */
		if( usFrameid != -1 ){
			pPanel = GSGetFramePanel( pPanel, usFrameid ,usFramePageNo);
		}
		 return (GPanel *)pPanel;
	}

	/* 対象のパネル・ウィンドウを発見できず */
	return NULL;
}

/*
 *	<summary>		:	ウィンドウ/ビューフレーム情報からから、ページのポインタを返す
 *
 *	<parameter>		:	(i)unsigned short usPangeId		:パネル/ウィンドウのページ
 *
 *	<return>		:	ページのポインタ(0以外)		:成功
 *						NULL								:失敗(引数不正 or パネル/ウィンドウが存在しない)
 *
 *	<description>	:	パネル/ウィンドウNoから、ページのポインタを返す
 *						パネル/ウィンドウが存在しないときは、オブジェクトが取得できないので
 *						NULLを返す
 *
 *
 */
GPanel* GSGetWindow( unsigned short usPageNo,short usFrameid,unsigned short usFramePageNo)
{
	GScreen *	pScreen = (GScreen *)GWGetScreen();
	GFrame *	pFrame;
	GBaseWindowList *	pWindowList;
	GBaseWindow *		pWindow;
	GPanel *			pPanel;
	void *				pvItem;

	/* ウィンドウリストを取得			*/
	pFrame = GWGetVmt(GScreen_VMT, pScreen)->GetFrame(pScreen);
	pWindowList = GWGetVmt(GFrame_VMT, pFrame)->GetChildList(pFrame);
	/* ウィンドウリスト検索				*/
	pvItem = FindLastItemGBaseWindowList(pWindowList);
	if(pvItem != NULL) {
		while((pvItem = FindPrevItemGBaseWindowList(pWindowList, pvItem, &pWindow)) != NULL) {
			pPanel = GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
			if( GWGetVmt( GPanel_VMT, pPanel)->GetType( pPanel ) == usPageNo ){
				/* 開いているウィンドウと一致したので、対応するコントロールを返す */
				if( usFrameid != -1 ){
					pWindow = (GBaseWindow *)GSGetFramePanel( (GPanel *)pWindow, usFrameid ,usFramePageNo);
				}
				 return (GPanel *)pWindow;
			}
		}
	}

	/* 対象のパネル・ウィンドウを発見できず */
	return NULL;
}


/*
 *	<summary>		:	スクリーンのポインタを返す
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクリーンのポインタ(0以外)		:成功
 *
 *	<description>	:	スクリーンのポインタを返す
 *
 *
 */
GScreen* GSGetScreen( void )
{
	return  (GScreen *)GWGetScreen();
}

void GActSetVisibleStatus(void* pObject)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GBaseWindow_VMT, pObject )->SetVisibleStatus( pObject , TRUE );
}
void GActSetHiddenStatus(void* pObject)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GBaseWindow_VMT, pObject )->SetVisibleStatus( pObject , FALSE );
}
void GActSetSize(void* pObject, short param1, short param2)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GRect gRect;
		GWGetVmt( GBaseWindow_VMT, pObject )->GetBounds( pObject, &gRect );
		gRect.nXmax = gRect.nXmin + param1 -1;
		gRect.nYmax = gRect.nYmin + param2 -1;

		GWGetVmt( GBaseWindow_VMT, pObject )->AddRefreshRect( pObject, NULL, GW_REFRESH_BGERASE );
		GWGetVmt( GBaseWindow_VMT, pObject )->SetBounds( pObject , &gRect );
		GWGetVmt( GBaseWindow_VMT, pObject )->AddRefreshRect( pObject, NULL, GW_REFRESH_BGNOERASE );
	}
}
void GActSetPosition(void* pObject, short param1, short param2)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GRect gRect;
		int w,h;
		GWGetVmt( GBaseWindow_VMT, pObject )->GetBounds( pObject, &gRect );
		w = gRect.nXmax - gRect.nXmin;
		h = gRect.nYmax - gRect.nYmin;

		gRect.nXmin = param1;
		gRect.nYmin = param2;
		gRect.nXmax = param1+w;
		gRect.nYmax = param2+h;

		GWGetVmt( GBaseWindow_VMT, pObject )->AddRefreshRect( pObject, NULL, GW_REFRESH_BGERASE );
		GWGetVmt( GBaseWindow_VMT, pObject )->SetBounds( pObject , &gRect );
		GWGetVmt( GBaseWindow_VMT, pObject )->AddRefreshRect( pObject, NULL, GW_REFRESH_BGNOERASE );
	}
}
void GActPanelSetBackGroundImageID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GDesign* pDesign;
		pDesign = GWGetVmt( GPanel_VMT, pObject )->GetBackGroundDesign( pObject );
		pDesign->usImageID = param1; /*イメージリソースIDを指定*/
		GWGetVmt( GPanel_VMT, pObject )->SetBackGroundDesign( pObject, pDesign );
		GWGetVmt( GPanel_VMT, pObject )->AddRefreshRect( pObject, NULL, FALSE );
	}
}
void GActWindowSetBackGroundImageID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GDesign* pDesign;
		GPanel* pPanel;
		pPanel = GWGetVmt( GWindow_VMT, pObject )->GetPanel( pObject );
		pDesign = GWGetVmt( GPanel_VMT, pPanel )->GetBackGroundDesign( pPanel );
		pDesign->usImageID = param1; /*イメージリソースIDを指定*/
		GWGetVmt( GPanel_VMT, pPanel )->SetBackGroundDesign( pPanel, pDesign );
		GWGetVmt( GPanel_VMT, pPanel )->AddRefreshRect( pPanel, NULL, FALSE );
	}
}
void GActPictureSetStatus(void* pObject, unsigned char param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GPicture_VMT, pObject )->SetStatus( pObject, param1 );
}
void GActButtonSetStringID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GButton_VMT, pObject )->SetStringID( pObject, param1 );
}
void GActCacheTextSetStringID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GCacheText_VMT, pObject )->SetStringID( pObject, param1 );
}
/*void GActCheckBoxSetStringID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GCheckBox_VMT, pObject )->SetStringID( pObject, param1 );
}*/
void GActLabelSetStringID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GLabel_VMT, pObject )->SetStringID( pObject, param1 );
}
void GActPictureSetStringID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GPicture_VMT, pObject )->SetStringID( pObject, param1 );
}
/*void GActRadioButtonSetStringID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GRadioButton_VMT, pObject )->SetStringID( pObject, param1 );
}*/
void GActStaticTextSetStringID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GStaticText_VMT, pObject )->SetStringID( pObject, param1 );
}
void GActCacheTextSetString(void* pObject, GTCHAR* param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GCacheText_VMT, pObject )->SetString( pObject, param1 );
}
void GActNumBitMapSetString(void* pObject, GTCHAR* param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GNumbmp_VMT, pObject )->SetNumberString( pObject, param1 );
}
void GActStaticTextSetString(void* pObject, GTCHAR* param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GStaticText_VMT, pObject )->SetString( pObject, param1 );
}
/*void GActTextBoxExSetString(void* pObject, GTCHAR* param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GTextBoxEx_VMT, pObject )->SetString( pObject, param1 );
}*/
void GActTextSetString(void* pObject, GTCHAR* param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GTextBox_VMT, pObject )->SetString( pObject, param1 );
}
/*void GActProgressBarSetValue(void* pObject, short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GProgressBar_VMT, pObject )->SetValue( pObject, param1 );
}*/
void GActTextBoxSetValue(void* pObject, unsigned char param1, unsigned char param2, long param3)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GValue gValue;
		switch( param1 ){
			case GTEXT_TYPE_SHORT:
				gValue.nValue = (short)param3;
				break;
			case GTEXT_TYPE_USHORT:
				gValue.usValue = (unsigned short)param3;
				break;
			case GTEXT_TYPE_LONG:
				gValue.lValue = (long)param3;
				break;
			case GTEXT_TYPE_ULONG:
				gValue.ulValue = (unsigned long)param3;
				break;
	#ifndef PROHIBIT_FLOATING_DECIMAL
			case GTEXT_TYPE_FLOAT:
				gValue.fValue = (float)param3;
				break;
	#endif
			default:
				return;
		}
		GWGetVmt( GTextBox_VMT, pObject )->SetTextType( pObject, param1 );
		GWGetVmt( GTextBox_VMT, pObject )->SetFormatID( pObject, param2 );
		GWGetVmt( GTextBox_VMT, pObject )->SetValue( pObject, gValue );
	}
}
void GActPanelSetBackGroundColor(void* pObject, unsigned long param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GDesign* pDesign;
		pDesign = GWGetVmt( GPanel_VMT, pObject )->GetBackGroundDesign( pObject );
		pDesign->gbBrush.gcBackColor = param1; /*背景色を指定*/
		GWGetVmt( GPanel_VMT, pObject )->SetBackGroundDesign( pObject, pDesign );
		GWGetVmt( GPanel_VMT, pObject )->AddRefreshRect( pObject, NULL, FALSE );
	}
}
void GActWindowSetBackGroundColor(void* pObject, unsigned long param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
	GDesign* pDesign;
	GPanel* pPanel;
	pPanel = GWGetVmt( GWindow_VMT, pObject )->GetPanel( pObject );
	pDesign = GWGetVmt( GPanel_VMT, pPanel )->GetBackGroundDesign( pPanel );
	pDesign->gbBrush.gcBackColor = param1; /*背景色を指定*/
	GWGetVmt( GPanel_VMT, pPanel )->SetBackGroundDesign( pPanel, pDesign );
	GWGetVmt( GPanel_VMT, pPanel )->AddRefreshRect( pPanel, NULL, FALSE );
	}
}
void GActSVFrameShowPanel(void* pObject, unsigned char param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GSVFrame_VMT, pObject )->ShowPanel( pObject, param1 );
}
void GActScreenShowPanel(void* pObject, long param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GScreen_VMT, GWGetScreen() )->ShowPanel( GWGetScreen(), param1 );
}
void GActScreenOpenWindow(void* pObject, long param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GScreen_VMT, GWGetScreen() )->CreateGWindow( GWGetScreen(), param1 );
}
void GActScreenCloseWindow(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GFrame *pFrame = NULL;
		GWindow *pWindow = NULL;
		GPanel *pPanel = NULL;

		pFrame = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetFrame( GWGetScreen() );
		if( pFrame ){
			pWindow = (GWindow*)GWGetVmt( GFrame_VMT, pFrame )->GetChild( pFrame, (unsigned short)( param1 +1) );
			if( pWindow ){
				pPanel = (GPanel*)GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
				GWGetVmt( GPanel_VMT, pPanel )->Close( pPanel );
			}
		}
	}
}
void GActScreenCloseAllWindow(void* pObject)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GScreen *pScreen = (GScreen *)GWGetScreen();
		GFrame *pFrame;
		GPanel *pPanel;
		GBaseWindowList *pWindowList;
		GBaseWindow *pWindow;
		void *pvItem;


		/* ウィンドウリストを取得			*/
		pFrame = GWGetVmt(GScreen_VMT, pScreen)->GetFrame(pScreen);
		if( pFrame ){
			pWindowList = GWGetVmt(GFrame_VMT, pFrame)->GetChildList(pFrame);
			if( ( pvItem = FindLastItemGBaseWindowList( pWindowList ) ) == NULL ){
				return;
			}
			/* ウィンドウリスト検索				*/
			while( (pvItem = FindPrevItemGBaseWindowList( pWindowList, pvItem, &pWindow )) != NULL ){
				pPanel = (GPanel*)GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
				GWGetVmt( GWindow_VMT, (GWindow*)pPanel )->Close( (GWindow*)pPanel );
			}
		}
	}
}
void GActSetLocale(void* pObject, unsigned char param1)
{
	ACTION_OBJ_CHECK( pObject );
	GRCSetLocale( param1 );
	GWGetVmt( GBaseWindow_VMT, GWGetScreen() )->AddRefreshRect( GWGetScreen(), NULL, FALSE );
}
void GActButtonSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GButton_VMT, pObject )->SetBorderID( pObject, param1 );
}
/*void GActCheckBoxSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GCheckBox_VMT, pObject )->SetBorderID( pObject, param1 );
}*/
/*void GActGridSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GGrid_VMT, pObject )->SetBorderID( pObject, param1 );
}*/
void GActHScrollSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GScrollBar_VMT, pObject )->SetBorderID( pObject, param1 );
}
void GActListSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GList_VMT, pObject )->SetBorderID( pObject, param1 );
}
void GActPictureSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GPicture_VMT, pObject )->SetBorderID( pObject, param1 );
}
/*void GActRadioButtonSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GRadioButton_VMT, pObject )->SetBorderID( pObject, param1 );
}*/
void GActStaticTextSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GStaticText_VMT, pObject )->SetBorderID( pObject, param1 );
}
/*void GActTextBoxExSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GTextBoxEx_VMT, pObject )->SetBorderID( pObject, param1 );
}*/
void GActTextBoxSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GTextBox_VMT, pObject )->SetBorderID( pObject, param1 );
}
void GActVScrollSetBorderID(void* pObject, unsigned short param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GScrollBar_VMT, pObject )->SetBorderID( pObject, param1 );
}
void GActSetEnableStatus(void* pObject)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GBaseWindow_VMT, pObject )->SetEnableStatus( pObject , TRUE );
}
void GActSetDisableStatus(void* pObject)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GBaseWindow_VMT, pObject )->SetEnableStatus( pObject , FALSE );
}
void GActDiectWrite(void* pObject, GTCHAR* param1)
{

}
void GActButtonSetStringColor(void* pObject, unsigned long param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GCaption *pCaption;

		/* キャプション状態取得*/
		pCaption = GWGetVmt( GButton_VMT, pObject )->GetCaption( pObject );
		pCaption->gcColor = param1; /*色を変更　*/
		GWGetVmt( GButton_VMT, pObject )->SetCaption( pObject, pCaption );
	}
}
//void GActCheckBoxSetStringColor(void* pObject, unsigned long param1)
//{
//	ACTION_OBJ_CHECK( pObject );
//	{
//		GCaption *pCaption;
//
//		/* キャプション状態取得*/
//		pCaption = GWGetVmt( GCheckBox_VMT, pObject )->GetCaption( pObject );
//		pCaption->gcColor = param1; /*色を変更　*/
//		GWGetVmt( GCheckBox_VMT, pObject )->SetCaption( pObject, pCaption );
//	}
//}
void GActLabelSetStringColor(void* pObject, unsigned long param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GCaption *pCaption;

		/* キャプション状態取得*/
		pCaption = GWGetVmt( GLabel_VMT, pObject )->GetCaption( pObject );
		pCaption->gcColor = param1; /*色を変更　*/
		GWGetVmt( GLabel_VMT, pObject )->SetCaption( pObject, pCaption );
	}
}
void GActPictureSetStringColor(void* pObject, unsigned long param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GCaption *pCaption;

		/* キャプション状態取得*/
		pCaption = GWGetVmt( GPicture_VMT, pObject )->GetCaption( pObject );
		pCaption->gcColor = param1; /*色を変更　*/
		GWGetVmt( GPicture_VMT, pObject )->SetCaption( pObject, pCaption );
	}
}
//void GActRadioButtonSetStringColor(void* pObject, unsigned long param1)
//{
//	ACTION_OBJ_CHECK( pObject );
//	{
//		GCaption *pCaption;
//
//		/* キャプション状態取得*/
//		pCaption = GWGetVmt( GRadioButton_VMT, pObject )->GetCaption( pObject );
//		pCaption->gcColor = param1; /*色を変更　*/
//		GWGetVmt( GRadioButton_VMT, pObject )->SetCaption( pObject, pCaption );
//	}
//}
void GActStaticTextSetStringColor(void* pObject, unsigned long param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GCaption *pCaption;

		/* キャプション状態取得*/
		pCaption = GWGetVmt( GStaticText_VMT, pObject )->GetCaption( pObject );
		pCaption->gcColor = param1; /*色を変更　*/
		GWGetVmt( GStaticText_VMT, pObject )->SetCaption( pObject, pCaption );
	}
}
//void GActTextBoxExSetStringColor(void* pObject, unsigned long param1)
//{
//	ACTION_OBJ_CHECK( pObject );
//	{
//		GCaption *pCaption;
//
//		/* キャプション状態取得*/
//		pCaption = GWGetVmt( GTextBoxEx_VMT, pObject )->GetCaption( pObject );
//		pCaption->gcColor = param1; /*色を変更　*/
//		GWGetVmt( GTextBoxEx_VMT, pObject )->SetCaption( pObject, pCaption );
//	}
//}
void GActTextSetStringColor(void* pObject, unsigned long param1)
{
	ACTION_OBJ_CHECK( pObject );
	{
		GCaption *pCaption;

		/* キャプション状態取得*/
		pCaption = GWGetVmt( GTextBox_VMT, pObject )->GetCaption( pObject );
		pCaption->gcColor = param1; /*色を変更　*/
		GWGetVmt( GTextBox_VMT, pObject )->SetCaption( pObject, pCaption );
	}
}
void GActControlStartTimer(void* pObject, unsigned short param1, unsigned long param2)
{
	ACTION_OBJ_CHECK( pObject );
		GESetTimer( pObject, param1, param2 );
}
void GActControlStopTimer(void* pObject, short param1)
{
	ACTION_OBJ_CHECK( pObject );
		GEKillTimer( pObject, param1 );
}
void GActPanelStopTimer(void* pObject, short param1)
{
	ACTION_OBJ_CHECK( pObject );
		GEKillTimer( pObject, param1 );
}
void GActWindowStopTimer(void* pObject, short param1)
{
	ACTION_OBJ_CHECK( pObject );
		GEKillTimer( pObject, param1 );
}
void GActPanelStartTimer(void* pObject, unsigned short param1, unsigned long param2)
{
	ACTION_OBJ_CHECK( pObject );
		GESetTimer( pObject, param1, param2 );
}
void GActWindowStartTimer(void* pObject, unsigned short param1, unsigned long param2)
{
	ACTION_OBJ_CHECK( pObject );
		GESetTimer( pObject, param1, param2 );
}
void GActScreenStopTimer(void* pObject, short param1)
{
	ACTION_OBJ_CHECK( pObject );
		GEKillTimer( pObject, param1 );
}
void GActScreenStartTimer(void* pObject, unsigned short param1, unsigned long param2)
{
	ACTION_OBJ_CHECK( pObject );
		GESetTimer( pObject, param1, param2 );
}
void GActButtonSetStatus(void* pObject, unsigned char param1)
{
	ACTION_OBJ_CHECK( pObject );
	GWGetVmt( GButton_VMT, pObject )->SetStatus( pObject, param1 );
}
