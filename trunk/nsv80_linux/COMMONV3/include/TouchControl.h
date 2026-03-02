/// TouchControl.h
///
/// ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ対応
///

#ifndef _TOUCHCONTROL_
#define _TOUCHCONTROL_ 1

///***** 定義 *****///
#define TOUCHCTRL_BUFFER_SIZE		32

/// ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞINIｷｰ
enum TOUCHCTRL_KEY_ID {
	TOUCHCTRL_ADDRDUMP_KEY = 0,
	TOUCHCTRL_MODE_KEY,

	TOUCHCTRL_KEY_NUM,
};
/// ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞINIｷｰ
enum TOUCHCTRL_FLG_VALUE {
	TOUCHCTRL_FLG_OFF = 0,
	TOUCHCTRL_FLG_ON,

	TOUCHCTRL_FLG_MAX,
};
/// Function key information INI key
enum FUNCKEY_NUM_VALUE {
	FUNCKEY_F1 = 0,
	FUNCKEY_F2,
	FUNCKEY_F3,

	FUNCKEY_MAX,
};

///***** 構造体定義 *****///
#pragma pack(2)

typedef struct _PANEL_TOUCH_CONTROL_INFO {
	BOOL			bIndirect;			/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ指定		*/
										/*  0:指定なし					*/
										/*  1:指定あり					*/
	BOOL			bMode;				/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞﾓｰﾄﾞ		*/
										/*  TRUE：立ち上がり時ﾌﾗｸﾞON	*/
										/*  FALSE：立ち下がり時ﾌﾗｸﾞON	*/
	ADDRESS_NUM		addrTouchCtrl;		/* 指定アドレス 				*/
	NUM_NUM_RUN		numrTouchCtrl;		/* モニタ値格納用ワーク			*/
} PANEL_TOUCH_CONTROL_INFO, *PPANEL_TOUCH_CONTROL_INFO;
/// [NSV 810] Definition for holding write device information for NS15 function key
typedef struct _PANEL_FUNCKEY_DEVICE_INFO {
ADDRESS_NUM addressWrite [FUNCKEY_MAX]; /* specified address */
NUM_NUM_RUN numrWrite [FUNCKEY_MAX]; /* Monitor value storage work */
SHORT sStatus [FUNCKEY_MAX]; /* ON / OFF state */
} PANEL_FUNCKEY_DEVICE_INFO, *PPANEL_FUNCKEY_DEVICE_INFO;

#pragma pack()

#endif /* _TOUCHCONTROL_ */
