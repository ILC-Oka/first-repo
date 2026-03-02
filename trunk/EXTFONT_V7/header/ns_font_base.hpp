// ns_font_base.hpp
///	@file
///		@brief	フォントの基底クラスです
///		@author	TAKAHASHI Daisuke (OMRON HMI)
///		@date	2006年7月31日

#pragma once

#if defined (_LINUX)
#include "extfont.h"
#elif defined (_WIN32)
#	include "_typedef_for_win.hpp"
#else
#error
#endif

namespace omron_ns {
	///	@brief	NS本体用のフォントの基底クラス
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class font_base
	{
		public:
			///	フォントの種類を示す型です
			enum font_type_t
			{
				FONT_TYPE_UNKNOWN		= 0,	///< 未知のフォントであることを示します
				FONT_TYPE_RASTER		= 1,	///< ラスタフォントであることを示します
				FONT_TYPE_ARPHIC_MOBILE	= 2,	///< Arphic MobileFont であることを示します
				FONT_TYPE_7SEG          = 3,	///< 7セグフォントであることを示します
				FONT_TYPE_NUM_GOTHIC	= 4		///< 数字専用ラスタフォントであることを示します
			};

			///	コンストラクタ
			font_base(){}
			///	デストラクタ
			virtual ~font_base(){}
			
			///	フォントの種類を調べます
			virtual font_type_t get_type() const = 0;

			/// フォント名を取得します
			virtual const char* get_name() const = 0;

			///	指定のドローコンテキストを使ってテキストを描画します
			virtual error_code rasterize (
				DRW_CONTEXT_ID drwctx, //for WIN32, DRW_CONTEXT_ID is type-defined as HDC
				DRW_CONTEXT_ID drwctx_mask,
                GFX_DIMEN dst_x, GFX_DIMEN dst_y,
				u_int32 attrib,
				const u_int16* drwstring,
				size_t &num_chars_to_be_drawn,
				GFX_DIMEN &drawn_width,
				GFX_DIMEN &drawn_height,
				const int16 pad_array[]
				) const = 0;

			/// 文字列を描画した結果の幅と高さを取得します
			///	@note	prerasterize_id にNULL以外を渡すと、サイズ計算と同時にラスタライズも試行します。<!--
			///		-->prerasterize_id にはラスタライズ結果を識別するためのIDが入ります。次に rasterize 関数を<!--
			///		-->呼ぶときにこの ID を指定することで、トータルのラスタライズにかかる時間を短縮できます。
			virtual error_code get_string_boundingbox(
				u_int32                  attrib,
				const u_int16            *drwstring,
				size_t                   &num_chars_to_be_drawn,
				const int16              pad_array[],
				GFX_DIMEN                &drawn_width,
				GFX_DIMEN                &drawn_height,
				bool                     prerasterize_flag
				) const = 0;

			/// 内部的に文字を何bppでラスタライズしているかを取得します
			virtual unsigned int get_internal_bpp() const = 0;
			/// 内部的に文字を何bppでラスタライズしているかを取得します
			virtual GFX_CM get_internal_coding_method() const = 0;
	};
}
