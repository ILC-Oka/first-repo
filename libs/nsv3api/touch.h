/*
	タッチスクリーンのリセット・自己診断
		<touch.h>

	Copyright (c) 2019 OMRON Corporation
*/
#pragma once
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>

#define RESP_LEN_RESET		5
#define RESP_LEN_DIAG		6

int resetTouch( uint8_t *response );
int diagTouch( uint8_t *response );
