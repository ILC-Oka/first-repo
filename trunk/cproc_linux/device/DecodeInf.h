/** @file
	@brief	デコード情報保持クラス（宣言部）
	@note	2007.08.14 新規作成 CNSDecoder.hから分離。
	
*/
#ifndef ___DECODE_INF__H___
#define ___DECODE_INF__H___

#include "plctable.h"
#include "CStr2Num.h"
#include "nsconst.h"
//----------------------------------------------
// (注意)
// host と hostID がメンバ変数に存在する理由は、
// host は、途中の処理でエラー判定された場合にエラーコードに変換されるため
// ホスト番号が失われるため hostIDにホスト番号の情報を常に持たせる。
//-------------------------------------------------

#define INVALID_SBSWTYPE		-1

//NEXCJ互換エリア、ARエリアの不連続エリア設定
//[2011/01/05][NSV850][NEX-NJ対応][kajikawa]
#define	RANGE_NEX_AR_L0			0
#define	RANGE_NEX_AR_H0			1472
#define	RANGE_NEX_AR_L1			10000
#define	RANGE_NEX_AR_H1			11536
//NEXCJ互換エリア、AR0のアドレスはAR10000のアドレスを基準に1600オフセットを加えた場所
#define	OEESET_NEX_AR0			1600

class DecodeInf {
private:
	int protocol;				///< プロトコル番号
	short host;					///< ホスト番号(ホスト番号+デバイスの解析後またはそれ以降で)
	short hostID;				///< ホスト番号(ホスト番号の解析時)  
	int model;					///< 機種番号
	int len;					///< 指定された型のデータ長(チャネル単位 0はビット)
	int channelNo;				///< チャネル種別番号
	BYTE ioKind;				///< I/O種別
	
	// 2006.01.12	[NSV660]マルチベンダ(Siemens)対応
	unsigned short nBlockNo;	///<ブロック番号

	// [NSV800]CJ2/EIP対応
	unsigned long listNo;		///<順番号
	int			  tagFlg;		///<1:タグ 0:アドレス
	
	// [NSV840]NEX-NJ対応
	///<NEXネイティブエリア/CJ2タグ通信の場合のみVM、NEXのCJ互換エリア/CJ2アドレス通信の場合はFINSフォーマット
	BYTE		  AddressTag[RESPCODE_ADDRESS_SIZE];
	
	unsigned long addr;			///< アドレス値
	unsigned long bit;			///< ビット位置
	int num;					///< 指定要素数
	int priorMonitoFlg;			///< 優先読み出しモニタ指定フラグ
	
public:
	DecodeInf() : protocol(0),
		host(0),
		hostID(0),
		model(0),
		len(0),
		channelNo(0),
		ioKind(0),
		addr(0),
		bit(0),
		num(0),
		priorMonitoFlg(0),
		// 2006.01.12	[NSV660]マルチベンダ(Siemens)対応
		nBlockNo(0),
		// 2008.02.4	[NSV800]CJ2EIP対応
		listNo(0),
		tagFlg(0)
	{
		// 2010.02.25	[NSV840]NEX-NJ対応 エラーダイアログにタグ名を表示させる
		memset(AddressTag, 0x00, sizeof(AddressTag));
	}
	int getProtocol() const { return protocol; }
	void setProtocol(int parm) { protocol = parm; }
	short getHost() const { return host; }
	void setHost(int _host) { host = _host; }
	short getHostID() const { return hostID; }
	void setHostID(int _host) { hostID = _host; }
	int getModel() const { return model; }
	void setModel(int _model) { model = _model; }
	int getTypeLen() const { return len; }
	void setTypeLen(int _len) { len = _len; }
	int getChannelNo() const { return channelNo; }
	void setChannelNo(int no){ channelNo = no; }
	BYTE getIoKind() const { return ioKind; }
	void setIoKind(BYTE kind) { ioKind = kind; }
	
	// 2006.01.12	[NSV660]マルチベンダ(Siemens)対応
	unsigned short getBlockNo() const { return nBlockNo; }
	void  setBlockNo(unsigned short blockno) { nBlockNo = blockno; }
	
	unsigned long getAddr() const { return addr; }
	void setAddr(unsigned long _addr){ addr = _addr; }
	unsigned long getBit() const { return bit; }
	void setBit(unsigned long _bit) { bit = _bit; }
	int getNum() const { return num; }
	void setNum(int _num){ num = _num; }
	int getPriorMonitorFlg(){return priorMonitoFlg;}
	void setPriorMonitorFlg(int _flg){priorMonitoFlg = _flg;}
	
	/// 以下のソースはDecodeInf.cppに移動
	int getChannelNum();
	bool getCommand(int chNo, BYTE *cmd );
	bool getCommand(int chNo, BYTE *cmd, int SBSWType );

	/// 2008.02.14 [NSV800]CJ2/EIP対応 
	bool getCommandTag(BYTE *cmd);
	
	// 2006.02.17	[NSV660]マルチベンダ(Siemens)対応
	bool isByte();
	
	//[NSV800]CJ2/EIP対応
	unsigned long getListNo() const { return listNo; }
	void setListNo(unsigned long _listNo) { listNo = _listNo; }

	int getTagFlg() const { return tagFlg; }
	void setTagFlg(int _tagFlg) { tagFlg = _tagFlg; }
	
	//[NSV840]NEX-NJ対応 エラーダイアログにタグ名を表示させる
	void getAddressTag(BYTE *cmd){
		//VM情報もしくはFINSフォーマットアドレス情報
		memcpy( cmd, AddressTag, sizeof(AddressTag));
	}
	void setAddressTag(BYTE *cmd,int size){
		//VM情報もしくはFINSフォーマットアドレス情報
		memcpy( AddressTag, cmd, size);
	}

private:
	void GetOffset( int chNo, unsigned long &tempAddr, unsigned long &tempBit, unsigned long &tempListNo );
	void CalcAddressOffset( int chNo, unsigned long &tempAddr, unsigned long &tempBit, unsigned long &tempListNo );
	void CalcTagOffset( int chNo, unsigned long &tempAddr, unsigned long &tempBit, unsigned long &tempListNo );

	//OMRONデバイス用(範囲外のCVモードをCSモードに変換する)
	BYTE ChgIoKindForOmDevice( BYTE fromIoKind, unsigned long &tempAddr );

};


#endif //___DECODE_INF__H___
