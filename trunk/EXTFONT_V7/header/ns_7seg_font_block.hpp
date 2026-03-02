///	@file
///		@brief	ユーザ作成のグレースケールビットマップフォントに対応します（NS本体用）
///		@author	TAKAHASHI Daisuke (OMRON HMI)
///		@date	2006年1月13日

#pragma once

#if defined (_OS9000)
#include "maui_dummy.h"
//#	include <module.h>
#elif defined (_WIN32)
#	include "path_utilities.hpp"
#	include "_typedef_for_win.hpp"
#	include <io.h>
#	include <fcntl.h>
#endif

#include "os9_module_utilities.hpp"
#include "_typedef_for_win.hpp"
#include <string.h>
//#include <string>
#include <memory>
#include <utility>
using namespace std;

#include "ns_font_base.hpp"
#include "draw_map.hpp"
#include "bit_blt_gray_bitmap.hpp"
#include "bit_blt.hpp"

extern unsigned long GetForeground(void* agswin);		//[NSV3 Porting]: to get foreground
extern unsigned long GetBackground(void* agswin);		//[NSV3 Porting]: to get background

extern int X_WIDTH; //36    //header->char_width*num_of_chars/2
extern int Y_HEIGHT; //21   //header->char_height
extern GFX_PIXEL **g_pixmem_store; //[Y_HEIGHT][X_WIDTH] = {0};
extern unsigned long Trans_Color;

namespace omron_ns
{

	///	ユーザ作成の4ビットグレースケールビットマップフォント（固定サイズ）を扱うクラスです
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class seven_seg_font_block
	{
		public:
			///	フォントの種類を示す型です
			typedef font_base::font_type_t font_type_t;

			///	@brief	コンストラクタ
			///	@param	module_name		[in]	フォントデータが格納されている .7seg ファイルのパス、またはデータモジュール名
			///	@param	tmp_drawmap_	[in]	テンポラリドローマップの参照(OS9のみ)
			explicit seven_seg_font_block( const char* module_name
#if defined (_OS9000)
											,draw_map& tmp_drawmap_
#endif
										)
				: available_flag(false), src_pixmem(NULL), src_bytes_per_line(0), seg_on_info(NULL), seg_dmap_info(NULL)
				, module_header(NULL)
#if defined (_OS9000)
				, tmp_drawmap(tmp_drawmap_), disable_strict_transparent_operation(false)
#endif
			{
				error_code ec = link_module(module_name,module_header,reinterpret_cast<void*&>(header));
				if(ec!=SUCCESS) return;
				header = (file_header_t*)((void*)((char*)header + 120));  //[NSV3 Porting]
#if defined (_WIN32) | defined (_LINUX)					//[NSV3 Porting]
				inverse_byte_order_of_file_header(*header);
#endif
				GFX_CM* src_dmap_cm = reinterpret_cast<GFX_CM*>( reinterpret_cast<unsigned char*>(header)+ header->seg_dmap_offset );
#if defined (_WIN32) //| defined (_LINUX)					//[NSV3 Porting]: temp change
				*src_dmap_cm = inverse_byte_order ( *src_dmap_cm );
#endif
				src_pixmem    = reinterpret_cast<const u_char*>( src_dmap_cm + 1 );
				src_bytes_per_line = header->src_dmap_width/2;

				seg_on_info   = reinterpret_cast<unsigned long*>( reinterpret_cast<unsigned char*>(header)+header->seg_on_info_offset );
				seg_dmap_info = reinterpret_cast<seg_dmap_info_t*>( reinterpret_cast<unsigned char*>(header)+header->seg_dmap_info_offset );
#if defined (_WIN32)	///@todo 偶数回目の初期化では元に戻ってしまう…現状のCX-Dの状況では起こらないけど直す？
				unsigned short char_num = header->end_char - header->start_char + 1;
				{for(unsigned short i=0; i<char_num; ++i) {
					seg_on_info[i] = inverse_byte_order((u_int32)seg_on_info[i]);
				}}
				{for(unsigned short i=0; i<header->seg_num; ++i) {
					inverse_byte_order_of_seg_dmap_info(seg_dmap_info[i]);
				}}
#endif
#if defined (_OS9000)
				disable_strict_transparent_operation = (header->draw_method & 0x0001);
#endif
				available_flag = true;
			}
			///	デストラクタ
			~seven_seg_font_block()
			{
				if(module_header!=NULL) {
#if defined (_OS9000)
					_os_unlink(module_header);
#elif defined (_WIN32)
					os9_module_directory::get_instance().unlink_module(module_header);
#endif
				}
				module_header = NULL;
			}

			///	このオブジェクトが利用可能かどうか調べます
			bool is_available() const { return available_flag; }

#if defined (_OS9000)
			///	ラスタライズします(OS9用)
			error_code rasterize (
				DRW_CONTEXT_ID drwctx,			///< [in]	描画先のドローコンテキスト
				DRW_CONTEXT_ID drwctx_mask,     ///< [in]	マスクビットマップを描画させます(Win32版のみ動作)
				GFX_DIMEN dst_x,                ///< [in]	描画先の左上の x 座標
				GFX_DIMEN dst_y,                ///< [in]	描画先の左上の y 座標
				u_int32 attrib,                 ///< [in]	描画属性(上位16ビットのうちの下位10ビットが幅，下位16ビットのうちの下位10ビットが高さ)
				const u_int16* drwstring,       ///< [in]	描画するUnicode文字列
				size_t &num_chars_to_be_drawn,  ///< [i/o]	描画する最大文字数。関数終了後は実際に描画した文字数で置き換わります。
				GFX_DIMEN &drawn_width,         ///< [i/o]	描画する幅
				GFX_DIMEN &drawn_height,        ///< [i/o]	描画する高さ
				const int16 pad_array[]         ///< [in]	パディング情報。現時点では NULL を指定してください
				) const
			{
				if(!available_flag) return EOS_UNKSVC;
				error_code ec = SUCCESS;
				// 描画コンテキストのsrcdmapを触るので、コンテキスト属性を退避しておく
				DRW_CONTEXT_PARAMS oldparam;
//				ec = drw_get_context(&oldparam, drwctx);		//[NSV3 Porting]: TBD for GC
				if (ec != SUCCESS) { return ec; }
				// ピクセル拡張テーブルの設定が足らない場合は失敗
//==============================================================================
//NSV3 Porting:: oldparam is not initialized. don't block based on their values.
//==============================================================================
#ifndef _LINUX
				if ( oldparam.exptbl_entries < 2 )  { return -1; }
#endif

				wchar_t wc, wc_prev = 0;
				unsigned long chars_processed = 0;
				int count=0;
				
				if(drawn_width==0 || drawn_height==0) {
					get_string_boundingbox(attrib,drwstring,num_chars_to_be_drawn,pad_array,drawn_width,drawn_height,false);
				}
				//tmp_drawmap.clear_dmap(drawn_width,drawn_height,oldparam.exptbl[0]);  // [NSV3 Porting]: Seg fault on TI EVM

				drawn_width = 0;
				drawn_height = header->char_height;

				GFX_DIMEN drawn_width_limit = tmp_drawmap.get_width()-header->char_width;
				unsigned long foreground = GetForeground(drwctx);
				unsigned long background = GetBackground(drwctx);
				//unsigned long pixmem_store[header->char_height][6 * header->char_width] = {0};  // [NSV3 Porting]: Pixmem emulate
				X_WIDTH = header->char_width*num_chars_to_be_drawn/2;
				Y_HEIGHT = header->char_height;
				//printf("X_WIDTH=%d\tY_HEIGHT=%d\n", X_WIDTH, Y_HEIGHT);
//				if (g_pixmem_store != NULL) {  // [NSV3 Porting]
//					for (int ii=0; ii<Y_HEIGHT; ii++)
//						free(g_pixmem_store[ii]);
//					free(g_pixmem_store);
//				}
//				else
				{
					g_pixmem_store = (GFX_PIXEL **)malloc(Y_HEIGHT * sizeof(GFX_PIXEL *));
					GFX_PIXEL background_fill = ((COLOR_SHIFT(background)&0xFFFF)<<16) | (COLOR_SHIFT((GFX_PIXEL)background)&0xFFFF);
//=========================================================================
// NSV3 Porting: Trans colour calculation
//==========================================================================
#ifdef _LINUX
					GFX_PIXEL TransColor_fill = ((COLOR_SHIFT(Trans_Color)&0xFFFF)<<16) | (COLOR_SHIFT((GFX_PIXEL)Trans_Color)&0xFFFF);
#endif
					Trans_Color = TransColor_fill;
					//printf("Background=%X\tBackgroundFill=%X\n", background, background_fill);
					for (int ii=0; ii<Y_HEIGHT; ii++) {
						g_pixmem_store[ii] = (GFX_PIXEL *)malloc(X_WIDTH * sizeof(GFX_PIXEL));
						for (int jj=0; jj<X_WIDTH; jj++) {
							//printf("ii=%d\tjj=%d\n", ii, jj);
							g_pixmem_store[ii][jj] = TransColor_fill; // 0x63186318;
						}
					}
//					for (int ii=0; ii<Y_HEIGHT; ii++) {  // [NSV3 Porting]
//						for (int jj=0; jj<X_WIDTH; jj++) {
//							printf("ii=%d\tjj=%d\n", ii, jj);
//							g_pixmem_store[ii][jj] = 0x63186318;
//						}
//					}
				}

				while ( num_chars_to_be_drawn-- != 0 )     //<指定された文字数までしか描画しない
				{
					if (*drwstring == 0)  { break; }        //< NULL文字で終了
					else                  { wc = *drwstring; } //< 描画される文字列を参照

					const bool same_box_character_flag = is_same_box_character(wc,wc_prev);

					if( !(same_box_character_flag  ||  drawn_width <= drawn_width_limit) )
					{
						break;
					}

					//テンポラリドローマップに描画
					if ( wc >= header->start_char  &&  wc <=  header->end_char )
					{
						if( same_box_character_flag  &&  drawn_width >= header->char_width ) {
							drawn_width -= header->char_width;
						}
						unsigned short char_offset  = wc - header->start_char;
						for(u_int16 i=0; i<header->seg_num; ++i)
						{
							if( inverse_byte_order((u_int32)seg_on_info[char_offset]) & seg_on_info_mask[i] ){
								if(! bit_blt_4bit_gray_bitmap ( tmp_drawmap.get_dmap(), src_pixmem, src_bytes_per_line, header->src_dmap_height,
												(u_int32)foreground, (u_int32)background/*25368*/, /*oldparam.exptbl[1], oldparam.exptbl[0],*/		//[NSV3 Porting]: to have foreground, background
												drawn_width + inverse_byte_order(seg_dmap_info[i].x_in_dst),  inverse_byte_order(seg_dmap_info[i].y_in_dst),
												inverse_byte_order(seg_dmap_info[i].x_in_src)              ,  inverse_byte_order(seg_dmap_info[i].y_in_src),
												inverse_byte_order(seg_dmap_info[i].segment_width)         ,  inverse_byte_order(seg_dmap_info[i].segment_height) ,
												dst_x, dst_y,header->char_width,header->char_height, drwctx,	//[NSV3 Porting]: GC//[NSV3 Porting]: destination x,y and font width and height
												true, disable_strict_transparent_operation )
								) { return EOS_UNKSVC; }
							}
			 			}
					}
					drawn_width += header->char_width;
					drawn_height = header->char_height;
					++chars_processed;
					++drwstring;
					wc_prev = wc;
//					bit_blt(tmp_drawmap,drwctx, dst_x+ (count * header->char_width), dst_y-drawn_height, header->char_width, drawn_height,0,0,drwctx_mask,(u_char*)tmp_drawmap.get_dmap()->pixmem );		//[NSV3 Porting]: TBD
					count++;
				}
//=============================================================================
// [NSV3 Porting]: Implement using Pixmap for 7Seg to resolve performance issue
//=============================================================================
#ifdef _LINUX
				DrawPixmap(drwctx, dst_x, dst_y-header->char_height, g_pixmem_store, X_WIDTH, Y_HEIGHT);
#endif
//				int x1 = dst_x;
//				int y1 = dst_y;
//				for (int ii=0; ii<Y_HEIGHT; ii++) {  // [NSV3 Porting]
//					x1 = dst_x;
//					//printf("\n");
//					for (int jj=0; jj<X_WIDTH; jj+=1) {
////						printf("x=%d\ty=%d\n", x1++, dst_y+ii);
////						printf("x=%d\ty=%d\n", x1++, dst_y+ii);
//						//printf("g_pixmem_store[%d][%d]=%X, val0=%X\tval1=%X\n", ii, jj, g_pixmem_store[ii][jj], COLOR_RESHIFT((g_pixmem_store[ii][jj]&0xFFFF0000) >> 16), COLOR_RESHIFT(g_pixmem_store[ii][jj]&0xFFFF));
////						printf("x=%d, y=%d, val=%X\n", dst_x+jj, dst_y-header->char_height+ii, COLOR_RESHIFT(g_pixmem_store[ii][jj]&0xFFFF));
//						//printf("%X\t", COLOR_RESHIFT(g_pixmem_store[ii][jj]&0xFFFF));
//						DrawPointWithColor(drwctx, x1++, dst_y-header->char_height+ii, COLOR_RESHIFT(g_pixmem_store[ii][jj]&0xFFFF));
//						//printf("x=%d, y=%d, val=%X\n", dst_x+1+jj, dst_y-header->char_height+ii, COLOR_RESHIFT((g_pixmem_store[ii][jj]&0xFFFF0000) >> 16));
//						//printf("%X\t", COLOR_RESHIFT((g_pixmem_store[ii][jj]&0xFFFF0000) >> 16));
//						DrawPointWithColor(drwctx, x1++, dst_y-header->char_height+ii, COLOR_RESHIFT((g_pixmem_store[ii][jj]&0xFFFF0000) >> 16));
//					}
//				}
				if (g_pixmem_store != NULL) {  // [NSV3 Porting]
					for (int ii=0; ii<Y_HEIGHT; ii++)
						free(g_pixmem_store[ii]);
					free(g_pixmem_store);
				}

				num_chars_to_be_drawn = chars_processed;

				//ソースドローマップをテンポラリドローマップにする
//				ec = drw_set_context_src(drwctx, tmp_drawmap.get_dmap());		//[NSV3 Porting]: TBD
				if( ec != SUCCESS ){  return ec;  }
				// テンポラリドローマップから最終描画先へBLT
//				ec = drw_copy_block(drwctx,dst_x,dst_y-drawn_height,0,0,drawn_width,drawn_height);		//[NSV3 Porting]: TBD
				if( ec != SUCCESS ){  return ec;  }

				// コンテキストの設定を元に戻す
//				ec = drw_set_context_src(drwctx, oldparam.srcdmap);		//[NSV3 Porting]: TBD
				if( ec != SUCCESS ){  return ec;  }

				return ec;
			}
#elif defined (_WIN32)
			error_code rasterize (
				DRW_CONTEXT_ID drwctx,			///< [in]	描画先のドローコンテキスト
				DRW_CONTEXT_ID drwctx_mask,     ///< [in]	マスクビットマップを描画させます(Win32版のみ動作)
				GFX_DIMEN dst_x,                ///< [in]	描画先の左上の x 座標
				GFX_DIMEN dst_y,                ///< [in]	描画先の左上の y 座標
				u_int32 attrib,                 ///< [in]	描画属性(上位16ビットのうちの下位10ビットが幅，下位16ビットのうちの下位10ビットが高さ)
				const u_int16* drwstring,       ///< [in]	描画するUnicode文字列
				size_t &num_chars_to_be_drawn,  ///< [i/o]	描画する最大文字数。関数終了後は実際に描画した文字数で置き換わります。
				GFX_DIMEN &drawn_width,         ///< [i/o]	描画する幅
				GFX_DIMEN &drawn_height,        ///< [i/o]	描画する高さ
				const int16 pad_array[]         ///< [in]	パディング情報。現時点では NULL を指定してください
				) const
			{
				if(!available_flag) return EOS_UNKSVC;
				error_code ec = SUCCESS;

				size_t chars_processed = 0;
				if(drawn_width==0 || drawn_height==0) {
					get_string_boundingbox(attrib,drwstring,num_chars_to_be_drawn,pad_array,drawn_width,drawn_height,false);
				}
				GFX_PIXEL text_color = ::GetTextColor(drwctx);
				GFX_PIXEL back_color = ::GetBkColor(drwctx);

				//描画領域を背景色でクリア
				RECT rt_draw_area = {dst_x, dst_y-drawn_height, dst_x+drawn_width, dst_y};
				HBRUSH back_brush = ::CreateSolidBrush ( back_color );
				::FillRect ( drwctx, &rt_draw_area, back_brush );
				::DeleteObject ( back_brush );

                
				wchar_t wc, wc_prev = 0;
				drawn_width = 0;
				drawn_height = header->char_height;
				while ( num_chars_to_be_drawn-- != 0)    //<指定された文字数までしか描画しない
				{
					if (*drwstring == 0)  { break; }        //< NULL文字で終了
					else                  { wc = *drwstring; } //< 描画される文字列を参照

					const bool same_box_character_flag = is_same_box_character(wc,wc_prev);

					//クリップ領域をはみ出る場合は何もしない
					RECT rt = {
						dst_x+drawn_width,
						dst_y-header->char_height,
						drawn_width+header->src_dmap_width,
						dst_y
					};
					if(!(same_box_character_flag || RectVisible(drwctx,&rt)) )
					{
						break;
					}

					//テンポラリドローマップに描画
					if ( wc >= header->start_char  &&  wc <=  header->end_char )
					{
						//
						if( same_box_character_flag  &&  drawn_width >= header->char_width ) {
							drawn_width -= header->char_width;
						}
						unsigned short char_offset = wc-header->start_char;
						for(u_int16 i=0; i<header->seg_num; ++i)
						{
							if( seg_on_info[char_offset] & seg_on_info_mask[i] ){
								if(! bit_blt_4bit_gray_bitmap ( drwctx, src_pixmem, src_bytes_per_line, header->src_dmap_height, text_color, back_color,
												dst_x + drawn_width + seg_dmap_info[i].x_in_dst,  dst_y - drawn_height + seg_dmap_info[i].y_in_dst,
												seg_dmap_info[i].x_in_src              ,  seg_dmap_info[i].y_in_src,
												seg_dmap_info[i].segment_width         ,  seg_dmap_info[i].segment_height , true, false, drwctx_mask )
								) { return EOS_UNKSVC; }
							}
						}
					}
					drawn_width += header->char_width;
					drawn_height = header->char_height;
					++chars_processed;
					++drwstring;
					wc_prev = wc;
				}				
				num_chars_to_be_drawn = chars_processed;

				return ec;
			}
#endif	//#elif defined (_WIN32), #if defined (_OS9000)

			error_code get_string_boundingbox(
				u_int32 attrib,
				const u_int16* drwstring,
				size_t &num_chars_to_be_drawn,
				const int16 pad_array[],
				GFX_DIMEN &drawn_width,
				GFX_DIMEN &drawn_height,
				bool prerasterize_flag
				) const
			{
				if(!available_flag){
					drawn_width = 0;
					drawn_height = 16;
					return EOS_UNKSVC;
				}

				drawn_width = 0;
				drawn_height = header->char_height;
				size_t remain_characters = num_chars_to_be_drawn;
				u_int16 wc, wc_prev=0;
				while((wc = *(drwstring++)) &&  remain_characters-- )
				{
					//前の文字と同じ枠に描画する文字の場合は幅は増えない
					if ( is_same_box_character(wc,wc_prev) ) {
						//無処理
					} else {
						drawn_width += header->char_width;
					}
					wc_prev = wc;
				}
				return SUCCESS;
			}

		private:
			///	フォントファイルのヘッダ型
			struct file_header_t{
				char		name[32];				///< ファイルの識別子
				u_int32		version;				///< ファイルのバージョン
				u_int16		char_width;				///< 文字サイズ（幅）
				u_int16		char_height;			///< 文字サイズ（高さ）
				u_int16		start_char;				///< 文字コード先頭
				u_int16		end_char;				///< 文字コード終端
				u_int16		seg_num;				///< セグメントの数
				u_int16		src_dmap_width;			///< ソースドローマップの幅
				u_int16		src_dmap_height;		///< ソースドローマップの高さ
				u_int16		draw_method;			///< 描画補助情報
				u_char		reserved[12];			///< 予約
				u_int32		seg_on_info_offset;		///< セグメントON情報のファイルオフセット
				u_int32		seg_dmap_info_offset;	///< セグメントドローマップの座標とサイズのファイルオフセット
				u_int32		seg_dmap_offset;		///< セグメントドローマップのオフセット
			};


			///	セグメントの描画に必要な情報
			struct seg_dmap_info_t{
				u_int16		x_in_src;		///< このセグメントのソースセグメントドローマップ内での位置(x座標)
				u_int16		y_in_src;		///< このセグメントのソースセグメントドローマップ内での位置(y座標)
				u_int16		segment_width;	///< このセグメントの幅
				u_int16		segment_height;	///< このセグメントの高さ
				u_int16		x_in_dst;		///< 文字描画時の転送先x座標（文字の左上の座標基準）
				u_int16 	y_in_dst;		///< 文字描画時の転送先y座標（文字の左上の座標基準）
				u_int32		reserved;		///< 予約
			};

#if defined (_WIN32) | defined (_LINUX)
			void inverse_byte_order_of_seg_dmap_info (seg_dmap_info_t &src)
			{
				src.segment_height	= inverse_byte_order(src.segment_height);
				src.segment_width	= inverse_byte_order(src.segment_width);
				src.x_in_dst		= inverse_byte_order(src.x_in_dst);
				src.y_in_dst		= inverse_byte_order(src.y_in_dst);
				src.x_in_src		= inverse_byte_order(src.x_in_src);
				src.y_in_src		= inverse_byte_order(src.y_in_src);
			}

			void inverse_byte_order_of_file_header(file_header_t& src)
			{
				src.char_height		=	inverse_byte_order(src.char_height);
				src.char_width		=	inverse_byte_order(src.char_width);
				src.draw_method		=	inverse_byte_order(src.draw_method);
				src.end_char		=	inverse_byte_order(src.end_char);
				src.seg_dmap_info_offset =	inverse_byte_order(src.seg_dmap_info_offset);
				src.seg_dmap_offset	=	inverse_byte_order(src.seg_dmap_offset);
				src.seg_num			=	inverse_byte_order(src.seg_num);
				src.seg_on_info_offset =	inverse_byte_order(src.seg_on_info_offset);
				src.src_dmap_height	=	inverse_byte_order(src.src_dmap_height);
				src.src_dmap_width	=	inverse_byte_order(src.src_dmap_width);
				src.start_char		=	inverse_byte_order(src.start_char);
				src.version			=	inverse_byte_order(src.version);
			}
#endif //#if defined (_WIN32)

			///	@brief	前の文字と同じ位置に描画すべき文字かどうか調べます
			///	「前の文字が小数点(ピリオド)以外で、かつ描画しようとする文字が小数点の場合」、<!--
			///	-->または、「前の文字がカンマで描画使用とする文字がカンマ以外の場合」に true となる
			///	@param	wc		[in]	描画しようとする文字
			///	@param	wc_prev	[in]	1字前の文字
			static bool is_same_box_character(u_int16 wc, u_int16 wc_prev)
			{
				if( (wc=='.')  &&  (wc_prev != 0)  &&  (wc_prev != '.') ) {
					return true;
				}
				if( (wc!=',')  &&  (wc_prev==',') ) {
					return true;
				}
				return false;
			}


			///	フォント名
//			const string		name;
			///	フォントファイルのヘッダ
			file_header_t*		header;
			///	ソースビットマップのポインタ
			const u_char*		src_pixmem;
			///	ソースビットマップの1ラインのバイト数
			unsigned long              src_bytes_per_line;
			///	セグメントON情報へのポインタ
			unsigned long*		seg_on_info;
			///	セグメント描画情報へのポインタ
			seg_dmap_info_t*	seg_dmap_info;
			/// フォントのデータを保持するモジュールのヘッダへのポインタ
			mh_com*				module_header;
			///	このオブジェクトが利用可能かどうかを調べるフラグ
			bool				available_flag;
#if defined (_OS9000)
			///	テンポラリドローマップ
			draw_map&			tmp_drawmap;
			///	@brief	trueにすると、描画時にセグメントが重なる部分の透過処理を厳密にする機能をOFFにします
			///	@note	大きめのサイズでセグメント間に隙間が2ピクセル以上空く場合は、trueでも問題なし。
			bool				disable_strict_transparent_operation;
#endif
			enum {
				max_seg_num = 16	///< セグメントの最大個数
			};
			/// rasterize関数で使用する定数
			///	@note	関数内に static const の定義を書いたらコンパイラが internal error で<!--
			///		-->止まるので、しょうがなくここに書く
			static const u_int32 seg_on_info_mask[max_seg_num];
	};
}
