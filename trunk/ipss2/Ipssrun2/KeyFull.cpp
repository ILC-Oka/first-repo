// ============================================================================
// @(h) KeyFull.cpp
//	仮想キーボード
//	

#include "IPSSCommonInclude.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define IDC_KBUTTON1                    31100
#define WM_USER_KEY (WM_USER+100)		//	ƒ_ƒCƒAƒƒOŒo—RƒL[“ü—Íˆ—

//	ƒ_ƒCƒAƒƒOƒf[ƒ^\‘¢‘Ì
typedef struct _TKEYINFO{
	RECT *prectIn;
	HWND hParentWnd;			//	ƒNƒ‰ƒCƒAƒ“ƒgƒEƒBƒ“ƒhƒEƒnƒ“ƒhƒ‹
	WORD nPos;					//	ˆÊ’uŽw’èƒR[ƒh
}TKEYINFO, *PTKEYINFO;

static WORD wAlnumDef = 1;
static WORD wShiftDef = 0;
static WORD wCapsDef = 0;
static WORD wHiraDef = 0;
static WORD wKanaDef = 0;
static WORD wZenDef = 0;
static WORD wJapan = 1;

static _TCHAR cChars1[] = 
						{'1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
/*	CAPS Lock	*/		 '-', '^','\\', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U',
						 'I', 'O', 'P', '@', '[', 'A', 'S', 'D', 'F', 'G',
						 'H', 'J', 'K', 'L', ';', ':', ']', 'Z', 'X', 'C',
						 'V', 'B', 'N', 'M', ',', '.', '/','\0'};
static _TCHAR cChars2[] = 
						{'1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
/*	CAPS UnLock	*/		 '-', '^','\\', 'q', 'w', 'e', 'r', 't', 'y', 'u',
						 'i', 'o', 'p', '@', '[', 'a', 's', 'd', 'f', 'g',
						 'h', 'j', 'k', 'l', ';', ':', ']', 'z', 'x', 'c',
						 'v', 'b', 'n', 'm', ',', '.', '/','\0'};
static _TCHAR cChars3[] = 
						{'!', '"', '#', '$', '%', '&','\'', '(', ')','\0',
/*	CAPS Lock	*/		 '=', '~', '|', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U',
/*	Shift Lock	*/		 'I', 'O', 'P', '`', '{', 'A', 'S', 'D', 'F', 'G',
						 'H', 'J', 'K', 'L', '+', '*', '}', 'Z', 'X', 'C',
						 'V', 'B',  'N', 'M', '<', '>', '?', '_'};
static _TCHAR cChars4[] = 
						{'!', '"', '#', '$', '%', '&','\'', '(', ')','\0',
/*	CAPS UnLock	*/		 '=', '~', '|', 'q', 'w', 'e', 'r', 't', 'y', 'u',
/*	Shift Lock	*/		 'i', 'o', 'p', '`', '{', 'a', 's', 'd', 'f', 'g',
						 'h', 'j', 'k', 'l', '+', '*', '}', 'z', 'x', 'c',
						 'v', 'b', 'n', 'm', '<', '>', '?', '_'};
static _TCHAR cChars5[] = 
// -0x40??R???p?C????o?O?H
{_T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
_T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
/*	?J?^?J?i	*/		 _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
_T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
_T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
_T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
_T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
_T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
_T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
_T('?'-0x40), _T('?'-0x40), _T('?'-0x40)};
static _TCHAR cChars6[] =
						{'\0','\0', _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
						 _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40), _T('?'-0x40),
/*	?J?^?J?i	*/		'\0','\0','\0','\0', '\0',
						_T('?'-0x40),'\0','\0','\0','\0',
/*	Shift Lock	*/		'\0','\0','\0','\0', _T('?'-0x40),
						'\0','\0','\0','\0','\0',
						'\0','\0','\0','\0','\0',
						'\0', _T('?'-0x40), _T('?'-0x40), '\0','\0',
						'\0','\0', '\0','\0', _T('?'-0x40),
						_T('?'-0x40),_T('?'-0x40),'\0'};
static _TCHAR *ptcTemp = cChars1;

// todo 1. 後で考える 
/*
static _TCHAR cCharsZ1[] = {TEXT("１２３４５６７８９０－＾￥ＱＷＥＲＴＹＵＩＯＰ＠［ＡＳＤＦＧＨＪＫＬ；：］ＺＸＣＶＢＮＭ，．／\0")};
static _TCHAR cCharsZ2[] = {TEXT("１２３４５６７８９０－＾￥ｑｗｅｒｔｙｕｉｏｐ＠［ａｓｄｆｇｈｊｋｌ；：］ｚｘｃｖｂｎｍ，．／\0")};
static _TCHAR cCharsZ3[] = {TEXT("！”＃＄％＆’（）\0＝￣｜ＱＷＥＲＴＹＵＩＯＰ‘｛ＡＳＤＦＧＨＪＫＬ＋＊｝ＺＸＣＶＢＮＭ＜＞？＿")};
static _TCHAR cCharsZ4[] = {TEXT("！”＃＄％＆’（）\0＝￣｜ｑｗｅｒｔｙｕｉｏｐ‘｛ａｓｄｆｇｈｊｋｌ＋＊｝ｚｘｃｖｂｎｍ＜＞？＿")};
static _TCHAR cCharsZ5[] = {TEXT("ヌフアウエオヤユヨワホヘータテイスカンナニラセ゛゜チトシハキクマノリレケムツサソヒコミモネルメロ")};
static _TCHAR cCharsZ6[] = {TEXT("\0\0ァゥェォャュョヲ\0\0\0\0\0ィ\0\0\0\0\0\0\0\0「\0\0\0\0\0\0\0\0\0\0\0」ッ\0\0\0\0\0\0、。・\0")};
static _TCHAR cCharsZ7[] = {TEXT("ぬふあうえおやゆよわほへーたていすかんなにらせ゛゜ちとしはきくまのりれけむつさそひこみもねるめろ")};
static _TCHAR cCharsZ8[] = {TEXT("\0\0ぁぅぇぉゃゅょを\0\0\0\0\0ぃ\0\0\0\0\0\0\0\0「\0\0\0\0\0\0\0\0\0\0\0」っ\0\0\0\0\0\0、。・\0")};
static _TCHAR cCharsZSP[] = {TEXT("　")};
*/
// todo 1
static _TCHAR cCharsZ1[] = {0x20};
static _TCHAR cCharsZ2[] = {0x20};
static _TCHAR cCharsZ3[] = {0x20};
static _TCHAR cCharsZ4[] = {0x20};
static _TCHAR cCharsZ5[] = {0x20};
static _TCHAR cCharsZ6[] = {0x20};
static _TCHAR cCharsZ7[] = {0x20};
static _TCHAR cCharsZ8[] = {0x20};
static _TCHAR cCharsZSP[] = {0x20};

#if 0
static _TCHAR cCharsZ1[] = 
						{'１', '２', '３', '４', '５', 
						 '６', '７', '８', '９', '０',
/*	CAPS Lock	*/		 '－', '＾', '￥', 'Ｑ', 'Ｗ',
						 'Ｅ', 'Ｒ', 'Ｔ', 'Ｙ', 'Ｕ',
						 'Ｉ', 'Ｏ', 'Ｐ', '＠', '［', 
						 'Ａ', 'Ｓ', 'Ｄ', 'Ｆ', 'Ｇ',
						 'Ｈ', 'Ｊ', 'Ｋ', 'Ｌ', '；',
						 '：', '］', 'Ｚ', 'Ｘ', 'Ｃ',
						 'Ｖ', 'Ｂ', 'Ｎ', 'Ｍ', '，', 
						 '．', '／','\0'};
static _TCHAR cCharsZ2[] = 
						{'１', '２', '３', '４', '５', 
						 '６', '７', '８', '９', '０',
/*	CAPS UnLock	*/		 '－', '＾', '￥', 'ｑ', 'ｗ',
						 'ｅ', 'ｒ', 'ｔ', 'ｙ', 'ｕ',
						 'ｉ', 'ｏ', 'ｐ', '＠', '［', 
						 'ａ', 'ｓ', 'ｄ', 'ｆ', 'ｇ',
						 'ｈ', 'ｊ', 'ｋ', 'ｌ', '；',
						 '：', '］', 'ｚ', 'ｘ', 'ｃ',
						 'ｖ', 'ｂ', 'ｎ', 'ｍ', '，', 
						 '．', '／','\0'};
static _TCHAR cCharsZ3[] = 
						{'！', '”', '＃', '＄', '％', 
						 '＆', '’', '（', '）', '\0',
/*	CAPS Lock	*/		 '＝', '￣', '｜', 'Ｑ', 'Ｗ', 
						 'Ｅ', 'Ｒ', 'Ｔ', 'Ｙ', 'Ｕ',
/*	Shift Lock	*/		 'Ｉ', 'Ｏ', 'Ｐ', '‘', '｛',
						 'Ａ', 'Ｓ', 'Ｄ', 'Ｆ', 'Ｇ',
						 'Ｈ', 'Ｊ', 'Ｋ', 'Ｌ', '＋', 
						 '＊', '｝', 'Ｚ', 'Ｘ', 'Ｃ',
						 'Ｖ', 'Ｂ', 'Ｎ', 'Ｍ', '＜', 
						 '＞', '？', '＿'};
static _TCHAR cCharsZ4[] = 
						{'！', '”', '＃', '＄', '％', 
						 '＆', '’', '（', '）', '\0',
/*	CAPS UnLock	*/		 '＝', '￣', '｜', 'ｑ', 'ｗ', 
						 'ｅ', 'ｒ', 'ｔ', 'ｙ', 'ｕ',
/*	Shift Lock	*/		 'ｉ', 'ｏ', 'ｐ', '‘', '｛',
						 'ａ', 'ｓ', 'ｄ', 'ｆ', 'ｇ',
						 'ｈ', 'ｊ', 'ｋ', 'ｌ', '＋', 
						 '＊', '｝', 'ｚ', 'ｘ', 'ｃ',
						 'ｖ', 'ｂ', 'ｎ', 'ｍ', '＜', 
						 '＞', '？', '＿'};
static _TCHAR cCharsZ5[] = 
						{'ヌ', 'フ', 'ア', 'ウ', 'エ', 
						 'オ', 'ヤ', 'ユ', 'ヨ', 'ワ',
/*	カタカナ	*/		 'ホ', 'ヘ', 'ー', 'タ', 'テ',
						 'イ', 'ス', 'カ', 'ン', 'ナ',
						 'ニ', 'ラ', 'セ', '゛', '゜',
						 'チ', 'ト', 'シ', 'ハ', 'キ',
						 'ク', 'マ', 'ノ', 'リ', 'レ',
						 'ケ', 'ム', 'ツ', 'サ', 'ソ',
						 'ヒ', 'コ', 'ミ', 'モ', 'ネ',
						 'ル', 'メ', 'ロ'};
static _TCHAR cCharsZ6[] = 
						{'\0', '\0', 'ァ', 'ゥ', 'ェ',
						 'ォ', 'ャ', 'ュ', 'ョ', 'ヲ',
/*	カタカナ	*/		 '\0', '\0', '\0', '\0', '\0', 
						 'ィ', '\0', '\0', '\0', '\0',
/*	Shift Lock	*/		 '\0', '\0', '\0', '\0', '「',
						 '\0', '\0', '\0', '\0', '\0',
						 '\0', '\0', '\0', '\0', '\0',
						 '\0', '」', 'ッ', '\0', '\0',
						 '\0', '\0', '\0', '\0', '、',
						 '。', '・', '\0'};
static _TCHAR cCharsZ7[] = 
						{'ぬ', 'ふ', 'あ', 'う', 'え', 
						 'お', 'や', 'ゆ', 'よ', 'わ',
/*	カタカナ	*/		 'ほ', 'へ', 'ー', 'た', 'て',
						 'い', 'す', 'か', 'ん', 'な',
						 'に', 'ら', 'せ', '゛', '゜',
						 'ち', 'と', 'し', 'は', 'き',
						 'く', 'ま', 'の', 'り', 'れ',
						 'け', 'む', 'つ', 'さ', 'そ',
						 'ひ', 'こ', 'み', 'も', 'ね',
						 'る', 'め', 'ろ'};
static _TCHAR cCharsZ8[] = 
						{'\0', '\0', 'ぁ', 'ぅ', 'ぇ',
						 'ぉ', 'ゃ', 'ゅ', 'ょ', 'を',
/*	カタカナ	*/		 '\0', '\0', '\0', '\0', '\0', 
						 'ぃ', '\0', '\0', '\0', '\0',
/*	Shift Lock	*/		 '\0', '\0', '\0', '\0', '「',
						 '\0', '\0', '\0', '\0', '\0',
						 '\0', '\0', '\0', '\0', '\0',
						 '\0', '」', 'っ', '\0', '\0',
						 '\0', '\0', '\0', '\0', '、',
						 '。', '・', '\0'};
#endif

void DisableItem(HWND hwnd, WORD nID, WORD nMode);



/*
// MODULE   : QueryCheck
// ABSTRACT : Œ»Ý‚Ìƒ`ƒFƒbƒNó‘ÔŽæ“¾
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-28    •‰Æ_•¶
// UPDATE   : 99-10-12    ´…„ ( for OS-9 )
*/
static void FK_QueryCheck(HWND hwnd, WORD *pwAlnum, WORD *pwShift, WORD *pwCaps, 
							WORD *pwHira, WORD *pwKata, WORD *pwZen)
{
	/* ƒL[ƒ{[ƒhƒ‚[ƒh (‰p”EƒJƒ^ƒJƒiE‚Ð‚ç‚ª‚È) */
	if ( pwAlnum != NULL ){
		if ( wJapan == 0 ){
			/*	“ú–{Œêƒ‚[ƒhˆÈŠO‚Ì‚Æ‚«‚Í‚È‚¢‚Ì‚Å‹­§“I‚É‰p” */
			*pwAlnum = 1;
		}
		else{
			*pwAlnum = wAlnumDef;
		}
	}
	
	/* ƒL[ƒ{[ƒhƒ‚[ƒh (‚Ð‚ç‚ª‚È) */
	if ( pwHira != NULL ){
		*pwHira = wHiraDef;
	}
	
	/* ƒL[ƒ{[ƒhƒ‚[ƒh (ƒJƒ^ƒJƒi) */
	if ( pwKata != NULL ){
		*pwKata = wKanaDef;
	}
	
	/* ƒVƒtƒgó‘Ô */
	if ( pwShift != NULL ){
		*pwShift = wShiftDef;
	}
	
	/* CAPSó‘Ô */
	if ( pwCaps != NULL ){
		*pwCaps = wCapsDef;
	}
	
	/* ‘SŠpó‘Ô */
	if ( pwZen != NULL ){
		*pwZen = wZenDef;
	}
	if ( wHiraDef == 1 ){
		*pwZen = 1;
	}
}

/*
// MODULE   : ChangeKey
// ABSTRACT : ƒ`ƒFƒbƒN‚ª•ÏX‚³‚ê‚½‚Ì‚Å•\Ž¦ƒL[”Ô†‚ð•ÏX
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 99-10-12    ´…„ ( for OS-9 )
// UPDATE   : none
*/
void FK_ChangeKey(HWND hwnd)
{
	WORD wAlnum;
	WORD wShift;
	WORD wCaps;
	WORD wHira;
	WORD wKata;
	WORD wZen;
	
	//	Œ»Ý‚Ìƒ`ƒFƒbƒNó‘ÔŽæ“¾
	FK_QueryCheck(hwnd, &wAlnum, &wShift, &wCaps, &wHira, &wKata, &wZen);
	
	//	Œ»Ý‚Ìƒ`ƒFƒbƒNó‘Ô‚É]‚¢ƒL[‚ðƒZƒbƒg
	if ( wAlnum == 1 )
	{
		//	‰p”
		if ( wCaps == 1 )
		{
			//	CAPS‚ ‚è
			if ( wShift == 1 )
				ptcTemp = cChars3;
			else
				ptcTemp = cChars1;
		}
		else
		{
			//	CAPS‚È‚µ
			if ( wShift == 1 )
				ptcTemp = cChars4;
			else
				ptcTemp = cChars2;
		}
	}
	else
	{
		//	ƒJƒ^ƒJƒi or ‚Ð‚ç‚ª‚È
		if ( wShift == 1 )
			ptcTemp = cChars6;
		else
			ptcTemp = cChars5;
	}
}
	
/*
// MODULE   : GetKeyCaption
// ABSTRACT : ƒ`ƒFƒbƒN‚ª•ÏX‚³‚ê‚½‚Ì‚Å•\Ž¦ƒL[”Ô†‚ð•ÏX
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 99-10-12    ´…„ ( for OS-9 )
// UPDATE   : none
*/
BOOL FK_GetKeyCaption( TCHAR *szBuf, WORD wKeyID )
{
	szBuf[1] = '\0';
	szBuf[2] = '\0';
	szBuf[0] = ptcTemp[wKeyID - IDC_KBUTTON1];
	if ( szBuf[0] =='&' ){
		szBuf[1] = '&';
	}
	else if ( szBuf[0] == '\0' ){
		szBuf[0] = ' ';
		return( FALSE );
	}
	return( TRUE );
}

/*
// MODULE   : SetAndSendKey
// ABSTRACT : ƒL[ƒR[ƒh‚ÌƒZƒbƒg‚ÆeƒEƒBƒ“ƒhƒE‚Ö‚Ì’Ê’m
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-28    •‰Æ_•¶
// UPDATE   : 99-10-12    ´…„ ( for OS-9 )
*/
void FK_SetAndSendKey(HWND hwnd, WPARAM wParam, WORD wType)
{
	ULONG ulLparam = 0;
	HWND hParent;
	_TCHAR *ptcTemp;
	WORD wAlnum;
	WORD wShift;
	WORD wCaps;
	WORD wHira;
	WORD wKata;
	WORD wZen;
	
	hParent = GetParent(hwnd);
	
	if ( wType == 1 ){
		//	‰¼‘zƒL[
		ulLparam = 1;
	}
	else{
		/* Žg—pƒL[Ží•ÊŽæ“¾ */
		FK_ChangeKey(hwnd);
		
		//	ƒXƒy[ƒXƒL[‚Ì‚Ý•À‚ñ‚Å‚¢‚È‚¢
		if ( wParam < (WORD)IDC_KBUTTON1 ){
			if ( wZen == 1 )
				wParam = cCharsZSP[0];			//	‘SŠpƒXƒy[ƒX
			else
				wParam = ' ';
		}
		else{
			wParam = ptcTemp[wParam-IDC_KBUTTON1];
		}
	}

	/* main‚ÉƒL[“ü—Í‚ð‘—‚é */
	if( wType == 1 )
		PostMessage(hParent, WM_USER_KEY, wParam, (LPARAM)ulLparam);
	else
		SendMessage(hParent, WM_USER_KEY, wParam, (LPARAM)ulLparam);
}
