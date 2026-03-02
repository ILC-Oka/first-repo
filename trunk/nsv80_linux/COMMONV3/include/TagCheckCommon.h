// ==========================================================================
// @(h) TagCheckCommon.h 			ver 01.00 ( 2008.02.25 kajikawa )

// @(s)
// ﾀｸﾞ照合用ヘッダー
// 本ファイルはﾀｸﾞ照合結果表示画面で使用する
// 構造体に関するヘッダーファイルである。
//
// ==========================================================================

// 2008.02.25	kajikawa 新規作成
// ==========================================================================

#define MAKE_TAGCOMP_PATH_FNAME	 "/r0/TagCmpEr.lst"	/*	タグ照合結果リストファイル	*/
#define MAKE_TAGCOMP_PATH_TFNAME "/r0/TagCmpEr.log"	/*	タグ照合結果ログファイル	*/


enum TAG_COMP_ERRNO {		//タグ照合結果のエラーメッセージID
	IGNORE_TAG = -1,	//タグ（ホスト）を無視させるためのID
	TAG_CMP_SUCCESS = 0,//一致
	NO_TAG,				//ﾀｸﾞ変数なし
	DIFF_DATA_TYPE,		//ﾃﾞｰﾀﾀｲﾌﾟエラー
	DIFF_ARRAY_SIZE,	//配列ｻｲｽﾞエラー
	DIFF_STRING_SIZE,	//STRINGｻｲｽﾞエラー
	TAG_COMM_ERROR,		//通信エラー
	TOO_MANY_TAGS,		//タグ個数が多すぎるエラー
	TAG_NOT_SUPPORT,	//タグサポートしていないハードウエア
	NO_TAG_PROJECT,		//プロジェクトデータが削除されたエラー
}; 
