/////////////////////////////////////////////////////////////////////

// @(h) LogErrDsp.cpp 		ver 01.00 ( 2000.02.21 清水　剛 )



/////////////////////////////////////////////////////////////////////

// @(s)

// システムメニュー

// マクロエラーログファイル作成

//

/////////////////////////////////////////////////////////////////////



// 2000.10.02	リングフラグを下位１ビットのみチェックするよう修正

// 2000.11.18	エラー内容の文字列をLoadStringで取得するように修正

/////////////////////////////////////////////////////////////////////



#include "runv3commoninclude.h"

//#include "nsbs.h"

//#include <windows.h>

//#include <tchar.h>

//#include <stdio.h>

//#include <stdlib.h>

//#include <string.h>

#define _OPT_PROTOS

//#include <modes.h>

//#include "run.h"

//#include "ipssrun.h"

#include "pnlalarm.h"

#include "PnlDlog.h"

#include "pnltrend.h"

//#include "winemu.h"



extern COMMON_DATA *wincmn;

extern PPANEL_RUN_GLOBAL pprgGlobal;	/* アプリケーション共通外部変数 */



/////////////////////////////////////////////////////////////////////

#define MACRO_RUN_ERR_PROGRAM		1		/* program error */

#define MACRO_RUN_ERR_ZERODIV		2		/* 0割エラー */

#define MACRO_RUN_ERR_BCD			3		/* BCDエラー */

#define MACRO_RUN_ERR_ARG			4		/* 引数値エラー */



extern short	nEvtIdx[33];		/* 実態はLogOpeDsp.cpp */

extern char		cEvent[20][30];		/* 実態はLogOpeDsp.cpp */



/////////////////////////////////////////////////////////////////////

typedef struct _SORT_ERR {

	short	nIndex;			// ｲﾝﾃﾞｯｸｽ：元データ,-1:２回目以降のデータ

	short	nCnt;			// 元データの場合の発生回数

} SORT_ERR;



/////////////////////////////////////////////////////////////////////

// 機能   : 操作ログデータの各項目が同じか比較する

// 

// 返り値 : 0 - 項目が同じデータ

//          1 - 項目が異なるデータ

// 

/*

 * @todo 1. 2016.04.18 [APT15-021] 操作ログ機能改善対応（シート上部品を区別し比較する）※2016/05/03ベースとシート考慮するよう再修正

 */

static int CompErrDat( PANEL_MERROR_ITEM *s1, PANEL_MERROR_ITEM *s2 )

{

	ASSERT(s1 != NULL);

	ASSERT(s2 != NULL);



	// todo 1. シートが設定されている場合、シートページ考慮して比較する

	if ( s1->nPage    == s2->nPage    &&

 	 	 s1->nSheetNo == s2->nSheetNo &&

 		 s1->nID      == s2->nID      &&

 	 	 s1->nEventNo == s2->nEventNo &&

 		 s1->nErrorNo == s2->nErrorNo ){

		return( 0 );

 	}

	return( 1 );

}



/////////////////////////////////////////////////////////////////////

// 機能   : 発生回数を比較

// 

// 返り値 :  0 - 発生回数が同じ

//           1 - データ１よりデータ２の方が回数が多い

//          -1 - データ１よりデータ２の方が回数が少ない

// 

extern "C" {

static int CompErrCnt(const void *arg1,const void *arg2)

{

	ASSERT(arg1 != NULL);

	ASSERT(arg2 != NULL);



	SORT_ERR *s1;

	SORT_ERR *s2;

	s1 = (SORT_ERR *)arg1;

	s2 = (SORT_ERR *)arg2;

	if((ULONG)s2->nCnt > (ULONG)s1->nCnt) return 1;

	if((ULONG)s2->nCnt < (ULONG)s1->nCnt) return -1;

	return 0;

}

}



// ==========================================================================

/**

* MakErrTxtの説明 \n

* マクロエラー用リストファイル作成処理 \n

* $Lからマクロエラーの履歴情報を取り出して書き出す\n

* Ver5:QVGA画面用に専用のデータを書き出すようにする\n

* 

* @param	short	*nMode			I:履歴種別(0=発生順、1=頻度順)\n

* @param	char	*pFileName		I:履歴表示リスト部品用ファイル名 \n

*

* @return	long\n

*					-1:	メモリ不足\n

*					-2:	履歴ﾌｧｲﾙ作成失敗\n

*					 0:	履歴ﾘｽﾄﾌｧｲﾙ作成完了or履歴無し

* @todo 1. 2007.08.08 [NSV700] 最大文字数の終端にNULLｾｯﾄしておく

* @todo 2. 2016.03.10 [APT15-021] 操作ログ機能改善対応（シート上部品を区別する）

*/

// ==========================================================================

long MakErrTxt( short nMode, char *pFileName )

{

	ULONG	lTopAdd;

	ULONG	lSize;

	ULONG	lNowAdd;

	ULONG	lReadSize;

	ULONG	lNowPos;

	LONG	lDatCnt;

	ULONG	i,j;

	short	nNo;

	short	nEvt;

	short	nret;

	PANEL_MERROR_LOGHEADER	MCR_head	= {0};

	PANEL_MERROR_ITEM		*MCR_log	= NULL;

	FILE			*fp					= NULL;

	struct tm 		*gmt				= NULL;

	char			cErrLog0[MAX_PATH]	= "";

	char			cErrLog1[MAX_PATH]	= "";

	TCHAR			szWork[32]			= {0};

	char			cMcrErr[32]			= "";



	SORT_ERR		*pSrtErr			= NULL;

	int 			nDispPage 			= 0;		// todo 2.  [APT15-021] 画面番号ワーク



	/* ファイル名設定 */

	if ( pFileName == NULL ){

		strcpy( cErrLog0, MERRLOG_WKFILE0 );

		strcpy( cErrLog1, MERRLOG_WKFILE1 );

	} else {

		if ( nMode == 0 )

			strcpy( cErrLog0, pFileName );

		else

			strcpy( cErrLog1, pFileName );

	}



	// マクロエラーヘッダー情報を取得する

	PNLInfoSRAM_L(NULL,LERROR_LOG_NO, (ULONG *)&lTopAdd, &lSize, 0);

	VLA_EvntRead ( SMEM_OM_L,lTopAdd, (sizeof(PANEL_MERROR_LOGHEADER)/2),(PSHORT)&MCR_head);

	TRACE1(("ERRLOG : "

			"Ver = %04X, TopAdd=%ld, lSize[0]=%ld, lSize[1]=%ld, Flg=%d\n",

			MCR_head.wVersion, lTopAdd,

			MCR_head.lSize[0], MCR_head.lSize[1], MCR_head.wFlag));

	if ( MCR_head.lSize[0]<=0 ){

		unlink( cErrLog0 );

		unlink( cErrLog1 );

		return( 0 );

	}



	MCR_log = (PANEL_MERROR_ITEM *)malloc( sizeof(PANEL_MERROR_ITEM) * MCR_head.lSize[0] );

	if ( MCR_log == NULL ) return( -1 );



	// ＄Ｌからマクロエラー情報を取出す

	//   wFlag : 0=データは折り返してない 1=折り返している

	/* データが不正 */

	if ( MCR_head.wVersion != MERRORLOG_VERSION ){

		lDatCnt = 0;

	}

	/* リングしていない (下位１ビットでチェック 2000.10.02)*/

	else if ( (MCR_head.wFlag & 0x00000001) == 0 ){

		lDatCnt   = (long)MCR_head.lSize[0];

		if ( lDatCnt < 0 ) lDatCnt = 0;

		lNowAdd   = lTopAdd + (sizeof(PANEL_MERROR_LOGHEADER) / 2);

		lReadSize = (lDatCnt * sizeof(PANEL_MERROR_ITEM) ) / 2;

		TRACE1(("ERRLOG : ReadSize=%ld\n", lReadSize));

		VLA_EvntRead ( SMEM_OM_L, lNowAdd, lReadSize, (PSHORT)MCR_log );

		TRACE1(("ERRLOG : MCR_log[0].nId=%d\n", MCR_log[0].nID));

	}

	/* リングしているが最古のデータは０（先頭）にある */

	else if ( (MCR_head.lSize[1]+1) == MCR_head.lSize[0] ){

		lDatCnt   = MCR_head.lSize[0];

		lNowAdd   = lTopAdd + (sizeof(PANEL_MERROR_LOGHEADER) / 2);

		lReadSize = (MCR_head.lSize[0] * sizeof(PANEL_MERROR_ITEM) ) / 2;

		VLA_EvntRead ( SMEM_OM_L, lNowAdd, lReadSize, (PSHORT)MCR_log );

	}

	/* リングしていて最古のデータが途中にある */

	else{

		lDatCnt   = MCR_head.lSize[0] - (MCR_head.lSize[1]+1);

		lNowAdd   = lTopAdd + ( sizeof(PANEL_MERROR_LOGHEADER)

					 + sizeof(PANEL_MERROR_ITEM) * (MCR_head.lSize[1]+1) ) / 2;

		lReadSize = ( lDatCnt * sizeof(PANEL_MERROR_ITEM) ) / 2;

		VLA_EvntRead ( SMEM_OM_L, lNowAdd, lReadSize, (PSHORT)MCR_log );

		lNowAdd   = lTopAdd + (sizeof(PANEL_MERROR_LOGHEADER) / 2);

		lReadSize = ((MCR_head.lSize[1]+1) * sizeof(PANEL_MERROR_ITEM) ) / 2;

		VLA_EvntRead ( SMEM_OM_L, lNowAdd, lReadSize, (PSHORT)&MCR_log[lDatCnt] );

		lDatCnt   = MCR_head.lSize[0];

	}



	// モードにより発生順または頻度順でファイル作成

	if ( nMode == 0 ){

		fp = fopen ( cErrLog0, "w" );

		if ( fp == NULL ) return( -2 );

		for( i=0 ; i<lDatCnt ; i++ ){

			gmt = localtime( &MCR_log[i].fTime );

			/* LoadStringによりMessageBoxと同じ文字列となるよう修正 2000.11.18 */

			LoadString( pprgGlobal->getresourceinstance(), IDS_MACRO_ERROR0+MCR_log[i].nErrorNo, szWork, sizeof(szWork) );

			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szWork, -1, cMcrErr, 24, NULL, NULL);
			//========================================================================================
			//  [NSV3 Porting] :Carriage return replacement
			//========================================================================================
			//NSV3 Porting : to replace carrige return with line feed : planio 216/11069
			replaceRwithN(cMcrErr);

			/* NSV5:QVGAの場合は短いフォーマットに対応する */

			if( wincmn->getcResolution() == 'Q' ){

				/* todo 1. 5(日) + 1 + 5(時) + 1 + 4(ﾍﾟｰｼﾞ)[16] + 2 + 4(部品)[22] + 2 + 4(ｲﾍﾞﾝﾄ)[28] + 1 + 22(項目３)[51] */

				cMcrErr[22]=NULL;

				// todo 2. [APT15-021]シート上の部品操作ログ表示と区別の対応は、5インチは例外として対応しない。（対応してもはみ出てしまうため。）

				fprintf( fp, "%02d/%02d %02d:%02d %04d  %04d  %04d %-22s\n",

									gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,

									MCR_log[i].nPage, MCR_log[i].nID, MCR_log[i].nEventNo, cMcrErr );

			} else {

				/* todo 1. 1 + 10(日) + 1 + 8(時) + 4 + 4(ﾍﾟｰｼﾞ)[28] + 6 + 4(部品)[38] + 6 + 4(ｲﾍﾞﾝﾄ)[48] + 6 + 22(項目３)[76] + 2 */

				cMcrErr[24]=NULL;

				// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する

				if( MCR_log[i].nSheetNo > 0 ) {

					fprintf( fp, " %04d/%02d/%02d %02d:%02d:%02d  S:%04d.%02d %04d      %04d      %-24s\n",

									gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,

									MCR_log[i].nPage, MCR_log[i].nSheetNo-1, MCR_log[i].nID, MCR_log[i].nEventNo, cMcrErr );

				} else {

					fprintf( fp, " %04d/%02d/%02d %02d:%02d:%02d  %04d      %04d      %04d      %-24s\n",				//[NSV3 Porting]: to display correct string

									gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,

									MCR_log[i].nPage, MCR_log[i].nID, MCR_log[i].nEventNo, cMcrErr );

				}



			}

		}

	}

	else{

		fp = fopen ( cErrLog1, "w" );

		if ( fp == NULL ) return( -2 );

		pSrtErr = (SORT_ERR *)malloc( lDatCnt * sizeof(SORT_ERR) );

		if ( pSrtErr == NULL ) return( -1 );

		memset( pSrtErr, 0x00, lDatCnt * sizeof(SORT_ERR) );

		// 回数情報作成

		for( i=0 ; i<lDatCnt ; i++ ){

			if ( pSrtErr[i].nIndex == -1 ) continue;	// 同じデータ有り（カウント済み）

			else{										// 初めてのデータ

				pSrtErr[i].nIndex = i;					//   カウンタ１＆インデックス保持

				pSrtErr[i].nCnt = 1;

			}

			for( j=i+1 ; j<lDatCnt ; j++ ){

				nret = CompErrDat( &MCR_log[i], &MCR_log[j] );

				if ( nret == 0 ){

					pSrtErr[j].nIndex = -1;

					pSrtErr[i].nCnt += 1;

				}

			}

		}

		// 回数順にソート

		qsort(pSrtErr,lDatCnt,sizeof(SORT_ERR),CompErrCnt);



		// データ表示

		for( i=0 ; i<lDatCnt ; i++ ){

			if ( pSrtErr[i].nIndex == -1 ) continue;

			nNo  = pSrtErr[i].nIndex;

			nEvt = MCR_log[nNo].nErrorNo;

			/* LoadStringによりMessageBoxと同じ文字列となるよう修正 2000.11.18 */

			LoadString( pprgGlobal->getresourceinstance(), IDS_MACRO_ERROR0+nEvt, szWork, sizeof(szWork) );

			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szWork, -1, cMcrErr, 24, NULL, NULL);
			//========================================================================================
			//  [NSV3 Porting] :PLanio 216 resolved
			//========================================================================================
			//NSV3 Porting : to replace carrige return with line feed : planio 216/11069
			replaceRwithN(cMcrErr);
			/* NSV5:QVGAの場合は短いフォーマットに対応する */

			if( wincmn->getcResolution() == 'Q' ){

				/* todo 1. 4(回数) + 1 + 4(ﾍﾟｰｼﾞ)[9] + 2 + 4(部品)[15] + 2 + 4(ｲﾍﾞﾝﾄ)[21] + 1 + 22(項目３)[44] */

				cMcrErr[22]=NULL;

				// todo 2. [APT15-021]シート上の部品操作ログ表示と区別は、5インチ機種は例外として対応しない。（対応してもはみ出てしまうため。）

				fprintf( fp, "%04d %04d  %04d  %04d %-22s\n",

									pSrtErr[i].nCnt,

									MCR_log[nNo].nPage, MCR_log[nNo].nID, MCR_log[nNo].nEventNo, cMcrErr );

			} else {

				/* todo 1. 1 + 4(回数) + 2 + 4(ﾍﾟｰｼﾞ)[11] + 6 + 4(部品)[21] + 6 + 4(ｲﾍﾞﾝﾄ)[31] + 6 + 22(項目３)[59] + 2 */

				cMcrErr[24]=NULL;

				// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する

				if( MCR_log[nNo].nSheetNo > 0 ) {

					fprintf( fp, " %04d  S:%04d.%02d  %04d      %04d     %-24s\n",

									pSrtErr[i].nCnt,

									MCR_log[nNo].nPage, MCR_log[nNo].nSheetNo-1, MCR_log[nNo].nID, MCR_log[nNo].nEventNo, cMcrErr );

				} else {

					fprintf( fp, " %04d  %04d      %04d      %04d      %-24s\n",					//[NSV3 Porting]: to display correct string

									pSrtErr[i].nCnt,

									MCR_log[nNo].nPage, MCR_log[nNo].nID, MCR_log[nNo].nEventNo, cMcrErr );

				}

			}

		}

		free( pSrtErr );

	}



	// 終了処理 - ファイルクローズ＆メモリ解放

	fclose( fp );

	TRACE1(("free MCR_log"));

	free( MCR_log );

	TRACE1((" OK!\n"));

	return( 0 );



}

