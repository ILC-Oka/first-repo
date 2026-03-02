// @(h) TrendLoad.cpp

/*
	データログ（トレンドグラフ）部品のＣＳＶデータ読出し処理
*/
#ifdef _LINUX

#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"

//#include "dir.h"
#undef DM_COPY					/* windef.hで定義されている */
//#include <sg_codes.h>
//#include <srvcb.h>
//#include <ctype.h>
#include "sys/stat.h"

#include "CFfuncs.h"
#include <pnltrend.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define RET_DIR_NOTOPEN		-2
#define RET_DIR_ERROR		-1
#define RET_DIR_END			0
#define RET_DIR_FIND		1
#define DATE_LEN			16					/* 日時表記の長さ */
#define DATE_DUMMY			"                "	/* 日時分用空白   */

BOOL IsValue( int nType, WCHAR *pValue);

//===============================================================
//[NSV3 Porting]:: USB Support
//===============================================================
#ifdef _LINUX				// NSV3 Porting: USB support
extern int IsUSBDestination(char* str);
#endif
//////////////////////////////////////////////////////////////////////////////
/**
* システム時間構造体をtime_t形式に変換する\n
*
* @param SYSTEMTIME *st \n
* 			I:システム時間構造体 \n
* @param time_t *t \n
* 			O:time_t形式 \n
*
* @return	なし
*/
static void SystemTimeTotime_t( SYSTEMTIME *st, time_t *t )
{
	struct tm tn;

	if( (st==NULL) || (t==NULL) ){ return; }

	tn.tm_year = st->wYear-1900;
	tn.tm_mon = st->wMonth - 1;
	tn.tm_wday = st->wDayOfWeek;
	tn.tm_mday = st->wDay;
	tn.tm_hour = st->wHour;
	tn.tm_min = st->wMinute;
	tn.tm_sec = st->wSecond;
	*t = mktime(&tn);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * １行分のCSV文字列から１単語を取り出します。 \n
 * @param WCHAR *wBuf \n
 *      	I:CSV文字列１行分（ユニコード）\n
 * @param int *lHead \n
 * 			I/O:取り出す位置 \n
 * @param WCHAR *wWord \n
 * 			O:１単語（ユニコード） \n
 *
 * @return int	TRUE ：データあり\n
 *				FALSE：データなし \n
 */
static BOOL GetOneWordW(WCHAR *wBuf,int *lHead,WCHAR *wWord)
{
	int i,j;
	int nLen;
	BOOL bWithMark = FALSE;

	i = *lHead;

	nLen = wcslen(wBuf);

	/* 取り出し位置が文字数以上、又は取り出し文字列が無い場合は処理不要 */
	if( (i >= nLen) || (wBuf[i]==0x000d) ){
		return FALSE;
	}

	//if(wBuf[i] == '"'){
	if(wBuf[i] == 0x0022){
		i++;
		bWithMark = TRUE;
	}
	for(j=0; i<nLen && j<STRING_MAX_CHAR ; i++,j++){
		//if(wBuf[i] == '"'){
		if(wBuf[i] == 0x0022){
			//if(wBuf[i+1] != '"'){
			if(wBuf[i+1] != 0x0022){
				i++;
				break;
			} else
				i++;
		}
		//if(wBuf[i] == ','){
		if(wBuf[i] == 0x002c){
			if(!bWithMark)	break;
		}
		// 改行をチェック
		if(wBuf[i] ==0x000d || wBuf[i]==0x000a){	// 2000.2.19
			// ""内でなければ改行で終了
			if(!bWithMark)	break;
			// ""内ならばスペースで置き換え
			wBuf[i] = 0x0020;
		}
		wWord[j] = wBuf[i];
	}

	/* V200-139 最大文字オーバーの時は「,」まで読み飛ばす 2002.02.07 T.Shimizu */
	//if ( j == STRING_MAX_CHAR && wBuf[i] != ',' ){
	if ( j == STRING_MAX_CHAR && wBuf[i] != 0x002c ){
		for( ; i<(int)wcslen(wBuf) ; i++ ){
			//if(wBuf[i] == ','){
			if(wBuf[i] == 0x002c){
				break;
			}
		}
	}

	wWord[j]=0;
	*lHead = i+1;
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログ用ＣＳＶファイルから読み出した文字列を数値に変換する\n
* (NSV6で追加)
*
* @param WCHAR *pcStr \n
* 			I:ＣＳＶから読出した文字列データ \n
* @param short nType \n
* 			I:データ形式 \n
* @param long lPos \n
* 			I:ログ値を入れるアイテムの配列番号 \n
* @param void *pData \n
* 			O:変換結果を入れるデータ領域の先頭ポインタ \n
* @param void *pTick \n
* 			O:時間データ変換時にmsを返すポインタ \n
* @param time_t tmOffsetTime \n
* 			I:オフセット時刻 \n
* @param WORD nOffsetTick \n
* 			I:オフセット時刻のチック \n
*
* @return	long :	1   = 正常終了\n
*					0   = 数値タイプだが数値情報無し
*					-1  = パラメータ異常\n
*              
* @see TrendLocadCsvHTime, TrendLocadCsvHAddr
* @note		2004-04-12	オフセット形式保存対応
*/
int SetValue(WCHAR *pcStr, short nType,	long lPos, void *pData,	void *pTick, time_t tmOffsetTime = 0, WORD nOffsetTick = 0);
static int SetValue(
	WCHAR			*pcStr,
	short			nType,
	long 			lPos,
	void 			*pData,
	void 			*pTick,
	time_t			tmOffsetTime,
	WORD			nOffsetTick
	)
{
	char 		cBuffer[256];	/* ワークバッファ */
	short		nDataType;		/* データログ用のデータ種別 */
	int			i;				/* カウンタ */
	int			nRet;

	long		lData;			/* 符号無し整数値 */
	long		*plData=NULL;
	ULONG		ulData;			/* 符号無し整数値 */
	ULONG		*pulData=NULL;
	double		dData;			/* 実数 */
	double		*pdData=NULL;
	time_t		*ptTime=NULL;	/* 時間 */
	short		nTick=0;		/* 時間（ms）*/
	short		*pnTick=NULL;
	SYSTEMTIME	stTime;

	/* パラメータチェック */
	if( (pcStr==NULL) || (pData==NULL) ){
		return -1;
	}
	nRet = 1;

	/* 表示処理用にデータ種別を３種類のみとする */
	/* 他に変換用に時間データをサポートする     */
	switch(nType){
	case 0:		/* INT (符号付き1word) */
	case 2:		/* DINT(符号付き2word) */
	case 5:		/* BCD (符号無し1word) */
	case 6:		/* BCD (符号無し2word) */
	case 7:		/* BCD1(符号付き1word) 最上位桁 Fが符号 */
	case 8:		/* BCD1(符号付き2word) 最上位桁 Fが符号 */
	case 9:		/* BCD2(符号付き1word) 最上位1bitが符号 */
	case 10:	/* BCD2(符号付き2word) 最上位1bitが符号 */
		nDataType = DLOG_TYPE_LONG;
		break;
	case 1:		/* UINT (符号無し1word) */
	case 3:		/* UDINT(符号無し2word) */
		nDataType = DLOG_TYPE_ULONG;
		break;
	case 4:		/* real(float) */
		nDataType = DLOG_TYPE_DOUBLE;
		break;
	case 11:		/* 日時 */
		nDataType = DLOG_TYPE_TIME_D;
		break;
	case 12:		/* 時間 */
		nDataType = DLOG_TYPE_TIME_T;
		break;
	default:
		return -1;
		break;
	}

	if( (nDataType==DLOG_TYPE_LONG) || (nDataType==DLOG_TYPE_ULONG) || (nDataType==DLOG_TYPE_DOUBLE) ){
		if( (pcStr[0]==0x00) || (pcStr[0]=='(') ){
			nRet = 0;
		}
	} 

	/* データ種別毎に文字列データを数値形式に変換する */
	switch( nDataType ){
	case DLOG_TYPE_LONG:	/* 符号付き整数 */
		if( IsValue(IPSS_NUM_SEL_DINT,(WCHAR*)pcStr) ){
			lData = _wtoi(pcStr);
		}else{						
			lData = 0;
		}
		plData = (long *)pData;
		plData[lPos] = lData;
		break;
	case DLOG_TYPE_ULONG:	/* 符号無し整数 */
		if( IsValue( IPSS_NUM_SEL_UDINT,(WCHAR*)pcStr) ){
			WideCharToMultiByte(0, 0, (WCHAR*)pcStr, -1, cBuffer, sizeof(cBuffer), NULL, NULL);  
#ifdef _LINUX


#else
			ulData = (unsigned long)_wtol(pcStr);
#endif
		}else{
			ulData = 0;
		}
		pulData = (ULONG *)pData;
		pulData[lPos] = ulData;
		break;
	case DLOG_TYPE_DOUBLE:	/* 実数 */
		if(IsValue( IPSS_NUM_SEL_REAL, (WCHAR*)pcStr)){
			WideCharToMultiByte(0, 0, (WCHAR*)pcStr, -1, cBuffer, sizeof(cBuffer), NULL, NULL);
			dData = atof(cBuffer);
		}else{
			dData = 0;
		}
		pdData = (double *)pData;
		pdData[lPos] = dData;
		break;
	case DLOG_TYPE_TIME_D:	/* 日時 */
		WideCharToMultiByte(0, 0, (WCHAR*)pcStr, -1, cBuffer, sizeof(cBuffer), NULL, NULL);
		/* sscanfできるようにセパレータをスペースに変換 */
		for( i=0; i < (int)strlen(cBuffer); i++ ){
			if( cBuffer[i] == ':' || cBuffer[i] == '/' ){
				cBuffer[i] = ' ';
			}else if ( cBuffer[i] == '.' ){
				cBuffer[i] = ' ';
				nTick = 1;
			}
		}
		/* 文字列を日時データに変換 */
		if( nTick ){	/* Tickデータ有り */
			sscanf(cBuffer,"%hu %hu %hu %hu %hu %hu %hd",
					&stTime.wYear, &stTime.wMonth,  &stTime.wDay,
					&stTime.wHour, &stTime.wMinute, &stTime.wSecond,
					&nTick);
		}else{
			sscanf(cBuffer,"%hu %hu %hu %hu %hu %hu",
					&stTime.wYear, &stTime.wMonth,  &stTime.wDay,
					&stTime.wHour, &stTime.wMinute, &stTime.wSecond );
			stTime.wMilliseconds = 0;	// 2004-04-12
		}
		ptTime = (time_t *)pData;
		SystemTimeTotime_t( &stTime, &ptTime[lPos] );
		if( pTick ){
			pnTick = (short *)pTick;
			pnTick[lPos] = nTick;
		}
		break;

// 2004-04-12	オフセット形式保存対応
	case DLOG_TYPE_TIME_T:	/* 時間 */
		WideCharToMultiByte(0, 0, (WCHAR*)pcStr, -1, cBuffer, sizeof(cBuffer), NULL, NULL);
		/* sscanfできるようにセパレータをスペースに変換 */
		for( i=0; i < (int)strlen(cBuffer); i++ ){
			if( cBuffer[i] == ':' || cBuffer[i] == '/' ){
				cBuffer[i] = ' ';
			}else if ( cBuffer[i] == '.' ){
				cBuffer[i] = ' ';
				nTick = 1;
			}
		}
		/* 文字列を時刻データに変換 */
		if( nTick ){	/* Tickデータ有り */
			sscanf(cBuffer,"%hu %hu %hu %hd",
					&stTime.wHour, &stTime.wMinute, &stTime.wSecond,
					&nTick);
		}else{
			sscanf(cBuffer,"%hu %hu %hu",
					&stTime.wHour, &stTime.wMinute, &stTime.wSecond );
			stTime.wMilliseconds = 0;	// 2004-04-12
		}
		ptTime = (time_t *)pData;
//		SystemTimeTotime_t( &stTime, &ptTime[lPos] );
		if( pTick ){
			pnTick = (short *)pTick;
			pnTick[lPos] = nTick;
		}
		// 時間を計算する
		ptTime[lPos] = tmOffsetTime + (stTime.wHour * 60 * 60) + (stTime.wMinute * 60) + stTime.wSecond;
		if( pTick ){
			pnTick = (short *)pTick;
			pnTick[lPos] += nOffsetTick;
			if(pnTick[lPos] >= 1000){
				pnTick[lPos] -= 1000;
				ptTime[lPos]++;
			}
		}
		break;

	default:
		return -1;
		break;
	}

	return nRet;
}

/**
 * ログデータの先頭1行を読み出す処理. \n
 * コメント行(先頭文字が｢#｣)は読みとばす. \n
 * nCode = 1の場合,本関数呼び出し元でfgetws_init()を実施していること. \n
 * @param	WCHAR*	pBuf \n
 *						O : データの格納場所 \n
 * @param	int		n \n
 *						I : 読み出す最大文字数 \n
 * @param	int		nCode \n
 *						I : ファイルタイプ \n
 *							0 : ユニコード \n
 *							1 : マルチバイト \n
 * @param	FILE	*fp
 *						I : ファイルポインタ \n
 * @return	short \n
 *					1  : 正常終了 \n
 *					-1 : ファイル操作エラー,パラメータエラー \n
 * @see			TrendLoadCsvHTime, TrendLoadCsvHAddr \n
 */
int TrendLoadFirstLine( WCHAR* pBuf, int n, int nCode, FILE* fp )
{
	char	cComment[2];	/// ｺﾒﾝﾄ文字(ﾏﾙﾁﾊﾞｲﾄ)
	WCHAR	wComment[2];	/// ｺﾒﾝﾄ文字(ﾕﾆｺｰﾄﾞ)
	short	nCnt;			/// 1行毎の読み込み回数
	BOOL	bComment;		/// ｺﾒﾝﾄﾌﾗｸﾞ TRUE:ｺﾒﾝﾄ行である,FALSE:ｺﾒﾝﾄ行ではない
	long	lLen;			/// 長さ
	long	lHead;			/// ｺﾒﾝﾄ文字ﾁｪｯｸ位置
	char*	cBuf = NULL;	/// ﾊﾞｯﾌｧ
	int		nRet = 1;		/// 戻り値

	///ﾊﾟﾗﾒｰﾀﾁｪｯｸ
	if( ( pBuf == NULL ) || ( fp == NULL ) ){
		return -1;
	}
	strcpy( cComment, "#" );
	MultiByteToWideChar( 0, 0, cComment, -1, wComment, sizeof( wComment ) / sizeof( wComment[0] ) );	
	if( !nCode ){
		cBuf = ( char* )calloc( n, sizeof( char ) );
		if( cBuf == NULL ){
			return -1;
		}
	}
	
	///読み出し開始
	nCnt = 0;
	bComment = FALSE;
	while( 1 ){
		if( nCode ){	///ﾕﾆｺｰﾄﾞ
			if( fgetws( pBuf, n, fp ) == NULL ){
				if( ferror( fp ) != 0 ){	//エラー有り
					nRet = -1;
					break;
				}
			}
		}else{			///ﾏﾙﾁﾊﾞｲﾄ
			if( fgets( cBuf, n, fp ) == NULL ){
				if( ferror( fp ) != 0 ){	//エラー有り
					nRet = -1;
					break;
				}
			}
			MultiByteToWideChar( 0, 0, cBuf, -1, pBuf, n );
		}
		lLen = wcslen( pBuf );
		///ﾊﾞｯﾌｧﾌﾙの場合
		if( lLen == ( n - 1 ) ){
			if( pBuf[lLen - 1 ] == 0x000D ){
				///1行読めた
				///ｺﾒﾝﾄ行であった場合,次の行を読み出す
				lHead = ( pBuf[0] == 0x000A ) ? 1 : 0;
				if( ( !nCnt && ( memcmp( &pBuf[lHead], &wComment[0], sizeof( WCHAR ) ) == 0 ) ) ||
					( nCnt && bComment ) ){
					///次の行を読み出すためﾌﾗｸﾞをﾘｾｯﾄする
					nCnt = 0;
					bComment = FALSE;
					continue;
				}
				///ｺﾒﾝﾄ行でなかったので読み出し終了
				break;
			}else{
				///1行読めていない
				///ｺﾒﾝﾄ行であった場合,次の行を読み出す
				lHead = ( pBuf[0] == 0x000A ) ? 1 : 0;
				if( ( !nCnt && ( memcmp( &pBuf[lHead], &wComment[0], sizeof( WCHAR ) ) == 0 ) ) ||
					( nCnt && bComment ) ){
					///ｺﾒﾝﾄ行であるため,ﾌﾗｸﾞをONする
					nCnt++;
					bComment = TRUE;
					continue;
				}
				///ｺﾒﾝﾄ行でなかったので読み出し終了
				break;
			}
		///ﾊﾞｯﾌｧﾌﾙでない場合
		}else{
			///1行読めた
			///ｺﾒﾝﾄ行であった場合,次の行を読み出す
			lHead = ( pBuf[0] == 0x000A ) ? 1 : 0;
			if( ( !nCnt && ( memcmp( &pBuf[lHead], &wComment[0], sizeof( WCHAR ) ) == 0 ) ) ||
				( nCnt && bComment ) ){
				///次の行を読み出すためﾌﾗｸﾞをﾘｾｯﾄする
				nCnt = 0;
				bComment = FALSE;
				continue;
			}
			///ｺﾒﾝﾄ行でなかったので読み出し終了
			break;
		}
	}

	///後始末
	if( cBuf ){
		free( cBuf );
		cBuf = NULL;
	}

	return nRet;

}

//////////////////////////////////////////////////////////////////////////////
/**
* データログ用の横軸が時間のＣＳＶファイルを読み出す(NSV6で追加)\n
*
* @param void *pHandle \n
*			I:ハンドル \n
* @param FILE *fp
*			I:ファイルポインタ \n
* @param PPANEL_DLOG_ITEM pItem \n
*			I:データログ設定情報(NSD設定) \n
* @param PPANEL_DLOG_ITEM_RUN pItemR \n
*			I:データログ設定情報(RUN専用設定) \n
* @param DLOG_CSV *pDlog_Csv
*			O:CSVから読み出した情報の保存領域
* @param int nCode \n
*			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
*
* @return	long :	1  = 正常終了\n
*					-1 = パラメータ異常\n
*					-2 = メモリ不足
*					-3 = ファイルアクセス異常
*
* @see	TrendLocadCsv
* @note		2004-04-12	オフセット形式保存対応
*/
static long TrendLoadCsvHTime(
	void					*pHandle,
	FILE					*fp,
	PPANEL_DLOG_ITEM		pItem,
	PPANEL_DLOG_ITEM_RUN	pItemR,
	DLOG_CSV				*pDlog_Csv,
	int						nCode )
{
	char	cBuf[4096];		/* MultiByteCodeの読出しバッファ */
	char	cCheck[256];	/* 機能チェック用 */
	WCHAR	wBuf[4096];		/* Unicodeの読出しバッファ */
	WCHAR	wWord[256];		/* CSV１文字列分の取得領域 */
	long	lHead;			/* 文字列バッファのCSVデータ取り出し先頭位置 */
	long	lTimeCnt;		/* CSV内の時間情報のデータ数 */
	long	lNext;			/* 文字列バッファの残文字数  */
	BOOL	bNext;			/* 文字列読み込み途中フラグ */
	BOOL	bFirst;			/* データ読出し開始フラグ */
	int		i,j;			/* カウンタ */
	int		nRet;			/* 戻り値   */
	int		nResult;		/* 読出し結果 */
	long	lLen;			/* 長さ */

// 2004-04-12	オフセット形式保存
	BOOL bOffset = FALSE;
	char cOff[256];
	WCHAR wOff[256];
	time_t tmOffsetTime = 0;
	WORD nOffsetTick = 0;

	/* パラメータチェック */
	if( (pHandle==NULL) || (fp==NULL) || (pItem==NULL) ||
		(pItemR==NULL)  || (pDlog_Csv==NULL) ){
		return -1;
	}

	/* データ数より必要な時間領域を確保する */
	pDlog_Csv->pSaveTime = (time_t *)calloc( pItem->lDispCnt, sizeof(time_t) );
	if( pDlog_Csv->pSaveTime == NULL ){
		nRet = -2;
		goto ErrorExit;
	}
	pDlog_Csv->pSaveTick = (short *)calloc( pItem->lDispCnt, sizeof(short) );
	if( pDlog_Csv->pSaveTick == NULL ){
		nRet = -2;
		goto ErrorExit;
	}
	/* 時間毎のデータ種別領域を確保する */
	pDlog_Csv->pcType = (char *)calloc( pItem->lDispCnt, sizeof(char) );
	if( pDlog_Csv->pcType == NULL ){
		nRet = -2;
		goto ErrorExit;
	}

	/* アドレス別のログ保存データ領域を確保する */
	for( i=0 ; i<pItem->nNum ; i++ ){
		long	lDataSize;
		if( pItem->data[i].nDataFormat == 4 ){ lDataSize = sizeof(double); }
		else								 { lDataSize = sizeof(long); }
		pDlog_Csv->pData[i] = calloc( pItem->lDispCnt, lDataSize );
		if( pDlog_Csv->pData[i] == NULL ){
			nRet = -2;
			goto ErrorExit;
		}
	}

/*===========================================================================*/
/* INC3対応項目: */
	/* １データを取り出して保存形式をチェックする */
	/*   1)現在の設定と異なっていた場合は読出し不要？ */
	/*   2)CSVフォーマット形式について検討が必要      */
	/*   3)Save側の処理もフォーマットに従い変更が必要 */
/*
	nResult=0;
	if(nCode){	//ユニコード
		if(fgetws(wBuf,sizeof(wBuf)/sizeof(WCHAR),fp) == NULL){
			nResult = -1;
		}
	}else{
		if(fgets(cBuf,sizeof(cBuf),fp) == NULL){
			nResult = -1;
		}
		MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
	}
	if(nResult == -1){
		nRet = -3;
		goto ErrorExit;
	}else
		if(GetOneWordW(wBuf,&lHead,wWord)){
			WideCharToMultiByte(0, 0, wWord, -1, cCheck, sizeof(cBuffer), NULL, NULL);
			if( strcmp( cCheck, "OFFSET" ) == 0 ){
				pDlog_Csv->nDataType = DLOG_CSV_OFFSET;
				continue;
			}else if ( strcmp( cCheck, "NORMAL" ) == 0 ){
				pDlog_Csv->nDataType = DLOG_CSV_NORMAL;
				continue;
			}else{
				lHead = 0
			}
		}
	}
*/
/*===========================================================================*/

// 2004-04-12	オフセット形式保存
	// 2行目を読んでみて、OFFSETが書かれていたらオフセット形式で読み出す
	// 1行目読み出し
	bFirst = TRUE;
	while(1){
		if( bFirst ){
			/* ﾌｧｲﾙの先頭に｢#｣でｺﾒﾝﾄが書かれている場合は読み飛ばす */
			if( TrendLoadFirstLine( wBuf, sizeof( wBuf ) / sizeof( WCHAR ), nCode, fp ) < 0 ){
				nRet = -3;
				goto ErrorExit;
			}
			bFirst = FALSE;
		}else{
			if(nCode){
				fgetws(wBuf, sizeof(wBuf) / sizeof(WCHAR), fp);
			}else{
				fgets(cBuf, sizeof(cBuf), fp);
				MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
			}
		}
		lLen = wcslen( wBuf );
		if( lLen == (sizeof(wBuf)/sizeof(WCHAR) - 1) ){
			if( wBuf[lLen-1] == 0x000D ){
				break;
			}
		}else{
			break;
		}
	}
	// 2行目読み出し
	if(nCode){
		fgetws(wBuf, sizeof(wBuf) / sizeof(WCHAR), fp);
	}else{
		fgets(cBuf, sizeof(cBuf), fp);
		MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
	}
#ifdef _LINUX
	strcpy(cOff, "OFFSET");
	MultiByteToWideChar(0, 0, cOff, -1, wOff, sizeof(wOff)/sizeof(wOff[0]));
#else
#ifdef _UNICODE
	wcscpy(wOff, _T("OFFSET"));
#else
	strcpy(cOff, "OFFSET");
	MultiByteToWideChar(0, 0, cOff, -1, wOff, sizeof(wOff)/sizeof(wOff[0]));
#endif
#endif
	// 1つめのアイテムを取得して「OFFSET」か判定する
	// 改行コードチェック
	if ( wBuf[0] == 0x000A ){
		lHead = 1;
	}else{
		lHead = 0;
	}
	GetOneWordW(wBuf, (int*)&lHead,wWord);
	if(wcscmp(wWord, wOff) == 0){
		bOffset = TRUE;
		// 2つめのアイテムを取得してオフセット時間を取得する
		GetOneWordW(wBuf,(int*)&lHead,wWord);
		nRet = SetValue(wWord, DLOG_TYPE_TIME_D, 0, &tmOffsetTime, &nOffsetTick);
		if( nRet < 0 ){
			nRet = -1;
			goto ErrorExit;
		}
	}
	// ファイルポインタの位置を元に戻す
	if(nCode){
#ifdef _LINUX
		fgetws_seek(fp, 2L, SEEK_SET, 1);
#else
		fseek(fp, 2L, SEEK_SET);
#endif
	}else{
		fseek(fp, 0L, SEEK_SET);
	}

	/* 先頭行読出し、判断処理 */
	lTimeCnt = 0;
	lHead    = 0;
	lNext    = 0;
	bNext    = FALSE;
	bFirst   = TRUE;
	nResult = 0;
	while(1){
		/* 先頭行を読み出す */
		if( bFirst ){
			/* ﾌｧｲﾙの先頭に｢#｣でｺﾒﾝﾄが書かれている場合は読み飛ばす */
			if( TrendLoadFirstLine( wBuf, sizeof( wBuf ) / sizeof( WCHAR ), nCode, fp ) < 0 ){
				nResult = -1;
			}

// 2004-06-03	6125 200点しか読み出せない件修正
			if(nCode == 0){	// マルチバイト
				WideCharToMultiByte(0, 0, wBuf, -1, cBuf, sizeof(cBuf), NULL, NULL);
			}

		}else{
			if(nCode){	//ユニコード
				if(fgetws(&wBuf[lNext],sizeof(wBuf)/sizeof(WCHAR)-lNext,fp) == NULL){
					nResult = -1;
				}
			}
			else{
				if(fgets(&cBuf[lNext],sizeof(cBuf)-lNext,fp) == NULL){
					nResult = -1;
				}
				MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
			}
		}
		if(nResult == -1){
			if(ferror(fp) != 0){	//エラー有り
				nRet = -3;
				goto ErrorExit;
			}
			break;	//ファイルの終端
		}

		/* 読み込みが１行の途中かどうかチェックする */
		/* 文字バッファが埋まっていて、最後の文字が改行コードでなければ途中 */
		lLen = wcslen( wBuf );
		if( lLen == (sizeof(wBuf)/sizeof(WCHAR) - 1) ){
			if( wBuf[lLen-1] == 0x000D ){
				bNext = FALSE;
			}else{
				bNext = TRUE;
			}
		}else{
			bNext = FALSE;
		}

		/* ログデータのグループ番号を取得する */
		if ( wBuf[0] == 0x000A ){
			lHead = 1;
		}else{
			lHead = 0;
		}
		if( bFirst ){
			GetOneWordW(wBuf,(int*)&lHead,wWord);			/* グループ番号は無視 */
			bFirst = FALSE;
		}
		/* ログデータの時間情報を取得する */
		while( lTimeCnt < pItem->lDispCnt ){	/* ログ点数分ループ   */
			/* １行の途中で残りが64文字以下になったら次を読み込む */
			if( bNext ){
				lNext = wcslen( &wBuf[lHead] );
				if( lNext <= 32 ){
					memmove( wBuf, &wBuf[lHead], (lNext+1)*sizeof(WCHAR) );
					memmove( cBuf, &cBuf[lHead], lNext+1 );
					break;
				}
			}

			/* １データを取り出して文字列→時間変換を行う */
/*===========================================================================*/
/* INC3対応項目 */
			/* OFFSET設定かどうかを判断して時間情報のタイプを変更する */
/*===========================================================================*/
			if(GetOneWordW(wBuf,(int*)&lHead,wWord)){
				if( wWord[0] == 0x00 ){ break; }

// 2004-04-12	オフセット形式保存
				if(bOffset == TRUE){
					nRet = SetValue( wWord, DLOG_TYPE_TIME_T, lTimeCnt, 
										pDlog_Csv->pSaveTime, pDlog_Csv->pSaveTick, tmOffsetTime, nOffsetTick );
				}else{
					nRet = SetValue( wWord, DLOG_TYPE_TIME_D, lTimeCnt, 
										pDlog_Csv->pSaveTime, pDlog_Csv->pSaveTick);
				}

				if( nRet < 0 ){
					nRet = -1;
					goto ErrorExit;
				}
			}else{
				break;
			}
			lTimeCnt++;
		}
		/* １行分の処理が完了したら終了 */
		if( bNext==FALSE ){
			break;
		}
	}

// 2004-04-12	オフセット形式保存対応
	// オフセット行読み飛ばし
	if(bOffset == TRUE){
		if(nCode){	//ユニコード
			if(fgetws(&wBuf[lNext],sizeof(wBuf)/sizeof(WCHAR)-lNext,fp) == NULL){
				nResult = -1;
			}
	    }else{
			if(fgets(&cBuf[lNext],sizeof(cBuf)-lNext,fp) == NULL){
				nResult = -1;
			}
			MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
		}
	}

	/* アドレス別のログ保存データを取得する */
	lNext    = 0;
	bNext    = FALSE;
	bFirst   = TRUE;
	j=0;
	for( i=0 ; i<pItem->nNum ; ){
		/* １行読み出す */
		if(nCode){	//ユニコード
			if(fgetws(&wBuf[lNext],sizeof(wBuf)/sizeof(WCHAR)-lNext,fp) == NULL){
				nResult = -1;
			}
	    }
		else{
			if(fgets(&cBuf[lNext],sizeof(cBuf)-lNext,fp) == NULL){
				nResult = -1;
			}
			MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
		}
		if(nResult == -1){
			if(ferror(fp) != 0){	//エラー有り
				nRet = -3;
				goto ErrorExit;
			}
			break;	//ファイルの終端
		}

		/* 読み込みが１行の途中かどうかチェックする */
		/* 文字バッファが埋まっていて、最後の文字が改行コードでなければ途中 */
		lLen = wcslen( wBuf );
		if( lLen == (sizeof(wBuf)/sizeof(WCHAR) - 1) ){
			if( wBuf[lLen-1] == 0x000D ){
				bFirst = TRUE;
				bNext = FALSE;
				lNext = 0;
			}else{
				bNext = TRUE;
			}
		}else{
			bFirst = TRUE;
			bNext = FALSE;
			lNext = 0;
		}

		// 改行コードチェック
		if ( wBuf[0] == 0x000A ){
			lHead = 1;
		}else{
			lHead = 0;
		}

		/* ログデータの時間情報を取得する */
		if( bFirst ){
			if( wBuf[0] == 0x0a ){ lHead = 1; }
			GetOneWordW(wBuf,(int*)&lHead,wWord);			/* グループ番号は無視 */
			bFirst = FALSE;
		}
		while( j < lTimeCnt ){	/* 点数分ループ   */
			/* １行の途中で残りが32文字以下になったら次を読み込む */
			if( bNext ){
				lNext = wcslen( &wBuf[lHead] );
				if( lNext <= 32 ){
					memmove( wBuf, &wBuf[lHead], lNext+1 );
					memmove( cBuf, &cBuf[lHead], lNext+1 );
					break;
				}
			}

			/* １データを取り出して文字列→数値変換を行う */
			if(GetOneWordW(wBuf,(int*)&lHead,wWord)){
				nRet = SetValue( wWord, pItem->data[i].nDataFormat, j, 
									pDlog_Csv->pData[i], NULL );
				if( nRet == 0 ){
					pDlog_Csv->pcType[j] = 1;
				}else if( nRet < 0 ){
					nRet = -1;
					goto ErrorExit;
				}
			}else{
				break;
			}
			j++;
		}
		/* １行分の処理が完了したら終了 */
		if( bNext==FALSE ){
			i++;
			j=0;
		}
	}

	pDlog_Csv->lLogCnt = lTimeCnt;

	return 1;

	//---異常処理--------------------------------------------------------------
ErrorExit:
	if( pDlog_Csv->pSaveTime ){
		free( pDlog_Csv->pSaveTime );
		pDlog_Csv->pSaveTime = NULL;
	}
	if( pDlog_Csv->pSaveTick ){
		free( pDlog_Csv->pSaveTick );
		pDlog_Csv->pSaveTick = NULL;
	}
	if( pDlog_Csv->pcType ){
		free( pDlog_Csv->pcType );
		pDlog_Csv->pcType = NULL;
	}
	for( i=0 ; i<pItem->nNum ; i++ ){
		if( pDlog_Csv->pData[i] ){
			free( pDlog_Csv->pData[i] );
			pDlog_Csv->pData[i] = NULL;
		}
	}

	/* 読出したデータ数を保存 */
	pDlog_Csv->lLogCnt = 0;
	
	return( nRet );
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログ用の横軸がアドレスのＣＳＶファイルを読み出す(NSV6で追加)\n
*
* @param void *pHandle \n
*			I:ハンドル \n
* @param FILE *fp
*			I:ファイルポインタ \n
* @param PPANEL_DLOG_ITEM pItem \n
*			I:データログ設定情報(NSD設定) \n
* @param PPANEL_DLOG_ITEM_RUN pItemR \n
*			I:データログ設定情報(RUN専用設定) \n
* @param DLOG_CSV *pDlog_Csv
*			O:CSVから読み出した情報の保存領域
* @param int nCode \n
*			I:ユニコード保存(=1)/マルチバイト保存フラグ(=1) \n
*
* @return	long :	1  = 正常終了\n
*					-1 = パラメータ異常\n
*					-2 = メモリ不足\n
*					-3 = ファイルアクセス異常
*
* @see	TrendLocadCsv
*/
static long TrendLoadCsvHAddr(
	void					*pHandle,
	FILE					*fp,
	PPANEL_DLOG_ITEM		pItem,
	PPANEL_DLOG_ITEM_RUN	pItemR,
	DLOG_CSV				*pDlog_Csv,
	int						nCode )
{
	char	cBuf[4096];		/* MultiByteCodeの読出しバッファ */
	WCHAR	wBuf[4096];		/* Unicodeの読出しバッファ */
	WCHAR	wWord[256];		/* CSV１文字列分の取得領域 */
	long	lHead;			/* 文字列バッファのCSVデータ取り出し先頭位置 */
	BOOL	bFirst;			/* データ読出し開始フラグ */
	int		i,j;			/* カウンタ */
	int		nRet;			/* 戻り値   */
	int		nResult;		/* 読出し結果 */
	long	lLen;			/* 長さ */

// 2004-04-12	オフセット形式保存
	BOOL bOffset = FALSE;
	char cOff[256];
	WCHAR wOff[256];
	time_t tmOffsetTime = 0;
	WORD nOffsetTick = 0;

	/* パラメータチェック */
	if( (pHandle==NULL) || (fp==NULL) || (pItem==NULL) ||
		(pItemR==NULL)  || (pDlog_Csv==NULL) ){
		return -1;
	}

	/* データ数より必要な領域を確保する */
	pDlog_Csv->pSaveTime = (time_t *)calloc( pItem->lDispCnt, sizeof(time_t) );
	if( pDlog_Csv->pSaveTime == NULL ){
		nRet = -2;
		goto ErrorExit;
	}
	if( pItem->lInterval % 10 ){
		pDlog_Csv->pSaveTick = (short *)calloc( pItem->lDispCnt, sizeof(short) );
		if( pDlog_Csv->pSaveTick == NULL ){
			nRet = -2;
			goto ErrorExit;
		}
	}
	/* 時間毎のデータ種別領域を確保する */
	pDlog_Csv->pcType = (char *)calloc( pItem->lDispCnt, sizeof(char) );
	if( pDlog_Csv->pcType == NULL ){
		nRet = -2;
		goto ErrorExit;
	}

	/* アドレス別のログ保存データ領域を確保する */
	for( i=0 ; i<pItem->nNum ; i++ ){
		long	lDataSize;
		if( pItem->data[i].nDataFormat == 4 ){ lDataSize = sizeof(double); }
		else								 { lDataSize = sizeof(long); }
		pDlog_Csv->pData[i] = calloc( pItem->lDispCnt, lDataSize );
		if( pDlog_Csv->pData[i] == NULL ){
			nRet = -2;
			goto ErrorExit;
		}
	}

/*===========================================================================*/
/* INC3対応項目: */
	/* １データを取り出して保存形式をチェックする */
	/*   1)現在の設定と異なっていた場合は読出し不要？ */
	/*   2)CSVフォーマット形式について検討が必要      */
	/*   3)Save側の処理もフォーマットに従い変更が必要 */
/*
	if(GetOneWordW(wBuf,&lHead,wWord)){
		WideCharToMultiByte(0, 0, wWord, -1, cCheck, sizeof(cBuffer), NULL, NULL);
		if( strcmp( cCheck, "OFFSET" ) == 0 ){
			pDlog_Csv->nDataType = DLOG_CSV_OFFSET;
			continue;
		}else if ( strcmp( cCheck, "NORMAL" ) == 0 ){
			pDlog_Csv->nDataType = DLOG_CSV_NORMAL;
			continue;
		}else{
			lHead = 0
		}
	}
*/
/*===========================================================================*/

// 2004-04-12	オフセット形式保存
	// 2行目を読んでみて、OFFSETが書かれていたらオフセット形式で読み出す
	// 1行目読み出し
	bFirst = TRUE;
	while(1){
		if( bFirst ){
			/* ﾌｧｲﾙの先頭に｢#｣でｺﾒﾝﾄが書かれている場合は読み飛ばす */
			if( TrendLoadFirstLine( wBuf, sizeof( wBuf ) / sizeof( WCHAR ), nCode, fp ) < 0 ){
				nRet = -3;
				goto ErrorExit;
			}			
			bFirst = FALSE;
		}else{
			if(nCode){
				fgetws(wBuf, sizeof(wBuf) / sizeof(WCHAR), fp);
			}else{
				fgets(cBuf, sizeof(cBuf), fp);
				MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
			}
		}
		lLen = wcslen( wBuf );
		if( lLen == (sizeof(wBuf)/sizeof(WCHAR) - 1) ){
			if( wBuf[lLen-1] == 0x000D ){
				break;
			}
		}else{
			break;
		}
	}
	// 2行目読み出し
	if(nCode){
		fgetws(wBuf, sizeof(wBuf) / sizeof(WCHAR), fp);
	}else{
		fgets(cBuf, sizeof(cBuf), fp);
		MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
	}
#ifdef _LINUX
	strcpy(cOff, "OFFSET");
	MultiByteToWideChar(0, 0, cOff, -1, wOff, sizeof(wOff)/sizeof(wOff[0]));
#else
#ifdef _UNICODE
	wcscpy(wOff, _T("OFFSET"));
#else
	strcpy(cOff, "OFFSET");
	MultiByteToWideChar(0, 0, cOff, -1, wOff, sizeof(wOff)/sizeof(wOff[0]));
#endif
#endif
	// 1つめのアイテムを取得して「OFFSET」か判定する
	// 改行コードチェック
	if ( wBuf[0] == 0x000A ){
		lHead = 1;
	}else{
		lHead = 0;
	}
	GetOneWordW(wBuf,(int*)&lHead,wWord);
	if(wcscmp(wWord, wOff) == 0){
		bOffset = TRUE;
		// 2つめのアイテムを取得してオフセット時間を取得する
		GetOneWordW(wBuf,(int*)&lHead,wWord);
		nRet = SetValue(wWord, DLOG_TYPE_TIME_D, 0, &tmOffsetTime, &nOffsetTick);
		if( nRet < 0 ){
			nRet = -1;
			goto ErrorExit;
		}
	}
	// ファイルポインタの位置を元に戻す
	if(nCode){
#ifdef _LINUX
		fgetws_seek(fp, 2L, SEEK_SET, 1);
#else
		fseek(fp, 2L, SEEK_SET);
#endif
	}else{
		fseek(fp, 0L, SEEK_SET);
	}

	/* 先頭行（アドレスの行）を読み飛ばす */
	/* ﾌｧｲﾙの先頭に｢#｣でｺﾒﾝﾄが書かれている場合は読み飛ばす */
	if( TrendLoadFirstLine( wBuf, sizeof( wBuf ) / sizeof( WCHAR ), nCode, fp ) < 0 ){
		nRet = -3;
		goto ErrorExit;
	}

// 2004-04-12	オフセット形式保存対応
	// オフセット行読み飛ばし
	nResult = 0;
	if(bOffset){
		if(nCode){	//ユニコード
			if(fgetws(wBuf,sizeof(wBuf)/sizeof(WCHAR),fp) == NULL){
				nResult = -1;
			}
		}else{		// マルチバイトコード→読み出したらユニコードに変換する
			if(fgets(cBuf,sizeof(cBuf),fp) == NULL){
				nResult = -1;
			}
			MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
		}
		if(nResult == -1){
			nRet = -3;
			goto ErrorExit;
		}
	}

	/* 時間毎の各アドレスデータを順番に読み出す */
	for( j=0 ; j < pItem->lDispCnt ; j++ ){	/* ログ点数分ループ   */
		/* １行読み出す */
		if(nCode){	//ユニコード
			if(fgetws(wBuf,sizeof(wBuf)/sizeof(WCHAR),fp) == NULL){
				nResult = -1;
			}
		}else{		// マルチバイトコード→読み出したらユニコードに変換する
			if(fgets(cBuf,sizeof(cBuf),fp) == NULL){
				nResult = -1;
			}
			MultiByteToWideChar(0,0,cBuf,-1,wBuf,sizeof(wBuf)/sizeof(wBuf[0]));
		}
		if(nResult == -1){
			if(ferror(fp) != 0){	//エラー有り
				nRet = -3;
				goto ErrorExit;
			}
			break;	//ファイルの終端
		}

		// 改行コードチェック >>
		if ( wBuf[0] == 0x000A ){
			if( wBuf[1] == 0x0000 ){ break; }
			lHead = 1;
		}else{
			lHead = 0;
		}

		/* １データを取り出して文字列→時間変換を行う */
		if(GetOneWordW(wBuf,(int*)&lHead,wWord)){
//@@@
//char cwk[64];
//WideCharToMultiByte(0, 0, (WCHAR*)wWord, -1, cwk, sizeof(cwk), NULL, NULL);
//printf( "Time [%s] [wBuf[0]=%X] [nNum=%d]\n", cwk, wBuf[0], pItem->nNum );
// 2004-04-12	オフセット形式保存
			if(bOffset == TRUE){
				SetValue( wWord, DLOG_TYPE_TIME_T, j, pDlog_Csv->pSaveTime, pDlog_Csv->pSaveTick, tmOffsetTime, nOffsetTick );
			}else{
				SetValue( wWord, DLOG_TYPE_TIME_D, j, pDlog_Csv->pSaveTime, pDlog_Csv->pSaveTick );
			}
		}

		for( i=0 ; i<pItem->nNum ; i++ ){	/* 点数分ループ   */
			/* １データを取り出して文字列→数値変換を行う */
			if(GetOneWordW(wBuf,(int*)&lHead,wWord)){
				nRet = SetValue( wWord, pItem->data[i].nDataFormat, j, 
									pDlog_Csv->pData[i], NULL );
				if( nRet == 0 ){
					pDlog_Csv->pcType[j] = 1;
				}else if( nRet < 0 ){
					nRet = -3;
					goto ErrorExit;
				}
			}else{
				break;
			}
		}
	}

	/* 読出したデータ数を保存 */
	pDlog_Csv->lLogCnt = j;
	return 1;

	//---異常処理--------------------------------------------------------------
ErrorExit:
	if( pDlog_Csv->pSaveTime ){
		free( pDlog_Csv->pSaveTime );
		pDlog_Csv->pSaveTime = NULL;
	}
	if( pDlog_Csv->pSaveTick ){
		free( pDlog_Csv->pSaveTick );
		pDlog_Csv->pSaveTick = NULL;
	}
	if( pDlog_Csv->pcType ){
		free( pDlog_Csv->pcType );
		pDlog_Csv->pcType = NULL;
	}
	for( i=0 ; i<pItem->nNum ; i++ ){
		if( pDlog_Csv->pData[i] ){
			free( pDlog_Csv->pData[i] );
			pDlog_Csv->pData[i] = NULL;
		}
	}
	pDlog_Csv->lLogCnt = 0;
	
	return( nRet );
}

//////////////////////////////////////////////////////////////////////////////
/**
* ファイル名をデータログの履歴ファイルの判断ように分割する\n
* (NSV6で追加)
* @param char *pReadFile \n
*			I:フォルダから読み出したファイル名 \n
* @param char *pName \n
*			I:ファイル名 \n
* @param char *pExt \n
*			I:拡張子名 \n
* @param short *pnNo \n
*			I:追い番 \n
* @param short nNumLen \n
* 			I:追い番桁数 \n
*
* @return	BOOL :	TRUE  = データログファイル\n
*					FALSE = データログファイル以外\n
*
* @see SerchLogList
* @note		2004-06-02	追い番桁数を指定できるように変更 \n
*/
static BOOL GetLogFile(
	char	*pReadFile,
	char	*pName,
	char	*pExt,
	short	*pnNo,
	short	nNumLen )
{
	int		nLen;
	int		i;
	char	cTemp[MAX_PATH];	/* ファイル名のワーク領域 */

	/* パラメータチェック */
	if( (pReadFile==NULL) || (pName==NULL) || (pExt==NULL) || (pnNo==NULL) ){
		return(FALSE);
	}

	strcpy( cTemp, pReadFile );
	nLen = strlen( cTemp );
	if ( nLen < 8 ){
		return( FALSE );
	}
	for( i=0 ; i<nLen ; i++ ){ cTemp[i] = toupper(cTemp[i]); }

	/* 拡張子取り出し処理 */
	for( i=nLen-2 ; i>0 ; i-- ){
		if( cTemp[i] == '.' ){
			break;
		}
	}
	/* 拡張子有無判断･･･あれば取り出し */
	if( i==0 ){
		return( FALSE );
	} else {
		strcpy( pExt, &cTemp[i+1] );
	}

	/* 追い番取り出し */
	cTemp[i] = 0x00;
	nLen = strlen( cTemp );
	for( i=nLen-nNumLen ; i<nLen ; i++ ){
		if( (cTemp[i]<'0') || cTemp[i]>'9' ){
			break;
		}
	}
	/* 数字のみか判断・・・数字のみなら数値に変換 */
	if( i!=nLen ){
		return( FALSE );
	} else {
		*pnNo = atoi( &cTemp[i-nNumLen] );
	}

	/* 追い番を抜いたファイル名取り出し */
	cTemp[i-nNumLen] = 0x00;
	strcpy( pName, cTemp );

	return( TRUE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* 指定されたグループ番号のＣＳＶファイルを検索しリスト化する\n
* 検索先は/at0/Log/Trend以下のグループ毎のフォルダとする\n
* (NSV6で追加)
*
* @param short sFirst \n
*      		I:起動オプション(1=最初の処理、2=終了処理、他=ﾃﾞｨﾚｸﾄﾘｵｰﾌﾟﾝ済みの処理) \n
* @param char *pSerchDir \n
* 			I:検索対象フォルダ名 \n
* @param char *pSerchFile \n
* 			I:検索対象ファイル名 \n
* @param char *pFindFile \n
* 			I:検索結果ファイル名 \n
* @param short nNumLen \n
* 			I:追い番桁数 \n
*
* @return	long :	1  = ファイルを見つけた\n
*					0  = 検索終了\n
*					-1 = ディレクトリオープン失敗
*					-2 = ディレクトリポインタ無し
*
* @see TrendLocadCsv
* @note		2004-06-02	追い番桁数を指定できるように変更 \n
*/
static int SerchLogList(
	short		sFirst,
	char		*pSerchDir,
	char		*pSerchFile,
	char		*pFindFile,
	short		nNumLen )
{
	static	DIR		*dirp=NULL;			// ディレクトリポインタ
	//struct	direct	*d;					// 検索結果ポインタ
	struct	dirent	*d;					// 検索結果ポインタ			//[NSV3 Porting] dirent
	char			cFile[MAX_PATH];	// 検索用拡張子
	char			cExt[MAX_PATH];		// 取得名したファイルの拡張子
	short			nNo;				// ワーク文字列
	BOOL			bRet;				// 戻り値
	char			cPath[MAX_PATH];	// ファイル読み出し元のパス

// 2004-05-28	dirpをクリアする方法を作成
	if(sFirst == 2){
		if( dirp != NULL ){
			closedir(dirp);		// ディレクトリを閉じる
		}
		dirp = NULL;			// dirpをNULLにしておく
		return(RET_DIR_END);
	}

	/* パラメータチェック */
	if( (pSerchDir==NULL) || (pSerchFile==NULL) || (pFindFile==NULL) ){
		return(RET_DIR_END);
	}

	if ( sFirst == 1 ) {
		/* ファイルオープン未のはず･･･dirpがNULL以外なら異常 */
		if (dirp != NULL) {
			return(RET_DIR_ERROR);
		}

		/* ﾌｫﾙﾀﾞ分割対応 */
		//==============================================================
		//  [NSV3 Porting] : USB support
		//==============================================================
#ifdef _LINUX								// NSV3 Porting: USB support
		if(IsUSBDestination("DataLog")){
			if (!access("/uat0", 0)){
				sprintf( cPath, TEXT("%s/%s/%s"), MAKE_TREND_PATH_USB, TREND_FDIR_V6, pSerchDir);
			}
		}
		else
#endif
			sprintf( cPath, TEXT("%s/%s/%s"), MAKE_TREND_PATH_SH4W, TREND_FDIR_V6, pSerchDir);

		dirp = opendir( cPath );
		if (dirp == NULL) {					// ディレクトリがオープンできていない
			return(RET_DIR_ERROR);
		}
	} else {
		/* ファイルオープン済みのはず･･･dirpがNULLなら異常 */
		if (dirp == NULL) {
			return(RET_DIR_NOTOPEN);
		}
	}

	while (d = readdir(dirp)) {
		/* 読み出したファイル名の拡張子を取得する */
		bRet = GetLogFile( d->d_name, cFile, cExt, &nNo, nNumLen );
		if (bRet == FALSE) {
			continue;
		}

		//===============================================================
		//[NSV3 Porting]:: case sensitive implimentation for Linux
		//===============================================================
		/* 取得した拡張子を検索用と比較する */
		if ( (stricmp("CSV", cExt) == 0) &&					//[NSV3 Porting]: for case-insensitive comparison
			 (stricmp(pSerchFile, cFile) == 0) ){			//[NSV3 Porting]: for case-insensitive comparison
			strcpy( pFindFile, d->d_name );
			return( RET_DIR_FIND );			// ファイル発見!
		}
	}

	/* 最後まで検索したのでディレクトリを閉じる */
#ifdef _LINUX

#else //_LINUX
	closedir(dirp);			// ディレクトリを閉じる
#endif //_LINUX
	dirp = NULL;			// dirpをNULLにしておく
	return(RET_DIR_END);	// このディレクトリの検索終了
}

int compare_string( const void *arg1, const void *arg2 );
//////////////////////////////////////////////////////////////////////////////
/**
* ポップアップのソートで使用するqsort関数のソート処理関数です。 \n
* ファイル名比較なおで大文字／小文字を区別しない
* (NSV6で追加)
* @param		const void *arg1 \n
*				I:比較対象1 \n
* @param		const void *arg2 \n
*				I:比較対象2 \n
* @return		int \n
*				-1:比較対象1が比較対象2より大きい \n
*				 0:比較対象1と比較対象2は一致 \n
*				 1:比較対象1が比較対象2より小さい \n
* @see			IPSSSelectLogList \
* @note			2004-04-07	新規作成 \n
*/


static int compare_string( const void *arg1, const void *arg2 )
{
   /* 2つの文字列を最後まで比較します。 */
// 2004-05-27	ソートができてないのを修正
#ifdef _UNICODE
	return ( -1 * _tcsicmp( * ( WCHAR** ) arg1, * ( WCHAR** ) arg2 ) );
#else
	return ( -1 * stricmp( * ( char** ) arg1, * ( char** ) arg2 ) );
#endif
}


//////////////////////////////////////////////////////////////////////////////
/**
* ファイル名リストからポップアップメニューを表示する\n
* ポップアップメニューから選択されたファイル名を特定する\n
* (NSV6で追加)
*
* @param void *pHandle \n
*      		I:ハンドル \n
* @param short nType \n
* 			I:過去のみ表示する(0)か、重ねて表示する(1)かを示すフラグ \n
* @param rect *prIcont \n
* 			I:アイコン描画座標 \n
* @param WCHAR *pSerchFile \n
* 			I:検索対象ファイル名 \n
* @param WCHAR *pFindFile \n
* 			I:検索結果ファイル名 \n
*
* @return	long :	0～ = ポップアップメニュー選択位置\n
*					-1  = パラメータ異常\n
*					-2 = メモリ不足
*					-3 = ファイルアクセス異常
*
* @see TrendLocadCsv
* @note		2004-04-07	ポップアップのソート処理追加 \n
* @note		2004-06-02	基準値ファイルを選択リストに追加 \n
*/
int IPSSSelectLogList(
	void	*pHandle,
	short	nType,
	RECT	*prIcon,
	WCHAR	*pSerchFile,
	WCHAR	*pFindFile )
{
	LPTSTR	szItemList[MAX_TREND_NO+1];
	char	cSerchDir[MAX_PATH];
	char	cSerchFile[MAX_PATH];
	char	cFindFile[MAX_PATH];
	int		nLen;
	RECT	rectFrame;
	int		nSelect;
	int		i,j;
	short	sFirst = 1;
	int		nRet = 0;
	int		nMaxFile;
	struct	stat statFile;
	int		fh;

// 2004-06-01	データログの読み出しのポップアップ高速化
	char	cExtFuncBuf[MAX_PATH];

	/* パラメータチェック */
	if( (pHandle==NULL) || (prIcon==NULL) || (pSerchFile==NULL) || (pFindFile==NULL) ){
		return -1;
	}

	/* ポップアップメニュー文字列ポインタリストをクリアする */
	memset( szItemList, 0x00, sizeof(LPTSTR)*(MAX_TREND_NO+1) );

	/* 先頭の読出しデータクリア用文字列をセットする */
	szItemList[0] = (LPTSTR)calloc( STRING_MAX_CHAR, sizeof(WCHAR) );
	if( szItemList[0] ){
#ifdef _LINUX
		if( nType == 0 ){
			LoadString( 0, IDS_LOGLIST_LOGDISP, szItemList[0], STRING_MAX_CHAR );
		}else{
			LoadString( 0, IDS_LOGLIST_CLEAR, szItemList[0], STRING_MAX_CHAR );
		}
#else
		PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->pprgGlobal;
		if( nType == 0 ){
			PNLLoadStringGlobal( pprgGlobal, IDS_LOGLIST_LOGDISP, szItemList[0] );			
		}else{
			PNLLoadStringGlobal( pprgGlobal, IDS_LOGLIST_CLEAR, szItemList[0] );			
		}
#endif
	}else{
		nSelect = -2;
		goto EXIT;
	}


	/* 検索ﾌｧｲﾙ名をMultiByte化 */
	WideCharToMultiByte(0, 0, (WCHAR*)pSerchFile, -1, cSerchFile, sizeof(cSerchFile), NULL, NULL);
// 2004-06-01	データログの読み出しのポップアップ高速化
	memset(cExtFuncBuf, 0, sizeof(cExtFuncBuf));
	//===============================================================
	//[NSV3 Porting]:: USB support
	//===============================================================
#ifdef _LINUX						// NSV3 Porting: USB support
	if(IsUSBDestination("DataLog")){
		if (!access("/uat0", 0)){
			sprintf(cExtFuncBuf, "%s/%s/%s/", MAKE_TREND_PATH_USB, TREND_FDIR_V6, cSerchFile);
		}
	}
	else
#endif
		sprintf(cExtFuncBuf, "%s/%s/%s/", MAKE_TREND_PATH_SH4W, TREND_FDIR_V6, cSerchFile);

	/* CFから基準値ファイルを検索してリストを作成する */
	//===============================================================
	//[NSV3 Porting]:: Case sensitive file name
	//===============================================================
#ifndef _LINUX
	for( j=0 ; j<strlen(cSerchFile) ; j++ ){ cSerchFile[j] = toupper(cSerchFile[j]); }		//[NSV3 Porting]: uppercase convertion not required
#endif
	strcpy( cSerchDir, cSerchFile );
	nMaxFile = MAX_STDDATA_NO;
	for( j=1 ; j<=nMaxFile ; j++ ){
		nRet = SerchLogList( sFirst, cSerchDir, MAKE_TRENDSTD_FNAME, cFindFile, SZ_STDDATA_NO );
		sFirst = 0;
		if( nRet != RET_DIR_FIND ){
			break;
		}
		/* ファイルがあったら変換して保持する */
		nLen = strlen( cFindFile );
		nLen = nLen+DATE_LEN+1;
		szItemList[j] = (LPTSTR)calloc( nLen, sizeof(WCHAR) );
		if( szItemList[j] ){
			strcat( cFindFile, DATE_DUMMY );
			//==============================================================
			//  [NSV3 Porting] : Assertion error resolve
			//==============================================================
#ifdef UNICODE
			MultiByteToWideChar(0,0,cFindFile,-1,(WCHAR*)szItemList[j],nLen+1);				//[NSV3 Porting]: to resolve assertion
#else
			strcpy( (char *)szItemList[j], cFindFile );
#endif	// UNICODE
		}else{
			nSelect = -2;		/* alloc異常 */
			goto EXIT;
		}
	}
	SerchLogList( 2, cSerchDir, cSerchFile, cFindFile, 1 );		/* ﾌｫﾙﾀﾞを閉じる */

	/* 基準値ファイル名をソートする */
	if(j >= 3){
		qsort((void *)&szItemList[1], j - 1, sizeof(LPTSTR), compare_string);
	}

	/* CFからデータログのファイルを検索してリストを作成する */
	sFirst=1;
	nMaxFile = j + MAX_TREND_NO;
	for( i=j ; i<=nMaxFile ; i++ ){
		nRet = SerchLogList( sFirst, cSerchFile, cSerchFile, cFindFile, SZ_TREND_NO );
		sFirst = 0;
		if( nRet != RET_DIR_FIND ){
			break;
		}
		/* ファイルがあったら変換して保持する */
		nLen = strlen( cFindFile );
		nLen = nLen+DATE_LEN+1;
		szItemList[i] = (LPTSTR)calloc( nLen, sizeof(WCHAR) );
		if( szItemList[i] ){
			strcat( cFindFile, DATE_DUMMY );	/* DB6122:日時用空白領域設定 */
			//==============================================================
			//  [NSV3 Porting] : Assertion error resolved
			//==============================================================
#ifdef UNICODE
			MultiByteToWideChar(0,0,cFindFile,-1,(WCHAR*)szItemList[i],nLen+1);			//[NSV3 Porting]: t oresolve assertion
#else
			strcpy( (char *)szItemList[i], cFindFile );
#endif	// UNICODE
		}else{
			nSelect = -2;		/* alloc異常 */
			goto EXIT;
		}
	}

// 2004-05-28	dirpをクリアする方法を作成
	SerchLogList( 2, cSerchDir, cSerchFile, cFindFile, 3 );		/* ﾌｫﾙﾀﾞを閉じる */

	/* 保存ファイル名をソートする 2004-04-07 */
	if(i >= j+2){
		qsort((void *)&szItemList[j], (i - j), sizeof(LPTSTR), compare_string);
	}

	/* ポップアップメニューを表示する */
	memset( &rectFrame, 0x00, sizeof(rectFrame) );	/* DB6201:prIconの位置は絶対座標なのでﾌﾚｰﾑ考慮不要 */

// 2004-06-01	データログの読み出しのポップアップ高速化
//	nSelect = IPSSPopUpMenu(pHandle, i, 0, szItemList, prIcon, &rectFrame);
	nSelect = IPSSPopUpMenu(pHandle, i, 0, szItemList, prIcon, &rectFrame, 1, &cExtFuncBuf);

	if( nSelect > 0 ){
		nLen = _tcslen( szItemList[nSelect] );
		for( i=0 ; i<nLen ; i++ ){
			if( szItemList[nSelect][i] == 0x20 ){
				szItemList[nSelect][i] = 0x00;
				break;
			}
		}
#ifdef UNICODE
		wcscpy( pFindFile, szItemList[nSelect] );
#else
		MultiByteToWideChar(0,0,szItemList[nSelect],-1,(WCHAR*)pFindFile,MAX_PATH);
#endif
	}

	/* 終了処理：ポップアップメニューリストを開放する */
EXIT:
	for( i=0 ; i<=MAX_TREND_NO ; i++ ){
		if( szItemList[i] ){
			free( szItemList[i] );
		}
	}
	return nSelect;
}

/* NSV6 CSV再読み込み対策 2004.06.17 start */
//////////////////////////////////////////////////////////////////////////////
/**
* データログ用のＣＳＶファイルを読み出す(NSV6で追加)\n
* 読出し領域は本関数で確保するため、部品終了時には開放を行うことが必要\n
*
* @param void *pHandle \n
*      		I:ハンドル \n
* @param short nGroupNo
*      		I:グループ番号\n
* @param short nType \n
* 			I:過去のみ表示する(0)か、重ねて表示する(1)かを示すフラグ \n
* @param WCHAR *pPath \n
* 			I:CSVファイルのパス \n
* @param void *pCsv
*			O:CSVから読み出した情報の保存領域
*
* @return	long :	-1 = パラメータ異常\n
*					-2 = メモリ不足
*					-3 = ファイルアクセス異常
*
* @see	IPSSTrendDrawCsv
*/
long IPSSTrendLoad(
	void					*pHandle,
	short					nGroupNo,
	short					nType,
	WCHAR					*pPath,
	void					*pCsv )
{
	PPANEL_USER_DLL			pudData;				/* ハンドルの情報 */
	PPANEL_DLOG_RUN			pDlog;					/* データログ情報 */
	PPANEL_DLOG_ITEM		pItem;					/* グループ別のファイル設定 */
	PPANEL_DLOG_ITEM_RUN	pItemR;					/* グループ別の実行時設定   */
	DLOG_CSV				*pDlog_Csv;				/* CSV読出し情報  */
	FILE					*fp;					/* ファイルポインタ */
	char					cFindFile[MAX_PATH];	/* 選択ファイル名 */
	char					cwork[MAX_PATH];		/* ワークバッファ */

	int						nRet;					/* 戻り値 */
	time_t					tmOrg;
	int						i;

	/* パラメータチェック */
	if( (pHandle==NULL) || (pPath==NULL) || (pCsv==NULL) ){
		return -1;
	}


	pDlog_Csv = (DLOG_CSV *)pCsv;
	pDlog   = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/
	int nCode = pprgGlobal->getprojectdata()->pnlSystem.bCCode;		//文字コード
	int nCsvForm = pprgGlobal->getprojectdata()->pnlSystem.nCsvForm;//CSV保存形式
#else
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
	int nCode = pprgGlobal->pprjfileData->pnlSystem.bCCode;			//文字コード
	int nCsvForm = pprgGlobal->pprjfileData->pnlSystem.nCsvForm;	//CSV保存形式
#endif
	
	WideCharToMultiByte(0, 0, (WCHAR*)pPath, -1, cwork, sizeof(cwork), NULL, NULL);
	//==============================================================
	//  [NSV3 Porting] : USb support
	//==============================================================
#ifdef _LINUX
	// NSV3 Porting: USB support
	if(IsUSBDestination("DataLog")){
		if (!access("/uat0", 0)){
			sprintf( cFindFile, "%s/%s/%s", MAKE_TREND_PATH_USB,TREND_FDIR_V6,cwork );
		}
	}else
		sprintf( cFindFile, "%s/%s/%s", MAKE_TREND_PATH_SH4W,TREND_FDIR_V6,cwork );
	if(nCode){	//ユニコード
		fp = CF_open(cFindFile, _T("rb"));
	}else{		//マルチバイト
		fp = CF_open(cFindFile, _T("r"));
	}
#else
	TCHAR	szFindFile[MAX_PATH];	/* 選択ファイル名 */
  #ifdef UNICODE
	_stprintf(szFindFile, _T("%s\\%s\\%s"), IPSSGetProjectPath(pHandle),TREND_FDIR_V6,pPath);
  #else
	_stprintf(szFindFile, _T("%s\\%s\\%s"), IPSSGetProjectPath(pHandle),TREND_FDIR_V6,cwork);
  #endif
	if(nCode){	//ユニコード
		fp = _tfopen(szFindFile, _T("rb"));
	}else{		//マルチバイト
		fp = _tfopen(szFindFile, _T("r"));
	}
#endif
	if (fp == NULL) {
		return -3;
	}

	/* 設定された文字コードとファイルの文字コードが一致するかチェック */
	WORD wHeader = 0;
	BOOL bIdentical = FALSE;
	if(fread(&wHeader,sizeof(WORD),1,fp) != 1){
		if(ferror(fp) !=0 ){
			goto EXIT;
		}
		if(!nCode){
			bIdentical = TRUE;
		}
	}
	if(!bIdentical){
#ifdef CPU_BIGEND
		IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
		if((nCode && (wHeader == 0xfeff)) || (!nCode && (wHeader != 0xfeff))){
			bIdentical = TRUE;
		}
	}
	/* 設定された文字コードとファイルの文字コードが一致しない */
	if(!bIdentical){
		nRet = -3;
		goto EXIT;
	}

	/* ファイル読出し準備 */
	if(nCode){
		//fgetws()で使用するバッファを初期化する
#ifdef _LINUX
		fgetws_init();
#endif
	}else{
		fseek(fp,0,SEEK_SET);
	}

	/* ＣＳＶ情報の読出しを行う */
	//pItem  = &pDlog->pItem[nGroupNo];
	//pItemR = &pDlog->pItemR[nGroupNo];
	//===============================================================
	//[NSV3 Porting]:: Datalog Group number
	//===============================================================
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+nGroupNo;//[NSV3 Porting]
	pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+nGroupNo;//[NSV3 Porting]
	/* CSV用領域開放 */
	if ( pDlog_Csv->pcType ){
			free( (LPVOID)pDlog_Csv->pcType );
			pDlog_Csv->pcType = NULL;
	}
	if ( pDlog_Csv->pSaveTime ){
			free( (LPVOID)pDlog_Csv->pSaveTime );
			pDlog_Csv->pSaveTime = NULL;
	}
	if ( pDlog_Csv->pSaveTick ){
			free( (LPVOID)pDlog_Csv->pSaveTick );
			pDlog_Csv->pSaveTick = NULL;
	}
	for( i=0 ; i<DLOG_ADDRESS_MAX ; i++ ){
		if ( pDlog_Csv->pData[i] ){
			free( (LPVOID)pDlog_Csv->pData[i] );
			pDlog_Csv->pData[i] = NULL;
		}
	}
	if(nCsvForm){
		// 縦軸時間/横軸ｱﾄﾞﾚｽ(Ver5から追加した形式)
		nRet = TrendLoadCsvHAddr( pHandle, fp, pItem, pItemR, pDlog_Csv, nCode );
	}else{
		// 縦軸ｱﾄﾞﾚｽ/横軸時間(Ver4までの形式)
		nRet = TrendLoadCsvHTime( pHandle, fp, pItem, pItemR, pDlog_Csv, nCode );
	}
	if( nRet >= 0 ){
		if( nType == 0 ){	/* 過去を表示 */
			pDlog_Csv->nDataRead = CSV_MODE_TIME;
		}else{				/* 重ねて表示 */
			if(pItemR->lHead >= 0){		/* Log data 有り */
				tmOrg = pDlog_Csv->pSaveTime[0];
				for( i=0 ; i<pDlog_Csv->lLogCnt ; i++ ){
					//==============================================================
					//  [NSV3 Porting] : Datalog offset setting for shared memory access
					//==============================================================
					pDlog_Csv->pSaveTime[i] = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[0] + (pDlog_Csv->pSaveTime[i] - tmOrg);		//[NSV3 Porting]
				}
				pDlog_Csv->nDataRead = CSV_MODE_SYNC;
			}else{
				pDlog_Csv->nDataRead = CSV_MODE_NOTIME;
			}
		}
	}

EXIT:
#ifdef _LINUX
	if(nCode){	//ユニコード
		CF_close(fp, cFindFile, _T("rb"));
	}else{		//マルチバイト
		CF_close(fp, cFindFile, _T("r"));
	}
#else
	fclose( fp );
#endif

	return nRet;
}


//////////////////////////////////////////////////////////////////////////////
/**
* データログ用のＣＳＶファイルを読み出す(NSV6で追加)\n
* ポップアップメニューを表示し、ロードするCSVファイルを選択可能にする\n
*
* @param void *pHandle \n
*      		I:ハンドル \n
* @param short nGroupNo
*      		I:グループ番号\n
* @param short nType \n
* 			I:過去のみ表示する(0)か、重ねて表示する(1)かを示すフラグ \n
* @param rect *prIcont \n
* 			I:アイコン描画座標 \n
* @param WCHAR *pSerchFile \n
* 			I:検索対象ファイル名 \n
* @param WCHAR *pFindFile \n
* 			I:検索結果ファイル名 \n
* @param void *pCsv
*			O:CSVから読み出した情報の保存領域
*
* @return	long :	0～ = ポップアップメニュー選択位置\n
*					-1 = パラメータ異常\n
*					-2 = メモリ不足
*					-3 = ファイルアクセス異常
*
* @see	TrendDraw
*/
long IPSSTrendLoadCsv(
	void					*pHandle,
	short					nGroupNo,
	short					nType,
	RECT					*prIcon,
	WCHAR					*pSerchFile,
	WCHAR					*pFindFile,
	void					*pCsv )
{
	DLOG_CSV				*pDlog_Csv;				/* CSV読出し情報  */
	WCHAR					szFindFile[MAX_PATH];	/* CSVファイルパス */
	int						nSelect;				/* ﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰの選択番号  */
	
	/* パラメータチェック */
	if( (pHandle==NULL) || (prIcon==NULL) || (pSerchFile==NULL) ||
		(pFindFile==NULL) || (pCsv==NULL) ){
		return -1;
	}

	pDlog_Csv = (DLOG_CSV *)pCsv;
	
	/* ポップアップメニューを表示してクリアor読み出しファイル名を取得する */
//	pDlog_Csv->nDataRead = 0;
	nSelect = IPSSSelectLogList( pHandle, nType, prIcon, pSerchFile, pFindFile );
	if( nSelect < 1 ){
		return( nSelect );
	}

	/* 読出し確認メッセージ表示 */
	if( pDlog_Csv->nFileLoadConfirm ){
		if(IPSSMsbYesNoID(pHandle, IDS_DO_LOAD) != 1){
			return( -11 );
		}
	}

	WCHAR szBuf[STRING_MAX_CHAR];
#ifdef _LINUX
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"/", -1, szBuf, sizeof(szBuf)/sizeof(WCHAR) );
#else
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"\\", -1, szBuf, sizeof(szBuf)/sizeof(WCHAR) );
#endif
	wcscpy( szFindFile, pSerchFile );
	wcscat( szFindFile, szBuf );
	wcscat( szFindFile, pFindFile );

	return IPSSTrendLoad( pHandle, nGroupNo, nType, szFindFile, pCsv );
}
/* NSV6 CSV再読み込み対策 2004.06.17 end */

#endif //_LINUX
