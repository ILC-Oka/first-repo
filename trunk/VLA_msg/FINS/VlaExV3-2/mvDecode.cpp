/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2002								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: mvDecode.cpp												*/
/* 処 理 概 要: ホストIDのデコード											*/
/****************************************************************************/
// Date: 2018-08-22 ver 2.01 Linux Porting: Agiliad
/****************************************/
/*	インクルードファイル				*/
/****************************************/
#include <ctype.h>
#define _OPT_PROTOS
#include "VlaCommonInclude.h"
#include "PNLLD.h"
#include "C200com.h"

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
#ifndef _LINUX
//////////////////////////////////////////////////////////////////////////////////////
/// ＰＴメモリの範囲
//////////////////////////////////////////////////////////////////////////////////////
/// ＄Ｂの最大範囲の初期値を設定する
/// 2002.09.01 Ver3.0 PTメモリ拡張機能で追加 add by S.Nakata
static long PT_B_USER_MAX 	= 32767;		/// ユーザ領域の$B最大Bit範囲値(0～32767) 
static long PT_B_MAX 		= 65535;		/// システムとしてアクセス可能な$B最大Bit範囲値(0～65535)

/// 2003.03.18 NSV6:ﾃﾞﾊﾞｲｽﾗｵﾌﾞﾗﾘ機能強化
static long PT_HB_USER_MAX 	= 8191;			/// ユーザ領域の$HB最大Bit範囲値(0～8191) 
static long PT_HB_MAX 		= 16383;		/// システムとしてアクセス可能な$HB最大Bit範囲値(0～16381)

/// 2005.11.09 NSV6243A:PLCﾃﾞｰﾀﾄﾚｰｽ対応
static long PT_GB_MAX 		= 65535;		/// システムとしてアクセス可能な$GB最大Bit範囲値(0～65535)

#if defined(RUN)		// 00.12.19 K.Konomi RUNではiniファイルから読み込まないので初期値は2047にしておく

/// ＄Ｗの最大範囲の初期値を設定する
/// 2002.09.01 Ver3.0 PTメモリ拡張機能で追加 add by S.Nakata
static long PT_W_USER_MAX 	= 32767;		/// ユーザ領域の$W最大CH範囲値(0～32767) 
static long PT_W_MAX 		= 65535;		/// システムとしてアクセス可能な$W最大CH範囲値(0～65535)

/// 2003.03.18 NSV6:ﾃﾞﾊﾞｲｽﾗｵﾌﾞﾗﾘ機能強化
static long PT_HW_USER_MAX 	= 8191;			/// ユーザ領域の$HW最大CH範囲値(0～8191) 
static long PT_HW_MAX 		= 16383;		/// システムとしてアクセス可能な$HW最大CH範囲値(0～16383)

/// 2005.11.09 NSV6243A:PLCﾃﾞｰﾀﾄﾚｰｽ対応
static long PT_GW_MAX 		= 65535;		/// システムとしてアクセス可能な$GW最大CH範囲値(0～65535)
#else

/// ＄Ｗの最大範囲の初期値を設定する
/// 2002.09.01 Ver3.0 PTメモリ拡張機能で追加 add by S.Nakata
static long PT_W_USER_MAX 	= 32767;		/// ユーザ領域の$W最大CH範囲値(0～32767) 
static long PT_W_MAX 		= 65535;		/// システムとしてアクセス可能な$W最大CH範囲値(0～65535)

/// 2003.03.18 NSV6:ﾃﾞﾊﾞｲｽﾗｵﾌﾞﾗﾘ機能強化
static long PT_HW_USER_MAX 	= 8191;			/// ユーザ領域の$HW最大CH範囲値(0～8191) 
static long PT_HW_MAX 		= 16381;		/// システムとしてアクセス可能な$HW最大CH範囲値(0～16381)

#endif

static long HEX_EDIT_MODE = -1;
#endif
const struct comms_data_type C200H_series_SPU[] = {
	{ 'L',	'M',   0, 32767, DEC4, DATA_SHORT},		// ＳＰＵ収集用
		0};

///////////////////////////////////////////////////////////////////////
/**
* PNLLDMakeAddStrBitPos \
* ビット指定のアドレスである場合にビット位置文字列を結合して返す関数です。\n
*
* @param	POMRON_DEVICE		pOmDev \n
*				I: アドレス情報構造体
* @param	PAREA_LIST_FILE_DATA	pAreaList \n
*				I: エリアリスト情報
* @param	int	nType \n
*     		    I: 変換形式	PNLLD_TYPE_COMM		:0	通信I/F形式/ \
*							PNLLD_USER_IMAGE	:1	ユーザ入力イメージ形式/ \
* 							PNLLD_DEVICE_KIND	:2	デバイス種別のみ（この関数ではありえない） \
* @param	_TCHAR		*pszString \n
*				O: 変換デバイス文字列
*
* @return	int 0:正常 0以外:異常
* @see		PNLLDStringFromLDStruct_DF1_typeSLC(),PNLLDStringFromLDStruct_DF1_typeCTRL()
*
* @note		2007.09.25 [NSV800] マルチベンダ RockWell DF1対応 共通処理のため関数化 \n
								この関数ではビットポジション（pOmDev->nBitPos）の値をチェックしません。\n
*/
int PNLLDMakeAddStrBitPos( POMRON_DEVICE pOmDev, PAREA_LIST_FILE_DATA pAreaList, WORD nType, _TCHAR* pszString )
{
	// 引数チェック
	if( !pOmDev || !pAreaList || !pszString || nType >= PNLLD_DEVICE_KIND ){ return -1; }
	
	char szRelay[10]		= {0};		// ビット位置格納用バッファ
	char szBitFormat[10]	= {0};		// アドレスフォーマット文字列格納用
	WCHAR szwRelay[10]		= {0};		// ビット位置格納用バッファ(WCHAR)		

	int i = 0; // ループカウンタ
	int nDeviceType = ( pAreaList->wDeviceType >> 8 ) & 0xf;	// 対象アドレスのデバイスタイプ(MultiVendor.h参照)
	
	// 表示用および通信用でビット位置基数の参照先が違う
	int nUnit = ( nType == PNLLD_TYPE_COMM ) ? pAreaList->wDeviceType & 0x03 : ( pAreaList->wDeviceType >> 4 ) & 0x03;
	
	// 表示用および通信用でビット位置の区切り文字が違うのでテーブルを分ける
	const PNLLD_DEVICE_TABLE* pBitDevTable = ( nType == PNLLD_TYPE_COMM ) ? PNLLDBitCommDevTable : PNLLDBitDispDevTable;

	if( pOmDev->bBit ){
		// 対象のビットフォーマットを検索して取得
		for( i = 0; i < sizeof( PNLLDBitDispDevTable )/sizeof( PNLLD_DEVICE_TABLE ); i++ ){
			if( pBitDevTable->nDeviceType == nDeviceType && pBitDevTable->nUnit == nUnit ){
				// ビットフォーマットを取得し、作成した文字列をつけて返す。
				sprintf( szRelay, pBitDevTable->szBitFormat, pOmDev->nBitPos );
				MultiByteToWideChar( 0, 1, ( LPCSTR )szRelay, -1, szwRelay, (int)(strlen( szRelay ) + 1) );	//[NSV3 Porting]
				_tcscat( pszString, szwRelay );
				return 0;
			}
			pBitDevTable++;
		}
		// テーブルから見つからない場合、不正なアドレスとして処理
		if( i >= sizeof( PNLLDBitDispDevTable )/sizeof( PNLLD_DEVICE_TABLE ) ){
			return -1;
		}
		
	}else{
		// ビット指定で無い場合は処理しない
		return 0;
	}

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDPrepareDevice \
* 文字列作成前にデバイスの情報を取得します。
* また、デバイスタイプの処理の場合はデバイス文字列をセットして返します。
*
* @param PAREA_LIST_FILE_DATA pAreaList \
*         I: エリアリストのポインタ \
* @param int nType \
*         I: 変換形式	PNLLD_TYPE_COMM		:0	通信I/F形式/ \
*						PNLLD_USER_IMAGE	:1	ユーザ入力イメージ形式/ \
* 						PNLLD_DEVICE_KIND	:2	デバイス種別のみ \
* @param _TCHAR		*pszString \
*         O: 変換デバイス文字列 \
* @param int&			nDeviceType \
*		   O:アドレスのデバイスタイプ\
*
* @return int TRUE:OK/FALSE:NG \
* @see PNLLDStringFromLDStruct_DF1_typeSLC(),PNLLDStringFromLDStruct_DF1_typeCTRL \
*
* @note 	2007.09.19 [NSV800] RockWell DF1 新規作成 \
*/
int PNLLDPrepareDevice( PAREA_LIST_FILE_DATA pAreaList, int nType, TCHAR* pszString, int& nDeviceType )
{
	if( !pAreaList || !pszString ){
		return -1;
	}
	
	// ﾃﾞﾊﾞｲｽ種別のみの場合、該当ﾃﾞﾊﾞｲｽ種別文字列を返す
	if( nType == PNLLD_DEVICE_KIND ){
		// CIOの場合空の文字列になっているので"CIO"をセットしておく
		if( IS_COMM_TYPE_CIO( pAreaList->FinsWordKind ) ){
			wcscpy( pszString, pAreaList->SysAddr );
		}else{
			// EM0～EM6
			// エリアリストには"EM0_"のように記述して有るのでCPROCで認識できるよう'_'を除く
			if( pAreaList->wAreaTypeID >= 12 && pAreaList->wAreaTypeID <= 18 ){
				wcsncpy( pszString, pAreaList->szDataPoint, 3 );
			}else{
				wcscpy( pszString, pAreaList->szDataPoint );
			}
		}
		return 1;
	}
	
	// デバイスタイプの設定
	nDeviceType = ( pAreaList->wDeviceType >> 8 ) & 0xf;
	
	return 0;
}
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
int PNLLDSetAdditionString( PAREA_LIST_FILE_DATA pAreaList, POMRON_DEVICE pOmDev, int nType, int nBitPos, TCHAR* pszString )
{
	if( !pAreaList || !pOmDev || !pszString ){
		return -1;
	}
	
	// ビット指定の場合アドレス文字列を結合します。
	// ビット位置作成に失敗の場合はreturn
	if( pOmDev->bBit && nType == PNLLD_TYPE_COMM ){
		if( PNLLDMakeAddStrBitPos( pOmDev, pAreaList, nType, pszString ) ){
			return -1;
		}
	}
	
	// インデックスの指定の場合、記号追加(RUNは事前にアドレスにOFFSET足すため処理通らない)
	if( pOmDev->bIndex ){
		TCHAR szRelay [10] = {0};
		//_stprintf( szRelay, ("i%1d"), pOmDev->nIndexNo );		//[NSV3 Porting]
		swprintf((WCHAR*) szRelay, ("i%1d"), pOmDev->nIndexNo );		//[NSV3 Porting]: 117,118,145,156
		_tcscat( pszString, szRelay );
	}
	
	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDGeneralStringFromLDStruct\
* アドレス構造体→アドレス文字列変換 - 汎用関数\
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
*								Modbusで作成したが、今後はこの関数ですべて対応可能。
*/
int PNLLDGeneralStringFromLDStruct(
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
	//printf("szAddrFormat(%s)\n",szAddrFormat);
	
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

		if( pOmDev->bBit ){
			sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, pOmDev->lAddress, pOmDev->nBitPos );
		}else{
			sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, pOmDev->lAddress );
		}
		
		// 文字列をWCHARに変換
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
// ==========================================================================
/**
* PNLLDStringFromLDStruct_PT \
* アドレス構造体→アドレス文字列変換 - ＰＴメモリの場合\n
* @param void			*pHandle \n
*         I: ホスト情報ハンドル
* @param PLOCAL_DEVICE	pLocDev \n
*         I: デバイス構造体
* @param _TCHAR		*pszString \n
*         O: 変換デバイス文字列
* @return int TRUE:OK/FALSE:NG
* @see 
* @note 
* @todo 1. 2004.03.18 NSV6:$HB/HW種別追加する 
* @todo 2. 2004.03.22 NSV6:SW37拡張する 
* @todo 3. 2004.03.25 $SB48-50拡張
* @todo 4. 2003.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
* @todo 5. 2005.11.09 [NSV6243A]:$GB/GW種別追加する 
*/
int PNLLDStringFromLDStruct_PT (
	void			*pHandle,	// (i)ホスト情報ハンドル
	PLOCAL_DEVICE	pLocDev,	// (i)デバイス文字列
	_TCHAR			*pszString)	// (o)変換文字列
{
	POMRON_DEVICE pOmDev;
	pOmDev = (POMRON_DEVICE) pLocDev;
	
#ifdef _LINUX
	_stprintf(pszString,TEXT(""));
#else
	_tcscpy (pszString, TEXT(""));
#endif
		
		/// デバイス種別毎にPTメモリアドレス文字列に変換する。
		/// PTメモリ種別をしらべて、それぞれ最小、最大アドレス範囲を調べる(TestRunのみ)
		/// V3.0版では、通常機能部品であれば、最大アドレスをPT_B_USER_MAX、
		/// PT_B_USER_MAXのサイスで確認するように変更する
		/// ※デバイスライブラリ構成部品かどうかの判断は、IPSSGeMyPartsDevLibFlag関数
		/// で確認する。また、デバイスライブラリ部品の最大値は、PT_B_MAX,
		/// PT_W_MAX値を使用する。	switch (pOmDev->nDev) {
		switch (pOmDev->nDev) {
#ifdef _LINUX
		case DEV_B:
#else
		case $B:
#if defined(RUN)
			if (pOmDev->lAddress < PT_B_MIN || PT_B_MAX < pOmDev->lAddress)
				return (FALSE);
#else
			if (IPSSGeMyPartsDevLibFlag (pHandle) == 1)
			{
				if (pOmDev->lAddress < PT_B_MIN || PT_B_MAX < pOmDev->lAddress)
					return (FALSE);
			}
			else {
				if (pOmDev->lAddress < PT_B_MIN || PT_B_USER_MAX < pOmDev->lAddress)
					return (FALSE);
			}
#endif
#endif
			_stprintf (pszString, TEXT("$B%ld"), pOmDev->lAddress);
			break;
			
#ifdef _LINUX
		case DEV_W:
#else
		case $W:
#if defined(RUN)
			if (pOmDev->lAddress < PT_W_MIN || PT_W_MAX < pOmDev->lAddress)
				return (FALSE);
#else
			if (IPSSGeMyPartsDevLibFlag (pHandle) == 1)
			{
				if (pOmDev->lAddress < PT_W_MIN || PT_W_MAX < pOmDev->lAddress)
					return (FALSE);
			}
			else {
				if (pOmDev->lAddress < PT_W_MIN || PT_W_USER_MAX < pOmDev->lAddress)
					return (FALSE);
			}
#endif
#endif
			//_stprintf (pszString, TEXT("$W%ld"), pOmDev->lAddress);
			swprintf ((WCHAR *)pszString, TEXT("$W%ld"), pOmDev->lAddress); // [NSV3 Porting]: 117,118,145,156
			break;
			
#ifdef _LINUX
		case DEV_SB:
#else
		case $SB:
			// todo 3. $SB48-50拡張
#if defined(RUN)
			if (pOmDev->lAddress < PT_SB_MIN || PT_SB_MAX_V6 < pOmDev->lAddress){
				return (FALSE);
			}
#else
			if( IPSSGetVersionInfo(pHandle) >= 0x600 ) {
				if (pOmDev->lAddress < PT_SB_MIN || PT_SB_MAX_V6 < pOmDev->lAddress){
					return (FALSE);
				}
			}else{
				if (pOmDev->lAddress < PT_SB_MIN || PT_SB_MAX < pOmDev->lAddress){
					return (FALSE);
				}
			}
#endif
#endif
			_stprintf (pszString, TEXT("$SB%ld"), pOmDev->lAddress);
			break;
			
#ifdef _LINUX
		case DEV_SW:
			_stprintf (pszString, ("$SW%ld"), pOmDev->lAddress);	//[NSV3 Porting]
#else
		case $SW:
			// todo 2. NSV620:SW38拡張
#if defined(RUN)
			if (pOmDev->lAddress < PT_SW_MIN || PT_SW_MAX_V620 < pOmDev->lAddress){
				return (FALSE);
			}
			_stprintf (pszString, TEXT("$SW%ld"), pOmDev->lAddress);
#else
			if( IPSSGetVersionInfo(pHandle) >= 0x620 ) {
				if (pOmDev->lAddress < PT_SW_MIN || PT_SW_MAX_V620 < pOmDev->lAddress){
					return (FALSE);
				}
				_stprintf (pszString, TEXT("$SW%ld"), pOmDev->lAddress);
			}else if( IPSSGetVersionInfo(pHandle) >= 0x600 ) {
				if (pOmDev->lAddress < PT_SW_MIN || PT_SW_MAX_V6 < pOmDev->lAddress){
					return (FALSE);
				}
				_stprintf (pszString, TEXT("$SW%ld"), pOmDev->lAddress);
			} else {
				if (pOmDev->lAddress < PT_SW_MIN || PT_SW_MAX < pOmDev->lAddress){
					return (FALSE);
				}
				_stprintf (pszString, TEXT("$SW%ld"), pOmDev->lAddress);
			}
#endif
#endif
			break;
			
			//2000/02/10 $TRをフラグによって追加する Add by Y.Tsuji
#ifdef _LINUX
		case DEV_TR:
#else
		case $TR:
			if (pOmDev->lAddress < PT_TR_MIN || PT_TR_MAX < pOmDev->lAddress){
				return (FALSE);
			}
#endif
			_stprintf (pszString, ("$TR%ld"), pOmDev->lAddress);		//[NSV3 Porting]
			break;
			
#ifdef _LINUX
		case DEV_HB:
#else
			/// todo 1. NSV6:$HB/$HW追加
		case $HB:
#if defined(RUN)
			if (pOmDev->lAddress < PT_HB_MIN || PT_HB_MAX < pOmDev->lAddress)
				return (FALSE);
#else
			if (IPSSGeMyPartsDevLibFlag (pHandle) == 1)
			{
				if (pOmDev->lAddress < PT_HB_MIN || PT_HB_MAX < pOmDev->lAddress)
					return (FALSE);
			}
			else {
				if (pOmDev->lAddress < PT_HB_MIN || PT_HB_USER_MAX < pOmDev->lAddress)
					return (FALSE);
			}
#endif
#endif
			_stprintf (pszString, ("$HB%ld"), pOmDev->lAddress);		//[NSV3 Porting]
			break;
			
#ifdef _LINUX
		case DEV_HW:
#else
		case $HW:
#if defined(RUN)
			if (pOmDev->lAddress < PT_HW_MIN || PT_HW_MAX < pOmDev->lAddress)
				return (FALSE);
#else
			if (IPSSGeMyPartsDevLibFlag (pHandle) == 1)
			{
				if (pOmDev->lAddress < PT_HW_MIN || PT_HW_MAX < pOmDev->lAddress)
					return (FALSE);
			}
			else {
				if (pOmDev->lAddress < PT_HW_MIN || PT_HW_USER_MAX < pOmDev->lAddress)
					return (FALSE);
			}
#endif
#endif
			_stprintf (pszString, ("$HW%ld"), pOmDev->lAddress);		//[NSV3 Porting]
			break;
#ifdef _LINUX
		case DEV_GB:
#else
			/// todo 5. NSV6243A:$GB/$GW追加
		case $GB:
			if (pOmDev->lAddress < PT_GB_MIN || PT_GB_MAX < pOmDev->lAddress) {
				return (FALSE);
			}
#endif
			_stprintf (pszString, ("$GB%ld"), pOmDev->lAddress);		//[NSV3 Porting]
			break;
			
#ifdef _LINUX
		case DEV_GW:
#else
		case $GW:
			if (pOmDev->lAddress < PT_GW_MIN || PT_GW_MAX < pOmDev->lAddress) {
				return (FALSE);
			}
#endif
			_stprintf (pszString, ("$GW%ld"), pOmDev->lAddress);		//[NSV3 Porting]
			break;
		default:
			return (FALSE);
	}
	
	/// インデックスの指定の場合、記号追加(RUNは事前にアドレスにOFFSET足すため処理通らない)
	if (pOmDev->bIndex)	{
#ifndef _LINUX
		if (pOmDev->nIndexNo < 0 || 9 < pOmDev->nIndexNo) {
			return (FALSE);
		}
#endif
		TCHAR szRelay [10];
		_stprintf (szRelay, ("i%1d"), pOmDev->nIndexNo);		//[NSV3 Porting]
		_tcscat (pszString, szRelay);
	}
	return (TRUE);
}



///////////////////////////////////////////////////////////////////////////////////////////////
/**
* PNLLDStringFromLDStruct_PLC \
* アドレス構造体→アドレス文字列変換 - PLCの場合(SYSMAC/MELSEC共用)\n
* @param void *pHandle \n
*         I: 部品ハンドルのポインタ
* @param HOST			*pHost \n
*		   I:ホスト情報
* @param PLOCAL_DEVICE	pLocDev \n
*         I: デバイス構造体
* @param _TCHAR		*pszString \n
*         O: 変換デバイス文字列
* @param WORD nType \n
*         I: 変換形式(0=通信I/F形式/1=ﾕｰｻﾞ入力ｲﾒｰｼﾞ形式/2=デバイス種別のみ）
* @return int TRUE:OK/FALSE:NG
* @see 
* @note 
* @todo 1. 2003.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
* @todo 2. 2006.01.19 [NSV660]マルチベンダ(Siemens)対応 \n
* @todo 3. 2006.03.24 [NSV660]新温調ユニット(EJ1/E5CN)対応 \n
* @todo 4. 2006.06.16 [NSV660]三菱計算機リンク対応
* @todo 5. 2006.08.26 [NSV670]安川MEMOBUS対応
* @todo 6. 2006.10.11 [NSV670]安川MPシリーズ対応
* @todo 7. 2007.01.09 [NSV671]Trajexia対応（CX-D V2.03A CB16）\n
* @todo 8. 2007.02.01 [NSV671_CB55]Siemensでアドレス表示のときはOMRON_DEVICEのnDevを渡す。\n
* @todo 9. 2007.06.20 [NSV700]XtraDrive対応 \n
*/
int PNLLDStringFromLDStruct_PLC (
	 void 			*pHandle,	// (i)部品ハンドル
	 HOST			*pHost,		// (i)ホスト情報ハンドル
	 POMRON_DEVICE	pOmDev,		// (i)デバイス文字列
	 _TCHAR			*pszString,	// (o)変換文字列
	 WORD			nType)		// (i)変換フラグ
{
	int i = 0;
	WORD	wTotal = 0;
	PAREA_LIST_FILE_DATA	pAreaList=NULL;
#ifdef _LINUX							//[NSV3 Porting]
	WCHAR wWk[STRING_MAX_CHAR] = {0};
	CHAR  cWk[STRING_MAX_CHAR] = {0};
#else //_LINUX
	WCHAR wWk[STRING_MAX_CHAR+1] = {0};
	CHAR  cWk[STRING_MAX_CHAR+1] = {0};
#endif //_LINUX
	
	// todo 2.	[NSV660]マルチベンダ(Siemens)対応
	WORD	wDev = 0;
	WORD	wBlockNo = 0;
	
	wTotal = 0;
	
	pAreaList=(PAREA_LIST_FILE_DATA)IPSSGetPlcAreaList(pHandle,&wTotal);
	if( !pAreaList ) {
		return (FALSE);
	}
	
	/// 該当するデバイスタイプからアドレス文字列を作成する
	for (i = 0; i < wTotal; i++,pAreaList++)	{

		// シーメンス
		if(pHost->wTarget == PLC_TYPE_SS7){
			if (pHost->wTarget != pAreaList->wPlcType) {
				continue;
			}
		}
		
		// 2006.04.25	CB233対応
		if(pHost->wTarget == 12){
			if (pHost->wTarget != pAreaList->wPlcType) {
				continue;
			}
		}
		// todo 3.	[NSV660]新温調ユニット(EJ1/E5CN)対応
		if(pHost->wTarget == 14 || pHost->wTarget == 15 || pHost->wTarget == 16 || pHost->wTarget == 17){
			if (14 != pAreaList->wPlcType) {
				continue;
			}
		}
		
		// 2006.06.16	todo 4.
		if(pHost->wTarget == 13){
			if (pHost->wTarget != pAreaList->wPlcType) {
				continue;
			}
		}
		
		/// 2006.08.26	todo 5.
		if(pHost->wTarget >= 19 && (!(pHost->wTarget >= 50 && pHost->wTarget <= 52))){
			if (pHost->wTarget != pAreaList->wPlcType) {
				continue;
			}
		}
		
		
		// todo 2.	[NSV660]マルチベンダ(Siemens)対応
		// シーメンスPLCのDBはブロック番号を計算し、種別は0x46にする
		if( pHost->wTarget == PLC_TYPE_SS7 ){
			/// todo 8. 2007.02.01 全てのアドレスでnDev=46にするとアドレス表示が全てDBになる
			if( nType == 1 && ( pOmDev->nDev >= 41 && pOmDev->nDev <= 45 ) ){
				wDev = pOmDev->nDev;
			}else{
				wDev = (pOmDev->nDev << 5) | (pOmDev->nCmNo << 1) | (pOmDev->nSpare1);
				if(wDev >= 46 && wDev <= 4140){
					wBlockNo = wDev - 46 + 1;
					wDev = 46;
				}
			}
			
			// todo 3.	[NSV660]新温調ユニット(EJ1/E5CN)対応
		}else if(pHost->wTarget == 14 || pHost->wTarget == 15 || pHost->wTarget == 16 || pHost->wTarget == 17){
			wDev = pOmDev->nDev >> 2;
			wBlockNo = ((pOmDev->nDev & 0x03) << 5) | (pOmDev->nCmNo << 1) | (pOmDev->nSpare1);
			
			// 2006.06.16	todo 4.
		}else if(pHost->wTarget == 13){
			wDev = pOmDev->nDev;
			if(wDev >= 64 && wDev <= 129){
				wBlockNo = wDev - 64;
				wDev = 64;
			}
			
		}else{
			wDev = pOmDev->nDev;
		}
		
		if (wDev == pAreaList->wAreaTypeID) {
			// PLCタイプとベンダの対応チェック *A*
			int nVendor = (pAreaList->wDeviceType >> 12) & 0xf;
			
			switch (pHost->wTarget) {
			default:
			case 0: // SERIAL
			case 2: // SYSMAC-CV
			case 3: // SYSMAC-CS1
			case 19:// 安川インバータ
				if (nVendor != 0) // is OMRON同等 ?
					return (FALSE);
				break;
			case 4: // MELSEC-A
			case 5: // MELSEC-Q
			case 12:/// MELSEC-FX 2006.05.08	CB233対応
			case 13:/// 三菱計算機リンク	2006.06.16	todo 4.
				if (nVendor != 1) // is MITSUBISI ?
					return FALSE;
				break;
			case 20:// 安川MPシリーズ
				break;
			}
			
			/// 2006.05.09	CB233 MelsecFX モニタ登録時はオムロンタイプ
			if(pHost->wTarget == 12){
				if(nType == 0){
					nVendor = 0;	
				}
			}
			
			/// ﾃﾞﾊﾞｲｽ種別のみの場合、該当ﾃﾞﾊﾞｲｽ種別文字列を返す
			if( nType==2 ) {		
				/// todo 7. 2007.01.15 Trajexia対応 VRはデバイス種別CIOを返すようにする（cprocでエラーとなるため）
				if( ( pAreaList->wAreaTypeID == 0 ) || 
					( pHost->wTarget == PLC_TYPE_TRAJEXIA && pAreaList->wAreaTypeID == 6 ) ) {
					MultiByteToWideChar( 0, 1, (LPSTR)"CIO", -1, pszString, 32 );
				}else{
					wcscpy(pszString, pAreaList->szDataPoint);
				}
				return TRUE;
			}
			
#ifndef _LINUX
			/// アドレスの範囲をチェックする
			if (pOmDev->lAddress < (INT) pAreaList->wMin
				|| (INT) pAreaList->wMax < pOmDev->lAddress) {
				return FALSE;
			}
#endif
			/// ビットデバイスでは表示アドレスが異なる // *A*
			ULONG addr = pOmDev->lAddress;
			int nDeviceType = (pAreaList->wDeviceType >> 8) & 0xf;
			
			/////////////////////////////////////////////////////////////
			/// マルチベンダPLC機種別特殊処理
			
			// 2006.05.09	CB233
			// 2006.06.16	todo 4.
			if(pHost->wTarget == 12 || pHost->wTarget == 13){
				if(nType == 0){
					nDeviceType = 0;	// モニタ登録時はオムロンタイプ
				}
			}
			
			// [NSV5]5576不具合対応:三菱のみの判断追加
			if ( nVendor && ( nDeviceType == 1 ) ) {	
				addr = addr * 16 + pOmDev->nBitPos;
			}
			
			/// todo 7. 2007.01.09 Trajexia TBRとVRRはツール側でアドレスを2倍しているのでアドレス表示の場合1/2する
			if( nType == 1 && pHost->wTarget == PLC_TYPE_TRAJEXIA ){
				/// TBR:11,VRR:25
				if( wDev == 11 || wDev == 25 ){
					addr /= 2;
				}
			}
			/// todo 9. 2007.06.20 XtraDrive SYSはツール側でアドレスを2倍しているのでアドレス表示の場合1/2する
			if( nType == 1 && pHost->wTarget == PLC_TYPE_XTRADRIVE ){
				/// SYS:11
				if( wDev == 11 ){
					addr /= 2;
				}
			}		
			
			/////////////////////////////////////////////////////////////////////
			/// <ホスト名称>：<デバイス種別> <アドレス数値>の構成 *A*
			UINT figure = 0;
			UINT uiMax = pAreaList->wMax;
			UINT nKind = 0;
			
			///todo 6. 2006.10.11 基数の取得方法を変更
			///モニタ用の基数
			if(nType == 0){
				nKind = ( pAreaList->wDeviceType >> 2 ) & 0x03; 
				///アドレス表示用
			}else if( nType == 1 ) { 
				nKind = ( pAreaList->wDeviceType >> 6 ) & 0x03;///表示用の基数
			}
			
			
			
			///基数およびデバイスに応じたアドレス文字列作成処理
			switch (nKind){
				///////////////////////////////////////////////////////
				/// 基数が10進の場合
				///////////////////////////////////////////////////////
			case TYPE_IN_DEC:
				// 最大値の桁数を数える
				while (0 < uiMax) { 
					uiMax /= 10, figure++; 
				}
				
				///アドレス表示用
				if( nType==1 ) {
					///todo 2.	[NSV660]マルチベンダ(Siemens)対応
					///シーメンスPLCのDBは「ホスト名:DBブロック番号_アドレス番号」とする
					if(pAreaList->wPlcType == 11 && wDev == 46){
#ifdef _UNICODE
						wcscat(pszString, pHost->szHostName);
						MultiByteToWideChar( 0, 1, (LPSTR)":", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szAreaType);
						sprintf(cWk,"%04d", wBlockNo);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						MultiByteToWideChar( 0, 1, (LPSTR)"_", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						if (pOmDev->bBit){
							MultiByteToWideChar( 0, 1, (LPSTR)"DBX", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
							wcscat(pszString, wWk);
						}else{
							MultiByteToWideChar( 0, 1, (LPSTR)"DBW", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
							wcscat(pszString, wWk);
						}
						sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szAreaType, -1,
							cWk, sizeof(cWk), NULL, NULL);
						if (pOmDev->bBit){
							_stprintf (pszString, TEXT("%s:%s%05d_DBX%0*d"),pHost->szHostName, 
								cWk, wBlockNo, figure, addr);
						}else{
							_stprintf (pszString, TEXT("%s:%s%05d_DBW%0*d"),pHost->szHostName, 
								cWk, wBlockNo, figure, addr);
						}
#endif
						
					}else if(pAreaList->wPlcType == 11 && pOmDev->bBit == 0 && (wDev == 41 || wDev == 42 || wDev == 43)){
#ifdef _UNICODE
						wcscat(pszString, pHost->szHostName);
						MultiByteToWideChar( 0, 1, (LPSTR)":", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szAreaType);
						MultiByteToWideChar( 0, 1, (LPSTR)"W", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szAreaType, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf (pszString, TEXT("%s:%sW%05d_%0*d"),pHost->szHostName, 
							cWk, wBlockNo, figure, addr);
#endif
						
						// 2006.06.16	todo 4. 計算機リンクのRの場合
					}else if(pAreaList->wPlcType == 13 && wDev == 64){		// 拡張ファイルレジスタ
#ifdef _UNICODE
						wcscat(pszString, pHost->szHostName);
						MultiByteToWideChar( 0, 1, (LPSTR)":", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szAreaType);
						sprintf(cWk,"%02d_",wBlockNo);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szAreaType, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf (pszString, TEXT("%s:%s%02d_%0*d"),pHost->szHostName, wBlockNo
							cWk, figure, addr);
#endif
						///シーメンス・計算機リンクのR以外
					}else{
						
#ifdef _UNICODE
						wcscat(pszString, pHost->szHostName);
						MultiByteToWideChar( 0, 1, (LPSTR)":", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szAreaType);
						sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szAreaType, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf (pszString, TEXT("%s:%s%0*d"),pHost->szHostName, 
							cWk, figure, addr);
#endif
						
						// todo 2.	[NSV660]マルチベンダ(Siemens)対応
					}
				} 
				///モニタ登録用					
				else {		
					// todo 2.	[NSV660]マルチベンダ(Siemens)対応
					// シーメンスPLCのDBは「ホスト名:DBブロック番号_アドレス番号」とする
					if(pAreaList->wPlcType == 11 && wDev == 46){
#ifdef _UNICODE
						sprintf(cWk,"%d:",pHost->wHostID);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szAreaType);
						sprintf(cWk,"%04d", wBlockNo);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						MultiByteToWideChar( 0, 1, (LPSTR)"_", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						if (pOmDev->bBit){
							MultiByteToWideChar( 0, 1, (LPSTR)"X", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );	// モニタ登録用は「DB」を省略
							wcscat(pszString, wWk);
						}else{
							MultiByteToWideChar( 0, 1, (LPSTR)"W", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );	// モニタ登録用は「DB」を省略
							wcscat(pszString, wWk);
						}
						sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szAreaType, -1,
							cWk, sizeof(cWk), NULL, NULL);
						if (pOmDev->bBit){
							_stprintf (pszString, TEXT("%d:%s%05d_DBX%0*d"),pHost->wHostID, 
								cWk, wBlockNo, figure, addr);
						}else{
							_stprintf (pszString, TEXT("%d:%s%05d_DBW%0*d"),pHost->wHostID, 
								cWk, wBlockNo, figure, addr);
						}
#endif
					}else if(pAreaList->wPlcType == 11 && pOmDev->bBit == 0 && (wDev == 41 || wDev == 42 || wDev == 43)){
#ifdef _UNICODE
						sprintf(cWk,"%d:",pHost->wHostID);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szAreaType);
						MultiByteToWideChar( 0, 1, (LPSTR)"W", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szAreaType, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf (pszString, TEXT("%d:%sW%05d_%0*d"),pHost->wHostID, 
							cWk, wBlockNo, figure, addr);
#endif
						
						// 2006.06.16	todo 4.
					}else if(pAreaList->wPlcType == 13 && wDev == 64){		// 拡張ファイルレジスタ
#ifdef _UNICODE
						sprintf(cWk,"%d:",pHost->wHostID);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szDataPoint);
						sprintf(cWk,"%02d_",wBlockNo);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szDataPoint, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf(pszString, TEXT("%d:%s%02d_%0*d"), pHost->wHostID,
							cWk, figure, addr);
#endif
						
					}else{
#ifdef _UNICODE
						sprintf(cWk,"%d:",pHost->wHostID);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szDataPoint);
						sprintf(cWk,"%0*d",figure, (int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szDataPoint, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf(pszString, TEXT("%d:%s%0*d"), pHost->wHostID,
							cWk, figure, addr);
#endif
						
					}
					
				}
				break;
				
				///////////////////////////////////////////////////////
				/// 基数が16進の場合
				///////////////////////////////////////////////////////
			case TYPE_IN_HEX:
				// 最大値の桁数を数える
				// uenishi++, 16じゃなくていいのか？
				
				/// 2006.06.22	todo 4.
				/// 2006.12.07 モニタ用のときのみ16割で桁数を計算（アドレス表示不具合）
				if( pHost->wTarget == 13 && nType == 0 ){
					while (0 < uiMax) { uiMax /= 16, figure++; }
				}else{
					while (0 < uiMax) { uiMax /= 10, figure++; }
				}
				
				if( nType==1 ) {		// ｱﾄﾞﾚｽ表示用
					
					// 2006.03.27	todo 3.
					if(pAreaList->wPlcType == 14 || pAreaList->wPlcType == 15 || pAreaList->wPlcType == 16 || pAreaList->wPlcType == 17){
#ifdef _UNICODE
						wcscat(pszString, pHost->szHostName);
						MultiByteToWideChar( 0, 1, (LPSTR)":", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						sprintf(cWk,"%d#",wBlockNo);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szAreaType);
						sprintf(cWk,"%0*X",4, (unsigned int)addr/2);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szAreaType, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf (pszString, TEXT("%s:%d#%s%0*X"),pHost->szHostName, wBlockNo,
							cWk, figure, addr/2);
#endif
					}else{
						
#ifdef _UNICODE
						wcscat(pszString, pHost->szHostName);
						MultiByteToWideChar( 0, 1, (LPSTR)":", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szAreaType);
						sprintf(cWk,"%0*X",figure, (int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szAreaType, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf (pszString, TEXT("%s:%s%0*X"),pHost->szHostName, 
							cWk, figure, addr);
#endif
					}
				} else {				// ﾓﾆﾀ登録用
					
					// 2006.03.27	todo 3.
					if(pAreaList->wPlcType == 14 || pAreaList->wPlcType == 15 || pAreaList->wPlcType == 16 || pAreaList->wPlcType == 17){
#ifdef _UNICODE
						sprintf(cWk,"%d:",pHost->wHostID);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						sprintf(cWk,"%d#",wBlockNo);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szDataPoint);
						if(pOmDev->bBit && (pOmDev->nBitPos >= 16)){
							sprintf(cWk,"%0*X",4, (unsigned int)(addr+1));		//[NSV3 Porting]
						}else{
							sprintf(cWk,"%0*X",4, (int)addr);		//[NSV3 Porting]
						}
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szDataPoint, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf(pszString, TEXT("%d:%d#%s%0*X"), pHost->wHostID, wBlockNo,
							cWk, figure, addr);
#endif
					}else{
						
#ifdef _UNICODE
						sprintf(cWk,"%d:",pHost->wHostID);
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
						wcscat(pszString, pAreaList->szDataPoint);
						sprintf(cWk,"%0*X",figure, (unsigned int)addr);		//[NSV3 Porting]
						MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
						wcscat(pszString, wWk);
#else
						WideCharToMultiByte(CP_ACP, 0, pAreaList->szDataPoint, -1,
							cWk, sizeof(cWk), NULL, NULL);
						_stprintf(pszString, TEXT("%d:%s%0*X"), pHost->wHostID,
							cWk, figure, addr);
#endif
					}
				}
				break;
				///////////////////////////////////////////////////////
				/// 基数が8進の場合
				///////////////////////////////////////////////////////	
				// 2006.05.08	CB233
			case TYPE_IN_OCT:
				// 最大値の桁数を数える
				// uenishi++, 16じゃなくていいのか？
				while (0 < uiMax) { uiMax /= 10, figure++; }
				if( nType==1 ) {		// ｱﾄﾞﾚｽ表示用
#ifdef _UNICODE
					wcscat(pszString, pHost->szHostName);
					MultiByteToWideChar( 0, 1, (LPSTR)":", -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
					wcscat(pszString, wWk);
					wcscat(pszString, pAreaList->szAreaType);
					sprintf(cWk,"%0*O",figure, (int)addr);		//[NSV3 Porting]
					MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
					wcscat(pszString, wWk);
#else
					WideCharToMultiByte(CP_ACP, 0, pAreaList->szAreaType, -1,
						cWk, sizeof(cWk), NULL, NULL);
					_stprintf (pszString, TEXT("%s:%s%0*O"),pHost->szHostName, 
						cWk, figure, addr);
#endif
				} else {				// ﾓﾆﾀ登録用
#ifdef _UNICODE
					sprintf(cWk,"%d:",pHost->wHostID);
					MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
					wcscat(pszString, wWk);
					wcscat(pszString, pAreaList->szDataPoint);
					sprintf(cWk,"%0*O",figure, (int)addr);		//[NSV3 Porting]
					MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
					wcscat(pszString, wWk);
#else
					WideCharToMultiByte(CP_ACP, 0, pAreaList->szDataPoint, -1,
						cWk, sizeof(cWk), NULL, NULL);
					_stprintf(pszString, TEXT("%d:%s%0*O"), pHost->wHostID,
						cWk, figure, addr);
#endif
				}
				break;
				
			}
			
			/// ビットデバイスをワードデバイスとして使用 *A* 
			/// [NSV5]5576不具合対応:三菱のみの判断追加
			if (nVendor && nDeviceType == 1 && ! pOmDev->bBit)	{
				TCHAR szRelay [10];
				_stprintf(szRelay, ("W"));		//[NSV3 Porting]
				_tcscat(pszString, szRelay);
			}
			
			
			/////////////////////////////////////////////////////////////////
			/// ワードデバイスのビット指定 *A*
			TCHAR szRelay[10] = {0};
			if (nDeviceType == 0 && pOmDev->bBit){
#ifndef _LINUX
				/// アドレスの範囲をチェックする
				if (pOmDev->nBitPos < 0 || 15 < pOmDev->nBitPos) {
					return FALSE;
				}
				
				/// 2005.01.11 change by T.Matsuoka リレー部16進入力/表示対応 [s]
				/// 16進入力/表示モードかつ｢SYSMAC-PLC｣の場合は16進で検査
				if(( HEX_EDIT_MODE == HEX_EDIT_MODE_ON ) &&
					(( pHost->wTarget==0 )||( pHost->wTarget==2 )||( pHost->wTarget==3 ))){
					_sntprintf (szRelay, sizeof (szRelay) - 1, TEXT(".%01X"), pOmDev->nBitPos);
				} else {
					_sntprintf (szRelay, sizeof (szRelay) - 1, TEXT(".%02d"), pOmDev->nBitPos);
				}
#else
				///todo 3. 2006.05.16 新温調対応
				if(pHost->wTarget == 14 || pHost->wTarget == 15 || pHost->wTarget == 16 || pHost->wTarget == 17){
					if(pOmDev->nBitPos >= 16 && nType==0){
						_stprintf(szRelay, (".%02d"), pOmDev->nBitPos-16);		//[NSV3 Porting]
					}else{
						_stprintf(szRelay, (".%02d"), pOmDev->nBitPos);			//[NSV3 Porting]
					}
					//新温調以外は同じ処理
				}else{
					///todo 6. 2006.10.11 基数の取り方を変更
					if( pOmDev->nBitPos >= 16 && nType == 0 ){
						///モニタ用アドレスの基数によるビット位置文字列の作成
						switch( pAreaList->wDeviceType & 0x03 ){
						case 0:///10進
							_stprintf(szRelay, (".%02d"), pOmDev->nBitPos);		//[NSV3 Porting]
							break;
						case 1:///16進
							_stprintf(szRelay, (".%01x"), pOmDev->nBitPos);		//[NSV3 Porting]
							break;
						case 2:///8進
							_stprintf(szRelay, (".%01o"), pOmDev->nBitPos);		//[NSV3 Porting]
							break;
						default:
							return FALSE;
							break;
						}
					}else{
						///アドレス表示用の基数によるビット位置文字列の作成
						switch( ( pAreaList->wDeviceType >> 4 ) & 0x03 ){
						case 0:///10進
							_stprintf(szRelay, (".%02d"), pOmDev->nBitPos);		//[NSV3 Porting]
							break;
						case 1:///16進
							_stprintf(szRelay, (".%01x"), pOmDev->nBitPos);		//[NSV3 Porting]
							break;
						case 2:///8進
							_stprintf(szRelay, (".%01o"), pOmDev->nBitPos);		//[NSV3 Porting]
							break;
						default:
							return FALSE;
							break;
						}				
					}
				}
				
#endif
				/// 16進の場合、ビット文字列を大文字に変換する。
				if( ( ( pAreaList->wDeviceType >> 4) & 0x03 ) == 1 ){
					TCHAR szBuf[10] = {0};
					if( isalpha( szRelay[0] ) ){
						szBuf[0] = toupper( szRelay[0] );
						_tcscat( pszString, szBuf );
					}else{
						_tcscat( pszString, szRelay );
					}
				}else{
					///ビット文字列をアドレス文字列に追加
					_tcscat(pszString, szRelay);
				}
			}		
#ifdef _LINUX
			///todo 6. 2006.10.11 安川MPシリーズ対応 「.」はつけない。
			else if( nDeviceType == 2 && pOmDev->bBit ){
				if( pOmDev->nBitPos >= 16 && nType == 0 ){
					///モニタ用アドレスの基数によるビット位置文字列の作成
					switch( pAreaList->wDeviceType & 0x03 ){
					case 0:///10進
						_stprintf(szRelay, ("%02d"), pOmDev->nBitPos);		//[NSV3 Porting]
						break;
					case 1:///16進
						_stprintf(szRelay, ("%01x"), pOmDev->nBitPos);		//[NSV3 Porting]
						break;
					case 2:///8進
						_stprintf(szRelay, ("%01o"), pOmDev->nBitPos);		//[NSV3 Porting]
						break;
					default:
						return FALSE;
						break;
					}
				}else{
					///アドレス表示用の基数によるビット位置文字列の作成
					switch( ( pAreaList->wDeviceType >> 4) & 0x03 ){
					case 0:///10進
						_stprintf(szRelay, ("%02d"), pOmDev->nBitPos);		//[NSV3 Porting]
						break;
					case 1:///16進
						_stprintf(szRelay, ("%01x"), pOmDev->nBitPos);		//[NSV3 Porting]
						break;
					case 2:///8進
						_stprintf(szRelay, ("%01o"), pOmDev->nBitPos);		//[NSV3 Porting]
						break;
					default:
						return FALSE;
						break;
					}				
				}
				/// 16進の場合、ビット文字列を大文字に変換する。
				if( ( ( pAreaList->wDeviceType >> 4) & 0x03 ) == 1 ){
					TCHAR szBuf[10] = {0};
					if( isalpha( szRelay[0] ) ){
						szBuf[0] = toupper( szRelay[0] );
						_tcscat( pszString, szBuf );
					}else{
						_tcscat( pszString, szRelay );
					}
				}else{
					///ビット文字列をアドレス文字列に追加
					_tcscat(pszString, szRelay);
				}
			}
#endif
			
			/////////////////////////////////////////////////////////////////////////////////////////
			/// インデックスの指定の場合、記号追加(RUNは事前にアドレスにOFFSET足すため処理通らない)
			if (pOmDev->bIndex)	{
#ifndef _LINUX
				if (pOmDev->nIndexNo < 0 || 9 < pOmDev->nIndexNo){
					return FALSE;
				}
#endif
				TCHAR szRelay [10];
				_stprintf (szRelay, ("i%1d"), pOmDev->nIndexNo);		//[NSV3 Porting]
				_tcscat (pszString, szRelay);
			}
			
#ifdef DBGPRN
			{
				char pcDev1[32] = {0};
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszString,
					-1, pcDev1, 32, NULL, NULL);
				printf("[%d]PNLLDStringFromLDStruct_PLC,Index[%d],pcDev[%s]\n",nType,pOmDev->bIndex,pcDev1);
			}
#endif
			
			return TRUE;
		}
	}
	return FALSE;
}


///////////////////////////////////////////////////////////////////////////////////
/**
* PNLLDStringFromLDStruct_Thermo \
* アドレス構造体→アドレス文字列変換 - 温調ユニットの場合\n
* @param void *pHandle \n
*         I: 部品ハンドルのポインタ
* @param HOST			*pHost \n
*		   I:ホスト情報
* @param PLOCAL_DEVICE	pLocDev \n
*         I: デバイス構造体
* @param _TCHAR		*pszString \n
*         O: 変換デバイス文字列
* @param WORD nType \n
*         I: 変換形式(0=通信I/F形式/1=ﾕｰｻﾞ入力ｲﾒｰｼﾞ形式/2=デバイス種別のみ）
* @return int TRUE:OK/FALSE:NG
* @see 
* @note 通信I/F形式は、OMRON-PLC割付形式で変換する（V6までと同じ形式）
* @todo 1. 2003.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
*/
int PNLLDStringFromLDStruct_Thermo (
	void 			*pHandle,	// (i)部品ハンドル
	HOST			*pHost,		// (i)ホスト情報ハンドル
	POMRON_DEVICE	pOmDev,		// (i)デバイス文字列
	_TCHAR			*pszString,	// (o)変換文字列
	WORD			nType)		// (i)変換フラグ
{
	WCHAR wWk[STRING_MAX_CHAR+1] = {0};
	CHAR  cWk[STRING_MAX_CHAR+1] = {0};
	/// ﾓﾆﾀ登録用の場合、OMRON-PLC割付用変換とする
	if( nType==0 ) {
		return (PNLLDStringFromLDStruct_PLC (pHandle, pHost, pOmDev, pszString,nType));
	}
	
#ifdef _LINUX
	if (pOmDev->nDev < DEV_DM || DEV_WR < pOmDev->nDev){
#else
		if (pOmDev->nDev < DM || WR < pOmDev->nDev){
#endif
			return (FALSE);
		}
		// 号機番号
#ifdef _LINUX
		int nUnitNum = ((pOmDev->nDev - DEV_DM) << 1) & 0x1E
			| (pOmDev->lAddress >> 14) & 0x1;
#else
		int nUnitNum = ((pOmDev->nDev - DM) << 1) & 0x1E
			| (pOmDev->lAddress >> 14) & 0x1;
#endif
		int nLoopCh = (pOmDev->lAddress >> 12) & 0x3;
		
		// エリア種別
		const int nTblAreaType [] = {
			//0x00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F
			0, 2, 4, 5, 6, 7, 8, 9,10,11,12,14,16,18,20,22,
		};
		const int nTblAreaType_D7 [] = {
			//0x00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F
			1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1,
		};
		
		int nAreaType;
		nAreaType = nTblAreaType [(pOmDev->lAddress >> 8) & 0xF];
		int nAddress2;
		nAddress2 = (pOmDev->lAddress & 0xFF);
		
		if (nTblAreaType_D7 [(pOmDev->lAddress >> 8) & 0xF])
		{
			if (pOmDev->lAddress & 0x80)
				nAreaType++;
			nAddress2 &= 0x7F;
		}
		
		if (pOmDev->bBit){
#ifdef _UNICODE
			wcscat(pszString, pHost->szHostName);
			sprintf (cWk,
				":%d#%2X%02d%02X.%02d",
				nUnitNum, nAreaType + 0xC0, nLoopCh, nAddress2 / 2,
				pOmDev->nBitPos + (nAddress2 % 2) * 16);
			MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
			wcscat(pszString, wWk);
#else
			_stprintf (pszString,
				TEXT ("%s:%d#%2X%02d%02X.%02d"),
				pHost->szHostName, nUnitNum, nAreaType + 0xC0, nLoopCh, nAddress2 / 2,
				pOmDev->nBitPos + (nAddress2 % 2) * 16);
#endif
		} else {
#ifdef _UNICODE
			wcscat(pszString, pHost->szHostName);
			sprintf (cWk,
				":%d#%2X%02d%02X",
				nUnitNum, nAreaType + 0xC0, nLoopCh, nAddress2 / 2);
			MultiByteToWideChar( 0, 1, (LPSTR)cWk, -1, wWk, sizeof(wWk)/sizeof(WCHAR) );
			wcscat(pszString, wWk);
#else
			_stprintf (pszString,
				TEXT ("%s:%d#%2X%02d%02X"),
				pHost->szHostName, nUnitNum, nAreaType + 0xC0, nLoopCh, nAddress2 / 2);
#endif
		}
		
		/// インデックスの指定の場合、記号追加(RUNは事前にアドレスにOFFSET足すため処理通らない)
		if (pOmDev->bIndex)	{
#ifndef _LINUX
			if (pOmDev->nIndexNo < 0 || 9 < pOmDev->nIndexNo){
				return (FALSE);
			}
#endif
			TCHAR szRelay [10];
			_stprintf (szRelay, ("i%1d"), pOmDev->nIndexNo);		//[NSV3 Porting]
			_tcscat (pszString, szRelay);
		}
#ifdef DBGPRN
		{
			char pcDev1[64];
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszString,
				-1, pcDev1, 32, NULL, NULL);
			printf("[%d]PNLLDStringFromLDStruct_Thermo,pcDev[%s]\n",nType,pcDev1);
		}
#endif
		return (TRUE);
}
	
/****************************************************************************/
/*モジュール名称: DecodeHostId												*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: ホストIDのデコード										*/
/*呼 出 し 形 式: short DecodeHostId(host, len, stn, cDev, cDev2, uAdd,		*/
/*				: 									DevType, AddType, cBit)	*/
/*--------------------------------------------------------------------------*/
/*引		  数: char *host				: ホストテキスト				*/
/*				: 							: （「1:DM00000」の形式で格納）	*/
/*				: short len					: ホストテキストバイト数		*/
/*				: short *stn				: 局番							*/
/*				: char *cDev				: デバイス１					*/
/*				: char *cDev2				: デバイス２					*/
/*				: unsigned long *uAdd		: アドレス						*/
/*				: short *DevType			: ビット/ワードタイプ			*/
/*				: short *AddType			: デバイス基数					*/
/*				: char *cBit				: ビット位置					*/
/*リ タ ー ン 値: short : 0:正常 / -2:ホストテキストが空					*/
/*機		  能: 各PLC毎のホストIDデコード処理をコールする.				*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: ホスト情報のPLCタイプをインデックスとする関数テーブルを	*/
/*				: 使用する.													*/
/*				: 															*/
/*				: 新規プロトコル追加時は、PLCタイプを追加し、テーブルに		*/
/*				: 処理関数を登録する.										*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 大貫	  :02/12/18:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
/**
* @note 2006.05.26 [NSV660] SPU対応版NSV6260Eの機能を隠しとして実装しておく。
*      ※ﾃﾞﾊﾞｲｽ種別LMのみ対応
*/
/*
//
//	機能	 : １０進／１６進文字列数値変換関数
//
//	機能説明 : １０進／１６進文字列から数値に変換する
//
//	返り値	 : ' ':ＯＫ／'*':ＮＧ
//
*/
static char digi_to_n(char *buf,			/* 変換元文字列ﾊﾞｯﾌｧ 	*/
	int sw,				/* 10進／16進数			*/
	unsigned long *no,	/* 変換数値				*/
	long smin,			/* 最小値				*/
	long smax)			/* 最大値				*/
{
	int f = 0;
	int fu = 0;
	
	unsigned char moji;
	char retchar;
	long tmpnum;
	
	
	tmpnum = 0L;
	*no = 0;
	
	while (1) {
		if (isspace(*buf)) {
			if (f == 1) {
				retchar = ' ';
				break;
			}
		}
		else if (isdigit(*buf)) {
			f = 1;
			if (sw == 0) {
				tmpnum = tmpnum * 10L + (long)((*buf) - '0');
			}else{
				tmpnum = tmpnum * 16L + (long)((*buf) - '0');
			}
		}
		else if (isxdigit(*buf)) {
			f = 1;
			if (sw == 0) {
				retchar = '*';
				break;
			}
			moji = (unsigned char)toupper((int)(*buf));
			tmpnum = tmpnum * 16L + (long)((moji - 'A') + 10);
		}
		else {
			if (*buf == '-') {
				fu = 1;
			}
			else {
				retchar = ' ';
				break;
			}
		}
		buf++;
		
		if (tmpnum > smax) {
			break;
		}
	}
	
	if (fu) {
		tmpnum = (0xFFFF - tmpnum) + 1;
	}
	*no = (long)tmpnum;
	
	return (retchar);
}


short DecodeHostId(char *host, short len, short *stn, char *cDev, char *cDev2,
	unsigned long *uAdd, short *DevType, short *AddType, char *cBit)
{
	char c,dev,dev2;
	const struct comms_data_type *x;
	unsigned long add = ULONG_MAX;		//[NSV3 Porting]
	char *buf;
	short keta = 0;
	short error = 0;
	short word = 0;
	char ctmp[50];
	int	i;
	
	buf = host;
	
	i = 0;
	while (isdigit(*buf)) {
		i = i * 10 + (*buf - '0');
		*buf++;
	}
	*stn = i;
	
	if (*buf != ':') {		// nn:xxxx の形式になっていない
		return (-2);
	}
	
	c = *++buf;						// デバイス名先頭位置へ
	dev = (char)toupper(c);			// デバイス名のセット
	c = *++buf;						// ２文字目の取得
	if (isalpha(c)) {				// デバイス種別２文字目もアルファベット
		/* LM */
		dev2 = (char)toupper(c);
		buf++;
	}
	
	// 桁数チェック
	// 残された、数値４桁でチャネル指定、数値６桁でエラー(0000 00 )
	keta = (SHORT)strlen(buf);
	if (keta == 4) {
		word = 1;				// チャネル指定
	}
	else if (keta == 5) {
		word = 1;				// チャネル指定
	}
	else {
		return (-2);
	}
	
	sprintf(ctmp, "%s", buf);
	
	/*** デバイス番号の変換 ***/
	c = ' ';
	
	/* 種別ごとの処理を行う */
	x = C200H_series_SPU;
	
	/*** デバイス名不一致 ***/
	if ((dev != x->dev) || (dev2 != x->dev2)) {
		return -2;
	}
	c = digi_to_n(ctmp, 0, &add, x->low, x->high);	// 文字列→10進数変換
	if (isspace(c) == 0) {		// 返り値がスペース以外は、エラー
		return -2;
	}
	
	/* 返す値をそれぞれセットする */
	*cDev  = dev;								// デバイス１設定
	*cDev2 = dev2;								// デバイス２設定
	*cBit = '\0';
	*uAdd = add;								// アドレス設定
	*DevType = x->device_type;					// デバイスタイプ設定
	*AddType = x->add_type;						// デバイス基数設定
	
	return 0;									// 正常終了
}
	
