// @(h) SetTime.cpp

/*
	時刻合わせ機能
*/
#ifdef _OS9000 //機能制限[植田]

#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "dir.h"
#undef DM_COPY					/* windef.hで定義されている */
#include <sg_codes.h>
#include <srvcb.h>	 
#include <partscomm.h>
#include "c200com.h"
#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA		*wincmn;

extern short DevTypeToChannel( unsigned short *uDevType, short nType, int nHostType = 0 );
extern short NetAddr2HostID( short sSNA, short sSA1, short sSA2 );
extern BOOL GetHostFromHostID( WORD wHostID, HOST *hData );

struct SETTIME_KEY_LIST {
	CHAR szSection[30];
	CHAR szKey[30];
	CHAR szDefault[30];
}settime_key[] = {

/* 0 */ { "SetTime", "SetTime",				"0" },
/* 1 */ { "SetTime", "TriggerFinsAddress",	"111.1.0" },
/* 2 */ { "SetTime", "TriggerHostType",		"1" },
/* 3 */ { "SetTime", "DataFormat",			"0" },

};

struct SETTIME_ADDRESSKEY_LIST {
	CHAR szSection[30];
	CHAR szKey1[30];
	CHAR szDefault1[30];
	CHAR szKey2[30];
	CHAR szDefault2[30];
}settime_address_key[] = {

/* 0 */ { "SetTime", "TriggerVariableType",		"30",	"TriggerVariableOffset",	"0B4C02" },
/* 1 */ { "SetTime", "YearVariableType",		"00",	"YearVariableOffset",		"0C6108" },
/* 2 */ { "SetTime", "MonthVariableType",		"00",	"MonthVariableOffset",		"0C6100" },
/* 3 */ { "SetTime", "DateVariableType",		"00",	"DateVariableOffset",		"0C6008" },
/* 4 */ { "SetTime", "HourVariableType",		"00",	"HourVariableOffset",		"0C6000" },
/* 5 */ { "SetTime", "MinVariableType",			"00",	"MinVariableOffset",		"0C5F08" },
/* 6 */ { "SetTime", "SecVariableType",			"00",	"SecVariableOffset",		"0C5F00" },

};	



//////////////////////////////////////////////////////////////////////////////
/**
 * System.iniファイルから時刻合わせ情報を読み出し、ラン共通情報に展開する \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal \n
 *						I : ラン共通情報 \n
 * @return	short \n
 *					1	: 正常終了 \n
 *					-1	: バグエラー \n
 * @see		ForOmronRunInitProcs \n
 * @note	2006.11.07 [NSV660C]イビデン対応 新規作成 \n
 */
short PNLGetConfigSetTime( PPANEL_RUN_GLOBAL pprgGlobal )
{
	PPANEL_SET_TIME pSetTime					= NULL;			/* 時刻合わせ情報		*/
	PANEL_USER_DLL	pudData;									/* ハンドル				*/
	POMRON_DEVICE	pOmron						= NULL;			/* アドレス情報			*/
	int				nLen						= 0;			/* 取得長				*/
	char			szBuf[SETTIME_BUFFER_SIZE]	= { 0 };		/* 取得用バッファ		*/
	WCHAR			szBufW[SETTIME_BUFFER_SIZE]	= { 0 };		/* 取得用バッファ		*/
	char			*pcPos						= NULL;			/* 検索用				*/
	unsigned int	sSNA						= 0;			/* ネットワークアドレス */
	unsigned int	sSA1						= 0;			/* ノードアドレス		*/
	unsigned int	sSA2						= 0;			/* ユニット番号			*/
	unsigned short	unBlockNo					= 0;			/* ブロック番号			*/
	unsigned short	unDevType					= 0;			/* エリア種別			*/
	unsigned short	unRelay						= 0;			/* リレー番号			*/
	unsigned long	ulAddress					= 0;			/* アドレス				*/
	WORD			wHostID						= 0;			/* ホストID				*/
	WORD			wTarget						= 0;			/* ターゲット			*/
	HOST 			host 						= { 0 };		/* ホスト情報			*/
	int 			i 							= 0;			/* カウンタ				*/

	/* 引数チェック */
	if( pprgGlobal == NULL ){
		return -1;
	}

	pSetTime = pprgGlobal->getSetTimeInfo();

	if( pSetTime == NULL ){
		return -1;
	}

	/* 時刻合わせ有無 */
	nLen = PNLGetPrivateProfileString( settime_key[SETTIME_KEY_USE].szSection,
				   					   settime_key[SETTIME_KEY_USE].szKey,
									   settime_key[SETTIME_KEY_USE].szDefault,
									   szBuf,
									   SETTIME_BUFFER_SIZE,
									   SYSTEM_INI_FILE );
	pSetTime->nUseSetTime = ( strcmp( szBuf, "0" ) == 0 ) ? 0 : 1;

	/* アドレス取得 */
	nLen = PNLGetPrivateProfileString( settime_key[SETTIME_KEY_NETADDRESS].szSection,
									   settime_key[SETTIME_KEY_NETADDRESS].szKey,
									   settime_key[SETTIME_KEY_NETADDRESS].szDefault,
									   szBuf,
									   SETTIME_BUFFER_SIZE,
									   SYSTEM_INI_FILE );

	/* ネットワーク、ノード、ユニット取得 */
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, szBuf,	-1, szBufW, sizeof( szBufW ) ); 	
	_stscanf3( szBufW, "%lu.%lu.%lu", &sSNA, &sSA1, &sSA2 );

	/* アドレスからホストを特定 */
	wHostID = NetAddr2HostID( ( short )sSNA, ( short )sSA1, ( short )sSA2 );

	/* ホストからターゲット取得 */
	if( wHostID != 0 ){
		GetHostFromHostID( wHostID, &host );
		wTarget = host.wTarget;
	}

	for( i = 0; i < SETTIME_ADDRESS_NUM; i++ ){
		/* 0xFF埋めにする(異常アドレスをセット) */
		memset( &pSetTime->addrSetTime[i], 0xFF, sizeof( pSetTime->addrSetTime[i] ) );

		/* アドレス種別 */
		nLen = PNLGetPrivateProfileString( settime_address_key[i].szSection,
										   settime_address_key[i].szKey1,
										   settime_address_key[i].szDefault1,
										   szBuf,
										   SETTIME_BUFFER_SIZE,
										   SYSTEM_INI_FILE );

		/* 取得に失敗した場合、次へ */
		if( strlen( szBuf ) == 0 ){
			continue;
		}

		unBlockNo	= 0;
		unDevType	= 0;
		unRelay		= 0;

		/* エリア種別取得 */
		unDevType	= strtol( szBuf, NULL, 16 );

		/* マルチベンダ考慮 */
		if( wTarget == 11 && ( unDevType >= 46 && unDevType <= 4140 ) ){
			unBlockNo = ( unDevType - 46 + 1 );
			unDevType = 0x18;

		}else if(wTarget == 11 && ( unDevType >= 41 && unDevType <= 45 ) ){
			DevTypeToChannel( &unDevType, SB_TYPE, wTarget );

		}else if( wTarget == 14 || wTarget == 15 || wTarget == 16 || wTarget == 17 ){
			unBlockNo = ( unDevType & 0xFF00) >> 8;
			unDevType = unDevType & 0xFF;
			DevTypeToChannel( &unDevType, SB_TYPE, wTarget );

		}else if( wTarget == 13 && ( unDevType >= 64 && unDevType <= 129)){
			unBlockNo = unDevType - 64;
			unDevType = 0x30;

		}else if( wTarget == 13 && unDevType < 64 ){
			DevTypeToChannel( &unDevType, SB_TYPE, 13 );

		}else{
			DevTypeToChannel( &unDevType, SB_TYPE, 0 );

		}
		
		/* オフセット */
		nLen = PNLGetPrivateProfileString( settime_address_key[i].szSection,
										   settime_address_key[i].szKey2,
										   settime_address_key[i].szDefault2,
										   szBuf,
										   SETTIME_BUFFER_SIZE,
										   SYSTEM_INI_FILE );
		/* 取得に失敗した場合、次へ */
		if( strlen( szBuf ) != 6 ){
			continue;
		}

		/* ビット部取得 */
		unRelay = strtol( &szBuf[4], NULL, 16 );
		if( i == SETTIME_ADDRESS_TRIGGER ){
			pSetTime->nLowHigh[i] = 0;	/* トリガアドレスでは未使用 */
		}else{
			pSetTime->nLowHigh[i] = ( unRelay == 0 ) ? SETTIME_LOW_BYTE : SETTIME_HIGH_BYTE;
			unRelay = 0;
		}
		
		/* アドレス部取得 */
		szBuf[4] = 0;
		ulAddress = strtol( szBuf, NULL, 16 );

		/* ADDRESS_NUMに変換 */
		pudData.setprgGlobal( pprgGlobal );
		PNLLDStructFromLDPara2( &pudData, wHostID, wTarget, unBlockNo, unDevType, ulAddress, unRelay, &pSetTime->addrSetTime[i] );
		
		if( i == SETTIME_ADDRESS_TRIGGER ){
			pOmron = ( POMRON_DEVICE )&pSetTime->addrSetTime[i].data.localdevDev;
			pOmron->bBit = 1;
		}
	}

	/* データ形式取得 */
	nLen = PNLGetPrivateProfileString( settime_key[SETTIME_KEY_DATAFORMAT].szSection,
									   settime_key[SETTIME_KEY_DATAFORMAT].szKey,
									   settime_key[SETTIME_KEY_DATAFORMAT].szDefault,
									   szBuf,
									   SETTIME_BUFFER_SIZE,
									   SYSTEM_INI_FILE );

	pSetTime->nBcdBin = ( strcmp( szBuf, "0" ) == 0 ) ? 0 : 1;		
	
	return 1;

}

//////////////////////////////////////////////////////////////////////////////
/**
 * 時刻合わせで使用するアドレスのモニタ情報変換を行う \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal \n
 *						I : ラン共通情報 \n
 * @param	PPANEL_RUN_WINDOW pprwGlobal \n
 *						I : 画面情報 \n
 * @param	short nDataValid \n
 *						I : データ有効／無効 \n
 *							0 : 無効 \n
 *							1 : 有効 \n
 * @return	short \n
 *					1	: 正常終了 \n
 *					-1	: バグエラー \n
 * @see		PNLSetDataAllPageDefault, PNLRecalcLocalDev \n
 * @note	2006.11.07 [NSV660C]イビデン対応 新規作成 \n
 */
short PNLSetDefaultSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid )
{
	PPANEL_SET_TIME pSetTime	= NULL;				/* 時刻合わせ情報		*/
	int 			i 			= 0;				/* カウンタ				*/

	/* 引数チェック */
	if( ( pprgGlobal == NULL ) ||
		( pprwGlobal == NULL ) ){
		return -1;
	}

	/* 時刻合わせ情報取得 */
	pSetTime = pprgGlobal->getSetTimeInfo();
	if( pSetTime == NULL ){
		return -1;
	}

	/* 時刻合わせ有り */
	if( pSetTime->nUseSetTime ){
		/* モニタ情報に変換 */
		for( i = 0; i < SETTIME_ADDRESS_NUM; i++ ){
			PNLAdrCopy2NumDefault( &pSetTime->numrSetTime[i], &pSetTime->addrSetTime[i], pprwGlobal->getlocaldevnum(), nDataValid );
		}
	}

	return 1;

}

//////////////////////////////////////////////////////////////////////////////
/**
 * 時刻合わせで使用するアドレスのモニタ登録を行う \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal \n
 *						I : ラン共通情報 \n
  * @return	short \n
 *					1	: 正常終了 \n
 *					-1	: バグエラー \n
 * @see		PNLSetLocalDeviceAll \n
 * @note	2006.11.07 [NSV660C]イビデン対応 新規作成 \n
 */
short PNLSetDeviceSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal )
{
	PPANEL_SET_TIME pSetTime	= NULL;				/* 時刻合わせ情報		*/
	int 			i 			= 0;				/* カウンタ				*/
	int 			nCM 		= 0;				/* CM番号（NS未使用）	*/

	/* 引数チェック */
	if( ( pprgGlobal == NULL )	||
		( pprwGlobal == NULL )	||
		( pulCount == NULL )	||
		( pulSize == NULL )		||
		( prmVal == NULL )		||
		( pemhLocal == NULL)	){
		return -1;
	}

	/* 時刻合わせ情報取得 */
	pSetTime = pprgGlobal->getSetTimeInfo();
	if( pSetTime == NULL ){
		return -1;
	}

	/* 時刻合わせ有り */
	if( pSetTime->nUseSetTime ){
		/* モニタ登録 */
		for( i = 0; i < SETTIME_ADDRESS_NUM; i++ ){
			PNLAdr2Local( &pSetTime->numrSetTime[i].wLocalNum, &pSetTime->addrSetTime[i], nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, ERROR_DATATYPE );
		}
	}

	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * 時刻合わせで使用するアドレスのモニタ値の取得を行う \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal\n
 *						I : ラン共通情報 \n
 * @param	PPANEL_RUN_WINDOW pprwGlobal \n
 *						I : 画面情報 \n
 * @return	short \n
 *					1	: 正常終了 \n
 *					-1	: バグエラー \n
 * @see		PNLSetDataAllProj, PNLSetDataAllPage \n
 * @note	2006.11.07 [NSV660C]イビデン対応 新規作成 \n
 */
short PNLSetDataSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal )
{
	PPANEL_SET_TIME pSetTime	= NULL;				/* 時刻合わせ情報		*/
	BOOL			bSetTime	= FALSE;			/* 時刻合わせ実施有無	*/
	WORD 			wBefore 	= 0;				/* モニタ更新前の値		*/
	WORD 			wAfter 		= 0;				/* モニタ更新前の値		*/
	short			nValid		= 0;				/*		*/
	short			sRet		= 0;				/* モニタ値変更有無		*/	
	int 			i 			= 0;				/* カウンタ				*/
	
	/* 引数チェック */
	if( ( pprgGlobal == NULL ) ||
		( pprwGlobal == NULL ) ){
		return -1;
	}

	/* 時刻合わせ情報取得 */
	pSetTime = pprgGlobal->getSetTimeInfo();
	if( pSetTime == NULL ){
		return -1;
	}

	/* 時刻合わせ有り */
	if( pSetTime->nUseSetTime ){
		/* モニタ登録 */
		for( i = 0; i < SETTIME_ADDRESS_NUM; i++ ){
			/* トリガアドレス */
			if( i == SETTIME_ADDRESS_TRIGGER ){
				/* 有効／無効を確認(画面切換直後は無効になっているため、その時は実施しない) */
				nValid = pSetTime->numrSetTime[i].nValid;

				/* モニタ更新前の値を取得 */
				PNLIsNumrData( &pSetTime->numrSetTime[i], &wBefore );

				/* モニタ更新 */
				sRet = PNLSetNumData( &pSetTime->addrSetTime[i], &pSetTime->numrSetTime[i], pprwGlobal, TYPE_NON );

				/* モニタ更新後の値を取得 */				
				PNLIsNumrData( &pSetTime->numrSetTime[i], &wAfter );

				/* 値の更新有り＆0→1への立ち上がり変化なら時刻合わせを実施する */
				if( ( nValid == 1 ) && ( sRet == 1 ) && ( wBefore == 0 ) && ( wAfter == 1 ) ){
					bSetTime = TRUE;
				}
			/* 日付・時間アドレス */
			}else{
				PNLSetNumData( &pSetTime->addrSetTime[i], &pSetTime->numrSetTime[i], pprwGlobal, TYPE_NON );
			}
		}

		/* 時刻合わせ実施 */
		if( bSetTime ){
			PNLSetTime( pprgGlobal );
		}
	}

	return 1;

}

//////////////////////////////////////////////////////////////////////////////
/**
 * 時刻合わせを行う \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal\n
 *						I : ラン共通情報 \n
 * @see		PNLSetDataSetTime \n
 * @note	2006.11.07 [NSV660C]イビデン対応 新規作成 \n
 */
short PNLSetTime( PPANEL_RUN_GLOBAL pprgGlobal )
{
	PPANEL_SET_TIME pSetTime					= NULL;			/* 時刻合わせ情報		*/
	SYSTEMTIME		dt							= { 0 };		/* 日付・時間			*/
	WORD			wData[SETTIME_ADDRESS_NUM]	= { 0 };		/* 値格納用				*/
	WORD			wBuf						= 0;			/* 値格納用				*/
	BOOL 			bRet 						= FALSE;		/* 処理結果格納			*/
	int				nRet						= 0;			/* BCD/BIN変換結果格納  */
	int				i							= 0;			/* カウンタ				*/

	/* 引数チェック */
	if( pprgGlobal == NULL ){
		return -1;
	}

	/* 時刻合わせ情報取得 */
	pSetTime = pprgGlobal->getSetTimeInfo();
	if( pSetTime == NULL ){
		return -1;
	}

	for( i = SETTIME_ADDRESS_YEAR; i < SETTIME_ADDRESS_NUM; i++ ){
		/* 値取得 */
		PNLIsNumrData( &pSetTime->numrSetTime[i], &wBuf );
		/* LOW/HIGH考慮して値取り出し */
		wData[i] = ( pSetTime->nLowHigh[i] == SETTIME_LOW_BYTE ) ? wBuf & 0x00FF : ( wBuf >> 8 ) & 0x00FF;
		/* BCD/BIN変換 */
		nRet = PNLCnvSWBcdBin( pprgGlobal, TYPE_SETTIME, CNVTYPE_BCD2BIN, &wData[i] );
		if( nRet == 0 ){
			return -1;
		}		
	}
	
	/* 日付・時間セット */
	dt.wYear	= wData[SETTIME_ADDRESS_YEAR];
	dt.wMonth	= wData[SETTIME_ADDRESS_MONTH];
	dt.wDay		= wData[SETTIME_ADDRESS_DATE];
	dt.wHour	= wData[SETTIME_ADDRESS_HOUR];
	dt.wMinute	= wData[SETTIME_ADDRESS_MINUTE];
	dt.wSecond	= wData[SETTIME_ADDRESS_SEC];

	/* 範囲チェック */
	if( dt.wYear < 0 || dt.wYear > 99 ){
		return -1;
	}
	if( dt.wMonth < 1 || dt.wMonth > 12 ){
		return -1;
	}
	if( dt.wDay < 1 || dt.wDay > 31 ){
		return -1;
	}
	if( dt.wHour < 0 || dt.wHour > 23 ){
		return -1;
	}
	if( dt.wMinute < 0 || dt.wMinute > 59 ){
		return -1;
	}
	if( dt.wSecond < 0 || dt.wSecond > 59 ){
		return -1;
	}

	/* 時刻セット */
	dt.wYear += 2000;
	bRet = SetLocalTime( &dt );
	if( bRet == FALSE ){
		return -1;
	}

	/* 時間変更時はスクリーンセーバ時刻を更新する */
	time( wincmn->getpStartTime() );

	/* ﾛｸﾞｱｳﾄ監視用開始時刻再セット */
	pprgGlobal->SettsLogoutLastTime();

	return 1;
}

#endif
