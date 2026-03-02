// @(h) DBlkAccess.cpp 

/*

//

//	Data block operation

//

//

*/



// 修正履歴

// 2004.07.21 T.Shimizu DblkRun.cppからDBlockAccess部分を分離



#include "runv3commoninclude.h"

#include <DBlock.h>

#include <DBlkRun.h>

#include "TagUtl.h"

#include "CFfuncs.h"

#include "os9_modes.h"
//=============================================================
// [NSV3 Porting] Check condition for CF and USB memory remain
//=============================================================
#ifdef _LINUX
#include "run_win.h"
#endif/*_LINUX*/


// 2006.03.14	[NSV660]マルチベンダ対応(Siemens)

#include "host.h"



#ifdef SH_4

#include "WinToOs9.h"

void IPSSChgEndianCap1( PANEL_CAPTION1 *Cap1 );

#endif /* SH_4 */

#ifdef	_LINUX

#define DllExport

#else /*_LINUX */

#define DllExport    __declspec( dllexport )

#endif /*_LINUX */



#include "TagUtl.h"



//Ver4 多言語対応 2002.12.23 >>

#ifdef	_LINUX

int		GetTypeFromHWInfo();

static int LoadDBlockFile(CHAR *sbuf,PPANEL_DBLOCK_FILE pFile,BYTE bCode);

int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );

int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );

#else /*_LINUX */

static int LoadDBlockFile(_TCHAR *sbuf,PPANEL_DBLOCK_FILE pFile,BYTE bCode);

#endif /*_LINUX */
//===============================================
// [NSV3 Porting] swap required for 'S'/'R'
//===============================================
#ifdef _LINUX
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/
#ifdef _LINUX						// NSV3 Porting: USB support
extern int IsUSBDestination(char* str);
#endif
//Ver4 多言語対応 2002.12.23 <<sw



///////////////////////////////////////////////////////////////////////////////

/*

	数値データを数値データの型に合わせて変換する
	nConv = 0: 10進数 -> BCD
			1: BCD -> 10進数
*/

int ConvNumFormat(short nConv,short nDataType,long *lData)

{

	int i;

	unsigned short n[8],nVal;

	long lVal;

	unsigned long ulVal;		/* 2002.01.28 T.Shimizu */



	switch(nDataType){

	case NUM_SEL_INT:			/* INT */

		/* APT20-107: -2が65534になってしまうので、型変換する */

		*lData = (long)((short)*lData);

		break;

	case NUM_SEL_UINT:			/* UINT */

		break;

	case NUM_SEL_DINT:			/* DINT */

		break;

	case NUM_SEL_UDINT:			/* UDINT */

		break;

	case NUM_SEL_REAL:			/* REAL */

		break;

	case NUM_SEL_BCD2:			/* BCD(16bit) */

		if(nConv == 0){			/* dec->bcd */

			if(*lData < 0) return -1;	/* error */

			nVal = (unsigned short)*lData;

			for(i=0;i<4;i++){

				n[i] = nVal % 10;

				nVal /= 10;

			}

			nVal = 0;

			for(i=0;i<4;i++){

				nVal <<= 4;

				nVal += n[3-i];

			}

			*lData = nVal;

		} else {				/* bcd->dec */

			if(*lData < 0) return -1;	/* error */

			nVal = (unsigned short)*lData;

			for(i=0;i<4;i++){

				n[i] = nVal % 16;

				if(n[i] >= 10) return -1;  /* error */

				nVal /= 16;

			}

			nVal = 0;

			for(i=0;i<4;i++){

				nVal *= 10;

				nVal += n[3-i];

			}

			*lData = nVal;

		}

		break;

	case NUM_SEL_BCD2L:			/* BCD(32bit) */

		if(nConv == 0){			/* dec->bcd */

			if(*lData < 0) return -1;	/* error */

			lVal = *lData;

			for(i=0;i<8;i++){

				n[i] = (unsigned short)(lVal % 10);

				lVal /= 10;

			}

			lVal = 0;

			for(i=0;i<8;i++){

				lVal <<= 4;

				lVal += n[7-i];

			}

			*lData = lVal;

		} else {				/* bcd->dec */

			/* 符号無しで処理する 2002.01.28 T.Shimizu */

			ulVal = (unsigned long)(*lData);

			if(ulVal > 0x99999999) return -1;	/* error */

			for(i=0;i<8;i++){

				n[i] = (unsigned short)(ulVal % 16);

				if(n[i] >= 10) return -1;  /* error */

				ulVal /= 16;

			}

			ulVal = 0;

			for(i=0;i<8;i++){

				ulVal *= 10;

				ulVal += n[7-i];

			}

			*lData = (long)ulVal;

		}

		break;

	case NUM_SEL_BCD1S:			/* BCD1(16bit) */

		if(nConv == 0){			/* dec->bcd */

			if(*lData < 0)

				lVal = -(*lData);

			else

				lVal = *lData;

			for(i=0;i<4;i++){

				n[i] = (unsigned short)(lVal % 10);

				lVal /= 10;

			}

			nVal = 0;

			for(i=0;i<4;i++){

				nVal <<= 4;

				nVal += n[3-i];

			}

			if(*lData < 0)

				*lData = (nVal & 0xfff) | 0xf000;

			else

				*lData = nVal;

		} else {				/* bcd->dec */

			if(((*lData) & 0xf000) == 0xf000){

				lVal = (*lData) & 0xfff;

			}else{

				lVal = (*lData);

			}

			for(i=0;i<4;i++){

				n[i] = (unsigned short)(lVal % 16);

				if(n[i] >= 10) return -1;  /* error */

				lVal /= 16;

			}

			nVal = 0;

			for(i=0;i<4;i++){

				nVal *= 10;

				nVal += n[3-i];

			}

			if(((*lData) & 0xf000) == 0xf000)

				*lData = -nVal;

			else

				*lData = nVal;

		}

		break;

	case NUM_SEL_BCD1SL:		/* BCD1(32bit) */

		if(nConv == 0){			/* dec->bcd */

			if(*lData < 0)

				lVal = -(*lData);

			else

				lVal = *lData;

			for(i=0;i<8;i++){

				n[i] = (unsigned short)(lVal % 10);

				lVal /= 10;

			}

			lVal = 0;

			for(i=0;i<8;i++){

				lVal <<= 4;

				lVal += n[7-i];

			}

			if(*lData < 0)

				*lData = (lVal & 0xfffffff) | 0xf0000000;

			else

				*lData = lVal;

		} else {				/* bcd->dec */

			/* 符号は後で追加するので符号無しで計算する 2002.01.28 T.Shimizu */

			if ( ((*lData) & 0xF0000000) == 0xF0000000 ){

				ulVal = (*lData) & 0x0fffffff;

			} else {

				ulVal = (unsigned long)(*lData);

			}

			for(i=0;i<8;i++){

				n[i] = (unsigned short)(ulVal % 16);

				if(n[i] >= 10) return -1;  /* error */

				ulVal /= 16;

			}

			ulVal = 0;

			for(i=0;i<8;i++){

				ulVal *= 10;

				ulVal += n[7-i];

			}

			if ( ((*lData) & 0xF0000000) == 0xF0000000 )

				*lData = -1 * ulVal;

			else

				*lData = ulVal;

		}

		break;

	case NUM_SEL_BCD2S:			/* BCD2(16bit) */

		if(nConv == 0){			/* dec->bcd */

			if(*lData < 0)

				lVal = -(*lData);

			else

				lVal = *lData;

			for(i=0;i<4;i++){

				n[i] = (unsigned short)(lVal % 10);

				lVal /= 10;

			}

			nVal = 0;

			for(i=0;i<4;i++){

				nVal <<= 4;

				nVal += n[3-i];

			}

			if(*lData < 0)

				*lData = (nVal & 0x7fff) | 0x8000;

			else

				*lData = nVal;

		} else {				/* bcd->dec */

			lVal = (*lData) & 0x7fff;

			for(i=0;i<4;i++){

				n[i] = (unsigned short)(lVal % 16);

				if(n[i] >= 10) return -1;  /* error */

				lVal /= 16;

			}

			nVal = 0;

			for(i=0;i<4;i++){

				nVal *= 10;

				nVal += n[3-i];

			}

			if((*lData) & 0x8000)

				*lData = -nVal;

			else

				*lData = nVal;

		}

		break;

	case NUM_SEL_BCD2SL:		/* BCD2(32bit) */

		if(nConv == 0){			/* dec->bcd */

			if(*lData < 0)

				lVal = -(*lData);

			else

				lVal = *lData;

			for(i=0;i<8;i++){

				n[i] = (unsigned short)(lVal % 10);

				lVal /= 10;

			}

			lVal = 0;

			for(i=0;i<8;i++){

				lVal <<= 4;

				lVal += n[7-i];

			}

			if(*lData < 0)

				*lData = (lVal & 0x7fffffff) | 0x80000000;

			else

				*lData = lVal;

		} else {				/* bcd->dec */

			lVal = (*lData) & 0x7fffffff;

			for(i=0;i<8;i++){

				n[i] = (unsigned short)(lVal % 16);

				if(n[i] >= 10) return -1;  /* error */

				lVal /= 16;

			}

			lVal = 0;

			for(i=0;i<8;i++){

				lVal *= 10;

				lVal += n[7-i];

			}

			if((*lData) & 0x80000000)

				*lData = -lVal;

			else

				*lData = lVal;

		}

		break;

	}

	return 0;

}



// T.Sota 2002/1/15 APT20-127 文字列が数値かチェックする >>

#define INT_COMPARE_CHAR	2

#define FLOAT_COMPARE_CHAR	5

/**

 * 文字列が数値であるかチェックします。 \n

 * @param int nType \n

 *      	I:数値のタイプ \n

 * @param WCHAR *pValue \n

 * 			I:チェックする文字列（ユニコード）

 *

 * @return BOOL TRUE:文字列が数値である　FALSE:文字列が数値でない \n

 *

 * @see LoadDBlockFile()

 *

 */

BOOL IsValue( int nType, WCHAR *pValue)

{

	int i,n;

	char ic[2]={'+','-'};

	char fc[5]={'+','-','.','e','E'};

	short nMinus=0;		/* 2002.02.12 */

	short nLen;			/* 2002.02.12 */



	//Ver4 多言語対応 2002.12.11 >>

	//マルチバイトでチェックを行うため、渡されたデータをユニコードからマルチバイトに変換する

	char *pszValue=NULL;

	WCHAR *pwBuf = pValue;;

	char cBuf[STRING_MAX_CHAR+1];

	memset(cBuf,0,sizeof(cBuf));

	WideCharToMultiByte(CP_ACP, 0, pwBuf, -1, cBuf, sizeof(cBuf), NULL, NULL);

	pszValue = cBuf;

	//Ver4 多言語対応 2002.12.11 <<



	for( n = 0; n < (int)strlen(pszValue); n++ ){

		if( !isdigit(pszValue[n]) ){ 

				for( i = 0; i < FLOAT_COMPARE_CHAR; i++ ){

					if( pszValue[n] == fc[i] ) break;

				}

				if( i == FLOAT_COMPARE_CHAR ) return FALSE;

		}

	}



	/* APT20-313 種別毎の範囲チェック追加 2002.02.12 T.Shimizu(S) */

	/* 負の値かチェック、先頭の数字位置確認 */

	nLen = strlen(pszValue);

	for( n = 0 ; n < nLen ; n++ ){

		if ( pszValue[n] == '-' ){

			nMinus = 1;

		}

		if ( isdigit(pszValue[n]) ){

			break;

		}

	}



	/* 実数以外で[.]がある場合NULLに変更する(切り捨て扱い) */

	for( i = 0 ; i < nLen ; i++ ){

		if ( nType != NUM_SEL_REAL ){

			if ( pszValue[i] == '.'	){

				pszValue[i] = 0x00;

				break;

			}

		}

	}



	/* 文字列で数値範囲をチェックする */

	switch( nType ){

	case NUM_SEL_INT:			/* INT */

		if ( strlen( &pszValue[n] ) > 5 ){

			return( FALSE );

		}

		if ( nMinus ){

			if ( (strlen( &pszValue[n] )==5) && (strcmp( &pszValue[n], "32768" )>0) ){

				return( FALSE );

			}

		} else {

			if ( (strlen( &pszValue[n] )==5) && (strcmp( &pszValue[n], "32767" )>0) ){

				return( FALSE );

			}

		}

		break;

	case NUM_SEL_UINT:			/* UINT */

		if ( nMinus || (strlen( &pszValue[n] )>5) ){

			return( FALSE );

		}

		if ( (strlen( &pszValue[n] )==5) && (strcmp( &pszValue[n], "65535" )>0) ){

			return( FALSE );

		}

		break;

	case NUM_SEL_DINT:			/* DINT */

		if ( strlen( &pszValue[n] ) > 10 ){

			return( FALSE );

		}

		if ( nMinus ){

			if ( (strlen( &pszValue[n] )==10) && (strcmp( &pszValue[n], "2147483648" )>0) ){

				return( FALSE );

			}

		} else {

			if ( (strlen( &pszValue[n] )==10) && (strcmp( &pszValue[n], "2147483647" )>0) ){

				return( FALSE );

			}

		}

		break;

	case NUM_SEL_UDINT:			/* UDINT */

		if ( nMinus || (strlen( &pszValue[n] )>10) ){

			return( FALSE );

		}

		if ( (strlen( &pszValue[n] )==10) && (strcmp( &pszValue[n], "4294967295" )>0) ){

			return( FALSE );

		}

		break;

	case NUM_SEL_REAL:			/* REAL */

		break;

	case NUM_SEL_BCD2:			/* BCD(16bit) */

		if ( nMinus || (strlen( &pszValue[n] )>4) ){

			return( FALSE );

		}

		break;

	case NUM_SEL_BCD2L:			/* BCD(32bit) */

		if ( nMinus || (strlen( &pszValue[n] )>8) ){

			return( FALSE );

		}

		break;

	case NUM_SEL_BCD1S:			/* BCD1(16bit) */

		if ( nMinus ){

			if ( strlen( &pszValue[n] ) > 3 ){

				return( FALSE );

			}

		} else {

			if ( strlen( &pszValue[n] ) > 4 ){

				return( FALSE );

			}

		}

		break;

	case NUM_SEL_BCD1SL:		/* BCD1(32bit) */

		if ( nMinus ){

			if ( strlen( &pszValue[n] ) > 7 ){

				return( FALSE );

			}

		} else {

			if ( strlen( &pszValue[n] ) > 8 ){

				return( FALSE );

			}

		}

		break;

	case NUM_SEL_BCD2S:			/* BCD2(16bit) */

		if ( strlen( &pszValue[n] ) > 4 ){

			return( FALSE );

		}

		if ( (strlen( &pszValue[n] )==4) && (strcmp( &pszValue[n], "7999" )>0) ){

			return( FALSE );

		}

		break;

	case NUM_SEL_BCD2SL:		/* BCD2(32bit) */

		if ( strlen( &pszValue[n] ) > 8 ){

			return( FALSE );

		}

		if ( (strlen( &pszValue[n] )==8) && (strcmp( &pszValue[n], "79999999" )>0) ){

			return( FALSE );

		}

		break;

	default:

		break;

	}

	/* APT20-313 種別毎の範囲チェック追加 2002.02.12 T.Shimizu(E) */



	return TRUE;

}

// T.Sota 2002/1/15 APT20-127 文字列が数値かチェックする <<



///////////////////////////////////////////////////////////////////////////////

/**

 * CSVファイルを読み出してDblock用temporary bufferを作成する \n

 * @param _TCHAR *sbuf \n

 *      	I:データブロックファイル名\n

 * @param PPANEL_DBLOCK_FILE pFile \n

 * 			I:各グループのデータ \n

 * @param BYTE bCode \n

 *			I:文字コード \n

 *

 * @return int 0：正常完了 -1：異常完了 \n

 *              

 * @see DBlockAccess() \n

 *		DBlockInit() \n

 * @note	NSV62:先頭行に「#comment」があれば読み飛ばしを行う

*/

#ifdef _LINUX

static int LoadDBlockFile(CHAR *sbuf,PPANEL_DBLOCK_FILE pFile,BYTE bCode)

#else /* _LINUX */

static int LoadDBlockFile(_TCHAR *sbuf,PPANEL_DBLOCK_FILE pFile)

#endif /* _LINUX */

{

	FILE *sfp;



	ASSERT(pFile != NULL);



	PPANEL_DBLOCK_SET pField = pFile->pField;

	int i,j,lCnt,nRet;

	long lHead;

	char cBuf[32*1024],*p,*pBuf;

	WCHAR wBuf[32*1024];				// 2003.10.08 市場不具合対応:NEW_LQ_windingﾌﾟﾛｼﾞｪｸﾄ画面で正常にCSVから展開できない不具合対応

	//========================================================================================
	//  [NSV3 Porting] : Correct max values
	//========================================================================================
#ifdef _LINUX                  // NSV3 Porting: for displaying correct max values
	long int lData;
	long lDataLen,lRecordLen,lOff;
#else
	long lData,lDataLen,lRecordLen,lOff;
#endif

	unsigned long ulData;

	double dData;

	//Ver4 多言語対応 2002.12.11 >>

	char  cBuffer[STRING_MAX_CHAR*2+1];

	WCHAR wBuffer[STRING_MAX_CHAR+1];

    int nResult=0;

	WCHAR wWord[STRING_MAX_CHAR+1],wData;

#ifdef CPU_BIGEND

	int nChgCnt = 0;

#endif /*CPU_BIGEND*/

	//Ver4 多言語対応 2002.12.11 <<



	TRACE1(("CSV : pFile=%p\n", pFile));

	if(pFile->lRecordMax <= 0) return -1;		/* no record size */

	if(pFile->pRecordBuf == NULL){

		lRecordLen = (DBLOCK_MAX_LABEL_LEN+1)*sizeof(WCHAR);

		TRACE1(("CSV : nFieldSize=%d\n", pFile->item.nFieldSize));

		for(i=0;i<pFile->item.nFieldSize;i++){

			switch(pFile->pField[i].nFieldType){

			case DBLOCK_FIELD_NUM:

				if(pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL){	/* 実数 */

					lDataLen = sizeof(dData);

				} else {

					lDataLen = sizeof(lData);

				}

				break;

			case DBLOCK_FIELD_STR:

				/* buffer はunicode size分を確保 */

				lDataLen = (pFile->pField[i].dataField.pStr->wLen+1)*sizeof(WCHAR);

				break;

			case DBLOCK_FIELDONOFF:

				lDataLen = sizeof(char);

				break;

			}

			pFile->pRun[i].lOffset = lRecordLen;

			lRecordLen += lDataLen;

		}

		TRACE1(("CSV : nField Inf Len=%d, Max=%d\n",

				lRecordLen, pFile->lRecordMax));

		pFile->pRecordBuf = malloc(lRecordLen * pFile->lRecordMax);

		if(pFile->pRecordBuf == NULL){

			return -1;

		}

		pFile->lRecordLen = lRecordLen;

	}

	pFile->lRecordCnt = 0;

	memset(pFile->pRecordBuf,0,pFile->lRecordLen * pFile->lRecordMax);

#ifdef _LINUX

	TRACE1(("CSV : access=%s\n", sbuf));

	if (access(sbuf, 00) != 0){

		return -1;

	}



// CFアクセス関数変更対応 2002.04.03 T.Shimizu */

	if ( (strncmp( "/at0", sbuf, 4 )) == 0 ){

		//Ver4 多言語対応 2002.12.11 >>

		if(bCode){

			sfp = CF_open(sbuf, "rb");

		}else{

			sfp = CF_open(sbuf, "r");

		}

		//Ver4 多言語対応 2002.12.11 <<

	} else {

		//Ver4 多言語対応 2002.12.11 >>

		if(bCode){

			sfp = fopen(sbuf, "rb");

		} else {

			sfp = fopen(sbuf, "r");

		}

		//Ver4 多言語対応 2002.12.11 <<

	}



	if (sfp == NULL) 

		return -1;

#elif defined(_WIN32_WCE)

	if (waccess(sbuf, 00) != 0) 

		return -1;

	sfp = wfopen(sbuf, _T("r"));

	if (sfp == NULL) return -1;

#else

	if (_taccess(sbuf, 00) != 0)

		return -1;

	//Ver4 多言語対応 2002.12.11 >>

	//sfp = _tfopen(sbuf, _T("r"));

	if(bCode){	//ユニコード

		sfp = _tfopen(sbuf, _T("rb"));

	}

	else{		//マルチバイト

		sfp = _tfopen(sbuf, _T("rt"));

	}

	//Ver4 多言語対応 2002.12.11 <<

	if (sfp == NULL) 

		return -1;

#endif /* _LINUX */



	//Ver4 多言語対応 2002.12.20 >>

	//設定された文字コードとファイルの文字コードが一致するかチェック

	WORD wHeader = 0;

	BOOL bIdentical = FALSE;



	if(fread(&wHeader,sizeof(WORD),1,sfp) != 1){

		if(ferror(sfp) !=0 ){

			goto ErrorExit;

		}

		if(!bCode){

			bIdentical = TRUE;

		}

	}



	if(!bIdentical){

#ifdef CPU_BIGEND

		IPSSChgEndian16((short*)&wHeader);

#endif /*CPU_BIGEND*/

		if((bCode && (wHeader == 0xfeff)) || (!bCode && (wHeader != 0xfeff))){

			bIdentical = TRUE;

		}

	}



	//設定された文字コードとファイルの文字コードが一致しない

	if(!bIdentical){

		goto ErrorExit;

	}

	//Ver4 多言語対応 2002.12.20 <<



	lCnt = 0;

	nRet = 0;

	lOff = 0;

	pBuf = (char *)pFile->pRecordBuf;

	//Ver4 多言語対応 2002.12.11 >>

	if(bCode){

		//fgetws()で使用するバッファを初期化する

		fgetws_init();

	}else{

		fseek(sfp,0,SEEK_SET);

	}



	/* NSV62:コメント行は読み飛ばす */

	DblkSkipOtherRec( sfp, 0, bCode );

	while(1){

		if(bCode){	//ユニコード
			if(fgetws(wBuf,sizeof(wBuf),sfp) == NULL){

				nResult = -1;

			}

	    }

		else{

			if(fgets(cBuf,sizeof(cBuf),sfp) == NULL){

				nResult = -1;

			}

		}



		if(nResult == -1){

			if(ferror(sfp) != 0){	//エラー有り

				nRet = -1;

				goto ErrorExit;

			}

			break;	//ファイルの終端

		}

	

		//マルチバイトのファイルは読み込み直後に、ユニコードに変換する。

		if(!bCode){

			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(WCHAR));

		}



		lHead = 0;

#ifdef _LINUX

		/* V40DB_3325 ﾌｧｲﾙの終端をチェックする 2003.03.25 */

		if(!bCode){	//マルチバイトコード (ユニコードはfgetwsでNULLを返す)

			if( (feof(sfp)!=0) &&

				((wBuf[0]=='\0') ||

				 (wBuf[1]=='\0') && (wBuf[0]==0x000A)) ){

				break;

			}

		}

		//Ver4 多言語対応 2002.12.11 >>

		/* APT17-004 >> 改行コードの場合はデータを飛ばすためのフラグを立てる。 */

		if(bCode){

			if ( wBuf[0] == 0x000D ){

				lHead = 1;

			}

		}else{

			if ( wBuf[0] == 0x000A ){

				lHead = 1;

			}

		}

		/* APT17-004 << */

		//Ver4 多言語対応 2002.12.11 <<

#endif /*LINUX*/

		//ユニコードの処理に統一

		if(!GetOneWordW(wBuf,&lHead,wWord)){

#ifdef _LINUX

			/* APT17-004 >> */

			if(bCode){

				if ( wBuf[0]==0x000D && wBuf[1] == 0x0000 ) break;

			}else{

				if ( wBuf[0]==0x000A && wBuf[1] == 0x0000 ) break;

			}

			/* APT17-004 << */

#endif /*LINUX*/

			nRet = -1;

			goto ErrorExit;

		}

		wWord[pFile->nRecordCommentNum] = 0x0000;	/* NSV62:指定文字数以降カット */

		//Ver4 多言語対応 2002.12.11 >>

		memcpy(&pBuf[lOff],wWord,(DBLOCK_MAX_LABEL_LEN+1)*sizeof(WCHAR));

		//Ver4 多言語対応 2002.12.11 <<



		lOff += (DBLOCK_MAX_LABEL_LEN+1)*sizeof(WCHAR);

		for(i=0;i<pFile->item.nFieldSize;i++){

			if(!GetOneWordW(wBuf,&lHead,wWord)){

#ifdef _LINUX

				/* APT20-248 改行コードのみの条件チェックで0x0Aの次の 　*/

				/* NULLチェックがなかったので追加　2002.01.31 T.Shimizu */

				if ( i==0 && wBuf[0]==0x000A && wBuf[1]==0x0000 ){

					break;

				}

#endif /*LINUX*/

				nRet = -1;

				goto ErrorExit;

			}

			switch(pFile->pField[i].nFieldType){

				case DBLOCK_FIELD_NUM:

					//Ver4 多言語対応 2002.12.11 >>

					for(j=0;j<(int)wcslen(wWord);j++){

						if(wWord[j] != ' ') break;

					}

					//Ver4 多言語対応 2002.12.11 <<

					if(pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL){

// T.Sota 2002/1/15 APT20-127 文字列が数値かチェックする >>

						//Ver4 多言語対応 2002.12.11 >>

						if(IsValue( pFile->pField[i].dataField.pNum->nDataType,(WCHAR*)&wWord[j]) == TRUE){

						//Ver4 多言語対応 2002.12.11 <<

// 2002-03-08	Start	H.Ishii

// APT20-436対応

							void *pVal;

							float fData;

							DWORD dwData;

							//Ver4 多言語対応 2002.12.11 >>

							WideCharToMultiByte(CP_ACP, 0, (WCHAR*)&wWord[j], -1, cBuffer, sizeof(cBuffer), NULL, NULL);

							dData = atof(cBuffer);

							//Ver4 多言語対応 2002.12.11 <<
							fData = (float)dData;		// floatにキャスト
							pVal = (void*)&fData;		// floatを32bitデータに変換
							dwData = (DWORD)pVal;		// 32bitデータを取得
							pVal = (void*)dwData;		// 32bitデータをfloatに戻す
							dData = fData;

// 2002-03-08	End



						}else{

							dData = 0.0;

						}

// T.Sota 2002/1/15 APT20-127 文字列が数値かチェックする <<

						p = (char*)&dData;

						lDataLen = sizeof(dData);

					} else {

// T.Sota 2002/1/15 APT20-127 文字列が数値かチェックする >>

						/* APT20-100(APT20-296): unsignedはunsignedとして読み込む */

						if( IsValue( pFile->pField[i].dataField.pNum->nDataType,(WCHAR*)&wWord[j]) == TRUE ){

							switch( pFile->pField[i].dataField.pNum->nDataType ){

							case NUM_SEL_UINT:

							case NUM_SEL_UDINT:
//========================================================================================
//  [NSV3 Porting] :correct max values
//========================================================================================

#ifndef _LINUX
						   		WideCharToMultiByte(CP_ACP, 0, (WCHAR*)&wWord[j], -1, cBuffer, sizeof(cBuffer), NULL, NULL);  
								lData = _atou(cBuffer);
#else
								// NSV3 Porting: for displaying correct max values
								lData = _wtoll((WCHAR*)&wWord[j]);		//[NSV3 Porting]: replacement for _atou()
#endif
								break;

							default:

								lData = _wtoi(&wWord[j]);

								break;

							}

						}else{

							lData = 0;

						}

// T.Sota 2002/1/15 APT20-127 文字列が数値かチェックする <<

						ConvNumFormat(0,pFile->pField[i].dataField.pNum->nDataType,&lData);

						p = (char*)&lData;

						lDataLen = sizeof(lData);

					}

					break;

				case DBLOCK_FIELD_STR:

					//Ver4 多言語対応 2002.12.11 >>

					//変数名変更

					memset(wBuffer,0,sizeof(wBuffer));

					//Ver4 多言語対応 2002.12.11 <<

// 2001-10-11	Start	H.Ishii

// V200-98対応

					//Ver4 多言語対応 2002.12.11 >>

					memcpy(wBuffer,wWord,pFile->pField[i].dataField.pStr->wLen*sizeof(WCHAR));

					//Ver4 多言語対応 2002.12.11 <<

// 2001-10-11	End

					//Ver4 多言語対応 2002.12.11 >>

					//変数名変更

					p = (char*)wBuffer;

					//Ver4 多言語対応 2002.12.11 <<



					lDataLen = (pFile->pField[i].dataField.pStr->wLen+1)*sizeof(WCHAR);

					break;

				case DBLOCK_FIELDONOFF:

					//Ver4 多言語対応 2002.12.11 >>

					for(j=0;j<(int)wcslen(wWord);j++){

						if(wWord[j] != ' ') break;

					}

					wData = (wWord[j] == '1')? 1:0;

					p = (char*)&wData;

					lDataLen = sizeof(wData);

					break;

					//Ver4 多言語対応 2002.12.11 <<

			}

			memcpy(&pBuf[lOff],p,lDataLen);

			lOff += lDataLen;

		}

		lCnt++;

		if(lCnt >= pFile->lRecordMax) break;	/* record size over */

	}

	pFile->lRecordCnt = lCnt;

	pFile->nChanged = 1;

ErrorExit:



// CFアクセス関数変更対応 2002.04.03 T.Shimizu */

	if ( (strncmp( "/at0", sbuf, 4 )) == 0 ){

		//Ver4 多言語対応 2002.12.11 >>

 		if(bCode){

			CF_close(sfp, sbuf, "rb");

		}else{

			CF_close(sfp, sbuf, "r");

		}

		//Ver4 多言語対応 2002.12.11 <<

	} else {

		fclose(sfp);

	}



	if(nRet){

// T.Sota 2002/1/15 APT20-018 読み出しに失敗した場合はメモリ開放せずに0クリアする >>

		if(pFile->pRecordBuf){

			memset(pFile->pRecordBuf,0,pFile->lRecordLen * pFile->lRecordMax);

		}

// T.Sota 2002/1/15 APT20-018 読み出しに失敗した場合はメモリ開放せずに0クリアする <<

	}

	return nRet;

}

#ifdef _LINUX

/**

 * データブロックＣＳＶファイル保存時にテンポラリファイルを \n

 * オリジナルファイルにコピーしテンポラリファイルを削除する \n

 * @param char *pTmp \n

 *      	I:コピー元のテンポラリファイルパス \n

 * @param char *pOrg \n

 * 			I:コピー先のオリジナルファイルパス \n

 *

 * @return short \n

 *			0 : 成功 \n

 *		   !0 : 失敗 \n

 *              

 * @see　SaveDBlockFile() \n

 *

 */

int DblkTmpToOrg(

	char *pTmp,				// テンポラリファイルパス
	char *pOrg )			// オリジナルファイルパス
{

	FILE	*fpt;			// テンポラリファイルポインタ
	FILE	*fpo;			// オリジナルファイルポインタ
	short	nPT;			// PT種別     ( 7:NS7, 10:NS10, 12:NS12 )
	short	nDrive;			// 保存先種別 ( 0:CF, 1:FROM )
	int		nret;			// 戻り値用
	//Ver4 多言語対応 >>
	//char	cBuf[32768];	// コピー用バッファ
	BYTE	bBuf[32768];	// コピー用バッファ
	int		nCount;			// 書き込むバイト数
	//Ver4 多言語対応 <<
	short	nAT0;			// 保存先ドライブ (/at0か？)


	ASSERT(pOrg != NULL);

	ASSERT(pTmp != NULL);



	/* PT機種を取得する */

	nPT = GetTypeFromHWInfo();	



	/* FROM or CF の判断をする */

	if ( nPT == 7 ){							/* NS7はCFのみ */

		nDrive = 0;

	} else {

		//if ( (pOrg[1]=='a') && (pOrg[2]=='t') ){	/* [/at]ならCF */

		if ( (strstr( pOrg, "/at0")) != NULL ) {	/* [/at]ならCF */

			nDrive = 0;

		} else {

			nDrive = 1;

		}

	}



	/* ===== FROMの場合はrenameを実施する ===== */

	if ( nDrive ){

		nret = unlink( pOrg );

		nret = rename( pTmp, pOrg );

		return( nret );

	}



	/* ===== CFの場合はコピーを行う =========== */

	//if ( (strncmp("/at0",pOrg,4)) == 0 ){

	if ( (strstr( pOrg, "/at0")) != NULL ) {

		nAT0 = 1;

	} else {

		nAT0 = 0;

	}

	/* テンポラリとオリジナルが同じ場合はそのまま終了 */

	if ( strcmp( pTmp, pOrg ) == 0 ){

		return( 0 );

	} else {

		if(nAT0){

//========================================================================================
//  [NSV3 Porting] : Path correction
//========================================================================================
			//CF_delete( pOrg, S_IWRITE );

			remove(pOrg);				//[NSV3 Porting]: code to remove "/at0/dblk/rect.csv"


		} else {

			unlink( pOrg );

		}

	}



	/* テンポラリとオリジナルのファイルを開く */

	if(nAT0){

		//Ver4 多言語対応 2002.12.11 >>

		//ユニコードのファイルもコピーできるようにバイナリーモードで開く

		//fpt = CF_open( pTmp, "r" );

		fpt = CF_open( pTmp, "rb" );

		//Ver4 多言語対応 2002.12.11 <<

	} else {

		//Ver4 多言語対応 2002.12.11 >>

		//ユニコードのファイルもコピーできるようにバイナリーモードで開く

		//fpt = fopen( pTmp, "r" );

		fpt = fopen( pTmp, "rb" );

		//Ver4 多言語対応 2002.12.11 <<

	}

	if ( fpt == NULL ){

		return( 1 );

	}

	if(nAT0){

		//Ver4 多言語対応 2002.12.11 >>

		//ユニコードのファイルもコピーできるようにバイナリーモードで開く

		//fpo = CF_open( pOrg, "w" );

		fpo = CF_open( pOrg, "wb" );

		//Ver4 多言語対応 2002.12.11 <<

	} else {

		//Ver4 多言語対応 2002.12.11 >>

		//ユニコードのファイルもコピーできるようにバイナリーモードで開く

		//fpo = fopen( pOrg, "w" );

		fpo = fopen( pOrg, "wb" );

		//Ver4 多言語対応 2002.12.11 <<

	}

	if ( fpo == NULL ){

		if(nAT0){

			//Ver4 多言語対応 2002.12.11 >>

			//ユニコードのファイルもコピーできるようにバイナリーモードで開く

			//CF_close( fpt, pTmp, "r" );

			CF_close( fpt, pTmp, "rb" );

			//Ver4 多言語対応　2002.12.11 <<

		} else {

			fclose( fpt );

		}

		return( 1 );

	}



	/* コピーを実施する */

	//Ver4 多言語対応 >>

	//while( fgets(cBuf,sizeof(cBuf),fpt) ){

	//	nret = fputs( cBuf, fpo );

	//	if ( nret < 0 ){	/* 書き出しに失敗したらエラー */

	while( ( nCount = fread(bBuf,sizeof(BYTE),sizeof(bBuf),fpt) ) > 0 ){

		if( fwrite(bBuf,sizeof(BYTE),nCount,fpo) != nCount ){

	//Ver4 多言語対応 <<

			if(nAT0){

				//Ver4 多言語対応 2002.12.11 >>

				//ユニコードのファイルもコピーできるようにバイナリーモードで開く

				//CF_close( fpt, pTmp, "r" );

				//CF_close( fpo, pOrg, "w" );

				CF_close( fpt, pTmp, "rb" );

				CF_close( fpo, pOrg, "wb" );

				//Ver4 多言語対応 2002.12.11 <<

				CF_delete( pOrg, S_IWRITE );

			} else {

				fclose( fpt );

				fclose( fpo );

				unlink( pOrg );

			}

			return( 1 );

		}

	}



	/* ファイルクローズ */

	if(nAT0){

		//Ver4 多言語対応 2002.12.11 >>

		//ユニコードのファイルもコピーできるようにバイナリーモードで開く

		//CF_close( fpt, pTmp, "r" );

		//nret = CF_close( fpo, pOrg, "w" );

		CF_close( fpt, pTmp, "rb" );

		nret = CF_close( fpo, pOrg, "wb" );

	} else {

		fclose( fpt );

		nret = fclose( fpo );

	}



	/* オリジナルのクローズが失敗したらエラー・・・容量不足 */

	if ( nret != 0 ){

		if(nAT0){

			CF_delete( pOrg, S_IWRITE );

		} else {

			unlink( pOrg );

		}

		return( 1 );

	}



	/* コピーが成功したらテンポラリを削除して完了 */

	if(nAT0){

		//CF_delete( pTmp, S_IWRITE );

		remove(pTmp);				//[NSV3 Porting]: code to remove "/at0/dblk/rect.csvT"


	} else {

		unlink( pTmp );

	}

	return( 0 );

}

#endif /* LINUX */



///////////////////////////////////////////////////////////////////////////////

/**

 * Dblock用temporary bufferをCSVファイルにセーブする

 * @param _TCHAR *sbuf \n

 *      	I:データブロックファイル名 \n

 * @param PPANEL_DBLOCK_FILE pFile \n

 * 			I:各グループのデータ \n

 * @param void *pHandle	\n

 *			I:ハンドル \n

 *

 * @return int 0：正常完了 -1：異常完了 \n

 *              

 * @note	NSV62:元ファイルの先頭行に「#comment」があればコピーを行う

 * @see DBlockAccess() \n

 *

*/

#ifdef _LINUX

static int SaveDBlockFile(CHAR *sbuf,PPANEL_DBLOCK_FILE pFile,void* pHandle)

#else /* _LINUX */

static int SaveDBlockFile(_TCHAR *sbuf,PPANEL_DBLOCK_FILE pFile)

#endif /* _LINUX */

{

	FILE *sfp;



	ASSERT(pFile != NULL);



	PPANEL_DBLOCK_SET pField = pFile->pField;

	int m,i,lCnt,nRet;

	char cWord[STRING_MAX_CHAR*2+1],cData,*pBuf;

	//Ver4 多言語対応 2002.12.11 >>

	WCHAR wWord[STRING_MAX_CHAR+1];

	PPANEL_DBLOCK_RUN pData = (PPANEL_DBLOCK_RUN)IPSSGetDBlockData(pHandle);

	BYTE bCode = pData->head.bCCode;	//0:マルチバイト 1:ユニコード

	int nResult=0;

	//Ver4 多言語対応 2002.12.11 <<

	WCHAR wBuf[STRING_MAX_CHAR+1];

	long lData,lDataLen,lOff;

	double dData;

	short nDrvNo=0;		/* 内部CF */

	char cFileSrc[MAX_PATH];

	char cTemp[MAX_PATH];



#ifdef _LINUX

	char	cRetCode[3] = { 0x0D, 0x0A, 0x00 };

	WCHAR	wRetCode[3] = { 0x000D, 0x000A, 0x0000 };

	int		fret;

	short	nFR1=0;			/* /fr2失敗で/fr1に保存する時にON */

	short	nFR2=0;			/* /fr1失敗で/fr2に保存する時にON */

	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;	/* 部品情報ポインタ		*/

	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/

#endif



	// 2000.2.7 Bugfix

	if(pFile->item.nInterLock && pFile->numrInterLock.data.wData != 0) return 1;	/* interlocked */

	if(pFile->lRecordMax <= 0) return -1;		/* no record size */

	if(pFile->pRecordBuf == NULL) return -1;	/* no buffer */

#ifdef _LINUX /* まずテンポラリファイルに保存し、成功したらrenameする */



	ASSERT(sbuf != NULL);

	strcpy( cTemp, sbuf );

	/* CFの時はファイル有無を確認して無ければテンポラリ不要 */

	//if ( (sbuf[1]=='a') && (sbuf[2]=='t') ){

	if ( (strstr( sbuf, "/at0")) != NULL ){ // [NSV3 Porting]:

		if (access(sbuf, 00) == 0) {

			strcat( cTemp, "T" );

		}

	
	}else {

		strcat( cTemp, "T" );

	}



// CFアクセス関数変更対応 2002.04.03 T.Shimizu */

	//if ( (strncmp( "/at0", sbuf, 4 )) == 0 ){


if ( (strstr( sbuf, "/at0")) != NULL ){

//====================================================
// [NSV3 Porting] Check condition for CF memory remain: remove if not reqd
//====================================================
#ifndef _LINUX
		long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
		int		nPC = 0;
		PNLCheckCFRemain( pprgGlobal );
		WORD CF_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
		if(CF_Full_flag==1)
			return 2;
#endif/* _LINUX */
	
			if(bCode){

			sfp = CF_open(cTemp, "wb");

		}else{

			sfp = CF_open(cTemp, "w");
		
		}

		nDrvNo = 1;		/* 外付CF */

	}
//====================================================
// [NSV3 Porting] Check condition for USB memory remain: remove if not reqd
//====================================================
#ifndef _LINUX
	 else if((strstr( sbuf, "/uat0")) != NULL){
		long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
		int		nPC = 0;
		PNLCheckUSBRemain( pprgGlobal );
		WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
		if(USB_Full_flag==1)
			return 2;

		if(bCode){

			sfp = fopen(cTemp, "wb");

		} else {

			sfp = fopen(cTemp, "w");

		}

	}
#endif/*_LINUX*/
else {

		if(bCode){

			sfp = fopen(cTemp, "wb");

		} else {

			sfp = fopen(cTemp, "w");

		}

	}



	/* APT20-298 /fr1でオープンに失敗したら/fr2でトライする 2002.02.07 T.Shimizu */

	if (sfp == NULL){

		if ( strncmp( sbuf, "/fr1", 4 ) == 0 ){

			sbuf[3] = '2';

			if(bCode){

				sfp = fopen(sbuf, "wb");

			}else{

			sfp = fopen(sbuf, "w");

			}

			nFR2 = 1;

		} else if ( strncmp( sbuf, "/fr2", 4 ) == 0 ){

			sbuf[3] = '1';

			if(bCode){

				sfp = fopen(sbuf, "wb");

			}else{

			sfp = fopen(sbuf, "w");

			}

			nFR1 = 1;

		}

		if (sfp == NULL){

			return -2;

		}

	}



WriteStart:

#elif defined(_WIN32_WCE_)

	sfp = wfopen(sbuf, _T("w"));

	if (sfp == NULL) return -1;

#else

	if(bCode){	//ユニコード

		sfp = fopen(cTemp, "wb");

	}else{		//マルチバイト

		sfp = fopen(cTemp, "wt");

	}

	if (sfp == NULL){ 

		return -1;

	}

#endif /* _LINUX */



/* =============== ここからファイル書き込み処理 =============== */

	//ユニコードヘッダ書き込み

	if(bCode){	//ユニコード

		WORD wHeader = 0xfeff;

#ifdef CPU_BIGEND

		IPSSChgEndian16((short*)&wHeader);

#endif /*CPU_BIGEND*/

		if(fwrite(&wHeader,sizeof(WORD),1,sfp) !=1){

			nRet = -1;

			goto ErrorExit;

		}

	}



	/* NSV62:コメントコピー処理 */

	if( strcmp( cTemp, sbuf ) != 0 ){

		FILE *fpSrc;

		fpSrc = DblkCsvOpen( pHandle, pFile->item.szFname, nDrvNo, bCode, cFileSrc );

		if( fpSrc ){

			CsvCopyRec( fpSrc, sfp, 0, bCode, NULL );

#ifdef _LINUX

			if( nDrvNo == 0 ){

				fclose( fpSrc );

			}else{

				if(bCode){	//ユニコード

					CF_close(fpSrc, cFileSrc, "rb");

				}else{		//マルチバイト

					CF_close(fpSrc, cFileSrc, "r");

				}

			}

#else

			fclose( fpSrc );

#endif

		}

	}



	lCnt = 0;

	nRet = 0;

	pBuf = (char *)pFile->pRecordBuf;

	for(m=0;m<pFile->lRecordCnt;m++,pBuf += pFile->lRecordLen){

		lOff = 0;

		memcpy(wBuf,&pBuf[lOff],(DBLOCK_MAX_LABEL_LEN)*sizeof(WCHAR));

		wBuf[DBLOCK_MAX_LABEL_LEN]=0;



		if(bCode){	//ユニコード

			ConvCSVW(wBuf,wWord);

			if(fputws(wWord,sfp) < 0){

				nRet = -1;

				goto ErrorExit;

			}

			MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , (LPSTR)(","), -1, wWord, sizeof(wWord)/sizeof(WCHAR) +1 ); // Linuc Porting: To resolve assertion

			if(fputws(wWord,sfp) < 0){

				nRet = -1;

				goto ErrorExit;

			}

		}else{		//マルチバイト

			ConvCSV(wBuf,cWord);

			if(fputs(cWord,sfp) < 0){

				nRet = -1;

				goto ErrorExit;

			}

			if(fputs(",",sfp) < 0){

				nRet = -1;

				goto ErrorExit;

			}

		}

		

		lOff += (DBLOCK_MAX_LABEL_LEN+1)*sizeof(WCHAR);

		for(i=0;i<pFile->item.nFieldSize;i++){

			memset(wWord,0,sizeof(wWord));

			switch(pFile->pField[i].nFieldType){

				case DBLOCK_FIELD_NUM:

					if(pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL){

						memcpy(&dData,&pBuf[lOff],sizeof(double));

						if(bCode){	//ユニコード

							swprintf(wWord,(LPCSTR)("%g"),dData);

						}else{

						sprintf(cWord,"%g",dData);

						}

						lDataLen = sizeof(double);

					} else {

						memcpy(&lData,&pBuf[lOff],sizeof(long));

						if(ConvNumFormat(1,pFile->pField[i].dataField.pNum->nDataType,&lData) < 0){

							if(bCode){

								MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , (LPSTR)("\"\""), -1, wWord, sizeof(wWord)/sizeof(WCHAR) );	/* BCD error */

							}else{

							strcpy(cWord,"\"\"");		/* BCD error */

							}

						} else {

							/* UDINTの時はunsignedで処理する 2002.01.28 T.Shimizu */

							if(bCode){	//ユニコード

								if( pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_UDINT ){

									swprintf(wWord,(LPCSTR)("%lu"),(unsigned long)lData);

								} else {

									swprintf(wWord,(LPCSTR)("%d"),lData);

								}

							}else{		//マルチバイト

							if( pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_UDINT ){

								sprintf(cWord,"%lu",(unsigned long)lData);

							} else {

									sprintf(cWord,"%d",lData);

								}

							}

						}

						lDataLen = sizeof(long);

					}

					break;

				case DBLOCK_FIELD_STR:

					memcpy(wBuf,&pBuf[lOff],(pFile->pField[i].dataField.pStr->wLen+1)*sizeof(WCHAR));

					if(bCode){

						ConvCSVW(wBuf,wWord);

					}else{

					ConvCSV(wBuf,cWord);

					}

					lDataLen = (pFile->pField[i].dataField.pStr->wLen+1)*sizeof(WCHAR);

					break;

				case DBLOCK_FIELDONOFF:

					memcpy(&cData,&pBuf[lOff],sizeof(char));

					if(bCode){

				 		MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , (cData)? (LPSTR)("1"):(LPSTR)("0"), -1, wWord, sizeof(wWord)/sizeof(WCHAR) );

				   }else{

					strcpy(cWord,(cData)? "1":"0");

					}

					lDataLen = sizeof(char);

					break;

			}

			if(bCode){

				if(fputws(wWord,sfp) < 0){

					nRet = -1;

					goto ErrorExit;

				}

				if(i<pFile->item.nFieldSize-1){

					MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , (LPSTR)(","), -1, wWord, sizeof(wWord)/sizeof(WCHAR) + 1); // [NSV3 Porting]: To avoid assertion

					if(fputws(wWord,sfp) < 0){

						nRet = -1;

						goto ErrorExit;

					}

				}

			}else{

			if(fputs(cWord,sfp) < 0){

				nRet = -1;

				goto ErrorExit;

			}

			if(i<pFile->item.nFieldSize-1){

				if(fputs(",",sfp) < 0){

					nRet = -1;

					goto ErrorExit;

				}

			}

			}

			lOff += lDataLen;

		}



#ifdef _LINUX

		if(bCode){

			nResult = fputws(wRetCode,sfp);

		}else{

			nResult = fputs(cRetCode,sfp);		

		}

		if(nResult < 0){

#else

		if(fputs("\n",sfp) < 0){

#endif

			nRet = -1;

			goto ErrorExit;

		}

	}

/* =============== ここまでファイル書き出し処理 =============== */



ErrorExit:

#ifdef _LINUX

// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
//====================================================
// [NSV3 Porting]  for file closing using CF_close in case of USB also
//====================================================
#ifndef _LINUX
	if ( (strncmp( "/at0", sbuf, 4 )) == 0 ){
#else
	if ( (strncmp( "/at0", sbuf, 4 )) == 0 ||(strncmp( "/uat0", sbuf, 5 )) == 0){
#endif

		if(bCode){

			fret = CF_close(sfp, cTemp, "wb");

		}else{

			fret = CF_close(sfp, cTemp, "w");

		}

	} else {

		fret = fclose(sfp);

	}



	if ( fret < 0 ){

		nRet = -1;

	}



	if ( (nFR1 == 0) && (nFR2 == 0) ){

		if ( nRet != 0 ){

			unlink( cTemp );

			/* /fr1で失敗した場合は/fr2で再トライを実施する */

			if ( strncmp( sbuf, "/fr1", 4 ) == 0 ){

				sbuf[3] = '2';

				if(bCode){

					sfp = fopen(sbuf, "wb");

				}else{

				sfp = fopen(sbuf, "w");

				}

				if (sfp != NULL){

					nFR2 = 1;

					goto WriteStart;

				}

			}

			/* /fr2で失敗した場合は/fr1で再トライを実施する */

			else if ( strncmp( sbuf, "/fr2", 4 ) == 0 ){

				sbuf[3] = '1';

				//Ver4 多言語対応 2002.12.11 >>

				if(bCode){

					sfp = fopen(sbuf, "wb");

				}else{

				sfp = fopen(sbuf, "w");

				}				

				//Ver4 多言語対応 2002.12.11 <<

				if (sfp != NULL){

					nFR1 = 1;

					goto WriteStart;

				}

			}

		} else {

/* APT20-110 CFのrenameに不具合があるため独自処理に変更する 2002.01.30 T.Shimizu */

			if ( DblkTmpToOrg( cTemp, sbuf ) != 0 ){

				return (-1);

			}

		}

	}



	if ( nFR2 == 1 ){

		/* /fr1失敗で/fr2に保存したら/fr1を削除する 2002.01.19 T.Shimizu */

		if ( fret==0 ){

			if ( strncmp( sbuf, "/fr2", 4 ) == 0 ){

				sbuf[3] = '1';

				unlink( sbuf );

			}

		}

		/* /fr1失敗で/fr2も失敗なら/fr2を削除する 2002.02.07 T.Shimizu */

		else if ( nRet!=0 ){

			unlink( sbuf );

		}

	}

	if ( nFR1 == 1 ){

		/* /fr2失敗で/fr1に保存したら/fr2を削除する 2002.02.09 T.Shimizu */

		if ( fret==0 ){

			if ( strncmp( sbuf, "/fr1", 4 ) == 0 ){

				sbuf[3] = '2';

				unlink( sbuf );

			}

		}

		/* /fr2失敗で/fr1も失敗なら/fr1を削除する 2002.02.09 T.Shimizu */

		else if ( nRet!=0 ){

			unlink( sbuf );

		}

	}

#else

	fclose(sfp);

#endif

	PNLCheckCFRemain( pprgGlobal );	//NSV6 ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ

	return nRet;

}



///////////////////////////////////////////////////////////////////////////////

/**

 * 指定のｱﾄﾞﾚｽからデータブロックのcurrent recordへデータを読み込む

 *

 * @param void					*pHandle \n

 *			I:部品ハンドル \n

 * @param PPANEL_DBLOCK_FILE	pFile \n

 *			I:データブロックの設定情報 \n

 *

 * @return  0 : 読出し成功 \n

 * @return -1 : 読出し失敗 or パラメータ異常 \n

 *

 * @todo 1. 2004.04.06 NSV6:通知する場合、一旦ﾓﾆﾀ停止する

 * @todo 2. 2008.04.18 Siemensの場合REALの読み出しがおかしい。

 *

 * @note   2004.08.05 NSV62:連続ﾌｨｰﾙﾄﾞが連続ｱﾄﾞﾚｽなら一括読出しする

*/

static int ReadDBlockData(void *pHandle,PPANEL_DBLOCK_FILE pFile)

{

	int i;



	ASSERT(pFile != NULL);



	PPANEL_DBLOCK_SET pField = pFile->pField;

	char cBuf[STRING_MAX_CHAR*2+1],cData,*pBuf;

	WCHAR wBuf[STRING_MAX_CHAR+1];

	long lData,lDataLen,lOff,lPoints;

	double dData;

	float fData;

	void *pVal;

	char	*pcRead;

	int		nRet;

	long	lPos=0;





	/// 2002.12.11 mod by S.Nakata

	/// Fo032-5116 不具合対応 ﾜｰｸﾊﾞｯﾌｧは初期化しておく

	memset( wBuf, 0x00, sizeof(wBuf));

	memset( cBuf, 0x00, sizeof(cBuf));



	if(pFile->lCurrent < 0) return -1;		/* not selected */

	if(pFile->pRecordBuf == NULL) return -1;	/* no buffer */

	if(pFile->lCurrent >= pFile->lRecordMax) return -1;	/* wrong position */

	pBuf = (char *)pFile->pRecordBuf;

	pBuf += pFile->lCurrent*pFile->lRecordLen;



	/* NSV62:高速化対応－一括読出し用領域の確保 */

	pcRead = (char *)malloc( pFile->lRecordLen );

	if( pcRead == NULL ){

		return -1;

	}



	/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(ﾓﾆﾀとSB/SWのみ停止)

	PNLStopMonitorControl(pHandle, (MONITOR_MASK|SBSW_MASK|USUAL_MONITOR_SLOW) );



	/* NSV62:高速化対応 */

	/* 数値・文字フィールドは１レコード分読出してからmemcpyでデータセットする */

	nRet = DblkReadOneRec( pHandle, pFile, 0, pcRead );

	if( nRet != 0 ){

		nRet = -1;

		goto FUNC_EXIT;;

	}



	for(i=0;i<pFile->item.nFieldSize;i++){

		lOff = pFile->pRun[i].lOffset;

		switch(pFile->pField[i].nFieldType){

		case DBLOCK_FIELD_NUM:

			if(pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL){

				lPoints = 2;

				

				// todo 2. Siemensはダブルワードの上位下位が逆

				if( IPSSIsCPUBigEnd( pHandle, &pFile->pField[i].addressWrite ) ){

					BYTE Buf[4] = {0};

					memcpy( &Buf[0], &pcRead[lPos + 2], sizeof(WORD) );

					memcpy( &Buf[2], &pcRead[lPos], sizeof(WORD) );

					memcpy( &fData, Buf, sizeof(float) );



				}else{
//=================================================================
// [NSV3 Porting] Swapping req while reading data from data block
//=================================================================
#ifdef _LINUX
					short *pcRead_temp = (short *)pcRead;
					int j=lPos/2;
						short temp = pcRead_temp[j];
						pcRead_temp[j] = pcRead_temp[j+1];
						pcRead_temp[j+1] = temp;
#endif/*_LINUX*/
					memcpy( &fData, &pcRead[lPos], sizeof(float) );

					_isnan_os9( &fData );	/* APT20-114: 実数として正しくなければ0にする */

				}

				

				dData = (double)fData;

				memcpy(&pBuf[lOff],&dData,sizeof(double));

				

			} else {

				switch(pFile->pField[i].dataField.pNum->nDataType){

				case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */

				case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */

				case NUM_SEL_BCD2:			/* BCD */

				case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */

				case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */

					lPoints = 1;

					break;

				case NUM_SEL_DINT:			/* 符号付き2ﾜｰﾄﾞ */

				case NUM_SEL_UDINT:			/* 符号なし2ﾜｰﾄﾞ */

				case NUM_SEL_BCD2L:			/* BCD2ﾜｰﾄﾞ */

				case NUM_SEL_BCD1SL:		/* 符号付きBCD2ﾜｰﾄﾞ(F) */

				case NUM_SEL_BCD2SL:			/* 符号付きBCD2ﾜｰﾄﾞ(1) */

					lPoints = 2;

					break;

				default:

					nRet = -1;

					goto FUNC_EXIT;;

				}

#ifdef CPU_BIGEND

				/* APT20-113 2002.01.18 mod by S.Nakata : ﾜｰﾄﾞか2ﾜｰﾄﾞか判定し格納するように変更 */

				if(lPoints==2) {



					// 2006.03.14	[NSV660]マルチベンダ対応(Siemens)

					// Siemensはダブルワードの上位下位が逆

					if( IPSSIsCPUBigEnd( pHandle, &pFile->pField[i].addressWrite ) ){

						memcpy( &pBuf[lOff], &pcRead[lPos + 2], sizeof(WORD) );

						memcpy( &pBuf[lOff + 2], &pcRead[lPos], sizeof(WORD) );

					}else{

						memcpy( &pBuf[lOff], &pcRead[lPos], sizeof(long) );

					}



				} else {

					/* 1ﾜｰﾄﾞの場合は、そのままINT値として処理 */

					short nData=0;

					memcpy( &pBuf[lOff], &nData, sizeof(short) );

					memcpy( &pBuf[lOff+2], &pcRead[lPos], sizeof(short) );

				}

#else

				lData = 0;

				memcpy( &lData, &pcRead[lPos], sizeof(long) );
//==========================================
// [NSV3 Porting] swap required : Dblk
//==========================================
#ifdef _LINUX
				if(lPoints == 2){
					short *pBuf_dmy = (short*)&lData;
					short temp = pBuf_dmy[0];
					pBuf_dmy[0] = pBuf_dmy[1];
					pBuf_dmy[1] = temp;
				}
#endif
				memcpy( &pBuf[lOff], &lData, sizeof(long) );

#endif

			}

			break;

		case DBLOCK_FIELD_STR:

			if(pFile->pField[i].dataField.pStr->nUnicode){

				/// 2002.12.11 mod by S.Nakata

				/// Fo032-5116 不具合対応 １CH多く読み出しているため不要ないﾃﾞｰﾀが取り出される

				/// 指定文字数分のCHを読み出すように修正

				lPoints = pFile->pField[i].dataField.pStr->wLen;

				memcpy( wBuf, &pcRead[lPos], lPoints*sizeof(short) );

				wBuf[lPoints] = 0x00;

			} else {

				lDataLen = pFile->pField[i].dataField.pStr->wLen+1;

				lPoints = lDataLen/2;

				memcpy( cBuf, &pcRead[lPos], lPoints*sizeof(short) );
//============================================================================
// [NSV3 Porting] SWAP required for string display input handling (reading)
//============================================================================
#ifdef _LINUX
				WCHAR *wchar_cBuf = (WCHAR *)cBuf;
				for (int i = 0;wchar_cBuf[i] != 0;i++)
					wchar_cBuf[i] = SWAPWORD(wchar_cBuf[i]);
#endif/*_LINUX*/
				cBuf[lDataLen-1] = 0;



// 2006.05.15	[NSV660]FX対応

				if(IPSSIsCpuLittleEnd(pHandle, &pFile->pField[i].addressRead)){

					if((lDataLen % 2) != 0){

						cBuf[lDataLen] = 0;

					}

					BYTE cWork;

					for(int j = 0; j < ((lDataLen+1)/2)*2; j+=2){

						cWork = cBuf[j];

						cBuf[j] = cBuf[j + 1];

						cBuf[j + 1] = cWork;

					}

				}


				//NSV3 Porting : to solve assertion error while reading data from PLC
#ifdef _LINUX 
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuf,-1,wBuf,STRING_MAX_CHAR);
#else
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuf,-1,wBuf,STRING_MAX_CHAR+1);
#endif


			}

			memcpy(&pBuf[lOff],wBuf,(pFile->pField[i].dataField.pStr->wLen+1)*sizeof(WCHAR));

			break;

		case DBLOCK_FIELDONOFF:

			pVal = (void*)&cData;

			lPoints = 1;

			if(IPSSGetMemData(pHandle,&pFile->pField[i].addressRead,pVal,lPoints,0,CHECK_BOOL, false) < 0) {

				nRet = -1;

				goto FUNC_EXIT;;

			}

			memcpy(&pBuf[lOff],&cData,sizeof(char));

			break;

		}

		lPos += lPoints*sizeof(short);

	}

	pFile->nChanged = 1;

FUNC_EXIT:

	/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(全てのﾓﾆﾀ開始)

	PNLStartMonitorControl(pHandle, (MONITOR_MASK|USUAL_MONITOR_MASK|SBSW_MASK) );

	/* NSV62:高速化対応 */

	if( pcRead ){

		free( pcRead );

	}

	return nRet;

}



///////////////////////////////////////////////////////////////////////////////

/**

 * データブロックのcurrent recordのデータを指定のｱﾄﾞﾚｽに書き込む

 *

 * @param void					*pHandle \n

 *			I:部品ハンドル \n

 * @param PPANEL_DBLOCK_FILE	pFile \n

 *			I:データブロックの設定情報 \n

 *

 * @return  0 : 書込み成功 \n

 * @return -1 : 書込み失敗 or パラメータ異常 \n

 *

 * @todo 1 2004.04.06 NSV6:通知する場合、一旦ﾓﾆﾀ停止する

 * @note   2004.08.05 NSV62:連続ﾌｨｰﾙﾄﾞが連続ｱﾄﾞﾚｽなら一括書込みする

*/

static int WriteDBlockData(void *pHandle,PPANEL_DBLOCK_FILE pFile)

{

	int i,j;



	ASSERT(pFile != NULL);



	PPANEL_DBLOCK_SET pField = pFile->pField;

	char cBuf[STRING_MAX_CHAR*2+1],cData,*pBuf;

	WCHAR wBuf[STRING_MAX_CHAR+1];

	long lData,lDataLen,lOff,lPoints;

	double dData;

	float fData;

	void *pVal;

#ifdef CPU_BIGEND

	short	nData;

#endif /*CPU_BIGEND*/

	char	*pcWrite;

	int		nRet;

	long	lPos=0;



	if(pFile->lCurrent < 0) return -1;		/* not selected */

	if(pFile->pRecordBuf == NULL) return -1;	/* no buffer */

	if(pFile->lCurrent >= pFile->lRecordMax) return -1;	/* wrong position */

	pBuf = (char *)pFile->pRecordBuf;

	pBuf += pFile->lCurrent*pFile->lRecordLen;



	/* NSV62:高速化対応－一括書込み用領域の確保 */

	pcWrite = (char *)malloc( pFile->lRecordLen );

	if( pcWrite == NULL ){

		return -1;

	}



	/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(ﾓﾆﾀとSB/SWのみ停止)

	PNLStopMonitorControl(pHandle, (MONITOR_MASK|SBSW_MASK|USUAL_MONITOR_SLOW) );

	

	for(i=0;i<pFile->item.nFieldSize;i++){

		lOff = pFile->pRun[i].lOffset;

		switch(pFile->pField[i].nFieldType){

			case DBLOCK_FIELD_NUM:

				if(pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL){

					memcpy(&dData,&pBuf[lOff],sizeof(double));

					fData = (float)dData;

					lPoints = 2;

					pVal = (void*)&fData;
//============================================================================
// [NSV3 Porting] Swapping req while writing data to data block
//============================================================================
#ifdef _LINUX
					short *pVal_temp = (short *)pVal;
						short temp = pVal_temp[0];
						pVal_temp[0] = pVal_temp[1];
						pVal_temp[1] = temp;
#endif/*_LINUX*/
				} else {

					memcpy(&lData,&pBuf[lOff],sizeof(long));

					switch(pFile->pField[i].dataField.pNum->nDataType){

					case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */

					case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */

					case NUM_SEL_BCD2:			/* BCD */

					case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */

					case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */

#ifdef CPU_BIGEND

						lData <<= 16;

#endif /*CPU_BIGEND*/

						lPoints = 1;

						break;

					case NUM_SEL_DINT:			/* 符号付き2ﾜｰﾄﾞ */

					case NUM_SEL_UDINT:			/* 符号なし2ﾜｰﾄﾞ */

					case NUM_SEL_BCD2L:			/* BCD2ﾜｰﾄﾞ */

					case NUM_SEL_BCD1SL:		/* 符号付きBCD2ﾜｰﾄﾞ(F) */

					case NUM_SEL_BCD2SL:			/* 符号付きBCD2ﾜｰﾄﾞ(1) */

						lPoints = 2;
//========================================================================================
//  [NSV3 Porting] : Dblk changes
//========================================================================================
#ifdef _LINUX		//NSV3 porting :  Dblk
#ifdef	NB_V1
					{
						WCHAR *pBuf_dmy = (WCHAR*)&lData;
						WCHAR temp = pBuf_dmy[0];
						pBuf_dmy[0] = pBuf_dmy[1];
						pBuf_dmy[1] = temp;
					}
#else
					WCHAR *pBuf_dmy = (WCHAR*)&lData;
					WCHAR temp = pBuf_dmy[0];
					pBuf_dmy[0] = pBuf_dmy[1];
					pBuf_dmy[1] = temp;
#endif
#endif

						break;

					default:

						nRet = -1;

						goto FUNC_EXIT;;

					}

					pVal = (void*)&lData;

				}

				break;

			case DBLOCK_FIELD_STR:

				memcpy(wBuf,&pBuf[lOff],(pFile->pField[i].dataField.pStr->wLen+1)*sizeof(WCHAR));

				if(pFile->pField[i].dataField.pStr->nUnicode){

					// T.Sota 2002/1/10 lDataLenは最大文字数として扱う 

					lDataLen = (pFile->pField[i].dataField.pStr->wLen);

					for(j=wcslen(wBuf)+1;j<lDataLen;j++){

						wBuf[j]=0;

					}

					pVal = (void*)wBuf;

					lPoints = lDataLen;

				} else {

					memset(cBuf,0,sizeof(cBuf));

					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wBuf,

								-1, cBuf, STRING_MAX_CHAR+1, NULL, NULL);
//============================================================================
// [NSV3 Porting] SWAP required for string display input handling (writing)
//============================================================================
#ifdef _LINUX
					WCHAR *wchar_cBuf = (WCHAR *)cBuf;
					for (int i = 0;wchar_cBuf[i] != 0;i++)
						wchar_cBuf[i] = SWAPWORD(wchar_cBuf[i]);
#endif/*_LINUX*/

					// T.Sota 2002/1/10 lDataLenは最大文字数として扱う 

					lDataLen = pFile->pField[i].dataField.pStr->wLen;

					/* APT20-120 2002.01.18 add by S.Nakata : ﾏﾙﾁﾊﾞｲﾄ指定時、文字列部品同様の処理を組み込む */

					if ( ( lDataLen % 2 ) != 0 ){

						lDataLen++;

						// 奇数の時はワードHighを０ｸﾘｱしておく

						cBuf[lDataLen-1] = 0;

					}



// 2006.05.15	[NSV660]FX対応

					if(IPSSIsCpuLittleEnd(pHandle, &pFile->pField[i].addressWrite)){

						BYTE cWork;

						for(int k = 0; k < ((lDataLen + 1) / 2) * 2; k+=2){

							cWork = cBuf[k];

							cBuf[k] = cBuf[k + 1];

							cBuf[k + 1] = cWork;

						}

					}



					pVal = (void*)cBuf;

					lPoints = lDataLen/2;

				}

				break;

			case DBLOCK_FIELDONOFF:

				memcpy(&cData,&pBuf[lOff],sizeof(char));

#ifdef CPU_BIGEND

				nData = (short)(cData & 1);

				pVal  = (void*)&nData;

#else /*CPU_BIGEND*/

				pVal = (void*)&cData;

#endif /*CPU_BIGEND*/

				lPoints = 1;

				break;

		}

		if(pFile->pField[i].nFieldType==DBLOCK_FIELDONOFF){

			if(IPSSSetMemData(pHandle,&pFile->pField[i].addressWrite,pVal,lPoints,0, CHECK_BOOL, false ) < 0) {

				nRet = -1;

				goto FUNC_EXIT;;

			}

		}else{

			memcpy( &pcWrite[lPos], pVal, lPoints*sizeof(short) );

		}

		lPos += lPoints*sizeof(short);

	}

	/* NSV62:高速化対応 */

	/* 数値・文字フィールドは１レコード書込み処理を行う */

	nRet = DblkWriteOneRec( pHandle, pFile, 0, pcWrite );

	if( nRet != 0 ){

		nRet = -1;

	}



FUNC_EXIT:

	/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(全てのﾓﾆﾀ開始)

	PNLStartMonitorControl(pHandle, (MONITOR_MASK|USUAL_MONITOR_MASK|SBSW_MASK) );

	/* NSV62:高速化対応 */

	if( pcWrite ){

		free( pcWrite );

	}

	return nRet;

}



///////////////////////////////////////////////////////////////////////////////

/**

 * データブロックのデータ変更要求を実行する

 *

 * @param void		*pHandle \n

 *			I:部品ハンドル \n

 * @param short		nType \n

 *			I:実行する機能番号 \n
 *				 1 = ＣＳＶファイル全体を読出し
 *				 2 = ＣＳＶファイル全体を書込み
 *				 3 = 表示中データブロックの選択中データにPLCからデータ読出し
 *				 4 = 表示中データブロックの選択中データをPLCにデータ書込み
 *				 5 = 表示中データブロックの選択中データ前にレコードを追加(0埋め)

 *				 6 = 表示中データブロックの選択中データを削除
 *				11 = CSV→PLC（指定グループの指定レコード）
 *				12 = PLC→CSV（指定グループの指定レコード）
 *				13 = CSVレコード削除 （指定グループの指定レコード）
 *				14 = CSV→PT （指定グループの指定レコード）
 *				15 = PT →CSV（指定グループの指定レコード）
 *				16 = PT →PLC（指定グループの指定レコード）
 *				17 = PLC→PT（指定グループの指定レコード）
 *				18 = CSVレコードコメントをPTﾒﾓﾘに読出し（指定グループ）
 *				99 = 読出し中のCSVデータ全体を解放（表示中部品終了用）
 * @param short		nPara \n

 *			I:オプションパラメータ（グループ番号） \n

 *

 * @return  0 : 指定機能の実行成功 \n

 * @return  1 : インターロックによりCSV更新禁止(nType=2,12,13,15の時) \n

 * @return -1 : 指定機能の実行失敗 or パラメータ異常 \n

 *

 * @note		2004-06-22 NSV62:ﾚｺｰﾄﾞ単位の操作処理追加 \n

*/

DllExport int DBlockAccess(void *pHandle,short nType,short nPara)

{

	PPANEL_DBLOCK_RUN pData = (PPANEL_DBLOCK_RUN)IPSSGetDBlockData(pHandle);

	PPANEL_DBLOCK_FILE pFile;	

#ifdef _LINUX

	CHAR szFullpath[_MAX_PATH+1];

	CHAR		sbuf[1024];

	CHAR		sbuf_dmy[1024];

	CHAR		stemp[1024];

#else /* _LINUX */

	_TCHAR szFullpath[_MAX_PATH+1];

	_TCHAR		sbuf[1024];

#endif /* _LINUX */

	int nRet;



	if(pData==NULL) return -1;		// no data block

	if(pData->pFile==NULL) return -1;		// no data block

	if(nType == 1){		// data block load

		if(nPara >= pData->head.lItemNum) return -1;

		pFile = &pData->pFile[nPara];

#ifdef _LINUX

		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pFile->item.szFname, -1,

							 szFullpath, _MAX_PATH, NULL, NULL);

		sprintf(sbuf, "%s", FromPathCheck(szFullpath, 0));

#else /* _LINUX */

		lstrcpy(szFullpath, IPSSGetProjectPath(pHandle));

		_stprintf(sbuf,_T("%s\\%s"),szFullpath,pFile->item.szFname);

#endif /* _LINUX */

		nRet = LoadDBlockFile(sbuf,pFile,pData->head.bCCode);

		pFile->lCurrent = (nRet==0 && pFile->lRecordCnt > 0)? 0:-1;

		/* 変化を知らせる */

		memset(pData->hint.ulFlag,0xff,(MAX_ID_PER_PAGE+31)/32*sizeof(long));

		pData->hint.nBlockNo = nPara;

		pData->hint.lRecordNo = -1;

		pData->hint.nFieldNo = -2;

		pData->hint.nPageNo = IPSSGetMyPageNo(pHandle);		// 2000.2.17

		return nRet;

	}

	else if(nType == 2){		// data block save

		if(nPara >= pData->head.lItemNum) return -1;

		pFile = &pData->pFile[nPara];

#ifdef _LINUX

		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pFile->item.szFname, -1,

							 szFullpath, _MAX_PATH, NULL, NULL);

		sprintf(sbuf, "%s", FromPathCheck(szFullpath, 0));

		if( strncmp( "/",sbuf,4 ) == 0 ){

			strcpy( stemp, sbuf );

			strcpy( &sbuf[1],&stemp[4] );

		}

#else /* _LINUX */

		lstrcpy(szFullpath, IPSSGetProjectPath(pHandle));

		_stprintf(sbuf,_T("%s\\%s"),szFullpath,pFile->item.szFname);

#endif /* _LINUX */

		nRet = SaveDBlockFile(sbuf,pFile,pHandle);

		return nRet;

	}

	else if(nType == 3){		// data block read

		if(nPara >= pData->head.lItemNum) return -1;

		pFile = &pData->pFile[nPara];

		nRet = ReadDBlockData(pHandle,pFile);

		/* 変化を知らせる */

		memset(pData->hint.ulFlag,0xff,(MAX_ID_PER_PAGE+31)/32*sizeof(long));

		pData->hint.nBlockNo = nPara;

		pData->hint.lRecordNo = pFile->lCurrent;

		pData->hint.nFieldNo = -2;

		pData->hint.nPageNo = IPSSGetMyPageNo(pHandle);		// 2000.2.17

		return nRet;

	}

	else if(nType == 4){		// data block write

		if(nPara >= pData->head.lItemNum) return -1;

		pFile = &pData->pFile[nPara];

		return WriteDBlockData(pHandle,pFile);

	}

	// 2000.2.7

	else if(nType == 5){		// add record

		if(nPara >= pData->head.lItemNum) return -1;

		pFile = &pData->pFile[nPara];

		if(pFile->lRecordCnt >= pFile->lRecordMax) return -1;		// これ以上追加できない

		char *pBuf = (char *)pFile->pRecordBuf;

		int nOff = pFile->lRecordLen*pFile->lCurrent;

		if(pFile->lCurrent < pFile->lRecordCnt-1){

			memmove(&pBuf[nOff+pFile->lRecordLen*2],&pBuf[nOff+pFile->lRecordLen],

				pFile->lRecordLen*(pFile->lRecordCnt-pFile->lCurrent-1));

		}

		memset(&pBuf[nOff+pFile->lRecordLen],0,pFile->lRecordLen);

		pFile->lCurrent++;

		pFile->lRecordCnt++;

		return 0;

	}

	else if(nType == 6){		// delete record

		if(nPara >= pData->head.lItemNum) return -1;

		pFile = &pData->pFile[nPara];

		if(pFile->lRecordCnt == 0 || pFile->lCurrent < 0){	/* not selected */

			return -1;

		}

		char *pBuf = (char *)pFile->pRecordBuf;

		int nOff = pFile->lRecordLen*pFile->lCurrent;

		if(pFile->lCurrent < pFile->lRecordCnt-1){

			memmove(&pBuf[nOff],&pBuf[nOff+pFile->lRecordLen],

				pFile->lRecordLen*(pFile->lRecordCnt-pFile->lCurrent-1));

		} else {

			pFile->lCurrent--;

		}

		pFile->lRecordCnt--;

		memset(&pBuf[pFile->lRecordLen*pFile->lRecordCnt],0,pFile->lRecordLen);

		return 0;

	}

#ifdef _LINUX

	else if(nType == 7){		// data block load From CF 2001.08.16

		if(nPara >= pData->head.lItemNum) return -1;

		pFile = &pData->pFile[nPara];

		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pFile->item.szFname, -1,

							 szFullpath, _MAX_PATH, NULL, NULL);
		//========================================================================================
		//  [NSV3 Porting] : USB support
		//========================================================================================
#ifdef _LINUX						// NSV3 Porting: USB support
		if(IsUSBDestination("DataBlock"))
			sprintf(sbuf, "%s/%s", MAKE_DBLK_PATH_USB, szFullpath);
		else
#endif
			sprintf(sbuf, "%s/%s", MAKE_DBLK_PATH_CF, szFullpath);

		/* ファイルロード */

		nRet = LoadDBlockFile(sbuf,pFile,pData->head.bCCode);

		pFile->lCurrent = (nRet==0 && pFile->lRecordCnt > 0)? 0:-1;

		/* 変化を知らせる */

		memset(pData->hint.ulFlag,0xff,(MAX_ID_PER_PAGE+31)/32*sizeof(long));

		pData->hint.nBlockNo = nPara;

		pData->hint.lRecordNo = -1;

		pData->hint.nFieldNo = -2;

		pData->hint.nPageNo = IPSSGetMyPageNo(pHandle);		// 2000.2.17

		return nRet;

	}

	else if(nType == 8){		// data block save For CF 2001.08.16

		if(nPara >= pData->head.lItemNum) return -1;

		pFile = &pData->pFile[nPara];

		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pFile->item.szFname, -1,

							 szFullpath, _MAX_PATH, NULL, NULL);

#ifdef _LINUX						// NSV3 Porting: USB support
		if(IsUSBDestination("DataBlock"))
			sprintf(sbuf, "%s/%s", MAKE_DBLK_PATH_USB, szFullpath);
		else
#endif
			sprintf(sbuf, "%s/%s", MAKE_DBLK_PATH_CF, szFullpath);
		//========================================================
		// [NSV3 Porting]: Ported make dir calls for memory
		//========================================================
		/* APT20-110: dblkフォルダがなければ作成する  2002.01.11 木村　(S) */

#ifdef _LINUX						// NSV3 Porting: USB support
		if(IsUSBDestination("DataBlock")){						//if USB selected then make directory for usb
			if (!access("/uat0", 0)){							//check if USB is connected
				if(access(MAKE_DBLK_PATH_USB, 00)){	// no directory
					if( mkdir(MAKE_DBLK_PATH_USB,0700) != 0 )
						return -1;
				}
			}
		}
		else{
#endif
				if(access(MAKE_DBLK_PATH_CF, 00)){		// no directory

		// CFアクセス関数変更対応 2002.04.03 T.Shimizu */

				if( CF_makdir(MAKE_DBLK_PATH_CF,0,0) != 0 ){
					return -1;
				}
					}
				}

/* APT20-110: dblkフォルダがなければ作成する  2002.01.11 木村　(E) */

		nRet = SaveDBlockFile(sbuf,pFile,pHandle);

		return nRet;

	}

	else if ( nType == 99 ){	// delete record buffer 2001.08.09

		if(nPara >= pData->head.lItemNum){

			return -1;

		}

		pFile = &pData->pFile[nPara];

		if(pFile->pRecordBuf){

			free(pFile->pRecordBuf);

			pFile->pRecordBuf = NULL;

		}

	}

#endif

	/* NSV62:データブロック操作実行 */

	else if( nType >= DBLK_ACCESS_CSV_PLC && nType <= DBLK_ACCESS_RECCOMMENT ){

		nRet = DblkCmdEvent( pHandle, nType, pData );

		return nRet;

	}

	return -1;

}

