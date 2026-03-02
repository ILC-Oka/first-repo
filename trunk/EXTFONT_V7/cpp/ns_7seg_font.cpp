///	@file
///		@brief	ユーザ作成のグレースケールビットマップフォントに対応します
///		@author	TAKAHASHI Daisuke (OMRON HMI)
#include "Extfontcommon.h"
#include "ns_7seg_font.hpp"
#include "ns_7seg_font_block.hpp"
using namespace std;

int X_WIDTH; //36    //header->char_width*num_of_chars/2
int Y_HEIGHT; //21   //header->char_height
GFX_PIXEL **g_pixmem_store = NULL; //[Y_HEIGHT][X_WIDTH] = {0};


namespace omron_ns {
	auto_ptr<seven_seg_font_initializer> seven_seg_font_initializer::p_only_instance;
#if defined (NS5)
	draw_map	seven_seg_font::tmp_drawmap(400,336,0x2C400012);
#else
	draw_map	seven_seg_font::tmp_drawmap(1280,336,0xA8000009);
#endif

	const u_int32 seven_seg_font_block::seg_on_info_mask[16] = {1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768};
}	//namespace omron_ns
