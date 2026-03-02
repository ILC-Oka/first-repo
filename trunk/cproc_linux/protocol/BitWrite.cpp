/*--------------------------------------------------------------------------,
| 	bitwrite.c                                                              |
|---------------------------------------------------------------------------|
|              Copyright 2000 by OMRON Corporation                          |
|                            All Rights Reserved                            |
|---------------------------------------------------------------------------|
|                                                                           |
|  Edition History:                                                         |
|   #   Date    Comments                                       By           |
|  -- -------- ---------------------------------------------- ------------- |
|   1 00/02/24 Created                                        A. Matsushita |
|   2 00/07/31 Fixed defect that always returns DISABLE		  A. Matsushita |
|   3 00/08/01 Fixed defect that conflict variable type		  A. Matsushita |
|	4 00/09/22 HR,WR in NTLink-CS1 returns ENABLE			  A. Matsushita |
|              CIO in Ethernet-CV returns ENABLE			  A. Matsushita |
|	5 08/04/03 AR(0x33)										  ueda          |
|              EM0D-EM18			  						  ueda          |
|---------------------------------------------------------------------------|
|   C A U T I O N                                                           |
`--------------------------------------------------------------------------*/

#include "CprocCommonInclude.h"

#include "APTFgwStat.h"
#include "BitWrite.h"

u_int32 BWE_NTLINK_PLC_OC_C(u_int32 ChannelType) ;
u_int32 BWE_NTLINK_PLC_OC_CV(u_int32 ChannelType) ;
u_int32 BWE_NTLINK_PLC_OC_CS1(u_int32 ChannelType ) ;

/*--------------------------------------------------------------------------,
| 関数宣言                                                                  |
`--------------------------------------------------------------------------*/

u_int32 bitWriteEnable( short stn, u_int32 devType ){
	PLC_Protocol myProtocol = UNKNOWNPROTOCOL;
#if 0	/* changes to fixed bug ed.3 AM(S) */
	int myPLCType = UNKNOWN;
#else
	u_int32 myPLCType = UNKNOWN;
#endif	/* changes to fixed bug ed.3 AM(E) */
	u_int32 result = DISABLE;

/* devTypeは、メタアドレスとする */
	/* 	チャネル種別が、チャネルの場合は、DISABLEとして返す。
   		チャネル種別が、ビットの場合にのみ、判定を行う。*/

	int NetID = 0;
	int NodeID = 1;
	if( stn == 1 ){
		NetID = 111;
	}else if( stn == 2 ){
		NetID = 112;
	}else{
		return DISABLE;
	}
	
	/* アドレスのプロトコルを取得する、NTLinkなら、ホスト機種を調べる。*/
	switch(getPLCProtocol(&myPLCType, NetID, NodeID)) {
	case UNKNOWNPROTOCOL:	/* プロトコル不明の場合は、ビット書き込み不可能とする */
		result = DISABLE;
		break;
	case HOSTLINK:			/* 上位リンクでは、ビット書き込み不可能 */
		result = DISABLE;
		break;
	case NTLINK:			/* NTLinkの場合、機種、チャネルにより、変わる */
		switch(myPLCType) {
		case PLC_OC_C:
			result = BWE_NTLINK_PLC_OC_C(devType);
			break;
		case PLC_OC_CV:
			result = BWE_NTLINK_PLC_OC_CV(devType);
			break;
		case PLC_OC_CS1:
			result = BWE_NTLINK_PLC_OC_CS1(devType);
			break;
		default:
			result = DISABLE;
			break;
		}
		break;
	default:			/* ここにはこないよ */
		result = DISABLE;
		break;
	}
	return result;
}

u_int32 BWE_NTLINK_PLC_OC_C(u_int32 ChannelType) {
	/* ENABLE */
		/* CIO, AR, LR (0x00) */
		if (0x00 == ChannelType) { return ENABLE; }
		/* CIO (0x30) */
		else if (0x30 == ChannelType) { return ENABLE; }
		/* HR (0x32) */
		else if (0x32 == ChannelType) { return ENABLE; }
		else { return DISABLE; }
	return DISABLE;
}

u_int32 BWE_NTLINK_PLC_OC_CV(u_int32 ChannelType) {
	/* ENABLE */
		/* CIO AR (0x00) */
		if (0x00 == ChannelType) { return ENABLE; }
		/* CIO (0x30) */
		if (0x30 == ChannelType) { return ENABLE; }
		else { return DISABLE; }
	return DISABLE;
}

u_int32 BWE_NTLINK_PLC_OC_CS1(u_int32 ChannelType ) {
	/* ENABLE */
	/* CIO AR (0x00) */
	if (0x00 == ChannelType) { return ENABLE; }
	/* CIO (0x30) */
	else if (0x30 == ChannelType) { return ENABLE; }
	/* WR (0x31) add 000921 AM */
	else if (0x31 == ChannelType) { return ENABLE; }
	/* HR (0x32) add 000921 AM */
	else if (0x32 == ChannelType) { return ENABLE; }
	/* AR (0x33) */
	else if (0x33 == ChannelType) { return ENABLE; }
	/* DM (0x02) */
	else if (0x02 == ChannelType) { return ENABLE; }
	/* EM0-F 0x20-2C */
	/* EM10-18 0xE0-E8 */
	else if (0x20 == ChannelType) { return ENABLE; }
	else if (0x21 == ChannelType) { return ENABLE; }
	else if (0x22 == ChannelType) { return ENABLE; }
	else if (0x23 == ChannelType) { return ENABLE; }
	else if (0x24 == ChannelType) { return ENABLE; }
	else if (0x25 == ChannelType) { return ENABLE; }
	else if (0x26 == ChannelType) { return ENABLE; }
	else if (0x27 == ChannelType) { return ENABLE; }
	else if (0x28 == ChannelType) { return ENABLE; }
	else if (0x29 == ChannelType) { return ENABLE; }
	else if (0x2A == ChannelType) { return ENABLE; }
	else if (0x2B == ChannelType) { return ENABLE; }
	else if (0x2C == ChannelType) { return ENABLE; }
	else if (0x2D == ChannelType) { return ENABLE; }
	else if (0x2E == ChannelType) { return ENABLE; }
	else if (0x2F == ChannelType) { return ENABLE; }
	else if (0xE0 == ChannelType) { return ENABLE; }
	else if (0xE1 == ChannelType) { return ENABLE; }
	else if (0xE2 == ChannelType) { return ENABLE; }
	else if (0xE3 == ChannelType) { return ENABLE; }
	else if (0xE4 == ChannelType) { return ENABLE; }
	else if (0xE5 == ChannelType) { return ENABLE; }
	else if (0xE6 == ChannelType) { return ENABLE; }
	else if (0xE7 == ChannelType) { return ENABLE; }
	else if (0xE8 == ChannelType) { return ENABLE; }
	else {return DISABLE; }
		
	return DISABLE;
}


