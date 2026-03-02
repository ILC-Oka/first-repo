/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */

#include	<fcntl.h>
#include	<unistd.h>

#include	<string.h>
#include	<stdlib.h>
#include	<fcntl.h>
#include	<sys/stat.h>
#include	<sys/types.h>
#include	<sys/mman.h>

#include	<Fgw/FgwGenlib.h>
#include	<Fgw/FgwError.h>
#include	"EvtMemPrivate.h"
#include	"FgwProfile.h"

#define	cMaxSizeOfFRAM		512*1024	// 512KB
#define	FRAM_SIZE			512*1024	// 512KB

#define		cEmSizeEntry		"NumChannels"
#define		cEmBaseEntry		"MemoryAddress"
#ifdef NB_V1
#include <stdio.h>
#include "fram.h"
#include "FramFileBackend.h"

// 初期化・終了
int initFRAM(void);
void closeFRAM(void);

#define		FRAM_BACKUP_FILE    "/var/lib/fgw/fram_backup.bin"

int initFRAM(void)
{
    return FramBackend_Init(FRAM_BACKUP_FILE, FRAM_SIZE);
}

void closeFRAM(void)
{
    FramBackend_Close();
}

int syncFRAM(int force)
{
    return FramBackend_Sync(force);
}

#else
#define 	FRAM_DEVICE_NAME	"/dev/mtdblock1"
#endif

#ifdef DEBUG
	#define		DBGP(a)		printf	a
#else
	#define		DBGP(a)
#endif

typedef struct 
{
	size_t		addr;			// offset address from top
	size_t		size;			// map size
} tSpecData, *pSpecData;

extern void EmMemory_getProfileSectionName(
	const char* memoryName,
	char* actualSectionBuffer,
	DWORD actualSectionBufferSize
	);

#ifdef	DO_SWAP
	static inline void SWAB2(void *ptr)
	{
		char* p = (char*)ptr;
		char c;
		c    = p[0];
		p[0] = p[1];
		p[1] = c;
	}

	// swab() is memcpy() with swapping
	extern void swab(const void *from, void *to, ssize_t n);
	#define		SWAB(to,from,n)		swab(from,to,n)
#else
	#define		SWAB2(a)
	#define		SWAB(to,from,n)
#endif

//----------------------------------------------------------
static DWORD writeFRAM( DWORD adrs, DWORD bytes, const BYTE *data )
{
	int fd;
	DWORD nWritten;

	if ( data == NULL )
		return	0;

	if ( adrs > (FRAM_SIZE - 1) )
		return	0;

	if ( adrs + bytes > FRAM_SIZE )
		return	0;

#ifndef NB_V1 //暫定 ：6.6で動かないため
	fd = open(FRAM_DEVICE_NAME, O_WRONLY);
	if ( fd < 0 )
		return	0;

	lseek(fd, adrs, SEEK_SET);
	nWritten = write(fd, data, bytes);
	close( fd );
	return nWritten;
#else
    //printf("EmAccessFRAM: writeFRAM calling backend adrs=%u bytes=%u\n", (unsigned int)adrs, (unsigned int)bytes);
    return FramBackend_Write(adrs, bytes, data);
#endif
}

static DWORD readFRAM( DWORD adrs, DWORD bytes, BYTE* data )
{
	int	fd;
	DWORD nRead;

	if ( data == NULL )
		return	0;

	if ( adrs > (FRAM_SIZE - 1) )
		return	0;

	if ( adrs + bytes > FRAM_SIZE )
		return	0;

#ifndef NB_V1 //暫定 ：6.6で動かないため
	fd = open(FRAM_DEVICE_NAME, O_RDONLY);
	if ( fd < 0 )
		return	0;

	lseek(fd, adrs, SEEK_SET);
	nRead = read(fd, data, bytes);
	close( fd );
	return nRead;
#else
    return FramBackend_Read(adrs, bytes, data);
#endif
}



#ifdef NB_V1
// 既存コードとの互換性のため、writeFram/readFramの実体はFramFileBackendへ移動
// ここでは特に実装なし（リンク時にFramFileBackend側のシンボルが使われる）
// ただし staticな内部関数からの参照用にフォワード宣言扱いとするか、
// あるいは FramFileBackend.h を include しているのでそちらを使う
#endif //NB_V1

//----------------------------------------------------------
static BOOL _open(
	pFgwEmMemoryHandle	hmem,
	LPCTSTR				memoryName
)
{
	char		profileSection[MAX_PATH];
	DWORD		size;
	DWORD		addr;

	if ( (hmem == NULL) || (memoryName == NULL) )
		return	FALSE;

	/*
	+-------------------- Allocate info. area --------------------+
	*/
	hmem->accessMethodHandleData = (void*)malloc(sizeof(tSpecData));
	if ( hmem->accessMethodHandleData == NULL )
	{
		mFgwError_pushOsError();
		goto lError;
	}

	memset( hmem->accessMethodHandleData, 0, sizeof( tSpecData ) );

	/*
	+-------------------- Get maxsize from profile --------------------+
	*/
	EmMemory_getProfileSectionName( 
					memoryName,
					profileSection, 
					sizeof(profileSection));

	DBGP(("FRAM:sct=%s\n", profileSection));

	FgwProfile_getLong(
		profileSection,
		cEmSizeEntry,
		cMaxSizeOfFRAM,
		(long*)&size,
		cFGWPROFILE_FILENAME 
	);

	FgwProfile_getLong(
		profileSection,
		cEmBaseEntry,
		cMaxSizeOfFRAM,
		(long*)&addr,
		cFGWPROFILE_FILENAME 
	);

	DBGP(("FRAM:size=%lu\n", size));
	DBGP(("FRAM:addr=%lu\n", addr));

	// Convert to the number of BYTE from the number of WORD
	size *= sizeof(WORD);

	if( (size > cMaxSizeOfFRAM) || (addr >= cMaxSizeOfFRAM) )
	{
		mFgwError_pushPoint();
		return FALSE;
	}

	((pSpecData)(hmem->accessMethodHandleData))->size = size;
	((pSpecData)(hmem->accessMethodHandleData))->addr = addr;

	return TRUE;

lError:
	free(hmem->accessMethodHandleData);
	hmem->accessMethodHandleData = NULL;
	return FALSE;
}

//----------------------------------------------------------
static BOOL _close(
	pFgwEmMemoryHandle hmem
	)
{
	if ( hmem )
	{
		free(hmem->accessMethodHandleData);
		hmem->accessMethodHandleData = NULL;
	}
	return TRUE;
}

//----------------------------------------------------------
static BOOL _read(
	pFgwEmMemoryHandle	hmem,
	pEM_ADDRESS			psAddr,
	PVOID				pvBuf,
	DWORD				dwNumberOfBytesBuf
	)
{
	DWORD		addr; 
	DWORD		size;
	DWORD		ofst;

	if ( (hmem == NULL) || (psAddr == NULL) || (pvBuf == NULL) )
		return	FALSE;

	addr = ((pSpecData)(hmem->accessMethodHandleData))->addr; 
	size = ((pSpecData)(hmem->accessMethodHandleData))->size;

	DBGP(("FRAM:addr=%lu", addr));
	DBGP(("FRAM:size=%lu", size));

	ofst = psAddr->dwWordOffset * sizeof(WORD);
	if ( (ofst + dwNumberOfBytesBuf) > size )
		return	FALSE;
	addr += ofst;

	switch( psAddr->byTypeOfFactor )
	{
	case EM_BIT_TYPE:
		{
			BYTE*	pbRsp = (BYTE*)pvBuf;
			DWORD	sta = psAddr->byLocateOnWord;
			DWORD	trm = sta + psAddr->dwNumberOfFactors;
			WORD 	memVal;

			if ( sta >= 16 )
				return FALSE;

			while( sta < trm ){
				DWORD	end = min( trm, 15 );

				if ( readFRAM( addr, sizeof(WORD), (BYTE*)&memVal ) == 0 )
					return FALSE;
				SWAB2( &memVal );

				memVal >>= sta;
				while ( sta <= end )
				{
					*pbRsp++ = memVal & 1;
					memVal >>= 1;
					sta++;

					if ( sta == 16 ){
						sta = 0;
						trm -= 16;
						end = min( trm, 15 );

						if ( readFRAM( ++addr, sizeof(WORD), (BYTE*)&memVal ) == 0 )
							return FALSE;
						SWAB2( &memVal );
					}
				}
			}
		}
		break;

	case EM_BYTE_TYPE:
		if ( psAddr->byLocateOnWord )
			addr++;
		if ( readFRAM( addr, dwNumberOfBytesBuf, (BYTE*)pvBuf ) == 0 )
			return	FALSE;
		SWAB( pvBuf, pvBuf, dwNumberOfBytesBuf );
		break;

	case EM_WORD_TYPE:
	case EM_DWORD_TYPE:
		DBGP(("FRAM:read[%lu,%lu,%x]\n", addr, dwNumberOfBytesBuf, pvBuf));
		if ( readFRAM( addr, dwNumberOfBytesBuf, (BYTE*)pvBuf ) == 0 )
			return	FALSE;
		SWAB( pvBuf, pvBuf, dwNumberOfBytesBuf );
		break;

	default:
		return FALSE;
	}

	return TRUE;
}

//----------------------------------------------------------
//----------------------------------------------------------
// WORD  val : memory value before writing
// BYTE* ptn : the bit pattern of bit write data on FINS 0101 command
// DWORD sta : start bit location : 0 - 15
// DWORD end : end   bit location0 - 15
// return    : meory value to write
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
	DWORD		addr; 
	DWORD		size;
	DWORD		ofst;

	if ( (hmem == NULL) || (psAddr == NULL) || (pvData == NULL) )
		return	FALSE;

	addr = ((pSpecData)(hmem->accessMethodHandleData))->addr; 
	size = ((pSpecData)(hmem->accessMethodHandleData))->size;

	ofst = psAddr->dwWordOffset * sizeof(WORD);
	if ( (ofst + dwNumberOfBytesData) > size )
		return	FALSE;

	addr += ofst;

	switch( psAddr->byTypeOfFactor )
	{
	case EM_BIT_TYPE:
		{
			BYTE*	pbRsp = (BYTE*)pvData;
			DWORD	sta = psAddr->byLocateOnWord;
			DWORD	trm = sta + psAddr->dwNumberOfFactors - 1;
			WORD	memVal;

			if ( sta >= 16 )
				return	FALSE;

			while ( sta <= trm ){
				DWORD	end = min( trm, 15 );

				if ( readFRAM( addr, sizeof(WORD), (BYTE*)&memVal ) == 0 )
					return	FALSE;

				SWAB2( &memVal );

				pbRsp = bitWord( &memVal, pbRsp, sta, end );

				SWAB2( &memVal );
				if ( writeFRAM( addr++, sizeof(WORD), (BYTE*)&memVal ) == 0 )
					return	FALSE;

				trm -= 16;
				sta = 0;
			}
		}
		break;

	case EM_BYTE_TYPE:
	case EM_WORD_TYPE:
	case EM_DWORD_TYPE:
#ifdef	DO_SWAP
		{
			BYTE* pvSwap = (BYTE*)malloc(dwNumberOfBytesData);
			if ( pvSwap == NULL )
				return	FALSE;

			swab( pvData, pvSwap, dwNumberOfBytesData );

			if ( writeFRAM( addr, dwNumberOfBytesData, pvSwap ) == 0 )
				return	FALSE;
			free( pvSwap );
		}
#else
		if ( writeFRAM( addr, dwNumberOfBytesData, (BYTE*)pvData ) == 0 )
			return	FALSE;
#endif
		break;

	default:
		return FALSE;
	}

	return TRUE;
}

//----------------------------------------------------------
static tFgwEmMemoryAccessMethods gmethods =
{
#ifdef	DO_SWAP
	"EmFRAMSwap",
#else
	"EmFRAMAccess",
#endif
	_open,
	_close,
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
	*methods = &gmethods;
	return TRUE;
}

