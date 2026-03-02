/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#include <stdio.h>
#include <Fgw/FgwShmem.h>
#include "finshead.h"
#include "finsgate.h"
#include <Fgw/vardata.h>

//==========================================================
void FgwMsgDebug_printFINSHEAD(
	LPFINSHEAD head,
	LPVOID message,
	DWORD messageLength_nouse)
{
	(void)messageLength_nouse;

	printf("-----------------------------------------------------------------------------\n");
	printf("GWPCI|Prop(%x)|Prot(%x)|LDU(%d)|LSU(%d)|Relay(%d.%d)/Event(%d)/Ioctl(%d)\n",
		head->gwPci.uProperty,
		head->gwPci.usProtoType,
		head->gwPci.byLocalDU,
		head->gwPci.byLocalSU,
		head->gwPci.u.relay.byNetAddr,
		head->gwPci.u.relay.byNodeAddr,
		head->gwPci.u.event.usType,
		head->gwPci.u.ioctl.usType);
	printf("FINSPCI|ICF:%x|RSV:%d|GCT:%d|DA:%d.%d.%d|SA:%d.%d.%d|SID:%x\n",
		head->finsPci.ICF,
		head->finsPci.RSV,
		head->finsPci.GCT,
		head->finsPci.DNA,
		head->finsPci.DA1,
		head->finsPci.DA2,
		head->finsPci.SNA,
		head->finsPci.SA1,
		head->finsPci.SA2,
		head->finsPci.SID
		);
	DumpDataPrint2(stdout, message, head->gwPci.sizeofData);
	printf("-----------------------------------------------------------------------------\n");
}
/*----------------------------------------------------------
 * 
 *----------------------------------------------------------*/
void FgwMsgUnit_peepUnitTable(void)
{
	short index;
	pFgwShmemHandle handle;
	volatile pFgwMsgSegment seg;
	volatile pUnitTableRec ut;

	handle = FgwMsgSegment_open();
	seg = (pFgwMsgSegment)handle->baseAddr->data;

	ut = seg->unitTable;

	for ( index = 0; index < cFGWMSG_MAXUNITS; index++, ut++)
	{
		if ( ! mFgwMsgUnit_isUse(ut) )
			continue;
		printf("%d(pid send%d receive%d,name %s) attr:%lx node:%d msgSize:%lu, proto:%lx\n", 
					ut->unitId,
					ut->receiverProcess,
					ut->senderProcess,
					ut->name,
					ut->attribute,
					ut->nodeId,
					ut->messageSize,
					ut->supportProtocol
					);
	}
	FgwMsgSegment_close(handle);
}

