/*
	バックライト制御
		<backlight.c>

	Copyright (c) 2019 OMRON Corporation
*/

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

/*
 * バックライト輝度設定
 * バックライトの輝度を設定
 * 
 * @param brightness 輝度設定値
 * @return なし
 */
void setBacklight( uint8_t brightness )
{
    int fd = 0;
    char bnstr[3] = "";

    /* 設定輝度チェック */
    if( brightness >= 32 )
    {
        /* 32以上の場合はエラー */
        printf("backlight brightness setting over.\n");
        return;
    }

    /* 数値→文字列変換 */
    sprintf(bnstr, "%d", brightness);

    fd = open("/sys/class/backlight/backlight/brightness", O_WRONLY);
    if( fd < 0 )
    {
        printf("backlight Open Error.\n");
        return;
    }

    /* brightness に輝度を書き込む */
    write(fd, bnstr, strlen(bnstr));

    close(fd);

#ifndef NB_V1//暫定対応:空の関数のため無効化
	/* フロントパネルLEDの輝度も連動させる。*/
	setLedBrightness( brightness );
#endif

    return;
}

/*
 * バックライト輝度取得
 * 現在のバックライトの輝度を取得
 * 
 * @param なし
 * @return uint8_t 現在の輝度設定値
 */
uint8_t getBacklight( void )
{
    uint8_t brightness = 0;

    return brightness;
}

/*
 * LCD 電源シーケンス ON
 * 
 * @param なし
 * @return なし
 */
void lcdPowerSequenceOn( void )
{
	return;
}

/*
 * LCD 電源シーケンス OFF
 * 
 * @param なし
 * @return なし
 */
void lcdPowerSequenceOff( void )
{
	return;
}

void setBacklight200( uint8_t brightness )
{
	return;
}