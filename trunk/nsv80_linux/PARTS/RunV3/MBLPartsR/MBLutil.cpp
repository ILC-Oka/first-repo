// @(h) MBLutil.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		ランからの要求(描画要求)に対応する関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"
//==================================================================
//NSV3 Porting: Flag to unswap long data from Multifunction button Planio 647
//==================================================================
#ifdef _LINUX
extern COMMON_DATA *wincmn;
#endif
#ifdef DMALLOC
#include "dmalloc.h"
#endif
#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

/**
 * MBLGetTimeの説明 \n
 * 現在時刻(1970年からの経過秒数)とチィック値を取得する \n
 * @param time_t*				pfTime \n
 *									O : 時間 \n
 * @param WORD*					pwTick \n
 *									O : ティック値
 *
 * @return NONE \n
 *
 * @see	MBLCheckSpendTime \n
 */
void MBLGetTime( time_t* pfTime, WORD* pwTick )
{
	SYSTEMTIME	stNow = { 0 };
	
	if( !pfTime || !pwTick ){
		return;
	}
	//========================================================================================
	//  [NSV3 Porting] :clock ticks
	//========================================================================================
#ifdef _LINUX
	u_int32 tick = 0;
	_os_getime( pfTime, &tick );
	*pwTick = ( ( tick & 0x0000ffff ));		//[NSV3 Porting]- Removed CLOCKS_PER_SEC as its value is very high on Linux Board
#else /* _LINUX */
	time( pfTime );
	GetSystemTime( &stNow );
	*pwTick = stNow.wMilliseconds;
#endif /* _LINUX */

}

/**
 * MBLCheckSpendTimeの説明 \n
 * 経過時間ティック値含めて確認する \n
 * @param time_t				fTime \n
 *									I : 経過確認基準時間 \n
 * @param WORD					wTick \n
 *									I : 経過確認基準ティック値 \n
 * @param long					lCheckTime \n
 *									I : 経過確認時間(0.1s単位)
 *
 * @return BOOL \n
 *			TRUE : 経過確認時間を経過した \n
 *			FALSE: 経過確認時間を経過していない \n
 *
 * @see	MBLDataGet, MBLEventOn \n
 */
BOOL MBLCheckSpendTime( time_t fTime, WORD wTick, long lCheckTime )
{
	BOOL	bSpend	= FALSE;	/* 経過有無 */
	time_t	fNow	= 0;		/* 現在時間 */
	WORD	wNow	= 0;		/* 現在のティック値 */
	long	tmStart = 0;		/* 基準時間(ms単位) */
	long	tmNow	= 0;		/* 現在時間(ms単位) */

	/* 現在時刻を取得 */
	MBLGetTime( &fNow, &wNow );

	/* tick値を含めた形にする */
#if 0
//	tmStart = fTime	% 1000 * 1000 + wTick;
//	tmNow	= fNow	% 1000 * 1000 + wNow;

	tmStart = fTime;
	tmStart *= 1000;
	tmStart += wTick;
	tmStart &= 0x7FFFFFFF;

	tmNow = fNow;
	tmNow *= 1000;
	tmNow += wNow;
	tmNow &= 0x7FFFFFFF;
	/* 指定時間を経過しているか確認 */
	if( tmNow - tmStart >= lCheckTime * 100 ){
		bSpend = TRUE;
	}
#else
	TIMESTAMP	tsLast={0};
	TIMESTAMP	tsNow={0};
	tsLast.time = fTime;
	tsLast.tick = wTick;
	tsNow.time  = fNow;
	tsNow.tick  = wNow;
	/// 時刻を引いた後にチッック値を計算し値が循環することを防ぐ方法で経過msec求める
	tmNow = PNLTimeMillisecond(&tsLast, &tsNow);

	/* 指定時間を経過しているか確認 */
	if( tmNow >= lCheckTime * 100 ){
		bSpend = TRUE;
	}
#endif

	return bSpend;
}

/**
 * Escapeの説明 \n
 * エスケープ文字を作成する \n
 * @param TCHAR*	pszText I : エスケープ文字列に変換する元文字列
 * @return TCHAR \n
 *			エスケープ文字 \n
 *
 * @see	MBLLoadIndirectString \n
 */
//========================================================================================
//  [NSV3 Porting] :escape sequence implementation
//========================================================================================
template<class T> static inline T Escape( T* pszText )				//[NSV3 Porting]
{
#ifdef _LINUX
	if( pszText[0] == 'n' )
		return '\n';
	if( pszText[0] == 'a' )
		return '\a';
	if( pszText[0] == 'b' )
		return '\b';
	if( pszText[0] == 'f' )
		return '\f';
	if( pszText[0] == 'r' )
		return '\r';
	if( pszText[0] == 't' )
		return '\t';
	if( pszText[0] == 'v' )
		return '\v';  
#else /* _LINUX */
	if( pszText[0] == TEXT('n') )
		return TEXT('\n');
	if( pszText[0] == TEXT('a') )
		return TEXT('\a');
	if( pszText[0] == TEXT('b') )
		return TEXT('\b');
	if( pszText[0] == TEXT('f') )
		return TEXT('\f');
	if( pszText[0] == TEXT('r') )
		return TEXT('\r');
	if( pszText[0] == TEXT('t') )
		return TEXT('\t');
	if( pszText[0] == TEXT('v') )
		return TEXT('\v');
#endif /* _LINUX */

	return pszText[0];
}

/**
 * MBLGetMemDataの説明 \n
 * 指定したアドレスの値を読み出す \n
 * 非同期の場合はモニタ値を取得し返す。同期の場合は同期読出関数を使用し指定アドレスから\n
 * 値を直接取得し返す \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param PADDRESS_NUM addrData \n
 *			I : 読出すアドレス構造体 \n 
 * @param PNUM_NUM_RUN numrData \n
 *			O : 指定したアドレスの値を格納形式に合わせてセットする。\n
 *				同期読出しの場合は、格納形式が未設定のため、アドレス情報に \n
 *				従い格納形式をセットしておく。非同期の場合は、モニタ時セット済み
 * @param short nSynchronized \n
 *			I : 取得方法(0:非同期/1:同期) \n
 * @return int \n
 *			>= 0 : 正常終了 \n
 *			<  0 : 異常発生 \n
 * @todo 1. 2010/05/26 ２ワード直値設定で同期読込の場合、LOW-HIGHT入れ替えておく必要がある。
 * @todo 2. 2013/05/15 [APT13-005] 画面切換直後のMF間接指定画面ページへの切換で、画面0000に切り換ってしまう件修正
 */
int MBLGetMemData( void* pHandle, PADDRESS_NUM addrData, PNUM_NUM_RUN numrData, short nSynchronized, int nDataType )
{
	short nRet = 0;

	/* 同期処理 */
	if( nSynchronized ){
		numrData->nValid = 0;
		if( MBL_IS_ADDRESS( addrData->nType ) ){
			nRet = IPSSGetMemData( pHandle, addrData, &numrData->data.cData, 1, 0, nDataType, false );
			if( nRet < 0 ){
				return nRet;
			}
#ifdef _LINUX
			// todo 1. 同期＆直値設定且つ２ワードの場合、事前にLOW-HIGHT入れ替えておくようにする。
			/* 数値ﾌｨｰﾙﾄﾞ2CHの場合はLOW-HIGH入れ替えする */
			if( MBL_IS_2WORD( nDataType ) ) {
	 			ULONG *plTemp = (ULONG*)&numrData->data.cData;
				// 三菱、Siemensはダブルワードの上位下位が逆なのでそのまま
				if (!IPSSIsCPUBigEnd( pHandle, addrData ) ) { 
					/* 数値ﾌｨｰﾙﾄﾞ2CHの場合はLOW-HIGH入れ替えする */
					WORD	wl = LOWORD(*plTemp);
					WORD	wh = HIWORD(*plTemp);
					*plTemp = (wl<<16 | wh);
				}
			}
#endif /*LINUX*/
		}else{
			memcpy( &numrData->data.cData, &addrData->data.cData, sizeof( double ) );
		}
		// タイプが未設定（同期書込みの場合、未設定になる）の場合、格納形式を設定する
		if ( numrData->nType == TYPE_NON ) {
			if( IPSSIsWordAddressNum( addrData ) ) {
				numrData->nType = TYPE_WORD;
			} else if( IPSSIsLongAddressNum( addrData ) ) {
				numrData->nType = TYPE_LONG;
			} else {
				numrData->nType = addrData->nType;
			}
		}
		numrData->nValid = 1;			
	/* 非同期処理 */
	} else {
		IPSSSetNumrData( pHandle, addrData, numrData, TYPE_NON );
		/// todo 2. APT13-005 値ｾｯﾄ有無の判定が間違っていたのを修正
		nRet = IPSSIsNumrSet( numrData );
		if( !nRet ){
			return -1;
		}
	}
	
	return nRet;
}

/**
 * MBLSetMemDataの説明 \n
 * 指定したアドレスに対して値を書き出す \n
 * 非同期の場合は、モニタ値を変更しタイマの書込み処理で書込みを行う。同期の場合は\n
 * 同期書込み関数を使用し指定アドレスに直接値を書き込む \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param PADDRESS_NUM addrData \n
 *			I : 書込みアドレス情報 \n 
 * @param PNUM_NUM_RUN numrData \n
 *			I : 書き込む値を格納した構造体のポインタ\n
 *				非同期の場合、書込みアドレスの格納形式に従いモニタ値を更新する
 *				TYPE_LOCAL->共有体のWORD変数/TYPE_LOCALL->共有体のLONG変数にセット
 *				TYPE_TAGDEVICE_WORD->共有体のWORD変数/TYPE_TAGDEVICE_LONG->共有体のLONG変数にセット
 * @param short nSynchronized \n
 *			I : 書込方法(0:非同期/1:同期) \n
 * @param int nDataType \n
 *			I : データ種別（数値型形式） \n
 * @return int \n
 *			>= 0 : 正常終了 \n
 *			<  0 : 異常発生 \n
 * @todo 1. 2010/05/26 ２ワード直値設定で同期書込の場合、LOW-HIGHT入れ替えておく必要がある。
 */
int MBLSetMemData( void* pHandle, PADDRESS_NUM addrData, PNUM_NUM_RUN numrData, short nSynchronized, int nDataType )
{
	/* 同期処理 */
	if( nSynchronized ){
		NUM_NUM_RUN	numr = {0};
		// todo 1. 同期＆直値設定且つ２ワードの場合、事前にLOW-HIGHT入れ替えておくようにする。
		memcpy(&numr,numrData,sizeof(NUM_NUM_RUN));
#ifdef _LINUX
		if(  MBL_IS_2WORD( nDataType ) ) {
			/* 書き込み先CPUがビッグエンディアンの場合、エンディアン変換しておく */
 			ULONG *plTemp = (ULONG*)&numr.data.cData;
			// 三菱、Siemensはダブルワードの上位下位が逆なのでそのまま
			if (!IPSSIsCPUBigEnd( pHandle, addrData ) ) { 
				/* 数値ﾌｨｰﾙﾄﾞ2CHの場合はLOW-HIGH入れ替えする */
				WORD	wl = LOWORD(*plTemp);
				WORD	wh = HIWORD(*plTemp);
				*plTemp = (wl<<16 | wh);
			}
		}
#endif
		return IPSSSetMemData( pHandle, addrData, &numr.data.cData, 1, 0, nDataType, false );
	/* 非同期処理 */
	} else {
		if( IPSSIsLongAddressNum ( addrData ) ){
			return IPSSDeviceWriteAddress( pHandle, addrData, numrData->data.ulData, numrData->wLocalNum );
		}else{
			return IPSSDeviceWriteAddress( pHandle, addrData, numrData->data.wData, numrData->wLocalNum );
		}
	}
}

/**
 * MBLBcdGetNumrLongの説明 \n
 * BCDデータをBINに変換する。数値格納形式を考慮し変換する。\n
 * @param int	nType \n
 *			I : 動作(0:モニタ値/1:設定値) \n
 * @param WORD	nDataType \n
 *         I:   格納形式(0:INT/1:UINT/2:DINT/3:UDINT/4:float/5:BCD2符号なし1ﾜｰﾄﾞ/6:BCD2符号なし2ﾜｰﾄﾞ/7:BCD1符号付き1ﾜｰﾄﾞ\n
 *				/8:BCD1符号付き2ﾜｰﾄﾞ/9:BCD2符号付き1ﾜｰﾄﾞ/10:BCD2符号付き2ﾜｰﾄﾞ) \n
 * @param NUM_NUM 	nnrVal \n
 *         I: 変換元のNUM_NUMデータ(格納形式に従い、値を取り出し変換する)  \n
 * @param short	*fErr \n
 *         O: 変換結果(0=OK/1:NG)
 *
 * @return	long \n
 *				BINデータ \n
*/
long MBLBcdGetNumLong(int nType, WORD nDataType, NUM_NUM nnrVal, SHORT *fErr)
{
	long	lVal=0;
	short	nSign = 0;		// 符号
	short	nFlag = 0;		// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:1ﾋﾞｯﾄ)

	// タイプ毎で増減する値＋モニタ値しておく
	switch ( nnrVal.nType ) {
	case TYPE_WORD:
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
	case TYPE_SHORT:
		if(nType){
			// モニタ値
			if(nDataType==IPSS_NUM_SEL_BCD2S) {	/* 10:符号付きBCD2ﾜｰﾄﾞ(1) */
				nFlag = 1;
			}
			lVal=IPSSConvBcd2Bin(nnrVal.data.sData,// BCD ﾃﾞｰﾀ
								1, 				// 符号
								nFlag,			// 上位F付きﾌﾗｸﾞ(0:4ﾋﾞｯﾄ 1:1ﾋﾞｯﾄ)
								fErr,			// ｴﾗｰﾚｽﾎﾟﾝｽﾌﾗｸﾞ(0:OK/1:NG)
								4);				// 整数部桁
			if( *fErr ) { return 0; }
		} else {
			lVal = (long)nnrVal.data.sData;
		}
		break;
	case TYPE_LONG:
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
 * MBLBcdGetNumrLongの説明 \n
 * BCDデータをBINに変換する。数値格納形式を考慮し変換する。\n
 * @param int	nType \n
 *			I : 動作(0:モニタ値/1:設定値) \n
 * @param WORD	nDataType \n
 *         I:   格納形式(0:INT/1:UINT/2:DINT/3:UDINT/4:float/5:BCD2符号なし1ﾜｰﾄﾞ/6:BCD2符号なし2ﾜｰﾄﾞ/7:BCD1符号付き1ﾜｰﾄﾞ\n
 *				/8:BCD1符号付き2ﾜｰﾄﾞ/9:BCD2符号付き1ﾜｰﾄﾞ/10:BCD2符号付き2ﾜｰﾄﾞ) \n
 * @param PNUM_NUM_RUN 	nnrVal \n
 *         I: 変換元のNUM_NUMデータ(格納形式に従い、値を取り出し変換する)  \n
 * @param short	*fErr \n
 *         O: 変換結果(0=OK/1:NG)
 *
 * @return	long \n
 *				BINデータ \n
 */
long MBLBcdGetNumrLong(int nType, WORD nDataType, NUM_NUM_RUN nnrVal, SHORT *fErr)
{
	NUM_NUM numValue = { 0 };

	memcpy( &numValue, &nnrVal, sizeof( NUM_NUM ) );
	return MBLBcdGetNumLong( nType, nDataType, numValue, fErr );
}

/**
 * MBLGenRect2Rectの説明 \n
 * Genifa用矩形構造体をWindows用矩形構造体に変換する \n
 * @param rect*	r1 \n
 *			I : Genifa用矩形構造体 \n
 * @param RECT*	r2 \n
 *			O : Windows用矩形構造体 \n
 * @return NONE \n
 */
void MBLGenRect2Rect( rect *r1, RECT *r2 )
{
	r2->left	= r1->Xmin;
	r2->right	= r1->Xmax;
	r2->top		= r1->Ymin;
	r2->bottom	= r1->Ymax;
}

/**
 * MBLRect2GenRectの説明 \n
 * Genifa用矩形構造体をWindows用矩形構造体に変換する \n
 * @param RECT*	r2 \n
 *			I : Windows用矩形構造体 \n  
 * @param rect*	r1 \n
 *			O : Genifa用矩形構造体 \n
 * @return NONE \n
 */
void MBLRect2GenRect( RECT *r2, rect *r1 )
{
	r1->Xmin	= ( short )r2->left;
	r1->Xmax	= ( short )r2->right;
	r1->Ymin	= ( short )r2->top;
	r1->Ymax	= ( short )r2->bottom;
}


/**
 * MBLW2Tの説明 \n
 * WCHAR型のデータをTCHAR型のデータを作成する \n
 * 本関数内でメモリを確保するため、呼び出し元で解放する必要あり \n
 * @param WCHAR*	src \n
 *			I : 作成元 \n  
 * @return TCHAR* \n
 *			作成したデータのポインタ \n
 */
BOOL MBLW2T( WCHAR* src, TCHAR** dest )
{
	TCHAR*	p		= NULL;
	short	nLen	= 0;

	if( src == NULL || dest == NULL ){
		return FALSE;
	}

#ifdef _UNICODE
	nLen = (short)wcslen( src );		//[NSV3 Porting]
#else /* _UNICODE */
	nLen = WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, ( WCHAR* )src, -1, NULL, 0, NULL, NULL );
#endif

	p = ( TCHAR* )calloc( nLen + 1, sizeof( TCHAR ) );
	if( p == NULL ){
		return FALSE;
	}

#ifdef _UNICODE
	wcscpy( p, src );
#else /* _UNICODE */
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, ( WCHAR* )src, -1, p, nLen, NULL, NULL );
#endif

	*dest = p;

	return TRUE;
}


//////////////////////////////////////////////////////////////////////////////
/**
* MBLLoadIndirectStringの説明\n
*   ワードランプの表示文字列を切替える場合に銘板数分取得する関数\n
*   値0～値15までを１行目～16行目に対応させてファイルから文字列を取り出す\n
*   値が0～15の範囲外の場合は値9の文字列を表示する（色と同様の仕様）
*
* @param void			*pHandle	I:部品ハンドル\n
* @param WORD			wMonitor	I:ワード型モニタ値 \n
*
* @return	なし\n
*
* @see MBLDataGet()
*/
void MBLLoadIndirectString( void *pHandle, WORD wMonitor )
{
	PPANEL_MULTIFUNC_PARTS_RUN 	pMem 		= (PPANEL_MULTIFUNC_PARTS_RUN)IPSSGetMyData( pHandle );
	WORD						wLine 		= 0;
	TCHAR	wcString[(1025*sizeof(WCHAR))] 	= {NULL};
	char	cString[1025] 					= "";
	short	lang=0,len=0;
	FILE	*fp = NULL;
	BOOL	bUnicode	= FALSE;
	int		iPos=0, iRet = 0;
	int		i=0,j=0;

	char 	szTemp[(FONT_NAME_LENGTH+1)] = "";	/// 32+1ﾊﾞｲﾄのﾌｧｲﾙ名用ﾜｰｸ領域
	char 	szFullPath[(_MAX_PATH+1)*2]    = "";	/// 260+1ﾊﾞｲﾄのﾌｧｲﾙﾊﾟｽ用ﾜｰｸ領域
#ifndef _LINUX
	TCHAR szFilePath[(_MAX_PATH+1)] = { 0 };
#endif /* _LINUX */

	WORD wHeader;
	BOOL bIdentical = TRUE;			//文字コードが一致するかチェック

	/* パラメータチェック */
	if( pHandle == NULL )	{ return; }
	if( pMem == NULL )		{ return; }

	/* モニタ値が０～15以外の場合は、何も表示されない */
	// 2007.06.02 文字列格納ファイルで文字列を指定する場合を除く
#ifdef _LINUX			//[NSV3 Porting]
	if( ( wMonitor > MBL_LAMP_COLORS ) && pMem->nChangeCaptionWay != CHANGE_CAPTION_WAY_CAPTIONFILE ){
		memset(pMem->pszDisp[IPSSGetCurrentLanguage(pHandle)], 0, sizeof(_TCHAR) );
		return;
	}
#else //_LINUX
	if( ( wMonitor > MBL_LAMP_COLORS || wMonitor < 0 ) && pMem->nChangeCaptionWay != CHANGE_CAPTION_WAY_CAPTIONFILE ){
		memset(pMem->pszDisp[IPSSGetCurrentLanguage(pHandle)], 0, sizeof(_TCHAR) );
		return;
	}
#endif //_LINUX
	/* 銘板数を取得する */
	lang = IPSSGetLanguageNum(pHandle);

	/* 銘板数分の文字列を読み出す */
	for( i = 0; i < lang; i++ ){
		/* ファイルオープン処理 */
		fp = NULL;									/// ﾌｧｲﾙﾎﾟｲﾝﾀを初期化しておく
		if( (pMem->ppnlCaptionFile[i].pnlFile.nStrlen != 0) && (pMem->ppnlCaptionFile[i].pnlFile.pszFileName[0]) ){
#ifdef _LINUX
			/* 間接指定用ファイル名が登録されている。ｻｲｽﾞが0以外でﾌｧｲﾙ名が入ってる場合のみ実施 */
			/* /fr1パスつきのファイル名を作成する。MULTIBYTEファイル名で作成 */
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pMem->ppnlCaptionFile[i].pnlFile.pszFileName,
								-1, szTemp, sizeof(szTemp), NULL, NULL);
			sprintf( szFullPath, "%s",MakeFromPath1(szTemp, 0) );
#else /* _LINUX */
#ifdef _UNICODE
			WCHAR 	szFullPathWK[(_MAX_PATH+1)*2]    = { 0 };	/// 260+1ﾊﾞｲﾄのﾌｧｲﾙﾊﾟｽ用ﾜｰｸ領域
			_stprintf( szFullPathWK, _T("%s\\%s"), IPSSGetProjectPath( pHandle ), pMem->ppnlCaptionFile[i].pnlFile.pszFileName );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szFullPathWK,
								-1, szFullPath, sizeof(szFullPath), NULL, NULL);
#else /* _UNICODE */
			_stprintf( szFullPath, _T("%s\\%s"), IPSSGetProjectPath( pHandle ), pMem->ppnlCaptionFile[i].pnlFile.pszFileName );
#endif /* _UNICODE */
#endif /* _LINUX */
			iRet = 0;	/* OMRON NSではFileCheckは行わない 2001.09.08 T.Shimizu */

			// 文字列格納ファイルで銘板を切り替える場合含めて＋１する(ワードランプと互換性保つ)
			wLine = wMonitor+1;

			/* 先頭2バイトを取り出し、ユニコードファイルか確認する */

			/* まず /fr1に間接指定用ファイルがあるかを確認する */
			fp = fopen( szFullPath, "rb" );
			
#ifdef _LINUX
			/* /fr1にファイルがない場合 /fr2にファイルがあるかを確認する */
			if( fp == NULL ){
				sprintf( szFullPath, "%s",MakeFromPath2(szTemp, 0) );
				fp = fopen( szFullPath, "rb" );
			}
#endif /* _LINUX */
		}

		/* ファイルがないか、間接指定ファイル名文字列長さが０の場合は、 */
		/* 間接指定表示文字格納領域を2ﾊﾞｲﾄ分確保し初期化しておく */
		/* 以降の処理は、実行せずに次の銘板を確認する */
		if( fp == NULL || pMem->ppnlCaptionFile[i].pnlFile.nStrlen == 0 ){
			/* 確保されている表示文字格納領域があれば、一旦領域を開放する */
			if( pMem->pszDisp[i] != NULL ){
				free(pMem->pszDisp[i]);
				pMem->pszDisp[i] = NULL;
			}
			/* 表示文字格納領域を２バイト分確保し初期化しておく */
			pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
			if( fp ) {
				fclose(fp);
			}
			/* 次の銘板へ */
			continue;
		}

		wHeader = 0;
		fread( &wHeader, sizeof( WORD ), 1, fp );					
#ifdef CPU_BIGEND
		IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
		
		/* ユニコード */
		if( wHeader == 0xfeff ){
			bUnicode = TRUE;
#ifdef _LINUX
			fgetws_init();	/* fgetws()に用いるバッファの初期化 */
#endif /* _LINUX */

		/* マルチバイトコード */
		}else{
			bUnicode = FALSE;
			fclose( fp );
			fp = fopen( szFullPath, "r" );
			if( fp == NULL ){
				/* 確保されている表示文字格納領域があれば、一旦領域を開放する */
				if( pMem->pszDisp[i] != NULL ){
					free(pMem->pszDisp[i]);
					pMem->pszDisp[i] = NULL;
				}
				/* 表示文字格納領域を２バイト分確保し初期化しておく */
				pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
				continue;
			}
		}
				
		/* ユニコードとマルチバイトで別処理 */
		if( bUnicode ){	//ユニコード
			wchar_t	wcString[1025] 	= {0};			//[NSV3 Porting]
#ifdef _LINUX			
			/* 指定行まで読み出す */
			for( j = 0; j < (short)wLine; j++ ){
				if( fgetws(wcString, 1024,  fp ) != NULL ){
					/* 0x0dの次の0x0aが先頭に入る場合があるのでその時はずらす */
					if( wcString[0] == 0x000a ){
						memmove( &wcString[0], &wcString[1], wcslen( wcString ) );
					}
					len =wcslen( wcString ); 
					if( wcString[len] == '\n' ){
						wcString[len] = NULL;
						len =wcslen( wcString ); 
					}
				}else{
					wcString[0]=0;
					len = 0;
					break;
				}
			}
#else /* _LINUX */
			/* 指定行まで読み出す */
			for( j = 0; j < (short)wLine; j++ ){
				if( fgetws((WCHAR *)wcString, 1024*sizeof(WCHAR),  fp ) != NULL ){
#ifndef _UNICODE
					TCHAR szTemp[1025*sizeof(WCHAR)];
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR *)wcString,
										-1, szTemp, 1025*sizeof(WCHAR), NULL, NULL);
					_tcscpy((LPTSTR)wcString, szTemp);
#endif
					len = _tcslen( wcString ); 
				}else{
					wcString[0]=0;
					len = 0;
					break;
				}
			}
#endif /* _LINUX */

			/* 読み込んだ文字列長分の領域を確保して文字列を保存する */
			wcString[1024] = '\0';
#ifdef _LINUX
			len = wcslen( wcString );
#else /* _LINUX */
			len = _tcslen( wcString );
#endif /* _LINUX */
			if( pMem->pszDisp[i] != NULL ){
				free(pMem->pszDisp[i]);
				pMem->pszDisp[i] = NULL;
			}
			pMem->pszDisp[i] = (_TCHAR*)calloc(len+1,sizeof(_TCHAR));
			if( len != 0 ){
				iPos = 0;
				_tcscpy( pMem->pszDisp[i], (WCHAR *)wcString );
				for(j = 0; j < len; j++ ){
					/* '\?'の文字列を特殊コードに置き換える */
#ifdef _LINUX
					if( wcString[j] == 0x005C ){
						wcString[j+1] = Escape(&wcString[j+1]);
						wcscpy( &pMem->pszDisp[i][iPos], (WCHAR *)&wcString[j+1] );
						j++;				
					}
#else /* _LINUX */
					if( wcString[j] == 0x5C ){
						wcString[j+1] = Escape(&wcString[j+1]);
						_tcscpy( &pMem->pszDisp[i][iPos], &wcString[j+1] );
						j++;				
					}
#endif /* _LINUX */
					iPos++;
				}
			}
		}else{		/* マルチバイトコード */
			/* 指定行まで読み出す */
			for( j = 0; j < (short)wLine; j++ ){
				if( fgets(cString, 1024,  fp ) != NULL ){
					/* 0x0dの次の0x0aが先頭に入る場合があるのでその時はずらす */
#ifdef _LINUX
					if( cString[0] == 0x0a ){
						memmove( &cString[0], &cString[1], strlen( cString ) );
					}
					len =strlen( cString ); 
					if( cString[len] == '\n' ){
						cString[len] = NULL;
						len =strlen( cString ); 
					}
#else /* _LINUX */
					len =strlen( cString ); 
					/* 0x0dの次の0x0aが先頭に入る場合があるのでその時はずらす */
					if( cString[0] == 0x0a ){
						memmove( &cString[0], &cString[1], len );
					}
					if( cString[len-1] == '\n' ){
						cString[len-1] = NULL;
						len =strlen( cString ); 
					}
#endif /* _LINUX */
				}else{
					cString[0]=0;
					len = 0;
					break;
				}
			}

			/* 読み込んだ文字列長分の領域を確保して文字列を保存する */
#ifdef _UNICODE
			WCHAR	wcString[1025] 	= {0};		//[NSV3 Porting]
			MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , cString, -1, wcString, 1024 );
#else
			_tcscpy(wcString, cString);
#endif
			wcString[1024] = '\0';
			len = _tcslen( wcString );
			if( pMem->pszDisp[i] != NULL ){
				free(pMem->pszDisp[i]);
				pMem->pszDisp[i] = NULL;
			}
			pMem->pszDisp[i] = (_TCHAR*)calloc(len+1,sizeof(_TCHAR));
			if( len != 0 ){
				iPos = 0;
				_tcscpy( pMem->pszDisp[i], wcString );
				for(j = 0; j < len; j++ ){
					/* '\?'の文字列を特殊コードに置き換える */
#ifdef _LINUX
					if( wcString[j] == 0x005C ){
#else /* _LINUX */
					if( wcString[j] == 0x5C ){
#endif /* _LINUX */
						wcString[j+1] = Escape(&wcString[j+1]);
						_tcscpy( &pMem->pszDisp[i][iPos], &wcString[j+1] );
						j++;				
					}
					iPos++;
				}
			}
		}

		/// 間接指定用ファイルをCLOSEする
		fclose(fp);
	}

}

