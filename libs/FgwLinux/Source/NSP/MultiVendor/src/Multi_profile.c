/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <sys/types.h>
#include <string.h>

#include <finspdu.h>
#include <FgwGenlib.h>
#include <FgwLog.h>
#include <FgwProfile.h>

#include "Multi_Unit.h"
#include "Multi_Common.h"
#include "Multi_Profile.h"
#include "errmsg.h"

#include "FgwMsgLog.h"

// extern variables
extern pFinsMultiVarConvertTable	gConvertTable;	/* pointer for convert table(MULTI)	*/
extern int							gDeviceNo;


static	BOOL	Multi_GetUnitInfo( void );

static	BOOL	Multi_SetCOMParameter( char *entryValue );


/*************************************************************
 *	プロファイル読込処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 **************************************************************/
BOOL Multi_ReadProfile( void )
{
	/* ユニット情報の取得 */
	if ( Multi_GetUnitInfo() == FALSE ) {
		return ( FALSE );
	}

	return ( TRUE );
}


void Multi_GetMySection( char* mySection )
{
	strcpy( mySection, ld.cUnitProcName );
	strcat( mySection, "/" );
	strcat( mySection, ld.cUnitProcName );
}

/*************************************************************
 *	自ユニット番号取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : ユニット番号
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：ユニット番号は、mUNITID_MIN(1)〜mUNITID_MAX(253)
 **************************************************************/
int Multi_GetMyUnitNumber( void )
{
	int		nValue;				/* キーに対する値(数値)		*/
	int		nRet;				/* 戻り値					*/

	/*-------------------------------*/
	/* [UnitID] 					 */
	/* HLK?=????					 */
	/*-------------------------------*/
	nRet = FgwProfile_getUnitId (
		cFGWPROFILE_FILENAME,
		ld.cUnitProcName,
		&nValue);

	if ( nRet == FALSE || nValue < mUNITID_MIN || nValue > mUNITID_MAX ) {
		FgwLog_report( ld.hLog, LOG_ERR, ErrUnitID, gLogForms ,NULL, 0 , ld.cUnitProcName ,(int)nValue);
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
 *	補足説明：ユニット番号は、mNODEID_MIN(1)〜mNODEID_MAX(254)
 **************************************************************/
int Multi_GetMyNodeNumber( void )
{
	char	bySection[64];		/* .ini セクション名		*/
	char	byValue[50];		/* キーに対する値(文字列)	*/
	int		nValue;				/* キーに対する値(数値)		*/
	int		nRet;				/* 戻り値					*/

	/* セクション名の決定 */
	Multi_GetMySection( bySection );

	/*-------------------------------*/
	/* [HLK?]						 */
	/* NodeId=????					 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MULTI_NODEID, cPROFILE_ENTRY_NODEID_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if ( nRet == FALSE || nValue < mNODEID_MIN || nValue > mNODEID_MAX ) {
		FgwLog_report( ld.hLog, LOG_ERR, ErrNodeID, gLogForms ,NULL, 0 , ld.cUnitProcName ,(int)nValue );
		return ( -1 );
	}
	return ( nValue );
}

/*************************************************************
 *	ユニット情報の取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 **************************************************************/
static BOOL Multi_GetUnitInfo(void)
{
	char	bySection[64];		/* .ini セクション名		*/
	char	byValue[50];		/* キーに対する値(文字列)	*/
	int		nValue;				/* キーに対する値(数値)		*/
	NETINFO	NetInfo[cSCM_MAXSERVICES]; /* 32 */
	int 	nNetCnt;			/* 登録ネットワーク数		*/
	int		nRet;				/* 戻り値					*/
	int 	i;

#define		cFGWPROFILE_MESSAGELOGENTRY		"MsgLog"	// TODO: linux 

	/*---------------------------*/
	/* for Message Log			 */
	/*---------------------------*/
	sd.messageLog = FALSE;
	GetPrivateProfileString(
			ld.cUnitProcName,
			cFGWPROFILE_MESSAGELOGENTRY,
			"FALSE",
			byValue,
			sizeof(byValue),
			cFGWMSGPROFILE_FILENAME
			);
	if ( strcmp(byValue, "TRUE") == 0 ) {
		if ( FgwMsgLog_new() != NULL ) {
			FgwMsgLog_addCaptureUnit(sd.MyAddr.byUnitAddr);
			sd.messageLog = TRUE;
		}
	}

	/* セクション名の決定 */
	Multi_GetMySection( bySection );

	/*-------------------------------*/
	/* [RouteTable] 				 */
	/* LocalNetworks=(?,MyUnitAddr)  */
	/*-------------------------------*/
	nNetCnt = Fins_getNetworkInfo( sd.hFinsReceiver, NetInfo, cSCM_MAXSERVICES );
	for( i = 0; i < nNetCnt; i++ ){
		if ( NetInfo[i].transport.byUnitAddr == sd.MyAddr.byUnitAddr ){
			sd.MyAddr.byNetAddr = NetInfo[i].transport.byNetAddr;
			break;
		}
	}
	if( i >= nNetCnt ) {
		FgwLog_report( ld.hLog, LOG_WARNING, WarnNetID, gLogForms ,NULL, 0 , ld.cUnitProcName , 0 );
		sd.MyAddr.byNetAddr = 0;
	}

	/*-------------------------------*/
	/* [HLK?]						 */
	/* NetTblPath=????				 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MULTI_NETTBLPATH, cPROFILE_ENTRY_NODATA,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME);
	if(!strcmp(byValue, cPROFILE_ENTRY_NODATA)){
		FgwLog_report( ld.hLog, LOG_WARNING, WarnNetTblPath, gLogForms ,NULL, 0 , ld.cUnitProcName ,byValue );
	}
	strcpy(	sd.cNetTblFileName, byValue );

	/*-------------------------------*/
	/* [HLK?]						 */
	/* ComSet=????					 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MULTI_COMPARAM, cPROFILE_ENTRY_COMMPARAM_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	/* ＣＯＭ通信設定情報の格納 */
	if( Multi_SetCOMParameter( byValue ) == FALSE ){
		FgwLog_report( ld.hLog, LOG_WARNING, WarnComParameter, gLogForms ,NULL, 0 , ld.cUnitProcName ,byValue );
		/* デフォルト設定 */
		Multi_SetCOMParameter( cPROFILE_ENTRY_COMMPARAM_DEFAULT );
	}

	/*-------------------------------*/
	/* [HLK?]						 */
	/* TimeOut=???? 				 */
	/*-------------------------------*/
	nRet = GetPrivateProfileString( cPROFILE_SYSTEMFILE_COM, cPROFILE_MULTI_TIMEOUT, cPROFILE_ENTRY_TIMEOUT_DEFAULT, byValue, sizeof(byValue), cPROFILE_SYSTEMFILE_PATH );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if ( nRet == FALSE || nValue < 0 ) {
		FgwLog_report( ld.hLog, LOG_WARNING, WarnTimeOut, gLogForms ,NULL, 0 , ld.cUnitProcName, byValue );
		FgwStringToNumeric( cPROFILE_ENTRY_TIMEOUT_DEFAULT, &nValue, 0 );
	}
#if 0	/* 単位をmsecに変更＆100msec調整 2006.07.04 nomura@TCS */
	sd.timeOut = nValue;
#else
	sd.timeOut = cPROFILE_TIMEOUT_MCR( nValue );
#endif

	/*-------------------------------*/
	/* [HLK?]						 */
	/* RetryCnt=????				 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MULTI_RETRYCNT, cPROFILE_ENTRY_RETRYCNT_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if ( nRet == FALSE || nValue < 0 ) {
		FgwLog_report( ld.hLog, LOG_WARNING, WarnRetryCount, gLogForms ,NULL, 0 , ld.cUnitProcName , byValue );
		FgwStringToNumeric( cPROFILE_ENTRY_RETRYCNT_DEFAULT, &nValue, 0 );
	}
	sd.retryMax = nValue;

	/*-------------------------------*/
	/* [HLK?]						*/
	/* InitialRetryCnt=???? 		 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_MULTI_INITIALRETRY, cPROFILE_ENTRY_INITIALRETRY_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	FgwStringToNumeric( byValue, &nValue, 0 );
	sd.initialRetryCnt = nValue;

	return(TRUE);
}

/*************************************************************
 *	ＣＯＭ通信設定情報の格納
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 **************************************************************/
static BOOL Multi_SetCOMParameter(
	char *pComStr
	)
{
	char	*tok;
	int		nBaudRate;
	int		nDataBits;
	int 	nStopBits;
	int		nParity;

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

	sd.ComStat.baudRate = nBaudRate;
	sd.ComStat.dataBits = nDataBits;
	sd.ComStat.stopBits = nStopBits;
	sd.ComStat.parity = nParity;

	return ( TRUE );
}

/*************************************************************
 *	自ユニット種別を取得(MultiVendor対応)処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : 自ユニット種別
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：自ユニット種別で、参照するFuncTableを区分する
 **************************************************************/
int Multi_GetMyUnitKind(void)
{
	char	bySection[64];		/* .ini セクション名		*/
	char	byValue[50];		/* キーに対する値(文字列)	*/

	/* セクション名の決定 */
	Multi_GetMySection( bySection );

	/* FgwHlk.iniからCpyTypeを読み込む */
	FgwProfile_getString( bySection,
	                             cPROFILE_MULTI_CPUTYPE,
	                             cPROFILE_ENTRY_CPUTYPE_DEFAULT,
	                             byValue,
	                             sizeof(byValue),
	                             cFGWPROFILE_FILENAME );
	/* Siemens判定 */
	if( strcmp(byValue, cPROFILE_UNIT_SIEMENS) == 0  ){
	DBGP(("Line:%d CpyType=SIEMENS\n",__LINE__));
		return( 0 );
	}
	/* 三菱Fx判定 */
	if(	(strcmp(byValue, cPROFILE_UNIT_MIFX)==0)	|| 
		(strcmp(byValue, cPROFILE_UNIT_MIFX3)==0)
	){
		DBGP(("Line:%d CpyType=MITUBISHI FX\n",__LINE__));
		return( 1 );
	}

	/* 三菱Q判定 */
	if(strcmp(byValue, cPROFILE_UNIT_MIQ) ==  0 ){
		DBGP(("Line:%d CpyType=MITUBISHI Q\n",__LINE__));
		return( 2 );
	}

	/* memobus判定 */
	if(strcmp(byValue, cPROFILE_UNIT_MEMOBUS) ==  0 ){
		DBGP(("Line:%d CpyType=MEMOBUS\n",__LINE__));
		return( 3 );
	}

	/* デフォルト値 */
	return( 0 );
}

