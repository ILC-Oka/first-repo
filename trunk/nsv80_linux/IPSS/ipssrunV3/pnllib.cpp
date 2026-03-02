// ============================================================================
// @(h) PNLLIB.cpp

//==========================================================================
// INTAPANEL
// Copyright(C) 1998 INTERNATIONAL LABORATORY CORPORATION 
// All Rights Reserved.
// Created by ILC/S.Nakamura (Sep, 1998)
//--------------------------------------------------------------------------
// INTAPANEL プロジェクトファイルアクセスライブラリ --- メモリ開放(BLD)  
//==========================================================================
// 修正履歴: 02/07/29 Ishihara	 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "PNLFILE.h"
#include "comp_fread.h"
#include "Omron_OEM.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//-------------------------------------------------------------------
// PURPOSE  : INTAPANELプロジェクトヘッダを開放する  
// RETURN   : なし
// ARGUMENT : PROJECT_FILE *pProjHead=開放するヘッダ [i] 
// 
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
/*
 * @todo 1. 2004.08.02 NSV6.1 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ追加対応
*/
void WINAPI FreePanelProjectHeader(PROJECT_FILE *pProjHead)
{
	if (pProjHead == NULL) {
		return;
	}
	short i,j;
	BOOL bCheck;
	for(i=0;i<6;i++){
		switch(i){
		case 0:
			bCheck = pProjHead->dMacro.nLoad;
			break;
		case 1:
			bCheck = pProjHead->dMacro.nUnLoad;
			break;
		case 2:
			bCheck = pProjHead->dMacro.nCyclic;
			break;
		case 3:
			bCheck = pProjHead->dMacro.nTimeEvent;
			break;
		case 4:
			bCheck = pProjHead->dMacro.nAlarmOn;
			break;
		case 5:
			bCheck = pProjHead->dMacro.nAlarmOff;
			break;
		}
		for(j=0;j<2;j++){
			if(pProjHead->dMacro.data[i][j].ulByteSize && pProjHead->dMacro.data[i][j].pBuf){
				free(pProjHead->dMacro.data[i][j].pBuf);
				pProjHead->dMacro.data[i][j].pBuf = NULL;
				pProjHead->dMacro.data[i][j].ulByteSize = 0;
			}
		}
	}
	
	// [NSV6.1] 2004.08.02 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ用領域開放
	PNLTermProjectMacro(pProjHead);

	free(pProjHead);

	return;
}

//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL画面ヘッダを開放する
// RETURNLLoadScreenDataなどで確保した画面ヘッダなどのアロケートメモリを解放する。
// ARGUMENT : PAGE_FILE_HEAD *pPageHead	I/O:画面ファイルヘッダ情報
// 
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
void WINAPI FreePanelScreenHeader(PAGE_FILE_HEAD *pPageHead)
{
	if (pPageHead == NULL) {
		return;
	}

	short i,j;
	BOOL bCheck;
	for(i=0;i<3;i++){
		switch(i){
		case 0:
			bCheck = pPageHead->dMacro.nLoad;
			break;
		case 1:
			bCheck = pPageHead->dMacro.nUnLoad;
			break;
		case 2:
			bCheck = pPageHead->dMacro.nCyclic;
			break;
		}
		for(j=0;j<2;j++){
			if(pPageHead->dMacro.data[i][j].ulByteSize && pPageHead->dMacro.data[i][j].pBuf){
				free(pPageHead->dMacro.data[i][j].pBuf);
				pPageHead->dMacro.data[i][j].pBuf = NULL;
				pPageHead->dMacro.data[i][j].ulByteSize = 0;
			}
		}
	}

	/// [NSV700] 2007.05.10 ‰æ–ÊÍ¯ÀÞµÌß¼®ÝŠJ•ú
	if (pPageHead->nOption == 1) {
		IPSS_MEM_FREE( pPageHead->pOption );
		// todo 1. RUN—p‰æ–Êƒwƒbƒ_ƒIƒvƒVƒ‡ƒ“ŠJ•ú
		if( pPageHead->pOptionRun ){
			IPSS_MEM_FREE( pPageHead->pOptionRun->pPageFileParts );
		}
		IPSS_MEM_FREE( pPageHead->pOptionRun );
	}
	/// ‰æ–ÊÍ¯ÀÞŠJ•ú
	IPSS_MEM_FREE( pPageHead );
	return;
}

//-------------------------------------------------------------------
// PURPOSE  : INTAPANELプロジェクトファイルをロードする  
// RETURN   : 0=正常終了 
// RETURN   : -1=指定したプロジェクトファイルは見つからない  
// RETURN   : -2=指定したプロジェクトファイルのオープンでエラー  
// RETURN   : -10=メモリ不足 (プロジェクトヘッダ)  
// RETURN   : -20=ファイル読込でエラー (プロジェクトヘッダ)  
// RETURN   : -21=ファイル読込でエラー (Macro data)  
// RETURN   : -30=IDエラー  
// RETURN   : -40=VERエラー  
// ARGUMENT : _TCHAR *pszPath=読出プロジェクトへのパス 最後に\は含めないこと [i] 
// ARGUMENT : _TCHAR *pszName=プロジェクト名 [i] 
// ARGUMENT : PROJECT_FILE **ppProjHead=ヘッダ情報 [i/o] 
// ARGUMENT : int nMode=0ならVerが違うことでリターン 1ならそのまま読み出し
// 
//-- DESCRIPTION ----------------------------------------------------
// 1.pszPathで示したフォルダのプロジェクト名pszNameのプロジェクトファイルをロードします。  
// 2.PROJECT_HEAD構造体領域は本関数内で獲得され、獲得したメモリのポインタが  
//   ppProjHeadに返されます。  
//-------------------------------------------------------------------
/* XXX */
/**
* @todo 1. [NSV610] 2004.08.02 YKK対応：ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛの設定読出し処理追加
* @todo 2. [NSV611] 2004.10.26 YKK対応：ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ5→10設定追加対応
*/
long WINAPI LoadPanelProjectDataRun(_TCHAR *pszPath, _TCHAR *pszName, PROJECT_FILE **ppProjHead, int nMode)
{
	long		lRetThis = 0;
	PROJECT_FILE	*pProjHead = NULL;
	FILE		*file = NULL;
	size_t		ret;
	CHAR sztxtbuf[256];
	CHAR sztxtpath[256];
	CHAR *ptxtfile;

	//	FUKE	'98.10.10
    DWORD dwProjectID;                              //  ファイルID=0x08270943 
    WORD wProjectVer;                               //  ファイルバージョン 
	ULONG ulHeaderSize;								//	ヘッダ構造体サイズ 

	// Macro data�̓ǂݏo��
	BOOL bCheck;
	ULONG ulByteSize;
	char *pMem;
	int i,j;
//KIMURA 2000/07/26 �}�N���p���������J������ start
	int cnt_alloc = 0;
//KIMURA 2000/07/26 �}�N���p���������J������ end

	// ��ʃt�@�C���̃I�[�v��  
//	ptxtfile = SearchIPP( sztxtpath );
	ptxtfile = SearchPrjFile( sztxtpath );
//KIMURA 2000/07/27 ファイルが見つからない場合はエラーにする start
	if( ptxtfile == NULL ){
		return(-1);
	}
//KIMURA 2000/07/27 ファイルが見つからない場合はエラーにする end
	sprintf(sztxtbuf, MAKE_PROJ_PATH_FNAME, sztxtpath, ptxtfile);
//@@@@@@@
#ifndef _LINUX 
	if (access(sztxtbuf, 00) != 0) 
		return(-1);
#endif //_LINUX
	file = fopen(sztxtbuf, THIS_FOPEN_MODE);
	if (file == NULL) {
		return(-2);
	}

	//	FUKE	'98.10.10
	//	まず、ファイルID読みだし
	ret = fread(&dwProjectID, sizeof(dwProjectID), 1, file);
	if (ret != 1) {
		TRACE16(("LoadPanelProjectDataRun:dwProjectID\n"));
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&dwProjectID );
#endif /* CPU_BIGEND */
	// ID を検査  
	if (dwProjectID != PROJECT_ID) {
		TRACE16(("LoadPanelProjectDataRun:(dwProjectID(%x) != PROJECT_ID(%x), size(DWORD)=%d, size(int)=%d) \n", dwProjectID, PROJECT_ID, sizeof(DWORD), sizeof(int)));
		lRetThis = -30;
		goto EXIT;
	}
	
	//	次に、ファイルVer読みだし
	ret = fread(&wProjectVer, sizeof(wProjectVer), 1, file);
	if (ret != 1) {
		TRACE16(("LoadPanelProjectDataRun:wProjectVer\n"));
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wProjectVer );
#endif /* CPU_BIGEND */
	//  Ver の検査  
	if ( nMode == 0 ){
		if (wProjectVer != PROJECT_VER) {
			lRetThis = -40;
			goto EXIT;
		}
	}

	// CheckSum  00/02/13 
	if(wProjectVer > PROJECT_VER_0)
	{
		if(CheckCheckSum(sztxtbuf) < 0)	//CheckSum
		{
			lRetThis = -50;
			goto EXIT;
		}
	}
	
	//	次に、ファイルヘッダサイズ読みだし
	ret = fread(&ulHeaderSize, sizeof(ulHeaderSize), 1, file);
	if (ret != 1) {
		TRACE16(("LoadPanelProjectDataRun:ulHeaderSize\n"));
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&ulHeaderSize );
#endif /* CPU_BIGEND */

#ifdef SH_4
{
	char	*pProjHead_dmy;
	pProjHead_dmy = (char *)calloc(1, max(ulHeaderSize, sizeof(PROJECT_FILE)));
	pProjHead = (PROJECT_FILE *)calloc(1, max(ulHeaderSize, sizeof(PROJECT_FILE)));
	if ( pProjHead_dmy == NULL || pProjHead == NULL ) {
//KIMURA 2000/07/26 pProjHead_dmyをFreeする start
		//作業用なので必ず開放
		if (pProjHead_dmy != NULL) {
			free( pProjHead_dmy );
		}
//KIMURA 2000/07/26 pProjHead_dmyをFreeする end
		lRetThis = -10;
		goto EXIT;
	}
#ifndef NB_V1 //暫定 ：6.6のツールチェイン対応 fseekが動かない
	//	ファイルの先頭へ
	fseek(file, 0, FILE_BEGIN);
	// 画面ヘッダを読み込み  
	ret = IPSSfread(pProjHead_dmy, ulHeaderSize, 1, file);
#else
	((PROJECT_FILE *)pProjHead_dmy)->dwProjectID = dwProjectID;
	((PROJECT_FILE *)pProjHead_dmy)->wProjectVer = wProjectVer;
	((PROJECT_FILE *)pProjHead_dmy)->ulHeaderSize = ulHeaderSize;

	// 画面ヘッダを読み込み  
	ret = IPSSfread(&(((PROJECT_FILE *)pProjHead_dmy)->szComment), ulHeaderSize - (sizeof(dwProjectID) + sizeof(wProjectVer) + sizeof(ulHeaderSize)), 1, file);
#endif
	cpy_PROJECT_FILE( (void *)pProjHead, (void *)pProjHead_dmy );
	free( pProjHead_dmy );
}
#else

	pProjHead = (PROJECT_FILE *)malloc( ulHeaderSize );

	if (pProjHead == NULL) {
		lRetThis = -10;
		goto EXIT;
	}
	memset(pProjHead,0,ulHeaderSize);
	//	ファイルの先頭へ
	fseek(file, 0, FILE_BEGIN);

	// プロジェクトヘッダを読み込み  
	//	FUKE	'98.10.10
	ret = fread(pProjHead, ulHeaderSize, 1, file);

#endif

	if (ret != 1) {
		TRACE16(("LoadPanelProjectDataRun:IPSSfread\n"));
		lRetThis = -20;
		goto EXIT;
	}
	///NSV610 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ情報格納領域取得
	/// todo 1. [NSV611]読出し領域*2分確保する
#ifndef _LINUX
	PPROJECT_TRIGER_INFO* ppProjTrigerInfo;
	ppProjTrigerInfo = ( PPROJECT_TRIGER_INFO* )&pProjHead->pProjTriggerInfo;
	*ppProjTrigerInfo = ( PPROJECT_TRIGER_INFO )calloc( 2, sizeof( PROJECT_TRIGER_INFO ) );
	if( *ppProjTrigerInfo == NULL ){
		lRetThis = -10;
		goto EXIT;
	}
#else
	pProjHead->pProjTriggerInfo = ( PPROJECT_TRIGER_INFO )calloc( 2, sizeof( PROJECT_TRIGER_INFO ) );
	if( pProjHead->pProjTriggerInfo == NULL ){
		lRetThis = -10;
		goto EXIT;
	}
#endif //_LINUX

#ifdef CPU_BIGEND
	IPSSChgEndianPrj( pProjHead );
#endif /* CPU_BIGEND */

	// ID を検査  
	if (pProjHead->dwProjectID != PROJECT_ID) {
		TRACE16(("LoadPanelProjectDataRun:(pProjHead->dwProjectID(%x) != PROJECT_ID(%x)) \n",pProjHead->dwProjectID, PROJECT_ID));
		lRetThis = -30;
		goto EXIT;
	}

	for(i=0;i<6;i++){
		switch(i){
		case 0:
			bCheck = pProjHead->dMacro.nLoad;
			break;
		case 1:
			bCheck = pProjHead->dMacro.nUnLoad;
			break;
		case 2:
			bCheck = pProjHead->dMacro.nCyclic;
			break;
		case 3:
			bCheck = pProjHead->dMacro.nTimeEvent;
			break;
		case 4:
			bCheck = pProjHead->dMacro.nAlarmOn;
			break;
		case 5:
			bCheck = pProjHead->dMacro.nAlarmOff;
			break;
		}
		for(j=0;j<2;j++){
			ulByteSize = pProjHead->dMacro.data[i][j].ulByteSize;
			if(ulByteSize > 0){
				pMem = (char *)malloc(ulByteSize);
				if(pMem == NULL){
					lRetThis = -11;
					goto EXIT;
				}
				ret = fread(pMem,ulByteSize, 1, file);
				if (ret != 1) {
					lRetThis = -21;
					goto EXIT;
				}
				if(j==0 || !bCheck){		/* text data と Checkされていないデータは開放 */
					free(pMem);
					pMem = NULL;
				}
//	2000.5.26
#ifdef CPU_BIGEND
				if(pMem != NULL)
  					chg_MACRO_OBJ( ulByteSize, pMem );
#endif
//	2000.5.26
				pProjHead->dMacro.data[i][j].pBuf = pMem;
//KIMURA 2000/07/26 マクロ用メモリを開放する start
				pMem = NULL;
//KIMURA 2000/07/26 マクロ用メモリを開放する end
			} else {
				pProjHead->dMacro.data[i][j].pBuf = NULL;
			}
//KIMURA 2000/07/26 マクロ用メモリを開放する start
			cnt_alloc++;
//KIMURA 2000/07/26 マクロ用メモリを開放する end
		}
	}
//IPSS�@�\�����ɂ�鏜�O
//TBD

	// todo 1. NSV6.1 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ定義読出し
	lRetThis=PNLInitProjectMacro( file, pProjHead ); 
	if( lRetThis != 0 ) {
		PNLTermProjectMacro(pProjHead);
	}


EXIT:
	TRACE0(("ERROR EXIT lRetThis=%d\n", lRetThis));
	// 画面ファイルのクローズ  
	if (file != NULL) {
		fclose(file);
	}


	// メモリを開放(結果がNGの場合)  
	if (lRetThis != 0) {
		
//IPSS�@�\�����ɂ�鏜�O
#ifndef _LINUX
		PNLTermProjectMacro(pProjHead); //TBD depend on ProjMacro.cpp
#endif //_LINUX		
		
//KIMURA 2000/07/26 マクロ用メモリを開放する start
		if (pMem != NULL) {
			free( pMem );
			pMem = NULL;
		}
		//処理したところまで
		//ループ回数は上に合せる
		for(i=0;i<6;i++){
			if( cnt_alloc <= 0 ) break;
			for(j=0;j<2;j++){
				cnt_alloc--;//処理数チェック
				if( cnt_alloc == 0 ) break;
// 00/08/17 mod by naka (S) : ﾁｬｯｸｻﾑでｴﾗｰの場合は、pProjHeadが無い
				if (pProjHead != NULL) {
// 00/08/17 mod by naka (E)
					if (pProjHead->dMacro.data[i][j].pBuf != NULL) {
						free( pProjHead->dMacro.data[i][j].pBuf );
					}
// 00/08/17 mod by naka (S) : ﾁｬｯｸｻﾑでｴﾗｰの場合は、pProjHeadが無い
				}
// 00/08/17 mod by naka (E) : ﾁｬｯｸｻﾑでｴﾗｰの場合は、pProjHeadが無い
			}
		}
//KIMURA 2000/07/26 マクロ用メモリを開放する end
		
		if (pProjHead != NULL) {
			printf("ERROR EXIT FreePanelProjectHeader Call\n");
			FreePanelProjectHeader(pProjHead);
		}
	}

	// 結果を返す  
	if (lRetThis == 0) {
		ASSERT(ppProjHead != NULL);
		*ppProjHead = pProjHead;
	}
	TRACE0(("ERROR EXIT END lRetThis=%d\n", lRetThis));
	return(lRetThis);
}
