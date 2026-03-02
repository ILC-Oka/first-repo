// ============================================================================
// @(h) ImgDraw.cpp		Ver4.0	( 2002.12.18 T.Shimizu )

// ============================================================================
// @(s) 指定ファイル名の画像データを表示する
//  

// ============================================================================
/**
* @file ImgDraw.cpp
* 指定ファイル名の画像データを表示する。\n
* 画像データはDMAPに展開して保持しておく。\n
*
*/

// ============================================================================
#ifdef _OS9000 //�@�\����[�A�c]

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#include <MAUI/maui_jpg.h>
#include <GS.h>
#include <BmpOs9.h>
#include "NsMemMap.h"
#include <errno.h>;
#include <UNIX/stat.h>
#include "ImageFile.h"		///< 2007.09.14 BMPキャッシュ用ヘッダを作成

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define DBG_PRN	0

// NS種別取得用
extern COMMON_DATA *wincmn;
///////////////////////////////////////////////////////////////////////////////////////////////////
int	WideCharToMultiByte2(UINT	CodePage,
						DWORD	dwFlags,
						LPCWSTR	lpWideCharStr, 
						int		cchWideChar,
						LPSTR	lpMultiByteStr, 
						int		cchMultiByte,
						LPCSTR	lpDefaultChar, 
						LPBOOL	lpUsedDefaultChar)
{
	int		nBytes = 0;
	int		i;						// ループカウンタ
	LPSTR	lpMB = lpMultiByteStr;
	LPCWSTR	lpWC = lpWideCharStr;
	wchar_t	wctTemp;
	USHORT	usHigh;
	USHORT	usLow;
	WORD	wTemp;

	ASSERT(lpWC != NULL);

	if( cchWideChar < 0 ) {
		for( ; *lpWC != '\0'; lpWC++ ) {
			/// MultiByte文字数の確認
			if( (nBytes+(sizeof(CHAR)*2)) > cchMultiByte ) {
				break;
			}
			///
			usHigh = ((*lpWC)>>8)&0xFF;
			usLow  = ((*lpWC)   )&0xFF;

			/// 半角英数コードのみ
			if ( (usHigh==0) ){
				wTemp = usLow;
			} else {
				wTemp = 0x00;
			}
			if ( wTemp < 0xFF ){
				*lpMB++ = (BYTE)wTemp;
				nBytes += 1;
			}
			else{
				*lpMB++ = *((LPSTR)&wTemp+0);
				*lpMB++ = *((LPSTR)&wTemp+1);
				nBytes += 2;
			}

		}
		/// 終端(ヌル)文字の付加
		if( (nBytes+1) <= cchMultiByte ) { /* [+1]はNULLコード設定分 */
			*lpMB = '\0';
			// [SAKAUE_2000_10_02]
			// [文字列長が偶数の場合はさらに1バイトヌルを付加する]
			if( (nBytes%2) == 0 && (nBytes+2) <= cchMultiByte ) { /* [+2]はNULLコード設定分 */
				*(lpMB+1) = '\0';
			}
		}
	}
	else/*if( cchWideChar >= 0 )*/{
		for( i = 0; i < cchWideChar && *lpWC != '\0' ; i++ ) {
			/// MultiByte文字数の確認
			if( (nBytes+1) > cchMultiByte ) {
				break;
			}

			///
			usHigh = ((*lpWC)>>8)&0xFF;
			usLow  = ((*lpWC)   )&0xFF;
			/// 半角英数コードのみ
			if ( (usHigh==0) ){
				wTemp = usLow;
			} else {
				wTemp = 0x00;
			}
			if ( wTemp < 0xFF ){
				*lpMB++ = (BYTE)wTemp;
				nBytes += 1;
			}
			else{
				*lpMB++ = *((LPSTR)&wTemp+0);
				*lpMB++ = *((LPSTR)&wTemp+1);
				nBytes += 2;
			}

			lpWC++;
		}
		/// 終端(ヌル)文字の付加
		if( (nBytes+1) <= cchMultiByte ) {
			*lpMB = '\0';
		}
	}

	return( nBytes );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawBmp_SaveMemの説明<BR>
*   BMPﾌｧｲﾙが画像管理領域に登録されているか検索する。<BR>
*   画像管理領域登録済みであればDMAPを取得して表示する<BR>
*   未登録ならBMPﾌｧｲﾙを読み込んでDMAP展開して画像管理領域に登録して表示する<BR>
*
* @param	 AGSWINDOW_SYS*		agsGS		I:Genifaハンドル
* @param	 LPTSTR				cFname		I:BMPファイル名
* @param	 rect*				r			I:表示矩形位置・サイズ
* @param	 WORD				wOption		I:BMP表示オプション
*												0x0001がONなら原寸表示
*												0x0002がONなら透過色指定有り
*												0x0004がONなら中央表示
* @return int	 0 : 表示成功
*				-1 : 表示失敗
*
* @see PNLDispBak IPSSDispImageFile
* @note [NSV5]ｽﾄﾚｯﾁ処理組込み(r->XMinとr->XMax、r->YMinとr->YMaxが同じときは、ｽﾄﾚｯﾁなし)<BR>
* @note [NSV5]透過色設定処理組み込み(オプションパラメータ追加)<BR>
* @note [NSV6]指定範囲中央に原寸表示するオプションに対応<BR>
*
* @todo 1.	2007.06.26 [NSV700] BMPキャッシュ方法改善 <BR>
* @todo 2.	2007.09.14 最大ファイル文字数より長いファイル名の場合キャッシュせず表示する<BR>
*/
int DrawBmp_SaveMem( AGSWINDOW_SYS *agsGS, LPSTR cFname, rect *rOrg, WORD wOption){
	
	GFX_DMAP	*ImgDmap=NULL;
	short		nData=0;
	short		nCnt=0;
	int			nRet=0;
	error_code	ec=0;
	GFX_RGB		rgbTrans={0};
	
	BOOL 		bRealSize = 0;		// 画像ﾌｧｲﾙの表示ﾌﾗｸﾞ
	rect		r = {0};				// 描画範囲
	
	/* パラメータチェック */
	if( (agsGS==NULL) || (cFname==NULL) || (rOrg==NULL) ){ return -1; }
	r = *rOrg;
	
	//[NSV5]ｽﾄﾚｯﾁするかどうか検査
	if(	((r.Xmin == r.Xmax) && (r.Ymin == r.Ymax)) ||
		(wOption & IMG_DRAW_REALSIZE)              ){
		bRealSize = 1;		// 画像ファイルに記録されているサイズで展開
	} else {
		bRealSize = 0;		// 画像ファイルに記録されているサイズを指定矩形サイズに合わせて展開
	}
	
	/* 既にDMAPに展開済みなら表示して終了 */
	/* NSV6:中央表示オプションに対応      */
	if( wOption & IMG_DRAW_CENTER ){
		nData = GetImgMem( agsGS, cFname, &ImgDmap, 1, &r, &rgbTrans );
		if( nData >= 0 ){
			if( (ImgDmap->width  <= (r.Xmax-r.Xmin)) &&
				(ImgDmap->height <= (r.Ymax-r.Ymin)) ){
				r.Xmin += ((r.Xmax-r.Xmin) - ImgDmap->width)  / 2;
				r.Ymin += ((r.Ymax-r.Ymin) - ImgDmap->height) / 2;
				r.Xmax  = r.Xmin + ImgDmap->width;
				r.Ymax  = r.Ymin + ImgDmap->height;
			}else{
				/* ｽﾄﾚｯﾁ有りではみ出すｻｲｽﾞならばｽﾄﾚｯﾁ表示する */
				if( bRealSize==0 ){
					nData = GetImgMem( agsGS, cFname, &ImgDmap, 0, &r, &rgbTrans );
				}
			}
		}
	}else{
		nData = GetImgMem( agsGS, cFname, &ImgDmap, bRealSize, &r, &rgbTrans );
	}
	
	if( nData >= 0 ){
		/* NSV5:透過色有りならセットする */
		if( (wOption & IMG_DRAW_TRANS) && (rgbTrans!=0xFFFFFFFF) ){
			SetTransRGB( agsGS, rgbTrans );
		}
		DispPixel16Dmap( agsGS, ImgDmap, &r );
		/* NSV5:透過色設定をリセットする */
		ResetTransRGB( agsGS );
		return( 0 );
	} else {
		/// キャッシュできない
		return( -1 );
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawJpg_SaveMemの説明<BR>
*   JPEGﾌｧｲﾙが画像管理領域に登録されているか検索する。<BR>
*   画像管理領域登録済みであればDMAPを取得して表示する<BR>
*   未登録ならJPEGﾌｧｲﾙを読み込んでDMAP展開して画像管理領域に登録して表示する<BR>
*
* @param	 AGSWINDOW_SYS*		agsGS		I:Genifaハンドル
* @param	 LPTSTR				cFname		I:JPEGファイル名
* @param	 rect*				rOrg		I:表示矩形位置・サイズ
* @param	 WORD				wOption		I:JPEG表示オプション
*												0x0001がONなら原寸表示
*
* @return int	 0 : 表示成功
*				-1 : 表示失敗
*
* @see PNLDispBak IPSSDispImageFile
* @note [NSV5]ｽﾄﾚｯﾁ処理組込み(r->XMinとr->XMax、r->YMinとr->YMaxが同じときは、ｽﾄﾚｯﾁなし)
* @note [NSV6]パラメータにオプション設定追加し原寸表示指定に対応<BR>
*				(透過色指定、中央表示指定はNS内JPEG表示時に使用していないため未対応)
*/
int DrawJpg_SaveMem( AGSWINDOW_SYS *agsGS, LPSTR cFileName, rect *rOrg, WORD wOption ){
	FILE*			input_file;		/* JPEGFILE */
	JPG_CONTEXT_ID	jpgctx;			/* JPEGコンテキスト */
	path_id			filenum;		/* ファイルのパス番号 */
	u_int32			jmem_size;		/* ファイル展開用のメモリサイズ */
	u_char			*jsrcmem;		/* ファイル展開用のメモリへのポインタ */
	GFX_DMAP		*dmap;			/* JPEG展開用のドローマップ */
	u_int32			palettesize;	/* ドローマップのパレットサイズ */
	error_code		err;			/* エラーコード格納用 */
	error_code		ec;
	int				scan_num=0;
	BOOLEAN			ms=FALSE;
	
	GFX_DMAP	*ImgDmap;
	short		nData;
	short		nCnt;
	int			nRet;
	GFX_RGB		rgbDmy;
	
	GFX_DIMEN	win_w = 0;
	GFX_DIMEN	win_h = 0;
	
	BOOL 		bRealSize = 0;		// 画像ﾌｧｲﾙの表示ﾌﾗｸﾞ
	rect		r;					// 描画範囲
	
	/* パラメータチェック */
	if( (agsGS==NULL) || (cFileName==NULL) || (rOrg==NULL) ){ return -1; }
	memcpy( &r, rOrg, sizeof(rect) );
	
	if(	((r.Xmin == r.Xmax) && (r.Ymin == r.Ymax)) ||
		(wOption & IMG_DRAW_REALSIZE)              ){
		bRealSize = 1;		// 画像ファイルに記録されているサイズで展開
	} else {
		bRealSize = 0;		// 画像ファイルに記録されているサイズを指定矩形サイズに合わせて展開
	}
	
	/* 既にDMAPに展開済みなら表示して終了 */
	nData = GetImgMem( agsGS, cFileName, &ImgDmap, bRealSize, &r, &rgbDmy );
	if( nData >= 0 ){
		DispPixel16Dmap( agsGS, ImgDmap, &r );
		return  0 ;
	} else {
		/// キャッシュできない
		return -1;
	}
}

#endif

