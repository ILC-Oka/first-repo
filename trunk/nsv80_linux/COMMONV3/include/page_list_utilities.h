///	@file
///	@author TAKAHASHI Daisuke  (HMI div. OMRON Corporation)
///	@date	Aug. 1. 2007
///	@brief	ユーザの画面データに指定のページ番号があるかどうかを調べるための関数群を提供します。


#pragma once

typedef int EPL_BOOL;	/**< 真偽型 */

/**	@brief	ページ番号の存在情報を作成します
	@param	page_existence_flags_result	[in]	結果を受け取る unsigned char の配列。この配列の要素数は (最大ページ数÷8) を整数に切り上げた数以上でなければならない。
	@param	max_page_number				[in]	最大ページ番号。（例）V7.0においては3999を渡す
	@return	作成に成功した場合は true (0以外), 失敗した場合は false (0)
	@note	この関数は page_existence_flags_result のオーバーランをチェックしません。
*/
EPL_BOOL make_existing_page_list ( unsigned char* page_existence_flags_result, const unsigned int max_page_number );


/**	@brief	指定のページ番号の画面が存在するかを調べます
	@param	page_existence_flags	[in]	make_existing_page_list で作成したページ存在情報
	@param	page_number				[in]	存在するかを調べるページの番号
	@return	指定のページ番号の画面が存在する場合は true (0以外), 存在しない場合は false (0)
	@note	この関数は page_existence_flags のオーバーランをチェックしません。
	@note	page_number に make_existing_page_list 関数の max_page_number で指定した値より大きい値を渡した場合の動作は未定義です
*/
EPL_BOOL check_the_page_exists ( const unsigned char *page_existence_flags, const unsigned int page_number );
