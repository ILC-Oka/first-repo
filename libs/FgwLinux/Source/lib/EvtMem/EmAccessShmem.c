/*
 *	(c) Copyright OMRON Corporation 1998,1999-2001,2020
 *		All Rights Reserved
 */
#include <string.h>
#include <stdlib.h>
#include <Fgw/FgwGenlib.h>
#include "EvtMemPrivate.h"

#ifdef DEBUG
	#define		DBGP(a)		printf	a
#else
	#define		DBGP(a)
#endif

/*
 The values are treated as Big Endian inner FGW.
 But this system is assumed as Little Endian, 
 so normally, the values are swapped Byte-order 
 and they are strored as Little Endian in memory.

 If you wish store as Big Endian in memory, define "NO_SWAPfromBE"
*/

#ifdef	DO_SWAP
	static inline void SWAB2(void *ptr)
	{
		BYTE* p = (BYTE*)ptr;
		BYTE c;
		c    = p[0];
		p[0] = p[1];
		p[1] = c;
	}

	static inline void SWAB2C(BYTE *dst, BYTE* src)
	{
		dst[0] = src[1];
		dst[1] = src[0];
	}

	// swab() is memcpy() with swapping
	extern void swab(const void *from, void *to, ssize_t n);
	#define		SWAB(to,from,n)		swab(from,to,n)
#else
	#define		SWAB2(a)
	#define		SWAB2C(a,b)			*(a) = *(b)
	#define		SWAB				memcpy
#endif

#ifdef NO_EmEventNotify

//((((((((((((((((((((((((((((((((((((((((((((((((((((((((((
// Legacy Access Method for EventMemory without Event check
// for accelarate writing EventMemory using by SoftPLC
// changed by Nakamura from original EvtMemLegacyAccess.c
// 99/02/03 (Japanese SETSUBUN day
//((((((((((((((((((((((((((((((((((((((((((((((((((((((((((

#else

//((((((((((((((((((((((((((((((((((((((((((((((((((((((((((
// Legacy Access Method for EventMemory
//((((((((((((((((((((((((((((((((((((((((((((((((((((((((((

extern BOOL EmEvent_OnWriteMemory(
	pFgwEmMemoryHandle hmem,
	int offset,
	WORD newValue
	);

#endif

//==========================================================
//	EmMemory Access Methods : legacy access methods
//==========================================================
//----------------------------------------------------------
static BOOL _read(
	pFgwEmMemoryHandle hmem,
	pEM_ADDRESS	psAddr,
	PVOID		pvBuf,
	DWORD		dwNumberOfBytesBuf
	)
{
	WORD*	memPtr = ((WORD*)hmem->memoryBase) + psAddr->dwWordOffset;

	switch( psAddr->byTypeOfFactor)
	{
	case EM_BIT_TYPE:
		{
			BYTE*	pbRsp = (BYTE*)pvBuf;
			DWORD	sta = psAddr->byLocateOnWord;
			DWORD	trm = sta + psAddr->dwNumberOfFactors;
			DWORD	end;
			WORD	memVal;

			if ( sta >= 16 )
				return FALSE;

			while( sta < trm ){
				memVal = *memPtr;
				SWAB2( &memVal );

				end = min( trm, 15 );
				memVal >>= sta;
				while ( sta <= trm )
				{
					*pbRsp++ = memVal & 1;
					memVal >>= 1;
					sta++;

					if ( sta == 16 ){
						sta = 0;
						memVal = *++memPtr;
						SWAB2( &memVal );
						trm -=
						end = min( trm, 15 );
					}
				}
			}
		}
		break;

	case EM_BYTE_TYPE:
		if ( psAddr->byLocateOnWord ){
			BYTE*	pbRsp = (BYTE*)pvBuf;
#ifdef DO_SWAP
			*pbRsp++ = ((BYTE*)memPtr)[0];
#else
			*pbRsp++ = ((BYTE*)memPtr)[1];
#endif
			memPtr++;
			dwNumberOfBytesBuf--;
			pvBuf = pbRsp;
		}
		SWAB(pvBuf, memPtr, dwNumberOfBytesBuf);
		break;

	case EM_WORD_TYPE:
	case EM_DWORD_TYPE:
		SWAB(pvBuf, memPtr, dwNumberOfBytesBuf);
		break;

	default:
		return FALSE;
	}

	return TRUE;
}
//----------------------------------------------------------
//----------------------------------------------------------
// WORD* val : the pointer of word value
// BYTE* ptn : the bit pattern of bit write data on FINS 0101 command
// DWORD sta : start bit location : 0 - 15
// DWORD end : end   bit location0 - 15
// return    : 
static BYTE* bitWord(WORD* pval, BYTE* ptn, DWORD sta, DWORD end)
{
	WORD	val = *pval;
 	WORD	mask = 1 << sta;
	while( sta++ <= end ){
		if ( *ptn++ == 0 )
			val &= ~mask;
		else
			val |=  mask;		
		mask <<= 1;
	}
	*pval = val;
	return ptn;
}

static BOOL _write(
	pFgwEmMemoryHandle hmem,
	pEM_ADDRESS	psAddr,					//
	PVOID		pvData,					//
	DWORD		dwNumberOfBytesData)	//
{
	WORD* memPtr = ((WORD*)hmem->memoryBase) + psAddr->dwWordOffset;

	switch( psAddr->byTypeOfFactor)
	{
	case EM_BIT_TYPE:
		{
			BYTE*	pbRsp = (BYTE*)pvData;
			DWORD	sta = psAddr->byLocateOnWord;
			DWORD	trm = sta + psAddr->dwNumberOfFactors - 1;
			WORD	memVal;
#ifndef NO_EmEventNotify
			DWORD offset = psAddr->dwWordOffset;
#endif

			if ( sta >= 16 )
				return	FALSE;

			while ( sta <= trm ){
				DWORD	end = min( trm, 15 );

				memVal = *memPtr;

				SWAB2( &memVal );

				pbRsp = bitWord( &memVal, pbRsp, sta, end );

				SWAB2( &memVal );
				*memPtr = memVal;

#ifndef NO_EmEventNotify
				EmEvent_OnWriteMemory(hmem, offset++, memVal);
#endif

				trm -= 16;
				sta = 0;
			}
		}
		break;

	case EM_BYTE_TYPE:
		if ( psAddr->byLocateOnWord ){
			BYTE*	pByte = (BYTE*)memPtr;
			pByte++;
			memcpy( pByte, (BYTE*)pvData, dwNumberOfBytesData );
			break;
		}
		// no break

	case EM_WORD_TYPE:
	case EM_DWORD_TYPE:
#ifndef NO_EmEventNotify
		{
			WORD*	src = (WORD*)pvData;
			int		wcnt = dwNumberOfBytesData/sizeof(WORD);;
			DWORD	offset = psAddr->dwWordOffset;

			while ( wcnt-- > 0)
			{
				SWAB2C( (BYTE*)memPtr, (BYTE*)src );

				EmEvent_OnWriteMemory(hmem, offset++, *src);

				memPtr++;
				src++;
			}
		}
#else
		memcpy( (BYTE*)memPtr, (BYTE*)pvData, dwNumberOfBytesData );
#endif
		break;

	default:
		return FALSE;
	}

	return TRUE;
}

//----------------------------------------------------------
static tFgwEmMemoryAccessMethods gMethods =
{
#ifdef NO_EmEventNotify
#ifdef DO_SWAP
	"EmWOESwap",
#else
	"EmMemoryWOE",
#endif
#else
#ifdef DO_SWAP
	"EmMemorySwap",
#else
	"EmMemory",
#endif
#endif
	NULL,
	NULL,
	_read,
	_write,
	NULL,
	NULL,
	NULL
};

//----------------------------------------------------------
BOOL Method_init(
	pFgwEmMemoryAccessMethods* methods
	)
{
	*methods = &gMethods;
	return TRUE;
}

