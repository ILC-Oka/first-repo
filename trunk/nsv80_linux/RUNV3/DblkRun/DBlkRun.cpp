// @(h) DBlkRun.cpp 
/*
//
//	Data block Manager
//
//
*/

// 修正履歴
// 2001.08.10 T.Shimizu 起動時にデータロードを行わないように変更
// 2001.08.16 T.Shimizu CF読み出し／書き込み処理追加

#include "runv3commoninclude.h"
#include <DBlock.h>
#include <DBlkRun.h>
#include "TagUtl.h"
#include "CFfuncs.h"	// CFアクセス関数用 2002.04.03 T.Shimizu

#define PANEL_RUN
#ifdef SH_4
#include "WinToOs9.h"
void IPSSChgEndianCap1( PANEL_CAPTION1 *Cap1 );
#endif /* SH_4 */
#ifdef	_LINUX
#define DllExport
#else /*_LINUX */
#define DllExport    __declspec( dllexport )
#endif /*_LINUX */

/*
	pString を PANEL_CAPTION1のﾌｫｰﾏｯﾄにセットする
*/
static BOOL SetCaption1Str(PPANEL_CAPTION1 pnlcaption1,_TCHAR *pString)
{
	_TCHAR *p;
	WORD wLen;

	ASSERT(pString != NULL);

	wLen = _tcslen(pString);
	if(wLen <= 0){
		wLen = 0;
		p = NULL;
	} else {
		p = (_TCHAR *)malloc((wLen + 1) * sizeof(_TCHAR));
		if(p == NULL)
			return(FALSE);
		_tcscpy(p,pString);
	}
	
	ASSERT(pnlcaption1 != NULL);

	if(pnlcaption1->pszCaption != NULL)
		free(pnlcaption1->pszCaption);

	pnlcaption1->nStrlen = wLen;
	pnlcaption1->pszCaption = p;
	return(TRUE);
}

///////////////////////////////////////////////////////////////////////////////
/**
 * データブロックの１レコード分のデータサイズを算出し、保持領域を確保する \n
 * (NSV65で新規追加)
 * @param PPANEL_DBLOCK_FILE pFile \n
 * 			I:各グループの設定データ \n
 *
 * @return 0 ：正常完了 \n
 * @return -1：異常完了 \n
 *              
 * @see DBlockInit() 
*/
static short DblkSetRecSize( PPANEL_DBLOCK_FILE pFile )
{
	int		i;
	long	lRecordLen;
	long	lDataLen;
	long	lData;
	double	dData;
	char	cData;

	/* パラメータチェック */
	if( pFile == NULL ){ return -1; }

	/* レコードラベルサイズ設定 */
	lRecordLen = (DBLOCK_MAX_LABEL_LEN+1)*sizeof(WCHAR);

	/* フィールド数分のサイズを加算する */
	for(i=0;i<pFile->item.nFieldSize;i++){
		switch(pFile->pField[i].nFieldType){
		case DBLOCK_FIELD_NUM:
			if(pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL){	/* 実数 */
				lDataLen = sizeof(dData);
			} else {
				lDataLen = sizeof(lData);
			}
			break;
		case DBLOCK_FIELD_STR:
			/* unicode size分を確保 */
			lDataLen = (pFile->pField[i].dataField.pStr->wLen+1)*sizeof(WCHAR);
			break;
		default:
			break;
		}
		pFile->pRun[i].lOffset = lRecordLen;
		lRecordLen += lDataLen;
	}
	pFile->pRecordBuf = malloc(lRecordLen * pFile->lRecordMax);
	if(pFile->pRecordBuf == NULL){
		return -1;
	}
	pFile->lRecordLen = lRecordLen;
	return 0;
}


// MODULE   : DBlockInit
// ABSTRACT : Data blockファイルのロード
// FUNCTION : none
// NOTE     : 
// RETURN   : 0:失敗  (nRetCode <0:致命的ｴﾗｰ 1:CSV file load error)
//	          <>0:成功 Dblock data pointer
// CREATE   : 99-11-4    K.Konomi
// UPDATE   : none
DllExport void *DBlockInit(void *pHandle,int *nRetCode)
{
#ifdef _LINUX
	CHAR szFullpath[_MAX_PATH+1];
#else /* _LINUX */
	_TCHAR szFullpath[_MAX_PATH+1];
#endif /* _LINUX */
	FILE		*file = NULL;

#ifdef _LINUX
	CHAR		txtbuf[1024];
#else /* _LINUX */
	_TCHAR		txtbuf[1024];
#endif /* _LINUX */

	int nRet=0;
	int i,j,k;
	int fLoadErr = 0;
	WORD wSize;
	PANEL_DBLOCK head;
	PPANEL_DBLOCK_RUN pData = NULL;
	PPANEL_DBLOCK_FILE pFile = NULL;
	PPANEL_DBLOCK_SET pField = NULL;
	PPANEL_DBLOCK_FIELD_RUN pRun = NULL;
#ifndef _UNICODE
		TCHAR pStringMB[257];
#endif
/* 2004/5/11アイコンのユーザ編集↓*/
	PDBLK_ICON_INFO pIconInfo = NULL;
/* 2004/5/11アイコンのユーザ編集↑*/
	ASSERT(nRetCode != NULL);

	*nRetCode = 0;
	//	ファイル選択後、szPathにはプロジェクト名を含むパスが入っている。それを分解
#ifdef _LINUX
	// Data block headerファイルのオープン  
	sprintf(txtbuf, "%s", FromPathCheck(MAKE_DBLKH_PATH_FNAME, 0));
	if (access(txtbuf, 00) != 0) {
		return(NULL);		// なくても構わない
	}
	file = fopen(txtbuf, "rb");
	if (file == NULL) {
		return(NULL);		// なくても構わない
	}
#else /* _LINUX */
	lstrcpy(szFullpath, IPSSGetProjectPath(pHandle));

	// Data block headerファイルのオープン  
	_stprintf(txtbuf, MAKE_DBLKH_PATH_FNAME, szFullpath);
#ifdef _WIN32_WCE
	if (waccess(txtbuf, 00) != 0) {
		return(NULL);				// なくても構わない
	}
	file = wfopen(txtbuf, _T("rb"));
	if (file == NULL) {
		return(NULL);
	}
#else
	if (_taccess(txtbuf, 00) != 0) {
		return(NULL);		// なくても構わない
	}
	file = _tfopen(txtbuf, _T("rb"));
	if (file == NULL) {
		return(NULL);		// なくても構わない
	}
#endif
#endif /* _LINUX */
#ifdef SH_4
	if(get_PANEL_DBLOCK( (void *)&head, file ) != 1){
#else /* SH_4 */
	if(fread(&head,sizeof(head),1,file) != 1){
#endif /* SH_4 */
		fclose(file);
		return NULL;
	}
/* 2004/5/11アイコンのユーザ編集↓*/
	if(IPSSGetVersionInfo(pHandle) >= 0x600){
		WCHAR szFileName[FILE_NAME_MAX+1];
#ifndef _UNICODE
		char szBuf[(FILE_NAME_MAX+1)*2];
#endif
		pIconInfo = (PDBLK_ICON_INFO)malloc(sizeof(DBLK_ICON_INFO));
		if(pIconInfo == NULL){
			nRet = -3;
			goto EXIT;
		}
		memset(pIconInfo,0,sizeof(DBLK_ICON_INFO));

		BYTE bCheck = 0x0001;
		for(i=0;i<DBLOCK_ICON_NUM;i++){
			if(head.bIconStatus & bCheck){
				memset(szFileName,0,sizeof(WCHAR)*(FILE_NAME_MAX+1));
				if(fread(szFileName,sizeof(WCHAR)*FILE_NAME_MAX,1,file) != 1) {
					nRet = -4;
					goto EXIT;
				}
#ifdef CPU_BIGEND
				for( j=0 ; j<FILE_NAME_MAX ; j++ ){
					IPSSChgEndian16( (short *)&szFileName[j] );
				}
#endif /* CPU_BIGEND */
#ifdef _UNICODE
				_tcscpy(pIconInfo->szIconFileName[i],szFileName);
#else
				WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szFileName, -1, szBuf, sizeof(szBuf), NULL, NULL );
				_tcscpy((char *)pIconInfo->szIconFileName[i],szBuf);
#endif
			}
			bCheck = bCheck << 1;
		}
	}
/* 2004/5/11アイコンのユーザ編集↑*/

	fclose(file);
#ifdef NB_V1
	file = NULL;
#endif
#ifdef CPU_BIGEND
	chg_PANEL_DBLOCK( (void *)&head );
#endif /* CPU_BIGEND */
	if(head.lItemNum <= 0) return NULL;

	pData = (PPANEL_DBLOCK_RUN)malloc(sizeof(PANEL_DBLOCK_RUN));
	if(pData == NULL){
		nRet = -3;
		goto EXIT;
	}
	memset(pData,0,sizeof(PANEL_DBLOCK_RUN));
	memcpy(&pData->head,&head,sizeof(head));
/* 2004/5/11アイコンのユーザ編集↓*/
	pData->pIconInfo = pIconInfo;
/* 2004/5/11アイコンのユーザ編集↑*/

	pFile = (PPANEL_DBLOCK_FILE)malloc(sizeof(PANEL_DBLOCK_FILE)*head.lItemNum);
	if(pFile == NULL){
		nRet = -3;
		goto EXIT;
	}
	memset(pFile,0,sizeof(PANEL_DBLOCK_FILE)*head.lItemNum);

	// Data blockファイルのオープン  
	for(i=0;i<head.lItemNum;i++){
#ifdef _LINUX
		char	cFileName[16];
		sprintf( cFileName, MAKE_DBLK_PATH_FNAME, i );
		sprintf(txtbuf, "%s", FromPathCheck(cFileName, 0));
		if (access(txtbuf, 00) != 0) {
			continue;				// なくても構わない
		}
		file = fopen(txtbuf, "rb");
		if (file == NULL) continue;
#else /* _LINUX */
		_stprintf(txtbuf, MAKE_DBLK_PATH_FNAME, szFullpath,i);
#ifdef _WIN32_WCE
		if (waccess(txtbuf, 00) != 0) {
			continue;				// なくても構わない
		}
		file = wfopen(txtbuf, _T("rb"));
		if (file == NULL) continue;
#else
		if (_taccess(txtbuf, 00) != 0) {
			continue;		// なくても構わない
		}
		file = _tfopen(txtbuf, _T("rb"));
		if (file == NULL) {
			continue;		// なくても構わない
		}
#endif
#endif /* _LINUX */
#ifdef SH_4
		if(get_PANEL_DBLOCK_ITEM( (void *)&pFile[i].item, file, head.wVersion ) != 1){
#else /* SH_4 */
		if(fread(&pFile[i].item,sizeof(PANEL_DBLOCK_ITEM),1,file) != 1){
#endif /* SH_4 */
			nRet = -4;
			goto EXIT;
		}
#ifdef CPU_BIGEND
		chg_PANEL_DBLOCK_ITEM( (void *)&pFile[i].item );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
		WideCharToMultiByte(CP_ACP, 0, (WCHAR*)pFile[i].item.szTitle, -1, pStringMB, 256, NULL, NULL);
		_tcscpy( pFile[i].item.szTitle,pStringMB );
		WideCharToMultiByte(CP_ACP, 0, (WCHAR*)pFile[i].item.szFname, -1, pStringMB, 256, NULL, NULL);
		_tcscpy( pFile[i].item.szFname,pStringMB );
#endif
		if(pFile[i].item.nFieldSize > 0){
			pField = (PPANEL_DBLOCK_SET)malloc(sizeof(PANEL_DBLOCK_SET)*pFile[i].item.nFieldSize);
			if(pField == NULL){
				nRet = -3;
				goto EXIT;
			}
			memset(pField,0,sizeof(PANEL_DBLOCK_SET)*pFile[i].item.nFieldSize);
			pRun = (PPANEL_DBLOCK_FIELD_RUN)malloc(sizeof(PANEL_DBLOCK_FIELD_RUN)*pFile[i].item.nFieldSize);
			if(pRun == NULL){
				free(pField);
				nRet = -3;
				goto EXIT;
			}
			memset(pRun,0,sizeof(PANEL_DBLOCK_FIELD_RUN)*pFile[i].item.nFieldSize);
			pFile[i].pField = pField;
			pFile[i].pRun = pRun;
			for(j=0;j<pFile[i].item.nFieldSize;j++){
#ifdef SH_4
				if(get_PANEL_DBLOCK_SET( (void *)&pField[j], file ) != 1){
#else /* SH_4 */
				if(fread(&pField[j],sizeof(PANEL_DBLOCK_SET),1,file) != 1){
#endif /* SH_4 */
					nRet = -4;
					goto EXIT;
				}
#ifdef CPU_BIGEND
				chg_PANEL_DBLOCK_SET( (void *)&pField[j] );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
				WideCharToMultiByte(CP_ACP, 0, (WCHAR*)pField[j].szField, -1, pStringMB, 256, NULL, NULL);
				_tcscpy( pField[j].szField,pStringMB );
#endif
				switch(pField[j].nFieldType){		/* フィールド形式(0:数値 1:文字列 2:ON/OFF) */
				case DBLOCK_FIELD_NUM:
					wSize = sizeof(DBLK_NUM);
					break;
				case DBLOCK_FIELD_STR:
					wSize = sizeof(DBLK_STR);
					break;
				case DBLOCK_FIELDONOFF:
					wSize = sizeof(DBLK_ONOFF);
					break;
				default:
					nRet = -4;
					goto EXIT;
					break;
				}
#ifdef SH_4
				if(pField[j].wFieldSize > 0)
					pField[j].dataField.pDat = malloc(wSize);
				if(pField[j].dataField.pDat == NULL){
					nRet = -3;
					goto EXIT;
				}
				if(get_PANEL_DBLK_FIELD(pField[j].dataField.pDat,pField[j].nFieldType,file) != 1){
					nRet = -4;
					goto EXIT;
				}
#else /*SH_4*/
				if(pField[j].wFieldSize > 0)
					pField[j].dataField.pDat = malloc(pField[j].wFieldSize);
				if(pField[j].dataField.pDat == NULL){
					nRet = -3;
					goto EXIT;
				}
				if(fread(pField[j].dataField.pDat,pField[j].wFieldSize,1,file) != 1){
					nRet = -4;
					goto EXIT;
				}
#endif /*SH_4*/
#ifdef CPU_BIGEND
				if ( pField[j].nFieldType == DBLOCK_FIELD_NUM ){
					chg_DBLK_NUM( (void *)pField[j].dataField.pNum );
				} else if ( pField[j].nFieldType == DBLOCK_FIELD_STR ){
					chg_DBLK_STR( (void *)pField[j].dataField.pStr );
				} else {
					chg_DBLK_ONOFF( (void *)pField[j].dataField.pOnoff );
				}
#endif /*CPU_BIGEND*/
				if(pField[j].nFieldType == DBLOCK_FIELDONOFF && pField[j].dataField.pOnoff->bCapChange){
					PDBLK_ONOFF pOnoff = pField[j].dataField.pOnoff;
					_TCHAR szBuffer[STRING_MAX_CHAR+1];
					/* On/Off data の銘板文字列を読み込む */
					pOnoff->pCaption = (PANEL_CAPTION1 *)malloc(sizeof(PANEL_CAPTION1) * pOnoff->nLang);
					if(pOnoff->pCaption == NULL){
						nRet = -3;
						goto EXIT;
					}
#ifdef SH_4
					for( short l=0 ; l<pOnoff->nLang; l++ ){
						if( get_PANEL_CAPTION1(&pOnoff->pCaption[l],file) != 1 ){
							nRet = -4;
							goto EXIT;
						}
					}
#else /*SH_4*/
					if(fread(pOnoff->pCaption, sizeof(PANEL_CAPTION1) * pOnoff->nLang, 1, file) != 1){
						nRet = -4;
						goto EXIT;
					}
#endif /*SH_4*/
#ifdef CPU_BIGEND
					for( short l=0 ; l<pOnoff->nLang; l++ ){
						IPSSChgEndianCap1( &pOnoff->pCaption[l] );
					}
#endif /*CPU_BIGEND*/
					for(k=0;k<pOnoff->nLang;k++) {
#ifndef _UNICODE
						WideCharToMultiByte(CP_ACP, 0, (WCHAR*)pOnoff->pCaption[k].font.szFontName, -1, pStringMB, 256, NULL, NULL);
						_tcscpy( pOnoff->pCaptionOn[k].font.szFontName,pStringMB );
#endif
						pOnoff->pCaption[k].pszCaption = NULL;
						if(pOnoff->pCaption[k].nStrlen > 0){
							if(fread(szBuffer, (pOnoff->pCaption[k].nStrlen + 1)  * sizeof(WCHAR), 1, file) != 1){
								nRet = -4;
								goto EXIT;
							}
#ifdef CPU_BIGEND
							for( short l=0 ; l<pOnoff->pCaption[k].nStrlen ; l++ ){
								IPSSChgEndian16( (short *)&szBuffer[l] );
							}
#endif /*CPU_BIGEND*/
#ifndef _UNICODE
							WideCharToMultiByte(CP_ACP, 0, (WCHAR*)szBuffer, -1, pStringMB, 256, NULL, NULL);
							_tcscpy( szBuffer,pStringMB );
#endif
							SetCaption1Str(&pOnoff->pCaption[k],szBuffer);	/* 文字列をPANEL_CAPTION1構造体へセット(文字列長も) */
						}
					}
					if(pOnoff->pCaptionOn){
						pOnoff->pCaptionOn = (PANEL_CAPTION1 *)malloc(sizeof(PANEL_CAPTION1) * pOnoff->nLang);
						if(pOnoff->pCaptionOn == NULL){
							nRet = -3;
							goto EXIT;
						}
#ifdef SH_4
						for( short l=0 ; l<pOnoff->nLang; l++ ){
							if( get_PANEL_CAPTION1(&pOnoff->pCaptionOn[l],file) != 1 ){
								nRet = -4;
								goto EXIT;
							}
						}
#else /*SH_4*/
						if(fread(pOnoff->pCaptionOn, sizeof(PANEL_CAPTION1) * pOnoff->nLang, 1, file) != 1){
							nRet = -4;
							goto EXIT;
						}
#endif /*SH_4*/
#ifdef CPU_BIGEND
						for( short l=0 ; l<pOnoff->nLang; l++ ){
							IPSSChgEndianCap1( &pOnoff->pCaptionOn[l] );
						}
#endif /*CPU_BIGEND*/
						for(k=0;k<pOnoff->nLang;k++){
#ifndef _UNICODE
							WideCharToMultiByte(CP_ACP, 0, (WCHAR*)pOnoff->pCaptionOn[k].font.szFontName, -1, pStringMB, 256, NULL, NULL);
							_tcscpy( pOnoff->pCaptionOn[k].font.szFontName,pStringMB );
#endif
							pOnoff->pCaptionOn[k].pszCaption = NULL;
							if(pOnoff->pCaptionOn[k].nStrlen > 0){
								if(fread(szBuffer, (pOnoff->pCaptionOn[k].nStrlen + 1)  * sizeof(WCHAR), 1, file) != 1){
									nRet = -4;
									goto EXIT;
								}
#ifdef CPU_BIGEND
								for( short l=0 ; l<pOnoff->pCaption[k].nStrlen ; l++ ){
									IPSSChgEndian16( (short *)&szBuffer[l] );
								}
#endif /*CPU_BIGEND*/
#ifndef _UNICODE
								WideCharToMultiByte(CP_ACP, 0, (WCHAR*)szBuffer, -1, pStringMB, 256, NULL, NULL);
								_tcscpy( szBuffer,pStringMB );
#endif
								SetCaption1Str(&pOnoff->pCaptionOn[k],szBuffer);	/* 文字列をPANEL_CAPTION1構造体へセット(文字列長も) */
							}
						}
					}
				}
			}
		}
		fclose(file);					
		file = NULL;
		/* load Datablock file */
		pFile[i].lRecordMax = pFile[i].item.ulMaxRecord;
		pFile[i].lCurrent = 0;
		pFile[i].nFirst = 1;
		pFile[i].nChanged = 0;
		pFile[i].nPartsAck = 0;

		DblkSetRecSize( &pFile[i] );	/* NSV62:レコードサイズの算出は最初に行う */ 
		pFile[i].nRecordCommentNum    = pFile[i].item.nRecordCommentNum;;
		pFile[i].nRecordCommentFormat = pFile[i].item.nRecordCommentFormat;
	}
	pData->pFile = pFile;
EXIT:
	// 画面ファイルのクローズ  
	if (file != NULL) {
		fclose(file);		
	}
	*nRetCode = nRet;
	if(nRet == 0 && fLoadErr)
		*nRetCode = fLoadErr;		// CSV file load error block no.  00.7.31
	if(nRet){
		if(pFile){
			for(i=0;i<head.lItemNum;i++){
				pField = pFile[i].pField;
				if(pField == NULL) continue;
				pRun = pFile[i].pRun;
				for(j=0;j<pFile[i].item.nFieldSize;j++){
					if(pField[j].dataField.pDat == NULL) continue;
					if(pField[j].nFieldType == DBLOCK_FIELDONOFF && pField[j].dataField.pOnoff->bCapChange){
						PDBLK_ONOFF pOnoff = pField[j].dataField.pOnoff;
						if(pOnoff->pCaption){
							for(k=0;k<pOnoff->nLang;k++) {
								if(pOnoff->pCaption[k].pszCaption)
									free(pOnoff->pCaption[k].pszCaption);
							}
							free(pOnoff->pCaption);
						}
						if(pOnoff->pCaptionOn){
							for(k=0;k<pOnoff->nLang;k++) {
								if(pOnoff->pCaptionOn[k].pszCaption)
									free(pOnoff->pCaptionOn[k].pszCaption);
							}
							free(pOnoff->pCaptionOn);
						}
					}
					free(pField[j].dataField.pDat);
				}
				free(pField);
				if(pRun) free(pRun);
				if(pFile[i].pRecordBuf) free(pFile[i].pRecordBuf);
			}
			free(pFile);
		}
/* 2004/5/11アイコンのユーザ編集↓*/
		if(pIconInfo) free(pIconInfo);
/* 2004/5/11アイコンのユーザ編集↑*/
		if(pData) free(pData);
		return NULL;
	}
	return pData;
}
// MODULE   : DBlockQuit
// ABSTRACT : Data block データの開放
// FUNCTION : none
// NOTE     : 
// RETURN   : none
//	          
// CREATE   : 99-10-14    K.Konomi
// UPDATE   : none
DllExport void DBlockQuit(void *pHandle)
{
	PPANEL_DBLOCK_RUN pData = (PPANEL_DBLOCK_RUN)IPSSGetDBlockData(pHandle);
	PPANEL_DBLOCK_FILE pFile = NULL;
	PPANEL_DBLOCK_SET pField = NULL;
	PPANEL_DBLOCK_FIELD_RUN pRun = NULL;
	int i,j,k;

	if(pData == NULL) return;
	pFile = pData->pFile;
	if(pFile){
		for(i=0;i<pData->head.lItemNum;i++){
			pField = pFile[i].pField;
			if(pField == NULL) continue;
			pRun = pFile[i].pRun;
			for(j=0;j<pFile[i].item.nFieldSize;j++){
				if(pField[j].dataField.pDat == NULL) continue;
				if(pField[j].nFieldType == DBLOCK_FIELDONOFF && pField[j].dataField.pOnoff->bCapChange){
					PDBLK_ONOFF pOnoff = pField[j].dataField.pOnoff;
					if(pOnoff->pCaption){
						for(k=0;k<pOnoff->nLang;k++) {
							if(pOnoff->pCaption[k].pszCaption)
								free(pOnoff->pCaption[k].pszCaption);
						}
						free(pOnoff->pCaption);
					}
					if(pOnoff->pCaptionOn){
						for(k=0;k<pOnoff->nLang;k++) {
							if(pOnoff->pCaptionOn[k].pszCaption)
								free(pOnoff->pCaptionOn[k].pszCaption);
						}
						free(pOnoff->pCaptionOn);
					}
				}
				free(pField[j].dataField.pDat);
			}
			free(pField);
			if(pRun) free(pRun);
			if(pFile[i].pRecordBuf) free(pFile[i].pRecordBuf);
		}
		free(pFile);
	}
// 2004/5/11アイコンのユーザ編集↓
	if(pData->pIconInfo){
		free(pData->pIconInfo);
	}
// 2004/5/11アイコンのユーザ編集↑

	free(pData);
}
// MODULE   : DBlockSetAddress
// ABSTRACT : Data block データの登録
// FUNCTION : none
// NOTE     : nType =	0:ローカルデバイスの登録
//						1:デフォルト値設定
// RETURN   : none
//	          
// CREATE   : 99-11-10    K.Konomi
// UPDATE   : none
DllExport void DBlockSetAddress(void *pHandle,short nType)
{
	PPANEL_DBLOCK_RUN pData = (PPANEL_DBLOCK_RUN)IPSSGetDBlockData(pHandle);
	PPANEL_DBLOCK_FILE pFile;	
	int i;

	if(!pData) return;
	if(!pData->pFile) return;
	pFile = pData->pFile;
	for(i=0;i<pData->head.lItemNum;i++){
		if(!pFile[i].item.nInterLock) continue;	// 2000.2.7 Bugfix
		if(nType == 0){
			IPSSDeviceAdr2Local(pHandle,&pFile[i].numrInterLock,&pFile[i].item.addressInterLock, CHECK_BOOL );
		} else if(nType == 1){
			if(pFile[i].nFirst){
				/* ファイルからロードしたとき */
				IPSSDeviceAdrCopy2NumDefault(pHandle,&pFile[i].numrInterLock,&pFile[i].item.addressInterLock);
			} else {
				IPSSCountLocalDev(pHandle,&pFile[i].item.addressInterLock);
			}
		}
	}
	if(nType == 0){
		memset(&pData->hint,0,sizeof(PANEL_DBLOCK_HINT));
		pData->hint.nPageNo = -1;	// 2000.2.17
	}
}
// MODULE   : DBlockCheck
// ABSTRACT : Data block dataの確認
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 99-11-10    K.Konomi
// UPDATE   : none
DllExport void DBlockCheck(void *pHandle)
{
	PPANEL_DBLOCK_RUN pData = (PPANEL_DBLOCK_RUN)IPSSGetDBlockData(pHandle);
	PPANEL_DBLOCK_FILE pFile;	
	int i;

	if(!pData) return;
	if(!pData->pFile) return;
	pFile = pData->pFile;
	for(i=0;i<pData->head.lItemNum;i++){
		if(pFile[i].nFirst){	/* ロード後初めて */
			pFile[i].nFirst = 0;
		}
		IPSSSetNumrData(pHandle,&pFile[i].item.addressInterLock,&pFile[i].numrInterLock, 0);
		if(pFile[i].nPartsAck){
			pFile[i].nPartsAck = 0;
			pFile[i].nChanged = 0;
		}
	}
}
