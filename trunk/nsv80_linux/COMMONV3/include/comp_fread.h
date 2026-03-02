//****************************************************************************
//*				(C) Copyright OMRON Corporation. 2002						 *
//*					All Rights Reserved										 *
//*--------------------------------------------------------------------------*
//*			ターゲット：ＮＳシリーズランタイムライブラリ					 *
//****************************************************************************
/// 圧縮画面ﾌｧｲﾙ読出し用ﾍｯﾀﾞﾌｧｲﾙ
/**
 * @file Comp_Fread.h
 * 通常のﾌｧｲﾙ読出し(fread)/ﾌｧｲﾙｼｰｸ(fseek)を圧縮画面ﾌｧｲﾙ読出し(Comp_Fread)
 * /ﾌｧｲﾙｼｰｸ(Comp_Fseek)に置き換える為のﾍｯﾀﾞﾌｧｲﾙ。
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* Vx.xx * <xx> * 02/07/28 * 新規作成                             * MMI石原 *
//* V4.00 * <xx> * 02/12/25 * メモリからの読み込みに対応           * ILC清水 *
//****************************************************************************
#include <stdio.h>

#ifdef _OS9000
	#include <types.h>
#endif

//****************************************
//	define 定義
//****************************************
#ifndef DEF_COMP_FREAD
#define fread(a,b,c,d) comp_fread(a,b,c,d)
#define fseek(a,b,c) comp_fseek(a,b,c)
#endif

/// init_comp_fread()ﾘﾀｰﾝｺｰﾄﾞ定義
#define	INIT_SUCCESS			0		///< 正常終了
#define	INIT_ERR_MAXFILES		-1		///< 初期化失敗(OPEN上限越え)
#define	INIT_ERR_NOTCOMPRESSED	-2		///< 初期化失敗(非圧縮)
#define	INIT_ERR_MEMFILEINFO	-10		///< ﾒﾓﾘ不足(ﾌｧｲﾙ情報)
#define	INIT_ERR_MEMREADBUF		-11		///< ﾒﾓﾘ不足(readﾊﾞｯﾌｧｴﾘｱ)
#define	INIT_ERR_MEMFRAGS		-12		///< ﾒﾓﾘ不足(ﾌﾗｸﾞﾒﾝﾄｴﾘｱ)

/// comp_fseek()ﾘﾀｰﾝｺｰﾄﾞ定義
#define	SEEK_SUCCESS			0		///< ｼｰｸ成功
#define	SEEK_ERROR				1		///< ｼｰｸ失敗

/// comp_fread()の読み込みモード
#define READ_FILE				0		///< 圧縮無しでﾌｧｲﾙから読み込み
#define READ_FILE_COMP			1		///< 圧縮有りでﾌｧｲﾙから読み込み
#define READ_MEM				2		///< 圧縮無しでﾒﾓﾘから読み込み
#define READ_MEM_COMP			3		///< 圧縮有りでﾒﾓﾘから読み込み

//****************************************
//	ﾌﾟﾛﾄﾀｲﾌﾟ 宣言
//****************************************
size_t comp_fread(void *, size_t, size_t, FILE *);
int init_comp_fread(FILE *, int);
void term_comp_fread(void);
int comp_fseek(FILE *, long int, int);

int init_comp_fread_Mem(int, unsigned char *);
void Set_Read_Mode(int);


