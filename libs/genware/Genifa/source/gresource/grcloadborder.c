#include <genifa.h>

extern GBorder **pBorders[];
extern unsigned long	ulMaxBorderResource;	/* 最大立体枠リソース数	*/

/*
*
*   <histroy>:  1.00          関数作成	（2002/07/03)
*
*	<summary>:	指定IDの立体枠リソース取得
*
*	<parameter>:	(i) unsigned short usResourceID		:	リソースID
*
*	<return>:	指定リソースのポインタ
*
*	<description>:	指定IDを持つ立体枠リソースの構造体へのポインタ
*
*	<in/out>:		in:
*						usResourceID:指定ID
*						pBorders[]:立体枠リソース構造体へのポインタ
*					out:
*						戻り値:指定IDの立体枠リソース構造体へのポインタ
*						
*/
/*GBorder *GRCLoadBorder( unsigned short usResourceID )*/
GBorder 	*GRCLoadBorder( short nScreen, unsigned short usLayerID, unsigned short usResourceID )
{
	GBorder **pBorderScreen;
	GBorder *pBorderScreenLayer;
	if( nScreen > 0 ){
		nScreen = nScreen - 1;
	}
	if( usLayerID > 0 ){
		usLayerID = usLayerID - 1;
	}
	pBorderScreen = pBorders[nScreen];
	pBorderScreenLayer = pBorderScreen[usLayerID];
	return &pBorderScreenLayer[usResourceID];
}
