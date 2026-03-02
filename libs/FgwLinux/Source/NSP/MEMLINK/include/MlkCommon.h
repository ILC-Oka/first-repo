/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _HLK_COMMON_H_
#define _HLK_COMMON_H_

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define	CHR_ESC		(0x1b)	/* ESC						*/
#define	CHR_CR		(0x0d)	/* CR						*/
#ifdef NB_V1

enum{
	cSEND_NONE,				/* 送信バッファになにもない */
	cSEND_DELIMITOR,
	cSEND_TERMINATOR,
	cSEND_ABORT,
	cRECV_NONE,
	cRECV_TERMINATOR,
};
#endif

/*-------------------------------------------------------------
 * 0x0501 (SerialUnit宛用)
 *-------------------------------------------------------------*/
#define cMODELNAME					"MemLink/NS-Series   "
#define cVERSIONNAME				"V1.02               "

#ifdef NB_V1
/*-------------------------------------------------------------
 * 0x0801 (SerialUnit宛用)
 *-------------------------------------------------------------*/
#define	FINS_ECHOBACK_MAX	( 2048 - sizeof( tFinsPduResponseCode ) )
#endif

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
/* 自宛てコマンド/レスポンス関数 */
#ifdef NB_V1
EXPORT DWORD InterfaceMethod( pFinsMsg pComFins, pFinsMsg pResFins, pConvertBuffer pConvBuf );
/* NS Ver.6対応用関数 */													/*EV6*/
int Res_Command_2301(tFinsMsg RecvFins);	/* 2301処理関数 */				/*EV6*/

#else
EXPORT DWORD InterfaceMethod( pFinsMsg pComFins );
#endif
EXPORT DWORD ControllerInfo( pFinsMsg pComFins, pFinsMsg pResFins );

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _HLK_COMMON_H_ */
