#include <genifa.h>

extern GIncreaseTable pIncreaseTables[];

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	指定IDの増加テーブルリソース取得
*
*	<parameter>:	(i) unsigned short	usResourceID	:	ID
*
*	<return>:	指定リソースのポインタを返す
*
*	<description>:	指定IDを持つ増加テーブルリソースの構造体へのポインタ
*
*/
GIncreaseTable *GRCLoadIncreaseTable( unsigned short usResourceID )
{
	return &pIncreaseTables[usResourceID];
}
