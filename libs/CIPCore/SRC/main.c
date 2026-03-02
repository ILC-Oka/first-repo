/*
 *	(c) Copyright OMRON Corporation 2007
 *	All Rights Reserved
 */
enum { eDebug = 0 };

#include <stdio.h>
#include <signal.h>

#include "CiComm.h"
#include "na_api.h"
#include "na_inf.h"
#include "fd.h"
#include "cb.h"
#include "gs.h"

#include <FgwError.h>
#include <vardata.h>

#ifdef NS
#include "nsutility.h"
#endif

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

CIPAppHandle* gAppHandle;

#undef	GS_DEBUG_HEAP_CHECK

#ifdef GS_DEBUG_HEAP_CHECK
UINT32 lCount = 0;
#endif

/*--------------------------------------------------------------------------------*/
#ifdef GS_DEBUG_HEAP_CHECK
void heapcheck( void )
{
	UINT16 i;

	struct
	{
		NA_DgGetHeapBlocksType	sType;
		NA_DgGetHeapMemberType	sMember[ 5 ]
	} sHeapBlock;

	sHeapBlock.sType.iGetPartitions = GS_HEAP_NUM_PARTITIONS;

	GS_GetHeapBlocks( (NA_DgGetHeapBlocksType *)&sHeapBlock );

	printf("****** CIPCore Heap Information : %d ******\n", ++lCount);
	printf( "               | Size | Capacity | Current |\n" );
	printf( "---------------+------+----------+---------+\n" );

	for( i=0; i<sHeapBlock.sType.iGetPartitions; i++ )
	{
		printf( " sHeapBlock[%d] | %4d |     %4d |    %4d |\n",
				i, sHeapBlock.sMember[i].lSize, sHeapBlock.sMember[i].lCapacities, sHeapBlock.sMember[i].lPopulations );
	}
	printf( "---------------+------+----------+---------+\n" );
	printf( "stack size = %d\n", _freemem() );
	printf("\n");
	GS_Signal(256, heapcheck);
	return;
}
#endif

/*--------------------------------------------------------------------------------*/
static void __runApplicationOnce()
{
#ifdef GS_DEBUG_HEAP_CHECK
	void* 	prevSignalHandler;
	int 	alarmId = -1;

	prevSignalHandler = GS_Signal(256, heapcheck);
	alarmId = GS_SetCycleAlarm(256, 3*CLOCKS_PER_SEC);
	if ( alarmId == -1 )
	{
		printf("alm_set failed\n");
		GS_Signal(256, prevSignalHandler);
	}
#endif
}
/*--------------------------------------------------------------------------------*/
static void __runApplication()
{
	while(TRUE)
	{
		pause();
	}
}
/*--------------------------------------------------------------------------------*/
int main( void )
{
	setbuf(stdout,NULL);

	/*printf("CIPCore Resource Creating...\n");*/
	if( NAS_CreateResource( NULL ) == FAILURE )
		exit( 0 );
	/* printf("CIPCore Resource Create Complete\n"); */

	/* printf( "CIPCore Initializing...\n" ); */
	NAS_Init( NULL );
	/* printf( "CIPCore Initialize Complete\n" ); */

#ifdef NS
	NAS_RegAppService( ASID_ST_DEVICE_STS_GET, 0, 0, 0, NS_GetStatus  );
	NAS_RegAppService( ASID_DV_RESET, 0, 0, 0, NS_Reset );
	NAS_RegAppService( ASID_DV_RESET_CHECK, 0, 0, 0, NS_CheckResetEnableMode );
#endif

	NAS_Start();

	/* printf( "CIPCore Start!\n" ); */

	__runApplicationOnce();

	while(1)
	{
		__runApplication();
	}

	OS_DeleteAllEvent();
	OS_DeleteAllMsgBox();
	return		0;
}

