//	parse_zoom_attribute.hpp
///	@file
///		@brief	32bit 整数値で指定された拡大率を、幅拡大率と高さ拡大率に分解します
///		@author	TAKAHASHI Daisuke (OMRON HMI)
///		@date	2005年12月13日	初版

#pragma once

#if defined (_WIN32)
#	include "_typedef_for_win.hpp"
#endif

#include "extfont.h"

///	ext_txt_draw_wcsのattrib引数を解釈し、ラスタフォントの縦横の拡大率を取得します
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@date	2005年12月5日
///	@note	この関数はベクタフォント対応に伴うリファクタリング
///			（ソフトウェアの構造改善）で新規に作成しました。
inline bool parse_zoom_attribute(
	u_int32 attrib,			///< [in]	ext_txt_draw_wcs の attrib 引数をそのまま渡してください
	int& mutiplier_width,	///< [out]	幅方向の拡大率
	int& mutiplier_height)	///< [out]	高さ方向の拡大率
{
	mutiplier_width = mutiplier_height = 0;
	//幅方向のチェック
	switch(attrib & 0x7FFF0000) //幅方向の拡大率指定は、ビット30～16
	{
		case EXT_TXT_M8_WIDTH:	mutiplier_width = 8;	break;
		case EXT_TXT_M4_WIDTH:	mutiplier_width = 4;	break;
		case EXT_TXT_M3_WIDTH:	mutiplier_width = 3;	break;
		case EXT_TXT_M2_WIDTH:	mutiplier_width = 2;	break;
		case EXT_TXT_M1_WIDTH:	mutiplier_width = 1;	break;
		default:	break;
	}
	//高さ方向のチェック
	switch(attrib & 0x00007FFF) //幅方向の拡大率指定は、ビット14～0
	{
		case EXT_TXT_M8_HEIGHT:	mutiplier_height = 8;	break;
		case EXT_TXT_M4_HEIGHT:	mutiplier_height = 4;	break;
		case EXT_TXT_M3_HEIGHT:	mutiplier_height = 3;	break;
		case EXT_TXT_M2_HEIGHT:	mutiplier_height = 2;	break;
		case EXT_TXT_M1_HEIGHT:	mutiplier_height = 1;	break;
		default:	break;
	}
	//幅、高さ、どちらかの指定がおかしかった場合は、両方とも拡大率を0にする
	if(mutiplier_width==0 || mutiplier_height==0) {
		mutiplier_width  = 0;
		mutiplier_height = 0;
		return false;
	} else {
		return true;
	}
}
