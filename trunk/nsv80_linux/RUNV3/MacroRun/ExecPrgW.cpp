/*	@(h) ExecProgW.cpp	[SAKAUE_2000_10_18  1Byte単位へのパック処理を削除する]

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(W??)
*/

/* XXX */
#include "runv3commoninclude.h"
#include "CFfuncs.h"

#ifdef _LINUX
#include <sys/stat.h>
#endif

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
// [NSV3 Porting] <WRITECF MACRO swapping>
//====================================================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/
///////////////////////////////////////////////////////////////////
/**
 * WriteCmemマクロ命令実行処理関数です \n
 * WriteCmemマクロ命令パラメータを解析しホストからデータを読み込む。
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
 * @todo 1. 2005.02.14 [NSV621] ﾓﾆﾀ性能改善対応\n
 * @todo 2.	2006.12.21[APT06-064]温調のWRITECMEMができない。\n
 *
 */
int ExecWRITECMEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv			 = {0};
	MACRO_STACK s1			 = {0};
	MACRO_STACK d			 = {0};
	int size				 = 0;
	int ssize				 = 0;
	int dsize				 = 0;
	void *sp				 = NULL;
	void *dp				 = NULL;
	unsigned short nFlag	 = 0;
	ADDRESS_NUM *aNum		 = NULL;
	BYTE *pData				 = NULL;
#ifdef SH_4
	ADDRESS_NUM NumWk		 = {0};
#endif /*SH_4*/
	
	/// todo 2. 引数チェックの追加 (nCodeは関数内で使用していないのでチェック不要)
	if( stk == NULL || stkp == NULL || pParam == NULL ){
		return -1;
	}
	
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	
	if(sv.nFlag != ANS_INT_F){
		return -1;
	}
	
	size = sv.data.lv;
	
	if(size < 0 || size > MAX_RWCMEM_SIZE){		// 00.10.31 K.Konomi 点数チェック追加
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	
	if( size == 0 ){
		return 0;
	}
	
	memmove(&s1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	switch(s1.nFlag){
	case WORD_F:
		ssize = sizeof(short);
		break;
	case LONG_F:
		ssize = sizeof(long);
		break;
	case BIT_F:
		// [local deviceは1点当たり1wordでセットされるため]
		ssize = sizeof(short);		 
		break;
	default:
		return -1;
	}
	
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));

	nFlag = d.nFlag & (~LOCAL_F);
	switch(nFlag){
	case WORD_F:
		if(s1.nFlag == BIT_F) {
			return -1;
		}
		dsize = sizeof(short);
		break;
	case LONG_F:
		if(s1.nFlag == BIT_F){
			return -1;
		}
		dsize = sizeof(long);
		break;
	case BIT_F:
		if(s1.nFlag != BIT_F) {
			return -1;
		}
		dsize = sizeof(short);		// local deviceは1点当たり1wordでセットされるため
		break;
	default:
		return -1;
	}
	sp = (void *)malloc(size*ssize);
	if(sp == NULL) {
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
	if( IPSSGetMemData( pParam->pHandle, aNum, sp, size, 0, INVALID_CHECK_PTMEM, false ) < 0 ){
		free(sp);
		//2006.9.15 通信自動復帰ありでシステムメニューに移行しない場合は
		//マクロエラーダイアログを表示しない
		if(wincmn->getfAutoRevert() && !wincmn->getnErrToSysMenu()){
			return -2;
		}
		return -1;
	}
	dp = (void *)malloc(size*dsize);
	if(dp==NULL){
		free(sp);
		return -1;
	}

	// [SAKAUE_2000_10_18]
	// [1Byte単位へのパック処理を削除する]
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
	
	/// todo 1. NSV621: ﾓﾆﾀ性能改善制御対応(ﾓﾆﾀとSB/SW停止要求をﾏｸﾛ単位で行う)
    PNLStopMonitorControl(pParam->pHandle, (MONITOR_MASK|SBSW_MASK) );

	if( IPSSSetMemData( pParam->pHandle, aNum, dp, size, 0, CHECK_MACROSIZE, false ) < 0 ){
		free(sp);
		free(dp);
		//2006.9.15 通信自動復帰ありでシステムメニューに移行しない場合は
		//マクロエラーダイアログを表示しない
		if(wincmn->getfAutoRevert() && !wincmn->getnErrToSysMenu()){
			return -2;
		}
		return -1;
	}
	free(sp);
	free(dp);

	return 0;
}
 	
 	
 	
 	
//////////////////////////////////////////////////////////////////////////// 	
int ExecWRITEDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	if(sv.data.lv > 0)		// 2000.2.10 Bugfix Dblock no.=1,2,3...
		dv.data.lv = IPSSAccessDBlock(pParam->pHandle,4,(short)sv.data.lv-1);
	else
		dv.data.lv = -1;
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
 	
 	
 	
//////////////////////////////////////////////////////////////////////////// 	 	
int ExecWinFunc(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	_TCHAR szTitle[MAX_STRING_CHAR+1],szTitlew[MAX_STRING_CHAR+1];
	int nCnt;
	HWND hWndw,hWnd;
#ifdef _WINDOWS
	WINDOWPLACEMENT wp;
#endif

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F) return -1;
#ifdef _UNICODE
	if(get_stkstr(&stk[--(*stkp)],szTitle,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
#else
	if(get_stkstr(&stk[--(*stkp)],szTitle,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
		return -1;
#endif
	dv.data.lv = -1;
	if(nCode == 418){	/* WinFind */
		nCnt = 0;
#ifdef _WINDOWS
		hWndw = GetWindow(GetDesktopWindow(),GW_CHILD);
#else
		hWndw = GetForegroundWindow();
#endif
		hWndw = GetWindow(hWndw,GW_HWNDFIRST);
		while(hWndw){
			if(IsWindowVisible(hWndw)){
				GetWindowText(hWndw,szTitlew,sizeof(szTitlew));
				if(_tcsncmp(szTitlew,szTitle,_tcslen(szTitle))==0){
					if(sv.data.lv & 0x2){	// Folderは除く
						GetClassName(hWndw,szTitlew,sizeof(szTitlew));
#ifdef _LINUX
				CHAR szMC[32];
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTitlew,
									-1, (LPSTR)szMC, 32, NULL, NULL);
						if(strcmp(szMC,_T("CabinetWClass"))){
#else /* _LINUX */
						if(_tcscmp(szTitlew,_T("CabinetWClass"))){
#endif /* _LINUX */
							nCnt++;
							if((sv.data.lv & 0x10)==0)
								break;
						}
					} else {
						nCnt++;
						if((sv.data.lv & 0x10)==0)
							break;
					}
				}
			}
			hWndw = GetWindow(hWndw,GW_HWNDNEXT);
		}
		dv.data.lv = nCnt;		/* 見つけた個数 */
	} else {
		if(szTitle[0]){
			if((sv.data.lv & 0xf) > 0){	// 1=全部 2=Folderは除く
				// 指定した文字列分が一致したウィンドウを探す
#ifdef _WINDOWS
				hWndw = GetWindow(GetDesktopWindow(),GW_CHILD);
#else
				hWndw = GetForegroundWindow();
#endif
				hWndw = GetWindow(hWndw,GW_HWNDFIRST);
				while(hWndw){
					if(IsWindowVisible(hWndw)){
						GetWindowText(hWndw,szTitlew,sizeof(szTitlew));
						if(_tcsncmp(szTitlew,szTitle,_tcslen(szTitle))==0){
							if(sv.data.lv & 0x2){	// Folderは除く
								GetClassName(hWndw,szTitlew,sizeof(szTitlew));
#ifdef _LINUX
				CHAR szMC[32];
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTitlew,
									-1, (LPSTR)szMC, 32, NULL, NULL);
								if(strcmp(szMC,_T("CabinetWClass"))) break;
#else /* _LINUX */
								if(_tcscmp(szTitlew,_T("CabinetWClass"))) break;
#endif /* _LINUX */
							} else {
								break;
							}
						}
					}
					hWndw = GetWindow(hWndw,GW_HWNDNEXT);
				}
				hWnd = hWndw;
			} else {
				// 指定した文字列と全く同じウィンドウを探す
				hWnd = FindWindow(NULL,szTitle);
			}
			if(hWnd){
				switch(nCode){
				case 419:		/* WinMax */
#ifdef _WINDOWS
					wp.length = sizeof(wp);
					if(GetWindowPlacement(hWnd,&wp)){
						wp.showCmd = SW_SHOWMAXIMIZED;
						if(SetWindowPlacement(hWnd,&wp))
							dv.data.lv = 0;  /* OK */
					}
#endif
					break;
				case 420:		/* WinMin */
#ifdef _WINDOWS
					wp.length = sizeof(wp);
					if(GetWindowPlacement(hWnd,&wp)){
						wp.showCmd = SW_SHOWMINIMIZED;
						if(SetWindowPlacement(hWnd,&wp))
							dv.data.lv = 0;  /* OK */
					}
#endif
					break;
				case 421:		/* WinTerm */
					PostMessage(hWnd,(sv.data.lv & 0x10)? WM_DESTROY:WM_CLOSE,0,0);
					dv.data.lv = 0;  /* OK */
					break;
				case 422:		/* WinTop */
#ifdef _WINDOWS
					if(IsIconic(hWnd)){
						wp.length = sizeof(wp);
						if(GetWindowPlacement(hWnd,&wp)){
							wp.showCmd = SW_RESTORE;
							SetWindowPlacement(hWnd,&wp);
						}
					}
#endif
					if(SetForegroundWindow(hWnd)){
						dv.data.lv = 0;		/* OK */
					}
					break;
				}
			}
		}
	}
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}

//Ver4 データリードライトマクロ 2002.12.16 >>
//WRITECF(Mem,Size,File,Dev);
#define MAX_OS9_FILELENGTH	43
#define BACKUP_PATH_CF		"/at0/BackUp"
#ifdef _LINUX						// NSV3 Porting: USB support
#define BACKUP_PATH_CF_USB		"/uat0/BackUp"
#endif

static int TmpToOrgCopy(char *szTempPath,char *szOrgPath)
{	
	BYTE buf[1024];
	int count;
	FILE *fp_tmp;
	FILE *fp_org;

	fp_tmp=CF_open(szTempPath,"rb");
	if(fp_tmp==NULL){
		return -2;
	}

	fp_org=CF_open(szOrgPath,"wb");
	if(fp_org==NULL){
		CF_close(fp_tmp,szTempPath,"rb");
		return -2;
	}

	//while(fgets(cBuf,1024,fp_tmp)!=NULL){
	  while((count=fread(buf,sizeof(BYTE),sizeof(buf),fp_tmp))>0){
		//if(fputs(cBuf,fp_org)<0){
		if(fwrite(buf,sizeof(BYTE),count,fp_org)!=count){
			//テンポラリを残す
			CF_close(fp_tmp,szTempPath,"rb");
			CF_close(fp_org,szOrgPath,"wb");
			CF_delete(szOrgPath,S_IWRITE);
			return -1;
		}
	}

	CF_close(fp_tmp,szTempPath,"rb");
	CF_close(fp_org,szOrgPath,"wb");
//====================================================================
// [NSV3 Porting] : CF_delete() is dummy so, using remove, Planio 363
//====================================================================
#ifndef _LINUX
	CF_delete(szTempPath,S_IWRITE);
#else
	remove(szTempPath);
#endif
	return 0;
}


/**
 * WRITECFマクロの処理です。 \n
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
int ExecWRITECF(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	void *sp = NULL;
	ADDRESS_NUM *aNum = NULL;
	BYTE *pData = NULL;
	int i;
	int nResult = 0;
	
	ADDRESS_NUM *aMem = NULL;					//Mem	:先頭PTメモリ情報
	int nSize = 0;								//Size	:保存サイズ
	char szFileName[MAX_OS9_FILELENGTH+1];		//File	:保存するファイル名（マクロの引数から取得）
	int nDev;									//Dev	:デバイス種別

	long lMax=0;								//$W・$SWの上限（$W－デバイスライブラリ以外：32767 デバイスライブラリ:65535）
	char szBuf[MAX_PATH+1];						//文字列格納用バッファ
	TCHAR szDir[MAX_PATH+1];					//プロジェクトのディレクトリ＋\\BackUp
	char szPath[MAX_PATH+1];					//保存するファイルのフルパス
	TCHAR szBufFileName[MAX_OS9_FILELENGTH+1];	//保存するファイル名
	char szTmpPath[MAX_PATH+1];					//Tempファイルのパス
	
	PMACRO_STACK p=NULL;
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

	//ファイル名がテンポラリ用のファイル名でないかチェック
	char szCheckBuf[MAX_PATH+1];
	if((strcmp(szBuf,"_$_$NS_$.$_$")==0) || (strcmp(szBuf,"_$_$ns_$.$_$")==0)){
		goto ARG_ERR;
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
		
	//保存サイズが0以下でないかチェックを行う。
	if((nSize = sv.data.lv) <= 0 ){
		goto ARG_ERR;
	}

	sp = (void *)malloc(nSize*sizeof(WORD));
	if(sp==NULL){
		return -1;
	}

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
	
//IPSSGetMemData()で256しか取得できないので、256ずつ分割して取得する
#if 0
	if(IPSSGetMemData(pParam->pHandle,aMem,(short*)sp,nSize,0) < 0){
 		free(sp);
		sp= NULL;
		return -1;
	}
#else
//#define GET_SIZE 256
	int GET_SIZE;
	short *pMemData;
	short nLoop;
	int nWk;
	short nGetSize;
	int nOffset;
	ADDRESS_NUM aNumWk;

	pMemData = (short*)sp;
	memcpy(&aNumWk,aMem,sizeof(ADDRESS_NUM));
	pOmronDev = (POMRON_DEVICE)&(aNumWk.data.localdevDev);
	GET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
	nLoop=nSize/GET_SIZE+1;
	nWk=nSize;
	nOffset = 0;
	
	for(i=0;i<nLoop && nWk>0;i++){
		nGetSize = (nWk < GET_SIZE) ? nWk : GET_SIZE;
		//MAX付近の対応
		if((pOmronDev->nDev == DEV_W) && ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nGetSize > 32768)) || ((pOmronDev->lAddress >= 32768) && (pOmronDev->lAddress + nGetSize > 65536))){
 			short nWk2;
			nWk2 = (pOmronDev->lAddress < 32768) ? (32768 - pOmronDev->lAddress) : (65536 - pOmronDev->lAddress);
 			if(IPSSGetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nWk2,0, INVALID_CHECK_PTMEM, false) < 0){
	 			free(sp);
 				sp=NULL;
 				return -1;
			}
 		}
		if(IPSSGetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nGetSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(sp);
			sp =NULL;
			return -1;
		}
		//NSV3 Porting :: WRITECF MACRO swapping
#ifdef _LINUX
		for(int i=0;i<nSize;i++){
			*((short*)sp+i)=SWAPWORD(*((short*)sp+i));
				}
#endif/*_LINUX*/
		pOmronDev->lAddress += GET_SIZE;
		nOffset += GET_SIZE;
		nWk -= GET_SIZE;
	}
#endif
 
	if(nDev == 0){
		//Backupディレクトリがあるかチェック
//====================================================
// [NSV3 Porting]:USB support
//====================================================
#ifdef _LINUX
			if(IsUSBDestination("MacroFunction")){
//======================================================
// [NSV3 Porting] Check condition for USB memory remain
//======================================================
				long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
				int		nPC = 0;
				PNLCheckUSBRemain( pprgGlobal );
				WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
				if(USB_Full_flag==1)
					return 2;
				if (!access("/uat0", 0)){
//=======================================================================
// [NSV3 Porting]:Checking condition for path "/uat0/BackUp", planio#362
//=======================================================================
					if(access(BACKUP_PATH_CF_USB,0)){
						if(mkdir("/uat0/BackUp",0700) != 0)

						goto FILE_ERR;
				}
			}
		}
#endif
#ifndef _LINUX
		if(access(BACKUP_PATH_CF,S_IFDIR)){
#else
		else if(access(BACKUP_PATH_CF,0)){		//NSv3 porting: to check directory
#endif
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
#endif/*_LINUX*/
			if( CF_makdir(BACKUP_PATH_CF, 0, 0) != 0 ){
				goto FILE_ERR;
			}				
		}
#ifdef _LINUX						// NSV3 Porting: USB support
		if(IsUSBDestination("MacroFunction")){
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
#endif//_LINUX
			sprintf(szPath,"%s/%s",BACKUP_PATH_CF,szFileName);
		}
		if(access(szPath,00) == 0){
			if(access(szPath,02) != 0){
				goto FILE_ERR;
			}
		}

		//テンポラリに書き込む
#ifdef _LINUX						// NSV3 Porting: USB support
		if(IsUSBDestination("MacroFunction")){
//======================================================
// [NSV3 Porting] Check condition for USB memory remain
//======================================================
			long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
			int		nPC = 0;
			PNLCheckUSBRemain( pprgGlobal );
			WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
			if(USB_Full_flag==1)
				return 2;
			sprintf(szTmpPath,"%s/%s",BACKUP_PATH_CF_USB,"_$_$NS_$.$_$");
		}
		else
#endif
		{
//=====================================================
// [NSV3 Porting] Check condition for CF memory remain
//=====================================================
#ifdef _LINUX
			long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
			int		nPC = 0;
			PNLCheckCFRemain( pprgGlobal );
			WORD CF_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
			if(CF_Full_flag==1)
				return 2;
#endif/*_LINUX*/
			sprintf(szTmpPath,"%s/%s",BACKUP_PATH_CF,"_$_$NS_$.$_$");
		}
		fp=CF_open(szTmpPath,"wb");
		if(fp == NULL){
			goto FILE_ERR;
		}

		if(fwrite(sp,sizeof(WORD),nSize,fp)!=nSize){
			goto FILE_ERR;
		}

		if(CF_close(fp,szTmpPath,"wb")==EOF){
			goto FILE_ERR;
		}

		if(TmpToOrgCopy(szTmpPath,szPath)==-2){
			goto FILE_ERR;
		}
	}

	free(sp);
	sp = NULL;

	//戻り値のセット
	dv.data.lv = 0;
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));

	///ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
	IPSSCheckCFRemain( pParam->pHandle );

	return 0;

//ファイルエラー
FILE_ERR:
	if(sp){
		free(sp);
		sp=NULL;
	}
	if(fp){
		CF_close(fp,szTmpPath,"wb");
	}

	if(access(szTmpPath,S_IFDIR) != -1){
		CF_delete(szTmpPath,S_IWRITE);
	}

	dv.data.lv = -1;
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));

	///ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
	IPSSCheckCFRemain( pParam->pHandle );

	return 0;
	
//引数エラー
ARG_ERR:
	if(sp){
		free(sp);
		sp=NULL;
	}
	if(fp){
		CF_close(fp,szTmpPath,"wb");
	}

	if(access(szTmpPath,0) != -1){
		CF_delete(szTmpPath,S_IWRITE);
	}

//	dv.data.lv = -2;
//	dv.nFlag = ANS_INT_F;
//	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));

	///ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
	IPSSCheckCFRemain( pParam->pHandle );

	return -1;
}
//Ver4 データリードライトマクロ 2002.12.16 <<


/**
 * WriteHostBマクロの処理です。 \n
 * 内部メモリのビットデータをPLCに書き込む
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
int ExecWriteHostB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,d,dv;
	int n,r,addr,ch,h;
	void *sp;
	ADDRESS_NUM *aNum;
	ADDRESS_NUM addrWK;
	int ssize,nrc,mres,sres,nret;
	BYTE *pData;
	long lTemp;								///BCD/BIN変換用
	short nTemp;							///BCD/BIN変換用
	short sRet1,sRet2,sRet3,sRet4,sRet5;	///BCD/BIN変換結果
	short nType[5];						///WORD_F/LONG_F
										///[0]:n,[1]:r,[2]:addr,[3]:ch,[4]:h
#ifdef SH_4
	ADDRESS_NUM NumWk;
#endif /*SH_4*/

	///    フォーマット：WriteHostB(h,ch,addr,r,S,n);
	///  ●マクロ命令のデータ構成項目
	///   構成項目		説明
	///	s1:MACRO_OBJ	n		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	n = sv.data.lv;
	nType[0] = stk[*stkp].nFlag;
	///	s2:MACRO_OBJ	S		（ＮＳ内部メモリ指定）
	///	   マクロデータ
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));
	switch(d.nFlag){
	case BIT_F:
		ssize = sizeof(short);		// local deviceは1点当たり1wordでセットされるため
		break;
	case WORD_F:
	case LONG_F:
	default:
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	///	s3:MACRO_OBJ	r		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	r = sv.data.lv;	
	nType[1] = stk[*stkp].nFlag;
	///	s4:MACRO_OBJ	addr	（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	addr = sv.data.lv;
	nType[2] = stk[*stkp].nFlag;
	///	s5:MACRO_OBJ	ch		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	ch = sv.data.lv;	
	nType[3] = stk[*stkp].nFlag;
	///	s6:MACRO_OBJ	h		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	h = sv.data.lv;
	nType[4] = stk[*stkp].nFlag;
	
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
	if( !sRet3 || !sRet4 || PNLLDStructFromLDPara( pParam->pHandle, h, ch, addr, r, d.nFlag, &addrWK ) < 0 ){	// ﾁｬﾈﾙ種別なし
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
		( h < 0 || h > 100 )				||	// 0～100Ch
		( !sRet1 || !sRet2 || !sRet3 || !sRet4 || !sRet5 )	){	// BCD/BINｴﾗｰ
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
	sp = (void *)malloc(n*ssize);
	if(sp==NULL) {
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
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

	nrc = 0;
	IPSSSetFinsErrorMode( pParam->pHandle, 1 );
	IPSSGetMemData(pParam->pHandle,aNum,sp,n,0, INVALID_CHECK_PTMEM, false);
	if( wincmn->getnNowError1() ){
		IPSSGetFinsResponse( pParam->pHandle, &mres, &sres );
		nrc = ((mres<<8) | (sres &0xff));		
#ifndef _LINUX
		IPSSSetFinsErrorMode( pParam->pHandle, 0 );
#endif		
	}	
	if( nrc == 0 ){
		/// todo 1. NSV621: ﾓﾆﾀ性能改善制御対応(ﾓﾆﾀとSB/SW停止要求をﾏｸﾛ単位で行う)
	    PNLStopMonitorControl(pParam->pHandle, (MONITOR_MASK|SBSW_MASK) );
		/// PLCに対して指定された種別、アドレスの値を書き出す読み出す
		nret = IPSSSetPlcData(pParam->pHandle, h, ch, addr, r, n, d.nFlag, sp, &mres, &sres);
		nrc = ((mres<<8) | (sres &0xff));		
#ifndef _LINUX
		if( nret < 0 ){
			IPSSSetFinsErrorMode( pParam->pHandle, 0 );
		}
#endif		
	}
	IPSSSetFinsErrorMode( pParam->pHandle, 0 );

	/// FINSｺﾏﾝﾄﾞの戻り値を返す
	dv.nFlag = ANS_INT_F;
	dv.data.lv = nrc;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	free(sp);
	return 0;
}

/**
 * WriteHostWマクロの処理です。 \n
 * 内部メモリのワードデータをPLCに書き込む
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
int ExecWriteHostW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,d,dv;
	int n,addr,ch,h;
	void *sp;
	ADDRESS_NUM *aNum;
	ADDRESS_NUM addrWK;
	int ssize,nrc,mres,sres,nret;
	BYTE *pData;
	long lTemp;							///BCD/BIN変換用
	short nTemp;						///BCD/BIN変換用
	short sRet1,sRet2,sRet3,sRet4;		///BCD/BIN変換結果
	short nType[4];						///WORD_F/LONG_F
										///[0]:n,[1]:addr,[2]:ch,[3]:h
#ifdef SH_4
	ADDRESS_NUM NumWk;
#endif /*SH_4*/

	///    フォーマット：WriteHostB(h,ch,addr,S,n);
	///  ●マクロ命令のデータ構成項目
	///   構成項目		説明
	///	s1:MACRO_OBJ	n		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	n = sv.data.lv;	
	nType[0] = stk[*stkp].nFlag;
	///	s2:MACRO_OBJ	S		（ＮＳ内部メモリ指定）
	///	   マクロデータ
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));
	switch(d.nFlag){
	case WORD_F:
		ssize = sizeof(short);
		break;
	case LONG_F:
		ssize = sizeof(long);
		break;
	case BIT_F:
	default:
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	///	s3:MACRO_OBJ	addr	（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	addr = sv.data.lv;
	nType[1] = stk[*stkp].nFlag;
	///	s4:MACRO_OBJ	ch		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	ch = sv.data.lv;
	nType[2] = stk[*stkp].nFlag;
	///	s5:MACRO_OBJ	h		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){return -1;}
	h = sv.data.lv;
	nType[3] = stk[*stkp].nFlag;

	///BCD/BIN変換
	sRet1 = 1; sRet2 = 1; sRet3 = 1; sRet4 = 1;
	if( nType[0] == WORD_F ){
		nTemp = ( short )n;
		sRet1 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		n = ( short )nTemp;
	}else if( nType[0] == LONG_F){
		lTemp = n;
		sRet1 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		n = lTemp;
	}

	if( nType[1] == WORD_F ){
		nTemp = ( short )addr;
		sRet2 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		addr = ( short )nTemp;
	}else if( nType[1] == LONG_F){
		lTemp = addr;
		sRet2 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		addr = lTemp;
	}

	if( nType[2] == WORD_F ){
		nTemp = ( short )ch;
		sRet3 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		ch = ( short )nTemp;
	}else if( nType[2] == LONG_F){
		lTemp = ch;
		sRet3 = IPSSCnvIndirectBcdBinLong( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &lTemp );
		ch = lTemp;
	}

	if( nType[3] == WORD_F ){
		nTemp = ( short )h;
		sRet4 = IPSSCnvIndirectBcdBin( pParam->pHandle, TYPE_MACROINDIRECT, CNVTYPE_BCD2BIN, &nTemp );
		h = ( short )nTemp;
	}else if( nType[3] == LONG_F){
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
	sp = (void *)malloc(n*ssize);
	if(sp==NULL) {
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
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

	nrc = 0;
	IPSSSetFinsErrorMode( pParam->pHandle, 1 );
	IPSSGetMemData(pParam->pHandle,aNum,sp,n,0, INVALID_CHECK_PTMEM, false);
	if( wincmn->getnNowError1() ){
		IPSSGetFinsResponse( pParam->pHandle, &mres, &sres );		
		nrc = ((mres<<8) | (sres &0xff));		
#ifndef _LINUX
		IPSSSetFinsErrorMode( pParam->pHandle, 0 );
#endif
	}	
	if( nrc == 0 ){
		/// todo 1. NSV621: ﾓﾆﾀ性能改善制御対応(ﾓﾆﾀとSB/SW停止要求をﾏｸﾛ単位で行う)
	    PNLStopMonitorControl(pParam->pHandle, (MONITOR_MASK|SBSW_MASK) );
		/// PLCに対して指定された種別、アドレスの値を書き出す読み出す
		nret = IPSSSetPlcData(pParam->pHandle, h, ch, addr, 0, n, d.nFlag, sp, &mres, &sres);
		nrc = ((mres<<8) | (sres &0xff));		
#ifndef _LINUX
		if( nret < 0 ){
			IPSSSetFinsErrorMode( pParam->pHandle, 0 );
		}
#endif		
	}
	IPSSSetFinsErrorMode( pParam->pHandle, 0 );

	/// FINSｺﾏﾝﾄﾞの戻り値を返す
	dv.nFlag = ANS_INT_F;
	dv.data.lv = nrc;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	free(sp);
	return 0;
}
