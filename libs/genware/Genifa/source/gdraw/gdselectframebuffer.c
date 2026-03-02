#include "genifa.h"
#include "gprivate.h"

#if		(_USE_OUTPUT_SELECT_ != 0)
/*
 *	<summary>		:	描画に使用するフレームバッファを選択する
 *
 *	<parameter>		:	(i)HGDRAW hDraw;		:描画ハンドル
 *						(i)short nBufferNo;		:出力先フレームバッファ番号(0～15)
 *
 *	<return>		:	TRUE(=0以外)	:成功
 *						FALSE(=0)		:失敗(引数不正)
 *
 *	<description>	:	GScreenが管理する出力先情報に準じて本関数を使用して出力
 *						先毎に用意された描画先フレームバッファを選択する。
 *
 *						以降の描画処理は本関数で指定したフレームバッファに対して
 *						実行される。
 *
 *	<histroy>		:	2005.12.06	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GDSelectFrameBuffer(HGDRAW hDraw, short nBufferNo)
{
	short	fResult = FALSE;

	if(gftFunctionTable.fpGPISelectFrameBuffer != NULL) {
		fResult = gftFunctionTable.fpGPISelectFrameBuffer(hDraw, hDraw->hDrawVram, nBufferNo);
	}

	return fResult;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
