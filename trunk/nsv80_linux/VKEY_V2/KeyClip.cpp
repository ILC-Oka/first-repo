// @(h) KeyClip.cpp Ver1.1 (Agiliad [NSV3 Porting])

#include "partscommoninclude.h" // [NSV3 Porting]
#include "DATAEXT.H"
#include "StructCmdBtn.h"
#include "VLA_WIN.h"


int StartKeyClip( void *pHandle, rect *pFlame ){
	PPANEL_RUN_GLOBAL	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->pprgGlobal;
	RECT				rBounds;
//	rect				r;

	IPSSGetMyRect( pHandle, &rBounds );
//	set_rect( &r, rBounds.left+2, rBounds.top+2, rBounds.right-2, rBounds.bottom-2 );

	set_rect( pFlame, rBounds.left+2, rBounds.top+2, rBounds.right-2, rBounds.bottom-2 );
	//pprwGlobal->clipFrame = pFlame;  // [NSV3 Porting] : for Build error
	
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif	 
}
