// ============================================================================
// @(h) IPSSUtl.cpp		NS_Ver6.0	( 2003.10.22 T.Shimizu )

// ============================================================================
// @(s) IPSSAPI.cppが大きすぎるのでIPSSXXXの汎用的な関数を記述する
//  

// ============================================================================
/**
 * @file IPSSUtl.cpp
 * IPSSAPI.cppが大きすぎるのでIPSSXXXの汎用的な関数を記述する\n
 *
*/

// ============================================================================

#include "IPSSCommonInclude.h"
#include "CFfuncs.h"
#include "apt2api.h"
#include "RCDLLH.h"
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/mount.h>
#include <dirent.h>
#include "gservice.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif
//=============================================================
// [NSV3 Porting] Check condition for CF and USB memory remain
//=============================================================
#ifdef _LINUX
#include "run_win.h"
#endif/*_LINUX*/
TCHAR szGlobalBuf[256];
extern "C" bool isSdDetected( void );
//====================================================
// [NSV3 Porting] USB hub implementation
//====================================================
#ifdef _LINUX
IPSS_USB_DICT sym_link[10];
char device_list[10][10] = {0};
char flag_CF=0;		//Flag for CFremain
#endif
//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSOffsetRectの説明\n
 *   元の矩形情報をOFFSET側矩形情報の左上座標分ずらす\n
 *   OFFSET側図形がNULLの時はずらさない
 *
 * @param RECT		*rSrc		元の矩形
 * @param RECT		*rDst		オフセット分移動後のの矩形
 * @param RECT		*rOffset	オフセット情報
 * @return	なし
 */
short WINAPI IPSSOffsetRect(RECT *rSrc, RECT *rDst, RECT *rOffset )
{
	rect	rSrcwk,rDstwk,rOffsetwk;

	/* パラメータチェック */
	if( rSrc==NULL || rDst==NULL ){ return 0; }
	
	/* OFFSETが無ければSRCをセット、あればOFFSET分ずらす */
	if( rOffset == NULL ){
		rDst->left   = rSrc->left;
		rDst->top    = rSrc->top;
		rDst->right  = rSrc->right;
		rDst->bottom = rSrc->bottom;
	} else {
		PNLRect2GenRect( rSrc, &rSrcwk );
		PNLRect2GenRect( rOffset, &rOffsetwk );
		PNLOffsetRect( &rSrcwk, &rDstwk, &rOffsetwk );
		PNLGenRect2Rect( &rDstwk, rDst );
	}

	return 0;
}

/**
 * IPSSCFPullOut関数の説明 \n
 * メモリカード取外し処理.$SB監視処理とシステムメニューから呼ばれる \n
 * システムメニューの場合はメッセージボックスを表示する \n
 * @param	void	*pHandle \n
 *						I : 部品ハンドル \n
 * @param	BOOL	bSysMenu \n
 *						I : 0 - $SB監視処理からコール \n
 *							1 - システムメニュー処理からコール \n
 * @return	short	-1 - 引数エラー \n
 *					 1 - 成功 \n
 */
short IPSSCFPullOut( void* pHandle, BOOL bSysMenu )
{
	PPANEL_USER_DLL		pPnlData;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	int					nPC = 0;
	TCHAR				szTit[32];
	TCHAR				szMsg[256];
	long 				lAdrCB = PANEL_SYSMEM_OM_OFFSET;
	WORD				wSB49;		// $SB49の現在値
	WORD				wSB50;		// $SB50の現在値
	error_code			nCFState;	// CF状態
	error_code			nCFRet = -1;		// CF関数の戻り値

	if( pHandle == NULL ){
		return ( -1 );
	}
	pPnlData = ( PPANEL_USER_DLL )pHandle;
	pprgGlobal = pPnlData->getprgGlobal();

	///$SB49,$SB50の値取得
	wSB49 = PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_POWEROFF, nPC );
	wSB50 = PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_PULLSTATE, nPC );
	///ﾒﾓﾘｶｰﾄﾞの状態取得
	nCFState = CF_PullState();

	///ﾒﾓﾘｶｰﾄﾞが差さっている場合
	//==============================================================================================================
	//[NSV3 Porting] To Display "Do Not Remove" (i.e. sdcard is mounted) when memory card is in write protected mode
	//==============================================================================================================
#ifdef _LINUX
#ifdef NB_V1//USB対応：nCFState == 1はCFカードが物理的に書き込み禁止になっているときの条件、USBには不要なため削除
	if( ( nCFState == CF_PULLSTATE_ENABLE ) || ( nCFState == CF_PULLSTATE_DISABLE ) ){
#else
	if( ( nCFState == CF_PULLSTATE_ENABLE ) || ( nCFState == CF_PULLSTATE_DISABLE ) || (nCFState == 1) ){
#endif//NB_V1
#else
	if( ( nCFState == CF_PULLSTATE_ENABLE ) || ( nCFState == CF_PULLSTATE_DISABLE ) ){
#endif
		///ﾒﾓﾘｶｰﾄﾞ電源OFF実施
		if( wSB49 || bSysMenu ){
			nCFRet = CF_PowerOff();
			nCFState = (( ( nCFRet == CF_POWEROFF_SUCCESS ) || ( nCFRet == CF_POWEROFF_ALREADY ) ) ? CF_PullState() : (UINT_MAX-1)CF_PULLSTATE_DISABLE);
			///ﾒﾓﾘｶｰﾄﾞ取外しをOFFにする
			if( wSB49 ){ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_POWEROFF, 0, nPC ); }
		}
		///ﾒﾓﾘｶｰﾄﾞ取外し可能
		if( (( nCFState == CF_PULLSTATE_ENABLE ) ||
			( nCFState == CF_PULLSTATE_NOUSE )  ||
			( nCFState == CF_PULLSTATE_NOCF ))  &&
			( nCFRet   == 0 ) ){		//[NSV3 Porting]: CFcard pull state
			if( !wSB50 ){ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_PULLSTATE, 1, nPC ); }
			if( bSysMenu ){
				LoadString( pprgGlobal->getresourceinstance(), IDS_APPNAME, szTit, sizeof( szTit ) );
				LoadString( pprgGlobal->getresourceinstance(), IDS_CF_PULLSUCCESS, szMsg, sizeof( szMsg ) );
				MessageBox( pPnlData->getwnd(), szMsg, szTit, MB_OK );
			}
		///ﾒﾓﾘｶｰﾄﾞ取外し禁止
		}else{
			if( wSB50 ){ PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_CF_PULLSTATE, 0, nPC ); }
			if( bSysMenu ){
				LoadString( pprgGlobal->getresourceinstance(), IDS_APPNAME, szTit, sizeof( szTit ) );
				LoadString( pprgGlobal->getresourceinstance(), IDS_CF_PULLERROR, szMsg, sizeof( szMsg ) );
				MessageBox( pPnlData->getwnd(), szMsg, szTit, MB_OK );
			}
		}		
	///ﾒﾓﾘｶｰﾄﾞが差さっていない場合,または未使用の状態
	}else{
		if( !wSB50 ){ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_PULLSTATE, 1, nPC ); }	
		///ﾒﾓﾘｶｰﾄﾞ挿入時に残容量をﾁｪｯｸする
		if( nCFState == CF_PULLSTATE_NOUSE ){
//=======================================================
//[NSV3 Porting]: Planio 581,624 Enable flag for CF_PULLSTATE_NOUSE
//=======================================================
#ifdef _LINUX
			flag_CF=1;
#endif
			PNLCheckCFRemain( pprgGlobal );
		}
		///ﾒﾓﾘｶｰﾄﾞが差さっていれば,取外し可能ﾒｯｾｰｼﾞを表示する
		if( ( nCFState == CF_PULLSTATE_NOUSE ) && ( bSysMenu ) ){
			LoadString( pprgGlobal->getresourceinstance(), IDS_APPNAME, szTit, sizeof( szTit ) );
			LoadString( pprgGlobal->getresourceinstance(), IDS_CF_PULLSUCCESS, szMsg, sizeof( szMsg ) );
			MessageBox( pPnlData->getwnd(), szMsg, szTit, MB_OK );
		}
	}

	return ( 1 );
}

/**
 * PNLCheckCFRemain関数の説明 \n
 * メモリカード残容量チェック処理 \n
 * メモリカードの空き容量とSystem.iniのメモリカード残容量警告サイズとを比べ、 \n
 * 空き容量が残容量警告サイズ以下であれば$SB48にONを通知する. \n
 * @param	void* pGlobal \n
 *				I : ラン共通構造体 \n
 * @return	NONE \n
 */
void PNLCheckCFRemain( PPANEL_RUN_GLOBAL pprgGlobal )
{
	long 				lAdrCB = PANEL_SYSMEM_OM_OFFSET;
	int					nPC = 0;
	WORD				wSB48;			// $SB48の現在値
//============================================================
// [NSV3 Porting] <Remaining value of CF card was overflowing>
//============================================================
#ifndef _LINUX
	long 				nRemain;		// ﾒﾓﾘｶｰﾄﾞの空き容量
#else

#ifdef NB_V1//暫定対応:オーバーフロー対策
	unsigned  long long			nRemain;
#else
	unsigned  long 				nRemain;
#endif//NB_V1:暫定対応

#endif/*_LINUX*/
	short				nWarnSize;		// 警告ｻｲｽﾞ
	path_id    			path;			// パスID
#ifndef _LINUX						// NSV3 Porting: Memory card full check 
	gs_diskfree_pb		freestat;		// パラメータブロック
#else
	struct statvfs	freestat;		// パラメータブロック
#endif

	if( pprgGlobal == NULL ){ return; }

	///$SB48の値取得
	wSB48 = PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
	///ﾒﾓﾘｶｰﾄﾞ残容量警告ｻｲｽﾞ
	nWarnSize = pprgGlobal->GetCFRemainSize();
//=================================================================
// [NSV3 Porting] to have time for mount and umount of memory card
//=================================================================
#ifdef _LINUX
	if(flag_CF==1)
	{
	  sleep(1);
	  sync();
	  flag_CF = 0;
	}
#endif
#ifndef _LINUX
	if( _os_open( "/at0", FAM_DIR, &path ) != 0 ){
#else
#ifdef NB_V1//暫定対応:マウントされていることを確認する
	if(access("/at0",F_OK)){
#else
	if(access("/dev/mmcblk0",F_OK)){
#endif//NB_V1:暫定対応
#endif
		if( wSB48 ){ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 0, nPC ); }

	}else{
#ifndef _LINUX
		_os_getstat( path, SS_DISKFREE, &freestat );
		_os_close( path );

		nRemain = freestat.bavail * freestat.bsize;
#else
//=======================================================
// [NSV3 Porting] Getting total used size of memory card
//=======================================================
		statvfs("/at0",&freestat);
		_os_close( path );
#ifdef NB_V1//オーバーフロー対策
		nRemain = (unsigned  long long)freestat.f_bavail * (unsigned  long long)freestat.f_bsize;
#else
		nRemain = freestat.f_bavail * freestat.f_bsize;
#endif//NB_V1
#endif

		if( nRemain > nWarnSize * 1000 ){
			if( wSB48 ){ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 0, nPC ); }
		}else{
			if( !wSB48 ){ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, 1, nPC ); }
		}
	}

}

/**
 * IPSSCheckCFRemain関数の説明 \n
 * メモリカード残容量チェック処理 \n
 * @param	void* pHandle \n
 *				I : 部品ハンドル \n
 * @return	NONE \n
 */
void IPSSCheckCFRemain( void* pHandle )
{
	PNLCheckCFRemain( ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal() );
}

/// 漢字ｷｰﾎﾞｰﾄﾞの表示位置を仮想ｷｰﾎﾞｰﾄﾞの表示位置に合わせる s.okui 2004.04.27 start
/**
 * IPSSSetInputPopupType関数の説明 \n
 * ポップアップウィンドウ表示位置指定処理 \n
 * @param	void	*pHandle \n
 *						I : 部品ハンドル \n
 * @param	WORD	wPos  \n
 *						I : 表示位置 \n
 *							2:画面左上 3:画面左下 4:画面右上 5:画面右下 6:画面中央 7:直接指定 8:部品下 9:部品上\n
 * @param	short	x \n
 *						I : X座標 \n
 * @param	short	y \n
 *						I : Y座標 \n
 * @return	NONE \n
 */
void IPSSSetInputPopupType( void* pHandle, WORD wPos, short x, short y )
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	if( pHandle == NULL ){ return; }
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	
	if( wPos >= 7 && wPos <= 9 ){
		pprgGlobal->setinputpopup( x, y );
	}
	pprgGlobal->setinputpopuptype( wPos );
}
/// 漢字ｷｰﾎﾞｰﾄﾞの表示位置を仮想ｷｰﾎﾞｰﾄﾞの表示位置に合わせる s.okui 2004.04.27 end

/**
 * IPSSSetReadyWriteAddress関数の説明 \n
 * 書き込みデータと受信データを同期させるビットを立てる処理 \n
 * @param	void	*pHandle \n
 *						I : 部品ハンドル \n
 * @param	PNUM_NUM_RUN	pnumInp  \n
 *						I : 送信したデータ（ローカルデバイス登録番号含む） \n
 * @return	int 1:セット完了/-1:無効\n
 * @note 2004.06.01 [NSV6] 数値入力＆表示と文字列入力＆表示部品で書き込み後、前の値を\n
 *       表示させないようために使用する。
 */
int IPSSSetReadyWriteAddress(void *pHandle, PNUM_NUM_RUN pnumInp)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_RUN_WINDOW pprwGlobal;
	PRECV_MON prmVal;
	int nPC=0;
	int nCM=0;
	
	ASSERT(pprwGlobal != NULL);
	pprwGlobal=((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	pprgGlobal = pprwGlobal->getrunglobal();
	if(pprgGlobal->getchildrunwindow(0))
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();

	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ){
		return(-1);							//	接続しない
	}
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ) {
		return(-1);							//	接続していない
	}
	if ( ppvmMsg->wLocal[nPC][nCM] < pnumInp->wLocalNum ) {
		return(-1);							//	範囲外
	}

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL ){
		return(-1);							//	範囲外
	}
	prmVal = &prmVal[pnumInp->wLocalNum];


	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	prmVal->nSetReady = 1;					// 同期ﾌﾗｸﾞON
	if( !prmVal->nXmit ) {					// 書き込み要求してない場合、Txに値ｾｯﾄ(IPSSSetMemData使用した時）
		switch( prmVal->nType ){
		case TYPE_ULONG:
		case TYPE_LONG:
		case TYPE_FLOAT:
			memcpy(&prmVal->dataTx.wData,&pnumInp->data.wData,4);
			break;
		case TYPE_LINT:
		case TYPE_ULINT:
		case TYPE_DOUBLE:
			memcpy(&prmVal->dataTx.wData,&pnumInp->data.wData,8);
			break;
		default:
			memcpy(&prmVal->dataTx.wData,&pnumInp->data.wData,2);
		}
	}
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

	return(1);
}

/**
 * IPSSMsbContinueIDUlong関数の説明 \n
 * 文字列IDを指定してＯＫボタンのみの確認メッセージを表示する \n
 * @param	void	*pHandle \n
 *						I : 部品ハンドル \n
 * @param	ULONG dwMsg \n
 *						I : メッセージID番号 \n
 * @param	ULONG dwPlace \n
 *						I : 呼び出し元番号(PLACE_DISP_ACT=2200) \n
 * @return	NONE \n
 * @note 2004.06.03 [NSV6] 部品でﾒﾓﾘｱﾛｹｰﾄｴﾗｰした場合に使用する
 *       ※この関数は、MSGBOX表示後システムメニュー画面に切り替えるので使用上注意！
 */
void WINAPI IPSSMsbContinueIDUlong( void *pHandle, 	ULONG dwMsg, ULONG dwPlace)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	if(!pHandle) { return; }
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if( pprgGlobal ) {
		PNLFrameContinIDUlong(pprgGlobal, dwMsg, dwPlace);
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
	}
}

/* NSV6 CSV再読み込み対策 2004.06.17 start */
/**
 * IPSSGetPartsInMaster関数の説明 \n
 * シート上の部品であるかを確認する \n
 * @param	void	*pHandle \n
 *						I : 部品ハンドル \n
 * @return	short \n
 *				1 : シート上の部品 \n
 *				0 : ベース画面上の部品 \n
 *				-1: パラメータ異常 \n
 */
short IPSSGetPartsInMaster( void* pHandle )
{
	if( !pHandle ){ return -1; }
#ifdef _LINUX
	return ( ( ( PANEL_USER_DLL* )pHandle )->getpdData()->nMaster );
#else
	return ( ( ( PANEL_USER_DLL* )pHandle )->ppdData->nMaster );
#endif
}
/* NSV6 CSV再読み込み対策 2004.06.17 end */

/**
 * IPSSSetFinsErroMode関数の説明 \n
 * 通信エラー発生メッセージの表示/非表示を設定する \n
 * @param	void	*pHandle \n
 *						I : 部品ハンドル \n
 * @param	int		nMode \n
 *						0 : 表示する \n
 *						1 : 表示しない \n
 * @return	NONE \n
 */
void IPSSSetFinsErrorMode( void* pHandle, int nMode )
{
	PPANEL_RUN_GLOBAL pprgGlobal;

	if( !pHandle ){ return; }
#ifdef _LINUX
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();	
	pprgGlobal->setFinsErrorMode( nMode );
#else /* _LINUX */
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->pprgGlobal;
	pprgGlobal->nFinsErrorMode = nMode;
#endif /* _LINUX */

}

/**
 * IPSSGetFinsErroMode関数の説明 \n
 * 通信エラー発生メッセージの表示/非表示を取得する \n
 * @param	void	*pHandle \n
 *						I : 部品ハンドル \n
 * @return	int \n
 *						0 : 表示する \n
 *						1 : 表示しない \n
 */
int IPSSGetFinsErrorMode( void* pHandle )
{
	PPANEL_RUN_GLOBAL pprgGlobal;

	if( !pHandle ){ return 0; }
#ifdef _LINUX
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();	
	return pprgGlobal->getFinsErrorMode();
#else /* _LINUX */
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->pprgGlobal;
	return pprgGlobal->nFinsErrorMode;
#endif /* _LINUX */

}

/**
 * IPSSGetFinsResponse関数の説明 \n
 * FINSコマンドのレスポンスを設定する \n
 * @param	void	*pHandle \n
 *						I : 部品ハンドル \n
 * @param	int*	mres \n
 *						O : メインレスポンス \n
 * @param	int*	sres \n
 *						O : サブレスポンス \n
 * @return	int \n
 *						0 : 表示する \n
 *						1 : 表示しない \n
 */
void IPSSGetFinsResponse( void* pHandle, int* mres, int* sres )
{
	PPANEL_RUN_GLOBAL pprgGlobal;

	if( !pHandle ){ return; }
#ifdef _LINUX
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	*mres = ( pprgGlobal->getnFinsResponse() >> 8 & 0xFF );
	*sres = ( pprgGlobal->getnFinsResponse() & 0xFF );	
#else /* _LINUX */
	*mres = 0;
	*sres = 0;	
#endif /* _LINUX */

}

/**
 * IPSSGetPrivateProfileStringの説明\n
 * GetPrivateProfileStringのラッパー関数 \n
 * @param const char* section \n
 *			セクション \n
 * @param const char* entry \n
 *			エントリ \n
 * @param const char* def \n
 *			デフォルト \n
 * @param char* buf \n
 *			受け取りバッファ \n
 * @param int len \n
 *			バッファ長 \n
 * @param const char* filename \n
 *			ファイル名 \n
 * @return int \n
 *			結果 \n
 */
int IPSSGetPrivateProfileString( const char* section, const char* entry, const char* def, char* buf, int len, const char* filename )
{
	return PNLGetPrivateProfileString( section, entry, def, buf, len, filename );
}
/**
 * NSAシリーズであるかを確認する \n 
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	BOOL \n
 *				TRUE : NSAである \n
 *				FALSE: NSAでない \n 
 * @note	2006.06.01 新規作成 \n
 */
BOOL IPSSIsNSASeries()
{
#ifdef _LINUX // NS本体は常にNSAと同じ仕様
	return TRUE;
#else // _LINUX
	BOOL				bNSA				= FALSE;
	TCHAR				szMac[_MAX_PATH+1]	= { 0 };
	DWORD				dwRet				= 0;
	ULONG				nOutBufLen			= 0;
	BYTE*				pBuf				= NULL;
	PIP_ADAPTER_INFO	pAdapterInfo		= NULL;

	GetAdaptersInfo( NULL, &nOutBufLen );
	pBuf = ( BYTE* )calloc( nOutBufLen, sizeof( BYTE ) );
	if( !pBuf ){ return bNSA; }

	pAdapterInfo = ( PIP_ADAPTER_INFO )pBuf;
	dwRet = GetAdaptersInfo( pAdapterInfo,&nOutBufLen );
	if( dwRet == ERROR_SUCCESS ){
		while( 1 ){
			_stprintf( szMac, 
					 _T("%02X%02X%02X%02X%02X%02X\n"),
					 pAdapterInfo->Address[0],
					 pAdapterInfo->Address[1],
					 pAdapterInfo->Address[2],
					 pAdapterInfo->Address[3],
					 pAdapterInfo->Address[4],
					 pAdapterInfo->Address[5] );

			if( _tcsicmp( szMac, NSA_MAC_ADDRESS ) == 0 ){
				bNSA = TRUE;
				break;
			}

			pAdapterInfo = pAdapterInfo->Next;
			if( pAdapterInfo == NULL ){
				break;
			}
		}
	}

	free( pBuf );
	pBuf = NULL;
	
	return bNSA;
#endif // _LINUX
}

// 2004-06-21	テストランリソース化
/**
* rc.dllのインスタンスハンドルを返す関数である \n
* @param		void* pHandle \n
*				I:部品ハンドル \n
* @return		HINSTANCE \n
*				rc.dllのインスタンスハンドル \n
* @note			2004-06-21 NSV7 新規作成 \n
*
* @note 2005.03.19 [WinRun] ソース統合 \n
*/
HINSTANCE WINAPI IPSSGetInstanceRC(void *pHandle)
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return PNLGetInstanceRC(pprgGlobal);
}


// 2004-06-21	テストランリソース化
/**
* rc.dllのインスタンスハンドルを返す関数である \n
* @param		void* pprg \n
*				I:ラングローバル構造体へのポインタ \n
* @return		HINSTANCE \n
*				rc.dllのインスタンスハンドル \n
* @note			2004-06-21 NSV7 新規作成 \n
*/
HINSTANCE WINAPI PNLGetInstanceRC(void *pprg)
{
	PPANEL_RUN_GLOBAL pprgGlobal = (PPANEL_RUN_GLOBAL)pprg;
	return pprgGlobal->getresourceinstance();
}


/**
 * 日付フォーマットを返す関数です \n 
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	BOOL \n
 *				TRUE : NSAである \n
 *				FALSE: NSAでない \n 
 * @note	2006.07.12 [NSV670]ﾃｽﾄﾗﾝ流用 \n
 */
int WINAPI IPSSGetDateFormat(void *pHandle, LCID Locale, DWORD dwFlags, CONST SYSTEMTIME *lpDate,  LPCTSTR lpFormat, LPTSTR lpDateStr, int cchDate)
{
	int			i;
	int			j;
	long		len;
	LPCTSTR		lpWk;
#ifdef _UNICODE
	TCHAR		cWk[16];
#else
	TCHAR		cWk[16*2];
#endif
	TCHAR		*cForm;
	
#ifdef _UNICODE
	TCHAR szBuf[100];
#else
	TCHAR szBuf[100 * 2];
#endif

	/********************************/
	/* 初期処理                     */
	/********************************/
	lpWk = (LPTSTR)lpFormat;
	len = (long)_tcslen( lpWk );
	if ( cchDate == 0 ) cchDate = 256;
#ifdef _UNICODE
	cForm = (TCHAR *)malloc( (cchDate+4)*2 );
	memset( cForm, 0x00, cchDate*2 );
#else
	cForm = (TCHAR *)malloc( (cchDate+4) );
	memset( cForm, 0x00, cchDate );
#endif
	
	/********************************/
	/* フォーマットから変換         */
	/********************************/
	for( i=j=0 ; i<len ; i++ ){
		if( *lpWk == 0 ){
			cForm[j] = '\0';
			break;
		}
		switch( *lpWk ){
		case 'y' :								/* 年 */
			if( (*(lpWk+1) == 'y') && (*(lpWk+2) == 'y') && (*(lpWk+3) == 'y') ){
				_stprintf( cWk, ("%04d"), lpDate->wYear );
				lpWk += 3;
			}
			else if( *(lpWk+1) == 'y' ){
				_stprintf( cWk, ("%02d"), lpDate->wYear%100 );
				lpWk += 1;
			}
			else{
				_stprintf( cWk, ("%d"), lpDate->wYear%100 );
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;

		case 'm' :								/* 月 */
			if( *(lpWk+1) == 'm' ){
				_stprintf( cWk, ("%02d"), lpDate->wMonth );
				lpWk += 1;
			}
			else{
				_stprintf( cWk, ("%d"), lpDate->wMonth );
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;

		case 'M' :								/* 月 */
			if( *(lpWk+1) == 'M' && *(lpWk+2) == 'M' && *(lpWk+3) == 'M' ){
				memset(szBuf, 0, 100 * 2);
				LoadString(IPSSGetInstanceRC(pHandle), IDS_MONTHOFYEARENG1 + lpDate->wMonth - 1, szBuf, 100);
				_tcscpy(cWk, szBuf);

				lpWk += 3;
			}
			else if( *(lpWk+1) == 'M' && *(lpWk+2) == 'M' ){
				memset(szBuf, 0, 100 * 2);
				LoadString(IPSSGetInstanceRC(pHandle), IDS_MONTHOFYEARENG1 + lpDate->wMonth - 1, szBuf, 100);
				_tcscpy(cWk, szBuf);

				cWk[3] = '\0';
				lpWk += 2;
			}
			else if( *(lpWk+1) == 'M'){
				_stprintf( cWk, ("%02d"), lpDate->wMonth );
				lpWk += 1;
			}
			else{
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;

		case 'd' :								/* 日 or 曜日 */
			if( *(lpWk+1) == 'd' && *(lpWk+2) == 'd' && *(lpWk+3) == 'd' ){
				memset(szBuf, 0, 100 * 2);
				LoadString(IPSSGetInstanceRC(pHandle), IDS_DAYOFWEEKJPN0 + lpDate->wDayOfWeek, szBuf, 100);
				_tcscpy(cWk, szBuf);
				lpWk += 3;
			}
			else if( *(lpWk+1) == 'd' && *(lpWk+2) == 'd' ){
				memset(szBuf, 0, 100 * 2);
				LoadString(IPSSGetInstanceRC(pHandle), IDS_DAYOFWEEKJPN0 + lpDate->wDayOfWeek, szBuf, 100);
				_tcscpy(cWk, szBuf);
#ifdef _UNICODE
				cWk[1] = '\0';
#else
				cWk[2] = '\0';
#endif
				lpWk += 2;
			}
			else if( *(lpWk+1) == 'd' ){
				_stprintf( cWk, ("%02d"), lpDate->wDay );
				lpWk += 1;
			}
			else{
				_stprintf( cWk, ("%d"), lpDate->wDay );
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;

		case 'D' :								/* 曜日 */

			if(IPSSGetRcLang(pHandle) == 1 && *(lpWk+1) == 'D' && *(lpWk+2) == 'D' && *(lpWk+3) == 'D'){	// 2003-09-02	デバッグで発見した不具合修正
				memset(szBuf, 0, 100 * 2);
				LoadString(IPSSGetInstanceRC(pHandle), IDS_DAYOFWEEKENG0 + lpDate->wDayOfWeek, szBuf, 100);
				_tcscpy(cWk, szBuf);

				lpWk += 3;
			}else 

			if( *(lpWk+1) == 'D' && *(lpWk+2) == 'D' ){
				memset(szBuf, 0, 100 * 2);
				LoadString(IPSSGetInstanceRC(pHandle), IDS_DAYOFWEEKENG0 + lpDate->wDayOfWeek, szBuf, 100);
				_tcscpy(cWk, szBuf);

				cWk[3] = '\0';
				lpWk += 2;
			} else {
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;

		default:
			cForm[j] = *lpWk;
			cForm[j+1] = '\0';
			j++;
			break;
		}
		lpWk++;

		/* バッファ不足エラー */
		if( cchDate < j ){
			free( (void *)cForm );
			return( 0 );
		}
	}

	/* 作成した文字列をコピー */
	_tcscpy( lpDateStr, cForm );
	if(cForm != NULL)
		free(cForm);
	return( j );
}

// 2004-06-21	テストランリソース化
/**
 * 時刻フォーマットを返す関数です \n 
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	BOOL \n
 *				TRUE : NSAである \n
 *				FALSE: NSAでない \n 
 * @note	2006.07.12 [NSV670]ﾃｽﾄﾗﾝ流用 \n
 */
int WINAPI IPSSGetTimeFormat(void *pHandle, LCID Locale, DWORD dwFlags, 
								CONST SYSTEMTIME *lpTime,  LPCTSTR lpFormat, LPTSTR lpTimeStr, int cchTime)
{
	int			i;
	int			j;
	long		len;
	LPCTSTR		lpWk;
#ifdef _UNICODE	
	TCHAR		cWk[16];
#else
	TCHAR		cWk[16*2];
#endif
	TCHAR		*cForm;
	WORD		whour;
	WORD		wFlg = 0;
	
#ifdef _UNICODE
	TCHAR szBuf[100];
#else
	TCHAR szBuf[100 * 2];
#endif

	/********************************/
	/* 初期処理                     */
	/********************************/
	lpWk = (LPTSTR)lpFormat;
	len = (int)_tcslen( lpWk );
	if ( cchTime == 0 ) cchTime = 256;
#ifdef _UNICODE
	cForm = (TCHAR *)malloc( (cchTime+4)*2 );
	memset( cForm, 0x00, cchTime*2 );
#else
	cForm = (TCHAR *)malloc( (cchTime+4) );
	memset( cForm, 0x00, cchTime );
#endif

	/********************************/
	/* 時間から午前中か午後かを判断 */
	/********************************/
	whour = lpTime->wHour;
	if ( whour >= 12 ){
		whour -= 12;
		wFlg   = 1;
	}

	/********************************/
	/* フォーマットから変換         */
	/********************************/
	for( i=j=0 ; i<len ; i++ ){
		if( *lpWk == 0 ){
			cForm[j] = '\0';
			break;
		}
		switch( *lpWk ){
		case 'h' :								/* 時間（12H）*/
			if( *(lpWk+1) == 'h' ){
				_stprintf( cWk, ("%02d"), whour );
				lpWk += 1;
			}
			else{
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;
		case 'H' :								/* 時間（24H）*/
			if( *(lpWk+1) == 'H' ){
				_stprintf( cWk, ("%02d"), lpTime->wHour );
				lpWk += 1;
			}
			else{
				_stprintf( cWk, ("%d"), lpTime->wHour );
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;
		case 'm' :								/* 分 */
			if( *(lpWk+1) == 'm' ){
				_stprintf( cWk, ("%02d"), lpTime->wMinute );
				lpWk += 1;
			}
			else{
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;
		case 's' :								/* 秒 */
			if( *(lpWk+1) == 's' ){
				_stprintf( cWk, ("%02d"), lpTime->wSecond );
				lpWk += 1;
			}
			else{
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			cWk[2]=0;
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;
		case 't' :								/* 午前/午後 */
			if( *(lpWk+1) == 't' ){
				if ( wFlg == 0 ){
					memset(szBuf, 0, 100 * 2);
					LoadString(IPSSGetInstanceRC(pHandle), IDS_AMPM0, szBuf, 100);
					_tcscpy(cWk, szBuf);
				} else {
					memset(szBuf, 0, 100 * 2);
					LoadString(IPSSGetInstanceRC(pHandle), IDS_AMPM1, szBuf, 100);
					_tcscpy(cWk, szBuf);
				}
				lpWk += 1;
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;
		case 'T' :								/* AM/PM */
			if( *(lpWk+1) == 'T' ){
				if ( wFlg == 0 ){
					memset(szBuf, 0, 100 * 2);
					LoadString(IPSSGetInstanceRC(pHandle), IDS_AMPM2, szBuf, 100);
					_tcscpy(cWk, szBuf);
				} else {
					memset(szBuf, 0, 100 * 2);
					LoadString(IPSSGetInstanceRC(pHandle), IDS_AMPM3, szBuf, 100);
					_tcscpy(cWk, szBuf);
				}
				lpWk += 1;
			}
			_tcscat( cForm, cWk );
			j += (int)_tcslen( cWk );
			break;
		default:
			cForm[j] = *lpWk;
			cForm[j+1] = '\0';
			j++;
			break;
		}
		lpWk++;

		/* バッファ不足エラー */
		if( cchTime < j ){
			free( (void *)cForm );
			return( 0 );
		}
	}
	/* 作成した文字列をコピー */
	_tcscpy( lpTimeStr, cForm );
	if(cForm != NULL)
		free(cForm);
	return( j );
}

/**
 * Ver1.1用の日付表示フォーマットを取得する関数である。 \n
 * @param		void *pHandle \n
 *				I:部品ハンドル \n
 * @param		int nNo \n
 *				I:取得するフォーマットの番号 \n
 * @return		TCHAR * \n
 *				該当するフォーマットを返す。
 *
 * @note 2005.03.19 [WinRun] ソース統合 \n
*/
TCHAR * WINAPI IPSSGetDateDispFormat(void *pHandle, int nNo)
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if(IPSSGetRcLang(pHandle) != 1){
		return 0;
	}
	if(nNo > (IDS_V11DATEFORMAT_FORDISP26 - IDS_V11DATEFORMAT_FORDISP0)){
		return NULL;
	}
	memset(szGlobalBuf, 0, sizeof(szGlobalBuf));
	if(LoadString(pprgGlobal->getresourceinstance(), IDS_V11DATEFORMAT_FORDISP0 + nNo, szGlobalBuf, 256) == 0){
		return NULL;
	}
	return szGlobalBuf;
}


/**
 * Ver1.1用の時間表示フォーマットを取得する関数である。 \n
 * @param		void *pHandle \n
 *				I:部品ハンドル \n
 * @param		int nNo \n
 *				I:取得するフォーマットの番号 \n
 * @return		TCHAR * \n
 *				該当するフォーマットを返す。
 *
 * @note 2005.03.19 [WinRun] ソース統合 \n
*/
TCHAR * WINAPI IPSSGetTimeDispFormat(void *pHandle, int nNo)
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if(IPSSGetRcLang(pHandle) != 1){
		return 0;
	}
	if(nNo > (IDS_V11TIMEFORMAT_FORDISP7 - IDS_V11TIMEFORMAT_FORDISP0)){
		return NULL;
	}
	memset(szGlobalBuf, 0, 256 * 2);
	if(LoadString(pprgGlobal->getresourceinstance(), IDS_V11TIMEFORMAT_FORDISP0 + nNo, szGlobalBuf, 256) == 0){
		return NULL;
	}
	return szGlobalBuf;
}



// 2004-06-21	テストランリソース化
/**
* rc.dllに入っている言語番号を取得する関数である \n
* @param		void* pHandle \n
*				I:部品ハンドル \n
* @return		int \n
*				言語番号(0:日本語　1:英語)
* @see			IPSSGetDateFormat()
* @note			2004-06-21 NSV7 新規作成 \n
*
* @note 2005.03.19 [WinRun] ソース統合 \n
*/
int WINAPI IPSSGetRcLang(void *pHandle)
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return PNLGetRcLang(pprgGlobal);
}


// 2004-06-21	テストランリソース化
/**
* rc.dllに入っている言語番号を取得する関数である \n
* @param		void* pprg \n
*				I:ラングローバル構造体へのポインタ \n
* @return		int \n
*				言語番号(0:日本語　1:英語)
* @see			IPSSGetDateFormat()
* @note			2004-06-21 NSV7 新規作成 \n
*/
extern COMMON_DATA *wincmn;
int WINAPI PNLGetRcLang(void *pprg)
{
#ifdef _LINUX
	return wincmn->getnSysLangType();
#else // _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = (PPANEL_RUN_GLOBAL)pprg;
#ifdef _UNICODE
	TCHAR szBuf[256];
#else
	TCHAR szBuf[256 * 2];
#endif
	if(LoadString(pprgGlobal->getresourceinstance(), IDS_RC_LANG, szBuf, 255) == 0){
		return 1;
	}
	return _ttoi(szBuf);
#endif
}

void IPSSSetKeepOnStatus( void* pHandle, short nKeepOn )
{
	PANEL_USER_DLL* pudData = NULL;

	if( !pHandle ){ return; }
	pudData = ( PANEL_USER_DLL* )pHandle;	
	pudData->getprgGlobal()->setkeepon( nKeepOn );
}

short IPSSGetKeepOnStatus( void* pHandle )
{
	PANEL_USER_DLL* pudData = NULL;

	if( !pHandle ){ return 0; }
	pudData = ( PANEL_USER_DLL* )pHandle;	
	return pudData->getprgGlobal()->getkeepon();
}

/**
 * IPSSPlusMinusTouchCountの説明 \n
 * 部品のタッチカウンタを操作する \n
 * @param	void* pHandle \n
 *				I :	部品ハンドル \n
 * @param	short nPlusMinus \n
 *				I : 操作するカウント数\n
 *					(0:ﾀｯﾁｶｳﾝﾄｸﾘｱ&現時点のﾀｯﾁｶｳﾝﾄ保持/\n
 *		 		     -1:保持していたﾀｯﾁｶｳﾝﾄをﾀｯﾁｶﾝﾄにｾｯﾄ)
 * @param	bool bSave \n
 *				I :	カウンタ保持フラグ(0:保持しない/1:保持する.nPlusMinus>=0の場合のみ有効 )
 * @return	short \n
 *				操作後のタッチカウント数 \n
 * @todo 2006.10.16 [NSV700]セーフティ機能対応 新規作成 \n
 * @todo 2007.07.26 [NSV700]元のカウンタ値を覚えておき実施後元に戻す。
 */
short IPSSPlusMinusTouchCount( void* pHandle, short nPlusMinus, bool bSave )
{
	PPANEL_DATA pPartsData = NULL;

	if( !pHandle ){ return 0; }

	pPartsData = ( ( PANEL_USER_DLL* )pHandle )->getpdData();

	/// 2007.07.26 nPlusMinusが-1の場合は、元に戻す
	if( 0 > nPlusMinus ) {
//printf("IPSSPlusMinusTouchCount(-1) cDownUp[%d],cDownUpOrg[%d]\n",pPartsData->cDownUp,pPartsData->cDownUpOrg);
		pPartsData->cDownUp = pPartsData->cDownUpOrg;
		pPartsData->cDownUpOrg = 0;
	} else  {
		/// 現在のカウンタ値を覚えておき、カウンタを指定値に変更する
//printf("IPSSPlusMinusTouchCount(0) cDownUp[%d],cDownUpOrg[%d]\n",pPartsData->cDownUp,pPartsData->cDownUpOrg);
		if( bSave ) {
			pPartsData->cDownUpOrg = pPartsData->cDownUp;
		} else {
			pPartsData->cDownUpOrg = 0;
		}
		pPartsData->cDownUp = nPlusMinus;
	}
	if( pPartsData->cDownUp ){
		pPartsData->nSelected = 1;
	}else{
		pPartsData->nSelected = 0;
	}

	return pPartsData->cDownUp;
}


/**
 * IPSSPostMessageの説明 \n
 * アクティブな画面にメッセージを送信する \n
 * @param	void*	pHandle \n
 *				I : 部品ハンドル \n
 * @param	UINT	Msg \n
 *				I : メッセージ \n
 * @param	WPARAM	wParam \n
 *				I : 付加情報 \n
 * @param	LPARAM lParam \n
 *				O : 結果 \n
 * @return	BOOL \n
 *				TRUE : 成功 \n
 *				FALSE: 失敗 \n
 * @todo 2006.10.16 [NSV670]セーフティ機能対応 新規作成 \n
 */
BOOL IPSSPostMessage( void* pHandle, UINT Msg, WPARAM wParam, LPARAM lParam )
{
	PPANEL_RUN_WINDOW pprwGlobal = NULL;
	HWND hWnd = NULL;

	if( !pHandle ){
		return FALSE;
	}

	pprwGlobal = ( ( PANEL_USER_DLL* )pHandle )->getprwGlobal();
	hWnd = pprwGlobal->getwnd();
	
	return PostMessage( hWnd, Msg, wParam, lParam );
}	

/**
 * IPSSSendMessageの説明 \n
 * アクティブな画面にメッセージを送信する \n
 * @param	void*	pHandle \n
 *				I : 部品ハンドル \n
 * @param	UINT	Msg \n
 *				I : メッセージ \n
 * @param	WPARAM	wParam \n
 *				I : 付加情報 \n
 * @param	LPARAM lParam \n
 *				O : 結果 \n
 * @return	BOOL \n
 *				TRUE : 成功 \n
 *				FALSE: 失敗 \n
* @note		APT10-018対応のため新規作成
 */
BOOL IPSSSendMessage( void* pHandle, UINT Msg, WPARAM wParam, LPARAM lParam )
{
	PPANEL_RUN_WINDOW pprwGlobal = NULL;
	HWND hWnd = NULL;

	if( !pHandle ){
		return FALSE;
	}

	pprwGlobal = ( ( PANEL_USER_DLL* )pHandle )->getprwGlobal();
	hWnd = pprwGlobal->getwnd();
	
	return SendMessage( hWnd, Msg, wParam, lParam );
}	

/**
 * IPSSChkTouchOnPartsSubの説明 \n
 * タッチON中の部品数をカウントする \n
 * @param	void*	pHandle \n
 *				I : 部品ハンドル \n
 * @param	short	nInclude \n
 *				I : 0 - 呼び出し元の部品を対象としない \n
 *					1 - 呼び出し元の部品をを対象とする \n
 * @return	short \n 
 *				タッチON中の部品数 \n
 * @todo 2006.10.16 [NSV670]セーフティ機能対応 新規作成 \n
 */
short IPSSChkTouchOnPartsSub( void *pHandle, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA* pppdPage, short nInclude )
{
	PPANEL_USER_DLL		ppudData		= NULL;
	PPANEL_FRAME_RUN	ppnlFrameRun	= NULL;
	PPANEL_TABLE_RUN	ppnlTableRun	= NULL;  
	short				nCnt			= 0;
	WORD				wPage			= 0;
	int					i				= 0;

	ppudData = ( PPANEL_USER_DLL )pHandle;

	/* 部品無しの場合は抜ける */
	if( !pppdPage ){
		return nCnt;
	}

	/* 部品数分ループ */
	for ( i = 0 ; pppdPage[i]; i++ ){
		switch( pppdPage[i]->wType ){
		case ACT_TABLE:		//  表動画 			
		case ACT_TABLE_USER://  表動画
			ppnlTableRun = pppdPage[i]->pnlContents.ppnlTableRun;			
			nCnt += IPSSChkTouchOnPartsSub( pHandle, pprwGlobal, ppnlTableRun->pppnldataCell, nInclude );			
			break;
		case ACT_FRAME:		//  フレーム動画
		case ACT_FRAME_USER://  フレーム動画
			ppnlFrameRun = pppdPage[i]->pnlContents.ppnlFrameRun;
			//	表示ページ番号
			wPage = PNLGetFramePage(pppdPage[i],pprwGlobal,0);
			if ( wPage >= ppnlFrameRun->wPageMax ){				
				return FALSE;	//	範囲外
			}
			nCnt += IPSSChkTouchOnPartsSub( pHandle, pprwGlobal, ppnlFrameRun->ppppnldataCell[wPage], nInclude );
			break;
		default:
			break;
		}
		/* 選択中フラグがONか確認 */
		if( pppdPage[i]->nSelected ){
			/* 自部品を対象としない場合、カウントしない */
			if( !nInclude && pppdPage[i] == ppudData->getpdData() ){
				;
			}else{
				/// 選択中のみだと、フレーム内の部品操作中フレームが選択中となってしまう。
				if( pppdPage[i]->cDownUp ) {
					nCnt++;
				}
			}
		}
	}

	return nCnt;
}

/**
 * IPSSChkTouchOnPartsの説明 \n
 * タッチON中の部品数をカウントする \n
 * @param	void*	pHandle \n
 *				I : 部品ハンドル \n
 * @param	short	nInclude \n
 *				I : 0 - 呼び出し元の部品を対象としない \n
 *					1 - 呼び出し元の部品をを対象とする \n
 * @return	short \n 
 *				タッチON中の部品数 \n
 * @todo 1. 2006.10.16 [NSV670]セーフティ機能対応 新規作成 \n
 * @todo 2. 2008.07.30 [NSV810]NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
 */
short IPSSChkTouchOnParts( void* pHandle, short nInclude )
{
	PPANEL_USER_DLL		ppudData	= NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;
	PPANEL_RUN_WINDOW	pprwGlobal	= NULL;
	PPANEL_DATA*		pppdPage	= NULL;
	short				nCnt		= 0;
	int					i			= 0;

	/* 引数チェック */
	if( !pHandle ){
		return nCnt;
	}

	ppudData = ( PPANEL_USER_DLL )pHandle;
	pprgGlobal = ( PPANEL_RUN_GLOBAL )ppudData->getprgGlobal();
	
	/// todo 2. [NSV810] NS15の場合、ﾌｧﾝｸｼｮﾝｷｰのON中を含める。
//	if( IPSSIsAnalogTouchPanel() ) {
//		nCnt=pprgGlobal->checkFunctionStatus();
//	}
	
	/* 画面情報を取得 */
	for( i = 0; i < pprgGlobal->getmaxopen(); i++ ){
		/* 画面情報を取得 */
		pprwGlobal = pprgGlobal->getwholechildrunwindow()[i];
		/* タッチON中の部品数カウント */
		if( pprwGlobal ){
			nCnt += IPSSChkTouchOnPartsSub( pHandle, pprwGlobal, pprwGlobal->getpdpage(), nInclude );
		}
	}

	return nCnt;
}

//@Mukaiyama Mod 2007.04.18 >>
/**
 * コンテンツ機能のアラーム情報を取得する \n
 * @param	void* pHandle \n
 *				I : ハンドル \n
 * @param	WORD* pwPage \n
 *				I : 画面番号 \n
 *					NULL指定の場合現在の画面番号で扱う \n
 * @param	WORD* pwAlarmContents \n
 *				O : アラーム関連のコンテンツ番号 \n
 * @return	ADDRESS_NUM* \n
 *				コンテンツ切換アドレス \n
 *				NULLの場合アラーム連動の設定なし \n
 * @todo 1. [2007.03.28]新規作成 \n
 */
BOOL IPSSGetContentsInfo4Alarm( void* pHandle, WORD* pwPage, WORD* pwAlarmContents, PADDRESS_NUM pAddrNum )
{
	PPANEL_USER_DLL		pudData			= NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal		= NULL;
	PPANEL_RUN_WINDOW	pprwGlobal		= NULL;
	PAGE_FILE_HEAD*		ppnlPageHead	= NULL;
	WORD				wPage			= 0;
	int					i				= 0;
	long				lRet			= 0;
	BOOL				bRet			= FALSE;

	pudData = ( PPANEL_USER_DLL )pHandle;
	pprgGlobal = pudData->getprgGlobal();
	pprwGlobal = pudData->getprwGlobal();

	if( pwPage == NULL ){
		wPage = pprwGlobal->getcrntpage();
	}else{
		wPage = *pwPage;
	}
	
	/* 現在開いている画面か確認 */
	for( i = 0; i < pprgGlobal->getmaxopen(); i++ ){
		/* 画面情報を取得 */
		pprwGlobal = pprgGlobal->getwholechildrunwindow()[i];
		if( pprwGlobal ){
//printf("IPSSGetContentsInfo4Alarm pprwGlobal->getcrntpage()=%d,wPage=%d\n",pprwGlobal->getcrntpage(),wPage);
			if( pprwGlobal->getcrntpage() == wPage ){
				if( pprwGlobal->getpfhOptpage() ){
					if( pprwGlobal->getpfhOptpage()->nAlarm ){
						*pAddrNum = pprwGlobal->getpfhOptpage()->addrContents;
						if( pwAlarmContents ){
							*pwAlarmContents = pprwGlobal->getpfhOptpage()->wAlarmContents;
						}
						bRet = TRUE;
					}
				}
				return bRet;
			}
		}
	}
//printf("IPSSGetContentsInfo4Alarm PNLLoadScreenData wPage=%d\n",wPage);

	/* 画面を開いていない場合、画面を開いて確認 */
	lRet = PNLLoadScreenData( pprgGlobal, 
 							  pprgGlobal->getprojectdatapath(),
							  wPage, 
							  &ppnlPageHead,
							  NULL, 0, 1);

//printf("IPSSGetContentsInfo4Alarm PNLLoadScreenData lRet=%d\n",lRet);
	if( ppnlPageHead ){
		if( ppnlPageHead->pOption ){
			if( ppnlPageHead->pOption->nAlarm ){
				*pAddrNum = ppnlPageHead->pOption->addrContents;
				if( pwAlarmContents ){
					*pwAlarmContents = ppnlPageHead->pOption->wAlarmContents;
				}
				bRet = TRUE;
			}
		}
	}

	if( ppnlPageHead ){
		if( ppnlPageHead->pOption ){
			free( ppnlPageHead->pOption );
			ppnlPageHead->pOption = NULL;
		}
		free( ppnlPageHead );
		ppnlPageHead = NULL;
	}
	
//printf("IPSSGetContentsInfo4Alarm bRet=%d\n",bRet);
	return bRet;
}
//@Mukaiyama Mod 2007.04.18 <<

/**
 * IPSSEVENT_COMPULSIVEOFF_MF_subの説明 \n
 * 部品に対して、MF強制OFFイベントを発行する \n
 * @param	void*	pHandle \n
 *				I : 部品ハンドル \n
 * @param	PPANEL_RUN_WINDOW pprwGlobal \n
 *				I : ウィンドウ情報構造体 \n
 * @param	PPANEL_DATA* pppdPage  \n
 *				I : 画面情報の構造体ポインタ \n
 * @return	short \n 
 *				タッチON中の部品数 \n
 * @todo 2006.10.16 [NSV670]セーフティ機能対応 新規作成 \n
 */
short IPSSEventCompulsionRelease_Sub( void *pHandle, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA* pppdPage )
{
	PPANEL_USER_DLL		ppudData		= NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal		= NULL;
	PPANEL_FRAME_RUN	ppnlFrameRun	= NULL;
	PPANEL_TABLE_RUN	ppnlTableRun	= NULL;  
	PPANEL_DATA 		ppdData			= NULL;
	short				nCnt			= 0;
	WORD				wPage			= 0;
	int					i				= 0;
	long 				lResult			= 0;
	short				index			= 0;

	ppudData = ( PPANEL_USER_DLL )pHandle;
	pprgGlobal = ( PPANEL_RUN_GLOBAL )ppudData->getprgGlobal();

	/* 部品無しの場合は抜ける */
	if( !pppdPage ){
		return 0;
	}

	/* 部品数分ループ */
	for ( i = 0 ; pppdPage[i]; i++ ){
		switch( pppdPage[i]->wType ){
		case ACT_TABLE:		//  表動画 			
		case ACT_TABLE_USER://  表動画
			ppnlTableRun = pppdPage[i]->pnlContents.ppnlTableRun;			
			nCnt += IPSSEventCompulsionRelease_Sub( pHandle, pprwGlobal, ppnlTableRun->pppnldataCell);			
			break;
		case ACT_FRAME:		//  フレーム動画
		case ACT_FRAME_USER://  フレーム動画
			ppnlFrameRun = pppdPage[i]->pnlContents.ppnlFrameRun;
			//	表示ページ番号
			wPage = PNLGetFramePage(pppdPage[i],pprwGlobal,0);
			if ( wPage >= ppnlFrameRun->wPageMax ){				
				return FALSE;	//	範囲外
			}
			nCnt += IPSSEventCompulsionRelease_Sub( pHandle, pprwGlobal, ppnlFrameRun->ppppnldataCell[wPage] );
			break;
		case ACT_RECT:		// 矩形
		case ACT_OVAL:		// 円
		case ACT_LINE:		// 直線
		case ACT_POLY:		// 多角形
		case ACT_PIE:		// 扇形
		case ACT_ARC:		// 円弧
		case ACT_LINES:		// 連続直線
		case ACT_ALLOW:		// NSV62:矢印図形
			break;
		case ACT_GROUP:		// Group
			break;
		default:
			ppdData = pppdPage[i];
			ppudData->setpdData( ppdData );
			index = (short)ppdData->ulSizeOfData;	/* ここにDLL index no.がセットされている  */							
			if( pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnEvent != NULL ){
				lResult = 0;
				pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnEvent( ppudData, IPPI_EVENT_COMPULSION_RELEASE, NULL, &lResult);
				if( lResult == 0 ){
					TRACE0(("Parts(%d) pressed\n", ppdData->wID));
					nCnt++;
				}
			}
			break;
		}
	}

	return nCnt;
}

/**
 * IPSSEVENT_COMPULSIVEOFF_MFの説明 \n
 * MBLのイベント処理を強制クリアする \n
 * @param	void*	pHandle \n
 *				I : 部品ハンドル \n
 * @todo 1. 2007.06.26 [NSV700]マルチファンクション機能対応 新規作成 \n
 */
int IPSSEventCompulsionRelease(void* pHandle )
{
	PPANEL_USER_DLL		ppudData	= NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;
	PPANEL_RUN_WINDOW	pprwGlobal	= NULL;
	PPANEL_DATA*		pppdPage	= NULL;
	short				nCnt		= 0;
	int					i			= 0;

	/* 引数チェック */
	if( !pHandle ){
		return nCnt;
	}

	ppudData = ( PPANEL_USER_DLL )pHandle;
	pprgGlobal = ( PPANEL_RUN_GLOBAL )ppudData->getprgGlobal();
	
	/* 画面情報を取得 */
	for( i = 0; i < pprgGlobal->getmaxopen(); i++ ){
		/* 画面情報を取得 */
		pprwGlobal = pprgGlobal->getwholechildrunwindow()[i];
		/* タッチON中の部品数カウント */
		if( pprwGlobal ){
			nCnt += IPSSEventCompulsionRelease_Sub( pHandle, pprwGlobal, pprwGlobal->getpdpage() );
		}
	}

	return nCnt;
}

/**
 * IPSSIsQVGAの説明 \n
 * 解像度がQVGAかどうかﾁｪｯｸする \n
 * @param	なし \n
 * @return	BOOL \n
 *				TRUE	:解像度がQVGA \n
 *				FALSE	:解像度がQVGA以外 \n
 */
BOOL IPSSIsQVGA()
{
	BOOL	bReturn = FALSE;
	char	cResolution = 0;	//解像度(QVGAとそれ以外の識別用)
	//解像度情報取得
	cResolution = getResolution();
	if (cResolution == 'Q') {		//QVGAの場合
		bReturn = TRUE;
	}
	return(bReturn);
}

/**
 * IPSSRect2GenRectの説明 \n
 * Genifa用矩形構造体をWindows用矩形構造体に変換する \n
 * @param RECT*	r2 \n
 *			I : Windows用矩形構造体 \n  
 * @param rect*	r1 \n
 *			O : Genifa用矩形構造体 \n
 * @return NONE \n
 * @todo 1. 2009/11/06 重なり描画１ドット問題対策用に追加
 */
void IPSSRect2GenRect( RECT *r2, rect *r1 )
{
	PNLRect2GenRect( r2, r1 );
}

//===============================================================
//[NSV3 Porting]:: USB Support
//===============================================================
//NSv3 porting:  to support USB detection and removal
#ifdef _LINUX
short IPSSUSBPullOut( void* pHandle, BOOL bSysMenu )
{
	
	char linkPath[5]={0};
	short count = 0;
	static short usb_count;
	struct dirent *mount_dir;
	DIR *path;
	PPANEL_USER_DLL		pPnlData;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	int					nPC = 0,i=0,ret=0;
	TCHAR				szTit[32]={0};
	TCHAR				szMsg[256]={0};
	long 				lAdrCB = PANEL_SYSMEM_OM_OFFSET;
	short				wSB59;
	short				wSB60;
	static int			link=0;

	if( pHandle == NULL ){
		return ( -1 );
	}
	pPnlData = ( PPANEL_USER_DLL )pHandle;
	pprgGlobal = pPnlData->getprgGlobal();

	wSB59 = PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_POWEROFF, nPC );
	wSB60 = PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_PULLSTATE, nPC );

	path = opendir("/run/media");
	if(path == NULL){
		if( wSB59 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_POWEROFF, 0, nPC );
		if( !wSB60 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_PULLSTATE, 1, nPC );
		return -1;
	}
	while((mount_dir = readdir(path)) != NULL){
		if(strcmp(".",mount_dir->d_name) != 0 && strcmp("..",mount_dir->d_name) != 0 && strstr(mount_dir->d_name,"mmcblk")==0)
		{
			// [NSV3 Porting] USB Hub : count the number of connected USB devices
			count ++;
		}
	}
	closedir(path);
//[NSV3 Porting] May have to remove if not reqd
#if 0	
	if(usb_count != 0 && count == 0)
	{
		for(i=0;i<usb_count;i++)
			{
				sprintf(linkPath,"/uat%d",i);
				unlink(linkPath);
			}
	}
#endif
	//===============================================================
	//[NSV3 Porting]:: USB device count
	//===============================================================
	if(usb_count < count)			//[NSV3 Porting] if new device connected
		link_device(count);
	if(usb_count > count)			//[NSV3 Porting] a device is removed
		remove_device(usb_count);
	usb_count = count;
	if(access("/uat0",F_OK))
	{
//		unlink("/uat0");
		if( wSB59 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_POWEROFF, 0, nPC );
		if( !wSB60 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_PULLSTATE, 1, nPC );
	}

	else
	{
		if( wSB59 || bSysMenu){
			
			if(umount(sym_link[0].device) == 0)
			{
				if(remove(sym_link[0].device) == -1)
				{
					printf("cannot remove file====================\n");
				}
				if(umount("/uat0") == -1)
					printf("cannot unmount /uat0====================\n");
				if(remove("/uat0") == -1)
				{
					printf("cannot remove file====================\n");
				}
				if( !wSB59 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_POWEROFF, 1, nPC );
				if( !wSB60 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_PULLSTATE, 1, nPC );
				short TR53 = 0;							//change 414
				VLA_EvntRead( 5, 53, 1, &TR53 );
				if(TR53!=0 && bSysMenu){

				LoadString( pprgGlobal->getresourceinstance(), IDS_APPNAME, szTit, sizeof( szTit ) );
				LoadString( pprgGlobal->getresourceinstance(), IDS_USB_PULLSUCCESS, szMsg, sizeof( szMsg ) ); //"You may safely remove USB."
				MessageBox( pPnlData->getwnd(), szMsg, szTit, MB_OK );
				}
			}

				else{
					if( wSB59 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_POWEROFF, 0, nPC );
					if( wSB60 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_PULLSTATE, 0, nPC );
					short TR53 = 0;							// change 414
					VLA_EvntRead( 5, 53, 1, &TR53 );
					if(TR53!=0 && bSysMenu){

					LoadString( pprgGlobal->getresourceinstance(), IDS_APPNAME, szTit, sizeof( szTit ) );
					LoadString( pprgGlobal->getresourceinstance(), IDS_USB_PULLERROR, szMsg, sizeof( szMsg ) ); //"Failed to stop USB.It is not ready to remove."
					MessageBox( pPnlData->getwnd(), szMsg, szTit, MB_OK );
				}
			}
		}
		else
		{
			if( wSB59 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_POWEROFF, 0, nPC );
			if( wSB60 ) PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_PULLSTATE, 0, nPC );
		}
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}
#endif
// [NSV3 Porting]: USB hub
/****************************************************/
/* link_device(int)				  		    	*/
/* function makes links of newly added USB devices to NS	*/
/* @Parameters 								 */
/* count	count of connected devices
/* @return NULL									*/
/* @note Date(2019.08.26) [NSV3]					*/
/****************************************************/
#ifdef _LINUX
void link_device(int count)
{
	char device[20]= {0};
	char linkPath[5]={0};
	struct dirent *mount_dir;
	DIR *path;
	int i;
	bool flag;
	path = opendir("/run/media");
	if(path == NULL)
		return;

	while((mount_dir = readdir(path)) != NULL){
		if(strcmp(".",mount_dir->d_name) != 0 && strcmp("..",mount_dir->d_name) != 0 && strstr(mount_dir->d_name,"mmcblk")==0)
		{
			sprintf(device,"%s",mount_dir->d_name);
			flag =1;
			//====================================================
			// [NSV3 Porting] find the newly connected device in the device list
			//====================================================
			for(i=0;i<count;i++)
			{
				if(strcmp(device,(const char *)device_list[i]) == 0)
				{
					flag =0;
					break;
				}
			}
			if(flag)
			{
				for(i=0;;i++)
				{
					//====================================================
					// [NSV3 Porting] add device to the list and make it's link
					//====================================================
					if(device_list[i][0] == '\0')
					{
						strcpy(device_list[i],device);
						sprintf(sym_link[i].device,"/run/media/%s",device_list[i]);
						sprintf(linkPath,"/uat%d",i);
						mkdir (linkPath,0770);
						mount((const char *)sym_link[i].device,(const char*)linkPath,"",MS_BIND,"");
//						symlink(sym_link[i].device,linkPath);
						sym_link[i].key =1;
						break;
					}
				}
				break;
			}
		}
	}
	closedir(path);
}
void remove_device(int count)
{
	char device[20]= {0};
	char linkPath[5]={0};
	int i;

	for(i=0;i<count;i++)
	{
		sprintf(linkPath,"/uat%d",i);
		//====================================================
		// [NSV3 Porting] remove link if it is a dangling link
		//====================================================
		if(sym_link[i].key && (access(linkPath,F_OK))){

			//remove(linkPath);
			sym_link[i].key=0;
			strcpy(device,sym_link[i].device+11);
			for(int j=0;j<count;j++)
			{
				if(strcmp(device,(const char *)device_list[j]) == 0)
				{
					device_list[j][0] = '\0';
					break;
				}
			}
		}else if(sym_link[i].key == 0 && (access(linkPath,F_OK))){
			//====================================================
			// [NSV3 Porting] increase number of elements to be traversed in device_list
			// if any unconnected device is encountered in between
			//====================================================
			count++;
		}

	}

}
#endif
#ifdef _LINUX
/****************************************************/
/* IPSSMouseDetection()				  		    	*/
/* function checks USB mouse is connected or not	*/
/* depending on mouse connection status the mouse   */
/* cursor pointer is defined 						*/
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
void IPSSMouseDetection()
{
	if(access("/dev/input/by-id",F_OK)==0 &&
	   access("/dev/input/mouse1",F_OK)==0 &&
	   access("/dev/input/mouse0",F_OK)==0)
	{
		DefineCursor(true);
	}
	else
	{
		DefineCursor(false);
	}
}
/****************************************************/
/* IPSSIsKeyboard()				  		    	*/
/* function checks keyboard is connected or not	*/
/* depending on keyboard connection load keymap  */
/* @Parameters NULL								 */
/* @return NULL									*/
/* @note Date(2019.07.29) [NSV3]					*/
/****************************************************/
void IPSSIsKeyboard()
{
	struct dirent *mount_dir;
	DIR *path;
	bool detectKbd = false;
	if(access("/dev/input/by-id",F_OK)==0)
	{
		path = opendir("/dev/input/by-id");
		if(path == NULL)
			return -1;

		while((mount_dir = readdir(path)) != NULL){
			if(strstr(mount_dir->d_name,"kbd")){
				detectKbd = true;
				break;
			}
		}
		closedir(path);
	}

	setKeymap(detectKbd);
}
/****************************************************/
/* setKeymap(bool)				  		    	*/
/* function loads japanese keymap if system language is japanese	*/
/* @Parameters 								 */
/* isKeyboard	is keyboard connected
/* @return NULL									*/
/* @note Date(2019.07.29) [NSV3]					*/
/****************************************************/
void setKeymap(bool detectKbd)
{
	static bool count = 1;							// variable to ensure keymap loading is only once after keybaord has been detected
	// load japanese keymap only once if keyboard has been connected and system language is japanese
	if(detectKbd && count &&(wincmn->getnSysLangType() == LANG_JPN))
	{
			system("setxkbmap -rules /usr/local/XSGX/share/X11/xkb/rules/evdev -model jp106 -layout jp");
		count = 0;
	}
	else if(!detectKbd)
		count =1;
}
#endif /*_LINUX*/

#ifdef _LINUX
/**************************************************************/
/* PNLCheckUSBRemain					  		    	      */
/* USB memory check					   						  */
/* @Parameters Function parameters description				  */
/*	pprgGlobal:	Pointer to object for _PANEL_RUN_GLOBAL class */
/* @return : no return value								  */
/* @note Date(2019.08.10) [NSV3]							  */
/**************************************************************/
void PNLCheckUSBRemain( PPANEL_RUN_GLOBAL pprgGlobal )
{
	long 				lAdrCB = PANEL_SYSMEM_OM_OFFSET;
	int					nPC = 0;
	WORD				wSB61;				// $SB61の現在値
	long long				nRemain;		// ﾒﾓﾘｶｰﾄﾞの空き容量
	short				nWarnSize;			// 警告ｻｲｽﾞ
	path_id    			path;				// パスID
	struct statvfs	freestat;				// パラメータブロック

	if( pprgGlobal == NULL ){ return; }

	///$SB61の値取得
	wSB61 = PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
	///ﾒﾓﾘｶｰﾄﾞ残容量警告ｻｲｽﾞ
	nWarnSize = pprgGlobal->GetCFRemainSize();
		if(access("/dev/sda",F_OK)){
		if( wSB61 ){ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, 0, nPC ); }
	}else{
		statvfs("/uat0",&freestat);
		_os_close( path );
		//TODO(NB_V1):Systmi.iniファイルのCFRemainSizeの単位はKBになったので修正が必要
		nRemain = (freestat.f_bavail * freestat.f_frsize)/1024;
		if( nRemain > nWarnSize * 1000 ){
			if( wSB61 ){ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, 0, nPC ); }
		}else{
			if( !wSB61 ){ PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, 1, nPC ); }
		}
	}
}
#endif/*_LINUX*/
