/** @file
	@brief FINS定数
*/
#ifndef __MYFINS_H__
#define __MYFINS_H__

#include "CommonDef.h"
#include <string.h>
#include <finshead.h>
#include <finspdu.h>
#include <FgwConfig.h>
#include <endian.h>

#define		cFGWMSG_MESSAGEMAXLENGTH		2048	//TODO:linux

// header buffer is used for making response header
const int MaxUnitNameLen 		= MAX_COMMENT_SIZE;

// constant::comu::fins::pdu -> pdu is message without header
// ----------- FINS Data Info --------------
const int  PduMaxLen     			= cFGWMSG_MESSAGEMAXLENGTH;		// 2048
const int  ReadRespDataMaxLen 		= PduMaxLen - ( sizeof( tFinsPduReadResponse ) -1);
const int  WriteCmdDataMaxLen		= PduMaxLen - ( sizeof( tFinsPduWriteCommand ) -1);
// Fins Command / Function Code
const ushort FinsCmd_ReadMem    	= 0x0101;
const ushort FinsCmd_WriteMem   	= 0x0102;
const ushort FinsCmd_ReadMultiMem   = 0x0104;
const ushort FinsCmd_GetDeviceInfo  = 0x0501;
const ushort FinsCmd_ModbusRtu		= 0x2804;

// リセットコマンド
// 転送プログラムがファイルをダウンロードする前は以下のFinsコマンド・コードを送ってくる
// APETNがこれを受信したら、TCPコネクションをクローズする
const ushort FinsCmd_SoftReset		= 0x3225;

//Fins MemoryType : Bit Access
const uchar	FinsMemType_CIO_Bit		= 0x30;
const uchar FinsMemType_CIO_Bit2	= 0x00;
const uchar FinsMemType_WR_Bit		= 0x31;
const uchar	FinsMemType_HR_Bit		= 0x32;
const uchar FinsMemType_DM_Bit		= 0x02;

//Fins MemoryType :  Chanel / Word / Ushort Access
const uchar	FinsMemType_CIO_Word	= 0xB0;
const uchar FinsMemType_CIO_Word2	= 0x80;
const uchar FinsMemType_WR_Word		= 0xB1;
const uchar	FinsMemType_HR_Word		= 0xB2;
const uchar FinsMemType_DM_Word		= 0x82;
const int OmittedFinsCommandLen = 6;


//自分のFins情報
typedef struct{
	int      protocol;  ///Hosttable.ini[HOST(%d)]Protocol
	FINSADDR finsAddr;  ///Hosttable.ini[HOST(%d)]NetAddr,NodeAddr,UnitAddr
	int timeoutMSec;    ///Hosttable.ini[HOST(%d)]TimeOut
}FinsHostInfo;

typedef struct{
	FINSHEAD            header;
	tFinsPduReadCommand pdu;
	bool valid;
}FinsRequestInfo;

/**
	@brief Finsコマンド受信用のメッセージバッファ
	@class FinsMessage
*/
class FinsMessage{
public:
	FinsMessage():dataLen(0){ memset(&head, 0, sizeof(FINSHEAD)); memset(data, 0, PduMaxLen);}
	void setHeader(const FINSHEAD *_head) { memcpy(&head, _head, sizeof(FINSHEAD)); }
	FINSHEAD *getHeader() {return &head;}
	void copyHeader(FINSHEAD *_head) const { if (_head) memcpy(_head, &head, sizeof(FINSHEAD)); }
	uchar *getDataBuffer() {return data;}
	void setHostNo(uchar hostNo) {head.finsPci.DA1 = hostNo;}
	uint getHostNo() const {return head.finsPci.DA1;}
	void setSID(uchar sid) {head.finsPci.SID = sid;}
	uchar getSID() const {return head.finsPci.SID;}
	void setDataLen( uint _byteNum ){dataLen = _byteNum;}
	uint getDataLen() {return dataLen;}
	uchar getMemoryType() const { return ((pFinsPduReadCommand)data)->var.type;}
	ushort getNumberOfElements() const { return GETCHANNEL(((pFinsPduReadCommand)data)->factor);}
	uchar getBitAddress() const { return ((pFinsPduReadCommand)data)->var.relay;}
	void setErrorResponse(long res) {
		short parm = htobe16((short)res);
		memcpy(&data[2], &parm, 2);
		dataLen = 4; 
	}
	bool isError() const {return (data[2] != 0 || data[3] != 0);}
	// 識別子をSID(1バイト) から TransactionID(2バイト)に変更 2015/11/02
	ushort setTransId(short num);
	ushort getTransId() const;
private:
	FINSHEAD head;  ///< Finsメッセージ受信ヘッダ
	uchar data[PduMaxLen];  ///< Finsメッセージ受信バッファ
	uint dataLen;
	uchar transId_hi;	// 識別子をSID(1バイト) から TransactionID(2バイト)に変更 2015/11/02
};

/**
	@class FinsMessageArray
	@brief FinsMessage*の単純な入れ物
*/
class FinsMessageArray {
public:
	FinsMessageArray(): size(0),index(0) {	msgArray = new FinsMessage* [80];	}
	~FinsMessageArray() { clear(); delete[] msgArray; }
	void add(FinsMessage* msg)
	{
		if (size < 80)
		{
			msgArray[size] = msg;
			size++;
		}
	}
	void clear() { size = 0; }

	///foreach
	FinsMessage*	at(int i) { if (i < size) return msgArray[i]; return NULL; }
	FinsMessage*	start() { index = 0; return at(index);	}
	FinsMessage*	next() { return at(++index); }

private:
	int 			size;
	int				index;  ///foreach
	FinsMessage**	msgArray;
};

#endif  //__MYFINS_H__
