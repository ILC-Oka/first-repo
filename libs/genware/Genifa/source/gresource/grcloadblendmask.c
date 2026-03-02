#include <genifa.h>

extern GImage pBlendMask[];

/*
*
*   <histroy>:  1.00          関数作成	（2002/07/03)
*
*	<summary>:	指定IDのブレンドマスクリソース取得
*
*	<parameter>:	(i) unsigned short usResourceID		:	リソースID
*
*	<return>:	指定リソースのポインタ
*
*	<description>:	指定されたIDに対応するリソースへのポインタを返す。
*					ただし、指定IDがGRESOURCE_USER_BLENDMASK_BASE以上の場合、
*					ユーザリソース取得関数の呼び出しを行う。
*
*	<in/out>:		in:
*						usResourceID:指定ID
*						pPalette[]:ブレンドマスクヘッダ構造体へのポインタ
*					out:
*						戻り値:指定IDのブレンドマスク構造体へのポインタ
*						
*/
GImage 		*GRCLoadBlendMask( unsigned short nResourceID )
{
	return &pBlendMask[nResourceID];
}

