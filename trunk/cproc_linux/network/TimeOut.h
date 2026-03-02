/** @file
	@brief OS9タイムアウト処理・宣言部
*/
#ifndef __TIMEOUT_H__
#define __TIMEOUT_H__

/*
#include "alarm.h"
#include "types.h"
#include "time.h"
#include "signal.h"
#include "cglob.h"
*/

/** 
	関数宣言
*/
alarm_id  timerSet(signal_code sig, int time);
bool  timerCancel(alarm_id alm_id);
#endif //__TIMEOUT_H__
