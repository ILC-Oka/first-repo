// ============================================================================
// @(h) IpssApi2.cpp		Ver 2.00	( 2001.07.26 )

// 修正履歴
// 2001.07.26 T.Shimizu 新規作成
#include "nsbs.h"

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "PnlDlog.h"
#include "EndChg.h"
#include "COLOR.h"
#include "TagUtl.h"
#include "TagCheck.h"
#include "AptComDef.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;
extern short WINAPI IPSSIsDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum );
extern short WINAPI IPSSGetDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum );
extern short FinsRetryConfirm( SHORT sStn,BYTE ucCmd1,BYTE ucCmd2,SHORT nErr1,SHORT nErr2,PCHAR pcAddr,SHORT nMode);
extern short EipRetryConfirm( SHORT sStn, BYTE* pErr,PCHAR pcAddr, SHORT nMode);

#ifndef _LINUX
// 機能		:	共有メモリCWにUNICODE文字列書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリCBの指定アドレスにUNICODE文字列を書き込みます。
//				lLenが0以下のときは、文字列サイズ+1(WORD)書込み
//				lLenが正のときは、
//					文字列長がlLenより短ければ文字列サイズ+1(WORD)書込み
//					文字列長がlLenより長ければlLen(WORD)書込み
//				返り値が-1の場合は通信異常でユーザによって終了が
//				選択されていますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetCWStringU(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス
					unsigned long ulLen, // 文字数
					_TCHAR *pszData, // 書込み文字列バッファ
					int nPC) // 接続PC番号
{
	return PNLSetCWStringU(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, ulLen, pszData, nPC);
}

// 機能		:	共有メモリCWにマルチバイト文字列書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリCBの指定アドレスにマルチバイト文字列を書き込みます。
//				lLenが0以下のときは、文字列サイズ+1(WORD)書込み
//				lLenが正のときは、
//					文字列長がlLenより短ければ文字列サイズ+1(WORD)書込み
//					文字列長がlLenより長ければlLen(WORD)書込み
//				返り値が-1の場合は通信異常でユーザによって終了が
//				選択されていますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetCWStringM(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス
					unsigned long ulLen, // 文字数
					char *pszData, // 書込み文字列バッファ
					int nPC) // 接続PC番号
{
	ASSERT(pHandle != NULL);

	return PNLSetCWStringM(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, ulLen, pszData, nPC);
}
#endif



#ifndef	_LINUX
// 機能		:	共有メモリSBの値取得
//
// 返り値	:	値(0 or 1)
//
// 機能説明	:	INTAPANELが持っている共有メモリ読み出しバッファから
//				指定アドレスのSBの値を取得します。
//
WORD WINAPI IPSSVsmGetSB(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLGetSB( ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC );
}
#endif



#ifndef	_LINUX
// 機能		:	共有メモリSWの値取得
//
// 返り値	:	WORD値
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファから
//				指定アドレスのSWの値を取得します。
//
WORD WINAPI IPSSVsmGetSW(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLGetSW(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC);
}
#endif



#ifndef	_LINUX
ULONG WINAPI IPSSVsmRead(void *pHandle, ULONG ulType, ULONG ulTop, ULONG ulNum, short *psRet, int nPC)
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

	long lMin, lMax;
	WORD *p;

	switch( ulType ){
		case 0:
			lMin = pprgGlobal->getcbmin(nPC) * 1024;
			lMax = pprgGlobal->getcbmax(nPC) * 1024;
			if ( lMin > (long)ulTop || (long)ulTop*16 + (long)(ulNum * 16) >= lMax )
				return 1;
			{
				SbExclusion sema;  ///SB/SW領域排他制御(SB)
				p = pprgGlobal->getsbswcb(nPC) +
					(pprgGlobal->getvlinkssize(nPC, 2) / 16) +
					pprgGlobal->getvlinkssize(nPC, 3);
				memmove(psRet, &p[ulTop], ulNum*sizeof(short));
			}
			break;
		case 1:

			lMin = pprgGlobal->getcwmin(nPC) * 1024;
			lMax = pprgGlobal->getcwmax(nPC) * 1024;
			if ( lMin > (long)ulTop || (long)ulTop + (long)(ulNum) > lMax )
				return 1;
			pprgGlobal->movefromcw(psRet, nPC, ulTop, ulNum*sizeof(short));
			break;
		case 2:
			if ( 0 > ulTop*16 ||
				 (long)(ulTop*16 + ulNum*16)>= (long)pprgGlobal->getvlinkssize(nPC, 2))
				return 1;
			{
				SbExclusion sema;  ///SB/SW領域排他制御(SB)
				p = pprgGlobal->getsbswcb(nPC);
				memmove(psRet, &p[ulTop], ulNum*sizeof(short));
			}
			break;
		case 3:
			if ( 0 > (long)ulTop ||
				 (long)ulTop >= (long)pprgGlobal->getvlinkssize(nPC, 3))
				return 1;
			{
				SbExclusion sema;  ///SB/SW領域排他制御(SB)
				p = pprgGlobal->getsbswcb(nPC) + (pprgGlobal->getvlinkssize(nPC, 2) / 16);
				memmove(psRet, &p[ulTop], ulNum*sizeof(short));
			}
			break;
	}

	return 0;
}
#endif



#ifndef	_LINUX
// 機能		:	共有メモリCBの値取得
//
// 返り値	:	WORD値(0 or 1)
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファから
//				指定アドレスのCBの値を取得します。
//
// 作成日	:	'99.02.01
//
// 作成者	:	曽田 智敬
WORD WINAPI IPSSVsmGetCB(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLGetCB(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC);
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCWの値取得
//
// 返り値	:	値
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファの
//				指定アドレスから指定サイズ分CWの値を取得します。
//
void WINAPI IPSSVsmGetCW(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					unsigned long ulSize, // 取得サイズ(バイト数)
					void *pData, // 格納バッファ
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	PNLGetCW(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, ulSize, pData, nPC);
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCWのWORD値取得
//
// 返り値	:	WORD値
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファの
//				指定アドレスからCWの値をWORD値として取得します。
//
WORD WINAPI IPSSVsmGetCWWord(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLGetCWWord(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC);
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCWのshort値取得
//
// 返り値	:	short値
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファの
//				指定アドレスからCWの値をshort値として取得します。
//
short WINAPI IPSSVsmGetCWShort(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLGetCWShort(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC);
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCWのlong値取得
//
// 返り値	:	long値
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファの
//				指定アドレスからCWの値をlong値として取得します。
//
long WINAPI IPSSVsmGetCWLong(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLGetCWLong(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC);
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCWのunsigned long値取得
//
// 返り値	:	unsigned long値
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファの
//				指定アドレスからCWの値をunsigned long値として取得します。
//
unsigned long WINAPI IPSSVsmGetCWULong(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLGetCWULong(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC);
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCWのfloat値取得
//
// 返り値	:	unsigned long値
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファの
//				指定アドレスからCWの値をfloat値として取得します。
//
float WINAPI ISPPVsmGetCWFloat(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLGetCWFloat(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC);
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCWのUNICODE文字列取得
//
// 返り値	:	なし
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファの
//				指定アドレスからCWの値をUNICODE文字列として取得します。
//				格納バッファは文字数+1文字分確保してください。
//				文字列+1にNULLをセットします。
//
void WINAPI IPSSVsmGetCWStringU(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					long lLen, // 文字数
					_TCHAR *pszData, // 格納バッファ
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	PNLGetCWStringU(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, lLen, pszData, nPC);
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCWのマルチバイト文字列取得
//
// 返り値	:	なし
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファの
//				指定アドレスからCWの値をマルチバイト文字列として取得します。
//				格納バッファは文字数+1文字分確保してください。
//				文字列+1にNULLをセットします。
//
void WINAPI IPSSVsmGetCWStringM(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					long lLen, // 文字数
					char *pszData, // 格納バッファ
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	PNLGetCWStringM(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, lLen, pszData, nPC);
}
#endif



// 機能		:	共有メモリSBに値書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリSBの指定アドレスに値を書き込みます。
//				返り値が-1の場合は通信異常でユーザによって終了が選択されて
//				いますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetSB(
				void *pHandle, // 部品ハンドル
				long lAdrs, // アドレス
				WORD wData, // 書込み値
				int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

#ifdef _LINUX
	/* NSではPNLSetCB関数で$SBにｾｯﾄする */
	return PNLSetCB(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, wData, nPC);
#else
	return PNLSetSB(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, wData, nPC);
#endif
}

// 機能		:	共有メモリSWに値書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリSWの指定アドレスに値を書き込みます。
//				返り値が-1の場合は通信異常でユーザによって終了が選択されて
//				いますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetSW(
				void *pHandle, // 部品ハンドル
				long lAdrs, // アドレス
				WORD wData, // 書込み値
				int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

#ifdef _LINUX
	/* NSではPNLSetCWWord関数で$SWにｾｯﾄする */
	return PNLSetCWWord(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, wData, nPC);
#else
	return PNLSetSW(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, wData, nPC);
#endif
}



#ifndef _LINUX
// 機能		:	共有メモリCBに値書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリCBの指定アドレスに値を書き込みます。
//				返り値が-1の場合は通信異常でユーザによって終了が選択されて
//				いますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetCB(
				void *pHandle, // 部品ハンドル
				long lAdrs, // アドレス
				WORD wData, // 書込み値
				int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLSetCB(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, wData, nPC);
}
#endif



// 機能		:	共有メモリCWに値書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリCWの指定アドレスから指定サイズ分値を書き込みます。
//				返り値が-1の場合は通信異常でユーザによって終了が選択されて
//				いますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetCW(
					void *pHandle, // 部品ハンドル
				long lAdrs, // アドレス
				unsigned long ulSize, // 書込みサイズ
				void *pData, // 書込みバッファの先頭へのポインタ
				int nPC) // 接続PC番号
{
	ASSERT(pHandle != NULL);

	return PNLSetCW(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, ulSize, pData, nPC);
}

// 機能		:	共有メモリCWにWORD値書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリCBの指定アドレスにWORD値を書き込みます。
//				返り値が-1の場合は通信異常でユーザによって終了が
//				選択されていますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetCWWord(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス
					WORD wData, // 書込み値
					int nPC) // 接続PC番号
{
	ASSERT(pHandle != NULL);

	return PNLSetCWWord(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, wData, nPC);
}

// 機能		:	共有メモリCWにshort値書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリCBの指定アドレスにshort値を書き込みます。
//				返り値が-1の場合は通信異常でユーザによって終了が
//				選択されていますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetCWShort(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス
					short sData, // 書込み値
					int nPC) // 接続PC番号
{
	ASSERT(pHandle != NULL);

	return PNLSetCWShort(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, sData, nPC);
}



#ifndef	_LINUX
// 機能		:	共有メモリCWにlong値書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリCBの指定アドレスにlong値を書き込みます。
//				返り値が-1の場合は通信異常でユーザによって終了が
//				選択されていますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetCWLong(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス
					long lData, // 書込み値
					int nPC) // 接続PC番号
{
	ASSERT(pHandle != NULL);

	return PNLSetCWLong(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, lData, nPC);
}
#endif



#ifndef	_LINUX
// 機能		:	共有メモリCWにunsigned long値書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリCBの指定アドレスにunsigned long値を書き込みます。
//				返り値が-1の場合は通信異常でユーザによって終了が選択されて
//				いますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetCWULong(
				void *pHandle, // 部品ハンドル
				long lAdrs, // アドレス
				ULONG ulData, // 書込み値
				int nPC) // 接続PC番号
{
	ASSERT(pHandle != NULL);

	return PNLSetCWULong(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, ulData, nPC);
}
#endif



#ifndef	_LINUX
// 機能		:	共有メモリCWにfloat値書込み
//
// 返り値	:	 1:成功
//				 0:失敗
//				-1:失敗したので終了
//
// 機能説明	:	共有メモリCBの指定アドレスにfloat値を書き込みます。
//				返り値が-1の場合は通信異常でユーザによって終了が
//				選択されていますので終了処理を行ってください。
//
int WINAPI IPSSVsmSetCWFloat(
				void *pHandle, // 部品ハンドル
				long lAdrs, // アドレス
				float fData, // 書込み値
				int nPC) // 接続PC番号
{
	ASSERT(pHandle != NULL);

	return PNLSetCWFloat(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, fData, nPC);
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCBの値反転
//
// 返り値	:	 1:成功
//				-1:失敗のため終了
//
// 機能説明	:	INTAPANELが持っている共有メモリ読み出しバッファの
//				指定アドレスのCB値を反転します。
//				返り値が-1の場合は通信異常でユーザによって終了が選択されて
//				いますので終了処理を行ってください。
//
int WINAPI IPSSVsmReverseCB(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLReverseCB( ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC );
}
#endif



#ifndef _LINUX
// 機能		:	共有メモリCBの値取得とゼロクリア
//
// 返り値	:	 1:成功
//				-1:失敗のため終了
//
// 機能説明	:	RUNが持っている共有メモリ読み出しバッファの
//				指定アドレスからCBの値を取得し読み出しバッファの値を
//				ゼロクリアします。
//				返り値が-1の場合は通信異常でユーザによって終了が選択されて
//				いますので終了処理を行ってください。
//
int WINAPI IPSSVsmGetAndResetCB(
					void *pHandle, // 部品ハンドル
					long lAdrs, // アドレス番号
					int nPC) // 接続PC番号(0:自PC)
{
	ASSERT(pHandle != NULL);

	return PNLGetAndResetCB( ((PANEL_USER_DLL*)pHandle)->getprgGlobal(), lAdrs, nPC );
}
#endif



// 機能		:	ローカルデバイスの登録
//
// 返り値	:	なし
//
// 機能説明	:	メッセージ通信用にローカルデバイスを登録します。
//
void WINAPI IPSSDeviceAdr2Local(
						void *pHandle, // 部品ハンドル
						PNUM_NUM_RUN pnumrV, // ローカルデバイス番号格納用
						PADDRESS_NUM paddressV, int nDataType ) // アドレス
{
	ASSERT(pHandle != NULL);
	ASSERT(pnumrV != NULL);

	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;

	PNLAdr2Local( &pnumrV->wLocalNum, paddressV, pudData->getcliInfo_nCM(),
		pudData->getcliInfo_pulCount(), pudData->getcliInfo_pulSize(),
		pudData->getprgGlobal(), pudData->getcliInfo_prmVal(),
		pudData->getcliInfo_pemhLocal(), nDataType );
}



// 機能		:	ローカルデバイスの登録(オフセット付き)
//
// 返り値	:	なし
//
// 機能説明	:	メッセージ通信用にローカルデバイスを登録します。
//
void WINAPI IPSSDeviceAdr2LocalEx(
						void *pHandle, // 部品ハンドル
						PNUM_NUM_RUN pnumrV, // ローカルデバイス番号格納用
						PADDRESS_NUM paddressV , // アドレス
						long lOffset, int nDataType )			 // アドレス先頭からのオフセット
{
	WORD wLocalNum;

	ASSERT(pHandle != NULL);

	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;

	if(pnumrV == NULL){
		PNLAdr2LocalEx( &wLocalNum, paddressV, pudData->getcliInfo_nCM(),
			pudData->getcliInfo_pulCount(), pudData->getcliInfo_pulSize(),
			pudData->getprgGlobal(), pudData->getcliInfo_prmVal(),
			pudData->getcliInfo_pemhLocal(),lOffset, nDataType );
	} else {
		PNLAdr2LocalEx( &pnumrV->wLocalNum, paddressV, pudData->getcliInfo_nCM(),
			pudData->getcliInfo_pulCount(), pudData->getcliInfo_pulSize(),
			pudData->getprgGlobal(), pudData->getcliInfo_prmVal(),
			pudData->getcliInfo_pemhLocal(),lOffset, nDataType );
	}
}



//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSDeviceAdrCopy2NumDefaultの説明\n
 *  NUM_NUM_RUNデータへ初期値を格納\n
 *  ここで設定されたNUM_NUMの個数とモニタ登録の際の個数が一致しないとRUNは、
 *  モニタ対象をうまく把握できない。
 *
 * @param void *pHandle
 *				I:部品ハンドル
 * @param PNUM_NUM_RUN pnumrV
 * 				I:モニタ値格納用構造体
 * @param PADDRESS_NUM paddressV
 *				I:通信アドレス
 *
 * @return void none
 *
 * @see	各アドレス設定箇所から
 * @todo 1. 2007.11.21 [NSV700E] DF1の2ワードアドレスのビットの場合は2ワード登録する。
*/
void WINAPI IPSSDeviceAdrCopy2NumDefault(
								void *pHandle, // 部品ハンドル
								PNUM_NUM_RUN pnumrV, // モニタ値格納用
								PADDRESS_NUM paddressV) // 通信アドレス
{
	WORD *pwNum = NULL;

	ASSERT(pHandle != NULL);

	pwNum = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getlocaldevnum();
	if( !pwNum ){
		return;
	}
	PNLAdrCopy2NumDefault( pnumrV, paddressV, pwNum,((PANEL_USER_DLL*)pHandle)->getdataValid());

	// todo 1.
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&paddressV->data.localdevDev;
	if( pOmDev->bBit ){
		if( IPSSGetDF1DwordBit( pHandle, paddressV ) == TYPE_EVEN_NUMBER ){
			// モニタ数および、ローカルデバイス数を一つ増やしておく
			(pwNum[0])++;
			POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&paddressV->data.localdevDev;
			// 奇数アドレスの場合IPSSGetDF1DwordBit内で-1されているため戻しておく
			pOmDev->lAddress += 1;
		}
	}
}

// 機能		:	NUM_NUM_RUNデータへ初期値を格納(連続個数登録)
//
// 返り値	:	なし
//
// 機能説明	:	NUM_NUM_RUNデータへ初期値を格納します。
//
void WINAPI IPSSDeviceAdrCopy2NumDefaultEx(
								void *pHandle, // 部品ハンドル
								PNUM_NUM_RUN pnumrV, // モニタ値格納用
								PADDRESS_NUM paddressV, // 通信アドレス
								long lCnt)				// 連続アドレス個数
{
	WORD *pwNum = NULL;
	int i = 0;

	ASSERT(pHandle != NULL);

	pwNum = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getlocaldevnum();
	if( !pwNum ){
		return;
	}
	for( i = 0; i < lCnt; i++ ){
		PNLAdrCopy2NumDefault( pnumrV, paddressV, pwNum,((PANEL_USER_DLL*)pHandle)->getdataValid());
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSCountLocalDevの説明\n
 *  ローカルデバイスの個数をカウント\n
 *
 * @param void *pHandle
 *				I:部品ハンドル
 * @param PNUM_NUM_RUN pnumrV
 * 				I:モニタ値格納用構造体
 * @param PADDRESS_NUM paddressV
 *				I:通信アドレス
 *
 * @return void none
 *
 * @see		AlmSetAddress(),TrendSetAddress()
 * @todo 1.	2007.11.21 [NSV700E] DF1の2ワードアドレスのビットの場合は2ワード登録する。
 * @todo 2.	2008.02.21 [NSV800] TAGDEVICE分岐
*/
void WINAPI IPSSCountLocalDev(
								void *pHandle, // 部品ハンドル
								PADDRESS_NUM paddressV) // 通信アドレス
{
	WORD *pwNum = NULL;

	ASSERT(pHandle != NULL);
	ASSERT(paddressV != NULL);

	pwNum = ((PANEL_USER_DLL*)pHandle)->getprwGlobal()->getlocaldevnum();
	if( !pwNum ){
		return;
	}
	if( IPSSIsLocalAddress( paddressV->nType ) ){
		pwNum[0]++;
		// todo 1.
		POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&paddressV->data.localdevDev;
		if( pOmDev->bBit ){
			if( IPSSGetDF1DwordBit( pHandle, paddressV ) == TYPE_EVEN_NUMBER ){
				// モニタ数および、ローカルデバイス数を一つ増やしておく
				( pwNum[0] )++;
				POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&paddressV->data.localdevDev;
				// 奇数アドレスの場合IPSSGetDF1DwordBit内で-1されているため戻しておく
				pOmDev->lAddress += 1;
			}
		}
	}else if( IsTagDevice( paddressV->nType ) ){
		pwNum[0]++;
	}
}

// 機能		:	NUM_NUM_RUNデータに共有メモリ・ローカルデバイス値セット
//
// 返り値	:	1:変化あり
//				0:変化なし
//
// 機能説明	:	ADDRESS_NUMで指定した共有メモリ・ローカルデバイス値を
//				NUM_NUM_RUNデータにセットします。
//
short WINAPI IPSSSetNumrData(
						void *pHandle, // 部品ハンドル
						PADDRESS_NUM paddressV, // 通信アドレス
						PNUM_NUM_RUN pnumrV,  // モニタ値格納用
						WORD wType) // データ型
{
	ASSERT(pHandle != NULL);

	return PNLSetNumData( paddressV, pnumrV, ((PANEL_USER_DLL*)pHandle)->getprwGlobal(), wType);
}

// 機能		:	NUM_NUM_RUNデータの有効／無効を確認
//
// 返り値	:	1:有効(設定なし)
//				0:無効
//
// 機能説明	:	NUM_NUM_RUNデータの有効／無効を確認します。
//
WORD WINAPI IPSSIsNumrValid(
						PNUM_NUM_RUN pnumrV)// 値を参照するNUM_NUM_RUNへのポインタ
{
	return PNLIsNumValid(pnumrV);
}

/// 機能		:	表示制御用NUM_NUM_RUNデータの有効／無効を確認
//
// 返り値	:	1:表示
//				0:非表示(設定なし)
//
// 機能説明	:	NUM_NUM_RUNデータの有効／無効を確認します。
//
/// 制御フラグの値または制御フラグの通信結果無効状態を返す
/**
* @param PNUM_NUM_RUN	pnumrV	値を参照するNUM_NUM_RUNへのポインタ
* @return	WORD \n
*			0 : NUM_NUM_RUNの値は0 ( 0は[無効]or[非表示]or[入力禁止]を示す ) \n
*				又はpnumrVの通信結果が無効 \n
*			1 : NUM_NUM_RUNの値は1 ( 1は[有効]or[表示]or[入力許可]を示す )
*/
WORD WINAPI IPSSIsNumrDisp(
						PNUM_NUM_RUN pnumrV)// 値を参照するNUM_NUM_RUNへのポインタ
{
	return PNLIsNumDisp(pnumrV);
}

/**
 * NUM_NUM_RUNデータの値を取得する関数です。 \n
 * PNLIsNumrData()関数の結果をそのまま返す。
 *
 * @param PNUM_NUM_RUN pnumrV \n
 *         I: 値を参照するNUM_NUM_RUNへのポインタ \n
 * @param void *pvData \n
 *         O: 値を格納するバッファ \n
 *
 * @return short 0以上:データ型(0:未設定) / -1:無効
 *
 * @see 各部品
 *
 */
short WINAPI IPSSIsNumrData(
						PNUM_NUM_RUN pnumrV,// 値を参照するNUM_NUM_RUNへのポインタ
						void *pvData)// 値を格納するバッファ
{
	return PNLIsNumrData( pnumrV, pvData);
}

// 機能		:	NUM_NUMデータの値取得
//
// 返り値	:	0以上	:データ型（0 未設定)
//				-1		:無効
//
// 機能説明	:	NUM_NUMデータの値を取得しバッファへ格納します。。
//
short WINAPI IPSSIsNumData(
						PNUM_NUM pnumV,// 値を参照するNUM_NUMへのポインタ
						void *pvData) // 値を格納するバッファ
{
	return PNLIsNumData(pnumV, pvData);
}

// 機能		:	NUM_NUM_RUNデータをdoubleで取得
//
// 返り値	:	値（無効なデータの場合は0.0となります。)
//
// 機能説明	:	NUM_NUM_RUNデータの値をdoubleで返します。。
//
double WINAPI IPSSIsNumrDouble(
							PNUM_NUM_RUN pnumrV)// 値を参照するNUM_NUM_RUNへのポインタ
{
	return PNLIsNumrDouble(pnumrV);
}

// 機能		:	NUM_NUMデータをdoubleで取得
//
// 返り値	:	値（無効なデータの場合は0.0となります。)
//
// 機能説明	:	NUM_NUMデータの値をdoubleで返します。。
//
double WINAPI IPSSIsNumDouble(
							PNUM_NUM pnumV)// 値を参照するNUM_NUMへのポインタ
{
	return PNLIsNumDouble(pnumV);
}

// 機能		:	NUM_NUM_RUNデータが格納されているかを確認
//
// 返り値	:	1:セットあり
//				0:セットなし
//
// 機能説明	:	NUM_NUM_RUNデータが格納されているかを確認します。
//
int WINAPI IPSSIsNumrSet(
					PNUM_NUM_RUN pnumrV)// 値を参照するNUM_NUM_RUNへのポインタ
{
	return PNLIsNumrSet(pnumrV);
}

// 機能		:	NUM_NUM_RUNに格納されているBYTE型数値をdoubleで返す
//
// 返り値	:	値
//
// 機能説明	:	ビッグエンディアン環境では1バイト数値は定数即値直接指定時とローカルアドレス参照時で
//				格納バイト位置が異なるので、その判定を行い、適切な値を返す。
//
double WINAPI IPSSIsNumrDoubleByte(PNUM_NUM_RUN pnumrV, unsigned short nType )
{
	return	( pnumrV->nNum == 0 )				//アドレス指定時(間接指定時)
			?	(nType == TYPE_CHAR)
				?	(double)ifcCHARonCHANNEL(pnumrV->data)		// CHAR型
				:	(double)ifcBYTEonCHANNEL(pnumrV->data)		// BYTE型
			:	(pnumrV->nType == TYPE_CHAR)	//定数即値直接指定時
				?	(double)pnumrV->data.cData					// CHAR型
				:	(double)pnumrV->data.bData;					// BYTE型
}

/**
 * LINT/ULINT型のNUM_NUM_RUNデータの値を取得する関数です。 \n
 *
 * @param PNUM_NUM_RUN pnumrV \n
 *         I: 値を参照するNUM_NUM_RUNへのポインタ \n
 * @param unsigned short nSign \n
 *         I: 符号有無 !0:符号付き、0:符号なし \n
 *
 * @return ; 値
 *
 * @see 各部品
 *
 */
double WINAPI IPSSIsNumrDoubleINT64(
	PNUM_NUM_RUN		pnnr		// 値を参照するNUM_NUM_RUNへのポインタ
,	unsigned short		nSign		// 符号あり・なし
){
	#ifdef _LINUX

	union{
		ULONGLONG		ull1;
		LONGLONG		ll1;
	} u;

	IPSSIsNumrData(pnnr,(void *)&u.ull1);

	// 上下限値間接指定でエンディアン反転しているので、その補正
	WORD*	w4 = (WORD*)&u.ull1;
	WORD	ww[4];

	ww[0] = w4[3];
	ww[1] = w4[2];
	ww[2] = w4[1];
	ww[3] = w4[0];



	u.ull1.h_ul = *(DWORD*)&ww[0];
	u.ull1.l_ul = *(DWORD*)&ww[2];

	if ( nSign ){
		// 符号あり
		return	PNL_LINT2double( u.ll1 );
	}else{
		// 符号なし
		return	PNL_ULINT2double( u.ull1 );
	}

	#else

	return	IPSSIsNumrDouble(pnnr);

	#endif
}


/**
 * LREAL型のNUM_NUM_RUNデータの値を取得する関数です。 \n
 *
 * @param PNUM_NUM_RUN pnumrV \n
 *         I: 値を参照するNUM_NUM_RUNへのポインタ \n
 *
 * @return ; 値
 *
 * @see 各部品
 *
 */
double WINAPI IPSSIsNumrDoubleLREAL(
	PNUM_NUM_RUN		pnnr		// 値を参照するNUM_NUM_RUNへのポインタ
){
	#ifdef _LINUX

	WORD	ull[4];
	WORD	w_swap;

	IPSSIsNumrData( pnnr, (void*)ull );

	w_swap = ull[0];
	ull[0] = ull[3];
	ull[3] = w_swap;

	w_swap = ull[1];
	ull[1] = ull[2];
	ull[2] = w_swap;

	return	*(double*)ull;

	#else

	return	IPSSIsNumrDouble(pnnr);

	#endif
}


/**
 * 文字列→通信アドレス構造体変換を行う関数です。\n
 * @param void* pHandle \n
 *      	I: 部品ハンドル
 * @param TCHAR* pzString \n
 * 			I: 通信アドレス文字列
 * @param WORD wType \n
 * 			I: 変換タイプ (未使用)
 * @param ADDRESS_NUM *addrnumMem  \n
 * 			I: 通信アドレス構造体
 * @return int 1:正常終了/0:異常終了
 * @see ReadFinsCmmmand()
 * @todo 1. 2005.03.04[NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応。処理見直し。
 */
int WINAPI IPSSChangeDeviceAddress(
	void* pHandle ,				//部品ハンドル
	TCHAR* pzString ,			//通信アドレス文字列
	WORD wType,					//変換タイプ
	ADDRESS_NUM *addrnumMem )	//通信アドレス構造体
{
	WORD i;
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

	memset(addrnumMem,0,sizeof(ADDRESS_NUM));
	if( _tcslen(pzString) == 0){
		addrnumMem->nType = TYPE_NON;
		return(1);
	}

	int nCM = 0;

	if ( pprgGlobal->getstring2struct(nCM) != NULL ){
		// CM NO.を取り出す(現状は0固定)
// 2006.01.30	[NSV660]nCmNoはマルチベンダ以外で使用不可
//		addrnumMem->data.localdevDev.nCmNo = 0;
		if((pprgGlobal->getstring2struct(nCM))( pHandle, pzString, &addrnumMem->data.localdevDev,TEXT("")) == TRUE ){
			addrnumMem->nType = TYPE_LOCAL;
			return 1;
		}
	}
	return 0;
}



// 機能		:	TYPE_LOCAL系(TYPE_LOCAL/LOCALL/LOCALLL)か判定
// 返り値	:	TRUE/FALSE
int WINAPI IPSSIsLocalAddress(unsigned short nType)
{
	return ( nType == TYPE_LOCAL || nType == TYPE_LOCALL || nType == TYPE_LOCALLL)? TRUE:FALSE;
}

// 機能		:	Local deviceかどうかの判定
// 返り値	:	TRUE/FALSE
// 機能説明	:	Local deviceかどうかの判定
//
int WINAPI IPSSIsLocalDevice(
					void *pHandle, // 部品ハンドル
					ADDRESS_NUM *aNum)	// アドレス情報
{
	return ( IPSSIsLocalAddress( aNum->nType ) || IsTagDevice( aNum->nType ) )? TRUE:FALSE;
}

/////////////////////////////////////////////////////////////////////////////
/**
* IPSSCheckDataTypeの説明（ホストタイプの判別）\n
* 部品のデータ型とタグのデータ型を比較する処理
*
* @param		void 			*pHandle,	// 部品ハンドル
* @param		PADDRESS_NUM 	paddressV,	// ADDRESS_NUM
* @param		long 			lPoints,	// データ点数
* @param		long 			lOffset,	// アドレスのオフセット位置
* @param		int 			nDataType,	// データタイプ
*
* @return int	1:OK / 0:NG
*
*/
short WINAPI IPSSCheckDataType(
					void *pHandle,			// 部品ハンドル
					PADDRESS_NUM paddressV, // 通信アドレス
					long lPoints,			// データ点数
					long lOffset,			// オフセット位置
					int nDataType ) 		//データタイプ
{
	return PNLCheckDataType( paddressV, lPoints, lOffset, nDataType, true );
}


void WINAPI IPSSConfirmDataTypeError( PADDRESS_NUM paddressV )
{
	BYTE res[8] = {0};
	PTAG_DEVICE pTagDev = (PTAG_DEVICE)&paddressV->data.localdevDev;
	short nHostID = pTagDev->wHostID;
	BYTE bAddr[4] ={0};
	memcpy( bAddr, &pTagDev->dwKey, sizeof(DWORD) );
	EipRetryConfirm( nHostID, res, PCHAR(bAddr),TAGTYPE_ERROR_CONFIRM);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSIsByteAddressNumの説明\n
 *   WORDデバイス(TYPE_LOCAL,TYPE_TAGDVICE_BYTE)か判断する関数です。\n
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
bool WINAPI IPSSIsByteAddressNum( PADDRESS_NUM paddressV )
{
	return PNLIsByteAddressNum( paddressV );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSIsWordAddressNumの説明\n
 *   WORDデバイス(TYPE_LOCAL,TYPE_TAGDVICE_WORD)か判断する関数です。\n
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス情報 \n
 * @return	bool 判定 true:OK false:NG
 */
bool WINAPI IPSSIsWordAddressNum( PADDRESS_NUM paddressV )
{
	return PNLIsWordAddressNum( paddressV );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSIsLongAddressNumの説明\n
 *   LONGデバイス(TYPE_LOCALL,TYPE_TAGDEVICE_LONG)か判断する関数です。\n
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス \n
 * @return	bool 判定 true:OK false:NG
 */
bool WINAPI IPSSIsLongAddressNum( PADDRESS_NUM paddressV )
{
	return PNLIsLongAddressNum( paddressV );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSIsLongLongAddressNumの説明\n
 *   LONGデバイス(TYPE_LOCALL,TYPE_TAGDEVICE_LONG)か判断する関数です。\n
 *
 * @param PADDRESS_NUM paddressV \n
 *         I: アドレス \n
 * @return	bool 判定 true:OK false:NG
 */
bool WINAPI IPSSIsLongLongAddressNum( PADDRESS_NUM paddressV )
{
	return PNLIsLongLongAddressNum( paddressV );
}

/////////////////////////////////////////////////////////////////////////////
/**
* IPSSCheckHostTypeの説明（ホストタイプの判別）\n
* 指定されたホストIDのホストがFINSなのか、EIPなのか、それともそれ以外なのかを
* 判別します。
*
* @param int				hostId		I:ホストID
*
* @return int				ホストタイプ（0:FINS, 1:EIP, それ以外:予期しないエラー）
*
*/
extern bool VLA_isEipHost( int hostNo );
int WINAPI IPSSCheckHostType(int hostId)
{
	int		retValue=0;

	if(FALSE == VLA_isEipHost( hostId ))
	{
		retValue=0;
	}
	else
	{
		retValue=1;
	}
	return retValue;
}


/////////////////////////////////////////////////////////////////////////////
/**
* IPSSCheckNexHostの説明（ホストタイプの判別）\n
* 指定されたホストIDのホストがNEXなのか、それ以外なのかを
* 判別します。
*
* @param WORD				wHostId		I:ホストID
*
* @return BOOL				TRUE：NEXホスト、FALSE：NEXホスト以外
*
*/
BOOL WINAPI IPSSCheckNexHost(WORD wHostId)
{
	return PNLLDIsNexHost(wHostId);
}


/**
 * IPSSGetTagNameの説明（タグ名の取得） \n
 * 指定されたkeyのタグ名を取得する関数です。\n
 * この関数はファイルにアクセスするので、スピードが要求される場所や、何度も呼び出される処理では使用しないでください。\n
 * なお、タグ名の最大値はMIN_CONTENTS_BYTE_SIZEで定義されています。
 * @out		PADDRESS_NUM	paddressV	取得したいタグのkey
 * @out		char*			tagName		タグ名を返すためのバッファ \n
 * @in		int				tagNameSize	タグ名を返すためのバッファのサイズ（byte）
 * @return int \n
 *		タグの場合：TRUE \n
 *		タグでない場合：FALSE \n
 *		エラーが発生した場合はtagNameに'0'をセットし、TRUEを返します。 \n
 * @see		 \n
 * @todo
 */
int WINAPI IPSSGetTagName(void *pHandle, PADDRESS_NUM paddressV, char* tagName, int tagNameSize)
{
	int	returnValue;
	PTAG_DEVICE pTagDev = ( PTAG_DEVICE )&(paddressV->data.localdevDev);
	// タグかどうかを判別します。
	if( IsTagDevice( paddressV->nType ) )
	{	// タグの場合、タグ名を取得し、TRUEを返します。
		returnValue = PNLTgChkGetTagNameById(pTagDev->wHostID, pTagDev->dwKey, tagName, tagNameSize);
		if(SUCCESS != returnValue)
		{	// タグ名が取得できなかった場合は'\0'をセットします。
			tagName[0]=(char)0;
		}
		returnValue = (int)TRUE;
	}
	else
	{	// タグでなかった場合
		returnValue = (int)FALSE;
	}
	return returnValue;
}


/////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetTagTypeの説明（タグ型及び、要素数の取得）\n
* 指定されたホストIDの指定されたkeyのタグについて、タグ名と型、要素数を取得します。
*
* @param int				pHandle				I:部品ハンドル
*		PADDRESS_NUM		paddressV			I:取得したいタグのkey
*		int &				nDataType			O:タグの型を返す
*		DWORD &				dwArrayElementNum	O:タグの要素数を返す。配列でないなら0を返す
*
* @return int				true:タグでかつ情報取得できた場合, false:タグ以外、もしくは情報取得できなかった場合
*
*/
int WINAPI IPSSGetTagType(void *pHandle, PADDRESS_NUM paddressV, int &nDataType, DWORD &dwArrayElementNum)
{
	static	CTagListUse	tagListUse;
	int	returnValue=0;
	PTAG_DEVICE pTagDev = ( PTAG_DEVICE )&(paddressV->data.localdevDev);

	// タグかどうかを判別します。
	if( IsTagDevice( paddressV->nType ) )
	{	// タグの場合、タグ名、データ型、要素数を取得し、TRUEを返します。
		tagListUse.FindTag(pTagDev->wHostID, pTagDev->dwKey, nDataType, dwArrayElementNum,returnValue);
		// 既にタグ名がアドレスに置き換えられている可能性があるので、返り値とreturnValueは見ない。

		returnValue = (int)TRUE;
	}
	else
	{	// タグでなかった場合
			returnValue = (int)FALSE;
	}
	return returnValue;
}


/////////////////////////////////////////////////////////////////////////////
/**
* IPSSChangeDataTypeToDataSizeの説明\n
* データ型をデータサイズ（単位byte）に変換します。\n
*
* @param int				pHandle				I:部品ハンドル
*		int &				nDataType			I:タグのデータ型
*
* @return int				タグのデータサイズ（byte）
*							エラーの場合GetAddressNumDataSizeForByteの仕様に従い、sizeof(WORD)を返す。
*
*/
int WINAPI IPSSChangeDataTypeToDataSize(void *pHandle, int nDataType)
{
	int	dataSize=0;

	dataSize=(int)GetTagDeviceType( nDataType );
	dataSize=(int)GetAddressNumDataSizeForByte(dataSize);
	return	dataSize;
}


/**
 * 機種に応じた0101のMAX数を取得する関数です。
 * 機種番号32以降は起動時に保持しておいたホストの情報を取得する。
 *
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param PADDRESS_NUM paddressV \n
 *         I: 読出す通信アドレス構造体のポインタ
 * @param WORD& nMaxPacketNum \n
 *         O: 最大パケット数
 * @param BOOL& bByte \n
 *         O: バイトデバイスかどうかのフラグ
 *
 * @return int 0：取得成功
 *
 * @see IPSSGetMemData()
 *
 * @note	[NSV800] 処理を関数化 新規作成
 */
static int GetMaxReadPacketNum( void* pHandle, PADDRESS_NUM paddressV, WORD& nMaxPacketNum, BOOL& bByte )
{
	HOST hostData = {0};			// ホスト情報
	HOST_RUN hostRunData = {0};		// RUN用のホスト情報
	WORD wDev = 0;				// デバイス番号(OMRON_DEVICEのnDev)

	POMRON_DEVICE localDev = (POMRON_DEVICE)&paddressV->data.localdevDev;

	ExtGetHostName( localDev->wHostID, &hostData );
	IPSSGetRunHostInfo( pHandle, paddressV, &hostRunData );

	// Siemens対応 ReadCMEMのバイトデバイス対応
	if( hostData.wTarget == PLC_TYPE_SS7 ){
		if(localDev->bBit == 0){
			wDev = ( localDev->nDev << 5 ) | ( localDev->nCmNo << 1 ) | ( localDev->nSpare1 );
			if( ( wDev == 41 ) || ( wDev == 42 ) || ( wDev == 43 ) || ( wDev >= 46 && wDev <= 4140 ) ){
				bByte = TRUE;
				nMaxPacketNum = S7_BYTE_MAX_COMM_PACKET_NUM;		// MAX 63CH
			}
		}
	// 通信最大パケット数を取得する
	}else{
		// RUN用のホスト情報から0101MAX値を取得する(Modbus以降対応)
		if( hostRunData.wTarget >= PLC_TYPE_MODBUS_MODICON ){
			nMaxPacketNum = hostRunData.Max0101CmdNum;
		}else{
			int i = 0;
			// 機種番号をキーに通信最大パケット数を取得する
			for( i = 0; i < HOST_PACKET_TABLE_NUM; i++ ){
				if( HostPacketTable[i].nTarget == hostData.wTarget ){
					nMaxPacketNum = HostPacketTable[i].nMaxPacketNum;
					// ビットの場合、127点書き込みまで可能とする
					if( localDev->bBit ){
						// 2ワードアドレスのビットの場合、最大で143点読み出す（1ワード余分に読むため）
						if( IPSSIsDF1DwordBit( pHandle, paddressV ) ){
							nMaxPacketNum = DF1_MAX_DWORD_BIT_COMM_PACKET_NUM;
						}else{
							nMaxPacketNum = MAX_COMM_PACKET_NUM;
						}
					}
					break;
				}
			}
			// 見つからなかった場合、全て127CHとする（OMRONPLCのデフォルト値）
			if( i >= HOST_PACKET_TABLE_NUM ){
				nMaxPacketNum = MAX_COMM_PACKET_NUM;
			}
		}
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}




// 機能		:	指定デバイスアドレスへ値の書込み
//
// 返り値	:  -1:エラー終了
//				0:範囲外
//				1:正常終了
//
// 機能説明	:	指定デバイスアドレスへ値を書き込みます。
//
/**
* 指定デバイスへの値書込み（値が直値）
* @param void			*pHandle	部品ハンドル
* @param PADDRESS_NUM	paddressV	書込み通信アドレス
* @param ULONG			ulData		書き込む値
* @param WORD			wNum		ローカルデバイス番号
* @return int \n
*			-1以外 : 書込み要求処理完了	\n
*			-1     : 書込み不可能・・・エラー終了
*/
int WINAPI IPSSDeviceWriteAddress(
						void *pHandle, // 部品ハンドル
						PADDRESS_NUM paddressV, // 通信アドレス
						ULONG ulData, // 値
						WORD wNum) //ローカルデバイス番号
{
	ASSERT(pHandle != NULL);
	return PNLWriteAddress(((PANEL_USER_DLL*)pHandle)->getprwGlobal(), paddressV, ulData, wNum);
}

// 機能		:	指定デバイスアドレスへ値の書込み
//
// 返り値	:  -1:エラー終了
//				0:範囲外
//				1:正常終了
//
// 機能説明	:	指定デバイスアドレスへ値を書き込みます。
//				NUM_NUM使用
//
int WINAPI IPSSDeviceWriteAddressNum(
							void *pHandle, // 部品ハンドル
							PADDRESS_NUM paddressV, // 通信アドレス
							PNUM_NUM pnumV, //値
							WORD wNum) //ローカルデバイス番号
{
	ASSERT(pHandle != NULL);
	return PNLWriteAddressNum(((PANEL_USER_DLL*)pHandle)->getprwGlobal(), paddressV, pnumV, wNum);
}




/**
 * ADDRESS_NUMで指定した共有メモリ・内部メモリ値へPLCから読み出した値(pVal)をセットする関数です \n
 * コマンド送信する前にFINSレスポンスの空どり処理を実行したのち、FINSコマンドを送信する。
 *
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param PADDRESS_NUM paddressV \n
 *         I: 読出す通信アドレス構造体のポインタ
 * @param void *pVal \n
 *         O: モニタ値格納用バッファのポインタ
 * @param long lPoints \n
 *         I: 読出しデータ点数
 * @paramlong lOffset \n
 *         I: 通信アドレスオフセット
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return short -1:Error / 1:char 単位でデータをセット / 2:word 単位でデータをセット
 *                4:long 単位でデータをセット / 8:double 単位でデータをセット
 *
 * @see 各部品およびマクロ関数処理( READCMEMマクロと、データブロックの通信アドレス読み出しに使用 )
 *
 * @todo 1.	2005.10.07 [NSV627]$GB/GW追加
 * @todo 2.	2006.02.27 [NSV660]マルチベンダ(Siemens)対応
 * @todo 3.	2007.10.19 [NSV700E] RockWell DF1対応 DF1のMAXパケット数は40CH
 * @todo 4.	2008.02.01 [NSV800] 機種に応じた0101MAXの取得処理を関数化
 * @todo 5.	2008.02.21 [NSV800] TAGDEVICE分岐
 * @todo 6. 2009.02.16 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲ無で動作させるため、ﾘﾄﾗｲ無ﾌﾗｸﾞ追加
 */
static	short WINAPI IPSSGetMemAddressData(
						void *pHandle,			// 部品ハンドル
						PADDRESS_NUM paddressV, // 通信アドレス
						void *pVal,				// モニタ値格納用
						long lPoints,			// データ点数
						long lOffset,			// Offset address
						bool noRetry)
{
	const int	nPC		= 0;					//	PCは0固定
	const int	nCM		= 0;					//	CMは0固定
	short		nRet	= 0;
	int			nSize	= 0;

	ASSERT(pHandle);
	ASSERT(paddressV != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();

#ifdef _LINUX /* テストモードの場合は通信を行わない 2000.12.05 T.SHimizu */
	if ( pprgGlobal->gettestmode() == 1 ){
		return( 2 );
	}
#endif

	switch(paddressV->nType)
	{
		case TYPE_LOCAL:
		case TYPE_LOCALL:
		case TYPE_LOCALLL:
		break;
	default:
		return	-1;
	}

	POMRON_DEVICE localDev = (POMRON_DEVICE)&paddressV->data.localdevDev;

	nSize = GetAddressNumDataSizeForWord(paddressV->nType);

	// PTメモリの場合
	if ( 0 == localDev->wHostID ){
		ULONG	ulDev;
		ULONG	ulAddr;
		long	lIndex = 0;

		wincmn->setnNowError1( 0 );
		wincmn->setnNowError2( 0 );
		if(localDev->nDev==DEV_B ) 		  {ulDev=SMEM_OM_B;}
		else if( localDev->nDev==DEV_SB ) {ulDev=SMEM_OM_SB;}
		else if( localDev->nDev==DEV_HB ) {ulDev=SMEM_OM_HB;}
		else if( localDev->nDev==DEV_GB ) {ulDev=SMEM_OM_GB;}	// todo 1.
		else if( localDev->nDev==DEV_W )  {ulDev=SMEM_OM_W;}
		else if( localDev->nDev==DEV_SW ) {ulDev=SMEM_OM_SW;}
		else if( localDev->nDev==DEV_HW ) {ulDev=SMEM_OM_HW;}
		else if( localDev->nDev==DEV_GW ) {ulDev=SMEM_OM_GW;}	// todo 1.
		else if( localDev->nDev==DEV_TR ) {ulDev=SMEM_OM_TR;}
		if (localDev->bIndex){
			lIndex = PNLGetIndex(pprgGlobal,localDev->nIndexNo, nPC);
		} else {
			lIndex = 0;
		}
		ulAddr = (localDev->lAddress + lOffset + lIndex);
		if(localDev->nDev==DEV_B || localDev->nDev==DEV_SB ||
			localDev->nDev==DEV_HB || localDev->nDev==DEV_GB) {	// todo 1.
			char cVal;
			PSHORT psWk=(PSHORT)pVal;
			/// 2004.09.14 [NSV6.02]SBへの不正アクセス検査処理追加
			if( localDev->nDev==DEV_SB && ((ulAddr+lPoints) > SB_MEMORY_MAX_BIT) ) {
				/// アドレス範囲外なので、エラーコードをセット
				wincmn->setnNowError1(EM_MEM_ERROR);
				if ( ulAddr > SB_MEMORY_MAX_BIT) {
					wincmn->setnNowError2(IDS_FirstOffsetOutOfMemoryRange);
				} else {
					wincmn->setnNowError2(IDS_LastOffsetOutOfMemoryRange);
				}
				nRet = 0;	// 異常終了にする
			}else if( (localDev->nDev==DEV_B  &&
					    ulAddr <= EM_USERMAX_ADDR &&
					    ulAddr+lPoints > (EM_USERMAX_ADDR+1))  ||
					   (localDev->nDev==DEV_HB &&
					     ulAddr < (EM_USERMAX_ADDR_HB+1)*16 &&
					     ulAddr+lPoints > (EM_USERMAX_ADDR_HB+1)*16)  ) {
				/* $Bの場合は先頭ｱﾄﾞﾚｽが32767 以下で最終ｱﾄﾞﾚｽが32768 以上の場合はエラーとする */
				wincmn->setnNowError1(EM_MEM_ERROR);
				wincmn->setnNowError2(EM_MEM_OVER);
				nRet = 0;	// 異常終了にする
			} else {
				int	i;
				for( i=0;i<lPoints;i++) {
					nRet = VLA_EvntReadBit(ulDev, ulAddr, 1, (PCHAR)&cVal);
					if (1 != nRet){
						nRet = 0;
						break;
					}
					psWk[i] = ( cVal ) ? 1 : 0;
					ulAddr++;
				}
			}
		} else {
			lPoints *= nSize;
			/// 2004.09.14 [NSV6.02]SWへの不正アクセス検査処理追加
			if( localDev->nDev==DEV_SW && ((ulAddr+lPoints) > SW_DATA_NUM_RUN) ) {
				/// アドレス範囲外なので、エラーコードをセット
				wincmn->setnNowError1(EM_MEM_ERROR);
				if ( ulAddr > SW_DATA_NUM_RUN ) {
					wincmn->setnNowError2(IDS_FirstOffsetOutOfMemoryRange);
				} else {
					wincmn->setnNowError2(IDS_LastOffsetOutOfMemoryRange);
				}
				nRet = 0;	// 異常終了にする
			} else {
				nRet = VLA_EvntRead(ulDev, ulAddr, lPoints, (PSHORT)pVal);
				TRACE9(( "VLA_EvntRead : Ret=%d, Dev=%d, Addr=%d, Points=%d\n", nRet, ulDev, ulAddr, lPoints ));
			}
		}
		if(nRet > 0){	// read OK
			nRet = (nSize*2);
		} else {
	    	char	cAddrBuf[16];
			char*	pFormat = "";
			ulAddr = (localDev->lAddress + lOffset + lIndex);
			if(localDev->nDev==DEV_B ) 		  {pFormat = "$B%d"; }
			else if( localDev->nDev==DEV_SB ) {pFormat = "$SB%d";}
			else if( localDev->nDev==DEV_HB ) {pFormat = "$HB%d";}
			else if( localDev->nDev==DEV_GB ) {pFormat = "$GB%d";}	// todo 1.
			else if( localDev->nDev==DEV_W )  {pFormat = "$W%d"; }
			else if( localDev->nDev==DEV_SW ) {pFormat = "$SW%d";}
			else if( localDev->nDev==DEV_HW ) {pFormat = "$HW%d";}
			else if( localDev->nDev==DEV_GW ) {pFormat = "$GW%d";}	// todo 1.
			else if( localDev->nDev==DEV_TR ) {pFormat = "$TR%d";}
			sprintf(cAddrBuf, pFormat, ulAddr);
			FinsRetryConfirm( localDev->wHostID, 0x01,0x01, wincmn->getnNowError1(), wincmn->getnNowError2(), cAddrBuf, MACRO_RETRY_CONFIRM);
			nRet = -1;
		}

	// PTメモリ以外（PLC機種、ローカルデバイス）
	} else {
		// todo 4. 0101コマンドのMAXパケット数を取得
		WORD nMaxPacketNum = MAX_COMM_PACKET_NUM;	// 送信できるパケットMAXCH数（デフォルトは127点）
		BOOL bByte = FALSE;							// バイトデバイスかどうかのフラグ(Siemensのみ)

		GetMaxReadPacketNum( pHandle, paddressV, nMaxPacketNum, bByte );

		char*	pValTemp 	= ( char * )pVal;	/* char*に置き換えてｲﾝﾃﾞｯｸｽ指定できるようにする */
		long	lOrgSize 	= lPoints;			/* 要求された長さを取得する */
		long	lGetSize	= 0;
		long	lPos		= 0;

		long	lMax	 = nMaxPacketNum / nSize;
		long	lSize	 = nSize * sizeof( WCHAR );

		while( lOrgSize > 0 ){		/* 要求された長さ分読み出すまで繰り返す */
			if( lOrgSize > lMax ){
				lGetSize = lMax;
			}else{
				lGetSize = lOrgSize;
			}

			// 読み出し通信実施
			nRet = PNLReadLocalDev(pprgGlobal,nPC,nCM,paddressV,&pValTemp[lPos],lGetSize,lOffset,noRetry);

			if( nRet != 0 ){ break; }

			lOrgSize -= lGetSize;

			// todo 2. 2006.02.27 Siemens対応 ReadCMEMのバイトデバイス対応
			if( bByte ){
				lOffset  += ( lGetSize * 2 );
			}else{
				lOffset  += lGetSize;
			}

			lPos     += lGetSize * lSize;
		}

		if( nRet == 0 ){	// read OK
			nRet = ( nSize * 2 );
		}
	}

	return nRet;
}

/**
 * ADDRESS_NUMで指定した共有メモリ・内部メモリ値をpValにセットする関数です \n
 * 共有メモリ,内部メモリ,Local deviceへ値を書き込みます。
 *
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param PADDRESS_NUM paddressV \n
 *         I: 読出す通信アドレス構造体のポインタ
 * @param void *pVal \n
 *         O: モニタ値格納用バッファのポインタ
 * @param long lPoints \n
 *         I: 読出しデータ点数
 * @paramlong lOffset \n
 *         I: 通信アドレスオフセット
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return short -1:Error / 1:char 単位でデータをセット / 2:word 単位でデータをセット
 *                4:long 単位でデータをセット / 8:double 単位でデータをセット
 *
 * @see 各部品およびマクロ関数処理
 *
 * @todo 1.	2005.10.07 [NSV627]$GB/GW追加
 * @todo 2.	2008.02.21 [NSV800]TAGDEVICE分岐
 * @todo 3. 2009.02.16 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲ無で動作させるため、ﾘﾄﾗｲ無ﾌﾗｸﾞ追加
 */
static short WINAPI IPSSSetMemAddressData(
						void *pHandle,			// 部品ハンドル
						PADDRESS_NUM paddressV, // 通信アドレス
						void *pVal,				// モニタ値格納用
						long lPoints,			// データ点数
						long lOffset,			// Offset address
						bool noRetry)
{
	const int nPC = 0;					//	PCは0固定
	const int nCM = 0;					//	CMは0固定
	short nRet = 0;
	long lIndex;
	PPANEL_RUN_GLOBAL pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();

	ASSERT(paddressV != NULL);

	switch(paddressV->nType)
	{
		case TYPE_LOCAL:
		case TYPE_LOCALL:
		case TYPE_LOCALLL:
		break;
	default:
		return	-1;
	}

	POMRON_DEVICE localDev = (POMRON_DEVICE)&paddressV->data.localdevDev;

	if (0 != localDev->wHostID){
		return	PNLWriteLocalDev(pprgGlobal, nPC, nCM, paddressV, pVal, lPoints, lOffset, noRetry);
	}

	wincmn->setnNowError1( 0 );
	wincmn->setnNowError2( 0 );

	ULONG ulDev;
	ULONG ulAddr;

	switch( localDev->nDev ){
	case DEV_B :	ulDev = SMEM_OM_B;	break;
	case DEV_SB:	ulDev = SMEM_OM_SB;	break;
	case DEV_HB:	ulDev = SMEM_OM_HB;	break;
	case DEV_GB:	ulDev = SMEM_OM_GB;	break;	// todo 1.
	case DEV_W :	ulDev = SMEM_OM_W; 	break;
	case DEV_SW:	ulDev = SMEM_OM_SW;	break;
	case DEV_HW:	ulDev = SMEM_OM_HW;	break;
	case DEV_GW:	ulDev = SMEM_OM_GW;	break;	// todo 1.
	case DEV_TR:	ulDev = SMEM_OM_TR;	break;
	default: 		return -1;
	}

	if (localDev->bIndex){
		lIndex = PNLGetIndex(pprgGlobal,localDev->nIndexNo, nPC);
	} else {
		lIndex = 0;
	}

	ulAddr = (localDev->lAddress + lOffset + lIndex);
	if(localDev->nDev==DEV_B
	|| localDev->nDev==DEV_SB
	|| localDev->nDev==DEV_HB
	|| localDev->nDev==DEV_GB	// todo 1.
	) {
		char cVal;
		PSHORT psWk=(PSHORT)pVal;

		/// 2004.09.14 [NSV6.02]SBへの不正アクセス検査処理追加
		if( localDev->nDev==DEV_SB && ((ulAddr+lPoints) > SB_MEMORY_MAX_BIT) ) {
			/// アドレス範囲外なので、エラーコードをセット
			wincmn->setnNowError1(EM_MEM_ERROR);
			if ( ulAddr > SB_MEMORY_MAX_BIT) {
				wincmn->setnNowError2(IDS_FirstOffsetOutOfMemoryRange);
			} else {
				wincmn->setnNowError2(IDS_LastOffsetOutOfMemoryRange);
			}
			nRet = 0;	// 異常終了にする
		}else if( (localDev->nDev==DEV_B  && ulAddr <= EM_USERMAX_ADDR          && ulAddr+lPoints > (EM_USERMAX_ADDR   +1)   )
			||	  (localDev->nDev==DEV_HB && ulAddr < (EM_USERMAX_ADDR_HB+1)*16 && ulAddr+lPoints > (EM_USERMAX_ADDR_HB+1)*16)
		) {
			wincmn->setnNowError1(EM_MEM_ERROR);
			wincmn->setnNowError2(EM_MEM_OVER);
			nRet = 0;	// 異常終了にする
		} else {
			/// todo . 2005.01.25:APT04-157不具合(ulAddrをulPtAddrで計算するように変更)
			int	i;
			ULONG ulPtAddr=ulAddr;
			for( i=0;i<lPoints;i++) {
				cVal = ( psWk[i] ) ? 1 : 0;
				nRet = VLA_EvntWriteBit(ulDev, ulPtAddr, 1, (PCHAR)&cVal);
				TRACE19(("IPSSSetMemAddressData-> %d = VLA_EvntWriteBit(%ld,%ld,1,%d)\n",nRet,ulDev,ulPtAddr,cVal));
				if (1 != nRet){
					nRet = 0;
					break;
				}
				ulPtAddr++;
			}
		}
	} else {
		int nSize = GetAddressNumDataSizeForWord(paddressV->nType);
		/// todo . 2005.01.25:APT04-157不具合(lPointをlSizeで計算するように変更)
		long lSize=lPoints*nSize;
		/// 2004.09.14 [NSV6.02]SWへの不正アクセス検査処理追加
		if( localDev->nDev==DEV_SW && ((ulAddr+lSize) > SW_DATA_NUM_RUN) ) {
			/// アドレス範囲外なので、エラーコードをセット
			wincmn->setnNowError1(EM_MEM_ERROR);
			if ( ulAddr > SW_DATA_NUM_RUN ) {
				wincmn->setnNowError2(IDS_FirstOffsetOutOfMemoryRange);
			} else {
				wincmn->setnNowError2(IDS_LastOffsetOutOfMemoryRange);
			}
			nRet = 0;	// 異常終了にする
		} else {
			nRet = VLA_EvntWrite(ulDev, ulAddr, lSize, (PSHORT)pVal);
			TRACE19(("IPSSSetMemAddressData-> %d = VLA_EvntWrite(%ld,%ld,%ld,%d)\n",nRet,ulDev,ulAddr,lSize,*(PSHORT)pVal));
			if (lSize * sizeof(WORD) != nRet){
				nRet = 0;
			}
		}
	}

	if( nRet > 0 ) {
		/// ﾒﾓﾘﾘﾝｸが接続されている場合、ﾕﾆｯﾄに通知する
		if( pprgGlobal->getwPCState(nPC) && localDev->nDev!=DEV_SB  && localDev->nDev!=DEV_SW) {
			nRet = PNLWriteLocalDev(pprgGlobal,nPC,nCM,paddressV,pVal,lPoints,lOffset, noRetry);
		}
		nRet = 0;
	} else {
		// エラー表示
		char	cAddrBuf[16];
		char*	pFormat = "";
		if(localDev->nDev==DEV_B ) 		  {pFormat = "$B%d"; }
		else if( localDev->nDev==DEV_SB ) {pFormat = "$SB%d";}
		else if( localDev->nDev==DEV_HB ) {pFormat = "$HB%d";}
		else if( localDev->nDev==DEV_GB ) {pFormat = "$GB%d";}	// todo 1.
		else if( localDev->nDev==DEV_W )  {pFormat = "$W%d"; }
		else if( localDev->nDev==DEV_SW ) {pFormat = "$SW%d";}
		else if( localDev->nDev==DEV_HW ) {pFormat = "$HW%d";}
		else if( localDev->nDev==DEV_GW ) {pFormat = "$GW%d";}	// todo 1.
		else if( localDev->nDev==DEV_TR ) {pFormat = "$TR%d";}
		sprintf(cAddrBuf, pFormat, ulAddr);
		FinsRetryConfirm( localDev->wHostID, 0x01,0x02, wincmn->getnNowError1(),wincmn->getnNowError2(), cAddrBuf,MACRO_RETRY_CONFIRM);
		nRet = -1;
	}

	return(nRet);
}



/*
 * ADDRESS_NUMで指定した共有メモリへPLCから読み出した値(pVal)をセットする関数です \n
 * タグ変数の読出を扱います
 *
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param PADDRESS_NUM paddressV \n
 *         I: 読出す通信アドレス構造体のポインタ
 * @param void *pVal \n
 *         O: モニタ値格納用バッファのポインタ
 * @param long lPoints \n
 *         I: 読出しデータ点数
 * @paramlong lOffset \n
 *         I: 通信アドレスオフセット
 * @param int  nDataType\n
 *         I: データ型：マクロの場合にCHECK_MACROSIZEが指定され、それ以外はそれ以外の値が格納される\n
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return short -1:Error
 *         ×     1:char単位でデータをセット	←	2倍して返しているので奇数は返さない
 *                2:word単位でデータをセット
 *                4:long単位でデータをセット
 *                8:double単位でデータをセット
 *
 * @see 各部品およびマクロ関数処理( READCMEMマクロと、データブロックの通信アドレス読み出しに使用 )
 * @todo 1. 2012/11/16 [APT12-021] 読み出す要素数（lSize）を実際の格納形式に合わせて変換後に求めるように修正
*/
static	short WINAPI IPSSGetMemTagData(
	void *			pHandle			// 部品ハンドル
,	PADDRESS_NUM	paddressV		// 通信アドレス
,	void *			pVal			// モニタ値格納用
,	long 			lPoints			// データ点数
,	long 			lOffset			// 通信オフセットアドレス
,	int				nDataType		// データ型(READCMEMマクロ or not)
,	bool 			noRetry			// リトライ無しフラグ
){
	ASSERT(paddressV != NULL);

	short	nRet		= 0;
	int 	nPC			= 0;	//	PCは0固定
	int 	nCM			= 0;	//	CMは0固定
	long	lGetSize;
	long	lPos		= 0;
	long	lSize		= 0;		// todo.1 ここでデータサイズを取ると間違った値が取れてしまうので、ここでは初期値0をセットしておき、データタイプがセットされた後にデータサイズを取るように修正した。
	long	lMax		= 0;
	long	lOrgSize	= lPoints;	/* 要求された長さを取得する */
	PPANEL_RUN_GLOBAL pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();

	TAG_DEBUG_PRINT("IPSSGetMemData Tag\n");
	short nRef = IPSSCheckDataType( pHandle, paddressV, lPoints, lOffset, nDataType );
	if( nRef == FALSE ){
		IPSSConfirmDataTypeError( paddressV );
		return -1;
	}

	// todo.1 IPSSCheckDataType()でpaddressV->nTypeをnDataTypeにより変換するため、
	// lSizeとlMaxへの値セットは、ここで行うようにする。
	lSize	= GetAddressNumDataSize(paddressV->nType);	// todo.1
	lMax	= (MAX_COMM_PACKET_NUM * 2) / lSize;		// todo.1

	//タグ変数として読み出す個数を計算する。
	if( nDataType == CHECK_MACROSIZE ){//マクロ用
		//lPointsは、WORD単位のため、Byte単位に変換する。
		//SINT/USINT型の場合、WORD単位になる
		lPoints *= sizeof(WORD);
		lPoints /= GetAddressNumDataSize( paddressV->nType );
	}

	lOrgSize = lPoints;

	DWORD	dwArrayElementNum=0;								// タグ配列の要素数を入れるためのバッファ
	int		nTagDataType=0;										// タグのデータ型を入れるためのバッファ

	// タグの情報を取得
	IPSSGetTagType(pHandle,paddressV,nTagDataType,dwArrayElementNum);

	bool	bSINT_array_Macro = IsByteType(nTagDataType)				// SINT/USINT/BYTE型、STRING型は除く
								&& (dwArrayElementNum > 0)				// 配列型
								&& (nDataType == CHECK_MACROSIZE);		// READCMEMマクロ

	if ( bSINT_array_Macro ){
		// SINT/USINT配列で、READCMEMマクロ読出の場合
		TAG_DEBUG_PRINT("IPSSGetMemTagData#SINT array\n" );

		lOrgSize *= 2;

		// ２要素ずつの読出に対し、配列終端で１要素のみとなる場合の補正
		WORD	wListNo = PNLgetTagArrayIndex( paddressV );
		WORD	wArraySz = PNLgetTagArraySize( paddressV );
		if ( (wListNo + lOrgSize) > wArraySz ){
			// 配列[(wListNo + lPoints) - 1] までのアクセスに対し、配列は[wArraySz-1]までしか存在しない
			// 終端ワードの前半バイト分の配列番号((wListNo + lPoints) - 2)が(wArraySz-1])に一致する場合
			// つまり、((wListNo + lPoints) - 1) == wArraySz の時に成立する
			TAG_DEBUG_PRINT("IPSSGetMemTagData#SINT array#reduce last 1byte\n" );
			lOrgSize--;
		}

		// lMaxが奇数だとエンディアン変換時に面倒なので、切り下げて偶数にする
		lMax -= (lMax & 1);

		char	pSINTwork[MAX_COMM_PACKET_NUM*2+4];

		while( lOrgSize > 0 ){		/* 要求された長さ分読み出すまで繰り返す */
			lGetSize = ( lOrgSize > lMax ) ? lMax : lOrgSize;

			TRACE8(("lOrgSize, lMax, lGetSize=[%d,%d,%d]\n", lOrgSize, lMax, lGetSize ));
			TRACE8(("lOffset, lPos=[%d,%d]\n", lOffset, lPos ));

			// 読み出し通信実施
			nRet = PNLReadTagDevice(pprgGlobal, nPC, nCM, paddressV, pSINTwork, lGetSize, lOffset, noRetry);
			if( nRet != 0 ){
				break;
			}

			// SINT/USINT配列の場合、各BYTEデータがWORD単位に格納されてくるので、2BYTE分を1WORD単位にまとめる
			// また、エンディアンの違いがあるのでL/Hを入れ替える
			char*	pValTemp = (( char * )pVal) + lPos;
			int	i;
			for ( i = 0; i < lGetSize; i += 2 ){
				pValTemp[i    ] = pSINTwork[i*2 + 3];
				pValTemp[i + 1] = pSINTwork[i*2 + 1];
			}

			lPos     += lGetSize;

			lOrgSize -= lGetSize;
			lOffset  += lGetSize;
		}
	}else{
		while( lOrgSize > 0 ){		/* 要求された長さ分読み出すまで繰り返す */
			lGetSize = ( lOrgSize > lMax ) ? lMax : lOrgSize;

			TRACE8(("lOrgSize, lMax, lGetSize=[%d,%d,%d]\n", lOrgSize, lMax, lGetSize ));
			TRACE8(("lOffset, lPos=[%d,%d]\n", lOffset, lPos ));

			char*	pValTemp = (( char * )pVal) + lPos;

			// 読み出し通信実施
			nRet = PNLReadTagDevice(pprgGlobal, nPC, nCM, paddressV, pValTemp, lGetSize, lOffset, noRetry);
			if( nRet != 0 ){
				break;
			}

			lPos     += (lGetSize * lSize);

			lOrgSize -= lGetSize;
			lOffset  += lGetSize;
		}
	}

	if( nRet == 0 ){
		// read OK
		nRet = lSize;
	}

	return nRet;
}

/**
 * ADDRESS_NUMで指定した共有メモリ・内部メモリ値をpValにセットする関数です \n
 * 共有メモリ,内部メモリ,Local deviceへ値を書き込みます。
 *
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param PADDRESS_NUM paddressV \n
 *         I: 書込先通信アドレス構造体のポインタ
 * @param void *pVal \n
 *         O: 書込値格納用バッファのポインタ
 * @param long lPoints \n
 *         I: 書込データ点数
 * @param long lOffset \n
 *         I: 通信アドレスオフセット
 * @param int  nDataType\n
 *         I: データ型：マクロの場合にCHECK_MACROSIZEが指定され、それ以外はそれ以外の値が格納される\n
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return short -1:Error / 1:char 単位でデータをセット / 2:word 単位でデータをセット
 *                4:long 単位でデータをセット / 8:double 単位でデータをセット
 *
 * @see 各部品およびマクロ関数処理
 */
static	inline	short WINAPI IPSSSetMemTagData(
	void *			pHandle,			// 部品ハンドル
	PADDRESS_NUM	paddressV,			// 通信アドレス
	void *			pVal,				// モニタ値格納用
	long			lPoints,			// データ点数
	long			lOffset,			// Offset address
	int				nDataType,			// データ型：マクロ/非マクロ切り分け用
	bool			noRetry)			// リトライ要否フラグ
{
	ASSERT(pHandle);
	ASSERT(paddressV != NULL);
	ASSERT(pVal);

	TAG_DEBUG_PRINT("IPSSSetMemTagData#sz=%d\n", lPoints);
	short nRef = IPSSCheckDataType( pHandle, paddressV, lPoints, lOffset, nDataType );
	if( nRef == FALSE ){
		IPSSConfirmDataTypeError( paddressV );
		return -1;
	}

	TAG_DEBUG_PRINT("IPSSSetMemTagData#localdevDev[%X]\n", *(unsigned long*)&paddressV->data.localdevDev );

	const int nPC		= 0;//	PCは0固定
	const int nCM		= 0;//	CMは0固定
	short nRet	= 0;
	WORD*	pWrd = NULL;

	DWORD	dwArrayElementNum=0;								// タグ配列の要素数を入れるためのバッファ
	int		nTagDataType=0;										// タグのデータ型を入れるためのバッファ

	// タグの情報を取得
	IPSSGetTagType(pHandle,paddressV,nTagDataType,dwArrayElementNum);

	bool	bSINT_array_Macro = IsByteType(nTagDataType)				// SINT/USINT/BYTE型、STRING型は除く
								&& (dwArrayElementNum > 0)				// 配列型
								&& (nDataType == CHECK_MACROSIZE);		// WRITECMEMマクロ

	if ( bSINT_array_Macro ){
		// SINT/USINT配列で、WRITECMEMマクロ書込の場合

		// $W/$HWの内容をSINT/USINT配列型に展開すると
		//		PT_WORDMEM[n+0] == USINT[m+1]*256 + USINT[m+0]
		//		PT_WORDMEM[n+1] == USINT[m+3]*256 + USINT[m+2]
		// という並びになり、下位関数にはSINT/USINT1要素1ワードで指定しなければならない。
		// ((WORD*)pVal)[]1要素内のBYTE順序入れ替えと、BYTE→WORD変換を行う
		// BYTE→WORD変換でワーク領域が必要になるので確保する
		TAG_DEBUG_PRINT("IPSSSetMemTagData#SINT array\n" );

		lPoints *= 2;

		// 1BYTEデータをWORD単位に1個ずつ格納する
		pWrd = (WORD*)malloc( sizeof(WORD) * (lPoints + 2) );
		if ( NULL == pWrd ){
			TAG_DEBUG_PRINT("IPSSSetMemTagData#SINT array#malloc miss\n" );
			return	-1;
		}

		// pVal[0]には$W/$HWのデータ内容が入っているので、Hi:SINT[1]、Lo:SINT[0]の様にWORD内のエンディアンを反転
		BYTE*	pByt = (BYTE*)pVal;
		for ( int i = 0; i < lPoints; i+= 2 ){
			pWrd[i  ] = pByt[i+1];
			pWrd[i+1] = pByt[i  ];
		}

		// ２要素ずつの読出に対し、配列終端で１要素のみとなる場合の補正
		WORD	wListNo = PNLgetTagArrayIndex( paddressV );
		WORD	wArraySz = PNLgetTagArraySize( paddressV );
		if ( (wListNo + lPoints) > wArraySz ){
			// 配列[(wListNo + lPoints) - 1] までのアクセスに対し、配列は[wArraySz-1]までしか存在しない
			// 終端ワードの前半バイト分の配列番号((wListNo + lPoints) - 2)が(wArraySz-1])に一致する場合
			// つまり、((wListNo + lPoints) - 1) == wArraySz の時に成立する
			TAG_DEBUG_PRINT("IPSSSetMemTagData#SINT array#reduce last 1byte\n" );
			lPoints--;
		}
	}else if ( nDataType == CHECK_MACROSIZE ){
		//WRITECMEMマクロの場合はワード数
		lPoints = lPoints * 2 / GetAddressNumDataSize( paddressV->nType );
		pWrd = (WORD*)pVal;
	}else{
		pWrd = (WORD*)pVal;
	}

	// タグ変数書込（１要素ずつ）
	PPANEL_RUN_GLOBAL pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();
	nRet = PNLWriteTagDevice(pprgGlobal, nPC, nCM, paddressV, (void*)pWrd, lPoints, lOffset, noRetry);

	if ( bSINT_array_Macro ){
		free( pWrd );
	}

	return	nRet;
}



/**
 * ADDRESS_NUMで指定した共有メモリ・内部メモリ値へPLCから読み出した値(pVal)をセットする関数です \n
 * コマンド送信する前にFINSレスポンスの空どり処理を実行したのち、FINSコマンドを送信する。
 *
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param PADDRESS_NUM paddressV \n
 *         I: 読出す通信アドレス構造体のポインタ
 * @param void *pVal \n
 *         O: モニタ値格納用バッファのポインタ
 * @param long lPoints \n
 *         I: 読出しデータ点数
 * @param long lOffset \n
 *         I: 通信アドレスオフセット
 * @param long nDataType \n
 *         I: データ型
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return short -1:Error / 1:char 単位でデータをセット / 2:word 単位でデータをセット
 *                4:long 単位でデータをセット / 8:double 単位でデータをセット
 *
 * @see 各部品およびマクロ関数処理( READCMEMマクロと、データブロックの通信アドレス読み出しに使用 )
 * @todo 1. 2009.02.16 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲ無で動作させるため、ﾘﾄﾗｲ無ﾌﾗｸﾞ追加
 *
 */
short WINAPI IPSSGetMemData(
						void *pHandle,			// 部品ハンドル
						PADDRESS_NUM paddressV, // 通信アドレス
						void *pVal,				// モニタ値格納用
						long lPoints,			// データ点数
						long lOffset,			// Offset address
						int nDataType,
						bool noRetry)
{
	if( IsTagDevice( paddressV->nType ) ){
		return IPSSGetMemTagData( pHandle, paddressV, pVal, lPoints, lOffset, nDataType, noRetry );
	}else{
		return IPSSGetMemAddressData( pHandle, paddressV, pVal, lPoints, lOffset, noRetry );
	}
}

/**
 * ADDRESS_NUMで指定した共有メモリ・内部メモリ値をpValにセットする関数です \n
 * 共有メモリ,内部メモリ,Local deviceへ値を書き込みます。
 *
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param PADDRESS_NUM paddressV \n
 *         I: 読出す通信アドレス構造体のポインタ
 * @param void *pVal \n
 *         O: モニタ値格納用バッファのポインタ
 * @param long lPoints \n
 *         I: 読出しデータ点数
 * @paramlong lOffset \n
 *         I: 通信アドレスオフセット
 * @param bool noRetry \n
 *         I: リトライ無フラグ（0:リトライする／1:リトライしない）
 *
 * @return short -1:Error / 1:char 単位でデータをセット / 2:word 単位でデータをセット
 *                4:long 単位でデータをセット / 8:double 単位でデータをセット
 *
 * @see 各部品およびマクロ関数処理
 * @todo 1. 2009.02.16 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲ無で動作させるため、ﾘﾄﾗｲ無ﾌﾗｸﾞ追加
 */
short WINAPI IPSSSetMemData(
						void *pHandle,			// 部品ハンドル
						PADDRESS_NUM paddressV, // 通信アドレス
						void *pVal,				// モニタ値格納用
						long lPoints,			// データ点数
						long lOffset,			// Offset address
						int nDataType,
						bool noRetry)
{
#ifdef _LINUX
	/* テストモードの場合は通信を行わない 2000.12.05 T.SHimizu */
	PPANEL_RUN_GLOBAL pprgGlobal = ((PPANEL_USER_DLL)pHandle)->getprgGlobal();
	if ( pprgGlobal->gettestmode() == 1 ){
		return( 0 );
	}
	/* DB5620:0CH書き込みを行うと書き込み処理から戻らない件対策 */
	if( lPoints <= 0 ){
		return( 0 );
	}
#endif

	if( IsTagDevice( paddressV->nType ) ){
		return IPSSSetMemTagData( pHandle, paddressV, pVal, lPoints, lOffset, nDataType, noRetry );
	}else{
		return IPSSSetMemAddressData(pHandle,paddressV,pVal,lPoints,lOffset, noRetry);
	}
}
