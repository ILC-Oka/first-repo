///	@file
///	@brief	モノクロビットマップのBitBLT操作を実装します
///	@author	TAKAHASHI Daisuke (OMRON HMI)
#include "Extfontcommon.h"
#include "bit_blt.hpp"
#include "_typedef_for_win.hpp"
#include "gservice.h"

extern void _SWAP_(void*, int);
#ifdef _LINUX			//NSV3 porting: global array and function to intialize and free them
XPoints_dmy *Std_Points;
unsigned long nStd_Points;

void Init_var(unsigned long size )	//NSV3 porting: Performance improvement of standard font
{
	Std_Points = (XPoints_dmy *)malloc(size*sizeof(XPoints_dmy));
#ifndef _LINUX
	memset(Std_Points,0,size);
#endif /*_LINUX*/ 
	nStd_Points = 0;
}

void Free_var()		//NSV3 porting: Performance improvement of standard font
{
	free(Std_Points);
}

void DrawStd_Font(DRW_CONTEXT_ID drwctx)	//NSV3 porting: Performance improvement of standard font
{
	DrawPoint(drwctx, (void*)Std_Points, nStd_Points );
}
#endif
#if defined (_WIN32) || defined (_OS9000) //tbd interchanged win32 to os9000
	//	BitBLTします (OS9000用)
	//	@retval	SUCCESS		操作は正常に終了しました
	//	@retval	それ以外	OS9のエラーコード表を参照してエラーの原因を調べてください
	error_code bit_blt (
		const omron_ns::draw_map &src_dmap_,	//< 転送元ドローマップ
		DRW_CONTEXT_ID dst_drwctx,				//< 転送先のドローコンテキスト
		GFX_DIMEN dstx,			//< 転送先の左上の x 座標
		GFX_DIMEN dsty,			//< 転送先の左上の y 座標
		GFX_DIMEN width,		//< 転送する矩形の幅
		GFX_DIMEN height,		//< 転送する矩形の高さ
		GFX_DIMEN srcx /*= 0*/,	//< 転送元の左上の x 座標
		GFX_DIMEN srcy /*= 0*/,	//< 転送元の左上の y 座標
		void* dummy, /*= NULL*/	//< Windows用関数とインタフェース互換にするためのダミー引数。必ずNULLを指定します
		u_char* pix_mem	//[NSV3 Porting]: temp change for FONT
	)
	{
//		const GFX_DMAP *src_dmap = src_dmap_.get_dmap();
//		error_code ec;
//
//		// 描画コンテキストのsrcdmapを触るので、コンテキスト属性を退避しておく
//		DRW_CONTEXT_PARAMS oldparam;
////		ec = drw_get_context(&oldparam, dst_drwctx);			//[NSV3 Porting]: TBD
//		if (ec != SUCCESS) { return ec; }
//		// 描画コンテキストのソースを拡大済みの文字が描かれたドローマップにする。
////		ec = drw_set_context_src(dst_drwctx, src_dmap);			//[NSV3 Porting]: TBD
//		if( ec != SUCCESS ){  return ec;  }
//
//		// コピー元とコピー先でコーディングメソッドが同じならば
//		// より高速なdrw_copy_blockでコピーできる。さもなくば、
//		// drw_expd_blockでコピーする
//		const struct cm_holer_t { cm_holer_t(GFX_CM cm_):cm(cm_){}  GFX_CM cm; } cm_holder(src_dmap->coding_method);
//			// 2006年8月4日、高橋
//			//   OS9 V3.x では、共通プロセスの中に配置された変数(g_extdmap->coding_method)を直接参照するとTLB例外で落ちるため、構造体でラップして参照する。
//			//   ちなみに、GFX_CM a = g_extdmap->coding_method; と a に代入してそれを参照しても、最適化によって a の参照が g_extdmap->coding_method の参照に置き換わってしまい、
//			//   結局TLB例外が発生する。代入→参照の最適化を抑制するためには、構造体を介さなければならない。
//		if ((oldparam.dstdmap->coding_method & 0x000003FF) != (cm_holder.cm & 0x000003FF) ) {
////			ec = drw_expd_block(dst_drwctx, dstx, dsty, srcx, srcy, width, height);		//[NSV3 Porting]: TBD
//			if( ec != SUCCESS ){  return ec;  }
//		} else {
////			ec = drw_copy_block(dst_drwctx, dstx, dsty, srcx, srcy, width, height);		//[NSV3 Porting]: TBD
//			if( ec != SUCCESS ){  return ec;  }
//		}
//		// コンテキストの設定を元に戻す
////		ec = drw_set_context_src(dst_drwctx, oldparam.srcdmap);			//[NSV3 Porting]: TBD
//		if( ec != SUCCESS ){  return ec;  }
		
		XPoints_dmy *points = (XPoints_dmy*)malloc(sizeof(XPoints_dmy)* (width*height));
		int npoints = 0;
		unsigned long long shift_tmp = 0;
		unsigned long long byte_tmp = 0;
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//==============================================
#ifdef _LINUX
		unsigned long shift32_tmp = 0;
		unsigned long byte32_tmp;
#endif
		short tempx = dstx;
		short tempy = dsty;
		int j=0,h=0,w=0;
		int count = 1;
#pragma pack(1)
		union _3Bytes{
			struct bytes{
				unsigned char byte1;
				unsigned char byte2;
				unsigned char byte3;
			}_bytes;
			unsigned int byte_tmp:24;
		}_3byte;

		union _6Bytes{
			struct bytes{
				unsigned char byte1;
				unsigned char byte2;
				unsigned char byte3;
				unsigned char byte4;
				unsigned char byte5;
				unsigned char byte6;
			}_bytes;
			unsigned long long byte_tmp:48;
		}_6byte;

		if(points == NULL)
		{
			return -1;
		}
		
		if(width == 96 || width == 128)
		{
			w = width / 2;
			h = height * 2;
		}
		else if(width == 256)
		{
			w = width / 4;
			h = height * 4;
		}
		else
		{
			w = width;
			h = height;
		}
		
		for(int k=0;j<h;j++){
			/*if(j>=2048*448/2 && w==16)	//[NSV3 Porting]: due to if condition commented-out in extfont.cpp::ext_txt_draw_wcs(), these condition not required
			{
								break; //continue;
			}
			if(j>=2048*448)
			{
				break; //continue;
			}*/
			switch(w){
			case 8:
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//==============================================
#ifdef _LINUX
				shift32_tmp  = 0x80;
				byte32_tmp = (unsigned char)pix_mem[j];

#else
				shift_tmp = 0x80;
				byte_tmp = (unsigned char)pix_mem[j];
#endif
				break;
			case 16:
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//==============================================
#ifdef _LINUX
				byte32_tmp = inverse_byte_order(((unsigned short*)pix_mem)[j]);
				shift32_tmp = 0x8000;
#else
				byte_tmp = inverse_byte_order(((unsigned short*)pix_mem)[j]);
				shift_tmp = 0x8000;
#endif
				break;
			case 24:
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//==============================================
#ifdef _LINUX
				_3byte._bytes.byte3 = (unsigned char)pix_mem[k++];
				_3byte._bytes.byte2 = (unsigned char)pix_mem[k++];
				_3byte._bytes.byte1 = (unsigned char)pix_mem[k++];
				byte32_tmp = _3byte.byte_tmp;
				shift32_tmp = 0x800000;
#else
				_3byte._bytes.byte3 = (unsigned char)pix_mem[k++];
				_3byte._bytes.byte2 = (unsigned char)pix_mem[k++];
				_3byte._bytes.byte1 = (unsigned char)pix_mem[k++];
				byte_tmp = _3byte.byte_tmp;
				shift_tmp = 0x800000;
#endif
				break;
			case 32:
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//==============================================
#ifdef _LINUX
				byte32_tmp = inverse_byte_order(((unsigned int*)pix_mem)[j]);
				shift32_tmp = 0x80000000;
#else
				byte_tmp = inverse_byte_order(((unsigned int*)pix_mem)[j]);
				shift_tmp = 0x80000000;
#endif
				break;
			case 48:
				_6byte._bytes.byte6 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte5 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte4 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte3 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte2 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte1 = (unsigned char)pix_mem[k++];
				byte_tmp = _6byte.byte_tmp;
				shift_tmp = 0x800000000000;
				break;
			case 64:
				byte_tmp = inverse_byte_order(((unsigned long long*)pix_mem)[j]);
				shift_tmp = 0x8000000000000000;
				break;
			}
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//==============================================
#ifdef _LINUX
			if ( shift32_tmp )
			{
				if ( byte32_tmp )
				{
						for (unsigned int a=0; a<w; a++) {
							if (byte32_tmp & shift32_tmp) {
								points[npoints].x = tempx;
								points[npoints].y = tempy;
								npoints++;
							}
							shift32_tmp >>= 1;
							tempx++;
						}
				}
				else
				{
					tempx += w;
				}
			}
			else
			{
				if ( byte_tmp ){
					for (unsigned int a=0; a<w; a++) {
						if (byte_tmp & shift_tmp) {
							points[npoints].x = tempx;
							points[npoints].y = tempy;
							npoints++;
						}
						shift_tmp >>= 1;
						tempx++;
					}
				}else{
					tempx += w;
				}
			}
#else
			for (unsigned int a=0; a<w; a++) {
				if (byte_tmp & shift_tmp) {
					points[npoints].x = tempx;
					points[npoints].y = tempy;
					npoints++;
				}
				shift_tmp >>= 1;
				tempx++;
			}

#endif

			if(w == width){
				tempx = dstx;
				tempy++;
			}
			else if(w == width/2){
				if(count == 2){
					tempx = dstx;
					tempy++;
					count = 1;
				}else{
					count++;
				}
			}
			else if(w == width/4){
				if(count == 4){
					tempx = dstx;
					tempy++;
					count = 1;
				}else{
					count++;
				}
			}
		}


		DrawPoint(dst_drwctx, (void*)points, npoints );
		free(points);
		return SUCCESS;
	}
//==============================================================
//[NSV3 Porting]: Implemented function for standard font drawing
//==============================================================
#ifdef _LINUX
	error_code bit_blt_standard (
		const omron_ns::draw_map &src_dmap_,	//< �]�����h���[�}�b�v
		DRW_CONTEXT_ID dst_drwctx,				//< �]����̃h���[�R���e�L�X�g
		GFX_DIMEN dstx,			//< �]����̍���� x ���W
		GFX_DIMEN dsty,			//< �]����̍���� y ���W
		GFX_DIMEN width,		//< �]�������`�̕�
		GFX_DIMEN height,		//< �]�������`�̍���
		GFX_DIMEN srcx /*= 0*/,	//< �]�����̍���� x ���W
		GFX_DIMEN srcy /*= 0*/,	//< �]�����̍���� y ���W
		void* dummy, /*= NULL*/	//< Windows�p�֐��ƃC���^�t�F�[�X�݊��ɂ��邽�߂̃_�~�[�����B�K��NULL���w�肵�܂�
		u_char* pix_mem	//[NSV3 Porting]: temp change for FONT
	)
	{
		int npoints = 0;
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//==============================================
#ifdef _LINUX
		unsigned long shift32_tmp = 0;
		unsigned long byte32_tmp;
#endif
		unsigned long long shift_tmp = 0;
		unsigned long long byte_tmp = 0;
		short tempx = dstx;
		short tempy = dsty;
		int j=0,h=0,w=0;
#pragma pack(1)
		union _3Bytes{
			struct bytes{
				unsigned char byte1;
				unsigned char byte2;
				unsigned char byte3;
			}_bytes;
			unsigned int byte_tmp:24;
		}_3byte;

		union _6Bytes{
			struct bytes{
				unsigned char byte1;
				unsigned char byte2;
				unsigned char byte3;
				unsigned char byte4;
				unsigned char byte5;
				unsigned char byte6;
			}_bytes;
			unsigned long long byte_tmp:48;
		}_6byte;

		if(width == 96 || width == 128)
		{
			w = width / 2;
			h = height * 2;
		}
		else if(width == 256)
		{
			w = width / 4;
			h = height * 4;
		}
		else
		{
			w = width;
			h = height;
		}
		int count = 1;
		for(int k=0;j<h;j++){
			switch(w){
			case 8:
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//==============================================
#ifdef _LINUX
				shift32_tmp = 0x80;
				byte32_tmp = (unsigned char)pix_mem[j];

#else
				shift_tmp = 0x80;
				byte_tmp = (unsigned char)pix_mem[j];
#endif
				break;
			case 16:
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//==============================================
#ifdef _LINUX
				byte32_tmp = inverse_byte_order(((unsigned short*)pix_mem)[j]);
				shift32_tmp = 0x8000;

#else
				byte_tmp = inverse_byte_order(((unsigned short*)pix_mem)[j]);
				shift_tmp = 0x8000;
#endif
				break;
			case 24:
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//=============================================
#ifdef _LINUX
				_3byte._bytes.byte3 = (unsigned char)pix_mem[k++];
				_3byte._bytes.byte2 = (unsigned char)pix_mem[k++];
				_3byte._bytes.byte1 = (unsigned char)pix_mem[k++];
				byte32_tmp = _3byte.byte_tmp;
				shift32_tmp = 0x800000;
#else
				_3byte._bytes.byte3 = (unsigned char)pix_mem[k++];
				_3byte._bytes.byte2 = (unsigned char)pix_mem[k++];
				_3byte._bytes.byte1 = (unsigned char)pix_mem[k++];
				byte_tmp = _3byte.byte_tmp;
				shift_tmp = 0x800000;
#endif
				break;
			case 32:
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//=============================================
#ifdef _LINUX
				byte32_tmp = inverse_byte_order(((unsigned int*)pix_mem)[j]);
				shift32_tmp = 0x80000000;
#else
				byte_tmp = inverse_byte_order(((unsigned int*)pix_mem)[j]);
				shift_tmp = 0x80000000;
#endif
				break;
			case 48:
				_6byte._bytes.byte6 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte5 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte4 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte3 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte2 = (unsigned char)pix_mem[k++];
				_6byte._bytes.byte1 = (unsigned char)pix_mem[k++];
				byte_tmp = _6byte.byte_tmp;
				shift_tmp = 0x800000000000;
				break;
			case 64:
				byte_tmp = inverse_byte_order(((unsigned long long*)pix_mem)[j]);
				shift_tmp = 0x8000000000000000;
				break;
			}
//=============================================
//[NSV3 Porting]: Performance improvement of raster font
//=============================================
#ifdef _LINUX

			if ( shift32_tmp )
			{
				if ( byte32_tmp )
				{
					for (unsigned int a=0; a<w; a++) {
						if (byte32_tmp & shift32_tmp) {
							Std_Points[nStd_Points].x = tempx;
							Std_Points[nStd_Points].y = tempy;
							nStd_Points++;
						}
						shift32_tmp >>= 1;
						tempx++;
					}
				}
				else
				{
					tempx += w;
				}
			}
			else
			{
				if ( byte_tmp ){
					for (unsigned int a=0; a<w; a++) {
						if (byte_tmp & shift_tmp) {
							Std_Points[nStd_Points].x = tempx;
							Std_Points[nStd_Points].y = tempy;
							nStd_Points++;
						}
						shift_tmp >>= 1;
						tempx++;
					}
				}else{
					tempx += w;
				}
			}

#else
			for (unsigned int a=0; a<w; a++) {
				if (byte_tmp & shift_tmp) {
					Std_Points[nStd_Points].x = tempx;
					Std_Points[nStd_Points].y = tempy;
					nStd_Points++;
				}
				shift_tmp >>= 1;
				tempx++;
			}
#endif
			if(w == width){
				tempx = dstx;
				tempy++;
			}
			else if(w == width/2){
				if(count == 2){
					tempx = dstx;
					tempy++;
					count = 1;
				}else{
					count++;
				}
			}
			else if(w == width/4){
				if(count == 4){
					tempx = dstx;
					tempy++;
					count = 1;
				}else{
					count++;
				}
			}
		}

		return SUCCESS;
	}
#endif
#elif defined (_OS9000) // #if defined(_OS9000)

	//Win32用のbit_blt関数はインライン @see bit_blt.hpp

#endif // #if defined(_OS9000), #elif defined (_WIN32)



