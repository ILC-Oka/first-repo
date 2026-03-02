/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#ifndef _FPIDEBUG_H_
#define _FPIDEBUG_H_

#ifdef __cplusplus
extern "C" {
#endif

RDST_RESULT FPIInitDebug( void *pInitParam );
RDST_RESULT FPIQuitDebug( void *pQuitParam );
RDST_RESULT FPIOutputDebug( UINT8* lpszModeName, UINT32 ulCnt, RDST_HDLR_RET oldSt, RDST_HDLR_RET nowSt, RDST_EVENT_ID event,  RDST_LPARAM lpLParam, RDST_UPARAM upUParam, INT32 divInfo, INT32 divInfoEntry, INT32 divInfoExit );
RDST_RESULT FPIPrintDebug( UINT8* lpszString );

#ifdef __cplusplus
};
#endif

#endif /* _FPIDEBUG_H_ */
