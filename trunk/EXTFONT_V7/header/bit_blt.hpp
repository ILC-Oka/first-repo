///	@file
///	@brief	モノクロビットマップのBitBLT操作を実装します
///	@author	TAKAHASHI Daisuke (OMRON HMI)

#pragma once

#if defined (_OS9000)
#include "maui_dummy.h"
#elif defined (_WIN32)
#	include <exception>
//#	include <windows.h>
#	include "_typedef_for_win.hpp"
#endif

#include "draw_map.hpp"

#if defined (_OS9000)
	///	BitBLTします (OS9000用)
	///	@retval	SUCCESS		操作は正常に終了しました
	///	@retval	それ以外	OS9のエラーコード表を参照してエラーの原因を調べてください

	error_code bit_blt (
		const omron_ns::draw_map &src_dmap_,	///< 転送元ドローマップ
		DRW_CONTEXT_ID dst_drwctx,				///< 転送先のドローコンテキスト
		GFX_DIMEN dstx,			///< 転送先の左上の x 座標
		GFX_DIMEN dsty,			///< 転送先の左上の y 座標
		GFX_DIMEN width,		///< 転送する矩形の幅
		GFX_DIMEN height,		///< 転送する矩形の高さ
		GFX_DIMEN srcx ,		///< 転送元の左上の x 座標
		GFX_DIMEN srcy ,		///< 転送元の左上の y 座標
		void* dummy,			///< Windows用関数とインタフェース互換にするためのダミー引数。必ずNULLを指定します
		u_char* pix_mem	//[NSV3 Porting]: temp change for FONT
	);
	
#ifdef _LINUX
	error_code bit_blt_standard (
		const omron_ns::draw_map &src_dmap_,	//< 転送元ドローマップ
		DRW_CONTEXT_ID dst_drwctx,				//< 転送先のドローコンテキスト
		GFX_DIMEN dstx,			//< 転送元の左上の x 座標
		GFX_DIMEN dsty,			//< 転送元の左上の y 座標
		GFX_DIMEN width,		//< 転送する矩形の幅
		GFX_DIMEN height,		//< 転送する矩形の高さ
		GFX_DIMEN srcx /*= 0*/,	//< 転送元の左上の x 座標
		GFX_DIMEN srcy /*= 0*/,	//< 転送元の左上の y 座標
		void* dummy, /*= NULL*/	//< Windows用関数とインタフェース互換にするためのダミー引数。必ずNULLを指定します
		u_char* pix_mem	//[NSV3 Porting]: temp change for FONT
	);
#endif

	/*error_code bit_blt (
		const omron_ns::draw_map &src_dmap_,	///< 転送元ドローマップ
		DRW_CONTEXT_ID dst_drwctx,				///< 転送先のドローコンテキスト
		GFX_DIMEN dstx,			///< 転送元の左上の x 座標
		GFX_DIMEN dsty,			///< 転送元の左上の y 座標
		GFX_DIMEN width,		///< 転送する矩形の幅
		GFX_DIMEN height,		///< 転送する矩形の高さ
		GFX_DIMEN srcx,			///< 転送元の左上の x 座標
		GFX_DIMEN srcy,			///< 転送元の左上の y 座標
		void* dummy		///< Windows用関数とインタフェース互換にするためのダミー引数。必ずNULLを指定します
	);*/

#elif defined (_WIN32) // #if defined(_OS9000)

	///	BitBLTします (Win32用)
	///	@retval	SUCCESS		操作は正常に終了しました
	///	@retval	それ以外	OS9のエラーコード表を参照してエラーの原因を調べてください
	inline error_code bit_blt (
		const omron_ns::draw_map &src_dmap,	///< 転送元ドローマップ
		DRW_CONTEXT_ID dst_drwctx,			///< 転送先ドローコンテキスト
		GFX_DIMEN dstx,						///< 転送先の左上の x 座標
		GFX_DIMEN dsty,                     ///< 転送先の左上の y 座標
		GFX_DIMEN width,                    ///< 転送する矩形の幅
		GFX_DIMEN height,                   ///< 転送する矩形の高さ
		GFX_DIMEN srcx = 0,                 ///< 転送元の左上の x 座標
		GFX_DIMEN srcy = 0,                 ///< 転送元の左上の y 座標
		DRW_CONTEXT_ID mask_drwctx = NULL   ///< マスクビットマップを描画するコンテキスト @note マスクビットマップが不要な場合はNULLを指定してください
	)
	{
		//色の面倒もこっちでみるように改造
		try{
			//(0)先に色の情報を取得しておく
			COLORREF text_color = GetTextColor(dst_drwctx);
			COLORREF back_color = GetBkColor(dst_drwctx);

			//(1)マスクDCを作成
			BITMAP mask_bitmap_info = {0,src_dmap.get_width(),src_dmap.get_height(),src_dmap.get_bytes_per_line(),1,1,src_dmap.get_pixel_buffer()};
			HDC mask_dc = ::CreateCompatibleDC( dst_drwctx );
			if ( mask_dc == NULL ) { throw std::exception(); }
			HBITMAP mask_bitmap = CreateBitmapIndirect(&mask_bitmap_info);
			if ( mask_bitmap == NULL ) { throw std::exception(); }
			HGDIOBJ old_bitmap_mask = ::SelectObject ( mask_dc, (HGDIOBJ)mask_bitmap );
			if ( old_bitmap_mask == NULL ) { throw std::exception(); }
			//(1')
			if ( mask_drwctx )
			{
				::BitBlt(mask_drwctx,dstx,dsty,width,height,mask_dc,srcx,srcy,SRCCOPY);
			}

			//(2)デスティネーションDCを背景色でクリア
			HBRUSH back_color_brush = ::CreateSolidBrush(back_color);
			if ( back_color_brush == NULL ) { throw std::exception(); }
			RECT rect_to_be_cleared_dst = {dstx, dsty, dstx+width, dsty+height};
			::FillRect ( dst_drwctx, &rect_to_be_cleared_dst, back_color_brush );
			DeleteObject ( back_color_brush );

			//(3)デスティネーションDCの文字になる部分を黒で抜く
			SetTextColor ( dst_drwctx, 0x000000 );
			SetBkColor   ( dst_drwctx, 0xFFFFFF );
			::BitBlt ( dst_drwctx, (int)dstx, (int)dsty, (int)width, (int)height, mask_dc, (int)srcx, (int)srcy, 0x220326); // (~S)& D

			//(4)色が付いた文字のDC（ワークDC）を作ってテキスト色でクリア
			HDC work_dc = ::CreateCompatibleDC ( dst_drwctx );
			if ( work_dc == NULL ) { throw std::exception(); }
			HBITMAP work_bitmap = ::CreateCompatibleBitmap ( dst_drwctx, width, height );
			if ( work_bitmap == NULL ) { throw std::exception(); }
			HGDIOBJ old_bitmap_work;
			old_bitmap_work = ::SelectObject ( work_dc, (HGDIOBJ)work_bitmap );
			if ( old_bitmap_work == NULL ) { throw std::exception(); }
			HBRUSH text_color_brush = ::CreateSolidBrush(text_color);
			if ( text_color_brush == NULL ) { throw std::exception(); }
			RECT rect_to_be_cleared_work = {0, 0, width, height};
			::FillRect ( work_dc, &rect_to_be_cleared_work, text_color_brush );
			DeleteObject ( text_color_brush );

			//(5)ワークDCの文字以外の部分を黒で抜く
			::BitBlt ( work_dc, 0, 0, (int)width, (int)height, mask_dc, (int)srcx, (int)srcy, SRCAND);

			//(6)デスティネーションに上書き(S|D)する
			::BitBlt ( dst_drwctx, (int)dstx, (int)dsty, (int)width, (int)height, work_dc, 0, 0, SRCPAINT);

			//(7)色の設定を元に戻す
			SetTextColor ( dst_drwctx, text_color );
			SetBkColor   ( dst_drwctx, back_color );

			//(8)リソースの後始末
			::SelectObject ( mask_dc, old_bitmap_mask );
			::DeleteObject ( (HGDIOBJ)mask_bitmap );
			::DeleteDC     ( mask_dc );

			::SelectObject ( work_dc, old_bitmap_work );
			::DeleteObject ( (HGDIOBJ)work_bitmap );
			::DeleteDC     ( work_dc );

			return SUCCESS;
		} catch (...) {
			return EOS_UNKSVC;
		}
	}


#endif // #if defined(_OS9000), #elif defined (_WIN32)
