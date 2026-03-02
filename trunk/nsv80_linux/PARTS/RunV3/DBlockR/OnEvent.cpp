//	@(h) OnEvent.cpp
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
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void SetCursorInoutMode( void *pHandle,	short nFlg );

extern int NumStringFromNumber(void *pHandle, int nSelect, TCHAR *pszStringDisp, PNUM_NUM_RUN pnnrThis,double *dRawVal,double *dResultVal,int nColumn);
extern short ConvNumType(short nDataType);
extern void DBT_GetButtonRect(void *pHandle, RECT& R, RECT& RBar, int nKind );
extern void DBT_GetHButtonRect(void *pHandle, RECT& R, RECT& RBar, int nKind );
extern void DBT_GetNumRunData(PDBLK_NUM pNum,NUM_NUM_RUN *numr,PPARTS_STRUCT_RUN partsData,long lData,double dData);
extern int PNLDblkNumberFromString(void *pHandle, PPARTS_STRUCT_RUN ppNR,_TCHAR *pszStringInp,PNUM_NUM numInp,int nColumn);

#define RECORD_SELECT	100

// 2000.2.16 追加
static int PNLConvBin2Bcd(WORD *wData,short nSign,short nFlag)
{
	WORD w,val,n[4];
	short s,nSignData;
	int i;

	// [SAKAUE_2000_10_06]
	// [10000以上はBCDとは認められないのでエラー終了する]
	if(nSign==0 && *wData >= 10000) return -1;		// 00.10.21 K.Konomi unsignedの時のみ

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
// 2000.2.16 追加
static int PNLConvDBin2Bcd(ULONG *ulData,short nSign,short nFlag)
{
	ULONG w,val,n[8];
	long s,nSignData;
	int i;

	// [SAKAUE_2000_10_06]
	// [100000000以上はDBCDとは認められないのでエラー終了する]
	if(nSign==0 && *ulData >= 100000000) return -1;		// 00.10.21 K.Konomi unsignedの時のみ

	nSignData = 1;
	if(nSign){
		s = (long)*ulData;
		if(s < 0){
			nSignData = -1;
			w = (ULONG)(s*(-1));
		} else {
			w = (ULONG)s;
		}
	} else {
		w = *ulData;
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
			*ulData = val | 0x80000000;
		} else {	// 上位４ビットがsign
			if(val & 0xf0000000) return -1;		// error
			*ulData = val | 0xf0000000;
		}
	} else {
		*ulData = val;
	}
	return 0;
}
static void GetRangeString(void *pHandle,int nSel,TCHAR *szBuf,PPARTS_STRUCT_RUN ppNR,int nColumn)
{
	double dRawVal,dResultVal;
	PDBLK_NUM pNum;
	unsigned short nType,nSign,nCardinal;
	NUM_NUM_RUN numr;
	double dVal;
	BOOL fSet;
	pNum = ppNR->pField[nColumn].dataField.pNum;
	nType = pNum->nType;
	nCardinal = pNum->nCardinal;
	nSign = ConvNumType(pNum->nDataType);
	short nDecFlag=1;

	/* 10進数以外の場合はnDecFlag=0とする→固定値の場合はDouble型で処理する */
	/* [注意]Cardinalだけでは10進数がどうか判断できない！ */
	if( (nCardinal!=CARDINAL_10 ) &&							/* 10進数ではない */
		(nSign==0) &&											/* 符号無し       */
		((nType==NUM_SIZE_SHORT) || (nType==NUM_SIZE_LONG)) ){	/* UINT or UDINT  */
		nDecFlag = 0;	/* この時は16進数 */
	}
	if( (nType==NUM_SIZE_OB_SHORT) || (nType==NUM_SIZE_OB_LONG) ){	/* OCT or BIN */
		nDecFlag = 0;	/* この時は2or8進数 */
	}

	if(nSel == 1){		// upper
		if(!pNum->nInpUpperFg || ppNR->pnumrUVal[nColumn].nType<=TYPE_DOUBLE){
			/* APT03-022 上限値が直値の場合はDOUBLE型なので格納形式を合わせる */
			if( (ppNR->pnumrUVal[nColumn].nType==TYPE_DOUBLE) && (nDecFlag==1) ){
				nType = NUM_SIZE_DOUBLE;		// 2003.07.30 DOUBLE型で処理させるように変更
			}
			if(!pNum->nInpUpperFg || ppNR->pnumrUVal[nColumn].nType==TYPE_NON){
				fSet = FALSE;
			} else {
				fSet = TRUE;
				dVal = IPSSIsNumrDouble(&ppNR->pnumrUVal[nColumn]);	// 上限値固定値はdoubleで格納されている
			}
			switch(nType){
			case NUM_SIZE_SHORT: /* short */
				if(nCardinal == 0 ){ /* 10進 */
					if(nSign == 0){ /* 符号なし */
						if( pNum->nDec == 0 ){
							numr.nType = TYPE_WORD;
							if(fSet)
								numr.data.wData = (WORD)dVal;
							else
								numr.data.wData = 0xffff;
						}else{
							if(fSet){
								numr.nType = TYPE_DOUBLE;
								numr.data.dData = dVal;
							}else{
								numr.nType = TYPE_WORD;
								numr.data.wData = 0xffff;
							}
						}
					} else {
						if( pNum->nDec == 0 ){
							numr.nType = TYPE_SHORT;
							if(fSet)
								numr.data.wData = (short)dVal;
							else
								numr.data.wData = 32767;
						}else{
							if(fSet){
								numr.nType = TYPE_DOUBLE;
								numr.data.dData = dVal;
							}else{
								numr.nType = TYPE_SHORT;
								numr.data.wData = 32767;
							}
						}
					}
				} else {	/* 16進 */
 					numr.nType = TYPE_WORD;
					if(fSet){
						numr.data.wData = (WORD)dVal;
					} else {
						// [SAKAUE_2000_10_06]
						// [符号あり／なしのチェックを追加する]
						if(nSign == 0)	// 符号なし
							numr.data.wData = 0xffff;
						else
							numr.data.wData = 0x7fff;
					}
				}
				break;
			case NUM_SIZE_LONG: /* long */
				if(nCardinal == 0 ){ /* 10進 */
					if(nSign == 0){ /* 符号なし */
						if( pNum->nDec == 0 ){
							numr.nType = TYPE_ULONG;
							if(fSet)
								numr.data.ulData = (ULONG)dVal;
							else
								numr.data.ulData = 0xffffffff;
						}else{
							if(fSet){
								numr.nType = TYPE_DOUBLE;
								numr.data.dData = dVal;
							}else{
								numr.nType = TYPE_ULONG;
								numr.data.ulData = 0xffffffff;
							}
						}
					} else {
						if( pNum->nDec == 0 ){
							numr.nType = TYPE_LONG;
							if(fSet)
								numr.data.lData = (long)dVal;
							else
								numr.data.ulData = 0x7fffffff;
						}else{
							if(fSet){
								numr.nType = TYPE_DOUBLE;
								numr.data.dData = dVal;
							}else{
								numr.nType = TYPE_LONG;
								numr.data.ulData = 0x7fffffff;
							}
						}
					}
				} else {	/* 16進 */
					numr.nType = TYPE_ULONG;
					if(fSet){
						numr.data.ulData = (ULONG)dVal;
					} else {
						// [SAKAUE_2000_10_06]
						// [符号あり／なしのチェックを追加する]
						if(nSign == 0)	// 符号なし
							numr.data.ulData = 0xffffffff;
						else
							numr.data.ulData = 0x7fffffff;
					}
				}
				break;
			case NUM_SIZE_FLOAT: /* float */
				if(fSet){
					numr.nType = TYPE_DOUBLE;
					numr.data.dData = dVal;
				}else {
#ifdef _LINUX
					szBuf[0] = '\0';
#else /*_LINUX*/
					_tcscpy(szBuf,_T(""));
#endif /*_LINUX*/
					return;
				}
				break;
			case NUM_SIZE_BCD_SHORT:
				if(nSign == 0){ // 符号なし
					numr.nType = TYPE_WORD;
					if(fSet)
						numr.data.wData = (WORD)dVal;
					else
						numr.data.wData = 0x9999;
				} else {
					numr.nType = TYPE_WORD;
					if(fSet){
						numr.data.sData = (short)dVal;		// 2000.2.16
					} else {
						if((nCardinal & 1)==0)		/* BCD1 */// 2000.2.8 Bugfix
							numr.data.wData = 0x9999;
						else
							numr.data.wData = 0x7999;
					}
				}
//				if(fSet){	// 2000.2.16
				if(fSet && pNum->addressUVal.nType<=TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接指定は変換不要
					if(PNLConvBin2Bcd(&numr.data.wData,nSign,nCardinal) < 0){
#ifdef _LINUX
						_stprintf(szBuf,("####"));
#else /*_LINUX*/
						_tcscpy(szBuf,_T("####"));
#endif /*_LINUX*/
						return;
					}
				}
				break;
			case NUM_SIZE_BCD_LONG:
				if(nSign == 0){ // 符号なし
					numr.nType = TYPE_ULONG;
					if(fSet)
						numr.data.ulData = (ULONG)dVal;
					else
						numr.data.ulData = 0x99999999;
				} else {
					numr.nType = TYPE_ULONG;
					if(fSet){
						numr.data.lData = (long)dVal;		// 2000.2.16
					} else {
						if((nCardinal & 1)==0)		/* BCD1 */// 2000.2.8 Bugfix
							numr.data.ulData = 0x99999999;
						else
							numr.data.ulData = 0x79999999;
					}
				}
				if(fSet && pNum->addressUVal.nType<=TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接指定は変換不要
					if(PNLConvDBin2Bcd(&numr.data.ulData,nSign,nCardinal) < 0){
#ifdef _LINUX
						_stprintf(szBuf,("########"));
#else /*_LINUX*/
						_tcscpy(szBuf,_T("########"));
#endif /*_LINUX*/
						return;
					}
				}
				break;
			case NUM_SIZE_OB_SHORT:		/* OCT/BIN short */
				numr.nType = TYPE_WORD;
				if(fSet){
					numr.data.wData = (WORD)dVal;
				} else {
					// [SAKAUE_2000_10_06]
					// [符号あり／なしのチェックを追加する]
					if(nSign == 0)	// 符号なし
						numr.data.wData = 0xffff;
					else
						numr.data.wData = 0x7fff;
				}
				break;
			case NUM_SIZE_OB_LONG: /* OCT/BIN long */
				numr.nType = TYPE_ULONG;
				if(fSet){
					numr.data.ulData = (ULONG)dVal;
				} else {
					// [SAKAUE_2000_10_06]
					// [符号あり／なしのチェックを追加する]
					if(nSign == 0)	// 符号なし
						numr.data.ulData = 0xffffffff;
					else
						numr.data.ulData = 0x7fffffff;
				}
				break;
			case NUM_SIZE_DOUBLE:	// 2003.07.30 Double型追加
				if(fSet){
					numr.nType = TYPE_DOUBLE;
					numr.data.dData = dVal;
				}else {
#ifdef _LINUX
					_stprintf(szBuf,(""));
#else /* _LINUX */
					_tcscpy(szBuf,_T(""));
#endif /* _LINUX */
					return;
				}
				break;
			}
			// 指定の上下限値を文字列に変換する
			numr.nValid = 1;
			NumStringFromNumber(pHandle, (!fSet && pNum->nUnitCheck)? 4:3,szBuf, &numr,&dRawVal,&dResultVal,nColumn);
			return;
		}
	}
	if(nSel == 2){		// lower
		if(!pNum->nInpUnderFg || ppNR->pnumrLVal[nColumn].nType<=TYPE_DOUBLE){
			/* APT03-022 下限値が直値の場合はDOUBLE型なので格納形式を合わせる */
			if( (ppNR->pnumrUVal[nColumn].nType==TYPE_DOUBLE) && (nDecFlag==1) ){
				nType = NUM_SIZE_DOUBLE;		// 2003.07.30 DOUBLE型で処理させるように変更
			}
			if(!pNum->nInpUnderFg || ppNR->pnumrLVal[nColumn].nType==TYPE_NON){
				fSet = FALSE;
			} else {
				fSet = TRUE;
				dVal = IPSSIsNumrDouble(&ppNR->pnumrLVal[nColumn]);	// 上限値固定値はdoubleで格納されている			}
			}
			switch(nType){
			case NUM_SIZE_SHORT: /* short */
				if(nCardinal == 0 ){ // 10進
					if(nSign == 0){ // 符号なし
						if( pNum->nDec == 0 ){
							numr.nType = TYPE_WORD;
							if(fSet)
								numr.data.wData = (WORD)dVal;
							else
								numr.data.wData = 0;
						}else{
							if(fSet){
								numr.nType = TYPE_DOUBLE;
								numr.data.dData = dVal;
							}else{
								numr.nType = TYPE_WORD;
								numr.data.wData = 0;
							}
						}
					} else {
						if( pNum->nDec == 0 ){
							numr.nType = TYPE_SHORT;
							if(fSet)
								numr.data.wData = (short)dVal;
							else
								numr.data.wData = (WORD)-32768;
						}else{
							if(fSet){
								numr.nType = TYPE_DOUBLE;
								numr.data.dData = dVal;
							}else{
								numr.nType = TYPE_SHORT;
								numr.data.wData = (WORD)-32768;
							}
						}
					}
				} else {	/* 16進 */
					numr.nType = TYPE_WORD;
					if(fSet){
						numr.data.wData = (WORD)dVal;
					} else {
						// [SAKAUE_2000_10_06]
						// [符号あり／なしのチェックを追加する]
						if(nSign == 0)	// 符号なし
							numr.data.wData = 0;
						else
							numr.data.wData = 0x8000;
					}
				}
				break;
			case NUM_SIZE_LONG: /* long */
				if(nCardinal == 0 ){ /* 10進 */
					if(nSign == 0){ /* 符号なし */
						if( pNum->nDec == 0 ){
							numr.nType = TYPE_ULONG;
							if(fSet)
								numr.data.ulData = (ULONG)dVal;
							else
								numr.data.ulData = 0;
						}else{
							if(fSet){
								numr.nType = TYPE_DOUBLE;
								numr.data.dData = dVal;
							}else{
								numr.nType = TYPE_ULONG;
								numr.data.ulData = 0;
							}
						}
					} else {
						if( pNum->nDec == 0 ){
							numr.nType = TYPE_LONG;
							if(fSet)
								numr.data.lData = (long)dVal;
							else
								numr.data.ulData = 0x80000000;
						}else{
							if(fSet){
								numr.nType = TYPE_DOUBLE;
								numr.data.dData = dVal;
							}else{
								numr.nType = TYPE_LONG;
								numr.data.ulData = 0x80000000;
							}
						}
					}
				} else {	/* 16進 */
					numr.nType = TYPE_ULONG;
					if(fSet){
						numr.data.ulData = (ULONG)dVal;
					} else {
						// [SAKAUE_2000_10_06]
						// [符号あり／なしのチェックを追加する]
						if(nSign == 0)	// 符号なし
							numr.data.ulData = 0;
						else
							numr.data.ulData = 0x80000000;
					}
				}
				break;
			case NUM_SIZE_FLOAT: /* float -> Dblockではdouble */
				if(fSet){
					numr.nType = TYPE_DOUBLE;
					numr.data.dData = dVal;
				}else {
#ifdef _LINUX
					szBuf[0] = '\0';
#else /*_LINUX*/
					_tcscpy(szBuf,_T(""));
#endif /*_LINUX*/
					return;
				}
				break;
			case NUM_SIZE_BCD_SHORT:
				if(nSign == 0){ // 符号なし
					numr.nType = TYPE_WORD;
					if(fSet)
						numr.data.wData = (WORD)dVal;
					else
						numr.data.wData = 0;
				} else {
					numr.nType = TYPE_WORD;
					if(fSet){
						numr.data.sData = (short)dVal;		// 2000.2.16
					} else
						numr.data.wData = 0xf999;
				}
				if(fSet && pNum->addressLVal.nType<=TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接指定は変換不要
					if(PNLConvBin2Bcd(&numr.data.wData,nSign,nCardinal) < 0){
#ifdef _LINUX
						_stprintf(szBuf,("####"));
#else /*_LINUX*/
						_tcscpy(szBuf,_T("####"));
#endif /*_LINUX*/
						return;
					}
				}
				break;
			case NUM_SIZE_BCD_LONG:
				if(nSign == 0){ /* 符号なし */
					numr.nType = TYPE_ULONG;
					if(fSet)
						numr.data.ulData = (ULONG)dVal;
					else
						numr.data.ulData = 0;
				} else {
					numr.nType = TYPE_ULONG;
					if(fSet){
						numr.data.lData = (long)dVal;		// 2000.2.16
					} else
						numr.data.ulData = 0xf9999999;
				}
				if(fSet && pNum->addressLVal.nType<=TYPE_DOUBLE){	// 00.11.2 K.Konomi 間接指定は変換不要
					if(PNLConvDBin2Bcd(&numr.data.ulData,nSign,nCardinal) < 0){
#ifdef _LINUX
						_stprintf(szBuf,("########"));
#else /*_LINUX*/
						_tcscpy(szBuf,_T("########"));
#endif /*_LINUX*/
						return;
					}
				}
				break;
			case NUM_SIZE_OB_SHORT: /* OCT/BIN short */
				numr.nType = TYPE_WORD;
				if(fSet){
					numr.data.wData = (WORD)dVal;
				} else {
					if(nSign == 0)	// 符号なし
						numr.data.wData = 0;
					else
						numr.data.wData = 0x8000;
				}
				break;
			case NUM_SIZE_OB_LONG: /* OCT/BIN long */
				numr.nType = TYPE_ULONG;
				if(fSet){
					numr.data.ulData = (ULONG)dVal;
				} else {
					if(nSign == 0)	// 符号なし
						numr.data.ulData = 0;
					else
						numr.data.ulData = 0x80000000;
				}
				break;
			case NUM_SIZE_DOUBLE:	// 2003.07.30 Double型追加
				if(fSet){
					numr.nType = TYPE_DOUBLE;
					numr.data.dData = dVal;
				}else {
#ifdef _LINUX
					_stprintf(szBuf,(""));
#else /* _LINUX */
					_tcscpy(szBuf,_T(""));
#endif /* _LINUX */
					return;
				}
				break;
			}
			// 指定の上下限値を文字列に変換する
			numr.nValid = 1;
			NumStringFromNumber(pHandle, (!fSet && pNum->nUnitCheck)? 14:13,szBuf, &numr,&dRawVal,&dResultVal,nColumn);	// 2000.2.9
			return;
		}
	}
	// 指定の上下限値を文字列に変換する
	NumStringFromNumber(pHandle, nSel,szBuf, NULL,&dRawVal,&dResultVal,nColumn);
}
static void ConvRect(RECT *r,rect *rr)
{
	rr->Xmin = (short)r->left;
	rr->Xmax = (short)r->right;
	rr->Ymin = (short)r->top;
	rr->Ymax = (short)r->bottom;
}
static int CheckDBtblEvent(
			void* pHandle,	//(i)部品ハンドル
			int *nPosX,		//(o)DBlock列位置
			int *nPosY)		//(o)DBlock行位置
{
	short nEdgeSize;
	rect rInside,rDraw;
	WORD wX,wY;
	RECT rBounds,rectFrame,rBar,rUpDown;
	PPARTS_STRUCT_RUN partsData = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );
	point pt;
	short lang;
	int Width,Height,IconHeight,nIconFlag,nIcon,nMaxField,x,y,nOffset;

	if(partsData->ppFieldAttributes == NULL) return 0;	// 2000.2.7 Bugfix  No data

	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSGetMousePosition( pHandle,&wX,&wY);

	pt.X = wX;
	pt.Y = wY;

	nEdgeSize = partsData->nOutlineSize + partsData->nOutline*2;
	rInside.Xmin = (short)(rBounds.left + rectFrame.left + nEdgeSize);
	rInside.Ymin = (short)(rBounds.top + rectFrame.top + nEdgeSize);
	rInside.Xmax = (short)(rBounds.right + rectFrame.left - nEdgeSize);
	rInside.Ymax = (short)(rBounds.bottom + rectFrame.top - nEdgeSize);

	lang = IPSSGetCurrentLanguage( pHandle );

	nIconFlag = partsData->nIconLdCsv || partsData->nIconSvCsv || partsData->nIconWr || partsData->nIconRd ||
					partsData->nIconAddRec || partsData->nIconDelRec;
	Width = rInside.Xmax - rInside.Xmin - (partsData->nDispScroll ? partsData->nBarWidth : 0) - 1;
	Height = rInside.Ymax - rInside.Ymin - ((partsData->nDispScroll2 || nIconFlag) ? partsData->nButtonHeight2 : 0) - 1;
	nMaxField = (partsData->n3D)? partsData->nFieldLf:(partsData->nField+1);
	nOffset = (partsData->n3D)? 1:2;
	for(y = 0; y <= partsData->nDispRec; y++) {
		rDraw.Xmin = rInside.Xmin;
		for(x = 0; x <= nMaxField; x++) {
			rDraw.Ymin = rInside.Ymin + (Height / (partsData->nDispRec + 1)) * y;
			rDraw.Ymax = rDraw.Ymin + (Height / (partsData->nDispRec + 1));
			if(x == nOffset-1) {			/* label */
				if(partsData->n3D){
					rDraw.Xmax = rDraw.Xmin +
							partsData->ppFieldAttributes3d[lang][0].nCaptionWidth;
				} else {
					rDraw.Xmax = rDraw.Xmin +
							partsData->ppFieldAttributes[lang][0].nCaptionWidth;
					/* APT20-314 フィールド幅が０の場合は非表示とする 2002.02.12 T.Shimizu */
					if ( partsData->ppFieldAttributes[lang][0].nCaptionWidth == 0 ){
						continue;
					}
				}
			} else if(x == 0){			/* index no. */
				rDraw.Xmax = rDraw.Xmin+partsData->nIndexWidth;
			} else {				/* dataの列 */
				/* APT20-208 最後のフィールドを表示していたらこのレコードは終わり 2002.01.29 T.Shimizu */
				if(!partsData->n3D){
					if ( x + partsData->lTopX > nMaxField ){
						break;
					}
				}

				/* APT20-314 フィールド幅が０の場合は非表示とする 2002.02.12 T.Shimizu */
				if ( partsData->ppFieldAttributes[lang][x - nOffset+partsData->lTopX+1].nCaptionWidth == 0 ){
					continue;
				}

				rDraw.Xmax = rDraw.Xmin + partsData->ppFieldAttributes[lang][x - nOffset+partsData->lTopX+1].nCaptionWidth;
			}
			// セルがはみ出す場合はサイズを縮める
			if(rDraw.Xmax > rInside.Xmin+Width) rDraw.Xmax = rInside.Xmin+Width;
			if(rDraw.Xmin >= rInside.Xmax) break;
			if(rDraw.Xmax - rDraw.Xmin < 16) break;		/* 小さすぎる */
			if( point_in_rect(&pt, &rDraw) ){
				if(x < nOffset)
					*nPosX = x-nOffset+1;
				else
					*nPosX = x-nOffset+1+partsData->lTopX;
				*nPosY = y;
				if(!partsData->n3D && y+partsData->lTop > partsData->pFile->lRecordCnt)
					return 0;		/* no record */
				return RECORD_SELECT;
			}
			// 次のセルの左端は、今のセルの右端になる
			rDraw.Xmin = rDraw.Xmax;
		}
	}
	IconHeight=partsData->nButtonHeight2;
	rDraw.Ymin=rInside.Ymax-IconHeight;
	rDraw.Ymax=rInside.Ymax;
	nIcon = 0;
	if(partsData->nDispScroll2) {
		if(partsData->nOneLineScroll2){		/* left one scroll */
			nIcon++;
		}
		if(partsData->nMultiLineScroll2){	/* left multi scroll */
			nIcon++;
		}
	}

/* APT20CB-016 アイコンよりスクロールボタンを先にチェックするように修正 2002.03.16 T.Shimizu(S) */
	/* 横scroll */
	if( partsData->nDispScroll2){
		rBar.left = rInside.Xmin;
		rBar.right = rInside.Xmax - (partsData->nDispScroll ? partsData->nBarWidth : 0) + 1;
		rBar.top = rInside.Ymax - partsData->nButtonHeight2 + 1;
		rBar.bottom = rInside.Ymax;
		if(rBar.top < rInside.Ymin) rBar.top = rInside.Ymin;

		if( partsData->nOneLineScroll2 ){
			DBT_GetHButtonRect( pHandle, rUpDown, rBar, UPARROW );
			ConvRect(&rUpDown,&rDraw);
			if( point_in_rect(&pt, &rDraw) ) return 1;
			DBT_GetHButtonRect( pHandle, rUpDown, rBar, DOWNARROW );
			ConvRect(&rUpDown,&rDraw);
			if( point_in_rect(&pt, &rDraw) ) return 2;
		}
		if( partsData->nMultiLineScroll2 ){
			DBT_GetHButtonRect( pHandle, rUpDown, rBar, DOUBLEUPARROW );
			ConvRect(&rUpDown,&rDraw);
			if( point_in_rect(&pt, &rDraw) ) return 3;
			DBT_GetHButtonRect( pHandle, rUpDown, rBar, DOUBLEDOWNARROW );
			ConvRect(&rUpDown,&rDraw);
			if( point_in_rect(&pt, &rDraw) ) return 4;
		}
	}
	/* 縦scroll */
	if( partsData->nDispScroll ){
		rBar.left = rInside.Xmax - partsData->nBarWidth;
		rBar.right = rInside.Xmax;
		rBar.top = rInside.Ymin;
		rBar.bottom = rInside.Ymax;

		if( partsData->nOneLineScroll ){
			DBT_GetButtonRect( pHandle, rUpDown, rBar, UPARROW );
			ConvRect(&rUpDown,&rDraw);
			if( point_in_rect(&pt, &rDraw) ) return 5;
			DBT_GetButtonRect( pHandle, rUpDown, rBar, DOWNARROW );
			ConvRect(&rUpDown,&rDraw);
			if( point_in_rect(&pt, &rDraw) ) return 6;
		}
		if( partsData->nMultiLineScroll ){
			DBT_GetButtonRect( pHandle, rUpDown, rBar, DOUBLEUPARROW );
			ConvRect(&rUpDown,&rDraw);
			if( point_in_rect(&pt, &rDraw) ) return 7;
			DBT_GetButtonRect( pHandle, rUpDown, rBar, DOUBLEDOWNARROW );
			ConvRect(&rUpDown,&rDraw);
			if( point_in_rect(&pt, &rDraw) ) return 8;
		}
	}
/* APT20CB-016 アイコンよりスクロールボタンを先にチェックするように修正 2002.03.16 T.Shimizu(E) */

	// Icon button check
// APT20-494 Ｙ座標を元の値に戻す 2002.03.19 add by S.Nakata
	rDraw.Ymin=rInside.Ymax-IconHeight;
	rDraw.Ymax=rInside.Ymax;
	if( partsData->nIconLdCsv){
		rDraw.Xmin=rInside.Xmin+nIcon*partsData->nBarWidth2;
		rDraw.Xmax=rInside.Xmin+(nIcon+1)*partsData->nBarWidth2;
		/* APT20-510 表示範囲外はEvent処理しない 2002.03.22 T.Shimizu */
		if ( rInside.Xmax < rDraw.Xmax ) return(0);
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( partsData->nDispScroll &&
			 rInside.Xmax < rDraw.Xmax+partsData->nBarWidth ) return(0);
		if( point_in_rect(&pt, &rDraw) ) return 10;
		nIcon++;
	}
	if( partsData->nIconSvCsv){
		rDraw.Xmin=rInside.Xmin+nIcon*partsData->nBarWidth2;
		rDraw.Xmax=rInside.Xmin+(nIcon+1)*partsData->nBarWidth2;
		/* APT20-510 表示範囲外はEvent処理しない 2002.03.22 T.Shimizu */
		if ( rInside.Xmax < rDraw.Xmax ) return(0);
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( partsData->nDispScroll &&
			 rInside.Xmax < rDraw.Xmax+partsData->nBarWidth ) return(0);
		if( point_in_rect(&pt, &rDraw) ) return 11;
		nIcon++;
	}
	if( partsData->nIconWr){
		rDraw.Xmin=rInside.Xmin+nIcon*partsData->nBarWidth2;
		rDraw.Xmax=rInside.Xmin+(nIcon+1)*partsData->nBarWidth2;
		/* APT20-510 表示範囲外はEvent処理しない 2002.03.22 T.Shimizu */
		if ( rInside.Xmax < rDraw.Xmax ) return(0);
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( partsData->nDispScroll &&
			 rInside.Xmax < rDraw.Xmax+partsData->nBarWidth ) return(0);
		if( point_in_rect(&pt, &rDraw) ) return 12;
		nIcon++;
	}
	if( partsData->nIconRd){
		rDraw.Xmin=rInside.Xmin+nIcon*partsData->nBarWidth2;
		rDraw.Xmax=rInside.Xmin+(nIcon+1)*partsData->nBarWidth2;
		/* APT20-510 表示範囲外はEvent処理しない 2002.03.22 T.Shimizu */
		if ( rInside.Xmax < rDraw.Xmax ) return(0);
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( partsData->nDispScroll &&
			 rInside.Xmax < rDraw.Xmax+partsData->nBarWidth ) return(0);
		if( point_in_rect(&pt, &rDraw) ) return 13;
		nIcon++;
	}
	if( partsData->nIconAddRec){
		rDraw.Xmin=rInside.Xmin+nIcon*partsData->nBarWidth2;
		rDraw.Xmax=rInside.Xmin+(nIcon+1)*partsData->nBarWidth2;
		/* APT20-510 表示範囲外はEvent処理しない 2002.03.22 T.Shimizu */
		if ( rInside.Xmax < rDraw.Xmax ) return(0);
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( partsData->nDispScroll &&
			 rInside.Xmax < rDraw.Xmax+partsData->nBarWidth ) return(0);
		if( point_in_rect(&pt, &rDraw) ) return 14;
		nIcon++;
	}
	if( partsData->nIconDelRec){
		rDraw.Xmin=rInside.Xmin+nIcon*partsData->nBarWidth2;
		rDraw.Xmax=rInside.Xmin+(nIcon+1)*partsData->nBarWidth2;
		/* APT20-510 表示範囲外はEvent処理しない 2002.03.22 T.Shimizu */
		if ( rInside.Xmax < rDraw.Xmax ) return(0);
		/* APT20CB-069 縦スクロールバーにアイコンがはみ出す件対策 2002.04.09 T.Shimzu */
		if ( partsData->nDispScroll &&
			 rInside.Xmax < rDraw.Xmax+partsData->nBarWidth ) return(0);
		if( point_in_rect(&pt, &rDraw) ) return 15;
		nIcon++;
	}

/* *************************************************** */
/* APT20CB-016                                         */
/* アイコンよりスクロールボタンを先にチェックするため  */
/* スクロールボタンチェックを上に移動                  */
/* 2002.03.16 T.Shimizu                                */
/* *************************************************** */

	return 0;
}


//////////////////////////////////////////////////////////////////////////////
/**
* データブロック部品のタッチイベントを処理する\n
* - スクロールイベントの処理\n
* - アイコンイベントの処理\n
*
* @param void	*pHandle	I:ハンドル \n
* @param int	iEvent		I:グループ番号\n
*
* @return	なし
*
* @note 2005.04.28 : [WinRun]NS本体同様のCSVの読み／書き先指定に対応
*
* @todo 1.	2005.05.10 [WinRun] タイトルバー用リソースID取得
*
*/
static void DoEventOperation(
			void* pHandle,	//(i)部品ハンドル
			int iEvent,		//(i)event type
			BOOL bFromParts,
			void* lParam )
{
	PPARTS_STRUCT_RUN partsData = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );
	int nOff,iRet,nFieldSize;
	char *pBuf;
	BOOL bChanged = FALSE;
	long lCurrent;
	int		nMesRet;	// メッセージボックスからの戻り値 2001.08.16
	TCHAR	szTit[16];
	TCHAR	szMes[64];
	TCHAR	szWork[64];
	char	cWork[64];

	/* APT20-547 スクロール時に非表示フィールドを考慮する 2002.03.28 T.Shimizu */
	short	lang = IPSSGetCurrentLanguage( pHandle );
	short	i;
	int		nFieldCnt;
	long	lTopXwk;

	PIPPI_SCROLL_INFO	pScrollInfo = NULL;

	nFieldSize = (partsData->n3D)? (partsData->nFieldLf):(partsData->nField);
	nFieldCnt  = nFieldSize;	/* APT20-547 フィールド数保持 */
	switch(iEvent){
	case 1:			/* left one scroll */
/* APT20-547 スクロール時に非表示フィールドを考慮する 2002.03.28 T.Shimizu */
		lTopXwk = partsData->lTopX;
		for( i=0 ; i<1 ; ){
			if(lTopXwk == 0) return;
			lTopXwk--;
			if(partsData->ppFieldAttributes[lang][lTopXwk+1].nCaptionWidth==0) continue;
			i++;
		}
		partsData->lTopX = lTopXwk;

		partsData->nChanged = 1;
		IPSSReadAndDraw(pHandle);
		break;
	case 2:			/* right one scroll */
/* APT20-547 スクロール時に非表示フィールドを考慮する 2002.03.28 T.Shimizu */
		lTopXwk = partsData->lTopX;
		for( i=0 ; i<1 ; ){
			if(lTopXwk+partsData->nDispColumn >= nFieldSize){
				if(partsData->nDispColumn <= 1){
					return;
				}
			}
			lTopXwk++;
			if(partsData->ppFieldAttributes[lang][lTopXwk+1].nCaptionWidth==0) continue;
			i++;
		}
		/* スクロール後表示するものがあるかチェックする */
		for( i=(short)(lTopXwk+1) ; i<nFieldCnt+1 ; i++ ){
			if(partsData->ppFieldAttributes[lang][i].nCaptionWidth!=0) break;
		}
		if ( i==nFieldCnt+1 ){
			return;
		}
		partsData->lTopX = lTopXwk;

		partsData->nChanged = 1;
		IPSSReadAndDraw(pHandle);
		break;
	case 3:			/* left multi scroll */
		nFieldSize = partsData->nDispColumn;
		if(partsData->lTopX == 0) return;
		if( bFromParts ){
			pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
			if( pScrollInfo->wType == 0 ){
				nOff = nFieldSize;
			}else if( pScrollInfo->wType == 1 ){
				nOff = (nFieldSize+1)/2;
			}else{
				nOff = pScrollInfo->wValue;
			}
		}else{
			if(partsData->nScrollType2==0){
				nOff = nFieldSize;
			}else if(partsData->nScrollType2==1){
				nOff = (nFieldSize+1)/2;
			}else{
				nOff = partsData->wScrollSize2;
			}
		}
/* APT20-547 スクロール時に非表示フィールドを考慮する 2002.03.28 T.Shimizu */
		lTopXwk = partsData->lTopX;
		for( i=0 ; i<nOff ; ){
			if(lTopXwk == 0){
				if( i==0 ){
					return;
				} else {
					break;
				}
			}
			lTopXwk--;
			if(partsData->ppFieldAttributes[lang][lTopXwk+1].nCaptionWidth==0) continue;
			i++;
		}
		partsData->lTopX = lTopXwk;

		partsData->nChanged = 1;
		IPSSReadAndDraw(pHandle);
		break;
	case 4:			/* right multi scroll */
		if(partsData->lTopX+partsData->nDispColumn >= nFieldSize) return;
		nFieldSize = partsData->nDispColumn;
		if( bFromParts ){
			pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
			if( pScrollInfo->wType == 0 ){
				nOff = nFieldSize;
			}else if( pScrollInfo->wType == 1 ){
				nOff = (nFieldSize+1)/2;
			}else{
				nOff = pScrollInfo->wValue;
			}
		}else{
			if(partsData->nScrollType2==0){
				nOff = nFieldSize;
			}else if(partsData->nScrollType2==1){
				nOff = (nFieldSize+1)/2;
			}else{
				nOff = partsData->wScrollSize2;
			}
		}
/* APT20-547 スクロール時に非表示フィールドを考慮する 2002.03.28 T.Shimizu */
		lTopXwk = partsData->lTopX;
		for( i=0 ; i<nOff ; ){
			if(lTopXwk >= nFieldCnt){
				return;
			}
			lTopXwk++;
			if(partsData->ppFieldAttributes[lang][lTopXwk+1].nCaptionWidth==0) continue;
			i++;
		}
		/* スクロール後表示するものがあるかチェックする */
		for( i=(short)(partsData->lTopX+1) ; i<nFieldCnt+1 ; i++ ){
			if(partsData->ppFieldAttributes[lang][i].nCaptionWidth!=0) break;
		}
		if ( i==nFieldCnt+1 ){
			return;
		}
		partsData->lTopX = lTopXwk;

		partsData->nChanged = 1;
		IPSSReadAndDraw(pHandle);
		break;
	case 5:			/* up one scroll */
		if(partsData->lTop == 0) return;
		partsData->lTop--;
		partsData->nChanged = 1;
		IPSSReadAndDraw(pHandle);
		break;
	case 6:			/* down one scroll */
		if(partsData->lTop+partsData->nDispRec >= partsData->pFile->lRecordCnt) return;
		partsData->lTop++;
		partsData->nChanged = 1;
		IPSSReadAndDraw(pHandle);
		break;
	case 7:			/* up multi scroll */
		if(partsData->lTop == 0) return;
		if( bFromParts ){
			pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
			if( pScrollInfo->wType == 0 ){
				nOff = partsData->nDispRec;
			}else if( pScrollInfo->wType == 1 ){
				nOff = partsData->nDispRec/2;
			}else{
				nOff = pScrollInfo->wValue;
			}
		}else{
			if(partsData->nScrollType==0){
				nOff = partsData->nDispRec;
			}else if(partsData->nScrollType==1){
				nOff = partsData->nDispRec/2;
			}else{
				nOff = partsData->wScrollSize;
			}
		}
		partsData->lTop -= nOff;
		if(partsData->lTop < 0) partsData->lTop = 0;
		partsData->nChanged = 1;
		IPSSReadAndDraw(pHandle);
		break;
	case 8:			/* down multi scroll */
		if(partsData->lTop+partsData->nDispRec >= partsData->pFile->lRecordCnt) return;
		if( bFromParts ){
			pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
			if( pScrollInfo->wType == 0 ){
				nOff = partsData->nDispRec;
			}else if( pScrollInfo->wType == 1 ){
				nOff = partsData->nDispRec/2;
			}else{
				nOff = pScrollInfo->wValue;
			}
		}else{
			if(partsData->nScrollType==0){
				nOff = partsData->nDispRec;
			}else if(partsData->nScrollType==1){
				nOff = partsData->nDispRec/2;
			}else{
				nOff = partsData->wScrollSize;
			}
		}
		partsData->lTop += nOff;
		if(partsData->lTop+partsData->nDispRec >= partsData->pFile->lRecordCnt)
			partsData->lTop = partsData->pFile->lRecordCnt-partsData->nDispRec;
		partsData->nChanged = 1;
		IPSSReadAndDraw(pHandle);
		break;
	case 10:		/* load CSV */
#ifdef _LINUX
		if(partsData->nIconLdCsvMsg){
			IPSSLoadString( pHandle, IDS_APPNAME, szTit );
			IPSSLoadString( pHandle, IDS_SELECT_READ, szMes );
			nMesRet = IPSSMessageBox(pHandle, szMes, szTit, MB_FROMCFCANCEL|MB_ICONASTERISK);
			if ( nMesRet == IDYES ){
				iRet = IPSSAccessDBlock(pHandle,1,partsData->nBlockNo);
			} else if (  nMesRet == IDNO ){
				iRet = IPSSAccessDBlock(pHandle,7,partsData->nBlockNo);
			} else {
				break;
			}
		} else {
			iRet = IPSSAccessDBlock(pHandle,1,partsData->nBlockNo);
		}
#else
		if(partsData->nIconLdCsvMsg && IPSSMsbYesNoID(pHandle, IDS_DO_LOAD) != 1 ) break;
		iRet = IPSSAccessDBlock(pHandle,1,partsData->nBlockNo);
#endif
		if(iRet == 0){
			IPSSMsbContinueID(pHandle,IDS_MSG_COMPLETE);
		}else{
#ifdef _LINUX
			/* APT20-293 タイトル文字列を取得する 2002.02.06 T.Shimizu */
			IPSSLoadString( pHandle, IDS_APPNAME, szTit);
			IPSSLoadString( pHandle, IDS_MSG_LOADERROR, szMes);
			IPSSLoadString( pHandle, IDS_DBLKCSV, szWork);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szWork, -1, cWork, 64, NULL, NULL);
			/* APT20-166 データブロック番号が１つ小さいので+1する 2002.01.31 T.Shimizu */
			_stprintf(szWork,cWork,partsData->nBlockNo+1);
			_tcscat( szMes, szWork );
			IPSSMessageBox(pHandle, szMes, szTit, MB_OK|MB_ICONEXCLAMATION);
#else
			IPSSMsbContinueID(pHandle,IDS_MSG_LOADERROR);
#endif
		}
		break;
	case 11:		/* save CSV */
#ifdef _LINUX
		/* APT20CB-072 ロードとセーブの確認フラグ間違い 2002.04.10 T.Shimizu */
//		if(partsData->nIconLdCsvMsg){
		if(partsData->nIconSvCsvMsg){
			IPSSLoadString( pHandle, IDS_APPNAME, szTit );
			IPSSLoadString( pHandle, IDS_SELECT_WRITE, szMes );
			nMesRet = IPSSMessageBox(pHandle, szMes, szTit, MB_FROMCFCANCEL|MB_ICONASTERISK);
			if ( nMesRet == IDYES ){
				iRet = IPSSAccessDBlock(pHandle,2,partsData->nBlockNo);
			} else if (  nMesRet == IDNO ){
				iRet = IPSSAccessDBlock(pHandle,8,partsData->nBlockNo);
			} else {
				break;
			}
		} else {
			iRet = IPSSAccessDBlock(pHandle,2,partsData->nBlockNo);
		}
#else
		if(partsData->nIconSvCsvMsg && IPSSMsbYesNoID(pHandle, IDS_DO_SAVE) != 1 ) break;
		iRet = IPSSAccessDBlock(pHandle,2,partsData->nBlockNo);
#endif
		if(iRet == 0){
			IPSSMsbContinueID(pHandle,IDS_MSG_COMPLETE);
		} else if(iRet == 1){
			IPSSMsbContinueID(pHandle,IDS_MSG_INTERLOCKED);
		} else {
#ifdef _LINUX
			if ( (iRet == -2) && (nMesRet == IDNO) ){
				IPSSMsbContinueID(pHandle,IDS_VIDEO_CFNO_ERR);
			} else {
				/* APT20-293 タイトル文字列を取得する 2002.02.06 T.Shimizu */
				IPSSLoadString( pHandle, IDS_APPNAME, szTit);
				IPSSLoadString( pHandle, IDS_MSG_WRITEERROR, szMes );
				IPSSLoadString( pHandle, IDS_DBLKCSV, szWork );
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szWork, -1, cWork, 64, NULL, NULL);
				/* APT20-166 データブロック番号が１つ小さいので+1する 2002.01.31 T.Shimizu */
				_stprintf(szWork,cWork,partsData->nBlockNo+1);
				_tcscat( szMes, szWork );
				IPSSMessageBox(pHandle, szMes, szTit, MB_OK|MB_ICONEXCLAMATION);
			}
#else
			IPSSMsbContinueID(pHandle,IDS_MSG_SAVEERROR);
#endif
		}
		break;
	case 12:		/* write data */
		if(partsData->nIconWrMsg && IPSSMsbYesNoID(pHandle, IDS_DO_WRITE) != 1 ) break;
		iRet = IPSSAccessDBlock(pHandle,4,partsData->nBlockNo);
		break;
	case 13:		/* read data */
		if(partsData->nIconRdMsg && IPSSMsbYesNoID(pHandle, IDS_DO_READ) != 1 ) break;
		iRet = IPSSAccessDBlock(pHandle,3,partsData->nBlockNo);
		bChanged = TRUE;
		lCurrent = partsData->pFile->lCurrent;
		break;
	case 14:		/* add record */
		if(partsData->nIconAddRecMsg && IPSSMsbYesNoID(pHandle, IDS_DO_ADD) != 1 ) break;
		if(partsData->pFile->lRecordCnt >= partsData->pFile->lRecordMax){	/* no space */
			IPSSMsbContinueID(pHandle,IDS_ERR_CANNOT_ADD);
			break;
		}
		pBuf = (char *)partsData->pFile->pRecordBuf;
		nOff = partsData->pFile->lRecordLen*partsData->pFile->lCurrent;
		if(partsData->pFile->lCurrent < partsData->pFile->lRecordCnt-1){
			memmove(&pBuf[nOff+partsData->pFile->lRecordLen*2],&pBuf[nOff+partsData->pFile->lRecordLen],
				partsData->pFile->lRecordLen*(partsData->pFile->lRecordCnt-partsData->pFile->lCurrent-1));
		}
		memset(&pBuf[nOff+partsData->pFile->lRecordLen],0,partsData->pFile->lRecordLen);
		partsData->pFile->lCurrent++;
		partsData->pFile->lRecordCnt++;
		if(!partsData->n3D){
			if(partsData->pFile->lCurrent >= partsData->lTop+partsData->nDispRec)
				partsData->lTop = partsData->pFile->lCurrent-partsData->nDispRec+1;
			if(partsData->pFile->lCurrent < partsData->lTop)
				partsData->lTop = partsData->pFile->lCurrent;
			if(partsData->lTop < 0) partsData->lTop = 0;
		}
		bChanged = TRUE;
		lCurrent = -1;
		break;
	case 15:		/* delete record */
		if(partsData->nIconDelRecMsg && IPSSMsbYesNoID(pHandle, IDS_DBLK_DELETE) != 1 ) break;
		if(partsData->pFile->lRecordCnt == 0 || partsData->pFile->lCurrent < 0){	/* not selected */
			break;
		}
		pBuf = (char *)partsData->pFile->pRecordBuf;
		nOff = partsData->pFile->lRecordLen*partsData->pFile->lCurrent;
		if(partsData->pFile->lCurrent < partsData->pFile->lRecordCnt-1){
			memmove(&pBuf[nOff],&pBuf[nOff+partsData->pFile->lRecordLen],
				partsData->pFile->lRecordLen*(partsData->pFile->lRecordCnt-partsData->pFile->lCurrent-1));
		} else {
			partsData->pFile->lCurrent--;
		}
		partsData->pFile->lRecordCnt--;
		memset(&pBuf[partsData->pFile->lRecordLen*partsData->pFile->lRecordCnt],0,partsData->pFile->lRecordLen);
		if(!partsData->n3D){
			if(partsData->pFile->lCurrent >= partsData->lTop+partsData->nDispRec)
				partsData->lTop = partsData->pFile->lCurrent-partsData->nDispRec+1;
			if(partsData->pFile->lCurrent < partsData->lTop)
				partsData->lTop = partsData->pFile->lCurrent;
			if(partsData->pFile->lCurrent==partsData->pFile->lRecordCnt-1 &&
				partsData->lTop+partsData->nDispRec > partsData->pFile->lRecordCnt){
				// 01.1.6 K.Konomi 最終レコードを削除した時
				partsData->lTop--;
			}
			if(partsData->lTop < 0) partsData->lTop = 0;
		}
		partsData->nChanged = 1;
		IPSSReadAndDraw(pHandle);
		bChanged = TRUE;
		lCurrent = -1;
		break;
	}
	if(bChanged){
		/* 変化を知らせる */
		PPANEL_DBLOCK_RUN pData = (PPANEL_DBLOCK_RUN)IPSSGetDBlockData(pHandle);
		memset(pData->hint.ulFlag,0xff,(MAX_ID_PER_PAGE+31)/32*sizeof(long));
		int nId = IPSSGetMyID(pHandle);
		/* NULLチェック 2001.08.10 */
		if ( pData != NULL ){
			RECT rr;										// 00.8.8 左上座標もヒントに加える
			pData->hint.ulFlag[nId/32] &= ~(1 << (nId % 32));	/* 自分のIDのﾋﾞｯﾄ位置はOFF */
			pData->hint.nBlockNo = partsData->nBlockNo;
			pData->hint.lRecordNo = lCurrent;
			pData->hint.nFieldNo = -2;
			pData->hint.nPageNo = IPSSGetMyPageNo(pHandle);		// 2000.2.17
			partsData->pFile->nChanged = 1;
			IPSSGetMyRect(pHandle,&rr);
			pData->hint.nPos[0] = (short)rr.left;
			pData->hint.nPos[1] = (short)rr.top;
		}
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* データブロックテーブルで必要なイベント処理実施\n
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
*
* @return	BOOL : 常にTRUE
*
* @see	DBT_IPPIOnEvent
*
* @todo 1. 2014.04.01 [NSV870] GETNUMVALマクロ実行タイミング変更対応
*
*/
/* Modify Program List
	<A> Jun.21,2001	Y.Sakaue
		変数nYの使用方法が統一されたいないので、統一する。
		nYはデータブロックの表示位置の相対位置を設定している。
		このため、データを入力する時点で、絶対位置nY+partsData->lTopに変換して使用する。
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
	int nInputType,nPadType,nInputLen;
	TCHAR szNum[(STRING_MAX_CHAR+1)*2];
	WORD wCursorPos;
	TCHAR szUpper[STRING_MAX_CHAR+1],szLower[STRING_MAX_CHAR+1];
	// <A> Start
	// [Jun.21,2001	Y.Sakaue]
	// [初期化されないパスが存在するので0で初期化する。]
	//int nX,nY;
	int nX=0,nY=0;
	// <A> End
	int iEvent;
	int nIndex;
	long lCurData;
	double dCurData;
	char *pBuf;
	long lCurrent;

	lRet = (long *)pResult;
	*lRet = 0;
	PDBLK_NUM pNum = NULL;				//0:数値
	PDBLK_STR pStr = NULL;				//1:文字列
	DBLK_STR StrBuf;					//1:文字列
	PDBLK_ONOFF pOnoff = NULL;			//2:ON/OFF
	unsigned short nType,nSign,nCardinal;

	BOOL				bFromParts	= FALSE;	

// 2002-02-08	Start	H.Ishii
// APT20-165対応
// 非表示の時に入力も不可とする
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 ){
		/* APT20-541 途中で非表示になったときは入力終了イベントを処理する 2002.03.27 T.Shimizu */
		if(wParam == IPPI_EVENT_INPUT_CANCEL || wParam == IPPI_EVENT_INPUT_END){
			;
		}else{
			return TRUE;
		}
	}
// 2002-02-08	End

	/* APT20-332 IPPI_EVENT_PRECHECKより前に入力禁止かチェックする 2002.02.21 T.Shimizu */
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&partsData->numrCtrlInput,partsData->nIndirectInput) == 0 ){
		/* APT20-562 途中で入力禁止になったときは入力終了イベントを処理する 2002.03.27 T.Shimizu */
		if(wParam == IPPI_EVENT_INPUT_CANCEL || wParam == IPPI_EVENT_INPUT_END){
			;
		}else{
			return TRUE;
		}
	}

	if(wParam == IPPI_EVENT_SENDCMD){		// 2000.2.11
		wParam = IPPI_EVENT_MOUSE_ON;
		switch(*(short*)lParam){
			case IPPI_EVENT_SENDCMD_PAGEUP:			// SENDCMDによる命令送信(PageUp)
				iEvent = 7;
				break;
			case IPPI_EVENT_SENDCMD_PAGEDN:			// SENDCMDによる命令送信(PageDown)
				iEvent = 8;
				break;
			case IPPI_EVENT_SENDCMD_LINEUP:			// SENDCMDによる命令送信(LineUp)
				iEvent = 5;
				break;
			case IPPI_EVENT_SENDCMD_LINEDN:			// SENDCMDによる命令送信(LineDown)
				iEvent = 6;
				break;
			case IPPI_EVENT_SENDCMD_SCRRIGHT:		// SENDCMDによる命令送信(Scroll right)
				iEvent = 2;
				break;
			case IPPI_EVENT_SENDCMD_SCRLEFT:		// SENDCMDによる命令送信(Scroll left)
				iEvent = 1;
				break;
			case IPPI_EVENT_SENDCMD_SCROLL_LEFT:
				iEvent = 3;
				bFromParts = TRUE;
				break;
			case IPPI_EVENT_SENDCMD_SCROLL_RIGHT:
				iEvent = 4;
				bFromParts = TRUE;
				break;
			case IPPI_EVENT_SENDCMD_SCROLL_UP:
				iEvent = 7;
				bFromParts = TRUE;
				break;
			case IPPI_EVENT_SENDCMD_SCROLL_DOWN:
				iEvent = 8;
				bFromParts = TRUE;
				break;
			default:
				return FALSE;		// not supported
				break;
		}
	} else {
		iEvent = CheckDBtblEvent(pHandle,&nX,&nY);
	}
	if(wParam == IPPI_EVENT_INPUT_END || wParam == IPPI_EVENT_INPUT_CANCEL){		// データ書き込み
		if(partsData->lInpX >=0 && partsData->lInpY >= 0 && partsData->pField){
			nX = partsData->lInpX;
			// <A> Start
			// [Jun.21,2001	Y.Sakaue]
			// [partsData->lInpYには入力位置の絶対位置が設定されているので、]
			// [partsData->lTopを引くことで、nYに相対位置を設定する。]
			nY = partsData->lInpY - partsData->lTop;
			// <A> End
			iEvent = RECORD_SELECT;
		}
	}
	if(iEvent == RECORD_SELECT && nY > 0){		/* data area click */
		if(partsData->pField){
			if(nX == 0){		/* label */
				if(!partsData->n3D){
					pStr = &StrBuf;
					memset(&StrBuf,0,sizeof(StrBuf));
					StrBuf.wLen = partsData->pFile->nRecordCommentNum;	/* NSV62:ﾚｺｰﾄﾞ長制限 */
					StrBuf.nUnicode = 1;
					nIndex = -1;
				}
			} else if(nX > 0){
				if(partsData->n3D){
					nIndex = nX-1+(nY-1)*partsData->nFieldLf;
				} else {
					nIndex = nX-1;
				}
				if(nIndex < partsData->pFile->item.nFieldSize){
					switch(partsData->pField[nIndex].nFieldType){
					case DBLOCK_FIELD_NUM:
						pNum = partsData->pField[nIndex].dataField.pNum;
						nType = pNum->nType;
						nCardinal = pNum->nCardinal;
						nSign = ConvNumType(pNum->nDataType);
						pBuf = (char *)partsData->pFile->pRecordBuf;
						if(pBuf == NULL) return TRUE;
						lCurrent = (partsData->n3D)? partsData->pFile->lCurrent:(partsData->lTop+nY-1);
						if(pNum->nDataType == NUM_SEL_REAL)	/* real */
							memcpy(&dCurData,&pBuf[lCurrent*partsData->pFile->lRecordLen+partsData->pRun[nIndex].lOffset],sizeof(double));
						else
							memcpy(&lCurData,&pBuf[lCurrent*partsData->pFile->lRecordLen+partsData->pRun[nIndex].lOffset],sizeof(long));
/* APT20-153: テンポラリ入力の値が-1になる。表示処理と同じシフト処理を入れる  2002.01.11 木村　(S) */
#ifdef CPU_BIGEND
						switch(pNum->nDataType){		/* for 2Byte Data */
							case NUM_SEL_INT:			/* INT */
							case NUM_SEL_UINT:			/* UINT */
							case NUM_SEL_BCD2:			/* BCD(16bit) */
							case NUM_SEL_BCD1S:			/* BCD1(16bit) */
							case NUM_SEL_BCD2S:			/* BCD2(16bit) */
								lCurData <<= 16;
						}
#endif /*CPU_BIGEND*/
/* APT20-153: テンポラリ入力の値が-1になる。表示処理と同じシフト処理を入れる  2002.01.11 木村　(E) */
						break;
					case DBLOCK_FIELD_STR:
						pStr = partsData->pField[nIndex].dataField.pStr;
						break;
					case DBLOCK_FIELDONOFF:
						pOnoff = partsData->pField[nIndex].dataField.pOnoff;
						break;
					}
				}
			}
		}
	}
	//	入力許可を確認
	if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 0 )
		return TRUE;									//	入力禁止中
	if(wParam == IPPI_EVENT_PRECHECK){
		*lRet = (iEvent!= RECORD_SELECT || pOnoff)? 1:3;			// キー入力する
		return TRUE;
	}
	if ( wParam == IPPI_EVENT_MOUSE_OFF && pOnoff==NULL)
		return TRUE;									//	OFFイベントはなし
	if(wParam == IPPI_EVENT_INPUT_CANCEL){
		partsData->nChangeFactor = 2;
		// nInputModeクリア 2002.01.16 T.Shimizu
		SetCursorInoutMode(pHandle, 0);
	}

	if(wParam == IPPI_EVENT_INPUT_CANCEL && ((pNum && pNum->nFocusType) || (pStr && pStr->nFocusType))){
		wParam = IPPI_EVENT_INPUT_END;		// キャンセル時に確定させる
	}
	//[NSV820] パスワードキーボード改善
	if ( (pNum || pStr) && IPSSPnlisUsingPWD_POP(pHandle) ){
		return TRUE;
	}
// APT20-481 不具合対策 2002.03.19 mod by S.Nakata
// スクロールしたら以下の条件に引っかからなくなる
	if((pNum || pStr) && IPSSIsInputMode(pHandle) &&
		((partsData->lTopX+nX) >= partsData->lInpX) &&
		((partsData->lTop+nY) >= partsData->lInpY) && wParam != IPPI_EVENT_INPUT_END){
		/* APT20-131 APT20-130反映（その他の入力ができない件対応）2002.03.05 T.Shimizu */
		SetCursorInoutMode(pHandle, 1);
		return TRUE;		// キー入力中
	}
	if(pOnoff && wParam == IPPI_EVENT_MOUSE_OFF){
		return TRUE;
	}

	//	入力開始判断
	if ( wParam == IPPI_EVENT_MOUSE_ON
	||	 wParam == IPPI_EVENT_HOT_KEY
	||	 wParam == IPPI_EVENT_NEXTCELL
	||	 wParam == IPPI_EVENT_CURSOR
	){
		if( IPSSisInputingOtherWin(pHandle) ){
			return TRUE;	// 他ウィンドウで入力中は入力禁止
		}

	//	パスワード確認
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );

		nPassword = partsData->nPassword;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	パスワードも登録がある
			if ( IPSSInputPassword(pHandle,	nPassword, &rBounds, &rectFrame) != 1 ){
				*lRet = -1;
				return TRUE;						//	パスワード間違え
			}
		}
		//	ユーザONイベント
		if ( wParam == IPPI_EVENT_MOUSE_ON  && partsData->szLibName[0]){
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,(LPTSTR)partsData->szLibName,0);
			if ( iRet != 1 ){
				//	部品のカーソル描画
				*lRet = -1;
				return TRUE;								//	処理終了
			}
		}
		if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY ){
			if(iEvent == RECORD_SELECT && nY > 0){
				if(nX > 0 && (pNum || pStr)){
					partsData->lInpX = nX;
					partsData->lInpY = nY+partsData->lTop;
				} else if(nX == 0 && pStr){
					partsData->lInpX = nX;
					partsData->lInpY = nY+partsData->lTop;
				} else {
					partsData->lInpX = -1;
					partsData->lInpY = -1;
					if(nX == -1){	/* index no. select */
						partsData->pFile->lCurrent = partsData->lTop+nY-1;
						return TRUE;
					}
				}
			}
			if(iEvent == 0)
				return TRUE;
			if(iEvent != RECORD_SELECT){
				DoEventOperation( pHandle, iEvent, bFromParts, lParam );
				*lRet = 1;				// MF継続実行のため
				return TRUE;
			}
		}
		if(pOnoff){
			if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY ){
				if(partsData->sUseFlag[0] && partsData->dMacro[0][1].ulByteSize > 0){
					iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_CLICK_ON,NULL);
					if(iRet != 0)
						return TRUE;
				}
				wParam = IPPI_EVENT_INPUT_END;
			}
		}
		if(pNum){
			if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY ){
				if(partsData->sUseFlag[1] && partsData->dMacro[1][1].ulByteSize > 0){
					// todo 1. [NSV870] GETNUMVALマクロ実行タイミング変更対応
					// ※現在の値（モニタ値）を入力パラメータに渡すようにする
					NUM_NUM_RUN numr;
					#ifdef _LINUX
					DBT_GetNumRunData(pNum,&numr,partsData,lCurData,dCurData);
					#else
					GetNumRunData(pNum,&numr,partsData,lCurData,dCurData);
					#endif
					iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[1][1],0,0,IPSS_MACRO_BEFORE_INPUT,&numr);
					if(iRet != 0) {
						return TRUE;
					}
				}
			}
			// 入力モード開始
			nInputType = 0;
			if(nType == NUM_SIZE_SHORT || nType == NUM_SIZE_LONG){
				if(nCardinal) nInputType = 1;	// hex
				else if(pNum->nDec > 0) nInputType = 4;			// 小数点を可能とする
			}
			if(nType == NUM_SIZE_OB_SHORT || nType == NUM_SIZE_OB_LONG){
				if(nCardinal) nInputType = 16;	// BIN
				else	nInputType = 8;		// OCT
				nPadType = 0;
			} else if(nType == NUM_SIZE_BCD_SHORT || nType == NUM_SIZE_BCD_LONG){
				nPadType = 0;
				if(nSign && nCardinal < 2) nInputType |= 2;		// sign
				if(nCardinal & 2){
					nInputType = 1;	/* HEX */
					nPadType = 1;
				}
				if(nCardinal & 4) nInputType = 8;	/* OCT */
				if(nCardinal & 8) nInputType = 16;	/* BIN */
#ifndef NO_DEC
				/* 01.02.06 add by Nakata
				/// V1.01 BCD小数点対応
				*/
				if((nCardinal & 0xe)==0) nInputType |= 4;	// 小数点を可能に
#endif
			} else {
				if(nSign) nInputType |= 2;		// sign
				if(nType==2){
					nInputType |= 2;
					nInputType |= 4;	// float
				}
				nPadType = (nInputType & 1);
			}
			if(pNum->nInpType == 1) nPadType += 100;	// big tenkey
			// 入力文字数の計算
			nInputLen = pNum->nInt;
			if(pNum->nDec && (nInputType & 4) != 0){
				nInputLen += (pNum->nDec+1);
				nInputLen |= (pNum->nDec << 16);	// 小数点以下桁数をセット
			}
			if(nType==NUM_SIZE_FLOAT || nSign && nCardinal < 2)
				nInputLen++;	// +,-符号分
			if(nInputType & 16){		// BIN
				nInputLen = (nType==NUM_SIZE_OB_SHORT)? 16:32;
				if(nType == NUM_SIZE_BCD_SHORT || nType == NUM_SIZE_BCD_LONG)
					nInputLen = (nType==NUM_SIZE_BCD_SHORT)? 16:32;
			}
			/* IPSSStartInputModeの戻り値をチェックするように修正 2002.10.14 T.Shimizu */
			iRet = IPSSStartInputMode(pHandle,0,nInputType,nInputLen);
			if( iRet==-1 ){
				return(TRUE);
			} else if( (iRet==0) && (pNum->nInpType<2) ){
				partsData->nChanged = 1;
				/* APT20-078 入力開始フラグON 2002.02.01 T.Shimizu */
				partsData->nStartInput = 1;
				IPSSDrawInputArea(pHandle, 1);		// input area 表示
				// 仮想キーボード表示モード
				GetRangeString(pHandle,1,szUpper,partsData,nIndex);
				GetRangeString(pHandle,2,szLower,partsData,nIndex);
				//	フォーマットに従い文字列作成 (単位変換も実行)  2000.2.22
				double dRawVal,dResultVal;
				NUM_NUM_RUN numr;
				DBT_GetNumRunData(pNum,&numr,partsData,lCurData,dCurData);
				if(!NumStringFromNumber(pHandle, 0, szNum, &numr,&dRawVal,&dResultVal,nIndex)){
					szNum[0]=0;
				}
				IPSSTenKeyboard(((PIPPI_DRAW_PARTS)lParam)->hWnd,
					pHandle,
					nPadType,					// キーボードタイプ
					pNum->nKeyPos,			// キーボード表示方法
					pNum->wXpos,			// X座標
					pNum->wYpos,			// Y座標
					&rBounds,					// 表示／非表示領域
					&rectFrame,					// フレーム/表領域
					szUpper,					// 上限値文字列
					szLower,					// 下限値文字列
					szNum);						// 現在の数値
			} else if(pNum->nInpType == 2){	// Open Popup window
				// nInputModeセット 2002.01.16 T.Shimizu
				SetCursorInoutMode(pHandle, 1);
				// Popup windowを開く位置を登録しておく
				IPSSSetInputPopwPosition(pHandle,
										pNum->nKeyPos,			// キーボード表示位置
										pNum->wXpos,			// X座標
										pNum->wYpos);			// Y座標
				IPSSPnlCommandButton(pHandle, 0, pNum->wPadPage);
			/* APT20CB-074 連打でキーボードが開かない場合の対策 2002.04.10 T.Shimizu */
			} else if (pNum->nInpType > 2){
				// nInputModeセット 2002.01.16 T.Shimizu
				SetCursorInoutMode(pHandle, 1);
			}

			partsData->nChanged = 1;				//	変化フラグOFF
			IPSSDispAllPage( pHandle, IPPI_REFRESH_CHANGED, NULL);	//	再描画
			return TRUE;
		}
		if(pStr){
			if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY ){
				if(partsData->sUseFlag[1] && partsData->dMacro[1][1].ulByteSize > 0){
					iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[1][1],0,0,IPSS_MACRO_BEFORE_INPUT,NULL);
					if(iRet != 0)
						return TRUE;
				}
			}
			char *cDat = (char *)partsData->pFile->pRecordBuf;
			_TCHAR szText[STRING_MAX_CHAR+1];
			if(cDat){
				lCurrent = (partsData->n3D)? partsData->pFile->lCurrent:(nY+partsData->lTop-1);
				long lOff = (nIndex < 0)? 0:partsData->pRun[nIndex].lOffset;
				memset(szText,0,sizeof(szText));
#ifdef _UNICODE
				memcpy(szText,&cDat[lCurrent*partsData->pFile->lRecordLen+lOff],(pStr->wLen+1)*sizeof(WCHAR));
#else
				WCHAR szTextw[STRING_MAX_CHAR+1];
				memcpy(szTextw,&cDat[lCurrent*partsData->pFile->lRecordLen+lOff],(pStr->wLen+1)*sizeof(WCHAR));
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szTextw,-1, szText, STRING_MAX_CHAR+1, NULL, NULL);
#endif
			} else {
				szText[0]=0;
			}
			// 入力モード開始
			/* IPSSStartInputModeの戻り値をチェックするように修正 2002.10.14 T.Shimizu */
			iRet = IPSSStartInputMode(pHandle,1,pStr->nUnicode,pStr->wLen);
			if( iRet==-1 ){
				return(TRUE);
			} else if( (iRet==0) && (pStr->nInpType<2) ){
				partsData->nChanged = 1;
				IPSSInitInputStrings(pHandle,szText);
				IPSSDrawInputArea(pHandle, 1);		// input area 表示
				// 仮想キーボード表示モード
				IPSSKeyboard(((PIPPI_DRAW_PARTS)lParam)->hWnd,
					pHandle,
					pStr->nPadType+pStr->nInpType*100,			// キーボードタイプ
					pStr->wXpos,			// X座標
					pStr->wYpos,			// Y座標
					pStr->nKeyPos,			// キーボード表示方法
					&rBounds,				// 表示／非表示領域
					&rectFrame);			// フレーム/表領域
			/* APT20CB-074 連打でキーボードが開かない場合の対策 2002.04.10 T.Shimizu */
			} else if (pStr->nInpType >= 2){
				// nInputModeセット 2002.01.16 T.Shimizu
				SetCursorInoutMode(pHandle, 1);
				IPSSInitInputStrings(pHandle,szText);
				if(pStr->nInpType == 2){	// Open Popup window
					// Popup windowを開く位置を登録しておく
					IPSSSetInputPopwPosition(pHandle,
										pStr->nKeyPos,			// キーボード表示位置
										pStr->wXpos,			// X座標
										pStr->wYpos);			// Y座標
					IPSSPnlCommandButton(pHandle, 0, pStr->wPadPage);
				} else {
					// APT20-130 nInputModeセット 2002.03.15 S.Nakata
					SetCursorInoutMode(pHandle, 1);
				}
			}
			partsData->nChanged = 1;				//	変化フラグOFF
			IPSSDispAllPage( pHandle, IPPI_REFRESH_CHANGED, NULL);	//	再描画
			return TRUE;
		}
	}
	if(wParam == IPPI_EVENT_INPUT_END){		// データ書き込み
		// nInputModeクリア 2002.01.16 T.Shimizu
		SetCursorInoutMode(pHandle, 0);
		NUM_NUM numInp;
		if(pNum){
			// 入力された数値文字列を取り込む
			IPSSGetInputData(pHandle,szNum,&wCursorPos);

			TRACE_W2M1(cTemp, 128, szNum, -1,
					   ("DBT INPUT1 : %s (nType=%d)\n", cTemp, nType));

			if(szNum[0]==0 || (_tcslen(szNum)==1 && szNum[0] < '0')){
				partsData->nChanged = 1;
				IPSSEndInputMode(pHandle);		// 入力モード終わり	2000.2.9 先にコール
				IPSSDrawInputArea(pHandle, 0);	// input area 非表示
				/* NSV2 入力中フィールドのみ描画する　2002.03.18 T.Shimizu */
				partsData->nInputOn=0;
				return TRUE;		// nothing
			}
			memset(&numInp,0,sizeof(numInp));
			iRet = PNLDblkNumberFromString(pHandle,partsData,szNum,&numInp,nIndex);
			TRACE1(("DBT INPUT2 : nType=%d, wData=%d, ulData=%ld\n",
					numInp.nType, numInp.data.wData, numInp.data.ulData));
			if(iRet < 0){
				GetRangeString(pHandle,1,szUpper,partsData,nIndex);
				GetRangeString(pHandle,2,szLower,partsData,nIndex);
				//	入力範囲の確認
				switch(iRet){
				case  -1:		//	上限値オーバー
				case  -3:		//	データ型範囲上限オーバー
					/* V200CB-009 InpuModeを終了する 2002.02.19 T.Shimizu */
					IPSSEndInputMode(pHandle);			// 入力モード終わり		2000.2.9 先にコール
					IPSSMsbContinueID2String(pHandle, IDS_UPPER_LIMIT,szNum, szUpper);
					*lRet = -1;
#ifdef _LINUX
					IPSSDrawInputArea(pHandle, 0);		// input area 非表示
#endif /*_LINUX*/
					return TRUE;
					break;
				case  -2:		//	下限値オーバー
				case  -4:		//	データ型範囲下限オーバー
					/* V200CB-009 InpuModeを終了する 2002.02.19 T.Shimizu */
					IPSSEndInputMode(pHandle);			// 入力モード終わり		2000.2.9 先にコール
					IPSSMsbContinueID2String(pHandle, IDS_LOWER_LIMIT,szNum, szLower);
					*lRet = -1;
#ifdef _LINUX
					IPSSDrawInputArea(pHandle, 0);		// input area 非表示
#endif /*_LINUX*/
					return TRUE;
					break;
				case  -5:		//	入力エラー
					/* V200CB-009 InpuModeを終了する 2002.02.19 T.Shimizu */
					IPSSEndInputMode(pHandle);			// 入力モード終わり		2000.2.9 先にコール
					IPSSMsbContinueID2String(pHandle, IDS_INVALID_INPUT,szNum, szLower);
					*lRet = -1;
#ifdef _LINUX
					IPSSDrawInputArea(pHandle, 0);		// input area 非表示
#endif /*_LINUX*/
					return TRUE;
					break;
				}
			}
			IPSSEndInputMode(pHandle);		// 入力モード終わり
			/* NSV2 入力中フィールドのみ描画する　2002.03.18 T.Shimizu */
			partsData->nInputOn=0;
			partsData->lInpX = -1;
			partsData->lInpY = -1;
			if(partsData->sUseFlag[2] && partsData->dMacro[2][1].ulByteSize > 0){
				iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[2][1],0,0,IPSS_MACRO_BEFORE_WRITE,&numInp);
				if(iRet != 0)
					return TRUE;
			}
		}
		if(pStr){
			// 入力された文字列を取り込む
			IPSSGetInputData(pHandle,szNum,&wCursorPos);
			// 長さ０でも書き込む
			IPSSEndInputMode(pHandle);		// 入力モード終わり
			/* NSV2 入力中フィールドのみ描画する　2002.03.18 T.Shimizu */
			partsData->nInputOn=0;
			partsData->lInpX = -1;
			partsData->lInpY = -1;
			if(partsData->sUseFlag[2] && partsData->dMacro[2][1].ulByteSize > 0){
				iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[2][1],0,0,IPSS_MACRO_BEFORE_WRITE, NULL);
				if(iRet != 0)
					return TRUE;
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
			if(pNum || pStr)
				IPSSDrawInputArea(pHandle, 0);		// input area 非表示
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
		//	書き込み実施
		char *cDat = (char *)partsData->pFile->pRecordBuf;
		if(pOnoff){
			if(cDat){
				char cOnOff;
				lCurrent = (partsData->n3D)? partsData->pFile->lCurrent:(partsData->lTop+nY-1);
				memcpy(&cOnOff,&cDat[lCurrent*partsData->pFile->lRecordLen+partsData->pRun[nIndex].lOffset],sizeof(char));
				cOnOff = (cOnOff)? 0:1;
				memcpy(&cDat[lCurrent*partsData->pFile->lRecordLen+partsData->pRun[nIndex].lOffset],&cOnOff,sizeof(char));
				partsData->nChanged = 1;
			}
		}
		if(pNum){
			if(cDat){
				// <A> Start
				// [Jun.21,2001	Y.Sakaue]
				// [lCurrentに絶対位置を設定するために、nYにpartsData->lTopを足すように修正する。]
				//lCurrent = (partsData->n3D)? partsData->pFile->lCurrent:(nY-1);
				lCurrent = (partsData->n3D)? partsData->pFile->lCurrent:(partsData->lTop+nY-1);
				// <A> End
//========================================================================================
//  [NSV3 Porting] : endianness handling
//========================================================================================
#ifdef _LINUX /* short,WORDの場合もlongデータとして扱われるためlongデータへ変換 2001.08.16 */
				if ( (numInp.nType==TYPE_SHORT) || (numInp.nType==TYPE_WORD) ){
					;// numInp.data.ulData >>= 16; // [NSV3 Porting]: Big Endianess handled
				}
#endif
				if(pNum->nDataType == NUM_SEL_REAL)	/* real */
					memcpy(&cDat[lCurrent*partsData->pFile->lRecordLen+partsData->pRun[nIndex].lOffset],&numInp.data.dData,sizeof(double));
				else
					memcpy(&cDat[lCurrent*partsData->pFile->lRecordLen+partsData->pRun[nIndex].lOffset],&numInp.data.lData,sizeof(long));
				TRACE1(("DBT INPUT3 : "
						"Pos=%d, nType=%d, wData=%d, ulData=%ld\n",
						(lCurrent*partsData->pFile->lRecordLen+partsData->pRun[nIndex].lOffset),
						numInp.nType, numInp.data.wData, numInp.data.lData));
			}
		}
		if(pStr){
			if(cDat){
				// <A> Start
				// [Jun.21,2001	Y.Sakaue]
				// [lCurrentに絶対位置を設定するために、nYにpartsData->lTopを足すように修正する。]
				//lCurrent = (partsData->n3D)? partsData->pFile->lCurrent:(nY-1);
				lCurrent = (partsData->n3D)? partsData->pFile->lCurrent:(partsData->lTop+nY-1);
				// <A> End
				long lOff = (nIndex < 0)? 0:partsData->pRun[nIndex].lOffset;
#ifdef _UNICODE
				memcpy(&cDat[lCurrent*partsData->pFile->lRecordLen+lOff],szNum,(pStr->wLen+1)*sizeof(WCHAR));
#else
				WCHAR szNumw[(STRING_MAX_CHAR+1)*2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, szNum,
						-1, (WCHAR*)szNumw, sizeof(szNumw) );
				memcpy(&cDat[lCurrent*partsData->pFile->lRecordLen+lOff],szNumw,(pStr->wLen+1)*sizeof(WCHAR));
#endif
			}
		}
		/* 変化を知らせる */
		PPANEL_DBLOCK_RUN pData = (PPANEL_DBLOCK_RUN)IPSSGetDBlockData(pHandle);
		memset(pData->hint.ulFlag,0xff,(MAX_ID_PER_PAGE+31)/32*sizeof(long));
		int nId = IPSSGetMyID(pHandle);
		/*NULLチェック*/
		if ( pData != NULL ){
			pData->hint.ulFlag[nId/32] &= ~(1 << (nId % 32));	/* 自分のIDのﾋﾞｯﾄ位置はOFF */
			pData->hint.nBlockNo = partsData->nBlockNo;
			pData->hint.lRecordNo = lCurrent;
			pData->hint.nFieldNo = nIndex;
			pData->hint.nPageNo = IPSSGetMyPageNo(pHandle);		// 2000.2.17
		}

		if(partsData->bNotice){		// 書き込みを知らせる
			if ( IPSSDeviceWriteAddress( pHandle, &partsData->addressNotice, 1,
				partsData->numrNotice.wLocalNum ) == -1 ){
				*lRet = -3;
				return TRUE;							//	エラー
			}
			if( IPSSIsLocalDevice( pHandle, &partsData->addressNotice ) ){
				if(partsData->sUseFlag[3] && partsData->dMacro[3][1].ulByteSize > 0){
					iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[3][1],0,0,IPSS_MACRO_AFTER_WRITE,&numInp);
				}
				*lRet = LOCAL_WRITE_GO;
				return TRUE;		// local deviceの時はまだ書き込まれていないので再描画せずに戻る
			}
		}
		if((pNum || pStr) && partsData->sUseFlag[3] && partsData->dMacro[3][1].ulByteSize > 0){
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[3][1],0,0,IPSS_MACRO_AFTER_WRITE,&numInp);
		}
		*lRet = 1;
		//	書き込んだ結果を読みだす
		IPSSReadAndDraw(pHandle);
	}

	if( bFromParts && *lRet == 0 ){
		*lRet = 1;
	}

	return TRUE;
}

#ifdef _LINUX
BOOL DBT_IPPIOnEvent(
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
		case IPPI_EVENT_INPUT_CANCEL:
		case IPPI_EVENT_INPUT_END:
		case IPPI_EVENT_SENDCMD:		// 2000.2.11
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}
