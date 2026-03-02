/** @file
	@brief メッセージ通信用定義：CIP通信テスト用、CIP-FINSカプセル化用
	@brief (Run⇔Cprocプロセス間通信I/F)
*/
#ifndef ___CPROCCIPFINSCAPSULE_H___
#define ___CPROCCIPFINSCAPSULE_H___

#include "CprocInfoSegments.h"
#include "nsconst.h"

/**
	@brief CIP-FINSカプセル化用クラス・宣言部
*/
typedef struct {
	BYTE		ICF;
	BYTE		RSV;
	BYTE		GCT;
	BYTE		DNA;
	BYTE		DA1;
	BYTE		DA2;
	BYTE		SNA;
	BYTE		SA1;
	BYTE		SA2;
	BYTE		SID;
} FINSPCI_L;
typedef struct _CIPCMD_FINSCAPSULE{
	short		hostNo;		// ホストID		:: この部分は、FINS_USERCMDと互換性あり
	short		msgLen;		// メッセージ長	:: この部分は、FINS_USERCMDと互換性あり
	FINSPCI_L	finsPci;	// FINSヘッダ	:: この部分は、FINS_USERCMDと互換性なし
} CIPCMD_FINSCAPSULE;

class CprocCipFinsCapsule : CprocInfoSegments{
private:
	CIPCMD_FINSCAPSULE*	infp;

public:
	const int	infMaxSize = nsconst::RECEIVE_BUF_SIZE;
	//コンストラクタ
	CprocCipFinsCapsule(char* bufp);

	// パラメータ入出力
	void  setMsgLen( int msgLen );
	int   getMsgLen();
	void  setHostNo( int hostNo );
	int   getHostNo();
	void  setFinsPci( FINSPCI_L* pci );
	void  getFinsPci( FINSPCI_L* pci );

	// セグメント情報の読出/書込
	void  setMsg( char* cmd, int len );
	char* getMsg();

	// メッセージバイト長(全セグメントサイズの和)
	int  getSize();

	/// メッセージバイト長(データ取得時用)
	/// データ取得時は、第2セグメントのサイズがまだセットされていないので、
	/// バッファから取得してセットする
	int  getSizeRef();

	//デストラクタ
	~CprocCipFinsCapsule(){}
};

#endif	//___CPROCCIPFINSCAPSULE_H___
