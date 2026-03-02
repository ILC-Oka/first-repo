// bitblt_gray_bitmap.hpp
///	@file
///	@brief	グレースケールビットマップをBitBLTします
///	@author	TAKAHASHI Daisuke (OMRON HMI)


#pragma once

#if defined(_OS9000)
//#include "maui_dummy.h"
//#include <stddef.h>
#elif defined(_WIN32)
#	include "_typedef_for_win.hpp"
#endif
extern int X_WIDTH; //36    //header->char_width*num_of_chars/2
extern int Y_HEIGHT; //21   //header->char_height
extern GFX_PIXEL **g_pixmem_store; //[Y_HEIGHT][X_WIDTH] = {0};

#include "draw_map.hpp"
//#include "gservice.h"

struct XPoints_dmy{
	short x, y;
};
extern void DrawPointWithColor(void* agswin, int x, int y, unsigned long foreground);//[NSV3 Porting]
extern void DrawPixmap(void* agswin, int x, int y, u_int32 **color, unsigned int X_WIDTH, unsigned int Y_HEIGHT); // [NSV3 Porting]

#if defined (_OS9000)
#	if defined (NS5)
///	フォーマットが RGB565 のピクセル1つを表す型 (NS5用)
union MY_RGB565_PIXEL{
	unsigned short pixel;
	struct{
		unsigned		red		:5;	///< 赤成分
		unsigned		green	:6;	///< 緑成分
		unsigned		blue	:5;	///< 青成分
	} rgb;
};
#	else
///	フォーマットが RGB555 のピクセル1つを表す型 (NS8,Win32用)
union MY_RGB555_PIXEL{
	unsigned short pixel;
	struct{
		unsigned 		dummy	:1;	///< 未使用ビット
		unsigned 		red		:5;	///< 赤成分
		unsigned 		green	:5;	///< 緑成分
		unsigned 		blue	:5;	///< 青成分
	} rgb;
};
#	endif
#endif

#if defined (_WIN32)
	///	4ビット/ピクセル ドローマップにおいて、指定のピクセルを含むGFX_PIXELのアドレスを求める (Win32用)
	static inline const GFX_PIXEL* get_4bpp_pixel_address (
		const u_char* pixmem_head,
		size_t bytes_per_line,
		GFX_DIMEN x,
		GFX_DIMEN y )
	{
		return reinterpret_cast<const GFX_PIXEL*>(
				pixmem_head + bytes_per_line*y
			)  + (x>>3); 
	}

	/// 4bitグレースケールビットマップにおいて、指定の点の階調値を求めます (Win32用)
	static inline unsigned long get_pixel_value_at_4bit_gray (
		const u_char* pixmem_head,
		size_t bytes_per_line,
		GFX_DIMEN x,
		GFX_DIMEN y )
	{
		// ピクセル値を取り出す
		// 最後の /2 は、2ピクセルで1バイトであるため
		union PIXEL_VALUE {
			unsigned char value;
			struct{
	#if defined(_OS9000)
				unsigned odd  :4;	// x座標奇数の階調値
				unsigned even :4;	// x座標偶数の階調値
	#elif defined(_WIN32)
				unsigned even :4;	// x座標偶数の階調値
				unsigned odd  :4;	// x座標奇数の階調値
	#endif
			} eachvalue;
		} value;
		value.value = *(pixmem_head + bytes_per_line*y + x/2);
		// x座標が偶数ならば上位の4ビットを、奇数ならば下位の4ビットを返す
		return static_cast<unsigned long>( (x&1) ? (value.eachvalue.odd) : (value.eachvalue.even) );
	}
#endif

#if defined (_OS9000)
	///	背景色とテキスト色をもとに、中間色処理用のカラーテーブルを作成します
#if 0
	inline void create_color_conversion_table ( GFX_PIXEL text_color, GFX_PIXEL back_color, GFX_PIXEL table[256] )
	{
		// 16階調を32階調に拡張するとき、以下のテーブルに従った階調にします。
		// これは明るい方の階調を細かく表現可能とすることで、
		// 見た目の滑らかさを向上させるためです。
		const long cc32[16] = {0,4,11,16,19,21,22,23,24,25,26,27,28,29,30,31};

#if defined (NS5)
		MY_RGB565_PIXEL src_color;   src_color.pixel  = static_cast<unsigned short>(text_color);
		MY_RGB565_PIXEL src_bcolor;  src_bcolor.pixel = static_cast<unsigned short>(back_color);
#else
		MY_RGB555_PIXEL src_color;   src_color.pixel  = static_cast<unsigned short>(text_color);
		MY_RGB555_PIXEL src_bcolor;  src_bcolor.pixel = static_cast<unsigned short>(back_color);
#endif	//#if defined (NS5)

		GFX_PIXEL table_high[16];
		GFX_PIXEL table_low[16];
//		int gradation_size = (back_color - text_color)/16;
//		printf("\n text_color = %X \t back_color = %X",text_color,back_color);
		for(int i=0; i<16; ++i)
		{
#if defined (NS5)
			//NS5ではRGB565に拡張し、さらに16ビットの上下バイトを入れ替える必要がある
			table_low[i] =
					( ( (static_cast<unsigned long>(src_bcolor.rgb.red  )*(31L-cc32[i]) +
									static_cast<unsigned long>(src_color.rgb.red   *cc32[i]) )  / 31L )  << 11 ) |
					( ( (static_cast<unsigned long>(src_bcolor.rgb.green)*(31L-cc32[i]) +
									static_cast<unsigned long>(src_color.rgb.green *cc32[i]) )  / 31L )  <<  5 ) |
                    ( ( (static_cast<unsigned long>(src_bcolor.rgb.blue )*(31L-cc32[i]) +
									static_cast<unsigned long>(src_color.rgb.blue  *cc32[i]) )  / 31L )        );
			table_low[i] = ((table_low[i]<<8)&0xFF00) | ((table_low[i]>>8)&0x00FF);
#else
//			//それ以外のNSではRGB555に拡張し、バイトオーダーはそのままでよい
			table_low[i] =
					( ( (static_cast<unsigned long>(src_bcolor.rgb.red)*(31L-cc32[i]) +
									static_cast<unsigned long>(src_color.rgb.red   *cc32[i]) )  / 31L )  << 10 ) |
					( ( (static_cast<unsigned long>(src_bcolor.rgb.green)*(31L-cc32[i]) +
									static_cast<unsigned long>(src_color.rgb.green *cc32[i]) )  / 31L )  <<  5 ) |
                    ( ( (static_cast<unsigned long>(src_bcolor.rgb.blue)*(31L-cc32[i]) +
									static_cast<unsigned long>(src_color.rgb.blue  *cc32[i]) )  / 31L )        );
//			table_low[i] = (static_cast<unsigned char>(src_color.pixel + gradation_size*i) << 16) | (static_cast<unsigned char>(src_color.pixel + gradation_size*i) << 8) | (static_cast<unsigned char>(src_color.pixel + gradation_size*i));

#endif
			table_high[i] = table_low[i]<<16;
		}
		for(int i=0; i<16; ++i) {
			for(int j=0,k=i<<4; j<16; ++j,++k) {
#if defined (NS5)
				table[k] = table_high[j] | table_low[i];
#else
				table[k] = table_high[i] | table_low[j];
//				table[k] = table_low[j];
#endif
			}
		}
	}

#endif

	inline void create_color_conversion_table ( GFX_PIXEL text_color, GFX_PIXEL back_color, GFX_PIXEL table[256] )
		{
			// 16�K����32�K���Ɋg������Ƃ��A�ȉ��̃e�[�u���ɏ]�����K���ɂ��܂��B
			// ����͖��邢���̊K�����ׂ����\���\�Ƃ��邱�ƂŁA
			// �����ڂ̊��炩�������コ���邽�߂ł��B
			const long cc32[16] = {0,4,11,16,19,21,22,23,24,25,26,27,28,29,30,31};

	#if defined (NS5)
			MY_RGB565_PIXEL src_color;   src_color.pixel  = static_cast<unsigned short>(text_color);
			MY_RGB565_PIXEL src_bcolor;  src_bcolor.pixel = static_cast<unsigned short>(back_color);
	#else
			MY_RGB555_PIXEL src_color;   src_color.pixel  = static_cast<unsigned short>(text_color);
			MY_RGB555_PIXEL src_bcolor;  src_bcolor.pixel = static_cast<unsigned short>(back_color);
//====================================================
// [NSV3 Porting] defect #10117 7seg text colour swap
//====================================================
#ifdef _LINUX
			{
				unsigned short temp=src_color.rgb.red;
				src_color.rgb.red=src_color.rgb.blue;
				src_color.rgb.blue=temp;

				temp=src_bcolor.rgb.red;
				src_bcolor.rgb.red=src_bcolor.rgb.blue;
				src_bcolor.rgb.blue=temp;

			}
#endif
	
	
#endif	//#if defined (NS5)

			//printf("textcolour = %X\tbackcolour = %X\n",text_color, back_color);
			//printf("src_color.rgb.red = %X\tsrc_color.rgb.green  = %X\tsrc_color.rgb.blue = %X\n",src_color.rgb.red, src_color.rgb.green, src_color.rgb.blue);
			//printf("src_bcolor.rgb.red = %X\tsrc_bcolor.rgb.green  = %X\tsrc_bcolor.rgb.blue = %X\n",src_bcolor.rgb.red, src_bcolor.rgb.green, src_bcolor.rgb.blue);

			GFX_PIXEL table_high[16];
			GFX_PIXEL table_low[16];
			for(int i=0; i<16; ++i)
			{
	#if defined (NS5)
				//NS5�ł�RGB565�Ɋg�����A�����16�r�b�g�̏㉺�o�C�g�����ւ���K�v������
				table_low[i] =
						( ( (static_cast<unsigned long>(src_bcolor.rgb.red  )*(31L-cc32[i]) +
										static_cast<unsigned long>(src_color.rgb.red   *cc32[i]) )  / 31L )  << 11 ) |
						( ( (static_cast<unsigned long>(src_bcolor.rgb.green)*(31L-cc32[i]) +
										static_cast<unsigned long>(src_color.rgb.green *cc32[i]) )  / 31L )  <<  5 ) |
	                    ( ( (static_cast<unsigned long>(src_bcolor.rgb.blue )*(31L-cc32[i]) +
										static_cast<unsigned long>(src_color.rgb.blue  *cc32[i]) )  / 31L )        );
				table_low[i] = ((table_low[i]<<8)&0xFF00) | ((table_low[i]>>8)&0x00FF);
	#else
				//����ȊO��NS�ł�RGB555�Ɋg�����A�o�C�g�I�[�_�[�͂��̂܂܂ł悢
				table_low[i] =
						( ( (static_cast<unsigned long>(src_bcolor.rgb.red  )*(31L-cc32[i]) +
										static_cast<unsigned long>(src_color.rgb.red   *cc32[i]) )  / 31L )  << 10 ) |
						( ( (static_cast<unsigned long>(src_bcolor.rgb.green)*(31L-cc32[i]) +
										static_cast<unsigned long>(src_color.rgb.green *cc32[i]) )  / 31L )  <<  5 ) |
	                    ( ( (static_cast<unsigned long>(src_bcolor.rgb.blue )*(31L-cc32[i]) +
										static_cast<unsigned long>(src_color.rgb.blue  *cc32[i]) )  / 31L )        );
	#endif
				//table_low[i]<<=1; // [NSV3 Porting]
				table_high[i] = table_low[i]<<16;
				//printf("table_low[%d] = %X\n",i,table_low[i]);
				//printf("table_high[%d] = %X\n",i,table_high[i]);
			}
			for(int i=0; i<16; ++i) {
				for(int j=0,k=i<<4; j<16; ++j,++k) {
	#if defined (NS5)
					table[k] = table_high[j] | table_low[i];
	#else
					table[k] = table_high[i] | table_low[j];
	#endif
					//printf("\ntable[%d] = %X ",k,table[k]);
				}
			}
		}


#define COLOR_SHIFT(color) (((color&0xFF0000)>>19)<<10) | (((color&0xFF00)>>11)<<5) | ((color&0xFF)>>3)
#define COLOR_RESHIFT(color) (((color&0x7C00)<<9) | ((color&0x3E0)<<6) | ((color&0x1F)<<3))


	///	@note	srcは1ピクセル4ビットのグレースケールビットマップ、<!--
	///		-->dstはRGB555でビッグエンディアンでなければなりません。
	///	@note	srcx, dstx, width は偶数でなければならない
	inline bool bit_blt_4bit_gray_bitmap(
		const GFX_DMAP *dst,		///< [in]	描画先ドローマップ
		const u_char *src_pixmem,	///< [in]	16階調ビットマップデータが入っているアドレス @note 1ピクセル4ビット、1バイトに2ピクセルのデータを含み、上位4ビットが左側のピクセルの階調値、下位4ビットが右側のピクセルの階調値でなければなりません。
		unsigned long src_bytes_per_line,	///< [in]	src_pixmem が1ライン何バイトで構成されているか
		unsigned long src_num_lines,		///< [in]	src_pixmem のライン数
		GFX_PIXEL text_color,		///< [in]	テキスト色
		GFX_PIXEL back_color,		///< [in]	背景色
		GFX_DIMEN dstx,				///< [in]	転送先の左上の x 座標
		GFX_DIMEN dsty,				///< [in]	転送先の左上の y 座標
		GFX_DIMEN srcx,				///< [in]	転送元の左上の x 座標
		GFX_DIMEN srcy,				///< [in]	転送元の左上の y 座標
		GFX_DIMEN width,			///< [in]	転送する矩形の幅
		GFX_DIMEN height,			///< [in]	転送する矩形の高さ
		GFX_DIMEN dst_x,			//[NSV3 Porting]: destination x
		GFX_DIMEN dst_y,			//[NSV3 Porting]: destination y
		GFX_DIMEN drawn_width,		//[NSV3 Porting]: font width
		GFX_DIMEN drawn_height,		//[NSV3 Porting]: font height
		DRW_CONTEXT_ID dst_drwctx,	//[NSV3 Porting]: GC
		bool transparent_back = false,	///< [in]	背景色を透過する場合は true にします
		bool disable_precise_tranparent = false,	///< [in] true にすると、背景色透過の判定を慎重に行います。 false にすると、2ピクセル単位で2ピクセルとも背景色のときは透過されますが、どちらかのピクセルが背景色でない場合は2ピクセルとも透過されません。 false を指定した方が高速です。
		const GFX_DMAP *dummy = NULL	///< [in]	Win32版とインタフェース互換とするためのダミー引数。常に NULL を指定します。
	)
	{
		//printf("\nDEBUG ------ dstx = %d \t dsty = %d \t width = %d \t height = %d \t srcx = %d \t srcy = %d\n",dstx, dsty, width, height, srcx, srcy);

		//前回のこの関数で呼ばれたときの色情報
		static GFX_PIXEL prev_text_color = 0xFFFFFFFF,   prev_back_color = 0xFFFFFFFF;
		static GFX_PIXEL colors[256];
		//前回と違う色でこの関数が呼ばれた場合は色を再計算する
		if( text_color != prev_text_color  ||  back_color != prev_back_color ) {
#if defined (NS5)
			create_color_conversion_table(
				((text_color>>8)&0x000000FF) | ((text_color<<8)&0x0000FF00),
				((back_color>>8)&0x000000FF) | ((back_color<<8)&0x0000FF00),
				colors);
#else
			//printf("SHIFT----\ttext_colour = %d \t back_colour = %d\ts_text = %d\ts_back = %d\n", text_color, back_color, COLOR_SHIFT(text_color), COLOR_SHIFT(back_color));
			create_color_conversion_table((COLOR_SHIFT(text_color))<<1,/*50736*/(COLOR_SHIFT(back_color))<<1,colors); // [NSV3 Porting]: Currently hardcoded for 25368 value (which is <<1)
#endif
		}
		prev_text_color = text_color;
		prev_back_color = back_color;

		GFX_PIXEL* p_dst_line_start_address	= dst->pixmem+((dst->line_size>>2)*dsty)+(dstx>>1);
		const u_char* p_src_line_start_address	= src_pixmem+src_bytes_per_line*srcy+(srcx>>1);

		//for(GFX_DIMEN row=0;  row< height  &&  dsty+row < dst->height;  ++row) {
		//for(GFX_DIMEN row=dsty;  row< (dsty + height)  &&  dsty+row < dst->height;  ++row) { // [NSV3 Porting]: Worked for other size
		for(GFX_DIMEN row=dsty;  row< (dsty + height)  &&  row < dst->height;  ++row) { // [NSV3 Porting]: 200x336 size n for other size
			//行の先頭アドレスを求める
			GFX_PIXEL* p_dst_pixel_set = p_dst_line_start_address;
			const u_char*    p_src_pixel_set = p_src_line_start_address;

			//2ピクセルずつ処理する
			bool nonzero_pixel_already_appeared = disable_precise_tranparent;
			//for(GFX_DIMEN col=1;  col<width  &&  col < dst->width-dstx-1; col+=1 ) {
			//for(GFX_DIMEN col=0;  col<width  &&  col < dst->width-dstx-1; col+=2 ) {
			//for(GFX_DIMEN col=dstx;  col<(dstx + width)  &&  col < dst->width-dstx-1; col+=2 ) { // [NSV3 Porting]: Worked for other size
			for(GFX_DIMEN col=dstx;  col<(dstx + width)  &&  col < dst->width-1; col+=2 ) { // [NSV3 Porting]: 128x216
				//printf("\nrow = %d \t col = %d", row, col);
//				XPoints_dmy *points = (XPoints_dmy*)malloc(sizeof(XPoints_dmy));
				int x=0,y=0;				//[NSV3 Porting] ; to have drawing points (x,y)
				x = dstx%width > 0 ? dst_x+col+(dstx-1):dst_x+col+dstx;
				y = dst_y+dsty+row-drawn_height;
				//printf("\nx = %d \t y = %d", x, y);
				//printf("\np_src_pixel_set = %X", *p_src_pixel_set);
				if ( transparent_back )					//[NSV3 Porting]
				{
					if( *p_src_pixel_set != 0 ) {
						//2ピクセルのうち、左側のピクセルが0でなければそのまま描画
						if ( nonzero_pixel_already_appeared  || ((*p_src_pixel_set) & 0x0F)  != 0 ) {
							//*p_dst_pixel_set = colors[*p_src_pixel_set];
							g_pixmem_store[row%Y_HEIGHT][col/2] = colors[*p_src_pixel_set];
							//printf("\n\t------------- color-1 : %X",*p_dst_pixel_set);
							//printf("\n\t------------- color-1 : %X",g_pixmem_store[row%Y_HEIGHT][col/2]);
						} else {	//左側が0の場合は、既に描画済みのピクセルを上書きしないように描画
#if defined (NS5)
                            *p_dst_pixel_set &= 0xFFFF0000;
							*p_dst_pixel_set |= (colors[*p_src_pixel_set] & 0x0000FFFF );
#else
							//*p_dst_pixel_set &= 0x0000FFFF;
							g_pixmem_store[row%Y_HEIGHT][col/2] &= 0x0000FFFF;
							//*p_dst_pixel_set |= (colors[*p_src_pixel_set] & 0xFFFF0000 );
							g_pixmem_store[row%Y_HEIGHT][col/2] |= (colors[*p_src_pixel_set] & 0xFFFF0000 );
							//printf("\n\t------------- color-2 : %X",*p_dst_pixel_set);
							//printf("\n\t------------- color-2 : %X",g_pixmem_store[row%Y_HEIGHT][col/2]);
#endif
						}
						nonzero_pixel_already_appeared = true;
					}
					//printf("\n\t------------- color-4 : %X",*p_dst_pixel_set);
				} else {
					//*p_dst_pixel_set = colors[*p_src_pixel_set];
					g_pixmem_store[row%Y_HEIGHT][col/2] = colors[*p_src_pixel_set];
					//printf("\n\t------------- color-3 : %X",*p_dst_pixel_set);
					//printf("\n\t------------- color-3 : %X",g_pixmem_store[row%Y_HEIGHT][col/2]);
				}

//				DrawPointWithColor(dst_drwctx, x, y, colors[*p_src_pixel_set]);		//[NSV3 Porting]: to draw point (x,y) with color
				//printf("RESHIFT----\tcolour = %d \t re_colour = %d\n", *p_dst_pixel_set >> 16, COLOR_RESHIFT(*p_dst_pixel_set >> 16));
				//DrawPointWithColor(dst_drwctx, x, y, COLOR_RESHIFT(*p_dst_pixel_set >> 16));
				//DrawPointWithColor(dst_drwctx, x+1, y, COLOR_RESHIFT(*p_dst_pixel_set & 0xFFFF));
				//++p_dst_pixel_set;
				++p_src_pixel_set;
			}
			p_dst_line_start_address += (dst->line_size>>2);
			p_src_line_start_address +=  src_bytes_per_line;
		}
		return true;
	}
#elif defined (_WIN32)// #if defined(_OS9000)
	inline bool bit_blt_4bit_gray_bitmap(
		HDC dstdc,              		///< [in]	描画先ドローマップ
		const u_char *src_pixmem,		///< [in]	16階調ビットマップデータが入っているアドレス @note 1ピクセル4ビット、1バイトに2ピクセルのデータを含み、上位4ビットが左側のピクセルの階調値、下位4ビットが右側のピクセルの階調値でなければなりません。
		size_t src_bytes_per_line,      ///< [in]	src_pixmem が1ライン何バイトで構成されているか
		size_t src_num_lines,           ///< [in]	src_pixmem のライン数
		GFX_PIXEL text_color,           ///< [in]	テキスト色
		GFX_PIXEL back_color,           ///< [in]	背景色
		GFX_DIMEN dstx,                 ///< [in]	転送先の左上の x 座標
		GFX_DIMEN dsty,                 ///< [in]	転送先の左上の y 座標
		GFX_DIMEN srcx,                 ///< [in]	転送元の左上の x 座標
		GFX_DIMEN srcy,                 ///< [in]	転送元の左上の y 座標
		GFX_DIMEN width,                ///< [in]	転送する矩形の幅
		GFX_DIMEN height,               ///< [in]	転送する矩形の高さ
		bool transparent_back = false,  ///< [in]	背景色を透過する場合は true にします
		bool disable_precise_tranparent = false,	///< [in] Win32版では無視され、常に true 相当の動作となります
		HDC maskdc = NULL				///< [in]	マスクビットマップを描画させるデバイスコンテキスト。マスクビットマップが必要ない場合には NULL を指定します
	)
	{
		//前回のこの関数で呼ばれたときの色情報
		static GFX_PIXEL prev_text_color = 0xFFFFFFFF,   prev_back_color = 0xFFFFFFFF;
		static GFX_PIXEL colors[16+8];
		//前回と違う色でこの関数が呼ばれた場合は色を再計算する
		if( text_color != prev_text_color  ||  back_color != prev_back_color ) {
			unsigned int src_text_red   = GetRValue(text_color);
			unsigned int src_text_green = GetGValue(text_color);
			unsigned int src_text_blue  = GetBValue(text_color);
			unsigned int src_back_red   = GetRValue(back_color);
			unsigned int src_back_green = GetGValue(back_color);
			unsigned int src_back_blue  = GetBValue(back_color);
			const long cc[16] = {0,4,11,16,19,21,22,23,24,25,26,27,28,29,30,31};
			for(int i=0; i<16; ++i) {
				colors[i] = RGB(
					( src_back_red  *(31-cc[i]) + src_text_red  *cc[i] ) / 31,
					( src_back_green*(31-cc[i]) + src_text_green*cc[i] ) / 31,
					( src_back_blue *(31-cc[i]) + src_text_blue *cc[i] ) / 31 );
			}
			colors[16]=colors[17]=colors[18]=colors[19]=colors[20]=colors[21]=colors[22]=colors[23]=colors[15];
		}
		prev_text_color = text_color;
		prev_back_color = back_color;

		for(GFX_DIMEN row=0;  row< height; ++row) {
			for(GFX_DIMEN col=0; col< width; ++col) {
				// ソースドローマップの4バイト境界から8ピクセル連続して15が続く場合はまとめて描画する
				if ( ((srcx+col)&0x7)==0 && *get_4bpp_pixel_address(src_pixmem,src_bytes_per_line,srcx+col,srcy+row)==0xFFFFFFFF )
				{
					SetPixel(dstdc, dstx+col,   dsty+row, text_color);	SetPixel(dstdc, dstx+col+1, dsty+row, text_color);
					SetPixel(dstdc, dstx+col+2, dsty+row, text_color);	SetPixel(dstdc, dstx+col+3, dsty+row, text_color);
					SetPixel(dstdc, dstx+col+4, dsty+row, text_color);	SetPixel(dstdc, dstx+col+5, dsty+row, text_color);
					SetPixel(dstdc, dstx+col+6, dsty+row, text_color);	SetPixel(dstdc, dstx+col+7, dsty+row, text_color);
					if(maskdc){
						SetPixel(maskdc, dstx+col,   dsty+row, 0xFFFFFF);	SetPixel(maskdc, dstx+col+1, dsty+row, 0xFFFFFF);
						SetPixel(maskdc, dstx+col+2, dsty+row, 0xFFFFFF);	SetPixel(maskdc, dstx+col+3, dsty+row, 0xFFFFFF);
						SetPixel(maskdc, dstx+col+4, dsty+row, 0xFFFFFF);	SetPixel(maskdc, dstx+col+5, dsty+row, 0xFFFFFF);
						SetPixel(maskdc, dstx+col+6, dsty+row, 0xFFFFFF);	SetPixel(maskdc, dstx+col+7, dsty+row, 0xFFFFFF);
					}
					col+=7; //8ピクセル一気に描いたので、7ピクセル余分に先送りする
				} else {
					//描画元の階調値(0--15)を求める。
					unsigned long src_alpha = get_pixel_value_at_4bit_gray ( src_pixmem, src_bytes_per_line, srcx+col, srcy+row );
					//描画先の階調値と合成する
					if(!(transparent_back && src_alpha==0))
					{
						SetPixel(dstdc, dstx+col, dsty+row, colors[src_alpha]);
						if(maskdc){
							SetPixel(maskdc, dstx+col, dsty+row, src_alpha==0?0:0xFFFFFF );
						}
					}
				}

			}
		}
		return true;
	}
#endif
