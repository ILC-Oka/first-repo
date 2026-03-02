/*
	タッチスクリーンのリセット・自己診断
		<touch.c>

	Copyright (c) 2019 OMRON Corporation

 ----------
	This program uses some part of 'inputattach.c' which is included
	in the following archive:
	https://sourceforge.net/projects/linuxconsole/files/linuxconsoletools-1.6.0.tar.bz2
*/
#include "touch.h"

/*
	タッチスクリーンにソフトウェアリセットコマンドを送る。
	inputattachデーモンを一度終了させ、コマンドを実行し、
	再び inputattach デーモンを実行させる。
	リセット後、座標送信を許可する。
	戻り値は、正常終了時 0、リセットコマンドでのエラーは -1、
	座標送信許可でのエラーは -2 を返す。
	座標送信許可コマンドのレスポンス長はリセットと同じ5バイト。
*/
int resetTouch( uint8_t *response )
{
	return 0;
}

/*
	自己診断コマンド
*/
int diagTouch( uint8_t *response )
{
	return 0;
}

