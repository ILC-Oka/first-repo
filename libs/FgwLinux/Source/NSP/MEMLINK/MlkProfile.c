/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <sys/types.h>
#include <string.h>

#include <finspdu.h>
#include <FgwGenlib.h>
#include <FgwLog.h>
#include <FgwMsgLog.h>
#include <FgwProfile.h>

#include "MlkUnit.h"
#include "NspCommon.h"
#include "MlkCommon.h"
#include "MlkProfile.h"
#include "errmsg.h"

//NS-V2ベースに置き換え

static BOOL GetUnitInfo(pUnitLocalInfo pLocalInfo);
static BOOL SetCOMParameter(pUnitSharedInfo	pSharedInfo, char *pComStr);

/*************************************************************
 *	プロファイル読込処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 **************************************************************/
BOOL ReadProfile(
	pUnitLocalInfo pLocalInfo
	)
{
	/* ユニット情報の取得 */
	if ( GetUnitInfo( pLocalInfo ) == FALSE ) {
		return ( FALSE );
	}



	return ( TRUE );
}


/*************************************************************
 *	自ユニット番号取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : ユニット番号
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：ユニット番号は、mUNITID_MIN(1)～mUNITID_MAX(253)
 **************************************************************/
int GetMyUnitNumber(
	pUnitLocalInfo pLocalInfo
	)
{
	int		nValue;				/* キーに対する値(数値)		*/
	int		nRet;				/* 戻り値					*/
	pUnitLocalInfo	ld = pLocalInfo;

	/*-------------------------------*/
	/* [UnitID] 					 */
	/* MLK?=????					 */
	/*-------------------------------*/
	nRet = FgwProfile_getUnitId (
		cFGWPROFILE_FILENAME,
		ld->cUnitProcName,
		&nValue);
	if ( nRet == FALSE || nValue < mUNITID_MIN || nValue > mUNITID_MAX ) {
		FgwLog_report( ld->hLog, LOG_ERR, ErrUnitID, gLogForms ,NULL, 0 , ld->cUnitProcName ,(int)nValue);
		return -1;
	}
	return( nValue );
}

/*************************************************************
 *	自ノード番号取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : ノード番号
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：ユニット番号は、mNODEID_MIN(1)～mNODEID_MAX(254)
 **************************************************************/
int GetMyNodeNumber(
	pUnitLocalInfo pLocalInfo
	)
{
	BYTE	bySection[64];		/* .ini セクション名		*/
	int		nValue;				/* キーに対する値(数値)		*/
	BYTE	byValue[50];		/* キーに対する値(文字列)	*/
	int		nRet;				/* 戻り値					*/
	pUnitLocalInfo	ld = pLocalInfo;

	/* セクション名の決定 */
	strcpy( bySection, ld->cUnitProcName );

	/*-------------------------------*/
	/* [MLK?]						 */
	/* NodeId=????					 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MLK_NODEID, cPROFILE_ENTRY_NODEID_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if ( nRet == FALSE || nValue < mNODEID_MIN || nValue > mNODEID_MAX ) {
		FgwLog_report( ld->hLog, LOG_ERR, ErrNodeID, gLogForms ,NULL, 0 , ld->cUnitProcName ,(int)nValue );
		return ( -1 );
	}
	return ( nValue );
}


/****************************************************************************/
/*モジュール名称: GetUnitInfo			 									*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 設定ファイルからユニット情報を取り出す					*/
/*呼 出 し 形 式: #include		<mlkque.h>									*/
/*				: BOOL GetUnitInfo( pUnitLocalInfo pLocalInfo ) ;			*/
/*--------------------------------------------------------------------------*/
/*引		  数: pUnitLocalInfo pLocalInfo ユニットの情報					*/
/*リ タ ー ン 値: BOOL	 TRUE	   正常終了									*/
/*						 FALSE	   異常終了									*/
/*機		  能: ユニット情報を取り出す取得								*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) セクション名を取り出す								*/
/*				  (2) ネットワーク情報を取り出す							*/
/*				  (3) 自分ユニット情報を取り出す							*/
/*				  (4) RUTのFINSアドレスを取り出す。							*/
/*				  (5) 通信設定情報を取り出す。								*/
/*				  (6) タイムアウト時間を取り出す。							*/
/*				  (7) 再試行回数を取り出す。								*/
/*				  (8) 通知開始アドレス(WORD、BIT)を取り出す					*/
/*				  (9) フロー制御の方法を取り出す							*/
/*				  (10) レスポンスの有無を取り出す。i						*/
/*				  (11) (2)～(10)まで正常に設定ファイルから取出せない場合は	*/
/*					   既定値を採用する										*/
/*				: 															*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: pLocalInfo		ユニット情報							*/
/*				: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static BOOL GetUnitInfo(
	pUnitLocalInfo pLocalInfo
	)
{
	BYTE	bySection[64];		/* .ini セクション名		*/
	int		nValue;				/* キーに対する値(数値)		*/
	BYTE	byValue[50];		/* キーに対する値(文字列)	*/
	NETINFO	NetInfo[cSCM_MAXSERVICES]; /* 32 */
	int 	nNetCnt;			/* 登録ネットワーク数		*/
	int		nRet;				/* 戻り値					*/
	int 	i;
	pUnitLocalInfo	ld = pLocalInfo;
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	DBG_LOGP(("MEMLINK: GetUnitInfo 1\n" ));
	/*---------------------------*/
	/* for Message Log           */
	/*---------------------------*/
	sd->messageLog = FALSE;
	GetPrivateProfileString(
			ld->cUnitProcName,
			cFGWPROFILE_MESSAGELOGENTRY,
			"FALSE",
			byValue,
			sizeof(byValue),
			cFGWMSGPROFILE_FILENAME
			);
	if ( strcmp(byValue, "TRUE") == 0 ) {
		if ( FgwMsgLog_new() != NULL ) {
			FgwMsgLog_addCaptureUnit(sd->MyAddr.byUnitAddr);
			sd->messageLog = TRUE;
		}
	}

	/* セクション名の決定 */
	strcpy( bySection, ld->cUnitProcName );
	strcat( bySection, "/" );
	strcat( bySection, ld->cUnitProcName );

	DBG_LOGP(("MEMLINK: GetUnitInfo bySection=%s\n", bySection ));
	/*-------------------------------*/
	/* [RouteTable] 				 */
	/* LocalNetworks=(?,MyUnitAddr)  */
	/*-------------------------------*/
	nNetCnt = Fins_getNetworkInfo( sd->hFinsReceiver, NetInfo, cSCM_MAXSERVICES );
	for( i = 0; i < nNetCnt; i++ ){
		if ( NetInfo[i].transport.byUnitAddr == sd->MyAddr.byUnitAddr ){
			sd->MyAddr.byNetAddr = NetInfo[i].transport.byNetAddr;
			break;
		}
	}
	if( i >= nNetCnt ) {
		FgwLog_report( ld->hLog, LOG_WARNING, WarnNetID, gLogForms ,NULL, 0 , ld->cUnitProcName , 0 );
		sd->MyAddr.byNetAddr = 0;
	}

	/*-------------------------------*/
	/* [MLK?]						 */
	/* RutFINSAddr=???? 			 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_RUT_FINSADDR, cPROFILE_ENTRY_NODATA,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	if(!strcmp(byValue, cPROFILE_ENTRY_NODATA)){
		nNetCnt = Fins_getNetworkInfo( sd->hFinsReceiver, NetInfo, cSCM_MAXSERVICES);
		/*-------------------------------*/
		/* [MLK?]						 */
		/* RutName=????					 */
		/*-------------------------------*/
		nRet = FgwProfile_getString( bySection,
				cPROFILE_RUT_NAME, cPROFILE_ENTRY_NODATA,
				byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
		for ( i = 0; i < nNetCnt; i++ ){
			DBG_LOGP(("MEMLINK: NetInfo[%d].szName=%s byValue=%s \n", i, NetInfo[i].szName, byValue ));
			if(!strcmp(NetInfo[i].szName, byValue)){
				sd->RutAddr = NetInfo[i].transport;
				break;
			}
		}
		if( i >= nNetCnt ) {
			FgwLog_report( ld->hLog, LOG_ERR, ErrNotExistRUTName, gLogForms, NULL , 0 , ld->cUnitProcName, byValue );
			DBG_LOGP(("MEMLINK: GetUnitInfo err 2\n" ));
			return( FALSE );
		}
	} else {
		if(FgwString_convertStringToFinsaddress(byValue, &sd->RutAddr, NULL, NULL) == FALSE){
			FgwLog_report( ld->hLog, LOG_ERR, ErrNotExistRUTAddr, gLogForms, NULL ,0 , ld->cUnitProcName, byValue );
			DBG_LOGP(("MEMLINK: GetUnitInfo err 3\n" ));
			return( FALSE );
		}
	}


	DBG_LOGP(("MEMLINK: do ComSet=???? \n" ));

	/*-------------------------------*/
	/* [MLK?]						 */
	/* ComSet=????					 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MLK_COMPARAM, cPROFILE_ENTRY_COMMPARAM_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	/* ＣＯＭ通信設定情報の格納 */
	if( SetCOMParameter( sd, byValue ) == FALSE ){
		FgwLog_report( ld->hLog, LOG_WARNING, WarnComParameter, gLogForms ,NULL, 0 , ld->cUnitProcName ,byValue );
		/* デフォルト設定 */
		SetCOMParameter( sd, cPROFILE_ENTRY_COMMPARAM_DEFAULT );
	}

	DBG_LOGP(("MEMLINK: do TimeOut=???? \n" ));
	/*-------------------------------*/
	/* [MLK?]						 */
	/* TimeOut=???? 				 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
		cPROFILE_MLK_TIMEOUT, cPROFILE_ENTRY_TIMEOUT_DEFAULT,
		byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if ( nRet == FALSE || nValue < 0 ) {
		FgwLog_report( ld->hLog, LOG_WARNING, WarnTimeOut, gLogForms ,NULL, 0 , ld->cUnitProcName, byValue );
		FgwStringToNumeric( cPROFILE_ENTRY_TIMEOUT_DEFAULT, &nValue, 0 );
	}
	sd->timeOut = nValue;

	/*-------------------------------*/
	/* [MLK?]						 */
	/* RetryCnt=????				 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MLK_RETRYCNT, cPROFILE_ENTRY_RETRYCNT_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if ( nRet == FALSE || nValue < 0 ) {
		FgwLog_report( ld->hLog, LOG_WARNING, WarnRetryCount, gLogForms ,NULL, 0 , ld->cUnitProcName , byValue );
		FgwStringToNumeric( cPROFILE_ENTRY_RETRYCNT_DEFAULT, &nValue, 0 );
	}
	sd->retryMax = nValue;

	/*-------------------------------*/
	/* [MLK?]						 */
	/* SBNotify =???				 */
	/*-------------------------------*/

	nRet = FgwProfile_getString( bySection,
	   cPROFILE_MLK_SBNOTIFY, cPROFILE_ENTRY_SBNOTIFY_DEFAULT,
	   byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	 nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	 if ( nRet == FALSE || nValue < 0 ) {
	  FgwLog_report( ld->hLog, LOG_WARNING,WarnSBNotify, gLogForms ,NULL, 0 , ld->cUnitProcName , byValue );
	  FgwStringToNumeric( cPROFILE_ENTRY_SBNOTIFY_DEFAULT, &nValue, 0 );
	 }
	 sd->SBNotify = nValue;

	/*-------------------------------*/
	/* [MLK?]						 */
	/* SWNotify =???				 */
	/*-------------------------------*/

	 nRet = FgwProfile_getString( bySection,
	   cPROFILE_MLK_SWNOTIFY, cPROFILE_ENTRY_SWNOTIFY_DEFAULT,
	   byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	 nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	 if ( nRet == FALSE || nValue < 0 ) {
	  FgwLog_report( ld->hLog, LOG_WARNING,WarnSWNotify, gLogForms ,NULL, 0 , ld->cUnitProcName , byValue );
	  FgwStringToNumeric( cPROFILE_ENTRY_SWNOTIFY_DEFAULT, &nValue, 0 );
	 }
	 sd->SWNotify = nValue;

	/*-------------------------------*/
	/* [MLK?]						 */
	/* FlowControl =??? 			 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MLK_FLOWCTR, cPROFILE_ENTRY_FLOWCTR_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	if ((byValue[0] == 'H') && (byValue[1] == 'a') &&
		(byValue[2] == 'r') && (byValue[3] == 'd')) {
		nValue = FLOWCTR_HARD;
	}
	else if ((byValue[0] == 'S') && (byValue[1] == 'o') &&
			(byValue[2] == 'f') && (byValue[3] == 't')) {
		nValue = FLOWCTR_SOFT;
	}
	else {
		nValue = FLOWCTR_NONE;		/* default */
	}

	if ( nRet == FALSE ) {
		FgwLog_report( ld->hLog, LOG_WARNING,WarnFlowControl, gLogForms ,NULL, 0 , ld->cUnitProcName , byValue );
		nValue = FLOWCTR_NONE;
	}
	sd->FlowControl = nValue;

	/*-------------------------------*/
	/* [MLK?]						 */
	/* Response =???				 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MLK_RESPONSE, cPROFILE_ENTRY_RESPONSE_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	if ((byValue[0] == 'Y') && (byValue[1] == 'e') && (byValue[2] == 's')) {
		nValue = TRUE;
	}
	else {
		nValue = FALSE;		/* default	*/
	}

	if ( nRet == FALSE ) {
		FgwLog_report( ld->hLog, LOG_WARNING,WarnResponse, gLogForms ,NULL, 0 , ld->cUnitProcName , byValue );
		nValue = FALSE;
	}
	 sd->Response = nValue;

	DBG_LOGP(("MEMLINK: done GetUnitInfo\n" ));
	return(TRUE);
}




/*************************************************************
 *	ＣＯＭ通信設定情報の格納
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 **************************************************************/
static BOOL SetCOMParameter(
	pUnitSharedInfo	pSharedInfo,
	char *pComStr
	)
{
	char	*tok;
	int 	i;
	int		nBaudRate;
	int		nDataBits;
	int 	nStopBits;
	int		nParity;
	BOOL	bErr = FALSE;
	pUnitSharedInfo	sd = pSharedInfo;

	tok = (char *)strtok(pComStr, ",");
	if( tok == NULL )
		return ( FALSE );

	/* 9600,7,2,E など */
	if( !FgwStringToNumeric(tok, &nBaudRate, 0) )
		return ( FALSE );

	tok = (char *)strtok(NULL, ",");
	if( !FgwStringToNumeric(tok, &nDataBits, 0) )
		return ( FALSE );

	tok = (char *)strtok(NULL, ",");
	if( !FgwStringToNumeric(tok, &nStopBits, 0) )
		return ( FALSE );

	tok = (char *)strtok(NULL, ",");
	nParity = *tok;

	sd->ComStat.baudRate = nBaudRate;
	sd->ComStat.dataBits = nDataBits;
	sd->ComStat.stopBits = nStopBits;
	sd->ComStat.parity = nParity;

	return ( TRUE );
}


