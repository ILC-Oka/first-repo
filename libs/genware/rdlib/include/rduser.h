/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#ifndef _RDUSER_H_
#define _RDUSER_H_

/* 以下の変数はシステムに合わせて変更ください */
typedef signed char INT8;
typedef unsigned char UINT8;
typedef short INT16;
typedef unsigned short UINT16;
typedef int INT32;
typedef unsigned int UINT32;

typedef UINT16 RDST_HANDLER_RET;    /* 状態遷移ハンドラの戻り値に使用する変数。上位8ビット:親状態ID、下位8ビット：状態ID */
typedef UINT32 RDST_EVENT_ID;       /* イベントIDとして使用する変数 */
typedef void* RDST_LPARAM;          /* 状態遷移ハンドラ呼び出し時に引数として使用する変数   */
typedef void* RDST_UPARAM;          /* 状態遷移ハンドラ呼び出し時に引数として使用する変数   */
typedef UINT8 RDST_STATE_ID;        /* 状態IDとして使用する変数                             */
typedef INT32 RDST_RESULT;          /* RD-LIBの関数の戻り値として使用する変数               */

typedef UINT16 RDST_HANDLER_NO;     /* ハンドラ番号 */
typedef UINT8 RDST_TABLETYPE;       /* ハンドラ関数テーブル種別(8bit型/16bit型) */

typedef UINT16 RDST_EVENT_NUM;      /* 状態遷移表内イベント数 */

#define RDST_TABLETYPE_8BIT     0
#define RDST_TABLETYPE_16BIT    1

#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL ((void *)0) 
#endif/*__cplusplus*/
#endif

#endif /* _RDUSER_H_ */
