// @(h) MBLfunc.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		マルチ実行機能関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

/////////////////////////////////////////////////////////////////////////////
/**
* 視覚ｾﾝｻｰｺﾝﾄﾛｰﾙ-SHIFTが設定されているかﾁｪｯｸ\n
*
* @param	PPANEL_BUTTON3_RUN	partsData	I : 部品ハンドル \n
*
* @return	TRUE	:設定
*			FALSE	:別設定
*
* @see	EventParts
*
* @note		2008-09-09 NSV810 NS15対応ｼｽﾃﾑﾒﾆｭｰ　Video制御ﾎﾞﾀﾝのｵﾙﾀﾈｰﾄ化のため作成
*/
BOOL	MBLIsVideoShiftSetting(void* pHandle, void* pData)
{
	PPANEL_MULTIFUNC_VIDEOCTRL_RUN	pVideoCtrl = (PPANEL_MULTIFUNC_VIDEOCTRL_RUN)pData;
	if (NULL != pVideoCtrl) {
		if (MBL_VIDEO_OUTPUT == pVideoCtrl->wCtrlType) {
			if (VIDEO_CNS_SHIFT == pVideoCtrl->nOption1) {
				return(TRUE);
			}
		}
	}
	return(FALSE);
}

/**
 * MBLAllocVideoの説明 \n
 * 文字列セット機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocVideo( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_VIDEOCTRL_RUN ) );
}

/**
 * MBLLoadVideoの説明 \n
 * ビデオ制御機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : ビデオ制御機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadVideo( void* pHandle, void* pData, FILE* fp )			
{
	PPANEL_MULTIFUNC_VIDEOCTRL_RUN	pVideoCtrl	= NULL;
	TCHAR**							ppszFile	= NULL;
	WCHAR*							pszFile		= NULL;
	short							nPos		= 0;
	int								i			= 0;
	int								j			= 0;

	pVideoCtrl = ( PPANEL_MULTIFUNC_VIDEOCTRL_RUN )pData;

	// ファイルからVideo制御機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_VIDEOCTRL(pVideoCtrl, fp) != 1 ) {
#else /* SH_4 */
	if( MBLLoadStruct( pVideoCtrl, sizeof( PANEL_MULTIFUNC_VIDEOCTRL_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// Video制御機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_VIDEOCTRL(pVideoCtrl);
#endif /* CPU_BIGEND */

	pVideoCtrl->pszFileLT = NULL;
	pVideoCtrl->pszFileLB = NULL;
	pVideoCtrl->pszFileRT = NULL;
	pVideoCtrl->pszFileRB = NULL;
		
	if( pVideoCtrl->wCtrlType == MBL_VIDEO_CAPTURE ){

		for( i = 0; i < 4; i++ ){
			switch( i ){
			case 0:
				nPos		= pVideoCtrl->nPosLT;
				ppszFile	= &pVideoCtrl->pszFileLT;
				break;
			case 1:
				nPos		= pVideoCtrl->nPosLB;
				ppszFile	= &pVideoCtrl->pszFileLB;
				break;
			case 2:
				nPos		= pVideoCtrl->nPosRT;
				ppszFile	= &pVideoCtrl->pszFileRT;
				break;
			case 3:
				nPos		= pVideoCtrl->nPosRB;
				ppszFile	= &pVideoCtrl->pszFileRB;
				break;
			default:
				return 1;
			}
			if( nPos ){
				pszFile = ( WCHAR* )calloc( 1, ( MAX_CAPFILE_NAME + 1 ) * sizeof( WCHAR ) );
				if( pszFile == NULL ){
					return 1;
				}
				if( IPSSfread( pszFile, ( ( MAX_CAPFILE_NAME + 1 ) * sizeof( WCHAR ) ), 1, fp ) != 1 ){
					MBL_MEM_FREE( pszFile );
					return 1;
				}			
#ifdef CPU_BIGEND
				// 左上キャプチャファイルエンディアン変換
				for( j = 0; j < MAX_CAPFILE_NAME; j++ ){
					IPSSChgEndian16( ( short* )&( pszFile[j] ) );
				}
#endif /* CPU_BIGEND */
				MBLW2T( pszFile, ppszFile );
				MBL_MEM_FREE( pszFile );
			}
		}
	/* ビデオ画質調整 */
	}else if( pVideoCtrl->wCtrlType == MBL_VIDEO_CONTROL ){
		;
	}else{
	/* 視覚ｾﾝｻｰｺﾝｿｰﾙ出力 */
		switch( pVideoCtrl->nOption1 ){
		case 0:	pVideoCtrl->nOption1 = VIDEO_CNS_ESC;
			    break;
		case 2:	pVideoCtrl->nOption1 = VIDEO_CNS_ENT;
			    break;
		case 3:	pVideoCtrl->nOption1 = VIDEO_CNS_UP;
			    break;
		case 4:	pVideoCtrl->nOption1 = VIDEO_CNS_DOWN;
			    break;
		case 5:	pVideoCtrl->nOption1 = VIDEO_CNS_LEFT;
			    break;
		case 6:	pVideoCtrl->nOption1 = VIDEO_CNS_RIGHT;
			    break;
		default: break;
		}
	}	

	return 0;
}

/**
 * MBLSetAddressVideoの説明 \n
 * ビデオ制御機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : ビデオ制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressVideo( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncVideoの説明 \n
 * ビデオ制御を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : ビデオ制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 *
 * @todo 1. 2008.09.09 [NSV810] NS15対応ｼｽﾃﾑﾒﾆｭｰ SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応
 */
MBLRESULT MBLFuncVideo( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
#ifdef _LINUX

	short nRet = 0;
	int	  nParam=0;

	PPANEL_MULTIFUNC_VIDEOCTRL_RUN pVideoCtrl = ( PPANEL_MULTIFUNC_VIDEOCTRL_RUN )pData;
	/* ビデオキャプチャ */
	if( pVideoCtrl->wCtrlType == MBL_VIDEO_CAPTURE ){
		nRet = IPSSVideoCaption( pHandle, 0, 0, pVideoCtrl->nType,
								 pVideoCtrl->nPosLT ? pVideoCtrl->pszFileLT : NULL,
								 pVideoCtrl->nPosLB ? pVideoCtrl->pszFileLB : NULL,
								 pVideoCtrl->nPosRT ? pVideoCtrl->pszFileRT : NULL,
								 pVideoCtrl->nPosRB ? pVideoCtrl->pszFileRB : NULL );
		if ( ( nRet != 0 ) && ( nRet != ERR_VIDEO_CAPTURE ) ){
			IPSSVideoError( pHandle, nRet, 1 );
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_VIDEOCTRL, pVideoCtrl->wCtrlType, PANEL_ERROR_VIDEO );			
		} else {
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_VIDEOCTRL, pVideoCtrl->wCtrlType, 0 );
		}
	/* ビデオ画質調整 */
	}else if( pVideoCtrl->wCtrlType == MBL_VIDEO_CONTROL ){
		nRet = IPSSVideoDispControl( pHandle, 0, pVideoCtrl->nOption1, pVideoCtrl->nOption2 );
		if ( nRet != 0 ){
			IPSSVideoError( pHandle, nRet, 1 );
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_VIDEOCTRL, pVideoCtrl->wCtrlType, PANEL_ERROR_VIDEO );
		} else {			
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_VIDEOCTRL, pVideoCtrl->wCtrlType, 0 );
		}
	/* 視覚ｾﾝｻｰｺﾝｿｰﾙ出力 */
	}else{
		/*todo 1. [NSV810] NS15対応ｼｽﾃﾑﾒﾆｭｰ SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応*/
		if (
			(TRUE == IPSSIsAnalogTouchPanel()) &&					/*ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ（XGA）*/
			(TRUE == MBLIsVideoShiftSetting(pHandle, pData))		/*SHIFTｷｰ設定*/
			) {
			if( wType == MULTIFUNC_CATEGORY_TOUCHON ) {
				PPANEL_MULTIFUNC_PARTS_RUN	pData = (PPANEL_MULTIFUNC_PARTS_RUN)IPSSGetMyData(pHandle);
				/*ﾎﾞﾀﾝの状態で送信するﾃﾞｰﾀを変化させる*/
				if (1 == pData->nState) {
					nParam = 0;		/*MOUSE_ON時*/
				}
				else {
					nParam = 1;		/*MOUSE_OFF時*/
				}
			}
			else {
				/*OFF時は無処理*/
				return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_VIDEOCTRL, pVideoCtrl->wCtrlType, 0 );
			}
		}
		else {
			if( wType == MULTIFUNC_CATEGORY_TOUCHON ) {
				nParam=0;
			} else {
				nParam=1;
			}
		}
		nRet = IPSSSensorConsoleOutput( pHandle, nParam, pVideoCtrl->nOption1 );
		if ( nRet != 0 ){
			IPSSVideoError( pHandle, nRet, 1 );
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_VIDEOCTRL, pVideoCtrl->wCtrlType, PANEL_ERROR_VIDEO );
		} else {
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_VIDEOCTRL, pVideoCtrl->wCtrlType, 0 );
		}		
	}

#else /* _LINUX */

	short nRet = 0;
	PPANEL_MULTIFUNC_VIDEOCTRL_RUN pVideoCtrl = ( PPANEL_MULTIFUNC_VIDEOCTRL_RUN )pData;
	/* ビデオキャプチャ */
	if( pVideoCtrl->wCtrlType == MBL_VIDEO_CAPTURE ){
		;
	/* ビデオ画質調整 */
	}else if( pVideoCtrl->wCtrlType == MBL_VIDEO_CONTROL ){
		;
	/* 視覚ｾﾝｻｰｺﾝｿｰﾙ出力 */
	}else{
		;
	}
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_VIDEOCTRL, pVideoCtrl->wCtrlType, 0 );

#endif /* _LINUX */
 
}

/**
 * MBLFreeVideoの説明 \n
 * ビデオ機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ビデオ切換機能情報 \n
 * @return	NONE \n
 */
void MBLFreeVideo( void* pHandle, void* pData )
{
	PPANEL_MULTIFUNC_VIDEOCTRL_RUN pVideoCtrl = NULL;

	pVideoCtrl = ( PPANEL_MULTIFUNC_VIDEOCTRL_RUN )pData;
	MBL_MEM_FREE( pVideoCtrl->pszFileLT );
	MBL_MEM_FREE( pVideoCtrl->pszFileLB );
	MBL_MEM_FREE( pVideoCtrl->pszFileRT );
	MBL_MEM_FREE( pVideoCtrl->pszFileRB );

}
