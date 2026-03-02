// ============================================================================
// @(h) LOCAL.cpp		   ver 1.01 ( '00.09.08 S.Nakata )
// @(h) LOCAL.cpp

//
// @(s) ローカルデバイス登録用変換
//
// 修正履歴: 00/09/08 一括処理の場合、すべてのポートが完全に受信完了後実行するように修正
// 修正履歴: 00/12/05 シグナルマスクを開放する処理修正

//////////////////////////////////////////////////////////////////////////////////////////////////
// インクルードファイル
//////////////////////////////////////////////////////////////////////////////////////////////////
#if 1
#define TRACE printf
#else
inline void TRACE(...){}
#endif

#include "IPSSCommonInclude.h"
#include "AptComDef.h"			/// 2002.12.04 add by S.Nakata */
#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
//====================================================
// [NSV3 Porting] <swap macro>
//====================================================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/
// NSV3 Porting: changes for bit and word flag
bool g_bit = true;
#ifdef _LINUX
//////////////////////////////////////////////////////////////////////////////////////////////////
// 外部変数定義
//////////////////////////////////////////////////////////////////////////////////////////////////
extern COMMON_DATA *wincmn;		/* 00/10/05 */
// 2006.06.06	[NSV6266A]イビデン対応
extern SHORT 	WINAPI VLA_TR1001( VOID );

//////////////////////////////////////////////////////////////////////////////////////////////////
// 外部関数定義
//////////////////////////////////////////////////////////////////////////////////////////////////
extern int PNLLDStringFromLDStruct(void *pHandle, PLOCAL_DEVICE pLocDev, _TCHAR *pszString );
///2006.09.19 NT互換標準化対応 ウインドウ制御エリアのアドレス追加
extern int PNLLDGetSystemMemoryAddress(void *pHandle, PADDRESS_NUM pLocAddNumSB, ULONG *ulSbExgFlag, PADDRESS_NUM pLoAddNumSW, ULONG *ulSwExgFlag, PADDRESS_NUM pLocAddNumSE );
extern int PNLLDNextSystemMemoryAddress(void *pHandle, PADDRESS_NUM pAddrNum );
/// 2007.09.27 対象アドレスのエリアリストの位置を取得
extern PAREA_LIST_FILE_DATA IPSSGetAreaListPosition( void* pHandle, POMRON_DEVICE pOmDev );
// 2007.11.14 ST判別用関数
extern BOOL WINAPI IPSSCheckExistenceSTAdreess( void* pHandle, PADDRESS_NUM pAddrNum );
// 2007.11.20 DF1 2ワードアドレス奇数位置判定用
extern short WINAPI IPSSGetDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum );
extern short WINAPI IPSSIsDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum );

#endif // _LINUX

short WINAPI GetTagDeviceString(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,
							  PADDRESS_NUM paddressV, long _nIndex, _TCHAR szBuf[STRING_MAX] );

/**
 * PNLAdr2Local(１部品のデータセット)
 * モニタ登録を行なう関数です。1ワード分のアドレスをモニタ登録します。\n
 * TYPE_LOCAL/TYPE_LOCALLとTYPE_TAGDEVICEを分岐する関数です。
 *
 * @param WORD* pwLocalNum \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 登録する先頭のアドレス情報 \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param ULONG* pulCount \n
 * 			O: モニタ登録数 \n
 * @param ULONG* pulSize \n
 * 			O: モニタ登録サイズ（バイト単位） \n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 * 			I: RUN共通外部変数 \n
 * @param PRECV_MON prmVal \n
 * 			O: CPROC送信用モニタ情報 \n
 * @param PENT_MON_HOST pemhLocal \n
 * 			O: CPROC送信用ホスト情報 \n
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @see		各部品からのモニタ登録処理（SetDeviceLocalなど）
 *
 */
void WINAPI PNLAdr2Local(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
						 ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal,
						 PRECV_MON prmVal, PENT_MON_HOST pemhLocal, int nDataType )
{
	if ( IsTagDevice( paddressV->nType ) ){
		//データ型チェックを行う。
		PNLCheckDataType( paddressV, 1, nDataType );
		PNLAdr2TagDevice( pwLocalNum, paddressV, nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, 0 );
	}else{
		PNLAdr2LocalAddress( pwLocalNum, paddressV, nCM,pulCount, pulSize, pprgGlobal, prmVal, pemhLocal );
	}
}

/**
 * PNLAdr2LocalEx(１部品のデータセット(先頭からのオフセット指定付き))
 * モニタ登録を行なう関数です。lOffsetで指定されたCH数分インデックスして登録します。\n
 * TYPE_LOCAL/TYPE_LOCALLとTYPE_TAGDEVICEを分岐する関数です。
 *
 * @param WORD* pwLocalNum \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 登録する先頭のアドレス情報 \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param ULONG* pulCount \n
 * 			O: モニタ登録数 \n
 * @param ULONG* pulSize \n
 * 			O: モニタ登録サイズ（バイト単位） \n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 * 			I: RUN共通外部変数 \n
 * @param PRECV_MON prmVal \n
 * 			O: CPROC送信用モニタ情報 \n
 * @param PENT_MON_HOST pemhLocal \n
 * 			O: CPROC送信用ホスト情報 \n
 * @param long lOffset \n
 * 			I: 先頭アドレスOFFSET値（0～CH単位） \n
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @see		各部品からのモニタ登録処理（SetDeviceLocalなど）
 */
void WINAPI PNLAdr2LocalEx( WORD* pwLocalNum, PADDRESS_NUM paddressV, int nCM,
						   ULONG* pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal,
						   PRECV_MON prmVal, PENT_MON_HOST pemhLocal,long lOffset, int nDataType)
{
	if ( IsTagDevice( paddressV->nType ) ){
		//データ型チェックを行う。
		PNLCheckDataType( paddressV, 1, lOffset, nDataType, true );
		PNLAdr2TagDevice( pwLocalNum, paddressV, nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, lOffset );
	}else{
		PNLAdr2LocalAddressEx( pwLocalNum, paddressV, nCM,pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, lOffset );
	}
}

/**
 * PNLAdr2LocalAddress(１部品のデータセット)
 * モニタ登録を行なう関数です。1ワード分のアドレスをモニタ登録します。\n
 *
 * @param WORD* pwLocalNum \n
*      		I/O: モニタ情報メモリのインデックス位置 \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 登録する先頭のアドレス情報 \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param ULONG* pulCount \n
 * 			O: モニタ登録数 \n
 * @param ULONG* pulSize \n
 * 			O: モニタ登録サイズ（バイト単位） \n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 * 			I: RUN共通外部変数 \n
 * @param PRECV_MON prmVal \n
 * 			O: CPROC送信用モニタ情報 \n
 * @param PENT_MON_HOST pemhLocal \n
 * 			O: CPROC送信用ホスト情報 \n
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @see		各部品からのモニタ登録処理（SetDeviceLocalなど）
 * @author	98-09-30    普家浩文
 *
 * @todo 1.	2004.11.16 [NSV6]通信性能改善(ﾎﾟｯﾌﾟｱｯﾌﾟ画面用ﾓﾆﾀかどうかのﾌﾗｸﾞ追加)
 * @todo 2.	2005.03.07 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応(procStruct2String,procStruct2StringIndexﾊﾟﾗﾒｰﾀ追加:ﾓﾆﾀ登録用)
 * @todo 3.	2007.11.20 [NSV700E] DF1 2ワードデバイス対応 奇数アドレスの場合、一つ前のアドレスも登録する。
 * @todo 4.	2008.08.28 [NSV810] 不要な初期化をやめてモニタ登録処理を高速化する
 * @todo 5.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる
 */

void WINAPI PNLAdr2LocalAddress(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
						 ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal,
						 PRECV_MON prmVal, PENT_MON_HOST pemhLocal)
{
	PNLLDSTRUCT2STRING procStruct2String = NULL;
	PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex = NULL;
	PANEL_USER_DLL pudData;
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&paddressV->data.localdevDev;
	PDF1_DEVICE pDF1Dev = ( PDF1_DEVICE )pOmDev;	// ホストデータ取得用 DF1用デバイス構造体
		
	ASSERT(pprgGlobal != NULL);

	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);

	ULONG ulSize	 = 0;
	WORD nType		 = 0;
	long nIndex		 = 0;	// todo 5.
	int nPC			 = 0;
	short nRet		 = 0;
	BOOL bBit		 = 0;
	
	ASSERT(paddressV != NULL);
	ASSERT(nCM >= 0);

	//	ローカルデバイス？
	if ( IPSSIsLocalAddress( paddressV->nType ) )
	{
		procStruct2String = pprgGlobal->getstruct2string(nCM);
		if ( procStruct2String == NULL )
			return;							//	変換関数なし

		switch( paddressV->nType ){
		case TYPE_LOCALL:
			//	long
			ulSize = 4;
			nType = TYPE_ULONG;
			break;
		case TYPE_LOCALLL:
			//	long long
			ulSize = 8;
			nType = TYPE_ULINT;
			break;
		default:
//		case TYPE_LOCAL:
			//	short
			ulSize = 2;
			nType = TYPE_WORD;
			break;
		}

		TAG_DEBUG_PRINT("PNLAdr2LocalAddress ulSize %d\n", ulSize );	
		TAG_DEBUG_PRINT("PNLAdr2LocalAddress nType %d\n", nType );
		
		ASSERT(pwLocalNum != NULL);
		ASSERT(pulCount != NULL);

		*pwLocalNum = (WORD)*pulCount;		//	デバイスアクセス番号
		*pulSize = *pulSize + ulSize;		//	受信サイズ
		
		// todo 3. 
		if( pOmDev->bBit ){
			// 2ワードアドレスの1ワード目（奇数アドレス）であった場合、
			// IPSSGetDF1DwordBit関数内でアドレスを-1しておき、2ワード読み出すためにワードアドレスとして登録する。
			nRet = IPSSGetDF1DwordBit( &pudData, paddressV );
			switch( nRet ){
			case TYPE_EVEN_NUMBER:
				// 一つ前のダミーアドレスはチャネルで登録
				pOmDev->bBit = FALSE;
				prmVal[*pulCount].nLow = TRUE;
				break;
				
			case TYPE_ODD_NUMBER:
				prmVal[*pulCount].nHigh = TRUE;
				break;
				
			default:
				prmVal[*pulCount].nLow = 0;
				prmVal[*pulCount].nHigh = 0;
				break;
			}
		}else{
			prmVal[*pulCount].nLow = 0;
			prmVal[*pulCount].nHigh = 0;
		}
		
		ASSERT(prmVal != NULL);
		ASSERT(pemhLocal != NULL);
		
		/// todo 4. [NSV810] 不要な初期化処理を行わないように移動
		_TCHAR szBuf[STRING_MAX] = {0};

		if(paddressV->data.localdevDev.bIndex){
			procStruct2StringIndex = pprgGlobal->getstruct2stringindex(nCM);
			 
			if( procStruct2StringIndex ){
				// index 付き local device名変換(todo 2. [NSV7])
				nIndex = PNLGetIndex(pprgGlobal,paddressV->data.localdevDev.nIndexNo, nPC);
				procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, nIndex, PNLLD_TYPE_COMM );
			} else {
				procStruct2String( &pudData, &paddressV->data.localdevDev, szBuf, PNLLD_TYPE_COMM );
			}
		} else {
			procStruct2String( &pudData, &paddressV->data.localdevDev, szBuf, PNLLD_TYPE_COMM );
		}
		
		pemhLocal[*pulCount].nLen = (WORD)ulSize;//	データ長(2=short 4=long)

		/// todo 1. [NSV603C]上位ﾘﾝｸ接続時の通信性能改善
		PPANEL_RUN_WINDOW pprwGlobal=pprgGlobal->getrunwindow();
		//printf("pprwGlobal->getwindowid()=%d\n",pprwGlobal->getwindowid());
		if(pprwGlobal->getwindowid() > 0){			// Popup window
			pemhLocal[*pulCount].nPopupAttr = 1;	// Popupの時１をセット
		} else {
			pemhLocal[*pulCount].nPopupAttr = 0;	//	予約
		}
		//	デバイス名はMBCS
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, pemhLocal[*pulCount].szHost, sizeof(pemhLocal[*pulCount].szHost), NULL, NULL);

		prmVal[*pulCount].nValid = 0;			//	未受信
		prmVal[*pulCount].nType = nType;		//	数値タイプ
		prmVal[*pulCount].dataRx.ulData = 0;	//	数値
		(*pulCount)++;							//	デバイス個数

		// 落としておいたフラグを元に戻す
		if( prmVal[*pulCount - 1].nLow ){
			pOmDev->bBit = TRUE;
		}
		
		// todo 3. 次のアドレスも登録しておく
		if( pOmDev->bBit ){
			if( IPSSIsDF1DwordBit( &pudData, paddressV ) ){
				// CH指定
				pprgGlobal->setWriteType( WRITE_TYPE_SYNC );
				// 次のアドレスを登録する
				if( prmVal[*pulCount - 1].nLow ){
					// ビット指定なので16オフセット
					PNLAdr2LocalEx( pwLocalNum, paddressV, nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, 16, INVALID_CHECK );
					// アドレスを元に戻しておく
					pDF1Dev->nElement += 1;
				}else{
					// NOP 偶数の場合は何もしない
				}

				pprgGlobal->setWriteType( WRITE_TYPE_NON );
			}
		}
	}
}

/**
 * PNLAdr2LocalAddressEx(１部品のデータセット(先頭からのオフセット指定付き))
 * モニタ登録を行なう関数です。lOffsetで指定されたCH数分インデックスして登録します。\n
 *
 * @param WORD* pwLocalNum \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 登録する先頭のアドレス情報 \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param ULONG* pulCount \n
 * 			O: モニタ登録数 \n
 * @param ULONG* pulSize \n
 * 			O: モニタ登録サイズ（バイト単位） \n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 * 			I: RUN共通外部変数 \n
 * @param PRECV_MON prmVal \n
 * 			O: CPROC送信用モニタ情報 \n
 * @param PENT_MON_HOST pemhLocal \n
 * 			O: CPROC送信用ホスト情報 \n
 * @param long lOffset \n
 * 			I: 先頭アドレスOFFSET値（0～CH単位） \n
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @see		各部品からのモニタ登録処理（SetDeviceLocalなど）
 * @author	00-07-01    K.Konomi
 *
 * @todo 1. 2005.03.07[NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応(procStruct2String,procStruct2StringIndexﾊﾟﾗﾒｰﾀ追加:ﾓﾆﾀ登録用)
 * @todo 2.	2007.11.14 [NSV700E] STインデックス対応 モニタ登録時はワード単位でインデックス計算する。
 * @todo 3.	2008.08.28 [NSV810] 不要な初期化をやめてモニタ登録処理を高速化する
 * @todo 4.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる
 */
void WINAPI PNLAdr2LocalAddressEx( WORD* pwLocalNum, PADDRESS_NUM paddressV, int nCM,
						   ULONG* pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal,
						   PRECV_MON prmVal, PENT_MON_HOST pemhLocal,long lOffset)
{
	PNLLDSTRUCT2STRING procStruct2String = NULL;
	PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex = NULL;
	PANEL_USER_DLL pudData;
	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);

	ULONG ulSize	 = 0;
	WORD nType		 = 0;
	long nIndex		 = 0;	// todo 4.
	int nPC			 = 0;

	// todo 2. DF1対応 各パラメータ用変数
	UINT nOrgAddr		= 0;		// 書き込む先頭のアドレスオフセット
	int nWord			= 0;		// ワード番号
	int nElement		= 0;		// エレメント番号
	int nBitPosition	= 0;		// ビット番号
	BOOL bDwordBit		= FALSE;

	ASSERT(paddressV != NULL);
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&paddressV->data.localdevDev;
	PDF1_DEVICE pDF1Dev = ( PDF1_DEVICE )pOmDev;	// ホストデータ取得用 DF1用デバイス構造体

	//	ローカルデバイス？
	if ( IPSSIsLocalAddress( paddressV->nType ) )
	{
		ASSERT((nCM <= MAX_CMID) && ( nCM >= 0 ));

		procStruct2String = pprgGlobal->getstruct2string(nCM);
		if ( procStruct2String == NULL ){
			return;							//	変換関数なし
		}

		// 2006.02.17	[NSV660]マルチベンダ(Siemens)対応
		// BYTEアドレスの連続指定対応
		HOST hostData = {0};
		WORD wDev = 0;

		if( ExtGetHostName( pOmDev->wHostID, &hostData ) ){
			if( hostData.wTarget == PLC_TYPE_SS7 ){
				// 2006.02.22	[NSV660]マルチベンダ(Siemens)対応　不具合No.6
				if( pOmDev->bBit == 0 ){
					wDev = ( pOmDev->nDev << 5 ) | ( pOmDev->nCmNo << 1 ) | ( pOmDev->nSpare1 );
					if( ( wDev == 41 ) || ( wDev == 42 ) || ( wDev == 43 ) || ( wDev >= 46 && wDev <= 4140 ) ){
						lOffset *= 2;
					}
				}
			}
		}

		switch( paddressV->nType ){
		case TYPE_LOCALL:
			//	long
			ulSize = 4;
			nType = TYPE_ULONG;

			// 2006.02.24	[NSV660]マルチベンダ(FX)対応
			if( hostData.wTarget == PLC_TYPE_MIFX ){
				if( pOmDev->nDev == 14 ){
					ulSize = 2;
				}
			}
			break;
		case TYPE_LOCALLL:
			//	long long
			ulSize = 8;
			nType = TYPE_ULINT;
			break;
		default:
//		case TYPE_LOCAL:
			//	short
			ulSize = 2;
			nType = TYPE_WORD;
			break;
		}

		ASSERT(pwLocalNum != NULL);
		ASSERT(pulCount != NULL);

		*pwLocalNum = (WORD)*pulCount;		//	デバイスアクセス番号
		*pulSize = *pulSize + ulSize;		//	受信サイズ
		
		/// todo 3. [NSV810] 不要な初期化処理を行わないように移動
		_TCHAR szBuf[STRING_MAX] = {0};

		if( paddressV->data.localdevDev.bIndex || lOffset != 0 ){
			procStruct2StringIndex = pprgGlobal->getstruct2stringindex( nCM );
			
			if( procStruct2StringIndex ){
				// index 付き local device名変換(todo 1. [NSV7])
				if( paddressV->data.localdevDev.bIndex ){
					nIndex = PNLGetIndex( pprgGlobal, paddressV->data.localdevDev.nIndexNo, nPC );
					
					// todo 2. STの場合、モニタ登録時にはワード単位で登録する
					if( IPSSCheckExistenceSTAdreess( &pudData, paddressV ) ){
						// 初回のインデックス以降はワード単位でインデックスする必要があるため、
						// インデックス値に応じた先頭アドレスを求め、それ以降をワード単位でインデックスできるようにする。
						nOrgAddr = pOmDev->lAddress;
						
						// 現在のインデックス値に応じた先頭アドレスの計算
						IPSSGetElementNumber( pOmDev, hostData.wTarget, nWord, nElement, nBitPosition );
						nElement += nIndex;
						IPSSSetElementNumber( pOmDev, hostData.wTarget, nWord, nElement, nBitPosition );

						// 先頭アドレスを設定したので、後はワード単位でオフセット
						pprgGlobal->setAddrIndexType( WRITE_TYPE_SYNC );
						procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, (short)(lOffset * ulSize / 2), PNLLD_TYPE_COMM );			//[NSV3 Porting]
						
						// アドレスの値を元に戻す
						pOmDev->lAddress = nOrgAddr;
						pprgGlobal->setAddrIndexType( WRITE_TYPE_NON );
					// ST以外の全てのアドレスの場合
					}else{
						procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, ( short )( nIndex + lOffset * ulSize / 2 ), PNLLD_TYPE_COMM );
					}
				} else {
					paddressV->data.localdevDev.bIndex = 1;
					
					// todo 2. STの場合、モニタ登録時にはワード単位で登録する
					if( IPSSCheckExistenceSTAdreess( &pudData, paddressV ) ){
						pprgGlobal->setAddrIndexType( WRITE_TYPE_SYNC );
					}
					procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, ( short )( lOffset * ulSize / 2 ), PNLLD_TYPE_COMM );
					paddressV->data.localdevDev.bIndex = 0;
					
					pprgGlobal->setAddrIndexType( WRITE_TYPE_NON );
				}
			} else {
				procStruct2String( &pudData, &paddressV->data.localdevDev, szBuf, PNLLD_TYPE_COMM );
			}
		} else {
			procStruct2String( &pudData, &paddressV->data.localdevDev, szBuf, PNLLD_TYPE_COMM );
		}
		
		pemhLocal[*pulCount].nLen = (WORD)ulSize;//	データ長(2=short 4=long)
		pemhLocal[*pulCount].nPopupAttr = 0;				//	予約
		
		//	デバイス名はMBCS
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, pemhLocal[*pulCount].szHost, sizeof(pemhLocal[*pulCount].szHost), NULL, NULL);

		prmVal[*pulCount].nValid = 0;			//	未受信
		prmVal[*pulCount].nType = nType;		//	数値タイプ
		prmVal[*pulCount].dataRx.ulData = 0;	//	数値
		(*pulCount)++;						//	デバイス個数
	}
}

/**
* PNLAdr2TagDevice(タグデバイス１部品のデータセット)
* モニタ登録を行なう関数です。1ワード分のアドレスをモニタ登録します。\n
*
* @param WORD* pwLocalNum \n
*      		I/O: モニタ情報メモリのインデックス位置 \n
* @param PADDRESS_NUM paddressV \n
* 			I: 登録する先頭のアドレス情報 \n
* @param int nCM \n
* 			I: CM番号（現状０固定） \n
* @param ULONG* pulCount \n
* 			O: モニタ登録数 \n
* @param ULONG* pulSize \n
* 			O: モニタ登録サイズ（バイト単位） \n
* @param PPANEL_RUN_GLOBAL pprgGlobal \n
* 			I: RUN共通外部変数 \n
* @param PRECV_MON prmVal \n
* 			O: CPROC送信用モニタ情報 \n
* @param PENT_MON_HOST pemhLocal \n
* 			O: CPROC送信用ホスト情報 \n
*
* @return long 0:正常終了 / -1:異常終了  \n
*
* @see		各部品からのモニタ登録処理（SetDeviceLocalなど）
* @author  植田
* @note		2008.03.25 [NSV800] CJ2/EIP対応 新規作成
*/
void WINAPI PNLAdr2TagDevice(WORD *pwLocalNum, 
							 PADDRESS_NUM paddressV, 
							 int nCM, 
							 ULONG *pulCount, 
							 ULONG *pulSize, 
							 PPANEL_RUN_GLOBAL pprgGlobal,
							 PRECV_MON prmVal, 
							 PENT_MON_HOST pemhLocal, 
							 long lOffset )
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(paddressV != NULL);
	ASSERT(nCM >= 0);
	ASSERT(pwLocalNum != NULL);
	ASSERT(pulCount != NULL);
	ASSERT(prmVal != NULL);
	ASSERT(pemhLocal != NULL);
	int nPC			 = 0;
	
	ULONG ulSize = GetAddressNumDataSize(paddressV->nType);
	TAG_DEBUG_PRINT("PNLAdr2TagDevice ulSize %d\n", ulSize );	
	WORD nType = GetAddressNumDataType(paddressV->nType);
	TAG_DEBUG_PRINT("PNLAdr2TagDevice nType %d\n", nType );

	*pwLocalNum = (WORD)*pulCount;		//	デバイスアクセス番号
	*pulSize = *pulSize + ulSize;		//	受信サイズ

	_TCHAR szBuf[STRING_MAX] = {0};
	short iRef = GetTagDeviceString( pprgGlobal, nPC, nCM, paddressV, (short)lOffset, szBuf );
	if( iRef == 0 ){
		return; //	変換関数なし
	}

	pemhLocal[*pulCount].nLen = (WORD)ulSize;//	データ長(2=short 4=long)

	/// todo 1. [NSV603C]上位ﾘﾝｸ接続時の通信性能改善
	PPANEL_RUN_WINDOW pprwGlobal=pprgGlobal->getrunwindow();
	if(pprwGlobal->getwindowid() > 0){			// Popup window
		pemhLocal[*pulCount].nPopupAttr = 1;	// Popupの時１をセット
	} else {
		pemhLocal[*pulCount].nPopupAttr = 0;	//	予約
	}
	//	デバイス名はMBCS
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,-1, pemhLocal[*pulCount].szHost,sizeof(pemhLocal[*pulCount].szHost), NULL, NULL);
	prmVal[*pulCount].nLow = 0;
	prmVal[*pulCount].nHigh = 0;
	prmVal[*pulCount].nValid = 0;			//	未受信
	prmVal[*pulCount].nType = nType;		//	数値タイプ
	prmVal[*pulCount].dataRx.ulData = 0;	//	数値
	(*pulCount)++;							//	デバイス個数
}


/**
 * PNLSetLocalDevice() \n
 * 登録用ローカルデバイスの設定を行う関数です.
 *
 * @param PPANEL_RUN_WINDOW	I:pprwGlobal	ウィンドウ別共有情報
 * @param PPANEL_DATA		I:ppdOrg		部品ヘッダ
 * @param int				I:nPC			PC No(常に0)
 * @param int				I:nCM			CM No(常に0)
 * @param PRECV_MON			I:prmVal		モニタデータ
 * @param ULONG				I:pulCount		登録デバイス数
 * @param ULONG				I:pulSize		データ長
 * @param PENT_MON_HOST		I:pemhLocal		ホスト情報
 * @param int				I:nMode			Page=1 / Frame=0
 * @return int 0:デバイス登録失敗 / 1:デバイス登録成功
 * @note 
 * @todo 3. 2005.02.14 [WinRun] テストラン クラス化
 *								ユーザ定義部品はサポート外のため、デバッグ未実施箇所有
 * @todo 2. 2005.03.21 [WinRun] ソース統合
 * @todo 1. 2005-03-14 [WinRun] テストモード処理移植
*/
int WINAPI PNLSetLocalDevice(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
							 int nPC, int nCM, PRECV_MON prmVal, ULONG *pulCount, ULONG *pulSize,
							 PENT_MON_HOST pemhLocal,int nMode, int nDataType )
{
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ
    PPANEL_USER_RUN ppnlUserRun;                //  ユーザ定義動画データ
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PANEL_USER_DLL pudData;
	long lRet;
	BOOL bRet;
	short sRet;
	int i;
	int iMax;
	int nModeFrame;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	WORD wPageMax; /* int wPageMax; */

	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);

	//	各部品毎にローカルデバイスセット
	pprgGlobal = pprwGlobal->getrunglobal();
	sRet = 0;
    pnlContents = ppdOrg->pnlContents;          //  動画毎の実データポインタ
	if(nMode == 0){			// Page 切り換え後はクリアし、Frame切り換え後はクリアしない
		/// APT02-007(1) 押下中の部品は選択中フラグを初期化しない
		if ( ppdOrg->cDownUp == 0 ){
			ppdOrg->nSelected = 0;					//	ランではマウスクリック
		}											//	イベント実行中フラグ
	}

	/// ローカルデバイスの登録処理に必要な情報をセットする
 	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprwGlobal->getrunglobal());
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());
	pudData.setcliInfo( nPC, nCM, prmVal, pulCount, pulSize, pemhLocal);

	/// 部品種別によるローカルデバイス登録実行
	switch (ppdOrg->wType)
	{
	case ACT_TABLE:				//  表動画
		ppnlTableRun = pnlContents.ppnlTableRun;

		//	表内部の部品表示
		iMax = (int)ppnlTableRun->nXCell *
			(int)ppnlTableRun->nYCell;
		pppdTemp = ppnlTableRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return(0);

		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ )
		{
			if ( pppdTemp[i] == NULL )
				break;
			PNLSetLocalDevice(pprwGlobal, pppdTemp[i], nPC, nCM,
							  prmVal, pulCount, pulSize, pemhLocal,nMode, nDataType );
		}
		break;
	case ACT_FRAME:				//  フレーム動画
		ppnlFrameRun = pnlContents.ppnlFrameRun;
		PNLAdr2Local(&ppnlFrameRun->numrPage.wLocalNum,      &ppnlFrameRun->addressPage,      nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_CHANNEL );
		PNLAdr2Local(&ppnlFrameRun->numrCtrlInput.wLocalNum, &ppnlFrameRun->addressCtrlInput, nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_BOOL );
		PNLAdr2Local(&ppnlFrameRun->numrCtrlDisp.wLocalNum,  &ppnlFrameRun->addressCtrlDisp,  nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_BOOL );

		/* NSV5:B接対(間接指定ではない時はA接扱い) */
		if( ppnlFrameRun->addressCtrlInput.nType < TYPE_LOCAL ){
			ppnlFrameRun->nIndirectInput = 0;
		}
		if( ppnlFrameRun->addressCtrlDisp.nType < TYPE_LOCAL ){
			ppnlFrameRun->nIndirectDisp = 0;
		}

		ppnlFrameRun->nEventParts=-1;			// 2003.10.02 イベント受取部品の配列番号保持用初期化

		//	デフォルト設定は表示ページ番号に関係なくおこなう --> 今のﾍﾟｰｼﾞだけにする
		if ( ppnlFrameRun->ppppnldataCell == NULL )
			return(0);
		//	表示ページ番号のローカルデバイスのみを登録  99/3/31
		if( pprgGlobal->gettestmode() ){
			wPage = 0;
			wPageMax = ppnlFrameRun->wPageMax;
		}else{
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			wPageMax = wPage+1;
			if ( wPage >= ppnlFrameRun->wPageMax ){
				//	範囲外
				break;							//	非表示
			}
		}
		nModeFrame = (ppdOrg->nChanged)? 0:nMode;	// 切り替えられたFrame内のselect flag=0にする
		for ( ; wPage < wPageMax ; wPage++ )
		{
			//	フレーム内部の部品
			iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL ){
				continue;
			}

			//	再帰呼出をする
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					break;
				PNLSetLocalDevice(pprwGlobal, pppdTemp[i], nPC, nCM,
								  prmVal, pulCount, pulSize, pemhLocal,nModeFrame, nDataType );
			}
		}

		break;
	case ACT_USER:				//  ユーザ定義動画
		ppnlUserRun = pnlContents.ppnlUserRun;
		PNLAdr2Local(&ppnlUserRun->numrCtrlDisp.wLocalNum, &ppnlUserRun->addressCtrlDisp, nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, nDataType );
		//	Ver.1.00A	[R121ユーザDLLイベントが呼ばれない件修正]
		PNLAdr2Local(&ppnlUserRun->numrCtrlInput.wLocalNum, &ppnlUserRun->addressCtrlInput, nCM, pulCount, pulSize, pprgGlobal, prmVal, pemhLocal, nDataType );
		PNLDispUserEntry(pprgGlobal, pprgGlobal->getdllinfo(),
						 (char *)ppdOrg->pnlContents.ppnlUser->szLibName, ppdOrg, NULL, NULL, 0, 0, &pudData);
		break;
	case ACT_TABLE_USER:		//  表USER動画
		ppnlTableUserRun = pnlContents.ppnlTableUserRun;

		//	表内部の部品表示
		iMax = (int)ppnlTableUserRun->nXCell *
			(int)ppnlTableUserRun->nYCell;
		pppdTemp = ppnlTableUserRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return(0);

		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ )
		{
			if ( pppdTemp[i] == NULL )
				break;
			PNLSetLocalDevice(pprwGlobal, pppdTemp[i], nPC, nCM, prmVal, pulCount, pulSize, pemhLocal,nMode, nDataType );
		}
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
	default:			// 部品のローカルデバイス登録
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
		if( pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnCommand != NULL ){
			bRet = pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnCommand( &pudData, IPPI_COMMAND_SET_DEVICE_LOCAL, NULL, &lRet);
		}
		break;
	}

	return(1);
}



///////////////////////////////////////////////////////////////////////////////
/**
 * PNLSetLocalDeviceAll()
 * ローカルデバイスを設定する関数です \n
 * ベース画面設定：画面部品＋常時ログ＋フリッカ＋表示中データログ＋アラーム＋データブロック＋SB/SW
 * PopUp 画面設定：＋画面部品＋フリッカ（Popup画面表示時、ベースに追加設定する）
 * @param PPANEL_RUN_WINDOW  pprwGlobal \n
 *         I: 画面用GLOBAL構造体のﾎﾟｲﾝﾀ
 * @param int nPC \n
 *         I: PC番号
 * @param int nCM \n
 *         I: CM番号
 * @param PRECV_MON prmVal \n
 *         I: モニタ受信用構造体のポインタ
 * @param ULONG *pulSize \n
 *         I: モニタ登録サイズを返すポインタ
 * @param PENT_MON_HOST pemhLocal \n
 *         I: モニタ登録用構造体のﾎﾟﾝﾀ
 * @param int nMode \n
 *         I: 呼び出しモード(0:画面切換/1:ﾌﾚｰﾑ切換)
 *
 * @return int 1:正常終了
 * @todo 1. 2004.01.30 NSV6:本体では常時ﾛｸﾞのｱﾄﾞﾚｽを登録しない
 * @todo 2. 2004.08.03 NSV6.1(YKK対応):ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ用ﾓﾆﾀ登録処理追加
 * @todo 3. 2004.11.16 NSV603C:通信性能改善(SB/SWﾓﾆﾀをﾗﾝで実施)
 * @todo 4. 2005.03.15 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
 * @todo 5. 2006.06.01 [NSV6266]イビデン対応
 * @todo 6.	2006.09.19 [NSV670]NT互換標準化対応 ウインドウ制御エリアのアドレス追加
 * @todo 7. 2007.10.02 [NSV700A]日本電産ｷｮｰﾘ向けｽｸﾘｰﾝｾｰﾊﾞ間接指定対応
 * @todo 8. 2007.12.21 [NSV710]日本電産ｷｮｰﾘ向けﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定対応
 * @todo 9. 2008.07.16 [NSV810]NS15ﾌｧﾝｸｼｮﾝｷｰ用設定ｱﾄﾞﾚｽの初期化処理追加
 * @todo 10. 2008.11.03 [NSV820]日圧向け個別対応
 * @todo 10. 2008.12.19 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応
 *
 * @see PNLStartMonitor() 
 * @note 2003.10.17 表示中のみﾛｷﾞﾝｸﾞするデータログの登録がﾎﾟｯﾌﾟｱｯﾌﾟ表示時、ﾍﾞｰｽで登録されるためﾃﾞﾊﾞｲｽ点数をその分\n
 *                  加算しておくようにする。
 *
 */
int WINAPI PNLSetLocalDeviceAll(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM,
								PRECV_MON prmVal, ULONG *pulSize, PENT_MON_HOST pemhLocal,int nMode)
{
	PPANEL_DATA *pppdTemp = NULL;
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	PPANEL_BLINK ppnlBlink = NULL;            //  フリッカデータ
	PNUM_NUM_RUN pnnrTemp = NULL;
	int i = 0;
	ULONG ulCount = 0;

	ASSERT(pprwGlobal != NULL);

	pppdTemp = pprwGlobal->getpdpage();

	pprgGlobal = pprwGlobal->getrunglobal();
	if( !pprgGlobal ){
		return 0;
	}
	pprgGlobal->setrunwindow(pprwGlobal);

	for(i=0;i<pprwGlobal->getwindowid();i++){
		if(pprgGlobal->getchildrunwindow(i)){
			ulCount += pprgGlobal->getchildrunwindow(i)->getlocaldevnum(nCM);
		}
	}

	/// todo 4. [NSV7]NSJ対応:ﾓﾆﾀﾌﾗｸﾞがONのものだけ監視
	int nInfo =PNLGetBackGroundMonitor(pprgGlobal, pprwGlobal->getcrntpage());

	/// NSV6:本体では登録しない
	if(pprgGlobal->istrendset() && (nInfo&DLOG_MONITOR_FALG)){
		PANEL_USER_DLL pudData;
		memset(&pudData,0,sizeof(pudData));
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		pudData.setcliInfo( nPC, nCM, prmVal, &ulCount, pulSize, pemhLocal);
#ifndef _LINUX
		if( i==0 ) {				/* 常にログするTrendを登録 */
			pprgGlobal->trendset(&pudData, 0);
		}
#endif
		/// todo 2004.12.08 下から移動画面表示中のみログするTrendを登録
		/// 表示中ログするTrendを登録
		pprgGlobal->trendset(&pudData, 2);
	}

	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp == NULL )	break;
		if ( pppdTemp[i] == NULL ) break;
		PNLSetLocalDevice(pprwGlobal, pppdTemp[i], nPC, nCM, prmVal, &ulCount, pulSize, pemhLocal,nMode, INVALID_CHECK );
	}
		
	//	フリッカ用
	ppnlBlink = pprwGlobal->getpfgpage()->pnlBlink;     //  フリッカアドレス
	pnnrTemp = pprwGlobal->getblink();					//	フリッカデータ
	for ( i = 0 ; i < BLINK_NUM ; i++ )
	{
		PNLAdr2Local(&pnnrTemp[i].wLocalNum, &ppnlBlink[i].addressCtrlDisp, nCM, &ulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_BOOL );
	}

#ifdef _LINUX
	/* 00/05/18 add (S) システムメニュー画面表示中は、うらで通信しない仕様！！ */
// 2006.06.01	todo 5.
	BOOL bEntry = FALSE;
	if( pprgGlobal->getsbswinit() == 1 && VLA_TR1001() == NO_ERROR
	|| pprgGlobal->getNexTSPLCCheck() == 1 && VLA_TR1001() == NO_ERROR ){
		if (pprgGlobal->getrunwindow()->getcrntpage() <= IDOL_PANEL_NO ) {
			bEntry = TRUE;
		}
	}else{
		if (pprgGlobal->getrunwindow()->getcrntpage() < IDOL_PANEL_NO ) {
			bEntry = TRUE;
		}
	}
	if(bEntry == TRUE){
#endif /* _LINUX */
		if(pprwGlobal->getwindowid()>0) {
			return(1);					// PopUp画面は、以降処理しない
		}

		// 2003.10.17 ﾎﾟｯﾌﾟｱｯﾌﾟ画面が表示されると登録順序が崩れるため、先にSB/SWの登録を行う
		//	(誤)  DefaultData登録|LocalDevice登録
		//        Base    PopUp ⇒ Base   PopUp
		// Parts   40      20       40	  20
		// Trend    0       4	    4     0		※ｺｺでTrendを登録するParts+SB/SWの順番が崩れる
		// SB/SW    1       0	    1     0
		// (対策) Base画面のLocalﾃﾞﾊﾞｲｽ数にTrend分足しておき、ﾎﾟｯﾌﾟｱｯﾌﾟ画面はTrend分ずらして登録する
	
		PANEL_USER_DLL pudData;
		memset(&pudData,0,sizeof(pudData));
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		pudData.setcliInfo( nPC, nCM, prmVal, &ulCount, pulSize, pemhLocal);
		
		if( pprgGlobal->isalarmset() && (nInfo&ALARM_MONITOR_FALG) ){
			pprgGlobal->alarmset(&pudData, 0, 1);
		}
		
		if( pprgGlobal->isdblockset() && (nInfo&DBLK_MONITOR_FALG) ){
			pprgGlobal->dblockset(&pudData, 0);
		}
		
		/// todo 2. NSV6.1 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ用ﾓﾆﾀ登録処理追加
		if( (nInfo&PTRG_MONITOR_FALG) ){
			PNLSetProjectMacro(&pudData, 0 );
		}

		/// todo 3. [NSV603C]通信性能改善(SB/SWのモニタ登録)
		if( (nInfo&SBSW_MONITOR_FALG) ){
			ADDRESS_NUM addrDefaultSB = {0};
			ADDRESS_NUM addrDefaultSW = {0};
			ADDRESS_NUM addrDefaultSE = {0};///< todo 6. 2006.09.19 [NSV670] NT互換標準化  ウインドウ制御エリアのアドレス追加
			
			WORD 		wDefaultSBNum,wDefaultSWNum,wDefaultSENum;
			ULONG		ulSbExgFlag,ulSwExgFlag[2];
			
			int nCnt=PNLLDGetSystemMemoryAddress(	&pudData,
													&addrDefaultSB,
													&ulSbExgFlag,
													&addrDefaultSW,
													ulSwExgFlag,
													&addrDefaultSE );
			
			/// For debug start
			/*
			POMRON_DEVICE	pomdevsb = ( POMRON_DEVICE )&addrDefaultSB.data.localdevDev;
			POMRON_DEVICE	pomdevsw = ( POMRON_DEVICE )&addrDefaultSW.data.localdevDev;
			POMRON_DEVICE	pomdevse = ( POMRON_DEVICE )&addrDefaultSE.data.localdevDev;
			printf("Monitor  wHostID[%d],nDev[0x%X],lAddress[%d]\n",pomdevsb->wHostID,pomdevsb->nDev,pomdevsb->lAddress);
			printf("Monitor  wHostID[%d],nDev[0x%X],lAddress[%d]\n",pomdevsw->wHostID,pomdevsw->nDev,pomdevsw->lAddress);
			printf("Monitor  wHostID[%d],nDev[0x%X],lAddress[%d]\n",pomdevse->wHostID,pomdevse->nDev,pomdevse->lAddress);
			*/
			///For debug end
		
			if ( nCnt > 0 ) {
				///$SB
				for( i=0; i<PANEL_SYSCB_OM_AREA; i++ ) {
					if( ulSbExgFlag&(1<<i) ) {			// SB用登録
						PNLAdr2Local(&wDefaultSBNum, &addrDefaultSB, nCM, &ulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_BOOL );

						//NSV850 NEX-NJ対応 BOOL型1ビット読み出し対応
						HOST HostData = {0};
						POMRON_DEVICE	pomdevsw = ( POMRON_DEVICE )&addrDefaultSW.data.localdevDev;
						ExtGetHostName( pomdevsw->wHostID, &HostData );
						if(HostData.wTarget == PLC_TYPE_NJ){
							PTAG_DEVICE pTagDev = ( PTAG_DEVICE )&addrDefaultSB.data.localdevDev;
							DWORD lListNo = GetTagDeviceToListNo( (WORD)pTagDev->lListNo1, (WORD)pTagDev->lListNo2 );
							WORD	tempListNo2=0;	// lListNo2はビットフィールドのため、参照型引数として指定できない。そのため、テンポラリ変数を定義する。
							for(int j=1; j<16; j++){//ビット単位で配列要素数分のアドレスをRUNからCPROCへ渡す
								GetListNoToTagDevice( lListNo+j, pTagDev->lListNo1, tempListNo2 );
								pTagDev->lListNo2=tempListNo2;
								PNLAdr2Local(&wDefaultSBNum, &addrDefaultSB, nCM, &ulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_BOOL );
							}
							GetListNoToTagDevice( lListNo, pTagDev->lListNo1, tempListNo2 );
							pTagDev->lListNo2=tempListNo2;
						}
					}
					PNLLDNextSystemMemoryAddress( &pudData, &addrDefaultSB );
				}
				///$SW
				for( i=0; i<PANEL_SYSCW_OM_AREA; i++ ) {
//					if( ulSwExgFlag[i/32]&(1<<i) ) {	// SW用登録
					if((*(long long*)ulSwExgFlag) & ((long long)1<<i)) {	// SW用登録 // [NSV3 Porting]: 117,118,145,156 for missing values
						PNLAdr2Local(&wDefaultSWNum, &addrDefaultSW, nCM, &ulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_CHANNEL );
					}
					PNLLDNextSystemMemoryAddress( &pudData, &addrDefaultSW );
				}

				/// todo 6.	2006.09.19 [NSV670] NT互換標準化  ウインドウ制御エリアの処理を追加
				if( pprgGlobal->getntcompatible() != 0 && pprgGlobal->GetWindowControlArea( ) > 0){
					///$SW1～$SW9がウインドウ制御エリアに該当
					for( i = 0; i < 9; i++ ){
						PNLAdr2Local(&wDefaultSENum, &addrDefaultSE, nCM, &ulCount, pulSize, pprgGlobal, prmVal, pemhLocal, CHECK_CHANNEL );
						PNLLDNextSystemMemoryAddress( &pudData, &addrDefaultSE );
					}
				}
			}
		}

		// 2006.11.07 [NSV660C] 時刻合わせで使用するアドレスのモニタ値取得
		PNLSetDeviceSetTime( pprgGlobal, pprwGlobal, &ulCount, pulSize, prmVal, pemhLocal );

		// todo 7.[NSV700A]
		// ｽｸﾘｰﾝｾｰﾊﾞ起動時間間接指定で使用するアドレスのモニタ登録を行う
		PNLSetDeviceScreenSaverTime( pprgGlobal, pprwGlobal, &ulCount, pulSize, prmVal, pemhLocal );

		/*todo 8.[NSV710]*/
		/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定で使用するアドレスのモニタ登録を行う*/
		PNLSetDeviceTouchCtrl(pprgGlobal, pprwGlobal, &ulCount, pulSize, prmVal, pemhLocal);

		/*todo 9.[NSV810]*/
		/*NS15ﾌｧﾝｸｼｮﾝｷｰで使用するアドレスのモニタ登録を行う*/
		PNLSetDeviceFunctionKey(pprgGlobal, pprwGlobal, &ulCount, pulSize, prmVal, pemhLocal);

		/*todo 10.[NSV820]日圧向け個別対応*/
		/*個別対応 制御用ビットのアドレスの初期化*/
		PNLSetDeviceDataLoggerFileCtrlBit(pprgGlobal, pprwGlobal, &ulCount, pulSize, prmVal, pemhLocal);

		/*todo 10.[NSV820]*/
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送のﾄﾘｶﾞｱﾄﾞﾚｽのﾓﾆﾀ登録*/	/*NSﾗﾝにて実行*/
		DevDataTranceSetAddress(&pudData, DEVDATA_MONITOR_REGIST,	1);

#ifdef _LINUX
	}
#endif //_LINUX

	return(1);
}





// MODULE   : PNLGetLocalWord()
// ABSTRACT : ローカルデバイスの値取得(バッファより)
// FUNCTION :
// NOTE     :
// NOTE     :
// RETURN   : -1:範囲外
//			   0:読みだし未完
//			   1:読みだし完
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/* XXX *//* この下同じような関数続出 */
short WINAPI PNLGetLocalWord(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, WORD wNum, WORD *pwData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	if(pprgGlobal->getchildrunwindow(0))
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();

// 00/08/18 Add by Jiang(S)
#ifdef _LINUX
	if(pprgGlobal->gettestmode()) return -1;
#endif /* _LINUX */
// 00/08/18 Add by Jiang(S)

	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));
//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
			return(-1);							//	接続しない
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
			return(-1);							//	接続していない
#ifdef OLD_TEST
	}
#endif
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum )
		return(-1);							//	範囲外

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL )
		return(-1);							//	範囲外
	prmVal = &prmVal[wNum];

//  printf("PNLGetLocalWord prmVal nType=%d,valid=%d\n", prmVal->nType,prmVal->nValid);
//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if( !pprgGlobal->getmessagevalid() || pprgGlobal->getframeset() || pprwGlobal->getframechange() ){
			if ( prmVal->nValid == 0 )
				return(-1);							//	範囲外
		}
#ifdef OLD_TEST
	}
#endif
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	ASSERT(prmVal != NULL);

	*pwData = prmVal->dataRx.wData;
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

	return(1);
}



// MODULE   : PNLGetLocalLong()
// ABSTRACT : ローカルデバイスの値取得(バッファより)
// FUNCTION :
// NOTE     :
// NOTE     :
// RETURN   : -1:範囲外
//			   0:読みだし未完
//			   1:読みだし完
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
short WINAPI PNLGetLocalLong(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, WORD wNum, long *plData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	if(pprgGlobal->getchildrunwindow(0)){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	}
	ppvmMsg = pprwGlobal->getpvmmsg();

#ifdef _LINUX
	if(pprgGlobal->gettestmode()) return -1;
#endif /* _LINUX */

	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));

//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
			return(-1);							//	接続しない
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
			return(-1);							//	接続していない
#ifdef OLD_TEST
	}
#endif
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum )
		return(-1);							//	範囲外

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL )
		return(-1);							//	範囲外
	prmVal = &prmVal[wNum];

//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if( !pprgGlobal->getmessagevalid() || pprgGlobal->getframeset() || pprwGlobal->getframechange()){
			if ( prmVal->nValid == 0 )
				return(-1);							//	範囲外
		}
#ifdef OLD_TEST
	}
#endif
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	ASSERT(plData != NULL);
	*plData = prmVal->dataRx.lData;
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

	return(1);
}



#ifndef	_LINUX
// MODULE   : PNLGetLocalFloat()
// ABSTRACT : ローカルデバイスの値取得(バッファより)
// FUNCTION :
// NOTE     :
// NOTE     :
// RETURN   : -1:範囲外
//			   0:読みだし未完
//			   1:読みだし完
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
short WINAPI PNLGetLocalFloat(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, WORD wNum, float *pfData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	if(pprgGlobal->getchildrunwindow(0))
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();

	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));

//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
			return(-1);							//	接続しない
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
			return(-1);							//	接続していない
#ifdef OLD_TEST
	}
#endif
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum )
		return(-1);							//	範囲外

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL )
		return(-1);							//	範囲外
	prmVal = &prmVal[wNum];

//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if( !pprgGlobal->getmessagevalid() || pprgGlobal->getframeset() || pprwGlobal->getframechange()){
			if ( prmVal->nValid == 0 )
				return(-1);							//	範囲外
		}
#ifdef OLD_TEST
	}
#endif
	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	ASSERT(pfData != NULL);
	*pfData = prmVal->dataRx.fData;
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

	return(1);
}
#endif

// MODULE   : PNLGetLocalDouble()
// ABSTRACT :  Double型のローカルデバイスの値取得(バッファより)
// FUNCTION :
// NOTE     :
// NOTE     :
// RETURN   : -1:範囲外
//			   0:読みだし未完
//			   1:読みだし完
// UPDATE   : none
short WINAPI PNLGetLocalDouble(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, WORD wNum, double *pdData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	if(pprgGlobal->getchildrunwindow(0)) {
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	}
	ppvmMsg = pprwGlobal->getpvmmsg();

	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));

#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
			return(-1);							//	接続しない
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
			return(-1);							//	接続していない
#ifdef OLD_TEST
	}
#endif

	if ( ppvmMsg->wLocal[nPC][nCM] < wNum ){
		return(-1);							//	範囲外
	}

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL ){
		return(-1);							//	範囲外
	}
	prmVal = &prmVal[wNum];

#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if( !pprgGlobal->getmessagevalid() || pprgGlobal->getframeset() || pprwGlobal->getframechange()){
			if ( prmVal->nValid == 0 )
				return(-1);					//	範囲外
		}
#ifdef OLD_TEST
	}
#endif

	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	memcpy( pdData, &prmVal->dataRx.dData, sizeof(double));
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

	return(1);
}

// MODULE   : PNLSetLocalWord()
// ABSTRACT : ローカルデバイスの書き込み(バッファへ)
// FUNCTION :
// NOTE     :
// NOTE     :
// RETURN   : -1:範囲外
// CREATE   : 98-11-02    普家浩文
// UPDATE   : none
short WINAPI PNLSetLocalWord(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, WORD wNum, WORD *pwData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	if(pprgGlobal->getchildrunwindow(0))
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();

	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));
//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
			return(-1);							//	接続しない
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
			return(-1);							//	接続していない
#ifdef OLD_TEST
	}
#endif
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum )
		return(-1);							//	範囲外

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL )
		return(-1);							//	範囲外
	prmVal = &prmVal[wNum];

	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他
	ASSERT(pwData != NULL);
	prmVal->dataTx.wData = *pwData;
	prmVal->nXmit = 1;						//	書き込み要求
	prmVal->nSend = 0;						//	書き込み送信済み
	prmVal->paddressV = paddressV;			//	書込み用デバイスアドレス

//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
//	T.Sota	テストモードでもメッセージ通信実行 >>
	if(pprgGlobal->gettestmode()){
		PENT_MON_HOST phem = (PENT_MON_HOST)((char *)ppvmMsg->acRxTxCM + sizeof(WORD) );
		int i;
		prmVal->dataRx.wData = *pwData;
		prmVal = ppvmMsg->prmVal[nPC][nCM];
		for(i=0;i<ppvmMsg->wLocal[nPC][nCM];i++){
			if(i != wNum){
				if(strcmp(phem[i].szHost,phem[wNum].szHost)==0){	// same device
					prmVal[i].dataRx.wData = *pwData;
				}
			}
		}
	}
#endif
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

#ifndef _LINUX
//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		//	書き込みを早くおこなうためタイマ関数をコールする
		PostMessage(pprwGlobal->getwnd(), WM_TIMER, PAGE_TIMER, 0);
#ifdef OLD_TEST
	}
#endif
#endif /*_LINUX*/
	return(1);
}



// MODULE   : PNLSetLocalLong()
// ABSTRACT : ローカルデバイスの書き込み(バッファへ)
// FUNCTION :
// NOTE     :
// NOTE     :
// RETURN   : -1:範囲外
// CREATE   : 98-11-02    普家浩文
// UPDATE   : none
short WINAPI PNLSetLocalLong(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, WORD wNum, long *plData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);
	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));

	pprgGlobal = pprwGlobal->getrunglobal();
	if(pprgGlobal->getchildrunwindow(0))
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();

//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
			return(-1);							//	接続しない
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
			return(-1);							//	接続していない
#ifdef OLD_TEST
	}
#endif
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum )
		return(-1);							//	範囲外

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL )
		return(-1);							//	範囲外
	prmVal = &prmVal[wNum];

	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他

//	Ver.1.00A	[ローカルデバイスの2WORDがかけない]
	ASSERT(plData != NULL);
	prmVal->dataTx.lData = *plData;

	prmVal->nXmit = 1;						//	書き込み要求
	prmVal->nSend = 0;						//	書き込み送信済み
	prmVal->paddressV = paddressV;			//	書込み用デバイスアドレス
//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(pprgGlobal->gettestmode()){
		PENT_MON_HOST phem = (PENT_MON_HOST)((char *)ppvmMsg->acRxTxCM + sizeof(WORD) );
		int i;
		prmVal->dataRx.lData = *plData;
		prmVal = ppvmMsg->prmVal[nPC][nCM];
		for(i=0;i<ppvmMsg->wLocal[nPC][nCM];i++){
			if(i != wNum){
				if(strcmp(phem[i].szHost,phem[wNum].szHost)==0){	// same device
					prmVal[i].dataRx.lData = *plData;
				}
			}
		}
	}
#endif
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

#ifndef _LINUX
//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
//	書き込みを早くおこなうためタイマ関数をコールする
		PostMessage(pprwGlobal->getwnd(), WM_TIMER, PAGE_TIMER, 0);
#ifdef OLD_TEST
	}
#endif
#endif /*_LINUX*/
	return(1);
}



// MODULE   : PNLSetLocalFloat()
// ABSTRACT : ローカルデバイスの書き込み(バッファへ)
// FUNCTION :
// NOTE     : float用だが実際のサイズは、通信情報として持っているので
//            longでもwordでも送ることができる
// NOTE     :
// RETURN   : -1:範囲外
// CREATE   : 98-11-02    普家浩文
// UPDATE   : none
short WINAPI PNLSetLocalFloat(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, WORD wNum, float *pfData)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	PRECV_MON prmVal;

	ASSERT(pprwGlobal != NULL);
	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));

	pprgGlobal = pprwGlobal->getrunglobal();
	if(pprgGlobal->getchildrunwindow(0))
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();

//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 )
			return(-1);							//	接続しない
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 )
			return(-1);							//	接続していない
#ifdef OLD_TEST
	}
#endif
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum )
		return(-1);							//	範囲外

	prmVal = ppvmMsg->prmVal[nPC][nCM];

	if ( prmVal == NULL )
		return(-1);							//	範囲外
	prmVal = &prmVal[wNum];

	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他

//	Ver.1.00A	[ローカルデバイスの2WORDがかけない]
	ASSERT(pfData != NULL);
	memcpy(&prmVal->dataTx.fData, pfData, sizeof(float));

	prmVal->nXmit = 1;						//	書き込み要求
	prmVal->nSend = 0;						//	書き込み送信済み
	prmVal->paddressV = paddressV;			//	書込み用デバイスアドレス
//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(pprgGlobal->gettestmode()){
		PENT_MON_HOST phem = (PENT_MON_HOST)((char *)ppvmMsg->acRxTxCM + sizeof(WORD) );
		int i;
		memcpy(&prmVal->dataRx.fData,pfData,sizeof(float));
		prmVal = ppvmMsg->prmVal[nPC][nCM];
		for(i=0;i<ppvmMsg->wLocal[nPC][nCM];i++){
			if(i != wNum){
				if(strcmp(phem[i].szHost,phem[wNum].szHost)==0){	// same device
					memcpy(&prmVal[i].dataRx.fData,pfData,sizeof(float));
				}
			}
		}
	}
#endif
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

#ifndef _LINUX
//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		//	書き込みを早くおこなうためタイマ関数をコールする
		PostMessage(pprwGlobal->getwnd(), WM_TIMER, PAGE_TIMER, 0);
#ifdef OLD_TEST
	}
#endif
#endif /*_LINUX*/
	return(1);
}



// MODULE   : PNLSetLocalDouble()
// ABSTRACT : Double型のローカルデバイス書き込み(バッファへ)
// FUNCTION :
// NOTE     :
// RETURN   : -1:範囲外
// NOTE		2009.11.17 [NSV840] NEX対応 LINT型対応 新規作成
short WINAPI PNLSetLocalDouble(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, WORD wNum, double *pdData)
{

	PPANEL_RUN_GLOBAL pprgGlobal = pprwGlobal->getrunglobal();
	if(pprgGlobal->getchildrunwindow(0)) {
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	}
	PPANEL_VLK_MSG ppvmMsg = pprwGlobal->getpvmmsg();

	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ){
		return(-1);							//	接続しない
	}
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ){
		return(-1);							//	接続していない
	}
	if ( ppvmMsg->wLocal[nPC][nCM] < wNum ){
		return(-1);							//	範囲外
	}

	PRECV_MON prmVal = ppvmMsg->prmVal[nPC][nCM];
	if ( prmVal == NULL ){
		return(-1);							//	範囲外
	}
	prmVal = &prmVal[wNum];

	WaitForSingleObject(ppvmMsg->hVal, INFINITE);//	受信データバッファ使用排他

	memcpy( &prmVal->dataTx.dData, pdData, sizeof( double ) );

	prmVal->nXmit = 1;						//	書き込み要求
	prmVal->nSend = 0;						//	書き込み送信済み
	prmVal->paddressV = paddressV;			//	書込み用デバイスアドレス
	ReleaseMutex(ppvmMsg->hVal);			//	データバッファ使用排他

#ifndef _LINUX
	//	書き込みを早くおこなうためタイマ関数をコールする
	PostMessage(pprwGlobal->getwnd(), WM_TIMER, PAGE_TIMER, 0);
#endif /*_LINUX*/
	return(1);
}



/* 00/10/16*/
#ifdef _LINUX
error_code	Event_Wait();
error_code	Event_End();
#endif
/* 00/10/16*/

/**
 * ローカルデバイスの書き込み(通信を実施)を行う関数です。\n
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param int nPC \n
 * 			I: PC番号（現状０固定） \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 書込み用アドレス構造体 \n
 * @param void *pVal \n
 * 			I: 書込値が設定されているバッファのポインタ \n
 * @param long lPoints \n
 * 			I: 書込要求点数（０～） \n
 * @param long lOffset \n
 * 			I: アドレスOFFSET値（０～） \n
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @see IPSSSetMemData()
 * @todo 1. 2005.03.07[NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応(procStruct2String,procStruct2StringIndexﾊﾟﾗﾒｰﾀ追加:ﾓﾆﾀ登録用)\n
 * @todo 2.	2006.01.06[APT06-064]温調のWRITECMEMができない。また2ワード指定のインデックス付きを修正\n
 * @todo 3.	2006.01.07[APT06-064]FXのC200以降は2ワード単位で書込みを行う．lPointsはワード単位なので÷2で扱う(lPointsが奇数の場合はエラー)\n
 * @todo 4.	2007.01.09[NSV671_CX-D V203A CB9]Trajexia インデックス指定は要素(VRR,TBRの2ワードデバイスに対し)指定とする。\n
 * @todo 5.	2007.06.20[NSV700]XtraDrive対応 SYSの2ワードインデックス \n
 * @todo 6.	2007.09.27[NSV800]Rockwell DF1対応 \n
 * @todo 7. 2009.02.16 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲ無で動作させるため、ﾘﾄﾗｲ無ﾌﾗｸﾞ追加
 * @todo 8.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる
 */
short WINAPI PNLWriteLocalDev(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,
							  PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry)
{
	/// todo 2. 引数チェック追加
	if( pprgGlobal == NULL || paddressV == NULL || pVal == NULL || lPoints < 0 || lOffset < 0 ){
		return -1;
	}
	
	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_VLK_MSG ppvmMsg = {0};					//	メッセージ通信用
	int iRet = 0;

	ASSERT( pprgGlobal != NULL );
	ASSERT( ( nPC >= 0 ) && ( nPC < MAX_NETPC ) );
	ASSERT( ( nCM >= 0 ) && ( nCM < MAX_CMID ) );

	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();		// 2000.1.27
	
	if ( pprwGlobal->getonerrormes() == 1 ){		//	メッセージエラー中はだめ
		return -1;
	}
	if ( pprgGlobal->getonerror() == 1 ){		//	共有メモリエラー中はだめ
		return -1;
	}
	
	if(!pprgGlobal->gettestmode()){
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ){
			return -1;							//	接続しない
		}
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ){
			return -1;							//	接続していない
		}
	}

	pprwGlobal->setoncommok( 0 );				//	メッセージ通信停止
	pprwGlobal->setcommmode(0);

	PRECV_MON prmVal			 = NULL;
	WORD nXmitCount				 = 0;
	WORD wLen					 = 0;
	int i						 = 0;
	int nPoint					 = 0;
	int lOff					 = 0;
	long nIndex					 = 0;		// todo 8.
	char *ptrVal				 = NULL;
	_TCHAR szBuf[STRING_MAX]	 = {0};
	char szBufw[STRING_MAX]		 = {0};
	
	/// todo 2.	2006.12.21[APT06-064] 温調不具合対応
	HOST HostData = {0};													/// ホストデータ取得用
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&paddressV->data.localdevDev;	/// ホストデータ取得用 オムロンデバイス
	ExtGetHostName( pOmDev->wHostID, &HostData );							/// ホストデータ取得
		
	PNLLDSTRUCT2STRING procStruct2String = pprgGlobal->getstruct2string( nCM );
	PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex = pprgGlobal->getstruct2stringindex( nCM );
	PANEL_USER_DLL pudData;
	PENT_MON_HOST phem = ( PENT_MON_HOST )( ( char * )ppvmMsg->acRxTxCM + sizeof( WORD ) );
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);

	// todo 6. 指定アドレスのエリアリスト位置を取得
	PAREA_LIST_FILE_DATA pAreaList = NULL;
	// 2007.09.29 現状はDF1のみ処理を通す。
	if( ISDF1( HostData.wTarget ) ){
		pAreaList = IPSSGetAreaListPosition( &pudData, pOmDev );
		if( !pAreaList ){
			pprwGlobal->setoncommok( 1 );				//	メッセージ通信再開
			ReleaseMutex( ppvmMsg->hVal );
			ReleaseMutex( ppvmMsg->hRxTxCM );
			return -1;
		}
	}
		
	//	セマフォの取得
	prmVal = ppvmMsg->prmVal[nPC][nCM];
	WaitForSingleObject( ppvmMsg->hRxTxCM, INFINITE );//	通信バッファ使用排他
	WaitForSingleObject( ppvmMsg->hVal, INFINITE );	//	データバッファ使用排他

	//	書込み要求をセット
	nXmitCount = 0;
	nPoint = 2;
	
	if( lPoints > 1 || lOffset != 0 || paddressV->data.localdevDev.bIndex ){
		if( procStruct2StringIndex == NULL ){
			pprwGlobal->setoncommok( 1 );				//	メッセージ通信再開
			ReleaseMutex( ppvmMsg->hVal );
			ReleaseMutex( ppvmMsg->hRxTxCM );
			return -1;
		}
	}
	
	ptrVal = ( char * )pVal;
	
	// todo 3.
	// FXのC200以降(2ワードエリア)は2ワード単位で書込みを行う
	// 奇数ワードの場合はエラーとする
	if( HostData.wTarget == PLC_TYPE_MIFX && pOmDev->nDev == 14 ){
		if( lPoints <= 1 ){
			;
		}else if( lPoints % 2 ){
			pprwGlobal->setoncommok(1);				//	メッセージ通信再開
			ReleaseMutex(ppvmMsg->hVal);
			ReleaseMutex(ppvmMsg->hRxTxCM);
			return -1;
		}else{
			lPoints = lPoints / 2;
		}
	}
	
	// todo 6. DF1対応 各パラメータ用変数
	UINT nOrgAddr		= 0;		// 書き込む先頭のアドレスオフセット
	int nWord			= 0;		// ワード番号
	int nElement		= 0;		// エレメント番号
	int nBitPosition	= 0;		// ビット番号

	int nSize = GetAddressNumDataSizeForWord(paddressV->nType);

	/// 書込み点数分ループし、アドレスと書き込む値をセット
	for ( i = 0 ; i < lPoints ; i++ ){
		// 2006.01.30	[NSV660]nCmNoはマルチベンダ以外で使用不可
		// index 付き local device名変換(todo 1. [NSV7])
		if( paddressV->data.localdevDev.bIndex ){
			if( ISDF1( HostData.wTarget ) ){
				nIndex = PNLGetIndex( pprgGlobal,paddressV->data.localdevDev.nIndexNo, nPC );

				// todo 6. 2007.09.29 エリアリストから2ワードデバイスであることを取得 現状はDF1のみ処理を通す。
				if( pAreaList->AddrUnit == UNIT_TYPE_DWORD ){
					// ビットの場合はそのままインデックス
					if( !pOmDev->bBit ){
						nIndex *= 2;
					}
					pprgGlobal->setWriteType( WRITE_TYPE_SYNC );
				}

				// ST,T,C,Rは特殊インデックス処理を行なう
				if( IS_DF1_WORD_NUM( pOmDev->nDev ) ){
					// 初回は通常のアドレスインデックスを行なう必要があるが、それ以降はワード単位でインデックスする
					if( i == 0 ){
							iRet = procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, (short)(nIndex + lOffset + i), PNLLD_TYPE_COMM );			//[NSV3 Porting]
					}else{
						// 初回のインデックス以降はワード単位でインデックスする必要があるため、
						// インデックス値に応じた先頭アドレスを求め、それ以降をワード単位でインデックスできるようにする。
						nOrgAddr = pOmDev->lAddress;

						// 現在のインデックス値に応じた先頭アドレスの計算
						IPSSGetElementNumber( pOmDev, HostData.wTarget, nWord, nElement, nBitPosition );
						nElement += nIndex;
						IPSSSetElementNumber( pOmDev, HostData.wTarget, nWord, nElement, nBitPosition );

						// 先頭アドレスを設定したので、後はワード単位でオフセット
						pprgGlobal->setAddrIndexType( WRITE_TYPE_SYNC );
							iRet = procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, (short)(lOffset + i), PNLLD_TYPE_COMM );			//[NSV3 Porting]

						// アドレスの値を元に戻す
						pOmDev->lAddress = nOrgAddr;
					}
				}else{
						iRet = procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, (short)(nIndex + lOffset + i), PNLLD_TYPE_COMM );			//[NSV3 Porting]
				}

				pprgGlobal->setWriteType( WRITE_TYPE_NON );
				pprgGlobal->setAddrIndexType( WRITE_TYPE_NON );

			// DF1以外の全ての機種
			}else{
				nIndex = PNLGetIndex( pprgGlobal,paddressV->data.localdevDev.nIndexNo, nPC );
				/// todo 2.	2006.01.06[APT06-064] 温調のインデックス付きWRITECMEM対応
				if( ( HostData.wTarget >= PLC_TYPE_EJ1 && HostData.wTarget <= PLC_TYPE_E5xR_New )	||
					( HostData.wTarget >= PLC_TYPE_E5ZN && HostData.wTarget <= PLC_TYPE_E5xR ) 	||
					/// todo 4.	Trajexiaの2ワードデバイスも(TBR,VRR)も温調同様WRITECMEM時には1ワード指定
					( HostData.wTarget == PLC_TYPE_TRAJEXIA && ( pOmDev->nDev == 11 || pOmDev->nDev == 25 ) ) ||
					// todo 5. XtraDrive SYSアドレスは2ワードインデックス
					( HostData.wTarget == PLC_TYPE_XTRADRIVE && pOmDev->nDev == 11 ) ){

					nIndex *= 2;
					pprgGlobal->setWriteType( WRITE_TYPE_SYNC );
				}
				
					iRet = procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, (short)(nIndex + lOffset + i), PNLLD_TYPE_COMM );			//[NSV3 Porting]

				// todo 2. 2006.01.06
				pprgGlobal->setWriteType( WRITE_TYPE_NON );
			}
		} else if( lOffset > 0 || i > 0 ){
				nIndex = (short)(lOffset+i);			//[NSV3 Porting] index offset
			// todo 6. エリアリストから2ワードデバイスであることを取得
			// 2007.09.29 現状はDF1のみ処理を通す。
			if( ISDF1( HostData.wTarget ) ){
				// T,C,Rは特殊インデックスのため、同期書き込みのインデックスであることをセット
				if( IS_DF1_WORD_NUM( pOmDev->nDev ) ){
					pprgGlobal->setAddrIndexType( WRITE_TYPE_SYNC );
				}

				if( pAreaList->AddrUnit == UNIT_TYPE_DWORD ){
					pprgGlobal->setWriteType( WRITE_TYPE_SYNC );
				}else if( IPSSIsLocalAddress( paddressV->nType) ){
					/// TYPE_LOCAL/LOCALL/LOCAOLLLでアドレスをOFFSETする
					nIndex *= nSize;
				}
			}else{
				/// todo 2.	2006.01.06[APT06-064]温調はprocStruct2StringIndex内で2倍するため、ここでは2倍しない。
				if( ( HostData.wTarget >= PLC_TYPE_EJ1 && HostData.wTarget <= PLC_TYPE_E5xR_New ) ||
					( HostData.wTarget >= PLC_TYPE_E5ZN && HostData.wTarget <= PLC_TYPE_E5xR )	  ||
					( HostData.wTarget == PLC_TYPE_TRAJEXIA && ( pOmDev->nDev == 11 || pOmDev->nDev == 25 ) ) || /// todo 4.
					( HostData.wTarget == PLC_TYPE_XTRADRIVE && pOmDev->nDev == 11 ) ){ // todo 5.
					pprgGlobal->setWriteType( WRITE_TYPE_SYNC );
				}else if( IPSSIsLocalAddress( paddressV->nType) ){
					/// TYPE_LOCAL/LOCALL/LOCAOLLLでアドレスをOFFSETする
					nIndex *= nSize;
				}
			}
			paddressV->data.localdevDev.bIndex = 1;
			iRet = procStruct2StringIndex( &pudData,&paddressV->data.localdevDev, szBuf, nIndex, PNLLD_TYPE_COMM );
			paddressV->data.localdevDev.bIndex = 0;
			
			// todo 2. 2006.01.06
			pprgGlobal->setWriteType( WRITE_TYPE_NON );
			// todo 6.
			pprgGlobal->setAddrIndexType( WRITE_TYPE_NON );

		} else {
			// インデックス無しの最初のアドレス文字列作成
			iRet = procStruct2String( &pudData, &paddressV->data.localdevDev, szBuf, PNLLD_TYPE_COMM );
		}

		if( iRet == 0 ){		// wrong address
			pprwGlobal->setoncommok( 1 );				//	メッセージ通信再開
			ReleaseMutex( ppvmMsg->hVal );
			ReleaseMutex( ppvmMsg->hRxTxCM );
			return -1;
		}

		wLen = 2 * nSize;

		// todo 3.
		// FXのC200以降(2ワードエリア)は2ワード単位で書込みを行う
		if( HostData.wTarget == PLC_TYPE_MIFX && pOmDev->nDev == 14 ){
			wLen = 4;
		}

//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
		if( pprgGlobal->gettestmode( ) ){
#ifdef _UNICODE
			WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szBuf, -1, szBufw, HOST_ID_LEN, NULL, NULL );
#else
			strcpy( szBufw, szBuf );
#endif
			for(int j=0;j<ppvmMsg->wLocal[nPC][nCM];j++){
				if(strcmp(phem[j].szHost,szBufw)==0){	// same device
					if( wLen == 4 ){
						memcpy(&prmVal[j].dataRx.lData,&ptrVal[lOff],wLen);
					}else if(wLen == 8 ){
						memcpy(&prmVal[j].dataRx.dData,&ptrVal[lOff],wLen);
					}else{
						memcpy(&prmVal[j].dataRx.wData,&ptrVal[lOff],wLen);
					}
				}
			}
		} else {
#endif
			//	デバイス名はMBCS
#ifdef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
								-1, &ppvmMsg->acRxTxCM[nPoint], HOST_ID_LEN, NULL, NULL);
#else
			strcpy( &ppvmMsg->acRxTxCM[nPoint], szBuf );
#endif
			nPoint += HOST_ID_LEN;
			memmove(&ppvmMsg->acRxTxCM[nPoint], &wLen, 2);		//	データ長
			nPoint += 2;

			// 2006.03.14	[NSV660]マルチベンダ対応(Siemens)
			// Siemensはダブルワードの上位下位が逆
			if ( paddressV->nType == TYPE_LOCALL){
				if( PNLIsCPUBigEnd( pprgGlobal, paddressV ) ){
					unsigned long lTemp;
					lTemp = (((ptrVal[lOffset + 2] & 0xFF) << 24) | ((ptrVal[lOffset + 3] & 0xFF) << 16) | ((ptrVal[lOffset + 0] & 0xFF) << 8) | (ptrVal[lOffset + 1] & 0xFF));
					memmove(&ppvmMsg->acRxTxCM[nPoint],&lTemp, wLen);
				}else{
					memmove(&ppvmMsg->acRxTxCM[nPoint],&ptrVal[lOff], wLen);
				}
			}else{
				//TYPE_LOCAL/TYPE_LOCALLL
				memmove(&ppvmMsg->acRxTxCM[nPoint],&ptrVal[lOff], wLen);
			}

			nPoint += wLen;
#ifdef OLD_TEST
		}
#endif
		lOff += wLen;
		nXmitCount++;
	}

	ReleaseMutex(ppvmMsg->hVal);

//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(pprgGlobal->gettestmode()){
		pprwGlobal->setoncommok(1);				//	メッセージ通信再開
		return 0;
	}
#endif

	//	書き込み送信
	memmove(ppvmMsg->acRxTxCM, &nXmitCount, 2);	//	データ数

	/// 2002.12.04 mod by S.Nakata
	/// 【仕様変更対応】WRITECMEMリトライ仕様に変更したためFUNCコード0x30→0x20
	/// todo 7. リトライフラグがONの場合、ファンクションIDを変える
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +	CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM,
						   CMD_WRITE, noRetry?FUNC_WRITEREQ_NORETRY:FUNC_WRITEREQ,
						   ppvmMsg->ulSequence[nPC][nCM], nPoint, ppvmMsg->acRxTxCM,
						   0, pprgGlobal->getvlinks(nPC),
						   PLACE_WRITE_SEND, nPC, lPoints);

	/* 2001/11/05 APT01-105不具合修正 mod by S.Nakata (S) */
	/* FinsSendData関数でエラーの場合は、受信しないように修正 */
	if(iRet != 1 ||
	   wincmn->getnNowError1() == FINS_SEND_ERROR1 && wincmn->getnNowError2() == FINS_SEND_ERROR2 ) {
		/* 2001/11/05 APT01-105不具合修正 mod by S.Nakata (E) */
		pprwGlobal->setoncommok(1);				//	メッセージ通信再開
		//	セマフォの開放
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return -1;
	}

	//	メッセージ送信時間をセットしておく
/* XXX */
#ifdef	_LINUX
	(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
#else /*_LINUX*/
	SYSTEMTIME stNow;
	GetSystemTime(&stNow);				//	メッセージ送信時間
	SystemTimeToFileTime(&stNow, &ppvmMsg->ftLastSend);
#endif /*_LINUX*/

	/// 2002.12.04 mod by S.Nakata
	/// 【仕様変更対応】WRITECMEMリトライ仕様に変更したためこのあたりのソースすべて削除し以下の関数で
	///  FINSコマンド送信結果を確認する
	iRet = PNLMemWriteReceiveMsg(pprwGlobal, nPC, ppvmMsg);

	pprwGlobal->setoncommok(1);				//	メッセージ通信再開
	//	セマフォの開放
	ReleaseMutex(ppvmMsg->hRxTxCM);
	return (iRet==1)? 0:-1;
}

/**
 * タグデバイスの書き込み(通信を実施)を行う関数です。\n
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param int nPC \n
 * 			I: PC番号（現状０固定） \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 書込み用アドレス構造体 \n
 * @param void *pVal \n
 * 			I: 書込値が設定されているバッファのポインタ \n
 * @param long lPoints \n
 * 			I: 書込要求点数（０～） \n
 * @param long lOffset \n
 * 			I: アドレスOFFSET値（０～） \n
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @see IPSSSetMemData() --> IPSSSetMemTagData()
 * @todo 1. 2009.02.16 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲ無で動作させるため、ﾘﾄﾗｲ無ﾌﾗｸﾞ追加
 */
short WINAPI PNLWriteTagDevice(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry)
{
	ASSERT( ( nPC >= 0 ) && ( nPC < MAX_NETPC ) );
	ASSERT( ( nCM >= 0 ) && ( nCM < MAX_CMID ) );

	TAG_DEBUG_PRINT("PNLWriteTagDevice\n");
	/// todo 2. 引数チェック追加
	if( pprgGlobal == NULL || paddressV == NULL || pVal == NULL || lPoints < 0 || lOffset < 0 ){
		return -1;
	}

	TAG_DEBUG_PRINT("PNLWriteTagDevice2\n");
	PPANEL_RUN_WINDOW pprwGlobal;
	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ASSERT( pprgGlobal != NULL );

	PPANEL_VLK_MSG ppvmMsg = {0};					//	メッセージ通信用
	int iRet = 0;

	ppvmMsg = pprwGlobal->getpvmmsg();		// 2000.1.27

	if ( pprwGlobal->getonerrormes() == 1 ){		//	メッセージエラー中はだめ
		return -1;
	}
	if ( pprgGlobal->getonerror() == 1 ){			//	共有メモリエラー中はだめ
		return -1;
	}
	
	if(!pprgGlobal->gettestmode()){
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ){
			return -1;							//	接続しない
		}
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ){
			return -1;							//	接続していない
		}
	}

	TAG_DEBUG_PRINT("PNLWriteTagDevice3\n");
	pprwGlobal->setoncommok( 0 );				//	メッセージ通信停止
	pprwGlobal->setcommmode(0);

	//セマフォの取得
	WaitForSingleObject( ppvmMsg->hRxTxCM, INFINITE );//	通信バッファ使用排他

	//-------------------------------------------------------------------------------
	WaitForSingleObject( ppvmMsg->hVal, INFINITE );	//	データバッファ使用排他

	//リセット
	pprgGlobal->setWriteType( WRITE_TYPE_NON );
	pprgGlobal->setAddrIndexType( WRITE_TYPE_NON );

	//サイズの取得(WORD/LONG)
	WORD wLen = GetAddressNumDataSize( paddressV->nType );
	TAG_DEBUG_PRINT("PNLWriteTagDevice4 %d %d\n", wLen, lPoints );

	//書込み要求をセット
	WORD nXmitCount = 0;
	int nPoint 		= 2;
	int lOff		= 0;
	char*	ptrVal = ( char * )pVal;

	/// 書込み点数分ループし、アドレスと書き込む値をセット
	for ( int i = 0 ; i < lPoints ; i++ ){
		short nIndex = (short)(lOffset+i);			//[NSV3 Porting] index adjustment
		_TCHAR szBuf[STRING_MAX]	 = {0};
		iRet = GetTagDeviceString( pprgGlobal, nPC, nCM, paddressV, nIndex, szBuf );
		TAG_DEBUG_PRINT("PNLWriteTagDevice5\n" );
		if( iRet == 0 ){							// wrong address
			pprwGlobal->setoncommok( 1 );			//	メッセージ通信再開
			ReleaseMutex( ppvmMsg->hVal );
			ReleaseMutex( ppvmMsg->hRxTxCM );
			return -1;
		}

		TAG_DEBUG_PRINT("PNLWriteTagDevice6\n" );
		//	デバイス名はMBCS
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,-1, &ppvmMsg->acRxTxCM[nPoint], HOST_ID_LEN, NULL, NULL);

		nPoint += HOST_ID_LEN;
		memmove(&ppvmMsg->acRxTxCM[nPoint], &wLen, sizeof(WORD) );		//	データ長
		nPoint += sizeof(WORD);

		TAG_DEBUG_PRINT("PNLWriteTagDevice (%d) %x\n", lOff, ptrVal[lOff]);
		memmove(&ppvmMsg->acRxTxCM[nPoint],&ptrVal[lOff], wLen);
		nPoint += wLen;

		lOff += wLen;
		nXmitCount++;
	}
	ReleaseMutex(ppvmMsg->hVal);

	//-------------------------------------------------------------------------------------------------
	TAG_DEBUG_PRINT("PNLWriteTagDevice7\n" );
	
	///	書き込み送信
	/// todo 7. リトライフラグがONの場合、ファンクションIDを変える
	memmove(ppvmMsg->acRxTxCM, &nXmitCount, sizeof(WORD) );	//	データ数

	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +	CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM,
						   CMD_WRITE, noRetry?FUNC_WRITEREQ_NORETRY:FUNC_WRITEREQ,
						   ppvmMsg->ulSequence[nPC][nCM], nPoint, ppvmMsg->acRxTxCM,
						   0, pprgGlobal->getvlinks(nPC),
						   PLACE_WRITE_SEND, nPC, lPoints);

	if(iRet != 1 || wincmn->getnNowError1() == FINS_SEND_ERROR1 && wincmn->getnNowError2() == FINS_SEND_ERROR2 ) {
		iRet = -1;
	}else{
		//	メッセージ送信時間をセットしておく
		(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
		iRet = PNLMemWriteReceiveMsg(pprwGlobal, nPC, ppvmMsg);
	}
	pprwGlobal->setoncommok(1);				//	メッセージ通信再開
	ReleaseMutex(ppvmMsg->hRxTxCM);			//	セマフォの開放
	
	return (iRet==1)? 0:-1;
}

/**
 * ローカルデバイスの読み込み(通信を実施)を行う関数です。\n
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param int nPC \n
 * 			I: PC番号（現状０固定） \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 書込み用アドレス構造体 \n
 * @param void *pVal \n
 * 			O: 読出し値を返すバッファのポインタ \n
 * @param long lPoints \n
 * 			I: 読出し要求点数（０～） \n
 * @param long lOffset \n
 * 			I: アドレスOFFSET値（０～） \n
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @see IPSSGetMemData()
 * @todo 1. 2005.03.07 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応(procStruct2String,procStruct2StringIndexﾊﾟﾗﾒｰﾀ追加:ﾓﾆﾀ登録用)
 * @todo 2. 2007.11.12 [NSV700E]RockWell DF1対応 インデックス時に同期読み出しであることを通知する。
 * @todo 3. 2009.02.16 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲ無で動作させるため、ﾘﾄﾗｲ無ﾌﾗｸﾞ追加
 * @todo 4.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる
 */
short WINAPI PNLReadLocalDev(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,
							 PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry)
{
	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_VLK_MSG ppvmMsg = NULL;					//	メッセージ通信用
	int iRet = 0;

	ASSERT(pprwGlobal != NULL);
	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));

	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ppvmMsg = pprwGlobal->getpvmmsg();		// 2000.1.27
	
	if ( pprwGlobal->getonerrormes() == 1 ){		//	メッセージエラー中はだめ
		return(-1);
	}
	
	if ( pprgGlobal->getonerror() == 1 ){		//	共有メモリエラー中はだめ
		return(-1);
	}
	
//	T.Sota	テストモードでもメッセージ通信実行 >>
#ifdef OLD_TEST
	if(!pprgGlobal->gettestmode()){
#endif
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ){
			return(-1);							//	接続しない
		}
		
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ){
			return(-1);							//	接続していない
		}
		
#ifdef OLD_TEST
	}
#endif

	pprwGlobal->setoncommok( 0 );				//	メッセージ通信停止

	WORD wLen					 = 0;
	long nIndex					 = 0;		// todo 4.
	_TCHAR szBuf[STRING_MAX]	 = {0};
	ENT_MON_HOST monbuf			 = {0};
	
	PANEL_USER_DLL pudData;
	pudData.setprwGlobal( pprwGlobal );
	pudData.setprgGlobal( pprgGlobal );
	
	/// todo 2.
	HOST HostData = {0};													/// ホストデータ取得用
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&paddressV->data.localdevDev;	/// ホストデータ取得用 オムロンデバイス
	ExtGetHostName( pOmDev->wHostID, &HostData );							/// ホストデータ取得
	
	PNLLDSTRUCT2STRING procStruct2String = pprgGlobal->getstruct2string( nCM );
	PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex = pprgGlobal->getstruct2stringindex( nCM );

	// todo 2. 指定アドレスのエリアリスト位置を取得
	PAREA_LIST_FILE_DATA pAreaList = NULL;
	if( ISDF1( HostData.wTarget ) ){
		pAreaList = IPSSGetAreaListPosition( &pudData, pOmDev );
		if( !pAreaList ){
			pprwGlobal->setoncommok( 1 );				//	メッセージ通信再開
			ReleaseMutex( ppvmMsg->hVal );
			ReleaseMutex( ppvmMsg->hRxTxCM );
			return -1;
		}
	}
	
	//	セマフォの取得
	WaitForSingleObject( ppvmMsg->hRxTxCM, INFINITE );//	通信バッファ使用排他
	WaitForSingleObject( ppvmMsg->hVal, INFINITE );	//	データバッファ使用排他

	//	読み出し要求をセット
	if( lPoints > 1 || lOffset != 0 || paddressV->data.localdevDev.bIndex ){
		if( procStruct2StringIndex == NULL ){
			pprwGlobal->setoncommok( 1 );				//	メッセージ通信再開
			ReleaseMutex( ppvmMsg->hVal );
			ReleaseMutex( ppvmMsg->hRxTxCM );
			return -1;
		}
	}

	// todo 2. DF1対応 各パラメータ用変数
	UINT nOrgAddr		= 0;		// 書き込む先頭のアドレスオフセット
	int nWord			= 0;		// ワード番号
	int nElement		= 0;		// エレメント番号
	int nBitPosition	= 0;		// ビット番号

	/// TYPE_LOCAL/LOCALL/LOCAOLLLでアドレスをOFFSETする
	int nSize = GetAddressNumDataSizeForWord(paddressV->nType);
	lOffset *= nSize;
	
	if( paddressV->data.localdevDev.bIndex ){
		// インデックス値の取得
		nIndex = PNLGetIndex( pprgGlobal, paddressV->data.localdevDev.nIndexNo, nPC );
		
		// index 付き local device名変換(todo 1. [NSV7])
		// todo 2. T,C,Rは特殊インデックス
		if( ISDF1( HostData.wTarget ) ){
			// ST,T,C,Rは特殊インデックス処理を行なう
			if( IS_DF1_WORD_NUM( pOmDev->nDev ) ){
				//  分割して送信する場合の1回目
				if( lOffset == 0 ){
					iRet = procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf,( short )nIndex, PNLLD_TYPE_COMM );
				}else{
					// 初回のインデックス以降はワード単位でインデックスする必要があるため、
					// インデックス値に応じた先頭アドレスを求め、それ以降をワード単位でインデックスできるようにする。
					nOrgAddr = pOmDev->lAddress;
					
					// 現在のインデックス値に応じた先頭アドレスの計算
					IPSSGetElementNumber( pOmDev, HostData.wTarget, nWord, nElement, nBitPosition );
					nElement += nIndex;
					IPSSSetElementNumber( pOmDev, HostData.wTarget, nWord, nElement, nBitPosition );

					// 先頭アドレスを設定したので、後はワード単位でオフセット
					pprgGlobal->setAddrIndexType( WRITE_TYPE_SYNC );
					iRet = procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, (short)lOffset, PNLLD_TYPE_COMM );			//[NSV3 Porting]
					
					// アドレスの値を元に戻す
					pOmDev->lAddress = nOrgAddr;
				}
				pprgGlobal->setWriteType( WRITE_TYPE_NON );
				pprgGlobal->setAddrIndexType( WRITE_TYPE_NON );
				
			}else{
				// 2ワードの場合、インデックスは通常計算（2ワードごと）し、それ以後はワード単位
				if( pAreaList->AddrUnit == UNIT_TYPE_DWORD ){
					// ビットの場合はそのままインデックス
					if( !pOmDev->bBit ){
						nIndex *= 2;
					}
					pprgGlobal->setWriteType( WRITE_TYPE_SYNC );
				}
				
				iRet = procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf,( short )( nIndex + lOffset ), PNLLD_TYPE_COMM );
			}
		}else{
			iRet = procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf,( short )( nIndex + lOffset ), PNLLD_TYPE_COMM );
		}
		pprgGlobal->setWriteType( WRITE_TYPE_NON );
		
	} else if( lOffset > 0 ){
		nIndex = ( short )lOffset;
		paddressV->data.localdevDev.bIndex = 1;
		
		// todo 2. 
		if( ISDF1( HostData.wTarget ) ){
			// 2ワードでも読み出しはワード単位
			if( pAreaList->AddrUnit == UNIT_TYPE_DWORD ){
				pprgGlobal->setWriteType( WRITE_TYPE_SYNC );					
			}else if( IPSSIsLocalAddress( paddressV->nType) ){
				nIndex *= nSize;
			}

			// todo 2. 同期読み出しであることを通知する。
			pprgGlobal->setAddrIndexType( WRITE_TYPE_SYNC );
			iRet = procStruct2StringIndex( &pudData, &paddressV->data.localdevDev, szBuf, nIndex, PNLLD_TYPE_COMM );
		}else{
			pprgGlobal->setAddrIndexType( WRITE_TYPE_SYNC );
			iRet = procStruct2StringIndex(&pudData, &paddressV->data.localdevDev, szBuf,nIndex,0);
		}
		
		// 各一時パラメータのリセット
		paddressV->data.localdevDev.bIndex = 0;		
		pprgGlobal->setWriteType( WRITE_TYPE_NON );
		pprgGlobal->setAddrIndexType( WRITE_TYPE_NON );
		
	} else {
		iRet = procStruct2String( &pudData, &paddressV->data.localdevDev, szBuf, PNLLD_TYPE_COMM );
	}

	if( iRet == 0 ){		// wrong address
		pprwGlobal->setoncommok(1);				//	メッセージ通信再開
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return -1;
	}
	wLen = 2 * nSize;

	//	デバイス名はMBCS
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, monbuf.szHost, HOST_ID_LEN, NULL, NULL);
//===================================================================
//[NSV3 Porting] swap required for word not for bit in READCMEM macro
//===================================================================
#ifndef _LINUX
	monbuf.nLen = (short)(wLen * lPoints);
#else	
	POMRON_DEVICE localDev = (POMRON_DEVICE)&paddressV->data.localdevDev;
	if((localDev->bBit == 0 && lPoints==15) ){   //[NSV3 Porting] fix for Planio 246 other screens [redmine: 11604/sc8]
		monbuf.nLen = (short)(wLen * lPoints);
	}
	else{
		monbuf.nLen = SWAPWORD((short)(wLen * lPoints));
	}
#endif
	ReleaseMutex(ppvmMsg->hVal);

	///	読み出し要求送信
	/// todo 3. リトライフラグがONの場合、ファンクションIDを変える
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +	CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_READ, noRetry?FUNC_READREQ_NORETRY:FUNC_READREQ,
						   ppvmMsg->ulSequence[nPC][nCM], HOST_ID_LEN+sizeof(short), (char*)&monbuf,
						   0, pprgGlobal->getvlinks(nPC),
						   PLACE_READ_SEND, nPC, lPoints);

	/* 2001/11/05 APT01-105不具合修正 mod by S.Nakata (S) */
	/* FinsSendData関数でエラーの場合は、受信しないように修正 */
	if(iRet != 1 ||
	   wincmn->getnNowError1() == FINS_SEND_ERROR1 && wincmn->getnNowError2() == FINS_SEND_ERROR2 ) {
		/* 2001/11/05 APT01-105不具合修正 mod by S.Nakata (E) */
		pprwGlobal->setoncommok(1);				//	メッセージ通信再開
		//	セマフォの開放
		ReleaseMutex( ppvmMsg->hRxTxCM );
		return -1;
	}

	///	メッセージ送信時間をセットしておく
#ifdef	_LINUX
	(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
#else /*_LINUX*/
	SYSTEMTIME stNow;
	GetSystemTime(&stNow);				//	メッセージ送信時間
	SystemTimeToFileTime(&stNow, &ppvmMsg->ftLastSend);
#endif /*_LINUX*/

#ifndef	_LINUX
	while(1){	//	読み出しの受信
		iRet = PNLReadReceiveMsg(pprwGlobal, nPC, ppvmMsg,pVal,monbuf.nLen);
		if(iRet == 0){		// not yet
			Sleep(10);
			continue;
		}
		break;
	}
#else  /*!_LINUX*/
	/* 00/10/13 一括改造 */
	iRet = PNLReadReceiveMsg(pprwGlobal, nPC, ppvmMsg, pVal, monbuf.nLen );
#endif  /*!_LINUX*/

	pprwGlobal->setoncommok(1);				//	メッセージ通信再開

	//	セマフォの開放
	ReleaseMutex(ppvmMsg->hRxTxCM);
	
	
	pprgGlobal->setWriteType( WRITE_TYPE_NON );
	pprgGlobal->setAddrIndexType( WRITE_TYPE_NON );
	
	return (iRet==1)? 0:-1;
}

/**
 * タグデバイスの読み込み(通信を実施)を行う関数です。\n
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param int nPC \n
 * 			I: PC番号（現状０固定） \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 書込み用アドレス構造体 \n
 * @param void *pVal \n
 * 			O: 読出し値を返すバッファのポインタ \n
 * @param long lPoints \n
 * 			I: 読出し要求点数（０～） \n
 * @param long lOffset \n
 * 			I: アドレスOFFSET値（０～） \n
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @see IPSSGetMemData()
 * @todo 1. 2009.02.16 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲ無で動作させるため、ﾘﾄﾗｲ無ﾌﾗｸﾞ追加
 *
 */
short WINAPI PNLReadTagDevice(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,
							 PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry)
{
	ASSERT((nPC >= 0) && (nPC < MAX_NETPC));
	ASSERT((nCM >= 0) && (nCM < MAX_CMID));

	PPANEL_RUN_WINDOW pprwGlobal;
	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	ASSERT(pprwGlobal != NULL);

	PPANEL_VLK_MSG ppvmMsg = NULL;					//	メッセージ通信用
	int iRet = 0;

	ppvmMsg = pprwGlobal->getpvmmsg();				// 2000.1.27
	
	if ( pprwGlobal->getonerrormes() == 1 ){	//	メッセージエラー中はだめ
		return(-1);
	}
	if ( pprgGlobal->getonerror() == 1 ){		//	共有メモリエラー中はだめ
		return(-1);
	}
	
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ){
		return(-1);								//	接続しない
	}
	if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ){
		return(-1);								//	接続していない
	}

	pprwGlobal->setoncommok( 0 );				//	メッセージ通信停止

	//	セマフォの取得
	WaitForSingleObject( ppvmMsg->hRxTxCM, INFINITE );//	通信バッファ使用排他

	//-------------------------------------------
	WaitForSingleObject( ppvmMsg->hVal, INFINITE );	//	データバッファ使用排他

	WORD wLen = GetAddressNumDataSize( paddressV->nType );

	//パラメータのリセット
	pprgGlobal->setWriteType( WRITE_TYPE_NON );
	pprgGlobal->setAddrIndexType( WRITE_TYPE_NON );

	_TCHAR szBuf[STRING_MAX]	 = {0};
	short nIndex = ( short )lOffset;
	iRet = GetTagDeviceString( pprgGlobal, nPC, nCM, paddressV, nIndex, szBuf );
	if( iRet == 0 ){						// wrong address
		pprwGlobal->setoncommok(1);			//	メッセージ通信再開
		ReleaseMutex(ppvmMsg->hVal);
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return -1;
	}

	//	デバイス名はMBCS
	ENT_MON_HOST monbuf			 = {0};
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, monbuf.szHost, HOST_ID_LEN, NULL, NULL);
	monbuf.nLen = (short)(wLen * lPoints);

	ReleaseMutex(ppvmMsg->hVal);

	//-----------------------------------------------------------
	///	読み出し要求送信
	/// todo 3. リトライフラグがONの場合、ファンクションIDを変える
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +	CM_MAX * MAX_NETPC;
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_READ, noRetry?FUNC_READREQ_NORETRY:FUNC_READREQ,
						   ppvmMsg->ulSequence[nPC][nCM], HOST_ID_LEN+sizeof(short), (char*)&monbuf,
						   0, pprgGlobal->getvlinks(nPC),
						   PLACE_READ_SEND, nPC, lPoints);

	if(iRet != 1 || wincmn->getnNowError1() == FINS_SEND_ERROR1 && wincmn->getnNowError2() == FINS_SEND_ERROR2 ) {
		/* 2001/11/05 APT01-105不具合修正 mod by S.Nakata (S) */
		/* FinsSendData関数でエラーの場合は、受信しないように修正 */
		iRet = -1;
	}else{
		///	メッセージ送信時間をセットしておく
		(void)_os_getime( &ppvmMsg->tsLastSend.time, &ppvmMsg->tsLastSend.tick );
		iRet = PNLReadReceiveMsg(pprwGlobal, nPC, ppvmMsg, pVal, monbuf.nLen );
	}
	pprwGlobal->setoncommok(1);			//	メッセージ通信再開
	ReleaseMutex(ppvmMsg->hRxTxCM);		//	セマフォの開放

	return (iRet==1)? 0:-1;
}

/**
 * タグデバイスの文字列情報を取得する関数です。\n
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param int nPC \n
 * 			I: PC番号（現状０固定） \n
 * @param int nCM \n
 * 			I: CM番号（現状０固定） \n
 * @param PADDRESS_NUM paddressV \n
 * 			I: 書込み用アドレス構造体 \n
 * @param _TCHAR _nIndex \n
 * 			O: 読出し値を返すバッファのポインタ \n
 *
 * @return long 0:正常終了 / -1:異常終了  \n
 *
 * @todo 1.	2011.02.01 [APT10-046] Trajexiaで16384以上のインデックスを設定するとエラーになる(_nIndexの型をshort→long)
 */
short WINAPI GetTagDeviceString(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,
							  PADDRESS_NUM paddressV, long _nIndex, _TCHAR szBuf[STRING_MAX] )
{
	PPANEL_RUN_WINDOW pprwGlobal;
	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	PANEL_USER_DLL pudData;
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);

	int iRet = 0;
	if( _nIndex > 0 ){
		PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex = pprgGlobal->getstruct2stringindex( nCM );
		if( procStruct2StringIndex == NULL ){
			return 0;
		}
		iRet = procStruct2StringIndex( &pudData,&paddressV->data.localdevDev, szBuf, _nIndex, PNLLD_TYPE_COMM );
	} else {
		PNLLDSTRUCT2STRING procStruct2String = pprgGlobal->getstruct2string( nCM );
		if( procStruct2String == NULL ){
			return 0;
		}
		// インデックス無しの最初のアドレス文字列作成
		iRet = procStruct2String( &pudData, &paddressV->data.localdevDev, szBuf, PNLLD_TYPE_COMM );
	}

	return iRet;
}
