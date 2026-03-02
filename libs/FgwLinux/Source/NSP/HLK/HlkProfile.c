/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <sys/types.h>
#include <string.h>
#include <malloc.h>

#include <finspdu.h>
#include <FgwGenlib.h>
#include <FgwLog.h>
#include <FgwMsgLog.h>
#include <FgwProfile.h>

#include "HlkUnit.h"
#include "NspCommon.h"
#include "HlkCommon.h"
#include "HlkProfile.h"
#include "errmsg.h"

static BOOL GetUnitInfo( void );
static BOOL GetNodeInfo( void );
static BOOL GetTablePoint( pNodeInfo tNodep );
static BOOL SetCOMParameter( char *entryValue );

extern pFinsSyswayVarConvertTable	gConvertTable;	/* pointer for convert table(SYSWAY)	*/
extern FILE * _openPrivateProfile(const char *filename, char* mode);

extern pUnitLocalInfo	ld;
extern pUnitSharedInfo	sd;

/*************************************************************
 *	プロファイル読込処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 **************************************************************/
EXPORT BOOL ReadProfile(void)
{
	/* ユニット情報の取得 */
	if ( GetUnitInfo() == FALSE ) {
		return FALSE;
	}

	/* 接続ノード情報の取得 */
	if ( GetNodeInfo() == FALSE ) {
		return FALSE;
	}

	return TRUE;
}


/*************************************************************
 *	自ユニット番号取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : ユニット番号
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：ユニット番号は、mUNITID_MIN(1)〜mUNITID_MAX(253)
 **************************************************************/
EXPORT int GetMyUnitNumber(void)
{
	int 	nValue; 			/* キーに対する値(数値) 	*/
	int 	nRet;				/* 戻り値					*/

	/*-------------------------------*/
	/* [UnitID] 					 */
	/* HLK?=????					 */
	/*-------------------------------*/
	nRet = FgwProfile_getUnitId ( cFGWPROFILE_FILENAME, ld->cUnitProcName, &nValue);
	if ( nRet == FALSE || nValue < mUNITID_MIN || nValue > mUNITID_MAX ) {
		_FgwLogRepo2( LOG_ERR, ErrUnitID, ld->cUnitProcName ,(int)nValue);
		return -1;
	}
	return nValue;
}


/*************************************************************
 *	自ノード番号取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : ノード番号
 *			 異常 : -1
 *------------------------------------------------------------
 *	補足説明：ユニット番号は、mNODEID_MIN(1)〜mNODEID_MAX(254)
 **************************************************************/
EXPORT int GetMyNodeNumber(void)
{
	char	bySection[64];		/* .ini セクション名		*/
	int 	nValue; 			/* キーに対する値(数値) 	*/
	char	byValue[50];		/* キーに対する値(文字列)	*/
	int 	nRet;				/* 戻り値					*/

	/* セクション名の決定 */
	strcpy( bySection, ld->cUnitProcName );
	strcat( bySection, "/" );
	strcat( bySection, ld->cUnitProcName );

	/*-------------------------------*/
	/* [HLK?]						 */
	/* NodeId=????					 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_HLK_NODEID, cPROFILE_ENTRY_NODEID_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if ( nRet == FALSE || nValue < mNODEID_MIN || nValue > mNODEID_MAX ) {
		_FgwLogRepo2( LOG_ERR, ErrNodeID, ld->cUnitProcName ,(int)nValue );
		return -1;
	}
	return nValue;
}


/*************************************************************
 *	ユニット情報の取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 **************************************************************/
static BOOL GetUnitInfo(void)
{
	char	bySection[64];		/* .ini セクション名		*/
	int 	nValue; 			/* キーに対する値(数値) 	*/
	char	byValue[50];		/* キーに対する値(文字列)	*/
	NETINFO NetInfo[cSCM_MAXSERVICES]; /* 32 */
	int 	nNetCnt;			/* 登録ネットワーク数		*/
	int 	nRet;				/* 戻り値					*/
	int 	i;

#if 0
	//TODO: linux
	/*---------------------------*/
	/* for Message Log			 */
	/*---------------------------*/
	sd->messageLog = FALSE;
	GetPrivateProfileString( ld->cUnitProcName, cFGWPROFILE_MESSAGELOGENTRY, "FALSE",
								byValue, sizeof(byValue), cFGWMSGPROFILE_FILENAME );
	if ( strcmp(byValue, "TRUE") == 0 ) {
		if ( FgwMsgLog_new() ) {
			FgwMsgLog_addCaptureUnit(sd->MyAddr.byUnitAddr);
			sd->messageLog = TRUE;
		}
	}
#endif

	/* セクション名の決定 */
	strcpy( bySection, ld->cUnitProcName );
	strcat( bySection, "/" );
	strcat( bySection, ld->cUnitProcName );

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
		_FgwLogRepo2( LOG_WARNING, WarnNetID, ld->cUnitProcName , 0 );
		sd->MyAddr.byNetAddr = 0;
	}

	/*-------------------------------*/
	/* [HLK?]						 */
	/* NetTblPath=????				 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_HLK_NETTBLPATH, cPROFILE_ENTRY_NODATA,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME);
	if(!strcmp(byValue, cPROFILE_ENTRY_NODATA)){
		_FgwLogRepo2( LOG_WARNING, WarnNetTblPath, ld->cUnitProcName ,byValue );
	}
	strcpy( sd->cNetTblFileName, byValue );

	/*-------------------------------*/
	/* [HLK?]						 */
	/* DataPath=????				 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_HLK_DATAPATH, cPROFILE_ENTRY_NODATA,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	if(!strcmp(byValue, cPROFILE_ENTRY_NODATA)){
		_FgwLogRepo2( LOG_WARNING, WarnDataPath, ld->cUnitProcName ,byValue );
	}
	strcpy( sd->cSwayConvFileName, byValue );

	/*-------------------------------*/
	/* [HLK?]						 */
	/* ComSet=????					 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_HLK_COMPARAM, cPROFILE_ENTRY_COMMPARAM_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	/* ＣＯＭ通信設定情報の格納 */
	if( SetCOMParameter( byValue ) == FALSE ){
		_FgwLogRepo2( LOG_WARNING, WarnComParameter, ld->cUnitProcName ,byValue );
		/* デフォルト設定 */
		SetCOMParameter( cPROFILE_ENTRY_COMMPARAM_DEFAULT );
	}

	/*-------------------------------*/
	/* [HLK?]						 */
	/* TimeOut=???? 				 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
		cPROFILE_HLK_TIMEOUT, cPROFILE_ENTRY_TIMEOUT_DEFAULT,
		byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if ( nRet == FALSE || nValue < 0 ) {
		_FgwLogRepo2( LOG_WARNING, WarnTimeOut, ld->cUnitProcName, byValue );
		FgwStringToNumeric( cPROFILE_ENTRY_TIMEOUT_DEFAULT, &nValue, 0 );
	}
	sd->timeOut = nValue;

	/*-------------------------------*/
	/* [HLK?]						 */
	/* RetryCnt=????				 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_HLK_RETRYCNT, cPROFILE_ENTRY_RETRYCNT_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	nRet = FgwStringToNumeric( byValue, &nValue, 0 );
	if ( nRet == FALSE || nValue < 0 ) {
		_FgwLogRepo2( LOG_WARNING, WarnRetryCount, ld->cUnitProcName , byValue );
		FgwStringToNumeric( cPROFILE_ENTRY_RETRYCNT_DEFAULT, &nValue, 0 );
	}
	sd->retryMax = nValue;

	/*-------------------------------*/
	/* [HLK?]						*/
	/* InitialRetryCnt=???? 		 */
	/*-------------------------------*/
	nRet = FgwProfile_getString( bySection,
			cPROFILE_HLK_INITIALRETRY, cPROFILE_ENTRY_INITIALRETRY_DEFAULT,
			byValue, sizeof(byValue), cFGWPROFILE_FILENAME );
	FgwStringToNumeric( byValue, &nValue, 0 );
	sd->initialRetryCnt = nValue;
	return TRUE;
}


/*************************************************************
 *	接続ノード情報の取得処理
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 *------------------------------------------------------------
 *	補足説明：不正なFINSノード番号、号機番号、プロトコル名が
 *			：存在した場合、そのノードは無効として処理を継続する。
 **************************************************************/
static BOOL GetNodeInfo(void)
{
//NSではSYSWAY固定、号機番号0固定、ノード番号１固定
#if 1
	sd->nodeNum = 1;
	sd->NodeInfo[0].protocol = PROTOTYPE_SYSWAY_NUM;
	sd->NodeInfo[0].finsNode = 1;
	sd->NodeInfo[0].goki = 0;

	// PLC形式文字列：デフォルト値・・・これらは機種読出後に再設定する
	strcpy( sd->NodeInfo[0].controller, "CS1-CPU67" );
	GetTablePoint( & sd->NodeInfo[0] );
#else
	char	*tok;
	int 	line, d, cnt;
	BOOL	bRet;
	pNodeInfo	nodep;
	int iHitFlg = FALSE;
	char buf[128];			/* １行最大文字数 */
	char sec[128];
	FILE *fp;

	/* 初期化 */
	sd->nodeNum = 0;
	nodep = (pNodeInfo)&(sd->NodeInfo[0]);
	memset( nodep, 0, (sizeof(tNodeInfo) * sGOKIID_MAX_NUM) );

	/* ファイルのオープン(HlkNetTbl.ini) */
	strcpy( sec, "[" );
	strcat( sec, ld->cUnitProcName );
	strcat( sec, "]" );

	if ( sd->cNetTblFileName != NULL ){
		DBG_PRINT2("GetNodeInfo: cNetTblFileName[%s]\n", sd->cNetTblFileName );
		if ( ! strcmp( sd->cNetTblFileName, "NoData" ) ){
			strcpy( sd->cNetTblFileName, cFGWPROFILE_DEFAULTDIRECTORY "/HlkNetTbl.ini" );
		}
	}else{
		DBG_PRINT("GetNodeInfo: cNetTblFileName[NULL]\n" );
		strcpy( sd->cNetTblFileName, cFGWPROFILE_DEFAULTDIRECTORY "/HlkNetTbl.ini" );
	}
	
	if ( (fp = _openPrivateProfile( sd->cNetTblFileName, "r" )) == NULL ){
		_FgwLogRepo2( LOG_WARNING, WarnFileOpenNetworkTable, ld->cUnitProcName, 0 );
		return TRUE;
	}

	/* セクションの存在確認 */
	line = 0;
	while(fgets(buf, sizeof(buf), fp) != NULL){
		line++;
		if( strstr( buf, sec ) != NULL){
			iHitFlg = TRUE;
			break;
		}
	}

	if(iHitFlg == FALSE) {
		_FgwLogRepo2( LOG_WARNING, WarnNotExistSectionNetworkTable, ld->cUnitProcName, 0 );
	} else {
		/* 1ノード分のデータ取得 */
		cnt = 0;
		while(fgets(buf, sizeof(buf), fp) != NULL){
			line++;
			/* 次セクション確認 */
			if( strchr(buf, '[') != NULL){
				break;
			}

			/* コメント行のスキップ */
			if( buf[0] == '\n' || buf[0] == '#' || buf[0] == ';' ){
				continue;
			}

			DBG_PRINT2("node:[%s]\n", buf );

			/* ＦＩＮＳノード番号取得 */
			tok = strtok( buf, "," );
			if(tok == NULL){
				continue;
			}
			bRet = FgwStringToNumeric( tok, &d, 0 );
			if ( (bRet == FALSE) || (d < tNODEID_MIN) || (d > tNODEID_MAX) ) {
				_FgwLogRepo2( LOG_WARNING, WarnFinsNode, ld->cUnitProcName, line );
				continue;
			}
			nodep->finsNode = d;

			/* ＳＹＳＷＡＹ号機番号取得 */
			tok = strtok( NULL, "," );
			if(tok == NULL){
				continue;
			}
			bRet = FgwStringToNumeric( tok, &d, 0 );
			if ( (bRet == FALSE) || (d < sGOKIID_MIN) || (d > sGOKIID_MAX) ) {
				_FgwLogRepo2( LOG_WARNING, WarnGokiNo, ld->cUnitProcName, line );
				continue;
			}
			nodep->goki = d;

			DBG_PRINT3("node=%d,goki=%d\n", nodep->finsNode, nodep->goki);

			/* プロトコル名称取得 */
			tok = strtok( NULL, "," );
			if(tok == NULL) continue;
			if( !strcmp( tok, PROTOTYPE_SYSWAY ) ){
				DBG_PRINT("GetNodeInfo: is SYSWAY\n" );
				d = PROTOTYPE_SYSWAY_NUM;
			} else if ( !strcmp( tok, PROTOTYPE_SYSWAYCV )){
				DBG_PRINT("GetNodeInfo: is SYSWAYCV\n" );
				d = PROTOTYPE_SYSWAYCV_NUM;
			} else {
				DBG_PRINT("GetNodeInfo: protocol is ???\n" );
				_FgwLogRepo2( LOG_WARNING, WarnProtocolType, ld->cUnitProcName, line );
				continue;
			}
			nodep->protocol = d;

			/* ＰＬＣ型式取得 */
			tok = strtok( NULL, "\n" );
			if(tok == NULL){
				continue;
			}
			strcpy( nodep->controller, tok );

			/* ＰＬＣエリアサイズ取得(ノード単位) */
			if(GetTablePoint( nodep ) == FALSE){
				_FgwLogRepo2( LOG_WARNING, WarnNotExistPLC, ld->cUnitProcName, line );
			}
			nodep++;
			if ( (++cnt) >= sGOKIID_MAX_NUM ){
				break;
			}
		}
		/* データ数の格納 */
		if ( cnt == 0 ){
			iHitFlg = FALSE;
			_FgwLogRepo2( LOG_WARNING, WarnNotExistDataNetworkTable, ld->cUnitProcName, 0 );
		}
		sd->nodeNum = cnt;
	}
	if ( fp )	fclose( fp );
#endif
	return TRUE;
}


/*************************************************************
 *	ＰＬＣエリアサイズ取得処理(ノード単位)
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 **************************************************************/
//	CS1-CPU67
//	CV1000/CV2000
//	C200HX-CPU85-Z
//	 ^
//	 S or V or 2
static BOOL GetTablePoint(
	pNodeInfo	nodep
	)
{
	//	”Cxx or CVxx or CS/CJ/CP” の識別のみとする。そのため、先頭から２文字目のみ比較
	switch ( sd->NodeInfo[0].controller[1] )	//先頭２文字目
	{
		case 'S':	gInfo = tCS;	gInfoRecs = 37;	break;	//CS/CJ/NJ
		case 'V':	gInfo = tCV;	gInfoRecs = 22;	break;	//CV/CVM1
		default:	gInfo = tCQ;	gInfoRecs = 33;	break;	//Legacy C series
	}

	return TRUE;
}


/*************************************************************
 *	ＣＯＭ通信設定情報の格納
 *------------------------------------------------------------
 *	戻り値 : 正常 : TRUE
 *			 異常 : FALSE
 **************************************************************/
static BOOL SetCOMParameter(
	char *pComStr
	)
{
	char	*tok;
	int 	nBaudRate;
	int 	nDataBits;
	int 	nStopBits;
	int 	nParity;

	tok = (char *)strtok(pComStr, ",");
	if( tok == NULL ){
		return FALSE;
	}

	/* 9600,7,2,E など */
	if( !FgwStringToNumeric(tok, &nBaudRate, 0) ){
		return FALSE;
	}

	tok = (char *)strtok(NULL, ",");
	if( !FgwStringToNumeric(tok, &nDataBits, 0) ){
		return FALSE;
	}

	tok = (char *)strtok(NULL, ",");
	if( !FgwStringToNumeric(tok, &nStopBits, 0) ){
		return FALSE;
	}

	tok = (char *)strtok(NULL, ",");
	nParity = *tok;

	sd->ComStat.baudRate = nBaudRate;
	sd->ComStat.dataBits = nDataBits;
	sd->ComStat.stopBits = nStopBits;
	sd->ComStat.parity   = nParity;

	return TRUE;
}

