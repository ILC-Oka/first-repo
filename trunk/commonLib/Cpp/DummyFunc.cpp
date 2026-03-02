////Dummy関数郡
//
////PAWL(OS9用)
////#include "windows.h"
//#include "runv3commoninclude.h"
//#include "Apt_CommRun.h"
//#include "ProtUserFuncRun.h"
//#include "ProtUserDefRun.h"
//
//#ifdef DMALLOC
//#include "dmalloc.h"
//#endif
//
//// ==========================================================================
////DBLKRun.l
////RUNV3\DblkRun\DBlkAccess.cpp
//BOOL IsValue( int nType, WCHAR *pValue){return TRUE;}
//
//
//// ==========================================================================
////SysMenu.l
////PARTS\SysMenu\DmonMain.cpp
//BOOL Dm_MemInit(){return( TRUE );}
//VOID Dm_MemTerm(){}
//
////PARTS\SysMenu\Fins3225.cpp
//short Fs_PlcRelease( char *pcBuff, short isCSmode ){return( 0 );}
//
////PARTS\SysMenu\CStrCom.cpp
//long GetCsvDat( char *cSrc, char *cRcv, short nNo, short nflg ){ return( 0 );}
//
////PARTS\SysMenu\CommFunc.cpp
//int	GetIniData(INI_INF	IniInf,	char* pData){return( 0 );}
//
////PARTS\SysMenu\CommFunc.cpp
//short GetSystemLang(){	return( 0 );}
//
////PARTS\SysMenu\UserDef.cpp
//short DEF_GetDllInfo(HWND hWnd, HINSTANCE hInst, short *pVersion, short *pType, short *pPartsNumber)
//{ return ( 0 );}
//
////PARTS\SysMenu\UserDef.cpp
////short DEF_GetPartsInfo(tagHWND *, void *, short, unsigned short *, unsigned short *, unsigned long *)
//short DEF_GetPartsInfo(
//					HWND hWnd,
//					HINSTANCE hInst,
//					short nPartsNumber,
//					_TCHAR *pszName,
//					_TCHAR *pszComment,
//					DWORD *pDataSize)
////short FNC_GetPartsInfo(HWND_HANDLE*, void*, short int, TCHAR*, TCHAR*, DWORD*)
//{ return ( 0 );}
//
////PARTS\SysMenu\DmonComm.cpp
//short	DMONCOMMOnEvent (void *pvPnlHndl){	return ( 0 );}
//
////PARTS\SysMenu\DmonComm.cpp
//short	DMONCOMMTimer (void *pvPnlHndl){ return ( 0 );}
//
////PARTS\SysMenu\SbxMain.cpp
//short	DMONFUNCInit (void	*pvPnlHndl){ return ( 0 );}
//
////PARTS\SysMenu\DmonFunc.cpp
//short	DMONFUNCOffEvent (void	*pvPnlHndl){ return ( 1 );}
//
////PARTS\SysMenu\DmonFunc.cpp
//short	DMONFUNCOnEvent (void	*pvPnlHndl){ return ( 1 );}
//
////PARTS\SysMenu\DmonFunc.cpp
//short	DMONFUNCQuit (void	*pvPnlHndl){ return	0; }
//
////PARTS\SysMenu\UserFunc.cpp
//short FNC_GetDllInfo(
//					HWND hWnd,
//					HINSTANCE hInst,
//					short *pVersion,
//					short *pType,
//					short *pPartsNumber)
//{	return (0); }
//
////PARTS\SysMenu\UserFunc.cpp
////short FNC_GetPartsInfo(tagHWND *, void *, short, unsigned short *, unsigned short *, unsigned long *)
//short FNC_GetPartsInfo(
//					HWND hWnd,
//					HINSTANCE hInst,
//					short nPartsNumber,
//					_TCHAR *pszName,
//					_TCHAR *pszComment,
//					DWORD *pDataSize)
//{	return (0); }
//
//
//
////PARTS\SysMenu\PrcnComm.cpp
//short	PRCNCOMMOnEvent (void	*pvPnlHndl){ return (0); }
//
////PARTS\SysMenu\PrcnComm.cpp
//short	PRCNCOMMTimer (void		*pvPnlHndl){ return (0); }
//
////PARTS\SysMenu\PrcnFunc.cpp
//short	PRCNFUNCInit (void	*pvPnlHndl){ return (0); }
//
////PARTS\SysMenu\PrcnFunc.cpp
//short	PRCNFUNCOffEvent (void	*pvPnlHndl){ return (1); }
//
////PARTS\SysMenu\PrcnFunc.cpp
//short	PRCNFUNCOnEvent (void	*pvPnlHndl){ return (1); }
//
////PARTS\SysMenu\SystMenu.cpp
//short	SYSTMENUInit (void	*pvPnlHndl){ return (0); }
//
////PARTS\SysMenu\SystMenu.cpp
//short	SYSTMENUOffEvent (void	*pvPnlHndl){ return (1); }
//
////PARTS\SysMenu\SystMenu.cpp
//short	SYSTMENUOnEvent (void	*pvPnlHndl){ return (1); }
//
////PARTS\SysMenu\SystMenu.cpp
//short	SYSTMENUQuit (void	*pvPnlHndl){ return (0); }
//
////PARTS\SysMenu\SystMenu.cpp
//short	SYSTMENURefresh (void	*pvPnlHndl){ return (1); }
//
////PARTS\SysMenu\LogData.cpp
//short ClrLogHead( long lType ){ return( 0 ); }
//
////PARTS\SysMenu\DmonMain.cpp
//int		Dm_Init(short	nFrom,short		nDisp ){ return (1); }
//
////PARTS\SysMenu\CommFunc.cpp
//void	SetSampleDisp(
//		void			*pvPnlHndl,
//		short			nSample,
//		short			nCaption,
//		short			nHostView ){}
//
////PARTS\SysMenu\VideoCapture.cpp
//short VideoCap_Init( void* pvPnlHndl, short nPage ){ return 1; }
//
////PARTS\SysMenu\VideoCapture.cpp
//short VideoCap_Quit( void* pvPnlHndl ){ return 1; }
//
////PARTS\SysMenu\LogOpeDsp.cpp
//long MakOpeTxt( short nMode, char *pFileName, void * pprgGlobalData ){ return( 0 ); }
//
////PARTS\SysMenu\CommFunc.cpp
//void Refresh_Sysmem(){}
//
////PARTS\SysMenu\ComuConf.cpp
//short GetSerialA(char *pBuff){ return (1); }
//
////PARTS\SysMenu\ComuConf.cpp
//short GetSerialB(char *pBuff){ return (1); }
//
////PARTS\SysMenu\FinsTest.cpp
//void Ts_TestLamp_recv(short val){}
//
////PARTS\SysMenu\CommFunc.cpp
//void	ClrTouchCnt(void *pvPnlHndl ){}
//
////APT_SH4\WINEMUV3\comsub.h
//error_code io_read()
//{
//	return 0;
//}
//// ==========================================================================
///*
////StnCnt.l
//error_code setContrast(u_int16 step, u_int16 direction)
//{
//	return SUCCESS;
//}
//
////t_buzzer.l
//void buz_init(){}
//void buz_term(){}
//void buz_LONG(){}
//void buz_OFF(){}
//void buz_ON(){}
//void buz_SHORT(){}
//void buz_TOUCH(){}
//*/
//
