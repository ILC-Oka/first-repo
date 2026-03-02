// ============================================================================
// @(h) IPSSContents.cpp		NS_Ver7.0	( 2007.02.05 s.okui )

// ============================================================================
// @(s) マルチコンテンツ機能に関する関数群
//  

// ============================================================================

// ============================================================================

#include "IPSSCommonInclude.h"
#undef DM_COPY					/* windef.hで定義されている */
//#include <sg_codes.h>
//#include <srvcb.h>
//#include <ctype.h>
//#include "unix\stat.h"
#include "sys/stat.h"
//#include <run.h>
#include <pnltable.h>
//#include <ipssrun.h>

#include "BmpOs9.h"
//#include <MAUI/maui_jpg.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX

#define JPGCOLORNUM	32768			/* 色数 Ver4=32768色 */

#endif

/**
 プロエジェクトの文字列テーブルファイルからファイルオフセット情報を取得し,
 PANEL_RUN_GLOBALに保持する。

 @param	pprgGlobal <BR>
		I : RUN共通外部変数
 @param	nLangNum <BR>
		I : 銘板番号
 @return	short <BR>
				1 : オープン成功／オープン済み <BR>
				0 : ファイル無し <BR>
				-1: オープン失敗 <BR>

 @note	2010.01.29 [NSV823B] 文字列テーブル高速化 新規作成

 @todo 1.	2010.08.23 [APT10-013]文字列テーブルに間が空いていると銘板切換で文字列が表示されなくなる件に対応
*/
static short MakeOffsetContents( PPANEL_RUN_GLOBAL pprgGlobal, WORD nLangNum )
{
	short nRet = 0;
	PANEL_CONTENTS_HEAD		ContentsHead = {0};				//  テーブルヘッダ情報構造体
	PPANEL_CONTENTSID_OFFSETINFO pContentsOffset = NULL;
#ifdef	NB_V1
	WORD ContentsNum = 0;			// 表示中銘板におけるコンテンツの数（最大10000）
	WORD TopContentsNum = 0;		// コンテンツIDに対応する銘板文字列の数
	PANEL_CONTENTS_OFFSET TempInfo = {0};
#endif

	FILE* fp = pprgGlobal->getcontents();
	if (fp == NULL) {
		return -1;
	}
	IPSSfseek( fp, 0, FILE_BEGIN );

	// コンテンツオフセット情報のアロケート
#ifdef _LINUX
	if (get_PANEL_CONTENTS_HEAD(&ContentsHead, fp) != 1) {
		return -1;
	}
	chg_PANEL_CONTENTS_HEAD(&ContentsHead);
#else
	if (IPSSfread(&ContentsHead, sizeof(PANEL_CONTENTS_HEAD), 1, fp) != 1) {
		return -1;
	}
#endif

	if (ContentsHead.dwNum == 0){
		return 0;
	}

	pContentsOffset = (PPANEL_CONTENTSID_OFFSETINFO)calloc( PANEL_CONTENTS_MAX_NUM, sizeof( PANEL_CONTENTSID_OFFSETINFO ) );
	if( !pContentsOffset ){
		goto END_READ_ERROR;
		nRet = -2;
	}

	// オフセット情報読み出し
#ifdef	NB_V1
	ContentsNum = 0;			// 表示中銘板におけるコンテンツの数（最大10000）
	TopContentsNum = 0;		// コンテンツIDに対応する銘板文字列の数
	TempInfo = {0};
#else
	WORD ContentsNum = 0;			// 表示中銘板におけるコンテンツの数（最大10000）
	WORD TopContentsNum = 0;		// コンテンツIDに対応する銘板文字列の数
	PANEL_CONTENTS_OFFSET TempInfo = {0};
#endif

	for (int i = 0; i < ContentsHead.dwNum; i++)
	{
#ifdef _LINUX
		if (get_PANEL_CONTENTS_OFFSET((void*)&TempInfo, fp) != 1) {
			goto END_READ_ERROR;
			nRet = -1;
		}
		chg_PANEL_CONTENTS_OFFSET((void*)&TempInfo);
#else
		if (IPSSfread(&TempInfo, sizeof(PANEL_CONTENTS_OFFSET), 1, fp) != 1) {
			goto END_READ_ERROR;
			nRet = -1;
		}
#endif

		//todo 1. 登録されているコンテンツID全ての情報を保存するようにする。
		//        ただし、現在の銘板番号に該当するデータがなければオフセットと数を「0」にしておく
		// コンテンツIDごとにオフセット情報先頭を保持する ※txttable.cfgのファイル構造を参照のこと
		if( i == 0 ){
			// 先頭のオフセット保存
			pContentsOffset[ContentsNum].wID = TempInfo.wNo;					//< コンテンツID設定
			pContentsOffset[ContentsNum].dwOffset = 0;							//< 表示中銘板におけるコンテンツ情報へのオフセット初期化
#ifdef _LINUX
			pContentsOffset[ContentsNum].dwTopOffset = SZ_PANEL_CONTENTS_HEAD;	//< コンテンツIDごとの先頭オフセット保存
#else
			pContentsOffset[ContentsNum].dwTopOffset = sizeof( PANEL_CONTENTS_HEAD );
#endif
			pContentsOffset[ContentsNum].wContentsNum = 0;						//< コンテンツIDに対応する銘板数初期化(保存用)
			ContentsNum = 1;													//< 登録されているコンテンツID数初期化
			TopContentsNum = 1;													//< コンテンツIDに対応する銘板数初期化（カウント用）
		}else{
			// コンテンツIDが変わったら、対象IDを次のIDに変更する
			if( pContentsOffset[ContentsNum - 1].wID != TempInfo.wNo ){
				// 最大数分登録済みならエラーとする
				if( ContentsNum > PANEL_CONTENTS_MAX_NUM ){
					goto END_READ_ERROR;
					nRet = -3;
				}
				// 新規コンテンツID情報保存
				pContentsOffset[ContentsNum].wID = TempInfo.wNo;				//< コンテンツID設定
				pContentsOffset[ContentsNum].dwOffset = 0;						//< 表示中銘板におけるコンテンツ情報へのオフセット初期化
				pContentsOffset[ContentsNum].wContentsNum = 0;					//< コンテンツIDに対応する銘板数初期化
				// コンテンツIDごとにオフセット先頭を計算しセットする
				pContentsOffset[ContentsNum].dwTopOffset =
						pContentsOffset[ContentsNum - 1].dwTopOffset + sizeof( PANEL_CONTENTS_OFFSET ) * TopContentsNum;
				// 前回検索していたコンテンツIDに、カウントしていた銘板数を保存
				pContentsOffset[ContentsNum - 1].wContentsNum = TopContentsNum;

				ContentsNum++;
				TopContentsNum = 1;												//<該当IDに設定されている銘板数インクリメント
			}else{
				// コンテンツIDに対応する銘板文字列の数をカウントする
				TopContentsNum++;
			}
		}
		// 読み出したオフセット情報の銘板番号と表示する銘板番号が一致していたら保持する。
		if( TempInfo.wLangNo == nLangNum ){
			pContentsOffset[ContentsNum - 1].dwOffset = TempInfo.dwOffset;
		}
	}

	//todo 1. 最後にカウントしていたコンテンツIDの登録銘板数を保存
	if (0 != ContentsNum) {
		pContentsOffset[ContentsNum - 1].wContentsNum = TopContentsNum;		//<該当IDに登録されている銘板数を保存
	}

	// PANEL_RUN_GLOBALにて保持し、表示時に使用する
	pprgGlobal->setContentsOffsetInfo( pContentsOffset );
	pprgGlobal->setContentsNum( ContentsNum );
	return 0;

END_READ_ERROR:
	IPSS_MEM_FREE( pContentsOffset );
	return nRet;
}

/**
 PANEL_RUN_GLOBALに確保してあるコンテンツオフセット情報（pContentsOffsetInfo）から、
 表示する銘板番号の文字列テーブルのオフセット情報を読み直す。
 読み出したオフセット情報はすでに保持してある情報pContentsOffsetInfoに上書きする。（保持してある情報は解放しない）

 @param	pprgGlobal <BR>
		I : RUN共通外部変数 <BR>
 @param	nLangNum <BR>
		I : 銘板番号

 @return	short <BR>
				1 : オープン成功／オープン済み <BR>
				0 : ファイル無し <BR>
				-1: オープン失敗 <BR>

 @note	2010.01.29 [NSV823B] 文字列テーブル高速化 新規作成
*/
short IPSSReadAgainContents( void* pHandle, const WORD nLangNum )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	if( !pprgGlobal ){
		return -1;
	}
	return PNLReadAgainContents( pprgGlobal, nLangNum );
}

/**
 PANEL_RUN_GLOBALに確保してあるコンテンツオフセット情報（pContentsOffsetInfo）から、
 表示する銘板番号の文字列テーブルのオフセット情報を読み直す。
 読み出したオフセット情報はすでに保持してある情報pContentsOffsetInfoに上書きする。
 （保持してある情報は解放しない）

 @param	pHandle <BR>
		I : ハンドル <BR>
 @param	nLangNum <BR>
		I : 銘板番号

 @return	short <BR>
				1 : オープン成功／オープン済み <BR>
				0 : ファイル無し <BR>
				-1: オープン失敗 <BR>

 @note	2010.01.29 [NSV823B] 文字列テーブル高速化 新規作成

 @todo 1.	2010.08.23 [APT10-013]文字列テーブルに間が空いていると銘板切換で文字列が表示されなくなる件に対応
*/
short PNLReadAgainContents( PPANEL_RUN_GLOBAL pprgGlobal, const WORD nLangNum )
{
	FILE							*fp					= NULL;
	PANEL_CONTENTS_HEAD				ContentsHead		= {0}; //  テーブルヘッダ情報構造体
	PPANEL_CONTENTSID_OFFSETINFO	pContentsOffsetInfo	= NULL;
	short 							nRet				= 0;

	if( !pprgGlobal ){
		return -1;
	}

	fp  = pprgGlobal->getcontents();
	if( !fp ){
		return -1;
	}

	pContentsOffsetInfo = ( PPANEL_CONTENTSID_OFFSETINFO )pprgGlobal->getContentsOffsetInfo();
	if( !pContentsOffsetInfo ){
		return -1;
	}

	IPSSfseek( fp, 0, FILE_BEGIN );

	// コンテンツヘッダの読み出し
#ifdef _LINUX
	if (get_PANEL_CONTENTS_HEAD(&ContentsHead, fp) != 1) {
		return -1;
	}
	chg_PANEL_CONTENTS_HEAD(&ContentsHead);
#else
	if (IPSSfread(&ContentsHead, sizeof(PANEL_CONTENTS_HEAD), 1, fp) != 1) {
		return -1;
	}
#endif

	if (ContentsHead.dwNum == 0){
		return 0;
	}

	// オフセット情報読み出し
	// コンテンツIDごとに表示する銘板の情報を取得する。
	PANEL_CONTENTS_OFFSET TempInfo = {0};
	// todo 1. コンテンツIDごとのオフセット情報を読み替える
	WORD ContentsNum = pprgGlobal->getContentsNum();
	for(WORD i = 0; i <	ContentsNum ; i++){
		// todo 1. コンテンツIDごとの先頭から読み込み
		IPSSfseek(fp, pContentsOffsetInfo[i].dwTopOffset, FILE_BEGIN);

#ifdef _LINUX
		if (get_PANEL_CONTENTS_OFFSET((void*)&TempInfo, fp) != 1) {
			return -1;
		}
		chg_PANEL_CONTENTS_OFFSET((void*)&TempInfo);
#else
		if (IPSSfread(&TempInfo, sizeof(PANEL_CONTENTS_OFFSET), 1, fp) != 1) {
			return -1;
		}
#endif

		// 読み出したオフセット情報の銘板番号と表示する銘板番号が一致していたら保持する。
		if( TempInfo.wLangNo == nLangNum ){
			// todo 1. 変更するのはオフセットのみ（ID、IDの先頭オフセット、IDに該当する銘板数は変わらない）
			pContentsOffsetInfo[i].dwOffset = TempInfo.dwOffset;
		}else{
			// todo 1. オフセットは「0」初期化しておく
			pContentsOffsetInfo[i].dwOffset = 0;
			// 見つからない場合、コンテンツIDに対応するオフセット情報を全て銘板番号でチェックする
			for(int s = 0; s  <  pContentsOffsetInfo[i].wContentsNum ; s++){
				// todo 1. 参照する配列は固定
				IPSSfseek( fp, pContentsOffsetInfo[i].dwTopOffset + sizeof( PANEL_CONTENTS_OFFSET ) * s, FILE_BEGIN );
#ifdef _LINUX
				if (get_PANEL_CONTENTS_OFFSET((void*)&TempInfo, fp) != 1) {
					// todo 1. 参照する配列は固定
					pContentsOffsetInfo[i].dwOffset = 0;
					return -1;
				}
				chg_PANEL_CONTENTS_OFFSET((void*)&TempInfo);
#else
				if (IPSSfread(&TempInfo, sizeof(PANEL_CONTENTS_OFFSET), 1, fp) != 1) {
					// todo 1. 参照する配列は固定
					pContentsOffsetInfo[i].dwOffset = 0;
					return -1;
				}
#endif
				// todo 1. 変更するのはオフセットのみ（ID、IDの先頭オフセット、IDに該当する銘板数は変わらない）
				if( TempInfo.wLangNo == nLangNum ){
					pContentsOffsetInfo[i].dwOffset = TempInfo.dwOffset;
					break;
				}
			}
		}
	}

	return 0;
}
//////////////////////////////////////////////////////////////////////////////
/**
 IPSSOpenContents <BR>
 コンテンツファイル（文字列／画像テーブル）をオープンし、共通外部変数にファイルポインタをセットする <BR>
 既にオープンされていれば、オープンを行わない <BR>

 @param	void*				pHandle <BR>
									I : ハンドル <BR>
 @param	WORD				nTableType <BR>
									I : コンテンツが画面か、プロジェクトのものか <BR>
										PANEL_CONTENTS_PROJECT(0)	:プロジェクト <BR>
										PANEL_CONTENTS_SCREEN(1)	:画面 <BR>
 @para	WORD				nPage	<BR>
									I : 画面番号(画面の場合のみ0-3999/ｼｰﾄ0：4096～ｼｰﾄ32：4127)<BR>
 @return	short <BR>
				1 : オープン成功／オープン済み <BR>
				0 : ファイル無し <BR>
				-1: オープン失敗 <BR>
				-2: オフセット情報読み出し失敗

 @note		2007.02.05 [NSV700]新規作成 <BR>

 @todo 1.	2007.03.24 仕様変更により引数にnTableTypeを追加 <BR>
 @todo 2.	2010.01.22 [NSV823B] コンテンツオフセット情報をメモリに展開する。
*/
short IPSSOpenContents( void* pHandle, WORD nTableType, WORD nPage )
{
	PPANEL_RUN_GLOBAL pprgGlobal	=	NULL;	//　クライアントウィンドウ
	FILE* fp						=	NULL;	//　ファイルポインタ
	TCHAR szFilePath[MAX_PATH+1]	=	{0};	//　ファイルパス
	TCHAR szFileName[MAX_PATH+1]	=	{0};	//	ファイル名
	CHAR cFileName[MAX_PATH+1]		=	{0};	//	マルチバイトファイル名
	WORD nAttrType					=	0;		//  画面のテープ
	TCHAR szMode[2+1]				=   {0};

	if (pHandle == NULL) {
		return -1;
	}
	pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();
	if (pprgGlobal == NULL) {
		return -1;
	}

	_stprintf(szMode, _T("rb"));
	if (nTableType == PANEL_CONTENTS_PROJECT) {	// プロジェクト
		fp = pprgGlobal->getcontents();
		if (fp != NULL) {
			return 1;
		}
		_stprintf(szFileName, CONTENTS_TXT_PATH_FNAME);
#ifdef _LINUX
		CHAR cFileName[MAX_PATH+1] = {0};
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szFileName,
							-1, (LPSTR)cFileName, MAX_PATH + 1, NULL, NULL);
		_stprintf(szFilePath, "%s", FromPathCheck(cFileName, -1) );
#else
		_stprintf(szFilePath, _T("%s\\%s"), IPSSGetProjectPath(pHandle), szFileName);
#endif
		
		//	ファイルオープン
		fp = IPSSfopen(szFilePath, szMode);
		if (fp == NULL) {
			return 0;
		}
		//　プロジェクトの文字列テーブルファイルのポインタをセット
		pprgGlobal->setcontents(fp);
		
		// todo 2. コンテンツオフセット情報をメモリに展開する。
		if( 0 != MakeOffsetContents( pprgGlobal, pprgGlobal->getlanguage() ) ){
			return -2;
		}
		
	} else {									// 画面
		_stprintf(szFileName, CONTENTS_SCREEN_TXT_PATH_FNAME, nPage);
#ifdef _LINUX
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szFileName,
							-1, (LPSTR)cFileName, MAX_PATH + 1, NULL, NULL);
		_stprintf(szFilePath, "%s", FromPathCheck(cFileName, -1) );

#else
		_stprintf(szFilePath, _T("%s\\%s"), IPSSGetProjectPath(pHandle), szFileName);
#endif

		if (nPage >= PAGE_EXTSHEET_MIN && nPage <= PAGE_EXTSHEET_MAX) {	// シートの場合
			nAttrType = PAGE_ATTRIBUTE_SHEET;
		} else {
			if (PNLIsPopupPage(pprgGlobal->getprojectdata(), nPage)) { 	// ﾎﾟｯﾌﾟｱｯﾌﾟ画面の場合
				nAttrType = PAGE_ATTRIBUTE_POPUP;
			} else {					// ベース画面
				nAttrType = PAGE_ATTRIBUTE_BASE;
			}			
		}	

		fp = pprgGlobal->getscreencontents( nPage, nAttrType);
		if (fp != NULL) {
			return 1;
		}

		//	ファイルオープン
		fp = IPSSfopen(szFilePath, szMode);
		if (fp == NULL) {
			return 0;
		}
		
		pprgGlobal->setscreencontents(fp, nPage, nAttrType);
	}

	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSCloseContents <BR>
 * 共通外部変数で保持しているコンテンツファイル（文字列／画像テーブル）をクローズする <BR>
 * @param	void*				pHandle <BR>
 *									I : 部品ハンドル <BR>
 * @param	WORD				nTableType <BR>
 *									I : コンテンツが画面か、プロジェクトのものか <BR>
 *										PANEL_CONTENTS_PROJECT(0)	:プロジェクト <BR>
 *										PANEL_CONTENTS_SCREEN(1)	:画面 <BR>
 * @para	WORD				nPage	<BR>
 *									I : 画面番号(画面の場合のみ0-3999)<BR>
 @return	short <BR>
 *				1 : クローズ成功／クローズ済み <BR>
 *				-1: クローズ失敗 <BR>
 *
 * @note	2007.02.05 [NSV700]新規作成 <BR>
 * @todo 1.	2007.03.24 仕様変更により引数にnTableTypeを追加 <BR>
 * @todo 2.	2010.01.22 [NSV823B] コンテンツオフセット情報を解放する。
 */
short IPSSCloseContents( void* pHandle, WORD nTableType, WORD nPage )
{
	PPANEL_RUN_GLOBAL pprgGlobal	=	NULL;	//　クライアントウィンドウ
	FILE*   fp						=	NULL;	//　ファイルポインタ
	WORD nAttrType					=	0;		//  画面のテープ
	int		i						=	0;

	if (pHandle == NULL) {
		return -1;
	}
	pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();
	if (pprgGlobal == NULL) {
		return -1;
	}

	if (nTableType == PANEL_CONTENTS_PROJECT) {	// プロジェクト
		/// 画面コンテンツ開放
		pprgGlobal->freescreencontents(PANEL_CONTENTS_PROJECT);
		/// プロジェクトコンテンツ開放
		fp = pprgGlobal->getcontents();
		if (fp == NULL) {
			return 1;
		}
		if (fclose(fp) != 0) {
			return -1;
		}
		pprgGlobal->setcontents(NULL);

		// todo 2.
		if (NULL != pprgGlobal->getContentsOffsetInfo()) {
			free(pprgGlobal->getContentsOffsetInfo());
			pprgGlobal->setContentsOffsetInfo(NULL);

		}

	} else {									// 画面
		if (nPage >= PAGE_EXTSHEET_MIN && nPage <= PAGE_EXTSHEET_MAX) {	// シートの場合
			nAttrType = PAGE_ATTRIBUTE_SHEET;
		} else {
			if (PNLIsPopupPage(pprgGlobal->getprojectdata(), nPage)) { 	// ﾎﾟｯﾌﾟｱｯﾌﾟ画面の場合
				nAttrType = PAGE_ATTRIBUTE_POPUP;
			} else {					// ベース画面
				nAttrType = PAGE_ATTRIBUTE_BASE;
			}			
		}	

		fp = pprgGlobal->getscreencontents(/*nContentsType,*/ nPage, nAttrType);
		if (fp == NULL) {
			return 1;
		}
		
		// ポップアップはsetscreencontentsで破棄
		if( nAttrType != PAGE_ATTRIBUTE_POPUP ){
			if (fclose(fp) != 0) {
				return -1;
			}
			fp = NULL;
		}

		pprgGlobal->setscreencontents( NULL, /*nContentsType,*/ nPage, nAttrType );
	}
	
	return 1;
}

/// コンテンツID検索bsearch用
extern "C" int contentsID_search(const void *poffset1, const void *poffset2)
{
	PANEL_CONTENTSID_OFFSETINFO pp1  = *( PPANEL_CONTENTSID_OFFSETINFO )poffset1;
	PANEL_CONTENTSID_OFFSETINFO pp2  = *( PPANEL_CONTENTSID_OFFSETINFO )poffset2;

	if (pp1.wID < pp2.wID) {
		return -1;
	} else if (pp1.wID > pp2.wID) {
		return 1;
	} else {
		return 0;
	}
}

/**
 指定のコンテンツのオフセット位置を取得する <BR>

 @param	pHandle <BR>
		I : 部品ハンドル <BR>
 @param	pdwOffset <BR>
		O : コンテンツ情報格納オフセット位置 <BR>
 @param	nContentsType <BR>
		I : 種別 <BR>
			PANEL_CONTENTS_STRING(0)	:文字列 <BR>
			PANEL_CONTENTS_IMAGE(1)		:画像 <BR>
 @param	nTableType <BR>
		I : コンテンツが画面か、プロジェクトのものか <BR>
			PANEL_CONTENTS_PROJECT(0)	:プロジェクト <BR>
			PANEL_CONTENTS_SCREEN(1)	:画面 <BR>
 @param	wID <BR>
		I : ID(指定コンテンツID) <BR>
 @param	wType <BR>
		I : 番号(未使用) <BR>
 @param	wLang <BR>
		I : 言語番号(0-15) <BR>
 @param	nPage <BR>
		I : 画面番号(0-3999/ｼｰﾄ0：4096～ｼｰﾄ32：4127) <BR>
 @return	short <BR>
		1 : 指定のコンテンツ有り <BR>
		0 : 指定のコンテンツ無し <BR>
		-1: ファイル操作エラー <BR>
		-2: メモリ不足 <BR>

 @note		2007.02.05 [NSV700]新規作成 <BR>

 @todo 1.	2010.01.29 [NSV823B] 文字列テーブル表示高速化 検索をバイナリサーチに変更
 */
short IPSSOffsetContents( void* pHandle, DWORD* pdwOffset, WORD nContentsType, WORD nTableType,
						 WORD wID, WORD wType, WORD wLang, WORD nPage )
{

	PPANEL_RUN_GLOBAL		pprgGlobal		=	NULL;	//　クライアントウィンドウ
	PANEL_CONTENTS_HEAD		ContentsHead;				//  テーブルヘッダ情報構造体
	PPANEL_CONTENTS_OFFSET	pContentsOffset	=	NULL;	//  コンテンツオフセット情報構造体のポインタ
	PPANEL_CONTENTSID_OFFSETINFO pContentsOffsetInfo	=	NULL;	//  高速化用コンテンツオフセット情報構造体のポインタ
	FILE*					fp				=	NULL;	//　ファイルポインタ
	WORD nAttrType							=	0;		//  画面のテープ
	DWORD					i				=	0;
	DWORD					j				=	0;

	if (pdwOffset == NULL || pHandle == NULL) {
		return -2;
	}

	pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();
	if (pprgGlobal == NULL ) {
		return -2;
	}

	if (nTableType == PANEL_CONTENTS_PROJECT) {
		// todo 1. 取得処理を高速化
		pContentsOffsetInfo = ( PPANEL_CONTENTSID_OFFSETINFO )pprgGlobal->getContentsOffsetInfo();
		if(!pContentsOffsetInfo){
			return -1;
		}

		PANEL_CONTENTSID_OFFSETINFO ContensOffset ={0};
		ContensOffset.wID = wID;
		PPANEL_CONTENTSID_OFFSETINFO Result = ( PPANEL_CONTENTSID_OFFSETINFO )bsearch( &ContensOffset, pContentsOffsetInfo,
										pprgGlobal->getContentsNum(), sizeof( PANEL_CONTENTSID_OFFSETINFO ), contentsID_search );
		if( !Result ){
			*pdwOffset = 0;
			return -1;
		}else{
			*pdwOffset = Result->dwOffset;
			return 1;
		}

	} else {
		if (nPage >= PAGE_EXTSHEET_MIN && nPage <= PAGE_EXTSHEET_MAX) {	// シートの場合
			nAttrType = PAGE_ATTRIBUTE_SHEET;
		} else {
			if (PNLIsPopupPage(pprgGlobal->getprojectdata(), nPage)) { 	// ﾎﾟｯﾌﾟｱｯﾌﾟ画面の場合
				nAttrType = PAGE_ATTRIBUTE_POPUP;
			} else {					// ベース画面
				nAttrType = PAGE_ATTRIBUTE_BASE;
			}
		}	
		fp = pprgGlobal->getscreencontents( nPage, nAttrType );
	}

	if (fp == NULL) {
		return -1;
	}

	// コンテンツヘッダ読み出し
	IPSSfseek(fp, 0, FILE_BEGIN);
#ifdef _LINUX
	if (get_PANEL_CONTENTS_HEAD(&ContentsHead, fp) != 1) {
		return -1;
	}
	chg_PANEL_CONTENTS_HEAD(&ContentsHead);
#else
	if (IPSSfread(&ContentsHead, sizeof(PANEL_CONTENTS_HEAD), 1, fp) != 1) {
		return -1;
	}
#endif

	if (ContentsHead.dwNum == 0){
		return 0;
	}
	
	pContentsOffset = (PPANEL_CONTENTS_OFFSET)malloc( sizeof(PANEL_CONTENTS_OFFSET)* ContentsHead.dwNum);	//[NSV3 Porting] memory allocation
	if (pContentsOffset == NULL) {
		return -2;
	}
	
	memset(pContentsOffset, 0, sizeof(PANEL_CONTENTS_OFFSET) * ContentsHead.dwNum);		//[NSV3 Porting]
	// IDと銘板番号が一致するコンテンツオフセット情報読み出し
	for (i = 0; i < ContentsHead.dwNum; i++)
	{
#ifdef _LINUX
		if (get_PANEL_CONTENTS_OFFSET((void*)&pContentsOffset[i], fp) != 1) {
			free(pContentsOffset);		//[NSV3 Porting]
			pContentsOffset = NULL;		//[NSV3 Porting]
			return -1;
		}
		chg_PANEL_CONTENTS_OFFSET((void*)&pContentsOffset[i]);
#else
		if (IPSSfread(&pContentsOffset[i], sizeof(PANEL_CONTENTS_OFFSET), 1, fp) != 1) {
			IPSS_MEM_FREE( pContentsOffset );
			return -1;
		}
#endif

		if ((wID == pContentsOffset[i].wNo) && (wLang == pContentsOffset[i].wLangNo))
		{
 			*pdwOffset = pContentsOffset[i].dwOffset;
			free(pContentsOffset);		//[NSV3 Porting]

			return 1;
		}
	}

	free(pContentsOffset);		//[NSV3 Porting]

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSGetContents <BR>
 * 指定のコンテンツを取得する <BR>
 * @param	void*				pHandle <BR>
 *									I : ハンドル <BR>
 * @param	short				nContentsType <BR>
 *									I : 種別 <BR>
 *										PANEL_CONTENTS_STRING(0)	:文字列 <BR>
 *										PANEL_CONTENTS_IMAGE(1)		:画像 <BR>
 * @param	short				nTableType <BR>
 *									I : コンテンツが画面か、プロジェクトのものか <BR>
 *										PANEL_CONTENTS_PROJECT(0)	:プロジェクト <BR>
 *										PANEL_CONTENTS_SCREEN(1)	:画面 <BR>
 * @param	WORD				wID <BR>
 *									I : ID(指定コンテンツID) <BR>
 * @param	WORD				wType <BR>
 *									I : 番号(未使用) <BR>
 * @param	WORD				wLang <BR>
 *									I : 言語番号(0-15) <BR>
 * @para	WORD				nPage	<BR>
 *									I : 画面番号(画面の場合のみ0-3999)<BR>
 * @return	TCHAR* <BR>
 *				!NULL : コンテンツのポインタ(本関数でアロケートしたポインタ。使用後開放すること) <BR>
 *				NULL  : 該当コンテンツ無し／取得エラー <BR>
 *
 * @note	2007.02.05 [NSV700]新規作成 <BR>
 * @todo 1.	2007.03.24 仕様変更により引数にnTableTypeを追加 <BR>
 */
TCHAR* IPSSGetContents( void* pHandle, short nContentsType, short nTableType, 
					   WORD wID, WORD wType, WORD wLang, WORD nPage )
{
    PPANEL_RUN_GLOBAL		pprgGlobal		=	NULL;	//　クライアントウィンドウ
	PANEL_CONTENTS_INFO 	ContentsInfo;
	DWORD 					dwOffSet 		= 	0;
	short 					nRet			=	0;
	short 					i				=	0;	
	FILE* 					fp				=	NULL;	//　ファイルポインタ
	TCHAR*					pContents		=	NULL;	//  コンテンツ内容
	WORD					nAttrType		=	0;		//  画面のテープ

	if (pHandle == NULL) {
		return NULL;
	}
	
	pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();
	if (pprgGlobal == NULL) {
		return NULL;
	}

	// 指定のコンテンツのオフセット位置を取得する
	nRet = IPSSOffsetContents(pHandle, &dwOffSet, nContentsType, nTableType, wID, wType, wLang, nPage);
	if (nRet != 1 || dwOffSet == 0) {
		return NULL;
	}

	// ファイルポインタの取得
	if (nTableType == PANEL_CONTENTS_PROJECT) {		//　プロジェクトもの
		fp = pprgGlobal->getcontents();
	} else {										//　画面
		if (nPage >= PAGE_EXTSHEET_MIN && nPage <= PAGE_EXTSHEET_MAX) {	// シートの場合
			nAttrType = PAGE_ATTRIBUTE_SHEET;
		} else {
			if (PNLIsPopupPage(pprgGlobal->getprojectdata(), nPage)) { 	// ﾎﾟｯﾌﾟｱｯﾌﾟ画面の場合
				nAttrType = PAGE_ATTRIBUTE_POPUP;
			} else {					// ベース画面
				nAttrType = PAGE_ATTRIBUTE_BASE;
			}			
		}	
		fp = pprgGlobal->getscreencontents(/*nContentsType,*/ nPage, nAttrType);
	}
	if (fp == NULL) {
		return NULL;
	}

	// コンテンツヘッダの読み出し
	IPSSfseek(fp, dwOffSet, FILE_BEGIN);
#ifdef _LINUX
	if (get_PANEL_CONTENTS_INFO(&ContentsInfo, fp) != 1)	{
		return NULL;
	}
	chg_PANEL_CONTENTS_INFO(&ContentsInfo);
#else
	if (IPSSfread(&ContentsInfo, sizeof(PANEL_CONTENTS_INFO), 1, fp) != 1) {
		return NULL;
	}
#endif
	
	if (nContentsType != ContentsInfo.wType) {
		return NULL;
	}
	
	// コンテンツの読み出し
	if (ContentsInfo.wStrLen > 0)
	{
		pContents = ( TCHAR* )calloc( ( ContentsInfo.wStrLen + 1 ), sizeof( TCHAR ) );
		if (pContents == NULL) {
			return NULL;
		}
		
		WCHAR* pzwContents = ( WCHAR* )calloc( ( ContentsInfo.wStrLen + 1 ), sizeof( WCHAR ) );
		if (pzwContents == NULL) {
			IPSS_MEM_FREE(pContents);
			return NULL;
		}
		if (IPSSfread(pzwContents, ContentsInfo.wStrLen*sizeof(WCHAR), 1, fp) != 1){
			IPSS_MEM_FREE(pContents);
			IPSS_MEM_FREE(pzwContents);
			return NULL;
		}
		_tcscpy(pContents, pzwContents);

#ifdef _LINUX
		for (i = 0; i < ContentsInfo.wStrLen; i++){
			IPSSChgEndian16((short*)&pContents[i]);
		}
#endif		

		IPSS_MEM_FREE( pzwContents );
		return pContents;
	}
	return  NULL;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSReleaseContents <BR>
 * コンテンツを解放する <BR>
 * @param	void*				pHandle <BR>
 *									I : ハンドル <BR>
 * @param	TCHAR*				pContents <BR>
 *									I/O : 開放するコンテンツのポインタ。成功した場合NULLで返す <BR>
 * @return	NONE <BR>
 *
 * @note	2007.02.05 [NSV700]新規作成 <BR>
 *
 */
void IPSSReleaseContents( void* pHandle, void** pContents )
{	
	if (pContents != NULL && *pContents != NULL) {
		free(*pContents);
		*pContents = NULL;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSGetContentsInfo <BR>
 * 画面設定のコンテンツ情報を取得する <BR>
 * @param	void*				pHandle <BR>
 *									I : ハンドル <BR>
 * @param	WORD				wPage <BR>
 *									I : 画面番号(4000以下：通常画面/ｼｰﾄ0：4096～ｼｰﾄ32：4127)
 * @param	void* pContentsIf <BR>
 *									O : コンテンツ情報(PPANEL_CONTENTS_IFにキャストして仕使用) <BR>
 * @return	NONE <BR>
 *
 * @note	2007.02.05 [NSV700]新規作成 <BR>
 *
 * @todo 1. 2007.04.27 [NSV700]コンテンツ機能不具合No.014
 *								切換指示のアドレスは制御機能がないで、コンテンツ切り替えアドレスの値が変化される。<BR>
 */
void IPSSGetContentsInfo( void* pHandle, WORD wPage, void* pContentsIf )
{
    PPANEL_RUN_GLOBAL		pprgGlobal	=	NULL;	//　クライアントウィンドウ
	PPANEL_USER_DLL pudData = NULL;
	PPANEL_RUN_WINDOW pprwGlobal = NULL;
	PPAGE_FILE_HEAD_OPTION pOption = NULL;
	PPANEL_CONTENTS_IF pIF = NULL;
	
	if (!pHandle || !pContentsIf) {
		return;
	}

	/* 画面情報取得 */
	pudData = ( PPANEL_USER_DLL )pHandle;
	pprwGlobal = ( PPANEL_RUN_WINDOW )( pudData->getprwGlobal() );

	if( !pprwGlobal ) {
		return;
	}
	if( !pprwGlobal->getpfgpage() ) {
		return;
	}
	
	if( wPage < PAGE_EXTSHEET_MIN ) {
		pOption = pprwGlobal->getpfgpage()->pOption;
	} else {
		pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();
		if (pprgGlobal == NULL) {
			return ;
		}
		pOption = pprgGlobal->getpagefileheadOption((wPage-PAGE_EXTSHEET_MIN));
	}
	/* I/F情報を構築 */
	pIF = ( PPANEL_CONTENTS_IF )pContentsIf;
	if( NULL != pOption )
	{
		pIF->wContents =  pOption->nContents;
		pIF->wAlarm = pOption->nAlarm;
		// @todo 1. 2007.04.27 [NSV700]コンテンツ機能不具合No.014 ↓
		pIF->wContentsControl = pOption->nContentsControl;
		pIF->addrControl = pOption->addrControl;
		// @todo 1. 2007.04.27 [NSV700]コンテンツ機能不具合No.014 ↑
		pIF->wContentsNum = pOption->wContentsNum;
		pIF->wAlarmContents = pOption->wAlarmContents;
		pIF->addrContents = pOption->addrContents;
	}
}


//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSGetContentsImageSize <BR>
 * 画像サイズを取得する <BR>
 * @param	void*				pHandle <BR>
 *									I : 部品ハンドル <BR>
 * @param 	TCHAR* 				szPath <BR>
 * 									I : ファイルパス <BR>
 * @param 	RECT* 				r <BR>
 * 									O : 画像サイズ <BR>
 * @return	BOOL <BR>
 * 				TRUE : 成功 <BR>
 * 				FALSE: 失敗 <BR>
 *
 * @note	2007.02.05 [NSV700]新規作成 <BR>
 *
 */
BOOL IPSSGetContentsImageSize( void* pHandle, TCHAR* szPath, RECT* r )
{
	BOOL	bRet 					= 	FALSE;
	TCHAR	szDrive[_MAX_DRIVE+1]	=	{0};
	TCHAR	szDir[_MAX_PATH+1]		=	{0};
	TCHAR	szFname[_MAX_FNAME+1]	=	{0};
	TCHAR	szExt[_MAX_PATH]		=	{0};
	TCHAR	szBmpExt[_MAX_PATH]		=	{0};
	TCHAR	szJpgExt[_MAX_PATH]		=	{0};
	
	if (!pHandle || !szPath || !r) {
		return FALSE;
	}

	_stprintf(szBmpExt, _T(".BMP"));
	_stprintf(szJpgExt, _T(".JPG"));
	
#ifdef _LINUX
	TCHAR szFilePath [MAX_PATH+1] = {0};
	int   i;
	int iret;
	PNLSplitProjectPath( szFilePath, szFname, szPath );
	//	拡張子を切り離す
	memset( szExt, 0x00, _MAX_EXT*2 );	/* 拡張子領域クリア 2000.12.11 */
	for ( i = lstrlen(szPath) ; i >= 0 ; i-- )
	{
		if ( szPath[i] == '.' ){
			lstrcpy(szExt, &szPath[i] );
			break;
		}
	}
	/* 拡張子が無い場合は処理を行わない 2000.12.11 */
	if ( i<0 ) return 0;
#else
	// パス分解
	_tsplitpath( szPath, szDrive, szDir, szFname, szExt );
#endif

	if (_tcsicmp(szBmpExt, szExt) == 0)	{
		bRet = IPSSGetContentsBmpSize(pHandle, szPath, r);
	} else if (_tcsicmp(szJpgExt, szExt) == 0) {
		bRet = IPSSGetContentsJpegSize(pHandle, szPath, r);
	}

	return bRet;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSGetContentsBmpSize <BR>
 * ビットマップサイズを取得する <BR>
 * @param	void*				pHandle <BR>
 *									I : 部品ハンドル <BR>
 * @param 	TCHAR* 				szPath <BR>
 * 									I : ファイルパス <BR>
 * @param 	RECT* 				r <BR>
 * 									O : 画像サイズ <BR>
 * @return	BOOL <BR>
 * 				TRUE : 成功 <BR>
 * 				FALSE: 失敗 <BR>
 *
 * @note	2007.02.05 [NSV700]新規作成 <BR>
 *
 */
BOOL IPSSGetContentsBmpSize( void* pHandle, TCHAR* szPath, RECT* r )
{
#if 0		//[NSV3 Porting]:
	AGSWINDOW_SYS* agsGS = NULL;
	PNLGetAgs( ((PANEL_USER_DLL*)pHandle)->getprwGlobal() ); 
	agsGS = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getgsGlobal();
	/* パラメータチェック */
	if( (pHandle==NULL) || (szPath==NULL) || (r==NULL) ){ return FALSE; }
#ifdef _LINUX
	GFX_DMAP	*image = NULL;
	char		bmpfilename[_MAX_PATH] = {0};
	error_code	ec = 0;

#ifdef _UNICODE
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szPath, -1, bmpfilename, _MAX_PATH, NULL, NULL );
#else
	_tcscpy(cFileName, szPath);
#endif
	
	ec = gfx_create_dmap(&image, MEM_DEF_SHADE);
	if ( ec != SUCCESS ){
		return FALSE;
	}

	ec = load_bmp_to_dmap( bmpfilename, image, MEM_DEF_SHADE, 1 );
	if ( ec != SUCCESS ){
		/* エラー時のメモリ解放処理追加 2000.11.28 */
		if( image->pixmem ){			/// 指定シェードのメモリを解放する
			mem_sfree(image->pixmem_shade, image->pixmem);
		}
		gfx_destroy_dmap(image);
		return FALSE;
	}

	r->left = 0;
	r->top = 0;
	r->right = image->width;
	r->bottom = image->height;
	/* 終了処理 */
	if( image->pixmem ){			/// 指定シェードのメモリを解放する
		mem_sfree(image->pixmem_shade, image->pixmem);
	}
	gfx_destroy_dmap(image);
#else /* LINUX */
	int nWidth = 0;
	int nHeight = 0;
#ifdef _UNICODE
	GetBitMapSize_unicode( szPath, &nWidth, &nHeight );
#else
	GetBitMapSize( szPath, &nWidth, &nHeight );
#endif
	r->left = 0;
	r->top = 0;
	r->right = nWidth;
	r->bottom = nHeight;
#endif

#endif //0
	return TRUE;
}

/**
 * IPSSGetContentsJpegSize <BR>
 * JPEGサイズを取得する <BR>
 * @param	void*				pHandle <BR>
 *									I : 部品ハンドル <BR>
 * @param 	TCHAR* 				szPath <BR>
 * 									I : ファイルパス <BR>
 * @param 	RECT* 				r <BR>
 * 									O : 画像サイズ <BR>
 * @return	BOOL <BR>
 * 				TRUE : 成功 <BR>
 * 				FALSE: 失敗 <BR>
 *
 * @note	2007.02.05 [NSV700]新規作成 <BR>
 *
 */
BOOL IPSSGetContentsJpegSize( void* pHandle, TCHAR* szPath, RECT* r )
{
#if 0		//[NSV3 Porting]:
	AGSWINDOW_SYS *agsGS = NULL;
	PNLGetAgs( ((PANEL_USER_DLL*)pHandle)->getprwGlobal() ); 
	agsGS = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getgsGlobal();
	if( (pHandle==NULL) || (szPath==NULL) || (r==NULL) ){ return NULL; }
	
#ifdef _LINUX
	FILE*			input_file;		/* JPEGFILE */
	JPG_CONTEXT_ID	jpgctx;			/* JPEGコンテキスト */
	path_id			filenum;		/* ファイルのパス番号 */
	u_int32			jmem_size;		/* ファイル展開用のメモリサイズ */
	u_char			*jsrcmem;		/* ファイル展開用のメモリへのポインタ */
	GFX_DMAP		*dmap;			/* JPEG展開用のドローマップ */
	u_int32			palettesize;	/* ドローマップのパレットサイズ */
	error_code		err;			/* エラーコード格納用 */

	GFX_DMAP	*ImgDmap;
	short		nData;
	short		nCnt;
	int			nRet;
	GFX_RGB		rgbDmy;

	CHAR cFileName[MAX_PATH+1]=	{0};
	
	/* パラメータチェック */
#ifdef _UNICODE
	WideCharToMultiByte( CP_ACP, 0, szPath, -1, cFileName, MAX_PATH+1, NULL, NULL );
#else
	_tcscpy(szMultiPath, szPath);
#endif
	/* JPEG使用初期処理 */
	jpg_init();

	/* JPEGファイルはオープンできる？ */
	if ((input_file = fopen(cFileName, "rb")) == NULL) {
		jpg_term();
		return FALSE;
	}
	
	/* JPEGデータ読出し */
	filenum = _fileno(input_file);
	_os_gs_size(filenum, &jmem_size);
	err = mem_malloc(&jsrcmem, MEM_DEF_SHADE, jmem_size);
	if ( err != SUCCESS ){
		jpg_term();
		return FALSE;
	}
	fread(jsrcmem,jmem_size,1,input_file);	/* メモリへ取り込み */
	fclose(input_file);
	
	/* JPEGコンテキスト作成 */
	err = jpg_create_context(&jpgctx);
	if ( err != SUCCESS ){
		mem_free(jsrcmem);
		jpg_term();
		return FALSE;
	}

	/* jpeg コンテキストへ取り込んだメモリをソースに指定する */
	err = jpg_set_context_source(jpgctx,jsrcmem,jmem_size);
	if ( err != SUCCESS ){
		mem_free(jsrcmem);
		jpg_destroy_context(jpgctx);
		jpg_term();
		return FALSE;
	}
//	err = jpg_read_header(jpgctx,TRUE);		//[NSV3 Porting]: TBD
	if ( err != SUCCESS ){
//		mem_free(jsrcmem);					//[NSV3 Porting]: TBD
//		jpg_destroy_context(jpgctx);		//[NSV3 Porting]: TBD
//		jpg_term();
		return FALSE;
	}

	/* 展開の情報をセット */
//	jpg_set_context_quality(jpgctx,JPGQUALITY);				//[NSV3 Porting]: TBD
//	err = jpg_set_context_color_number(jpgctx,JPGCOLORNUM);	//[NSV3 Porting]: TBD
	if ( err != SUCCESS ){
//		mem_free(jsrcmem);				//[NSV3 Porting]: TBD
//		jpg_destroy_context(jpgctx);	//[NSV3 Porting]: TBD
//		jpg_term();						//[NSV3 Porting]: TBD
		return FALSE;
	}
//	err = jpg_get_context_params(&cinfo,jpgctx);		//[NSV3 Porting]: TBD
	if ( err != SUCCESS ){
//		mem_free(jsrcmem);				//[NSV3 Porting]: TBD
//		jpg_destroy_context(jpgctx);	//[NSV3 Porting]: TBD
//		jpg_term();						//[NSV3 Porting]: TBD
		return FALSE;
	}

	/* Windowのサイズの決定 */
	r->top = 0;
	r->left = 0;
//	r->right = cinfo.output_width;		//[NSV3 Porting]: TBD (cinfo not defined)
//	r->bottom = cinfo.output_height;

	/* JPEG APIの終了処理 */
	mem_free(jsrcmem);				//[NSV3 Porting]: TBD
	jpg_destroy_context(jpgctx);	//[NSV3 Porting]: TBD
	jpg_term();						//[NSV3 Porting]: TBD
#else /* LINUX */
	int nWidth = 0;
	int nHeight = 0;
#ifdef _UNICODE
	GetJpegSize_unicode( szPath, &nWidth, &nHeight );
#else
	GetJpegSize( szPath, &nWidth, &nHeight );
#endif
	r->left = 0;
	r->top = 0;
	r->right = nWidth;
	r->bottom = nHeight;
#endif /* LINUX */

#endif //0
	return TRUE ;
}
