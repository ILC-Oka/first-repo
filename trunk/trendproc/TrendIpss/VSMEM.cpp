// ============================================================================
// @(h) VSMEM.cpp  	2004.01.26 S.Nakata

//	
// @(s) データログタスク専用 共有メモリアクセス関数群
//	

// 修正履歴: 2004/01/26 新規


/*
#include "nsbs.h"

// FinsGW用のdefine宣言 >>	 
#define	FGW_H
#define MAX_PATH C_MAX_PATH
#define BOOL C_BOOL
#define BOOLEAN C_BOOLEAN
#include <FinsGW.h>
#include <FgwMsgLog.h>
#undef MAX_PATH

#include <FgwError.h>
#include <FinsResp.h>
#undef BOOLEAN
#undef BOOL
#undef CONST CHAR
#undef _T
// FinsGW用のdefine宣言 <<

#include <windows.h>
#include <tchar.h>
#include <string.h>
#include <dlogrun.h>
#include <PnlTrend.h>
#include <PnlAlarm.h>
#include "host.h"
#include "MultiVendor.h"
#include <PnlShare.h>
*/
#include "TrendCommonInclude.h"
#include "finsgateway_dummy.h"
#define UNIT_ADDR_SPU	52				/*  FGWに接続するﾕﾆｯﾄ号機ｱﾄﾞﾚｽﾏｸﾛ用 */
#define UNIT_NAME_SPU 	"HMI_RUN2"		/*  FGWに接続するﾕﾆｯﾄ名称ﾏｸﾛ用 		*/

extern HANDLE hfCom ;			/// 通信ポートのファイルハンドル(起動時に呼び出されるFins_new関数からの戻り値がｾｯﾄされる)

/**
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
 * @note  2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 * todo 1. 2005.03.08 NSV7:ﾏﾙﾁﾍﾞﾝﾀﾞ対応(ﾃﾞﾊﾞｲｽ変換用ﾃﾞｺｰﾄﾞ定義の取り出し)
*/
ULONG WINAPI PNLOpenVlinks(PPANEL_RUN_GLOBAL pprgGlobal, 
										int nMode, int nPC, int nPlace)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	/// FinsGatewayのオープン SPU対応
	Fins_requestVersion( 1, 0 );

	/// SPU対応 一括読出し用にFinsNewしておく
//	hfCom = Fins_new( UNIT_ADDR_SPU, UNIT_NAME_SPU );
	hfCom = Fins_newReservedUnit( UNIT_NAME_SPU );

	pprgGlobal->sethMem( PT_MEM_L,  PTMemOpen("$L") );
	pprgGlobal->sethMem( PT_MEM_TR,  PTMemOpen("$TR") );

	/// todo 1. [NSV7]ﾃﾞｺｰﾄﾞ定義情報取得
	PNLAllocPlcAreaList (pprgGlobal);
	if ( pprgGlobal->gethMem(PT_MEM_L) != (HANDLE)NULL &&
		 pprgGlobal->gethMem(PT_MEM_TR) != (HANDLE)NULL ) {
		return(0);
	} else {
		return(-1);
	}
}



/**
 * VLINKSのクローズ処理を行う関数です。\n
 * イベントメモリのCLOSEを行う
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PANEL用GLOBAL構造体のポインタ
 * @param int nPC \n
 *         I: PC番号(=0固定)
 * @return none
 * @see 
 * @note  2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
*/
void WINAPI PNLCloseVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(nPC >= 0);

	if ( pprgGlobal->gethMem(PT_MEM_L) != (HANDLE)NULL ) {
		PTMemClose(pprgGlobal->gethMem(PT_MEM_L));
	}
	if ( pprgGlobal->gethMem(PT_MEM_TR) != (HANDLE)NULL ) {
		PTMemClose(pprgGlobal->gethMem(PT_MEM_TR));
	}
	pprgGlobal->sethMem(PT_MEM_L, (HANDLE)NULL);
	pprgGlobal->sethMem(PT_MEM_TR, (HANDLE)NULL);
	pprgGlobal->setvlinks(0,(HANDLE)NULL);	

	/// SPU対応 FinsGatewayのクローズ
	Fins_delete( hfCom );
}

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

	PNLFreePlcAreaList(pprgGlobal);

}

/**
 * Indexの値取得(読みだしバッファから)を行う関数です。\n
 * 
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: 登録したデバイスアクセス番号を返すポインタ
 * @param long lAdrs \n
 *         I: ＩＮＤＥＸ番号（０から２７）
 * @param int nPC \n
 *         I: ＰＣ番号（０固定）
 * @return ＩＮＤＥＸＯＦＦＳＥＴ値（０固定）
 * @see 
 * @note INDEX値は、本体でｾｯﾄすれば動作するが、ﾃﾞｰﾀﾛｸﾞﾀｽｸを先に起動するためINDEX値は常に０となる
 */
short WINAPI PNLGetIndex(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	PPANEL_SHARE_DATA 	pShareData = NULL;

	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();
	if( !pShareData ){
		return (0);
	}
	
	return(pShareData->lIndexOffset);
}

#ifndef	_LINUX
/**
 * Indexの値取得(SMEMから)を行う関数です。\n
 * 
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: 登録したデバイスアクセス番号を返すポインタ
 * @param long lAdrs \n
 *         I: ＩＮＤＥＸ番号（０から２７）
 * @param int nPC \n
 *         I: ＰＣ番号（０固定）
 * @return ＩＮＤＥＸＯＦＦＳＥＴ値（０固定）
 * @see 
 * @note INDEX値は、本体でｾｯﾄすれば動作するが、ﾃﾞｰﾀﾛｸﾞﾀｽｸを先に起動するためINDEX値は常に０となる
*/
short WINAPI PNLGetIndexDirect(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
	PPANEL_SHARE_DATA 	pShareData = NULL;

	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();
	if( !pShareData ){
		return (0);
	}
	
	return(pShareData->lIndexOffset);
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
/**
 * $SBに値書込みを行う関数です。\n
 * 
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUN-GLOBAL構造体
 * @param long lAdrs \n
 *         I: $SBアドレスOFFSET
 * @param  WORD wData \n
 *         I: 書込み値
 * @param int nPC \n
 *         I: ＰＣ番号（０固定）
 * @return int 成功（1固定）
 * @see 
 * @note ダミー（本体ランで実行するのみ）
*/
int WINAPI PNLSetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC)
{
	return(1);
}


/**
 * $TRから値を取得する関数です。\n
 * 
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PPANEL_RUN_GLOBAL構造体のポインタ
 * @param long lAdrs \n
 *         I: $TRのアドレスOFFSET位置（０～１０２４）
 * @return int  $TRから取得した値
 * @see 
 * @note 
*/
WORD WINAPI PNLGetTR(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs)
{
	ASSERT(pprgGlobal != NULL);

	WORD	wRet=0;

	PTMemRead(pprgGlobal->gethMem(PT_MEM_TR),lAdrs, 1,(short *)&wRet);
	return(wRet);
}

/**
 * $TRに値をセットする関数です。\n
 * 
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PPANEL_RUN_GLOBAL構造体のポインタ
 * @param long lAdrs \n
 *         I: $TRのアドレスOFFSET位置（０～１０２４）
 * @param WORD wValue \n
 *         I: $TRに書き込む値
 * @return void
 * @see 
 * @note 
*/
void WINAPI PNLSetTR(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wValue)
{
	ASSERT(pprgGlobal != NULL);
	PTMemWrite(pprgGlobal->gethMem(PT_MEM_TR),lAdrs, 1,(short *)&wValue);
}

/**
 * SRAM($L)から値を取得する関数です。\n
 * @param	void *pHandle		I:ハンドル
 * @param	ULONG	ulTop		I:先頭アドレス位置
 * @param	ULONG	ulNum		I:読み出しＣＨ数
 * @param	PSHORT	psValue		O:読み出し結果を保存する領域のポインタ
 *
 * @return	SHORT	読出しバイト数
 * @see 
 * @note 
*/
SHORT WINAPI PNLGetSRAM_L(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psValue)
{
	if( !pHandle ) {
		return (-1);
	}
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	return( PTMemRead(pprgGlobal->gethMem(PT_MEM_L),ulTop, ulNum, psValue) );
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
 * @note 
*/
SHORT WINAPI PNLSetSRAM_L(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psSend)
{
	if( !pHandle ) {
		return (-1);
	}
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	return( PTMemWrite(pprgGlobal->gethMem(PT_MEM_L),ulTop, ulNum, psSend) );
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
 * @note 
*/
SHORT WINAPI PNLInfoSRAM_L(void *pHandle,ULONG ulType, ULONG *pulTop, ULONG *pulMax, ULONG ulMode)
{
	return( PTMemLInfo(ulType, pulTop, pulMax, ulMode) );
}
