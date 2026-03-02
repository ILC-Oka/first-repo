// ============================================================================
// @(h) Evntcom.cpp 	2004.01.26 S.Nakata

//	
// @(s) データログタスク専用イベントメモリーアクセスAPI関数群
//	

// 修正履歴: 2004/01/26 新規
#include "TrendCommonInclude.h"
#include "EvtMem.h"
/*
#include "nsbs.h"
#include <process.h>
#include <events.h>
#include <dexec.h>
**************************************************************************
 	FinsGatewayインクルード
**************************************************************************
#define BOOL C_BOOL
#define BOOLEAN C_BOOLEAN
#include "FinsGW.h"
#include "EvtMem.h"
#include "FgwError.h"
#include <EmErrorId.h>
*/
#undef BOOLEAN
#undef BOOL
#undef MAX_PATH


/****************************************************************************/
/* 	MAUI関連インクルード													*/
/****************************************************************************/
/*
#include <errno.h>
#include "MAUI/MAUI.H"
#include <stdlib.h>
#include <stdio.h>
#include <memory.h>
#include <string.h>
*/

/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/
/// FINSマクロコマンド用データ構造体定義
/// FinsStrToStruct関数でFINSコマンド文字列から以下の構造体にセットされる。
/// 構造体は、SendFinsCommand、ReadFinsCmmmand関数でFINSｺﾏﾝﾄﾞ送受信時のパラメータ
/// として使用する。
#define MAX_FGW_DATASIZE		1024	/* FINSコマンド最大要求バイト数 */
typedef struct _FINS_STRUCT{
	short			sN;				///< 送信先ネットワークアドレス	定数：0～127
	short			sn;				///< 送信先ノードアドレス	定数：0～255
	short			su;				///< 送信先号機アドレス	定数：0～254
	BYTE			cS[MAX_FGW_DATASIZE];	///< 送信するＦＩＮＳコマンド1024バイト
	short			sS_leng;		///< 送信するＦＩＮＳコマンド長
	short			sSource;		///< コマンド送信を行うＮＳの通信ポート（送信元）(1,2,3)
	short			sRes_offset;	///< レスポンス格納開始位置オフセット
	short			sRes_Leng;		///< レスポンス格納バイト数
	char			cRes_adr[16];	///< レスポンス格納先頭アドレス	内部メモリ：$W0～$W65535
	bool 			bICF;			///< レスポンス要／不要ビット	定数：[0：要/１：不要]
}FINS_STRUCT,*PFINS_STRUCT;

/****************************************************************************/
/*	ローカル変数定義														*/
/****************************************************************************/


/**
 * イベントメモリーとの接続を行う関数です。\n
 * 
 * @param LPSTR	lpszMemName \n
 *         I: PTﾒﾓﾘ名称("$TR","$L")
 * @return HANDLE  Em_openMemoryの戻り（=NULL:OPEN失敗/≠NULL：OPEN成功）
 * @see 
 * @note 
*/
HANDLE PTMemOpen(LPSTR	lpszMemName)
{
	/*****	EventMemoryのバージョンを指定する	*****/
	Em_requestVersion( EM_CURRENT_MAJOR_VERSION, EM_CURRENT_MINOR_VERSION );

	/*****	EventMemoryをオープンする	*****/
	return( Em_openMemory( lpszMemName, NULL ) );
}
/**
 * イベントメモリーとの接続解除を行う関数です。\n
 * 
 * @param HANDLE  *hMem \n
 *         I: 接続解除するハンドル（VLA_EvntOpen関数で返したハンドルを指定）
 * @return none
 * @see 
 * @note 
*/
void WINAPI PTMemClose( HANDLE hMem )
{
	/* EventMemoryクローズ */
	Em_closeMemory( hMem );
}

/////////////////////////////////////////////////////////////////////////////
/**
* VLA_EvntReadの説明\n
* イベントメモに設定されている値を指定されたアドレスから読み出す処理\n
*
* @param	HANDLE  hMem		I:イベントメモリハンドル
* @param	DWORD	ulTop		I:先頭アドレス位置
* @param	DWORD	ulNum		I:読み出しＣＨ数
* @param	short*	psValue		O:読み出し結果を保存する領域のポインタ
*
* @return	SHORT	-1 : 読出し異常（エラーメッセージ表示有り）\n
*				 	 0 : 読出し異常（エラーメッセージ表示無し）\n
*					他 : 正常終了（読出しバイト数）
 * @see 
 * @note 
*/
short PTMemRead(HANDLE  hMem, DWORD ulTop, DWORD ulNum,short *psValue)
{
	bool		bret = 0;
	EM_ADDRESS	addr;
	DWORD 		byteSize;

	/* アクセスデータのバイト数を求める */
	addr.byTypeOfFactor 	= EM_WORD_TYPE;
	addr.byLocateOnWord 	= 0;
	addr.dwNumberOfFactors 	= ulNum;			/* 既に÷２(sizeof(WORD)分)されている */;
	addr.dwWordOffset		= ulTop;

	bret = Em_getBytesBuffer(&addr, &byteSize);
	if ( !bret ) {
		return(-1);
	}

	bret = Em_readMemory( hMem, &addr, psValue, byteSize );
	if(!bret){
		return(-1);
	}

    return(byteSize);
}


/////////////////////////////////////////////////////////////////////////////
/**
 * VLA_EvntWriteの説明\n
 * ＰＴメモリへのワード単位一括書込みを行う関数です。\n
 *
 * @param	HANDLE  hMem		I:イベントメモリハンドル
 * @param DWORD ulTop \n
 * 			I: 先頭アドレス（０～65535） \n
 * @param DWORD ulNum \n
 * 			I: 要素数（０～65535） \n
 * @param short* psSend \n
 * 			I: 書込みデータバッファのポインタ \n
 *
 * @return	SHORT	-1 : 書込み異常（エラーメッセージ表示有り）\n
 *				 	 0 : 書込み異常（エラーメッセージ表示無し）\n
 *					他 : 正常終了（読出しバイト数）
 * @see 
 * @note 
*/
short WINAPI PTMemWrite(HANDLE  hMem,DWORD ulTop, DWORD ulNum,short *psSend)
{
	ASSERT(psSend!=NULL);
	
	bool		bret = 0;
	EM_ADDRESS	addr;
	DWORD 		size;

	/* アクセスデータのバイト数を求める */
	addr.byTypeOfFactor 	= EM_WORD_TYPE;
	addr.byLocateOnWord 	= 0;
	addr.dwNumberOfFactors 	= ulNum;			/* 既に÷２(sizeof(WORD)分)されている */;
	addr.dwWordOffset		= ulTop;

	bret = Em_getBytesBuffer(&addr, &size);
	if ( !bret ) {
		return(-1);
	}
	bret = Em_writeMemory( hMem, &addr, psSend, size );
	if(!bret){
		return(-1);
	}

    return(size);
}

// ==========================================================================
/**
* VLA_EvntLInfo($L内の各情報の先頭とｻｲｽﾞを保存・取得) \n
*   ｱﾗｰﾑ/ｲﾍﾞﾝﾄ・操作・ﾏｸﾛｴﾗｰ・ﾃﾞｰﾀﾛｸﾞの各情報の$L保存時の先頭ｱﾄﾞﾚｽと\n
*   保存ｻｲｽﾞを保持、取得する
*   NSV5:ﾃﾞﾊﾞｲｽﾓﾆﾀの設定情報を保存・取得情報として追加する\n
* 
* @param	ULONG		ulType		I  :データ種別\n
*									(0:ｱﾗｰﾑ、1:操作、2:ﾏｸﾛｴﾗｰ、3:ﾃﾞｰﾀﾛｸﾞ、4:ﾃﾞﾊﾞｲｽﾓﾆﾀ、5:ﾋﾞﾃﾞｵ情報)
* @param	ULONG		*ulTop		I/O:先頭アドレス（保存時はﾊﾞｲﾄ単位）
* @param	ULONG		*ulMax		I/O:データサイズ（保存時はﾊﾞｲﾄ単位）
* @param	ULONG		ulMode		I  :処理モード（0:情報取得、1:情報保存）
*
* @return	short	0 - データ種別が無効\n
*					1 - 保存・取得成功\n
* @todo 1. 2004.02.04 NSV6:ﾋﾞﾃﾞｵ情報追加/固定領域は常に確保しておくように修正
* @note 本体ﾗﾝは、EvntCom.lにVLA_EvntLInfo関数として同じ関数を用意する
*/
#define ERR_LOG_START		0								// ﾏｸﾛｴﾗｰ履歴$L先頭ｱﾄﾞﾚｽ
#define ERR_LOG_MAX			(1232/2)						// ﾏｸﾛｴﾗｰ履歴最大CH数
#define DEVICE_LOG_START	(ERR_LOG_START+ERR_LOG_MAX)		// ﾃﾞﾊﾞｲｽﾓﾆﾀ$L先頭ｱﾄﾞﾚｽ
#define DEVICE_LOG_MAX		(2500/2)						// ﾃﾞﾊﾞｲｽﾓﾆﾀ最大CH数
#define VIDEO_LOG_START		(DEVICE_LOG_START+DEVICE_LOG_MAX)	// ﾋﾞﾃﾞｵ$L先頭ｱﾄﾞﾚｽ
#define VIDEO_LOG_MAX		(48/2)							// ﾋﾞﾃﾞｵ最大CH数
#define DISP_LOG_START		(VIDEO_LOG_START+VIDEO_LOG_MAX)	// 操作履歴$L先頭ｱﾄﾞﾚｽ
#define DISP_LOG_MAX		(12320/2)						// 操作履歴最大CH数
#define ALARM_LOG_START		(DISP_LOG_START+DISP_LOG_MAX)		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ履歴$L先頭ｱﾄﾞﾚｽ
#define ALARM_LOG_MAX		(147520/2)						// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ履歴最大CH数
WORD WINAPI PTMemLInfo(DWORD ulType, DWORD *ulTop, DWORD *ulMax, DWORD ulMode)
{
	/* NSV5:ﾃﾞﾊﾞｲｽﾓﾆﾀ設定情報保持領域を追加 */
	/// 各履歴情報保持用領域
	///                        0:ｴﾗｰﾛｸﾞ,1:ﾃﾞﾊﾞｲｽﾓﾆﾀ,2:ﾋﾞﾃﾞｵ,3:操作履歴,4:ｱﾗｰﾑ,5:ﾃﾞｰﾀﾛｸﾞ
	static DWORD ulSaveTop[6]={ERR_LOG_START,DEVICE_LOG_START,VIDEO_LOG_START,DISP_LOG_START,ALARM_LOG_START,0};
	static DWORD ulSaveMax[6]={ERR_LOG_MAX  ,DEVICE_LOG_MAX  ,VIDEO_LOG_MAX  ,DISP_LOG_MAX,  ALARM_LOG_MAX,  0};
	DWORD dws,dwm;

	if((ulTop==NULL) || (ulMax==NULL) ){ return(0); }
	if(ulType>5){ return(0); }
	/*
		0.エラーログ				:      0 -   1,232byte  (A8000000)
		1.デバイスモニタ設定情報	:  1,232 -   2,500byte  (A80004D0)
		2.ビデオ情報				:  3,732 -      48byte  (A8000E94)
		3.画面／操作ログ			:  3,780 -  12,320byte  (A8000EC4)
		4.アラーム／イベント履歴	: 16,100 - 147,520byte  (A8003EE4)
		5.データログ				:163,620 - 305,026byte  (A8027F24)
	*/
	/// ulType = 0:ｱﾗｰﾑ、1:操作、2:ﾏｸﾛｴﾗｰ、3:ﾃﾞｰﾀﾛｸﾞ、4:ﾃﾞﾊﾞｲｽﾓﾆﾀ、5:ﾋﾞﾃﾞｵ情報
	if (ulMode == 0) {
		/* 情報取得 */
		switch( ulType ) {
		case 0:								// アラーム情報
			*ulTop = ulSaveTop[4];
			*ulMax = ulSaveMax[4];
			break;
		case 1:								// 操作履歴情報
			*ulTop = ulSaveTop[3];
			*ulMax = ulSaveMax[3];
			break;
		case 2:								// マクロエラーログ情報
			*ulTop = ulSaveTop[0];
			*ulMax = ulSaveMax[0];
			break;
		case 3:								// データログ情報
			*ulTop = ulSaveTop[5];
			*ulMax = ulSaveMax[5];
			break;
		case 4:								// デバイスライブラリ情報
			*ulTop = ulSaveTop[1];
			*ulMax = ulSaveMax[1];
			break;
		case 5:								// ビデオ情報
			*ulTop = ulSaveTop[2];
			*ulMax = ulSaveMax[2];
			break;
		}
	} else {
		/* ｱﾗｰﾑとﾃﾞｰﾀﾛｸﾞのみ情報保管する */
		switch( ulType ) {
		case 3:
			if( ulSaveTop[5]==0) {			// ﾃﾞｰﾀﾛｸﾞ登録なし
				PTMemLInfo(0, &dws, &dwm, 0);// ｱﾗｰﾑ情報取得
				ulSaveTop[5] = (dws+dwm);		// ｱﾗｰﾑの後ろに付く
				ulSaveMax[5] = *ulMax/2;
			}
			break;
		default:
			break;
		}
	}

	return(1);
}

#if 0
////////////////////////////////////////////////////////////////////////////
/// 通信関連ダミー関数(Finsマクロは、使用しない)
short FinsRetryConfirm( short 	sStn,			/* 局番						*/
						BYTE	ucCmd1,			/* FINSｺﾏﾝﾄﾞ1				*/
						BYTE	ucCmd2,			/* FINSｺﾏﾝﾄﾞ1				*/
						short	nErr1,			/* ﾒｲﾝﾚｽﾎﾟﾝｽ				*/
						short	nErr2,			/* ｻﾌﾞﾚｽﾎﾟﾝｽ				*/
						char	*pcAddr,			/* ｴﾗｰｱﾄﾞﾚｽ					*/
						short	nMode)			/* ﾀﾞｲｱﾛｸﾞ表示ﾓｰﾄﾞ			*/
{
	return(0);
}
void unexpected( char *str, long l ) 
{
}
#endif

long FinsStrToStruct( char *pString, PFINS_STRUCT pStruct )
{
	return (0);
}

DWORD ReadFinsCmmmand(void *pHandle, DWORD ulRNum, char *szBuf, int *sBatchRetry)
{
	return (0);
}

DWORD SendFinsCommand( DWORD ulRNum, char *szBuf, int *sBatchRetry)
{
	return (0);
}

