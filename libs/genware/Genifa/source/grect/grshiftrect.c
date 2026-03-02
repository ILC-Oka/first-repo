#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	矩形シフト処理
*
*	<parameter>:	(i) GRect *pgrRect				: 移動元の矩形エリア
*					(i) short nDx					: X方向増加分
*					(i) short nDy					: Y方向増加分
*					(o) GRect *pgrRect1				: 空になった矩形エリア
*					(o) GRect *pgrRect2				: 空になった矩形エリア
*
*	<return>:	0	:空になった矩形エリアなし
*				1	:空になった矩形エリアが１つあり
*				2	:空になった矩形エリアが２つあり
*
*	<description>:	pgrRectにて定義された矩形をX方向、Y方向にそれぞれnDx、nDy
*					だけ移動する。さらに移動によって空になった矩形エリアを
*					pgrRect1、pgrRect2にセットする。
*	<in/out>:		in:
*						pgrRect:移動元の矩形エリア
*						 NULLの場合:異常処理
*						
*						nDx:X方向増加分
*							
*						nDy:Y方向増加分
*
*					out:
*						戻り値:
*						 0:(1)移動元の移動後の矩形エリアで空になった矩形エリアがない場合
*							　 nDx==0のかつnDy==0の場合
*						   (2)異常処理実施時
*						 1:移動元の移動後の矩形エリアで空になった矩形エリアが１つある場合
*						    (1)nDx==0のまたはnDy==0の場合
*							(2)移動前と移動後の矩形エリアで重なる領域がない場合
*							   (GRInceptRect():FALSE)
*						 2:移動元の矩形エリアと増加量を加えた移動後の矩形エリアとで空になった
*						   矩形エリアが2つある場合
*						    (1)nDx!=0かつnDy!=0の場合で移動前と移動後の矩形エリアで重なる領域がある場合
*							   (GRInceptRect():TRUE)
*						 不定:増加量を加えた座標値がshortの範囲を超えた場合
*
*						pgrRect:移動後の矩形エリア
*						 pgrRect->nXmin:nDxを加えた座標値
*						 pgrRect->nYmin:nDyを加えた座標値
*						 pgrRect->nXmax:nDxを加えた座標値
*						 pgrRect->nYmax:nDyを加えた座標値
*						 増加量を加えた座標値がshortの範囲を超えた場合:不定
*
*						pgrRect1:空になった矩形エリア1
*						 NULLの場合:異常処理
*						 増加量を加えた座標値がshortの範囲を超えた場合:不定
*
*						pgrRect2:空になった矩形エリア2
*						 NULLの場合:異常処理
*						 増加量を加えた座標値がshortの範囲を超えた場合:不定
*
*	<exception>:	pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pgrRect1がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pgrRect2がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short	GRShiftRect( GRect *pgrRect, short nDx, short nDy, 
								GRect *pgrRect1, GRect *pgrRect2)
{
	GRect grSrc,grTemp;
	
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect1 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrRect2 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

    GRDuplicateRect( pgrRect, &grSrc );
    GROffsetRect( pgrRect, nDx, nDy );
    if( GRInceptRect( pgrRect, &grSrc, &grTemp ) ){
        if( grSrc.nXmin < pgrRect->nXmin ){
            GRSetRect( pgrRect1, grSrc.nXmin, grSrc.nYmin, 
										pgrRect->nXmin, grSrc.nYmax );
            if( grSrc.nYmin < pgrRect->nYmin ){
                GRSetRect( pgrRect2, pgrRect->nXmin, grSrc.nYmin, 
										grSrc.nXmax, pgrRect->nYmin );
                return(2);
            }else if( grSrc.nYmin == pgrRect->nYmin )
				return(1);
            else if( grSrc.nYmin > pgrRect->nYmin ){
                GRSetRect( pgrRect2, pgrRect->nXmin, pgrRect->nYmax, 
											grSrc.nXmax, grSrc.nYmax );
                return(2);
            }
        }else if( grSrc.nXmin == pgrRect->nXmin ){
            if( grSrc.nYmin < pgrRect->nYmin ){
                GRSetRect( pgrRect1, grSrc.nXmin, grSrc.nYmin, 
										grSrc.nXmax, pgrRect->nYmin );
                return(1);
            }else if( grSrc.nYmin == pgrRect->nYmin )
				return(0);
            else if( grSrc.nYmin > pgrRect->nYmin ){
                GRSetRect( pgrRect1, grSrc.nXmin, pgrRect->nYmax, 
											grSrc.nXmax, grSrc.nYmax );
                return(1);
            }
        }else if( grSrc.nXmin > pgrRect->nXmin ){
            GRSetRect( pgrRect1, pgrRect->nXmax, grSrc.nYmin, 
											grSrc.nXmax, grSrc.nYmax );
            if( grSrc.nYmin < pgrRect->nYmin ){
                GRSetRect( pgrRect2, grSrc.nXmin, grSrc.nYmin, 
											pgrRect->nXmax, pgrRect->nYmin );
                return(2);
            }else if( grSrc.nYmin == pgrRect->nYmin )
                return(1);
            else if( grSrc.nYmin > pgrRect->nYmin ){
                GRSetRect( pgrRect2, grSrc.nXmin, pgrRect->nYmax, 
											pgrRect->nXmax, grSrc.nYmax );
                return(2);
            }
        }
    }
    GRDuplicateRect( &grSrc, pgrRect1 );
    return(1);
}
