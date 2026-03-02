/* extfont.h */
/**	@file
		@brief	拡張テキスト API の宣言
		@author	TAKAHASHI Daisuke (OMRON HMI)
		@date	2005年1月13日	初版
		@date	2005年1月17日	リリース版
		@date	2006年1月23日	<ol><li>release_unicode_font を追加
									<li>UNIFONT 型を const omron_ns::raster_font* の typedef から const void* の typedef に変更（内部データ構造の隠蔽）
									<li>NS5用プロコンフォントの定数定義(NS5_FONT_PROCON_BTC, NS5_FONT_PROCON_BTS)を追加
								</ol>
		@date	2006年1月30日	<ol><li>UNIFONT 型を const void* の typedef から const void * const の typedef に変更（UNIFONT型の値自体も変更禁止）
									<li>NS5用プロコンフォントの定数定義(NS5_FONT_PROCON_LCD)を追加
									<li>ext_txt_draw_wcs_ex 関数を削除
									<li>get_unicode_font_ex 関数を追加
								</ol>
		@date	2007年1月24日	<ol>Arphic Mobile Font 対応プロトタイプ版
								</ol>
		@date	2007年1月25日	<ol>Windows環境用のインタフェース定義を追加
								</ol>
		@date	2006年2月6日	<ol><li>ext_txt_unifont_to_font_name を追加（テストのサポート用）
									<li>UNIFONT 型を const void * const の typedef から const void* の typedef に変更（2006年1月30日に変更したものの取り消し）<!--
									-->これは、UNIFONT font;  font = create_unicode_font(1); のような書き方がコンパイルエラーになってしまうため。
								</ol>
*/
#pragma once

#if defined (_OS9000)
//#include "maui_dummy.h"
#elif defined (_WIN32)
#	include <windows.h>
//#	include "_typedef_for_win.hpp"
#endif


/**	アプリケーションがフォントを特定するために用いるフォントハンドル型
	（WindowsでいうHFONTみたいなもの）
*/
typedef const void* UNIFONT;

/**	バウンディングボックスのサイズ計算時にプリラスタライズする場合、プリラスタライズの結果を識別するIDの型
*/
typedef unsigned int EXT_TXT_PRERASTERIZE_ID;

/** 幅を8倍に拡大するフラグ */
#define	EXT_TXT_M8_WIDTH	(0x00080000)
/** 幅を4倍に拡大するフラグ */
#define	EXT_TXT_M4_WIDTH	(0x00040000)
/** 幅を3倍に拡大するフラグ */
#define	EXT_TXT_M3_WIDTH	(0x00020000)
/** 幅を2倍に拡大するフラグ */
#define	EXT_TXT_M2_WIDTH	(0x00010000)
/** 幅を等倍にするフラグ */
#define	EXT_TXT_M1_WIDTH	(0x00000000)
/** 高さを8倍に拡大するフラグ */
#define	EXT_TXT_M8_HEIGHT	(0x00000008)
/** 高さを4倍に拡大するフラグ */
#define	EXT_TXT_M4_HEIGHT	(0x00000004)
/** 高さを3倍に拡大するフラグ */
#define	EXT_TXT_M3_HEIGHT	(0x00000002)
/** 高さを2倍に拡大するフラグ */
#define	EXT_TXT_M2_HEIGHT	(0x00000001)
/** 高さを等倍にするフラグ */
#define	EXT_TXT_M1_HEIGHT	(0x00000000)
/** 幅を2倍に拡大するフラグ（EXT_TXT_M2_WIDTH と同じ） */
#define EXT_TXT_DBL_WIDTH	EXT_TXT_M2_WIDTH
/** 高さを2倍に拡大するフラグ（EXT_TXT_M2_HEIGHT と同じ） */
#define EXT_TXT_DBL_HEIGHT	EXT_TXT_M2_HEIGHT

/**	Petit (プチ)フォントのフォントID （create_unicode_font で使用） */
#define NS_FONT_PETIT       ((const char*)9)
/**	Mini (ミニ)フォントのフォントID （create_unicode_font で使用） */
#define NS_FONT_MINI        ((const char*)11)
/**	Rough フォントのフォントID （create_unicode_font で使用） */
#define NS_FONT_ROUGH       ((const char*)0)
/**	Standard フォントのフォントID （create_unicode_font で使用） */
#define NS_FONT_STANDARD    ((const char*)1)
/**	Fine フォントのフォントID （create_unicode_font で使用） */
#define NS_FONT_FINE        ((const char*)2)
/**	Cシリーズ向けプロコンキーフォントのフォントID （create_unicode_font で使用） */
#define NS_FONT_PROCON_BTC  ((const char*)3)
/**	CSシリーズ向けプロコンキーフォントのフォントID （create_unicode_font で使用） */
#define NS_FONT_PROCON_BTS  ((const char*)4)
/**	プロコン液晶部分用フォントのフォントID （create_unicode_font で使用） */
#define NS_FONT_PROCON_LCD  ((const char*)5)
/**	【NS5専用】Cシリーズ向けプロコンキーフォントのフォントID （create_unicode_font で使用） */
#define FONT_PROCON_BTC_NS5 ((const char*)6)
/**	【NS5専用】CSシリーズ向けプロコンキーフォントのフォントID （create_unicode_font で使用） */
#define FONT_PROCON_BTS_NS5 ((const char*)7)
/**	【NS5専用】プロコン液晶部分用フォントのフォントID （create_unicode_font で使用） */
#define FONT_PROCON_LCD_NS5 ((const char*)8)
/**	スケーラブルゴシック(ARP_MB_GOTHIC)のフォントID （create_unicode_font で使用） */
#define FONT_ARP_MB_GOTHIC  ((const char*)20)
/**	7セグフォント(OMR_COOL_7SEG)のフォントID （create_unicode_font で使用） */
#define FONT_OMR_COOL_7SEG  ((const char*)30)
/**	数値専用ビットマップフォント(OMR_NUM_GOTHIC)のフォントID （create_unicode_font で使用） */
#define FONT_OMR_NUM_GOTHIC ((const char*)10)


/** フォントの種類を特定できなかったことを示します (ext_txt_get_unifont_type で使用) */
#define EXT_TXT_GUT_UNKNOWN          (0)
/** ラスタフォントであることを示します (ext_txt_get_unifont_type で使用) */
#define EXT_TXT_GUT_RASTER           (1)
/** Arphic Mobile Fontであることを示します (ext_txt_get_unifont_type で使用) */
#define EXT_TXT_GUT_ARPHIC_MOBILE    (2)
/** 7セグフォントであることを示します (ext_txt_get_unifont_type で使用) */
#define EXT_TXT_GUT_7SEG             (3)
/** 数値専用ラスタフォントであることを示します (ext_txt_get_unifont_type で使用) */
#define EXT_TXT_GUT_NUM_RASTER       (4)


/** CJK優先順位を指定するための列挙型
*/
typedef enum {
	EXT_TXT_CJK_PRIORITY_JP_CH_TW_KR = 0,	/**< 日本語→簡体字中国語→繁体字中国語(→韓国語) */
	EXT_TXT_CJK_PRIORITY_CH_TW_JP_KR = 1,	/**< 簡体字中国語→繁体字中国語→日本語(→韓国語) */
	EXT_TXT_CJK_PRIORITY_TW_CH_JP_KR = 2	/**< 繁体字中国語→簡体字中国語→日本語(→韓国語) */
} ext_txt_cjk_priority_t;

/*######################################################## */
/*	ここから OS9000 用外部インタフェースの定義             */
/*######################################################## */
#if defined (_OS9000)

#if defined (__cplusplus)
	extern "C" {
#endif
		/**	拡張テキストAPIを初期化します
			@retval	SUCCESS		初期化は正常に終了しました
			@retval	それ以外	初期化に失敗しました。エラーコードをMAUIまたはOS9のエラーコード表で確認してください。
		*/
		error_code ext_txt_draw_wcs_init();

		/**	拡張テキストAPIを終了します */
		error_code ext_txt_draw_wcs_term();

		/** フォントコードを指定してフォントのハンドルを得ます
			@param	mode	[in]	フォントID（NS_FONT_で始まる定数。）
			@return	フォントのハンドル。対応するフォントが見つからない場合は NULL が返ります
		*/
		UNIFONT create_unicode_font(int mode);

		/** フォント名を指定してフォントのハンドルを得ます
			フォント名を指定してフォントのハンドルを得ます
			@param	font_name	[in]	フォント名（"Rough","Standard","Fine","ProconBts",<!--
									-->	"ProconBtc","ProconLcd","ProconBts-NS5",<!--
									-->	"ProconBtc-NS5","ProconLcd-NS5" のいずれか）
			@return	フォントのハンドル。対応するフォントが見つからない場合は NULL が返ります
		*/
		UNIFONT create_unicode_font_ex(const char* font_name);
		
		/** フォントハンドルからフォント名を得ます
			@note	この関数はテストされていません。当面デバッグ用にのみ使用してください。
		*/
		const char* ext_txt_unifont_to_font_name ( UNIFONT font );

		/** フォントハンドルからフォントの種類を調べます
			@param	font	[in]	フォントのハンドル
			@return	フォントの種類を識別する EXT_TXT_GUT_ で始まる定数
		*/
		int ext_txt_get_unifont_type ( UNIFONT font );

		/**	フォントを解放します
			@param	font	[in]	解放するフォントのハンドル
		*/
		error_code release_unicode_font(UNIFONT font);
		
		/**	文字列を描画します */
		error_code ext_txt_draw_wcs(
				GFX_DIMEN *ret_width,       DRW_CONTEXT_ID drwctx,
						const u_int16 *drwstring,   size_t *char_len,
						GFX_POS dstx,               GFX_POS dsty,
						const int16 *pad_array,     u_int32 attrib,
						UNIFONT unifont,            WIN_ID win,
						EXT_TXT_PRERASTERIZE_ID  prerasterize_id );

		/**	アラーム文字列を描画します */
		error_code ext_txt_draw_alarm_wcs_cached(
			GFX_DIMEN *ret_width,		/**< [out]	描画された幅がここに返ります */
			DRW_CONTEXT_ID drwctx,		/**< [in]	描画の対象とする描画コンテキスト */
			const u_int16 *drwstring,	/**< [in]	描画するUnicode文字列 */
			size_t *char_len,			/**< [in]	文字列の長さ */
			GFX_POS dstx,				/**< [in]	描画開始位置の左下隅のx座標 */
			GFX_POS dsty,				/**< [in]	描画開始位置の左下隅のy座標（※ dstxの注を参照） */
			const int16 *pad_array,		/**< [in]	パディング情報 */
			u_int32 attrib,				/**< [in]	フォント拡大率などの描画属性 */
			UNIFONT unifont,			/**< [in]	描画に使用するフォントのハンドル */
			WIN_ID win,					/**< [in]	描画対象のウィンドウ */
			EXT_TXT_PRERASTERIZE_ID prerasterize_id,		/**< [in]	ext_txt_get_string_boundingbox で得た情報も利用して高速にラスタライズする場合、 ext_txt_get_string_boundingbox がpre_rasterized_id に返した値を渡す。渡すべき値がないときには0を渡す。 */
			unsigned int alarm_id,		/**< [in]	アラーム番号 */
			unsigned int label_id		/**< [in]	銘板番号 */
		);


		/**	文字列の描画に必要な矩形のサイズを取得します
			@param	drwstring		[in]	描画するUnicode文字列
			@param	char_len		[in]	文字列の長さ
			@param	pad_array		[in]	パディング情報
			@param	attrib			[in]	フォント拡大率。詳細はparse_zoom_attribute関数の記述を参照
			@param	unifont			[in]	描画に使用するフォントのハンドル
			@param	string_width	[out]	矩形の幅をここに得ます。
			@param	string_height	[out]	矩形の高さをここに得ます。
			@param	prerasterize_id	[out]	ext_txt_draw_wcs で使用可能な補助情報のハンドルをここに得ます。<!--
										-->この情報を必要としない場合はNULLを指定します。
		*/
		error_code ext_txt_get_string_boundingbox(
			const u_int16 *drwstring,   size_t *char_len,
			const int16 *pad_array,     u_int32 attrib, 
			UNIFONT unifont,
			GFX_DIMEN *string_width,    GFX_DIMEN *string_height,
			EXT_TXT_PRERASTERIZE_ID *pre_rasterized_id );


		/**	MobileFontのCJK優先順位を設定します。
			@param	new_priority	[in]	新しいCJK優先順位(EXT_TXT_CJK_PRIORITY_ で始まる定数)
			@sa	ext_txt_cjk_priority_t
			@note	現在の実装ではこの関数は単にSUCCESSを返すだけで何もしません。常に日本語優先で表示されます。
			@note	Unicodeでは、日本、中国、台湾、韓国で字体が異なる文字が同じコードに振られていることがある。<!--
				-->このような場合、どの地域の字体から優先して表示するかを設定する。
		*/
		error_code ext_txt_set_cjk_priority ( ext_txt_cjk_priority_t new_priority );


		/**	MobileFontのCJK優先順位を取得します。
			@return	EXT_TXT_CJK_PRIORITY_ で始まる優先順位を示す定数
			@sa	ext_txt_cjk_priority_t
		*/
		ext_txt_cjk_priority_t ext_txt_get_cjk_priority();

#if defined (__cplusplus)
	}
#endif

/*######################################################## */
/*	ここから WINDOWS 用外部インタフェースの定義            */
/*######################################################## */
#elif defined (_WIN32) /* #if defined (_OS9000) */

#	if defined(O_RSTFNT_EXPORTS)
#		define  IOEM_EXPORT   __declspec(dllexport) 
#	else
#		define  IOEM_EXPORT   __declspec(dllimport) 
#		ifdef _DEBUG
#			pragma comment(lib,"o_rstfnt_d.lib")
#		else	/* #ifdef _DEBUG */
#			pragma comment(lib,"o_rstfnt.lib")
#		endif	/* #ifdef _DEBUG */
#	endif	/* #if defined(O_RSTFNT_EXPORTS) */

#if defined (__cplusplus)
	extern "C"
	{
#endif
		///	@brief	ラスタフォントAPIを初期化します
		///	@retval	TRUE	初期化は成功しました
		///	@retval	FALSE	初期化は失敗しました
		///	@note	フォント情報ファイル font.dat に記載の内容と<!--
		///		-->フォントファイル群に不整合がある場合にも読み込みは<!--
		///		-->失敗します。必ず、MakeFontExで同時に作成された<!--
		///		-->font.dat とフォントファイル群を使用してください。
		///	@note	この関数が失敗した場合、以降の IOEM_ で始まる関数の<!--
		///		-->結果は未定義です。
		IOEM_EXPORT  BOOL  IOEM_InitRasterFont();

		///	@brief	ラスタフォントAPIを終了します
		///	@retval	TRUE	終了処理は成功しました
		///	@retval	FALSE	終了処理は失敗しました
		IOEM_EXPORT  BOOL  IOEM_EndRasterFont();

		///	フォントのハンドルを取得します
		///	@param	szFontName	[in]	フォント名、または NS_FONT_ か FONT_ で始まるフォントID
		IOEM_EXPORT  UNIFONT IOEM_GetFont(const char* szFontName);

		///	描画結果を囲む矩形のサイズを取得します
		///	@retval	TRUE	関数は成功しました
		///	@retval	FALSE	指定されたフォントと属性の組み合わせはサポートされていません
		///	@note	グリフデータのない文字が文字列 drwstring に含まれていても、<!--
		///		-->この関数は FALSE は返しません。この関数はいつでも IOEM_DrawText <!--
		///		-->関数で描画した結果生成されるビットマップの正確な幅と高さを与えます。
		IOEM_EXPORT  BOOL IOEM_GetStringRectSize (
			UNIFONT				unifont,	///<フォントのハンドル（NULL を渡すことはできません）
			unsigned __int32	attrib,		///<フォントの描画属性(ビット0～9=フォントの高さ, ビット16～25=フォントの幅、その他のビットは予約です。予約ビットは必ず0としてください)
			const wchar_t		*drwstring,	///<描画される文字列
			size_t				num_chars_to_be_drawn, ///<この文字数まで描画します
			const __int16		pad_array[],	///<文字のパディング(デフォルトの字間を使用する場合にはNULLを指定してください)
			size_t				&rect_width,	///< 矩形の幅をここに取得します
			size_t				&rect_height	///< 矩形の高さをここに取得します
		);

		///	テキストを描画します
		///	@retval	TRUE	関数は成功しました
		///	@retval	FALSE	指定されたフォントと属性の組み合わせはサポートされていません
		///	@note	グリフデータのない文字が文字列 drwstring に含まれていても、<!--
		///		-->この関数は FALSE は返しません。そのような文字に対する描画結果は<!--
		///		-->未定義です。例えば、ラスタフォントの場合は■(豆腐)が表示され、<!--
		///		-->7セグフォントではスペースが代わりに表示され、<!--
		///		-->ストロークフォントの場合は単に無視されます。<!--
		///		-->ただし、将来にわたってこの動作が変更されない保証はありません。
		IOEM_EXPORT  BOOL IOEM_DrawText (
			HDC					hDstDC,		///<描画先のデバイスコンテキスト
			HDC					hMaskDC,	///<描画先のデバイスコンテキスト
			int					nDstX,		///<描画先の左下のx座標
			int					nDstY,		///<描画先の左下のy座標
			UNIFONT				unifont,	///<フォントのハンドル（NULL を渡すことはできません）
			unsigned __int32	attrib,		///<フォントの描画属性(ビット0～9=フォントの高さ, ビット16～25=フォントの幅、その他のビットは予約です。予約ビットは必ず0としてください)
			const wchar_t		*drwstring,	///<描画される文字列
			size_t				num_chars_to_be_drawn, ///<この文字数まで描画します
			const __int16		pad_array[],	///<文字のパディング(デフォルトの字間を使用する場合にはNULLを指定してください)
			size_t				&rect_width,	///<描画されるの幅(分からない場合は0を指定)
			size_t				&rect_height	///<描画される高さ(分からない場合は0を指定)
			);

		/**	MobileFontのCJK優先順位を設定します。
			@param	new_priority	[in]	新しいCJK優先順位(EXT_TXT_CJK_PRIORITY_ で始まる定数)
			@sa	ext_txt_cjk_priority_t
			@note	現在の実装ではこの関数は単にSUCCESSを返すだけで何もしません。常に日本語優先で表示されます。
			@note	Unicodeでは、日本、中国、台湾、韓国で字体が異なる文字が同じコードに振られていることがある。<!--
				-->このような場合、どの地域の字体から優先して表示するかを設定する。
		*/
		IOEM_EXPORT  BOOL IOEM_SetCjkPriority ( ext_txt_cjk_priority_t new_priority );

		/**	MobileFontのCJK優先順位を取得します。
			@return	EXT_TXT_CJK_PRIORITY_ で始まる優先順位を示す定数
			@sa	ext_txt_cjk_priority_t
		*/
		IOEM_EXPORT  ext_txt_cjk_priority_t IOEM_GetCjkPriority();

		/**	適切なフォントを表示させるために、フォントライブラリにプロジェクトのバージョンを通知します
		*/
		IOEM_EXPORT BOOL IOEM_SetProjectVersion ( unsigned __int16 major_version, unsigned __int16 minor_version );
#if defined (__cplusplus)
	}
#endif

#endif /* #if defined(_OS9000), #elif defined(_WIN32) */
