// @(h) WSTRIO.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
//	_wfopen
//	swprintf
//	swscanf
//===========================================================================
#include "runv3commoninclude.h"
#include <math.h>
#ifdef DMALLOC
#include "dmalloc.h"
#endif


#define MASK_NAN_E		0x7F800000
#define MASK_NAN_F		0x007FFFFF
#define MASK_DNAN_E		0x7FF00000
#define MASK_DNAN_F		0x000FFFFF




//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------
int	swscanf(const WCHAR *buffer, const CHAR *format, void *val)
/* @@@ 機能していないため変更00/03/10 Naka パラメータは1個だけ */
{
/* XXX */
	CHAR	szMulti[128+1];
	int cnt;
	memset( szMulti, 0x00, 128 );
	WideCharToMultiByte( CP_ACP, 0, buffer, -1, &szMulti[0], 128, NULL, NULL );
	TRACE0(("wemu : sscanf str=[%s], form=[%s]\n", szMulti, format));
	cnt = sscanf(szMulti,format,val);
	
	return( cnt );
}

//---------------------------------------------------------------------------
//Parameters   パラメータ３個のとき
//Return Values
//---------------------------------------------------------------------------
int	swscanf3(const WCHAR *buffer, const CHAR *format,
				 void *val1, void *val2, void *val3)
{
/* XXX */
	CHAR	szMulti[128+1];
	int cnt;
	memset( szMulti, 0x00, 128 );
	WideCharToMultiByte( CP_ACP, 0, buffer, -1, &szMulti[0], 128, NULL, NULL );
	TRACE0(("wemu : sscanf3 str=[%s], form=[%s]\n", szMulti, format));
	cnt = sscanf(szMulti,format, val1, val2, val3);
	return( cnt );
}
//---------------------------------------------------------------------------
//Parameters   パラメータ６R個のとき
//Return Values
//---------------------------------------------------------------------------
int	swscanf6(const WCHAR *buffer, const CHAR *format,
		 void *val1, void *val2, void *val3, void *val4, void *val5, void *val6)
{
/* XXX */
	CHAR	szMulti[128+1];
	int cnt;
	memset( szMulti, 0x00, 128 );
	WideCharToMultiByte( CP_ACP, 0, buffer, -1, &szMulti[0], 128, NULL, NULL );
	TRACE0(("wemu : sscanf6 str=[%s], form=[%s]\n", szMulti, format));
	cnt = sscanf(szMulti,format,
		 		val1, val2, val3, val4, val5, val6);
	printf( "wemu : sscanf6 cnt=[%d]\n", cnt );
	return( cnt );
}
/* floatの無限、非数、非正規化数チェック */
/**
* @todo 1. 2006.02.02 [NSV660] FB/41 折れ線ｸﾞﾗﾌでREAL値でないときﾛｯｸする
*/
short _isnan_os9( float *pfnum ){
	
	ULONG	ulData;
/* XXX */
	memcpy( (void *)&ulData, (void *)pfnum, 4 );

	if ( ulData == 0 ) return( 0 );
	if ( ((ulData & MASK_NAN_E) == MASK_NAN_E) &&
		 (ulData & MASK_NAN_F)                 ){
			/* todo 1. 2006/02/02 [NSV660] FB/41 初期化漏れ */
		 	*pfnum = 0;
		 	return( 1 );
	}
	if ( ((ulData & MASK_NAN_E) == 0) &&
		 (ulData & MASK_NAN_F)        ){
		 	*pfnum = 0;
	}
	return( 0 );

}

/* doubleの無限、非数、非正規化数チェック */
short _finite_os9( double *pdnum ){

	ULONG	ulData;
	ULONG	ulData2;
		char	*cData;
		int		nret;
		int		sign;
	cData = (char *)pdnum;
//===================================
// [NSV3 Porting] swap required for linux
//===================================
#ifndef _LINUX
	memcpy( (void *)&ulData, (void *)cData, 4 );
// 2000/07/03	Mod (S) Jiang
	memcpy( (void *)&ulData2, (void *)&cData[4], 4 );
#else
	memcpy( (void *)&ulData2, (void *)cData, 4 );
// 2000/07/03	Mod (S) Jiang
	memcpy( (void *)&ulData, (void *)&cData[4], 4 );
#endif
// 2000/07/03	Mod (E) Jiang
	// ０（ゼロ）
		if ( ulData == 0 && ulData2 == 0 ) return( 1 );
		if ( ((ulData & MASK_DNAN_E) == MASK_DNAN_E) &&
			 ((ulData & MASK_NAN_F)                  ||
			  (ulData2 & 0xFFFFFFFF))                ){
			*pdnum = 0;
			return( 0 );
		}
		if ( ((ulData & MASK_DNAN_E) == MASK_DNAN_E) &&
			  (ulData & MASK_DNAN_F) == 0            &&
			  (ulData2 & 0xFFFFFFFF) == 0            ){
			*pdnum = 0;
			return( 0 );
	}
		if ( ((ulData & MASK_DNAN_E) == 0) &&
			 ((ulData & MASK_DNAN_F)       ||
			  (ulData2 & 0xFFFFFFFF))      ){
			*pdnum = 0;
		}
	return( 1 );

}
