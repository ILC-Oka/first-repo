/*****************************************************************************
 *	(c) Copyright OMRON Corporation 2001
 *	All Rights Reserved
******************************************************************************/
#ifndef _EVENT_MEMORY_UTIL_H_
#define _EVENT_MEMORY_UTIL_H_

/*---------IMPORTS		------------------------------------------*/
#include <Fgw/EvtMem.h>

/*---------IMPLEMENTS	------------------------------------------*/
#define _EXPORT EXPORT
#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------
 * parseMemoryAddress: 
 *      in: "<name>, <offset>[, <size> [, <factor>, <locate>]] "
 *----------------------------------------------------------------*/
EXPORT BOOL EmUtil_parseMemoryAddress(
	char* addressString,	/*in: address string*/
	char* memoryName,		/*out: memory name */
	DWORD memoryNameSize,	/*in: memory name area size of byte*/
	EM_ADDRESS* address		/*out: parsed address */
	);

/*----------------------------------------------------------------
 * parseEstimation: 
 * 	logicStr : "true"/"bitor"/"bitand"/"NonZero"/"eq"/"lt"/"le"/"gt"/
 *				"ge"/"gele"/"gtle"/"gtlt"/"PrevBitor"/"PrevBitAND"/
 *				"PrevEq"/"PrevLT"/"PrevLE"/"PrevGT"/"PrevGE"
 *	transitionStr: "[ff],[ft],[tt],[tf]"
 *----------------------------------------------------------------*/
EXPORT BOOL EmUtil_parseEstimation(
	pEM_ESTIMATION estimation,		//out:
	LPTSTR logicStr,				//in :
	DWORD arg1,						//in :
	DWORD arg2,						//in :
	LPTSTR transitionStr,			//in :
	EM_PREVIOUS_RESULT prevResult	//in :	
	);

EXPORT EM_LOGIC_TYPE EmUtil_parseConditionLogic(
	LPTSTR string
	);

EXPORT BOOL EmUtil_parseActions(
	LPTSTR string,
	EM_ACTION action[]
	);
//------------------------------------------------------------------
// sprint address
//      "<name>, <offset>[, <size> [, <factor>, <locate>]] "
//------------------------------------------------------------------
EXPORT BOOL _EmUtil_sprintMemoryAddress(
	EM_ADDRESS* address,
	char* string,
	DWORD stringSize
	);
EXPORT BOOL EmUtil_sprintMemoryAddress(
	HANDLE hMem,
	EM_ADDRESS* address,
	char* string,
	DWORD stringSize
	);
/*------------------------------------------------------------------*/
#pragma pack(1)
#undef _EXTERN
#undef _EXPORT

#pragma pack()

#ifdef __cplusplus
};
#endif

#endif //_EVENT_MEMORY_UTIL_H_
