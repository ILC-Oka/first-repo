// ============================================================================
// @(h) Dataext.cpp		NS_Ver6.X	( 2005.12.06 zzl )

// ============================================================================
// @(s) リスト部品(ラン)ユーザ定義処理共通関数群
//  

// ============================================================================
/**
 * @file Dataext.cpp
 *  リスト部品(ラン)ユーザ定義処理共通関数群
 *
*/

// ============================================================================
// @(h) Dataext.cpp
// @(h) Dataext.cpp Ver1.1 (Agiliad [NSV3 Porting])

#include "partscommoninclude.h" // [NSV3 Porting]
#include "DATAEXT.H"

/* XXX */

/* ======================================================================== */
/**
 * GetDllInfoの説明\n
 * 本DLL内にいくつユーザ定義部品があるかを定義する
 *
 * @param  short *pVersion　	//(o) ユーザ部品Version
 * @param  short *pType			//(o) ユーザ部品=1 ユーザ定義エリア=2
 * @param  short *pPartsNumber	//(o) ユーザ部品の数
 *
 * @return short  0: 処理 
 *
 * @see 
 * @note 2005.12.06 [NSV6.x] キーボーダ機能対応
 */
#ifndef _LINUX
extern "C" __declspec(dllexport) short GetDllInfo(  HWND hWnd, HINSTANCE hInst,short *pVersion, short *pType, short *pPartsNumber)
#else /*!_LINUX*/
short FNC_VK_GetDllInfo(  HWND hWnd, HINSTANCE hInst,
				   short *pVersion,     //(o) ユーザ部品Version
				   short *pType,		//(o) ユーザ部品=1 ユーザ定義エリア=2
				   short *pPartsNumber	//(o) ユーザ部品の数
					)
#endif /*!_LINUX*/
{
	ASSERT((pVersion != NULL) && (pType != NULL) && (pPartsNumber != NULL));

	*pVersion = 0;		/* 任意								*/
	*pType = 1;			/* ユーザ部品=1 ユーザ定義エリア=2	*/
	// Modified by zzl 2005/12/08 begin
//	*pPartsNumber = 1;	/* ユーザ部品の数					*/
	*pPartsNumber = 2;	/* ユーザ部品の数					*/
	// Modified by zzl 2005/12/08 end

	TRACE0(("FNC_VK_GetDllInfo\n"));
	return(0);
}

/* ======================================================================== */
/**
 * GetPartsInfoの説明\n
 * 各ユーザ関数に関する情報取得
 *
 * @param  short nPartsNumber　	//(i) ユーザ部品の数
 * @param  _TCHAR *pszName		//(o) 部品名称登録
 * @param  _TCHAR *pszComment	//(o) 部品コメント登録
 * @param  DWORD *pDataSize     //(o) 部品用拡張データサイズ
 *
 * @return short  0: 処理　-1: 無処理
 *
 * @see 
 * @note 2005.12.06 [NSV6.x] キーボーダ機能対応
 */
#ifndef _LINUX
extern "C" __declspec(dllexport) short GetPartsInfo(  HWND hWnd, HINSTANCE hInst,short nPartsNumber, _TCHAR *pszName, _TCHAR *pszComment, DWORD *pDataSize)
#else /*!_LINUX*/
short FNC_VK_GetPartsInfo(  HWND hWnd, HINSTANCE hInst,
  						 short nPartsNumber,//(i) ユーザ部品の数
						 _TCHAR *pszName,   //(o) 部品名称登録
						 _TCHAR *pszComment,//(o) 部品コメント登録 
						 DWORD *pDataSize   //(o) 部品用拡張データサイズ
						 )
#endif /*!_LINUX*/
{
	ASSERT(!((pDataSize == NULL) && (nPartsNumber == 0)));
	
	TCHAR szBuf[50];
	CHAR portingMultiByte[11] = {'\0'};

	switch(nPartsNumber){
	case 0:
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, "OmKey",  -1, szBuf, 20 ); //20+1 ); //[NSV3 Porting]: TBD
		_tcscpy(pszName, szBuf);
		// [NSV3 Porting] : TBD Added Japanese character
//		portingMultiByte[0] = 0x4c; //"ｷ"
//		portingMultiByte[1] = 0x83; //"ｷ"
//		portingMultiByte[2] = 0x5b; //"ｰ"
//		portingMultiByte[3] = 0x81; //"ｰ"
//		portingMultiByte[4] = 0x88; //"処"
//		portingMultiByte[5] = 0x8f; //"処"
//		portingMultiByte[6] = 0x9d; //"理"
//		portingMultiByte[7] = 0x97; //"理"
		szBuf[0] = 0x834c; //"ｷ"
		szBuf[1] = 0x815b; //"ｰ"
		szBuf[2] = 0x8f88; //"処"
		szBuf[3] = 0x979d; //"理"
		szBuf[4] = 0x0; //'\0'

		//MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, "ｷｰ処理", -1, szBuf, 20 ); //20+1 ); //[NSV3 Porting]:

		_tcscpy(pszComment, szBuf);
	
	    *pDataSize = sizeof(OMKEY);		/* 部品用拡張データサイズ	*/
		TRACE0(("FNC_VK_GetPartsInfo\n"));
	    break;
	// Added by zzl 2005/12/08 begin
	case 1:
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, "OmListEx",  -1, szBuf, 20 ); //20+1 ); //[NSV3 Porting]:
		_tcscpy(pszName, szBuf);
		// [NSV3 Porting] : TBD Added Japanese character
//		portingMultiByte[0] = 0x8a; //"リ"
//		portingMultiByte[1] = 0x83; //"リ"
//		portingMultiByte[2] = 0x58; //"ス"
//		portingMultiByte[3] = 0x83; //"ス"
//		portingMultiByte[4] = 0x67; //"ト"
//		portingMultiByte[5] = 0x83; //"ト"
//		portingMultiByte[6] = 0x67; //"拡"
//		portingMultiByte[7] = 0x8a; //"拡"
//		portingMultiByte[8] = 0xa3; //"張"
//		portingMultiByte[9] = 0x92; //"張"
		szBuf[0] = 0x838a; //"リ"
		szBuf[1] = 0x8358; //"ス"
		szBuf[2] = 0x8367; //"ト"
		szBuf[3] = 0x8a67; //"拡"
		szBuf[4] = 0x92a3; //"張"
		szBuf[5] = 0x0; //'\0'

		//MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, "リスト拡張", -1, szBuf, 20 ); //20+1 ); //[NSV3 Porting]:
		//MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, portingMultiByte, -1, szBuf, 20 ); //20+1 ); //[NSV3 Porting]:
		_tcscpy(pszComment, szBuf);
	
	    *pDataSize = sizeof(OMLISTEX);		/* 部品用拡張データサイズ	*/
		TRACE0(("FNC_VK_GetPartsInfo OmListEx\n"));
		break;
	// Added by zzl 2005/12/08 end
	default:
	    return(-1);
	}
	return(0);
}

