// generic character manipulation routines

#ifndef GCHAR_H_
#define GCHAR_H_

#include <stdarg.h>
//#include <wchar.h>
#include <limits.h>
#include <string>
#include <algorithm>


template<class T,class U> inline T * gcscat(T *dest, const U *src)
{
	T *s1 = dest;
	const U *s2 = src;
	wint_t c;
	
	/* Find the end of the string.  */
	do
	{
		c = *s1++;
	}
	while (c != 0);
	
	/*	Make S1 point before the next character, so we can increment
		it while memory is read (wins on pipelined cpus).	*/
	s1 -= 2;
	
	do
	{
		c = *s2++;
		*++s1 = c;
	}
	while (c != 0);

	return dest;
}

template<class T,class U> inline T * gcscpy(T *dest, const U *src)
{
	wint_t c;
	T *wcp = dest;
	do
	{
		c = *src++;
		*wcp++ = c;
	}
	while( c != 0 );
	return dest;
}

template<class T> inline size_t gcslen(const T *s)
{
	size_t len = 0;
	while (s[len] != 0)
	{
		++len;
	}
	return len;
}

template<class T,class U> inline T * gcsncpy(T *dest, const U *src, size_t n)
{
	wint_t c;
	T *const s = dest;
	if (n == 0){		//[NSV3 Porting]
		return s;
	}
	--dest;
	do
	{
    	c = *src++;
    	*++dest = c;
    	if (--n == 0)
			return s;
	}
	while( c != 0 );

	//zero_fill
	do
	{
		*++dest = 0;
	}
	while (--n > 0);
	
	return s;
}

template<class T, class U> inline int gcscmp(const T *s1, const U *s2)
{
	wint_t c1, c2;
	if (s1 == s2)
		return 0;
	do
	{
		c1 = (wint_t) *s1++;
		c2 = (wint_t) *s2++;
		if (c1 == 0)
			return c1 - c2;
	}
	while (c1 == c2);
	
	return c1 - c2;
}

template<class T, class U> inline int gcsncmp(const T *s1, const U *s2, size_t n)
{
	wint_t c1 = 0, c2 = 0;
	while (n > 0)
	{
		c1 = (wint_t) *s1++;
		c2 = (wint_t) *s2++;
		if (c1 == 0 || c1 != c2)
			return c1 - c2;
		n--;
	}
	return c1 - c2;
}

template<class T> inline T toglower(T c)
{
	return ( 'A' <= c && c <= 'Z' ) ? ( c - 'A' + 'a' ) : c;
}

template<class T, class U> inline int gcscasecmp (const T *s1, const U *s2)
{
	wint_t c1, c2;
	if (s1 == s2)
		return 0;
	do
	{
		c1 = toglower (*s1++);
		c2 = toglower (*s2++);
		if (c1 == 0)
			break;
	}
	while (c1 == c2);
	return c1 - c2;
}

template<class T, class U> inline int sgprintf (T *_s, size_t n, const U *_format, ...)
{
	//4バイト文字に変換して処理
	size_t nformat = gcslen(_format);
	std::basic_string<wchar_t> format;
	format.resize( nformat );
	std::copy( _format, _format + nformat, format.begin() );
	
	va_list arg;
	va_start (arg, format);
	std::basic_string<wchar_t> s;
	s.resize(n);
	int done = vswprintf ( &s[0], n, format.c_str(), arg );
	va_end (arg);
	gcsncpy( _s, s.c_str(), n );
	return done;
}

//上の関数の4バイト文字専用版
template<> inline int sgprintf (wchar_t *s, size_t n, const wchar_t *format, ...)
{
	va_list arg;
	va_start (arg, format);
	int done = vswprintf (s, n, format, arg);
	va_end (arg);
	return done;
}

//バッファサイズ省略版
template<class T, class U> inline int sgprintf (T *_s, const U *_format, ...)
{
	//4バイト文字に変換して処理
	size_t nformat = gcslen(_format);
	std::basic_string<wchar_t> format;
	format.resize( nformat );
	std::copy( _format, _format + nformat, format.begin() );
	
	va_list arg;
	va_start (arg, format);
	wchar_t s[512];
	int done = vswprintf ( &s[0], 512, format.c_str(), arg);
	va_end (arg);
	gcscpy( _s, s );
	return done;
}

template<> inline int sgprintf (wchar_t *s, const wchar_t *format, ...)
{
	va_list arg;
	va_start (arg, format);
	int done = vswprintf (s, 512, format, arg);
	va_end (arg);
	return done;
}


//WCHAR * gcschr(const WCHAR *, WCHAR);
//size_t gcscspn(const WCHAR *, const WCHAR *);
//WCHAR * gcsncat(WCHAR *, const WCHAR *, size_t);
//WCHAR * gcspbrk(const WCHAR *, const WCHAR *);
//WCHAR * gcsrchr(const WCHAR *, WCHAR);
//size_t gcsspn(const WCHAR *, const WCHAR *);
//WCHAR * gcsstr(const WCHAR *, const WCHAR *);
//WCHAR * gcstok(WCHAR *, const WCHAR *);
//WCHAR * _gcsdup(const WCHAR *);
//int _gcsicmp(const WCHAR *, const WCHAR *);
//int _gcsnicmp(const WCHAR *, const WCHAR *, size_t);
//WCHAR * _gcsnset(WCHAR *, WCHAR, size_t);
//WCHAR * _gcsrev(WCHAR *);
//WCHAR * _gcsset(WCHAR *, WCHAR);
//WCHAR * _gcslwr(WCHAR *);
//WCHAR * _gcsupr(WCHAR *);
//size_t gcsxfrm(WCHAR *, const WCHAR *, size_t);
//int gcscoll(const WCHAR *, const WCHAR *);
//int _gcsicoll(const WCHAR *, const WCHAR *);
//int _gcsncoll(const WCHAR *, const WCHAR *, size_t);
//int _gcsnicoll(const WCHAR *, const WCHAR *, size_t);


template<class T, class U> FILE * _gfopen(const T *_fname, const U *_attr)
{
	char fname[PATH_MAX];
	char attr[128];
	gcscpy(fname, _fname);
	gcscpy(attr, _attr);
	
	return fopen(fname, attr);
}

#if 0
template<class To, class From> std::basic_string<To> _to_string(const From* s)
{
	std::basic_string<To> str;
	size_t len = gcslen(s);
	str.resize(len);
	std::copy( s, s+len, str.begin() );
	return str;
}

#define toC(str) _to_string<char>(str).c_str()
#define toW(str) _to_string<wchar_t>(str).c_str()
#define toT(str) _to_string<TCHAR>(str).c_str()
#endif

//#define wcscat gcscat
//#define wcscpy gcscpy		// [NSV3 Porting]: 153 use wcscpy from WSTRING.cpp
//#define wcslen gcslen
//#define wcsncpy gcsncpy
//#define wcscmp gcscmp
//#define wcsncmp gcsncmp
#define wcscasecmp gcscasecmp
#define _wfopen _gfopen
//#define swprintf sgprintf // [NSV3 Porting]: 109 use swprintf from swprintf.cpp


#endif /*GCHAR_H_*/
