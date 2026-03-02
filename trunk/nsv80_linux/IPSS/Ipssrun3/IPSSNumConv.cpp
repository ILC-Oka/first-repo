/*
 *@file IPSSNumConv.cpp
 *数値形式変換用共通関数群を集めたもの
 *2003.05.27 RUN Ver 5.00  S.Nakata
*/
// ============================================================================
// @(h) IPSSNumConv.cpp		   ver 1.00 ( RUN ﾘﾘｰｽﾊﾞｰｼﾞｮﾝ 5.00 20003.05.27 S.Nakata )

// @(s) 数値形式変換用共通関数群を集めたもの
//  

//#ifdef _OS9000 //機能制限[植田]

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
//#include <pnldlog.h>
#include "EndChg.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static int PNLConvBin2Bcd(WORD *wData,short nSign,short nFlag)
{
	WORD w,val,n[4];
	short s,nSignData;
	int i;
	// [10000以上はBCDとは認められないのでエラー終了する]
	if(nSign==0 && *wData >= 10000) {
		return -1;
	}

	nSignData = 1;
	if(nSign){
		s = (short)*wData;
		if(s < 0){
			nSignData = -1;
			w = (WORD)(s*(-1));
		} else {
			w = (WORD)s;
		}
	} else {
		w = *wData;
	}
	for(i=0;i<4;i++){
		n[i]=w%10;
		w/=10;
	}
	val = 0;
	for(i=0;i<4;i++){
		val *= 0x10;
		val += n[3-i];
	}
	if(nSign && nSignData == -1){
		if(nFlag & 1){	// MSB = sign
			if(val & 0x8000) return -1;		// error
			*wData = val | 0x8000;
		} else {	// 上位４ビットがsign
			if(val & 0xf000) return -1;		// error
			*wData = val | 0xf000;
		}
	} else {
		*wData = val;
	}
	return 0;
}
static int PNLConvDBin2Bcd(ULONG *ulData,short nSign,short nFlag)
{
	ULONG w,val,n[8];
	long s,nSignData;
	int i;
#ifdef _MIPS_
	ULONG ulTemp;
#endif

	// [100000000以上はDBCDとは認められないのでエラー終了する]
#ifdef _MIPS_
	memcpy(&ulTemp,ulData,sizeof(ULONG));
	if(nSign==0 && ulTemp >= 100000000) return -1;
#else
	if(nSign==0 && *ulData >= 100000000) return -1;
#endif

	nSignData = 1;
	if(nSign){
#ifdef _MIPS_
		s = (long)ulTemp;
#else
		s = (long)*ulData;
#endif
		if(s < 0){
			nSignData = -1;
			w = (ULONG)(s*(-1));
		} else {
			w = (ULONG)s;
		}
	} else {
#ifdef _MIPS_
		w = ulTemp;
#else
		w = *ulData;
#endif
	}
	for(i=0;i<8;i++){
		n[i]=w%10;
		w/=10;
	}
	val = 0;
	for(i=0;i<8;i++){
		val *= 0x10;
		val += n[7-i];
	}
	if(nSign && nSignData == -1){
		if(nFlag & 1){	// MSB = sign
			if(val & 0x80000000) return -1;		// error
#ifdef _MIPS_
			ulTemp = val | 0x80000000;
			memcpy(ulData,&ulTemp,sizeof(ULONG));
#else
			*ulData = val | 0x80000000;
#endif
		} else {	// 上位４ビットがsign
			if(val & 0xf0000000) return -1;		// error
#ifdef _MIPS_
			ulTemp = val | 0xf0000000;
			memcpy(ulData,&ulTemp,sizeof(ULONG));
#else
			*ulData = val | 0xf0000000;
#endif
		}
	} else {
#ifdef _MIPS_
		memcpy( ulData,&val,sizeof(ULONG));
#else		
		*ulData = val;
#endif
	}
	return 0;
}



/**
 * 指定した数値形式に変換する関数です。\n
 *
 * @param void   *pHandle \n
 *         I: 部品ハンドルのポインタ(未使用)  \n
 * @param int	nDataType \n
 *         I:   格納形式(0:INT/1:UINT/2:DINT/3:UDINT/4:float/5:BCD2符号なし1ﾜｰﾄﾞ/6:BCD2符号なし2ﾜｰﾄﾞ/7:BCD1符号付き1ﾜｰﾄﾞ\n
 *				/8:BCD1符号付き2ﾜｰﾄﾞ/9:BCD2符号付き1ﾜｰﾄﾞ/10:BCD2符号付き2ﾜｰﾄﾞ) \n
 * @param PNUM_NUM_RUN 	pnumrV \n
 *         I: 数値変換するNUM_NUM_RUNデータ  \n
 * @paramPNUM_NUM 		pnumInp \n
 *         O: 変換された値を格納する数値共用体データのポインタ  \n
 *
 * @return int 1:成功 / 0:値が無効 /-1:データ型範囲上限オーバー/-2:データ型範囲下限オーバー/-3:パラメータ異常 \n
 *
 * @see EventParts(),DrawParts():ワードボタン
 * @note 2003.05.27 V5.0ﾜｰﾄﾞﾎﾞﾀﾝBCD対応で追加 
 */
int IPSSNumericalForm(	void 			*pHandle,
						int				nDataType,
						PNUM_NUM_RUN 	pnumrV,
						PNUM_NUM 		pnumInp)
{
	short 	sVal = 0;
	WORD	wVal = 0;
	long	lVal = 0l;
	ULONG	ulVal =0l;
	short 	fErr = 0;
	short   nFlag = 0;
	float   fVal = 0;
	double	dCheck,dL,dU;

	if(!pnumrV || !pnumInp){
		return -3;
	}
	if( IPSSIsNumrValid( pnumrV ) == 0 ) {
		return 0;
	}
	if(pnumrV->nType == TYPE_NON){	// 設定無し
		return 0;
	}
	
	memcpy(pnumInp,pnumrV,sizeof(NUM_NUM));
	// 格納形式毎に検査処理を行う
	switch(nDataType){
#if 0
		// 現在のところチェックしない
		case IPSS_NUM_SEL_SINT	:		/* SINT */
			if( IPSSIsNumData( pnumInp, (void*)&sVal ) > 0 ) {
			} else {
				return 0;
			}
		case IPSS_NUM_SEL_USINT	:		/* USINT */
			if( IPSSIsNumData( pnumInp, (void*)&wVal ) > 0 ) {
			} else {
				return 0;
			}
		case IPSS_NUM_SEL_UINT	:		/* 0:符号なしﾜｰﾄﾞ */
			if( IPSSIsNumData( pnumInp, (void*)&wVal ) > 0 ) {
				dCheck = (double)wVal;
			} else {
				return 0;
			}
			break;
		case IPSS_NUM_SEL_INT	:		/* 1:符号付きﾜｰﾄﾞ */
			if ( IPSSIsNumData( pnumInp, (void*)&sVal ) > 0 ) {
				dCheck = (double)sVal;
			} else {
				return 0;
			}
			break;
		case IPSS_NUM_SEL_UDINT	:		/* 2:符号なし2ﾜｰﾄﾞ */
			if ( IPSSIsNumData( pnumInp, (void*)&ulVal ) > 0 ) {
				dCheck = (double)ulVal;
			} else {
				return 0;
			}
			break;
		case IPSS_NUM_SEL_DINT	:		/* 3:符号付き2ﾜｰﾄﾞ */
			if ( IPSSIsNumData( pnumInp, (void*)&lVal ) > 0 ) {
				dCheck = (double)lVal;
			} else {
				return 0;
			}
			break;
		case IPSS_NUM_SEL_REAL	:		/* 4:実数 */
			if( IPSSIsNumData( pnumInp, (void*)&fVal ) > 0 ) {
				_isnan_os9( &fVal );
#ifdef _LINUX
				TCHAR szStr[257];
				CHAR szMulti[(128+1)];
				_stprintf(szStr,TEXT("%lf"),fVal);
				WideCharToMultiByte( CP_ACP, 0, szStr, -1, &szMulti[0], 128, NULL, NULL );
				sscanf(szMulti,"%f",&pnumInp->data.fData);
#endif
				dCheck = (double)fVal;
			} else {
				return 0;
			}
			break;
#endif
		case IPSS_NUM_SEL_BCD2	:		/* 5:BCD */
		case IPSS_NUM_SEL_BCD2L	:		/* 6:BCD2ﾜｰﾄﾞ */
		case IPSS_NUM_SEL_BCD1S	:		/* 7:符号付きBCD(F) */
		case IPSS_NUM_SEL_BCD1SL	:	/* 8:符号付きBCD2ﾜｰﾄﾞ(F) */
		case IPSS_NUM_SEL_BCD2S	:		/* 9:符号付きBCD(1) */
		case IPSS_NUM_SEL_BCD2SL	:	/* 10:符号付きBCD2ﾜｰﾄﾞ(1) */
			if ( (nDataType == IPSS_NUM_SEL_BCD2S) || 
				 (nDataType == IPSS_NUM_SEL_BCD2SL) ) {
				nFlag = 1;
			} else {
				nFlag = 0;
			}
			switch ( pnumInp->nType ) {
			case TYPE_WORD:			// WORD(unsigned short)型
				dCheck = (double)pnumInp->data.wData;
				if(PNLConvBin2Bcd(&pnumInp->data.wData,0,0) < 0){
				return 0;
			}
			break;
			case TYPE_ULONG:		// unsigned long型
				dCheck = (double)pnumInp->data.ulData;
				if(PNLConvDBin2Bcd(&pnumInp->data.ulData,0,0) < 0){
				return 0;
			}
			break;
			case TYPE_SHORT:		// short型
				dCheck = (double)pnumInp->data.sData;
				if(PNLConvBin2Bcd((WORD*)&pnumInp->data.sData,1,nFlag) < 0){
				return 0;
			}
			break;
			case TYPE_LONG:			// long型
				dCheck = (double)pnumInp->data.lData;
				if(PNLConvDBin2Bcd((ULONG*)&pnumInp->data.lData,1,nFlag) < 0){
				return 0;
			}
			break;
			default:
				return -3;
			}
			break;
		default:
			// チェックなしで正常リターン
			return 1;
	}

#if 0
	// 現在のところBCDのみの検査なので必要ない
	_TCHAR szComp[101];
	_stprintf(szComp,_T("%lf"),dCheck);
	_stscanf(szComp,_T("%lf"),&dCheck);
#endif

	/* データ型範囲検査 (変換前の値で検査) */
	switch(nDataType){
#if 0
	// 現在のところチェックしない
		case IPSS_NUM_SEL_SINT	:		/* :SINT */
			dU = 127;	dL = -128;		// -128 - 127
			break;
		case IPSS_NUM_SEL_USINT	:		/* :USINT */
			dU = 255;	dL = 0;			// 0 - 255
			break;
		case IPSS_NUM_SEL_UINT	:		/* 0:符号なしﾜｰﾄﾞ */
			dU = 65535;  dL = 0;
			break;
		case IPSS_NUM_SEL_INT	:		/* 1:符号付きﾜｰﾄﾞ */
			dU = 32767;  dL = -32768;
			break;
		case NUM_SEL_UDINT	:		/* 2:符号なし2ﾜｰﾄﾞ */
			dU = 4294967295;  dL = 0;
			break;
		case IPSS_NUM_SEL_DINT	:		/* 3:符号付き2ﾜｰﾄﾞ */
			if(dCheck > 2147483647){
				return -1;
			}
			if(dCheck+1 < (-2147483647)) {
				return -2;
			}
			break;
		case IPSS_NUM_SEL_REAL	:		/* 4:実数 */
			break;
#endif
		case IPSS_NUM_SEL_BCD2	:		/* 5:BCD */
			dU = 9999 ;  dL = 0;		// 0 - 9999
			break;
		case IPSS_NUM_SEL_BCD2L	:		/* 6:BCD2ﾜｰﾄﾞ */
			dU = 99999999 ;  dL = 0;	// 0 - 99999999
			break;
		case IPSS_NUM_SEL_BCD1S	:		/* 7:符号付きBCD(F) */
			dU = 9999 ;  dL = -999;		// -999 - 9999
			break;
		case IPSS_NUM_SEL_BCD1SL	:		/* 8:符号付きBCD2ﾜｰﾄﾞ(F) */
			dU = 99999999; dL = -9999999; // -9999999 - 999999999
			break;
		case IPSS_NUM_SEL_BCD2S	:		/* 9:符号付きBCD(1) */
			dU = 7999 ;  dL = -7999;	// -7999 - 7999
			break;
		case IPSS_NUM_SEL_BCD2SL	:		/* 10:符号付きBCD2ﾜｰﾄﾞ(1) */
			dU = 79999999;	dL = -79999999;	// -79999999 - 79999999
			break;
		default:
			// チェックなしで正常リターン
			return 1;
	}
	// 上下限を検査する
	if(dCheck > dU ) {
		return -1;
	}
	if( dCheck < dL) {
		return -2;
	}

	return 1;

}

/**
 * 指定した単位Noに該当するスケールを返す関数です。\n
 * 
 * @param void   *pHandle \n
 *         I: 部品ハンドルのポインタ(未使用)  \n
 * @param WORD 	wUnitNo \n
 *         I:   単位No(0-1000/0設定なし) \n
 * @param double 			*pdProp, \n
 *         O: 指定単位Noに設定されている倍率データ を返す \n
 * @param double 			*pdOfst \n
 *         O: 指定単位Noに設定されているOFFSETデータを返す  \n
 * @param _TCHAR 			*pszUnit \n
 *         O: 指定単位Noに設定されている単位文字列を返す  \n
 *
 * @return int 1:設定あり / 0:設定なし \n
 *
 * @see NumStringFromNumber(),PNLNumNumberFromString():
 * @note 2003.05.27 NSV5:ｽｹｰﾙ精度向上で追加 \n
 *		 2003.09.08 NSV5:固定倍率対応（単位No1001以降を固定倍率とする）
 * @todo 1. 2004.05.14 NSV6:固定倍率を6ﾊﾟﾀｰﾝ追加
 */
int IPSSGetScaleFactor(	void 			*pHandle,
						WORD 			wUnitNo,
						double 			*pdProp,
						double 			*pdOfst,
						_TCHAR 			*pszUnit )
{
	NUM_NUM 	numProp;
	NUM_NUM		numOfst;
	float		fdata;
	double		ddata;
#ifdef _UNICODE
	TCHAR		szConvert[(STRING_MAX_CHAR+1)];
#else
	TCHAR		szConvert[(STRING_MAX_CHAR+1)*2];
#endif
	/* NSV5:固定倍率リスト */
	double		dFixedProp[]={  0.1,  0.01,  0.001,
							   -0.1, -0.01, -0.001,
							     10,   100,   1000,
							    -10,  -100,  -1000,
							 0.0001,-0.0001,0.00001,	// todo 1.NSV6追加
						   -0.00001, 10000, -10000 };	// todo 1.NSV6追加
	
	// 初期化
	if( (pHandle==NULL) || (pdProp==NULL) || (pdOfst==NULL) || (pszUnit==NULL) ){
		return 0;
	}
	*pdProp = 1.0;
	*pdOfst = 0.0;
	pszUnit[0]=0;
	
	/* NSV5:単位No1001以降を固定倍率とする(1001-1012) */
	/* todo 1. NSV6:固定倍率を1001-1018までにする */
	if( wUnitNo > UNIT_NUM && wUnitNo <= UNIT_NUM_FIXED ){
		*pdProp = dFixedProp[wUnitNo-(UNIT_NUM+1)];
		return 1;
	}

	// 単位番号に該当する倍率・OFFSETと単位を取得する
	if(wUnitNo < 1 || wUnitNo >UNIT_NUM) {
		// 無効な単位No
		return 0;
	}
	IPSSGetUnitData( pHandle, wUnitNo, &numProp, &numOfst ,pszUnit);
	
	// 倍率をNUM_NUMで指定された格納形式で取り出す
	if( numProp.nType == TYPE_FLOAT ) {
#ifdef _LINUX
		_isnan_os9( &numProp.data.fData );
#endif /* _LINUX */
		fdata = numProp.data.fData;
		_stprintf(szConvert,TEXT("%lf"),fdata);
		_stscanf(szConvert,TEXT("%lf"),pdProp);
		if(*pdProp == 0.0) {
			*pdProp = (double)fdata;
		}
	} else if(numProp.nType == TYPE_DOUBLE ) {
#ifdef _LINUX
		_finite_os9( &numProp.data.dData );
#endif /* _LINUX */
		*pdProp = numProp.data.dData;
	} else {
		return 0;
	}

	// OFFSETをNUM_NUMで指定された格納形式で取り出す
	if( numOfst.nType == TYPE_FLOAT ) {
#ifdef _LINUX
		_isnan_os9( &numOfst.data.fData );
#endif /* _LINUX */
		fdata = numOfst.data.fData;
		_stprintf(szConvert,TEXT("%lf"),fdata);
		_stscanf(szConvert,TEXT("%lf"),pdOfst);
		if(*pdOfst == 0.0) {
			*pdOfst = (double)numOfst.data.fData;
		}
	} else if(numOfst.nType == TYPE_DOUBLE ) {
#ifdef _LINUX
		_finite_os9( &numOfst.data.dData );
#endif /* _LINUX */
		*pdOfst = (double)numOfst.data.dData;
	} else {
		return 0;
	}
	
	return 1;

}

// APT11-031 LREAL型数値表示で整数部の表示桁数設定が3桁なのに4桁で表示される場合がある
// 数値を文字列に変換後、桁・符号表示を補正する
// SH4はビッグエンディアンのため、(TCHAR)でキャストしてデータを書き込めばUTF-16のビッグエンディアンになる
void IPSSModifyNumberDigit( double dData, TCHAR *pszStringDisp )
{
	//負数を_stprintfで文字列に変換した際、丸めが発生し0になる場合があるため、マイナス符号を補正する
	if ( (dData < 0.0) && (pszStringDisp[0] == (TCHAR)'0') ) {
		pszStringDisp[0] = (TCHAR)'-';
	}
}
