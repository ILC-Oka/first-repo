/**
* @file FileIO.c
* ファイル操作共通処理 \n
*
*/

// ============================================================================

#include "runv3commoninclude.h"
//#include<dirent.h>
#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define FROM_PATHR1		"/fr1"
#define FROM_PATHR2		"/fr2"
#define CF_PATH			"/at0"
//======================================
// NSV3 Porting: USB support
//======================================
#ifdef _LINUX
#define CF_CAPTURE_PATH_CARD	"/at0/log/capture"
#define CF_CAPTURE_PATH_USB	"/uat0/log/capture"
#endif
#define CF_LOG_PATH		"/at0/log"

#define RET_DIR_NOTOPEN		-2
#define RET_DIR_ERROR		-1
#define RET_DIR_END			0
#define RET_DIR_FIND		1
//======================================
// NSV3 Porting: USB support
//======================================
#ifdef _LINUX						// NSV3 Porting: USB support
extern int IsUSBDestination(char* str);
#endif
// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	変数宣言
// ==========================================================================

// **************************************************************************
/**
* GetExtの説明 \n
* 指定したファイル名から拡張子を取得する \n
* 
* @param	char			*pFile		I:取得元ファイル名 \n
* @param	char			*pExt		O:取り出し拡張子 \n
*
* @return	int\n
*			FALSE:	拡張子未取得（拡張子が無い or パラメータ異常)
*			TRUE :	拡張子取得\n
*
*/
// **************************************************************************
BOOL	GetExt(
	char	*pFile,
	char	*pExt
){
	int		nLen;
	int		i;

	/* パラメータチェック */
	if( pFile == NULL ){ return(FALSE); }
	if( pExt  == NULL ){ return(FALSE); }

	/* "."の位置を取り出す */
	nLen = strlen( pFile );
	if ( nLen < 3 ){
		return( FALSE );
	}
	for( i=nLen-2 ; i>0 ; i-- ){
		if( pFile[i] == '.' ){
			break;
		}
	}

	/* 拡張子有無判断･･･あれば取り出し */
	if( i==0 ){
		return( FALSE );
	} else {
		strcpy( pExt, &pFile[i+1] );
	}
	return( TRUE );
}



// **************************************************************************
/**
* StrToUpperの説明 \n
* 指定した文字列を大文字に変換する（toupperの文字列版） \n
* 文字列の最大長はNULLを含めて48文字とする \n
* 
* @param	char			*pStrSrc		I:変換元文字列 \n
* @param	char			*pStrDes		O:変換先文字列 \n
*
* @return	int\n
*			FALSE:	文字列が長すぎる
*			TRUE :	正常に変換終了\n
*
*/
// **************************************************************************
/* XXX *//* static? */
BOOL	StrToUpper(
	char	*pExtSrc,
	char	*pExtDes
){
	int		nLen;
	int		i;

	/* 拡張子を大文字にする */
	nLen = strlen( pExtSrc );
	if ( nLen > 47 ){
		return(FALSE);
	}

	for( i=0 ; i<nLen ; i++ ){
		pExtDes[i] = toupper(pExtSrc[i]);
	}
	pExtDes[i] = 0x00;

	return( TRUE );
}


// **************************************************************************
/**
* SerchFileの説明 \n
* 指定したドライブから指定した拡張子のファイル検索結果を返す \n
* File検索Noが0と時に戻り値が[1]であった場合は、戻り値[0]になるまで\n
* 本関数を呼びつづける必要がある\n
* 
* @param	short			nFileNo			I:File検索No \n
*							最初は[0]を指定してディレクトリをオープンする
* @param	short			nDrive			I:オープンするドライブ種別 \n
*											1:/fr1, 2:/fr2, 3:/at0 4:/at0/log/capture 5:/at0/log \n
*											nFileNoが0以外の場合は無視
* @param	char			*pExtName		I:検索する拡張子("."を含まない) \n
* @param	char			*pFileName		O:検索したファイル名称 \n
*
* @return	short\n
*			-2:	ディレクトリオープン失敗(拡張メモリ無し、CF無し)\n
*			-1:	パラメータ異常 or ディレクトリ未オープン\n
*			 0:	検索終了\n
*			 1:	ファイル発見\n
*
*/
// **************************************************************************
static DIR	*dirp;
short SerchFile(
	short	nFileNo,						// I:SBT検索No
	short	nDrive,							// I:ドライブ種別
	char	*pExtName,						// I:検索する拡張子
	char	*pFileName						// O:検索したファイル名称
){
//	static	DIR		*dirp=NULL;				// ディレクトリポインタ
#ifdef _LINUX
	struct	dirent	*d;						// 検索結果ポインタ
#else //_LINUX
	struct	direct	*d;						// 検索結果ポインタ
#endif //_LINUX
	BOOL			bRet;					// 戻り値
	char			cSerchExt[MAX_PATH];	// 検索用拡張子
	char			cReadExt[MAX_PATH];		// 取得名したファイルの拡張子
	char			cwk[MAX_PATH];			// ワーク文字列
	
	/* パラメータチェック */
	if ( nFileNo < 0 ){ return(RET_DIR_ERROR); }
	if ( pExtName == NULL ){ return(RET_DIR_ERROR); }
	if ( pFileName == NULL ){ return(RET_DIR_ERROR); }

	/* File検索Noが[0]の場合は指定ディレクトリを開く      */
	/* [0]以外の場合はディレクトリオープン済みか確認する */
	if ( nFileNo == 0 ) {
		/* ファイルオープン未のはず･･･dirpがNULL以外なら異常 */
		if (dirp != NULL) {
			return(RET_DIR_ERROR);
		}

		if ( nDrive == 1 ){					// fr1を指定
			dirp = opendir(FROM_PATHR1);
		} else if ( nDrive == 2 ){			// fr2を指定
			dirp = opendir(FROM_PATHR2);
		} else if ( nDrive == 3 ){			// at0を指定
			dirp = opendir(CF_PATH);
		} else if ( nDrive == 4 ){			// at0/log/captureを指定
//======================================
// NSV3 Porting: USB support
//======================================
#ifdef _LINUX						// NSV3 Porting: USB support
			if(IsUSBDestination("ScreenCapture")){
				if(!access("/uat0/",F_OK)){
					dirp = opendir(CF_CAPTURE_PATH_USB);
				}
				else
					dirp = NULL;
			}else{
				dirp = opendir(CF_CAPTURE_PATH_CARD);
			}
#endif
		} else if ( nDrive == 5 ){			// at0/logを指定
			dirp = opendir(CF_LOG_PATH);
		} else {							// 指定ディレクトリ無し
			dirp = NULL;
		}
		if (dirp == NULL) {					// ディレクトリがオープンできていない
			return(RET_DIR_ERROR);
		}
	} else {
		/* ファイルオープン済みのはず･･･dirpがNULLなら異常 */
		if (dirp == NULL) {
			return(RET_DIR_NOTOPEN);
		}
	}

	/* 拡張子を大文字にする */
	bRet = StrToUpper( pExtName, cSerchExt );
	if (bRet == FALSE) {
		return(RET_DIR_ERROR);
	}

	/* ここに来たらディレクトリはOpen済み */
	/* 指定拡張子のファイルを検索する     */
	while (d = readdir(dirp)) {
		/* 読み出したファイル名の拡張子を取得する */
		bRet = GetExt( d->d_name, cwk );
		if (bRet == FALSE) {
			continue;
		}

		/* 取得した拡張子を大文字にする */
		bRet = StrToUpper( cwk, cReadExt );
		if (bRet == FALSE) {
			continue;
		}

		/* 取得した拡張子を検索用と比較する */
		if ( !strcmp( cSerchExt, cReadExt ) ){
			strcpy( pFileName, d->d_name );
			return( RET_DIR_FIND );			// ファイル発見!
		}
	}

	/* SBT最後まで検索したのでディレクトリを閉じる */
	closedir(dirp);			// ディレクトリを閉じる
	dirp = NULL;			// dirpをNULLにしておく
	return(RET_DIR_END);	// このディレクトリの検索終了
}

/**
* CloseFileの説明 \n
* SerchFile関数でオープンしたディレクトリをクローズする関数 \n
* @param	NONE \n
* @return	NONE \n
*/
// **************************************************************************
void CloseDir(){
	if( dirp ){
		closedir( dirp );
		dirp = NULL;
	}
}
