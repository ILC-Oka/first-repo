#if !defined(_T_BUZZER_H)
#define _TBUZZER_H
/* タッチスイッチ入力時 ブザー制御 ライブラリ t_buzzer.l用 ヘッダ */
/* 作成 MMI A.Matsushita 01/05/11 */


#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */

/* ブザー初期化 アプリケーション起動時、buz_*()を呼ぶ前に必ず呼ぶこと */
void buz_init();
/* ブザー終了   アプリケーション終了時、呼び出す */
void buz_term();

/* ブザー連続ON		 	ブザーを連続的に鳴らす
	ブザーON時($SB12で指定されたとき、異常発生時）に呼び出される
		buz_OFF()が呼ばれるまで止まらない
		buz_LONG(),buz_SHORT()が呼び出されるとそれに切り替わる
		後に呼ばれた方が有効になる */
void buz_ON();

/* ブザー断続短音ON		ブザーを断続短音で鳴らす 
	0.5秒on、0.5秒offを繰り返す。
	$SB13で指定された時に呼び出される 
	buz_OFF()が呼ばれるまで止まらない。
	一旦呼べば、ドライバで周期的に鳴らす。
	buz_ON(),buz_LONG()が呼び出されるとそれに切り替わる
	後に呼ばれた方が有効なので、SBの優先順位については、
	アプリ側で制御すること */
void buz_SHORT();

/* ブザー断続長音ON		ブザーを断続長音で鳴らす
	1秒on、1秒offを繰り返す。
	$SB13で指定された時に呼び出される 
	buz_OFF()が呼ばれるまで止まらない 
	一旦呼べば、ドライバで周期的に鳴らす。
	buz_ON(),buz,SHORT()が呼び出されるとそれに切り替わる
	後に呼ばれた方が有効なので、SBの優先順位については、
	アプリ側で制御すること */
void buz_LONG();

/* 連続、断続短音、断続長音を止める */
void buz_OFF();

/* タッチ入力音 （100ms: 631と合わせた）
	ドライバでON/OFFの制御をするので、アプリ動作では、ON時間は変わらない
	buz_ON(),buz_SHORT(),buz_LONG()動作中は、それらが
	優先的に動作するので、タッチ入力音はしない */
void buz_TOUCH();

/* エラー入力音
	V2で使用する。V1.1では使用しないこと
	ドライバでON/OFFの制御をするので、アプリ動作では、ON時間は変わらない
	buz_ON(),buz_SHORT(),buz_LONG()動作中は、それらが
	優先的に動作するので、エラー入力音はしない */
void buz_ERROR();
struct buz_control
{
	int st;
	int sync;
};
#if defined(__cplusplus)
}
#endif /* __cplusplus */

#endif
