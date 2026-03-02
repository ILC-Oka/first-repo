///	@file
///		@brief	ラスタフォントを扱うクラスを定義します
///		@author	TAKAHASHI Daisuke (OMRON HMI)
///		@date	2006年1月13日
///		@note	NS5用では、フォントデータは圧縮ファイルとし、<!--
///			-->データ取得の際はファイルを直接読む。<!--
///			-->文字データキャッシュとファイルキャッシュを<!--
///			-->使用して速度を確保する。
///		@note	NS8～12用では、フォントデータは圧縮されたデータモジュールとし、<!--
///			-->非圧縮の状態でメモリにロードし、それを参照する。


#pragma once

#if defined (_OS9000)
//#include "maui_dummy.h"
#include "os9_module_utilities.hpp"
#elif defined (_WIN32)
#	include "path_utilities.hpp"
#	include "os9_module_utilities.hpp"
#	include "os9_module_emulator.hpp"
#	include <algorithm>
#endif

#include "extfont.h"
#include "draw_map.hpp"
#include "bit_blt.hpp"
#include "parse_zoom_attribute.hpp"
#include "bit_image_utilities.hpp"

#include <string.h>	
#include <vector>
using namespace std;

#include "ns_raster_font_block.hpp"
#include "ns_multisize_raster_font.hpp"
#include "ns_font_base.hpp"

extern void Init_var(unsigned long size );
extern void Free_var();
extern void DrawStd_Font(DRW_CONTEXT_ID drwctx);
///	raster_font クラスの単体テスト用関数
void omron_ns__raster_font_class_test();

///	テンポラリドローマップ
extern	omron_ns::draw_map g_extdmap;

namespace omron_ns
{
	//#####################################################
	//#####################################################
	///	@brief	ラスタフォントを扱うクラスです
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class raster_font : public font_base
	{
	public:
		///	フォントの種類を示す型です
		typedef font_base::font_type_t font_type_t;


		///	コンストラクタ
		explicit raster_font(const char* name_)
			: name(NULL), default_half_width(0), default_full_width(0), default_height(0)
		{
			name = new char[strlen(name_)+1];
			if(name==NULL) return;
			strcpy(name,name_);
		}

		///	デストラクタ
		~raster_font()
		{
			for(vector<raster_font_block*>::iterator it = raster_font_blocks.begin();
				it != raster_font_blocks.end(); ++it)
				delete *it;
			delete []name;
		}

		///	フォントブロックを追加します
		bool add_raster_font_block(const char* module_name)
		{
			raster_font_blocks.push_back(new raster_font_block(module_name));
			// 正しく初期化できなかった場合はエラー
			///	@todo エラー処理追加

			//フォントのデフォルトの幅と高さをセットする
			size_t char_width = raster_font_blocks.back()->get_char_width();
			size_t char_height = raster_font_blocks.back()->get_char_height();
			if(default_half_width==0 || char_width < default_half_width )
				default_half_width = char_width;
			if(default_full_width==0 || char_width > default_half_width )
				default_full_width = char_width;
			if( default_height==0    || char_height > default_height)
				default_height     = char_height;
			return true;
		}

		/// フォント名を取得します
		const char* get_name() const {  return name;  }

		/// グリフデータを取得します
		///	@param	wc	[in]	この文字のグリフデータを要求します
		///	@param	w	[out]	文字の幅が返ります
		///	@param	h	[out]	文字の高さが返ります
		///	@param	bytes_per_line	[out]	1行のデータが何バイトを占めるかが返ります
		///	@return 文字のグリフデータへのポインタが返ります。
		///	フォントがない場合には■のグリフデータが返されます。
		const u_char* get_raster_image(
			u_int16 wc, size_t &w, size_t &h, size_t &bytes_per_line) const
		{
			// すべてのフォントブロックにwcのグリフデータを問い合わせ、
			// 見つかったらそれを返す。
			const unsigned char* result;
			for( vector<raster_font_block*>::const_iterator it = raster_font_blocks.begin();
				it != raster_font_blocks.end();  ++it )
			{
				result = (*it)->get_raster_image(wc,w,h);
				if( result != NULL )
				{	// 1行のバイト数は w÷8 を整数に切り上げた値
					bytes_per_line = ( w + 7 ) / 8;
					return result;
				}
			}
			// 対応するフォントがない場合には豆腐を返す
			// フォントのサイズはデフォルトのフォントサイズにする。
			get_default_raster_image_size(wc,w,h);
			// 1行のバイト数は w÷8 を整数に切り上げた値
			bytes_per_line = ( w + 7 ) / 8;
			// 豆腐を返す
			return get_tofu();
		}

		///	フォントの種類を調べます
		font_type_t get_type() const { return font_base::FONT_TYPE_RASTER; }

		///	指定のドローコンテキストを使ってテキストを描画します
		error_code rasterize (
			DRW_CONTEXT_ID drwctx, //for WIN32, DRW_CONTEXT_ID is type-defined as HDC
			DRW_CONTEXT_ID drwctx_mask,
			GFX_DIMEN dst_x, GFX_DIMEN dst_y,
			u_int32 attrib,
			const u_int16* drwstring,
			size_t &num_chars_to_be_drawn,
			GFX_DIMEN &drawn_width,
			GFX_DIMEN &drawn_height,
			const int16 pad_array[]
			) const
			{
				// 指定されたフォント属性から横、縦の拡大率を取得する
				int	multiplier_x, multiplier_y;
				parse_zoom_attribute ( attrib , multiplier_x , multiplier_y );
				// 描画結果の大きさが不明な場合は問い合わせる
				if( drawn_width==0 && drawn_height==0 )
				{
					get_string_boundingbox(attrib,drwstring,num_chars_to_be_drawn,pad_array,drawn_width,drawn_height,false);
				}
//============================================
//NSV3 porting: initialization of global array
//============================================
#ifdef _LINUX
				Init_var(drawn_width*drawn_height);
#endif	
				u_int16   wc;			//<これから描画されようとしている文字
				size_t chars_processed = 0;	//<描画した文字数
				drawn_width = 0;		//<描画した幅（ピクセル）
				GFX_DIMEN ext_dstx_base = 0;    //<次の文字の描画開始位置のx座標
                const u_char *pix_mem;
				GFX_DIMEN already_blted_width = 0; //<描画バッファを超える幅の文字列を描いたため既に転送された幅
//=============================================
//[NSV3 Porting]:: Performance improvement of raster font
//==============================================
#ifdef _LINUX
				u_char blew_up_image[2048*256] = {0};
#else
				u_char blew_up_image[2048*448] = {0};
#endif
				while ( num_chars_to_be_drawn-- != 0)    //<指定された文字数までしか描画しない
				{
					if (*drwstring == 0)  { break; }        //< NULL文字で終了
					else                  { wc = *drwstring; } //< 描画される文字列を参照
					//グリフデータを取得
					size_t  width, height, bytes_per_line;
					pix_mem = this->get_raster_image( wc, width, height, bytes_per_line );

					//この文字を描くとバッファの右端を越える場合は
					//いったん最終描画先にBitBLTしてしまう
					if( ext_dstx_base + width * multiplier_x  >  g_extdmap.get_width() )
					{
//						bit_blt(g_extdmap,drwctx, dst_x+already_blted_width, dst_y-drawn_height, ext_dstx_base, drawn_height,0,0,drwctx_mask,NULL );
						bit_blt_standard(g_extdmap,drwctx, dst_x+already_blted_width, dst_y-drawn_height, ext_dstx_base, drawn_height,0,0,drwctx_mask,NULL );
						already_blted_width += ext_dstx_base;
						ext_dstx_base = 0;
					}
					//次の文字へポインタを進める
					++drwstring;
					//拡大コピー処理
//					make_blew_up_image(
//						pix_mem , width , height ,
//						(u_char*)(g_extdmap.get_pixel_buffer()), g_extdmap.get_width(), g_extdmap.get_bytes_per_line(), g_extdmap.get_height(),
//						ext_dstx_base, 0 , multiplier_x, multiplier_y, blew_up_image);
#ifdef _LINUX						//avinash
					make_blew_up_pixel_image(
						pix_mem , width , height ,
						blew_up_image, 2048, bytes_per_line*multiplier_x, 256,
						ext_dstx_base, 0 , multiplier_x, multiplier_y);

#else
					make_blew_up_pixel_image(
						pix_mem , width , height ,
						blew_up_image, 2048, bytes_per_line*multiplier_x, 448,
						ext_dstx_base, 0 , multiplier_x, multiplier_y);
#endif
					//次の文字の表示位置をセット
					ext_dstx_base += width * multiplier_x;
					//描画済みの幅を更新
					//注：この処理をパディング適用のあとに移動してはならない。
					//    最後の文字の後ろにさらにパディングを加算するのは誤りであるため。
					//drawn_width = already_blted_width + ext_dstx_base;
					//パディングの指定がある場合はそれを適用
					if(pad_array != NULL)
					{
						ext_dstx_base += *pad_array;
						++pad_array;
					}
					++chars_processed;
//					bit_blt(g_extdmap,drwctx, dst_x+already_blted_width + drawn_width, dst_y-drawn_height, width * multiplier_x, drawn_height,0,0,drwctx_mask,blew_up_image );
					bit_blt_standard(g_extdmap,drwctx, dst_x+already_blted_width + drawn_width, dst_y-drawn_height, width * multiplier_x, drawn_height,0,0,drwctx_mask,blew_up_image );	//NSV3 porting: call to store points in array
					drawn_width += width*multiplier_x;

				}
				//未転送の文字が残っている場合はBitBLTする
				if ( ext_dstx_base != 0 ){

//					bit_blt(g_extdmap,drwctx, dst_x+already_blted_width + count* drawn_width, dst_y-drawn_height, ext_dstx_base, drawn_height,0,0,drwctx_mask,pix_mem );		//[NSV3 Porting]: TBD
				}
//====================================================
//[NSV3 Porting]: to draw & free a gloabal array
//====================================================
#ifdef _LINUX
				DrawStd_Font(drwctx);		//NSV3 porting: to draw
				Free_var();					//NSV3 porting: free global array
#endif
				num_chars_to_be_drawn = chars_processed;
				return SUCCESS;
			}

//		static void make_blew_up_image (
//			const u_char*	src_image,		///< [in]	�g�匳�̃s�N�Z���C���[�W
//			size_t			src_width,		///< [in]	�g�匳�s�N�Z���o�b�t�@�̉������̃T�C�Y(�s�N�Z��)
//			size_t			src_height,		///< [in]	�g�匳�s�N�Z���o�b�t�@�̏c�����̃T�C�Y(�s�N�Z��)
//			u_char*			dst_image,		///< [out]	�g�傳�ꂽ���ʂ��i�[�����s�N�Z���o�b�t�@
//			size_t			dst_width,		///< [in]	�g�傳�ꂽ���ʂ��i�[�����s�N�Z���o�b�t�@�̉������̃T�C�Y(�s�N�Z��)
//			size_t			dst_width_bytes,///< [in]	�g�傳�ꂽ���ʂ��i�[�����s�N�Z���o�b�t�@��1���C���̃o�C�g��(�o�C�g)
//			size_t			dst_height,		///< [in]	�g�傳�ꂽ���ʂ��i�[�����s�N�Z���o�b�t�@�̏c�����̃T�C�Y(�s�N�Z��)
//			size_t			dst_x_from,		///< [in]	�s�N�Z���o�b�t�@�̂��̍��W����O���t�f�[�^���i�[���܂�
//			size_t			dst_y_from,		///< [in]	�s�N�Z���o�b�t�@�̂��̍��W����O���t�f�[�^���i�[���܂�
//			int				multiplier_x,	///< [in]	�������̊g�嗦
//			int				multiplier_y, 	///< [in]	�c�����̊g�嗦
//			u_char*	des_image)
//		{
//			u_int16 _16;    u_int32 _32;    u_int64ty_t _64;
//			int index = 0;
//			for (int i = 0; i < (src_height*(src_width/8)); i++)
//			{
//				switch ( multiplier_x )
//				{
//					///	@note	�\�[�X�摜��1�o�C�g��P���Ɂu(���g�嗦)�o�C�g�v�Ɋg��R�s�[���Ă͂����Ȃ�!!<!--
//					///		-->	�e���C�����Ƃ�1�o�C�g���E�Ƀp�f�B���O����K�v������̂ŁA<!--
//					///		-->	���Ƃ��Ή�4�h�b�g�̉摜��2�{�Ɋg�債���Ƃ��́A<!--
//					///		-->	"1100****(*�͖��g�p�r�b�g)"->"11110000 ********"�̂悤�ɂȂ�A<!--
//					///		--> 2�o�C�g�R�s�[�����1�o�C�g�̃o�b�t�@�I�[�o�[�����ƂȂ�B<!--
//					///		-->	�K�� safe_bitarray_copy �ŃR�s�[���邱�ƁB
//					case 1:	//�o�b�t�@�I�[�o�[�����̐S�z�͂Ȃ�
//						*(des_image+index) = *(src_image + i);
//						index++;
//						for (int j = 1; j < multiplier_y; j++){
//							*(des_image+index) = *(src_image + i);
//							index++;
//						}
//						break;
//					case 2:
//						_16 = blow_up_bitarray_2x ( src_image[i] );
//						for (int j = 0; j < multiplier_y; j++){
//							fast_2_byte_copier::execute(&_16, (void *)(des_image+index));
//							index+=2;
//						}
//						break;
//					case 3:
//						_32 = blow_up_bitarray_3x ( src_image[i] );
//						for (int j = 0; j < multiplier_y; j++){
//							fast_3_byte_copier::execute(&_32, (void *)(des_image+index));
//							index+=3;
//						}
//						break;
//					case 4:
//						_32 = blow_up_bitarray_4x ( src_image[i] );
//						for (int j = 0; j < multiplier_y; j++){
//							fast_4_byte_copier::execute(&_32, (void *)(des_image+index));
//							index+=4;
//						}
//						break;
//					case 8:
//						_64 = blow_up_bitarray_8x (src_image[i]);
//						for (int j = 0; j < multiplier_y; j++){
//							fast_8_byte_copier::execute(&_64, (void *)(des_image+index));
//							index+=8;
//						}
//						break;
//				}
//			}
//		}

			error_code get_string_boundingbox(
				u_int32 attrib,
				const u_int16* drwstring,
				size_t &num_chars_to_be_drawn,
				const int16 pad_array[],
				GFX_DIMEN &drawn_width,
				GFX_DIMEN &drawn_height,
				bool prerasterize_flag ) const
			{
				// 指定されたフォント属性から横、縦の拡大率を取得する
				int	multiplier_x, multiplier_y;
				if(!parse_zoom_attribute ( attrib , multiplier_x , multiplier_y ))
				{
					drawn_width = drawn_height = 0;
					return -1;
				}

				// 拡大後の高さを求める
				drawn_height = static_cast<GFX_DIMEN>(default_height * multiplier_y);

				// 全ての文字の幅の和を求める
				drawn_width = 0;
				u_int16 wc;
				while ( num_chars_to_be_drawn-- != 0)    //<指定された文字数までしか調べない
				{
					if (*drwstring == 0)  { break; }        //< NULL文字で終了
					else                  { wc = *drwstring; } //< 描画される文字列を参照
					//グリフデータを取得
					size_t  width, height, bytes_per_line;
					this->get_raster_image( wc, width, height, bytes_per_line);
					//幅を加算
					drawn_width += width;
					//次の文字へポインタを進める
					++drwstring;
				}
				// 幅に拡大率を適用し、拡大後の幅を求める
				drawn_width *= multiplier_x;

				return SUCCESS;
			}

			///	@see	font_base::get_internal_bpp()
			unsigned int get_internal_bpp() const { return 1; }

			///	@see	font_base::get_internal_coding_method()
			unsigned int get_internal_coding_method() const { return GFX_CM_1BIT; }


	private:
		///	@brief	グリフデータがなかったときに代わりに表示する「豆腐」のビットマップデータ
		///	@note	最大64×128ピクセルまで対応（1024=64/8*128)
		static const u_char tofu[1024];
		///	@brief	グリフデータがなかったときに代わりに表示する「豆腐」のビットマップデータを指すポインタを取得します
		static const u_char* get_tofu()
		{
			return tofu;
		}

		/// グリフデータのデフォルトの高さと幅を調べます
		///	@note	この関数は、このフォントがサポートしない文字について
		///		豆腐（■）を表示する際に、そのサイズを決定するために用います。
		///		このフォントがサポートする文字については、get_raster_image関数で
		///		w, h引数に得られる結果を利用してください。
		void get_default_raster_image_size(u_int16 wc, size_t &w, size_t &h) const
		{
			if( is_half_width_char_by_default(wc) )
				w = default_half_width;
			else
				w = default_full_width;
			h = default_height;
			return;
		}

		/// このフォントがサポートしない文字について、
		/// 半角として扱うべき文字かどうかを判定します
		bool is_half_width_char_by_default(u_int16 wc) const
		{
			//Unicodeで規定されている半角文字範囲に入っているならばtrue
			if( wc >= 0x0000  &&  wc <= 0x050F  ||
				wc >= 0xFF61  &&  wc <= 0xFFDC )
				return true;
			//それ以外の場合はfalseを返す
			return false;
		}

	private:
		///	フォント名
		char*		name;
		///	フォントブロックの配列
		vector<raster_font_block*>	raster_font_blocks;
		///	デフォルトの半角文字幅
		size_t		default_half_width;
		///	デフォルトの全角文字幅
		size_t		default_full_width;
		///	デフォルトの文字高
		size_t		default_height;

		///	テンポラリドローマップ
//		static draw_map g_extdmap;

		/// 単体テストのための関数の friend 宣言
		friend void ::omron_ns__raster_font_class_test();
	};

	//#####################################################
	//#####################################################
	///	@brief	ラスタフォントを最初の一度だけ初期化し、プログラム終了時には自動的に終了処理を行います。
	///	@note	この初期化用クラスはマルチサイズラスタフォントの初期化も行います
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class raster_font_initializer
	{
	public:
		///	@brief	raster_font_initializer クラスの唯一のインスタンスを取得します
		static raster_font_initializer& get_instance()
		{
			if(p_only_instance.get()==NULL) {
				p_only_instance = std::auto_ptr<raster_font_initializer>(new raster_font_initializer);
			}
			return *p_only_instance;
		}

		///	ラスタフォントを1度だけ初期化します
		///	@param	font_list	[out]	ラスタフォントオブジェクトへのポインタが格納される動的配列。<!--
		///				-->既存のフォントの後ろにラスタフォントを追加します
		bool init_once(vector<font_base*> &font_list)
		{
			//途中で失敗したときにこの関数で追加したフォントをキャンセルするために、旧のサイズを保存しておく
			unsigned long original_size = font_list.size();

			if(add_fonts(font_list)) {
				valid_flag = true;
			} else {
				//途中で失敗したら元に戻す
				font_list.resize(original_size);
			}
			return true;
		}

	private:
		///	@brief	コンストラクタ
		///	@note	Singleton クラスのため、コンストラクタは private です
		raster_font_initializer() : valid_flag(false)
		{ }

		///	@brief	デストラクタ
		///	@note	Singleton クラスのため、デストラクタは private です
		~raster_font_initializer()
		{ }

		///	@brief	font_information データモジュールの情報を元にフォントオブジェクトを生成してリストに追加します
		bool add_fonts(vector<font_base*> &font_list)
		{
			char* fontinfo = NULL; // font_informationデータモジュールが存在した場合はその内容をコピーする。さもなくば、デフォルトのフォント定義をコピーする。
			//font_informationデータモジュールのリンク
			//フォント情報を別のバッファにコピー
			mh_com* mod_header;  void *mod_exec;
			if ( link_module(font_info_file_path, mod_header, mod_exec)  ==  SUCCESS ) {
//				fontinfo = new char[strlen(reinterpret_cast<const char*>(mod_exec))+1];
//				strcpy(fontinfo,reinterpret_cast<const char*>(mod_exec));
				FILE *fp = fopen("/fr0/font/font_information", "r");		//[NSV3 Porting]: temp change for FONT load
				if(fp){
					fseek(fp, 0, SEEK_END);
					int size = ftell(fp);
					fontinfo = new char[size+1];					//[NSV3 Porting]: temp change for FONT load
					memcpy(fontinfo, mod_exec, size);			//[NSV3 Porting]: temp change for FONT load
				}

#if defined (_OS9000)
				_os_unlink(mod_header);

#elif defined (_WIN32)
				os9_module_directory::get_instance().unlink_module(mod_header);
#endif
			} else {
				//デフォルトのフォント情報を作成
				fontinfo = new char[512];
				if(fontinfo==NULL) return false;
				strncpy(fontinfo,default_font_info,512);
				fontinfo[511]='\0';
			}
			//フォント数を取得
			const char* font_num_str = strtok(fontinfo,"\t\n");
			unsigned long font_num = atol(font_num_str);

			//フォントへのポインタを保持するための領域を確保
			unsigned long original_font_list_size = font_list.size();
			font_list.resize(original_font_list_size+font_num, NULL);
			for(unsigned long i=font_list.size()-font_num; i<font_list.size(); ++i)
			{
				const char* font_name = strtok(NULL,"\t\n");
				const char* block_num = strtok(NULL,"\t\n");
				if(font_name==NULL||block_num==NULL) return false;//throw exception();
				//フォント名が!で始まるものはマルチサイズラスタフォント
				if(font_name[0]=='!') {
					font_list[i] = new multisize_raster_font(&font_name[1]);
				} else {
					font_list[i] = new raster_font(font_name);
				}
			}
			for(;;)
			{	//フォントブロックをロードしてフォントオブジェクトに登録する
				const char* font_name = strtok(NULL,"\t\n");
				const char* module_name = strtok(NULL,"\t\n");
				if(font_name==NULL||module_name==NULL) break;
				//指定のフォント名を持つラスタフォントオブジェクトを探し、そこにフォントブロックを追加する
				font_base* target_font = NULL;
				for(size_t i=original_font_list_size; i<font_list.size(); ++i)
				{
					if(font_name[0]=='!') { ++font_name; }
					if(strcmp(font_list[i]->get_name(),font_name)==0) {
						target_font = font_list[i];
						break;
					}
				}
				if(target_font==NULL) { delete []fontinfo;  return false; } //throw exception(); //<正しいフォントファイルの場合はあり得ない

				bool result = false;
				if(target_font->get_type()==font_base::FONT_TYPE_RASTER) {
					result = dynamic_cast<raster_font*>(target_font)->add_raster_font_block(module_name);
				} else {
					result = dynamic_cast<multisize_raster_font*>(target_font)->add_raster_font_block(module_name);
				}
				if(!result) { delete []fontinfo;  return false; }// throw exception();
			}
			delete []fontinfo;

			return true;
		}

	private:
		///	唯一のインスタンス
		static std::auto_ptr<raster_font_initializer>	p_only_instance;
		///	ラスタフォントが正しく初期化されているかどうかのフラグ
		bool         valid_flag;
		///	デフォルトのフォント情報
		static const char* default_font_info;
		///	フォント情報が入っているパス(WIN32)またはモジュール名(OS9)
		static const char* font_info_file_path;

		///	std::auto_ptr が private デストラクタにアクセスできるようにするためのfriend宣言
		friend class std::auto_ptr<raster_font_initializer>;
	};
}
