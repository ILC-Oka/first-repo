// ============================================================================
// @(h) IPSSTagUtl.cpp
// ============================================================================

#ifndef _TAGUTLDEF_H
#define _TAGUTLDEF_H

//参考
//#define IPSS_NUM_SEL_INT		0x0000		/* 1:符号付きﾜｰﾄﾞ */
//#define IPSS_NUM_SEL_UINT		0x0001		/* 0:符号なしﾜｰﾄﾞ */
//#define IPSS_NUM_SEL_DINT		0x0002		/* 3:符号付き2ﾜｰﾄﾞ */
//#define IPSS_NUM_SEL_UDINT	0x0003		/* 2:符号なし2ﾜｰﾄﾞ */
//#define IPSS_NUM_SEL_REAL		0x0004		/* 4:実数 */
//#define IPSS_NUM_SEL_BCD2		0x0005		/* 5:BCD */
//#define IPSS_NUM_SEL_BCD2L	0x0006		/* 6:BCD2ﾜｰﾄﾞ */
//#define IPSS_NUM_SEL_BCD1S	0x0007		/* 7:符号付きBCD(F) */
//#define IPSS_NUM_SEL_BCD1SL	0x0008		/* 8:符号付きBCD2ﾜｰﾄﾞ(F) */
//#define IPSS_NUM_SEL_BCD2S	0x0009		/* 9:符号付きBCD(1) */
//#define IPSS_NUM_SEL_BCD2SL	0x000A		/* 10:符号付きBCD2ﾜｰﾄﾞ(1) */
#define CHECK_BOOL				0x0100		//BOOL型
#define CHECK_BYTE				0x0200		//BOOL型
#define CHECK_CHANNEL			0x0300		//CHANNEL型
#define CHECK_DCHANNEL			0x0400		//DCHANNEL型
#define CHECK_LCHANNEL			0x0500		//LCHANNEL型
#define CHECK_BOOL_CHANNEL		0x0600		//BOOL/CHANNEL型
#define CHECK_BYTE_CHANNEL		0x0700		//BYTE/CHANNEL型
#define CHECK_CHANNEL_DCHANNEL	0x0800		//CHANNEL/DCHANNEL型
#define CHECK_BOOL_DCHANNEL		0x0900		//BOOL/DCHANNEL型

#define CHECK_MACROSIZE			0xD000		//マクロのチェック処理行う(サイズチェック)
#define INVALID_CHECK			0xE000		//チェックしない。
#define INVALID_CHECK_PTMEM		0xE000		//チェックしない。(PTMEMのみ使用するため)
#define ERROR_DATATYPE			0xF000		//エラー

////エラー(RUN/CPROC間の取り決め)
// タグのデータ型と部品の型が不一致の時のエラーステータス
#define DATATYPEERROR_FLG		0xFFFF		

//TagDeviceか確認する。
bool IsTagDevice( unsigned short nType );
int GetAddressNumDataSize( unsigned short nType );
int GetAddressNumDataType( unsigned short nType );
unsigned short GetTagDeviceType( int nType );

bool IsDataTypeSize( int nPartDataType, int TagDataType );
bool IsMacroDataSize( int nSize, DWORD dwTagListNo, int TagDataType, DWORD dwArraySize );
bool CheckArraySize( DWORD dwTagListNo, int TagDataType, DWORD dwArraySize );
DWORD GetTagDeviceToListNo( WORD wListNo1 );

void GetListNoToTagDevice( DWORD dwListNo, WORD &wListNo1 );

WORD SetDataTypeCheckError( WORD wListNo1 );
bool IsDataTypeCheckError( DWORD dwListNo );

#endif
