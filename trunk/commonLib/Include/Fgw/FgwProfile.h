/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 20002
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _FGW_FgwProfile_h_
#define _FGW_FgwProfile_h_

#pragma message(__FILE__)

//#include <Fgw/FgwGenericType.h>
#include <Fgw/FgwGenericType.h>

#ifdef __cplusplus
extern "C" {
#endif


//---------------------------------------------
// node type definition
//---------------------------------------------
#define FGWPROFILE_TYPE_NON		0
#define FGWPROFILE_TYPE_SECTION	1
#define FGWPROFILE_TYPE_ENTRY	2
#define FGWPROFILE_TYPE_COMMENT	3
#define FGWPROFILE_TYPE_TEXT	4

//---------------------------------------------
// structure definition
//---------------------------------------------
typedef struct _tagFgwProfileNode {
	char *lineText;
	int  type;
	struct _tagFgwProfileNode *prev;
	struct _tagFgwProfileNode *next;
} tFgwProfileNode, *pFgwProfileNode;

typedef struct _tagFgwProfile {
	char filename[MAX_PATH];
	WORD type;
	pFgwProfileNode	top;
	pFgwProfileNode	last;
} tFgwProfileHandle, *pFgwProfileHandle;

//---------------------------------------------
// search direction
//---------------------------------------------
#define FGWPROFILE_SEARCH_DIRECTION_MATCH	0
#define FGWPROFILE_SEARCH_DIRECTION_NEXT	1
#define FGWPROFILE_SEARCH_DIRECTION_PREV	2



//////////////////////////////////////////////////////
//  prototype
//////////////////////////////////////////////////////

//==================================================
//	FgwProfile
//==================================================
//--------------------------------------------
int FgwProfile_getString(
	const char* sectionDir,	       //max len :MAX_PATH
	const char* entry,
	const char* defaultString,
	char* userbuf,
	int userbuflen,
	const char* rootFileName
	);
//--------------------------------------------
int	FgwProfile_getLong(
	char* section,
	char* entry,
	long defaultValue,
	long* valuePtr,
	char* fileName
	);
//--------------------------------------------
int	FgwProfile_getUnsignedLong(
	char* section,
	char* entry,
	unsigned long defaultValue,
	unsigned long* valuePtr,
	char* fileName
	);
//--------------------------------------------
BOOL FgwProfile_setString(
	const char*sectionDir,
	const char*entry,
	const char* value,
	const char* rootFileName
	);

//--------------------------------------------
BOOL FgwProfile_getUnitId(
	LPSTR fileName,
	LPSTR entryName,
	int* unitId
	);

//-----------------------------------
BOOL FgwProfile_setTickSize(
	LPSTR fileName
	);

#ifdef cFgwPlatform_QNX
//-----------------------------------
BOOL FgwProfile_setPriority(
	LPSTR fileName,
	LPSTR entryName
	);
#define FgwProfile_setPriorityEx	FgwProfile_setPriority

//-----------------------------------
BOOL FgwProfile_setScheduleType(
	char *fileName,
	char *entryName
	);
#endif //ifdef  cFgwPlatform_QNX


//==================================================
//	PrivateProfile: Windows compatible Profile(.INI)
//==================================================
//-----------------------------------
int GetPrivateProfileString(
	const char*,			/*in :section,*/
	const char*,			/*in :entry,*/
	const char*,			/*in :defaultString,*/
	char *,				/*out:userbuf,*/
	int,				/*in :userbuflen,*/
	const char*			/*in :filename*/
);

//-----------------------------------
BOOL WritePrivateProfileString(
	const char* section,
	const char* entry,
	const char* value,
	const char* fileName
	);


//////////////////////////////////////////////////////
// FgwProfile (QNX only)
//////////////////////////////////////////////////////
#ifdef cFgwPlatform_QNX
//-----------------------------------
HANDLE FgwProfile_new();

//-----------------------------------
BOOL FgwProfile_load(
	HANDLE handle,
	const char *filename
	);

//-----------------------------------
void FgwProfile_delete(
	HANDLE handle
	);

//-----------------------------------
BOOL FgwProfile_save(
	HANDLE handle
	);

//-----------------------------------
BOOL FgwProfile_saveAs(
	HANDLE handle, 
	const char *filename
	);

//-----------------------------------
int FgwProfile_getStringEx(
	const char* section,
	const char* entry,
	const char* defaultString,
	char* userbuf,
	int userbuflen,
	HANDLE handle
	);

//-----------------------------------
BOOL FgwProfile_setStringEx(
	const char* section,
	const char* entry,
	const char* value,
	HANDLE handle
	);

//-----------------------------------
int	FgwProfile_getLongEx(
	char* section,
	char* entry,
	long defaultValue,
	long* valuePtr,
	HANDLE handle
	);

//-----------------------------------
int	FgwProfile_getUnsignedLongEx(
	char* section,
	char* entry,
	unsigned long defaultValue,
	unsigned long* valuePtr,
	HANDLE handle
	);

//-----------------------------------
BOOL FgwProfileSection_delete(
	const char* section,
	HANDLE handle
	);

//-----------------------------------
BOOL FgwProfileEntry_delete(
	const char* section, 
	const char* entry,
	HANDLE handle
	);

#endif //ifdef  cFgwPlatform_QNX

//-----------------------------------------------------------------------------------
#ifdef __cplusplus
};
#endif

#endif // _FGW_FgwProfile_h_

