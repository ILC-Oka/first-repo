//	@(h) NumStr.cpp  		   ver 1.01 ( '01.02.06 S.Nakata )
//	@(s) 
//		ビットランプ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		数値表示＆入力部品に関するOnEvent関数群を集めたものである。
//
/* 修正履歴: NAKATA 2001/02/06 V1.01BCD小数点対応	*/

#include "partscommoninclude.h"
#include "_NumIo.h"
#include "NumIoRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static int RangeCheck(unsigned short nType, double inputData, short fCheckUpper,short fCheckUnder,
						PNUM_NUM_RUN pnnrUpper,PNUM_NUM_RUN pnnrUnder,double inputData1,short nUnitCheck)
{
	double dUpper, dUnder;

//	Ver.1.00A	[負の数値が正しくチェックされない]
	short s1;
	WORD w1;
	long l1;
	unsigned long ul1;
	_TCHAR szComp1[101],szComp2[101];

	ASSERT(pnnrUpper != NULL);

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
	
	ASSERT(pnnrUnder != NULL);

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
			// [SAKAUE_2000_10_10]
			// [マイナス値の場合の範囲チェックを追加する]
			// [Start]
			if(!nUnitCheck && inputData < 0)		// 00.10.21 K.Konomi 条件追加
				return -4;
			// [end]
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
			// [SAKAUE_2000_10_10]
			// [マイナス値の場合の範囲チェックを追加する]
			// [Start]
			if(!nUnitCheck && inputData < 0)		// 00.10.21 K.Konomi 条件追加
				return -4;
			// [end]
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
static int RangeCheckDouble(unsigned short nType, double inputData, 
							unsigned short fCheckUpper, unsigned short fCheckUnder,
							PNUM_NUM_RUN pnnrUpper, PNUM_NUM_RUN pnnrUnder)
{
	double dUpper, dUnder;

	ASSERT(pnnrUpper != NULL);
	if(fCheckUpper && pnnrUpper->nType != TYPE_NON ){
		dUpper=IPSSIsNumrDouble(pnnrUpper);			// 固定
		if( inputData > dUpper ){
			return -1;
		}
	}
	ASSERT(pnnrUnder != NULL);
	if(fCheckUnder && pnnrUnder->nType != TYPE_NON ){
		dUnder=IPSSIsNumrDouble(pnnrUnder);			// 固定
		if( inputData < dUnder ){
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
int PNLNumNumberFromString(void *pHandle, PPANEL_NUM_RUN ppNR,_TCHAR *pszStringInp,PNUM_NUM numInp) 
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
	int64 inputDataw;
	int64 inputCheckw;	/* APT20-468対応 */
	WORD wUnitNo;
	TCHAR szUnit[10*2],wc;
	char	cConv[STRING_MAX_CHAR+1];
	int i;		
	short fErr;
	double d,dCheck;

	if(_tcslen(pszStringInp)==1){
		wc = pszStringInp[0];
		if(wc == '.' || wc == '+' || wc == '-') return -5;		// 不正な入力
	}

	ASSERT(ppNR != NULL);

	nnrUnit = ppNR->numrUnit;
	nnrUpper = ppNR->numrInpUpper;
	nnrUnder = ppNR->numrInpUnder;
	nInt = ppNR->nInt;
	nDec = ppNR->nDec;
	nType = ppNR->nType;
	nSign = ppNR->nSign;
	nCardinal = ppNR->nCardinal;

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
		if(dProp == 0.0) dProp = 1.0;
	} else {
NO_UNIT:
		dProp = 1.0;
		dOfst = 0.0;
		szUnit[0]=0;
	}

	// 上限値 下限値の取得
	// 文字列→数値
	switch(nType){
		case NUM_SIZE_SHORT: // short
			if( nCardinal == CARDINAL_10 ){ // 10進
				if(nSign == 0){ // 符号なし
					numInp->nType = TYPE_WORD;	
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(TYPE_WORD, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg,
									&nnrUpper, &nnrUnder ,inputData,ppNR->nUnitCheck)) != TRUE){
						return nResult;
					}
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.wData = (WORD)strtoul( cConv, NULL, 10 );
				} else if(nSign == 1){ // 符号あり
					numInp->nType = TYPE_SHORT;
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(TYPE_SHORT, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
									&nnrUpper, &nnrUnder ,inputData,ppNR->nUnitCheck)) != TRUE){
						return nResult;
					}
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.wData = (short)strtol( cConv, NULL, 10 );
				}
			} else if( nCardinal == CARDINAL_16 ){ // 16進
//KIMURA 2000/03/26 入力で止まる start
				_stscanf(pszStringInp,("%lx"),&inputDataw);
//KIMURA 2000/03/26 入力で止まる end
				if(nSign){
					numInp->nType = TYPE_SHORT;
					inputData = (double)(inputDataw);
				} else {
					numInp->nType = TYPE_WORD;
					/* OS-9は最大32BitなのでULONGでのキャストが必要 2000.11.23 */
					inputData = (double)(unsigned long)inputDataw;
				}
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck((nSign)? TYPE_SHORT:TYPE_WORD, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.sData = (SHORT)ceil(inputData);
				} else {
					numInp->data.wData = (WORD)ceil(inputData);
				}
				// [End]
				sprintf( cConv, "%0.0lf", inputData );
				numInp->data.wData = (WORD)strtoul( cConv, NULL, 10 );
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
					if((nResult = RangeCheck(TYPE_ULONG, checkData, ppNR->nInpUpperFg,ppNR->nInpUnderFg,
									&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
						return nResult;
					}
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.ulData = strtoul( cConv, NULL, 10 );
				}
				else if(nSign == 1){
					numInp->nType = TYPE_LONG;
					_stscanf(pszStringInp,("%lf"),&inputData);
					checkData = inputData;
					inputData = ((inputData - dOfst)/dProp);
					if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
					if((nResult = RangeCheck(TYPE_LONG, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
									&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
						return nResult;
					}
					sprintf( cConv, "%0.0lf", inputData );
					numInp->data.lData = strtol( cConv, NULL, 10 );
				}
			}else if( nCardinal == CARDINAL_16 ){
//KIMURA 2000/03/26 入力で止まる start

				// [文字列から16進数データを作成する]
				// [SAKAUE_2000_10_14]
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

//KIMURA 2000/03/26 入力で止まる end
				
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck((nSign)? TYPE_LONG:TYPE_ULONG, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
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
		case NUM_SIZE_FLOAT: // float
			numInp->nType = TYPE_FLOAT;

			_stscanf(pszStringInp,("%lf"),&d);
			dCheck = d;
			d = (d - dOfst)/dProp;						
			if(!ppNR->nUnitCheck) dCheck = d;	// 単位逆変換してチェックする

			if((nResult = RangeCheckDouble(TYPE_FLOAT, dCheck,ppNR->nInpUpperFg,ppNR->nInpUnderFg, &nnrUpper, &nnrUnder)) != TRUE)
				return nResult;

			numInp->data.fData = (float)d;
			break;
		case NUM_SIZE_BCD_SHORT:
		case NUM_SIZE_BCD_LONG:
			if(nSign == 0){ // 符号なし
				numInp->nType = (nType==NUM_SIZE_BCD_SHORT)? TYPE_WORD:TYPE_ULONG;
				switch(nCardinal & 0xe){
				case 0:		/* dec */
//KIMURA 2000/03/26 入力で止まる start
					/* 01.02.06 add by S.Nakata
					/// V1.01 BCD小数点対応
					*/
					_stscanf(pszStringInp,("%lf"),&inputData);	
//KIMURA 2000/03/26 入力で止まる end
					break;
				case 2:		/* hex */
//KIMURA 2000/03/26 入力で止まる start
					_stscanf(pszStringInp,("%lx"),&inputDataw);
//KIMURA 2000/03/26 入力で止まる end
					break;
				case 4:		/* oct */
//KIMURA 2000/03/26 入力で止まる start
					_stscanf(pszStringInp,("%lo"),&inputDataw);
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
				/* 01.02.06 add by S.Nakata
				/// V1.01 BCD小数点対応
				*/
				if((nCardinal & 0xe) != 0)
					inputData = (double)inputDataw;
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if(ppNR->nInpUpperFg && ppNR->addressInpUpper.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUpper.data.wData = IPSSConvBcd2Bin(nnrUpper.data.wData,0,0,&fErr,4);
					} else {
						nnrUpper.data.ulData = IPSSConvDBcd2Bin(nnrUpper.data.ulData,0,0,&fErr,8);
					}
				}
				if(ppNR->nInpUnderFg && ppNR->addressInpUnder.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUnder.data.wData = IPSSConvBcd2Bin(nnrUnder.data.wData,0,0,&fErr,4);
					} else {
						nnrUnder.data.ulData = IPSSConvDBcd2Bin(nnrUnder.data.ulData,0,0,&fErr,8);
					}
				}
				if((nResult = RangeCheck(numInp->nType, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				// 2000.2.16 BIN -> BCD
				short n[8];
				if(inputData >= 0){
					inputDataw = (int64)(inputData+0.5);
				} else {
					inputDataw = (int64)(inputData-0.5);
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
//KIMURA 2000/03/26 BCD入力で止まる start
						/* 01.02.06 add by S.Nakata
						/// V1.01 BCD小数点対応
						*/
						_stscanf(pszStringInp,("%lf"),&inputData);
//KIMURA 2000/03/26 BCD入力で止まる end
						break;
					case 2:		/* hex */
//KIMURA 2000/03/26 入力で止まる start
						_stscanf(pszStringInp,("%lx"),&inputDataw1);
//KIMURA 2000/03/26 入力で止まる end
						break;
					case 4:		/* oct */
//KIMURA 2000/03/26 入力で止まる start
						_stscanf(pszStringInp,("%lo"),&inputDataw1);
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
					/* 01.02.06 add by S.Nakata
					/// V1.01 BCD小数点対応
					*/
					if((nCardinal & 0xe) != 0)
						inputData = (double)inputDataw1;
					checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				if(ppNR->nInpUpperFg && ppNR->addressInpUpper.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUpper.data.sData = IPSSConvBcd2Bin(nnrUpper.data.sData,1,nCardinal,&fErr,4);
					} else {
						nnrUpper.data.lData = IPSSConvDBcd2Bin(nnrUpper.data.lData,1,nCardinal,&fErr,8);
					}
				}
				if(ppNR->nInpUnderFg && ppNR->addressInpUnder.nType > TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接の時はBINにしておく
					if(nType==NUM_SIZE_BCD_SHORT){
						nnrUnder.data.sData = IPSSConvBcd2Bin(nnrUnder.data.sData,1,nCardinal,&fErr,4);
					} else {
						nnrUnder.data.lData = IPSSConvDBcd2Bin(nnrUnder.data.lData,1,nCardinal,&fErr,8);
					}
				}
				if((nResult = RangeCheck(numInp->nType, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				// 2000.2.16 BIN -> BCD
				short n[8];
				long nBcdSign = 1;
				if(inputData >= 0){
					inputDataw = (int64)(inputData+0.5);
				} else {
					inputDataw = (int64)(inputData-0.5);
				}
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
				}
			}
			break;
		case NUM_SIZE_OB_SHORT:
			if( nCardinal == 0 ){	// OCT
//KIMURA 2000/03/26 入力で止まる start
				_stscanf(pszStringInp,("%lo"),&inputDataw);
//KIMURA 2000/03/26 入力で止まる end
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if(nSign){
					numInp->nType = TYPE_SHORT;
					inputData = (double)inputDataw;
				} else {
					numInp->nType = TYPE_WORD;
					inputData = (double)(unsigned long)inputDataw;
				}
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck((nSign)? TYPE_SHORT:TYPE_WORD, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.sData = (SHORT)ceil(inputData);
				} else {
					numInp->data.wData = (WORD)ceil(inputData);
				}
				// [End]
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
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if(nSign){
					numInp->nType = TYPE_SHORT;
					inputData = (double)inputDataw;
				} else {
					numInp->nType = TYPE_WORD;
					inputData = (double)(unsigned long)inputDataw;
				}
				// [End]
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck((nSign)? TYPE_SHORT:TYPE_WORD, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.sData = (SHORT)ceil(inputData);
				} else {
					numInp->data.wData = (WORD)ceil(inputData);
				}
				// [End]
			}
			break;
		case NUM_SIZE_OB_LONG:
			if( nCardinal == 0 ){	// OCT
//KIMURA 2000/03/26 入力で止まる start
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
					inputData=ato04X(pszStringInp,nCardinal);
				}
//KIMURA 2000/03/26 入力で止まる end
				
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
#ifdef	SAKAUE_2000_10_14
				if((nResult = RangeCheck(TYPE_ULONG, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				numInp->data.ulData = (ULONG)ceil(inputData);
#else
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck(numInp->nType, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.lData = (LONG)ceil(inputData);
				} else {
					numInp->data.ulData = (ULONG)ceil(inputData);
				}
				// [End]
#endif
			} else {	// BIN
				int i;
#ifdef SAKAUE_2000_10_14
				numInp->nType = TYPE_ULONG;
				inputDataw = 0;
				for(i=0;i<(int)_tcslen(pszStringInp);i++){
					if(pszStringInp[i]=='1'){
						inputDataw = inputDataw*2 + 1;
					} else if(pszStringInp[i]=='0'){
						inputDataw = inputDataw*2;
					}
				}
				inputData = (double)inputDataw;
#else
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
#endif
				checkData = inputData;
				inputData = ((inputData - dOfst)/dProp);
				if(!ppNR->nUnitCheck) checkData = inputData;	// 単位逆変換してチェックする
#ifdef SAKAUE_2000_10_14
				if((nResult = RangeCheck(TYPE_ULONG, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				numInp->data.ulData = (ULONG)ceil(inputData);
#else
				// [SAKAUE_2000_10_14]
				// [符号あり／なしを分ける]
				// [Start]
				if((nResult = RangeCheck(numInp->nType, checkData,ppNR->nInpUpperFg,ppNR->nInpUnderFg, 
								&nnrUpper, &nnrUnder,inputData,ppNR->nUnitCheck)) != TRUE){
					return nResult;
				}
				if(nSign){
					numInp->data.lData = (LONG)ceil(inputData);
				} else {
					numInp->data.ulData = (ULONG)ceil(inputData);
				}
				// [End]
#endif
			}
			break;
	}
	return(TRUE);	
}
