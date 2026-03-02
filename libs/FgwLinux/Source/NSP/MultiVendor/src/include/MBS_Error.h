/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MBS_ERROR_H_
#define _MBS_ERROR_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*-------------------------------------------------------------
 * MBSレスポンスコード詳細
 *-------------------------------------------------------------*/
/* エラーコード */
#define	MBS_FUNC_ERR			0x01	/* ファンクションコードエラー				*/
#define	MBS_REGISTER_ERR		0x02	/* レジスタ番号不良エラー					*/
#define	MBS_FACTOR_ERR			0x03	/* 個数不良エラー							*/

#define	MBS_DATA_ERR			0x21	/* データ設定エラー							*/
#define	MBS_WRITE_ERR			0x22	/* 書込モードエラー							*/
#define	MBS_MAINCIRCUIT_ERR		0x23	/* 主回路低電圧中書込エラー					*/
#define	MBS_NUMBER_ERR			0x24	/* 定数処理中の書込エラー					*/


#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MBS_ERROR_H_ */
