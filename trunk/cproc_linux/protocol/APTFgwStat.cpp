/*--------------------------------------------------------------------------,
| 	APTFgwStat.c                                                            |
|---------------------------------------------------------------------------|
|              Copyright 2000 by OMRON Corporation                          |
|                            All Rights Reserved                            |
|---------------------------------------------------------------------------|
|                                                                           |
|  Edition History:                                                         |
|   #   Date    Comments                                       By           |
|  -- -------- ---------------------------------------------- ------------- |
|   1 00/02/24 Created                                        A. Matsushita |
|---------------------------------------------------------------------------|
|   C A U T I O N                                                           |
`--------------------------------------------------------------------------*/
#include "CprocCommonInclude.h"

#include "APTFgwStat.h"

u_int32 getPLCType(const char * Section, u_int32 NodeID) ;
/*--------------------------------------------------------------------------,
| 関数宣言                                                                  |
`--------------------------------------------------------------------------*/
/* NetID,NodeIDから、プロトコルを取得する。NTLinkの場合、PLCの種別も取得する */
PLC_Protocol getPLCProtocol(u_int32 * myPLCType, u_int32 NetID, u_int32 NodeID) {

	/* NETIDの番号を入れる変数
		0x00-0x7F:	読み込み済み */
#define UNREAD 0xFFFF
#define NOUSE  0xFFFE
	printf("getPLCProtocol %d %d\n", NetID, NodeID );
	
	static u_int32 NTLK0_NET = UNREAD;
	static u_int32 NTLK1_NET = UNREAD;
	
	/* PLC機種を入れる変数 (NTLINKのみで使用) */
	static u_int32 NTLK0_PLCType = UNREAD;
	static u_int32 NTLK1_PLCType = UNREAD;

	/* NTLinkかどうかを調べる。 */
	if (NTLK0_NET != NOUSE) {	/* 未使用ならスキップ */
		if (NTLK0_NET == UNREAD) {
			NTLK0_NET = APTProfile_getNetID("NTLK0");
		}
		if (NTLK0_NET == NetID) {
			/* PLC種別の取得 */
			if (NTLK0_PLCType == UNREAD) {
				NTLK0_PLCType = getPLCType("NTLK0",NodeID);
			}
			*myPLCType = NTLK0_PLCType;
			return NTLINK;
		}
	}
	if (NTLK1_NET != NOUSE) {
		if (NTLK1_NET == UNREAD) {
			NTLK1_NET = APTProfile_getNetID("NTLK1");
		}
		if (NTLK1_NET == NetID) {
			/* PLC種別の取得 */
			if (NTLK1_PLCType == UNREAD) {
				NTLK1_PLCType = getPLCType("NTLK1",NodeID);
			}
			*myPLCType = NTLK1_PLCType;
			return NTLINK;
		}
	}
	return UNKNOWNPROTOCOL;
	/* 上位リンクは調べても意味がないので、UNKNOWNとして返す */
}

u_int32 getPLCType(const char * Section, u_int32 NodeID) {
	char ReadBuffer[ReadBufferSize];
#define PLCTypeIndex	4	/* ４番目のトークンにPLC機種が入っている */
	if (0 == APTProfile_getToken_TABLE(Section,NodeID,PLCTypeIndex,
									NULL, ReadBuffer, ReadBufferSize,
									NTLPRTTBL_INI_FILE )) {
		return UNKNOWN;
	}
	/* 機種判定 */
	if (('C' == ReadBuffer[0]) && ('S' == ReadBuffer[1])) {
		return PLC_OC_CS1 ;
	} else 	if (('C' == ReadBuffer[0]) && ('V' == ReadBuffer[1])) {
		return PLC_OC_CV ;
	} else 	if ('C' == ReadBuffer[0]) {
		return PLC_OC_C ;
	} else 	if (('S' == ReadBuffer[0]) && ('R' == ReadBuffer[1]) && ('M' == ReadBuffer[2])) {
		return PLC_OC_C ;
#if 0
	} else 	if (('c' == ReadBuffer[0]) && ('s' == ReadBuffer[1])) {
		return PLC_OC_CS1 ;
	} else 	if (('c' == ReadBuffer[0]) && ('v' == ReadBuffer[1])) {
		return PLC_OC_CV ;
	} else 	if ('c' == ReadBuffer[0]) {
		return PLC_OC_C ;
#endif
	} else  {
		return UNKNOWN ;
	}									
}
