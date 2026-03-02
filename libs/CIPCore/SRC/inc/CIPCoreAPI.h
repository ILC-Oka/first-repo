/*****************************************************************************/
/* (C)	Copyright OMRON  Corporation 2007	 								 */
/*		All Rights Reserved	 												 */
/*****************************************************************************/
#ifndef	__CIPCORE_API_H_
#define	__CIPCORE_API_H_

#ifdef __cplusplus
extern "C" {
#endif

#include	<FgwGenericType.h>
#include	<semaphore.h>
/*---------------------------------------------------------------------------
**
** CIPCore API Version numbers
**
**---------------------------------------------------------------------------
*/
#define CIPCORE_MAJOR_REVISION		0x00
#define CIPCORE_MINOR_REVISION		0x1d

/*---------------------------------------------------------------------------
**
** CIPCore API semaphore
**
**---------------------------------------------------------------------------
*/
	#define cipApp_initSemaphore( x )	sem_init(&(x)->lock, 1, 0)
	#define cipApp_lockSemaphore( x )	sem_post(&(x)->lock)
	#define cipApp_unlockSemaphore( x )	sem_wait(&(x)->lock)
	#define cipApp_termSemaphore( x )	sem_destroy(&(x)->lock)

/*****************************************************************************/
/* Typedefs																	 */
/*****************************************************************************/

typedef	int	CIPAppHandle;
typedef int	CIPAppExplicitParam;

typedef	enum {
	CIPExplicitType_UCMM 		 = 0,	/* UCMM 								*/
	CIPExplicitType_CLASS3 	  	 = 1,	/* Class3(ForwardOpen/LargeForwardOpen)	*/
} CIPExplicitType;

typedef struct {
	void*	path;
	DWORD	byteSize;
} CIPNetworkPath, CIPRequestPath;

typedef struct {
	void*	data;
	int		byteSize;
} CIPRequestData, CIPResponseData, CIPReceiveData;

typedef	struct {
	WORD	status[ UCHAR_MAX ];
	BYTE	wordSize;
} CIPAdditionalStatus;

typedef	struct {
	WORD	portID;
	DWORD	nodeID;
} CIPPortSegmentInfo;

typedef struct {
	CIPPortSegmentInfo*  portSegment;
	DWORD				segmentCount;
} CIPNetworkPathInfo;

typedef	struct {
	const char* name;
	BYTE 		byteSize;
} CIPTagName, CIPClassName;

typedef struct {
	BYTE	serviceCode;
	BYTE	requestPathSize;
} CIPExplicitRequestHeader;

typedef struct {
	BYTE	serviceCode;
	BYTE	reserve;
	BYTE	generalStatus;
	BYTE	additionalStatusSize;
} CIPExplicitResponseHeader;

typedef struct{
	WORD	classID;
	WORD	classNameLength;
	BYTE	className[48];
} CIPObjectListDataType;

typedef struct{
	BYTE	major;
	BYTE	minor;
} CIPApp_cipcoreVersion;

typedef struct{
	DWORD					appID;
	char					className[64];
	CIPApp_cipcoreVersion 	version;
} CIPAppSpecificType;

typedef struct{
	DWORD	classID;
	DWORD	classNameLength;
	char	className[48];
}CIPObjectListType;

/*****************************************************************************/
/* Defines																	 */
/*****************************************************************************/

/*****************************************************************************/
/* CIPCore System API														 */
/*****************************************************************************/
/*---------------------------------------------------------------------------*/
/* CIPApp_new														 	 	 */
/*---------------------------------------------------------------------------*/
CIPAppHandle CIPApp_new(
						const char* 			appName,
						CIPApp_cipcoreVersion*	requestVersion
);

/*---------------------------------------------------------------------------*/
/* CIPApp_new_impl														 	 	 */
/*---------------------------------------------------------------------------*/
CIPAppHandle CIPApp_new_impl(
						const char* 			appName,
						CIPApp_cipcoreVersion*	requestVersion,
						BOOL					isExternalApp
);

/*---------------------------------------------------------------------------*/
/* CIPApp_delete															 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_delete(
						CIPAppHandle 			appHandleID
);
/*---------------------------------------------------------------------------*/
/* CIPApp_enumApplications													 */
/*---------------------------------------------------------------------------*/
int CIPApp_enumApplications(
						CIPAppHandle 			appHandleID,
						DWORD					appListNum,
						CIPAppSpecificType*		cipApplicationList
);

/*---------------------------------------------------------------------------*/
/* CIPApp_enumCIPCoreSupportVersion											 */
/*---------------------------------------------------------------------------*/
int CIPApp_enumCIPCoreSupportVersion(
						DWORD					supportVersionListNum,
						CIPApp_cipcoreVersion*	supportVersionList
);

/*---------------------------------------------------------------------------*/
/* CIPApp_getCIPCoreErrorStatus												 */
/*---------------------------------------------------------------------------*/
DWORD  CIPApp_getCIPErrorStatus(CIPAppHandle 	appHandleID);


/*****************************************************************************/
/* CIPCore CIPObject API													 */
/*****************************************************************************/
/*---------------------------------------------------------------------------*/
/* CIPApp_registerCIPObject													 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_registerCIPObject(
						CIPAppHandle 			appHandleID,		/* Application Handle  	  */
						const DWORD				messageSize,		/* ExplicitMessageMaxSize */
						const DWORD				classID,			/* CIP Object Class ID	  */
						const char*				className			/* CIP Object Name		  */
);
/*---------------------------------------------------------------------------*/
/* CIPApp_unregisterCIPObject												 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_unregisterCIPObject(
						CIPAppHandle 			appHandleID,
						const DWORD				classID
);
/*---------------------------------------------------------------------------*/
/* CIPApp_getCIPObjectClassIDByName	 										 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_getCIPObjectClassIDByName(
						CIPAppHandle			appHandleID,
						const char* 			className,
						DWORD*					classID
);
/*---------------------------------------------------------------------------*/
/* CIPApp_enumCIPObjects													 */
/*---------------------------------------------------------------------------*/
int  CIPApp_enumCIPObjects(CIPAppHandle 		appHandle,
							DWORD				cipObjectListNum,
							CIPObjectListType*	cipObjctList
);
/*---------------------------------------------------------------------------*/
/* CIPApp_registerAppService												 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_registerAppService( CIPAppHandle appHandleID,
							const DWORD  		appServiceID
);

/*---------------------------------------------------------------------------*/
/* CIPApp_receiveAppService												 	 */
/*---------------------------------------------------------------------------*/
int CIPApp_receiveAppService(
							CIPAppHandle 		appHandleID,
							DWORD				receiveDataBufferByteSize,
							BYTE*				receiveData,
							DWORD				timeoutMilisec,				/* Timeout period(ms) */
							DWORD*				appServiceID				/* ApplicationServiceID */
);

/*---------------------------------------------------------------------------*/
/* CIPApp_sendResponseAppService										 	 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_sendResponseAppService(		/* Return : TRUE:Success FALSE:Error */
	CIPAppHandle 		appHandleID,
						DWORD				responseDataSize,
						BYTE*				responseData,
						DWORD				appServiceID,
						DWORD				status

);

/*****************************************************************************/
/* CIPCore Explicit Message API												 */
/*****************************************************************************/
/*---------------------------------------------------------------------------*/
/* CIPApp_openConnectionExplicit										 	 	 	 */
/*---------------------------------------------------------------------------*/
CIPAppExplicitParam CIPApp_openConnectionExplicit( 		/* Return : pMessageParam */
										   				/*		 : "NULL" = Error */
						CIPAppHandle	  		appHandleID,
						int						messageType,
						CIPNetworkPath*			networkPath,
						BYTE*					generalStatus,
						CIPAdditionalStatus*	additionalStatus,
						BYTE*					remaingPathSize,
						DWORD					timeoutMilisec,
						DWORD					connectionSize
);

/*---------------------------------------------------------------------------*/
/* CIPApp_closeConnectionExplicit										 	 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_closeConnectionExplicit(
						CIPAppHandle			appHandleID,
						CIPAppExplicitParam    	messageParamID,
						BYTE*					generalStatus,
						CIPAdditionalStatus*	additionalStatus,
						BYTE*				  	remainingPathSize
);
/*---------------------------------------------------------------------------*/
/* CIPApp_sendRequestExplicit									 	 		 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_sendRequestExplicit(
						CIPAppHandle			appHandleID,
						CIPAppExplicitParam		messageParamID,
						DWORD					messageID,
						DWORD					requestDataByteSize,
						BYTE*					requestData
);
/*---------------------------------------------------------------------------*/
/* CIPApp_sendResponseExplicit								 	 			 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_sendResponseExplicit(
						CIPAppHandle 			appHandleID,
						DWORD					messageID,						/* Set Received Request Message ID 	*/
						DWORD					responseDataByteSize,			/* Send CIP ResponseDataSize 		*/
						BYTE*					responseData					/* Send CIP ResponseData 		   	*/
);
/*---------------------------------------------------------------------------*/
/* CIPApp_receiveExplicit										 			 */
/*---------------------------------------------------------------------------*/
int CIPApp_receiveExplicit(		/* Return : received response data size(byte)	*/
								/*		  : "-1"	 = Error 					*/
						CIPAppHandle 			appHandleID,
						DWORD*					messageID,
						DWORD					receiveDataBufferByteSize,
						BYTE*					receiveData,					/* Received CIP Response Data :Service Code + General Status + Additional Status + Response Data */
						DWORD					timeoutMilisec,					/* Timeout period(ms) 			 */
						DWORD*					explicitResponseMaxSize
);
/*---------------------------------------------------------------------------*/
/* CIPUtil_enumEtherNetIPNodes												 */
/*---------------------------------------------------------------------------*/
int CIPUtil_enumEtherNetIPNodes(
						CIPAppHandle 			appHandleID,
						DWORD					nodeListnum,
						DWORD*					nodeList
);
/*---------------------------------------------------------------------------*/
/* CIPUtil_constructNetworkPath											 	 */
/*---------------------------------------------------------------------------*/
DWORD CIPUtil_constructNetworkPath(				/* Return : Network Path Size(Byte) */
												/*		  :  "0" = Error			*/
						CIPNetworkPathInfo* 	networkPathInfo,
						CIPNetworkPath*			networkPath
);
/*---------------------------------------------------------------------------*/
/* CIPUtil_constructRequestPathWithCIA	 # CIA : Class, Instance, Attribute	 */
/*---------------------------------------------------------------------------*/
DWORD CIPUtil_constructRequestPathWithCIA(		/* Return : Request Path Size(Byte) */
												/*		  :  "0" = Error			*/
	DWORD					classID,
	DWORD					instanceID,
	DWORD					attributeID,
	CIPRequestPath*			requestPath
);
/*---------------------------------------------------------------------------*/
/* CIPUtil_constructRequestPathWithTagName									 */
/*---------------------------------------------------------------------------*/
DWORD CIPUtil_constructRequestPathWithTagName(	/* Return : Request Path Size(Byte) */
												/*		  :  "0" = Error			*/
						CIPTagName*				tagName,
						CIPRequestPath*			requestPath
);
#ifdef __cplusplus
};
#endif	/* __cplusplus */

#endif	/* __CIPCORE_API_H_ */
