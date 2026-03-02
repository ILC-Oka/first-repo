/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#ifndef NB_V1
#include <types.h>
#endif
#include <string.h>

#include <finspdu.h>
#ifndef NB_V1
#include <FgwGenLib.h>
#endif
#include <FgwLog.h>
#include <FgwMsgLog.h>

#include "NtlkUnit.h"
#include "NspCommon.h"
#include "NtlkCommon.h"
#include "NtlkProfile.h"
#include "errmsg.h"
#ifdef NB_V1
#include "rut.h"
#endif

#define		cUSBPROFILE_ENTRYNAME	"USB"	/* 2008.12.16石原 */
#ifdef NB_V1
#define		cFGWPROFILE_MESSAGELOGENTRY	"MessageLog"
#endif

typedef const char *pCch;

extern pFinsNtlVarConvertTable gConvertTable;
extern FILE *_openPrivateProfile(pCch filename, char *mode);

static BOOL GetUnitInfo(pUnitLocalInfo pLocalInfo);
static BOOL GetNodeInfo(pUnitLocalInfo pLocalInfo);
static BOOL SetCOMParameter(pUnitSharedInfo pSharedInfo, char *entryValue);


/*************************************************************
 *  プロファイル読込処理
 *------------------------------------------------------------
 *  戻り値 : 正常 : TRUE
 *       異常 : FALSE
 **************************************************************/
BOOL ReadProfile(pUnitLocalInfo pLocalInfo)
{
	DBG_LOGP(("Ntlk: ReadProfile 1\n"));
	/* ユニット情報の取得 */
	if (GetUnitInfo(pLocalInfo) == FALSE) {
		return FALSE;
	}

#ifdef READ_CVTTBL_FROM_FILE	//NB_V1
	/* コンバート情報の取得 */
	if (GetConvInfo(pLocalInfo) == FALSE) {
		return FALSE;
	}
#endif

	DBG_LOGP(("Ntlk: ReadProfile 2\n"));
	/* 接続ノード情報の取得 */
	if (GetNodeInfo(pLocalInfo) == FALSE) {
		return FALSE;
	}

	DBG_LOGP(("Ntlk: ReadProfile done\n"));
	return TRUE;
}


/*************************************************************
 *  自ユニット番号取得処理
 *------------------------------------------------------------
 *  戻り値 : 正常 : ユニット番号
 *       異常 : -1
 *------------------------------------------------------------
 *  補足説明：ユニット番号は、mUNITID_MIN(1)～mUNITID_MAX(253)
 **************************************************************/
int GetMyUnitNumber(pUnitLocalInfo pLocalInfo)
{
	int nValue;					/* キーに対する値(数値)   */
	int nRet;					/* 戻り値         */
	pUnitLocalInfo ld = pLocalInfo;

  /*-------------------------------*/
	/* [UnitID]            */
	/* NTLK?=????           */
  /*-------------------------------*/
	nRet =
		FgwProfile_getUnitId(cFGWPROFILE_FILENAME, ld->cUnitProcName,
							 &nValue);
	if ((nRet == FALSE) || (nValue < mUNITID_MIN)
		|| (nValue > mUNITID_MAX)) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrUnitID, gLogForms, NULL, 0,
					  ld->cUnitProcName, (int) nValue);
#endif
		return -1;
	}
	return nValue;
}

/*************************************************************
 *  自ノード番号取得処理
 *------------------------------------------------------------
 *  戻り値 : 正常 : ノード番号
 *       異常 : -1
 *------------------------------------------------------------
 *  補足説明：ユニット番号は、mNODEID_MIN(1)～mNODEID_MAX(254)
 **************************************************************/
int GetMyNodeNumber(pUnitLocalInfo pLocalInfo)
{
	BYTE bySection[64];			/* .ini セクション名    */
	int nValue;					/* キーに対する値(数値)   */
	BYTE byValue[50];			/* キーに対する値(文字列) */
	int nRet;					/* 戻り値         */
	pUnitLocalInfo ld = pLocalInfo;

	/* セクション名の決定 */
	strcpy((char *) bySection, ld->cUnitProcName);
	strcat((char *) bySection, "/");
	strcat((char *) bySection, ld->cUnitProcName);

  /*-------------------------------*/
	/* [NTLK?]              */
	/* NodeId=????           */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_NTLK_NODEID,
							 cPROFILE_ENTRY_NODEID_DEFAULT,
							 (char *) byValue, sizeof(byValue),
							 cFGWPROFILE_FILENAME);
	nRet = FgwStringToNumeric((LPSTR) byValue, &nValue, 0);
	if (nRet == FALSE || nValue < mNODEID_MIN || nValue > mNODEID_MAX) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrNodeID, gLogForms, NULL, 0,
					  ld->cUnitProcName, (int) nValue);
#endif
		return -1;
	}
	return nValue;
}

/*************************************************************
 *  ユニット情報の取得処理
 *------------------------------------------------------------
 *  戻り値 : 正常 : TRUE
 *       異常 : FALSE
 **************************************************************/
static BOOL GetUnitInfo(pUnitLocalInfo pLocalInfo)
{
	BYTE bySection[64];			/* .ini セクション名    */
	int nValue;					/* キーに対する値(数値)   */
	BYTE byValue[50];			/* キーに対する値(文字列) */
	NETINFO NetInfo[cSCM_MAXSERVICES];	/* 32 */
	int nNetCnt;				/* 登録ネットワーク数   */
	int nRet;					/* 戻り値         */
	int i;
	pUnitLocalInfo ld = pLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;

  /*---------------------------*/
	/* for Message Log       */
  /*---------------------------*/
	sd->messageLog = FALSE;
	GetPrivateProfileString(ld->cUnitProcName, cFGWPROFILE_MESSAGELOGENTRY,
							"FALSE", (char *) byValue, sizeof(byValue),
							cFGWMSGPROFILE_FILENAME);
	if (strcmp((pCch) byValue, "TRUE") == 0) {
		if (FgwMsgLog_new() != 0) {
			FgwMsgLog_addCaptureUnit(sd->MyAddr.byUnitAddr);
			sd->messageLog = TRUE;
		}
	}

	/* セクション名の決定 */
	strcpy((char *) bySection, ld->cUnitProcName);
	strcat((char *) bySection, "/");
	strcat((char *) bySection, ld->cUnitProcName);

  /*-------------------------------*/
	/* [RouteTable]          */
	/* LocalNetworks=(?,MyUnitAddr)  */
  /*-------------------------------*/
	nNetCnt =
		Fins_getNetworkInfo(sd->hFinsReceiver, NetInfo, cSCM_MAXSERVICES);
	for (i = 0; i < nNetCnt; i++) {
		if (NetInfo[i].transport.byUnitAddr == sd->MyAddr.byUnitAddr) {
			sd->MyAddr.byNetAddr = NetInfo[i].transport.byNetAddr;
			break;
		}
	}
	if (i >= nNetCnt) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnNetID, gLogForms, NULL, 0,
					  ld->cUnitProcName, 0);
#endif
		sd->MyAddr.byNetAddr = 0;
	}

  /*-------------------------------*/
	/* [NTLK?]              */
	/* RutFINSAddr=????        */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_RUT_FINSADDR,
							 cPROFILE_ENTRY_NODATA, (char *) byValue,
							 sizeof(byValue), cFGWPROFILE_FILENAME);
	if (!strcmp((pCch) byValue, cPROFILE_ENTRY_NODATA)) {
		nNetCnt =
			Fins_getNetworkInfo(sd->hFinsReceiver, NetInfo,
								cSCM_MAXSERVICES);
	/*-------------------------------*/
		/* [NTLK?]              */
		/* RutName=????          */
	/*-------------------------------*/
		nRet =
			FgwProfile_getString((pCch) bySection, cPROFILE_RUT_NAME,
								 cPROFILE_ENTRY_RUTNAME_DEFAULT,
								 (char *) byValue, sizeof(byValue),
								 cFGWPROFILE_FILENAME);
		for (i = 0; i < nNetCnt; i++) {
			if (!strcmp(NetInfo[i].szName, (pCch) byValue)) {
				sd->RutAddr = NetInfo[i].transport;
				break;
			}
		}
		if (i >= nNetCnt) {
#ifdef __FGW_LOG_REPORT__
			FgwLog_report(ld->hLog, LOG_ERR, ErrNotExistRUTName, gLogForms,
						  NULL, 0, ld->cUnitProcName, byValue);
#endif
			return (FALSE);
		}
	} else {
		if (FgwString_convertStringToFinsaddress
			((char *) byValue, &sd->RutAddr, NULL, NULL) == FALSE) {
#ifdef __FGW_LOG_REPORT__
			FgwLog_report(ld->hLog, LOG_ERR, ErrNotExistRUTAddr, gLogForms,
						  NULL, 0, ld->cUnitProcName, byValue);
#endif
			return (FALSE);
		}
	}

/*<start> 2008.12.16石原 */
	/*-------------------------------*/
	/* [UnitID]                      */
	/* USB=????                      */
	/*-------------------------------*/
	nRet =	FgwProfile_getUnitId(
				cFGWMSGPROFILE_FILENAME,
				cUSBPROFILE_ENTRYNAME,
				&nValue);
	if ( !nRet ){
		nValue = 19;	/* デフォルトはNSシリーズのUSBunitIDを指定 */
	}
	sd->UsbAddr.byUnitAddr = nValue;
/*<end> 2008.12.16石原 */

  /*-------------------------------*/
	/* [NTLK?]              */
	/* NetTblPath=????         */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection,
							 cPROFILE_NTLK_PROTCOLTBLPATH,
							 cPROFILE_ENTRY_NODATA, (char *) byValue,
							 sizeof(byValue), cFGWPROFILE_FILENAME);
	if (!strcmp((pCch) byValue, cPROFILE_ENTRY_NODATA)) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnNetTblPath, gLogForms,
					  NULL, 0, ld->cUnitProcName, byValue);
#endif
		return (FALSE);
	}
	strcpy(sd->cProtocolFileName, (pCch) byValue);

#ifdef READ_CVTTBL_FROM_FILE	//変換テーブル（conbtbl.c FINS -> IOMAddress ConvertTable Type）は内部保持にするので不要な処理は削除
  /*-------------------------------*/
	/* [NTLK?]              */
	/* DataPath=????         */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_NTLK_DATAPATH,
							 cPROFILE_ENTRY_NODATA, (char *) byValue,
							 sizeof(byValue), cFGWPROFILE_FILENAME);
	if (!strcmp((pCch) byValue, cPROFILE_ENTRY_NODATA)) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnDataPath, gLogForms, NULL,
					  0, ld->cUnitProcName, byValue);
#endif
		return FALSE;
	}
	strcpy(sd->cNtlkConvFileName, (pCch) byValue);
#endif

  /*-------------------------------*/
	/* [NTLK?]              */
	/* ComSet=????           */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_NTLK_COMPARAM,
							 cPROFILE_ENTRY_COMMPARAM_DEFAULT,
							 (char *) byValue, sizeof(byValue),
							 cFGWPROFILE_FILENAME);
	/* ＣＯＭ通信設定情報の格納 */
	if (SetCOMParameter(sd, (char *) byValue) == FALSE) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnComParameter, gLogForms,
					  NULL, 0, ld->cUnitProcName, byValue);
#endif
		/* デフォルト設定 */
		SetCOMParameter(sd, cPROFILE_ENTRY_COMMPARAM_DEFAULT);
	}

  /*-------------------------------*/
	/* [NTLK?]             */
	/* TimeOut=????          */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_NTLK_TIMEOUT,
							 cPROFILE_ENTRY_TIMEOUT_DEFAULT,
							 (char *) byValue, sizeof(byValue),
							 cFGWPROFILE_FILENAME);
	nRet = FgwStringToNumeric((LPSTR) byValue, &nValue, 0);
	if (nRet == FALSE || nValue < 0) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnTimeOut, gLogForms, NULL,
					  0, ld->cUnitProcName, byValue);
#endif
		FgwStringToNumeric(cPROFILE_ENTRY_TIMEOUT_DEFAULT, &nValue, 0);
	}
	sd->timeOut = nValue;

  /*-------------------------------*/
	/* [NTLK?]                       *//* DTA */
	/* DTATimeOut=????               *//* DTA */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_NTLK_TTIMEOUT,
							 cPROFILE_ENTRY_TTIMEOUT_DEFAULT,
							 (char *) byValue, sizeof(byValue),
							 cFGWPROFILE_FILENAME);
	nRet = FgwStringToNumeric((LPSTR) byValue, &nValue, 0);
	if (nRet == FALSE || nValue < 0) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnTimeOut, gLogForms, NULL,
					  0, ld->cUnitProcName, byValue);
#endif
		FgwStringToNumeric(cPROFILE_ENTRY_TTIMEOUT_DEFAULT, &nValue, 0);
	}
	sd->TtimeOut = nValue;

  /*-------------------------------*/
	/* [NTLK?]             */
	/* RetryCnt=????         */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_NTLK_RETRYCNT,
							 cPROFILE_ENTRY_RETRYCNT_DEFAULT,
							 (char *) byValue, sizeof(byValue),
							 cFGWPROFILE_FILENAME);
	nRet = FgwStringToNumeric((LPSTR) byValue, &nValue, 0);
	if (nRet == FALSE || nValue < 0) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnRetryCount, gLogForms,
					  NULL, 0, ld->cUnitProcName, byValue);
#endif
		FgwStringToNumeric(cPROFILE_ENTRY_RETRYCNT_DEFAULT, &nValue, 0);
	}
	sd->retryMax = nValue;

  /*-------------------------------*/
	/* [NTLK?]             */
	/* RetryCnt2=????        */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_NTLK_RETRYCNT2,
							 cPROFILE_ENTRY_RETRYCNT2_DEFAULT,
							 (char *) byValue, sizeof(byValue),
							 cFGWPROFILE_FILENAME);
	nRet = FgwStringToNumeric((LPSTR) byValue, &nValue, 0);
	if (nRet == FALSE || nValue < 0) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnRetryCount, gLogForms,
					  NULL, 0, ld->cUnitProcName, byValue);
#endif
		FgwStringToNumeric(cPROFILE_ENTRY_RETRYCNT_DEFAULT, &nValue, 0);
	}
	sd->retryMax2 = nValue;

  /*-------------------------------*/
	/* [NTLK?]             */
	/* passPass=????         */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_NTLK_PASSPASS,
							 cPROFILE_ENTRY_PASSPASS_DEFAULT,
							 (char *) byValue, sizeof(byValue),
							 cFGWPROFILE_FILENAME);
	nRet = FgwStringToNumeric((LPSTR) byValue, &nValue, 0);
	if (nRet == FALSE || nValue < 0) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnRetryCount, gLogForms,
					  NULL, 0, ld->cUnitProcName, byValue);
#endif
		FgwStringToNumeric(cPROFILE_ENTRY_RETRYCNT_DEFAULT, &nValue, 0);
	}
	sd->passPass = nValue;

  /*-------------------------------*/
	/* [NTLK?]             */
	/* InitialRetryCnt=????      */
  /*-------------------------------*/
	nRet =
		FgwProfile_getString((pCch) bySection, cPROFILE_NTLK_INITIALRETRY,
							 cPROFILE_ENTRY_INITIALRETRY_DEFAULT,
							 (char *) byValue, sizeof(byValue),
							 cFGWPROFILE_FILENAME);
	FgwStringToNumeric((LPSTR) byValue, &nValue, 0);
	sd->initialRetryCnt = nValue;

	sd->ComResBuf.nodep = &(sd->NodeInfo[0]);

	return TRUE;
}

#ifdef READ_CVTTBL_FROM_FILE	//NB_V1
/*************************************************************
 *  コンバート情報の取得処理(for NTLink)
 *------------------------------------------------------------
 *  戻り値 : 正常 : TRUE
 *       異常 : FALSE
 **************************************************************/
BOOL GetConvInfo(pUnitLocalInfo pLocalInfo)
{
	FILE *fp;					/* コンバートファイル     */
	void *pData;				/* コンバート情報へのポインタ */
	tBigEndian wNumTables;		/* セクション数(PLC型式数)    */
	WORD wCnt;
	pFinsNtlVarConvertInfo pInfo;
	pUnitLocalInfo ld = pLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;

	/* コンバートファイルのオープン */
	if ((fp = _openPrivateProfile(sd->cNtlkConvFileName, "r+b")) == NULL) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnFileOpenConvertTable,
					  gLogForms, NULL, 0, ld->cUnitProcName, 0);
#endif
		return TRUE;
	}

	/* セクション数の取得(offset:0 size:2) */
	if (fread(&wNumTables, sizeof(WORD), 1, fp) < 1) {
		if (fp) {
			fclose(fp);
		}
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnFileReadConvertTable,
					  gLogForms, NULL, 0, ld->cUnitProcName, 0);
#endif
		return TRUE;
	}

	/* コンバート情報格納領域の確保 */
	pData =
		(void *) malloc(sizeof(tFinsNtlVarConvertInfo) *
						MAKESHORT(wNumTables.low,
								  wNumTables.high) + sizeof(WORD));
	if (pData != NULL) {
		gConvertTable = (pFinsNtlVarConvertTable) pData;
		gConvertTable->numTables =
			MAKESHORT(wNumTables.low, wNumTables.high);
		/* コンバートテーブルの先頭アドレス取得 */
		pInfo = (pFinsNtlVarConvertInfo) & gConvertTable->ConvertTable;

		/* コンバート情報の一括読出し */
		for (wCnt = 0; wCnt < gConvertTable->numTables; wCnt++, pInfo++) {
			/* セクション単位の読出し(1PLC型式単位) */
			if (fread(pInfo, sizeof(tFinsNtlVarConvertInfo), 1, fp) < 1) {
				gConvertTable->numTables = wCnt;
				break;
			}
		}
	} else {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnMallocConvertTable,
					  gLogForms, NULL, 0, ld->cUnitProcName, 0);
#endif
	}
	if (fp) {
		fclose(fp);
	}
	return TRUE;
}
#endif

/*************************************************************
 *  NTリンク接続先ノード情報の取得処理
 *------------------------------------------------------------
 *  戻り値 : 正常 : TRUE
 *       異常 : FALSE
 *------------------------------------------------------------
 *  補足説明：不正なFINSノード番号、号機番号、プロトコル名が
 *      ：存在した場合、そのノードは無効として処理を継続する。
 **************************************************************/
static BOOL GetNodeInfo(pUnitLocalInfo pLocalInfo)
{
	BYTE *tok;
	int line, d, cnt;
	BOOL bRet;
	pNodeInfo nodep;
	pUnitLocalInfo ld = pLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;

	int iHitFlg = FALSE;
	char buf[128];				/* 1 line max char  */
	char sec[128];
	FILE *fp;

	DBG_LOGP(("Ntlk: GetNodeInfo 0\n"));
	/* 初期化 */
	sd->nodeNum = 0;			/* initialize */
	nodep = (pNodeInfo) & (sd->NodeInfo[0]);
	memset(nodep, 0, (sizeof(tNodeInfo) * cNODE_MAX));

	DBG_LOGP(("Ntlk: GetNodeInfo 1 file=%s\n", sd->cProtocolFileName));
	/* ファイルのオープン(NTlkNetTbl.ini) */
	strcpy(sec, "[");
	strcat(sec, ld->cUnitProcName);
	strcat(sec, "]");
	if ((fp = _openPrivateProfile(sd->cProtocolFileName, "r")) == NULL) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnFileOpenNetworkTable,
					  gLogForms, NULL, 0, ld->cUnitProcName, 0);
#endif
		return TRUE;
	}

	DBG_LOGP(("Ntlk: GetNodeInfo 2\n"));
	/* セクションの存在確認 */
	line = 0;
	while (fgets(buf, sizeof(buf), fp) != NULL) {
		line++;
		if (strstr(buf, sec) != NULL) {
			iHitFlg = TRUE;
			break;
		}
	}

	DBG_LOGP(("Ntlk: GetNodeInfo 3 \n"));
	if (iHitFlg == FALSE) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING,
					  WarnNotExistSectionNetworkTable, gLogForms, NULL, 0,
					  ld->cUnitProcName, 0);
#endif
	} else {
		DBG_LOGP(("Ntlk: GetNodeInfo 4 \n"));
		/* 1ノード分のデータ取得 */
		cnt = 0;
		while (fgets(buf, sizeof(buf), fp) != NULL) {
			line++;
			DBG_LOGP(("Ntlk: GetNodeInfo 4a line=%d\n", line));
			/* 次セクション確認 */
			if (strchr(buf, '[') != NULL) {
				break;
			}

			DBG_LOGP(("Ntlk: GetNodeInfo 5 \n"));
			/* コメント行のスキップ */
			if (buf[0] == '\n' || buf[0] == '#' || buf[0] == ';')
				continue;

			DBG_LOGP(("Ntlk: GetNodeInfo 6 \n"));
			/* ＦＩＮＳノード番号取得 */
			tok = (BYTE *) strtok(buf, ",");
			if (tok == NULL) {
				continue;
			}
			DBG_LOGP(("Ntlk: GetNodeInfo 7 \n"));
			bRet = FgwStringToNumeric((LPSTR) tok, &d, 0);
			if ((bRet == FALSE) || (d < tNODEID_MIN) || (d > tNODEID_MAX)) {
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(ld->hLog, LOG_WARNING, WarnFinsNode,
							  gLogForms, NULL, 0, ld->cUnitProcName, line);
#endif
				continue;
			}
			nodep->finsNode = d;

			DBG_LOGP(("Ntlk: GetNodeInfo 8 \n"));
			/* プロトコル名称 */
			tok = (BYTE *) strtok(NULL, ",");
			if (tok == NULL)
				continue;
			DBG_LOGP(("Ntlk: GetNodeInfo 8a tok=%s \n", tok));
			if (!strcmp((pCch) tok, PROTOTYPE_NTLK_C)) {
				nodep->protocol = PROTOTYPE_NTLK_C_NUM;
			} else if (!strcmp((pCch) tok, PROTOTYPE_NTLK_CV)) {
				nodep->protocol = PROTOTYPE_NTLK_CV_NUM;
			} else if (!strcmp((pCch) tok, PROTOTYPE_NTLK_CS1)) {
				nodep->protocol = PROTOTYPE_NTLK_CS1_NUM;
			} else {
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(ld->hLog, LOG_WARNING, WarnProtocolType,
							  gLogForms, NULL, 0, ld->cUnitProcName, line);
#endif
				continue;
			}
			DBG_LOGP(("Ntlk: GetNodeInfo 9 \n"));
			/* 接続形態 */
			tok = (BYTE *) strtok(NULL, ",");
			if (tok == NULL)
				continue;
			if (!strcmp((pCch) tok, CONNECTION_TYPE_1)) {
				nodep->connectionType = CONNECTION_TYPE_1_NUM;
			} else if (!strcmp((pCch) tok, CONNECTION_TYPE_N)) {
				nodep->connectionType = CONNECTION_TYPE_N_NUM;
			} else {
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(ld->hLog, LOG_WARNING, WarnProtocolType,
							  gLogForms, NULL, 0, ld->cUnitProcName, line);
#endif
				continue;
			}

			DBG_LOGP(("Ntlk: GetNodeInfo 10 \n"));
			/* 号機番号 */
			tok = (BYTE *) strtok(NULL, ",");
			if (tok == NULL) {
				continue;
			}
			bRet = FgwStringToNumeric((LPSTR) tok, &d, 0);
			if ((bRet == FALSE) || (d < mGOKIID_MIN) || (mGOKIID_MAX < d)) {
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(ld->hLog, LOG_WARNING, WarnGokiNo, gLogForms,
							  NULL, 0, ld->cUnitProcName, line);
#endif
				continue;
			}
			if (nodep->connectionType == CONNECTION_TYPE_N_NUM) {
				nodep->goki = d;
			} else {
				nodep->goki = 0x7F;	/* ＮＴリンク１：１では号機番号を0～7以外にしておく */
			}

			DBG_LOGP(("Ntlk: GetNodeInfo 11 \n"));
			/* ＰＬＣ型式取得 */
			tok = (BYTE *) strtok(NULL, "\n");
			if (tok == NULL) {
				continue;
			}
			strcpy(nodep->controller, (pCch) tok);

			DBG_LOGP(("Ntlk: GetNodeInfo 12 \n"));
			/* ＰＬＣエリアサイズ取得(ノード単位) */
#ifdef NB_V1
//ここは NS-V2コードにする
			if (GetTablePoint(nodep) == FALSE) {
#else
			if (GetTablePoint(ld) == FALSE) {
#endif
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(ld->hLog, LOG_WARNING, WarnNotExistPLC,
							  gLogForms, NULL, 0, ld->cUnitProcName, line);
#endif
			}
			nodep++;
			DBG_LOGP(("Ntlk: GetNodeInfo 12a  \n"));
			if ((++cnt) >= cNODE_MAX) {
				break;
			}
		}
		DBG_LOGP(("Ntlk: GetNodeInfo 13 \n"));
		/* データ数の格納 */
		if (cnt == 0) {
			iHitFlg = FALSE;	/* no data  */
#ifdef __FGW_LOG_REPORT__
			FgwLog_report(ld->hLog, LOG_WARNING,
						  WarnNotExistDataNetworkTable, gLogForms, NULL, 0,
						  ld->cUnitProcName, 0);
#endif
		}
		sd->nodeNum = cnt;		/* number of node */
	}
	if (fp) {
		fclose(fp);
	}
	DBG_LOGP(("Ntlk: GetNodeInfo done \n"));
	return TRUE;
}

#ifdef NB_V1	//変換テーブル（conbtbl.c FINS -> IOMAddress ConvertTable Type）は内部保持にする
extern	tFinsNtlVarConvertInfoCS1	gCvtTblCS1;

//ここは NS-V2コードにする
/*************************************************************
 *  ＰＬＣエリアサイズ取得処理(ノード単位)
 *------------------------------------------------------------
 *  戻り値 : 正常 : TRUE
 *       異常 : FALSE
 **************************************************************/
BOOL GetTablePoint(pNodeInfo tNodep)
{
	pFinsNtlVarConvertInfo pInfo;
	WORD wCnt;

	if (tNodep == NULL)
		return FALSE;

#ifdef NB_V1
	rut_set_c_cscj(0);
#endif
	DBG_LOGP(("Ntlk: GetTablePoint 1 pAreaInfo=%p gConvertTable=%p \n", tNodep->pAreaInfo, gConvertTable));
	if (tNodep->pAreaInfo == NULL) {
		if ((void *) gConvertTable != NULL) {
			/* コンバートテーブルの取得 */
			pInfo = (pFinsNtlVarConvertInfo) & gConvertTable->ConvertTable;

			/* ＰＬＣ型式による検索(セクション検索) */
			for (wCnt = 0; wCnt < gConvertTable->numTables;
				 wCnt++, pInfo++) {
				DBG_LOGP(("Ntlk: GetTablePoint tNodep->controller=%s  pInfo->plcType=%s\n", tNodep->controller, (pCch) pInfo->plcType));
				if (!strcmp(tNodep->controller, (pCch) pInfo->plcType)) {	/* compare PLC type */
					/* コンバートテーブルへのポインタを設定 */
					tNodep->pAreaInfo = (void *) pInfo;	/* get current convert table pointer  */
					break;
				}
			}
		} else {
			return (FALSE);
		}
#ifdef NB_V1	//変換テーブル（conbtbl.c FINS -> IOMAddress ConvertTable Type）は内部保持にする
		if (tNodep->pAreaInfo == NULL) {
			if (!strcmp(tNodep->controller, (pCch) gCvtTblCS1.plcType)) {	/* compare PLC type */
				/* コンバートテーブルへのポインタを設定 */
				tNodep->pAreaInfo = (void *) &gCvtTblCS1;	/* get current convert table pointer  */
				rut_set_c_cscj(1);
			}
		}
#endif
	}
	return (TRUE);
}
#else
extern	tFinsNtlVarConvertInfoCS1	gCvtTblCS1;

// The table index defined in cnvtbl.c is less than the range of PLC code, so it must be converted.
// The same contents of conversion tables are merged to the table for the capital PLC type.
// Concretely, 0x10:C1000H、0x11:C2000H、0x12:C200H are merged into 0x13:CQM1
//        And, 0x22: CV2000 is merged into 0x21: CV1000
char cnvCode(char code)
{
	if ( (0x10 <= code) && (code <= 0x13) ) {
		return	0x13;
	}

	if ( 0x22 == code) {
		return	0x21;
	}

	return	code;
}

/*************************************************************
 *  get PLC Area Size(each by node)
 *   called from checker of PLC type in the response of C2 command.
 *------------------------------------------------------------
 *  Returns : OK : TRUE
 *            NG : FALSE
 **************************************************************/
BOOL GetTablePoint(pUnitLocalInfo pLocalInfo)
{
	pUnitLocalInfo ld = pLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;

	// The contents of NtlkCnvTbl.dat is merged into program as the structured constant data.

	DBG_LOGP(("Ntlk: GetTablePoint 1 sd->bPLCtype=%d\n", sd->bPLCtype));
	// The CS's table is separated from the other tables,
	// because the CS's has very big (96 entries) but the other's are maximum 32 entries.
	if ( sd->bPLCtype == 0x30 ) {
		// For CS(/CP/CJ) (only one table)
		sd->pAreaInfo = (void*) &gCvtTblCS1;
	}else{
		// For the other than CS(/CP/CJ), 12 tables exist each PLC types

		/* get Convert Table from FINS EventMemory Address to NTLK IOM Address */
		pFinsNtlVarConvertInfo	pInfo = (pFinsNtlVarConvertInfo) & gConvertTable->ConvertTable;
		char	code = cnvCode( sd->bPLCtype );
		WORD	wCnt;
		DBG_LOGP(("Ntlk: GetTablePoint 2 code=%d\n", code));

#if defined(DEBUG_PRINT_CONV_C) || defined(DEBUG_PRINT_CONV_CV)
		fprintf(stderr, "PLC_TYPE[%02X]>>[%02X](before)\n", sd->bPLCtype, code );
#endif
	
		DBG_LOGP(("Ntlk: GetTablePoint 3 gConvertTable->numTables =%d\n", gConvertTable->numTables));
		/* Search by PLC type */
		for ( wCnt = gConvertTable->numTables; wCnt--; pInfo++ ) {
			DBG_LOGP(("Ntlk: GetTablePoint 3a  code=%d pInfo->code=%d\n", code, pInfo->code));
			if ( code == pInfo->code ) {	/* compare PLC type */
				/* set the pointer to Conversion Table */
				DBG_LOGP(("Ntlk: GetTablePoint 4 pInfo =%p\n", pInfo));
				sd->pAreaInfo = (void *) pInfo;
#if defined(DEBUG_PRINT_CONV_C) || defined(DEBUG_PRINT_CONV_CV)
				fprintf(stderr, "PLC_TYPE[%02X]==[%02X][%s] \n", code, pInfo->code, (pCch) pInfo->plcType );
#endif
				break;
			}
		}
	}

	return TRUE;
}
#endif

/*************************************************************
 *  ＣＯＭ通信設定情報の格納
 *------------------------------------------------------------
 *  戻り値 : 正常 : TRUE
 *       異常 : FALSE
 **************************************************************/
static BOOL SetCOMParameter(pUnitSharedInfo pSharedInfo, char *pComStr)
{
	char *tok;
	int nBaudRate;
	int nDataBits;
	int nStopBits;
	int nParity;
	pUnitSharedInfo sd = pSharedInfo;

	tok = (char *) strtok(pComStr, ",");
	if (tok == NULL)
		return (FALSE);

	/* 9600,7,2,E など */
	if (!FgwStringToNumeric(tok, &nBaudRate, 0))
		return (FALSE);

	tok = (char *) strtok(NULL, ",");
	if (!FgwStringToNumeric(tok, &nDataBits, 0))
		return (FALSE);

	tok = (char *) strtok(NULL, ",");
	if (!FgwStringToNumeric(tok, &nStopBits, 0))
		return (FALSE);

	tok = (char *) strtok(NULL, ",");
	nParity = *tok;

	sd->ComStat.baudRate = nBaudRate;
	sd->ComStat.dataBits = nDataBits;
	sd->ComStat.stopBits = nStopBits;
	sd->ComStat.parity = nParity;

	return (TRUE);
}

tFgwLogMessageForm gLogForms[] = {
	{ErrArgment, "[%s] Error : Argument mismatch.(argc = %d, argv[0] = %s)"}
	,
	{ErrUnitID, "[%s] Error : my UnitID (%d)"}
	,
	{ErrNodeID, "[%s] Error : my NodeID (%d)"}
	,
	{ErrFinsNew, "[%s] Error : Fins_new failed.(%s)"}
	,
	{ErrConnectRut, "[%s] Error : It didn't connect with RUT."}
	,
	{ErrConnectSend,
	 "[%s] Error : It failed to the transmission of connect (to Rut)."}
	,
	{ErrDisConnectRut, "[%s] Error : It didn't disconnect with RUT."}
	,
	{ErrDisConnectSend,
	 "[%s] Error : It failed to the transmission of disconnect (to Rut)."}
	,
	{ErrSetComParam,
	 "[%s] Error : A communication condition wasn't set up."}
	,
	{ErrSetComParamSend,
	 "[%s] Error : It failed to the transmission of setcomparam (to Rut)."}
	,
	{ErrFinsNet, "[%s] Error : Fins_changeNetworkProvider failed."}
	,
	{ErrSetPriority, "[%s] Error : Fgw_setPriority failed."}
	,
	{ErrNotExistUnit, "[%s] Error : Not exist unit."}
	,
	{ErrNotExistRUTName, "[%s] Error : Not exist RemoteUART.(Name:%s)"}
	,
	{ErrNotExistRUTAddr, "[%s] Error : Not exist RemoteUART.(Addr:%s)"}
	,
	{ErrLogFgwShmem_new, "[%s] Error : FgwShmem_new faild."}
	,
	{WarnMallocConvertTable,
	 "[%s] Warning : No RAM available(malloc ConvertTable)."}
	,
	{WarnNotExistSectionNetworkTable,
	 "[%s] Warning : Section is not registered to Network Table"}
	,
	{WarnNotExistDataNetworkTable,
	 "[%s] Warning : The node is not registered to Network Table"}
	,
	{WarnFileOpenConvertTable,
	 "[%s] Warning : convert table don't exist, or don't open."}
	,
	{WarnFileReadConvertTable,
	 "[%s] Warning : convert table can't read. (section num)"}
	,
	{WarnFileOpenNetworkTable,
	 "[%s] Warning : NetTable don't exist, or don't open."}
	,
	{WarnComParameter, "[%s] Warning : The COM parameter is wrong.(%s)"}
	,
	{WarnNetTblPath, "[%s] Warning : Not found NetTblPath section."}
	,
	{WarnDataPath, "[%s] Warning : Not found DataPath section."}
	,
	{WarnNetID, "[%s] Warning : my NetID.(%d)"}
	,
	{WarnTimeOut, "[%s] Warning : Timeout value (%s)"}
	,
	{WarnRetryCount, "[%s] Warning : Retry count (%s)"}
	,
	{WarnRetryOver, "[%s] Warning : Retry count over. (%d)"}
	,
	{WarnRecvSignal, "[%s] Warning : receive signal"}
	,
	{WarnFinsNode, "[%s] Warning : to FinsNode address(line:%d)"}
	,
	{WarnGokiNo,
	 "[%s] Warning : Goki number don't convert to numeric(line:%d)"}
	,
	{WarnProtocolType,
	 "[%s] Warning : Protocol type don't defined.(line:%d)"}
	,
	{WarnNotExistPLC, "[%s] Warning : PLC type don't defined.(line:%d)"}
	,
	{WarnNodeDuplicate,
	 "[%s] Warning : FinsNode address already used.(NodeID = %d)"}
	,
	{WarnAppNotifyCode,
	 "[%s] Warning : It didn't understand notify code.(AppNotify Code = 0x%X)"}
	,
	{WarnDispID,
	 "[%s] Warning : It didn't understand dispID.(DispID = 0x%X)"}
	,
	{WarnResponseFinsSend,
	 "[%s] Warning : It failed to the transmission of fins response (to App)."}
	,
	{WarnDelimitorSend,
	 "[%s] Warning : It failed to the transmission of Delimitor (to Rut)."}
	,
	{WarnCommandSend,
	 "[%s] Warning : It failed to the transmission of command (to Rut)."}
	,
	{WarnAbortCommandSend,
	 "[%s] Warning : It failed to the transmission of Abort command (to Rut)."}
	,
	{InfoStartReceiver, "[%s] Info : start to running."}
	,
	{InfoConnectRut, "[%s] Info : It connected with RUT."}
	,
	{InfoSetComParam, "[%s] Info : A communication condition was set up."}
	,
	{InfoDisconnectRut, "[%s] Info : It disconnected with RUT."}
	,
	{InfoRecvFins, "[%s] Info : FINS message was received."}
	,
	{InfoSendFins, "[%s] Info : FINS message was transmitted."}
	,
	{InfoRecvSerial, "[%s] Info : Serial message was received."}
	,
	{InfoSendSerial, "[%s] Info : Serial message was transmitted."}
	,
	{InfoConvFinsToSerial,
	 "[%s] Info : FINS message was transformed into serial message."}
	,
	{InfoStopReceiver, "[%s] Info : stop to running."}
	,
	{InfoAppNotify, "[%s] Info : AppNotify message was received."}
	,
	{InfoAppNotifyConnected,
	 "[%s] Info : AppNotify(Connected) message was received."}
	,
	{InfoAppNotifyDisconnected,
	 "[%s] Info : AppNotify(Disconnected) message was received."}
	,
	{InfoAppNotifyLinestat,
	 "[%s] Info : AppNotify(Linestat) message was received.(Param2 = 0x%X)"}
	,
	{InfoAppNotifyNTLKError,
	 "[%s] Info : AppNotify(NTLKError) message was received.(ErrorCode = 0x%X)"}
	,
	{eLogEnd, NULL}
};
