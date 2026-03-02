#ifndef _GUI_CONTROLLER_SUPPORT_H_
#define _GUI_CONTROLLER_SUPPORT_H_

typedef short (*GPIFUNC_GWDBWriteData)(unsigned short usGDBID, void *pData, unsigned long ulSize, short fNotify);
typedef short (*GPIFUNC_GWDBReadData)(unsigned short usGDBID, void *pData, unsigned long ulSize);
typedef short (*GPIFUNC_GWScenarioPlay)( unsigned short usPageNo, unsigned short usScenarioNo, short bDependPanel );

typedef short (*GPIFUNC_SizeOfGDBType)( const wchar_t* szTypeName, unsigned int* nSize );

typedef struct _tag_GPIFUNCLIST
{
	GPIFUNC_GWDBWriteData pGWDBWriteData;
	GPIFUNC_GWDBReadData pGWDBReadData;
	GPIFUNC_GWScenarioPlay pGWScenarioPlay;
	GPIFUNC_SizeOfGDBType pSizeOfGDBType;
} GPIFUNCLIST;

#endif // _GUI_CONTROLLER_SUPPORT_H_