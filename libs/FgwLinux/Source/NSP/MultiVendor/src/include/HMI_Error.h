/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _HMI_ERROR_H_
#define _HMI_ERROR_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*-------------------------------------------------------------
 * HMIレスポンスコード詳細
 *-------------------------------------------------------------*/
#define	HMI_OK					0x0000	/* 正常レスポンス							*/

/* HMI Adapterのエラーコード */
#define	HMI_ADPERR_0101			0x0101	/* 通信接続が有効でない						*/
#define	HMI_ADPERR_0200			0x0200	/* これ以上有効な手段がない					*/
#define	HMI_ADPERR_0201			0x0201	/* 与えられたインターフェイスが正しくない	*/
#define	HMI_ADPERR_0202			0x0202	/* 与えられたインターフェイスが多い			*/
#define	HMI_ADPERR_0204			0x0204	/* すでに接続されている						*/
#define	HMI_ADPERR_0381			0x0381	/* adapterの重大な内部エラー				*/
#define	HMI_ADPERR_0800			0x0800	/* adapter busy								*/
#define	HMI_ADPERR_4001			0x4001	/* 無効な処理である							*/
#define	HMI_ADPERR_4002			0x4002	/* 通信接続が有効でない						*/
#define	HMI_ADPERR_4004			0x4004	/* MPI接続が破壊されている					*/
#define	HMI_ADPERR_8105			0x8105	/* 無効なアドレスである						*/
#define	HMI_ADPERR_8500			0x8500	/* 正しくないPDUサイズである				*/
#define	HMI_ADPERR_D802			0xD802	/* 作業が存在しない							*/
#define	HMI_ADPERR_FFCF			0xFFCF	/* functionパラメータが無効である			*/
#define	HMI_ADPERR_FFFD			0xFFFD	/* 不明なfunctionである						*/
#define	HMI_ADPERR_FFFE			0xFFFE	/* 不明なエラーである						*/
#define	HMI_ADPERR_FFFF			0xFFFF	/* タイムアウト								*/

/* start_toolコマンド独自ののエラーコード */
#define	HMI_TOOLERR_0313		0x0313	/* ボーレートが正しくない					*/
#define	HMI_TOOLERR_0314		0x0314	/* HASが正しくない							*/
#define	HMI_TOOLERR_0315		0x0315	/* MPI/Profibusエラー						*/
#define	HMI_TOOLERR_031A		0x031A	/* MPI/Profibusに接続されていない			*/
#define	HMI_TOOLERR_031B		0x031B	/* MPI/Profibusエラー						*/
#define	HMI_TOOLERR_031E		0x031E	/* profileが見つからない					*/
#define	HMI_TOOLERR_03FF		0x03FF	/* 検索中busprofileの最後である				*/

/* S7-CPUのエラーコード */
#define	HMI_CPUERR_8001			0x8001	/* このモード中で許されない操作である		*/
#define	HMI_CPUERR_8100			0x8100	/* remote stationのための作業が不明である	*/
#define	HMI_CPUERR_8101			0x8101	/* CPUハードウェアエラー					*/
#define	HMI_CPUERR_8103			0x8103	/* 許されていないオブジェクトにアクセスした	*/
#define	HMI_CPUERR_8104			0x8104	/* 前後の関係がサポートされていない			*/
#define	HMI_CPUERR_8106			0x8106	/* データタイプがサポートされていない		*/
#define	HMI_CPUERR_8107			0x8107	/* データタイプが無効である					*/
#define	HMI_CPUERR_810A			0x810A	/* オブジェクトが存在しない					*/
#define	HMI_CPUERR_8301			0x8301	/* CPU中にこれ以上有効なメモリがない		*/
#define	HMI_CPUERR_8404			0x8404	/* 重大エラー								*/
#define	HMI_CPUERR_8702			0x8702	/* オブジェクトアクセスが拒否された			*/
#define	HMI_CPUERR_D201			0xD201	/* block nameによるSyntax error				*/
#define	HMI_CPUERR_D202			0xD202	/* function parameterによるSyntax error		*/
#define	HMI_CPUERR_D203			0xD203	/* block typeによるSyntax error				*/
#define	HMI_CPUERR_D204			0xD204	/* 有効なデータブロックに接続できない		*/
#define	HMI_CPUERR_D209			0xD209	/* ブロックが存在しない						*/
#define	HMI_CPUERR_D20E			0xD20E	/* さらに先のブロックが無効である			*/
#define	HMI_CPUERR_D210			0xD210	/* ブロック番号が無効である					*/
#define	HMI_CPUERR_D241			0xD241	/* 保護レベルが小さすぎる					*/
#define	HMI_CPUERR_D406			0xD406	/* 情報が存在しない							*/
#define	HMI_CPUERR_DC01			0xDC01	/* Time & Dataのフォーマットが正しくない	*/

/* 内部判定のエラーコード */
#define	HMI_BCDERR_230E			0x230E	/* 書き込み値がBCD(0~9)でない				*/


#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _HMI_ERROR_H_ */
