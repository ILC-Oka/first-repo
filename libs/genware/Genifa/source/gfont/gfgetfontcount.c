#include <genifa.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成	
*　				1.00        実体作成作成
*
*	<summary>:	 使用可能なフォント数取得
*
*	<parameter>:	なし
*						
*	<return>:	フォントの数
*
*	<description>:	現在のプラットフォームでサポートされている
*					フォントを取得する。
*
*	<in/out>:		out:
*						戻り値:
*							フォントの数
*/
short	GFGetFontCount( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return gftFunctionTable.fpGPIGetFontCount();
}
