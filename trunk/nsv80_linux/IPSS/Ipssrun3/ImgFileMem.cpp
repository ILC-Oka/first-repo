// ============================================================================
// @(h) ImgFileMem.cpp		Ver4.0	( 2002.12.18 T.Shimizu )

// ============================================================================
// @(s) 画像画面データをメモリ内に一括読込みしてDMAP展開する
//  

// ============================================================================
/**
 * @file ImgFileMem.cpp\n
 * 画像データ保存管理情報を操作する\n
 * ファイル名でDMAP展開済みのデータを管理する\n
 * (画像は最大1000個の登録を可能とする)\n
 *
*/

// ============================================================================

#ifdef _OS9000 //機能制限[植田]

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"

#include <img_cache.h>
#include "ImageFile.h"		///< 2007.09.14 BMPキャッシュ用ヘッダを作成

#ifdef DMALLOC
#include "dmalloc.h"
#endif


#define DBG_PRN	1
//#define DBG_PRN_IMG	1

/// fr0ルートへのパス
static char R0_FILE_PATH[] = "/r0/%s";
/// h0ルートへのパス
static char H0_FILE_PATH[] = "/h0/%s";

extern int	WideCharToMultiByte2(UINT	CodePage,
						DWORD	dwFlags,
						LPCWSTR	lpWideCharStr, 
						int		cchWideChar,
						LPSTR	lpMultiByteStr, 
						int		cchMultiByte,
						LPCSTR	lpDefaultChar, 
						LPBOOL	lpUsedDefaultChar);

//////////////////////////////////////////////////////////////////////////////
/**
* GetImgMemの説明\n
*   指定された画像ファイルがDMAPに展開済みかどうか検索する\n
*   展開されていた場合はDMAPのポインタを返す
*
* @param	char*			cFileName		I:ファイル名
* @param	GFX_DIMEN		width			I:作成する画像の幅
* @param	GFX_DIMEN		height			I:作成する画像の高さ
*
* @return	NULL 		: BMPが見つからない/DMAP作成失敗
*			上記以外	: 作成したDMAP
*
* @see	GetImgMem
* @note	2008.04.02 [NSV800] 性能改善 新規作成
*/
static GFX_DMAP* GetImageCacheDmap( char* cFileName, GFX_DIMEN width, GFX_DIMEN height )
{
	GFX_DMAP* dmap = NULL;
	
	// fr1
	dmap = img_cache_get_dmap( cFileName, width, height );
	if( !dmap ){
		char szFilePath[STRING_MAX];
		char cDrive[_MAX_DRIVE+1];
		char cDir[_MAX_DIR+1];
		char cFname[_MAX_FNAME+1];
		char cExt[_MAX_EXT+1];
		
		szFilePath[0] = NULL;
		cDrive[0] = NULL;
		cDir[0] = NULL;
		cFname[0] = NULL;
		cExt[0] = NULL;
		
		// ファイル名のみ作成する
		splitpathchar( cFileName, cDrive, cDir, cFname, cExt );
		strcat( cFname, cExt );
		
		// r0
		sprintf( szFilePath, R0_FILE_PATH, cFname );
		dmap = img_cache_get_dmap( szFilePath, width, height );
		if( !dmap ){
			// h0
			sprintf( szFilePath, H0_FILE_PATH, cFname );
			
			dmap = img_cache_get_dmap( szFilePath, width, height );
		}
	}
	
	return dmap;
}

//////////////////////////////////////////////////////////////////////////////
/**
* GetImgMemの説明\n
*   指定された画像ファイルがDMAPに展開済みかどうか検索する\n
*   展開されていた場合はDMAPのポインタを返す
*
* @param	AGSWINDOW_SYS*	agsGS		I:Genifaハンドル
* @param	char			*cFileNmae	I:画面ファイル名
* @param	GFX_DMAP		**dmap		O:画面データのポインタ
* @param	BOOL			bRealSize	I:ｽﾄﾚｯﾁﾌﾗｸﾞ(0:ｽﾄﾚｯﾁする/1:画像そのまま)
* @param	rect*			r			I:表示矩形位置・サイズ
* @param	GFX_RGB*		rgbTrans	O:透過色のRGB
*											(透過しない場合は0xFFFFFFFF）
*
* @return	-1 : ﾊﾟﾗﾒｰﾀ異常 or DMAPにまだ展開されていない\n
*			他 : ﾃﾞｰﾀ番号(0-999)
*
* @see	DrawBmp_SaveMem, DrawJpg_SaveMem
* @note [NSV5]ｽﾁﾚｯﾁﾌﾗｸﾞ追加し、ｽﾄﾚｯﾁﾌﾗｸﾞOFFの場合は、ｽﾄﾚｯﾁ用DMAPを検索し返す。\n
*		[NSV5]透過色のﾎﾟｲﾝﾀをﾊﾟﾗﾒｰﾀに追加。DMAP取得時に透過色も返す。
*/
short GetImgMem( AGSWINDOW_SYS *agsGS, char *cFileName, GFX_DMAP **dmap, BOOL bRealSize, rect *r, GFX_RGB *rgbTrans ){
	short	nData	= 0;			// ﾃﾞｰﾀ番号
	short	i		= 0;			// カウンタ
	int		nret	= 0;			// ﾌｧｲﾙ名比較結果
	GFX_DIMEN 	w1 = 0,h1 = 0,w2 = 0,h2 = 0;

	/* パラメータチェック */
	if( cFileName == NULL || dmap==NULL ){
		return( -1 );
	}
	if( cFileName[0] == 0x00 ){
		return( -1 );
	}
	
	if(bRealSize){
		*dmap = GetImageCacheDmap( cFileName, IMG_CACHE_ORIGINAL_SIZE, IMG_CACHE_ORIGINAL_SIZE );
	} else {
		w1 = abs(r->Xmax-r->Xmin) + 1; h1 = abs(r->Ymax-r->Ymin) + 1;
		*dmap = GetImageCacheDmap( cFileName, w1, h1 );
	}
	
	// 画像ファイルに設定されている透過色を取得
	*rgbTrans=img_cache_get_transparent_color ( cFileName );
	
	return ( *dmap != NULL ) ? 1:-1;
}


//////////////////////////////////////////////////////////////////////////////
/**
* IPSSFlashImageMemoryの説明\n
*    画像データ保存管理情報を初期化し、DMAPを解放する関数です。\n
* @param なし
* @return なし
* @see	StartRunCheck
* @todo 1. 2007.09.03 [NSV700]新規キャッシュ領域が取れなくなる
* @note [NSV5]新規追加関数
*/
void IPSSFlashImageMemory( void ){

	/**
		@brief	画像キャッシュをクリアします
	*/
	img_cache_clear ( );

}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetBmpTransの説明\n
*   キャッシュされているBMPファイルの透過色有り／無しを取得する\n
*   キャッシュ無しや異常の場合は呼び出し元で透過色有りとして処理するように\n
*   0xFFFFFFFF以外を返す
* @param	TCHAR	*pFileName
* @return	DWORD	0xFFFFFFFF     = 透過色無し
*					0xFFFFFFFF以外 = 透過色有り（透過色ありとして処理する）
* @see	DrawParts(ON/OFFボタン, WORDボタン, ビットランプ, ワードランプ)
* @note [NSV5]新規追加関数
*/
DWORD IPSSGetBmpTrans( TCHAR *pFileName )
{
	int		i,j;
	int		nret;
	TCHAR	szFileNameMem[_MAX_PATH];
	TCHAR	szExt[_MAX_PATH];
	TCHAR	szBMP[8];
	DWORD	dwTrans = 0;

	/* パラメータチェック */
	if( pFileName == NULL ){ return(dwTrans); }
	/* BMPファイルかチェック */
	szExt[0] = 0x00;
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)".bmp", 4, szBMP, _MAX_PATH );
	for( i = lstrlen(pFileName) ; i >= 0 ; i-- ){
		if ( pFileName[i] == '.' ){
			lstrcpy(szExt, &pFileName[i] );
			break;
		}
	}
	if( lstrcmpi( szExt,szBMP ) != 0 ){ return(dwTrans); }

	/* キャッシュから透過色を検索する */
	char szFileName[_MAX_PATH]="";
	WideCharToMultiByte2(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pFileName, -1, szFileName, sizeof(szFileName), NULL, NULL);
	
	/**
		@brief 画像ファイルに設定されている透過色を取得します
		@retval 0xFFFFFFFF 透過色設定なし
		@retval	それ以外   透過色の GFX_RGB 値
	*/
	return img_cache_get_transparent_color ( szFileName );

	return( dwTrans );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSVECTBL_freeの説明\n
*   キャッシュされているVECデータを開放する\n
* @param	NONE
* @return	void
* @see	IPSSFlashImageMemory
* @note 2003.11.03:[NSV6]新規追加関数
*/
void IPSSVECTBL_free( void )
{
	int i;
	extern PPANEL_RUN_GLOBAL pprgGlobalData;
	VECTTABLE *table;
	disp_item *data;
	
	table = pprgGlobalData->getvecttableaddr();
	//同じ名前があるかどうか探す
	for( i=0; i<VECTMAX; i++ ){
		if( table->vecdata[i].pdata ){
			//見つけたのでその領域を開放する
			if( pprgGlobalData->getrunwindow() && pprgGlobalData->getrunwindow()->getgsGlobal() ) {
				ged_free_disp_item(pprgGlobalData->getrunwindow()->getgsGlobal(), table->vecdata[i].pdata);
			}
		}
	}
}

#endif
