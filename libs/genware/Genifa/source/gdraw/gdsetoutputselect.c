#include "genifa.h"
#include "gprivate.h"

#if		(_USE_OUTPUT_SELECT_ != 0)
/*
 *	<summary>		:	映像の出力先を選択する
 *
 *	<parameter>		:	(i)HGDRAW hDraw;		:描画ハンドル
 *						(i)short nBaseOutput;	:独自出力しない場合に基本とする
 *												 出力先
 *						(i)unsigned short usUniqueOutput;
 *												:出力先毎の独自表示有無
 *													0x0001:出力①が独自出力
 *													0x0002:出力②が独自出力
 *													0x0004:出力③が独自出力
 *													:
 *
 *	<return>		:	TRUE(=0以外)	:成功
 *						FALSE(=0)		:失敗(引数不正)
 *
 *	<description>	:	複数画面の際に、画面出力系統を選択する。
 *
 *						引数usUniqueOutputの該当ビットがONしていない場合には、
 *						nBaseOutputの表示がコピーされる。
 *
 *	<histroy>		:	2005.12.06	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GDSetOutputSelect(HGDRAW hDraw, short nBaseOutput, unsigned short usUniqueOutput)
{
	short	fResult = FALSE;

	if(gftFunctionTable.fpGPISetOutputSelect != NULL) {
		fResult = gftFunctionTable.fpGPISetOutputSelect(hDraw, hDraw->hDrawVram, nBaseOutput, usUniqueOutput);
	}

	return fResult;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
