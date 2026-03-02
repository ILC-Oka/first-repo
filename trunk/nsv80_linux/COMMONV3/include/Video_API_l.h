//--------------------------------------------------//
//	ビデオＡＰＩ関数ヘッダーファイル(Video_API.h)	//
//--------------------------------------------------//
//	Create	| 2001.07.10 |	Y.Hirakui(F-BSC)		//
//--------------------------------------------------//

#ifndef	__VIDEO_API__
#define	__VIDEO_API__


//////////////////////
//	ポインタ型宣言	//
//////////////////////
#define	PLONG					long *
#define	PSHORT					short *
#define	PCHAR					char *
#define	PULONG					unsigned long *
#define	PUSHORT					unsigned short *
#define	PUCHAR					unsigned char *


//////////////////////////
//	レジスタアドレス	//
//////////////////////////
#define	ADR_V_IN_BASE			0xB5000000	//	Input Register Base Address
#define	ADR_V_CTRL_1			0x00000460	//	Video Control Register 1
#define	ADR_V_CTRL_2			0x00000462	//	Video Control Register 2
#define	ADR_V_CTRL_3			0x00000463	//	Video Control Register 3
#define	ADR_V_CAP_CTRL			0x00000464	//	Video Capture Control Register
#define	ADR_V_A_HSET			0x00000466	//	Video Ach HSET Control Register
#define	ADR_V_A_VSET			0x00000468	//	Video Ach VSET Control Register
#define	ADR_V_B_HSET			0x0000046A	//	Video Bch HSET Control Register
#define	ADR_V_B_VSET			0x0000046C	//	Video Bch VSET Control Register
#define	ADR_V_C_HSET			0x0000046E	//	Video Cch HSET Control Register
#define	ADR_V_V_VSET			0x00000470	//	Video Cch VSET Control Register
#define	ADR_V_D_HSET			0x00000472	//	Video Dch HSET Control Register
#define	ADR_V_D_VSET			0x00000474	//	Video Dch VSET Control Register
#define	ADR_V_W_HSET			0x00000476	//	Video Window HSET Register
#define	ADR_V_W_VSET			0x00000478	//	Video Window VSET Register
#define	ADR_V_CAP_DISP			0x0000047A	//	Video Capture Display Register
#define	ADR_V_CAP_DATA			0x0000047C	//	Video Capture Data Register
#define	ADR_L_A_SPACE			0x0000047E	//	LCD Ach Space Display Register
#define	ADR_L_B_SPACE			0x00000480	//	LCD Bch Space Display Register
#define	ADR_L_C_SPACE			0x00000482	//	LCD Cch Space Display Register
#define	ADR_L_D_SPACE			0x00000484	//	LCD Dch Space Display Register
#define	ADR_V_SENS_CTRL			0x00000486	//	Sensor Control Register
#define	ADR_V_STATUS			0x00000488	//	Status Register
#define	ADR_V_RST_CTRL			0x0000048A	//	Reset Control Register
#define	ADR_V_INPUT_CND			0x0000048E	//	Input Condition Register
#define	ADR_V_DISPLAY			0x00000490	//	Video Display Condition

#define	ADR_SYNC				0x00000492	//	Sync

#define	ADR_V_LEVEL_DSP			0x00000494	//	Level Display Offset Clock Register
#define	ADR_V_VGA_SVGA			0x00000496	//	VGA or SVGA
#define	ADR_V_PERPEN_DSP		0x00000498	//	Perpendicular Display Offset Clock Register

#define	ADR_V_CPU_BASE			0xB5000000	//	CPU Register Base Address
#define	SDR_V_NTSCPAL			0x00000400	//	NTSC or PAL
#define	ADR_V_INTENCITY			0x00000412	//	Intencity Control Register
#define	ADR_V_BRIGHT			0x00000414	//	Bright Control Register
#define	ADR_V_DENSITY			0x00000418	//	Density Control Register
#define	ADR_V_CLEARITY			0x0000041A	//	Clearity Control Register
#define	ADR_V_OUTLINE			0x00000412	//	Outline Control Register
#define	ADR_V_PLL				0x00000502	//	PLL
#define	ADR_V_RGAIN				0x00000504	//	R Gain
#define	ADR_V_GGAIN				0x00000506	//	G Gain
#define	ADR_V_BGAIN				0x00000508	//	B Gain
#define	ADR_V_GCNTRL1			0x00000514	//	General Control 1
#define	ADR_V_CLOCK				0x00000516	//	Clock Generator Control
#define	ADR_V_VCO				0x00000518	//	VCO


#define	ADR_V_SH4_BASE			0xFF800000	//	SH4 Register Base Address
#define	ADR_V_SIG_PATH			0x00000030	//	Video Signal Path Register

#define	ADR_NS_TYPE				0xA0004008	//	NS TYpe
#define	ADR_V_PROH				0xA807E81A	//	ﾋﾞﾃﾞｵ許可

#define	ADR_ORC_BASE			0xA5FD0000	//	Orchid Base Address
#define	ADR_ORC_WY				0x00000018	//	WY
#define	ADR_ORC_WX				0x0000001A	//	WX
#define	ADR_ORC_WH				0x0000001C	//	WH
#define	ADR_ORC_WW				0x0000001E	//	WW
#define	ADR_ORC_WM				0x00000030	//	WM
#define	ADR_ORC_VCM				0x00008000	//	VCM
#define	ADR_ORC_CSC				0x00008004	//	CSC
#define	ADR_ORC_CIVSTR			0x0000801C	//	CIVSTR
#define	ADR_ORC_CIHSTR			0x0000801E	//	CIHSTR
#define	ADR_ORC_CIVEND			0x00008020	//	CIVEND
#define	ADR_ORC_CIHEND			0x00008022	//	CIHEND

#define	pV_Orc_Wy		(ADR_ORC_BASE + ADR_ORC_WY)		//	WY
#define	pV_Orc_Wx		(ADR_ORC_BASE + ADR_ORC_WX)		//	WX
#define	pV_Orc_Wh		(ADR_ORC_BASE + ADR_ORC_WH)		//	WW
#define	pV_Orc_Ww		(ADR_ORC_BASE + ADR_ORC_WW)		//	WW
#define	pV_Orc_Wm		(ADR_ORC_BASE + ADR_ORC_WM)		//	WM
#define	pV_Orc_Vcm		(ADR_ORC_BASE + ADR_ORC_VCM)		//	VCM
#define	pV_Orc_Csc		(ADR_ORC_BASE + ADR_ORC_CSC)		//	CSC
#define	pV_Orc_Civstr	(ADR_ORC_BASE + ADR_ORC_CIVSTR)	//	CIVSTR
#define	pV_Orc_Cihstr	(ADR_ORC_BASE + ADR_ORC_CIHSTR)	//	CIHSTR
#define	pV_Orc_Civend	(ADR_ORC_BASE + ADR_ORC_CIVEND)	//	CIVEND
#define	pV_Orc_Cihend	(ADR_ORC_BASE + ADR_ORC_CIHEND)	//	CIHEND

//	レジスタアドレス
#define	pV_Ctrl_1		(ADR_V_IN_BASE + ADR_V_CTRL_1)		//	Video Control Register 1
#define	pV_Ctrl_2		(ADR_V_IN_BASE + ADR_V_CTRL_2)		//	Video Control Register 2
#define	pV_Ctrl_3		(ADR_V_IN_BASE + ADR_V_CTRL_3)		//	Video Control Register 3
#define	pV_Cap_Ctrl		(ADR_V_IN_BASE + ADR_V_CAP_CTRL)	//	Video Capture Control Register
#define	pV_A_HSET		(ADR_V_IN_BASE + ADR_V_A_HSET)		//	Video Ach HSET Control Register
#define	pV_A_VSET		(ADR_V_IN_BASE + ADR_V_A_VSET)		//	Video Ach VSET Control Register
#define	pV_B_HSET		(ADR_V_IN_BASE + ADR_V_B_HSET)		//	Video Bch HSET Control Register
#define	pV_B_VSET		(ADR_V_IN_BASE + ADR_V_B_VSET)		//	Video Bch VSET Control Register
#define	pV_C_HSET		(ADR_V_IN_BASE + ADR_V_C_HSET)		//	Video Cch HSET Control Register
#define	pV_V_VSET		(ADR_V_IN_BASE + ADR_V_V_VSET)		//	Video Cch VSET Control Register
#define	pV_D_HSET		(ADR_V_IN_BASE + ADR_V_D_HSET)		//	Video Dch HSET Control Register
#define	pV_D_VSET		(ADR_V_IN_BASE + ADR_V_D_VSET)		//	Video Dch VSET Control Register
#define	pV_W_HSET		(ADR_V_IN_BASE + ADR_V_W_HSET)		//	Video Window HSET Register
#define	pV_W_VSET		(ADR_V_IN_BASE + ADR_V_W_VSET)		//	Video Window VSET Register
#define	pV_Cap_Disp		(ADR_V_IN_BASE + ADR_V_CAP_DISP)	//	Video Capture Display Register
#define	pV_Cap_Data		(ADR_V_IN_BASE + ADR_V_CAP_DATA)	//	Video Capture Data Register
#define	pL_A_Space		(ADR_V_IN_BASE + ADR_L_A_SPACE)		//	LCD Ach Space Display Register
#define	pL_B_Space		(ADR_V_IN_BASE + ADR_L_B_SPACE)		//	LCD Bch Space Display Register
#define	pL_C_Space		(ADR_V_IN_BASE + ADR_L_C_SPACE)		//	LCD Cch Space Display Register
#define	pL_D_Space		(ADR_V_IN_BASE + ADR_L_D_SPACE)		//	LCD Dch Space Display Register
#define	pV_Sens_Ctrl	(ADR_V_IN_BASE + ADR_V_SENS_CTRL)	//	Sensor Control Register
#define	pV_Status		(ADR_V_IN_BASE + ADR_V_STATUS)		//	Status Register
#define	pV_Rst_Ctrl		(ADR_V_IN_BASE + ADR_V_RST_CTRL)	//	Reset Control Register
#define	pV_Input_Cnd	(ADR_V_IN_BASE + ADR_V_INPUT_CND)	//	Input Condition Register
#define	pV_Display		(ADR_V_IN_BASE + ADR_V_DISPLAY)		//	Input Condition Register
#define	pV_Sync			(ADR_V_IN_BASE + ADR_SYNC)			//	Sync


#define	pV_Level_Dsp	(ADR_V_IN_BASE + ADR_V_LEVEL_DSP)	//	Level Offset Clock Register
#define	pV_Vga_Svga		(ADR_V_IN_BASE + ADR_V_VGA_SVGA)	//	VGA or SVGA
#define	pV_Perpen_Dsp	(ADR_V_IN_BASE + ADR_V_PERPEN_DSP)	//	Perpendicular Offset Clock Register
#define	pV_Ntscpal		(ADR_V_CPU_BASE + SDR_V_NTSCPAL)	//	NTSC or PAL
#define	pV_Intencity	(ADR_V_CPU_BASE + ADR_V_INTENCITY)	//	Intencity Control Register
#define	pV_Bright		(ADR_V_CPU_BASE + ADR_V_BRIGHT)		//	Bright Control Register
#define	pV_Density		(ADR_V_CPU_BASE + ADR_V_DENSITY)	//	Density Control Register
#define	pV_Clearity		(ADR_V_CPU_BASE + ADR_V_CLEARITY)	//	Clearity Control Register
#define	pV_Outline		(ADR_V_CPU_BASE + ADR_V_OUTLINE)	//	Outline Control Register

#define	pV_Sig_Path		(ADR_V_SH4_BASE + ADR_V_SIG_PATH)	//	Video Signal Path Register

#define	pV_Pll			(ADR_V_CPU_BASE + ADR_V_PLL)		//	V and PLL
#define	pV_R_Gain		(ADR_V_CPU_BASE + ADR_V_RGAIN)		//	R Gain
#define	pV_G_Gain		(ADR_V_CPU_BASE + ADR_V_GGAIN)		//	G Gain
#define	pV_B_Gain		(ADR_V_CPU_BASE + ADR_V_BGAIN)		//	B Gain
#define	pV_G_Cntrl1		(ADR_V_CPU_BASE + ADR_V_GCNTRL1)	//	General Control 1
#define	pV_G_Clock		(ADR_V_CPU_BASE + ADR_V_CLOCK)		//	Clock Generator Control
#define	pV_Vco			(ADR_V_CPU_BASE + ADR_V_VCO)		//	VCO


//////////////////////////////
//	キャプチャデータ		//
//////////////////////////////
#define	VIDEO_PATH_LOG			"/at0/log/capture"			//	キャプチャデータ保存先
#define	VIDEO_PATH_CF			"/at0/log"					//	キャプチャデータ保存先
#define	MAX_FNAME				42							//	ファイル名最大長


//////////////////////////
//	ファイル命名規約	//
//////////////////////////
#define	FNAME_NOMAL				0			//	ファイル名先頭部分
#define	FNAME_NUMBER			1			//	ファイル名先頭部分+連番
#define	FNAME_DATE				2			//	ファイル名先頭部分+日時
#define	FNAME_NOMAL_V6			3			//	ファイル名先頭部分(格納先フォルダ:Capture)
#define	FNAME_NUMBER_V6			4			//	ファイル名先頭部分+連番(格納先フォルダ:Capture)
#define	FNAME_DATE_V6			5			//	ファイル名先頭部分+日時(格納先フォルダ:Capture)


//////////////////////////////////////
//	イベントメモリ名称/アドレス定義	//
//////////////////////////////////////
#define	EVENTMEM_NAME			"$TR"
#define	EM_V_BASE				1010				//	EM video使用領域 ベースアドレス
#define	EM_V_P_ID_VU			(EM_V_BASE+0)		//	プロセスID(ビデオユニット)
#define	EM_V_P_ID_RUN			(EM_V_BASE+2)		//	プロセスID(RUN)
#define	EM_V_ENABLE				(EM_V_BASE+4)		//	ビデオ入力プログラム動作中
#define	EM_V_CONS_REQ			(EM_V_BASE+6)		//	視覚センサコンソール出力開始要求(出力文字数)
#define	EM_V_CONS_SIG			(EM_V_BASE+8)		//	視覚センサコンソール出力完了シグナル番号
#define	EM_V_CONS_FIN			(EM_V_BASE+10)		//	視覚センサコンソール出力完了シグナル
#define	EM_V_CAPT_REQ			(EM_V_BASE+12)		//	ビデオキャプチャ開始要求
#define	EM_V_CAPT_AREA			(EM_V_BASE+14)		//	ビデオキャプチャ領域指定(4分割時のみ)
#define	EM_V_CAPT_SIG			(EM_V_BASE+16)		//	ビデオキャプチャ完了シグナル番号
#define	EM_V_CAPT_FIN			(EM_V_BASE+18)		//	ビデオキャプチャ完了シグナル
#define	EM_V_CAPT_STATE			(EM_V_BASE+20)		//	ビデオキャプチャ完了状態
#define	EM_V_CAPT_QUIT			(EM_V_BASE+22)		//	ビデオキャプチャ強制中断
#define	EM_V_CAPT_FNAME1		(EM_V_BASE+24)		//	ビデオキャプチャ保存ファイル名
#define	EM_V_CAPT_MNG1			(EM_V_BASE+45)		//	ビデオキャプチャ管理ファイル名
#define	EM_V_CAPT_FNAME2		(EM_V_BASE+66)		//	ビデオキャプチャ保存ファイル名
#define	EM_V_CAPT_MNG2			(EM_V_BASE+87)		//	ビデオキャプチャ管理ファイル名
#define	EM_V_CAPT_FNAME3		(EM_V_BASE+108)		//	ビデオキャプチャ保存ファイル名
#define	EM_V_CAPT_MNG3			(EM_V_BASE+129)		//	ビデオキャプチャ管理ファイル名
#define	EM_V_CAPT_FNAME4		(EM_V_BASE+150)		//	ビデオキャプチャ保存ファイル名
#define	EM_V_CAPT_MNG4			(EM_V_BASE+171)		//	ビデオキャプチャ管理ファイル名
#define	EM_V_CONS_STR			(EM_V_BASE+192)		//	視覚センサコンソール出力文字列
#define	EM_V_CONS_END			(EM_V_BASE+211)		//	最終イベントメモリ

//////////////////////////
//	ビデオ制御レジスタ	//
//////////////////////////
#define	VIDEO_CTL1_320			0x20		//	表示選択(320*240)
#define	VIDEO_CTL1_640			0x00		//	表示選択(640*480)
#define	VIDEO_CTL1_800			0x40		//	表示選択(800*600)
#define	VIDEO_CTL1_FRAME		0x08		//	枠表示あり
#define	VIDEO_CTL2_DISP_A		0x04		//	Ach 入力取り込み有
#define	VIDEO_CTL2_DISP_B		0x40		//	Bch 入力取り込み有
#define	VIDEO_CTL3_DISP_C		0x04		//	Cch 入力取り込み有
#define	VIDEO_CTL3_DISP_D		0x40		//	Dch 入力取り込み有
#define	VIDEO_CTL_AREA_MASK		0x03		//	チャネル番号マスクデータ
#define	VIDEO_CTL_AREA_A		0			//	４画面分割時の左上(エリアＡ)
#define	VIDEO_CTL_AREA_B		2			//	４画面分割時の左下(エリアＢ)
#define	VIDEO_CTL_AREA_C		1			//	４画面分割時の右上(エリアＣ)
#define	VIDEO_CTL_AREA_D		3			//	４画面分割時の右下(エリアＤ)


//////////////////////////
//	ビデオボード種別	//
//////////////////////////
#define	VIDEO_BRD_VID			0x3031		//	ビデオ入力ボード
#define	VIDEO_BRD_RGB			0x3032		//	アナログＲＧＢ入力ボード
#define	VIDEO_BRD_NEW			0x3033		//	新ビデオボード


//////////////////////////
//	リセットレジスタ	//
//////////////////////////
#define	VIDEO_RES_RESET			0x0080		//	リセット信号 ( 1:解除 / 0:ﾘｾｯﾄ )
#define	VIDEO_RES_PAL_NTSC		0x0040		//	信号種別 ( 1:PAL / 0:NTSC )


//////////////////////
//	キャプチャ制御	//
//////////////////////
#define	VIDEO_CAP_REQ			0x0080		//	VIDEOキャプチャ要求
#define	VIDEO_CAP_MOD			0x0040		//	VIDEOキャプチャモード

#define	VIDEO_CAP_WIM			0x10000000	//	WIM

//////////////////////////////////////
//	視覚センサコンソール出力文字	//
//////////////////////////////////////
#define	VIDEO_CONSOLE_ENT		0			// Enter
#define	VIDEO_CONSOLE_TRIG		1			// トリガー
#define	VIDEO_CONSOLE_ESC		2			// Escape
#define	VIDEO_CONSOLE_RIGHT		3			// 右
#define	VIDEO_CONSOLE_UP		4			// 上
#define	VIDEO_CONSOLE_DOWN		5			// 下
#define	VIDEO_CONSOLE_LEFT		6			// 左
#define	VIDEO_CONSOLE_SHIFT		7			// Shift
#define	VIDEO_CONSOLE_F1		8			// F1
#define	VIDEO_CONSOLE_F2		9			// F2
#define	VIDEO_CONSOLE_F3		10			// F3
#define	VIDEO_CONSOLE_F4		11			// F4
#define	VIDEO_CONSOLE_F5		12			// F5
#define	VIDEO_CONSOLE_F6		13			// F6
#define	VIDEO_CONSOLE_F7		14			// F7
#define	VIDEO_CONSOLE_F8		15			// F8
#define	VIDEO_CONSOLE_F9		16			// F9

#define	VIDEO_CONSOLE_PLUS_SHIFT	0x01 	//	+ Shift
#define	VIDEO_CONSOLE_WAIT		0x40		//	100ms待ち
#define	VIDEO_CONSOLE_MASK		0x87		//	マスクデータ
#define	VIDEO_CONSOLE_SEND_MAX	40			//	送信文字数上限


//////////////////////////
//	キャプチャ対象画面	//
//////////////////////////
//	レジスタ設定
#define	V_CAP_DISP_0			0x01		//	４画面分割時の右下
#define	V_CAP_DISP_1			0x02		//	４画面分割時の左下
#define	V_CAP_DISP_2			0x04		//	４画面分割時の右上
#define	V_CAP_DISP_3			0x08		//	４画面分割時の左上

//	ライブラリからの要求
#define	VIDEO_AREA_A			0x01		//	４画面分割時の左上(エリアＡ)
#define	VIDEO_AREA_B			0x02		//	４画面分割時の左下(エリアＢ)
#define	VIDEO_AREA_C			0x04		//	４画面分割時の右上(エリアＣ)
#define	VIDEO_AREA_D			0x08		//	４画面分割時の右下(エリアＤ)


//////////////////////////////
//	キャプチャデータ補正	//
//////////////////////////////
#define	V_CAP_MASK_B			0x000F			//	Bule Data Mask
#define	V_CAP_MASK_RG			0x7FF0			//	Red & Green Data Mask


//////////////////////////////////
//	画像データファイルサイズ	//
//////////////////////////////////
#define	VIDEO_CAPSIZE_HEAD		54										//	ヘッダーサイズ
#define	VIDEO_CAPSIZE_320		(VIDEO_CAPSIZE_HEAD + 320 * 240 * 2)	//	153654 byte
#define	VIDEO_CAPSIZE_640		(VIDEO_CAPSIZE_HEAD + 640 * 480 * 2)	//	614454 byte
#define	VIDEO_CAPSIZE_800		(VIDEO_CAPSIZE_HEAD + 800 * 600 * 2)	//	960054 byte
#define	VIDEO_CAPSIZE_NON		0										//	該当ナシ


//////////////////////
//	ビデオ信号経由	//
//////////////////////
#define	VIDEO_SIGNAL_THROUGH	0x0100		//	ビデオ入力ボード経由

//////////////////////////////
//	新ビデオボード設定値	//
//////////////////////////////
#define	VIDEO_VIE_ENABLE		0x80000000	//	ビデオキャプチャ機能有効無効
#define	VIDEO_VI_WEAVE			0x00100000	//	BOB/WEAVEモード
#define	VIDEO_CM_USE			0x03000000	//	キャプチャ使用
#define	VIDEO_VS_PAL			0x00000002	//	NTSC/PAL選択

#define	VIDEO_VIDEO1			0x40		//	ビデオ１
#define	VIDEO_VIDEO2			0x20		//	ビデオ２
#define	VIDEO_RGB				0x80		//	ＲＧＢ

#define	VIDEO_H_SIZE			640			//	横幅
#define	VIDEO_V_SIZE			480			//	縦幅

#define	VIDEO_GAIN_MIN			0			//	RGBゲイン値最小
#define	VIDEO_RGAIN_DEFALT		116			//	Rゲイン値デフォルト
#define	VIDEO_GGAIN_DEFALT		110			//	Gゲイン値デフォルト
#define	VIDEO_BGAIN_DEFALT		108			//	Bゲイン値デフォルト
#define	VIDEO_GAIN_MAX			255			//	RGBゲイン値最小

#define	VIDEO_SYNC_MIN			0			//	Syncパターン値最小
#define	VIDEO_SYNC_DEFALT_VGA	2			//	Syncパターン値VGAデフォルト
#define	VIDEO_SYNC_DEFALT_SVGA	16			//	Syncパターン値SVGAデフォルト
#define	VIDEO_SYNC_MAX			31			//	Syncパターン値最大

//////////////
//	NS機種	//
//////////////
#define	NS_TYPE_12				0x0000		// NS12
#define	NS_TYPE_10				0x0001		// NS10
#define	NS_TYPE_7				0x0002		// NS7
#define	NS_TYPE_8				0x0003		// NS8
#define	NS_TYPE_5				0x0004		// NS5

//////////////////////////////
//	ビデオＡＰＩ関数 復帰値	//
//////////////////////////////
//	ビデオボード装着確認(video_isAttached)
#define	VIDEO_ATC_NOT			0			//	装着されていない
#define	VIDEO_ATC_VID			1			//	ビデオ入力ボード
#define	VIDEO_ATC_RGB			2			//	アナログＲＧＢ入力ボード
#define	VIDEO_ATC_NEW			3			//	新ビデオ入力ボード
#define	VIDEO_ATC_PROH			4			//	ビデオ表示禁止


//	ビデオ入力プログラム動作確認(video_isEnable)
#define	VIDEO_ENB_GO			0x474F		//	ビデオ入力プログラム動作中(GO)
#define	VIDEO_ENB_ERR			0x0000		//	ビデオ入力プログラム停止中

//	ビデオ入力ボード初期化(video_init)
#define	VIDEO_DRV_NOT_SET		1			//	ビデオ入力ボードが装着されていません。
#define	VIDEO_DRV_NOT_RES		2			//	ビデオ入力プログラムの応答がありません。
#define	VIDEO_DRV_PAR_ERR		3			//	パラメータ異常
#define	VIDEO_DRV_ALREADY		4			//	既に使用中

//	ビデオ信号微調整設定ファイル読込(video_readSet)
//	ビデオ信号微調整設定ファイル書込(video_writeSet)
#define	VIDEO_DTL_OPEN_ERR		1			//	設定値ファイルのオープンができなかった
#define	VIDEO_DTL_RW_ERR		2			//	設定値ファイルの読込/書込に失敗した
#define	VIDEO_DTL_EXT_ERR		3			//	その他のエラー

//	ビデオフレームメモリ更新停止(video_cap_trig)
//	ビデオキャプチャデータＣＦ保存(video_cap_write)
#define	VIDEO_CAP_ER_ANIM		1			//	動画表示状態にあるため、キャプチャ動作不可
#define	VIDEO_CAP_ER_TEMP		2			//	一時保存用メモリの確保に失敗した
#define	VIDEO_CAP_ER_OPEN		3			//	ＣＦ上のファイルを書込オープンできない
#define	VIDEO_CAP_ER_WRIT		4			//	ＣＦ上のファイルを書き込めない（容量オーバー？）
#define	VIDEO_CAP_ER_ETC		5			//	その他のエラー(EMアクセス異常、パラメータ異常等)
#define	VIDEO_CAP_ER_PART		6			//	ＣＦ空き容量が無いが一部キャプチャ処理を行なう

//	ビデオキャプチャデータＣＦ保存確認(video_cap_writeStatus)
#define	VIDEO_CAP_WRITE_CONT	0			//	未完了
#define	VIDEO_CAP_WRITE_CMPL	1			//	書込完了：正常
#define	VIDEO_CAP_WRITE_ERRO	2			//	書込完了：異常

//	その他
#define	VIDEO_END				0			//	正常終了
#define	VIDEO_ABEND				1			//	異常終了


//////////////////////////////////////
//	ビデオＡＰＩ関数 構造体 設定値	//
//////////////////////////////////////
//////////////////////////
//	信号種別			//
//////////////////////////
#define	VIDEO_SIG_NTSC			0			//	信号種別 ( NTSC )
#define	VIDEO_SIG_PAL			1			//	信号種別 ( PAL )
#define	VIDEO_SIG_SECAM			2			//	信号種別 ( SECAM )
#define	VIDEO_SIG_MESECAM		3			//	信号種別 ( MESECAM )


//////////////////////
//	表示領域サイズ	//
//////////////////////
#define	VIDEO_DSPLAY_320		0			//	320 * 240
#define	VIDEO_DSPLAY_640		1			//	640 * 480
#define	VIDEO_DSPLAY_800		2			//	800 * 600


//////////////////////////
//	表示領域左上座標	//
//////////////////////////
#define	VIDEO_DSP_X_MASK		0x01FF		//	左上Ｘ座標(ﾏｽｸﾃﾞｰﾀ)
#define	VIDEO_DSP_X_MIN			0			//	左上Ｘ座標(Min)
#define	VIDEO_DSP_X_MAX_320		480			//	左上Ｘ座標(Max:320*240)
#define	VIDEO_DSP_X_MAX_640		160			//	左上Ｘ座標(Max:640*480)
#define	VIDEO_DSP_X_MAX_800		0			//	左上Ｘ座標(Max:800*600)
#define	VIDEO_DSP_Y_MASK		0x01FF		//	左上Ｙ座標(ﾏｽｸﾃﾞｰﾀ)
#define	VIDEO_DSP_Y_MIN			0			//	左上Ｙ座標(Min)
#define	VIDEO_DSP_Y_MAX_320		360			//	左上Ｙ座標(Max:320*240)
#define	VIDEO_DSP_Y_MAX_640		120			//	左上Ｙ座標(Max:640*480)
#define	VIDEO_DSP_Y_MAX_800		0			//	左上Ｙ座標(Max:800*600)


//////////////////////////
//	取り出し開始位置	//
//////////////////////////
#define	VIDEO_CAP_SIGN_X		0x0080		//	Ｘ座標符号
#define	VIDEO_CAP_MASK_X		0x007F		//	Ｘ座標符号
#define	VIDEO_CAP_SIGN_Y		0x0020		//	Ｙ座標符号
#define	VIDEO_CAP_MASK_Y		0x001F		//	Ｙ座標符号
#define	VIDEO_CAP_X_MAX			127			//	Ｘ座標Max
#define	VIDEO_CAP_X_MIN			-64			//	Ｘ座標Min
#define	VIDEO_CAP_Y_MAX			31			//	Ｙ座標Max
#define	VIDEO_CAP_Y_MIN			-5			//	Ｙ座標Min


//////////////////////
//	スペース座標	//
//////////////////////
#define	VIDEO_SPC_Y_MASK		0x03FF		//	Ｙ座標(ﾏｽｸﾃﾞｰﾀ)
#define	VIDEO_SPC_Y_MAX_320		239			//	Ｙ座標(Max:320*240)
#define	VIDEO_SPC_Y_MAX_640		479			//	Ｙ座標(Max:640*480)
#define	VIDEO_SPC_Y_MAX_800		599			//	Ｙ座標(Max:800*600)


//////////////////////////
//	入力チャネル指定	//
//////////////////////////
#define	VIDEO_INPUT_A_CH		1			//	Ach
#define	VIDEO_INPUT_B_CH		2			//	Bch
#define	VIDEO_INPUT_C_CH		3			//	Cch
#define	VIDEO_INPUT_D_CH		4			//	Dch


//////////////
//	輝度	//
//////////////
#define	VIDEO_INTENCITY_MASK	0x001F		//	マスクデータ
#define	VIDEO_INTENCITY_SIGN	0x0020		//	符号ビット
#define	VIDEO_INTENCITY_MAX		31			//	最大値
#define	VIDEO_INTENCITY_MIN		-32			//	最小値


//////////////
//	明るさ	//
//////////////
#define	VIDEO_BRIGHT_MASK		0x003F	//	マスクデータ
#define	VIDEO_BRIGHT_SIGN		0x0040		//	符号ビット
#define	VIDEO_BRIGHT_MAX		63			//	最大値
#define	VIDEO_BRIGHT_MIN		-64			//	最小値


//////////////////
//	色の濃さ	//
//////////////////
#define	VIDEO_DENSITY_MASK		0x000F		//	マスクデータ
#define	VIDEO_DENSITY_SIGN		0x0010		//	符号ビット
#define	VIDEO_DENSITY_MAX		15			//	最大値
#define	VIDEO_DENSITY_MIN		-16			//	最小値


//////////////
//	色合い	//
//////////////
#define	VIDEO_CLEARITY_MASK		0x007F		//	マスクデータ
#define	VIDEO_CLEARITY_SIGN		0x0080		//	符号ビット
#define	VIDEO_CLEARITY_MAX		127			//	最大値
#define	VIDEO_CLEARITY_MIN		-128		//	最小値


//////////////
//	輪郭	//
//////////////
#define	VIDEO_OUTLINE			0x4000		//	輪郭強調

//////////////////////////
//キャプチャエリア指定	//
//////////////////////////
#define	VIDEO_CAP_AREA_A		0			//	４画面分割時の左上(エリアＡ)
#define	VIDEO_CAP_AREA_B		1			//	４画面分割時の左下(エリアＢ)
#define	VIDEO_CAP_AREA_C		2			//	４画面分割時の右上(エリアＣ)
#define	VIDEO_CAP_AREA_D		3			//	４画面分割時の右下(エリアＤ)

//////////////////////////////////////////////////
//	ビデオキャプチャ画像データ保存処理 構造体	//
//////////////////////////////////////////////////
#pragma pack(push,1)
typedef struct _VideoSave {
	FILE	*fp;				//	BMPファイルポインタ
	char	*pbBmpArea;			//	BMPファイル書き込みデータ
	long	lCapNum;			//	キャプチャデータ読み出し回数
	long	lFsize;				//	ファイルサイズ
	long	lWide;				//	幅
	long	lHight;				//	高さ(負の値)
	char	bFname[MAX_FNAME];	//	書き込みファイル名
	char	bFullPath[64];		//	書き込みファイルフルパス
	u_int16	sPos[4];			//	取り込み位置番号
	u_int16	sPicNum;			//	取り込み総数
	u_int16	sPicPos;			//	取り込み番目
} VIDEO_SAVE;
typedef VIDEO_SAVE *P_VIDEO_SAVE;
#pragma pack(pop)


//////////////////////////////////////////////////////
//	ビデオキャプチャ画像データ管理ファイル 構造体	//
//////////////////////////////////////////////////////
#pragma pack(push,1)
typedef struct _VideoMngHead {
	long	lNum;				//	ファイル個数
//	long	lMostOld;			//	最古ファイル番号(001～999)
//	long	lMostNew;			//	最新ファイル番号(001～999)
} VIDEO_MNG_HEAD;
typedef VIDEO_MNG_HEAD *P_VIDEO_MNG_HEAD;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _VideoMngData {
	long	lSize;				//	ファイル容量
	char	bFname[MAX_FNAME];	//	ファイル名
	char	bRsv[2];			//	バウンダリ補正
} VIDEO_MNG_DATA;
typedef VIDEO_MNG_DATA *P_VIDEO_MNG_DATA;
#pragma pack(pop)

#endif


//////////////////////////////////
//	BMPファイル ヘッダ構造体	//
//////////////////////////////////
#pragma pack(push,1)
typedef struct _VideoBmpHead {
	char	bShikibetu[2];		//	識別子("BM"固定)
	char	lFileSize[4];			//	ファイルサイズ
	char	bRsv1[4];			//	予約1
	char	lImgOffset[4];			//	イメージデータのオフセット(54固定)
	char	lInfoHead[4];			//	情報ヘッダサイズ(40固定)
	char	lWide[4];				//	幅
	char	lHight[4];				//	高さ(負の値)
	char	sPlain[2];				//	プレーン数(1固定)
	char	sPix_Bit[2];			//	1ピクセルあたりのビット数(16固定)
	char	lPress[4];				//	圧縮形式(0固定)
	char	lImgSize[4];			//	イメージのサイズ(ファイルサイズ-54)
	char	lKaizo_X[4];			//	X方向の解像度(0固定)
	char	lKaizo_Y[4];			//	Y方向の解像度(0固定)
	char	lPalette[4];			//	パレットの数(0固定)
	char	lInp_Palette[4];		//	重要なパレットの数(0固定)
} VIDEO_BMP_HEAD;
typedef VIDEO_BMP_HEAD *P_VIDEO_BMP_HEAD;
#pragma pack(pop)

