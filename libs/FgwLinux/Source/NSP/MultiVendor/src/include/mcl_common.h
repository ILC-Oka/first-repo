/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MCL_COMMON_H_	/* 重複読込防止 */
#define _MCL_COMMON_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


 /*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT	DWORD	GetMCommand( BYTE *p,WORD *comsize, BYTE kind,BYTE size,BYTE ope);
EXPORT	DWORD	GetMDvice(BYTE *buf,BYTE bFin,DWORD adr,BYTE Mtype);

EXPORT	void	putHex2( BYTE *ptr, WORD vol);
EXPORT	WORD	getHex2( BYTE *ptr );
EXPORT	WORD	getHex4( BYTE *ptr );
EXPORT	WORD	getBitStr( BYTE *ptr,BYTE Len );

EXPORT	BOOL	MCL_SendAcktoRut(void);
EXPORT	BOOL	MCL_SendNaktoRut( WORD ErrCode );

#define  READ_ONLY	  0x01
#define  BIT_ACCESS	  0x02
#define  WORD_ACCESS  0x04

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MCL_COMMON_H_ */
