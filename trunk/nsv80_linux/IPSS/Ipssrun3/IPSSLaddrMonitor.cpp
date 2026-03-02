// ============================================================================
// @(h) IPSSLaddrMonitor.cpp		NS_Ver8.0	( 2007.08.15 S.Nakata )

// ============================================================================
// @(s) ﾗﾀﾞｰﾓﾆﾀ用の汎用的な関数を記述する
//  

// ============================================================================


#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#undef DM_COPY					/* windef.hで定義されている */
//#include <sg_codes.h>			/* APT01-030 2001.06.07 */
//#include <srvcb.h>				/* APT01-030 2001.06.07 */
//#include "unix\stat.h"
#include "AptComDef.h"
#include "apt2api.h"			/*[NSV700M]松下PDP向けｱﾗｰﾑ連動・ﾗﾀﾞｰﾓﾆﾀ起動確認ﾒｯｾｰｼﾞ表示*/
#include "Fgw/FgwProfile.h"
#include "sys/stat.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

typedef enum {
	LaddrHard_V1 = 0,	//V1ﾊｰﾄﾞ
	LaddrHard_V2,		//V2
	LaddrHard_Max
} LADDR_HRAD_KIND;

typedef enum {
	LaddrKey_Search = 0,	//検索実行ｷｰ
	LaddrKey_Kind,			//デバイス種別
	LaddrKey_Addr,			//アドレス
	LaddrKey_Bit,			//ビット位置
	LaddrKey_Net,			//ﾈｯﾄﾜｰｸ
	LaddrKey_Node,			//ノード
	LaddrKey_HostID,		//HostID番号：2008/07/03 ﾀｸﾞ対応により追加
	LaddrKey_Max
} LADDR_KEY_KIND;

static struct LADDR_KEY_LIST {
	char szKey1[6];
	char szKey2[12];
	char szDefault[4];
	char cIniFile[27];
} laddr_key[LaddrHard_Max][LaddrKey_Max] = {
	{
		{"ALARM",	"AlarmSearch",  "1" , 	"/h0/ldrmt/plcmon.ini"},		/*V1ﾊｰﾄﾞ用設定*/
		{"ALARM",	"AlarmKind", 	"00",  	"/h0/ldrmt/plcmon.ini"},
		{"ALARM",	"AlarmAddr",  	"0",  	"/h0/ldrmt/plcmon.ini"},
		{"ALARM",	"AlarmBit",  	"0",  	"/h0/ldrmt/plcmon.ini"},
		{"ALARM",	"Net", 		 	"111", 	"/h0/ldrmt/plcmon.ini"},
		{"ALARM",	"Node", 	 	"1",  	"/h0/ldrmt/plcmon.ini"},
		{"ALARM",	"HostID", 	 	"1",  	"/h0/ldrmt/plcmon.ini"},		// 2008/07/03 ﾀｸﾞ対応により追加
	},
	{
		{"ALARM",	"AlarmSearch",  "1" , 	"/fr0/tool/ldrmt/plcmon.ini"},	/*V2ﾊｰﾄﾞ用設定*/
		{"ALARM",	"AlarmKind", 	"00",  	"/fr0/tool/ldrmt/plcmon.ini"},
		{"ALARM",	"AlarmAddr",  	"0",  	"/fr0/tool/ldrmt/plcmon.ini"},
		{"ALARM",	"AlarmBit",  	"0",  	"/fr0/tool/ldrmt/plcmon.ini"},
		{"ALARM",	"Net", 		 	"111", 	"/fr0/tool/ldrmt/plcmon.ini"},
		{"ALARM",	"Node", 	 	"1",  	"/fr0/tool/ldrmt/plcmon.ini"},
		{"ALARM",	"HostID", 	 	"1",  	"/fr0/tool/ldrmt/plcmon.ini"},	// 2008/07/03 ﾀｸﾞ対応により追加
	},
};

#define	LADDR_KEY_BUF_MAX	64
#define	TEMP_INI_FILE		"/r0/plcmon.ini"

int PNLLDEncodeFromLDStruct(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddrNum, PADDRESS_ENC pAddrEnc);
////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * CopyPrivateProfile関数の説明 \n
 * CFのINIファイルに対してデータ更新する場合、一旦/r0にコピーし編集後、コピーする
 * @param	const char* srcFileName I : コピー元INIファイル名
 * @param	const char* dstFileName I : コピー先INIファイル名
 * @return	bool	 0 - エラー
 *					 1 - 成功 \n
 */
static BOOL CopyPrivateProfile(
	const char* srcFileName,
	const char* dstFileName
	)
{
	int		ret=0;
	char 	workBuf[1024] = "";

	/// CFのINIファイルを/r0のテンプファイルにコピーする
	/// -r = rewrite destination
	/// -f = rewrite destination files with no write permission
	/// -a = abort on error
	sprintf(workBuf, "copy -r -f -a %s %s", srcFileName, dstFileName);
//printf("system(%s)\n", workBuf);
	if( 0 != (ret = system(workBuf))) {
//		printf("system(%s) returns %d\n", workBuf, ret);
		return FALSE;
	}
	//===============================================================
	//[NSV3 Porting]:: resolving build error
	//===============================================================
#ifndef _LINUX //TODO:: [NSV3 Porting] (commented to resolve build error)
#ifdef _DEBUG
	{
		struct stat	filestat;
		int		ret;
		strcpy(workBuf, dstFileName);
		ret = stat(workBuf, &filestat);
		printf("call stat(\"%s\") returns %d, errno = %d\n",
				iniFileName, ret, errno);
	}
#endif
#endif
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLSetLaddrMonitorOption関数の説明 \n
 * 指定したアドレスをラダーモニタI/F用INIファイルに出力する
 * @param	PPANEL_RUN_GLOBAL	*pprgGlobal \n
 *						I : 共通管理情報
 * @param	ADDRESS_NUM	*pAddressAlarm \n
 *						I : アドレス構造体(NULLの場合、全項目をクリアする)
 * @return	short	-1 - エラー
 *					 0 - 成功 \n
 * @todo 1. 2008/04/08 [NSV700M] ラダーモニタ起動時、一旦/r0にｺﾋﾟｰし更新するように変更。
 * @todo 2. 2008/07/03 [NSV801] ﾀｸﾞ対応により、ﾎｽﾄID追加
 */
short PNLSetLaddrMonitorOption(PPANEL_RUN_GLOBAL pprgGlobal, ADDRESS_NUM *pAddressAlarm)
{
	ADDRESS_ENC		stAddrEnc	= {0};
	BOOL			bRet		= FALSE;
	short			i			= 0,
					nHardVer	= LaddrHard_V1;
	char 			szBuf[LaddrKey_Max][LADDR_KEY_BUF_MAX]= {0};
	char 			cHWver		= 0;			/* バージョン */

	if (!pprgGlobal) {
		return -1;
	}
	/*ﾊｰﾄﾞｳｪｱﾊﾞｰｼﾞｮﾝ取得*/
	cHWver = getHWver();
	if (cHWver == '1') {			/* V1ハード */
		nHardVer = LaddrHard_V1;
	}
	else {
		nHardVer = LaddrHard_V2;
	}
	
	/// todo 1. 更新用INIファイルをCFからコピーする
	CopyPrivateProfile(laddr_key[nHardVer][0].cIniFile,TEMP_INI_FILE);
	
	//バッファ初期化
	for (i = 0; i < LaddrKey_Max; i++) {
		memset(szBuf[i], '\0', LADDR_KEY_BUF_MAX);
	}
	//書き込みデータ編集
	if (NULL != pAddressAlarm) {
		/// ｱﾄﾞﾚｽ構造体からｴﾝｺｰﾄﾞしたﾃﾞｰﾀを取得する
		if (0 == PNLLDEncodeFromLDStruct(pprgGlobal, pAddressAlarm, &stAddrEnc)) {
			//エンコード結果を文字列化して保存
			for (i = 0; i < LaddrKey_Max; i++) {
				switch (i) {
				case LaddrKey_Search:
					sprintf(szBuf[i], "%d", 1);
					break;
				case LaddrKey_Kind:
					sprintf(szBuf[i], "%02X", stAddrEnc.ioKind);
					break;
				case LaddrKey_Addr:
					sprintf(szBuf[i], "%d", stAddrEnc.ulAddress);
					break;
				case LaddrKey_Bit:
					sprintf(szBuf[i], "%d", stAddrEnc.nBit);
					break;
				case LaddrKey_Net:
					sprintf(szBuf[i], "%d", stAddrEnc.wNetwork);
					break;
				case LaddrKey_Node:
					sprintf(szBuf[i], "%d", stAddrEnc.wNode);
					break;
				case LaddrKey_HostID:	// todo 2. ﾎｽﾄID追加
					sprintf(szBuf[i], "%d", stAddrEnc.wHostID);
					break;
				default:
					break;
				}
			}
		}
	}
	//INIファイル書き込み
	for (i = 0; i < LaddrKey_Max; i++) {
		/// todo 1. 2008/04/03 ｼｸﾞﾅﾙが飛ばなくなるための回避策
		/// /r0にコピーしたINIファイルを更新する
		bRet = WritePrivateProfileString(
										laddr_key[nHardVer][i].szKey1,
										laddr_key[nHardVer][i].szKey2,
										szBuf[i],
										TEMP_INI_FILE);
//	printf("WritePrivateProfileString[%s]key1[%s],key2[%s],buf[%s] \n", TEMP_INI_FILE, laddr_key[nHardVer][i].szKey1,
//										laddr_key[nHardVer][i].szKey2,	szBuf[i]);
		if (!bRet) {
			//書き込み失敗でも成功を返す
			return 0;
		}
	}
	//ユーザが更新可能なようにパーミッション変更しておく
	chmod( TEMP_INI_FILE, 0x0333 );

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSSetLaddrMonitorOption関数の説明 \n
 * 指定したアドレスをラダーモニタI/F用INIファイルに出力する
 * @param	void	*pHandle \n
 *						I : 部品ハンドル
 * @param	ADDRESS_NUM	*pAddressAlarm \n
 *						I : アドレス構造体
 * @return	short	-1 - 引数エラー
 *					 0 - 成功 \n
 */
short IPSSSetLaddrMonitorOption(void *pHandle, ADDRESS_NUM *pAddressAlarm)
{
	PPANEL_RUN_GLOBAL	pprgGlobal = NULL;

	if (!pHandle || !pAddressAlarm) {
		return -1;
	}

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if (!pprgGlobal) {
		return -1;
	}

	return(PNLSetLaddrMonitorOption(pprgGlobal, pAddressAlarm));
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLAlarmMentenanceInfo関数の説明 \n
 * プロジェクトのアラーム保持情報に情報をセットする。
 * @param	void				*pHandle \n
 *								I : 部品ハンドル
 * @param	short				nCrntPage \n
 *								I : 現在表示中の画面番号(-1:カレント画面番号をこの関数で取得する)
 * @param	ALARM_MAINTE_INFO	*pAlameInfo \n
 *								I : アラーム／イベント保持情報 \n
 *								画面番号は、本関数で設定する。
 * @return	short	-1 - 引数エラー
 *					 0 - 成功 \n
 * @todo 1. 2008.03.25	[NSV700M]ｼｰﾄのｱﾗｰﾑ選択時は検索しないように対応
 */
short PNLSetAlarmMentenanceInfo( void *pHandle, short nCrntPage, PALARM_MAINTE_INFO pAlameInfo )
{
	PPANEL_RUN_GLOBAL	pprgGlobal		= NULL;
	PPANEL_RUN_WINDOW	pprwGlobal		= NULL;
	PPROJECT_FILE 		pprjfileData	= NULL;			//	プロジェクトデータ
	PPANEL_USER_DLL 	pudData 		= NULL;
	//引数チェック
	if (!pHandle || !pAlameInfo ) {
		return -1;
	}
	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if (!pprgGlobal) {
		return -1;
	}
	pprjfileData = pprgGlobal->getprojectdata() ;
	if (!pprjfileData) {
		return -1;
	}
	pudData = (PPANEL_USER_DLL)pHandle;
	//ページ番号指定なしの場合
	if (nCrntPage < 0 && pudData->getpdData()) {
		//ｼｰﾄ上の部品かﾁｪｯｸ
		if (1 != pudData->getpdData()->nMaster) {
			//ページ番号取得
			pprwGlobal 	= ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
			if (!pprwGlobal) {
				pprwGlobal = PNLGetActivePage(pprgGlobal);
				if (pprwGlobal) {
					pAlameInfo->wPageNo = pprwGlobal->getcrntpage();
				}
				else {
					pAlameInfo->wPageNo = pprgGlobal->getchildrunwindow(0)->getcrntpage();
				}
			}
			else {
				pAlameInfo->wPageNo = pprwGlobal->getcrntpage();
			}
			//部品ID取得
			pAlameInfo->wID = pudData->getpdData()->wID;
		}
		else {
			//ｼｰﾄ上の部品はｾｯﾄしない
			/*todo 1.ｼｰﾄのｱﾗｰﾑ選択時は検索しないようにｸﾘｱする*/
			pprjfileData->AlarmMaintInfo.wPageNo = 0;
			pprjfileData->AlarmMaintInfo.wID = 0;
			pprjfileData->AlarmMaintInfo.nSelect = -1;
			pprjfileData->AlarmMaintInfo.nTop = -1;
			pprjfileData->AlarmMaintInfo.wItemID = 0;

			return 0;
		}
	}
	//ページ番号指定ありの場合、指定ページ番号を設定
	else {
		pAlameInfo->wStartScreen = nCrntPage;
		pAlameInfo->wPageNo = nCrntPage;
	}
	//選択アラーム情報保存
	memcpy( &pprjfileData->AlarmMaintInfo, pAlameInfo, sizeof(ALARM_MAINTE_INFO));

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetAlarmMentenanceInfo関数の説明 \n
 * プロジェクトのアラーム保持情報から情報を取得する。
 * @param	void				*pHandle \n
 *								I : 部品ハンドル
 * @param	short				nCrntPage \n
 *								I : 現在表示中の画面番号
 									0以上:アラーム／イベント保持情報取得のみ)
 									0未満:ｶﾚﾝﾄの画面番号と保持情報をﾁｪｯｸして取得
 * @param	ALARM_MAINTE_INFO	*pAlameInfo \n
 *								O - アラーム／イベント保持情報
 * @return	short	-4 - 部品IDが違う
 *					-3 - ページ番号が違う
 *					-2 - 初期化のまま
 *					-1 - 引数エラー
 *					 0 - 成功 \n
 */
short PNLGetAlarmMentenanceInfo( void *pHandle, short nCrntPage, PALARM_MAINTE_INFO pAlameInfo )
{
	short				nret			= 0;
	PPANEL_RUN_GLOBAL	pprgGlobal		= NULL;
	PPROJECT_FILE 		pprjfileData	= NULL;			//	プロジェクトデータ
	PPANEL_USER_DLL 	pudData 		= NULL;
	int					nPage			= 0;

	if (!pHandle || !pAlameInfo ) {
		return -1;
	}
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if( !pprgGlobal ) {
		return -1;
	}
	pprjfileData = pprgGlobal->getprojectdata() ;
	if (!pprjfileData) {
		return -1;
	}
	pudData		= (PPANEL_USER_DLL)pHandle;
	//ページ番号指定ありの場合
	if (nCrntPage >= 0) {
		memcpy( pAlameInfo, &pprjfileData->AlarmMaintInfo, sizeof(ALARM_MAINTE_INFO));
		return 0;
	}
	//ページ番号指定なしの場合
	else {
		if (!pprgGlobal->getrunwindow()) {
			if (pprgGlobal->getchildrunwindow(0)) {
				nPage = pprgGlobal->getchildrunwindow(0)->getcrntpage();
			}
			else {
				/// 起動時何もないので、事前にｾｯﾄしておいた起動画面番号を使用する
				nPage = pprjfileData->AlarmMaintInfo.wStartScreen;
			}
		}
		else {
			PPANEL_RUN_WINDOW	pprwGlobal		= NULL;
			pprwGlobal = pprgGlobal->getrunwindow();
			if (pprwGlobal) {
				nPage = pprwGlobal->getcrntpage();
			}
			else {
				pprwGlobal = PNLGetActivePage(pprgGlobal);
				if (pprwGlobal) {
					nPage = pprwGlobal->getcrntpage();
				}
				else {
					nPage = pprgGlobal->getchildrunwindow(0)->getcrntpage();
				}
			}
		}
	}
	if (pudData->getpdData()) {
		if ((0 > pprjfileData->AlarmMaintInfo.nSelect) && (0 > pprjfileData->AlarmMaintInfo.nTop)) {
			//初期化時のまま
			nret = -2;
		}
		else {
			if( pprjfileData->AlarmMaintInfo.wPageNo == nPage && 
				pprjfileData->AlarmMaintInfo.wID == pudData->getpdData()->wID ) {
				memcpy( pAlameInfo, &pprjfileData->AlarmMaintInfo, sizeof(ALARM_MAINTE_INFO));
				nret = 0;
			}
			else {
				if (pprjfileData->AlarmMaintInfo.wPageNo != nPage) {
					//ページが違う
					nret = -3;
				}
				else {
					//部品IDが違う
					nret = -4;
				}
			}
		}
	}
	else {
		nret = -1;
	}
	return nret;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSGetAlarmMentenancePartsID関数の説明 \n
 * プロジェクトのアラーム保持情報から部品IDを取得する。
 * 同一画面上にない場合はｴﾗｰを返す
 * @param	void				*pHandle \n
 *								I : 部品ハンドル
 * @return	short	0以上 - 部品ID
 *					-1 	  - 引数ｴﾗｰ
 *					-2 	  - 見つからない
 */
short IPSSGetAlarmMentenancePartsID(void *pHandle)
{
	short				nID				= -1;
	PPANEL_RUN_GLOBAL	pprgGlobal		= NULL;
	PPANEL_RUN_WINDOW	pprwGlobal		= NULL;
	PPROJECT_FILE 		pprjfileData	= NULL;
	PPANEL_USER_DLL 	pudData 		= NULL;
	//引数ﾁｪｯｸ
	if (!pHandle ) {
		return -1;
	}

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	pprjfileData = pprgGlobal->getprojectdata() ;
	pudData		= (PPANEL_USER_DLL)pHandle;

	if( !pprjfileData || !pudData->getpdData() ) {
		return -1;
	}
	else {
		//画面番号取得
		WORD	wCurPage = 0;
		pprwGlobal 	= pudData->getprwGlobal();
		if (!pprwGlobal) {
			wCurPage = pprgGlobal->getchildrunwindow(0)->getcrntpage();
		}
		else {
			wCurPage = pprwGlobal->getcrntpage();
		}
		//選択ｱﾗｰﾑ情報の画面番号と、自画面番号を比較
		if (pprjfileData->AlarmMaintInfo.wPageNo == wCurPage) {
			nID = (short)pprjfileData->AlarmMaintInfo.wID;
		}
		else {
			//同一画面上でないためｴﾗｰ
			nID = -2;
		}
	}
	return nID;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSResetAlarmMentenanceInfo関数の説明 \n
 * プロジェクトのアラーム保持情報初期化する。
 * @param	void				*pHandle \n
 *								I : 部品ハンドル
 * @return	short	-1 - 引数エラー
 *					 0 - 成功 \n
 */
short IPSSResetAlarmMentenanceInfo( void *pHandle )
{
	short				nret			= 0;
	PPANEL_RUN_GLOBAL	pprgGlobal		= NULL;
	PPROJECT_FILE 		pprjfileData	= NULL;			//	プロジェクトデータ
	PPANEL_USER_DLL 	pudData 		= NULL;
	int					nPage			= 0;

	if (!pHandle) {
		return -1;
	}

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if( !pprgGlobal ) {
		return -1;
	}
	pprjfileData = pprgGlobal->getprojectdata() ;

	if( !pprjfileData ) {
		return -1;
	}
	else {
		pprjfileData->AlarmMaintInfo.wPageNo = 0;
		pprjfileData->AlarmMaintInfo.wID = 0;
		pprjfileData->AlarmMaintInfo.nSelect = -1;
		pprjfileData->AlarmMaintInfo.nTop = -1;
		pprjfileData->AlarmMaintInfo.wItemID = 0;
	}
	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLSetAlarmInfoAllAlmHist関数の説明 \n
 * 画面上の全ｱﾗｰﾑ/ｲﾍﾞﾝﾄｻﾏﾘ・履歴部品に選択ｱﾗｰﾑ情報設定ｺﾏﾝﾄﾞを送信する
 * @param	PPANEL_RUN_GLOBAL	*pprgGlobal \n
 *						I : 共通管理情報
 * @param	PPANEL_DATA			pppdPage \n
 * 						I: 移動順序を取得する部品の部品ヘッダ情報\n
 * @param	PPANEL_RUN_WINDOW	pprwGlobal \n
 * 						I: ウィンドウ毎Global構造体のポインタ \n
 * @param	WORD				wPartsID \n
 * 						I: ｺﾏﾝﾄﾞ発行元部品ID \n
 * @return	short	-1 - 引数エラー
 *					 0 - 成功 \n
 */
short PNLSetAlarmInfoAllAlmHist(
								PPANEL_RUN_GLOBAL	pprgGlobal,
								PPANEL_DATA*		pppdPage,
								PPANEL_RUN_WINDOW	pprwGlobal,
								WORD				wSrcPageNo,
								WORD				wSrcPartsID
								)
{
	short				nRet		= 0;
	WORD				wPage		= 0;
	WORD				wResult		= 0;
	int					index		= 0;
	int					i			= 0;
	PANEL_USER_DLL		pudData;
	PPANEL_DATA			*pppdTemp	= NULL;
	PPANEL_DATA			ppdData		= NULL;
	PANEL_CONTENTS		pnlContents;
	PPANEL_FRAME_RUN	ppnlActF	= NULL;
	//引数チェック
	if (!pprgGlobal || !pppdPage || !pprwGlobal) {
		return -1;
	}
	//部品数分ループして処理する
	for (i = 0 ; pppdPage[i]; i++) {
		//部品ハンドル保存
		ppdData = pppdPage[i];
		/// ｼｰﾄの部品は無視
		if (ppdData->nMaster == 1) {
			continue;
		}
		//ｺﾏﾝﾄﾞ発行元部品は無処理
		if ((pprwGlobal->getcrntpage() == wSrcPageNo) && (ppdData->wID == wSrcPartsID)) {
			continue;
		}
		///部品種別で分岐
		switch (ppdData->wType) {
		case ACT_FRAME:
			///ﾌﾚｰﾑ内の部品をﾁｪｯｸ
			pnlContents = ppdData->pnlContents;
			ppnlActF = pnlContents.ppnlFrameRun;
			///表示中ﾍﾟｰｼﾞ番号取得
			wPage = PNLGetFramePage(ppdData, pprwGlobal, 0);
			if (wPage >= ppnlActF->wPageMax) {
				continue;
			}
			pppdTemp = ppnlActF->ppppnldataCell[wPage];
			PNLSetAlarmInfoAllAlmHist(pprgGlobal, pppdTemp, pprwGlobal, wSrcPageNo, wSrcPartsID);
			break;
		case ACT_TABLE:				// 表動画 
		case ACT_TABLE_USER:		// 表USER動画 
		case ACT_USER:				// ユーザ定義動画 
		case ACT_RECT:				// 矩形
		case ACT_OVAL:				// 円
		case ACT_LINE:				// 直線
		case ACT_POLY:				// 多角形
		case ACT_PIE:				// 扇形
		case ACT_ARC:				// 円弧
		case ACT_LINES:				// 連続直線
		case ACT_ALLOW:				// NSV62:矢印図形
		case ACT_GROUP:				// Group
			break;
		default:
			//各部品の選択アラーム情報保存処理実行
			//実際に処理が行われるのは、ｱﾗｰﾑ/ｲﾍﾞﾝﾄｻﾏﾘ履歴部品のみ
			index =  ppdData->ulSizeOfData;	// ここにDLL index no.がセットされている
			if (index < pprgGlobal->getmaxparts()) {
				///必要最小限の部品ハンドルを作成
				pudData.setprwGlobal(pprwGlobal);
				pudData.setprgGlobal(pprgGlobal);
				pudData.setpdData(ppdData);
				wResult = 0;
				//部品情報保存
				ALARM_MAINTE_INFO	stAlmInfo = {0};
				//初期値設定
				stAlmInfo.nTop = -1;
				stAlmInfo.nSelect = -1;
				stAlmInfo.wItemID = 0;
				//画面番号保存
				stAlmInfo.wPageNo = pprwGlobal->getcrntpage();
				//部品ID保存
				stAlmInfo.wID = ppdData->wID;
				//処理実行
				pprgGlobal->getpartsdllinfoaddr(index)->procIppiOnCommand(&pudData, IPPI_COMMAND_SET_ALMHISTINFO, (void*)&stAlmInfo, &wResult);
			}
		}
	}

	return(nRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSSetAlarmInfoAllAlmHist関数の説明 \n
 * 画面上の全ｱﾗｰﾑ/ｲﾍﾞﾝﾄｻﾏﾘ・履歴部品に選択ｱﾗｰﾑ情報設定ｺﾏﾝﾄﾞを送信する
 * @param	void	*pHandle \n
 *						I : 部品ハンドル
 * @return	short	-1 - 引数エラー
 *					 0 - 成功 \n
 */
short IPSSSetAlarmInfoAllAlmHist(void *pHandle)
{
	short				nRet		= 0;
	short				nWcnt		= 0;
	WORD				wSrcPageNo	= 0,
						wSrcPartsID	= 0;
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;
	PPANEL_RUN_WINDOW	pprwGlobal	= NULL;
	PPANEL_DATA			*pppdPage	= NULL;
	PPANEL_USER_DLL 	pudData		= NULL;

	if (!pHandle) {
		return -1;
	}
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if (!pprgGlobal) {
		return -1;
	}
	pudData = (PPANEL_USER_DLL)pHandle;
	if (!pudData->getpdData()) {
		return -1;
	}
	//送信元情報取得
	wSrcPageNo = (((PANEL_USER_DLL*)pHandle)->getprwGlobal())->getcrntpage();
	wSrcPartsID = pudData->getpdData()->wID;
	//表示中の全画面に処理実行
	for (nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++) {
		pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
		if (pprwGlobal) {
			pppdPage = pprwGlobal->getpdpage();
			//選択アラーム情報設定
			PNLSetAlarmInfoAllAlmHist(pprgGlobal, pppdPage, pprwGlobal, wSrcPageNo, wSrcPartsID);
		}
	}

	return(nRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLSetAlarmInfoAlmHist関数の説明 \n
 * 同一画面上の全ｱﾗｰﾑ/ｲﾍﾞﾝﾄｻﾏﾘ・履歴部品に選択ｱﾗｰﾑ情報設定ｺﾏﾝﾄﾞを送信する
 * @param	PPANEL_RUN_GLOBAL	*pprgGlobal \n
 *						I : 共通管理情報
 * @param	PPANEL_DATA			pppdPage \n
 * 						I: 移動順序を取得する部品の部品ヘッダ情報\n
 * @param	PPANEL_RUN_WINDOW	pprwGlobal \n
 * 						I: ウィンドウ毎Global構造体のポインタ \n
 * @return	short	-1 - 引数エラー
 *					 0 - 成功 \n
 */
short PNLSetAlarmInfoAlmHist(
							PPANEL_RUN_GLOBAL	pprgGlobal,
							PPANEL_DATA*		pppdPage,
							PPANEL_RUN_WINDOW	pprwGlobal
							)
{
	short				nRet		= 0;
	WORD				wPage		= 0;
	WORD				wResult		= 0;
	int					index		= 0;
	int					i			= 0;
	PANEL_USER_DLL		pudData;
	PPANEL_DATA			*pppdTemp	= NULL;
	PPANEL_DATA			ppdData		= NULL;
	PANEL_CONTENTS		pnlContents;
	PPANEL_FRAME_RUN	ppnlActF	= NULL;
	//引数チェック
	if (!pprgGlobal || !pppdPage || !pprwGlobal) {
		return -1;
	}
	//部品数分ループして処理する
	for (i = 0 ; pppdPage[i]; i++) {
		//部品ハンドル保存
		ppdData = pppdPage[i];
		/// ｼｰﾄの部品は無視
		if (ppdData->nMaster == 1) {
			continue;
		}
		///部品種別で分岐
		switch (ppdData->wType) {
		case ACT_FRAME:
			///ﾌﾚｰﾑ内の部品をﾁｪｯｸ
			pnlContents = ppdData->pnlContents;
			ppnlActF = pnlContents.ppnlFrameRun;
			///表示中ﾍﾟｰｼﾞ番号取得
			wPage = PNLGetFramePage(ppdData, pprwGlobal, 0);
			if (wPage >= ppnlActF->wPageMax) {
				continue;
			}
			pppdTemp = ppnlActF->ppppnldataCell[wPage];
			PNLSetAlarmInfoAlmHist(pprgGlobal, pppdTemp, pprwGlobal);
			break;
		case ACT_TABLE:				// 表動画 
		case ACT_TABLE_USER:		// 表USER動画 
		case ACT_USER:				// ユーザ定義動画 
		case ACT_RECT:				// 矩形
		case ACT_OVAL:				// 円
		case ACT_LINE:				// 直線
		case ACT_POLY:				// 多角形
		case ACT_PIE:				// 扇形
		case ACT_ARC:				// 円弧
		case ACT_LINES:				// 連続直線
		case ACT_ALLOW:				// NSV62:矢印図形
		case ACT_GROUP:				// Group
			break;
		default:
			//各部品の選択アラーム情報保存処理実行
			//実際に処理が行われるのは、ｱﾗｰﾑ/ｲﾍﾞﾝﾄｻﾏﾘ履歴部品のみ
			index =  ppdData->ulSizeOfData;	// ここにDLL index no.がセットされている
			if (index < pprgGlobal->getmaxparts()) {
				///必要最小限の部品ハンドルを作成
				pudData.setprwGlobal(pprwGlobal);
				pudData.setprgGlobal(pprgGlobal);
				pudData.setpdData(ppdData);
				wResult = 0;
				//部品情報保存
				ALARM_MAINTE_INFO	stAlmInfo = {0};
				//初期値設定
				stAlmInfo.nTop = -1;
				stAlmInfo.nSelect = -1;
				stAlmInfo.wItemID = 0;
				//画面番号保存
				stAlmInfo.wPageNo = pprwGlobal->getcrntpage();
				//部品ID保存
				stAlmInfo.wID = ppdData->wID;
				//処理実行
				pprgGlobal->getpartsdllinfoaddr(index)->procIppiOnCommand(&pudData, IPPI_COMMAND_SET_ALMHISTINFO, (void*)&stAlmInfo, &wResult);
			}
		}
	}

	return(nRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSSetAlarmInfoAlmHist関数の説明 \n
 * 同一画面上の全ｱﾗｰﾑ/ｲﾍﾞﾝﾄｻﾏﾘ・履歴部品に選択ｱﾗｰﾑ情報設定ｺﾏﾝﾄﾞを送信する
 * @param	void	*pHandle \n
 *						I : 部品ハンドル
 * @return	short	-1 - 引数エラー
 *					 0 - 成功 \n
 */
short IPSSSetAlarmInfoAlmHist(void *pHandle)
{
	short				nRet		= 0;
	short				nWcnt		= 0;
	WORD				wSrcPageNo	= 0;
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;
	PPANEL_RUN_WINDOW	pprwGlobal	= NULL;
	PPANEL_DATA			*pppdPage	= NULL;
	PPANEL_USER_DLL 	pudData		= NULL;
	//引数ﾁｪｯｸ
	if (!pHandle) {
		return -1;
	}
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if (!pprgGlobal) {
		return -1;
	}
	pudData = (PPANEL_USER_DLL)pHandle;
	if (!pudData->getpdData()) {
		return -1;
	}
	//送信元画面番号取得
	wSrcPageNo = (((PANEL_USER_DLL*)pHandle)->getprwGlobal())->getcrntpage();
	//表示中の全画面に処理実行
	for (nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++) {
		pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
		if (pprwGlobal) {
			if (wSrcPageNo == pprwGlobal->getcrntpage()) {
				pppdPage = pprwGlobal->getpdpage();
				//選択アラーム情報設定
				PNLSetAlarmInfoAlmHist(pprgGlobal, pppdPage, pprwGlobal);
				break;
			}
		}
	}

	return(nRet);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsIndicateParts関数の説明 \n
 * 指定された部品が表示される部品かﾁｪｯｸする
 * @param	PPANEL_RUN_GLOBAL	*pprgGlobal \n
 *						I:共通管理情報
 * @param	PPANEL_DATA			pppdPage \n
 * 						I:移動順序を取得する部品の部品ヘッダ情報\n
 * @param	PPANEL_RUN_WINDOW	pprwGlobal \n
 * 						I:ウィンドウ毎Global構造体のポインタ \n
 * @param	WORD				wPartsID
 *						I:部品ID \n
 * @return	BOOL	TRUE - 表示する
 *					FALSE - 表示しない\n
 */
BOOL PNLIsIndicateParts(
						PPANEL_RUN_GLOBAL	pprgGlobal,
						PPANEL_DATA*		pppdPage,
						PPANEL_RUN_WINDOW	pprwGlobal,
						WORD				wPartsID
						)
{
	BOOL				bReturn		= FALSE;
	WORD				wPage		= 0;
	WORD				wResult		= 0;
	int					index		= 0;
	int					i			= 0;
	PANEL_USER_DLL		pudData;
	PPANEL_DATA			*pppdTemp	= NULL;
	PPANEL_DATA			ppdData		= NULL;
	PANEL_CONTENTS		pnlContents;
	PPANEL_FRAME_RUN	ppnlActF	= NULL;

	//引数チェック
	if (!pprgGlobal || !pppdPage) {
		/*pppdPageがNULLの場合は、表示される部品がない場合*/
		return FALSE;
	}
	//部品数分ループして処理する
	for (i = 0 ; pppdPage[i]; i++) {
		//部品ハンドル保存
		ppdData = pppdPage[i];
		/// ｼｰﾄの部品は無視
		if (ppdData->nMaster == 1) {
			continue;
		}
		///部品種別で分岐
		switch (ppdData->wType) {
		case ACT_FRAME:
			///ﾌﾚｰﾑ内の部品をﾁｪｯｸ
			pnlContents = ppdData->pnlContents;
			ppnlActF = pnlContents.ppnlFrameRun;
			///表示中ﾍﾟｰｼﾞ番号取得
			wPage = PNLGetFramePage(ppdData, pprwGlobal, 0);
			if (wPage >= ppnlActF->wPageMax) {
				continue;
			}
			pppdTemp = ppnlActF->ppppnldataCell[wPage];
			bReturn = PNLIsIndicateParts(pprgGlobal, pppdTemp, pprwGlobal, wPartsID);
			break;
		case ACT_TABLE:				// 表動画 
		case ACT_TABLE_USER:		// 表USER動画 
		case ACT_USER:				// ユーザ定義動画 
		case ACT_RECT:				// 矩形
		case ACT_OVAL:				// 円
		case ACT_LINE:				// 直線
		case ACT_POLY:				// 多角形
		case ACT_PIE:				// 扇形
		case ACT_ARC:				// 円弧
		case ACT_LINES:				// 連続直線
		case ACT_ALLOW:				// NSV62:矢印図形
		case ACT_GROUP:				// Group
			break;
		default:
			if (wPartsID == ppdData->wID) {
				bReturn = TRUE;
			}
			break;
		}
		if (TRUE == bReturn) {
			break;
		}
	}

	return(bReturn);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSIsIndicateParts関数の説明 \n
 * 指定された部品が同一画面上の表示される部品かﾁｪｯｸする
 * @param	void	*pHandle I : 部品ハンドル \n
 * @param	WORD	wPartsID I : 部品ID \n
 * @return	BOOL	TRUE - 表示する
 *					FALSE - 表示しない\n
 */
BOOL IPSSIsIndicateParts(void *pHandle, WORD wPartsID)
{
	BOOL				bReturn		= FALSE;
	short				nWcnt		= 0;
	WORD				wSrcPageNo	= 0;
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;
	PPANEL_RUN_WINDOW	pprwGlobal	= NULL;
	PPANEL_DATA			*pppdPage	= NULL;
	PPANEL_USER_DLL 	pudData		= NULL;
	//引数ﾁｪｯｸ
	if (!pHandle) {
		return FALSE;
	}
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if (!pprgGlobal) {
		return FALSE;
	}
	pudData = (PPANEL_USER_DLL)pHandle;
	if (!pudData->getpdData()) {
		return FALSE;
	}
	//画面番号取得
	WORD	wCurPage = 0;
	pprwGlobal 	= pudData->getprwGlobal();
	if (!pprwGlobal) {
		wCurPage = pprgGlobal->getchildrunwindow(0)->getcrntpage();
	}
	else {
		wCurPage = pprwGlobal->getcrntpage();
	}
	//表示中の全画面に処理実行
	for (nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++) {
		pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
		if (pprwGlobal) {
			/*指定画面と同一画面かﾁｪｯｸ*/
			if (wCurPage == pprwGlobal->getcrntpage()) {
				pppdPage = pprwGlobal->getpdpage();
				//部品ﾁｪｯｸ
				bReturn = PNLIsIndicateParts(pprgGlobal, pppdPage, pprwGlobal, wPartsID);
				if (TRUE == bReturn) {
					break;
				}
			}
		}
	}

	return(bReturn);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSGetLdrMonChange関数の説明 \n
 * ﾗﾀﾞｰﾓﾆﾀ／画面切換確認メッセージ表示するかどうかのフラグを返す
 * @param	void	*pHandle I : 部品ハンドル \n
 * @return	short	0 - 確認メッセージ表示しない
 *					1 - 確認メッセージ表示する\n
 */
short IPSSGetLdrMonChange(void *pHandle)

{
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;

	if (!pHandle) {
		return 0;
	}
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if (!pprgGlobal) {
		return 0;
	}
	return pprgGlobal->getnLdrMonChange();
}

