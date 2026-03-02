/*--------------------------------------------------------------------------,
| 	APTFgwStat.h                                                            |
|---------------------------------------------------------------------------|
|              Copyright 2000 by OMRON Corporation                          |
|                            All Rights Reserved                            |
|---------------------------------------------------------------------------|
|                                                                           |
|  FinsGatewayのファイルから、 |
|  Edition History:                                                         |
|   #   Date    Comments                                       By           |
|  -- -------- ---------------------------------------------- ------------- |
|   1 00/02/24 Created                                        A. Matsushita |
|---------------------------------------------------------------------------|
|   C A U T I O N                                                           |
`--------------------------------------------------------------------------*/



#ifndef _APTFGWSTAT_H
#define _APTFGWSTAT_H

#define FGW_APT_INI_FILE	"/fr0/etc/FgwAPT.ini"

#define UNKNOWN		0
#define PLC_OC_C	1
#define PLC_OC_CV	2
#define PLC_OC_CS1	3

typedef enum {
	UNKNOWNPROTOCOL,
	NTLINK,
	HOSTLINK,
	ETHERNET,
	CLK
} PLC_Protocol;

/*--------------------------------------------------------------------------,
| 関数プロトタイプ宣言                                                                  |
`--------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

PLC_Protocol getPLCProtocol(u_int32 * myPLCType, u_int32 NetID, u_int32 nodeID);
/* NetID,NodeIDから、プロトコルを取得する。NTLinkの場合、PLCの種別も取得する */

#ifdef __cplusplus
}
#endif


#endif
