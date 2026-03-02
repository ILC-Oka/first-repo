// ============================================================================
// @(h) PageFileMem,cpp		Ver4.0	( 2002.12.18 T.Shimizu )

// ============================================================================
// @(s) 画面データをメモリ内に一括読込みしてcomp_freadの初期化処理を行う
//  

// ============================================================================
/**
 * @file PageFileMem.cpp
 * 画面データをメモリ内に一括読込みしてcomp_freadの初期化処理を行う
*/

// ============================================================================


#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "comp_fread.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// Page.cppで定義されている空きﾒﾓﾘ容量取得関数
int get_free_mem( void );

//////////////////////////////////////////////////////////////////////////////
/**
* CheckSum_SaveMemの説明\n
* 画面データ用のチェックサムの確認を行なう。\n
* ファイル全体を読み込むメモリ領域を確保し、チェックサムがOKの場合は領域の\n
* 解放を行なわない。\n
* この領域は画面データの取得元として使用する。\n
* メモリ保持可能な最大サイズを超えた場合の解放はメモリ管理処理で実施する\n
* ことを前提とする。\n
*
* @param void			*pHandle			I: 部品ハンドル
* @param short			nNumber				I:読み込む画面番号
* @param unsigned char	*CheckPageStatus	O:画面データ読み込み状態
* @param char 			**file_dmy			O:取得した値
*
* @return int	 0 : 正常（サムチェックOK、メモリにファイルを読み込み済み）
*				-2 : 画面データ無し (ファイルオープンエラー)
*				-3 : ファイル読み込みエラー
*				-22: メモリ不足
*				-50: サムチェックエラー
*
* @see	PNLLoadScreenData
* @note NSV70:画面ﾌｧｲﾙ名4桁対応
* @todo 1. 2005.03.16 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
* @todo 2. 2015.02.13 NSV89:高速転送対応（IPCファイル読出し対応）
* @todo 3. 2015.03.24 NSV89:高速転送対応（IPCファイル読出し対応）画面が存在しない場合の対応
*/
long CheckSum_SaveMem(void* pHandle,short nNumber, unsigned char *CheckPageStatus, char **file_dmy )
{
	BYTE		bSum,bSumCode;		/* サム値セット用                     */
	size_t		i,ret,fsize;		/* ファイルサイズ取得用	              */
	char		szFileName[64];		/* ファイル名                         */
	FILE		*file = NULL;		/* ファイルポインタ                   */
	PBYTE		pbBuf = NULL;		/* ファイル読み込みバッファのポインタ */
	long		lRet  = 0;			/* 戻り値                             */
	short		nDoSumChk=1;		/* サムチェック実施有無				  */
	size_t		nFreeMem;			/* 現在の空きﾒｲﾝﾒﾓﾘ容量               */

	FILE		*fileIPC = NULL;		/* IPCファイルポインタ                   */
	ULONG	ulIPWOffset = 0;	/* 画面番号に対応するファイル先頭からのオフセット値 */
	short		nNumberForIPC = 0;	/* シート画面の場合、シートNoを計算用 */
	*file_dmy = NULL;

	switch( *CheckPageStatus ){
	case PSTAT_NON:			// 未処理なのでﾌｧｲﾙ読み込みとｻﾑ値ﾁｪｯｸを行なう
#ifdef DPRN
printf( "[First] Page=%d\n", nNumber );
#endif
		break;
	case PSTAT_SUMOK:		// ｻﾑ値ﾁｪｯｸ済み
		nDoSumChk=0;
		break;
	case PSTAT_NOFILE:		// ﾌｧｲﾙ無し
		return( -2 );
		break;
	case PSTAT_SUMERROR:	// ｻﾑ値異常のﾌｧｲﾙ
		return( -50 );
		break;
	default:				// ｽﾃｰﾀｽ異常
		return( -50 );
		break;
	}

	/* ｼｽﾃﾑﾒﾆｭ-画面は「/fr0/run」から読み込む */
	if(	 IPSSIsSystemMenu( pHandle, nNumber ) || IPSSIsPopupPage( pHandle, nNumber )==2 ) {
		if( nNumber >= 0x1000 ){	/* [NSV7]画面番号4096(Pnlpg1000.ipw)以上の場合は4桁処理を行う */
			sprintf(szFileName, MAKE_SYSPAGE_PATHL, nNumber);
		}else{
			sprintf(szFileName, MAKE_SYSPAGE_PATH,  nNumber);
		}
		file = fopen(szFileName, THIS_FOPEN_MODE);
		if (file == NULL){
			lRet = -2;
			goto CHECK_END;
		}
	}
	/* 通常画面は「/fr1」から読み込む、なければ「/fr2」でトライする */
	else{
		// todo 2. IPCファイルを読み出す
		sprintf(szFileName, MAKE_IPC_PATH_FNAMEL, MAKE_PROJ_PATH_APTR1);
		fileIPC = fopen(szFileName, THIS_FOPEN_MODE);
		if (fileIPC == NULL){
			if( nNumber >= 0x1000 ){	/* [NSV7]画面番号4096(Pnlpg1000.ipw)以上の場合は4桁処理を行う */
				sprintf(szFileName, MAKE_PAGE_PATH_FNAMEL, MAKE_PROJ_PATH_APTR1, nNumber);
			}else{
				sprintf(szFileName, MAKE_PAGE_PATH_FNAME,  MAKE_PROJ_PATH_APTR1, nNumber);
			}
			file = fopen(szFileName, THIS_FOPEN_MODE);
			if (file == NULL){
				if( nNumber >= 0x1000 ){	/* [NSV7]画面番号4096(Pnlpg1000.ipw)以上の場合は4桁処理を行う */
					sprintf(szFileName, MAKE_PAGE_PATH_FNAMEL, MAKE_PROJ_PATH_APTR2, nNumber);
				}else{
					sprintf(szFileName, MAKE_PAGE_PATH_FNAME,  MAKE_PROJ_PATH_APTR2, nNumber);
				}
				file = fopen(szFileName, THIS_FOPEN_MODE);
				if (file == NULL){
					lRet = -2;
					goto CHECK_END;
				}
			}
		}
	}

	// todo 2. IPCファイルがあれば、IPCファイルデータ読出し
	if (fileIPC != NULL){
		/* IPWファイルの情報位置に移動する（画面番号に対応するオフセット位置へ） */
		if(nNumber >= PAGE_EXTSHEET_MIN)
		{
			/* ｼｰﾄ画面の場合、画面番号を再計算する） */
			/// Ver6.6以上ｼｰﾄNumber:ｼｰﾄ0→4096(0x1000)～ｼｰﾄ32→4127(0x101F)
			nNumberForIPC = PAGE_MAX_IN_PROJECT + (nNumber - PAGE_EXTSHEET_MIN);
			fseek(fileIPC, (sizeof(ULONG))*2*nNumberForIPC, FILE_BEGIN);
		}else
		{
			fseek(fileIPC, (sizeof(ULONG))*2*nNumber, FILE_BEGIN);
		}

		/* 画面番号に対応するファイル先頭からのオフセット値を取得する */
		ret = fread(&ulIPWOffset, sizeof(ulIPWOffset), 1, fileIPC);
		if (ret != 1) {
			lRet = -3;
			goto CHECK_END;
		}

#ifdef CPU_BIGEND
		IPSSChgEndian32( (long *)&ulIPWOffset );
#endif
		/* 画面番号に対応するIPWファイルのサイズを取得する */
		ret = fread(&fsize, sizeof(fsize), 1, fileIPC);
		if (ret != 1) {
			lRet = -3;
			goto CHECK_END;
		}
#ifdef CPU_BIGEND
		IPSSChgEndian32( (long *)&fsize );
#endif
	}else{
		/* ファイルサイズを取得する */
		fseek(file, 0, FILE_END);	//FILE END
		fsize = ftell(file);
	}

	/* メモリ残量より大きいファイルは読まない*/
	/// todo 1. [NSV7]NSJ対応：ｼｽﾃﾑﾒﾆｭｰ画面かどうかを関数化
	if( IPSSIsSystemMenu( pHandle, nNumber ) || IPSSIsPopupPage( pHandle, nNumber )==2 ) {
		;
	}else{
#ifndef _LINUX //TBD //ERROR enabling this leads to call to _os_get_blkmap
		nFreeMem = (size_t)get_free_mem();
		if( nFreeMem < (fsize + USEMEM_SYSMENU) ){
			lRet = -22;
			goto CHECK_END;
		}
#endif //_LINUX
	}

	/* todo 3. fsize が0の場合、画面データ無し (ファイルオープンエラー:-2)エラーを返す */
	if( fsize <= 0){
		lRet = -2;
		goto CHECK_END;

	}
	/* ファイルサイズ分の読み込みバッファを確保する */
	pbBuf= (PBYTE)malloc(fsize);
	if( pbBuf == NULL ){
		lRet = -22;
		goto CHECK_END;
	}

	// todo 2. IPCファイルがあれば、IPCファイルデータ読出し
	/* ファイルデータを読み込む */
	if (fileIPC != NULL){
		fseek(fileIPC, ulIPWOffset, FILE_BEGIN);	//FILE TOP
		ret = fread(pbBuf, fsize, 1, fileIPC);
	}else{
		fseek(file, 0, FILE_BEGIN);	//FILE TOP
		ret = fread(pbBuf, fsize, 1, file);
	}
	if (ret != 1) {
		lRet = -3;
		goto CHECK_END;
	}

	/* サムチェック (NSではバージョンチェック不要 NSV1=0x0301) */
	if( nDoSumChk ){
		/* サム値を算出する */
		bSum = 0;
		for(i = 0;i < (fsize-1);i++){
			bSum += pbBuf[i];
		}
		bSumCode = pbBuf[i];

		/* サム値の確認 */
		if (bSum != bSumCode) {
			lRet = -50;
			*CheckPageStatus = PSTAT_SUMERROR;
			goto CHECK_END;
		}
	}

CHECK_END:
	// todo 2. IPCファイルがあればIPCファイルクローズ
	if (fileIPC != NULL){
		fclose(fileIPC);	/* IPCファイルクローズ */
	}
	if( file ){
		fclose(file);	/* ファイルクローズ */
	}

	/* ファイルを読み込んだ領域は正常時ここでは解放しない      */
	/* NS Ver4 からは1度読んだら、次回からはメモリから取得する */
	/* 正常：取得した値をパラメータセット */
	if( lRet == 0 ){
		if(init_comp_fread_Mem((int)fsize, pbBuf)){
			/* 圧縮ファイル読み込み初期化処理でメモリ不足 */
			lRet = -22;
			*CheckPageStatus = PSTAT_SUMOK;
		} else {
			/* サムチェックOKとする */
			*CheckPageStatus = PSTAT_SUMOK;
			*file_dmy = (char *)pbBuf;
		}
	}

	/* 異常：ファイルデータ領域を解放 */
	if( lRet != 0 ){
		if( pbBuf ){
			free(pbBuf);	/* エラー時は確保したメモリを解放する */
		}
	}
	return(lRet);
}

