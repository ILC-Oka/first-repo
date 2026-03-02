/* ========================================================================= */
/*
// 	@(h) NS_StartMain.c
//	Launcher for NS Series
//	Auther : S.Nakata (2005.09.28)
*/

/* Include File */
//#include <const.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "../commonLib/Include/maui_dummy.h"
#include "./PROCESS.h"
//#include <events.h>
#include <signal.h>
#include <sys/types.h>
#include <memory.h>
#include <os9_modes.h>

#include "ns_launch.h"

/* 起動関数定義 */
static START_FUNC_LIST st_f[] = {
	NULL,				/* 0:予約 */
	NS_StartRun,		/* 1:RUN */
	NS_StartPlcMon,		/* 2:外部ﾗﾀﾞｰﾓﾆﾀ(日本語) */
	NS_StartPlcMon,		/* 3:外部ﾗﾀﾞｰﾓﾆﾀ(英語) */
	NS_StartProcon,		/* 4:外部CSﾌﾟﾛｺﾝ(日本語) 	[NSV660]*/
	NS_StartProcon,		/* 5:外部CSﾌﾟﾛｺﾝ(英語) 		[NSV660]*/
	NS_StartProcon,		/* 6:外部Cﾌﾟﾛｺﾝ(日本語) 	[NSV660]*/
	NS_StartProcon,		/* 7:外部Cﾌﾟﾛｺﾝ(英語) 		[NSV660]*/
	NS_StartPlcMon,		/* 8:内蔵ﾗﾀﾞｰﾓﾆﾀ(日本語) 	[NSV660]*/
	NS_StartPlcMon,		/* 9:内蔵ﾗﾀﾞｰﾓﾆﾀ(英語) 		[NSV660]*/
	NS_StartProcon,		/*10:内蔵CSﾌﾟﾛｺﾝ(日本語)	[NSV660]*/
	NS_StartProcon,		/*11:内蔵CSﾌﾟﾛｺﾝ(英語) 		[NSV660]*/
	NS_StartProcon,		/*12:内蔵Cﾌﾟﾛｺﾝ(日本語) 	[NSV660]*/
	NS_StartProcon,		/*13:内蔵Cﾌﾟﾛｺﾝ(英語) 		[NSV660]*/
	NS_StartDataTrace,	/*14:ﾃﾞｰﾀﾄﾚｰｽ 				[NSV800] 2008/02/21 追加*/
	NS_StartDevMon,		/*15:ﾃﾞﾊﾞｲｽﾓﾆﾀ 				[NSV810] 2008/07/18 追加*/
	NS_StartDevMon,		/*16:ｽｲｯﾁﾎﾞｯｸｽ 				[NSV810] 2008/07/18 追加*/
	NS_StartSysTool,	/*17:ｷｬﾘﾌﾞﾚｰｼｮﾝ設定			[NSV810] 2008/08/19 追加*/
	NS_StartNexTS,		/*18:NEXﾄﾗﾌﾞﾙｼｭｰﾀ			[NSV850] 2010/09/24 追加*/
	NULL,				/*18:予約 */
};

/* 終了関数定義 */
static END_FUNC_LIST ed_f[] = {
	NULL,				/* 0:予約 */
	NS_EndRun,			/* 1:RUN */
	NS_EndPlcMon,		/* 2:外部ﾗﾀﾞｰﾓﾆﾀ(日本語) */
	NS_EndPlcMon,		/* 3:外部ﾗﾀﾞｰﾓﾆﾀ(英語) */
	NS_EndProcon,		/* 4:外部CSﾌﾟﾛｺﾝ(日本語) 	[NSV660]*/
	NS_EndProcon,		/* 5:外部CSﾌﾟﾛｺﾝ(英語) 		[NSV660]*/
	NS_EndProcon,		/* 6:外部Cﾌﾟﾛｺﾝ(日本語) 	[NSV660]*/
	NS_EndProcon,		/* 7:外部Cﾌﾟﾛｺﾝ(英語) 		[NSV660]*/
	NS_EndPlcMon,		/* 8:内蔵ﾗﾀﾞｰﾓﾆﾀ(日本語) 	[NSV660]*/
	NS_EndPlcMon,		/* 9:内蔵ﾗﾀﾞｰﾓﾆﾀ(英語) 		[NSV660]*/
	NS_EndProcon,		/*10:内蔵CSﾌﾟﾛｺﾝ(日本語)	[NSV660]*/
	NS_EndProcon,		/*11:内蔵CSﾌﾟﾛｺﾝ(英語) 		[NSV660]*/
	NS_EndProcon,		/*12:内蔵Cﾌﾟﾛｺﾝ(日本語) 	[NSV660]*/
	NS_EndProcon,		/*13:内蔵Cﾌﾟﾛｺﾝ(英語) 		[NSV660]*/
	NS_EndDataTrace,	/*14:ﾃﾞｰﾀﾄﾚｰｽ 				[NSV800] 2008/02/21 追加*/
	NS_EndDevMon,		/*15:ﾃﾞﾊﾞｲｽﾓﾆﾀ 				[NSV810] 2008/07/18 追加*/
	NS_EndDevMon,		/*16:ｽｲｯﾁﾎﾞｯｸｽ 				[NSV810] 2008/07/18 追加*/
	NS_EndSysTool,		/*17:ｷｬﾘﾌﾞﾚｰｼｮﾝ設定			[NSV810] 2008/08/19 追加*/
	NS_EndNexTS,		/*18:NEXﾄﾗﾌﾞﾙｼｭｰﾀ			[NSV850] 2010/09/24 追加*/
	NULL,				/*18:予約 */
};
/* ========================================================================= */
/**
* NSモジュール起動メイン処理 \n
* NS本体ラン関連モジュール(TrendProc,Run/Run_ns5)を起動する
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int nCode 				:起動番号(101:RUN,102:ﾗﾀﾞｰﾓﾆﾀ,103:ﾌﾟﾛｺﾝ)
*
* @return	  0   : 正常終了\n
* @return	!=0   : 起動失敗(各起動関数からの戻り)
* @note	2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ、ﾌﾟﾛｺﾝ起動を内蔵とCFそれぞれ対応
*
*/
int NS_StartMain( PLAUNCH_HANDLE pHandle,int nCode )
{
	int nParam=0;

	if( (nCode<EVENT_ID_SYS_RUN) ||
			(nCode>=EVENT_ID_MAX) ){
		return -1;
	}

	/* ﾗﾀﾞｰﾓﾆﾀ英語版起動のときは、ﾊﾟﾗﾒｰﾀ(言語)を英語をｾｯﾄ */
	switch(nCode){
	case EVENT_ID_CF_PLCMON_ENG :			/* CFﾗﾀﾞｰﾓﾆﾀ起動要求(英語) */
	case EVENT_ID_CF_PROCON_CS_ENG :		/* CFﾌﾟﾛｺﾝCS起動要求(英語) */
	case EVENT_ID_CF_PROCON_C_ENG :			/* CFﾌﾟﾛｺﾝC起動要求(英語) */
	case EVENT_ID_SYS_PLCMON_ENG :			/* 内蔵ﾗﾀﾞｰﾓﾆﾀ起動要求(英語) */
	case EVENT_ID_SYS_PROCON_CS_ENG :		/* 内蔵ﾌﾟﾛｺﾝCS起動要求(英語) */
	case EVENT_ID_SYS_PROCON_C_ENG :		/* 内蔵ﾌﾟﾛｺﾝC起動要求(英語) */
		nParam=LANG_ENGLISH;
		break;
	default:
		nParam=LANG_JAPAN;
		break;
	}
	return st_f[(nCode-FUNC_ID_OFFSET)].func(pHandle,nParam,(nCode-FUNC_ID_OFFSET));
}

/* ========================================================================= */
/**
* NSモジュール終了処理メイン処理 \n
* NS本体ラン関連モジュール(TrendProc,Run/Run_ns5)の終了後の後処理を行う。
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int nCode 				:起動番号(101:RUN,102:ﾗﾀﾞｰﾓﾆﾀ)
*
* @return	  NONE
* @note	2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ、ﾌﾟﾛｺﾝ起動を内蔵とCFそれぞれ対応
*
*/
void NS_EndMain(  PLAUNCH_HANDLE pHandle,int nCode )
{
	int nParam=0;
	if( (nCode<EVENT_ID_SYS_RUN) ||
			(nCode>=EVENT_ID_MAX) ){
		return ;
	}

	/* ﾗﾀﾞｰﾓﾆﾀ英語版起動のときは、ﾊﾟﾗﾒｰﾀ(言語)を英語をｾｯﾄ */
	switch(nCode){
	case EVENT_ID_CF_PLCMON_ENG :			/* CFﾗﾀﾞｰﾓﾆﾀ起動要求(英語) */
	case EVENT_ID_CF_PROCON_CS_ENG :		/* CFﾌﾟﾛｺﾝCS起動要求(英語) */
	case EVENT_ID_CF_PROCON_C_ENG :			/* CFﾌﾟﾛｺﾝC起動要求(英語) */
	case EVENT_ID_SYS_PLCMON_ENG :			/* 内蔵ﾗﾀﾞｰﾓﾆﾀ起動要求(英語) */
	case EVENT_ID_SYS_PROCON_CS_ENG :		/* 内蔵ﾌﾟﾛｺﾝCS起動要求(英語) */
	case EVENT_ID_SYS_PROCON_C_ENG :		/* 内蔵ﾌﾟﾛｺﾝC起動要求(英語) */
		nParam=LANG_ENGLISH;
		break;
	default:
		nParam=LANG_JAPAN;
		break;
	}
	ed_f[(nCode-FUNC_ID_OFFSET)].func(pHandle,nParam,(nCode-FUNC_ID_OFFSET));
}
