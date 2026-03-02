///	@file
///	@author TAKAHASHI Daisuke  (HMI div. OMRON Corporation)
///	@date	Aug. 1. 2007
///	@brief	ユーザの画面データに指定のページ番号があるかどうかを調べるための関数群を提供します。
#include "IPSSCommonInclude.h"
#ifdef _OS9000
#include <dir.h>
#else //_OS9000
#include <dirent.h>
#endif //_OS9000

#include "page_list_utilities.h"
#define MAKE_IPC_PATH_FNAMEL TEXT("%s/PACKEDDATA.IPC")	// [NSV890]高速転送のIPC画面ﾌｧｲﾙﾊﾟｽ生成用
#ifdef DMALLOC
#include "dmalloc.h"
#endif
///	@return 正しくページ番号を得られた場合にはそのページ番号が、失敗した場合には UINT_MAX が返る。
static inline unsigned int get_page_number_from_filename ( const char* filename )
{
	// ファイル名が短すぎるときは失敗
	if ( strlen(filename)<5 ) { return UINT_MAX; }
	// 先頭5文字が、大文字小文字を問わず "PNLPG" でない場合は失敗
	if (! (	(filename[0]=='P' || filename[0]=='p') &&
			(filename[1]=='N' || filename[1]=='n') &&
			(filename[2]=='L' || filename[2]=='l') &&
			(filename[3]=='P' || filename[3]=='p') &&
			(filename[4]=='G' || filename[4]=='g') )
	) {
		return UINT_MAX;
	}

	const char* start_ptr = filename + 5;
	char* end_ptr;
	unsigned int result = strtol( start_ptr, &end_ptr, 16 );
	//1文字も数値に変換されなかったか、または数値の終わったところが拡張子の区切りでない場合はエラー
	if( start_ptr == end_ptr || *end_ptr!='.' ) {
		return UINT_MAX;
	} else {
		return result;
	}
}


///	@brief	ページ番号の存在情報を作成します
///	@param	page_existence_flags_result	[in]	結果を受け取る unsigned char の配列。この配列の要素数は (最大ページ数÷8) を整数に切り上げた数以上でなければならない。
///	@param	max_page_number				[in]	最大ページ番号。（例）V7.0においては3999を渡す
///	@return	作成に成功した場合は true (0以外), 失敗した場合は false (0)
///	@note	この関数は page_existence_flags_result のオーバーランをチェックしません。
/// @todo 1. 2015.03.08 NSV89:高速転送対応（IPCファイル読出し対応）
/// @todo 2. 2015.03.24 NSV89:最大4000画面（画面3999）より1画面少ない不具合対応
EPL_BOOL make_existing_page_list ( unsigned char* page_existence_flags_result, const unsigned int max_page_number )
{
	size_t			ret;				// ファイルサイズ取得用
	char			szFileName[64];		// ファイル名
	FILE			*fileIPC = NULL;	// IPCファイルポインタ
	unsigned long	ulIPW[2];			// 画面番号のオフセット値とサイズ取得用
	
	// todo 1. IPCファイルを読み出す
	fileIPC = fopen("/fr1/PACKEDDATA.IPC", "rb");
//	printf("[%d]make_existing_page_list fileIPC[%p]\n",__LINE__,fileIPC);
	// IPCファイルがない場合は、これまで通り
	if (fileIPC == NULL){
		DIR *p_dir = opendir("/fr1");
		if ( p_dir == NULL ) { return false; }

		memset ( page_existence_flags_result, 0, (max_page_number+7)/8 );

	while ( dirent *p_dir_entry = readdir(p_dir) )

		{
			unsigned int page_number = get_page_number_from_filename( p_dir_entry->d_name );
			if ( page_number <= max_page_number ) {
				page_existence_flags_result[page_number/8] |= (1<<(page_number%8));
			}
		}
		closedir(p_dir);
	} else {
		// todo 1. IPCファイルを読み出し展開する
		// シートを除く画面のみ対象となる
		;
		memset ( page_existence_flags_result, 0, (max_page_number+7)/8 );
//		printf("make_existing_page_list (max:%d)[",max_page_number);
		// todo 2. 不具合修正[$SW0へ 3999 を書き込んでも、画面3999を表示しない]
		//         max_page_numberが3999なので、条件変更
		for ( unsigned int page_number =0;page_number<=max_page_number;page_number++) {
			//IPWファイルの情報位置に移動する（画面番号に対応するオフセット位置へ）
			// 画面番号に対応するファイル先頭からのオフセット値を取得する
			ret = fread(&ulIPW, sizeof(unsigned long), 2, fileIPC);
			if (ret != 2) {
				continue;
			}
			if( ulIPW[0] != 0x00000000 ) {
				page_existence_flags_result[page_number/8] |= (1<<(page_number%8));
//				printf("%ld,",page_number);
			}
		}
//		printf("]\n");
		fclose(fileIPC);		// IPCファイルクローズ
	}
	return true;
}

///	@brief	指定のページ番号の画面が存在するかを調べます
///	@param	page_existence_flags	[in]	make_existing_page_list で作成したページ存在情報
///	@param	page_number				[in]	存在するかを調べるページの番号
///	@return	指定のページ番号の画面が存在する場合は true (0以外), 存在しない場合は false (0)
///	@note	この関数は page_existence_flags のオーバーランをチェックしません。
///	@note	page_number に make_existing_page_list 関数の max_page_number で指定した値より大きい値を渡した場合の動作は未定義です
EPL_BOOL check_the_page_exists ( const unsigned char *page_existence_flags, const unsigned int page_number )
{
	return	(	page_existence_flags[page_number/8] &
				(1<<(page_number%8))
			) != 0 ;
}
