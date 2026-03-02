/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2007								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: mvDecode_Tag.cpp											*/
/* 処 理 概 要: タグ用文字列のデコード								*/
/****************************************************************************/

/****************************************/
/*	インクルードファイル				*/
/****************************************/
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
#include "VlaCommonInclude.h"
#include "TagListRead.h"
#include "TagUtl.h"

/****************************************/
/*	デファイン定義						*/
/****************************************/

/****************************************/
/*	関数プロトタイプ宣言				*/
/****************************************/

/****************************************/
/*	外	部	宣	言						*/
/****************************************/
// ==========================================================================
/**
 * PNLLDStringFromLDStruct_TAG \
 * アドレス構造体→アドレス文字列変換 - PLCの場合(タグ用)\n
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
 * [2008/1/25][CJ2対応EIP対応][植田]
 * [2014/10/30][APT14-014対応][kajikawa] L系配列変数のリスト番号情報も格納できるように桁数を拡張する（4桁→6桁）
*/
int PNLLDStringFromLDStruct_TAG (
		void 			*pHandle,	// (i)部品ハンドル
		HOST			*pHost,		// (i)ホスト情報ハンドル
		PTAG_DEVICE		pTagDev,		// (i)デバイス文字列
		_TCHAR			*pszString,	// (o)変換文字列
		WORD			nType)		// (i)変換フラグ
{

	DWORD wListNo = GetTagDeviceToListNo( (WORD)pTagDev->lListNo1, (WORD)pTagDev->lListNo2 );

	switch( nType ){
	case PNLLD_USER_IMAGE: ///アドレス表示用
		{
			CTagListRead	tagList;
			WCHAR	wWk[STRING_MAX_CHAR+1] = {0};
			WCHAR	wcTagName[255] = {0};
			int nRef = tagList.FindTag( pTagDev->wHostID, (DWORD)pTagDev->dwKey, wListNo, wcTagName, sizeof(wcTagName)/sizeof(WCHAR), true  );
			if( nRef == SUCCESS ){
				wcscpy( pszString, pHost->szHostName );
				_stprintf( wWk, ("%s"), ":" );		//[NSV3 Porting]
				wcscat(	pszString, wWk );
				wcscat(	pszString, wcTagName );
			}else{
				_stprintf(pszString, ("????") );		//[NSV3 Porting]
			}
		}
		break;
	case PNLLD_DEVICE_KIND:
		if( pTagDev->bBit == TRUE ){
			//ビットデータ
			_stprintf(pszString, ("VB") );		//[NSV3 Porting]
		}else{
			//チャネルデータ
			_stprintf(pszString, ("VM") );		//[NSV3 Porting]
		}
		return TRUE;
	default:
//	caes PNLLD_TYPE_COMM: //モニタ登録用
		if( IsDataTypeCheckError( pTagDev->lListNo1 ) ){
 			//データ型不一致エラー処理
			_stprintf(pszString, ("%d:VM%08x%06x"), pHost->wHostID, pTagDev->dwKey, DATATYPEERROR_FLG );	//[NSV3 Porting]
		}else{
			//チャネルデータ
			int nDataType = g_TagListUse.FindTagDataType( pTagDev->wHostID, (DWORD)pTagDev->dwKey );
			if( nDataType <= 0 ){
				//タグが存在しない。
				_stprintf(pszString, ("%d:VM%08x%06x"), pHost->wHostID, pTagDev->dwKey, DATATYPEERROR_FLG );	//[NSV3 Porting]
				break;
			}
			
			unsigned short nDeviceType = GetTagDeviceType( nDataType );
			if( nDeviceType == TYPE_TAGDEVICE_BOOL ){	//bitデータ
				_stprintf(pszString, ("%d:VB%08x%06x"), pHost->wHostID, pTagDev->dwKey, wListNo );	//[NSV3 Porting]
			}else if( nDeviceType == TYPE_TAGDEVICE_BYTE //Byteデータ
			       || nDeviceType == TYPE_TAGDEVICE_WORD ){ //Wordデータ
				_stprintf(pszString, ("%d:VM%08x%06x"), pHost->wHostID, pTagDev->dwKey, wListNo );	//[NSV3 Porting]
			}else if( nDeviceType == TYPE_TAGDEVICE_LONG ){	//2Wordデータ
				_stprintf(pszString, ("%d:VM%08x%06x"), pHost->wHostID, pTagDev->dwKey, (wListNo*2) );	//[NSV3 Porting]
			}else if( nDeviceType == TYPE_TAGDEVICE_LONGLONG ){	//4Wordデータ
				_stprintf(pszString, ("%d:VM%08x%06x"), pHost->wHostID, pTagDev->dwKey, (wListNo*4) );	//[NSV3 Porting]
			}else{
				_stprintf(pszString, ("%d:VM%08x%06x"), pHost->wHostID, pTagDev->dwKey, DATATYPEERROR_FLG );	//[NSV3 Porting]
			}
		}	
	}
/*
	char pcDev1[32];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszString,-1, pcDev1, sizeof(pcDev1), NULL, NULL);
	printf("Type[%d]PNLLDStringFromLDStruct_TAG,pcDev[%s]\n",nType,pcDev1);
*/
	return TRUE;
}
 	
