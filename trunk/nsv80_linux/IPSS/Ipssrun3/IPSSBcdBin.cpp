// ============================================================================

// @(h) BcdBin.cpp







#define _OPT_PROTOS

#include "IPSSCommonInclude.h"

//#include "EndChg.h"



#ifdef DMALLOC

#include "dmalloc.h"

#endif




// $SWのBCD／バイナリフラグ(0:BCD  1:バイナリ)
char cSWDispBin;		// 画面のBCD／バイナリフラグ
char cSWpopupBin;		// ポップアップ画面のBCD／バイナリフラグ
char cSWPtBin;			// PT動作制御のBCD／バイナリフラグ
char cSWDataBin;		// 日付・時間のBCD／バイナリフラグ
char cSWAlarmBin;		// アラーム／イベントのBCD／バイナリフラグ
char cSWMacroBin;		// マクロのBCD／バイナリフラグ
char cSWIndexBin;		// アドレス・インデックスのBCD／バイナリフラグ
char cSWDataLogBin;		// データログのBCD／バイナリフラグ
char cSWDataBlockBin;	// データブロックのBCD／バイナリフラグ
char cSWLoginBin;		// ログインのBCD／バイナリフラグ

// 間接指定のBCD／バイナリフラグ(0:BCD  1:バイナリ)
char cIndirectPageBcd;			// 画面／ページ指定のBCD／バイナリフラグ
char cIndirectFileLineBcd;		// ファイル行指定のBCD／バイナリフラグ
char cIndirectAlarmIDBcd;		// アラームIDのBCD／バイナリフラグ
char cIndirectAlarmOptBcd;		// アラーム付属情報のBCD／バイナリフラグ

// 関数定義
extern long	 GetSystemInitValue( int nkey );


/////////////////////////////////////////////////////////////////////////////
/**
* $SW及び間接指定のBCD／バイナリフラグの初期化を行う関数である。 \n
* $SWのBCD／バイナリフラグはSystem.iniから取得する。
* 間接指定のBCD／バイナリフラグはProjectFileのcParaから取得する。 \n
* @param		void *pprg \n
*				I:PANEL_RUN_GLOBALへのポインタ \n
* @return		NONE \n
* @see			StartRunInit() \n
* @note			NSV60 間接指定アドレスのBCD対応により追加 \n
* 				NSV63 連続線描画部品のｱﾄﾞﾚｽ指定値に対するBCD対応を追加\n
* 				2005.12.02 [NSV660] ﾛｸﾞｲﾝﾚﾍﾞﾙ値に対するBCD対応を追加
*
* @todo1		[NSV670] NT互換標準化対応 NT互換設定
* @todo 2.		2006.11.07 [NSV660C] 時刻合わせ用のBCD/BINを追加
* @todo 3.		2008.03.14 [NSV800] コンテンツの場合、現状バイナリのみなので0をセットしておく
* @todo 4.		2008.11.01 [NSV812] APT08-060:コンテンツ番号BCD/BIN設定をOEMデータの中から抽出する
* @todo 5.  	2009/03/03 [NSV820] コンテンツ番号は、バージョンにより切り替える仕様とする
*/
void PNLInitBcdBin(void *pprg)
{
	PROJECT_FILE *pprjfileData = NULL;
	PPANEL_RUN_GLOBAL pprgGlobal = (PPANEL_RUN_GLOBAL)pprg;
	pprjfileData = pprgGlobal->getprojectdata();
	short nWork = 0;

	// System.iniから読み出してPANEL_RUN_GLOBALに入れる
	pprgGlobal->setbcdbinflag(TYPE_DISP, GetSystemInitValue(26));
	pprgGlobal->setbcdbinflag(TYPE_POPUP, GetSystemInitValue(27));
	pprgGlobal->setbcdbinflag(TYPE_PT, GetSystemInitValue(28));
	pprgGlobal->setbcdbinflag(TYPE_DATE, GetSystemInitValue(29));
	pprgGlobal->setbcdbinflag(TYPE_ALARM, GetSystemInitValue(30));
	pprgGlobal->setbcdbinflag(TYPE_MACRO, GetSystemInitValue(31));
	pprgGlobal->setbcdbinflag(TYPE_INDEX, GetSystemInitValue(32));
	pprgGlobal->setbcdbinflag(TYPE_DATALOG, GetSystemInitValue(33));
	pprgGlobal->setbcdbinflag(TYPE_DATABLOCK, GetSystemInitValue(34));
	pprgGlobal->setbcdbinflag(TYPE_LOGIN, GetSystemInitValue(36));		// [NSV660]ﾛｸﾞｲﾝ用BCD/BIN定義
	// プロジェクトファイルから読み出してPANEL_RUN_GLOBALにいれる
	memcpy(&nWork, &pprjfileData->cOemPara[3058], 2);
	IPSSChgEndian16(&nWork);
	pprgGlobal->setbcdbinflag(TYPE_PAGENO, nWork);
	memcpy(&nWork, &pprjfileData->cOemPara[3060], 2);
	IPSSChgEndian16(&nWork);
	pprgGlobal->setbcdbinflag(TYPE_FILELINE, nWork);
	memcpy(&nWork, &pprjfileData->cOemPara[3062], 2);
	IPSSChgEndian16(&nWork);
	pprgGlobal->setbcdbinflag(TYPE_ALARMID, nWork);
	memcpy(&nWork, &pprjfileData->cOemPara[3064], 2);
	IPSSChgEndian16(&nWork);
	pprgGlobal->setbcdbinflag(TYPE_ALARMOPT, nWork);
	memcpy(&nWork, &pprjfileData->cOemPara[3066], 2);
	IPSSChgEndian16(&nWork);
	pprgGlobal->setbcdbinflag(TYPE_DATALOGCUR, nWork);
	memcpy(&nWork, &pprjfileData->cOemPara[3660], 2);
	IPSSChgEndian16(&nWork);
	pprgGlobal->setbcdbinflag(TYPE_MACROINDIRECT, nWork);
	memcpy(&nWork, &pprjfileData->cOemPara[3668], 2);		/* NSV63:連続線部品 */
	IPSSChgEndian16(&nWork);
	pprgGlobal->setbcdbinflag(TYPE_LINEDRAW, nWork);

	/* todo 1. */
	PPANEL_SET_TIME pSetTime = NULL;
	pSetTime = pprgGlobal->getSetTimeInfo();
	pprgGlobal->setbcdbinflag( TYPE_SETTIME, pSetTime->nBcdBin );
	
	// todo 3. コンテンツは現状バイナリのみ
	// todo 4. コンテンツ番号BCD/BIN設定をOEMデータの中から抽出する
	// todo 5. Ver8未満は、BIN固定とする、Ver8以上は、コンテンツ番号BCD/BIN設定をOEMデータの中から抽出する
	// OFFSET 型 			変数名
	// [3798] ADDRESS_NUM	addrSE;			: [NSV670]NT互換対応 $SE(ウインドウ制御エリア割付先頭アドレス)
	// [3810] short 		nContensBCD;	: [NSV812]ｺﾝﾃﾝﾂ番号指定BCD/BIN設定 0:バイナリ 1:BCD
	// [3812] short 		nStateSpecBCD;	: 未対応 [NSV812]状態指定BCD/BIN設定 0:バイナリ 1:BCD
	PANEL_USER_DLL pudData ;
	memset( &pudData,0x00, sizeof(PANEL_USER_DLL));
	pudData.setprgGlobal(pprgGlobal);
	if( IPSSGetVersionInfo( (void *)&pudData ) < 0x800 ) {
		/// todo 3. コンテンツは現状バイナリのみ
		nWork = 0;
	} else {
		memcpy(&nWork, &pprjfileData->cOemPara[3810], 2);
		IPSSChgEndian16(&nWork);
	}
	pprgGlobal->setbcdbinflag( TYPE_CONTENTS, nWork );
}


/**
* $SWの値のBCDバイナリ変換を行う関数である。 \n
* *pNumの値を変換タイプにしたがって変換する。呼び出し前にpNumに変換元の値を代入しておくこと。 \n
* @param		void *pprg \n
*				I:PANEL_RUN_GLOBALへのポインタ \n
* @param		int nType \n
*				I:カテゴリ(0:画面  1:ポップアップ画面  2:PT動作制御  3:日付・時間  4:アラーム／イベント  5:マクロ  6:アドレスインデックス  7:データログ) \n
* @param		int nCnvType \n
*				I:変換タイプ(0:BCD->BIN  1:BIN->BCD) \n
* @param		void *pNum \n
*				I/O:変換元兼変換先 \n
* @return		int \n
*				1:成功 \n
*				0:エラー \n
* @see			NONE \n
* @note			Ver6.0 $SWのバイナリ対応により追加 \n
*/
int PNLCnvSWBcdBin(void *pprg, int nType, int nCnvType, void *pNum)
{
	int nBin;
	short sNum, *psNum;
	WORD wNum, *pwNum;
	short sReturn;
	int nRet = 1;
	PPANEL_RUN_GLOBAL pprgGlobal = (PPANEL_RUN_GLOBAL)pprg;

	// 2006.06.20	[NSV6266A]イビデン対応
	if(pprgGlobal->getsbswinit() == 1 || pprgGlobal->getNexTSPLCCheck() ){
		if(pprgGlobal->getchildrunwindow(0) != NULL){
			if(pprgGlobal->getchildrunwindow(0)->getcrntpage() != IDOL_PANEL_NO){
				/* [NSV7]現在ｼｽﾃﾑﾒﾆｭｰ中かどうかのﾁｪｯｸ */
				if ( PNLIsSystemMenu( pprgGlobal, -1 ) > 0 ){
					return 1;	/* ｼｽﾃﾑﾒﾆｭｰ内では常にBIN */
				}
			}
		}
	}else{
		/* [NSV7]現在ｼｽﾃﾑﾒﾆｭｰ中かどうかのﾁｪｯｸ */
		if ( PNLIsSystemMenu( pprgGlobal, -1 ) > 0 ){
			return 1;	/* ｼｽﾃﾑﾒﾆｭｰ内では常にBIN */
		}
	}

	if(pNum == NULL){		// 変換元がない場合
		return 0;			// 変換エラー
	}

	
	nBin = pprgGlobal->getbcdbinflag(nType);
	if(nBin == 0){			// BCD
		if(nCnvType == CNVTYPE_BCD2BIN){
			pwNum = (WORD *)pNum;
			sReturn = IPSSPNLConvBcd2BinShortForSW(*pwNum, &sNum);
			switch (sReturn) {
			case 0:			/* BCDとして変な値	*/
				sNum = -1;
				nRet = 0;
				break;
			case 1:			/* BCDとして正しい値	*/
			default:
				psNum = (short *)pNum;
				*psNum = sNum;
				break;
			}
		}else if(nCnvType == CNVTYPE_BIN2BCD){
			psNum = (short *)pNum;
			IPSSPNLConvBin2BcdShortForSW(*psNum, &wNum);
			*psNum = (short)wNum;
		}
	}

	return nRet;
}

/**
* $SWの値のBCDバイナリ変換を行う関数である。 \n
* *pNumの値を変換タイプにしたがって変換する。呼び出し前にpNumに変換元の値を代入しておくこと。 \n
* @param		void *pHandle \n
*				I:PANEL_USER_DLLへのポインタ \n
* @param		int nType \n
*				I:カテゴリ(0:画面  1:ポップアップ画面  2:PT動作制御  3:日付・時間  4:アラーム／イベント  5:マクロ  6:アドレスインデックス  7:データログ) \n
* @param		int nCnvType \n
*				I:変換タイプ(0:BCD->BIN  1:BIN->BCD) \n
* @param		void *pNum \n
*				I/O:変換元兼変換先 \n
* @return		int \n
*				1:成功 \n
*				0:エラー \n
* @see			NONE \n
* @note			Ver6.0 $SWのバイナリ対応により追加 \n
*/
int IPSSCnvSWBcdBin(void *pHandle, int nType, int nCnvType, void *pNum)
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL)pHandle;
	return PNLCnvSWBcdBin(pPnlData->getprgGlobal(), nType, nCnvType, pNum);
}


/**
* 間接指定の値のBCDバイナリ変換を行う関数である。 \n
* *pNumの値を変換タイプにしたがって変換する。呼び出し前にpNumに変換元の値を代入しておくこと。 \n
* @param		void *pprg \n
*				I:PANEL_RUN_GLOBALへのポインタ \n
* @param		int nType \n
*				I:カテゴリ(0:画面／ページ指定  1:ファイル行指定  2:アラームID番号  3:アラーム付属情報) \n
* @param		int nCnvType \n
*				I:変換タイプ(0:BCD->BIN  1:BIN->BCD) \n
* @param		void *pNum \n
*				I/O:変換元兼変換先 \n
* @return		int \n
*				1:成功 \n
*				0:エラー \n
* @see			NONE \n
* @note			NSV60:$SWのバイナリ対応により追加 \n
* @note			NSV70:ｼｽﾃﾑﾒﾆｭｰ内の範囲を変更\n
*/
int PNLCnvIndirectBcdBin(void *pprg, int nType, int nCnvType, void *pNum)
{
	int nBcd;
	short sNum, *psNum;
	WORD wNum, *pwNum;
	short sReturn;
	int nRet = 1;
	PPANEL_RUN_GLOBAL pprgGlobal = (PPANEL_RUN_GLOBAL)pprg;

	/* ﾎﾟｲﾝﾀﾁｪｯｸ */
	if( pprgGlobal == NULL ){ return 0; }
	if( pprgGlobal->getchildrunwindow(0) == NULL ){ return 0; } 

	// 2006.06.20	[NSV6266A]イビデン対応
	if(pprgGlobal->getsbswinit() == 1 || pprgGlobal->getNexTSPLCCheck() ){
		if(pprgGlobal->getchildrunwindow(0)->getcrntpage() != IDOL_PANEL_NO){
			/* [NSV7]現在ｼｽﾃﾑﾒﾆｭｰ中かどうかのﾁｪｯｸ */
			if ( PNLIsSystemMenu( pprgGlobal, -1 ) > 0 ){
				return 1;	/* ｼｽﾃﾑﾒﾆｭｰ内では常にBIN */
			}
		}
	}else{
		/* [NSV7]現在ｼｽﾃﾑﾒﾆｭｰ中かどうかのﾁｪｯｸ */
		if ( PNLIsSystemMenu( pprgGlobal, -1 ) > 0 ){
			return 1;	/* ｼｽﾃﾑﾒﾆｭｰ内では常にBIN */
		}
	}

	if(pNum == NULL){		// 変換元がない場合
		return 0;			// 変換エラー
	}

	nBcd = pprgGlobal->getbcdbinflag(nType);
	if(nBcd == 1){
		if(nCnvType == CNVTYPE_BCD2BIN){
			pwNum = (WORD *)pNum;
			sReturn = IPSSPNLConvBcd2BinShortForSW(*pwNum, &sNum);
			switch (sReturn) {
			case 0:			/* BCDとして変な値	*/
				sNum = -1;
				nRet = 0;
				break;
			case 1:			/* BCDとして正しい値	*/
			default:
				psNum = (short *)pNum;
				*psNum = sNum;
				break;
			}
		}else if(nCnvType == CNVTYPE_BIN2BCD){
			psNum = (short *)pNum;
			IPSSPNLConvBin2BcdShortForSW(*psNum, &wNum);
			*psNum = (short)wNum;
		}
	}

	return nRet;
}


/**
* 間接指定の値のBCDバイナリ変換を行う関数である。 \n
* *pNumの値を変換タイプにしたがって変換する。呼び出し前にpNumに変換元の値を代入しておくこと。 \n
* @param		void *pHandle \n
*				I:PANEL_USER_DLLへのポインタ \n
* @param		int nType \n
*				I:カテゴリ(0:画面／ページ指定  1:ファイル行指定  2:アラームID番号  3:アラーム付属情報) \n
* @param		int nCnvType \n
*				I:変換タイプ(0:BCD->BIN  1:BIN->BCD) \n
* @param		void *pNum \n
*				I/O:変換元兼変換先 \n
* @return		int \n
*				1:成功 \n
*				0:エラー \n
* @see			NONE \n
* @note			Ver6.0 $SWのバイナリ対応により追加 \n
*/
int IPSSCnvIndirectBcdBin(void *pHandle, int nType, int nCnvType, void *pNum)
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL)pHandle;
	return PNLCnvIndirectBcdBin(pPnlData->getprgGlobal(), nType, nCnvType, pNum);
}

int PNLCnvIndirectBcdBinLong(void *pprg, int nType, int nCnvType, void *pNum)
{
	int nBcd;
	long lNum, *plNum;
	DWORD dwNum, *pdwNum;
	short sReturn;
	int nRet = 1;
	PPANEL_RUN_GLOBAL pprgGlobal = (PPANEL_RUN_GLOBAL)pprg;

	if(pNum == NULL){		// 変換元がない場合
		return 0;			// 変換エラー
	}

#ifdef _LINUX
	nBcd = pprgGlobal->getbcdbinflag(nType);
#else
	nBcd = PNLGetBcdBinFlag(pprg, nType);
#endif
	if(nBcd == 1){
		if(nCnvType == CNVTYPE_BCD2BIN){
			pdwNum = (DWORD *)pNum;
			sReturn = IPSSPNLConvBcd2BinLongForSW(*pdwNum, &lNum);
			switch (sReturn) {
			case 0:			/* BCDとして変な値	*/
				lNum = -1;
				nRet = 0;
				break;
			case 1:			/* BCDとして正しい値	*/
			default:
				plNum = (long *)pNum;
				*plNum = lNum;
				break;
			}
		}else if(nCnvType == CNVTYPE_BIN2BCD){
			plNum = (long *)pNum;
			IPSSPNLConvBin2BcdLongForSW(*plNum, &dwNum);
			*plNum = (short)dwNum;
		}
	}

	return nRet;
}

int IPSSCnvIndirectBcdBinLong(void *pHandle, int nType, int nCnvType, void *pNum)
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL)pHandle;
	return PNLCnvIndirectBcdBinLong(pPnlData->getprgGlobal(), nType, nCnvType, pNum);
}
