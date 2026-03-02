/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#ifndef _FPIERROR_H_
#define _FPIERROR_H_

#include "rdstate.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _RD_DEBUG_   /* デバッグ版 */
void FPIAbortError( UINT16 usErrorCode, UINT8 *pszFileName, UINT32 ulLine);
#define FABORTERROR( usErrorCode) { FPIAbortError(usErrorCode, __FILE__, __LINE__ ); }
#else	/* リリース版 */
#define FABORTERROR( usErrorCode) {}
#endif

#ifdef __cplusplus
};
#endif

#endif /* _FPIERROR_H_ */
