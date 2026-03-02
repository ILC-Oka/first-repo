// OS-9用のユニコード用インクルードファイル

#ifndef _LINUX

#if     _MSC_VER > 1000
#pragma once
#endif

#ifndef _MAC


#ifndef _INC_WCHAR
#define _INC_WCHAR

#ifndef	_OS9000
#if     !defined(_WIN32) && !defined(_MAC)
#error ERROR: Only Mac or Win32 targets supported!
#endif
#endif /*_OS9000*/


#ifdef  _MSC_VER
#pragma pack(push,8)
#endif  /* _MSC_VER */

#ifdef  __cplusplus
extern "C" {
#endif


/* Define _CRTIMP */

#ifndef _CRTIMP
#ifdef  _DLL
#define _CRTIMP __declspec(dllimport)
#else   /* ndef _DLL */
#define _CRTIMP
#endif  /* _DLL */
#endif  /* _CRTIMP */

/* Define _CRTIMP */
#ifndef _CRTIMP
#ifdef  _DLL
#define _CRTIMP __declspec(dllimport)
#else   /* ndef _DLL */
#define _CRTIMP
#endif  /* _DLL */
#endif  /* _CRTIMP */

/* Define __cdecl for non-Microsoft compilers */

#if     ( !defined(_MSC_VER) && !defined(__cdecl) )
#define __cdecl
#endif

#ifndef _WCHAR_T_DEFINED
typedef unsigned short WCHAR;
#define _WCHAR_T_DEFINED
#endif

#define WCHAR_MIN       0
#define WCHAR_MAX       ((WCHAR)-1)

#ifndef _WCTYPE_T_DEFINED
typedef WCHAR wint_t;
typedef WCHAR wctype_t;
#define _WCTYPE_T_DEFINED
#endif

/* set bit masks for the possible character types */

#define __UPPER          0x1     /* upper case letter */
#define __LOWER          0x2     /* lower case letter */
#define __DIGIT          0x4     /* digit[0-9] */
#define __SPACE          0x8     /* tab, carriage return, newline, */
                                /* vertical tab or form feed */
#define __PUNCT          0x10    /* punctuation character */
#define __CONTROL        0x20    /* control character */
#define __BLANK          0x40    /* space char */
#define __HEX            0x80    /* hexadecimal digit */

#define __LEADBYTE       0x8000                  /* multibyte leadbyte */
#define __ALPHA          (0x0100|__UPPER|__LOWER)  /* alphabetic character */

/* Function prototypes */

#ifndef _WCTYPE_DEFINED

/* Character classification function prototypes */
/* also declared in ctype.h */

_CRTIMP int __cdecl iswalpha(wint_t);
_CRTIMP int __cdecl iswupper(wint_t);
_CRTIMP int __cdecl iswlower(wint_t);
_CRTIMP int __cdecl iswdigit(wint_t);
_CRTIMP int __cdecl iswxdigit(wint_t);
_CRTIMP int __cdecl iswspace(wint_t);
_CRTIMP int __cdecl iswpunct(wint_t);
_CRTIMP int __cdecl iswalnum(wint_t);
_CRTIMP int __cdecl iswprint(wint_t);
_CRTIMP int __cdecl iswgraph(wint_t);
_CRTIMP int __cdecl iswcntrl(wint_t);
_CRTIMP int __cdecl iswascii(wint_t);
_CRTIMP int __cdecl isleadbyte(int);

_CRTIMP WCHAR __cdecl towupper(WCHAR);
_CRTIMP WCHAR __cdecl towlower(WCHAR);

_CRTIMP int __cdecl iswctype(wint_t, wctype_t);

/* --------- The following functions are OBSOLETE --------- */
_CRTIMP int __cdecl is_wctype(wint_t, wctype_t);
/*  --------- The preceding functions are OBSOLETE --------- */

#define _WCTYPE_DEFINED
#endif

#ifndef _WDIRECT_DEFINED

/* also declared in direct.h */

_CRTIMP int __cdecl _wchdir(const WCHAR *);
_CRTIMP WCHAR * __cdecl _wgetcwd(WCHAR *, int);
_CRTIMP WCHAR * __cdecl _wgetdcwd(int, WCHAR *, int);
_CRTIMP int __cdecl _wmkdir(const WCHAR *);
_CRTIMP int __cdecl _wrmdir(const WCHAR *);

#define _WDIRECT_DEFINED
#endif

#ifndef _WIO_DEFINED

/* also declared in io.h */

_CRTIMP int __cdecl _waccess(const WCHAR *, int);
_CRTIMP int __cdecl _wchmod(const WCHAR *, int);
_CRTIMP int __cdecl _wcreat(const WCHAR *, int);
_CRTIMP long __cdecl _wfindfirst(WCHAR *, struct _wfinddata_t *);
_CRTIMP int __cdecl _wfindnext(long, struct _wfinddata_t *);
_CRTIMP int __cdecl _wunlink(const WCHAR *);
_CRTIMP int __cdecl _wrename(const WCHAR *, const WCHAR *);
_CRTIMP int __cdecl _wopen(const WCHAR *, int, ...);
_CRTIMP int __cdecl _wsopen(const WCHAR *, int, int, ...);
_CRTIMP WCHAR * __cdecl _wmktemp(WCHAR *);

#if     _INTEGRAL_MAX_BITS >= 64
_CRTIMP long __cdecl _wfindfirsti64(WCHAR *, struct _wfinddatai64_t *);
_CRTIMP int __cdecl _wfindnexti64(long, struct _wfinddatai64_t *);
#endif

#define _WIO_DEFINED
#endif

#ifndef _WLOCALE_DEFINED

/* wide function prototypes, also declared in wchar.h  */

_CRTIMP WCHAR * __cdecl _wsetlocale(int, const WCHAR *);

#define _WLOCALE_DEFINED
#endif

#ifndef _WPROCESS_DEFINED

/* also declared in process.h */

_CRTIMP int __cdecl _wexecl(const WCHAR *, const WCHAR *, ...);
_CRTIMP int __cdecl _wexecle(const WCHAR *, const WCHAR *, ...);
_CRTIMP int __cdecl _wexeclp(const WCHAR *, const WCHAR *, ...);
_CRTIMP int __cdecl _wexeclpe(const WCHAR *, const WCHAR *, ...);
_CRTIMP int __cdecl _wexecv(const WCHAR *, const WCHAR * const *);
_CRTIMP int __cdecl _wexecve(const WCHAR *, const WCHAR * const *, const WCHAR * const *);
_CRTIMP int __cdecl _wexecvp(const WCHAR *, const WCHAR * const *);
_CRTIMP int __cdecl _wexecvpe(const WCHAR *, const WCHAR * const *, const WCHAR * const *);
_CRTIMP int __cdecl _wspawnl(int, const WCHAR *, const WCHAR *, ...);
_CRTIMP int __cdecl _wspawnle(int, const WCHAR *, const WCHAR *, ...);
_CRTIMP int __cdecl _wspawnlp(int, const WCHAR *, const WCHAR *, ...);
_CRTIMP int __cdecl _wspawnlpe(int, const WCHAR *, const WCHAR *, ...);
_CRTIMP int __cdecl _wspawnv(int, const WCHAR *, const WCHAR * const *);
_CRTIMP int __cdecl _wspawnve(int, const WCHAR *, const WCHAR * const *,
        const WCHAR * const *);
_CRTIMP int __cdecl _wspawnvp(int, const WCHAR *, const WCHAR * const *);
_CRTIMP int __cdecl _wspawnvpe(int, const WCHAR *, const WCHAR * const *,
        const WCHAR * const *);
_CRTIMP int __cdecl _wsystem(const WCHAR *);

#define _WPROCESS_DEFINED
#endif

#ifndef _POSIX_

/* define structure for returning status information */

#ifndef _INO_T_DEFINED
typedef unsigned short _ino_t;      /* i-node number (not used on DOS) */
#if     !__STDC__
/* Non-ANSI name for compatibility */
typedef unsigned short ino_t;
#endif
#define _INO_T_DEFINED
#endif

#ifndef _DEV_T_DEFINED
typedef unsigned int _dev_t;        /* device code */
#if     !__STDC__
/* Non-ANSI name for compatibility */
typedef unsigned int dev_t;
#endif
#define _DEV_T_DEFINED
#endif

#ifndef _OFF_T_DEFINED
typedef long _off_t;                /* file offset value */
#if     !__STDC__
/* Non-ANSI name for compatibility */
typedef long off_t;
#endif
#define _OFF_T_DEFINED
#endif

#ifndef _STAT_DEFINED

struct _stat {
        _dev_t st_dev;
        _ino_t st_ino;
        unsigned short st_mode;
        short st_nlink;
        short st_uid;
        short st_gid;
        _dev_t st_rdev;
        _off_t st_size;
        time_t st_atime;
        time_t st_mtime;
        time_t st_ctime;
        };

#if     !__STDC__
/* Non-ANSI names for compatibility */
struct stat {
        _dev_t st_dev;
        _ino_t st_ino;
        unsigned short st_mode;
        short st_nlink;
        short st_uid;
        short st_gid;
        _dev_t st_rdev;
        _off_t st_size;
        time_t st_atime;
        time_t st_mtime;
        time_t st_ctime;
        };
#endif  /* __STDC__ */

#if     _INTEGRAL_MAX_BITS >= 64
struct _stati64 {
        _dev_t st_dev;
        _ino_t st_ino;
        unsigned short st_mode;
        short st_nlink;
        short st_uid;
        short st_gid;
        _dev_t st_rdev;
        __int64 st_size;
        time_t st_atime;
        time_t st_mtime;
        time_t st_ctime;
        };
#endif

#define _STAT_DEFINED
#endif


#ifndef _WSTAT_DEFINED

/* also declared in stat.h */

_CRTIMP int __cdecl _wstat(const WCHAR *, struct _stat *);

#if     _INTEGRAL_MAX_BITS >= 64
_CRTIMP int __cdecl _wstati64(const WCHAR *, struct _stati64 *);
#endif

#define _WSTAT_DEFINED
#endif

#endif  /* !_POSIX_ */


#ifndef _WSTDIO_DEFINED

/* also declared in stdio.h */

#ifdef  _POSIX_
_CRTIMP FILE * __cdecl _wfsopen(const WCHAR *, const WCHAR *);
#else
_CRTIMP FILE * __cdecl _wfsopen(const WCHAR *, const WCHAR *, int);
#endif

_CRTIMP wint_t __cdecl fgetwc(FILE *);
_CRTIMP wint_t __cdecl _fgetwchar(void);
_CRTIMP wint_t __cdecl fputwc(wint_t, FILE *);
_CRTIMP wint_t __cdecl _fputwchar(wint_t);
_CRTIMP wint_t __cdecl getwc(FILE *);
_CRTIMP wint_t __cdecl getwchar(void);
_CRTIMP wint_t __cdecl putwc(wint_t, FILE *);
_CRTIMP wint_t __cdecl putwchar(wint_t);
_CRTIMP wint_t __cdecl ungetwc(wint_t, FILE *);
_CRTIMP WCHAR * __cdecl fgetws(WCHAR *, int, FILE *);
_CRTIMP int __cdecl fputws(const WCHAR *, FILE *);
_CRTIMP WCHAR * __cdecl _getws(WCHAR *);
_CRTIMP int __cdecl _putws(const WCHAR *);
_CRTIMP int __cdecl fwprintf(FILE *, const WCHAR *, ...);
_CRTIMP int __cdecl wprintf(const WCHAR *, ...);
_CRTIMP int __cdecl _snwprintf(WCHAR *, size_t, const WCHAR *, ...);
_CRTIMP int __cdecl swprintf(WCHAR *, const char *, ...);
_CRTIMP int __cdecl vfwprintf(FILE *, const WCHAR *, va_list);
_CRTIMP int __cdecl vwprintf(const WCHAR *, va_list);
_CRTIMP int __cdecl _vsnwprintf(WCHAR *, size_t, const WCHAR *, va_list);
_CRTIMP int __cdecl vswprintf(WCHAR *, const WCHAR *, va_list);
_CRTIMP int __cdecl fwscanf(FILE *, const WCHAR *, ...);
/* 00/03/10 mod (S) Naka */
_CRTIMP int __cdecl swscanf(const WCHAR *, const CHAR *, void *val);
/* 00/03/10 mod (E) Naka */
/* 00/03/10 add (S) Naka */
_CRTIMP int __cdecl swscanf3(const WCHAR *, const CHAR *, void *val1,void *val2,void *val3);
_CRTIMP int __cdecl swscanf6(const WCHAR *, const CHAR *, void *val1,void *val2,void *val3,void *val4,void *val5,void *val6);
/* 00/03/10 add (E) Naka */
_CRTIMP int __cdecl wscanf(const WCHAR *, ...);
_CRTIMP void __cdecl fgetws_init();	//Ver4 多言語対応

_CRTIMP int __cdecl fgetws_seek(FILE *stream, long offset, int orgin, int nFlag);	// 2004-04-20	Ver6 CSVオフセット保存対応

#define getwc(_stm)     fgetwc(_stm)
#define putwc(_c,_stm)  fputwc(_c,_stm)

_CRTIMP FILE * __cdecl _wfdopen(int, const WCHAR *);
_CRTIMP FILE * __cdecl _wfopen(const WCHAR *, const WCHAR *);
_CRTIMP FILE * __cdecl _wfreopen(const WCHAR *, const WCHAR *, FILE *);
_CRTIMP void __cdecl _wperror(const WCHAR *);
_CRTIMP FILE * __cdecl _wpopen(const WCHAR *, const WCHAR *);
_CRTIMP int __cdecl _wremove(const WCHAR *);
_CRTIMP WCHAR * __cdecl _wtempnam(const WCHAR *, const WCHAR *);
_CRTIMP WCHAR * __cdecl _wtmpnam(WCHAR *);

#define _WSTDIO_DEFINED
#endif


#ifndef _WSTDLIB_DEFINED

/* also declared in stdlib.h */

_CRTIMP WCHAR * __cdecl _itow (int, WCHAR *, int);
_CRTIMP WCHAR * __cdecl _ltow (long, WCHAR *, int);
_CRTIMP WCHAR * __cdecl _ultow (unsigned long, WCHAR *, int);
_CRTIMP double __cdecl wcstod(const WCHAR *, WCHAR **);
_CRTIMP long   __cdecl wcstol(const WCHAR *, WCHAR **, int);
_CRTIMP unsigned long __cdecl wcstoul(const WCHAR *, WCHAR **, int);
_CRTIMP WCHAR * __cdecl _wgetenv(const WCHAR *);
_CRTIMP int    __cdecl _wsystem(const WCHAR *);
_CRTIMP int __cdecl _wtoi(const WCHAR *);
_CRTIMP long __cdecl _wtol(const WCHAR *);

#if     _INTEGRAL_MAX_BITS >= 64
_CRTIMP WCHAR * __cdecl _i64tow(__int64, WCHAR *, int);
_CRTIMP WCHAR * __cdecl _ui64tow(unsigned __int64, WCHAR *, int);
_CRTIMP __int64   __cdecl _wtoi64(const WCHAR *);
#endif

#define _WSTDLIB_DEFINED
#endif

#ifndef _POSIX_

#ifndef _WSTDLIBP_DEFINED

/* also declared in stdlib.h  */

_CRTIMP WCHAR * __cdecl _wfullpath(WCHAR *, const WCHAR *, size_t);
_CRTIMP void   __cdecl _wmakepath(WCHAR *, const WCHAR *, const WCHAR *, const WCHAR *,
        const WCHAR *);
_CRTIMP void   __cdecl _wperror(const WCHAR *);
_CRTIMP int    __cdecl _wputenv(const WCHAR *);
_CRTIMP void   __cdecl _wsearchenv(const WCHAR *, const WCHAR *, WCHAR *);
_CRTIMP void   __cdecl _wsplitpath(const WCHAR *, WCHAR *, WCHAR *, WCHAR *, WCHAR *);

#define _WSTDLIBP_DEFINED
#endif

#endif  /* _POSIX_ */


#ifndef _WSTRING_DEFINED

/* also declared in string.h */

#ifdef  __cplusplus
        #define _WConst_return  const
#else
        #define _WConst_return
#endif

_CRTIMP WCHAR * __cdecl wcscat(WCHAR *, const WCHAR *);
_CRTIMP _WConst_return WCHAR * __cdecl wcschr(const WCHAR *, WCHAR);
_CRTIMP int __cdecl wcscmp(const WCHAR *, const WCHAR *);
_CRTIMP WCHAR * __cdecl wcscpy(WCHAR *, const WCHAR *);
_CRTIMP size_t __cdecl wcscspn(const WCHAR *, const WCHAR *);
_CRTIMP size_t __cdecl wcslen(const WCHAR *);
_CRTIMP WCHAR * __cdecl wcsncat(WCHAR *, const WCHAR *, size_t);
_CRTIMP int __cdecl wcsncmp(const WCHAR *, const WCHAR *, size_t);
_CRTIMP WCHAR * __cdecl wcsncpy(WCHAR *, const WCHAR *, size_t);
_CRTIMP _WConst_return WCHAR * __cdecl wcspbrk(const WCHAR *, const WCHAR *);
_CRTIMP _WConst_return WCHAR * __cdecl wcsrchr(const WCHAR *, WCHAR);
_CRTIMP size_t __cdecl wcsspn(const WCHAR *, const WCHAR *);
_CRTIMP _WConst_return WCHAR * __cdecl wcsstr(const WCHAR *, const WCHAR *);
_CRTIMP WCHAR * __cdecl wcstok(WCHAR *, const WCHAR *);
_CRTIMP WCHAR * __cdecl _wcsdup(const WCHAR *);
_CRTIMP int __cdecl _wcsicmp(const WCHAR *, const WCHAR *);
_CRTIMP int __cdecl _wcsnicmp(const WCHAR *, const WCHAR *, size_t);
_CRTIMP WCHAR * __cdecl _wcsnset(WCHAR *, WCHAR, size_t);
_CRTIMP WCHAR * __cdecl _wcsrev(WCHAR *);
_CRTIMP WCHAR * __cdecl _wcsset(WCHAR *, WCHAR);
_CRTIMP WCHAR * __cdecl _wcslwr(WCHAR *);
_CRTIMP WCHAR * __cdecl _wcsupr(WCHAR *);
_CRTIMP size_t __cdecl wcsxfrm(WCHAR *, const WCHAR *, size_t);
_CRTIMP int __cdecl wcscoll(const WCHAR *, const WCHAR *);
_CRTIMP int __cdecl _wcsicoll(const WCHAR *, const WCHAR *);
_CRTIMP int __cdecl _wcsncoll(const WCHAR *, const WCHAR *, size_t);
_CRTIMP int __cdecl _wcsnicoll(const WCHAR *, const WCHAR *, size_t);

/* Old names */
#define wcswcs wcsstr

#if     !__STDC__

/* prototypes for oldnames.lib functions */
_CRTIMP WCHAR * __cdecl wcsdup(const WCHAR *);
_CRTIMP int __cdecl wcsicmp(const WCHAR *, const WCHAR *);
_CRTIMP int __cdecl wcsnicmp(const WCHAR *, const WCHAR *, size_t);
_CRTIMP WCHAR * __cdecl wcsnset(WCHAR *, WCHAR, size_t);
_CRTIMP WCHAR * __cdecl wcsrev(WCHAR *);
_CRTIMP WCHAR * __cdecl wcsset(WCHAR *, WCHAR);
_CRTIMP WCHAR * __cdecl wcslwr(WCHAR *);
_CRTIMP WCHAR * __cdecl wcsupr(WCHAR *);
_CRTIMP int __cdecl wcsicoll(const WCHAR *, const WCHAR *);

#endif  /* !__STDC__ */

#define _WSTRING_DEFINED
#endif

#ifndef _WTIME_DEFINED

/* also declared in time.h */

_CRTIMP WCHAR * __cdecl _wasctime(const struct tm *);
_CRTIMP WCHAR * __cdecl _wctime(const time_t *);
_CRTIMP size_t __cdecl wcsftime(WCHAR *, size_t, const WCHAR *,
        const struct tm *);
_CRTIMP WCHAR * __cdecl _wstrdate(WCHAR *);
_CRTIMP WCHAR * __cdecl _wstrtime(WCHAR *);

#define _WTIME_DEFINED
#endif



typedef int mbstate_t;
typedef WCHAR _Wint_t;

_CRTIMP wint_t __cdecl btowc(int);
_CRTIMP size_t __cdecl mbrlen(const char *, size_t, mbstate_t *);
_CRTIMP size_t __cdecl mbrtowc(WCHAR *, const char *, size_t, mbstate_t *);
_CRTIMP size_t __cdecl mbsrtowcs(WCHAR *, const char **, size_t, mbstate_t *);

_CRTIMP size_t __cdecl wcrtomb(char *, WCHAR, mbstate_t *);
_CRTIMP size_t __cdecl wcsrtombs(char *, const WCHAR **, size_t, mbstate_t *);
_CRTIMP int __cdecl wctob(wint_t);

#ifdef  __cplusplus
inline int fwide(FILE *, int _M)
        {return (_M); }
inline int mbsinit(const mbstate_t *)
        {return (1); }
inline const WCHAR *wmemchr(const WCHAR *_S, WCHAR _C, size_t _N)
        {for (; 0 < _N; ++_S, --_N)
                if (*_S == _C)
                        return (_S);
        return (0); }
inline int wmemcmp(const WCHAR *_S1, const WCHAR *_S2, size_t _N)
        {for (; 0 < _N; ++_S1, ++_S2, --_N)
                if (*_S1 != *_S2)
                        return (*_S1 < *_S2 ? -1 : +1);
        return (0); }
inline WCHAR *wmemcpy(WCHAR *_S1, const WCHAR *_S2, size_t _N)
        {WCHAR *_Su1 = _S1;
        for (; 0 < _N; ++_Su1, ++_S2, --_N)
                *_Su1 = *_S2;
        return (_S1); }
inline WCHAR *wmemmove(WCHAR *_S1, const WCHAR *_S2, size_t _N)
        {WCHAR *_Su1 = _S1;
        if (_S2 < _Su1 && _Su1 < _S2 + _N)
                for (_Su1 += _N, _S2 += _N; 0 < _N; --_N)
                        *--_Su1 = *--_S2;
        else
                for (; 0 < _N; --_N)
                        *_Su1++ = *_S2++;
        return (_S1); }
inline WCHAR *wmemset(WCHAR *_S, WCHAR _C, size_t _N)
        {WCHAR *_Su = _S;
        for (; 0 < _N; ++_Su, --_N)
                *_Su = _C;
        return (_S); }
}       /* end of extern "C" */
inline WCHAR *wmemchr(WCHAR *_S, WCHAR _C, size_t _N)
        {return ((WCHAR *)wmemchr((const WCHAR *)_S, _C, _N)); }
inline WCHAR *wcschr(WCHAR *_S, WCHAR _C)
        {return ((WCHAR *)wcschr((const WCHAR *)_S, _C)); }
inline WCHAR *wcspbrk(WCHAR *_S, const WCHAR *_P)
        {return ((WCHAR *)wcspbrk((const WCHAR *)_S, _P)); }
inline WCHAR *wcsrchr(WCHAR *_S, WCHAR _C)
        {return ((WCHAR *)wcsrchr((const WCHAR *)_S, _C)); }
inline WCHAR *wcsstr(WCHAR *_S, const WCHAR *_P)
        {return ((WCHAR *)wcsstr((const WCHAR *)_S, _P)); }
#endif

#ifdef  _MSC_VER
#pragma pack(pop)
#endif  /* _MSC_VER */

#endif  /* _INC_WCHAR */


#else   /* ndef _MAC */


/*
 * These definitions are needed on the _MAC as well as _WIN32
 */

typedef int mbstate_t;
typedef WCHAR _Wint_t;


#endif  /* _MAC */

#endif //_LINUX