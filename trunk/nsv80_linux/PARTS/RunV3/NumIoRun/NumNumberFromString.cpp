//	@(h) NumNumberFromString.cpp
//	@(s)
//			数値入力部品における文字列→数値変換処理
//
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.03	Ver 02.01	Agiliad Technologies
// ============================================================================
#include "partscommoninclude.h"
#include "_NumIo.h"
#include "NumIoRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define MAX_U32_F_1		 4294967296.0
#define MAX_U32_F		 4294967295.0
#define MAX_S32_F		 2147483647.0
#define MIN_S32_F		-2147483648.0

/*
**	数値の上限値・下限値をdouble型で返す
**	直接指定時は、全てdouble型で格納されている
**	間接指定時は、それぞれの型で返す
*/
static double getDouble(PNUM_NUM_RUN pnnr, unsigned short nType, TCHAR* szComp)
{
	double	dbl;

	if(pnnr->nNum ){
		// 数値表示&入力部品の定数は全てdouble型
		dbl = pnnr->data.dData;
	} else {
		// 間接指定：変数型に応じて取得しdoubleで返す
		union{
			short			s1;
			WORD			w1;
			long			l1;
			unsigned long	ul1;
		} u;

		switch(nType){
		case TYPE_BYTE:
			IPSSIsNumrData(pnnr,(void *)&u.w1);
			dbl = (double)(BYTE)u.w1;
			break;
		case TYPE_CHAR:
			IPSSIsNumrData(pnnr,(void *)&u.s1);
			dbl = (double)(char)u.s1;
			break;
		case TYPE_WORD:
			IPSSIsNumrData(pnnr,(void *)&u.w1);
			dbl = u.w1;
			break;
		case TYPE_SHORT:
			IPSSIsNumrData(pnnr,(void *)&u.s1);
			dbl = u.s1;
			break;
		case TYPE_ULONG:
			IPSSIsNumrData(pnnr,(void *)&u.ul1);
			dbl = u.ul1;
			break;
		case TYPE_LONG:
			IPSSIsNumrData(pnnr,(void *)&u.l1);
			dbl = u.l1;
			break;
		case TYPE_ULINT:
			dbl = IPSSIsNumrDoubleINT64(pnnr,0);
			break;
		case TYPE_LINT:
			dbl = IPSSIsNumrDoubleINT64(pnnr,1);
			break;
		case TYPE_DOUBLE:
			dbl = IPSSIsNumrDoubleLREAL(pnnr);
			break;
		}
	}

	_stprintf(szComp,_T("%lf"),dbl);
//	_stscanf(szComp,_T("%lf"),(void *)&dbl);

	return	dbl;
}

#define		MAX_S64_F		  9223372036854775807.0
#define		MIN_S64_F		 -9223372036854775808.0
#define		MAX_U64_F		 18446744073709551615.0
#define		MIN_U64_F		                    0.0

/**
	設定されているデータ型に対して入力値が超えていないかをチェックする。

	@param nType <BR>
		I: データ型	<BR>
	@param inputData <BR>
		I: 入力値	<BR>
	@param fCheckUpper <BR>
		I: 上限値あり・なし	<BR>
	@param fCheckUnder <BR>
		I: 下限値あり・なし	<BR>
	@param pnnrUpper <BR>
		I: 上限値NUM_NUMデータ	<BR>
	@param pnnrUnder <BR>
		I: 下限値NUM_NUMデータ	<BR>
	@param inputData3 <BR>
		I: スケール変換後の値<BR>
	@param nUnitCheck <BR>
		I: スケール変換あり・なし	<BR>

	@return void

	@see PNLNumNumberFromString()

	@todo 1.	2009.11.18 [NSV840] NEX対応 SINT型およびLINT型の対応
	@todo 2. 	2014.09.22 [WinRun] 入力上下限の改善対応

*/
static int NUM_RangeCheck(unsigned short nType, void *pHandle, double inputData, PPANEL_NUM_RUN ppNR, PNUM_NUM_RUN pnnrUpper, PNUM_NUM_RUN pnnrUnder, double inputData3 )
{
	ASSERT(ppNR != NULL);
	ASSERT(pnnrUpper != NULL);
	ASSERT(pnnrUnder != NULL);

	_TCHAR szComp[512];
	short fCheckUpper = ppNR->nInpUpperFg;
	short fCheckUnder = ppNR->nInpUnderFg;
	short nUnitCheck  = ppNR->nUnitCheck;


	_stprintf(szComp,_T("%lf"),inputData);
//	_stscanf(szComp,_T("%lf"),(void *)&inputData);

	if(fCheckUpper && (pnnrUpper->nType != TYPE_NON) ){
		// 入力上限値を求める
		double	dUpper = getDouble(pnnrUpper, nType, szComp);

		// todo 2. 入力上下限の改善対応
		if (ppNR->nLimitType == 1) {
				//差値指定の上下限値を計算する
			dUpper = DDataLimitChange ( pHandle, UPPER_SEL, dUpper );
		}
		// 入力上限チェック
		if( inputData > dUpper ){
			return -1;
		}
	}

	if(fCheckUnder && (pnnrUnder->nType != TYPE_NON) ){
		// 入力下限値を求める
		double	dUnder = getDouble(pnnrUnder, nType, szComp);

		// todo 2. 入力上下限の改善対応
		if ( ppNR->nLimitType == 1 ) {
			// 差値指定の上下限値を計算する
			dUnder = DDataLimitChange ( pHandle, UNDER_SEL, dUnder );
		}
		// 入力下限チェック
		if( inputData < dUnder ){
			return -2;
		}
	}

	// スケール変換後の値で比較する時でも実際の書込値が格納先変数型の上下限範囲内か調べる
	if(nUnitCheck){
		inputData = inputData3;
	}

	switch(nType){
		case TYPE_BYTE:
			if(inputData > 255)
				return -3;
			if(!nUnitCheck && inputData < 0)
				return -4;
			break;
		case TYPE_CHAR:
			if(inputData > 127)
				return -3;
			if(inputData < -128)
				return -4;
			break;
		case TYPE_WORD:
			if(inputData > 65535)
				return -3;
			if(!nUnitCheck && inputData < 0)
				return -4;
			break;
		case TYPE_SHORT:
			if(inputData > 32767)
				return -3;
			if(inputData < -32768)
				return -4;
			break;
		case TYPE_ULONG:
			if(inputData > MAX_U32_F)
				return -3;
			if(!nUnitCheck && inputData < 0)
				return -4;
			break;
		case TYPE_LONG:
			if(inputData > MAX_S32_F)
				return -3;
			if(inputData < MIN_S32_F)
				return -4;
			break;
		case TYPE_LINT:
			if( inputData > MAX_S64_F )
				return -3;
			if( inputData < MIN_S64_F )
				return -4;
			break;
		case TYPE_ULINT:
			if( inputData > MAX_U64_F )
				return -3;
			if( !nUnitCheck && inputData < MIN_U64_F )
				return -4;
			break;
	}

	return(TRUE);
}


/**
	double型に対して入力値が超えていないかをチェックする。

	@param nType <BR>
		I: データ型	<BR>
	@param inputData <BR>
		I: 入力値	<BR>
	@param fCheckUpper <BR>
		I: 上限値あり・なし	<BR>
	@param fCheckUnder <BR>
		I: 下限値あり・なし	<BR>
	@param pnnrUpper <BR>
		I: 上限値NUM_NUMデータ	<BR>
	@param pnnrUnder <BR>
		I: 下限値NUM_NUMデータ	<BR>

	@return 0 : 範囲内、 -1: 上限超過、 -2: 下限超過	<BR>
	@todo 1. 	2014.09.22 [WinRun] 入力上下限の改善対応

*/
static int NUM_RangeCheckDouble(void *pHandle, double inputData, PPANEL_NUM_RUN ppNR)
{
	if(ppNR->nInpUpperFg && (ppNR->numrInpUpper.nType != TYPE_NON) ){
		double	dUpper = IPSSIsNumrDouble(&ppNR->numrInpUpper);
		// todo 1. 入力上下限の改善対応
		if ( ppNR->nLimitType == 1 ) {
			// 差値指定の上下限値を計算する
			dUpper = DDataLimitChange ( pHandle, UPPER_SEL, dUpper );
		}
		if( inputData > dUpper ){
			// 上限超過
			return -1;
		}
	}

	if(ppNR->nInpUnderFg && (ppNR->numrInpUnder.nType != TYPE_NON) ){
		double	dUnder = IPSSIsNumrDouble(&ppNR->numrInpUnder);
		// todo 1. 入力上下限の改善対応
		if ( ppNR->nLimitType == 1 ) {
			// 差値指定の上下限値を計算する
			dUnder = DDataLimitChange ( pHandle, UNDER_SEL, dUnder );
		}
		if( inputData < dUnder ){
			// 下限超過
			return -2;
		}
	}

	return(TRUE);
}

/**
 *  文字列から16進／8進数値に変換する関数です。\n
 * @param TCHAR *pszStringInp \n
 *         I: 数値変換する文字列データ  \n
 * @param unsigned short nCardinal \n
 *         I: 変換型 (1=16進数/0=8進数) \n
 *
 * @return double 変換された値
 *
 * @see EventParts()
 * @note 2004.05.06 NSV6:Hawkがｴﾗｰ起こすため関数化
 */
static double ato04X(_TCHAR *pszStringInp,	unsigned short nCardinal)
{
	int 	i;
	double 	inputDataw=0;

	if( nCardinal == CARDINAL_16 ) {	// 16進数データ
		for(i=0;i<(int)_tcslen(pszStringInp);i++){
			if(pszStringInp[i]=='0'){
				inputDataw = inputDataw*0x10;
			} else if(pszStringInp[i]=='1'){
				inputDataw = inputDataw*0x10 + 1;
			} else if(pszStringInp[i]=='2'){
				inputDataw = inputDataw*0x10 + 2;
			} else if(pszStringInp[i]=='3'){
				inputDataw = inputDataw*0x10 + 3;
			} else if(pszStringInp[i]=='4'){
				inputDataw = inputDataw*0x10 + 4;
			} else if(pszStringInp[i]=='5'){
				inputDataw = inputDataw*0x10 + 5;
			} else if(pszStringInp[i]=='6'){
				inputDataw = inputDataw*0x10 + 6;
			} else if(pszStringInp[i]=='7'){
				inputDataw = inputDataw*0x10 + 7;
			} else if(pszStringInp[i]=='8'){
				inputDataw = inputDataw*0x10 + 8;
			} else if(pszStringInp[i]=='9'){
				inputDataw = inputDataw*0x10 + 9;
//====================================================
// [NSV3 Porting] support for case insensitivity of keys from keyboard
//====================================================
#ifdef _LINUX
			} else if(pszStringInp[i]=='A'||pszStringInp[i]=='a'){
				inputDataw = inputDataw*0x10 + 0xA;
			} else if(pszStringInp[i]=='B'||pszStringInp[i]=='b'){
				inputDataw = inputDataw*0x10 + 0xB;
			} else if(pszStringInp[i]=='C'||pszStringInp[i]=='c'){
				inputDataw = inputDataw*0x10 + 0xC;
			} else if(pszStringInp[i]=='D'||pszStringInp[i]=='d'){
				inputDataw = inputDataw*0x10 + 0xD;
			} else if(pszStringInp[i]=='E'||pszStringInp[i]=='e'){
				inputDataw = inputDataw*0x10 + 0xE;
			} else if(pszStringInp[i]=='F'||pszStringInp[i]=='f'){
				inputDataw = inputDataw*0x10 + 0xF;
			}
#else /* _LINUX */
			} else if(pszStringInp[i]=='A'){
				inputDataw = inputDataw*0x10 + 0xA;
			} else if(pszStringInp[i]=='B'){
				inputDataw = inputDataw*0x10 + 0xB;
			} else if(pszStringInp[i]=='C'){
				inputDataw = inputDataw*0x10 + 0xC;
			} else if(pszStringInp[i]=='D'){
				inputDataw = inputDataw*0x10 + 0xD;
			} else if(pszStringInp[i]=='E'){
				inputDataw = inputDataw*0x10 + 0xE;
			} else if(pszStringInp[i]=='F'){
				inputDataw = inputDataw*0x10 + 0xF;
			}
#endif /* _LINUX */
		}
	} else if( nCardinal == 0 ) {		// 8進数データ
		for(i=0;i<(int)_tcslen(pszStringInp);i++){
			if(pszStringInp[i]=='0'){
				inputDataw = inputDataw*8;
			} else if(pszStringInp[i]=='1'){
				inputDataw = inputDataw*8 + 1;
			} else if(pszStringInp[i]=='2'){
				inputDataw = inputDataw*8 + 2;
			} else if(pszStringInp[i]=='3'){
				inputDataw = inputDataw*8 + 3;
			} else if(pszStringInp[i]=='4'){
				inputDataw = inputDataw*8 + 4;
			} else if(pszStringInp[i]=='5'){
				inputDataw = inputDataw*8 + 5;
			} else if(pszStringInp[i]=='6'){
				inputDataw = inputDataw*8 + 6;
			} else if(pszStringInp[i]=='7'){
				inputDataw = inputDataw*8 + 7;
			}
		}
	}
	return( inputDataw );
}

// double値vvが、非数(NaN)または無限の場合に真を返し、有限(-INF<vv<INF)なら偽を返す
#ifdef _LINUX
	#define		isINFINITE(vv)		(0==_finite_os9( & (vv) ))
#else /*_LINUX*/
	#define		isINFINITE(vv)		(0==_finite(vv))
#endif /*_LINUX*/


// 逆スケール変換
// 計算中に無限になった場合は0として扱う
// ０割を防止
// nUnitCheckが!0の場合はスケール変換前(逆スケール変換後)の値をcheckDataに格納
// nUnitCheckが 0の場合はスケール変換後(逆スケール変換前)の値をcheckDataに格納
#define		INVERT_SCALING	\
					checkData = inputData;							\
					inputData -= dOfst;								\
					if( isINFINITE(inputData) ) inputData = 0.0;	\
					if( dProp != 0.0 ) inputData /= dProp;			\
					if( isINFINITE(inputData) ) inputData = 0.0;	\
					if(!ppNR->nUnitCheck) checkData = inputData;

//範囲チェックし、範囲外ならエラー終了
#define		RANGE_CHECK(_sw)										\
					nResult = NUM_RangeCheck((_sw), pHandle, checkData, ppNR, &nnrUpper, &nnrUnder, inputData);		\
					if(nResult != TRUE){							\
						return nResult;								\
					}


/**
	設定されているデータ型に従い文字列より数値に変換。

	@param pHandle <BR>
		I: ユーザDLLハンドルへのポインタ <BR>
	@param ppNR <BR>
		I: 数値入力部品情報	<BR>
	@param pszStringInp <BR>
		I: 入力文字列	<BR>
	@param numInp <BR>
		I: 変換後の数値	<BR>

	@return int
			: TRUE(1)	成功<BR>
			: FALSE(0)	失敗<BR>
			: -1		上限値オーバー<BR>
			: -2		下限値オーバー<BR>
			: -3		データ型範囲上限オーバー<BR>
			: -4		データ型範囲下限オーバー<BR>

	@author	98-10-13		T.Sota

	@see PNLNumNumberFromString()

  	@todo 1.	2009.11.18 [NSV840] NEX対応 SINT型およびLINT型の対応
  	@todo 2.	2012.06.13 [APT12-005]四捨五入の繰上げ精度を上げる処理を追加
*/
int NUM_NumNumberFromString(void *pHandle, PPANEL_NUM_RUN ppNR, _TCHAR *pszStringInp, PNUM_NUM numInp)
{
	short	nResult;
	double	dProp;
	double	dOfst;
	double inputData,checkData;
	WORD	wUnitNo;
	TCHAR	szUnit[10*2];
	int		i;

#ifdef _LINUX
	long	inputDataw;
	long	inputCheckw;	/* APT20-468対応 */
	char	cConv[STRING_MAX_CHAR+1];
#else
	__int64	inputDataw;
	TCHAR	szConvert[(STRING_MAX_CHAR+1)*2];
#endif

	if(_tcslen(pszStringInp)==1){
		TCHAR	wc = pszStringInp[0];
		if(wc == '.' || wc == '+' || wc == '-'){
			return -5;		// 不正な入力
		}
	}

	NUM_NUM_RUN nnrUnit  = ppNR->numrUnit;
	NUM_NUM_RUN nnrUpper = ppNR->numrInpUpper;
	NUM_NUM_RUN nnrUnder = ppNR->numrInpUnder;
	
	unsigned short	nType = NUM_nType( pHandle, ppNR );
	unsigned short	nSign = ppNR->nSign;
	unsigned short	nCardinal = ppNR->nCardinal;

	// 単位の処理
	wUnitNo = ppNR->wUnitNo;
	if(wUnitNo > 0 || ppNR->nUnit == 1 ){
		// 2003.07.22 [NSV5]ｽｹｰﾙ精度向上により、以下の処理改装
		if( ppNR->nUnit == 1 ) {
			// 単位Ｎｏ間接指定
			IPSSIsNumrData( &nnrUnit, (void*)&wUnitNo );
			if(wUnitNo < 1 || wUnitNo > UNIT_NUM_FIXED) {	/* NSV5:最大値に固定倍率を考慮 */
				goto NO_UNIT;
			}
		}

		// 格納タイプにより倍率／OFFSET値取得
		if( IPSSGetScaleFactor(	pHandle,wUnitNo, &dProp, &dOfst, szUnit ) == 0 ) {
			goto NO_UNIT;
		}

		if( dProp == 0.0 ){
			dProp = 1.0;
		}
	} else {

NO_UNIT:
		dProp = 1.0;
		dOfst = 0.0;
		szUnit[0]=0;
	}

	// 上限値 下限値の取得
	// 文字列→数値
	switch(nType){
		case NUM_SIZE_BYTE:  // byte
			if( nCardinal == CARDINAL_10 ){ // 10進
				if(nSign == 0){ // 符号なし
					numInp->nType = TYPE_WORD;
					_stscanf(pszStringInp,TEXT("%lf"),&inputData);

					INVERT_SCALING
					RANGE_CHECK(TYPE_BYTE)

#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.wData = (WORD)(BYTE)strtoul( cConv, NULL, 10 );
#else
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%d"),&numInp->data.bData);
#endif
				} else { // 符号あり
					numInp->nType = TYPE_SHORT;
					_stscanf(pszStringInp,TEXT("%lf"),&inputData);

					INVERT_SCALING
					RANGE_CHECK(TYPE_CHAR)

#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					sprintf( cConv, "%0.0lf", inputData );
#ifdef _LINUX
					numInp->data.sData = strtol( cConv, NULL, 10 );		//NSV3 porting: extra type conversion not required
#else
					numInp->data.sData = (short)(char)strtol( cConv, NULL, 10 );
#endif
#else
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%d"),&numInp->data.cData);
#endif
				}
			} else if( nCardinal == CARDINAL_16 ){ // 16進
#ifndef _LINUX
				_stscanf(pszStringInp,TEXT("%lx"),&inputDataw);
				if(nSign){
					numInp->nType = TYPE_SHORT;
					inputData = (double)(short)(inputDataw);
				} else {
					numInp->nType = TYPE_WORD;
					inputData = (double)(WORD)(inputDataw);
				}
#else /*LINUX*/
				_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw);
				inputData = (double)inputDataw;
#endif /*LINUX*/

				INVERT_SCALING
				RANGE_CHECK((nSign ? TYPE_CHAR : TYPE_BYTE))

				if(nSign){
					numInp->data.sData = (short)(char)ceil(inputData);
				} else {
					numInp->data.wData = (WORD)(BYTE)ceil(inputData);
				}
#ifdef _LINUX	/* OS9で%dの変換正常に動作せず */
				sprintf( cConv, "%0.0lf", inputData );
				numInp->data.wData = (WORD)(BYTE)strtoul( cConv, NULL, 10 );
#else
				_stprintf(szConvert,TEXT("%0.0lf"),inputData);
				_stscanf(szConvert,TEXT("%d"),&numInp->data.bData);
#endif
			}
			break;

		case NUM_SIZE_SHORT: // short
			if( nCardinal == CARDINAL_10 ){ // 10進
				if(nSign == 0){ // 符号なし
					numInp->nType = TYPE_WORD;
					_stscanf(pszStringInp,TEXT("%lf"),&inputData);

					INVERT_SCALING
					RANGE_CHECK(numInp->nType)

#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.wData = (WORD)strtoul( cConv, NULL, 10 );
#else
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%d"),&numInp->data.wData);
#endif
				} else { // 符号あり
					numInp->nType = TYPE_SHORT;
					_stscanf(pszStringInp,TEXT("%lf"),&inputData);

					INVERT_SCALING
					RANGE_CHECK(numInp->nType)

#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.wData = (short)strtol( cConv, NULL, 10 );
#else
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%d"),&numInp->data.sData);
#endif
				}
			} else if( nCardinal == CARDINAL_16 ){ // 16進
#ifdef _LINUX
				_stscanf(pszStringInp,TEXT("%lx"),&inputDataw);
				if(nSign){
					numInp->nType = TYPE_SHORT;
					inputData = (double)(inputDataw);
				} else {
					numInp->nType = TYPE_WORD;
					/* OS-9は最大32BitなのでULONGでのキャストが必要 2000.11.23 */
					inputData = (double)(unsigned long)inputDataw;
				}
#else /*OS9000*/
				_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw);
				inputData = (double)inputDataw;
#endif /*OS9000*/

				INVERT_SCALING
				RANGE_CHECK(numInp->nType)

				if(nSign){
					numInp->data.sData = (SHORT)ceil(inputData);
				} else {
					numInp->data.wData = (WORD)ceil(inputData);
				}
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
				sprintf( cConv, "%0.0lf", inputData );
				numInp->data.wData = (WORD)strtoul( cConv, NULL, 10 );
#else
				_stprintf(szConvert,TEXT("%0.0lf"),inputData);
				_stscanf(szConvert,TEXT("%d"),&numInp->data.wData);
#endif
			}
			break;
		
		case NUM_SIZE_LONG: // long
			if( nCardinal == CARDINAL_10 ){
				if(nSign == 0){
					numInp->nType = TYPE_ULONG;
					_stscanf(pszStringInp,TEXT("%lf"),&inputData);

					INVERT_SCALING
					RANGE_CHECK(numInp->nType)

#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.ulData = strtoul( cConv, NULL, 10 );
#else
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%lu"),&numInp->data.ulData);
#endif
				}else{
					numInp->nType = TYPE_LONG;
					_stscanf(pszStringInp,TEXT("%lf"),&inputData);

					INVERT_SCALING
					RANGE_CHECK(numInp->nType)

#ifdef _LINUX	/* OS9で%dの変換正常に動作せず */
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.lData = strtol( cConv, NULL, 10 );
#else
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%ld"),&numInp->data.lData);
#endif
				}
			}else if( nCardinal == CARDINAL_16 ){
#ifdef _LINUX
				if(nSign){
					numInp->nType = TYPE_LONG;
					inputDataw = 0;
					inputDataw=ato04X(pszStringInp,nCardinal);
					inputData = (double)inputDataw;
				} else {
					numInp->nType = TYPE_ULONG;
					inputData = 0;
					inputData=ato04X(pszStringInp,nCardinal);
				}
#else /*OS9000*/
				_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw);
				inputData = (double)inputDataw;
#endif /*OS9000*/

				INVERT_SCALING
				RANGE_CHECK(numInp->nType)

				if(nSign){
					numInp->data.lData = (LONG)ceil(inputData);
				} else {
					numInp->data.ulData = (ULONG)ceil(inputData);
				}
			}
			break;

		// todo 1.
		case NUM_SIZE_LLONG: // long long
			if( nCardinal == CARDINAL_10 ){
				numInp->nType = (nSign == 0) ? TYPE_ULINT : TYPE_LINT;
				_stscanf(pszStringInp,TEXT("%lf"),&inputData);

				// 「上下限範囲チェックをスケール変換後の値に対して実行する」が有効時は、逆変換
				INVERT_SCALING
				RANGE_CHECK(numInp->nType)

				// inputData[double] を numInp[LINT/ULINT]に変換
#ifdef _LINUX
				if( nSign == 0 ){
					// 符号なし
					if ( inputData >= 0.0 ){
						// 正値 or ゼロ
						numInp->data.ullData.h_ul = ( ULONG )floor( inputData / MAX_U32_F_1 );
						// todo 2. 表示する桁にあわせて繰り上げを行う。
						numInp->data.ullData.l_ul = ( ULONG )floor( PARTSCMN_AdvanceNumber( fmod( inputData, MAX_U32_F_1 ), ppNR->nDec ) );

					}else{
						// 負値
						// データ型範囲オーバー
						return	-3;
					}
				}else{
					// 符号あり
					if ( inputData >= 0.0 ){
						// 正値 or ゼロ
						numInp->data.llData.h_sl = ( LONG )floor( inputData / MAX_U32_F_1 );
						// todo 2. 表示する桁にあわせて繰り上げを行う。
						numInp->data.llData.l_ul = ( ULONG )floor( PARTSCMN_AdvanceNumber( fmod( inputData, MAX_U32_F_1 ), ppNR->nDec ) );
					}else{
						// 負値
						
#ifdef _LINUX
						//===========================================
						//[NSV3 Porting] Planio 678
						//Made changes for proper display of value when -858993592 value is entered
						//===========================================
						double inp_tmp = ( inputData + 1.0 ) / MAX_U32_F_1;
						long val = (long)inp_tmp;
						DWORD val_tmp = (DWORD)val;
						numInp->data.ullData.h_ul = val_tmp - 1;
						//===========================================
						//NSV3 porting: correct equation for negative LINT
						//===========================================
						numInp->data.ullData.l_ul = ( DWORD ) PARTSCMN_AdvanceNumber( fmod( -inputData, MAX_U32_F_1 ), ppNR->nDec ) * -1;	
#else
						numInp->data.ullData.h_ul = ( ( DWORD )( ( inputData + 1.0 ) / MAX_U32_F_1 ) ) - 1;
						numInp->data.ullData.l_ul = ( DWORD ) - PARTSCMN_AdvanceNumber( fmod( -inputData, MAX_U32_F_1 ), ppNR->nDec );
#endif
					}
				}
#else
				if(nSign == 0){
					// 符号なし
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%I64d"),&numInp->data.ullData);
				}else{
					// 符号あり
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%I64d"),&numInp->data.llData);
				}
#endif
			}
			break;

		case NUM_SIZE_FLOAT: // float
			numInp->nType = TYPE_FLOAT;
			_stscanf(pszStringInp,TEXT("%lf"),&inputData);

			INVERT_SCALING
			nResult = NUM_RangeCheckDouble(pHandle, checkData, ppNR);
			if(nResult != TRUE){
				return nResult;
			}

			numInp->data.fData = (float)inputData;
			break;

		case NUM_SIZE_DOUBLE: // LREAL
			numInp->nType = TYPE_DOUBLE;
			_stscanf(pszStringInp,TEXT("%lf"),&inputData);
			
			INVERT_SCALING
			nResult = NUM_RangeCheckDouble(pHandle, checkData, ppNR);
			if(nResult != TRUE){
				return nResult;
			}

			numInp->data.dData = inputData;
			break;

		case NUM_SIZE_BCD_SHORT:
		case NUM_SIZE_BCD_LONG:
			// BCDは10進数のみ
			if(nSign == 0){ // 符号なし
				numInp->nType = (nType==NUM_SIZE_BCD_SHORT)? TYPE_WORD:TYPE_ULONG;
#ifdef _LINUX
				_stscanf(pszStringInp,TEXT("%lf"),&inputData);
#else /*OS9000*/
				_stscanf(pszStringInp,TEXT("%lf"),&inputData);
#endif /*OS9000*/

				if(ppNR->nInpUpperFg && ppNR->addressInpUpper.nType >= TYPE_LOCAL){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					short	fErr;
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUpper.data.wData = IPSSConvBcd2Bin(nnrUpper.data.wData,0,0,&fErr,4);
					} else {
						nnrUpper.data.ulData = IPSSConvDBcd2Bin(nnrUpper.data.ulData,0,0,&fErr,8);
					}
				}
				if(ppNR->nInpUnderFg && ppNR->addressInpUnder.nType >= TYPE_LOCAL){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					short	fErr;
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUnder.data.wData = IPSSConvBcd2Bin(nnrUnder.data.wData,0,0,&fErr,4);
					} else {
						nnrUnder.data.ulData = IPSSConvDBcd2Bin(nnrUnder.data.ulData,0,0,&fErr,8);
					}
				}

				INVERT_SCALING
				RANGE_CHECK(numInp->nType)

				// 2000.2.16 BIN -> BCD
				short n[8];
#ifdef _LINUX
				if(inputData >= 0){
					inputDataw = (long)(inputData+0.5);
				} else {
					inputDataw = (long)(inputData-0.5);
				}
#else /* _OS9000 */
				if(inputData >= 0){
					inputDataw = (__int64)(inputData+0.5);
				} else {
					inputDataw = (__int64)(inputData-0.5);
				}
#endif /* _OS9000 */
					for(i=0;i<8;i++){
						n[i] = (short)(inputDataw % 10);
						inputDataw /=10;
					}
					inputDataw = 0;
					for(i=7;i>=0;i--){
						inputDataw <<=4;
						inputDataw += n[i];
					}
				if(nType==NUM_SIZE_BCD_SHORT){
					if(inputData < 0.0) return -4;
					if(inputData > 9999.0) return -3;
					numInp->data.wData = (WORD)inputDataw;
				} else {
					if(inputData < 0.0) return -4;
					if(inputData > 99999999.0) return -3;
					numInp->data.ulData = (ULONG)inputDataw;
				}
			} else {
				numInp->nType = (nType==NUM_SIZE_BCD_SHORT)? TYPE_SHORT:TYPE_LONG;
				int i;
				long inputDataw1;		// 2000.2.9 Bugfix
#ifdef _LINUX
				_stscanf(pszStringInp,TEXT("%lf"),&inputData);
#else
				_stscanf(pszStringInp,TEXT("%lf"),&inputData);
#endif

				if(ppNR->nInpUpperFg && ppNR->addressInpUpper.nType >= TYPE_LOCAL){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					short	fErr;
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUpper.data.sData = IPSSConvBcd2Bin(nnrUpper.data.sData,1,nCardinal,&fErr,4);
					} else {
						nnrUpper.data.lData = IPSSConvDBcd2Bin(nnrUpper.data.lData,1,nCardinal,&fErr,8);
					}
				}
				if(ppNR->nInpUnderFg && ppNR->addressInpUnder.nType >= TYPE_LOCAL){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					short	fErr;
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUnder.data.sData = IPSSConvBcd2Bin(nnrUnder.data.sData,1,nCardinal,&fErr,4);
					} else {
						nnrUnder.data.lData = IPSSConvDBcd2Bin(nnrUnder.data.lData,1,nCardinal,&fErr,8);
					}
				}

				INVERT_SCALING
				RANGE_CHECK(numInp->nType)

				// BIN -> BCD
#ifdef _LINUX
				if(inputData >= 0){
					inputDataw = (long)(inputData+0.5);
				} else {
					inputDataw = (long)(inputData-0.5);
				}
#else /* _OS9000 */
				if(inputData >= 0){
					inputDataw = (__int64)(inputData+0.5);
				} else {
					inputDataw = (__int64)(inputData-0.5);
				}
#endif /* _OS9000 */
				/* APT20-468 比較する値を整数で保持 2002.03.13 T.Shimizu */
				inputCheckw = inputDataw;

				short n[8];
				long nBcdSign = 1;

				if(inputDataw < 0){
					inputDataw = inputDataw*(-1);
					nBcdSign = -1;
				}
					for(i=0;i<8;i++){
						n[i] = (short)(inputDataw % 10);
						inputDataw /=10;
					}
					inputDataw = 0;
					for(i=7;i>=0;i--){
						inputDataw <<=4;
						inputDataw += n[i];
					}
				if(nBcdSign < 0){
					inputDataw *= (-1);
				}
				/* APT20-468 比較する値を実数から整数に変更 2002.03.13 T.Shimizu */
				if(nType==NUM_SIZE_BCD_SHORT){
					if((nCardinal & 1) == 0){		/* BCD1 */
						if(inputCheckw < -999) return -4;
						if(inputCheckw > 9999) return -3;
					} else {
						if(inputCheckw < -7999) return -4;
						if(inputCheckw > 7999) return -3;
					}
					if(inputDataw < 0){
						if((nCardinal & 1)==0)		/* BCD1 */
							numInp->data.sData = (short)(-inputDataw) | 0xf000;
						else
							numInp->data.sData = (short)(-inputDataw) | 0x8000;
					} else
						numInp->data.sData = (short)inputDataw;
				} else {
					if((nCardinal & 1) == 0){		/* BCD1 */
						if(inputCheckw < -9999999) return -4;
						if(inputCheckw > 99999999) return -3;
					} else {
						if(inputCheckw < -79999999) return -4;
						if(inputCheckw > 79999999) return -3;
					}
#ifdef	_LINUX
					// [SAKAUE_2000_09_28]
					// [変数inputDatawはlong型(Win版では_int64)のため0x80000000以上はマイナスと判断されてしまう]
					// [変数inputData(double型)で正負の判定を実施するように修正する]
					if(inputData < 0){
						if((nCardinal & 1)==0)		/* BCD1 */
							numInp->data.lData = (long)(-inputDataw) | 0xf0000000;
						else
							numInp->data.lData = (long)(-inputDataw) | 0x80000000;
					} else
						numInp->data.lData = (long)inputDataw;
#else
					if(inputDataw < 0){
						if((nCardinal & 1)==0)		/* BCD1 */
							numInp->data.lData = (long)(-inputDataw) | 0xf0000000;
						else
							numInp->data.lData = (long)(-inputDataw) | 0x80000000;
					} else
						numInp->data.lData = (long)inputDataw;
#endif
				}
			}
			break;

		case NUM_SIZE_OB_BYTE:
			if( nCardinal == 0 ){	// OCT
#ifdef _LINUX
				_stscanf(pszStringInp,TEXT("%lo"),&inputDataw);
#else /*OS9000*/
				_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw);
#endif /*OS9000*/
			} else {				// BIN
				int i;
				inputDataw = 0;
				for(i=0;i<(int)_tcslen(pszStringInp);i++){
					if(pszStringInp[i]=='1'){
						inputDataw = inputDataw*2 + 1;
					} else if(pszStringInp[i]=='0'){
						inputDataw = inputDataw*2;
					}
				}
			}
			numInp->nType = TYPE_WORD;
#ifndef _LINUX /* OS-9は最大32BitなのでULONGでのキャストが必要 2000.11.23 */
			inputData = (double)(unsigned long)inputDataw;
#else
			inputData = (double)inputDataw;
#endif

			INVERT_SCALING
			RANGE_CHECK(TYPE_BYTE)

			numInp->data.wData = (WORD)ceil(inputData);
			break;

		case NUM_SIZE_OB_SHORT:
			if( nCardinal == 0 ){	// OCT
#ifdef _LINUX
				_stscanf(pszStringInp,TEXT("%lo"),&inputDataw);
#else /*LINUX*/
				_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw);
#endif /*LINUX*/
				if(nSign){
					numInp->nType = TYPE_SHORT;
					inputData = (double)inputDataw;
				} else {
					numInp->nType = TYPE_WORD;
#ifdef _LINUX /* OS-9は最大32BitなのでULONGでのキャストが必要 2000.11.23 */
					inputData = (double)(unsigned long)inputDataw;
#else
					inputData = (double)inputDataw;
#endif
				}
			} else {				// BIN
				int i;
				inputDataw = 0;
				for(i=0;i<(int)_tcslen(pszStringInp);i++){
					if(pszStringInp[i]=='1'){
						inputDataw = inputDataw*2 + 1;
					} else if(pszStringInp[i]=='0'){
						inputDataw = inputDataw*2;
					}
				}
				if(nSign){
					numInp->nType = TYPE_SHORT;
					inputData = (double)inputDataw;
				} else {
					numInp->nType = TYPE_WORD;
#ifdef _LINUX /* OS-9は最大32BitなのでULONGでのキャストが必要 2000.11.23 */
					inputData = (double)(unsigned long)inputDataw;
#else
					inputData = (double)inputDataw;
#endif
				}
			}

			INVERT_SCALING
			RANGE_CHECK(numInp->nType)

			if(nSign){
				numInp->data.sData = (SHORT)ceil(inputData);
			} else {
				numInp->data.wData = (WORD)ceil(inputData);
			}
			break;

		case NUM_SIZE_OB_LONG:
			if( nCardinal == 0 ){	// OCT
#ifdef _LINUX
				//  [文字列から8進数データを作成する]
				if(nSign){
					numInp->nType = TYPE_LONG;
					inputDataw = 0;
					inputDataw=ato04X(pszStringInp,nCardinal);
					inputData = (double)inputDataw;
				} else {
					numInp->nType = TYPE_ULONG;
					inputData = 0;
					inputData=ato04X(pszStringInp,nCardinal);
				}
#else /*OS9000*/
				numInp->nType = TYPE_ULONG;
				_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw);
				inputData = (double)inputDataw;
#endif /*OS9000*/
			} else {	// BIN
				int i;
				if(nSign){
					numInp->nType = TYPE_LONG;
					inputDataw = 0;
					for(i=0;i<(int)_tcslen(pszStringInp);i++){
						if(pszStringInp[i]=='1'){
							inputDataw = inputDataw*2 + 1;
						} else if(pszStringInp[i]=='0'){
							inputDataw = inputDataw*2;
						}
					}
					inputData = (double)inputDataw;
				} else {
					numInp->nType = TYPE_ULONG;
					inputData = 0;
					for(i=0;i<(int)_tcslen(pszStringInp);i++){
						if(pszStringInp[i]=='1'){
							inputData = inputData*2 + 1;
						} else if(pszStringInp[i]=='0'){
							inputData = inputData*2;
						}
					}
				}
			}

			INVERT_SCALING
			RANGE_CHECK(numInp->nType)

			if(nSign){
				numInp->data.lData = (LONG)ceil(inputData);
			} else {
				numInp->data.ulData = (ULONG)ceil(inputData);
			}
			break;
	}
	return(TRUE);
}
