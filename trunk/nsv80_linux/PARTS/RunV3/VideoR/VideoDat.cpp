// @(h) VideoDat.cpp

// @(s) 
//		NSシリーズのビデオ表示部品処理
//		ランからのデータ関連要求の内部処理
//

// 作成     2001.07.18 (清水剛)

// 修正履歴
// 2001.07.18 T.Shimizu	新規作成
// 2003.12.05 T.Shimizu	新ビデオボード対応

#include "partscommoninclude.h"
#include "StructVideo.h"
#include "Video_API_l.h"		/* VIDEO用定義 */

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;		/* OS-9共通領域 */

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビデオ表示）
//
// 機能		:	ビルダデータを読み込みラン用データに変換
//
// 返り値	:	正常   : 0
//				異常   : その他
//
// 機能説明	:	ビルダ設定情報をファイルから読み込み
//				ラン用の情報領域に設定
//
long VDO_PartsInfoSet( 
	LPVOID pHandle,			// 部品ハンドル
	FILE *fp )				// ファイルハンドル
{
	PPANEL_VIDEO_OM_RUN			pData;
	PANEL_VIDEO_OM				BldDat;
	long						lret;
	long						lSize;
	char 						szTemp[(MAX_COMMENT+1)*2];

	// ファイルからビルダ設定情報取得
#ifdef SH_4
	lret = get_PANEL_VIDEO_OM( &BldDat, fp );
#else
	lret = IPSSfread( &BldDat, sizeof(PANEL_VIDEO_OM), 1, fp );
#endif
	if ( lret != 1 ){
		return( 1 );
	}

#ifdef CPU_BIGEND
	chg_PANEL_VIDEO_OM( (void *)&BldDat );
#endif /*CPU_BIGEND*/

	// ラン用領域を取得
	pData = (PPANEL_VIDEO_OM_RUN)IPSSGetMyData( pHandle );

	// ビルダデータ部コピー
	lSize = sizeof( PANEL_VIDEO_OM );
	memcpy( pData, &BldDat, lSize );

#ifndef _UNICODE
	// コメントの変換
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)pData->szComment, szTemp);
#endif

	// 終了
	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビデオ表示）
//
// 機能		:	表示位置毎の入力CHチェック
//
// 返り値	:	CH番号（入力無し時0）
//
short GetVideoCh( 
	PPANEL_VIDEO_OM_RUN	pData,			// ビデオ部品情報
	short				nInputPos )		// 入力位置
{
#ifdef _LINUX
	ASSERT(pData != NULL);
#endif

	if ( pData->nPos1ch == nInputPos ){
		return( 1 );
	} else if ( pData->nPos2ch == nInputPos ){
		return( 2 );
	} else if ( pData->nPos3ch == nInputPos ){
		return( 3 );
	} else if ( pData->nPos4ch == nInputPos ){
		return( 4 );
	} else {
		return( 0 );
	}
	return( 0 );
}

#ifdef _LINUX
//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビデオ表示）
//
// 機能		:	色番号に合わせた枠色番号を取得
//
// 返り値	:	枠色番号
//
int GetFrameColor( 
	short				nColor )			// 色番号
{
	int nFrame;

	switch( nColor ){
	case COLOR_BLACK :
		nFrame = 0;
		break;
	case COLOR_RED :
		nFrame = 1;
		break;
	case COLOR_GREEN :
		nFrame = 2;
		break;
	case COLOR_YELLOW :
		nFrame = 3;
		break;
	case COLOR_BLUE :
		nFrame = 4;
		break;
	case COLOR_PURPLE :
		nFrame = 5;
		break;
	case COLOR_CYAN :
		nFrame = 6;
		break;
	case COLOR_WHITE :
		nFrame = 7;
		break;
	default :
		nFrame = 0;
		break;
	}

	return( nFrame );
}
#endif /*_LINUX*/

//////////////////////////////////////////////////////////////////////////////
/**
* VDO_PartsDataInit(ビデオ部品初期化処理)\n
* ビデオボードが装着されている場合はビデオ表示初期化処理を実施する
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	 0 : CH設定完了
*			-1 : ビデオ表示情報無し
*
* @note NSV51でRGB付きビデオボードの初期化処理追加
*		[NSV626]ビデオモード設定対応 2005.11.08  \n
* @todo 1. 2008/09/08 [NSV810] NS15 XGA対応
*/
long VDO_PartsDataInit( 
	LPVOID pHandle )				// 部品ハンドル
{
	PPANEL_VIDEO_OM_RUN		pData;
	short					nChNo;
	short					nVideoBoard;
#ifdef _LINUX
	short					i;
	int						nDispLine;
	int						nRet;
	RECT					rParts;
	P_VIDEO_CAPT			pVideoInfo;
	P_VIDEO_2CHRGB			pVideoRgb;
#endif /*_LINUX*/

	/* ビデオ部品情報取り出し */
	pData = (PPANEL_VIDEO_OM_RUN)IPSSGetMyData( pHandle );

	/* 初期化情報設定 */
	pData->bReDraw  = 0;            //  再描画フラグ
    pData->bDelete  = 0;            //  消去フラグ
    pData->bDisp    = 0;            //  表示中フラグ
    pData->bOverlap	= 0;            //  自部品以外の重なり再描画
    pData->bBlinkOn	= 0;            //  再描画フラグ

	/* 入力タイプを取得 */
	pData->nInputType = IPSSVideoInputType( pHandle );

	/* NSV51:ビデオボード種別を取得する */
	nVideoBoard = IPSSGetVideoBoard( pHandle );

	/* RUN動作用情報設定 */
	if( nVideoBoard == VIDEO_TYPE_2CH ){
		/* どのCHか判定 */
		if( pData->nPos1ch == VIDEO_DISP )		{ nChNo = VIDEO_VIDEO1;	}
		else if( pData->nPos2ch == VIDEO_DISP )	{ nChNo = VIDEO_VIDEO2; }
		else									{ nChNo = VIDEO_RGB; }
		pData->chA = nChNo;
	} else {
		/* CHの描画位置を判定 */
		if ( pData->nDispSize == SIZE_QVGA ){
			nChNo = GetVideoCh( pData, POS_LU );
			pData->chA = nChNo;
			nChNo = GetVideoCh( pData, POS_LD );
			pData->chB = nChNo;
			nChNo = GetVideoCh( pData, POS_RU );
			pData->chC = nChNo;
			nChNo = GetVideoCh( pData, POS_RD );
			pData->chD = nChNo;
		} else {
			nChNo = GetVideoCh( pData, POS_LU );
			pData->chA = nChNo;
			pData->chB = 0;
			pData->chC = 0;
			pData->chD = 0;
		}
	}

#ifdef _OS9000
	/* テストモードの場合はビデオ関連処理を実施しない */
	if ( IPSSIsTestMode( pHandle ) ){
		return( 0 );
	}

	/* ビデオボード装着チェック */
	nRet = video_isAttached();
	if ( nRet == 0 ){
		wincmn->setnVideoBoard(0);
		if ( wincmn->getVideoInfo() ){
			free( wincmn->getVideoInfo() );
			wincmn->setVideoInfo(NULL);
		}
		IPSSVideoError( pHandle, ERR_VIDEO_NOBORD2, 0 );
		return( 0 );
	}

	/* ビデオ表示状態に無ければ以降の処理無し */
	if ( wincmn->getnVideoBoard() == 0 ){
		return( 0 );
	}

	/* ビデオ入力プログラム動作チェック */
	nRet = video_isEnable();
	if ( nRet == 0 ){
		IPSSVideoError( pHandle, ERR_VIDEO_NOPRG, 0 );
		return( 0 );
	}

	/* ビデオ入力ボード設定 */
	IPSSGetMyRect( pHandle, &rParts);
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	/* ビデオ情報チェック */
	if ( pVideoInfo == NULL ){
		wincmn->setnVideoBoard(0);
		return( 0 );
	}

	if ( pData->nDispSize == SIZE_QVGA ){
		nDispLine = 239;
	} else if ( pData->nDispSize == SIZE_VGA ){
		nDispLine = 479;
	} else if ( pData->nDispSize == SIZE_SVGA ){
		nDispLine = 599;
	} else {
		nDispLine = 767;		// todo 1. [NSV810] XGA対応
	}

	/* NSV51:ビデオボード種別により初期設定値を変える */
	if( nVideoBoard == VIDEO_TYPE_2CH ){	/* 2ch(RGB付き)ﾎﾞｰﾄﾞ */
		pVideoRgb = (P_VIDEO_2CHRGB)pVideoInfo;
		pVideoRgb->ntscPal     = IPSSVideoInputType( pHandle );
		pVideoRgb->display     = 1;
		pVideoRgb->nfix80      = 0x80;
		pVideoRgb->videoCol    = IPSSGetVideoColor( pHandle, 1 );
		pVideoRgb->stx         = (int)rParts.left;
		pVideoRgb->sty         = (int)rParts.top;
		if( nChNo == VIDEO_VIDEO1 ){
			pVideoRgb->cax     = (int)pData->nXpos1ch;
			pVideoRgb->cay     = (int)pData->nYpos1ch;
		}else if( nChNo == VIDEO_VIDEO2 ){
			pVideoRgb->cax     = (int)pData->nXpos2ch;
			pVideoRgb->cay     = (int)pData->nYpos2ch;
		}else{
			pVideoRgb->cax     = (int)0;
			pVideoRgb->cay     = (int)0;
		}
		pVideoRgb->spy         = (int)pData->nSpaceLine[0];
		pVideoRgb->width       = (int)rParts.right - rParts.left;
		pVideoRgb->height      = (int)rParts.bottom - rParts.top;
		pVideoRgb->chType      = (int)nChNo;

		///[NSV626] ビデオモード設定対応 2005.11.09
		///video.iniのdeinterlace_modeキーの値を取得し,
		char	cIniData[32]	= { 0 };
		int		nLen			= 0;
		int		nMode			= 0;
		int		nDispMode		= 0;

		nLen = IPSSGetPrivateProfileString( "video", "deinterlace_mode", "0", cIniData, 32, "/fr0/etc/video.ini");
		if( nLen > 0 ){ 
			nMode = atoi( cIniData );
			if( nMode < 0 || nMode > 2 ){ nMode = 0; }
		}
		
		///標準
		if( nMode == 0 ){
			///下位4～7ﾋﾞｯﾄ:1,下位0～3ﾋﾞｯﾄ:0
			nDispMode = 1 << 4;
		///設定1
		}else if( nMode == 1 ){
			///下位4～7ﾋﾞｯﾄ:0,下位0～3ﾋﾞｯﾄ:0
			nDispMode = 0;		
		///設定2
		}else if( nMode == 2 ){
			///下位4～7ﾋﾞｯﾄ:0,下位0～3ﾋﾞｯﾄ:2
			nDispMode = 2;
		///範囲外(標準にしておく)
		}else{
			nDispMode = 1 << 3;
		}
		///pVideoInfo->areaL_Lower = pVideoRgb->nDmy4[0]
		pVideoInfo->areaL_Lower &= 0xffffff00;
		pVideoInfo->areaL_Lower |= ( nDispMode & 0x000000ff );
		
	} else {								/* 4ch(RGB無し)ﾎﾞｰﾄﾞ */
		pVideoInfo->ntscPal     = IPSSVideoInputType( pHandle );
		pVideoInfo->display     = 1;
		pVideoInfo->stx         = (int)rParts.left;
		pVideoInfo->sty         = (int)rParts.top;
		pVideoInfo->size        = (int)pData->nDispSize;
		pVideoInfo->frame       = (int)pData->nLineOut;
		pVideoInfo->frameCol    = GetFrameColor( pData->nLineOutCol );
		pVideoInfo->cax[0]      = (int)pData->nXpos1ch;
		pVideoInfo->cay[0]      = (int)pData->nYpos1ch;
		pVideoInfo->cax[1]      = (int)pData->nXpos2ch;
		pVideoInfo->cay[1]      = (int)pData->nYpos2ch;
		pVideoInfo->cax[2]      = (int)pData->nXpos3ch;
		pVideoInfo->cay[2]      = (int)pData->nYpos3ch;
		pVideoInfo->cax[3]      = (int)pData->nXpos4ch;
		pVideoInfo->cay[3]      = (int)pData->nYpos4ch;
		pVideoInfo->spy[0]      = (int)(nDispLine - pData->nSpaceLine[0]);
		pVideoInfo->spy[1]      = (int)(nDispLine - pData->nSpaceLine[2]);	// 設定時は右上が領域B
		pVideoInfo->spy[2]      = (int)(nDispLine - pData->nSpaceLine[1]);	// 設定時は左下が領域C
		pVideoInfo->spy[3]      = (int)(nDispLine - pData->nSpaceLine[3]);
		pVideoInfo->areaL_Upper = (int)pData->chA;
		pVideoInfo->areaL_Lower = (int)pData->chB;
		pVideoInfo->areaR_Upper = (int)pData->chC;
		pVideoInfo->areaR_Lower = (int)pData->chD;
	}

#ifdef VDO_DB
if( nVideoBoard == VIDEO_TYPE_2CH ){ 
	printf( "VIDEO_INIT : 2CH RGB Info\n" );
	printf( "ntscPal     = %ld\n",pVideoInfo->ntscPal );
	printf( "display     = %ld\n",pVideoInfo->display );
	printf( "size  y     = %ld\n",pVideoInfo->size );
	printf( "frame       = %X\n",pVideoInfo->frame );
	printf( "frameCol    = %X\n",pVideoInfo->frameCol );
	printf( "stx         = %ld\n",pVideoInfo->stx );
	printf( "sty         = %ld\n",pVideoInfo->sty );
	printf( "ca[0]       = %ld, %ld\n",pVideoInfo->cax[0], pVideoInfo->cay[0] );
	printf( "ca[3]       = %ld, %ld\n",pVideoInfo->cax[3], pVideoInfo->cay[3] );
	printf( "spy[0]      = %ld\n",pVideoInfo->spy[0] );
	printf( "areaL_Upper = %X\n",pVideoInfo->areaL_Upper );
}
#endif
	/* ビデオボード初期化 */
	nRet = video_init( 1, pVideoInfo );
///printf( "video_init nRet = %d\n", nRet );
	if ( nRet != 0 ){
		pVideoInfo->display = 0;
		IPSSVideoError( pHandle, ERR_VIDEO_PARAM, 0 );
		return( 0 );
	}
	/* ビデオ表示開始 */
	nRet = video_through( 1 );
	nRet = video_refresh( 1 );
	IPSSSetVideoDisp( pHandle, 1 );
#endif /*_LINUX*/

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビデオ表示）
//
// 機能		:	部品データ終了処理
//
// 返り値	:	正常   : 0
//				異常   : その他
//
// 機能説明	:	部品の終了処理を行う
//				ユーザー拡張部品がある場合は終了関数呼び出し
//				（XXXXQuit関数）
//
long VDO_PartsDataQuit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_VIDEO_OM_RUN		pData;
#ifdef _LINUX
	P_VIDEO_CAPT			pVideoInfo;
#endif /*_LINUX*/

	pData = (PPANEL_VIDEO_OM_RUN)IPSSGetMyData( pHandle );

#ifdef _LINUX
	/* フラグクリア */
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if ( pVideoInfo ){
		pVideoInfo->display   = 0;
	}
	wincmn->setnShiftFlg(0);

	/* テストモードの場合はビデオ関連処理を実施しない */
	if ( IPSSIsTestMode( pHandle ) ){
		return( 0 );
	}

	/* ビデオ表示状態に無ければ以降の処理無し */
	if ( wincmn->getnVideoBoard() == 0 ){
		return( 0 );
	}

	/* キャプチャー中ならば強制終了 */
	if ( wincmn->getnVideoCapture() ){
		video_cap_quit();
	}

	/* ビデオ表示終了 */
	video_through( 0 );
	IPSSSetVideoDisp( pHandle, 0 );
#endif /*_LINUX*/

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビデオ表示）
//
// 機能		:	デバイス初期化処理
//
// 返り値	:	なし
//
// 機能説明	:	部品内の全デバイスの初期化処理
//				通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体
//				(NUM_NUM_RUN) の初期化を行う
//
void VDO_PartsDeviceInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	/* ビデオ部品はアドレス設定なし */
	return;
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビデオ表示）
//
// 機能		:	ローカルデバイス登録
//
// 返り値	:	なし
//
// 機能説明	:	部品内の全デバイスのローカル登録処理
//				通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体
//				(NUM_NUM_RUN) の初期化を行う
//
void VDO_PartsLocalInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	/* ビデオ部品はアドレス設定なし */
	return;
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビデオ表示）
//
// 機能		:	デバイスモニタ値取得
//
// 返り値	:	正常   : 0
//				異常   : その他
//
// 機能説明	:	通信アドレス構造体が指定するアドレスのモニタ値を
//				取得し、変化があった場合には変化フラグを立てる
//				→変化を描画に反映させるため
//
long VDO_PartsDataGet( 
	LPVOID pHandle )			// 部品ハンドル
{
	/* ビデオ部品はアドレス設定なし */
	return( 0 );
}
