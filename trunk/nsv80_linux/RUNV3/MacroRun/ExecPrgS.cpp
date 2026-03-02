/*	@(h) ExecProgS.cpp	[SAKAUE_2000_10_05  ページ番号が-1以下、4000以上の場合マクロエラーとする]
	@(h) ExecProgS.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(S??)
*/

// 修正履歴
// 2001.10.15 T.Shimizu 仕様追加 SETTIMEマクロを動作するように変更

#include "runv3commoninclude.h"
#include "apt2api.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef	_LINUX
#define SYS_MENU_MAX 3999
extern COMMON_DATA		*wincmn;					/* APT03-032 */
#endif


int ExecSAVESCREEN(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	_TCHAR str[MAX_STRING_CHAR+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

#ifdef _UNICODE
	if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
#else
	if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
		return -1;
#endif
#ifndef _LINUX
	IPSSHardCopy(pParam->pHandle,str,NULL);
#endif /* _LINUX */
	return 0;
}
int ExecSAVEDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	if(sv.data.lv > 0)		// 2000.2.10 Bugfix Dblock no.=1,2,3...
		dv.data.lv = IPSSAccessDBlock(pParam->pHandle,2,(short)sv.data.lv-1);
	else
		dv.data.lv = -1;
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
// 2000.2.10
int ExecSAVESMEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)			//[NSV3 Porting]
{
	MACRO_STACK sv,dv;
	int nFileNo,nSize,nType;
	void *p;
	ADDRESS_NUM aNum;
	_TCHAR szPath[MAX_PATH];
	FILE *fp;
	long lHead[8];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nFileNo = sv.data.lv;
	if(nFileNo < 0) return -1;
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nSize = sv.data.lv;
	if(nSize <= 0) return -1;
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nType = sv.data.lv;
	if(nType != 0 && nType != 1) return -1;
	dv.data.lv = 0;
	_stprintf(szPath,("%s\\Log"),IPSSGetProjectPath( pParam->pHandle ));
#ifndef _LINUX
	if(_taccess(szPath,0)){		// no directory
		CreateDirectory(szPath,NULL);	
	}
#endif //_LINUX
	memset(lHead,0,sizeof(lHead));
	if(nType == 0){		// CB
		p = (void *)malloc(nSize);
		if(p == NULL) return -1;
		aNum.nType = 9;		/* TYPE_CB */
		aNum.data.lCB = 0;
		if(IPSSGetMemData(pParam->pHandle,&aNum,p,nSize,0,INVALID_CHECK_PTMEM,false) < 0){
			dv.data.lv = -1;
		} else {
			lHead[0]=0;
			lHead[1]=nSize;
		}
	} else {			// CW
		p = (void *)malloc(nSize*sizeof(short));
		if(p == NULL) return -1;
		aNum.nType = 10;		/* TYPE_CW */
		aNum.data.lCW = 0;
		if(IPSSGetMemData(pParam->pHandle,&aNum,p,nSize,0,INVALID_CHECK_PTMEM,false) < 0){
			dv.data.lv = -1;
		} else {
			lHead[0]=1;
			lHead[1]=nSize*sizeof(short);
		}
	}
	if(dv.data.lv == 0){
		_stprintf(szPath,("%s\\Log\\Smem%d.bin"),IPSSGetProjectPath( pParam->pHandle ),nFileNo);
		fp = _tfopen(szPath,_T("wb"));
		if(fp){
			if(fwrite(lHead,sizeof(lHead),1,fp) == 1){
				if(fwrite(p,lHead[1],1,fp) != 1)
					dv.data.lv = -1;
			} else {
				dv.data.lv = -1;
			}
			fclose(fp);
		} else {
			dv.data.lv = -1;
		}
	}
	free(p);
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecSEC2HMS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	unsigned long uval;
	ADDRESS_NUM *aNum;
	BYTE *pData;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	uval = (unsigned long)sv.data.lv;
	pData = (BYTE*)dv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;
#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	if(dv.nFlag == WORD_F){
		short nVal[3];
		nVal[0] = (short)(uval % 60);
		uval /= 60;
		nVal[1] = (short)(uval % 60);
		uval /= 60;
		nVal[2] = (short)uval;
		if(IPSSSetMemData(pParam->pHandle,aNum,nVal,3,0, INVALID_CHECK_PTMEM, false) < 0){
			return -1;
		}
	} else if(dv.nFlag == LONG_F){
		long nVal[3];
		nVal[0] = (long)(uval % 60);
		uval /= 60;
		nVal[1] = (long)(uval % 60);
		uval /= 60;
		nVal[2] = (long)uval;
		if(IPSSSetMemData(pParam->pHandle,aNum,nVal,3,0, INVALID_CHECK_PTMEM, false) < 0){
			return -1;
		}
	} else {
		return -1;
	}
	return 0;
}
int ExecSENDCAPTION(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	dv.nFlag = ANS_INT_F;
	dv.data.lv = IPSSSendData2Parts(pParam->pHandle,-1,1,NULL);
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecSENDDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	return 0;
}
int ExecSENDKEY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	short nPage,nTb[2];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nTb[0] = (short)sv.data.lv;
	nTb[1] = 0;
	nPage = -2;		/* 入力中windowへ */

	dv.nFlag = ANS_INT_F;
	dv.data.lv = IPSSSendData2Parts(pParam->pHandle,nPage,2,nTb);
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecSENDCMD(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	short nPage,nTb[2];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nTb[0] = (short)sv.data.lv;
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nTb[1] = (short)sv.data.lv;
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nPage = (short)sv.data.lv;

	dv.nFlag = ANS_INT_F;
	dv.data.lv = IPSSSendData2Parts(pParam->pHandle,nPage,2,nTb);
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecSENDSTR(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	_TCHAR szStr[MAX_STRING_CHAR+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

#ifdef _UNICODE
	if(get_stkstr(&stk[--(*stkp)],szStr,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
#else
	if(get_stkstr(&stk[--(*stkp)],szStr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
		return -1;
#endif
	dv.nFlag = ANS_INT_F;
	dv.data.lv = IPSSSendData2Parts(pParam->pHandle,-1,0,szStr);
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/**
 * SETFOCUSマクロの処理です。 \n
 * パラメータで指定された部品IDにフォーカスを移動します。\n
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:エラー無し/-1:部品ID指定が無効(整数指定でない)、指定した部品IDにﾌｫｰｶｽｾｯﾄできなかった/ \n
 *              
 * @see ExecMain() \n
 * @note Ver5より実装する。\n
 *       部品ID=-1の場合、入力順序が先頭の機能部品にフォーカスをセットする。\n
 */
int ExecSETFOCUS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	short	nID;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F) {
		// 整数以外はｴﾗｰとする
		dv.data.lv = -1;
		goto MACRO_END;
	}
	nID = (short)sv.data.lv;
	if( nID < -1 || nID > 32767 ) {
		dv.data.lv = -1;
		goto MACRO_END;
	}

	if ( pParam->nEventNo == IPSS_MACRO_PAPGE_LOAD ||
		 pParam->nEventNo == IPSS_MACRO_PAGE_UNLOAD ||
		 pParam->nEventNo == IPSS_MACRO_PROJECT_LOAD ||
		 pParam->nEventNo ==  IPSS_MACRO_BEFORE_INPUT ||	// 数値・文字入力前実行マクロ
		 pParam->nEventNo ==  IPSS_MACRO_BEFORE_WRITE ) {	// 数値・文字書込み前実行マクロ
		// 2003.05.21 ProjectLoad,Pageload,PageEnd時ﾏｸﾛは実行しない
		// 2003.06.16 数値・文字入力前および書込み前実行マクロ時ﾏｸﾛは実行しないNSV5 5447不具合対応
		dv.data.lv = 0;
		goto MACRO_END;
	}
	/// フォーカスが既にセットされている場合は、何もしない
	if ( IPSSIsWindowOnInput(pParam->pHandle) ) {
		dv.data.lv = 0;
		goto MACRO_END;
	}
	// フォーカスをセットする
	dv.data.lv = IPSSSetFocus(pParam->pHandle,nID);
MACRO_END:
	// マクロからのリターン値セット
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return (int)dv.data.lv;
}

/////////////////////////////////////////////////////////////////////////////
/**
 * SETTIMEマクロの処理です。 \n
 * パラメータで指定された時刻にシステム時刻を設定する。\n
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:エラー無し/-1:部品ID指定が無効(整数指定でない)、指定した部品IDにﾌｫｰｶｽｾｯﾄできなかった/ \n
 *              
 * @see ExecMain() 
 * @todo 1. 2005.12.26 [NSJ654] Settimeﾏｸﾛ実行成功後、0702ｺﾏﾝﾄﾞ発行する。
 * @todo 2. 2007.06.26 [NSV700] 時刻変更後、MFに対して強制OFF処理実施する。
 * @note 	2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
*/
int ExecSETTIME(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv;
	ADDRESS_NUM *aNum;
	BYTE *pData;
	SYSTEMTIME	dt;
	BOOL bRet;
#ifdef SH_4
	ADDRESS_NUM NumWk;
#endif /*SH_4*/

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	memmove(&sv,&stk[--(*stkp)],sizeof(MACRO_STACK));

	/* V30_DB_5162 2002.12.18 T.Shimizu         */
	/* データ型が不正の場合はマクロエラーとする */
	if( (sv.nFlag!=WORD_F) && (sv.nFlag!=LONG_F) ){
		return( -1 );
	}

	pData = (BYTE*)sv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
#ifdef SH_4
	cpy_ADDRESS_NUM( &NumWk, (void *)pData );
	aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
	aNum = (ADDRESS_NUM*)pData;
#endif
#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	memset(&dt,0,sizeof(dt));

	if(sv.nFlag == WORD_F){
		short nVal[6];
#ifdef _LINUX
		WORD  wNum;
		WORD  wData[3];
		short i;
		short sRet;
		if(IPSSGetMemData(pParam->pHandle,aNum,wData,3,0, INVALID_CHECK_PTMEM, false) < 0){
			return( -1 );
		}
		/* BCD→BIN変換した値を設定する */
		for( i=0 ; i<3 ; i++ ){
			wNum = wData[i];
			wNum &= 0x00FF; 
// 2004-04-27	$SWのBCD／バイナリ対応
			nVal[i*2] = wNum;
			sRet = IPSSCnvSWBcdBin(pParam->pHandle, TYPE_DATE, CNVTYPE_BCD2BIN, &nVal[i*2]);
			if ( sRet == 0 ){
				return( -1 );
			}
			wNum = wData[i];
			wNum >>= 8;
			wNum &= 0x00FF; 
// 2004-04-27	$SWのBCD／バイナリ対応
			nVal[(i*2)+1] = wNum;
			sRet = IPSSCnvSWBcdBin(pParam->pHandle, TYPE_DATE, CNVTYPE_BCD2BIN, &nVal[(i*2)+1]);
			if ( sRet == 0 ){
				return( -1 );
			}
		}		
#else
		if(IPSSGetMemData(pParam->pHandle,aNum,nVal,6,0, false) < 0)
			return -1;
#endif
		dt.wSecond = nVal[0];		// 2000.2.10 Bugfix
		dt.wMinute = nVal[1];
		dt.wHour = nVal[2];
		dt.wDay = nVal[3];
		dt.wMonth = nVal[4];
		dt.wYear = nVal[5];
	} else if(sv.nFlag == LONG_F){
		short nVal[6];
#ifdef _LINUX
		WORD  wNum;
		WORD  wData[3];
		short i;
		short sRet;
		if(IPSSGetMemData(pParam->pHandle,aNum,wData,3,0, INVALID_CHECK_PTMEM, false) < 0){
			return( -1 );
		}
		/* BCD→BIN変換した値を設定する */
		for( i=0 ; i<3 ; i++ ){
			wNum = wData[i];
			wNum &= 0x00FF; 
// 2004-04-27	$SWのBCD／バイナリ対応
			nVal[i*2] = wNum;
			sRet = IPSSCnvSWBcdBin(pParam->pHandle, TYPE_DATE, CNVTYPE_BCD2BIN, &nVal[i*2]);
			if ( sRet == 0 ){
				return( -1 );
			}
			wNum = wData[i];
			wNum >>= 8;
			wNum &= 0x00FF; 
// 2004-04-27	$SWのBCD／バイナリ対応
			nVal[(i*2)+1] = wNum;
			sRet = IPSSCnvSWBcdBin(pParam->pHandle, TYPE_DATE, CNVTYPE_BCD2BIN, &nVal[(i*2)+1]);
			if ( sRet == 0 ){
				return( -1 );
			}
		}		
#else
		if(IPSSGetMemData(pParam->pHandle,aNum,nVal,6,0, false) < 0)
			return -1;
#endif
		dt.wSecond = nVal[0];		// 2000.2.10 Bugfix
		dt.wMinute = nVal[1];
		dt.wHour = nVal[2];
		dt.wDay = nVal[3];
		dt.wMonth = nVal[4];
		dt.wYear = nVal[5];
	} else {
		return -1;
	}
#ifdef _LINUX
	/* 日時の範囲チェックを行う */
	if ( dt.wYear < 0 || dt.wYear > 99 ){
		return(-1);
	}
	if ( dt.wMonth < 1 || dt.wMonth > 12 ){
		return(-1);
	}
	if ( dt.wDay < 1 || dt.wDay > 31 ){
		return(-1);
	}
	if ( dt.wHour < 0 || dt.wHour > 23 ){
		return(-1);
	}
	if ( dt.wMinute < 0 || dt.wMinute > 59 ){
		return(-1);
	}
	if ( dt.wSecond < 0 || dt.wSecond > 59 ){
		return(-1);
	}
	dt.wYear += 2000;				/* 2000年代にする */
	bRet = SetLocalTime(&dt);
	if ( bRet == FALSE ){
		return( -1 );
	}
	/* APT03-032 時間変更時はスクリーンセーバ時刻を更新する */
	time(wincmn->getpStartTime());

	/// todo 1. [NSJ654] NSJの場合、CPUﾕﾆｯﾄに更新時刻を通知する。
	if( getNSJ() ) {
		///  cmd="0,0,0,0702YYMMDDhhmmssww,0,0,0,0,$TR0,0" 
		char 	cmd[(MAX_COMM_BUF_SIZ+1)];
		GetLocalTime(&dt);
		sprintf(cmd,"0,0,0,0702%02d%02d%02d%02d%02d%02d%02d,0,0,0,0,$TR30,0",
			(dt.wYear-2000),dt.wMonth,dt.wDay,dt.wHour,dt.wMinute,dt.wSecond,dt.wDayOfWeek);
		if( IPSSSendReciveCommand(pParam->pHandle, cmd) < 0 ) {
			return( -1 );
		}
	}
#else
	SetLocalTime(&dt);
#endif
	/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
	IPSSSetLogoutLastTime(pParam->pHandle);
	
	/// todo 2. [NSV700] MF部品に対して強制OFF処理実行
	IPSSEventCompulsionRelease( pParam->pHandle );

	return 0;
}
/*
 * @todo 1. 2005.10.8 [NSV627]ｼｽﾃﾑﾒﾆｭｰ画面内は、画面番号4000以上を認める
**/
int ExecSHOWPAGE(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	/// toto 1. 2005.10.08 [NSV627]ﾕｰｻﾞ画面のみ検査
	short nSysMenu=0;
	nSysMenu=IPSSIsSystemMenu( pParam->pHandle,-1 );
	if( nSysMenu == -1 ) {
		return -1;
	}
	if( nSysMenu == 0 ) {
		// [SAKAUE_2000_10_05]
		// [ページ番号が-1以下、4000以上の場合マクロエラーとする]
		if(sv.data.lv < 0 || sv.data.lv > SYS_MENU_MAX){
			return -1;
		}
	}
	IPSSPnlCommandButton(pParam->pHandle,0,sv.data.lv);
	return 1;
}
/**
 * SHOWPAGEBCDマクロの処理です。 \n
 * BCDで指定された画面番号を開きます。\n
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:エラー無し/-1:パラメータの画面番号(BCD)が範囲外(1～3999)である。/ \n
 *              
 * @see ExecMain() \n
 * @note Ver6より実装する。\n
 *       
 */

int ExecSHOWPAGEBCD(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv;

	long	lPageNum = 0;		// Add 2004/02/20 
	short	sErr = 0;			// Add 2004/02/20 

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	// [S] <NSDV6> 2004/02/20 T.Bessho
	// BCD→BIN変換する
	lPageNum = (long)IPSSConvBcd2Bin((WORD)sv.data.lv, 0, 0, &sErr, 4);
	// BIN変換した画面番号のチェックを行う
	// 範囲外の時は-1をReturnする
	if ((lPageNum < 0) || (lPageNum > SYS_MENU_MAX) || (sErr != 0))
	{
		return -1;
	}

	IPSSPnlCommandButton(pParam->pHandle,0,lPageNum);
	// [E] <NSDV6> 2004/02/20 T.Bessho

	return 1;
}
int ExecSHOWSYSTEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	return 1;
}
/*
	SQRT -> ExecMath
*/
int ExecSTARTBUZZER(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	return 0;
}
int ExecSTOPBUZZER(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	return 0;
}
int ExecSUM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	int i,size;
	ADDRESS_NUM *aNum;
	BYTE *pData;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	size = sv.data.lv;
	if(size <= 0)
		return -1;
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	pData = (BYTE*)dv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;

	IPSSChgEndianAdr( aNum );

/* XXX */
	if(dv.nFlag == WORD_F){
		short nVal;
		long sum = 0;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&nVal,1,i, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			sum += (long)nVal;
		}
		dv.nFlag = ANS_INT_F;
		dv.data.lv = sum;
	} else if(dv.nFlag == LONG_F){
		long lVal;
		long sum = 0;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&lVal,1,i*2, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			sum += lVal;
		}
		dv.nFlag = ANS_INT_F;
		dv.data.lv = sum;
	} else if(dv.nFlag == FLOAT_F){
		double dVal;
		double sum = 0;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&dVal,1,i*4, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			sum += dVal;
		}
		dv.nFlag = ANS_DOUBLE_F;
		dv.data.dv = sum;
	} else {
		return -1;
	}
/* XXX */
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecStrings(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	int size,nPos,i,nCnt;
	char sstr[MAX_STRING_CHAR+1],dstr[MAX_STRING_CHAR*2+1];
	unsigned char c;
	WCHAR wsstr[MAX_STRING_CHAR+1],wdstr[MAX_STRING_CHAR*2+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

//2000/12/14 R-630 STRW2MでNULの後にごみが入る Add by Y.Tsuji.
	memset(sstr, 0, sizeof(sstr));
	memset(dstr, 0, sizeof(dstr));
	memset(wsstr, 0, sizeof(wsstr));
	memset(wdstr, 0, sizeof(wdstr));
//2000/12/14 R-630 STRW2MでNULの後にごみが入る End;
	switch(nCode){
	case 332:		/* strcat */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		if(get_stkstr(&stk[--(*stkp)],dstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		memmove(&dv,&stk[*stkp],sizeof(MACRO_STACK));
		strcat(dstr,sstr);
		if(set_stkstr(&dv,dstr,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		break;
	case 333:		/* strcmp */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		if(get_stkstr(&stk[--(*stkp)],dstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		dv.data.lv = strcmp(dstr,sstr);
		dv.nFlag = ANS_INT_F;
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
		break;
	case 334:		/* strcpy */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		// NSV3 Porting: SWAP required for string display input handling (writing)
		// SWAPSTR(sstr)		:TBD
#ifndef _LINUX
		for(int i=0;sstr[i]!=0;i=i+2)
		{
			char temp = sstr[i];
			sstr[i] = sstr[i+1];
			sstr[i+1] = temp;
		}
#endif
		if(set_stkstr(&dv,sstr,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		break;
	case 335:		/* stricmp */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		if(get_stkstr(&stk[--(*stkp)],dstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
#ifdef _LINUX
		dv.data.lv = strcmp(dstr,sstr);
#else //_LINUX
		dv.data.lv = stricmp(dstr,sstr);
#endif //_LINUX
		dv.nFlag = ANS_INT_F;
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
		break;
	case 336:		/* strleft */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		size = sv.data.lv;
		if(size < 0 || size > MAX_STRING_CHAR) return -1;
		if(size == 0) return 0;
		if(get_stkstr(&stk[--(*stkp)],wsstr,MAX_STRING_CHAR,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		wsstr[size]=0;
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,wsstr,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		break;
	case 337:		/* strltrim */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		for(i=0;i<(int)strlen(sstr);i++){
			if(sstr[i] != ' ') break;
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,&sstr[i],STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		break;
	case 338:		/* strlen */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		dv.data.lv = (long)strlen(sstr);
		dv.nFlag = ANS_INT_F;
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
		break;
	case 339:		/* strlwr */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		for(i=0;i<(int)strlen(sstr);i++){
			c = sstr[i];
			if(c >= 0x80 && c < 0xa0 || c >= 0xe0 && c<=0xff){
				i++;
			} else if(c >='A' && c <='Z'){
				sstr[i] = c-'A'+'a';
			}
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,sstr,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		break;
	case 340:		/* strmid */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		size = sv.data.lv;
		if(size < 0 || size > MAX_STRING_CHAR) return -1;
		if(size == 0) return 0;
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		nPos = sv.data.lv-1;		// 1が先頭位置 2000.2.10 Bugfix
		if(nPos < 0 || nPos > MAX_STRING_CHAR) return -1;
		if(get_stkstr(&stk[--(*stkp)],wsstr,MAX_STRING_CHAR,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		for(i=0,nCnt=0;i<MAX_STRING_CHAR;i++){		// 2000.2.10 Bugfix
			if(wsstr[i]==0) break;
			nCnt++;
		}
		if(nPos >= nCnt){
			wdstr[0]=0;
		} else {
			for(i=0;i<size;i++){
				wdstr[i] = wsstr[i+nPos];
				if(wdstr[i]==0) break;
			}
			wdstr[i]=0;// 2000.2.10 Bugfix
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,wdstr,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		break;
	case 341:		/* strm2w */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,sstr,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		break;
	case 342:		/* strright */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		size = sv.data.lv;
		if(size < 0 || size > MAX_STRING_CHAR) return -1;
		if(size == 0) return 0;
		if(get_stkstr(&stk[--(*stkp)],wsstr,MAX_STRING_CHAR,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		for(i=0,nCnt=0;i<MAX_STRING_CHAR;i++){		// 2000.2.10 Bugfix
			if(wsstr[i]==0) break;
			nCnt++;
		}
		if(nCnt < size)
			i = 0;
		else
			i = nCnt-size;
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,&wsstr[i],STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		break;
	case 343:		/* strrtrim */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		for(i=(int)strlen(sstr)-1;i>=0;i--){
			if(sstr[i] != ' '){
				sstr[i+1] = 0;
				break;
			}
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,sstr,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		break;
	case 344:		/* strtrim */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		for(i=(int)strlen(sstr)-1;i>=0;i--){
			if(sstr[i] != ' '){
				sstr[i+1] = 0;
				break;
			}
		}
		for(i=0;i<(int)strlen(sstr);i++){
			if(sstr[i] != ' ') break;
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,&sstr[i],STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		break;
	case 345:		/* strupr */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		for(i=0;i<(int)strlen(sstr);i++){
			c = sstr[i];
			if(c >= 0x80 && c < 0xa0 || c >= 0xe0 && c<=0xff){
				i++;
			} else if(c >='a' && c <='z'){
				sstr[i] = c-'a'+'A';
			}
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,sstr,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		break;
	case 346:		/* strw2m */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,sstr,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
		break;
	}
	// リターン用に０をセット
	dv.nFlag = ANS_INT_F;
	dv.data.lv = 0;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecStringsW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	int size,nPos,i,nCnt;
	char sstr[MAX_STRING_CHAR+1],dstr[MAX_STRING_CHAR*2+1];
	unsigned char c;
	WCHAR wsstr[MAX_STRING_CHAR+1],wdstr[MAX_STRING_CHAR*2+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

//2000/12/14 R-630 STRW2MでNULの後にごみが入る Add by Y.Tsuji.
	memset(sstr, 0, sizeof(sstr));
	memset(dstr, 0, sizeof(dstr));
	memset(wsstr, 0, sizeof(wsstr));
	memset(wdstr, 0, sizeof(wdstr));
//2000/12/14 R-630 STRW2MでNULの後にごみが入る End;
	switch(nCode){
	case 349:		/* strcatw */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		if(get_stkstr(&stk[--(*stkp)],dstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		memmove(&dv,&stk[*stkp],sizeof(MACRO_STACK));
		strcat(dstr,sstr);
		if(set_stkstr(&dv,dstr,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		break;
	case 350:		/* strcmpw */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		if(get_stkstr(&stk[--(*stkp)],dstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		dv.data.lv = strcmp(dstr,sstr);
		dv.nFlag = ANS_INT_F;
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
		break;
	case 351:		/* strcpyw */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,sstr,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		break;
	case 352:		/* stricmpw */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		if(get_stkstr(&stk[--(*stkp)],dstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
#ifdef _LINUX
		dv.data.lv = strcmp(dstr,sstr);
#else //_LINUX
		dv.data.lv = stricmp(dstr,sstr);
#endif //_LINUX
		dv.nFlag = ANS_INT_F;
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
		break;
	case 353:		/* strleftw */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		size = sv.data.lv;
		if(size < 0 || size > MAX_STRING_CHAR) return -1;
		if(size == 0) return 0;
		if(get_stkstr(&stk[--(*stkp)],wsstr,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
			return -1;
		wsstr[size]=0;
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,wsstr,STRING_TYPE_U,pParam->pHandle) < 0)		// 2000.2.10 Bugfix
			return -1;
		break;
	case 354:		/* strltrimw */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		for(i=0;i<(int)strlen(sstr);i++){
			if(sstr[i] != ' ') break;
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,&sstr[i],STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		break;
	case 355:		/* strlenw */
		if(get_stkstr(&stk[--(*stkp)],wsstr,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
			return -1;
		for(i=0,nCnt=0;i<MAX_STRING_CHAR;i++){
			if(wsstr[i]==0) break;
			nCnt++;
		}
		dv.data.lv = (long)nCnt;
		dv.nFlag = ANS_INT_F;
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
		break;
	case 356:		/* strlwrw */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		for(i=0;i<(int)strlen(sstr);i++){
			c = sstr[i];
			if(c >= 0x80 && c < 0xa0 || c >= 0xe0 && c<=0xff){
				i++;
			} else if(c >='A' && c <='Z'){
				sstr[i] = c-'A'+'a';
			}
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,sstr,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		break;
	case 357:		/* strmidw */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		size = sv.data.lv;
		if(size < 0 || size > MAX_STRING_CHAR) return -1;
		if(size == 0) return 0;
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		nPos = sv.data.lv-1;		// 1が先頭位置 2000.2.10 Bugfix
		if(nPos < 0 || nPos > MAX_STRING_CHAR) return -1;
		if(get_stkstr(&stk[--(*stkp)],wsstr,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
			return -1;
		for(i=0,nCnt=0;i<MAX_STRING_CHAR;i++){		// 2000.2.10 Bugfix
			if(wsstr[i]==0) break;
			nCnt++;
		}
		if(nPos >= nCnt){
			wdstr[0]=0;
		} else {
			for(i=0;i<size;i++){
				wdstr[i] = wsstr[i+nPos];
				if(wdstr[i]==0) break;
			}
			wdstr[i]=0;		// 2000.2.10 Bugfix
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,wdstr,STRING_TYPE_U,pParam->pHandle) < 0)
			return -1;
		break;
	case 358:		/* strrightw */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		size = sv.data.lv;
		if(size < 0 || size > MAX_STRING_CHAR) return -1;
		if(size == 0) return 0;
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
			return -1;
		for(i=0,nCnt=0;i<MAX_STRING_CHAR;i++){		// 2000.2.10 Bugfix
			if(wsstr[i]==0) break;
			nCnt++;
		}
		if(nCnt < size)
			i = 0;
		else
			i = nCnt-size;
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,&wsstr[i],STRING_TYPE_U,pParam->pHandle) < 0)
			return -1;
		break;
	case 359:		/* strrtrimw */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		for(i=(int)strlen(sstr)-1;i>=0;i--){
			if(sstr[i] != ' '){
				sstr[i+1] = 0;
				break;
			}
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,sstr,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		break;
	case 360:		/* strtrimw */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		for(i=(int)strlen(sstr)-1;i>=0;i--){
			if(sstr[i] != ' '){
				sstr[i+1] = 0;
				break;
			}
		}
		for(i=0;i<(int)strlen(sstr);i++){
			if(sstr[i] != ' ') break;
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,&sstr[i],STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		break;
	case 361:		/* struprw */
		if(get_stkstr(&stk[--(*stkp)],sstr,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
		for(i=0;i<(int)strlen(sstr);i++){
			c = sstr[i];
			if(c >= 0x80 && c < 0xa0 || c >= 0xe0 && c<=0xff){
				i++;
			} else if(c >='a' && c <='z'){
				sstr[i] = c-'a'+'A';
			}
		}
		memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
		if(set_stkstr(&dv,sstr,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
		break;
	}
	// リターン用に０をセット
	dv.nFlag = ANS_INT_F;
	dv.data.lv = 0;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecSPRINTF(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	int size,j,k,nDest,nArgIndex;
	short nArgs;
	unsigned char cc;
	BOOL bStr,bLoop;
	BYTE *pData;
	char sstr[MAX_STRING_CHAR+1],dstr[MAX_STRING_CHAR*2+1];
	char strform[MAX_STRING_CHAR+1],strwk[MAX_STRING_CHAR+1],strwk1[MAX_STRING_CHAR+1];

	ASSERT(pParam != NULL);

	pData = (BYTE*)pParam->pMacro;	/* pData = sprintf code */
	pData += sizeof(MACRO_OBJ);
	memcpy(&nArgs,pData,sizeof(short));
	if(nArgs <= 0) return -1;		/* wrong obj */

	ASSERT(stkp != NULL);

	(*stkp) -= nArgs;
	size = nArgs-2;
	if(size < 0) return -1;

	ASSERT(stk != NULL);

	if(get_stkstr(&stk[*stkp+1],sstr,MAX_STRING_CHAR,
		(nCode == ICODE_SPRINTF)? STRING_TYPE_M:STRING_TYPE_U2M,pParam->pHandle) < 0){
		return -1;
	}
	memset(dstr,0,sizeof(dstr));
	nDest = 0;
	nArgIndex = 0;
	for(j=0;j<(int)strlen(sstr);j++){
		cc = sstr[j];
		if(cc == '%'){
			if(sstr[j+1] == '%'){
				dstr[nDest++] = cc;
				j++;
			} else {
				bStr = FALSE;
				for(k=0;k<MAX_STRING_CHAR;k++){
					if(sstr[j+k]==0 || sstr[j+k]==' ') break;
					strform[k] = sstr[j+k];
					bLoop = TRUE;
					switch(sstr[j+k]){
						case 's':
						case 'S':
							bStr = TRUE;
							bLoop = FALSE;
							k++;
							break;
						case 'c':
						case 'C':
						case 'd':
						case 'D':
						case 'e':
						case 'E':
						case 'f':
						case 'g':
						case 'G':
						case 'i':
						case 'o':
						case 'p':
						case 'u':
						case 'x':
						case 'X':
							bLoop = FALSE;
							k++;
							break;
					}
					if(!bLoop) break;
				}
				strform[k] = 0;
				if(bStr){
					if(get_stkstr(&stk[*stkp+2+nArgIndex],strwk1,MAX_STRING_CHAR,
						(nCode==ICODE_SPRINTF)? STRING_TYPE_M:STRING_TYPE_U2M,pParam->pHandle) < 0){
						return -1;
					}
					sprintf(strwk,strform,strwk1);
				} else {
					if(get_stkval(&stk[*stkp+2+nArgIndex],&dv,pParam->pHandle) < 0)
						return -1;
					if(dv.nFlag == ANS_INT_F)
						sprintf(strwk,strform,dv.data.lv);
					else if(dv.nFlag == ANS_DOUBLE_F)
						sprintf(strwk,strform,dv.data.dv);
					else
						return -1;
				}
				if(strlen(dstr)+strlen(strwk) > MAX_STRING_CHAR){
					goto ExitLoop;
				}
				strcat(&dstr[nDest],strwk);
				j = j+k-1;
				nDest += (int)strlen(strwk);
				nArgIndex++;
				if(nArgIndex >= size)
					break;
			}
		} else if(cc>=0x80 && cc<0xa0 || cc>=0xe0){
			dstr[nDest++] = cc;
			dstr[nDest++] = sstr[++j];
		} else {
			dstr[nDest++] = cc;
		}
	}
ExitLoop:
	memmove(&dv,&stk[*stkp],sizeof(MACRO_STACK));
	if(set_stkstr(&dv,dstr,(nCode==ICODE_SPRINTF)? STRING_TYPE_M:STRING_TYPE_M2U,pParam->pHandle) < 0)
		return -1;
	return 0;
}
int ExecSETVIEWPOS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	long x,y;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	y = sv.data.lv;
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	x = sv.data.lv;
	dv.nFlag = ANS_INT_F;
	dv.data.lv = IPSSSetViewPos(pParam->pHandle,x,y);
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}

/**
 * SWAPマクロの処理です。 \n
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:エラー無し !0:エラー有り \n
 *              
 * @see ExecMain() \n
 *
 */
int ExecSWAP(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	ADDRESS_NUM *pNum = NULL;					/* S:スワップ処理を開始する$Wの番号 */
	int nSize = 0;								/* n:スワップ処理を実施するワード数 */

	MACRO_STACK s1,s2;							/* s1:引数Sについて、s2:引数nについて */
	void *sp = NULL;							/* データ格納 */
	long lMax=0;								/* $W・$SWの上限（$W－デバイスライブラリ以外：32767 デバイスライブラリ:65535）*/
	
	/* WORK用の変数 */
	int i;
	BYTE *pData = NULL;
	WORD wWk,*pwsp;
	POMRON_DEVICE pOmronDev = NULL;
	ADDRESS_NUM *pNumWk = NULL;
	ADDRESS_NUM aNumWk;
#ifdef SH_4
	ADDRESS_NUM aNumWk_SH4;
#endif

	/* 分割処理用の変数 */
	int GET_SIZE,SET_SIZE;
	short *pMemData;
	short nLoop;
	int nWk1;
#ifdef _LINUX
	int nWk2;
#endif
	short nGetSize,nSetSize;
	int nOffset;

	/* スワップ処理を実施するワード数を取得 */
	get_stkval(&stk[--(*stkp)],&s2,pParam->pHandle);
	if(s2.nFlag != ANS_INT_F){
		return -1;
	}
	nSize = s2.data.lv;
	
	/* スワップ処理を開始する$Wの番号を取得 */
	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	pData = (BYTE*)s1.pObj;
	pData += sizeof(MACRO_OBJ);

#ifdef SH_4
	cpy_ADDRESS_NUM( &aNumWk_SH4, (void *)pData );
	pNum = (ADDRESS_NUM*)&aNumWk_SH4;
#else /*SH_4*/
	pNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( pNum );
#endif /* CPU_BIGEND */

	/* 引数チェック開始 */
	
	/* 引数nが0以下であるかチェック*/
	if(nSize <= 0){
		return -1;
	}
	/* 引数nが$SW指定されていないかチェック */
	if(s2.pObj->nFlag == WORD_F){
		pData = (BYTE*)s2.pObj;
		pData += sizeof(MACRO_OBJ);
#ifdef SH_4
		cpy_ADDRESS_NUM( &aNumWk, (void *)pData );
		pNumWk = (ADDRESS_NUM*)&aNumWk;
#else /*SH_4*/
		pNumWk = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
		IPSSChgEndianAdr( pNumWk );
#endif /* CPU_BIGEND */

		pOmronDev = (POMRON_DEVICE)&(pNumWk->data.localdevDev);
#ifdef _LINUX
		if(pOmronDev->nDev == DEV_SW){
#else
		if(pOmronDev->nDev == $SW){
#endif
			return -1;
		}
	}	
	/* 引数Sに$SWが指定されていないか */
	pOmronDev = (POMRON_DEVICE)&(pNum->data.localdevDev);
#ifdef _LINUX
	if(pOmronDev->nDev == DEV_SW){
#else
	if(pOmronDev->nDev == $SW){
#endif
		return -1;
	}

	/* ロングワードアドレス指定の場合、ワードアドレス指定に変換する */
	if(pNum->nType == 13){	/* TYPE_LOCALL */
		pNum->nType = 12;	/* TYPE_LOCAL */
	}

	/* アクセスエラーのチェック（テストランのみ） */
#ifndef _LINUX
	pOmronDev = (POMRON_DEVICE)&(pNum->data.localdevDev);
	lMax = (pOmronDev->lAddress <= 32767) ? 32768:65536;
	if((pOmronDev->lAddress + nSize) > lMax){
		return -1;
	}
#endif

	/* 引数チェック終了 */

	sp = (void *)malloc(nSize*sizeof(WORD));
	if(sp==NULL){
		return -1;
	}

	/* スワップを開始する$Wの番号から スワップ処理を実施するワード数分データを取得					*/
	/* IPSSGetMemData()では一度に256チャネル分しか取得できないので、256チャネルずつ分割して取得する */
	pMemData = (short*)sp;
	memcpy(&aNumWk,pNum,sizeof(ADDRESS_NUM));
	pOmronDev = (POMRON_DEVICE)&(aNumWk.data.localdevDev);
#ifdef _LINUX
	GET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
#else
	GET_SIZE = ((pOmronDev->lAddress)%2000 == 0) ? 1999 : 2000;
#endif
	nLoop = nSize/GET_SIZE+1;
	nWk1 = nSize;
	nOffset = 0;
	
	for(i=0;(i<nLoop) && (nWk1>0);i++){
		nGetSize = (nWk1 < GET_SIZE) ? nWk1 : GET_SIZE;
#ifdef _LINUX
		/* MAX(32767あるいは65535)付近の対応 */
		if((pOmronDev->nDev == DEV_W) && ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nGetSize > 32768)) || ((pOmronDev->lAddress >= 32768) && (pOmronDev->lAddress + nGetSize > 65536))){
 			nWk2 = (pOmronDev->lAddress < 32768) ? (32768 - pOmronDev->lAddress) : (65536 - pOmronDev->lAddress);
 			if(IPSSGetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nWk2,0, INVALID_CHECK_PTMEM, false) < 0){
	 			free(sp);
 				sp=NULL;
 				return -1;
			}
 		}
#endif
		if(IPSSGetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nGetSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(sp);
			sp =NULL;
			return -1;
		}
//		aNumWk.data.localdevDev.lAddress += GET_SIZE;		//NSV3 Porting
		nOffset += GET_SIZE;
		nWk1 -= GET_SIZE;
	}

	/* スワップ処理 */
	pwsp = (WORD*)sp;
	for(i=0;i<nSize;i++){
		wWk = *pwsp;
		wWk = ((wWk&0x00FF)<<8)|((wWk&0xFF00)>>8);
		*pwsp++ = wWk;
	}

	/* スワップ後のデータを、スワップを開始した$Wの番号から スワップ処理を実施したワード数分セットする	*/
	/* IPSSsetMemData()では一度に256チャネル分しかセットできないので、256チャネルずつ分割してセットする	*/
	pMemData = (short*)sp;
	memcpy(&aNumWk,pNum,sizeof(ADDRESS_NUM));
	pOmronDev = (POMRON_DEVICE)&(aNumWk.data.localdevDev);
#ifdef _LINUX
	SET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
#else
	SET_SIZE = ((pOmronDev->lAddress)%2000 == 0) ? 1999 : 2000;
#endif
	nLoop = nSize/SET_SIZE+1;
	nWk1 = nSize;
	nOffset = 0;

	for(i=0;(i<nLoop) && (nWk1>0);i++){
		nSetSize = (nWk1 < SET_SIZE) ? nWk1 : SET_SIZE;
#ifdef _LINUX
		/* MAX(32767あるいは65535)付近の対応 */
		if((pOmronDev->nDev == DEV_W) && ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSetSize > 32768)) || ((pOmronDev->lAddress >= 32768) && (pOmronDev->lAddress + nSetSize > 65536))){
 			nWk2 = (pOmronDev->lAddress < 32768) ? (32768 - pOmronDev->lAddress) : (65536 - pOmronDev->lAddress);
 			if(IPSSSetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nWk2,0, INVALID_CHECK_PTMEM, false) < 0){
	 			free(sp);
 				sp = NULL;
 				return -1;
			}
 		}
#endif
		if(IPSSSetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nSetSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(sp);
			sp = NULL;
			return -1;
		}
		
//		aNumWk.data.localdevDev.lAddress += SET_SIZE;		//[NSV3 Porting]
		nOffset += SET_SIZE;
		nWk1 -= SET_SIZE;
	}

	free(sp);
	sp = NULL;

	return 0;
}

/**
 * SWAPLマクロの処理です。 \n
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:エラー無し !0:エラー有り \n
 *              
 * @see ExecMain() \n
 *
 */
int ExecSWAPL(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	ADDRESS_NUM *pNum = NULL;					/* S:スワップ処理を開始する$Wの番号			*/
	int nSize = 0;								/* n:スワップ処理を実施するロングワード数	*/

	MACRO_STACK s1,s2;							/* s1:引数Sについて、s2:引数nについて*/
	void *sp = NULL;							/* データ格納 */
	long lMax=0;								/* $W・$SWの上限（$W－デバイスライブラリ以外：32767 デバイスライブラリ:65535）*/
	
	/* WORK用の変数 */
	int i;
	BYTE *pData = NULL;
	LONG lWk,*plsp;
	POMRON_DEVICE pOmronDev = NULL;
	ADDRESS_NUM *pNumWk = NULL;
	ADDRESS_NUM aNumWk;
#ifdef SH_4
	ADDRESS_NUM aNumWk_SH4;
#endif

	/* 分割処理用の変数 */
	int GET_SIZE,SET_SIZE;
	short *pMemData;
	short nLoop;
	int nWk1;
#ifdef _LINUX
	int	nWk2;
#endif
	short nGetSize,nSetSize;
	int nOffset;

	/* スワップ処理を実施するワード数を取得 */
	get_stkval(&stk[--(*stkp)],&s2,pParam->pHandle);
	if(s2.nFlag != ANS_INT_F){
		return -1;
	}
	nSize = s2.data.lv;
	
	/* スワップ処理を開始する$Wの番号を取得 */
	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	pData = (BYTE*)s1.pObj;
	pData += sizeof(MACRO_OBJ);

#ifdef SH_4
	cpy_ADDRESS_NUM( &aNumWk_SH4, (void *)pData );
	pNum = (ADDRESS_NUM*)&aNumWk_SH4;
#else /*SH_4*/
	pNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( pNum );
#endif /* CPU_BIGEND */

	/* 引数チェック開始 */
	
	/* 引数nが0以下であるかチェック*/
	if(nSize <= 0){
		return -1;
	}
	/* 引数nが$SW指定されていないかチェック */
	if(s2.pObj->nFlag == WORD_F){
		pData = (BYTE*)s2.pObj;
		pData += sizeof(MACRO_OBJ);
#ifdef SH_4
		cpy_ADDRESS_NUM( &aNumWk, (void *)pData );
		pNumWk = (ADDRESS_NUM*)&aNumWk;
#else /*SH_4*/
		pNumWk = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
		IPSSChgEndianAdr( pNumWk );
#endif /* CPU_BIGEND */

		pOmronDev = (POMRON_DEVICE)&(pNumWk->data.localdevDev);
#ifdef _LINUX
		if(pOmronDev->nDev == DEV_SW){
#else
		if(pOmronDev->nDev == $SW){
#endif
			return -1;
		}
	}	
	/* 引数Sに$SWが指定されていないか */
	pOmronDev = (POMRON_DEVICE)&(pNum->data.localdevDev);
#ifdef _LINUX
	if(pOmronDev->nDev == DEV_SW){
#else
	if(pOmronDev->nDev == $SW){
#endif
		return -1;
	}

	/* ロングワードアドレス指定の場合、ワードアドレス指定に変換する */
	if(pNum->nType == 13){	/* TYPE_LOCALL */
		pNum->nType = 12;	/* TYPE_LOCAL */
	}

	/* アクセスエラーのチェック（テストランのみ） */
#ifndef _LINUX
	pOmronDev = (POMRON_DEVICE)&(pNum->data.localdevDev);
	lMax = (pOmronDev->lAddress <= 32767) ? 32768:65536;
	if((pOmronDev->lAddress + nSize*2) > lMax){
		return -1;
	}
#endif

	/* 引数チェック終了 */

	//sp = (void *)malloc(nSize*sizeof(WORD));
	sp = (void *)malloc((nSize*2)*sizeof(WORD));
	if(sp==NULL){
		return -1;
	}

	/* スワップを開始する$Wの番号から スワップ処理を実施するワード数分データを取得					*/
	/* IPSSGetMemData()では一度に256チャネル分しか取得できないので、256チャネルずつ分割して取得する */
	pMemData = (short*)sp;
	memcpy(&aNumWk,pNum,sizeof(ADDRESS_NUM));
	pOmronDev = (POMRON_DEVICE)&(aNumWk.data.localdevDev);
#ifdef _LINUX
	GET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
#else
	GET_SIZE = ((pOmronDev->lAddress)%2000 == 0) ? 1999 : 2000;
#endif
	nLoop = (nSize*2)/GET_SIZE+1;
	nWk1 = nSize*2;
	nOffset = 0;
	
	for(i=0;(i<nLoop) && (nWk1>0);i++){
		nGetSize = (nWk1 < GET_SIZE) ? nWk1 : GET_SIZE;
#ifdef _LINUX
		/* MAX(32767あるいは65535)付近の対応 */
		if((pOmronDev->nDev == DEV_W) && ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nGetSize > 32768)) || ((pOmronDev->lAddress >= 32768) && (pOmronDev->lAddress + nGetSize > 65536))){
 			nWk2 = (pOmronDev->lAddress < 32768) ? (32768 - pOmronDev->lAddress) : (65536 - pOmronDev->lAddress);
 			if(IPSSGetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nWk2,0, INVALID_CHECK_PTMEM, false) < 0){
	 			free(sp);
 				sp=NULL;
 				return -1;
			}
 		}
#endif
		if(IPSSGetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nGetSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(sp);
			sp =NULL;
			return -1;
		}
//		aNumWk.data.localdevDev.lAddress += GET_SIZE;		//[NSV3 Porting]
		nOffset += GET_SIZE;
		nWk1 -= GET_SIZE;
	}
 
	/* スワップ処理 */
	plsp = (LONG*)sp;
	for(i=0;i<nSize;i++){
		lWk = *plsp;
		lWk = ((lWk&0x0000FFFF)<<16)|((lWk&0xFFFF0000)>>16);
		*plsp++ = lWk;
	}

	/* スワップ後のデータを、スワップを開始した$Wの番号から スワップ処理を実施したワード数分セットする	*/
	/* IPSSsetMemData()では一度に256チャネル分しかセットできないので、256チャネルずつ分割してセットする	*/
	pMemData = (short*)sp;
	memcpy(&aNumWk,pNum,sizeof(ADDRESS_NUM));
	pOmronDev = (POMRON_DEVICE)&(aNumWk.data.localdevDev);
#ifdef _LINUX
	SET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
#else
	SET_SIZE = ((pOmronDev->lAddress)%2000 == 0) ? 1999 : 2000;
#endif
	nLoop = (nSize*2)/SET_SIZE+1;
	nWk1 = nSize*2;
	nOffset = 0;

	for(i=0;(i<nLoop) && (nWk1>0);i++){
		nSetSize = (nWk1 < SET_SIZE) ? nWk1 : SET_SIZE;
#ifdef _LINUX
		/* MAX(32767あるいは65535)付近の対応 */
		if((pOmronDev->nDev == DEV_W) && ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSetSize > 32768)) || ((pOmronDev->lAddress >= 32768) && (pOmronDev->lAddress + nSetSize > 65536))){
 			nWk2 = (pOmronDev->lAddress < 32768) ? (32768 - pOmronDev->lAddress) : (65536 - pOmronDev->lAddress);
 			if(IPSSSetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nWk2,0, INVALID_CHECK_PTMEM, false) < 0){
	 			free(sp);
 				sp = NULL;
 				return -1;
			}
 		}
#endif
		if(IPSSSetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nSetSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(sp);
			sp = NULL;
			return -1;
		}
		
//			aNumWk.data.localdevDev.lAddress += SET_SIZE;	// NSV3 Porting
		nOffset += SET_SIZE;
		nWk1 -= SET_SIZE;
	}

	free(sp);
	sp = NULL;

	return 0;
}
