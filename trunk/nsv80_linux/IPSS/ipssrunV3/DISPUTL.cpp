// ============================================================================
// @(h) DISPUTL.cpp		ver 01.01 ( 2000.11.01 清水　剛 )
// @(h) DISPUTL.cpp

//
//	画面描画ユーティリティ関数
//

// 2000.11.01	T.Shimizu APTにてNS-Dのﾃｽﾄﾓｰﾄﾞとｱﾄﾞﾚｽ表示を合わせる処理追加
// 2000.11.20	T.Shimizu 矩形のmin,maxが逆転している場合の対策追加
// 2008.01.28	kajikawa  DispHost関数を追加
// ============================================================================

#include "IPSSCommonInclude.h"
#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// ==========================================================================
/**
 * DispHost \n
 * デバイス表示用のアドレス文字列からﾎｽﾄ名称部分を削る関数です。
 * 
 * @param PPANEL_RUN_GLOBAL pprgGlobal	I:RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀ
 * @param _TCHAR		*pszBuf			O:デバイス表示用のアドレス文字列
 * @see 
 * @note
   2008-01-28    kajikawa
*/
static void DispHost(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszBuf)
{
	if ( ( pprgGlobal->getcaptionhost() ) != 0x0001 ){ //ホスト名称表示が「OFF」に設定されている場合	
		int sz_i,sz_j,host_f;
	
		sz_i=0;
		sz_j=0;
		host_f=0;			// ':'がアドレス文字列に含まれているか
		while(pszBuf[sz_i]!='\0'){
			if(pszBuf[sz_i]==':'){	// 「ホスト名称：SERIALA00000.00」の':'部分を検出
				host_f=1;			// ':'がアドレス文字列に含まれていた
				break;
			}
			sz_i++;
		}
		if(host_f==1){
			sz_i++;
			while(pszBuf[sz_i]!='\0'){
				pszBuf[sz_j]=pszBuf[sz_i]; // ホスト名称部分を削って再格納
				sz_j++;
				sz_i++;
			}
			pszBuf[sz_j]='\0';
		}
	}
}


// ==========================================================================
/**
 * PNLDispSetCaption \n
 * デバイス表示用のアドレス文字列を返す関数です。
 * 
 * @param PPANEL_RUN_GLOBAL pprgGlobal	I:RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀ
 * @param PADDRESS_NUM padnumData		I:アドレス構造体
 * @param _TCHAR		*pszBuf			O:デバイス表示用のアドレス文字列
 * @return int  1:デバイス変換が正常に行われた/0:該当しないデバイスタイプ
 * @see 
 * @note
 * @todo 1. 2005.03.03 [NSV7]:NSD表示ｲﾒｰｼﾞ用のｱﾄﾞﾚｽ文字列に変換する
*/
int WINAPI PNLDispSetCaption(PPANEL_RUN_GLOBAL pprgGlobal,
				PADDRESS_NUM padnumData,  _TCHAR *pszBuf, int szAddString)
{
	int nCM;
	long lIndex;
	int nPC = 0;

	ASSERT(pprgGlobal != NULL);
	ASSERT(padnumData != NULL);

	PANEL_USER_DLL pudData;
	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);


	//	ここでデバイス変換
	switch(padnumData->nType)
	{
		case TYPE_NON :             //  型未決定
			_stprintf(pszBuf, TEXT(""));
			break;
		case TYPE_CHAR :            //  char型
			_stprintf(pszBuf, TEXT("%d"), padnumData->data.cData);
			break;
		case TYPE_BYTE :            //  byte(unsigned char)型
			_stprintf(pszBuf, TEXT("%u"), padnumData->data.bData);
			break;
		case TYPE_SHORT :           //  short型
			_stprintf(pszBuf, TEXT("%d"), padnumData->data.sData);
			break;
		case TYPE_WORD :            //  WORD(unsigned short)型
			_stprintf(pszBuf, TEXT("%u"), padnumData->data.wData);
			break;
		case TYPE_LONG :            //  long型
			_stprintf(pszBuf, TEXT("%d"), padnumData->data.lData);
			break;
		case TYPE_ULONG :           //  unsigned long型
			_stprintf(pszBuf, TEXT("%u"), padnumData->data.ulData);
			break;
		case TYPE_LINT :            //  long long型
			_stprintf(pszBuf, TEXT("%d%u"), padnumData->data.llData.h_sl, padnumData->data.llData.l_ul);
			break;
		case TYPE_ULINT :           //  unsigned long long型
			_stprintf(pszBuf, TEXT("%u%u"), padnumData->data.ullData.h_ul, padnumData->data.ullData.l_ul);
			break;
		case TYPE_FLOAT :           //  float型
			_stprintf(pszBuf, TEXT("%f"), padnumData->data.fData);
			break;
		case TYPE_DOUBLE :          //  double型
			_stprintf(pszBuf, TEXT("%lf"), padnumData->data.dData);
			break;

		case TYPE_LOCAL :           //  ローカルデバイス
		case TYPE_LOCALL :          //  ローカルデバイス
		case TYPE_LOCALLL :         //  ローカルデバイス
			nCM = 0;
			if ( pprgGlobal->getstruct2string(nCM) == NULL ){
#ifdef _OS9000
				WCHAR szBuf[4 + 2] = { '?', '?', '?', '?', 0, 0 };	// TEXT("????")
				_tcscpy(pszBuf,szBuf);
#else /*  _OS9000 */
				_tcscpy(pszBuf,(WCHAR *)TEXT("????"));
#endif /*  _OS9000 */
			} else {
				if(padnumData->data.localdevDev.bIndex && pprgGlobal->getstruct2stringindex(nCM) != NULL ){
					lIndex = PNLGetIndex(pprgGlobal,padnumData->data.localdevDev.nIndexNo, nPC);
					/// todo 1. [NSV7]変換種別用ﾊﾟﾗﾒｰﾀ追加しｱﾄﾞﾚｽ表示＆出力用ｱﾄﾞﾚｽに変換する
					(pprgGlobal->getstruct2stringindex(nCM))( &pudData, &padnumData->data.localdevDev, pszBuf,(short)lIndex,1);
				}else{
					/// todo 1. [NSV7]変換種別用ﾊﾟﾗﾒｰﾀ追加しｱﾄﾞﾚｽ表示＆出力用ｱﾄﾞﾚｽに変換する
					(pprgGlobal->getstruct2string(nCM))( &pudData, &padnumData->data.localdevDev, pszBuf,1);
				}
				DispHost(pprgGlobal, pszBuf);	//ﾎｽﾄ名称表示／非表示機能対応 2008.01.28
			}
			break;
		case TYPE_TAGDEVICE:
		case TYPE_TAGDEVICE_BOOL:
		case TYPE_TAGDEVICE_BYTE:
		case TYPE_TAGDEVICE_WORD:
		case TYPE_TAGDEVICE_LONG:
		case TYPE_TAGDEVICE_LONGLONG:
			{
				int nCM = 0;
				if ( pprgGlobal->getstruct2string(nCM) == NULL ){
#ifdef _OS9000
					WCHAR szBuf[4 + 2] = { '?', '?', '?', '?', 0, 0 };	// TEXT("????")
					_tcscpy(pszBuf,szBuf);
#else /*  _OS9000 */
					_tcscpy(pszBuf,(WCHAR *)TEXT("????"));
#endif /*  _OS9000 */
				} else {
					_TCHAR szBuf[STRING_MAX_CHAR+MAX_HOST_NAME+1] = {0}; 	/// ホストテキストポインタ
					(pprgGlobal->getstruct2string(nCM))(&pudData, &padnumData->data.localdevDev, szBuf, 1 );
					DispHost(pprgGlobal, szBuf);	//ﾎｽﾄ名称表示／非表示機能対応 2008.01.28
					_tcsncpy(pszBuf, szBuf, szAddString/sizeof(_TCHAR) );
				}
				break;
			}
		default:
			return(0);
	}

	return(1);
}

// MODULE   : PNLOffsetRect
// ABSTRACT : rect矩形にrect矩形の左上オフセットを指定
// FUNCTION :
// NOTE     :
// RETURN   : なし
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
void WINAPI PNLOffsetRect(rect *Org, rect *Dest, rect *Frame)
{
	rect	rWk;

	ASSERT(Org != NULL);
	ASSERT(Dest != NULL);

	rWk.Xmin = min( (short)Org->Xmin, (short)Org->Xmax );
	rWk.Ymin = min( (short)Org->Ymin, (short)Org->Ymax );
	rWk.Xmax = max( (short)Org->Xmin, (short)Org->Xmax );
	rWk.Ymax = max( (short)Org->Ymin, (short)Org->Ymax );
	memcpy( Org, &rWk, sizeof(rect) );
	if ( Frame == NULL )
	{
		Dest->Xmin = Org->Xmin;
		Dest->Xmax = Org->Xmax;
		Dest->Ymin = Org->Ymin;
		Dest->Ymax = Org->Ymax;
	}
	else
	{
		Dest->Xmin = Org->Xmin + Frame->Xmin;
		Dest->Xmax = Org->Xmax + Frame->Xmin;
		Dest->Ymin = Org->Ymin + Frame->Ymin;
		Dest->Ymax = Org->Ymax + Frame->Ymin;
	}
}


// MODULE   : PNLGenRect2Rect
// ABSTRACT : rect矩形をRECT矩形に変換
// FUNCTION :
// NOTE     :
// RETURN   : なし
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
void WINAPI PNLGenRect2Rect(rect *Org, RECT *Dest)
{
	ASSERT(Org != NULL);
	ASSERT(Dest != NULL);

	Dest->left = Org->Xmin;
	Dest->right = Org->Xmax;
	Dest->top = Org->Ymin;
	Dest->bottom = Org->Ymax;
}


// MODULE   : PNLRect2GenRect
// ABSTRACT : rect矩形をRECT矩形に変換
// FUNCTION :
// NOTE     :
// RETURN   : なし
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
void WINAPI PNLRect2GenRect(RECT *Org, rect *Dest)
{
	ASSERT(Dest != NULL);
	ASSERT(Org != NULL);

	Dest->Xmin = min( (short)Org->left, (short)Org->right );
	Dest->Ymin = min( (short)Org->top,  (short)Org->bottom );
	Dest->Xmax = max( (short)Org->left, (short)Org->right );
	Dest->Ymax = max( (short)Org->top,  (short)Org->bottom );
}



// MODULE   : PNLDrawSetCursor
// ABSTRACT : カーソルのセットと描画
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 98-10-20    普家浩文
// UPDATE   : none
void WINAPI PNLDrawSetCursor(PPANEL_RUN_WINDOW pprwGlobal, HWND hWnd, PPANEL_DATA ppdOrg, WORD nMode)
{
	ASSERT(ppdOrg != NULL);

	ppdOrg->nCursor = nMode;
	ppdOrg->nChanged = 1;
	PNLDispAllPage(hWnd, pprwGlobal, DRAW_CHANGED, NULL);
	/* 変更フラグは描画したら落とす 2002.03.19 T.Shimizu */
	ppdOrg->nChanged = 0;
}

#ifdef _OS9000
/*
// MODULE   : PNLHostNoToNameOM
// ABSTRACT : アドレス名称のホスト番号をホスト名称に変換する
// FUNCTION :
// NOTE     :
// RETURN   : 1 - 変換
//			  0 - 未変換
//
// CREATE   : 00-11-01    T.Shimizu
// UPDATE   : none
*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :03/01/15:1.EMA～EMCで'_'が付加されない既存不	*/
/*		 :		:			  :		   :  不具合を修正						*/
/*		 :		:			  :		   :2.ビット指定時に'.'を付加する処理を	*/
/*		 :		:			  :		   :  削除（'.'は付加された状態で入って	*/
/*		 :		:			  :		   :  くる）							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
short PNLHostNoToNameOM( TCHAR *pszDev )
{
	short	nret = 0;
	short	i;
	char	*pHostEnd;
	char	cWkBuf[128];
	char	cHostName[48];
	char	cDev[48];
	WORD	wHostID;
	HOST	hHost;
	int		nAdrLen;

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (TCHAR*)pszDev, -1, cDev, 48, NULL, NULL);

	/* [:]まで検索 */
	pHostEnd = strchr( cDev, ':' );
	/* :があったらホスト番号からホスト名称を取得する */
	if ( pHostEnd != NULL ){
		*pHostEnd = '\0';
		wHostID = (WORD)atoi( cDev );
		for( i=0 ; i<100 ; i++ ){
			nret = (short)ExtGetHostData( i, &hHost );
			if ( nret == 0 ) break;
			if ( hHost.wHostID == wHostID ) break;
		}

		TRACE3((" >>>>> ExtGetHostData nret=%d, No%d : HostID=%d\n",
			   nret, i, wHostID));
		/* ホスト情報からホスト名称を取出す */
		if ( nret != 0 ){
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (TCHAR*)hHost.szHostName,
								-1, cHostName, 48, NULL, NULL);

			strcat( cHostName, ":" );
			pHostEnd += 1;
			strcpy( cWkBuf, pHostEnd );

			/* NS-Designerのﾃｽﾄﾗﾝの表示形式に合わせる */
			// EMC00000→EMC_00000	*A*
			if ((cWkBuf[0] == 'E') && (cWkBuf[1] == 'M')) {
				nAdrLen = (int)strlen(cWkBuf);
				if ((nAdrLen == 8) || (nAdrLen == 11)) {
					memmove(&cWkBuf[4], &cWkBuf[3], nAdrLen - 2);
					cWkBuf[3] = '_';
				}
			}

			strcpy( cDev, cHostName );
			strcat( cDev, cWkBuf );
		}
		/* ホスト情報が取れなければ元に戻す */
		else {
			*pHostEnd = ':';
		}
	}

	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)cDev, 48, pszDev, 48 );

	return( nret );
}
#endif /* _OS9000 */
