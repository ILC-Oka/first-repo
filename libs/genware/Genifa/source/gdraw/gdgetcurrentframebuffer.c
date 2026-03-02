#include "genifa.h"
#include "gprivate.h"

#if		(_USE_OUTPUT_SELECT_ != 0)
/*
 *	<summary>		:	描画に使用されているフレームバッファ番号を取得する
 *
 *	<parameter>		:	(i)HGDRAW hDraw;		:描画ハンドル
 *
 *	<return>		:	現在選択されているフレームバッファ番号(0～15)
 *
 *	<description>	:	GDSelectFrameBufferで設定された描画先フレームバッファの
 *						番号を取得して返す
 *
 *	<histroy>		:	2005.12.21	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GDGetCurrentFrameBuffer(HGDRAW hDraw)
{
	short	nFBNo = 0;

	if(gftFunctionTable.fpGPIGetCurrentFrameBuffer != NULL) {
		nFBNo = gftFunctionTable.fpGPIGetCurrentFrameBuffer(hDraw, hDraw->hDrawVram);
	}

	return nFBNo;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
