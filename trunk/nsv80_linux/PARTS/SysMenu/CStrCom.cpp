// ============================================================================
// @(h) CStrCom				ver 01.01 ( 2000.09.04 清水　剛 )
// @(h) CStrCom				ver 01.00 ( 1999.12.17 清水　剛 )

// @(s)
// 共通メモリ変更処理プログラム
// 文字列関連共通処理
//
// ============================================================================

// 2000.09.04	(XXX,XXX)関連の削除関数追加
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <tchar.h>
//#include <string.h>

/////////////////////////////////////////////////////////////////////
// ＣＳＶ文字列から指定順の項目を取り出す
//   cSrc : 元のＣＳＶ文字列
//   cRcv : 取り出した項目の受け取りバッファ
//   nNo  : 取り出す項目の番号
//   nflg : スペース処理フラグ ( 0:半角ｽﾍﾟｰｽ抜く  他:そのまま )
// 戻り値　正数:正常，　その他:異常
long GetCsvDat( char *cSrc, char *cRcv, short nNo, short nflg )
{
    short nCnt = 0;
    short i,j;

    if ( cSrc == NULL ) return( -1 );
    if ( cRcv == NULL ) return( -1 );
    if ( nNo  <  1    ) return( -1 );

    for( i=j=0 ; ; i++ ){
        if ( cSrc[i] == 0x0D ) break;   // 改行コード→終了
        if ( cSrc[i] == 0x0A ) break;   // 改行コード→終了
        if ( cSrc[i] == 0x00 ) break;   // NULLを発見→終了

        if ( cSrc[i] == ',' ){          // [,]で次の項目
            nCnt += 1;
            if ( nCnt == nNo ) break;
        }
        else if ( nCnt == nNo-1 ){      // 指定順の項目を取得
            if ( nflg == 0 && cSrc[i] == 0x20 ) continue;
            cRcv[j] = cSrc[i];
            j++;
        }

    }
    cRcv[j] = 0x00;                     // 受け側の最後にNULL設定

    return( j );
}

/////////////////////////////////////////////////////////////////////
// ＣＳＶ文字列から指定順の項目を変更する
//   cSrc : 元のＣＳＶ文字列
//   cSet : 設定変更の文字列
//   nNo  : 設定変更する番号
// 戻り値　指定番号:正常，　その他:異常
long ChgCsvDat( char *cSrc, char *cSet, short nNo )
{
    short nCnt = 1;
    short i,j;
    char  cTemp[256];

    if ( cSrc == NULL ) return( -1 );
    if ( cSet == NULL ) return( -1 );
    if ( nNo  <  1    ) return( -1 );

	/* 指定番号以前を読み飛ばし */
    for( i=0 ; nCnt<nNo ; i++ ){
        if ( cSrc[i] == 0x00 ) break;
        if ( cSrc[i] == ',' ) nCnt += 1;
	}

	/* 指定番号の最後を確認 */
    for( j=i ; ; j++ ){
        if ( cSrc[j] == 0x00 ) break;   // NULLを発見→終了
        if ( cSrc[j] == ',' )  break;	// 指定番号の後ろ側の区切り
	}
	strcpy( cTemp, &cSrc[j] );

	/* 指定番号位置へ文字列組み込み */
	if ( cSrc[i] == 0x00 ){
		cSrc[i] = ',';
		i+=1;
	}
	strcpy( &cSrc[i], cSet );
	strcat( cSrc, cTemp );

	return( nNo );
}

/////////////////////////////////////////////////////////////////////
// (XXX,XXX)(YYY,YYY)(ZZZ,ZZZ)の文字列から指定順の()内項目を取り出す
//   cSrc : 元のＣＳＶ文字列
//   cRcv : 取り出した項目の受け取りバッファ
//   nNo  : 取り出す項目の番号
//   nflg : スペース処理フラグ ( 0:半角ｽﾍﾟｰｽ抜く  他:そのまま )
// 戻り値 : 正数:正常，　その他:異常
// 備考   : ")"が無い場合の対策として受け取りバッファ最大32Byte(NULL含まず)
long GetFgwDat( char *cSrc, char *cRcv, short nNo, short nflg )
{
    short nCnt = 0;
    short i,j;

    if ( cSrc == NULL ) return( -1 );
    if ( cRcv == NULL ) return( -1 );
    if ( nNo  <  1    ) return( -1 );

    for( i=j=0 ; ; i++ ){
        if ( cSrc[i] == 0x0D ) break;   // 改行コード→終了
        if ( cSrc[i] == 0x0A ) break;   // 改行コード→終了
        if ( cSrc[i] == 0x00 ) break;   // NULLを発見→終了

        if ( cSrc[i] == ')' ){          // [)]で次の項目
            nCnt += 1;
            if ( nCnt == nNo ) break;
        }
        else if ( nCnt == nNo-1 ){      // 指定順の項目を取得
            if ( nflg == 0 && cSrc[i] == 0x20 ) continue;
            if ( cSrc[i] == '(' ) continue;
            cRcv[j] = cSrc[i];
            j++;
			if ( j >= 32 ){				// 受け取りデータを32Byteに制限
				break;
			}
        }

    }
    cRcv[j] = 0x00;                     // 受け側の最後にNULL設定

    return( j );
}

/////////////////////////////////////////////////////////////////////
// (XXX,XXX)(YYY,YYY)(ZZZ,ZZZ)の文字列から指定順の項目を変更する
//   cSrc : 元の文字列
//   cSet : 設定変更の文字列
//   nNo  : 設定変更する番号
// 戻り値　指定番号:正常，　その他:異常
long ChgFgwDat( char *cSrc, char *cSet, short nNo )
{
    short nCnt = 1;
    short i,j;
    char  cTemp[256] = { '\0' };

    if ( cSrc == NULL ) return( -1 );
    if ( cSet == NULL ) return( -1 );
    if ( nNo  <  1    ) return( -1 );

	/* 指定番号以前を読み飛ばし */
    for( i=0 ; nCnt<nNo ; i++ ){
        if ( cSrc[i] == 0x00 ) break;
        if ( cSrc[i] == ')' ) nCnt += 1;
	}

	/* 指定番号の最後を確認 */
    for( j=i ; ; j++ ){
        if ( cSrc[j] == 0x00 ) break;   // NULLを発見→終了
        if ( cSrc[j] == ')' ){			// 指定番号の後ろ側の区切り
			j += 1;
			break;
		}
	}
	strcpy( cTemp, &cSrc[j] );

	/* 指定番号位置へ文字列組み込み */
	cSrc[i] = 0x00;
	strcat( cSrc, cSet );
	strcat( cSrc, cTemp );

	return( nNo );
}

/////////////////////////////////////////////////////////////////////
// (XXX,XXX)(YYY,YYY)(ZZZ,ZZZ)の文字列から指定順の項目を削除する
//   cSrc : 元の文字列
//   nNo  : 設定削除する番号
// 戻り値　指定番号:正常，　その他:異常
long DelFgwDat( char *cSrc, short nNo )
{
    short nCnt = 1;
    short i,j;
    char  cTemp[256] = { '\0' };

    if ( cSrc == NULL ) return( -1 );
    if ( nNo  <  1    ) return( -1 );

	/* 指定番号以前を読み飛ばし */
    for( i=0 ; nCnt<nNo ; i++ ){
        if ( cSrc[i] == 0x00 ) break;
        if ( cSrc[i] == ')' ) nCnt += 1;
	}

	/* 指定番号の最後を確認 */
    for( j=i ; ; j++ ){
        if ( cSrc[j] == 0x00 ) break;   // NULLを発見→終了
        if ( cSrc[j] == ')' ){			// 指定番号の後ろ側の区切り
			j += 1;
			break;
		}
	}
	strcpy( cTemp, &cSrc[j] );

	/* 指定番号位置へ文字列組み込み */
	cSrc[i] = 0x00;
	strcat( cSrc, cTemp );

	return( nNo );
}

