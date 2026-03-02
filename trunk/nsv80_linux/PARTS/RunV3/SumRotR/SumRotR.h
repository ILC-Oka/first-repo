BOOL SUM_InitParts( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL SUM_QuitParts( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL SUM_SetDeviceDefault( void* pHandle, int wParam, void* lParam,	void* pResult);
BOOL SUM_SetDeviceLocal( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL SUM_SetDeviceData(	void* pHandle, int wParam, void* lParam, void* pResult);
#ifndef _LINUX
static BOOL DrawFlicker( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawParts( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
