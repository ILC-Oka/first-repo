#ifndef _NSBS_H_
#error this file does not include directly. use nsbs.h
#endif /* !_NSBS_H_ */


#include <stdio.h>
#include <stdarg.h>

/* base macro */
#define __TRACE_PRINT(x)						\
	printf x
#define __TRACE_LOOP(i, start, end, x)					\
do {									\
	for (int i = (start); i < (end); ++i)				\
		printf x;						\
} while (0)
#define __TRACE_W2M(buf, buflen, src, srclen, x)			\
do {									\
	char buf[buflen];						\
	WideCharToMultiByte(CP_ACP, 0, src, srclen, buf, buflen, NULL, NULL); \
	printf x;							\
} while (0)
#define __TRACE_LOOP_WCR(i, start, end, per, x)				\
do {									\
	for (int i = (start); i < (end); ++i) {				\
		if ((i % (per)) == 0)					\
			printf("\n");					\
		printf x;						\
	}								\
} while (0)


#define DEBUG0		(1 << 0)	/* known as _DEBUGPRN */
#define DEBUG1		(1 << 1)	/* known as DPRN */
#define DEBUG2		(1 << 2)	/* known as DBGPRN */
#define DEBUG3		(1 << 3)	/* known as _DBGPRN */
#define DEBUG4		(1 << 4)	/* known as DBGFINS */
#define DEBUG5		(1 << 5)
#define DEBUG6		(1 << 6)
#define DEBUG7		(1 << 7)
#define DEBUG8		(1 << 8)
#define DEBUG9		(1 << 9)
#define DEBUG10		(1 << 10)
#define DEBUG11		(1 << 11)
#define DEBUG12		(1 << 12)
#define DEBUG13		(1 << 13)
#define DEBUG14		(1 << 14)
#define DEBUG15		(1 << 15)
#define DEBUG16		(1 << 16)
#define DEBUG17		(1 << 17)
#define DEBUG18		(1 << 18)
#define DEBUG19		(1 << 19)
#define DEBUG20		(1 << 20)
#define DEBUG21		(1 << 21)
#define DEBUG22		(1 << 22)
#define DEBUG23		(1 << 23)
#define DEBUG24		(1 << 24)
#define DEBUG25		(1 << 25)
#define DEBUG26		(1 << 26)
#define DEBUG27		(1 << 27)
#define DEBUG28		(1 << 28)
#define DEBUG29		(1 << 29)
#define DEBUG30		(1 << 30)
#define DEBUG31		(1 << 31)

#ifndef	DEBUGMASK
 #ifdef DPRN
  #define DEBUGMASK	DEBUG1
 #else
  #ifdef _DEBUGPRN
   #define DEBUGMASK	DEBUG0
  #else
   #define	DEBUGMASK	(0)
  #endif
 #endif
#endif	/* !DEBUGMASK */

#if DEBUGMASK & DEBUG0
#define TRACE0(x)	__TRACE_PRINT(x)
#define TRACE_LOOP0(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#define TRACE_W2M0(buf, buflen, src, srclen, x)	\
	__TRACE_W2M(buf, buflen, src, srclen, x)
#else
#define TRACE0(x)
#define TRACE_LOOP0(i, start, end, x)
#define TRACE_W2M0(buf, buflen, src, srclen, x)
#endif

#if DEBUGMASK & DEBUG1
#define TRACE1(x)
#define TRACE_LOOP1(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#define TRACE_W2M1(buf, buflen, src, srclen, x)	\
	__TRACE_W2M(buf, buflen, src, srclen, x)
#define TRACE_LOOPWCR1(i, start, end, per, x)	\
	__TRACE_LOOP_WCR(i, start, end, per, x)
#else
#define TRACE1(x)
#define TRACE_LOOP1(i, start, end, x)
#define TRACE_W2M1(buf, buflen, src, srclen, x)
#define TRACE_LOOPWCR1(i, start, end, per, x)
#endif

#if DEBUGMASK & DEBUG2
#define TRACE2(x)	__TRACE_PRINT(x)
#define TRACE_LOOP2(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#define TRACE_W2M2(buf, buflen, src, srclen, x)	\
	__TRACE_W2M(buf, buflen, src, srclen, x)
#else
#define TRACE2(x)
#define TRACE_LOOP2(i, start, end, x)
#define TRACE_W2M2(buf, buflen, src, srclen, x)
#endif

#if DEBUGMASK & DEBUG3
#define TRACE3(x)	__TRACE_PRINT(x)
#define TRACE_LOOP3(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#define TRACE_W2M3(buf, buflen, src, srclen, x)	\
	__TRACE_W2M(buf, buflen, src, srclen, x)
#else
#define TRACE3(x)
#define TRACE_LOOP3(i, start, end, x)
#define TRACE_W2M3(buf, buflen, src, srclen, x)
#endif

#if DEBUGMASK & DEBUG4
#define TRACE4(x)	__TRACE_PRINT(x)
#define TRACE_LOOP4(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE4(x)
#define TRACE_LOOP4(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG5
#define TRACE5(x)	__TRACE_PRINT(x)
#define TRACE_LOOP5(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE5(x)
#define TRACE_LOOP5(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG6
#define TRACE6(x)	__TRACE_PRINT(x)
#define TRACE_LOOP6(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE6(x)
#define TRACE_LOOP6(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG7
#define TRACE7(x)	__TRACE_PRINT(x)
#define TRACE_LOOP7(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE7(x)
#define TRACE_LOOP7(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG8
#define TRACE8(x)	__TRACE_PRINT(x)
#define TRACE_LOOP8(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE8(x)
#define TRACE_LOOP8(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG9
#define TRACE9(x)	__TRACE_PRINT(x)
#define TRACE_LOOP9(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE9(x)
#define TRACE_LOOP9(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG10
#define TRACE10(x)	__TRACE_PRINT(x)
#define TRACE_LOOP10(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE10(x)
#define TRACE_LOOP10(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG11
#define TRACE11(x)	__TRACE_PRINT(x)
#define TRACE_LOOP11(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE11(x)
#define TRACE_LOOP11(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG12
#define TRACE12(x)	__TRACE_PRINT(x)
#define TRACE_LOOP12(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE12(x)
#define TRACE_LOOP12(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG13
#define TRACE13(x)	__TRACE_PRINT(x)
#define TRACE_LOOP13(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE13(x)
#define TRACE_LOOP13(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG14
#define TRACE14(x)	__TRACE_PRINT(x)
#define TRACE_LOOP14(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE14(x)
#define TRACE_LOOP14(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG15
#define TRACE15(x)	__TRACE_PRINT(x)
#define TRACE_LOOP15(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE15(x)
#define TRACE_LOOP15(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG16
#define TRACE16(x)	__TRACE_PRINT(x)
#define TRACE_LOOP16(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE16(x)
#define TRACE_LOOP16(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG17
#define TRACE17(x)	__TRACE_PRINT(x)
#define TRACE_LOOP17(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE17(x)
#define TRACE_LOOP17(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG18
#define TRACE18(x)	__TRACE_PRINT(x)
#define TRACE_LOOP18(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE18(x)
#define TRACE_LOOP18(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG19
#define TRACE19(x)	__TRACE_PRINT(x)
#define TRACE_LOOP19(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE19(x)
#define TRACE_LOOP19(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG20
#define TRACE20(x)	__TRACE_PRINT(x)
#define TRACE_LOOP20(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE20(x)
#define TRACE_LOOP20(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG21
#define TRACE21(x)	__TRACE_PRINT(x)
#define TRACE_LOOP21(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE21(x)
#define TRACE_LOOP21(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG22
#define TRACE22(x)	__TRACE_PRINT(x)
#define TRACE_LOOP22(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE22(x)
#define TRACE_LOOP22(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG23
#define TRACE23(x)	__TRACE_PRINT(x)
#define TRACE_LOOP23(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE23(x)
#define TRACE_LOOP23(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG24
#define TRACE24(x)	__TRACE_PRINT(x)
#define TRACE_LOOP24(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE24(x)
#define TRACE_LOOP24(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG25
#define TRACE25(x)	__TRACE_PRINT(x)
#define TRACE_LOOP25(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE25(x)
#define TRACE_LOOP25(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG26
#define TRACE26(x)	__TRACE_PRINT(x)
#define TRACE_LOOP26(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE26(x)
#define TRACE_LOOP26(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG27
#define TRACE27(x)	__TRACE_PRINT(x)
#define TRACE_LOOP27(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE27(x)
#define TRACE_LOOP27(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG28
#define TRACE28(x)	__TRACE_PRINT(x)
#define TRACE_LOOP28(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE28(x)
#define TRACE_LOOP28(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG29
#define TRACE29(x)	__TRACE_PRINT(x)
#define TRACE_LOOP29(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE29(x)
#define TRACE_LOOP29(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG30
#define TRACE30(x)	__TRACE_PRINT(x)
#define TRACE_LOOP30(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE30(x)
#define TRACE_LOOP30(i, start, end, x)
#endif

#if DEBUGMASK & DEBUG31
#define TRACE31(x)	__TRACE_PRINT(x)
#define TRACE_LOOP31(i, start, end, x)	\
	__TRACE_LOOP(i, start, end, x)
#else
#define TRACE31(x)
#define TRACE_LOOP31(i, start, end, x)
#endif


//ログ収集関数
inline int logtrace( const char *format,... )
{
	FILE* fpfp;
	va_list args;
	int r;

	fpfp = fopen( "/h0/log.txt", "a" );
	if( fpfp == NULL ){
		return 0;
	}
	va_start(args,format);
	r=vfprintf(fpfp,format,args);
	va_end(args);
	fclose(fpfp);
	return r;
}

//FINSレスポンスダンプ？
inline void displayRespons(char *msg)
{
	printf("command code = %02x%02x\n", msg[0], msg[1]);
	printf("end code = %02x%02x\n\n", msg[2], msg[3]);
	return;
}

inline void debug_dump(char* msg, int size)
{
	if( size <= 0 ){
		return;
	}
	printf("-Dump size = [%d]-----------------\n", size);
	for( int i=0; i < size ; i++ )
	{
		printf("%02x", (unsigned char)msg[i] );
	}
	printf("\n");
	printf("-----------------------------------\n");
	return;
}
