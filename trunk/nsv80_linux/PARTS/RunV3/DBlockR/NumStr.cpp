//	@(h) DblkStr.cpp
//	@(s)
//		Data block table部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		Data block table部品に関するOnEvent関数群を集めたものである。
//

#include "partscommoninclude.h"
#define PANEL_RUN
#include "DBlock.h"
#include "DBlkRun.h"
#include "StructDBlock.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void SetCursorInoutMode( void *pHandle,	short nFlg );

extern int NumStringFromNumber(void *pHandle, int nSelect, TCHAR *pszStringDisp, PNUM_NUM_RUN pnnrThis,double *dRawVal,double *dResultVal,int nColumn);
extern void DBT_GetButtonRect(void *pHandle, RECT& R, RECT& RBar, int nKind );
extern void DBT_GetHButtonRect(void *pHandle, RECT& R, RECT& RBar, int nKind );
extern void DBT_GetNumRunData(PDBLK_NUM pNum,NUM_NUM_RUN *numr,PPARTS_STRUCT_RUN partsData,long lData,double dData);

#define RECORD_SELECT	100
short ConvNumType(short nDataType)
{

	switch(nDataType){
	case NUM_SEL_INT:			/* INT */
		return 1;
		break;
	case NUM_SEL_UINT:			/* UINT */
		return 0;
		break;
	case NUM_SEL_DINT:			/* DINT */
		return 1;
		break;
	case NUM_SEL_UDINT:			/* UDINT */
		return 0;
		break;
	case NUM_SEL_REAL:			/* REAL */
		return 1;
		break;
	case NUM_SEL_BCD2:			/* BCD(16bit) */
		return 0;
		break;
	case NUM_SEL_BCD2L:			/* BCD(32bit) */
		return 0;
		break;
	case NUM_SEL_BCD1S:			/* BCD1(16bit) */
		return 1;
		break;
	case NUM_SEL_BCD1SL:		/* BCD1(32bit) */
		return 1;
		break;
	case NUM_SEL_BCD2S:			/* BCD2(16bit) */
		return 1;
		break;
	case NUM_SEL_BCD2SL:		/* BCD2(32bit) */
		return 1;
		break;
	}
	return 0;
}

static short RangeCheck(unsigned short nType, double inputData, short fCheckUpper,short fCheckUnder,
						PNUM_NUM_RUN pnnrUpper,PNUM_NUM_RUN pnnrUnder,double inputData1,short nUnitCheck)
{
	double dUpper, dUnder;

//	Ver.1.00A	[負の数値が正しくチェックされない]
	short s1;
	WORD w1;
	long l1;
	unsigned long ul1;
	_TCHAR szComp1[101],szComp2[101];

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
			if(!nUnitCheck && inputData < 0)		// 00.10.21 K.Konomi 条件追加
				return -4;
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
			if(!nUnitCheck && inputData < 0)		// 00.10.21 K.Konomi 条件追加
				return -4;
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
static short RangeCheckDouble(unsigned short nType, double inputData, short fCheckUpper,short fCheckUnder,
							  PNUM_NUM_RUN pnnrUpper,PNUM_NUM_RUN pnnrUnder)
{
	double dUpper, dUnder;

	if(fCheckUpper && pnnrUpper->nType != TYPE_NON )
	{
		dUpper=IPSSIsNumrDouble(pnnrUpper);			// 固定
		if( inputData > dUpper )
			return -1;
	}

	if(fCheckUnder && pnnrUnder->nType != TYPE_NON )
	{
		dUnder=IPSSIsNumrDouble(pnnrUnder);			// 固定
		if( inputData < dUnder )
			return -2;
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

// MODULE   : PNLDblkNumberFromString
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
int PNLDblkNumberFromString(void *pHandle, PPARTS_STRUCT_RUN ppNR,_TCHAR *pszStringInp,PNUM_NUM numInp,int nColumn)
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
//	__int64 inputData,checkData;
	double inputData,checkData;
#ifdef _LINUX
	int64 inputDataw;
	int64 inputCheckw;	/* APT20-468対応 */
#else
	__int64 inputDataw;
#endif
	float fdata;
	WORD wUnitNo;
	NUM_NUM numProp,numOfst;
	TCHAR szUnit[10*2],wc;
	TCHAR szConvert[(STRING_MAX_CHAR+1)*2];
#ifdef _LINUX
	char	cConv[STRING_MAX_CHAR+1];
	ULONG	ulData;
#endif /*_LINUX*/
	PDBLK_NUM pNum;

	int i;		// SAKAUE_2000_09_29
	short fErr;
	double d,dCheck;

	if(_tcslen(pszStringInp)==1){
		wc = pszStringInp[0];
		if(wc == '.' || wc == '+' || wc == '-') return -5;		// 不正な入力
	}
	nnrUnit = ppNR->pnumrUnit[nColumn];
	nnrUpper = ppNR->pnumrUVal[nColumn];
	nnrUnder = ppNR->pnumrLVal[nColumn];
	pNum = ppNR->pField[nColumn].dataField.pNum;
	nInt = pNum->nInt;
	nDec = pNum->nDec;
	nType = pNum->nType;
	nCardinal = pNum->nCardinal;
	nSign = ConvNumType(pNum->nDataType);

	// 単位の処理
	wUnitNo = pNum->wUnitNo;
	if(wUnitNo > 0 || pNum->nUnit == 1 ){
		if( pNum->nUnit == 0 ){
			IPSSGetUnitData( pHandle, wUnitNo, &numProp, &numOfst ,szUnit);
		} else {
			// 単位Ｎｏ間接指定
			IPSSIsNumrData( &nnrUnit, (void*)&wUnitNo );
			if(wUnitNo < 1 || wUnitNo >UNIT_NUM) goto NO_UNIT;
			IPSSGetUnitData( pHandle, wUnitNo, &numProp, &numOfst,szUnit );
		}
		fdata = numProp.data.fData;
		_stprintf(szConvert,("%lf"),fdata);
		_stscanf(szConvert,("%lf"),&dProp);
		_stprintf(szConvert,("%lf"),numOfst.data.fData);
		_stscanf(szConvert,("%lf"),&dOfst);
		if(dProp == 0.0) dProp = (double)fdata;
		if(dOfst == 0.0) dOfst = (double)numOfst.data.fData;
		if(dProp == 0.0) dProp = 1.0;
	} else {
NO_UNIT:
		dProp = 1.0;
		dOfst = 0.0;
		szUnit[0]=0;
	}

	// 上限値 下限値の取得
	// 文字列→数値
	TRACE1(("nType=%d, nCardinal=%d, nSign=%d\n", nType, nCardinal, nSign));
	switch(nType){
		case NUM_SIZE_SHORT:		/* short */
			if( nCardinal == 0 ){ /* 10進 */
				if(nSign == 0){ /* 符号なし */
					numInp->nType = TYPE_WORD;
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(TYPE_WORD, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
									&nnrUpper, &nnrUnder ,inputData,pNum->nUnitCheck)) != TRUE){
						return nResult;
					}
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					sprintf(cConv,"%0.0lf",inputData);
					numInp->data.wData = (WORD)strtoul( cConv, NULL, 10 );
#else /*_LINUX*/
/*KIMURA 2001/04/09 INTAR-45 数値部品と入力結果が異なる start */
//数値部品の処理に合わせる
//					numInp->data.sData = (WORD)inputData;
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%d"),&numInp->data.wData);
/*KIMURA 2001/04/09 INTAR-45 数値部品と入力結果が異なる end */
#endif /*_LINUX*/
				} else if(nSign == 1){ // 符号あり
					numInp->nType = TYPE_SHORT;
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					TRACE1(("DBT INPUT SHORT : checkData=%lf\n", checkData));
					if((nResult = RangeCheck(TYPE_SHORT, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
									&nnrUpper, &nnrUnder ,inputData,pNum->nUnitCheck)) != TRUE){
						return nResult;
					}
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					sprintf(cConv,"%0.0lf",inputData);
					numInp->data.sData = (short)strtoul( cConv, NULL, 10 );
#else /*_LINUX*/
/*KIMURA 2001/04/09 INTAR-45 数値部品と入力結果が異なる start */
/*KIMURA 2001/04/09 INTAR-47 も同時に修正 */
// numInp->data.ldataに-1が入るようになる
//数値部品の処理に合わせる
//					numInp->data.sData = (short)inputData;
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%d"),&numInp->data.sData);
/*KIMURA 2001/04/09 INTAR-45 数値部品と入力結果が異なる end */
#endif /*_LINUX*/
					TRACE1(("DBT INPUT SHORT : sData=%d, inputData=%lf\n",
							numInp->data.sData, inputData));
				}
			} else if( nCardinal == 1 ){ // 16進
#ifdef _LINUX
//KIMURA 2000/03/26 入力で止まる start
				_stscanf(pszStringInp,TEXT("%lx"),&inputDataw);
//KIMURA 2000/03/26 入力で止まる end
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
				inputData = (double)inputDataw;
#endif /*_LINUX*/
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck((nSign)? TYPE_SHORT:TYPE_WORD, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
								&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.sData = (SHORT)ceil(inputData);
				} else {
					numInp->data.wData = (WORD)ceil(inputData);
				}
				// [End]
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
				sprintf(cConv,"%0.0lf",inputData);
				numInp->data.wData = (WORD)strtoul( cConv, NULL, 10 );
#else /*_LINUX*/
/*KIMURA 2001/04/09 INTAR-45 数値部品と入力結果が異なる start */
//				numInp->data.wData = (WORD)(inputData+0.5);
				_stprintf(szConvert,TEXT("%0.0lf"),inputData);
				_stscanf(szConvert,TEXT("%d"),&numInp->data.wData);
/*KIMURA 2001/04/09 INTAR-45 数値部品と入力結果が異なる end */
#endif /*CPU_BIGEND*/
			}
			break;
		case NUM_SIZE_LONG: /* long */
			if( nCardinal == 0 ){
				if(nSign == 0){
					numInp->nType = TYPE_ULONG;
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(TYPE_ULONG, checkData, pNum->nInpUpperFg,pNum->nInpUnderFg,
									&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
						return nResult;
					}
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.ulData = strtoul( cConv, NULL, 10 );
#else
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%lu"),&numInp->data.ulData);
#endif
				}
				else if(nSign == 1){
					numInp->nType = TYPE_LONG;
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(TYPE_LONG, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
									&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
						return nResult;
					}
#ifdef _LINUX		/* OS9で%dの変換正常に動作せず */
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.lData = strtol( cConv, NULL, 10 );
#else
					_stprintf(szConvert,TEXT("%0.0lf"),inputData);
					_stscanf(szConvert,TEXT("%ld"),&numInp->data.lData);
#endif
				}
			}else if( nCardinal == 1 ){
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
				// [文字列から16進数データを作成する]
				// [符号あり／なしを分ける]
				// [Start]
				if(nSign){
					numInp->nType = TYPE_LONG;
					inputDataw = 0;
					inputDataw=(int64)ato04X(pszStringInp,nCardinal);
					inputData = (double)inputDataw;
				} else {
					numInp->nType = TYPE_ULONG;
					inputData = 0;
					inputData=ato04X(pszStringInp,nCardinal);
				}
				// [End]
#else /*_LINUX*/
				_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw);
				inputData = (double)inputDataw;
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck((nSign)? TYPE_LONG:TYPE_ULONG, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
								&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.lData = (LONG)ceil(inputData);
				} else {
					numInp->data.ulData = (ULONG)ceil(inputData);
				}
				// [End]
			}
			break;
		case NUM_SIZE_FLOAT: /* float-> dblockではdouble */
			numInp->nType = TYPE_DOUBLE;

			_stscanf(pszStringInp,("%lf"),&d);
			dCheck = d;
			d = (d - dOfst)/dProp;
			if(!pNum->nUnitCheck) dCheck = d;	// 単位逆変換してチェックする
			if((nResult = RangeCheckDouble(TYPE_DOUBLE, dCheck,pNum->nInpUpperFg,pNum->nInpUnderFg, &nnrUpper, &nnrUnder)) != TRUE)
				return nResult;

			numInp->data.dData = d;
			break;
		case NUM_SIZE_BCD_SHORT:
		case NUM_SIZE_BCD_LONG:
			if(nSign == 0){ /* 符号なし */
				numInp->nType = (nType==NUM_SIZE_BCD_SHORT)? TYPE_WORD:TYPE_ULONG;
				int i;
				switch(nCardinal & 0xe){
				case 0:		/* dec */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
					/* 01.02.06 add by S.Nakata
					/// V1.01 BCD小数点対応
					*/
#ifdef NO_DEC
					_stscanf(pszStringInp,TEXT("%ld"),&inputDataw);	// 2000.2.16
#else
					_stscanf(pszStringInp,TEXT("%lf"),&inputData);
#endif
#else /*_LINUX*/
#ifdef NO_DEC
					_stscanf(pszStringInp,TEXT("%I64d"),&inputDataw);	// 2000.2.16
#else
					_stscanf(pszStringInp,TEXT("%lf"),&inputData);
#endif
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
				// 2000.2.16
#ifdef NO_DEC
				inputData = (double)inputDataw;
#else
				/* 01.02.06 add by S.Nakata
				/// V1.01 BCD小数点対応
				*/
				if((nCardinal & 0xe) != 0)
					inputData = (double)inputDataw;
#endif
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする

				if(pNum->nInpUpperFg && pNum->addressUVal.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUpper.data.wData = IPSSConvBcd2Bin(nnrUpper.data.wData,0,0,&fErr,4);
					} else {
						nnrUpper.data.ulData = IPSSConvDBcd2Bin(nnrUpper.data.ulData,0,0,&fErr,8);
					}
				}
				if(pNum->nInpUnderFg && pNum->addressLVal.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUnder.data.wData = IPSSConvBcd2Bin(nnrUnder.data.wData,0,0,&fErr,4);
					} else {
						nnrUnder.data.ulData = IPSSConvDBcd2Bin(nnrUnder.data.ulData,0,0,&fErr,8);
					}
				}
				if((nResult = RangeCheck(numInp->nType, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
								&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
					return nResult;
				}
				// 2000.2.16 BIN -> BCD
				short n[8];
#ifdef _LINUX
#ifdef NO_DEC
				inputDataw = (int64)inputData;
#else
				if(inputData >= 0){
					inputDataw = (int64)(inputData+0.5);
				} else {
					inputDataw = (int64)(inputData-0.5);
				}
#endif
#else /* _LINUX */
#ifdef NO_DEC
				inputDataw = (__int64)inputData;
#else
				if(inputData >= 0){
					inputDataw = (__int64)(inputData+0.5);
				} else {
					inputDataw = (__int64)(inputData-0.5);
				}
#endif
#endif /* _LINUX */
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
					switch(nCardinal & 0xe){
					case 0:		/* dec */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
#ifdef NO_DEC
						_stscanf(pszStringInp,TEXT("%ld"),&inputDataw1);	// 2000.2.16
#else
						/* 01.02.06 add by S.Nakata
						/// V1.01 BCD小数点対応
						*/
						_stscanf(pszStringInp,("%lf"),&inputData);
#endif
#else /*_LINUX*/
//						_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw1);
#ifdef NO_DEC
						_stscanf(pszStringInp,TEXT("%I64d"),&inputDataw1);	// 2000.2.16
#else
						_stscanf(pszStringInp,TEXT("%lf"),&inputData);
#endif
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
						break;
					case 2:		/* hex */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
						_stscanf(pszStringInp,("%lx"),&inputDataw1);
#else /*_LINUX*/
						_stscanf(pszStringInp,TEXT("%I64x"),&inputDataw1);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
						break;
					case 4:		/* oct */
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
						_stscanf(pszStringInp,("%lo"),&inputDataw1);
#else /*_LINUX*/
						_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw1);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
						break;
					case 8:		/* bin */
						inputDataw1 = 0;
						for(i=0;i<(int)_tcslen(pszStringInp);i++){
							if(pszStringInp[i]=='1'){
								inputDataw1 = inputDataw1*2 + 1;
							} else if(pszStringInp[i]=='0'){
								inputDataw1 = inputDataw1*2;
							}
						}
						break;
					}

#ifdef NO_DEC
					inputData = (double)inputDataw1;
#else
					/* 01.02.06 add by S.Nakata
					/// V1.01 BCD小数点対応
					*/
					if((nCardinal & 0xe) != 0)
						inputData = (double)inputDataw1;
#endif
					checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if(pNum->nInpUpperFg && pNum->addressUVal.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUpper.data.sData = IPSSConvBcd2Bin(nnrUpper.data.sData,1,nCardinal,&fErr,4);
					} else {
						nnrUpper.data.lData = IPSSConvDBcd2Bin(nnrUpper.data.lData,1,nCardinal,&fErr,8);
					}
				}
				if(pNum->nInpUnderFg && pNum->addressLVal.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUnder.data.sData = IPSSConvBcd2Bin(nnrUnder.data.sData,1,nCardinal,&fErr,4);
					} else {
						nnrUnder.data.lData = IPSSConvDBcd2Bin(nnrUnder.data.lData,1,nCardinal,&fErr,8);
					}
				}
				if((nResult = RangeCheck(numInp->nType, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
								&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
					return nResult;
				}
				// 2000.2.16 BIN -> BCD
				short n[8];
				long nBcdSign = 1;
#ifdef _LINUX
#ifdef NO_DEC
				inputDataw = (int64)inputData;
#else
				if(inputData >= 0){
					inputDataw = (int64)(inputData+0.5);
				} else {
					inputDataw = (int64)(inputData-0.5);
				}
#endif
#else /* _LINUX */
#ifdef NO_DEC
				inputDataw = (__int64)inputData;
#else
				if(inputData >= 0){
					inputDataw = (__int64)(inputData+0.5);
				} else {
					inputDataw = (__int64)(inputData-0.5);
				}
#endif
#endif /* _LINUX */
				/* APT20-468 比較する値を整数で保持 2002.03.13 T.Shimizu */
				inputCheckw = inputDataw;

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
						if((nCardinal & 1)==0)		/* BCD1 */
							numInp->data.lData = (long)(-inputDataw) | 0xf0000000;
						else
							numInp->data.lData = (long)(-inputDataw) | 0x80000000;
					} else
						numInp->data.lData = (long)inputDataw;
#else /*_LINUX*/
					if(inputDataw < 0){
						if((nCardinal & 1)==0)		/* BCD1 */
							numInp->data.lData = (long)(-inputDataw) | 0xf0000000;
						else
							numInp->data.lData = (long)(-inputDataw) | 0x80000000;
					} else
						numInp->data.lData = (long)inputDataw;
#endif /*_LINUX*/
				}
			}
			break;
		case NUM_SIZE_OB_SHORT:
			if( nCardinal == 0 ){	// OCT
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
				_stscanf(pszStringInp,("%lo"),&inputDataw);
#else /*_LINUX*/
				_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw);
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end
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
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if((nResult = RangeCheck((nSign)? TYPE_SHORT:TYPE_WORD, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
								&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.sData = (SHORT)ceil(inputData);
				} else {
					numInp->data.wData = (WORD)ceil(inputData);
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
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if((nResult = RangeCheck((nSign)? TYPE_SHORT:TYPE_WORD, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
								&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.sData = (SHORT)ceil(inputData);
				} else {
					numInp->data.wData = (WORD)ceil(inputData);
				}
			}
			break;
		case NUM_SIZE_OB_LONG:
			if( nCardinal == 0 ){	// OCT
//KIMURA 2000/03/26 入力で止まる start
#ifdef _LINUX
				// [SAKAUE_2000_09_29]
				// [文字列から8進数データを作成する]
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				if(nSign){
					numInp->nType = TYPE_LONG;
					inputDataw = 0;
					inputDataw=(int64)ato04X(pszStringInp,nCardinal);
					inputData = (double)inputDataw;
				} else {
					numInp->nType = TYPE_ULONG;
					inputData = 0;
					inputData =ato04X(pszStringInp,nCardinal);
				}
#else /*_LINUX*/
				numInp->nType = TYPE_ULONG;
				_stscanf(pszStringInp,TEXT("%I64o"),&inputDataw);
				inputData = (double)inputDataw;
#endif /*_LINUX*/
//KIMURA 2000/03/26 入力で止まる end

				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck(numInp->nType, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
								&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.lData = (LONG)ceil(inputData);
				} else {
					numInp->data.ulData = (ULONG)ceil(inputData);
				}
				// [End]
			} else {	// BIN
				int i;
				// [SAKAUE_2000_10_14]
				// [最上位ビットに１を立てるとinputDatawの場合マイナスとなる]
				// [double型変数inputDataで計算するように修正する]
				// [Start]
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
				// [End]
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!pNum->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck(numInp->nType, checkData,pNum->nInpUpperFg,pNum->nInpUnderFg,
								&nnrUpper, &nnrUnder,inputData,pNum->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.lData = (LONG)ceil(inputData);
				} else {
					numInp->data.ulData = (ULONG)ceil(inputData);
				}
				// [End]
			}
			break;
	}
	return(TRUE);
}
