#include "genifa.h"
#include "gevent.h"
#include "gprivate.h"

#ifdef GMULTITASK

void *GMMemoryAlloc(unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize)
{
	return GMMTMemoryAlloc( GTGetCurrentTaskID() , ucType, ucPlane, ulMemorySpaceSize);
}

short	GMMemoryFree(unsigned char ucType, unsigned char ucPlane, void *pvMemory)
{
	return GMMTMemoryFree( GTGetCurrentTaskID() , ucType, ucPlane, pvMemory);
}

/*---------------------------------------------------------------------------
	GMSetMemorySpace_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	メモリ領域登録処理
 *
 *	<parameter>	:	(i)short nLogicalTaskID;	:タスク識別子(0～)
 *					(i)unsigned char ucMemorySpaceCount;
 *												:登録するメモリ領域情報の数
 *					(i)GMemorySpaceInformation *paMemorySpace;
 *												:メモリ領域情報配列へのポインタ
 *
 *	<return>	:	0		:登録失敗
 *					1以上	:登録に成功したメモリ領域情報の数
 *
 *	<description>
 *				:	ucMemorySpaceCountで指定した個数のGMemorySpaceInformationを
 *					GENIFA2に設定する。PaMemorySpaceにはucMemorySpaceCountで指定
 *					した数分のGMemorySpaceInformationを配列にして渡す。内部処理
 *					としてはGPISetMemorySpaceを呼び出す。
 *
 *	<history>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'07.05.12	曽田	関数名変更
 *					'06.09.15	原		新規
 */
short GMMTSetMemorySpace(short nLogicalTaskID, unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace)
{
	return GPIMTSetMemorySpace(nLogicalTaskID, ucMemorySpaceCount, paMemorySpace );
}

/*---------------------------------------------------------------------------
	GMDeleteMemorySpace_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	メモリ領域削除処理
 *
 *	<parameter>	:	(i)short nLogicalTaskID;	:タスク識別子(0～)
 *					(i)unsigned char ucType;	:削除するメモリ領域種類
 *					(i)unsigned char ucPlane;	:削除するメモリプレーン番号
 *
 *	<return>	:	0:削除失敗
 *					1:削除成功
 *
 *	<description>
 *				:	ucTypeとucPlaneで指定される登録されたメモリ領域を削除する。
 *					内部処理としてはGPIDeleteMemorySpaceを呼び出す。
 *
 *	<history>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'07.05.12	曽田	関数名変更
 *					'06.09.15	原		新規
 */
short GMMTDeleteMemorySpace(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane)
{
	return GPIMTDeleteMemorySpace( nLogicalTaskID, ucType, ucPlane);
}

/*---------------------------------------------------------------------------
	GMMemoryAlloc_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:		メモリ取得処理
 *
 *	<parameter>	:	(i)unsigned char ucType;	:メモリを取得するメモリ領域種類
 *						　	GMEM_SPACE_GDRAW(1)			:Gdrawで使用するメモリ領域
 *　						GMEM_SPACE_GPI(4)			:GPIで使用するメモリ領域
 *　						GMEM_SPACE_GWIN(5)			:GWinで使用するメモリ領域
 *　						GMEM_SPACE_GWIN_PANEL(6)	:GWinのベースで使用するメモリ領域
 *　						GMEM_SPACE_GWIN_WINDOW(7)	:GWinのウィンドウで使用するメモリ領域
 *　						GMEM_SPACE_USER(8)			:ユーザが使用するメモリ領域
 *					(i)unsigned char ucPlane;	:メモリを取得するメモリ領域プレーン番号
 *					(i)unsigned long ulMemorySpaceSize;
 *												:取得するメモリのサイズ
 *
 *	<return>	:	NULL	:メモリ確保失敗
 *					NULL以外:取得したメモリの先頭アドレス
 *
 *	<description>
 *				:	指定したメモリ領域から指定サイズ分メモリを取得する。取得に
 *					失敗した場合にはNULLを戻り値として返す。内部処理としては
 *					GPIMemoryAllocを呼び出す。
 *
 *	<history>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'07.05.12	曽田	関数名変更
 *					'06.09.15	原		新規
 */
void	*GMMTMemoryAlloc(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize)
{
	void *	pResult = NULL;		/*  戻り値 */

	if(gftFunctionTable.fpGPIMTMemoryAlloc != NULL) {
		pResult = gftFunctionTable.fpGPIMTMemoryAlloc(nLogicalTaskID, ucType, ucPlane, ulMemorySpaceSize);
	}
#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
#endif/*CHECK_GPI_FUNCTION*/

	return pResult;
}

/*---------------------------------------------------------------------------
	GMMemoryAlloc_MS
  ---------------------------------------------------------------------------*/
/*
 *	<summary>	:	メモリ解放処理
 *
 *	<parameter>	:	(i)unsigned char ucType;	:メモリを解放するメモリ領域種類
 *						　	GMEM_SPACE_GDRAW(1)			:Gdrawで使用するメモリ領域
 *　						GMEM_SPACE_GPI(4)			:GPIで使用するメモリ領域
 *　						GMEM_SPACE_GWIN(5)			:GWinで使用するメモリ領域
 *　						GMEM_SPACE_GWIN_PANEL(6)	:GWinのベースで使用するメモリ領域
 *　						GMEM_SPACE_GWIN_WINDOW(7)	:GWinのウィンドウで使用するメモリ領域
 *　						GMEM_SPACE_USER(8)			:ユーザが使用するメモリ領域
 *					(i)unsigned char ucPlane;	:メモリを解放するメモリ領域プレーン番号
 *					(i)void *pvMemory;			:解放するメモリ
 *
 *	<return>	:	NULL	:メモリ確保失敗
 *					NULL以外:取得したメモリの先頭アドレス
 *
 *	<description>
 *				:	指定したメモリ領域から指定サイズ分メモリを取得する。取得に
 *					失敗した場合にはNULLを戻り値として返す。内部処理としては
 *					GPIMemoryAllocを呼び出す。
 *
 *	<history>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'07.05.12	曽田	関数名変更
 *					'06.09.15	原		新規
 */
short	GMMTMemoryFree(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane, void* pvMemory)
{
	short	sResult = FALSE;		/*  戻り値 */

	if(gftFunctionTable.fpGPIMTMemoryFree != NULL) {
		sResult = gftFunctionTable.fpGPIMTMemoryFree(nLogicalTaskID, ucType, ucPlane, pvMemory);
	}
#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
#endif/*CHECK_GPI_FUNCTION*/

	return sResult;
}

#endif /* GMULTITASK */

