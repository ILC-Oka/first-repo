// @(h) DevLibEvent.cpp

// @(s) 
//		NSシリーズのデバイスライブラリ部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		のデバイスライブラリ部品に関するイベント関数群を集めたものである。
//

// 作成     2002.09.09 (RUNﾊﾞｰｼﾞｮﾝ V3.0 S.Nakata)

// 修正履歴
// 2002.09.09 S.Nakata	新規作成

#include "partscommoninclude.h"
#include "StructDevParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
 * ランからのイベント要求処理を行う関数です。 \n
 * ランから送られた各種イベント要求の処理を行う。\n
 * デバイスライブラリ部品は、イベント処理を行わないため処理なしとする。 \n
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 * @param int wParam \n
 *         I: メッセージ番号（要求コマンド） \n
 * @param void* lParam \n
 *         I: メッセージのパラメータ格納エリアのポインタ（ファイルハンドル等） \n
 * @param void* pResult \n
 *         I: 結果格納エリアのポインタ（要求コマンド毎に決まる） \n
 *
 * @return BOOL  TRUE:未処理
 *
 * @see PNLStringEnter(),PNLChangePageEvent(),IPSSSendData2Parts(),PNLEvent()
 *
 */
#ifdef _LINUX
BOOL DEV_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	long *lRet = (long *)pResult;

	ASSERT(pResult != NULL);

	*lRet = 0;		// イベントは受け付けないことを返す。従って自分の下に部品があればそちらにイベントは渡される

	return( TRUE );
}

