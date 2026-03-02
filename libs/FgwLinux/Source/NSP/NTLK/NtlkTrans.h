/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#ifndef _NTLK_TRANS_H_
#define _NTLK_TRANS_H_

#ifdef __cplusplus
extern "C" {
#endif							/* __cplusplus */

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
	EXPORT void NtlkTransaction(void);

	EXPORT DWORD NextSendSerialData(pConvertBuffer pConvBuf);
	EXPORT DWORD GetSendSerialData(pConvertBuffer pConvBuf,
								   BYTE ** sendData, size_t * size);
	EXPORT void SetComStatParity(pUnitSharedInfo sd, BYTE bParity,
								 BYTE bErrorSignal);
	EXPORT DWORD GetRemainingTime(DWORD);
	
	EXPORT BOOL SetExTimeOut(BYTE, DWORD);	/* BOOLはNSではFgwGenericType.hでFGWBOOLに置き換えられています。 */
	EXPORT DWORD GetExTimeOut(BYTE);

#ifdef __cplusplus
};
#endif							/* __cplusplus */

#endif							/* _NTLK_TRANS_H_ */
