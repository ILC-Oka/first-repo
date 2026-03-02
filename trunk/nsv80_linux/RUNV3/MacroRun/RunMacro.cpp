/*
	@(h) RunMacro.cpp  SAKAUE_2000_10_11 FFBI-219 get_stkstr関数修正 エンディアン変換が未実行であった
	@(h) RunMacro.cpp  SAKAUE_2000_09_29 get_val,get_fval関数修正 エラー104:007発生 キャスト後のアクセスを修正する
	@(h) RunMacro.cpp  SAKAUE_2000_09_28 get_val関数修正 ビット単体読み出し後のマスク処理を削除
	@(h) RunMacro.cpp  SAKAUE_2000_09_11 get_val関数修正 ダブルワードからの読出で読出値のPLC形式データ変換が未実行であった
	@(h) RunMacro.cpp  SAKAUE_2000_09_04 get_stkstr,get_dval,set_val関数修正
	@(h) RunMacro.cpp

    @(s) 
		Macro 実行ﾌﾟﾛｸﾞﾗﾑ
*/
#include "runv3commoninclude.h"
#define DllImport
#define DllExport

#include "CNSPortPermit.h"			// CPROC???r??????p??????
#include "TagCheck.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );


/// $SB46のオフセット

//static const int PANEL_SYSCB_MACRO_ERR_FLAG = 31;		// conflict with a macro


/**
* @todo 1. 2005.04.22 [NSV6.22] CPROCとの排他制御用関数追加
* @todo 2. 2005.06.15 [BTS2245] CPROCとの排他制御用関数追加
*/
void  waitCprocRegist();
static void start_permit(){
	waitCprocRegist();		// @todo 2
	CNSPortPermit port;
	port.ev_prohibit();
}
static void end_permit(){
	CNSPortPermit port;
	port.ev_permit();
}

/*
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/
//	2000.5.24

///////////////////////////////////////////////////////////////////////////////
/**
 * get_val() \n
 * OMのデータを取得する \n
 * @param PMACRO_OBJ			pObj		I:マクロオブジェクトへのポインタ
 * @param BOOL					*bErr		O:エラーフラグ
 * @param void					*pHandle	I:IPPIハンドル
 *
 * @return long 取得した値
 *
 * @see 
 * @note
 */
long get_val(PMACRO_OBJ pObj,BOOL *bErr,void *pHandle)
{
	BYTE *pData = (BYTE*)pObj;
	ADDRESS_NUM *aNum;
#ifdef SH_4
	ADDRESS_NUM NumWk;
#endif /*SH_4*/

	ASSERT(pObj != NULL);
	ASSERT(bErr != NULL);

	pData += sizeof(MACRO_OBJ);		// data head
	*bErr = FALSE;

//@@@@@
	TRACE0(("get_val nflag=%d\n", pObj->nFlag));
	if(pObj->nFlag == CONST16_F){
		short *sp;
		sp = (short *)pData;
#ifdef CPU_BIGEND
		// [SAKAUE_2000_09_29]
		// [エラー104:007発生(不当なアドレス境界を使用して読み出しを行いました)]
		// [キャスト後のアクセスを修正する]
		short	nwk;
		memmove(&nwk,sp,sizeof(short));
		IPSSChgEndian16( &nwk );
//@@@@@
		TRACE0(("get_val CONST16_F(SHORT)=%d\n", nwk));
		return(nwk);
#else /* CPU_BIGEND */
		return(*sp);
#endif /* CPU_BIGEND */
	}
	if(pObj->nFlag == CONST32_F){
		long *lp;
		lp = (long *)pData;
#ifdef CPU_BIGEND
		// [SAKAUE_2000_09_29]
		// [エラー104:007発生(不当なアドレス境界を使用して読み出しを行いました)]
		// [キャスト後のアクセスを修正する]
		long	lwk;
		memmove(&lwk,lp,sizeof(long));
		IPSSChgEndian32( &lwk );
		return(lwk);
#else /* CPU_BIGEND */
		return(*lp);
#endif /* CPU_BIGEND */
	}
	if(pObj->nFlag == WORD_F || pObj->nFlag == BIT_F){		// 2000.2.10 Bugfix
		short sVal = 0;
#ifdef SH_4
		cpy_ADDRESS_NUM( (void*)&NumWk, (void *)pData );
		aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
		aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */
		if(IPSSGetMemData(pHandle,aNum,&sVal,1,0, INVALID_CHECK_PTMEM, false) < 0){
			*bErr = TRUE;
			return 0;
		}
		return (long)sVal;
	} else if(pObj->nFlag == LONG_F){
	long lVal = 0;
#ifdef SH_4
		cpy_ADDRESS_NUM( &NumWk, (void *)pData );
		aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
		aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */
		if(IPSSGetMemData(pHandle,aNum,&lVal,1,0, INVALID_CHECK_PTMEM, false) < 0){
			*bErr = TRUE;
			return 0;
		}
		// [SAKAUE_2000_09_11]
		// [ダブルワードからの読出で読出値のPLC形式データ変換が未実行であった]
		// [Start]
#ifndef _LINUX						//[NSV3 Porting]: swap not required
		lVal = (((DWORD)(lVal >> 16) & 0xffffL) | ((DWORD)(lVal & 0xffffL) << 16));
#endif
		// [End]
		return lVal;
	} else if(pObj->nFlag >= BIT1_F && pObj->nFlag <= BIT8_F){
		char cVal[64];
		long lVal = 0;
		int i,nBit;
		short nRet,nVal[32];
		short sVal=0;
#ifdef SH_4
		cpy_ADDRESS_NUM( &NumWk, (void *)pData );
		aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
		aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */
		nBit = (pObj->nFlag-BIT1_F+1)*4;
		if((nRet=IPSSGetMemData(pHandle,aNum,cVal,nBit,0, INVALID_CHECK_PTMEM, false )) < 0){
			*bErr = TRUE;
			return 0;
		}
		if(nRet == 2){	// local
			memcpy(nVal,cVal,nBit*sizeof(short));
			if(nBit <= 16){			// 00.7.29 bugfix
				for(i=0;i<nBit;i++){
					if(nVal[i])
						sVal |= (1 << i);
				}
				lVal = (long)sVal;
			} else {
				for(i=0;i<nBit;i++){
					if(nVal[i])
						lVal |= (1 << i);
				}
			}
		} else {
			if(nBit <= 16){			// 00.7.29 bugfix
				for(i=0;i<nBit;i++){
					if(cVal[i])
						sVal |= (1 << i);
				}
				lVal = (long)sVal;
			} else {
				for(i=0;i<nBit;i++){
					if(cVal[i])
						lVal |= (1 << i);
				}
			}
		}
		TRACE0(("get_val : nBit = %d\n", nBit));
		TRACE0(("get_val : lVal = %d\n", lVal));
		return lVal;
	}
	*bErr = TRUE;
	return(0L);
}
///////////////////////////////////////////////////////////////////////////////
/**
 * get_fval() \n
 * OMのデータ（float型）を取得する \n
 * @param PMACRO_OBJ			pObj		I:マクロオブジェクトへのポインタ
 * @param BOOL					*bErr		O:エラーフラグ
 * @param void					*pHandle	I:IPPIハンドル
 *
 * @return float 取得した値
 *
 * @see 
 * @note
 */
float get_fval(PMACRO_OBJ pObj,BOOL *bErr,void *pHandle)
{
	BYTE *pData = (BYTE*)pObj;

	ASSERT(pObj != NULL);
	ASSERT(bErr != NULL);

	pData += sizeof(MACRO_OBJ);		// data head
	*bErr = FALSE;

	if(pObj->nFlag == CONSTF_F){
		float *fp;
		fp = (float *)pData;
#ifdef CPU_BIGEND
		// [SAKAUE_2000_09_29]
		// [エラー104:007発生(不当なアドレス境界を使用して読み出しを行いました)]
		// [キャスト後のアクセスを修正する]
		float	fwk;
		memmove(&fwk,fp,sizeof(float));
		IPSSChgEndian32( (long *)&fwk );
		return(fwk);
#else /* CPU_BIGEND */
		return(*fp);
#endif /* CPU_BIGEND */
	}
	if(pObj->nFlag == CONSTD_F){
		double *dp;
		dp = (double *)pData;
#ifdef CPU_BIGEND
		// [SAKAUE_2000_09_29]
		// [エラー104:007発生(不当なアドレス境界を使用して読み出しを行いました)]
		// [キャスト後のアクセスを修正する]
		double	dwk;
		memmove(&dwk,dp,sizeof(double));
		IPSSChgEndian64( (double *)&dwk );
		return((float)dwk);
#else /* CPU_BIGEND */
		return((float)*dp);
#endif /* CPU_BIGEND */
	}
	*bErr = TRUE;
	return((float)0);
}

void SwapForFloat(float* pf)
{
	PSHORT p = (PSHORT)pf;
	short temp = *p;
	*p = *(p+1);
	*(p+1) = temp;
}
///////////////////////////////////////////////////////////////////////////////
/**
 * get_dval() \n
 * OMのデータ（double型）を取得する \n
 * @param PMACRO_OBJ			pObj		I:マクロオブジェクトへのポインタ
 * @param BOOL					*bErr		O:エラーフラグ
 * @param void					*pHandle	I:IPPIハンドル
 *
 * @return double 取得した値
 *
 * @see 
 * @note
 */
double get_dval(PMACRO_OBJ pObj,BOOL *bErr,void *pHandle)
{
	BYTE *pData = (BYTE*)pObj;

	ASSERT(pObj != NULL);
	ASSERT(bErr != NULL);

	pData += sizeof(MACRO_OBJ);		// data head
	*bErr = FALSE;

//@@@@@
	TRACE0(("get_dval nflag=%d\n", pObj->nFlag));
	if(pObj->nFlag == CONSTF_F){
#ifdef	_LINUX
		// [SAKAUE_2000_09_04]
		// [不当なアドレス境界を使用して書き込みを行うとメモリアクセスエラーとなる]
		// [安易なキャストは禁止]
		// [ワーク変数fwkに一度コピーしてエンディアン変換を実行する]
		// [Start]
		float	fwk;
		memmove(&fwk,pData,sizeof(float));
#ifdef CPU_BIGEND
		IPSSChgEndian32( (long *)&fwk );
#endif	/* CPU_BIGEND */
		return((double)fwk);
		// [End]
#else	/* _LINUX */
		float *fp;
		fp = (float *)pData;
		return((double)*fp);
#endif	/* _LINUX */
	}
	if(pObj->nFlag == CONSTD_F){
#ifdef	_LINUX
		// [SAKAUE_2000_09_04]
		// [不当なアドレス境界を使用して書き込みを行うとメモリアクセスエラーとなる]
		// [安易なキャストは禁止]
		// [ワーク変数dwkに一度コピーしてエンディアン変換を実行する]
		// [Start]
		double	dwk;
		memmove(&dwk,pData,sizeof(double));
#ifdef	CPU_BIGEND
		IPSSChgEndian64( (double *)&dwk );
#endif	/* CPU_BIGEND */
		return(dwk);
		// [End]
#else	/* _LINUX */
		double *dp;
		dp = (double *)pData;
		return(*dp);
#endif	/* _LINUX */
	}
	if(pObj->nFlag == FLOAT_F || pObj->nFlag == DOUBLE_F){
		float fv=0.0;
#ifdef SH_4
		ADDRESS_NUM NumWk;
#endif /*SH_4*/
		ADDRESS_NUM *aNum;
#ifdef SH_4
		cpy_ADDRESS_NUM( &NumWk, (void *)pData );
		aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
		aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef _LINUX
		IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
		aNum->nType = TYPE_LOCALL;
		if(IPSSGetMemData(pHandle,aNum,&fv,1,0, INVALID_CHECK_PTMEM, false) < 0){
			*bErr = TRUE;
			return 0.0;
		}
///@#ifdef _LINUX
///@		IPSSChgEndian64( (double *)&dv );
///@#endif /* _LINUX */
#ifndef _LINUX
		SwapForFloat(&fv);
#endif
		return fv;
	}
	*bErr = TRUE;
	return((double)0);
}
///////////////////////////////////////////////////////////////////////////////
/**
 * set_val() \n
 * OMにデータ（整数）をセットする関数 \n
 * @param PMACRO_OBJ			pObj		I:マクロオブジェクトへのポインタ
 * @param long					val			I:セットするデータ
 * @param void					*pHandle	I:IPPIハンドル
 *
 * @return int					0:正常
 *								-1:エラー
 *
 * @see 
 * @note
 */
int set_val(PMACRO_OBJ pObj,long val,void *pHandle)
{
	int ret;
	BYTE *pData = (BYTE*)pObj;
	ADDRESS_NUM *aNum;
#ifdef SH_4
	ADDRESS_NUM NumWk;
#endif /*SH_4*/

	ASSERT(pObj != NULL);

	pData += sizeof(MACRO_OBJ);		// data head

//@@@@@
	TRACE0(("set_val nflag=%d\n", pObj->nFlag));
	if(pObj->nFlag == WORD_F || pObj->nFlag == LONG_F || pObj->nFlag == BIT_F){

#ifdef SH_4
		cpy_ADDRESS_NUM( &NumWk, (void *)pData );
		aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
		aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndianAdr( aNum );
		switch(pObj->nFlag){
		case WORD_F:
			val = val << 16;
			break;
		case BIT_F:
			val = val << 16;
			break;
		// [SAKAUE_2000_09_04]
		// [ダブルワードへの代入で代入値のPLC形式データ変換が未実行であった]
		// [その他(LONG_F以外)の条件に関しても検討する必要がある]
		// [Start]
		case LONG_F:
			val = (((DWORD)(val >> 16) & 0xffffL) | ((DWORD)(val & 0xffffL) << 16));
			break;
		// [End]
		}
#endif /* CPU_BIGEND */
#ifdef NB_V1 //デバック用
		TRACE0(("set_val SetMemData :val=%d\n", val));
#else
		TRACE0(("set_val SetMemData : HostID=%d,val=%d\n",
			aNum->data.localdevDev.xxx, val));
#endif

		if(IPSSSetMemData(pHandle,aNum,&val,1,0, INVALID_CHECK_PTMEM, false) != 0)
			return -1;
	} else if(pObj->nFlag >= BIT1_F && pObj->nFlag <= BIT8_F){
		char cVal[32];
		short nVal[32];
		int i,nBit;
#ifdef SH_4
		cpy_ADDRESS_NUM( &NumWk, (void *)pData );
		aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
		aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */
		nBit = (pObj->nFlag-BIT1_F+1)*4;

		if(IPSSIsLocalDevice(pHandle,aNum)){
			for(i=0;i<nBit;i++){
				nVal[i] = (val & (1<<i))? 1:0;
			}
			ret = IPSSSetMemData(pHandle,aNum,nVal,nBit,0, INVALID_CHECK_PTMEM, false);
		} else {
			for(i=0;i<nBit;i++){
				cVal[i] = (val & (1<<i))? 1:0;
			}
			ret = IPSSSetMemData(pHandle,aNum,cVal,nBit,0, INVALID_CHECK_PTMEM, false);
		}
		if(ret < 0)	/* write error */
			return -1;		/* error */
	} else {
		return -1;		/* error */
	}
	return 0;
}
///////////////////////////////////////////////////////////////////////////////
/**
 * set_dval() \n
 * OMにデータ（double）をセットする関数 \n
 * @param PMACRO_OBJ			pObj		I:マクロオブジェクトへのポインタ
 * @param double				val			I:セットするデータ
 * @param void					*pHandle	I:IPPIハンドル
 *
 * @return int					0:正常
 *								-1:エラー
 *
 * @see 
 * @note
 */
int set_dval(PMACRO_OBJ pObj,double val,void *pHandle)
{
	BYTE *pData = (BYTE*)pObj;

	ASSERT(pObj != NULL);

	pData += sizeof(MACRO_OBJ);		// data head

//@@@@@
	TRACE0(("set_dval nflag=%d\n", pObj->nFlag));
	if(pObj->nFlag == FLOAT_F || pObj->nFlag == DOUBLE_F){
		float fv = val;
		ADDRESS_NUM *aNum;
#ifdef SH_4
		ADDRESS_NUM NumWk;

		cpy_ADDRESS_NUM( &NumWk, (void *)pData );
		aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
		aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */
		aNum->nType = TYPE_LOCALL;
#ifndef _LINUX
		SwapForFloat(&fv);
#endif
		if(IPSSSetMemData(pHandle,aNum,&fv,1,0, INVALID_CHECK_PTMEM, false) != 0)
			return -1;
	} else {
		return -1;		/* error */
	}
	return 0;
}
///////////////////////////////////////////////////////////////////////////////
/**
 * get_stkval() \n
 * スタックSの値をスタックDに書き込むする関数 \n
 * @param PMACRO_STACK			s			I:書き込む元のマクロスタックのポインタ
 * @param PMACRO_STACK			d			I:書き込む先のマクロスタックのポインタ
 * @param void					*pHandle	I:IPPIハンドル
 *
 * @return int					0:正常
 *								-1:エラー
 *
 * @see 
 * @note
 */
int get_stkval(PMACRO_STACK s,PMACRO_STACK d,void *pHandle)
{
	BYTE *pData;
	BOOL bErr;

	ASSERT(s != NULL);
//@@@@@
	TRACE0(("get_stkval nflag=%X\n", s->nFlag));
	switch(s->nFlag){
		case ANS_INT_F:
			d->nFlag = s->nFlag;
			d->data.lv = s->data.lv;
			break;
		case ANS_FLOAT_F:
			d->nFlag = ANS_DOUBLE_F;
			d->data.dv = (double)s->data.fv;
			break;
		case ANS_DOUBLE_F:
			d->nFlag = s->nFlag;
			d->data.dv = s->data.dv;
			break;
		case ANS_DOUBLE_L:		/// todo . 2010/07/09 浮動小数点で計算した結果を最後整数値にするフラグ
			d->nFlag = s->nFlag;
			d->data.dv = s->data.dv;
			break;
		case CONST16_F:
		case CONST32_F:
		case BIT_F:
		case BIT1_F:
		case BIT2_F:
		case BIT3_F:
		case BIT4_F:
		case BIT5_F:
		case BIT6_F:
		case BIT7_F:
		case BIT8_F:
		case WORD_F:
		case LONG_F:
			d->nFlag = ANS_INT_F;
			d->data.lv = get_val(s->pObj,&bErr,pHandle);
			d->pObj = s->pObj;
			if(bErr) return -1;
			break;
		case CONSTF_F:
			d->nFlag = ANS_DOUBLE_F;
			d->data.dv = (double)get_fval(s->pObj,&bErr,pHandle);
			if(bErr) return -1;
			break;
		case FLOAT_F:
		case DOUBLE_F:
		case CONSTD_F:
			d->nFlag = ANS_DOUBLE_F;
			d->data.dv = get_dval(s->pObj,&bErr,pHandle);
			if(bErr) return -1;
			break;
		case CONSTSTR_F:
			pData = (BYTE*)s->pObj;
			pData += sizeof(MACRO_OBJ);		// data head
			d->nFlag = ANS_STR_F;
			d->data.wcp = (WCHAR*)pData;
			break;
		default:
			return -1;
	}
	d->pObj = s->pObj;
	return 0;
}
#ifdef _LINUX			// NSV3 POrting: swapping string
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
void swapString(short *str)
{
		for(int i=0;str[i]!=0;i++)
		str[i] = SWAPWORD(str[i]);
}
#endif

/**
 * マクロスタック情報のデータ部から文字列を取り出しnTypeに従った \n
 * 文字列を取得する関数です \n
 * 
 * @param PMACRO_STACK s \n
 *         I: マクロ情報スタックの先頭ポインタ \n
 * @param void *p \n
 *         O: 取得した文字列格納バッファにポインタ \n
 * @param int len \n
 *         I: 取得する文字列の最大サイズ(MAX_STRING_CHAR=256) \n
 * @param int nType \n
 *         I: 文字列タイプ \n
 * 				STRING_TYPE_M	: MULTIBYTE文字列取得 \n
 * 				STRING_TYPE_M2U	: MULTIBYTE→UNICODE変換した文字列取得 \n
 * 				STRING_TYPE_U	: UNICDE文字列取得 \n
 * 				STRING_TYPE_U2M	: UNICDE→MULTIBYTE変換した文字列取得 \n
 * @param void *pHandle \n
 *         I: 部品ハンドルのポインタ \n
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(ｱﾄﾞﾚｽ構造体取得失敗）\n
 *
 * @see ExecATOI(),ExecATOL(),ExecATOF(),ExecDFC(),ExecExec(),ExecHTOI(),\n
 *      ExecHTO(),ExecHARDCOPY(),ExecMSGBOX(),ExecSAVESCREEN(),ExecSENDSTR() \n
 *      ExecStrings(),ExecStringsW(),ExecSPRINTF(),ExecWinFunc() \n
 *
 */
int get_stkstr(PMACRO_STACK s,void *p,int len,int nType,void *pHandle)
{
	BYTE *pData;
	ADDRESS_NUM *aNum;
	char *str,tmp;
	WCHAR *wstr,*wp;
	int i,lRead;
#ifdef SH_4
	ADDRESS_NUM NumWk;
	WCHAR StrWk[MAX_STRING_CHAR+1];	// [SAKAUE_2000_09_04]
#endif /*SH_4*/

	ASSERT(s != NULL);

	pData = (BYTE*)s->pObj;
	pData += sizeof(MACRO_OBJ);		// data head
//@@@@@
	TRACE0(("get_stkstr nflag=%d\n", s->nFlag));
	switch(s->nFlag){
		case LONG_F:
		case WORD_F:
			lRead = (s->nFlag==WORD_F)? len:((len+1)/2);
#ifdef SH_4
			cpy_ADDRESS_NUM( &NumWk, (void *)pData );
			aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
			aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef CPU_BIGEND
			IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */
			switch(nType){
			case STRING_TYPE_M:
				if(IPSSGetMemData(pHandle,aNum,p,lRead/2,0, INVALID_CHECK_PTMEM, false) < 0)
					return -1;
				str = (char*)p;
	//========================================================================================
	//  [NSV3 Porting] : SWAP required
	//========================================================================================
#ifdef _LINUX			// NSV3 POrting: SWAP required while reading from memory
				swapString((short *)str);
#endif
				str[len] = 0;
				break;
			case STRING_TYPE_M2U:
				str = (char *)malloc((len+1)*sizeof(char));
				if(str == NULL) return -1;
				if(IPSSGetMemData(pHandle,aNum,str,lRead/2,0, INVALID_CHECK_PTMEM, false) < 0){
					free(str);
					return -1;
				}
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, str,len,(WCHAR*) p, len);
				free(str);
				wstr = (WCHAR*)p;
				wstr[len] = 0;
				break;
			case STRING_TYPE_U:
				if(IPSSGetMemData(pHandle,aNum,p,lRead,0, INVALID_CHECK_PTMEM, false) < 0)
					return -1;
				wstr = (WCHAR*)p;
#ifdef	CPU_BIGEND
				// [SAKAUE_2000_10_11  FFBI-219]
				// [エンディアン変換が未実行であった]
				// [Start]
				for(i=0;i<len;i++){
					if(wstr[i] == 0) break;
					wstr[i] = (((DWORD)(wstr[i] >> 8) & 0xffL) | ((DWORD)(wstr[i] & 0xffL) << 8));
				}
				// [End]
#endif	/* CPU_BIGEND */
				wstr[len] = 0;
				break;
			case STRING_TYPE_U2M:
				wstr = (WCHAR *)malloc((len+1)*sizeof(WCHAR));
				if(wstr == NULL) return -1;
				if(IPSSGetMemData(pHandle,aNum,wstr,lRead,0, INVALID_CHECK_PTMEM, false) < 0){
					free(wstr);
					return -1;
				}
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wstr,len,(char *)p, len, NULL, NULL);
				free(wstr);
				str = (char*)p;
				str[len] = 0;
				break;
			}
			break;
		case STRINGS_F:
			lRead = len;
#ifdef SH_4
			cpy_ADDRESS_NUM( &NumWk, (void *)pData );
			aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
			aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef CPU_BIGEND
			IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */
			switch(nType){
			case STRING_TYPE_M:
				if(IPSSGetMemData(pHandle,aNum,p,lRead,0, INVALID_CHECK_PTMEM, false) < 0)
					return -1;
				str = (char*)p;
				str[len] = 0;
				break;
			case STRING_TYPE_M2U:
				str = (char *)malloc((len+1)*sizeof(char));
				if(str == NULL) return -1;
				if(IPSSGetMemData(pHandle,aNum,str,lRead,0, INVALID_CHECK_PTMEM, false) < 0){
					free(str);
					return -1;
				}
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, str,len,(WCHAR*) p, len);
				free(str);
				wstr = (WCHAR*)p;
				wstr[len] = 0;
				break;
			case STRING_TYPE_U:
				if(IPSSGetMemData(pHandle,aNum,p,lRead*sizeof(WCHAR),0, INVALID_CHECK_PTMEM, false) < 0)
					return -1;
				wstr = (WCHAR*)p;
				wstr[len] = 0;
				break;
			case STRING_TYPE_U2M:
				wstr = (WCHAR *)malloc((len+1)*sizeof(WCHAR));
				if(wstr == NULL) return -1;
				if(IPSSGetMemData(pHandle,aNum,wstr,lRead*sizeof(WCHAR),0, INVALID_CHECK_PTMEM, false) < 0){
					free(wstr);
					return -1;
				}
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wstr,len,(char *)p, len, NULL, NULL);
				free(wstr);
				str = (char*)p;
				str[len] = 0;
				break;
			}
			break;
		case CONSTSTR_F:
			/* 文字列ﾃﾞｰﾀはUNICODEで格納されている */
			switch(nType){
			case STRING_TYPE_M:					/// MULTIBYTEデータ取得要求
			case STRING_TYPE_U2M:				/// UNICDE→MULTIBYTE変換要求
#ifdef	CPU_BIGEND
				// [SAKAUE_2000_09_04]
				// [固定文字列の場合のエンディアン変換が未実行であった]
				// [Start]
/// 2002.09.04 不正な領域までコピーしているので、実際のサイズ分エンディアン変換するように修正
/// mod by S.Nakata
///		MACRO_OBJ構造体
///		+---------------+ <-+-----------+
///		| nByteLen      |	|           |
///		+---------------+	| Header    |
///		| nCode			|	|   size    |
///		+---------------+	| (6byte)   | nByteLen
///		| nFlag			|	|           |
///		+---------------+ <-+---        |
///		| StringData    |	| len       |
///		+---------------+ <-+-----------+
				len = (s->pObj->nByteLen)-sizeof(MACRO_OBJ);	/// 実際の文字列ｻｲｽﾞを取得
				wp = (WCHAR*)pData;
				for(i=0;i<(len/2);i++){				/// 文字数分ﾙｰﾌﾟ（UNICODEﾃﾞｰﾀなのでlen/2となる）
					StrWk[i] = wp[i];				/// UNICODEﾃﾞｰﾀをﾜｰｸにｾｯﾄ
					if(StrWk[i] == 0) {break;}		/// 文字列の終わりかどうか判断
					StrWk[i] = (((DWORD)(StrWk[i] >> 8) & 0xffL) | ((DWORD)(StrWk[i] & 0xffL) << 8));
				}
				StrWk[i] = 0;						/// 念のため最後にNULLセット
// APT03-024不具合修正 全角の場合半分しか変換されない
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, StrWk,-1, (char*)p, len, NULL, NULL);
				// [End]
#else	/* CPU_BIGEND */
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData,-1, (char*)p, len, NULL, NULL);
#endif	/* CPU_BIGEND */
				break;
			case STRING_TYPE_U:
			case STRING_TYPE_M2U:
				wp = (WCHAR*)pData;
				wstr = (WCHAR*)p;
				for(i=0;i<len;i++){
					if(wp[i] == 0) break;
					wstr[i] = wp[i];
				}
				wstr[i] = 0;
				break;
			}
			break;
		default:
			return -1;
	}
	return 0;
}
///////////////////////////////////////////////////////////////////////////////
/**
 * set_stkstr() \n
 * スタックDに文字列をセットする関数 \n
 * @param PMACRO_STACK			d			I:セット先のマクロスタックのポインタ
 * @param void					p			I:セットする文字列へのポインタ
 * @param int					nType		I:文字列タイプ
 *								STRING_TYPE_M：マルチバイト文字列
 *								STRING_TYPE_M2U:マルチバイト文字列を取得してユニコードへ変換する
 *								STRING_TYPE_U：ユニコード文字列
 *								STRING_TYPE_U2M：ユニコード文字列を取得してマルチバイトへ変換する
 * @param void					*pHandle	I:IPPIハンドル
 *
 * @return int					0:正常
 *								-1:エラー
 *
 * @see 
 * @note
 */
int set_stkstr(PMACRO_STACK d,void *p,int nType,void *pHandle)
{
	BYTE *pData;
	ADDRESS_NUM *aNum;
	int len;
	char *str;
	WCHAR *wstr;
	int i,lWrite;
#ifdef SH_4
	ADDRESS_NUM NumWk;
#endif /*SH_4*/

	ASSERT(d != NULL);

	pData = (BYTE*)d->pObj;
	pData += sizeof(MACRO_OBJ);		// data head
#ifdef SH_4
	cpy_ADDRESS_NUM( &NumWk, (void *)pData );
	aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
	aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/
#ifdef CPU_BIGEND
	IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */
//@@@@@
	TRACE0(("set_stkstr nflag=%d\n", d->nFlag));
	switch(d->nFlag){
		case LONG_F:
		case WORD_F:
			switch(nType){
			case STRING_TYPE_M:
				str = (char*)p;
				len = strlen(str)+1;
				lWrite = (d->nFlag==WORD_F)? len:((len+1)/2);
				if((len % 2) != 0 && !IPSSIsLocalDevice(pHandle,aNum)){
					WORD wData;
					if(IPSSGetMemData(pHandle,aNum,&wData,1,(lWrite+1)/2-1, INVALID_CHECK_PTMEM, false) < 0)
						return -1;
					str[lWrite] = (wData >> 8);
				}
		//========================================================================================
		//  [NSV3 Porting] : Swap required
		//========================================================================================
#ifdef _LINUX			// NSV3 POrting: SWAP required while writing to memory
				swapString((short *)str);
#endif
				if(IPSSSetMemData(pHandle,aNum,str,(lWrite+1)/2,0, INVALID_CHECK_PTMEM, false) < 0)
					return -1;
				break;
			case STRING_TYPE_M2U:
				len = MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char*)p,-1, NULL, 0);
				lWrite = (d->nFlag==WORD_F)? len:((len+1)/2);
				wstr = (WCHAR *)malloc(len*sizeof(WCHAR));
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char*)p,-1, wstr, len);
				if(IPSSSetMemData(pHandle,aNum,wstr,lWrite,0, INVALID_CHECK_PTMEM, false) < 0){
					free(wstr);
					return -1;
				}
				free(wstr);
				break;
			case STRING_TYPE_U:
				wstr = (WCHAR*)p;
				for(i=0;;i++){
					if(wstr[i]==0) break;
				}
				len = i+1;
				lWrite = (d->nFlag==WORD_F)? len:((len+1)/2);
				if(IPSSSetMemData(pHandle,aNum,wstr,lWrite,0, INVALID_CHECK_PTMEM, false) < 0)
					return -1;
				break;
			case STRING_TYPE_U2M:
				wstr = (WCHAR*)p;
				len =WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wstr,-1,NULL,NULL, NULL, NULL);
				lWrite = (d->nFlag==WORD_F)? len:((len+1)/2);
				str = (char *)malloc(len*sizeof(char));
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wstr,len,str, len, NULL, NULL);
				if(IPSSSetMemData(pHandle,aNum,str,(lWrite+1)/2,0, INVALID_CHECK_PTMEM, false) < 0){
					free(str);
					return -1;
				}
				free(str);
				break;
			}
			break;
		case STRINGS_F:
			switch(nType){
			case STRING_TYPE_M:
				str = (char*)p;
				len = strlen(str)+1;
				lWrite = len;
				if(IPSSSetMemData(pHandle,aNum,str,lWrite,0, INVALID_CHECK_PTMEM, false) < 0)
					return -1;
				break;
			case STRING_TYPE_M2U:
				len = MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char*)p,-1, NULL, 0);
				lWrite = len;
				wstr = (WCHAR *)malloc(len*sizeof(WCHAR));
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char*)p,-1, wstr, len);
				if(IPSSSetMemData(pHandle,aNum,wstr,lWrite*sizeof(WCHAR),0, INVALID_CHECK_PTMEM, false) < 0){
					free(wstr);
					return -1;
				}
				free(wstr);
				break;
			case STRING_TYPE_U:
				wstr = (WCHAR*)p;
				for(i=0;;i++){
					if(wstr[i]==0) break;
				}
				len = i+1;
				lWrite =len;
				if(IPSSSetMemData(pHandle,aNum,wstr,lWrite*sizeof(WCHAR),0, INVALID_CHECK_PTMEM, false) < 0)
					return -1;
				break;
			case STRING_TYPE_U2M:
				wstr = (WCHAR*)p;
				len =WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wstr,-1,NULL,NULL, NULL, NULL);
				lWrite = len;
				str = (char *)malloc(len*sizeof(char));
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wstr,len,str, len, NULL, NULL);
				if(IPSSSetMemData(pHandle,aNum,str,lWrite,0, INVALID_CHECK_PTMEM, false) < 0){
					free(str);
					return -1;
				}
				free(str);
				break;
			}
			break;
		default:
			return -1;
	}
	return 0;
}
///////////////////////////////////////////////////////////////////////////////
/**
 * set_stkval() \n
 * スタックSの値をスタックDに書き込むする関数 \n
 * @param PMACRO_STACK			s			I:書き込む元のマクロスタックのポインタ
 * @param PMACRO_STACK			d			I:書き込む先のマクロスタックのポインタ
 * @param void					*pHandle	I:IPPIハンドル
 *
 * @return int					0:正常
 *								-1:エラー
 *
 * @see 
 * @note
 */
int set_stkval(PMACRO_STACK s,PMACRO_STACK d,void *pHandle)
{
	long lv;
	double dv;
//@@@@@
	TRACE0(("set_stkval nflag=%d\n", d->nFlag));

	ASSERT(d != NULL);

	switch(d->nFlag){
		case BIT_F:
		case BIT1_F:
		case BIT2_F:
		case BIT3_F:
		case BIT4_F:
		case BIT5_F:
		case BIT6_F:
		case BIT7_F:
		case BIT8_F:
		case WORD_F:
		case LONG_F:
			if(s->nFlag == ANS_INT_F)
				lv = s->data.lv;
			else if(s->nFlag == ANS_FLOAT_F)
				lv = (long)s->data.fv;
			else if(s->nFlag == ANS_DOUBLE_F) {
				/// todo 演算ﾏｸﾛ対応
				PMACRO_OBJ pObj = NULL;;
				dv = s->data.dv;
				if(d->pObj) {
					pObj = (PMACRO_OBJ)malloc(d->pObj->nByteLen);
					if (pObj == NULL) {
						return -1;
					}
					memmove(pObj, d->pObj, d->pObj->nByteLen);
					pObj->nFlag=FLOAT_F;
				}
				if(set_dval(pObj,dv,pHandle) < 0){
					free(pObj);
					return -1;
				}
				if (pObj) {
					free(pObj);
				}

				break;
			} else if(s->nFlag == ANS_DOUBLE_L) {
				/// todo . 2010/07/09 過去互換用に浮動小数点演算後、整数にキャストし書き込む
				lv = (long)s->data.dv;
				if(set_val(d->pObj,lv,pHandle) < 0) {
					return -1;
				}
			} else {
				return(-1);
			}

//@@@@@
			TRACE0(("set_stkval lvg=%ld(%ld)\n", lv, s->data.lv));
			if(set_val(d->pObj,lv,pHandle) < 0)
				return -1;
			break;
		case FLOAT_F:
		case DOUBLE_F:
			if(s->nFlag == ANS_INT_F)
				dv = (double)s->data.lv;
			else if(s->nFlag == ANS_FLOAT_F)
				dv = (double)s->data.fv;
			else if(s->nFlag == ANS_DOUBLE_F)
				dv = s->data.dv;
			else
				return(-1);
			if(set_dval(d->pObj,dv,pHandle) < 0)
				return -1;
			break;
		default:
			return(-1);
			break;
	}
	return(0);
}
///////////////////////////////////////////////////////
/**
* RunMacro() \n
* マクロメイン実行関数
*
* @param void*			pHandle <BR>
*					I:ユーザーハンドル
* @param int			nMacroSize <BR>
*					I:マクロのスタックサイズ
* @param void*			pObj <BR>
*					I:マクロのスタック情報ポインタ
* @param int			nEventNo <BR>
*					I:マクロのイベント種類
* @param void*			inpData <BR>
*					I:インプット情報（FINSマクロで使用する）
*
* @return int		0:正常<BR>
*					-1:エラー
* @see 
* @note
* @todo 1. 2004.04.06 NSV600:通知する場合、一旦ﾓﾆﾀ停止する
* @todo 2. 2005.02.14 NSV621:ﾏｸﾛ実行前に行っていたﾓﾆﾀ停止要求は、\n
*         各ﾏｸﾛ命令で必要な命令のみで行う。
* @todo 3. 2005.04.22 NSV6.22:CPROCとの排他制御用関数追加
* @todo 4. 2005.06.20 NSV6.24:2重起動防止策追加
* @todo 5.	2008.05.07 [APT07-058] 通信系マクロでタイムアウトが発生した場合、$SB46がONしない
* @todo 6.	2008.06.11 [NSV800] stk領域を初期化すると既存のSAP（if($W3123=H0094)）のマクロが動作しなくなる。今後もこの領域初期化してはいけない。
*/
DllExport int RunMacro(void *pHandle,int nMacroSize,void *pObj,int nEventNo,void *inpData)
{
	int ipreg = 0,stkp = 0,ret = 0;
	BYTE *p = NULL;
	PMACRO_OBJ pMacro = NULL;
	MACRO_STACK stk[MAX_PROG_LINES] ,sv={0} ;		/// todo 6. stkは、絶対初期化しないでください！！！既存のSAPが動作しなくなる
	FOR_TABLE forTb[MAX_FOR_NEST] = {0};
	char ifLevelTb[MAX_PROG_LINES] = {0};
	BOOL bFound = FALSE;
	int nIfLevel = 0,nIfCnt = 0;
	int nForNest = 0,nForCnt = 0;
	BOOL bError=FALSE;

	/// todo 4. 2005.06.20 V6.22見直し作業中に発見した不具合対策(2重ﾏｸﾛ起動防止)
	static BOOL bEnter = FALSE;				
	if ( bEnter == TRUE ){return -1;}			//	todo 4. 進入フラグ
	bEnter = TRUE;								//	todo 4. 進入フラグ

	/* 変数初期化 */
	ipreg = 0;
	stkp = 0;
	nIfLevel = 0;
	nForNest = 0;

	p = (BYTE*)pObj;
	if ( p == NULL ){		/// <NSDV6> T.Bessho ポインターのNULLチェックを追加
		bEnter = FALSE;		/// todo 4.
		return -1;
	}
	/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(ﾓﾆﾀとSB/SWのみ停止) APT04-058不具合があり再実装
	/// todo 2. NSV621: ﾓﾆﾀ性能改善（ﾓﾆﾀとSB/SW停止は、各命令で必要な場合のみ行う）
	/// todo 3. NSV622:CPROCと排他
	start_permit();
	while(ipreg < nMacroSize){
		pMacro = (PMACRO_OBJ)&p[ipreg];
//@@@@@
		TRACE0(("\nRunMacro start ByteLen=%d,Flag=%d,nCode=%d\n",
				pMacro->nByteLen, pMacro->nFlag, pMacro->nCode));
		if(pMacro->nFlag != OPECODE_F){		// stackにセットする
			stk[stkp].pObj = pMacro;
			stk[stkp++].nFlag = pMacro->nFlag;
		} else {
			if(pMacro->nCode == ICODE_IF){
				nIfLevel++;
				ifLevelTb[nIfLevel]=0;
			} else if(pMacro->nCode == ICODE_ENDIF){
				nIfLevel--;
			} else if(pMacro->nCode == ICODE_ELSEIF || pMacro->nCode == ICODE_ELSE){
				if(ifLevelTb[nIfLevel]){		/* 既に実施されているのでendifまでスキップ */
					bFound = FALSE;
					nIfCnt = 0;
					ipreg += pMacro->nByteLen;
					while(ipreg < nMacroSize){
						pMacro = (PMACRO_OBJ)&p[ipreg];
						if(pMacro->nCode==ICODE_IF){
							nIfCnt++;
						} else if(pMacro->nCode == ICODE_ENDIF){
							if(nIfCnt == 0){
								bFound = TRUE;
								nIfLevel--;				// 00.7.8 Bugfix
								break;
							}
							nIfCnt--;
						}
						ipreg += pMacro->nByteLen;
					}
					if(!bFound){
						bError = TRUE;
						break;
					}
				}
			} else if(pMacro->nCode == ICODE_THEN){	/* if then,elseif then */
				MACRO_STACK s0;
				get_stkval(&stk[--stkp],&s0,pHandle);
				if(s0.nFlag != ANS_INT_F){
					bError = TRUE;
					break;
				}
				if(s0.data.lv){		/* 成立 */
					ifLevelTb[nIfLevel]=1;
				} else {			/* 非成立 */
					bFound = FALSE;
					nIfCnt = 0;
					ipreg += pMacro->nByteLen;
					while(ipreg < nMacroSize){
						pMacro = (PMACRO_OBJ)&p[ipreg];
						if(pMacro->nCode==ICODE_IF){
							nIfCnt++;
						} else if(pMacro->nCode == ICODE_ELSEIF || pMacro->nCode==ICODE_ELSE){
							if(nIfCnt == 0){
								bFound = TRUE;
								break;
							}
						} else if(pMacro->nCode == ICODE_ENDIF){
							if(nIfCnt == 0){
								bFound = TRUE;
								break;
							}
							nIfCnt--;
						}
						ipreg += pMacro->nByteLen;
					}
					if(bFound){
						continue;
					} else {
						bError = TRUE;
						break;
					}
				}
			} else if(pMacro->nCode == ICODE_FOR){
				if(nForNest >= MAX_FOR_NEST){
					bError = TRUE;
					break;
				}
				ipreg += pMacro->nByteLen;
				pMacro = (PMACRO_OBJ)&p[ipreg];
				stk[stkp].pObj = pMacro;
				stk[stkp].nFlag = pMacro->nFlag;
				if(get_stkval(&stk[stkp],&sv,pHandle) < 0){
					bError = TRUE;
					break;
				}
				if(sv.nFlag != ANS_INT_F){
					bError = TRUE;
					break;
				}
				forTb[nForNest].ipreg = ipreg+pMacro->nByteLen;	/* for(n)の次 */
				forTb[nForNest].nLoop = sv.data.lv;
				forTb[nForNest].stkp = stkp;
				nForNest++;
				if(sv.data.lv <= 0){	/* loop cnt < 0 */
					bFound = FALSE;
					nForCnt = 0;
					while(ipreg < nMacroSize){
						pMacro = (PMACRO_OBJ)&p[ipreg];
						if(pMacro->nCode==ICODE_FOR){
							nForCnt++;
						} else if(pMacro->nCode == ICODE_NEXT){
							if(nForCnt == 0){
								bFound = TRUE;
								break;
							}
							nForCnt--;
						}
						ipreg += pMacro->nByteLen;
					}
					if(!bFound){
						bError = TRUE;
						break;
					}
				}
			} else if(pMacro->nCode == ICODE_NEXT || pMacro->nCode == ICODE_CONTINUE){
				if(nForNest == 0){
					bError = TRUE;
					break;
				}
				forTb[nForNest-1].nLoop--;
				if(forTb[nForNest-1].nLoop > 0){	/* loop 処理続行 */
					ipreg = forTb[nForNest-1].ipreg;
					stkp = forTb[nForNest-1].stkp;		// stackを戻す
					continue;
				} else {
					if(pMacro->nCode == ICODE_CONTINUE) goto Lfor_break;	// 2000.2.12 Bugfix
					else nForNest--;
				}
			} else if(pMacro->nCode == ICODE_BREAK){
				if(nForNest == 0){
					bError = TRUE;
					break;
				}
Lfor_break:
				bFound = FALSE;
				nForCnt = 0;
				while(ipreg < nMacroSize){
					pMacro = (PMACRO_OBJ)&p[ipreg];
					if(pMacro->nCode==ICODE_FOR){
						nForCnt++;
					} else if(pMacro->nCode == ICODE_NEXT){
						if(nForCnt == 0){
							bFound = TRUE;
							break;
						}
						nForCnt--;
					}
					ipreg += pMacro->nByteLen;
				}
				if(!bFound){
					bError = TRUE;
					break;
				}
			} else if(pMacro->nCode == ICODE_RETURN){
				MACRO_STACK s0;
//@@@@
				TRACE0(("ExecMain get_stkval call\n"));
				get_stkval(&stk[--stkp],&s0,pHandle);
				if(s0.nFlag != ANS_INT_F){
					bError = TRUE;
					break;
				} else {
					/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(全てのﾓﾆﾀ開始)
					/// todo 3. NSV622:CPROCと排他
					end_permit();
					PNLStartMonitorControl(pHandle, (MONITOR_MASK|SBSW_MASK) );
					bEnter = FALSE;		/// todo 4.
					return s0.data.lv;
				}
			} else {
//@@@@
				TRACE0(("ExecMain call code=%X\n", pMacro->nCode));
				ret = ExecMain(pMacro->nCode,stk,&stkp,pMacro,pHandle,nEventNo,inpData);
				if(ret < 0){
					if(ret == -1){
						if( TGCHK_MACRO_OK != PNLTgChkGetMacroResult() )
						{	// Revision IDエラーの場合は、ダイアログを出さずにタグ解決画面に移れるように、bErrorをTRUEにせずに、次の処理を行います。
							// 現在はOKでなければ、必ずRevisionIDエラーなので、処理のシンプルさとスピードを考えて上記判断処理としています。
							// エラーをリセットします。
							PNLTgChkSetMacroResult((int)TGCHK_MACRO_OK);
							break;
						} //EIP通信で無い場合、OKの場合（本来ありえない）は今までと同じ処理を行います。
						bError = TRUE;
						break;

					// todo 2. WRITECMEM、READCMEMなどで自動復帰ありでタイムアウトエラーの場合
					}else if( ret == -2 ){
						// エラーが発生した場合、$SB46をONする
						IPSSVsmSetSB( pHandle, IPSSGetSystemSBAddr( pHandle ) + PANEL_SYSCB_MACRO_ERR_FLAG, 1, 0 );			
					}
					/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(全てのﾓﾆﾀ開始)
					/// todo 3. NSV622:CPROCと排他
					end_permit();
					PNLStartMonitorControl(pHandle, (MONITOR_MASK|SBSW_MASK) );
					bEnter = FALSE;		/// todo 4.
					return -1;		/* 既にExecMainの中でエラー処理がすんでいる */
				}
				if(ret > 0) {
					/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(全てのﾓﾆﾀ開始)
					/// todo 3. NSV622:CPROCと排他
					end_permit();
					PNLStartMonitorControl(pHandle, (MONITOR_MASK|SBSW_MASK) );
					bEnter = FALSE;		/// todo 4.
					return ret;		/* Page change etc. */
				}
			}
		}
		ipreg += pMacro->nByteLen;
	}
	/// todo 1. NSV6: ﾓﾆﾀ制御処理追加(全てのﾓﾆﾀ開始) APT04-058不具合があり再実装
	/// todo 3. NSV622:CPROCと排他
	end_permit();
	PNLStartMonitorControl(pHandle, (MONITOR_MASK|SBSW_MASK) );
	bEnter = FALSE;		/// todo 4.
	if(bError){
		IPSSMacroError(pHandle,MACRO_RUN_ERR_PROGRAM,nEventNo);
		return -1;
	}
	return 0;
}
