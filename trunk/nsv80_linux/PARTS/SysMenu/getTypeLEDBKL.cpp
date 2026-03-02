#ifdef NB_V1
#include <cstdint>
#endif
#include "runv3commoninclude.h"
//#include <sg_codes.h>
//#include <modes.h>
#include "getTypeLEDBKL.h"
#include "../../backlight/backlight.h"
/* 新旧ハードウェア識別 */
#define		HW_PT_TYPE_IDENTIFY1	((void*)0xB0400002)
#define		HW_PT_TYPE_IDENTIFY2	((void*)0xB0600002)

#define	PDTRA	0xff800030	/* port A data register */

#define		GS_PORTGET	0x400      /* データ書き込み */
#define		SS_PORTSET	0x401      /* データ読み込み */
#define		SS_BACKLIGHT	0x411	/* BACKLIGHT制御 */

/***	ﾊﾞｲﾄのﾗｲﾄ･ﾘｰﾄﾞ時のﾊﾞｲﾄ数	***/
#define		DATA_C_8		1
#define		DATA_C_16		2
#define		DATA_C_32		4
#define		BKL_LED_BRIGHT_HIGH		32
typedef struct ss_pt_prm {
	unsigned long	addr;		/* ターゲットアドレス						*/
	unsigned long	data;		/* ソースデータ								*/
	char	size;				/* ライト／リードサイズ(1/2/4)				*/
} ss_pt_prm;

path_id		io_path;

/*!
 @brief		IOポートドライバをOPENする。
			io_read()/io_write()関数のIOポートドライバのOPEN/CLOSEを
			行うオーバーヘッドを回避するため、一連の読み書きの間だけ
			OPENした状態を維持する。
			デバイスハンドラを広域変数 io_path に格納する。
 @param		なし
 @return	_os_open()の戻り値。正常時は0(SUCCESS)を返す。
*/
error_code Qio_open(void){
//	u_int32		mode = S_IREAD | S_IWRITE;		/*	ｱｸｾｽﾓｰﾄﾞ	*/

	/*	I/Oﾎﾟｰﾄ出力のｵｰﾌﾟﾝ	*/
//	return	_os_open( "/po0", mode, &io_path );
	return 1;
}

/*!
 @brief		IOポートドライバをCLOSEする。
			io_read()/io_write()関数のIOポートドライバのOPEN/CLOSEを
			行うオーバーヘッドを回避するため、一連の読み書きの間だけ
			OPENした状態を維持し、この関数でCLOSEする。
 @param		なし
 @return	_os_close()の戻り値。正常時は0(SUCCESS)を返す。
*/
error_code Qio_close(void){
	/*	I/Oﾎﾟｰﾄ出力のｸﾛｰｽﾞ	*/
	return	_os_close( io_path );
}

/*!
 @brief		IOポートドライバによるIO読み出しを行う。
			io_read()/io_write()関数のIOポートドライバのOPEN/CLOSEを
			行うオーバーヘッドを回避するため、一連の読み書きの間だけ
			OPENした状態を維持する。
 @param[in] addr IO読み出しアドレス
 @param[in] data 読み出したデータを格納する領域の先頭アドレス
 @param[in] stsz IO読み出しのアクセス幅
 @return	_os_getstat()の戻り値。正常時は0(SUCCESS)を返す。
*/
error_code Qio_read( void *addr, u_int32 *data, u_int32 stsz )
{
	error_code	stat_err;
	ss_pt_prm	gs_port;

	gs_port.addr = ( u_int32 )addr;		/*	読み出しｱﾄﾞﾚｽ		*/
	gs_port.size = stsz;				/*	読み出しﾊﾞｲﾄ数		*/

	stat_err = _os_getstat( io_path, GS_PORTGET, &gs_port );

	*data = gs_port.data;				/*	ﾃﾞｰﾀ	*/

	return	stat_err;
}


/* 新旧ハードウェア識別 */
/*!
 @brief		LEDバックライト機種の識別をおこなう。
 @param		なし
 @return	LEDバックライト機種の機種判定レジスタのレジスタ２の値を返す。
 LEDバックライト機種であればレジスタ２は0以外になる。
 LEDバックライト機種以外は0を返す。
 例えば
 	NS(J)5-SQ(CCFL)		0x00
 	NS(J)5-TQ(CCFL)		0x00
 	NS(J)5-SQ(LED)		0x45
 	NS(J)5-TQ(LED)		0x55
*/
u_int32	hw_check_LEDtype(void){
	u_int32		wID1;		/* HW識別１の１回目の読出値 */
	u_int32		wID2;		/* HW識別２の１回目の読出値 */
	u_int32		wID1_d;		/* HW識別１の２回目以降の読出値 */
	u_int32		wID2_d;		/* HW識別２の２回目以降の読出値 */
	u_int32		wXorID1;	// HW識別１のXOR反転値
	int				i;

	Qio_open();

	Qio_read( HW_PT_TYPE_IDENTIFY1, &wID1, 1 );
	Qio_read( HW_PT_TYPE_IDENTIFY2, &wID2, 1 );

	/* HW識別１、HW識別２ともに連続５回読み出して一致しなければ、旧ハードウェア */
	for ( i = 0; i < 4; i++ ){
		Qio_read( HW_PT_TYPE_IDENTIFY1, &wID1_d, 1 );
		Qio_read( HW_PT_TYPE_IDENTIFY2, &wID2_d, 1 );

		if ( (wID1 != wID1_d) || (wID2 != wID2_d) ){
			/* １回でも一致しなければ、旧ハードウェア */
			wID1 = wID2 = 0;
			break;
		}
	}

	Qio_close();

	wXorID1 = ~wID1 & 0xFF;
	/* [NSV869] NS15-LED */
	/* [NSV867] NSH5-LED */
	/* [NSV851] BRIGHTER共有データモジュールのリンク方法ミスによる是正 */
	/* HW識別１がHW識別２の反転値、あるいは、反転値＋0x11でなら、LEDバックライト機種 */
	if ( (wID2 == wXorID1)						/* NS(J)5-SQ/TQ-LED */
	  || (wID2 == ((0x11 + wXorID1) & 0xFF))	/* NS(J)8/10/12-LED */
	  || (wID2 == ((0x22 + wXorID1) & 0xFF))	/* NSH5-LED */
	  || (wID2 == ((0x44 + wXorID1) & 0xFF))	/* NS15-LED */
	){
		/* 新ハードウェアと判定 */
		return	wID2;
	}

	/* LED＜oックライト機種ではない */
	return	0;
}

/*!
 @brief		NS5(J)-SQ1xのLEDバックライト機種かどうかを返す。
			NS(J)5-SQのTFT化で、既存の機種識別情報ではNS(J)5-TQと同一で識別不可になっていた。
			LEDバックライト機種の識別レジスタにより、NS(J)5-SQとNS(J)5-TQとしたので、
			この識別で、機種表示でNS(J)5-SQと正しく表示させる。
 @param		なし
 @return	NS(J)5-SQ LEDバックライト機種ならtrueを返す。
 			それ以外の機種ならfalseを返す。
*/
#define		isLED_LCD_NS5SQ		0x45
#define		isLED_LCD_NS5TQ		0x55

int	isNS5SQ_LED(void)
{
	u_int32		tq_sq = hw_check_LEDtype();
	
	/* NSJ5-SQ1x LEDバックライト機種 */
	return (int)( isLED_LCD_NS5SQ == tq_sq );
}



// ===========================================================================
//[NSV869] PDTRA排他アクセスのため、SS_BACKLIGHTでの切替に変更
//[NSV841] LEDバックライト対応
// LEDバックライト機種のXCFLON信号の制御
// 引数：XCFLON信号の出力指定
error_code ctrl_LED_BKL_XCFLON(bool XCFLON)
{
	u_int16 val;
#ifndef _LINUX
	val=XCFLON ? 0 : ZHW_CK_H_BRT;
#else

#ifdef NB_V1//暫定対応:明るさは0~31の32段階でここで0を指定してしまうと-1して後処理に-1を渡してしまうため修正
	val=XCFLON ? 1 : BKL_LED_BRIGHT_HIGH;
#else
	val=XCFLON ? 0 : BKL_LED_BRIGHT_HIGH;
#endif

#endif
	//hw_ck_backlight_bright(val);
	setBacklight(val-1);
	u_int32		dt;
//	u_int32		mode = S_IREAD | S_IWRITE;		/*	ｱｸｾｽﾓｰﾄﾞ	*/
	//path_id		io_path;
	error_code	ec;

	/*struct sss_prm {
		unsigned long	addr;		 ターゲットアドレス
		unsigned long	data;		 ソースデータ
		char	size;				 ライト／リードサイズ(1/2/4)
	} ss_prm;*/

	/*	I/Oﾎﾟｰﾄ出力のｵｰﾌﾟﾝ	*/
//	ec = _os_open( "/po0", mode, &io_path );

	//ss_prm.data = XCFLON ? 0 : 1;

//	ec = _os_setstat( io_path, SS_BACKLIGHT, &ss_prm );

	/*_os_close( io_path );

	return ec ;*/
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return (error_code)0;
#endif
}
