/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2007								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: mvDecode_DF1.cpp											*/
/* 処 理 概 要: DF1用アドレス文字列のデコード								*/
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

///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDSetAdditionString \
* ビット設定、インデックス設定がある場合に文字列を作成します。
*
* @param PAREA_LIST_FILE_DATA pAreaList \
*         I: エリアリストのポインタ \
* @param POMRON_DEVICE		pOmDev \
*         I: オムロンアドレス情報構造体 \
* @param int nType \
*         I: 変換形式	PNLLD_TYPE_COMM		:0	通信I/F形式/ \
*						PNLLD_USER_IMAGE	:1	ユーザ入力イメージ形式/ \
* 						PNLLD_DEVICE_KIND	:2	デバイス種別のみ \
* @param int			nBitPos \
*		   I:実際のビット位置（主にPNLLD_USER_IMAGE時に必要）
* @param _TCHAR		*pszString \
*         O: 変換後のデバイス文字列 \
*
* @return int TRUE:OK/FALSE:NG \
* @see PNLLDStringFromLDStruct_DF1_typeSLC(),PNLLDStringFromLDStruct_DF1_typeCTRL \
*
* @note 	2007.09.19 [NSV800] RockWell DF1 新規作成 \
*/
static int PNLLDSetAdditionStringDF1( PAREA_LIST_FILE_DATA pAreaList, POMRON_DEVICE pOmDev, int nType, int nBitPos, TCHAR* pszString )
{
	if( !pAreaList || !pOmDev || !pszString ){
		return -1;
	}
	
	// ビット指定の場合アドレス文字列を結合します。
	// ビット位置作成に失敗の場合はreturn
	if( pOmDev->bBit ){
		int nOrgBitPos = pOmDev->nBitPos;		// 元の値を保持
		// 表示用の場合特殊フォーマットのものがある。
		if( nType == PNLLD_USER_IMAGE ){
			pOmDev->nBitPos = nBitPos;
		}
		if( PNLLDMakeAddStrBitPos( pOmDev, pAreaList, nType, pszString ) ){
			pOmDev->nBitPos = nOrgBitPos;
			return -1;
		}
		pOmDev->nBitPos = nOrgBitPos;
	}
	
	// インデックスの指定の場合、記号追加(RUNは事前にアドレスにOFFSET足すため処理通らない)
	if( pOmDev->bIndex ){
		TCHAR szRelay [10] = {0};
		_stprintf( szRelay, TEXT("i%1d"), pOmDev->nIndexNo );
		_tcscat( pszString, szRelay );
	}
	
	return 0;
}


///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDStringFromLDStruct_DF1_typeSLC \
* アドレス構造体→アドレス文字列変換 - DF1(SLC,PLC5)専用関数\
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
* @note 	2007.09.19 [NSV800] RockWell DF1 新規作成 \
*/
int PNLLDStringFromLDStruct_DF1_typeSLC (
	 void 			*pHandle,	// (i)部品ハンドル
	 HOST			*pHost,		// (i)ホスト情報ハンドル
	 POMRON_DEVICE	pOmDev,		// (i)デバイス文字列
	 _TCHAR			*pszString,	// (o)変換文字列
	 WORD			nType)		// (i)変換フラグ
{
	WORD	wTotal					= 0;	// エリアリスト数
	WORD	wDev					= 0;	// デバイス種別
	WCHAR wWk[STRING_MAX_CHAR+1]	= {0};	// アドレス文字列作成用バッファ
	CHAR  cWk[STRING_MAX_CHAR+1]	= {0};	// アドレス文字列作成用バッファ
	PAREA_LIST_FILE_DATA pAreaList = NULL;	// エリアリスト構造体へのポインタ
	
	// 対象のアドレスのエリアリスト位置を取得する
	pAreaList = IPSSGetAreaListPosition( pHandle, pOmDev );
	if( !pAreaList ){
		return FALSE;
	}
	
	// ビットデバイスでは表示アドレスが異なる
	ULONG addr = pOmDev->lAddress;
	UINT figure = 0;
	UINT uiMax = ADDR_OFFSET_MAX;
	int nDeviceType = 0;

	// 各種デバイス情報をセット、
	if( PNLLDPrepareDevice( pAreaList, nType, pszString, nDeviceType ) == 1 ){
		return TRUE;
	}

	char szAddrFormat[STRING_MAX_CHAR + 1] = {0};		// アドレス表示用フォーマット
	
	// アドレスに応じた表示用フォーマット文字列の指定
	if( nType == PNLLD_USER_IMAGE ){
		// O,I,Sは違うアドレスフォーマット
		// O,I
		if( pOmDev->nDev == 6 || pOmDev->nDev == 25 ){
			if( pHost->wTarget == PLC_TYPE_DF1_SLC ){
				strcpy( szAddrFormat, "%s:%s:%04d.%03d" );
			}else{
				// PLC5は8進
				strcpy( szAddrFormat, "%s:%s:%04o" );
			}
			// S
		}else if( pOmDev->nDev == 23 ){
			strcpy( szAddrFormat, "%s:%s:%04d" );
			// T,C,R
		}else if( IS_DF1_INDEX_SP_ADDR( pOmDev->nDev ) ){
			strcpy( szAddrFormat, "%s:%s%04d:%04d.%03d" );
		}else{
			strcpy( szAddrFormat, "%s:%s%04d:%04d" );
		}
	}
	
	int nElement	= 0;	// エレメント番号
	int nFileNo		= 0;	// ファイル番号
	int nWord		= 0;	// ワード番号
	int nBitPos		= 0;	// ビット番号
	
	// エレメント番号、ワード番号、ビット番号の取得
	IPSSGetElementNumber( pOmDev, pHost->wTarget, nWord, nElement, nBitPos );
	
	PDF1_DEVICE pDF1Dev = ( PDF1_DEVICE )pOmDev;		// DF1用のデバイス構造体に変換
	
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
		
		// O,I
		if( pOmDev->nDev == 6 || pOmDev->nDev == 25 ){
			if( pHost->wTarget == PLC_TYPE_DF1_SLC ){
				sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, nElement, nWord );
			}else{
				// PLC5は8進
				sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, nElement );
			}
			// S
		}else if( pOmDev->nDev == 23 ){
			sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, nElement );
			// T,C,R,ST					
		}else if( IS_DF1_WORD_NUM( pOmDev->nDev ) ){
			sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, pDF1Dev->nFileNumber, nElement, nWord );
			// それ以外
		}else{
			sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, pDF1Dev->nFileNumber, nElement );
		}
		// 文字列をWCHARに変換
		MultiByteToWideChar( 0, 1, ( LPSTR )szAddrString, -1, pszString, (int)( strlen( szAddrString ) + 1 ) );	//[NSV3 Porting]
		
		// モニタ登録用：全て10進で送信する
	}else if( nType == PNLLD_TYPE_COMM ){
		sprintf( cWk,"%d:",pHost->wHostID );
		MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
		// [ホストID]:[デバイス種別]
		wcscat( pszString, wWk );
		
		// [ホストID]:[デバイス種別]
		wcscat( pszString, pAreaList->szDataPoint );
		
		// [ホストID]:[デバイス種別][アドレスのオフセット]
		sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
		MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
		wcscat(pszString, wWk);
		
	}else{
		return FALSE;
	}
	
	// ビット位置、インデックスがあった場合に文字列を作成
	if( PNLLDSetAdditionStringDF1( pAreaList, pOmDev, nType, nBitPos, pszString ) ){
		return FALSE;
	}
	
	return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDStringFromLDStruct_DF1_typeCTRL \
* アドレス構造体→アドレス文字列変換 - DF1(SLC,PLC5)専用関数\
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
* @note 	2007.09.19 [NSV800] RockWell DF1 新規作成 \
*/
int PNLLDStringFromLDStruct_DF1_typeCTRL (
	  void 			*pHandle,	// (i)部品ハンドル
	  HOST			*pHost,		// (i)ホスト情報ハンドル
	  POMRON_DEVICE	pOmDev,		// (i)デバイス文字列
	  _TCHAR			*pszString,	// (o)変換文字列
	  WORD			nType)		// (i)変換フラグ
{
	int		i						= 0;	// ループカウンタ
	WORD	wTotal					= 0;	// エリアリスト数
	WORD	wDev					= 0;	// デバイス種別
	WCHAR wWk[STRING_MAX_CHAR+1]	= {0};	// アドレス文字列作成用バッファ
	CHAR  cWk[STRING_MAX_CHAR+1]	= {0};	// アドレス文字列作成用バッファ
	PAREA_LIST_FILE_DATA pAreaList = NULL;	// エリアリスト構造体へのポインタ
	
	// 対象のアドレスのエリアリスト位置を取得する
	pAreaList = IPSSGetAreaListPosition( pHandle, pOmDev );
	if( !pAreaList ){
		return FALSE;
	}
	
	// ビットデバイスでは表示アドレスが異なる
	ULONG addr = pOmDev->lAddress;
	UINT figure = 0;
	UINT uiMax = ADDR_OFFSET_MAX;
	UINT nKind = 0;
	int nDeviceType = 0;

	// 各種デバイス情報をセット、
	if( PNLLDPrepareDevice( pAreaList, nType, pszString, nDeviceType ) == 1 ){
		return TRUE;
	}
	
	char szAddrFormat[STRING_MAX_CHAR + 1] = {0};		// アドレス表示用フォーマット
	
	// アドレスに応じたフォーマット文字列の指定
	if( nType == PNLLD_USER_IMAGE ){
		strcpy( szAddrFormat, "%s:%s%04d:%04d" );
	}
	
	int nElement	= 0;	// エレメント番号
	int nFileNo		= 0;	// ファイル番号
	int nWord		= 0;	// ワード番号
	int nBitPos		= 0;	// ビット番号
	
	// エレメント番号、ワード番号、ビット番号の取得
	IPSSGetElementNumber( pOmDev, pHost->wTarget, nWord, nElement, nBitPos );
	
	PDF1_DEVICE pDF1Dev = ( PDF1_DEVICE )pOmDev;		// DF1用のデバイス構造体に変換
	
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
		
		sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, pDF1Dev->nFileNumber, nElement );
		
		// 文字列をWCHARに変換
		MultiByteToWideChar( 0, 1, ( LPSTR )szAddrString, -1, pszString, (int)(strlen( szAddrString ) + 1) );	//[NSV3 Porting]
		
		// モニタ登録用：全て10進で送信する
	}else if( nType == PNLLD_TYPE_COMM ){
		sprintf( cWk,"%d:",pHost->wHostID );
		MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
		// [ホストID]:[デバイス種別]
		wcscat( pszString, wWk );
		
		// [ホストID]:[デバイス種別]
		wcscat( pszString, pAreaList->szDataPoint );
		
		// [ホストID]:[デバイス種別][アドレスのオフセット]
		sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
		MultiByteToWideChar( 0, 1, ( LPSTR )cWk, -1, wWk, sizeof( wWk )/sizeof( WCHAR ) );
		wcscat(pszString, wWk);
		
	}else{
		return FALSE;
	}
	
	// ビット位置、インデックスがあった場合に文字列を作成
	if( PNLLDSetAdditionStringDF1( pAreaList, pOmDev, nType, nBitPos, pszString ) ){
		return FALSE;
	}

	return TRUE;
}


