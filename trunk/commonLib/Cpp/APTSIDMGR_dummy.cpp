/*******************************************************************
 *
 *    DESCRIPTION:  APTSIDMGR.C
 *			Library that matches SID of send / receive command of FINS command
 *
 *    AUTHOR:
 *			A. Matsushita MMI OMRON Co.
 *
 *    HISTORY:
 *			2000/11/07 Newly created AM
 *
 *******************************************************************/
#include "runv3commoninclude.h"
#include "finsgateway_dummy.h"
#include "aptsidmgr.h"

/* Local SIDTable 
		The index indicates the SID actually used at the time of transmission.
		The value in the * contains the SID set by the host function at the time of transmission */
/*	Possible values
		-255: The SID specified by the index is unused (command has not been sent with that SID)
		0-FF: The SID specified by the index is sending using that SID
		Other: N / A
*/

#define FREESID	-255

static int32 APT_LocalSIDTable[256] 
	= { 
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 00-08 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 09-0F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 10-18 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 19-1F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 20-28 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 29-2F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 30-38 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 39-3F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 40-48 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 49-4F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 50-58 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 59-5F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 60-68 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 69-6F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 70-78 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 79-7F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 80-88 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 89-8F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 90-98 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* 99-9F */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* A0-A8 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* A9-AF */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* B0-B8 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* B9-BF */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* C0-C8 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* C9-CF */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* D0-D8 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* D9-DF */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* E0-E8 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* E9-EF */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, /* F0-F8 */
		FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID, FREESID  /* F9-FF */
		
	};

/* Local function */

#define NO_FREE_SID		-255
#define INVALID_SID		-255		/* SID is not in the range 0-255 */
#define INVALID_INDEX	-254		/* Index not in range 0-255 */
#define INDEX_IS_USED	-253		/* SID specified by index is busy */

int32 getLocalSIDTable(int index) {
	/* Retrieve the contents of the pin entry specified by index. */
	/* Return value: Returns the table entry value specified by index */
	if (index < 0 || index > 255) {
		return (INVALID_INDEX);
	}
	return (APT_LocalSIDTable[index]);
}

int32 getFreeSID() {
	/* Return the SIDs that are coming up. Otherwise, it returns NO_FREE_SID. */
	static int32 st_SID = 0;
	int32 i;
	int32 val;
	
	for (i=0;i<256;i++) {
		if ((val = getLocalSIDTable(st_SID)) == FREESID) {
			val = st_SID;
			if (st_SID < 255) {
				st_SID++ ;
			} else {
				st_SID = 0;
			}
			return val;		/* If it is free, it returns st_SID. */
		} else {
			if (st_SID < 255) {
				st_SID++ ;
			} else {
				st_SID = 0;
			}
		}
	}
	return (NO_FREE_SID);	/* When all tables are filled */
}

int32 setLocalSIDTable(int index, int SID) {
	/* SID is set to the table entry specified by index. */
	/* Return value:
			If set, return index
			If index is in use, return INDEX_IS_USED
			If the range of SID is invalid, INVALID_SID is returned
			If INDEX range is invalid, INVALID_INDEX is returned */
	int32 getVal;
	if ((index < 0) || (index > 255)) {
		return (INVALID_INDEX);
	}
	if ((SID < 0) || (SID > 255)) {
		return (INVALID_SID);
	}
	if (getLocalSIDTable(index) != FREESID) {
		return (INDEX_IS_USED);
	}
	APT_LocalSIDTable[index] = SID;
	return (index);
}

void resetLocalSIDTable(int index) {
	/* Mark the table entry specified by index unused */
	APT_LocalSIDTable[index] = FREESID;
	return ;
}

int32 getSIDfromFINSHeader(LPFINSHEAD head) {
	return (head->finsPci.SID);
}

void replaceSIDinHeader(LPFINSHEAD head, int SendSid) {
	head->finsPci.SID = SendSid;
	return;
}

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
		HNET argHNet, 
		LPFINSHEAD head, 
		LPVOID message, 
		DWORD messageLength)
{
	int ec;
	int tempSid;	/* Temporary SID */
	int PassedSid;	/* SID received from above */
	int SendSid;	/* Sending SID */
	
	/* Create temporary SID */
	tempSid = getFreeSID();
	if ( NO_FREE_SID == tempSid) { /* Error checking */
		return (SIDMGR_FAIL_TO_CREATE_SID);
	}
	/* Retrieve the received SID */
	PassedSid = getSIDfromFINSHeader(head);
	/* Save the received SID and get the SID to send */
	SendSid = setLocalSIDTable(tempSid,PassedSid);
	switch (SendSid) {	/* Error check Here is no error */
		case INVALID_INDEX: /* Invalid tempSid when INDEX range is invalid */
		case INVALID_SID:	/* When SID range is invalid PassedSID is invalid */
		case INDEX_IS_USED: /* If index is in use, tempSID is in use */
		return (SIDMGR_FAIL_TO_CREATE_SID);
	}
	/* Replace SID */
	replaceSIDinHeader(head, SendSid);
	ec = Fins_sendData(argHNet, head, message, messageLength);
	return (ec);
}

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
		DWORD messageLength)
{
	int ec,ec2;
	int ReceivedSid;	/* Received SID */
	int PassedSid;		/* SID received at transmission */
	
	ec = Fins_getAndRemoveReceivedDataWithNoWait(
				argHNet, head, message, messageLength);
	if (ec < 0) {	/* Error returned by Fins_getAndRemoveReceivedDataWithNoWait () */
		return (ec);
	}
	/* Received SID retrieval */
	ReceivedSid = getSIDfromFINSHeader(head);
	PassedSid = getLocalSIDTable(ReceivedSid);
	if (PassedSid == INVALID_INDEX) {
		/* When an invalid SID is in the received SID */
		return (SIDMGR_RECEIVED_UNEXPECTED_RESPONSE);
	}
	if (PassedSid == FREESID) {
		/* Response of undelivered command */
		return (SIDMGR_RECEIVED_UNEXPECTED_RESPONSE);
	}
	replaceSIDinHeader(head, PassedSid);
	resetLocalSIDTable(ReceivedSid);
	return (ec);
}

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

void APT_SIDMGR_CancelDataSend( int nSid ) 
{
	int i;
	if (nSid < 0) {		/* Do not do anything if an invalid SID is passed */
		return;
	}
	if (nSid > 255) {	/* Do not do anything if an invalid SID is passed */
		return;
	}
	/* Clear all those used in nSid from LocalSIDTable */
	for (i=0;i<256;i++) {
		if (getLocalSIDTable(i) == nSid) {
			resetLocalSIDTable(i);
		}
	}
	return;
}

