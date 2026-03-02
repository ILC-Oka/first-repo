// ============================================================================
// @(h) IPSSTagUtl.cpp
// ============================================================================

#ifndef _TAGUTL_H
#define _TAGUTL_H

#include "TagUtlDef.h"

#define	TAG_DEBUG 0
inline void noTagCheckPrintf(...){}

#if TAG_DEBUG
	#define TAG_DEBUG_PRINT		printf
#else
	#define TAG_DEBUG_PRINT
#endif

#include "TagListUse.h"

static CTagListUse	g_TagListUse;
#define CHECK_BOOL				0x0100		//BOOLŒ^
#define CHECK_BYTE				0x0200		//BOOLŒ^
#define CHECK_CHANNEL			0x0300		//CHANNELŒ^
#define CHECK_DCHANNEL			0x0400		//DCHANNELŒ^
#define CHECK_LCHANNEL			0x0500		//LCHANNELŒ^
#define CHECK_BOOL_CHANNEL		0x0600		//BOOL/CHANNELŒ^
#define CHECK_BYTE_CHANNEL		0x0700		//BYTE/CHANNELŒ^
#define CHECK_CHANNEL_DCHANNEL	0x0800		//CHANNEL/DCHANNELŒ^
#define CHECK_BOOL_DCHANNEL		0x0900		//BOOL/DCHANNELŒ^

#define CHECK_MACROSIZE			0xD000		//ƒ}ƒNƒ‚Ìƒ`ƒFƒbƒNˆ—s‚¤(ƒTƒCƒYƒ`ƒFƒbƒN)
#define INVALID_CHECK			0xE000		//ƒ`ƒFƒbƒN‚µ‚È‚¢B
#define INVALID_CHECK_PTMEM		0xE000		//ƒ`ƒFƒbƒN‚µ‚È‚¢B(PTMEM‚Ì‚ÝŽg—p‚·‚é‚½‚ß)
#define ERROR_DATATYPE			0xF000		//ƒGƒ‰[

#define TGCHK_TAGNAMESIZE		20			// ƒGƒ‰[ƒƒbƒZ[ƒW‚Å•\Ž¦‚·‚éƒ^ƒO–¼•¶Žš”

#define DATATYPEERROR_FLG		0xFFFFFF
const unsigned char EIPCOM_SUBRANGE_ERROR_RESPCODE[]		= { 0x20, 0x01, 0x28, 0x80 };
bool IsTagDevice( unsigned short nType );
bool IsStringType( int nTagDataType );
bool IsByteType( int nTagDataType );
int GetAddressNumDataSize( unsigned short nType );
int GetAddressNumDataSizeForByte( unsigned short nType );
int GetAddressNumDataSizeForWord( unsigned short nType );
int GetAddressNumDataType( unsigned short nType );
int GetRecvMonDataSize( unsigned short nType );
unsigned short GetTagDeviceType( int nType );

bool IsDataTypeSize( int nPartDataType, int TagDataType );
bool IsMacroDataSize( int nSize, DWORD dwTagListNo, int TagDataType, DWORD dwArraySize );
bool CheckArraySize( DWORD dwTagListNo, int TagDataType, DWORD dwArraySize );
DWORD GetTagDeviceToListNo( WORD wListNo1, WORD wListNo2 );

void GetListNoToTagDevice( DWORD dwListNo, WORD &wListNo1, WORD &wListNo2 );

WORD SetDataTypeCheckError( WORD wListNo1 );
bool IsDataTypeCheckError( WORD wListNo );

#endif
