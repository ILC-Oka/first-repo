// @(h) ChgDateTimeFormat.c
//===========================================================================
// NSV6で追加
// 日時フォーマット変更処理
//===========================================================================
#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include <MAUI/maui.h>

//#include "windows.h"
//#include "winemu.h"

/* RUN共通構造体 */
extern COMMON_DATA *wincmn;

/* 日時ﾌｫｰﾏｯﾄﾊﾞｯﾌｧ(LoadString_J.cppに実態がある) */
char szDateTime[CNT_DATETIME][32];		//[NSV3 Porting]: to resolve undefined refrence

/////////////////////////////////////////////////////////////////////////////
/**
* NSV6:日産北米仕様標準化対応  \n
*      ﾌﾟﾛｼﾞｪｸﾄﾊﾞｰｼﾞｮﾝがVer1.10以前でｼｽﾃﾑ言語が英語の場合は日時ﾌｫｰﾏｯﾄを\n
*      日産北米版とする。それ以外の場合は標準版とする\n
*
* @param WORD	wVersion		I:プロジェクトバージョン
*
* @return 無し
*/
void ChgDateTimeFormat( WORD wVersion )
{
	/// [NSV670] 多言語化により不要
	/* 標準（日本語用）版の日時フォーマット */
	char szDateTime_J[CNT_DATETIME][32] = {
	{ "yyyy年mm月dd日 dddd" },
	{ "yy年mm月dd日 dddd" },
	{ "yyyy年mm月dd日 (dddd)" },
	{ "yy年mm月dd日 (dddd)" },
	{ "yyyy年mm月dd日" },
	{ "yy年mm月dd日" },
	{ "yyyy/mm/dd dddd" },
	{ "yy/mm/dd dddd" },
	{ "yyyy/mm/dd (dddd)" },
	{ "yy/mm/dd (dddd)" },
	{ "yyyy/mm/dd" },
	{ "yy/mm/dd" },
	{ "ddd mm/dd/yyyy" },
	{ "ddd mm/dd/yy" },
	{ "(ddd) mm/dd/yyyy" },
	{ "(ddd) mm/dd/yy" },
	{ "yyyy.mm.dd dddd" },
	{ "yy.mm.dd dddd" },
	{ "yyyy.mm.dd (dddd)" },
	{ "yy.mm.dd (dddd)" },
	{ "yyyy.mm.dd" },
	{ "yy.mm.dd" },
	{ "ddd mm.dd.yyyy" },
	{ "ddd mm.dd.yy" },
	{ "(ddd) mm.dd.yyyy" },
	{ "(ddd) mm.dd.yy" },
	{ "yyyy-mm-dd" },
	{ "mm/dd/yyyy" },			// ここから英語版用に追加
	{ "mm/dd/yy" },
	{ "DDD/mm/dd/yyyy" },
	{ "DDD/mm/dd/yy" },
	{ "DDD,MMMM dd,yyyy" },
	{ "MMMM dd,yyyy" },
	{ "DDD,MMM dd,yy" },
	{ "MMM dd,yy" },
	{ "dd/mm/yyyy" },
	{ "dd/mm/yy" },
	{ "DDD/dd/mm/yyyy" },
	{ "DDD/dd/mm/yy" },
	{ "DDD,dd MMMM,yyyy" },
	{ "dd MMMM,yyyy" },
	{ "DDD,dd MMM,yy" },
	{ "dd MMM,yy" },
	{ "dd.mm.yy" },
	{ "DDD.dd.mm.yy" },
	{ "tt hh時mm分ss秒" },		// ここから時間用フォーマット
	{ "tt hh時mm分" },
	{ "HH時mm分ss秒" },
	{ "HH時mm分" },
	{ "tt hh:mm:ss" },
	{ "tt hh:mm" },
	{ "HH:mm:ss" },
	{ "HH:mm" },
	{ "hh:mm:ss TT" },
	{ "hh:mm TT" },
	};
	/* 日産北米版の日時フォーマット */
	char szDateTime_E[CNT_DATETIME][32] = {
	{ "yyyy-mm-dd DDD" },
	{ "yy-mm-dd DDD" },
	{ "yyyy-mm-dd (DDD)" },
	{ "yy-mm-dd (DDD)" },
	{ "yyyy-mm-dd" },
	{ "yy-mm-dd" },
	{ "yyyy/mm/dd DDD" },
	{ "yy/mm/dd DDD" },
	{ "yyyy/mm/dd (DDD)" },
	{ "yy/mm/dd (DDD)" },
	{ "yyyy/mm/dd" },
	{ "yy/mm/dd" },
	{ "DDD mm/dd/yyyy" },
	{ "DDD mm/dd/yy" },
	{ "(DDD) mm/dd/yyyy" },
	{ "(DDD) mm/dd/yy" },
	{ "yyyy.mm.dd DDD" },
	{ "yy.mm.dd DDD" },
	{ "yyyy.mm.dd (DDD)" },
	{ "yy.mm.dd (DDD)" },
	{ "yyyy.mm.dd" },
	{ "yy.mm.dd" },
	{ "DDD mm.dd.yyyy" },
	{ "DDD mm.dd.yy" },
	{ "(DDD) mm.dd.yyyy" },
	{ "(DDD) mm.dd.yy" },
	{ "yyyy-mm-dd" },
	{ "mm/dd/yyyy" },			// ここから英語版用に追加
	{ "mm/dd/yy" },
	{ "DDD/mm/dd/yyyy" },
	{ "DDD/mm/dd/yy" },
	{ "DDD,MMMM dd,yyyy" },
	{ "MMMM dd,yyyy" },
	{ "DDD,MMM dd,yy" },
	{ "MMM dd,yy" },
	{ "dd/mm/yyyy" },
	{ "dd/mm/yy" },
	{ "DDD/dd/mm/yyyy" },
	{ "DDD/dd/mm/yy" },
	{ "DDD,dd MMMM,yyyy" },
	{ "dd MMMM,yyyy" },
	{ "DDD,dd MMM,yy" },
	{ "dd MMM,yy" },
	{ "dd.mm.yy" },
	{ "DDD.dd.mm.yy" },
	{ "hh:mm:ss TT" },		// ここから時間用フォーマット
	{ "hh:mm TT" },
	{ "HH:mm:ss" },
	{ "HH:mm" },
	{ "hh:mm:ss TT" },
	{ "hh:mm TT" },
	{ "HH:mm:ss" },
	{ "HH:mm" },
	{ "hh:mm:ss TT" },
	{ "hh:mm TT" },
	};

	int		i;		/* カウンタ */

	/* Version1.10以前なら言語によりフォーマットを入れ替える */
	if( wVersion <= 0x0110 ){
		if( wincmn->getnSysLangType() == LANG_JPN ){	/* 標準   */
			for( i=0 ; i<CNT_DATETIME ; i++ ){
				strcpy( szDateTime[i], szDateTime_J[i] );
			}
		}else{											/* 日産北米 */
			for( i=0 ; i<CNT_DATETIME ; i++ ){
				strcpy( szDateTime[i], szDateTime_E[i] );
			}
		}
	}
	return;
}
