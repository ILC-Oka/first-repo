// @(h) TouvhControl.cpp

/*
	ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ対応
*/

#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "C200com.h"
#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// ==========================================================================
//	外部変数宣言
// ==========================================================================
#ifdef _LINUX
extern COMMON_DATA		*wincmn;
#endif	/*#ifdef _OS9000*/

#define SZ_ADDRESS_NUM			12
#define INP_KEY_DOWN    1        /* Key down (pressed) */
#define INP_KEY_UP      2        /* Key up (released) */
#define INP_KEY_R1          0xffd2
#define INP_KEY_R2          0xffd3
#define INP_KEY_R3          0xffd4
// ==========================================================================
//	変数宣言
// ==========================================================================
/*SYSTEM.INIﾌｧｲﾙ　ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ設定ｷｰ情報*/
#ifdef _LINUX
struct SCREEN_SAVER_KEY_LIST {
	CHAR	szSection[30];
	CHAR	szKey[30];
	CHAR	szDefault[30];
} TouchCtrl_key[] = {
						/* 0 */ { "PT", "ProhibitTouching",		"" },		/*ｱﾄﾞﾚｽ*/
						/* 1 */ { "PT", "Mode",					"ON" },		/*ﾓｰﾄﾞ*/
						/* 2 */ { "", "", "" },	/*terminate*/
					};
#else
struct SCREEN_SAVER_KEY_LIST {
	TCHAR	szSection[30];
	TCHAR	szKey[30];
	TCHAR	szDefault[30];
} TouchCtrl_key[] = {
						/* 0 */ { _T("PT"), _T("ProhibitTouching"),	_T("") },		/*ｱﾄﾞﾚｽ*/
						/* 1 */ { _T("PT"), _T("Mode"),				_T("ON") },		/*ﾓｰﾄﾞ*/
						/* 2 */ { _T(""),	_T(""),					_T("") },		/*terminate*/
					};
#endif

// SYSTEM.INIﾌｧｲﾙ　ﾌｧﾝｸｼｮﾝｷｰ設定ｷｰ情報
#ifdef _LINUX
struct FUNCKEY_KEY_LIST {
	CHAR	szSection[30];
	CHAR	szKey[30];
	CHAR	szDefault[30];
} FuncKey_key[] = {
						/* 0 */ { "PT", "EnableKeyF1",		"" },		/*ｲﾈｰﾌﾞﾙｷｰF1ｱﾄﾞﾚｽ*/
						/* 1 */ { "PT", "EnableKeyF2",		"" },		/*ｲﾈｰﾌﾞﾙｷｰF2ｱﾄﾞﾚｽ*/
						/* 2 */ { "PT", "EnableKeyF3",		"" },		/*ｲﾈｰﾌﾞﾙｷｰF3ｱﾄﾞﾚｽ*/
						/* 3 */ { "", "", "" },	/*terminate*/
					};

struct FUNCKEY_DOWN_MESSAGE_LIST {
	UINT	uiMessage;
} FuncKey_Down_Message[] = {
						/* 0 */ { INP_KEY_R1 },		/*ﾌｧﾝｸｼｮﾝｷｰF1ﾒｯｾｰｼﾞ番号*/
						/* 1 */ { INP_KEY_R2 },		/*ﾌｧﾝｸｼｮﾝｷｰF2ﾒｯｾｰｼﾞ番号*/
						/* 2 */ { INP_KEY_R3 },		/*ﾌｧﾝｸｼｮﾝｷｰF3ﾒｯｾｰｼﾞ番号*/
						/* 3 */ { 0 },	/*terminate*/
					};
#else
struct FUNCKEY_KEY_LIST {
	TCHAR	szSection[30];
	TCHAR	szKey[30];
	TCHAR	szDefault[30];
} FuncKey_key[] = {
						/* 0 */ { _T("PT"), _T("EnableKeyF1"),		_T("") },		/*ｲﾈｰﾌﾞﾙｷｰF1ｱﾄﾞﾚｽ*/
						/* 1 */ { _T("PT"), _T("EnableKeyF2"),		_T("") },		/*ｲﾈｰﾌﾞﾙｷｰF2ｱﾄﾞﾚｽ*/
						/* 2 */ { _T("PT"), _T("EnableKeyF3"),		_T("") },		/*ｲﾈｰﾌﾞﾙｷｰF3ｱﾄﾞﾚｽ*/
						/* 3 */ { _T(""), _T(""), _T("") },	/*terminate*/
					};

#define SZ_ADDRESS_NUM			12
#define INP_KEY_DOWN    1        /* Key down (pressed) */
#define INP_KEY_UP      2        /* Key up (released) */
#define INP_KEY_R1          0xffd2
#define INP_KEY_R2          0xffd3
#define INP_KEY_R3          0xffd4

struct FUNCKEY_DOWN_MESSAGE_LIST {
	UINT	uiMessage;
} FuncKey_Down_Message[] = {
						/* 0 */ { INP_KEY_R1 },		/*ﾌｧﾝｸｼｮﾝｷｰF1ﾒｯｾｰｼﾞ番号*/
						/* 1 */ { INP_KEY_R2 },		/*ﾌｧﾝｸｼｮﾝｷｰF2ﾒｯｾｰｼﾞ番号*/
						/* 2 */ { INP_KEY_R3 },		/*ﾌｧﾝｸｼｮﾝｷｰF3ﾒｯｾｰｼﾞ番号*/
						/* 3 */ { 0 },	/*terminate*/
					};
#endif
// ==========================================================================
//	関数宣言
// ==========================================================================
int HexUnDump(LPSTR lpszDump, void* pData, int nLength);

//////////////////////////////////////////////////////////////////////////////
/**
 * System.iniファイルからﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ情報を読み出し、ラン共通情報に展開する \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal \n
 *						I : ラン共通情報 \n
 * @return	short \n
 *					1	: 正常終了(制御ﾌﾗｸﾞ情報取得) \n
 *					0	: 正常終了(制御ﾌﾗｸﾞ指定なし) \n
 *					-1	: システムエラー \n
 * @see		ForOmronRunInitProcs \n
 * @note	
 */
short PNLGetTouchCtrlConfig(PPANEL_RUN_GLOBAL pprgGlobal)
{
	PPANEL_TOUCH_CONTROL_INFO pTouchCtrlInfo	= NULL;		/* スクリーンサーバ情報	*/
	int				nLen						= 0;			/* 取得長				*/
#ifdef _LINUX
	char			szBuf[TOUCHCTRL_BUFFER_SIZE]	= { 0 };	/* 取得用バッファ		*/
#else
	TCHAR			szBuf[_MAX_PATH+1]={0};
#endif
	_TCHAR szFilePath[_MAX_PATH+1]={0};
	ADDRESS_NUM		addressNum						= { 0 };	/* アドレスNUM構造体	*/
	BYTE			szDumpData[12]					= {0};		/* アドレスDUMPデータ取得用 */
	
	/* 引数チェック */
	if (pprgGlobal == NULL) {
		return -1;
	}
	/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ情報ﾊﾞｯﾌｧ取得*/
	pTouchCtrlInfo = pprgGlobal->getTouchCtrlInfo();
	if (pTouchCtrlInfo == NULL) {
		return -1;
	}
	/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ情報初期化*/
	memset(pTouchCtrlInfo, 0, sizeof(PANEL_TOUCH_CONTROL_INFO));
	pTouchCtrlInfo->bIndirect	= FALSE;	/*ｱﾄﾞﾚｽ指定なし		*/
	pTouchCtrlInfo->bMode		= TRUE;		/*ﾌﾗｸﾞは立ち上がり	*/
	/* アドレス取得 */
#ifdef _LINUX
	nLen = PNLGetPrivateProfileString( TouchCtrl_key[TOUCHCTRL_ADDRDUMP_KEY].szSection,
									   TouchCtrl_key[TOUCHCTRL_ADDRDUMP_KEY].szKey,
									   TouchCtrl_key[TOUCHCTRL_ADDRDUMP_KEY].szDefault,
									   szBuf,
									   TOUCHCTRL_BUFFER_SIZE,
									   SYSTEM_INI_FILE );
	if (nLen >= SZ_ADDRESS_NUM) {
		pTouchCtrlInfo->bIndirect = TRUE;
	}
#else
	_stprintf(szFilePath, _T("%s\\%s"), pprgGlobal->getprojectdatapath(), _T("System.ini"));
	GetPrivateProfileString(
					TouchCtrl_key[TOUCHCTRL_ADDRDUMP_KEY].szSection,		/*in :section,*/
					TouchCtrl_key[TOUCHCTRL_ADDRDUMP_KEY].szKey,			/*in :entry,*/
					TouchCtrl_key[TOUCHCTRL_ADDRDUMP_KEY].szDefault,		/*in :defaultString,*/
					szBuf,				/*out:userbuf,*/
					_MAX_PATH,			/*in :userbuflen,*/
					szFilePath			/*in :filename*/
					);
#endif

	if (!pTouchCtrlInfo->bIndirect) {
		/// 指定なしなら、これ以降処理必要ないためリターンする
		return 0;
	}
	/*通信ｱﾄﾞﾚｽﾀﾞﾝﾌﾟﾃﾞｰﾀを変換*/
    int nReadByteCount = HexUnDump(szBuf, szDumpData, SZ_ADDRESS_NUM);
    if (nReadByteCount != SZ_ADDRESS_NUM) {
		/// 指定なしとする
		pTouchCtrlInfo->bIndirect = FALSE;
		return 0;
    }
#ifdef SH_4
	cpy_ADDRESS_NUM(&pTouchCtrlInfo->addrTouchCtrl, (void *)&szDumpData[0]);
#else
	memcpy(&pTouchCtrlInfo->addrTouchCtrl, szDumpData, sizeof(ADDRESS_NUM));
#endif /* SH_4 */
#ifdef CPU_BIGEND
	IPSSChgEndianAdr(&pTouchCtrlInfo->addrTouchCtrl);
#endif /* CPU_BIGEND */

	/*ﾓｰﾄﾞ取得*/
#ifdef _LINUX
	nLen = PNLGetPrivateProfileString( TouchCtrl_key[TOUCHCTRL_MODE_KEY].szSection,
									   TouchCtrl_key[TOUCHCTRL_MODE_KEY].szKey,
									   TouchCtrl_key[TOUCHCTRL_MODE_KEY].szDefault,
									   szBuf,
									   TOUCHCTRL_BUFFER_SIZE,
									   SYSTEM_INI_FILE );
	if (nLen > 0) {
		/*IPSSIsCtrlFlg関数で、A接は0、B接が1なので、ここであわせる*/
		pTouchCtrlInfo->bMode = (strcmp(szBuf, "ON") == 0) ? FALSE : TRUE;
	}
#else
	_stprintf(szFilePath, _T("%s\\%s"), pprgGlobal->getprojectdatapath(), _T("System.ini"));
	GetPrivateProfileString(
					TouchCtrl_key[TOUCHCTRL_MODE_KEY].szSection,		/*in :section,*/
					TouchCtrl_key[TOUCHCTRL_MODE_KEY].szKey,			/*in :entry,*/
					TouchCtrl_key[TOUCHCTRL_MODE_KEY].szDefault,		/*in :defaultString,*/
					szBuf,				/*out:userbuf,*/
					_MAX_PATH,			/*in :userbuflen,*/
					szFilePath			/*in :filename*/
					);
	/*IPSSIsCtrlFlg関数で、A接は0、B接が1なので、ここであわせる*/
	pTouchCtrlInfo->bMode = (_tcscmp(szBuf, _T("ON")) == 0) ? FALSE : TRUE;
#endif

	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定時使用するアドレスのモニタ情報変換を行う \n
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
short PNLSetDefaultTouchCtrl(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid)
{
	PPANEL_TOUCH_CONTROL_INFO pTouchCtrlInfo	= NULL;

	/* 引数チェック */
	if ((pprgGlobal == NULL) || (pprwGlobal == NULL)) {
		return -1;
	}
	/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ情報取得*/
	pTouchCtrlInfo = pprgGlobal->getTouchCtrlInfo();
	if (pTouchCtrlInfo == NULL) {
		return -1;
	}
	/*指定有りかﾁｪｯｸ*/
	if (pTouchCtrlInfo->bIndirect) {
		/*モニタ情報に変換*/
		PNLAdrCopy2NumDefault(
								&pTouchCtrlInfo->numrTouchCtrl,
								&pTouchCtrlInfo->addrTouchCtrl,
								pprwGlobal->getlocaldevnum(),
								nDataValid
								);
	}

	return 1;

}

//////////////////////////////////////////////////////////////////////////////
/**
 * ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定時使用するアドレスのモニタ登録を行う \n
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
short PNLSetDeviceTouchCtrl( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,
									 ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal )
{
	PPANEL_TOUCH_CONTROL_INFO	pTouchCtrlInfo	= NULL;
	int 						nCM 			= 0;		/*CM番号（NS未使用)*/

	/* 引数チェック */
	if (
		(pprgGlobal == NULL)	||
		(pprwGlobal == NULL)	||
		(pulCount == NULL)		||
		(pulSize == NULL)		||
		(prmVal == NULL)		||
		(pemhLocal == NULL)
	) {
		return -1;
	}
	/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ情報取得*/
	pTouchCtrlInfo = pprgGlobal->getTouchCtrlInfo();
	if (pTouchCtrlInfo == NULL) {
		return -1;
	}
	/*指定有り*/
	if (pTouchCtrlInfo->bIndirect) {
		/*モニタ登録*/
		PNLAdr2Local( &pTouchCtrlInfo->numrTouchCtrl.wLocalNum, &pTouchCtrlInfo->addrTouchCtrl, 
							nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_BOOL );
	}

	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定で使用するアドレスのモニタ値の取得を行う \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal\n
 *				I : ラン共通情報 \n
 * @param	PPANEL_RUN_WINDOW pprwGlobal \n
 *				I : 画面情報 \n
 * @param	LPWORD pwTouchCtrl \n
 *				I : ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ値 \n
 *				間接指定なしの場合、0 を返す \n
 *				間接指定ありの場合、SYSTEM.INIに指定されたアドレスのモニタ値を返す
 * @return	short \n
 *				0	: ﾓﾆﾀ値無効 \n
 *				1	: ﾓﾆﾀ値有効 \n
 *				-1	: システムエラー \n
 *				-2	: 指定なし \n
 * @see		CheckTouchCtrl()
 * @note
 */
short PNLSetDataTouchCtrl( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, LPWORD pwTouchCtrl)
{
	PPANEL_TOUCH_CONTROL_INFO	pTouchCtrlInfo	= NULL;
	short						sRet			= 0,		/*モニタ値変更有無*/
								nReturn			= 0;
	
	/* 引数チェック */
	if( ( pprgGlobal == NULL ) ||
		( pprwGlobal == NULL ) ||
		( pwTouchCtrl == NULL) ){
		return -1;
	}
	/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ情報取得*/
	pTouchCtrlInfo = pprgGlobal->getTouchCtrlInfo();
	if (pTouchCtrlInfo == NULL) {
		return -1;
	}
	/*間接指定有り*/
	if (pTouchCtrlInfo->bIndirect) {
		/* モニタ更新 */
		sRet = PNLSetNumData(&pTouchCtrlInfo->addrTouchCtrl, &pTouchCtrlInfo->numrTouchCtrl, pprwGlobal, TYPE_NON);
		/*有効／無効を確認(画面切換直後は無効になっているため、その時は実施しない)*/
		if (0 == pTouchCtrlInfo->numrTouchCtrl.nValid) {
			/*ﾓﾆﾀ値が無効のため変化なしで返す*/
			*pwTouchCtrl = 0;
			nReturn = 0;
		}
		else {
			/*ﾓﾆﾀ値が有効のためﾓﾆﾀ値を返す*/
			*pwTouchCtrl = (WORD)pTouchCtrlInfo->numrTouchCtrl.data.bData;
			nReturn = 1;
		}
	}
	else {
		/*指定なし*/
		nReturn = -2;
	}

	return nReturn;

}

//////////////////////////////////////////////////////////////////////////////
/**
 * ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞを取得する \n
 *	ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞのﾓﾆﾀ値および区分より判断して結果を返す
 * @param	PPANEL_RUN_GLOBAL pprgGlobal\n
 *				I : ラン共通情報 \n
 * @return	short \n
 *					1	: ﾌﾗｸﾞON\n
 *					0	: ﾌﾗｸﾞOFF\n
 *					-1	: システムエラー \n
 * @see		CheckTouchCtrl()
 * @note
 */
short PNLGetTouchCtrlFlg(PPANEL_RUN_GLOBAL pprgGlobal)
{
	PPANEL_TOUCH_CONTROL_INFO	pTouchCtrlInfo	= NULL;
	short						nReturn			= TOUCHCTRL_FLG_OFF;
	PPANEL_RUN_WINDOW			pprwGlobal		= NULL;
	
	/* 引数チェック */
	if (pprgGlobal == NULL) {
		return -1;
	}
	/*子ｳｨﾝﾄﾞｳﾃﾞｰﾀ取得*/
	pprwGlobal = pprgGlobal->getrunwindow();
	if (NULL == pprwGlobal) {
		return -1;
	}
	/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ情報取得*/
	pTouchCtrlInfo = pprgGlobal->getTouchCtrlInfo();
	if (pTouchCtrlInfo == NULL) {
		return -1;
	}
	/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定有り*/
	if (pTouchCtrlInfo->bIndirect) {
		/* モニタ更新 */
		PNLSetNumData(&pTouchCtrlInfo->addrTouchCtrl, &pTouchCtrlInfo->numrTouchCtrl, pprwGlobal, TYPE_NON);
		/*制御ﾌﾗｸﾞ値取得*/
		nReturn = IPSSIsCtrlFlag(&pTouchCtrlInfo->numrTouchCtrl, (WORD)pTouchCtrlInfo->bMode);
	}
	else {
		/*指定なしはOFFを返す*/
		nReturn = TOUCHCTRL_FLG_OFF;
	}
	/*ﾌﾗｸﾞONの場合、各種条件ﾁｪｯｸ*/
	if (TOUCHCTRL_FLG_ON == nReturn) {
#ifdef _LINUX
		/*ﾊﾟｽﾜｰﾄﾞ・数値・文字列入力中はﾌﾗｸﾞOFF*/
		if (
			wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd != NULL	||	/*ﾊﾟｽﾜｰﾄﾞ	*/
			wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd != NULL	||	/*数字ｷｰ	*/
			wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd != NULL		/*文字列ｷｰ	*/
		) {
			nReturn = TOUCHCTRL_FLG_OFF;
		}
		else {
#endif	/*#ifdef _OS9000*/
			/*ｼｽﾃﾑﾒﾆｭｰ表示中はﾌﾗｸﾞOFF*/
			if (0 < PNLIsSystemMenu(pprgGlobal, -1)) {
				nReturn = TOUCHCTRL_FLG_OFF;
			}
#ifdef _LINUX
		}
#endif	/*#ifdef _OS9000*/
	}

	return nReturn;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * System.iniファイルからファンクションキー情報を読み出し、ラン共通情報に展開する \n
 * @param	PPANEL_RUN_GLOBAL pprgGlobal \n
 *						I : ラン共通情報 \n
 * @return	short \n
 *					1	: 正常終了(ﾌｧﾝｸｼｮﾝｷｰ情報取得１個であればOKとする) \n
 *					0	: 正常終了(ﾌｧﾝｸｼｮﾝｷｰ情報なし) \n
 *					-1	: システムエラー \n
 * @see		PNLGetOpenProject \n
 * @note	
 */
short PNLGetConfigFunctionKey(PPANEL_RUN_GLOBAL pprgGlobal)
{
	short			sRet					= 0;				// リターンコード
	PROJECT_FILE 			*pprjfileData	= NULL;				//	プロジェクトデータ
	PPANEL_FUNCTIONKEY_INFO pFunctionKeyInfo	= NULL;				// イネーブルキー情報
	int				nLen						= 0;			// 取得長
#ifdef _LINUX
	char			szBuf[TOUCHCTRL_BUFFER_SIZE]	= { 0 };	// 取得用バッファ
#else
	TCHAR			szBuf[_MAX_PATH+1]={0};
#endif
	ADDRESS_NUM		addressNum						= { 0 };	// アドレスNUM構造体
	BYTE			szDumpData[12]					= {0};		// アドレスDUMPデータ取得用
	int				i;
	
	/// 引数チェック 
	if (pprgGlobal == NULL) {
		return -1;
	}
	pprjfileData = pprgGlobal->getprojectdata() ;
	if (!pprjfileData) {
		return -1;
	}
	
	/// プロジェクトに格納するイネーブルキー設定情報のポインタ取得
	pFunctionKeyInfo = &pprjfileData->FunctionKeyInfo;
	if (pFunctionKeyInfo == NULL) {
		return -1;
	}
	
	/// イネーブルキ設定情報初期化
	memset(pFunctionKeyInfo, 0, sizeof(PANEL_FUNCTIONKEY_INFO));
	
	for ( i=0; i< FUNCKEY_MAX;i++ ) {
		/// アドレス取得 
#ifdef _LINUX
		nLen = PNLGetPrivateProfileString( FuncKey_key[i].szSection,
										   FuncKey_key[i].szKey,
										   FuncKey_key[i].szDefault,
										   szBuf,
										   TOUCHCTRL_BUFFER_SIZE,
										   SYSTEM_INI_FILE );
		if (nLen < SZ_ADDRESS_NUM) {
			continue;
		}
#else
	_TCHAR szFilePath[_MAX_PATH+1]={0};
	_stprintf(szFilePath, _T("%s\\%s"), pprgGlobal->getprojectdatapath(), _T("System.ini"));
	GetPrivateProfileString(
					FuncKey_key[i].szSection,		/*in :section,*/
					FuncKey_key[i].szKey,			/*in :entry,*/
					FuncKey_key[i].szDefault,		/*in :defaultString,*/
					szBuf,				/*out:userbuf,*/
					TOUCHCTRL_BUFFER_SIZE,			/*in :userbuflen,*/
					szFilePath			/*in :filename*/
					);
#endif
		/// 通信アドレスダンプデータをアドレス構造体に変換する
	    int nReadByteCount = HexUnDump(szBuf, szDumpData, SZ_ADDRESS_NUM);
	    if (nReadByteCount != SZ_ADDRESS_NUM) {
			continue;
	    }
#ifdef SH_4
		cpy_ADDRESS_NUM(&pFunctionKeyInfo->addrFunctionKey[i], (void *)&szDumpData[0]);
#else
		memcpy(&pFunctionKeyInfo->addrFunctionKey[i], szDumpData, sizeof(ADDRESS_NUM));
#endif /* SH_4 */
#ifdef CPU_BIGEND
		IPSSChgEndianAdr(&pFunctionKeyInfo->addrFunctionKey[i]);
#endif /* CPU_BIGEND */
		sRet = 1;
	}

	return sRet;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * ファンクションキー用の優先度の高い設定を取得する \n
 * @param	PPANEL_RUN_GLOBAL 			pprgGlobal 			I : ラン共通情報 \n
 * @param	PPANEL_FUNCKEY_DEVICE_INFO	pnlFuncKeyInfo		O : ファンクション情報
 * @return	short \n
 *					1	: 正常終了(アドレス情報あり) \n
 *					0	: 正常終了(アドレス情報なし) \n
 *					-1	: 異常終了(ファンクションキー設定情報なし) \n
 * @see		PNLFunctionKeyEvent \n
 * @note	優先度が低いものから順に上書き設定していく
 */
short PNLGetHiPriorityFunctioKey(PPANEL_RUN_GLOBAL pprgGlobal,
								 PPANEL_RUN_WINDOW pprwGlobal)
{
	short			sRet			= 0;			// リターンコード
	PROJECT_FILE 	*pprjfileData	= NULL;			// プロジェクトデータ
	PAGE_FILE_HEAD	*pPageHead 		= NULL;			// 画面ヘッダ
	PAGE_FILE_HEAD_OPTION *pPageHeadOpt = NULL;		// 画面ヘッダオプション
	int				i,	nBit;
	PPANEL_FUNCKEY_DEVICE_INFO	pnlFuncKeyInfo = NULL;

	/// プロジェクトバージョンが810未満の場合、処理不要
	if( PNLGetNsdVersion((void *)pprgGlobal) < 0x0810 ){
		return 0;
	}

	/* ファンクションキーの設定を行うため、ファンクションキー設定情報を取得する。 */
	pnlFuncKeyInfo	= pprgGlobal->getFunctionKeyInfo();
	if ( !pnlFuncKeyInfo )
	{
		return -1;
	}

	/// まず、システム共通設定情報取得
	pprjfileData = pprgGlobal->getprojectdata() ;
	if(!pprjfileData) {
		return 0;
	}
	for(i=0;i<FUNCKEY_MAX;i++) {
		if( pprjfileData->FunctionKeyInfo.addrFunctionKey[i].nType > 0 ) {
			memcpy( &pnlFuncKeyInfo->addressWrite[i], &pprjfileData->FunctionKeyInfo.addrFunctionKey[i], sizeof(ADDRESS_NUM));
			sRet = 1;
		} else {
			memset( &pnlFuncKeyInfo->addressWrite[i], 0, sizeof(ADDRESS_NUM));
		}
	}

	if( !pprwGlobal ){
		return sRet;
	}
	pPageHead = pprwGlobal->getpfgpage();
	if(!pPageHead){
		return sRet;
	}
	for ( i = 0, nBit = 1; i < MAX_SHEET_NO; i++, nBit <<= 1 ) {
		/// シート適用情報を確認し適用されているすべてのシートから設定情報取得する
		if( ( pPageHead->nSheetOption && (pPageHead->ulSheetAplly & nBit)) ){		// master 有効
			pPageHeadOpt= pprgGlobal->getpagefileheadOption(i) ;
			if( !pPageHeadOpt ){
				continue;
			}
			if( pPageHeadOpt->addrFunctionKeyF1.nType > 0 ) {
				memcpy( &pnlFuncKeyInfo->addressWrite[FUNCKEY_F1], &pPageHeadOpt->addrFunctionKeyF1, sizeof(ADDRESS_NUM));
				sRet = 1;
			}
			if( pPageHeadOpt->addrFunctionKeyF2.nType > 0 ) {
				memcpy( &pnlFuncKeyInfo->addressWrite[FUNCKEY_F2], &pPageHeadOpt->addrFunctionKeyF2, sizeof(ADDRESS_NUM));
				sRet = 1;
			}
			if( pPageHeadOpt->addrFunctionKeyF3.nType > 0 ) {
				memcpy( &pnlFuncKeyInfo->addressWrite[FUNCKEY_F3], &pPageHeadOpt->addrFunctionKeyF3, sizeof(ADDRESS_NUM));
				sRet = 1;
			}
		}
	}

	/// 次に画面設定情報取得
	if ( !pprwGlobal )
	{
		return sRet;
	}
	pPageHeadOpt= pprwGlobal->getpfhOptpage() ;
	if ( !pPageHeadOpt )
	{
		return sRet;
	}
	if(pPageHeadOpt->addrFunctionKeyF1.nType > 0 ) {
		memcpy( &pnlFuncKeyInfo->addressWrite[FUNCKEY_F1], &pPageHeadOpt->addrFunctionKeyF1, sizeof(ADDRESS_NUM));
		sRet = 1;
	}
	if( pPageHeadOpt->addrFunctionKeyF2.nType > 0 ) {
		memcpy( &pnlFuncKeyInfo->addressWrite[FUNCKEY_F2], &pPageHeadOpt->addrFunctionKeyF2, sizeof(ADDRESS_NUM));
		sRet = 1;
	}
	if( pPageHeadOpt->addrFunctionKeyF3.nType > 0 ) {
		memcpy( &pnlFuncKeyInfo->addressWrite[FUNCKEY_F3], &pPageHeadOpt->addrFunctionKeyF3, sizeof(ADDRESS_NUM));
		sRet = 1;
	}

	return sRet;
}

static	ADDRESS_NUM	g_WriteAddress[FUNCKEY_MAX];	/* 書込アドレス格納変数 */
//////////////////////////////////////////////////////////////////////////////
/**
 * ファンクションキー用アドレスのモニタ情報変換を行う \n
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
short PNLSetDefaultFunctionKey(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid)
{
	PPANEL_FUNCKEY_DEVICE_INFO	pnlFunctionKeyInfo = NULL;
	int							i;
	int							nCount = 0;

	/* 引数チェック */
	if ((pprgGlobal == NULL) || (pprwGlobal == NULL)) {
		return -1;
	}

	/// 優先度の高いファンクションキー設定情報を取得する
	pnlFunctionKeyInfo	= pprgGlobal->getFunctionKeyInfo();
	if( !pnlFunctionKeyInfo ) {
		return -1;
	}

	// 新たにモニタ登録を行うため、モニタ変換フラグ、モニタ登録フラグ、
	// モニタ値格納用ワーク変数、ON/OFF状態の初期化を行う。
	for ( nCount = 0; nCount < FUNCKEY_MAX; nCount++ ) {
		memset( &pnlFunctionKeyInfo->numrWrite[nCount], 0, sizeof(NUM_NUM_RUN));
		pnlFunctionKeyInfo->sStatus[nCount] = 0;
	}

	if( !PNLGetHiPriorityFunctioKey( pprgGlobal, pprwGlobal ) ) {
		/* PNLGetHiPriorityFunctioKey()関数でファンクションキー設定情報が */
		/* 取得できない場合は-1が返ってくるが、これより上の処理でファンクション */
		/* キー設定情報が取得できるか判定しているため、-1が返ってくることはない。 */
		/* そのため、戻り値が1か0かの判定で問題ない。 */
		/// 設定がない場合でも正常終了とする
		return 1;
	}

	for ( i = FUNCKEY_F1; i < FUNCKEY_MAX; i++ ) {
		/// ファンクションキー設定アドレス取得
		if ( pnlFunctionKeyInfo->addressWrite[i].nType > 0 ) {
		/* データ無効の場合はモニタ変換フラグがFALSEの時にモニタ情報変換を行う。 */
		/* データ有効の場合はモニタ変換フラグがTRUEの時にモニタ情報変換を行う。 */
			/// モニタする画面ＩＤを覚えておき、モニタ登録時、該当するWindowに対して登録を行う
			// ファンクションキーのモニタ登録はベース画面に対しての登録となるため、
			// モニタする画面IDはベース画面のIDを登録する。
			// モニタ情報に変換
			// ファンクションキーのモニタ登録はベース画面からの登録とする。
			PNLAdrCopy2NumDefault( &pnlFunctionKeyInfo->numrWrite[i],
								   &pnlFunctionKeyInfo->addressWrite[i],
								   pprwGlobal->getlocaldevnum(),
								   nDataValid );
		}
	}

	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * ファンクションキー用アドレスのモニタ登録を行う \n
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
short PNLSetDeviceFunctionKey( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,
									 ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal )
{
	int 						nCM 			= 0;		/*CM番号（NS未使用)*/
	PPANEL_FUNCKEY_DEVICE_INFO	pnlFunctionKeyInfo = NULL;
	int							i;

	/* 引数チェック */
	if (
		(pprgGlobal == NULL)	||
		(pprwGlobal == NULL)	||
		(pulCount == NULL)		||
		(pulSize == NULL)		||
		(prmVal == NULL)		||
		(pemhLocal == NULL)
	) {
		return -1;
	}

	/// 優先度の高いファンクションキー設定情報を取得する	
	pnlFunctionKeyInfo = pprgGlobal->getFunctionKeyInfo();
	if( !pnlFunctionKeyInfo ) {
		return -1;
	}

	for ( i = FUNCKEY_F1; i < FUNCKEY_MAX; i++ ) {
		/// ファンクションキー設定アドレス取得
		if ( pnlFunctionKeyInfo->addressWrite[i].nType > 0 ) {
		/// 初期化時覚えておいた画面ＩＤと登録時の画面ＩＤが一致したら
		///モニタ登録を行う。
			/*モニタ登録*/
			PNLAdr2Local( &pnlFunctionKeyInfo->numrWrite[i].wLocalNum,
						  &pnlFunctionKeyInfo->addressWrite[i],
						  nCM,
						  pulCount,
						  pulSize,
						  pprgGlobal,
						  prmVal,
						  pemhLocal,
						  CHECK_BOOL );
		}
	}

	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * ファンクションキー操作に従い指定されたアドレスにON/OFF通知を行う \n
 * @param UINT				message		I:ファンクションメッセージ(INP_KEY_R1-R3)
 * @param UINT				subtype		I:押下／リリースメッセージ（INP_KEY_DOWN/INP_KEY_UP）
 * @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
 * @return	short \n
 *					10	: 正常終了(指定アドレスに書き込み実施) \n
 *					0	: 正常終了(無処理) \n
 * @see		PNLChildWndProc \n
 * @todo 1.	2008.09.25 [NSV810]ファンクションキーON時にBeep音を鳴らすように変更。\n
 * @todo 2.	2008.09.29 [NSV810]システムメニュー表示時にファンクションキーが動作するのを修正。\n
 * @note	
 */
short PNLFunctionKeyEvent( UINT message, int subtype, PPANEL_RUN_WINDOW pprwGlobal)
{
	short			sRet		= 0;			// リターンコード
	PPANEL_RUN_GLOBAL pprgGlobal= NULL;			// RUNｸﾞﾛｰﾊﾞﾙ構造体
	PPANEL_FUNCKEY_DEVICE_INFO	pnlFunctionKeyInfo = NULL;
	PANEL_USER_DLL pudData ;					// ユーザDLLインタフェース
	ULONG			ulTemp		= 0;
	int				nIndex		= 0;			// キー配列番号
	int				nCount		= 0;

	if ( !pprwGlobal ) {
		return 0;
	}

	pprgGlobal = pprwGlobal->getrunglobal();
	if( !pprgGlobal) {
		return 0;
	}
	pnlFunctionKeyInfo	= pprgGlobal->getFunctionKeyInfo();
	if( !pnlFunctionKeyInfo ) {
		return 0;
	}

#ifdef _LINUX
	// todo 2. システムメニュー表示中はファンクションキーの処理は行わない
	if ( wincmn->getnSysMenuFlag() != 0 ) {
		return 0;
	}
	/// ｼｽﾃﾑﾀﾞｲｱﾛｸﾞ表示中の場合は、処理しない
	if( CheckSystemDialog( CHK_SYSDLG_DISP ) > 0 ) {
		/// ｼｽﾃﾑﾀﾞｲｱﾛｸﾞが開いているので無処理とする
		return 0;
	}
#endif
	
	// 最前面のウィンドウがモードレスかチェックし
	// モードレスでない場合はファンクションキーの処理をしない
	for ( nCount = pprgGlobal->getmaxopen(); nCount >0; nCount-- ) {
		// ポップアップ画面が開いているかチェックする
#ifdef _LINUX
		if ( wincmn->getChild_Dataaddr(nCount)->nstatus == WINDISP_ON )
#else
		if( pprgGlobal->getchildrunwindow(nCount) )
#endif
		{
			// ポップアップ画面がモードレスかチェックする
			// 2008/10/09 ｳｨﾝﾄﾞｳ表示中にＯＦＦｲﾍﾞﾝﾄがあがる場合があり、NULLﾁｪｯｸ追加
			if ( pprgGlobal->getchildrunwindow(nCount) && 
				!pprgGlobal->getchildrunwindow(nCount)->getpfgpage()->nModeless )
			{
				return 0;
			}
			// チェックするのは最前面のポップアップ画面だけなので
			// チェックが終わったら検索処理を抜ける
			break;
		}
	}

	switch(message){
	case INP_KEY_R1 :		// F1ﾎﾞﾀﾝﾒｯｾｰｼﾞ
		nIndex = FUNCKEY_F1;
		break;
	case INP_KEY_R2 :		// F2ﾎﾞﾀﾝﾒｯｾｰｼﾞ
		nIndex = FUNCKEY_F2;
		break;
	case INP_KEY_R3 :		// F3ﾎﾞﾀﾝﾒｯｾｰｼﾞ
		nIndex = FUNCKEY_F3;
		break;
	default:
		return sRet;
	}

	// ファンクションキーが設定されている場合のみ書き込む。
	if( pnlFunctionKeyInfo->addressWrite[nIndex].nType > 0 )
	{
		/// 押下時ＯＮ/リリース時ＯＦＦする
		ulTemp=(subtype == INP_KEY_DOWN) ? 1:0;
		switch(message){
		case INP_KEY_R1 :		// F1ﾎﾞﾀﾝﾒｯｾｰｼﾞ
			pnlFunctionKeyInfo->sStatus[FUNCKEY_F1]=(short)ulTemp;
			break;
		case INP_KEY_R2 :		// F2ﾎﾞﾀﾝﾒｯｾｰｼﾞ
			pnlFunctionKeyInfo->sStatus[FUNCKEY_F2]=(short)ulTemp;
			break;
		case INP_KEY_R3 :		// F3ﾎﾞﾀﾝﾒｯｾｰｼﾞ
			pnlFunctionKeyInfo->sStatus[FUNCKEY_F3]=(short)ulTemp;
			break;
		default:
			return 0;
		}

		//	書き込み実施
		pudData.setprgGlobal(pprgGlobal);
		pudData.setprwGlobal(pprwGlobal);

		// 書込みアドレス値取り込み
		short OnOff=0;
		short nRet = IPSSSetNumrData( &pudData,
									  &pnlFunctionKeyInfo->addressWrite[nIndex], 
									  &pnlFunctionKeyInfo->numrWrite[nIndex],
									  TYPE_NON );		// 前回から変化したときにリターン値が１
		IPSSIsNumrData(&pnlFunctionKeyInfo->numrWrite[nIndex],&OnOff);
		/* 書き込みアドレスの情報をバッファに格納するとき、実データではなく */
		/* ポインタを格納している。 */
		/* そのため書き込みアドレスをバッファに書き込み、実際の書き込み処理 */
		/* が実行されるまでにファンクションキー情報が書き換わると、書き込み */
		/* アドレスが変化してしまう。 */
		/* そのため、別変数に書き込みアドレス情報を格納して、別変数のポインタを */
		/* 渡すようにする。 */
		memcpy( &g_WriteAddress[nIndex], &pnlFunctionKeyInfo->addressWrite[nIndex], sizeof( ADDRESS_NUM ) );
		if ( IPSSDeviceWriteAddress( &pudData,
									 &g_WriteAddress[nIndex],
									 ulTemp,
									 pnlFunctionKeyInfo->numrWrite[nIndex].wLocalNum ) == -1 )
		{
			sRet = 0;						// 書き込み失敗
		}
		else
		{
			sRet = LOCAL_WRITE_GO;			// 書き込み正常
		}

		// todo 1. ファンクションキーON時にはBeep音を鳴らす
		if ( subtype == INP_KEY_DOWN ) {
			MessageBeep(MB_ICONASTERISK);
		}
	}

	return sRet;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * ファンクションキーがON状態か確認しON中なら強制OFF通知を行う \n
 * @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通情報
 * @return	none
 * @see		PNLChangePageEvent \n
 * @note	
 */
 
void PNLFunctionKeyClearEvent( PPANEL_RUN_GLOBAL pprgGlobal )
{
	PPANEL_FUNCKEY_DEVICE_INFO	pnlFunctionKeyInfo = NULL;
	PANEL_USER_DLL pudData ;					// ユーザDLLインタフェース
	
	ULONG			ulTemp		= 0;
	int 			i			= 0;
	
	if( !pprgGlobal) {
		return ;
	}
	pnlFunctionKeyInfo	= pprgGlobal->getFunctionKeyInfo();
	if( !pnlFunctionKeyInfo ) {
		return ;
	}

	for( i=FUNCKEY_F1;i<FUNCKEY_MAX;i++) {
		/// プロジェクト共通、シート設定、画面設定の順にﾌｧﾝｸｼｮﾝｷｰ設定アドレスを取得する
		if( pnlFunctionKeyInfo->sStatus[i] == 0) {
			continue;
		}
		pnlFunctionKeyInfo->sStatus[i] = 0;

		if ( pnlFunctionKeyInfo->addressWrite[i].nType > 0 )
		 {
			//	書き込み実施
			pudData.setprgGlobal(pprgGlobal);
			pudData.setprwGlobal(pprgGlobal->getchildrunwindow(0));
			ulTemp= 0;

			/* 書き込みアドレスの情報をバッファに格納するとき、実データではなく */
			/* ポインタを格納している。 */
			/* そのため書き込みアドレスをバッファに書き込み、実際の書き込み処理 */
			/* が実行されるまでにファンクションキー情報が書き換わると、書き込み */
			/* アドレスが変化してしまう。 */
			/* そのため、別変数に書き込みアドレス情報を格納して、別変数のポインタを */
			/* 渡すようにする。 */
			memcpy( &g_WriteAddress[i], &pnlFunctionKeyInfo->addressWrite[i], sizeof( ADDRESS_NUM ) );
			IPSSDeviceWriteAddress( &pudData,
									&g_WriteAddress[i],
									ulTemp,
									pnlFunctionKeyInfo->numrWrite[i].wLocalNum ) ;
		}
	}
	
}
