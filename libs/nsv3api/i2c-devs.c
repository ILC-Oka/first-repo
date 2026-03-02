/*
	I2Cデバイス制御
		<i2c-devs.c>

	Copyright (c) 2019 OMRON Corporation

	参考資料: 「NJU6063 PWM制御型3色LEC多色化コントローラドライバ」
*/
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include "i2c-devs.h"

#define I2C_DEVICE			"/dev/i2c-1"
#define NJU6063_ADRS		0x40		// NJU6063アドレス

// コマンド定義
#define NJU6063_INIT		0x00		// 初期化
#define NJU6063_LED3_PWM	0x04		// LED3のPWM値設定
#define NJU6063_ST_ON		0x06		// スタティックon

// I2Cデバイスをオープンし、デバイスのI2Cアドレスを設定して制御可能とする。
static int openI2C1( uint8_t adrs )
{
	return 0;
}

// I2Cデバイスをクローズする。
static int closeI2C1( int fd )
{
	return 0;
}

// I2Cデバイスにコマンドを送る。
static void sendCommand( int fd, uint8_t cmd, uint8_t param )
{
}

// 輝度設定をする。
void setLedBrightness( uint8_t brightness )
{
}

//===== Expander =====

static uint8_t readExpander( uint8_t adrs )
{
	return 0;
}
