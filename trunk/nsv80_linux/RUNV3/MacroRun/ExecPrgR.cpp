/*	@(h) ExecProgR.cpp	 [SAKAUE_2000_10_18  1Byte単位へのパック処理を削除する]
	@(h) ExecProgR.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(R??)
*/
#include "runv3commoninclude.h"
#include "CFfuncs.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif



extern int PNLLDStructFromLDPara( void *pHandle, short h, short ch, long addr, short r, short nFlag, ADDRESS_NUM *pAddrNum );
extern BOOL PNLCheckHostNo( void* pHandle, WORD wHostNo );

#ifdef _LINUX
extern COMMON_DATA		*wincmn;
extern int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );
	// NSV3 Porting: USB support
extern int IsUSBDestination(char* str);

#endif

//====================================================
// [NSV3 Porting] <READCF MACRO swapping>
//====================================================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/
/**
 * ReadCmemマクロ命令実行処理関数です \n
 * ReadCmemマクロ命令パラメータを解析しホストからデータを読み込む。
 * 
 * @param int  nCode \n
 *         I: マクロ命令コード（0～1FF）\n
 * @param PMACRO_STACK stk \n
 *         I: マクロ情報スタックの先頭ポインタ \n
 * @param int  *stkp \n
 *         I: マクロ情報スタックの現在処理位置 \n
 * @param PMACRO_PARAM pParam \n
 *         I: マクロパラメータ構造体のポインタ \n
 *			（部品ハンドル,マクロデータ,イベント処理番号, 入力情報
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(各関数でｴﾗｰ発生した場合）\n
 *
 * @see ExecMain()
 * @todo 1. 2005.02.14 [NSV621] ﾓﾆﾀ性能改善対応
 * @todo 2. 2007.11.21 [NSV700E] DF1 2ワードアドレスのビット読込み対応
 *
 */
int ExecREADCMEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv		 = {0};
	MACRO_STACK s1		 = {0};
	MACRO_STACK d		 = {0};
	int size			 = 0;
	int ssize			 = 0;
	int dsize			 = 0;
	void* sp			 = NULL;
	void* dp			 = NULL;
	ADDRESS_NUM *aNum	 = NULL;
	BYTE *pData			 = NULL;
	unsigned short nFlag = 0;
	
#ifdef SH_4
	ADDRESS_NUM NumWk	 = {0};
#endif /*SH_4*/

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	size = sv.data.lv;
	if(size < 0 || size > MAX_RWCMEM_SIZE){		// 00.8.1 bugfix
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	if(size == 0) return 0;
	memmove(&s1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	nFlag = s1.nFlag & (~LOCAL_F);
	switch(nFlag){
	case WORD_F:
		ssize = sizeof(short);
		break;
	case LONG_F:
		ssize = sizeof(long);
		break;
	case BIT_F:
		ssize = sizeof(short);		// local deviceは1点当たり1wordでセットされるため
		break;
	default:
		return -1;
	}
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));
	switch(d.nFlag){
	case WORD_F:
		if(nFlag == BIT_F) return -1;
		dsize = sizeof(short);
		break;
	case LONG_F:
		if(nFlag == BIT_F) return -1;
		dsize = sizeof(long);
		break;
	case BIT_F:
		if(nFlag != BIT_F) return -1;
		// [local deviceは1点当たり1wordでセットされるため]
		dsize = sizeof(short);
		break;
	default:
		return -1;
	}
	
	pData = (BYTE*)s1.pObj;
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
	
	// todo 2.
	BOOL bDwordEvenNum = FALSE;		// 奇数アドレス判定フラグ
	
	// 2ワードアドレスかつビット指定の場合かチェック
	if( IPSSGetDF1DwordBit( pParam->pHandle, aNum ) == TYPE_EVEN_NUMBER ){
		bDwordEvenNum = TRUE;
		// 奇数となるアドレスを指定できるのはビット指定のみなので、1ワード手前から読めるようにする。
		size += 16;
		sp = ( void *)calloc( 1, size * ssize );
		if( sp == NULL ) return -1;
	}else{
		sp = ( void *)calloc( 1, size * ssize );
		if( sp == NULL ) return -1;
	}

	/// todo 1. NSV621: ﾓﾆﾀ性能改善制御対応(ﾓﾆﾀとSB/SW停止要求をﾏｸﾛ単位で行う)
    PNLStopMonitorControl(pParam->pHandle, (MONITOR_MASK|SBSW_MASK) );

	if(IPSSGetMemData(pParam->pHandle,aNum,sp,size,0, CHECK_MACROSIZE, false ) < 0){
		IPSS_MEM_FREE(sp);
		//2006.9.15 通信自動復帰ありでシステムメニューに移行しない場合は
		//マクロエラーダイアログを表示しない
		if(wincmn->getfAutoRevert() && !wincmn->getnErrToSysMenu()){
			return -2;
		}
		return -1;
	}
	// todo 2. 1ワード余分に呼んでいるので、欲しいデータ位置のものをバッファ先頭にセット
	if( bDwordEvenNum ){
		bDwordEvenNum = FALSE;
		WORD* pwVal = ( WORD* )sp;
		memmove( &pwVal[0], &pwVal[16], sizeof( WORD ) * ( size - 16 ) );
		size -= 16;
	}
	
	dp = ( void* )calloc( 1, size * dsize );
	if( dp == NULL ){
		IPSS_MEM_FREE(sp);
		return -1;
	}

#ifdef	SAKAUE_2000_10_18
	// [1Byte単位へのパック処理を削除する]
	if(nFlag == BIT_F && (s1.nFlag & LOCAL_F)){			// 2000.1.25
		/* short --> char */
		int i;
		short *spw;
		char *cpw;
		spw = (short*)sp;
		cpw = (char*)sp;
		for(i=0;i<size;i++){
			cpw[i] = (char)spw[i];
		}
		ssize = sizeof(char);
	}
#endif	/* _LINUX */

	if(ssize == dsize){
		memcpy(dp,sp,size*ssize);
	} else if(ssize < dsize){
		memcpy(dp,sp,size*ssize);
		size /= 2;
	} else {
		memcpy(dp,sp,size*dsize);
	}
	pData = (BYTE*)d.pObj;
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

	if(IPSSSetMemData(pParam->pHandle,aNum,dp,size,0, INVALID_CHECK_PTMEM, false) < 0){
		IPSS_MEM_FREE(sp);
		IPSS_MEM_FREE(dp);
		//2006.9.15 通信自動復帰ありでシステムメニューに移行しない場合は
		//マクロエラーダイアログを表示しない
		if(wincmn->getfAutoRevert() && !wincmn->getnErrToSysMenu()){
			return -2;
		}
		return -1;
	}

#ifndef _LINUX
	IPSS_MEM_FREE(sp);
	IPSS_MEM_FREE(dp);
#else
	if( sp != NULL ){ free( ( void* )sp ); sp = NULL;}
	if( dp != NULL){ free( ( void* )dp ); dp = NULL;}
#endif
	return 0;
}
 	
int ExecREADDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	if(sv.data.lv > 0)		// 2000.2.10 Bugfix Dblock no.=1,2,3...
		dv.data.lv = IPSSAccessDBlock(pParam->pHandle,3,(short)sv.data.lv-1);
	else
		dv.data.lv = -1;
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
#ifndef _LINUX
int ExecRESTORESMEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	int nFileNo,nSize;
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

	dv.data.lv = 0;
	p = NULL;
	_stprintf(szPath,("%s\\Log\\SMEM%d.bin"),IPSSGetProjectPath( pParam->pHandle ),nFileNo);		//[NSV3 Porting]
	fp = _tfopen(szPath,_T("rb"));
	if(fp){
		if(fread(lHead,sizeof(lHead),1,fp) != 1){
			dv.data.lv = -1;
		} else {
			if(lHead[0]==0 || lHead[0]==1){
				p = (void *)malloc(lHead[1]);
				if(p == NULL){
					fclose(fp);
					return -1;
				}
				if(fread(p,lHead[1],1,fp) != 1){
					dv.data.lv = -1;
				} else {
					if(lHead[0]==0){
						aNum.nType = 9;
						aNum.data.lCB = 0;
						nSize = lHead[1];
					} else {
						aNum.nType = 10;
						aNum.data.lCW = 0;
						nSize = lHead[1]/sizeof(short);
					}
					if(IPSSSetMemData(pParam->pHandle,&aNum,p,nSize,0, false) < 0)
						dv.data.lv = -1;
				}
			} else {
				dv.data.lv = -1;
			}
		}
		fclose(fp);
		if(p) free(p);
	} else {
		dv.data.lv = -1;
	}
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
#endif /* _LINUX */
int ExecRESET(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	dv.nFlag = ANS_INT_F;
	switch(nCode){
	case 308:		/* RstAlarmLog */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		if(sv.data.lv != 0 && sv.data.lv != 1)
			dv.data.lv = -1;
		else
			dv.data.lv = IPSSClearLog(pParam->pHandle,(sv.data.lv==0)? 0:2);
		break;
	case 309:		/* RstAlarmCnt */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		if(sv.data.lv != 0 && sv.data.lv != 1)
			dv.data.lv = -1;
		else
			dv.data.lv = IPSSClearLog(pParam->pHandle,(sv.data.lv==0)? 1:3);
		break;
	case 310:		/* RstErrLog */
		dv.data.lv = IPSSClearLog(pParam->pHandle,5);
		break;
	case 311:		/* RstOpeLog */
		dv.data.lv = IPSSClearLog(pParam->pHandle,4);
		break;
	case 314:		/* RstDataLog */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		if(sv.data.lv < 1)		// 2000.2.16 group no. = 0,1,2,...
			dv.data.lv = -1;
		else
			dv.data.lv = IPSSAccessTrendData(pParam->pHandle,1,(short)(sv.data.lv-1));
		break;
	default:
		dv.data.lv = -1;
		break;
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecREDRAW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	int rPos[4],i;
	RECT r;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	for(i=0;i<4;i++){
		get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
		if(dv.nFlag != ANS_INT_F)
			return -1;
		rPos[i] = dv.data.lv;
	}
	r.left = rPos[3];
	r.top = rPos[2];
	r.right = rPos[1];
	r.bottom = rPos[0];
	InvalidateRect(IPSSGetHwnd(pParam->pHandle),&r,TRUE);
	return 0;
}
int ExecRESIZEPARTS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	int rPos[4],i;
	short nID;
	rect r;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	for(i=0;i<4;i++){
		get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
		if(dv.nFlag != ANS_INT_F)
			return -1;
		rPos[i] = dv.data.lv;
	}
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
	if(dv.nFlag != ANS_INT_F)
		return -1;
	nID = (short)dv.data.lv;
	r.Xmin = (short)rPos[3];
	r.Ymin = (short)rPos[2];
	r.Xmax = (short)rPos[1];
	r.Ymax = (short)rPos[0];
	if(IPSSSetPartsRectByID(pParam->pHandle,nID,&r) < 0){
		dv.data.lv = -1;
	} else {
		dv.data.lv = 0;
	}
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}

//Ver4 データリードライトマクロ 2002.12.13 >>
//READCF(Mem,Size,File,Dev);
#define MAX_OS9_FILELENGTH	43
#define BACKUP_PATH_CF		"/at0/BackUp"
#ifdef _LINUX						// NSV3 Porting: USB support
#define BACKUP_PATH_CF_USB		"/uat0/BackUp"
#endif
/**
 * READCFマクロの処理です。 \n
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
int ExecREADCF(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	ADDRESS_NUM *aNum = NULL;
	BYTE *pData = NULL;
	void *pBuf = NULL;
	int i;
	int nResult = 0;

	ADDRESS_NUM *aMem = NULL;					//Mem	:先頭PTメモリ情報
	int nSize = 0;								//Size	:保存サイズ
	char szFileName[MAX_OS9_FILELENGTH+1];		//File	:保存するファイル名
	int nDev =0;								//Dev	:デバイス種別

	long lMax = 0;								//$W・$SWの上限（$W－デバイスライブラリ以外：32767 デバイスライブラリ:65535）
	int nSetSize = 0;							//書き込むサイズ
	char szBuf[MAX_PATH+1];						//文字列格納用バッファ
	TCHAR szDir[MAX_PATH+1];					//プロジェクトのディレクトリ＋\\BackUp
	char szPath[MAX_PATH+1];					//保存するファイルのフルパス
	TCHAR szBufFileName[MAX_OS9_FILELENGTH+1];	//保存するファイル名

	PMACRO_STACK p = NULL;
	POMRON_DEVICE pOmronDev = NULL;
	FILE *fp = NULL;
//======================================================
// [NSV3 Porting] Check condition for USB memory remain
//======================================================
#ifdef _LINUX
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pParam->pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
#endif/*_LINUX*/
#ifdef SH_4
	ADDRESS_NUM NumWk;
#endif /*SH_4*/

	//デバイス指定取得
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){
		return -1;
	}
	
	//Ver4ではコンパクトフラッシュ(nDev = 0)のみ指定可能
	if((nDev = sv.data.lv) != 0){
		goto ARG_ERR;
	}

	//ファイル名が$SWで指定されていないかチェック
	p = &stk[(*stkp)-1];
	if(p->pObj->nFlag == WORD_F){
		pData = (BYTE*)p->pObj;
		pData += sizeof(MACRO_OBJ);

#ifdef SH_4
	cpy_ADDRESS_NUM( &NumWk, (void *)pData );
	aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
	aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */

		pOmronDev = (POMRON_DEVICE)&(aNum->data.localdevDev);

		if(pOmronDev->nDev == DEV_SW){
			goto ARG_ERR;
		}
	//ファイル名が定数44文字以上で指定されていないかチェック
	}else if(p->pObj->nFlag == CONSTSTR_F){
		pData = (BYTE*)p->pObj;
		if((wcslen((WCHAR*)(pData+=sizeof(MACRO_OBJ)))) > MAX_OS9_FILELENGTH){
			goto ARG_ERR;
		}

	}

	//ファイル名を取得
	if(get_stkstr(&stk[--(*stkp)],szBuf,MAX_OS9_FILELENGTH+1,STRING_TYPE_M,pParam->pHandle) < 0){
		return -1;
	}
	szBuf[MAX_OS9_FILELENGTH]=0;

	//ファイル名称がOS9のファイル名称に準拠するかチェック
	unsigned char cc;
	for(i=0;i<(int)strlen(szBuf);i++){
		cc = szBuf[i];
		if(cc>='0' && cc<='9'||
		   cc>='A' && cc<='Z'||
		   cc>='a' && cc<='z'||
		   cc=='_' || cc=='.' || cc=='$'){
			continue;
		} else {
			goto ARG_ERR;
		}
	}
	strcpy(szFileName,szBuf);

	//保存サイズを取得
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){
		goto ARG_ERR;
	}

	//保存サイズが$SWで指定されていないかチェック
	if(sv.pObj->nFlag == WORD_F){
		pData = (BYTE*)sv.pObj;
		pData += sizeof(MACRO_OBJ);

#ifdef SH_4
	cpy_ADDRESS_NUM( &NumWk, (void *)pData );
	aNum = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
	aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */

		pOmronDev = (POMRON_DEVICE)&(aNum->data.localdevDev);

		if(pOmronDev->nDev == DEV_SW){
			goto ARG_ERR;
		}
	}
	nSize = sv.data.lv;

	//PTメモリ番号を取得
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);

	pData = (BYTE*)sv.pObj;
	pData += sizeof(MACRO_OBJ);

#ifdef SH_4
	cpy_ADDRESS_NUM( &NumWk, (void *)pData );
	aMem = (ADDRESS_NUM*)&NumWk;
#else /*SH_4*/
	aMem = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( aMem );
#endif /* CPU_BIGEND */

	//PTメモリに$SWが指定されていないかチェック
	pOmronDev = (POMRON_DEVICE)&(aMem->data.localdevDev);

	//保存サイズが0以下の場合、$Wの上限値までを保存サイズとする
	if(nSize <= 0){
		nSize = (pOmronDev->lAddress < 32768) ? (32768 - pOmronDev->lAddress) :	(65536 - pOmronDev->lAddress);
  	}
  		
  	pBuf = (void*)malloc(sizeof(WORD)*nSize);
	if(pBuf == NULL){
		fclose(fp);
		return -1;
	}

	if(pOmronDev->nDev == DEV_SW){
		goto ARG_ERR;
	}

	//CFからデータを読み込む
	if(nDev == 0){
#ifdef _LINUX						// NSV3 Porting: USB support
		if(IsUSBDestination("MacroFunction")){				//usb selected
//======================================================
// [NSV3 Porting] Check condition for USB memory remain
//======================================================
			long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
			int		nPC = 0;
			PNLCheckUSBRemain( pprgGlobal );
			WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
			if(USB_Full_flag==1)
				return 2;
			sprintf(szPath,"%s/%s",BACKUP_PATH_CF_USB,szFileName);
		}
		else
#endif
		{
//====================================================
// [NSV3 Porting] Check condition for CF memory remain
//====================================================
#ifdef _LINUX
			long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
			int		nPC = 0;
			PNLCheckCFRemain( pprgGlobal );
			WORD CF_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
			if(CF_Full_flag==1)
				return 2;
#endif/*LINUX*/
			sprintf(szPath,"%s/%s",BACKUP_PATH_CF,szFileName);
		}
		//ファイルがあるかチェック
		if(access(szPath,0) == -1){
			goto FILE_ERR;
		}

		fp=CF_open(szPath,"rb");
		if(fp == NULL){
			goto FILE_ERR;
		}
		
		if((nSetSize = fread(pBuf,sizeof(BYTE),nSize*2,fp)) != nSize*2){
			nSetSize = (nSetSize%2 == 1) ? (nSetSize-1)/2:nSetSize/2;
		}else{
			nSetSize /= 2;
		}

		if(CF_close(fp,szPath,"rb")==EOF){
			goto FILE_ERR;
		}

	}

//IPSSSetMemData()で256しかセットできないので、256ずつ分割してセットする
#if 0
	if(IPSSSetMemData(pParam->pHandle,aMem,(short*)pBuf,nSetSize,0, false) < 0){
		free(pBuf);
		pBuf=NULL;
		return -1;
	}
#else
//#define SET_SIZE 256
	int SET_SIZE;
	short *pMemData;
	short nLoop;
	int nWk;
	short nSetMemSize;
	int nOffset;
	ADDRESS_NUM aNumWk;

	pMemData = (short*)pBuf;
//====================================================
// [NSV3 Porting] <READCF MACRO swapping>
//====================================================
#ifdef _LINUX
	for(int i=0;i<nSetSize;i++)
	*(pMemData+i)=SWAPWORD(*(pMemData+i));
#endif/*_LINUX*/
	memcpy(&aNumWk,aMem,sizeof(ADDRESS_NUM));
	pOmronDev = (POMRON_DEVICE)&(aNumWk.data.localdevDev);
	SET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
	nLoop=nSetSize/SET_SIZE+1;
	nWk=nSetSize;
	nOffset = 0;

	for(i=0;i<nLoop && nWk>0;i++){
		nSetMemSize = (nWk < SET_SIZE) ? nWk : SET_SIZE;
		//MAX付近の対応
		if((pOmronDev->nDev == DEV_W) && ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSetMemSize > 32768)) || ((pOmronDev->lAddress >= 32768) && (pOmronDev->lAddress + nSetMemSize > 65536))){
 			short nWk2;
			nWk2 = (pOmronDev->lAddress < 32768) ? (32768 - pOmronDev->lAddress) : (65536 - pOmronDev->lAddress);
 			if(IPSSSetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nWk2,0, INVALID_CHECK_PTMEM, false) < 0){
	 			free(pBuf);
 				pBuf=NULL;
 				return -1;
			}
 		}

		if(IPSSSetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nSetMemSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(pBuf);
			pBuf =NULL;
			return -1;
		}
		
		pOmronDev->lAddress += SET_SIZE;
		nOffset += SET_SIZE;
		nWk -= SET_SIZE;
	}
#endif

	free(pBuf);
	pBuf=NULL;

	dv.data.lv = 0;
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	
	return 0;

/*ファイルエラー*/
FILE_ERR:
	if(pBuf){
		free(pBuf);
		pBuf=NULL;
	}
	if(fp){
		CF_close(fp,szPath,"rb");
	}
	dv.data.lv = -1;
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
	
/*引数エラー*/
ARG_ERR:
	if(pBuf){
		free(pBuf);
		pBuf=NULL;
	}
	if(fp){
		CF_close(fp,szPath,"rb");
	}
//	dv.data.lv = -2;
//	dv.nFlag = ANS_INT_F;
//	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return -1;
}
//Ver4 データリードライトマクロ 2002.12.13 <<
/**
 * RELEASEFOCUSマクロの処理です。 \n
 * フォーカスを解除します。フォーカスがなければ何もしません。\n
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:エラー無し \n
 *              
 * @see ExecMain() \n
 * @note Ver5より実装する。入力中の部品に対してCANCELｺｰﾄﾞを送信し解除する。
 */
int ExecRELEASEFOCUS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	short nPage,nAction,nTb[2];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	if ( pParam->nEventNo == IPSS_MACRO_PAPGE_LOAD ||
		 pParam->nEventNo == IPSS_MACRO_PAGE_UNLOAD ||
		 pParam->nEventNo == IPSS_MACRO_PROJECT_LOAD ||
		 pParam->nEventNo ==  IPSS_MACRO_BEFORE_INPUT ||	// 数値・文字入力前実行マクロ
		 pParam->nEventNo ==  IPSS_MACRO_BEFORE_WRITE ) {	// 数値・文字書込み前実行マクロ
		// 2003.05.21 ProjectLoad,Pageload,PageEnd時ﾏｸﾛは実行しない
		// 2003.06.16 数値・文字入力前および書込み前実行マクロ時ﾏｸﾛは実行しないNSV5 5447不具合対応
		return 0;
	}

	// フォーカスをリセットする
	nPage = -2;					// 入力中Window対象
	nAction = 2;				// 2:指定ｷｰ指定
	nTb[0] = 4;	nTb[1] = 0;		// CANCEL(ESCAPE)コマンド送信
	IPSSSendData2Parts(pParam->pHandle,nPage,nAction,nTb);
	return 0;
}


/**
 * ReadHostBマクロの処理です。 \n
 * PLCのビットデータを内部メモリに取り込む
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:正常 \n
 *              
 * @see ExecMain() \n
 * @note NSV6.1 YKK対応より実装する。
 * @todo 1. 2005.02.14 [NSV621] ﾓﾆﾀ性能改善対応
 */
int ExecReadHostB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,s1,d,dv;
	int n,r,addr,ch,h;
	void *sp,*dp;
	ADDRESS_NUM *aNum;
	ADDRESS_NUM addrWK;
	BYTE *pData;
	unsigned short nFlag;
	int dsize,nrc,mres,sres,nret;
	long lTemp;								///BCD/BIN変換用
	short nTemp;							///BCD/BIN変換用
	short sRet1,sRet2,sRet3,sRet4,sRet5;	///BCD/BIN変換結果
	short nType[5];						///WORD_F/LONG_F/CONST16_F/CONST32_F
										///[0]:n,[1]:r,[2]:addr,[3]:ch,[4]:h
#ifdef SH_4
	ADDRESS_NUM NumWk;
#endif /*SH_4*/

	///    フォーマット：ReadHostB(D,h,ch,addr,r,n);
	///  ●マクロ命令のデータ構成項目
	///   構成項目		説明
	///	s1:MACRO_OBJ	n		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	n = sv.data.lv;
	nType[0] = stk[*stkp].nFlag;
	///	s2:MACRO_OBJ	r		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	r = sv.data.lv;
	nType[1] = stk[*stkp].nFlag;
	///	s3:MACRO_OBJ	addr	（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	addr = sv.data.lv;
	nType[2] = stk[*stkp].nFlag;
	///	s4:MACRO_OBJ	ch		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	ch = sv.data.lv;
	nType[3] = stk[*stkp].nFlag;
	///	s5:MACRO_OBJ	h		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	h = sv.data.lv;
	nType[4] = stk[*stkp].nFlag;
	///	s6:MACRO_OBJ	D		（ＮＳ内部メモリ指定）
	///	   マクロデータ
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));
	switch(d.nFlag){
	case BIT_F:
		dsize = sizeof(short);
		break;
	case WORD_F:
	case LONG_F:
	default:
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}

	///BCD/BIN変換
	sRet1 = 1; sRet2 = 1; sRet3 = 1; sRet4 = 1; sRet5 = 1;
	if( nType[0] == WORD_F ){
		nTemp = ( short )n;
		sRet1 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		n = ( short )nTemp;
	}else if( nType[0] == LONG_F ){
		lTemp = n;
		sRet1 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		n = lTemp;
	}

	if( nType[1] == WORD_F ){
		nTemp = ( short )r;
		sRet2 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		r = ( short )nTemp;
	}else if( nType[1] == LONG_F ){
		lTemp = r;
		sRet2 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		r = lTemp;
	}

	if( nType[2] == WORD_F ){
		nTemp = ( short )addr;
		sRet3 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		addr = ( short )nTemp;
	}else if( nType[2] == LONG_F ){
		lTemp = addr;
		sRet3 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		addr = lTemp;
	}

	if( nType[3] == WORD_F ){
		nTemp = ( short )ch;
		sRet4 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		ch = ( short )nTemp;
	}else if( nType[3] == LONG_F ){
		lTemp = ch;
		sRet4 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		ch = lTemp;
	}

	if( nType[4] == WORD_F ){
		nTemp = ( short )h;
		sRet5 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		h = ( short )nTemp;
	 }else if( nType[4] == LONG_F ){
		lTemp = h;
		sRet5 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		h = lTemp;
	}

	///引数ﾁｪｯｸ
	///本体ﾗﾝはFINSﾚｽﾎﾟﾝｽｺｰﾄﾞを戻り値にｾｯﾄし,処理を終える
	///ﾃｽﾄﾗﾝはｴﾗｰ扱いとしﾏｸﾛ処理を終わらせる
#ifdef _LINUX
	if( !sRet1 || ( n < 0 || n > MAX_RWHOST_SIZE ) ){		// 点数ｵｰﾊﾞｰ
		dv.nFlag = ANS_INT_F;
		dv.data.lv = 0x110B;	// FINSﾚｽﾎﾟﾝｽｺｰﾄﾞ
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
	}
	if( !sRet2 || ( r < 0 || r > 15 ) ){					// ｱﾄﾞﾚｽ範囲外
		dv.nFlag = ANS_INT_F;
		dv.data.lv = 0x1103;	// FINSﾚｽﾎﾟﾝｽｺｰﾄﾞ
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
	}
	if( !sRet3 ||!sRet4 ||  PNLLDStructFromLDPara( pParam->pHandle, h, ch, addr, r, d.nFlag, &addrWK ) < 0 ){	// ﾁｬﾈﾙ種別なし
		dv.nFlag = ANS_INT_F;
		dv.data.lv = 0x1101;	// FINSﾚｽﾎﾟﾝｽｺｰﾄﾞ
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;		
	}
	/* V650:拡張ｼｽﾃﾑﾒﾆｭｰ中はﾎｽﾄ番号が254の場合にNSJ専用処理とする 2005.10.06 */
	if( ( IPSSIsSystemMenu( pParam->pHandle,-1 ) == 2 ) && h == NSJ_HOST_ID ){
		;
	}else{
		if( !sRet5 || PNLCheckHostNo( pParam->pHandle, h ) == 0xFFFF ){	// ﾎｽﾄなし
			dv.nFlag = ANS_INT_F;
			dv.data.lv = 0x0202;	// FINSﾚｽﾎﾟﾝｽｺｰﾄﾞ
			memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
			return 0;	
		}
	}
#else
	if( ( n < 0 || n > MAX_RWHOST_SIZE )	||	// 256点数
		( r < 0 || r > 15 )					||	// 0～15ﾋﾞｯﾄ
		( addr < 0 || addr > 32767 )		||	// 0～32767Ch
		( ch < 0 || ch > 314 )				||	// 種別番号:0～121
		( h < 0 || h > 100 )								||	// 0～100Ch
		( !sRet1 || !sRet2 || !sRet3 || !sRet4 || !sRet5 ) ){	// BCD/BINｴﾗｰ
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
#endif
	if(n == 0) {
		/// 戻り値をセット
		dv.nFlag = ANS_INT_F;
		dv.data.lv = 0;
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
	}
	
	/// 読出し用ワーク領域確保
	dp = (void *)malloc(n*dsize);
	if(dp==NULL){
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}

	/// todo 1. NSV621: ﾓﾆﾀ性能改善制御対応(ﾓﾆﾀとSB/SW停止要求をﾏｸﾛ単位で行う)
    PNLStopMonitorControl(pParam->pHandle, (MONITOR_MASK|SBSW_MASK) );

	IPSSSetFinsErrorMode( pParam->pHandle, 1 );
	nret = IPSSGetPlcData(pParam->pHandle, h, ch, addr, r, n, d.nFlag, dp, &mres, &sres);
	nrc = ((mres<<8) | (sres &0xff));	
#ifndef _LINUX
	if( nret < 0 ){
		IPSSSetFinsErrorMode( pParam->pHandle, 0 );
	}
#endif	
	/// FINSｺﾏﾝﾄﾞが正常に取得できたなら、PLCから取得した値を読込先頭ｱﾄﾞﾚｽ(PTﾒﾓﾘ)からｾｯﾄする
	if( nrc == 0 ) {
		pData = (BYTE*)d.pObj;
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
		IPSSSetMemData(pParam->pHandle,aNum,dp,n,0, INVALID_CHECK_PTMEM, false);
		if( wincmn->getnNowError1() ){
			IPSSGetFinsResponse( pParam->pHandle, &mres, &sres );
			nrc = ((mres<<8) | (sres &0xff));
#ifndef _LINUX
			IPSSSetFinsErrorMode( pParam->pHandle, 0 );
#endif			
		}
	}
	IPSSSetFinsErrorMode( pParam->pHandle, 0 );

	/// FINSｺﾏﾝﾄﾞの戻り値を返す
	dv.nFlag = ANS_INT_F;
	dv.data.lv = nrc;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	free(dp);
	return 0;
}

/**
 * ReadHostWマクロの処理です。 \n
 * PLCのワードデータを内部メモリに取り込む
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:正常 \n
 *              
 * @see ExecMain() \n
 * @note NSV6.1 YKK対応より実装する。
 * @todo 1. 2005.02.14 [NSV621] ﾓﾆﾀ性能改善対応
 */
int ExecReadHostW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,s1,d,dv;
	int n,r,addr,ch,h;
	void *sp,*dp;
	ADDRESS_NUM *aNum;
	ADDRESS_NUM addrWK;
	unsigned short nFlag;
	int dsize,nrc,mres,sres,nret;
	long lTemp;							///BCD/BIN変換用
	short nTemp;						///BCD/BIN変換用
	short sRet1,sRet2,sRet3,sRet4;		///BCD/BIN変換結果
	BYTE *pData;
	short nType[4];						///WORD_F/LONG_F
										///[0]:n,[1]:addr,[2]:ch,[3]:h
#ifdef SH_4
	ADDRESS_NUM NumWk;
#endif /*SH_4*/

	///    フォーマット：ReadHostW(D,h,ch,addr,n);
	///  ●マクロ命令のデータ構成項目
	///   構成項目		説明
	///	s1:MACRO_OBJ	n		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	n = sv.data.lv;	
	nType[0] = stk[*stkp].nFlag;
	///	s2:MACRO_OBJ	addr	（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	addr = sv.data.lv;
	nType[1] = stk[*stkp].nFlag;
	///	s3:MACRO_OBJ	ch		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	ch = sv.data.lv;
	nType[2] = stk[*stkp].nFlag;
	///	s4:MACRO_OBJ	h		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	h = sv.data.lv;
	nType[3] = stk[*stkp].nFlag;
	///	s5:MACRO_OBJ	D		（ＮＳ内部メモリ指定）
	///	   マクロデータ
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));
	switch(d.nFlag){
	case WORD_F:
		dsize = sizeof(short);
		break;
	case LONG_F:
		dsize = sizeof(long);
		break;
	case BIT_F:					// Bit指定は、無効
	default:
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}

	///BCD/BIN変換
	sRet1 = 1; sRet2 = 1; sRet3 = 1; sRet4 = 1;
	if( nType[0] == WORD_F ){
		nTemp = ( short )n;
		sRet1 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		n = ( short )nTemp;
	}else if( nType[0] == LONG_F ){
		lTemp = n;
		sRet1 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		n = lTemp;
	}

	if( nType[1] == WORD_F ){
		nTemp = ( short )addr;
		sRet2 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		addr = ( short )nTemp;
	}else if( nType[1] == LONG_F ){
		lTemp = addr;
		sRet2 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		addr = lTemp;
	}

	if( nType[2] == WORD_F ){
		nTemp = ( short )ch;
		sRet3 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		ch = ( short )nTemp;
	}else if( nType[2] == LONG_F ){
		lTemp = ch;
		sRet3 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		ch = lTemp;
	}

	if( nType[3] == WORD_F ){
		nTemp = ( short )h;
		sRet4 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		h = ( short )nTemp;
	}else if( nType[3] == LONG_F ){
		lTemp = h;
		sRet4 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		h = lTemp;
	}

	///引数ﾁｪｯｸ
	///本体ﾗﾝはFINSﾚｽﾎﾟﾝｽｺｰﾄﾞを戻り値にｾｯﾄし,処理を終える
	///ﾃｽﾄﾗﾝはｴﾗｰ扱いとしﾏｸﾛ処理を終わらせる
#ifdef _LINUX
	if( !sRet1 || ( n < 0 || n > MAX_RWHOST_SIZE ) ){		// 点数ｵｰﾊﾞｰ
		dv.nFlag = ANS_INT_F;
		dv.data.lv = 0x110B;	// FINSﾚｽﾎﾟﾝｽｺｰﾄﾞ
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
	}
	if( !sRet2 || !sRet3 || PNLLDStructFromLDPara( pParam->pHandle, h, ch, addr, 0, d.nFlag, &addrWK ) < 0 ){	// ﾁｬﾈﾙ種別なし
		dv.nFlag = ANS_INT_F;
		dv.data.lv = 0x1101;	// FINSﾚｽﾎﾟﾝｽｺｰﾄﾞ
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;		
	}
	/* V650:拡張ｼｽﾃﾑﾒﾆｭｰ中はﾎｽﾄ番号が254の場合にNSJ専用処理とする 2005.10.06 */
	if( ( IPSSIsSystemMenu( pParam->pHandle,-1 ) == 2 ) && h == NSJ_HOST_ID ){		
		;
	}else{
		if( !sRet4 || PNLCheckHostNo( pParam->pHandle, h ) == 0xFFFF ){	// ﾎｽﾄなし
			dv.nFlag = ANS_INT_F;
			dv.data.lv = 0x0202;	// FINSﾚｽﾎﾟﾝｽｺｰﾄﾞ
			memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
			return 0;	
		}
	}
#else
	if( ( n < 0 || n > MAX_RWHOST_SIZE )	||	// 256点数
		( addr < 0 || addr > 32767 )		||	// 0～32767Ch
		( ch < 0 || ch > 314 )				||	// 種別番号:0～121
		( h < 0 || h > 100 )				||	// 0～100Ch
		( !sRet1 || !sRet2 || !sRet3 || !sRet4 ) ){	// BCD/BINｴﾗｰ
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
#endif
	if(n == 0) {
		/// 戻り値をセット
		dv.nFlag = ANS_INT_F;
		dv.data.lv = 0;
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
		return 0;
	}
	
	/// 読出し用ワーク領域確保
	dp = (void *)malloc(n*dsize);
	if(dp==NULL){
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}

	/// todo 1. NSV621: ﾓﾆﾀ性能改善制御対応(ﾓﾆﾀとSB/SW停止要求をﾏｸﾛ単位で行う)
    PNLStopMonitorControl(pParam->pHandle, (MONITOR_MASK|SBSW_MASK) );
    
	nrc = 0;
	IPSSSetFinsErrorMode( pParam->pHandle, 1 );
	/// PLCから指定された種別、アドレスの値を読み出す
	nret = IPSSGetPlcData(pParam->pHandle, h, ch, addr, 0, n, d.nFlag, dp, &mres, &sres);

	nrc = ((mres<<8) | (sres &0xff));	
#ifndef _LINUX
	if( nret < 0 ){
		IPSSSetFinsErrorMode( pParam->pHandle, 0 );
	}
#endif	
	/// FINSｺﾏﾝﾄﾞが正常に取得できたなら、PLCから取得した値を読込先頭ｱﾄﾞﾚｽ(PTﾒﾓﾘ)からｾｯﾄする
	if( nrc == 0 ) {
		pData = (BYTE*)d.pObj;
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
		IPSSSetMemData(pParam->pHandle,aNum,dp,n,0, INVALID_CHECK_PTMEM, false);
		if( wincmn->getnNowError1() ){
			IPSSGetFinsResponse( pParam->pHandle, &mres, &sres );
			nrc = ((mres<<8) | (sres &0xff));			
#ifndef _LINUX
			IPSSSetFinsErrorMode( pParam->pHandle, 0 );
#endif					
		}
	}
	IPSSSetFinsErrorMode( pParam->pHandle, 0 );

	/// FINSｺﾏﾝﾄﾞの戻り値を返す
	dv.nFlag = ANS_INT_F;
	dv.data.lv = nrc;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	free(dp);

	return 0;
}
