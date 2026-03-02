/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2007								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: mvDecode_MelsecQMC.cpp										*/
/* 処 理 概 要: MelsecQ,QnA用アドレス文字列のデコード						*/
/****************************************************************************/

/****************************************/
/*	インクルードファイル				*/
/****************************************/

#define _OPT_PROTOS
#include "VlaCommonInclude.h"
#include "PNLLD.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/****************************************/
/*	デファイン定義						*/
/****************************************/

/****************************************/
/*	関数プロトタイプ宣言				*/
/****************************************/

/****************************************/
/*	外	部	宣	言						*/
/****************************************/

///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDStringFromLDStruct_MelsecQ_MC \
* アドレス構造体→アドレス文字列変換 - 三菱Qシリーズ（MCプロトコル）専用関数\
*
* @param void *pHandle \
*         I: 部品ハンドルのポインタ \
* @param HOST			*pHost \
*		   I:ホスト情報\
* @param PLOCAL_DEVICE	pLocDev \
*         I: デバイス構造体 \
* @param _TCHAR		*pszString \
*         O: 変換デバイス文字列 \
* @param WORD nType \
*         I: 変換形式 PNLLD_TYPE_COMM:0	通信I/F形式/ \
*					   PNLLD_USER_IMAGE:1	ユーザ入力イメージ形式/ \
* 					   PNLLD_DEVICE_KIND:2	デバイス種別のみ \
*
* @return int TRUE:OK/FALSE:NG \
* @see PNLLDStringFromLDStruct() \
*
* @note 	2007.08.03 [NSV700] 三菱Qシリーズ対応 新規作成 \
*/
int PNLLDStringFromLDStruct_MelsecQ_MC (
	void 			*pHandle,	// (i)部品ハンドル
	HOST			*pHost,		// (i)ホスト情報ハンドル
	POMRON_DEVICE	pOmDev,		// (i)デバイス文字列
	_TCHAR			*pszString,	// (o)変換文字列
	WORD			nType)		// (i)変換フラグ
{
	if( !pHandle || !pHost || !pOmDev || !pszString ){
		return FALSE;
	}
	
	int		i		 = 0;					// ループカウンタ
	WORD	wTotal	 = 0;					// エリアリスト数
	WORD	wDev	 = 0;					// デバイス種別
	WORD	wBankNo	 = 0;					// バンク番号
	PAREA_LIST_FILE_DATA pAreaList = NULL;	// エリアリスト構造体へのポインタ
	
	pAreaList = ( PAREA_LIST_FILE_DATA )IPSSGetPlcAreaList( pHandle, &wTotal );
	if( !pAreaList ) {
		return FALSE;
	}
	
	// 該当するデバイスタイプからアドレス文字列を作成する
	for( i = 0; i < wTotal; i++, pAreaList++ ){
		if( pHost->wTarget != pAreaList->wPlcType ){
			continue;
		}
		
		// デバイス種別
		wDev = pOmDev->nDev;
		
		// MI_ZR_START_ADDRESS(=64)以上は拡張ファイルレジスタなので、バンク番号を求める。
		if( wDev >= MI_ZR_START_ADDRESS && wDev <= MI_ZR_DEST_ADDRESS ){	// 64 ～ 129
			wBankNo = wDev - MI_ZR_START_ADDRESS;	// バンク番号
			wDev = MI_ZR_START_ADDRESS;
		}
		
		if( wDev == pAreaList->wAreaTypeID ){
			// ﾃﾞﾊﾞｲｽ種別のみの場合、該当ﾃﾞﾊﾞｲｽ種別文字列を返す
			if( nType == PNLLD_DEVICE_KIND ) {		
				wcscpy( pszString, pAreaList->szDataPoint );
				return TRUE;
			}
			
			// ビットデバイスでは表示アドレスが異なる 
			ULONG addr = pOmDev->lAddress;
			int nDeviceType = ( pAreaList->wDeviceType >> 8 ) & 0xf;	// デバイスタイプ
			
			// モニタ登録時はオムロンタイプ
			if( nType == PNLLD_TYPE_COMM ){
				nDeviceType = 0;
			}
			
			// ビットアドレスのワードアドレス指定の場合のアドレスオフセットの計算
			if( nDeviceType == 1 ){
				addr = addr * 16 + pOmDev->nBitPos;
			}
			
			// アドレス文字列フォーマットの作成
			// 三菱Qシリーズの場合、PNLLD_TYPE_COMM、PNLLD_USER_IMAGEで作成する文字列に違いはない。
			
			UINT figure = 0;				// 桁数
			UINT uiMax = pAreaList->wMax;	// アドレスオフセットの最大値
			UINT nKind = 0;					// 基数
			char szAddrFormatHost[STRING_MAX_CHAR + 1] = {0};		// ホスト部分のフォーマット
			char szAddrFormatExtR[STRING_MAX_CHAR + 1] = {0};		// 拡張ファイルレジスタフォーマット
			char szAddrFormatOffset[STRING_MAX_CHAR + 1] = {0};	// アドレス部フォーマット
			
			// 基数、ホスト文字列フォーマットの取得
			if( nType == PNLLD_TYPE_COMM ){
				nKind = ( pAreaList->wDeviceType >> 2 ) & 0x03; 
				strcpy( szAddrFormatHost, "%d:" );	// [ホストID]:
			}else if( nType == PNLLD_USER_IMAGE ) { 
				nKind = ( pAreaList->wDeviceType >> 6 ) & 0x03;
				strcpy( szAddrFormatHost, ":" );	// [ホスト名]:
			}
			
			// 文字列フォーマットの設定およびアドレスの表示桁数計算
			switch ( nKind ){
			case TYPE_IN_DEC:
				// 最大値の桁数を数える
				while( 0 < uiMax ){ 
					uiMax /= 10, figure++; 
				}
				strcpy( szAddrFormatOffset, "%0*d" );
				strcpy( szAddrFormatExtR, "%02d_" );
				break;
				
			case TYPE_IN_HEX:
				// 最大値の桁数を数える
				if( nType == PNLLD_TYPE_COMM ){
					while( 0 < uiMax ){ uiMax /= 16, figure++; }
				}else if( nType == PNLLD_USER_IMAGE ){
					while( 0 < uiMax ){ uiMax /= 10, figure++; }
				}else{
					return FALSE;
				}
				strcpy( szAddrFormatOffset, "%0*X" );
				break;
			}
			
			WCHAR wWk[STRING_MAX_CHAR+1] = {0};		// wchar文字列ワーク用
			CHAR  cWk[STRING_MAX_CHAR+1] = {0};		// char文字列ワーク用
			
			// 基数およびデバイスに応じたアドレス文字列作成処理
			// 拡張ファイルレジスタ (xxR)
			if( wDev == MI_ZR_START_ADDRESS ){
				if( nType == PNLLD_TYPE_COMM ){
					// [ホストID]:[デバイス種別]
					sprintf( cWk, szAddrFormatHost ,pHost->wHostID );
					MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					wcscat( pszString, wWk );
					wcscat( pszString, pAreaList->szDataPoint );
					
					// [ホストID]:[デバイス種別][バンク番号]_
					sprintf( cWk, szAddrFormatExtR, wBankNo );
					MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					wcscat( pszString, wWk );
					
					// [ホストID]:[デバイス種別][バンク番号]_[アドレスのオフセット]
					sprintf( cWk, szAddrFormatOffset, figure, addr );
					MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					wcscat( pszString, wWk );
				}else if( nType == PNLLD_USER_IMAGE ){
					wcscat( pszString, pHost->szHostName );
					MultiByteToWideChar( 0, 1, ( LPSTR )szAddrFormatHost, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					
					// [ホスト名]:[デバイス種別]
					wcscat( pszString, wWk );
					wcscat( pszString, pAreaList->szAreaType );
					
					// [ホスト名]:[デバイス種別][バンク番号]_
					sprintf( cWk, szAddrFormatExtR, wBankNo );
					MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					wcscat( pszString, wWk );
					
					// [ホスト名]:[デバイス種別][バンク番号]_[アドレスのオフセット]
					sprintf( cWk, szAddrFormatOffset, figure, addr );
					MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					wcscat( pszString, wWk );
				}else{
					return FALSE;
				}
				
				// 拡張ファイルレジスタ以外
			}else{
				if( nType == PNLLD_TYPE_COMM ){
					// [ホストID]
					sprintf( cWk, szAddrFormatHost, pHost->wHostID );
					MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					
					// [ホストID]:[デバイス種別]
					wcscat( pszString, wWk );
					wcscat( pszString, pAreaList->szDataPoint );
					
					// [ホストID]:[デバイス種別][アドレスのオフセット]
					sprintf( cWk, szAddrFormatOffset, figure, addr );
					MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					wcscat( pszString, wWk );
					
				}else if( nType == PNLLD_USER_IMAGE ){
					// [ホスト名]
					wcscat( pszString, pHost->szHostName );
					MultiByteToWideChar( 0, 1, ( LPSTR )szAddrFormatHost, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					
					// [ホスト名]:[デバイス種別]
					wcscat( pszString, wWk );
					wcscat( pszString, pAreaList->szAreaType );
					
					// [ホスト名]:[デバイス種別][アドレスのオフセット]
					sprintf( cWk, szAddrFormatOffset, figure, addr );
					MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
					wcscat( pszString, wWk );
				}else{
					return FALSE;
				}
			}
			
			// ビットデバイスをワードデバイスとして使用 （最後にWをつける）
			if( nDeviceType == 1 && !pOmDev->bBit ){
				TCHAR szRelay[10] = {0};
				_stprintf( szRelay, TEXT("W") );
				_tcscat( pszString, szRelay );
			}
			
			
			/////////////////////////////////////////////////////////////////
			// ワードデバイスのビット指定
			// @todo 下記の処理は今後も使うので関数化検討
			TCHAR szRelay[32] = {0};
			if( nDeviceType == 0 && pOmDev->bBit ){
				if( pOmDev->nBitPos < 16 && nType == PNLLD_TYPE_COMM ){
					// モニタ用アドレスの基数によるビット位置文字列の作成
					switch( pAreaList->wDeviceType & 0x03 ){
					case 0:// 10進
						_stprintf(szRelay, TEXT(".%02d"), pOmDev->nBitPos);
						break;
					case 1:// 16進
						_stprintf(szRelay, TEXT(".%01X"), pOmDev->nBitPos);
						break;
					case 2:// 8進
						_stprintf(szRelay, TEXT(".%01o"), pOmDev->nBitPos);
						break;
					default:
						return FALSE;
						break;
					}
				}else{
					//アドレス表示用の基数によるビット位置文字列の作成
					switch( ( pAreaList->wDeviceType >> 4 ) & 0x03 ){
						
					case 0:// 10進
						_stprintf(szRelay, TEXT(".%02d"), pOmDev->nBitPos);
						break;
					case 1:// 16進
						_stprintf(szRelay, TEXT(".%01X"), pOmDev->nBitPos);
						break;
					case 2:// 8進
						_stprintf(szRelay, TEXT(".%01o"), pOmDev->nBitPos);
						break;
					default:
						return FALSE;
						break;
					}				
				}
				// ビット文字列をアドレス文字列に追加
				_tcscat(pszString, szRelay);
			}		
			
			// インデックスの指定の場合、記号追加
			if( pOmDev->bIndex ){
				TCHAR szRelay[10] = {0};
				_stprintf( szRelay, TEXT("i%1d"), pOmDev->nIndexNo );
				_tcscat( pszString, szRelay );
			}
			return TRUE;
		}
	}
	
	return FALSE;
}
