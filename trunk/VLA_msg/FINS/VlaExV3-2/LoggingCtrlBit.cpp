/// LogｇingCtrlBit.cpp
/// ロギング制御ビット用定義（NSV820　日圧向け対応）


/* XXX */
#undef MAX_PATH
#include "runv3commoninclude.h"
#include "OS2.h"
//#include <stdlib.h>
//#include <stdio.h>
//#include <string.h>
//#include <ctype.h>
//#include <io.h>
#include <WinToOs9.h>
#include "VLC_WIN.h"
#include "C200com.h"
//#include <run.h>
//#include <ipssrun.h>
#include "pnltrend.h"
#include "TagUtl.h"
#include "LoggingCtrlBit.h"


int HexUnDump(LPSTR lpszDump, void* pData, int nLength);


#ifdef _LINUX
struct LOGGERFILE_CTRLBIT_ADR_KEY_LIST {
	CHAR*	szSection;
	CHAR*	szKey;
	CHAR*	szDefault;
} LoggerFileCtrBit_key[] = {
	/* 0 */ { "DataLogger", "SaveFunc", "0" },
	/* 1 */ { "DataLogger", "LogSave", "" },
	/* 2 */ { "DataLogger", "LogInit", "" },
	/* 3 */	{ "DataLogger", "LogStatus", ""},
};
#else
struct LOGGERFILE_CTRLBIT_ADR_KEY_LIST {
	TCHAR*	szSection;
	TCHAR*	szKey;
	TCHAR*	szDefault;
} LoggerFileCtrBit_key[] = {
	/* 0 */ { _T("DataLogger"), _T("SaveFunc"), _T("0") },
	/* 1 */ { _T("DataLogger"), _T("LogSave"), _T("") },
	/* 2 */ { _T("DataLogger"),	_T("LogInit"), _T("") },
	/* 3 */	{ _T("DataLogger"), _T("LogStatus"), _T("")},
};
#endif

enum {
	DATALOGGERFILE_CTRL_BIT_SAVE = 0,
	DATALOGGERFILE_CTRL_BIT_INIT,
	DATALOGGERFILE_CTRL_BIT_FINISH,
	DATALOGGERFILE_CTRL_BIT_MAX
};

/**
* PNLGetLoggingCtrlBitConfig() \n
* 保存モードおよびデータロガーファイル制御用ビットのアドレス情報を
* sistem.iniファイルから読み出す。\n
*
* @param PPANEL_RUN_GLOBAL pprgGloba \n
* 			I: ラン共通情報
* @return short 0	: 正常終了, -1	: 異常終了
*/
short PNLGetLoggingCtrlBitConfig(PPANEL_RUN_GLOBAL pprgGloba)
{
#ifdef _LINUX
	int		nLen = 0;					// 取得長
	char	szBuf[256]	= { 0 };		// 取得用バッファ
	BYTE	szDumpData[12]	= { 0 };	// アドレスDUMPデータ取得用
	bool	bDataLogSave;

	// 保存モードを取得する
	PNLGetPrivateProfileString(LoggerFileCtrBit_key[0].szSection, LoggerFileCtrBit_key[0].szKey,
		LoggerFileCtrBit_key[0].szDefault, szBuf, sizeof(szBuf), SYSTEM_INI_FILE );

	bDataLogSave = (szBuf[0] == '1');
	pprgGloba->setDataLoggerFileSaveMode(bDataLogSave);


	if (bDataLogSave) {
		// 保存モードを保存する
		for (int i = 0; i < 3; i++) {
			nLen = PNLGetPrivateProfileString(LoggerFileCtrBit_key[i+1].szSection,
				LoggerFileCtrBit_key[i+1].szKey,
				LoggerFileCtrBit_key[i+1].szDefault, szBuf, sizeof(szBuf), SYSTEM_INI_FILE );
			/// 指定されていない場合、初期化し次確認する
			if( strlen(szBuf)  == 0 ) {
				memset(pprgGloba->getDataLoggerFileCtrlBitAddr(i),0,sizeof(ADDRESS_NUM));
				continue;
			}
			if (strlen(szBuf) != (SZ_ADDRESS_NUM * 2)) {
				return -1;
			}
			/// 通信アドレスダンプデータをアドレス構造体に変換する
			int nReadByteCount = HexUnDump(szBuf, szDumpData, SZ_ADDRESS_NUM);
			if (nReadByteCount != SZ_ADDRESS_NUM) {
				return -1;
			}
#ifdef SH_4
			cpy_ADDRESS_NUM(pprgGloba->getDataLoggerFileCtrlBitAddr(i),
				(void *)&szDumpData[0]);
#else // #ifdef SH_4
			memcpy(pprgGloba->getDataLoggerFileCtrlBitAddr(i),
				szDumpData, sizeof(ADDRESS_NUM));
#endif /* SH_4 */
#ifdef CPU_BIGEND
			IPSSChgEndianAdr(pprgGloba->getDataLoggerFileCtrlBitAddr(i));
#endif /* CPU_BIGEND */
		}
	}
#else  // #ifdef _LINUX
	int		nLen = 0;					// 取得長
	TCHAR	szBuf[26] = { 0 };
	BYTE	szDumpData[12] = { 0 };		// アドレスDUMPデータ取得用
	TCHAR	SaveMode[2] = { 0 };
	TCHAR	szFilePath[_MAX_PATH+1] = { 0 };
	bool	bDataLogSave;

	_stprintf(szFilePath, _T("%s\\System.ini"), pprgGlobal->getprojectdatapath());
	GetPrivateProfileString(LoggerFileCtrBit_key[0].szSection, LoggerFileCtrBit_key[0].szKey,
		LoggerFileCtrBit_key[0].szDefault, SaveMode, 2, szFilePath);
	RemoveExtraR(SaveMode);		//[NSV3 Porting]: to remove extra '\r' from buffer

	bDataLogSave = SaveMode[0] == '1';
	pprgGloba->setDataLoggerFileSaveMode(bDataLogSave);

	if (bDataLogSave) {
		// 保存モードを保存する
		for (int i = 0; i < 3; i++) {
			nLen = GetPrivateProfileString(LoggerFileCtrBit_key[i+1].szSection,
				LoggerFileCtrBit_key[i+1].szKey,
				LoggerFileCtrBit_key[i+1].szDefault, szBuf, sizeof(szBuf), szFilePath);
			RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
			if (nLen != SZ_ADDRESS_NUM * 2) {
				return -1;
			}
			/// 通信アドレスダンプデータをアドレス構造体に変換する
			int nReadByteCount = HexUnDump(szBuf, szDumpData, SZ_ADDRESS_NUM);
			if (nReadByteCount != SZ_ADDRESS_NUM) {
				return -1;
			}
#ifdef SH_4
			cpy_ADDRESS_NUM(pprgGloba->getDataLoggerFileCtrlBitAddr(i),
				(void *)&szDumpData[0]);
#else // #ifdef SH_4
			memcpy(pprgGloba->getDataLoggerFileCtrlBitAddr(i),
				szDumpData, sizeof(ADDRESS_NUM));
#endif /* SH_4 */
#ifdef CPU_BIGEND
			IPSSChgEndianAdr(pprgGloba->getDataLoggerFileCtrlBitAddr(i));
#endif /* CPU_BIGEND */
		}
	}

#endif // _LINUX
	return 0;
}

/**
* PNLSetDefaultDataLoggerFileCtrlBit() \n
* 制御用ビットのアドレス情報をモニタ登録する。\n
*
* @param PPANEL_RUN_GLOBAL pprgGloba \n
* 			I: ラン共通情報
* @param PPANEL_RUN_WINDOW pprwGlobal \n
* 			I: Window共通情報
* @param short nDataValid \n
* 			I: データ有効/無効:0:無効(初回登録時),1:有効(再登録時)
* @return short 0	: 正常終了, -1	: 異常終了
*/
short PNLSetDefaultDataLoggerFileCtrlBit(PPANEL_RUN_GLOBAL pprgGlobal,
										 PPANEL_RUN_WINDOW pprwGlobal,
										 short nDataValid)
{

	if (pprgGlobal->getDataLoggerFileSaveMode()) {
		for (int i = 0; i < 3; i++) {
			PNLAdrCopy2NumDefault(pprgGlobal->getDataLoggerFileCtrlBitNumr(i),
				pprgGlobal->getDataLoggerFileCtrlBitAddr(i),
				pprwGlobal->getlocaldevnum(), nDataValid );
		}
	}
	return 1;
}

/**
* PNLSetDeviceDataLoggerFileCtrlBit() \n
* 制御用ビットのアドレス情報をモニタ登録情報に変換する。\n
*
* @param PPANEL_RUN_GLOBAL pprgGloba \n
* 			I: ラン共通情報
* @param PPANEL_RUN_WINDOW pprwGlobal \n
* 			I: Window共通情報
* @param ULONG* pulCount \n
* 			I: モニタ登録個数
* @param ULONG* pulSize \n
* 			I: モニタ値受信サイズ
* @param PRECV_MON prmVal \n
* 			I: 受信データ情報を返すポインタ領域(×6500個)
* @param PENT_MON_HOST pemhLocal\n
* 			I: モニタ登録情報を返すポインタ領域(×6500個)
* @return short 1	: 正常終了, -1	: 異常終了
*/
short PNLSetDeviceDataLoggerFileCtrlBit(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, ULONG* pulCount,
										ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal )
{
	if (pprgGlobal->getDataLoggerFileSaveMode()) {
		for (int i = 0; i < 3; i++) {
			PNLAdr2Local(&pprgGlobal->getDataLoggerFileCtrlBitNumr(i)->wLocalNum,
				pprgGlobal->getDataLoggerFileCtrlBitAddr(i),
				0, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_BOOL );
		}
	}
	return 1;
}

/**
* PNLGetDataLoggerFileCtrlBit() \n
* 制御用ビットのモニタ結果からデータロガー制御の実行処理を取得する。\n
*
* @param PPANEL_RUN_GLOBAL pprgGloba \n
* 			I: ラン共通情報
* @return short 0	:保存、初期化処理実行無し
*				1	: 保存処理実行
*				2	:初期化処理実行
*				-1	: 異常終了
* @see PNLCheckDataLoggerFileCtrlBit()
*/
short PNLGetDataLoggerFileCtrlBit(PPANEL_RUN_GLOBAL pprgGlobal)
{
	short ReturnValue = 0;
	short nSaveCtrlBitValid,IniCtrlBitValid;
	bool SaveCtrlBit;
	bool IniCtrlBit;
	PPANEL_RUN_WINDOW pprwGlobal = pprgGlobal->getrunwindow();

	// 新規保存モードの場合
	if (pprgGlobal->getDataLoggerFileSaveMode()) {

		// 各ビットのモニタ値有効／無効フラグ取得しておく
		nSaveCtrlBitValid = pprgGlobal->getDataLoggerFileCtrlBitNumr(0)->nValid;
		IniCtrlBitValid = pprgGlobal->getDataLoggerFileCtrlBitNumr(1)->nValid;

		// 保存ビットのモニタ値を更新する
		SaveCtrlBit = PNLSetNumData( pprgGlobal->getDataLoggerFileCtrlBitAddr(0), pprgGlobal->getDataLoggerFileCtrlBitNumr(0),
			pprwGlobal, TYPE_NON );

		// 保存ビットのモニタ値を変化するかどうか確認する
		SaveCtrlBit = SaveCtrlBit && IPSSIsCtrlFlag(pprgGlobal->getDataLoggerFileCtrlBitNumr(0), 0);

		// 初期化ビットのモニタ値を更新する
		IniCtrlBit = PNLSetNumData( pprgGlobal->getDataLoggerFileCtrlBitAddr(1), pprgGlobal->getDataLoggerFileCtrlBitNumr(1),
			pprwGlobal, TYPE_NON );
		// 初期化ビットのモニタ値を変化するかどうか確認する
		IniCtrlBit = IniCtrlBit && IPSSIsCtrlFlag(pprgGlobal->getDataLoggerFileCtrlBitNumr(1), 0);


		// 終了確認ビットのモニタ値を更新する
		PNLSetNumData( pprgGlobal->getDataLoggerFileCtrlBitAddr(2), pprgGlobal->getDataLoggerFileCtrlBitNumr(2),
			pprwGlobal, TYPE_NON );

		// 保存ビットOFF→ON
		// ※各ビットのモニタ値が無効の場合は、処理しない（画面切替初回は、値変化を取らない）
		if ( nSaveCtrlBitValid && SaveCtrlBit) {
			ReturnValue = 1;
		}else if ( IniCtrlBitValid && IniCtrlBit){
			// 初期化ビットOFF→ON
			ReturnValue = 2;
		}
	}
	return ReturnValue;
}

/**
* PNLCheckDataLoggerFileCtrlBit() \n
* 制御用ビットのモニタ結果からOFF→ONの変化を確認し、立ち上がり検知で
* 保存または初期化を実行する。\n
*
* @param PPANEL_RUN_GLOBAL pprgGloba \n
* 			I: ラン共通情報
* @return short 1	: 正常終了, -1	: 異常終了
* @todo 1．2008/12/10 初期化時は、終了ビットONしないように仕様変更する
*/
short PNLCheckDataLoggerFileCtrlBit(PANEL_USER_DLL* pudData)
{
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = pudData->getprwGlobal();
	// 制御ビット状態を取得する
	short sRet = PNLGetDataLoggerFileCtrlBit(pprgGlobal);

	if (sRet == 1) {	// 保存実行
		/// アラーム履歴保存処理実行
		IPSSSaveDataLog( (void *)pudData, -1 );

		/// デーアログ保存（全グループ保存）処理実行
		/// 保存時のエラーは、関数内で実施済み
		IPSSAccessTrendData( (void *)pudData, 4, -1 );

		// 保存終了通知ビットONに設定する
		PNLWriteAddress(pprwGlobal, pprgGlobal->getDataLoggerFileCtrlBitAddr(DATALOGGERFILE_CTRL_BIT_FINISH),
				1, pprgGlobal->getDataLoggerFileCtrlBitNumr(DATALOGGERFILE_CTRL_BIT_FINISH)->wLocalNum);

		// 保存ビットは、システムが自動OFFに設定する
		PNLWriteAddress(pprwGlobal, pprgGlobal->getDataLoggerFileCtrlBitAddr(DATALOGGERFILE_CTRL_BIT_SAVE),
				0, pprgGlobal->getDataLoggerFileCtrlBitNumr(DATALOGGERFILE_CTRL_BIT_SAVE)->wLocalNum);


	}else if (sRet == 2) {	// 初期化実行

		/// アラーム／イベント履歴初期化処理実行
		IPSSClearLog( (void *)pudData, 9 );	// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除済みﾃﾞｰﾀｸﾘｱ+発生中は発生回数を初期化

		/// データログ初期化（１００グループ分初期化する）処理実行
		for( int nGroup=0 ; nGroup<DLOG_GROUP_MAX ; nGroup++ ){
			IPSSAccessTrendData( (void *)pudData, 1, nGroup );
		}

		// 初期化ビットは、システムが自動OFFに設定する
		PNLWriteAddress(pprwGlobal, pprgGlobal->getDataLoggerFileCtrlBitAddr(DATALOGGERFILE_CTRL_BIT_INIT),
				0, pprgGlobal->getDataLoggerFileCtrlBitNumr(DATALOGGERFILE_CTRL_BIT_INIT)->wLocalNum);

		/// クリアは、エラーみないものとする（エラーが返らないため）
	}

	return 1;
}
