BOOL PBC_InitParts( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL PBC_QuitParts( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL PBC_SetDeviceDefault( void* pHandle, int wParam, void* lParam,	void* pResult);
BOOL PBC_SetDeviceLocal( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL PBC_SetDeviceData(	void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawFlicker( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawParts( void* pHandle, int wParam, void* lParam, void* pResult);

/*****************************************************************************/
/* ﾃﾞｰﾀﾌﾞﾛｯｸ制御用関数 */
short DblkEvent( void *, PPANEL_BUTTON3_RUN );

