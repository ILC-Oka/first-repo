#ifndef _GENVIRONMENT_H_
#define _GENVIRONMENT_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 *	コントロール・図形の複数座標対応(条件コンパイル用)
 */
#ifndef	_USE_MULTI_COORDINATE_
#define	_USE_MULTI_COORDINATE_	0	/* 複数座標対応機能を使用するか否か	*/
									/*	0:使用しない					*/
									/*	0以外:使用する					*/
#endif/*_USE_MULTI_COORDINATE_*/

/*
 *	マルチ出力出力対応(条件コンパイル用)
 */
#ifndef	_USE_OUTPUT_SELECT_
#define	_USE_OUTPUT_SELECT_		0	/* マルチ出力機能を使用するか否か	*/
									/*	0:使用しない					*/
									/*	0以外:使用する					*/
#endif/*_USE_OUTPUT_SELECT_*/

#ifndef	_USE_FLIP_SCREEN_
#define	_USE_FLIP_SCREEN_		0	/* フリップ形式の画面切換を使用するか否か	*/
									/*	0:使用しない					*/
									/*	0以外：使用する					*/
#endif/*_USE_FLIP_SCREEN_*/

/* マルチタスク環境を使用するか否か */
/*#define GMULTITASK*/

#ifndef ENABLE_INTERPOLATION
#define ENABLE_INTERPOLATION    1   /* 補間処理を行うか否か	            */
									/*	1:行う						    */
									/*	1以外：行わない				    */
#endif

/* MouseMoveを使用するか否か */
#ifndef _ENABLE_MOUSEMOVE_
#define _ENABLE_MOUSEMOVE_
#endif/*_ENABLE_MOUSEMOVE_*/

#ifdef __cplusplus
};
#endif

#endif /* _GENIFA_H_ */
