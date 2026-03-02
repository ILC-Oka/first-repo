/*
 *@file LCD.cpp
 *OMRON A-PT専用関数
*/
// ============================================================================
// @(h) LCD.cpp 		ver 01.00 ( 2008.09.10 K.Mukaiyama )
//
// @(s) OMRON専用関数群
//  
#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <string.h>
//#include <time.h>
//
//#include <stdlib.h>
#define _OPT_PROTOS
//#include <process.h>
//#include <types.h>
//#include <modes.h>
#include <apthwchk.h>
#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */
#include <comsub.h>
#if defined(__cplusplus)
}
#endif /* __cplusplus */

//#include "windows.h"
//#include "winuser.h"
//#include "winemu.h"

#include <lcddisp.h>					/// 2008/09/06 NSV810 ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 高輝度対応用定義追加


// [NSV841] LEDバックライト対応
extern	COMMON_DATA*		wincmn;		
error_code	ctrl_LED_BKL_XCFLON(bool CFLON);
error_code	hw_ck_backlight_bright_3( ULONG step3 );

/// todo 2008.09.06  NSV810 ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 高輝度対応版(NS12の高輝度対応版ソースコード移植)
/*
・スクリーンセーバ起動時(バックライトｏｆｆ)
	１．hw_ck_backlight_bright( md );	バックライトOFF
	２．hw_ck_lcd_displayenable( md );	信号OFF

・スクリーンセーバから復帰時(バックライトｏｎ)
	１．hw_ck_lcd_displayenable( md );	信号ON
	２．hw_ck_backlight_bright( md );	バックライトON
*/

/// todo 2009.10.03  NSV823 NS5-STNでアリマパネルのときLCD信号をOFFすると次回復帰時に画像がゆっくり
///                  表示される不具合対応(NS5では、LCD信号ON,OFFをやめる)

/**
* LCD_DISPLAYENABLEの説明 \n
* NS本体起の輝度設定関数 \n
*	N5、他でリンクするライブラリが違うので注意
* 
* @param	WORD	n		I:輝度設定値 \n
*
* @return	なし
*
* @note		2008-09-10 NSV810 ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 LCD焼き付け防止のため作成
*/
void	LCD_DISPLAYENABLE(WORD n)
{
	if (ZHW_CK_OFF_BRT != n) {			/*ﾊﾞｯｸﾗｲﾄON*/
#ifdef _NS5_LCD_
/*		hw_ck_lcd_displayenable_ns5(n);*//* todo 2009.10.03 */
#else	/*#ifdef _NS5_LCD_*/
		hw_ck_lcd_displayenable(n);
#endif	/*#ifdef _NS5_LCD_*/

		// [NSV841] LEDバックライト対応
		if ( wincmn->getBacklightType() ){
			ctrl_LED_BKL_XCFLON( false );
		}else{
			hw_ck_backlight_bright(n);
		}
	} 
	else {								/*ﾊﾞｯｸﾗｲﾄOFF*/
		// [NSV841] LEDバックライト対応
		if ( wincmn->getBacklightType() ){
			ctrl_LED_BKL_XCFLON( true );
		}else{
			hw_ck_backlight_bright(n);
		}

#ifdef _NS5_LCD_
/*		hw_ck_lcd_displayenable_ns5(n);*//* todo 2009.10.03 */
#else	/*#ifdef _NS5_LCD_*/
		hw_ck_lcd_displayenable(n);
#endif	/*#ifdef _NS5_LCD_*/
	}
}


#ifdef _NS5_LCD_
/**
* @brief	set_rgb_out_force_disableの説明
* @note	NS15以外未使用のため、リンクを通すためのNS5専用のダミー関数。
*/
error_code set_rgb_out_force_disable( int new_force_state ){
	return 0;
}

/**
* @brief	get_rgb_out_force_disable_stateの説明
* @note	NS15以外未使用のため、リンクを通すためのNS5専用のダミー関数。
*/
error_code get_rgb_out_force_disable_state(int *current_force_state) {
	return 0;
}

/**
	@brief	enable_rgb_outの説明
	@note	NS15以外未使用のため、リンクを通すためのNS5専用のダミー関数。
*/
error_code enable_rgb_out(){
	return 0;
}

/**
	@brief	disable_rgb_outの説明
	@note	NS15以外未使用のため、リンクを通すためのNS5専用のダミー関数。
*/
error_code disable_rgb_out(){
	return 0;
}
#endif


bool isRUNS_NS5(void){
#ifdef _NS5_LCD_
	return	true;
#else
	return	false;
#endif
}
