#ifndef _NSBS_H_
#define _NSBS_H_

/* Include files */
#include "nsbs_trace.h"
#include "nsbs_alloc.h"

#ifndef _DEBUG
#define NDEBUG
#endif
#include <assert.h>
#include <stdio.h>
#include <time.h>
#include <signal.h>
#include <sys/time.h>

/* DEBUG macro definition */
#if defined(_DEBUG) && defined(NDEBUG)
#error stupid macro definition
#endif

#if 0
#define ASSERT(x)	\
do {			\
	if( x == 0 ){				\
		printf("---ASSERT---\n file: %s(%d)\n\n", __FILE__,__LINE__ );\
	}\
} while (0)
#else
#define ASSERT(x)
#endif

#define __TIMESTMP__ TIMESTAMP

#ifdef _UNICODE
#define GET_BMP_FILE(x,y,z)   GetBitMapFileVir2_unicode((x),(y),(z))
#define LOAD_DWG(x,y)         load_dwg_unicode((x),(y))
#define DROW_CAPTION(w,x,y,z) draw_caption_unicode((w),(x),(y),(z))
#else
#define GET_BMP_FILE(x,y,z)   GetBitMapFileVir2((x),(y),(z))
#define LOAD_DWG(x,y)         load_dwg((x),(y))
#define DROW_CAPTION(w,x,y,z) draw_caption((w),(x),(y),(z))
#endif

inline short BIN2SHORT(const char ptr[])
{
	short parm;
#ifdef CPU_BIGEND
	parm = (ptr[0] << 8) | (ptr[1] & 0xff);
#else
	parm = ((ptr[0] >> 8) & 0xff) | ((ptr[1] << 8) & 0xff00);
#endif
	return parm;
}

inline unsigned short BIT(unsigned short x)
{
	return 1 << (x);
}

inline unsigned char BIT(unsigned char x)
{
	return 1 << (x);
}

inline void _SLEEP(unsigned long dwMilliseconds)
{
#ifdef _OS9000
	error_code	ec;
	u_int32		ticks;
	signal_code	signal;

	if(dwMilliseconds<=1) dwMilliseconds=2;
	ticks = ((u_int32)(dwMilliseconds*CLOCKS_PER_SEC/1000));

	ec = _os_sleep( &ticks, &signal );
#else
	struct timeval val;
	
	val.tv_sec = dwMilliseconds / 1000;
	val.tv_usec = (dwMilliseconds * 1000)%(1000*1000) ;
	
	// 指定した時間、Sleepさせる
	select( 0, NULL, NULL, NULL, &val );
	
	return;
#endif
}

inline void noFunc(...){}

#endif /* !_NSBS_H_ */
