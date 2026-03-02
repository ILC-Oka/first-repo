//	@(h) OnEvent.cpp

#include "partscommoninclude.h"
#include "StructWordBtn.h"
#include "WordBtnRun.h"
#include "RCDLLH.h"
#include "ProtUserFuncRun.h"
#include"brighter.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define IPW_PTCONFIG					4003	/* PT動作設定 */
// 表示中のベース画面がシステムメニュー：ＰＴ動作設定画面かどうかを返す
inline bool isBasePage_PTConfig(PPANEL_RUN_GLOBAL pprgGlobal){
	if ( NULL == pprgGlobal->getchildrunwindow(0) ){
		return	false;
	}
	return	(IPW_PTCONFIG == pprgGlobal->getchildrunwindow(0)->getcrntpage());
}

extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
static DMOD_BKL_LED*	pBKL_LED = NULL;					//	BRIGHTERとの共有データモジュールへのリンクポインタ
extern error_code hw_ck_backlight_bright200(ULONG);
extern error_code	hw_ck_backlight_bright_3( ULONG step3 );
extern long 	GetSystemInitValue( int nkey );
/**
 * BCDデータをBINに変換する関数です。\n
 *   数値格納形式を考慮し変換する。\n
 *   nType==0ならBCD変換しない
 *
 * @param int	nType \n
 *         I:   BCD変換を行うかどうかのフラグ
 * @param int	nDataType \n
 *         I:   格納形式(0:INT/1:UINT/2:DINT/3:UDINT/4:float/5:BCD2符号なし1ﾜｰﾄﾞ/6:BCD2符号なし2ﾜｰﾄﾞ/7:BCD1符号付き1ﾜｰﾄﾞ\n
 *				/8:BCD1符号付き2ﾜｰﾄﾞ/9:BCD2符号付き1ﾜｰﾄﾞ/10:BCD2符号付き2ﾜｰﾄﾞ) \n
 * @param PNUM_NUM_RUN 	pnumrVal \n
 *         I: 変換元のNUM_NUM_RUNデータ  \n
 * @param short	*fErr \n
 *         O: 変換結果(0=OK/1:NG)
 *
 * @return	long BINﾃﾞｰﾀ
 *
 * @see	EventParts
 *
 * @note NSV5BCD対応:Ver5.0以降のﾃﾞｰﾀ時のみ呼び出される\n
*/
long BcdGetNumrLong(int nType, WORD nDataType, NUM_NUM_RUN nnrVal, SHORT *fErr)
{
	long	lVal=0;
	short	nSign = 0;		// 符号
	short	nFlag = 0;		// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:1ﾋﾞｯﾄ)

	// タイプ毎で増減する値＋モニタ値しておく
	switch ( nnrVal.nType ) {
	case TYPE_WORD	:
		if(nType){
			// モニタ値
			if((nDataType==IPSS_NUM_SEL_BCD1S)	||	/* 7:符号付きBCD(F) */
				(nDataType==IPSS_NUM_SEL_BCD2S)) {	/* 9:符号付きBCD(1) */
				nSign = 1;
				if((nDataType==IPSS_NUM_SEL_BCD2S)) {	/* 9:符号付きBCD(1) */
					nFlag = 1;
				}
			}
			lVal=IPSSConvBcd2Bin(nnrVal.data.wData,// BCD ﾃﾞｰﾀ
								nSign, 			// 符号
								nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
								fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
								4);				// 整数部桁
			if( *fErr ) { return 0; }
		} else {
			lVal = (long)nnrVal.data.wData;
		}
		break;
	case TYPE_ULONG:
		if(nType){
			// モニタ値
			if((nDataType==IPSS_NUM_SEL_BCD1SL)	||	/* 8:符号付きBCD2ﾜｰﾄﾞ(F) */
				(nDataType==IPSS_NUM_SEL_BCD2SL)) {	/* 10:符号付きBCD2ﾜｰﾄﾞ(1) */
				nSign = 1;
				if((nDataType==IPSS_NUM_SEL_BCD2SL)) {	/* 10:符号付きBCD2ﾜｰﾄﾞ(1) */
					nFlag = 1;
				}
			}
			lVal=IPSSConvDBcd2Bin(nnrVal.data.ulData,// BCD ﾃﾞｰﾀ
								nSign, 			// 符号
								nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
								fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
								8);				// 整数部桁
			if( *fErr ) { return 0; }
		} else {
			lVal = (long)nnrVal.data.ulData;
		}
		break;
	case TYPE_SHORT	:
		if(nType){
			// モニタ値
			if(nDataType==IPSS_NUM_SEL_BCD2S) {	/* 10:符号付きBCD2ﾜｰﾄﾞ(1) */
				nFlag = 1;
			}
			lVal=IPSSConvBcd2Bin(nnrVal.data.sData,			// BCD ﾃﾞｰﾀ
								1, 				// 符号
								nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:1ﾋﾞｯﾄ)
								fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
								4);				// 整数部桁
			if( *fErr ) { return 0; }
		} else {
			lVal = (long)nnrVal.data.sData;
		}
		break;
	case TYPE_LONG	:
		if(nType){
			// モニタ値
			if(nDataType==IPSS_NUM_SEL_BCD2SL) {	/* 10:符号付きBCD2ﾜｰﾄﾞ(1) */
				nFlag = 1;
			}
			lVal=IPSSConvDBcd2Bin(nnrVal.data.lData,// BCD ﾃﾞｰﾀ
								1, 				// 符号
								nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:1ﾋﾞｯﾄ)
								fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
								8);				// 整数部桁
			if( *fErr ) { return 0; }
		} else {
			lVal = (long)nnrVal.data.lData;
		}
		break;
	default:
		// 値が無効
		*fErr = 1;
		return 0;
	}
	*fErr = 0;
	return lVal;
}

/**
 * ワードボタン上下限検査処理を行う関数です。\n
 *   BCDの数値格納形式を考慮し検査を行う。\n
 *
 * @param void   *pHandle \n
 *         I: 部品ハンドルのポインタ(未使用)  \n
 * @param int	nDataType \n
 *         I:   格納形式(5:BCD2符号なし1ﾜｰﾄﾞ/6:BCD2符号なし2ﾜｰﾄﾞ/7:BCD1符号付き1ﾜｰﾄﾞ/8:BCD1符号付き2ﾜｰﾄﾞ/9:BCD2符号付き1ﾜｰﾄﾞ/10:BCD2符号付き2ﾜｰﾄﾞ) \n
 * @paramPNUM_NUM 		pnumInp \n
 *         I/O: 変換した値を返す数値共用体データのポインタ  \n
 *         (nInc=1の時、関数から戻る時INC/DECされた値が入る)  \n
 *         (nInc=2の時、Popupﾒﾆｭｰの設定値が入る)  \n
 * @param ADDRESS_NUM 	addrVal \n
 *         I: アドレス構造体データ(TYPE=TYPE_LOCAL/TYPE_LOCALLの時BCD変換不要)  \n
 * @param PNUM_NUM_RUN 	pnumrVal \n
 *         I: nInc=0の時、変換元のNUM_NUM_RUNデータ  \n
 *         I: nInc=1の時、INC/DECする場合のNUM_NUM_RUNデータ  \n
 * @param ADDRESS_NUM 	addrUpper \n
 *         I: 下限値アドレス構造体データ(TYPE=TYPE_LOCAL/TYPE_LOCALLの時BCD変換不要)  \n
 * @param PNUM_NUM_RUN 	pnumrUpper \n
 *         I: 上限値データが入ったNUM_NUM_RUNデータ  \n
 * @param ADDRESS_NUM 	addrUnder \n
 *         I: 下限値アドレス構造体データ(TYPE=TYPE_LOCAL/TYPE_LOCALLの時BCD変換不要)  \n
 * @param PNUM_NUM_RUN 	pnumrUnder \n
 *         I: 下限値データが入ったNUM_NUM_RUNデータ  \n
 * @param ADDRESS_NUM 	addrInc \n
 *         I: 増減値アドレス構造体データ(TYPE=TYPE_LOCAL/TYPE_LOCALLの時BCD変換不要)  \n
 * @param PNUM_NUM_RUN pnnrInc \n
 *         I: NULL=INC/DECなし／NULL≠INC/DECあり)  \n
 * @param int nInc \n
 *         I: 0=直値/1=INC/DEC/2=Popupﾒﾆｭｰ  \n
 *
 * @return	short 1:成功 / 0:値が無効 /-1:データ型範囲上限オーバー/-2:データ型範囲下限オーバー/-3:パラメータ異常
 *
 * @see	EventParts
 *
 * @note NSV5BCD対応:Ver5.0以降のﾃﾞｰﾀ時のみ呼び出される\n
*/
static short BcdRangeCheck(void *pHandle, unsigned short nDataType, PNUM_NUM pNum, 
						ADDRESS_NUM *addrVal,   NUM_NUM_RUN nnrVal,
						ADDRESS_NUM *addrUpper, NUM_NUM_RUN nnrUpper,
						ADDRESS_NUM *addrUnder, NUM_NUM_RUN nnrUnder,
						ADDRESS_NUM *addrInc,	NUM_NUM_RUN nnrInc, 
						int nInc)
{
	short nRet=0;
	double dVal,dUpper, dUnder;
	NUM_NUM numInp;
	short 	fErr = 0;
	BOOL	fBcdVal=1;
	short	nFlag = 0;		// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:1ﾋﾞｯﾄ)

	// 増加減データがある場合、格納形式毎に値を増加減しておき
	if ( nInc == 0 ) {
		// 直値のときは、書き込む値をBCD変換するかどうか判断する
		if( IPSSIsLocalDevice( pHandle, addrVal ) ){
			// 間接指定なのでBCD変換なし
			fBcdVal = 0;
		} else {
			// 直接指定なのでBCD変換する
			fBcdVal = 1;
		}
	} else if (nInc==2) {
		// Popupメニューの場合、
		memcpy(&nnrVal,pNum,sizeof(NUM_NUM));		// Popupﾒﾆｭｰの設定値をNUM_NUM_RUNにコピーする
	} else {
		// タイプ毎で増減する値＋モニタ値しておく(増加減時は、データを符号付きで扱う)
		switch ( nnrInc.nType ) {
		case TYPE_WORD:			// WORD(unsigned short)型
		case TYPE_SHORT:		// short型
			if( IPSSIsLocalDevice( pHandle, addrVal ) ){
				// 増減値が間接指定
				if((nDataType==IPSS_NUM_SEL_BCD2S)|| 	//10:符号付きBCD1ﾜｰﾄﾞ(1)
				   (nDataType==IPSS_NUM_SEL_BCD2)) {	// 5:BCD1ﾜｰﾄﾞ
					nFlag = 1;							// 上位1ﾋﾞｯﾄを符号と見る
				}
				nnrVal.data.sData=IPSSConvBcd2Bin(nnrVal.data.sData,// BCD ﾃﾞｰﾀ
										1, 				// 符号
										nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
										&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
										4);				// 整数部桁
				if( fErr ) { return 0; }
			}
			if(nDataType==IPSS_NUM_SEL_BCD2S){ 	//10:符号付きBCD1ﾜｰﾄﾞ(1)
				nFlag = 1;
			} else {
				nFlag = 0;
			}
			nnrInc.data.sData=IPSSConvBcd2Bin(nnrInc.data.sData,// BCD ﾃﾞｰﾀ
									1, 				// 符号
									nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
									&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
								        4);				// 整数部桁
			if( fErr ) { return 0; }
			nnrVal.nType = TYPE_SHORT;
			nnrVal.data.sData += nnrInc.data.sData;
			break;
		case TYPE_ULONG:		// unsigned long型
		case TYPE_LONG:			// long型
			if( IPSSIsLocalDevice( pHandle, addrVal ) ){
				// 増減値が間接指定
				if((nDataType==IPSS_NUM_SEL_BCD2SL) ||	// 10:符号付きBCD2ﾜｰﾄﾞ(1)
				   (nDataType==IPSS_NUM_SEL_BCD2L)) {	// 6:BCD2ﾜｰﾄﾞ
					nFlag = 1;							// 上位1ﾋﾞｯﾄを符号と見る
				}
				nnrVal.data.lData=IPSSConvDBcd2Bin(nnrVal.data.lData,// BCD ﾃﾞｰﾀ
							1, 				// 符号
							nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
							&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
							8);				// 整数部桁
				if( fErr ) { return 0; }
			}
			if(nDataType==IPSS_NUM_SEL_BCD2SL) {	// 10:符号付きBCD2ﾜｰﾄﾞ(1)
				nFlag = 1;
			} else {
				nFlag = 0;
			}
			nnrInc.data.lData=IPSSConvDBcd2Bin(nnrInc.data.lData,// BCD ﾃﾞｰﾀ
								1, 				// 符号
								nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:11ﾋﾞｯﾄ)
								&fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
								8);				// 整数部桁
			if( fErr ) { return 0; }
			nnrVal.nType = TYPE_LONG;
			nnrVal.data.lData += nnrInc.data.lData;
			break;
		default:
			// 値が無効
			return 0;
		}
	}

	// 上下限検査用元データを取得する
	if ( fBcdVal ) {
		dVal = IPSSIsNumrDouble(&nnrVal);			// 上下限検査用に変換する前の値取得
	} else {
		dVal = BcdGetNumrLong(1, nDataType, nnrVal, &fErr);
		if( fErr ) { return 0; }
       }

	// 上限値を取得する
	if( IPSSIsLocalDevice( pHandle, addrUpper ) ){
		// 間接指定なのでBCD変換なし
		dUpper = BcdGetNumrLong(1, nDataType, nnrUpper, &fErr);
		if( fErr ) { return 0; }
	} else {
		// 直接指定なのでそのまま取得
		dUpper = IPSSIsNumrDouble(&nnrUpper);		// 上下限検査用に変換する前の値取得
	}

	// 下限値を取得する
	if( IPSSIsLocalDevice( pHandle, addrUnder ) ){
		// 間接指定なのでBCD変換なし
		dUnder = BcdGetNumrLong(1, nDataType, nnrUnder, &fErr);
		if( fErr ) { return 0; }
	} else {
		// 直接指定なのでそのまま取得
		dUnder = IPSSIsNumrDouble(&nnrUnder);		// 上下限検査用に変換する前の値取得
    }

	// 上下限を検査する
	if(dVal > dUpper) {
		return -1;		// 上限値オーバー
	} else if(dVal < dUnder) {
		return -2;		// 下限値オーバー
	}

	// 上下限検査がOKなので元データを直値の場合のみ格納形式で変換しNUM_NUM構造体に返す
	if ( fBcdVal ) {
		// 直値なのでBCD変換する
		if( (nRet=IPSSNumericalForm(pHandle,nDataType, &nnrVal, &numInp)) < 1 ) {
			// 値が無効
			return nRet;
		}
	} else {
		// 間接指定したモニタ値なのでそのまま
		memcpy(&numInp, &nnrVal,sizeof(NUM_NUM));	// NUM_NUMをコピーする
	}
	memcpy(pNum, &numInp,sizeof(NUM_NUM));		// 変換したNUM_NUMをコピーする

	return 1;
}


/**
* ワードボタンで必要なイベント処理実施\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア
*								[wParam=IPPI_EVENT_PRECHECK]\n
*								  1:イベント処理する\n
*								 11:イベント処理する・タッチ音off\n
*								[wParam=IPPI_EVENT_PRECHECK以外]\n
*								  0:正常終了
*								 10:正常終了・アドレス書き込み有り
*								 -1:パスワードNG\n
*								 -2:書き込み確認で「いいえ」選択\n
*								 -3:アドレス書き込み失敗\n
*								 -4:上限値オーバー\n
*								 -5:下限値オーバー\n
*
* @return	BOOL : 常にTRUE
*
* @see	PBW_IPPIOnEvent
*
* @todo 1. 2003.11.19 NSV6:ON残り対策(IPPI_EVENT_PAGECHANGE/IPPI_EVENT_FRAMECHANGE/IPPI_EVENT_COMPULSIVEOFFｲﾍﾞﾝﾄ要求対応)
* @todo 2. 2003.12.10 NSV6:ON残り対策(OFF時ﾏｸﾛでｴﾗｰが発生した場合凹状態を戻して抜ける)
* @note Ver5.0以降のﾃﾞｰﾀ時、数値格納形式を考慮する。\n
*/
/* XXX */
static BOOL EventParts( 
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON2_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON2_RUN)pMem;
	short nPassword;
	RECT rBounds, rectFrame;
	int iRet;
	ULONG ulTemp = 0;
	WORD wOffNoWrite=0;
	long *lRet;
	NUM_NUM aNum;
	AGSWINDOW_SYS *agsGS = NULL;
#ifdef _LINUX
	static void *pHandle1;		// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
	static int wParam1;			// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
	float f;
	TCHAR szStr[257];
	CHAR szMulti[128+1];
	RECT rDraw;					// 押下時描画範囲
	rect rClip;					// 押下時クリップ範囲
#endif
	ASSERT(pResult != NULL);

	lRet = (long *)pResult;
	*lRet = 0;
	if(!partsData->nCommOK)			// 00.8.10 通信後にイベントを有効にするため
		return TRUE;
	//	入力許可を確認
	if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 0)
		return TRUE;									//	無効時
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&partsData->numrCtrlInput,partsData->nIndirectInput) == 0 ){
		if( wParam==IPPI_EVENT_COMPULSIVEOFF ){			// 強制OFFは入力禁止でも可
			;
		}else{
			return TRUE;								//	入力禁止中
		}
    }
	if(wParam == IPPI_EVENT_PRECHECK){
		/* タッチ音を鳴らさない指定のチェック 2003.02.25 */
		if( partsData->bTouchBeepOff ){
			*lRet = PRECHECK_BEEPOFF;
		} else {
		*lRet = 1;
		}
		return TRUE;		// 入力は受け付ける時
	}

	/// 2003.07.28 [NSV5]機能改善ﾃﾞﾊﾞｯｸﾞ時発見不具合対応(ﾌﾚｰﾑ切換した場合、ﾎﾞﾀﾝが引っ込んだままになる件対策)
	/// todo 1.ON残り対策 強制OFFの場合ｽﾃｰﾀｽをOFFにする
	switch(wParam) {
	case IPPI_EVENT_FRAMECHANGE:			// フレーム切り替え発生
	case IPPI_EVENT_PAGECHANGE:				// ページ切り替え発生
	case IPPI_EVENT_COMPULSIVEOFF:			// 強制OFFイベント発生
		if( partsData->nState ){			// todo 2005.01.06:APT04-149不具合修正
			partsData->nState = 0;		    // 0:ボタンOFF状態にする
			partsData->nChanged = 1;	    // ボタンＯＦＦを表示させる
		}
		return TRUE;
	default:
		break;
	}

	//	パスワード確認
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY )
	{
		nPassword = partsData->nPassword;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	パスワードも登録がある
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
#ifdef _LINUX		// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
			pHandle1 = pHandle;
			wParam1 = wParam;
#endif
			if ( IPSSInputPassword(pHandle,	nPassword,
									&rBounds, &rectFrame) != 1 )
			{
				lRet = (long *)pResult;
				*lRet = -1;
				return TRUE;						//	パスワード間違え
			}
#ifdef _LINUX		// 00.10.9 K.Konomi Password入力後に値がずれるのでset
			pHandle = pHandle1;
			wParam = wParam1;
#endif
		}
	}
	if(partsData->szLibName[0]){
		iRet = 1;
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		switch(wParam){
		case IPPI_EVENT_MOUSE_ON:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,(TCHAR *)partsData->szLibName,0);
			break;
		case IPPI_EVENT_MOUSE_OFF:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_OFF_EVENT,(TCHAR *)partsData->szLibName,0);
			break;
		case IPPI_EVENT_HOT_KEY:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_KEY_EVENT,(TCHAR *)partsData->szLibName,0);
			break;
		}
		if(iRet != 1){
			return TRUE;
		}
	}

	PPANEL_RUN_GLOBAL			pprgGlobal		= NULL;
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	short TR126_val, TR132_val;

	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY ){
	} else if (wParam == IPPI_EVENT_MOUSE_OFF){
		if(partsData->nMacroOff && partsData->dMacro[1][1].ulByteSize > 0){
			VLA_EvntRead( SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &TR132_val );
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[1][1],0,0,IPSS_MACRO_CLICK_OFF,NULL);
			if(iRet != 0){
				///todo 2. ON残り対策
				partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
				partsData->nChanged = 1;
				return TRUE;
			}
			else if (iRet==0 && isBasePage_PTConfig( pprgGlobal))
			{
				VLA_EvntRead( SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &TR126_val );
				if( TR126_val== 0)
				{
					short level_3;
					VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT, 1, &level_3 );
					VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_BRIGHT32, 1, &level_3);
					short timer = 30;
					VLA_EvntWrite(SMEM_OM_SYS, AD_BKLIGHT32_RCVRY_CNT, 1, &timer);
				}
//====================================================
// [NSV3 Porting] changes for brightness rollback
//====================================================
#ifdef _LINUX
				else if(TR126_val== 1 && GetSystemInitValue(47)==0 && TR132_val==0)
				{
					short level_3, nNum;
					VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT, 1, &level_3 );
					VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_BRIGHT32, 1, &level_3);
					if (level_3 == 1){
						nNum = BKL_LED_BRIGHT_LOW;
					}else if (level_3 == 3){
						nNum = BKL_LED_BRIGHT_MID;
					}else{
						nNum = BKL_LED_BRIGHT_HIGH;
					}
					VLA_EvntWrite(SMEM_OM_SYS, AD_BKLIGHT32, 1, &nNum);
#endif
				}
			}
		}
	}
	//	マウスイベントなら凸凹表示変更のため再描画
	//	キーイベントは表示上無視
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_MOUSE_OFF){
		if( wParam == IPPI_EVENT_MOUSE_ON )
			partsData->nState = 1;		        //  1:ボタンON状態(ラン)
		else if( wParam == IPPI_EVENT_MOUSE_OFF )
			partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)

		//  NSV5:制御フラグＢ接対応
		if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1 &&
			 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
			partsData->nChanged = 1;				//	変化フラグON
			IPSSGenifaGetAgs( pHandle, &agsGS );
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			// 2003.07.02 NSV5 5437不具合対応(IPSSDispAllPage→IPSSDispAllPageRect)
			/* NSV6:タッチした時に押下状態を示すために再描画を行う             */
			/*      直値の場合は押下色表示をしないので変更の再描画まかせで良い */
			/*      その他の場合は転送時間がかかるため性能は若干落ちる         */
			if( partsData->nType!=0 ){
				IPSSOffsetRect( &rBounds, &rDraw, &rectFrame );
				set_rect( &rClip, (short)rDraw.left, (short)rDraw.top, (short)rDraw.right, (short)rDraw.bottom );
				clip_rect( agsGS, &rClip );
				GsLockDctx( agsGS, 1, (short)rDraw.left, (short)rDraw.top, (short)(rDraw.right-rDraw.left), (short)(rDraw.bottom-rDraw.top) );
				IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame,0);
				GsUnlockDctx( agsGS );
			}
		}
	}

	//	確認ダイアログ
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY )
	{
		if(partsData->nType == 2){	// POP UP
			int i,nCnt,nTb[MAX_POPUP_MENU],nSize;
			int nCurLang = IPSSGetCurrentLanguage(pHandle);
			LPCTSTR szItem[MAX_POPUP_MENU];
			nSize = partsData->nPopUpListNum;
			if(nSize <= 0) return TRUE;		// no data
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );

			for(i=0,nCnt=0;i<nSize;i++){
				if(partsData->pPopMenu[i+nCurLang*nSize].nVal.nType != TYPE_NON){
					nTb[nCnt] = i;
					szItem[nCnt++]=(LPCTSTR)&partsData->pPopMenu[i+nCurLang*nSize].szItem[0];
				}
			}
			if(nCnt ==0){	// no data
				return TRUE;
			}
			iRet = IPSSPopUpMenu(pHandle,nCnt,partsData->nDirection,szItem,&rBounds,&rectFrame);
			if(iRet < 0){
				/* APT01-181 ポップアップメニュー表示失敗時は凸表示とする 2002.04.02 T.Shimizu */
				partsData->nState = 0;					// ボタン凸状態にする
				partsData->nChanged = 1;				//	変化フラグON
				return TRUE;	// canceled
			}
			memcpy(&aNum,&partsData->pPopMenu[nTb[iRet]+nCurLang*nSize].nVal,sizeof(NUM_NUM));		// iRet番目のデータを書き込む
			aNum.nValid = 1;
			aNum.nNum = 1;		//定数即値
		}
		if ( partsData->nConf == 1 )                 //  1:書込確認DIALOG表示 
		{
			iRet = 1;
			//	ユーザ確認をコール
			if(partsData->szLibName[0]){
				IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
				iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_CONFIRM,(TCHAR *)partsData->szLibName,0);
			}

			if ( iRet < 0 || iRet >= 2 )
			{
				return TRUE;								//	処理終了
			}
			if ( iRet == 1 ){
				/* XXX */
				if(partsData->wConfID > 0){
					if ( IPSSMsbConfirmID(pHandle, partsData->wConfID) != 1 ){
						*lRet = -2;
						partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
						partsData->nChanged = 1;				//	00.10.20 K.Konomi 変化フラグON
						return TRUE;
					}
				} else {
					//	デフォルトの確認
					if ( IPSSMsbYesNoID(pHandle, IDS_DO_WRITE) != 1 ){
						*lRet = -2;
						partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
						partsData->nChanged = 1;				//	00.10.20 K.Konomi 変化フラグON
						return TRUE;
					}
				}
			}
		}
		// 2000.2.8 確認ﾀﾞｲｱﾛｸﾞの後に実行
		if(partsData->nMacroOn && partsData->dMacro[0][1].ulByteSize > 0){	// 2000.2.15
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_CLICK_ON,NULL);
			if(iRet != 0) {
				///todo 2. ON残り対策
				partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
				partsData->nChanged = 1;
				return TRUE;
			}
		}
	}
	//	書き込み実施
	switch(wParam){
		case IPPI_EVENT_MOUSE_OFF:					//	マウスOFF
			return TRUE;							//	処理なし
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_HOT_KEY:
			break;
		default:
			return TRUE;
	}
	if ( IPSSIsNumrValid(&partsData->numrVal) == 0 )
		return TRUE;							//	値指定データ値が無効
	if ( IPSSIsNumrValid(&partsData->numrUVal) == 0 )
		return TRUE;							//	上限値指定データ値が無効
	if ( IPSSIsNumrValid(&partsData->numrLVal) == 0 )
		return TRUE;							//	下限値指定データ値が無効
	if(partsData->nType == 0 || partsData->nType==2){		// 直値書き込み or Popup
		// 2003.06.10 NSV5 V5BCDﾃﾞｰﾀは、格納形式が違うため別関数で検査する
		if (partsData->nBcdData && isnDataTypeBCD(partsData->nDataType) ) {
			// BCD
			int nRet=0;
 			nRet = BcdRangeCheck(pHandle, partsData->nDataType, &aNum, 
								&partsData->addressVal,	partsData->numrVal, 
								&partsData->addressUVal,partsData->numrUVal, 
								&partsData->addressLVal,partsData->numrLVal,
								&partsData->addressWrite,partsData->numrWrite, partsData->nType);
			switch ( nRet ) {
			case -1:
				*lRet = -4;		// 上限値オーバー
				break;
			case -2:
				*lRet = -5;		// 下限値オーバー
				break;
			case 1:
				break;
			default:
				return TRUE;							//	値指定データ値が無効
			}
		} else {
			// BCD以外の数値格納形式

			if(partsData->nType == 0){
				// 値セット（ポップアップメニュー選択の場合は、既に取得済み）
				memcpy(&aNum,&partsData->numrVal,sizeof(aNum));
			}

			switch(partsData->nAction){
			case 0:		// 1 byte or 2bytes
				if ( partsData->nDataType == IPSS_NUM_SEL_SINT ){
					// 1バイト幅・符号あり

					// 数値形式をSHORTに変換
					if ( (partsData->nType == 0) && (aNum.nNum == 0) ){	//間接指定時
						aNum.data.sData = (short)(char)IPSSIsNumrDoubleByte(&partsData->numrVal, TYPE_CHAR);
					}else{	//定数即値指定(直接指定 or POPMENU選択時)
						#ifdef CPU_BIGEND
						// ビッグエンディアンではワード上位バイトにバイト定数値が格納されている
						aNum.data.sData = aNum.data.cData;
						#endif
					}
					aNum.nType = TYPE_SHORT;

					// 書込値について上下限チェック
					if( aNum.data.sData > IPSSIsNumrDoubleByte(&partsData->numrUVal, TYPE_CHAR) ){
						*lRet = -4;		// 上限値オーバー
					}else if( aNum.data.sData < IPSSIsNumrDoubleByte(&partsData->numrLVal, TYPE_CHAR) ){
						*lRet = -5;		// 下限値オーバー
					}
				}else if ( partsData->nDataType == IPSS_NUM_SEL_USINT ){
					// 1バイト幅・符号なし

					// 数値形式をWORDに変換
					if ( (partsData->nType == 0) && (aNum.nNum == 0) ){	//間接指定時
						aNum.data.wData = (WORD)IPSSIsNumrDoubleByte(&partsData->numrVal, TYPE_BYTE);
					}else{	//定数即値指定(直接指定 or POPMENU選択時)
						aNum.data.wData = aNum.data.bData;
					}
					aNum.nType = TYPE_WORD;

					// 書込値について上下限チェック
					if( aNum.data.wData > IPSSIsNumrDoubleByte(&partsData->numrUVal, TYPE_BYTE) ){
						*lRet = -4;		// 上限値オーバー
					}else if( aNum.data.wData < IPSSIsNumrDoubleByte(&partsData->numrLVal, TYPE_BYTE) ){
						*lRet = -5;		// 下限値オーバー
					}
				}else{
					// 1ワード幅
					/* XXX */
					if(partsData->nSign){
						if(aNum.data.sData > partsData->numrUVal.data.sData )
							*lRet = -4;		// 上限値オーバー
						else if(aNum.data.sData < partsData->numrLVal.data.sData )
							*lRet = -5;		// 下限値オーバー
					} else {
						if(aNum.data.wData > partsData->numrUVal.data.wData )
							*lRet = -4;		// 上限値オーバー
						else if(aNum.data.wData < partsData->numrLVal.data.wData )
							*lRet = -5;		// 下限値オーバー
					}
				}
				break;
			case 1:		// 4bytes
				/* XXX */
				if(partsData->nSign){
					if(aNum.data.lData > partsData->numrUVal.data.lData)
						*lRet = -4;		// 上限値オーバー
					else if(aNum.data.lData < partsData->numrLVal.data.lData)
						*lRet = -5;		// 下限値オーバー
				} else {
					if(aNum.data.ulData > partsData->numrUVal.data.ulData)
						*lRet = -4;		// 上限値オーバー
					else if(aNum.data.ulData < partsData->numrLVal.data.ulData)
						*lRet = -5;		// 下限値オーバー
				}
				break;
			case 2:		// float
#ifdef _LINUX	// 00.10.18 K.Konomi floatについてハングする件を修正
				// [SAKAUE_2000_10_20]
				// [実数データとしてOKかどうかの判定を追加する]
				// [実数データとして認められない場合は0となり処理を続行する]
				/* XXX */
				memmove(&f, &aNum.data.fData, sizeof(float));
				_isnan_os9( &f );
				_stprintf(szStr,("%lf"),f);
				WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
				sscanf(szMulti,"%f",&aNum.data.fData);

				memmove(&f, &partsData->numrUVal.data.fData, sizeof(float));
				_isnan_os9( &f );
				_stprintf(szStr,("%lf"),f);
				WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
				sscanf(szMulti,"%f",&partsData->numrUVal.data.fData);

				memmove(&f, &partsData->numrLVal.data.fData, sizeof(float));
				_isnan_os9( &f );
				_stprintf(szStr,("%lf"),f);
				WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
				sscanf(szMulti,"%f",&partsData->numrLVal.data.fData);
#endif
				if(aNum.data.fData > partsData->numrUVal.data.fData)
					*lRet = -4;		// 上限値オーバー
				else if(aNum.data.fData < partsData->numrLVal.data.fData)
					*lRet = -5;		// 下限値オーバー
				break;
			}
		}
	} else if(partsData->nType == 1){	// INC/DEC
// T.Sota 2002/1/12 APT20-028 オーバーフロー対策 >>
		double d1,d2,dU,dL;
// T.Sota 2002/1/12 APT20-028 オーバーフロー対策 <<
		if ( IPSSIsNumrValid(&partsData->numrWrite) == 0 )
			return TRUE;							//	書き込み指定データ値が無効
		if (partsData->nBcdData && isnDataTypeBCD(partsData->nDataType) ) {
			// BCD
			int nRet=0;
 			nRet = BcdRangeCheck(pHandle, partsData->nDataType, &aNum, 
								&partsData->addressVal,	partsData->numrVal, 
								&partsData->addressUVal,partsData->numrUVal, 
								&partsData->addressLVal,partsData->numrLVal,
								&partsData->addressWrite,partsData->numrWrite, partsData->nType);
			switch ( nRet ) {
			case -1:
				if(partsData->nUwrap) {	//折り返し指定の場合は、エラーとせず下限値をセットする
					if( IPSSIsLocalDevice( pHandle, &partsData->addressLVal ) ){
						// 間接指定なのでそのまま
						memcpy(&aNum,&partsData->numrLVal,sizeof(aNum));
					} else {
						// 直値なのでBCD変換する
						if( (nRet=IPSSNumericalForm(pHandle,partsData->nDataType, &partsData->numrLVal, &aNum)) < 1 ) {
							// 値が無効
							return nRet;
						} 
					}
				} else {
					*lRet = -4;		// 上限値オーバー
				}
				break;
			case -2:
				if(partsData->nLwrap){	//折り返し指定の場合は、エラーとせず上限値をセットする
					if( IPSSIsLocalDevice( pHandle, &partsData->addressUVal ) ){
						// 間接指定なのでそのまま
						memcpy(&aNum,&partsData->numrUVal,sizeof(aNum));
					} else {
						// 直値なのでBCD変換する
						if( (nRet=IPSSNumericalForm(pHandle,partsData->nDataType, &partsData->numrUVal, &aNum)) < 1 ) {
							// 値が無効
							return nRet;
						} 
					}
				} else {
					*lRet = -5;		// 下限値オーバー
				}
				break;
			case 1:
				break;
			default:
				return TRUE;							//	値指定データ値が無効
			}
		} else {
			// BCD以外
			memcpy(&aNum,&partsData->numrWrite,sizeof(aNum));
			switch(partsData->nAction){
// T.Sota 2002/1/12 APT20-028 オーバーフロー対策 >>
			case 0:		// 1byte or 2bytes
				if ( partsData->nDataType == IPSS_NUM_SEL_SINT ){
					d1 = IPSSIsNumrDoubleByte(&partsData->numrWrite, TYPE_CHAR );
					d2 = IPSSIsNumrDoubleByte(&partsData->numrVal,   TYPE_CHAR );
					dU = IPSSIsNumrDoubleByte(&partsData->numrUVal,  TYPE_CHAR );
					dL = IPSSIsNumrDoubleByte(&partsData->numrLVal,  TYPE_CHAR );
					d1 += d2; 
					if(d1 > dU){
						if(partsData->nUwrap){
							aNum.data.sData = (short)(char)dL;	// 下限値をセット
						}else{
							*lRet = -4;		// 上限値オーバー
						}
					} else if(d1 < dL){
						if(partsData->nLwrap){
							aNum.data.sData = (short)(char)dU;	// 上限値をセット
						}else{
							*lRet = -5;		// 下限値オーバー
						}
					}else{
						// 上下限範囲内
						aNum.data.sData = (short)(char)d1;
					}
					aNum.nType = TYPE_SHORT;
					aNum.nNum = 1;
				}else if ( partsData->nDataType == IPSS_NUM_SEL_USINT ){
					d1 = IPSSIsNumrDoubleByte(&partsData->numrWrite, TYPE_BYTE );
					d2 = IPSSIsNumrDoubleByte(&partsData->numrVal,   TYPE_CHAR );
					dU = IPSSIsNumrDoubleByte(&partsData->numrUVal,  TYPE_BYTE );
					dL = IPSSIsNumrDoubleByte(&partsData->numrLVal,  TYPE_BYTE );
					d1 += d2; 
					// 上下限比較
					if(d1 > dU){
						if(partsData->nUwrap){
							aNum.data.wData = (WORD)(BYTE)dL;	// 下限値をセット
						}else{
							*lRet = -4;		// 上限値オーバー
						}
					} else if(d1 < dL){
						if(partsData->nLwrap){
							aNum.data.wData = (WORD)(BYTE)dU;	// 上限値をセット
						}else{
							*lRet = -5;		// 下限値オーバー
						}
					}else{
						// 上下限範囲内
						aNum.data.wData = (WORD)(BYTE)d1; 
					}
					aNum.nType = TYPE_WORD;
					aNum.nNum = 1;
				}else{
					/* XXX */
					// 2bytes
					if(partsData->nSign){
						// 一旦doubleに変更して比較実施
					d1 = aNum.data.sData;
					d2 = partsData->numrVal.data.sData;	//加減算値は符号付で扱う
					dU = partsData->numrUVal.data.sData;
					dL = partsData->numrLVal.data.sData;
						d1 += d2; 
						// 上下限比較
						if(d1 > dU){
							if(partsData->nUwrap)
								memcpy(&aNum,&partsData->numrLVal,sizeof(aNum));	// 下限値をセット
							else
								*lRet = -4;		// 上限値オーバー
						} else if(d1 < dL){
							if(partsData->nLwrap)
								memcpy(&aNum,&partsData->numrUVal,sizeof(aNum));	// 上限値をセット
							else
								*lRet = -5;		// 下限値オーバー
						}else{
							// 上下限範囲内
							aNum.data.sData += partsData->numrVal.data.sData;
						}
					} else {
						 /* XXX */
						// 一旦doubleに変更して比較実施
					d1 = aNum.data.wData;

					d2 = partsData->numrVal.data.sData;	//加減算値は符号付で扱う
					dU = partsData->numrUVal.data.wData;
					dL = partsData->numrLVal.data.wData;

						d1 += d2; 
						// 上下限比較
						if(d1 > dU){
							if(partsData->nUwrap)
								memcpy(&aNum,&partsData->numrLVal,sizeof(aNum));	// 下限値をセット
							else
								*lRet = -4;		// 上限値オーバー
						} else if(d1 < dL){
							if(partsData->nLwrap)
								memcpy(&aNum,&partsData->numrUVal,sizeof(aNum));	// 上限値をセット
							else
								*lRet = -5;		// 下限値オーバー
						}else{
							aNum.data.wData += partsData->numrVal.data.wData; 
						}
					}
				}
				break;
			case 1:		// 4bytes
				if(partsData->nSign){
					/* XXX */
					// 一旦doubleに変更して比較実施
					d1 = aNum.data.lData;
					d2 = partsData->numrVal.data.lData;
					dU = partsData->numrUVal.data.lData;
					dL = partsData->numrLVal.data.lData;
					d1 += d2; 
					if(d1 > dU){
						if(partsData->nUwrap)
							memcpy(&aNum,&partsData->numrLVal,sizeof(aNum));	// 下限値をセット
						else
							*lRet = -4;		// 上限値オーバー
					} else if(d1 < dL){
						if(partsData->nLwrap)
							memcpy(&aNum,&partsData->numrUVal,sizeof(aNum));	// 上限値をセット
						else
							*lRet = -5;		// 下限値オーバー
					}else{
						aNum.data.lData += partsData->numrVal.data.lData; 
					}
				} else {
					/* XXX */
					// 一旦doubleに変更して比較実施
					d1 = aNum.data.ulData;

					d2 = partsData->numrVal.data.lData;
					dU = partsData->numrUVal.data.ulData;
					dL = partsData->numrLVal.data.ulData;
					d1 += d2; 
					if(d1 > dU){
						if(partsData->nUwrap)
							memcpy(&aNum,&partsData->numrLVal,sizeof(aNum));	// 下限値をセット
						else
							*lRet = -4;		// 上限値オーバー
					} else if(d1 < dL){
						if(partsData->nLwrap)
							memcpy(&aNum,&partsData->numrUVal,sizeof(aNum));	// 上限値をセット
						else
							*lRet = -5;		// 下限値オーバー
					}else{
						aNum.data.ulData += partsData->numrVal.data.ulData; 
					}
				}
				break;
// T.Sota 2002/1/12 APT20-028 オーバーフロー対策 <<
			case 2:		// float
#ifdef _LINUX	// 00.10.18 K.Konomi floatについてハングする件を修正
				// [SAKAUE_2000_10_20]
				// [実数データとしてOKかどうかの判定を追加する]
				// [実数データとして認められない場合は0となり処理を続行する]
				/* XXX */
				memmove(&f, &aNum.data.fData, sizeof(float));
				_isnan_os9( &f );
				_stprintf(szStr,("%lf"),f);
				WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
				sscanf(szMulti,"%f",&aNum.data.fData);

				memmove(&f, &partsData->numrVal.data.fData, sizeof(float));
				_isnan_os9( &f );
				_stprintf(szStr,("%lf"),f);
				WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
				sscanf(szMulti,"%f",&partsData->numrVal.data.fData);

				memmove(&f, &partsData->numrUVal.data.fData, sizeof(float));
				_isnan_os9( &f );
				_stprintf(szStr,("%lf"),f);
				WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
				sscanf(szMulti,"%f",&partsData->numrUVal.data.fData);

				memmove(&f, &partsData->numrLVal.data.fData, sizeof(float));
				_isnan_os9( &f );
				_stprintf(szStr,("%lf"),f);
				WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
				sscanf(szMulti,"%f",&partsData->numrLVal.data.fData);
#endif
				aNum.data.fData += partsData->numrVal.data.fData; 
				if(aNum.data.fData > partsData->numrUVal.data.fData){
					if(partsData->nUwrap)
						memcpy(&aNum,&partsData->numrLVal,sizeof(aNum));	// 下限値をセット
					else
						*lRet = -4;		// 上限値オーバー
				} else if(aNum.data.fData < partsData->numrLVal.data.fData){
					if(partsData->nLwrap)
						memcpy(&aNum,&partsData->numrUVal,sizeof(aNum));	// 上限値をセット
					else
						*lRet = -5;		// 下限値オーバー
				}
				break;
			}
		}
	}

	if(*lRet){
		partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
		partsData->nChanged = 1;			//	00.11.03 K.Konomi 変化フラグON
		return TRUE;	// 範囲外
	}
	//	書き込み実施
	if ( IPSSDeviceWriteAddressNum( pHandle, &partsData->addressWrite, &aNum, 
			partsData->numrWrite.wLocalNum ) == -1 ){
		*lRet = -3;
		partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
		partsData->nChanged = 1;			//	00.11.03 K.Konomi 変化フラグON
		return TRUE;							//	エラー
	}
	if( partsData->nNotice ){
		if( IPSSDeviceWriteAddress( pHandle, &partsData->addressNotice, 1,
			partsData->numrNotice.wLocalNum ) == -1 ){
			*lRet = -3;
			partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
			partsData->nChanged = 1;			//	00.11.03 K.Konomi 変化フラグON
			return TRUE;							//	エラー
		}
	}
	if( IPSSIsLocalDevice( pHandle, &partsData->addressWrite ) ){
		*lRet = LOCAL_WRITE_GO;
		return TRUE;		// local deviceの時はまだ書き込まれていないので再描画せずに戻る
	}
	//	書き込んだ結果を読みだす
	IPSSReadAndDraw(pHandle);
	return TRUE;
}

#ifdef _LINUX
/*
 * @todo 1. 2003.11.19 NSV6:ON残り対策(IPPI_EVENT_PAGECHANGE/IPPI_EVENT_FRAMECHANGE/IPPI_EVENT_COMPULSIVEOFFｲﾍﾞﾝﾄ要求対応)
**/
BOOL PBW_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_PRECHECK:
		case IPPI_EVENT_FRAMECHANGE:		// 2003.07.28 [NSV5]機能改善ﾃﾞﾊﾞｯｸﾞ時追加
		case IPPI_EVENT_PAGECHANGE:			// todo 1.画面切替要求
		case IPPI_EVENT_COMPULSIVEOFF:		// todo 1.強制OFFイベント発生
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}
