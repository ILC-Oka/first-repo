/** @file
	@brief	画像キャッシュ機能外部公開インタフェース
	@author TAKAHASHI Dasiuke (OMRON HMI)
	@date	Jan. 31. 2008
	@note	内部で maui_jpg.l(maui_jpg5.l), image_loader.l(image_loader_ns5.l) を使用します。
*/

#ifndef _IMAGE_CACHE_API_H_
#define _IMAGE_CACHE_API_H_

#ifndef _LINUX
#include <MAUI/MAUI.H>
#endif

#if defined (__cplusplus)
extern "C" {
#endif

#ifdef NB_V1
bool is_cache(char *name, unsigned int width, unsigned int height, bool is_org_size);
char* cache_data(char *name, unsigned int width, unsigned int height, char *data, bool is_org_size);
char* get_cache_data(char *name, unsigned int *width, unsigned int *height, bool is_org_size);
void clear_cache();
#else
bool is_cache(char *name, unsigned int width, unsigned int height);
void cache_data(char *name, unsigned int width, unsigned int height, char *data);
char* get_cache_data(char *name, unsigned int *width, unsigned int *height);
void clear_cache();
#endif


	/** 画像キャッシュAPIで使用する真偽値型 */
	typedef int IMG_CACHE_BOOL;

	/** オリジナルサイズの画像を要求する場合に、幅と高さの両方にこの値を指定します */
#define IMG_CACHE_ORIGINAL_SIZE (0xFFFFFFFF)


	/**
		@brief 画像キャッシュAPIを初期化します
		@return 初期化が正常に終了すれば0以外が、失敗すれば0が返ります
		@note color は 0x8000 を指定します。（V8用の場合）
		@note 従来存在した引数 memsize は、シェードメモリAPIの不具合に絡む修正で不要となりました。
	*/
    IMG_CACHE_BOOL img_cache_init (
    	GFX_DEV_ID	gfxdevid,	/**< [in] グラフィックデバイスのID */
    	u_int32		color		/**< [in] このメモリカラーからメモリを確保します */
    );

	/**
		@brief 画像キャッシュAPIを終了します
	*/
    void img_cache_term ( void );

	/**
		@brief	指定の画像ファイルの指定の大きさのDMAPを取得します
		@return 成功した場合は有効なドローマップのポインタが、失敗した場合はNULLが返ります。
		@note	この関数で取得したポインタは、次に再度この関数を呼ぶときまで有効です。
		@note	この関数で取得したドローマップは破壊しないでください。
		@note	オリジナルサイズのドローマップを得るときには、 width と height の<strong>両方</strong>に IMG_CACHE_ORIGINAL_SIZE を指定します。（※片方だけに指定しても無効です）
	*/
	GFX_DMAP* img_cache_get_dmap (
		const char*		filepath,	/**< [in] 画像ファイル名 */
		GFX_DIMEN		width,		/**< [in] この幅のドローマップを取得します（単位：ピクセル） */
		GFX_DIMEN		height		/**< [in] この高さのドローマップを取得します（単位：ピクセル） */
	);
	
	/**
		@brief	画像キャッシュをクリアします
	*/
	void img_cache_clear ( void );

	/**
		@brief	キャッシュ領域内にドローマップを生成します
		@note	この関数はファイルでない画像（テキストのラスタライズ結果など）を<!--
		    -->キャッシュしたい場合において、仮想のパスをその画像に割り当ててキャッシュする場合に、<!--
			-->使用します。
		@note	ピクセルメモリも割り当てます。
	*/
	GFX_DMAP* img_cache_create_dmap (
		const char*		virtual_filepath,	/**< [in] 作成するドローマップに関連づける仮想パス */
		GFX_DIMEN		width,		/**< [in] この幅のドローマップを取得します（単位：ピクセル） */
		GFX_DIMEN		height,		/**< [in] この高さのドローマップを取得します（単位：ピクセル） */
		GFX_CM          coding_method	/**< [in] ピクセルあたりのビット数を指定します */
	);

	/**
		@brief 画像ファイルに設定されている透過色を取得します
		@retval 0xFFFFFFFF 透過色設定なし
		@retval	それ以外   透過色の GFX_RGB 値
	*/
	GFX_RGB img_cache_get_transparent_color ( const char* filepath );


	/**
		@brief キャッシュの状態を標準出力にダンプします (NDEBUGが定義されている場合は何も表示しません)
	*/
	void img_cache_dump ( void );
#if defined (__cplusplus)
} //extern "C"
#endif

#endif //#ifndef _IMAGE_CACHE_API_H_
