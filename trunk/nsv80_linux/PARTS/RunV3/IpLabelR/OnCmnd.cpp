// @(h) OnCmnd.cpp

// 修正履歴: 02/07/29 ISHIHARA 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)


#include "partscommoninclude.h"
#include "StructContents.h" // todo1. 2007.02.27 [NSV700]コンテンツ機能
#include "LblStruct.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define MEMFREE( mem ) if( mem ){ free( mem ); mem = NULL;}

static BOOL ReadParts(void*,int,void*,void*); 
static BOOL SetDeviceDefault(void*,int,void*,void*); 
static BOOL SetDeviceLocal(void*,int,void*,void*); 
static BOOL SetDeviceData(void*,int,void*,void*); 
static BOOL InitParts(void*,int,void*,void*);
static BOOL QuitParts(void*,int,void*,void*);
static void PartsLoadString( void *pHandle, WORD wLine, WORD wLine2 );
static int FileCheck( void *pHandle, _TCHAR *pszFile, int i, WORD wLine, WORD wLine2);
#ifdef CPU_BIGEND
void IPSSChgEndianCap1( PANEL_CAPTION1 *Cap1 );
#endif

#ifdef _LINUX
/* NS_V11-111 背景有無をパラメータ渡しするように変更 2001.06.11 T.Shimizu */
short LBL_GetBitmap( void *pHandle, void **pBmpFile, long lBmpSize, FILE *fp, short nNo, short nDraw );
void  LBL_FreeBitmap( void *pBmpFile );

void* LBL_IPPINewParts(
#else
void* IPPINewParts(
#endif
	void* pHandle)	//(o)部品ハンドル
{
	short lang;
	lang = IPSSGetLanguageNum(pHandle);
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)malloc(sizeof(RUNPARTSSTRUCT));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(RUNPARTSSTRUCT));
	pMem->pCaption = (PPANEL_CAPTION1)malloc(lang*sizeof( PANEL_CAPTION1) );
	if( pMem->pCaption == NULL ) goto MEMORY_ERR;
	memset(pMem->pCaption, 0, lang*sizeof( PANEL_CAPTION1) );
	pMem->pszDisp = (_TCHAR**)calloc( lang,sizeof( _TCHAR*) );
	if( pMem->pszDisp == NULL ) goto MEMORY_ERR;
	pMem->nFontNum = (short*)calloc( lang,sizeof(short) );
	if( pMem->nFontNum == NULL ) goto MEMORY_ERR;
	pMem->wFileType = (WORD*)calloc( lang,sizeof(WORD) );
	if( pMem->wFileType == NULL ) goto MEMORY_ERR;
	pMem->wExtType = (WORD*)calloc( lang,sizeof(WORD) );
	if( pMem->wExtType == NULL ) goto MEMORY_ERR;
	return (void*)pMem;
MEMORY_ERR:
	if( pMem ){
		if ( pMem->pCaption ) free( (LPVOID)pMem->pCaption );
		if ( pMem->pszDisp ) free( (LPVOID)pMem->pszDisp );
		if ( pMem->nFontNum ) free( pMem->nFontNum );
		if ( pMem->wFileType ) free( pMem->wFileType );
		if ( pMem->wExtType ) free( pMem->wExtType );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* LBL_IPPIDeletePartsの説明\n
*   画面クローズ(切替)時にONOFFボタン部品のデータを削除するために呼ばれる関数\n
*   確保した部品データエリアを解放する\n
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	なし\n
*
* @see	PNLDeleteDllPartsData, PNLLoadDllPartsData(読込み失敗時)
* @todo 1.	2007.01.17 [NSV700] 拡張情報追加 \n
*/
#ifdef _LINUX
void LBL_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
	void* pHandle)	//(i)部品ハンドル
{
	int i = 0;
	short lang = 0;
	
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	lang = IPSSGetLanguageNum(pHandle);
	if ( pMem != NULL ){

		if( pMem->pCaption != NULL ){
			for( i = 0; i < lang; i++ ){
				if( pMem->pCaption[i].pszCaption != NULL ){
					MEMFREE( pMem->pCaption[i].pszCaption );
				}
			}
			MEMFREE(pMem->pCaption );
		}

		MEMFREE( pMem->pvUserData );
		
		if( pMem->pszDisp != NULL ){
			for( i = 0; i < lang ; i ++ ){
				if( pMem->pszDisp[i] != NULL ){
					MEMFREE( pMem->pszDisp[i] );
				}
			}
			MEMFREE( pMem->pszDisp );
		}

		MEMFREE( pMem->nFontNum );
		MEMFREE( pMem->wFileType );
		MEMFREE( pMem->wExtType );

		// 2005.03.26 [WinRun] Windowsフォント ビットマップ表示
		/* OS-9(オムロン版はここでビットマップデータ解放) */
		if( pMem->pTTBitmap != NULL ){
			/* ループ数をalloc数に合わせる 2001.12.16 T.Shimizu */
			for( i=0 ; i < pMem->nLang ; i++ ){
				LBL_FreeBitmap( pMem->pTTBitmap[i] );
			}
			MEMFREE( pMem->pTTBitmap );
		}

		/* todo 1. 拡張情報有りの場合、拡張情報を破棄する */
		if( pMem->nOption && pMem->pOption ){
			// 2007.07.25 m.sato test メモリ開放忘れ 各情報の領域を破棄
			MEMFREE( pMem->pOption->ppnlRelation );
			MEMFREE( pMem->pOption->ppnlBackColor );
			MEMFREE( pMem->pOption->ppnlCaption );
			MEMFREE( pMem->pOption );
		}
		MEMFREE( pMem->pContents );
		
		MEMFREE( pMem );
	}
}

#ifdef _LINUX
BOOL LBL_IPPIOnCommand( void *pHandle, int wParam, void *lParam, void *pResult )
#else
BOOL IPPIOnCommand( void *pHandle, int wParam, void *lParam, void *pResult )
#endif
{
	BOOL bFlag = 0;

	TRACE19(("LBL_IPPIOnCommand_start:wParam=%d\n",wParam));
	switch( wParam ){
		case IPPI_COMMAND_GET_PARTS_INFO :			//部品情報取得要求
#ifdef _LINUX
			_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
			((PIPPI_PARTSINFO)pResult)->szVersion = 4;					//(o)部品バージョン
			_stprintf(((PIPPI_PARTSINFO)pResult)->szName,(""));	//(o)部品の説明
#else /* _LINUX*/
			_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
			((PIPPI_PARTSINFO)pResult)->szVersion = 4;					//(o)部品バージョン
			_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T(""));	//(o)部品の説明
#endif /* _LINUX*/
			break;
		case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
			_stprintf((TCHAR*)pResult,("LBL"));
#else /* _LINUX*/
			_tcscpy((TCHAR*)pResult,_T("LBL"));
#endif /* _LINUX*/
			break;
		case IPPI_COMMAND_SET_DEVICE_DEFAULT:
			bFlag = SetDeviceDefault( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_LOCAL:
			bFlag = SetDeviceLocal( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_DATA:
			bFlag = SetDeviceData( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_READ_PARTS:
			*((long*)pResult) = ReadParts( pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_INIT_PARTS:
			bFlag = InitParts(  pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_QUIT_PARTS:
			bFlag = QuitParts(  pHandle, wParam, lParam, pResult); 
			break;
	}

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* ReadPartsの説明\n
*   部品のデータ読出しを行なうために呼ばれる関数\n
*   部品の基本情報はNewPartsで確保された領域に読み込む\n
*   拡張情報や文字列やマクロ等の付加情報はここで確保する\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号
* @param void*			*lParam		I:ファイルポインタ
* @param void*			*pResult	O:結果格納先
*
* @return	 0:正常終了 \n
*			-1:メモリ領域確保失敗、ユーザ関数取得異常、マクロ読み出し\n
*			-2:その他ファイル読み出し異常 \n
*
* @todo 1.	2007.01.17 [NSV700] 拡張情報追加 \n
*/
static BOOL ReadParts( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int i;
	short lang;
	long lSize;
	void *pCapSrc1,*pUsrSrc;
	PPANEL_CAPTION1 pCapSrc;
	PANEL_CAPTION1 pCaption;
	BLDPARTSSTRUCT stBuffer;
// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];
#endif
// << Y.Tsuji 95対応
/*KIMURA 2000/10/20 メモリ無し対応 start*/
	int max_cap;
	
/*KIMURA 2000/10/20 メモリ無し対応 end*/

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	lang = IPSSGetLanguageNum(pHandle);

	pCapSrc1 = (void*)pMem->pCaption;
	pUsrSrc = (void*)pMem->pvUserData;
#ifdef SH_4
	if( get_PANEL_LABEL2(&stBuffer, (FILE*)lParam) != 1 ) return -2;
#else
	IPSSfread(&stBuffer, sizeof(BLDPARTSSTRUCT), 1, (FILE*)lParam);
#endif /*SH_4*/
#ifdef CPU_BIGEND
	chg_PANEL_LABEL2( (void *)&stBuffer );
#endif /* CPU_BIGEND */

	lSize = (long)((PCHAR)&stBuffer.szComment[0] - (PCHAR)&stBuffer);
	memcpy( pMem, &stBuffer, lSize );

	// Ver2以降のビルダデータ部コピー
#ifdef SH_4
	memcpy( &pMem->szComment, &stBuffer.szComment, (MAX_COMMENT+1)*2 );
	lSize = (long)sizeof(BLDPARTSSTRUCT) - ((PCHAR)&stBuffer.addressBkColor - (PCHAR)&stBuffer);
	memcpy( &pMem->addressBkColor, &stBuffer.addressBkColor, lSize );
#else
	lSize = (long)sizeof(BLDPARTSSTRUCT) - lSize;
	memcpy( &pMem->szComment, &stBuffer.szComment, lSize );
#endif /*SH_4*/

// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	// コメントの変換
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pMem->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)pMem->szComment, szTemp);
	// ユーザ拡張DLL名の変換
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pMem->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)pMem->szLibName, szTemp);
#endif
// << Y.Tsuji 95対応

	/* todo 1. 拡張情報有りの場合、拡張情報を読み出す */
	WORD wVersion = IPSSGetVersionInfo( pHandle );
	if( wVersion >= 0x0700 && pMem->nOption ){
		PPANEL_LABEL2_OPTION	pOption;
		pOption = ( PPANEL_LABEL2_OPTION )calloc( 1, sizeof( PANEL_LABEL2_OPTION ) );
		if( pOption == NULL ){ return -1; }		
#ifdef SH_4
		if( get_PANEL_LABEL2_OPTION( pOption, ( FILE* )lParam ) != 1 ){
#else
		WORD wStructSize = 0;
		IPSSfread( &wStructSize, sizeof( WORD ), 1, ( FILE* )lParam ) != 1){
			free( pOption );
			return -2;
		}
		IPSSfseek( fp, -sizeof( WORD ), SEEK_CUR );
		if( IPSSfread( pOption, wStructSize, 1, ( FILE* )lParam ) != 1 ){
#endif /*SH_4*/
			free( pOption );
			return -2;
		}
#ifdef CPU_BIGEND
		chg_PANEL_LABEL2_OPTION( ( void* )pOption );
#endif /* CPU_BIGEND */
		pMem->pOption = pOption;
	} else {
		pMem->nOption = 0;
		pMem->pOption = NULL;
	}


	TRACE1(("LBL : lang=%d, pMem->nLang=%d\n", lang, pMem->nLang));
	pCapSrc = (PPANEL_CAPTION1)pCapSrc1;
/*KIMURA 2000/10/20 メモリ無し対応 start*/
	max_cap = lang-1;
/*KIMURA 2000/10/20 メモリ無し対応 end*/
	for(i = 0;i < lang;i++)
	{
		if( i < pMem->nLang ){
			if( !pMem->nIndirectString ){
#ifdef SH_4
				get_PANEL_CAPTION1(&pCapSrc[i],(FILE*)lParam);
#else
				IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION1),1,(FILE*)lParam);
#endif /*SH_4*/
				IPSSfread(&pCapSrc[i].nStrlen,sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
				IPSSChgEndianCap1( &pCapSrc[i] );
#endif /* CPU_BIGEND */
// Y.Tsuji 95対応 >>
#ifndef _UNICODE
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].font.szFontName,
											-1, szTemp, FONT_NAME_LENGTH+1, NULL, NULL);
				_tcscpy(pCapSrc[i].font.szFontName, szTemp);
#endif
// << Y.Tsuji 95対応
#ifdef _LINUX /* 文字サイズ(TCAHR)を2バイト扱いで処理 */
				pCapSrc[i].pszCaption = (_TCHAR*)malloc((pCapSrc[i].nStrlen + 1)*2);
/*KIMURA 2000/10/20 メモリ無し対応 start*/
				if( pCapSrc[i].pszCaption == NULL ){
					max_cap = i;
					goto ERR_RET;
				}
/*KIMURA 2000/10/20 メモリ無し対応 end*/
				IPSSfread(pCapSrc[i].pszCaption, (pCapSrc[i].nStrlen+1)*2,1,(FILE*)lParam);
#ifdef CPU_BIGEND
				for( short j=0 ; j<pCapSrc[i].nStrlen ; j++ ){
					IPSSChgEndian16( (short *)&pCapSrc[i].pszCaption[j] );
				}
#endif /* CPU_BIGEND */
				IPSSfread(&pCaption.nStrlen,sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
				IPSSChgEndian16( (short *)&pCaption.nStrlen );
#endif /* CPU_BIGEND */
				IPSSfseek((FILE*)lParam,(pCaption.nStrlen + 1)*2,SEEK_CUR);
#else /* _LINUX */
// Y.Tsuji 95対応 >>
				pCapSrc[i].pszCaption = (_TCHAR*)malloc((pCapSrc[i].nStrlen + 1)*sizeof(WCHAR) + 1);
				IPSSfread(pCapSrc[i].pszCaption, (pCapSrc[i].nStrlen+1)*sizeof(WCHAR),1,(FILE*)lParam);
#ifndef _UNICODE
				{
					TCHAR *szCap;
					szCap = (TCHAR *)malloc((pCapSrc[i].nStrlen+1)*sizeof(WCHAR) + 1);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].pszCaption,
											-1, szCap,  (pCapSrc[i].nStrlen+1)*sizeof(WCHAR), NULL, NULL);
					_tcscpy(pCapSrc[i].pszCaption, szCap);
					pCapSrc[i].nStrlen = _tcslen(pCapSrc[i].pszCaption);
					free(szCap);
				}
#endif
// << Y.Tsuji 95対応
				IPSSfread(&pCaption.nStrlen,sizeof(WORD),1,(FILE*)lParam);
// Y.Tsuji 95対応 >>
				IPSSfseek((FILE*)lParam,(pCaption.nStrlen + 1)*sizeof(WCHAR),SEEK_CUR);
// << Y.Tsuji 95対応
#endif /* _LINUX */
			}else{
				get_PANEL_CAPTION1(&pCapSrc[i],(FILE*)lParam);
				IPSSfread(&pCaption.nStrlen,sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
				IPSSChgEndianCap1( &pCapSrc[i] );
				IPSSChgEndian16( (short *)&pCaption.nStrlen );
#endif /* CPU_BIGEND */
// Y.Tsuji 95対応 >>
#ifndef _UNICODE
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].font.szFontName,
											-1, szTemp, FONT_NAME_LENGTH+1, NULL, NULL);
				_tcscpy(pCapSrc[i].font.szFontName, szTemp);
#endif
// << Y.Tsuji 95対応
#ifdef _LINUX
				IPSSfseek((FILE*)lParam,(pCaption.nStrlen+1)*2,SEEK_CUR);
				IPSSfread(&pCapSrc[i].nStrlen,sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
				IPSSChgEndian16( (short *)&pCapSrc[i].nStrlen );
#endif /* CPU_BIGEND */
				pCapSrc[i].pszCaption = (_TCHAR*)malloc((pCapSrc[i].nStrlen + 1)*2);
/*KIMURA 2000/10/20 メモリ無し対応 start*/
				if( pCapSrc[i].pszCaption == NULL ){
					max_cap = i;
					goto ERR_RET;
				}
/*KIMURA 2000/10/20 メモリ無し対応 end*/
				IPSSfread(pCapSrc[i].pszCaption, (pCapSrc[i].nStrlen + 1)*2,1,(FILE*)lParam);
#ifdef CPU_BIGEND
				for( short j=0 ; j<pCapSrc[i].nStrlen ; j++ ){
					IPSSChgEndian16( (short *)&pCapSrc[i].pszCaption[j] );
				}
#endif /* CPU_BIGEND */
#else  /* _LINUX */
				IPSSfseek((FILE*)lParam,(pCaption.nStrlen+1)*sizeof(WCHAR),SEEK_CUR);
				IPSSfread(&pCapSrc[i].nStrlen,sizeof(WORD),1,(FILE*)lParam);
				pCapSrc[i].pszCaption = (_TCHAR*)malloc((pCapSrc[i].nStrlen + 1)*sizeof(WCHAR) + 1);
				IPSSfread(pCapSrc[i].pszCaption, (pCapSrc[i].nStrlen + 1)*sizeof(WCHAR),1,(FILE*)lParam);
// Y.Tsuji 95対応 >>
#ifndef _UNICODE
				{
					TCHAR *szCap;
					szCap = (TCHAR *)malloc((pCapSrc[i].nStrlen+1)*sizeof(WCHAR) + 1);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].pszCaption,
											-1, szCap,  (pCapSrc[i].nStrlen+1)*sizeof(WCHAR), NULL, NULL);
					_tcscpy(pCapSrc[i].pszCaption, szCap);
					pCapSrc[i].nStrlen = _tcslen(pCapSrc[i].pszCaption);
					free(szCap);
				}
#endif
// << Y.Tsuji 95対応
#endif /* _LINUX */
			}
		}
	}
	if( i < pMem->nLang ){
		for(;i < pMem->nLang ;i++)
		{
#ifdef SH_4
			get_PANEL_CAPTION1(&pCaption,(FILE*)lParam);
#else
			IPSSfread(&pCaption,sizeof(PANEL_CAPTION1),1,(FILE*)lParam);
#endif /*SH_4*/
			IPSSfread(&pCaption.nStrlen,sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
			IPSSChgEndianCap1( &pCaption );
#endif /* CPU_BIGEND */
#ifdef _LINUX
			IPSSfseek((FILE*)lParam,(pCaption.nStrlen + 1)*2,SEEK_CUR);
			IPSSfread(&pCaption.nStrlen,sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
			IPSSChgEndian16( (short *)&pCaption.nStrlen );
#endif /* CPU_BIGEND */
			IPSSfseek((FILE*)lParam,(pCaption.nStrlen + 1)*2,SEEK_CUR);
#else  /* _LINUX */
			IPSSfseek((FILE*)lParam,(pCaption.nStrlen + 1)*sizeof(WCHAR),SEEK_CUR);
			IPSSfread(&pCaption.nStrlen,sizeof(WORD),1,(FILE*)lParam);
			IPSSfseek((FILE*)lParam,(pCaption.nStrlen + 1)*sizeof(WCHAR),SEEK_CUR);
#endif /* _LINUX */
		}
	}	

	if (pMem->dwUserDataSize > 0) {
		pUsrSrc = (void*)malloc( pMem->dwUserDataSize );
/*KIMURA 2000/10/20 メモリ無し対応 start*/
		if( pUsrSrc == NULL ){
			goto ERR_RET;
		}
/*KIMURA 2000/10/20 メモリ無し対応 end*/
		IPSSfread(pUsrSrc, pMem->dwUserDataSize, 1, (FILE*)lParam);
	}else
		pUsrSrc = NULL;

	if( pMem->nBmpData ){
		TRACE1(("LBL : String Disp BitMap!  (Flag=%d)\n", pMem->nBmpData));
#ifdef _LINUX /* 銘板数分ビットマップ保持ポインタを確保 */
		pMem->pTTBitmap = (void **)malloc( pMem->nLang * sizeof(void *) );
/*KIMURA 2000/10/20 メモリ無し対応 start*/
/*		if ( pMem->pTTBitmap == NULL ) return( -1 );*/
		if( pMem->pTTBitmap == NULL ){
			goto ERR_RET;
		}
/*KIMURA 2000/10/20 メモリ無し対応 end*/
		memset( pMem->pTTBitmap, 0x00, pMem->nLang * sizeof(void *) );
		IPSSfread( &lSize,sizeof(long),1,(FILE*)lParam );
		IPSSChgEndian32( (long *)&lSize );
		pMem->lSize = lSize;
		TRACE1(("LBL : BitMap Size = %d\n", pMem->lSize));
#else /*_LINUX*/
		IPSSfread( &lSize,sizeof(long),1,(FILE*)lParam );
#endif /*_LINUX*/
		if( lSize != 0 ){
			for( i = 0; i < pMem->nLang; i++) {
				if( !(pCapSrc[i].font.nFontPoint & 0x8000) ){
#ifdef _LINUX /* OS-9(オムロン版はここでビットマップデータ読み出し) */
					LBL_GetBitmap( pHandle, &pMem->pTTBitmap[i], lSize, (FILE *)lParam, i, pMem->nDraw );/* NS_V11-111 背景有無をパラメータ渡しするように変更 2001.06.11 T.Shimizu */
					TRACE1(("LBL : BmpFile pointer = %p\n",
							pMem->pTTBitmap[i]));
					TRACE1(("LBL : BmpFileName = %s\n",
							(char *)pMem->pTTBitmap[i]));
#else /*_LINUX*/
					IPSSfseek( (FILE*)lParam, lSize, SEEK_CUR );
#endif
				}
			}
		}
/// ﾋﾞｯﾄﾏｯﾌﾟフラグONしっぱなし応急処置↓
		else{
			pMem->nBmpData = 0;
		}
/// ﾋﾞｯﾄﾏｯﾌﾟフラグONしっぱなし応急処置↑
	}

	// todo 1. 2007.03.30 [NSV700] コンテンツ機能
	if (pMem->pOption) {
		//コンテンツ関連情報ロード
		if (pMem->pOption->wRelationNum > 0) {
			//コンテンツ関連情報格納領域確保
			pMem->pOption->ppnlRelation = (PPANEL_CONTENTS_RELATION)malloc(pMem->pOption->wRelationNum * sizeof(PANEL_CONTENTS_RELATION));
			if (pMem->pOption->ppnlRelation == NULL) {
				return -1;
			}
			
			for (int i = 0; i < pMem->pOption->wRelationNum; i++) {
				//コンテンツ関連情報ロード
#ifdef _LINUX
				if(get_PANEL_CONTENTS_RELATION(&(pMem->pOption->ppnlRelation[i]), (FILE*)lParam) != 1) {
					free(pMem->pOption->ppnlRelation);
					return -2;
				}
				//コンテンツ関連情報エンディアン変換処理
				chg_PANEL_CONTENTS_RELATION(&(pMem->pOption->ppnlRelation[i]));
#else			
				if (IPSSfread(&(pMem->pOption->ppnlRelation[i]), sizeof(PANEL_CONTENTS_RELATION), 1, (FILE*)lParam) != 1) {
					free(pMem->pOption->ppnlRelation);
					return -2;
				}
#endif
			}	
		}

		//背景色情報ロード
		if (pMem->pOption->wBackColorNum > 0) {
			//背景色情報格納領域確保
			pMem->pOption->ppnlBackColor = (PPANEL_CONTENTS_COLOR)malloc(pMem->pOption->wBackColorNum * sizeof(PANEL_CONTENTS_COLOR));
			if (pMem->pOption->ppnlBackColor == NULL) {
				MEMFREE(pMem->pOption->ppnlRelation);
				return -1;
			}
			
			for (int i = 0; i < pMem->pOption->wBackColorNum; i++) {
				//背景色情報ロード
#ifdef _LINUX
				if(get_PANEL_CONTENTS_COLOR(&(pMem->pOption->ppnlBackColor[i]), (FILE*)lParam) != 1) {
					free(pMem->pOption->ppnlBackColor);
					MEMFREE(pMem->pOption->ppnlRelation);
					return -2;
				}
				//背景色情報エンディアン変換処理
				chg_PANEL_CONTENTS_COLOR(&(pMem->pOption->ppnlBackColor[i]));
#else
				if (IPSSfread(&(pMem->pOption->ppnlBackColor[i]), sizeof(PANEL_CONTENTS_COLOR), 1, (FILE*)lParam) != 1) {
					free(pMem->pOption->ppnlBackColor);
					MEMFREE(pMem->pOption->ppnlRelation);
					return -2;
				}
#endif
#ifdef _LINUX
				if (pMem->pOption->ppnlBackColor[i].wBackColor > 255) {
					pMem->pOption->ppnlBackColor[i].wBackColor = 0;
				}
#else //_LINUX
				// 不具合45修正　2007.05.10 →
				// wBackColor初期値を設定する。
				if (pMem->pOption->ppnlBackColor[i].wBackColor < 0 ||
					pMem->pOption->ppnlBackColor[i].wBackColor > 255) {
					pMem->pOption->ppnlBackColor[i].wBackColor = 0;
				}
#endif				// 不具合45修正　2007.05.10 ←
				
			}	
		}

		//フォント情報ロード
		if (pMem->pOption->wFontNum > 0) {
			//フォント情報格納領域確保
			pMem->pOption->ppnlCaption = (PPANEL_CONTENTS_CAPTION)malloc(pMem->pOption->wFontNum * sizeof(PANEL_CONTENTS_CAPTION));
			if (pMem->pOption->ppnlCaption == NULL) {
				MEMFREE(pMem->pOption->ppnlBackColor);
				MEMFREE(pMem->pOption->ppnlRelation);
				return -1;
			}

			for (int i = 0; i < pMem->pOption->wFontNum; i++) {
				//フォント情報ロード
#ifdef _LINUX
				if(get_PANEL_CONTENTS_CAPTION(&(pMem->pOption->ppnlCaption[i]), (FILE*)lParam) != 1) {
					free(pMem->pOption->ppnlCaption);
					MEMFREE(pMem->pOption->ppnlBackColor);
					MEMFREE(pMem->pOption->ppnlRelation);
					return -2;
				}
				//フォント情報エンディアン変換処理
				chg_PANEL_CONTENTS_CAPTION(&(pMem->pOption->ppnlCaption[i]));
#else
				if (IPSSfread(&(pMem->pOption->ppnlCaption[i]), sizeof(PANEL_CONTENTS_CAPTION), 1, (FILE*)lParam) != 1) {
					free(pMem->pOption->ppnlCaption);
					MEMFREE(pMem->pOption->ppnlBackColor);
					MEMFREE(pMem->pOption->ppnlRelation);
					return -2;
				}
#endif
			}	
		}
	}

	pMem->pCaption = pCapSrc;
	pMem->pvUserData = pUsrSrc;


	//	フリッカインデックス修正
	if( pMem->nFlicker )
		pMem->wFlickerIndex++;

	return 0;
/*KIMURA 2000/10/20 メモリ無し対応 start*/
ERR_RET:
	/* 確保したcaptionを開放 */
	for( i=0; i<=max_cap; i++ ){
		if( pCapSrc[i].pszCaption != NULL ){
			free( pCapSrc[i].pszCaption );
			pCapSrc[i].pszCaption = NULL;
		}
	}
	if (pMem->dwUserDataSize > 0) {
		if( pUsrSrc != NULL ){
			free( pUsrSrc );
			pMem->pvUserData = pUsrSrc = NULL;
		}
	}
	if( pMem->pTTBitmap ){
		free( pMem->pTTBitmap );
		pMem->pTTBitmap = NULL;
	}
	return 1; /* エラーリターン */
/*KIMURA 2000/10/20 メモリ無し対応 end*/
}

// todo 1. 2007.03.28 [NSV700]コンテンツ機能
static BOOL SetDeviceDefault( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );

	//todo 1. 2007.03.28 [NSV700]コンテンツ機能
	if (pMem->pOption) {
		if (pMem->pOption->nMessageCompatible) {	
			// メッセージ表示器互換機能あり(状態切換アドレスを登録する)
			IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrTxtState,
				&pMem->pOption->addrTxtState);
		} else {									// 銘板文字列テーブル
			// メッセージ表示器互換機能なし(テキスト切換間接指定アドレス)
			IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrTxtChange,
				&pMem->pOption->addrTxtChange);
		}
	}

	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp );

	if( pMem->nBlinkAddress )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrFlicker, &pMem->addressFlicker );
	if( pMem->nIndirectFrame )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrFrame, &pMem->addressFrame );
	if( pMem->nDraw && pMem->nIndirectColor )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrBkColor, &pMem->addressBkColor );
	if( pMem->nIndirectString ){
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrLine, &pMem->addressLine );
	}
	if( pMem->nIndirectStrColor )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrStrColor, &pMem->addressStrColor );


	return 0;
}

// todo 1. 2007.03.28 [NSV700]コンテンツ機能
static BOOL SetDeviceLocal( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );

	//todo 1. 2007.03.28 [NSV700]コンテンツ機能
	if (pMem->pOption) {
		if (pMem->pOption->nMessageCompatible) {
			// メッセージ表示器互換機能あり(状態切換アドレスを登録する)
			IPSSDeviceAdr2Local(pHandle, &pMem->numrTxtState,&pMem->pOption->addrTxtState, CHECK_CHANNEL );
		} else {
			// メッセージ表示器互換機能なし(テキスト切換間接指定アドレス)
			IPSSDeviceAdr2Local(pHandle, &pMem->numrTxtChange,&pMem->pOption->addrTxtChange, CHECK_CHANNEL );
		}
	}

	//  制御:表示用
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp, CHECK_BOOL );

	//	フリッカ開始/終了アドレス
	if( pMem->nBlinkAddress )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrFlicker,&pMem->addressFlicker, CHECK_BOOL );
	//	枠の凹凸表示
	if( pMem->nIndirectFrame )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrFrame,&pMem->addressFrame, CHECK_BOOL );
	//	背景色(間接指定)
	if( pMem->nDraw && pMem->nIndirectColor )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrBkColor,&pMem->addressBkColor, CHECK_CHANNEL );
	//	ファイル行指定
	if( pMem->nIndirectString )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrLine, &pMem->addressLine, CHECK_CHANNEL );
	//	文字色間接指定
	if( pMem->nIndirectStrColor )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrStrColor, &pMem->addressStrColor, CHECK_CHANNEL );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pMem->addressCtrlDisp.nType < TYPE_LOCAL ){
		pMem->nIndirectDisp = 0;
	}

	return 0;
}

/**
* アドレスの値を取得する関数である。 \n
* @param	void *pHandle \n
*			I: 部品ハンドル\n
* @param	int		wParam \n
*			I:メッセージ番号 \n
* @param	void*	lParam \n
*			I:メッセージのパラメータ格納エリア \n
* @param	void*	pResult \n
*			O:結果格納エリア \n
* @return	int 0:処理を続行／1: この後の処理は中止 \n
* @see		NONE \n
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
// todo 1. 2007.03.28 [NSV700]コンテンツ機能
*/
static BOOL SetDeviceData( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	WORD wData1=0, wData2=0, wData3=0, wData4=0;
	short nRet = 0,nTemp1,nRet2=0,nRet3=0;
	short nTemp3=0,nTemp4=0;
	short sRet1, sRet2, sRet3 = 1, sRet4 = 1;
	int nCurLang = 0;
	
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	pMem->nDrawInside = 0;

	//	表示制御
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);
	nRet |= IPSSSetNumrData( pHandle, &pMem->addressCtrlDisp, &pMem->numrCtrlDisp, TYPE_NON );
	nTemp1 += IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);

	//	フリッカ制御
	if( pMem->wFlickerIndex > 0 && pMem->nBlinkAddress ){
		IPSSIsNumrData( &pMem->numrFlicker, (void*)&wData1 );	// 前回の値
		wData1 = wData1 & 1;
		// フリッカアドレス値取得
		IPSSSetNumrData( pHandle, &pMem->addressFlicker, &pMem->numrFlicker, TYPE_NON );

		IPSSIsNumrData( &pMem->numrFlicker, (void*)&wData2 );	// 今回の値
		wData2 = wData2 & 1;
		// フリッカ登録・フリッカ解除
		if( wData1 == 0 && wData2 == 1 )		// OFF->ON
			IPSSPartsStartFlicker( pHandle,  pMem->wFlickerIndex );
		else if( wData1 == 1 && wData2 == 0 ){	// ON-> OFF
			IPSSPartsEndFlicker( pHandle );
			pMem->nBlink = 0;
			pMem->nChanged = 1;
		}
		nTemp3 = 1;
	}


	//	枠凹凸制御
	if( pMem->nIndirectFrame ){
		IPSSIsNumrData( &pMem->numrFrame, (void*)&wData1 );	// 前回の値
		wData1 = wData1 & 1;
		nRet |= IPSSSetNumrData( pHandle, &pMem->addressFrame, &pMem->numrFrame, TYPE_NON );
		IPSSIsNumrData( &pMem->numrFrame, (void*)&wData2 );	// 今回の値
		wData2 = wData2 & 1;
		pMem->nState = wData2;
		if( wData1 != wData2  ){
			pMem->nChanged = 1;
			pMem->nState = wData2;
		}
	}

	//	背景色制御
	nTemp4 = 0;
	if( pMem->nDraw && pMem->nIndirectColor ){
		nTemp4 |= IPSSSetNumrData( pHandle, &pMem->addressBkColor, &pMem->numrBkColor, TYPE_NON );
		nRet |= nTemp4;
	}
	if( pMem->nIndirectString ){
		IPSSIsNumrData( &pMem->numrLine, (void*)&wData1 );	// 前回の値

// 2004-04-27	$SWのBCD／バイナリ対応
		sRet1 = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &wData1);

		nRet2 = IPSSSetNumrData( pHandle, &pMem->addressLine, &pMem->numrLine, TYPE_NON );
		nRet |= nRet2;
		IPSSIsNumrData( &pMem->numrLine, (void*)&wData2 );	// 今回の値

// 2004-04-27	$SWのBCD／バイナリ対応
		sRet2 = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &wData2);

		if((wData2 & 0x8000)==0){	// 負の値は無視
// 2004-04-27	$SWのBCD／バイナリ対応
			if(sRet2 != 0 && sRet4 != 0){

				if( wData1 != wData2 || pMem->nInit || wData3 != wData4 ){
					TRACE0(("LABEL String Get From FILE !\n"));
						PartsLoadString( pHandle, wData2, wData4 );			
				}
			}
		}
	}

	if( pMem->nIndirectStrColor )
		nRet |= IPSSSetNumrData( pHandle, &pMem->addressStrColor, &pMem->numrStrColor, TYPE_NON );

	if(pMem->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
	IPSSSetMyExUsrData( pHandle , pMem->dwUserDataSize , pMem->pvUserData );// Y.Tsuji 95対応
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)pMem->szLibName,wParam);// Y.Tsuji 95対応
	}

	// todo 1. 2007.03.28 [NSV700]コンテンツ機能
	// コンテンツ切換アドレスの確認
	if (pMem->pOption) {
		if (pMem->pOption->nMessageCompatible) {	// メッセージ表示器互換機能
			nRet |= IPSSSetNumrData(pHandle, &pMem->pOption->addrTxtState,
					&pMem->numrTxtState, TYPE_NON );
		} else {
			if ( IPSSIsWordAddressNum( &pMem->pOption->addrTxtChange ) ) { 
				// 間接指定値取得
				nRet |= IPSSSetNumrData( pHandle, &pMem->pOption->addrTxtChange, 
					&pMem->numrTxtChange, TYPE_NON );
			}
		}
	}

	if( nRet != 0 && nTemp1 != 0)
		pMem->nChanged = 1;
	if(nTemp1 == 2 && nTemp3 != 1 && nTemp4 != 1 && !pMem->nIndirectFrame)
		pMem->nDrawInside = 1;		// 内側のみフラグ

	if( pMem->nInit )
		pMem->nInit = 0;

	return 0;
}

/**
 * 部品情報の初期化を行う \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 * @return	0 \n
 *
 * @todo 1. 2013.09.25 [APT12-008] メッセージ表示器の表示が遅い件の修正
 */
static BOOL InitParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int i,nLang;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		pMem->nFontNum[i] = 0;
		if( pMem->pszDisp[i] != NULL ){
			free(pMem->pszDisp[i]);
			pMem->pszDisp[i] = NULL;
		}
	}
	
	if( pMem->wFlickerIndex > 0 && !pMem->nBlinkAddress )
		IPSSPartsStartFlicker(pHandle, pMem->wFlickerIndex ); 
	IPSSSetMyExUsrData( pHandle , pMem->dwUserDataSize , pMem->pvUserData );
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_INIT, (LPTSTR)pMem->szLibName, 0 );// Y.Tsuji 95対応

	pMem->nBlink = 0;					//	フリッカ状態 0:OFF 1:ON
	pMem->nChanged = 0;					//	表示関係変化 0:なし 1:あり
	pMem->nOverlap = 0;					//	重なり描画	 0:他部品 1:自部品
	pMem->nDisp = 0;						//	表示中
	pMem->nState = 0;					//	状態 0:OFF 1:ON
	pMem->nInit = 1;
	pMem->nDispAll = 1;					// 最初は全体描画 2000.12.02

	// todo 1.  [APT12-008]  メッセージ表示器の表示が遅い件の修正
	// 表示中のコンテンツ情報の初期化
	// 0で初期化するとコンテンツ情報を取得出来なくなる可能性があるため-1で初期化しておく
	pMem->sContentsID = -1;
	pMem->sContentsLang = -1;

	return 0;
}

static BOOL QuitParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	IPSSSetMyExUsrData( pHandle , pMem->dwUserDataSize , pMem->pvUserData );
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_QUIT, (LPTSTR)pMem->szLibName, 0 );
	return 0;
}


template<class T> T Escape( T* pszText);


/**
 * ラベルの間接指定で指定ファイルから表示文字列を銘板数分取得する関数です。\n
 * OMRON NSではラベル間接指定でのユニコード及び「$LIST$」等の特殊な使用を \n
 * 行わないため以下のコードを専用とする \n
 *                                              by 2001.09.08 T.Shimizu \n
 * @param void *pHandle \n
 *      	I: 部品ハンドルのポインタ \n
 * @param WORD wLine1 \n
 *      	I: ファイル行指定 \n
 * @param WORD wLine1 \n
 *      	I: ファイル行指定２ (現在未使用) \n
 *
 * @return void
 * 
 * @see SetDeviceData()
 *
 * @todo KIMURA 2000/11/01 先頭にゴミが入る
 */
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :03/01/06:システムメニューでの間接指定に対応	*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void PartsLoadString( void *pHandle, WORD wLine1, WORD wLine2 )
{
	WORD 	wLine = 0;
	TCHAR 	wcString[(1025*sizeof(WCHAR))] = {NULL};
	char 	cString[1025] = "";
	BOOL 	bUnicode = 0;
	int 	i,j,k,iPos, iRet = 0;
	short 	lang,len;
	FILE 	*fp = NULL;
	WCHAR 	wcHeader ;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );

	char 	szTemp[(FONT_NAME_LENGTH+1)] = "";	/// 32+1ﾊﾞｲﾄのﾌｧｲﾙ名用ﾜｰｸ領域
	char 	szFullPath[(_MAX_PATH+1)]    = "";	/// 260+1ﾊﾞｲﾄのﾌｧｲﾙﾊﾟｽ用ﾜｰｸ領域

	//Ver4 多言語対応 2002.12.12 >>
	WORD wHeader;
	BOOL bIdentical = TRUE;			//文字コードが一致するかチェック
	//Ver4 多言語対応 2002.12.12 <<

	/// 銘板数を取得する
	lang = IPSSGetLanguageNum(pHandle);

	/// ファイル行数指定が０の場合は、銘板分の間接指定表示文字格納領域を2ﾊﾞｲﾄ分
	/// のみ確保して初期化しておく
	if( wLine1 == 0 ){
		/// 銘板数分の表示用文字列格納領域の初期化
		for( i = 0; i < lang; i++ ){
			if( pMem->nZeroClr ){
				if( pMem->pszDisp[i] != NULL ){
					free(pMem->pszDisp[i]);
					pMem->pszDisp[i] = NULL;
				}
				pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
			}
			if( pMem->pszDisp[i] == NULL )
				pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
		}
		return;
	}

	/// 銘板数分ループ
	for( i = 0; i < lang; i++ ){

		/// 2002.08.31 OPEN/CLOSEの回数が合わなくなる不具合対応 
		/// 		   							add by S.Nakata
		/// 間接指定ファイル名長さが０の場合は、間接指定表示文字格納領域を2ﾊﾞｲﾄ分確保して初期化しておく
		/// 以降の処理は、実行せずに次の銘板を確認する
		fp = NULL;									/// ﾌｧｲﾙﾎﾟｲﾝﾀを初期化しておく
		if( pMem->pCaption[i].nStrlen != 0 && (pMem->pCaption[i].pszCaption[0]) ){

			/// 2002.09.04 mod by S,nakata 処理簡素化実施および、ﾌｧｲﾙ名が入っているかの条件追加
			/// 間接指定用ファイル名が登録されている。ｻｲｽﾞが0以外でﾌｧｲﾙ名が入ってる場合のみ実施
			/// /fr1パスつきのファイル名を作成する。MULTIBYTEファイル名で作成
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pMem->pCaption[i].pszCaption,
								-1, szTemp, sizeof(szTemp), NULL, NULL);
								
			sprintf( szFullPath, "%s",MakeFromPath1(szTemp, 0) );
			iRet = 0;	/* OMRON NSではFileCheckは行わない 2001.09.08 T.Shimizu */
			wLine = wLine1;

			// 2003.07.16 V4.1のﾛｼﾞｯｸを汎用化する
			if( IPSSIsSystemMenu(pHandle,-1)  ) {
				/// システムメニューで間接指定する特殊対応/fr0/runもチェックする*A*
				//========================================================================================
				//  [NSV3 Porting] : path change
				//========================================================================================
				sprintf(szFullPath, "/fr0/run/%s", szTemp);				//[NSV3 Porting]: correct available path /fr0 instead of /ro_fr0
				fp = fopen(szFullPath, "r");
			} else {

				/// まず /fr1に間接指定用ファイルがあるかを確認する
				//Ver4 多言語対応 2002.12.12 >>
				//ユニコードの場合、バイナリモードで開く
				//マルチバイトの場合、テキストモードで開く
				//fp = fopen( szFullPath, "r" );
				if(pMem->nCCode){
					fp = fopen( szFullPath, "rb" );
				}else{
					fp = fopen( szFullPath, "r" );
				}
				//Ver4 多言語対応 2002.12.12 <<
				
				if( fp == NULL ){
					/// /fr1にファイルがないため /fr2にファイルがあるかを確認する
					sprintf( szFullPath, "%s",MakeFromPath2(szTemp, 0) );
					//Ver4 多言語対応 2002.12.12 >>
					//ユニコードの場合、バイナリモードで開く
					//マルチバイトの場合、テキストモードで開く
					//fp = fopen( szFullPath, "r" );
					if(pMem->nCCode){
						fp = fopen( szFullPath, "rb" );
					}else{
						fp = fopen( szFullPath, "r" );
					}
					//Ver4 多言語対応 2002.12.12 <<
				}
			}
		}
		/// ファイルがないか、間接指定ファイル名文字列長さが０の場合は、間接指定表示文字格納領域を2ﾊﾞｲﾄ
		/// 分確保し初期化しておく
		/// 以降の処理は、実行せずに次の銘板を確認する
		if( fp == NULL || pMem->pCaption[i].nStrlen == 0 ){
			/// 確保されている表示文字格納領域があれば、一旦領域を開放する
			if( pMem->pszDisp[i] != NULL ){
				free(pMem->pszDisp[i]);
				pMem->pszDisp[i] = NULL;
			}
			/// 表示文字格納領域を２バイト分確保し初期化しておく
			pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
			if( fp ) {			/// 2003.03.19 add by V4ｼｽﾃﾑﾃﾞﾊﾞｯｸﾞ不具合(5318)
				fclose(fp);		/// 間接指定用ファイルをCLOSEする
			}
			/// 次の銘板へ
			continue;

		}
		
		//Ver4 多言語対応 2002.12.12 >>
		//ユニコードとマルチバイトで処理を分ける
		if(pMem->nCCode){	//ユニコード

			//ファイルもユニコードであるかチェック
			wHeader = 0;
			bIdentical = TRUE;

			if((fread(&wHeader,sizeof(WORD),1,fp)) != 1){
				bIdentical = FALSE;
			}
			
#ifdef CPU_BIGEND
			IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
			if(wHeader != 0xfeff){
				bIdentical = FALSE;
			}
			
			//不一致の場合
			if(!bIdentical){
				if( pMem->pszDisp[i] != NULL ){
					free(pMem->pszDisp[i]);
					pMem->pszDisp[i] = NULL;
				}
				pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
				if( fp ) {			/// 2003.03.19 add by V4ｼｽﾃﾑﾃﾞﾊﾞｯｸﾞ不具合(5318)
					fclose(fp);		/// 間接指定用ファイルをCLOSEする
				}
			/// 次の銘板へ
			continue;
			}

			//fgetws()に用いるバッファの初期化
			fgetws_init();
			for( j = 0; j < (short)wLine; j++ ){
				if( fgetws(wcString, 1024,  fp ) != NULL ){

/*KIMURA 2000/11/01 先頭にゴミが入る start */
				/* 0x0dの次の0x0aが先頭に入る場合があるのでその時はずらす */
					if( wcString[0] == 0x000a ){
						memmove( &wcString[0], &wcString[1], wcslen( wcString ) );
					}
/*KIMURA 2000/11/01 先頭にゴミが入る end */
					len =wcslen( wcString );
					if( wcString[len] == '\n' ){
						wcString[len] = NULL;
						len =wcslen( wcString );
					}
/*KIMURA 2000/09/29 指定行数以上で空白にならない start*/
/* 反映ミス */
				}else{
					wcString[0]=0;
					len = 0;
					break;
				}
/*KIMURA 2000/09/29 指定行数以上で空白にならない end*/
		}
		
			len = wcslen( wcString );
			if( pMem->pszDisp[i] != NULL ){
				free(pMem->pszDisp[i]);
				pMem->pszDisp[i] = NULL;
			}
			pMem->pszDisp[i] = (_TCHAR*)calloc(len+1,sizeof(_TCHAR));
			if( len != 0 ){
				iPos = 0;
				_tcscpy( pMem->pszDisp[i], wcString );
				for(j = 0; j < len; j++ ){
					if( wcString[j] == 0x005C ){
//					if( memcmp(&wcString[j],TEXT("\\"),1*sizeof(TCHAR)) == 0 ){
						wcString[j+1] = Escape(&wcString[j+1]);
						wcscpy( &pMem->pszDisp[i][iPos], &wcString[j+1] );
						j++;				
					}
					iPos++;
				}
			}
		}else{
		
			wHeader = 0;
			bIdentical = TRUE;

			if((fread(&wHeader,sizeof(WORD),1,fp)) != 1){
				//1バイトだけデータがあるかもしれないので、エラーかチェックする。
				//エラーがあった場合、不一致とし（ホントは違う）次の銘板に処理を移す。
				//エラーでない場合、マルチバイトの文字がある可能性があるので、読み込み処理を続行する。
				if(ferror(fp)!=0){
					bIdentical = FALSE;
				}
				else{
					bIdentical = TRUE;
				}				
			}

#ifdef CPU_BIGEND
			IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
			if(wHeader == 0xfeff){
				bIdentical = FALSE;
			}

			//不一致の場合
			if(!bIdentical){
				if( pMem->pszDisp[i] != NULL ){
					free(pMem->pszDisp[i]);
					pMem->pszDisp[i] = NULL;
				}
				pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
				if( fp ) {			/// 2003.03.19 add by V4ｼｽﾃﾑﾃﾞﾊﾞｯｸﾞ不具合(5318)
					fclose(fp);		/// 間接指定用ファイルをCLOSEする
				}
				/// 次の銘板へ
				continue;
			}

			fseek(fp,0,SEEK_SET);
			//Ver4 多言語対応 2002.12.20 <<

		/// ファイル行指定分表示文字列を取り出す
		for( j = 0; j < (short)wLine; j++ ){
			if( fgets(cString, 1024,  fp ) != NULL ){
                // todo 1
				/* 0x0dの次の0x0aが先頭に入る場合があるのでその時はずらす */
				if( cString[0] == 0x0a ){
					memmove( &cString[0], &cString[1], strlen( cString ) );
				}
				// todo 1
				len =strlen( cString );
				if( cString[len] == '\n' ){
					cString[len] = NULL;
					len =strlen( cString );
				}
/*KIMURA 2000/09/29 指定行数以上で空白にならない start*/
			}else{
				cString[0]=0;
				len = 0;
				break;
			}
/*KIMURA 2000/09/29 指定行数以上で空白にならない end*/
		}

#ifdef _UNICODE
		WCHAR 	wcString[1025] = {0};
		MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , cString, -1, wcString, 1024 );
#else
		_tcscpy(wcString, cString);
#endif
		len = _tcslen( wcString );
		if( pMem->pszDisp[i] != NULL ){
			free(pMem->pszDisp[i]);
			pMem->pszDisp[i] = NULL;
		}
		pMem->pszDisp[i] = (_TCHAR*)calloc(len+1,sizeof(_TCHAR));
		if( len != 0 ){
			iPos = 0;
			_tcscpy( pMem->pszDisp[i], wcString );
			for(j = 0; j < len; j++ ){
					if( wcString[j] == 0x005C ){
					//if( memcmp(&wcString[j],TEXT("\\"),1*sizeof(TCHAR)) == 0 ){
					wcString[j+1] = Escape(&wcString[j+1]);
					_tcscpy( &pMem->pszDisp[i][iPos], &wcString[j+1] );
					j++;				
				}
				iPos++;
			}
		}
		//Ver4 多言語対応 2002.12.12 >>
		}
		//Ver4 多言語対応 2002.12.12 <
		/// 間接指定用ファイルをCLOSEする
		fclose(fp);

	}
}

template<class T> T Escape( T* pszText)
{
#ifdef _LINUX
	if( pszText[0] == 'n' )
		return '\n';
	if( pszText[0] == 'a' )
		return '\a';
	if( pszText[0] == 'b' )
		return '\b';
	if( pszText[0] == 'f' )
		return '\f';
	if( pszText[0] == 'r' )
		return '\r';
	if( pszText[0] == 't' )
		return '\t';
	if( pszText[0] == 'v' )
		return '\v';  
#else /* _LINUX */
	if( pszText[0] == TEXT('n') )
		return TEXT('\n');
	if( pszText[0] == TEXT('a') )
		return TEXT('\a');
	if( pszText[0] == TEXT('b') )
		return TEXT('\b');
	if( pszText[0] == TEXT('f') )
		return TEXT('\f');
	if( pszText[0] == TEXT('r') )
		return TEXT('\r');
	if( pszText[0] == TEXT('t') )
		return TEXT('\t');
	if( pszText[0] == TEXT('v') )
		return TEXT('\v');
#endif /* _LINUX */

	return pszText[0];
}

#ifdef _WIN32_WCE
//drive ドライブ文字 (省略可)。後ろにコロン (:) を付けます。
//dir ディレクトリ パス (省略可)。後ろにスラッシュ (/) または円記号 (\) を付けます (混在可)。
//fname ファイル名 (拡張子なし)。
//ext 拡張子 (省略可)。後ろにピリオド (.) を付けます。
#define _tsplitpath _wsplitpath

void _wsplitpath( WCHAR wcString[_MAX_PATH], WCHAR wcDrive[_MAX_DRIVE], WCHAR wcDir[_MAX_DIR], WCHAR wcFname[_MAX_FNAME], WCHAR wcExt[_MAX_EXT] ){
	int i;
	long lLength;

	if( wcDrive != NULL ){
		wcDrive[0] = NULL;	
	}
	if( wcDir != NULL ){
		wcDir[0] = NULL;	
	}
	if( wcFname != NULL ){
		wcFname[0] = NULL;	
	}
	if( wcExt != NULL ){
		wcExt[0] = NULL;	
	}

	if( wcString == NULL )
		return;
	
	lLength = _tcslen( wcString );
	if( lLength == 0 ) return;
	if( wcString[lLength-1] == TEXT('\n'))
		wcString[lLength-1] = NULL;			
	lLength = _tcslen( wcString );
	if( lLength == 0 ) return;
	for( i = lLength-1; i >= 0; i-- ){
		if( wcString[i] == TEXT('.') ){
			if( wcExt != NULL );
				_tcscpy(wcExt,&wcString[i]);
			wcString[i] = NULL;
			break;
		}else if( i == 0 ){
			if( wcExt != NULL );
				_tcscpy(wcFname,&wcString[i]);
			wcString[i] = NULL;
		}
	}
	lLength = _tcslen( wcString );
	if( lLength == 0 ) return;
	for( i = lLength-1; i >= 0; i-- ){
		if( wcString[i] == TEXT('\\') ){
			if( wcFname != NULL );
				_tcscpy(wcFname,&wcString[i]);
			wcString[i] = NULL;
			break;
		}else if( i == 0 ){
			if( wcFname != NULL );
				_tcscpy(wcFname,&wcString[i]);
			wcString[i] = NULL;
		}
	}
	lLength = _tcslen( wcString );
	if( lLength == 0 ) return;
	for( i = lLength-1; i >= 0; i-- ){
		if( wcString[i] == TEXT(':') ){
			if( wcDir != NULL );
				_tcscpy(wcDir,&wcString[i]);
			wcString[i] = NULL;
			break;
		}else if( i == 0 ){
			if( wcDir != NULL );
				_tcscpy(wcDir,&wcString[i]);
			wcString[i] = NULL;
		}
	}
}
#endif

