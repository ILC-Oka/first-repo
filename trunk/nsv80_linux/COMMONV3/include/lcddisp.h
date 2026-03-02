#if !defined(_LCD_DISP_H__INCLUDED__)
#define __LCD_DISP_H__INCLUDED__

#include	"apthwchk.h"

#ifdef __cplusplus
extern "C" {
#endif

/* LCD表示信号設定 */
error_code hw_ck_lcd_displayenable(u_int16 md);
error_code hw_ck_lcd_displayenable_ns5(u_int16 md);

/**
	@brief	外部RGB出力をいかなる場合も出力しないように設定します。またはその設定を解除します。
	@note	本関数実装時点ではNS15にのみ有効(RGB出力機能はNS15しか持たないため)。
	@note	new_force_state に0以外を指定した場合RGB出力はOFFになりますが、<!--
		-->0を指定した場合でも自動的にRGB出力はONしません。<!--
		-->別途 enable_rgb_out() を呼んで出力を有効にする必要があります。
	@author	TAKAHASHI Daisuke
	@date	Oct. 15. 2008
*/
error_code set_rgb_out_force_disable(
	int new_force_state	/**<[in] 0以外:RGB出力は他の設定によらず出力されなくなる。 0:強制OFF解除 */
);

/**
	@brief	外部RGB出力強制OFF状態を取得します。
	@note	本関数実装時点ではNS15にのみ有効(RGB出力機能はNS15しか持たないため)。
	@author	TAKAHASHI Daisuke
	@date	Oct. 15. 2008
*/
error_code get_rgb_out_force_disable_state(
	int *current_force_state	/**<[out] 結果を受け取るためのBOOL変数ポインタ。0なら強制OFF無効、0以外なら強制OFF有効 */
);

/**
	@brief	RGB出力をONします。
	@note	NS15でのみ動作します。その他の機種では何もせずにSUCCESSを返します。
	@note	set_rgb_out_force_disable() により強制OFFに設定されている場合は、本関数を呼び出しても出力はONしません。
*/
error_code enable_rgb_out();

/**
	@brief	RGB出力をOFFします。
	@note	NS15でのみ動作します。その他の機種では何もせずにSUCCESSを返します。
*/
error_code disable_rgb_out();


#if 0
//apthwchk.hで定義
#define ZHW_CK_H_BRT	4
#define ZHW_CK_M_BRT	3
#define ZHW_CK_M2_BRT	2		/**< 外部調光(NS15専用) */
#define ZHW_CK_L_BRT	1
#define ZHW_CK_OFF_BRT	0

	/** @note	輝度の指定は下記に従う
					高輝度   : ZHW_CK_H_BRT
					中輝度   : ZHW_CK_M_BRT
					低輝度   : ZHW_CK_L_BRT
					外部調光 : ZHW_CK_M2_BRT (NS15のみ)
				本来 ZHW_CK_M2_BRT は中輝度より若干暗いものを意図して
				設定されたものだが、NS15より前の機種では使用されていなかった。
				NS15ではこれを外部調光に割り当てる。
	*/
	/* 輝度調整のハードウェア設定は４段階ある。
		明るい方から、ZHW_CK_H_BRT,ZHW_CK_M_BRT,ZHW_CK_M2_BRT,ZHW_CK_L_BRTとする。
		MとM2はあまり変わりがないため、アプリでは、ユーザには、M2は見せない。
		M2に対するAPI関数のImplementはしておくこと */

#endif

#ifdef __cplusplus
}
#endif


#endif /*#if !defined(_LCD_DISP_H__INCLUDED__)*/
