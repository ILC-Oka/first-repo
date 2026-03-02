// ============================================================================
// @(h) FILETIME.cpp

//	
//	プロジェクト
//	

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * PNLTimeMinus関数\n
 * FILETIME構造体の引き算を行う関数です。\n
 * 
 * @param TIMESTAMP *ptsOne1 \n
 *         I: 基準時間の構造体 \n
 * @param TIMESTAMP *ptsOne2 \n
 *         I: 経過時間の構造体 \n
 *
 * @return unsigned long 引き算の結果 結果はmsec単位 (大小が逆のときは、pftOne2 - pftOne1) \n
 *
 * @note 
 * @author	98-09-22    普家浩文
 *
 * @todo 1. 2007.07.25 データログが止まる（ある時刻にて正→負になり計算が合わない。）件の横展開。\n
 *					   最上位ビットを落とす。
*/
#ifdef	_LINUX
unsigned long WINAPI PNLTimeMinus(TIMESTAMP *ptsOne1, TIMESTAMP *ptsOne2)
{
	unsigned long	ulOne1 = 0;
	unsigned long	ulOne2 = 0;
	unsigned short	wTick1 = 0;
	unsigned short	wTick2 = 0;

	ASSERT(ptsOne1 != NULL);
	ASSERT(ptsOne2 != NULL);

#if 0
	//ulOne1 = ptsOne1->time*1000+((ptsOne1->tick&0x0000ffff)*CLOCKS_PER_SEC/1000);
	//ulOne2 = ptsOne2->time*1000+((ptsOne2->tick&0x0000ffff)*CLOCKS_PER_SEC/1000);

	// todo 1. 最上位ビットを無視する。
	ulOne1 = ptsOne1->time;
	ulOne1 *= 1000;
	ulOne1 += ( ( ptsOne1->tick & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 );
	ulOne1 &= 0x7FFFFFFF;	// 最上位ビットを落とす。

	ulOne2 =  ptsOne2->time;
	ulOne2 *= 1000;
	ulOne2 += ( ( ptsOne2->tick & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 );
	ulOne2 &= 0x7FFFFFFF;	// 最上位ビットを落とす。

	if ( ulOne1 >= ulOne2 ){
		return( ulOne1-ulOne2 );
	}else{
		return( ulOne2-ulOne1 );
	}
#else
	/// 時刻を引いた後にチッック値を計算し値が循環することを防ぐ方法
	ulOne1 = (unsigned long)ptsOne1->time;
	//===============================================================
	//[NSV3 Porting]:: Flicker changes
	//===============================================================
#ifndef _LINUX			//[NSV3 Porting]: to resolve flicker speed (low, medium and high)
	wTick1 = ( ( ptsOne1->tick & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 );
#else
	wTick1 = ( ( ptsOne1->tick & 0x0000ffff ));
#endif
	ulOne2 = (unsigned long)ptsOne2->time;
#ifndef _LINUX			//[NSV3 Porting]: to resolve flicker speed (low, medium and high)
	wTick2 = ( ( ptsOne2->tick & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 );
#else
	wTick2 = ( ( ptsOne2->tick & 0x0000ffff ));
#endif
//printf("PNLTimeMinus (S) ulOne1[%ld]wTick1[%d],ulOne2[%ld]wTick2[%d]->",ulOne1,wTick1,ulOne2,wTick2);
	if ( ulOne1 < ulOne2 ){
		ulOne2 -= ulOne1;
		if( wTick1 <= wTick2 ) {
			ulOne2 *= 1000;
			ulOne2 += (wTick2-wTick1);
		} else {
			ulOne2 = (ulOne2-1)*1000;
			ulOne2 += ((wTick2+1000)-wTick1);
		}
		ulOne2 &= 0x7FFFFFFF;
//printf("PNLTimeMinus (E) ulOne2[%ld]\n",ulOne2);
		return( ulOne2 );
	} else {
		ulOne1 -= ulOne2;
		if( wTick2 <= wTick1 ) {
			ulOne1 *= 1000;
			ulOne1 += (wTick1-wTick2);
		} else {
			ulOne1 = (ulOne1-1)*1000;
			ulOne1 += ((wTick1+1000)-wTick2);
		}
		ulOne1 &= 0x7FFFFFFF;
//printf("PNLTimeMinus (E) ulOne1[%ld]\n",ulOne1);
		return( ulOne1 );
	}
#endif
}
#else //_LINUX
unsigned __int64 WINAPI PNLTimeMinus(FILETIME *pftOne1, FILETIME *pftOne2)
{
	unsigned __int64 i64One1;
	unsigned __int64 i64One2;

	memmove(&i64One1, pftOne1, sizeof(__int64));
	memmove(&i64One2, pftOne2, sizeof(__int64));
	if ( i64One1 >= i64One2 )
		return((i64One1-i64One2)/10000);
	return((i64One2-i64One1)/10000);
}
#endif//_LINUX

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * PNLTimeMillisecond関数\n
 * FILETIME構造体の引き算を行いミリ秒で返す関数です。\n
 * 
 * @param TIMESTAMP *ptsLast \n
 *         I: 基準時間の構造体 \n
 * @param TIMESTAMP *ptsNow \n
 *         I: 経過時間の構造体 \n
 *
 * @return unsigned long 引き算の結果 結果はmsec単位
 *
 * @note 
 * @author	2007.07.29    S.Nakata
 *
*/
#ifdef	_LINUX
long WINAPI PNLTimeMillisecond(TIMESTAMP *ptsLast, TIMESTAMP *ptsNow)
{
	time_t	tmLast	= 0;		/* 基準時間 */
	WORD	wLast	= 0;		/* 基準時間のティック値 */
	time_t	tmNow	= 0;		/* 現在時間 */
	WORD	wNow	= 0;		/* 現在のティック値 */
	long	lValue = 0;			/* 引き算計算用ワーク */

	ASSERT(ptsLast != NULL);
	ASSERT(ptsNow != NULL);

	/// 時刻を引いた後にチッック値を計算し値が循環することを防ぐ方法
	tmLast  = (time_t)ptsLast->time;
	wLast 	= (WORD)(ptsLast->tick& 0x0000FFFF);
	tmNow	= (time_t)ptsNow->time;
	wNow 	= (WORD)(ptsNow->tick& 0x0000FFFF);

//printf("PNLTimeMillisecond (S) tmLast[%ld]wLast[%d],tmNow[%ld]wTick2[%d]->",tmLast,wLast,tmNow,wNow);
	lValue = (unsigned long)(tmNow-tmLast);			///  経過時刻から基準時刻を引き、秒差を求める
	if(lValue<0){
		/// 異常値
		return 0;
	}
	/// 次にティック値の差を求める
	if( wLast <= wNow ) {
		lValue *= 1000;				/// 経過TICKが基準TICKより大きければ
		lValue += (wNow-wLast);		/// 秒を1000倍しTICK値の差分を足しこむ
	} else {
		if(lValue<1){
			/// 異常値
			return 0;
		}
		lValue = (lValue-1)*1000;	/// 経過TICKが基準TICKより小さければ
		lValue += ((wNow+1000)-wLast);	/// -1秒を1000倍しTICK値の差分を足しこむ
	}
	lValue &= 0x7FFFFFFF;			/// 念のため最上位ビットをマスクしておく。
//printf("PNLTimeMillisecond (E) lValue[%ld]\n",lValue);
	return( lValue );
}
#else //_LINUX
__int64 WINAPI PNLTimeMillisecond(FILETIME *pftLast, FILETIME *pftNow)
{
	unsigned __int64 i64One1;
	unsigned __int64 i64One2;

	memmove(&i64One1, pftLast, sizeof(__int64));
	memmove(&i64One2, pftNow, sizeof(__int64));
	if ( i64One1 >= i64One2 )
		return((i64One1-i64One2)/10000);
	return((i64One2-i64One1)/10000);
}
#endif//_LINUX
