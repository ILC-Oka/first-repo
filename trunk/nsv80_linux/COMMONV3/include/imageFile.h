/** @file	ImageFile.h
	@brief	BMPキャッシュに関する定義をまとめたもの\n
	@note	2007.09.14 新規作成 \n
*/
#ifndef ___IMAGE_FILE__H___
#define ___IMAGE_FILE__H___

// パスも含めたBMPファイル名の最大文字数
#ifdef RUN_NS5
#define	MAX_IMG_FILENAME		24			///< 画像ﾌｧｲﾙ名最大ｻｲｽﾞ(NS5 24文字)
#else
#define	MAX_IMG_FILENAME		64			///< 画像ﾌｧｲﾙ名最大ｻｲｽﾞ(NS5以外 64文字 ビデオキャプチャがあるため)
#endif

#endif //___IMAGE_FILE__H___
