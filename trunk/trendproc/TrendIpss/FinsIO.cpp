/*
 *@file FinsIO.cpp
 *FisnGatewayとのＩ／Ｏ用共通関数群を集めたもの
 *2002.xx.xx RUN Ver 3.00  S.Nakata
*/
// ============================================================================
// @(h) FinsIO.cpp		   ver 1.00 ( RUN ﾘﾘｰｽﾊﾞｰｼﾞｮﾝ 3.00 20002.xx.xx S.Nakata )

// @(s) FisnGatewayとのＩ／Ｏ用共通関数群を集めたもの
//  
#ifdef _OS9000
#include "nsbs.h"
#define _OPT_PROTOS
#include <modes.h>
#include <process.h>
#endif
/*
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include <dlogrun.h>
#include <ipssrun.h>
#include <resource.h>
#include <pnldlog.h>

#include "EndChg.h"
#include "WinToOs9.h"
#include "winemu.h"

#include "AptComDef.h"			/// APT通信用共通定義  add by 2003.04.02
#include "host.h"
#include "MultiVendor.h"
*/
#include "TrendCommonInclude.h"
#define SZ_AREA_LIST_FILE_DATA		340
void cpy_AREA_LIST_TABLE( void *pTo, void *pFrom );
/**
 * アドレスデコード情報のポインタをRUNグローバル領域に格納する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドルのポインタ
 * @param void *pAreaData \n
 *		   I: ﾃﾞﾊﾞｲｽﾃﾞｺｰﾄﾞ情報のﾎﾟｲﾝﾀ
 * @return TRUE:OK/FALSE:NG
 *
 * @see PNLLDGetAreaList()
 *
 * @note 2005.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 */
int IPSSSetPlcAreaList(void *pHandle, void *pAreaData)
{
	if( pHandle == NULL ) 	{ return (FALSE); }
	PPANEL_USER_DLL ppudData=NULL;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;

	ppudData = (PPANEL_USER_DLL)pHandle;
	pprgGlobal = ppudData->getprgGlobal();
	if( !pprgGlobal ) {	return (FALSE);}
	pprgGlobal->setpPlcAreaList(pAreaData);
	return (TRUE);
}

/**
 * RUNグローバル領域に格納されているアドレスデコード情報のポインタを返す関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドルのポインタ
 * @param WORD *pTotal \n
 *		   O: 登録個数を返すポインタ
 * @return void* PAREALIST_FILE_DATA ≠NULL(正常)/=NULL(異常)
 *
 * @see PNLLDStringFromLDStruct()
 *
 * @note 2005.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 */
void* IPSSGetPlcAreaList(void *pHandle, WORD *pTotal)
{
	if( pHandle == NULL ) 	{ return (NULL); }
	PPANEL_USER_DLL ppudData=NULL;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;
	PPLC_AREALIST_DATA pAreaData=NULL;

	ppudData = (PPANEL_USER_DLL)pHandle;
	pprgGlobal = ppudData->getprgGlobal();
	if( !pprgGlobal ) {	return (NULL);}
	pAreaData=(PPLC_AREALIST_DATA)pprgGlobal->getpPlcAreaList();
	if( !pAreaData ) {	return (NULL);}

	*pTotal=pAreaData->wTotalHost;
	return((void*)pAreaData->pAreaList);
}

// ==========================================================================
/**
 * PNLAllocAreaList \
 * アドレス文字列変換用デコードファイルからデータ取得しRUNグローバルに取り込む関数です。\n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUNグローバルのポインタ
 * @return BOOL TRUE:OK/FALSE:NG
 * @see 
 * @note 2003.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
*/
BOOL PNLAllocPlcAreaList (PPANEL_RUN_GLOBAL pprgGlobal)
{
	FILE 					*fp;
	AREA_LIST_FILE_HEADER 	hfHeader={0};
	PPLC_AREALIST_DATA		pPlcAreaList=NULL;
	int	ret;
#ifdef NB_V1
	AREA_LIST_FILE_DATA	 	stData_dmy={0};
#endif

	if( pprgGlobal == NULL ){
		return(FALSE);
	}
	PANEL_USER_DLL 		pudData		;
	memset(&pudData,0,sizeof(pudData));
#ifdef _LINUX
	CHAR 					szSubProjectPath[STRING_MAX_CHAR]="";
	pudData.setprgGlobal(pprgGlobal);
	/// /fr0/run/Area_List.defファイルのOPEN
#ifndef _LINUX
	sprintf( szSubProjectPath,MAKE_PROJ_PATH_APTR1"/Area_List.def",0);
#else //_LINUX
	sprintf( szSubProjectPath,"/fr0/run/%s",AREA_LIST_FILE_FNAME);
#endif //_LINUX
	fp = fopen( szSubProjectPath, "rb" );
	if( fp == NULL ){
		return(FALSE);
	}
#else
	TCHAR					szSubProjectPath[_MAX_PATH + 1];
	pudData.pprgGlobal = pprgGlobal;
	_stprintf (szSubProjectPath, _T("%s"),AREA_LIST_FILE_FNAME);
//	_stprintf (szSubProjectPath, _T("%s\\%s"), IPSSGetProjectPath (&pudData),AREA_LIST_FILE_FNAME);
	// ホストデータのパスを保存する(プロジェクト変更を検知するため)
	fp = _tfopen(szSubProjectPath, TEXT("rb"));
	if( fp == NULL ){
		return(FALSE);
	}
#endif
	/// ヘッダ情報読出し
	memset(&hfHeader,0,sizeof(AREA_LIST_FILE_HEADER));
	ret = fread( &hfHeader,sizeof(AREA_LIST_FILE_HEADER),1,fp );
	if (ret != 1) {	
		goto ERROR_PROC;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&hfHeader.wFileVersion );
#endif /* CPU_BIGEND */
	if( hfHeader.wFileVersion != AREA_FILE_VERSION ){
		goto ERROR_PROC;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&hfHeader.wTotalHost );
#endif /* CPU_BIGEND */
	if(hfHeader.wTotalHost==0) {
		goto ERROR_PROC;
	}

	/// 登録数分の格納領域を確保
	pPlcAreaList = (PPLC_AREALIST_DATA)malloc(sizeof(PLC_AREALIST_DATA));
	if (pPlcAreaList == NULL) {
		goto ERROR_PROC;
	}
	pPlcAreaList->wTotalHost=hfHeader.wTotalHost;
	pPlcAreaList->pAreaList = (PAREA_LIST_FILE_DATA)malloc(sizeof(AREA_LIST_FILE_DATA)*hfHeader.wTotalHost);
	if (pPlcAreaList->pAreaList == NULL) {
		goto ERROR_PROC;
	}
	memset(pPlcAreaList->pAreaList,0,(sizeof(AREA_LIST_FILE_DATA)*hfHeader.wTotalHost));

	/// 全デコードデータ部読出し
#ifdef SH_4
#ifndef NB_V1
	AREA_LIST_FILE_DATA	 	stData_dmy={0};
#endif
	for( int i = 0; i < hfHeader.wTotalHost; i++ ){
		ret = fread( &stData_dmy, SZ_AREA_LIST_FILE_DATA,1,fp );
		if (ret != 1) {
			goto ERROR_PROC;
		}
		cpy_AREA_LIST_TABLE( (void *)&pPlcAreaList->pAreaList[i] , (void *)&stData_dmy);
#ifdef CPU_BIGEND
		chg_AREA_LIST_TABLE( (void *)&pPlcAreaList->pAreaList[i]  );
#endif /* CPU_BIGEND */
	}
#else /* SH_4 */
	ret = fread( pPlcAreaList->pAreaList, sizeof(AREA_LIST_FILE_DATA),hfHeader.wTotalHost,fp );
	if (ret != hfHeader.wTotalHost) {
		goto ERROR_PROC;
	}
#endif /* SH_4 */

	/// RUNのGlobal領域へポインタをセットする
	IPSSSetPlcAreaList(&pudData,(void*)pPlcAreaList);

	/// 正常終了処理
	fclose(fp);
	return TRUE;

	/// 異常終了処理
ERROR_PROC:
	if(pPlcAreaList) {
		if(pPlcAreaList->pAreaList) {
			free(pPlcAreaList->pAreaList);
		}
		free(pPlcAreaList);
	}
	fclose(fp);
	return FALSE;
}

// ==========================================================================
/**
 * RUNグローバル領域に格納されているアドレスデコード情報の領域を開放する関数です \n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUNグローバルのポインタ
 * @return NONE
 *
 * @see PNLReleaseVlinksBuf()
 *
 * @note 2005.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 */
void PNLFreePlcAreaList(PPANEL_RUN_GLOBAL pprgGlobal)
{

	if( !pprgGlobal ) {	return ;}

	PPLC_AREALIST_DATA pAreaData=NULL;
#ifdef _LINUX
	pAreaData=(PPLC_AREALIST_DATA)pprgGlobal->getpPlcAreaList();
#else
	pAreaData=(PPLC_AREALIST_DATA)pprgGlobal->pPlcAreaList;
#endif
	if( !pAreaData ) {	return ;}

	free(pAreaData->pAreaList);
	free(pAreaData);
#ifdef _LINUX
	pprgGlobal->setpPlcAreaList(NULL);
#else
	pprgGlobal->pPlcAreaList=NULL;
#endif
}
