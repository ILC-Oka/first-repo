//--------------------------------------------------//
//	ビデオＡＰＩ関数ヘッダーファイル(Video_API.h)	//
//--------------------------------------------------//
//	Create	| 2001.07.10 |	Y.Hirakui(F-BSC)		//
//--------------------------------------------------------------//
//			| 2001.08.10 |	K.Mogami (OSK)						//
//			|			 |	cax,cayの範囲変更(HW仕様書誤記)		//
//			|			 |	spyの説明追記						//
//--------------------------------------------------------------//

//////////////////////////////
//	ビデオＡＰＩ関数 構造体	//
//////////////////////////////
#pragma pack(push,1)
typedef struct _VideoCapt {
//	初期設定値
	int	ntscPal;				//	信号種別(0:NTSC, 1:PAL, (2:SECAM, 3:MESECAM, ...) )
	int	display;				//	ビデオ表示の表示有無(0:非表示, !0:表示)

	int	size;					//	表示領域サイズの指定(0:320x240, 1:640x480, 2:800x600)
	int	frame;					//	表示枠の有無(0:なし, !0:あり)
	int	frameCol;				//	表示枠色(0:黒, 1:赤, 2:緑, 3:黄, 4:青, 5:紫, 6:水色, 7:白)

	int	stx;					//	表示領域の左上座標Ｘ軸方向(0-159)
	int	sty;					//	表示領域の左上座標Ｙ軸方向(0-119)

	int	cax[4];					//	取出開始座標Ｘ軸方向(-64-127)	[0～3]：Ach～Dch
	int	cay[4];					//	取出開始座標Ｙ軸方向(-5-31)		[0～3]：Ach～Dch
	int	spy[4];					//	スペース座標Ｙ軸方向			[0～3]：領域A～D
								//	縮小時0-239,1画面時0-479(0で全てスペースになる)

//	入力chと有効無効(～0:無効, 1:Ach, 2:Bch, 3:Cch, 4:Dch, 5～:無効)
	int	areaL_Upper;			//	４分割表示時の左上(領域A) or 分割なし時の入力Ch
	int	areaL_Lower;			//	４分割表示時の左下(領域B)の入力Ch
	int	areaR_Upper;			//	４分割表示時の右上(領域C)の入力Ch
	int	areaR_Lower;			//	４分割表示時の右下(領域D)の入力Ch

//	ビデオ信号の微調整
	int	intencity;				//	輝度
	int	bright;					//	明るさ
	int	density;				//	色の濃さ
	int	clearity;				//	色合い

} VIDEO_CAPT;
typedef VIDEO_CAPT *P_VIDEO_CAPT;
#pragma pack(pop)

//	プロトタイプ宣言
int		video_init( int, P_VIDEO_CAPT );
int		video_init_disp( P_VIDEO_CAPT );
int		video_refresh( int );
int		video_readSet( P_VIDEO_CAPT );
int		video_get_disp( P_VIDEO_CAPT );
void	video_get_contrast( P_VIDEO_CAPT );
int		video_get_contrast_sub( unsigned short *, unsigned short, int );
int		video_get_channel( P_VIDEO_CAPT );
int		video_get_channel_sub( int );
int		video_writeSet( P_VIDEO_CAPT );
void	video_i2a( int, char * );
int		video_contrast( P_VIDEO_CAPT );
short	video_contrast_check( P_VIDEO_CAPT );
int		video_channel( P_VIDEO_CAPT );
int		video_channel_sub( int, int, int *, unsigned char *, unsigned char * );
int		video_readRegs( P_VIDEO_CAPT );
int		video_writeRegs( P_VIDEO_CAPT );
int		video_readIO( short, short, unsigned short * );
int		video_writeIO( short, short, short );
int		video_IO_adr_chk( short, short );
int		video_cns_char( int, int );
int		video_cns_str( int, char * );
int		video_cns_sig( int );
int		video_cap_file( int, char *, int, int );
int		video_cap_fname_mng( char *, int, char *, char * );
int		video_cap_sig( int );
int		video_cap_trig( int, int, int );
int		video_cap_write( int, int );
int		video_cap_blank_chk( int, int * );
int		video_cap_blank_make( size_t , int );

int		video_isAttached( void );
int		video_isEnable( void );
int		video_through( int );
int		video_cap_writeStatus( void );
int		video_cap_quit( void );
size_t	video_cap_fileSize( void );
int		video_object( int );


