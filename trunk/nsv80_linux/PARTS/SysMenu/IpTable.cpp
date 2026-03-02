/**
* @file IpTable.cpp
* IPアドレステーブルの表示・編集機能の関数群 \n
* 主に通信設定画面とIPアドレステーブル画面の処理から呼び出される
*/

// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include <string.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "ComuConf.h"
//#include "winemu.h"

// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	定数宣言
// ==========================================================================
#define MAX_NODE_CNT	32		/* IPｱﾄﾞﾚｽﾃｰﾌﾞﾙ設定可能最大数     */
#define MAX_DISP_CNT	8		/* IPｱﾄﾞﾚｽﾃｰﾌﾞﾙの一画面内の表示数 */

// ==========================================================================
//	変数宣言
// ==========================================================================
static IP_TABLE		IpTable;		/* IPアドレステーブル情報 */


/////////////////////////////////////////////////////////////////////////////
/**
* InitIpTableの説明 \n
* ・IPアドレステーブルの表示用初期化処理\n
* 
* @param	なし
*
* @return	なし\n
*
* @note		NSV7:新規作成
*/
void InitIpTable()
{
	short	nTop;

	/* 表示を先頭に設定する */
	IpTable.nTop = 0;
	nTop = 1;					/* 先頭なので1Page */
	VLA_EvntWrite( SMEM_OM_SYS, AD_IP_PAGE, 1, &nTop );

	SetIpTable();

	return;
}

/////////////////////////////////////////////////////////////////////////////
/**
* GetIpTableの説明 \n
* ・IPアドレステーブルの画面データから設定状態を取得する\n
* 
* @param	なし
*
* @return	short	 0 :正常終了\n
* @return	short	 -1:異常終了\n
*
* @see		ScrIpTable, ChkIpTabl
* @note		NSV7:新規作成
*/
short GetIpTable()
{
	int		nTop;
	int		i;

	/* 表示領域へデータを設定 */
	nTop = IpTable.nTop;
	if( nTop < 0 || nTop > MAX_NODE_CNT-MAX_DISP_CNT ){
		return -1;
	}

	for( i=0 ; i<MAX_DISP_CNT ; i++ ){
		VLA_EvntRead( SMEM_OM_SYS, AD_ADRLIST+i,     1, (short *)&IpTable.Node[nTop+i] );
		VLA_EvntRead( SMEM_OM_SYS, AD_ADRTBL1+(i*4), 4, (short *)&IpTable.IpAdr[nTop+i] );
	}

	return 0;
}


/////////////////////////////////////////////////////////////////////////////
/**
* SetIpTableの説明 \n
* ・IPアドレステーブルの設定状態を画面データに設定する\n
* 
* @param	なし
*
* @return	short	 0 :正常終了\n
* @return	short	 -1:異常終了\n
*
* @see		ScrIpTable, GetProfieComuInf
* @note		NSV7:新規作成
*/
short SetIpTable()
{
	int		nTop;
	int		i;

	/* 表示領域へデータを設定 */
	nTop = IpTable.nTop;
	if( nTop < 0 || nTop > MAX_NODE_CNT-MAX_DISP_CNT ){
		return -1;
	}

	for( i=0 ; i<MAX_DISP_CNT ; i++ ){
		TRACE1(("Disp %d/%d (Addr=%d)\n", i, 0, AD_ADRLIST+i));
		VLA_EvntWrite( SMEM_OM_SYS, AD_ADRLIST+i,     1, (short *)&IpTable.Node[nTop+i] );
		VLA_EvntWrite( SMEM_OM_SYS, AD_ADRTBL1+(i*4), 4, (short *)&IpTable.IpAdr[nTop+i] );
	}

	return 0;
}


/////////////////////////////////////////////////////////////////////////////
/**
* ReadIpTableの説明 \n
* ・Etn.IniからIPアドレステーブルを読み出す\n
* ・編集用データ領域を確保してIPアドレステーブル情報を保持する\n
* 
* @param	void		*pvPnlHndl		I:部品ハンドル
* @param	INI_INF		CmuIni_IP		I:Etn.iniのIPTableの情報
*
* @return	short\n
* @return	  0 :正常終了\n
* @return	  -1:異常終了
*
* @see		GetProfieComuInf
* @note		NSV7:IPｱﾄﾞﾚｽﾃｰﾌﾞﾙの編集に対応
*/
short ReadIpTable(
	void		*pHandle,
	INI_INF		CmuIni_IP )
{
	char		*pBuf;		/* INI情報読み込みバッファ */
	char		cIpTbl[32];	/* IPテーブル１データ分    */
	char		cwk[32];	/* 変換用ワークバッファ    */
	int			i;			/* カウンタ                */
	short		nNodeMax;	/* ノードの最大値          */
	short		nWk;

	/* 初期化処理 */
	IpTable.nTop = 0;
	IpTable.nCnt = 0;

	/* INIデータ読み込み用バッファ確保 */
	/* バッファサイズを拡大（IPTableは長いことがあるため）2000.09.04 */
	pBuf = (char *)malloc( SZ_INI_IPTABLE );
	if( pBuf == NULL ){ return( -1 ); }

	/* IPテーブル読み出し */
	GetIniData( CmuIni_IP, pBuf );

	/* IPテーブル領域確保 */
	IpTable.Node  = (short *)calloc( MAX_NODE_CNT, sizeof(short) );
	if( IpTable.Node == NULL ){
		free( pBuf );
		return( -1 );
	}
	IpTable.IpAdr = (IP_ADDR *)calloc( MAX_NODE_CNT, sizeof(IP_ADDR) );
	if( IpTable.IpAdr == NULL ){
		free( pBuf );
		free( IpTable.Node );
		return( -1 );
	}
	IpTable.nCnt = MAX_NODE_CNT;

	/* 読み出したIpTable文字列を構造体に設定する */
	for( i=0 ; i<MAX_NODE_CNT ; i++ ){
		GetFgwDat( pBuf, cIpTbl, i+1, 0 );
		if( cIpTbl[0] == 0x00 ){		/* NULLならﾙｰﾌﾟを終了する */
			break;
		}
		GetCsvDat( cIpTbl, cwk, 1, 0 );
		IpTable.Node[i] = atoi( cwk );
		GetCsvDat( cIpTbl, cwk, 2, 0 );
		ChgIP_Str2Num( cwk, (short *)&IpTable.IpAdr[i] );
	}

	/* ノード番号の最大値をセット */
	if( IPSSGetProjectVersion( pHandle ) >= 0x600 ){
		nNodeMax = 254;
	}else{
		nNodeMax = 253;
	}
	VLA_EvntWrite( SMEM_OM_SYS, AD_NODE_MAX, 1, &nNodeMax );
	nWk = 1;
	VLA_EvntWrite( SMEM_OM_SYS, AD_IP_PAGE, 1, &nWk );

	/* 読み出し用バッファを開放 */
	free( pBuf );

	/* 先頭から８件分のデータを画面データにセット */
	SetIpTable();

	return( 0 );
}


/////////////////////////////////////////////////////////////////////////////
/**
* WriteIpTableの説明 \n
* ・Etn.iniにIPアドレステーブルの設定状態を書き込む\n
* 
* @param	INI_INF		CmuIni_IP		I:Etn.iniのIPTableの情報
*
* @return	short\n
* @return	  0 :正常終了\n
* @return	  -1:異常終了
*
* @see		SetProfieComuInf
* @note		NSV7:新規作成
*/
short WriteIpTable(
	INI_INF		CmuIni_IP )
{
	char		*pBuf;		/* INI情報読み込みバッファ */
	char		cIpTbl[32];	/* IPテーブル１データ分    */
	int			i;			/* カウンタ                */

	/* INIデータ読み込み用バッファ確保 */
	/* バッファサイズを拡大（IPTableは長いことがあるため）2000.09.04 */
	pBuf = (char *)malloc( SZ_INI_IPTABLE );
	if( pBuf == NULL ){ return( -1 ); }

	/* IpTable編集領域のデータから文字列を作成する */
	*pBuf = 0x00;
	for( i=0 ; i<MAX_NODE_CNT ; i++ ){
		if( IpTable.Node[i] == 0 ){
			continue;
		}
		sprintf( cIpTbl, "(%d, %d.%d.%d.%d)",
					IpTable.Node[i],
					IpTable.IpAdr[i].nIpAddr[0], IpTable.IpAdr[i].nIpAddr[1],
					IpTable.IpAdr[i].nIpAddr[2], IpTable.IpAdr[i].nIpAddr[3] );
		strcat( pBuf, cIpTbl );
	}

	/* IPテーブル書込み */
	SetIniData( CmuIni_IP, pBuf );

	/* 書込み用バッファを開放 */
	free( pBuf );

	return( 0 );
}


/////////////////////////////////////////////////////////////////////////////
/**
* ScrIpTableの説明 \n
* ・IPアドレステーブル画面の表示情報を変更する（スクロールする）\n
* 
* @param	short		nDir	I:1=上へｽｸﾛｰﾙ、-1(1以外)=下にｽｸﾛｰﾙ
*
* @return	short\n
* @return	  0 :スクロールしなかった\n
* @return	  1 :下へスクロール（次の８件分のデータを表示）
* @return	  -1:上へスクロール（前の８件分のデータを表示）
*
* @see		SYSTMENUOnEvent
* @note		NSV7:現在の設定件数に関わらず全ての範囲にスクロール可能とした
*/
short	ScrIpTable( short nDir ){

	short		nRet;
	short		i,j;
	short		nTop = IpTable.nTop;
	short		nClr[4] = { 0,0,0,0 };

	/* 現在の画面設定状態を取得 */
	GetIpTable();

	/* スクロール処理実行 */
	if ( nDir == 1 ){	/* ↓(＋)方向ボタン */
		if ( MAX_NODE_CNT <= nTop + MAX_DISP_CNT ){
			return( 0 );
		}
		nTop += MAX_DISP_CNT;
		IpTable.nTop = nTop;
		for( i=nTop,j=0 ; j<MAX_DISP_CNT ; i++,j++ ){
			if ( i < MAX_NODE_CNT ){ 
				VLA_EvntWrite( SMEM_OM_SYS, AD_ADRLIST+j,     1, (short *)&IpTable.Node[i] );
				VLA_EvntWrite( SMEM_OM_SYS, AD_ADRTBL1+(j*4), 4, (short *)&IpTable.IpAdr[i] );
			}
			else{
				VLA_EvntWrite( SMEM_OM_SYS, AD_ADRLIST+j,     1, (short *)&nClr[0] );
				VLA_EvntWrite( SMEM_OM_SYS, AD_ADRTBL1+(j*4), 4, (short *)&nClr[0] );
			}
		}
		nRet = 1;
	}
	else{				/* ↑(－)方向ボタン */
		if ( nTop == 0 ){
			return( 0 );
		}
		nTop -= MAX_DISP_CNT;
		IpTable.nTop = nTop;
		for( i=nTop,j=0 ; j<MAX_DISP_CNT ; i++,j++ ){
			VLA_EvntWrite( SMEM_OM_SYS, AD_ADRLIST+j,     1, (short *)&IpTable.Node[i] );
			VLA_EvntWrite( SMEM_OM_SYS, AD_ADRTBL1+(j*4), 4, (short *)&IpTable.IpAdr[i] );
		}
		nRet = -1;
	}

	/* スクロール後の画面データをセット */
	SetIpTable();

	/* ページ番号をセット */
	nTop = nTop/MAX_DISP_CNT + 1;
	VLA_EvntWrite( SMEM_OM_SYS, AD_IP_PAGE, 1, &nTop );

	return( nRet );
}


/////////////////////////////////////////////////////////////////////////////
/**
* FreeIpTableの説明 \n
* ・IPアドレステーブルの編集データ領域を開放する設定状態を書き込む\n
* 
* @param	なし
*
* @return	short	 0 :正常終了のみ\n
*
* @see		SYSTMENUQuit
* @note		NSV7:IPアドレステーブル情報の保持方法を変更
*/
short	FreeIpTable(){

	if ( IpTable.Node ){
		free( IpTable.Node );
		IpTable.Node = NULL;
	}
	if ( IpTable.IpAdr ){
		free( IpTable.IpAdr );
		IpTable.IpAdr = NULL;
	}

	return( 0 );
}
