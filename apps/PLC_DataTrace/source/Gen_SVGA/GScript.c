#include <stdlib.h>
#include <string.h>
//#include "gbasiccontrol.h"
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
#include "gevent.h"
#include "GResource.h"
#include "GControlID.h"
#include "GPLC_DATATRACE_SVGA_GUIStateScreen.h"
#include "GScript.h"
#include "GDBObject.h"

/*{{_GUI_SCRIPT_FUNC(GSCRScript00000)_*/
/* GUISCRScript00000 */
void GSCRScript00000( void *pSelf )
{
	/*{{_GUI_SCRIPT_ACTION_*/
	GActScreenOpenWindow( GSGetScreen(),2);
	/*}}_GUI_SCRIPT_ACTION_*/
	return;
}
/*}}_GUI_SCRIPT_FUNC(GSCRScript00000)_*/
/*{{_GUI_SCRIPT_FUNC(GSCRScript00001)_*/
/* GUISCRScript00001 */
void GSCRScript00001( void *pSelf )
{
	/*{{_GUI_SCRIPT_ACTION_*/
	GActSVFrameShowPanel( GSGetPageChild( GPANEL00001 , -1, 0 ,IDX_GPANEL00001_FRAME00001 ),0);
	/*}}_GUI_SCRIPT_ACTION_*/
	return;
}
/*}}_GUI_SCRIPT_FUNC(GSCRScript00001)_*/
/*{{_GUI_SCRIPT_FUNC(GSCRScript00002)_*/
/* GUISCRScript00002 */
void GSCRScript00002( void *pSelf )
{
	/*{{_GUI_SCRIPT_ACTION_*/
	GActSVFrameShowPanel( GSGetPageChild( GPANEL00001 , -1, 0 ,IDX_GPANEL00001_FRAME00001 ),1);
	/*}}_GUI_SCRIPT_ACTION_*/
	return;
}
/*}}_GUI_SCRIPT_FUNC(GSCRScript00002)_*/
/*{{_GUI_SCRIPT_FUNC(GSCRScript00003)_*/
/* GUISCRScript00003 */
void GSCRScript00003( void *pSelf )
{
	/*{{_GUI_SCRIPT_ACTION_*/
	GActSVFrameShowPanel( GSGetPageChild( GPANEL00001 , -1, 0 ,IDX_GPANEL00001_FRAME00001 ),2);
	/*}}_GUI_SCRIPT_ACTION_*/
	return;
}
/*}}_GUI_SCRIPT_FUNC(GSCRScript00003)_*/
/*{{_GUI_SCRIPT_FUNC(GSCRScript00004)_*/
/* SCRGUIScript00004 */
void GSCRScript00004( void *pSelf )
{
	/*{{_GUI_SCRIPT_ACTION_*/
	GActSVFrameShowPanel( GSGetPageChild( GPANEL00001 , -1, 0 ,IDX_GPANEL00001_FRAME00001 ),3);
	/*}}_GUI_SCRIPT_ACTION_*/
	return;
}
/*}}_GUI_SCRIPT_FUNC(GSCRScript00004)_*/
/*{{_GUI_SCRIPT_FUNC(GSCRScript00005)_*/
/* SCRGUIScript00005 */
void GSCRScript00005( void *pSelf )
{
	/*{{_GUI_SCRIPT_ACTION_*/
	GActScreenOpenWindow( GSGetScreen(),3);
	/*}}_GUI_SCRIPT_ACTION_*/
	return;
}
/*}}_GUI_SCRIPT_FUNC(GSCRScript00005)_*/
/*{{_GUI_SCRIPT_FUNC(GSCRScript00006)_*/
/* SCRGUIScript00006 */
void GSCRScript00006( void *pSelf )
{
	/*{{_GUI_SCRIPT_ACTION_*/
	GActScreenOpenWindow( GSGetScreen(),4);
	/*}}_GUI_SCRIPT_ACTION_*/
	return;
}
/*}}_GUI_SCRIPT_FUNC(GSCRScript00006)_*/
