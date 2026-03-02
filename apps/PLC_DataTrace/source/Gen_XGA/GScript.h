#ifndef _GSCRIPT_H_
#define _GSCRIPT_H_
#include "GAction.h"

#include <gbasewindow.h>

/* 関数プロトタイプ宣言 */
GBaseWindow* GetPageChild( unsigned short usPangeId, unsigned short usChild );

/*{{_GUI_SCRIPT_FUNC_DECLARE_*/
void GSCRScript00000( void *pSelf );	/* GUISCRScript00000 */
void GSCRScript00001( void *pSelf );	/* GUISCRScript00001 */
void GSCRScript00002( void *pSelf );	/* GUISCRScript00002 */
void GSCRScript00003( void *pSelf );	/* GUISCRScript00003 */
void GSCRScript00004( void *pSelf );	/* SCRGUIScript00004 */
void GSCRScript00005( void *pSelf );	/* SCRGUIScript00005 */
void GSCRScript00006( void *pSelf );	/* SCRGUIScript00006 */
/*}}_GUI_SCRIPT_FUNC_DECLARE_*/

#endif/*_GSCRIPT_H_*/
