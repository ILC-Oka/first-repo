//WINEMU�̃_�~�[�֐��t�@�C��
//

/**	Date: 2018.08.02
 *	ver 1.1
 *	[NSV3 Porting]: Agiliad
 */

#include "runv3commoninclude.h"
#include "brighter.h"
#include "lcddisp.h"
#include "XWrap.h"
#include <stdint.h>
extern "C" void lcdPowerOn( void );
extern "C" void lcdPowerOff( void );
extern "C" void setBacklight( uint8_t brightness );
extern "C" void lcdPowerSequenceOff( void );
extern "C" void lcdPowerSequenceOn( void );
#ifdef DMALLOC
#include "dmalloc.h"
#endif
error_code hw_ck_backlight_bright_3(ULONG step3);
error_code hw_ck_backlight_bright(u_int16 md){
	unsigned char value;
	switch (md) {

	case ZHW_CK_M2_BRT:
		value = 20;
		setBacklight(value);

		break;

	case ZHW_CK_H_BRT:
		value = 31;
		setBacklight(value);

		break;

	case ZHW_CK_M_BRT:
		value = 25;
		setBacklight(value);

		break;

	case ZHW_CK_L_BRT:
		value = 20;

		setBacklight(value);
		break;

	case ZHW_CK_OFF_BRT:					// [NSV3 Porting]: ScreenSaver
		//*brit_val=(char)ZHW_CK_L_BRT;

		setBacklight(0);
		break;
	}
	//fclose(fp);
	//}
}
error_code hw_chk_get_serial_port_b_mode(int *i) {

}
//===================================================================
// [NSV3 Porting] (workaround to have black screen as screensaver ON)
//===================================================================
error_code hw_ck_lcd_displayenable(u_int16 n)
{
	//using xw::Display;
	//Display& display = Display::GetDefault();
	static bool flag = false;
	if(n == ZHW_CK_OFF_BRT){
		//display.ActivateScreenSaver();
		//lcdPowerOff();
		lcdPowerSequenceOff();
	}
	else if((flag) && ((n == ZHW_CK_H_BRT) || (n == ZHW_CK_M_BRT) || (n == ZHW_CK_L_BRT))){
		//display.ResetScreenSaver();
		//lcdPowerOn();
		lcdPowerSequenceOn();
	}
	flag = true;
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return (error_code)0;
#endif
}
