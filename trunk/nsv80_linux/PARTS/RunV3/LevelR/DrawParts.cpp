// @(h) DrawParts.cpp  [SAKAUE_2000_10_02 境界値を実数形式以外で入力された場合0となり処理を続行する]
// @(h) DrawParts.cpp

// @(s) 
//		レベル表示部品の描画関数群
//		本ファイルはINTAPANELの
//		レベル表示部品に関する関数群を集めたものである。
//

#include "partscommoninclude.h"
#include "StructLev.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示表示）
//
// 機能		:	レベル表示表示
//
// 返り値	:	無し
//
// 機能説明	:	レベル表示のメモリと各レンジの表示
//
static short PNLConvBcd2Bin(WORD wBCD,short nSign,short nFlag, short *fErr)
{
	short i,n[4]={0},nVal,nMinus,nKeta;
	WORD wOrg;

	ASSERT(fErr != NULL);

	*fErr = 1;
	wOrg = wBCD;
	nFlag &= 1;
	nMinus = 1;
	if(wBCD & 0x8000){
		if(nSign){
			if(!nFlag){		/* 最上位4bit=fが符号 */
				if((wBCD & 0xf000) == 0xf000){
					wBCD &= 0xfff;
					nMinus = -1;
				}
			} else {
				wBCD &= 0x7fff;
				nMinus = -1;
			}
		}
	}
	nKeta = 4;
	
	for(i=0;i<4;i++){
		n[i] = wBCD & 0xf;
		if(n[i]>9){
			if( i < nKeta )
				return -1;
			else
				break;
		}
		wBCD >>= 4;
	}
	nVal = 0;
	for(i=3;i>=0;i--)
		nVal = nVal*10+n[i];
	*fErr = 0;
	if(nSign && nMinus == -1) return -nVal;
	return nVal;

}
static long PNLConvDBcd2Bin(unsigned long ulBCD,short nSign,short nFlag,short *fErr)
{
	short i,n[8]={0};
	unsigned long ulOrg;
	long lVal,lMinus,nKeta;

	ASSERT(fErr != NULL);

	*fErr = 1;
	ulOrg = ulBCD;
	nFlag &= 1;
	lMinus = 1;
	if(ulBCD & 0x80000000){
		if(nSign){
			if(!nFlag){		/* 最上位4bitが符号 */
				if((ulBCD & 0xf0000000) == 0xf0000000){
					ulBCD &= 0xfffffff;
					lMinus = -1;
				}
			} else {
				ulBCD &= 0x7fffffff;
				lMinus = -1;
			}
		}
	}
	nKeta = 8;
	for(i=0;i<8;i++){
		n[i] = (short)(ulBCD & 0xf);
		if(n[i]>9){
			if( i < nKeta )
				return -1;
			else
				break;
		}
		ulBCD >>= 4;
	}
	lVal = 0;
	for(i=7;i>=0;i--)
		lVal = lVal*10+n[i];
	*fErr = 0;
	if(nSign && lMinus == -1) return -lVal;
	return lVal;

}

void GenifaDrawLevel(
	LPVOID			pHandle,
	LPVOID			pGenifa,
	_rect			*pRect,
	LPVOID			pLevel )
{
	AGSWINDOW_SYS		*agsGS = (AGSWINDOW_SYS	*)pGenifa;
	PPANEL_LEVEL_RUN	pData  = (PPANEL_LEVEL_RUN)pLevel;

	_rect	gr;			// 描画矩形範囲
	_rect	r1;			// レンジ１の矩形
	_rect	r2;			// レンジ２の矩形
	_rect	r3;			// レンジ３の矩形
	BOOL	b1=TRUE;	// レンジ１描画フラグ
	BOOL	b2=TRUE;	// レンジ２描画フラグ
	BOOL	b3=TRUE;	// レンジ３描画フラグ
	short	i;			// カウンタ
	short	nPos;		// 現在の値の画面上の位置
	short	nLength;	// 描画するレベル表示の画面上の長さ
	short	nBrd1;		// 境界線２（小さい方）までのサイズ
	short	nBrd2;		// 境界線１（大きい方）までのサイズ
	short	nOrgp;		// 最小値の画面上の位置
	short   nZerop;		// 0点中心の時の位置

	short	nCol1;		// レンジ１色
	short	nCol2;		// レンジ２色
	short	nCol3;		// レンジ３色

	short	nBackCol1;
	short	nBackCol2;
	short	nBackCol3;

	short	nWk;
	WORD	wWk;
	ULONG	ulWk;
	long	lData;		// 現在の値
	long	lRange;		// 実値の最大長（最大値－最小値）
	long	lRngMax;	// 最大値
	long	lRng1;		// 境界値１
	long	lRng2;		// 境界値２
	long	lRngMin;	// 最小値
	float	fData;		// 現在の値
	float	fRange;		// 実値の最大長（最大値－最小値）
	float	fRngMax;	// 最大値
	float	fRng1;		// 境界値１
	float	fRng2;		// 境界値２
	float	fRngMin;	// 最小値
	double	dRaito;		// 指定サイズと実際のサイズの割合
	double	dOffset;
	short nErr;

	ASSERT(pLevel != NULL);
	// 境界値の取り出し
	switch( pData->nDataFormate ){
		case 0: // short
#ifdef _LINUX		// 00.9.27 K.Konomi NS-Dで一度もプロパティ設定OKをしてない時、Min/MaxがLongになっている不具合を吸収
			ulWk = 0;
			if(pData->numrRngMax.nType == TYPE_LONG){
				IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&ulWk );
				lRngMax = (long)ulWk;
			} else {
				IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&nWk );
				lRngMax = (long)nWk;
			}
			ulWk = 0;
			if(pData->numrRngBrd1.nType == TYPE_LONG){
				IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&ulWk );
				lRng1 = (long)ulWk;
			} else {
				IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&nWk );
				lRng1 = (long)nWk;
			}
			ulWk = 0;
			if(pData->numrRngBrd2.nType == TYPE_LONG){
				IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&ulWk );
				lRng2 = (long)ulWk;
			} else {
				IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&nWk );
				lRng2 = (long)nWk;
			}
			ulWk = 0;
			if(pData->numrRngMin.nType == TYPE_LONG){
				IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&ulWk );
				lRngMin = (long)ulWk;
			} else {
				IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&nWk );
				lRngMin = (long)nWk;
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&nWk );
			lData = (long)nWk;
#else
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&nWk );
			lRngMax = (long)nWk;
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&nWk );
			lRng1 = (long)nWk;
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&nWk );
			lRng2 = (long)nWk;
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&nWk );
			lRngMin = (long)nWk;
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&nWk );
			lData = (long)nWk;
#endif
			break;		
		case 1: // word
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&wWk );
			lRngMax = (long)wWk;
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&wWk );
			lRng1 = (long)wWk;
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&wWk );
			lRng2 = (long)wWk;
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&wWk );
			lRngMin = (long)wWk;
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&wWk );
			lData = (long)wWk;
			break;		
		case 2: // long
			IPSSIsNumrData( &pData->numrRngMax,  (LPVOID)&lRngMax );
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&lRng1 );
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&lRng2 );
			IPSSIsNumrData( &pData->numrRngMin,  (LPVOID)&lRngMin );
			IPSSIsNumrData( &pData->numrMonita,  (LPVOID)&lData );
			fRngMax = (float)lRngMax;
			fRng1 = (float)lRng1;
			fRng2 = (float)lRng2;
			fRngMin = (float)lRngMin;
			fData = (float)lData;
			break;		
		case 3:	// ulong
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&ulWk );
			lRngMax = (long)ulWk;
			fRngMax = (float)ulWk;
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&ulWk );
			lRng1 = (long)ulWk;
			fRng1 = (float)ulWk;
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&ulWk );
			lRng2 = (long)ulWk;
			fRng2 = (float)ulWk;
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&ulWk );
			lRngMin = (long)ulWk;
			fRngMin = (float)ulWk;
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&ulWk );
			lData = (long)ulWk;
			fData = (float)ulWk;
			break;		
		case 4:	// BCD2
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&wWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)wWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&wWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)wWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&wWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)wWk;
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&wWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)wWk;
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&wWk );
			lData = (long)PNLConvBcd2Bin(wWk,0,1,&nErr);
			if( nErr ) return;
			break;		
		case 5:	// BCD2L
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&ulWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&ulWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&ulWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&ulWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&ulWk );
			lData = (long)PNLConvDBcd2Bin( ulWk, 0, 1, &nErr);
			if( nErr ) return;
			break;		
		case 6:	// BCD1
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&wWk );// 2000.2.11
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&wWk );// 2000.2.11
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&wWk );// 2000.2.11
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&wWk );// 2000.2.11
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&wWk );
			lData = (long)PNLConvBcd2Bin(wWk,1,0,&nErr);
			if( nErr ) return;
			break;		
		case 7:	// BCD1L
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&ulWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&ulWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&ulWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&ulWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&ulWk );
			lData = (long)PNLConvDBcd2Bin( ulWk, 1, 0, &nErr);
			if( nErr ) return;
			break;		
		case 8:	// BCD2S
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&wWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&wWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&wWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&wWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)(short)wWk;		// 2000.2.11
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&wWk );
			lData = (long)PNLConvBcd2Bin(wWk,1,1,&nErr);
			if( nErr ) return;
			break;		
		case 9:	// BCD2SL
			IPSSIsNumrData( &pData->numrRngMax, (LPVOID)&ulWk );
			if(pData->addrRngMax.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMax = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
				if( nErr ) return;
			} else {
				lRngMax = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd1, (LPVOID)&ulWk );
			if(pData->addrRngBrd1.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng1 = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
				if( nErr ) return;
			} else {
				lRng1 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngBrd2, (LPVOID)&ulWk );
			if(pData->addrRngBrd2.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRng2 = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
				if( nErr ) return;
			} else {
				lRng2 = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrRngMin, (LPVOID)&ulWk );
			if(pData->addrRngMin.nType > TYPE_DOUBLE){			// 00.11.2 K.Konomi 間接指定時はBCD->BIN変換
				lRngMin = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
				if( nErr ) return;
			} else {
				lRngMin = (long)ulWk;
			}
			IPSSIsNumrData( &pData->numrMonita, (LPVOID)&ulWk );
			lData = (long)PNLConvDBcd2Bin( ulWk, 1, 1, &nErr);
			if( nErr ) return;
			break;		
		case 10:
			IPSSIsNumrData( &pData->numrRngMax,  (LPVOID)&fRngMax );
			IPSSIsNumrData( &pData->numrRngBrd1,  (LPVOID)&fRng1 );
			IPSSIsNumrData( &pData->numrRngBrd2,  (LPVOID)&fRng2 );
			IPSSIsNumrData( &pData->numrRngMin,  (LPVOID)&fRngMin );
			IPSSIsNumrData( &pData->numrMonita,  (LPVOID)&fData );
#ifdef _LINUX
			// [SAKAUE_2000_10_02]
			// [境界値を実数形式以外で入力された場合実数データとして認識できなくなる]
			// [実数データとしてOKかどうかの判定を追加する]
			// [実数データとして認められない場合は0となり処理を続行する]
			// [Start]
			_isnan_os9( &fRngMax );
			_isnan_os9( &fRng1 );
			_isnan_os9( &fRng2 );
			_isnan_os9( &fRngMin );
			_isnan_os9( &fData );
			// [End]
#endif /*OS9000*/
			break;		
	}

	// 各レンジの色の取り出し
	IPSSIsNumrData( &pData->numrRngCol1, (LPVOID)&nCol1 );
	IPSSIsNumrData( &pData->numrRngCol2, (LPVOID)&nCol2 );
	IPSSIsNumrData( &pData->numrRngCol3, (LPVOID)&nCol3 );

	// 各レンジの背景色の取り出し
	IPSSIsNumrData( &pData->numrBackCol1, (LPVOID)&nBackCol1 );
	IPSSIsNumrData( &pData->numrBackCol2, (LPVOID)&nBackCol2 );
	IPSSIsNumrData( &pData->numrBackCol3, (LPVOID)&nBackCol3 );

	// 描画範囲の矩形を取得
	memcpy( &gr, pRect, sizeof(_rect) );

	// 描画範囲より全レンジの長さを取得
	if ( pData->nDir == 0 || pData->nDir == 1 ){
		nLength = gr.Ymax - gr.Ymin + 1;
		if ( pData->nDir == 0 ) nOrgp = gr.Ymax;
		else					nOrgp = gr.Ymin;
	}
	else{
		nLength = gr.Xmax - gr.Xmin + 1;
		if ( pData->nDir == 2 ) nOrgp = gr.Xmin;
		else					nOrgp = gr.Xmax;
	}
	if ( nLength <= 1 ) return;	

	// 目盛り線の描画 ///////////////////////////////////////////////
	if ( pData->bMemOn ){
		short	nFrom;
		short	nTo;
		short	nOrg;
		short	nMpos;
		double	dCal;

		// 線の色設定
		pen_color( agsGS, pData->nMemCol );

		// 最大値と最小値の目盛り線を描画
		if ( pData->nDir == 0 || pData->nDir == 1 ){
			nFrom = gr.Xmin;
			nTo   = gr.Xmin + pData->nMemSize;
			nOrg  = gr.Ymin;
			move_to( agsGS, nFrom, gr.Ymin );
			line_to( agsGS, nTo,   gr.Ymin );
			move_to( agsGS, nFrom, gr.Ymax );
			line_to( agsGS, nTo,   gr.Ymax );
			gr.Xmin += pData->nMemSize;
		}
		else{
			nFrom = gr.Ymin;
			nTo   = gr.Ymin + pData->nMemSize;
			nOrg  = gr.Xmin;
			move_to( agsGS, gr.Xmin, nFrom );
			line_to( agsGS, gr.Xmin, nTo   );
			move_to( agsGS, gr.Xmax, nFrom );
			line_to( agsGS, gr.Xmax, nTo   );
			gr.Ymin += pData->nMemSize;
		}
//2000/10/21 FFBM-486 目盛りの分割数が一つ多い Modified by Y.Tsuji.
//		// 間の目盛り線を描画
		dCal = (double)nLength / (double)(pData->nDivied);

		// 間の目盛り線を描画
		for(i = 1; i < pData->nDivied; i++) {
//2000/10/21 FFBM-486 目盛りの分割数が一つ多い End;
			nMpos = (short)( (double)nOrg + (double)(dCal*i+0.5) );
			if ( pData->nDir == 0 || pData->nDir == 1 ){
				move_to( agsGS, nFrom, nMpos );
				line_to( agsGS, nTo,   nMpos );
			}
			else{
				move_to( agsGS, nMpos, nFrom );
				line_to( agsGS, nMpos, nTo   );
			}
		}
	}

	// 境界値と矩形サイズから各レンジの境界位置を算出 ///////////////
	// 指定された最大値と最小値の差分を取得
	//   ( 範囲が無ければ非表示 )
	if( pData->nDataFormate == 2 || pData->nDataFormate == 3 || pData->nDataFormate == 10 ){ // long or Ulong or float
			fRange = fRngMax - fRngMin;
			dOffset = 0;
		/* APT02-137 最大値の指定の仕方により描画が行われない 2003.03.31 s.okui */
		//if ( fRange <= 0.000001 ) return;	// 2000.2.11
		if ( fRange < 0.000001 ) return;
	}else{
			lRange = lRngMax - lRngMin;
			dOffset = 0;
		/* APT02-137 最大値の指定の仕方により描画が行われない 2003.03.31 s.okui */
		//if ( lRange <= 1 ) return;	
		if ( lRange < 1 ) return;	
	}

	// 実表示サイズと指定サイズの割合を算出
	if(pData->nDataFormate == 2 || pData->nDataFormate == 3 || pData->nDataFormate == 10 ){
		dRaito = (double)fRange / (double)nLength;
	}else{
		dRaito = (double)lRange / (double)nLength;
	}

	dOffset /= dRaito;
	// レンジの境界を算出
	if(pData->nDataFormate == 2 || pData->nDataFormate == 3 || pData->nDataFormate == 10 ){	// long or ulong or float
		if ( fRng1 < fRngMin ) fRng1 = fRngMin;
		if ( fRng1 > fRngMax ) fRng1 = fRngMax;
		if ( fRng2 < fRngMin ) fRng2 = fRngMin;
		if ( fRng2 > fRngMax ) fRng2 = fRngMax;

		if ( fRng2 == fRngMin ){	// レンジ２－３の境界無しの場合
			nBrd1 = -1;				// 　レンジ３を非表示にする
			b3    = FALSE;
		}else{
			nBrd1 = (short)( (double)(fRng2-fRngMin)/dRaito );
		}

		if ( fRng1 <= fRng2   ||	// レンジ２が無い場合または
			 fRng1 == fRngMin ){	// レンジ１－２の境界無しの場合
			nBrd2 = nBrd1;			//	V40DB_5413 レンジ１の先頭をレンジ３の最後にする 2003.04.15
			b2    = FALSE;			//	 レンジ２を非表示にする
		}else{
			nBrd2 = (short)( (double)(fRng1-fRngMin)/dRaito );
		}
	}else{
		if ( lRng1 < lRngMin ) lRng1 = lRngMin;
		if ( lRng1 > lRngMax ) lRng1 = lRngMax;
		if ( lRng2 < lRngMin ) lRng2 = lRngMin;
		if ( lRng2 > lRngMax ) lRng2 = lRngMax;

		if ( lRng2 == lRngMin ){	// レンジ２－３の境界無しの場合
			nBrd1 = -1;				// 　レンジ３を非表示にする
			b3    = FALSE;
		}else{
			nBrd1 = (short)( (double)(lRng2-lRngMin)/dRaito );
		}

		if ( lRng1 <= lRng2   ||	// レンジ２が無い場合または
			 lRng1 == lRngMin ){	// レンジ１－２の境界無しの場合
			nBrd2 = nBrd1;			//	V40DB_5413 レンジ１の先頭をレンジ３の最後にする 2003.04.15
			b2    = FALSE;			//	 レンジ２を非表示にする
		}else{
			nBrd2 = (short)( (double)(lRng1-lRngMin)/dRaito );
		}
	}

	// 境界背景描画
	// 各レンジの矩形描画
	if ( pData->nDir == 0 ){	// 下から上
			set_rect( &r3, gr.Xmin, gr.Ymax-nBrd1, gr.Xmax, gr.Ymax );
//===============================================================================
// [NSV3 Porting] <Pixels for partitions of level meter increased bug ID: 10781>
//===============================================================================
#ifdef _LINUX
			set_rect( &r2, gr.Xmin, gr.Ymax-nBrd2, gr.Xmax, gr.Ymax-nBrd1 );
#else
			set_rect( &r2, gr.Xmin, gr.Ymax-nBrd2, gr.Xmax, gr.Ymax-nBrd1-1 );
#endif/*_LINUX*/
#ifdef _LINUX
			set_rect( &r1, gr.Xmin, gr.Ymin, gr.Xmax, gr.Ymax-nBrd2 );
#else
			set_rect( &r1, gr.Xmin, gr.Ymin, gr.Xmax, gr.Ymax-nBrd2-1 );
#endif/*_LINUX*/
	}
	else if ( pData->nDir == 1 ){	// 上から下
			set_rect( &r3, gr.Xmin, gr.Ymin, gr.Xmax, gr.Ymin+nBrd1 );
			set_rect( &r2, gr.Xmin, gr.Ymin+nBrd1+1, gr.Xmax, gr.Ymin+nBrd2 );
			set_rect( &r1, gr.Xmin, gr.Ymin+nBrd2+1, gr.Xmax, gr.Ymax );
	}
	else if ( pData->nDir == 2 ){	// 左から右
			set_rect( &r3, gr.Xmin, gr.Ymin, gr.Xmin+nBrd1, gr.Ymax );
			set_rect( &r2, gr.Xmin+nBrd1+1, gr.Ymin, gr.Xmin+nBrd2, gr.Ymax );
			set_rect( &r1, gr.Xmin+nBrd2+1, gr.Ymin, gr.Xmax, gr.Ymax );
	}
	else if ( pData->nDir == 3 ){	// 右から左
			set_rect( &r3, gr.Xmax-nBrd1+(short)dOffset, gr.Ymin, gr.Xmax, gr.Ymax );
			set_rect( &r2, gr.Xmax-nBrd2+(short)dOffset, gr.Ymin, gr.Xmax-nBrd1-1+(short)dOffset, gr.Ymax );
			set_rect( &r1, gr.Xmin+(short)dOffset, gr.Ymin, gr.Xmax-nBrd2-1+(short)dOffset, gr.Ymax );
	}
	if ( b3 ) draw_rect( agsGS, &r3, NOLINE, nBackCol3, nBackCol3, 0, agsREP );
	if ( b2 ) draw_rect( agsGS, &r2, NOLINE, nBackCol2, nBackCol2, 0, agsREP );
	if ( b1 ) draw_rect( agsGS, &r1, NOLINE, nBackCol1, nBackCol1, 0, agsREP );

	if(pData->nDataFormate == 2 || pData->nDataFormate == 3 || pData->nDataFormate == 10 ){	// long or ulong or float
		if ( fData <= fRngMin ) fData = fRngMin;
		if ( fData >  fRngMax ) fData = fRngMax;
		/* ０原点の場合のチェック追加 2000.12.19 T.Shimizu */
		/* APT01-171 境界値が０の判定が正しく無い件修正 2002.02.28 T.Shimizu */
		if( pData->bStartPoint ){
			if ( fData > 0 ){
				if ( 0 >= fRngMax ) b1 = FALSE;
				if ( 0 >= fRng1 )   b2 = FALSE;
				if ( 0 >= fRng2 )   b3 = FALSE;
			} else if ( fData < 0 ){
				if ( 0 <= fRng1 )   b1 = FALSE;
				if ( 0 <= fRng2 )   b2 = FALSE;
				if ( 0 <= fRngMin ) b3 = FALSE;
			}
		} else { 
			if ( fData <= fRng1 ) b1 = FALSE;
			if ( fData <= fRng2 ) b2 = FALSE;
			if ( fData <= fRngMin ) b3 = FALSE;
		}
		if ( pData->nDir == 0 || pData->nDir == 3 ){
#ifdef _LINUX
			if(_isnan_os9(&fData)) fData = 0;
#endif /*OS9000*/
			nPos = (short)( (double)nOrgp - (double)(fData-fRngMin)/dRaito );
//===========================================================================
// [NSV3 Porting] <common changes regarding border issues>
//===========================================================================
#ifdef _LINUX
			nPos += 1;	// サイズでは無く位置なので補正
#endif/*_LINUX*/
			if(pData->bStartPoint && fRngMin < 0){		// 0を原点
				nZerop = (short)((double)nOrgp - (double)(0-fRngMin)/dRaito );
				nZerop++;
				if(fData == 0) return;
				if(fData == fRngMin) b3 = TRUE;		// 00.9.28 K.Konomi Bugfix 最小値が描かれない
			} else {
				nZerop = -32768;
			}
		} else{
			nPos = (short)( (double)nOrgp + (double)(fData-fRngMin)/dRaito );
			nPos -= 1;	// サイズでは無く位置なので補正
			if(pData->bStartPoint && fRngMin < 0){		// 0を原点
				nZerop = (short)((double)nOrgp + (double)(0-fRngMin)/dRaito );
				nZerop++;
				if(fData == 0) return;		// 00.9.28 K.Konomi 0の時は描かない
				if(fData == fRngMin) b3 = TRUE;		// 00.9.28 K.Konomi Bugfix 最小値が描かれない
			} else {
				nZerop = -32768;
			}
		}
	}else{
		if ( lData <= lRngMin ) lData = lRngMin;
		if ( lData >  lRngMax ) lData = lRngMax;
		/* ０原点の場合のチェック追加 2000.12.19 T.Shimizu */
		/* APT01-171 境界値が０の判定が正しく無い件修正 2002.02.28 T.Shimizu */
		if( pData->bStartPoint ){
			if ( lData > 0 ){
				if ( 0 >= lRngMax ) b1 = FALSE;
				if ( 0 >= lRng1 )   b2 = FALSE;
				if ( 0 >= lRng2 )   b3 = FALSE;
			} else if ( lData < 0 ){
				if ( 0 <= lRng1 )   b1 = FALSE;
				if ( 0 <= lRng2 )   b2 = FALSE;
				if ( 0 <= lRngMin ) b3 = FALSE;
			}
		} else { 
			if ( lData <= lRng1 )   b1 = FALSE;
			if ( lData <= lRng2 )   b2 = FALSE;
			if ( lData <= lRngMin ) b3 = FALSE;
		}
		if ( pData->nDir == 0 || pData->nDir == 3 ){
			nPos = (short)( (double)nOrgp - (double)(lData-lRngMin)/dRaito );
			nPos += 1;	// サイズでは無く位置なので補正
			if(pData->bStartPoint && lRngMin < 0){		// 0を原点
				nZerop = (short)((double)nOrgp - (double)(0-lRngMin)/dRaito );
				nZerop++;
				if(lData == 0) return;
				if(lData == lRngMin) b3 = TRUE;		// 00.9.28 K.Konomi Bugfix 最小値が描かれない
			} else {
				nZerop = -32768;
			}
		} else{
			nPos = (short)( (double)nOrgp + (double)(lData-lRngMin)/dRaito );
			nPos -= 1;	// サイズでは無く位置なので補正
			if(pData->bStartPoint && lRngMin < 0){		// 0を原点
				nZerop = (short)((double)nOrgp + (double)(0-lRngMin)/dRaito );
				nZerop++;
				if(lData == 0) return;		// 00.9.28 K.Konomi 0の時は描かない
				if(lData == lRngMin) b3 = TRUE;		// 00.9.28 K.Konomi Bugfix 最小値が描かれない
			} else {
				nZerop = -32768;
			}
		}
	}

	// レンジの描画領域が無い場合は戻る
	if ( gr.Xmin > gr.Xmax || gr.Ymin > gr.Ymax ) return;

	// 各レンジの矩形描画
	if ( pData->nDir == 0 ){	// 下から上
//===========================================================================
// [NSV3 Porting] <common changes regarding border issues>
//===========================================================================
#ifndef _LINUX
			set_rect( &r3, gr.Xmin, gr.Ymax-nBrd1, gr.Xmax, gr.Ymax + 1);
#else
			set_rect( &r3, gr.Xmin, gr.Ymax-nBrd1, gr.Xmax, gr.Ymax );
#endif/*_LINUX*/
			set_rect( &r2, gr.Xmin, gr.Ymax-nBrd2, gr.Xmax, gr.Ymax-nBrd1 );

//=====================================================================================
// [NSV3 Porting] <Pixels for partitions of level meter increased bug ID: 10781-scr-2>
//=====================================================================================
#ifndef _LINUX
			set_rect( &r1, gr.Xmin, gr.Ymin, gr.Xmax, gr.Ymax-nBrd2-1 );
#else
			set_rect( &r1, gr.Xmin, gr.Ymin, gr.Xmax, gr.Ymax-nBrd2 );
#endif/*_LINUX*/
	}
	else if ( pData->nDir == 1 ){	// 上から下
			set_rect( &r3, gr.Xmin, gr.Ymin, gr.Xmax, gr.Ymin+nBrd1 );
			set_rect( &r2, gr.Xmin, gr.Ymin+nBrd1+1, gr.Xmax, gr.Ymin+nBrd2 );
			set_rect( &r1, gr.Xmin, gr.Ymin+nBrd2+1, gr.Xmax, gr.Ymax );
	}
	else if ( pData->nDir == 2 ){	// 左から右
			set_rect( &r3, gr.Xmin, gr.Ymin, gr.Xmin+nBrd1, gr.Ymax );
			set_rect( &r2, gr.Xmin+nBrd1+1, gr.Ymin, gr.Xmin+nBrd2, gr.Ymax );
			set_rect( &r1, gr.Xmin+nBrd2+1, gr.Ymin, gr.Xmax, gr.Ymax );
	}
	else if ( pData->nDir == 3 ){	// 右から左
			set_rect( &r3, gr.Xmax-nBrd1, gr.Ymin, gr.Xmax, gr.Ymax );
			set_rect( &r2, gr.Xmax-nBrd2, gr.Ymin, gr.Xmax-nBrd1, gr.Ymax );
			set_rect( &r1, gr.Xmin, gr.Ymin, gr.Xmax-nBrd2-1, gr.Ymax );
	}

	// クリップ領域の設定
	if ( pData->nDir == 0 ){	// 下から上
		gr.Ymin = nPos;
		if(nZerop != -32768)
			gr.Ymax = nZerop;
	}else if ( pData->nDir == 1 ){	// 上から下
		gr.Ymax = nPos;
		if(nZerop != -32768)
			gr.Ymin = nZerop;
	}else if ( pData->nDir == 2 ){	// 左から右
		gr.Xmax = nPos;
		if(nZerop != -32768)
			gr.Xmin = nZerop;
	}else if ( pData->nDir == 3 ){	// 右から左
		gr.Xmin = nPos;
		if(nZerop != -32768)
			gr.Xmax = nZerop;
	}

	rect rClipBox;
	rect rTemp;
	rect rClip;
	RECT rIn;
	set_rect(&gr,gr.Xmin,gr.Ymin,gr.Xmax,gr.Ymax);		// 大小をチェックしてクリップエリアをセット
	rIn.left = gr.Xmin;
	rIn.right = gr.Xmax;
	rIn.top = gr.Ymin;
	rIn.bottom = gr.Ymax;

/* NS_V11-157  描画更新時にクリップ範囲が重ならない場合は描画しない 2001.06.27 T.Shimizu */
	get_clip_rect( agsGS, &rClipBox );
	if( !(rClipBox.Xmin == 0 && rClipBox.Ymin == 0 && rClipBox.Xmax == 0 && rClipBox.Ymax == 0) ){
		if( incept_rect( &rClipBox, &gr, &rTemp ) == 0 ){
			b1 = b2 = b3 = FALSE;
		}
	}

	BOOL bClipped = IPSSStartClip(pHandle,agsGS,&rIn,&rClip);	// 2000.2.16

	// 各レベルの描画（最小値側から）
	if ( b3 ) draw_rect( agsGS, &r3, NOLINE, nCol3, nCol3, 0, agsREP );
	if ( b2 ) draw_rect( agsGS, &r2, NOLINE, nCol2, nCol2, 0, agsREP );
	if ( b1 ) draw_rect( agsGS, &r1, NOLINE, nCol1, nCol1, 0, agsREP );
	if(bClipped) clip_rect(agsGS,&rClip);
}
