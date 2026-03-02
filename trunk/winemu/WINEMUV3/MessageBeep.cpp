// @(h) MessageBeep.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// MessageBeep 
//	The function plays a waveform sound. The waveform sound for each sound 
//	type is identified by an entry in the [sounds] section of the registry. 
//===========================================================================

// 2000.10.31	T.Shimizu エラーメッセージでブザー鳴動中なら処理無しで戻る
// 2001.05.14	T.Shimizu ブザー鳴動API変更
//===========================================================================

#include "runv3commoninclude.h"
#include "t_buzzer.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール

//---------------------------------------------------------------------------
//Parameters
//	uType		sound type 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. To get extended error 
//	information, call GetLastError. 
//---------------------------------------------------------------------------
BOOL	MessageBeep(UINT uType)
{
	/* エラー発生でブザー鳴動中なら処理無しで戻る 2000.10.31 */
	if ( wincmn->getnNowErrorBeep() == 1 ){
		return( TRUE );
	}

	/* 00/05/22 add (S) ブザーON,ERRONもしくはタッチONのとき鳴る */
	//if ( wincmn->getnBuzzer() || (wincmn->getfTouchSound() && wincmn->getwParam() == 1) ) {
	if ( wincmn->getnBuzzer() || wincmn->getfTouchSound() ) {
		buz_TOUCH();
		// todo 1. この処理は意味がないので削除
		//wincmn->getwParam()==0;/* XXX *//* ??? */ //wincmn->wParam==0;
	}
	return( TRUE );
}

