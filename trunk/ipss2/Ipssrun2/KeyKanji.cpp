// ============================================================================
// @(h) KeyKanji.cpp
//	
//	仮想キーボードDLL
//	

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define IDC_KKBUTTON01                  31100
#define WM_USER_KEY (WM_USER+100)		//	ダイアログ経由キー入力処理

static WORD nKan[][12] =    { { 0x3021, 0x3049, 					/*	亜	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x304a, 0x307e,						/*	以	*/
	   						  0x3121, 0x3125,						/*	院	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x3126, 0x3140,						/*	宇	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x3141, 0x3176,						/*	荏	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x3177, 0x317e,						/*	於	*/
	   						  0x3221, 0x323b,						/*	押	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x323c, 0x327e,						/*	下	*/
	   						  0x3321, 0x337e,						/*	魁	*/
	   						  0x3421, 0x346a,						/*	粥	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x346b, 0x347e,						/*	企	*/
	   						  0x3521, 0x357e,						/*	機	*/
	   						  0x3621, 0x3664,						/*	供	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x3665, 0x367e,						/*	九	*/
	   						  0x3721, 0x3734,						/*	掘	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x3736, 0x377e,						/*	卦	*/
	   						  0x3821, 0x3842,						/*	検	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x3843, 0x387e,						/*	乎	*/
	   						  0x3921, 0x397e,						/*	后	*/
	   						  0x3a21, 0x3a32,						/*	此	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x3a33, 0x3a7e,						/*	些	*/
	   						  0x3b21, 0x3b44,						/*	察	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x3b45, 0x3b7e,						/*	仕	*/
	   						  0x3c21, 0x3c7e,						/*	次	*/
	   						  0x3d21, 0x3d7e,						/*	宗	*/
	   						  0x3e21, 0x3e7e,						/*	勝	*/
	   						  0x3f21, 0x3f59,						/*	拭	*/
	   							   0,      0},
	                        { 0x3f5a, 0x3f7e,						/*	笥	*/
	   						  0x4021, 0x4023,						/*	澄	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4024, 0x407e,						/*	世	*/
	   						  0x4121, 0x4138,						/*	繊	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4139, 0x417e,						/*	噌	*/
	   						  0x4221, 0x423d,						/*	臓	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x423e, 0x427e,						/*	他	*/
	   						  0x4321, 0x434c,						/*	叩	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x434e, 0x437e,						/*	値	*/
	   						  0x4421, 0x4444,						/*	帖	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4445, 0x4461,						/*	津	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4462, 0x447e,						/*	亭	*/
	   						  0x4521, 0x4545,						/*	邸	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4546, 0x457e,						/*	兎	*/
	   						  0x4621, 0x465f,						/*	董	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4660, 0x4672,						/*	奈	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4673, 0x467e,						/*	二	*/
	   						  0x4721, 0x4727,						/*	如	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4728, 0x4728,						/*	濡	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4729, 0x4734,						/*	禰	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4735, 0x4742,						/*	乃	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4743, 0x477e,						/*	巴	*/
	   						  0x4821, 0x485a,						/*	函	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x485b, 0x487e,						/*	匪	*/
	   						  0x4921, 0x4953,						/*	鼻	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4954, 0x497e,						/*	不	*/
	   						  0x4a21, 0x4a39,						/*	福	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4a3a, 0x4a5c,						/*	丙	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4a5d, 0x4a7e,						/*	保	*/
	   						  0x4b21, 0x4b5f,						/*	法	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4b60, 0x4b7e,						/*	摩	*/
	   						  0x4c21, 0x4c22,						/*	漫	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4c23, 0x4c32,						/*	味	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4c33, 0x4c3c,						/*	務	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4c3d, 0x4c4d,						/*	冥	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4c4e, 0x4c68,						/*	模	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4c69, 0x4c7a,						/*	也	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        {      0,      0,						/*		*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4c7b, 0x4c7e,						/*	愉	*/
	   						  0x4d21, 0x4d3c,						/*	諭	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        {      0,      0,						/*		*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4d3d, 0x4d64,						/*	予	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4d65, 0x4d77,						/*	羅	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4d78, 0x4d7e,						/*	利	*/
	   						  0x4e21, 0x4e5b,						/*	痢	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4e5c, 0x4e60,						/*	瑠	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4e61, 0x4e7e,						/*	令	*/
	   						  0x4f21, 0x4f23,						/*	蓮	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4f24, 0x4f40,						/*	呂	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x4f41, 0x4f53,						/*	倭	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        {      0,      0,						/*		*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        {      0,      0,						/*		*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0},
	                        { 0x2122, 0x217e,						/*	＿	*/
	   						  0x2221, 0x227e,						/*	◆	*/
	   							   0,      0,
	   							   0,      0,
	   							   0,      0,
	   							   0,      0}
								   };

static WORD nKana[] =   {0x00b1, 0x00b2, 0x00b3, 0x00b4, 0x00b5, 
						 0x00b6, 0x00b7, 0x00b8, 0x00b9, 0x00ba, 
						 0x00bb, 0x00bc, 0x00bd, 0x00be, 0x00bf, 
						 0x00c0, 0x00c1, 0x00c2, 0x00c3, 0x00c4, 
						 0x00c5, 0x00c6, 0x00c7, 0x00c8, 0x00c9, 
						 0x00ca, 0x00cb, 0x00cc, 0x00cd, 0x00ce, 
						 0x00cf, 0x00d0, 0x00d1, 0x00d2, 0x00d3, 
						 0x00d4, 0x0000, 0x00d5, 0x0000, 0x00d6, 
						 0x00d7, 0x00d8, 0x00d9, 0x00da, 0x00db,
						 0x00dc, 0x0000, 0x0000, 0x352d, 0x4134};

int iKanjiMode = -1;						//	-1:カタカナ表示
int iPoint[50] = {0};						//	前回の表示頁
int iPage;									//	今の表示ページ
int iCount;									//	漢字表示個数

/* =========================================================================
// MODULE   : _swab
// ABSTRACT : バイトスワップ
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 99-10-13    清水剛
// UPDATE   : none
*/
static void _swab( char *pFrom, char *pTo, short nCnt )
{
	short	nSwap;
	short 	i;

	nSwap = nCnt / 2;
	for( i=0 ; i<nSwap ; i++ ){
		pTo[i*2+1] = pFrom[i*2];
		pTo[i*2]   = pFrom[i*2+1];
	}
}

/* =========================================================================
// MODULE   : jistojms
// ABSTRACT : JISからシフトJISへ変換
// FUNCTION : none
// NOTE     : 
// RETURN   : シフトJIS
// CREATE   : 98-09-28    普家浩文
// UPDATE   : none
*/
static WORD jistojms(WORD c)
{
		unsigned short h, l;

        h = (c >> 8) & 0xff;
        l = c & 0xff;
        if (h < 0x21 || h > 0x7e || l < 0x21 || l > 0x7e)
                return 0;
        if (h & 0x01)    /* first byte is odd */
                if (l <= 0x5f)
                        l += 0x1f;
                else
                        l += 0x20;
        else
                l += 0x7e;
        h = ((h - 0x21) >> 1) + 0x81;
        if (h > 0x9f)
                h += 0x40;
        return (h << 8) | l;
}

/* =========================================================================
// MODULE   : Init
// ABSTRACT : 外部変数の初期化
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 99-10-12    清水剛 ( for OS-9 )
// UPDATE   : none
*/
void KK_Init()
{
	short	i;

	iKanjiMode = -1;
	iPage      = 0;
	iCount     = 0;
	for( i=0 ; i<50 ; i++ ) iPoint[i] = 0;
}

/* =========================================================================
// MODULE   : SetAndSendKey3
// ABSTRACT : キーコードのセットと親ウィンドウへの通知
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-28    普家浩文
// UPDATE   : none
*/
void KK_SetAndSendKey(HWND hwnd, WPARAM wParam, WORD wType)
{
	ULONG ulLparam = 0;
	HWND hParent;
	
	hParent = GetParent(hwnd);
	if ( wType == 1 ){
		//	仮想キー
		ulLparam = 1;
	}
	
	if( wType == 1 )
		PostMessage(hParent, WM_USER_KEY, wParam, (LPARAM)ulLparam);
	else
		SendMessage(hParent, WM_USER_KEY, wParam, (LPARAM)ulLparam);
}


/* =========================================================================
// MODULE   : GetKeyCaption
// ABSTRACT : 表示キー文字を取得
// FUNCTION : 
// NOTE     : 
// RETURN   : TRUE  = 文字取得
//			  FALSE = 文字無し
// CREATE   : 99-10-12    清水剛 ( for OS-9 )
// UPDATE   : none
*/
BOOL KK_GetKeyCaption( TCHAR *szBuf, WORD wKeyID )
{
	BYTE	c[3];
	_TCHAR 	cu[10];
	WORD 	nRet, j;
	int 	iStart;
	int 	iCount1, iCount2;
	short	nNo = wKeyID-IDC_KKBUTTON01;

	memset(c, 0, sizeof(c));
	
	if ( iKanjiMode == -1 ){
		//	カタカナインデックスモード
		if ( nKana[nNo] < 0x100 ){
			c[0] = (BYTE)nKana[nNo];
			c[1] = '\0';
			//	unicode へ変換
			memcpy( szBuf, c, 2 );
		}
		else{
			nRet = jistojms(nKana[nNo]);
			_swab((char *)&nRet, (char *)c, 2);
			//	unicode へ変換
			memcpy( szBuf, (TCHAR *)nRet, 2 );
		}
	}
	else{
		//	各漢字表示モード
		if ( iKanjiMode == 49 ){
			//	全漢字表示モード
			iStart = iPage * 50;
			for ( iCount1 = 0 ; iCount1 < 50 ; iCount1++ ){
				iCount2 = iCount1 + iStart;
				if ( iCount2 >= iCount )
					break;
				j = (iCount2 / 96);
				j = (j+0x21) * 0x100 + (iCount2 - j * 96) + 0x20;
				nRet = jistojms(j);
				_swab((char *)&nRet, (char *)c, 2);
				
				//	unicode へ変換
				memcpy( szBuf, (TCHAR *)nRet, 2 );
			}
		}
		else{
			/*	指定表示モード		*/
			iStart = iPage * 50;
			if ( nNo <= nKan[iKanjiMode][iPage*2+1] - nKan[iKanjiMode][iPage*2] ){
				j = nKan[iKanjiMode][iPage*2] + nNo;
				nRet = jistojms(j);
				_swab((char *)&nRet, (char *)c, 2);
					
				//	unicode へ変換
				memcpy( szBuf, (TCHAR *)nRet, 2 );
			}
			else{
				memset( szBuf, '\0', 2 );
			}
		}
	}

	if ( szBuf[0] == '\0' ){
		szBuf[0] = ' ';
		return( FALSE );
	}
	return( TRUE );
}

/* =========================================================================
// MODULE   : ChangeDisp
// ABSTRACT : 漢字キーボード表示更新
// FUNCTION : none
// NOTE     : 
// RETURN   : TRUE  = 表示更新有り
//			  FALSE = 表示更新無し
// CREATE   : 98-09-29    普家浩文
// UPDATE   : 99-10-12    清水剛 ( for OS-9 )
*/
BOOL KK_ChangeDisp(HWND hwnd, int iMode)
{
	int		iCheck;
	int 	i,j;
	BOOL	bret = FALSE;
	
	switch(iMode){
		case 0:	/*	最初		*/
			if ( iKanjiMode == 49 ){
				//	全漢字表示個数
				iCount = ( 0x75 - 0x21 ) * 96;
			}
			else{
				//	指定の漢字表示個数
				for ( iCount = 0, i = 0 ; i < 5 ; i++ ){
					if ( nKan[iKanjiMode][i*2] == 0 )
						break;
					for ( j = nKan[iKanjiMode][i*2] ;
							j <= nKan[iKanjiMode][i*2+1] ; j++ )
						iCount++;
				}
			}
			iPage = iPoint[iKanjiMode];
			bret = TRUE;
			break;
		case 1:	/*	前ページ	*/
			if ( iPage == 0 ) break;
			iPage--;
			iPoint[iKanjiMode] = iPage;
			bret = TRUE;
			break;
		case 2:	/*	次ページ	*/
			iCheck = iPage * 50 + 49;
			if ( iCheck >= iCount ) break;
			iPage++;
			iPoint[iKanjiMode] = iPage;
			bret = TRUE;
			break;
		default :
			break;
	}
	return( bret );
}


/* =========================================================================
// MODULE   : KeyOn
// ABSTRACT : かなもしくは、漢字キーが入力された
// FUNCTION : none
// NOTE     : 
// RETURN   : TRUE  = 表示更新有り
//			  FALSE = 表示更新無し
// CREATE   : 98-09-29    普家浩文
// UPDATE   : none
*/
BOOL KK_KeyOn(HWND hwnd, WORD nID)
{
	_TCHAR szBuf[10];
	
	if ( iKanjiMode == -1 ){
		//	カナモードから漢字モードへ
		iKanjiMode = (int)nID;
		KK_ChangeDisp(hwnd, 0);		//	キーボード表示更新
		return( TRUE );
	}
	else{
		//	ボタンの文字列を取得する
		KK_GetKeyCaption( szBuf, IDC_KKBUTTON01 + nID );
		
		//	入力文字を送信
		KK_SetAndSendKey(hwnd, szBuf[0], 0);
		return( FALSE );
	}
}
