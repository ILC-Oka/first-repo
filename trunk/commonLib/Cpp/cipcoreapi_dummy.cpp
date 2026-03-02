/*#include "CprocCommonInclude.h"
#include "cipcoreapi.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

CIPAppHandle CIPApp_new( const char* appName, CIPApp_cipcoreVersion* requestVersion )
{
	return 0;
}

FGWBOOL CIPApp_delete( CIPAppHandle appHandleID )
{
	return 0;
}

DWORD  CIPApp_getCIPErrorStatus(CIPAppHandle appHandleID)
{
	return 0;
}


CIPAppExplicitParam CIPApp_openConnectionExplicit(
						CIPAppHandle	  		appHandleID,
						int						messageType,
						CIPNetworkPath*			networkPath,
						BYTE*					generalStatus,
						CIPAdditionalStatus*	additionalStatus,
						BYTE*					remaingPathSize,
						DWORD					timeoutMilisec,
						DWORD					connectionSize
)
{
	return 0;
}


FGWBOOL CIPApp_closeConnectionExplicit(
						CIPAppHandle			appHandleID,
						CIPAppExplicitParam    	messageParamID,
						BYTE*					generalStatus,
						CIPAdditionalStatus*	additionalStatus,
						BYTE*				  	remainingPathSize)
{
	return 0;
}


FGWBOOL CIPApp_sendRequestExplicit(
						CIPAppHandle			appHandleID,
						CIPAppExplicitParam		messageParamID,
						DWORD					messageID,
						DWORD					requestDataByteSize,
						BYTE*					requestData)
{
	return 0;
}


int CIPApp_receiveExplicit(	
						CIPAppHandle 			appHandleID,
						DWORD*					messageID,
						DWORD					receiveDataBufferByteSize,
						BYTE*					receiveData,					/* Received CIP Response Data :Service Code + General Status + Additional Status + Response Data */
//						DWORD					timeoutMilisec,					/* Timeout period(ms) 			 */
//						DWORD*					explicitResponseMaxSize
//)
//{
//	return 0;
//}



