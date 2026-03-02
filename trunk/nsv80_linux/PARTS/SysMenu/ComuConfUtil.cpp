// ============================================================================
/**
	@file		ComuConfUtil.cpp

	@brief		通信設定画面で使用する関数のprivateな関数を集めたもの
*/
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include <string.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "ComuConf.h"
#include "apthwchk.h"
#include "AptComDef.h"	/*A*/
#include "host.h"		/*A*/
#include "LancRst.h"	/* LANｺﾝﾄﾛｰﾗ有無・RESET用 */
//#include "winemu.h"		/*NSV5*/
#include "apt2api.h"
#include "ConfigData.h"

#define SYS_DBG_PRINT  0  ///< エラー情報出力用
#if SYS_DBG_PRINT
#include <LIB/appdbg.h>
#define SCREENSAVER_TRACE appdbg_printf
#define SYS_DBG_TRACE appdbg_printf
#else
#define SYS_DBG_TRACE noFunc
#endif

//#define SYS_DBG_TRACE printf
// ==========================================================================
//	関数宣言
// ==========================================================================
/// 組み合わせたプロトコルがエラーとなった場合のフレーム番号取得
/// 引数はenum定義のシリアルポートA,B区別
static inline const int GetProtocolErrorPage( SERIAL_PORT_NAME nPort )
{
	if( IsXGAResolution() ){
		if( nPort == SERIAL_PORTA ){
			return 1;
		}else{
			return 2;
		}
	}else{
		if( nPort == SERIAL_PORTA ){
			return 19;
		}else{
			return 20;
		}
	}
}
/// バーコード、モデム、メモリリンクの設定をA,Bに設定した場合のフレーム番号取得
static inline const int GetSameSettingErrorPage()
{
	if( IsXGAResolution() ){
		return 3;
	}else{
		return 21;
	}
}

// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA	*wincmn;		/* NSV5 */

/****************************************************************************/
/**
* SetLocalNet(NSV6.5で新規作成) \n
*   通常のNSのLocalNetworks保存処理 \n
* 
* @param	char		*pBuf		I/O:LocalNetworksの値
*
* @return	なし
*
* @see		SetProfieComuInf
* @note		2006.03.22 [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ対応追加
* @todo 1. 2006.06.15 [NSV660] CB343不具合修正(ﾓﾃﾞﾑから変更したときの処理追加)
* @todo 2. 2006.06.22 [NSV660] 三菱計算機リンク対応 \n
* @todo 3. 2006.08.24 [NSV670] YASKAWA Memobus RTU対応 \n
* @todo 4. 2007.06.20 [NSV700] XtraDrive対応 \n
* @todo 5. 2007.08.07 [NSV700] 三菱Qシリーズ（MCプロトコル）対応 \n
*/
void SetLocalNet( char* pBuf )
{
	char	cData[128]={0};
	char	cWk[32]={0};
	int		i=0;
	int		nFlg=0;
	long	lret=0;

	/* SerialA */
	nFlg = 0;
	for( i=0 ; ; i++ ){
		lret = GetFgwDat( pBuf, cData, i+1, 0 );
		if ( lret <= 0 ) break;
		strcpy( cWk, cData );
		GetCsvDat( cWk, cData, 2, 0 );
		lret = strcmp( cData, "34" );	/* SerialA:NTLK */
		if (!lret ){
			nFlg = 1;
			break;
		}
		lret = strcmp(cData, "44");		/* SerialA:MPRO *A*/
		if (!lret) {
			nFlg = 2;
			break;
		}
		lret = strcmp(cData, "43");		/* SerialA:MEMLINK *B*/
		if (!lret) {
			nFlg = 3;
			break;
		}
		lret = strcmp(cData, "45");		/* SerialA:THERMO *B*/
		if (!lret) {
			nFlg = 4;
			break;
		}
		lret = strcmp(cData, "31");		/* SerialA:HLK */
		if (!lret ){
			nFlg = 5;
			break;
		}
		/// todo . [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない)
		lret = strcmp(cData, "61");		/* SerialA:PRT_HSVM */
		if (!lret ){
			nFlg = 6;
			break;
		}
	}

	if ((sFgwInf.nSerialA == PRT_NTLK1) || (sFgwInf.nSerialA == PRT_NTLKN)) {	/*A*/
		sprintf( cData, "(111,34)" );
		if ( nFlg != 1 ){
			DelFgwDat( pBuf, i+1 );
			strcat( pBuf, cData );
		}
	}else if (sFgwInf.nSerialA == PRT_MPRO) {		/*A*/
		sprintf( cData, "(111,44)" );
		if ( nFlg != 2 ) {
			DelFgwDat( pBuf, i+1 );
			strcat(pBuf, cData);
		}
	}else if (sFgwInf.nSerialA == PRT_MEMLINK) {	/*B*/
		sprintf( cData, "(111,43)" );
		if ( nFlg != 3 ) {
			DelFgwDat( pBuf, i+1 );
			strcat(pBuf, cData);
		}
	// 2006.05.11	[NSV660]新温調ユニット対応
	}else if (sFgwInf.nSerialA == PRT_THERMO || sFgwInf.nSerialA == PRT_CWAYF) {		/*B*/
		sprintf(cData, "(111,45)");
		if ( nFlg != 4 ) {
			DelFgwDat( pBuf, i+1 );
			strcat( pBuf, cData );
		}
	// todo 5. 2007.08.07 対応機種をマクロ化
	}else if ( IS_LOCALNET_TYPE_HLK( sFgwInf.nSerialA ) ) {
		SYS_DBG_TRACE("SetLocalNet IS_LOCALNET_TYPE_HLK sFgwInf.nSerialA=%d\n",sFgwInf.nSerialA);
		
		sprintf( cData, "(111,31)" );
		if ( nFlg != 5 ){
			DelFgwDat( pBuf, i+1 );
			strcat( pBuf, cData );
		}
	}else if (sFgwInf.nSerialA == PRT_HSVM ) {		/* [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない) */
		sprintf( cData, "(111,61)" );
		if ( nFlg != 6 ) {
			DelFgwDat( pBuf, i+1 );
			strcat(pBuf, cData);
		}
	}else{
		DelFgwDat( pBuf, i+1 );
	}
	/* SerialB */
	nFlg = 0;
	for( i=0 ; ; i++ ){
		lret = GetFgwDat( pBuf, cData, i+1, 0 );
		if ( lret <= 0 ) break;
		strcpy( cWk, cData );
		GetCsvDat( cWk, cData, 2, 0 );
		lret = strcmp( cData, "39" );	/* 39がSerialB */
		if (!lret){
			nFlg = 1;
			break;
		}
		lret = strcmp(cData, "49");		/*A* SerialB:MPRO */
		if (!lret) {
			nFlg = 2;
			break;
		}
		lret = strcmp(cData, "48");		/* SerialB:MEMLINK *B*/
		if (!lret) {
			nFlg = 3;
			break;
		}
		lret = strcmp(cData, "50");		/* SerialB:THERMO *B*/
		if (!lret) {
			nFlg = 4;
			break;
		}
		lret = strcmp(cData, "35");		/* SerialB:HLK */
		if (!lret ){
			nFlg = 5;
			break;
		}
		/// todo . [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない)
		lret = strcmp(cData, "62");		/* SerialB:PRT_HSVM */
		if (!lret ){
			nFlg = 6;
			break;
		}
	}
	if ((sFgwInf.nSerialB == PRT_NTLK1) || (sFgwInf.nSerialB == PRT_NTLKN)) {	/*A*/
		sprintf( cData, "(112,39)" );
		if ( nFlg != 1 ){
			DelFgwDat( pBuf, i+1 );
			strcat( pBuf, cData );
		}
	}else if (sFgwInf.nSerialB == PRT_MPRO) {		/*A*/
		sprintf(cData, "(112,49)");
		if ( nFlg != 2 ) {
			DelFgwDat( pBuf, i+1 );
			strcat(pBuf, cData);
		}
	}else if (sFgwInf.nSerialB == PRT_MEMLINK) {	/*B*/
		sprintf( cData, "(112,48)" );
		if ( nFlg != 3 ) {
			DelFgwDat( pBuf, i+1 );
			strcat(pBuf, cData);
		}
	// 2006.05.11	[NSV660]新温調ユニット対応
	}else if (sFgwInf.nSerialB == PRT_THERMO || sFgwInf.nSerialB == PRT_CWAYF) {		/*B*/
		sprintf(cData, "(112,50)");
		if ( nFlg != 4 ) {
			DelFgwDat( pBuf, i+1 );
			strcat( pBuf, cData );
		}
	// todo 5. 2007.08.07 対応機種をマクロ化
	}else if( IS_LOCALNET_TYPE_HLK( sFgwInf.nSerialB ) ) {	// NSV660:ﾏﾙﾁﾍﾞﾝﾀﾞ(MELSEC-FX)
		SYS_DBG_TRACE("SetLocalNet IS_LOCALNET_TYPE_HLK sFgwInf.nSerialB=%d\n",sFgwInf.nSerialB);
		sprintf( cData, "(112,35)" );
		if ( nFlg != 5 ){
			DelFgwDat( pBuf, i+1 );
			strcat( pBuf, cData );
		}
	}else if (sFgwInf.nSerialB == PRT_HSVM ) {		/* [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない) */
		sprintf( cData, "(112,62)" );
		if ( nFlg != 6 ) {
			DelFgwDat( pBuf, i+1 );
			strcat(pBuf, cData);
		}
	}else{
		DelFgwDat( pBuf, i+1 );
	}

	/* ControlerLink 2001.08.01 */
	nFlg = 0;
	for( i=0 ; ; i++ ){
		lret = GetFgwDat( pBuf, cData, i+1, 0 );
		if ( lret <= 0 ) break;
		strcpy( cWk, cData );
		GetCsvDat( cWk, cData, 2, 0 );
		lret = strcmp( cData, "18" );	/* 18がCLK */
		if ( lret == 0 ){
			nFlg = 1;
			break;
		}
	}
	if (  sFgwInf.nClk == 1 ){
		sprintf( cData, "(%d,18)", sFgwInf.nClkNet );
		if ( nFlg == 0 ){
			strcat( pBuf, cData );
		}
		else{
			ChgFgwDat( pBuf, cData, i+1 );
		}
	}
	else{
		DelFgwDat( pBuf, i+1 );
	}

	return;
}

/****************************************************************************/
/**
* SetLocalNet_NSJ(NSV6.5で新規作成) \n
*   NSJ用のLocalNetworks保存処理 \n
* 
* @param	char		*pBuf		I/O:LocalNetworksの値
*
* @return	なし
*
* @see		SetProfieComuInf
* @todo 1. 2006.06.15 [NSV660] CB343不具合修正(ﾓﾃﾞﾑから変更したときの処理追加)
* @todo 2. 2006.06.22 [NSV660] 三菱計算機リンク対応 \n
* @todo 3. 2006.08.24 [NSV670] YASKAWA Memobus RTU対応 \n
* @todo 4. 2007.06.20 [NSV700] XtraDrive対応 \n
* @todo 5. 2007.08.07 [NSV700] 三菱Qシリーズ（MCプロトコル）対応 \n
*/
void SetLocalNet_NSJ( char* pBuf )
{
	char	cData[128]={0};
	char	cWk[32]={0};
	int		i=0;
	int		nFlg=0;
	long	lret=0;

	char	cNTLK_0[8]		={"94"};
	char	cMEMLINK_0[8]	={"103"};
	char	cMPRO_0[8]		={"104"};
	char	cTHERMO_0[8]	={"105"};
	char	cHLK_0[8]		={"91"};
	char	cNTLK_1[8]		={"99"};
	char	cMEMLINK_1[8]	={"108"};
	char	cMPRO_1[8]		={"109"};
	char	cTHERMO_1[8]	={"110"};
	char	cHLK_1[8]		={"95"};
	char	cCLK[8]			={"80"};
	char	cHSVM_0[8]		={"121"};	// todo 1. [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない)
	char	cHSVM_1[8]		={"122"};	// todo 1. [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない)

	/* SerialA */
	nFlg = 0;
	for( i=0 ; ; i++ ){
		lret = GetFgwDat( pBuf, cData, i+1, 0 );
		if ( lret <= 0 ) break;
		strcpy( cWk, cData );
		GetCsvDat( cWk, cData, 2, 0 );
		lret = strcmp( cData, cNTLK_0 );	/* SerialA:NTLK */
		if (!lret ){
			nFlg = 1;
			break;
		}
		lret = strcmp(cData, cMPRO_0);		/* SerialA:MPRO *A*/
		if (!lret) {
			nFlg = 2;
			break;
		}
		lret = strcmp(cData, cMEMLINK_0);	/* SerialA:MEMLINK *B*/
		if (!lret) {
			nFlg = 3;
			break;
		}
		lret = strcmp(cData, cTHERMO_0);	/* SerialA:THERMO *B*/
		if (!lret) {
			nFlg = 4;
			break;
		}
		lret = strcmp(cData, cHLK_0);		/* SerialA:HLK */
		if (!lret ){
			nFlg = 5;
			break;
		}
		/// todo . [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない)
		lret = strcmp(cData, cHSVM_0);		/* SerialA:PRT_HSVM */
		if (!lret ){
			nFlg = 6;
			break;
		}
	}
	if ((sFgwInf.nSerialA == PRT_NTLK1) || (sFgwInf.nSerialA == PRT_NTLKN)) {	/*A*/
		if ( nFlg != 1 ){
			DelFgwDat( pBuf, i+1 );
			sprintf( cData, "(111,%s)", cNTLK_0 );
			strcat( pBuf, cData );
		}
	}else if (sFgwInf.nSerialA == PRT_MPRO) {		/*A*/
		if ( nFlg != 2 ) {
			DelFgwDat( pBuf, i+1 );
			sprintf( cData, "(111,%s)", cMPRO_0 );
			strcat(pBuf, cData);
		}
	}else if (sFgwInf.nSerialA == PRT_MEMLINK) {	/*B*/
		if ( nFlg != 3 ) {
			DelFgwDat( pBuf, i+1 );
			sprintf( cData, "(111,%s)", cMEMLINK_0 );
			strcat(pBuf, cData);
		}
	// 2006.05.11	[NSV660]新温調ユニット対応
	}else if (sFgwInf.nSerialA == PRT_THERMO || sFgwInf.nSerialA == PRT_CWAYF) {		/*B*/
		if ( nFlg != 4 ) {
			DelFgwDat( pBuf, i+1 );
			sprintf(cData, "(111,%s)", cTHERMO_0);
			strcat( pBuf, cData );
		}
	// todo 5. 2007.08.07 対応機種をマクロ化
	}else if ( IS_LOCALNET_TYPE_HLK( sFgwInf.nSerialA ) ) {	
		SYS_DBG_TRACE("SetLocalNet_NSJ IS_LOCALNET_TYPE_HLK sFgwInf.nSerialA=%d\n",sFgwInf.nSerialA);
		
		if ( nFlg != 5 ){
			DelFgwDat( pBuf, i+1 );
			sprintf( cData, "(111,%s)", cHLK_0 );
			strcat( pBuf, cData );
		}
	}else if (sFgwInf.nSerialA == PRT_HSVM ) {		/* [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない) */
		if ( nFlg != 6 ) {
			DelFgwDat( pBuf, i+1 );
			sprintf( cData, "(111,%s)", cHSVM_0 );
			strcat( pBuf, cData );
		}
	}else{
		DelFgwDat( pBuf, i+1 );
	}

	/* SerialB */
	nFlg = 0;
	for( i=0 ; ; i++ ){
		lret = GetFgwDat( pBuf, cData, i+1, 0 );
		if ( lret <= 0 ) break;
		strcpy( cWk, cData );
		GetCsvDat( cWk, cData, 2, 0 );
		lret = strcmp( cData, cNTLK_1 );	/* 99がSerialB */
		if (!lret){
			nFlg = 1;
			break;
		}
		lret = strcmp(cData, cMPRO_1);		/* SerialB:MPRO *A*/
		if (!lret) {
			nFlg = 2;
			break;
		}
		lret = strcmp(cData, cMEMLINK_1);	/* SerialB:MEMLINK *B*/
		if (!lret) {
			nFlg = 3;
			break;
		}
		lret = strcmp(cData, cTHERMO_1);	/* SerialB:THERMO *B*/
		if (!lret) {
			nFlg = 4;
			break;
		}
		lret = strcmp(cData, cHLK_1);		/* SerialB:HLK */
		if (!lret ){
			nFlg = 5;
			break;
		}
		// todo . [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない)
		lret = strcmp(cData, cHSVM_1);		/* SerialA:PRT_HSVM */
		if (!lret ){
			nFlg = 6;
			break;
		}
	}
	if ((sFgwInf.nSerialB == PRT_NTLK1) || (sFgwInf.nSerialB == PRT_NTLKN)) {	/*A*/
		if ( nFlg != 1 ){
			DelFgwDat( pBuf, i+1 );
			sprintf( cData, "(112,%s)", cNTLK_1 );
			strcat( pBuf, cData );
		}
	}else if (sFgwInf.nSerialB == PRT_MPRO) {		/*A*/
		if ( nFlg != 2 ) {
			DelFgwDat( pBuf, i+1 );
			sprintf(cData, "(112,%s)", cMPRO_1);
			strcat(pBuf, cData);
		}
	}else if (sFgwInf.nSerialB == PRT_MEMLINK) {	/*B*/
		if ( nFlg != 3 ) {
			DelFgwDat( pBuf, i+1 );
			sprintf( cData, "(112,%s)", cMEMLINK_1 );
			strcat(pBuf, cData);
		}
	// 2006.05.11	[NSV660]新温調ユニット対応
	}else if (sFgwInf.nSerialB == PRT_THERMO || sFgwInf.nSerialB == PRT_CWAYF) {		/*B*/
		if ( nFlg != 4 ) {
			DelFgwDat( pBuf, i+1 );
			sprintf(cData, "(112,%s)", cTHERMO_1);
			strcat( pBuf, cData );
		}
	// todo 5. 2007.08.07 対応機種をマクロ化
	}else if ( IS_LOCALNET_TYPE_HLK( sFgwInf.nSerialB ) ) {	
		if ( nFlg != 5 ){
			DelFgwDat( pBuf, i+1 );
			sprintf( cData, "(112,%s)", cHLK_1);
			strcat( pBuf, cData );
		}
	}else if (sFgwInf.nSerialB == PRT_HSVM ) {		/* [NSV660] CB343不具合修正(ﾓﾃﾞﾑがない) */
		if ( nFlg != 6 ) {
			DelFgwDat( pBuf, i+1 );
			sprintf( cData, "(112,%s)", cHSVM_1 );
			strcat( pBuf, cData );
		}
	}else{
		DelFgwDat( pBuf, i+1 );
	}

	/* ControlerLink */
	nFlg = 0;
	for( i=0 ; ; i++ ){
		lret = GetFgwDat( pBuf, cData, i+1, 0 );
		if ( lret <= 0 ) break;
		strcpy( cWk, cData );
		GetCsvDat( cWk, cData, 2, 0 );
		lret = strcmp( cData, cCLK );	/* 80がCLK */
		if ( lret == 0 ){
			nFlg = 1;
			break;
		}
	}
	if ( sFgwInf.nClk == 1 ){
		sprintf( cData, "(%d,%s)", sFgwInf.nClkNet, cCLK );
		if ( nFlg == 0 ){
			strcat( pBuf, cData );
		}
		else{
			ChgFgwDat( pBuf, cData, i+1 );
		}
	}
	else{
		DelFgwDat( pBuf, i+1 );
	}

	return;
}

/****************************************************************************/
/**
* CheckPrVersion(バージョン別プロトコル使用許可チェック NSV6で新規作成) \n
*   プロトコル種別の番号   \n
*   1:使用しない	Ver1.0 \n
*   2:NT Link 1:1	Ver1.0 \n
*   3:NT Link 1:N	Ver1.0 \n
*   4:MPROC			Ver4.1 (Ver1.0)\n
*   5:BCR			Ver1.0 \n
*   6:THERMO		Ver4.1 \n
*   7:MEMLINK		Ver4.1 \n
*   8:HLK			Ver6.0 \n
*   9:MODEM			Ver6.0 \n
*  11:SIEMENSE		Ver6.6 \n
*  12:MIFX			Ver6.6 \n
*  13:MI_C24		Ver6.6 \n
*  14:CWAYF			Ver6.6 \n
*  15:MEMOBUS		Ver6.7 \n
*  16:CWAYF_XD		Ver7.0 \n
*  20:MIQ_QNA		Ver7.0 \n
*   ［注意：三菱PLCはﾎｽﾄ設定でﾁｪｯｸするためVer1扱い。どのVersionでもOKとする］\n
* 
* @param	void		*pvPnlHndl		I:部品ハンドル
* @param	short		*nProtocol		I/O:プロトコル種別の番号
* @param	short		nKeyBtn			I:キーボタン(KEY_BTN_DWN/KEY_BTN_UP)
* @param	short		nPort			I:NS_PORT_A_NUM:PortA NS_PORT_B_NUM:PortB
*
* @return	short	0 : 現バージョンでは使用不可能なプロトコル\n
*					1 : 現バージョンで使用可能なプロトコル
*				   -1 : 現バージョンで飛ばす必要のあるプロトコル[NSV660]
*
* @see		CheckVenderProtocol
* @note		2006.02.20 [NSV660] 三菱FX,Siemense対応
* @todo 1.	2006.08.24 [NSV670] YASKAWA Memobus RTU対応
* @todo 2.	2007.06.20 [NSV700] XtraDrive対応
* @todo 3.	2007.08.07 [NSV700] 三菱Qシリーズ(MCプロトコル)対応 引数にポートA,Bの判断を追加
* @todo 4.	2007.09.27 [NSV800] RockWell DF1対応 DF1のプロトコル番号を渡す。
* @todo 5.	2008.01.09 [NSV800] Modbus RTU対応
* @todo 6.	2008.04.22 [NSV700] 横河FA-M3対応
*/
short CheckPrVersion(void *pvPnlHndl, short *nProtocol, short nKeyBtn, short nPort ){
	BOOL	bRet = FALSE;
	WORD	wVersion;
	short 	nProt= *nProtocol;
	HOST	HostData = {0};
	int		nHostID = 0;
	short	nPortNo = ( nPort == NS_PORT_A_NUM ) ? NS_PORT_A_NUM : NS_PORT_B_NUM;
	if( pvPnlHndl == NULL ){ return 0; }
	
// 2008.05.15 [不具合修正]ExtGetHostNameの引数が固定(nPortNo)であったため､nHostIDを引数にする。 ここから↓
//	// todo 3. ホスト情報取得
//	if( !ExtGetHostName( nPortNo, &HostData ) ) {
//		// 見つからなかった場合、ホストＩＤ3以降を探す（MEMOBUS,MCﾌﾟﾛﾄｺﾙ）
//		for( nHostID = 3; nHostID < MAX_HOST; nHostID++ ){
//			if( !ExtGetHostName( nPortNo, &HostData ) ){
//				// NOP
//			}else{
//				break;
//			}
//		}
//		// 見つからなかった場合
//		if( nHostID == MAX_HOST ){
//			HostData.wTarget = PLC_TYPE_SERIAL;
//		}
//	}
	// todo 3. ホスト情報取得
	if( !ExtGetHostName( nPortNo, &HostData ) ) {
		// 見つからなかった場合、ホストＩＤ3以降を探す（MEMOBUS,MCﾌﾟﾛﾄｺﾙ）
		for( nHostID = 3; nHostID < MAX_HOST; nHostID++ ){
			bRet = ExtGetHostName( nHostID, &HostData );
			if( nPortNo == NS_PORT_A_NUM ){
				// シリアルポートAのチェック
				if (bRet && HostData.wNetwork == 111) {		// ホスト情報取得成功
					break;
				}
			}else{
				// シリアルポートBのチェック
				if (bRet && HostData.wNetwork == 112) {		// ホスト情報取得成功
				break;
			}
		}
		}
		// 見つからなかった場合
		if( nHostID >= MAX_HOST ){
			HostData.wTarget = PLC_TYPE_SERIAL;
		}
	}
// 2008.05.15 ここまで↑
	
	/// [NSV660] キーボタンによりプロトコルを加減算する
	if( nKeyBtn==KEY_BTN_DWN ) {
		nProt++;
		if( nProt==PRT_SENSOR ) {	/* センサー設定は未サポート */
			nProt++;
		}
		// 2006.05.31	[NSV660]新温調対応
		if( nProt==PRT_MI_C24){
			nProt++;
		}
//==============================================================
//[NSV3 Porting] not required as per new SysMenu specs. for NSv3
//==============================================================
#ifdef _LINUX
		if(nProt==PRT_THERMO){	
			nProt++;
		}
		if(nProt==PRT_HSVM){
			nProt+=2;
		}
#endif
	} else {
		nProt--;
		if( nProt==PRT_SENSOR ) {	/* センサー設定は未サポート */
			nProt--;
		}
		// 2006.05.31	[NSV660]新温調対応
		if( nProt==PRT_MI_C24){
			nProt--;
		}
//==============================================================
//[NSV3 Porting] not required as per new SysMenu specs. for NSv3
//==============================================================
#ifdef _LINUX
		if(nProt==PRT_THERMO){
			nProt--;
		}
		if(nProt==PRT_HSVM){
			nProt--;
		}
#endif
	}

	/* バージョンを取得する */
	wVersion = IPSSGetProjectVersion( pvPnlHndl );
	/* 現在設定可能な最大Noを超えたら「使用しない」にする */
	SYS_DBG_TRACE("CheckPrVersion wVersion=0x%x,nProtocol=%d\n",wVersion,nProt);
	/* Ver4.10以降で温調、メモリリンクをサポート */
	if( (nProt >= PRT_THERMO) && (wVersion < 0x0410) ){
		*nProtocol = PRT_NONE;
		return 0;
	}
	/* Ver6.00以降で上位リンク、モデムをサポート */
	else if( (nProt >= PRT_HLK) && (wVersion < 0x0600) ){
		*nProtocol = PRT_NONE;
		return 0;
	}
	/* [NSV660]Ver6.60以降でマルチベンダをサポート */
	else if( (nProt >= PRT_MVEN_SI) && (wVersion < 0x0660) ){
		*nProtocol = PRT_NONE;
		return 0;
	} 
	// 2006.05.31	[NSV660]新温調対応
	else if( (nProt > PRT_CWAYF) && (wVersion <= 0x0660) ) {
		*nProtocol = PRT_NONE;
		return 0;
	}
	// todo 1. [NSV670] Memobus RTU対応
	else if( (nProt > PRT_MVEN_RTU) && (wVersion <= 0x0670) ) {
		*nProtocol = PRT_NONE;
		return 0;
	}
	// todo 2. [NSV700] XtraDrive対応
	// todo 3. [NSV700] 三菱Qシリーズ(MCプロトコル)対応
	// todo 6. [NSV700] 横河FA-M3対応（PRT_MVEN_MIQ_QNA->PRT_MVEN_FA_M3)
	else if( ( nProt > PRT_MVEN_FA_M3 ) && ( wVersion <= 0x0700 ) ) {
		*nProtocol = PRT_NONE;
		return 0;
	}
	SYS_DBG_TRACE("CheckPrVersion wVersion=0x%x,*nProtoco=%d\n",wVersion,*nProtocol);


	/* Ver4.10以降で温調、メモリリンクをサポート */
	if( nProt < PRT_NONE ) {
		if( wVersion < 0x0410 ){
			*nProtocol = PRT_BCR;
			return 0;
		}
		/* Ver6.00以降で上位リンク、モデムをサポート */
		else if( wVersion < 0x0600 ){
			*nProtocol = PRT_MEMLINK;
			return 0;
		}
		else if( wVersion < 0x0660 ){
			*nProtocol = PRT_HSVM;
			return 0;
		}
		else if( wVersion < 0x0670 ){
		// 2006.05.31	[NSV660]新温調対応
			*nProtocol = PRT_CWAYF;
			return 0;
		}
		else if( wVersion < 0x0700 ){
			// todo 1. [NSV670] Memobus RTU対応
			*nProtocol = PRT_MVEN_RTU;
			return 0;
		}
		else {
			// todo 3. ホスト情報で処理を分岐
			if( HostData.wTarget == PLC_TYPE_XTRADRIVE ){
				// todo 2. [NSV700] XtraDrive対応
				*nProtocol = PRT_MVEN_CWAY_XD;
			// todo 4. DF1対応
			}else if( ISDF1( HostData.wTarget ) ){
				// DF1用プロトコル
				*nProtocol = PRT_MVEN_DF1_SLC;
			// todo 5. Modbus RTU対応
			}else if( ISMODBUS( HostData.wTarget ) ){
				// Modbus RTU用プロトコル
				*nProtocol = PRT_MVEN_RTU;			
			// todo 6. 横河FA-M3対応
			}else if( ISFA_M3( HostData.wTarget ) ){
				// 横河FA-M3用プロトコル
				*nProtocol = PRT_MVEN_FA_M3;
			}else{
				// 三菱Q
				*nProtocol = PRT_MVEN_MIQ_QNA;
			}	
			SYS_DBG_TRACE("CheckPrVersion wTarget(%d)nProtocol(%d)\n",HostData.wTarget,*nProtocol);

			return 0;
		}
	}
	SYS_DBG_TRACE("CheckPrVersion nProtocol=%d\n",nProt);
	*nProtocol = nProt;

	return 1;
}

////////////////////////////////////////////////////////////////////////////////
/**
* SerialA,B両方に同時設定できないプロトコルのチェック<BR>
* バーコードリーダ・メモリリンク・NSV6:モデムが両ポートに設定されている場合に
* $TRにエラーのフレーム番号をセットしエラーを表示する。<BR>
* 
* @param	int		nProtocolA		I:部品ハンドル
* @param	int		nProtocolB		I/O:プロトコル種別の番号
*
* @return	bool	true : 同時設定できないプロトコル<BR>
*					false : エラーでない
*
* @see		CheckSerialPortProtocol
* @note		2008.06.16 [NSV802] NS15対応 関数化 新規作成
*/
static bool CheckErrorSamePort( int nProtocolA, int nProtocolB )
{
	/* SerialA,B両方に同時設定できないプロトコルのチェック */
	/* バーコードリーダ・メモリリンク・NSV6:モデム */
	if (((nProtocolA == PRT_BCR)     && (nProtocolB == PRT_BCR))     ||
		((nProtocolA == PRT_MEMLINK) && (nProtocolB == PRT_MEMLINK)) ||
		((nProtocolA == PRT_HSVM)    && (nProtocolB == PRT_HSVM))    ){
		// 設定異常のページに切り替えて終了
		int nPage = 21;	/*B*/
		VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nPage);
		return true;
	}
	
	return false;
}

/****************************************************************************/
/*モジュール名称: CheckSerialPortProtocol									*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: シリアルポートプロトコルチェック							*/
/*呼 出 し 形 式: short CheckSerialPortProtocol(pvPnlHndl, ucMode)			*/
/*--------------------------------------------------------------------------*/
/*引		  数: void *pvPnlHndl		: ユーザ部品インターフェース構造体	*/
/*				: unsigned char ucCFlag	: チェックフラグ					*/
/*				: 						:	CP_A	: ポートAチェック		*/
/*				: 						:	CP_B	: ポートBチェック		*/
/*				: 						:	CP_BR	: BCRチェック			*/
/*リ タ ー ン 値: 0:プロトコル正常											*/
/*				: 1:シリアルポートA 不正プロトコル							*/
/*				: 2:シリアルポートB 不正プロトコル							*/
/*				: 3:A/B共にバーコードリーダ									*/
/*機		  能: シリアルポートに設定されたプロトコルの有効/無効をチェック	*/
/*				: する.														*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: 1.シリアルポートAのチェック								*/
/*				: 	ホストのPLCタイプを参照し、サポート範囲のプロトコルか	*/
/*				: 	チェックする.											*/
/*				: 	サポート外の場合は、設定異常のページに切り替える.		*/
/*				: 2.シリアルポートBのチェック								*/
/*				: 	ホストのPLCタイプを参照し、サポート範囲のプロトコルか	*/
/*				: 	チェックする.											*/
/*				: 	サポート外の場合は、設定異常のページに切り替える.		*/
/*				: 3.バーコードリーダチェック								*/
/*				: 	シリアルポートA/Bが共にバーコードリーダの場合、異常の	*/
/*				: 	ページに切り替える.										*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 大貫	  :02/12/14:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV6	: 清水		  :04/03/19:上位リンク・モデム追加				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV66: 中田		  :06/02/15:マルチベンダ追加					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV66: 石井		  :06/05/11:新温調ユニット追加					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV67: 中田		  :06/08/24:YASUKAWA MemobusRTU追加				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV70: 佐藤		  :07/06/20:XtraDrive追加						*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV70: 佐藤		  :07/08/07:三菱Qシリーズ（MCプロトコル）追加	*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV80: 佐藤		  :07/09/27:Rockwell DF1 追加					*/	
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 : NSV70: TCS若森	  :08/04/21:横河FA-M3対応						*/
/****************************************************************************/
#define ERROR_NTLK1(id)		(nErrorTable[PRT_NTLK1][(id)]   = 1)	
#define ERROR_NTLKN(id)		(nErrorTable[PRT_NTLKN][(id)]   = 1)	
#define ERROR_MPRO(id)		(nErrorTable[PRT_MPRO][(id)]    = 1)	
#define ERROR_BCR(id)	   	(nErrorTable[PRT_BCR][(id)]     = 1)	
#define ERROR_THERMO(id)   	(nErrorTable[PRT_THERMO][(id)]  = 1)	
#define ERROR_MEMLINK(id)  	(nErrorTable[PRT_MEMLINK][(id)] = 1)	
#define ERROR_HLK(id)	   	(nErrorTable[PRT_HLK][(id)]     = 1)	
#define ERROR_MVEN_SI(id)	(nErrorTable[PRT_MVEN_SI][(id)]    = 1)				// [NSV660]ﾏﾙﾁﾍﾞﾝﾀﾞ用追加
#define ERROR_MVEN_FX(id)	(nErrorTable[PRT_MVEN_FX][(id)]    = 1)				// [NSV660]ﾏﾙﾁﾍﾞﾝﾀﾞ用追加
#define ERROR_CWAYF(id)		(nErrorTable[PRT_CWAYF][(id)]    = 1)				// [NSV660]新温調ユニット用追加
#define ERROR_MVEN_C24(id)	(nErrorTable[PRT_MI_C24][(id)]    = 1)				// [NSV660]計算機リンク対応追加
#define ERROR_MVEN_RTU(id)	(nErrorTable[PRT_MVEN_RTU][(id)]  = 1)				// [NSV670]YASKAWA MemobusRTU対応追加
#define ERROR_MVEN_CWAYF_XD(id)	( nErrorTable[PRT_MVEN_CWAY_XD][(id)]  = 1 )	// [NSV700]XtraDrive追加
#define ERROR_MVEN_MIQ_QNA(id)	( nErrorTable[PRT_MVEN_MIQ_QNA][(id)]  = 1 )	// [NSV700]三菱Qシリーズ（MCプロトコル）追加
#define ERROR_MVEN_DF1(id)	( nErrorTable[PRT_MVEN_DF1_SLC][(id)]  = 1 )		// [NSV800]Rockwell DF1追加
#define ERROR_MVEN_YOKOGAWA_CLINK(id)	( nErrorTable[PRT_MVEN_FA_M3][(id)]  = 1 )	// [NSV700]横河FA-M3追加

short CheckSerialPortProtocol(void *pvPnlHndl, unsigned char ucCFlag)
{
	short	nProtocolA = 0;					// シリアルポートAのプロトコル
	short	nProtocolB = 0;					// シリアルポートBのプロトコル
	HOST	hostData = {0};					// ホスト情報
	short	nPage = 0;						// ページ番号
	short	nError = 0;						// エラー情報

	BOOL	bRet = FALSE;
	SHORT	nRet = 0;
	ULONG	ulRet = 0;
	short	nHostID = 3;
	
	/* nErrorTable[Protocol][Target ID]	*/
	// テーブルのＭＡＸ値分の領域を確保しておくこと。
	short nErrorTable[PRT_MAX_NUM][100] = { 0 };
	
	/* ﾌﾟﾛﾄｺﾙ毎にﾎｽﾄ登録で設定されたﾎｽﾄﾀｲﾌﾟをｻﾎﾟｰﾄしない場合の設定をする */
	ERROR_NTLK1(PLC_TYPE_MIA);
	ERROR_NTLK1(PLC_TYPE_MIQ);
	ERROR_NTLK1(PLC_TYPE_E5ZN);
	ERROR_NTLK1(PLC_TYPE_E5xN);
	ERROR_NTLK1(PLC_TYPE_E5xR);
	ERROR_NTLK1(PLC_TYPE_SS7);		// [NSV660]Siemens
	ERROR_NTLK1(PLC_TYPE_MIFX);		// [NSV660]三菱FX
	ERROR_NTLK1(PLC_TYPE_MIC24);	// [NSV660]三菱計算機リンク
	ERROR_NTLK1(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_NTLK1(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_NTLK1(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_NTLK1(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_NTLK1(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_NTLK1(PLC_TYPE_RTU_MP);	// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_NTLK1(PLC_TYPE_XTRADRIVE);// [NSV700]XtraDrive
	ERROR_NTLK1(PLC_TYPE_MIQ_MC);	// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_NTLK1(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_NTLK1(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_NTLK1(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_NTLK1(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_NTLK1(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_NTLK1(PLC_TYPE_FA_M3);			// [NSV700]横河FA-M3
	
	ERROR_NTLKN(PLC_TYPE_MIA);
	ERROR_NTLKN(PLC_TYPE_MIQ);
	ERROR_NTLKN(PLC_TYPE_E5ZN);
	ERROR_NTLKN(PLC_TYPE_E5xN);
	ERROR_NTLKN(PLC_TYPE_E5xR);
	ERROR_NTLKN(PLC_TYPE_SS7);		// [NSV660]Siemens
	ERROR_NTLKN(PLC_TYPE_MIFX);		// [NSV660]三菱FX
	ERROR_NTLKN(PLC_TYPE_MIC24);	// [NSV660]三菱計算機リンク
	ERROR_NTLKN(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_NTLKN(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_NTLKN(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_NTLKN(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_NTLKN(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_NTLKN(PLC_TYPE_RTU_MP);	// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_NTLKN(PLC_TYPE_XTRADRIVE);// [NSV700]XtraDrive
	ERROR_NTLKN(PLC_TYPE_MIQ_MC);	// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_NTLKN(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_NTLKN(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_NTLKN(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_NTLKN(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_NTLKN(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_NTLKN(PLC_TYPE_FA_M3);			// [NSV700]横河FA-M3

	
	ERROR_MPRO(PLC_TYPE_SERIAL);
	ERROR_MPRO(PLC_TYPE_NONE);
	ERROR_MPRO(PLC_TYPE_CV);
	ERROR_MPRO(PLC_TYPE_CS1);
	ERROR_MPRO(PLC_TYPE_E5ZN);
	ERROR_MPRO(PLC_TYPE_E5xN);
	ERROR_MPRO(PLC_TYPE_E5xR);
	ERROR_MPRO(PLC_TYPE_SS7);		// [NSV660]Siemens
	ERROR_MPRO(PLC_TYPE_MIFX);		// [NSV660]三菱FX
	ERROR_MPRO(PLC_TYPE_MIC24);		// [NSV660]三菱計算機リンク
	ERROR_MPRO(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_MPRO(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_MPRO(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_MPRO(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_MPRO(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_MPRO(PLC_TYPE_RTU_MP);	// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_MPRO(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_MPRO(PLC_TYPE_MIQ_MC);	// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_MPRO(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_MPRO(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_MPRO(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_MPRO(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_MPRO(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_MPRO(PLC_TYPE_FA_M3);				// [NSV700]横河FA-M3

	ERROR_THERMO(PLC_TYPE_NONE);
	ERROR_THERMO(PLC_TYPE_CV);
	ERROR_THERMO(PLC_TYPE_CS1);
	ERROR_THERMO(PLC_TYPE_MIA);
	ERROR_THERMO(PLC_TYPE_MIQ);
	ERROR_THERMO(PLC_TYPE_SS7);			// [NSV660]Siemens
	ERROR_THERMO(PLC_TYPE_MIFX);		// [NSV660]三菱FX
	ERROR_THERMO(PLC_TYPE_MIC24);		// [NSV660]三菱計算機リンク
	ERROR_THERMO(PLC_TYPE_EJ1);			// [NSV660]新温調ユニット
	ERROR_THERMO(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_THERMO(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_THERMO(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_THERMO(PLC_TYPE_RTU);			// [NSV670]Memobus RTU
	ERROR_THERMO(PLC_TYPE_RTU_MP);		// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_THERMO(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_THERMO(PLC_TYPE_MIQ_MC);		// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_THERMO(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_THERMO(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_THERMO(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_THERMO(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_THERMO(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_THERMO(PLC_TYPE_FA_M3);			// [NSV700]横河FA-M3
	
	ERROR_HLK(PLC_TYPE_MIA);
	ERROR_HLK(PLC_TYPE_MIQ);
	ERROR_HLK(PLC_TYPE_E5ZN);
	ERROR_HLK(PLC_TYPE_E5xN);
	ERROR_HLK(PLC_TYPE_E5xR);
	ERROR_HLK(PLC_TYPE_SS7);		// [NSV660]Siemens
	ERROR_HLK(PLC_TYPE_MIFX);		// [NSV660]三菱FX
	ERROR_HLK(PLC_TYPE_MIC24);		// [NSV660]三菱計算機リンク
	ERROR_HLK(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_HLK(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_HLK(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_HLK(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_HLK(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_HLK(PLC_TYPE_RTU_MP);		// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_HLK(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_HLK(PLC_TYPE_MIQ_MC);		// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_HLK(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_HLK(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_HLK(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_HLK(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_HLK(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_HLK(PLC_TYPE_FA_M3);				// [NSV700]横河FA-M3
	
	/// [NSV660] マルチベンダ用定義追加
	ERROR_MVEN_SI(PLC_TYPE_SERIAL);
	ERROR_MVEN_SI(PLC_TYPE_NONE);
	ERROR_MVEN_SI(PLC_TYPE_CV);
	ERROR_MVEN_SI(PLC_TYPE_CS1);
	ERROR_MVEN_SI(PLC_TYPE_E5ZN);
	ERROR_MVEN_SI(PLC_TYPE_E5xN);
	ERROR_MVEN_SI(PLC_TYPE_E5xR);
	ERROR_MVEN_SI(PLC_TYPE_MIA);
	ERROR_MVEN_SI(PLC_TYPE_MIQ);
	ERROR_MVEN_SI(PLC_TYPE_MIFX);
	ERROR_MVEN_SI(PLC_TYPE_MIC24);		// [NSV660]三菱計算機リンク
	ERROR_MVEN_SI(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_MVEN_SI(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_MVEN_SI(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_SI(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_SI(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_MVEN_SI(PLC_TYPE_RTU_MP);		// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_MVEN_SI(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_MVEN_SI(PLC_TYPE_MIQ_MC);		// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_MVEN_SI(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_MVEN_SI(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_MVEN_SI(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_MVEN_SI(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_MVEN_SI(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_MVEN_SI(PLC_TYPE_FA_M3);				// [NSV700]横河FA-M3
	
	/// [NSV660] マルチベンダ用定義追加
	ERROR_MVEN_FX(PLC_TYPE_SERIAL);
	ERROR_MVEN_FX(PLC_TYPE_NONE);
	ERROR_MVEN_FX(PLC_TYPE_CV);
	ERROR_MVEN_FX(PLC_TYPE_CS1);
	ERROR_MVEN_FX(PLC_TYPE_E5ZN);
	ERROR_MVEN_FX(PLC_TYPE_E5xN);
	ERROR_MVEN_FX(PLC_TYPE_E5xR);
	ERROR_MVEN_FX(PLC_TYPE_MIA);
	ERROR_MVEN_FX(PLC_TYPE_SS7);
	ERROR_MVEN_FX(PLC_TYPE_MIC24);		// [NSV660]三菱計算機リンク
	ERROR_MVEN_FX(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_MVEN_FX(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_MVEN_FX(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_FX(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_FX(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_MVEN_FX(PLC_TYPE_RTU_MP);		// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_MVEN_FX(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_MVEN_FX(PLC_TYPE_MIQ_MC);		// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_MVEN_FX(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_MVEN_FX(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_MVEN_FX(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_MVEN_FX(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_MVEN_FX(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_MVEN_FX(PLC_TYPE_FA_M3);				// [NSV700]横河FA-M3
	
	/// [NSV660] 新温調ユニット用定義追加
	ERROR_CWAYF(PLC_TYPE_SERIAL);
	ERROR_CWAYF(PLC_TYPE_NONE);
	ERROR_CWAYF(PLC_TYPE_CV);
	ERROR_CWAYF(PLC_TYPE_CS1);
	ERROR_CWAYF(PLC_TYPE_E5ZN);
	ERROR_CWAYF(PLC_TYPE_E5xN);
	ERROR_CWAYF(PLC_TYPE_E5xR);
	ERROR_CWAYF(PLC_TYPE_MIA);
	ERROR_CWAYF(PLC_TYPE_MIQ);
	ERROR_CWAYF(PLC_TYPE_MIFX);
	ERROR_CWAYF(PLC_TYPE_SS7);
	ERROR_CWAYF(PLC_TYPE_MIC24);		// [NSV660]三菱計算機リンク
	ERROR_CWAYF(PLC_TYPE_RTU);			// [NSV670]Memobus RTU
	ERROR_CWAYF(PLC_TYPE_RTU_MP);		// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_CWAYF(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_CWAYF(PLC_TYPE_MIQ_MC);		// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_CWAYF(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_CWAYF(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_CWAYF(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_CWAYF(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_CWAYF(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_CWAYF(PLC_TYPE_FA_M3);			// [NSV700]横河FA-M3
	
	/// [NSV660] 三菱計算機リンク用定義追加
	ERROR_MVEN_C24(PLC_TYPE_SERIAL);
	ERROR_MVEN_C24(PLC_TYPE_NONE);
	ERROR_MVEN_C24(PLC_TYPE_CV);
	ERROR_MVEN_C24(PLC_TYPE_CS1);
	ERROR_MVEN_C24(PLC_TYPE_E5ZN);
	ERROR_MVEN_C24(PLC_TYPE_E5xN);
	ERROR_MVEN_C24(PLC_TYPE_E5xR);
	ERROR_MVEN_C24(PLC_TYPE_MIA);
	ERROR_MVEN_C24(PLC_TYPE_SS7);
	ERROR_MVEN_C24(PLC_TYPE_MIFX);		// [NSV660]三菱計算機リンク
	ERROR_MVEN_FX(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_MVEN_C24(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_MVEN_C24(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_C24(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_C24(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_MVEN_C24(PLC_TYPE_RTU_MP);	// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_MVEN_C24(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_MVEN_C24(PLC_TYPE_MIQ_MC);	// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_MVEN_C24(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_MVEN_C24(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_MVEN_C24(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_MVEN_C24(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_MVEN_C24(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_MVEN_C24(PLC_TYPE_FA_M3);				// [NSV700]横河FA-M3
	
	/// [NSV670] YASKAWA Memobus RTU用定義追加
	ERROR_MVEN_RTU(PLC_TYPE_SERIAL);
	ERROR_MVEN_RTU(PLC_TYPE_NONE);
	ERROR_MVEN_RTU(PLC_TYPE_CV);
	ERROR_MVEN_RTU(PLC_TYPE_CS1);
	ERROR_MVEN_RTU(PLC_TYPE_E5ZN);
	ERROR_MVEN_RTU(PLC_TYPE_E5xN);
	ERROR_MVEN_RTU(PLC_TYPE_E5xR);
	ERROR_MVEN_RTU(PLC_TYPE_MIA);
	ERROR_MVEN_RTU(PLC_TYPE_MIQ);
	ERROR_MVEN_RTU(PLC_TYPE_SS7);		// [NSV660]Siemens
	ERROR_MVEN_RTU(PLC_TYPE_MIFX);		// [NSV660]MELSEC-FX
	ERROR_MVEN_RTU(PLC_TYPE_MIC24);		// [NSV660]MELSEC-A
	ERROR_MVEN_RTU(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_MVEN_RTU(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_MVEN_RTU(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_RTU(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_RTU(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_MVEN_RTU(PLC_TYPE_MIQ_MC);	// [NSV700]三菱Qシリーズ（MCプロトコル）	
	ERROR_MVEN_RTU(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_MVEN_RTU(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_MVEN_RTU(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_MVEN_RTU(PLC_TYPE_FA_M3);				// [NSV700]横河FA-M3
	
	/// [NSV700] XtraDrive用定義追加
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_SERIAL);
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_NONE);
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_CV);
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_CS1);
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_E5ZN);
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_E5xN);
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_E5xR);
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_MIA);
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_MIQ);
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_SS7);		// [NSV660]Siemens
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_MIFX);		// [NSV660]MELSEC-FX
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_MIC24);	// [NSV660]MELSEC-A
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_RTU_MP);	// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_MIQ_MC);	// [NSV700]三菱Qシリーズ（MCプロトコル）	
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_MVEN_CWAYF_XD(PLC_TYPE_FA_M3);			// [NSV700]横河FA-M3
	
	/// [NSV700]三菱Qシリーズ（MCプロトコル）用定義追加
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_SERIAL);
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_NONE);
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_CV);
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_CS1);
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_E5ZN);
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_E5xN);
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_E5xR);
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_MIA);
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_MIQ);
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_SS7);		// [NSV660]Siemens
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_MIFX);		// [NSV660]MELSEC-FX
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_MIC24);		// [NSV660]MELSEC-A
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_RTU_MP);	// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_MVEN_MIQ_QNA(PLC_TYPE_FA_M3);				// [NSV700]横河FA-M3

	/// [NSV800]RockWell DF1用定義追加
	ERROR_MVEN_DF1(PLC_TYPE_SERIAL);
	ERROR_MVEN_DF1(PLC_TYPE_NONE);
	ERROR_MVEN_DF1(PLC_TYPE_CV);
	ERROR_MVEN_DF1(PLC_TYPE_CS1);
	ERROR_MVEN_DF1(PLC_TYPE_E5ZN);
	ERROR_MVEN_DF1(PLC_TYPE_E5xN);
	ERROR_MVEN_DF1(PLC_TYPE_E5xR);
	ERROR_MVEN_DF1(PLC_TYPE_MIA);
	ERROR_MVEN_DF1(PLC_TYPE_MIQ);
	ERROR_MVEN_DF1(PLC_TYPE_SS7);		// [NSV660]Siemens
	ERROR_MVEN_DF1(PLC_TYPE_MIFX);		// [NSV660]MELSEC-FX
	ERROR_MVEN_DF1(PLC_TYPE_MIC24);		// [NSV660]MELSEC-A
	ERROR_MVEN_DF1(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_MVEN_DF1(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_MVEN_DF1(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_DF1(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_DF1(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_MVEN_DF1(PLC_TYPE_RTU_MP);	// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_MVEN_DF1(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_MVEN_DF1(PLC_TYPE_MIQ_MC);	// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_MVEN_DF1(PLC_TYPE_MODBUS_MODICON);	// [NSV800]Modbus RTU Modiconアドレス
	ERROR_MVEN_DF1(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	ERROR_MVEN_DF1(PLC_TYPE_FA_M3);				// [NSV700]横河FA-M3

	/// [NSV700]横河FA-M3用定義追加
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_SERIAL);
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_NONE);
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_CV);
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_CS1);
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_E5ZN);
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_E5xN);
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_E5xR);
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_MIA);
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_MIQ);
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_SS7);		// [NSV660]Siemens
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_MIFX);		// [NSV660]MELSEC-FX
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_MIC24);		// [NSV660]MELSEC-A
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_EJ1);		// [NSV660]新温調ユニット
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_E5CN);		// [NSV660]新温調ユニット
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_E5ZN_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_E5xR_New);	// [NSV660]新温調ユニット
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_RTU);		// [NSV670]Memobus RTU
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_RTU_MP);		// [NSV670]Memobus RTU MP9xxシリーズ
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_XTRADRIVE);	// [NSV700]XtraDrive
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_MIQ_MC);		// [NSV700]三菱Qシリーズ（MCプロトコル）
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_DF1_SLC);	// [NSV800]Rockwell DF1 SLC
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_DF1_PLC5);	// [NSV800]Rockwell DF1 PLC-5
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_DF1_CTRL_COMPACT);	// [NSV800]Rockwell DF1 CTRL-COMPACT
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_MODBUS_MODICON);		// [NSV800]Modbus RTU Modiconアドレス
	ERROR_MVEN_YOKOGAWA_CLINK(PLC_TYPE_MODBUS_IEC61131);	// [NSV800]Modbus RTU IEC61131アドレス
	
	// シリアルポートAの設定読み出し
	nRet = VLA_EvntRead(SMEM_OM_SYS, AD_PORTA, 1, &nProtocolA);
	if (nRet <= 0) {					// Readエラー
		nProtocolA = PRT_NONE;			// 「使用しない」を設定
	}
	// シリアルポートAのチェック
	if (ucCFlag & CP_A) {
		/// [NSV670] Memobus RTU設定の場合、HostID=3以降でHOST情報有無を調べる
		for ( nHostID=NS_PORT_A_NUM; nHostID<MAX_HOST; nHostID++ ) {
			// ホスト情報取得
			bRet = ExtGetHostName(nHostID, &hostData);
			if (bRet && hostData.wNetwork == 111) {		// ホスト情報取得成功
				break;
			}
		}
		if( nHostID >= MAX_HOST ) {				// ホスト情報取得失敗
			hostData.wTarget = PLC_TYPE_SERIAL;
		}
		SYS_DBG_TRACE("CheckSerialPortProtocol bRet=%d,nProtocolA=%d,wTarget=%d\n",bRet,nProtocolA,hostData.wTarget);
		if (nErrorTable[nProtocolA][hostData.wTarget]) {
			// 設定異常のページに切り替えて終了
			nPage = GetProtocolErrorPage( SERIAL_PORTA );
			ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nPage);
			return (1);
		}
	}

	// シリアルポートBの設定読み出し
	nRet = VLA_EvntRead(SMEM_OM_SYS, AD_PORTB, 1, &nProtocolB);
	if (nRet <= 0) {					// Readエラー
		nProtocolB = PRT_NONE;			// 「使用しない」を設定
	}
	// シリアルポートBのチェック
	if (ucCFlag & CP_B) {
		/// [NSV670] Memobus RTU設定の場合、HostIDは、3以降が入るため3以降の有無も調べる
		for ( nHostID=NS_PORT_B_NUM; nHostID<MAX_HOST; nHostID++ ) {
			// ホスト情報取得
			bRet = ExtGetHostName(nHostID, &hostData);
			if (bRet && hostData.wNetwork == 112) {		// ホスト情報取得成功
				break;
			}
		}
		if( nHostID >= MAX_HOST ) {				// ホスト情報取得失敗
			hostData.wTarget = PLC_TYPE_SERIAL;
		}
		SYS_DBG_TRACE("CheckSerialPortProtocol bRet=%d,nProtocolB=%d,wTarget=%d\n",bRet,nProtocolB,hostData.wTarget);
		if (nErrorTable[nProtocolB][hostData.wTarget]) {
			// 設定異常のページに切り替えて終了
			nPage = GetProtocolErrorPage( SERIAL_PORTB );
			ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nPage);
			return (2);
		}
	}

	/* SerialA,B両方に同時設定できないプロトコルのチェック */
	/* バーコードリーダ・メモリリンク・NSV6:モデム */
	if (((nProtocolA == PRT_BCR)     && (nProtocolB == PRT_BCR))     ||
		((nProtocolA == PRT_MEMLINK) && (nProtocolB == PRT_MEMLINK)) ||
		((nProtocolA == PRT_HSVM)    && (nProtocolB == PRT_HSVM))    ){
		// 設定異常のページに切り替えて終了
		nPage = GetSameSettingErrorPage();
		ulRet = VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nPage);
		return (3);
	}
	
	return (0);
}


