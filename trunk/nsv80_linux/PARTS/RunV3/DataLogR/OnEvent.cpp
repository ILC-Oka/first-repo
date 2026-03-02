// @(h) OnEvent.cpp

/*
	データログ（トレンドグラフ）部品イベント処理（RUN用）
*/

#include "partscommoninclude.h"
#include "StructDataLog.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

///#define	TRENDDRAW_DEBUG_PRINT			1		///< デバッグ用出力用

inline void noFunc_OnEvent(...){}
#if TRENDDRAW_DEBUG_PRINT
#define	TRENDDRAW_DEBUG_TRACE	printf
#else
#define	TRENDDRAW_DEBUG_TRACE	noFunc_OnEvent
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* データログ部品上のタッチ位置からイベント種別を返す
*   NSV6:CSV読出しアイコン追加
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	long*	lPos		O : 時間軸カーソル位置(カーソル移動時のみ設定)
*
* @return	int : イベント番号
*
* @see	EventParts
*/
static int CheckDataLogEvent(
			void* pHandle,	//(i)部品ハンドル
			long *lPos,		//(o)時間軸カーソル位置
			rect *prDraw)	//(o)矩形サイズ
{
	short nEdgeSize;
	rect rInside,rBox;
	WORD wX,wY;
	RECT rBounds,rectFrame;
	PPARTS_STRUCT_RUN pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );
	point pt;
	short lang;
	int Width,Height,IconHeight,IconWidth,IconNum;
	
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSGetMousePosition( pHandle,&wX,&wY);
	
	pt.X = wX;
	pt.Y = wY;

	nEdgeSize = pMem->nOutlineSize + pMem->nOutline*2;
	rInside.Xmin = (short)(rBounds.left + rectFrame.left + nEdgeSize);
	rInside.Ymin = (short)(rBounds.top + rectFrame.top + nEdgeSize);
	rInside.Xmax = (short)(rBounds.right + rectFrame.left - nEdgeSize);
	rInside.Ymax = (short)(rBounds.bottom + rectFrame.top - nEdgeSize);

	lang = IPSSGetCurrentLanguage( pHandle );

	IconNum= pMem->nRestartIcon + pMem->nStopIcon + pMem->nPauseIcon + pMem->nClearIcon + pMem->nLogClearIcon + pMem->nFileIcon ;
    IconWidth=pMem->nIconSizeW;

	if((rInside.Ymax-rInside.Ymin)<pMem->nIconSizeH+2){
		IconHeight=rInside.Ymax-rInside.Ymin-2;
	}else{
		IconHeight=pMem->nIconSizeH;
	}
	prDraw->Ymin=rInside.Ymax-IconHeight;
	prDraw->Ymax=rInside.Ymax;

	IconNum=0;

	// Icon button check

// 2004-04-08	ステータスアイコン対応
	// ステータスアイコンは押せないので、数だけ増やす
	if(pMem->pOption){	// 2004-05-13
		if(pMem->pOption->nStatusIcon){
			IconNum++;
		}
	}

	if( pMem->nRestartIcon){
		prDraw->Xmin=rInside.Xmin+IconNum*IconWidth+2;
		prDraw->Xmax=rInside.Xmin+(IconNum+1)*IconWidth+2;
		if( point_in_rect(&pt, prDraw) ) return 1;
		IconNum++;
	}
	if( pMem->nStopIcon){
		prDraw->Xmin=rInside.Xmin+IconNum*IconWidth+2;
		prDraw->Xmax=rInside.Xmin+(IconNum+1)*IconWidth+2;
		if( point_in_rect(&pt, prDraw) ) return 2;
		IconNum++;
	}
	if( pMem->nClearIcon){
		prDraw->Xmin=rInside.Xmin+IconNum*IconWidth+2;
		prDraw->Xmax=rInside.Xmin+(IconNum+1)*IconWidth+2;
		if( point_in_rect(&pt, prDraw) ) return 3;
		IconNum++;
	}
	if( pMem->nLogClearIcon){
		prDraw->Xmin=rInside.Xmin+IconNum*IconWidth+2;
		prDraw->Xmax=rInside.Xmin+(IconNum+1)*IconWidth+2;
		if( point_in_rect(&pt, prDraw) ) return 4;
		IconNum++;
	}
	if( pMem->nPauseIcon){
		prDraw->Xmin=rInside.Xmin+IconNum*IconWidth+2;
		prDraw->Xmax=rInside.Xmin+(IconNum+1)*IconWidth+2;
		if( point_in_rect(&pt, prDraw) ) return 5;
		IconNum++;
	}
	if( pMem->nFileIcon){
		prDraw->Xmin=rInside.Xmin+IconNum*IconWidth+2;
		prDraw->Xmax=rInside.Xmin+(IconNum+1)*IconWidth+2;
		if( point_in_rect(&pt, prDraw) ) return 6;
		IconNum++;
	}
	if( pMem->nFileLoadIcon){	/* NSV6:CSVﾛｰﾄﾞ用アイコン */
		prDraw->Xmin=rInside.Xmin+IconNum*IconWidth+2;
		prDraw->Xmax=rInside.Xmin+(IconNum+1)*IconWidth+2;
		if( point_in_rect(&pt, prDraw) ) return 7;
		IconNum++;
	}

	if(IconNum>0) rInside.Ymax -= (IconHeight+2);
	if(rInside.Ymax<rInside.Ymin) rInside.Ymax=rInside.Ymin;
	
	if( pMem->nUseScroll ){		/* with scroll bar */
		if( pMem->nDirection == 0 ||  pMem->nDirection == 1 ){
			if(pMem->nWidthSize>(rInside.Xmax-rInside.Xmin))
				Width=rInside.Xmax-rInside.Xmin-1;
			else
				Width=pMem->nWidthSize;

			if((pMem->nOneLine && !pMem->nMultiLine) || (pMem->nMultiLine && !pMem->nOneLine)){
				if(pMem->nHeightSize*2 > (rInside.Ymax-rInside.Ymin))
					Height=(rInside.Ymax-rInside.Ymin)/2-1;
				else
					Height=pMem->nHeightSize;
			}else if(pMem->nOneLine && pMem->nMultiLine){
				if(pMem->nHeightSize*4 > (rInside.Ymax-rInside.Ymin))
					Height=(rInside.Ymax-rInside.Ymin)/4-1;
				else
					Height=pMem->nHeightSize;
			}
			if( pMem->nOneLine ){
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymin,rInside.Xmax,rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==1)? 10:11;		/* 1scale old */
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymax-Height,rInside.Xmax,rInside.Ymax);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==1)? 11:10;		/* 1scale new */
			}
			if( pMem->nMultiLine ){
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymin+Height*pMem->nOneLine,rInside.Xmax,rInside.Ymin+Height*(1+pMem->nOneLine));
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==1)? 12:13;		/* multi-scale new */
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymax-(1+pMem->nOneLine)*Height,rInside.Xmax,rInside.Ymax-Height*pMem->nOneLine);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==1)? 13:12;		/* multi-line old */
			}
			memcpy(&rBox,&rInside,sizeof(rect));
			rBox.Xmax -= Width;
		}else{
			if(pMem->nHeightSize>(rInside.Ymax-rInside.Ymin))
				Height=rInside.Ymax-rInside.Ymin-1;
			else
				Height=pMem->nHeightSize;
			if((pMem->nOneLine && !pMem->nMultiLine) || (pMem->nMultiLine && !pMem->nOneLine)){
				if(pMem->nWidthSize*2 > (rInside.Xmax-rInside.Xmin))
					Width=(rInside.Xmax-rInside.Xmin)/2-1;
				else
					Width=pMem->nWidthSize;
			}else if(pMem->nOneLine && pMem->nMultiLine){
				if(pMem->nWidthSize*4 > (rInside.Xmax-rInside.Xmin))
					Width=(rInside.Xmax-rInside.Xmin)/4-1;
				else
					Width=pMem->nWidthSize;
			}
			if( pMem->nOneLine ){
				set_rect(&rBox,rInside.Xmin,rInside.Ymin,rInside.Xmin+Width,rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==2)? 10:11;		/* 1scale old */
				set_rect(&rBox,rInside.Xmax-Width,rInside.Ymin,rInside.Xmax,rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==2)? 11:10;		/* 1scale new */
			}
			if( pMem->nMultiLine ){
				set_rect(&rBox,rInside.Xmin+Width*pMem->nOneLine,rInside.Ymin,rInside.Xmin+Width*(1+pMem->nOneLine),rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==2)? 12:13;		/* multi-scale new */
				set_rect(&rBox,rInside.Xmax-Width*(1+pMem->nOneLine),rInside.Ymin,rInside.Xmax-Width*pMem->nOneLine,rInside.Ymin+Height);
				if( point_in_rect(&pt, &rBox) ) return (pMem->nDirection==2)? 13:12;		/* multi-scale old */
			}
			memcpy(&rBox,&rInside,sizeof(rect));
			rBox.Ymin += Height;
		}
	} else {
		memcpy(&rBox,&rInside,sizeof(rect));
	}
	int CurWidth,CurHeight;
	if(pMem->nWidthSize>(rBox.Xmax-rBox.Xmin)/3)
		CurWidth = (rBox.Xmax-rBox.Xmin)/3 -2;
	else
		CurWidth = pMem->nWidthSize;
	if(pMem->nHeightSize > (rBox.Ymax-rBox.Ymin)/3)
		CurHeight=(rBox.Ymax-rBox.Ymin)/3 -2;
	else
		CurHeight = pMem->nHeightSize;

	//	Cusor
	if(pMem->nCursor){
		if(pMem->nDirection ==2 || pMem->nDirection ==3){
			prDraw->Xmin=rBox.Xmin;
			prDraw->Xmax=rBox.Xmin+CurWidth;
			if(prDraw->Xmax>rBox.Xmax) prDraw->Xmax =rBox.Xmax;
			prDraw->Ymin =rBox.Ymin;
			prDraw->Ymax = rBox.Ymin+pMem->nHeightSize;
			if(prDraw->Ymax>rBox.Ymax) prDraw->Ymax = rBox.Ymax;
			if( point_in_rect(&pt, prDraw) ) return 14;		/* cursor left */

			prDraw->Xmax=rBox.Xmax;
			prDraw->Xmin =prDraw->Xmax-CurWidth;
			if(prDraw->Xmin<rBox.Xmin) prDraw->Xmin = rBox.Xmin;
			if( point_in_rect(&pt, prDraw) ) return 15;		/* cursor right */

			memcpy(prDraw,&rBox,sizeof(rect));
			prDraw->Ymax=rInside.Ymax;
			if( point_in_rect(&pt, prDraw) ){
				*lPos = pt.X;
				return 16;		/* cursor move */
			}
		} else if(pMem->nDirection ==0 || pMem->nDirection ==1){
			prDraw->Xmin=rBox.Xmax-pMem->nWidthSize;
			if(prDraw->Xmin<rBox.Xmin) prDraw->Xmin = rBox.Xmin;
			prDraw->Xmax=rBox.Xmax;
			prDraw->Ymin =rBox.Ymin;
			prDraw->Ymax = rBox.Ymin+CurHeight;
			if(prDraw->Ymax>rBox.Ymax) prDraw->Ymax = rBox.Ymax;
			if( point_in_rect(&pt, prDraw) ) return 14;		/* cursor up */

			prDraw->Ymax=rBox.Ymax;
			prDraw->Ymin =prDraw->Ymax-CurHeight;
			if(prDraw->Ymin<rBox.Ymin) prDraw->Ymin = rBox.Ymin;
			if( point_in_rect(&pt, prDraw) ) return 15;		/* cursor down */

			memcpy(prDraw,&rBox,sizeof(rect));
			prDraw->Xmin = rInside.Xmin;
			if( point_in_rect(&pt, prDraw) ){
				*lPos = pt.Y;
				return 16;		/* cursor move */
			}
		}
	}
	return 0;
}


//////////////////////////////////////////////////////////////////////////////
// NSではログ情報を$Lに保持するためCSVから読み出しをしない
// NSV6以降は過去データを参照する方法が別途準備されている
#ifndef _LINUX /*OS-9未作成*/
static BOOL GetOneWord(TCHAR *s,TCHAR *d,WORD *wPos)
{
	WORD i,j;
	BOOL fSpecial;

	if(*wPos >= _tcslen(s)) return FALSE;
	i=0;
	j=*wPos;
	fSpecial = FALSE;
	while(s[j]){
		if(s[j] == '"'){
			if(i==0){
				if(fSpecial)
					fSpecial = FALSE;
				else
					fSpecial = TRUE;
				j++;
			} else {
				if(fSpecial){
					if(s[j+1] == '"'){	// ""内の"
						d[i++] = '"';
						j+=2;
					} else {	// ""の終わり
						j++;
						fSpecial = FALSE;
					}
				} else {
					return FALSE;		// error
				}
			}
		} else if(s[j]==','){
			if(!fSpecial){	// 区切り位置
				d[i]=0;
				j++;
				break;
			} else {	// ""内の,
				d[i++] = s[j++];
			}			
		} else {
			if(s[j]=='\\' && s[j+1]=='\\'){
				d[i++] = '\\';
				j+=2;
			} else {
				d[i++] = s[j++];
			}
		}
	}
	d[i]=0;
	*wPos = j;
	return TRUE;
}

void SystemTimeTotime_t( SYSTEMTIME *st, time_t *t)
{
	struct tm tn;
	tn.tm_year = st->wYear-1900;
	tn.tm_mon = st->wMonth - 1;
	tn.tm_wday = st->wDayOfWeek;
	tn.tm_mday = st->wDay;
	tn.tm_hour = st->wHour;
	tn.tm_min = st->wMinute;
	tn.tm_sec = st->wSecond;
	*t = mktime(&tn);
}

void LoadSaveData(void *pHandle)
{
	PPARTS_STRUCT_RUN pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);

	OPENFILENAME ofn = {0};
	_TCHAR szFilter2[]={TEXT("*." TEXT("LDT"))};
	_TCHAR szFilter[257] = {0};
	_TCHAR szFile[_MAX_PATH+1] = {0};
	_TCHAR szExt[_MAX_PATH+1] = {0};
	_TCHAR szDefault[_MAX_PATH+1] = {0};
	_TCHAR szBuffer[1025] = {0};
	_TCHAR szDest[1025] = {0};
	_TCHAR szPath[_MAX_PATH] = {0};
	size_t sizeLen;
	long lLen,lPos;
	SYSTEMTIME stTime;
	PPANEL_DLOG_ITEM_RUN pItemR;
	PPANEL_DLOG_RUN pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);

	if( pMem->pSaveData.fTime != NULL ){
		free( pMem->pSaveData.fTime );
	}
	if( pMem->pSaveData.numrLogData != NULL ){
		free( pMem->pSaveData.numrLogData );
	}

	//	ファイルセレクタタイトル
	ofn.lStructSize = sizeof(ofn);
	ofn.hInstance = GetModuleHandle( TEXT("DataLogR.DLL") );
	memset(szFilter,0,sizeof(szFilter));
	lstrcpy(szFilter, TEXT("LDT"));
	sizeLen = sizeof(szFilter) + 1;
	lstrcpy(&szFilter[sizeLen], szFilter2);
	sizeLen = sizeLen + sizeof(szFilter2)+1;
	szFilter[sizeLen] = 0;
	szFilter[sizeLen+1] = 0;
	szFilter[sizeLen+2] = 0;
	ofn.lpstrFilter = szFilter;				//	フィルタ
	ofn.lpstrCustomFilter = NULL;			//	ユーザフィルタ
	ofn.nMaxCustFilter = 0;					//	ユーザフィルタサイズ
	ofn.nFilterIndex = 1;					//	フィルタINDEX
	szFile[0] = '\0';
	ofn.lpstrFile = szFile;					//	選択ファイル名
											//	選択ファイルサイズ
	ofn.nMaxFile = sizeof(szPath)/sizeof(_TCHAR);
	ofn.lpstrFileTitle = NULL;//	ダイアログタイトル
	ofn.nMaxFileTitle = 0;					//	ダイアログタイトルサイズ
	_stprintf(szDefault,TEXT("%s\\%s"),IPSSGetProjectPath( pHandle ),TEXT("LOG"));
	ofn.lpstrInitialDir = szDefault;				//	デフォルトドライブ
	ofn.lpstrTitle = TEXT("復元ﾌｧｲﾙ選択");				//	タイトル
											//	フラグ
	ofn.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;
	ofn.nFileOffset = 0;					//	ファイル名オフセット
	ofn.nFileExtension = 0;					//	
	_stprintf(szExt, TEXT(".%s"), TEXT("ldt"));
	ofn.lpstrDefExt = szExt;
	
	//	プロジェクト指定なし
	if ( GetOpenFileName(&ofn) != 0 ){
		FILE *fp = NULL;
		fp = _tfopen(szFile,TEXT("rt"));
		if( fp != NULL ){
			_fgetts(szBuffer,1024,fp);
			WORD wPos = 0;
			WORD wData = 0;
			short nGroup;
			GetOneWord( szBuffer,szDest,&wPos );
			_stscanf(&szDest[5],TEXT("%d"),&nGroup);
			pItemR = &pDlog->pItemR[nGroup];
			memcpy( &pMem->pSaveData,pItemR,sizeof(PANEL_DLOG_ITEM_RUN));
			pMem->pSaveData.fTime = NULL;
			pMem->pSaveData.numrLogData = NULL;
			pMem->pSaveData.lHead = -1;
			while(	GetOneWord( szBuffer,szDest,&wPos ) == TRUE ){
				lLen = _tcslen( szDest );
				if( lLen != 0 ){
					wData++;
					if( pMem->pSaveData.fTime == NULL ){
#ifdef FILETIME_VERSION
						pMem->pSaveData.fTime = (FILETIME*)calloc( 1,sizeof(FILETIME));
#else
						pMem->pSaveData.fTime = (time_t*)calloc( 1,sizeof(time_t));
#endif
					}else{
#ifdef FILETIME_VERSION
						pMem->pSaveData.fTime = (FILETIME*)realloc( pMem->pSaveData.fTime,sizeof(FILETIME)*wData);
#else
						pMem->pSaveData.fTime = (time_t*)realloc( pMem->pSaveData.fTime,sizeof(time_t)*wData);
#endif
					}
					for( lPos = 0; lPos < lLen; lPos++ ){
						if( szDest[lPos] == ':' || 	szDest[lPos] == '/' )
							szDest[lPos] = ' ';
					}
					_stscanf(szDest,TEXT("%u %u %u %u %u %u"),
													&stTime.wYear,&stTime.wMonth,&stTime.wDay,
													&stTime.wHour,&stTime.wMinute,&stTime.wSecond);
#ifdef FILETIME_VERSION
					SystemTimeToTime( &stTime, &pMem->pSaveData.fTime[wData-1]);
#else
					SystemTimeTotime_t( &stTime, &pMem->pSaveData.fTime[wData-1] );
#endif
				}
			}
			WORD wTotal = 0;
			while( _fgetts(szBuffer,1024,fp) != NULL ){
				wPos = 0;
				if( wTotal == 0 ){
					pMem->pSaveData.numrLogData = (NUM_NUM*)calloc(wData,sizeof(NUM_NUM));
					wTotal += wData;
				}else{
					pMem->pSaveData.numrLogData = (NUM_NUM*)realloc(pMem->pSaveData.numrLogData,sizeof(NUM_NUM)*(wTotal+wData));
					wTotal += wData;
				}

				GetOneWord( szBuffer,szDest,&wPos );
				WORD wPosition = 0;
				while(	GetOneWord( szBuffer,szDest,&wPos ) == TRUE ){
					lLen = _tcslen( szDest );
					if( lLen != 0 ){
						wPosition++;
						_stscanf(szDest,TEXT("%u"),&pMem->pSaveData.numrLogData[(wTotal-wData)+wPosition-1].data.lData);
						pMem->pSaveData.numrLogData[wPosition-1].nType = DLOG_TYPE_LONG;
					}
				}
				fclose(fp);
				pMem->nChanged = TRUE;
				pMem->pSaveData.lHead = wData-1;
			}
		}
	}
}
#endif _LINUX /*OS-9未作成*/
//////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////
/**
* ポーズ時刻を設定する（CSV読出しモードにより時刻情報を変更する）
* （ポーズ時刻はポーズ状態でのスクロール最終時刻となる）
* NSV6:CSV読出し対応用
*
* @param	void*				pHandle I : 部品ハンドル
* @param	PPARTS_STRUCT_RUN	pMem	I : 部品情報
*
* @return	なし
*
* @see	EventParts
* @todo 1.	2008.04.18 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善　ﾎﾟｰｽﾞした時点のﾛｸﾞ位置を保存する
*/
void set_pause_time( void* pHandle, PPARTS_STRUCT_RUN pMem ){

	PPANEL_DLOG_ITEM_RUN pItemR;
	PPANEL_DLOG_RUN pDlog;
	SYSTEMTIME	stNow;

	if( pHandle == NULL || pMem == NULL ){ return; }

	pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	if( pDlog == NULL ){ return; }
	//pItemR = &pDlog->pItemR[pMem->bGroupNo];
	//=================================================================================
	//  [NSV3 Porting] : address fetching from datalog shared memory
	//=================================================================================
	pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]

	/* 現在時刻をポーズ時刻に設定 */
	time(&pMem->tmPaused);

	/* ﾃｨｯｸ値を設定 */
	GetSystemTime( &stNow );
    if( stNow.wMilliseconds < 500 || ((pItemR->offsetwTick)) == NULL ){				//[NSV3 Porting] porting related to DataLog
		pMem->wtkPaused = 0;
	}else{
		pMem->wtkPaused = 500;
	}

	/*todo 1. [NSV800]ﾎﾟｰｽﾞした時点のﾛｸﾞ位置を保存する*/
	pMem->lPausePos = pItemR->lHead;
	if (IsGraph4StopLogOpt(pHandle)) {
		pMem->tmPaused = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead];				//[NSV3 Porting]
	}

	/* CSV読出しがあれば必要に応じてポーズ時刻を変更 */
	if( pMem->DlogCsv.pSaveTime == NULL ){ return; }
	if( pMem->DlogCsv.lLogCnt > 0 ){
		if( (pMem->DlogCsv.nDataRead==CSV_MODE_NOTIME) ||
			( (pMem->DlogCsv.nDataRead==CSV_MODE_SYNC) &&
			  (pMem->tmPaused < pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1]) ) ){
			pMem->tmPaused = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];
		}
	}
//@@@
///printf( "PASE Mode=%d, Pause=%ld, SaveLast=%ld\n", pMem->DlogCsv.nDataRead, pMem->tmPaused, pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1] );

} 

//////////////////////////////////////////////////////////////////////////////
/**
* データログで必要なイベント処理実施\n
*   NSV5:制御フラグのA/B接点対応\n
*   NSV6:CSV読出しアイコン追加
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*								[wParam=IPPI_EVENT_PRECHECK]\n
*								  1:イベント処理する\n
*								 11:イベント処理する・タッチ音off\n
*								[wParam=IPPI_EVENT_PRECHECK以外]\n
*								  0:正常終了\n
*
* @return	BOOL : 常にTRUE
*
* @see	DTL_IPPIOnEvent
* @note		2004-04-07	最新中央表示対応
*			2004-04-06　読み出したCSVのみ表示対応
* @todo 1.	2004.05.26 [NSV6]時間軸ｶｰｿﾙを操作した場合、ﾛｷﾞﾝｸﾞ上の位置に補正する
* @todo 2.	2008.05.28 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善 ｵﾌﾟｼｮﾝにより時間軸ｽｹｰﾙ基準でなく、ﾛｸﾞﾃﾞｰﾀ基準となるようにする
*/
static BOOL EventParts( 
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア/SENDCMD no.
	void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN pMem;
	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);

	long *lRet;
	PPANEL_DLOG_ITEM		pItem = NULL;
	PPANEL_DLOG_ITEM_RUN	pItemR = NULL;
	PPANEL_DLOG_RUN pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	int iEvent,nRet;
	long lPos,lTime;
	time_t tmDispNewOrg;

	WCHAR	szSelectFile[MAX_PATH];
	WCHAR	szFindFile[MAX_PATH];	/* CSVファイルパス */
	rect	rEvent;
	RECT	rPopup;

	PIPPI_SCROLL_INFO		pScrollInfo = NULL;
	PIPPI_DATALOGCTRL_INFO	pCtrlInfo	= NULL;
	BOOL bFromParts = FALSE;		// 部品:FALSE/外部制御フラグ:TRUE
	short nInputDataOnGraph = 0;
	WORD	wDivision = 0;

	lRet = (long *)pResult;
	*lRet = 0;
	//	入力許可を確認
	if ( IPSSIsNumrDisp(&pMem->numrCtrlValid) == 0)
		return TRUE;									//	無効時
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&pMem->numrCtrlInput,pMem->nIndirectInput) == 0 ){
		return TRUE;									//	入力禁止中
	}
	if(wParam == IPPI_EVENT_PRECHECK){
		if(pDlog == NULL) return TRUE;
		if(pMem->bGroupNo >= pDlog->head.lItemNum)
			return TRUE;
		if(!CheckDataLogEvent( pHandle,&lPos,&rEvent))	// 00.10.5 K.Konomi イベントを受け付ける位置以外は入力禁止（ブザーのため）
			return TRUE;
		*lRet = 1;
		return TRUE;		// 入力は受け付ける時
	}

// 2004-04-07	最新中央表示対応
	int nAdd = 0;
	pMem->nCursorSearch=0;							// [NSV6]ｶｰｿﾙｻｰﾁﾌﾗｸﾞ

	//	書き込み実施
	switch(wParam){
		case IPPI_EVENT_MOUSE_OFF:					//	マウスOFF
			break;
		case IPPI_EVENT_SENDCMD:
		case IPPI_EVENT_MOUSE_ON:
			if(pDlog == NULL) break;
			if( pMem->bDispData ){
				if( pMem->pSaveData.fTime == NULL ){
#ifndef _LINUX /*OS-9未作成*/
					LoadSaveData( pHandle );
#endif
					return TRUE;
				}
				pItemR = &pMem->pSaveData;
			}else{
				if(pMem->bGroupNo >= pDlog->head.lItemNum)	// 2000.2.17
					break;
				//pItemR = &pDlog->pItemR[pMem->bGroupNo];
				//=================================================================================
				//  [NSV3 Porting] : address fetching from datalog shared memory
				//=================================================================================
				pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]
			}

			/*todo 2. 2008.05.28 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善*/
			//pItem = &pDlog->pItem[pMem->bGroupNo];
			pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
			if (NULL == pItem) {
				break;
			}

			/*時間軸ｽｹｰﾙから点数を取得する*/
			if (IsGraph4StopLogOpt(pHandle)) {
				wDivision = GetTimeAxisScaleDivision(pItem, pItemR, pMem->lDispTime);
			}
			else {
				wDivision = pMem->lggrad[0].wDivision;
			}

			if( wParam == IPPI_EVENT_SENDCMD ){
				short nCmd = *( ( short* )lParam );
				switch( nCmd ){
				case IPPI_EVENT_SENDCMD_DATALOG_PAUSE:
					iEvent = 5;
					bFromParts = TRUE;
					break;
				case IPPI_EVENT_SENDCMD_DATALOG_LOAD:
					iEvent = 7;
					bFromParts = TRUE;
					break;
				case IPPI_EVENT_SENDCMD_DATALOG_CURSORUP:
					iEvent = 14;
					bFromParts = TRUE;
					break;
				case IPPI_EVENT_SENDCMD_DATALOG_CURSORDOWN:
					iEvent = 15;
					bFromParts = TRUE;
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_LEFT:
					// マルチファンクション不具合035修正 2007.04.27 zhangling →
					if( pMem->nDirection == 2 ){
						iEvent = 12;
						bFromParts = TRUE;
					}else if( pMem->nDirection == 3 ){
						iEvent = 13;
						bFromParts = TRUE;
					}

					bFromParts = TRUE;
					if ( wParam != 0 ) {
						bFromParts = FALSE;
					}
					// マルチファンクション不具合035修正 2007.04.27 zhangling ←
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_RIGHT:
					// マルチファンクション不具合035修正 2007.04.27 zhangling →
					if( pMem->nDirection == 2 ){
						iEvent = 13;
						bFromParts = TRUE;
					}else if( pMem->nDirection == 3 ){
						iEvent = 12;
						bFromParts = TRUE;
					}

					bFromParts = TRUE;
					if ( wParam != 0 ) {
						bFromParts = FALSE;
					}
					// マルチファンクション不具合035修正 2007.04.27 zhangling ←
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_UP:
					// マルチファンクション不具合035修正 2007.04.27 zhangling →
					if( pMem->nDirection == 0 ){
						iEvent = 13;	// CB/6不具合修正　[MF]部品スクロールの動作が設定と逆になっている
					}else if( pMem->nDirection == 1 ){
						iEvent = 12;	// CB/6不具合修正　[MF]部品スクロールの動作が設定と逆になっている
					}

					bFromParts = TRUE;
					if ( wParam != 0 ) {
						bFromParts = FALSE;
					}
					// マルチファンクション不具合035修正 2007.04.27 zhangling ←
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_DOWN:
					// マルチファンクション不具合035修正 2007.04.27 zhangling →
					if( pMem->nDirection == 1 ){
						iEvent = 13;	// CB/6不具合修正　[MF]部品スクロールの動作が設定と逆になっている
					}else if( pMem->nDirection == 0 ){
						iEvent = 12;	// CB/6不具合修正　[MF]部品スクロールの動作が設定と逆になっている
					}

					bFromParts = TRUE;
					if ( wParam != 0 ) {
						bFromParts = FALSE;
					}
					// マルチファンクション不具合035修正 2007.04.27 zhangling ←
					break;
				default:
					iEvent = -1;
					printf("Datalog EventParts 未サポート(nCmd=%d)\n",nCmd);
					break;
				}				
			}else{
				iEvent = CheckDataLogEvent( pHandle,&lPos,&rEvent);
			}
			switch(iEvent){
				case 0:
					if( pMem->bDispData ){		// 2000.2.10 Bugfix
#ifndef _LINUX /*OS-9未作成*/
						if( pMem->pSaveData.fTime == NULL )
							LoadSaveData( pHandle );
#endif
					}
					break;
				case 1:			/* restart button */
					if( pMem->bDispData ) return TRUE;

//	2004-04-16	タイミング入力の時は、違うフラグを見るようにする
					//pItem = &pDlog->pItem[pMem->bGroupNo];
					//=================================================================================
					//  [NSV3 Porting] : address fetching from datalog shared memory
					//=================================================================================
					pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
					if(pItem->nTimingInput == 1){
						if(pItemR==NULL || pItemR->nLastTiming) break;
					}else{
						if(pItemR==NULL || !pItemR->nStop) break;
					}

					if(pMem->nRestartConfirm){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_START) != 1) break;
					}

// 2004-04-07	Ver6 タイミング入力対応
//					pItem = &pDlog->pItem[pMem->bGroupNo];
					if(pItem->nTimingInput){
// 2004-07-02	タイミング入力設定時のアイコン操作での動作がおかしい件修正
//						IPSSAccessTrendData(pHandle, 5, pMem->bGroupNo);
						IPSSAccessTrendData(pHandle, 7, pMem->bGroupNo);
					}else{
						IPSSAccessTrendData(pHandle,3,pMem->bGroupNo);
					}

					pMem->nChanged = 1;
					pMem->nDrawAll = 1;

// 2004-04-06	Ver6　読み出したCSVのみ表示対応
					if(pMem->DlogCsv.nDataRead == CSV_MODE_TIME){
// 2004-05-31	開始時にCSVのみ表示を元に戻す仕様は削除
//						pMem->DlogCsv.nDataRead = 0;
					}else if(pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME){	// 2004-04-19	条件追加
						pMem->DlogCsv.nDataRead = CSV_MODE_SYNC;
					}

					IPSSReadAndDraw(pHandle);
					break;
				case 2:			/* stop button */
					if( pMem->bDispData ) return TRUE;

//	2004-04-16	タイミング入力の時は、違うフラグを見るようにする
					pItem = &pDlog->pItem[pMem->bGroupNo];
					//=================================================================================
					//  [NSV3 Porting] : address fetching from datalog shared memory
					//=================================================================================
					pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
					if(pItem->nTimingInput == 1){
						if(pItemR==NULL || !pItemR->nLastTiming) break;
					}else{
						if(pItemR==NULL || pItemR->nStop) break;
					}

					if(pMem->nStopConfirm){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_STOP) != 1) break;
					}

// 2004-04-07	Ver6 タイミング入力対応
//					pItem = &pDlog->pItem[pMem->bGroupNo];
					if(pItem->nTimingInput){
// 2004-07-02	タイミング入力設定時のアイコン操作での動作がおかしい件修正
//						IPSSAccessTrendData(pHandle, 6, pMem->bGroupNo);
						IPSSAccessTrendData(pHandle, 8, pMem->bGroupNo);
					}else{
						IPSSAccessTrendData(pHandle,2,pMem->bGroupNo);
					}

					pMem->nChanged = 1;
					pMem->nDrawAll = 1;
					IPSSReadAndDraw(pHandle);
					break;
				case 3:			/* clear button */
					/* not used */
					break;
				case 4:			/* log clear button */
					if( pMem->bDispData ) return TRUE;
					if(pMem->nLogClrConfirm){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_CLEAR) != 1) break;
					}
					IPSSAccessTrendData(pHandle,1,pMem->bGroupNo);
				//	pItem = &pDlog->pItem[pMem->bGroupNo];
					//=================================================================================
					//  [NSV3 Porting] : address fetching from datalog shared memory
					//=================================================================================
					pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
					/* NSV6:重ねデータがクリアされたらログデータ無しの表示処理の準備をする */
					if( pMem->DlogCsv.nDataRead == CSV_MODE_SYNC ){
						if( pMem->DlogCsv.lLogCnt > 0 ){
							if((pItem->nTimingInput == 1 && pItemR->nLastTiming == 0) || pItemR->nStop == 1){	// 2004-04-19	条件追加
								// 補正された時間を元に戻す		2004-04-19
								time_t tmTop = pMem->DlogCsv.pSaveTime[0];
								for(int i=0 ; i<pMem->DlogCsv.lLogCnt ; i++ ){
									pMem->DlogCsv.pSaveTime[i] = pMem->tmCsvOldTime + (pMem->DlogCsv.pSaveTime[i] - tmTop);
								}
								pMem->tmDispNew = pMem->DlogCsv.pSaveTime[0];
								pMem->tmPaused  = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];
								pMem->DlogCsv.nDataRead = CSV_MODE_NOTIME;
							}
						}
					}
					break;
				case 5:			/* pause button */
					if( pMem->bDispData ) return TRUE;
					if(!bFromParts && pMem->nPauseConfirm){
						if(IPSSMsbYesNoID(pHandle, (!pMem->nPaused)? IDS_DO_PAUSE:IDS_DO_DELETE2) != 1) break;
					}
#ifdef	_WIN32_WCE	// SAKAUE_2000_07_29 Ver.3 [CEソースの方が新しいのではないか疑問]
//	2000.4.13
					switch(pMem->nPaused){
					case 0:
						pMem->nPaused = 1;
						break;
					case 1:{

#ifdef _WIN32_WCE
						time_t tmTemp;
						time(&tmTemp);
						memcpy(&pMem->tmPaused,&tmTemp,sizeof(time_t));
#else
						time(&pMem->tmPaused);
#endif
						pMem->nPaused = 0;
						break;
						   }
					}
#else
					if(!pMem->nPaused)		// 2000.2.10 Pause 開始時間
						set_pause_time( pHandle, pMem );	/* NSV6:ポーズ時刻設定 */

					pMem->nPaused = 1-pMem->nPaused;
#endif
					pMem->nChanged = 1;
//#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3 [CEソースのヘッダを修正後に復活させる]
					pMem->nDrawAll = 1;
//#endif
					IPSSReadAndDraw(pHandle);
					break;
				case 6:			/* save button */
					if( pMem->bDispData ) return TRUE;
					if(pMem->nFileConfirm){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_SAVE) != 1) break;
					}
					nRet = IPSSAccessTrendData(pHandle,4,pMem->bGroupNo);
					IPSSMsbContinueID(pHandle,(nRet==0)? IDS_MSG_COMPLETE:IDS_MSG_SAVEERROR);
					break;
				case 7:			/* NSV6:load button */
					if( pMem->bDispData ) return TRUE;
					if( pMem->pOption == NULL ){ break; }

					if( bFromParts ){
						pCtrlInfo = ( PIPPI_DATALOGCTRL_INFO )lParam;

						nInputDataOnGraph	= pCtrlInfo->nInputDataOnGraph;
						rEvent.Xmin			= static_cast<short>( pCtrlInfo->rPartsRect.left );
						rEvent.Ymin			= static_cast<short>( pCtrlInfo->rPartsRect.top );
						rEvent.Xmax			= static_cast<short>( pCtrlInfo->rPartsRect.right );
						rEvent.Ymax			= static_cast<short>( pCtrlInfo->rPartsRect.bottom );
					}else{
						nInputDataOnGraph	= pMem->pOption->nInputDataOnGraph;
					}

					rPopup.left			= rEvent.Xmin;
					rPopup.top			= rEvent.Ymin;
					rPopup.right		= rEvent.Xmax;
					rPopup.bottom		= rEvent.Ymax;

					
					/* 停止中で無ければ停止要求メッセージを表示する */
					//=================================================================================
					//  [NSV3 Porting] : address fetching from datalog shared memory
					//=================================================================================
					//pItem = &pDlog->pItem[pMem->bGroupNo];
					pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
					if(pItem->nTimingInput == 1){
//						if(pItemR && pItemR->nLastTiming){		// 過去読み時も停止する必要があるならこちら
						if(pItemR && pItemR->nLastTiming && (nInputDataOnGraph != 0)){	// 重ねのみ停止ならこちら
							IPSSMsbContinueID(pHandle, IDS_STOP_REQEST);
							break;
						}
					}else{
//						if(pItemR && !pItemR->nStop){		// 過去読み時も停止する必要があるならこちら
						if(pItemR && !pItemR->nStop && (nInputDataOnGraph != 0)){	// 重ねのみ停止ならこちら
							IPSSMsbContinueID(pHandle, IDS_STOP_REQEST);
							break;
						}
					}

// 2004-06-04	リングしていて読めないときはメッセージを出す
					/* リングしていて重ね合わせありの場合は読み出さない */
					if( pItemR && pItemR->nRinged && nInputDataOnGraph){
						IPSSMsbContinueID(pHandle, IDS_CLEAR_REQUEST);
						break;
					}

					/* ＣＳＶの選択と読出し */
					//=================================================================================
					//  [NSV3 Porting] : address fetching from datalog shared memory
					//=================================================================================
					//pItem = &pDlog->pItem[pMem->bGroupNo];
					pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
					if( pItem && pItem->pFileName ){
						/* 読み出すデータを選択する */
						rPopup.left   = rEvent.Xmin;
						rPopup.top    = rEvent.Ymin;
						rPopup.right  = rEvent.Xmax;
						rPopup.bottom = rEvent.Ymax;
						nRet = IPSSTrendLoadCsv( pHandle, pMem->bGroupNo,
												  nInputDataOnGraph,
												  &rPopup, pItem->pFileName,
												  szSelectFile, (void *)&pMem->DlogCsv );
						if( nRet > 0 ){

// 2004-04-08	Ver6　読み出したCSVのみ表示対応
							/* CSVのみ表示する場合は表示位置を最新の位置に移動させる */
							if(pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME || pMem->DlogCsv.nDataRead == CSV_MODE_TIME){
								pMem->tmDispNew = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];
							}

							pMem->tmCsvOldTime = pMem->DlogCsv.pSaveTime[0];		// 読み出した時の先頭時間を保持する	2004-04-19
							
							/* ファイルが選されて読み出し状態とする */

							/* ログしていない場合は表示時刻をセットする */
							if( pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME ){
								if( pMem->DlogCsv.lLogCnt > 0 ){
									// 重ね表示で読み出したときにログデータが存在しないとき
// 2004-04-08	Ver6　読み出したCSVのみ表示対応		以下2行は必要なさげ・・・。とりあえず上を削除
//									pMem->tmDispNew = pMem->DlogCsv.pSaveTime[0];
									pMem->tmPaused  = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];

// 2004-06-16	処理が足りない
									if((pItem->nTimingInput == 1 && pItemR->nLastTiming == 0) || pItemR->nStop == 1){	// 2004-04-19	条件追加
										// 補正された時間を元に戻す		2004-04-19
										time_t tmTop = pMem->DlogCsv.pSaveTime[0];
										for(int i=0 ; i<pMem->DlogCsv.lLogCnt ; i++ ){
											pMem->DlogCsv.pSaveTime[i] = pMem->tmCsvOldTime + (pMem->DlogCsv.pSaveTime[i] - tmTop);
										}
										pMem->tmDispNew = pMem->DlogCsv.pSaveTime[0];
										pMem->tmPaused  = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];
										pMem->tmDispOld = pMem->DlogCsv.pSaveTime[0];
									}

								}
							}
							/* 重ね合わせ表示の場合 */
							else if( pMem->DlogCsv.nDataRead == CSV_MODE_SYNC ){
								;
							}
							/* NSV6 CSV再読み込み対策 2004.06.17 start */
							/* ﾍﾞｰｽ画面上の部品の場合,読み出したCSV情報を登録する */
							if( !IPSSGetPartsInMaster( pHandle ) ){
WCHAR szBuf[STRING_MAX_CHAR];
#ifdef _LINUX
								MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"/", -1, szBuf, sizeof(szBuf)/sizeof(WCHAR) );
#else
								MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"\\", -1, szBuf, sizeof(szBuf)/sizeof(WCHAR) );
#endif
								wcscpy( szFindFile, (WCHAR*)pItem->pFileName );
								wcscat( szFindFile, szBuf );
								wcscat( szFindFile, szSelectFile );
								IPSSSetCSVInfo( pHandle, IPSSGetMyID( pHandle ), szFindFile );
							}							
							/* NSV6 CSV再読み込み対策 2004.06.17 end */
						}else if( nRet==-11 ){
							if( bFromParts ){
								*lRet = -1;
							}
							break;
						}else if( nRet==-10 ){	// 何も選択しなかった
							if( bFromParts ){
								*lRet = -1;
							}
							break;
						}else{
							/* クリアする */
							pMem->DlogCsv.nDataRead = 0;
							/* NSV6 CSV再読み込み対策 2004.06.17 start */
							/* CSV情報を削除する */
							if( ( nRet == 0 ) && ( !IPSSGetPartsInMaster( pHandle ) ) ){
								IPSSSetCSVInfo( pHandle, IPSSGetMyID( pHandle ), NULL );								
							}
							/* NSV6 CSV再読み込み対策 2004.06.17 end */
							/* 未選択(-10)以外は読出し失敗とする */
							if( (nRet<0) && (nRet!=-10) ){
								IPSSMsbContinueID(pHandle,IDS_MSG_LOADERROR);
								if( bFromParts ){		//  外部制御で異常の場合、異常リターンにする
									*lRet = -1;
								}
							}
						}
					}
					pMem->nChanged = 1;
					pMem->nDrawAll = 1;
					IPSSReadAndDraw(pHandle);
					break;
				/********************************************************************/
				/*	1scale old														*/
				/********************************************************************/
				case 10:
					if(pMem->fScale==1.0) break;
					if(pMem->nPauseConfirm && !pMem->nPaused){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_PAUSE) != 1) break;
					}
					if(!pMem->nPaused){		// 2000.2.10 Pause 開始時間
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
						time_t tmTemp;
						time(&tmTemp);
						memcpy(&pMem->tmPaused,&tmTemp,sizeof(time_t));
#else
						set_pause_time( pHandle, pMem );	/* NSV6:ポーズ時刻設定 */
#endif
					}

					///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
					tmDispNewOrg = pMem->tmDispNew;

					/*todo 2. 2008.05.28 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善*/
					/*ｵﾌﾟｼｮﾝありの場合、基準をﾛｸﾞﾃﾞｰﾀにする*/
					if (IsGraph4StopLogOpt(pHandle)) {
						long	lDispNow = -1, lDispHead = -1, lDataPos = 0;
						long	lNextNow = -1, lNextHead = -1;
TRENDDRAW_DEBUG_TRACE("\n*** EventParts iEvent[%d] ***: 1 Scale old START!!\n", iEvent);
						/*移動量設定*/
						lTime = 1;
						/*一時停止ﾌﾗｸﾞON*/
						pMem->nPaused = 1;
						/*再描画実行*/
						pMem->nChanged = 1;
						pMem->nDrawAll = 1;
						/*CSVのみ表示対応*/
						if(pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME || pMem->DlogCsv.nDataRead == CSV_MODE_TIME){
							/*今の表示最新ﾛｸﾞ位置取得*/
							if (!GetLogDataPosByDateTimeFromCsv((pMem->DlogCsv.lLogCnt - 1), pMem->tmDispNew, &pMem->DlogCsv, &lDispNow)) {
								/*見つからなければﾛｸﾞ最新位置*/
								lDispNow = pMem->DlogCsv.lLogCnt - 1;
							}
							if (0 < wDivision) {
								/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
								if (!GetEffectiveLogDataPosFromCsv((lDispNow - 1), wDivision, &pMem->DlogCsv, &lDispHead)) {
									if (0 > lDispHead) {
										/*見つからなければｴﾗｰとして処理しない*/
										break;
									}
								}
							}
							else {
								lDispHead = lDispNow;
							}
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = pMem->DlogCsv.pSaveTime[lDispHead];
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = pMem->DlogCsv.pSaveTime[lDispNow];
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
							/*ﾃﾞｰﾀ範囲ﾁｪｯｸ*/
							if (0 == lDispHead) {
								/*表示最古日時ﾃﾞｰﾀがﾛｸﾞ最古ﾃﾞｰﾀなら無処理*/
								break;
							}
							/*表示最古ﾛｸﾞ位置から1つ過去のﾛｸﾞ位置を取得*/
							if (!GetEffectiveLogDataPosFromCsv((lDispHead - 1), 1, &pMem->DlogCsv, &lNextHead)) {
								/*見つからなければｴﾗｰとして処理しない*/
								break;
							}
							if (0 < wDivision) {
								/*表示最新ﾛｸﾞ位置取得(表示最古ﾛｸﾞ位置から有効点数分)*/
								if (!GetEffectiveLogDataPosUpperFromCsv((lNextHead + 1), wDivision, (pMem->DlogCsv.lLogCnt - 1), &pMem->DlogCsv, &lNextNow)) {
									/*見つからなければｴﾗｰとして処理しない*/
									break;
								}
							}
							else {
								lNextNow = lNextHead;
							}
							/*次回表示日時取得*/
							pMem->tmDispNew = pMem->DlogCsv.pSaveTime[lNextNow];
							pMem->lDispNow = lNextNow;
							pMem->lDispHead = lNextHead;
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = pMem->DlogCsv.pSaveTime[lNextHead];
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = pMem->DlogCsv.pSaveTime[lNextNow];
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
						}
						else {
							/*今の表示最新ﾛｸﾞ位置取得*/
							lDispNow = pMem->lDispNow;
							if (0 < wDivision) {
								/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
								lDispHead = pMem->lDispHead;
							}
							else {
								lDispHead = lDispNow;
							}
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead];			//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispNow];			//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
							/*最古ﾃﾞｰﾀ位置取得*/
							lDataPos = GetOldEffectiveLogDataPos(pMem->lPausePos, pItem, pItemR);
							if (0 > lDataPos) {
								break;
							}
							/*ﾃﾞｰﾀ範囲ﾁｪｯｸ*/
							if (lDataPos == lDispHead) {
								/*表示最古日時ﾃﾞｰﾀがﾛｸﾞ最古ﾃﾞｰﾀなら無処理*/
								break;
							}
							/*表示日時ﾁｪｯｸ*/
							//=================================================================================
							//  [NSV3 Porting] : address fetching from datalog shared memory
							//=================================================================================
							if (((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDataPos] >= pMem->tmDispNew) {			//[NSV3 Porting]
								/*表示最古日時ﾃﾞｰﾀがﾛｸﾞ最古ﾃﾞｰﾀ以前なら位置変更*/
								lDispHead = lDataPos;
								lNextHead = lDataPos;
								lTime = 0;
							}
							else {
								/*表示最古ﾛｸﾞ位置から1つ過去のﾛｸﾞ位置を取得*/
								if (!GetEffectiveLogDataPos((lDispHead - 1), 1, pItem, pItemR, &lNextHead)) {
									/*見つからなければｴﾗｰとして処理しない*/
									break;
								}
							}
							if (0 < wDivision) {
								/*表示日時ﾁｪｯｸ*/
								//=================================================================================
								//  [NSV3 Porting] : address fetching from datalog shared memory
								//=================================================================================
								if (((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextHead] > pMem->tmDispNew) {			//[NSV3 Porting]
									/*表示日時が未来になる場合は、最古ﾛｸﾞ位置に変更*/
									lNextHead = lDataPos;
									lTime = 0;
								}
								/*表示最新ﾛｸﾞ位置取得(表示最古ﾛｸﾞ位置から有効点数分)*/
								if (!GetEffectiveLogDataPosUpper((lNextHead + 1), wDivision, pMem->lPausePos, pItem, pItemR, &lNextNow)) {
									/*見つからなければｴﾗｰとして処理しない*/
									break;
								}
							}
							else {
								lNextNow = lNextHead;
							}
							/*次回表示日時取得*/
							pMem->tmDispNew = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextNow];
							pMem->lDispNow = lNextNow;
							pMem->lDispHead = lNextHead;
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextHead];			//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextNow];			//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
						}
TRENDDRAW_DEBUG_TRACE("*** EventParts iEvent[%d] ***: 1 Scale old END!!\n", iEvent);
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						if( tmDispNewOrg != pMem->tmDispNew ){
							pMem->nCursorSearch = 5;
							pMem->lScrollValue = lTime;
						}
					}
					else {
						lTime = pMem->lDispTime / pMem->lggrad[0].wDivision;
						///NSV6 msec対応
						///ｽｸﾛｰﾙ時間が1秒未満の場合,1秒ｽｸﾛｰﾙするようにする
						if( lTime == 0 ){ lTime = 1; }
						/*既存は基準が時間軸ｽｹｰﾙ*/
						if(pMem->tmDispNew-lTime < pMem->tmDataOld+pMem->lDispTime)
							pMem->tmDispNew = pMem->tmDataOld+pMem->lDispTime;
						else
							pMem->tmDispNew -= lTime;
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						if( tmDispNewOrg != pMem->tmDispNew ){
							pMem->nCursorSearch = 5;
							pMem->lScrollValue = tmDispNewOrg - pMem->tmDispNew;
						}
						pMem->nPaused = 1;
						pMem->nChanged = 1;
//#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3 [CEソースのヘッダを修正後に復活させる]
						pMem->nDrawAll = 1;
//#endif
					}
					IPSSReadAndDraw(pHandle);
					break;
				/********************************************************************/
				/*	1scale new														*/
				/********************************************************************/
				case 11:
					if(pMem->fScale==1.0) break;
					if(pMem->nPauseConfirm && !pMem->nPaused){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_PAUSE) != 1) break;
					}
					if(!pMem->nPaused){		// 2000.2.10 Pause 開始時間
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3 
						time_t tmTemp;
						time(&tmTemp);
						memcpy(&pMem->tmPaused,&tmTemp,sizeof(time_t));
#else
						set_pause_time( pHandle, pMem );	/* NSV6:ポーズ時刻設定 */
#endif
					}
					
					///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
					tmDispNewOrg = pMem->tmDispNew;

					/*todo 2. 2008.05.28 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善*/
					/*ｵﾌﾟｼｮﾝありの場合、基準をﾛｸﾞﾃﾞｰﾀにする*/
					if (IsGraph4StopLogOpt(pHandle)) {
						long	lDispNow = -1, lDispHead = -1, lDataPos = 0;
						long	lNextNow = -1, lNextHead = -1;
						time_t	tmDispMax;
						/*移動量設定*/
						lTime = 1;
						/*一時停止ﾌﾗｸﾞON*/
						pMem->nPaused = 1;
						/*再描画実行*/
						pMem->nChanged = 1;
						pMem->nDrawAll = 1;
						/*CSVのみ表示対応*/
						if(pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME || pMem->DlogCsv.nDataRead == CSV_MODE_TIME){
							/*CSVのみ表示or重ね表示でログデータがない場合はデータ最新時刻まで表示することが可能*/
							tmDispMax = pMem->tmDataNew;
							/*現在表示日時ﾁｪｯｸ*/
							if (tmDispMax > pMem->tmDispNew) {
								/*今の表示最新ﾛｸﾞ位置取得*/
								if (!GetLogDataPosByDateTimeFromCsv((pMem->DlogCsv.lLogCnt - 1), pMem->tmDispNew, &pMem->DlogCsv, &lDispNow)) {
									/*見つからなければﾛｸﾞ最新位置*/
									lDispNow = pMem->DlogCsv.lLogCnt - 1;
								}
								if (0 < wDivision) {
									/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
									if (!GetEffectiveLogDataPosFromCsv((lDispNow - 1), wDivision, &pMem->DlogCsv, &lDispHead)) {
										if (0 > lDispHead) {
											/*見つからなければｴﾗｰとして処理しない*/
											break;
										}
									}
								}
								else {
									lDispHead = lDispNow;
								}
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = pMem->DlogCsv.pSaveTime[lDispHead];
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = pMem->DlogCsv.pSaveTime[lDispNow];
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
								/*ﾃﾞｰﾀ範囲ﾁｪｯｸ*/
								if ((pMem->DlogCsv.lLogCnt - 1) == lDispNow) {
									/*表示最新ﾃﾞｰﾀが表示可能最新ﾃﾞｰﾀなら無処理*/
									break;
								}
								/*表示最新ﾛｸﾞ位置から1つ未来のﾛｸﾞ位置を取得*/
								if (!GetEffectiveLogDataPosUpperFromCsv((lDispNow + 1), 1, (pMem->DlogCsv.lLogCnt - 1), &pMem->DlogCsv, &lNextNow)) {
									/*見つからなければｴﾗｰとして処理しない*/
									break;
								}
								if (0 < wDivision) {
									/*次の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
									if (!GetEffectiveLogDataPosFromCsv((lNextNow - 1), wDivision, &pMem->DlogCsv, &lNextHead)) {
										/*見つからなければｴﾗｰとして処理しない*/
										break;
									}
								}
								else {
									lNextHead = lNextNow;
								}
								/*次回表示日時取得*/
								pMem->tmDispNew = pMem->DlogCsv.pSaveTime[lNextNow];
								pMem->lDispNow = lNextNow;
								pMem->lDispHead = lNextHead;
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = pMem->DlogCsv.pSaveTime[lNextHead];
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = pMem->DlogCsv.pSaveTime[lNextNow];
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
							}
							else {
								/*既に最大表示なので終了*/
								break;
							}
						}
						else {
							/*上記以外の場合はポーズ時間(＋未来時間)まで表示することができる*/
							tmDispMax = pMem->tmPaused;
							/*現在表示日時ﾁｪｯｸ*/
							if (tmDispMax > pMem->tmDispNew) {
								/*今の表示最新ﾛｸﾞ位置取得*/
								lDispNow = pMem->lDispNow;
								if (0 < wDivision) {
									/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
									lDispHead = pMem->lDispHead;
								}
								else {
									lDispHead = lDispNow;
								}
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead];			//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispNow];			//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
								/*ﾃﾞｰﾀ範囲ﾁｪｯｸ*/
								if (pMem->lPausePos == lDispNow) {
									/*表示最新ﾃﾞｰﾀが表示可能最新ﾃﾞｰﾀなら無処理*/
									break;
								}
								/*表示最新ﾛｸﾞ位置から1つ未来のﾛｸﾞ位置を取得*/
								if (!GetEffectiveLogDataPosUpper((lDispNow + 1), 1, pMem->lPausePos, pItem, pItemR, &lNextNow)) {
									/*見つからなければｴﾗｰとして処理しない*/
									break;
								}
								if (0 < wDivision) {
									/*次の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
									if (!GetEffectiveLogDataPos((lNextNow - 1), wDivision, pItem, pItemR, &lNextHead)) {
										/*見つからなければｴﾗｰとして処理しない*/
										break;
									}
								}
								else {
									lNextHead = lNextNow;
								}
								/*次回表示日時取得*/
								//=================================================================================
								//  [NSV3 Porting] : address fetching from datalog shared memory
								//=================================================================================
								pMem->tmDispNew = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextNow];			//[NSV3 Porting]
								pMem->lDispNow = lNextNow;
								pMem->lDispHead = lNextHead;
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextHead];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextNow];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
							}
							else {
								/*今の表示最新ﾛｸﾞ位置取得*/
								lDispNow = pMem->lDispNow;
								if (0 < wDivision) {
									/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
									lDispHead = pMem->lDispHead;
								}
								else {
									lDispHead = lDispNow;
								}
								/*最古ﾃﾞｰﾀ位置取得*/
								lDataPos = GetOldEffectiveLogDataPos(pMem->lPausePos, pItem, pItemR);
								if (0 > lDataPos) {
									break;
								}
								/*ﾃﾞｰﾀ範囲ﾁｪｯｸ*/
								if (lDataPos == lDispHead) {
									/*表示最古日時ﾃﾞｰﾀがﾛｸﾞ最古ﾃﾞｰﾀなら無処理*/
									break;
								}
								/*表示日時ﾁｪｯｸ*/
								//=================================================================================
								//  [NSV3 Porting] : address fetching from datalog shared memory
								//=================================================================================
								if (((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDataPos] >= pMem->tmDispNew) {				//[NSV3 Porting]
									/*表示最古日時ﾃﾞｰﾀがﾛｸﾞ最古ﾃﾞｰﾀ以前なら位置変更*/
									pMem->tmDispNew = tmDispMax;
									pMem->lDispNow = pMem->lPausePos;
									pMem->lDispHead = lDataPos;
									/*既に最大表示なので終了*/
									lTime = 0;
								}
								else {
									break;
								}
							}
						}
TRENDDRAW_DEBUG_TRACE("*** EventParts iEvent[%d] ***: 1 Scale new END!!\n", iEvent);
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						if( tmDispNewOrg != pMem->tmDispNew ){
							pMem->nCursorSearch = 6;
							pMem->lScrollValue = lTime;
						}
					}
					else {
						lTime = pMem->lDispTime / pMem->lggrad[0].wDivision;
						///NSV6 msec対応
						///ｽｸﾛｰﾙ時間が1秒未満の場合,1秒ｽｸﾛｰﾙするようにする
						if( lTime == 0 ){ lTime = 1; }
// 2004-04-07	最新中央表示対応
						if(pMem->DlogCsv.nDataRead == CSV_MODE_TIME || pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME){
						// CSVのみ表示or重ね表示でログデータがない場合はデータ最新時刻まで表示することが可能
							if(pMem->tmDispNew+lTime > pMem->tmDataNew){	// データ最新時刻まで
								pMem->tmDispNew = pMem->tmDataNew;
							}else{
								pMem->tmDispNew += lTime;
							}
						}else{
						// 上記以外の場合はポーズ時間(＋未来時間)まで表示することができる
							if(pMem->pOption && pMem->pOption->nEndScroll == 1){
								nAdd = (pMem->lDispTime + 1) / 2;
							}
							if(pMem->tmDispNew+lTime > pMem->tmPaused + nAdd){	// 2000.2.10 Pause時刻まで
								pMem->tmDispNew = pMem->tmPaused + nAdd;
							}else{
								pMem->tmDispNew += lTime;
							}
						}
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						if( tmDispNewOrg != pMem->tmDispNew ){
							pMem->nCursorSearch = 6;
							pMem->lScrollValue = pMem->tmDispNew - tmDispNewOrg;
						}
						pMem->nPaused = 1;
						pMem->nChanged = 1;
//#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3 [CEソースのヘッダを修正後に復活させる]
						pMem->nDrawAll = 1;
//#endif
					}
					IPSSReadAndDraw(pHandle);
					break;
				/********************************************************************/
				/*	multi-scale old													*/
				/********************************************************************/
				case 12:
					if(pMem->fScale==1.0) break;
					if(!bFromParts && pMem->nPauseConfirm && !pMem->nPaused){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_PAUSE) != 1) break;
					}
					if(!pMem->nPaused){		// 2000.2.10 Pause 開始時間
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
						time_t tmTemp;
						time(&tmTemp);
						memcpy(&pMem->tmPaused,&tmTemp,sizeof(time_t));
#else
						set_pause_time( pHandle, pMem );	/* NSV6:ポーズ時刻設定 */
#endif
					}

					// マルチファンクション不具合039修正 2007.04.27 zhangling →
					if ( wParam != 0 ) {
						bFromParts = TRUE;
					}

					/*todo 2. 2008.05.28 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善*/
					/*ｵﾌﾟｼｮﾝありの場合、基準をﾛｸﾞﾃﾞｰﾀにする*/
					if (IsGraph4StopLogOpt(pHandle)) {
						long	lDispNow = -1, lDispHead = -1, lDataPos = 0;
						long	lNextNow = -1, lNextHead = -1;
						/*一時停止ﾌﾗｸﾞON*/
						pMem->nPaused = 1;
						/*再描画実行*/
						pMem->nChanged = 1;
						pMem->nDrawAll = 1;
						/*指定移動量取得*/
						if (bFromParts) {
							pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
							if (pScrollInfo->wType == 0) {
								lTime = wDivision;
							}else if( pScrollInfo->wType == 1 ){
								lTime =wDivision / 2;
							}else{
								lTime = pScrollInfo->wValue;
							}
						}else{
							if(pMem->nScrollValue == 0){
								lTime = wDivision;
							}else if(pMem->nScrollValue == 1){
								lTime = wDivision / 2;
							}else{
								lTime = pMem->nScrollRange;
							}
						}
						/* NSV6 ｽｸﾛｰﾙ時間が1秒未満の場合,1秒ｽｸﾛｰﾙするようにする */
						if (lTime == 0 ){ lTime = 1; }
TRENDDRAW_DEBUG_TRACE("\n*** EventParts iEvent[%d] ***: *** Multi scale old START!! *** ---> lTime[%d]\n", iEvent, lTime);
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						tmDispNewOrg = pMem->tmDispNew;
						/*CSVのみ表示対応*/
						if(pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME || pMem->DlogCsv.nDataRead == CSV_MODE_TIME){
							/*今の表示最新ﾛｸﾞ位置取得*/
							if (!GetLogDataPosByDateTimeFromCsv((pMem->DlogCsv.lLogCnt - 1), pMem->tmDispNew, &pMem->DlogCsv, &lDispNow)) {
								/*見つからなければﾛｸﾞ最新位置*/
								lDispNow = pMem->DlogCsv.lLogCnt - 1;
							}
							if (0 < wDivision) {
								/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
								if (!GetEffectiveLogDataPosFromCsv((lDispNow - 1), wDivision, &pMem->DlogCsv, &lDispHead)) {
									if (0 > lDispHead) {
										/*見つからなければｴﾗｰとして処理しない*/
										break;
									}
								}
							}
							else {
								lDispHead = lDispNow;
							}
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = pMem->DlogCsv.pSaveTime[lDispHead];
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = pMem->DlogCsv.pSaveTime[lDispNow];
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
							/*ﾃﾞｰﾀ範囲ﾁｪｯｸ*/
							if (0 == lDispHead) {
								/*表示最古日時ﾃﾞｰﾀがﾛｸﾞ最古ﾃﾞｰﾀなら無処理*/
								break;
							}
							/*表示最古ﾛｸﾞ位置から指定分過去のﾛｸﾞ位置を取得*/
							if (!GetEffectiveLogDataPosFromCsv((lDispHead - 1), lTime, &pMem->DlogCsv, &lNextHead)) {
								if (0 <= lNextHead) {
									/*有効点数分見つからなかった場合、最後の有効ﾃﾞｰﾀ位置を表示最古ﾃﾞｰﾀとし、*/
									/*そこから表示点数分求めて、表示最新とする								*/
									if (0 < wDivision) {
										if (!GetEffectiveLogDataPosUpperFromCsv((lNextHead + 1), wDivision, (pMem->DlogCsv.lLogCnt - 1), &pMem->DlogCsv, &lNextNow)) {
											/*見つからなければｴﾗｰとして処理しない*/
											break;
										}
									}
									else {
										lNextNow = lNextHead;
									}
								}
								else {
									/*見つからなければｴﾗｰとして処理しない*/
									break;
								}
							}
							else {
								if (0 < wDivision) {
									/*表示最新ﾛｸﾞ位置取得(表示最古ﾛｸﾞ位置から有効点数分)*/
									if (!GetEffectiveLogDataPosUpperFromCsv((lNextHead + 1), wDivision, (pMem->DlogCsv.lLogCnt - 1), &pMem->DlogCsv, &lNextNow)) {
										/*見つからなければｴﾗｰとして処理しない*/
										break;
									}
								}
								else {
									lNextNow = lNextHead;
								}
							}
							/*次回表示日時取得*/
							pMem->tmDispNew = pMem->DlogCsv.pSaveTime[lNextNow];
							pMem->lDispNow = lNextNow;
							pMem->lDispHead = lNextHead;
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = pMem->DlogCsv.pSaveTime[lNextHead];
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = pMem->DlogCsv.pSaveTime[lNextNow];
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
						}
						else {
							/*今の表示最新ﾛｸﾞ位置取得*/
							lDispNow = pMem->lDispNow;
							if (0 < wDivision) {
								/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
								lDispHead = pMem->lDispHead;
							}
							else {
								lDispHead = lDispNow;
							}
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispNow];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
							/*最古ﾃﾞｰﾀ位置取得*/
							lDataPos = GetOldEffectiveLogDataPos(pMem->lPausePos, pItem, pItemR);
							if (0 > lDataPos) {
								break;
							}
							/*ﾃﾞｰﾀ範囲ﾁｪｯｸ*/
							if (lDataPos == lDispHead) {
								/*表示最古日時ﾃﾞｰﾀがﾛｸﾞ最古ﾃﾞｰﾀなら無処理*/
								break;
							}
							/*表示日時ﾁｪｯｸ*/
							//=================================================================================
							//  [NSV3 Porting] : address fetching from datalog shared memory
							//=================================================================================
							if (((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDataPos] >= pMem->tmDispNew) {				//[NSV3 Porting]
								/*表示最古日時ﾃﾞｰﾀがﾛｸﾞ最古ﾃﾞｰﾀ以前なら位置変更*/
								lDispHead = lDataPos;
								lTime = 0;
								if (0 < wDivision) {
									/*表示最新ﾛｸﾞ位置取得(表示最古ﾛｸﾞ位置から有効点数分)*/
									if (!GetEffectiveLogDataPosUpper((lNextHead + 1), wDivision, pMem->lPausePos, pItem, pItemR, &lNextNow)) {
										/*見つからなければｴﾗｰとして処理しない*/
										break;
									}
								}
								else {
									lNextNow = lNextHead;
								}
							}
							else {
								/*表示最古ﾛｸﾞ位置から指定分過去のﾛｸﾞ位置を取得*/
								if (!GetEffectiveLogDataPos((lDispHead - 1), lTime, pItem, pItemR, &lNextHead)) {
									if (0 <= lNextHead) {
										/*表示日時ﾁｪｯｸ*/
										if (((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextHead] > pMem->tmDispNew) {				//[NSV3 Porting]
											/*表示日時が未来になる場合は、最古ﾛｸﾞ位置に変更*/
											lNextHead = lDataPos;
											lTime = 0;
										}
										/*移動量取得*/
										BOOL	bRing = FALSE;
										if (pItemR->nRinged)	{bRing = TRUE;}
										lTime = GetEffectiveLogDataCount(bRing, pItem, pItemR, (lNextHead + 1), lDispHead);
										/*表示最新位置取得*/
										if (0 < wDivision) {
											/*有効点数分見つからなかった場合、最後の有効ﾃﾞｰﾀ位置を表示最古ﾃﾞｰﾀとし、*/
											/*そこから表示点数分求めて、表示最新とする								*/
											if (!GetEffectiveLogDataPosUpper((lNextHead + 1), wDivision, pMem->lPausePos, pItem, pItemR, &lNextNow)) {
												/*見つからなければｴﾗｰとして処理しない*/
												break;
											}
										}
										else {
											lNextNow = lNextHead;
										}
									}
									else {
										/*見つからなければｴﾗｰとして処理しない*/
										break;
									}
								}
								else {
									/*表示日時ﾁｪｯｸ*/
									//=================================================================================
									//  [NSV3 Porting] : address fetching from datalog shared memory
									//=================================================================================
									if (((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextHead] > pMem->tmDispNew) {				//[NSV3 Porting]
										/*表示日時が未来になる場合は、最古ﾛｸﾞ位置に変更*/
										lNextHead = lDataPos;
										lTime = 0;
									}
									if (0 < wDivision) {
										/*表示最新ﾛｸﾞ位置取得(表示最古ﾛｸﾞ位置から有効点数分)*/
										if (!GetEffectiveLogDataPosUpper((lNextHead + 1), wDivision, pMem->lPausePos, pItem, pItemR, &lNextNow)) {
											/*見つからなければｴﾗｰとして処理しない*/
											break;
										}
									}
									else {
										lNextNow = lNextHead;
									}
								}
							}
							/*次回表示日時取得*/
							pMem->tmDispNew = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextNow];				//[NSV3 Porting]
							pMem->lDispNow = lNextNow;
							pMem->lDispHead = lNextHead;
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextHead];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextNow];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
						}
TRENDDRAW_DEBUG_TRACE("*** EventParts iEvent[%d] ***: *** Multi scale old END *** ---> lNextHead[%d] lNextNow[%d]\n", iEvent, lNextHead, lNextNow);
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						if( tmDispNewOrg != pMem->tmDispNew ){
							pMem->nCursorSearch = 5;
							pMem->lScrollValue = lTime;
						}
					}
					else {
						// マルチファンクション不具合039修正 2007.04.27 zhangling ←
						if( bFromParts ){
							pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
							if( pScrollInfo->wType == 0 ){
								lTime = pMem->lDispTime;
							}else if( pScrollInfo->wType == 1 ){
								lTime = pMem->lDispTime/2;
							}else{
								lTime = (pMem->lDispTime/pMem->lggrad[0].wDivision)*pScrollInfo->wValue;
							}
						}else{
							if(pMem->nScrollValue == 0){
								lTime = pMem->lDispTime;
							}else if(pMem->nScrollValue == 1){
								lTime = pMem->lDispTime/2;
							}else{
								lTime = (pMem->lDispTime/pMem->lggrad[0].wDivision)*pMem->nScrollRange;
							}
						}
						/* NSV6 ｽｸﾛｰﾙ時間が1秒未満の場合,1秒ｽｸﾛｰﾙするようにする */
						if( lTime == 0 ){ lTime = 1; }

						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						tmDispNewOrg = pMem->tmDispNew;

						if(pMem->tmDispNew-lTime < pMem->tmDataOld+pMem->lDispTime)
							pMem->tmDispNew = pMem->tmDataOld+pMem->lDispTime;
						else
							pMem->tmDispNew -= lTime;
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						if( tmDispNewOrg != pMem->tmDispNew ){
							pMem->nCursorSearch = 5;
							pMem->lScrollValue = tmDispNewOrg - pMem->tmDispNew;
						}
						pMem->nPaused = 1;
						pMem->nChanged = 1;
//#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3 [CEソースのヘッダを修正後に復活させる]
						pMem->nDrawAll = 1;
//#endif
					}
					IPSSReadAndDraw(pHandle);
					break;
				/********************************************************************/
				/*	multi-scale new													*/
				/********************************************************************/
				case 13:
					if(pMem->fScale==1.0) break;
					if(!bFromParts && pMem->nPauseConfirm && !pMem->nPaused){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_PAUSE) != 1) break;
					}
					if(!pMem->nPaused){		// 2000.2.10 Pause 開始時間
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
						time_t tmTemp;
						time(&tmTemp);
						memcpy(&pMem->tmPaused,&tmTemp,sizeof(time_t));
#else
						set_pause_time( pHandle, pMem );	/* NSV6:ポーズ時刻設定 */
#endif
					}

					if ( wParam != 0 ) {
						bFromParts = TRUE;
					}

					/*todo 2. 2008.05.28 [NSV800]ﾃﾞｰﾀﾛｸﾞ改善*/
					/*ｵﾌﾟｼｮﾝありの場合、基準をﾛｸﾞﾃﾞｰﾀにする*/
					if (IsGraph4StopLogOpt(pHandle)) {
						long	lDispNow = -1, lDispHead = -1, lDataPos = 0;
						long	lNextNow = -1, lNextHead = -1;
						time_t	tmDispMax;
						/*一時停止ﾌﾗｸﾞON*/
						pMem->nPaused = 1;
						/*再描画実行*/
						pMem->nChanged = 1;
						pMem->nDrawAll = 1;
						/*指定移動量取得*/
						if (bFromParts) {
							pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
							if (pScrollInfo->wType == 0) {
								lTime = wDivision;
							}else if( pScrollInfo->wType == 1 ){
								lTime =wDivision / 2;
							}else{
								lTime = pScrollInfo->wValue;
							}
						}else{
							if(pMem->nScrollValue == 0){
								lTime = wDivision;
							}else if(pMem->nScrollValue == 1){
								lTime = wDivision / 2;
							}else{
								lTime = pMem->nScrollRange;
							}
						}
						/* NSV6 ｽｸﾛｰﾙ時間が1秒未満の場合,1秒ｽｸﾛｰﾙするようにする */
						if (lTime == 0 ){ lTime = 1; }
TRENDDRAW_DEBUG_TRACE("\n*** EventParts iEvent[%d] ***: Multi scale new START!! ---> lTime[%d]\n", iEvent, lTime);
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						tmDispNewOrg = pMem->tmDispNew;
						/*表示可能最大日時取得*/
						if (pMem->DlogCsv.nDataRead == CSV_MODE_TIME || pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME) {
							/*CSVのみ表示or重ね表示でログデータがない場合はデータ最新時刻まで表示することが可能*/
							tmDispMax = pMem->tmDataNew;
							/*現在表示日時ﾁｪｯｸ*/
							if (tmDispMax > pMem->tmDispNew) {
								/*今の表示最新ﾛｸﾞ位置取得*/
								if (!GetLogDataPosByDateTimeFromCsv((pMem->DlogCsv.lLogCnt - 1), pMem->tmDispNew, &pMem->DlogCsv, &lDispNow)) {
									/*見つからなければﾛｸﾞ最新位置*/
									lDispNow = pMem->DlogCsv.lLogCnt - 1;
								}
								if (0 < wDivision) {
									/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
									if (!GetEffectiveLogDataPosFromCsv((lDispNow - 1), wDivision, &pMem->DlogCsv, &lDispHead)) {
										if (0 > lDispHead) {
											/*見つからなければｴﾗｰとして処理しない*/
											break;
										}
									}
								}
								else {
									lDispHead = lDispNow;
								}
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = pMem->DlogCsv.pSaveTime[lDispHead];
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = pMem->DlogCsv.pSaveTime[lDispNow];
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
								/*ﾃﾞｰﾀ範囲ﾁｪｯｸ*/
								if ((pMem->DlogCsv.lLogCnt - 1) == lDispNow) {
									/*表示最新ﾃﾞｰﾀが表示可能最新ﾃﾞｰﾀなら無処理*/
									break;
								}
								/*表示最新ﾛｸﾞ位置から指定分未来のﾛｸﾞ位置を取得*/
								if (!GetEffectiveLogDataPosUpperFromCsv((lDispNow + 1), lTime, (pMem->DlogCsv.lLogCnt - 1), &pMem->DlogCsv, &lNextNow)) {
									if (0 <= lNextNow) {
										if (0 < wDivision) {
											/*有効点数分見つからなかった場合、最後の有効ﾃﾞｰﾀ位置を表示最新ﾃﾞｰﾀとし、*/
											/*そこから表示点数分求めて、表示最古とする								*/
											if (!GetEffectiveLogDataPosFromCsv((lNextNow - 1), wDivision, &pMem->DlogCsv, &lNextHead)) {
												/*見つからなければｴﾗｰとして処理しない*/
												break;
											}
										}
										else {
											lNextHead = lNextNow;
										}
									}
									else {
										/*見つからなければｴﾗｰとして処理しない*/
										break;
									}
								}
								else {
									if (0 < wDivision) {
										/*次の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
										if (!GetEffectiveLogDataPosFromCsv((lNextNow - 1), wDivision, &pMem->DlogCsv, &lNextHead)) {
											/*見つからなければｴﾗｰとして処理しない*/
											break;
										}
									}
									else {
										lNextHead = lNextNow;
									}
								}
								/*次回表示日時取得*/
								pMem->tmDispNew = pMem->DlogCsv.pSaveTime[lNextNow];
								pMem->lDispNow = lNextNow;
								pMem->lDispHead = lNextHead;
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = pMem->DlogCsv.pSaveTime[lNextHead];
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = pMem->DlogCsv.pSaveTime[lNextNow];
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
							}
							else {
								/*既に最大表示なので終了*/
								break;
							}
						}
						else {
							/*上記以外の場合はポーズ時間(＋未来時間)まで表示することができる*/
							tmDispMax = pMem->tmPaused;
							/*現在表示日時ﾁｪｯｸ*/
							if (tmDispMax > pMem->tmDispNew) {
								/*今の表示最新ﾛｸﾞ位置取得*/
								lDispNow = pMem->lDispNow;
								if (0 < wDivision) {
									/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
									lDispHead = pMem->lDispHead;
								}
								else {
									lDispHead = lDispNow;
								}
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispHead];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDispNow];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lDispNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lDispNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
								/*ﾃﾞｰﾀ範囲ﾁｪｯｸ*/
								if (pMem->lPausePos == lDispNow) {
									/*表示最新ﾃﾞｰﾀが表示可能最新ﾃﾞｰﾀなら無処理*/
									break;
								}
								/*表示最新ﾛｸﾞ位置から指定分未来のﾛｸﾞ位置を取得*/
								if (!GetEffectiveLogDataPosUpper((lDispNow + 1), lTime, pMem->lPausePos, pItem, pItemR, &lNextNow)) {
									if (0 <= lNextNow) {
										if (0 < wDivision) {
											/*有効点数分見つからなかった場合、最後の有効ﾃﾞｰﾀ位置を表示最新ﾃﾞｰﾀとし、*/
											/*そこから表示点数分求めて、表示最古とする								*/
											if (!GetEffectiveLogDataPos((lNextNow - 1), wDivision, pItem, pItemR, &lNextHead)) {
												/*見つからなければｴﾗｰとして処理しない*/
												break;
											}
										}
										else {
											lNextHead = lNextNow;
										}
									}
									else {
										/*見つからなければｴﾗｰとして処理しない*/
										break;
									}
								}
								else {
									if (0 < wDivision) {
										/*次の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
										if (!GetEffectiveLogDataPos((lNextNow - 1), wDivision, pItem, pItemR, &lNextHead)) {
											/*見つからなければｴﾗｰとして処理しない*/
											break;
										}
									}
									else {
										lNextHead = lNextNow;
									}
								}
								/*次回表示日時取得*/
								pMem->tmDispNew = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextNow];				//[NSV3 Porting]
								pMem->lDispNow = lNextNow;
								pMem->lDispHead = lNextHead;
#ifdef TRENDDRAW_DEBUG_PRINT
{
	time_t			tmLog = {0};
	SYSTEMTIME		stTMH = {0}, stTMN = {0};
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextHead];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMH);
	tmLog = ((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lNextNow];				//[NSV3 Porting]
	IPSSTimeToSystemTime(&tmLog, &stTMN);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextHead[%3d] ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextHead, stTMH.wYear, stTMH.wMonth, stTMH.wDay, stTMH.wHour, stTMH.wMinute, stTMH.wSecond
		);
	TRENDDRAW_DEBUG_TRACE(
		"*** EventParts iEvent[%d] ***: lNextNow[%3d]  ---> DateTime[%04d/%02d/%02d %02d:%02d:%02d]\n",
		iEvent, lNextNow, stTMN.wYear, stTMN.wMonth, stTMN.wDay, stTMN.wHour, stTMN.wMinute, stTMN.wSecond
		);
}
#endif	/*#ifdef TRENDDRAW_DEBUG_PRINT*/
							}
							else {
								/*今の表示最新ﾛｸﾞ位置取得*/
								lDispNow = pMem->lDispNow;
								if (0 < wDivision) {
									/*今の表示最古ﾛｸﾞ位置取得(表示最新ﾛｸﾞ位置から有効点数分逆算)*/
									lDispHead = pMem->lDispHead;
								}
								else {
									lDispHead = lDispNow;
								}
								/*最古ﾃﾞｰﾀ位置取得*/
								lDataPos = GetOldEffectiveLogDataPos(pMem->lPausePos, pItem, pItemR);
								if (0 > lDataPos) {
									break;
								}
								/*表示日時ﾁｪｯｸ*/
								//=================================================================================
								//  [NSV3 Porting] : address fetching from datalog shared memory
								//=================================================================================
								if (((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lDataPos] >= pMem->tmDispNew) {				//[NSV3 Porting]
									/*表示最古日時ﾃﾞｰﾀがﾛｸﾞ最古ﾃﾞｰﾀ以前なら位置変更*/
									pMem->tmDispNew = tmDispMax;
									pMem->lDispNow = pMem->lPausePos;
									pMem->lDispHead = lDataPos;
									/*既に最大表示なので終了*/
									lTime = 0;
								}
								else {
									/*表示変化無し*/
									break;
								}
							}
						}
TRENDDRAW_DEBUG_TRACE("*** EventParts iEvent[%d] ***: *** Multi scale new END *** ---> lNextHead[%d] lNextNow[%d] lTime[%d]\n", iEvent, lNextHead, lNextNow, lTime);
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						if( tmDispNewOrg != pMem->tmDispNew ){
							pMem->nCursorSearch = 6;
							pMem->lScrollValue = lTime;
						}
					}
					else {
						if( bFromParts ){
							pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
							if( pScrollInfo->wType == 0 ){
								lTime = pMem->lDispTime;
							}else if( pScrollInfo->wType == 1 ){
								lTime = pMem->lDispTime/2;
							}else{
								lTime = (pMem->lDispTime/pMem->lggrad[0].wDivision)*pScrollInfo->wValue;							
							}
						}else{
							if(pMem->nScrollValue == 0){
								lTime = pMem->lDispTime;
							}else if(pMem->nScrollValue == 1){
								lTime = pMem->lDispTime/2;
							}else{
								lTime = (pMem->lDispTime/pMem->lggrad[0].wDivision)*pMem->nScrollRange;
							}
						}

						/* NSV6 ｽｸﾛｰﾙ時間が1秒未満の場合,1秒ｽｸﾛｰﾙするようにする */
						if( lTime == 0 ){ lTime = 1; }

						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						tmDispNewOrg = pMem->tmDispNew;

	// 2004-04-07	最新中央表示対応
						if(pMem->DlogCsv.nDataRead == CSV_MODE_TIME || pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME){
						// CSVのみ表示or重ね表示でログデータがない場合はデータ最新時刻まで表示することが可能
							if(pMem->tmDispNew+lTime > pMem->tmDataNew){	// データ最新時刻まで
								pMem->tmDispNew = pMem->tmDataNew;
							}else{
								pMem->tmDispNew += lTime;
							}
						}else{
						// 上記以外の場合はポーズ時間(＋未来時間)まで表示することができる
							if(pMem->pOption && pMem->pOption->nEndScroll == 1){
								nAdd = (pMem->lDispTime + 1) / 2;
							}
							if(pMem->tmDispNew+lTime > pMem->tmPaused + nAdd){	// 2000.2.10 Pause時刻まで
								pMem->tmDispNew = pMem->tmPaused + nAdd;
							}else{
								pMem->tmDispNew += lTime;
							}
						}
						///ｽｸﾛｰﾙ後のｶｰｿﾙ位置更新 2005.06.24
						if( tmDispNewOrg != pMem->tmDispNew ){
							pMem->nCursorSearch = 6;
							pMem->lScrollValue = pMem->tmDispNew - tmDispNewOrg;
						}
						pMem->nPaused = 1;
						pMem->nChanged = 1;
//#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3 [CEソースのヘッダを修正後に復活させる]
						pMem->nDrawAll = 1;
//#endif
					}
					IPSSReadAndDraw(pHandle);
					break;
				case 14:		/* cursor left */
					if(!bFromParts && pMem->nPauseConfirm && !pMem->nPaused){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_PAUSE) != 1) break;
					}
					if(!pMem->nPaused){		// 2000.2.10 Pause 開始時間
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
						time_t tmTemp;
						time(&tmTemp);
						memcpy(&pMem->tmPaused,&tmTemp,sizeof(time_t));
#else
						set_pause_time( pHandle, pMem );	/* NSV6:ポーズ時刻設定 */
#endif
					}
					/// todo 1. [NSV6]時間軸ｶｰｿﾙ移動改善
					pMem->nCursorSearch=1;				// [NSV6]左移動
					pMem->nPaused = 1;
					pMem->nChanged = 1;
					pMem->nDrawAll = 1;

					IPSSReadAndDraw(pHandle);
					break;
				case 15:		/* cursor right */
					if(!bFromParts && pMem->nPauseConfirm && !pMem->nPaused){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_PAUSE) != 1) break;
					}
					if(!pMem->nPaused){		// 2000.2.10 Pause 開始時間
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
						time_t tmTemp;
						time(&tmTemp);
						memcpy(&pMem->tmPaused,&tmTemp,sizeof(time_t));
#else
						set_pause_time( pHandle, pMem );	/* NSV6:ポーズ時刻設定 */
#endif
					}
					/// todo 1. [NSV6]時間軸ｶｰｿﾙ移動改善
					pMem->nCursorSearch=2;				// [NSV6]右移動
					pMem->nPaused = 1;
					pMem->nChanged = 1;
					pMem->nDrawAll = 1;

					IPSSReadAndDraw(pHandle);
					break;
				case 16:		/* cursor move */
					if(pMem->nPauseConfirm && !pMem->nPaused){
						if(IPSSMsbYesNoID(pHandle, IDS_DO_PAUSE) != 1) break;
					}
					if(!pMem->nPaused){		// 2000.2.10 Pause 開始時間
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
						time_t tmTemp;
						time(&tmTemp);
						memcpy(&pMem->tmPaused,&tmTemp,sizeof(time_t));
#else
						set_pause_time( pHandle, pMem );	/* NSV6:ポーズ時刻設定 */
#endif
					}
					/// todo 1. [NSV6]時間軸ｶｰｿﾙ移動改善
					pMem->nCursorSearch=3;				// [NSV6]指定位置に移動
					pMem->lwkCursorPos=pMem->lCursorPos ;// [NSV6]元の位置を覚える
					pMem->lCursorPos = lPos;
					pMem->nPaused = 1;
					pMem->nChanged = 1;
					pMem->nDrawAll = 1;

					IPSSReadAndDraw(pHandle);
					break;
				default:
					break;
			}
			break;
		case IPPI_EVENT_HOT_KEY:
			break;
		default:
			break;
	}

	if( bFromParts && *lRet == 0 ){
		*lRet = 1;
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログ部品のイベント処理
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIイベント種別
* @param	void	*lParam		I : IPPIイベントパラメータ
* @param	void	*pResult	O : 結果格納エリア
* @return	BOOL \n
*			TRUE  : イベント処理実施 又は イベント処理不要 \n
*			FALSE : イベント処理異常
*/
#ifdef _LINUX
BOOL DTL_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_PRECHECK:
		case IPPI_EVENT_SENDCMD:		// Ver3
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}

