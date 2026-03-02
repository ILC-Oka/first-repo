//	@(h) OnEvent.cpp  [SAKAUE_2000_10_14 RangeCheckDoubleでの処理をPNLIsNumDouble()に移動]
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_09 符号無し2進数で0x80000000を扱う場合、inputDatawを使うとマイナス値となる]
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_05 TYPE_NONのときにはチェックしない]
//	@(h) OnEvent.cpp  [SAKAUE_2000_10_03 上限値が0以下の場合マイナス方向に値を変更可能となるように修正]
//	@(h) OnEvent.cpp  [SAKAUE_2000_09_2 実数データとして認められない場合は0となり処理を続行する]
//	@(h) OnEvent.cpp  [SAKAUE_2000_09_28 変数inputData(double型)で正負の判定を実施するように修正する]
//	@(h) OnEvent.cpp  [SAKAUE_2000_09_26 BCDの場合の数値文字列長は8文字とし、8文字を越える場合はスペースで置換える]
//	@(h) OnEvent.cpp  [SAKAUE_2000_09_26 inputDataの補正に関数ceilを使用する]
//	@(h) OnEvent.cpp
//	@(s) 
//		ビットランプ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		ビットランプ部品に関するOnEvent関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "StructSumRot.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX
extern int SUM_NumStringFromNumber(void *pHandle, int nSelect, TCHAR *pszStringDisp, PNUM_NUM_RUN pnnrThis,double *dRawVal,double *dResultVal);
#else /*_LINUX*/
extern int NumStringFromNumber(void *pHandle, int nSelect, TCHAR *pszStringDisp, PNUM_NUM_RUN pnnrThis,double *dRawVal,double *dResultVal);
#endif /*_LINUX*/

static BOOL GetEventPosition( void *pHandle,  short *nSign, short *nPos );
static BOOL UpdateValue( void* pHandle, short nSign, short nPos, TCHAR* szNum, double *dRawVal, double *dResultVal );
static BOOL GetLimitUpperAndUnder( PPARTS_STRUCT_RUN ppNR, PNUM_NUM_RUN nnrUpperDiff, PNUM_NUM_RUN nnrUnderDiff);
/*
 *
 * @todo 1. 	2014.09.22 [WinRun] 入力上下限の改善対応
 */
static short RangeCheck(void *pHandle, unsigned short nType, double inputData, short fCheckUpper,short fCheckUnder,
						PNUM_NUM_RUN pnnrUpper,PNUM_NUM_RUN pnnrUnder,double inputData1,short nUnitCheck)
{
	double dUpper, dUnder;

//	Ver.1.00A	[負の数値が正しくチェックされない]
	short s1;
	WORD w1;
	long l1;
	unsigned long ul1;
	_TCHAR szComp1[101],szComp2[101];

// todo 1. サムロータリスイッチの入力上下限処理
	void* pMem;
	PPARTS_STRUCT_RUN partsData;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	double dResultVal=0.0;
	double dRawVal=0.0,dCheckVal=0.0;
	int nRet;
	TCHAR szNum[(STRING_MAX_CHAR+1)*2] = {0};
	memset( szNum, 0, sizeof(TCHAR)*(STRING_MAX_CHAR+1)*2);
	if (partsData->nLimitType == 1) {
		nRet = SUM_NumStringFromNumber(pHandle, 0, szNum, NULL, &dRawVal, &dResultVal);
		if (nRet != FALSE) {
			dCheckVal = (partsData->nUnitCheck)? dResultVal:dRawVal; 	// 変換後の値と比較するか？ 生値と比較するか？
		}
	}
	_stprintf(szComp1,("%lf"),inputData);
	_stscanf(szComp1,("%lf"),&inputData);
	if(fCheckUpper &&  pnnrUpper->nType != TYPE_NON ){
		if(pnnrUpper->nType == TYPE_DOUBLE){
			dUpper = pnnrUpper->data.dData;
		} else {
			switch(nType){
				case TYPE_WORD:
					IPSSIsNumrData(pnnrUpper,(void *)&w1);
					dUpper = w1;
					break;
				case TYPE_SHORT:
					IPSSIsNumrData(pnnrUpper,(void *)&s1);
					dUpper = s1;
					break;
				case TYPE_ULONG:
					IPSSIsNumrData(pnnrUpper,(void *)&ul1);
					dUpper = ul1;
					break;
				case TYPE_LONG:
					IPSSIsNumrData(pnnrUpper,(void *)&l1);
					dUpper = l1;
					break;
			}
		}
		// todo 1.サムロータリスイッチの入力上下限処理
		// 入力上限の差値を指定時
		
		if ( partsData->nLimitType == 1 ) {
			dUpper += dCheckVal;
		}
		
//		if( inputData > (__int64)dUpper )
		_stprintf(szComp2,("%lf"),dUpper);
		_stscanf(szComp2,("%lf"),&dUpper);
		if( inputData > dUpper )
			return -1;
	}
	
	if(fCheckUnder && pnnrUnder->nType != TYPE_NON ){
		if(pnnrUnder->nType == TYPE_DOUBLE){
			dUnder = pnnrUnder->data.dData;
		} else {
			switch(nType){
				case TYPE_WORD:
					IPSSIsNumrData(pnnrUnder,(void *)&w1);
					dUnder = w1;
					break;
				case TYPE_SHORT:
					IPSSIsNumrData(pnnrUnder,(void *)&s1);
					dUnder = s1;
					break;
				case TYPE_ULONG:
					IPSSIsNumrData(pnnrUnder,(void *)&ul1);
					dUnder = ul1;
					break;
				case TYPE_LONG:
					IPSSIsNumrData(pnnrUnder,(void *)&l1);
					dUnder = l1;
					break;
			}
		}
		// todo 1. サムロータリスイッチの入力上下限処理
		// 入力下限の差値を指定時
		if ( partsData->nLimitType == 1 ) {
			if (partsData->nSign == 0 && dUnder > dCheckVal) {
				dUnder = 0;
			}else{
				dUnder = dCheckVal - dUnder;
			}
		}
//		if( inputData < (__int64)dUnder )
		_stprintf(szComp2,("%lf"),dUnder);
		_stscanf(szComp2,("%lf"),&dUnder);
		if( inputData < dUnder )
			return -2;
	}
	if(nUnitCheck) inputData = inputData1;		// スケール変換後の値で比較するときでも実際の書き込みデータが範囲に入っているか調べる
	switch(nType){
		case TYPE_WORD:
			if(inputData > 65535)
				return -3;
			break;
		case TYPE_SHORT:
			if(inputData > 32767)
				return -3;
			if(inputData < -32768)
				return -4;
			break;
		case TYPE_ULONG:
#ifdef _LINUX
			if(inputData > 0xffffffff)
#else //_LINUX	
			if(inputData > 4294967295)
	#endif //_LINUX					
				return -3;
			break;
		case TYPE_LONG:
			if(inputData > 2147483647)
				return -3;
			if(inputData+1 < (-2147483647))
				return -4;
			break;
	}
	return(TRUE);
}

//	Ver.1.00A	[floatの範囲チェックが機能しない]
static short RangeCheckDouble(void *pHandle, unsigned short nType, double inputData, short fCheckUpper,short fCheckUnder,
							  PNUM_NUM_RUN pnnrUpper,PNUM_NUM_RUN pnnrUnder)
{
	double dUpper, dUnder;
/* todo 1. 2014.09.18 サムロータリスイッチの入力上下限処理 */
	void* pMem;
	PPARTS_STRUCT_RUN partsData;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	double dResultVal=0.0;
	double dRawVal=0.0,dCheckVal=0.0;
	int nRet;
	TCHAR szNum[(STRING_MAX_CHAR+1)*2] = {0};
	memset( szNum, 0, sizeof(TCHAR)*(STRING_MAX_CHAR+1)*2);
	if (partsData->nLimitType == 1) {
		nRet = SUM_NumStringFromNumber(pHandle, 0, szNum, NULL, &dRawVal, &dResultVal);
		if (nRet != FALSE) {
			dCheckVal = (partsData->nUnitCheck)? dResultVal:dRawVal; 	// 変換後の値と比較するか？ 生値と比較するか？
		}
	}
/* todo 1. 2014.09.18 サムロータリスイッチの入力上下限処理 */

	if(fCheckUpper && pnnrUpper->nType != TYPE_NON )
	{
		dUpper=IPSSIsNumrDouble(pnnrUpper);			// 固定
		// todo 1. サムロータリスイッチの入力上下限処理
		// 入力上限の差値を指定時
		if ( partsData->nLimitType == 1 ) {
			dUpper += dCheckVal;
		}
		if( inputData > dUpper )
			return -1;
	}
	
	if(fCheckUnder && pnnrUnder->nType != TYPE_NON )
	{
		dUnder=IPSSIsNumrDouble(pnnrUnder);			// 固定
		// todo 1. サムロータリスイッチの入力上下限処理
		// 入力下限の差値を指定時
		if ( partsData->nLimitType == 1 ) {
			if (partsData->nSign == 0 && dUnder > dCheckVal) {
				dUnder = 0;
			}else{
				dUnder = dCheckVal - dUnder;
			}
		}
		if( inputData < dUnder )
			return -2;
	}
	return(TRUE);
}

/**
 *  文字列から数値に変換する関数です。\n
 * 指定された数値格納形式で文字列を数値に変換する。また、単位No.が指定されていれば、倍率・OFFSETも考慮する。
 * @param void   *pHandle \n
 *         I: 部品ハンドルのポインタ  \n
 * @param PPARTS_STRUCT_RUN ppNR \n
 *         I: 部品動画構造体のポインタ  \n
 * @param TCHAR *pszStringInp \n
 *         I: 数値変換する文字列データ  \n
 * @param PNUM_NUM numInp \n
 *         O: 変換した数値を保管するNUM_NUMデータ  \n
 *
 * @return int 1:成功 / 0:値が無効 /-1:データ型範囲上限オーバー/-2:データ型範囲下限オーバー/\n
 *            -3:データ型範囲上限オーバー/-4:データ型範囲下限オーバー \n
 *
 * @see EventParts(),DrawParts()
 * @note 2003.07.17 Ver5ｽｹｰﾙ精度向上のため,倍率・OFFSETの格納形式変更
 */
// MODULE   : PNLNumNumberFromString
// ABSTRACT : 文字列より数値に変換
// FUNCTION : 
// NOTE     : 
// RETURN   : TRUE(1)	成功
//			: FALSE(0)	失敗
//			: -1		上限値オーバー
//			: -2		下限値オーバー
//			: -3		データ型範囲上限オーバー
//			: -4		データ型範囲下限オーバー
// CREATE   : 98-10-13    T.Sota
// UPDATE   : none
static int PNLNumNumberFromString(void *pHandle, PPARTS_STRUCT_RUN ppNR,_TCHAR *pszStringInp,PNUM_NUM numInp) 
{
	NUM_NUM_RUN nnrUnit;
	NUM_NUM_RUN nnrUpper;
	NUM_NUM_RUN nnrUnder;
	unsigned short nInt;
	unsigned short nDec;
	unsigned short nType;
	unsigned short nSign;
	unsigned short nCardinal;
	double dProp;
	double dOfst;
	short nResult;
	double inputData,checkData;
	__int64 inputDataw = 0; // NVS3 PORTING: Initialized to 0 because of which it doesn't take any garbage value
	__int64 inputCheckw;	/* APT20-468対応 */
	float fdata;
	WORD wUnitNo;
	NUM_NUM numProp,numOfst;
	TCHAR szUnit[10*2],wc;
	TCHAR szConvert[(STRING_MAX_CHAR+1)*2];
#ifdef _LINUX
	char	cConv[STRING_MAX_CHAR+1];
	ULONG	ulData;
	short	nBcdKeta;
	double	dPropChk;
#endif /*_LINUX*/

	short fErr;
	double d,dCheck;
#ifdef	NB_V1
	int 	j;
#endif

	if(_tcslen(pszStringInp)==1){
		wc = pszStringInp[0];
		if(wc == '.' || wc == '+' || wc == '-') return -5;		// 不正な入力
	}
	nnrUnit = ppNR->numrUnit;
	nnrUpper = ppNR->numrUVal;
	nnrUnder = ppNR->numrLVal;
	nInt = ppNR->nInt;
	nDec = ppNR->nDec;
	nType = ppNR->nType;
	nSign = ppNR->nSign;
	nCardinal = ppNR->nCardinal;

	// 単位の処理
	wUnitNo = ppNR->wUnitNo;
	if(wUnitNo > 0 || ppNR->nUnit == 1 ){
		// 2003.07.22 [NSV5]ｽｹｰﾙ精度向上により、以下の処理改装
		if( ppNR->nUnit == 1 ){
			IPSSIsNumrData( &nnrUnit, (void*)&wUnitNo );
			if(wUnitNo < 1 || wUnitNo > UNIT_NUM_FIXED) {	/* NSV5:最大値に固定倍率を考慮 */
				goto NO_UNIT;
			}
		}
		// 格納タイプにより倍率／OFFSET値取得
		if( IPSSGetScaleFactor(	pHandle,wUnitNo, &dProp, &dOfst, szUnit ) == 0 ) {
			goto NO_UNIT;
		}
		if(dProp == 0.0) dProp = 1.0;
	} else {
NO_UNIT:
		dProp = 1.0;
		dOfst = 0.0;
		szUnit[0]=0;
	}

	// 上限値 下限値の取得
	// 文字列→数値
	// APT20-441 double型をINT系に代入する時にはdouble→文字列→INT系で変換する 2002.03.09 T.Shimizu */
	/* XXX */
	switch(nType){
		case NUM_SIZE_SHORT: // short
			if( nCardinal == CARDINAL_10 ){ // 10進
				if(nSign == 0){ // 符号なし
					numInp->nType = TYPE_WORD;	
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(pHandle, TYPE_WORD, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
									&nnrUpper, &nnrUnder ,inputData,ppNR->nUnitCheck)) != TRUE){
						return nResult;
					}
#ifdef _LINUX
					/* 有効な最下桁の右側が変化した場合を考慮 */
					if ( (fmod(inputData,1)>=(double)0.89)  && (fmod(inputData,1)<=(double)0.91)  ||
						 (fmod(inputData,1)<=(double)-0.89) && (fmod(inputData,1)>=(double)-0.91) ){
						inputData -= (double)(fmod(inputData,1));
					}
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.wData = (WORD)strtoul( cConv, NULL, 10 );
#else /*_LINUX*/
					_stprintf(szConvert,TEXT("%f"),inputData);
					_stscanf(szConvert,TEXT("%d"),&numInp->data.wData);
#endif /*_LINUX*/
				} else if(nSign == 1){ // 符号あり
					numInp->nType = TYPE_SHORT;
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(pHandle, TYPE_SHORT, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
									&nnrUpper, &nnrUnder ,inputData,ppNR->nUnitCheck)) != TRUE){
						return nResult;
					}
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					/* 有効な最下桁の右側が変化した場合を考慮 */
					if ( (fmod(inputData,1)>=(double)0.89)  && (fmod(inputData,1)<=(double)0.91)  ||
						 (fmod(inputData,1)<=(double)-0.89) && (fmod(inputData,1)>=(double)-0.91) ){
						inputData -= (double)(fmod(inputData,1));
					}
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.sData = (short)strtol( cConv, NULL, 10 );
#else /*_LINUX*/
					_stprintf(szConvert,TEXT("%f"),inputData);
					_stscanf(szConvert,TEXT("%d"),&numInp->data.sData);
#endif /*_LINUX*/
				}
			} else if( nCardinal == CARDINAL_16 ){ // 16進
				numInp->nType = TYPE_WORD;
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
				_stscanf(pszStringInp,("%lx"),&inputDataw);
				if(nSign){
					numInp->nType = TYPE_SHORT;
					inputData = (double)(inputDataw);
				} else {
					numInp->nType = TYPE_WORD;
					/* OS-9は最大32BitなのでULONGでのキャストが必要 2000.11.23 */
					inputData = (double)(unsigned long)inputDataw;
				}
#else /*_LINUX*/
				_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw);
				if(nSign){
					inputData = (double)((short)inputDataw);
				} else {
					inputData = (double)inputDataw;
				}
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if((nResult = RangeCheck(pHandle, (nSign)? TYPE_SHORT:TYPE_WORD, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
				sprintf( cConv, "%0.0lf", inputData );
				numInp->data.wData = (WORD)strtoul( cConv, NULL, 10 );
#else
				numInp->data.wData = (WORD)ceil(inputData);
#endif				
			}				
			break;
		case NUM_SIZE_LONG: // long
			if( nCardinal == CARDINAL_10 ){
				if(nSign == 0){
					numInp->nType = TYPE_ULONG;
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(pHandle, TYPE_ULONG, checkData, ppNR->addressUVal.nType,ppNR->addressLVal.nType,
									&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
						return nResult;
					}
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					/* 有効な最下桁の右側が変化した場合を考慮 */
					if ( (fmod(inputData,1)>=(double)0.89)  && (fmod(inputData,1)<=(double)0.91)  ||
						 (fmod(inputData,1)<=(double)-0.89) && (fmod(inputData,1)>=(double)-0.91) ){
						inputData -= (double)(fmod(inputData,1));
					}
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.ulData = strtoul( cConv, NULL, 10 );
#else /*_LINUX*/
					_stprintf(szConvert,TEXT("%f"),inputData);
					_stscanf(szConvert,TEXT("%lu"),&numInp->data.ulData);
#endif /*_LINUX*/
				}
				else if(nSign == 1){
					numInp->nType = TYPE_LONG;
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(pHandle, TYPE_LONG, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
									&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
						return nResult;
					}
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					/* 有効な最下桁の右側が変化した場合を考慮 */
					if ( (fmod(inputData,1)>=(double)0.89)  && (fmod(inputData,1)<=(double)0.91)  ||
						 (fmod(inputData,1)<=(double)-0.89) && (fmod(inputData,1)>=(double)-0.91) ){
						inputData -= (double)(fmod(inputData,1));
					}
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.lData = strtol( cConv, NULL, 10 );
#else /*_LINUX*/
					_stprintf(szConvert,TEXT("%f"),inputData);
					_stscanf(szConvert,TEXT("%ld"),&numInp->data.lData);
#endif /*_LINUX*/
				}
			}else if( nCardinal == CARDINAL_16 ){
				numInp->nType = TYPE_ULONG;
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
				_stscanf(pszStringInp,("%lx"),&inputDataw);
#else /*_LINUX*/
				_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
				if(nSign)
					inputData = (double)((long)inputDataw);
				else
					inputData = (double)inputDataw;
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if((nResult = RangeCheck(pHandle, (nSign)? TYPE_LONG:TYPE_ULONG, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				numInp->data.ulData = (ULONG)ceil(inputData);
			}
			break;
		case NUM_SIZE_FLOAT: // float
			numInp->nType = TYPE_FLOAT;

			_stscanf(pszStringInp,("%lf"),&d);
			dCheck = d;
			d = (d - dOfst)/dProp;						
			if(!ppNR->nUnitCheck) dCheck = d;	// 単位逆変換してチェックする

			if((nResult = RangeCheckDouble(pHandle, TYPE_FLOAT, dCheck, ppNR->addressUVal.nType,ppNR->addressLVal.nType, &nnrUpper, &nnrUnder)) != TRUE)
				return nResult;

			numInp->data.fData = (float)d;
			break;
		case NUM_SIZE_BCD_SHORT:
		case NUM_SIZE_BCD_LONG:
			if(nSign == 0){ // 符号なし
				numInp->nType = (nType==NUM_SIZE_BCD_SHORT)? TYPE_WORD:TYPE_ULONG;
				int i;
				switch(nCardinal & 0xe){
				case 0:		/* dec */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
					// [SAKAUE_2000_09_26]
					// [BCDの場合の数値文字列長は8文字とする]
					// [8文字を越える場合はスペースで置換える]
#ifdef	NB_V1
					j = 0;
#else
					int j=0;
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
					/* APT20-467 倍率指定時の桁数を算出する 2002.03.13 T.Shimizu(S) */
					nBcdKeta=8;
					dPropChk=dProp/10;
					while( dPropChk >= 1 ){
						nBcdKeta+=1;
						dPropChk/=10;
					}					
					/* APT20-467 倍率指定時の桁数を算出する 2002.03.13 T.Shimizu(E) */
					for(i=(int)(_tcslen(pszStringInp)-1);i>=0;i--){
						if( pszStringInp[i] == '.' ) {i--; break;}
					}
					if(i==0) i=(int)(_tcslen(pszStringInp)-1);
					for(;i>=0;i--,j++){
						if(j>=nBcdKeta)	pszStringInp[i] = ' ';	/* APT20-467 */
					}
					_stscanf(pszStringInp,("%lf"),&inputData);	
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
#else /*_LINUX*/
					_stscanf(pszStringInp,TEXT("%I64d"),&inputDataw);	// 2000.2.17
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
					break;
				case 2:		/* hex */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
					_stscanf(pszStringInp,("%lx"),&inputDataw);
#else /*_LINUX*/
					_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
					break;
				case 4:		/* oct */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
					_stscanf(pszStringInp,("%lo"),&inputDataw);
#else /*_LINUX*/
					_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
					break;
				case 8:		/* bin */
					inputDataw = 0;
					for(i=0;i<(int)_tcslen(pszStringInp);i++){
						if(pszStringInp[i]=='1'){
							inputDataw = inputDataw*2 + 1;
						} else if(pszStringInp[i]=='0'){
							inputDataw = inputDataw*2;
						}
					}
					break;
				}

/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
				if((nCardinal & 0xe) != 0){
					inputData = (double)inputDataw;
				}
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if(ppNR->addressUVal.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUpper.data.wData = IPSSConvBcd2Bin(nnrUpper.data.wData,0,0,&fErr,4);
					} else {
						nnrUpper.data.ulData = IPSSConvDBcd2Bin(nnrUpper.data.ulData,0,0,&fErr,8);
					}
				}
				if(ppNR->addressLVal.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUnder.data.wData = IPSSConvBcd2Bin(nnrUnder.data.wData,0,0,&fErr,4);
					} else {
						nnrUnder.data.ulData = IPSSConvDBcd2Bin(nnrUnder.data.ulData,0,0,&fErr,8);
					}
				}
				if((nResult = RangeCheck(pHandle, numInp->nType, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}

				// 2000.2.16 BIN -> BCD
				short n[8];
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
				_stprintf(szConvert,("%f"),inputData);
				_stscanf(szConvert,("%ld"),&inputDataw);
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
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
					switch(nCardinal & 0xe){
					case 0:		/* dec */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
						// [SAKAUE_2000_09_26]
						// [BCDの場合の数値文字列長は8文字とする]
						// [8文字を越える場合はスペースで置換える]
#ifdef	NB_V1
						j = 0;
#else
						int j=0;
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
						/* APT20-467 倍率指定時の桁数を算出する 2002.03.13 T.Shimizu(S) */
						nBcdKeta=8;
						if( dProp > 1 ){			/* 10倍以上の時 */
							dPropChk=dProp/10;
							while( dPropChk >= 1 ){
								nBcdKeta+=1;
								dPropChk/=10;
							}					
						}
						/* APT20-467 倍率指定時の桁数を算出する 2002.03.13 T.Shimizu(E) */
						for(i=(int)(_tcslen(pszStringInp)-1);i>=0;i--){
							if( pszStringInp[i] == '.' ) {i--; break;}
						}
						if(i==0) i=(int)(_tcslen(pszStringInp)-1);
						for(;i>=0;i--,j++){
							if(j>=nBcdKeta){	/* APT20-467 */
								if(pszStringInp[i]=='+' || pszStringInp[i]=='-'){	// 00.12.4 K.Konomi 修正
									if(i > 0){
										_tcscpy(pszStringInp,&pszStringInp[i-1]);
									}
									break;
								/* APT20-469 桁オーバーの数字の場合は[0]とする 2002.03.13 T.Shimizu */
								} else if(pszStringInp[i]>='0' && pszStringInp[i]<='9'){
									pszStringInp[i] = '0';
								} else {
									pszStringInp[i] = ' ';
								}
							}
						}
						_stscanf(pszStringInp,("%lf"),&inputData);
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
#else /*_LINUX*/
						_stscanf(pszStringInp,TEXT("%I64d"),&inputDataw);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
						break;
					case 2:		/* hex */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
						_stscanf(pszStringInp,("%lx"),&inputDataw);
#else /*_LINUX*/
						_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
						break;
					case 4:		/* oct */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
						_stscanf(pszStringInp,("%lo"),&inputDataw);
#else /*_LINUX*/
						_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
						break;
					case 8:		/* bin */
						inputDataw = 0;
						for(i=0;i<(int)_tcslen(pszStringInp);i++){
							if(pszStringInp[i]=='1'){
								inputDataw = inputDataw*2 + 1;
							} else if(pszStringInp[i]=='0'){
								inputDataw = inputDataw*2;
							}
						}
						break;
					}
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
					if((nCardinal & 0xe) != 0){
						inputData = (double)inputDataw;
					}
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
					checkData = inputData;
//				}
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if(ppNR->addressUVal.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUpper.data.sData = IPSSConvBcd2Bin(nnrUpper.data.sData,1,nCardinal,&fErr,4);
					} else {
						nnrUpper.data.lData = IPSSConvDBcd2Bin(nnrUpper.data.lData,1,nCardinal,&fErr,8);
					}
				}
				if(ppNR->addressLVal.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUnder.data.sData = IPSSConvBcd2Bin(nnrUnder.data.sData,1,nCardinal,&fErr,4);
					} else {
						nnrUnder.data.lData = IPSSConvDBcd2Bin(nnrUnder.data.lData,1,nCardinal,&fErr,8);
					}
				}
				if((nResult = RangeCheck(pHandle, numInp->nType, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				// 2000.2.16 BIN -> BCD
				short n[8];
				long nBcdSign = 1;
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
				_stprintf(szConvert,("%lf"),inputData);
				_stscanf(szConvert,("%ld"),&inputDataw);
				/* APT20-468 比較する値を整数で保持 2002.03.13 T.Shimizu */
				inputCheckw = inputDataw;
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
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
				if(nBcdSign < 0)
					inputDataw *= (-1);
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
						if((nCardinal & 1)==0){		/* BCD1 */
							numInp->data.lData = (long)(-inputDataw) | 0xf0000000;
						} else {
							numInp->data.lData = (long)(-inputDataw) | 0x80000000;
						}
					} else {
						numInp->data.lData = (long)inputDataw;
					}
#else	/* _LINUX */
					if(inputDataw < 0){
						if((nCardinal & 1)==0)		/* BCD1 */
							numInp->data.lData = (long)(-inputDataw) | 0xf0000000;
						else
							numInp->data.lData = (long)(-inputDataw) | 0x80000000;
					} else
						numInp->data.lData = (long)inputDataw;
#endif	/* _LINUX */
				}
			}
			break;
		case NUM_SIZE_OB_SHORT:
			if( nCardinal == 0 ){	// OCT
				numInp->nType = TYPE_WORD;
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
				_stscanf(pszStringInp,("%lo"),&inputDataw);
#else /*_LINUX*/
				_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
				// 2003.07.31 8進数は、符号なし
//				nSign = 1;		// 00.10.26 K.Konomi 最上位桁がリングするようにする
				if(nSign)
					inputData = (double)((short)inputDataw);
				else
#ifdef _LINUX
					inputData = (double)(WORD)inputDataw;
#else
					inputData = (double)inputDataw;
#endif
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if((nResult = RangeCheck(pHandle, (nSign)? TYPE_SHORT:TYPE_WORD, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				numInp->data.wData = (WORD)ceil(inputData);
		
			} else {				// BIN
				int i;
				numInp->nType = TYPE_WORD;
				inputDataw = 0;
				for(i=0;i<(int)_tcslen(pszStringInp);i++){
					if(pszStringInp[i]=='1'){
						inputDataw = inputDataw*2 + 1;
					} else if(pszStringInp[i]=='0'){
						inputDataw = inputDataw*2;
					}
				}
				if(nSign)
					inputData = (double)((short)inputDataw);
				else
					inputData = (double)inputDataw;
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if((nResult = RangeCheck(pHandle, (nSign)? TYPE_SHORT:TYPE_WORD, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				// [SAKAUE_2000_09_26]
				// [inputDataの補正に関数ceilを使用する]
				numInp->data.wData = (WORD)ceil(inputData);
			}
			break;
		case NUM_SIZE_OB_LONG:
			if( nCardinal == 0 ){	// OCT
				numInp->nType = TYPE_ULONG;
				// [SAKAUE_2000_09_26]
				// [OCTの場合の数値文字列長は11文字とする]
				// [11文字を越える場合はスペースで置換える]
				int i,j=0;
				for(i=(int)(_tcslen(pszStringInp)-1);i>=0;i--,j++){
					if(j>=11)	pszStringInp[i] = ' ';
				}
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
				_stscanf(pszStringInp,("%lo"),&inputDataw);
#else /*_LINUX*/
				_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
				// 2003.07.31 8進数は、符号なし
//				nSign = 1;		// 00.10.26 K.Konomi 最上位桁がリングするようにする
				if(nSign) {
					inputData = (double)((long)inputDataw);
				} else {
#ifdef _LINUX
					inputData = (double)(ULONG)inputDataw;
#else
					inputData = (double)inputDataw;
#endif
				}
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if((nResult = RangeCheck(pHandle, (nSign)? TYPE_LONG:TYPE_ULONG, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				numInp->data.ulData = (ULONG)ceil(inputData);
			} else {
				int i;
				numInp->nType = TYPE_ULONG;
#ifdef	_LINUX
				// [SAKAUE_2000_10_09]
				// [符号無し2進数で0x80000000を扱う場合、inputDatawを使うとマイナス値となる]
				// [double型データinputDataで処理するよう修正する]
				// [Start]
				if(nSign){
					inputDataw = 0;
					for(i=0;i<(int)_tcslen(pszStringInp);i++){
						if(pszStringInp[i]=='1'){
							inputDataw = inputDataw*2 + 1;
						} else if(pszStringInp[i]=='0'){
							inputDataw = inputDataw*2;
						}
					}
					inputData = (double)(inputDataw);
				} else {
					inputData = 0;
					for(i=0;i<(int)_tcslen(pszStringInp);i++){
						if(pszStringInp[i]=='1'){
							inputData = inputData*2 + 1;
						} else if(pszStringInp[i]=='0'){
							inputData = inputData*2;
						}
					}
				}
				// [End]
#else	/* _LINUX */
				inputDataw = 0;
				for(i=0;i<(int)_tcslen(pszStringInp);i++){
					if(pszStringInp[i]=='1'){
						inputDataw = inputDataw*2 + 1;
					} else if(pszStringInp[i]=='0'){
						inputDataw = inputDataw*2;
					}
				}
				if(nSign)
					inputData = (double)((long)inputDataw);
				else
					inputData = (double)inputDataw;
#endif	/* _LINUX */
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if((nResult = RangeCheck(pHandle, (nSign)? TYPE_LONG:TYPE_ULONG, checkData,ppNR->addressUVal.nType,ppNR->addressLVal.nType,
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				numInp->data.ulData = (ULONG)ceil(inputData);
			}
			break;
	}
	return(TRUE);	
}

static BOOL GetEventPosition( void *pHandle,  short *nSign, short *nPos )
{
	RECT rBounds,rInside,rOffset;
	rect rBox;
	short nWidth,nHeight;
	short nLen = 0,i;
	point pt;
	PPARTS_STRUCT_RUN pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);

	nLen = pMem->nDigit;	// 2000.2.16

	if(nLen == 0){	// 00.11.2 K.Konomi 非表示の時 桁数を強制的に計算しておく
		TCHAR szNum[(STRING_MAX_CHAR+1)*2];
		double dRawVal,dResultVal;
		SUM_NumStringFromNumber(pHandle, 0, szNum, NULL,&dRawVal,&dResultVal);
		nLen = _tcslen(szNum);
	}

	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rOffset );

	rBounds.left += rOffset.left;
	rBounds.top += rOffset.top;
	rBounds.right += rOffset.left;
	rBounds.bottom += rOffset.top;

	IPSSDrawBox( pHandle, NULL, NULL, &rBounds, &rInside, IPSS_RECT1, -1, -1, pMem->nOutlineSize, -1, -1, pMem->nOutline -1 );

	if(nLen == 0) return FALSE;

	nWidth = (short)((rInside.right - rInside.left)/nLen);
	// 2003.07.18 NSV5 機能改善 +,-ﾎﾞﾀﾝをVer5以上は部品高さの１／３にする
	if( IPSSGetVersionInfo(pHandle) < 0x500 ) {
		// Ver5以下のデータは、これまでどおり
		nHeight = (short)((rInside.bottom - rInside.top)/4);
	} else {
		// Ver5以上のデータは、大きくする
		nHeight = (short)((rInside.bottom - rInside.top)/3);
	}
	
	IPSSGetMousePosition(pHandle,(WORD*)&pt.X,(WORD*)&pt.Y);
	/* XXX */
	for( i = 0; i < nLen; i++ ){
		rBox.Xmin = (short)(rInside.left + (long)(nWidth*i)+1);
		rBox.Ymin = (short)(rInside.top+1);
		rBox.Xmax = (short)(rInside.left + (long)(nWidth*(i+1))-1);
		rBox.Ymax = (short)(rInside.top+(long)nHeight-1);
		if( point_in_rect( &pt, &rBox ) ){
			if( pMem->nBtnPos )
				*nSign = 1;
			else
				*nSign = -1;
			*nPos = i;
			return TRUE;
		}

		rBox.Xmin = (short)(rInside.left + (long)(nWidth*i)+1);
		rBox.Ymin = (short)(rInside.bottom-(long)nHeight+1);
		rBox.Xmax = (short)(rInside.left + (long)(nWidth*(i+1))-1);
		rBox.Ymax = (short)(rInside.bottom-1);
		if( point_in_rect( &pt, &rBox ) ){
			if( pMem->nBtnPos )
				*nSign = -1;
			else
				*nSign = 1;
			*nPos = i;
			return TRUE;
		}
	}
	return FALSE;
}

/* XXX */
static BOOL UpdateValue( void* pHandle, short nSign, short nPos, TCHAR* szNum, double *dRawVal, double *dResultVal )
{
	int i,nSignCode;
	long lLen;
	PPARTS_STRUCT_RUN pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);
	nSignCode = pMem->nSign;
	if(pMem->nType >= NUM_SIZE_OB_SHORT || (pMem->nType <= NUM_SIZE_LONG && pMem->nCardinal==1))
 		nSignCode = 0;		// hex,oct,binは符号無し
	if( nSignCode && nPos == 0 ){
		while( szNum[++nPos] == TEXT(' ') );
		szNum[0] = TEXT(' ');
		if( nSign == -1 ) szNum[nPos-1] = TEXT('-'); 
		else if( nSign == 1 ) szNum[nPos-1] = TEXT(' '); 

		return TRUE;
	}
	switch( szNum[nPos] ){
		case ' ':
		case '0':
			if( pMem->nType == 5 || pMem->nType == 6 ){
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '1';	
					else if( nSign == -1 )
						szNum[nPos] = '7';	
				}else{
					szNum[nPos] = '1';
				}
			}else{
				if( pMem->nCardinal == 0 || pMem->nType == 3 || pMem->nType == 4){	// 2000.2.17
					if( nSign == 1 )
						szNum[nPos] = '1';	
					else if( nSign == -1 )
						szNum[nPos] = '9';	
				}else{
					if( nSign == 1 )
						szNum[nPos] = '1';	
					else if( nSign == -1 )
						szNum[nPos] = 'F';	
				}
			}
			break;
		case '1':
			if( pMem->nType == 5 || pMem->nType == 6 ){
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '2';	
					else if( nSign == -1 )
						szNum[nPos] = '0';	
				}else{
					szNum[nPos] = '0';	
				}
			}else{
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '2';	
					else if( nSign == -1 )
						szNum[nPos] = '0';	
				}else{
					if( nSign == 1 )
						szNum[nPos] = '2';	
					else if( nSign == -1 )
						szNum[nPos] = '0';	
				}
			}
			break;
		case '2':
			if( pMem->nType == 5 || pMem->nType == 6 ){
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '3';	
					else if( nSign == -1 )
						szNum[nPos] = '1';	
				}
			}else{
				if( pMem->nCardinal == 0 || pMem->nType == 3 || pMem->nType == 4){
					if( nSign == 1 )
						szNum[nPos] = '3';	
					else if( nSign == -1 )
						szNum[nPos] = '1';	
				}else{
					if( nSign == 1 )
						szNum[nPos] = '3';	
					else if( nSign == -1 )
						szNum[nPos] = '1';	
				}
			}
			break;
		case '3':
			if( pMem->nType == 5 || pMem->nType == 6 ){
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '4';	
					else if( nSign == -1 )
						szNum[nPos] = '2';	
				}
			}else{
				if( nSign == 1 )
					szNum[nPos] = '4';	
				else if( nSign == -1 )
					szNum[nPos] = '2';	
			}
			break;
		case '4':
			if( pMem->nType == 5 || pMem->nType == 6 ){
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '5';	
					else if( nSign == -1 )
						szNum[nPos] = '3';	
				}
			}else{
				if( nSign == 1 )
					szNum[nPos] = '5';	
				else if( nSign == -1 )
					szNum[nPos] = '3';	
			}
			break;
		case '5':
			if( pMem->nType == 5 || pMem->nType == 6 ){
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '6';	
					else if( nSign == -1 )
						szNum[nPos] = '4';	
				}
			}else{
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '6';	
					else if( nSign == -1 )
						szNum[nPos] = '4';	
				}else{
					if( nSign == 1 )
						szNum[nPos] = '6';	
					else if( nSign == -1 )
						szNum[nPos] = '4';	
				}
			}
			break;
		case '6':
			if( pMem->nType == 5 || pMem->nType == 6 ){
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '7';	
					else if( nSign == -1 )
						szNum[nPos] = '5';	
				}else{
					szNum[nPos] = '1';	
				}
			}else{
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '7';	
					else if( nSign == -1 )
						szNum[nPos] = '5';	
				}else{
					if( nSign == 1 )
						szNum[nPos] = '7';	
					else if( nSign == -1 )
						szNum[nPos] = '5';	
				}
			}
			break;
		case '7':
			if( pMem->nType == 5 || pMem->nType == 6 ){
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '0';	
					else if( nSign == -1 )
						szNum[nPos] = '6';	
				}
			}else{
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '8';	
					else if( nSign == -1 )
						szNum[nPos] = '6';	
				}else{
					if( nSign == 1 )
						szNum[nPos] = '8';	
					else if( nSign == -1 )
						szNum[nPos] = '6';	
				}
			}
			break;
		case '8':
			if( pMem->nType == 5 || pMem->nType == 6 ){
			}else{
				if( pMem->nCardinal == 0 ){
					if( nSign == 1 )
						szNum[nPos] = '9';	
					else if( nSign == -1 )
						szNum[nPos] = '7';	
				}else{
					if( nSign == 1 )
						szNum[nPos] = '9';	
					else if( nSign == -1 )
						szNum[nPos] = '7';	
				}
			}
			break;
		case '9':
			if( pMem->nType == 5 || pMem->nType == 6 ){
			}else{
				if( pMem->nCardinal == 0 || pMem->nType == 3 || pMem->nType == 4){	// 2000.2.17
					if( nSign == 1 )
						szNum[nPos] = '0';	
					else if( nSign == -1 )
						szNum[nPos] = '8';	
				}else{
					if( nSign == 1 )
						szNum[nPos] = 'A';	
					else if( nSign == -1 )
						szNum[nPos] = '8';	
				}
			}
			break;
		case 'A':
			if( pMem->nType == 5 || pMem->nType == 6 ){
			}else{
				if( pMem->nCardinal == 1 ){
					if( nSign == 1 )
						szNum[nPos] = 'B';	
					else if( nSign == -1 )
						szNum[nPos] = '9';	
				}
			}
			break;
		case 'B':
			if( pMem->nType == 5 || pMem->nType == 6 ){
			}else{
				if( pMem->nCardinal == 1 ){
					if( nSign == 1 )
						szNum[nPos] = 'C';	
					else if( nSign == -1 )
						szNum[nPos] = 'A';	
				}
			}
			break;
		case 'C':
			if( pMem->nType == 5 || pMem->nType == 6 ){
			}else{
				if( pMem->nCardinal == 1 ){
					if( nSign == 1 )
						szNum[nPos] = 'D';	
					else if( nSign == -1 )
						szNum[nPos] = 'B';	
				}
			}
			break;
		case 'D':
			if( pMem->nType == 5 || pMem->nType == 6 ){
			}else{
				if( pMem->nCardinal == 1 ){
					if( nSign == 1 )
						szNum[nPos] = 'E';	
					else if( nSign == -1 )
						szNum[nPos] = 'C';	
				}
			}
			break;
		case 'E':
			if( pMem->nType == 5 || pMem->nType == 6 ){
			}else{
				if( pMem->nCardinal == 1 ){
					if( nSign == 1 )
						szNum[nPos] = 'F';	
					else if( nSign == -1 )
						szNum[nPos] = 'D';	
				}
			}
			break;
		case 'F':
			if( pMem->nType == 5 || pMem->nType == 6 ){
			}else{
				if( pMem->nCardinal == 1 ){
					if( nSign == 1 )
						szNum[nPos] = '0';	
					else if( nSign == -1 )
						szNum[nPos] = 'E';	
				}
			}
			break;
	}

	lLen = (long)_tcslen( szNum );
	for( i = nPos + 1; i < lLen; i++ ) {
		if( szNum[i] == ' ' )
			szNum[i] = '0';
	}

	if( *dResultVal < 0 ){
		szNum[0] = TEXT(' ');
		for( i = 0; i < lLen; i++ ){
			if( szNum[i] != TEXT(' ')){
				szNum[i-1] = TEXT('-');
				break;
			}
		}
	} else {
		// [SAKAUE_2000_10_03]
		// [上限値が0以下の場合マイナス方向に値を変更可能となるように修正]
		PNUM_NUM_RUN pnnrUpper;
		pnnrUpper = &(pMem->numrUVal);
		// [SAKAUE_2000_10_05]
		// [NS-Dにおいて上下限値の指定を行わない場合はタイプがセットされない]
		// [TYPE_NONのときにはチェックしない]
		if(pnnrUpper->nType != TYPE_NON){
			WORD wData;
			short sData;
			DWORD ulData;
			long lData;
			float fData;
			double dData;
			double dUpper;
			switch(pnnrUpper->nType){
				case TYPE_WORD:
					IPSSIsNumrData(pnnrUpper,(void *)&wData);
					dUpper = wData;
					break;
				case TYPE_SHORT:
					IPSSIsNumrData(pnnrUpper,(void *)&sData);
					dUpper = sData;
					if(pMem->nType == NUM_SIZE_BCD_SHORT && pMem->addressUVal.nType > TYPE_DOUBLE){	// 00.11.29 K.Konomi BCD 間接指定のとき
						if(pMem->nCardinal & 1){	// BCD1 MSB=1
							dUpper = (sData & 0x8000)? -1:1;
						} else {					// BCD1 上位桁Ｆ
							dUpper = ((sData & 0xf000) == 0xf000)? -1:1;
						}
					}
					break;
				case TYPE_ULONG:
					IPSSIsNumrData(pnnrUpper,(void *)&ulData);
					dUpper = ulData;
					break;
				case TYPE_LONG:
					IPSSIsNumrData(pnnrUpper,(void *)&lData);
					dUpper = lData;
					if(pMem->nType == NUM_SIZE_BCD_LONG && pMem->addressUVal.nType > TYPE_DOUBLE){	// 00.11.29 K.Konomi BCD 間接指定のとき
						if(pMem->nCardinal & 1){	// BCD1 MSB=1
							dUpper = (lData & 0x80000000)? -1:1;
						} else {					// BCD1 上位桁Ｆ
							dUpper = ((lData & 0xf0000000) == 0xf0000000)? -1:1;
						}
					}
					break;
				case TYPE_FLOAT :           //  float型
					IPSSIsNumrData(pnnrUpper,(void *)&fData);
					_isnan_os9( &fData );
					dUpper = fData;
					break;
				case TYPE_DOUBLE:
					IPSSIsNumrData(pnnrUpper,(void *)&dData);
					_finite_os9(&dData);
					dUpper = dData;
					break;
			}
			if(dUpper <= 0){
				szNum[0] = TEXT(' ');
				for( i = 0; i < lLen; i++ ){
					if( szNum[i] != TEXT(' ')){
						szNum[i-1] = TEXT('-');
						break;
					}
				}
			}
		}
	}

	return TRUE;
}

/* XXX */
//////////////////////////////////////////////////////////////////////////////
/**
* サムロータリ部品で必要なイベント処理実施\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*								[wParam=IPPI_EVENT_PRECHECK]\n
*								  0:イベント処理しない\n
*								  1:イベント処理する\n
*								[wParam=IPPI_EVENT_PRECHECK以外]\n
*								  0:正常終了\n
*								 10:正常終了・アドレス書き込み有り\n
*								 -1:パスワードNG\n
*								 -2:書き込み確認で「いいえ」選択\n
*								 -3:アドレス書き込み失敗\n
*
* @return	BOOL : 常にTRUE
*
* @see	SUM_IPPIOnEvent
*/
static BOOL EventParts( 
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	short nPassword;
	RECT rBounds, rectFrame;
	int iRet;
	ULONG ulTemp = 0;
	WORD wOffNoWrite=0;
	long *lRet;
	NUM_NUM numInp;

	lRet = (long *)pResult;
	*lRet = 0;
	//	入力許可を確認
	if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 0 ){
		return TRUE;									//	無効中
	}
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&partsData->numrCtrlInput,partsData->nIndirectInput) == 0 ){
		return TRUE;									//	入力禁止中
	}
	if(wParam == IPPI_EVENT_PRECHECK){
		short nSign,nPos;
		if( !GetEventPosition( pHandle, &nSign, &nPos ) ){		// 00.10.5 K.Konomi 関係ないところは入力不可とする
			return TRUE;
		}
		/* 値が無効の場合はイベント処理しない 2000.11.16 */
		if ( IPSSIsNumrValid(&partsData->numrData) == 0 ){
			return TRUE;
		}
		*lRet = 1;
		return TRUE;
	}

//  00.10.5 K.Konomi Precheckの前にチェックする（ブザーのため）
	if ( wParam == IPPI_EVENT_MOUSE_OFF)
		return TRUE;									//	OFFイベントはなし
	//	パスワード確認
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY )
	{
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );

		nPassword = partsData->nPassword;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	パスワードも登録がある
			if ( IPSSInputPassword(pHandle,	nPassword,
									&rBounds, &rectFrame) != 1 )
			{
				*lRet = -1;
				return TRUE;						//	パスワード間違え
			}
		}

		short nSign,nPos,nRet;
		double dResultVal,dRawVal;
		TCHAR szNum[(STRING_MAX_CHAR+1)*2];
		if( !GetEventPosition( pHandle, &nSign, &nPos ) ){
			return TRUE;
		}

		partsData->nKetaMask = 1;
#ifdef _LINUX
		nRet = SUM_NumStringFromNumber(pHandle, 0, szNum, NULL,&dRawVal,&dResultVal);
#else /*_LINUX*/
		nRet = NumStringFromNumber(pHandle, 0, szNum, NULL,&dRawVal,&dResultVal);
#endif /*_LINUX*/
		if(nRet == FALSE)		// 00.12.15 K.Konomi エラー時は入力不可
			return TRUE;
		UpdateValue( pHandle, nSign, nPos, szNum, &dRawVal, &dResultVal );

		memcpy(&numInp,&partsData->numrData,sizeof(numInp));
		iRet = PNLNumNumberFromString(pHandle,partsData,szNum,&numInp);

		switch(iRet){
			case -3:	//			: -3		データ型範囲上限オーバー
				return TRUE;
				break;
			case -4:	//			: -4		データ型範囲下限オーバー
				return TRUE;
				break;
		}

		//	ユーザONイベント
		if ( wParam == IPPI_EVENT_MOUSE_ON  && partsData->szLibName[0]){
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,(LPTSTR)partsData->szLibName,0);
			if ( iRet != 1 ){
				*lRet = -1;
				return TRUE;								//	処理終了
			}
		}

		//	確認ダイアログ
		if ( partsData->bWrCheck == 1 )                 //  1:書込確認DIALOG表示 
		{
			iRet = 1;
			//	ユーザ確認をコール
			if(partsData->szLibName[0]){
				iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_CONFIRM,(LPTSTR)partsData->szLibName,0);
			}
			if ( iRet < 0 || iRet >= 2 ){
				return TRUE;								//	処理終了
			}
			if ( iRet == 1 ){
				if(partsData->wMsgID){
					if ( IPSSMsbConfirmID(pHandle, partsData->wMsgID) != 1 ){
						*lRet = -2;
						return TRUE;
					}
				} else {
					//	デフォルトの確認
					if ( IPSSMsbYesNoID(pHandle, IDS_DO_WRITE) != 1 ){
						*lRet = -2;
						return TRUE;
					}
				}
			}
		}

		if(partsData->nMacroBeforeWrite && partsData->dMacro[0][1].ulByteSize > 0){
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_BEFORE_WRITE,&numInp);
			if(iRet != 0)
				return TRUE;
		}

		if ( IPSSDeviceWriteAddressNum( pHandle, &partsData->addressData, &numInp, 
											partsData->numrData.wLocalNum ) == -1 ){
			*lRet = -3;
			return TRUE;							//	エラー
		}
		//	書き込み実施
		if(partsData->nNotice){		// 書き込みを知らせる
			if ( IPSSDeviceWriteAddress( pHandle, &partsData->addressNotice, 1, 
				partsData->numrNotice.wLocalNum ) == -1 ){
				*lRet = -3;
				return TRUE;							//	エラー
			}
			if( IPSSIsLocalDevice( pHandle, &partsData->addressNotice ) ){
				if(partsData->nMacroAfterWrite && partsData->dMacro[1][1].ulByteSize > 0){
					iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[1][1],0,0,IPSS_MACRO_AFTER_WRITE,&numInp);
				}
				*lRet = LOCAL_WRITE_GO;
				return TRUE;		// local deviceの時はまだ書き込まれていないので再描画せずに戻る
			}
		}
		if(partsData->nMacroAfterWrite && partsData->dMacro[1][1].ulByteSize > 0){
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[1][1],0,0,IPSS_MACRO_AFTER_WRITE,&numInp);
		}
		if( IPSSIsLocalDevice( pHandle, &partsData->addressData ) ){
			*lRet = LOCAL_WRITE_GO;
			return TRUE;		// local deviceの時はまだ書き込まれていないので再描画せずに戻る
		}
		*lRet = 1;
		//	書き込んだ結果を読みだす
		IPSSReadAndDraw(pHandle);
	}

	return TRUE;
}

#ifdef _LINUX
BOOL SUM_IPPIOnEvent(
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
		case IPPI_EVENT_PRECHECK:
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}
