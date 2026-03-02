#define DLL_MAX 100

struct _DllInfo {
	TCHAR dllname[33];				// Part identification name
	HINSTANCE m_hInstanceDll;		// Instance handle
	void* (*IPPINewParts)( void* data );		
	void (*IPPIDeleteParts)( void* pHandle );
	BOOL (*IPPIOnCommand)( void* pHandle, int wParam, void* lParam, void* pResult );
};
typedef struct __IPIHandle {
	int m_dll_number;				// Number of DLLs
	struct _DllInfo DllInfo[DLL_MAX];

	int nAppLanguageCount;
	int nPageDataCount;
}_IPIHandle ,*_PIPIHandle;

typedef struct __IPIPrjHandle {
	_PIPIHandle pHandle;
	TCHAR szPrjName[256];	// full path of the IPP file
	TCHAR szPrjPath[256];	// Screen data storage directory
	TCHAR *szNames;			// screen related file name (format of "name1, name2") storage buffer
	PROJECT_FILE ProjHead;
	TCHAR *szPrjNames;		// Project related file name (format of "name 1, name 2") storage buffer
}_IPIPrjHandle ,*_PIPIPrjHandle;

extern bool InitDll( _PIPIHandle pipiHandle );
extern int LoadPanelProjectData(_TCHAR *pszName, PROJECT_FILE *pProjHead);
extern int SerchIPW(int nStartNo,int *nHitNo,_TCHAR *szPath);
extern int LoadPanelScreenHead(_TCHAR *pszPath, short nNumber, PAGE_FILE_HEAD *pPageHead);
#ifndef _LINUX
extern int LoadPanelScreenAll(_PIPIPrjHandle pHandle , short nNumber,CString &szNames);
#else  /* !OS9000 */
extern int LoadPanelScreenAll(_PIPIPrjHandle pHandle , short nNumber, TCHAR *szNames);
//===================================================
//[NSV3 Porting] declaration of WideCharToMultiByte
//===================================================
int	WideCharToMultiByte(LPCWSTR	lpWideCharStr, int		cchWideChar,LPSTR	lpMultiByteStr, int		cchMultiByte	);
#endif /* !OS9000 */
