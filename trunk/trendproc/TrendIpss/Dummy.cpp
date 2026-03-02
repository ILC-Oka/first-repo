// ============================================================================
// @(h) FinsComDmy.cpp 	2004.01.26 S.Nakata

//	
// @(s) データログタスク専用ダミーAPI関数群
//	

// 修正履歴: 2004/02/03 新規
/*
#include "nsbs.h"
#include <windows.h>
#include <winuser.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include "DlogRun.h"
#include "IPSSRun.h"
#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "ComuConf.h"
#include "apthwchk.h"
#include "TagListUse.h"
#include "TagCheck.h"
#include "TagUtl.h"
*/
//#include "TrendCommonInclude.h"
#include "runv3commoninclude.h"
#include "dlogrun.h"
#include "TagCheck.h"
#include "TagUtl.h"
#include "ccipcommon.h"
void SystemDialogClose( short nmode )	/* 0:全て閉じる/1:ｼｽﾃﾑのみ/2:ﾎﾟｯﾌﾟｱｯﾌﾟのみ: */
{
}

size_t comp_fread(void *buf, size_t size, size_t n, FILE *fp)
{
	return( fread(buf, size, n, fp) );
}
int comp_fseek(FILE *fp, long int offset, int whence)
{
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return fseek(fp, offset, whence);
#else
	fseek(fp, offset, whence);
#endif
}

HWND GetForegroundWindow(){
	return (HWND)NULL;
}

short WINAPI IPSSSetMemData(
						void *pHandle,			// 部品ハンドル
						PADDRESS_NUM paddressV, // 通信アドレス
						void *pVal,				// モニタ値格納用
						long lPoints,			// データ点数
						long lOffset,			// Offset address
						int nDataType,
						bool noRetry)			
{
	return (0);
}

void PNLCheckCFRemain( PPANEL_RUN_GLOBAL pprgGlobal )
{
}

void PNLCheckUSBRemain( PPANEL_RUN_GLOBAL pprgGlobal )
{
}

WORD WINAPI PNLGetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC)
{
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}

int WINAPI IPSSCallMacroProgram(void *pHandle,  // 部品ハンドル
								void *pMacro,	// Macro data
								short nPage,	// Page no.
								short nID,		// ID no.
								short nEventNo,	// 0:Project load 1:Project unload 2:Project cyclic 3:Project time event
												// 10:Page load 11:Page unload 12:Page cyclic
												// 20:HMI parts ON 21:HMI parts OFF
								void *inpData)	// 数値書込み前データ
{
	return (0);
}

short WINAPI IPSSConvBcd2Bin(WORD wBCD,short nSign,short nFlag, short *fErr,short nKeta)
{
	return (0);
}
long WINAPI IPSSConvDBcd2Bin(unsigned long ulBCD,short nSign,short nFlag,short *fErr,short nKeta)
{
	return (0);
}
short WINAPI IPSSIsNumData( PNUM_NUM pnumV, void *pvData)
{
	return (0);
}
double WINAPI IPSSIsNumrDouble(	PNUM_NUM_RUN pnumrV)
{
	return (0);
}
double WINAPI IPSSIsNumDouble( PNUM_NUM pnumV)
{
	return (0);
}
short WINAPI IPSSIsCtrlFlag(
	PNUM_NUM_RUN pnumrV,
	WORD wABflag)
{
	return (0);
}
int IPSSCnvIndirectBcdBin(void *pHandle, int nType, int nCnvType, void *pNum)
{
	return (0);
}

void VLA_DisconnectSysMem(){}

short IPSSIsSystemMenu( void* pHandle, int nPage )
{
	return (0);
}
/**
 * ホスト登録情報検索（メモリーから検索）を行う関数です。\n
 * SPU対応用一括読出しでデバイス文字列変換時に使用するため、ランから移植
 * @return TRUE：見つかった／FALSE：見つからなかった
 * @see 
 * @note GetHostAllData()関数によりメモリー上に展開された情報から検索
*/
#define MAX_HOST_NAME 		16
extern WORD  g_wTotalHostNum;
extern HOST *pHostDataGlobal;
BOOL ExtGetHostName( WORD wHostID,			/* ホストID						*/
					 HOST *hData )			/* ホスト情報構造体のﾎﾟｲﾝﾀ		*/
{
	int i;
	int nCM=0;

	if ( !hData ) {
		return FALSE;
	}

	/* 00/11/06 ホスト情報クリアー */
	memset( hData, 0x00, sizeof(HOST) );

	if( g_wTotalHostNum == 0 ) {
		return FALSE;
	}
	for( i = 0; i < g_wTotalHostNum; i++ ){
			if( pHostDataGlobal[i].wHostID==wHostID ){
				memcpy( hData,&pHostDataGlobal[i],sizeof(HOST) );
				break;
			}
	}
	if( i == g_wTotalHostNum ) {
		return FALSE;
	}
	return TRUE;
}
/**
 * SPU対応時に追加。ﾀｽｸ側はﾀﾞﾐｰ
 */
short WINAPI IPSSSendReciveCommand(void *pHandle,void *pString)
{
	return 0;			/// 正常終了
}

/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag )
{
	return 0;
}

int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag )
{
	return 0;
}

BOOL IPSSGetContentsInfo4Alarm(void* pHandle, WORD* pwPage, WORD* pwAlarmContents, PADDRESS_NUM pAddrNum)
{
	return FALSE;
}
//@Mukaiyama Mod 2007.04.28 <<

///////////////////////////////////////////////////////////////////////////////
/**
 * @todo 1. 2007.07.07 NSV700:アラームラン用にダミー追加
 *
 */
short IPSSIsPopupPage( void* pHandle, int nPage )
{
	return FALSE;
}

HWND GetWindow(HWND hWnd, UINT uCmd)
{
	return NULL;
}

//2007.10.15 NSV700M ｱﾗｰﾑ・ﾗﾀﾞｰﾓﾆﾀｰ連動対応 >>
short IPSSResetAlarmMentenanceInfo( void *pHandle )
{
	return 0;
}
//2007.10.15 NSV700M ｱﾗｰﾑ・ﾗﾀﾞｰﾓﾆﾀｰ連動対応 <<

short IPSSGetElementNumber( OMRON_DEVICE* pOmDev, WORD wTarget, int& nWord, int& nElement, int& nBitPos )
{
	return 0;
}
short IPSSSetElementNumber( OMRON_DEVICE* pOmDev, WORD wTarget, int nWord, int nElement, int nBitPos )
{
	return 0;
}
short GetMemLinkConnection( void )
{
	return 0;
}
//***************************************************************

///////////////////////////////////////////////////////////////////////////////
/**
 * @todo 1. 2007.12.26 [NSV710]AlmGetMessage()用にﾀﾞﾐｰ追加
 *
 */
TCHAR* IPSSGetContents(
						void* pHandle,
						short nContentsType,
						short nTableType, 
						WORD wID,
						WORD wType,
						WORD wLang,
						WORD nPage
						)
{
	return NULL;
}
/**
 * PNLCheckTagList関数
 * タグ照合の必要があるかどうかを判断する関数です。\n
 * 
 * @param	void \n
 * @return	int		TGCHK_NECESSARY:タグ解決が必要 \n
 *					TGCHK_NOT_NECESSARY:タグ解決が不要 \n
 *
 * @see \n
 *
 * @note RUNのTagCheck.cppにも同じ関数があるので変更をかける場合は、両方、変更してください。
 *		 TGCHK_STATE_TREND_IS_DEADのチェックはこちらでは不要です。
 */
int PNLCheckTagList()
{
//	CTagListUse tagList;

	/// タグ解決が必要かどうかを確認します。
//	int nHostNum = tagList.GetHostNum();
	int nHostNum = g_TagListUse.GetHostNum();
	if( nHostNum <= 0 ){
		return (int)TGCHK_NOT_NECESSARY;	//タグ解決を行わない。
	}
	/// タグの登録個数が最大個数を越えていてもいなくても、TrendProcの振る舞いは同じなので、ここではチェックしません。
	/// 最大個数を越えていた場合、Trendprocは待ち状態になっている必要があるため、あえてTGCHK_NECESSARYを返します。
	/// Trendprocの場合、タグ使用時の処理を行う／行わないを決めるため、タグリストを確認しているので、タグ解決が既に終了している場合のチェックは不要です。（してはいけません）

	return (int)TGCHK_NECESSARY;		//タグ解決を行う。

}
