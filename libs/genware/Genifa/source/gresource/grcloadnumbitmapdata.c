#include <genifa.h>

extern const GNumBitmapData * const pNumBmps[];

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	指定IDのビットマップテキストリソースの取得
*
*	<parameter>:	(i) unsigned short usResourceID	:	ビットマップテキストID
*
*	<return>:	指定IDのビットマップテキストリソース構造体へのポインタ
*
*	<description>:	指定IDに対応するビットマップテキストリソースを取得する。
*
*	<in/out>:	in:
*					usResourceID : 指定ID
*				out:
*					戻り値 : 指定IDのビットマップテキストリソース構造体へのポインタ
*
*/
const GNumBitmapData *GRCLoadNumBitmapData( unsigned short usResourceID )
{
	return pNumBmps[usResourceID];
}

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	指定文字に対するイメージリソースIDの取得
*
*	<parameter>:	(i) unsigned short usResourceID	:	ビットマップテキストID
*					(i) GTCHAR gtCharCode			:	文字コード
*
*	<return>:	指定文字に対するイメージリソースID
*
*	<description>:	指定したIDに対応するビットマップテキストリソースの中で、
*					指定文字に対応するイメージリソースIDを検索して戻り値とする。
*
*	<in/out>:	in:
*					usResourceID : 指定ID
*				out:
*					戻り値 : 指定文字に対するイメージリソースID
*					         指定文字コードがリソースに存在しない場合、0を返す。
*
*/
unsigned short GRCLoadNumBitmapImageID( unsigned short usResourceID, GTCHAR gtCharCode )
{
	const GNumBitmapData *pBmpData;
	int i;
	unsigned short usImageID = 0;
	
	pBmpData = GRCLoadNumBitmapData( usResourceID );

	for(i=0; i < GNUMBITMAP_ITEM_NUM; i++) {
		if( pBmpData->gnbmpItems[i].gtCharCode == gtCharCode ) {
			usImageID = pBmpData->gnbmpItems[i].usImageID;
			break;
		}
	}

	return usImageID;
}
