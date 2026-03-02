/**
	@file	IPSSGetParamUtil.cpp
	@brief	PANEL_RUN_GLOBALなどのパラメータを取得する場合のAPI群
	@note	2008.05.07 M.Sato ファイルを分割
*/

#include "IPSSCommonInclude.h"
#include "Apt_CommRun.h"
#include "ProtUserFuncRun.h"
#include "TagCheck.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
extern int PNLLDGetSystemMemoryAddress(void *pHandle, PADDRESS_NUM pLocAddNumSB, ULONG *ulSbExgFlag, PADDRESS_NUM pLoAddNumSW, ULONG *ulSwExgFlag, PADDRESS_NUM pLocAddNumSE );


// 機能		:	プロジェクトパスの取り出し
//
// 返り値	:	プロジェクトパスの文字列
//				
// 機能説明	:	現在選択しているプロジェクトのパスを取得します。
//
TCHAR* WINAPI IPSSGetProjectPath( 
							void *pHandle ) // 部品ハンドル
{
/* XXX */
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	
	return pprgGlobal->getprojectdatapath();
}

// 機能		:	Test modeかどうかチェック
//
// 返り値	:	0:通常RUN mode 1:Test mode
//				
// 機能説明	:	現在動作しているモード取得します。
//
int WINAPI IPSSIsTestMode( 
							void *pHandle ) // 部品ハンドル
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	
	return pprgGlobal->gettestmode();
}

#ifndef _LINUX
/**
* IPSSGetConnectParam \n
* PLC実機接続時にCX-Serverに渡すパラメータを取得する \n
* @param	void*	pHandle \n
*				I : IPPIハンドル \n
* @return	TCHAR* \n
*				パラメータのポインタ \n
* @note	[NSV650] 2006.02.21 新規作成 \n
*/
TCHAR* WINAPI IPSSGetConnectParam( void* pHandle )
{
	PPANEL_USER_DLL pudData = ( PPANEL_USER_DLL )pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	return PNLGetConnectParam( pprgGlobal );
}
#endif

void WINAPI IPSSGetSystemAddress( void *pHandle, LONG *lCB, LONG *lCW )
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

	ASSERT(lCW != NULL);
	ASSERT(lCB != NULL);

#ifdef _LINUX
	/* ＯＭＲＯＮでは、$SB,$SWを使用OFFSET=0から */
	*lCB = 0L;
	*lCW = 0L;
#else /* _OS9000 */
	memmove( lCB,&pprgGlobal->getprojectdata()->pnlSystem.lCB,sizeof(LONG));
	memmove( lCW,&pprgGlobal->getprojectdata()->pnlSystem.lCW,sizeof(LONG));
#endif /* _OS9000 */
}


// 機能		:	Window Handleをリターン
//
// 返り値	:	Window Handle
//
// 機能説明	:	Window Handleをリターン
//
HWND WINAPI IPSSGetHwnd(void *pHandle)
{
	ASSERT(pHandle != NULL);

/* XXX */
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	return pudData->getwnd();
}


int WINAPI IPSSGetGenifaHandle(
						void *pHandle, // 部品ハンドル
						AGSWINDOW_SYS **agsGS ) // 描画ハンドル
{
	ASSERT((pHandle != NULL) && (((PANEL_USER_DLL*)pHandle)->getprwGlobal() != NULL));
	ASSERT(agsGS != NULL);

	PNLGetAgs(((PANEL_USER_DLL*)pHandle)->getprwGlobal()); 
	*agsGS = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getgsGlobal();
/* XXX */
	if( agsGS == NULL )
		return 0;
	return 1;
}


HWND WINAPI IPSSGetWindowsHandle( void *pHandle ) // 部品ハンドル
{
	ASSERT( (pHandle != NULL) 
		&& (((PANEL_USER_DLL*)pHandle)->getprgGlobal() != NULL)
		&& (((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getrunwindow() != NULL));

	return ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->getrunwindow()->getwnd();
}

// 2000.2.17
// 自分のﾍﾟｰｼﾞ番号を返す
int WINAPI IPSSGetMyPageNo(
	void* pHandle)		//(i)部品ハンドル
{
	ASSERT(pHandle != NULL);

	if( ((PANEL_USER_DLL*)pHandle)->getprwGlobal() == NULL)
		return -1;
	return ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getcrntpage();
}

int WINAPI IPSSCheckForceRefresh(
			void* pHandle )
{
/* XXX */
	int nType = ((PANEL_USER_DLL*)pHandle)->getdrawType();
	return nType;
}

////////////////////////////////////////
/**
* 画面の背景色を取得する関数 \n
* @param		void* pHandle \n
*				I:部品ハンドル \n
* @return		int \n
*				画面の背景色番号\n
*/
int WINAPI IPSSGetScreenBackColor(void *pHandle)
{
	return ( ( PPANEL_USER_DLL )pHandle )->getprwGlobal()->getpfgpage( )->wBackCol;
}

///////////////////////////////////////////////
/**
* システムメモリSBの共有メモリアドレスを取得する
*
* @param		void* pHandle <BR>
*				I:部品ハンドル <BR>
*
* @return		long	共有メモリ先頭アドレス番号
*/
long WINAPI IPSSGetSystemSBAddr( void *pHandle )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )( pHandle ) )->getprgGlobal();
	if( !pprgGlobal ){
		return 0;
	}
	return pprgGlobal->getprojectdata()->pnlSystem.lCB;
}

///////////////////////////////////////////////
/**
* システムメモリSWの共有メモリアドレスを取得する
*
* @param		void* pHandle <BR>
*				I:部品ハンドル <BR>
*
* @return		long	共有メモリ先頭アドレス番号
*/
long WINAPI IPSSGetSystemSWAddr( void *pHandle )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )( pHandle ) )->getprgGlobal();
	if( !pprgGlobal ){
		return 0;
	}
	return pprgGlobal->getprojectdata()->pnlSystem.lCW;
}

///////////////////////////////////////////////
/**
 表示している画面のページ番号を取得する。
 起動時には読み込まれていないため、指定のページを読み込む

 @param		void* const pHandle <BR>
				I:部品ハンドル <BR>

 @return	WORD ページ番号
 
*/
WORD WINAPI IPSSGetWindowPage( void* const pHandle )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )( pHandle ) )->getprgGlobal();
	
	if( pprgGlobal ){
		PPANEL_RUN_WINDOW pprwGlobal = pprgGlobal->getchildrunwindow( 0 );
		if( pprwGlobal ){
			return pprwGlobal->getcrntpage();
		}else{
			// 起動時の画面番号を取得する
			PANEL_SYSTEM* pnlSystem = &pprgGlobal->getprojectdata()->pnlSystem;
			if( pnlSystem ){
				WORD nPageNo = PNLLoadUserPage( pHandle, pnlSystem->wStartScreen );
				if( TGCHK_NOT_NECESSARY != PNLCheckTagList() ){
					return SYS_MENU_EIP_TAG_CHECK;
				}else{
					BOOL bDispFlag = FALSE;
					ADDRESS_NUM addrDefaultSB = {0};
					ADDRESS_NUM addrDefaultSW = {0};
					ADDRESS_NUM addrDefaultSE = {0};
					ULONG		ulSbExgFlag = 0, ulSwExgFlag[2] = {0};
					PNLLDGetSystemMemoryAddress( pHandle, &addrDefaultSB, &ulSbExgFlag, &addrDefaultSW, ulSwExgFlag, &addrDefaultSE );
					for( int i = 0; i < PANEL_SYSCW_OM_AREA; i++ ){
						if( !( ulSwExgFlag[i/32] & ( 1 << i ) ) ){
							// NOP
						}else{
							if( i == 0 ){
								bDispFlag = TRUE;
							}
						}
					}
					if( ( pprgGlobal->getsbswinit() == 1 ) && bDispFlag ){
						nPageNo = IDOL_PANEL_NO;	///Connecting
					}
					
					return nPageNo;
				}
			}
		}
	}
	return -1;
}

///////////////////////////////////////////////
/**
パスワードテンキー表示後のフラグを設定する。

 @param		void* const pHandle <BR>
				I:部品ハンドル <BR>
 @param		BOOL  Settimeflag  <BR>
				I:セットするフラグ <BR>

 @note		2011.01.08 [APT10-015] 新規作成
*/
void IPSSSetTimeflag( void *pHandle,BOOL Settimeflag){
	
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	pprgGlobal->setTimeFlag(Settimeflag);
	
}

//////////////////////////////////////////////////////////////////////////
/**
 トラブルシュータの接続ホストのホスト番号をPANEL_RUN_GLOBALにセットする

 @param		pHandle <BR>
			I:部品ハンドル <BR>
 @param		HostNo <BR>
			I:トラブルシュータと接続するホスト番号 <BR>

 @return	void 
 
*/
void WINAPI IPSSSetConnectTSHostNo( void *pHandle, WORD HostNo )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )( pHandle ) )->getprgGlobal();
	if( !pprgGlobal ){
		return;
	}
	pprgGlobal->setTSConnectHostNo( HostNo );
}
