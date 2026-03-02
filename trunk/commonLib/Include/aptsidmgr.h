/*******************************************************************
 *
 *    DESCRIPTION:  APTSIDMGR.H
 *			Library that matches SID of send / receive command of FINS command
 *
 *    AUTHOR:
 *			A. Matsushita MMI OMRON Co.
 *
 *    HISTORY:
 *			2000/11/07 Newly created AM
 *
 *******************************************************************/
#ifndef _APTFGWDATA_H
#define _APTFGWDATA_H

/** include files **/


/******************************************************************************
* DEFINE ATTRIBTE
*******************************************************************************/
#define SIDMGR_FAIL_TO_CREATE_SID		-255
#define SIDMGR_RECEIVED_UNEXPECTED_RESPONSE	-255

/******************************************************************************
* PROTORYPES
******************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

 /*
 ** APT_SIDMGR_Fins_SendData
 *
 *  PARAMETERS:
 *		HNET argHNet,				Handle created with handle Fins_new ()
 *		LPFINSHEAD head,			header
 *		LPVOID message,				message
 *		DWORD messageLength			Byte length of message
 *
 *  DESCRIPTION:
 *		Retrieve the SID in the received header, save it, automatically create the SID,
 *		Put this in the header and send a message.
 *
 *  RETURNS:
 *		0 or more: Byte length of transmitted message
 *		SIDMGR_FAIL_TO_CREATE_SID: Failed to create SID
 *		0 or less: other error (return value of Fins_SendData ())
 *
 */

int APT_SIDMGR_Fins_sendData(
		HNET argHNet, LPFINSHEAD head, LPVOID message, DWORD messageLength) ;

/*
 ** APT_SIDMGR_Fins_getAndRemoveReceivedDataWithNoWait() ;
 *
 *  PARAMETERS:
 *		HNET argHNet,				handle
 *		LPFINSHEAD head,			Specify the area to store the header of the received data
 *		LPVOID message,				Specify the area to store received messages.
 *		DWORD messageLength			Specify the maximum number of bytes of the argument message
 *
 *  DESCRIPTION:
 *		Receive a message without waiting for an event.
 *		After receiving, check the SID and check whether it is sending,
 *		If it is sending, return it as received.
 *		If it is not sending, discard it and return it as having no message.
 *
 *
 *  RETURNS:
 *		0 or more: Number of bytes of received message
 *		SIDMGR_RECEIVED_UNEXPECTED_RESPONSE: Received an unexpected message
 *		0 or less: other error (return value of Fins_getAndRemoveReceivedDataWithNoWait ())
 *
 */

int APT_SIDMGR_Fins_getAndRemoveReceivedDataWithNoWait(
	HNET argHNet,
	LPFINSHEAD head,
	LPVOID message,
	DWORD messageLength
	) ;

/*
 ** void APT_SIDMGR_CancelDataSend() ;
 *
 *  PARAMETERS:
 *		int nSid	: APT_SIDMGR_Fins_sendData SID specified when calling
 *
 *  DESCRIPTION:
 *		Cancel transmission of the SID specified by the parameter.
 *		After calling this function, when the response comes back,
 *		APT_SIDMGR_Fins_getAndRemoveReceivedDataWithNoWait ()
 *		When called, returns SIDMGR_RECEIVED_UNEXPECTED_RESPONSE
 *		The caller may call SIDMGR_RECEIVED_UNEXPECTED_RESPONSE
 *		Ignore the invalid message as if it came back and return it
 *
 *  RETURNS:
 *		None
 *
 */

void APT_SIDMGR_CancelDataSend( int nSid ) ;

#ifdef __cplusplus
}
#endif

#endif /* _APTFGWDATA_H */
