#ifndef IPSS_ENDIAN_H_
#define IPSS_ENDIAN_H_

#ifdef _LINUX

#include <byteswap.h>
// [NSV3 Porting]: Debug Endian Change
__inline__ void IPSSChgEndian64(void* val)
{
#ifdef CPU_BIGEND
	*(long long*)val = bswap_64(*(long long*)val);
#endif
}

__inline__ void IPSSChgEndian32(void* val)
{
#ifdef CPU_BIGEND
	*(long*)val = bswap_32(*(long*)val);
#endif
}

__inline__ void IPSSChgEndian16(void* val)
{
#ifdef CPU_BIGEND
	*(short*)val = bswap_16(*(short*)val);
#endif
}

#else //_LINUX

void IPSSChgEndian64(void* val);
void IPSSChgEndian32(void* val);
void IPSSChgEndian16(void* val);

#endif //_LINUX

#endif /*IPSS_ENDIAN_H_*/
