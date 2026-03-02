// @(h) DBlkMemData.cpp 
/*
//
//	データブロックの連続フィールドが連続通信アドレスの場合の一括通信処理
//
*/

// 修正履歴
// 2004.07.26 新規作成

#include "runv3commoninclude.h"
#include <DBlock.h>
#include <DBlkRun.h>
#include "TagUtl.h"
#include "CFfuncs.h"

// 2006.02.22	[NSV660]マルチベンダ(Siemens)対応　不具合No.7対応
#include <host.h>
#define PANEL_RUN
#define MAX_MEMDATA_LEN		256		/* 256CHを一括Read･WriteのMAXサイズとする */

int GetCheckDataType( int nFieldType, int nNumType );
long GetMemNum( PADDRESS_NUM pAddr, long lSum );

///////////////////////////////////////////////////////////////////////////////
/**
 * 連続アドレスで通信最大数を超えていないか確認する \n
 * (通信するか、CH数加算かの確認用)\n
 *
 * @param ADDRESS_NUM	addrTemp \n
 * 			I:通信アドレス(元) \n
 * @param long			lSum \n
 *			I:現在の通信点数
 * @param ADDRESS_NUM	addr \n
 * 			I:通信アドレス(次) \n
 * @param long			lPoints \n
 *			I:要求された点数
 *
 * @return 0     : CH加算のみでOK \n
 * @return 0以外 : 前ﾌｨｰﾙﾄﾞまでの通信実施が必要 \n
 *              
 * @see DblkReadOneRec() \n 
 * @todo 1. 2013/09/06 [APT13-013] データブロックテーブルでエラーが発生する件、既存不具合修正
 *
 */
short ChkAddrType (
	ADDRESS_NUM		addrTemp,
	long			lSum,
	ADDRESS_NUM		addr,
	long			lPoints	)
{
	short			nRet=-1;

	/* ローカルデバイスの場合のみ有効 */
	if( (addrTemp.nType==TYPE_LOCAL || addrTemp.nType==TYPE_LOCALL ) &&
		(addr.nType    ==TYPE_LOCAL || addr.nType    ==TYPE_LOCALL ) ){
		//[NSV3 Porting]:: Struct LOCAL DEVICE is defined at two different places. Renamed one to LOCAL DEV.
		LOCAL_DEV	Local1;
		LOCAL_DEV	Local2;
		memcpy( &Local1, &addrTemp.data.localdevDev, sizeof(LOCAL_DEV) );
		memcpy( &Local2, &addr.data.localdevDev,     sizeof(LOCAL_DEV) );

// 2006.02.22	[NSV660]マルチベンダ(Siemens)対応　不具合No.7対応
		POMRON_DEVICE pOmDev;				/* オムロンデバイス			*/
		pOmDev = (POMRON_DEVICE)&Local2;
		HOST hostData;
		BOOL bByteDev = FALSE;
		WORD wDev;
		long lSumWork = lSum;
		if(ExtGetHostName(pOmDev->wHostID, &hostData)){
			if(hostData.wTarget == PLC_TYPE_SS7){
				wDev = (pOmDev->nDev << 5) | (pOmDev->nCmNo << 1) | (pOmDev->nSpare1);
				if((wDev == 41) || (wDev == 42) || (wDev == 43) || (wDev >= 46 && wDev <= 4140)){
					lSumWork *= 2;
				}
			}
		}

		if( (Local1.nNetworkFg == 0) &&						/* Index無し(元ｱﾄﾞﾚｽ)  */
			(Local2.nNetworkFg == 0) &&						/* Index無し(次ｱﾄﾞﾚｽ)  */
			(Local2.wStation == Local1.wStation) &&			/* HostIDが同じ        */
			(Local2.nDev     == Local1.nDev) &&				/* ﾃﾞﾊﾞｲｽ種別が同じ    */

// 2006.02.22	[NSV660]マルチベンダ(Siemens)対応　不具合No.7対応
//			(Local2.lAddress == Local1.lAddress + lSum) &&	/* ｱﾄﾞﾚｽが連続         */
			(Local2.lAddress == Local1.lAddress + lSumWork) &&	/* ｱﾄﾞﾚｽが連続         */

			(lSum + lPoints  <= MAX_MEMDATA_LEN) ){			/* 合計がMAXを超えない */
			nRet = 0;										/* 連続ｱﾄﾞﾚｽ!          */
		}
	}else if( IsTagDevice( addrTemp.nType ) && IsTagDevice( addr.nType ) ){
		TAG_DEVICE	Tag1;
		TAG_DEVICE	Tag2;
		memcpy( &Tag1, &addrTemp.data.localdevDev, sizeof(TAG_DEVICE) );
		memcpy( &Tag2, &addr.data.localdevDev,     sizeof(TAG_DEVICE) );
		
		// todo 2. 2013/09/06 [APT13-013] データブロックテーブルでエラーが発生する件、対策
		// OFFSET値は、通信点数でなくデータ数に変換する
		long lOffset = GetMemNum( &addr, lSum );
		
		if(	(Tag2.wHostID  == Tag1.wHostID) &&					/* HostIDが同じ        */
			(Tag2.dwKey    == Tag1.dwKey) &&					/* ﾃﾞﾊﾞｲｽ種別が同じ    */
			(Tag2.lListNo1 == Tag1.lListNo1 + lOffset ) &&		/* ｱﾄﾞﾚｽが連続         */
			(lSum + 1 <= MAX_MEMDATA_LEN) ){					/* 合計がMAXを超えない */
			nRet = 0;											/* 連続ｱﾄﾞﾚｽ!          */
		}
	}

	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * IPSSGetMemData/IPSSSetMemDataに送信するデータ数 を計算する \n
 *
 * @param PADDRESS_NUM	pAddr \n
 * 			I:通信アドレス \n
 * @param long			lSum \n
 *			I:通信点数
 *
 * @return 0     : IPSSGetMemData/IPSSSetMemDataに送信するデータ数 \n
 */
long GetMemNum( PADDRESS_NUM pAddr, long lSum )
{
	if( IsTagDevice( pAddr->nType ) ){
		if( IPSSIsLongAddressNum( pAddr ) ){
			return lSum/2;
		}else{
			return lSum;
		}
	}else{
		return lSum;
	}
}

///////////////////////////////////////////////////////////////////////////////
/**
 *  IPSSCheckDataTypeに渡すデータサイズを計算するDBLK専用関数\n
 *
 * @param void *pHandle \n
 *      	I:部品ハンドル\n
 * @param PADDRESS_NUM	pAddr \n
 * 			I:通信アドレス \n
 * @param short nFieldType \n
 * 			I:フィールド種別\n
 * @param long lPoints \n
 *			I:データサイズ
 *
 * @return データサイズ \n
 *
 * @note. 2013/09/27 [APT13-013] データブロックテーブルでエラーが発生する件、対策
 *        ※タグデバイスでLONGデバイスの場合は、点数に変換（１／２）
 * 		  ※タグデバイスでSTRING型の場合、バイト単位に変換する（×２）
 */
static long GetCheckMemNum( void *pHandle, PADDRESS_NUM	paddr,  short nFieldType, long lPoints )
{
#ifndef _LINUX
	char	tagName[MAX_CONTENTS_BYTE_SIZE]={0};				// タグ名を入れるためのbuffer
#endif
	long	lDataNum = GetMemNum( paddr, lPoints );				// IPSSGetMemData/IPSSSetMemDataに送信するデータ数に変換
	int		nDataType=0;										// タグのデータ型を入れるためのバッファ
	DWORD	dwArrayElementNum=0;								// タグが配列の要素数を入れるためのバッファ
	
	if( nFieldType == DBLOCK_FIELD_STR ) {
		// タグのデータタイプ取得
#ifdef _LINUX
		if( IPSSGetTagType(pHandle,paddr, nDataType, dwArrayElementNum)) {
#else
		if( IPSSGetTagNameAndType(pHandle, paddr, tagName,nDataType, dwArrayElementNum) ) {
#endif
			// STRING型の場合、データサイズは、文字数ではなくバイト単位で検査する必要があり2倍しておく
			// Multibyte設定の場合は上位でチャネル単位に変換されているので、ここでバイト単位に戻す
			if( IsStringType(nDataType) ) {
				lDataNum *= 2;
			}
		}
	}
	
	return lDataNum;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 指定アドレスから読出しを行う \n
 * 保存済みアドレス点数が1以上の場合はアドレスを比較し、同じであれば
 * アドレス点数の加算のみ行う
 * @param void *pHandle \n
 *      	I:部品ハンドル\n
 * @param ADDRESS_NUM addr \n
 * 			I:通信アドレス \n
 * @param short *pVal \n
 * 			I:受信バッファ\n
 * @param long lPoints \n
 * 			I:受信CH数\n
 * @param short nFieldType \n
 * 			I:フィールド種別\n
 * @param short nReadType \n
 * 			I:読出し方法(1:残りの通信処理実施、1以外:連続なら点数加算)\n
 * @param long *plSum \n
 * 			I/O:読出し合計CH数\n
 * @param short nUnicode \n
 * 			I:ﾕﾆｺｰﾄﾞﾌﾗｸﾞ(nFieldTypeがDBLOCK_FIELD_STRの場合のみ有効/未使用)
 *
 * @return  0 : データ取得成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 15 : 通信エラー\n
 *              
 * @see DblkReadOneRec() \n
 * @todo 1. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合、ｱﾄﾞﾚｽ+0の位置にﾊﾞｲﾄ数、ｱﾄﾞﾚｽ+1に文字列のﾃﾞｰﾀ取得する
 * @todo 2. 2013/09/06 [APT13-013] データブロックテーブルでエラーが発生する件、対策
 *
 */
short DblkGetMemData(
	void		*pHandle,
	ADDRESS_NUM	addr,
	short		*pVal,
	long		lPoints,
	short		nFieldType,
	short		nNumType,
	short		nReadType,
	long		*plSum,
	short		nUnicode)
{
	static ADDRESS_NUM		addrTemp;					/* 連続書込み時の先頭ｱﾄﾞﾚｽ */
	static short			*pValTemp;					/* ﾃﾞｰﾀﾌﾞﾛｯｸの1ﾚｺｰﾄﾞ分のﾃﾞｰﾀの先頭ﾎﾟｲﾝﾀ */
	static short			nSizeList[MAX_MEMDATA_LEN];	/* 数値ﾌｨｰﾙﾄﾞの書込みCH数情報ﾃｰﾌﾞﾙ */
	static short			nSaveFieldType=0;			/* ﾌｨｰﾙﾄﾞﾀｲﾌﾟ保持用 */
#ifdef _LINUX
	int						i;
	short					nWk;
#endif
	short					nCom = nReadType;			/* 通信実施ﾌﾗｸﾞ (1=通信実施、1以外=情報保存のみ) */
	BOOL					bSpecFlag = FALSE;			/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定フラグ(TRUE:STｱﾄﾞﾚｽ)

	/* パラメータチェック */
	if( (pHandle==NULL) || (plSum==NULL) ){
		return -1;
	}
	if( (*plSum<0) || (*plSum>MAX_MEMDATA_LEN) ){	/* 書込み合計CH数異常 */
		return -1;
	}

	if( IsTagDevice( addr.nType ) ){
		TAG_DEBUG_PRINT("DblkGetMemData Tag\n");
		// todo 2. 2013/09/06 [APT13-013] データブロックテーブルでエラーが発生する件、対策
		// IPSSCheckDataType関数へ渡すデータサイズは、タグでLONGデバイスは、要素数に変換
		// タグでSTRING型の場合、データサイズはバイト単位に変換
		long lDataNum = GetCheckMemNum( pHandle, &addr,  nFieldType, lPoints );
		short nRef = IPSSCheckDataType( pHandle, &addr, lDataNum, 0, GetCheckDataType( nFieldType, nNumType ) );
		if( nRef == FALSE ){
			IPSSConfirmDataTypeError( &addr );
			return -1;
		}
	}
	
	/* アドレス指定有り */
	if( nReadType != 1 ){
		if( *plSum > 0 ){		/* 既に通信アドレスを保存済み */
			/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
			if( nSaveFieldType == DBLOCK_FIELD_STR && IPSSCheckExistenceSTAdreess( pHandle, &addrTemp ) ) {
				/// DF1且つSTｱﾄﾞﾚｽの場合は、連続読出しできないためこの回で読む
				nCom = 1;
				bSpecFlag = TRUE;
			} else {
				/* 通信アドレスが連続か確認 */
				if( ChkAddrType( addrTemp, *plSum, addr, lPoints )==0 ){
					/// 連続ｱﾄﾞﾚｽなので加算する
					if( nFieldType==DBLOCK_FIELD_NUM ){
						nSizeList[*plSum] = (short)lPoints;
					}
					*plSum += lPoints;
				}
				/* 通信が必要な場合は保存分の通信を行う */
				else{
					/// 不連続ｱﾄﾞﾚｽなので通信を行う
					nCom = 1;
				}
			}
		}
	} else {
		/// todo 1. 最後のﾌｨｰﾙﾄﾞがDF1且つSTｱﾄﾞﾚｽかどうか判定
		if( nSaveFieldType == DBLOCK_FIELD_STR && IPSSCheckExistenceSTAdreess( pHandle, &addrTemp ) ) {
			/// DF1且つSTｱﾄﾞﾚｽの場合は、連続読出しできないためこの回で読む
			nCom = 1;
			bSpecFlag = TRUE;
		}
	}

	/* 通信実行の場合は読出し処理を行う */
	if( (nCom==1) && (*plSum>0) ){
		if( pValTemp == NULL ){ return -1; }
		/// todo 1. DF1且つSTｱﾄﾞﾚｽの場合、ﾊﾞｲﾄ数格納領域含めて読み出す
		if( bSpecFlag ) {
			char 	szStBuf[(STRING_MAX_CHAR+2)*2] = {0};
			WORD	nByte = 0;
			if(IPSSGetMemData(pHandle,&addrTemp,szStBuf,(*plSum+1),0, INVALID_CHECK, false ) < 0) {
				return RET_DBLK_ERR_PLC;
			}
			memcpy(&nByte,szStBuf,sizeof(WORD));
			if( nByte < ((*plSum-1)*2) ) {			// 格納ｻｲｽﾞが小さい場合
				memset(&szStBuf[2+nByte],0,2);		// 終端にNULL入れる(UNICODEの場合考慮)
			}
			memcpy(pValTemp,&szStBuf[2],(*plSum*2));
		} else {
			long nMemDataNum = GetMemNum( &addrTemp, *plSum );
			if(IPSSGetMemData(pHandle,&addrTemp,pValTemp,nMemDataNum,0, INVALID_CHECK, false ) < 0) {
				return RET_DBLK_ERR_PLC;
			}
		}
#ifdef _LINUX
		/* 数値ﾌｨｰﾙﾄﾞ2CHの場合はLOW-HIGH入れ替えする */
		for( i=0 ; i<*plSum ; i++ ){
			if( nSizeList[i] == 2 ){
				nWk           = pValTemp[i];
				pValTemp[i]   = pValTemp[i+1];
				pValTemp[i+1] = nWk;
				i++;
			}
		}
#endif /*LINUX*/
		/* アドレス設定有りなら合計CH数を0クリアする */
		if( nReadType != 1 ){
			*plSum = 0;
		}
	}

	/* 通信実行時又は初期化時は保存アドレスを初期化する */
	if( *plSum == 0 ){
		memset( nSizeList, 0x00, sizeof(nSizeList) );
		memcpy( &addrTemp, &addr, sizeof(ADDRESS_NUM) );
		pValTemp = pVal;
		if( nFieldType==DBLOCK_FIELD_NUM ){
			nSizeList[*plSum] = (short)lPoints;
		}
		*plSum = lPoints;
		nSaveFieldType=nFieldType;					// todo 1. ﾌｨｰﾙﾄﾞﾀｲﾌﾟ保存
	}

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 指定アドレスに書込みを行う \n
 * 保存済みアドレス点数が1以上の場合はアドレスを比較し、同じであれば
 * アドレス点数の加算のみ行う
 * @param void *pHandle \n
 *      	I:部品ハンドル\n
 * @param ADDRESS_NUM addr \n
 * 			I:通信アドレス \n
 * @param short *pVal \n
 * 			I:書込みデータ\n
 * @param long lPoints \n
 * 			I:書込みCH数\n
 * @param short nFieldType \n
 * 			I:フィールド種別 (0=数値, 1=文字) \n
 * @param short nWriteType \n
 * 			I:書込み方法 (1=残りの通信処理実施、1以外=連続なら点数加算)\n
 * @param long *plSum \n
 * 			I/O:書込み合計CH数 (初回呼び出し時は0で初期化されていること) \n
 * @param short nUnicode \n
 * 			I:ﾕﾆｺｰﾄﾞﾌﾗｸﾞ(nFieldTypeがDBLOCK_FIELD_STRの場合のみ有効)\n
 *			  1:ﾕﾆｺｰﾄﾞ/0:ﾏﾙﾁﾊﾞｲﾄｺｰﾄﾞ
 *
 * @return  0 : データ書込み成功 \n
 * @return -1 : パラメータ異常 \n
 * @return 15 : 通信エラー※NSV7より、通信ｴﾗｰ時0で返す。
 *              
 * @see DblkWriteOneRec() \n
 * @todo 1. 2007.06.25 [NSV700] 通信ｴﾗｰでも継続書き込むするように改善
 * @todo 2. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合、ｱﾄﾞﾚｽ+0の位置にﾊﾞｲﾄ数、ｱﾄﾞﾚｽ+1に文字列をｾｯﾄする
 * @todo 3. 2013/09/06 [APT13-013] データブロックテーブルでエラーが発生する件、対策
 *
 */
short DblkSetMemData(
	void		*pHandle,
	ADDRESS_NUM	addr,
	short		*pValSrc,
	long		lPoints,
	short		nFieldType,
	short		nNumType,
	short		nWriteType,
	long		*plSum,
	short		nUnicode)
{
	static ADDRESS_NUM		addrTemp;					/* 連続書込み時の先頭ｱﾄﾞﾚｽ */
	static short			*pValTemp;					/* ﾃﾞｰﾀﾌﾞﾛｯｸの1ﾚｺｰﾄﾞ分のﾃﾞｰﾀの先頭ﾎﾟｲﾝﾀ */
	static short			nSizeList[MAX_MEMDATA_LEN];	/* 数値ﾌｨｰﾙﾄﾞの書込みCH数情報ﾃｰﾌﾞﾙ */
	static short			nSaveFieldType=0;			/* ﾌｨｰﾙﾄﾞﾀｲﾌﾟ保持用 */
	static short			nSaveUnicode=0;				/* ﾕﾆｺｰﾄﾞﾌﾗｸﾞ保持用 */
	short					*pVal;						/* 実際の書込みﾃﾞｰﾀ用一時領域のﾎﾟｲﾝﾀ */
#ifdef _LINUX
	int						i;
	short					nWk;
#endif
	short					nCom = nWriteType;			/* 通信実施ﾌﾗｸﾞ (1=通信実施、1以外=情報保存のみ) */
	BOOL					bSpecFlag = FALSE;			/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定フラグ(TRUE:STｱﾄﾞﾚｽ)

	/* パラメータチェック */
	if( (pHandle==NULL) || (plSum==NULL) ){
		return -1;
	}
	if( (*plSum<0) || (*plSum>MAX_MEMDATA_LEN) ){	/* 書込み合計CH数異常 */
		return -1;
	}

	if( IsTagDevice( addr.nType ) ){
		TAG_DEBUG_PRINT("DblkSetMemData Tag\n");
		// todo 3. 2013/09/06 [APT13-013] データブロックテーブルでエラーが発生する件、対策
		// IPSSCheckDataType関数へ渡すデータサイズは、タグでLONGデバイスは、要素数に変換
		// タグでSTRING型の場合、データサイズはバイト単位に変換
		long lDataNum = GetCheckMemNum( pHandle, &addr,  nFieldType, lPoints );
		short nRef = IPSSCheckDataType( pHandle, &addr, lDataNum, 0, GetCheckDataType( nFieldType, nNumType ) );
		if( nRef == FALSE ){
			IPSSConfirmDataTypeError( &addr );
			return -1;
		}
	}
	
	/* アドレス指定有り */
	if( nWriteType != 1 ){
		if( *plSum > 0 ){		/* 既に通信アドレスを保存済み */
			/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
			if( nSaveFieldType == DBLOCK_FIELD_STR && IPSSCheckExistenceSTAdreess( pHandle, &addrTemp ) ) {
				/// DF1且つSTｱﾄﾞﾚｽの場合は、連続読出しできないためこの回で読む
				nCom = 1;
				*plSum += 1;			// 文字列ｻｲｽﾞ分読出し分加算
				bSpecFlag = TRUE;
			} else {
				/* 通信アドレスが連続か確認 */
				if( ChkAddrType( addrTemp, *plSum, addr, lPoints )==0 ){
					if( nFieldType==DBLOCK_FIELD_NUM ){
						nSizeList[*plSum] = (short)lPoints;
					}
					*plSum += lPoints;
				}
				/* 通信が必要な場合は保存分の通信を行う */
				else{
					nCom = 1;
				}
			}
		}
	} else {
		/// todo 1. 最後のﾌｨｰﾙﾄﾞがDF1且つSTｱﾄﾞﾚｽかどうか判定
		if( nSaveFieldType == DBLOCK_FIELD_STR && IPSSCheckExistenceSTAdreess( pHandle, &addrTemp ) ) {
			/// DF1且つSTｱﾄﾞﾚｽの場合は、連続読出しできないためこの回で読む
			nCom = 1;
			*plSum += 1;			// 文字列ｻｲｽﾞ分読出し分加算
			bSpecFlag = TRUE;
		}
	}

	/* 通信実行の場合は書込み処理を行う */
	if( (nCom==1) && (*plSum>0) ){
		if( pValTemp == NULL ){ return -1; }
		pVal = (short *)malloc( *plSum*sizeof(short) );
		if( pVal == NULL ){ return RET_DBLK_ERR_DRAM; }
		if( bSpecFlag ) {
			WORD nByte=0;
			/// 特別処理(DF1でSTｱﾄﾞﾚｽなので＋１ﾜｰﾄﾞ分書き込む)
			if( nSaveUnicode ) {
				nByte = (wcslen((WCHAR*)pValTemp)*2);
			} else {
				nByte = strlen((char *)pValTemp);
			}
			memcpy(pVal,&nByte,sizeof(WORD));			// ﾊﾞｲﾄ数格納
			memcpy(&pVal[1],pValTemp,nByte);			// 文字列格納
		} else {
			memcpy( pVal, pValTemp, *plSum*sizeof(short) );
		}
#ifdef _LINUX
		/* 数値ﾌｨｰﾙﾄﾞ2CHの場合はLOW-HIGH入れ替えする */
		for( i=0 ; i<*plSum ; i++ ){
			if( nSizeList[i] == 2 ){
				nWk       = pVal[i];
				pVal[i]   = pVal[i+1];
				pVal[i+1] = nWk;
				i++;
			}
		}
#endif /*LINUX*/

		long nMemDataNum = GetMemNum( &addrTemp, *plSum );
#ifdef COM_ERROR
		if(IPSSSetMemData(pHandle,&addrTemp,pVal,nMemDataNum,0, INVALID_CHECK, false ) < 0) {
			free( pVal );
			return RET_DBLK_ERR_PLC;
		}
#else
		/// todo 1. 書込み実施し、ｴﾗｰでも継続実施する。
		IPSSSetMemData(pHandle,&addrTemp,pVal, nMemDataNum,0, INVALID_CHECK, false );
#endif
		free( pVal );
		/* アドレス設定有りなら合計CH数を0クリアする */
		if( nWriteType != 1 ){
			*plSum = 0;
		}
	}

	/* 通信実行時又は初期化時は保存アドレスを初期化する */
	if( *plSum == 0 ){
		memset( nSizeList, 0x00, sizeof(nSizeList) );
		memcpy( &addrTemp, &addr, sizeof(ADDRESS_NUM) );
		pValTemp = pValSrc;
		if( nFieldType==DBLOCK_FIELD_NUM ){
			nSizeList[0] = (short)lPoints;			/* 一括書込み先頭が数値ﾌｨｰﾙﾄﾞであることを設定する */
		}
		*plSum = lPoints;
		nSaveFieldType=nFieldType;					// todo 1. ﾌｨｰﾙﾄﾞﾀｲﾌﾟ保存
		nSaveUnicode=nUnicode;						// todo 1. ﾕﾆｺｰﾄﾞﾌﾗｸﾞ保存
	}

	return 0;
}

int GetCheckDataType( int nFieldType, int nNumType )
{
	switch( nFieldType ){
	case DBLOCK_FIELD_NUM:
		switch( nNumType ){
			case NUM_SEL_INT:			/* 符号付きﾜｰﾄﾞ */
				return IPSS_NUM_SEL_INT;	//0
			case NUM_SEL_UINT:			/* 符号なしﾜｰﾄﾞ */
				return IPSS_NUM_SEL_UINT;	//1
			case NUM_SEL_BCD2:			/* BCD */
				return IPSS_NUM_SEL_BCD2;	//5
			case NUM_SEL_BCD1S:			/* 符号付きBCD(F) */
				return IPSS_NUM_SEL_BCD1S;	//7
			case NUM_SEL_BCD2S:			/* 符号付きBCD(1) */
				return IPSS_NUM_SEL_BCD2S;	//9
			case NUM_SEL_DINT:			/* 符号付き2ﾜｰﾄﾞ */
				return IPSS_NUM_SEL_DINT;	//2
			case NUM_SEL_UDINT:			/* 符号なし2ﾜｰﾄﾞ */
				return IPSS_NUM_SEL_UDINT;	//3
			case NUM_SEL_REAL:			/* 実数 */
				return IPSS_NUM_SEL_REAL;	//4
			case NUM_SEL_BCD2L:			/* BCD2ﾜｰﾄﾞ */
				return IPSS_NUM_SEL_BCD2L;	//6
			case NUM_SEL_BCD1SL:		/* 符号付きBCD2ﾜｰﾄﾞ(F) */
				return IPSS_NUM_SEL_BCD1SL;	//8
			case NUM_SEL_BCD2SL:		/* 符号付きBCD2ﾜｰﾄﾞ(1) */
				return IPSS_NUM_SEL_BCD2SL;	//10
			default:
				return ERROR_DATATYPE;
		}
		break;
	case DBLOCK_FIELD_STR:
		return CHECK_BYTE_CHANNEL;
	case DBLOCK_FIELDONOFF:
		return CHECK_BOOL;
	default:
		return ERROR_DATATYPE;
	}
	
	return ERROR_DATATYPE;
}

