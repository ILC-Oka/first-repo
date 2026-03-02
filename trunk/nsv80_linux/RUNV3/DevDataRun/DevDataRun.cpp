// @(h) DevDataRun.cpp 2008.12.20 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応

//
//	ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送関数
//
//

////////////////////////////////////////////////////////////
// インクルードファイル
////////////////////////////////////////////////////////////
#ifdef	_LINUX
//#include "nsbs.h"
#include "runv3commoninclude.h"
#define	_OPT_PROTOS
//#include <modes.h>
//#include <windows.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include <string.h>
//#include <winemu.h>
//#include <ctype.h>
#include "nsconst.h"
#else //_LINUX
#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
#ifdef CLIB2
#include <clib2.h>
#else
#include <clib.h>
#endif
#define _TCHAR TCHAR
#endif
#endif //_LINUX

//#include <run.h>
//#include <ipssrun.h>
#include <PnlDlog.h>

//#include <io.h>

#ifdef	_LINUX
#include "CFfuncs.h"	/*CFアクセス関数用*/
#ifndef	 UNICODE
#define	_OPT_PROTOS
#include <modes.h>
#endif//!UNICODE
#endif//_LINUX

#ifdef	_LINUX
#include "TagUtl.h"
#include "WinToOs9.h"
#include "ConfigData.h"
#endif//_LINUX

////////////////////////////////////////////////////////////
//	関数宣言
////////////////////////////////////////////////////////////
static	short	LoadDevDataTranceItemInfo(PPANEL_RUN_GLOBAL pprgGlobal, FILE *fp, void *pDataBuf);
static	short	LoadDevDataTranceItemData(PPANEL_RUN_GLOBAL pprgGlobal, WORD wIndex, void *pItemBuf);
static	short	LoadDevDataTranceGroupInfo(PPANEL_RUN_GLOBAL pprgGlobal, FILE *fp, void *pDataBuf);
static	bool	GetCycleTriggerCondition(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex);
static	bool	GetDeviceTriggerCondition(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex);
static	bool	IsExecuteCondition(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex, short nTrigger, short nComplete);
static	short	SetTranceCompleteSignal(PPANEL_RUN_GLOBAL pprgGlobal, short nSignal);
#ifdef	_LINUX
static	int		getTranceMax(PADDRESS_NUM paddressV);
static	int		getTranceCycle(PADDRESS_NUM paddressV);
#else	/*#ifdef	_LINUX*/
static	int		getTranceMax(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM paddressV);
static	int		getTranceCycle(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM paddressV);
#endif	/*#ifdef	_LINUX*/
static	WORD	getDeviceType(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddr);
static	WORD	getDeviceSize(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddr);
static	WORD	getDataTypeSize(short nDataType);
static	short	CompareDeviceSize(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddr1, PADDRESS_NUM pAddr2);
static	short	checkDeviceSizeError(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex);
static	WORD	getTranceElementNum(short nDataType);
static	long	getAllTranceElementSize(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex);
static	short	ChangeEndianTranceData(void *pData, short nDataType, WORD wElementNum);
static	bool	IsExecTranceCycle(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM paddressV);
static	short	ExecDevDataTranceRead(PPANEL_RUN_GLOBAL pprgGlobal);
static	short	WriteDeviceData(
								PPANEL_RUN_GLOBAL			pprgGlobal,
								PPANEL_DEV_ITEM_INFO_RUN	pItem,
								WORD						wElement,
								WORD						wWriteNum,
								void						*pTranceSrc
								);
static	short	ExecDevDataTranceWrite(PPANEL_RUN_GLOBAL pprgGlobal);
static	short	ExecuteDevDataTrance(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex);
static	short	WriteDevDataTranceSignal(void *pHandle, WORD wGroupIndex, WORD wKind, short nOnOff);

////////////////////////////////////////////////////////////
// グローバル変数定義
////////////////////////////////////////////////////////////

/****************************************************************************/
/*	ﾃﾞﾊﾞｯｸﾞ用定義															*/
/****************************************************************************/
static	inline	void DevDataRun_noFunc(...){}

///#define	CHK_TIM			1
///#define	DEVDATARUN_DEBUG_PRINT			1	///< エラー情報出力用
///#define	DEVDATARUN_MEMORY_LEAK			1	///< ﾒﾓﾘﾘｰｸﾁｪｯｸ用

#ifdef DEVDATARUN_DEBUG_PRINT
#ifndef	_LINUX
typedef DWORD	u_int32;
typedef short	int16;
#endif	/*#ifndef	_LINUX*/
#include <time.h>
#ifdef	_LINUX
static	time_t		timeOnTimer[8] = {0};
static	u_int32		tickOnTimer[8] = {0};
#else	/*#ifdef	_LINUX*/
static	SYSTEMTIME	timeOnTimer[8] = {0};
#endif	/*#ifdef	_LINUX*/
#define	DEVDATARUN_TRACE	printf
#else	/*#ifdef DEVDATARUN_DEBUG_PRINT*/
#define	DEVDATARUN_TRACE	DevDataRun_noFunc
#endif	/*#ifdef DEVDATARUN_DEBUG_PRINT*/

#ifdef DEVDATARUN_MEMORY_LEAK
static	long		gDevDataTranceAlloc = 0;
static	long		gDevDataTranceFree = 0;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/

/****************************************************************************/
/*	以下、処理部															*/
/****************************************************************************/
//========================================================================================
//  [NSV3 Porting] :endianness change
//========================================================================================
#ifdef	_LINUX				//[NSV3 Porting]: to enable change endian
/****************************************************************************/
/*	ﾃｽﾄﾗﾝに、以下のｴﾝﾃﾞｨｱﾝ変換用ﾏｸﾛと関数がないため、ここで定義する			*/
/****************************************************************************/
/*ﾏｸﾛ*/
#define	SWAPLONG(a) \
	    (((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24))
#define SWAPWORD(a) \
		((a>>8)&0xff)|((a<<8)&0xff00)
/*****************************************************************************/
/*
// MODULE   : IPSSChgEndian32
// ABSTRACT : 32ビット変数のエンディアン変換
// FUNCTION :
// NOTE     : none
// RETURN   :
// CREATE   : 99-09-20 T.Shimizu
// UPDATE   : none
*/
//========================================================================================
//  [NSV3 Porting] : multiple definition resolution
//========================================================================================
static void IPSSChgEndian_32( long *Num )					//[NSV3 Porting]: changes name of function to resolve multiple definition
{
	long	lWk = SWAPLONG( *Num );;
	*Num = lWk;
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndian16
// ABSTRACT : 16ビット変数のエンディアン変換
// FUNCTION :
// NOTE     : none
// RETURN   :
// CREATE   : 99-09-20 T.Shimizu
// UPDATE   : none
*/
static void IPSSChgEndian_16( short *Num )					//[NSV3 Porting]: changes name of function to resolve multiple definition
{
	short	nWk = SWAPWORD( *Num );
	*Num = nWk;
}
#endif	/*#ifndef	_LINUX*/

/////////////////////////////////////////////////////////////////////////////
/*
*/
#define	SWAPLONG_W(a) \
	    (((a&0xff000000)>>16)|((a & 0xff0000)>>16)|((a & 0xff00)<<16)|((a&0xff)<<16))
static void ChgEndian32( long *Num )
{
#if defined (_MPFSH4)
	_asm("
		mov.l	%0,%1
		swap.w	%1,%1
		mov.l	%1,%0
		",
		__obj_assign(*Num),
		__reg_gen()
	);
#else
#ifndef _LINUX		//[NSV3 Porting]: no swap required
	*Num = SWAPLONG_W( *Num );;
#endif
#endif
}

/////////////////////////////////////////////////////////////////////////////
/**
* DevDataTranceInitの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送初期化 \n
* @param	void *pHandle \n
*				I:ハンドル
* @return	short	0：正常完了 0以外：異常終了 \n
* @see		PNLLoadProject \n
* @note		2008.12.20	新規作成 \n
*/
#ifdef	_LINUX
short	DevDataTranceInit(void *pHandle)
#else	/*#ifdef	_LINUX*/
__declspec(dllexport) short	DevDataTranceInit(void *pHandle)
#endif	/*#ifdef	_LINUX*/
{
	short				nRet = 0;
	PPANEL_USER_DLL		pudData = NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal = NULL;
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc = 0;
gDevDataTranceFree = 0;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	/*ﾗﾝ共通構造体取得*/
	pudData = (PPANEL_USER_DLL)pHandle;
	if (NULL == pudData) {
		return(-1);
	}
	pprgGlobal = pudData->getprgGlobal();
	if (NULL == pprgGlobal) {
		return(-1);
	}
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ﾌｧｲﾙのﾛｰﾄﾞ*/
#ifdef _LINUX
	nRet = LoadDevDataTranceFile(pprgGlobal);
	if (0 != nRet) {
		return(nRet);
	}
#else /*#ifdef _LINUX*/
	/// 2009/3/30 [NSV820]テストランは、未サポートとする仕様に変更
	/// ※一括読出/書込でTESTTOOL側に新規にアドレスが追加された場合の
	/// CHとBITの連動時、初期化してしまう不具合が改善されたら有効にする
	nRet = 0;
#endif /*#ifdef _LINUX*/
	/*転送実行中ﾌﾗｸﾞOFF*/
	pprgGlobal->setDevDataTranceExec(DEVDATA_FLG_OFF);
	/*転送中ｸﾞﾙｰﾌﾟ初期化*/
	pprgGlobal->setDevDataTranceExecGroupIndex(DEVDATA_INIT_INDEX);
	/*転送中ｸﾞﾙｰﾌﾟｱｲﾃﾑ初期化*/
	pprgGlobal->setDevDataTranceExecItemIndex(DEVDATA_INIT_INDEX);
	/*読出/書込状況初期化*/
	pprgGlobal->setDevDataTranceReadWrite(DEVDATA_RW_INIT);
	/*読出/書込実行済みｻｲｽﾞ初期化*/
	pprgGlobal->setDevDataTranceAllExecuted(0);
	pprgGlobal->setDevDataTranceExecutedNum(0);
	/*読出/書込実行ｻｲｸﾙ数初期化*/
	pprgGlobal->setDevDataTranceCycleNum(0);
	return(nRet);
}

/**
* LoadDevDataTranceItemInfoの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｱｲﾃﾑ情報読出 \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				I:ﾗﾝ共通情報構造体
* @param	FILE				*fp \n
*				I:ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙﾎﾟｲﾝﾀ
* @param	void				*pInfo \n
*				O:ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｱｲﾃﾑ情報ﾊﾞｯﾌｧ
* @return	short	\n
*					0：正常終了
*					-4：設定テーブルファイルリードエラー
*					-5：メモリ確保エラー
*					その他マイナス値：異常終了
* @see		LoadDevDataTranceItemData \n
* @note		2008.12.20	新規作成 \n
*
*/
static	short	LoadDevDataTranceItemInfo(PPANEL_RUN_GLOBAL pprgGlobal, FILE *fp, void *pDataBuf)
{
	short						nRet = 0, nrc = 0;
	PPANEL_DEV_ITEM_INFO_RUN	pInfo = (PPANEL_DEV_ITEM_INFO_RUN)pDataBuf;
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙｻｲｽﾞ分ｼｰｸ			*/
	/*----------------------------------------------*/
	if (fseek(fp, SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE, SEEK_CUR) != 0) {
		return(-4);
	}
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｱｲﾃﾑ情報読出（ｺﾒﾝﾄ除く）	*/
	/*----------------------------------------------*/
#ifdef SH_4
	nrc = get_PANEL_DEV_ITEM_INFO((void*)pInfo, fp);
	if (nrc != 1) {
		if (-1 == nrc) {
			return(-5);		/*ﾒﾓﾘ確保ｴﾗｰ*/
		}
		else {
			return(-4);		/*ﾌｧｲﾙ読出ｴﾗｰ*/
		}
#else
	if (fread(pInfo, (SZ_PANEL_DEVDATA_ITEM_INFO_NOSTR - SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE), 1, fp) != 1) {
		return(-4);
#endif
	}
#ifdef CPU_BIGEND
	chg_PANEL_DEV_ITEM_INFO((void*)pInfo);
#endif /* CPU_BIGEND */
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑｺﾒﾝﾄ読出					*/
	/*----------------------------------------------*/
#ifdef	DEVDATATRANCE_NOSTRING
	/*ｱｲﾃﾑｺﾒﾝﾄ読み飛ばし*/
	if (0 < pInfo->wCommentNum) {
		if (fseek(fp, ((pInfo->wCommentNum + 1) * sizeof(WCHAR)), SEEK_CUR) != 0) {	/*文字数+NULL文字分読み飛ばし*/
			return(-2);
		}
	}
	else {
		;	/*ｺﾒﾝﾄなしはﾃﾞｰﾀもなし*/
	}
#else	/*#ifdef	DEVDATATRANCE_NOSTRING*/
	if (0 < pInfo->wCommentNum) {
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑｺﾒﾝﾄﾊﾞｯﾌｧ取得*/
		pInfo->pszComment = (TCHAR *)calloc((pInfo->wCommentNum + 1), sizeof(WCHAR));
		if (NULL == pInfo->pszComment) {
			return(-5);
		}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑｺﾒﾝﾄ読出*/
#ifdef SH_4
		if (get_PANEL_DEVDATA_STRING((void*)pInfo->pszComment, fp, (pInfo->wCommentNum + 1)) != 1) {
#else
		if (fread(pInfo->pszComment, ((pInfo->wCommentNum + 1) * sizeof(WCHAR)), 1, fp) != 1) {
#endif
			return(-4);
		}
#ifdef CPU_BIGEND
		chg_PANEL_DEVDATA_STRING((void*)pInfo->pszComment, pInfo->wCommentNum);
#endif /* CPU_BIGEND */
	}
	else {
		/*名称なしはﾃﾞｰﾀもなし*/
		pInfo->pszComment = NULL;
	}
#endif	/*#ifdef	DEVDATATRANCE_NOSTRING*/

	return(0);
}

/**
* LoadDevDataTranceItemDataの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙ読出 \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				I:ﾗﾝ共通情報構造体
* @param	WORD				wIndex \n
*				I:ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ
* @param	void				*pItemBuf \n
*				O:ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｱｲﾃﾑ情報保存ﾊﾞｯﾌｧ
* @return	short	\n
*					0：正常終了
*					-3：設定テーブルファイルオープンエラー
*					-4：設定テーブルファイルリードエラー
*					-5：メモリ確保エラー
*					その他マイナス値：異常終了
* @see		LoadDevDataTranceFile \n
* @note		2008.12.20	新規作成 \n
*
*/
static	short	LoadDevDataTranceItemData(PPANEL_RUN_GLOBAL pprgGlobal, WORD wIndex, void *pItemBuf)
{
	short						nRet = 0, nrc = 0;
	WORD						i;
	char						szFname[_MAX_PATH+1] = {0};
#ifdef _LINUX
	char						szFullpath[_MAX_PATH+1] = {0};
#else /*#ifdef _LINUX*/
	_TCHAR						szFullpath[_MAX_PATH+1] = {0};
	_TCHAR						txtbuf[1024] = {0};
#endif /*#ifdef _LINUX*/
	FILE						*fp = NULL;
	PPANEL_DEV_ITEM_DATA_RUN	pItemInfo = (PPANEL_DEV_ITEM_DATA_RUN)pItemBuf;
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙｵｰﾌﾟﾝ				*/
	/*----------------------------------------------*/
#ifdef _LINUX
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙ名生成*/
	sprintf(szFname, MAKE_DEVDATA_ITEM_FNAME_FORMAT, wIndex);
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙのﾌﾙﾊﾟｽ生成*/
	sprintf(szFullpath, "%s", FromPathCheck(szFname, -1));	/*ﾌｧｲﾙ有無ﾁｪｯｸなし*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙｵｰﾌﾟﾝ*/
	fp = fopen(szFullpath, "rb");
	if (NULL == fp) {
		nRet = -3;
		goto LOAD_EXIT;
	}
#else /* _LINUX */
	PANEL_USER_DLL	pudData;
	pudData.setprgGlobal(pprgGlobal);
	lstrcpy(szFullpath, IPSSGetProjectPath(&pudData));
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙのﾌﾙﾊﾟｽ生成*/
	_stprintf(txtbuf, MAKE_DEVDATA_ITEM_FNAME_FORMAT, szFullpath, wIndex);
	fp = _tfopen(txtbuf, _T("rb"));
	if (NULL == fp) {
		nRet = -3;
		goto LOAD_EXIT;
	}
#endif /* _LINUX */
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｱｲﾃﾑ情報ﾍｯﾀﾞ読出			*/
	/*----------------------------------------------*/
#ifdef SH_4
	nrc = get_PANEL_DEV_ITEM_HEAD((void*)&pItemInfo->pnlDevItemHead, fp);
	if (nrc != 1) {
		if (-1 == nrc) {
			nRet = -5;		/*ﾒﾓﾘ確保ｴﾗｰ*/
		}
		else {
			nRet = -4;		/*ﾌｧｲﾙ読出ｴﾗｰ*/
		}
#else
	if (fread(&pItemInfo->pnlDevItemHead, sizeof(PANEL_DEV_ITEM_HEAD_RUN), 1, fp) != 1) {
		nRet = -4;
#endif
		goto LOAD_EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_DEV_ITEM_HEAD((void*)&pItemInfo->pnlDevItemHead);
#endif /* CPU_BIGEND */
	/*ｱｲﾃﾑ数ﾁｪｯｸ*/
	if (0 >= pItemInfo->pnlDevItemHead.wItemNum) {
		/*ｱｲﾃﾑ設定なしの場合は正常終了*/
		goto LOAD_EXIT;
	}
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｱｲﾃﾑ情報保存ﾊﾞｯﾌｧ取得		*/
	/*----------------------------------------------*/
	pItemInfo->pppnlDevItemInfo = (PANEL_DEV_ITEM_INFO_RUN**)calloc(pItemInfo->pnlDevItemHead.wItemNum, sizeof(PPANEL_DEV_ITEM_INFO_RUN));
	if (NULL == pItemInfo->pppnlDevItemInfo) {
		nRet = -5;
		goto LOAD_EXIT;
	}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｱｲﾃﾑ情報読出				*/
	/*----------------------------------------------*/
	for (i = 0; i < pItemInfo->pnlDevItemHead.wItemNum; i++) {
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｱｲﾃﾑ情報ﾊﾞｯﾌｧ確保*/
		pItemInfo->pppnlDevItemInfo[i] = (PPANEL_DEV_ITEM_INFO_RUN)calloc(1, sizeof(PANEL_DEV_ITEM_INFO_RUN));
		if (NULL == pItemInfo->pppnlDevItemInfo[i]) {
			nRet = -5;
			goto LOAD_EXIT;
		}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ情報読出*/
		nrc = LoadDevDataTranceItemInfo(pprgGlobal, fp, (void*)pItemInfo->pppnlDevItemInfo[i]);
		if (0 != nrc) {
			nRet = nrc;
			goto LOAD_EXIT;
		}
	}
LOAD_EXIT:;
	if (NULL != fp) {
		fclose(fp);
		fp = NULL;
	}
	return(nRet);
}

/**
* LoadDevDataTranceGroupInfoの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ情報読出 \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				I:ﾗﾝ共通情報構造体
* @param	FILE				*fp \n
*				I:ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟﾌｧｲﾙﾎﾟｲﾝﾀ
* @param	void				*pInfo \n
*				O:ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ情報ﾊﾞｯﾌｧ
* @return	short	\n
*					0：正常終了
*					-1：設定テーブルファイルオープンエラー
*					-2：設定テーブルファイルリードエラー
*					-5：メモリ確保エラー
*					その他マイナス値：異常終了
* @see		LoadDevDataTranceFile \n
* @note		2008.12.20	新規作成 \n
*
*/
static	short	LoadDevDataTranceGroupInfo(PPANEL_RUN_GLOBAL pprgGlobal, FILE *fp, void *pDataBuf)
{
	short						nRet = 0, nrc = 0;
	PPANEL_DEV_GROUP_INFO_RUN	pInfo = (PPANEL_DEV_GROUP_INFO_RUN)pDataBuf;
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ情報ﾌｧｲﾙｻｲｽﾞ分ｼｰｸ		*/
	/*----------------------------------------------*/
	if (fseek(fp, SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE, SEEK_CUR) != 0) {
		return(-2);
	}
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ情報読出（名称除く）	*/
	/*----------------------------------------------*/
#ifdef SH_4
	nrc = get_PANEL_DEV_GROUP_INFO((void*)pInfo, fp);
	if (nrc != 1) {
		if (-1 == nrc) {
			return(-5);		/*ﾒﾓﾘ確保ｴﾗｰ*/
		}
		else {
			return(-2);		/*ﾌｧｲﾙ読出ｴﾗｰ*/
		}
#else
	if (fread(pInfo, (SZ_PANEL_DEVDATA_GROUP_INFO_NOSTR - SZ_PANEL_DEVDATA_STRUCTSIZE_SIZE), 1, fp) != 1) {
		return(-2);
#endif
	}
#ifdef CPU_BIGEND
	chg_PANEL_DEV_GROUP_INFO((void*)pInfo);
#endif /* CPU_BIGEND */
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ名称読出				*/
	/*----------------------------------------------*/
#ifdef	DEVDATATRANCE_NOSTRING
	/*ｸﾞﾙｰﾌﾟ名称読み飛ばし*/
	if (0 < pInfo->wGroupNameNum) {
		if (fseek(fp, ((pInfo->wGroupNameNum + 1) * sizeof(WCHAR)), SEEK_CUR) != 0) {	/*文字数+NULL文字分読み飛ばし*/
			return(-2);
		}
	}
	else {
		;	/*名称なしはﾃﾞｰﾀもなし*/
	}
#else	/*#ifdef	DEVDATATRANCE_NOSTRING*/
	if (0 < pInfo->wGroupNameNum) {
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ名称ﾊﾞｯﾌｧ取得*/
		pInfo->pszGroupName = (TCHAR*)calloc((pInfo->wGroupNameNum + 1), sizeof(WCHAR));
		if (NULL == pInfo->pszGroupName) {
			return(-5);
		}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ名称読出*/
#ifdef SH_4
		nrc = get_PANEL_DEVDATA_STRING((void*)pInfo->pszGroupName, fp, (pInfo->wGroupNameNum + 1));
		if (nrc != 1) {
			if (-1 == nrc) {
				return(-5);		/*ﾒﾓﾘ確保ｴﾗｰ*/
			}
			else {
				return(-2);		/*ﾌｧｲﾙ読出ｴﾗｰ*/
			}
#else	/*#ifdef SH_4*/
		if (fread(pInfo->pszGroupName, ((pInfo->wGroupNameNum + 1) * sizeof(WCHAR)), 1, fp) != 1) {
			return(-2);
#endif	/*#ifdef SH_4*/
		}
#ifdef CPU_BIGEND
		chg_PANEL_DEVDATA_STRING((void*)pInfo->pszGroupName, pInfo->wGroupNameNum);
#endif /* CPU_BIGEND */
	}
	else {
		/*名称なしはﾃﾞｰﾀもなし*/
		pInfo->pszGroupName = NULL;
	}
#endif	/*#ifdef	DEVDATATRANCE_NOSTRING*/

	/*各ﾌﾗｸﾞ初期化*/
	pInfo->nTranceComplete = DEVDATA_FLG_OFF;	/*転送完了ﾌﾗｸﾞOFF*/
	pInfo->nFirst = DEVDATA_FLG_ON;				/*ﾃﾞｰﾀﾛｰﾄﾞﾌﾗｸﾞON*/

	/// 周期開始時刻を設定しておく
#ifdef FILETIME_VERSTION
	SYSTEMTIME		stNow;
	GetSystemTime(&stNow);
	SystemTimeToFileTime(&stNow, &pInfo->timeExec);
#else	/*#ifdef FILETIME_VERSTION*/
#ifdef _LINUX
	_os_getime(&pInfo->timeExec.time, &pInfo->timeExec.tick);
#else
	SYSTEMTIME	stNow;
	time(&pInfo->timeExec.time);
	GetSystemTime(&stNow);
	pInfo->timeExec.tick = stNow.wMilliseconds;
#endif
#endif	/*#ifdef FILETIME_VERSTION*/
	return(0);
}

/**
* LoadDevDataTranceFileの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送情報ﾌｧｲﾙ読出 \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @return	short	\n
*					0：正常終了
*					-1：設定テーブルファイルオープンエラー
*					-2：設定テーブルファイルリードエラー
*					-3：グループ設定ファイルオープンエラー
*					-4：グループ設定ファイルリードエラー
*					-5：メモリ確保エラー
*					その他マイナス値：異常終了
* @see		DevDataTranceInit \n
* @note		2008.12.20	新規作成 \n
*
*/
#ifdef	_LINUX
short	LoadDevDataTranceFile(PPANEL_RUN_GLOBAL pprgGlobal)
#else	/*#ifdef	_LINUX*/
__declspec(dllexport) short	LoadDevDataTranceFile(PPANEL_RUN_GLOBAL pprgGlobal)
#endif	/*#ifdef	_LINUX*/
{
	short						nRet = 0, nrc = 0;
#ifdef _LINUX
	char						szFullpath[_MAX_PATH+1] = {0};
#else /* _LINUX */
	_TCHAR						szFullpath[_MAX_PATH+1] = {0};
	_TCHAR						txtbuf[1024] = {0};
#endif /* _LINUX */
	FILE						*fp = NULL;
	WORD						i;
	PDEVICE_DATA_TRANCE_INFO	pInfo = NULL;
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送情報保存ﾊﾞｯﾌｧ取得*/
	pInfo = (PDEVICE_DATA_TRANCE_INFO)pprgGlobal->getDevDataTranceInfo();
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送管理ﾌｧｲﾙｵｰﾌﾟﾝ					*/
	/*----------------------------------------------*/
#ifdef _LINUX
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送管理ﾌｧｲﾙのﾌﾙﾊﾟｽ生成*/
	sprintf(szFullpath, "%s", FromPathCheck(MAKE_DEVDATA_MNG_PATH_FNAME, -1));	/*ﾌｧｲﾙ有無ﾁｪｯｸなし*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送管理ﾌｧｲﾙｵｰﾌﾟﾝ*/
	fp = fopen(szFullpath, "rb");
	if (NULL == fp) {
		/*ｵｰﾌﾟﾝｴﾗｰなので、ファイル有無をﾁｪｯｸ*/
		if (access(szFullpath, 00) == 0){
			/*ﾌｧｲﾙがあるのでｴﾗｰ*/
			nRet = -1;
		}
		goto LOAD_EXIT;
	}
#else /* _LINUX */
	PANEL_USER_DLL	pudData;
	pudData.setprgGlobal(pprgGlobal);
	lstrcpy(szFullpath, IPSSGetProjectPath(&pudData));
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送管理ﾌｧｲﾙのﾌﾙﾊﾟｽ生成*/
	_stprintf(txtbuf, MAKE_DEVDATA_MNG_PATH_FNAME, szFullpath);
	fp = _tfopen(txtbuf, _T("rb"));
	if (NULL == fp) {
		/*ｵｰﾌﾟﾝｴﾗｰなので、ファイル有無をﾁｪｯｸ*/
		if (_taccess(txtbuf, 00) == 0){
			/*ﾌｧｲﾙがあるのでｴﾗｰ*/
			nRet = -1;
		}
		goto LOAD_EXIT;
	}
#endif /* _LINUX */
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ﾃｰﾌﾞﾙﾍｯﾀﾞ読出				*/
	/*----------------------------------------------*/
#ifdef SH_4
	nrc = get_PANEL_DEV_GROUP_HEAD((void*)&pInfo->pnlDevGroupHead, fp);
	if (nrc != 1) {
		if (-1 == nrc) {
			nRet = -5;		/*ﾒﾓﾘ確保ｴﾗｰ*/
		}
		else {
			nRet = -2;		/*ﾌｧｲﾙ読出ｴﾗｰ*/
		}
#else
	if (fread(&pInfo->pnlDevGroupHead, sizeof(PANEL_DEV_GROUP_HEAD_RUN), 1, fp) != 1) {
		nRet = -2;
#endif
		goto LOAD_EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_DEV_GROUP_HEAD((void*)&pInfo->pnlDevGroupHead);
#endif /* CPU_BIGEND */
	/*ｸﾞﾙｰﾌﾟ設定ﾁｪｯｸ*/
	if (0 >= pInfo->pnlDevGroupHead.wGroupNum) {
		/*ｸﾞﾙｰﾌﾟ設定なしの場合は正常終了*/
		goto LOAD_EXIT;
	}
	/*--------------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ情報ﾊﾞｯﾌｧ保存用ﾊﾞｯﾌｧ取得	*/
	/*--------------------------------------------------*/
	pInfo->pppnlDevGroupInfo = (PANEL_DEV_GROUP_INFO_RUN**)calloc(pInfo->pnlDevGroupHead.wGroupNum, sizeof(PPANEL_DEV_GROUP_INFO_RUN));
	if (NULL == pInfo->pppnlDevGroupInfo) {
		nRet = -5;
		goto LOAD_EXIT;
	}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ情報読出				*/
	/*----------------------------------------------*/
	for (i = 0; i < pInfo->pnlDevGroupHead.wGroupNum; i++) {
		PPANEL_DEV_GROUP_INFO_RUN	pInfoBuf = NULL;
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ情報ﾊﾞｯﾌｧ確保*/
		pInfo->pppnlDevGroupInfo[i] = (PPANEL_DEV_GROUP_INFO_RUN)calloc(1, sizeof(PANEL_DEV_GROUP_INFO_RUN));
		if (NULL == pInfo->pppnlDevGroupInfo[i]) {
			nRet = -5;
			goto LOAD_EXIT;
		}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｸﾞﾙｰﾌﾟ情報読出*/
		nrc = LoadDevDataTranceGroupInfo(pprgGlobal, fp, (void*)pInfo->pppnlDevGroupInfo[i]);
		if (0 != nrc) {
			nRet = nrc;
			goto LOAD_EXIT;
		}
	}
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送管理ﾌｧｲﾙｸﾛｰｽﾞ					*/
	/*----------------------------------------------*/
	if (NULL != fp) {
		fclose(fp);
		fp = NULL;
	}
	else {
		nRet = -1;
		goto LOAD_EXIT;
	}
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定情報保存ﾊﾞｯﾌｧ領域取得	*/
	/*----------------------------------------------*/
	pInfo->pppnlDevItemData = (PANEL_DEV_ITEM_DATA_RUN**)calloc(pInfo->pnlDevGroupHead.wGroupNum, sizeof(PPANEL_DEV_ITEM_DATA_RUN));
	if (NULL == pInfo->pppnlDevItemData) {
		nRet = -5;
		goto LOAD_EXIT;
	}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	/*----------------------------------------------*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙ情報読出			*/
	/*----------------------------------------------*/
	for (i = 0; i < pInfo->pnlDevGroupHead.wGroupNum; i++) {
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送設定ｱｲﾃﾑ情報保存ﾊﾞｯﾌｧ取得*/
		PPANEL_DEV_ITEM_DATA_RUN	pInfoBuf = (PPANEL_DEV_ITEM_DATA_RUN)calloc(1, sizeof(PANEL_DEV_ITEM_DATA_RUN));
		if (NULL == pInfoBuf) {
			nRet = -5;
			goto LOAD_EXIT;
		}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
		pInfo->pppnlDevItemData[i] = pInfoBuf;
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｱｲﾃﾑ設定ﾌｧｲﾙ読出*/
		nrc = LoadDevDataTranceItemData(pprgGlobal, i, (void*)pInfoBuf);
		if (0 != nrc) {
			nRet = nrc;
			goto LOAD_EXIT;
		}
	}

LOAD_EXIT:;
	if (NULL != fp) {
		fclose(fp);
		fp = NULL;
	}

	return(nRet);
}

/**
* DevDataTranceSetAddressの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送のﾄﾘｶﾞｱﾄﾞﾚｽのﾓﾆﾀ情報初期化、ﾓﾆﾀ登録 \n
* @param	void *pHandle \n
*				I:ハンドル
* @param	short nType \n
*				I:実行種別 0:モニタ登録 1:モニタ情報初期化
* @param	short nMode \n
*				I:実行モジュール指定 0:データログタスク側  1:NSラン側(現状、未使用)
* @return	short	0：正常完了 0以外：異常終了 \n
* @see		PNLSetDataAllPageDefault,PNLRecalcLocalDev,PNLSetLocalDeviceAll \n
* @note		2008.12.20	新規作成 \n
*/
#ifdef	_LINUX
short	DevDataTranceSetAddress(void *pHandle, short nType, short nMode)
#else	/*#ifdef	_LINUX*/
__declspec(dllexport) short	DevDataTranceSetAddress(void *pHandle, short nType, short nMode)
#endif	/*#ifdef	_LINUX*/
{
	short						nRet = 0;
	WORD						i;
	PPANEL_USER_DLL				pudData = NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal = NULL;
	PDEVICE_DATA_TRANCE_INFO	pInfo = NULL;
	PPANEL_DEV_GROUP_INFO_RUN	pGroup = NULL;
	/*ﾗﾝ共通情報取得*/
	pudData = (PPANEL_USER_DLL)pHandle;
	if (NULL == pudData) {
		return(-1);
	}
	pprgGlobal = pudData->getprgGlobal();
	if (NULL == pprgGlobal) {
		return(-2);
	}
	/*登録ｸﾞﾙｰﾌﾟ数分繰り返し*/
	for (i = 0; i < pprgGlobal->getDevDataTranceGroupNum(); i++) {
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ｸﾞﾙｰﾌﾟ情報取得*/
		pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(i);
		if (NULL == pGroup) {
			nRet = -2;
			break;
		}
		/*ﾄﾘｶﾞﾀｲﾌﾟﾁｪｯｸ*/
		if (DEVDATA_TRIGGER_CYCLE != pGroup->nTrigger) {	/*ﾄﾘｶﾞ種別が周期でなければﾓﾆﾀ監視対象*/
			/*実行種別ﾁｪｯｸ*/
			if (DEVDATA_MONITOR_REGIST == nType) {			/*ﾓﾆﾀ登録*/
				IPSSDeviceAdr2Local(pHandle, &pGroup->numrTrigger, &pGroup->addrTrigger, CHECK_BOOL);
			} else if(DEVDATA_MONITOR_INIT == nType){		/*ﾓﾆﾀ情報初期化*/
				if (pGroup->nFirst) {						/*ﾌｧｲﾙからﾛｰﾄﾞしたときのみ*/
					IPSSDeviceAdrCopy2NumDefault(pHandle, &pGroup->numrTrigger, &pGroup->addrTrigger);
				} else {
					IPSSCountLocalDev(pHandle, &pGroup->addrTrigger);
				}
			}
		}
	}
	return(nRet);
}

/**
* DevDataTranceQuitの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送情報の解放 \n
* @param	void *pHandle \n
*				I:ハンドル
* @return	short	0：正常完了 0以外：異常終了 \n
* @see		PNLCloseProjConfirm \n
* @note		2008.12.20	新規作成 \n
*/
#ifdef	_LINUX
short	DevDataTranceQuit(void *pHandle)
#else	/*#ifdef	_LINUX*/
__declspec(dllexport) short	DevDataTranceQuit(void *pHandle)
#endif	/*#ifdef	_LINUX*/
{
	short						nRet = 0;
	WORD						i, j;
	PPANEL_USER_DLL				pudData = NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal = NULL;
	void						*pBuff = NULL;
	/*ﾗﾝ共通情報取得*/
	pudData = (PPANEL_USER_DLL)pHandle;
	if (NULL == pudData) {
		return(-1);
	}
	pprgGlobal = pudData->getprgGlobal();
	if (NULL == pprgGlobal) {
		return(-2);
	}
	/*登録ｸﾞﾙｰﾌﾟ数分繰り返し*/
	for (i = 0; i < pprgGlobal->getDevDataTranceGroupNum(); i++) {
		/****************************/
		/*ｱｲﾃﾑ情報解放				*/
		/****************************/
		if (NULL != pprgGlobal->getDevDataTranceItemData(i)) {
			/*ｸﾞﾙｰﾌﾟに登録されているｱｲﾃﾑ情報解放*/
			if (NULL != pprgGlobal->getDevDataTranceItemInfoBuff(i)) {
				/*登録ｱｲﾃﾑ数分解放*/
				for (j = 0; j < pprgGlobal->getDevDataTranceItemNum(i); j++) {
					pBuff = pprgGlobal->getDevDataTranceItemInfo(i, j);
					if (NULL != pBuff) {
#ifndef	DEVDATATRANCE_NOSTRING
						/*ｱｲﾃﾑｺﾒﾝﾄ解放*/
						if (NULL != ((PPANEL_DEV_GROUP_INFO_RUN)pBuff)->pszComment) {
							free(((PPANEL_DEV_GROUP_INFO_RUN)pBuff)->pszComment);
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
						}
#endif	/*#ifndef	DEVDATATRANCE_NOSTRING*/
						free(pBuff);
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
					}
				}
				/*ｱｲﾃﾑ情報ﾊﾞｯﾌｧ解放*/
				free(pprgGlobal->getDevDataTranceItemInfoBuff(i));
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
			}
			/*ｸﾞﾙｰﾌﾟ毎のｱｲﾃﾑ情報(ﾍｯﾀﾞ含む)ﾊﾞｯﾌｧ解放*/
			free(pprgGlobal->getDevDataTranceItemData(i));
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
		}
		/****************************/
		/*ｸﾞﾙｰﾌﾟ情報解放			*/
		/****************************/
		pBuff = pprgGlobal->getDevDataTranceGroupInfo(i);
		if (NULL != pBuff) {
#ifndef	DEVDATATRANCE_NOSTRING
			/*ｸﾞﾙｰﾌﾟ名称解放*/
			if (NULL != ((PPANEL_DEV_GROUP_INFO_RUN)pBuff)->pszGroupName) {
				free(((PPANEL_DEV_GROUP_INFO_RUN)pBuff)->pszGroupName);
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
			}
#endif	/*#ifndef	DEVDATATRANCE_NOSTRING*/
			free(pBuff);
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
		}
	}
	/*ｱｲﾃﾑ情報保存ﾊﾞｯﾌｧ取得*/
	if (NULL != pprgGlobal->getDevDataTranceItemDataBuff()) {
		free(pprgGlobal->getDevDataTranceItemDataBuff());
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	}
	/*ｱｲﾃﾑ情報保存ﾊﾞｯﾌｧ初期化*/
	pprgGlobal->clearDevDataTranceItemDataBuff();
	/*ｸﾞﾙｰﾌﾟ情報保存ﾊﾞｯﾌｧ取得*/
	if (NULL != pprgGlobal->getDevDataTranceGroupInfoBuff()) {
		free(pprgGlobal->getDevDataTranceGroupInfoBuff());
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	}
	/*ｸﾞﾙｰﾌﾟ情報保存ﾊﾞｯﾌｧ初期化*/
	pprgGlobal->clearDevDataTranceGroupInfoBuff();
	/*ﾃﾞｰﾀ保存ﾊﾞｯﾌｧﾁｪｯｸ*/
	if (NULL != pprgGlobal->getDevDataTranceDataBuff()) {
		free(pprgGlobal->getDevDataTranceDataBuff());
		pprgGlobal->setDevDataTranceDataBuff(NULL);
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	}
#ifdef DEVDATARUN_MEMORY_LEAK
DEVDATARUN_TRACE("DevDataTranceQuit: *** Memory leak check *** ---> Alloc[%d] Free[%d]\n", gDevDataTranceAlloc, gDevDataTranceFree);
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/

	return(nRet);
}

/**
* GetDeviceTriggerConditionの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送実行条件成立/不成立ﾁｪｯｸ(ﾄﾘｶﾞが立上り・立下り) \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	WORD wGroupIndex \n
*				I:ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ
* @return	bool	true：条件成立 false：条件不成立 \n
* @see		DevDataTranceCheck \n
* @note		2008.12.20	新規作成 \n
*/
static	bool	GetCycleTriggerCondition(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex)
{
	SYSTEMTIME					stNow = {0};
	SYSTEMTIME					stBef = {0};
	PPANEL_RUN_WINDOW			pprwGlobal = NULL;
	PPANEL_DEV_GROUP_INFO_RUN	pGroup = NULL;
	/*ﾗﾝ共通情報取得*/
	pprwGlobal = pprgGlobal->getrunwindow();
	if (NULL == pprwGlobal) {
		return(false);
	}
	/*指定ｸﾞﾙｰﾌﾟ情報取得*/
	pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(wGroupIndex);
	if (NULL == pGroup) {
		return(false);
	}
	/*ﾄﾘｶﾞ種別ﾁｪｯｸ*/
	if (DEVDATA_TRIGGER_CYCLE != pGroup->nTrigger) {
		return(false);
	}
#ifdef FILETIME_VERSTION
	FILETIME			ftNow;
	unsigned	__int64	ulCalc;
	/*現在日時取得*/
	GetSystemTime(&stNow);
	SystemTimeToFileTime(&stNow, &ftNow);
	/*前回実行完了日時との差分取得*/
	ulCalc = PNLTimeMinus(&ftNow ,&pGroup->timeExec);
	if ((DWORD)ulCalc > pGroup->dwCycleTime) {
		return(true);
	}
	else {
		return(false);
	}
#else	/*#ifdef FILETIME_VERSTION*/
	LONG	lDiffTime = 0;
	TIMESTAMP nowt;
	/*現在日時取得*/
#ifdef _LINUX
	_os_getime(&nowt.time, &nowt.tick);
#else
	time(&nowt.time);
	GetSystemTime(&stNow);
	nowt.tick = stNow.wMilliseconds;
#endif

	/*前回実行完了日時との差分取得*/
	//========================================================================================
	//  [NSV3 Porting] : Device data transfer time calculation
	//========================================================================================
#ifdef _LINUX		//[NSV3 Porting]: calculate time for Device Data Transfer
	pGroup->timeExec.tick = ( ( pGroup->timeExec.tick & 0x0000ffff ));
	nowt.tick = ( ( nowt.tick & 0x0000ffff ));
#else
	pGroup->timeExec.tick = ( ( pGroup->timeExec.tick & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 );
	nowt.tick = ( ( nowt.tick & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 );
#endif
	lDiffTime = PNLTimeMillisecond(&pGroup->timeExec, &nowt);
	if ( lDiffTime >= (pGroup->dwCycleTime*1000) ) {
#ifdef CHK_TIM
		printf("GetCycleTriggerCondition[G:%d] lDiffTime-lCycleTime= %d\n",wGroupIndex,lDiffTime - pGroup->dwCycleTime*1000);
#endif
		return(true);
	}
	else {
		return(false);
	}
#endif	/*#ifdef FILETIME_VERSTION*/
}

/**
* GetDeviceTriggerConditionの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送実行条件成立/不成立ﾁｪｯｸ(ﾄﾘｶﾞが立上り・立下り) \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	WORD wGroupIndex \n
*				I:ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ
* @return	bool	true：条件成立 false：条件不成立 \n
* @see		DevDataTranceCheck \n
* @note		2008.12.20	新規作成 \n
*/
static	bool	GetDeviceTriggerCondition(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex)
{
	short						nValid = 0;
	bool						bBit = false;
	PPANEL_RUN_WINDOW			pprwGlobal = NULL;
	PPANEL_DEV_GROUP_INFO_RUN	pGroup = NULL;
	/*引数ﾁｪｯｸ*/
	if (NULL == pprgGlobal) {
		return(false);
	}
	/*ｳｨﾝﾄﾞｳ情報取得*/
	pprwGlobal = pprgGlobal->getrunwindow();
	if (NULL == pprwGlobal) {
		return(false);
	}
	/*指定ｸﾞﾙｰﾌﾟ情報取得*/
	pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(wGroupIndex);
	if (NULL == pGroup) {
		return(false);
	}
	/*ﾄﾘｶﾞ種別ﾁｪｯｸ*/
	if ((DEVDATA_TRIGGER_UP != pGroup->nTrigger) && (DEVDATA_TRIGGER_DOWN != pGroup->nTrigger)) {
		return(false);
	}
	/*ﾄﾘｶﾞﾋﾞｯﾄのﾓﾆﾀ値有効／無効ﾌﾗｸﾞ取得しておく*/
	nValid = pGroup->numrTrigger.nValid;
	/*ﾄﾘｶﾞｱﾄﾞﾚｽのﾓﾆﾀ値を更新する*/
	bBit = (bool)PNLSetNumData(&pGroup->addrTrigger, &pGroup->numrTrigger, pprwGlobal, TYPE_NON);
	/*ﾄﾘｶﾞｱﾄﾞﾚｽのﾓﾆﾀ値が変化したかどうか確認する*/
	bBit = bBit && IPSSIsCtrlFlag(&pGroup->numrTrigger, pGroup->nTrigger);
	/*ﾛｰﾄﾞﾌﾗｸﾞOFF*/
	if (pGroup->nFirst) {
		pGroup->nFirst = 0;
	}
	/*ﾁｪｯｸ結果ﾘﾀｰﾝ*/
	if (nValid && bBit) {
		return(true);
	}
	return(false);
}

/**
* IsExecuteConditionの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送実行条件成立/不成立ﾁｪｯｸ \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	WORD wGroupIndex \n
*				I:ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ
* @param	short nTrigger \n
*				I:ﾄﾘｶﾞ種別 0:立上り、1:立下り、2:周期
* @param	short nComplete \n
*				I:転送済みﾌﾗｸﾞ状態 0:未転送 1:転送済み
* @return	bool	true：条件成立 false：条件不成立 \n
* @see		DevDataTranceCheck \n
* @note		2008.12.20	新規作成 \n
*/
static	bool	IsExecuteCondition(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex, short nTrigger, short nComplete)
{
	PPANEL_RUN_WINDOW			pprwGlobal = NULL;
	PPANEL_DEV_GROUP_INFO_RUN	pGroup = NULL;
	/*引数ﾁｪｯｸ*/
	if (NULL == pprgGlobal) {
		return(false);
	}
	/*ｳｨﾝﾄﾞｳ情報取得*/
	pprwGlobal = pprgGlobal->getrunwindow();
	if (NULL == pprwGlobal) {
		return(false);
	}
	/*指定ｸﾞﾙｰﾌﾟ情報取得*/
	pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(wGroupIndex);
	if (NULL == pGroup) {
		return(false);
	}
	/*ﾄﾘｶﾞ種別ﾁｪｯｸ(種別は周期か、そうでないかの2種類のみ)*/
	if (DEVDATA_TRIGGER_CYCLE != nTrigger) {				/*ﾄﾘｶﾞ指定が立上り・立下りの場合*/
		if (DEVDATA_TRIGGER_CYCLE == pGroup->nTrigger) {
			return(false);									/*ﾄﾘｶﾞが周期なら条件不成立*/
		}
	}
	else {													/*ﾄﾘｶﾞ指定が周期の場合*/
		if ((DEVDATA_TRIGGER_UP == pGroup->nTrigger) || (DEVDATA_TRIGGER_DOWN == pGroup->nTrigger)) {
			return(false);
		}
	}
	/*転送完了ﾌﾗｸﾞﾁｪｯｸ*/
	if (pGroup->nTranceComplete != nComplete) {
		return(false);
	}
	/*実行条件ﾁｪｯｸ*/
	if (DEVDATA_TRIGGER_CYCLE != nTrigger) {
		return(GetDeviceTriggerCondition(pprgGlobal, wGroupIndex));		/*立上り・立下り*/
	}
	else {
		return(GetCycleTriggerCondition(pprgGlobal, wGroupIndex));		/*周期*/
	}
}

/**
* SetTranceCompleteSignalの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送完了ﾌﾗｸﾞを設定する \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	short nSignal \n
*				I:設定する転送完了ﾌﾗｸﾞ 0:未転送 1:転送済み
* @return	short	0：正常完了 0以外：異常終了 \n
* @see		DevDataTranceCheck \n
* @note		2008.12.20	新規作成 \n
*/
static	short	SetTranceCompleteSignal(PPANEL_RUN_GLOBAL pprgGlobal, short nSignal)
{
	WORD						i;
	PPANEL_DEV_GROUP_INFO_RUN	pGroup = NULL;
	/*引数ﾁｪｯｸ*/
	if (NULL == pprgGlobal) {
		return(-1);
	}
	/*登録ｸﾞﾙｰﾌﾟ数分繰り返し*/
	for (i = 0; i < pprgGlobal->getDevDataTranceGroupNum(); i++) {
		/*指定ｸﾞﾙｰﾌﾟ情報取得*/
		pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(i);
		if (NULL != pGroup) {
			/*転送完了ﾌﾗｸﾞ設定*/
			pGroup->nTranceComplete = nSignal;
		}
	}
	return(0);
}

/**
* getTranceMaxの説明
* 指定ﾎｽﾄの最大転送要素数を取得する \n
* @param	PADDRESS_NUM paddressV \n
*				I:ｱﾄﾞﾚｽ情報
* @return	int 最大転送要素数 \n
* @see		DevDataTranceCheck \n
* @note		2008.12.24	新規作成 \n
*/
#ifdef	_LINUX
static	int	getTranceMax(PADDRESS_NUM paddressV)
#else	/*#ifdef	_LINUX*/
static	int	getTranceMax(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM paddressV)
#endif	/*#ifdef	_LINUX*/
{
	POMRON_DEVICE	localDev = (POMRON_DEVICE)&paddressV->data.localdevDev;
#ifdef	_LINUX
	ConfigData		cfg;
	if (NULL == cfg.getHostTable()){
		DEVDATARUN_TRACE("getTranceMax: makeHostTable\n");
		cfg.makeHostTable();
	}
	hostRegInfo		hostInfo;
	if (false == cfg.getHostInfo(localDev->wHostID, hostInfo)) {
		DEVDATARUN_TRACE("getTranceMax: Error on getHostInfo\n");
		return(-1);
	}
	return(hostInfo.intTranceMax);
#else	/*#ifdef	_LINUX*/
	PANEL_USER_DLL			pudData;
	HOST_RUN				stHostRun = {0};
	if( localDev->wHostID == 0 ) {
		/// PTメモリは、OMRON.HSTにないため、デフォルトを返す
		return(DEVDATA_DEF_TRANCEMAX);
	} else {
		/*ｴﾘｱﾘｽﾄよりﾃﾞﾊﾞｲｽ情報取得*/
		pudData.setprgGlobal(pprgGlobal);
		if (TRUE == IPSSGetHostRunData(&pudData, localDev->wHostID, &stHostRun)) {
			return(stHostRun.intTranceMax);
		}
		else {
			return(DEVDATA_DEF_TRANCEMAX);
		}
	}
#endif	/*#ifdef	_LINUX*/
}

/**
* getTranceCycleの説明
* 指定ﾎｽﾄの転送ｻｲｸﾙ数を取得する \n
* @param	PADDRESS_NUM paddressV \n
*				I:ｱﾄﾞﾚｽ情報
* @return	int 転送ｻｲｸﾙ数 \n
* @see		DevDataTranceCheck \n
* @note		2008.12.24	新規作成 \n
*/
#ifdef	_LINUX
static	int	getTranceCycle(PADDRESS_NUM paddressV)
#else	/*#ifdef	_LINUX*/
static	int	getTranceCycle(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM paddressV)
#endif	/*#ifdef	_LINUX*/
{
	POMRON_DEVICE	localDev = (POMRON_DEVICE)&paddressV->data.localdevDev;
#ifdef	_LINUX
	ConfigData		cfg;
	if (NULL == cfg.getHostTable()){
		DEVDATARUN_TRACE("getTranceCycle: makeHostTable\n");
		cfg.makeHostTable();
	}
	hostRegInfo		hostInfo;
	if (false == cfg.getHostInfo(localDev->wHostID, hostInfo)) {
		DEVDATARUN_TRACE("getTranceCycle: Error on getHostInfo\n");
		return(-1);
	}
	return(hostInfo.intTranceCycle);
#else	/*#ifdef	_LINUX*/
	PANEL_USER_DLL			pudData;
	HOST_RUN				stHostRun = {0};
	if( localDev->wHostID == 0 ) {
		/// PTメモリは、OMRON.HSTにないため、デフォルトを返す
		return(DEVDATA_DEF_TRANCECYCLE);
	} else {
		/*ｴﾘｱﾘｽﾄよりﾃﾞﾊﾞｲｽ情報取得*/
		pudData.setprgGlobal(pprgGlobal);
		if (TRUE == IPSSGetHostRunData(&pudData, localDev->wHostID, &stHostRun)) {
			return(stHostRun.intTranceCycle);
		}
		else {
			return(DEVDATA_DEF_TRANCECYCLE);
		}
	}
#endif	/*#ifdef	_LINUX*/
}

/**
* getDeviceTypeの説明
* 指定ﾃﾞﾊﾞｲｽの要素型を取得する \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	PADDRESS_NUM pAddr \n
*				I:ﾃﾞﾊﾞｲｽｱﾄﾞﾚｽ
* @return	要素型 0:BIT 1:BYTE 3:WORD 4:DWORD \n
* @see		DevDataTranceCheck \n
* @note		2008.12.24	新規作成 \n
*/
static	WORD	getDeviceType(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddr)
{
	WORD	wRet = DEVDATA_DATA_TYPE_WORD;
	switch(pAddr->nType){
	case TYPE_LOCAL  :
	case TYPE_LOCALL :
		{
			POMRON_DEVICE			pOmDev = (POMRON_DEVICE)&pAddr->data.localdevDev;
			PAREA_LIST_FILE_DATA	pAreaList = NULL;
			PANEL_USER_DLL			pudData;
			/*ｴﾘｱﾘｽﾄよりﾃﾞﾊﾞｲｽ情報取得*/
			pudData.setprgGlobal(pprgGlobal);
			pAreaList = IPSSGetAreaListPosition((void*)&pudData, pOmDev);
			if (NULL != pAreaList) {
#ifdef	_LINUX
				switch (pAreaList->AddrUnit) {
#else	/*#ifdef	_LINUX*/
				switch (pAreaList->wByteLength) {
#endif	/*#ifdef	_LINUX*/
				case UNIT_TYPE_BYTE:
					wRet = DEVDATA_DATA_TYPE_BYTE;
					break;
				case UNIT_TYPE_WORD:
					wRet = DEVDATA_DATA_TYPE_WORD;
					break;
				case UNIT_TYPE_DWORD:
					wRet = DEVDATA_DATA_TYPE_DWORD;
					break;
				}
			}
		}
		break;
	case TYPE_TAGDEVICE:
	case TYPE_TAGDEVICE_BOOL:
	case TYPE_TAGDEVICE_BYTE:
	case TYPE_TAGDEVICE_WORD:
	case TYPE_TAGDEVICE_LONG:
	case TYPE_TAGDEVICE_LONGLONG:
		{
#ifdef	_LINUX
			int		intSize = GetAddressNumDataSize(pAddr->nType);
#else	/*#ifdef	_LINUX*/
			int		intSize = IPSSGetAddressNumDataSize(pAddr->nType);
#endif	/*#ifdef	_LINUX*/
			switch (intSize) {
			case DEVDATA_DATA_SIZE_BYTE:
				wRet = DEVDATA_DATA_TYPE_BYTE;
				break;
			case DEVDATA_DATA_SIZE_WORD:
				wRet = DEVDATA_DATA_TYPE_WORD;
				break;
			case DEVDATA_DATA_SIZE_DWORD:
				wRet = DEVDATA_DATA_TYPE_DWORD;
				break;
			default:
				wRet = DEVDATA_DATA_TYPE_DWORD;
				break;
			}
		}
		break;

	case TYPE_FILE:
	default:
		break;
	}
	return(wRet);
}

/**
* getDeviceSizeの説明
* 指定ﾃﾞﾊﾞｲｽの要素ｻｲｽﾞのﾊﾞｲﾄ数を取得する \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	PADDRESS_NUM pAddr \n
*				I:ﾃﾞﾊﾞｲｽｱﾄﾞﾚｽ
* @return	要素ｻｲｽﾞ(ﾊﾞｲﾄ) \n
* @see		DevDataTranceCheck \n
* @note		2008.12.24	新規作成 \n
*/
static	WORD	getDeviceSize(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddr)
{
	WORD	wRet = DEVDATA_DATA_SIZE_WORD;
	switch(pAddr->nType){
	case TYPE_LOCAL  :
	case TYPE_LOCALL :
		{
			POMRON_DEVICE			pOmDev = (POMRON_DEVICE)&pAddr->data.localdevDev;
			PAREA_LIST_FILE_DATA	pAreaList = NULL;
			PANEL_USER_DLL			pudData;
			/*ｴﾘｱﾘｽﾄよりﾃﾞﾊﾞｲｽ情報取得*/
			pudData.setprgGlobal(pprgGlobal);
			pAreaList = IPSSGetAreaListPosition((void*)&pudData, pOmDev);
			if (NULL != pAreaList) {
#ifdef	_LINUX
				switch (pAreaList->AddrUnit) {
#else	/*#ifdef	_LINUX*/
				switch (pAreaList->wByteLength) {
#endif	/*#ifdef	_LINUX*/
				case UNIT_TYPE_BYTE:
					wRet = DEVDATA_DATA_SIZE_BYTE;
					break;
				case UNIT_TYPE_WORD:
					wRet = DEVDATA_DATA_SIZE_WORD;
					break;
				case UNIT_TYPE_DWORD:
					wRet = DEVDATA_DATA_SIZE_DWORD;
					break;
				}
			}
		}
		break;
	case TYPE_TAGDEVICE:
	case TYPE_TAGDEVICE_BOOL:
	case TYPE_TAGDEVICE_BYTE:
	case TYPE_TAGDEVICE_WORD:
	case TYPE_TAGDEVICE_LONG:
	case TYPE_TAGDEVICE_LONGLONG:
		{
#ifdef	_LINUX
			int		intSize = GetAddressNumDataSize(pAddr->nType);
#else	/*#ifdef	_LINUX*/
			int		intSize = IPSSGetAddressNumDataSize(pAddr->nType);
#endif	/*#ifdef	_LINUX*/
			wRet = (WORD)intSize;
		}
		break;
	case TYPE_FILE:
	default:
		break;
	}
	return(wRet);
}

/**
* getDataTypeSizeの説明
* 指定ﾃﾞｰﾀ型のｻｲｽﾞ(ﾊﾞｲﾄ)を取得する \n
* @param	short nDataType \n
*				I:ﾃﾞｰﾀ型
* @return	ﾃﾞｰﾀｻｲｽﾞ(ﾊﾞｲﾄ数) \n
* @see		DevDataTranceCheck \n
* @note		2008.12.24	新規作成 \n
*/
static	WORD	getDataTypeSize(short nDataType)
{
	WORD	wRet = 0;
	switch (nDataType) {
	case DEVDATA_DATA_TYPE_BYTE:	/*BYTE*/
		wRet = DEVDATA_DATA_SIZE_BYTE;
		break;
	case DEVDATA_DATA_TYPE_BIT:		/*BIT*/
	case DEVDATA_DATA_TYPE_WORD:	/*WORD*/
		wRet = DEVDATA_DATA_SIZE_WORD;
		break;
	case DEVDATA_DATA_TYPE_DWORD:	/*DWORD*/
		wRet = DEVDATA_DATA_SIZE_DWORD;
		break;
	default:
		wRet = DEVDATA_DATA_SIZE_WORD;
		break;
	}
	return(wRet);
}

/**
* CompareDeviceSizeの説明
* ﾃﾞﾊﾞｲｽｻｲｽﾞの比較を行う \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				I:ﾗﾝ共通情報構造体
* @param	PADDRESS_NUM pAddr1 \n
*				I:比較ﾃﾞﾊﾞｲｽ1
* @param	PADDRESS_NUM pAddr2 \n
*				I:比較ﾃﾞﾊﾞｲｽ2
* @return	short	-1：1が2より小 1：1が2より大 0：同じ
* @see		checkDeviceSizeError \n
* @note		2008.12.26	新規作成 \n
*/
static	short	CompareDeviceSize(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddr1, PADDRESS_NUM pAddr2)
{
	WORD	wSize1, wSize2;
	/*ﾃﾞﾊﾞｲｽのｻｲｽﾞ取得*/
	wSize1 = getDeviceSize(pprgGlobal, pAddr1);
	wSize2 = getDeviceSize(pprgGlobal, pAddr2);
	/*比較結果*/
	if (wSize1 < wSize2) {		/*1が2より小*/
		return(-1);
	}
	else if (wSize1 > wSize2) {	/*1が2より大*/
		return(1);
	}
	else {						/*同じ*/
		return(0);
	}
}

/**
* checkDeviceSizeErrorの説明
* 指定ｸﾞﾙｰﾌﾟに登録されている全ｱｲﾃﾑの転送元および転送先のｻｲｽﾞﾁｪｯｸを行う \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	WORD wGroupIndex \n
*				I:ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ
* @return	short	0：ｴﾗｰなし 1以上：ｻｲｽﾞｴﾗｰあり 0未満:異常 \n
* @see		DevDataTranceCheck \n
* @note		2008.12.24	新規作成 \n
*/
static	short	checkDeviceSizeError(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex)
{
	short						nRet = 0;
	WORD						i;
	PPANEL_DEV_ITEM_INFO_RUN	pItem = NULL;
	/*引数ﾁｪｯｸ*/
	if (NULL == pprgGlobal) {
		return(-1);
	}
	/*登録ｱｲﾃﾑ数分繰り返し*/
	for (i = 0; i < pprgGlobal->getDevDataTranceItemNum(wGroupIndex); i++) {
		/*ｱｲﾃﾑ情報取得*/
		pItem = (PPANEL_DEV_ITEM_INFO_RUN)pprgGlobal->getDevDataTranceItemInfo(wGroupIndex, i);
		if (NULL == pItem) {
			return(-2);
		}
		/*ｱﾄﾞﾚｽｻｲｽﾞ比較*/
		if (0 < CompareDeviceSize(pprgGlobal, &pItem->addrTransSrc, &pItem->addrTransDst)) {
			/*ｻｲｽﾞｴﾗｰあり*/
			nRet = 1;
			/*操作ﾛｸﾞにｻｲｽﾞｴﾗｰﾛｸﾞ追加*/
			if (DEVDATA_FLG_ON == pprgGlobal->getDevDataTranceOpelogFlg()) {
				PPANEL_DEV_GROUP_INFO_RUN	pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(wGroupIndex);
				if (NULL != pGroup) {
					// todo 1. [APT15-021]シート上の部品操作ログを区別させるため、Param4追加。本箇所はシート考慮不要のためダミー０で渡す。
					PNLAddDatalog(pprgGlobal, DEVTRANS_LOG_TYPE, pGroup->wGroupID, pItem->wID, IPSS_DEVTRANS_ERROR_DATASIZE, 0, 0);
				}
			}
			break;
		}
	}
	return(nRet);
}

/**
* getTranceElementNumの説明
* 指定ﾃﾞｰﾀ型のWORD単位の要素数を返す \n
* @param	short nDataType \n
	*				I:ﾃﾞｰﾀ型(0：BIT／1：BYTE／3：WORD／4：DWORD)
* @return	long 要素数(WORD換算) \n
* @see		getAllTranceElementNum \n
* @note		2008.12.24	新規作成 \n
*/
static	WORD	getTranceElementNum(short nDataType)
{
	if (DEVDATA_DATA_TYPE_DWORD == nDataType) {
		return(2);
	}
	else {
		return(1);
	}
}

/**
* getAllTranceElementSizeの説明
* 指定ｸﾞﾙｰﾌﾟに登録されている全ｱｲﾃﾑの読出要素数をWORD単位で取得する \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	WORD wGroupIndex \n
*				I:ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ
* @return	long 要素数(WORD換算) \n
* @see		DevDataTranceCheck \n
* @note		2008.12.24	新規作成 \n
*/
static	long	getAllTranceElementSize(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex)
{
	long						lElement = 0;
	WORD						i;
	PPANEL_DEV_ITEM_INFO_RUN	pItem = NULL;
	/*引数ﾁｪｯｸ*/
	if (NULL == pprgGlobal) {
		return(-1);
	}
	/*登録ｱｲﾃﾑ数分繰り返し*/
	for (i = 0; i < pprgGlobal->getDevDataTranceItemNum(wGroupIndex); i++) {
		/*ｱｲﾃﾑ情報取得*/
		pItem = (PPANEL_DEV_ITEM_INFO_RUN)pprgGlobal->getDevDataTranceItemInfo(wGroupIndex, i);
		if (NULL == pItem) {
			return(-2);
		}
		/*要素数取得*/
		lElement += (long)(pItem->wElementNum * getDataTypeSize(pItem->nDataType));
	}
	return(lElement);
}

/**
* ChangeEndianTranceDataの説明
* ｴﾝﾃﾞｨｱﾝ変換実行 \n
* @param	void	*pData \n
*				IO:ﾃﾞｰﾀﾊﾞｯﾌｧ
* @param	short	nDataType \n
*				I:ﾃﾞｰﾀﾀｲﾌﾟ（0：BIT／1：BYTE／3：WORD／4：DWORD）
* @param	WORD	wElementNum \n
*				I:要素数
* @return	short	0：正常終了 0以外:ｴﾗｰ
* @see		ExecDevDataTranceRead \n
* @note		2008.12.24	新規作成 \n
*/
static	short	ChangeEndianTranceData(void *pData, short nDataType, WORD wElementNum)
{
	short		nRet = 0;
	/*引数ﾁｪｯｸ*/
	if (NULL == pData) {
		return(-1);
	}
	/*ﾃﾞｰﾀ型ﾁｪｯｸ*/
	switch (nDataType) {
	case DEVDATA_DATA_TYPE_BIT:		/*BIT*/
	case DEVDATA_DATA_TYPE_BYTE:	/*BYTE*/
		/*変換なし*/
		break;
	case DEVDATA_DATA_TYPE_WORD:	/*WORD*/
		{
			WORD		i, wBuf = 0;
			WORD		*pSrc = (WORD*)pData;
			for (i = 0; i < wElementNum; i++, pSrc++) {
				memcpy(&wBuf, pSrc, sizeof(WORD));
				IPSSChgEndian_16((short *)&wBuf);
			memcpy(pSrc, &wBuf, sizeof(WORD));
			}
		}
		break;
	case DEVDATA_DATA_TYPE_DWORD:	/*DWORD*/
		{
			WORD		i;
			DWORD		dwBuf = 0;
			DWORD		*pSrc = (DWORD*)pData;
			for (i = 0; i < wElementNum; i++, pSrc++) {
				memcpy(&dwBuf, pSrc, sizeof(DWORD));
				IPSSChgEndian_32((long *)&dwBuf);
				//========================================================================================
				//  [NSV3 Porting] : planio 323 resolved
				//========================================================================================
#ifdef _LINUX	//[NSV3 Porting] swap required to have correct values : Planio 323
				IPSSChgEndian_16(&((short*)&dwBuf)[0]);
				IPSSChgEndian_16(&((short*)&dwBuf)[1]);
#endif
				memcpy(pSrc, &dwBuf, sizeof(DWORD));
			}
		}
		break;
	default:
		break;
	}

	return(nRet);
}

/**
* IsExecTranceCycleの説明
* 実行ｻｲｸﾙ判断 \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	PADDRESS_NUM		paddressV \n
*				I:ﾁｪｯｸ対象ﾃﾞﾊﾞｲｽ
* @return	bool	true：実行可能 false：実行不可
* @see		ExecDevDataTranceRead, ExecDevDataTranceWrite \n
* @note		2008.12.26	新規作成 \n
*/
static	bool	IsExecTranceCycle(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM paddressV)
{
	/*実行ｻｲｸﾙｲﾝｸﾘﾒﾝﾄ*/
	pprgGlobal->incDevDataTranceCycleNum();
	/*実行ｻｲｸﾙﾁｪｯｸ*/
#ifdef	_LINUX
	if (getTranceCycle(paddressV) <= (int)(pprgGlobal->getDevDataTranceCycleNum())) {
#else	/*#ifdef	_LINUX*/
	if (getTranceCycle(pprgGlobal, paddressV) <= (int)(pprgGlobal->getDevDataTranceCycleNum())) {
#endif	/*#ifdef	_LINUX*/
		return(true);
	}
	else {
		return(false);
	}
}

/**
* ExecDevDataTranceReadの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送読出実行 \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @return	short	0：読出完了 1：読出継続 0未満:ｴﾗｰ
* @see		ExecuteDevDataTrance \n
* @note		2008.12.24	新規作成 \n
* @todo 1.	2009.02.10 [NSV820]DF1の2ﾜｰﾄﾞｱﾄﾞﾚｽのﾋﾞｯﾄ読込み対応
* @todo 2.	2009.02.13 [NSV820]一括読込時通信リトライ無に仕様変更する
* @todo 3.	2009.02.27 [NSV820]	32bitﾃﾞﾊﾞｲｽの場合、ADDRESS_NUMのnTypeがTYPE_LOCALであるため、
*								実際に転送するｻｲｽﾞが変わる件対応
*/
static	short	ExecDevDataTranceRead(PPANEL_RUN_GLOBAL pprgGlobal)
{
	short						nRet = 0, nrc = 0;
	WORD						wGroupIndex = 0;
	WORD						wItemIndex = 0;
	WORD						wElement = 0;
	WORD						wReadNum = 0;
	WORD						wDevSize = 0;
	WORD						wTypeSize = 0;
	int							intTranceMax = 0;
	long						lPoints = 0, lOffset = 0;
	char						*pTranceData = NULL,
								*pReadData = NULL;
	PPANEL_DEV_ITEM_INFO_RUN	pItem = NULL;
	/*todo 1. DF1の2ﾜｰﾄﾞｱﾄﾞﾚｽのﾋﾞｯﾄ読込み対応*/
	BOOL						bDwordEvenNum = FALSE;		/*DF1で2WORDｱﾄﾞﾚｽで、奇数ｱﾄﾞﾚｽ判定ﾌﾗｸﾞ*/
	int							num = 0, size = 0;
	/*実行ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ取得*/
	wGroupIndex = pprgGlobal->getDevDataTranceExecGroupIndex();
	if (DEVDATA_INIT_INDEX == wGroupIndex) {		/*実行中なし*/
		nRet = -1;
		goto READ_EXIT;
	}
	/*実行ｱｲﾃﾑｲﾝﾃﾞｯｸｽ取得*/
	wItemIndex = pprgGlobal->getDevDataTranceExecItemIndex();
	if (DEVDATA_INIT_INDEX == wItemIndex) {		/*実行中なし*/
		nRet = -2;
		goto READ_EXIT;
	}
	/*ｱｲﾃﾑ情報取得*/
	pItem = (PPANEL_DEV_ITEM_INFO_RUN)pprgGlobal->getDevDataTranceItemInfo(wGroupIndex, wItemIndex);
	if (NULL == pItem) {
		nRet = -3;
		goto READ_EXIT;
	}
	/*実行ｻｲｸﾙﾁｪｯｸ*/
	if (true != IsExecTranceCycle(pprgGlobal, &pItem->addrTransSrc)) {
		/*実行ｻｲｸﾙでないので処理中止(ただし正常終了とする)*/
		nRet = DEVDATA_TRANCE_EXEC;
		goto READ_EXIT;
	}
	/*実行ｻｲｸﾙ初期化*/
	pprgGlobal->setDevDataTranceCycleNum(0);
	/*最大転送要素数取得*/
#ifdef	_LINUX
	intTranceMax = getTranceMax(&pItem->addrTransSrc);
#else	/*#ifdef	_LINUX*/
	intTranceMax = getTranceMax(pprgGlobal, &pItem->addrTransSrc);
#endif	/*#ifdef	_LINUX*/
	/*ﾊﾞｯﾌｧ取得*/
	pTranceData = (char*)pprgGlobal->getDevDataTranceDataBuff();
	if (NULL == pTranceData) {
		nRet = -4;
		goto READ_EXIT;
	}
	/*保存位置取得(AllExecutedはｻｲｽﾞ(ﾊﾞｲﾄ))*/
	pTranceData += pprgGlobal->getDevDataTranceAllExecuted();
	/*読出済み要素数取得*/
	wElement = pprgGlobal->getDevDataTranceExecutedNum();
	/*読出要素数取得*/
	wReadNum = pItem->wElementNum - wElement;
	/*読出要素数ﾁｪｯｸ*/
	if (intTranceMax < (int)wReadNum) {
		/*最大転送要素数より大きい場合は、最大転送要素数分実行する*/
		wReadNum = (WORD)intTranceMax;
	}
	/*実際に読み込む点数と、ｵﾌｾｯﾄ取得*/
	{
		/*ﾃﾞﾌｫﾙﾄ値設定*/
		lPoints = (long)wReadNum;		/*読出点数*/
		lOffset = (long)wElement;		/*読出ｵﾌｾｯﾄ*/
		/*読出ﾃﾞﾊﾞｲｽのｻｲｽﾞ(ﾊﾞｲﾄ数)取得*/
		wDevSize	= getDeviceSize(pprgGlobal, &pItem->addrTransSrc);
		/*転送ﾃﾞｰﾀ型のｻｲｽﾞ(ﾊﾞｲﾄ数)取得*/
		wTypeSize	= getDataTypeSize(pItem->nDataType);
		/*ｻｲｽﾞ比較*/
		if (wDevSize < wTypeSize) {			/*読込元ﾃﾞﾊﾞｲｽｻｲｽﾞ < ﾃﾞｰﾀｻｲｽﾞ*/
			/*実際に読み込む点数取得*/
			lPoints = (long)((wTypeSize / wDevSize) * wReadNum);
			lOffset = (long)((wTypeSize / wDevSize) * wElement);
		}
		else if (wDevSize > wTypeSize) {	/*読込元ﾃﾞﾊﾞｲｽｻｲｽﾞ > ﾃﾞｰﾀｻｲｽﾞ*/
			/*実際に読み込む点数取得*/
			if (0 != (wReadNum % (wDevSize / wTypeSize))) {
				lPoints = (long)(wReadNum / (wDevSize / wTypeSize)) + 1;
			}
			else {
				lPoints = (long)(wReadNum / (wDevSize / wTypeSize));
			}
			if (0 != (wElement % (wDevSize / wTypeSize))) {
				lOffset = (long)(wElement / (wDevSize / wTypeSize)) + 1;
			}
			else {
				lOffset = (long)(wElement / (wDevSize / wTypeSize));
			}
		}
	}
#ifdef _LINUX
	/*todo 1. DF1の2ﾜｰﾄﾞｱﾄﾞﾚｽのﾋﾞｯﾄ読込み対応*/
	{
		/*2ﾜｰﾄﾞｱﾄﾞﾚｽかつﾋﾞｯﾄ指定の場合かﾁｪｯｸ*/
		PANEL_USER_DLL			pudData;
		pudData.setprgGlobal(pprgGlobal);
		if (IPSSGetDF1DwordBit(&pudData, &pItem->addrTransSrc) == TYPE_EVEN_NUMBER) {
			bDwordEvenNum = TRUE;
			/*奇数となるｱﾄﾞﾚｽを指定できるのはﾋﾞｯﾄ指定のみなので、1WORD手前から読めるようにする*/
			lPoints += 16;
		}
	}
#endif
	/*読込ﾜｰｸﾊﾞｯﾌｧ取得*/
	/*todo 2. 32bitﾃﾞﾊﾞｲｽの場合にADDRESS_NUMのnTypeがTYPA_LOCALのため、実際に転送されるｻｲｽﾞが変わる件対応*/
	if (DEVDATA_DATA_SIZE_DWORD == wDevSize) {
		num = lPoints * 2;
	} else {
		num = lPoints;
	}
	size = wDevSize%2?wDevSize*2:wDevSize;
	pReadData = (char*)calloc(num, size);
	if (NULL == pReadData) {
		nRet = DEVDATA_ERROR_GETMEMORY;
		goto READ_EXIT;
	}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	/*転送実行*/
	{
		PANEL_USER_DLL			pudData;
		pudData.setprgGlobal(pprgGlobal);
#ifdef CHK_TIM
		{
			time_t			tTime;
			u_int32			tTick;
			_os_getime( &tTime, &tTick );
			printf("IPSSGetMemData(S) [G:%d,I:%d] [%ld.%03ld]\n",wGroupIndex,wItemIndex,tTime % 100000, tTick&0x0000FFFF );
		}
#endif
#ifdef _LINUX
		PNLStopMonitorControl(&pudData, (MONITOR_MASK | SBSW_MASK));
		/// todo 2. 一括読込時通信リトライなし要求とする
		nrc = IPSSGetMemData(&pudData, &pItem->addrTransSrc, pReadData, num, lOffset, CHECK_BYTE_CHANNEL, true);
		PNLStartMonitorControl(&pudData, (MONITOR_MASK | SBSW_MASK));
#else
		nrc = IPSSGetMemData(&pudData, &pItem->addrTransSrc, pReadData, num, lOffset, CHECK_BYTE_CHANNEL);
#endif	/*#ifdef _LINUX*/
	}
#ifdef CHK_TIM
		{
			time_t			tTime;
			u_int32			tTick;
			_os_getime( &tTime, &tTick );
			printf("IPSSGetMemData(E) [G:%d,I:%d] [%ld.%03ld] nrc=%d\n",wGroupIndex,wItemIndex,tTime % 100000, tTick&0x0000FFFF,nrc );
		}
#endif
	if (0 > nrc) {			/*通信ｴﾗｰﾁｪｯｸ*/
		/*通信ｴﾗｰ*/
		nRet = DEVDATA_ERROR_COMM;
		/*操作ﾛｸﾞに読込ｴﾗｰﾛｸﾞ追加*/
		if (DEVDATA_FLG_ON == pprgGlobal->getDevDataTranceOpelogFlg()) {
			PPANEL_DEV_GROUP_INFO_RUN	pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(wGroupIndex);
			if (NULL != pGroup) {
				// todo 1. [APT15-021]シート上の部品操作ログを区別させるため、Param4追加。本箇所はシート考慮不要のためダミー０で渡す。
				PNLAddDatalog(pprgGlobal, DEVTRANS_LOG_TYPE, pGroup->wGroupID, pItem->wID, IPSS_DEVTRANS_ERROR_COMMREAD, 0, 0);
			}
		}
		goto READ_EXIT;
	}
	/*todo 1. DF1の2ﾜｰﾄﾞｱﾄﾞﾚｽのﾋﾞｯﾄ読込み対応*/
	if (bDwordEvenNum) {
		bDwordEvenNum = FALSE;
		WORD* pwVal = (WORD*)pReadData;
		memmove(&pwVal[0], &pwVal[16], sizeof(WORD) * (lPoints - 16));
		lPoints -= 16;
	}
	/*読込ﾊﾞｯﾌｧからﾃﾞｰﾀﾊﾞｯﾌｧにｺﾋﾟｰ*/
#ifdef _LINUX
	if ( wTypeSize == DEVDATA_DATA_SIZE_BYTE ) {
		/// BYTEデータの場合、WORD単位で変換しておかないと、コピー時にデータが消失してしまう
		/// 例）1WORDデータ 4567 -> 6745 -> 67のみ１バイトコピーすることになる
		WORD		wBuf = 0;
		WORD		*pSrc = (WORD*)pReadData;
		WORD		*pDst = (WORD*)pReadData;
		for (int i = 0; i < (wTypeSize * wReadNum); i+=sizeof(WORD), pSrc++,pDst++) {
			memcpy(&wBuf, pSrc, sizeof(WORD));
			IPSSChgEndian16((short *)&wBuf);
			memcpy(pDst, &wBuf, sizeof(WORD));
		}
	}
#endif	/*#ifdef _LINUX*/
	memcpy(pTranceData, pReadData, (wTypeSize * wReadNum));
	/*ｴﾝﾃﾞｨｱﾝ変換ﾁｪｯｸ*/
	if (0 != pItem->wEndian) {
		ChangeEndianTranceData((void*)pTranceData, pItem->nDataType, wReadNum);
	}
	/*読出済要素数更新*/
	pprgGlobal->addDevDataTranceExecutedNum(wReadNum);						/*ﾃﾞﾊﾞｲｽ型単位の要素数*/
	pprgGlobal->addDevDataTranceAllExecuted(wReadNum * (long)wTypeSize);	/*読み出したﾃﾞｰﾀのｻｲｽﾞ(ﾊﾞｲﾄ数)*/
	/*読出完了ﾁｪｯｸ*/
	if (pItem->wElementNum <= pprgGlobal->getDevDataTranceExecutedNum()) {
		/*読出完了*/
		nRet = DEVDATA_TRANCE_END;
		/*ｱｲﾃﾑ用読出済み要素数ｸﾘｱ*/
		pprgGlobal->setDevDataTranceExecutedNum(0);
		/*読出済みｲﾝﾃﾞｯｸｽｲﾝｸﾘﾒﾝﾄ*/
		pprgGlobal->incDevDataTranceExecItemIndex();
	}
	else {
		/*読出継続*/
		nRet = DEVDATA_TRANCE_EXEC;
	}

READ_EXIT:;
	/*読込ﾃﾞｰﾀﾊﾞｯﾌｧ解放*/
	if (NULL != pReadData) {
		free(pReadData);
		pReadData = NULL;
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	}
	return(nRet);
}

/**
* WriteDeviceDataの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送で書込み先のﾃﾞﾊﾞｲｽに合わせた書込みを行う \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	PPANEL_DEV_ITEM_INFO_RUN pItem \n
*				I:ｱｲﾃﾑ情報
* @param	WORD wElement \n
*				I:書込み済み要素数
* @param	WORD wWriteNum \n
*				I:書込み要素数
* @param	void *pTranceSrc \n
*				I:転送元ﾃﾞｰﾀ
* @return	short	0：正常終了 0未満：ｴﾗｰ
* @see		ExecDevDataTranceWrite \n
* @note		2008.12.24	新規作成 \n
* @todo 1.	2009.02.13 [NSV820]一括読込時通信リトライ無に仕様変更する
* @todo 2.	2009.02.27 [NSV820]	32bitﾃﾞﾊﾞｲｽの場合、ADDRESS_NUMのnTypeがTYPE_LOCALであるため、
*								実際に転送するｻｲｽﾞが変わる件対応
*/
static	short	WriteDeviceData(
								PPANEL_RUN_GLOBAL			pprgGlobal,
								PPANEL_DEV_ITEM_INFO_RUN	pItem,
								WORD						wElement,
								WORD						wWriteNum,
								void						*pTranceSrc
								)
{
	char		*pDataDst = NULL,
				*pDstWrk = NULL;
	char		*pDataSrc = NULL;
	WORD		wSrcSize = 0, wDstSize = 0;
	short		nRet = 0, nrc = 0;
	long		lPoints = 0, lOffset = 0;
	/*書込ﾃﾞﾊﾞｲｽのｻｲｽﾞ(ﾊﾞｲﾄ数)取得*/
	WORD	wDevSize	= getDeviceSize(pprgGlobal, &pItem->addrTransDst);
	/*転送ﾃﾞｰﾀ型のｻｲｽﾞ(ﾊﾞｲﾄ数)取得*/
	WORD	wTypeSize	= getDataTypeSize(pItem->nDataType);
	int		num = 0, size = 0;
	/*実際に書き込む点数取得*/
	if (wDevSize < wTypeSize) {			/*書込先ﾃﾞﾊﾞｲｽｻｲｽﾞ < ﾃﾞｰﾀｻｲｽﾞ*/
		lPoints = (long)((wTypeSize / wDevSize) * wWriteNum);
		lOffset = (long)((wTypeSize / wDevSize) * wElement);
#ifdef	DEVDATATRANCE_MEMCOPY
		wSrcSize = wTypeSize;
		wDstSize = wDevSize;
#else	/*#ifdef	DEVDATATRANCE_MEMCOPY*/
		wSrcSize = wTypeSize;
		wDstSize = wTypeSize;
#endif	/*#ifdef	DEVDATATRANCE_MEMCOPY*/
	}
	else if (wDevSize > wTypeSize) {	/*書込先ﾃﾞﾊﾞｲｽｻｲｽﾞ > ﾃﾞｰﾀｻｲｽﾞ*/
#ifdef	DEVDATATRANCE_MEMCOPY
		if (0 != (wWriteNum % (wDevSize / wTypeSize))) {
			lPoints = (long)(wWriteNum / (wDevSize / wTypeSize)) + 1;		/*書込点数*/
		}
		else {
			lPoints = (long)(wWriteNum / (wDevSize / wTypeSize));			/*書込点数*/
		}
		if (0 != (wElement % (wDevSize / wTypeSize))) {
			lOffset = (long)(wElement / (wDevSize / wTypeSize)) + 1;		/*書込ｵﾌｾｯﾄ*/
		}
		else {
			lOffset = (long)(wElement / (wDevSize / wTypeSize));			/*書込ｵﾌｾｯﾄ*/
		}

		wSrcSize = wTypeSize;
		wDstSize = wDevSize;
#else	/*#ifdef	DEVDATATRANCE_MEMCOPY*/
		/*読込元ﾃﾞﾊﾞｲｽのｻｲｽﾞ(ﾊﾞｲﾄ数)取得*/
		WORD	wSrcDevSize = getDeviceSize(pprgGlobal, &pItem->addrTransSrc);
		if (wSrcDevSize > wTypeSize) {
			lPoints = (long)(wWriteNum / (wDevSize / wTypeSize));		/*書込点数*/
			lOffset = (long)(wElement / (wDevSize / wTypeSize));		/*書込ｵﾌｾｯﾄ*/
			wSrcSize = wTypeSize;
			wDstSize = wTypeSize;
		}
		else {
			lPoints = (long)wWriteNum;		/*書込点数*/
			lOffset = (long)wElement;		/*書込ｵﾌｾｯﾄ*/
			wSrcSize = wTypeSize;
			wDstSize = wDevSize;
		}
#endif	/*#ifdef	DEVDATATRANCE_MEMCOPY*/
	}
	else {
		lPoints = (long)wWriteNum;		/*書込点数*/
		lOffset = (long)wElement;		/*書込ｵﾌｾｯﾄ*/
		wSrcSize = wTypeSize;
		wDstSize = wDevSize;
	}
	/*書込先ﾃﾞﾊﾞｲｽのﾃﾞｰﾀ型に合わせた書込用ﾊﾞｯﾌｧ取得*/
	/*todo 1. 32bitﾃﾞﾊﾞｲｽの場合にADDRESS_NUMのnTypeがTYPA_LOCALのため、実際に転送されるｻｲｽﾞが変わる件対応*/
	if (DEVDATA_DATA_SIZE_DWORD == wDevSize) {
		num = lPoints * 2;
	} else {
		num = lPoints;
	}
	size = wDevSize%2?wDevSize*2:wDevSize;
	pDataDst = (char*)calloc(num, size);
	if (NULL == pDataDst) {
		nRet = DEVDATA_ERROR_GETMEMORY;
		goto WRITEDEVICEDATA_EXIT;
	}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	/*書込用ﾃﾞｰﾀ作成*/
#ifdef	DEVDATATRANCE_MEMCOPY
	pDataSrc = (char*)pTranceSrc;
	memcpy(pDataDst, pDataSrc, (wTypeSize * wWriteNum));
#ifdef _LINUX
	if ( wTypeSize == DEVDATA_DATA_SIZE_BYTE ) {
		/// BYTEデータの場合、WORD単位で書込みを行うため、NSはビックエンデァインなので値が逆になる
		/// 例）6700 -> 0067にする必要がある
		WORD		wBuf = 0;
		WORD		*pSrc = (WORD*)pDataDst;
		WORD		*pDst = (WORD*)pDataDst;
		for (int i = 0; i < (wTypeSize * wWriteNum); i+=sizeof(WORD), pSrc++,pDst++) {
			memcpy(&wBuf, pSrc, sizeof(WORD));
			IPSSChgEndian16((short *)&wBuf);
			memcpy(pDst, &wBuf, sizeof(WORD));
		}
	}
#endif	/*#ifdef _LINUX*/
#else	/*#ifdef	DEVDATATRANCE_MEMCOPY*/
	pDstWrk = pDataDst;
	for (i = 0; i < wWriteNum; i++) {
		/*読込ﾃﾞｰﾀ→書込ﾃﾞｰﾀﾊﾞｯﾌｧにｺﾋﾟｰ*/
		memcpy(pDstWrk, pDataSrc, wTypeSize);
		pDstWrk += wDstSize;
		pDataSrc += wSrcSize;
	}
#endif	/*#ifdef	DEVDATATRANCE_MEMCOPY*/
	/*転送実行*/
	{
		PANEL_USER_DLL			pudData;
		pudData.setprgGlobal(pprgGlobal);
#ifdef CHK_TIM
		{
			time_t			tTime;
			u_int32			tTick;
			_os_getime( &tTime, &tTick );
			printf("IPSSSetMemData(S) [G:%d,I:%d] [%ld.%03ld]\n",pprgGlobal->getDevDataTranceExecGroupIndex(),pprgGlobal->getDevDataTranceExecItemIndex(),tTime % 100000, tTick&0x0000FFFF );
		}
#endif
#ifdef _LINUX
		PNLStopMonitorControl(&pudData, (MONITOR_MASK | SBSW_MASK));
		/// @todo 1.一括書込時通信リトライ無要求をセットする
		nrc = IPSSSetMemData(&pudData, &pItem->addrTransDst, pDataDst, num, lOffset, CHECK_BYTE_CHANNEL, true);
		PNLStartMonitorControl(&pudData, (MONITOR_MASK | SBSW_MASK));
#else
		nrc = IPSSSetMemData(&pudData, &pItem->addrTransDst, pDataDst, num, lOffset, CHECK_BYTE_CHANNEL);
#endif	/*#ifdef _LINUX*/
#ifdef CHK_TIM
		{
			time_t			tTime;
			u_int32			tTick;
			_os_getime( &tTime, &tTick );
			printf("IPSSSetMemData(E) [G:%d,I:%d] [%ld.%03ld] nrc=%d\n",pprgGlobal->getDevDataTranceExecGroupIndex(),pprgGlobal->getDevDataTranceExecItemIndex(),tTime % 100000, tTick&0x0000FFFF, nrc );
		}
#endif
	}
	if (0 > nrc) {			/*通信ｴﾗｰﾁｪｯｸ*/
		/*通信ｴﾗｰ*/
		nRet = DEVDATA_ERROR_COMM;
		goto WRITEDEVICEDATA_EXIT;
	}
WRITEDEVICEDATA_EXIT:;
	/*書込ﾃﾞｰﾀﾊﾞｯﾌｧ解放*/
	if (NULL != pDataDst) {
		free(pDataDst);
		pDataDst = NULL;
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
	}
	return(nRet);
}

/**
* ExecDevDataTranceWriteの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送書込実行 \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @return	short	0：書込完了 1：書込継続 0未満:ｴﾗｰ
* @see		ExecuteDevDataTrance \n
* @note		2008.12.24	新規作成 \n
*/
static	short	ExecDevDataTranceWrite(PPANEL_RUN_GLOBAL pprgGlobal)
{
	short						nRet = 0, nrc = 0;
	WORD						wGroupIndex = 0;
	WORD						wItemIndex = 0;
	WORD						wElement = 0;
	WORD						wWriteNum = 0;
	int							intTranceMax = 0;
	char						*pTranceData = NULL;
	PPANEL_DEV_ITEM_INFO_RUN	pItem = NULL;
	/*実行ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ取得*/
	wGroupIndex = pprgGlobal->getDevDataTranceExecGroupIndex();
	if (DEVDATA_INIT_INDEX == wGroupIndex) {		/*実行中なし*/
		nRet = -1;
		goto WRITE_EXIT;
	}
	/*実行ｱｲﾃﾑｲﾝﾃﾞｯｸｽ取得*/
	wItemIndex = pprgGlobal->getDevDataTranceExecItemIndex();
	if (DEVDATA_INIT_INDEX == wItemIndex) {		/*実行中なし*/
		nRet = -2;
		goto WRITE_EXIT;
	}
	/*ｱｲﾃﾑ情報取得*/
	pItem = (PPANEL_DEV_ITEM_INFO_RUN)pprgGlobal->getDevDataTranceItemInfo(wGroupIndex, wItemIndex);
	if (NULL == pItem) {
		nRet = -3;
		goto WRITE_EXIT;
	}
	/*実行ｻｲｸﾙﾁｪｯｸ*/
	if (true != IsExecTranceCycle(pprgGlobal, &pItem->addrTransDst)) {
		/*実行ｻｲｸﾙでないので処理中止(ただし正常終了とする)*/
		nRet = DEVDATA_TRANCE_EXEC;
		goto WRITE_EXIT;
	}
	/*実行ｻｲｸﾙ初期化*/
	pprgGlobal->setDevDataTranceCycleNum(0);
	/*ﾊﾞｯﾌｧ取得*/
	pTranceData = (char*)pprgGlobal->getDevDataTranceDataBuff();
	if (NULL == pTranceData) {
		nRet = -4;
		goto WRITE_EXIT;
	}
	/*保存位置取得(AllExecutedはｻｲｽﾞ(ﾊﾞｲﾄ))*/
	pTranceData += pprgGlobal->getDevDataTranceAllExecuted();
	/*書込済み要素数取得*/
	wElement = pprgGlobal->getDevDataTranceExecutedNum();
	/*書込要素数取得*/
	wWriteNum = pItem->wElementNum - wElement;
	/*最大転送要素数取得*/
#ifdef	_LINUX
	intTranceMax = getTranceMax(&pItem->addrTransDst);
#else	/*#ifdef	_LINUX*/
	intTranceMax = getTranceMax(pprgGlobal, &pItem->addrTransDst);
#endif	/*#ifdef	_LINUX*/
	/*書込要素数ﾁｪｯｸ*/
	if (intTranceMax < (int)wWriteNum) {
		/*最大転送要素数より大きい場合は、最大転送要素数分実行する*/
		wWriteNum = (WORD)intTranceMax;
	}
	/*転送実行*/
	nrc = WriteDeviceData(
							pprgGlobal,
							pItem,
							wElement,
							wWriteNum,
							(void*)pTranceData
							);
	if (0 != nrc) {
		/*ｴﾗｰｺｰﾄﾞﾁｪｯｸ*/
		if (DEVDATA_ERROR_COMM == nrc) {
			/*ｴﾗｰが通信ｴﾗｰなら操作ﾛｸﾞに書込みｴﾗｰﾛｸﾞ追加*/
			if (DEVDATA_FLG_ON == pprgGlobal->getDevDataTranceOpelogFlg()) {
				PPANEL_DEV_GROUP_INFO_RUN	pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(wGroupIndex);
				if (NULL != pGroup) {
					// todo 1. [APT15-021]シート上の部品操作ログを区別させるため、Param4追加。本箇所はシート考慮不要のためダミー０で渡す。
					PNLAddDatalog(pprgGlobal, DEVTRANS_LOG_TYPE, pGroup->wGroupID, pItem->wID, IPSS_DEVTRANS_ERROR_COMMWRITE, 0, 0);
				}
			}
		}
		nRet = nrc;
		goto WRITE_EXIT;
	}
	/*書込済要素数更新*/
	pprgGlobal->addDevDataTranceExecutedNum(wWriteNum);										/*ﾃﾞﾊﾞｲｽ型単位の要素数*/
	pprgGlobal->addDevDataTranceAllExecuted(wWriteNum * getDataTypeSize(pItem->nDataType));	/*書き込んだﾃﾞｰﾀのｻｲｽﾞ(ﾊﾞｲﾄ数)*/
	/*ｱｲﾃﾑ書込完了ﾁｪｯｸ*/
	if (pItem->wElementNum <= pprgGlobal->getDevDataTranceExecutedNum()) {
		/*ｱｲﾃﾑ書込完了*/
		nRet = DEVDATA_TRANCE_END;
		/*ｱｲﾃﾑ用書込済み要素数ｸﾘｱ*/
		pprgGlobal->setDevDataTranceExecutedNum(0);
		/*書込済みｲﾝﾃﾞｯｸｽｲﾝｸﾘﾒﾝﾄ*/
		pprgGlobal->incDevDataTranceExecItemIndex();
	}
	else {
		/*書込継続*/
		nRet = DEVDATA_TRANCE_EXEC;
	}

WRITE_EXIT:;
	return(nRet);
}

/**
* ExecuteDevDataTranceの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送実行 \n
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*				IO:ﾗﾝ共通情報構造体
* @param	WORD wGroupIndex \n
*				I:ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ
* @return	short	0：転送完了 1：転送中 -100：ﾃﾞﾊﾞｲｽｻｲｽﾞｴﾗｰ -101：通信ｴﾗｰ 他ﾏｲﾅｽ値:異常 \n
* @see		DevDataTranceCheck \n
* @note		2008.12.24	新規作成 \n
*/
static	short	ExecuteDevDataTrance(PPANEL_RUN_GLOBAL pprgGlobal, WORD wGroupIndex)
{
	short						nRet = 0, nrc = 0;
	void						*pTrance = NULL;
	int							intTranceMax = 0;
	int							intTranceCycle = 0;
	WORD						wItemIndex = DEVDATA_INIT_INDEX;
	WORD						wRWStatus = DEVDATA_RW_INIT;
	/*引数ﾁｪｯｸ*/
	if (NULL == pprgGlobal) {
		nRet = -1;
		goto EXEC_EXIT;
	}
	/*実行中ｱｲﾃﾑ取得*/
	wItemIndex = pprgGlobal->getDevDataTranceExecItemIndex();
	/*実行中ｱｲﾃﾑﾁｪｯｸ*/
	if (DEVDATA_INIT_INDEX == wItemIndex) {		/*実行中なし*/
#ifndef DEVDATATRANCE_NO_SIZECHECK
		/*ｻｲｽﾞｴﾗｰﾁｪｯｸ*/
		nrc = checkDeviceSizeError(pprgGlobal, wGroupIndex);
		if (0 != nrc) {
			/*ｻｲｽﾞｴﾗｰ*/
			nRet = DEVDATA_ERROR_DEVSIZE;
			goto EXEC_EXIT;
		}
#endif	/*#ifndef DEVDATATRANCE_NO_SIZECHECK*/
		/*最初の実行なので、各変数初期化*/
		wItemIndex = 0;
		pprgGlobal->setDevDataTranceExecItemIndex(0);
		wRWStatus = DEVDATA_RW_READ;
		pprgGlobal->setDevDataTranceReadWrite(DEVDATA_RW_READ);
#ifdef DEVDATARUN_DEBUG_PRINT
#ifdef	_LINUX
_os_getime(&timeOnTimer[0], &tickOnTimer[0]);
#else	/*#ifdef	_LINUX*/
GetLocalTime(&timeOnTimer[0]);
#endif	/*#ifdef	_LINUX*/
#endif	/*#ifdef DEVDATARUN_DEBUG_PRINT*/
	}
	else {												/*実行中あり*/
		/*実行中のｱｲﾃﾑがある場合、実行状況取得*/
		wRWStatus = pprgGlobal->getDevDataTranceReadWrite();
	}
	/*ﾃﾞｰﾀ保存ﾊﾞｯﾌｧﾁｪｯｸ*/
	pTrance = pprgGlobal->getDevDataTranceDataBuff();
	if (NULL == pTrance) {
		/*ｸﾞﾙｰﾌﾟ全体の読出・書込ｻｲｽﾞ(ﾊﾞｲﾄ単位)取得*/
		long	lElementSize = getAllTranceElementSize(pprgGlobal, wGroupIndex);
		/*ﾃﾞｰﾀ保存用ﾊﾞｯﾌｧ取得*/
		pTrance = (void*)calloc(lElementSize, sizeof(char));
		if (NULL == pTrance) {
			nRet = -4;
			goto EXEC_EXIT;
		}
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceAlloc++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
		/*ﾊﾞｯﾌｧﾎﾟｲﾝﾀ保存*/
		pprgGlobal->setDevDataTranceDataBuff(pTrance);
	}
	/*転送実行*/
	if (DEVDATA_RW_READ == wRWStatus) {
		/*読出実行*/
		nrc = ExecDevDataTranceRead(pprgGlobal);
		if (0 <= nrc) {
			/*転送完了ﾁｪｯｸ*/
			if (DEVDATA_TRANCE_END == nrc) {
				if (pprgGlobal->getDevDataTranceItemNum(wGroupIndex) <= pprgGlobal->getDevDataTranceExecItemIndex()) {
					/*全ｱｲﾃﾑの読込が完了しているので、書込に変更*/
					pprgGlobal->setDevDataTranceExecutedNum(0);
					pprgGlobal->setDevDataTranceAllExecuted(0);
					pprgGlobal->setDevDataTranceExecItemIndex(0);
					pprgGlobal->setDevDataTranceReadWrite(DEVDATA_RW_WRITE);
				}
				else {
					/*1ｱｲﾃﾑのみの完了なので、ｱｲﾃﾑ用の転送済み要素数ｸﾘｱ*/
					pprgGlobal->setDevDataTranceExecutedNum(0);
				}
			}
			nRet = DEVDATA_TRANCE_EXEC;
		}
		else {
			nRet = -5;
			goto EXEC_EXIT;
		}
	}
	else {
		/*書込実行*/
		nrc = ExecDevDataTranceWrite(pprgGlobal);
		if (0 <= nrc) {
			/*転送完了ﾁｪｯｸ*/
			if (DEVDATA_TRANCE_END == nrc) {
				if (pprgGlobal->getDevDataTranceItemNum(wGroupIndex) <= pprgGlobal->getDevDataTranceExecItemIndex()) {
					/*全ｱｲﾃﾑの書込が完了*/
					pprgGlobal->setDevDataTranceExecutedNum(0);
					pprgGlobal->setDevDataTranceAllExecuted(0);
					pprgGlobal->setDevDataTranceExecItemIndex(DEVDATA_INIT_INDEX);
					pprgGlobal->setDevDataTranceReadWrite(DEVDATA_RW_INIT);
					nRet = DEVDATA_TRANCE_END;
				}
				else {
					/*1ｱｲﾃﾑのみの完了なので、ｱｲﾃﾑ用の転送済み要素数ｸﾘｱ*/
					pprgGlobal->setDevDataTranceExecutedNum(0);
					nRet = DEVDATA_TRANCE_EXEC;
				}
			}
			else {
				nRet = DEVDATA_TRANCE_EXEC;
			}
		}
		else {
			nRet = -6;
			goto EXEC_EXIT;
		}
	}


EXEC_EXIT:;

	return(nRet);
}

/**
* WriteDevDataTranceSignalの説明
* 転送中、異常通知の各信号を書き込む \n
* @param	void *pHandle \n
*				I:ハンドル
* @param	WORD wGroupIndex \n
*				I:ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ
* @param	WORD wKind \n
*				I:書き込む信号種別 0:運転中信号通知 1:ｴﾗｰ信号通知
* @param	short nOnOff \n
*				I:書き込む信号 0:OFF 1:ON
* @return	short	0：正常完了 0以外：異常終了 \n
* @see		DevDataTranceCheck \n
* @note		2008.12.20	新規作成 \n
* @todo 1.	2009.02.13 [NSV820]一括読込時通信リトライ無に仕様変更する
*/
static	short	WriteDevDataTranceSignal(void *pHandle, WORD wGroupIndex, WORD wKind, short nOnOff)
{
	short						nRet = 0;
	WORD						wVal = (WORD)nOnOff;
	PADDRESS_NUM				pAddr = NULL;
	PPANEL_USER_DLL				pudData = NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal = NULL;
	PPANEL_DEV_GROUP_INFO_RUN	pGroup = NULL;
	/*ﾗﾝ共通情報取得*/
	pudData = (PPANEL_USER_DLL)pHandle;
	if (NULL == pudData) {
		return(-1);
	}
	pprgGlobal = pudData->getprgGlobal();
	if (NULL == pprgGlobal) {
		return(-2);
	}
	/*指定ｲﾝﾃﾞｯｸｽのｸﾞﾙｰﾌﾟ情報取得*/
	pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(wGroupIndex);
	if (NULL == pGroup) {
		return(-3);
	}
	/*信号種別から参照先取得*/
	switch (wKind) {
	case DEVDATA_SIGNAL_RUNNING:		/*運転中信号通知ﾌﾗｸﾞ*/
		pAddr = &pGroup->addrRunningSingnal;
		break;
	case DEVDATA_SIGNAL_ERROR:			/*ｴﾗｰ信号通知ﾌﾗｸﾞ*/
		pAddr = &pGroup->addrErrorSingnal;
		break;
	default:
		return(-4);
		break;
	}
	/*信号書込*/
#ifdef _LINUX
	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStopMonitorControl(pHandle, (MONITOR_MASK | SBSW_MASK));
	/*転送中ﾌﾗｸﾞOFF書込*/
	/// @todo 1.一括書込時通信リトライ無要求をセットする
	IPSSSetMemData(pHandle, pAddr, &wVal, 1, 0, CHECK_BOOL, true);
	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStartMonitorControl(pHandle, (MONITOR_MASK | SBSW_MASK));
#else
	/*転送中ﾌﾗｸﾞOFF書込*/
	IPSSSetMemData(pHandle, pAddr, &wVal, 1, 0, CHECK_BOOL);
#endif	/*#ifdef _LINUX*/

	return(nRet);
}
/**
* DevDataTranceCheckの説明
* ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送監視、実行 \n
* @param	void *pHandle \n
*				I:ハンドル
* @return	short	0：正常完了 0以外：異常終了 \n
* @see		PNLUserTimerProc \n
*
* @todo 1. [イビデン不具合対応] 通信エラー時周期ごとの通信発行にならない件を修正
* @note		2008.12.20	新規作成 \n
*/
#ifdef	_LINUX
void	DevDataTranceCheck(void *pHandle)
#else	/*#ifdef	_LINUX*/
__declspec(dllexport) void	DevDataTranceCheck(void *pHandle)
#endif	/*#ifdef	_LINUX*/
{
	short						nrc = 0;
	WORD						i, j;
	WORD						wGroupIndex = DEVDATA_INIT_INDEX;
	PPANEL_USER_DLL				pudData = NULL;
	PPANEL_RUN_GLOBAL			pprgGlobal = NULL;
	PPANEL_RUN_WINDOW			pprwGlobal = NULL;
	PPANEL_DEV_GROUP_INFO_RUN	pGroup = NULL;

	short						nExecCond[][2] =			/*実行条件成立ﾁｪｯｸ条件*/
												{
													{DEVDATA_TRIGGER_UP,	DEVDATA_FLG_OFF},	/*ﾄﾘｶﾞ種別:立上り・立下り、完了ﾌﾗｸﾞ:OFF*/
													{DEVDATA_TRIGGER_UP,	DEVDATA_FLG_ON},	/*ﾄﾘｶﾞ種別:立上り・立下り、完了ﾌﾗｸﾞ:ON*/
													{DEVDATA_TRIGGER_CYCLE,	DEVDATA_FLG_OFF},	/*ﾄﾘｶﾞ種別:周期、完了ﾌﾗｸﾞ:OFF*/
													{DEVDATA_TRIGGER_CYCLE,	DEVDATA_FLG_ON},	/*ﾄﾘｶﾞ種別:周期、完了ﾌﾗｸﾞ:ON*/
												};
	/*ﾗﾝ共通情報取得*/
	pudData = (PPANEL_USER_DLL)pHandle;
	if (NULL == pudData) {
		goto CHECK_EXIT;
	}
	pprgGlobal = pudData->getprgGlobal();
	if (NULL == pprgGlobal) {
		goto CHECK_EXIT;
	}
	/*ｸﾞﾙｰﾌﾟ登録ﾁｪｯｸ*/
	if (0 >= pprgGlobal->getDevDataTranceGroupNum()) {
		/*登録ｸﾞﾙｰﾌﾟなしなら正常終了*/
		goto CHECK_EXIT;
	}
	/*実行中ﾁｪｯｸ*/
	if (pprgGlobal->getDevDataTranceExec()) {
		/*実行中なので転送継続*/
		wGroupIndex = pprgGlobal->getDevDataTranceExecGroupIndex();
	}
	else {
		/*ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ初期化*/
		wGroupIndex = DEVDATA_INIT_INDEX;
		/*各条件で実行条件成立ﾁｪｯｸ*/
		for (i = 0; i < (sizeof(nExecCond) / (sizeof(short)* 2)); i++) {
			for (j = 0; j < pprgGlobal->getDevDataTranceGroupNum(); j++) {
				if (true == IsExecuteCondition(pprgGlobal, j, nExecCond[i][0], nExecCond[i][1])) {
					/*条件成立のため、ｸﾞﾙｰﾌﾟｲﾝﾃﾞｯｸｽ保存*/
					wGroupIndex = j;
					/*完了ﾌﾗｸﾞONﾁｪｯｸ*/
					if (DEVDATA_FLG_ON == nExecCond[i][1]) {
						/*転送完了のものの再実行のため、全ｸﾞﾙｰﾌﾟの転送完了ﾌﾗｸﾞをOFFする*/
						SetTranceCompleteSignal(pprgGlobal, DEVDATA_FLG_OFF);
					}
					break;
				}
			}
			/*実行ｸﾞﾙｰﾌﾟ有無ﾁｪｯｸ*/
			if (DEVDATA_INIT_INDEX != wGroupIndex) {
				/*実行ありのためbreak*/
				break;
			}
		}
	}
	/*実行ｸﾞﾙｰﾌﾟ有無ﾁｪｯｸ*/
	if (DEVDATA_INIT_INDEX == wGroupIndex) {
		/*実行なしのため終了*/
		goto CHECK_EXIT;
	}
	/*転送実行中ﾌﾗｸﾞON*/
	pprgGlobal->setDevDataTranceExec(DEVDATA_FLG_ON);
	/*転送中ｸﾞﾙｰﾌﾟ保存*/
	pprgGlobal->setDevDataTranceExecGroupIndex(wGroupIndex);
	/*指定ｸﾞﾙｰﾌﾟ情報取得*/
	pGroup = (PPANEL_DEV_GROUP_INFO_RUN)pprgGlobal->getDevDataTranceGroupInfo(wGroupIndex);
	if (NULL != pGroup) {
		/*転送実行*/
		nrc = ExecuteDevDataTrance(pprgGlobal, wGroupIndex);
		/*転送実行の戻り値により、各後処理実行*/
		switch (nrc) {
		case DEVDATA_TRANCE_END:
			{
				/*------------------------------*/
				/*転送完了						*/
				/*------------------------------*/
#ifdef DEVDATARUN_DEBUG_PRINT
WORD	wExecGroup = pprgGlobal->getDevDataTranceExecGroupIndex();
#endif	/*#ifdef DEVDATARUN_DEBUG_PRINT*/
				/*転送完了により転送完了ﾌﾗｸﾞON*/
				pGroup->nTranceComplete = DEVDATA_FLG_ON;
				/*転送中ﾌﾗｸﾞﾁｪｯｸ*/
				if (DEVDATA_FLG_ON == pGroup->nRunningSingnal) {
					/*転送完了により転送中ﾌﾗｸﾞOFF*/
					WriteDevDataTranceSignal(pHandle, wGroupIndex, DEVDATA_SIGNAL_RUNNING, DEVDATA_FLG_OFF);
				}
				/*転送異常ﾁｪｯｸ*/
				if (DEVDATA_FLG_ON == pGroup->nErrorSingnal) {
					/*転送完了により異常ﾌﾗｸﾞOFF*/
					WriteDevDataTranceSignal(pHandle, wGroupIndex, DEVDATA_SIGNAL_ERROR, DEVDATA_FLG_OFF);
				}
				/*転送実行中ﾌﾗｸﾞOFF*/
				pprgGlobal->setDevDataTranceExec(DEVDATA_FLG_OFF);
				/*転送中ｸﾞﾙｰﾌﾟ初期化*/
				pprgGlobal->setDevDataTranceExecGroupIndex(DEVDATA_INIT_INDEX);
				/*転送中ｸﾞﾙｰﾌﾟｱｲﾃﾑ初期化*/
				pprgGlobal->setDevDataTranceExecItemIndex(DEVDATA_INIT_INDEX);
				/*読出/書込状況初期化*/
				pprgGlobal->setDevDataTranceReadWrite(DEVDATA_RW_INIT);
				/*読出/書込実行済み要素数初期化*/
				pprgGlobal->setDevDataTranceAllExecuted(0);
				pprgGlobal->setDevDataTranceExecutedNum(0);
				/*読出/書込実行ｻｲｸﾙ数初期化*/
				pprgGlobal->setDevDataTranceCycleNum(0);
				/*ﾄﾘｶﾞ種別ﾁｪｯｸ*/
				if (DEVDATA_TRIGGER_CYCLE == pGroup->nTrigger) {
					/*ﾄﾘｶﾞ種別が周期なら完了日時保存*/
#ifdef FILETIME_VERSTION
					SYSTEMTIME		stNow;
					GetSystemTime(&stNow);
					SystemTimeToFileTime(&stNow, &pGroup->timeExec);
#else	/*#ifdef FILETIME_VERSTION*/
#ifdef _LINUX
					_os_getime(&pGroup->timeExec.time, &pGroup->timeExec.tick);
#else
					SYSTEMTIME	stNow;
					time(&pGroup->timeExec.time);
					GetSystemTime(&stNow);
					pGroup->timeExec.tick = stNow.wMilliseconds;
#endif
#endif	/*#ifdef FILETIME_VERSTION*/
				}
				/*ﾃﾞｰﾀ保存ﾊﾞｯﾌｧﾁｪｯｸ*/
				if (NULL != pprgGlobal->getDevDataTranceDataBuff()) {
					/*ﾃﾞｰﾀ保存ﾊﾞｯﾌｧ解放*/
					free(pprgGlobal->getDevDataTranceDataBuff());
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
					/*ﾊﾞｯﾌｧﾎﾟｲﾝﾀ初期化*/
					pprgGlobal->setDevDataTranceDataBuff(NULL);
				}
#ifdef DEVDATARUN_DEBUG_PRINT
#ifdef	_LINUX
_os_getime(&timeOnTimer[1], &tickOnTimer[1]);
DEVDATARUN_TRACE("DevDataTranceCheck: TRANCE START(%ld.%03ld) ---> Group[%03d]\n", timeOnTimer[0]%100000, (((DWORD)tickOnTimer[0]&0x0000FFFF)*CLOCKS_PER_SEC/1000), wExecGroup);
DEVDATARUN_TRACE("DevDataTranceCheck: TRANCE END  (%ld.%03ld)\n", timeOnTimer[1]%100000, (((DWORD)tickOnTimer[1]&0x0000FFFF)*CLOCKS_PER_SEC/1000));
#else	/*#ifdef	_LINUX*/
GetLocalTime(&timeOnTimer[1]);
DEVDATARUN_TRACE("DevDataTranceCheck: TRANCE START(%04d/%02d/%02d %02d:%02d:%02d.%03d) ---> Group[%03d]\n",
				 timeOnTimer[0].wYear, timeOnTimer[0].wMonth, timeOnTimer[0].wDay, timeOnTimer[0].wHour, timeOnTimer[0].wMinute, timeOnTimer[0].wSecond, timeOnTimer[0].wMilliseconds, wExecGroup);
DEVDATARUN_TRACE("DevDataTranceCheck: TRANCE END  (%04d/%02d/%02d %02d:%02d:%02d.%03d)\n",
				 timeOnTimer[0].wYear, timeOnTimer[0].wMonth, timeOnTimer[0].wDay, timeOnTimer[0].wHour, timeOnTimer[0].wMinute, timeOnTimer[0].wSecond, timeOnTimer[0].wMilliseconds);
#endif	/*#ifdef	_LINUX*/
#endif	/*#ifdef DEVDATARUN_DEBUG_PRINT*/
			}
			break;
		case DEVDATA_TRANCE_EXEC:
			{
				/*------------------------------*/
				/*転送中						*/
				/*------------------------------*/
				/*転送中ﾌﾗｸﾞﾁｪｯｸ*/
				if (DEVDATA_FLG_ON == pGroup->nRunningSingnal) {
					/*転送開始により転送中ﾌﾗｸﾞON*/
					WriteDevDataTranceSignal(pHandle, wGroupIndex, DEVDATA_SIGNAL_RUNNING, DEVDATA_FLG_ON);
				}
			}
			break;
		default:
			{
				/*------------------------------*/
				/*転送異常						*/
				/*------------------------------*/
				if (DEVDATA_FLG_ON == pGroup->nErrorSingnal) {
					/*異常発生により異常ﾌﾗｸﾞON*/
					WriteDevDataTranceSignal(pHandle, wGroupIndex, DEVDATA_SIGNAL_ERROR, DEVDATA_FLG_ON);
				}
				if (DEVDATA_FLG_ON == pGroup->nRunningSingnal) {
					/*異常発生により転送中ﾌﾗｸﾞOFF*/
					WriteDevDataTranceSignal(pHandle, wGroupIndex, DEVDATA_SIGNAL_RUNNING, DEVDATA_FLG_OFF);
				}
				/*転送実行中ﾌﾗｸﾞOFF*/
				pprgGlobal->setDevDataTranceExec(DEVDATA_FLG_OFF);
				/*転送中ｸﾞﾙｰﾌﾟ初期化*/
				pprgGlobal->setDevDataTranceExecGroupIndex(DEVDATA_INIT_INDEX);
				/*転送中ｸﾞﾙｰﾌﾟｲﾃﾑ初期化*/
				pprgGlobal->setDevDataTranceExecItemIndex(DEVDATA_INIT_INDEX);
				/*読出/書込状況初期化*/
				pprgGlobal->setDevDataTranceReadWrite(DEVDATA_RW_INIT);
				/*読出/書込実行済み要素数初期化*/
				pprgGlobal->setDevDataTranceAllExecuted(0);
				pprgGlobal->setDevDataTranceExecutedNum(0);
				/*読出/書込実行ｻｲｸﾙ数初期化*/
				pprgGlobal->setDevDataTranceCycleNum(0);
				/*ﾄﾘｶﾞ種別ﾁｪｯｸ*/
				if (DEVDATA_TRIGGER_CYCLE == pGroup->nTrigger) {
					/*ﾄﾘｶﾞ種別が周期なら完了日時初期化*/
					// todo 1. 通信エラー時に時間を0リセットしてしまっていたので、
					// 現在の時間をセットして設定周期ごとにデバイスデータ転送が実行されるようにする。
#ifdef FILETIME_VERSTION
					// todo 1. NSRはデバッグ未実施
					SYSTEMTIME		stNow;
					GetSystemTime(&stNow);
					SystemTimeToFileTime(&stNow, &pGroup->timeExec);
#else	/*#ifdef FILETIME_VERSTION*/
					_os_getime(&pGroup->timeExec.time, &pGroup->timeExec.tick);
#endif	/*#ifdef FILETIME_VERSTION*/
				}
				/*ﾃﾞｰﾀ保存ﾊﾞｯﾌｧﾁｪｯｸ*/
				if (NULL != pprgGlobal->getDevDataTranceDataBuff()) {
					/*ﾃﾞｰﾀ保存ﾊﾞｯﾌｧ解放*/
					free(pprgGlobal->getDevDataTranceDataBuff());
#ifdef DEVDATARUN_MEMORY_LEAK
gDevDataTranceFree++;
#endif	/*#ifdef DEVDATARUN_MEMORY_LEAK*/
					/*ﾊﾞｯﾌｧﾎﾟｲﾝﾀ初期化*/
					pprgGlobal->setDevDataTranceDataBuff(NULL);
				}
			}
			break;
		}
	}

CHECK_EXIT:;
	return;
}
