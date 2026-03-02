// ============================================================================
// @(h) IpssApi.cpp 	2004.01.26 S.Nakata

//	
// @(s) データログタスク専用IPSS I/F 共通API関数群
//	

// 修正履歴: 2004/01/26 新規
#include "TrendCommonInclude.h"
#include "FgwProfile.h"
/* FinsGatewayインクルード */
/*
#include "nsbs.h"
#define BOOL C_BOOL
#define BOOLEAN C_BOOLEAN
#include "FinsGW.h"
#include "FgwGenlib.h"
#undef BOOLEAN
#undef BOOL
#undef MAX_PATH

#define FGW_H
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define _OPT_PROTOS
#include <modes.h>
#include <dir.h>
#include <io.h>
#include <dlogrun.h>
#include <PnlAlarm.h>
#include <PnlTrend.h>
#include <PnlShare.h>

#include <ipssrun.h>
#include "host.h"
#include "MultiVendor.h"

#include "TagUtl.h"
*/

/**
 * データログデータ構造体の取り出し関数です。\n
 * 
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_USER_DLL構造体のポインタを指す）
 * @return int  ≠NULL:Trend data の先頭ポインタを返す/=NULL:データなし
 * @see 
 * @note 
*/
void* WINAPI IPSSGetTrendData(void* pHandle)
{
	if(!pHandle) {
		return NULL;
	}
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

	return pprgGlobal->gettrenddata();
}

/**
 * 現在表示中のプロジェクトパスの取り出し関数です。\n
 * 
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_USER_DLL構造体のポインタを指す）
 * @return TCHAR*  ≠NULL:プロジェクトパスの文字列を返す(/fr1,2)/=NULL:データなし
 * @see 
 * @note 
*/
TCHAR* WINAPI IPSSGetProjectPath( 
							void *pHandle ) // 部品ハンドル
{
	if(!pHandle) {
		return NULL;
	}
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	
	return pprgGlobal->getprojectdatapath();
}


/**
 * ローカルデバイスの登録を行う関数です。\n
 * ローカルデバイス構造体にアドレスをセットし初期化する。
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_USER_DLL構造体のポインタを指す）
 * @param PNUM_NUM_RUN pnumrV \n
 *         O: ローカルデバイス番号格納用構造体のポインタ
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス構造体
 * @return なし
 * @see 
 * @note 
*/
void WINAPI IPSSDeviceAdr2Local(
						void *pHandle, // 部品ハンドル
						PNUM_NUM_RUN pnumrV, // ローカルデバイス番号格納用
						PADDRESS_NUM paddressV, int nDataType ) // アドレス
{
	if(!pHandle) {
		return ;
	}
	ASSERT(pHandle != NULL);
	ASSERT(pnumrV != NULL);

	PNLAdr2Local( &pnumrV->wLocalNum, paddressV, ((PANEL_USER_DLL*)pHandle)->getcliInfo_nCM(),
		((PANEL_USER_DLL*)pHandle)->getcliInfo_pulCount(), ((PANEL_USER_DLL*)pHandle)->getcliInfo_pulSize(),
		((PANEL_USER_DLL*)pHandle)->getprgGlobal(), ((PANEL_USER_DLL*)pHandle)->getcliInfo_prmVal(),
		((PANEL_USER_DLL*)pHandle)->getcliInfo_pemhLocal(), nDataType );
}

/**
 * ローカルデバイスの登録個数をカウントする関数です。\n
 * ローカルデバイスの場合、登録個数をカウントする。
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_USER_DLL構造体のポインタを指す）
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス構造体
 * @return なし
 * @see 
 * @note 
*/
void WINAPI IPSSCountLocalDev(
								void *pHandle, // 部品ハンドル
								PADDRESS_NUM paddressV) // 通信アドレス
{
	WORD *pwNum;

	if(!pHandle) {
		return ;
	}
	ASSERT(pHandle != NULL);
	ASSERT(paddressV != NULL);

	pwNum = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getlocaldevnum();
	if( IPSSIsLocalAddress( paddressV->nType ) ){
// 2006.01.30	[NSV660]nCmNoはマルチベンダ以外で使用不可
//		pwNum[paddressV->data.localdevDev.nCmNo]++;
		pwNum[0]++;
	}else if( IsTagDevice( paddressV->nType ) ){
		pwNum[0]++;
	}
}

/**
 * NUM_NUM_RUNデータにモニタした結果（ローカルバイス値）をセットする関数です。\n
 * ADDRESS_NUMで指定した共有メモリ・ローカルデバイス値をNUM_NUM_RUNデータにセットする。
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_USER_DLL構造体のポインタを指す）
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス構造体
 * @return なし
 * @see 
 * @note 
*/
short WINAPI IPSSSetNumrData(
						void *pHandle, // 部品ハンドル
						PADDRESS_NUM paddressV, // 通信アドレス
						PNUM_NUM_RUN pnumrV,  // モニタ値格納用
						WORD wType) // データ型
{
	if(!pHandle) {
		return ;
	}
	ASSERT(pHandle != NULL);

	return PNLSetNumData( paddressV, pnumrV, ((PANEL_USER_DLL*)pHandle)->getprwGlobal(), wType);
}

/**
 * NUM_NUM_RUNデータの値を取得する関数です。 \n
 * PNLIsNumrData()関数の結果をそのまま返す。
 *
 * @param PNUM_NUM_RUN pnumrV \n
 *         I: 値を参照するNUM_NUM_RUNへのポインタ \n
 * @param void *pvData \n
 *         O: 値を格納するバッファ \n
 *
 * @return short 0以上:データ型(0:未設定) / -1:無効
 *
 * @see 各部品
 *
 */
short WINAPI IPSSIsNumrData(
						PNUM_NUM_RUN pnumrV,// 値を参照するNUM_NUM_RUNへのポインタ
						void *pvData)// 値を格納するバッファ
{
	return PNLIsNumrData( pnumrV, pvData);
}

// 機能		:	TYPE_LOCAL系(TYPE_LOCAL/LOCALL/LOCALLL)か判定
// 返り値	:	TRUE/FALSE
int WINAPI IPSSIsLocalAddress(unsigned short nType)
{
	return ( nType == TYPE_LOCAL || nType == TYPE_LOCALL || nType == TYPE_LOCALLL)? TRUE:FALSE; 
}

/**
 * ローカルデバイスかどうかの判定を行う関数です。\n
 * ADDRESS_NUMで指定した共有メモリ・ローカルデバイス値をNUM_NUM_RUNデータにセットする。
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_USER_DLL構造体のポインタを指す）
 * @param int PADDRESS_NUM paddressV \n
 *         I: アドレス構造体
 * @return int TRUE:ローカルデバイス/FASLE：ローカルデバイスでない
 * @see 
 * @note 
*/
int WINAPI IPSSIsLocalDevice(
					void *pHandle, // 部品ハンドル
					ADDRESS_NUM *aNum)	// アドレス情報
{
	return ( IPSSIsLocalAddress( aNum->nType ) || IsTagDevice( aNum->nType ) )? TRUE:FALSE; 
}

/**
 * NUM_NUM_RUNデータへ初期値を格納する関数です。\n
 * 
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_USER_DLL構造体のポインタを指す）
 * @param PNUM_NUM_RUN pnumrV \n
 *         O: モニタ値格納用構造体
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス構造体
 * @return int TRUE:ローカルデバイス/FASLE：ローカルデバイスでない
 * @see 
 * @note 
*/
void WINAPI IPSSDeviceAdrCopy2NumDefault(
								void *pHandle, // 部品ハンドル
								PNUM_NUM_RUN pnumrV, // モニタ値格納用
								PADDRESS_NUM paddressV) // 通信アドレス
{
	WORD *pwNum;

	ASSERT(pHandle != NULL);

	pwNum = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getlocaldevnum();
	/// APT05-043 不具合対応（ﾃﾞｰﾀﾛｸﾞﾀｽｸからﾓﾆﾀ登録は、初回必ず実行するため常にnDataValidは０にしておく
	PNLAdrCopy2NumDefault( pnumrV, paddressV, pwNum,0/*((PANEL_USER_DLL*)pHandle)->getdataValid()*/);
}

/**
 * $SB/$SWの先頭アドレスを返す関数です。\n
 * 
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_USER_DLL構造体のポインタを指す）
 * @param LONG *lCB \n
 *         O: ＄ＳＢ先頭アドレス
 * @param LONG *lCW \n
 *         O: ＄ＳＷ先頭アドレス
 * @return なし
 * @see 
 * @note 
*/
void WINAPI IPSSGetSystemAddress( void *pHandle, LONG *lCB, LONG *lCW )
{
	/* ＯＭＲＯＮでは、$SB,$SWを使用OFFSET=0から */
	*lCB = 0L;
	*lCW = 0L;
}

/**
 * 通信アドレス文字列取り出す関数です。\n
 * 
 * @param void *pHandle \n
 *         I: ハンドル（PPANEL_USER_DLL構造体のポインタを指す）
 * @param ADDRESS_NUM *addr \n
 *         Ｉ: アドレス構造体
 * @param TCHAR *szDev \n
 *         O: 通信アドレス文字列
 * @return なし
 * @see TrendSave()
 * @note ダミー（ＣＳＶ保存は、本体で行う）
*/
void WINAPI IPSSChangeDeviceString(
					void *pHandle,	// 部品ハンドル
					ADDRESS_NUM *addr,// 通信アドレス
					TCHAR *szDev, // 通信アドレス文字列
					int	size) // 通信アドレス文字列の文字長 2008.01.28
{
	szDev[0] = 0;
}

/**
 * time_tﾃﾞｰﾀをsystem timeへ変換する関数です。\n
 * 
 * @param time_t *t \n
 *         I: 変換時刻
 * @param LPSYSTEMTIME st \n
 *         O: 変換した時間
 * @return なし
 * @see TrendSave()
 * @note 
*/
void WINAPI IPSSTimeToSystemTime(time_t *t,LPSYSTEMTIME st)
{
	struct tm *tn;

	ASSERT(st != NULL);

	tn = localtime(t);
	if(tn == NULL){
		memset(st,0,sizeof(SYSTEMTIME));
		return;
	}
	st->wYear = tn->tm_year+1900;
	st->wMonth = tn->tm_mon+1;
	st->wDayOfWeek = tn->tm_wday;
	st->wDay = tn->tm_mday;
	st->wHour = tn->tm_hour;
	st->wMinute = tn->tm_min;
	st->wSecond = tn->tm_sec;
	st->wMilliseconds = 0;
}

#define WORK4SUM_SIZE	1024
//(r)  0: OK
//    -1: no file
//    -2: open file error
//    -3: read error
//    -4: chaeck error
/* XXX */
#ifdef _LINUX
long CheckCheckSum(CHAR *pszFileName)	//CheckSum
#else /* _OS9000 */
long CheckCheckSum(_TCHAR *pszFileName)	//CheckSum
#endif /* _OS9000 */
{
	BYTE		bSum,bSumCode;
	PBYTE		pbBuf;
	FILE		*file = NULL;
	size_t		i,ret,fsize,j,frest;
	BYTE        bWork[WORK4SUM_SIZE];

#ifdef _LINUX
	if (access(pszFileName, 00) != 0) {
		return(-1);
	}
	file = fopen(pszFileName, "rb");
	if (file == NULL) {
		return(-2);
	}
#elif defined(_WIN32_WCE)
	if (waccess(pszFileName, 00) != 0) {
		return(-1);
	}
	file = wfopen(pszFileName, _FILE_LOAD_MODE_);
	if (file == NULL) {
		return(-2);
	}
#else
	/*if (_taccess(pszFileName, 00) != 0) {
		return(-1);
	}*/
	if (access((const char *)pszFileName, 00) != 0) {  //TBD
			return(-1);
		}
	file = /*_tfopen*/fopen((const char *)pszFileName, /*_FILE_LOAD_MODE_*/O_RDWR);  //TBD
	if (file == NULL) {
		return(-2);
	}
#endif /* _OS9000 */

	fseek(file, 0, FILE_END);	//FILE END
	fsize = ftell(file);

	fseek(file, 0, FILE_BEGIN);	//FILE TOP
	bSum = 0;
	for(i=0;i<(fsize-1)/WORK4SUM_SIZE;i++){
		ret = fread(bWork, WORK4SUM_SIZE, 1, file);
		if (ret != 1) {
			fclose(file);
			return(-3);
		}
		for(j=0;j<WORK4SUM_SIZE;j++)
			bSum += bWork[j];
	}
	frest = (fsize-1) % WORK4SUM_SIZE;
	if(frest != 0){
		ret = fread(bWork, frest, 1, file);
		if (ret != 1) {
			fclose(file);
			return(-3);
		}
		for(j=0;j<frest;j++)
			bSum += bWork[j];
	}
	ret = fread(&bSumCode, 1, 1, file);
	if (ret != 1) {
		fclose(file);
		return(-3);
	}
	fclose(file);
	//CHECK CHECK-SUM
	if (bSum != bSumCode) {
		TRACE3(("CheckCheckSum Error bSum=%04X,bSumCode=%04X\n"));
		return(-4);
	}

	return(0);
}
size_t WINAPI IPSSfread( void *buffer, size_t size, size_t count, FILE *fp)
{
	ASSERT(fp != NULL);
	ASSERT(buffer != NULL);

#ifdef _WIN32_WCE
	if( fp->fsize < (fp->fseekp+(size*count)))
		return(0);
	memcpy(buffer,&fp->fbuff[fp->fseekp],size*count);
	fp->fseekp += (size*count);
	return(count);
#else
	return(fread(buffer,size,count,fp));
#endif
}

#define SCREEN_CHANGE_NONE 		0
#define SCREEN_CHANGE_NORMAL 	1
#define SCREEN_CHANGE_HIGH 		2


void* IPSSGetAlarmData(void* pHandle)
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

	return pprgGlobal->getalarmdata();
}

int IPSSGetAlarmString( 
							void *pHandle,	//	部品ハンドル
							WORD wID,		//	アラーム番号
							WORD wLang,		//	言語番号
							TCHAR *pszString)	// 文字列格納バッファ
{
/* XXX */
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	if(pprgGlobal->isalarmmsg()){
		return pprgGlobal->alarmmsg(pHandle, wID, wLang, pszString);
	} else {
		return 0;
	}
}

/**
 * IPSSGetCurrentLanguage()
 * 現在の言語番号を取得する関数です
 * @param void* pHandle \n
 *         I: 部品ハンドル
 * @return int 言語番号
 * @see 
 * @note 
 * @todo 1. 2005.03.15 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
 *
 */
int IPSSGetCurrentLanguage( 
							void *pHandle ) // 部品ハンドル
{
	ASSERT(pHandle != NULL);

	return ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getlanguage();
}


short IPSSGetMemData(
	  				void *pHandle,			// 部品ハンドル
	  				PADDRESS_NUM paddressV, // 通信アドレス
	  				void *pVal,				// モニタ値格納用
	  				long lPoints,			// データ点数
	  				long lOffset,			// Offset address
					int nDataType,
					bool noRetry)
{
	return 0;
}

int WINAPI IPSSPnlCommandButton(
					void *pHandle,  // 部品ハンドル
					int nAction,    // 動作タイプ
					int nNewPage)	// 新しいページ
{
	return 0;
}

int WINAPI IPSSVsmSetCWWord(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス
					WORD wData, // 書込み値
					int nPC) // 接続PC番号
{
	return 0;
}

int PNLCnvIndirectBcdBinLong(void *pprg, int nType, int nCnvType, void *pNum)
{
	return 0;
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
	return 0;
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
	return 0;
}

/*
 * ＰＴメモリへのワード単位一括書込みを行う関数です。
 * $B/$Wの32768～65535をシステム専用領域としているため範囲チェックを追加\n
 * 先頭アドレスが32767以下の場合で書込み最終アドレスが32768以上になる場合は\n
 * 書込み範囲異常とする\n
 * 　$Wの範囲チェックは本関数内で行なう\n
 * 　$Bの範囲チェックはWriteDevice関数内で行なう\n
 *   ($Bで複数点指定されるのはWriteDevice関数経由で処理される場合のみ)\n
 *
 * @param ULONG ulType \n
 *      	I: ＰＴメモリ種別（$B=0,$W=1,$SB=2,$SW=3,$L=4,$TR=5） \n
 * @param ULONG ulTop \n
 * 			I: 先頭アドレス（０～65535） \n
 * @param ULONG ulNum \n
 * 			I: 要素数（０～65535） \n
 * @param PSHORT psSend \n
 * 			I: 書込みデータバッファのポインタ \n
 *
 * @return	SHORT	-1 : 書込み異常（エラーメッセージ表示有り）\n
 * @return			 0 : 書込み異常（エラーメッセージ表示無し）\n
 * @return			他 : 正常終了（書込みバイト数）\n
 *              
 * @see VLA_ExSendMsg()
 * @todo 1. 2004.03.23 NSV6:$HB/HW追加
 * @todo 2. 2005.10.07 NSV627:GB/GW追加
 *
 */

SHORT WINAPI VLA_EvntWrite(ULONG ulType,ULONG ulTop, ULONG ulNum,
                PSHORT psSend)
{
	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * １行分のCSV文字列から１単語を取り出します。 \n
 * @param char *cBuf \n
 *      	I:CSV文字列１行分（マルチバイト）\n
 * @param long *lHead \n
 * 			I/O:取り出す位置, return時には次に取り出す位置を返す \n
 * @param WCHAR *wWord \n
 * 			O:１単語（マルチバイト） \n
 *
 * @return TRUE  : 正常完了 \n
 * @return FALSE : パラメータ異常 \n
 *              
 * @see LoadDBlockFile() \n
 *
 */
BOOL GetOneWord(char *cBuf,long *lHead,char *cWord)
{
	long	i;
	int		j;
	BOOL	bWithMark = FALSE;

	/* 文字列取得開始位置設定 */
	if( (cBuf==NULL) || (lHead==NULL) || (cWord==NULL) ){
		return FALSE;
	}

	/* 文字列取得開始位置設定 */
	if(*lHead >= (int)strlen(cBuf)){ return FALSE; }
	i = *lHead;

	/* 先頭が["](0x0022)の時は文字列マークをON */
	if(cBuf[i] == '"'){
		i++;
		bWithMark = TRUE;
	}

	/* [,](0x002c)を区切りとする。但し["]で囲われた[,]は区切りとしない */
	for(j=0;i<(int)strlen(cBuf) && j<STRING_MAX_CHAR;i++,j++){
		if(cBuf[i] == '"'){
			if(cBuf[i+1] != '"'){
				if(!bWithMark) return FALSE;
				i++;
				break;
			} else {
				i++;
			}
		}
		if(cBuf[i] == ','){
			if(!bWithMark)	break;
		}
		if(cBuf[i]==0x0d || cBuf[i]==0x0a){	// 2000.2.19
			if(!bWithMark){ break; }
			cBuf[i] = 0x0020;
		}
		cWord[j] = cBuf[i];
	}

	/* V200-139 最大文字オーバーの時は「,」まで読み飛ばす 2002.02.07 T.Shimizu */
	if ( j == STRING_MAX_CHAR && cBuf[i] != ',' ){
		for( ; i<(int)strlen(cBuf) ; i++ ){
			if(cBuf[i] == ','){
				break;
			}
		}
	}

	/* 文字列の最後にNULLをセットして先頭を[,]分ずらしてから終了 */
	cWord[j]=0;
	*lHead = i+1;
	return TRUE;
}

int PNLGetPrivateProfileString( const char* section, const char* entry, const char* def, char* buf, int len, const char* filename )
{
	return GetPrivateProfileString( section, entry, def, buf, len, filename );
}

/**
*   履歴データ保存処理
*
* @param	 void 		*pHandle 		I:部品ハンドル
* @param	 short		nType	 		I:保存内容\n
*										0=ｱﾗｰﾑ履歴, 1=ｲﾍﾞﾝﾄ履歴, 4=操作ﾛｸﾞ, 5=ﾏｸﾛｴﾗｰﾛｸﾞ   \n
*										1000=ｱﾗｰﾑ履歴を$Lに保存(Head除く), 1001=ｲﾍﾞﾝﾄ履歴を$Lに保存(Head除く) \n
*										1002=ｱﾗｰﾑ履歴を$Lに保存(Head含む), 1003=ｲﾍﾞﾝﾄ履歴を$Lに保存(Head含む) \n
*
* @return	int 0:成功, 0以外:失敗
*
* @note NSV62	ｱﾗｰﾑ･ｲﾍﾞﾝﾄ履歴の$L保存でHeadを含めて全て保存するｵﾌﾟｼｮﾝを追加
*/
int WINAPI IPSSSaveDataLog(
						void *pHandle,		// 部品ハンドル
						short nType)		//(i) 0:alarm log 2:event log 4:operation log 5:macro error log
											//    1000/1002:alarm SRAM save
											//    1001/1003:event SRAM save
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	switch(nType){
	case 0:
		if(pprgGlobal->isalarmsave())
			return pprgGlobal->alarmsave(pHandle, 0);
		break;
	case 2:
		if(pprgGlobal->isalarmsave())
			return pprgGlobal->alarmsave(pHandle, 1);
		break;
	case 4:
		return 0;		// TrendProcから操作ログ保存なしなのでダミー
		break;
	case 5:
		return 0;		// TrendProcからマクロログ保存なしなのでダミー
		break;
	case -1:
		if(pprgGlobal->isalarmsave()){
			return pprgGlobal->alarmsave(pHandle, -1);
		}
		break;
#ifdef _LINUX	// 00.9.28 K.Konomi Alarm SRAM save用に追加
	case 1000:
	case 1001:
	case 1002:	// NSV62
	case 1003:	// NSV62
		if(pprgGlobal->isalarmsave())
			return pprgGlobal->alarmsave(pHandle, nType);
		break;
#endif
	}
	return -1;
}
// 機能		:	NUM_NUM_RUNデータの有効／無効を確認
//
// 返り値	:	1:有効(設定なし)
//				0:無効
//
// 機能説明	:	NUM_NUM_RUNデータの有効／無効を確認します。
//
// @note	:	[APT11-054] 修正箇所で必要なため追加
//
WORD WINAPI IPSSIsNumrValid(
						PNUM_NUM_RUN pnumrV)// 値を参照するNUM_NUM_RUNへのポインタ
{
	return PNLIsNumValid(pnumrV);
}
