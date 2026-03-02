/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2008								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: mvDecode_Modbus.cpp											*/
/* 処 理 概 要: Modbus機器用アドレス文字列のデコード						*/
/****************************************************************************/

/****************************************/
/*	インクルードファイル				*/
/****************************************/
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad

#define _OPT_PROTOS
#include "VlaCommonInclude.h"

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


/****************************************/
/*	Private関数							*/
/****************************************/
///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDCalcModbusDispString\
* 表示用アドレスの計算処理 - Modbus専用関数\
*
* @param POMRON_DEVICE	pOmDev \
*         I: デバイス構造体 \
* @param HOST			*pHost \
*		   I:ホスト情報\
* @param long&			*pHost \
*		   I:ホスト情報\
* @param long&			*pHost \
*		   I:ホスト情報\
*
* @return int TRUE:OK/FALSE:NG \
* @see PNLLDStringFromLDStruct_Modbus() \
*
* @note 	2007.01.15 [NSV800] Modbus RTU対応 新規作成 \
*/

static int PNLLDCalcModbusDispString( POMRON_DEVICE pOmDev, HOST* pHost, long& lAddress, long& nBitPos )
{
	if( IS_MODBUS_BIT_ADDRESS( pOmDev->nDev ) ){
		lAddress = pOmDev->lAddress * 16 + pOmDev->nBitPos;
		// Modiconアドレスの場合、通信用にladdressが-1されているので表示用では+1しておく
		if( pHost->wTarget == PLC_TYPE_MODBUS_MODICON ){
			lAddress += 1;
		}
	}else{
		// Modiconアドレスの場合、通信用にladdressが-1されているので表示用では+1しておく
		if( pHost->wTarget == PLC_TYPE_MODBUS_MODICON ){
			lAddress = pOmDev->lAddress + 1;
			nBitPos = 16 - pOmDev->nBitPos;
		}else{
			lAddress = pOmDev->lAddress;
			nBitPos = pOmDev->nBitPos;
		}
	}
	
	return 0;
}

/****************************************/
/*	public関数							*/
/****************************************/
///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDStringFromLDStruct_Modbus\
* アドレス構造体→アドレス文字列変換 - Modbus専用関数\
* 内部がオムロンデバイスであり、アドレスが特殊でない（アドレスオフセットとビット位置のみ）
* の場合の変換処理。それ以外の場合、この関数をテンプレートとしてアドレスの表示フォーマット等に変更が必要。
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
*         I: 変換形式	PNLLD_TYPE_COMM		:0	通信I/F形式/ \
*						PNLLD_USER_IMAGE	:1	ユーザ入力イメージ形式/ \
* 						PNLLD_DEVICE_KIND	:2	デバイス種別のみ \
*
* @return int TRUE:OK/FALSE:NG \
* @see PNLLDStringFromLDStruct() \
*
* @note 	2007.01.08 [NSV800] Modbus RTU対応 新規作成 \
*/
int PNLLDStringFromLDStruct_Modbus(
	 void 			*pHandle,	// (i)部品ハンドル
	 HOST			*pHost,		// (i)ホスト情報ハンドル
	 POMRON_DEVICE	pOmDev,		// (i)デバイス文字列
	 _TCHAR			*pszString,	// (o)変換文字列
	 WORD			nType)		// (i)変換フラグ
{
	WCHAR wStringWork[STRING_MAX_CHAR+1]	= {0};	// アドレス文字列作成用バッファ
	CHAR  cStringWork[STRING_MAX_CHAR+1]	= {0};	// アドレス文字列作成用バッファ
	PAREA_LIST_FILE_DATA pAreaList = NULL;			// エリアリスト構造体へのポインタ
	
	// 対象のアドレスのエリアリスト位置を取得する
	pAreaList = IPSSGetAreaListPosition( pHandle, pOmDev );
	if( !pAreaList ){
		return FALSE;
	}
	
	// ビットデバイスでは表示アドレスが異なる
	ULONG addr = pOmDev->lAddress;
	UINT figure = 0;
	UINT uiMax = pAreaList->wMax;
	int nDeviceType = 0;

	// 各種デバイス情報をセット、
	if( PNLLDPrepareDevice( pAreaList, nType, pszString, nDeviceType ) == 1 ){
		return TRUE;
	}

	char szAddrFormat[STRING_MAX_CHAR + 1] = {0};		// アドレス表示用フォーマット
	
	// アドレスに応じた表示用フォーマット文字列の指定
	if( nType == PNLLD_USER_IMAGE ){
		if( pOmDev->bBit ){
			WideCharToMultiByte( CP_ACP, 0, pAreaList->szBitFormat, -1, szAddrFormat, sizeof( szAddrFormat ), NULL, NULL );
		}else{
			WideCharToMultiByte( CP_ACP, 0, pAreaList->szWordFormat, -1, szAddrFormat, sizeof( szAddrFormat ), NULL, NULL );
		}
	}
	
	// 基数およびデバイスに応じたアドレス文字列作成処理
	while (0 < uiMax) { 
		uiMax /= 10, figure++; 
	}

	// アドレス表示用：フォーマットに応じてそれぞれのパラメータをセットする。
	if( nType == PNLLD_USER_IMAGE ){
		// マルチバイトのフォーマットにあわせるため、一度全てマルチバイトにする。
		char szAreaType[STRING_MAX_CHAR + 1] = {0};			// デバイス名
		char szHostName[STRING_MAX_CHAR + 1] = {0};			// ホスト名
		char szAddrString[STRING_MAX_CHAR + 1] = {0};		// アドレス表示用
		WideCharToMultiByte( CP_ACP, 0, pAreaList->szAreaType, -1, szAreaType, sizeof( szAreaType ), NULL, NULL );
		WideCharToMultiByte( CP_ACP, 0, pHost->szHostName, -1, szHostName, sizeof( szAreaType ), NULL, NULL );

		// 表示用アドレスの計算
		long lAddress = 0;
		long nBitPos = 0;
		PNLLDCalcModbusDispString( pOmDev, pHost, lAddress, nBitPos );
		
		if( pOmDev->bBit ){
			sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, lAddress, nBitPos );
		}else{
			sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, lAddress );
		}
		
		MultiByteToWideChar( 0, 1, ( LPSTR )szAddrString, -1, pszString, (int)(strlen( szAddrString ) + 1) );	//[NSV3 Porting]
		
		// モニタ登録用：全て10進で送信する
	}else if( nType == PNLLD_TYPE_COMM ){
		sprintf( cStringWork,"%d:",pHost->wHostID );
		MultiByteToWideChar( 0, 1, ( LPSTR )cStringWork, -1, wStringWork, sizeof( wStringWork )/sizeof( WCHAR ) );
		// [ホストID]:[デバイス種別]
		wcscat( pszString, wStringWork );
		
		// [ホストID]:[デバイス種別]
		wcscat( pszString, pAreaList->szDataPoint );
		
		// [ホストID]:[デバイス種別][アドレスのオフセット]
		sprintf(cStringWork,"%0*d",figure, (int)addr);		//[NSV3 Porting]
		MultiByteToWideChar( 0, 1, ( LPSTR )cStringWork, -1, wStringWork, sizeof( wStringWork )/sizeof( WCHAR ) );
		wcscat(pszString, wStringWork);
		
	}else{
		return FALSE;
	}
	
	// ビット位置、インデックスがあった場合に文字列を作成
	if( PNLLDSetAdditionString( pAreaList, pOmDev, nType, pOmDev->nBitPos, pszString ) ){
		return FALSE;
	}
	
	return TRUE;
}

