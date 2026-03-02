// ビデオ用ヘッダファイル暫定版

#ifndef SUCCESS
#define SUCCESS 0
#endif

#define VIDEO_CONSOLE_ENT		0
#define VIDEO_CONSOLE_TRIG		1
#define VIDEO_CONSOLE_ESC		2
#define VIDEO_CONSOLE_RIGHT		3
#define VIDEO_CONSOLE_UP		4
#define VIDEO_CONSOLE_DOWN		5
#define VIDEO_CONSOLE_LEFT		6
#define VIDEO_CONSOLE_SHIFT		0x80

#define VIDEO_CAP_AREA_A		0		//４画面分割時の左上(エリアＡ)
#define VIDEO_CAP_AREA_B		1		//４画面分割時の左下(エリアＢ)
#define VIDEO_CAP_AREA_C		2		//４画面分割時の右上(エリアＣ)
#define VIDEO_CAP_AREA_D		3		//４画面分割時の右下(エリアＤ)

#define VIDEO_CAPSIZE_800		(54+800*600*2)	/* 960054 */
#define VIDEO_CAPSIZE_600		(54+640*480*2)	/* 614454 */
#define VIDEO_CAPSIZE_320		(54+320*240*2)	/* 153654 */

#define VIDEO_ATC_NOT			0		//装着されていない
#define VIDEO_ATC_VID			1		//ビデオ入力ボード
#define VIDEO_ATC_RGB			2		//アナログＲＧＢ入力ボード

#define VIDEO_DRV_NOT			1		//ビデオ入力ボードが装着されていません。
#define VIDEO_DRV_NOT			2		//ビデオ入力プログラムの応答がありません。
#define VIDEO_DRV_NOT			3		//パラメータ異常

#define VIDEO_CAP_ER_ANIM		1		//動画表示状態にあるため、キャプチャ動作不可
#define VIDEO_CAP_ER_TEMP		2		//一時保存用メモリの確保に失敗した
#define VIDEO_CAP_ER_OPEN		3		//ＣＦ上のファイルを書込オープンできない
#define VIDEO_CAP_ER_WRIT		4		//ＣＦ上のファイルを書き込めない（容量オーバー？）

#define VIDEO_CAP_WRITE_CONT	0		//未完了
#define VIDEO_CAP_WRITE_CMPL	1		//書込完了：正常
#define VIDEO_CAP_WRITE_ERRO	2		//書込完了：異常


typedef struct _VIDEO_INFO {
	int	ntscPal;						//信号種別(0:NTSC, 1:PAL, (2:SECAM, 3:MESECAM, ...) )
	int	display;						//ビデオ表示の表示有無(0:非表示, !0:表示)

	int	stx;							//表示領域の左上座標Ｘ軸方向(0-159)
	int	sty;							//表示領域の左上座標Ｙ軸方向(0-119)

										//入力chと有効無効(0:無効, 1:ch1, 2:ch2, 3:ch3, 4:ch4)
	int	chA;							//４分割表示時の左上(領域A) or 分割なし時の入力Ch
	int	chB;							//４分割表示時の左下(領域B)の入力Ch
	int	chC;							//４分割表示時の右上(領域C)の入力Ch
	int	chD;							//４分割表示時の右下(領域D)の入力Ch

	int	size;							//表示領域サイズの指定(0:320x240, 1:640x480, 2:800x600)
	int	frame;							//表示枠の有無(0:なし, !0:あり)
	int	frameCol;						//表示枠色(0:黒, 1:赤, 2:緑, 3:黄, 4:青, 5:紫, 6:水色, 7:白)

										//ビデオ信号の微調整
	int contrast;						//コントラスト
	int intencity;						//輝度
	int bright;							//明るさ
	int density;						//色の濃さ
	int clearity;						//色合い
	int outline;						//輪郭
	int cax[4];							//取出開始座標Ｘ軸方向(64-127) [0～3]：領域A～D
	int cay[4];							//取出開始座標Ｙ軸方向(5-31)   [0～3]：領域A～D
	int sp[4];							//スペースライン               [0～3]：領域A～D
} VIDEO_INFO;
typedef VIDEO_INFO *PVIDEO_INFO;


//戻り値０は成功を意味する
int video_init(int reset_sw, struct VideoCapt *vid);
int video_refresh(int sw);
int video_readSet(struct VideoCapt *vid);
int video_writeSet(struct VideoCapt *vid);
int video_contrast(struct VideoCapt *vid);
int video_channel(struct VideoCapt *vid);
int video_readRegs(struct VideoCapt *vid);
int video_writeRegs(struct VideoCapt *vid);
int video_readIO(short offset,short size,short *val);
int video_writeIO(short offset,short size,short val);
int video_cns_char(int shift, int key);
int video_cns_str(int size,char *ptr);
int video_cns_sig(int signal);
int video_cap_file(int area, char *filename, int stat, int loopCnt);
int video_cap_sig(int signal);
int video_cap_trig(int sw, int area);
int video_cap_write(int area);

//戻り値０に成功以外の意味を持つ
int video_isAttached(void);
int video_isEnable(void);
int video_through(int sw)
int video_cap_writeStatus(void);
size_t video_cap_fileSize(void);

