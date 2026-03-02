/** @file
	@brief プロトコルレイヤ・CCIPGetVariableAddressListコマンド受信要求実行のインターフェイス・宣言部
*/

#ifndef __CCIP_GETVARIABLEADDRESSLIST_RESPONSE_H__
#define __CCIP_GETVARIABLEADDRESSLIST_RESPONSE_H__ 

#include "CCIPResponse.h"
#include "CBinBuff.h"
#include "AddressDataType.h"

/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CCIPGetVariableAddressListResponse : public CCIPResponse {
public:
	/// コンストラクタ
	CCIPGetVariableAddressListResponse(AddressDataType &_type, int proc, int cmd, int nTagCmpNum, CBinBuff *_tagKeyData)
	: type(_type), tagKeyData(_tagKeyData), CCIPResponse(proc, cmd), m_TagRevL(0), m_TagRevH(0), m_nTagCmpNum(nTagCmpNum){ };

	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
	/// デストラクタ
	virtual ~CCIPGetVariableAddressListResponse(){};

private:
	bool	setReadData( short _host, BYTE* buf, int bufSize);
	void	NoTagCheck( int nHostNo, const BYTE* resBuf );

	void	WriteNoTagErrorLog( int nHostNo, int nErrorTagNum, const BYTE* resBuf );
	void  	WriteErrorLog( int nHostNo, DWORD errorKey, int nErrorCode );
	void  	WriteCommErrorLog( int nHostNo, const BYTE* buf, int bufSize );
	
	bool	TagCheck( int nHostNo, const BYTE* resBuf );
	bool	CheckAddress( int nHostNo, WORD i, const BYTE* resBuf );

	bool	SetTagCmpData( int nHostNo, bool bCmpFlag );
	int		IsTagComp( int nHostNo, DWORD dwKey, int Target_DataType, int Target_DataTypeArray, DWORD Target_Size, DWORD Target_ArrayElementNum );

private:
	DWORD		m_TagRevL;
	DWORD		m_TagRevH;
	int 		m_nTagCmpNum;
	
	AddressDataType &type; ///< 要求コマンド情報
	CBinBuff *tagKeyData; ///< 要求コマンドデータ

};

#endif //___CCIP_GETVARIABLEMULTIPLE_RESPONSE___

