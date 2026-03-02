#include "genifa.h"

extern unsigned char ucMaxLocale;

static unsigned char	ucLocale = 0;	/*  現在のロケール番号 */
static short	fChangeLocale = FALSE;	/*  GRCSetLocaleでロケールが変更されたことを */
										/*  保持するBoolean形式のフラグ */
										/* 		TRUE :ロケール切換有り */
										/* 		FALSE:ロケール切換無し */
/*
 *
 *	<summary>:	現在のロケール設定
 *
 *	<parameter>:	(i) unsigned char ucNewLocale	:	設定するロケール番号
 *
 *	<return>:	TRUE:	設定成功
 *				FALSE:	設定失敗
 *
 *	<description>:	現在のロケールを設定する。
 *
 */
short GRCSetLocale( unsigned char ucNewLocale )
{
	if( ucMaxLocale <= ucNewLocale ){
		return FALSE;
	}

	ucLocale = ucNewLocale;

	/*  ロケール変更されたとこを保持する */
	fChangeLocale = TRUE;

	return TRUE;
}

/*
 *
 *	<summary>:	現在のロケール取得
 *
 *	<parameter>:	なし
 *
 *	<return>:	現在のロケール番号
 *
 *	<description>:	現在のロケールを設定する。
 *
 */
unsigned char GRCGetLocale( void )	/*  ILC 引数がない場合の宣言修正) */
{
	return ucLocale;
}

/*
 *	<summary>	:	ロケール変更があったことを通知する
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	TRUE :ロケール変更あり
 *					FALSE:ロケール変更なし
 *
 *	<description>
 *				:	ロケール変更があったことを通知する関数
 *
 *					GPanel_OnDrawから呼出されアニメーション用
 *					イメージキャッシュバッファをフラッシュする
 *					トリガーに使用される
 *
 *	<history>	:	'05.07.23	K. Hara		新規作成
 *
 */
short	GRCGetLocaleChangeStatus(void)
{
	if(fChangeLocale) {
		fChangeLocale = FALSE;	/*  */
		return TRUE;
	} else {
		return FALSE;
	}
}
