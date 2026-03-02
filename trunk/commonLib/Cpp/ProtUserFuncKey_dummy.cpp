#include "runv3commoninclude.h"
#include "ProtUserFuncKey.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

short OmKeyInit(void*)
{
	return 0;
}

short FNC_VK_GetDllInfo(HWND, HINSTANCE, short*, short*, short*)
{
	return 0;
}

short FNC_VK_GetPartsInfo(HWND, HINSTANCE, short, _TCHAR*, _TCHAR*, DWORD*)
{
	return 0;
}

short OmKeyRefresh(void*)
{
	return 0;
}

short OmKeyOnEvent(void*)
{
	return 0;
}
	
short OmListExOnEvent(void*)
{
	return 0;
}
