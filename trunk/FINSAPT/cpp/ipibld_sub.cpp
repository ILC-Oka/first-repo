//#include "IPSSCommonInclude.h"
#include <string.h>
#include "utl_win.h"
#include "os9000_dummy.h"
#include "maui_dummy.h"
#include "tchar.h"
#include "pnlcomm.h"
#include "ipibld_sub.h"
#include "IpiRun.h"

/* For APT information acquisition processing 2001.03.16 */
#include "Omron_OEM.h"

//#define DEBUG

//
// Load functional part DLL
//
static bool SearchDll( _PIPIHandle pipiHandle, _TCHAR* szSearchPath );
static bool LoadDll( _PIPIHandle pipiHandle );
//static TCHAR *m_SysPath = _T(".\\");
bool InitDll( _PIPIHandle pipiHandle )
{
	TCHAR m_DllPath[1024];
	pipiHandle->m_dll_number = 0;

	// Search
//	_tcscpy(m_DllPath , m_SysPath );
#ifdef NB_V1
	_tcscat((wchar_t*)m_DllPath , _TEXT("BLDPARTS\\") );
#else
	_tcscat(m_DllPath , _T("BLDPARTS\\") );
#endif
	SearchDll( pipiHandle, m_DllPath );
	return true;
}

static bool SearchDll( _PIPIHandle pipiHandle, _TCHAR* szSearchPath )
{
	HANDLE hFile;
//	WIN32_FIND_DATA fdData;
	TCHAR csSearchString[256];
	TCHAR csfname[256];

#ifndef _LINUX
	_tcscpy(csSearchString , szSearchPath);
	_tcscat(csSearchString , _T("*.*"));

	// Initialize all DLL objects
	hFile = FindFirstFile( csSearchString, &fdData );
	if( hFile == INVALID_HANDLE_VALUE )
		return( false );		//	No DLL

	for( ; ; ){
		//  . Do not treat and ..
		if( _tcsncmp( fdData.cFileName, TEXT("."), 1 ) != 0 ){
			_tcscpy(csfname , szSearchPath);
			_tcscat(csfname , fdData.cFileName);

			if( fdData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ){
				_tcscat(csfname , _T("\\"));
				SearchDll( pipiHandle, csfname );
			}else{
				// Initialize the DLL object
				pipiHandle->DllInfo[pipiHandle->m_dll_number].m_hInstanceDll = LoadLibrary( csfname );
				if( pipiHandle->DllInfo[pipiHandle->m_dll_number].m_hInstanceDll != NULL ){
					if( LoadDll(pipiHandle) ){
						pipiHandle->m_dll_number++;
					}
				}
			}
		}
		if( !FindNextFile( hFile, &fdData ) ){
			break;
		}
	}
	FindClose( hFile );
#else  /* !LINUX */
	/* For the time being, function pointers of each part are unnecessary */
#endif /* !LINUX */

	return true;
}

static bool LoadDll( _PIPIHandle pipiHandle )
{
#ifndef _LINUX
	// Object creation
	pipiHandle->DllInfo[pipiHandle->m_dll_number].IPPINewParts
		= (void* (*)(void* ))GetProcAddress( pipiHandle->DllInfo[pipiHandle->m_dll_number].m_hInstanceDll, "IPPINewParts" );
	if(pipiHandle->DllInfo[pipiHandle->m_dll_number].IPPINewParts == NULL)
		return false;

	// Delete object
	pipiHandle->DllInfo[pipiHandle->m_dll_number].IPPIDeleteParts
		= (void (*)(void* ))GetProcAddress( pipiHandle->DllInfo[pipiHandle->m_dll_number].m_hInstanceDll, "IPPIDeleteParts" );
	if(pipiHandle->DllInfo[pipiHandle->m_dll_number].IPPIDeleteParts == NULL)
		return false;

	// General builder
	pipiHandle->DllInfo[pipiHandle->m_dll_number].IPPIOnCommand
		= (BOOL (*)( void*, int, void*, void* ))GetProcAddress( pipiHandle->DllInfo[pipiHandle->m_dll_number].m_hInstanceDll, "IPPIOnCommand" );
	if(pipiHandle->DllInfo[pipiHandle->m_dll_number].IPPIOnCommand == NULL)
		return false;

	// Acquire part name
	if( pipiHandle->DllInfo[pipiHandle->m_dll_number].IPPIOnCommand( NULL, IPPI_COMMAND_GET_PARTS_NAME, NULL, pipiHandle->DllInfo[pipiHandle->m_dll_number].dllname ) ){
		_tcscpy( pipiHandle->DllInfo[pipiHandle->m_dll_number].dllname, TEXT("") );
	}
#else  /* !LINUX */
#endif /* !LINUX */

	return true;
}

//
// Reading the project file
//
static void WideChar2MultiByte( char* dst, WCHAR* src );
static void U2M_ProjectHeader(PROJECT_FILE *data);
static void U2M_PageHeader(PAGE_FILE_HEAD *data);
static void U2M_PanelData(PANEL_DATA *data);
static void U2M_PanelUser(PANEL_USER *data);
static void U2M_PanelTableUser(PANEL_TABLE_USER *data);
//const _TCHAR* const _FILE_LOAD_MODE_ = TEXT("rb");
int LoadPanelProjectData(_TCHAR *pszName, PROJECT_FILE *pProjHead)
{
	int			lRetThis = 0;
	FILE		*file = NULL;
	size_t		ret;

    DWORD dwProjectID;                              //  File ID = 0x08270943
    WORD wProjectVer;                               //  File version
	ULONG ulHeaderSize;								//	Header structure size

	// Opening a file
//	if (_taccess(pszName, 00) != 0) {
//		return(-1);
//	}
	file = _tfopen(pszName, "rb");
	if (file == NULL) {
		return(-2);
	}

	//	First, read the file ID
	ret = fread(&dwProjectID, sizeof(dwProjectID), 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	ChgEndian32( (long *)&dwProjectID );
#endif

	// ID Inspect
	if (dwProjectID != PROJECT_ID) {
		lRetThis = -4;
		goto EXIT;
	}
	
	//	Next, read the file Ver
	ret = fread(&wProjectVer, sizeof(wProjectVer), 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	ChgEndian16( (short *)&wProjectVer );
#endif
	
	//	Next, read the file header size
	ret = fread(&ulHeaderSize, sizeof(ulHeaderSize), 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	ChgEndian32( (long *)&ulHeaderSize );
#endif

#ifndef _LINUX
	//	To the top of the file
	fseek(file, 0, FILE_BEGIN);

	// Read the project header
	ret = fread(pProjHead, ulHeaderSize, 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#else
{
	//////////////////////////////////////////////////////////////////////
	// In OS-9, only the necessary information is read from the file due to the structure pack problem //
	//////////////////////////////////////////////////////////////////////
	char	*pBuf = (char *)pProjHead->szComment;
	// Since the first three elements have already been loaded,
	pProjHead->dwProjectID	= dwProjectID;
	pProjHead->wProjectVer	= wProjectVer;
	pProjHead->ulHeaderSize = ulHeaderSize;
	// Read the screen header
	ulHeaderSize -= 10;
//	ret = fread((void *)pBuf, ulHeaderSize, 1, file);
	ret = fread((void *)pBuf, 130, 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
	// APT information reading 2001.03.21 T. Shimizu
	fseek(file, 19226, SEEK_SET);
	pBuf = (char *)pProjHead->cOemPara;
	ret = fread((void *)pBuf, 4096, 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
}
#ifdef CPU_BIGEND
{
	short	i;
	short	*psBuf = (short *)pProjHead->szComment;
	for( i=0 ; i<64 ; i++ ){
		ChgEndian16( (short *)&psBuf[i] );
	}
}
#endif
#endif /* !LINUX */

#ifndef _UNICODE
	U2M_ProjectHeader( pProjHead );
#endif	//_UNICODE

EXIT:
	// Close the file
	fclose(file);

	return(lRetThis);
}

#ifndef _UNICODE
//-------------------------------------------------------------------
//
// Up to 1000 characters to convert unicode string to multibyte
//
//-------------------------------------------------------------------
static void WideChar2MultiByte( char* dst, WCHAR* src )
{
	char cWk[1000];
	WideCharToMultiByte( CP_ACP, 0, src, -1, cWk, 1000, NULL, NULL );
	strcpy( dst, cWk );
}
//-------------------------------------------------------------------
//
// Convert the character string of the project header from unicode to multibyte
//
//-------------------------------------------------------------------
static void U2M_ProjectHeader(PROJECT_FILE *data)
{
	int i;

	//comment
	WideChar2MultiByte( data->szComment, (WCHAR*)data->szComment );
	//password
	for( i=0; i<PASSWORD_MAX; i++ ){
		WideChar2MultiByte( data->szPassword[i], (WCHAR*)data->szPassword[i] );
	}
	//PANEL_SYSTEM	data->pnlSystem
	for( i=0; i<MAX_LANGUAGE; i++ ){
		WideChar2MultiByte( data->pnlSystem.szLangName[i], (WCHAR*)data->pnlSystem.szLangName[i] );
	}
	//LOCAL_DEVICE_LIST	data->localDevice[CM_MAX]
	for( i=0; i<CM_MAX; i++ ){
		WideChar2MultiByte( data->localDevice[i].szCMDLL, (WCHAR*)data->localDevice[i].szCMDLL );
		//ARIYOSHI 99.9.21
		WideChar2MultiByte( (TCHAR*)data->localDevice[i].bDllArg, (WCHAR*)data->localDevice[i].bDllArg );
	}
	//PANEL_USER_PROJECT	data->pupUser[PROJECT_USER_DLL]
	for( i=0; i<PROJECT_USER_DLL; i++ ){
		WideChar2MultiByte( data->pupUser[i].szLibName, (WCHAR*)data->pupUser[i].szLibName );
	}
	//  Path of text editor
	WideChar2MultiByte( data->szExeNameTextEditor, (WCHAR*)data->szExeNameTextEditor );
	//  Image Editor Path
	WideChar2MultiByte( data->szExeNameImageEditor, (WCHAR*)data->szExeNameImageEditor );

	// unit PANEL_UNIT unitData [UNIT_NUM]
	for( i=0; i<UNIT_NUM; i++ ){
		WideChar2MultiByte( data->unitData[i].szUniName, (WCHAR*)data->unitData[i].szUniName );
	}
	// network PC name WCHAR szNetPC [MAX_NETPC] [PC_NAME_SIZE + 1]
	for( i=0; i<MAX_NETPC; i++ ){
		WideChar2MultiByte( data->szNetPC[i], (WCHAR*)data->szNetPC[i] );
	}
}

//-------------------------------------------------------------------
//
// Convert character string of page header from unicode to multibyte
//
//-------------------------------------------------------------------
static void U2M_PageHeader(PAGE_FILE_HEAD *data)
{
	//comment
	WideChar2MultiByte( data->szComment, (WCHAR*)data->szComment );
	// background drawing file name
	WideChar2MultiByte( data->szDwgName, (WCHAR*)data->szDwgName );
}

//-------------------------------------------------------------------
//
// Convert string of video structure from unicode to multibyte
//
//-------------------------------------------------------------------
static void U2M_PanelData(PANEL_DATA *data)
{
	// Distinguished name of the DLL
	WideChar2MultiByte( data->szPartsName, (WCHAR*)data->szPartsName );
}

//-------------------------------------------------------------------
//
// Convert character string of user definition movie structure from unicode to multibyte
//
//-------------------------------------------------------------------
static void U2M_PanelUser(PANEL_USER *data)
{
	// Distinguished name of the DLL
	WideChar2MultiByte( data->szLibName, (WCHAR*)data->szLibName );
}

//-------------------------------------------------------------------
//
// Convert table USER animation structure string from unicode to multibyte
//
//-------------------------------------------------------------------
static void U2M_PanelTableUser(PANEL_TABLE_USER *data)
{
	// Distinguished name of the DLL
	WideChar2MultiByte( data->szLibName, (WCHAR*)data->szLibName );
}
#endif	//_UNICODE


//
// Screen file search
//
/**
* @todo 1. 2006.04.06 [NSV660] Corresponds to 3 digits to 4 digits of screen digits as the sheet number is expanded
*/
int SerchIPW(int nStartNo,int *nHitNo,_TCHAR *szPath)
{
	static short fr_flg=0;
	static DIR *dirp;
	struct dirent *d;
	int i;
	char szfilename[256], temp[256];	// Changed from 32 to 256 because abnormal termination due to buffer shortage
	char *p = temp;
	long l;
	char *pp;			// todo 1. 2006.04.06 Sheet number expansion correspondence
	
	/* It will keep looking when there is no IPW 2000.12.20 */
	if ( nStartNo == 0 && fr_flg != 2 ) {
		/*
		 * Open directory
		 */
		fr_flg = 1;
		dirp = opendir("/fr1");
#ifdef NB_V1
		_tcscpy((wchar_t*)szPath , _TEXT("/fr1") );			/* 00.12.20 add by Nakata */
#else
		_tcscpy(szPath , "/fr1" );			/* 00.12.20 add by Nakata */
#endif
		if (dirp == NULL) {
			fr_flg = 2;
			dirp = opendir("/fr2");
#ifdef NB_V1
			_tcscpy((wchar_t*)szPath , _TEXT("/fr2") );		/* 00.12.20 add by Nakata */
#else
			_tcscpy(szPath , "/fr2" );		/* 00.12.20 add by Nakata */
#endif
			if (dirp == NULL) {
#ifdef DEBUG
				printf("opendir error\n");
#endif /* DEBUG */
				fr_flg = 0;	// Flag clearance 2000.12.20
				return(-1);
			}
		}
	}

	/*
	 * Collect directory entries
	 */
	while (d = readdir(dirp)) {
		for(i=0;i<strlen(d->d_name);i++)
			szfilename[i] = toupper(d->d_name[i]);	
		szfilename[i]='\0';
#ifdef DEBUG
//		printf("dir name=[%s][%s]\n",d->d_name,&szfilename[0]);
#endif /* DEBUG */
		if ( !memcmp(&szfilename[0],"PNLPG",5) ) {
			/* todo 1. 2006.04.06 PNLPGnnn.IPW or PNLPGnnnn.IPW Corresponding to */
			pp = strchr(&szfilename[0],'.');
			if( pp )	{ *pp = '\0';}
			else		{ continue;}
			l = strtol(&szfilename[5],&p,16);
			*nHitNo = (int)l;
#ifdef DEBUG
			printf("dir name=[%s][%s] HitNo=%ld\n",d->d_name,&szfilename[0],l);
#endif /* DEBUG */
			return(0);
		}
	}
//================================================================
//[NSV3 Porting] To do , If /fr2 supported uncomment this section
//================================================================
#ifndef _LINUX
	/* If it is not in fr1 switch to fr2 and call again */
	if ( fr_flg == 1 ){
#ifdef DEBUG
		printf( "SerchIPW : fr1->End *** fr2->Start\n\n" );
#endif /* DEBUG */
		closedir(dirp);
		fr_flg = 2;
		_tcscpy( szPath, "/fr2" );
		dirp = opendir("/fr2");
		if (dirp == NULL) {
#ifdef DEBUG
			printf( "\nNo Dir fr2!!\n\n" );
#endif /* DEBUG */
			fr_flg = 0;		// Flag clearance 2000.12.20
			return(-1);
		}
		return( SerchIPW(nStartNo,nHitNo,szPath) );
	}
#endif/*_LINUX*/
	closedir(dirp);
	fr_flg = 0;				// Flag clearance 2000.12.20
	return(-1);
}

/**
*	@note [NSV660] Extended correspondence to 32 sheets
*/
static void cpy_PAGE_FILE_HEAD( void *pTo, void *pFrom )
{
	PAGE_FILE_HEAD *pOS9 = (PAGE_FILE_HEAD *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nXScreen, (void *)&pOrg[10], 18 );		// [NSV660]
	memcpy( (void *)&pOS9->ulSheetAplly, (void *)&pOrg[28], 4 );	// [NSV660]
	memcpy( (void *)&pOS9->nDummy1, (void *)&pOrg[32], 218 );		// [NSV660]
} /* PAGE_FILE_HEAD ( Size = 522 ) */

//
// Read screen file header
//
int LoadPanelScreenHead(_TCHAR *pszPath, short nNumber, PAGE_FILE_HEAD *pPageHead)
{
	int			lRetThis = 0;
	FILE		*file = NULL;
	size_t		ret;
	_TCHAR		txtbuf[1024];
    DWORD 		dwProjectID;                              //  File ID = 0x08270943
    WORD 		wProjectVer;                               //  File version
	ULONG 		ulHeaderSize;								//	Header structure size

	// Open screen file
//====================================================
//[NSV3 Porting] to copy _TCHAR* to char*
//====================================================
#ifdef _LINUX
	char pszPath_dmy[5] = {0};
	for(int i=0;i<5;i++){
		pszPath_dmy[i] = pszPath[i];
	}
#ifdef NB_V1
	_stprintf((wchar_t*)txtbuf, MAKE_PAGE_PATH_FNAME, (const wchar_t*)pszPath_dmy, nNumber);
#else
	_stprintf(txtbuf, MAKE_PAGE_PATH_FNAME, pszPath_dmy, nNumber);
#endif
#else
	_stprintf(txtbuf, MAKE_PAGE_PATH_FNAME, pszPath, nNumber);
#endif/*_LINUX*/
#if 0 /* 00/02/28 Performance UP */
	if (_taccess(txtbuf, 00) != 0) {
		return(-1);
	}
#endif
#ifdef DEBUG
printf( "Open File : %s\n", txtbuf );
#endif /* DEBUG */
	file = _tfopen(txtbuf, "rb");
	if (file == NULL) {
		return(-2);
	}

	//	First, read the file ID
	ret = fread(&dwProjectID, sizeof(dwProjectID), 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	ChgEndian32( (long *)&dwProjectID );
#endif
	// ID Inspect
	if (dwProjectID != PAGE_ID) {
		lRetThis = -4;
		goto EXIT;
	}
#ifdef DEBUG
printf( "Project ID : %08lX\n", dwProjectID );
#endif /* DEBUG */
	
	//	Next, read the file Ver
	ret = fread(&wProjectVer, sizeof(wProjectVer), 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	ChgEndian16( (short *)&wProjectVer );
#endif
#ifdef DEBUG
printf( "Version : %04X\n", wProjectVer );
#endif /* DEBUG */

	//	Next, read the file header size
	ret = fread(&ulHeaderSize, sizeof(ulHeaderSize), 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	ChgEndian32( (long *)&ulHeaderSize );
#endif
#ifdef DEBUG
printf( "Head Size : %08lX\n", ulHeaderSize );
#endif /* DEBUG */

#ifndef _LINUX
	//	To the top of the file
	fseek(file, 0, FILE_BEGIN);

	// Read the screen header
	ret = fread(pPageHead, ulHeaderSize, 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#else
	// Since the first three elements have already been loaded,
	pPageHead->dwPageID		= dwProjectID;
	pPageHead->wPageVer		= wProjectVer;
	pPageHead->ulHeaderSize = ulHeaderSize;
{
	char	*pPageHead_dmy;
	pPageHead_dmy = (char *)malloc(ulHeaderSize);
	if ( pPageHead_dmy == NULL  ) {
		lRetThis = -10;
		goto EXIT;
	}
	// Read the screen header
	//	To the top of the file
	fseek(file, 0, FILE_BEGIN);
	ret = fread(pPageHead_dmy, ulHeaderSize, 1, file);
	if (ret != 1) {
		free( pPageHead_dmy );
		lRetThis = -3;
		goto EXIT;
	}
	cpy_PAGE_FILE_HEAD( (void *)pPageHead, (void *)pPageHead_dmy );
	free( pPageHead_dmy );
}
#ifdef CPU_BIGEND
{
	short	i;
	short	*psBuf = (short *)pPageHead->szComment;
	for( i=0 ; i<64 ; i++ ){
		ChgEndian16( (short *)&psBuf[i] );
	}
}
#endif
#endif /* !LINUX */
#ifdef DEBUG
printf( "Read End !\n" );
#endif /* DEBUG */

#ifndef _UNICODE
	U2M_PageHeader( pPageHead );
#endif	//_UNICODE

EXIT:
	// Close screen file
	fclose(file);

	return(lRetThis);
}

#ifndef _LINUX
//
// Read screen file
//
static int GetPartsType( _TCHAR* name );
static int LoadPanelPartsData(_PIPIPrjHandle pHandle ,FILE *file, WORD wProjectVer,CString &szNames);
static int LoadPanelFrameData(_PIPIPrjHandle pHandle ,FILE *file, WORD wProjectVer,CString &szNames);
#ifndef _LINUX
int LoadPanelScreenAll(_PIPIPrjHandle pHandle , short nNumber,CString &szNames)
#else
int LoadPanelScreenAll(_PIPIPrjHandle pHandle , short nNumber,TCHAR *szNames)
#endif
{
	int			lRetThis = 0;
	int i,lRet;
	FILE		*file = NULL;
	size_t		ret;
	_TCHAR		txtbuf[1024];
	PAGE_FILE_HEAD PageHead;

    DWORD dwProjectID;                              //  File ID = 0x08270943
    WORD wProjectVer;                               //  File version
	ULONG ulHeaderSize;								//	Header structure size

	// Open screen file
	_stprintf(txtbuf, MAKE_PAGE_PATH_FNAME, pszPath, nNumber);
	if (_taccess(txtbuf, 00) != 0) {
		return(-1);
	}
	file = _tfopen(txtbuf, _FILE_LOAD_MODE_);
	if (file == NULL) {
		return(-2);
	}

	//	First, read the file ID
	ret = fread(&dwProjectID, sizeof(dwProjectID), 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	ChgEndian32( (long *)&dwProjectID );
#endif
	// ID Inspect
	if (dwProjectID != PAGE_ID) {
		lRetThis = -4;
		goto EXIT;
	}
	
	//	Next, read the file Ver
	ret = fread(&wProjectVer, sizeof(wProjectVer), 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	ChgEndian16( (short *)&wProjectVer );
#endif
	//	Next, read the file header size
	ret = fread(&ulHeaderSize, sizeof(ulHeaderSize), 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	ChgEndian32( (long *)&ulHeaderSize );
#endif

	//	To the top of the file
	fseek(file, 0, FILE_BEGIN);

	// Read the screen header
	ret = fread(&PageHead, ulHeaderSize, 1, file);
	if (ret != 1) {
		lRetThis = -3;
		goto EXIT;
	}

#ifndef _UNICODE
	U2M_PageHeader( &PageHead );
#endif	//_UNICODE

	// Search PANEL_DATA
	szNames += PageHead.szDwgName;	//  Background drawing file name
	for (i = 0; i < PageHead.nTotalAct; i++) {
		lRet = LoadPanelPartsData(pHandle, file, PageHead.wPageVer,szNames);
		if (lRet != 0) {
			lRetThis = -100 + lRet;
			break;
		}
	}

EXIT:
	// Close screen file
	fclose(file);

	return(lRetThis);
}

typedef struct _SPPARTS_TYPE {
	_TCHAR* name;
	int type;
} SPPARTS_TYPE;
const SPPARTS_TYPE sparts_types[]={
	{ ILC_PARTS_NAME_FRAME,		ACT_FRAME		},
	{ ILC_PARTS_NAME_TABLE,		ACT_TABLE		},
	{ ILC_PARTS_NAME_TABLEUSER, ACT_TABLE_USER	},
	{ ILC_PARTS_NAME_USER,		ACT_USER		},

	// Below for old data judgment
	{ TEXT("PB"),				ACT_BUTTON1		},
	{ TEXT("PB"),				ACT_BUTTON2		},
	{ TEXT("PBC"),				ACT_BUTTON3		},
	{ TEXT("PL"),				ACT_LAMP		},
	{ TEXT("STR"),				ACT_STRING		},
	{ TEXT("NUM"),				ACT_NUM			},
	{ TEXT("DAT"),				ACT_DATE		},
	{ TEXT("TIM"),				ACT_TIME		},
	{ TEXT("LBL"),				ACT_LABEL		},
	{ TEXT("LST"),				ACT_LIST		},
	{ TEXT("BMP"),				ACT_BITMAP		},
	{ TEXT("PB"),				ACT_BUTTON1_USER},
	{ TEXT("PB"),				ACT_BUTTON2_USER},
	{ TEXT("PBC"),				ACT_BUTTON3_USER},
	{ TEXT("PL"),				ACT_LAMP_USER	},
	{ TEXT("STR"),				ACT_STRING_USER	},
	{ TEXT("NUM"),				ACT_NUM_USER	},
	{ TEXT("DAT"),				ACT_DATE_USER	},
	{ TEXT("TIM"),				ACT_TIME_USER	},
	{ TEXT("LBL"),				ACT_LABEL_USER	},
	{ TEXT("LST"),				ACT_LIST_USER	},
	{ TEXT("BMP"),				ACT_BITMAP_USER	},

//99.7.19
	{ TEXT("FRM"),				ACT_FRAME		},
	{ TEXT("TBL"),				ACT_TABLE		},
	{ TEXT("USER"),				ACT_USER		},

	{ 0,						0				},
};

static int GetPartsType( _TCHAR* name )
{
	int i;
	for( i=0; sparts_types[i].name != 0; i++ ){
		if( _tcscmp( sparts_types[i].name, name ) == 0 ){
			return sparts_types[i].type;
		}
	}
	return 0;
}

static void InitHandle( PANEL_DATA *pData ,PIPPI_HANDLE phIPPI ,_PIPIPrjHandle pHandle)
{
	phIPPI->ppdData = pData;				//	My data
	
	// for user parts
//	phIPPI->ppdTable = pDoc->GetFrameDataP();
//	phIPPI->pppdPage = pDoc->a_GetPanelDataBASEP();	// Screen data
//??	phIPPI->pPageHead = pPnlData;					// Screen information
//	phIPPI->nActivePage = pDoc->a_GetScreenNumber();// Valid only when there is a current screen number doc

	phIPPI->pProjectFile = &pHandle->ProjHead;				// Project information

//	phIPPI->pDllData = pApp->a_GetpaneldllData();	// DLL information
//	phIPPI->pLdCmStruct = ProjectData->GetldcmStruct();	// CM information storage
	phIPPI->nLang = 0;								// Current language number

	phIPPI->szProjectPath = pHandle->szPrjPath;
//	_tcscpy(phIPPI->szDLLPath , m_SysPath );
//	_tcscat(phIPPI->szDLLPath , BLD_DLL_DIR2 );
	phIPPI->szDLLPath = m_SysPath;				// suitable value

//	phIPPI->pPageHeaders = pApp->GetPageHeadersP();
//??	phIPPI->wReadingPageVer = pPnlData->wPageVer;	// File version

//	// Part path BLDDLL
//	wsprintf( m_szUSERDLLPath, TEXT("%s%s"), pApp->GetCurrentPath(), BLD_USERDLL_DIR2 );
	phIPPI->szUSERDLLPath = m_SysPath;				// suitable value

	phIPPI->szCurrentPath = m_SysPath;				// Startup Path
	phIPPI->nCommNo = 0;
}

#ifndef _LINUX
static int LoadPanelPartsData(_PIPIPrjHandle pHandle ,FILE *file, WORD wProjectVer,CString &szNames)
#else  /* !LINUX */
static int LoadPanelPartsData(_PIPIPrjHandle pHandle ,FILE *file, WORD wProjectVer,TCHAR *szNames)
#endif /* !LINUX */
{
	size_t		ret;
	long		lRet;
	int			unKnouwnParts;
	PANEL_DATA	PnlData;
//	char		buf[50];
	int dllpos;

	// Load video structure
	ret = fread(&PnlData, sizeof(PANEL_DATA), 1, file);
	if (ret != 1) {
		return(-2);
	}

#ifndef _UNICODE
	U2M_PanelData( &PnlData );
#endif	//_UNICODE

	// Read the data attached to each part
	unKnouwnParts = 0;
	lRet = 0;
	int type = GetPartsType( PnlData.szPartsName );
	switch (type) {
	case ACT_TABLE:				//  Table video
#if 0
		{
		PPANEL_TABLE	ptrData = NULL;

		lRet = LoadPanelTableData(file, &ptrData, wProjectVer);
		if (lRet == 0) {
			PnlData.pnlContents.ppnlTable = ptrData;
			PnlData.ulSizeOfData = 0xffffffff;		// KK for Speeding up
		}
		}
#endif
		break;
	case ACT_TABLE_USER:		//  Table USER video
#if 0
		{
		PPANEL_TABLE_USER	ptrData = NULL;

		lRet = LoadPanelTableUserData(file, &ptrData, wProjectVer);
		if (lRet == 0) {
			PnlData.pnlContents.ppnlTableUser = ptrData;
			PnlData.ulSizeOfData = 0xffffffff;		// KK for Speeding up
		}
		}
#endif
		break;
	case ACT_FRAME:				//  Frame video
		{
		lRet = LoadPanelFrameData(pHandle ,file, wProjectVer,szNames);
		}
		break;
	case ACT_USER:				//  User defined video
#if 0
		{
		PPANEL_USER	ptrData = NULL;

		lRet = LoadPanelUserData(file, &ptrData, wProjectVer);
		if (lRet == 0) {
			pInfo->pnlContents.ppnlUser = ptrData;
			pInfo->ulSizeOfData = 0xffffffff;		// KK for Speeding up
		}
		}
#endif
		break;
	default:
		{
			for(dllpos = 0;dllpos < pHandle->pHandle->m_dll_number ;dllpos++)
			{
				if( _tcscmp( pHandle->pHandle->DllInfo[dllpos].dllname, PnlData.szPartsName ) == 0 ){
					break;
				}
			}
			if(dllpos >= pHandle->pHandle->m_dll_number)
			{
				// Process only if size exists
				void* pdata;
				if( (PnlData.ulSizeOfData & 0x7fffffff) != 0 ){
					// In the absence of part DLL
					pdata = malloc( PnlData.ulSizeOfData & 0x7fffffff );
					if (pdata == NULL) {
						return(-6);
					}

					// Load specified size
					ret = fread( pdata, PnlData.ulSizeOfData & 0x7fffffff, 1, file );
					if( ret != 1 ){
						return(-7);
					}
					free(pdata);
				}
				return 0;
			}
			else
			{
				// if there is a part DLL
				long size_of_read;
				IPPI_HANDLE hIPPI;
				void* pvRet;

				InitHandle( &PnlData ,&hIPPI ,pHandle);
				pvRet = pHandle->pHandle->DllInfo[dllpos].IPPINewParts( &hIPPI );
				PnlData.pnlContents.vContents = pvRet;
				if( pvRet != NULL ){
					// I will set the version once
					IPPI_PARTSINFO data;
					if( !pHandle->pHandle->DllInfo[dllpos].IPPIOnCommand( NULL, IPPI_COMMAND_GET_PARTS_INFO, NULL, &data ) ){
						PnlData.nVersion = data.szVersion;
					}
					if( !pHandle->pHandle->DllInfo[dllpos].IPPIOnCommand( &hIPPI, IPPI_COMMAND_READ_PARTS, file, &size_of_read ) )
					{
						// related file acquisition request
#ifndef _LINUX
						CString str;
						if( !pHandle->pHandle->DllInfo[dllpos].IPPIOnCommand( &hIPPI, IPPI_COMMAND_GET_DATAFILE, NULL, &str ) ){
							if(szNames != _T(""))
								szNames += _T(",");
							szNames += str;		// Save as "name1, nam2" format
						}
#else  /* !LINUX */
#endif /* !LINUX */
						return 0;
					}
				}
				pHandle->pHandle->DllInfo[dllpos].IPPIDeleteParts( &hIPPI );
			}
		}
		unKnouwnParts = 1;
		break;
	}

	if (unKnouwnParts != 0) {
		return(-3);
	}

	if (lRet != 0) {
		return(-4);
	}

	return(0);
}

static PPANEL_FRAME AllocPanelFrameData(void)
{
	PPANEL_FRAME	ptrPnl = NULL;

	ptrPnl = (PPANEL_FRAME)malloc(sizeof(PANEL_FRAME));
	if (ptrPnl == NULL) {
		return(NULL);
	}
	memset(ptrPnl, 0, sizeof(PANEL_FRAME));

    ptrPnl->addressCtrlInput.nType = TYPE_SHORT;     //  Control: For input
    ptrPnl->addressCtrlInput.data.sData = 1;         //  Control: For input
    ptrPnl->addressCtrlDisp.nType = TYPE_SHORT;      //  Control: for display
    ptrPnl->addressCtrlDisp.data.sData = 1;          //  Control: for display
	
	return(ptrPnl);
}
static void FreePanelFrameData(PPANEL_FRAME pData)
{
	if (pData == NULL) {
		return;
	}

	// Release frame information
	free(pData);
	return;
}
static int LoadPanelFrameData(_PIPIPrjHandle pHandle ,FILE *file, WORD wProjectVer,CString &szNames)
{
	int				i, j;
	size_t			ret;
	PANEL_FRAME		ptrData;
	long			lRet;
	WORD			pwActNumInPage[PAGE_MAX_IN_FRAME];

	// Read frame information
	ret = fread(&ptrData, sizeof(PANEL_FRAME), 1, file);
	if (ret != 1) {
		return(-1);
	}

	memset( pwActNumInPage, 0, sizeof(WORD) * PAGE_MAX_IN_FRAME );
	if (ptrData.wPageMax > 0) {
		ret = fread(pwActNumInPage, sizeof(WORD) * ptrData.wPageMax, 1, file);
		if (ret != 1) {
			return(-2);
		}
	}

	// Secure an animation structure array below the frame page and read
	for (i = 0; i < PAGE_MAX_IN_FRAME; i++) {
		for (j = 0; j < pwActNumInPage[i]; j++) {
			lRet = LoadPanelPartsData(pHandle ,file, wProjectVer,szNames);
			if (lRet != 0) {
				return(-20);
			}
		}
	}

	return(0);
}

#if 0
static int LoadPanelTableData(FILE *file, PPANEL_TABLE *ppInfo, WORD wProjectVer)
{
	int				i;
	int				nCount;						/* Number of items inside the table */
	size_t			ret;
	PANEL_TABLE		tmpData;
	PPANEL_TABLE	ptrData = NULL;
	PPANEL_DATA		*pptrCellArray = NULL;
	long			lRet;
	char			buf[50];

	// Read table information
	ret = fread(&tmpData, sizeof(PANEL_TABLE), 1, file);
	if (ret != 1) {
		return(-1);
	}

	// Memory acquisition of table information
	ptrData = AllocPanelTableData();
	if (ptrData == NULL) {
		return(-10);
	}

	// Copy loaded table information
	memcpy(ptrData, &tmpData, sizeof(PANEL_TABLE));
	ptrData->pppnldataCell = NULL;

	// =============================================================
	// Confirm the number of parts in the table
	// When item names are checked, the item name part becomes a label part
	// As for the number of parts, it is the same as in the case where the item name is not checked,
	// X * Y Become
	// =============================================================
	nCount = ptrData->nXCell * ptrData->nYCell;

	// Secure an array of pointers to the in-table moving picture structure (+ 1 is the terminator)
	if (nCount > 0) {
		pptrCellArray = (PPANEL_DATA*)malloc(sizeof(PPANEL_DATA) * (nCount + 1));
		if (pptrCellArray == NULL) {
			FreePanelTableData(ptrData);
			return(-11);
		}
		memset(pptrCellArray, 0, sizeof(PPANEL_DATA) * (nCount + 1));
		ptrData->pppnldataCell = pptrCellArray;
	}

	// Read the table internal product information
	for (i = 0; i < nCount; i++) {
		lRet = LoadPanelPartsData(file, &(pptrCellArray[i]), wProjectVer);
		if (lRet != 0) {
			FreePanelTableData(ptrData);
			return(-20);
		}
	}

	// Set read memory area
	*ppInfo = ptrData;
	return(0);
}

static int LoadPanelTableUserData(FILE *file, PPANEL_TABLE_USER *ppInfo, WORD wProjectVer)
{
	int					i;
	int					nCount;						/* Number of items inside the table */
	size_t				ret;
	PANEL_TABLE_USER	tmpData;
	PPANEL_TABLE_USER	ptrData = NULL;
	PPANEL_DATA			*pptrCellArray = NULL;
	long				lRet;
	void				*ptrUser;
	char				buf[50];

	// Read table information
	ret = fread(&tmpData, sizeof(PANEL_TABLE_USER), 1, file);
	if (ret != 1) {
		return(-1);
	}

#ifndef _UNICODE
	U2M_PanelTableUser( &tmpData );
#endif	//_UNICODE

	// Memory acquisition of table information
	ptrData = AllocPanelTableUserData(tmpData.dwUserDataSize);
	if (ptrData == NULL) {
		return(-10);
	}

	// Copy loaded table information
	ptrUser = ptrData->pvUserData;
	memcpy(ptrData, &tmpData, sizeof(PANEL_TABLE_USER));
	ptrData->pvUserData = ptrUser;
	ptrData->pppnldataCell = NULL;

	// =============================================================
	// Confirm the number of parts in the table
	// When item names are checked, the item name part becomes a label part
	// As for the number of parts, it is the same as in the case where the item name is not checked,
	// X * Y Become
	// =============================================================
	nCount = ptrData->nXCell * ptrData->nYCell;

	// Secure an in-table movie structure array
	if (nCount > 0) {
		pptrCellArray = (PPANEL_DATA*)malloc(sizeof(PPANEL_DATA) * (nCount + 1));
		if (pptrCellArray == NULL) {
			FreePanelTableUserData(ptrData);
			return(-11);
		}
		memset(pptrCellArray, 0, sizeof(PPANEL_DATA) * (nCount + 1));
		ptrData->pppnldataCell = pptrCellArray;
	}

	// Read the table internal product information
	for (i = 0; i < nCount; i++) {
		lRet = LoadPanelPartsData(file, &(pptrCellArray[i]), wProjectVer);
		if (lRet != 0) {
			FreePanelTableUserData(ptrData);
			return(-20);
		}
	}

	// Read user data
	if (ptrData->dwUserDataSize > 0) {
		ret = fread(ptrUser, ptrData->dwUserDataSize, 1, file);
		if (ret != 1) {
			FreePanelTableUserData(ptrData);
			return(-4);
		}
	}

	// Set read memory area
	*ppInfo = ptrData;
	return(0);
}

static int LoadPanelUserData(FILE *file, PPANEL_USER *ppInfo, WORD wProjectVer)
{
	size_t			ret;
	PANEL_USER		tmpData;
	PPANEL_USER		ptrData;
	void			*ptrUser;

	// Read user defined part information
	ret = fread(&tmpData, sizeof(PANEL_USER), 1, file);
	if (ret != 1) {
		return(-1);
	}
#ifndef _UNICODE
	U2M_PanelUser( &tmpData );
#endif	//_UNICODE

	// Memory acquisition for user defined part information
	ptrData = AllocPanelUserData(tmpData.dwUserDataSize);
	if (ptrData == NULL) {
		return(-10);
	}

	// Copy imported user defined part information
	ptrUser = ptrData->pvUserData;
	memcpy(ptrData, &tmpData, sizeof(PANEL_USER));
	ptrData->pvUserData = ptrUser;

	// Read user data
	if (ptrData->dwUserDataSize > 0) {
		ret = fread(ptrUser, ptrData->dwUserDataSize, 1, file);
		if (ret != 1) {
			FreePanelUserData(ptrData);
			return(-4);
		}
	}

	// Set read memory area
	*ppInfo = ptrData;
	return(0);
}
#endif
#endif /* !LINUX */
