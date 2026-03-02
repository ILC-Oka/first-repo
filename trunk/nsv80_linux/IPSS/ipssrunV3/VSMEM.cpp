// ============================================================================
// @(h) VSMEM.cpp        ver 1.02 ( '00.10.07 S.Nakamura )
// @(h) VSMEM.cpp        ver 1.01 ( '00.10.02 S.Nakamura )
// @(h) VSMEM.cpp        ver 1.00 (  ILC )

// @(s)
//  共有メモリアクセス関数
//

// 修正履歴: 00/10/02 PNLSetCWでSWのアドレス範囲チェックを修正（s.nakamura)
// 修正履歴: 00/10/07 PNLGetIndex() PNLGetIndexDirect()でインデックスのBCD変換対応（s.nakamura)


#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;
// 00/05/09 add (E)


/* function prototypes for BCD Conversion(see also ipssapi.cpp) 2000.10.7 s.nakamura */
short IPSSPNLConvBcd2BinShortForSW(WORD wBCD, short *psResult);
short IPSSPNLConvBin2BcdShortForSW(short sBIN, WORD *pwResult);
short IPSSChkScreenExist(short nNumber);



typedef int(__stdcall *STARTCORERUN)(_TCHAR *,PPANEL_RUN_GLOBAL);

static int StartSmemServer(TCHAR *pszPath,PPANEL_RUN_GLOBAL pprgGlobal)
{
	_TCHAR pszDll[MAX_PATH];
	HINSTANCE hInst = 0;
	STARTCORERUN pStartCoreRun;
	int rc;
	// CoreRunIf.Dllにて起動する
	_stprintf(pszDll,("%s\\CoreRunIf.dll"),pszPath);
	hInst = LoadLibrary(pszDll);
	if ( hInst ){
		rc = NO_ERROR;
/* XXX */
#ifdef _WIN32_WCE
		pStartCoreRun = (STARTCORERUN)GetProcAddress(hInst,TEXT("StartCoreRun"));
#else
		pStartCoreRun = (STARTCORERUN)GetProcAddress(hInst,"StartCoreRun");
#endif
		if(pStartCoreRun){
			rc = pStartCoreRun(pszPath,pprgGlobal);
		} else {
			rc = SMEM_ERR_NOT_FOUND;
		}
		FreeLibrary(hInst);
		return rc;
	} else {
		return SMEM_ERR_NOT_FOUND;
	}
}

/**
 * PNLOpenVlinks
 * VLINKSのオープン処理を行う関数です。\n
 * イベントメモリのOPENを行う
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PANEL用GLOBAL構造体のポインタ
 * @param int nPC \n
 *         I: PC番号(=0固定)
 * @param int nPlace \n
 *         I: 呼び出した場所(=0固定)
 * @return =0:正常終了/-1:異常終了
 * @see 
 * @note 
 * todo 1. 2005.03.08 NSV7:ﾏﾙﾁﾍﾞﾝﾀﾞ対応(ﾃﾞﾊﾞｲｽ変換用ﾃﾞｺｰﾄﾞ定義の取り出し)
*/
ULONG WINAPI PNLOpenVlinks(PPANEL_RUN_GLOBAL pprgGlobal, 
										int nMode, int nPC, int nPlace)
{
//#ifndef _LINUX

	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	struct VLA_Open_ParaN vlop;				//	VLINKSオープンデータ
	_TCHAR szBuf[STRING_MAX+1];
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	ULONG rc;
	WORD nSize[4];
	int i,fExec;
	
	pprjfileData = pprgGlobal->getprojectdata() ;
	
	if ( pprgGlobal->getvlinks(nPC) != (HANDLE)NULL && 
		 pprgGlobal->getvlinks(nPC) != (HANDLE)SMEM_ERR_HANDLE)
		PNLCloseVlinks(pprgGlobal, nPC);
	
	vlop.lAppBufWsize = sizeof(PANEL_INFO);
	vlop.lRxMsgBsize = MAX_MESSAGE_COM;

	_stprintf(szBuf, (const char*)PANEL_NAME, pprgGlobal->getvlinknum(nPC));
	
	//	VLINKSは現状MBCSのため変換する(接続名称)
/* XXX */
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, 
		-1, vlop.szName, sizeof(vlop.szName),
		NULL, NULL);
#else
	strcpy( vlop.szName, szBuf );
#endif
	
	//	ネットワークPC名称
	if ( nPC == 0 )								//	0は自PC

	vlop.szServerName[0] = 0;
	else if ( pprjfileData->szNetPC[nPC][0] == 0 )
		vlop.szServerName[0] = 0;
	else
/* XXX */
#ifdef _UNICODE
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, 
			pprjfileData->szNetPC[nPC], 
			-1, vlop.szServerName, sizeof(vlop.szServerName),
			NULL, NULL);
#else
		strcpy( vlop.szServerName, pprjfileData->szNetPC[nPC] );
#endif

	fExec = 0;
	//	オープンする
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			rc = VLA_OpenN(&vlop, pprgGlobal->getvlinksaddr(nPC));
			if ( !rc )							//	成功したらO.K.
				break;
			if (rc == SMEM_ERR_APP_ALREADY_USED ){
				if ( pprgGlobal->getmultistart() == 1){
					//	2重接続
					pprgGlobal->setvlinknum(nPC,
											pprgGlobal->getvlinknum(nPC) + 1);
					_stprintf(szBuf, (const char*)PANEL_NAME, pprgGlobal->getvlinknum(nPC));
					//	VLINKSは現状MBCSのため変換する(接続名称)
#ifdef _UNICODE
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, 
						-1, vlop.szName, sizeof(vlop.szName),
						NULL, NULL);
#else
					strcpy( vlop.szName, szBuf );
#endif
					i = 0;
					rc = 0;
					Sleep(20);
					continue;
				} else {
					PNLFrameContinID(pprgGlobal,IDS_ERR_DUALSTART );
					return (ULONG)-1;
				}
			}
			if(rc == SMEM_ERR_CANNOT_OPEN && !fExec){		// Smem serverが起動されていない
				if(!StartSmemServer(pprgGlobal->getsystemdirectory(),pprgGlobal)){
					fExec=1;
					Sleep(1000);
				}
			}
			Sleep(100);
		}
		
		//	エラーチェック
		if ( rc )
		{
			if ( nMode != 0 )
			{
				if ( PNLRetryConfirm2(pprgGlobal, nPC, rc, PLACE_OPEN, 
												IDS_VLINKS_OPEN_ERR) == -1 )
					return((ULONG)-1);							//	終了
			}
		}
		if ( !rc )							//	成功したらO.K.
			break;
	}
	
#ifndef _LINUX
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			rc = VLA_ReadN(SMEM_SW, 200, 4, (short *)nSize, 
						   0L, pprgGlobal->getvlinks(nPC));
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_START) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc && nSize[3]>0)		// タイミングによってはまだ０の時が有るので待つ
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_START) == -1 )
				return(-1);
		}
		else
			break;
	}
	if(nSize[2]==OLD_SBSW_SIZE && nSize[3]==OLD_SBSW_SIZE){
		nSize[2] = PANEL_DEF_SBSIZE;
		nSize[3] = PANEL_DEF_SWSIZE;
		pprgGlobal->setoldvlinks(1);		// 旧バージョンVLINKS
	} else {
		pprgGlobal->setoldvlinks(0);
	}
	for ( i = 0 ; i < 4 ; i++ )
		pprgGlobal->setvlinkssize(nPC, i, nSize[i]);	//	VLINKS サイズ
#else /* _LINUX */
	pprgGlobal->setvlinkssize(nPC, 0, 256);			//
	pprgGlobal->setvlinkssize(nPC, 1, 256);			//
	pprgGlobal->setvlinkssize(nPC, 2, PANEL_OM_DEF_SBSIZE);			//	SB 96ﾋﾞｯﾄ
	pprgGlobal->setvlinkssize(nPC, 3, PANEL_OM_DEF_SWSIZE);			//	SW 128ﾜｰﾄﾞ

	rc = 0;
	/* 00/10/27 $SB/$SW共有メモリ領域の確保をPNLGetVlinksBufで行うと、
		初期化処理に間に合わないため、ココで行う */
	{
		size_t sizeMalloc;
		sizeMalloc = ( PANEL_OM_DEF_SBSIZE / 8 ) ;
		pprgGlobal->setsbswcb(nPC, (WORD *)LinkData2SBGlobals((int *)&sizeMalloc));
		if ( pprgGlobal->getsbswcb(nPC) == NULL)  {
			PNLReleaseVlinksBuf(pprgGlobal, nPC);
			PNLFrameContinIDUlong(pprgGlobal, IDS_OUTOF_MEMORY, PLACE_VLINKS_BUF);
			return ((ULONG)-1);
		}
		pprgGlobal->clearsbswcb(nPC, 0, sizeMalloc);
		pprgGlobal->setsbswcbsize(nPC, sizeMalloc);

		sizeMalloc = ( PANEL_OM_DEF_SWSIZE * sizeof(WORD) );
		pprgGlobal->setcw(nPC, (WORD *)LinkData2SWGlobals((int *)&sizeMalloc));
		if ( pprgGlobal->getcw(nPC) == NULL)  {
			PNLReleaseVlinksBuf(pprgGlobal, nPC);
			PNLFrameContinIDUlong(pprgGlobal, IDS_OUTOF_MEMORY, PLACE_VLINKS_BUF);
			return ((ULONG)-1);
		}
#ifndef _LINUX
		pprgGlobal->clearcw(nPC, 0, sizeMalloc);
		pprgGlobal->setcwsize(nPC, (ULONG)sizeMalloc);
#else
		size_t temp = sizeMalloc/8;
		pprgGlobal->clearcw(nPC, 0, temp);
		pprgGlobal->setcwsize(nPC, temp);
#endif
	}
#endif /* _LINUX */
#ifndef _LINUX
	_TCHAR szPath[_MAX_PATH];
	_stprintf(szPath,TEXT("%s\\%s.dll"),pprgGlobal->getsystemdirectory(),EXTVSMMNG);
	pprgGlobal->setesmmanageinstance(LoadLibrary(szPath));
	if( pprgGlobal->getesmmanageinstance() != NULL ){
#ifdef _WIN32_WCE
		pprgGlobal->setesmmanage((ESMMNGPROC)GetProcAddress(pprgGlobal->getesmmanageinstance(),TEXT("ESMMng")));
#else
		pprgGlobal->setesmmanage((ESMMNGPROC)GetProcAddress(pprgGlobal->getesmmanageinstance(),"ESMMng"));
#endif
	}
#endif /* _LINUX */

	/// todo 1. [NSV7]ﾃﾞｺｰﾄﾞ定義情報取得
	PNLAllocPlcAreaList (pprgGlobal);
//#else // _LINUX
	//ULONG rc = 0;
//#endif // _LINUX
	return(rc);
}



#ifndef NO_MACROSRC 

// MODULE   : PNLGetVlinksBuf()
// ABSTRACT : VLINKS読みだし用のバッファ取得
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功
//            0:失敗
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
ULONG WINAPI PNLGetVlinksBuf(PPANEL_RUN_GLOBAL pprgGlobal, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	size_t sizeMalloc;
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	long lMax, lMin;
	
	pprjfileData = pprgGlobal->getprojectdata() ;
	
#ifndef _LINUX
	lMin = pprgGlobal->getcbmin(nPC);
	lMax = pprgGlobal->getcbmax(nPC) * 1024;
	sizeMalloc = ( ( lMax - lMin ) / 8 ) +
		( pprgGlobal->getvlinkssize(nPC, 2) / 8 ) +
		pprgGlobal->getvlinkssize(nPC, 3) * sizeof(WORD);
	pprgGlobal->setsbswcb(nPC, (WORD *)malloc(sizeMalloc));
	pprgGlobal->clearsbswcb(nPC, 0, sizeMalloc));
	pprgGlobal->setsbswcbsize(nPC, sizeMalloc);
#else
	/* 00/10/27 領域の確保は、PNLOpenVlinks()で行う */
#endif /* _LINUX */
#ifndef _LINUX
	lMin = pprgGlobal->getcwmin(nPC);
	lMax = pprgGlobal->getcwmax(nPC) * 1024;
	sizeMalloc = (lMax - lMin) * sizeof(WORD);
	pprgGlobal->setcw(nPC, (WORD *)malloc(sizeMalloc));
	pprgGlobal->clearcw(nPC, 0, sizeMalloc);
	pprgGlobal->setcwsize(nPC, sizeMalloc);
#else
#endif /* _LINUX */
	if ( pprgGlobal->getsbswcb(nPC) == NULL || pprgGlobal->getcw(nPC) == NULL )
	{
//#ifndef _LINUX
		//	メモリ確保に失敗
		PNLReleaseVlinksBuf(pprgGlobal, nPC);
		PNLFrameContinIDUlong(pprgGlobal, IDS_OUTOF_MEMORY, PLACE_VLINKS_BUF);
		return(0);
//#endif //_LINUX
	}
	
	return(1);
}
#endif /* NO_MACROSRC */


// MODULE   : PNLCloseVlinks()
// ABSTRACT : VLINKSクローズ
// FUNCTION : 
// NOTE     : 
// RETURN   : vlinks リターンコード
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/**
 * VLINKSのクローズ処理を行う関数です。\n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PANEL用GLOBAL構造体のポインタ
 * @param int nPC \n
 *         I: PC番号(=0固定)
 * @return none
 * @see FrameWndProc()
 * @note 2003.10.23 NSV6:ラン終了処理対応により、再デバッグする
*/
void WINAPI PNLCloseVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	if ( pprgGlobal->getvlinks(nPC) != (HANDLE)NULL &&
		 pprgGlobal->getvlinks(nPC) != (HANDLE)SMEM_ERR_HANDLE) {
		VLA_CloseN(pprgGlobal->getvlinks(nPC));
	}
	pprgGlobal->setvlinks(nPC, (HANDLE)NULL);
	pprgGlobal->setvlinknum(nPC, 0);
}


#ifndef NO_MACROSRC 
/**
 * VLINKS読みだしバッファ開放処理を行う関数です。\n
 * CB/CW用共有メモリおよびSB/SW用データモジュールは、ここでUNLINKする。
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PANEL用GLOBAL構造体のポインタ
 * @param int nPC \n
 *         I: PC番号(=0固定)
 * @return none
 * @see FrameWndProc(),PNLCloseProjConfirm(),PNLLoadProject()
 * @note 2003.10.23 NSV6:ラン終了処理対応により、再デバッグする
 * @todo 1. 2005.03.09 NSV7:ﾏﾙﾁﾍﾞﾝﾀﾞ対応。ﾃﾞｺｰﾄﾞ情報の開放処理追加
*/
void WINAPI PNLReleaseVlinksBuf(PPANEL_RUN_GLOBAL pprgGlobal, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	if ( pprgGlobal->getsbswcb(nPC) != NULL )	{//	共有メモリ読み出しバッファ
#ifndef _LINUX /* 00/10/27 mod by nakata */
		free(pprgGlobal->getsbswcb(nPC));
#else /* _LINUX */
		UnLinkData2SBGlobals();
#endif /* _LINUX */
	}
	if ( pprgGlobal->getcw(nPC) != NULL ) {	//	共有メモリ読み出しバッファ
#ifndef _LINUX /* 00/10/27 mod by nakata */
		free(pprgGlobal->getcw(nPC));
#else /* _LINUX */
		UnLinkData2SWGlobals();
#endif /* _LINUX */
	}
	pprgGlobal->setsbswcb(nPC, NULL);
	pprgGlobal->setcw(nPC, NULL);

	/// todo 1. [NSV7]
	PNLFreePlcAreaList(pprgGlobal);

}

extern int sbswlocknum;
// MODULE   : PNLReadVlinks()
// ABSTRACT : 共有メモリの全点読み出し
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLReadVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	ULONG ulType[5], ulTop[5], ulNum[5],ulSize;
	ULONG rc;
	int i;
	long lMin, lMax;
#ifndef _LINUX
	short nIndex[PANEL_INDEX_SIZE];
	WORD *pSW;
	pSW = pprgGlobal->getsbswcb(nPC) + (pprgGlobal->getvlinkssize(nPC, 2) / 16);
	memcpy(nIndex,&pSW[PANEL_INDEX_HEAD],PANEL_INDEX_SIZE*sizeof(short));
#else
	short nIndex[PANEL_INDEX_SIZE];
	WORD *pSW;
	{
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		pSW = pprgGlobal->getcw(nPC);
		/* 00/10/21 前回値保管用のINDEX値を取得 */
		// 90
		// ~  INDEX用ﾜｰｸ領域(10CH):前回値比較用
		// 99
//#ifndef _LINUX
		memcpy(nIndex,&pSW[PANEL_INDEX_HEAD],PANEL_INDEX_SIZE*sizeof(short));
//#endif //_LINUX
	}
// 00/08/17 add by naka (E)
#endif /* _LINUX */

#ifndef _LINUX
	lMin = pprgGlobal->getcbmin(nPC) * 1024;
	lMax = pprgGlobal->getcbmax(nPC) * 1024;
#else /* _LINUX */
	lMin = pprgGlobal->getcbmin(nPC);
	lMax = pprgGlobal->getcbmax(nPC);
#endif /* _LINUX */
	if(pprgGlobal->getoldvlinks()){
		ulSize = 5;
		ulType[0] = SMEM_SB;
		ulTop[0]  = 0L;
		ulNum[0]  = OLD_SBSW_SIZE/16;
		ulType[1] = SMEM_VTM;
		ulTop[1]  = 0L;
		ulNum[1]  = (PANEL_DEF_SBSIZE-OLD_SBSW_SIZE)/16;
		ulType[2] = SMEM_SW;
		ulTop[2]  = 0L;
		ulNum[2]  = OLD_SBSW_SIZE;
		ulType[3] = SMEM_VTM;
		ulTop[3]  = 256L;
		ulNum[3]  = (PANEL_DEF_SWSIZE-OLD_SBSW_SIZE);
		ulType[4] = SMEM_CB;
		ulTop[4]  = lMin / 16;
		ulNum[4]  = (lMax - lMin) / 16;
	} else {
#ifndef _LINUX
		ulSize = 3;
		ulType[0] = SMEM_SB;
		ulTop[0]  = 0L;
		ulNum[0]  = pprgGlobal->getvlinkssize(nPC, 2) / 16;
		ulType[1] = SMEM_SW;
		ulTop[1]  = 0L;
		ulNum[1]  = pprgGlobal->getvlinkssize(nPC, 3);
		ulType[2] = SMEM_CB;
		ulTop[2]  = lMin / 16;
		ulNum[2]  = (lMax - lMin) / 16;
#else /* _LINUX */
		ulSize = 1;
		ulType[0] = SMEM_CB;
		ulTop[0]  = lMin / 16;
		ulNum[0]  = (lMax - lMin) / 16;
#endif /* _LINUX */
	}
	//	CW以外を複合読み出し
//#ifndef _LINUX
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			{
										//	複合読み出し 
				///メモリ領域の排他制御は関数内で行うものとする($SB)
			sbswlocknum = 1;
			rc = VLA_ReadMuxN(ulSize, ulType, ulTop, ulNum,
							  (short *)pprgGlobal->getsbswcb(nPC), pprgGlobal->getvlinks(nPC));
			}
			sbswlocknum = 0;
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				//	パイプの不具合。この場合は、クローズし再オープン
				//	これはOS/2で発生した問題。NTでも発生するかは不明。
				//	発生した場合、CMとのローカル接続をしている場合は、
				//	復旧されない。
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_RSBSWCB) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc )
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_RSBSWCB) == -1 )
				return(-1);
		}
		else
			break;
	}
//#endif //_LINUX	
	
	//	CWを一括読み出し 
#ifndef _LINUX
	lMin = pprgGlobal->getcwmin(nPC) * 1024;
	lMax = pprgGlobal->getcwmax(nPC) * 1024;
#else /* _LINUX */
	lMin = pprgGlobal->getcwmin(nPC);
	lMax = pprgGlobal->getcwmax(nPC);
#endif /* _LINUX */
//#ifndef _LINUX
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			///SWメモリ領域内の排他制御は関数内で行う
			sbswlocknum = 2;
			rc = VLA_ReadN(SMEM_CW, lMin, 
#ifndef _LINUX
						   pprgGlobal->getcwsize(nPC) / sizeof(WORD),
#else /* _LINUX */
				lMax,
#endif /* _LINUX */
						   (short *)pprgGlobal->getcw(nPC), 0L, pprgGlobal->getvlinks(nPC));
			sbswlocknum = 0;
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				//	パイプの不具合。この場合は、クローズし再オープン
				//	これはOS/2で発生した問題。NTでも発生するかは不明。
				//	発生した場合、CMとのローカル接続をしている場合は、
				//	復旧されない。
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_RCW) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc )
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_RCW) == -1 )
				return(-1);
		}
		else
			break;
	}
#ifndef _LINUX
	for(i=0;i<PANEL_INDEX_SIZE;i++){
		if(nIndex[i] != (short)pSW[i+PANEL_INDEX_HEAD])
			break;		// index changed!!
	}
	if(i < PANEL_INDEX_SIZE && PNLGetLocalIndexFlag()){
		return(2);
	}
#else
	{
		///pSWはgetcwの戻り値(排他制御対象)
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		for(i=0;i<PANEL_INDEX_SIZE;i++){
			// 27
			// ~  INDEX用領域(10CH):前回値と比較して違っているか確認
			// 36
			
//#ifndef _LINUX //�v���g�^�C�v�����������̂��߁A�ꎞ�I�ɏ��������Ȃ��ӏ�
			if(nIndex[i] != (short)pSW[i+PANEL_SYSCW_INDEX0]) {
				/* 00/10/21 値が前回比較時と違っていたら、値をｾｯﾄし直しておく */
				pSW[PANEL_INDEX_HEAD+i] = (short)pSW[i+PANEL_INDEX_HEAD_OM];
				break;		// index changed!!
			}

//#endif //_LINUX
		}
	}
	if(i < PANEL_INDEX_SIZE && PNLGetLocalIndexFlag()){
		// local device with index 有り
		return(2);
	}
// 00/08/17 add by naka (E)
#endif /* _LINUX */
	return(1);
}
#endif /* NO_MACROSRC */


#ifndef	_LINUX
// MODULE   : PNLGetSB()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値(0 or 1)
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
WORD WINAPI PNLGetSB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	WORD *p;
	WORD  wBit;
	DWORD dwNum;
	WORD wRet;
	
	dwNum = lAdrs / 16;
	wBit = (WORD)(lAdrs - ( dwNum * 16 ));
	TRACE0(("PNLGetSB lAdrs=%ld,dwNum=%ld,wBit=%ld\n", lAdrs, dwNum, wBit));
	
	if ( 0 > lAdrs || 
		 lAdrs >= (long)pprgGlobal->getvlinkssize(nPC, 2) )
		return(0);
	SbExclusion sema;  ///SB/SW領域排他制御(SW)
	p = pprgGlobal->getsbswcb(nPC);
	wRet = ( p[dwNum] >> wBit ) & 0x1;
	
	return(wRet);
}
#endif


#ifndef	_LINUX
// MODULE   : PNLGetSW()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
WORD WINAPI PNLGetSW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	WORD *p;
	TRACE0(("PNLGetSW lAdrs=%ld\n", lAdrs));
	if ( 0 > lAdrs || 
		 lAdrs >= (long)pprgGlobal->getvlinkssize(nPC, 3) )
		return(0);
	SbExclusion sema;  ///SB/SW領域排他制御(SB)
	p = pprgGlobal->getsbswcb(nPC) + (pprgGlobal->getvlinkssize(nPC, 2) / 16);
	return(p[lAdrs]);
}
#endif
// MODULE   : PNLGetIndex()
// ABSTRACT : Indexの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : 00-10-07    中村伸一郎
/**
* Indexの値取得(読みだしバッファから)を行う関数である。 \n
* @param	PPANEL_RUN_GLOBAL pprgGlobal \n
* @param	ilong lAdrs \n
* @param	int nPC \n
* @return	short \n
*			インデックス値 \n
* @see		NONE \n
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
*/
short WINAPI PNLGetIndex(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	short *p;
	WORD  *wp;
	short sNum,sRet;

	TRACE0(("PNLGetIndex lAdrs=%ld\n", lAdrs));
// 00/08/17 add by naka (S)
#ifndef _LINUX
	lAdrs += PANEL_INDEX_HEAD;
	if ( 0 > lAdrs || 
		 lAdrs >= (long)pprgGlobal->getvlinkssize(nPC, 3) )
		return(0);
	p = (short *)(pprgGlobal->getsbswcb(nPC) + (pprgGlobal->getvlinkssize(nPC, 2) / 16));
	return(p[lAdrs]);
#else
	if ( 0 > lAdrs || 
			lAdrs >= (long)PANEL_SYSCW_INDEX9 )
		return(0);
	lAdrs += PANEL_SYSCW_INDEX0;

// 2004-04-27	$SWのBCD／バイナリ対応
	{
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		wp = pprgGlobal->getcw(nPC);
		sNum = wp[lAdrs];
	}
	sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_INDEX, CNVTYPE_BCD2BIN, &sNum);
	switch (sRet) {
	case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
		return(0);
	case 1: 	/* BCDモードでBCDとして正しい		*/
		return(sNum);
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
#endif /* _LINUX	*/
// 00/08/17 add by naka (E)
}

#ifndef	_LINUX
// MODULE   : PNLGetIndexDirect()
// ABSTRACT : Indexの値取得(SMEMから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値
// CREATE   : 99-09-16    K.Konomi
// UPDATE   : 00-10-07    中村伸一郎
/**
* Indexの値取得(SMEMから)を行う関数である。 \n
* @param	PPANEL_RUN_GLOBAL pprgGlobal \n
* @param	ilong lAdrs \n
* @param	int nPC \n
* @return	short \n
*			インデックス値 \n
* @see		NONE \n
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
*/
short WINAPI PNLGetIndexDirect(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	ULONG rc;
	short nData = 0;
	WORD  wNum;
	short sNum,sRet;

	TRACE0(("PNLGetIndexDirect lAdrs=%ld\n", lAdrs));
// 00/08/17 mod by naka (S)
#ifndef _LINUX
	lAdrs += PANEL_INDEX_HEAD;
	if ( 0 > lAdrs || 
		 lAdrs >= (long)pprgGlobal->getvlinkssize(nPC, 3) )
		return(0);
	if(pprgGlobal->getoldvlinks()){
		rc = VLA_ReadN(SMEM_VTM, lAdrs-OLD_SBSW_SIZE, 1, (short *)&nData, 
					   0L, pprgGlobal->getvlinks(nPC));
	} else {
		rc = VLA_ReadN(SMEM_SW, lAdrs, 1, (short *)&nData, 
					   0L, pprgGlobal->getvlinks(nPC));
	}
	return nData;
#else
	lAdrs += PANEL_INDEX_HEAD;
	if ( 0 > lAdrs || 
			lAdrs >= (long)PANEL_SYSCW_INDEX9 )
		return(0);
	rc = VLA_ReadN(SMEM_SW, lAdrs, 1, (short *)&nData, 
				   0L, pprgGlobal->getvlinks(nPC));

// 2004-04-27	$SWのBCD／バイナリ対応
	sNum = (WORD)nData;
	sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_INDEX, CNVTYPE_BCD2BIN, &sNum);
	switch (sRet) {
	case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
		nData = 0;
	case 1: 	/* BCDモードでBCDとして正しい		*/
		nData = sNum;
	}
	return nData;
#endif /* _LINUX	*/
// 00/08/17 mod by naka (E)
}
#endif

#ifndef	_LINUX
// MODULE   : PNLGetSWLong()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
long WINAPI PNLGetSWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	short *p;
	long lData;

	TRACE0(("PNLGetSWLong lAdrs=%ld\n", lAdrs));
	if ( 0 > lAdrs || 
		 lAdrs >= (long)pprgGlobal->getvlinkssize(nPC, 3) )
		return(0);

	SbExclusion sema;  ///SB/SW領域排他制御(SB)
	p = (short*)(pprgGlobal->getsbswcb(nPC) + (pprgGlobal->getvlinkssize(nPC, 2) / 16));
	memcpy( &lData,&p[lAdrs],sizeof(LONG));

	return(lData);
}
#endif

// MODULE   : PNLGetCB()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値(0 or 1)
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
WORD WINAPI PNLGetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	long lMin, lMax;
	WORD *p;
	WORD  wBit;
	DWORD dwNum;
	WORD wRet;

#ifdef _LINUX
	/* この関数を呼び出した結果は、INTA専用部分のもののみを返す(0-31bit) */
	lMin = 0;
	lMax = pprgGlobal->getvlinkssize(nPC, 0);
	if ( lMin > lAdrs || lAdrs >= lMax )
		return(0);
	
	
/* 00/05/29 Add (S) */
	/* OMRON版のものは、+100されている 				*/
	/* INTAのものは全部48bit移行に入れておく 	   	*/
	if (lAdrs>=PANEL_SYSMEM_OM_OFFSET) 	lAdrs-=PANEL_SYSMEM_OM_OFFSET;
	else 								lAdrs += PANEL_SYSCB_OM_OFFSET_BIT;
/* 00/05/29 Add (E) */
	dwNum = lAdrs / 16;
	wBit = (WORD)(lAdrs - ( dwNum * 16 ));
	SbExclusion sema;  ///SB/SW領域排他制御(SW)
	p = pprgGlobal->getsbswcb(nPC);
#ifdef _DBGPRNI
	printf("PNLGetCB 2 lAdrs=%ld,dwNum=%ld,wBit=%ld, data=[0x%04X][0x%04X][0x%04X][0x%04X][0x%04X]\n",lAdrs,dwNum,wBit,p[0],p[1],p[2],p[3],p[4]);
#endif /* _DBGPRNI */
#else /* _LINUX */
	lMin = pprgGlobal->getcbmin(nPC) * 1024;
	lMax = pprgGlobal->getcbmax(nPC) * 1024;
	if ( lMin > lAdrs || lAdrs >= lMax )
		return(0);
	SbExclusion sema;  ///SB/SW領域排他制御(SW)
	p = pprgGlobal->getsbswcb(nPC) + 
		(pprgGlobal->getvlinkssize(nPC, 2) / 16) + 
		pprgGlobal->getvlinkssize(nPC, 3);
	dwNum = lAdrs / 16;
	wBit = (WORD)(lAdrs - ( dwNum * 16 ));
#endif /* _LINUX */
	wRet = ( p[dwNum] >> wBit ) & 0x1;
	
	return(wRet);
}


// MODULE   : PNLGetCW()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : lSize は byte 数
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLGetCW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, unsigned long ulSize, void *pData, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	long lMin, lMax;
	
#ifdef _LINUX
	/* この関数を呼び出した結果は、INTA専用部分のもののみを返す(0-31chanel) */
	WORD *p;
	lMin = pprgGlobal->getcwmin(nPC);
	lMax = pprgGlobal->getcwmax(nPC);

	/* 00/05/29 (S) 全部37Chanel移行に入れる */
	if (lAdrs>=PANEL_SYSMEM_OM_OFFSET) 	lAdrs -=PANEL_SYSMEM_OM_OFFSET;
	else 								lAdrs += PANEL_SYSCW_OM_AREA;
	/* 00/05/29 (E) 全部37Chanel移行に入れる */
	if ( lMin > lAdrs || lAdrs + (long)(ulSize/2) > lMax )
		return;
	pprgGlobal->movefromcw(pData, nPC, lAdrs, ulSize);
#else /* _LINUX */
	lMin = pprgGlobal->getcwmin(nPC) * 1024;
	lMax = pprgGlobal->getcwmax(nPC) * 1024;
	if ( lMin > lAdrs || lAdrs + (long)(ulSize/2) > lMax )
		return;
	pprgGlobalData->movefromcw(pData, nPC, lAdrs, ulSize);
#endif /* _LINUX */
	
}


// MODULE   : PNLGetCWWord()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
WORD WINAPI PNLGetCWWord(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	WORD wData = 0;

//#ifndef _LINUX
	PNLGetCW(pprgGlobal, lAdrs, sizeof(WORD), (void*)&wData, nPC);
//#endif //_LINUX
	
	return(wData);
}


// MODULE   : PNLGetCWShort()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
short WINAPI PNLGetCWShort(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	short sData = 0;
	
	PNLGetCW(pprgGlobal, lAdrs, sizeof(short), (void*)&sData, nPC);
	
	return(sData);
}


#ifndef	_LINUX
// MODULE   : PNLGetCWLong()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
long WINAPI PNLGetCWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	long lData = 0;
	
	PNLGetCW(pprgGlobal, lAdrs, sizeof(long), (void*)&lData, nPC);
	
	return(lData);
}
#endif

#ifndef	_LINUX
// MODULE   : PNLGetCWULong()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
unsigned long WINAPI PNLGetCWULong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	unsigned long ulData = 0;
	
	PNLGetCW(pprgGlobal, lAdrs, sizeof(unsigned long), (void*)&ulData, nPC);
	
	return(ulData);
}
#endif

#ifndef	_LINUX
// MODULE   : PNLGetCWFloat()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
float WINAPI PNLGetCWFloat(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	float fData = 0;
	
	PNLGetCW(pprgGlobal, lAdrs, sizeof(float), (void*)&fData, nPC);
	
	return(fData);
}
#endif

#ifndef	_LINUX
// MODULE   : PNLGetStringU()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 受け取りバッファは、size+1 WORD確保のこと
//          : size+1 に NULLをセットします(UNICODE文字列)。
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLGetCWStringU(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, long lLen, _TCHAR *pszData, int nPC)
{
	ASSERT(pszData != NULL);
	PNLGetCW(pprgGlobal, lAdrs, lLen*2, pszData, nPC);
	pszData[lLen] = 0;
}
#endif

#ifndef	_LINUX
// MODULE   : PNLGetStringM()
// ABSTRACT : 共有メモリの値取得(読みだしバッファから)
// FUNCTION : 
// NOTE     : 受け取りバッファは、size+1 bytes確保のこと
//          : size+1 に NULLをセットします(マルチバイト文字列)。
// RETURN   : 値
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLGetCWStringM(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, long lLen, char *pszData, int nPC)
{
	ASSERT(pszData != NULL);
	PNLGetCW(pprgGlobal, lAdrs, lLen, pszData, nPC);
	pszData[lLen] = 0;
}
#endif

#ifndef	_LINUX
// MODULE   : PNLSetSB()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/* XXX */
int WINAPI PNLSetSB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	int i;
	char c;
	ULONG rc;
	
	if ( 0 > lAdrs || 
		 lAdrs >= (long)pprgGlobal->getvlinkssize(nPC, 2) )
		return(0);
	
	c = (char)(wData&0x01);
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			if(pprgGlobal->getoldvlinks() && lAdrs>=OLD_SBSW_SIZE){
				rc = VLA_WriteBitN(SMEM_VTM, lAdrs-OLD_SBSW_SIZE, 1, &c, 0, 
								   pprgGlobal->getvlinks(nPC));
			} else {
				rc = VLA_WriteBitN(SMEM_SB, lAdrs, 1, &c, 0, 
								   pprgGlobal->getvlinks(nPC));
			}
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				//	パイプの不具合。この場合は、クローズし再オープン
				//	これはOS/2で発生した問題。NTでも発生するかは不明。
				//	発生した場合、CMとのローカル接続をしている場合は、
				//	復旧されない。
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_WSB) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc )
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_WSB) == -1 )
				return(-1);
		}
		else
			break;
	}
	return(1);
}
#endif

#ifndef	_LINUX
// MODULE   : PNLSetSW()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/* XXX */
int WINAPI PNLSetSW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	ULONG rc;
	int i;
	
	if ( 0 > lAdrs || 
		 lAdrs >= (long)pprgGlobal->getvlinkssize(nPC, 3) )
		return(0);
	
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			if(pprgGlobal->getoldvlinks() && lAdrs>=OLD_SBSW_SIZE){
				rc = VLA_WriteN(SMEM_VTM, lAdrs, 1, (short *)&wData, 
								0, pprgGlobal->getvlinks(nPC));
			} else {
				rc = VLA_WriteN(SMEM_SW, lAdrs, 1, (short *)&wData, 
								0, pprgGlobal->getvlinks(nPC));
			}
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				//	パイプの不具合。この場合は、クローズし再オープン
				//	これはOS/2で発生した問題。NTでも発生するかは不明。
				//	発生した場合、CMとのローカル接続をしている場合は、
				//	復旧されない。
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_WSW) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc )
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_WSW) == -1 )
				return(-1);
		}
		else
			break;
	}
	return(1);
}
#endif
#ifndef	_LINUX
// MODULE   : PNLSetSWLong()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/* XXX */
int WINAPI PNLSetSWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, long lData, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	ULONG rc;
	int i;
	
	if ( 0 > lAdrs || 
		 lAdrs >= (long)pprgGlobal->getvlinkssize(nPC, 3) )
		return(0);
	
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			if(pprgGlobal->getoldvlinks() && lAdrs>=OLD_SBSW_SIZE){
				rc = VLA_WriteN(SMEM_VTM, lAdrs, 2, (short *)&lData, 
								0, pprgGlobal->getvlinks(nPC));
			} else {
				rc = VLA_WriteN(SMEM_SW, lAdrs, 2, (short *)&lData, 
								0, pprgGlobal->getvlinks(nPC));
			}
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				//	パイプの不具合。この場合は、クローズし再オープン
				//	これはOS/2で発生した問題。NTでも発生するかは不明。
				//	発生した場合、CMとのローカル接続をしている場合は、
				//	復旧されない。
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_WSW) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc )
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_WSW) == -1 )
				return(-1);
		}
		else
			break;
	}
	return(1);
}
#endif
#ifndef	_LINUX
// MODULE   : PNLSetSWBit()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/* XXX */
int WINAPI PNLSetSWBit(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	ULONG rc;
	int i;
	char c;

	if ( 0 > lAdrs || 
		 lAdrs/16 >= (long)pprgGlobal->getvlinkssize(nPC, 3) )
		return(0);
	c = (char)(wData & 1);
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			if(pprgGlobal->getoldvlinks() && lAdrs/16>=OLD_SBSW_SIZE){
				rc = VLA_WriteBitN(SMEM_VTM, lAdrs, 1, &c, 
								   0, pprgGlobal->getvlinks(nPC));
			} else {
				rc = VLA_WriteBitN(SMEM_SW, lAdrs, 1, &c, 
								   0, pprgGlobal->getvlinks(nPC));
			}
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				//	パイプの不具合。この場合は、クローズし再オープン
				//	これはOS/2で発生した問題。NTでも発生するかは不明。
				//	発生した場合、CMとのローカル接続をしている場合は、
				//	復旧されない。
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_WSW) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc )
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_WSW) == -1 )
				return(-1);
		}
		else
			break;
	}
	return(1);
}
#endif

// MODULE   : PNLSetCB()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/* XXX */
int WINAPI PNLSetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	char c;
	int i;
	ULONG rc;
	long lMin, lMax;
	
	TRACE0(("PNLSetCB lAdrs=%ld\n", lAdrs));
#ifdef _LINUX
	/* この関数を呼び出した結果は、INTA専用部分のもののみ書込み(0-31bit) */
	lMin = pprgGlobal->getcbmin(nPC);
	lMax = pprgGlobal->getcbmax(nPC);
	
	 /* �O�̂��� */
	if(lAdrs>=4000)
		lAdrs-=4000;
	
/* 00/05/29 Add (S) */
	/* OMRON版のものは、+100されている 				*/
	/* INTAのものは全部48bit移行に入れておく 	   	*/
	if (lAdrs>=PANEL_SYSMEM_OM_OFFSET) 	lAdrs-=PANEL_SYSMEM_OM_OFFSET;
	else 								lAdrs += PANEL_SYSCB_OM_OFFSET_BIT;
/* 00/05/29 Add (E) */
#else /* _LINUX */
	lMin = pprgGlobal->getcbmin(nPC) * 1024;
	lMax = pprgGlobal->getcbmax(nPC) * 1024;
#endif /* _LINUX */
	if ( lMin > lAdrs || lAdrs >= lMax )
		return(0);
	
/* XXX */
	c = (char)(wData&0x01);
//#ifndef _LINUX
	
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			rc = VLA_WriteBitN(SMEM_CB, lAdrs, 1, &c, 0, 
							   pprgGlobal->getvlinks(nPC));
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				//	パイプの不具合。この場合は、クローズし再オープン
				//	これはOS/2で発生した問題。NTでも発生するかは不明。
				//	発生した場合、CMとのローカル接続をしている場合は、
				//	復旧されない。
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_WCB) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc )
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_WCB) == -1 )
				return(-1);
		}
		else
			break;
	}
//#endif //_LINUX
	return(1);
}


// MODULE   : PNLSetCW()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : lSize は byte 数 (奇数は切り上げ)
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLSetCW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, 
								unsigned long ulSize, void *pData, int nPC)
{
//#ifndef _LINUX
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	long lMin, lMax;
	ULONG rc;
	int i;
	
	TRACE0(("PNLSetCW lAdrs=%ld,ulSize=%ld\n", lAdrs, ulSize));
#ifdef _LINUX
	/* この関数を呼び出した結果は、INTA専用部分のもののみ書込み(0-31Chanel) */
	lMin = pprgGlobal->getcwmin(nPC);
	lMax = pprgGlobal->getcwmax(nPC);
	if(lAdrs>=4000) /* 念のため */
			lAdrs-=4000;

/* 00/05/29 Add (S) */
	/* OMRON版のものは、+100されている 				*/
	/* INTAのものは全部37移行に入れておく 	   	*/
	if (lAdrs>=PANEL_SYSMEM_OM_OFFSET) 	lAdrs-=PANEL_SYSMEM_OM_OFFSET;
	else 								lAdrs += PANEL_SYSCW_OM_AREA;
/* 00/05/29 Add (E) */

	if ( lMin > lAdrs || lAdrs + (long)(ulSize/2) > lMax ) {
		return(NO_ERROR);
	}
				/* s.nakamura lAdrs調整前に上の範囲チェックをしていたために
					128以降（インデックス1以降)に書き込みできていなかったので修正
					2000.10.2	*/

#else /* _LINUX */
	lMin = pprgGlobal->getcwmin(nPC) * 1024;
	lMax = pprgGlobal->getcwmax(nPC) * 1024;
	if ( lMin > lAdrs || lAdrs + (long)(ulSize/2) > lMax )
		return(NO_ERROR);
#endif /* _LINUX */
/* XXX */
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			rc = VLA_WriteN(SMEM_CW, lAdrs, (ulSize+1)/sizeof(WORD),
							(short *)pData, 0, pprgGlobal->getvlinks(nPC));
			TRACE0(("VLA_WriteN rc==%ld\n", rc));
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				//	パイプの不具合。この場合は、クローズし再オープン
				//	これはOS/2で発生した問題。NTでも発生するかは不明。
				//	発生した場合、CMとのローカル接続をしている場合は、
				//	復旧されない。
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_WCW) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc )
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_WCW) == -1 )
				return(-1);
		}
		else
			break;
	}
//#endif // _LINUX
	return(1);
}
#ifndef	_LINUX
// MODULE   : PNLSetCWBit()
// ABSTRACT : 共有メモリ(CWのビット指定)に値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLSetCWBit(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	char c;
	int i;
	ULONG rc;
	long lMin, lMax;
	
	TRACE0(("PNLSetCWBit lAdrs=%ld\n", lAdrs));
#ifdef _LINUX
	lMin = pprgGlobal->getcwmin(nPC);
	lMax = pprgGlobal->getcwmax(nPC);
	if(lAdrs>=4000) /* 念のため */
			lAdrs-=4000;
	if ( lMin > lAdrs/16 || lAdrs/16 >= lMax )
		return(0);
#else /* _LINUX */
	lMin = pprgGlobal->getcwmin(nPC) * 1024;
	lMax = pprgGlobal->getcwmax(nPC) * 1024;
	if ( lMin > lAdrs/16 || lAdrs/16 >= lMax )
		return(0);
#endif /* _LINUX */
	
	c = (char)(wData&0x01);
/* XXX */
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			rc = VLA_WriteBitN(SMEM_CW, lAdrs, 1, &c, 0, 
							   pprgGlobal->getvlinks(nPC));
			if ( rc == SMEM_ERR_RX_FAULT )
			{
				//	パイプの不具合。この場合は、クローズし再オープン
				//	これはOS/2で発生した問題。NTでも発生するかは不明。
				//	発生した場合、CMとのローカル接続をしている場合は、
				//	復旧されない。
				if ( PNLReopenVlinks(pprgGlobal, nPC, PLACE_WCB) == -1 )
					return(-1);						//	終了
				i = 0;
			}
			if ( !rc )
				break;
			Sleep(5);
		}
		if ( rc )		//	通信エラー
		{
			if ( PNLRetryConfirm(pprgGlobal, nPC, rc, PLACE_WCW) == -1 )
				return(-1);
		}
		else
			break;
	}
	return(1);
}
#endif


// MODULE   : PNLGetCWWord()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLSetCWWord(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC)
{
	return( PNLSetCW(pprgGlobal, lAdrs, sizeof(WORD), (void*)&wData, nPC) );
}


// MODULE   : PNLSetCWShort()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLSetCWShort(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, short sData, int nPC)
{
	return( PNLSetCW(pprgGlobal, lAdrs, sizeof(short), (void*)&sData, nPC) );
}


#ifndef	_LINUX
// MODULE   : PNLSetCWLong()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLSetCWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, long lData, int nPC)
{
	return( PNLSetCW(pprgGlobal, lAdrs, sizeof(long), (void*)&lData, nPC) );
}
#endif

#ifndef	_LINUX
// MODULE   : PNLSetCWULong()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLSetCWULong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, unsigned long ulData, int nPC)
{
	return( PNLSetCW(pprgGlobal, lAdrs, sizeof(unsigned long), (void*)&ulData, nPC) );
}
#endif

#ifndef	_LINUX
// MODULE   : PNLSetCWFloat()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLSetCWFloat(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, float fData, int nPC)
{
	return( PNLSetCW(pprgGlobal, lAdrs, sizeof(float), (void*)&fData, nPC) );
}
#endif

#ifndef _LINUX
// MODULE   : PNLSetStringU()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : UNICODE文字列
//			  lLenが0以下のときは、文字列サイズ+1(WORD)書込み
//			  lLenが正のときは、
//				文字列長がlLenより短ければ文字列サイズ+1(WORD)書込み
//				文字列長がlLenより長ければlLen(WORD)書込み
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLSetCWStringU(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, unsigned long ulLen, _TCHAR *pszData, int nPC)
{
	size_t sz;
	
	sz = lstrlen(pszData);
	if ( sz < ulLen || ulLen <= 0 )
		sz = sz + 1;
	if ( ulLen > 0 && sz > ulLen )
		sz = ulLen;
	return( PNLSetCW(pprgGlobal, lAdrs, sz*sizeof(_TCHAR), (void*)pszData, nPC) );
}


// MODULE   : PNLGetStringM()
// ABSTRACT : 共有メモリに値書込み
// FUNCTION : 
// NOTE     : マルチバイト文字列
//			  lLenが0以下のときは、文字列サイズ+1(WORD)書込み
//			  lLenが正のときは、
//				文字列長がlLenより短ければ文字列サイズ+1(byte)書込み
//				文字列長がlLenより長ければlLen(byte)書込み
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLSetCWStringM(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, unsigned long ulLen, char *pszData, int nPC)
{
	size_t sz;
	
	sz = strlen(pszData);
	if ( sz < ulLen || ulLen <= 0 )
		sz = sz + 1;
	if ( ulLen > 0 && sz > ulLen )
		sz = ulLen;
	return( PNLSetCW(pprgGlobal, lAdrs, sz*sizeof(char), (void*)pszData, nPC) );
}
#endif

// MODULE   : PNLReopenVlinks()
// ABSTRACT : VLINKSの再オープン
// FUNCTION : 
// NOTE     : パイプの不具合により再オープンしたが失敗している場合の処理
// NOTE     : 
// RETURN   : 1:成功  
//			  0:失敗
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLReopenVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nPlace)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	ULONG rc;
	int i;

	//	一旦クローズする
	pprgGlobal->incrementvlinksreopencount(nPC);	//	VLINKS再オープン回数
	PNLCloseVlinks(pprgGlobal, nPC);
/* XXX */
	for ( ; ; )
	{
		for ( i = 0 ; i <= (int)pprgGlobal->getretryvsmem() ; i++ )
		{
			rc = PNLOpenVlinks(pprgGlobal, 0, nPC, nPlace);
			if ( rc == NO_ERROR )
				break;
		}
		if ( rc != NO_ERROR )
		{
			if ( PNLRetryConfirm2(pprgGlobal, nPC, rc, nPlace, IDS_VLINKS_ERR2) == -1 )
				return(-1);							//	終了
		}
		else
			break;
	}
	
	return(1);
}


// MODULE   : PNLRetryConfirm()
// ABSTRACT : VLINKSエラーのための終了確認
// FUNCTION : 
// NOTE     : パイプの不具合により再オープンしたが失敗している場合の処理
// NOTE     : 
// RETURN   : 0:続行
// RETURN   : 1:中断(このPCとの通信は行わない－将来対応)
//			 -1:終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLRetryConfirm(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, ULONG rc, int nPlace)
{
	return( PNLRetryConfirm2(pprgGlobal, nPC, rc, nPlace, IDS_VLINKS_ERR) );
}


// MODULE   : PNLRetryConfirm()
// ABSTRACT : VLINKSエラーのための終了確認
// FUNCTION : 
// NOTE     : パイプの不具合により再オープンしたが失敗している場合の処理
// NOTE     : 
// RETURN   : 0:続行
// RETURN   : 1:中断(このPCとの通信は行わない－将来対応)
//			 -1:終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLRetryConfirm2(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, ULONG rc, int nPlace, DWORD dwID)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	_TCHAR szBuf[STRING_MAX+1];
	_TCHAR szMes[STRING_MAX+1];
#ifdef _LINUX
	/* 00/10/26 今回「通信エラー．．．」は表示しない。 */
	switch( dwID ) {
	case IDS_VLINKS_ERR  :
	case IDS_VLINKS_ERR2 :
	case IDS_VLINKS_ERR3 :
		return(0);
	}
#endif /* _LINUX */

	//	通信エラーのため終了確認
	PNLLoadStringGlobal(pprgGlobal, dwID, szBuf);
#ifdef _LINUX
	CHAR sztxtbuf[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, (LPSTR)sztxtbuf, STRING_MAX_CHAR + 2, NULL, NULL);
	_stprintf(szMes, sztxtbuf, nPC, nPlace, rc, pprgGlobal->getvlinksreopencount(nPC));
#else
	_stprintf(szMes, szBuf, nPC, nPlace, rc, pprgGlobal->getvlinksreopencount(nPC));
#endif
	pprgGlobal->setonerror(1);				//	通信エラーメッセージ表示中
	if ( pprgGlobal->getonerrorend() == 1 )		//	通信エラーによる終了中
		return(-1);
	if ( PNLFrameYesNoStr(pprgGlobal, szMes) == 1 )
	{
		//	終了
		//	ここでは、nOnErrorをリセットする必要はない
		pprgGlobal->setonerrorend(1);
		PostMessage(pprgGlobal->getframewindow(), WM_CLOSE, 0, 0L);
		return(-1);
	}
	pprgGlobal->setonerror(0);
	
	return(0);
}


#ifndef _LINUX
// MODULE   : PNLGetAndResetCB()
// ABSTRACT : 共有メモリの値取得と0クリア
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLGetAndResetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	int iRet;
	iRet = PNLGetCB(pprgGlobal, lAdrs, nPC);
	if ( iRet == 1 )
	{
		if ( PNLSetCB(pprgGlobal, lAdrs, 0, nPC) == -1 )
			return(-1);							//	エラーのため終了
	}
	return(iRet);
}
#endif


#ifndef _LINUX
// MODULE   : PNLReverseCB()
// ABSTRACT : 共有メモリの反転
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLReverseCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	int iRet;
	iRet = PNLGetCB(pprgGlobal, lAdrs, nPC);
	if ( iRet == 1 )
		iRet = 0;
	else
		iRet = 1;
	if ( PNLSetCB(pprgGlobal, lAdrs, (WORD)iRet, nPC) == -1 )
		return(-1);							//	エラーのため終了
	return(1);
}
#endif
#ifndef NO_MACROSRC
// MODULE   : PNLGetLocalStaticMem()
// ABSTRACT : ローカルメモリ(B,W,D,F,S)の値を取り出す
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			 -1:失敗したので終了
// CREATE   : 99-09-22    K.Konomi
// UPDATE   : none
int WINAPI PNLGetLocalStaticMem(PPANEL_RUN_GLOBAL pprgGlobal,int nMemNo,long lAdrs,void *p,int nByteLen)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nMemNo >= 0);
	ASSERT(p != NULL);
	ASSERT(nByteLen >= 0);

	int nHead,i;
	BYTE *pMem,*pBit,cc;
	if(pprgGlobal->getlocalmemory() == NULL) return -1; 
	nHead = pprgGlobal->getlocalmemoryhead(nMemNo);
	pMem = pprgGlobal->getlocalmemory() + nHead;
	if(pMem == NULL) return -1;
/* XXX */
	switch(nMemNo){
	case 0:		/* B */
		if(nByteLen == 0) nByteLen = 1;
		if(lAdrs+nByteLen*8 > (long)pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		pBit = (BYTE*)p;
		for(i=0;i<nByteLen;i++){
			cc = pMem[(lAdrs+i)/8];
			pBit[i] = (cc & (1 << ((lAdrs+i)%8) ))? 1:0;
		}
		break;
	case 1:		/* W */
		if(nByteLen == 0) nByteLen = sizeof(short);
		if(lAdrs+nByteLen/sizeof(short) > pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		memcpy(p,&pMem[lAdrs*sizeof(short)],nByteLen);
		break;
	case 2:		/* D */
		if(nByteLen == 0) nByteLen = sizeof(long);
		if(lAdrs+nByteLen/sizeof(long) > pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		memcpy(p,&pMem[lAdrs*sizeof(long)],nByteLen);
		break;
	case 3:		/* F */
		if(nByteLen == 0) nByteLen = sizeof(double);
		if(lAdrs+nByteLen/sizeof(double) > pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		memcpy(p,&pMem[lAdrs*sizeof(double)],nByteLen);
		break;
	case 4:		/* S */
		if(nByteLen == 0) return -1;
		if(lAdrs+nByteLen/STATIC_SSIZE > pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		memcpy(p,&pMem[lAdrs*STATIC_SSIZE],nByteLen);
		break;
	default:
		return -1;
	}
	return 1;
}
#ifndef	_LINUX
// MODULE   : PNLSetLocalStaticMem()
// ABSTRACT : ローカルメモリ(B,W,D,F,S)に値を書込む
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			 -1:失敗したので終了
// CREATE   : 99-09-22    K.Konomi
// UPDATE   : none
int WINAPI PNLSetLocalStaticMem(PPANEL_RUN_GLOBAL pprgGlobal,int nMemNo,long lAdrs,void *p,int nByteLen)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nMemNo >= 0);
	ASSERT(p != NULL);
	ASSERT(nByteLen >= 0);

	int nHead,i;
	BYTE *pMem,*pBit;
	if(pprgGlobal->getlocalmemory() == NULL) return -1;
	nHead = pprgGlobal->getlocalmemoryhead(nMemNo);
	pMem = pprgGlobal->getlocalmemory() + nHead;
	if(pMem == NULL) return -1;
/* XXX */
	switch(nMemNo){
	case 0:		/* B */
		if(nByteLen == 0) nByteLen = 1;
		if(lAdrs+nByteLen*8 > (long)pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		pBit = (BYTE*)p;
		for(i=0;i<nByteLen;i++){
			if(pBit[i])
				pMem[(lAdrs+i)/8] |= (1 << ((lAdrs+i)%8) );
			else
				pMem[(lAdrs+i)/8] &= ~(1 << ((lAdrs+i)%8) );
		}
		break;
	case 1:		/* W */
		if(nByteLen == 0) nByteLen = sizeof(short);
		if(lAdrs+nByteLen/sizeof(short) > pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		memcpy(&pMem[lAdrs*sizeof(short)],p,nByteLen);
		break;
	case 2:		/* D */
		if(nByteLen == 0) nByteLen = sizeof(long);
		if(lAdrs+nByteLen/sizeof(long) > pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		memcpy(&pMem[lAdrs*sizeof(long)],p,nByteLen);
		break;
	case 3:		/* F */
		if(nByteLen == 0) nByteLen = sizeof(double);
		if(lAdrs+nByteLen/sizeof(double) > (long)pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		memcpy(&pMem[lAdrs*sizeof(double)],p,nByteLen);
		break;
	case 4:		/* S */
		if(nByteLen == 0) return -1;
		if(lAdrs+nByteLen/STATIC_SSIZE > (long)pprgGlobal->getprojectdata()->ulMacroDevSize[nMemNo])
			return -1;
		memcpy(&pMem[lAdrs*STATIC_SSIZE],p,nByteLen);
		break;
	default:
		return -1;
	}
	return 1;
}
#endif

#ifndef	_LINUX
// MODULE   : PNLGetAndResetSB()
// ABSTRACT : 共有メモリの値取得と0クリア
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:成功  
//			 -1:失敗したので終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
int WINAPI PNLGetAndResetSB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	int iRet;
	iRet = PNLGetSB(pprgGlobal, lAdrs, nPC);
	if ( iRet == 1 )
	{
		if ( PNLSetSB(pprgGlobal, lAdrs, 0, nPC) == -1 )
			return(-1);							//	エラーのため終了
	}
	return(iRet);
}
#endif
#endif /* NO_MACROSRC */

/**
 * SRAM($L)から値を取得する関数です。\n
 * @param	void *pHandle		I:ハンドル
 * @param	ULONG	ulTop		I:先頭アドレス位置
 * @param	ULONG	ulNum		I:読み出しＣＨ数
 * @param	PSHORT	psValue		O:読み出し結果を保存する領域のポインタ
 *
 * @return	SHORT	読出しバイト数
 * @see 
 * @note 2004.01.29 NSV6ﾃﾞｰﾀﾛｸﾞﾀｽｸ化時新規作成する
*/
SHORT WINAPI PNLGetSRAM_L(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psValue)
{
	return( VLA_EvntRead(SMEM_OM_L,ulTop, ulNum, psValue) );
}


/**
 * SRAM($L)へ値を書き込む関数です。\n
 * @param	void *pHandle		I:ハンドル
 * @param	ULONG	ulTop		I:先頭アドレス位置
 * @param	ULONG	ulNum		I:書込みＣＨ数
 * @param	PSHORT	psValue		I:書込みデータのポインタ
 *
 * @return	SHORT	書込みバイト数
 * @see 
 * @note 2004.01.29 NSV6ﾃﾞｰﾀﾛｸﾞﾀｽｸ化時新規作成する
*/
SHORT WINAPI PNLSetSRAM_L(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psSend)
{
	return( VLA_EvntWrite(SMEM_OM_L,ulTop, ulNum, psSend) );
}


/**
 * SRAM($L)へ値を書き込む関数です。\n
 * @param	void *pHandle		I:ハンドル
 * @param	ULONG		ulType		I  :データ種別\n
 *									(0:ｱﾗｰﾑ、1:操作、2:ﾏｸﾛｴﾗｰ、3:ﾃﾞｰﾀﾛｸﾞ、4:ﾃﾞﾊﾞｲｽﾓﾆﾀ、5:ﾋﾞﾃﾞｵ情報)
 * @param	ULONG		*ulTop		I/O:先頭アドレス（保存時はﾊﾞｲﾄ単位）
 * @param	ULONG		*ulMax		I/O:データサイズ（保存時はﾊﾞｲﾄ単位）
 * @param	ULONG		ulMode		I  :処理モード（0:情報取得、1:情報保存）
 *
 * @return	short	0 - データ種別が無効\n
 *					1 - 保存・取得成功\n
 * @see 
 * @note 2004.01.29 NSV6ﾃﾞｰﾀﾛｸﾞﾀｽｸ化時新規作成する
*/
SHORT WINAPI PNLInfoSRAM_L(void *pHandle,ULONG ulType, ULONG *pulTop, ULONG *pulMax, ULONG ulMode)
{
	return(VLA_EvntLInfo(ulType, pulTop, pulMax, ulMode));
}

////////////////////////////////////////////////////////////////////////////////
/**
 * PNLSetTR()
 * $TRへ値を書き込む関数です。\n
 * @param	void *pHandle		I:ハンドル
 * @param	ULONG	ulTop		I:先頭アドレス位置
 * @param	ULONG	ulNum		I:書込みＣＨ数
 * @param	PSHORT	psValue		I:書込みデータのポインタ
 *
 * @return	SHORT	書込みバイト数
 * @see 
 * @note 2005.03.16 [NSV7]NSJ対応時追加
*/
SHORT WINAPI PNLSetTR(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psSend)
{
	return( VLA_EvntWrite(SMEM_OM_TR, ulTop, ulNum, psSend) );
}

////////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetTR()
 * $TRから値を読み込む関数です。\n
 * @param	void *pHandle		I:ハンドル
 * @param	ULONG	ulTop		I:先頭アドレス位置
 * @param	ULONG	ulNum		I:読込みＣＨ数
 * @param	PSHORT	psValue		I:読込みデータのポインタ
 *
 * @return	SHORT	読込みバイト数
 * @see 
 * @note 2005.03.16 [NSV7]NSJ対応時追加
*/
SHORT WINAPI PNLGetTR(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psValue)
{
	return( VLA_EvntRead(SMEM_OM_TR, ulTop, ulNum, psValue) );
}

