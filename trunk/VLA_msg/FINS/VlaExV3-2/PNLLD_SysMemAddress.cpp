/////////////////////////////////////////////////////////////////////////////////////
/** @file	PNLLD_SysMemAddress.cpp
	@brief	システムメモリの取得処理関数 \n
	@note	2007.09.19 PNLLD.cppから移動 新規作成 \n
*/
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
/// FinsGatewayインクルード
#define	 _OPT_PROTOS
#include "VlaCommonInclude.h"
#include "PNLLD.h"
#include "PNLLD_.h"
#include "AptComDef.h"

#undef IPSSChgEndianAdr

#include "C200com.h"

#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

using namespace CprocMessage;

/****************************************************************************/
/*	外部参照変数															*/
/****************************************************************************/
extern PPANEL_RUN_GLOBAL	pprgData;
extern WORD					g_wTotalHostNum;
extern HOST*				pHostDataGlobal;
extern CONFIG_INFO			configInfo;

/****************************************************************************/
/*	外部参照関数															*/
/****************************************************************************/
extern void IPSSChgEndianAdr( ADDRESS_NUM *Adr );
extern WORD IPSSGetVersionInfo(void *pHandle);

/****************************************************************************/
/*	関数定義																*/
/****************************************************************************/
///2006.09.25 [NSV670]システムメモリ割付アドレス作成関数
///システムメモリの情報取得をFGWAPT.iniファイルから行なうようにする。
static int PNLLDCreateSysAddress( PPANEL_RUN_GLOBAL pprgGlobal, int nType, ADDRESS_NUM* pSysMemAddress );
int PNLLDNextSystemMemoryAddressForAddress( void *pHandle, PLOCAL_DEVICE pLocDev );
int PNLLDNextSystemMemoryAddressForTag( void *pHandle, PTAG_DEVICE pTagDev );
int GetHostID( PLOCAL_DEVICE pLocDev );

/**
* GetSystemMemoryAddressNumの説明 \
* SB/SWのデバイス情報をIPPから取得する。\n
* @param PPANEL_RUN_GLOBAL pprgGlobal\n
*         I: RUNグルーバル領域
* @param short nType\n
*         I: 種別 ( SB:0, SW:1 SE:2(NT互換ウインドウ制御エリア))
* @param ADDRESS_NUM addr_num\n
*         O: アドレス情報
* @return bool true/false
*
*/
bool GetSystemMemoryAddressNum( PPANEL_RUN_GLOBAL pprgGlobal, int nType, ADDRESS_NUM &addr_num )
{
	if(!pprgGlobal) {return false;}
	 ///プロジェクトデータからアドレス情報取得
	if( !pprgGlobal->getprojectdata() ){return false;}
	
	switch( nType ){
	case TYPE_SYS_SB:			/// $SB
		cpy_ADDRESS_NUM( &addr_num, &pprgGlobal->getprojectdata()->cOemPara[160] );
		break;
	case TYPE_SYS_SW:			/// $SW
		cpy_ADDRESS_NUM( &addr_num, &pprgGlobal->getprojectdata()->cOemPara[172] );
		break;
	case TYPE_SYS_SE:			/// $SE
		cpy_ADDRESS_NUM( &addr_num, &pprgGlobal->getprojectdata()->cOemPara[3798] );
		break;
	default:
		return false;
	}
	
	IPSSChgEndianAdr( &addr_num );
	
	return true;
}

void GetSystemMemoryHostName( PPANEL_RUN_GLOBAL pprgGlobal, int nType, char *pcHostName, int nHostNameSize )
{
#define STR_SPACE4	"    "

	PANEL_USER_DLL	pudData;
	pudData.setprwGlobal( pprgGlobal->getrunwindow() );
	pudData.setprgGlobal( pprgGlobal );

	char cHostName[255];
	ADDRESS_NUM addr_num;
	bool bRef = GetSystemMemoryAddressNum( pprgGlobal, nType, addr_num );
	if( !bRef ){
		strcpy( cHostName, EMSG_MISSING_HOST_MESSAGE_MB );
	}else{
		int nHostID = GetHostID( &addr_num.data.localdevDev );
		if( nHostID == 0 ){
			WCHAR	szPTMEM[MAX_HOST_NAME+1]={0};
			LoadString( 0, IDS_PTMEMORY, szPTMEM , MAX_HOST_NAME);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szPTMEM, -1, cHostName, sizeof(cHostName), NULL, NULL);
		}else{
			HOST hostData;
			memset( &hostData, 0, sizeof(HOST));
			GetHostName(&pudData, nHostID, &hostData);

			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hostData.szHostName, -1, cHostName, sizeof(cHostName), NULL, NULL);
		}
	}
	
	/* [割付ﾎｽﾄ]取得 */
	WCHAR	szBuff[MAX_HOST_NAME+1]={0};
	LoadString( 0, IDS_SETHOST, szBuff, MAX_HOST_NAME );
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, pcHostName, nHostNameSize, NULL, NULL);

	strcat( pcHostName, cHostName );
	strcat( pcHostName, STR_SPACE4 );
}

/////////////////////////////////////////////////////////////////////////////
/**
* PNLLDGetSysAddressの説明 \
* SB/SWのデバイス設定からデバイス文字列に変換する関数です。\n
* @param PPANEL_RUN_GLOBAL pprgGlobal\n
*         I: RUNグルーバル領域
* @param char *pcDev\n
*         I: デバイス文字列
* @param short nType\n
*         I: 種別 ( SB:0, SW:1 SE:2(NT互換ウインドウ制御エリア))
* @param short nFlag\n
*         I: 割付ｱﾄﾞﾚｽ文字列表示ﾌﾗｸﾞ ( 1:あり,2:チャネル種別のみ )
* @return int 1:OK/0:NG
* @see GetPrjConfig,PNLLDStartCM\n
* @note 現状nFlag=１のみ
*
* @todo 1. 2006.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応 \n
* @todo 2. 2006.09.20 [NSV670]NT互換標準化対応 ウインドウ制御エリア対応\n
* @todo 3.	2007.04.16	[NSV672] IPPから参照するようにもとの処理に戻す
*/
int PNLLDGetSysAddress(
					   PPANEL_RUN_GLOBAL	pprgGlobal,	// 共通管理情報
					   char					*pcDev,		// デバイス文字列
					   short				nType ,		// 種別 ( SB:0, SW:1 SE:2(NT互換ウインドウ制御エリア)  )
					   short				nFlag )		// 割付ｱﾄﾞﾚｽ文字列表示ﾌﾗｸﾞ ( 1:あり,2:チャネル種別のみ )
{
	char	cAddr[SZ_ADD_STRING]	 = {0};		/* オフセット文字列		*/
	TCHAR	szBuff[SZ_ADD_STRING]	 = {0};		/* 文字列バッファ		*/
	char 	*pHostEnd	 = NULL;
	
	PANEL_USER_DLL	pudData;
	pudData.setprwGlobal( pprgGlobal->getrunwindow() );
	pudData.setprgGlobal( pprgGlobal );
	
	ADDRESS_NUM	addr_num = {0};		/* ｱﾄﾞﾚｽ構造体			*/
	HINSTANCE	hInstDll;	/* インスタンス			*/
	
	///todo2.2006.09.25 システムメモリ情報をiniファイルから取得に変更
	///todo 3. [NSV672]2007.04.16  やはりIPPからアドレス情報を取得するように変更(2007.04.16HMIさん打合せで決定)
	///プロジェクトデータからアドレス情報取得
	bool bRef = GetSystemMemoryAddressNum( pprgGlobal, nType, addr_num );
	if( !bRef ) return 0;

	/// デバイス構造体からデバイス文字列に変換
	PNLLDSTRUCT2STRING procStruct2String;
	procStruct2String = pprgGlobal->getstruct2string(0);
	if ( procStruct2String == NULL ){
		return 0;							//	変換関数なし
	}
	
	procStruct2String(&pudData,&addr_num.data.localdevDev, szBuff,nFlag);
	
	// 2006.08.28	[NSV670]インバータの割り付け先表示修正
	HOST hostData;
	POMRON_DEVICE pOmDev;
	pOmDev = (POMRON_DEVICE)&addr_num.data.localdevDev;
	memset(&hostData, 0, sizeof(HOST));
	GetHostName(&pudData, pOmDev->wHostID, &hostData);
	
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, cAddr, 32, NULL, NULL);
	if( nFlag==1 ) {
		/* [割付ｱﾄﾞﾚｽ:]文字列取得 */
		hInstDll = pprgGlobal->getdrawinstance();
		LoadString( hInstDll, IDS_SETADDR, szBuff, sizeof(szBuff) );
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, pcDev, 32, NULL, NULL);
		strcat( pcDev, " " );			// 後ろにスペースを付加
		
		pHostEnd = strchr( cAddr, ':' );
		/* :があったらホスト番号からホスト名称を取得する */
		if ( pHostEnd != NULL ){
			// 2006.08.28	[NSV670]
			if( *(pHostEnd+1) >= '0' &&  *(pHostEnd+1) <= '9' && hostData.wTarget <= 3) {
				sprintf( pcDev,"%sCIO%s",pcDev,pHostEnd+1 );	// CIO付きデバイスアドレスのみにする
			} else {
				strcat( pcDev,pHostEnd+1 );				// デバイスアドレスのみにする
			}
		} else {
			strcat( pcDev,cAddr );			// 後ろにデバイス文字列追加(PTﾒﾓﾘ)
		}
	} else {
		strcpy( pcDev,cAddr );				// ﾃﾞﾊﾞｲｽ種別のみ
	}
	return( 1 );
}

/**
* PNLLDGetSystemMemoryInfoの説明 \
* SB/SWのデバイス情報をIPPから取得する。\n
* @param PPANEL_RUN_GLOBAL pprgGlobal\n
*         I: RUNグルーバル領域
* @param short nType\n
*         I: 種別 ( SB:0, SW:1 SE:2(NT互換ウインドウ制御エリア))
* @param SB_SW_Data sbswData\n
*         O: SB_SW_Data
* @return bool true/false
*
*/
bool PNLLDGetSystemMemoryInfo( PPANEL_RUN_GLOBAL pprgGlobal, int nType, SB_SW_Data *sbswData )
{
	/* システムメモリ用ｱﾄﾞﾚｽ構造体ﾎﾟｲﾝﾀｰ	*/
	ADDRESS_NUM addr_num = {0};
	bool bRef = GetSystemMemoryAddressNum( pprgGlobal, nType, addr_num );
	if( !bRef ) return false;
	
	if( addr_num.nType == TYPE_TAGDEVICE ){
		PTAG_DEVICE pTagDev;
		pTagDev = (PTAG_DEVICE)&addr_num.data.localdevDev;
		sbswData->nHostID = pTagDev->wHostID;
		sbswData->uAddress = pTagDev->dwKey;
		sbswData->uListNo = GetTagDeviceToListNo( (WORD)pTagDev->lListNo1, (WORD)pTagDev->lListNo2 );
		sbswData->nTagFlag = TRUE;	//タグあり
	}else{
		POMRON_DEVICE pOmDev;
		pOmDev = (POMRON_DEVICE)&addr_num.data.localdevDev;
		sbswData->nHostID = pOmDev->wHostID;
		
		//NEX-NJのEIP接続の場合はCJ互換エリアもタグとして扱うため、SBSW割付アドレスもタグとみなしてタグ解決を実行する
		ConfigData cfg;
		hostRegInfo	hostInfo2;
		cfg.getHostInfo( sbswData->nHostID, hostInfo2);
		if	( hostInfo2.hostType == PLC_TYPE_NJ ){
			sbswData->uListNo = ( (WORD)pOmDev->lAddress );
			sbswData->nTagFlag = TRUE;
		}else{
			sbswData->uListNo = 0;		//配列は存在しない。
			sbswData->nTagFlag = FALSE;//タグなし
		}
	}
	return true;
}


/**
* PNLLDGetSystemMemoryAddressの説明 \
* SB/SWのデバイス情報をIPPから取得する。\n
* @param PPANEL_RUN_GLOBAL pprgGlobal\n
*         I: RUNグルーバル領域
* @param short nType\n
*         I: 種別 ( SB:0, SW:1 SE:2(NT互換ウインドウ制御エリア))
* @param SB_SW_Data sbswData\n
*         O: SB_SW_Data
* @return bool true/false
*
*/
bool PNLLDGetSystemMemoryAddress( PPANEL_RUN_GLOBAL pprgGlobal, int nType, SB_SW_Data *sbswData )
{
	/* システムメモリ用ｱﾄﾞﾚｽ構造体ﾎﾟｲﾝﾀｰ	*/
	ADDRESS_NUM addr_num = {0};
	bool bRef = GetSystemMemoryAddressNum( pprgGlobal, nType, addr_num );
	if( !bRef ) return false;
	
	if( IPSSIsLocalAddress( addr_num.nType ) ){
		POMRON_DEVICE pOmDev;
		pOmDev = (POMRON_DEVICE)&addr_num.data.localdevDev;
		sbswData->uAddress = pOmDev->lAddress;
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return true;
#endif
}
/////////////////////////////////////////////////////////////////////////////
/**
* システムメモリー設定された割付アドレスを取得する関数です。\n
* 
* @param void *pHandle				I:部品ハンドル
* @param PLOCAL_DEVICE pLocDevSB	O:$SB割付先頭ｱﾄﾞﾚｽ
* @param ULONG		*ulSbExgFlag	O:$SB割付ﾌﾗｸﾞ(CHをﾋﾞｯﾄで示す4Bit)
* @param PLOCAL_DEVICE pLocDevSW	O:$SW割付先頭ｱﾄﾞﾚｽ
* @param ULONG		*ulSwExgFlag	O:$SW割付ﾌﾗｸﾞ(CHをﾋﾞｯﾄで示す38Bit)
* @return int  ０以上：SBSWモニタ点数（０＝０件）
* @see 
*
* @todo 1.	2006.09.19	[NSV670] NT互換標準化対応 \n
* @todo 2.	2007.04.21	[NSV700] ｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ追加($SW40)
*
* @note2004.10.06 [NSV603C]通信性能改善用関数として作成
*/
int PNLLDGetSystemMemoryAddress(void *pHandle,
								PADDRESS_NUM 		pLocAddNumSB,
								ULONG				*ulSbExgFlag,
								PADDRESS_NUM 		pLoAddNumSW,
								ULONG				*ulSwExgFlag,
								PADDRESS_NUM 		pLocAddNumSE )
{
	PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
	if(!ppudData) {return (0);}
	PPANEL_RUN_GLOBAL pprgGlobal = ppudData->getprgGlobal();
	if(!pprgGlobal) {return (0);}

	
	/* システムメモリ用ｱﾄﾞﾚｽ構造体ﾎﾟｲﾝﾀｰ	*/
	ADDRESS_NUM addressSB = {0};
	ADDRESS_NUM	addressSW = {0};
	ADDRESS_NUM	addressSE = {0};	///< todo 1.	2006.09.19	[NSV670] NT互換標準化対応
	
	// todo 1. [NSV670]2006.09.25  iniファイルからアドレス情報を取得するように変更
	// ※※※※※※※2008.02.15 iniファイルからの取得はARなどが判別つかないためippから取得する必要がある。
	
	 if( IPSSGetVersionInfo( pHandle ) >= 0x670 ){	
		 PNLLDCreateSysAddress( pprgGlobal, TYPE_SYS_SB, &addressSB );
		 PNLLDCreateSysAddress( pprgGlobal, TYPE_SYS_SW, &addressSW );
	 }else{
		 ///プロジェクトデータからアドレス情報取得
		 bool bRef = GetSystemMemoryAddressNum( pprgGlobal, TYPE_SYS_SB, addressSB );
	 	 if( !bRef ) return (0);
		 bRef = GetSystemMemoryAddressNum( pprgGlobal, TYPE_SYS_SW, addressSW );
	 	 if( !bRef ) return (0);
	 }
	 
	 memcpy( pLocAddNumSB,	&addressSB,	sizeof(ADDRESS_NUM) );
	 memcpy( pLoAddNumSW, 	&addressSW,	sizeof(ADDRESS_NUM) );
	 
	 ///todo 1.	2006.09.19	[NSV670] ウインドウ制御エリアの処理
	 if( pprgGlobal->getntcompatible( ) > 0 && pprgGlobal->GetWindowControlArea() > 0 ){ 
		 PNLLDCreateSysAddress( pprgGlobal, TYPE_SYS_SE, &addressSE );
		 memcpy( pLocAddNumSE, &addressSE, sizeof(ADDRESS_NUM) );
	 }

	 if( IPSSGetVersionInfo( pHandle ) < 0x0800 ){
		//どうして必要か不明
	 	//V7までは、TYPE_LOCALのみであったため、既存不具合の対応でかかれていると思われる。
	 	//V8以降は、TYPE_TAGDEVICEが存在するため書き戻さない。（植田）
		pLocAddNumSB->nType = TYPE_LOCAL;
		pLoAddNumSW->nType = TYPE_LOCAL;
		pLocAddNumSE->nType = TYPE_LOCAL;
	 }
	
	///For Debug start
	/*		
	POMRON_DEVICE pOmDevSb = (POMRON_DEVICE)&addressSB.data.localdevDev;
	printf("PNLLDGetSystemMemoryAddress wHostID[%d],nDev[0x%X],lAddress[%d]\n",pOmDevSb->wHostID,pOmDevSb->nDev,pOmDevSb->lAddress);
	printf("PNLLDGetSystemMemoryAddress nSpare[%d],nDev[0x%X],nCmNo[%d]\n",pOmDevSb->nSpare1,pOmDevSb->nDev,pOmDevSb->nCmNo);
	POMRON_DEVICE pOmDevSw = (POMRON_DEVICE)&addressSW.data.localdevDev;
	printf("PNLLDGetSystemMemoryAddress wHostID[%d],nDev[0x%X],lAddress[%d]\n",pOmDevSw->wHostID,pOmDevSw->nDev,pOmDevSw->lAddress);
	printf("PNLLDGetSystemMemoryAddress nSpare[%d],nDev[0x%X],nCmNo[%d]\n",pOmDevSw->nSpare1,pOmDevSw->nDev,pOmDevSw->nCmNo);
	POMRON_DEVICE pOmDevSe = (POMRON_DEVICE)&addressSE.data.localdevDev;
	printf("PNLLDGetSystemMemoryAddress wHostID[%d],nDev[0x%X],lAddress[%d]\n",pOmDevSe->wHostID,pOmDevSe->nDev,pOmDevSe->lAddress);
	*/		
	///For Debug end
	
	///プロジェクトデータからSB/SWｶﾃｺﾞﾘ情報取得
	if( !pprgGlobal->getprojectdata() )	 {return (0);}
	
	OMRON_OEMSBSW	nBitFldSbSw = {0};
	int	i, nCnt=0;
	memcpy( (void *)&nBitFldSbSw, &pprgGlobal->getprojectdata()->cOemPara[2804], 2 );
	IPSSChgEndian16( (short *)&nBitFldSbSw );
	
	*ulSbExgFlag=0;
	ulSwExgFlag[0]=0;
	ulSwExgFlag[1]=0;
	
	///todo 1.	2006.09.19	[NSV670] NT互換対応の場合該当箇所にチェック入れる
	if( pprgGlobal->getntcompatible( ) > 0 ){ 
		nBitFldSbSw.nSWDisp = true;
		if( pprgGlobal->GetWindowControlArea() > 0 )
			nBitFldSbSw.nSWPopup = true;
		else{
			nBitFldSbSw.nSWPopup = false;
		}
		nBitFldSbSw.nSWPt = false;
		nBitFldSbSw.nSWDate = false;
		nBitFldSbSw.nSWAlarm = false;
		nBitFldSbSw.nSWMacro = false;
		nBitFldSbSw.nSWIndex = false;
		
		nBitFldSbSw.nSBDrive = true;
		nBitFldSbSw.nSBBasic = true;
		nBitFldSbSw.nSBExt = true;
		nBitFldSbSw.nSBExt2 = true;
	}
	
	if( IPSSGetVersionInfo(pHandle) < 0x600 ) {
		/// nSBBasic:1;	基本動作(0-31=0-1Ch)
		/// nSBExt:1;	拡張(32-47=2Ch)
		if( nBitFldSbSw.nSBBasic )	{
			for(i= 0;i<=1;i++) {*ulSbExgFlag|=(1<<i);nCnt++;}
		}
		if( nBitFldSbSw.nSBExt ) {
			for(i= 2;i<=2;i++) {*ulSbExgFlag|=(1<<i);nCnt++;}
		}
		//printf("V5:PNLLDGetSystemMemoryAddress nBitFldSbSw[0x%X]SB:nCnt[%d]\n",nBitFldSbSw,nCnt);
		/// nSWDisp:1;		画面(0)
		/// nSWPopup:1;		ﾎﾟｯﾌﾟｱｯﾌﾟ画面(1-9)
		/// nSWPt:1;		PT動作制御(10-13)
		/// nSWDate:1;		日付・時間(14-17)
		/// nSWAlarm:1;		アラーム(18-21)
		/// nSWMacro:1;		マクロ(22-26)
		/// nSWIndex:1;		ｱﾄﾞﾚｽｲﾝﾃﾞｯｸｽ(27-36)
		if(	nBitFldSbSw.nSWDisp ) {			/* $SW0(0CH)			*/
			ulSwExgFlag[0]=1;nCnt++;
		}
		if(	nBitFldSbSw.nSWPopup ) {		/* $SW1-9(1-9CH)		*/
			for(i= 1;i<=9;i++) {ulSwExgFlag[0]|=(1<<i);nCnt++;}
		}
		if(	nBitFldSbSw.nSWPt 	) {			/* $SW10-13(10-13CH)	*/
			for(i=10;i<=13;i++) {ulSwExgFlag[0]|=(1<<i);nCnt++;}
		}
		if(	nBitFldSbSw.nSWDate ) {			/* $SW14-17(14-17CH)	*/
			for(i=14;i<=17;i++) {ulSwExgFlag[0]|=(1<<i);nCnt++;}
		}
		if(	nBitFldSbSw.nSWAlarm ) {		/* $SW18-21(18-21CH)	*/
			for(i=18;i<=21;i++) {ulSwExgFlag[0]|=(1<<i);nCnt++;}
		}
		if(	nBitFldSbSw.nSWMacro ) {		/* $SW22-26(22-26CH)	*/
			for(i=22;i<=26;i++) {ulSwExgFlag[0]|=(1<<i);nCnt++;}
		}
		if(	nBitFldSbSw.nSWIndex ) {		/* $SW27-36(27-36CH)	*/
			for(i=27;i<=36;i++) {ulSwExgFlag[i/32]|=(1<<i);nCnt++;}
		}
		//for debug
		//printf("V5:PNLLDGetSystemMemoryAddress Total:nCnt[%d]\n\n",nCnt);
	} else {
		/// nSBDrive:1;	運転中動作(0-1=0Ch)
		/// nSBBasic:1;	基本動作(2-31=0-1Ch)
		/// nSBExt:1;	拡張１(32-47=2Ch)
		///	nSBExt2		拡張２(48-51=3Ch)
		if( nBitFldSbSw.nSBDrive && !nBitFldSbSw.nSBBasic)	{
			*ulSbExgFlag=1;nCnt++;			// nSBDrive:ON,nSBBasic:OFF->先頭のみ
		}
		else if( !nBitFldSbSw.nSBDrive && nBitFldSbSw.nSBBasic )	{
			/// todo. APT04-XXX 先頭アドレスからモニタ登録するように修正
			for(i= 0;i<=1;i++) {*ulSbExgFlag|=(1<<i);nCnt++;}	// nSBDrive:OFF,nSBBasic:ON->先頭+1CH
		}
		else if( nBitFldSbSw.nSBDrive && nBitFldSbSw.nSBBasic )	{
			for(i= 0;i<=1;i++) {*ulSbExgFlag|=(1<<i);nCnt++;}	// nSBDrive:ON,nSBBasic:ON->先頭+1CH
		}
		if( nBitFldSbSw.nSBExt ) {
			for(i= 2;i<=2;i++) {*ulSbExgFlag|=(1<<i);nCnt++;}
		}
		if( nBitFldSbSw.nSBExt2 ) {
			for(i= 3;i<=3;i++) {*ulSbExgFlag|=(1<<i);nCnt++;}
		}
		
		//NSV850 NEX-NJ対応 BOOL型1ビット読み出し対応
		HOST HostData = {0};
		POMRON_DEVICE pOmDevSw = (POMRON_DEVICE)&addressSW.data.localdevDev;
		ExtGetHostName( pOmDevSw->wHostID, &HostData );
		if	( HostData.wTarget == PLC_TYPE_NJ ){ 
			nCnt*=16;//ビット単位で配列要素数分のアドレスをRUNからCPROCへ渡す
		}
		
		//for debug
		//printf("V6:PNLLDGetSystemMemoryAddress nBitFldSbSw[0x%X],SB:nCnt[%d]\n",nBitFldSbSw,nCnt);
		/// nSWDisp:1;		画面(0)
		/// nSWPopup:1;		ﾎﾟｯﾌﾟｱｯﾌﾟ画面(1-9)
		/// nSWPt:1;		PT動作制御(10-13)
		/// nSWDate:1;		日付・時間(14-17)
		/// nSWAlarm:1;		アラーム(18-21)
		/// nSWMacro:1;		マクロ(22-26)
		/// nSWIndex:1;		ｱﾄﾞﾚｽｲﾝﾃﾞｯｸｽ(27-36)
		/// nSWDataLog:1;	データログ(37)
		if(	nBitFldSbSw.nSWDisp ) {			/* $SW0(0CH)			*/
			//ulSwExgFlag[0]=1;nCnt++;
			*(long long*)ulSwExgFlag=1;nCnt++;// [NSV3 Porting]: 117,118,145,156

		}
		if(	nBitFldSbSw.nSWPopup ) {		/* $SW1-9(1-9CH)		*/
			for(i= 1;i<=9;i++) {//ulSwExgFlag[0]|=(1<<i);nCnt++;
			*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		if(	nBitFldSbSw.nSWPt 	) {			/* $SW10-13(10-13CH)	*/
			for(i=10;i<=13;i++) {//ulSwExgFlag[0]|=(1<<i);nCnt++;
			*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		if(	nBitFldSbSw.nSWDate ) {			/* $SW14-17(14-17CH)	*/
			for(i=14;i<=17;i++) {//ulSwExgFlag[0]|=(1<<i);nCnt++;
				*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		if(	nBitFldSbSw.nSWAlarm ) {		/* $SW18-21(18-21CH)	*/
			for(i=18;i<=21;i++) {//ulSwExgFlag[0]|=(1<<i);nCnt++;
				*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		if(	nBitFldSbSw.nSWMacro ) {		/* $SW22-26(22-26CH)	*/
			for(i=22;i<=26;i++) {//ulSwExgFlag[0]|=(1<<i);nCnt++;
				*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		if(	nBitFldSbSw.nSWIndex ) {		/* $SW27-36(27-36CH)	*/
			for(i=27;i<=36;i++) {//ulSwExgFlag[i/32]|=(1<<i);nCnt++;
				*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		if(	nBitFldSbSw.nSWDataLog ) {		/* $SW37(37CH)	*/
			for(i=37;i<=37;i++) {//ulSwExgFlag[1]|=(1<<i);nCnt++;
		*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		// 2006.06.22	[NSV6268]イビデン対応
		if(	nBitFldSbSw.nSWDblk ) {			/* $SW38(38CH)	*/
			for(i=38;i<=38;i++) {//ulSwExgFlag[1]|=(1<<i);nCnt++;
				*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		// 2006.09.05	[NSV660A]イビデン対応
		if(	nBitFldSbSw.nSWPW ) {			/* $SW39(39CH)	*/
			for(i=39;i<=39;i++) {//ulSwExgFlag[1]|=(1<<i);nCnt++;
				*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		
		// todo 2. [NSV700] ｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ追加
		if(	nBitFldSbSw.nSWAlarmOption ) {		/* $SW40(40CH)	*/
			for(i=40;i<=40;i++) {//ulSwExgFlag[1]|=(1<<i);nCnt++;
				*(long long*)ulSwExgFlag|=((long long)1<<i);nCnt++;// [NSV3 Porting]: 117,118,145,156
			}
		}
		
		///todo 1.	2006.09.19	[NSV670] NT互換対応の場合ウインドウ制御エリアのモニタ数登録
		if( pprgGlobal->getntcompatible( ) > 0 && pprgGlobal->GetWindowControlArea() > 0 ){ 
			nCnt += 9;
		}
		
		//for debug
		//printf("V6:PNLLDGetSystemMemoryAddress Total:nCnt[%d]\n\n",nCnt);
	}
	return( nCnt );
}


/////////////////////////////////////////////////////////////////////////////
/**
* システムメモリ設定された割付アドレスをインデックスして
* 次のアドレスを返す関数です。\n
* 
* @param 	void *pHandle				I:部品ハンドル
* @param	PLOCAL_DEVICE pLocDev		O:システムメモリ割付ｱﾄﾞﾚｽ
*
* @return	int  NO_ERROR：成功 それ以外：失敗
* @see		PNLSetLocalDeviceAll()
*
* @todo 1.	2006.02.17 [NSV660] マルチベンダ(Siemens)対応 \n
*
*/
int PNLLDNextSystemMemoryAddress( void *pHandle, PADDRESS_NUM pAddrNum )
{
	if( IsTagDevice( pAddrNum->nType ) ){
		//エラーチェックを行うため
		//Nextする際にタグデバイスのタイプを元にもどす。
		pAddrNum->nType = TYPE_TAGDEVICE;
		return PNLLDNextSystemMemoryAddressForTag( pHandle, (PTAG_DEVICE)&pAddrNum->data.localdevDev );
	}else{
		return PNLLDNextSystemMemoryAddressForAddress( pHandle, &pAddrNum->data.localdevDev );
	}
}

/////////////////////////////////////////////////////////////////////////////
/**
* システムメモリ設定された割付アドレスをインデックスして
* 次のアドレスを返す関数です。\n
* 
* @param 	void *pHandle				I:部品ハンドル
* @param	PLOCAL_DEVICE pLocDev		O:システムメモリ割付ｱﾄﾞﾚｽ
*
* @return	int  NO_ERROR：成功 それ以外：失敗
* @see		PNLSetLocalDeviceAll()
*
* @todo 1.	2006.02.17 [NSV660] マルチベンダ(Siemens)対応 \n
*
*/
int PNLLDNextSystemMemoryAddressForAddress( void *pHandle, PLOCAL_DEVICE pLocDev )
{
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )pLocDev;	/* オムロンデバイス	*/
	
	// todo 1. 2006.02.17	[NSV660]マルチベンダ(Siemens)対応
	// BYTEアドレスの連続指定対応
	HOST hostData	= {0};
	BOOL bByteDev	= FALSE;
	WORD wDev 		= 0;
	
	// todo 1. ホスト情報による処理の分岐
	if( GetHostName( pHandle, pOmDev->wHostID, &hostData ) ){
		switch( hostData.wTarget ){
		case PLC_TYPE_SS7:
			wDev = (pOmDev->nDev << 5) | (pOmDev->nCmNo << 1) | (pOmDev->nSpare1);
			if((wDev == 41) || (wDev == 42) || (wDev == 43) || (wDev >= 46 && wDev <= 4140)){
				pOmDev->lAddress += 2;
				return (NO_ERROR);
			}
			break;
		default:
			break;
		}
	}
	
	// $B
	if( pOmDev->wHostID == PORT_EVT_NUM &&
		pOmDev->nDev == 0) {
		pOmDev->lAddress +=16;
		// $B意外のアドレス
	} else {
		pOmDev->lAddress ++;
	}
	
	//printf("PNLLDNextSystemMemoryAddress wHostID[%d],nDev[0x%X],lAddress[%d]\n",pOmDev->wHostID,pOmDev->nDev,pOmDev->lAddress);
	
	return NO_ERROR;
}

int PNLLDNextSystemMemoryAddressForTag( void *pHandle, PTAG_DEVICE pTagDev )
{
	DWORD lListNo = GetTagDeviceToListNo( (WORD)pTagDev->lListNo1, (WORD)pTagDev->lListNo2 );

	if( IsDataTypeCheckError( (WORD)pTagDev->lListNo1 ) ){
		return NO_ERROR;
	}

	if( pTagDev-> bBit == 1 ){	//bitデバイス
		lListNo+=16;
	}else{
		lListNo++;
	}

	WORD	tempListNo2=0;	// lListNo2はビットフィールドのため、参照型引数として指定できない。そのため、テンポラリ変数を定義する。
	GetListNoToTagDevice( lListNo, pTagDev->lListNo1, tempListNo2 );
	pTagDev->lListNo2=tempListNo2;

	return NO_ERROR;
}
	
///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDCreateSysAddress関数の説明\n
* SB/SW/SEの割付アドレスをFGWAPT.iniからの情報を元にして作成する関数です。\n
* ADDRESS_NUM構造体を作成します。\n
*
* @param	PPANEL_RUN_GLOBAL pprgGlobal\n
*			    I: RUNグローバル領域\n
* @param	int	nType\n
*				I: システムメモリSB/SW/SEのタイプ(0:SB,1:SW,2:SEウインドウ制御エリア)\n
* @param	ADDRESS_NUM pSysMemAddress\n
*				O: 割付アドレス\n
*
* @return	int 1:正常終了\n
*				0:異常終了\n
*	
* @see		PNLLDGetSysAddress, PNLLDGetSystemMemoryAddress\n
*
* @note	2006.09.25 [NSV670]NT互換標準化対応 新規作成\n
*			引数の他にconfigInfo構造体のSB_SW_DATA情報（グローバル変数）を参照する。\n
*
* @todo 1.	2006.12.08 ホストが見つからなかった場合プロジェクトデータからアドレスを読み出す。\n
* @todo 2.	2007.02.02 NSJの場合ホストIDを254にする\n
*
*/
static int PNLLDCreateSysAddressForAddress( PPANEL_RUN_GLOBAL pprgGlobal, int nType, ADDRESS_NUM* pSysMemAddress )
{
	///引数エラーチェック
	if( !pprgGlobal ){ return 0; }
	if( nType > SB_SW_KIND_NUM ){ return 0; }

	int		nSysMemHostID	 = 0;
	HOST	HostData;	///<初期化不要
	int		nNSJ = 0;
	char 	szBuf[256] = {0};
	
	PANEL_USER_DLL	pudData;
	pudData.setprgGlobal( pprgGlobal );

	nSysMemHostID = NetAddr2HostID( configInfo.sbswData[nType].sSNA, configInfo.sbswData[nType].sSA1, configInfo.sbswData[nType].sSA2);
	
	///ホストIDからホスト情報の取得
	if( !GetHostFromHostID( nSysMemHostID, &HostData ) ){
		///NSJかどうかの判定をiniから取得
		if( IPSSGetVersionInfo( &pudData ) >= 0x670 ){
			int nRet = GetPrivateProfileString(FgwApt_key[17].szKey1,FgwApt_key[17].szKey2,
				FgwApt_key[17].szDefault,
				szBuf,256,FgwApt_key[17].szFileName);
			RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
			nNSJ = atoi( szBuf );
		}
		
		///ホストIDが0の場合PTメモリかNSJか判定する。
		if( nSysMemHostID == 0 ){
			///< NSJ
			if( IPSSGetVersionInfo( &pudData ) >= 0x670 && nNSJ == 1 ){
				nSysMemHostID = 254;	///< todo 2. NSJの場合ホストIDは254
				HostData.wTarget = 2;	///< NSJ(CS1)
				PNLLDStructFromLDPara2( &pudData, nSysMemHostID, HostData.wTarget, configInfo.sbswData[nType].nBlockNo,
					configInfo.sbswData[nType].uDevType, configInfo.sbswData[nType].uAddress, 0, pSysMemAddress );
				///< PTMEM
			}else{
				HostData.wTarget = 0;	
				bool bRef = GetSystemMemoryAddressNum( pprgGlobal, nType, *pSysMemAddress );
				if( !bRef ) return 0;
			}
		}
		return 1;
	}
	
	///各種ホスト情報からADDRESS_NUMを作成(システムメモリはリレー指定が無いので0固定)
	PNLLDStructFromLDPara2( &pudData, nSysMemHostID, HostData.wTarget, configInfo.sbswData[nType].nBlockNo,
		configInfo.sbswData[nType].uDevType, configInfo.sbswData[nType].uAddress, 0, pSysMemAddress );
	return 1;
}

///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDCreateSysAddress関数の説明\n
* SB/SW/SEの割付アドレスをFGWAPT.iniからの情報を元にして作成する関数です。\n
* ADDRESS_NUM構造体を作成します。\n
*
* @param	PPANEL_RUN_GLOBAL pprgGlobal\n
*			    I: RUNグローバル領域\n
* @param	int	nType\n
*				I: システムメモリSB/SW/SEのタイプ(0:SB,1:SW,2:SEウインドウ制御エリア)\n
* @param	ADDRESS_NUM pSysMemAddress\n
*				O: 割付アドレス\n
*
* @return	int 1:正常終了\n
*				0:異常終了\n
*	
* @see		PNLLDGetSysAddress, PNLLDGetSystemMemoryAddress\n
*
* @note	2006.09.25 [NSV670]NT互換標準化対応 新規作成\n
*			引数の他にconfigInfo構造体のSB_SW_DATA情報（グローバル変数）を参照する。\n
*
* @todo 1.	2006.12.08 ホストが見つからなかった場合プロジェクトデータからアドレスを読み出す。\n
* @todo 2.	2007.02.02 NSJの場合ホストIDを254にする\n
*
*/
static int PNLLDCreateSysAddress( PPANEL_RUN_GLOBAL pprgGlobal, int nType, ADDRESS_NUM* pSysMemAddress )
{
	///引数エラーチェック
	if( !pprgGlobal ){ return 0; }
	if( nType > SB_SW_KIND_NUM ){ return 0; }

	if( configInfo.sbswData[nType].uDevType == TAGDEVICENO ){
		//タグ変数
		return GetSystemMemoryAddressNum( pprgGlobal, nType, *pSysMemAddress );
	}else{
		return PNLLDCreateSysAddressForAddress( pprgGlobal, nType, pSysMemAddress );
	}

}

