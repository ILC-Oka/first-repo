// extfont.cpp
//	@file
//		@brief	extfont.lの外部公開関数、およびその補助関数を記述します。
//		@author	TAKAHASHI Daisuke (OMRON HMI)
//		@date	2006年1月13日	初版
//		@date	2006年1月23日	release_unicode_font を追加
//								UNIFONT 型を const omron_ns::raster_font* の typedef から const void* の typedef に変更（内部データ構造の隠蔽）
//		@note	This code is only for _OS9000

//#if defined (_OS9000)
#include "Extfontcommon.h"
#include "ns_font_manager.hpp"
#include "ns_prerasterize_id_manager.hpp"
#include "draw_map.hpp"
#include "bit_image_utilities.hpp"
#include "parse_zoom_attribute.hpp"
using namespace omron_ns;
#include "extfont.h"
#include "bit_blt.hpp"

//#include "image_cache_api.h"

// 初期化フラグ
static bool unifont_inited = false;
// @brief	描画用テンポラリドローマップの幅
//	@note	256字まで一気にラスタライズできるようにするため(Fineの8x8を除く)にこのサイズが必要
#if defined (NS5)
	static const GFX_DIMEN EXTDMAP_WIDTH = 384; // 320ではLayoutEngineの不具合により無限ループする可能性がある
												// 360では、LayoutEngineが「1ラインのピクセル数=1ラインのバイト数×8」を前提にしていることと、MAUIのGFX_DMAPのパディングが合わないため却下
#else
	static const GFX_DIMEN EXTDMAP_WIDTH = 16384;
#endif
// @brief	描画用テンポラリドローマップの高さ
//	@note	ArphicMobileFontで高さ255を指定したとき、タイ語とヒンディー語のため縦方向が445ピクセルまで伸びるので、このサイズが必要
static const GFX_DIMEN EXTDMAP_HEIGHT = 448;
// 描画用テンポラリドローマップ(2値フォント用)
draw_map g_extdmap(EXTDMAP_WIDTH, EXTDMAP_HEIGHT);


extern "C"
{
	//	拡張テキストAPIを初期化します
	//	@retval	SUCCESS		初期化は正常に終了しました
	//	@retval	それ以外	初期化に失敗しました。エラーコードをMAUIまたはOS9のエラーコード表で確認してください。
	error_code ext_txt_draw_wcs_init()
	{
		//いったん初期化を走らせる
		font_manager::get_instance();
		// 文字列を連結したイメージを作成するためのドローマップを作成
		// ※実際には既に作成済みのはず。正しく初期化されているかどうかだけをチェックして終了。
		if( g_extdmap.get_last_error_code() == SUCCESS ) {
			unifont_inited = true;
			return SUCCESS;
		} else {
			return g_extdmap.get_last_error_code();
		}
	}

	//	拡張テキストAPIを終了します
	error_code ext_txt_draw_wcs_term()
	{
		unifont_inited = false;
		return SUCCESS;
	}

	// フォントコードを指定してフォントオブジェクトのハンドルを得ます
	UNIFONT create_unicode_font(int mode)
	{		
		if(!unifont_inited)  return NULL;
		return font_manager::get_instance().get_font(mode);
	}

	/* フォント名を指定してフォントのハンドルを得ます
		フォント名を指定してフォントのハンドルを得ます
		@param	font_name	[in]	フォント名（"Rough","Standard","Fine","ProconBts",<!--
								-->	"ProconBtc","ProconLcd","ProconBts-NS5",<!--
								-->	"ProconBtc-NS5","ProconLcd-NS5" のいずれか）
		@return	フォントのハンドル。対応するフォントが見つからない場合は NULL が返ります
	*/
	UNIFONT create_unicode_font_ex(const char* font_name)
	{
		if(!unifont_inited)  return NULL;
		return font_manager::get_instance().get_font(font_name);
	}

	/* フォントハンドルからフォント名を調べます
		@param	font	[in]	フォントのハンドル
		@return	フォント名へのポインタ
	*/
	const char* ext_txt_unifont_to_font_name ( UNIFONT font )
	{
		if(!unifont_inited)  return NULL;
		if(font==NULL)  return NULL;
		return reinterpret_cast<const font_base*>(font)->get_name();
	}

	/* フォントハンドルからフォントの種類を調べます
		@param	font	[in]	フォントのハンドル
		@return	フォントの種類を識別する EXT_TXT_GUT_ で始まる定数
		@sa		extfont.h
	*/
	int ext_txt_get_unifont_type ( UNIFONT font )
	{
		if(!unifont_inited)  return EXT_TXT_GUT_UNKNOWN;
		if(font==NULL)  return NULL;
		switch(reinterpret_cast<const font_base*>(font)->get_type())
		{
			case font_base::FONT_TYPE_RASTER:			return EXT_TXT_GUT_RASTER;			break;
			case font_base::FONT_TYPE_ARPHIC_MOBILE:	return EXT_TXT_GUT_ARPHIC_MOBILE;	break;
			case font_base::FONT_TYPE_7SEG:				return EXT_TXT_GUT_7SEG;			break;
			case font_base::FONT_TYPE_NUM_GOTHIC:		return EXT_TXT_GUT_NUM_RASTER;		break;
			default:									return EXT_TXT_GUT_UNKNOWN;			break;
		}
	}

	//	フォントを解放します
	error_code release_unicode_font(UNIFONT font)
	{
		//初期化されていない場合はエラー
		if ( unifont_inited == FALSE )  return EOS_UNKSVC;
		//現在の実装では、create_unicode_font で何らかのリソースを
		//獲得するわけではないので、ここで解放すべきリソースも当然ない。
		//単純に SUCCESS を返して終了
		return SUCCESS;
	}

	//	文字列を描画します
	//	@param	ret_width	[out]	描画された幅がここに返ります
	//	@param	drwctx		[in]	描画の対象とする描画コンテキスト
	//	@param	drwstring	[in]	描画するUnicode文字列
	//	@param	char_len	[in]	文字列の長さ
	//	@param	dstx		[in]	描画開始位置の左下隅のx座標
	//		@note MAUIのtxt_draw_mbs関数ではベースラインの左端のy座標だが、\
	//			拡張テキストAPIにはベースラインの概念がないため、\
	//			左下隅の座標のx座標として扱う）
	//	@param	dsty		[in]	描画開始位置の左下隅のy座標
	//		@note dstxの注を参照
	//	@param	pad_array	[in]	パディング情報
	//	@param	attrib		[in]	フォント拡大率。またはフォントのサイズ。詳細はシステム仕様書を参照
	//	@param	unifont		[in]	描画に使用するフォントのハンドル
	//	@param	win			[in]	描画対象のウィンドウ（現在この引数は使われていません）

	error_code ext_txt_draw_wcs(
		GFX_DIMEN *ret_width,       DRW_CONTEXT_ID drwctx,
		const u_int16 *drwstring,   size_t *char_len,
		GFX_POS dstx,               GFX_POS dsty,
		const int16 *pad_array,     u_int32 attrib, 
		UNIFONT unifont,            WIN_ID win,
		EXT_TXT_PRERASTERIZE_ID  prerasterize_id )
	{
		//	@todo	フォントすり替えはテストが終わったら削除する
//		font_surikae(unifont,attrib);

		if ( unifont_inited == FALSE )  return EOS_UNKSVC;
		if ( g_extdmap.get_last_error_code() != SUCCESS )
								        return EOS_UNKSVC;
		if ( char_len == NULL )         return EOS_UNKSVC;
		if ( unifont == NULL )          return EOS_UNKSVC;
		if ( drwstring == NULL )        return SUCCESS;

		//返値の初期化
		if( ret_width != NULL )  *ret_width = 0;


		error_code ec;

		GFX_DIMEN pixels_processed_width = 0; //< 実際に描画された幅(ピクセル)がここに入る
		GFX_DIMEN pixels_processed_height = 0; //< 実際に描画された高さ(ピクセル)がここに入る
		bool      bitblt_only_flag = false;
//		if( prerasterize_id != 0  &&  prerasterize_id_manager::get_instance() == prerasterize_id ) {	//[NSV3 Porting]: pixels_processed_width and pixels_processed_height should be zero
//			bitblt_only_flag = true;																	// need to check if anywhere required this condition to be true
//			pixels_processed_width  = prerasterize_id_manager::get_instance().get_prerasterized_width();
//			pixels_processed_height = prerasterize_id_manager::get_instance().get_prerasterized_height();
//		}

		ec = reinterpret_cast<const font_base*>(unifont)->rasterize(
					drwctx, 0, dstx, dsty,
					attrib, drwstring, *char_len,
					pixels_processed_width, pixels_processed_height,
					pad_array);
		
		// ret_widthを実際に描画した幅で更新
		if (ret_width != NULL) {
			*ret_width = pixels_processed_width;
		}
		return SUCCESS;
	}


	//	文字列に外接する矩形のサイズを求めます
	//	@param	drwstring	  [in]	描画するUnicode文字列
	//	@param	char_len	  [in]	文字列の長さ。この文字数以上は描画しません。
	//	@param	attrib		  [in]	フォント拡大率。詳細は parse_zoom_attribute 関数の記述を参照
	//	@param	unifont		  [in]	描画に使用するフォントのハンドル
	//	@param	pad_array	  [in]	パディング情報
	//	@param	string_width  [out]	文字列描画結果の幅
	//	@param	string_height [out]	文字列描画結果の高さ
	//	@param	pre_rasterized_id  [i/o]	有効な EXT_TXT_PRERASTERIZE_ID 型へのポインタを指定すると、<!--
	//		-->同時にラスタライズに必要な補助情報が記録され、そのハンドルがここに格納されます。<!--
	//		-->次に ext_txt_drw_txt() を呼び出すときにこのハンドルを指定すると、ラスタライズにかかる時間を短縮できます。
	error_code ext_txt_get_string_boundingbox(
		const u_int16 *drwstring,   size_t *char_len,
		const int16 *pad_array,     u_int32 attrib, 
		UNIFONT unifont,
		GFX_DIMEN *string_width,    GFX_DIMEN *string_height,
		EXT_TXT_PRERASTERIZE_ID *pre_rasterized_id )
	{
		//	@todo	フォントすり替えはテストが終わったら削除する
//		font_surikae(unifont,attrib);

		if ( unifont_inited == FALSE ){ return EOS_UNKSVC; }
		if ( char_len == NULL )       { return EOS_UNKSVC; }
		if ( unifont == NULL )        { return EOS_UNKSVC; }
		if ( string_width == NULL )   { return EOS_UNKSVC; }
		if ( string_height == NULL )  { return EOS_UNKSVC; }
		if ( drwstring == NULL )      { string_width=0; string_height=0; return SUCCESS; }


		error_code ec = reinterpret_cast<const font_base*>(unifont)->get_string_boundingbox(
				attrib,
				drwstring,
				*char_len,
				pad_array,
				*string_width,
				*string_height,
				pre_rasterized_id != NULL //< プリラスタライズIDを受け取るように指定された場合はラスタライズも行う
				);

		if ( pre_rasterized_id != NULL ) {
			if ( ec==SUCCESS ) {
				*pre_rasterized_id = prerasterize_id_manager::get_instance().create_id(*string_width,*string_height);
			} else {
				*pre_rasterized_id = 0; //失敗した場合はID=0
			}
		}

		return ec;
	}


	//	MobileFontのCJK優先順位を設定します。
	//	@note	現在の実装ではこの関数は単にSUCCESSを返すだけで何もしません。常に日本語優先で表示されます。
	//	@note	Unicodeでは、日本、中国、台湾、韓国で字体が異なる文字が同じコードに振られていることがある。<!--
	//		-->このような場合、どの地域の字体から優先して表示するかを設定する。
	//	@todo	きちんと動作するように実装する
	error_code ext_txt_set_cjk_priority ( ext_txt_cjk_priority_t new_priority )
	{
		return font_manager::get_instance().set_cjk_priority(new_priority);
	}

	//	MobileFontのCJK優先順位を取得します。
	ext_txt_cjk_priority_t ext_txt_get_cjk_priority ()
	{
		return font_manager::get_instance().get_cjk_priority();
	}

	//	@brief	アラーム文字列を描画します
	//	@note	この関数はラスタライズ結果を画像キャッシュに格納します。<!--
	//		-->キャッシュされたデータがある場合、そのデータを使って描画します
	//	@note	この関数を呼び出す前に、img_cache_init() が成功している必要があります
	//	@param	ret_width	[out]	描画された幅がここに返ります
	//	@param	drwctx		[in]	描画の対象とする描画コンテキスト
	//	@param	drwstring	[in]	描画するUnicode文字列
	//	@param	char_len	[in]	文字列の長さ
	//	@param	dstx		[in]	描画開始位置の左下隅のx座標
	//		@note MAUIのtxt_draw_mbs関数ではベースラインの左端のy座標だが、\
	//			拡張テキストAPIにはベースラインの概念がないため、\
	//			左下隅の座標のx座標として扱う）
	//	@param	dsty		[in]	描画開始位置の左下隅のy座標
	//		@note dstxの注を参照
	//	@param	pad_array	[in]	パディング情報
	//	@param	attrib		[in]	フォント拡大率。またはフォントのサイズ。詳細はシステム仕様書を参照
	//	@param	unifont		[in]	描画に使用するフォントのハンドル
	//	@param	win			[in]	描画対象のウィンドウ（現在この引数は使われていません）
	//	@param	alarm_id	[in]	アラーム番号
	//	@param	label_id	[in]	銘板番号
	error_code ext_txt_draw_alarm_wcs_cached(
		GFX_DIMEN *ret_width,       DRW_CONTEXT_ID drwctx,
		const u_int16 *drwstring,   size_t *char_len,
		GFX_POS dstx,               GFX_POS dsty,
		const int16 *pad_array,     u_int32 attrib, 
		UNIFONT unifont,            WIN_ID win,
		EXT_TXT_PRERASTERIZE_ID prerasterize_id,
		unsigned int alarm_id,		unsigned int label_id
		 )
	{
		if ( unifont_inited == FALSE )  return EOS_UNKSVC;
		if ( g_extdmap.get_last_error_code() != SUCCESS )
								        return EOS_UNKSVC;
		if ( char_len == NULL )         return EOS_UNKSVC;
		if ( unifont == NULL )          return EOS_UNKSVC;
		if ( drwstring == NULL )        return SUCCESS;

		//ラスタフォントの場合はキャッシュを探すよりそのままラスタライズした方が計算量が少ない
		const font_base::font_type_t font_type = reinterpret_cast<const font_base*>(unifont)->get_type();
		if ( font_type == font_base::FONT_TYPE_RASTER ||
		     font_type == font_base::FONT_TYPE_NUM_GOTHIC )
		{
			return ext_txt_draw_wcs(ret_width,drwctx,drwstring,char_len,dstx,dsty,pad_array,attrib,unifont,win,prerasterize_id);
		}

		//返値の初期化
		if( ret_width != NULL )  *ret_width = 0;

		error_code ec;

		//キャッシュを探すための仮想パスを生成
		//cache_path のバッファ長はむやみに増やしてはいけない。
		//キャッシュライブラリが管理するパス名の最大長63を超えないよう注意
		char cache_path[64];
		const GFX_CM internal_coding_method = reinterpret_cast<const font_base*>(unifont)->get_internal_coding_method();
		sprintf(cache_path,"/ext_txt/alarm/%4.4x/%2.2x/%8.8x/%8.8x.%8.8d",//<固定長53バイト+NULL
					alarm_id, label_id, unifont, attrib, internal_coding_method );
		
		//キャッシュミスの場合、画像ファイルのDMAPを要求したときは自動でファイルからDMAPが生成されてそれが返されるが、
		//フォントの場合は自力でDMAPを生成してキャッシュに突っ込む必要がある。従って、dmap==NULL となるケースは多い。
		GFX_DMAP *dmap = NULL;	//img_cache_get_dmap(cache_path,IMG_CACHE_ORIGINAL_SIZE,IMG_CACHE_ORIGINAL_SIZE );

		GFX_DIMEN pixels_processed_width; //< 実際に描画された幅(ピクセル)がここに入る
		GFX_DIMEN pixels_processed_height; //< 実際に描画された高さ(ピクセル)がここに入る
		if ( dmap != NULL ){
			pixels_processed_width = dmap->width;
			pixels_processed_height = dmap->height;
		} else {
			//キャッシュ領域にDMAPを作成し、そこに文字列をラスタライズする

			//文字列を囲む矩形の大きさを求め、その分の大きさのDMAPをキャッシュエリアに確保する
			if( prerasterize_id != 0  &&  prerasterize_id_manager::get_instance() == prerasterize_id ) {
				pixels_processed_width  = prerasterize_id_manager::get_instance().get_prerasterized_width();
				pixels_processed_height = prerasterize_id_manager::get_instance().get_prerasterized_height();
			} else {
				ext_txt_get_string_boundingbox(drwstring,char_len,pad_array,attrib,unifont,&pixels_processed_width,&pixels_processed_height,NULL);
			}
			//キャッシュエリアにDMAP確保
#if defined (NS5)
			//dmap = img_cache_create_dmap ( cache_path, pixels_processed_width, pixels_processed_height, internal_coding_method );
#else
			//dmap = img_cache_create_dmap ( cache_path, pixels_processed_width, pixels_processed_height, internal_coding_method );
#endif
			if ( dmap == NULL ) {  return EOS_MEMFUL; }
			//キャッシュエリアのDMAPに対してラスタライズ
			DRW_CONTEXT_PARAMS params;
//			ec = drw_get_context(&params,drwctx);			//[NSV3 Porting]: TBD for GC
			ec = drw_set_context_dst(drwctx,dmap);
			ec = reinterpret_cast<const font_base*>(unifont)->rasterize(
						/*dmap*/drwctx, 0, 0, pixels_processed_height,
						attrib, drwstring, *char_len,
						pixels_processed_width, pixels_processed_height,
						pad_array);
			drw_set_context_dst(drwctx,params.dstdmap);
		}

		//キャッシュエリアのDMAPから最終描画先へBLT
		draw_map src_dmap(dmap);
		bit_blt(src_dmap,drwctx,dstx,dsty-pixels_processed_height,pixels_processed_width,pixels_processed_height,0,0,NULL,NULL);		//[NSV3 Porting]: temp change
	
		// ret_widthを実際に描画した幅で更新
		if (ret_width != NULL) {
			*ret_width = pixels_processed_width;
		}
		return SUCCESS;
	}
}

//#endif // #if defined (_OS9000)
