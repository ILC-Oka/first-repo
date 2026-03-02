/** @file
	@brief プロトコルレイヤ・CCIPGetVariableAccessKeyListコマンド受信要求実行のインターフェイス・宣言部
*/

#ifndef __CCIP_GETVARIABLEACCESSKEYLIST_RESPONSE_H__
#define __CCIP_GETVARIABLEACCESSKEYLIST_RESPONSE_H__ 

#include "CCIPResponse.h"
#include "CBinBuff.h"
#include "AddressDataType.h"
#include "CCIPGetVariableAddressListResponse.h"
#include "TagCheckCommon.h"
/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CCIPGetVariableAccessKeyListResponse : public CCIPResponse {
public:
	/// コンストラクタ
	CCIPGetVariableAccessKeyListResponse(AddressDataType &_type, int proc, int cmd, int nTagCmpNum, CBinBuff *_tagKeyData)
	: type(_type), tagKeyData(_tagKeyData), CCIPResponse(proc, cmd), m_TagRevL(0), m_TagRevH(0), m_nTagCmpNum(nTagCmpNum){ };

	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL);
	/// デストラクタ
	virtual ~CCIPGetVariableAccessKeyListResponse(){};

private:
	bool	setReadData( short _host, BYTE* buf, int bufSize);
	void	NoTagCheck( int nHostNo, const BYTE* resBuf, bool& bCmpFlag );

	void	WriteNoTagErrorLog( int nHostNo, int nErrorTagNum, const BYTE* resBuf );
	void  	WriteErrorLog( int nHostNo, DWORD errorKey, int nErrorCode );
	void  	WriteCommErrorLog( int nHostNo, const BYTE* buf, int bufSize );
	
	bool	TagCheck( int nHostNo, const BYTE* resBuf );
	bool	CheckAddress( int nHostNo, WORD i, const BYTE* resBuf );

	bool	SetTagCmpData( int nHostNo, bool bCmpFlag );
	int		IsTagComp( int nHostNo, DWORD dwKey, int Target_DataType, int Target_DataTypeArray, DWORD Target_Size, DWORD Target_ArrayElementNum );

	bool	isIOMTagCheck( int nHostNo, const BYTE* resBuf, int nErrorTagSize );
private:
	DWORD		m_TagRevL;
	DWORD		m_TagRevH;
	int 		m_nTagCmpNum;
	
	AddressDataType &type; ///< 要求コマンド情報
	CBinBuff *tagKeyData; ///< 要求コマンドデータ

};

/**
	@brief String型の確認
	@param NS_nDataTypeArray		[in] NS側の配列サイズ
	@param Target_nDataType			[in] 相手ホストのデータ型ID
	@param Target_nSize				[in] 相手ホストのサイズ
	@return true:照合一致成功/false:照合不一致
*/
inline int IsNEXStringTag( int NS_nDataTypeArray, int Target_nDataType, int Target_nSize )
{
	if( Target_nDataType != CIP_DATATYPECODE_STRING ){
		//データ型違い
		CIP_DEBUG_PRINT("IsNEXStringTag1 %d %d\n", Target_nDataType, CIP_DATATYPECODE_STRING );
		return DIFF_DATA_TYPE;
	}

	//NEXのSTRINGのサイズは、NEXツールで設定した値と同じ（CJ2とは異なるので注意）
	if( ( NS_nDataTypeArray ) != Target_nSize ){
		//サイズ違い
		CIP_DEBUG_PRINT("IsNEXStringTag2 %d %d\n", NS_nDataTypeArray, Target_nSize );
		return DIFF_STRING_SIZE;
	}

	return TAG_CMP_SUCCESS;	
}

#endif //__CCIP_GETVARIABLEACCESSKEYLIST_RESPONSE_H__

