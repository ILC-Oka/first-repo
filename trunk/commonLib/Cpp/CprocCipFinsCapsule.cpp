/** @file
	@brief メッセージ通信用定義：CIP通信テスト用、CIP-FINSカプセル化用
	@brief (Run⇔Cprocプロセス間通信I/F)
*/

#include "CprocCommonInclude.h"

#include "CNSCommon.h"
typedef unsigned char	BYTE;
#include "cproccipfinscapsule.h"
//#include "NSConst.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/**
	@brief CIP-FINSカプセル化用クラス・定義部
*/
//コンストラクタ
CprocCipFinsCapsule::CprocCipFinsCapsule(char* bufp) : CprocInfoSegments( bufp, 2), infMaxSize(nsconst::RECEIVE_BUF_SIZE) {
	// 第1セグメントにCIPCMD_FINSCAPSULEを格納(値操作はポインタinfpを使用)
	setSegSize( 0, sizeof( CIPCMD_FINSCAPSULE ) );
	infp = (CIPCMD_FINSCAPSULE*)(ptrSegment( 0 ));

	// 第2セグメントはメッセージを格納
	setSegSize( 1, 0 );
	CUSERCMD_DEBUG_PRINT("CprocCipFinsCapsule: infp=%X\n", infp );
	CUSERCMD_DEBUG_PRINT("CprocCipFinsCapsule: segNum=%d\n", getSegNum() );
	CUSERCMD_DEBUG_PRINT("CprocCipFinsCapsule: [0]inf size=%d, ofs=%d\n", getSegSize( 0 ), getSegOffset( 0 ) );
	CUSERCMD_DEBUG_PRINT("CprocCipFinsCapsule: [1]msg size=%d, ofs=%d\n", getSegSize( 1 ), getSegOffset( 1 ) );
}

// パラメータ入出力
void  CprocCipFinsCapsule::setMsgLen( int msgLen ){
	infp->msgLen = msgLen;
	setSegSize( 1, msgLen );
}
int   CprocCipFinsCapsule::getMsgLen(){ return infp->msgLen; }
void  CprocCipFinsCapsule::setHostNo( int hostNo ){ infp->hostNo = hostNo; }
int   CprocCipFinsCapsule::getHostNo(){ return infp->hostNo; }
void  CprocCipFinsCapsule::setFinsPci( FINSPCI_L* pci ){ memcpy( &(infp->finsPci), pci, sizeof(FINSPCI_L) ); }
void  CprocCipFinsCapsule::getFinsPci( FINSPCI_L* pci ){ memcpy( pci, &(infp->finsPci), sizeof(FINSPCI_L) ); }

// セグメント情報の読出/書込
void  CprocCipFinsCapsule::setMsg( char* cmd, int len ){ setSegment( 1, cmd, len ); }
char* CprocCipFinsCapsule::getMsg(){ return ptrSegment( 1 ); }

// メッセージバイト長(全セグメントサイズの和)
int  CprocCipFinsCapsule::getSize(){ return getAllSegSize(); };

/// メッセージバイト長(データ取得時用)
/// データ取得時は、第2セグメントのサイズがまだセットされていないので、
/// バッファから取得してセットする
int  CprocCipFinsCapsule::getSizeRef(){
	setSegSize( 1, getMsgLen() );
	return getAllSegSize();
}
