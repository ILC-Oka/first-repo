/*
	GPIOアクセス関数
		<gpio.h>

	Copyright (c) 2019 OMRON Corporation
*/
#pragma once
#include <stdbool.h>
#include "register.h"
#include "nsv3-defs.h"

#define GPIO0					0
#define GPIO1					1
#define GPIO2					2
#define GPIO3					3
#define MAKE_GPIO_BIT(u, b)		((u << 5) + b)

// GPIOレジスタベースアドレス
#define GPIO0_BASE				0x44e07000
#define GPIO1_BASE				0x4804c000
#define GPIO2_BASE				0x481ac000
#define GPIO3_BASE				0x481ae000

// GPIOレジスタオフセットアドレス
#define OFFSET_OE				0x134		// 入出力設定
#define OFFSET_DATA_IN			0x138		// 端子の状態を読み出す。
#define OFFSET_DATA_OUT			0x13c		// 端子にデータを設定する。
#define OFFSET_CLEARDATA		0x190		// 指定したビットをクリアする。
#define OFFSET_SETDATA			0x194		// 指定したビットをセットする。

// GPIOクロックコントロールレジスタ
#define GPIO0_CLK_BASE			0x44e00400	// CM_WKUP
#define GPIO0_CLK_OFS			0x8
#define GPIOx_CLK_BASE			0x44e00000	// CM_PER : GPIO1 - 3 に共通
#define GPIO1_CLK_OFS			0xac
#define GPIO2_CLK_OFS			0xb0
#define GPIO3_CLK_OFS			0xb4

#define GPIO_CLOCK_OFF			0
#define GPIO_CLOCK_ON			1
#define GPIO_MODE_OUT			0
#define GPIO_MODE_IN			1

// レジスタビット位置
#define SD_SYSTEST_SDCD			15		// SD Card Detected
#define SD_SYSTEST_SDWP			14		// SD Write Protected

// ステータス
#define SD_PROTECTED			1
#define SD_WRITABLE				0
#define SD_NOT_MOUNTED			(-1)

// LCDサイズ
typedef enum {
	LCD_SIZE_15_INCH,
	LCD_SIZE_12_INCH,
	LCD_SIZE_10_INCH,
	LCD_SIZE_8_INCH,
	LCD_SIZE_7_INCH,
	LCD_SIZE_5_INCH
} LcdSize;

bool isSdDetected( void );
int isSdProtected( void );

// 下位5ビットを捨ててGPIOの番号(0 - 3)を取得する。
#define GPIO_UNIT_NO(bit)	((bit >> 5) + CPUREG_GPIO0)

// 下位5ビットで決まるビットのみが 1 となるデータを作る。
#define GPIO_MODIFY(bit)	(1 << (bit & 0x1f))

// GPIOビット番号定義
#define BIT_SD_DETECT			MAKE_GPIO_BIT(GPIO0,  6)
#define BIT_TOUCH_DETECT		MAKE_GPIO_BIT(GPIO0, 18)
#define BIT_SD_POWER			MAKE_GPIO_BIT(GPIO0, 29)

#define BIT_BACKLIGHT			MAKE_GPIO_BIT(GPIO1, 17)
#define BIT_NOR_PROTECT			MAKE_GPIO_BIT(GPIO1, 19)
#define BIT_LCD_POWER			MAKE_GPIO_BIT(GPIO1, 22)
#define BIT_LVDS_PWR_DOWN		MAKE_GPIO_BIT(GPIO1, 23)
#define BIT_NAND_PROTECT		MAKE_GPIO_BIT(GPIO1, 24)
#define BIT_SD_LED				MAKE_GPIO_BIT(GPIO1, 28)
#define BIT_FRONT_LED_RUN		MAKE_GPIO_BIT(GPIO1, 30)
#define BIT_FRONT_LED_GREEN		MAKE_GPIO_BIT(GPIO1, 30)
#define BIT_FRONT_LED_BAT		MAKE_GPIO_BIT(GPIO1, 31)
#define BIT_FRONT_LED_RED		MAKE_GPIO_BIT(GPIO1, 31)

#define BIT_FUNCTION_Y1			MAKE_GPIO_BIT(GPIO2, 18)
#define BIT_FUNCTION_Y2			MAKE_GPIO_BIT(GPIO2, 19)
#define BIT_FUNCTION_Y3			MAKE_GPIO_BIT(GPIO2, 20)

#define BIT_SELF_RESET			MAKE_GPIO_BIT(GPIO3,  3)
#define BIT_SD_PROTECT			MAKE_GPIO_BIT(GPIO3, 18)
#define BIT_BATTERY_LOW			MAKE_GPIO_BIT(GPIO3, 19)
#define BIT_BL_DISCONN			MAKE_GPIO_BIT(GPIO3, 20)

typedef enum {
	LED_COLOR_BLACK = 0,
	LED_COLOR_RED,
	LED_COLOR_GREEN,
	LED_COLOR_ORANGE
} LedColor;

// GPIOビット操作
void enableGpioClock( void );
int readGpioBit( int bitNo );
int setGpioBit( int bitNo );
int clearGpioBit( int bitNo );

bool isBatteryLow( void );
bool isBacklightDisconn( void );
bool isTouchPanelDisconn( void );
LcdSize getLcdSize( void );

void lcdPowerOn( void );
void lcdPowerOff( void );

// LVDSトランスミッタのパワーダウン制御
void lvdsPowerDown( void );
void lvdsRun( void );

// バックライト制御
void backlightOn( void );
void backlightOff( void );

// SD のLED制御
void sdLedOn( void );
void sdLedOff( void );

// NAND
void setNandProtect( void );
void clearNandProtect( void );

// NOR
void setNorProtect( void );
void clearNorProtect( void );

// 自己リセット
void selfReset( void );

// フロントLED
void setLedColor( LedColor color );
void setLedBit( int Battery, int Run );
LedColor getLedColor( void );
void turnOnLed( int );			// debug 190911
void turnOffLed( int );
enum {BATTERY_LED, RUN_LED};	// debug 190910

#if NSV3_NAND_WIDTH == 8
// 機種情報
uint8_t readModel( void );
#endif	// NSV3_NAND_WIDTH

#if NSV3_PANEL_SIZE != 15
uint8_t readSdDipsw( void );
#endif	// NSV3_PANEL_SIZE

// SDカード電源制御
void powerOnSD( void );
void powerOffSD( void );

