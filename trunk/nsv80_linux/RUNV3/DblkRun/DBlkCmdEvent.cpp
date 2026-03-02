// @(h) DBlkCmdEvent.cpp 
/*
//
//	データブロックの１レコード操作処理
//	データブロックのＣＳＶレコードコメントの取り出し
//
*/

// 修正履歴
// 2004.06.29 新規作成

#include "runv3commoninclude.h"
#include <DBlock.h>
#include <DBlkRun.h>
#include "TagUtl.h"
#include "CFfuncs.h"

#ifdef	_LINUX
int GetTypeFromHWInfo();
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );
#endif /*_LINUX */

///////////////////////////////////////////////////////////////////////////////
/**
 * データブロックの操作処理を実行する (NSV62で新規作成)\n
 * 本関数から処理する項目は画面上にデータブロック部品が表示されていなくても\n
 * 実行可能な処理とする
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param short		nType \n
 *			I:実行する機能番号 \n
 *				11 = CSV→PLC（指定グループの指定レコード）
 *				12 = PLC→CSV（指定グループの指定レコード）
 *				13 = CSVレコード削除 （指定グループの指定レコード）
 *				14 = CSV→PT （指定グループの指定レコード）
 *				15 = PT →CSV（指定グループの指定レコード）
 *				16 = PT →PLC（指定グループの指定レコード）
 *				17 = PLC→PT （指定グループの指定レコード）
 *				18 = CSVレコードコメントをPTﾒﾓﾘに読出し（指定グループ）
 * @param PPANEL_DBLOCK_RUN pData \n
 * 			I:データブロックのラン用設定情報（全体情報） \n
 *
 * @return 0     : 指定機能の実行成功 \n
 * @return 0以外 : 指定機能の実行失敗 or パラメータ異常 \n
 *
 * @see DBlockAccess() \n
*/
short DblkCmdEvent( void *pHandle, short nType, PPANEL_DBLOCK_RUN pData )
{
	PPANEL_DBLOCK_FILE	pFile;			/* グループ別設定 */
	PDBLK_CMDCTRL		pCmdCtrl;		/* データブロック操作用情報 */
	short				nRet;

	/* パラメータチェック */
	if( (pHandle==NULL) || (pData==NULL) ){ return -1; }
	pCmdCtrl = &pData->CmdCtrl;

	/* データブロック操作情報チェック */
	if( nType != pCmdCtrl->nType ){ return -1; }
	if( (pCmdCtrl->nGroupNo<=0) || (pCmdCtrl->nGroupNo>pData->head.lItemNum) ){
		nRet = RET_DBLK_ERR_GROUP;
		goto FUNC_EXIT;
	}
	pCmdCtrl->nGroupNo -= 1;	/* 内部のGroupNoは0始まりなので[-1]する */
	pFile = &pData->pFile[pCmdCtrl->nGroupNo];
	if( pFile == NULL ){
		nRet = RET_DBLK_ERR_GROUP;
		goto FUNC_EXIT;
	}

	pCmdCtrl->nRecNo += 1;	/* 2005.01.18 ｺﾏﾝﾄﾞ処理のRecNoは1始まりなので[+1]する */
	/* ﾚｺｰﾄﾞNoを指定している場合はﾚｺｰﾄﾞNo異常をﾁｪｯｸする(1-1000) */
	if( (nType>=DBLK_ACCESS_CSV_PLC) && (nType<=DBLK_ACCESS_PT_CSV) ||
		(nType==DBLK_ACCESS_RECCOMMENT) ){
		if( (pCmdCtrl->nRecNo<=0) || (pCmdCtrl->nRecNo>DBLOCK_RECORD_MAX) ){
			nRet = RET_DBLK_ERR_REC;
			goto FUNC_EXIT;
		}
	}

	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

	/* 機能番号別の処理を実行 */
	switch( nType ){
	case DBLK_ACCESS_CSV_PLC:		/* CSV→PLC */
		nRet = DblkCsvToPlc( pHandle, pFile, pCmdCtrl, pData->head.bCCode );
		break;
	case DBLK_ACCESS_PLC_CSV:		/* PLC→CSV */
		nRet = DblkPlcToCsv( pHandle, pFile, pCmdCtrl, pData->head.bCCode );
		break;
	case DBLK_ACCESST_DELETE:		/* CSV内指定レコード削除 */
		nRet = DblkDelRec( pHandle, pFile, pCmdCtrl, pData->head.bCCode );
		break;
	case DBLK_ACCESS_CSV_PT:		/* CSV→PT */
 		nRet = DblkCsvToPt( pHandle, pFile, pCmdCtrl, pData->head.bCCode );
		break;
	case DBLK_ACCESS_PT_CSV:		/* PT→CSV */
		nRet = DblkPtToCsv( pHandle, pFile, pCmdCtrl, pData->head.bCCode );
		break;
	case DBLK_ACCESS_PT_PLC:		/* PT→PLC */
		nRet = DblkPtToPlc( pHandle, pFile, pCmdCtrl );
		break;
	case DBLK_ACCESS_PLC_PT:		/* PLC→PT */
		nRet = DblkPlcToPt( pHandle, pFile, pCmdCtrl );
		break;
	case DBLK_ACCESS_RECCOMMENT:	/* CSV内レコードコメント取得 */
		nRet = DblkReadComment( pHandle, pFile, pCmdCtrl, pData->head.bCCode );
		break;
	default :
		nRet = -1;
		break;
	}

	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

FUNC_EXIT:
	/* $SB52に終了を設定 */
	IPSSVsmSetSB(pHandle, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCB_END_DBLKCTRL, 1, 0);
	/* $SW38に処理結果を設定 */
	IPSSCnvSWBcdBin(pHandle, TYPE_DATABLOCK, CNVTYPE_BIN2BCD, &nRet);
	IPSSVsmSetSW(pHandle, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_RET_DBLKCTRL, (WORD)nRet, 0);

	return nRet;

}

///////////////////////////////////////////////////////////////////////////////
/**
 * CSV→PLCデータコピー処理 (NSV62で新規作成)\n
 * CSVの指定レコードを読み出して設定されたPLCアドレスに値を書き込む\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 *
 * @return  0 : 指定機能の実行成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 13 : CSVからのデータ取得異常 \n
 * @return 16 : PLCへのデータ書込み異常 \n
 *
 * @see DblkCmdEvent() \n
*/
short DblkCsvToPlc(
	void				*pHandle,
	PPANEL_DBLOCK_FILE	pFile,
	PDBLK_CMDCTRL		pCmdCtrl,
	BYTE				bCode )
{
	WCHAR	wCsvData[MAX_CSVREAD];
	char	*pBuff;
	short	nRet;

	/* パラメータチェック */
	if( (pHandle==NULL) || (pFile==NULL) || (pCmdCtrl==NULL) ){ return -1; }
	if( pCmdCtrl->nRecNo > pFile->lRecordMax ){ return RET_DBLK_ERR_REC; }

	/* 指定レコードの読出し */
	nRet = DblkLoadOneRec( pHandle, pFile->item.szFname, pCmdCtrl, bCode, wCsvData );
	if( nRet ){ return nRet; }

	/* CSVデータをメモリに変換する */
	pBuff = (char *)malloc( pFile->lRecordLen );
	if( pBuff == NULL ){ return RET_DBLK_ERR_DRAM; }
	memset( pBuff, 0x00, pFile->lRecordLen );
	nRet = DblkCsvToMem( pFile, wCsvData, pBuff, pCmdCtrl->nRecComment );
	if( nRet ){
		free( pBuff );
		return nRet;
	}

	/* データをPLCに書き込む */
	nRet = DblkWriteOneRec( pHandle, pFile, pCmdCtrl->nRecComment, pBuff );
	free( pBuff );
	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * PLC→CSVデータコピー処理 (NSV62で新規作成)\n
 * 設定されたPLCアドレスからデータを読み出してCSVの指定レコードに書き込む\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 *
 * @return  0 : 指定機能の実行成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 15 : CSVへのデータ書込み異常 \n
 * @return 16 : PLCからのデータ読出し異常 \n
 *
 * @see DblkCmdEvent() \n
*/
short DblkPlcToCsv(
	void				*pHandle,
	PPANEL_DBLOCK_FILE	pFile,
	PDBLK_CMDCTRL		pCmdCtrl,
	BYTE				bCode )
{
	WCHAR	wCsvData[MAX_CSVREAD];
	char	*pBuff;
	short	nRet;

	/* パラメータチェック */
	if( (pHandle==NULL) || (pFile==NULL) || (pCmdCtrl==NULL) ){ return -1; }
	if( pCmdCtrl->nRecNo > pFile->lRecordMax ){ return RET_DBLK_ERR_REC; }
	if(pFile->item.nInterLock && pFile->numrInterLock.data.wData != 0){ return 0; }	/* interlocked */

	/* データをPLCから読出す */
	pBuff = (char *)malloc( pFile->lRecordLen );
	if( pBuff == NULL ){ return RET_DBLK_ERR_DRAM; }
	memset( pBuff, 0x00, pFile->lRecordLen );
	nRet = DblkReadOneRec( pHandle, pFile, pCmdCtrl->nRecComment, pBuff );
	if( nRet ){
		free( pBuff );
		return nRet;
	}

	/* メモリ上のデータをCSVデータに変換する */
	nRet = DblkMemToCsv( pFile, pBuff, wCsvData, pCmdCtrl->nRecComment );
	free( pBuff );
	if( nRet ){
		return nRet;
	}

	/* 指定レコードをCSVに書込む */
	nRet = DblkSaveOneRec( pHandle, pFile->item.szFname, pCmdCtrl, bCode, wCsvData, pFile->lRecordMax );
	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 指定CSVレコードの削除処理 (NSV62で新規作成)\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 *
 * @return  0 : 指定機能の実行成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 15 : CSVへのデータ書込み異常 \n
 *
 * @see DblkCmdEvent() \n
*/
short DblkDelRec(
	void				*pHandle,
	PPANEL_DBLOCK_FILE	pFile,
	PDBLK_CMDCTRL		pCmdCtrl,
	BYTE				bCode )
{
	short	nRet;

	/* パラメータチェック */
	if( (pFile==NULL) || (pCmdCtrl==NULL) ){ return -1; }
	if( pCmdCtrl->nRecNo > pFile->lRecordMax ){ return RET_DBLK_ERR_REC; }
	if(pFile->item.nInterLock && pFile->numrInterLock.data.wData != 0){ return 0; }	/* interlocked */

	/* CSVデータの指定レコードを削除(書込みデータ=NULL) */
	nRet = DblkSaveOneRec( pHandle, pFile->item.szFname, pCmdCtrl, bCode, NULL, pFile->lRecordMax );
	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * CSV→PTメモリ データコピー処理 (NSV62で新規作成)\n
 * CSVの指定レコードを読み出して指定されたPTメモリに値を書き込む\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 *
 * @return  0 : 指定機能の実行成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 11 : 指定レコード番号がCSV内に無い \n
 * @return 17 : PTメモリへのデータ書込み異常 \n
 *
 * @see DblkCmdEvent() \n
*/
short DblkCsvToPt(
	void				*pHandle,
	PPANEL_DBLOCK_FILE	pFile,
	PDBLK_CMDCTRL		pCmdCtrl,
	BYTE				bCode )
{
	WCHAR	wCsvData[MAX_CSVREAD];
	char	*pBuff;
	short	nRet;

	/* パラメータチェック */
	if( (pHandle==NULL) || (pFile==NULL) || (pCmdCtrl==NULL) ){ return -1; }
	if( pCmdCtrl->nRecNo > pFile->lRecordMax ){ return RET_DBLK_ERR_REC; }

	/* 指定レコードの読出し */
	nRet = DblkLoadOneRec( pHandle, pFile->item.szFname, pCmdCtrl, bCode, wCsvData );
	if( nRet ){ return nRet; }

	/* CSVデータをメモリに変換する */
	pBuff = (char *)malloc( pFile->lRecordLen );
	if( pBuff == NULL ){ return RET_DBLK_ERR_DRAM; }
	memset( pBuff, 0x00, pFile->lRecordLen );
	nRet = DblkCsvToMem( pFile, wCsvData, pBuff, pCmdCtrl->nRecComment );
	if( nRet ){
		free( pBuff );
		return nRet;
	}

	/* データをPTメモリに書き込む */
	nRet = DblkSetOneRec( pHandle, pFile, pCmdCtrl, pBuff, 1 );
	free( pBuff );
	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * PTメモリ→CSV データコピー処理 (NSV62で新規作成)\n
 * PTメモリのデータを読み出してCSVの指定されたレコードに書き込む\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 *
 * @return  0 : 指定機能の実行成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 15 : CSVへのデータ書込み異常 \n
 * @return 17 : PTメモリからのデータ読出し異常 \n
 *
 * @see DblkCmdEvent() \n
*/
short DblkPtToCsv(
	void				*pHandle,
	PPANEL_DBLOCK_FILE	pFile,
	PDBLK_CMDCTRL		pCmdCtrl,
	BYTE				bCode )
{
	WCHAR	wCsvData[MAX_CSVREAD];
	char	*pBuff;
	short	nRet;

	/* パラメータチェック */
	if( (pHandle==NULL) || (pFile==NULL) || (pCmdCtrl==NULL) ){ return -1; }
	if( pCmdCtrl->nRecNo > pFile->lRecordMax ){ return RET_DBLK_ERR_REC; }
	if(pFile->item.nInterLock && pFile->numrInterLock.data.wData != 0){ return 0; }	/* interlocked */

	/* データをPTメモリから読出す */
	pBuff = (char *)malloc( pFile->lRecordLen );
	if( pBuff == NULL ){ return RET_DBLK_ERR_DRAM; }
	memset( pBuff, 0x00, pFile->lRecordLen );
	nRet = DblkGetOneRec( pHandle, pFile, pCmdCtrl, pBuff );
	if( nRet ){
		free( pBuff );
		return nRet;
	}

	/* メモリ上のデータをCSVデータに変換する */
	nRet = DblkMemToCsv( pFile, pBuff, wCsvData, pCmdCtrl->nRecComment );
	free( pBuff );
	if( nRet ){
		return nRet;
	}

	/* 指定レコードをCSVに書込む */
	nRet = DblkSaveOneRec( pHandle, pFile->item.szFname, pCmdCtrl, bCode, wCsvData, pFile->lRecordMax );
	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * PTメモリ→PLC データコピー処理 (NSV62で新規作成)\n
 * PTメモリのデータを読み出してCSVの指定されたレコードに書き込む\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 *
 * @return  0 : 指定機能の実行成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 16 : PLCへのデータ書込み異常 \n
 * @return 17 : PTメモリからのデータ読出し異常 \n
 *
 * @see DblkCmdEvent() \n
*/
short DblkPtToPlc(
	void				*pHandle,
	PPANEL_DBLOCK_FILE	pFile,
	PDBLK_CMDCTRL		pCmdCtrl )
{
	char	*pBuff;
	short	nRet;

	/* パラメータチェック */
	if( (pHandle==NULL) || (pFile==NULL) || (pCmdCtrl==NULL) ){ return -1; }

	/* データをPTメモリから読出す */
	pBuff = (char *)malloc( pFile->lRecordLen );
	if( pBuff == NULL ){ return RET_DBLK_ERR_DRAM; }
	memset( pBuff, 0x00, pFile->lRecordLen );
	nRet = DblkGetOneRec( pHandle, pFile, pCmdCtrl, pBuff );
	if( nRet ){
		free( pBuff );
		return nRet;
	}

	/* データをPLCに書き込む */
	nRet = DblkWriteOneRec( pHandle, pFile, pCmdCtrl->nRecComment, pBuff );
	free( pBuff );
	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * PLC→PTメモリ データコピー処理 (NSV62で新規作成)\n
 * 設定されたPLCアドレスからデータを読み出してPTメモリに書き込む\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 *
 * @return  0 : 指定機能の実行成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 16 : PLCからのデータ読出し異常 \n
 * @return 17 : PTメモリへのデータ書込み異常 \n
 *
 * @see DblkCmdEvent() \n
*/
short DblkPlcToPt(
	void				*pHandle,
	PPANEL_DBLOCK_FILE	pFile,
	PDBLK_CMDCTRL		pCmdCtrl )
{
	char	*pBuff;
	short	nRet;

	/* パラメータチェック */
	if( (pHandle==NULL) || (pFile==NULL) || (pCmdCtrl==NULL) ){ return -1; }

	/* データをPLCから読出す */
	pBuff = (char *)malloc( pFile->lRecordLen );
	if( pBuff == NULL ){ return RET_DBLK_ERR_DRAM; }
	memset( pBuff, 0x00, pFile->lRecordLen );
	nRet = DblkReadOneRec( pHandle, pFile, pCmdCtrl->nRecComment, pBuff );
	if( nRet ){
		free( pBuff );
		return nRet;
	}

	/* データをPTメモリに書き込む */
	nRet = DblkSetOneRec( pHandle, pFile, pCmdCtrl, pBuff, 0 );
	free( pBuff );
	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * CSVからレコードコメント取得 (NSV62で新規作成)\n
 * CSVの指定レコード番号のコメントを読み出して指定されたPTメモリに書き込む\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 *
 * @return  0 : 指定機能の実行成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 14 : CSVからのデータ取得異常 \n
 * @return 17 : PTメモリへのデータ書込み異常 \n
 *
 * @see DblkCmdEvent() \n
*/
short DblkReadComment(
	void				*pHandle,
	PPANEL_DBLOCK_FILE	pFile,
	PDBLK_CMDCTRL		pCmdCtrl,
	BYTE				bCode )
{
	FILE	*fp;						/* ファイルポインタ */
	char	cFileSrc[MAX_PATH];			/* ファイル名 */
	WCHAR	wWord[256+1];				/* コメント取得領域 */
	char	cWord[256+1];				/* コメント取得領域(Multibyte保存用) */
	WCHAR	wCsvData[MAX_CSVREAD];		/* CSVデータ読出し領域 */
	char	cCsvData[MAX_CSVREAD];		/* CSVデータ読出し領域(Multibyte読出し用) */
	short	nRet;
	short	i;
	
	char	*pBuff;						/* PTメモリに設定するデータ保存用  */
	long	lOneRec;					/* コメント１データ分のサイズ      */
	long	lCommentLen;				/* コメントデータ全体の長さ(Byte数)*/
	long	lWrite;						/* 書き込みサイズ */
	long	lHead;						/* CSVから文字列取得を開始する位置 */
	short	nLastFlg=0;					/* 最終ﾚｺｰﾄﾞ読み出しﾌﾗｸﾞ           */
	
	/* パラメータチェック */
	if( (pHandle==NULL) || (pFile==NULL) || (pCmdCtrl==NULL) ){ return -1; }
	if( pCmdCtrl->nRecNo > pFile->lRecordMax ){ return RET_DBLK_ERR_REC; }

	/* PTメモリ範囲チェック */
	if( pFile->nRecordCommentFormat == 1 ){ /* UNICDOE */
		lOneRec = pFile->nRecordCommentNum * sizeof(WCHAR);
	}else{
		lOneRec = pFile->nRecordCommentNum;
		if( lOneRec%2 ){ lOneRec += 1; }	/* 奇数の場合は+1した偶数にする */
	}
	lCommentLen = pCmdCtrl->nRecCnt * lOneRec;	/* ﾃﾞｰﾀｻｲｽﾞをﾊﾞｲﾄ単位で算出 */
	if( (pCmdCtrl->addrPtMem.data.localdevDev.xx5               <= 32767)&&		/* ﾕｰｻﾞ設定 */
		(pCmdCtrl->addrPtMem.data.localdevDev.xx5+lCommentLen/2 >  32768)  ||
		(pCmdCtrl->addrPtMem.data.localdevDev.xx5+lCommentLen/2 >  65536)  ){	/* SAP設定  */
		return RET_DBLK_ERR_PTMEM;
	}

	/* CSVﾌｧｲﾙをｵｰﾌﾟﾝして指定レコード直前まで読み飛ばす */
	fp = DblkCsvOpen( pHandle, pFile->item.szFname, pCmdCtrl->nDrvType, bCode, cFileSrc );
	if( fp == NULL ){ return RET_DBLK_ERR_CSVOPEN; }
	nRet = DblkSkipOtherRec( fp, pCmdCtrl->nRecNo-1, bCode );
	if( nRet ){
		goto FUNC_EXIT;
	}

	/* 指定レコード数分のレコードコメントを取得する */
	pBuff = (char *)malloc( lCommentLen + sizeof(WCHAR) );
	if( pBuff == NULL ){
		nRet = RET_DBLK_ERR_DRAM;
		goto FUNC_EXIT;
	}
	memset( (char *)pBuff, 0x00, lCommentLen + sizeof(WCHAR) );
	for( i=0 ; i<pCmdCtrl->nRecCnt ; i++ ){
		/* 1ﾚｺｰﾄﾞ分のﾃﾞｰﾀ読出し */
		if(bCode){	/* Unicode */
			//if(fgetws((wchar_t*)wCsvData,MAX_CSVREAD,fp) == NULL){
			if(fgetws((WCHAR*)wCsvData,MAX_CSVREAD,fp) == NULL){ // [NSV3 Porting]
				nLastFlg = 1;
				break;
			}
		}else{		/* Multibyte */
			if(fgets(cCsvData,MAX_CSVREAD,fp) == NULL){
				nLastFlg = 1;
				break;
			}
			MultiByteToWideChar(0,1,cCsvData,-1,wCsvData,MAX_CSVREAD);
		}
	
		/* 終端か確認 */
		if( (wCsvData[0]==0x00) ||
			(wCsvData[0]==0x0A) && (wCsvData[1]==0x00) ){
			nLastFlg = 1;
			break;
		}
		/* 先頭位置補正確認 */
		if ( wCsvData[0] == 0x0A ){
			lHead = 1;
		}else{
			lHead = 0;
		}
		/* コメント文字列の取り出し */
		if(!GetOneWordW(wCsvData,&lHead,wWord)){
			nRet = RET_DBLK_ERR_REC;
			goto FUNC_EXIT;
		}
		/* コメントをPTメモリ設定用領域にコピー */
		wWord[pFile->nRecordCommentNum] = 0x0000;
		if( pFile->nRecordCommentFormat == 1 ){	/* Unicode */
			wcscpy( (WCHAR *)&pBuff[i*lOneRec], wWord );
		}else{
			WideCharToMultiByte(0,0,wWord,-1,cWord,sizeof(cWord),NULL,NULL);  
			strcpy( (char *)&pBuff[i*lOneRec], cWord );
#ifndef _LINUX
			/* 文字列用ｴﾝﾃﾞｨｱﾝ変換処理 */
			short	*pnWork;	/* Win版用ﾜｰｸﾎﾟｲﾝﾀ */
			short	j;			/* ｶｳﾝﾀ */
			pnWork = (short *)&pBuff[i*lOneRec];
			for( j=0 ; j<lOneRec/2 ; j++ ){
				pnWork[j] = ( (pnWork[j] & 0x00FF) << 8 ) | ( (pnWork[j] & 0xFF00) >> 8 );
			}
#endif
		}
		/* 設定された最大ﾚｺｰﾄﾞNoを読んでも終端扱い */
		if( pCmdCtrl->nRecNo+i == pFile->lRecordMax ){
			nLastFlg = 1;
			break;
		}
	}

	/* PTメモリにコメントをセットする(全て一括) */
	lWrite = lCommentLen/2;
#ifdef _LINUX
	nRet = IPSSSetMemData( pHandle, &pCmdCtrl->addrPtMem, (void *)pBuff, lWrite, 0, INVALID_CHECK_PTMEM, false );
	if( nRet != 0 ){
		nRet = RET_DBLK_ERR_PTMEM;
		goto FUNC_EXIT;
	}
#else
	/* テストランで一度に大量に書き込みを行うとエラーになるので1KCH毎に分割する */
	for( i=0 ; lWrite > 0 ; i+=1024 ){ 
		if( lWrite > 1024 ){
			nRet = IPSSSetMemData( pHandle, &pCmdCtrl->addrPtMem, (void *)&pBuff[i*2], 1024, i, false );
			lWrite -= 1024;
		}else{
			nRet = IPSSSetMemData( pHandle, &pCmdCtrl->addrPtMem, (void *)&pBuff[i*2], lWrite, i, false );
			lWrite = 0;
		}
		if( nRet != 0 ){
			nRet = RET_DBLK_ERR_PTMEM;
			goto FUNC_EXIT;
		}
	}
#endif

	/* 最終レコード読出し有りで最終レコードを読み込んでいたら指定BitをONする */
	if( pCmdCtrl->addrLastRec.nType != TYPE_NON ){
		if( nLastFlg==0 ){
			if(bCode){	/* Unicode */
				//if(fgetws((wchar_t*)wCsvData,MAX_CSVREAD,fp) == NULL){
				if(fgetws((WCHAR*)wCsvData,MAX_CSVREAD,fp) == NULL){ // [NSV3 Porting]
					nLastFlg = 1;
				}
			}else{		/* Multibyte */
				if(fgets(cCsvData,MAX_CSVREAD,fp) == NULL){
					nLastFlg = 1;
				}
			}
		}
		nRet = IPSSSetMemData( pHandle, &pCmdCtrl->addrLastRec, &nLastFlg, 1, 0, CHECK_BOOL, false );
		if( nRet != 0 ){
			nRet = RET_DBLK_ERR_PTMEM;
		}
	}

FUNC_EXIT:
	if( pBuff ){
		free( pBuff );
	}
#ifdef _LINUX
	if( pCmdCtrl->nDrvType == 1 ){	/* 外部CF (/at0) */
		if( bCode ){
			CF_close( fp, cFileSrc, "rb");
		}else{
			CF_close( fp, cFileSrc, "r");
		}
	}else{							/* 内部CF (/fr1) */
		fclose( fp );
	}
#else
		fclose( fp );
#endif
	return nRet;
}

