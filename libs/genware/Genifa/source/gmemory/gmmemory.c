#include "genifa.h"
#include "gprivate.h"

#ifndef GMULTITASK

/*
 *	summary:		メモリ領域登録処理
 *
 *	parameter:		(i)unsigned char ucMemorySpaceCount;		: 登録するメモリ領域情報の数
 *					(i)GMemorySpaceInformation *paMemorySpace;	:メモリ領域情報配列へのポインタ
 *
 *	return:			0:		登録失敗
 *					1以上:	登録に成功したメモリ領域情報の数
 *
 *	description:	ucMemorySpaceCountで指定した個数のGMemorySpaceInformationを
 *					GENIFA2に設定する。PaMemorySpaceにはucMemorySpaceCountで指定
 *					した数分のGMemorySpaceInformationを配列にして渡す。内部処理
 *					としてはGPISetMemorySpaceを呼び出す。
 */
short GMSetMemorySpace(unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace)
{
	return GPISetMemorySpace( ucMemorySpaceCount, paMemorySpace );
}

/*
 *	summary:		メモリ領域削除処理
 *
 *	parameter:		(i)unsigned char ucType;	: 削除するメモリ領域種類
 *					(i) unsigned char ucPlane;	: 削除するメモリプレーン番号
 *
 *	return:			0:削除失敗
 *					1:削除成功
 *
 *	description:	ucTypeとucPlaneで指定される登録されたメモリ領域を削除する。
 *					内部処理としてはGPIDeleteMemorySpaceを呼び出す。
 */
short GMDeleteMemorySpace(unsigned char ucType, unsigned char ucPlane)
{
	return GPIDeleteMemorySpace( ucType, ucPlane );
}

/*---------------------------------------------------------------------------
	GMMemoryAlloc
  ---------------------------------------------------------------------------*/
/*
 *	summary:		メモリ取得処理
 *
 *	parameter:	(i)unsigned char ucType;	:メモリを取得するメモリ領域種類
 *					　	GMEM_SPACE_GDRAW(1)			:Gdrawで使用するメモリ領域
 *　						GMEM_SPACE_GPI(4)			:GPIで使用するメモリ領域
 *　						GMEM_SPACE_GWIN(5)			:GWinで使用するメモリ領域
 *　						GMEM_SPACE_GWIN_PANEL(6)	:GWinのベースで使用するメモリ領域
 *　						GMEM_SPACE_GWIN_WINDOW(7)	:GWinのウィンドウで使用するメモリ領域
 *　						GMEM_SPACE_USER(8)			:ユーザが使用するメモリ領域
 *					(i)unsigned char ucPlane;	:メモリを取得するメモリ領域プレーン番号
 *				(i)unsigned long ulMemorySpaceSize;	:取得するメモリのサイズ
 *	return:	NULL:メモリ確保失敗
 *					NULL以外:取得したメモリの先頭アドレス
 *	description:	指定したメモリ領域から指定サイズ分メモリを取得する。取得に失敗した場合にはNULLを戻り値として返す。内部処理としてはGPIMemoryAllocを呼び出す。
 */
void *GMMemoryAlloc(unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize)
{
	return GPIMemoryAlloc( ucType, ucPlane, ulMemorySpaceSize );
}

/*
 *	summary:		メモリ解放処理
 *
 *	parameter:		(i)unsigned char ucType;	:メモリを解放するメモリ領域種類
 *					　	GMEM_SPACE_GDRAW(1)			:Gdrawで使用するメモリ領域
 *　						GMEM_SPACE_GPI(4)			:GPIで使用するメモリ領域
 *　						GMEM_SPACE_GWIN(5)			:GWinで使用するメモリ領域
 *　						GMEM_SPACE_GWIN_PANEL(6)	:GWinのベースで使用するメモリ領域
 *　						GMEM_SPACE_GWIN_WINDOW(7)	:GWinのウィンドウで使用するメモリ領域
 *　						GMEM_SPACE_USER(8):ユーザが使用するメモリ領域
 *					(i)unsigned char ucPlane;	:メモリを解放するメモリ領域プレーン番号
 *					(i)void *pvMemory;			:解放するメモリ
 *	return:			NULL:メモリ確保失敗
 *					NULL以外:取得したメモリの先頭アドレス
 *	description:	指定したメモリ領域から指定サイズ分メモリを取得する。取得に失敗した場合にはNULLを戻り値として返す。内部処理としてはGPIMemoryAllocを呼び出す。
 */
short	GMMemoryFree(unsigned char ucType, unsigned char ucPlane, void *pvMemory)
{
	return GPIMemoryFree ( ucType, ucPlane, pvMemory);
}

#endif /* GMULTITASK */

