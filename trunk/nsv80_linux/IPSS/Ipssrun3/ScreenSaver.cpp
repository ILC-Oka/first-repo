// @(h) ScreenSaver.cpp

/*
	スクリーンセーバ機能
*/


#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"
//#include "dir.h"
#undef DM_COPY					/* windef.hで定義されている */
//#include <sg_codes.h>
//#include <srvcb.h>
//#include <ctype.h>
//#include "unix\stat.h"

#include "C200com.h"
#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// ==========================================================================
//	外部変数宣言
// ==========================================================================
extern COMMON_DATA		*wincmn;

// ==========================================================================
//	変数宣言
// ==========================================================================
struct SCREEN_SAVER_KEY_LIST {
	CHAR szSection[30];
	CHAR szKey[30];
	CHAR szDefault[30];
}ScreenSaver_key[] = {

/* 0 */ { "ScreenSaver", "Indirect",		"False" },						/* 間接指定なし */
/* 1 */ { "ScreenSaver", "FinsAddress",		"0.0.0" },						/* アドレス */
/* 2 */ { "ScreenSaver", "PtBIN",			"0" },							/* BCD */
/* 3 */ { "ScreenSaver", "AddrDump",		"0C0040000000000000000000" },	/* Default $W0 */

};

// ==========================================================================
//	関数宣言
// ==========================================================================
extern short DevTypeToChannel( unsigned short *uDevType, short nType, int nHostType = 0 );
extern short NetAddr2HostID( short sSNA, short sSA1, short sSA2 );
extern BOOL GetHostFromHostID( WORD wHostID, HOST *hData );

//////////////////////////////////////////////////////////////////////////////
/**
 * @brief 16進ダンプ文字列をバイナリデータとして読み込む
 * @param LPSTR lpszDump	 [i] 16進ダンプ文字列
 * @param void* pData      [o] 読込先のポインタ
 * @param int nLength      [i] pDataのバイト数
 * @return int 読み込んだバイト数を返す
*/
int HexUnDump( LPSTR lpszDump, void* pData, int nLength )
{
	BYTE* 	pByte 	= (BYTE*)pData;
	int 	nPos 	= 0;
	char 	ch1[3] 	= "";
	char 	ch2[3] 	= "" ;
	BYTE	nValue1 = 0;
	BYTE	nValue2 = 0;

    //2文字ごとに処理するループ
    const char* pCh = lpszDump;
    while ( *pCh != '\0' && *(pCh+1) != '\0' && nPos < nLength )
    {
		memcpy( ch1, pCh, 1 );		ch1[1]='\0';
		memcpy( ch2, (pCh+1), 1 );	ch2[1]='\0';
        BYTE nValue1 = strtol( ch1, NULL, 16 );
        BYTE nValue2 = strtol( ch2, NULL, 16 );

        pByte[nPos] = (nValue1<<4) + nValue2;
        nPos++;

        pCh += 2;
    }

    //UnDumpしたBYTE数を返す
    return nPos;
}


//////////////////////////////////////////////////////////////////////////////
/**
 * System.iniファイルからスクリーンセーバ間接指定情報を読み出し、ラン共通情報に展開する \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal \n
 *						I : ラン共通情報 \n
 * @return	short \n
 *					1	: 正常終了(間接指定情報取得) \n
 *					0	: 正常終了(間接指定なし) \n
 *					-1	: システムエラー \n
 * @see		ForOmronRunInitProcs \n
 * @note	
 */
short PNLGetScreenSaverTimeConfig( PPANEL_RUN_GLOBAL pprgGlobal )
{
	PPANEL_SCREENSAVER_INFO pScreenSaverInfo	= NULL;		/* スクリーンサーバ情報	*/
	int				nLen						= 0;			/* 取得長				*/
	char			szBuf[SCREENSVAER_BUFFER_SIZE]	= { 0 };	/* 取得用バッファ		*/
	ADDRESS_NUM		addressNum						= { 0 };	/* アドレスNUM構造体	*/
	BYTE			szDumpData[12]					= {0};		/* アドレスDUMPデータ取得用 */
	
	/* 引数チェック */
	if( pprgGlobal == NULL ){
		return -1;
	}

	pScreenSaverInfo = pprgGlobal->getScreenSaverInfo();

	if( pScreenSaverInfo == NULL ){
		return -1;
	}

	memset(pScreenSaverInfo, 0, sizeof(PANEL_SCREENSAVER_INFO) );

	/* スクリーンセーバ間接指定有無 */
	nLen = PNLGetPrivateProfileString( ScreenSaver_key[SCREENSAVER_INDIRECT_KEY].szSection,
				   					   ScreenSaver_key[SCREENSAVER_INDIRECT_KEY].szKey,
									   ScreenSaver_key[SCREENSAVER_INDIRECT_KEY].szDefault,
									   szBuf,
									   SCREENSVAER_BUFFER_SIZE,
									   SYSTEM_INI_FILE );
	if( nLen > 0 ) {
		pScreenSaverInfo->bIndirect = ( strcmp( szBuf, "False" ) == 0 ) ? 0 : 1;
	}

	if( !pScreenSaverInfo->bIndirect ) {
		/// 間接指定なしなら、これ以降処理必要ないためリターンする
		return 1;
	}
	 
	/* アドレス取得 */
	nLen = PNLGetPrivateProfileString( ScreenSaver_key[SCREENSAVER_ADDRDUMP_KEY].szSection,
									   ScreenSaver_key[SCREENSAVER_ADDRDUMP_KEY].szKey,
									   ScreenSaver_key[SCREENSAVER_ADDRDUMP_KEY].szDefault,
									   szBuf,
									   SCREENSVAER_BUFFER_SIZE,
									   SYSTEM_INI_FILE );
	if( nLen > 0 ) {
	    int nReadByteCount = HexUnDump( szBuf, szDumpData, SZ_ADDRESS_NUM );
	    if ( nReadByteCount != SZ_ADDRESS_NUM ) {
			/// 間接指定なしとする
			pScreenSaverInfo->bIndirect = 0;
	    }
	}

#ifdef SH_4
	cpy_ADDRESS_NUM( &pScreenSaverInfo->AddrScreenSaver, (void *)&szDumpData[0] );
#else
	memcpy( &pScreenSaverInfo->AddrScreenSaver, szDumpData, sizeof(ADDRESS_NUM));
#endif /* SH_4 */
#ifdef CPU_BIGEND
	IPSSChgEndianAdr( &pScreenSaverInfo->AddrScreenSaver );
#endif /* CPU_BIGEND */
#ifdef _DEBUG
printf("PNLGetScreenSaverTimeConfig IPSSChgEndianAdr AddrScreenSaver[\n");
BYTE *pb = (BYTE*)&pScreenSaverInfo->AddrScreenSaver ;
for(int i=0;i<sizeof(ADDRESS_NUM);i++) printf("0x%02X ",pb[i]);
printf("\n");
#endif
	/* データ形式取得 */
	nLen = PNLGetPrivateProfileString( ScreenSaver_key[SCREENSAVER_PTBIN_KEY].szSection,
									   ScreenSaver_key[SCREENSAVER_PTBIN_KEY].szKey,
									   ScreenSaver_key[SCREENSAVER_PTBIN_KEY].szDefault,
									   szBuf,
									   SCREENSVAER_BUFFER_SIZE,
									   SYSTEM_INI_FILE );
	if( nLen > 0 ) {
		pScreenSaverInfo->nBcdBin = ( strcmp( szBuf, "0" ) == 0 ) ? 0 : 1;
	}

	/// 間接指定ありの場合、スクリーンセーバ起動=0(なし)にしておく
	if(	wincmn->getfScreenSaverType() && pScreenSaverInfo->bIndirect ) {
		wincmn->setfScreenSaver( STATE_SCREENSAVER_NONE );
	}

	return 1;

}

//////////////////////////////////////////////////////////////////////////////
/**
 * スクリーンセーバ間接指定時使用するアドレスのモニタ情報変換を行う \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal \n
 *						I : ラン共通情報 \n
 * @param	PPANEL_RUN_WINDOW pprwGlobal \n
 *						I : Window共通情報 \n
 * @param	short nDataValid \n
 *						I : データ有効／無効 \n
 *							0 : 無効(初回登録時) \n
 *							1 : 有効(再登録時) \n
 * @return	short \n
 *					1	: 正常終了 \n
 *					-1	: システムエラー \n
 * @see		PNLSetDataAllPageDefault, PNLRecalcLocalDev \n
 * @note	
 */
short PNLSetDefaultScreenSaverTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid )
{
	PPANEL_SCREENSAVER_INFO pScreenSaverInfo	= NULL;		/* スクリーンサーバ情報	*/

	/* 引数チェック */
	if( ( pprgGlobal == NULL ) ||
		( pprwGlobal == NULL ) ){
		return -1;
	}

	/* スクリーンセーバ情報取得 */
	pScreenSaverInfo = pprgGlobal->getScreenSaverInfo();
	if( pScreenSaverInfo == NULL ){
		return -1;
	}

	/* スクリーンセーバ間接指定有り */
	if( wincmn->getfScreenSaverType() && pScreenSaverInfo->bIndirect ){
		/* モニタ情報に変換 */
		PNLAdrCopy2NumDefault( &pScreenSaverInfo->numrScreenSaver, &pScreenSaverInfo->AddrScreenSaver, 
									pprwGlobal->getlocaldevnum(), nDataValid );
	}

	return 1;

}

//////////////////////////////////////////////////////////////////////////////
/**
 * スクリーンセーバ間接指定時使用するアドレスのモニタ登録を行う \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal \n
 *						I : ラン共通情報 \n
 * @param	PPANEL_RUN_WINDOW pprwGlobal \n
 *						I : ランWindow共通情報 \n
 * @param	ULONG* pulCount \n
 *						I/O : モニタ登録個数(最大6500)
 * @param	ULONG* pulSize
 *						I/O : モニタ値受信サイズ(LOCALデバイス時2バイト加算/LOCALLデバイス時4バイト加算)
 * @param	PRECV_MON prmVal
 *						I/O : 受信データ情報を返すポインタ領域(×6500個)
 * @param	PENT_MON_HOST pemhLocal \n
 *						I/O : モニタ登録情報を返すポインタ領域(×6500個)
 * @return	short \n
 *					1	: 正常終了 \n
 *					-1	: システムエラー \n
 * @see		PNLSetLocalDeviceAll \n
 * @note	
 */
short PNLSetDeviceScreenSaverTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,
									 ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal )
{
	PPANEL_SCREENSAVER_INFO pScreenSaverInfo	= NULL;		/* スクリーンサーバ情報	*/
	int 			nCM 		= 0;						/* CM番号（NS未使用）	*/

	/* 引数チェック */
	if( ( pprgGlobal == NULL )	||
		( pprwGlobal == NULL )	||
		( pulCount == NULL )	||
		( pulSize == NULL )		||
		( prmVal == NULL )		||
		( pemhLocal == NULL)	){
		return -1;
	}

	/* スクリーンセーバ情報取得 */
	pScreenSaverInfo = pprgGlobal->getScreenSaverInfo();
	if( pScreenSaverInfo == NULL ){
		return -1;
	}

	/* スクリーンセーバ間接指定有り */
	if( wincmn->getfScreenSaverType() && pScreenSaverInfo->bIndirect ){
		/* モニタ登録 */
		PNLAdr2Local( &pScreenSaverInfo->numrScreenSaver.wLocalNum, &pScreenSaverInfo->AddrScreenSaver, 
							nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_CHANNEL );
	}

	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * スクリーンセーバ間接指定で使用するアドレスのモニタ値の取得を行う \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal\n
 *				I : ラン共通情報 \n
 * @param	PPANEL_RUN_WINDOW pprwGlobal \n
 *				I : 画面情報 \n
 * @param	LPWORD pScreenSavrTime \n
 *				I : スクリーンセーバ起動時間 \n
 *				間接指定なしの場合、SYSTEM.INIの時間を返す \n
 *				間接指定ありの場合、SYSTEM.INIに指定されたアドレスのモニタ値を返す(値が1-255の範囲内)
 * @return	short \n
 *					1	: 起動開始時間変化あり \n
 *					0	: 起動開始時間変化なし \n
 *					-1	: システムエラー \n
 * @see		CheckScreenSaver()
 * @note
 */
short PNLSetDataScreenSaverTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,
									LPWORD lpwScreenSavrTime  )
{
	PPANEL_SCREENSAVER_INFO pScreenSaverInfo	= NULL;		/* スクリーンサーバ情報	*/
	short			sRet		= 0;				/* モニタ値変更有無		*/	
	WORD 			wAfter 		= 0;				/* モニタ更新後の値		*/
	
	/* 引数チェック */
	if( ( pprgGlobal == NULL ) ||
		( pprwGlobal == NULL ) ||
		( lpwScreenSavrTime == NULL) ){
		return -1;
	}

	/* スクリーンセーバ情報取得 */
	pScreenSaverInfo = pprgGlobal->getScreenSaverInfo();
	if( pScreenSaverInfo == NULL ){
		return -1;
	}

	/* スクリーンセーバ間接指定有り */
	if( wincmn->getfScreenSaverType() && pScreenSaverInfo->bIndirect ){

		/* モニタ更新 */
		sRet = PNLSetNumData( &pScreenSaverInfo->AddrScreenSaver, &pScreenSaverInfo->numrScreenSaver, 
								pprwGlobal, TYPE_NON );

		/* モニタ更新後の値を取得 */
		PNLIsNumrData( &pScreenSaverInfo->numrScreenSaver, &wAfter );

		/* 有効／無効を確認(画面切換直後は無効になっているため、その時は実施しない) */
		if( !pScreenSaverInfo->numrScreenSaver.nValid  ) {
			/* モニタ値が無効のため変化なしで返す */
			if(	wincmn->getfScreenSaver() != STATE_SCREENSAVER_NONE ) {
				wincmn->setfScreenSaver( STATE_SCREENSAVER_NONE );
			}
			return 0;
		}

		/* 値の更新有りの場合、スクリーンセーバ起動時間変更する */
		if( sRet == 1 ){
			/* BCD/BIN変換 */
			sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_SCREENSAVER, CNVTYPE_BCD2BIN, &wAfter);
			if( sRet != 1 || wAfter < SCREENSVAER_MIN_TIME || wAfter > SCREENSVAER_MAX_TIME ) {
				// BCD/BIN変換が無効かモニタ値=1～255以外の場合、スクリーンセーバなしにする
				if(	wincmn->getfScreenSaver() == STATE_IN_SCREENSAVER ) {
					/// ※特殊処理
					/// スクリーンセーバ中なら一旦監視状態にし、スクリーンセーバ監視処理で
					/// スクリーンセーバを解除した後、PNLScreenSaverStateUpdate()関数で
					/// スクリーンセーバ無効にする
					wincmn->setfScreenSaver( STATE_SCREENSAVER_WATCH );
					time(wincmn->getpStartTime());
				} else {
					wincmn->setfScreenSaver( STATE_SCREENSAVER_NONE );
				}
				return 0;
			} else {
				// モニタ値=1～255以内の場合、スクリーンセーバ監視状態にする
				wincmn->setfScreenSaver( STATE_SCREENSAVER_WATCH );
				*lpwScreenSavrTime = wAfter;
				return 1;
			}
		} else {
			/* 変化なし */
			return 0;
		}
	} else {
		/* 変化なし直接指定なので、初期設定値を返す */
		*lpwScreenSavrTime = (WORD)wincmn->getlScreenSavrTime();
	}

	return 0;

}

//////////////////////////////////////////////////////////////////////////////
/**
 * スクリーンセーバ状態を更新する \n
 * スクリーセーバ起動時間が間接指定されていた場合、値が無効になった場合状態を
 * 無効にする。直接指定時は、状態を初期設定状態にする。
 * @param	PPANEL_RUN_GLOBAL pprgGlobal\n
 *				I : ラン共通情報 \n
 * @return	short \n
 *					1	: 更新あり\n
 *					0	: 更新なし\n
 *					-1	: システムエラー \n
 * @see		CheckScreenSaver()
 * @note
 */
short PNLScreenSaverStateUpdate( PPANEL_RUN_GLOBAL pprgGlobal )
{
	PPANEL_SCREENSAVER_INFO pScreenSaverInfo	= NULL;		/* スクリーンサーバ情報	*/
	short			sRet		= 0;						/* BCD/BIN変換結果		*/	
	WORD 			wAfter 		= 0;						/* モニタ値				*/
	
	/* 引数チェック */
	if( pprgGlobal == NULL ) {
		return -1;
	}

	/* スクリーンセーバ情報取得 */
	pScreenSaverInfo = pprgGlobal->getScreenSaverInfo();
	if( pScreenSaverInfo == NULL ){
		return -1;
	}

	/* スクリーンセーバ間接指定有り */
	if( wincmn->getfScreenSaverType() && pScreenSaverInfo->bIndirect ){

		/* 有効／無効を確認(画面切換直後は無効になっているため、その時は実施しない) */
		if( !pScreenSaverInfo->numrScreenSaver.nValid  ) {
			/* モニタ値が無効のため変化なしで返す */
			if( wincmn->getfScreenSaver() !=  STATE_SCREENSAVER_NONE ) {
				wincmn->setfScreenSaver( STATE_SCREENSAVER_NONE );
				return 1;
			} else {
				return 0;
			}
		}

		/* モニタ更新後の値を取得 */
		PNLIsNumrData( &pScreenSaverInfo->numrScreenSaver, &wAfter );

		/* BCD/BIN変換 */
		sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_SCREENSAVER, CNVTYPE_BCD2BIN, &wAfter);
		if( sRet != 1 || wAfter < SCREENSVAER_MIN_TIME || wAfter > SCREENSVAER_MAX_TIME ) {
			// BCD/BIN変換が無効かモニタ値=1～255以外の場合、スクリーンセーバなしにする
			if( wincmn->getfScreenSaver() !=  STATE_SCREENSAVER_NONE ) {
				wincmn->setfScreenSaver( STATE_SCREENSAVER_NONE );
				return 1;
			}
		} else {
			// モニタ値=1～255以内の場合、スクリーンセーバ監視状態にする
			if( wincmn->getfScreenSaver() !=  STATE_SCREENSAVER_WATCH ) {
				wincmn->setfScreenSaver( STATE_SCREENSAVER_WATCH );
				return 1;
			}
		}
		
	} else {
		/* 変化なし直接指定の場合は、初期設定と違っていたら変更する */
		if( wincmn->getfScreenSaver() !=  wincmn->getfScreenSaverType() ) {
			wincmn->setfScreenSaver(wincmn->getfScreenSaverType());
			return 1;
		}
	}

	return 0;

}
