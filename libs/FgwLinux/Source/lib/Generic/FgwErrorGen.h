/*
 *	Copyright (c) 1995,96-2000 OMRON Corporation.
 *	All rights reserved.
 */

#ifndef _FGWERRORGEN_H_
#define _FGWERRORGEN_H_

#include <Fgw/FgwError.h>

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/


#ifndef __QNX__
#define Fins_setLastError(dwCode)		SetLastError(dwCode)
#else //ifndef QNX
#define Fins_setLastError(dwCode)		FgwError_setLastError(dwCode)
#endif //ifndef __QNX__

/*
;-----------------------------------------------------------------------------
; Fins_getLastError()
;=============================================================================
*/
#ifndef __QNX__
#define Fins_getLastError()				GetLastError() 
#else //ifndef __QNX__
#define Fins_getLastError()				FgwError_getLastError() 
#endif //ifndef __QNX__

#ifdef __QNX__
//===================================
//	UTILITY MACROS
//===================================
#define mFgwError_pushGenError( code )	\
			mFgwErrorStack_push( \
						gFgwError,\
						eFgwErrorType_Gen, \
						code, \
						NULL \
						)

#endif /*__QNX__*/

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif	//_FGWERRORGEN_H_
