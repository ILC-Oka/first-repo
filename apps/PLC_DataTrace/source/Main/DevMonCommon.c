/*
 * $(s)
 * ファイル名
 *			DevMonCommon.c
 *
 * 機能
 *			ﾃﾞﾊﾞｲｽﾓﾆﾀに関連する関数群
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.00  ( 2008.07.19   向山       )
 *				- 新規作成
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <process.h>
#ifdef NB_V1
#include <stdbool.h>
#endif

#define _OPT_PROTOS
// #include <modes.h>

#include "genifa.h"
#include "gtchar.h"
#include "gprivate.h"
#include "gwin.h"
#include "gevent.h"

// #include "extfont.h"

#include "GPLC_DATATRACE_XGA_GUIStateScreen.h"
#include "CommonDataTrace.h"
#include "DevMonCommon.h"

#include "apt2api.h"

///#define	DEVICEMONITOR_DEBUG_TRACE	1	///< エラー情報出力用

#ifndef NB_V1 //暫定 ：ビルドが通らない、動かないため
inline void noDevMonFunc(...){}

#if DEVICEMONITOR_DEBUG_TRACE
#define DEVMON_DEBUG_TRACE printf
#else
#define DEVMON_DEBUG_TRACE noDevMonFunc
#endif
#endif

/*---------------------------------------------------------------------------
    ﾌﾟﾘﾌﾟﾛｾｯｻ
----------------------------------------------------------------------------*/
#ifndef NB_V1
#define SH_4
#define CPU_BIGEND
#endif

/*---------------------------------------------------------------------------
	関数の定義
----------------------------------------------------------------------------*/


#ifdef __cplusplus
extern "C" {
#endif

/*FgwGenlib.h*/
int GetPrivateProfileString(
	const char*,		/*in :section,*/
	const char*,		/*in :entry,*/
	const char*,		/*in :defaultString,*/
	char *,				/*out:userbuf,*/
	int,				/*in :userbuflen,*/
	const char*			/*in :filename*/
);

#ifdef __cplusplus
};
#endif

/*---------------------------------------------------------------------------
	変数の定義
----------------------------------------------------------------------------*/
/******************************************/
/***	共通							***/
/******************************************/
static	bool				gbInitializeDevMon	= false;	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ初期化済み*/
static	REGIST_HOST_INFO	gstDevMonHost		= {0};		/*登録ﾎｽﾄ情報*/

static	WORD				gwEntryNo			= 0;		/*変更画面用ｴﾝﾄﾘNo.*/

/******************************************/
/***	登録ﾓﾆﾀ							***/
/******************************************/
static	void*				gptrRegistItem[REGIST_ITEM_LINE_NUM_MAX][DEVMON_REGIST_ITEM_MAX] = {0};
static	WORD				gwRegistMonCnt = 0;

/******************************************/
/***	連続ﾓﾆﾀ							***/
/******************************************/
static	void*				gptrContItem[DMON_100ADR][DEVMON_CONT_ITEM_MAX] = {0};
static	void*				gptrContDev[DMON_100ADR][CONT_ITEM_LINE_NUM_MAX] = {0};
static	void*				gptrContData[DMON_100ADR][CONT_ITEM_LINE_NUM_MAX] = {0};
static	void*				gptrContStr[DMON_100ADR][CONT_ITEM_LINE_NUM_MAX] = {0};

static	WORD				gwContAddrCnt = 0;
static	WORD				gwContMonCnt = 0;
static	WORD				gwContStepCnt = 0;

/******************************************/
/***	故障情報						***/
/******************************************/
static	void*				gptrErrInfoItem[DEVMON_ERRINFO_ITEM_MAX] = {0};
static	void*				gptrErrInfoData[ERRINFO_ITEM_NUM_MAX] = {0};

/******************************************/
/***	ｽｲｯﾁﾎﾞｯｸｽ						***/
/******************************************/
static	void*				gptrSWBoxItem[DEVMON_SWBOX_ITEM_MAX] = {0};
static	void*				gptrSWBoxType[DEVMON_SWBOX_TYPE_MAX] = {0};
static	void*				gptrSWBoxCH[DMON_SBOX_X] = {0};
static	void*				gptrSWBoxVal[DMON_SBOX_X] = {0};
static	void*				gptrSWBoxComm[DMON_SBOX_X] = {0};
static	void*				gptrSWBoxListAddr[DMON_SBOX_X][MAX_WATCHMON] = {0};
static	void*				gptrSWBoxListComm[DMON_SBOX_X][MAX_WATCHMON] = {0};

static	WORD				gwSWBoxMonCnt = 0;

/*---------------------------------------------------------------------------
	各設定ﾃﾞｰﾀの取得・保存
----------------------------------------------------------------------------*/
/*ﾃﾞﾊﾞｲｽﾓﾆﾀ初期化済みﾌﾗｸﾞ*/
void	setInitializeDevMon(bool bVal)		{gbInitializeDevMon = bVal;};
bool	getInitializeDevMon()				{return(gbInitializeDevMon);};

/*変更画面用ｴﾝﾄﾘNo.*/
void	setEntryNo(WORD wVal)				{gwEntryNo = wVal;};
WORD	getEntryNo()						{return(gwEntryNo);};
/******************************************/
/***	登録ﾓﾆﾀ							***/
/******************************************/
/*表示数*/
WORD	getRegistMonCnt()					{return(gwRegistMonCnt);};
void	setRegistMonCnt(WORD wVal)			{gwRegistMonCnt = wVal;};
void	saveRegistMonCnt()
{
	if (NULL != getDmonConf()) {
		setRegistMonCnt((WORD)((getDmonConf())->nEntMonCnt));
	}
	else {
		setRegistMonCnt(0);
	}
}

/*表示ｺﾝﾄﾛｰﾙ*/
void	setRegistItemPtr(void *pCtrl, WORD wLine, WORD wIndex)	{gptrRegistItem[wLine][wIndex] = pCtrl;};
void*	getRegistItemPtr(WORD wLine, WORD wIndex)				{return(gptrRegistItem[wLine][wIndex]);};

/******************************************/
/***	連続ﾓﾆﾀ							***/
/******************************************/
/*指定ｱﾄﾞﾚｽ数*/
WORD	getContAddrCnt()					{return(gwContAddrCnt);};
void	setContAddrCnt(WORD wVal)			{gwContAddrCnt = wVal;};
void	saveContAddrCnt()
{
	if (NULL != getDmonConf()) {
		setContAddrCnt((WORD)((getDmonConf())->n100MonAdr));
	}
	else {
		setContAddrCnt(0);
	}
}
/*ﾓﾆﾀ連続ｱﾄﾞﾚｽ数*/
WORD	getContMonCnt()						{return(gwContMonCnt);};
void	setContMonCnt(WORD wVal)			{gwContMonCnt = wVal;};
void	saveContMonCnt()
{
	if (NULL != getDmonConf()) {
		setContMonCnt((WORD)((getDmonConf())->n100MonCnt));
	}
	else {
		setContMonCnt(0);
	}
}
/*1行当たりの表示ﾓﾆﾀ数*/
WORD	getContStepCnt()					{return(gwContStepCnt);};
void	setContStepCnt(WORD wVal)			{gwContStepCnt = wVal;};
void	saveContStepCnt()
{
	if (getResolution() == 'Q') {
		gwContStepCnt = DMON_100_STEP_Q;
	}
	else if (getResolution() == 'X') {
		gwContStepCnt = DMON_100_STEP_X;
	}
	else {
		gwContStepCnt = DMON_100_STEP_S;
	}
}

/*表示項目(ﾎｽﾄ、ﾓｰﾄﾞ、CH種別)ｺﾝﾄﾛｰﾙ*/
void	setContItemPtr(void *pCtrl, WORD wItem, WORD wIndex)	{gptrContItem[wItem][wIndex] = pCtrl;};
void*	getContItemPtr(WORD wItem, WORD wIndex)					{return(gptrContItem[wItem][wIndex]);};

/*表示ﾃﾞｰﾀ(ｱﾄﾞﾚｽ番号)ｺﾝﾄﾛｰﾙ*/
void	setContDevPtr(void *pCtrl, WORD wItem, WORD wLine)		{gptrContDev[wItem][wLine] = pCtrl;};
void*	getContDevPtr(WORD wItem, WORD wLine)					{return(gptrContDev[wItem][wLine]);};
/*表示ﾃﾞｰﾀ(ﾃﾞｰﾀ)ｺﾝﾄﾛｰﾙ*/
void	setContDataPtr(void *pCtrl, WORD wItem, WORD wLine)		{gptrContData[wItem][wLine] = pCtrl;};
void*	getContDataPtr(WORD wItem, WORD wLine)					{return(gptrContData[wItem][wLine]);};
/*表示ﾃﾞｰﾀ(文字列)ｺﾝﾄﾛｰﾙ*/
void	setContStrPtr(void *pCtrl, WORD wItem, WORD wLine)		{gptrContStr[wItem][wLine] = pCtrl;};
void*	getContStrPtr(WORD wItem, WORD wLine)					{return(gptrContStr[wItem][wLine]);};

/******************************************/
/***	故障情報						***/
/******************************************/
/*1画面に表示可能なｴﾗｰ最大数*/
WORD	getErrInfoMaxCnt()										{return(ERRINFO_ITEM_NUM_MAX);};
/*ｴﾗｰ最大数*/
WORD	getErrInfoTypeMax()										{return(CNT_ERRTYPEMAX);};

/*表示項目(ﾎｽﾄ、ﾓｰﾄﾞ)ｺﾝﾄﾛｰﾙ*/
void	setErrInfoItemPtr(void *pCtrl, WORD wIndex)				{gptrErrInfoItem[wIndex] = pCtrl;};
void*	getErrInfoItemPtr(WORD wIndex)							{return(gptrErrInfoItem[wIndex]);};
/*表示ﾃﾞｰﾀｺﾝﾄﾛｰﾙ*/
void	setErrInfoDataPtr(void *pCtrl, WORD wIndex)				{gptrErrInfoData[wIndex] = pCtrl;};
void*	getErrInfoDataPtr(WORD wIndex)							{return(gptrErrInfoData[wIndex]);};

/******************************************/
/***	ｽｲｯﾁﾎﾞｯｸｽ						***/
/******************************************/
/*ﾓﾆﾀ数*/
WORD	getSWBoxMonCnt()					{return(gwSWBoxMonCnt);};
void	setSWBoxMonCnt(WORD wVal)			{gwSWBoxMonCnt = wVal;};
void	saveSWBoxMonCnt()
{
	if (NULL != getDmonConf()) {
		setSWBoxMonCnt((WORD)((getDmonConf())->nSboxCnt));
	}
	else {
		setSWBoxMonCnt(0);
	}
}

/*表示項目(ﾌｧｲﾙ、ｸﾞﾙｰﾌﾟ、ﾎｽﾄ、ﾓｰﾄﾞ)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxItemPtr(void *pCtrl, WORD wIndex)				{gptrSWBoxItem[wIndex] = pCtrl;};
void*	getSWBoxItemPtr(WORD wIndex)							{return(gptrSWBoxItem[wIndex]);};

/*表示ﾀｲﾌﾟ(ﾀｲﾌﾟ、ﾍﾟｰｼﾞ、全ﾊﾟｰｼﾞ数)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxTypePtr(void *pCtrl, WORD wIndex)				{gptrSWBoxType[wIndex] = pCtrl;};
void*	getSWBoxTypePtr(WORD wIndex)							{return(gptrSWBoxType[wIndex]);};

/*表示ﾃﾞｰﾀ(ﾁｬﾈﾙ)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxCHPtr(void *pCtrl, WORD wNo)					{gptrSWBoxCH[wNo] = pCtrl;};
void*	getSWBoxCHPtr(WORD wNo)									{return(gptrSWBoxCH[wNo]);};
/*表示ﾃﾞｰﾀ(値)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxValPtr(void *pCtrl, WORD wNo)					{gptrSWBoxVal[wNo] = pCtrl;};
void*	getSWBoxValPtr(WORD wNo)								{return(gptrSWBoxVal[wNo]);};
/*表示ﾃﾞｰﾀ(ｺﾒﾝﾄ)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxCommPtr(void *pCtrl, WORD wNo)					{gptrSWBoxComm[wNo] = pCtrl;};
void*	getSWBoxCommPtr(WORD wNo)								{return(gptrSWBoxComm[wNo]);};
/*表示ﾃﾞｰﾀ(状態)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxListAddrPtr(void *pCtrl, WORD wNo, WORD wLine)	{gptrSWBoxListAddr[wNo][wLine] = pCtrl;};
void*	getSWBoxListAddrPtr(WORD wNo, WORD wLine)				{return(gptrSWBoxListAddr[wNo][wLine]);};
/*表示ﾃﾞｰﾀ(ﾃﾞｰﾀ)ｺﾝﾄﾛｰﾙ*/
void	setSWBoxListCommPtr(void *pCtrl, WORD wNo, WORD wLine)	{gptrSWBoxListComm[wNo][wLine] = pCtrl;};
void*	getSWBoxListCommPtr(WORD wNo, WORD wLine)				{return(gptrSWBoxListComm[wNo][wLine]);};

/**************************/
/***	ﾎｽﾄ情報			***/
/**************************/
/*ﾎｽﾄ登録数*/
WORD	getDevMonHostCount()						{return(gstDevMonHost.wHostCount);};
void	setDevMonHostCount(WORD wVal)				{gstDevMonHost.wHostCount = wVal;	};


/*---------------------------------------------------------------------------
	処理関数
----------------------------------------------------------------------------*/
/*
 *	<summary>		:ﾃﾞﾊﾞｲｽﾓﾆﾀ初期化
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:起動時に呼ばれ、ﾃﾞﾊﾞｲｽﾓﾆﾀ用の初期化処理を実行する
 */
short	InitializeDeviceMonitor()
{
	short	nRet = 0;
	int		nNo = 0;
	char	szBuff[DATATRACE_MAX_BUFF] = {0};
	BYTE	ucLocale = LANGUAGE_J;
	/*FINS初期化*/
	InitCom();
	/*言語情報取得		*/
	GetPrivateProfileString(
							LANGUAGE_INFO_SECTON,		/*in :section,*/
							LANGUAGE_INFO_KEY,			/*in :entry,*/
							LANGUAGE_INFO_DEFAULT,		/*in :defaultString,*/
							szBuff,						/*out:userbuf,*/
							sizeof(szBuff),				/*in :userbuflen,*/
							SYSTEM_INI_FILE				/*in :filename*/
							);
	/*言語番号変換		*/
	nNo = atoi(szBuff);
	if ((LANGUAGE_J > nNo) || (LANGUAGE_MAX <= nNo)) {
		nNo = LANGUAGE_J;
	}
	ucLocale = (BYTE)(nNo & 0x00FF);
	setLocaleSetting(ucLocale);				/*ﾛｹｰﾙ保存*/
	/*ﾃﾞｰﾀﾓｼﾞｭｰﾙﾛｰﾄﾞ*/
	LoadConvMBWC((int)getLocaleSetting());
	/*ﾎｽﾄ情報取得*/
	if (!GetAllHostData(&gstDevMonHost)) {
		nRet = -1;			/*異常終了*/
	}
	else {
		/*ｲﾍﾞﾝﾄﾒﾓﾘ($TR、$L)接続*/
#ifndef NB_V1
		if (0 != VLA_EvntOpen()) {
#else
		if (0 != VLA_EvntOpen(SMEM_OM_L)) {
#endif
			nRet = -2;		/*異常終了*/
		}
		else {
			int		nrc = 0;
			/*ﾃﾞﾊﾞｲｽﾓﾆﾀ初期化*/
			if (INITSCR_DEVMON_REGISTERED == getInitializeScr()) {
				nrc = Dm_Init(0, IPW_DEVICEMON);		/*登録ﾓﾆﾀ*/
			}
			else {
				nrc = Dm_Init(1, IPW_SWITCHBOX);		/*ｽｲｯﾁﾎﾞｯｸｽ*/
			}
			if (0 == nrc) {								/*Dm_Init()失敗*/
				nRet = -3;		/*異常終了*/
			}
			else {
				/*初期化済みﾌﾗｸﾞON*/
				setInitializeDevMon(true);
			}
		}
	}
	return(nRet);
}

/*
 *	<summary>		:ﾃﾞﾊﾞｲｽﾓﾆﾀ初期化
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:起動時に呼ばれ、ﾃﾞﾊﾞｲｽﾓﾆﾀ用の初期化処理を実行する
 */
void	TermDeviceMonitor()
{
	/*ﾃﾞｰﾀﾓｼﾞｭｰﾙｱﾝﾛｰﾄﾞ*/
	UnloadConvMBWC();
	/*ﾎｽﾄ情報解放*/
	ReleaseAllHostData(&gstDevMonHost);
	/*ｲﾍﾞﾝﾄﾒﾓﾘ($TR、$L)解放*/
#ifndef NB_V1
	VLA_EvntClose();
#else
	VLA_EvntClose(SMEM_OM_L);
#endif
	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ後処理*/
	Dm_MemTerm();
	/*FINS終了*/
	TermCom();
	/*初期化済みﾌﾗｸﾞOFF*/
	setInitializeDevMon(false);
}

/*
 *	<summary>		:ﾎｽﾄ情報解放
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:終了時に呼ばれ、ﾎｽﾄ情報を解放する
 */
void	ReleaseAllHostData(REGIST_HOST_INFO *pHost)
{
	if (NULL != pHost) {
		memory_free(pHost->pstHostInfo);
	}
}

/*
 *	<summary>		:ﾎｽﾄ情報取得
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:起動時に呼ばれ、ﾃﾞﾊﾞｲｽﾓﾆﾀ用の初期化処理を実行する
 */
BOOL	ExtGetHostData(WORD wHostNo, HOST* pHostInfo)
{
	if ((false == getInitializeDevMon()) || (wHostNo >= getDevMonHostCount())) {
		/*ﾎｽﾄ情報ｸﾘｱ*/
		memset(pHostInfo, 0x00, sizeof(HOST));
		pHostInfo->wHostID	= ERR_STN;
		pHostInfo->wNetwork	= ERR_NET_ADDR;
		pHostInfo->wNode	= ERR_NODE_ADDR;
		pHostInfo->wTarget	= ERR_UNIT_ADDR;
		return FALSE;
	}
	/*ﾎｽﾄ情報ｺﾋﾟｰ*/
	pHostInfo->wHostID		= gstDevMonHost.pstHostInfo[wHostNo].wHostID;		///< ﾎｽﾄID
	memcpy(pHostInfo->szHostName, gstDevMonHost.pstHostInfo[wHostNo].szHostName, MAX_HOST_NAME * sizeof(TCHAR));
	pHostInfo->wNetwork		= gstDevMonHost.pstHostInfo[wHostNo].wNetwork;		///< ネットワークID
	pHostInfo->wNode		= gstDevMonHost.pstHostInfo[wHostNo].wNode;			///< ノード
	pHostInfo->wTarget		= gstDevMonHost.pstHostInfo[wHostNo].wTarget;		///< ホスト種別
	pHostInfo->hNextHost	= NULL;

	return TRUE;
}

/*
 *	<summary>		:登録ﾓﾆﾀﾎﾞﾀﾝ押下
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:登録ﾓﾆﾀﾎﾞﾀﾝ押下にｺｰﾙされる
 */
BOOL	RegistMonBtnOnRelease(void *pSelf, WORD wScrNo)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*ｸﾞﾛｰﾊﾞﾙの制御ﾊﾟﾈﾙｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	setCtrlPanel(NULL);
	/*画面切換*/
	GESetEvent(GECreateEventMessage(GM_SHOWPANEL, NULL, GPanel00006_ScrNo, 0), FALSE);
	return(TRUE);
}

/*
 *	<summary>		:連続ﾓﾆﾀﾎﾞﾀﾝ押下
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:連続ﾓﾆﾀﾎﾞﾀﾝ押下にｺｰﾙされる
 */
BOOL	ContMonBtnOnRelease(void *pSelf, WORD wScrNo)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*ｸﾞﾛｰﾊﾞﾙの制御ﾊﾟﾈﾙｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	setCtrlPanel(NULL);
	/*画面切換*/
	GESetEvent(GECreateEventMessage(GM_SHOWPANEL, NULL, GPanel00007_ScrNo, 0), FALSE);
	return(TRUE);
}

/*
 *	<summary>		:故障情報ﾎﾞﾀﾝ押下
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:故障情報ﾎﾞﾀﾝ押下にｺｰﾙされる
 */
BOOL	ErrorInfoBtnOnRelease(void *pSelf, WORD wScrNo)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*ｸﾞﾛｰﾊﾞﾙの制御ﾊﾟﾈﾙｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	setCtrlPanel(NULL);
	/*画面切換*/
	GESetEvent(GECreateEventMessage(GM_SHOWPANEL, NULL, GPanel00008_ScrNo, 0), FALSE);
	return(TRUE);
}

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽﾎﾞﾀﾝ押下
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:ｽｲｯﾁﾎﾞｯｸｽﾎﾞﾀﾝ押下にｺｰﾙされる
 */
BOOL	SwitchBoxBtnOnRelease(void *pSelf, WORD wScrNo)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*ｸﾞﾛｰﾊﾞﾙの制御ﾊﾟﾈﾙｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	setCtrlPanel(NULL);
	/*画面切換*/
	GESetEvent(GECreateEventMessage(GM_SHOWPANEL, NULL, GPanel00009_ScrNo, 0), FALSE);
	return(TRUE);
}

/*
 *	<summary>		:ﾃﾞﾊﾞｲｽﾓﾆﾀ終了ﾎﾞﾀﾝ押下
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:ﾃﾞﾊﾞｲｽﾓﾆﾀ終了ﾎﾞﾀﾝ押下にｺｰﾙされる
 */
BOOL	EndDevMonBtnOnRelease(void *pSelf, WORD wScrNo)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*終了前処理*/
	DMONFUNCOffEvent((unsigned long)DMN_END);
	/*終了ﾒｯｾｰｼﾞﾎﾟｽﾄ*/
	GESetEvent(GECreateEventMessage(GM_QUIT, NULL,  0, 0) , FALSE);
	return(TRUE);
}

/*
 *	<summary>		:各画面初期処理
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	InitializePanel(void *pSelf)
{
	/*ﾊﾟﾈﾙｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	setCtrlPanel(pSelf);
	/*ﾕｰｻﾞ定義関数実行*/
	switch (getSaveScreenNo()) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
		DMONFUNCInit(DMN_CHG1);
		break;
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
		DMONFUNCInit(DMN_SQMN_JUMP);
		break;
	case GPanel00008_ScrNo:		/*故障情報*/
		DMONFUNCInit(DMN_FAIL_CANCEL);
		break;
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		DMONFUNCInit(DMN_SBX_CHGMONTYPE);
		break;
	default:
		break;
	}
}

/*
 *	<summary>		:ﾎｽﾄ選択押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SelectHost(void *pSelf, WORD wIndex, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*ﾕｰｻﾞ定義関数実行*/
	switch (wScrNo) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
	case GPanel00008_ScrNo:		/*故障情報*/
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		DMONFUNCOnEvent((unsigned long)(DMN_SEL1 + wIndex));	/*ONｲﾍﾞﾝﾄ*/
		DMONFUNCOffEvent((unsigned long)(DMN_SEL1 + wIndex));	/*OFFｲﾍﾞﾝﾄ*/
		/*ﾎｽﾄ選択画面表示*/
		sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWSelectHost_ScrNo);
		if (RET_CANCEL != sRet) {
			/*更新*/
			DMONFUNCOnEvent((unsigned long)DMN_PCWN_WRT);		/*ONｲﾍﾞﾝﾄ*/
		}
		break;
	default:
		break;
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, wScrNo);
}

/*
*	<summary>		:ﾎｽﾄ選択押下ﾊﾝﾄﾞﾗ(連続ﾓﾆﾀ用)
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SelectHostCont(void *pSelf, WORD wIndex, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾕｰｻﾞ定義関数実行*/
	switch (wScrNo) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
	case GPanel00008_ScrNo:		/*故障情報*/
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		DMONFUNCOnEvent((unsigned long)(DMN_SEL1 + wIndex));	/*ONｲﾍﾞﾝﾄ*/
		DMONFUNCOffEvent((unsigned long)(DMN_SEL1 + wIndex));	/*OFFｲﾍﾞﾝﾄ*/
		/*ﾎｽﾄ選択画面表示*/
		sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWSelectHost_ScrNo);
		if (RET_CANCEL != sRet) {
			/*更新*/
			DMONFUNCOnEvent((unsigned long)DMN_PCWN_WRT);		/*ONｲﾍﾞﾝﾄ*/
		}
		break;
	default:
		break;
	}
}

/*
 *	<summary>		:ﾓｰﾄﾞ選択押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SelectMode(void *pSelf, WORD wIndex, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*ﾕｰｻﾞ定義関数実行*/
	switch (wScrNo) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
	case GPanel00008_ScrNo:		/*故障情報*/
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		DMONFUNCOnEvent((unsigned long)(DMN_MOD1 + wIndex));	/*ONｲﾍﾞﾝﾄ*/
		sRet = DMONFUNCOffEvent((unsigned long)(DMN_MOD1 + wIndex));	/*OFFｲﾍﾞﾝﾄ*/
		if (0 != sRet) {
			/*ﾓｰﾄﾞ選択画面表示*/
			sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWSelectMode_ScrNo);
			if (RET_CANCEL != sRet) {
				/*更新*/
			}
		}
		break;
	default:
		break;
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, wScrNo);
}

/*
*	<summary>		:ﾓｰﾄﾞ選択押下ﾊﾝﾄﾞﾗ(連続ﾓﾆﾀ用)
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SelectModeCont(void *pSelf, WORD wIndex, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾕｰｻﾞ定義関数実行*/
	switch (wScrNo) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
	case GPanel00008_ScrNo:		/*故障情報*/
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		DMONFUNCOnEvent((unsigned long)(DMN_MOD1 + wIndex));	/*ONｲﾍﾞﾝﾄ*/
		sRet = DMONFUNCOffEvent((unsigned long)(DMN_MOD1 + wIndex));	/*OFFｲﾍﾞﾝﾄ*/
		if (0 != sRet) {
			/*ﾓｰﾄﾞ選択画面表示*/
			sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWSelectMode_ScrNo);
			if (RET_CANCEL != sRet) {
				/*更新*/
			}
		}
		break;
	default:
		break;
	}
}

/*
 *	<summary>		:CH種別選択押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SelectChannel(void *pSelf, WORD wIndex, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*ﾕｰｻﾞ定義関数実行*/
	switch (wScrNo) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
	case GPanel00008_ScrNo:		/*故障情報*/
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		DMONFUNCOnEvent((unsigned long)(DMN_DEV1 + wIndex));	/*ONｲﾍﾞﾝﾄ*/
		sRet = DMONFUNCOffEvent((unsigned long)(DMN_DEV1 + wIndex));	/*OFFｲﾍﾞﾝﾄ*/
		if (0 != sRet) {
			/*CH種別選択画面表示*/
			sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWSelectCH_ScrNo);
			if (RET_CANCEL != sRet) {
				/*設定*/
				DMONFUNCOnEvent((unsigned long)DMN_CHWN_WRT);		/*ONｲﾍﾞﾝﾄ*/
				DMONFUNCOffEvent((unsigned long)DMN_CHWN_WRT);		/*OFFｲﾍﾞﾝﾄ*/
			}
		}
		break;
	default:
		break;
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, wScrNo);
}

/*
*	<summary>		:CH種別選択押下ﾊﾝﾄﾞﾗ(連続ﾓﾆﾀ用)
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SelectChannelCont(void *pSelf, WORD wIndex, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾕｰｻﾞ定義関数実行*/
	switch (wScrNo) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
	case GPanel00008_ScrNo:		/*故障情報*/
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		DMONFUNCOnEvent((unsigned long)(DMN_DEV1 + wIndex));	/*ONｲﾍﾞﾝﾄ*/
		sRet = DMONFUNCOffEvent((unsigned long)(DMN_DEV1 + wIndex));	/*OFFｲﾍﾞﾝﾄ*/
		if (0 != sRet) {
			/*CH種別選択画面表示*/
			sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWSelectCH_ScrNo);
			if (RET_CANCEL != sRet) {
				/*設定*/
				DMONFUNCOnEvent((unsigned long)DMN_CHWN_WRT);		/*ONｲﾍﾞﾝﾄ*/
				DMONFUNCOffEvent((unsigned long)DMN_CHWN_WRT);		/*OFFｲﾍﾞﾝﾄ*/
			}
		}
		break;
	default:
		break;
	}
}

/*
 *	<summary>		:OnCreateﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	OnCreateDevMonProc(void *pSelf, WORD wScrNo)
{
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, wScrNo);
}

/*
 *	<summary>		:PreDeleteProcﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	PreDeleteDevMonProc(void *pSelf, WORD wScrNo)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*PreDelete処理*/
	switch (wScrNo) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
	case GPanel00008_ScrNo:		/*故障情報*/
		break;
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		DMONFUNCQuit((unsigned long)DMN_SBX_CHGMONTYPE);
		break;
	default:
		break;
	}
}

/*
 *	<summary>		:ﾀｲﾏ開始
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	StartDevMonTimer(void *pSelf, WORD wScrNo)
{
	unsigned long	ulTimerInterval	= TIMER_ID_PANELTIMERPROC_INTERVAL; /*タイマ間隔*/
	unsigned short	usTimerID		= TIMER_ID_PANELTIMERPROC;

	switch (wScrNo) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
		ulTimerInterval	= TIMER_INTERVAL_DEVMON_REGIST;
		usTimerID		= TIMER_ID_DEVMON_REGIST;
		break;
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
		ulTimerInterval	= TIMER_INTERVAL_DEVMON_CONTINUOUS;
		usTimerID		= TIMER_ID_DEVMON_CONTINUOUS;
		break;
	case GPanel00008_ScrNo:		/*故障情報*/
		ulTimerInterval	= TIMER_INTERVAL_DEVMON_ERRINFO;
		usTimerID		= TIMER_ID_DEVMON_ERRINFO;
		break;
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		ulTimerInterval	= TIMER_INTERVAL_DEVMON_SWITCHBOX;
		usTimerID		= TIMER_ID_DEVMON_SWITCHBOX;
		break;
	default:
		ulTimerInterval	= TIMER_ID_PANELTIMERPROC_INTERVAL;
		usTimerID		= TIMER_ID_PANELTIMERPROC;
		break;
	}
	/*ﾀｲﾏ起動*/
	GESetTimer(pSelf, usTimerID, ulTimerInterval);
}

/*
 *	<summary>		:ﾀｲﾏ停止
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	StopDevMonTimer(void *pSelf, WORD wScrNo)
{
	unsigned short	usTimerID		= TIMER_ID_PANELTIMERPROC;
	switch (wScrNo) {
	case GPanel00006_ScrNo:		/*登録ﾓﾆﾀ*/
		usTimerID		= TIMER_ID_DEVMON_REGIST;
		break;
	case GPanel00007_ScrNo:		/*連続ﾓﾆﾀ*/
		usTimerID		= TIMER_ID_DEVMON_CONTINUOUS;
		break;
	case GPanel00008_ScrNo:		/*故障情報*/
		usTimerID		= TIMER_ID_DEVMON_ERRINFO;
		break;
	case GPanel00009_ScrNo:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		usTimerID		= TIMER_ID_DEVMON_SWITCHBOX;
		break;
	default:
		usTimerID		= TIMER_ID_PANELTIMERPROC;
		break;
	}
	/*ﾀｲﾏ停止*/
	GEKillTimer(pSelf, usTimerID);
}

/*
 *	<summary>		:ﾀｲﾏﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	OnTimerDevMonProc(void *pSelf, unsigned short usTimerID)
{
	switch (usTimerID) {
	case TIMER_ID_DEVMON_REGIST:		/*登録ﾓﾆﾀ*/
		RegistTimerProc(pSelf);
		break;
	case TIMER_ID_DEVMON_CONTINUOUS:	/*連続ﾓﾆﾀ*/
		ContinuousTimerProc(pSelf);
		break;
	case TIMER_ID_DEVMON_ERRINFO:		/*故障情報*/
		ErrInfoTimerProc(pSelf);
		break;
	case TIMER_ID_DEVMON_SWITCHBOX:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		SwitchBoxTimerProc(pSelf);
		break;
	}
}

/*
 *	<summary>		:登録ﾓﾆﾀﾀｲﾏ処理
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	RegistTimerProc(void *pSelf)
{
	Dm_Monitor();
}

/*
 *	<summary>		:連続ﾓﾆﾀﾀｲﾏ処理
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	ContinuousTimerProc(void *pSelf)
{
	Dm_Monitor();
}

/*
 *	<summary>		:故障情報ﾀｲﾏ処理
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	ErrInfoTimerProc(void *pSelf)
{
	Dm_Monitor();
}

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽﾀｲﾏ処理
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SwitchBoxTimerProc(void *pSelf)
{
	Dm_Monitor();
}

/*
 *	<summary>		:ﾎﾟｯﾌﾟｱｯﾌﾟ画面ﾀｲﾄﾙﾊﾞｰ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	TitleBarBtnOnRelease(void *pSelf)
{
	/*ﾎﾟｯﾌﾟｱｯﾌﾟ移動ﾓｰﾄﾞ設定	*/
	setMoveMode(TRUE);
	/*移動対象に自身を設定	*/
	setMovePopupObject(pSelf);
}

/*
 *	<summary>		:ﾎﾟｯﾌﾟｱｯﾌﾟ画面を画面中央に移動
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	CenteringPopup(void *pSelf)
{
	/*自身のｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	setMovePopupObject(pSelf);
	/*ｾﾝﾀﾘﾝｸﾞ*/
	CenteringWindow();
	/*ｸﾞﾛｰﾊﾞﾙを初期化*/
	setMovePopupObject(NULL);
}

/*
 *	<summary>		:ﾌﾗｸﾞ文字列ﾘｿｰｽID取得
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:文字ｺｰﾄﾞからﾘｿｰｽIDを取得する
 */
WORD	ConvFlgStr2StrID(BYTE bStr)
{
	struct	_tagStr2StrID {
		BYTE	bData;
		WORD	wStrID;
	} stConvTbl[] =
	{
		{'0',	ID_STRING00047},
		{'1',	ID_STRING00048},
		{'S',	ID_STRING00618},
		{'R',	ID_STRING00619},
		{0,		0},
	};

	WORD	wRetID = ID_STRING00047;
	for (short i = 0; 0 != stConvTbl[i].wStrID; i++) {
		if (bStr == stConvTbl[i].bData) {
			wRetID = stConvTbl[i].wStrID;
			break;
		}
	}
	return(wRetID);
}

/*---------------------------------------------------------------------------
	登録ﾓﾆﾀ
----------------------------------------------------------------------------*/
/*
 *	<summary>		:登録ﾓﾆﾀ-変更ﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	ChangeChannelValue(void *pSelf, WORD wIndex, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*変更画面表示前処理*/
	sRet = DMONFUNCOnEvent((unsigned long)(DMN_CHG1 + wIndex));	/*ONｲﾍﾞﾝﾄ*/
	if (0 != sRet) {
		DMONFUNCOffEvent((unsigned long)(DMN_CHG1 + wIndex));	/*OFFｲﾍﾞﾝﾄ*/
		setEntryNo(wIndex);
		/*変更画面表示*/
		sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWChangeValue_ScrNo);
		if (RET_CANCEL != sRet) {
			/*更新*/
		}
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, wScrNo);
}

/*---------------------------------------------------------------------------
	連続ﾓﾆﾀ
----------------------------------------------------------------------------*/
/*
 *	<summary>		:連続ﾓﾆﾀ-JUMPﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	ContJumpBtnOnRelease(void *pSelf, WORD wIndex)
{
	short			sRet = RET_CANCEL;
	unsigned long	ulFunc = 0;
	/*指定ｲﾝﾃﾞｯｸｽから処理区分取得*/
	if (CONT_SELECT_INDEX_0 == wIndex) {
		ulFunc = DMN_SQMN_JUMP;		/*上*/
	}
	else {
		ulFunc = DMN_SQMN_JUMP2;	/*下*/
	}
	/*JUMP画面表示前処理*/
	DMONFUNCOnEvent(ulFunc);	/*ONｲﾍﾞﾝﾄ*/
	DMONFUNCOffEvent(ulFunc);	/*OFFｲﾍﾞﾝﾄ*/
	/*変更画面表示*/
	sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWJump_ScrNo);
	if (RET_CANCEL != sRet) {
		/*JUMP設定*/
		DMONFUNCOnEvent((unsigned long)DMN_DEV);		/*ONｲﾍﾞﾝﾄ*/
	}
}

/*
 *	<summary>		:連続ﾓﾆﾀ-ｽｸﾛｰﾙｱｯﾌﾟﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	ContScrollUpBtnOnRelease(void *pSelf, WORD wIndex)
{
	short			sRet = RET_CANCEL;
	unsigned long	ulFunc = 0;
	/*指定ｲﾝﾃﾞｯｸｽから処理区分取得*/
	if (CONT_SELECT_INDEX_0 == wIndex) {
		ulFunc = DMN_SQMN_PRVPG;		/*上*/
	}
	else {
		ulFunc = DMN_SQMN_PRVPG2;		/*下*/
	}
	/*ｽｸﾛｰﾙ処理*/
	DMONFUNCOnEvent(ulFunc);	/*ONｲﾍﾞﾝﾄ*/
}

/*
 *	<summary>		:連続ﾓﾆﾀ-ｽｸﾛｰﾙﾀﾞｳﾝﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	ContScrollDownBtnOnRelease(void *pSelf, WORD wIndex)
{
	short			sRet = RET_CANCEL;
	unsigned long	ulFunc = 0;
	/*指定ｲﾝﾃﾞｯｸｽから処理区分取得*/
	if (CONT_SELECT_INDEX_0 == wIndex) {
		ulFunc = DMN_SQMN_NXTPG;		/*上*/
	}
	else {
		ulFunc = DMN_SQMN_NXTPG2;		/*下*/
	}
	/*ｽｸﾛｰﾙ処理*/
	DMONFUNCOnEvent(ulFunc);	/*ONｲﾍﾞﾝﾄ*/
}

/*---------------------------------------------------------------------------
	故障情報
----------------------------------------------------------------------------*/
/*
 *	<summary>		:故障情報-故障解除ﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	ErrCancelBtnOnRelease(void *pSelf)
{
	DMONFUNCOnEvent((unsigned long)DMN_FAIL_CANCEL);	/*ONｲﾍﾞﾝﾄ*/
	DMONFUNCOffEvent((unsigned long)DMN_FAIL_CANCEL);	/*OFFｲﾍﾞﾝﾄ*/
}

/*---------------------------------------------------------------------------
	ｽｲｯﾁﾎﾞｯｸｽ
----------------------------------------------------------------------------*/

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽ-ﾓﾆﾀ切替ﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SBXChangeMonitorTypeOnRelease(void *pSelf)
{
	DMONFUNCOnEvent((unsigned long)DMN_SBX_CHGMONTYPE);		/*ONｲﾍﾞﾝﾄ*/
}

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽ-ﾌｧｲﾙ名称欄押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SBXFileListOnRelease(void *pSelf, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*SBTﾌｧｲﾙ一覧作成*/
	DMONFUNCOnEvent((unsigned long)DMN_SBX_MAKELIST);		/*ONｲﾍﾞﾝﾄ*/
	/*ﾌｧｲﾙ一覧画面表示*/
	sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWSelectFile_ScrNo);
	if (RET_CANCEL != sRet) {
		/*SBTﾌｧｲﾙ選択*/
		DMONFUNCOnEvent((unsigned long)DMN_SBX_SELSBT);		/*ONｲﾍﾞﾝﾄ*/
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, wScrNo);
}

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽ-ｸﾞﾙｰﾌﾟ名称欄押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SBXGroupListOnRelease(void *pSelf, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*ｸﾞﾙｰﾌﾟ一覧画面表示*/
	sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWSelectGroup_ScrNo);
	if (RET_CANCEL != sRet) {
		/*ｸﾞﾙｰﾌﾟ選択*/
		DMONFUNCOnEvent((unsigned long)DMN_SBX_SELGROUP);		/*ONｲﾍﾞﾝﾄ*/
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, wScrNo);
}

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SBXChangeStateOnRelease(void *pSelf, WORD wIndex)
{
	DMONFUNCOnEvent((unsigned long)(DMN_SBX_STAT1_1 + wIndex));		/*ONｲﾍﾞﾝﾄ*/
	DMONFUNCOffEvent((unsigned long)(DMN_SBX_STAT1_1 + wIndex));	/*OFFｲﾍﾞﾝﾄ*/
}

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽ-値変更ﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SBXChangeValueOnRelease(void *pSelf, WORD wIndex, WORD wScrNo)
{
	short	sRet = RET_CANCEL;
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*変更画面表示前処理*/
	sRet = DMONFUNCOnEvent((unsigned long)(DMN_SBX_CHGCH1 + wIndex));		/*ONｲﾍﾞﾝﾄ*/
	if (0 != sRet) {
		DMONFUNCOffEvent((unsigned long)(DMN_SBX_CHGCH1 + wIndex));		/*OFFｲﾍﾞﾝﾄ*/
		setEntryNo(0);
		/*CH種別選択画面表示*/
		sRet = GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWChangeValue_ScrNo);
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, wScrNo);

}

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽ-左ｽｸﾛｰﾙﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SBXScrollLeftOnRelease(void *pSelf)
{
	DMONFUNCOnEvent((unsigned long)DMN_SBX_SCRUP);		/*ONｲﾍﾞﾝﾄ*/
}

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽ-右ｽｸﾛｰﾙﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SBXScrollRightOnRelease(void *pSelf)
{
	DMONFUNCOnEvent((unsigned long)DMN_SBX_SCRDOWN);		/*ONｲﾍﾞﾝﾄ*/
}

/*
 *	<summary>		:ｽｲｯﾁﾎﾞｯｸｽ-ｸﾞﾙｰﾌﾟｺﾒﾝﾄﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	SBXGroupCommentOnRelease(void *pSelf, WORD wScrNo)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, wScrNo);
	/*ｸﾞﾙｰﾌﾟｺﾒﾝﾄ画面表示*/
	GWGetVmt(GScreen_VMT, GWGetScreen())->ModalGWindow(GWGetScreen(), GWGroupComment_ScrNo);
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, wScrNo);
}

/*---------------------------------------------------------------------------
	ﾓｰﾄﾞ変更
----------------------------------------------------------------------------*/
/*
 *	<summary>		:ﾓｰﾄﾞ変更-各ﾎﾞﾀﾝ押下ﾊﾝﾄﾞﾗ
 *	<parameter>		:
 *	<return>		:
 * 	<description>	:
 */
void	ModeChangeBtnOnRelease(void *pSelf, WORD wItem)
{
	unsigned long		ulFunc = 0;

	switch (wItem) {
	case DEVMON_MODE_RUN:
		ulFunc = DMN_MDWN_RUN;
		break;
	case DEVMON_MODE_MONITOR:
		ulFunc = DMN_MBWM_MON;
		break;
	case DEVMON_MODE_PROGRAM:
		ulFunc = DMN_MBWN_PRG;
		break;
	default:
		return;
		break;
	}
	DMONFUNCOnEvent(ulFunc);		/*ONｲﾍﾞﾝﾄ*/
}

