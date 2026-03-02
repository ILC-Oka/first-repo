#include <genifa.h>
#include <gprivate.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00         インタフェース作成日
*
*	<summary>:	GENIFA環境終了処理
*
*	<parameter>:	なし
*
*	<return>:	FALSE	:失敗
*				TRUE	:成功
*
*	<description>:	GENIFAが使用したプラットフォーム環境の終了処理を行う。
*/
short	GDQuitPlatform( void )	/*  ILC 引数がない場合の宣言修正) */
{
	return GPIQuitPlatform();
}
