/*--------------------------------------------------------------------------,
| 	apthwchk.h    Header for Hardware check APIs                            |
|---------------------------------------------------------------------------|
|              Copyright 2000 by OMRON Corporation                          |
|                            All Rights Reserved                            |
|---------------------------------------------------------------------------|
|                                                                           |
|  Edition History:                                                         |
|   #   Date    Comments                                       By           |
|  -- -------- ---------------------------------------------- ------------- |
|   1 00/01/23 Created                                        A. Matsushita |
|---------------------------------------------------------------------------|
|   C A U T I O N                                                           |
|                                                                           |
`--------------------------------------------------------------------------*/

#ifndef _APTHWCHK_H
#define _APTHWCHK_H

#ifdef _OS9000
#include <types.h>
#endif

/******************************************************************************
* DEFINE ATTRIBTE
*******************************************************************************/

/* 返り値 error_codeの内容 */

#ifndef SUCCESS
#define SUCCESS 	0
#endif

#ifndef ERROR
#define ERROR		(-1)
#endif

#ifndef NULL
#define NULL 		0
#endif

/* メモリ異常データ結果格納用構造体 */
typedef struct _Z_result {
	void * addr;			/* 異常発生アドレス */
	u_int16 est;				/* 期待値 */
	u_int16 read_result;	/* 読出し結果 */
} Z_result ;

/* MACアドレス指定用構造体 */
typedef struct _macaddress{
	unsigned char byte0;
	unsigned char byte1;
	unsigned char byte2;
	unsigned char byte3;
	unsigned char byte4;
	unsigned char byte5;
} MACAddress ;

/* RTCエラー時データ通知用構造体 */
typedef   struct {
	u_int16	year ;		/* 年(BCDコード、1234年は0x1234)	*/
	u_int8	month;		/* 月(BCDコード、12月は0x12)	*/
	u_int8	day ;		/* 日(BCDコード)			*/
	u_int8	houre ;		/* 時(BCDコード)			*/
	u_int8	minute ;	/* 分(BCDコード)			*/
	u_int8	second ;  	/* 分(BCDコード)			*/
	u_int8	dweek ;		/* 週(0=日曜日、6=土曜日)	*/
} RTC_rslt ;

/******************************************************************************
* PROTORYPES
******************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* TS_01 */
/* シリアルポートＡのＲＳ信号に対するＣＳ信号の変化のチェック */
error_code hw_ck_rs232c_a(u_int16 md, u_int16 *rslt);
	/* md: チェックモード 下記のうちのどちらか */
#define ZHWCK_232C_RSCS	1		/* RS,CS信号検査 */
#define ZHWCK_232C_ALL		0		/* RS,CS,SD,RD信号検査 */
	/* rslt チェック結果 戻り値がERRORの時、下記のうちどちらか */
	/* 					 戻り値がSUCCESSの時は、不定 */
#define ZHWCK_RSCS_ERR		1
#define ZHWCK_SDRD_ERR		2
#define ZHWCK_OTHER			3		/* その他のエラー */

/* TS_02 */
/* シリアルポートＢのＲＳ信号に対するＣＳ信号の変化のチェック */
error_code hw_ck_rs232c_b(u_int16 md, u_int16 *rslt);
	/* md: チェックモード 下記のうちのどちらか */
		/* ZHWCK_232C_RSCS			/* RS,CS信号検査 */
		/* ZHWCK_232C_ALL			/* RS,CS,SD,RD信号検査 */
	/* rslt チェック結果 戻り値がERRORの時、下記のうちどちらか */
	/* 					 戻り値がSUCCESSの時は、不定 */
		/* ZHWCK_RSCS_ERR		1 */
		/* ZHWCK_SDRD_ERR		2 */
		/* ZHWCK_OTHER			3 */

/* TS_03 */
/* バックライト切れ検査 */
error_code hw_ck_backlight();

/* TS_04 */
/* 輝度設定 */
#ifndef _LINUX 
error_code hw_ck_backlight_bright(u_int16 md);
#endif //_LINUX
	/* md: バックライト輝度 下記のうちのどれか */
#define ZHW_CK_H_BRT	4
#define ZHW_CK_M_BRT	3
#define ZHW_CK_M2_BRT	2		/* 使用しない */
#define ZHW_CK_L_BRT	1
#define ZHW_CK_OFF_BRT	0
	/* 輝度調整のハードウェア設定は４段階ある。
		明るい方から、ZHW_CK_H_BRT,ZHW_CK_M_BRT,ZHW_CK_M2_BRT,ZHW_CK_L_BRTとする。
		MとM2はあまり変わりがないため、アプリでは、ユーザには、M2は見せない。
		M2に対するAPI関数のImplementはしておくこと */

/* TS_05 */
/* フラッシュROMエリアのシステムデータ領域の非破壊チェック */
/* INTACOREのランモジュールのCRCチェックを行い、
   成功すれば、モジュールヘッダから、バージョン番号を取得し、バージョンを返す */
error_code hw_ck_from_system(u_int16 * ver);

/* TS_06 */
/* 仕様書なし */

/* TS_07 */
/* 画面のデータ領域(fr1)の破壊検査 */
error_code hw_ck_from_data();

/* TS_08 */
/* 仕様書なし */

/* TS_09 */
/* SRAMエリア(h'0800 0000 - h'0BFF FFFF)の破壊検査 */
error_code hw_ck_log_sram( Z_result *rslt );
	/* rslt 異常状態を返す構造体の先頭ポインタ */

/* TS_10 */
/* EDORAM領域(h'4200 0000 - h'43FF FFFF)のピン間ショート検査 */
error_code hw_ck_edoram( Z_result *rslt );
	/* rslt 異常状態を返す構造体の先頭ポインタ */

/* TS_11 */
/* LCDにビデオ信号を出力する */
error_code hw_ck_video( u_int16 sec );
	/* sec : ビデオ信号出力時間 */

/* TS_12 */
/* 拡張ISAバス領域(h'1400 0000 - h'14FF FFFF)のピン間ショート検査 */
error_code hw_ck_isaram( Z_result *rslt );
	/* rslt 異常状態を返す構造体の先頭ポインタ */

/* TS_13 */
/* 増設メモリボード領域(h'0200 0000 - h'03FF FFFF)のピン間ショート検査 */
error_code hw_ck_addram( Z_result *rslt );
	/* rslt 異常状態を返す構造体の先頭ポインタ */
error_code _hw_ck_addram( Z_result *rslt );
	/* rslt 異常状態を返す構造体の先頭ポインタ */
#define		FROM_SIZ_GET_ERR	10		/* サイズ読込みエラー	*/
#define		FROM_SIZ_NONE		11		/* メモリ未実装			*/

/* TS_14 */
/* FINSコマンドを使った機種読出し */
error_code hw_chk_plc( char * nm );
	/* nm : 返すPLC名称文字列の先頭ポインタ */

/* TS_15 */
/* MACアドレスの読出しと書込み */
error_code hw_ck_mac( u_int16 md, MACAddress * adr, u_int16 * rslt ,
					MACAddress * min_adr, MACAddress * max_adr );
	/* md: 下記のどちらか */
#define ZHW_MAC_READ	0	/* MACアドレスの読出し */
#define ZHW_MAC_WRITE	1	/* MACアドレスの書き込み */
	/* adr: char[6]の配列
			読出し時: 読み出したMACアドレス (戻り値) 
			書込み時: 書き込むMACアドレス（引数）*/
	/* rslt: ZERRORの時の異常状態を返す。下記のうちどちらか */
#define ZCKSUM_ERR		1	/* MACチェックサム異常 */
#define ZMACADR_ERR		2	/* MACアドレス範囲異常 */
#define ZMAC_OTHER_ERR	3	/* その他の異常 */

	/* MACアドレスの範囲 */
	/* 書込み用プログラムの中からは、上記とする。*/
	/* そうでなければ、デフォルトとして、下記の値を使用する */
#define MIN_ADR0 0x00
#define MIN_ADR1 0x00
#define MIN_ADR2 0x0A
#define MIN_ADR3 0x31
#define MIN_ADR4 0x00
#define MIN_ADR5 0x00

#define MAX_ADR0 0x00
#define MAX_ADR1 0x00
#define MAX_ADR2 0x0A
#define MAX_ADR3 0x33
#define MAX_ADR4 0xFF
#define MAX_ADR5 0xFF

/* TS_16 */
/* RTCのチェック 設定されていた時刻は狂う */
/*error_code hw_ch_rtc( RTC_rslt * rslt );*/

error_code hw_ck_rtc(RTC_rslt *tp);

error_code _hw_ck_rtc(struct tm *tp);
	/* rslt: 返り値(RTC読み出し内容) */

/* TS_17 */
/* タッチスイッチ外れの検査 */
error_code hw_ch_touch_p();

/* TS_18 */
/* LED点灯設定 赤LEDと緑LEDは独立して操作可能 */
error_code hw_ck_led(u_int16 clr, u_int16 sw );
	/* clr: 色指定 下記のうちどちらか */
#define ZHW_LED_RED		0	/* 赤色LED指定 */
#define ZHW_LED_GREEN	1	/* 緑色LED指定 */
#define ZHW_LED_ORANGE	2	/* 両方指定 */
	/* sw: 点灯消灯指定 下記のうちどちらか */
#define ZHW_LED_OFF		0	/* LED 消灯 */
#define ZHW_LED_ON		1	/* LED 点灯 */

/* TS_19 */
/* ブザー鳴動 */
error_code hw_ch_buzzer( u_int16 sw );
	/* sw 下記のうちどちらか */
#define ZHW_BUZ_OFF		0
#define ZHW_BUZ_ON		1

/* TS_20 */
/* 白画面と黒画面の交互表示 (1秒間隔で、５回繰り返す) */
/* 仕様未定義 */

/* TS_21 */
error_code hw_ck_touch(int);

/* TS_22 */
/* 増設メモリサイズの取得 */
error_code hw_ck_add_mem_sz( u_int16 * rslt );
	/* rslt 下記のうちどれか */
#define ZADD_MEM0	0
#define ZADD_MEM8	8
#define ZADD_MEM16	16
#define ZADD_MEM32	32

/* TS_23 */
/* コンパクトフラッシュカード アクセス試験 */
error_code hw_ck_cf_card( u_int16 * rslt ) ;
	/* rslt 下記のうちどれか(異常時）正常時は不定 */
#define ZACC_E_CF_ERR	1
#define ZACC_D_CF_ERR	2
#define SERIALB_RS_422_MODE (1)
#define SERIALB_RS_232_MODE (0)
/* TS_24 */
error_code hw_ck_machine( u_int16 * rslt );
	/* rslt 下記のうちどれか(正常時）異常時は不定 */
	/* 上位バイト LANコントローラの有りなし */
#define ZM_INFO_LAN_MASK	0x0100
#define ZM_INFO_LAN_EXIST	0x0100
#define ZM_INFO_LAN_NONE	0x0000
	/* 下位バイト 表示デバイス 表示サイズ */
#define ZM_INFO_DISPDEV_MASK 0x000C
#define ZM_INFO_TFT			 0x0000
#define ZM_INFO_STN			 0x0008
#define ZM_INFO_EL			 0x0004
#define ZM_INFO_MONO		 0x000C
#define ZM_INFO_DISPSIZE_MASK 0x0003
#define ZM_INFO_800X600		  0x0000
#define ZM_INFO_640X480		  0x0001
#define ZM_INFO_320X240		  0x0002
#define ZM_INFO_OTHER		  0x0003


/**
	@brief	アナログタッチパネル搭載機種でシステムメニューに移行するための<!--
		-->ダブルクリックで、ダブルクリックと見なされる範囲の時間を取得します。(単位ms)
*/
error_code hw_chk_get_double_click_interval_limit(unsigned int *result);

/**
	@brief	アナログタッチパネル搭載機種でシステムメニューに移行するための<!--
		-->ダブルクリックで、ダブルクリックと見なされる範囲の時間を設定します。(単位ms)
*/
error_code hw_chk_set_double_click_interval_limit(unsigned int new_interval_limit);


#define SERIALB_RS_422_MODE (1)
#define SERIALB_RS_232_MODE (0)
/**
	@brief	NS15のシリアルポートBがRS-232C/422Aのどちらに設定されているかを調べます
	@note	result=0 : RS-232Cモード、 result=1 : RS-422Aモード
*/
error_code hw_chk_get_serial_port_b_mode(int *result);


#ifdef __cplusplus
}
#endif

#endif /* _APTHWCHK_H */
