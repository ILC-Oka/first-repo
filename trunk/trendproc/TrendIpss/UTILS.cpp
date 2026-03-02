// ============================================================================
// @(h) Util.cpp 	2004.01.26 S.Nakata

//	
// @(s) データログタスク専用ユーティリティAPI関数群
//	

// 修正履歴: 2004/01/26 新規

/*
#include "nsbs.h"
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <dlogrun.h>
#include "host.h"
#include "MultiVendor.h"

#include "TagListUse.h"
#include "TagUtl.h"
*/
#include "runv3commoninclude.h"
#include "dlogrun.h"
#include "TagCheck.h"
#include "TagUtl.h"
static int bLocalIndex;		// Local deviceのindex付きが有るか

// 2007.09.26 DF1対応
extern void* IPSSGetPlcAreaList(void *pHandle, WORD *pTotal);


/**
* NUM_NUM_RUNデータの値を取得する関数です。 \n
*
* @param PNUM_NUM_RUN pnumrV \n
*         I: 値を参照するNUM_NUM_RUNへのポインタ \n
* @param void *pvData \n
*         O: 値を格納するバッファ \n
*
* @return short 0以上:データ型(0:未設定) / -1:無効
*
* @see IPSSIsNumrData(),PNLIsNumDisp()
*
*/
short WINAPI PNLIsNumrData(PNUM_NUM_RUN pnumrV, void *pvData)
{
	ASSERT(pnumrV != NULL);
	ASSERT(pvData != NULL);
	
	size_t sizeData;
	
	if ( pnumrV->nValid == 0 )
		return(-1);					//	無効
	/* XXX */
	switch(pnumrV->nType)
	{
	case TYPE_NON :             //  型未決定 
		sizeData = 0;
		break;
	case TYPE_CHAR :            //  char型 
		sizeData = sizeof(CHAR);
		break;
	case TYPE_BYTE :            //  byte(unsigned char)型 
		sizeData = sizeof(BYTE);
		break;
	case TYPE_SHORT :           //  short型
		sizeData = sizeof(SHORT);
		break;
	case TYPE_WORD :            //  WORD(unsigned short)型
		sizeData = sizeof(WORD);
		break;
	case TYPE_LONG :            //  long型
		sizeData = sizeof(long);
		break;
	case TYPE_ULONG :           //  unsigned long型
		sizeData = sizeof(ULONG);
		break;
	case TYPE_LINT :            //  long long型
		sizeData = sizeof(LONGLONG);
		break;
	case TYPE_ULINT :           //  unsigned long long型
		sizeData = sizeof(ULONGLONG);
		break;
	case TYPE_FLOAT :           //  float型
		sizeData = sizeof(float);
		break;
	case TYPE_DOUBLE :          //  double型
		sizeData = sizeof(double);
		break;
	case TYPE_SB :              //  共有メモリSB
		sizeData = sizeof(WORD);
		break;
	case TYPE_SW :              //  共有メモリSW
		sizeData = sizeof(WORD);
		break;
	case TYPE_LOCAL :           //  ローカルデバイス
		sizeData = sizeof(WORD);
		break;
	case TYPE_LOCALL :          //  ローカルデバイス
		sizeData = sizeof(LONG);
		break;
	case TYPE_LOCALLL :          //  ローカルデバイス
		sizeData = sizeof(double);
		break;
	case TYPE_FILE :            //  ファイル
		sizeData = 0;
		break;
	case TYPE_TAGDEVICE: //  タグデバイス
		sizeData = sizeof(WORD);
		break;
	}
	if ( sizeData != 0 )
		memmove(pvData, &pnumrV->data.cData, sizeData);
	
	return((short)pnumrV->nType);
}

short SetNumNumRunWORD( int iRet, PNUM_NUM_RUN pnumrV, PPANEL_RUN_WINDOW pprwGlobal, WORD wTemp )
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	short nRet = 0;

	if ( iRet == 1 ){
		if ( pnumrV->nValid == 0 || wTemp != pnumrV->data.wData ){
			TAG_DEBUG_PRINT("SetNumNumRunWORD#1 %d\n", wTemp );
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		pnumrV->data.wData = wTemp;
	}else if( pprgGlobal->getmessagevalid() ){
		if ( pnumrV->nValid == 0 || pnumrV->data.wData != 0){
			TAG_DEBUG_PRINT("SetNumNumRunWORD#2\n");
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		pnumrV->data.wData = 0;
	}
#ifdef _LINUX
	else if(pprgGlobal->gettestmode() && iRet == -1){
		TAG_DEBUG_PRINT("SetNumNumRunWORD#3\n");
		nRet = 1;
		pnumrV->nValid = 1;
		pnumrV->data.wData = 0;
	}
#endif
	
	return nRet;
}

short SetNumNumRunLONG( int iRet, PNUM_NUM_RUN pnumrV, PPANEL_RUN_WINDOW pprwGlobal, LONG lTemp )
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	short nRet = 0;

	if ( iRet == 1 ){
		if ( pnumrV->nValid == 0 || lTemp != pnumrV->data.lData ){
			TAG_DEBUG_PRINT("SetNumNumRunLONG#1 %ld\n", lTemp );
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		pnumrV->data.lData = lTemp;
	}else if( pprgGlobal->getmessagevalid()  ){
		if ( pnumrV->nValid == 0 || pnumrV->data.lData != 0){
			TAG_DEBUG_PRINT("SetNumNumRunLONG#2\n");
			nRet = 1;		//	変化あり
		}
		pnumrV->nValid = 1;
		pnumrV->data.lData = 0;
	}
#ifdef _LINUX
	else if(pprgGlobal->gettestmode() && iRet == -1){
		TAG_DEBUG_PRINT("SetNumNumRunLONG#3\n");
		nRet = 1;
		pnumrV->nValid = 1;
		pnumrV->data.lData = 0;
	}
#endif
	
	return nRet;
}

// MODULE   : PNLSetNumData
// ABSTRACT : NUM_NUM_RUNデータに共有メモリ・ローカルデバイス値セット
// FUNCTION : 
// NOTE     : 
// RETURN   : 1:変化あり
//			  0:変化なし
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/**
* NUM_NUM_RUNデータに共有メモリ・ローカルデバイス値セットする関数です。\n
* 
* @param PADDRESS_NUM paddressV \n
*         I: 値の格納形式を参照するPADDRESS_NUMへのポインタ \n
* @param PNUM_NUM_RUN pnumrV \n
*         I: 値を参照するNUM_NUM_RUNへのポインタ \n
* @param PPANEL_RUN_WINDOW pprwGlobal \n
*         I:  PPANEL_RUN_WINDOW Global構造体のポインタ\n
* @param WORD wType \n
*         I: 格納形式がTYPE_NONの場合、それぞれデフォルトの形式をセットする \n
* @return short  1:変化あり/0:変化なし
*
* @todo 1.	2004.01.29 ﾃﾞｰﾀﾛｸﾞﾗﾝ専用に共有ﾒﾓﾘｹｰｽ削除
* @todo 2.	2007.09.27 Siemensでデータログの2ワードの動作がおかしい。\n
* @see 
* @note 
*/
short WINAPI PNLSetNumData(PADDRESS_NUM paddressV, PNUM_NUM_RUN pnumrV, 
						   PPANEL_RUN_WINDOW pprwGlobal, WORD wType)
{
	ASSERT(paddressV != NULL);
	ASSERT(pnumrV != NULL);
	ASSERT(pprwGlobal != NULL);
	
	int nPC = 0;					//	PCは0固定
	short nRet = 0;
	WORD wTemp;
	long lTemp;
	double dTemp;
	long lOff;
	int iRet,nDeviceType;
	int nCM;
	long lIndex;
	PPANEL_RUN_GLOBAL pprgGlobal;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	
	/* XXX */
	switch(paddressV->nType)
	{
	case TYPE_NON :             //  型未決定 
	case TYPE_CHAR :            //  char型 
	case TYPE_BYTE :            //  byte(unsigned char)型 
	case TYPE_SHORT :           //  short型
	case TYPE_WORD :            //  WORD(unsigned short)型
	case TYPE_LONG :            //  long型
	case TYPE_ULONG :           //  unsigned long型
	case TYPE_LINT :            //  long long型
	case TYPE_ULINT :           //  unsigned long long型
	case TYPE_FLOAT :           //  float型
	case TYPE_DOUBLE :          //  double型
		if ( pnumrV->nValid == 0 )
			nRet = 1;			//	変化あり
		pnumrV->nValid = 1;
		break;
	case TYPE_LOCAL :           //  ローカルデバイス
		nCM = 0;
		iRet = PNLGetLocalWord(pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &wTemp);
		nRet = SetNumNumRunWORD( iRet, pnumrV, pprwGlobal, wTemp );
		if ( wType == TYPE_NON ){
			pnumrV->nType = TYPE_WORD;
		}else{
			pnumrV->nType = wType;
		}
		break;
	case TYPE_LOCALL :          //  ローカルデバイス
		nCM = 0;
		iRet = PNLGetLocalLong( pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &lTemp);
#ifdef _LINUX /* OMRON PLC 対応 */
		
		if ( wType==TYPE_FLOAT || wType==TYPE_LONG || wType==TYPE_ULONG || wType == TYPE_NON){
			// todo 2. 2007.09.27 データログの2ワードアドレスが正しく動作しない
			// ダブルワードの上位下位が逆
			if( !PNLIsCPUBigEnd( pprgGlobal, paddressV ) ){
				// 上位ワード→下位ワードで処理する場合（リトルエンディアン）
				WORD	wl = LOWORD( lTemp );
				WORD	wh = HIWORD( lTemp );
				lTemp = ( wl << 16 | wh );
			}
		}
		
#endif /*OS9000*/
		nRet = SetNumNumRunLONG( iRet, pnumrV, pprwGlobal, lTemp );
		if ( wType == TYPE_NON ){
			pnumrV->nType = TYPE_LONG;
		}else{
			pnumrV->nType = wType;
		}
		break;
	case TYPE_LOCALLL :           //  ローカルデバイス
		break;
	case TYPE_TAGDEVICE: //  タグデバイス
	case TYPE_TAGDEVICE_BOOL:
	case TYPE_TAGDEVICE_BYTE:
	case TYPE_TAGDEVICE_WORD:
	case TYPE_TAGDEVICE_LONG:
	case TYPE_TAGDEVICE_LONGLONG:
		nCM = 0;
#ifdef NB_V1
		{
#endif
		nDeviceType = GetAddressNumDataType( paddressV->nType );
		switch( nDeviceType ){
		case TYPE_LONG:
			iRet = PNLGetLocalLong(pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &lTemp);
			// 上位ワード→下位ワードで処理する場合（リトルエンディアン）
//[NSV3 Porting] : Since current platform is in Little Endian not needed swap Planio:657
#ifndef _LINUX			
			WORD	wl = LOWORD( lTemp );
			WORD	wh = HIWORD( lTemp );
			lTemp = ( wl << 16 | wh );
#endif			
			nRet = SetNumNumRunLONG( iRet, pnumrV, pprwGlobal, lTemp );
			if ( wType == TYPE_NON ){
				pnumrV->nType = TYPE_LONG;
			}else{
				pnumrV->nType = wType;
			}
		case TYPE_LINT:
			break;
		default:
			iRet = PNLGetLocalWord(pprwGlobal, nPC, nCM, pnumrV->wLocalNum, &wTemp);
			nRet = SetNumNumRunWORD( iRet, pnumrV, pprwGlobal, wTemp );
			if ( wType == TYPE_NON ){
				pnumrV->nType = TYPE_WORD;
			}else{
				pnumrV->nType = wType;
			}
			break;
		}
#ifdef NB_V1
		}
#endif
		break;
	default:
		break;
	}
	return(nRet);
}


// MODULE   : PNLAdrCopy2NumDefault
// ABSTRACT : １部品のデータセット
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-30    普家浩文
// UPDATE   : none
void WINAPI PNLAdrCopy2NumDefault(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV,
														WORD *pwNum,short nDataValid)
{
	ASSERT(pnumrV != NULL);
	ASSERT(paddressV != NULL);
	ASSERT(pwNum != NULL);

	if( IsTagDevice( paddressV->nType) ){
		PNLAdrCopy2NumDefaultTagDevice( pnumrV, paddressV, pwNum, nDataValid );
	}else{
		PNLAdrCopy2NumDefaultLocal( pnumrV, paddressV, pwNum, nDataValid );
	}
}


/**
* NUM_NUM_RUN構造体に1部品のデフォルトデータをセットする関数です。\n
* 
* @param PNUM_NUM_RUN pnumrV \n
*         O: デフォルトアドレスを設定するNUM_NUM_RUN構造体
* @param PADDRESS_NUM paddressV \n
*         I: アドレス構造体
* @param WORD *pwNum \n
*         I: ローカルアドレス個数を返すバッファ
* @param short nDataValid \n
*         I: ローカルアドレス個数のみ数えるかどうか（1=個数のみ数える）
* @return なし
* @see 
* @note 
* @todo 1.	2012.01.20 画面切換高速化モード時、アラームの履歴csv保存で期待していない値が保存される
*/
void WINAPI PNLAdrCopy2NumDefaultLocal(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV,
								  WORD *pwNum,short nDataValid)
{
	ASSERT(pnumrV != NULL);
	ASSERT(paddressV != NULL);
	ASSERT(pwNum != NULL);
	
	if(nDataValid){		// 再計算時はローカルデバイスの個数を数えるのみ
		//	ローカルデバイス個数カウント
		if ( IPSSIsLocalAddress( paddressV->nType ) ){
			// 2006.01.30	[NSV660]nCmNoはマルチベンダ以外で使用不可
			//			(pwNum[paddressV->data.localdevDev.nCmNo])++;
			(pwNum[0])++;
			if(paddressV->data.localdevDev.bIndex) bLocalIndex = 1;
		}
		return;
	}
	if(	pnumrV->nInit != 1 ){						//	初期化済み
		if ( paddressV->nType == TYPE_NON )
		{
			//	型なしのときはデータをリセットしておく
			memset(pnumrV, 0, sizeof(NUM_NUM_RUN));
			pnumrV->nType = TYPE_NON;
			pnumrV->nValid = 0;						//	このデータはまだ無効
			pnumrV->nInit = 1;						//	初期化済み
		}
		else
		{
			//	その他はアドレスデータをコピー
			memcpy(pnumrV, paddressV, sizeof(NUM_NUM_RUN));
			pnumrV->nValid = 0;						//	このデータはまだ無効
			pnumrV->nInit = 1;						//	初期化済み
		}

		if ( paddressV->nType < TYPE_LOCAL ){
			pnumrV->nNum = 1;						//	定数
			pnumrV->nValid = 1;						//	このデータを有効にする。[NSV820]
		}
		else{
			// todo 1. 本体側と処理を合わせておく（ゴミが入っている）
			pnumrV->nNum = 0;						//	定数以外
			pnumrV->data.lData = 0;					//  0で初期化する。[NSV820]
		}
	}

	
	//	ローカルデバイス個数カウント
	if ( IPSSIsLocalAddress( paddressV->nType ) ){
		// 2006.01.30	[NSV660]nCmNoはマルチベンダ以外で使用不可
		//		(pwNum[paddressV->data.localdevDev.nCmNo])++;
		(pwNum[0])++;
		if(paddressV->data.localdevDev.bIndex) bLocalIndex = 1;
	}
}

// MODULE   : PNLAdrCopy2NumDefaultTagDevice
// ABSTRACT : １部品のデータセット
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 2008-03-6    植田
// UPDATE   : none
void WINAPI PNLAdrCopy2NumDefaultTagDevice(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV, WORD *pwNum,short nDataValid)
{
	if(nDataValid){		// 再計算時はローカルデバイスの個数を数えるのみ
		//	ローカルデバイス個数カウント
		(pwNum[0])++;
		return;
	}
	
	if(	pnumrV->nInit != 1 ){						//	初期化済み
		//	その他はアドレスデータをコピー
		memcpy(pnumrV, paddressV, sizeof(NUM_NUM_RUN));
		pnumrV->nValid = 0;						//	このデータはまだ無効
		pnumrV->nInit = 1;						//	初期化済み
	}

	//	ローカルデバイス個数カウント
	(pwNum[0])++;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
* PNLTimeMillisecond関数\n
* FILETIME構造体の引き算を行いミリ秒で返す関数です。\n
* 
* @param TIMESTAMP *ptsLast \n
*         I: 基準時間の構造体 \n
* @param TIMESTAMP *ptsNow \n
*         I: 経過時間の構造体 \n
*
* @return unsigned long 引き算の結果 結果はmsec単位 
*
* @note 
* @author	2007.07.29    S.Nakata
*
*/
#ifdef	_LINUX
long WINAPI PNLTimeMillisecond(TIMESTAMP *ptsLast, TIMESTAMP *ptsNow)
{
	time_t	tmLast	= 0;		/* 基準時間 */
	WORD	wLast	= 0;		/* 基準時間のティック値 */
	time_t	tmNow	= 0;		/* 現在時間 */
	WORD	wNow	= 0;		/* 現在のティック値 */
	long	lValue = 0;			/* 引き算計算用ワーク */
	
	ASSERT(ptsOne1 != NULL);
	ASSERT(ptsOne2 != NULL);
	
	/// 時刻を引いた後にチッック値を計算し値が循環することを防ぐ方法
	tmLast  = (time_t)ptsLast->time;
	wLast 	= (WORD)(ptsLast->tick& 0x0000FFFF);
	tmNow	= (time_t)ptsNow->time;
	wNow 	= (WORD)(ptsNow->tick& 0x0000FFFF);
	
	//printf("PNLTimeMillisecond (S) tmLast[%ld]wLast[%d],tmNow[%ld]wTick2[%d]->",tmLast,wLast,tmNow,wNow);
	lValue = tmNow-tmLast;			/// 経過時刻から基準時刻を引き、秒差を求める
	if(lValue<0){
		/// 異常値
		return 0;
	}
	/// 次にティック値の差を求める
	if( wLast <= wNow ) {
		lValue *= 1000;				/// 経過TICKが基準TICKより大きければ
		lValue += (wNow-wLast);		/// 秒を1000倍しTICK値の差分を足しこむ
	} else {
		if(lValue<1){
			/// 異常値
			return 0;
		}
		lValue = (lValue-1)*1000;	/// 経過TICKが基準TICKより小さければ
		lValue += ((wNow+1000)-wLast);	/// -1秒を1000倍しTICK値の差分を足しこむ
	}
	lValue &= 0x7FFFFFFF;			/// 念のため最上位ビットをマスクしておく。
	//printf("PNLTimeMillisecond (E) lValue[%ld]\n",lValue);
	return( lValue );
}
#else //_OS9000
__int64 WINAPI PNLTimeMillisecond(FILETIME *pftLast, FILETIME *pftNow)
{
	unsigned __int64 i64One1;
	unsigned __int64 i64One2;
	
	memmove(&i64One1, pftLast, sizeof(__int64));
	memmove(&i64One2, pftNow, sizeof(__int64));
	if ( i64One1 >= i64One2 )
		return((i64One1-i64One2)/10000);
	return((i64One2-i64One1)/10000);
}
#endif//_OS9000

//////////////////////////////////////////////////////////////////////////////
/**
 * 指定されたADRESS_NUMのデバイスから、
 * そのデバイスのエリアリスト位置を返す関数です。 \n
 *
 * @param	void *pHandle \n
 * 			I:部品ハンドル \n
 * @param	PADDRESS_NUM paddrNum \n
 * 			I:取得するデバイスのアドレス情報構造体 \n
 * @return	PAREA_LIST_FILE_DATA：指定されたデバイスのエリアリスト位置 
 *			NULL：見つからない、エラー\n
 *
 * @see		 \n
 * @note	2007.09.19 [NSV800] マルチベンダ対応 \n
 */
PAREA_LIST_FILE_DATA IPSSGetAreaListPosition( void* pHandle, POMRON_DEVICE pOmDev )
{
	int		i						= 0;	// ループカウンタ
	WORD	wTotal					= 0;	// エリアリスト数
	WORD	wDev					= 0;	// デバイス種別
	PAREA_LIST_FILE_DATA pAreaList = NULL;	// エリアリスト構造体へのポインタ
	HOST	HostData				= {0};
	
	ExtGetHostName( pOmDev->wHostID, &HostData );
	
	pAreaList = ( PAREA_LIST_FILE_DATA )IPSSGetPlcAreaList( pHandle, &wTotal );
	if( !pAreaList ) {
		return NULL;
	}

	// 指定されたデバイスのエリアリスト位置を検索する。
	for( i = 0; i < wTotal; i++, pAreaList++ ){
		if( HostData.wTarget != pAreaList->wPlcType ){
			continue;
		}
		// デバイス種別の取得
		// 三菱の拡張ファイルレジスタ
		if( IS_MEL_EX_REGISTER( HostData.wTarget ) && ( EX_REGISTER_START <= wDev && EX_REGISTER_END >= wDev ) ){
			wDev = EX_REGISTER_START;
		// Compoway
		}else if( ISCWAY( HostData.wTarget ) ){
			wDev = pOmDev->nDev >> 2;
		// Siemens
		}else if( ISSIEMENS( HostData.wTarget ) ){
			SIEMENS_DEVICE SiemensDev = {0};
			memcpy( ( void* )&SiemensDev, ( void* )pOmDev, sizeof( SIEMENS_DEVICE ) );
			wDev = SiemensDev.nDev;
		}else{
			wDev = pOmDev->nDev;
		}
		
		// デバイス種別が一致した場合、エリアリストから対象のアドレスが検索されたことになる。
		if( wDev == pAreaList->wAreaTypeID ){
			return pAreaList;
		}
	}
	
	return NULL;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * 指定されたADRESS_NUMのデバイスから、
 * そのデバイスのエリアリスト位置を返す関数です。 \n
 * 検索キーを指定し、そのキーに応じた検索処理を行ないます。\n
 * OMRON_DEVICE構造体が渡せない場合に使用する。\n
 *
 * @param	void *pHandle \n
 * 				I:部品ハンドル \n
 * @param	WORD nKeyType \n
 * 				I:検索するキーのタイプ
 * 					KEY_TYPE_DEVICE_KIND(0):デバイス種別(OMRON_DEVICEのnDev) 
 * 					KEY_TYPE_FINS_KIND(1):FINS種別
 * @param	WORD wTarget \n
 * 				I:ホスト機種番号 \n
 * @param	WORD nKey \n
 * 				I:エリアリスト内を検索するキー \n
 *
 * @return	PAREA_LIST_FILE_DATA：指定されたデバイスのエリアリスト位置 
 *			NULL：見つからない、エラー\n
 *
 * @see		 \n
 * @note	2007.09.19 [NSV800] マルチベンダ対応 \n
 */
PAREA_LIST_FILE_DATA IPSSGetAreaListPosition( void* pHandle, WORD nKeyType, WORD wTarget, WORD nKey )
{
	int		i						= 0;	// ループカウンタ
	WORD	wTotal					= 0;	// エリアリスト数
	WORD	wDev					= 0;	// デバイス種別
	PAREA_LIST_FILE_DATA pAreaList = NULL;	// エリアリスト構造体へのポインタ
	
	pAreaList = ( PAREA_LIST_FILE_DATA )IPSSGetPlcAreaList( pHandle, &wTotal );
	if( !pAreaList ) {
		return NULL;
	}
		
	// 指定されたデバイスのエリアリスト位置を検索する。
	for( i = 0; i < wTotal; i++, pAreaList++ ){
		if( wTarget != pAreaList->wPlcType ){
			continue;
		}
		
		// キーに応じて検索する対象を変更する。
		switch( nKeyType ){
		case KEY_TYPE_DEVICE_KIND:	// デバイス種別
			if( nKey == pAreaList->wAreaTypeID ){
				return pAreaList;
			}
			break;
		case KEY_TYPE_FINS_KIND:	// FINS種別
			if( nKey < FINS_KIND_WORD_TYPE ){	// 0x80以下ならビット種別
				if( nKey == pAreaList->FinsBitKind ){
					return pAreaList;
				}
			}else{
				if( nKey == pAreaList->FinsWordKind ){
					return pAreaList;
				}
			}
			break;
		default:
			break;
		}
	}
	
	return NULL;
}

/**
 * PNLCheckDataTypeの説明\n
 *																	 
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @param long lPoints \n
 *         I: モニタ点数 \n
 * @param long lOffset \n
 *         I: アドレス情報 \n
 * @param int nDataType \n
 *         I: 部品のデータ型 \n
 * @param bool nForcedCheck \n
 *         I: TYPE_TAGDEVICE_WORD/TYPE_TAGDEVICE_LONGの場合（すでに型チェックが完了した場合
 *            再度データ型チェックを行う。 \n
 * @return	bool 判定 true:OK false:NG
 *
 * (注意)CProc側にも同じものが存在するの注意:修正した場合もCProc側も同様に行う
 */
short PNLCheckDataType( PADDRESS_NUM paddressV, long lPoints, long lOffset, int nDataType, bool nForcedCheck )
{
	if( paddressV == NULL ){
		return TRUE;
	}

	TAG_DEBUG_PRINT("PNLCheckDataType nDataType lPoints(%d) lOffset(%d) nDataType(%d)\n", lPoints, lOffset, nDataType );
	if( nDataType == INVALID_CHECK || nDataType == INVALID_CHECK_PTMEM ){
		//確認しない
		return TRUE;
	}
	
	if( nForcedCheck == false
		&& ( paddressV->nType == TYPE_TAGDEVICE_BOOL
		  || paddressV->nType == TYPE_TAGDEVICE_BYTE
		  || paddressV->nType == TYPE_TAGDEVICE_WORD
		  || paddressV->nType == TYPE_TAGDEVICE_LONG
		  || paddressV->nType == TYPE_TAGDEVICE_LONGLONG ) ){
		//確認済み
		return TRUE;
	}

	PTAG_DEVICE pTagDev;
	pTagDev = ( PTAG_DEVICE )&(paddressV->data.localdevDev);
	TAG_DEBUG_PRINT("pTagDev:wHostID[%d] dwKey[%d] lListNo1[%d]\n", pTagDev->wHostID, pTagDev->dwKey, pTagDev->lListNo1 );
	
	//強制的にエラー処理を行う
	if( nDataType == ERROR_DATATYPE ){
		//エラー処理
		TAG_DEBUG_PRINT("PNLCheckDataType : Error#1 \n");

		pTagDev->lListNo1 = SetDataTypeCheckError( pTagDev->lListNo1 );
		return FALSE;
	}

	//配列要素の計算
	DWORD dwListNo = GetTagDeviceToListNo( (WORD)pTagDev->lListNo1, (WORD)pTagDev->lListNo2 );

	//すでにエラーになっているかを確認する。
	if( IsDataTypeCheckError( (DWORD)pTagDev->lListNo1 ) ){
		TAG_DEBUG_PRINT("PNLCheckDataType : Error#2 \n");
		return FALSE;
	}

	int nTagDataType = 0;
	int nType = 0;
	DWORD dwTagArrayNum = 0;

	g_TagListUse.FindTag( pTagDev->wHostID, pTagDev->dwKey, nTagDataType, dwTagArrayNum, nType );
	if( nType == KEY_NOTHING ){
		TAG_DEBUG_PRINT("PNLCheckDataType : KEY_NOTHING\n");
		return FALSE;
	}

	if( nDataType == CHECK_MACROSIZE ){//マクロ用
		//配列要素のオフセット計算を行う。
		dwListNo += lOffset;
		TAG_DEBUG_PRINT("PNLCheckDataType Comp Type Parts(%02x) Tag(%02x)\n", nDataType, nTagDataType );
		TAG_DEBUG_PRINT("PNLCheckDataType Comp Size Parts(%d) Tag(%d)\n", dwListNo, dwTagArrayNum );
		if( IsMacroDataSize( lPoints, dwListNo, nTagDataType, dwTagArrayNum ) ){
			paddressV->nType = GetTagDeviceType( nTagDataType );
			TAG_DEBUG_PRINT("IsMacroDataSize Comp    OK (%d) %d\n", nDataType, paddressV->nType );
			return TRUE;
		}
	}else{
		//配列要素のオフセット計算を行う。
		dwListNo += ( lOffset + ( lPoints - 1 ));	//lPointの最小は、1のため1を引く。
		TAG_DEBUG_PRINT("PNLCheckDataType Comp Type Parts(%02x) Tag(%02x)\n", nDataType, nTagDataType );
		TAG_DEBUG_PRINT("PNLCheckDataType Comp Size Parts(%d) Tag(%d)\n", dwListNo, dwTagArrayNum );
		if( IsDataTypeSize( nDataType, nTagDataType ) && CheckArraySize( dwListNo, nTagDataType, dwTagArrayNum ) ){
			paddressV->nType = GetTagDeviceType( nTagDataType );
			TAG_DEBUG_PRINT("IsDataTypeSize Comp    OK (%d) %d\n", nDataType, paddressV->nType );
			return TRUE;
		}
	}
	
	//エラー処理
	TAG_DEBUG_PRINT("PNLCheckDataType : Error#3 \n");
	pTagDev->lListNo1 = SetDataTypeCheckError( pTagDev->lListNo1 );

	return FALSE;
}

// MODULE   : PNLIsNumValid
// ABSTRACT : NUM_NUM_RUNデータの有効／無効を確認
// FUNCTION : 
// NOTE     : 
// RETURN   : 0:無効
//			  1:有効(設定なし)
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
//
// @note	:	[APT11-054] 修正箇所で必要なため追加
//
WORD WINAPI PNLIsNumValid(PNUM_NUM_RUN pnumrV)
{
	ASSERT(pnumrV != NULL);
	if ( pnumrV->nType == TYPE_NON )
		return(1);								//	設定なし
	if ( pnumrV->nValid == 1 )
		return(1);								//	有効
	return(0);									//	無効
}

