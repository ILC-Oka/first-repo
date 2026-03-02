// 新旧ハードウェア識別
#define		HW_PT_TYPE_IDENTIFY1	((void*)0xB0400002)
#define		HW_PT_TYPE_IDENTIFY2	((void*)0xB0600002)
#define PATH "/sys/class/backlight/backlight/brightness"
// バックライト輝度調整
typedef struct _DMOD_BKL_LED{
	u_int16		method;
	u_int16		value;
	u_int32		proc_id;
} DMOD_BKL_LED;

#define		DMOD_BKL_LED_NAME	"BRIGHT_MEM"

#define		SIGNAL_BKL_LED			1	// S_WAKE

#define		BKL_LED_METHOD_3		1
#define		BKL_LED_METHOD_32		2
#define		BKL_LED_METHOD_DUTY		3

// 明るい方から、ZHW_CK_H_BRT,ZHW_CK_M_BRT,ZHW_CK_M2_BRT,ZHW_CK_L_BRTとされている。
#define		ZHW_CK_H_BRT			4		/* CNT1=L/CNT2=L : 0 */
#define		ZHW_CK_M_BRT			3		/* CNT1=L/CNT2=H : 1 */
#define		ZHW_CK_M2_BRT			2		/* CNT1=H/CNT2=L : 2 *//* NS15外部調光用。NS5MQでは中輝度２。それ以外では使用しない */
#define		ZHW_CK_L_BRT			1		/* CNT1=H/CNT2=H : 3 */

#define		BKL_LED_BRIGHT_HIGH		32
#define		BKL_LED_BRIGHT_MID		25
#define		BKL_LED_BRIGHT_LOW		20
