/*
	GPIOアクセス関数
		<gpio.c>

	Copyright (c) 2019 OMRON Corporation
*/
#include <string.h>
#include <stdio.h>
#include <fcntl.h>
#include <poll.h>
#include <unistd.h>
#include "gpio.h"

// GPIOのクロックをon/offする。
static int setGpioClock( int gpio, int onoff )
{
	return 0;
}

// GPIO0-3 のクロックを有効にする。
void enableGpioClock( void )
{
}

// GPIOの入出力を設定する。
static int setGpioInOut( int bitNo, int io )
{
	return 0;
}

// 指定したGPIOを入力に設定する。
static void setGpioInput( int bitNo )
{
}

// 指定したGPIOを出力に設定する。
static void setGpioOutput( int bitNo )
{
}

// 1-bit アクセス関数
// 指定したビットの状態によって0または1を返す。エラー時は-1を返す。
int readGpioBit( int bitNo )
{
	return 0;
}

// set/clear共通関数。
static int setClearGpioBit( int bitNo, uint32_t offset )
{
	return 0;
}

// 指定したビットに 1 を書き込む。エラー時は-1を返す。
int setGpioBit( int bitNo )
{
	return 0;
}

// 指定したビットに 0 を書き込む。エラー時は-1を返す。
int clearGpioBit( int bitNo )
{
	return 0;
}

// ステータス情報取得

// バッテリー電圧が低下している場合 true を返す。
bool isBatteryLow( void )
{
	return true;
}

// LCD電源制御
void lcdPowerOn( void )
{
}

void lcdPowerOff( void )
{
}

// LVDSトランスミッタのパワーダウン制御
void lvdsPowerDown( void )
{
}

void lvdsRun( void )
{
}

// バックライト制御
void backlightOn( void )
{
}

void backlightOff( void )
{
}

// SD のLED制御
void sdLedOn( void )
{
}

void sdLedOff( void )
{
}

// NAND 書き込み保護制御
void setNandProtect( void )
{
}

void clearNandProtect( void )
{
}

// NOR 書き込み保護制御
void setNorProtect( void )
{
}

void clearNorProtect( void )
{
}

// 自己リセット
void selfReset( void )
{
}

// フロントLEDの色を設定する。
void setLedColor( LedColor color )
{
}

// フロントLEDに設定されている色を返す。
LedColor getLedColor( void )
{
	return LED_COLOR_BLACK;
}

void turnOnLed( int ledNumber )
{
}

void turnOffLed( int ledNumber)
{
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
	return 0;
}
#endif	// NSV3_NAND_WIDTH

//*   モデル名をmtd1より取得するための定義         */
//*   develop\libs\TS_20\TS_20.c に同じdefine定義あり  */
//*   libs\FgwLinux\Source\NSP\CPU_UNIT\CPU_UNIT.cに同じdefine定義あり  */
#define MTD_DEVICENAME		"/dev/mtd1"
#define MODEL_NAME_OFFSET	0x135
#define MODEL_NAME_LENGTH	25

//  以下が確定
// モデル情報の取得先　/dev/mtd1ファイルからになっている
// モデル情報の仕様　　「NB5 -TW01B-V1」とNBのすぐ後に画面インチ数が来ている
// NS後継商品のLCDのサイズは、5,7,10,15とする
// /dev/mtd1 にモデル情報が存在しない場合、または取得したモニターサイズが規定外の場合は、5インチ（LCD_SIZE_5_INCH）を返す。

LcdSize getLcdSize( void )
{
	char	bCPU_UNIT[ MODEL_NAME_LENGTH +1 ] = {0};  // バッファ初期化
	char 	key[] = "NB";
	LcdSize rtn = LCD_SIZE_5_INCH;                    // 初期値設定
	FILE*	f;
	const char *mtd_device = MTD_DEVICENAME;
	off_t offset = MODEL_NAME_OFFSET;			// 読み出す開始オフセット（0始まり）lengthを含んで読出し
	size_t length = MODEL_NAME_LENGTH;			// 読み出す文字数
    char clen = 0;

	/** メッセージにて、モデル情報を取得する  **/
	f = fopen(mtd_device, "r");
	if (f == NULL)
	{
		perror("open error /dev/mtd1");
		return rtn;
	}
	// NB Model name length & name
	 if (fseek(f, offset, SEEK_SET) < 0)
	{
		perror("getLcdSize lseek error\n");
		fclose(f);
		return rtn;
	}
	if( fgets(bCPU_UNIT,length,f) == NULL )
	{
		perror("read error:Model name length & name\n");
		fclose(f);
		return rtn;
	}
	fclose(f);
	clen = bCPU_UNIT[0];							// Get Model name length
	bCPU_UNIT[clen+1] = '\0';

	/** モデル情報より、LCDのサイズを判断する  **/
	char *p = strstr(bCPU_UNIT, key);
	if (p != NULL) {
		p = p + strlen(key);

		// 残り長さチェック
		if (*p == '\0') {
			return rtn;
		}

		if (strncmp(p, "15", 2) == 0 ) {
			rtn = LCD_SIZE_15_INCH;
		}
		else if (strncmp(p, "10", 2) == 0 ) {
			rtn = LCD_SIZE_10_INCH;
		}
		else if ( strncmp(p, "7", 1) == 0){
			rtn = LCD_SIZE_7_INCH;
		}
		else if ( strncmp(p, "5", 1) == 0){
			rtn = LCD_SIZE_5_INCH;
		}
	}

	return rtn;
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
	return 0;
}
#endif	// NSV3_PANEL_SIZE

// SDカードが挿入されているかどうかを判定する。
bool isSdDetected( void )
{
	return true;
}

// SDカードが書き込み保護となっているかどうかを判定する。
int isSdProtected( void )
{
	return SD_PROTECTED;
}

// バックライトが点灯していない場合 true を返す。
bool isBacklightDisconn( void )
{
	return true;
}

// タッチパネル接続状態を取得する。
// 15インチとそれ以外では検出ポートが異なっている。
bool isTouchPanelDisconn( void )
{
	return true;
}

// SDカード電源供給
void powerOnSD( void )
{
}

// SDカード電源停止
void powerOffSD( void )
{
}

