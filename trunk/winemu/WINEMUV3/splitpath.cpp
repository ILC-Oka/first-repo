/*
///////////////////////////////////////////////////////////////////////////////
// @(h) splitpath.c		Ver 1.0 ( 2000.02.01 )
//
///////////////////////////////////////////////////////////////////////////////
// @(s)
//		INTACORE for OS-9
//      Windows-NT emurate function module.
//		フルパスを、パス、ファイル名、拡張子に分割（ドライブ名はなし）
//
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
* ファイルパスを分解する関数です<BR>
*
* @param	 char* 		pOrg 		I:部品ハンドル
* @param	 char*		pDir	 	I:Genifaハンドル
* @param	 char*		pPath		I:画像ファイル名
* @param	 char*		pFname	 	I:表示矩形位置・サイズ
* @param	 char*		pExt		I:BMP表示オプション
*
* @return void なし
*
* @see		GetImageCacheDmap
*     		
* @note		[NSV800] 性能改善 新規作成
*/
short splitpathchar( char *pOrg, char *pDir, char *pPath, char *pFname, char *pExt )
{
	int		i;
	char	szFName[_MAX_PATH];
	
	pDir   = NULL;
	pPath  = NULL;
	pFname = NULL;
	pExt   = NULL;

	strcpy( szFName, pOrg );
	
	i = strlen( szFName );
	for( ; i>=0 ; i-- ){
		if ( szFName[i] == '.' ){
			strcpy( pExt, &szFName[i] );			/* 拡張子 */
			szFName[i] = '\0';
		}
		else if ( szFName[i] == '/' ){
			strcpy( pFname, &szFName[i+1] );		/*ファイル名 */
			szFName[i] = '\0';
			break;
		}
	}
	strcpy( pPath, szFName );						/* パス名 */
	
	return( 0 );
	
	return( 0 );
}
