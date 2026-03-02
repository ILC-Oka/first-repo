#ifndef _GOBJECT_H_
#define _GOBJECT_H_
#include <genifa.h>
#include <gwin.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GClassMP( GClassName )\
long GClassName##_MessageProcedure( void *pSelf, unsigned short usMessage, long lLParam, long lUParam )\
{\
	if( pSelf == NULL ){\
		return -1;\
	}\
	switch( usMessage ){\
		case GM_DUMMY:\
		break;\

#define GInheritMP( GSuperClass )\
		default:\
			return GSuperClass##_MessageProcedure(	pSelf, usMessage, lLParam, lUParam );\
	}\
	return -1;\
}\

#define GEndClassMP()\
		default:\
			break;\
	}\
	return -1;\
}\

#define GDefMsg( GClassName, message, method )\
		case message:\
			return GWGetVmt( GClassName##_VMT, pSelf)->method( pSelf, usMessage, lLParam, lUParam );\

#define GClassCBMP( GClassName )\
long GClassName##_CallBackMessageProcedure( void *pSelf, unsigned short usMessage, unsigned short usID, long lLParam, long lUParam )\
{\
	if( (pSelf != NULL) && (usMessage == GM_CB_DUMMY) && (usID == 0) && (lLParam == -1) && (lUParam == -1) ){\
	}\

#define GEndClassCBMP()\
	return -1;\
}\

#define GDefCBMsg( GClassName, message, id, method )\
	if( (usMessage == message) && (usID == id) ){\
		return method( pSelf, usMessage, lLParam, lUParam );\
	}\

#define GDef_GM_PAINT(GClassName)\
		case GM_PAINT:\
			{\
				if( GWGetVmt( GClassName##_VMT, pSelf)->PrePaint( pSelf, (GWDC*)lLParam ) == TRUE ){\
					GWGetVmt( GClassName##_VMT, pSelf)->Paint( pSelf, (GWDC*)lLParam );\
				}\
				return TRUE;\
			}\

#define GDef_GM_LBUTTONPRESS(GClassName)\
		case GM_LBUTTONPRESS:\
			{\
				GPoint gptPoint;\
				long lReturnValue = TRUE;\
				memcpy( &gptPoint, &lUParam, sizeof(GPoint) );\
				if( GWGetVmt( GClassName##_VMT, pSelf)->PrePress( pSelf, lLParam, gptPoint,&lReturnValue ) == TRUE ){\
					GWGetVmt( GClassName##_VMT, pSelf)->LButtonPress( pSelf, lLParam, gptPoint );\
				}\
				return TRUE;\
			}\

#define GDef_GM_LBUTTONRELEASE(GClassName)\
		case GM_LBUTTONRELEASE:\
			{\
				GPoint gptPoint;\
				memcpy( &gptPoint, &lUParam, sizeof(GPoint) );\
				if( GWGetVmt( GClassName##_VMT, pSelf)->PreRelease( pSelf, lLParam, gptPoint ) == TRUE ){\
					GWGetVmt( GClassName##_VMT, pSelf)->LButtonRelease( pSelf, lLParam, gptPoint );\
				}\
				return TRUE;\
			}\

#define GDef_GM_RBUTTONPRESS(GClassName)\
		case GM_RBUTTONPRESS:\
			{\
				GPoint gptPoint;\
				long lReturnValue = TRUE;\
				memcpy( &gptPoint, &lUParam, sizeof(GPoint) );\
				if( GWGetVmt( GClassName##_VMT, pSelf)->PrePress( pSelf, lLParam, gptPoint,&lReturnValue ) == TRUE ){\
					GWGetVmt( GClassName##_VMT, pSelf)->RButtonPress( pSelf, lLParam, gptPoint );\
				}\
				return TRUE;\
			}\

#define GDef_GM_RBUTTONRELEASE(GClassName)\
		case GM_RBUTTONRELEASE:\
			{\
				GPoint gptPoint;\
				memcpy( &gptPoint, &lUParam, sizeof(GPoint) );\
				if( GWGetVmt( GClassName##_VMT, pSelf)->PreRelease( pSelf, lLParam, gptPoint ) == TRUE ){\
					GWGetVmt( GClassName##_VMT, pSelf)->RButtonRelease( pSelf, lLParam, gptPoint );\
				}\
				return TRUE;\
			}\

#define GDef_GM_MOUSEMOVE(GClassName)\
		case GM_MOUSEMOVE:\
			{\
				GPoint gptPoint;\
				memcpy( &gptPoint, &lUParam, sizeof(GPoint) );\
				GWGetVmt( GClassName##_VMT, pSelf)->MouseMove( pSelf, lLParam, gptPoint );\
				return TRUE;\
			}\

#define GDef_GM_KEYPRESS(GClassName)\
		case GM_KEYPRESS:\
			{\
				long lReturnValue = TRUE;\
				if( GWGetVmt( GClassName##_VMT, pSelf)->PreKeyPress( pSelf, (unsigned short)lLParam, lUParam, &lReturnValue ) == TRUE){\
					lReturnValue = GWGetVmt( GClassName##_VMT, pSelf)->KeyPress( pSelf, (unsigned short)lLParam, lUParam );\
				}\
				return lReturnValue;\
			}\

#define GDef_GM_KEYRELEASE(GClassName)\
		case GM_KEYRELEASE:\
			{\
				if( GWGetVmt( GClassName##_VMT, pSelf)->PreKeyRelease( pSelf, (unsigned short)lLParam, lUParam ) == TRUE ){\
					GWGetVmt( GClassName##_VMT, pSelf)->KeyRelease( pSelf, (unsigned short)lLParam, lUParam );\
				}\
				return TRUE;\
			}\

#define GDef_GM_TIMER(GClassName)\
		case GM_TIMER:\
			{\
				GWGetVmt( GClassName##_VMT, pSelf)->Timer( pSelf, (unsigned short)lLParam );\
				GWGetVmt( GClassName##_VMT, pSelf)->OnTimer( pSelf, (unsigned short)lLParam );\
				return TRUE;\
			}\

#define GDef_GM_USER(GClassName)\
		case GM_USER:\
			{\
				return GWGetVmt( GClassName##_VMT, pSelf)->User( pSelf, lLParam, lUParam );\
			}\

#define GDef_GM_CHAR(GClassName)\
		case GM_CHAR:\
			{\
				GWGetVmt( GClassName##_VMT, pSelf)->Char( pSelf, (unsigned short)lLParam, lUParam );\
				return TRUE;\
			}\


#define GDef_GM_SHOWPANEL(GClassName)\
		case GM_SHOWPANEL:\
			{\
				return GWGetVmt( GClassName##_VMT, pSelf)->ShowPanel( pSelf, lLParam );\
			}\

#define GDef_GM_SETSTATUS(GClassName)\
		case GM_SETSTATUS:\
			{\
				GWGetVmt( GClassName##_VMT, pSelf)->SetStatus( pSelf, (unsigned char)lLParam );\
				return TRUE;\
			}\

#define GDef_GM_DELETECHILD(GClassName)\
		case GM_DELETECHILD:\
			{\
				GWGetVmt( GClassName##_VMT, pSelf)->DeleteChild( pSelf, (GBaseWindow*)lLParam );\
				return TRUE;\
			}\

#define GDef_GM_SETTRANSFORMBOUNDS(GClassName)\
		case GM_SETTRANSFORMBOUNDS:\
			{\
				return GBaseWindow_SetTransformBounds( pSelf, (GRect*)lLParam );\
			}\

#define GDef_GM_GETTRANSFORMBOUNDS(GClassName)\
		case GM_GETTRANSFORMBOUNDS:\
			{\
				return GBaseWindow_GetTransformBounds( pSelf, (GRect*)lLParam );\
			}\

#define GDef_GM_GETTRANSFORMCLIENTRECT(GClassName)\
		case GM_GETTRANSFORMCLIENTRECT:\
			{\
				return GBaseWindow_GetTransformClientRect( pSelf, (GRect*)lLParam );\
			}\
/* GUIデータベース対応 >> */
/* GUIデータベース 更新通知用	*/
#define GDef_GM_DB_NOTIFY_UPDATE(GClassName)\
		case GM_DB_NOTIFY_UPDATE:\
			{\
				GWGetVmt( GClassName##_VMT, pSelf)->OnUpdateDB( pSelf, (void*)lLParam );\
				return TRUE;\
			}\
/* GUIデータベース対応 << */


typedef struct GObject GObject;

typedef struct GObject_VMT{
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
}GObject_VMT;

struct GObject{
	const GObject_VMT *vmt;
};

/*クラス属性マクロ */
#define GDefClass( GClassName, GSuperClass )\
struct GClassName {\
	GSuperClass gscBase;

#define GDefEnd\
	};

#define GWGetVmt( GVmtClassName, self )\
	((GVmtClassName*)((GObject*)self)->vmt)\

GObject* GWNewGObject( void );	/*  ILC 引数がない場合の宣言修正; */
const GObject_VMT *GWGetGObjectVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGObject( GObject* pSelf );

long GObject_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GObject_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );

#ifdef __cplusplus
};
#endif

#endif /* _GOBJECT_H_ */
