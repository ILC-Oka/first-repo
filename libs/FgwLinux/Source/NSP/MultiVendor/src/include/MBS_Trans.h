/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MBS_TRANS_H_
#define _MBS_TRANS_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT	DWORD	MBS_Deco( void );
EXPORT	DWORD	MBS_Enc( void );
EXPORT	DWORD	MBS_RxS( void );
EXPORT	DWORD	MBS_Para( void );
EXPORT	DWORD	MBS_Ini( void );
EXPORT	DWORD	MBS_TxS( void );
EXPORT	DWORD	MBS_RxF( void );	/* <MD> */


#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _HMI_TRANS_H_ */

