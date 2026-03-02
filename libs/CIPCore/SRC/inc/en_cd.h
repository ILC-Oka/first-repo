/****************************************************************************
**
** File Name
** ---------
**
** EN_CD.H
**
*****************************************************************************
**
** Description
** -----------
**
** Communications Device common code private interfaces.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef EN_CD_H
#define EN_CD_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
#define EN_CD_CONN_CHECK_BIT			0x0001
#define EN_CD_CONN_CHECK_INTERVAL		5000L		/* 5s		*/

#define EN_CD_LIST_WAIT_BIT 			0x0002
#define EN_CD_LIST_WAIT_DELAY			3000L		/* 3s		*/
#define EN_CD_LIST_WAIT_RETRIGGER		500L		/* 500ms	*/

#define	EN_CD_LIST_RESP_SEND_BASE_DELAY	100			/* 100ms 	*/
#define	EN_CD_LIST_RESP_SEND_ADD_DELAY	2			/* 2ms 		*/

#define ECE_ACTIVE_CHECK_TIME			2			/* 10s (TickTime:EN_CD_CONN_CHECK_INTERVAL) */
#define ECE_CONNECT_RELEASE_TIME		6			/* 30s (TickTime:EN_CD_CONN_CHECK_INTERVAL) */

#ifndef EN_USE_REAL_UDP
#define EN_API_TIMER_TICK_PRIOD 		( ( ER_TX_RATE_TICK_TIME / 1000 ) / CIP_OS_SYSTEM_CLOCK )
#endif

#ifdef	EN_USE_REAL_UDP
#define EN_SCH_TX_WAIT_TBL_MAX_INDEX	511
#endif

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
#ifdef EN_USE_CLASS_1
#ifdef	EN_USE_REAL_UDP
/*---------------------------------------------------------------------------
**
** en_SchTxWaitInfoType
**
**---------------------------------------------------------------------------
*/
typedef struct en_SchTxWaitInfoType
{
	en_SchTxListEntryType	*pList[ EN_SCH_TX_WAIT_TBL_MAX_INDEX + 1 ];
	UINT16					iReadp;
	UINT16					iWritep;
}
en_SchTxWaitInfoType;
#endif
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
#ifdef CM_USE_IO_BRIDGE
EXTFUNC	void			*GN_C1TxExchangeCriti		( UINT16 iTid, UINT8 *pbSrc );
#endif

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
en_EncapTaskInfoType	*en_AllocateTaskRecs		( void );
void					en_DeallocateTaskRecs		( en_EncapTaskInfoType *pTaskRec );
void					en_cd_TxFixedTagPacket		( CD_PacketTrrblType *pTrrbl );
void					en_cd_RxDiscardPacket		( CD_PacketTrrblType *pTrrbl );
void					en_cd_RxDiscardSocket		( CD_DiscardTrrblType *pTrrbl );
void					en_cd_ConnectCheck			( void );
#ifdef	EN_USE_CLASS_1
StatusType				en_cd_NewProduceGenTag		( CD_TransportRecordType *pTr, UINT32 lTxTime, struct sockaddr_in *pTa );
StatusType				en_cd_NewConsumeGenTag		( CD_TransportRecordType *pTr, struct sockaddr_in *pRa );
void					en_cd_DelProduceGenTag		( CD_TransportRecordType *pTr );
void					en_cd_DelConsumeGenTag		( CD_TransportRecordType *pTr );
#endif
BOOL8					en_cd_ReserveGenTag 		( CD_TransportRecordType *pTr );
BOOL8					en_cd_StartGenTag			( CD_TransportRecordType *pTr, CD_TransportTrrblType *pTrrbl );
void					en_cd_DelGenTag 			( CD_TransportRecordType *pTr, CD_TransportTrrblType *pTrrbl );
ECE 					*en_LookupGenTagEce 		( UINT32 lTagId );
#ifdef	CM_USE_IO_BRIDGE
void					*en_RxExchangeCriti			( void *pAppSpecific, UINT16 iRxUniCode, UINT8 *pabPacket );
#endif
#ifdef	EN_USE_CLASS_1
StatusType				en_cd_NewProduceTrans		( CD_TransportTrrblType *pTrrbl );
StatusType				en_cd_NewConsumeTrans		( CD_TransportTrrblType *pTrrbl );
StatusType				en_cd_DelProduceTrans		( CD_TransportTrrblType *pTrrbl );
StatusType				en_cd_DelConsumeTrans		( CD_TransportTrrblType *pTrrbl );
#endif
StatusType				en_cd_RemoveOrgFwdTransport ( CD_TransportTrrblType *pTrrbl );
StatusType				en_cd_RemoveTrgFwdTransport ( CD_TransportTrrblType *pTrrbl );

StatusType				en_cd_ReserveTransport		( CD_TransportTrrblType *pTrrbl );
StatusType				en_cd_StartTransport		( CD_TransportTrrblType *pTrrbl );
#ifdef	CM_USE_IO_BRIDGE
StatusType				en_cd_C1BridgeTransport 	( CD_TransportTrrblType *pTrrbl );
#endif
StatusType				en_cd_C3BridgeTransport 	( CD_TransportTrrblType *pTrrbl );
StatusType				en_cd_RemoveTransport		( CD_TransportTrrblType *pTrrbl );
StatusType				en_cd_TxClass3Packet		( CD_TransportRecordType *pTr, CD_PacketTrrblType *pTrrbl, BOOL8 fBridge );
void					en_cd_ListIdentityTimeout	( void );
void					en_cd_ListIdentityRequest	( CD_DeviceLstTrrblType *pTrrbl );

#endif

