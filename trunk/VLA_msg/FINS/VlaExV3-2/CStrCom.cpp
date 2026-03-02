// ============================================================================
// @(h) CstrCom.cpp        

/*///////////////////////////////////////////////////////////////////
//
// 文字列関連共通処理
//
// CSTRCOM.CPP
//
//
/////////////////////////////////////////////////////////////////////
*/

// 修正履歴: 02/12/17 SetAdrStr/GetAdrStrをへmvMakeAdr.cppへ移動	*A*
#include "VlaCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/****************************************************************************/
/*	関数定義																*/
/****************************************************************************/
extern int PNLRetryConfirmOM(char*,short);	/* 異常ﾀﾞｲｱﾛｸﾞ表示関数定義		*/

/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/
extern COMMON_DATA 		*wincmn;	/* Winｶﾊﾞｰ関数用共通ｸﾞﾛｰﾊﾞﾙ構造体定義	*/

/*//////////////////////////////////////////////////////////////////
// ＢＣＤを数値に変換する
//   cBcd  : 元のＣＳＶ文字列
//   nSize : 取り出した項目の受け取りバッファ
// 戻り値　-1:BCDでは無い，　その他:BDC変換後の数値
*/
short BcdToNum( char *pcBcd, short nSize )
{
    char    cWk;
    char    cChg;
    short   nNum;
    short   i;

    // 戻り値クリア
    nNum = 0;

    // バイト数分変換ループ
    for( i=0 ; i<nSize ; i++ ){
        // 初期処理
        nNum *= 100;
        cWk = *( pcBcd + i );

        // 上位４ビット変換
        cChg = cWk & 0xF0;
        cChg >>= 4;
        cChg &= 0x0F;
        if ( cChg > 0x09 ) return( -1 );
        nNum = (short)cChg;
        nNum *= 10;

        // 下位４ビット変換
        cChg =  cWk & 0x0F;
        if ( cChg > 0x09 ) return( -1 );
        nNum += cChg;
    }

    return( nNum );

}

/*///////////////////////////////////////////////////////////////////
// WORDに設定されたBCDを数値に変換する (0x1234→1234)
//   wBcd : WORD内のBCDﾃﾞｰﾀ
//   nFlg : 0:wBcd下位ﾊﾞｲﾄ(2桁),  1:wBcd上位ﾊﾞｲﾄ(2桁),  2:wBcd全て(4桁)
// 戻り値　-1:ﾊﾟﾗﾒｰﾀｴﾗｰ，　その他:BDC変換後の数値
*/
short WBcdToNum( WORD wBcd, short nFlg )
{
    WORD    wWk1;   // 変換元データ
    WORD    wWk2;   //
    char    cBcd1;  // 変換用バイトデータ
    char    cBcd2;  //
    short   nRet1;  // 変換後の数値
    short   nRet2;  //
    short   nNum;   // 変換結果

    // 戻り値クリア
    nNum = 0;

    // 変換元データ
    wWk1 = wWk2 = wBcd;
    wWk1 &= 0xFF00;
    wWk1 >>= 8;
    wWk2 &= 0x00FF;

    // 変換元データをBCD変換用バイトデータへ
    cBcd1 = (char)wWk1;
    cBcd2 = (char)wWk2;
    
    // BCD変換
    nRet1 = BcdToNum( &cBcd1, 1 );
    nRet2 = BcdToNum( &cBcd2, 1 );

    // 変換後の数値
    if ( nFlg == 0 ){
        nNum = nRet2;
    }
    else if ( nFlg == 1 ){
        nNum = nRet1;
    }
    else if ( nFlg == 2 ){
        nNum = nRet1 * 100 + nRet2;
    }
    else{
        nNum = -1;
    }

    return( nNum );

}

/***********************************************************************
	ｉｎｔ（数値）　を　１６進数０詰め２桁に変換
***********************************************************************/
char *ati02X(char *buf,unsigned short n)
{
	unsigned short i;
	
	i = (USHORT)((n>>4)&0x0f);
	if(i<10){
		*buf++ = (char)(i+'0');
	}else{
		*buf++ = (char)((i-10)+'A');
	}
	i = (USHORT)(n&0x0f);
	if(i<10){
		*buf++ = (char)(i+'0');
	}else{
		*buf++ = (char)((i-10)+'A');
	}
	return(buf);
}

/***********************************************************************
	ｉｎｔ（数値）　を　１６進数０詰め４桁に変換
***********************************************************************/
char *ati04X(char *buf,unsigned short n)
{
	unsigned short i;
	
	i = (USHORT)((n>>12)&0x0f);
	if(i<10){
		*buf++ = (char)(i+'0');
	}else{
		*buf++ = (char)((i-10)+'A');
	}
	i = (USHORT)((n>>8)&0x0f);
	if(i<10){
		*buf++ = (char)(i+'0');
	}else{
		*buf++ = (char)((i-10)+'A');
	}
	i = (USHORT)((n>>4)&0x0f);
	if(i<10){
		*buf++ = (char)(i+'0');
	}else{
		*buf++ = (char)((i-10)+'A');
	}
	i = (USHORT)(n&0x0f);
	if(i<10){
		*buf++ = (char)(i+'0');
	}else{
		*buf++ = (char)((i-10)+'A');
	}
	return(buf);
}

/***********************************************************************
	ｉｎｔ（数値）　を　１０進数０詰め４桁に変換
***********************************************************************/
char *ati04d(char *buf,unsigned short n)
{
	short i;

	for(i=3;i>=0;i--){
		*(buf+i) = (char)((n%10)+'0');
		n=(USHORT)(n/10);
	}
	return(buf+4);
}

/***********************************************************************
	ｉｎｔ（数値）　を　１０進数０詰め２桁に変換
***********************************************************************/
char *ati02d(char *buf,unsigned short n)
{
	short i;

	for(i=1;i>=0;i--){
		*(buf+i) = (char)((n%10)+'0');
		n=(USHORT)(n/10);
	}
	return(buf+2);
}

/***********************************************************************
	ｉｎｔ（数値）　を　１０進数に変換
***********************************************************************/
char *ati_d(char *buf,unsigned short n)
{
	ASSERT(buf!=NULL);
	
	sprintf( buf, "%d", n );
	for(;*(buf);){
		buf++;
	}
	return(buf);
}
/***********************************************************************
	ｉｎｔ（数値）　を　１０進数＋１６進数に変換
***********************************************************************/
char *ati_dh(char *buf,unsigned short n)
{
	ASSERT(buf!=NULL);
	
	unsigned short syou;
	unsigned short amari;

	syou = (USHORT)(n / 16);
	amari =(USHORT)(n % 16);

	sprintf( buf, "%d%X", syou, amari );
	for(;*(buf);){
		buf++;
	}
	return(buf);
}

/***********************************************************************
	ｉｎｔ（数値）　を　１０進数０詰め６桁に変換
***********************************************************************/
char *ati06d(char *buf,unsigned short n)
{
	short i;
	
	for(i=5;i>=0;i--){
		*(buf+i) = (char)((n%10)+'0');
		n=(USHORT)(n/10);
	}
	return(buf+6);
}

/*--------------------------------------------------------------------------
//
//  機能     : エラー表示処理
//  
//  機能説明 : 自動復帰ありなしにより、エラーダイアログ表示を行う
//  
//  返り値   : PNLRetryConfirmOM関数からの戻り値
//
//  備考     : 
//
----------------------------------------------------------------------------*/
short FinsRetryConfirm( SHORT 	sStn,			/* 局番						*/
						BYTE	ucCmd1,			/* FINSｺﾏﾝﾄﾞ1				*/
						BYTE	ucCmd2,			/* FINSｺﾏﾝﾄﾞ1				*/
						SHORT	nErr1,			/* ﾒｲﾝﾚｽﾎﾟﾝｽ				*/
						SHORT	nErr2,			/* ｻﾌﾞﾚｽﾎﾟﾝｽ				*/
						PCHAR	pcAddr,			/* ｴﾗｰｱﾄﾞﾚｽ					*/
						SHORT	nMode)			/* ﾀﾞｲｱﾛｸﾞ表示ﾓｰﾄﾞ			*/
{
	int				nret=0;

	/* WINｸﾞﾛｰﾊﾞﾙ構造体領域に各ﾊﾟﾗﾒｰﾀをｾｯﾄする */
	wincmn->setnNowStn(sStn);
	wincmn->setnNowCmd1(ucCmd1);
	wincmn->setnNowCmd2(ucCmd2);
	wincmn->setnNowError1( (nErr1&0xF7F) );
	wincmn->setnNowError2( (nErr2&0xF3F) );

	/* 異常復帰関数を呼び出す(異常ﾀﾞｲｱﾛｸﾞ表示) */
	nret = PNLRetryConfirmOM(pcAddr,nMode) ;
	return( nret );
}

/*--------------------------------------------------------------------------
//
//  機能     : エラー表示処理
//  
//  機能説明 : 自動復帰ありなしにより、エラーダイアログ表示を行う
//  
//  返り値   : PNLRetryConfirmOM関数からの戻り値
//
//  備考     : 
//
----------------------------------------------------------------------------*/
short EipRetryConfirm( SHORT 	sStn,			/* 局番						*/
						BYTE*	pErr,			/* Response Top address		*/
						PCHAR	pcAddr,			/* ｴﾗｰｱﾄﾞﾚｽ					*/
						SHORT	nMode)			/* ﾀﾞｲｱﾛｸﾞ表示ﾓｰﾄﾞ			*/
{
	int				nret=0;

	/* WINｸﾞﾛｰﾊﾞﾙ構造体領域に各ﾊﾟﾗﾒｰﾀをｾｯﾄする */
	wincmn->setnNowStn( sStn );
	wincmn->setnNowCmd1( pErr[0] );
	wincmn->setnNowCmd2( pErr[1] );
	wincmn->setnNowError1( (pErr[2]&0xF7F) );	//Gen
	wincmn->setnNowError2( (pErr[3]&0xF3F) );	//Adition
	wincmn->setnNowResponseBufer( (void*)pErr );

	/* 異常復帰関数を呼び出す(異常ﾀﾞｲｱﾛｸﾞ表示) */
	nret = PNLRetryConfirmOM(pcAddr,nMode) ;
	return( nret );
}
