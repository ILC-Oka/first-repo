/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _HMI_TRANS_H_
#define _HMI_TRANS_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT	DWORD	HMI_Deco( void );
EXPORT	DWORD	HMI_Enc( void );
EXPORT	DWORD	HMI_TxS( void );
EXPORT	DWORD	HMI_RxS( void );
EXPORT	DWORD	HMI_Error( void );


#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _HMI_TRANS_H_ */

