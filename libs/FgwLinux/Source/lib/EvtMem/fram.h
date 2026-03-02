/*
	F-RAMアクセス制御
		<fram.h>

	Copyright (c) 2019 OMRON Corporation

	参考資料: Cypress CY15B104QN データシート (2018年10月19日)
*/
#pragma once
#include <stdint.h>

#ifndef NB_V1
#define FRAM_SIZE	0x80000		// 512KB
#else


// 明示的なsync
// force: 0 = dirtyフラグがある場合のみsync（通常の定期呼び出し用）
//        1 = dirtyフラグに関係なく強制sync
// 戻り値: 0=成功, -1=失敗
int syncFRAM(int force);

#endif
uint32_t writeFram( uint32_t adrs, uint32_t bytes, const uint8_t *data );
uint32_t readFram( uint32_t adrs, uint32_t bytes, uint8_t *data );

