/*
	GPIOアクセス関数
		<gpio.c>

	Copyright (c) 2019 OMRON Corporation
*/
#include <stdlib.h>
#include <fcntl.h>
#include <poll.h>
#include <unistd.h>
#include "gpio.h"
#include "nor-flash.h"

// GPIOのクロックをon/offする。
static int setGpioClock( int gpio, int onoff )
{
	uint32_t base = (gpio == GPIO0) ? GPIO0_CLK_BASE : GPIOx_CLK_BASE;
	uint32_t ofs[4] = { GPIO0_CLK_OFS, GPIO1_CLK_OFS, GPIO2_CLK_OFS, GPIO3_CLK_OFS };
	if ( openRegister(base, 0x1000) != 0 ) {
		return -1;
	}
	uint32_t clkctrl = readRegister( ofs[gpio] );
	if ( onoff == GPIO_CLOCK_ON )
		clkctrl |= 2;		// Enable clock
	else
		clkctrl &= 2;		// Disable clock
	writeRegister(ofs[gpio], clkctrl);
	closeRegister();
	return 0;
}

// GPIO0-3 のクロックを有効にする。
void enableGpioClock( void )
{
	setGpioClock(GPIO0, GPIO_CLOCK_ON);
	setGpioClock(GPIO1, GPIO_CLOCK_ON);
	setGpioClock(GPIO2, GPIO_CLOCK_ON);
	setGpioClock(GPIO3, GPIO_CLOCK_ON);
}

// GPIOの入出力を設定する。
static int setGpioInOut( int bitNo, int io )
{
	int gpio = GPIO_UNIT_NO(bitNo);
	if ( openModuleRegister( gpio ) != 0 ) {
		return -1;
	}
	uint32_t oe = readRegister( OFFSET_OE );
	uint32_t bit = GPIO_MODIFY(bitNo);
	if ( io == GPIO_MODE_OUT )
		oe &= ~bit;
	else
		oe |= bit;
	writeRegister(OFFSET_OE, oe);
	closeModuleRegister();
	return 0;
}

// 指定したGPIOを入力に設定する。
static void setGpioInput( int bitNo )
{
	setGpioInOut(bitNo, GPIO_MODE_IN);
}

// 指定したGPIOを出力に設定する。
static void setGpioOutput( int bitNo )
{
	setGpioInOut(bitNo, GPIO_MODE_OUT);
}

// 1-bit アクセス関数
// 指定したビットの状態によって0または1を返す。エラー時は-1を返す。
int readGpioBit( int bitNo )
{
	int gpio = GPIO_UNIT_NO(bitNo);
	if ( openModuleRegister( gpio ) != 0 ) {
		return -1;
	}
	uint32_t data = readRegister( OFFSET_DATA_IN );
	int bitPos = bitNo & 0x1f;
	closeModuleRegister();
	return (int)((data >> bitPos) & 1);
}

// 出力レジスタのビット状態を読み取る。
int readGpioOutput( int bitNo )
{
	int gpio = GPIO_UNIT_NO(bitNo);
	if ( openModuleRegister( gpio ) != 0 ) {
		return -1;
	}
	uint32_t data = readRegister( OFFSET_DATA_OUT );
	int bitPos = bitNo & 0x1f;
	closeModuleRegister();
	return (int)((data >> bitPos) & 1);
}

// set/clear共通関数。
static int setClearGpioBit( int bitNo, uint32_t offset )
{
	int gpio = GPIO_UNIT_NO(bitNo);
	if ( openModuleRegister( gpio ) != 0 ) {
		return -1;
	}
	writeRegister(offset, GPIO_MODIFY(bitNo));
	closeModuleRegister();
	return 0;
}

// 指定したビットに 1 を書き込む。エラー時は-1を返す。
int setGpioBit( int bitNo )
{
	return setClearGpioBit(bitNo, OFFSET_SETDATA);
}

// 指定したビットに 0 を書き込む。エラー時は-1を返す。
int clearGpioBit( int bitNo )
{
	return setClearGpioBit(bitNo, OFFSET_CLEARDATA);
}

// ステータス情報取得

// バッテリー電圧が低下している場合 true を返す。
bool isBatteryLow( void )
{
	system("echo 115 > /sys/class/gpio/export");
	setGpioInput( BIT_BATTERY_LOW );
	int bat = readGpioBit( BIT_BATTERY_LOW );
	system("echo 115 > /sys/class/gpio/unexport");
	return bat == 1;
}

// LCD電源制御
void lcdPowerOn( void )
{
	setGpioOutput( BIT_LCD_POWER );
	setGpioBit( BIT_LCD_POWER );
}

void lcdPowerOff( void )
{
	setGpioOutput( BIT_LCD_POWER );
	clearGpioBit( BIT_LCD_POWER );
}

// LVDSトランスミッタのパワーダウン制御
void lvdsPowerDown( void )
{
	setGpioOutput( BIT_LVDS_PWR_DOWN );
	clearGpioBit( BIT_LVDS_PWR_DOWN );
}

void lvdsRun( void )
{
	setGpioOutput( BIT_LVDS_PWR_DOWN );
	setGpioBit( BIT_LVDS_PWR_DOWN );
}

// バックライト制御
void backlightOn( void )
{
	setGpioOutput( BIT_BACKLIGHT );
	setGpioBit( BIT_BACKLIGHT );
}

void backlightOff( void )
{
	setGpioOutput( BIT_BACKLIGHT );
	clearGpioBit( BIT_BACKLIGHT );
}

// SD のLED制御
void sdLedOn( void )
{
	setGpioOutput( BIT_SD_LED );
	setGpioBit( BIT_SD_LED );
}

void sdLedOff( void )
{
	setGpioOutput( BIT_SD_LED );
	clearGpioBit( BIT_SD_LED );
}

// NAND 書き込み保護制御
void setNandProtect( void )
{
	setGpioOutput( BIT_NAND_PROTECT );
	clearGpioBit( BIT_NAND_PROTECT );
}

void clearNandProtect( void )
{
	setGpioOutput( BIT_NAND_PROTECT );
	setGpioBit( BIT_NAND_PROTECT );
}

// NOR 書き込み保護制御
void setNorProtect( void )
{
	setGpioOutput( BIT_NOR_PROTECT );
	setGpioBit( BIT_NOR_PROTECT );		// WP = High
	system("echo 1 > /sys/class/spi_master/spi1/spi1.0/mtd/mtd0/write_protect");
	clearGpioBit( BIT_NOR_PROTECT );	// WP = Low
}

void clearNorProtect( void )
{
	setGpioOutput( BIT_NOR_PROTECT );
	setGpioBit( BIT_NOR_PROTECT );		// WP = High
	system("echo 0 > /sys/class/spi_master/spi1/spi1.0/mtd/mtd0/write_protect");
}

// 自己リセット
void selfReset( void )
{
	system("echo 99 > /sys/class/gpio/export");
	setGpioOutput( BIT_SELF_RESET );
	setGpioBit( BIT_SELF_RESET );
}

// フロントLEDの色を設定する。
void setLedColor( LedColor color )
{
	setGpioClock(GPIO1, GPIO_CLOCK_ON);
	setGpioOutput( BIT_FRONT_LED_GREEN );
	setGpioOutput( BIT_FRONT_LED_RED );
	switch( color ) {
	case LED_COLOR_BLACK:
		clearGpioBit( BIT_FRONT_LED_GREEN );
		clearGpioBit( BIT_FRONT_LED_RED );
		break;
	case LED_COLOR_RED:
		clearGpioBit( BIT_FRONT_LED_GREEN );
		setGpioBit(   BIT_FRONT_LED_RED );
		break;
	case LED_COLOR_GREEN:
		setGpioBit(   BIT_FRONT_LED_GREEN );
		clearGpioBit( BIT_FRONT_LED_RED );
		break;
	case LED_COLOR_ORANGE:
		setGpioBit(   BIT_FRONT_LED_GREEN );
		setGpioBit(   BIT_FRONT_LED_RED );
		break;
	}
}

// フロントLEDの色を設定する。
void setLedBit( int Battery, int Run )
{
	setGpioClock(GPIO1, GPIO_CLOCK_ON);
	setGpioOutput( BIT_FRONT_LED_GREEN );
	setGpioOutput( BIT_FRONT_LED_RED );
	if(Battery)
	{
		setGpioBit(   BIT_FRONT_LED_RED );
	}
	else
	{
		clearGpioBit( BIT_FRONT_LED_RED );
	}
	if(Run)
	{
		setGpioBit(   BIT_FRONT_LED_GREEN );
	}
	else
	{
		clearGpioBit( BIT_FRONT_LED_GREEN );
	}
}

// フロントLEDに設定されている色を返す。
LedColor getLedColor( void )
{
	int red = readGpioOutput( BIT_FRONT_LED_RED );
	int grn = readGpioOutput( BIT_FRONT_LED_GREEN );
	LedColor color = LED_COLOR_BLACK;
	if ( red == 0 ) {
		if ( grn == 1 ) color = LED_COLOR_GREEN;
	} else {
		color = ( grn == 0 ) ? LED_COLOR_RED : LED_COLOR_ORANGE;
	}
	return color;
}

// フロントLEDをONする		debug 190911
void turnOnLed( int ledNumber )
{
	setGpioClock( GPIO1, GPIO_CLOCK_ON );
	setGpioOutput( BIT_FRONT_LED_GREEN );
	setGpioOutput( BIT_FRONT_LED_RED );
	switch( ledNumber ) {
	case BATTERY_LED:
		setGpioBit( BIT_FRONT_LED_RED );
		break;
	case RUN_LED:
		setGpioBit( BIT_FRONT_LED_GREEN );
		break;
	}
}

// フロントLEDをOFFする
void turnOffLed( int ledNumber )
{
	setGpioClock( GPIO1, GPIO_CLOCK_ON );
	setGpioOutput( BIT_FRONT_LED_GREEN );
	setGpioOutput( BIT_FRONT_LED_RED );
	switch( ledNumber ) {
	case BATTERY_LED:
		clearGpioBit( BIT_FRONT_LED_RED );
		break;
	case RUN_LED:
		clearGpioBit( BIT_FRONT_LED_GREEN );
		break;
	}
}

#if NSV3_NAND_WIDTH == 8
// 機種情報
// GPMC_AD[15:8] が接続されている。GPIOとの対応は、上位ビットから順に
// GPIO1[15:12}, GPIO0[27:26], GPIO0[23:22] となっている。
//    => [7:4]      => [3:2]      => [1:0]  に配置する。
#define GPIO0_BITS      ((3 << 26) | (3 << 22))
#define GPIO1_BITS      (0xf << 12)
uint8_t readModel( void )
{
	openModuleRegister( CPUREG_GPIO1 );
	uint32_t oe = readRegister( OFFSET_OE );
	writeRegister(OFFSET_OE, oe | GPIO1_BITS);
	uint32_t d1 = readRegister( OFFSET_DATA_IN );
	closeModuleRegister();
	openModuleRegister( CPUREG_GPIO0 );
	oe = readRegister( OFFSET_OE );
	writeRegister(OFFSET_OE, oe | GPIO0_BITS);
	uint32_t d0 = readRegister( OFFSET_DATA_IN );
	closeModuleRegister();
	uint8_t info = (d1 >> (12 - 4)) & 0xf0;
	info |= (d0 >> (26 - 2)) & 0x0c;
	info |= (d0 >> (22 - 0)) & 0x03;
	return info;
}
#endif	// NSV3_NAND_WIDTH

LcdSize getLcdSize( void )
{
	return readModel() & 3;		// ビット位置は暫定
}

#if NSV3_PANEL_SIZE != 15
// SDカード転送モード
// GPIO2[21:18,1:0] が接続されている。GPIOとの対応は、上位ビットから順に
// GPIO2[21:18], GPIO2[1:0]  となっており
//	  => [5:2]	    => [1:0] に配置する。
#include <stdio.h>
#define GPIO2_BITS      ((0x0f << 18) | 0x3 )
uint8_t readSdDipsw( void )
{
	setGpioClock(GPIO2, GPIO_CLOCK_ON);
	openModuleRegister( CPUREG_GPIO2 );
	uint32_t oe = readRegister( OFFSET_OE );
	writeRegister(OFFSET_OE, oe | GPIO2_BITS);
	uint32_t d0 = readRegister( OFFSET_DATA_IN );
	closeModuleRegister();
	uint8_t info = (d0 >> (18 - 2)) & 0x3c;
	info |= (d0 & 0x03);
	return info;
}
#endif	// NSV3_PANEL_SIZE

// SDカードが挿入されているかどうかを判定する。
bool isSdDetected( void )
{
	setGpioInput( BIT_SD_DETECT );
	return readGpioBit( BIT_SD_DETECT ) == 0;
}

// SDカードが書き込み保護となっているかどうかを判定する。
int isSdProtected( void )
{
	if ( isSdDetected() ) {
		system("echo 114 > /sys/class/gpio/export");
		setGpioInput( BIT_SD_DETECT );
		int sd = readGpioBit( BIT_SD_DETECT );
		system("echo 114 > /sys/class/gpio/unexport");
		return (sd == 1) ? SD_PROTECTED : SD_WRITABLE;
	} else {
		return SD_NOT_MOUNTED;
	}
}

// バックライトが点灯していない場合 true を返す。
bool isBacklightDisconn( void )
{
	LcdSize size = getLcdSize();
	if ( size == LCD_SIZE_8_INCH || size == LCD_SIZE_10_INCH ) {
		system("echo 116 > /sys/class/gpio/export");
		system("echo in > /sys/class/gpio/gpio116/direction");
		system("echo falling > /sys/class/gpio/gpio116/edge");
		int fd = open("/sys/class/gpio/gpio116/value", O_RDWR);
		bool status = true;
		for(int i = 0; i < 3; ++i) {
			struct pollfd pfd;
			char val;
			read(fd, &val, 1);
			pfd.fd = fd;
			pfd.events = POLLPRI;
			pfd.revents = 0;
			if ( poll(&pfd, 1, 500) == 0 ) {	// timeout = 500ms
				status = false;
				break;
			}
		}
		system("echo 116 > /sys/class/gpio/unexport");
		close(fd);
		return status;
	} else {
		system("echo 116 > /sys/class/gpio/export");
		system("echo in > /sys/class/gpio/gpio116/direction");
		bool stat = readGpioBit( BIT_BL_DISCONN ) == 0;
		system("echo 116 > /sys/class/gpio/unexport");
		return stat;
	}
}

// タッチパネル接続状態を取得する。
// 15インチとそれ以外では検出ポートが異なっている。
bool isTouchPanelDisconn( void )
{
	LcdSize size = getLcdSize();
	if ( size == LCD_SIZE_15_INCH ) {
		return readGpioBit( MAKE_GPIO_BIT(GPIO2, 21) ) == 1;
	} else {
		setGpioInput( BIT_TOUCH_DETECT );
		return readGpioBit( BIT_TOUCH_DETECT ) == 1;
	}
}

// SDカード電源供給
void powerOnSD( void )
{
/*
	// 試作-2 向けコード
	setGpioBit( BIT_SD_POWER );
	setGpioOutput( BIT_SD_POWER );
*/
}

// SDカード電源停止
void powerOffSD( void )
{
/*
	// 試作-2 向けコード
	clearGpioBit( BIT_SD_POWER );
	setGpioOutput( BIT_SD_POWER );
*/
}

