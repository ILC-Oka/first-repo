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

//===============================================================
//[NSV3 Porting]::  Condition check changes
//===============================================================
#ifdef _LINUX
#define _issjis1(c)    (((c) >= 0x81 && (c) <= 0x9f) || ((c) >= 0xe0 && (c) <= 0xef))		//[NSV3 Porting]
#define _issjis2(c)    (((c) >= 0x40 && (c) <= 0x7e) || ((c) >= 0x80 && (c) <= 0xfc))		//[NSV3 Porting]
#endif

inline short BIN2SHORT(const char ptr[])
{
	short parm;
#ifndef _LINUX
#ifdef CPU_BIGEND
	parm = (ptr[0] << 8) | (ptr[1] & 0xff);
#else
	parm = ((ptr[0] >> 8) & 0xff) | ((ptr[1] << 8) & 0xff00);
#endif
#else
	parm = ((ptr[0] << 8) & 0xff00) | (ptr[1] & 0x00ff);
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

#if 1										//[NSV3 Porting]:Reduce load from _Sleep Function Planio:629
#define		_SLEEP(msec)	_SLEEP2((msec / 1000), (msec * 1000)%(1000*1000) )
#define		Sleep(msec)		_SLEEP(msec)

inline void _SLEEP2(unsigned long sec, unsigned long usec)
{
	struct timeval val;
	val.tv_sec = sec;
	val.tv_usec = usec ;
	select( 0, NULL, NULL, NULL, &val );
}
#else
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
	
	// msec;
	select( 0, NULL, NULL, NULL, &val );
	
	return;
#endif
}
#endif

inline void noFunc(...){}

#endif /* !_NSBS_H_ */
