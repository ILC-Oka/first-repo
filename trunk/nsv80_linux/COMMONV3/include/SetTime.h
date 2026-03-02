/// SetTime.h
///
/// 時刻合わせ情報
///

#ifndef _SETTIME_
#define _SETTIME_ 1

///***** 定義 *****///
#define SETTIME_BUFFER_SIZE		256

enum SETTIME_KEY_ID{
	SETTIME_KEY_USE = 0,
	SETTIME_KEY_NETADDRESS,
	SETTIME_KEY_TARGET,
	SETTIME_KEY_DATAFORMAT,

	SETTIME_KEY_NUM,			/* 最後に置くこと */
};

enum SETTIME_ADDRESS_ID{
	SETTIME_ADDRESS_TRIGGER = 0,
	SETTIME_ADDRESS_YEAR,
	SETTIME_ADDRESS_MONTH,
	SETTIME_ADDRESS_DATE,
	SETTIME_ADDRESS_HOUR,
	SETTIME_ADDRESS_MINUTE,
	SETTIME_ADDRESS_SEC,

	SETTIME_ADDRESS_NUM,		/* 最後に置くこと */
};

enum SETTIME_LOWHIGH_BYTE{
	SETTIME_LOW_BYTE = 0,
	SETTIME_HIGH_BYTE,
};

///***** 構造体定義 *****///
#pragma pack(2)

typedef struct _PANEL_SET_TIME{
	short			nUseSetTime;		/* 時刻合わせ有無			*/
										/*  0:時刻合わせを行わない	*/
										/*  1:時刻合わせを行う		*/
	short			nBcdBin;			/* 格納形式					*/
										/*	0:BCD					*/
										/*  1:BIN					*/
	short			nLowHigh[SETTIME_ADDRESS_NUM];
										/* データ格納位置			*/
										/*  0:Low					*/
										/*  1:High					*/
	ADDRESS_NUM		addrSetTime[SETTIME_ADDRESS_NUM];
	NUM_NUM_RUN		numrSetTime[SETTIME_ADDRESS_NUM];
}PANEL_SET_TIME, *PPANEL_SET_TIME;

#pragma pack()

#endif /* _SETTIME_ */
