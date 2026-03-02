/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MULTI_TRANS_H_
#define _MULTI_TRANS_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------------------
 * 状態
 *----------------------------------------------------------------*/
typedef enum{
	M_INITIAL,		//0
	M_COMMPARAM,	//1
	M_CONV_FINS,	//2
	M_SEND_FINS,	//3
	M_RECV_FINS,	//4
	M_CONV_SERIAL,	//5
	M_SEND_SERIAL,	//6
	M_RECV_SERIAL,	//7
	M_ERROR,		//8
	M_END,			//9
	M_DISCONNECT = M_END,
	M_TERMINATE = M_END
}Multi_ProcStat;

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT	DWORD	m_Ini( void );
EXPORT	DWORD	m_Para( void );
EXPORT	DWORD	m_RxF( void );
EXPORT	DWORD	m_TxF( void );
EXPORT	DWORD	m_Error( void );
EXPORT	DWORD	m_TxS( void );

EXPORT	void	Multi_Transaction( void );
EXPORT	DWORD	Multi_GetSendSerialData( BYTE **sendData, size_t *size);
EXPORT	void	Multi_NextSendSerialData( void );

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MULTI_TRANS_H_ */

