// ============================================================================
// @(h) Video.cpp		Ver 2.00	( 2001.07.26 T.Shimizu)

// 修正履歴
// 2001.07.26 T.Shimizu 新規作成（ビデオ関連エラー表示関数作成）
// 2001.07.27 T.Shimizu ビデオ制御関連関数追加

#ifdef _OS9000 //機能制限[植田]

#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "EndChg.h"
#include "Video_API_l.h"	/* VIDEO設定 */
#include "RCDLLH.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;

int CheckSystemDialog( short nmode );

/* <<<<< IPSS関数 >>>>> ******************************************************/

#ifdef _LINUX
//////////////////////////////////////////////////////////////////////////////
/**
* IPSSVideoCaptionの説明\n
* ビデオキャプチャを実行する\n
* 指定したファイル名で/at0/logにBMP形式で保存を行なう\n
*
* @param void		*pHandle	部品ハンドル（未使用）
* @param WORD		wCmdType	コマンドタイプ（未使用）
* @param short		nCapMode	キャプチャモード（未使用）
* @param short		nFileMode	I:ファイル更新方法(1:更新／0:停止)
* @param TCHAR		*pFileA		I:領域A(左上 or 分割無し)のファイル名
* @param TCHAR		*pFileB		I:領域B(左下)のファイル名
* @param TCHAR		*pFileC		I:領域C(右上)のファイル名
* @param TCHAR		*pFileD		I:領域D(右下)のファイル名
* @param COMMON_DATA	wincmn	外部変数
*								(O:ビデオキャプチャ実行中フラグ 1:実行中)
*
* @return short		0 : キャプチャ不可能 or キャプチャ成功\n
*					ERR_VIDEO_CAPTURE : ビデオキャプチャ中\n
*					ERR_VIDEO_CAPPART : 一部ビデオキャプチャ可能\n
*					ERR_VIDEO_ANIM    : ビデオが動画表示中\n
*					ERR_VIDEO_CAPMEM  : メモリ不足\n
*					ERR_VIDEO_CFOPEN  : 保存用CFのオープンエラー\n
*					ERR_VIDEO_CFWRITE : 保存用CFへの書き込みエラー\n
*
* @see EventParts(CmdBtn), ForOmronSystemCheck 
*/
short IPSSVideoCaption(
	void		*pHandle,		// 部品ハンドル
	WORD		wCmdType,		// コマンドタイプ
	short		nCapMode,		// キャプチャモード
	short		nFileMode,		// ファイル更新（更新／停止）
	TCHAR		*pFileA,		// 領域A (左上 or 分割無し)
	TCHAR		*pFileB,		// 領域B (左下)
	TCHAR		*pFileC,		// 領域C (右上)
	TCHAR		*pFileD )		// 領域D (右下)
{
	int				nRet=0;		// 戻り値
	P_VIDEO_CAPT	pVideoInfo; // ビデオ情報
	int				nCapArea;	// キャプチャ領域設定
	int				nStat;		// ファイル保存方法

	// ビデオ表示有無チェック
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if( pVideoInfo == NULL ){
		return( 0 );
	}
	if( pVideoInfo->display == 0 ){
		return( 0 );
	}

	// キャプチャ中は実行しない
	if ( wincmn->getnVideoCapture() ){
		return( ERR_VIDEO_CAPTURE );
	}

#ifdef VDO_DB
	printf( "VIDEO : VIDEO_CAPT Info\n" );
	printf( "ntscPal     = %ld\n",pVideoInfo->ntscPal );
	printf( "display     = %ld\n",pVideoInfo->display );
	printf( "stx         = %ld\n",pVideoInfo->stx );
	printf( "sty         = %ld\n",pVideoInfo->sty );
	printf( "size        = %ld\n",pVideoInfo->size );
	printf( "frame       = %ld\n",pVideoInfo->frame );
	printf( "frameCol    = %ld\n",pVideoInfo->frameCol );
	printf( "ca[0]       = %ld, %ld\n",pVideoInfo->cax[0], pVideoInfo->cay[0] );
	printf( "ca[1]       = %ld, %ld\n",pVideoInfo->cax[1], pVideoInfo->cay[1] );
	printf( "ca[2]       = %ld, %ld\n",pVideoInfo->cax[2], pVideoInfo->cay[2] );
	printf( "ca[3]       = %ld, %ld\n",pVideoInfo->cax[3], pVideoInfo->cay[3] );
	printf( "spy[0]      = %ld\n",pVideoInfo->spy[0] );
	printf( "spy[1]      = %ld\n",pVideoInfo->spy[1] );
	printf( "spy[2]      = %ld\n",pVideoInfo->spy[2] );
	printf( "spy[3]      = %ld\n",pVideoInfo->spy[3] );
	printf( "areaL_Upper = %ld\n",pVideoInfo->areaL_Upper );
	printf( "areaL_Lower = %ld\n",pVideoInfo->areaL_Lower );
	printf( "areaR_Upper = %ld\n",pVideoInfo->areaR_Upper );
	printf( "areaR_Lower = %ld\n",pVideoInfo->areaR_Lower );
	printf( "intencity   = %ld\n",pVideoInfo->intencity );
	printf( "bright      = %ld\n",pVideoInfo->bright );
	printf( "density     = %ld\n",pVideoInfo->density );
	printf( "clearity    = %ld\n",pVideoInfo->clearity );
#endif

	nCapArea = 0;

	/* NSV6:バージョンにより出力先を変更する */
	if( IPSSGetVersionInfo( pHandle ) < 0x600 ){
		nStat = FNAME_NUMBER;		/* Ver5までは[/at0/log]に保存 */ 
	} else {
		nStat = FNAME_NUMBER_V6;	/* Ver6以降は[/at0/log/capture]に保存 */ 
	}

	// ビデオキャプチャ処理
	if ( pFileA ){	// 左上 or 分割無し
		nRet = PNLVideoCapture( VIDEO_CAP_AREA_A, nFileMode, pFileA, 0, nStat );
		if ( nRet == 0 ){
			nCapArea |= 0x00000001;
		}
	}
	if ( pFileB ){	// 左下
		nRet = PNLVideoCapture( VIDEO_CAP_AREA_B, nFileMode, pFileB, 0, nStat );
		if ( nRet == 0 ){
			nCapArea |= 0x00000002;
		}
	}
	if ( pFileC ){	// 右上
		nRet = PNLVideoCapture( VIDEO_CAP_AREA_C, nFileMode, pFileC, 0, nStat );
		if ( nRet == 0 ){
			nCapArea |= 0x00000004;
		}
	}
	if ( pFileD ){	// 右下
		nRet = PNLVideoCapture( VIDEO_CAP_AREA_D, nFileMode, pFileD, 0, nStat );
		if ( nRet == 0 ){
			nCapArea |= 0x00000008;
		}
	}

	if ( nCapArea ){
		/* キャプチャ実行 */
		// ビデオフレームメモリ停止
//		nRet = video_cap_trig( 0, 0, 1 );		//[NSV3 Porting]: TBD
#ifdef VDO_DB
		printf( "video_cap_write(S) (%08X, %d)\n", nCapArea, nFileMode );
#endif
//		nRet = video_cap_write( nCapArea, nFileMode );		//[NSV3 Porting]: TBD
#ifdef VDO_DB
		printf( "video_cap_write(E) <Ret=%d>\n", nRet ); 
#endif
		// ビデオ表示再開
// video_cap_write後すぐにvideo_refresh( 1 )するとエラーになる 2001.10.05
// 2001.10.18版にて修正された
		video_refresh( 1 );

		/* エラーチェック */
		if ( nRet != 0 ){
			switch( nRet ){
			/* 一部キャプチャできる場合の処理追加 2002.03.04 T.Shimizu */
			case VIDEO_CAP_ER_PART :
				nRet = ERR_VIDEO_CAPPART;
				wincmn->setnVideoCapture(1);	// キャプチャ実行中に設定
				break;
			case VIDEO_CAP_ER_ANIM :
				nRet = ERR_VIDEO_ANIM;
				break;
			case VIDEO_CAP_ER_TEMP :
				nRet = ERR_VIDEO_CAPMEM;
				break;
			case VIDEO_CAP_ER_OPEN :
				nRet = ERR_VIDEO_CFOPEN;
				break;
			default :
				nRet = ERR_VIDEO_CFWRITE;
				break;
			}
		} else {
			wincmn->setnVideoCapture(1);	// キャプチャ実行中に設定
			nRet = 0;
		}
	}

	return( short(nRet) );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSVideoDispControlの説明\n
* ビデオ制御ボタンの画質調整処理を実行する\n
*
* @param void		*pHandle	部品ハンドル（未使用）
* @param WORD		wCmdType	コマンドタイプ（未使用）
* @param short		nCtrlType	I:画質調整種別
* @param short		nDataNo		I:画質調整量
* @param COMMON_DATA	wincmn	外部変数
*								(O:ビデオ設定情報)
*
* @return short		0 : ビデオ非表示中 or 画質調整成功\n
*					ERR_VIDEO_NOBOAD  : ビデオボード無し\n
*					ERR_VIDEO_NPPRG   : ビデオ入力機能使用不可\n
*
* @note NSV51:RGB付きボードに対応してRGBゲイン調整を追加
*
* @see EventParts(CmdBtn)
*/
short IPSSVideoDispControl(
	void		*pHandle,		// 部品ハンドル
	WORD		wCmdType,		// コマンドタイプ
	short		nCtrlType,		// 調整項目
	short		nDataNo )		// 調整量No
{
	VIDEO_CAPT	VideoInfoWk;	// ビデオ情報
	short		nData;			// 調整量
	int			nRet=0;			// 戻り値
	P_VIDEO_2CHRGB	pVideoRgb;	// 2ch新ビデオボード設定

	// ビデオ情報を一時領域に取り出す
	if( wincmn->getVideoInfo() == NULL ){
		return( 0 );
	}
	memcpy( &VideoInfoWk, wincmn->getVideoInfo(), sizeof(VIDEO_CAPT) );

	// NSV51:ビデオボード種別チェック
	if( wincmn->getnVideoBoard() == VIDEO_ATC_NEW ){
		// 2chﾎﾞｰﾄﾞ(CA002)ではビデオ表示中でなくてもビデオ調整する
		pVideoRgb = (P_VIDEO_2CHRGB)&VideoInfoWk;
	}else{
		// 4chﾎﾞｰﾄﾞ(CA001)ではビデオ表示中で無ければビデオ調整しない
		if( VideoInfoWk.display == 0 ){
			return( 0 );
		}
		// RGB無しボードでRGB調整しようとしたら何もしない
		if( (nCtrlType >= VIDEO_DISP_RGB_R ) &&
		    (nCtrlType <= VIDEO_DISP_RGB_B ) ){
			return( 0 );
		}
	}

	// 調整量設定
	switch( nDataNo ){
	case VIDEO_CHANGE_P10 :
		nData = 10;
		break;
	case VIDEO_CHANGE_P1 :
		nData = 1;
		break;
	case VIDEO_CHANGE_M1 :
		nData = -1;
		break;
	case VIDEO_CHANGE_M10 :
		nData = -10;
		break;
	case VIDEO_CHANGE_ON :
		nData = 1;
		break;
	default :
		nData = 0;
		break;
	}

	// 画質設定値の変更
	if( (nCtrlType>=VIDEO_DISP_INTENCITY) && (nCtrlType<=VIDEO_DISP_CLEARITY) ){
		if ( nCtrlType == VIDEO_DISP_INTENCITY ){
			VideoInfoWk.intencity += nData;
			if ( VideoInfoWk.intencity > 31 ){
				VideoInfoWk.intencity = 31;
			}
			else if ( VideoInfoWk.intencity < -32 ){
				VideoInfoWk.intencity = -32;
			}
		} else if ( nCtrlType == VIDEO_DISP_BRIGHT ){
			VideoInfoWk.bright += nData;
			if ( VideoInfoWk.bright > 63 ){
				VideoInfoWk.bright = 63;
			}
			else if ( VideoInfoWk.bright < -64 ){
				VideoInfoWk.bright = -64;
			}
		} else if ( nCtrlType == VIDEO_DISP_DENSITY ){
			VideoInfoWk.density += nData;
			if ( VideoInfoWk.density > 15 ){
				VideoInfoWk.density = 15;
			}
			else if ( VideoInfoWk.density < -16 ){
				VideoInfoWk.density = -16;
			}
		} else if ( nCtrlType == VIDEO_DISP_CLEARITY ){
			VideoInfoWk.clearity += nData;
			if ( VideoInfoWk.clearity > 127 ){
				VideoInfoWk.clearity = 127;
			}
			else if ( VideoInfoWk.clearity < -128 ){
				VideoInfoWk.clearity = -128;
			}
		}
		// 画質設定
//		nRet = video_contrast( &VideoInfoWk );		//[NSV3 Porting]: TBD
	}
	// NSV51:RGBゲインの値を変更する
	else if( (nCtrlType>=VIDEO_DISP_RGB_R) && (nCtrlType<=VIDEO_DISP_RGB_B) ){
		/* RGBゲインは0に近いと明るい（白）、255に近いと暗い（黒）ので±逆にする */
		nData *= -1;
		if ( nCtrlType == VIDEO_DISP_RGB_R ){
			pVideoRgb->nRgb_R += nData;
			if ( pVideoRgb->nRgb_R > 255 ){
				pVideoRgb->nRgb_R = 255;
			}
			else if ( pVideoRgb->nRgb_R < 0 ){
				pVideoRgb->nRgb_R = 0;
			}
		} else if ( nCtrlType == VIDEO_DISP_RGB_G ){
			pVideoRgb->nRgb_G += nData;
			if ( pVideoRgb->nRgb_G > 255 ){
				pVideoRgb->nRgb_G = 255;
			}
			else if ( pVideoRgb->nRgb_G < 0 ){
				pVideoRgb->nRgb_G = 0;
			}
		} else if ( nCtrlType == VIDEO_DISP_RGB_B ){
			pVideoRgb->nRgb_B += nData;
			if ( pVideoRgb->nRgb_B > 255 ){
				pVideoRgb->nRgb_B = 255;
			}
			else if ( pVideoRgb->nRgb_B < 0 ){
				pVideoRgb->nRgb_B = 0;
			}
		}
		// RGB設定
//		nRet = video_RGBconfig( &VideoInfoWk );		//[NSV3 Porting]: TBD
	}
	// 輪郭設定無し 2001.08.02
	else {
		return( 0 );
	}

	/* エラーチェック＆ビデオ情報を更新 */
	if ( nRet == 0 ){
		wincmn->copyVideoInfopointer(&VideoInfoWk);
	} else {
		switch( nRet ){
		case VIDEO_DRV_NOT_SET :
			nRet = ERR_VIDEO_NOBORD;
			break;
		case VIDEO_DRV_NOT_RES :
			nRet = ERR_VIDEO_NOPRG;
			break;
		case VIDEO_DRV_PAR_ERR :
			nRet = 0;
			break;
		default :
			break;
		}
	}

	return( nRet );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSSensorConsoleOutputの説明\n
* ビデオ制御ボタンの視覚センサーコントロールの信号を出力する\n
*
* @param void		*pHandle	部品ハンドル（未使用）
* @param WORD		wCmdType	コマンドタイプ\n
*								IPPI_EVENT_MOUSE_ON  = マウスON
*								IPPI_EVENT_MOUSE_OFF = マウスOFF
* @param short		nType		I:信号種別
* @param COMMON_DATA	wincmn	外部変数
*								(O:SHIFTボタン押下状態フラグ)
*
* @return short		0 : ビデオ非表示中 or 信号出力／停止成功\n
*					ERR_VIDEO_NOBOAD  : ビデオボード無し\n
*					ERR_VIDEO_NPPRG   : ビデオ入力機能使用不可\n
*
* @note NSV51:SHIFT以外のキーのマウスOFFイベント受け取り時はOFF処理を実行する
*
* @see EventParts(CmdBtn)
*/
short IPSSSensorConsoleOutput(
	void		*pHandle,		// 部品ハンドル
	WORD		wCmdType,		// コマンドタイプ
	short		nType )			// 出力信号種別
{
	int				nRet=0;		// 戻り値
	P_VIDEO_CAPT	pVideoInfo; // ビデオ情報

	// ビデオ表示有無チェック
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if( pVideoInfo == NULL ){
		return( 0 );
	}
	if( pVideoInfo->display == 0 ){
		return( 0 );
	}

	// SHIFTボタンならフラグ変更のみ
	if ( nType == VIDEO_CNS_SHIFT ){
		if ( wCmdType == IPPI_EVENT_MOUSE_ON ){
			wincmn->setnShiftFlg(1);
//			nRet = video_cns_char( 1, nType );		//[NSV3 Porting]: TBD
		} else {
			wincmn->setnShiftFlg(0);
//			nRet = video_cns_char_off( 0, nType );		//[NSV3 Porting]: TBD
		}
		return( nRet );
	}
	
	// SHIFTボタン以外なら信号出力
	// NSV51:全ての信号種別でマウスON/OFFを処理する
	if ( wCmdType == IPPI_EVENT_MOUSE_ON ){
//		nRet = video_cns_char( wincmn->getnShiftFlg(), nType );		//[NSV3 Porting]: TBD
	} else {
//		nRet = video_cns_char_off( wincmn->getnShiftFlg(), nType );		//[NSV3 Porting]: TBD
	}

	return( nRet );
}

//////////////////////////////////////////////////////////////////////////////
//	機能	: 	ビデオ関連エラーメッセージ表示
//	
//	返り値	: 	IDOK
//
//	機能説明: 	ビデオ関連のエラーメッセージを表示する
//				
short WINAPI IPSSVideoError( 
	void		*pHandle,		// 部品ハンドル
	short		nErrCode,		// Videoエラーコード
	short		nCtrl )			// ビデオ制御有無
{
	ASSERT(pHandle != NULL);

	int nRet;
	short				nVideoCtrl;
	P_VIDEO_CAPT		pVideoInfo; // ビデオ情報
	PPANEL_RUN_GLOBAL	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	/* エラー無し */
	if ( nErrCode == 0 ){
		return( IDOK );
	}

	// 常にビデオ制御を行う 2002.01.16 T.Shimizu
	nCtrl = 1;

	// ビデオ表示有無チェック
	nVideoCtrl = nCtrl;
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if ( pVideoInfo ){
		if( pVideoInfo->display == 0 ){
			nVideoCtrl = 0;
		}
	} else {
		nVideoCtrl = 0;
	}

	/* エラーメッセージ表示 */
	nRet = PNLVideoError( pprgGlobal, nErrCode, nVideoCtrl );
	return( (short)nRet );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSSetVideoDispの説明\n
* ビデオ表示状態を$SB15にセットする\n
*
* @param void *pHandle \n
*						I:部品ハンドル
* @param short nFlg \n
*						I:ビデオ状態(0=非表示、1=表示)
*
* @return なし\n
*
* @note NSV51で追加
*
* @see VDO_PartsDataInit、VDO_PartsDataQuit(VideoR)
*/
void WINAPI IPSSSetVideoDisp(void *pHandle, short nFlg){
	if( pHandle == NULL ){
		return;
	}
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
#else
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
#endif
	if( PNLGetNsdVersion(pprgGlobal) >= 0x0510 ){
		PNLSetCB(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCB_VIDEO_DISP, nFlg, 0);
	}
	return;
}
#endif /* LINUX */

//////////////////////////////////////////////////////////////////////////////
//	機能	: 	ビデオ入力方式取得
//	
//	返り値	: 	ビデオ入力方式番号
//
//	機能説明: 	NTSC,PALなどのビデオ入力方式の番号を返す
//				
int WINAPI IPSSVideoInputType( 
	void		*pHandle )		// 部品ハンドル
{
	short				nVideoInput;
	PPANEL_RUN_GLOBAL	pprgGlobal;

#ifdef _LINUX
	ASSERT(pHandle != NULL);
	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	memcpy( &nVideoInput, &pprgGlobal->getprojectdata()->cOemPara[2850], sizeof(short) );
#else
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	pprgGlobal = pudData->pprgGlobal;
	memcpy( &nVideoInput, &pprgGlobal->pprjfileData->cOemPara[2850], sizeof(short) );
#endif

#ifdef CPU_BIGEND
	IPSSChgEndian16( &nVideoInput );
#endif
	
	return( (int)nVideoInput );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetVideoColorの説明\n
* ビデオ表示色を取得する\n
*
* @param void *pHandle \n
*						I:部品ハンドル
* @param short nOption\n
*						I:取得オプション\n
*						( 0=色番号、1=ﾋﾟｸｾﾙ値 )
*
* @return int	nOption=0:色番号 \n
*				nOption=1:ﾋﾟｸｾﾙ値\n
*
* @note NSV51で追加
*
* @see DrawParts(VideoR)
*/
int WINAPI IPSSGetVideoColor( 
	void	*pHandle,			// 部品ハンドル
	short	nOption )
{
	short nVideoColor;
	/* パラメータチェック */
	if( pHandle == NULL ){
		return 0 ;
	}
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	memcpy( &nVideoColor, &pprgGlobal->getprojectdata()->cOemPara[3038], sizeof(short) );
	IPSSChgEndian16( (short *)&nVideoColor );
	if( nOption==1 ){
		if( nVideoColor>=0 && nVideoColor<=255 ){
			nVideoColor = pprgGlobal->getframewindow()->pix[nVideoColor];
		}
	}
#else
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
	memcpy( &nVideoColor, &pprgGlobal->pprjfileData->cOemPara[3038], sizeof(short) );
#endif
	return( nVideoColor );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetVideoBoardの説明\n
* ビデオボード種別を取得する\n
*
* @param void *pHandle \n
*						I:部品ハンドル
*
* @return short ボード種別\n
*
* @note NSV51で追加
*
* @see DrawVideo(VideoR)
*/
short WINAPI IPSSGetVideoBoard( 
	void	*pHandle)			// 部品ハンドル
{
	/* パラメータチェック */
	if( pHandle == NULL ){
		return 0 ;
	}
#ifdef _LINUX
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
#else
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->pprgGlobal;
#endif
	return( PNLGetVideoBoard(pprgGlobal) );
}

/* <<<<< PNL関数 >>>>> *******************************************************/

#ifdef _LINUX
//////////////////////////////////////////////////////////////////////////////
//	機能	: 	ビデオキャプチャー処理実行
//	
//	返り値	: 	キャプチャー結果
//
//	機能説明: 	ビデオキャプチャー処理を呼び出す
//				
int PNLVideoCapture(
	int		nArea,			// キャプチャ位置
	short	nFileMode,		// ファイル更新有無 (0:停止, 1:更新)
	TCHAR	*pFileName,		// キャプチャファイル名
	int		nCnt,			// ファイル数
	int		nStat )			// 保存ファイル名設定
{
	int		nRet;
	char	cFileName[64];

	/* ファイル名をマルチバイトコードに変換 */
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, pFileName, -1,
						 cFileName, 64, NULL, NULL );

	/* ビデオキャプチャ処理実行 */
	/* APT20-374 キャプチャ用引数修正 2002.03.01 T.Shimizu */
	/* APT20-462 OSK殿より→第4ﾊﾟﾗﾒｰﾀは常に１ 2002.03.20 T.Shimizu */
#ifdef VDO_DB
	printf( "video_cap_file(S) (%ld, %s, 1, %ld)\n", nArea, cFileName, nFileMode );
#endif
//	nRet = video_cap_file( nArea, cFileName, nStat, 1 );		//[NSV3 Porting]: TBD
#ifdef VDO_DB
	printf( "video_cap_file(E) [Ret=%d]\n", nRet );
#endif

	return( nRet );
}

//////////////////////////////////////////////////////////////////////////////
//	機能	: 	ビデオ関連エラーメッセージ表示
//	
//	返り値	: 	IDOK
//
//	機能説明: 	ビデオ関連のエラーメッセージを表示する
//				
int WINAPI PNLVideoError( 
	PPANEL_RUN_GLOBAL	pprgGlobal,		// RUN共通情報
	short				nErrCode,		// Videoエラーコード
	short				nCtrl )			// ビデオ制御有無
{
	ASSERT(pprgGlobal != NULL);

	UINT	ulMesID;
	TCHAR	szErrMes[STRING_MAX];
	int		nRet;
	
	/* APT20-301 起動時にメッセージボックス表示済みならCANCELする 2002.02.07 T.Shimizu */
	if( wincmn->getnInitMsgbox() == 1 ){
		wincmn->setnInitMsgbox(2);
	} else if( wincmn->getnInitMsgbox() == 2 ){
		return(IDCANCEL);
	}

	/* MSGBOX表示中は、フラグをクリアしてはいけない */
	if( CheckSystemDialog( CHK_MSGBOX_DISP ) ) {
		/* 表示中 */
		return(IDCANCEL);
	} 

	/* メッセージコード設定 */
	if ( nErrCode < IDS_VIDEO_ERROR ){
		ulMesID = (UINT)nErrCode + IDS_VIDEO_ERROR;
	} else {
		ulMesID = (UINT)nErrCode;
	}

	/* メッセージ文字列取得 */
	LoadString(pprgGlobal->getresourceinstance(), ulMesID, szErrMes, STRING_MAX );

	pprgGlobal->setlockquit(1);
	pprgGlobal->setlockpagechange(1);		// 00.8.26 Page Changeさせないようにしておく
	pprgGlobal->setmessageboxopend(TRUE);		// 00.8.1 MsgBoxが開いているフラグON

	/* 制御有りの場合はビデオ表示停止を実行 */
	if ( nCtrl ){
		video_through( 0 );
	}

	/* ビデオ用エラーメッセージ表示 */
	nRet = MessageBox( pprgGlobal->getframewindow(), szErrMes, 
					   pprgGlobal->getapplicationname(), MB_OK | MB_ICONEXCLAMATION );
	/* 制御有りの場合はビデオ表示停止を実行 */
	if ( nCtrl ){
		video_through( 1 );
		video_refresh( 1 );
	}

	pprgGlobal->setmessageboxopend(FALSE);		// 00.8.1 MsgBoxが開いているフラグOFF
	pprgGlobal->setlockquit(0);
	pprgGlobal->setlockpagechange(0);		// 00.8.26 Page Changeさせないようにしておく end

	return( nRet );
}

/* ======================================================================== */
/**
* PNLGetCaptureFileの説明\n
* $SBによるビデオキャプチャ実行時のファイル名を返す
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通構造体
* @param TCHAR				*pszFileLT	O:ファイル名（左上又は分割なし）
*
* @return int		 0 : ファイル名未作成\n
*					 1 : ファイル名作成
*
* @see StartRunInit() 
*/
int PNLGetCaptureFile(
	PPANEL_RUN_GLOBAL	pprgGlobal,
	TCHAR				*pszFileLT,
	TCHAR				*pszFileLB,
	TCHAR				*pszFileRT,
	TCHAR				*pszFileRB )
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(pszFileLT != NULL);
	ASSERT(pszFileLB != NULL);
	ASSERT(pszFileRT != NULL);
	ASSERT(pszFileRB != NULL);

	short	nBasePage;

	/* パラメータチェック */
	if( pprgGlobal == NULL ){
		return(0);
	}
	nBasePage = pprgGlobal->getchildrunwindow(0)->getcrntpage();

	/* ユーザ画面以外の場合はファイル名を作成しない */
	if( (nBasePage<0) || (nBasePage>PAGE_USER_MAX) ){
		return(0);
	}

	_stprintf( pszFileLT, "%04d_VideoLT_", nBasePage );
	_stprintf( pszFileLB, "%04d_VideoLB_", nBasePage );
	_stprintf( pszFileRT, "%04d_VideoRT_", nBasePage );
	_stprintf( pszFileRB, "%04d_VideoRB_", nBasePage );

	return( 1 );
}

/* ======================================================================== */
/**
* PNLSysVideoCapの説明\n
* プロジェクトファイルデータから$SB24でビデオキャプチャを行なうか\n
* 行なう場合は更新／停止のどちらの保存方法かを返す\n
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通構造体
*
* @return int		-1 : $SB24でキャプチャを行なわない\n
*					 0 : $SB24でキャプチャを行なう（停止）
*					 1 : $SB24でキャプチャを行なう（更新）
*
* @see StartRunInit() 
*/
int PNLSysVideoCap(
	PPANEL_RUN_GLOBAL pprgGlobal )
{
	ASSERT(pprgGlobal != NULL);

	short	nSaveType;

	if( pprgGlobal == NULL ){
		return( VDO_NOCAPTURE );
	}

	/* ビデオキャプチャによる保存方法取得 */
	memcpy( &nSaveType, &pprgGlobal->getprojectdata()->cOemPara[OEM_VIDEOCAP], sizeof(short) );
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&nSaveType );
#endif

	/* 範囲外の場合はキャプチャを行なわない */
	if( (nSaveType<VDO_CAPSTOP) || (nSaveType>VDO_CAPUPDATE) ){
		nSaveType = VDO_NOCAPTURE;
	}
	/* Ver3.0より前のデータではキャプチャを行なわない */
	if( pprgGlobal->getprojectdata()->cOemPara[OEM_NSD_VER1] < 0x03 ){
		nSaveType = VDO_NOCAPTURE;
	}

	return( nSaveType );
}

//////////////////////////////////////////////////////////////////////////////
/**
* PNLReDispVideoの説明\n
* メッセージボックス終了時のビデオ再表示を行う\n
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通構造体
*
* @return なし
*
* @note NSV51で追加
*/
void PNLReDispVideo(
	PPANEL_RUN_GLOBAL pprgGlobal )
{
	WORD			wVideoDisp; // $SB15(ビデオ制御Bit)の状態
	P_VIDEO_CAPT	pVideoInfo; // ビデオ情報

	if( !pprgGlobal ){ return; }
	if( PNLGetNsdVersion(pprgGlobal) >= 0x0510 ){
		wVideoDisp = PNLGetCB(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCB_VIDEO_DISP, 0);
	}else{
		wVideoDisp = 1;
	}
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if ( pVideoInfo ){
		if( wVideoDisp && (pVideoInfo->display==1) ){
			video_through( 1 );
			video_refresh( 1 );
		}
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* PNLVideoInitの説明\n
* 装着されているビデオボードと設定されているビデオボードが一致するか\n
* 確認する
* ビデオ処理実行可能であれば初期化処理を行う
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通構造体
*
* @return short チェック結果\n
*
* @note NSV51で追加 (処理をForOmronRunInitProcsから移動)
*
* @see PNLGetOpenProject()
*/
void PNLVideoInit(
	PPANEL_RUN_GLOBAL pprgGlobal )
{
	int		nRet;
	int		nVideoBoard;

	/**********************************************************************/
	/* ビデオボード初期化処理 (Ver2.0対応時追加 2001.07.26 T.Shimizu)     */
	/* 他の機能の初期化処理はこれより前で実施すること                     */
	/**********************************************************************/
	nRet = video_isAttached();
	/* NSV51:ビデオボード設定を取得し装着されているボードと一致するか確認 */
	/*       Ver1.10以前のプロジェクトはビデオ機能無しとする              */
	nVideoBoard = PNLGetVideoBoard(pprgGlobal);
///printf( "INIT : IPP=%d, Board=%d\n", nVideoBoard, nRet );
	if ( (nRet==0) || (PNLGetNsdVersion(pprgGlobal) <= 0x0110)){
		wincmn->setnVideoBoard(0);			// ビデオボードなし
	} else if ( nRet != nVideoBoard ){
		/* ビデオボード設定異常時はエラー表示する */
		wincmn->setnVideoBoard(0);			// ビデオボードなしとする
		PNLVideoError(pprgGlobal, IDS_VIDEO_UNMATCH, 0);
	} else {
		wincmn->setnVideoBoard(nRet);		// ビデオボードあり
//		video_cap_sig( 0 );					// キャプチャ時のシグナル通知不要		//[NSV3 Porting]: TBD

		/* ビデオ入力プログラム実行確認 */
		nRet = video_isEnable();
		if ( nRet == 0 ){
			wincmn->setnVideoBoard(0);		// ビデオボードなしとする
			PNLVideoError(pprgGlobal, IDS_VIDEO_PRG_ERR, 0);
			return;
		}
		/* ビデオ情報領域の確保 */
		wincmn->setVideoInfo( malloc( sizeof(VIDEO_CAPT) ) );
		if ( wincmn->getVideoInfo() == NULL ){
			// ビデオ情報領域確保エラー
			wincmn->setnVideoBoard(0);		// ビデオボードなしとする
			PNLVideoError(pprgGlobal, IDS_VIDEO_MEM_ERR, 0);
			return;
		}
		/* 領域をクリアしてからINI情報を読み出し */
		wincmn->clearVideoInfo();
		/* 2ch(RGB付き)ﾎﾞｰﾄﾞの場合はframeに固定で0x80をｾｯﾄする */
		if( wincmn->getnVideoBoard() == VIDEO_ATC_NEW ){
			((P_VIDEO_CAPT)wincmn->getVideoInfo())->frame = 0x80;
		}			
//		nRet = video_readSet( (P_VIDEO_CAPT)wincmn->getVideoInfo() );		//[NSV3 Porting]: TBD
		if ( nRet != 0 ){
			/* video.iniが読めなくても処理を続行する 2001.11.05 T.Shimizu */
			;
		}
		/* ビデオボードリセット実行 */
		nRet = video_init( 1, (P_VIDEO_CAPT)wincmn->getVideoInfo() );
		if ( nRet != 0 ){
			wincmn->setnVideoBoard(0);		// ビデオボードなしとする
			if ( nRet == VIDEO_DRV_NOT_RES ){	// ビデオ入力プログラム応答なし
				PNLVideoError(pprgGlobal, IDS_VIDEO_PRG_ERR, 0);
			} else {							// ビデオボード初期化エラー
				PNLVideoError(pprgGlobal, IDS_VIDEO_INIT_ERR, 0);
			}
			free( wincmn->getVideoInfo() );
			wincmn->setVideoInfo(NULL);
		}
	}
	return;
}
#endif /* LINUX */

//////////////////////////////////////////////////////////////////////////////
/**
* PNLGetVideoBoardの説明\n
* ビデオボード種別を取得する\n
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通構造体
*
* @return short ビデオボード種別(0:ﾊﾟﾗﾒｰﾀ異常, 1:4ch, 3:2ch)\n
*
* @note NSV51で追加
*
* @see ForOmronRunInitProcs()
*/
short PNLGetVideoBoard(
	PPANEL_RUN_GLOBAL pprgGlobal )
{
	short	nVideoBoard;

	/* パラメータチェック */
	if( pprgGlobal == NULL ){
		return 0;
	}

#ifdef _LINUX
	/* プロジェクトファイルが無ければ設定なし */
	if( wincmn->getfErrorReadIPP() ){
		return 0;
	}
	memcpy( &nVideoBoard, &pprgGlobal->getprojectdata()->cOemPara[3036], sizeof(short) );
	IPSSChgEndian16( (short *)&nVideoBoard );
#else
	memcpy( &nVideoBoard, &pprgGlobal->pprjfileData->cOemPara[3036], sizeof(short) );
#endif
	if( nVideoBoard == 1 ){
		return( VIDEO_ATC_NEW );		/* 2ch(RGB付き)ボード */
	} else {
		return( VIDEO_ATC_VID );		/* 4ch(RGB無し)ボード */
	}
}

#endif
