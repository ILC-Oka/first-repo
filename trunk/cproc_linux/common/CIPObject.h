
/** @file
	@brief CIP関連で使用するinline共通関数
*/
#ifndef __CCIP_OBJECT_H__
#define __CCIP_OBJECT_H__ 

#define MAX_NUMBER_OF_ACCESSKEYS		144
#define TAGREVISION_SIZE	8	//TAG REVISION ID のサイズ

//-------------------------------------------------
// UserMemoryObject::GetMemoryMultiple
//-------------------------------------------------
const BYTE	GETMEMORYMULTIPLE_HEAD[] = {
		0x54			/* ServiceCode: Get_Memory_Multiple */
	,	0x02			/* IOISize(WordSize): 2 */
	,	0x20			/* LogicalSegmentType: Class */
	,	0xB8			/* ClassID: User Memory */
	,	0x24			/* LogicalSegmentType: Instance */
	,	0x00			/* InstanceID(Class指定の場合は0) */
};

#define GETMEMORYMUL_TAGDATAREVISION_OFFSET		sizeof(GETMEMORYMULTIPLE_HEAD)
#define GETMEMORYMUL_ADDRESS_OFFSET				(GETMEMORYMUL_TAGDATAREVISION_OFFSET + TAGREVISION_SIZE)

//-------------------------------------------------
// UserMemoryObject::SetMemory
//-------------------------------------------------
const BYTE	SETMEMORY_HEAD[] = {	/// CIP Headerです。BlockStringNWrite等、サービスによって固定となります。詳細についてはCIP仕様書を確認してください。
		0x4A			/* ServiceCode: SetMemory ID */
	,	0x02			/* IOISize(WordSize): 2 (LogicalSegment（1byte）とID（1byte）で1単位（Word）。BlockStringNWriteの場合、ClassとInstanceの分があるのでSizeは2となる。)*/
	,	0x20			/* LogicalSegment/ClassID/8bit: 001 000 00 詳細は仕様書参照。 */
	,	0xB8			/* ClassID: User Memory (Class指定しない場合は0) */
	,	0x24			/* LogicalSegment/InstanceID/8bit: 001 001 00 詳細は仕様書参照。  */
	,	0x00			/* InstanceID(01:CIO、03:DM、等。テンポラリでCIOをセットする。実際はmakeHeadにてデバイス種類に合った値をセットします。 */
};

#define SETMEMORY_TAGDATAREVISION_OFFSET	sizeof(SETMEMORY_HEAD)
#define SETMEMORY_ADDRESS_OFFSET			(SETMEMORY_TAGDATAREVISION_OFFSET + TAGREVISION_SIZE)
#define SETMEMORY_NUM_OFFSET 				(SETMEMORY_ADDRESS_OFFSET + CIP_ADDRESS_SIZE)
#define SETMEMORY_HEADER_SIZE 				(SETMEMORY_NUM_OFFSET+2)
#define	SETMEMORY_ADRRESSBITVALUE_OFFSET	(SETMEMORY_ADDRESS_OFFSET + 1)
#define	SETMEMORY_ADRRESSVALUE_OFFSET	   	(SETMEMORY_ADDRESS_OFFSET + 2)

//----------------------------------------------------------
// UserVariableMornitoringObject::GetVariableAddressList
//----------------------------------------------------------
const BYTE	GETVARIABLEADDRESSLIST_HEAD[] = {
		0x55			/* ServiceCode: Complex Block String N Read */
	,	0x02			/* IOISize(WordSize): 2 */
	,	0x20			/* LogicalSegmentType: Class */
	,	0x6D			/* ClassID: Variable Monitoring */
	,	0x24			/* LogicalSegmentType: Instance */
	,	0x00			/* InstanceID(Class指定の場合は0) */
	,	0x00			/* Handle No (L) */
	,	0x00			/* Handle No (H) */
	,	0xFF			/* シーケンシャルID(L) */
	,	0x3F			/* シーケンシャルID(H) */
	,	0x00			/* データフォーマット(L) */	//論理アドレス
	,	0x00			/* データフォーマット(H) */
	,	0x00			/* Reserved(L) */
	,	0x00			/* Reserved(H) */
};
	
//-------------------------------------------------
// UserMemoryObject::GetVariableMultipleByAccessKey
//-------------------------------------------------
const BYTE	GETVARIABLEMULTIPLEBYACCESSKEY_HEAD[] = {
		0x55			/* ServiceCode: Get_Variable_Multiple_By_AccessKey */
	,	0x02			/* IOISize(WordSize): 2 */
	,	0x20			/* LogicalSegmentType: Class */
	,	0xB8			/* ClassID: User Memory */
	,	0x24			/* LogicalSegmentType: Instance */
	,	0x00			/* InstanceID(Class指定の場合は0) */
};

#define GETVARIABLEMUL_TAGDATAREVISION_OFFSET		sizeof(GETVARIABLEMULTIPLEBYACCESSKEY_HEAD)
#define GETVARIABLEMUL_SERVICEREVISION_OFFSET		(GETVARIABLEMUL_TAGDATAREVISION_OFFSET + TAGREVISION_SIZE)
#define GETVARIABLEMUL_NUM_OFFSET 					(GETVARIABLEMUL_SERVICEREVISION_OFFSET + SERVICEREVISION_SIZE)
#define GETVARIABLEMUL_ADDRESS_OFFSET				(GETVARIABLEMUL_NUM_OFFSET + NUMBER_OF_VARIABLES_SIZE)
#define GETVARIABLEMUL_OFFSET_OFFSET				(GETVARIABLEMUL_ADDRESS_OFFSET + CIP_ACCESSKEY_SIZE)
#define GETVARIABLEMUL_BIT_TO_BE_READ_OFFSET		(GETVARIABLEMUL_OFFSET_OFFSET + OFFSET_SIZE)
	
#define SERVICEREVISION_SIZE		2	//SERVICE REVISION ID のサイズ
#define NUMBER_OF_VARIABLES_SIZE	2	//NumberofVariables のサイズ
#define BIT_OFFSET_SIZE				4	//BitOffset のサイズ
#define OFFSET_SIZE					4	//Offset のサイズ
#define BIT_TO_BE_READ_SIZE			4	//Bit_to_be_read のサイズ
	
//-------------------------------------------------
// UserMemoryObject::SetVariableMultipleByAccessKey
//-------------------------------------------------
const BYTE	SETVARIABLEMULTIPLEBYACCESSKEY_HEAD[] = {	/// CIP Headerです。BlockStringNWrite等、サービスによって固定となります。詳細についてはCIP仕様書を確認してください。
		0x56			/* ServiceCode: Set_Variable_Multiple_By_AccessKey ID */
	,	0x02			/* IOISize(WordSize): 2 (LogicalSegment（1byte）とID（1byte）で1単位（Word）。BlockStringNWriteの場合、ClassとInstanceの分があるのでSizeは2となる。)*/
	,	0x20			/* LogicalSegment/ClassID/8bit: 001 000 00 詳細は仕様書参照。 */
	,	0xB8			/* ClassID: User Memory (Class指定しない場合は0) */
	,	0x24			/* LogicalSegment/InstanceID/8bit: 001 001 00 詳細は仕様書参照。  */
	,	0x00			/* InstanceID(01:CIO、03:DM、等。テンポラリでCIOをセットする。実際はmakeHeadにてデバイス種類に合った値をセットします。 */
};

#define DATABYTE_SIZE		2		//DATABYTE のサイズ	
#define BIT_TO_BE_WRITTEN_SIZE	4	//Bit_to_be_written のサイズ
#define WRITEDATABYTE_SIZE		2		//書き込みデータのサイズ	
	
#define SETVARIABLEMUL_TAGDATAREVISION_OFFSET	sizeof(SETVARIABLEMULTIPLEBYACCESSKEY_HEAD)
#define SETVARIABLEMUL_SERVICEREVISION_OFFSET	(SETVARIABLEMUL_TAGDATAREVISION_OFFSET + TAGREVISION_SIZE)
#define SETVARIABLEMUL_NUM_OFFSET 				(SETVARIABLEMUL_SERVICEREVISION_OFFSET + SERVICEREVISION_SIZE)
#define SETVARIABLEMUL_DATABYTE_OFFSET			(SETVARIABLEMUL_NUM_OFFSET + NUMBER_OF_VARIABLES_SIZE)
#define SETVARIABLEMUL_ACCESSKEY_OFFSET			(SETVARIABLEMUL_DATABYTE_OFFSET + DATABYTE_SIZE)
#define SETVARIABLEMUL_OFFSET_OFFSET			(SETVARIABLEMUL_ACCESSKEY_OFFSET + CIP_ACCESSKEY_SIZE)
#define	SETVARIABLEMUL_BITTOBEWRITTEN_OFFSET   	(SETVARIABLEMUL_OFFSET_OFFSET + OFFSET_SIZE)
#define	SETVARIABLEMUL_WRITEVALUE_OFFSET	   	(SETVARIABLEMUL_BITTOBEWRITTEN_OFFSET + BIT_TO_BE_WRITTEN_SIZE)

	
#define SETVARIABLEMUL_HEADER_SIZE 				SETVARIABLEMUL_WRITEVALUE_OFFSET
//#define	SETVARIABLEMUL_ADRRESSBITVALUE_OFFSET	(SETVARIABLEMUL_ADDRESS_OFFSET + 1)
//#define	SETVARIABLEMUL_ADRRESSVALUE_OFFSET	   	(SETVARIABLEMUL_ADDRESS_OFFSET + 2)
	
//----------------------------------------------------------
// UserVariableMornitoringObject::GetVariableAccessKeyList
//----------------------------------------------------------
const BYTE	GETVARIABLEACCESSKEYLIST_HEAD[] = {
		0x56			/* ServiceCode: Complex Block String N Read */
	,	0x02			/* IOISize(WordSize): 2 */
	,	0x20			/* LogicalSegmentType: Class */
	,	0x6D			/* ClassID: User Memory */
	,	0x24			/* LogicalSegmentType: Instance */
	,	0x00			/* InstanceID(Class指定の場合は0) */
	,	0x00			/* Handle No (L) */
	,	0x00			/* Handle No (H) */
	,	0xFF			/* シーケンシャルID(L) */
	,	0x3F			/* シーケンシャルID(H) */
	,	0x00			/* データフォーマット(L) */	//論理アドレス
	,	0x00			/* データフォーマット(H) */
	,	0x00			/* Reserved(L) */
	,	0x00			/* Reserved(H) */
};

//-------------------------------------------------
// IdentityObject
//-------------------------------------------------
const BYTE	IDENTITY_HEAD[] = {	/// CIP Headerです。
		0x01			/* ServiceCode: SetMemory ID */
	,	0x02			/* IOISize(WordSize): 2 (LogicalSegment（1byte）とID（1byte）で1単位（Word）。BlockStringNWriteの場合、ClassとInstanceの分があるのでSizeは2となる。)*/
	,	0x20			/* LogicalSegment/ClassID/8bit: 001 000 00 詳細は仕様書参照。 */
	,	0x01			/* ClassID: User Memory (Class指定しない場合は0) */
	,	0x24			/* LogicalSegment/InstanceID/8bit: 001 001 00 詳細は仕様書参照。  */
	,	0x01			/* InstanceID(01:CIO、03:DM、等。テンポラリでCIOをセットする。実際はmakeHeadにてデバイス種類に合った値をセットします。 */
};

const BYTE	IDENTITY_RSP_HEAD[] = {	//対象機種と接続できているとき
		0x81
	,	0x00
	,	0x00
	,	0x00
};

//レスポンスデータのサイズ情報(CJ2)
#define	GET_VAL_ADD_LIST_RSP_HEAD					16		//ヘッダ部
#define	GET_VAL_ADD_LIST_RSP_ADRESSINFO_SIZE		20		//ADDRESSINFO部

#define	GET_VAL_ADD_LIST_RSP_ERRORRESPONSE_OFFSET	8
#define	GET_VAL_ADD_LIST_RSP_RESPONSE_OFFSET	   	6

#define GET_VAL_ADD_LIST_RSP_GENERALSTATUS			2
#define GET_VAL_ADD_LIST_RSP_ADDITIONALSTATUS		3

//レスポンスデータ(RevisionID以降)の各値のオフセット位置(CJ2)
#define	GET_VAL_ADD_LIST_RSP_TAGREVL_OFFSET			0	//RevisionID(L)
#define	GET_VAL_ADD_LIST_RSP_TAGREVH_OFFSET			4	//RevisionID(H)
#define	GET_VAL_ADD_LIST_RSP_TAGNUM_OFFSET			8	//送信するタグ数
#define	GET_VAL_ADD_LIST_RSP_ADRESSINFO_OFFSET		10	//ADDRESSINFO

//レスポンスデータ(ADRESSINFO)の各値のオフセット位置(CJ2)
#define	GET_VAL_ADD_LIST_RSP_AREATYPE_OFFSET		0
#define	GET_VAL_ADD_LIST_RSP_ADRESSVALUE_OFFSET    	2
#define	GET_VAL_ADD_LIST_RSP_DATATYPE_OFFSET 		6
#define	GET_VAL_ADD_LIST_RSP_DATATYPE_ARRAY_OFFSET 	7
#define	GET_VAL_ADD_LIST_RSP_SIZE_OFFSET	 		8
#define	GET_VAL_ADD_LIST_RSP_ARRAY_SIZE_OFFSET		12
#define	GET_VAL_ADD_LIST_RSP_BIT_OFFSET				16

#define	GET_VAL_ADD_LIST_RSP_KEY_SIZE				sizeof(DWORD)
#define	GET_VAL_ADD_LIST_RSP_ERRORNO_OFFSET			0
#define GET_VAL_ADD_LIST_RSP_ERRORNUM_OFFSET  	 	2

#define	GET_VAL_ADD_LIST_RSP_ERRORNO_SIZE     		2


//レスポンスデータのサイズ情報(NEX-NJ)
#define	GET_VAL_AKEY_LIST_RSP_HEAD					16		//ヘッダ部
#define	GET_VAL_AKEY_LIST_RSP_ADRESSINFO_SIZE		24		//ADDRESSINFO部

#define	GET_VAL_AKEY_LIST_RSP_ERRORRESPONSE_OFFSET	8
#define	GET_VAL_AKEY_LIST_RSP_RESPONSE_OFFSET	   	6

#define GET_VAL_AKEY_LIST_RSP_GENERALSTATUS			2
#define GET_VAL_AKEY_LIST_RSP_ADDITIONALSTATUS		3

//レスポンスデータ(RevisionID以降)の各値のオフセット位置(NEX-NJ)
#define	GET_VAL_AKEY_LIST_RSP_TAGREVL_OFFSET			0	//RevisionID(L)
#define	GET_VAL_AKEY_LIST_RSP_TAGREVH_OFFSET			4	//RevisionID(H)
#define	GET_VAL_AKEY_LIST_RSP_TAGNUM_OFFSET				8	//送信するタグ数
#define	GET_VAL_AKEY_LIST_RSP_ADRESSINFO_OFFSET			10	//ADDRESSINFO

//レスポンスデータ(ADRESSINFO)の各値のオフセット位置(NEX-NJ)
#define	GET_VAL_AKEY_LIST_RSP_SPECIFIED_METHOD_OFFSET	0
#define	GET_VAL_AKEY_LIST_RSP_BIT_OFFSET				5
#define	GET_VAL_AKEY_LIST_RSP_DATATYPE_OFFSET 			10
#define	GET_VAL_AKEY_LIST_RSP_DATATYPE_ARRAY_OFFSET 	11
#define	GET_VAL_AKEY_LIST_RSP_ARRAY_SIZE_OFFSET			12
#define	GET_VAL_AKEY_LIST_RSP_SIZE_OFFSET	 			20

#define	GET_VAL_AKEY_LIST_RSP_KEY_SIZE					sizeof(DWORD)
#define	GET_VAL_AKEY_LIST_RSP_ERRORNO_OFFSET			0
#define GET_VAL_AKEY_LIST_RSP_ERRORNUM_OFFSET  	 		2

#define	GET_VAL_AKEY_LIST_RSP_ERRORNO_SIZE     			2

//タグなしエラー時のレスポンスコード(先頭3byte)(CJ2)
const BYTE	GETVARIABLEADDRESSLIST_NOTAG_RES_HEAD[] = {
		0xd5			/* Response ServiceCode  */
	,	0x00
	,	0x20
};
//タグなしエラー時のレスポンスコード(Addステータス 2byte)(CJ2)
const BYTE	GETVARIABLEADDRESSLIST_NOTAG_RES_ADD[] = {
		0xff
	,	0x00
};

//PLCの設定更新中エラーのレスポンスコード(先頭6byte)(CJ2)
const BYTE	GETVARIABLEADDRESSLIST_OBJECT_STATE_CONFLICT_HEAD[] = {
		0xd5			/* Response ServiceCode  */
	,	0x00
	,	0x0C
	,	0x01
	,	0x10
	,	0x80
};

//正常時のレスポンスコード(先頭3byte)(CJ2)
const BYTE	GETVARIABLEADDRESSLIST_RES_HEAD[] = {
		0xd5			/* Response ServiceCode  */
	,	0x00
	,	0x00
};

//タグなしエラー時のレスポンスコード(先頭3byte)(NEX-NJ)
const BYTE	GETVARIABLEACCESSKEYLIST_NOTAG_RES_HEAD[] = {
		0xd6			/* Response ServiceCode  */
	,	0x00
	,	0x20
};
//タグなしエラー時のレスポンスコード(Addステータス 2byte)(NEX-NJ)
const BYTE	GETVARIABLEACCESSKEYLIST_NOTAG_RES_ADD[] = {
		0xff
	,	0x00
};

//PLCの設定更新中エラーのレスポンスコード(先頭6byte)(NEX-NJ)
const BYTE	GETVARIABLEACCESSKEYLIST_OBJECT_STATE_CONFLICT_HEAD[] = {
		0xd6			/* Response ServiceCode  */
	,	0x00
	,	0x0C
	,	0x01
	,	0x10
	,	0x80
};

//サポート外サービスエラーのレスポンスコード(先頭4byte)(CJ2)
const BYTE	GETVARIABLEACCESSKEYLIST_SERVICE_NOT_SUPPORTED_HEAD[] = {
		0xd6			/* Response ServiceCode  */
	,	0x00
	,	0x08
	,	0x00
};
//正常時のレスポンスコード(先頭3byte)(NEX-NJ)
const BYTE	GETVARIABLEACCESSKEYLIST_RES_HEAD[] = {
		0xd6			/* Response ServiceCode  */
	,	0x00
	,	0x00
};

#endif //__CCIP_OBJECT_H__
