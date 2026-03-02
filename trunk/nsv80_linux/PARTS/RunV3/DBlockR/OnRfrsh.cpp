//	@(h) OnRfrsh.cpp
//	@(s) 
//		Data block table部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		Data block table部品に関するOnRfrsh関数群を集めたものである。
//

// 修正履歴
// 2002.01.16 T.Sota APT20-071横スクロールボタン位置修正

#include "partscommoninclude.h"
//#include "LIMITS.H"		// Floatの最大／最小等定義 2001.08.14
#define PANEL_RUN
#include "DBlock.h"
#include "DBlkRun.h"
#include "StructDBlock.h"
#include <float.h>	// 2000.2.15

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
#define UpLeftCol		15
#define DownRightCol	0
#define BackCol1		254
#define BackCol2		7
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/

#ifdef _LINUX
#define MAKE_ICON_PATH "/fr0/run"
#endif

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
static short PNLComma( double dData, short nComma)
{
	short nPlace;
	if( nComma == -1 )
		return nComma;

	for( nPlace = 0; (dData = dData / 1000) >= 1 || dData <= -1; nPlace++);

	if( nComma < nPlace )
		return nPlace;
	return nComma;
}

static short PNLInt( double dData, short nInt)
{
	short nPlace;

	for( nPlace = 1; (dData = dData / 10) >= 1 || dData <= -1; nPlace++);

	if( nInt < nPlace )
		return nPlace;
	return nInt;
}
// MODULE   : PNLAddComma
// ABSTRACT : 数値文字列に桁区切り追加
// FUNCTION : 
// NOTE     : 
// RETURN   : none
// CREATE   : 98-10-13    T.Sota
// UPDATE   : none
static void PNLAddComma( _TCHAR *pszStringDisp, short nInt, short nDec, short nComma, double dData )
{
	short nLength = 0;
	short nAdd, nPos;
	_TCHAR *pszChar;
#ifdef _LINUX
	_TCHAR szComma[2] = { ',', '\0' };
#else /*OS9000*/
	_TCHAR szComma[2] = TEXT(",");
#endif /*OS9000*/
	_TCHAR szBuffer[1025]={0};

	if( nComma == -1)
		return;

	for(nComma = 0; (dData = dData/1000) >= 1 || dData <= -1; nComma++);

	if( nComma == 0 && pszStringDisp[1]==' ')	// 2000.2.8 Bugfix
		return;

	pszChar = pszStringDisp;
	while( *pszChar++ != ('\0') )
		nLength++;

	if( nDec > 0 )
		nLength -= (nDec + 2);
	else
		nLength--;

	// 2000.2.8 Bugfix
	if(pszStringDisp[1]!=' ' && nLength/4 > nComma) nComma = nLength/4;
	if( nComma == 0)
		return;
	if( dData < 0 ){
		szBuffer[0] = ' ';
		_tcscpy( &szBuffer[1],pszStringDisp );
		_tcscpy( pszStringDisp,szBuffer );
		nLength++;
	}
	for( nAdd = nComma; nAdd > 0; nAdd-- ){
		nLength -= 3;
		if( nLength < 0 ) break;
		for( nPos = 0; nPos < nLength; nPos++ )
			_tcsncpy(&pszStringDisp[nPos],&pszStringDisp[nPos+1],1);
		_tcsncpy(&pszStringDisp[nLength],szComma,1);
		nLength--;
	}
}
static short ConvNumType(short nDataType)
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
void DBT_GetNumRunData(PDBLK_NUM pNum,NUM_NUM_RUN *numr,PPARTS_STRUCT_RUN partsData,long lData,double dData)
{
	ASSERT( !((numr == NULL) && (pNum->nDataType == NUM_SEL_BCD2S)) );
	TRACE1(("DBT Data : type=%d, lData=%d\n", pNum->nDataType, lData));
	switch(pNum->nDataType){
		case NUM_SEL_INT:			/* INT */
		case NUM_SEL_UINT:			/* UINT */
		case NUM_SEL_BCD2:			/* BCD(16bit) */
		case NUM_SEL_BCD1S:			/* BCD1(16bit) */
		case NUM_SEL_BCD2S:			/* BCD2(16bit) */
			numr->nType = TYPE_SHORT;
			memcpy(&numr->data.sData ,&lData,sizeof(short));
			break;
		case NUM_SEL_DINT:			/* DINT */
		case NUM_SEL_UDINT:			/* UDINT */
		case NUM_SEL_BCD2L:			/* BCD(32bit) */
		case NUM_SEL_BCD1SL:		/* BCD1(32bit) */
		case NUM_SEL_BCD2SL:		/* BCD2(32bit) */
			numr->nType = TYPE_LONG;
			numr->data.lData = lData;
			break;
		case NUM_SEL_REAL:			/* REAL */
			numr->nType = TYPE_DOUBLE;
			numr->data.dData = dData;
			break;
	}
	numr->nValid = 1;
}
// MODULE   : NumStringFromNumber
// ABSTRACT : 数値より文字列に変換
// FUNCTION : 
// NOTE     : 
// RETURN   : TRUE(1)	成功
//			: FALSE(0)	失敗
// CREATE   : 98-10-13    T.Sota
// UPDATE   : none
/* XXX */
int NumStringFromNumber(void *pHandle, int nSelect, TCHAR *pszStringDisp, PNUM_NUM_RUN pnnrThis,double *dRawVal,double *dResultVal,int nColumn)
{
	TCHAR szString[(STRING_MAX_CHAR+1)*2];
	TCHAR szUnit[10*2];
	PDBLK_NUM ppNR;
	NUM_NUM_RUN nnrUnit;
	PNUM_NUM_RUN pnnrSelNum; 
	PPARTS_STRUCT_RUN partsData;
	unsigned short nInt;
	unsigned short nDec;
	unsigned short nType;
	unsigned short nSign;
	unsigned short nCardinal;
	NUM_NUM numProp,numOfst;
	double dProp,dOfst;
	WORD wUnitNo;
	short nComma;
	void* pMem;
	float fdata;
	TCHAR szConvert[(STRING_MAX_CHAR+1)*2];
	int i;
#ifdef _LINUX
	char szStrWk[STRING_MAX_CHAR+1];
	char szStrWk2[10+1];
	TCHAR szWk[32];
#endif

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	ppNR = partsData->pField[nColumn].dataField.pNum;
	nnrUnit = partsData->pnumrUnit[nColumn];
	
#if DEBUGMASK & DEBUG1
if ( nSelect == 0 ){
		printf("DBT NumStringFromNumber : "
			   "ppnrThis nType=%d, sData=%d, lData=%ld\n",
			   pnnrThis->nType, pnnrThis->data.sData, pnnrThis->data.lData );
}
#endif /* DEBUGMASK & DEBUG1 */
	switch(nSelect){ // 変換データ選択
		case 0: pnnrSelNum = pnnrThis; break;	// 表示データ
		case 1: pnnrSelNum = &partsData->pnumrUVal[nColumn]; break;	// 入力上限値 
		case 2: pnnrSelNum = &partsData->pnumrLVal[nColumn]; break;	// 入力下限値
		case 3:							// 指定上限値
		case 4:							// 指定上限値
		case 13:		// 2000.2.9		 指定下限値
		case 14:		// 2000.2.9		 指定下限値
				pnnrSelNum = pnnrThis;						// 指定
				break;
	}
	if(pnnrSelNum->nType == TYPE_NON){	// 設定無し
		pszStringDisp[0]=0;
		return 0;
	}
	nInt = ppNR->nInt;	// 整数部桁数
	nDec = ppNR->nDec;	// 小数部桁数
	nType = ppNR->nType;
	nCardinal = ppNR->nCardinal;
//	ConvNumType(ppNR->nDataType,ppNR->nCardinal,&nType,&nSign,&nCardinal);
	nSign = ConvNumType(ppNR->nDataType);
	if( ppNR->nComma == 1 )		// カンマ付き
		nComma = (nInt - 1) / 3;
	else
		nComma = -1;

	/* APT03-022 実数型を文字列に変換する場合は必ずFloatにする */
	switch(nSelect){ // 変換データ選択
	case 3:			// 指定上限値
	case 4:			// 指定上限値
	case 13:		// 指定下限値
	case 14:		// 指定下限値
		if( pnnrSelNum->nType == TYPE_DOUBLE ){
			nType = NUM_SIZE_DOUBLE;	// 2003.07.30 DOUBLE型で処理するように変更
		}
		break;
	default:
		break;
	}

	// 単位の処理
	wUnitNo = ppNR->wUnitNo;
	if(wUnitNo > 0 || ppNR->nUnit == 1 ){
		if( ppNR->nUnit == 0 ){
			IPSSGetUnitData( pHandle, wUnitNo, &numProp, &numOfst ,szUnit);
		} else {
			// 単位Ｎｏ間接指定
			IPSSIsNumrData( &nnrUnit, (void*)&wUnitNo );
			if(wUnitNo < 1 || wUnitNo >UNIT_NUM) goto NO_UNIT;
			IPSSGetUnitData( pHandle, wUnitNo, &numProp, &numOfst,szUnit );
		}
		// 00.12.15
		// [境界値を実数形式以外で入力された場合実数データとして認識できなくなる]
		// [実数データとしてOKかどうかの判定を追加する]
		// [実数データとして認められない場合は0となり処理を続行する]
#ifdef _LINUX
		_isnan_os9( &numProp.data.fData );
#endif
		fdata = numProp.data.fData;
		// T.Sota	'99.6.3	補正をやめてfloat->文字列->double変換
		if(fdata >0.0 && fdata <1.0){		// double に代入する時に補正
			//dProp = (double)(fdata-0.00000005);
		} else if(fdata < 0.0 && fdata > -1.0){		// double に代入する時に補正
			dProp = (double)(fdata-0.00000005);
		} else {
			dProp = (double)fdata;				// 単位ﾃﾞｰﾀはfloatで格納されている
		}
		fdata = numProp.data.fData;
		_stprintf(szConvert,("%lf"),fdata);
		_stscanf(szConvert,("%lf"),&dProp);
		_stprintf(szConvert,("%lf"),numOfst.data.fData);
		_stscanf(szConvert,("%lf"),&dOfst);
		if(dProp == 0.0) dProp = (double)fdata;
		if(dOfst == 0.0) dOfst = (double)numOfst.data.fData;
		// 2000.2.9 Bugfix
		if(nSelect > 0 && nSelect != 4 && nSelect != 14 && ppNR->nUnitCheck){	// 上下限値の時、スケール変換後でのﾁｪｯｸ指定時はそのままの値を文字列にsetする
			dProp = 1.0;										// 但し上下限値が無いときはその数値ﾀｲﾌﾟの範囲にスケール変換する(4の時)
			dOfst = 0.0;
		}
		if(nSelect > 0) szUnit[0]=0;	// 上下限値の時単位名称はつけない
	} else {
NO_UNIT:
		dProp = 1.0;
		dOfst = 0.0;
		szUnit[0]=0;
	}
	double dData,dDispUpper,dDataDummy;

	switch(nType){
		case NUM_SIZE_SHORT:	/* short */
			{
			WORD wData;
			short sData;
			if( nCardinal == 0 ){ /* 10進 */
				if(nSign == 0){	/* 符号なし */
					if( pnnrSelNum->nType != TYPE_DOUBLE ){
						IPSSIsNumrData( pnnrSelNum, (void*)&wData );
						dData = (double)((double)wData * dProp + dOfst);		// 倍率＆オフセット
					}else{
						IPSSIsNumrData( pnnrSelNum, (void*)&dData );
						dData = (double)((double)dData * dProp + dOfst);		// 倍率＆オフセット
					}
					if( nSelect == 0 ){
						dDispUpper = pow( (double)10,(int)ppNR->nInt );
					}
					if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
						dData = floor(dData);
					}
					if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
						dData = ceil(dData);
					}
					// 2000.2.9 Bugfix
					if( ppNR->nKetaMask && nSelect == 0  && dData >= dDispUpper ){
						dDataDummy = dData;
						dDataDummy = dDataDummy / dDispUpper;
						if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
						else dDataDummy = ceil( dDataDummy );
						dDataDummy = dData - dDataDummy * dDispUpper;
						dData = dDataDummy;
					}
					nComma = PNLComma( dData, nComma );
					nInt = PNLInt( dData, nInt );
					if( nComma != -1 && nDec > 0 )
						nInt++;
					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress == 1 )	// 2000.2.8 Bugfix
							_stprintf(szString,("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nComma+nDec),nDec);
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
							if( ppNR->nZeroSuppress == 1 )		// 2000.2.8 Bugfix
								_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
							else
								_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
						}else if( ppNR->nZeroSuppress == 1 )
							_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
					}
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
											szStrWk, STRING_MAX_CHAR, NULL, NULL);
						_stprintf(pszStringDisp,szStrWk,dData);
#else
						_stprintf(pszStringDisp,szString,dData);
#endif
						PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
						_tcscat(pszStringDisp,szUnit);
					*dRawVal = (double)wData;
				} else if(nSign == 1){ /* 符号あり */
					if( pnnrSelNum->nType != TYPE_DOUBLE ){
						IPSSIsNumrData( pnnrSelNum, (void*)&sData );
						dData = (double)((double)sData * dProp + dOfst);
					}else{
						IPSSIsNumrData( pnnrSelNum, (void*)&dData );
						dData = (double)((double)dData * dProp + dOfst);		// 倍率＆オフセット
					}
					if( nSelect == 0 ){
						dDispUpper = pow( (double)10,(int)ppNR->nInt );
					}
					if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
						dData = floor(dData);
					}
					if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
						dData = ceil(dData);
					}
					// 2000.2.9 Bugfix
					if( ppNR->nKetaMask && nSelect == 0 && fabs(dData) >= dDispUpper ){	// 00.12.4 K.Konomi 負の時の桁チェック処理のため
						dDataDummy = dData;
						dDataDummy = dDataDummy / dDispUpper;
						if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
						else dDataDummy = ceil( dDataDummy );
						dDataDummy = dData - dDataDummy * dDispUpper;
						dData = dDataDummy;
					}
					nComma = PNLComma( dData, nComma );
					nInt = PNLInt( dData, nInt );
					if( nComma != -1 && nDec > 0 )
						nInt++;

// 2002-03-19	Start	H.Ishii
// APT20-492対応 (APT20-518 数値部品の反映 T.Shimizu)
					if(dData < 0.0){
						nInt++;
					}
// 2002-03-19	End

					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress == 1 )	// 2000.2.8 Bugfix
							_stprintf(szString,(" %%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						else
							_stprintf(szString,(" %%%d.%df"),(nInt+nComma+nDec),nDec);
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
							if( ppNR->nZeroSuppress == 1 )		// 2000.2.8 Bugfix
								_stprintf(szString,(" %%0%d.%df"),(nInt+nDec),nDec);
							else
								_stprintf(szString,(" %%%d.%df"),(nInt+nDec),nDec);
						}else if( ppNR->nZeroSuppress == 1 )
							_stprintf(szString,(" %%0%d.%df"),(nInt+nDec),nDec);
						else
							_stprintf(szString,(" %%%d.%df"),(nInt+nDec),nDec);
					}
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (dData < 0.0)? &szString[1]:szString, -1,
											szStrWk, STRING_MAX_CHAR, NULL, NULL);
						_stprintf(pszStringDisp,szStrWk,dData);
						IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else
						_stprintf(pszStringDisp,(dData < 0.0)? &szString[1]:szString,dData);	// 2000.2.12
#endif
						PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
						_tcscat(pszStringDisp,szUnit);
					*dRawVal = (double)sData;
				}
			}else if( nCardinal == 1 ){ /* 16進 */
				IPSSIsNumrData( pnnrSelNum, (void*)&wData );
				if( nSelect == 0 ){
					dDispUpper = pow( (double)16,(int)ppNR->nInt );
				}
				if(nSign){		// 00.10.25 K.Konomi 符号を考慮
					IPSSIsNumrData( pnnrSelNum, (void*)&sData );
					*dRawVal = (double)sData;
				} else {
					*dRawVal = (double)wData;
				}
				dData = (double)((double)wData * dProp + dOfst);
				if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
					dData = floor(dData);
				}
				if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
					dData = ceil(dData);
				}
				if( ppNR->nZeroSuppress )
					_stprintf(szString,("%%0%dX%%s"),nInt);
				else
					_stprintf(szString,("%%%dX%%s"),nInt);
				if( ppNR->nKetaMask && nSelect == 0 && dData >= dDispUpper){// 2000.2.9 Bugfix
					dDataDummy = dData;
					dDataDummy = dDataDummy / dDispUpper;
					if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
					else dDataDummy = ceil( dDataDummy );
					dDataDummy = dData - dDataDummy * dDispUpper;
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szUnit, -1,
										szStrWk2, 10, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(unsigned long)dDataDummy,szStrWk2);
#else
					_stprintf(pszStringDisp,szString,(unsigned long)dDataDummy,szUnit);
#endif
				}else{
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szUnit, -1,
										szStrWk2, 10, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(unsigned long)dData,szStrWk2);
#else
					_stprintf(pszStringDisp,(const char*)szString,(unsigned long)dData,szUnit);
#endif
				}
			}
			}
			break;
		case NUM_SIZE_LONG: /* long */
			{
			unsigned long ulData;
			long lData;
			if( nCardinal == 0 ){
				if(nSign == 0){
					if( pnnrSelNum->nType != TYPE_DOUBLE ){
						IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
						dData = (double)((double)ulData * dProp + dOfst);
					}else{
						IPSSIsNumrData( pnnrSelNum, (void*)&dData );
						dData = (double)((double)dData * dProp + dOfst);		// 倍率＆オフセット
					}
					if( nSelect == 0 ){
						dDispUpper = pow( (double)10,(int)ppNR->nInt );
					}
					if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
						dData = floor(dData);
					}
					if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
						dData = ceil(dData);
					}
					if( ppNR->nKetaMask && nSelect == 0 && dData >= dDispUpper ){
						dDataDummy = dData;
						dDataDummy = dDataDummy / dDispUpper;
						if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
						else dDataDummy = ceil( dDataDummy );
						dDataDummy = dData - dDataDummy * dDispUpper;
						dData = dDataDummy;
					}
					nComma = PNLComma( dData, nComma );
					nInt = PNLInt( dData, nInt );
					if( nComma != -1 && nDec > 0 )
						nInt++;
					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress == 1 )	// 2000.2.8 Bugfix
							_stprintf(szString,("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nComma+nDec),nDec);
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
							if( ppNR->nZeroSuppress == 1 )		// 2000.2.8 Bugfix
								_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
							else
								_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
						}else if( ppNR->nZeroSuppress == 1 )
							_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
					}
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
											szStrWk, STRING_MAX_CHAR, NULL, NULL);
						_stprintf(pszStringDisp,szStrWk,dData);
#else
						_stprintf(pszStringDisp,szString,dData);
#endif
						PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
						_tcscat(pszStringDisp,szUnit);
					*dRawVal = (double)ulData;
				} else if(nSign == 1){
					if( pnnrSelNum->nType != TYPE_DOUBLE ){
						IPSSIsNumrData( pnnrSelNum, (void*)&lData );
						dData = (double)((double)lData * dProp + dOfst);
					}else{
						IPSSIsNumrData( pnnrSelNum, (void*)&dData );
						dData = (double)((double)dData * dProp + dOfst);		// 倍率＆オフセット
					}
					if( nSelect == 0 ){
						dDispUpper = pow( (double)10,(int)ppNR->nInt );
					}
					if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
						dData = floor(dData);
					}
					if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
						dData = ceil(dData);
					}
					if( ppNR->nKetaMask && nSelect == 0 && fabs(dData) >= dDispUpper ){	// 00.12.4 K.Konomi 負の時の桁チェック処理のため
						dDataDummy = dData;
						dDataDummy = dDataDummy / dDispUpper;
						if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
						else dDataDummy = ceil( dDataDummy );
						dDataDummy = dData - dDataDummy * dDispUpper;
						dData = dDataDummy;
					}
					nComma = PNLComma( dData, nComma );
					nInt = PNLInt( dData, nInt );
					if( nComma != -1 && nDec > 0 )
						nInt++;

// 2002-03-19	Start	H.Ishii
// APT20-492対応 (APT20-518 数値部品の反映 T.Shimizu)
					if(dData < 0.0){
						nInt++;
					}
// 2002-03-19	End

					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress == 1 )	// 2000.2.8 Bugfix
							_stprintf(szString,(" %%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						else
							_stprintf(szString,(" %%%d.%df"),(nInt+nComma+nDec),nDec);
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
							if( ppNR->nZeroSuppress == 1 )		// 2000.2.8 Bugfix
								_stprintf(szString,(" %%0%d.%df"),(nInt+nDec),nDec);
							else
								_stprintf(szString,(" %%%d.%df"),(nInt+nDec),nDec);
						}else if( ppNR->nZeroSuppress == 1 )
							_stprintf(szString,(" %%0%d.%df"),(nInt+nDec),nDec);
						else
							_stprintf(szString,(" %%%d.%df"),(nInt+nDec),nDec);
					}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (dData < 0.0)? &szString[1]:szString, -1,
											szStrWk, STRING_MAX_CHAR, NULL, NULL);
							_stprintf(pszStringDisp,szStrWk,dData);
						IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else
						_stprintf(pszStringDisp,(dData < 0.0)? &szString[1]:szString,dData);	// 2000.2.12
#endif
							PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
						_tcscat(pszStringDisp,szUnit);
					*dRawVal = (double)lData;
				}
			}else if( nCardinal == 1 ){
				IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
				if( nSelect == 0 ){
					dDispUpper = pow( (double)16,(int)ppNR->nInt );
				}
				if(nSign){		// 00.10.25 K.Konomi 符号を考慮
					IPSSIsNumrData( pnnrSelNum, (void*)&lData );
					*dRawVal = (double)lData;
				} else {
					*dRawVal = (double)ulData;
				}
				dData = (double)((double)ulData * dProp + dOfst);
				if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
					dData = floor(dData);
				}
				if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
					dData = ceil(dData);
				}
				if( ppNR->nZeroSuppress )
					_stprintf(szString,("%%0%dX%%s"),nInt);
				else
					_stprintf(szString,("%%%dX%%s"),nInt);
				if( ppNR->nKetaMask && nSelect == 0 && dData >= dDispUpper ){// 2000.2.9 Bugfix
					dDataDummy = dData;
					dDataDummy = dDataDummy / dDispUpper;
					if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
					else dDataDummy = ceil( dDataDummy );
					dDataDummy = dData - dDataDummy * dDispUpper;
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szUnit, -1,
										szStrWk2, 10, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(unsigned long)dDataDummy,szStrWk2);
#else
					_stprintf(pszStringDisp,szString,(unsigned long)dDataDummy,szUnit);
#endif
				}else{
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szUnit, -1,
										szStrWk2, 10, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(unsigned long)dData,szStrWk2);
#else
					_stprintf(pszStringDisp,(const char*)szString,(unsigned long)dData,szUnit);
#endif
				}
			}
			}
			break;
		case NUM_SIZE_FLOAT: /* float ->Dblockではdouble */
			{
			double fData;
			IPSSIsNumrData( pnnrSelNum, (void*)&fData );
#ifdef _LINUX
			if(_finite_os9(&fData)==0){
Float_Over:
				TCHAR szTemp[2] = { '\0', '\0' };
				_tcscpy(pszStringDisp,szTemp);
				szTemp[0] = '#';
				for( i = 0; i < nInt; i++ ){
					_tcscat( pszStringDisp,szTemp);
				}
				if(nDec > 0){
					szTemp[0] = '.';
					_tcscat(pszStringDisp,szTemp);
					szTemp[0] = '#';
					for( i = 0; i < nDec; i++ ){
						_tcscat( pszStringDisp,szTemp);
					}
				}
#else /*_LINUX*/
			if(_isnan(fData)){	// 2000.3.8
Float_Over:
				_tcscpy(pszStringDisp,_T(""));
				for( i = 0; i < nInt; i++ ){
					_tcscat( pszStringDisp,TEXT("#"));
				}
				if(nDec > 0){
					_tcscat(pszStringDisp,TEXT("."));
					for( i = 0; i < nDec; i++ ){
						_tcscat( pszStringDisp,TEXT("#"));
					}
				}
#endif /*_LINUX*/
				*dResultVal = 0.0;
				return FALSE;
			}
			if( nSelect == 0 ){
				dDispUpper = pow( (double)10,(int)ppNR->nInt );
			}
			*dRawVal = fData;
#ifdef _LINUX
			dDataDummy = fData;
			dDataDummy = (double)(dDataDummy * dProp + dOfst);
			if(_finite_os9((double *)&dDataDummy)==0){		// 2000.5.27
				goto Float_Over;
			}
/* 2001.04.13 add by S.Nakata : APT02_003不具合対応 Float 範囲ﾁｪｯｸ追加(S)
→2001.07.05 NS_V11-192不具合対応 絶対値で確認するように修正→2001.07.06 0.0は有効とする */
			if( dDataDummy != 0.0 && 
			    (float)fabs(dDataDummy) < FLT_MIN || (float)fabs(dDataDummy) > FLT_MAX ) {
/*			if( (float)dDataDummy < FLT_MIN || (float)dDataDummy > FLT_MAX ) {*/
				goto Float_Over;
			}
/* 2001.04.13 add by S.Nakata : APT02_003不具合対応 Float 範囲ﾁｪｯｸ追加(E) */
			fData = (float)dDataDummy;
#else /*_LINUX*/
			fData = (fData * dProp + dOfst);
			if(_finite(fData)==0){		// 2000.5.27
				goto Float_Over;
			}
#endif /*_LINUX*/
			if( ppNR->nKetaMask && nSelect == 0 ){// 2000.2.9 Bugfix
				dDataDummy = fData;
				dDataDummy = dDataDummy / dDispUpper;
				if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
				else dDataDummy = ceil( dDataDummy );
				dDataDummy = fData - dDataDummy * dDispUpper;
				fData = (float)dDataDummy;
			}
			nComma = PNLComma( fData, nComma );
			nInt = PNLInt( fData, nInt );
			if( nComma != -1 && nDec > 0 )
				nInt++;

// 2002-03-19	Start	H.Ishii
// APT20-492対応 (APT20-518 数値部品の反映 T.Shimizu)
			if(fData < 0.0){
				nInt++;
			}
// 2002-03-19	End

			if( nComma != -1 ){		// ,付き
				_stprintf(szString,(" %%%d.%df"),(nInt+nComma+nDec),nDec);
			} else {
				if(nDec>0) nInt++;	// 小数点付き
				if( ppNR->nZeroSuppress == 1 )		// 2000.2.8 Bugfix
					_stprintf(szString,(" %%0%d.%df"),nInt+nDec,nDec);	// 2000.2.12
				else
					_stprintf(szString,(" %%%d.%df"),nInt+nDec,nDec);
			}
#ifdef _LINUX
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (fData < 0.0)? &szString[1]:szString, -1,
									szStrWk, STRING_MAX_CHAR, NULL, NULL);
// T.Sota 2002/1/18 APT20-101 >>
// 12.5 -> 13 
				if( nDec == 0 ){
					dDataDummy = fData / 1.0; 
					if( dDataDummy > 0.0 ) fData = (dDataDummy >= 0.5) ? ceil(fData):floor(fData);
					else if( dDataDummy < 0.0 ) fData = (dDataDummy <= -0.5) ? floor(fData):ceil(fData);
				}
// T.Sota 2002/1/18 APT20-101 <<
				//表示する桁にあわせて繰り上げを行う。
		        fData = PARTSCMN_AdvanceNumber(fData,nDec);

				_stprintf(pszStringDisp,szStrWk,fData);
				IPSSModifyNumberDigit(fData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /*_LINUX*/
//				_stprintf(pszStringDisp,szString,fData);
				_stprintf(pszStringDisp,(fData < 0.0)? &szString[1]:szString,fData);	// 2000.2.12
#endif
				PNLAddComma(pszStringDisp, nInt, nDec, nComma, fData);
				_tcscat(pszStringDisp,szUnit);
			dData = fData;
			}
			break;
		case NUM_SIZE_BCD_SHORT:	/* bcd short */
			{
			WORD wBCD;
			short nBin,fErr,nData;
			/* 01.02.06 add by S.Nakata 
			/// V1.01 BCD小数点対応
			*/
#ifdef NO_DEC
			nDec=0;
#endif
			IPSSIsNumrData( pnnrSelNum, (void*)&wBCD );
			nBin = IPSSConvBcd2Bin(wBCD,nSign,nCardinal,&fErr,ppNR->nInt);

			if(fErr){
#ifdef _LINUX
				pszStringDisp[0] = '\0';
				_stprintf(szWk,("#"));
				for( i = 0; i < nInt; i++ ){
					_tcscat( pszStringDisp,szWk);
				}
#else /*_LINUX*/
				_tcscpy(pszStringDisp,_T(""));
				for( i = 0; i < nInt; i++ ){
					_tcscat( pszStringDisp,TEXT("#"));
				}
#endif /*_LINUX*/
				return FALSE;
			}
			if( nSelect == 0 ){
				dDispUpper = pow( (double)10,(int)ppNR->nInt );
			}
			*dRawVal = (double)nBin;
			dData = (double)((double)nBin * dProp + dOfst);		// 倍率＆オフセット
			if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
				dData = floor(dData);
			}
			if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
				dData = ceil(dData);
			}
			if( ppNR->nKetaMask && nSelect == 0 && fabs(dData) >= dDispUpper ){	// 00.12.4 K.Konomi 負の時の桁チェック処理のため
				dDataDummy = dData;
				dDataDummy = dDataDummy / dDispUpper;
				if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
				else dDataDummy = ceil( dDataDummy );
				dDataDummy = dData - dDataDummy * dDispUpper;

#ifdef NO_DEC
				nData = (short)dDataDummy;
#else
				nData = (short)dDataDummy;
				dData = dDataDummy;
#endif
				nComma = PNLComma( dDataDummy, nComma );
				nInt = PNLInt( dDataDummy, nInt );
				if( nComma != -1 && nDec > 0 )
					nInt++;
				switch(nCardinal & 0xe){
				case 0:				/* dec */
#ifdef NO_DEC
					if( ppNR->nZeroSuppress == 1){
						if( nComma == -1 )
							_stprintf(szString,TEXT("%%0%dd"),nInt);
						else
							_stprintf(szString,TEXT("%%0%dd"),nInt+nComma);
					}else{
						if( nComma == -1 )
							_stprintf(szString,TEXT("%%%dd"),nInt);
						else
							_stprintf(szString,TEXT("%%%dd"),nInt+nComma+nDec);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(long)nData);
#else /*_LINUX*/
					_stprintf(pszStringDisp,szString,(long)nData);
#endif /*_LINUX*/
#else
					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress == 1 )
							_stprintf(szString,("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nComma+nDec),nDec);
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
							if( ppNR->nZeroSuppress == 1 )
								_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
							else
								_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
						}else if( ppNR->nZeroSuppress == 1 )
							_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					// [APT06-006] 2006.06.15
					// doubleを期待する書式でlong値を指定すると、不正アクセスを起こす
					//_stprintf(pszStringDisp,szStrWk,(long)dData);
					_stprintf(pszStringDisp,szStrWk,dData);
					IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else
					_stprintf(pszStringDisp,szString,(long)dData);
#endif
#endif	/* NO_DEC */
					PNLAddComma( pszStringDisp, nInt, nDec, nComma, dDataDummy);
					_tcscat(pszStringDisp,szUnit);
					break;
				case 2:				/* hex */
					if( ppNR->nZeroSuppress == 1){
						_stprintf(szString,("%%0%dX"),nInt);
					}else{
						_stprintf(szString,("%%%dX"),nInt);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(WORD)nData);
#else
					_stprintf(pszStringDisp,szString,(WORD)nData);		// 2000.2.8 Bugfix
#endif
					_tcscat(pszStringDisp,szUnit);
					break;
				case 4:				/* oct */
					if( ppNR->nZeroSuppress == 1){
						_stprintf(szString,("%%0%do"),nInt);
					}else{
						_stprintf(szString,("%%%do"),nInt);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(WORD)nData);
#else
					_stprintf(pszStringDisp,szString,(WORD)nData);		// 2000.2.8 Bugfix
#endif
					_tcscat(pszStringDisp,szUnit);
					break;
				case 8:				/* bin */
					{
					WORD wData,wBit;
					int i,j;
					wData = (WORD)nData;
					for(i=0,j=0,wBit=0x8000;wBit!=0;i++,wBit>>=1){
						pszStringDisp[i] = '0'+((wData & wBit)? 1:0);
						j++;
						if(ppNR->nComma==1 && (j%4)==0 && j != 16)
							pszStringDisp[++i] = ',';
					}
					pszStringDisp[i]=0;
					_tcscat(pszStringDisp,szUnit);
					}
					break;
				}
			}else{
				nData = (short)dData;
				nComma = PNLComma( dData, nComma );
				nInt = PNLInt( dData, nInt );
				if( nComma != -1 && nDec > 0 )
					nInt++;
				switch(nCardinal & 0xe){
				case 0:				/* dec */
#ifdef NO_DEC
					if( ppNR->nZeroSuppress == 1 ){
						if( nComma == -1 )
							_stprintf(szString,TEXT("%%0%dd"),nInt);
						else
							_stprintf(szString,TEXT("%%0%dd"),nInt+nComma+nDec);
					}else{
						if( nComma == -1 )
							_stprintf(szString,TEXT("%%%dd"),nInt);
						else
							_stprintf(szString,TEXT("%%%dd"),nInt+nComma+nDec);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					// [SAKAUE_2000_10_07]
					// [short型のnDataに入れた時点で32767以上はマイナスになってしまう]
					// [dDataの値を直接変換するように修正する]
//					_stprintf(pszStringDisp,szStrWk,(long)nData);
					_stprintf(pszStringDisp,szStrWk,(long)dData);
#else /*_LINUX*/
					_stprintf(pszStringDisp,szString,(long)nData);
#endif /*_LINUX*/
#else
					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress == 1 )
							_stprintf(szString,("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nComma+nDec),nDec);
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
							if( ppNR->nZeroSuppress == 1 )		// 2000.2.8 Bugfix
								_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
							else
								_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
						}else if( ppNR->nZeroSuppress == 1 )
							_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStrWk, STRING_MAX_CHAR + 2, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,dData);
					IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else
					_stprintf(pszStringDisp,szString,dData);
#endif
#endif /* NO_DEC */
					PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
					_tcscat(pszStringDisp,szUnit);
					break;
				case 2:				/* hex */
					if( ppNR->nZeroSuppress == 1){
						_stprintf(szString,("%%0%dX"),nInt);
					}else{
						_stprintf(szString,("%%%dX"),nInt);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(WORD)nData);
#else
					_stprintf(pszStringDisp,szString,(WORD)nData);		// 2000.2.8 Bugfix
#endif
					_tcscat(pszStringDisp,szUnit);
					break;
				case 4:				/* oct */
					if( ppNR->nZeroSuppress == 1){
						_stprintf(szString,("%%0%do"),nInt);
					}else{
						_stprintf(szString,("%%%do"),nInt);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(WORD)nData);
#else
					_stprintf(pszStringDisp,szString,(WORD)nData);		// 2000.2.8 Bugfix
#endif
					_tcscat(pszStringDisp,szUnit);
					break;
				case 8:				/* bin */
					{
					WORD wData,wBit;
					int i,j;
					wData = (WORD)nData;
					for(i=0,j=0,wBit=0x8000;wBit!=0;i++,wBit>>=1){
						pszStringDisp[i] = '0'+((wData & wBit)? 1:0);
						j++;
						if(ppNR->nComma==1 && (j%4)==0 && j != 16)
							pszStringDisp[++i] = ',';
					}
					pszStringDisp[i]=0;
					_tcscat(pszStringDisp,szUnit);
					}
					break;
				}
			}
			}
			break;
		case NUM_SIZE_BCD_LONG:		/* bcd long */
			{
			unsigned long ulBCD;
			long lBin,lData;
			short fErr;
#ifdef NO_DEC
			nDec=0;
#endif
			IPSSIsNumrData( pnnrSelNum, (void*)&ulBCD );
			lBin = IPSSConvDBcd2Bin(ulBCD,nSign,nCardinal,&fErr,ppNR->nInt);
			if(fErr){
#ifdef _LINUX
				pszStringDisp[0] = '\0';
				_stprintf(szWk,("#"));
				for( i = 0; i < nInt; i++ ){
					_tcscat( pszStringDisp,szWk);
				}
#else /*_LINUX*/
				_tcscpy(pszStringDisp,_T(""));
				for( i = 0; i < nInt; i++ ){
					_tcscat( pszStringDisp,TEXT("#"));
				}
#endif /*_LINUX*/
				*dResultVal = 0.0;
				return FALSE;
			}
			if( nSelect == 0 ){
				dDispUpper = pow( (double)10,(int)ppNR->nInt );
			}
			*dRawVal = (double)lBin;
			dData = (double)((double)lBin * dProp + dOfst);		// 倍率＆オフセット
			if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
				dData = floor(dData);
			}
			if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
				dData = ceil(dData);
			}
//			if( ppNR->nKetaMask && nSelect == 0 && dData >= dDispUpper){
			if( ppNR->nKetaMask && nSelect == 0 && fabs(dData) >= dDispUpper){	// 00.12.4 K.Konomi 負の時の桁チェック処理のため
				dDataDummy = dData;
//				if( nSign )
//					dDataDummy = (long)dDataDummy % (long)dDispUpper;
//				else
//					dDataDummy = (ULONG)dDataDummy % (ULONG)dDispUpper;
				dDataDummy = dDataDummy / dDispUpper;
				if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
				else dDataDummy = ceil( dDataDummy );
				dDataDummy = dData - dDataDummy * dDispUpper;
#ifdef NO_DEC
				lData = (long)dDataDummy;
#else
				lData = (long)dDataDummy;
				dData = dDataDummy;
#endif
				nComma = PNLComma( dDataDummy, nComma );
				nInt = PNLInt( dDataDummy, nInt );
				if( nComma != -1 && nDec > 0 )
					nInt++;
				switch(nCardinal & 0xe){
				case 0:				/* dec */
#ifdef NO_DEC
					if( ppNR->nZeroSuppress == 1 ){
						if( nComma == -1 )
							_stprintf(szString,TEXT("%%0%dd"),nInt);
						else
							_stprintf(szString,TEXT("%%0%dd"),nInt+nComma);
					}else{
						if( nComma == -1 )
							_stprintf(szString,TEXT("%%%dd"),nInt);
						else
							_stprintf(szString,TEXT("%%%dd"),nInt+nComma);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,lData);
#else /*LINUX*/
					_stprintf(pszStringDisp,szString,lData);
#endif /*LINUX*/
#else
					if( nComma != -1 ){		// ,付き
						if( nDec == 0 && ppNR->nZeroSuppress == 1 )
							_stprintf(szString,("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nComma+nDec),nDec);
					} else {
						if(nDec>0){
							nInt++;	// 小数点付き
							if( ppNR->nZeroSuppress == 1 )
								_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
							else
								_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
						}else if( ppNR->nZeroSuppress == 1 )
							_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
								-1, (LPSTR)szStrWk, STRING_MAX_CHAR + 2, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,dData);
					IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else
					_stprintf(pszStringDisp,szString,dData);
#endif
#endif /* NO_DEC */
					PNLAddComma( pszStringDisp, nInt, nDec, nComma, dDataDummy);
					_tcscat(pszStringDisp,szUnit);
					break;
				case 2:				/* hex */
					if( ppNR->nZeroSuppress == 1){
						_stprintf(szString,("%%0%dX"),nInt);
					}else{
						_stprintf(szString,("%%%dX"),nInt);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,lData);
#else
					_stprintf(pszStringDisp,szString,lData);
#endif
					_tcscat(pszStringDisp,szUnit);
					break;
				case 4:				/* oct */
					if( ppNR->nZeroSuppress == 1){
						_stprintf(szString,("%%0%do"),nInt);
					}else{
						_stprintf(szString,("%%%do"),nInt);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,lData);
#else
					_stprintf(pszStringDisp,szString,lData);
#endif
					_tcscat(pszStringDisp,szUnit);
					break;
				case 8:				/* bin */
					{
					int i,j;
					unsigned long ulData,ulBit;
					ulData = (unsigned long)lData;
					for(i=0,j=0,ulBit=0x80000000;ulBit!=0;i++,ulBit>>=1){
						pszStringDisp[i] = '0'+((ulData & ulBit)? 1:0);
						j++;
						if(ppNR->nComma==1 && (j%4)==0 && j != 32)
							pszStringDisp[++i] = ',';
					}
					pszStringDisp[i]=0;
					_tcscat(pszStringDisp,szUnit);
					}
					break;
				}
			}else{
				lData = (long)dData;
				nComma = PNLComma( dData, nComma );
				nInt = PNLInt( dData, nInt );
				if( nComma != -1 && nDec > 0 )
					nInt++;
				switch(nCardinal & 0xe){
				case 0:				/* dec */
#ifdef NO_DEC
					if( ppNR->nZeroSuppress == 1 ){
						if( nComma == -1 )
							_stprintf(szString,TEXT("%%0%dd"),nInt);
						else
							_stprintf(szString,TEXT("%%0%dd"),nInt+nComma);
					}else{
						if( nComma == -1 )
							_stprintf(szString,TEXT("%%%dd"),nInt);
						else
							_stprintf(szString,TEXT("%%%dd"),nInt+nComma);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,lData);
#else /*_LINUX*/
					_stprintf(pszStringDisp,szString,lData);
#endif /*_LINUX*/
#else
				if( nComma != -1 ){		// ,付き
					if( nDec == 0 && ppNR->nZeroSuppress == 1 )
						_stprintf(szString,("%%0%d.%df"),(nInt+nComma+nDec-1),nDec);
					else
						_stprintf(szString,("%%%d.%df"),(nInt+nComma+nDec),nDec);
				} else {
					if(nDec>0){
						nInt++;	// 小数点付き
						if( ppNR->nZeroSuppress == 1 )		// 2000.2.8 Bugfix
							_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
						else
							_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
					}else if( ppNR->nZeroSuppress == 1 )
						_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
					else
						_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
				}
#ifdef _LINUX
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
							-1, (LPSTR)szStrWk, STRING_MAX_CHAR + 2, NULL, NULL);
				_stprintf(pszStringDisp,szStrWk,dData);
				IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else
				_stprintf(pszStringDisp,szString,dData);
#endif
#endif /* NO_DEC */
				PNLAddComma( pszStringDisp, nInt, nDec, nComma, dData);
					_tcscat(pszStringDisp,szUnit);
					break;
				case 2:				/* hex */
					if( ppNR->nZeroSuppress == 1){
						_stprintf(szString,("%%0%dX"),nInt);
					}else{
						_stprintf(szString,("%%%dX"),nInt);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,lData);
#else
					_stprintf(pszStringDisp,szString,lData);
#endif
					_tcscat(pszStringDisp,szUnit);
					break;
				case 4:				/* oct */
					if( ppNR->nZeroSuppress == 1){
						_stprintf(szString,("%%0%do"),nInt);
					}else{
						_stprintf(szString,("%%%do"),nInt);
					}
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,lData);
#else
					_stprintf(pszStringDisp,szString,lData);
#endif
					_tcscat(pszStringDisp,szUnit);
					break;
				case 8:				/* bin */
					{
					int i,j;
					unsigned long ulData,ulBit;
					ulData = (unsigned long)lData;
					for(i=0,j=0,ulBit=0x80000000;ulBit!=0;i++,ulBit>>=1){
						pszStringDisp[i] = '0'+((ulData & ulBit)? 1:0);
						j++;
						if(ppNR->nComma==1 && (j%4)==0 && j != 32)
							pszStringDisp[++i] = ',';
					}
					pszStringDisp[i]=0;
					_tcscat(pszStringDisp,szUnit);
					}
					break;
				}
			}
			}
			break; 
		case NUM_SIZE_OB_SHORT:		/* OCT/BIN (short) */
			{
			WORD wData,wBit;
			int i,j;
			unsigned long ulData;
			short sData;

			IPSSIsNumrData( pnnrSelNum, (void*)&wData );
			*dRawVal = (double)wData;
			dData = (double)((double)wData * dProp + dOfst);
			if(nSign){		// 00.10.25 K.Konomi 符号を考慮
				IPSSIsNumrData( pnnrSelNum, (void*)&sData );
				*dRawVal = (double)sData;
			}
			if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
				dData = floor(dData);
			}
			if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
				dData = ceil(dData);
			}
			if( nCardinal == 0 ){ // OCT
				if( nSelect == 0 ){
					dDispUpper = pow( (double)8,(int)ppNR->nInt );
				}
				if( ppNR->nZeroSuppress == 1 )
					_stprintf(szString,("%%0%do%%s"),nInt);
				else
					_stprintf(szString,("%%%do%%s"),nInt);
				if( ppNR->nKetaMask && nSelect == 0 ){// 2000.2.9 Bugfix
					dDataDummy = dData;
					dDataDummy = dDataDummy / dDispUpper;
					if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
					else dDataDummy = ceil( dDataDummy );
					dDataDummy = dData - dDataDummy * dDispUpper;
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szUnit, -1,
										szStrWk2, 10, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(unsigned long)dDataDummy,szStrWk2);
#else
					_stprintf(pszStringDisp,szString,(unsigned long)dDataDummy,szUnit);
#endif
				}else{
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szUnit, -1,
										szStrWk2, 10, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(unsigned long)dData,szStrWk2);
#else
					_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif
				}
			} else {			  // BIN
				ulData = (unsigned long)dData;
				if(nSelect > 0){		// 2000.2.10 Bugfix
					_stprintf(pszStringDisp,("H%04X"),ulData);
					break;
				}
				for(i=0,j=0,wBit=0x8000;wBit!=0;i++,wBit>>=1){
					pszStringDisp[i] = '0'+((ulData & wBit)? 1:0);
					j++;
					if(ppNR->nComma==1 && (j%4)==0 && j != 16)
						pszStringDisp[++i] = ',';
				}
				pszStringDisp[i]=0;
				_tcscat(pszStringDisp,szUnit);
			}
			}
			break;
		case NUM_SIZE_OB_LONG:		/* OCT/BIN (long) */
			{
			unsigned long ulData,ulBit;
			int i,j;
			long lData;

			IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
			*dRawVal = (double)ulData;
			dData = (double)((double)ulData * dProp + dOfst);
			if(nSign){		// 00.10.25 K.Konomi 符号を考慮
				IPSSIsNumrData( pnnrSelNum, (void*)&lData );
				*dRawVal = (double)lData;
			}
			if(nSelect == 3 && nDec==0){		// 2000.2.9 Bugfix
				dData = floor(dData);
			}
			if(nSelect == 13 && nDec==0){		// 2000.2.9 Bugfix
				dData = ceil(dData);
			}
			if( nCardinal == 0 ){ // OCT
				if( nSelect == 0 ){
					dDispUpper = pow( (double)8,(int)ppNR->nInt );
				}
				if( ppNR->nZeroSuppress == 1 )
					_stprintf(szString,("%%0%do%%s"),nInt);
				else
					_stprintf(szString,("%%%do%%s"),nInt);
				if( ppNR->nKetaMask && nSelect == 0 ){
					dDataDummy = dData;
					dDataDummy = dDataDummy / dDispUpper;
					if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
					else dDataDummy = ceil( dDataDummy );
					dDataDummy = dData - dDataDummy * dDispUpper;
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szUnit, -1,
										szStrWk2, 10, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(unsigned long)dDataDummy,szStrWk2);
#else
					_stprintf(pszStringDisp,szString,(unsigned long)dDataDummy,szUnit);
#endif
				}else{
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString, -1,
										szStrWk, STRING_MAX_CHAR, NULL, NULL);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szUnit, -1,
										szStrWk2, 10, NULL, NULL);
					_stprintf(pszStringDisp,szStrWk,(unsigned long)dData,szStrWk2);
#else
					_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif
				}
			} else {			  // BIN
				ulData = (unsigned long)dData;
				if(nSelect > 0){		// 2000.2.10 Bugfix
					_stprintf(pszStringDisp,("H%08X"),ulData);
					break;
				}
				for(i=0,j=0,ulBit=0x80000000;ulBit!=0;i++,ulBit>>=1){
					pszStringDisp[i] = '0'+((ulData & ulBit)? 1:0);
					j++;
					if(ppNR->nComma==1 && (j%4)==0 && j!=32)
						pszStringDisp[++i] = ',';
				}
				pszStringDisp[i]=0;
				_tcscat(pszStringDisp,szUnit);
			}
			}
			break;
		/* 2003.07.30 APT03-022 上限値が直値の場合はDOUBLE型なのでケース追加 */
		case NUM_SIZE_DOUBLE:
			{
			IPSSIsNumrData( pnnrSelNum, (void*)&dData );
#ifdef _LINUX
			if(_finite_os9( &dData )==0){
Float_Over2:
				// float over flow
				TCHAR szTemp[2] = { '\0', '\0' };
				_tcscpy(pszStringDisp,szTemp);
				szTemp[0] = '#';
				for( i = 0; i < nInt; i++ ){
					_tcscat( pszStringDisp,szTemp);
				}
				if(nDec > 0){
					szTemp[0] = '.';
					_tcscat(pszStringDisp,szTemp);
					szTemp[0] = '#';
					for( i = 0; i < nDec; i++ ){
						_tcscat( pszStringDisp,szTemp);
					}
				}
#else /*_LINUX*/
			if(_isnan(dData)){
Float_Over2:
				_tcscpy(pszStringDisp,_T(""));
				for( i = 0; i < nInt; i++ ){
					_tcscat( pszStringDisp,TEXT("#"));
				}
				if(nDec > 0){
					_tcscat(pszStringDisp,TEXT("."));
					for( i = 0; i < nDec; i++ ){
						_tcscat( pszStringDisp,TEXT("#"));
					}
				}
#endif /*_LINUX*/
				*dResultVal = 0.0;
				return FALSE;
			}
			if( nSelect == 0 ){
				dDispUpper = pow( (double)10,(int)ppNR->nInt );
			}
			*dRawVal = dData;
#ifdef _LINUX
			dDataDummy = dData;
			dDataDummy = (double)((dDataDummy * dProp) + dOfst);
			if(_finite_os9((double *)&dDataDummy)==0){		// 2000.5.27
				goto Float_Over2;
			}
			if( dDataDummy != 0.0 && 
			    (float)fabs(dDataDummy) < FLT_MIN || (float)fabs(dDataDummy) > FLT_MAX ) {
				goto Float_Over2;
			}
			dData = dDataDummy;
#else /*_LINUX*/
			dData = (float)((double)fData * dProp + dOfst);
			if(_finite(dData)==0){		// 2000.5.27
				goto Float_Over2;
			}
#endif /*_LINUX*/
			if( ppNR->nKetaMask && nSelect == 0 ){
				dDataDummy = dData;
				dDataDummy = dDataDummy / dDispUpper;
				if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
				else dDataDummy = ceil( dDataDummy );
				dDataDummy = dData - dDataDummy * dDispUpper;
				dData = dDataDummy;
			}

			nComma = PNLComma( dData, nComma );
			nInt = PNLInt( dData, nInt );
			if( nComma != -1 && nDec > 0 )
				nInt++;
			if(dData < 0.0){
				nInt++;
			}
			if( nComma != -1 ){		// ,付き
				_stprintf(szString,(" %%%d.%df"),(nInt+nComma+nDec),nDec);
			} else {
				if(nDec>0) nInt++;	// 小数点付き
				if( ppNR->nZeroSuppress == 1 )		// 2000.2.8 Bugfix
					_stprintf(szString,(" %%0%d.%df"),nInt+nDec,nDec);	// 2000.2.12
				else
					_stprintf(szString,(" %%%d.%df"),nInt+nDec,nDec);	// 2000.2.12
			}
#ifdef _LINUX
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (dData < 0.0)? &szString[1]:szString, -1,
									szStrWk, STRING_MAX_CHAR, NULL, NULL);
// T.Sota 2002/1/18 APT20-101 >>
// 12.5 -> 13 
				if( nDec == 0 ){
					dDataDummy = dData / 1.0; 
					if( dDataDummy > 0.0 ) dData = (dDataDummy >= 0.5) ? ceil(dData):floor(dData);
					else if( dDataDummy < 0.0 ) dData = (dDataDummy <= -0.5) ? floor(dData):ceil(dData);
				}
// T.Sota 2002/1/18 APT20-101 <<
				_stprintf(pszStringDisp,szStrWk,dData);
				IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else
				_stprintf(pszStringDisp,(dData < 0.0)? &szString[1]:szString,dData);
#endif
				PNLAddComma(pszStringDisp, nInt, nDec, nComma, dData);
				_tcscat(pszStringDisp,szUnit);
			}
			break;
	}
	*dResultVal = dData;
	return(TRUE);
}

#ifndef _LINUX /* NSではフリッカ無しのため不要 2001.08.16 */
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPARTS_STRUCT_RUN partsData;
	RECT rBounds, rectFrame,rIn;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;

	// 表示したときだけフリッカ
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 1 &&
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
		if(partsData->szLibName[0]){
			IPSSCallUserDllFunc(pHandle,
				(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
				(LPTSTR)partsData->szLibName,0);
		}
		IPSSGenifaGetAgs( pHandle, &agsGS );
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		// 周辺枠内部の矩形を計算
		IPSSDrawBox(pHandle,0,0,&rBounds,&rIn,0,-1,-1,partsData->nOutlineSize,-1,-1,(partsData->nOutline)? partsData->bOutlineCol[2]:-1);

		IPSSDispFlicker(pHandle,agsGS,&rBounds,&rIn, &rectFrame,nType,partsData->wFlickerIndex); // フリッカタイプ
		partsData->nBlink = (wParam==IPPI_REFRESH_FLICKER_ON)? 1:0;
	}

	return TRUE;
}
#endif
/*
	DB tableの表示関数
*/
static void DrawFuncIcon(void *pHandle, HWND hWnd, HDC hDC, AGSWINDOW_SYS *agsGS, 
				  RECT rIconBox, int count, int width, int height,
				  short nMainColor, short nULColor, short nLRColor, short nEdgeCol, UINT nID)
{
	PPARTS_STRUCT_RUN pMem;
	RECT rUpDown, rDummy;
	HICON hIcon;

	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );

	rUpDown.top = rIconBox.bottom - height+1; // T.Sota 2001/8/28 スクロールボタンに合わせる

	/* スクロールボタン側を補正したのでアイコンは戻す 2002.03.07 T.Shimizu */
	rUpDown.bottom = rIconBox.bottom;
	rUpDown.left = rIconBox.left + width * (count - 1);
	rUpDown.right = rIconBox.left + width * count;

	if(rIconBox.right <= rUpDown.left) return;

	/* APT20-510 描画範囲を超えた場合は表示しない 2002.03.22 T.Shimizu */
	if(rIconBox.right+1 < rUpDown.right) return;

	if(rIconBox.right < rUpDown.right) rUpDown.right = rIconBox.right;
	if(rIconBox.top > rUpDown.top) rUpDown.top = rIconBox.top;

	IPSSDrawBox(pHandle,hWnd, agsGS, &rUpDown,
				&rDummy, IPSS_RECT1, nMainColor,
				-1, 1, nULColor, nLRColor, nEdgeCol);

	if(rDummy.right <= rDummy.left) return;


#ifdef _LINUX /* OS-9ではVECファイルでアイコン */
{
	TCHAR	szIconFile[32];
	char	cFileName[32];
	rect	rClip;
	RECT*	gr = malloc(sizeof(RECT));
	//RECT*   gr1 = &gr;
	BOOL bCurProject = FALSE;

	// 00.11.1 K.Konomi 1dot?A?N???b?v?G???A???L??????????
	SetRect( gr, rDummy.left, rDummy.top, rDummy.right, rDummy.bottom );

	switch(nID){
	case ICON_DBLK_LOAD:
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetDBlkIconFile(pHandle,ICON_DBLK_LOAD) == NULL){
			_stprintf( szIconFile, ("%s/dblk01.vec"), MAKE_ICON_PATH ); // [NSV3 Porting]
		}else{
			_tcscpy(szIconFile,IPSSGetDBlkIconFile(pHandle,ICON_DBLK_LOAD));
			bCurProject = TRUE;
		}
		break;
	case ICON_DBLK_SAVE:
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetDBlkIconFile(pHandle,ICON_DBLK_SAVE) == NULL){
			_stprintf( szIconFile, ("%s/dblk02.vec"), MAKE_ICON_PATH ); // [NSV3 Porting]
		}else{
			_tcscpy(szIconFile,IPSSGetDBlkIconFile(pHandle,ICON_DBLK_SAVE));
			bCurProject = TRUE;
		}
		break;
	case ICON_DBLK_WRITE:
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetDBlkIconFile(pHandle,ICON_DBLK_WRITE) == NULL){
			_stprintf( szIconFile, ("%s/dblk03.vec"), MAKE_ICON_PATH ); // [NSV3 Porting]
		}else{
			_tcscpy(szIconFile,IPSSGetDBlkIconFile(pHandle,ICON_DBLK_WRITE));
			bCurProject = TRUE;
		}
		break;
	case ICON_DBLK_READ:
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetDBlkIconFile(pHandle,ICON_DBLK_READ) == NULL){
			_stprintf( szIconFile, ("%s/dblk04.vec"), MAKE_ICON_PATH ); // [NSV3 Porting]
		}else{
			_tcscpy(szIconFile,IPSSGetDBlkIconFile(pHandle,ICON_DBLK_READ));
			bCurProject = TRUE;
		}
		break;
	case ICON_DBLK_ADD:
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetDBlkIconFile(pHandle,ICON_DBLK_ADD) == NULL){
			_stprintf( szIconFile, ("%s/dblk05.vec"), MAKE_ICON_PATH ); // [NSV3 Porting]
		}else{
			_tcscpy(szIconFile,IPSSGetDBlkIconFile(pHandle,ICON_DBLK_ADD));
			bCurProject = TRUE;
		}
		break;
	case ICON_DBLK_DEL:
		/* NSV6:ユーザ指定アイコン対応 */
		if(IPSSGetDBlkIconFile(pHandle,ICON_DBLK_DEL) == NULL){
			_stprintf( szIconFile, ("%s/dblk06.vec"), MAKE_ICON_PATH ); // [NSV3 Porting]
		}else{
			_tcscpy(szIconFile,IPSSGetDBlkIconFile(pHandle,ICON_DBLK_DEL));
			bCurProject = TRUE;
		}
		break;
	}

	if( bCurProject ){	/* bCurProjectがONの時はユーザ指定のアイコンを表示する */
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szIconFile, -1,
							cFileName, sizeof(cFileName), NULL, NULL);
		_stprintf(szIconFile,("%s"), FromPathCheck( cFileName, -1 ) );
		
	}
	IPSSDispImageFile( pHandle, agsGS, szIconFile, gr, 0, 0, 0 );
	free(gr);
}
#else /*_LINUX*/
#endif /*_LINUX*/
}

void DBT_GetButtonRect(void *pHandle, RECT& R, RECT& RBar, int nKind )
{
	PPARTS_STRUCT_RUN pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);

	rect r, rBar;

	rBar.Xmin = (short)RBar.left;
	rBar.Ymin = (short)RBar.top;
	rBar.Xmax = (short)RBar.right;
	rBar.Ymax = (short)RBar.bottom;

	//縦サイズを計算
/* APT20-509 ボタンの縦サイズ取得変数変更 2002.03.22 T.Shimizu */
	WORD wHeight = pMem->nButtonHeight;

/* APT20CB-071 ボタンの縦サイズチェック変数変更 2002.04.09 T.Shimizu */
	if( pMem->nOneLineScroll && pMem->nMultiLineScroll ) {
		if((WORD)(rBar.Ymax - rBar.Ymin + 1) < pMem->nButtonHeight * 4)
			wHeight = (rBar.Ymax - rBar.Ymin + 1) / 4;
	} else if(pMem->nOneLineScroll || pMem->nMultiLineScroll) {
		if((WORD)(rBar.Ymax - rBar.Ymin + 1) < pMem->nButtonHeight * 2)
			wHeight = (rBar.Ymax - rBar.Ymin + 1) / 2;
	}

	/* ビルダと同じ表示になるようにサイズ調整 2002.03.07 T.Shimizu */
	switch(nKind) {
	case DOUBLEUPARROW:
		if(pMem->nOneLineScroll) {
			set_rect(&r, rBar.Xmin, rBar.Ymin + wHeight, rBar.Xmax, rBar.Ymin + wHeight * 2);
			break;
		}
		//Control through
	case UPARROW:
		set_rect(&r, rBar.Xmin, rBar.Ymin, rBar.Xmax, rBar.Ymin + wHeight);
		break;
	case DOUBLEDOWNARROW:
		if(pMem->nOneLineScroll) {
			set_rect(&r, rBar.Xmin, rBar.Ymax - wHeight * 2, rBar.Xmax, rBar.Ymax - wHeight);
			break;
		}
		//Control through
	case DOWNARROW:
		set_rect(&r, rBar.Xmin, rBar.Ymax - wHeight, rBar.Xmax, rBar.Ymax);
		break;
	}
	R.left = r.Xmin;
	R.top = r.Ymin;
	R.right = r.Xmax;
	R.bottom = r.Ymax;

}
void DBT_GetHButtonRect(void *pHandle, RECT& R, RECT& RBar, int nKind )
{
	PPARTS_STRUCT_RUN pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);

	rect r, rBar;

	rBar.Xmin = (short)RBar.left;
	rBar.Ymin = (short)RBar.top;
	rBar.Xmax = (short)RBar.right;
	rBar.Ymax = (short)RBar.bottom;

	//縦サイズを計算
	WORD wWidth = pMem->nBarWidth2;
	if( pMem->nOneLineScroll2 && pMem->nMultiLineScroll2 ) {
		if((WORD)(rBar.Xmax - rBar.Xmin + 1) < pMem->nBarWidth2 * 4)
			wWidth = (rBar.Xmax - rBar.Xmin + 1) / 4;
	} else if(pMem->nOneLineScroll || pMem->nMultiLineScroll) {
		if((WORD)(rBar.Xmax - rBar.Xmin + 1) < pMem->nBarWidth2 * 2)
			wWidth = (rBar.Xmax - rBar.Xmin + 1) / 2;
	}

	/* ビルダと同じ表示になるようにサイズ調整 2002.03.07 T.Shimizu */
	switch(nKind) {
	case DOUBLEUPARROW:
		if(pMem->nOneLineScroll2) {
			set_rect(&r, rBar.Xmin + wWidth, rBar.Ymin, rBar.Xmin + wWidth * 2, rBar.Ymax);
			break;
		}
		//Control through
	case UPARROW:
		set_rect(&r, rBar.Xmin, rBar.Ymin, rBar.Xmin + wWidth, rBar.Ymax);
		break;
	case DOUBLEDOWNARROW:
		if(pMem->nOneLineScroll2) {
			set_rect(&r, rBar.Xmax - wWidth * 2, rBar.Ymin, rBar.Xmax - wWidth, rBar.Ymax);
			break;
		}
		//Control through
	case DOWNARROW:
		set_rect(&r, rBar.Xmax - wWidth, rBar.Ymin, rBar.Xmax, rBar.Ymax);
		break;
	}
	R.left = r.Xmin;
	R.top = r.Ymin;
	R.right = r.Xmax;
	R.bottom = r.Ymax;

}
//スクロールバー中のボタン描画(Ver1より流用)
static void DrawArrowBox(AGSWINDOW_SYS *agsGS, RECT *rBox, BYTE isUp)
{
	rect box;
	point	xyPoints[8];						// 矢印頂点座標
	poly	xyArrow;							// 矢印描画データ

	box.Xmin = (short)rBox->left;
	box.Ymin = (short)rBox->top;
	box.Xmax = (short)rBox->right;
	box.Ymax = (short)rBox->bottom;

	WORD wHeight = box.Ymax - box.Ymin;	//矩形の高さ
	WORD wWidth = box.Xmax - box.Xmin;	//矩形の幅

	// 矢印の座標設定
	xyArrow.num_pts	= 4;								// 矢印の頂点数
	xyArrow.pts		= xyPoints;							// 縁の頂点数
	switch(isUp){
		case UPARROW:
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 3-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymax - wHeight / 3-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymax - wHeight / 3-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 3-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case DOWNARROW:
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymax - wHeight / 3-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymin + wHeight / 3-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymin + wHeight / 3-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymax - wHeight / 3-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case DOUBLEUPARROW:
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 4-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymin + wHeight / 2-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymin + wHeight / 2-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 4-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 2-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymax - wHeight / 4-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymax - wHeight / 4-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 2-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case DOUBLEDOWNARROW:
			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymax - wHeight / 4-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymin + wHeight / 2-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymin + wHeight / 2-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymax - wHeight / 4-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			xyPoints[0].X = box.Xmin + wWidth / 2;
			xyPoints[0].Y = box.Ymin + wHeight / 2-1;
			xyPoints[1].X = box.Xmin + wWidth / 4;
			xyPoints[1].Y = box.Ymin + wHeight / 4-1;
			xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
			xyPoints[2].Y = box.Ymin + wHeight / 4-1;
			xyPoints[3].X = box.Xmin + wWidth / 2;
			xyPoints[3].Y = box.Ymin + wHeight / 2-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
	}
	return;
}
//スクロールバー中のボタン描画(Ver1より流用)
static void DrawHArrowBox(AGSWINDOW_SYS *agsGS, RECT *rBox, BYTE isUp)
{
	rect box;
	point	xyPoints[8];						// 矢印頂点座標
	poly	xyArrow;							// 矢印描画データ

	box.Xmin = (short)rBox->left;
	box.Ymin = (short)rBox->top;
	box.Xmax = (short)rBox->right;
	box.Ymax = (short)rBox->bottom;

	WORD wHeight = box.Ymax - box.Ymin;	//矩形の高さ
	WORD wWidth = box.Xmax - box.Xmin;	//矩形の幅

	// 矢印の座標設定
	xyArrow.num_pts	= 4;								// 矢印の頂点数
	xyArrow.pts		= xyPoints;							// 縁の頂点数
	switch(isUp){
		case UPARROW:
			xyPoints[0].X = box.Xmin + wWidth / 3-1;
			xyPoints[0].Y = box.Ymin + wHeight / 2;
			xyPoints[1].X = box.Xmax - wWidth / 3-1;
			xyPoints[1].Y = box.Ymin + wHeight / 4;
			xyPoints[2].X = box.Xmax - wWidth / 3-1;
			xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
			xyPoints[3].X = box.Xmin + wWidth / 3-1;
			xyPoints[3].Y = box.Ymin + wHeight / 2;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case DOWNARROW:
			xyPoints[0].X = box.Xmax - wWidth / 3-1;
			xyPoints[0].Y = box.Ymin + wHeight / 2;
			xyPoints[1].X = box.Xmin + wWidth / 3-1;
			xyPoints[1].Y = box.Ymin + wHeight / 4;
			xyPoints[2].X = box.Xmin + wWidth / 3-1;
			xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
			xyPoints[3].X = box.Xmax - wWidth / 3-1;
			xyPoints[3].Y = box.Ymin + wHeight / 2;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case DOUBLEUPARROW:
			xyPoints[0].X = box.Xmin + wWidth / 4-1;
			xyPoints[0].Y = box.Ymin + wHeight / 2;
			xyPoints[1].X = box.Xmin + wWidth / 2-1;
			xyPoints[1].Y = box.Ymin + wHeight / 4;
			xyPoints[2].X = box.Xmin + wWidth / 2-1;
			xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
			xyPoints[3].X = box.Xmin + wWidth / 4-1;
			xyPoints[3].Y = box.Ymin + wHeight / 2;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			xyPoints[0].X = box.Xmin + wWidth / 2-1;
			xyPoints[0].Y = box.Ymin + wHeight / 2;
			xyPoints[1].X = box.Xmax - wWidth / 4-1;
			xyPoints[1].Y = box.Ymin + wHeight / 4;
			xyPoints[2].X = box.Xmax - wWidth / 4-1;
			xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
			xyPoints[3].X = box.Xmin + wWidth / 2-1;
			xyPoints[3].Y = box.Ymin + wHeight / 2;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case DOUBLEDOWNARROW:
			xyPoints[0].X = box.Xmax - wWidth / 4-1;
			xyPoints[0].Y = box.Ymin + wHeight / 2;
			xyPoints[1].X = box.Xmin + wWidth / 2-1;
			xyPoints[1].Y = box.Ymin + wHeight / 4;
			xyPoints[2].X = box.Xmin + wWidth / 2-1;
			xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
			xyPoints[3].X = box.Xmax - wWidth / 4-1;
			xyPoints[3].Y = box.Ymin + wHeight / 2;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			xyPoints[0].X = box.Xmin + wWidth / 2-1;
			xyPoints[0].Y = box.Ymin + wHeight / 2;
			xyPoints[1].X = box.Xmin + wWidth / 4-1;
			xyPoints[1].Y = box.Ymin + wHeight / 4;
			xyPoints[2].X = box.Xmin + wWidth / 4-1;
			xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
			xyPoints[3].X = box.Xmin + wWidth / 2-1;
			xyPoints[3].Y = box.Ymin + wHeight / 2;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
	}
	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawLabelの説明\n
*   データブロックテーブル部品のラベル描画を行なう\n
*
* @param HWND			hwnd	
*						I:ウインドウハンドル
* @param AGSWINDOW_SYS*			pAgsSys		
*						I:GENIFAハンドル
* @param PPARTS_STRUCT_RUN			*partsData		
*						I:部品情報構造体
* @param RECT*			rInside	
*						I:内側矩形
* @param TCHAR*			szText	
*						I:描画文字列
* @param int			align	
*						I:高さ
* @param int			offset	
*						I:幅
				
* @return	BOOL	TRUEのみ
* @see DBT_IPPIOnRefresh()
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* 
*/
static void DrawLabel(void* pHandle,
			  HWND hwnd,
			  AGSWINDOW_SYS *pAgsSys,
			  PPARTS_STRUCT_RUN partsData,
			  RECT* rInside,			//内側矩形
			  TCHAR *szText,
			  int align,
			  int offset)
{
	IPSS_CAPTION ipssCaption;
	short nCurLang;

	/* NSV2 入力中はそのフィールドのみ描画する　2002.03.18 T.Shimizu */
	if( (partsData->nInputOn==1) && IPSSIsPartsChanged(pHandle) ){
		return;
	}

	nCurLang = IPSSGetCurrentLanguage(pHandle);

	memcpy( &ipssCaption, &partsData->pCaption[nCurLang], sizeof( IPSS_CAPTION ) );

	ipssCaption.nCaptionAttrH = align;
	ipssCaption.nCaptionOfstH = offset;

	// todo 1.
	IPSSDrawCaptionEx(
			pHandle,
			hwnd,			// ウィンドウハンドル
			pAgsSys,		// GENIFA描画ハンドル
			rInside,		// 描画矩形
			&ipssCaption,	// 文字属性
			szText,			// 文字列
			&partsData->nFontNum[nCurLang],
			partsData->nBackCol5);
}
//////////////////////////////////////////////////////////////////////////////
/**
* DrawFieldの説明\n
*   データブロックテーブル部品のフィールド描画を行なう\n
*
* @param void*			pHandle	
*						I:ウインドウハンドル
* @param AGSWINDOW_SYS*			pAgsSys		
*						I:GENIFAハンドル
* @param PPARTS_STRUCT_RUN			*partsData		
*						I:部品情報構造体
* @param HWND			hwnd	
*						I:ウインドウハンドル
* @param RECT*			rInside	
*						I:内側矩形
* @param TCHAR*			szText	
*						I:描画文字列
* @param int			x	
*						I:高さ
* @param int			y
*						I:幅
* @param int			nRow
*						I:行
* @param int			wParam
*						I:
* @param IPSS_CAPTION*	pCaption
*						I:フォント情報
*
* @return	BOOL	TRUEのみ
* @see DBT_IPPIOnRefresh()
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* 
*/

static void DrawField(void* pHandle,
				AGSWINDOW_SYS *agsGS,
				PPARTS_STRUCT_RUN partsData,
				HWND hWnd,
				RECT* rInside,			//内側矩形
				int x,
				int y,
				int nRow,
				WORD wParam,
				IPSS_CAPTION *pCaption)
{
	short nCurLang,nLangSize;
	_TCHAR szString[(STRING_MAX_CHAR+1)*2];
	char *pBuf;
	long lOff;
	RECT rInput,rDummy;
	// todo 2.
	TCHAR szSampleString[10] = { 0x20 };

	
	pBuf = (char *)partsData->pFile->pRecordBuf;
	if(pBuf == NULL) return;
	if(y-1 >= partsData->pFile->lRecordCnt) return;
	lOff = partsData->pFile->lRecordLen*(y-1);
	nCurLang = IPSSGetCurrentLanguage(pHandle);
	nLangSize = IPSSGetLanguageNum(pHandle);

	if(x == 0 && partsData->n3D){		/* label */
		memcpy(szString,&pBuf[lOff],(DBLOCK_MAX_LABEL_LEN+1)*sizeof(WCHAR));
		// todo 1.
		IPSSDrawCaptionEx(
				pHandle,
				hWnd,			// ウィンドウハンドル
				agsGS,			// GENIFA描画ハンドル
				rInside,		// 描画矩形
				pCaption,		// 文字属性
				szString,		// 文字列
				&partsData->nFontNum[nCurLang],
				partsData->nBackCol5 );
		return;
	}
	if(!partsData->pField) return;

	PDBLK_NUM pNum = NULL;				//0:数値
	PDBLK_STR pStr = NULL;				//1:文字列
	DBLK_STR StrBuf;					//1:文字列
	PDBLK_ONOFF pOnoff = NULL;			//2:ON/OFF
	long lData;
	double dData;
	void *pData;
	PPANEL_CAPTION1 pCap1;
	WORD wCursorPos;
	NUM_NUM_RUN numr;
	int nRet;
	double dResultVal;
	double dRawVal;
	BOOL bInput;
	BOOL bOnCaption = FALSE;

	x--;
	y--;
	if(x < 0){		/* label */
		pStr = &StrBuf;
		memset(&StrBuf,0,sizeof(StrBuf));
		StrBuf.wLen = DBLOCK_MAX_LABEL_LEN;
		StrBuf.nUnicode = 1;
		pData = (void*)malloc((pStr->wLen+1)*sizeof(WCHAR));
		if(pData == NULL) return;
		memcpy(pData,&pBuf[y*partsData->pFile->lRecordLen],(pStr->wLen+1)*sizeof(WCHAR));
	} else {
		switch(partsData->pField[x].nFieldType){
		case DBLOCK_FIELD_NUM:
			pNum = partsData->pField[x].dataField.pNum;
			if(pNum->nDataType == NUM_SEL_REAL)	/* real */
				memcpy(&dData,&pBuf[y*partsData->pFile->lRecordLen+partsData->pRun[x].lOffset],sizeof(double));
			else
				memcpy(&lData,&pBuf[y*partsData->pFile->lRecordLen+partsData->pRun[x].lOffset],sizeof(long));
#ifdef CPU_BIGEND
			switch(pNum->nDataType){		/* for 2Byte Data */
				case NUM_SEL_INT:			/* INT */
				case NUM_SEL_UINT:			/* UINT */
				case NUM_SEL_BCD2:			/* BCD(16bit) */
				case NUM_SEL_BCD1S:			/* BCD1(16bit) */
				case NUM_SEL_BCD2S:			/* BCD2(16bit) */
					lData <<= 16;
			}
#endif /*CPU_BIGEND*/
			break;
		case DBLOCK_FIELD_STR:
			pStr = partsData->pField[x].dataField.pStr;
			pData = (void*)malloc((pStr->wLen+1)*sizeof(WCHAR));
			if(pData == NULL) return;
			memcpy(pData,&pBuf[y*partsData->pFile->lRecordLen+partsData->pRun[x].lOffset],
							(pStr->wLen+1)*sizeof(WCHAR));
			break;
		case DBLOCK_FIELDONOFF:
			pOnoff = partsData->pField[x].dataField.pOnoff;
			lData = 0;
			memcpy(&lData,&pBuf[y*partsData->pFile->lRecordLen+partsData->pRun[x].lOffset],sizeof(char));
			break;
		}
	}
	if(pOnoff){
		if(pOnoff->bCapChange){
			if(lData){
				pCap1 = pOnoff->pCaptionOn;
				bOnCaption = TRUE;
			} else
				pCap1 = pOnoff->pCaption;
			pCaption->nCaptionAttrH = pCap1[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
			pCaption->nCaptionOfstH = pCap1[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
			pCaption->nCaptionAttrV = pCap1[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
			pCaption->nCaptionOfstV = pCap1[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
			memcpy(&pCaption->font,&pCap1[ nCurLang ].font,sizeof(PANEL_FONT));		//  フォント情報 
			if(pCap1[nCurLang].nStrlen > 0)
				_tcscpy(szString,pCap1[nCurLang].pszCaption);
			else
				szString[0] = 0;
		} else {
#ifdef _LINUX
			if (lData) szString[0] = '1';
			else	   szString[0] = '0';
			szString[1] = '\0';
#else /*_LINUX*/
			_tcscpy(szString,(lData)? _T("1"):_T("0"));
#endif /*_LINUX*/
		}
	}
	bInput = FALSE;
	if(partsData->n3D){
		if(x == partsData->lInpX-1+(nRow-1)*partsData->nFieldLf && nRow == partsData->lInpY) bInput = TRUE;
	} else {
		if(x == partsData->lInpX-1 && nRow == partsData->lInpY) bInput = TRUE;
	}

	/* NSV2 入力中はそのフィールドのみ描画する　2002.03.18 T.Shimizu */
	if( IPSSIsInputMode(pHandle) ){
		if( !bInput && (partsData->nInputOn==1) && IPSSIsPartsChanged(pHandle) ){
			return;
		}
	}

	if((pNum || pStr) && (nRet=IPSSIsInputMode(pHandle)) && bInput){
		IPSSGetInputData(pHandle,szString,&wCursorPos);
		/* テンポラリ入力は数値の場合のみとする 2001.10.09 T.Shimizu */
int WINAPI IPSSGetInputMode(void *);
		if( (nRet == 2) && pNum &&
			//その他入力かポップアップか
			(pNum->nInpType < 2)
		){
				// 拡張入力中
#ifdef _LINUX
			/* 2001/08/29 数値キーパッドのテンポラリ入力機能追加) */
			IPSS_CAPTION CaptionTemp;	// 文字属性
			CaptionTemp.nCaptionAttrH = pCaption->nCaptionAttrH;	//  銘板の位置 横 
			CaptionTemp.nCaptionOfstH = pCaption->nCaptionOfstH;	//  銘板の位置 横オフセット 
			CaptionTemp.nCaptionAttrV = pCaption->nCaptionAttrV;	//  銘板の位置 縦 
			CaptionTemp.nCaptionOfstV = pCaption->nCaptionOfstV;	//  銘板の位置 縦オフセット 
			memcpy( &CaptionTemp.font, &pCaption->font, sizeof( PANEL_FONT ) );	//  フォント情報 
			/* APT20-078 入力するまではキーボード側の描画を行わない 2002.02.01 T.Shimizu(S) */
			if ( partsData->nStartInput ){
			  if ( szString[0] != 0x0000 ){
			    partsData->nStartInput=0;
				IPSSTempKeyInputString(pHandle, &CaptionTemp, szString);	/*pNewに部品ハンドルを取得*/
			  }
			} else {
				IPSSTempKeyInputString(pHandle, &CaptionTemp, szString);	/*pNewに部品ハンドルを取得*/
			}
			/* APT20-078 入力するまではキーボード側の描画を行わない 2002.02.01 T.Shimizu(E) */
			/* 元の値を表示させる */
			DBT_GetNumRunData(pNum,&numr,partsData,lData,dData);
			if( !NumStringFromNumber(pHandle, 0, szString, &numr,&dRawVal,&dResultVal,x) ){
				/* エラーのときは、クリアー */
				memset( szString, 0, sizeof(TCHAR)*(STRING_MAX_CHAR+1)*2);
			}
#else /* _LINUX */
			pCaption->font.bFontColor = BLACK;
#endif
		} else {
			pCaption->nCaptionAttrH = 1;	//  銘板の位置 横 
			pCaption->nCaptionAttrV = 0;	//  銘板の位置 縦 
			pCaption->font.bFontColor = BLACK;
		}
		if(pStr && pData){
			free(pData);
			pData = NULL;
		}
		goto DrawStart;
	}
	if(pNum){
		//	フォーマットに従い文字列作成 (単位変換も実行)
		DBT_GetNumRunData(pNum,&numr,partsData,lData,dData);
		nRet = NumStringFromNumber(pHandle, 0, szString, &numr,&dRawVal,&dResultVal,x);
	}
	if(pStr){
		if(pData){
#ifdef _UNICODE
			_tcscpy(szString,(_TCHAR*)pData);
#else
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData,-1, szString, STRING_MAX_CHAR+1, NULL, NULL);
#endif
			free(pData);
			pData = NULL;
		}
	}
DrawStart:
	// 入力中か？
	if((pNum || pStr) && IPSSIsInputMode(pHandle) && bInput){
#ifdef _LINUX
		/* テンポラリー入力のときは、入力枠を表示しない */
		/* テンポラリ入力は数値の場合のみとする 2001.10.09 T.Shimizu */
/* V200-96: その他入力の時はテンポラリ入力の処理をしない  2002.01.17 木村　(S) */
//入力モードの判定
//　　　　　　　　　pDat->nLargePad：pDat->nOpenPopup：(PANEL_USER_DLL*)pHandle)->ppdData->nInputMode
//標準テンキー　　　０：０：０
//大きいテンキー　　１：０：０
//ポップアップ　　　０：１：０
//その他入力　　　　０：０：１
int WINAPI IPSSGetInputMode(void *);
		if( (IPSSIsInputMode(pHandle) != 2) || pStr ||
			//その他入力かポップアップか
			( pNum && pNum->nInpType >= 2 )
		){
/* V200-96: その他入力の時はテンポラリ入力の処理をしない  2002.01.17 木村　(E) */
#endif /* _LINUX */
			// 入力枠を表示
			rect rInp;
			int nHeight = IPSSGetFontHeight( pHandle, pCaption, szString );
			rInp.Xmin = (short)rInside->left;
			rInp.Ymin = (short)(rInside->top+(rInside->bottom-rInside->top)/2 - nHeight/2-1);
		if(rInp.Ymin < 0){ rInp.Ymin = 0; }
		if(rInp.Ymin < rInside->top ){ rInp.Ymin=(short)rInside->top;}	/* APT03-021 はみ出し修正 */
			rInp.Xmax = (short)rInside->right;
			rInp.Ymax = (short)(rInside->top+(rInside->bottom-rInside->top)/2 + nHeight/2+1);
		if(rInp.Ymax > rInside->bottom){ rInp.Ymax = (short)rInside->bottom+1; } /* +1は補正考慮 */
			rInput.left   = rInp.Xmin+1;
			rInput.top = rInp.Ymin;
			rInput.right = rInp.Xmax;
			rInput.bottom = rInp.Ymax;
			IPSSDrawBox(pHandle, hWnd, agsGS, &rInput, &rDummy, IPSS_RECT1, LWHITE,
							LWHITE,
							0, 
							-1,
							-1,
							-1);

			/* NSV2 入力中はそのフィールドのみ描画する　2002.03.18 T.Shimizu */
			partsData->nInputOn|=0x0001;
			memcpy( &partsData->rInput, &rInp, sizeof(rect) );
#ifdef _LINUX
		/* APT20-132 テンポラリ時は白バックに黒枠付き、黒文字で表示する 2002.02.27 T.Shimizu */
		} else if ( (IPSSIsInputMode(pHandle) == 2) && pNum &&
					(pNum->nInpType < 2) ){
			rect rInp;
			int nHeight = IPSSGetFontHeight( pHandle, pCaption, szString );
			rInp.Xmin = (short)rInside->left;
			rInp.Ymin = rInside->top+(rInside->bottom-rInside->top)/2 - nHeight/2-1;
			if(rInp.Ymin < 0) rInp.Ymin = 0;
			rInp.Xmax = (short)rInside->right;
			rInp.Ymax = rInside->top+(rInside->bottom-rInside->top)/2 + nHeight/2+1;
			if(rInp.Ymax > rInside->bottom) rInp.Ymax = (short)rInside->bottom;
			rInput.left = rInp.Xmin+1;
			rInput.top = rInp.Ymin;
			rInput.right = rInp.Xmax;
			rInput.bottom = rInp.Ymax;
			IPSSDrawBox(pHandle, hWnd, agsGS, &rInput, &rDummy, IPSS_RECT1, LWHITE,
							LWHITE,
							0, 
							-1,
							-1,
							BLACK);
							//WHITE);
			pCaption->font.bFontColor = BLACK;

			/* NSV2 入力中はそのフィールドのみ描画する　2002.03.18 T.Shimizu */
			partsData->nInputOn|=0x0001;
			memcpy( &partsData->rInput, &rInp, sizeof(rect) );
		}
#endif
/* XXX */
	} else if(IPSSGetCaptionMode(pHandle)){
	}

	//文字描画
	// todo 1.
	IPSSDrawCaptionEx(pHandle, hWnd, agsGS, rInside,
					pCaption,		// 文字属性
					szString,			// 数値
					&partsData->nFontNum[(bOnCaption)? (nCurLang+nLangSize):nCurLang], partsData->nBackCol5 );

	// NSV5:入力中でテンポラリ入力で無ければカーソルを表示
	if( IPSSIsInputMode(pHandle) && bInput){
		if( (IPSSIsInputMode(pHandle) != 2) || pStr || (pNum && (pNum->nInpType>=2)) ){
			IPSSDrawCursor( pHandle, agsGS, szString, pCaption, rInput, 0 );
		}
	}
}

///////////////////////////////////////////////////////////////////////
/**
 * CalcStringWidthの説明 \n
 * データブロックのフィールドの幅を求める。文字列（12345*） \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 * @param TCHAR*				szText	I:幅を求める文字列(12345*) \n
 * @param IPSS_CAPTION*			pCap	I:フォント情報 \n
 * @param HDC					hDC		I:デバイスコンテキスト \n
 *
 * @return	short : 文字列の幅 \n
 *
 * @todo 1.	2007.07.05 [NSV700] 文字列の幅をライブラリにて求める。既存処理の削除 \n
 * @note				
 */
static short CalcStringWidth( void *pHandle, _TCHAR* szText,IPSS_CAPTION* pCap, HDC hDC )
{
	HFONT hFont			= NULL;
	HFONT hOldFont		= NULL;
	LOGFONT lf			= {0};
	RECT rIndex			= {0};
	UINT	uFormat		= 0;
	IPSS_FONT fTemp		= {0};
#ifdef _LINUX

	rIndex.left = rIndex.top = 0;
	// todo 1.	2007.07.05 文字列の幅の取得
	rIndex.right = IPSSGetStringWidth( pHandle, pCap, szText );
#else /*_LINUX*/
	memcpy( &fTemp,&pCap->font,sizeof(IPSS_FONT));
	lf.lfHeight = IPSSGetFontHeight( pHandle, pCap, szText );
	lf.lfWidth = lf.lfHeight/2;
	lf.lfEscapement     = 0;
	lf.lfOrientation    = 0;
	lf.lfWeight = ((fTemp.wFontStyle & 0x02)>>1) == 1 ? FW_BOLD : FW_NORMAL;
	lf.lfItalic = fTemp.wFontStyle & 0x01;
	lf.lfUnderline = FALSE;
	lf.lfStrikeOut = FALSE;
	lf.lfCharSet = DEFAULT_CHARSET;
	lf.lfOutPrecision   = OUT_DEFAULT_PRECIS;
	lf.lfClipPrecision  = CLIP_DEFAULT_PRECIS;
	lf.lfQuality        = DEFAULT_QUALITY;
	lf.lfPitchAndFamily = DEFAULT_PITCH;
	lstrcpy(lf.lfFaceName, fTemp.szFontName);
	hFont = CreateFontIndirect( &lf );
	hOldFont = (HFONT)SelectObject(hDC, hFont);
	uFormat	= DT_CALCRECT | DT_LEFT | DT_SINGLELINE;

	DrawText( hDC, szText, -1, &rIndex, uFormat );
#ifdef _WIN32_WCE
#else
	DPtoLP( hDC, (LPPOINT)&rIndex,2);
#endif
	DeleteObject(hFont);
	SelectObject(hDC, hOldFont);
#endif /*_LINUX*/

	return (short)(rIndex.right-rIndex.left);
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   データブロックテーブル部品の描画を行なう\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see DBT_IPPIOnRefresh()
*
*/
static BOOL DrawParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	int iRet = 1;
	short nChanged,nChangeFactor;
	PPARTS_STRUCT_RUN partsData;
	RECT rBounds, rectFrame;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	PIPPI_DRAW_PARTS pidpDraw; 
	TCHAR szNum[(STRING_MAX_CHAR+1)*2];
	int i;
#ifdef _LINUX
	BOOL bLocked = FALSE;
#endif
	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */

	memset( szNum, 0, sizeof(TCHAR)*(STRING_MAX_CHAR+1)*2);

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;

	nChanged = partsData->nChanged;			//	変化フラグ
	nChangeFactor = partsData->nChangeFactor;
	//	重なり時の再描画のときは変化フラグはそのまま 
	// 04.08.31 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		partsData->nChanged = 0;				//	変化フラグOFF
		partsData->nChangeFactor &= 2;				//	変化フラグOFF
	}
	
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 1 )
		return TRUE;
	// 部品非表示(0)の時に非表示
	// NSV5:B接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 ){
		TRACE1(("DBT : No DrawParts 1\n"));
		// 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && nChanged != 0 )	//	変更箇所描画
		{
			//	背景画を描画
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			/// todo . 2009/11/06 Lock/Unlock追加
			rect						rLock		= { 0 };	
			///	背景描画で一旦部品の矩形部分を塗りつぶす
			IPSSGenifaGetAgs( pHandle, &agsGS );
			IPSSDispClip( pHandle, agsGS, &rectFrame );		// 部品領域でクリップをかける
			IPSSRect2GenRect( &( ( IPPI_DRAW_PARTS* )lParam )->r, &rLock );
			GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin );
			
			IPSSDispBack( pHandle, &rBounds, &rectFrame);
	
			/// todo . 2009/11/06 補正はしない！！！
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
			//	重なっている部分を再描画
			partsData->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			partsData->nOverlap = 0;

			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		// 次回は全体描画にする 2002.09.24 T.Shimizu
		partsData->nNotDisped = 1;
		return TRUE;							//	非表示
	}
	PDBLK_NUM pNum = NULL;				//0:数値
	PDBLK_STR pStr = NULL;				//1:文字列
	PDBLK_ONOFF pOnoff = NULL;			//2:ON/OFF
	if(partsData->pField){
		for(i=0;i<partsData->pFile->item.nFieldSize;i++){
			switch(partsData->pField[i].nFieldType){
			case DBLOCK_FIELD_NUM:
				if( IPSSIsNumrValid(&partsData->pnumrUnit[i]) == 0 ){
					partsData->nNotDisped = 1;
					TRACE1(("DBT : No DrawParts Num\n"));
					return TRUE;	//  単位データ用 が無効のとき
				}
				break;
			case DBLOCK_FIELD_STR:
				break;
			case DBLOCK_FIELDONOFF:
				break;
			}
		}
	} else {
		TRACE1(("DBT : No DrawParts NO_FILED\n"));
		return TRUE;
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし

	IPSSGenifaGetAgs( pHandle, &agsGS );

	partsData->nDisp = 1;				//	表示中
	// 	ユーザ部品描画
	if(partsData->szLibName[0]){
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSDispClip(pHandle,agsGS,&rectFrame);
		}
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)partsData->szLibName,IPPI_REFRESH_DRAW);
		if(iRet != 1) return TRUE;
	}

	// デフォルトの処理
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	//	描画実行
	PPANEL_CAPTION2 pCap2;
	RECT *r;
	RECT rInside;			// 内接の矩形
	RECT rDummy,rDummy2;
	HWND hWnd;
	short nType;			// 描画タイプ 
	short nMainColor;		// メインカラー (-1:描画なし)
	short nSubColor;		// サブカラー (-1:描画なし)
	short nFrameSize;		// 枠の幅 
	short nUpperLeftColor;	// 左上描画色 (-1:描画なし)
	short nLowerRightColor;	// 右下描画色 (-1:描画なし)
	short nEdgeColor;		// 縁描画色 (-1:描画なし)
	IPSS_CAPTION Caption,Captionw;	// 文字属性
	int nCurLang;
	WORD wData;				// ＳＭＥＭデータ
	short nBarFlag=1;		// スクロールバーチェック 2002.04.11

	hWnd = ((PIPPI_DRAW_PARTS)lParam)->hWnd;
	r = &((PIPPI_DRAW_PARTS)lParam)->r;

	// 文字属性
	pCap2 = partsData->pCaption;
	nCurLang = IPSSGetCurrentLanguage(pHandle);
	Caption.nCaptionAttrH = pCap2[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
	Caption.nCaptionOfstH = pCap2[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
	Caption.nCaptionAttrV = pCap2[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
	Caption.nCaptionOfstV = pCap2[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
	memcpy( &Caption.font, &pCap2[ nCurLang ].font, sizeof( PANEL_FONT ) );	//  フォント情報 

	nType = IPSS_RECT1;							// 矩形 
	nFrameSize = partsData->nOutlineSize;			// 枠の幅 
	nSubColor = -1;								// サブカラー (-1:描画なし)
	nUpperLeftColor =  partsData->bOutlineCol[0];	//  0:左と上 1:右と下 
	nLowerRightColor =  partsData->bOutlineCol[1];	//  0:左と上 1:右と下 

	// 文字色間接指定
	if( partsData->bIndirectFCol){
		if (IPSSIsNumrSet(&partsData->numrCol)){
			IPSSIsNumrData(&partsData->numrCol,&wData);
			Caption.font.bFontColor = (unsigned char)wData;
		}
	}
	// メインカラー
	if( partsData->bBackCol == 1 ) {		// 背景有り
		nMainColor=partsData->nBackCol5;
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			// 2000.2.7 Bugfix
			//	描画領域をクリップ
			IPSSDispClip(pHandle,agsGS,&rectFrame);
		}
	} else {
		nMainColor=-1;
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			IPSSDispClip(pHandle,agsGS,&rectFrame);
			IPSSDispBack( pHandle, &rBounds, &rectFrame);	// 背景を描く
			//	重なっている部分を再描画
			/// todo . 2009/11/06 補正はしない！！！
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
			partsData->nOverlap = 2;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			partsData->nOverlap = 0;
		}
	}
	if( partsData->nOutline )
		nEdgeColor =  partsData->bOutlineCol[2];			//  枠の縁取り色
	else
		nEdgeColor =  -1;
	int nIconFlag,width,height,nMaxField,x,y,nOffset,nIconCleared;
	nIconFlag = partsData->nIconLdCsv || partsData->nIconSvCsv || partsData->nIconWr || partsData->nIconRd ||
					partsData->nIconAddRec || partsData->nIconDelRec;

	nIconCleared = TRUE;

	/* NSV2 入力中はそのフィールドのみ描画する　2002.03.18 T.Shimizu */
	if( IPSSIsInputMode(pHandle)==0 ){
		partsData->nInputOn=0;
	}
	
	if ( wParam == IPPI_REFRESH_CHANGED
		&& partsData->wFlickerIndex == 0
		&& nChangeFactor == 0
		&& partsData->nNotDisped == 0
		&& IPSSGetDrawStatus(pHandle) != DRAWSTATUS_PREFERENCEDRAW_2ND ){//先描きの2回目描画のときは、全描画と同じにする。
		// 枠内のみ表示
		partsData->nNotDisped = 0;
		IPSSDrawBox(pHandle, hWnd, NULL, r, &rInside, nType, nMainColor,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
		rect r0;
		/* APT20-285 内側のみ再描画時の範囲を修正（データログと合わせる） 2002.02.06 T.Shimizu */
		set_rect(&r0,(short)(rInside.left+1),(short)(rInside.top+1),(short)(rInside.right),(short)(rInside.bottom+1));

		/* APT20CB-69 縦スクロールボタンの高さが低い時はアイコン描画を行う 2002.04.11 T.Shimizu */
		if( partsData->nDispScroll && partsData->nButtonHeight2 > partsData->nButtonHeight ){
			if( partsData->nOneLineScroll && partsData->nMultiLineScroll ){
				if( partsData->nButtonHeight2 > partsData->nButtonHeight*2 ){
					nBarFlag = 0;
				}
			} else if( partsData->nOneLineScroll || partsData->nMultiLineScroll ){
				nBarFlag = 0;
			}
		}
		if( (partsData->nDispScroll2 || nIconFlag ) && nBarFlag ){
			if(r0.Ymin < r0.Ymax-partsData->nButtonHeight2){		// ICON areaは消さない
				r0.Ymax -= partsData->nButtonHeight2;
				nIconCleared = FALSE;
			}
		}

		/* NSV2 入力中はそのフィールドのみ描画する　2002.03.18 T.Shimizu */
		if( partsData->nInputOn==1 && IPSSIsPartsChanged(pHandle) ){
			clip_rect( agsGS, &partsData->rInput );
			memcpy( &r0, &partsData->rInput, sizeof(rect) );
		}

#ifdef _LINUX /* オフスクリーン処理をする */
		GsLockDctx( agsGS, 1, r0.Xmin, r0.Ymin, r0.Xmax-r0.Xmin, r0.Ymax-r0.Ymin );
		bLocked = TRUE;
#endif
		/* V50DB-5436 描画不要範囲なのに枠内のみ描画の時に部品表面に矩形を書いてしまう */
		/*            draw_rectからIPSSDrawBox関数にして不要な描画をしないようにする */
		SetRect( &rDummy, r0.Xmin,r0.Ymin,r0.Xmax,r0.Ymax );
		IPSSDrawBox(pHandle, hWnd,agsGS, &rDummy, &rDummy2,
					IPSS_RECT1, nMainColor, -1,	0, -1, -1, -1 );
	} else {
		/* NSV2 入力中はそのフィールドのみ描画する　2002.03.18 T.Shimizu */
		if( partsData->nInputOn==1 && IPSSIsPartsChanged(pHandle) ){
			clip_rect( agsGS, &partsData->rInput );
#ifdef _LINUX /* オフスクリーン処理をする */
			GsLockDctx( agsGS, 1, partsData->rInput.Xmin, partsData->rInput.Ymin,
						partsData->rInput.Xmax-partsData->rInput.Xmin,
						partsData->rInput.Ymax-partsData->rInput.Ymin );
			bLocked = TRUE;
#endif
		} else {
#ifdef _LINUX /* オフスクリーン処理をする */
			GsLockDctx( agsGS, 1, r->left, r->top, r->right-r->left, r->bottom-r->top );
			bLocked = TRUE;
#endif
		}

		partsData->nNotDisped = 0;
		// 背景描画
		IPSSDrawBox(pHandle, hWnd, agsGS, r, &rInside, nType, nMainColor,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
	}

	/* APT20-455 縁線がフィールドやアイコンが消されるので１ドット内側へ寄せる 2002.03.14 T.Shimizu */
	rInside.top+=1;
	rInside.left+=1;

	RECT saveInside = rInside;
	RECT rIn,rField,rUpDown;

// 2001-07-23	Start	H,Ishii
// NS-Designer V2.00対応
// フォント色退避用変数追加
	BYTE bColw;
// 2001-07-23	End

	/* APT20-547 非表示フィールドスクロール対応 2002.03.28 T.Shimizu */
	short	nDispCnt;	/* フィールド表示数             */
	long	lTopXwk=-1;	/* 表示したフィールドの先頭番号 */

	nIconFlag = partsData->nIconLdCsv || partsData->nIconSvCsv || partsData->nIconWr || partsData->nIconRd ||
					partsData->nIconAddRec || partsData->nIconDelRec;
	nOffset = (partsData->n3D)? 1:2;
	if(!partsData->n3D){
		/* index no.の横幅を計算する*/
#ifdef _LINUX
		TCHAR	szWk[16];
		MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , "12345*", -1, (WCHAR *)szWk, 16 );
		partsData->nIndexWidth = CalcStringWidth(pHandle,szWk,&Caption,0)+4;
#else
		HDC hdc = GetDC( ((IPPI_DRAW_PARTS*)lParam)->hWnd );
		partsData->nIndexWidth = CalcStringWidth(pHandle,_T("12345*"),&Caption,hdc)+4;
		ReleaseDC(((IPPI_DRAW_PARTS*)lParam)->hWnd ,hdc);
#endif
	}
	while(1){
		rIn = rInside;
		width = rIn.right - rIn.left - (partsData->nDispScroll ? partsData->nBarWidth : 0) - 1;
		height = rIn.bottom - rIn.top - ((partsData->nDispScroll2 || nIconFlag) ? partsData->nButtonHeight2 : 0) - 1;
		if(partsData->n3D) nMaxField = partsData->nFieldLf;
		else nMaxField = partsData->nField+1;
		rIn.right -= (partsData->nDispScroll ? partsData->nBarWidth : 0) + 1;
		rIn.bottom -= ((partsData->nDispScroll2 || nIconFlag) ? partsData->nButtonHeight2 : 0) + 1;
		/* 表示するデータが存在しないときは抜ける */
		if(partsData->nField == 0) break;
		if(partsData->ppFieldAttributes == NULL || partsData->ppFieldAttributes3d == NULL) break;
		/* サイズがゼロになったときは表示しない */
		if(width <= 0 || height <= 0) break;
	
		/* NSV2 入力中はそのフィールドのみ描画する　2002.03.18 T.Shimizu */
		if( partsData->nInputOn != 1 ){
			partsData->nInputOn = 2;
		}

		for(y = 0; y <= partsData->nDispRec; y++) {
			rField.left = rIn.left;
			nDispCnt=0;							/* APT20-547対応 */
			for(x = 0; x <= nMaxField; x++) {
				if(partsData->n3D && partsData->lTopX+x > nMaxField) break;
				rField.top = rIn.top + (height / (partsData->nDispRec + 1)) * y;
				rField.bottom = rField.top + (height / (partsData->nDispRec + 1));
				// セルサイズの設定
				if(x == nOffset-1){		/* label */
					if(partsData->n3D){
						rField.right = rField.left + 
							partsData->ppFieldAttributes3d[nCurLang][0].nCaptionWidth;
					} else {
						rField.right = rField.left + 
							partsData->ppFieldAttributes[nCurLang][0].nCaptionWidth;
						/* APT20-314 フィールド幅が０の場合は非表示とする 2002.02.12 T.Shimizu */
						if ( partsData->ppFieldAttributes[nCurLang][0].nCaptionWidth == 0 ){
							continue;
						}
					}
				} else if(x == 0) {			/* 一番左の列(index no.) */
					rField.right = rField.left + partsData->nIndexWidth;
				} else {				/* dataの列 */
					/* APT20-208 最後のフィールドを表示していたらこのレコードは終わり 2002.01.29 T.Shimizu */
					if(!partsData->n3D){
						if ( x + partsData->lTopX > nMaxField ){
							break;
						}
					}

					/* APT20-314 フィールド幅が０の場合は非表示とする 2002.02.12 T.Shimizu */
					if ( partsData->ppFieldAttributes[nCurLang][x - nOffset+partsData->lTopX+1].nCaptionWidth == 0 ){
						continue;
					}

					rField.right = rField.left + 
						partsData->ppFieldAttributes[nCurLang][x - nOffset+partsData->lTopX+1].nCaptionWidth;
				}
				rField.right++;
				rField.bottom++;
				// セルがはみ出す場合はサイズを縮める
				if(rField.right > rIn.right) rField.right = rIn.right;
				if(rField.left >= rIn.right) break;
				if(rField.right - rField.left < 16) break;		/* 小さすぎる */
				if(y == 0) nMainColor = partsData->nBackCol1;
				else  nMainColor = (y%2)? partsData->nBackCol3:partsData->nBackCol4;

// 2001-07-23	Start	H,Ishii
// NS-Designer V2.00対応
// 背景色をフォントカラーに変更
				memcpy(&Captionw,&Caption,sizeof(Caption));
				if ( y > 0 && y+partsData->lTop == partsData->pFile->lCurrent+1
					&& !partsData->n3D ) {
					// カレントレコードなので塗りつぶし色をフォントカラーとする
					IPSSDrawBox(pHandle, hWnd,agsGS, &rField,
								   &rInside, IPSS_RECT1, Captionw.font.bFontColor,	-1,
									0, 0, 0, partsData->nBackCol2);
					// カレントレコードなのでフォント色を該当レコードの背景色とする
					Captionw.font.bFontColor = (BYTE)nMainColor;
				} else {
					IPSSDrawBox(pHandle, hWnd,agsGS, &rField,
								   &rInside, IPSS_RECT1, nMainColor,	-1,
									0, 0, 0, partsData->nBackCol2);
				}
				
				
				
				
				
				
				if(y == 0) {
// T.Sota 2001/8/28 文字色の間接指定 >>
					if(x == nOffset-1){		// label
						bColw = partsData->pCaption->font.bFontColor;
						partsData->pCaption->font.bFontColor = (BYTE)Captionw.font.bFontColor;
						DrawLabel(pHandle, hWnd, agsGS, partsData, &rInside,
								partsData->ppFieldAttributes[nCurLang][0].pszCaption,
								partsData->ppFieldAttributes[nCurLang][0].nCaptionAlign,
								partsData->ppFieldAttributes[nCurLang][0].nCaptionOffset);
						partsData->pCaption->font.bFontColor = bColw;
					} else if(x >= 1){
						bColw = partsData->pCaption->font.bFontColor;
						partsData->pCaption->font.bFontColor = (BYTE)Captionw.font.bFontColor;
						DrawLabel(pHandle, hWnd, agsGS, partsData, &rInside,
								partsData->ppFieldAttributes[nCurLang][x - nOffset+partsData->lTopX+1].pszCaption,
								partsData->ppFieldAttributes[nCurLang][x - nOffset+partsData->lTopX+1].nCaptionAlign,
								partsData->ppFieldAttributes[nCurLang][x - nOffset+partsData->lTopX+1].nCaptionOffset);
						partsData->pCaption->font.bFontColor = bColw;

						/* APT20-547 表示する先頭のフィールドを保持する 2002.03.28 T.Shimizu */
						if ( !partsData->n3D && lTopXwk==-1 ){
							lTopXwk = x - nOffset + partsData->lTopX;
						}
// T.Sota 2001/8/28 文字色の間接指定 <<
					}
				} else if(x == 0 && y > 0) {
					if(partsData->n3D){
						DrawLabel(pHandle, hWnd, agsGS, partsData, &rInside,
								partsData->ppFieldAttributes3d[nCurLang][y - 1].pszCaption,
								partsData->ppFieldAttributes3d[nCurLang][y - 1].nCaptionAlign,
								partsData->ppFieldAttributes3d[nCurLang][y - 1].nCaptionOffset);
					} else {
						/* index no. */
						_stprintf(szNum,("%d%c"),y-1+partsData->lTop,(y-1+partsData->lTop==partsData->pFile->lCurrent)? '*':' ');

// 2001-07-23	Start	H,Ishii
// NS-Designer V2.00対応
						if (y+partsData->lTop == partsData->pFile->lCurrent+1) {
						// フォント色を一度待避させた後、該当レコード色に変更する
							// 表示処理後は元に戻す
							bColw = partsData->pCaption[nCurLang].font.bFontColor;
							partsData->pCaption[nCurLang].font.bFontColor = (BYTE)nMainColor;
							DrawLabel(pHandle, hWnd, agsGS, partsData, &rInside,szNum,0,0);
							partsData->pCaption[nCurLang].font.bFontColor = bColw;
						} else {
// T.Sota 2001/8/28 文字色の間接指定対応 >>
//							DrawLabel(pHandle, hWnd, agsGS, partsData, &rInside,szNum,0,0);
							bColw = partsData->pCaption[nCurLang].font.bFontColor;
							partsData->pCaption[nCurLang].font.bFontColor = (BYTE)Captionw.font.bFontColor;
							DrawLabel(pHandle, hWnd, agsGS, partsData, &rInside,szNum,0,0);
							partsData->pCaption[nCurLang].font.bFontColor = bColw;
// T.Sota 2001/8/28 文字色の間接指定対応 <<
						}
// 2001-07-23	End
					
					}
				} else if(x == 1 && y > 0 && !partsData->n3D) {
					/* label */
					Captionw.nCaptionAttrH = partsData->ppFieldAttributes[nCurLang][0].nCaptionAlign;
					Captionw.nCaptionOfstH = partsData->ppFieldAttributes[nCurLang][0].nCaptionOffset;
					DrawField(pHandle, agsGS, partsData, hWnd,&rInside, 0, y+partsData->lTop,y+partsData->lTop,wParam,&Captionw);
				} else {
// 2002-01-28	Start	H.Ishii
// APT20-88対応
					Captionw.nCaptionAttrH = partsData->ppFieldAttributes[nCurLang][x - nOffset+partsData->lTopX+1].nCaptionAlign;
					Captionw.nCaptionOfstH = partsData->ppFieldAttributes[nCurLang][x - nOffset+partsData->lTopX+1].nCaptionOffset;
// 2002-01-28	End
					if(partsData->n3D) {
						if((y-1)*nMaxField+x-1+partsData->lTopX < partsData->pFile->item.nFieldSize) {
							DrawField(pHandle, agsGS, partsData, hWnd,&rInside, (y-1)*nMaxField+x+partsData->lTopX,
								partsData->pFile->lCurrent+1,y+partsData->lTop,wParam,&Captionw);
							partsData->nDispColumn = x;
						}
					} else {
//						if(x-1+partsData->lTopX < partsData->pFile->item.nFieldSize) {		// 2000.2.7 Bugfix
						if(x-2+partsData->lTopX < partsData->pFile->item.nFieldSize) {
							DrawField(pHandle, agsGS, partsData, hWnd,&rInside, partsData->lTopX+x-1, 
								y+partsData->lTop,y+partsData->lTop,wParam,&Captionw);

							/* APT20-547 表示したフィールドのみカウントする 2002.03.28 T.Shimizu */
							nDispCnt++;
							partsData->nDispColumn = nDispCnt;
						}
					}
				}
				// 次のセルの左端は、今のセルの右端になる
				rField.left = rField.right-1;
			}
		}
		/* APT20-547 表示した先頭フィールドをlTopxに設定する 2002.03.28 T.Shimizu */
		if ( lTopXwk!=-1 ){
			partsData->lTopX = lTopXwk;
		}

		/* NSV2 入力中はそのフィールドのみ描画する　2002.03.18 T.Shimizu */
		if( (partsData->nInputOn==1) && IPSSIsPartsChanged(pHandle) ){
#ifdef _LINUX
			if(bLocked){
				GsUnlockDctx( agsGS );
			}
#endif
			return(TRUE);
		}
		if( partsData->nInputOn == 3 ){
			partsData->nInputOn = 1;
		}

		// 2000.2.7 Bugfix
		break;
	}
	// 退避しておいたボックス内矩形を元へ戻す
	rInside = saveInside;
	nMainColor=partsData->nBackCol5;

	rInside.right-=1;// T.Sota 2002/1/15 APT20-071 アイコン、ボタン表示位置を１ドット内側に寄せる

/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
	nUpperLeftColor  = UpLeftCol;
	nLowerRightColor = DownRightCol;
	nMainColor       = BackCol2;
	nEdgeColor       = BackCol2;
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/

	int nIcon = 1;
	if(partsData->nDispScroll2) {
		if(partsData->nOneLineScroll2) nIcon++;
		if(partsData->nMultiLineScroll2) nIcon++;
	}
	// 2000.2.17
	rect rOrgClip;
	BOOL bClipped = IPSSStartClip(pHandle,agsGS,&rInside,&rOrgClip);

	if(partsData->nIconLdCsv && nIconCleared) {
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( !(partsData->nDispScroll && 
		       rInside.right < rInside.left+partsData->nBarWidth+partsData->nBarWidth2*nIcon) ){
			DrawFuncIcon(pHandle, hWnd, agsGS->hGenifaDC, agsGS, 
						 rInside, nIcon++, 
						 partsData->nBarWidth2, partsData->nButtonHeight2, 
						 nMainColor, nUpperLeftColor,nLowerRightColor,nEdgeColor, ICON_DBLK_LOAD);
		}
	}

	if(partsData->nIconSvCsv && nIconCleared) {
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( !(partsData->nDispScroll && 
		       rInside.right < rInside.left+partsData->nBarWidth+partsData->nBarWidth2*nIcon) ){
			DrawFuncIcon(pHandle, hWnd, agsGS->hGenifaDC, agsGS, 
						 rInside, nIcon++, 
						 partsData->nBarWidth2, partsData->nButtonHeight2, 
						 nMainColor, nUpperLeftColor,nLowerRightColor,nEdgeColor, ICON_DBLK_SAVE);
		}
	}

	if(partsData->nIconWr && nIconCleared) {
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( !(partsData->nDispScroll && 
		       rInside.right < rInside.left+partsData->nBarWidth+partsData->nBarWidth2*nIcon) ){
			DrawFuncIcon(pHandle, hWnd, agsGS->hGenifaDC, agsGS, 
						 rInside, nIcon++, 
						 partsData->nBarWidth2, partsData->nButtonHeight2, 
						 nMainColor, nUpperLeftColor,nLowerRightColor,nEdgeColor, ICON_DBLK_WRITE);
		}
	}

	if(partsData->nIconRd && nIconCleared) {
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( !(partsData->nDispScroll && 
		       rInside.right < rInside.left+partsData->nBarWidth+partsData->nBarWidth2*nIcon) ){
			DrawFuncIcon(pHandle, hWnd, agsGS->hGenifaDC, agsGS, 
						 rInside, nIcon++, 
						 partsData->nBarWidth2, partsData->nButtonHeight2, 
						 nMainColor, nUpperLeftColor,nLowerRightColor,nEdgeColor, ICON_DBLK_READ);
		}
	}

	if(partsData->nIconAddRec && nIconCleared) {
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( !(partsData->nDispScroll && 
		       rInside.right < rInside.left+partsData->nBarWidth+partsData->nBarWidth2*nIcon) ){
			DrawFuncIcon(pHandle, hWnd, agsGS->hGenifaDC, agsGS, 
						 rInside, nIcon++, 
						 partsData->nBarWidth2, partsData->nButtonHeight2, 
						 nMainColor, nUpperLeftColor,nLowerRightColor,nEdgeColor, ICON_DBLK_ADD);
		}
	}

	if(partsData->nIconDelRec && nIconCleared) {
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( !(partsData->nDispScroll && 
		       rInside.right < rInside.left+partsData->nBarWidth+partsData->nBarWidth2*nIcon) ){
			DrawFuncIcon(pHandle, hWnd, agsGS->hGenifaDC, agsGS, 
						 rInside, nIcon++, 
						 partsData->nBarWidth2, partsData->nButtonHeight2, 
						 nMainColor, nUpperLeftColor,nLowerRightColor,nEdgeColor, ICON_DBLK_DEL);
		}
	}

	RECT rBar,rScroll;
	int nOne;
	//スクロールバー表示
	if( partsData->nDispScroll ){
		rBar.left = rInside.right - partsData->nBarWidth;
		rBar.right = rInside.right;
		rBar.top = rInside.top;
		rBar.bottom = rInside.bottom;
		rScroll = rBar;
		IPSSDrawBox(pHandle, hWnd,agsGS, &rBar,
					   &rDummy, IPSS_RECT1, -1,	-1,
						0, 0,0, nEdgeColor);
		if( nOne = partsData->nOneLineScroll ){
			DBT_GetButtonRect( pHandle, rUpDown, rBar, UPARROW );
			IPSSDrawBox(pHandle, hWnd,agsGS, &rUpDown,
					   &rDummy, IPSS_RECT1, nMainColor,	-1,
						1, nUpperLeftColor,nLowerRightColor,nEdgeColor);
			DrawArrowBox( agsGS, &rUpDown, UPARROW);
			rScroll.top = rUpDown.bottom;
			DBT_GetButtonRect( pHandle, rUpDown, rBar, DOWNARROW );
			IPSSDrawBox(pHandle, hWnd,agsGS, &rUpDown,
					   &rDummy, IPSS_RECT1, nMainColor,	-1,
						1, nUpperLeftColor,nLowerRightColor,nEdgeColor);
			DrawArrowBox( agsGS, &rUpDown, DOWNARROW);
			rScroll.bottom = rUpDown.top;
		}
		if( partsData->nMultiLineScroll ){
			DBT_GetButtonRect( pHandle, rUpDown, rBar, DOUBLEUPARROW );
			IPSSDrawBox(pHandle, hWnd,agsGS, &rUpDown,
						   &rDummy, IPSS_RECT1, nMainColor,	-1,
							1, nUpperLeftColor,nLowerRightColor,nEdgeColor);
			DrawArrowBox( agsGS, &rUpDown, DOUBLEUPARROW);
			rScroll.top = rUpDown.bottom;
			DBT_GetButtonRect( pHandle, rUpDown, rBar, DOUBLEDOWNARROW );
			IPSSDrawBox(pHandle, hWnd,agsGS, &rUpDown,
					   &rDummy, IPSS_RECT1, nMainColor,	-1,
						1, nUpperLeftColor,nLowerRightColor,nEdgeColor);
			DrawArrowBox( agsGS, &rUpDown, DOUBLEDOWNARROW);
			rScroll.bottom = rUpDown.top;
		}
		int nHeight = rScroll.bottom - rScroll.top;
		int nBtm;
		if(nHeight > 10){
			rScroll.left++;
			rScroll.right--;
			nBtm = rScroll.bottom;
			if(partsData->n3D){
			} else {
				if(partsData->pFile->lRecordCnt > partsData->nDispRec){
					rScroll.top += (partsData->lTop*nHeight/partsData->pFile->lRecordCnt);
					rScroll.bottom -= ((partsData->pFile->lRecordCnt-partsData->lTop-partsData->nDispRec)*nHeight/partsData->pFile->lRecordCnt);
				}
				if(rScroll.bottom < rScroll.top+6){
					rScroll.bottom = rScroll.top+6;
					if(rScroll.bottom > nBtm){
						rScroll.bottom = nBtm;
						rScroll.top = nBtm-6;
					}
				}
				IPSSDrawBox(pHandle, hWnd,agsGS, &rScroll,
						   &rDummy, IPSS_RECT1, nMainColor,	-1,
							1, nUpperLeftColor,nLowerRightColor,nEdgeColor);
			}
		}
	}
	//横スクロールバー表示
	nIcon = 0;
	if( partsData->nDispScroll2 && (rInside.left < rInside.right) && nIconCleared){
		rBar.left = rInside.left;
		rBar.right = rInside.right - (partsData->nDispScroll ? partsData->nBarWidth : 0) + 1;
		rBar.top = rInside.bottom - partsData->nButtonHeight2 + 1;
		rBar.bottom = rInside.bottom;
		if(rBar.top < rInside.top) rBar.top = rInside.top;

		if( nOne = partsData->nOneLineScroll2 ){

			DBT_GetHButtonRect( pHandle, rUpDown, rBar, UPARROW );
/// <=にしないと表示が正しくできない・・・OS-9のみ？
			if(r->left <= rUpDown.left && rUpDown.right < r->right) {
				IPSSDrawBox(pHandle,hWnd,agsGS, &rUpDown,
						   &rDummy, IPSS_RECT1, nMainColor,	-1,
							1, nUpperLeftColor,nLowerRightColor,nEdgeColor);
				DrawHArrowBox( agsGS, &rUpDown, UPARROW);
			}
			DBT_GetHButtonRect( pHandle, rUpDown, rBar, DOWNARROW );
			if(r->left < rUpDown.left && rUpDown.right < r->right) {
				IPSSDrawBox(pHandle,hWnd,agsGS, &rUpDown,
						   &rDummy, IPSS_RECT1, nMainColor,	-1,
							1, nUpperLeftColor,nLowerRightColor,nEdgeColor);
				DrawHArrowBox( agsGS, &rUpDown, DOWNARROW);
			}
		}
		if( partsData->nMultiLineScroll2 ){
			DBT_GetHButtonRect( pHandle, rUpDown, rBar, DOUBLEUPARROW );
			if(r->left < rUpDown.left && rUpDown.right < r->right) {
				IPSSDrawBox(pHandle,hWnd,agsGS, &rUpDown,
							   &rDummy, IPSS_RECT1, nMainColor,	-1,
								1, nUpperLeftColor,nLowerRightColor,nEdgeColor);
				DrawHArrowBox( agsGS, &rUpDown, DOUBLEUPARROW);
			}
			DBT_GetHButtonRect( pHandle, rUpDown, rBar, DOUBLEDOWNARROW );
			if(r->left < rUpDown.left && rUpDown.right < r->right) {
				IPSSDrawBox(pHandle,hWnd,agsGS, &rUpDown,
						   &rDummy, IPSS_RECT1, nMainColor,	-1,
							1, nUpperLeftColor,nLowerRightColor,nEdgeColor);
				DrawHArrowBox( agsGS, &rUpDown, DOUBLEDOWNARROW);
			}
		}
	}
	if(bClipped) clip_rect(agsGS,&rOrgClip);		// 2000.2.17
#ifdef _LINUX /* オフスクリーン中の場合は解除する */
	if(bLocked){
		GsUnlockDctx( agsGS );
	}
#endif

	if(!IPSSIsInputMode(pHandle)){
		//	重なっている部分を再描画(自分より上層にいる部品のみ描画)
		if ( wParam == IPPI_REFRESH_CHANGED){	//	変更箇所描画
			partsData->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,pidpDraw->lDispIndex);
			partsData->nOverlap = 0;
		}
#ifndef _LINUX /* NSではフリッカ無しのため不要 2001.08.16 */
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(partsData->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) == 1){
			partsData->nChanged = 1;
		}
#endif
		//	フリッカ中ならフリッカ描画
		if ( partsData->nBlink == 1 )	//  1:フリッカON
			FlickerParts( pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult);
#endif /* !_LINUX */
	}
	partsData->nDisp = 0;				//	表示中でない
	return TRUE;
}

#ifdef _LINUX
BOOL DBT_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,	//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_REFRESH_DRAW:
		case IPPI_REFRESH_CHANGED:
		case IPPI_REFRESH_OVERLAP:
			bFlag = DrawParts( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_FLICKER_ON:
		case IPPI_REFRESH_FLICKER_OFF:
#ifndef _LINUX /* NSではフリッカ無しのため不要 2001.08.16 */
			bFlag = FlickerParts(pHandle, wParam, lParam, pResult );
#endif
			break;
	}
	return bFlag;
}
