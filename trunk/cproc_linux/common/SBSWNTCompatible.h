/** @file	SBSWNTCompatible.h

	@brief	SBSW NT互換用テーブル 定義ファイル
	@note	2007.01.19 新規作成 SBSWWriteService.cpp、CFins0101Response.cpp
			CFins0104Response.cppにあったものを移動
*/
#ifndef __SBSW_NT_COMPATIBLE_H__
#define __SBSW_NT_COMPATIBLE_H__

/// [NSV623A]NT互換開発
struct NT_COMPATIBLE_TABLE{
	int nBit;
	int nNo;
};

#define NT_CONTROL_AREA_CH_OFFSET		3		///< NT制御エリアのオフセット(+3CH)
#define NT_TABLE_NUM 					6		///< NT_CompatibleTableの個数

#define NT_CONTROL_AREA_BIT_OFFSET		48		///< 制御エリアのオフセット（+3CH ビット単位）
#define NT31_631_NOTICE_AREA_OFFSET		1		///< 通知エリアのオフセット（+1CH）
#define NT30_620_NOTICE_AREA_OFFSET 	1		///< 通知エリアのオフセット（+2CHからだが+1CHはゼロリセットするため）

#define NT31_631_ROOP_DEST 				2		///< NT31/631 ループ終端
#define NT30_620_ROOP_DEST 				3		///< NT30/620 ループ終端


/// 2007.01.19 [NSV671]NT30/620とNT31/631ではアラーム履歴削除のビット位置が違う NTCompatibleTableControl[0][]は予約とする。
const static WORD NTCompatibleTableControl[3][16] = {
	{ 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0  },
	{ -1, -1, -1, -1, -1, -1, -1, 25, 10, 14, -1, 32, 13, 12, -1, -1 },
	{ -1, 32, -1, -1, -1, -1, -1, 25, 10, 14, -1, -1, 13, 12, -1, -1 }
};

/// 2006.02.20	[NSV670]NT互換開発 通知エリアのフラグ
const static WORD NTCompatibleTableNotice[] = {
	-1, -1, -1, -1, -1, -1, -1, 30, -1, -1, -1, -1, 2, 4, -1, 1
};


/// NT制御エリア ビット位置と$SBの番号対応テーブル	@todo このテーブルでなく、NTCompatibleTableControlを参照するようにしたい。
/// NT_CompatibleTable[0][6]は予約
const static NT_COMPATIBLE_TABLE NT_CompatibleTable[3][6] = {
	{	0,		0, 
		0,		0,
		0,		0,
		0,		0,
		0,		0,
		0,		0,
	},
	{	7,		25, 
		8,		10,
		9,		14,
		11,		32,
		12,		13,
		13,		12,
	},
	{	
		1,		32,
		7,		25, 
		8,		10,
		9,		14,
		12,		13,
		13,		12,
	}
};



#endif //__SBSW_DATA_GET_H__
