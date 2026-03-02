/////////////////////////////////////////////////////////////////////////////////////
/** @file	PNLLD_GetSBSWConfig.cpp
	@brief	SBSW情報をiniファイルから取得する。 \n
	@note	2007.09.19 PNLLD.cppから移動 新規作成 \n
*/
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
/// FinsGatewayインクルード
#define	 _OPT_PROTOS
#include "VlaCommonInclude.h"
#include "PNLLD.h"
#include "PNLLD_.h"
#undef IPSSChgEndianAdr
#include "C200com.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

using namespace CprocMessage;

/****************************************************************************/
/*	定数定義																*/
/****************************************************************************/
static int m_NSBBasic = 0;
const  int MAX_SB_CNT_V5 = 3;      ///< SBデータ領域サイズ（ワード単位）
const  int MAX_SW_CNT_V5 = 37;     ///< SWデータ領域サイズ（ワード単位）

/****************************************************************************/
/*	外部参照変数															*/
/****************************************************************************/
extern PPANEL_RUN_GLOBAL	pprgData;
extern WORD					g_wTotalHostNum;
extern HOST*				pHostDataGlobal;
extern CONFIG_INFO			configInfo;
extern short				nOmronHost;	/* NSV6:OMRON.HST有無ﾌﾗｸﾞ (1=有り、0=無し)*/

/****************************************************************************/
/*	外部参照関数															*/
/****************************************************************************/
extern void IPSSChgEndianAdr( ADDRESS_NUM *Adr );
extern WORD IPSSGetVersionInfo(void *pHandle);
extern BOOL GetHostName( void *pHandle, WORD wHostID, HOST *hData );
extern short NetAddr2HostID( short sSNA, short sSA1, short sSA2 );
extern BOOL GetHostFromHostID( WORD wHostID, HOST *hData );
extern void SetNTCompatibleMode( SB_SW_Data *sbswData );

void SetSBSWSE_Data( SB_SW_Data *sbswData, int nSBSWSEType, int DevTypeKeyNo, int AddressKeyNo );

/****************************************************************************/
/*	関数定義																*/
/****************************************************************************/
int getNSBBasic()
{
	return m_NSBBasic;
}


//////////////////////////////////////////////////////////////////
/**
* DevTypeToChannelをPLC機種ごとに必要な情報を渡して呼び出す<BR>
*
* @param	int sbswData <BR>
* 			I/O:SBSW情報構造体<BR>
* @param	int nHostType <BR>
* 			I:PLC機種番号<BR>
* @param	int nSBSWType <BR>
* 			I:システムメモリの種類 <BR>
*
* @return	NONE <BR>
* @see		GetSBSWConfigV6() <BR>
*
* @date		2008.1.11 処理を関数化 新規作成
*/
static void SelectCallDevTypeToChannel( SB_SW_Data* sbswData, int nHostType, int nSBSWType )
{
	// Siemens
	if(nHostType == PLC_TYPE_SS7 && (sbswData[nSBSWType].uDevType >= 46 && sbswData[nSBSWType].uDevType <= 4140)){	// DB1-4095
		sbswData[nSBSWType].nBlockNo = (sbswData[nSBSWType].uDevType - 46 + 1);
		sbswData[nSBSWType].uDevType = 0x98;
		
	}else if(nHostType == PLC_TYPE_SS7 && (sbswData[nSBSWType].uDevType >= 41 && sbswData[nSBSWType].uDevType <= 45)){	// I-C
		DevTypeToChannel( &sbswData[nSBSWType].uDevType, nSBSWType, PLC_TYPE_SS7 );
		
	// 新温調
	}else if( ISCWAY( nHostType ) ){
		sbswData[nSBSWType].nBlockNo = (sbswData[nSBSWType].uDevType & 0xFF00) >> 8;
		sbswData[nSBSWType].uDevType = sbswData[nSBSWType].uDevType & 0xFF;
		DevTypeToChannel(&sbswData[nSBSWType].uDevType, nSBSWType, nHostType);
	// 三菱Aシリーズ
	}else if(nHostType == PLC_TYPE_MIC24 
			&& (sbswData[nSBSWType].uDevType >= EX_REGISTER_START && sbswData[nSBSWType].uDevType <= EX_REGISTER_END + 1)){	// R00-R64
		sbswData[nSBSWType].nBlockNo = (sbswData[nSBSWType].uDevType - EX_REGISTER_START);
		sbswData[nSBSWType].uDevType = 0xB0;
				
	}else if(nHostType == PLC_TYPE_MIC24 && (sbswData[nSBSWType].uDevType < EX_REGISTER_START)){
		DevTypeToChannel( &sbswData[nSBSWType].uDevType, nSBSWType, PLC_TYPE_MIC24 );
	}
	// 安川MPシリーズ対応
	else if( nHostType == PLC_TYPE_RTU_MP ){
		DevTypeToChannel( &sbswData[nSBSWType].uDevType, nSBSWType, PLC_TYPE_RTU_MP );
	// 2007.08.10 三菱Qシリーズ対応
	}else if( nHostType == PLC_TYPE_MIQ_MC 
		&& (sbswData[nSBSWType].uDevType >= EX_REGISTER_START && sbswData[nSBSWType].uDevType <= EX_REGISTER_END ) ){
		// 拡張ファイルレジスタ
		sbswData[nSBSWType].nBlockNo = ( sbswData[nSBSWType].uDevType - EX_REGISTER_START );
		sbswData[nSBSWType].uDevType = 0xB0;
	}else if( nHostType == PLC_TYPE_MIQ_MC && sbswData[nSBSWType].uDevType < EX_REGISTER_START ){
		DevTypeToChannel( &sbswData[nSBSWType].uDevType, nSBSWType, PLC_TYPE_MIQ_MC );
	}else if( nHostType == PLC_TYPE_CJ2){
		DevTypeToChannel( &sbswData[nSBSWType].uDevType, nSBSWType, PLC_TYPE_CJ2 );
	// 2008.04.17 [NSV700]横河FA-M3対応
	}else if( nHostType == PLC_TYPE_FA_M3 ){
		DevTypeToChannel( &sbswData[nSBSWType].uDevType, nSBSWType, PLC_TYPE_FA_M3 );
	// 2010.07.27 [NSV850]NEX-NJ,NEX-NJ-CLK対応
	}else if(  nHostType == PLC_TYPE_NJ || nHostType == PLC_TYPE_NJ_CLK ){
		DevTypeToChannel( &sbswData[nSBSWType].uDevType, nSBSWType, PLC_TYPE_NJ );
	
	// 上記以外の機種
	}else{
		DevTypeToChannel(&sbswData[nSBSWType].uDevType, nSBSWType, 0);
	}

}


/**
@todo V6.02暫定、静的に保持
*/
/**
* $SB/$SWの情報を設定する関数である。(バージョン6以前の設定読み出し処理) \n
* @param	SB_SW_Data *sbswData \n
* 			I:$SB/$SW/$SE（ウインドウ制御エリア（NT互換））の設定格納用構造体 \n
* @param	Com_Config *comData \n
* 			O:通信設定 \n
*
* @return	NONE \n
* @see		PNLLDStartCM() \n
*
*/
void getSbSwConfig( SB_SW_Data *sbswData, Com_Config *comData )
{
	int		i;
	int		n;
	char 	szBuf[256]="";
	short	sb_sw[2];
	short	sSBMap[MAX_SB_CNT_V5],sSWMap[MAX_SW_CNT_V5];
	short	sStartAddr,sEndAddr;
	char	*pDat,*pPos;
	short	nPos=0;
	int    NSBBasic,NSBExt,NSWDisp,NSWPopup,NSWPt,NSWDate,NSWAlarm,NSWMacro,NSWIndex;
	
	/* システムメモリー */
	n = GetPrivateProfileString(SysIni_key[6].szKey1,SysIni_key[6].szKey2,
		SysIni_key[6].szDefault,
		szBuf,256,SysIni_key[6].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) { NSBBasic=0; }
	else{
		if ( !strcmp(szBuf,"False") ) NSBBasic=0;
		else						  NSBBasic=1;
	}
	m_NSBBasic = NSBBasic;  ///@todo V6.02暫定
	n = GetPrivateProfileString(SysIni_key[7].szKey1,SysIni_key[7].szKey2,
		SysIni_key[7].szDefault,
		szBuf,256,SysIni_key[7].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) { NSBExt=0; }
	else{
		if ( !strcmp(szBuf,"False") ) NSBExt=0;
		else						  NSBExt=1;
	}
	n = GetPrivateProfileString(SysIni_key[8].szKey1,SysIni_key[8].szKey2,
		SysIni_key[8].szDefault,
		szBuf,256,SysIni_key[8].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) { NSWDisp=0; }
	else{
		if ( !strcmp(szBuf,"False") ) NSWDisp=0;
		else					      NSWDisp=1;
	}
	n = GetPrivateProfileString(SysIni_key[9].szKey1,SysIni_key[9].szKey2,
		SysIni_key[9].szDefault,
		szBuf,256,SysIni_key[9].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) { NSWPopup=0; }
	else{
		if ( !strcmp(szBuf,"False") ) NSWPopup=0;
		else					      NSWPopup=1;
	}
	n = GetPrivateProfileString(SysIni_key[10].szKey1,SysIni_key[10].szKey2,
		SysIni_key[10].szDefault,
		szBuf,256,SysIni_key[10].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) { NSWPt=0; }
	else{
		if ( !strcmp(szBuf,"False") ) NSWPt=0;
		else					      NSWPt=1;
	}
	n = GetPrivateProfileString(SysIni_key[11].szKey1,SysIni_key[11].szKey2,
		SysIni_key[11].szDefault,
		szBuf,256,SysIni_key[11].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) { NSWDate=0; }
	else{
		if ( !strcmp(szBuf,"False") ) NSWDate=0;
		else					      NSWDate=1;
	}
	n = GetPrivateProfileString(SysIni_key[12].szKey1,SysIni_key[12].szKey2,
		SysIni_key[12].szDefault,
		szBuf,256,SysIni_key[12].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) { NSWAlarm=0; }
	else{
		if ( !strcmp(szBuf,"False") ) NSWAlarm=0;
		else					      NSWAlarm=1;
	}
	n = GetPrivateProfileString(SysIni_key[13].szKey1,SysIni_key[13].szKey2,
		SysIni_key[13].szDefault,
		szBuf,256,SysIni_key[13].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) { NSWMacro=0; }
	else{
		if ( !strcmp(szBuf,"False") ) NSWMacro=0;
		else					      NSWMacro=1;
	}
	n = GetPrivateProfileString(SysIni_key[14].szKey1,SysIni_key[14].szKey2,
		SysIni_key[14].szDefault,
		szBuf,256,SysIni_key[14].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) { NSWIndex=0; }
	else{
		if ( !strcmp(szBuf,"False") ) NSWIndex=0;
		else					      NSWIndex=1;
	}
	
	memset(sSBMap, 0x00, sizeof(sSBMap));
	memset(sSWMap, 0x00, sizeof(sSWMap));
	
	/// $SBで通信するところを検索
	if(NSBBasic) {			/* $SB0-31(1-2CH) */
		for(i= 0;i<2;i++) {sSBMap[ i]=1;}
	}
	if(NSBExt)   {			/* $SB32-47(3CH) */
		sSBMap[2]=1;
	}
	/// $SWで通信するところを検索
	if(	NSWDisp ) {			/* $SW0(0CH)			*/
		sSWMap[ 0]=1;
	}
	if(	NSWPopup) {			/* $SW1-9(1-9CH)		*/
		for(i= 1;i<10;i++) {sSWMap[ i]=1;}
	}
	if(	NSWPt 	) {			/* $SW10-13(10-13CH)	*/
		for(i=10;i<14;i++) {sSWMap[ i]=1;}
	}
	if(	NSWDate ) {			/* $SW14-17(14-17CH)	*/
		for(i=14;i<18;i++) {sSWMap[ i]=1;}
	}
	if(	NSWAlarm) {			/* $SW18-21(18-21CH)	*/
		for(i=18;i<22;i++) {sSWMap[ i]=1;}
	}
	if(	NSWMacro) {			/* $SW22-26(22-26CH)	*/
		for(i=22;i<27;i++) {sSWMap[ i]=1;}
	}
	if(	NSWIndex) {			/* $SW27-36(27-36CH)	*/
		for(i=27;i<37;i++) {sSWMap[ i]=1;}
	}
	
	/*
	/// $SB 関連の開始ｱﾄﾞﾚｽOFFSET及びﾃﾞﾊﾞｲｽ点数確認
	*/		
	sbswData[0].sb_sw=0;		/*	SB/SWスイッチ	0:SB 1:SW			*/
	/*	開始アドレス確認						*/
	sStartAddr=0;
	for(i=0;i<3;i++) {					/* 3チャネル分ループ */
		if(sSBMap[i]){
			sStartAddr=i;
			break;
		}
	}
	if(i<3) {
		for(i=2;i>=0;i--) {
			if(sSBMap[i]){
				sEndAddr=i;
				break;
			}
		}
		/*	デバイス点数確認	*/
		sbswData[0].uLen = (sEndAddr-sStartAddr)+1;
	} else {
		sbswData[0].sb_sw = -1;			/*	SB/SWスイッチ	-1:通信なし 0:SB 1:SW */
		sbswData[0].uAddress = 0;		/*	通信なし							*/
		sbswData[0].uLen = 0;
	}
	
	/*
	/// $SW 関連の開始ｱﾄﾞﾚｽOFFSET及びﾃﾞﾊﾞｲｽ点数確認
	*/		
	sbswData[1].sb_sw = 1;				/*	SB/SWスイッチ	0:SB 1:SW			*/
	/*	開始アドレス確認						*/
	sStartAddr=0;
	for(i=0;i<28;i++) {					/* 0-27チャネル分ループ */
		if(sSWMap[i]){					/* 先頭有効位置			*/
			sStartAddr=i;				/* その時の先頭ｱﾄﾞﾚｽ	*/
			break;
		}
	}
	/* 終了アドレス確認 */
	if(i<28) {
		for(i=36;i>=0;i--) {			/* 最後のｱﾄﾞﾚｽから確認	*/
			if(sSWMap[i]) {				/* 最終有効位置			*/
				sEndAddr=i;				/* その時の最終ｱﾄﾞﾚｽ	*/
				break;
			}
		}
		/*	デバイス点数確認	*/
		sbswData[1].uLen = (sEndAddr-sStartAddr)+1;
	} else {
		sbswData[1].sb_sw = -1;			/*	SB/SWスイッチ	-1:通信なし 0:SB 1:SW */
		sbswData[1].uAddress = 0;		/*	通信なし							*/
		sbswData[1].uLen = 0;
	}
	
	/// ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ、開始ｱﾄﾞﾚｽ及び種別確認
	n = GetPrivateProfileString(FgwApt_key[3].szKey1,FgwApt_key[3].szKey2,
								FgwApt_key[3].szDefault,
								szBuf,256,FgwApt_key[3].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n) {						/* $SBﾈｯﾄﾜｰｸｱﾄﾞﾚｽ	*/
		/* 1.120.0形式 */
		pDat = szBuf;
		pPos = strchr( pDat, '.' );
		if ( pPos  ) {
			*pPos = '\0';
			sbswData[0].sSNA = atoi(pDat);	/* PLCﾈｯﾄﾜｰｸｱﾄﾞﾚｽ 	*/
			pDat = pPos + 1;
			pPos = strchr( pDat, '.' );
			if ( pPos ) {
				*pPos = '\0';
				sbswData[0].sSA1 = atoi(pDat);	/* PLCﾉｰﾄﾞ番号 		*/
				pDat = pPos + 1;
				sbswData[0].sSA2 = atoi(pDat);	/* PLC号機番号 		*/
			}
		}
	}
	n = GetPrivateProfileString(FgwApt_key[4].szKey1,FgwApt_key[4].szKey2,
								FgwApt_key[4].szDefault,
								szBuf,256,FgwApt_key[4].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n) {						/* $SBｱﾄﾞﾚｽ種別	*/
		/* FGWAPT.INIの設定値は、HEXではっている */
		sbswData[0].uDevType = (unsigned short)strtol( szBuf, NULL, 16 );	//[NSV3 Porting]
		/* チャネル種別をチャネルアクセス用に変換(00/10/02) */
		DevTypeToChannel(&sbswData[0].uDevType, SB_TYPE);
	}
	if ( sbswData[0].sb_sw != -1 ) {
		n = GetPrivateProfileString(FgwApt_key[5].szKey1,FgwApt_key[5].szKey2,
			FgwApt_key[5].szDefault,
			szBuf,256,FgwApt_key[5].szFileName);
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		if(n) {						/* $SBｱﾄﾞﾚｽ	*/
			/* ＰＴメモリの指定の場合、アドレス／１６しておく(00/10/03) */
			if(	sbswData[0].sSNA == 0 &&	/* PLCﾈｯﾄﾜｰｸｱﾄﾞﾚｽ 	*/
				sbswData[0].sSA1 == 0 )	{	/* PLCﾉｰﾄﾞ番号 		*/
											/* ネットワークアドレスが０．０．０で設定されているのでＰＴメモリ
				なのでビットアドレスをチャネルアドレスに変換 */
				sbswData[0].uAddress = (strtol( szBuf, NULL, 16 )/16);
			} else {
				/* FGWAPT.INIの設定値は、HEXではっている */
				sbswData[0].uAddress = strtol( szBuf, NULL, 16 );
			}
		}
	}
	n = GetPrivateProfileString(FgwApt_key[7].szKey1,FgwApt_key[7].szKey2,
								FgwApt_key[7].szDefault,
								szBuf,256,FgwApt_key[7].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n) {						/* $SWﾈｯﾄﾜｰｸｱﾄﾞﾚｽ	*/
		/* 1.120.0形式 */
		pDat = szBuf;
		pPos = strchr( pDat, '.' );
		if ( pPos  ) {
			*pPos = '\0';
			sbswData[1].sSNA = atoi(pDat);	/* PLCﾈｯﾄﾜｰｸｱﾄﾞﾚｽ 	*/
			pDat = pPos + 1;
			pPos = strchr( pDat, '.' );
			if ( pPos ) {
				*pPos = '\0';
				sbswData[1].sSA1 = atoi(pDat);	/* PLCﾉｰﾄﾞ番号 		*/
				pDat = pPos + 1;
				sbswData[1].sSA2 = atoi(pDat);	/* PLC号機番号 		*/
			}
		}
	}
	n = GetPrivateProfileString(FgwApt_key[8].szKey1,FgwApt_key[8].szKey2,
								FgwApt_key[8].szDefault,
								szBuf,256,FgwApt_key[8].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n) {						/* $SBｱﾄﾞﾚｽ種別	*/
		/* FGWAPT.INIの設定値は、HEXではっている */
		sbswData[1].uDevType = (unsigned short)strtol( szBuf, NULL, 16 );	//[NSV3 Porting]
		/* チャネル種別をチャネルアクセス用に変換(00/10/02) */
		DevTypeToChannel(&sbswData[1].uDevType, SW_TYPE);
	}
	if ( sbswData[1].sb_sw != -1 ) {
		n = GetPrivateProfileString(FgwApt_key[9].szKey1,FgwApt_key[9].szKey2,
			FgwApt_key[9].szDefault,
			szBuf,256,FgwApt_key[9].szFileName);
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		if(n) {						/* $SBｱﾄﾞﾚｽ	*/
			/* FGWAPT.INIの設定値は、HEXではっている */
			sbswData[1].uAddress = strtol( szBuf, NULL, 16 );
		}
	}
	
	/// ﾓﾆﾀｻｲｸﾙ回数取得
	n = GetPrivateProfileString(SysIni_key[4].szKey1,SysIni_key[4].szKey2,
		SysIni_key[4].szDefault,
		szBuf,256,
		SysIni_key[4].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) 	{sbswData[0].monitorCycle=sbswData[1].monitorCycle=1;}
	else 		{sbswData[0].monitorCycle=sbswData[1].monitorCycle=atoi(szBuf);}
	/// SB/SWｻｲｸﾙ回数取得
	n = GetPrivateProfileString(SysIni_key[5].szKey1,SysIni_key[5].szKey2,
		SysIni_key[5].szDefault,
		szBuf,256,
		SysIni_key[5].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n==0) 	{sbswData[0].pulseInterval=sbswData[1].pulseInterval=5;}
	else 		{sbswData[0].pulseInterval=sbswData[1].pulseInterval=atoi(szBuf);}
	
	/// SB/SWﾓﾆﾀ監視ﾌﾗｸﾞｾｯﾄ
	for (int i = 0; i < MAX_SB_CNT_V5; i++){
		comData->sbExgFlag[i] = 
			(0 != sSBMap[i]) ? 0xffff : 0;
	}
	memcpy(comData->swExgFlag, sSWMap, MAX_SW_CNT_V5 * sizeof(short));
}

/**
* $SB/$SWの情報を設定する関数である。(バージョン6以降の設定読み出し処理) \n
* @param	SB_SW_Data *sbswData \n
* 			I:$SB/$SW/$SE（ウインドウ制御エリア（NT互換））の設定格納用構造体 \n
* @param	Com_Config *comData \n
* 			O:通信設定 \n
*
* @return	NONE \n
* @see		PNLLDStartCM() \n
*
* @todo 1. 	2006.01.16 [NSV660]マルチベンダ(Siemens)対応 \n
* @todo 2. 	2006.03.28 [NSV660]新温調ユニット(EJ1/E5CN)対応 \n
* @todo 3.	2006.06.21 [NSV660]三菱計算機リンク対応 \n
* @todo 4.	2006.09.15 [NSV670]NT互換標準化対応 \n
* @todo 5.	2006.10.26 [NSV670]安川MPシリーズ対応 \n
* @todo 6.	2006.12.12 [NSV671]NT互換対応 システムメモリ割付チェックが入っていない場合を考慮\n
* @todo 7.	2006.12.12 [NSV670]システムメモリ取得方法変更対応 通信無しでもアドレス値を取得する\n
* @todo 8.	2007.04.21 [NSV700]$SW40(ｱﾗｰﾑｵﾌﾟｼｮﾝ)追加
* @todo 9.	2007.08.03 [NSV700]三菱Qシリーズ（MCプロトコル）対応 \n
* @todo 10.	2007.10.10 [NSV700E]RockWell DF1対応 \n
* @todo 11.	2008.04.25 [NSV800]CJ2/EIP対応 - リファクタリング \n
*/
void getSbSwConfigV6( SB_SW_Data *sbswData, Com_Config *comData )
{
	int		i = 0;
	int		n = 0;
	char 	szBuf[256] = {0};
	short	sSBMap[MAX_SB_CNT] = {0};
	short	sSWMap[MAX_SW_CNT] = {0};
	short	sStartAddr = 0;
	short	sEndAddr = 0;
	int    	NSBDrive = 0;
	int		NSBBasic = 0;
	int		NSBExt = 0;
	int		NSBExt2 = 0;
	int 	NSWDisp = 0;
	int		NSWPopup = 0;
	int		NSWPt = 0;
	int		NSWDate = 0;
	int		NSWAlarm = 0;
	int		NSWMacro = 0;
	int		NSWIndex = 0;
	int		NSWDatalog = 0;
	int		NSWDblk = 0;
	int		NSWLogin = 0;
	int		NSWAlarmOption=0;

	// 0 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SB",	"NSBDrive",	"False" },
	// 1 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SB",	"NSBBasic",	"False" },
	// 2 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SB",	"NSBExt",	"False" },
	// 3 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SB",	"NSBExt2",	"False" },
	
	// 4 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWDisp",	"False" },
	// 5 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWPopup",	"False" },
	// 6 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWPt",	"False" },
	// 7 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWDate",	"False" },
	// 8 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWAlarm",	"False" },
	// 9 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWMacro",	"False" },
	//10 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWIndex",	"False" },
	//11 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWTrend",	"False" },
	//12 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWDBlk",	"False" },
	//13 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWLogin",	"False" },
	//14 { "/ro_fr0/etc/System.Ini",	"EmMemory_$SW",	"NSWAlarmOption","False" },
	
	/* システムメモリー($SB/SWｶﾃｺﾞﾘ使用有無) */
	for(i=0;i<15;i++){						// todo 8. [NSV700] NSWAlarmOption追加
		n = GetPrivateProfileString(SysIniV6_key[i].szKey1,SysIniV6_key[i].szKey2,SysIniV6_key[i].szDefault,szBuf,256,SysIniV6_key[i].szFileName);
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		switch(i){
		case 0:
			if(n==0){							NSBDrive=0; }
			else{
				if ( !strcmp(szBuf,"False") ) 	NSBDrive=0;
				else						  	NSBDrive=1;
			}
			break;
		case 1:
			if(n==0){ 							NSBBasic=0; }
			else{
				if ( !strcmp(szBuf,"False") )	NSBBasic=0;
				else						  	NSBBasic=1;
			}
			m_NSBBasic = NSBBasic;  ///@todo V6.02暫定
			break;
		case 2:
			if(n==0){ 							NSBExt=0; }
			else{
				if ( !strcmp(szBuf,"False") ) 	NSBExt=0;
				else						  	NSBExt=1;
			}
			break;
		case 3:
			if(n==0){ 							NSBExt2=0; }
			else{
				if ( !strcmp(szBuf,"False") )	NSBExt2=0;
				else						 	NSBExt2=1;
			}
			break;
		case 4:
			if(n==0){ 							NSWDisp=0; }
			else{
				if ( !strcmp(szBuf,"False") ) 	NSWDisp=0;
				else					      	NSWDisp=1;
			}
			break;
		case 5:
			if(n==0){ 							NSWPopup=0; }
			else{
				if ( !strcmp(szBuf,"False") ) 	NSWPopup=0;
				else					      	NSWPopup=1;
			}
			break;
		case 6:
			if(n==0){ 							NSWPt=0; }
			else{
				if ( !strcmp(szBuf,"False") )	NSWPt=0;
				else					      	NSWPt=1;
			}
			break;
		case 7:
			if(n==0){ 							NSWDate=0; }
			else{
				if ( !strcmp(szBuf,"False") ) 	NSWDate=0;
				else					      	NSWDate=1;
			}
			break;
		case 8:
			if(n==0){ 							NSWAlarm=0; }
			else{
				if ( !strcmp(szBuf,"False") ) 	NSWAlarm=0;
				else					      	NSWAlarm=1;
			}
			break;
		case 9:
			if(n==0){ 							NSWMacro=0; }
			else{
				if ( !strcmp(szBuf,"False") ) 	NSWMacro=0;
				else					      	NSWMacro=1;
			}
			break;
		case 10:
			if(n==0){ 							NSWIndex=0; }
			else{
				if ( !strcmp(szBuf,"False") ) 	NSWIndex=0;
				else					      	NSWIndex=1;
			}
			break;
		case 11:
			if(n==0) { 							NSWDatalog=0; }
			else{
				if ( !strcmp(szBuf,"False") )	NSWDatalog=0;
				else					     	NSWDatalog=1;
			}
			break;
		case 12:
			if(n==0) { 							NSWDblk=0; }
			else{
				if ( !strcmp(szBuf,"False") )	NSWDblk=0;
				else					      	NSWDblk=1;
			}
			break;
		case 13:// [NSV660] ﾛｸﾞｲﾝ情報取得
			if(n==0) { 							NSWLogin=0; }
			else{
				if ( !strcmp(szBuf,"False") )	NSWLogin=0;
				else					     	NSWLogin=1;
			}
			break;
		case 14:// [NSV700] todo 8. [NSV700] ｱﾗｰﾑｵﾌﾟｼｮﾝ情報取得
			if(n==0) { 							NSWAlarmOption=0; }
			else{
				if ( !strcmp(szBuf,"False") ) 	NSWAlarmOption=0;
				else					      	NSWAlarmOption=1;
			}
			break;
		default:
			break;
		}
	}
	
	/// todo 6. NT互換の場合には設定に関わらず以下のチェックをつける。
	if( pprgData->getntcompatible() > 0 ){
		NSBDrive = 1;
		NSBBasic = 1;
		NSBExt = 1;
		NSBExt2 = 1;
		NSWDisp = 1;
		if( pprgData->GetWindowControlArea( ) > 0 ){
			NSWPopup = 1;
		}else{
			NSWPopup = 0;
		}
	}
	
	memset(sSBMap, 0x00, sizeof(sSBMap));
	memset(sSWMap, 0x00, sizeof(sSWMap));
	
	/////////////////////////////////////////////////////
	/// $SBで通信するところを検索
	if(NSBDrive || NSBBasic) {			/* $SB0-2,$SB3-31(1-2CH) */
		for(i= 0;i<2;i++) {sSBMap[ i]=1;}
		if( !NSBBasic )   {sSBMap[ 1]=0;}	// 2004.09.12 DB???不具合修正
	}
	if(NSBExt)   {			/* $SB32-47(3CH) */
		sSBMap[2]=1;
	}
	if(NSBExt2)   {			/* $SB48-63(4CH) */
		sSBMap[3]=1;
	}

	/////////////////////////////////////////////////////
	/// $SWで通信するところを検索
	if(	NSWDisp ) {			/* $SW0(0CH)			*/
		sSWMap[ 0]=1;
	}
	if(	NSWPopup) {			/* $SW1-9(1-9CH)		*/
		for(i= 1;i<10;i++) {sSWMap[ i]=1;}
	}
	if(	NSWPt 	) {			/* $SW10-13(10-13CH)	*/
		for(i=10;i<14;i++) {sSWMap[ i]=1;}
	}
	if(	NSWDate ) {			/* $SW14-17(14-17CH)	*/
		for(i=14;i<18;i++) {sSWMap[ i]=1;}
	}
	if(	NSWAlarm) {			/* $SW18-21(18-21CH)	*/
		for(i=18;i<22;i++) {sSWMap[ i]=1;}
	}
	if(	NSWMacro) {			/* $SW22-26(22-26CH)	*/
		for(i=22;i<27;i++) {sSWMap[ i]=1;}
	}
	if(	NSWIndex) {			/* $SW27-36(27-36CH)	*/
		for(i=27;i<37;i++) {sSWMap[ i]=1;}
	}
	if(	NSWDatalog) {		/* $SW37(37CH)	*/
		sSWMap[37]=1;
	}
	if(	NSWDblk) {			/* $SW38(38CH)	*/
		sSWMap[38]=1;
	}
	
	if(	NSWLogin ) {		/* [NSV660] $SW39(39CH)	*/
		sSWMap[39]=1;
	}
	
	if(	NSWAlarmOption ) {	/* todo 8. [NSV700] $SW40(40CH)	*/
		sSWMap[40]=1;
	}
	
	/////////////////////////////////////////////////////
	/// $SB 関連の開始ｱﾄﾞﾚｽOFFSET及びﾃﾞﾊﾞｲｽ点数確認
	sbswData[TYPE_SYS_SB].sb_sw=0;		/*	SB/SWスイッチ	0:SB 1:SW			*/
	/*	開始アドレス確認						*/
	sStartAddr=0;
	for(i=0;i<4;i++) {					/* 3チャネル分ループ */
		if(sSBMap[i]){
			sStartAddr=i;
			break;
		}
	}
	if(i<4) {
		for(i=3;i>=0;i--) {
			if(sSBMap[i]){
				sEndAddr=i;
				break;
			}
		}
		/*	デバイス点数確認	*/
		sbswData[TYPE_SYS_SB].uLen = (sEndAddr-sStartAddr)+1;
	} else {
		sbswData[TYPE_SYS_SB].sb_sw = -1;				/*	SB/SWスイッチ	-1:通信なし 0:SB 1:SW */
		/// todo 7.	2006.12.12 システムメモリ取得方法変更対応 通信無しでもアドレス値を取得する\n
		// sbswData[TYPE_SYS_SB].uAddress = 0;		/*	通信なし							*/
		sbswData[TYPE_SYS_SB].uLen = 0;
	}
	
	/////////////////////////////////////////////////////
	/// $SW 関連の開始ｱﾄﾞﾚｽOFFSET及びﾃﾞﾊﾞｲｽ点数確認
	sbswData[TYPE_SYS_SW].sb_sw = 1;			/*	SB/SWスイッチ	0:SB 1:SW			*/
	/*	開始アドレス確認						*/
	sStartAddr=0;
	for(i=0;i<MAX_SW_CNT;i++) {			/* 0-27チャネル分ループ */
		if(sSWMap[i]){					/* 先頭有効位置			*/
			sStartAddr=i;				/* その時の先頭ｱﾄﾞﾚｽ	*/
			break;
		}
	}
	/* 終了アドレス確認 */
	if(i<MAX_SW_CNT) {
		for(i=(MAX_SW_CNT-1);i>=0;i--) {	/* 最後のｱﾄﾞﾚｽから確認	*/
			if(sSWMap[i]) {					/* 最終有効位置			*/
				sEndAddr=i;					/* その時の最終ｱﾄﾞﾚｽ	*/
				break;
			}
		}
		/*	デバイス点数確認	*/
		sbswData[TYPE_SYS_SW].uLen = (sEndAddr-sStartAddr)+1;
	} else {
		sbswData[TYPE_SYS_SW].sb_sw = -1;			/*	SB/SWスイッチ	-1:通信なし 0:SB 1:SW */
		/// todo 7.	2006.12.12 システムメモリ取得方法変更対応 通信無しでもアドレス値を取得する\n
		//sbswData[TYPE_SYS_SW].uAddress = 0;		/*	通信なし							*/
		sbswData[TYPE_SYS_SW].uLen = 0;
	}
	
	///todo 4.	2006.09.15 NT互換の際には通信あり
	if( pprgData->getntcompatible() > 0 ){
		sbswData[TYPE_SYS_SB].sb_sw=0;
		sbswData[TYPE_SYS_SW].sb_sw=1;
		sbswData[TYPE_SYS_SE].sb_sw=1;
		
		if( pprgData->GetWindowControlArea( ) > 0 ){
			sbswData[TYPE_SYS_SE].uLen = 9;	///<ウインドウ制御エリアのデバイス点数セット
		}
	}

	//--------------------------------------------------------------------------------------------
	// $SBｱﾄﾞﾚｽ
	SetSBSWSE_Data( sbswData, TYPE_SYS_SB, 4, 5 );

	//--------------------------------------------------------------------------------------------
	// $SWｱﾄﾞﾚｽ
	SetSBSWSE_Data( sbswData, TYPE_SYS_SW, 8, 9 );

	//--------------------------------------------------------------------------------------------
	// $SEｱﾄﾞﾚｽ
	if( pprgData->GetWindowControlArea() > 0 ){
		if ( sbswData[TYPE_SYS_SE].sb_sw != -1 ) {
			SetSBSWSE_Data( sbswData, TYPE_SYS_SE, 15, 16 );
		}
	}
	
	//--------------------------------------------------------------------------------------------
	/// ﾓﾆﾀｻｲｸﾙ回数取得
	n = GetPrivateProfileString(SysIni_key[4].szKey1,SysIni_key[4].szKey2,SysIni_key[4].szDefault,szBuf,256,SysIni_key[4].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	///todo 4.	2006.09.15 [NSV670]NT互換標準化対応 ウインドウ制御エリア
	if(n==0) 	{ sbswData[TYPE_SYS_SB].monitorCycle = sbswData[TYPE_SYS_SW].monitorCycle = sbswData[TYPE_SYS_SE].monitorCycle = 1; }
	else 		{ sbswData[TYPE_SYS_SB].monitorCycle = sbswData[TYPE_SYS_SW].monitorCycle = sbswData[TYPE_SYS_SE].monitorCycle = atoi( szBuf ); }
	
	//--------------------------------------------------------------------------------------------
	/// SB/SWｻｲｸﾙ回数取得
	n = GetPrivateProfileString(SysIni_key[5].szKey1,SysIni_key[5].szKey2,SysIni_key[5].szDefault,szBuf,256,SysIni_key[5].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	///todo 4.	2006.09.15 [NSV670]NT互換標準化対応 ウインドウ制御エリア
	if(n==0) 	{ sbswData[TYPE_SYS_SB].pulseInterval = sbswData[TYPE_SYS_SW].pulseInterval = sbswData[TYPE_SYS_SE].pulseInterval = 5; }
	else 		{ sbswData[TYPE_SYS_SB].pulseInterval = sbswData[TYPE_SYS_SW].pulseInterval = sbswData[TYPE_SYS_SE].pulseInterval = atoi( szBuf ); }
	
	//--------------------------------------------------------------------------------------------
	/// NSV6:OMRON.HSTが無い時は全て監視無しとするためクリアする
	if( nOmronHost == 0 ){
		memset(sSBMap, 0x00, sizeof(sSBMap));
		memset(sSWMap, 0x00, sizeof(sSWMap));
	}
	
	//--------------------------------------------------------------------------------------------
	/// SB/SWﾓﾆﾀ監視ﾌﾗｸﾞｾｯﾄ
	for (int i = 0; i < MAX_SB_CNT; i++){
		if( i==0 && !NSBDrive && NSBBasic ) {
			comData->sbExgFlag[i] = (short)0xfffc;
		} else if( i==0 && NSBDrive && !NSBBasic ) {
			comData->sbExgFlag[i] = 0x0003;
		} else {
			comData->sbExgFlag[i] = (0 != sSBMap[i]) ? 0xffff : 0;
		}
	}
	memcpy(comData->swExgFlag, sSWMap, MAX_SW_CNT * sizeof(short));
}

void SetSBSWSE_Data( SB_SW_Data *sbswData, int nSBSWSEType, int DevTypeKeyNo, int AddressKeyNo )
{
	if( nSBSWSEType >= SB_SW_KIND_NUM ){
		return;
	}

	ConfigData cfg;
	hostRegInfo	hostInfo2;

	int nHostType = 0;
	if(sbswData[nSBSWSEType].nHostID == 0){
		nHostType = 0;
	}else{
		cfg.getHostInfo( sbswData[nSBSWSEType].nHostID, hostInfo2);
		nHostType = hostInfo2.hostType;
	}

	char 	szBuf[256] = {0};
	int n = GetPrivateProfileString(FgwApt_key[DevTypeKeyNo].szKey1,FgwApt_key[DevTypeKeyNo].szKey2, FgwApt_key[DevTypeKeyNo].szDefault, szBuf,256,FgwApt_key[DevTypeKeyNo].szFileName );
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n) {
		/* FGWAPT.INIの設定値は、HEXではっている */
		sbswData[nSBSWSEType].uDevType = (unsigned short)strtol( szBuf, NULL, 16 );
		///チャネル種別をチャネルアクセス用に変換(00/10/02)
		SelectCallDevTypeToChannel( sbswData, nHostType, nSBSWSEType );
	}
	
	n = GetPrivateProfileString(FgwApt_key[AddressKeyNo].szKey1,FgwApt_key[AddressKeyNo].szKey2, FgwApt_key[AddressKeyNo].szDefault, szBuf,256,FgwApt_key[AddressKeyNo].szFileName);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if(n){
		/* FGWAPT.INIの設定値は、HEXではっている */
		sbswData[nSBSWSEType].uAddress = strtol( szBuf, NULL, 16 );

		//DF1機種は特殊フォーマットのためアドレスを分解してパラメータにセット
		if( ISDF1( nHostType ) ){
			DF1_ADDRESS DF1Addr = {0};
			memcpy( ( void* )&DF1Addr, ( void* )&sbswData[nSBSWSEType].uAddress, sizeof( DF1_ADDRESS ) );
			sbswData[nSBSWSEType].uAddress = DF1Addr.nElement;
			sbswData[nSBSWSEType].nBlockNo = DF1Addr.nFileNumber;
		}
		// 横河FA-M3は、リンク番号/ユニット番号部をnBlockNoへ格納
		else if( ISFA_M3( nHostType ) ){
			sbswData[nSBSWSEType].nBlockNo = (sbswData[nSBSWSEType].uAddress & 0x01E00000) >> 21;
			sbswData[nSBSWSEType].uAddress &= 0x000FFFFF;
		}
	}
}


//////////////////////////////////////////////////////////////////
/**
* ウインドウ制御エリアが設定されているか確認する関数である。 \n
* @param	PPANEL_RUN_GLOBAL pprgGlobal \n
* 			I:RUN共通構造体
*
* @return	1:成功/0:失敗 \n
* @see		getSbSwConfigV6() \n
*
*/
static int GetWindowCtlArea( PPANEL_RUN_GLOBAL pprgGlobal )
{
	char szFinsAddress[256] = {0};
	char szVariableType[256] = {0};
	char szVariableOffset[256] = {0};
	
	int nRet = GetPrivateProfileString(FgwApt_key[14].szKey1,FgwApt_key[14].szKey2, FgwApt_key[14].szDefault, szFinsAddress,256,FgwApt_key[15].szFileName);
	RemoveExtraR(szFinsAddress);		//[NSV3 Porting]: to remove extra '\r' from buffer
	int nRet2 = GetPrivateProfileString(FgwApt_key[15].szKey1,FgwApt_key[15].szKey2, FgwApt_key[15].szDefault, szVariableType,256,FgwApt_key[15].szFileName);
	RemoveExtraR(szVariableType);		//[NSV3 Porting]: to remove extra '\r' from buffer
	int nRet3 = GetPrivateProfileString(FgwApt_key[16].szKey1,FgwApt_key[16].szKey2, FgwApt_key[16].szDefault, szVariableOffset,256,FgwApt_key[16].szFileName);
	RemoveExtraR(szVariableOffset);		//[NSV3 Porting]: to remove extra '\r' from buffer
	
	/// 文字列の長さが0の場合セクションが無いと判断し、ウインドウ制御エリアの設定なし。
	if( strlen( szFinsAddress ) == 0  || strlen( szVariableType ) == 0 || strlen( szVariableOffset ) == 0 ||
		/// もしくはデフォルト値がセットされている場合にウインドウ制御エリアの設定なし。
		( strcmp( szFinsAddress, "0.0.0" ) == 0 && strcmp( szVariableType, "00" ) == 0 && strcmp( szVariableOffset, "0000" ) == 0 ) ){
		pprgGlobal->SetWindowControlArea( 0 );
	}else{
		pprgGlobal->SetWindowControlArea( 1 );
	}
	
	return 1;
}

void SetNTCompatibleMode( SB_SW_Data *sbswData )
{
	/// todo 4.[NSV670]2006.11.14 NT互換標準化対応 ウインドウ制御エリアが設定されているかどうかを取得
	if( pprgData->getntcompatible() > 0 ){
		GetWindowCtlArea( pprgData );
	}
	
	///[NSV670]NT互換標準化対応 ウインドウ制御エリア
	if( pprgData->getntcompatible() > 0 ){
		sbswData[TYPE_SYS_SB].nNTCompatible = pprgData->getntcompatible();
		sbswData[TYPE_SYS_SB].nWindowCtlArea = pprgData->GetWindowControlArea();
		sbswData[TYPE_SYS_SW].nNTCompatible = pprgData->getntcompatible();
		sbswData[TYPE_SYS_SW].nWindowCtlArea = pprgData->GetWindowControlArea();
		sbswData[TYPE_SYS_SE].nNTCompatible = pprgData->getntcompatible();
		sbswData[TYPE_SYS_SE].nWindowCtlArea = pprgData->GetWindowControlArea();
	}else{
		sbswData[TYPE_SYS_SB].nNTCompatible = 0;
		sbswData[TYPE_SYS_SB].nWindowCtlArea = 0;
		sbswData[TYPE_SYS_SW].nNTCompatible = 0;
		sbswData[TYPE_SYS_SW].nWindowCtlArea = 0;
		sbswData[TYPE_SYS_SE].nNTCompatible = 0;
		sbswData[TYPE_SYS_SE].nWindowCtlArea = 0;
	}
}

