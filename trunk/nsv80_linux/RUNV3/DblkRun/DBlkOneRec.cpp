// @(h) DBlkOneRec.cpp 
/*
//
//	データブロックの１レコード操作処理
//	ＣＳＶへの読み書き、ＰＬＣへの読み書き、ＰＴメモリへの読み書きを１レコード
//	単位で行う処理
//
*/

// 修正履歴
// 2004.06.29 新規作成

#include "runv3commoninclude.h"
#include <DBlock.h>
#include <DBlkRun.h>
#include "TagUtl.h"
#include "CFfuncs.h"

// 2006.03.14	[NSV660]�}���`�x���_�Ή�(Siemens)
#include "host.h"
//===============================
// [NSV3 Porting] swap macro
//===============================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#define	SWAPLONG(a) (((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24))
#endif/*_LINUX*/
BOOL IsValue( int, WCHAR * );
int ConvNumFormat( short, short, long * );


///////////////////////////////////////////////////////////////////////////////
/**
 * CSVの指定レコード読出し (NSV62で新規作成)\n
 * -CSVの指定レコード前まで読み飛ばして指定レコードを読み出す\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param TCHAR					*pFileName \n
 *			I:CSVファイル名 \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 * @param WCHAR					*pCsvData \n
 *			I:読み出した１レコード分のCSVデータを保存するポインタ \n
 *
 * @return  0 : CSVデータ取得成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 11 : 指定レコードが存在しない \n
 * @return 13 : ファイルオープンエラー（ファイル無し）\n
 *
 * @see DblkCsvToPlc(), DblkCsvToPt() \n
*/
short DblkLoadOneRec(
	void			*pHandle,
	TCHAR			*pFileName,
	PDBLK_CMDCTRL	pCmdCtrl,
	BYTE			bCode,
	WCHAR			*pCsvData )
{
	FILE	*fp;
	char	cFileSrc[MAX_PATH];
	WCHAR	wBuf[MAX_CSVREAD];
	char	cBuf[MAX_CSVREAD];
	WCHAR	wWord[STRING_MAX_CHAR+1];
	short	nRet;
	long	lHead=0;

	/* パラメータチェック */
	if( (pFileName==NULL) || (pCmdCtrl==NULL) || (pCsvData==NULL) ){ return -1; }

	/* ファイルオープンして読み出すレコードの手前(RecNo-1)まで読み飛ばし */
	fp = DblkCsvOpen( pHandle, pFileName, pCmdCtrl->nDrvType, bCode, cFileSrc );
	if( fp == NULL ){ return RET_DBLK_ERR_CSVOPEN; }
	nRet = DblkSkipOtherRec( fp, pCmdCtrl->nRecNo-1, bCode );
	if( nRet ){
		goto FUNC_EXIT;
	}

	if(bCode){	/* Unicode */
		//if(fgetws((wchar_t*)wBuf,MAX_CSVREAD,fp) == NULL){
		if(fgetws((WCHAR*)wBuf,MAX_CSVREAD,fp) == NULL){ // [NSV3 Porting]
			nRet = RET_DBLK_ERR_REC;
			goto FUNC_EXIT;
		}
	}else{		/* Multibyte */
		if(fgets(cBuf,MAX_CSVREAD,fp) == NULL){
			nRet = RET_DBLK_ERR_REC;
			goto FUNC_EXIT;
		}
		MultiByteToWideChar(0,1,cBuf,-1,wBuf,MAX_CSVREAD);
	}

	/* 終端か確認 */
	if( (wBuf[0]==0x0000) ||
		(wBuf[0]==0x000A) && (wBuf[1]==0x0000) ){
		nRet = RET_DBLK_ERR_REC;
		goto FUNC_EXIT;
	}

	/* コメントが不要の場合はカットする */
	if(wBuf[0]==0x000A){ lHead=1; }
	if( pCmdCtrl->nRecComment==0 ){
		GetOneWordW(wBuf,&lHead,wWord);
	}
	wcscpy( pCsvData, &wBuf[lHead] );

FUNC_EXIT:
#ifdef _LINUX
	if( pCmdCtrl->nDrvType == 0 ){	/* 内部CF (/fr1) */
		fclose( fp );
	}else{							/* 外部CF (/at0/dblk) */
		if( bCode ){
			CF_close( fp, cFileSrc, "rb");
		}else{
			CF_close( fp, cFileSrc, "r");
		}
	}
#else
	fclose( fp );
#endif
	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * CSVの指定レコード書込み (NSV62で新規作成)\n
 * -CSVの指定レコード前後をテンポラリファイルにコピー\n
 * -指定レコード位置にCSVデータ書込み\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param TCHAR					*pFileName \n
 *			I:CSVファイル名 \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:機能実行情報 \n
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 * @param WCHAR					*pCsvData \n
 *			I:書き込む１レコード分のCSVデータ \n
 *				(NULLの場合はpCmdCtrl->nRecNoを削除)
 * @param long					lRecMax \n
 *			I:最大ﾚｺｰﾄﾞ数 \n
 *
 * @return  0 : CSVにデータ書込み成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 11 : 指定レコードが存在しない \n
 * @return 13 : ファイルオープンエラー（ファイル無し）\n
 * @return 14 : ファイル作成ンエラー\n
 *
 * @see DblkPlcToCsv(), DblkPtToCsv() \n
 * @todo 1.[APT05-087] ファイル1行書込み処理をDblkFWriteReturn()に変更 2006.02.24 \n
*/
short DblkSaveOneRec(
	void			*pHandle,
	TCHAR			*pFileName,
	PDBLK_CMDCTRL	pCmdCtrl,
	BYTE			bCode,
	WCHAR			*pCsvData,
	long			lRecMax )
{
	char	cFileSrc[MAX_PATH];
	char	cFileDst[MAX_PATH];
	char	cOpenSrc[4];
	char	cOpenDst[4];
	WCHAR	wTemp[MAX_CSVREAD];
	char	cTemp[MAX_CSVREAD];
	WCHAR	wWord[STRING_MAX_CHAR+1];
	char	cWord[STRING_MAX_CHAR+1];
	short	nRet;
	short	nClose;
	char	*pcChk;

	short	nCopyCnt=0;
	long	lHead=0;
	FILE	*fpSrc=NULL;
	FILE	*fpDst=NULL;

	/* パラメータチェック */
	if( (pFileName==NULL) || (pCmdCtrl==NULL) ){ return -1; }

	/* ﾌｧｲﾙのｵｰﾌﾟﾝ形式を決定 */
	if( bCode ){					/* Unicode : バイナリ形式 */
		strcpy( cOpenSrc, "rb" );
		strcpy( cOpenDst, "wb" );
	}else{							/* Multibyte : テキスト形式 */
		strcpy( cOpenSrc, "r" );
		strcpy( cOpenDst, "w" );
	}

	/* 元ﾌｧｲﾙｵｰﾌﾟﾝ、ﾃﾝﾎﾟﾗﾘﾌｧｲﾙ作成 */
	fpSrc = DblkCsvOpen( pHandle, pFileName, pCmdCtrl->nDrvType, bCode, cFileSrc );
	if( fpSrc == NULL ){ return RET_DBLK_ERR_CSVOPEN; }

	strcpy( cFileDst, cFileSrc );
	strcat( cFileDst, "T" );
#ifdef _LINUX
	if( pCmdCtrl->nDrvType == 0 ){	/* 内部CF(/fr1) */
		fpDst = fopen( cFileDst, cOpenDst );
	}else{							/* 外部CF(/at0/dblk) ) */
		fpDst = CF_open( cFileDst, cOpenDst );
	}
#else
	fpDst = fopen( cFileDst, cOpenDst );
#endif
	if( fpDst == NULL ){
		nRet = RET_DBLK_ERR_CSVMAKE;
		goto FUNC_EXIT;
	}

	if( bCode ){
		WORD wHeader = UNICODE_HEADER;
#ifdef CPU_BIGEND
		IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
		if(fwrite(&wHeader,sizeof(WORD),1,fpDst) !=1){
			nRet = RET_DBLK_ERR_CSVSAVE;
			goto FUNC_EXIT;
		}
	}

	/* 指定レコード直前までコピー */
	nRet = CsvCopyRec( fpSrc, fpDst, pCmdCtrl->nRecNo-1, bCode, NULL );
	if( nRet ){
		if( nRet != RET_DBLK_ERR_REC ){		/* レコード数不足なら追加する */
			goto FUNC_EXIT;
		}
	}

	/* 上書き or 削除の場合は指定レコードを読出す */
	if( (pCmdCtrl->nSaveType==0) || (pCsvData==NULL) ){
		/* 指定レコードの元データを読出す */
		if(bCode){	/* Unicode */
			//if(fgetws((wchar_t*)wTemp,MAX_CSVREAD,fpSrc) == NULL){
			if(fgetws((WCHAR*)wTemp,MAX_CSVREAD,fpSrc) == NULL){ // [NSV3 Porting]
				if( pCsvData==NULL ){	/* 削除時にﾃﾞｰﾀが無ければｴﾗｰにする */
					nRet = RET_DBLK_ERR_REC;
					goto FUNC_EXIT;
				}
			}
		}else{		/* Multibyte */
			pcChk = fgets(cTemp,MAX_CSVREAD,fpSrc);
			if( (pcChk==NULL) || (pcChk!=NULL && cTemp[0]==0x0A && cTemp[1]==0x00) ){
				if( pCsvData==NULL ){	/* 削除時にﾃﾞｰﾀが無ければｴﾗｰにする */
					nRet = RET_DBLK_ERR_REC;
					goto FUNC_EXIT;
				}
			}
		}
	}else{
		wTemp[0] = 0x00;
		cTemp[0] = 0x00;
	}

	/* CSV文字列がある場合はﾌｧｲﾙに書込む */
	if( pCsvData != NULL ){
		/* コメントがCSVデータ上に無い場合は元ファイルのコメントを使用する */
		if( pCmdCtrl->nRecComment==0 ){
			if(bCode){	/* Unicode */
				if(wTemp[0]==0x000A){ lHead=1; }
				if(!GetOneWordW(wTemp,&lHead,wWord)){	/* ｺﾒﾝﾄ取り出し */
					wWord[0]=0;
				}
				ConvCSVW(wWord,wTemp);
				// todo 1.
				nRet = DblkFWriteReturn( bCode, wTemp, fpDst );
			}else{		/* Multibyte */
				if(cTemp[0]==0x0A){ lHead=1; }
				if(!GetOneWord(cTemp,&lHead,cWord)){	/* ｺﾒﾝﾄ取り出し */
					cWord[0]=0;
				}
				MultiByteToWideChar( 0, 1, cWord, -1, wWord, sizeof(wWord)/sizeof(WCHAR) + 1 );			//[NSV3 Porting]: to resolve assertion
				ConvCSV(wWord,cTemp);
				// todo 1.
				nRet = DblkFWriteReturn( bCode, cTemp, fpDst );
			}
			if( nRet < 0 ){
				nRet = RET_DBLK_ERR_CSVSAVE;
				goto FUNC_EXIT;
			}
		}

		/* 指定ﾚｺｰﾄﾞ行を書込む */
		if(bCode){
			// todo 1.
			nRet = DblkFWriteReturn( bCode, pCsvData, fpDst );
		}else{
			WideCharToMultiByte(0, 0, pCsvData, -1, cTemp, MAX_CSVREAD, NULL, NULL);
			// todo 1.
			nRet = DblkFWriteReturn( bCode, cTemp, fpDst );
		}
		if( nRet < 0 ){
			nRet = RET_DBLK_ERR_CSVSAVE;
			goto FUNC_EXIT;
		}
	}

	/* 指定レコード以降最後までコピー */
	nRet = CsvCopyRec( fpSrc, fpDst, -1, bCode, &nCopyCnt );
	if( nRet ){
		goto FUNC_EXIT;
	}
	/* 挿入で既に最大ﾚｺｰﾄﾞ数保存済みだった場合はエラーにする */
	if( (pCmdCtrl->nSaveType == 1) && (pCsvData != NULL) &&
		(pCmdCtrl->nRecNo+nCopyCnt > lRecMax) ){
		nRet = RET_DBLK_ERR_RECMAX;
	}

FUNC_EXIT:
	if( fpSrc != NULL ){	/* 元ﾌｧｲﾙを閉じる */
#ifdef _LINUX
		if( pCmdCtrl->nDrvType == 0 ){	/* 内部CF (/fr1) */
			fclose( fpSrc );
		}else{							/* 外部CF (/at0/dblk) */
			CF_close( fpSrc, cFileSrc, cOpenSrc );
		}
#else
		fclose( fpSrc );
#endif
	}

	if( fpDst != NULL ){	/* ﾃﾝﾎﾟﾗﾘﾌｧｲﾙを閉じる */
#ifdef _LINUX
		if( pCmdCtrl->nDrvType == 0 ){	/* 内部CF (/fr1) */
			nClose = (short)fclose( fpDst );
		}else{							/* 外部CF (/at0/dblk) */
			nClose = (short)CF_close( fpDst, cFileDst, cOpenDst );
		}
#else
		nClose = (short)fclose( fpDst );
#endif
		/* エラー発生時はﾃﾝﾎﾟﾗﾘ側を削除する */
		if( (nRet!=0) || (nClose<0) ){
#ifdef _LINUX
			unlink( cFileDst );
#else
			_unlink( cFileDst );
#endif
			if( nClose<0 ){	nRet = RET_DBLK_ERR_CSVSAVE; }
		}
		/* 書込み成功時は元ﾌｧｲﾙを削除してﾃﾝﾎﾟﾗﾘをｵﾘｼﾞﾅﾙにﾘﾈｰﾑする */
		else{
#ifdef _LINUX
			if( pCmdCtrl->nDrvType == 0 ){	/* 内部CF(/fr1) */
				unlink( cFileSrc );
				nRet = rename( cFileDst, cFileSrc );
			}else{							/* 外部CF (/at0/dblk) */
				nRet = DblkTmpToOrg( cFileDst, cFileSrc );
			}
#else
			_unlink( cFileSrc );
			nRet = rename( cFileDst, cFileSrc );
#endif
			if( nRet != 0 ){
				nRet = RET_DBLK_ERR_CSVSAVE;
			}
		}
	}

	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 指定されたデータの文字列フィールドをエンディアン変換する (NSV62で新規作成)\n
 *
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param short					nRecComment \n
 *			I:レコードコメント有無フラグ(0=無し、1=有り) \n
 * @param void					*pData \n
 *			I:データの格納バッファ \n
 *
 * @return  0 : 変換完了 \n
 * @return -1 : パラメータ or データ異常\n
 *
 * @see \n
*/
short DblkEndChgStrRec( PPANEL_DBLOCK_FILE pFile, short nRecComment, void *pData )
{
#ifdef _LINUX
	return 0;		/* Windows版のみ必要 */
#else

	int				i,j;
	long			lOff;
	long			lPoints;
	short			*pBuf;

	/* パラメータチェック */
	if( (pFile==NULL) || (pData==NULL) ){ return -1; }

	/* データポインタをshort型で受ける */
	pBuf = (short *)pData;

	/* レコードコメントの処理 */
	if( nRecComment ){		/* コメント有り */
		if( pFile->nRecordCommentFormat ){				/* Unicode */
			lOff = pFile->nRecordCommentNum;
		}else{											/* Multibyte */
			lOff = (pFile->nRecordCommentNum+1)/2;
			/* ﾏﾙﾁﾊﾞｲﾄ文字列ﾌｨｰﾙﾄﾞの場合はLOW-HIGH入れ替えする */
			for( j=0 ; j<lOff ; j++ ){
				pBuf[j] = ( (pBuf[j] & 0x00FF) << 8 ) | ( (pBuf[j] & 0xFF00) >> 8 );
			}
		}
	}else{
		lOff = 0;
	}

	/* フィールド数分の処理 */
	for(i=0;i<pFile->item.nFieldSize;i++){
		switch(pFile->pField[i].nFieldType){
		/* 数値ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_NUM:
			switch(pFile->pField[i].dataField.pNum->nDataType){
			case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */
			case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */
			case NUM_SEL_BCD2:			/* BCD */
			case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */
			case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */
				lPoints = 1;
				break;
			case NUM_SEL_DINT:			/* 符号付き2ﾜｰﾄﾞ */
			case NUM_SEL_UDINT:			/* 符号なし2ﾜｰﾄﾞ */
			case NUM_SEL_REAL:			/* 実数 */
			case NUM_SEL_BCD2L:			/* BCD2ﾜｰﾄﾞ */
			case NUM_SEL_BCD1SL:		/* 符号付きBCD2ﾜｰﾄﾞ(F) */
			case NUM_SEL_BCD2SL:		/* 符号付きBCD2ﾜｰﾄﾞ(1) */
				lPoints = 2;
				break;
			default:
				return -1;
				break;
			}
			break;
		/* 文字列ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_STR:
			if(pFile->pField[i].dataField.pStr->nUnicode){			/* Unicode */
				lPoints = pFile->pField[i].dataField.pStr->wLen;
			} else {												/* Multibyte */
				lPoints = (pFile->pField[i].dataField.pStr->wLen+1)/2;
				/* ﾏﾙﾁﾊﾞｲﾄ文字列ﾌｨｰﾙﾄﾞの場合はLOW-HIGH入れ替えする */
				for( j=0 ; j<lPoints ; j++ ){
					pBuf[lOff+j] = ( (pBuf[lOff+j] & 0x00FF) << 8 ) | ( (pBuf[lOff+j] & 0xFF00) >> 8 );
				}
			}
			break;
		default:
			return -1;
			break;
		}
		lOff += lPoints;	/* オフセット位置更新 */
	}

	return 0;
#endif
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 設定されたPLCアドレスからデータを読み出す (NSV62で新規作成)\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param short					nRecComment \n
 *			I:コメント有無(0以外:有り) \n
 * @param void					*pReadData \n
 *			I:読み出したデータの格納バッファ \n
 *			  （保存に必要な容量が確保されていること） \n
 *
 * @return  0 : データ取得成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 15 : 通信エラー\n
 *
 * @see DblkPlcToCsv(), DblkPlcToPt() \n
 * @todo 1. 2007.11.06 [NSV700E] DblkGetMemData関数ﾊﾟﾗﾒｰﾀにﾕﾆｺｰﾄﾞﾌﾗｸﾞ追加
*/
short DblkReadOneRec( void *pHandle, PPANEL_DBLOCK_FILE pFile, short nRecComment, char *pReadData )
{
	int		i;
	long	lOff;
	long	lPoints;
	long	lDataLen;
	ADDRESS_NUM	addrTemp;

	long	lSum=0;

	/* パラメータチェック */
	if( (pHandle==NULL) || (pFile==NULL) || (pReadData==NULL) ){ return -1; }

	/* コメント分オフセットを移動する(ﾊﾞｲﾄ単位) */
	if( nRecComment ){		/* コメント有り */
		if( pFile->nRecordCommentFormat ){				/* Unicode */
			lOff = pFile->nRecordCommentNum*sizeof(WCHAR);
		}else{											/* Multibyte */
			lOff = pFile->nRecordCommentNum;
			if( pFile->nRecordCommentNum % 2 ){ lOff += 1; }
		}
	}else{
		lOff = 0;
	}

	/* フィールド数分の読出し処理を行う */
	for(i=0;i<pFile->item.nFieldSize;i++){
		switch(pFile->pField[i].nFieldType){
		/* 数値ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_NUM:
			switch(pFile->pField[i].dataField.pNum->nDataType){
			case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */
			case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */
			case NUM_SEL_BCD2:			/* BCD */
			case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */
			case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */
				lPoints = 1;
				break;
			case NUM_SEL_DINT:			/* 符号付き2ﾜｰﾄﾞ */
			case NUM_SEL_UDINT:			/* 符号なし2ﾜｰﾄﾞ */
			case NUM_SEL_REAL:			/* 実数 */
			case NUM_SEL_BCD2L:			/* BCD2ﾜｰﾄﾞ */
			case NUM_SEL_BCD1SL:		/* 符号付きBCD2ﾜｰﾄﾞ(F) */
			case NUM_SEL_BCD2SL:		/* 符号付きBCD2ﾜｰﾄﾞ(1) */
				lPoints = 2;
				break;
			default:
				return -1;
			}
			break;
		/* 文字列ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_STR:
			if(pFile->pField[i].dataField.pStr->nUnicode){
				lPoints = pFile->pField[i].dataField.pStr->wLen;
			} else {
				lDataLen = pFile->pField[i].dataField.pStr->wLen+1;
				lPoints = lDataLen/2;
			}
			break;
		default:
			lPoints = 0;
			break;
		}
		/* 読出し処理実行（連続領域ならまとめてから読み出す） */
		if( lPoints > 0 ){
			if(DblkGetMemData(pHandle,pFile->pField[i].addressRead,(short *)&pReadData[lOff],
								lPoints,pFile->pField[i].nFieldType, pFile->pField[i].dataField.pNum->nDataType ,0,&lSum,0) != 0) {
				return RET_DBLK_ERR_PLC;
			}
			lOff += (lPoints * sizeof(WORD) );
		}
	}
	/* 最後のフィールドのデータを読み出す */
	memset( &addrTemp, 0x00, sizeof(ADDRESS_NUM) );
	if(DblkGetMemData(pHandle,addrTemp,NULL,0,0,0,1,&lSum,0) != 0) {
		return RET_DBLK_ERR_PLC;
	}

	/* 文字列ﾌｨｰﾙﾄﾞのﾏﾙﾁﾊﾞｲﾄ設定範囲をｴﾝﾃﾞｨｱﾝ変換する */
	DblkEndChgStrRec( pFile, nRecComment, pReadData );

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 設定されたPLCアドレスにデータを書込む (NSV62で新規作成)\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param short					nRecComment \n
 *			I:コメント有無(0以外:有り) \n
 * @param void					*pWriteData \n
 *			I:書き込むデータの格納バッファ \n
 *
 * @return  0 : データ取得成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 15 : 通信エラー\n
 *
 * @see DblkCsvToPlc(), DblkPtTpPlc() \n
 * @todo 1. 2007.11.06 [NSV700E] DblkSetMemData関数ﾊﾟﾗﾒｰﾀにﾕﾆｺｰﾄﾞﾌﾗｸﾞ追加
*/
short DblkWriteOneRec( void *pHandle, PPANEL_DBLOCK_FILE pFile, short nRecComment, char *pWriteData )
{
	int		i;
	long	lOff;
	long	lPoints;
	long	lDataLen;
	ADDRESS_NUM	addrTemp;
	
	long	lSum=0;
	short	nUnicode=0;					// todo 1. ﾕﾆｺｰﾄﾞﾌﾗｸﾞ

	/* パラメータチェック */
	if( (pHandle==NULL) || (pFile==NULL) || (pWriteData==NULL) ){ return -1; }

	/* コメント分オフセットを移動する(ﾊﾞｲﾄ単位) */
	if( nRecComment ){		/* コメント有り */
		if( pFile->nRecordCommentFormat ){				/* Unicode */
			lOff = pFile->nRecordCommentNum*sizeof(WCHAR);
		}else{											/* Multibyte */
			lOff = pFile->nRecordCommentNum;
			if( pFile->nRecordCommentNum % 2 ){ lOff += 1; }
		}
	}else{
		lOff = 0;
	}

	/* 文字列ﾌｨｰﾙﾄﾞのﾏﾙﾁﾊﾞｲﾄ設定範囲をｴﾝﾃﾞｨｱﾝ変換する */
	DblkEndChgStrRec( pFile, nRecComment, pWriteData );

	/* フィールド数分の書込み処理を行う */
	for(i=0;i<pFile->item.nFieldSize;i++){
		nUnicode=0;						// todo 1.  ﾕﾆｺｰﾄﾞﾌﾗｸﾞ初期化
		switch(pFile->pField[i].nFieldType){
		/* 数値ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_NUM:
			switch(pFile->pField[i].dataField.pNum->nDataType){
			case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */
			case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */
			case NUM_SEL_BCD2:			/* BCD */
			case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */
			case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */
				lPoints = 1;
				break;
			case NUM_SEL_DINT:			/* 符号付き2ﾜｰﾄﾞ */
			case NUM_SEL_UDINT:			/* 符号なし2ﾜｰﾄﾞ */
			case NUM_SEL_REAL:			/* 実数 */
			case NUM_SEL_BCD2L:			/* BCD2ﾜｰﾄﾞ */
			case NUM_SEL_BCD1SL:		/* 符号付きBCD2ﾜｰﾄﾞ(F) */
			case NUM_SEL_BCD2SL:		/* 符号付きBCD2ﾜｰﾄﾞ(1) */
				lPoints = 2;
				break;
			default:
				return -1;
			}
			break;
		/* 文字列ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_STR:
			if(pFile->pField[i].dataField.pStr->nUnicode){
				lPoints = pFile->pField[i].dataField.pStr->wLen;
			} else {
				lDataLen = pFile->pField[i].dataField.pStr->wLen+1;
				lPoints = lDataLen/2;
			}
			// todo 1.  ﾕﾆｺｰﾄﾞﾌﾗｸﾞをｾｯﾄする
			nUnicode=pFile->pField[i].dataField.pStr->nUnicode;
			break;
		default :
			lPoints = 0;
			break;
		}
		/* 書込み処理実行（連続領域ならまとめてから書き込む） */
		if( lPoints > 0 ){

			// 2006.03.14	[NSV660]マルチベンダ対応(Siemens)
			// 三菱、Siemensはダブルワードの上位下位が逆
			BOOL bLittle = FALSE;
			if(pFile->pField[i].nFieldType == DBLOCK_FIELD_NUM){
				switch(pFile->pField[i].dataField.pNum->nDataType){
					case NUM_SEL_DINT:			/* 符号付き2ﾜｰﾄﾞ */
					case NUM_SEL_UDINT:			/* 符号なし2ﾜｰﾄﾞ */
					case NUM_SEL_REAL:			/* 実数 */
					case NUM_SEL_BCD2L:			/* BCD2ﾜｰﾄﾞ */
					case NUM_SEL_BCD1SL:		/* 符号付きBCD2ﾜｰﾄﾞ(F) */
					case NUM_SEL_BCD2SL:		/* 符号付きBCD2ﾜｰﾄﾞ(1) */
						bLittle = IPSSIsCPUBigEnd( pHandle, &pFile->pField[i].addressWrite );
						break;
					default:
						break;
				}
			}
			if( bLittle ){
				char cTemp[4];
				memcpy(cTemp, &pWriteData[lOff], 4);
				pWriteData[lOff + 0] = cTemp[2];
				pWriteData[lOff + 1] = cTemp[3];
				pWriteData[lOff + 2] = cTemp[0];
				pWriteData[lOff + 3] = cTemp[1];
			}
			if(DblkSetMemData(pHandle,pFile->pField[i].addressWrite,(short *)&pWriteData[lOff],
								lPoints,pFile->pField[i].nFieldType,pFile->pField[i].dataField.pNum->nDataType,0,&lSum,nUnicode) != 0) {
				return RET_DBLK_ERR_PLC;
			}

			lOff += (lPoints * sizeof(WORD) );
		}
	}
	/* 最後のフィールドのデータを書き込む */
	memset( &addrTemp, 0x00, sizeof(ADDRESS_NUM) );
	if(DblkSetMemData(pHandle,addrTemp,NULL,0,0,0,1,&lSum,nUnicode) != 0) {
		return RET_DBLK_ERR_PLC;
	}
	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 指定されたPTメモリからデータを読み出す (NSV62で新規作成)\n
 *
 * @param void 					*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:データブロック操作用情報 \n
 * @param void					*pReadData \n
 *			I:読み出したデータの格納バッファ \n
 *			  （保存に必要な容量が確保されていること） \n
 *
 * @return  0 : データ取得成功 \n
 * @return 16 : PTメモリ範囲異常\n
 *
 * @see DblkPtToCsv(), DblkPtTpPlc() \n
*/
short DblkGetOneRec( void *pHandle, PPANEL_DBLOCK_FILE pFile, PDBLK_CMDCTRL pCmdCtrl, void *pReadData )
{
	int				i;
	long			lOff;
	long			lPoints;
	void			*pVal;
	short			*pBuf;
	ADDRESS_NUM		addr;

	short			nData=0;
	long			lData=0;
	float			fData=0;

	/* パラメータチェック */
	if( (pHandle==NULL)  || (pFile==NULL) || 
		(pCmdCtrl==NULL) || (pReadData==NULL) ){ return -1; }

	/* アドレスと取得領域のポインタを取得 */
	addr = pCmdCtrl->addrPtMem;
	pBuf = (short *)pReadData;

	/* コメント分オフセットを移動する(CH単位) */
	if( pCmdCtrl->nRecComment ){		/* コメント有り */
		if( pFile->nRecordCommentFormat ){				/* Unicode */
			lOff = pFile->nRecordCommentNum;
		}else{											/* Multibyte */
			lOff = (pFile->nRecordCommentNum+1)/2;
		}
		pVal = (void *)pBuf;
		if(IPSSGetMemData(pHandle,&addr,pVal,lOff,0,INVALID_CHECK_PTMEM, false ) < 0) {
			return RET_DBLK_ERR_PTMEM;
		}
	}else{
		lOff = 0;
	}

	/* フィールド数分の読出し処理を行う */
	for(i=0;i<pFile->item.nFieldSize;i++){
		/* 32767オーバーチェック */
		if( (addr.data.localdevDev.xx5      <= 32767) &&
			(addr.data.localdevDev.xx5+lOff >  32767) ){
			return RET_DBLK_ERR_PTMEM;
		}

		switch(pFile->pField[i].nFieldType){
		/* 数値ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_NUM:
			switch(pFile->pField[i].dataField.pNum->nDataType){
			case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */
			case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */
			case NUM_SEL_BCD2:			/* BCD */
			case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */
			case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */
				lPoints = 1;
				break;
			case NUM_SEL_DINT:			/* 符号付き2ﾜｰﾄﾞ */
			case NUM_SEL_UDINT:			/* 符号なし2ﾜｰﾄﾞ */
			case NUM_SEL_REAL:			/* 実数 */
			case NUM_SEL_BCD2L:			/* BCD2ﾜｰﾄﾞ */
			case NUM_SEL_BCD1SL:		/* 符号付きBCD2ﾜｰﾄﾞ(F) */
			case NUM_SEL_BCD2SL:		/* 符号付きBCD2ﾜｰﾄﾞ(1) */
				lPoints = 2;
				break;
			default:
				return RET_DBLK_ERR_PLC;
			}
			/* 1ﾜｰﾄﾞか2ﾜｰﾄﾞか判定し格納する */
			if(lPoints==2) {
				/* 2ﾜｰﾄﾞの場合は、そのままLONG値として処理 */
				lData = 0;
				pVal = (void*)&lData;
				if(IPSSGetMemData(pHandle,&addr,pVal,lPoints,lOff,INVALID_CHECK_PTMEM, false ) < 0) {
					return RET_DBLK_ERR_PTMEM;
				}
#ifdef _LINUX
				/* LOW-HIGH逆にする */
				lData = ( (lData & 0x0000FFFF) << 16 ) | ( (lData & 0xFFFF0000) >> 16 );
#endif
				if(pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL){
					//==================================================================
					// NSV3 Porting:  to correct the display of numbers ending with .5/.0
					//===================================================================
#ifndef _LINUX
					memcpy((void *)&fData,(void *)&lData,sizeof(long));
#ifdef _LINUX
					_isnan_os9( &fData );
#endif
					memcpy((void *)&lData,(void *)&fData,sizeof(long));
#endif
				}
				memcpy(&pBuf[lOff],&lData,sizeof(long));
			} else {
				/* 1ﾜｰﾄﾞの場合は、そのままshort値として処理 */
				nData = 0;
				pVal = (void*)&nData;
				if(IPSSGetMemData(pHandle,&addr,pVal,lPoints,lOff, INVALID_CHECK_PTMEM, false ) < 0) {
					return RET_DBLK_ERR_PTMEM;
				}
				memcpy(&pBuf[lOff],&nData,sizeof(short));
			}
			break;
		/* 文字列ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_STR:
			if(pFile->pField[i].dataField.pStr->nUnicode){
				lPoints = pFile->pField[i].dataField.pStr->wLen;
			} else {
				lPoints = (pFile->pField[i].dataField.pStr->wLen+1)/2;
			}
			pVal = &pBuf[lOff];
			if(IPSSGetMemData(pHandle,&addr,pVal,lPoints,lOff, INVALID_CHECK_PTMEM, false ) < 0) {
				return RET_DBLK_ERR_PTMEM;
			}
			if(pFile->pField[i].dataField.pStr->nUnicode==0){
				if( pFile->pField[i].dataField.pStr->wLen % 2 ){
					pBuf[lOff + lPoints - 1] &= 0xFF00;
				}
			}
			break;
		default:
			break;
		}
		lOff += lPoints;	/* オフセット位置更新 */
	}

	/* 文字列ﾌｨｰﾙﾄﾞのﾏﾙﾁﾊﾞｲﾄ設定範囲をｴﾝﾃﾞｨｱﾝ変換する */
	DblkEndChgStrRec( pFile, pCmdCtrl->nRecComment, pBuf );

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 指定されたPTメモリにデータを書込む (NSV62で新規作成)\n
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param PDBLK_CMDCTRL			pCmdCtrl \n
 *			I:データブロック操作用情報 \n
 * @param void					*pWriteData \n
 *			I:書き込むデータの格納バッファ \n
 * @param short					nCmntWrite \n
 *			I:ﾚｺｰﾄﾞｺﾒﾝﾄ書き込み有無(0=書き込み無し、その他=書き込み有り) \n
 *
 * @return  0 : データ取得成功 \n
 * @return 16 : PTメモリ範囲異常\n
 *
 * @see DblkCsvToPt(), DblkPlcTpPt() \n
*/
short DblkSetOneRec( void *pHandle, PPANEL_DBLOCK_FILE pFile, PDBLK_CMDCTRL pCmdCtrl, void *pWriteData, short nCmntWrite )
{
	int				i;
	long			lOff;
	long			lPoints;
	void			*pVal;
	short			*pBuf;
	ADDRESS_NUM		addr;

	short			nData=0;
	long			lData=0;

	/* パラメータチェック */
	if( (pHandle==NULL)  || (pFile==NULL) ||
		(pCmdCtrl==NULL) || (pWriteData==NULL) ){ return -1; }

	/* アドレスとセットするデータのポインタを取得 */
	addr = pCmdCtrl->addrPtMem;
	pBuf = (short *)pWriteData;

	/* 文字列ﾌｨｰﾙﾄﾞのﾏﾙﾁﾊﾞｲﾄ設定範囲をｴﾝﾃﾞｨｱﾝ変換する */
	DblkEndChgStrRec( pFile, pCmdCtrl->nRecComment, pWriteData );

	/* コメント分オフセットを移動する(CH単位) */
	if( pCmdCtrl->nRecComment ){		/* コメント有り */
		if( pFile->nRecordCommentFormat ){				/* Unicode */
			lOff = pFile->nRecordCommentNum;
		}else{											/* Multibyte */
			lOff = (pFile->nRecordCommentNum+1)/2;
		}
		if( nCmntWrite ){
			pVal = (void *)pBuf;
			if(IPSSSetMemData(pHandle,&addr,pVal,lOff,0,INVALID_CHECK_PTMEM, false ) < 0) {
				return RET_DBLK_ERR_PTMEM;
			}
		}
	}else{
		lOff = 0;
	}

	/* フィールド数分の書込み処理を行う */
	for(i=0;i<pFile->item.nFieldSize;i++){
		switch(pFile->pField[i].nFieldType){
		/* 数値ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_NUM:
			switch(pFile->pField[i].dataField.pNum->nDataType){
			case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */
			case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */
			case NUM_SEL_BCD2:			/* BCD */
			case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */
			case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */
				lPoints = 1;
				break;
			case NUM_SEL_DINT:			/* 符号付き2ﾜｰﾄﾞ */
			case NUM_SEL_UDINT:			/* 符号なし2ﾜｰﾄﾞ */
			case NUM_SEL_REAL:			/* 実数 */
			case NUM_SEL_BCD2L:			/* BCD2ﾜｰﾄﾞ */
			case NUM_SEL_BCD1SL:		/* 符号付きBCD2ﾜｰﾄﾞ(F) */
			case NUM_SEL_BCD2SL:		/* 符号付きBCD2ﾜｰﾄﾞ(1) */
				lPoints = 2;
				break;
			default:
				return RET_DBLK_ERR_PLC;
			}
			/* 1ﾜｰﾄﾞか2ﾜｰﾄﾞか判定し格納する */
			if(lPoints==2) {
				/* 2ﾜｰﾄﾞの場合は、そのままLONG値として処理 */
				memcpy(&lData,&pBuf[lOff],sizeof(long));
#ifdef _LINUX
				/* LOW-HIGH逆にする */
				lData = ( (lData & 0x0000FFFF) << 16 ) | ( (lData & 0xFFFF0000) >> 16 );
#endif
				pVal = (void*)&lData;
			} else {
				/* 1ﾜｰﾄﾞの場合は、そのままINT値として処理 */
				memcpy(&nData,&pBuf[lOff],sizeof(short));
				pVal = (void*)&nData;
			}
			break;
		/* 文字列ﾌｨｰﾙﾄﾞ */
		case DBLOCK_FIELD_STR:
			if(pFile->pField[i].dataField.pStr->nUnicode){
				lPoints = pFile->pField[i].dataField.pStr->wLen;
			} else {
				lPoints = (pFile->pField[i].dataField.pStr->wLen+1)/2;
				if( pFile->pField[i].dataField.pStr->wLen % 2 ){
					pBuf[lOff + lPoints - 1] &= 0xFF00;
				}
			}
			pVal = &pBuf[lOff];
			break;
		default:
			break;
		}

		/* 32767オーバーチェック */
		if( (addr.data.localdevDev.xx5      <= 32767) &&
			(addr.data.localdevDev.xx5+lOff >  32767) ){
			return RET_DBLK_ERR_PTMEM;
		}

		if(IPSSSetMemData(pHandle,&addr,pVal,lPoints,lOff, INVALID_CHECK_PTMEM, false ) < 0) {
			return RET_DBLK_ERR_PTMEM;
		}
		lOff += lPoints;	/* オフセット位置更新 */
	}

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * CSV形式の文字列データをデータブロック設定に従い連続メモリ領域にセットする\n
 * (NSV62で新規作成)\n
 *
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param WCHAR					*pCsvData \n
 *			I:コピー元のCSVデータ \n
 * @param char					*pBuff \n
 *			I:コピー先のメモリポインタ \n
 * @param short					nComment
 *			I:コピー元データのコメントデータ有無（有=1、無=0）
 *
 * @return  0 : データ取得成功 \n
 * @return -1 : パラメータ異常\n
 *
 * @see DblkCsvToPlc(), DblkCsvToPt() \n
*/
short DblkCsvToMem( PPANEL_DBLOCK_FILE pFile, WCHAR *pCsvData, char *pBuf, short nComment )
{
	int		i,j;
	long	lOff;
	long	lDataLen;
	WCHAR	wWord[STRING_MAX_CHAR+1];
	WCHAR	wTemp[STRING_MAX_CHAR+1];
	char	cTemp[STRING_MAX_CHAR+1];
	char	*p;

	long	lHead=0;
#ifdef _LINUX                  // NSV3 Porting: for displaying correct max values
	long int lData;
#else
	long	lData=0;
#endif
	float	fData=0;
	double	dData=0;

	/* パラメータチェック */
	if( (pFile==NULL) || (pCsvData==NULL) || (pBuf==NULL) ){ return -1; }

	/* 改行チェック */
	if ( pCsvData[0]==0x000A && pCsvData[1]==0x0000 ){
		return -1;
	}
	if ( pCsvData[0] == 0x000A ){
		lHead = 1;
	}

	if( nComment ){		/* コメント有り(Byte単位) */
		/* CSV文字列から次の1要素を取得する */
		if(!GetOneWordW(pCsvData,&lHead,wWord)){
			memset( wWord, 0x00, sizeof(wWord) );
		}
		/* 文字ｺｰﾄﾞを確認し、ｺﾋﾟｰする */
		if( pFile->nRecordCommentFormat ){	/* Unicode */
			lOff = pFile->nRecordCommentNum*sizeof(WCHAR);
			memcpy(pBuf,wWord,lOff);
		}else{									/* Multibyte */
			lOff = pFile->nRecordCommentNum;
			if( pFile->nRecordCommentNum % 2 ){ lOff += 1; }
			WideCharToMultiByte(0, 0, wWord, -1, cTemp, STRING_MAX_CHAR, NULL, NULL );
			memcpy(pBuf,cTemp,lOff);
		}
	}else{
		lOff = 0;
	}

	/* フィールド数分繰り返し */
	for(i=0;i<pFile->item.nFieldSize;i++){
		/* CSV文字列から次の1要素を取得する */
		if(!GetOneWordW(pCsvData,&lHead,wWord)){
			memset( wWord, 0x00, sizeof(wWord) );
		}
		/* フィールド種別毎のCSV文字1要素から値を取得する */
		switch(pFile->pField[i].nFieldType){
		/* 数値フィールド */
		case DBLOCK_FIELD_NUM:
			for(j=0;j<(int)wcslen(wWord);j++){
				if(wWord[j] != ' ') break;
			}
			/* 実数の場合 */
			if(pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL){
				if(IsValue( pFile->pField[i].dataField.pNum->nDataType,(WCHAR*)&wWord[j]) == TRUE){
					WideCharToMultiByte( 0, 0, (WCHAR*)&wWord[j], -1, cTemp, sizeof(cTemp), NULL, NULL);
					dData = atof(cTemp);
					fData = (float)dData;		// floatにキャスト
				}else{
					fData = 0.0;
				}
				p = (char*)&fData;
//============================================================================
// [NSV3 Porting]	SWAP req for correct conversion of float
//============================================================================
#ifdef _LINUX
				WORD *p_temp = (WORD *)p;
				for(int j = 0;j<sizeof(float)/2;j+=2)
				{
					WORD temp = p_temp[j];
					p_temp[j] = p_temp[j+1];
					p_temp[j+1] = temp;
				}
#endif/*_LINUX*/
				lDataLen = sizeof(fData);
			}
			/* 整数の場合 */
			else {
				if( IsValue( pFile->pField[i].dataField.pNum->nDataType,(WCHAR*)&wWord[j]) == TRUE ){
					switch( pFile->pField[i].dataField.pNum->nDataType ){
					case NUM_SEL_UINT:
					case NUM_SEL_UDINT:
//========================================================================================
//  [NSV3 Porting] : changes for correct max values
//========================================================================================
#ifndef _LINUX
						WideCharToMultiByte( 0, 0, (WCHAR*)&wWord[j], -1, cTemp, sizeof(cTemp), NULL, NULL);  
//						lData = _atou(cTemp);	TODO:: To be ported
#else
                 // NSV3 Porting: for displaying correct max values
						lData = _wtoll((WCHAR*)&wWord[j]);		//[NSV3 Porting]: replacement for _atou()
#endif
						break;
					default:
						lData = _wtoi(&wWord[j]);
						break;
					}
				}else{
					lData = 0;
				}
				ConvNumFormat(0,pFile->pField[i].dataField.pNum->nDataType,&lData);
				switch(pFile->pField[i].dataField.pNum->nDataType){
				case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */
				case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */
				case NUM_SEL_BCD2:			/* BCD */
				case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */
				case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */
#ifdef CPU_BIGEND
					lData <<= 16;
#endif
					lDataLen = sizeof(short);
					break;
				default:
					lDataLen = sizeof(long);
//==============================================
// [NSV3 Porting]	SWAP req for Dblk
//==============================================
#ifdef _LINUX
					{
						lData = SWAPLONG(lData);
						short *lData_dmy = (short*)&lData;
						for(int i=0;i<2;i++)
							lData_dmy[i] = SWAPWORD(lData_dmy[i]);
					}
#endif/*_LINUX*/
					break;
				}

				p = (char*)&lData;
			}
			break;
		/* 文字列フィールド */
		case DBLOCK_FIELD_STR:
			if(pFile->pField[i].dataField.pStr->nUnicode){
				memset(wTemp,0,sizeof(wTemp));
				memcpy(wTemp,wWord,pFile->pField[i].dataField.pStr->wLen*sizeof(WCHAR));
				lDataLen = (pFile->pField[i].dataField.pStr->wLen)*sizeof(WCHAR);
				p = (char*)wTemp;
			}else{
				memset(cTemp,0,sizeof(cTemp));
				WideCharToMultiByte( 0, 0, wWord, -1, cTemp, STRING_MAX_CHAR, NULL, NULL );
//==============================================
// [NSV3 Porting]	SWAP req for Dblk
//==============================================
#ifdef _LINUX
				WCHAR *cTemp_dmy = (WCHAR*)cTemp;
				for(int i=0;cTemp_dmy[i] != 0;i++)
					cTemp_dmy[i] = SWAPWORD(cTemp_dmy[i]);
#endif/*_LINUX*/
				lDataLen = pFile->pField[i].dataField.pStr->wLen;
				cTemp[lDataLen] = 0x00;
				if( pFile->pField[i].dataField.pStr->wLen % 2 ){ lDataLen +=1; }
				p = (char*)cTemp;
			}
			break;
		default:
			lDataLen = 0;
			break;
		}
		/* 指定メモリ領域にコピー */
		if( lDataLen > 0 ){
			memcpy(&pBuf[lOff],p,lDataLen);
			lOff += lDataLen;
		}
	}

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 連続メモリ領域のデータをデータブロック設定に従いCSV形式の文字列データに変換する\n
 * (NSV62で新規作成)\n
 *
 * @param PPANEL_DBLOCK_FILE	pFile \n
 *			I:各グループのデータ \n
 * @param char					*pBuff \n
 *			I:コピー元のメモリポインタ \n
 * @param WCHAR					*pCsvData \n
 *			I:コピー先のCSVデータ \n
 * @param short					nComment
 *			I:コピー元データのコメントデータ有無（有=1、無=0）
 *
 * @return  0 : データ取得成功 \n
 * @return -1 : パラメータ異常\n
 *
 * @see DblkPlcToCsv(), DblkPtToCsv() \n
 *
 * @todo 1. [APT05-087] 改行コードを0x0Dのみで保存しているため,ビルダで正しく読み込めない件修正
*/
short DblkMemToCsv( PPANEL_DBLOCK_FILE pFile, char *pBuf, WCHAR *pCsvData, short nComment )
{
	int		i;
	long	lOff;
	long	lDataLen;
	WCHAR	wWord[STRING_MAX_CHAR+1];
	WCHAR	wTemp[STRING_MAX_CHAR+1];
	char	cTemp[STRING_MAX_CHAR+1];

	short	sData;
	WORD	wData;
	long	lData;
	float	fData;
//	double	fData;

	WCHAR	wFieldEnd[2] = { 0x002C, 0x0000 };
	//todo 1. 
	//WCHAR	wRetCode[3]  = { 0x000D, 0x0000, 0x0000 };
	WCHAR	wRetCode[3]  = { 0x000D, 0x000A, 0x0000 };
#ifndef _LINUX
	//wRetCode[0] = 0x000A;	/* Win版用改行コードをセット */
#endif

	/* パラメータチェック */
	if( (pFile==NULL) || (pCsvData==NULL) || (pBuf==NULL) ){ return -1; }

	/* レコードコメントが有れば取り出す */
	if( nComment ){
		if( pFile->nRecordCommentFormat ){	/* Unicode */
			lOff = pFile->nRecordCommentNum*sizeof(WCHAR);
			memcpy(wTemp,&pBuf[0],lOff);
			wTemp[lOff/sizeof(WCHAR)] = 0x0000;
		}else{								/* Multibyte */
			lOff = pFile->nRecordCommentNum;
			if( pFile->nRecordCommentNum % 2 ){ lOff += 1; }
			memcpy(cTemp,&pBuf[0],lOff);
			cTemp[lOff] = 0x00;
			//=======================================
			// NSV3 Porting : to resolve assertion
			//=======================================
#ifdef _LINUX 
			MultiByteToWideChar( 0, 1, cTemp, -1, wTemp, sizeof(wWord)/sizeof(WCHAR) + 1 );
#else
			MultiByteToWideChar( 0, 1, cTemp, -1, wTemp, sizeof(wWord)/sizeof(WCHAR) );
#endif
		}
		ConvCSVW(wTemp,wWord);
		wcscpy( pCsvData, wWord );
	}else{
		lOff = 0;
		pCsvData[0] = 0x0000;
	}

	/* フィールド数分繰り返し */
	/* メモリ上のデータをユニコード形式の文字列に変換してpCsvDataにコピーする */
	for(i=0;i<pFile->item.nFieldSize;i++){
		memset(wWord,0,sizeof(wWord));
		switch(pFile->pField[i].nFieldType){
		/* 数値フィールド */
		case DBLOCK_FIELD_NUM:
			if(pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_REAL){
//=======================================================================
// [NSV3 Porting]	SWAP req for correct conversion into float data type
//======================================================================
#ifdef _LINUX								// NSV3 Porting: .
				WORD *pBuf_temp = (WORD *)&pBuf[lOff];
				for(int j = 0;j<sizeof(float)/2;j+=2)
				{
					WORD temp = pBuf_temp[j];
					pBuf_temp[j] = pBuf_temp[j+1];
					pBuf_temp[j+1] = temp;
				}
#endif/*_LINUX*/
				memcpy(&fData,&pBuf[lOff],sizeof(float));

#ifdef _LINUX
				_isnan_os9(&fData );
#endif
				sprintf(cTemp,"%f",fData);
				MultiByteToWideChar( 0, 1, cTemp, -1, wWord, STRING_MAX_CHAR );
				lDataLen = sizeof(float);
			} else {
				WCHAR *pBuf_dmy = NULL;
				WCHAR temp;
				switch(pFile->pField[i].dataField.pNum->nDataType){
				case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */
				case NUM_SEL_BCD2:			/* BCD */
				case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */
				case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */
					memcpy(&wData,&pBuf[lOff],sizeof(WORD));
					lData = (long)wData;
					lDataLen = sizeof(WORD);
					break;
				case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */
					memcpy(&sData,&pBuf[lOff],sizeof(short));
					lData = (long)sData;
					lDataLen = sizeof(short);
					break;
				default:					/* 2ﾜｰﾄﾞﾃﾞｰﾀ */
#ifdef _LINUX
				pBuf_dmy = (short*)&pBuf[lOff];
				temp = pBuf_dmy[0];
				pBuf_dmy[0] = pBuf_dmy[1];
				pBuf_dmy[1] = temp;
#endif
					memcpy(&lData,&pBuf[lOff],sizeof(long));
					lDataLen = sizeof(long);
					break;
				}
				/* BCD値の場合はBINに変換する (BCDで[10]なら0x10を0x0Aに変換) */
				if(ConvNumFormat(1,pFile->pField[i].dataField.pNum->nDataType,&lData) < 0){
					/* BCD error */
					MultiByteToWideChar( 0, 1, (LPSTR)("\"\""), -1, wWord, STRING_MAX_CHAR );
				} else {
					/* UDINTの時はunsignedで処理する */
					if( pFile->pField[i].dataField.pNum->nDataType == NUM_SEL_UDINT ){
						sprintf(cTemp,"%lu",(unsigned long)lData);
					} else {
						sprintf(cTemp,"%ld",lData);
					}
					MultiByteToWideChar( 0, 1, cTemp, -1, wWord, STRING_MAX_CHAR );
				}
			}
			break;
		/* 文字列フィールド */
		case DBLOCK_FIELD_STR:
			if(pFile->pField[i].dataField.pStr->nUnicode){
				lDataLen = pFile->pField[i].dataField.pStr->wLen*sizeof(WCHAR);
				memcpy(wTemp,&pBuf[lOff],lDataLen);
				wTemp[lDataLen/sizeof(WCHAR)] = 0x0000;
			}else{
				lDataLen = pFile->pField[i].dataField.pStr->wLen;
				memcpy(cTemp,&pBuf[lOff],lDataLen);
				cTemp[lDataLen] = 0x00;
				if( lDataLen%2 ){ lDataLen += 1; }
//==========================================
// [NSV3 Porting]	swap required : Dblk
//==========================================
#ifdef _LINUX
				WCHAR *cTemp_dmy = (WCHAR*)cTemp;
				for(int i=0;cTemp_dmy[i] != 0;i++)
					cTemp_dmy[i] = SWAPWORD(cTemp_dmy[i]);
#endif/*_LINUX*/
				MultiByteToWideChar( 0, 1, cTemp, -1, wTemp, STRING_MAX_CHAR );
			}
			ConvCSVW(wTemp,wWord);
			break;
		default :
			break;
		}
		wcscat( pCsvData, wFieldEnd );		/* [,]をセット */
		wcscat( pCsvData, wWord );			/* フィールド値をコピー */
		lOff += lDataLen;
	}

	wcscat( pCsvData, wRetCode );			/* 改行コードをセット */
	return 0;
}
