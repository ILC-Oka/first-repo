#include <genifa.h>

/* @@@@@ Prototype @@@@@ */
extern GLayer pLayers[][(MAX_LAYER_NUM + 1)];
/* @@@@@ Prototype @@@@@ */

/*
*
*	<histroy>:	1.00		  関数作成	（2002/07/03)
*
*	<summary>:	指定IDのレイヤリソース取得
*
*	<parameter>:	(i) unsigned short usResourceID		:	リソースID
*
*	<return>:	指定リソースのポインタ
*
*	<description>:	指定IDを持つレイヤリソースの構造体へのポインタ
*
*	<in/out>:		in:
*						usResourceID:指定ID
*						pPalette[]:レイヤヘッダ構造体へのポインタ
*					out:
*						戻り値:指定IDのレイヤ構造体へのポインタ
*						
*/
/* @@@@@ Prototype @@@@@ */
/* GLayer *GRCLoadLayer( unsigned short usResourceID ) */
/* { */
/* 	return &pLayers[usResourceID]; */
/* } */
GLayer *GRCLoadLayer( short nScreenID, unsigned short usResourceID )
{
	return &pLayers[(nScreenID - 1)][usResourceID];
}
/* @@@@@ Prototype @@@@@ */
