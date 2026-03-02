/*
	画像描画
		<drawImage.c>

	Copyright (c) 2019 OMRON Corporation
*/
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/fcntl.h>
#include <sys/ioctl.h>
#include <linux/fb.h>

/*
 * LCD描画
 * フレームバッファにイメージデータを設定
 * 
 * @param *image イメージデータ
 * @param size イメージデータサイズ
 * @return なし
 */
void drawImage( const uint8_t *image, uint32_t size )
{
	return;
}
