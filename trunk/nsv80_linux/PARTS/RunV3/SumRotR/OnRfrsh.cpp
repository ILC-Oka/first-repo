//	@(h) OnRfrsh.cpp  [KIMURA_2000_10_16 サイズX:20 Y:50にすると表示がはみ出す]
//	@(h) OnRfrsh.cpp  [SAKAUE_2000_10_13 dDataをulDataに直接キャストすると桁落ちが発生する,いったん数値文字列に変換してulDataに代入する]
//	@(h) OnRfrsh.cpp  [SAKAUE_2000_09_27 データをfDataにセットする]
//	@(h) OnRfrsh.cpp
//	@(s) 
//		数値表示＆入力部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		数値表示＆入力部品に関するOnCommand関数群を集めたものである。
//

#include "partscommoninclude.h"
#include "StructSumRot.h"
//#include "LIMITS.H"
#include "COLOR.h"
#include <float.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif
#ifdef _LINUX
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
#endif /*OS9000*/
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
short PNLInt( double dData, short nInt)
{
	short nPlace;

	for( nPlace = 1; (dData = dData / 10) >= 1 || dData <= -1; nPlace++);

	if( nInt < nPlace )
		return nPlace;
	return nInt;
}
short PNLConvBcd2Bin(WORD wBCD,short nSign,short nFlag, short *fErr,short nKeta)
{
	short i,n[4]={0},nVal,nMinus;
	WORD wOrg;

	*fErr = 1;
	wOrg = wBCD;
	nFlag &= 1;
	nMinus = 1;
	if(wBCD & 0x8000){
		if(nSign){
			if(!nFlag){		/* 最上位4bit=fが符号 */
				if((wBCD & 0xf000) == 0xf000){
					wBCD &= 0xfff;
					nMinus = -1;
				}
			} else {
				wBCD &= 0x7fff;
				nMinus = -1;
			}
		}
	}
	nKeta = (nKeta > 4 ) ? 4: nKeta;
	
	for(i=0;i<4;i++){
		n[i] = wBCD & 0xf;
		if(n[i]>9){
			if( i < nKeta )
				return -1;
			else
				break;
		}
		wBCD >>= 4;
	}
	nVal = 0;
	for(i=3;i>=0;i--)
		nVal = nVal*10+n[i];
	*fErr = 0;
	if(nSign && nMinus == -1) return -nVal;
	return nVal;

}
long PNLConvDBcd2Bin(unsigned long ulBCD,short nSign,short nFlag,short *fErr,short nKeta)
{
	short i,n[8]={0};
	unsigned long ulOrg;
	long lVal,lMinus;

	/* XXX */
	*fErr = 1;
	ulOrg = ulBCD;
	nFlag &= 1;
	lMinus = 1;
	if(ulBCD & 0x80000000){
		if(nSign){
			if(!nFlag){		/* 最上位4bitが符号 */
				if((ulBCD & 0xf0000000) == 0xf0000000){
					ulBCD &= 0xfffffff;
					lMinus = -1;
				}
			} else {
				ulBCD &= 0x7fffffff;
				lMinus = -1;
			}
		}
	}
	nKeta = (nKeta > 8 ) ? 8: nKeta;
	for(i=0;i<8;i++){
		n[i] = (short)(ulBCD & 0xf);
		if(n[i]>9){
			if( i < nKeta )
				return -1;
			else
				break;
		}
		ulBCD >>= 4;
	}
	lVal = 0;
	for(i=7;i>=0;i--)
		lVal = lVal*10+n[i];
	*fErr = 0;
	if(nSign && lMinus == -1) return -lVal;
	return lVal;

}

/**
 *  数値を文字列に変換する関数です。\n
 * 指定された数値格納形式で数値を文字列に変換する。また、単位No.が指定されていれば、倍率・OFFSETも考慮する。
 * @param void   *pHandle \n
 *         I: 部品ハンドルのポインタ  \n
 * @param int nSelect \n
 *         I: 変換データ選択(=0:表示データnumrDataを使用する/≠0：パラメータのpnnrThisの値を使用する)\n
 * @param TCHAR *pszStringDisp \n
 *         O: nSelect=0の場合は、数値変換する文字列データ  \n
 * @param PNUM_NUM_RUN pnnrThis \n
 *         I: nSelect=0の場合は、NULL／数値変換するNUM_NUM_RUNデータ  \n
 * @param double *dRawVal \n
 *         O: 変換する元の値を格納する数値データのポインタ  \n
 * @param double *dResultVal \n
 *         O: 変換された値を格納する数値データのポインタ（無効データの場合０．０）  \n
 *
 * @return int 1:成功 / 0:値が無効 /-1:データ型範囲上限オーバー/-2:データ型範囲下限オーバー/-3:パラメータ異常 \n
 *
 * @see EventParts(),DrawParts()
 * @note 2003.07.17 Ver5ｽｹｰﾙ精度向上のため,倍率・OFFSETの格納形式変更
 */
// MODULE   : NumStringFromNumber | SUM_NumStringFromNumber
// ABSTRACT : 数値より文字列に変換
// FUNCTION : 
// NOTE     : 
// RETURN   : TRUE(1)	成功
//			: FALSE(0)	失敗
// CREATE   : 98-10-13    T.Sota
// UPDATE   : none
#ifdef _LINUX
int SUM_NumStringFromNumber(void *pHandle, int nSelect, TCHAR *pszStringDisp, PNUM_NUM_RUN pnnrThis,double *dRawVal,double *dResultVal)
#else
int NumStringFromNumber(void *pHandle, int nSelect, TCHAR *pszStringDisp, PNUM_NUM_RUN pnnrThis,double *dRawVal,double *dResultVal)
#endif
{
	TCHAR szString[(STRING_MAX_CHAR+1)*2];
	TCHAR szUnit[10*2];
	PPARTS_STRUCT_RUN ppNR;
	NUM_NUM_RUN nnrUnit;
	PNUM_NUM_RUN pnnrSelNum; 
	unsigned short nInt;
	unsigned short nDec;
	unsigned short nType;
	unsigned short nSign;
	unsigned short nCardinal;
	NUM_NUM numProp,numOfst;
	double dProp,dOfst;
	WORD wUnitNo;
	short nComma = -1;
	void* pMem;
	float fdata;
	TCHAR szConvert[(STRING_MAX_CHAR+1)*2];
	int i;
#ifdef _LINUX
	CHAR szStr[(STRING_MAX_CHAR+1)*2];
#endif/* _OS9000*/

	pMem = IPSSGetMyData(pHandle);
	ppNR = (PPARTS_STRUCT_RUN)pMem;
	nnrUnit = ppNR->numrUnit;
	
	switch(nSelect){ // 変換データ選択
		case 0: pnnrSelNum = &ppNR->numrData; break;		// 表示データ
		default:
				pnnrSelNum = pnnrThis;						// 指定
				break;
	}
	if(pnnrSelNum->nType == TYPE_NON){	// 設定無し
		pszStringDisp[0]=0;
		return 0;
	}
	nInt = ppNR->nInt;	// 整数部桁数
	nDec = ppNR->nDec;	// 小数部桁数
	nType = ppNR->nType;	// 数値のタイプ(0:Short,1:Long,2:Float,3:BCD(2bytes),4:BCD(4bytes) 5:OCT/BIN(short) 6:OCT/BIN(long)
	nSign = ppNR->nSign;	// 符号
	nCardinal = ppNR->nCardinal; //  基数(0:10進 1:16進)

	// 単位の処理
	wUnitNo = ppNR->wUnitNo;
	if(wUnitNo > 0 || ppNR->nUnit == 1 ){
		// 2003.07.22 [NSV5]ｽｹｰﾙ精度向上により、以下の処理改装
		if( ppNR->nUnit == 1 ){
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
		szUnit[0] = 0;		// ｻﾑﾛｰﾀﾘｽｲｯﾁでは、単位表示なし
		if(nSelect > 0 && nSelect != 4 && nSelect != 14 && ppNR->nUnitCheck){	// 上下限値の時、スケール変換後でのﾁｪｯｸ指定時はそのままの値を文字列にsetする
/* 2001.08.31 add by S.Nakata 数値対策反映 (E) */
			dProp = 1.0;										// 但し上下限値が無いときはその数値ﾀｲﾌﾟの範囲にスケール変換する(4の時)
			dOfst = 0.0;
		}
	} else {
NO_UNIT:
		dProp = 1.0;
		dOfst = 0.0;
		szUnit[0]=0;
	}
	double dData,dDispUpper,dDataDummy;

	/* XXX */
	switch(nType){
		case NUM_SIZE_SHORT:	// 0:short
			{
				WORD wData;
				short sData;
				if( nCardinal == CARDINAL_10 ){ // 10進
					if(nSign == 0){	// 符号なし
						if( pnnrSelNum->nType != TYPE_DOUBLE ){
							IPSSIsNumrData( pnnrSelNum, (void*)&wData );
							dData = (double)((double)wData * dProp + dOfst);		// 倍率＆オフセット
						}else{
							IPSSIsNumrData( pnnrSelNum, (void*)&dData );
							dData = (double)((double)dData * dProp + dOfst);		// 倍率＆オフセット
						}
						if( nSelect == 0 ){
							dDispUpper = pow( (double)10,(int)(ppNR->nInt) );
						}
						if( !ppNR->nKetaMask )
							nInt = PNLInt( dData, nInt );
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
						if( ppNR->nKetaMask && nSelect == 0 && dData >= dDispUpper ){	// 2000.2.17
							dDataDummy = dData;
							dDataDummy = dDataDummy / dDispUpper;
							if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
							else dDataDummy = ceil( dDataDummy );
							dDataDummy = dData - dDataDummy * dDispUpper;
							dData=dDataDummy;
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
							_tcscat(pszStringDisp,szUnit);
						}else{
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
							_tcscat(pszStringDisp,szUnit);
						}
						*dRawVal = (double)wData;
					} else if(nSign == 1){ // 符号あり
						nInt++;
						if( pnnrSelNum->nType != TYPE_DOUBLE ){
							IPSSIsNumrData( pnnrSelNum, (void*)&sData );
							dData = (double)((double)sData * dProp + dOfst);
						}else{
							IPSSIsNumrData( pnnrSelNum, (void*)&dData );
							dData = (double)((double)dData * dProp + dOfst);		// 倍率＆オフセット
						}
						if( nSelect == 0 ){
							dDispUpper = pow( (double)10,(int)(ppNR->nInt) );
						}
						if( !ppNR->nKetaMask )
							nInt = PNLInt( dData, nInt );
						if(nDec>0){
							nInt++;	// 小数点付き
							if( ppNR->nZeroSuppress == 1 )
								_stprintf(szString,("%%0%d.%df"),(nInt+nDec),nDec);
							else
								_stprintf(szString,("%%%d.%df"),(nInt+nDec),nDec);
						}else if( ppNR->nZeroSuppress == 1 )
							_stprintf(szString,("%%0%d.%dlf"),(nInt+nDec),nDec);
						else
							_stprintf(szString,("%%%d.%dlf"),(nInt+nDec),nDec);
						if( ppNR->nKetaMask && nSelect == 0 && fabs(dData) >= dDispUpper ){
							dDataDummy = dData;
							dDataDummy = dDataDummy / dDispUpper;
							if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
							else dDataDummy = ceil( dDataDummy );
							dDataDummy = dData - dDataDummy * dDispUpper;
							dData=dDataDummy;
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

							IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
							if(dData >= 0.0 && pszStringDisp[0]=='0')
								pszStringDisp[0]=' ';		// 2000.2.17 符号はスペース
							_tcscat(pszStringDisp,szUnit);
						}else{
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

							IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
							if(dData >= 0.0 && pszStringDisp[0]=='0')
								pszStringDisp[0]=' ';		// 2000.2.17 符号はスペース
							_tcscat(pszStringDisp,szUnit);
						}
						*dRawVal = (double)sData;
					}
				}else if( nCardinal == CARDINAL_16 ){ // 16進
					IPSSIsNumrData( pnnrSelNum, (void*)&wData );
					if( nSelect == 0 ){
						dDispUpper = pow( (double)16,(int)(ppNR->nInt) );
					}
					*dRawVal = (double)wData;
					dData = (double)((double)wData * dProp + dOfst);
					if( ppNR->nZeroSuppress )
						_stprintf(szString,("%%0%dX%%s"),nInt);
					else
						_stprintf(szString,("%%%dX%%s"),nInt);
					if( ppNR->nKetaMask && nSelect == 0  && dData >= dDispUpper){
						dDataDummy = dData;
						dDataDummy = dDataDummy / dDispUpper;
						if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
						else dDataDummy = ceil( dDataDummy );
						dDataDummy = dData - dDataDummy * dDispUpper;
						dData=dDataDummy;
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						_stprintf(pszStringDisp,szStr,(unsigned long)dData,szUnit);
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif /* _LINUX */
					}else{
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						_stprintf(pszStringDisp,szStr,(unsigned long)dData,szUnit);
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif /* _LINUX */
					}
				}
			}
			break;
		case NUM_SIZE_LONG: // 1:long
			{
				unsigned long ulData;
				long lData;
				if( nCardinal == CARDINAL_10 ){
					if(nSign == 0){
						if( pnnrSelNum->nType != TYPE_DOUBLE ){
							IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
							dData = (double)((double)ulData * dProp + dOfst);
						}else{
							IPSSIsNumrData( pnnrSelNum, (void*)&dData );
							dData = (double)((double)dData * dProp + dOfst);		// 倍率＆オフセット
						}
						if( nSelect == 0 ){
							dDispUpper = pow( (double)10,(int)(ppNR->nInt) );
						}
						if( !ppNR->nKetaMask )
							nInt = PNLInt( dData, nInt );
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
						if( ppNR->nKetaMask && nSelect == 0 && dData >= dDispUpper ){
							dDataDummy = dData;
							dDataDummy = dDataDummy / dDispUpper;
							if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
							else dDataDummy = ceil( dDataDummy );
							dDataDummy = dData - dDataDummy * dDispUpper;
							dData=dDataDummy;
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
   					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
							_tcscat(pszStringDisp,szUnit);
						}else{
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
   					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
							_tcscat(pszStringDisp,szUnit);
						}
						*dRawVal = (double)ulData;
					} else if(nSign == 1){
						nInt++;
						if( pnnrSelNum->nType != TYPE_DOUBLE ){
							IPSSIsNumrData( pnnrSelNum, (void*)&lData );
							dData = (double)((double)lData * dProp + dOfst);
						}else{
							IPSSIsNumrData( pnnrSelNum, (void*)&dData );
							dData = (double)((double)dData * dProp + dOfst);		// 倍率＆オフセット
						}
						if( nSelect == 0 ){
							dDispUpper = pow( (double)10,(int)(ppNR->nInt) );
						}
						if( !ppNR->nKetaMask )
							nInt = PNLInt( dData, nInt );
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
						if( ppNR->nKetaMask && nSelect == 0 && fabs(dData) >= dDispUpper){	// 00.12.4 K.Konomi 負の時の桁チェック処理のため
							dDataDummy = dData;
							dDataDummy = dDataDummy / dDispUpper;
							if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
							else dDataDummy = ceil( dDataDummy );
							dDataDummy = dData - dDataDummy * dDispUpper;
							dData=dDataDummy;
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
   					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

							IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
							if(dData >= 0.0 && pszStringDisp[0]=='0')
								pszStringDisp[0]=' ';		// 2000.2.17 符号はスペース
							_tcscat(pszStringDisp,szUnit);
						}else{
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
   					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

							IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
							if(dData >= 0.0 && pszStringDisp[0]=='0')
								pszStringDisp[0]=' ';		// 2000.2.17 符号はスペース
							_tcscat(pszStringDisp,szUnit);
						}
						*dRawVal = (double)lData;
					}
				}else if( nCardinal == CARDINAL_16 ){
					IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
					if( nSelect == 0 ){
						dDispUpper = pow( (double)16,(int)(ppNR->nInt) );
					}
					*dRawVal = (double)ulData;
					dData = (double)((double)ulData * dProp + dOfst);
					if( ppNR->nZeroSuppress )
						_stprintf(szString,("%%0%dX%%s"),nInt);
					else
						_stprintf(szString,("%%%dX%%s"),nInt);
					if( ppNR->nKetaMask && nSelect == 0 && dData >= dDispUpper){
						dDataDummy = dData;
						dDataDummy = dDataDummy / dDispUpper;
						if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
						else dDataDummy = ceil( dDataDummy );
						dDataDummy = dData - dDataDummy * dDispUpper;
						dData=dDataDummy;
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						_stprintf(pszStringDisp,szStr,(unsigned long)dData,szUnit);
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif /* _LINUX */
					}else{
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						_stprintf(pszStringDisp,szStr,(unsigned long)dData,szUnit);
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif /* _LINUX */
					}
				}
			}
			break;
		case NUM_SIZE_FLOAT: // 2:float
			{
				float fData;
				IPSSIsNumrData( pnnrSelNum, (void*)&fData );
#ifdef _LINUX
				if(_isnan_os9(&fData)) fData = 0;
#endif /*OS9000*/
				if( nSelect == 0 ){
					dDispUpper = pow( (double)10,(int)(ppNR->nInt) );
				}
				*dRawVal = (double)fData;
#ifdef _LINUX
				dDataDummy = (double)fData;
				dDataDummy = (double)(dDataDummy * dProp + dOfst);
				if( !ppNR->nKetaMask ){
					if(_finite_os9((double *)&dDataDummy))
						nInt = PNLInt( (double)dDataDummy, nInt );
				}
/* 2001.08.31 add by S.Nakata : APT02_003不具合対応 Float 範囲ﾁｪｯｸ追加(S) */
				if( dDataDummy != 0.0 && 
				    (float)fabs(dDataDummy) < FLT_MIN || (float)fabs(dDataDummy) > FLT_MAX ) {
					dData = 0;
				} else {
/* 2001.08.31 add by S.Nakata : APT02_003不具合対応 Float 範囲ﾁｪｯｸ追加(E) */
					dData = (float)dDataDummy;
				}
#else /*OS9000*/
				dData = (double)((double)fData * dProp + dOfst);
				if( !ppNR->nKetaMask ){
					if(_finite(dData))
						nInt = PNLInt( dData, nInt );
				}
#endif /*OS9000*/
				nInt++;
				if(nDec>0) nInt++;	// 小数点付き
				if( ppNR->nZeroSuppress == 1 )
					_stprintf(szString,("%%0%d.%df"),nInt+nDec,nDec);
				else
					_stprintf(szString,("%%%d.%df"),nInt+nDec,nDec);
				if( ppNR->nKetaMask && nSelect == 0 ){
					dDataDummy = dData;
					dDataDummy = dDataDummy / dDispUpper;
					if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
					else dDataDummy = ceil( dDataDummy );
					dDataDummy = dData - dDataDummy * dDispUpper;
					dData=dDataDummy;
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
								-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
					
					//表示する桁にあわせて繰り上げを行う。
   					dData = PARTSCMN_AdvanceNumber(dData,nDec);

					_stprintf(pszStringDisp,szStr,dData);

					IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
					_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
					_tcscat(pszStringDisp,szUnit);
				}else{
#ifdef _LINUX
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
								-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
					
					//表示する桁にあわせて繰り上げを行う。
   					dData = PARTSCMN_AdvanceNumber(dData,nDec);

					_stprintf(pszStringDisp,szStr,dData);

					IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
					_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
					_tcscat(pszStringDisp,szUnit);
				}
			}
			break;
		case NUM_SIZE_BCD_SHORT:	// 3:bcd short
			{
				WORD wBCD;
				short nBin,fErr,nData;
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifdef V101_NORMAL
				nDec=0;
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
				IPSSIsNumrData( pnnrSelNum, (void*)&wBCD );
				nBin = PNLConvBcd2Bin(wBCD,nSign,nCardinal,&fErr,ppNR->nInt);
				if(fErr){
					if(nSign) nInt++;		// 00.11.25 K.Konomi Bldと桁数をあわせる
#ifdef _LINUX
{
					TCHAR	cWk[2] = { '#', '\0' };
					pszStringDisp[0] = '\0';
					for( i = 0; i < nInt; i++ ){
						_tcscat( pszStringDisp,cWk);
					}
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifndef V1_NORMAL
					TCHAR	cWk2[2] = { '.', '\0' };
					if(nDec > 0) _tcscat( pszStringDisp,cWk2);
					for( i = 0; i < nDec; i++ ){
						_tcscat( pszStringDisp,cWk);
					}
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
}
#else /*OS9000*/
					_tcscpy(pszStringDisp,_T(""));
					for( i = 0; i < nInt; i++ ){
						_tcscat( pszStringDisp,TEXT("#"));
					}
#endif /*OS9000*/
					return FALSE;
				}
				if( nSelect == 0 ){
					dDispUpper = pow( (double)10,(int)(ppNR->nInt) );
				}
				*dRawVal = (double)nBin;
				dData = (double)((double)nBin * dProp + dOfst);		// 倍率＆オフセット
				if( ppNR->nKetaMask && nSelect == 0 && fabs(dData) >= dDispUpper){	// 00.12.4 K.Konomi 負の時の桁チェック処理のため
					dDataDummy = dData;
					dDataDummy = dDataDummy / dDispUpper;
					if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
					else dDataDummy = ceil( dDataDummy );
					dDataDummy = dData - dDataDummy * dDispUpper;
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifdef V101_NORMAL
					nData = (short)dDataDummy;
#else
					nData = (short)dDataDummy;
					dData = dDataDummy;
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
					if(nSign) nInt++;		// 00.10.27 K.Konomi Bldと桁数をあわせる
					switch(nCardinal & 0xe){
						case 0:				/* dec */
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifdef V101_NORMAL
							if( ppNR->nZeroSuppress == 1){
								_stprintf(szString,TEXT("%%0%dd"),nInt);
							}else{
								_stprintf(szString,TEXT("%%%dd"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,(long)nData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,(long)nData);
#endif /* _LINUX */
#else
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
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
   					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

							IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
							_tcscat(pszStringDisp,szUnit);
							break;
						case 2:				/* hex */
							if( ppNR->nZeroSuppress == 1){
								_stprintf(szString,("%%0%dX"),nInt);
							}else{
								_stprintf(szString,("%%%dX"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,(long)nData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,(long)nData);
#endif /* _LINUX */
							_tcscat(pszStringDisp,szUnit);
							break;
						case 4:				/* oct */
							if( ppNR->nZeroSuppress == 1){
								_stprintf(szString,("%%0%do"),nInt);
							}else{
								_stprintf(szString,("%%%do"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,(long)nData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,(long)nData);
#endif /* _LINUX */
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
							}
							pszStringDisp[i]=0;
							_tcscat(pszStringDisp,szUnit);
							}
							break;
					}
				}else{
					nData = (short)dData;
					nInt = PNLInt( dData, nInt );
					if(nSign) nInt++;		// 00.10.27 K.Konomi Bldと桁数をあわせる
					switch(nCardinal & 0xe){
						case 0:				/* dec */
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifdef V101_NORMAL
						if( ppNR->nZeroSuppress == 1 ){
							_stprintf(szString,TEXT("%%0%dd"),nInt);
						}else{
							_stprintf(szString,TEXT("%%%dd"),nInt);
						}
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						_stprintf(pszStringDisp,szStr,(long)nData);
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,(long)nData);
#endif /* _LINUX */
#else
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
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						
						//表示する桁にあわせて繰り上げを行う。
   					    dData = PARTSCMN_AdvanceNumber(dData,nDec);

						_stprintf(pszStringDisp,szStr,dData);

						IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
						_tcscat(pszStringDisp,szUnit);
						break;
						case 2:				/* hex */
							if( ppNR->nZeroSuppress == 1){
								_stprintf(szString,("%%0%dX"),nInt);
							}else{
								_stprintf(szString,("%%%dX"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,(long)nData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,(long)nData);
#endif /* _LINUX */
							_tcscat(pszStringDisp,szUnit);
							break;
						case 4:				/* oct */
							if( ppNR->nZeroSuppress == 1){
								_stprintf(szString,("%%0%do"),nInt);
							}else{
								_stprintf(szString,("%%%do"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,(long)nData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,(long)nData);
#endif /* _LINUX */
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
								}
								pszStringDisp[i]=0;
								_tcscat(pszStringDisp,szUnit);
							}
							break;
					}
				}
			}
			break;
		case NUM_SIZE_BCD_LONG:		// 4:bcd long
			{
				unsigned long ulBCD;
				long lBin,lData;
				short fErr;
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifdef V101_NORMAL
				nDec=0;
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
				IPSSIsNumrData( pnnrSelNum, (void*)&ulBCD );
/* 2001.08.23 mod by S.Nakata : 数値とあわせる */
#ifdef OS9000				
				lBin = IPSSConvDBcd2Bin(ulBCD,nSign,nCardinal,&fErr,ppNR->nInt);
#else
				lBin = PNLConvDBcd2Bin(ulBCD,nSign,nCardinal,&fErr,ppNR->nInt);
#endif
				if(fErr){
					if(nSign) nInt++;		// 00.11.25 K.Konomi Bldと桁数をあわせる
#ifdef _LINUX
{
					TCHAR	cWk[2] = { '#', '\0' };
					pszStringDisp[0] = '\0';
					for( i = 0; i < nInt; i++ ){
						_tcscat( pszStringDisp,cWk);
					}
/* 2001.09.01 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifndef V1_NORMAL
					TCHAR	cWk2[2] = { '.', '\0' };
					if(nDec > 0) _tcscat( pszStringDisp,cWk2);
					for( i = 0; i < nDec; i++ ){
						_tcscat( pszStringDisp,cWk);
					}
#endif
/* 2001.09.01 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
}
#else /*OS9000*/
					_tcscpy(pszStringDisp,_T(""));
					for( i = 0; i < nInt; i++ ){
						_tcscat( pszStringDisp,TEXT("#"));
					}
#endif /*OS9000*/
					*dResultVal = 0.0;
					return FALSE;
				}
				if( nSelect == 0 ){
					dDispUpper = pow( (double)10,(int)(ppNR->nInt) );
				}
				*dRawVal = (double)lBin;
				dData = (double)((double)lBin * dProp + dOfst);		// 倍率＆オフセット
				if( ppNR->nKetaMask && nSelect == 0 && fabs(dData) >= dDispUpper){	// 00.12.4 K.Konomi 負の時の桁チェック処理のため
					dDataDummy = dData;
					dDataDummy = dDataDummy / dDispUpper;
					if( dDataDummy >= 0 ) dDataDummy = floor( dDataDummy );
					else dDataDummy = ceil( dDataDummy );
					dDataDummy = dData - dDataDummy * dDispUpper;
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifdef V101_NORMAL
					lData = (long)dDataDummy;
#else
					lData = (long)dDataDummy;
					dData = dDataDummy;
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
					if(nSign) nInt++;		// 00.10.27 K.Konomi Bldと桁数をあわせる
					switch(nCardinal & 0xe){
						case 0:				/* dec */
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifdef V101_NORMAL
							if( ppNR->nZeroSuppress == 1 ){
								_stprintf(szString,TEXT("%%0%dd"),nInt);
							}else{
								_stprintf(szString,TEXT("%%%dd"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,lData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,lData);
#endif /* _LINUX */
#else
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
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
   					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

							IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
#endif
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (E) */
							_tcscat(pszStringDisp,szUnit);
							break;
						case 2:				/* hex */
							if( ppNR->nZeroSuppress == 1){
								_stprintf(szString,("%%0%dX"),nInt);
							}else{
								_stprintf(szString,("%%%dX"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,lData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,lData);
#endif /* _LINUX */
							_tcscat(pszStringDisp,szUnit);
							break;
						case 4:				/* oct */
							if( ppNR->nZeroSuppress == 1){
								_stprintf(szString,("%%0%do"),nInt);
							}else{
								_stprintf(szString,("%%%do"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,lData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,lData);
#endif /* _LINUX */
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
							}
							pszStringDisp[i]=0;
							_tcscat(pszStringDisp,szUnit);
							}
							break;
					}
				}else{
					lData = (long)dData;
					nInt = PNLInt( dData, nInt );
					if(nSign) nInt++;		// 00.10.27 K.Konomi Bldと桁数をあわせる
					switch(nCardinal & 0xe){
						case 0:				/* dec */
/* 2001.08.22 mod by S.Nakata : V1.2 BCD小数点対応 (S) */
#ifdef V101_NORMAL
							if( ppNR->nZeroSuppress == 1 ){
								_stprintf(szString,TEXT("%%0%dd"),nInt);
							}else{
								_stprintf(szString,TEXT("%%%dd"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,lData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,lData);
#endif /* _LINUX */
#else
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
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							
							//表示する桁にあわせて繰り上げを行う。
   					        dData = PARTSCMN_AdvanceNumber(dData,nDec);

							_stprintf(pszStringDisp,szStr,dData);

							IPSSModifyNumberDigit(dData,pszStringDisp);//APT11-031 桁・符号表示を補正する
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,dData);
#endif /* _LINUX */
#endif
							_tcscat(pszStringDisp,szUnit);
							break;
						case 2:				/* hex */
							if( ppNR->nZeroSuppress == 1){
								_stprintf(szString,("%%0%dX"),nInt);
							}else{
								_stprintf(szString,("%%%dX"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,lData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,lData);
#endif /* _LINUX */
							_tcscat(pszStringDisp,szUnit);
							break;
						case 4:				/* oct */
							if( ppNR->nZeroSuppress == 1){
								_stprintf(szString,("%%0%do"),nInt);
							}else{
								_stprintf(szString,("%%%do"),nInt);
							}
#ifdef _LINUX
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
										-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
							_stprintf(pszStringDisp,szStr,lData);
#else /* _LINUX */
							_stprintf(pszStringDisp,szString,lData);
#endif /* _LINUX */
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
							}
							pszStringDisp[i]=0;
							_tcscat(pszStringDisp,szUnit);
							}
							break;
					}
				}
			}
			break; 
		case NUM_SIZE_OB_SHORT:		// OCT/BIN (short)
			{
				WORD wData,wBit;
				int i,j;
				unsigned long ulData;
				IPSSIsNumrData( pnnrSelNum, (void*)&wData );
				*dRawVal = (double)wData;
				dData = (double)((double)wData * dProp + dOfst);
				if( nCardinal == 0 ){ // OCT
					if( nSelect == 0 ){
						dDispUpper = pow( (double)8,(int)(ppNR->nInt) );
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
						dData=dDataDummy;
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						_stprintf(pszStringDisp,szStr,(unsigned long)dData,szUnit);
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif /* _LINUX */
					}else{
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						_stprintf(pszStringDisp,szStr,(unsigned long)dData,szUnit);
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif /* _LINUX */
					}
				} else {			  // BIN
					ulData = (unsigned long)dData;
					for(i=0,j=0,wBit=0x8000;wBit!=0;i++,wBit>>=1){
						pszStringDisp[i] = '0'+((ulData & wBit)? 1:0);
						j++;
					}
					pszStringDisp[i]=0;
					_tcscat(pszStringDisp,szUnit);
				}
			}
			break;
		case NUM_SIZE_OB_LONG:		// OCT/BIN (long)
			{
				unsigned long ulData,ulBit;
				int i,j;
				IPSSIsNumrData( pnnrSelNum, (void*)&ulData );
				*dRawVal = (double)ulData;
				dData = (double)((double)ulData * dProp + dOfst);
				if( nCardinal == 0 ){ // OCT
					if( nSelect == 0 ){
						dDispUpper = pow( (double)8,(int)(ppNR->nInt) );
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
						dData=dDataDummy;
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						_stprintf(pszStringDisp,szStr,(unsigned long)dData,szUnit);
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif /* _LINUX */
					}else{
#ifdef _LINUX
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szString,
									-1, (LPSTR)szStr, STRING_MAX_CHAR + 2, NULL, NULL);
						_stprintf(pszStringDisp,szStr,(unsigned long)dData,szUnit);
#else /* _LINUX */
						_stprintf(pszStringDisp,szString,(unsigned long)dData,szUnit);
#endif /* _LINUX */
					}
				} else {			  // BIN
#ifdef	SAKAUE_2000_10_13
					ulData = (unsigned long)dData;
#else	/* SAKAUE_2000_10_13 */
					_stprintf(pszStringDisp,("%lf"),dData);
					_stscanf(pszStringDisp,("%ld"),&ulData);
#endif	/* SAKAUE_2000_10_13 */
					
					for(i=0,j=0,ulBit=0x80000000;ulBit!=0;i++,ulBit>>=1){
						pszStringDisp[i] = '0'+((ulData & ulBit)? 1:0);
						j++;
					}
					pszStringDisp[i]=0;
					_tcscat(pszStringDisp,szUnit);
				}
			}
			break;
	}
	*dResultVal = dData;
	for( i = 0; i < (int)_tcslen(pszStringDisp); i++ ){
		if( pszStringDisp[i] == TEXT('-') && i != 0 ){
			pszStringDisp[0] = TEXT('-');
			if( ppNR->nZeroSuppress )
				pszStringDisp[i] = TEXT('0');
			else
				pszStringDisp[i] = TEXT(' ');
		}
	}
	return(TRUE);
}

//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   サムロータリ部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	SUM_IPPIOnRefresh
*/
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

	/* [NSV700] 2007.01.26 反転色フリッカ以外は無処理 */
	if( IPSSGetFlickerType( pHandle, partsData->wFlickerIndex ) != FLICKER_REVERSECOLOR ){
		return TRUE;
	}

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

//
// 分類		:	ボタン表示
//
// 機能		:	ボタン描画
//
// 返り値	:	正常終了した場合はＴＲＵＥを返す
//
// 機能説明	:	動画設定で設定したデータに基づいて描画する。
//
// 作成日	:	'99.02.10
//
// 作成者	:	K.Konomi
//
static void DrawPlusMinus( HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *rBounds, short nUpDown, short nUpDownColor )
{
	long nWidth,nHeight;
	long nBar;

	nWidth = rBounds->right - rBounds->left;
	nHeight = rBounds->bottom - rBounds->top;
	
	if(nWidth > nHeight)
		nBar = nHeight / 2;
	else
		nBar = nWidth / 2;

	//影の描画
	/* XXX */
	pen_color( agsGS, 255-nUpDownColor );
	move_to( agsGS, (short)(rBounds->left + (nWidth-nBar)/2),  (short)(rBounds->top + nHeight/2+1) );
	line_to( agsGS, (short)(rBounds->right - (nWidth-nBar)/2), (short)(rBounds->top + nHeight/2+1) );

	if( nUpDown == 1 ){
		move_to( agsGS, (short)(rBounds->left + nWidth/2+1), (short)(rBounds->top + (nHeight-nBar)/2) );
		line_to( agsGS, (short)(rBounds->left + nWidth/2+1), (short)(rBounds->bottom - (nHeight-nBar)/2) );
	}

	//描画
#ifdef _LINUX
	if ( nUpDownColor > 253 ) nUpDownColor = 15;
#endif /*OS9000*/
	/* XXX */
	pen_color( agsGS, nUpDownColor );
	move_to( agsGS, (short)(rBounds->left + (nWidth-nBar)/2), (short)(rBounds->top + nHeight/2) );
	line_to( agsGS, (short)(rBounds->right - (nWidth-nBar)/2), (short)(rBounds->top + nHeight/2) );

	if( nUpDown == 1 ){
		move_to( agsGS, (short)(rBounds->left + nWidth/2), (short)(rBounds->top + (nHeight-nBar)/2) );
		line_to( agsGS, (short)(rBounds->left + nWidth/2), (short)(rBounds->bottom - (nHeight-nBar)/2) );
	}
}

/**
 * サムロータリスイッチの描画を行う関数です。\n
 * ＋、－ボタンおよび、数値の描画を行う。
 * @param void   *pHandle \n
 *         I: 部品ハンドルのポインタ  \n
 * @param HWND hWnd \n
 *         I:   ウィンドウハンドル\n
 * @param AGSWINDOW_SYS *agsGS \n
 *         I: 描画用構造体  \n
 * @param RECT *rBounds \n
 *         I: 変換描画矩形座標の構造体  \n
 * @param short nType \n
 *         I: 0:中の表示のみ 1:全部表示  \n
 * @param short nMainColor \n
 *         I: ＋－ﾎﾞﾀﾝ塗り潰し色  \n
 * @param short nULColor \n
 *         I: 立体右上色  \n
 * @param short nLRColor \n
 *         I: 立体右下色  \n
 * @param short nUpDown \n
 *         I: ＋－位置(0:－上＋下、1:＋上－下)  \n
 * @param short nUpDownColor \n
 *         I: ＋－描画色  \n
 * @param IPSS_CAPTION *pCaption \n
 *         I: 文字情報  \n
 * @param LPCTSTR pszString \n
 *         I: 描画文字列  \n
 * @return void \n
 * @see DrawParts()\n
 * @note 2003.07.17 V5.0でボタンサイズ変更\n
 * @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す
*/
/* XXX */
static void IPSSDrawSumRotaly( 
	void *pHandle,
	HWND hWnd,				// ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
	AGSWINDOW_SYS *agsGS,	// 描画用構造体
	RECT *rBounds,			// 描画矩形
	short nType,			// 0:中の表示のみ 1:全部表示
	short nMainColor,		// ＋－ﾎﾞﾀﾝ塗り潰し色
	short nULColor,			// 立体右上色
	short nLRColor,			// 立体右下色
	short nUpDown,			// ＋－位置(0:－上＋下、1:＋上－下)
	short nUpDownColor,		// ＋－描画色
	IPSS_CAPTION *pCaption,	// 文字情報
	LPCTSTR pszString )		// 描画文字列
{
	RECT rBox,rDummy,rFrame;
	rect rClip;
	double nWidth,nHeight;
	long lLen;
	int i,nSign,nCurLang;
	TCHAR szString[3];
	PPARTS_STRUCT_RUN pDat;
	szString[1] = '\0';

	IPSSGetMyFrame( pHandle, &rFrame );		// 00.11.4 K.Konomi 追加

	lLen = _tcslen( pszString );
	TRACE0(("IPSSDrawSumRotaly ( lLen=%ld )\n", lLen));
	if(lLen == 0) {
		/// 数値の長さが０バイトの場合、＋／１及び、数値を描画しない
		return;
	}
	
	nWidth = (rBounds->right - rBounds->left)/lLen;
	// 2003.07.18 NSV5 機能改善 +,-ﾎﾞﾀﾝをVer5以上は部品高さの１／３にする
	if( IPSSGetVersionInfo(pHandle) < 0x500 ) {
		// Ver5以下のデータは、これまでどおり
		nHeight = (rBounds->bottom - rBounds->top)/4;
	} else {
		// Ver5以上のデータは、大きくする
		nHeight = (rBounds->bottom - rBounds->top)/3;
	}
	pDat = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);
	nSign = pDat->nSign;
	if(pDat->nType >= NUM_SIZE_OB_SHORT || (pDat->nType <= NUM_SIZE_LONG && pDat->nCardinal==1))
 		nSign = 0;		// hex,oct,binは符号無し

	nCurLang = IPSSGetCurrentLanguage(pHandle);

#ifdef _LINUX
	if(nType == 0){	// 00.12.2 K.Konomi 数値部のみのリフレッシュ時も矩形の背景部は描く
		rect r;
		set_rect(&r,rBounds->left,(short int)(rBounds->top+nHeight),rBounds->right,(short int)(rBounds->bottom-nHeight));
		draw_rect(agsGS,&r,nMainColor,nMainColor,nMainColor,0,agsREP);
	}
#endif

	/// 数値の長さ分描画する
	for( i = 0; i < lLen; i++ ){
		
		/// ＋／－の描画は、全体描画時に描画する
		if( nType == 1 ){
			rBox.left = rBounds->left + (long)(nWidth*i)+1;
			rBox.top = rBounds->top+1;
			rBox.right = rBounds->left + (long)(nWidth*(i+1))-1;
			rBox.bottom = rBounds->top+(long)nHeight-1;
			if( wincmn->getcResolution() != 'Q' ){
				//5インチ系以外
				IPSSDrawBox(pHandle,hWnd,agsGS,&rBox,&rDummy,IPSS_RECT1, -1,-1, 2, nULColor, nLRColor, -1);
			}else{
				//5インチ系
				IPSSDrawBox(pHandle,hWnd,agsGS,&rBox,&rDummy,IPSS_RECT1, -1,-1, 1, nULColor, nLRColor, -1);
			}
			if( pszString[i] == TEXT('+') || pszString[i] == TEXT('-') || ( pszString[i] >= TEXT('0') && pszString[i] <= TEXT('9')) || 
					( pszString[i] >= TEXT('A') && pszString[i] <= TEXT('F') ) || ( pszString[i] >= TEXT('a') && pszString[i] <= TEXT('f') ) || 
					pszString[i] == TEXT(' ') || pszString[i] == TEXT('#')){	// 00.12.15 K.Konomi #の時も表示
				if(rFrame.left || rFrame.top || rFrame.right || rFrame.bottom){		// 00.11.4 K.Konomi Frame内ならばきちんとクリップ
					rClip = agsGS->agsUser.cliprect;
					IPSSDispClip( pHandle, agsGS, &rFrame );
				}
				if(nUpDown == 0)
					DrawPlusMinus( hWnd, agsGS, &rBox, 0, nUpDownColor );
				else
					DrawPlusMinus( hWnd, agsGS, &rBox, 1, nUpDownColor );
				if(rFrame.left || rFrame.top || rFrame.right || rFrame.bottom){		// 00.11.4 K.Konomi Frame内ならばきちんとクリップ
					clip_rect(agsGS,&rClip);
				}
			} 
			rBox.left = rBounds->left + (long)(nWidth*i)+1;
			rBox.top = rBounds->bottom-(long)nHeight+1;
			rBox.right = rBounds->left + (long)(nWidth*(i+1))-1;
			rBox.bottom = rBounds->bottom-1;
			if( wincmn->getcResolution() != 'Q' ){
				//5インチ系以外
				IPSSDrawBox(pHandle,hWnd,agsGS,&rBox,&rDummy,IPSS_RECT1, -1,-1, 2, nULColor, nLRColor, -1);
			}else{
				//5インチ系
				IPSSDrawBox(pHandle,hWnd,agsGS,&rBox,&rDummy,IPSS_RECT1, -1,-1, 1, nULColor, nLRColor, -1);
			}
			if( pszString[i] == TEXT('+') || pszString[i] == TEXT('-') || ( pszString[i] >= TEXT('0') && pszString[i] <= TEXT('9')) || 
					( pszString[i] >= TEXT('A') && pszString[i] <= TEXT('F') ) || ( pszString[i] >= TEXT('a') && pszString[i] <= TEXT('f') ) || 
					pszString[i] == TEXT(' ') || pszString[i] == TEXT('#')){	// 00.12.15 K.Konomi #の時も表示
				if(rFrame.left || rFrame.top || rFrame.right || rFrame.bottom){		// 00.11.4 K.Konomi Frame内ならばきちんとクリップ
					rClip = agsGS->agsUser.cliprect;
					IPSSDispClip( pHandle, agsGS, &rFrame );
				}
				if(nUpDown == 0)
					DrawPlusMinus( hWnd, agsGS, &rBox, 1, nUpDownColor );
				else
					DrawPlusMinus( hWnd, agsGS, &rBox, 0, nUpDownColor );
				if(rFrame.left || rFrame.top || rFrame.right || rFrame.bottom){		// 00.11.4 K.Konomi Frame内ならばきちんとクリップ
					clip_rect(agsGS,&rClip);
				}
			} 
		}
		
		/// 数値を描画する
		rBox.left = rBounds->left + (long)(nWidth*i)+1;
		rBox.top = rBounds->top+(long)nHeight+1;
		rBox.right = rBounds->left + (long)(nWidth*(i+1))-1;
		rBox.bottom = rBounds->bottom-(long)nHeight-1;
/*KIMURA 2000/10/16 サイズX:20 Y:50にすると表示がはみ出す start*/
		if( rBox.left > rBox.right ) rBox.right = rBox.left+1;
		if( rBox.top > rBox.bottom ) rBox.bottom = rBox.top+1;
/*KIMURA 2000/10/16 サイズX:20 Y:50にすると表示がはみ出す end*/

		IPSSDrawBox(pHandle,hWnd,agsGS,&rBox,&rDummy,IPSS_RECT1, nMainColor, nMainColor, 1, nLRColor, nULColor, -1);
		
		if(i==0 && nSign && pszString[i] != '-') {
#ifdef _LINUX
			_stprintf( szString, ("+") );
#else /*OS9000*/
			_tcscpy(szString,_T("+"));
#endif /*OS9000*/
		} else {
			_stprintf(szString,("%c"),pszString[i]);
		}
		TRACE0(("Data(%d) = %c\n", i, pszString[i]));

#ifdef _LINUX
		IPSSDrawCaptionEx2( pHandle, hWnd, agsGS, &rDummy, pCaption, szString ,&pDat->nFontNum[nCurLang], nMainColor);
#else /*OS9000*/
		if( pCaption->font.nFontPoint & 0x8000 ){		// if raster
			IPSSDrawCaption( pHandle, hWnd, agsGS, &rDummy, pCaption, szString );
		}else{
			// todo 1.
			IPSSDrawCaptionEx( pHandle, hWnd, agsGS, &rDummy, pCaption, szString ,&pDat->nFontNum[nCurLang], nMainColor );
		}
#endif
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   サムロータリ部品の描画を行なう\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see SUM_IPPIOnRefresh()
* @todo 1. [NSV810] 性能改善：モニタ完了してなくても背景のみ先に描画させる
* @todo 2. 2009.01.16 [NSV820] APT08-066 +/-表示がされない場合がある不具合修正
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
		partsData->nChangeFactor = 0;			//	変化フラグOFF
	}
	
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 1 )
		return TRUE;
	// 値が無効か、値が非表示(0)の時に非表示
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 ){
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
		partsData->nDispAll = 1;				//  次回は全部表示 2000.11.28
		return TRUE;							//	非表示
	}
	//	表示チェック
	if( IPSSIsNumrValid(&partsData->numrData) == 0 ){
		partsData->nNotDisped = 1;
#ifdef _LINUX /*１回目の表示処理のときにここでエラーになる状態への対応 01/07 */
		partsData->nChangeFactor = 1;
#endif /*OS9000*/
#ifdef APT_NORMAL
		/// NSV8以前は、以下の処理実行せずに戻し次回の更新描画時値が有効になったら描画処理実行していた。
		return TRUE;	//  表示データ用 が無効のとき
#else  // APT_NORMAL
		/// NSV8以降は、値が無効でも数値以外の描画処理実行するように変更。
		/// 通信の結果がNGでも描画させる
		;
#endif // APT_NORMAL
	}
	if( IPSSIsNumrValid(&partsData->numrUnit) == 0 ){
		partsData->nNotDisped = 1;
		return TRUE;	//  単位データ用 が無効のとき
	}
	if( IPSSIsNumrValid(&partsData->numrBackCol) == 0 ){
		partsData->nNotDisped = 1;
		return TRUE;	//  背景色が無効のとき
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	{//	変更箇所描画
		return TRUE;							//	変更なし
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );

	partsData->nDisp = 1;				//	表示中
	// 	ユーザ部品描画
	if(partsData->szLibName[0]){
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSDispClip(pHandle,agsGS,&rectFrame);
		}
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)partsData->szLibName,IPPI_REFRESH_DRAW);
	}

	// デフォルトの処理
	if( iRet == 1 ){
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );

		//	描画実行
		PPARTS_STRUCT_RUN pDat;
		PPANEL_CAPTION2 pCap;
		RECT *r;
		RECT Inside;			// 内接の矩形
		HWND hWnd;
		short nType;			// 描画タイプ 
		short nMainColor;		// メインカラー (-1:描画なし)
		short nSubColor;		// サブカラー (-1:描画なし)
		short nFrameSize;		// 枠の幅 
		short nUpperLeftColor;	// 左上描画色 (-1:描画なし)
		short nLowerRightColor;	// 右下描画色 (-1:描画なし)
		short nEdgeColor;		// 縁描画色 (-1:描画なし)
		IPSS_CAPTION Caption;	// 文字属性
		int nCurLang;
		WORD wData;				// ＳＭＥＭデータ
		double dResultVal;
		double dUnder=0.0,dUpper=0.0;
		double dRawVal;
		int nRet;
		short fErr=0;
		BOOL bLocked = FALSE;
		int nHeight;

		hWnd = ((PIPPI_DRAW_PARTS)lParam)->hWnd;
		r = &((PIPPI_DRAW_PARTS)lParam)->r;

		pDat = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);

		// 文字属性
		pCap = pDat->pCaption;
		nCurLang = IPSSGetCurrentLanguage(pHandle);
		Caption.nCaptionAttrH = pCap[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
		Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
		Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
		Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
		memcpy( &Caption.font, &pCap[ nCurLang ].font, sizeof( PANEL_FONT ) );	//  フォント情報 
    
		nType = IPSS_RECT1;							// 矩形 
		nFrameSize = pDat->nOutlineSize;			// 枠の幅 
		nSubColor = -1;								// サブカラー (-1:描画なし)
		nUpperLeftColor =  pDat->bOutlineCol[0];	//  0:左と上 1:右と下 
		nLowerRightColor =  pDat->bOutlineCol[1];	//  0:左と上 1:右と下 

		// 数値色間接指定
		if( pDat->bIndirectFCol == 1 ){
			if (IPSSIsNumrSet(&pDat->numrCol)){
				IPSSIsNumrData(&pDat->numrCol,&wData);
				Caption.font.bFontColor = (unsigned char)wData;
			}
		}
		// メインカラー間接指定
		if( pDat->bBackCol == 1 ) {
			nMainColor=partsData->nBackCol;
			if (IPSSIsNumrSet(&pDat->numrBackCol)){
				IPSSIsNumrData( &pDat->numrBackCol, (void*)&wData );
				nMainColor = wData;
			}
			if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
				//	描画領域をクリップ
				IPSSDispClip(pHandle,agsGS,&rectFrame);
			}
		} else {
			nMainColor=-1;
			if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
				IPSSDispClip(pHandle,agsGS,&rectFrame);
#ifdef _LINUX	// 00.10.18 K.Konomi 塗りつぶし無しの時はここでロック
				GsLockDctx( agsGS, 1, r->left, r->top, r->right-r->left, r->bottom-r->top );
				bLocked = TRUE;
#endif
				IPSSDispBack( pHandle, &rBounds, &rectFrame);	// 背景を描く
				//	重なっている部分を再描画
				/// todo . 2009/11/06 補正はしない！！！
//				rBounds.left--;
//				rBounds.top--;
//				rBounds.right++;
//				rBounds.bottom++;
				partsData->nOverlap = 2;
				IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
				partsData->nOverlap = 0;
				if(rectFrame.left || rectFrame.right || rectFrame.top || rectFrame.bottom){
					IPSSDispClip(pHandle,agsGS,&rectFrame);		// 00.10.28 K.Konomi Frame内では再度クリップ
				}
			}
		}

		if( pDat->nOutline )
			nEdgeColor =  pDat->bOutlineCol[2];			//  枠の縁取り色
		else
			nEdgeColor =  -1;

#ifndef APT_NORMAL
		/// todo 1. [NSV810] 画面切替向上の対策
		if( IPSSIsNumrValid(&partsData->numrData) == 0 ){
			;						// 数字非表示
		}else{
#endif
			//	フォーマットに従い文字列作成 (単位変換も実行)
			pDat->nKetaMask = 1;
#ifdef _LINUX
			nRet = SUM_NumStringFromNumber(pHandle, 0, szNum, NULL,&dRawVal,&dResultVal);
#else /*OS9000*/
			nRet = NumStringFromNumber(pHandle, 0, szNum, NULL,&dRawVal,&dResultVal);
#endif /*OS9000*/

#ifndef APT_NORMAL
		}
#endif

		/// 更新描画時は、数値描画のみ
		/// ※数値描画のみの条件（更新描画＋更新要素がON＋非表示（モニタ値無効）＋背景塗潰＋ベース＋全描画フラグOFF）
#ifdef _LINUX
		if( wParam ==IPPI_REFRESH_CHANGED && nChangeFactor && !pDat->nNotDisped && pDat->bBackCol &&	// 外枠を描き直さずに数字のみ描く
		    !IPSSPopupOpened(pHandle) && pDat->nDispAll==0 ){
#else
		if( wParam ==IPPI_REFRESH_CHANGED && nChangeFactor && !pDat->nNotDisped && pDat->bBackCol){		// 外枠を描き直さずに数字のみ描く
#endif
			IPSSDrawBox( pHandle, 
						((PIPPI_DRAW_PARTS)lParam)->hWnd,				// ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
						NULL,	// 描画用構造体
						r,					// 描画矩形
						&Inside,
						nType,
						nMainColor,		// ＋－ﾎﾞﾀﾝ塗り潰し色
						-1,
						pDat->nOutlineSize,
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
#ifdef _LINUX
			// lock-unlockは部品単位で行う 2000.10.18
			// 2003.07.24 NSV5 機能改善 +,-ﾎﾞﾀﾝをVer5以上は部品高さの１／３にする
			if( IPSSGetVersionInfo(pHandle) < 0x500 ) {
				// Ver5以下のデータは、これまでどおり
				nHeight = (Inside.bottom - Inside.top)/4;
			} else {
				// Ver5以上のデータは、大きくする
				nHeight = (Inside.bottom - Inside.top)/3;
			}
			if(Inside.bottom-Inside.top-nHeight*2-2 > 0){		// 00.10.31 K.Konomi ロック範囲修正
				GsLockDctx( agsGS, 1, Inside.left, Inside.top+nHeight+1, Inside.right-Inside.left, Inside.bottom-Inside.top-nHeight*2-2 );
				bLocked = TRUE;
			}
#endif
			IPSSDrawSumRotaly( 
				pHandle,
				((PIPPI_DRAW_PARTS)lParam)->hWnd,		// ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
				agsGS,				// 描画用構造体
				&Inside,			// 描画矩形
				0,					// 数値部のみ描画
				nMainColor,			// ＋－ﾎﾞﾀﾝ塗り潰し色
				nUpperLeftColor,	// 立体右上色
				nLowerRightColor,	// 立体右下色
				pDat->nBtnPos,		// ＋－位置(0:－上＋下、1:＋上－下)
				255,				// ＋－描画色
				&Caption,			// 文字情報
				szNum );			// 描画文字列
		}else{
#ifdef _LINUX
			// lock-unlockは部品単位で行う 2000.10.18
			if(pDat->bBackCol || (pDat->bBackCol==0 && wParam ==IPPI_REFRESH_OVERLAP)){	// 00.10.30 K.Konomi条件追加
				GsLockDctx( agsGS, 1, r->left, r->top, r->right-r->left, r->bottom-r->top );
				bLocked = TRUE;
			}
#endif
			IPSSDrawBox( pHandle, 
						((PIPPI_DRAW_PARTS)lParam)->hWnd,				// ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
						agsGS,	// 描画用構造体
						r,					// 描画矩形
						&Inside,
						nType,
						nMainColor,		// ＋－ﾎﾞﾀﾝ塗り潰し色
						-1,
						pDat->nOutlineSize,
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
			IPSSDrawSumRotaly( 
				pHandle,
				((PIPPI_DRAW_PARTS)lParam)->hWnd,				// ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
				agsGS,				// 描画用構造体
				&Inside,			// 描画矩形
				1,					// 全体描画
				nMainColor,			// ＋－ﾎﾞﾀﾝ塗り潰し色
				nUpperLeftColor,	// 立体右上色
				nLowerRightColor,	// 立体右下色
				pDat->nBtnPos,		// ＋－位置(0:－上＋下、1:＋上－下)
				255,				// ＋－描画色
				&Caption,			// 文字情報
				szNum );			// 描画文字列
		}
		pDat->nDigit = (short)_tcslen(szNum);	// 2000.2.16

#ifdef _LINUX
		if(bLocked){
			RECT rFrame;
			IPSSGetMyFrame( pHandle, &rFrame );
			if(rFrame.left || rFrame.top || rFrame.right || rFrame.bottom){		// 00.10.18 K.Konomi Frameないならばきちんとクリップして転送
				rect rClip,rClip1;
				rClip = agsGS->agsUser.cliprect;
				IPSSStartClip( pHandle, agsGS, &agsGS->agsUser.rectClip,&rClip1 );	// 00.12.7 K.Konomi Clipのかけ方を変更
				GsUnlockDctx( agsGS );
				clip_rect(agsGS,&rClip);
			} else {
				// lock-unlockは部品単位で行う 2000.07.05
				GsUnlockDctx( agsGS );
			}
		}
#endif
		//	重なっている部分を再描画(自分より上層にいる部品のみ描画)
		if ( wParam == IPPI_REFRESH_CHANGED){	//	変更箇所描画
			pDat->nNotDisped = 0;
			pDat->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,pidpDraw->lDispIndex);
			pDat->nOverlap = 0;
		}
		    	
		//	フリッカ中ならフリッカ描画
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(partsData->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) == 1){
			partsData->nDispAll = 0;
			partsData->nChanged = 1;
		}
#endif
		//2001/07/27 t.baba 追加 (アドレス表示改善) start
 		if(IPSSGetCaptionMode(pHandle)){			//アドレス表示モードの判定

 			TCHAR szWork[SZ_ADD_STRING];					//アドレス文字列格納用
 			IPSSChangeDeviceString(pHandle,&partsData->addressData,szWork,sizeof(szWork));		//アドレス文字列を取得
 																					//アドレス文字列のサイズ情報引数を追加 2008.01.28

#ifdef _LINUX
			GsUnlockDctx( agsGS );				/*アドレス表示のため描画制限をはずす*/
#endif

			IPSSDrawAddress( ((IPPI_DRAW_PARTS*)lParam)->hWnd,	//	ウィンドウハンドル
 							agsGS,								//	GENIFA描画ハンドル
				 			r,							//	描画矩形
				 			szWork);							//	アドレス文字列

		}
		//2001/07/27 t.baba 追加end

    	if ( partsData->nBlink == 1 )	{//  1:フリッカON
			FlickerParts( pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult);
	   	}
		    	
	} // 意味のない条件 if( iRet == 1 )･･･
		
	partsData->nDisp = 0;				//	表示中でない
		
	/// todo 2. APT08-066 数値／+/-描画していないので、次回全体描画させる
	if ( wParam == IPPI_REFRESH_CHANGED && partsData->nDigit == 0 ){
		partsData->nDispAll = 1;
	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.11.28 */
	} else if ( wParam != IPPI_REFRESH_OVERLAP ){
		partsData->nDispAll = 0;
	}

	return TRUE;
}

#ifdef _LINUX
BOOL SUM_IPPIOnRefresh(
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
			bFlag = FlickerParts(pHandle, wParam, lParam, pResult );
			break;
	}
	return bFlag;
}
