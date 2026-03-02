#ifndef  __DEVICECOMMON_H__
#define  __DEVICECOMMON_H__

const BYTE IOKIND_TU_CU_MODECV = 0x01;
const BYTE IOKIND_TU_CU_MODECS = 0x09;


bool ChgIoKindOmAddressBitToChannel( BYTE FromIoKind, BYTE &ToIoKind );

#endif //__DEVICECOMMON_H__
