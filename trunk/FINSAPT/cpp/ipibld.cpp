/*****************************************************************************/
/* Transfer API For OS-9 */
/*****************************************************************************/

/*****************************************************************************/
/* change history
// 2001.03.21	T.Shimizu	IPIGetNSInfo function addition
*/
/*****************************************************************************/
//#include "IPSSCommonInclude.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "utl_win.h"
#include "os9000_dummy.h"
#include "maui_dummy.h"
#include "extfont.h"
#include "Video_API.h"
#include "utl2_win.h"
#include "tchar.h"
#include "pnlcomm.h"
#include <sys/stat.h>
#include "ipibld_sub.h"
#include "IpiRun.h"

/* For APT information acquisition processing 2001.03.16 */
void ChgEndian16( short *Num );
#include "Omron_OEM.h"

static int GetFileStat(TCHAR *szFName,IPIFile *pipiFile);

//
//【function】
//  Prepare for library use preparation.
//【Return value】
//  0: Handle pointer
IPIHandle IPIOpen(	void )
{
	_PIPIHandle pipiHandle = (_PIPIHandle)malloc(sizeof(_IPIHandle));
	memset(pipiHandle,0,sizeof(_IPIHandle));
	if(InitDll( pipiHandle ))
	{
		return( (IPIHandle*)pipiHandle );
	}
	else
	{
		free(pipiHandle);
		return(NULL);
	}
}

//【function】
//  Perform termination processing of library use.
//【Return value】
//  0: Successful
int IPIClose(
	IPIHandle Handle)		//(i) handle
{
	if(Handle == NULL)
		return(-1);

	free(Handle);
	return(0);
}

//【function】
//  Get the main version of BLD or RUN.
//【Return value】
//  0: Successful
int IPIGetAppVersion(
	IPIHandle Handle,		//(i) handle
	LONG *AppVer)			//(o) version
{
	*AppVer = 0x03000000;	//(o) version
	return(0);
}

//【function】
//  By specifying the main body version and the data version, it is requested that data can not be used
//  I will.
//【Return value】
//  0: Available
int IPICheckAppDataVersion(
	IPIHandle Handle,		//(i) handle
	LONG AppVer,			//(i) Body version
	LONG DataVer)			//(i) Project version or screen data version
{
	if((AppVer&0xffff0000) != (DataVer&0xffff0000))
		return(-1);
	return(0);
}

//【function】
//  The IPIGetAppLanguageFirst () function finds the first language number, and thereafter it repeatedly acquires the IPIGetAppLanguageNext () function until the corresponding language disappears (return value other than 0).
//【Return value】
//  0: With language number
int IPIGetAppLanguageFirst(
	IPIHandle Handle,		//(i) handle
	LONG *pLang)			//(o) Language number
{
	((_PIPIHandle)Handle)->nAppLanguageCount = 0;
	*pLang = 0;			//(o) Language number
	return(0);
}

//【function】
//  The IPIGetAppLanguageFirst () function finds the first language number, and thereafter it repeatedly acquires the IPIGetAppLanguageNext () function until the corresponding language disappears (return value other than 0).
//【Return value】
//  0: With language number
int IPIGetAppLanguageNext(
	IPIHandle Handle,		//(i) handle
	LONG *pLang)			//(o) Language number
{
	return(-1);
//	((_PIPIHandle)Handle)->nAppLanguageCount++;
//	if(((_PIPIHandle)Handle)->nAppLanguageCount > 1)
//		return(-1);
//	*pLang = 1;			//(o) Language number
//	return(0);
}

//【function】
//  Opening a project file
//【Return value】
//  0: success
IPIPrjHandle IPIOpenPrj(
	IPIHandle Handle,		//(i) handle
	char *szPrjName)		//(i) Project name (full path)
{
	TCHAR drive[_MAX_DRIVE];
	TCHAR dir[_MAX_DIR];
	TCHAR fname[_MAX_FNAME];
	TCHAR ext[_MAX_EXT];

	_PIPIPrjHandle pipiHandle = (_PIPIPrjHandle)malloc(sizeof(_IPIPrjHandle));
	memset(pipiHandle,0,sizeof(_IPIPrjHandle));
#ifdef NB_V1
	_tcscpy((WCHAR*)pipiHandle->szPrjName,(WCHAR*)szPrjName);
#else
	_tcscpy(pipiHandle->szPrjName,szPrjName);
#endif
#ifndef _LINUX
	_tsplitpath( szPrjName, drive, dir, fname, ext );
	_tcscpy(pipiHandle->szPrjPath,drive);
	_tcscat(pipiHandle->szPrjPath,dir);
	_tcscat(pipiHandle->szPrjPath,fname);
#else  /* !LINUX */
{
#ifdef _LINUX
	int i=0;
#else
	int i;
#endif
#ifdef NB_V1
	_tcscpy((WCHAR*)pipiHandle->szPrjPath,(WCHAR*)szPrjName);
#else
	_tcscpy(pipiHandle->szPrjPath,szPrjName);
#endif
//=======================================================
//[NSV3 Porting] get length of string usind _tcslen
//======================================================
#ifndef _LINUX
	i = strlen( (const char*)pipiHandle->szPrjPath );
#else
	i = _tcslen( pipiHandle->szPrjPath );
#endif/*_LINUX*/
	for( ; i>=0 ; i-- ){
		if ( pipiHandle->szPrjPath[i] == '/' ){
			pipiHandle->szPrjPath[i] = '\0';
			break;
		}
	}
}
#endif /* !LINUX */
	pipiHandle->pHandle = (_PIPIHandle)Handle;
	if(LoadPanelProjectData(pipiHandle->szPrjName, &pipiHandle->ProjHead) >= 0)
	{
		return( (IPIPrjHandle*)pipiHandle );
	}
	else
	{
		free(pipiHandle);
		return(NULL);
	}
}

//【function】
//  Close the project file
//【Return value】
//  0: Successful
int IPIClosePrj(
	IPIPrjHandle PrjHandle)		//(i) handle
{
	if(PrjHandle == NULL)
		return(-1);

	if(((_PIPIPrjHandle)PrjHandle)->szNames != NULL)
		free(((_PIPIPrjHandle)PrjHandle)->szNames);

	if(((_PIPIPrjHandle)PrjHandle)->szPrjNames != NULL)
		free(((_PIPIPrjHandle)PrjHandle)->szPrjNames);

	free(PrjHandle);
	return(0);
}

//【function】
//  Get general information on the project.
//【Return value】
//  0: success
int IPIGetPrjData(
	IPIPrjHandle PrjHandle,	//(i) Project handle
	IPIPrjData *PrjData)	//(o) Project information information
{
	if(PrjHandle == NULL)
		return(-1);

	_PIPIPrjHandle pHnd = (_PIPIPrjHandle)PrjHandle;

	PrjData->Ver = pHnd->ProjHead.wProjectVer;
#ifdef NB_V1
	// PrjData->szTittleの型が合っていない
	_tcscpy((WCHAR*)PrjData->szTittle , (WCHAR*)pHnd->ProjHead.szComment);
#else
	_tcscpy(PrjData->szTittle , pHnd->ProjHead.szComment);
#endif
//	PrjData->nSum = pHnd->ProjHead.;
	PrjData->nSum = 0;
	return(0);
}

#ifndef _LINUX
//【function】
//  The IPIGetPrjRelationFileFirst () function finds the first file name, and thereafter it gets it repeatedly until the file name disappears by the IPIGetPrjRelationFileNext () function (until the return value is other than 0).
//【Return value】
//  0: Related files provided
int IPIGetPrjRelationFileFirst(
	IPIPrjHandle PrjHandle,	//(i) Project handle
	IPIFile *PrjFile)		//(o) File name (including project file itself)
{
	static struct {	// Project file related file
		TCHAR *Prjfname;
		int maxloop;
	}data[] = {
		{"message.ipm",		1},		// Write confirmation message
		{"unitcom.txt",		1},		// Unit comment
		{"pnlalarm.alm",	1},		// Alarm setting
		{"datalog.cfg",		1},		// Data log settings
		{"dblk.cfg",		1},		// Data block setting
		{"dblk%03d.cfg",	100},	// Data block setting
		{"print.inf",		1},		// print header information
		{"alarm.log",		1},		// Alarm history (runtime)
		{"alarm.csv",		1},		// Alarm history (runtime)
		{"trend.log",		1},		// Data log (runtime)
		{"trend%d.log",		100},	// Data log (runtime)
		{"trend.csv",		1},		// Data log (runtime)
		{"trend%d.csv")		100},	// Data log (runtime)
		{"operat.log",		1},		// operation history (runtime)
		{"operat.csv",		1},		// operation history (runtime)
		{"macroerr.log",	1},		// Macro history (runtime)
		{"macroerr.csv",	1},		// Macro history (runtime)
		{NULL,				0},
	};
	_PIPIPrjHandle pHnd = (_PIPIPrjHandle)PrjHandle;

	if(PrjHandle == NULL)
		return(-1);

	if(GetFileStat(pHnd->szPrjName,PrjFile) < 0)
		return(-1);

	// Create related file table
	CString csBuff = "";
	TCHAR str[256];
	int i,j;

	i = 0;
	while(data[i].Prjfname != NULL)
	{
		for(j = 0;j < data[i].maxloop;j++)
		{
			_tcscpy(str , ((_PIPIPrjHandle)PrjHandle)->szPrjPath);
			_tcscat(str , "\\");
			if(data[i].maxloop > 1)
				_stprintf(str , data[i].Prjfname, j);
			else
				_tcscat(str , data[i].Prjfname);
			if (_taccess(str, 00) == 0)
			{
				if(csBuff != "")
					csBuff += ",";
				csBuff += data[i].Prjfname;
			}
		}
		i++;
	}

	((_PIPIPrjHandle)PrjHandle)->szPrjNames = (TCHAR*)realloc( ((_PIPIPrjHandle)PrjHandle)->szPrjNames ,(csBuff.GetLength() + 1) * sizeof(TCHAR) );
	if(((_PIPIPrjHandle)PrjHandle)->szPrjNames == NULL)
		return(-1);
	_tcscpy(((_PIPIPrjHandle)PrjHandle)->szPrjNames ,LPCTSTR(csBuff));

	return(0);
}

//【function】
//  The IPIGetPrjRelationFileFirst () function finds the first file name, and thereafter it gets it repeatedly until the file name disappears by the IPIGetPrjRelationFileNext () function (until the return value is other than 0).
//【Return value】
//  0: Related files provided
int IPIGetPrjRelationFileNext(
	IPIPrjHandle PrjHandle,	//(i) Project handle
	IPIFile *PrjFile)		//(o) File name (including project file itself)
{
	if(PrjHandle == NULL)
		return(-1);

	TCHAR *p = ((_PIPIPrjHandle)PrjHandle)->szPrjNames;

	// Retrieve related file
	TCHAR str[256];
	TCHAR *pos;
	_tcscpy(str , ((_PIPIPrjHandle)PrjHandle)->szPrjPath);
	_tcscat(str , _T("\\"));

	pos = _tcschr( p , ',' );
	if(pos == NULL)
	{
		_tcscat(str , p);
		*p = '\0';
	}
	else
	{
		*pos = '\0';
		_tcscat(str ,p );
		memmove((void*)p , pos+1 ,(_tcslen(pos+1)+1)*sizeof(TCHAR));
	}

	if(GetFileStat(str,PrjFile) < 0)
		return(-1);
	return(0);
}


//【function】
//  Get used memory size of specified project data.
//【Return value】
//  0 or more: memory size
int IPIGetPrjUseMemSize(
	IPIPrjHandle PrjHandle)	//(i) Project handle
{
	if(PrjHandle == NULL)
		return(-1);

	return(200*1024);
}


//【function】
//  Get the communication destination information used in the specified project data.
//【Return value】
//  0: There is a communication destination
int IPIGetPrjUseCommFirst(
	IPIPrjHandle PrjHandle,	//(i) Project handle
	TCHAR *szUseComm)		//(o) Communication destination information character string
{
	if(PrjHandle == NULL)
		return(-1);

	return(-1);
}

//【function】
//  Get the communication destination information used in the specified project data.
//【Return value】
//  0: There is a communication destination
int IPIGetPrjUseCommNext(
	IPIPrjHandle PrjHandle,	//(i) Project handle
	TCHAR *szUseComm)		//(o) Communication destination information character string
{
	if(PrjHandle == NULL)
		return(-1);

	return(-1);
}


//【function】
//  Get the default screen size of the specified project data.
//【Return value】
//  0 or more: memory size
int IPIGetPrjDispSize(
	IPIPrjHandle PrjHandle,	//(i) Project handle
	LONG *SizeX,			//(o) Default screen size (X)
	LONG *SizeY) 			//(o) Default screen size (Y)
{
	if(PrjHandle == NULL)
		return(-1);

	_PIPIPrjHandle pHnd = (_PIPIPrjHandle)PrjHandle;

	*SizeX = pHnd->ProjHead.lDefaultSizeX;
	*SizeY = pHnd->ProjHead.lDefaultSizeY;
	return(0);
}
#endif /* !LINUX */

//【function】
//  The IPIGetPageDataFirst () function obtains the first screen information, and thereafter it repeatedly acquires until IPIGetPageDataNext () function runs out of screen information (return value other than 0).
//【Return value】
//  0: Screen information available
int IPIGetPageDataFirst(
	IPIPrjHandle PrjHandle,	//(i) Project handle
	IPIPageData *PageData)	//(o) Screen information
{
	if(PrjHandle == NULL)
		return(-1);

	_PIPIPrjHandle pHnd = (_PIPIPrjHandle)PrjHandle;
	PAGE_FILE_HEAD PageHead;
	int nHitNo;

	pHnd->pHandle->nPageDataCount = 0;
	if(SerchIPW(pHnd->pHandle->nPageDataCount,&nHitNo,pHnd->szPrjPath) < 0)
		return(-1);
	
	if(LoadPanelScreenHead(pHnd->szPrjPath, nHitNo, &PageHead) < 0)
		return(-1);
	PageData->Ver = PageHead.wPageVer;				// Data version
	PageData->nPageNo = nHitNo;						// Screen number

//==========================================================
//[NSV3 Porting] to copy _TCHAR* to char* : for screen title
//==========================================================
#ifdef _LINUX
		WideCharToMultiByte( CP_ACP, 0, (LPCWSTR)(PageHead.szComment + 2), -1, PageData->szTittle, sizeof(PageData->szTittle), NULL, NULL );
#else
	_tcscpy(PageData->szTittle,PageHead.szComment);	//Screen title
#endif/*_LINUX*/

//	PageData->nSum = PageHead.;						//Checksum
//	PageData->nPack = PageHead.;					// presence of compression
	PageData->nSum = 0;								//Checksum
	PageData->nPack = 0;							// presence of compression

	pHnd->pHandle->nPageDataCount = nHitNo;
	return(0);
}


//【function】
//  The IPIGetPageDataFirst () function obtains the first screen information, and thereafter it repeatedly acquires until IPIGetPageDataNext () function runs out of screen information (return value other than 0).
//【Return value】
//  0: Screen information available
int IPIGetPageDataNext(
	IPIPrjHandle PrjHandle,	//(i) Project handle
	IPIPageData *PageData)	//(o) Screen information
{
	if(PrjHandle == NULL)
		return(-1);

	_PIPIPrjHandle pHnd = (_PIPIPrjHandle)PrjHandle;
	PAGE_FILE_HEAD PageHead;
	int nHitNo;

	pHnd->pHandle->nPageDataCount++;
	if(SerchIPW(pHnd->pHandle->nPageDataCount,&nHitNo,pHnd->szPrjPath) < 0)
		return(-1);
	
	if(LoadPanelScreenHead(pHnd->szPrjPath, nHitNo, &PageHead) < 0)
		return(-1);
	PageData->Ver = PageHead.wPageVer;				// Data version
	PageData->nPageNo = nHitNo;						// Screen number

//==========================================================
//[NSV3 Porting] to copy _TCHAR* to char* : for screen title
//==========================================================
#ifdef _LINUX
	WideCharToMultiByte( CP_ACP, 0, (LPCWSTR)(PageHead.szComment + 2), -1, PageData->szTittle, sizeof(PageData->szTittle), NULL, NULL );

#else
	_tcscpy(PageData->szTittle,PageHead.szComment);	//Screen title
#endif/*_LINUX*/


//	PageData->nSum = PageHead.;						//Checksum
//	PageData->nPack = PageHead.;					// presence of compression
	PageData->nSum = 0;								//Checksum
	PageData->nPack = 0;							// presence of compression

	pHnd->pHandle->nPageDataCount = nHitNo;
	return(0);
}


//【function】
//  IPIGetPageRelationFileFirst () Function to obtain the first file name, and thereafter it repeatedly acquires until the file name disappears (return value other than 0) by the IPIGetPageRelationFileNext () function.
//【Return value】
//  0: Related files provided
int IPIGetPageRelationFileFirst(
	IPIPrjHandle PrjHandle,	//(i) Project handle
	IPIPageData *PageData,	//(i) Screen information
    IPIFile *PageFile)		//(o) File name (including project file itself)
{
	if(PrjHandle == NULL)
		return(-1);

	// Create related file table
#ifndef _LINUX
	CString csBuff = _T("");
	LoadPanelScreenAll((_PIPIPrjHandle)PrjHandle , PageData->nPageNo,csBuff);

	((_PIPIPrjHandle)PrjHandle)->szNames = (TCHAR*)realloc( ((_PIPIPrjHandle)PrjHandle)->szNames ,(csBuff.GetLength() + 1) * sizeof(TCHAR) );
	if(((_PIPIPrjHandle)PrjHandle)->szNames == NULL)
		return(-1);

	_tcscpy(((_PIPIPrjHandle)PrjHandle)->szNames ,LPCTSTR(csBuff));
#else  /* !LINUX */
	((_PIPIPrjHandle)PrjHandle)->szNames = NULL;
#endif /* !LINUX */

	// Retrieve the screen file
	TCHAR str[256];
//===========================================================
//[NSV3 Porting] to copy _TCHAR* to char*
//===========================================================
#ifdef _LINUX
		char szPrjPath_dmy[5] = {0};
		for(int i=0;i<5;i++){
			szPrjPath_dmy[i] = ((_PIPIPrjHandle)PrjHandle)->szPrjPath[i];
		}
		_stprintf(str, MAKE_PAGE_PATH_FNAME, szPrjPath_dmy, PageData->nPageNo);
#else
	_stprintf(str, MAKE_PAGE_PATH_FNAME, ((_PIPIPrjHandle)PrjHandle)->szPrjPath, PageData->nPageNo);
#endif/*_LINUX*/

	if(GetFileStat(str,PageFile) < 0)
		return(-1);
	return(0);
}


//【function】
//  IPIGetPageRelationFileFirst () Function to obtain the first file name, and thereafter it repeatedly acquires until the file name disappears (return value other than 0) by the IPIGetPageRelationFileNext () function.
//【Return value】
//  0: Related files provided
int IPIGetPageRelationFileNext(
	IPIPrjHandle PrjHandle,	//(i) Project handle
    IPIFile *PageFile)		//(o) File name (including project file itself)
{
	if(PrjHandle == NULL)
		return(-1);

#ifdef _LINUX
	if ( ((_PIPIPrjHandle)PrjHandle)->szNames == NULL ) return( -1 );
#endif /* LINUX */
	TCHAR *p = ((_PIPIPrjHandle)PrjHandle)->szNames;

	// Retrieve related file
//==========================================
// [NSV3 Porting] initilizing array with 0
//==========================================
#ifdef _LINUX
	TCHAR str[256] = {0};
#else
	TCHAR str[256];
#endif/*_LINUX*/
	TCHAR *pos;
	_tcscpy(str , ((_PIPIPrjHandle)PrjHandle)->szPrjPath);
#ifndef _LINUX
	_tcscat(str , _T("\\"));
#else  /* !LINUX */
#ifdef NB_V1
	_tcscat((WCHAR*)str , (WCHAR*)_TEXT("/"));
#else
	_tcscat(str , "/");
#endif
#endif /* !LINUX */

//	pos = _tcschr( p , ',' );
	if(pos == NULL)
	{
		_tcscat(str , p);
		*p = '\0';
	}
	else
	{
		*pos = '\0';
		_tcscat(str ,p );
		memmove((void*)p , pos+1 ,(_tcslen(pos+1)+1)*sizeof(TCHAR));
	}

	if(GetFileStat(str,PageFile) < 0)
		return(-1);
	return(0);
}

///////////////////////////////////////////////////////////////////////////////
//【function】
//  Acquire model information of APT
//【Return value】
//  0: Information acquisition success
// -1: Project handle fault
// [Remarks]
//  2001.03.21 Newly created (compatible version)
int IPIGetNSInfo(
	IPIPrjHandle PrjHandle,	//(i) Project handle
    IPINSINFO *NsInfo)		//(o) File name (including project file itself)
{
	short	i;
	short	*pBuf;
	_PIPIPrjHandle	pHnd = (_PIPIPrjHandle)PrjHandle;

	OMRON_OEM		Omron;

	if(PrjHandle == NULL)
		return(-1);

	/* Extract APT information from OMRON exclusive data */
	memcpy( (void *)&Omron.nNSDVer, (void *)&pHnd->ProjHead.cOemPara[2806], 40 );

	/* Endian conversion of APT information */
#ifdef CPU_BIGEND
	ChgEndian16( (short *)&Omron.nNSDVer );
	ChgEndian16( (short *)&Omron.nNSDLang );
	pBuf = (short *)Omron.szNStype;
	for( i=0 ; i<MAX_TYPE_NAME ; i++ ){
		ChgEndian16( (short *)&pBuf[i] );
	}
#endif

	/* Set the result to structure */
	NsInfo->nVersion = Omron.nNSDVer;			/* version */
	NsInfo->nLang    = Omron.nNSDLang;			/* Language number */
												/* Model name */
	WideCharToMultiByte( CP_ACP, 0, (LPCWSTR)Omron.szNStype, -1, NsInfo->szType, 32, NULL, NULL );

	return( 0 );
}

///////////////////////////////////////////////////////////////////////////////
static int GetFileStat(TCHAR *szFName,IPIFile *pipiFile)
{
	TCHAR drive[_MAX_DRIVE];
	TCHAR dir[_MAX_DIR];
	TCHAR fname[_MAX_FNAME];
	TCHAR ext[_MAX_EXT];
//================================================================
// [NSV3 Porting] strct stat type varible to read file status
//================================================================
#ifndef _LINUX
	struct _stat buf;
#else  /* LINUX */
	struct stat stats;
	int ec;
#endif /* LINUX */
	int fh;

//	if (access(szFName, 00) != 0)
//		return(-1);

#ifndef _LINUX
	if( (fh = _topen( szFName, _O_RDONLY )) == -1 )
		return(-1);
	_fstat( fh, &buf );
	_close( fh );

	_tsplitpath( szFName, drive, dir, fname, ext );
	_tcscpy(pipiFile->szFile,fname);	//file name
	_tcscat(pipiFile->szFile,ext);
#else  /* !LINUX */
//=============================================
//[NSV3 Porting] to copy _TCHAR* to char*
//=============================================
#ifdef _LINUX
		char szFName_dmy[256] = {0};
		for(int i=0;szFName[i]!=0;i++){
			szFName_dmy[i] = szFName[i];
		}
		ec = stat( szFName_dmy, &stats );
#else
	if( (fh = fopen( szFName, S_IREAD )) == -1 )
		return(-1);
	ec = fstat( fh, &stat );
#endif/*_LINUX*/
	if ( ec < 0 ){
		printf( "fstat error( %d )\n", ec );
	}
	close( fh );

{
	int		i;
	ext[0] = '\0';
	pipiFile->szFile[0] = '\0';
	i = _tcslen( szFName );
	for( ; i>=0 ; i-- ){
		if ( szFName[i] == '.' ){
			_tcscpy( ext, &szFName[i] );
			szFName[i] = '\0';
		}
		else if ( szFName[i] == '/' ){
#ifdef NB_V1
			_tcscpy((WCHAR *)pipiFile->szFile,(WCHAR *)&szFName[i+1]);	//file name
			_tcscat((WCHAR *)pipiFile->szFile,(WCHAR *)ext);
#else
			_tcscpy(pipiFile->szFile,&szFName[i+1]);	//file name
			_tcscat(pipiFile->szFile,ext);
#endif
			break;
		}
	}
}
#endif /* !LINUX */
//	pipiFile->tTime = buf.st_atime;		//Time stamp
	pipiFile->tTime = stats.st_mtime;		// Time stamp 00/02/28 mod
	pipiFile->lSize = stats.st_size;		//file size
	return (0);
}
