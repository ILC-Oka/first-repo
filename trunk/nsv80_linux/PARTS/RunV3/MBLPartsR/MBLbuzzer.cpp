// @(h) MBLfunc.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		マルチ実行機能関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "t_buzzer.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */


/**
 * MBLAllocBuzzerの説明 \n
 * ブザー制御機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocBuzzer( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_BUZZER_RUN ) );
}

/**
 * MBLLoadBuzzerの説明 \n
 * ブザー制御機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : ブザー制御機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadBuzzer( void* pHandle, void* pBuzzer, FILE* fp )			
{
	ASSERT(pBuzzer != NULL);

	// ファイルからブザー停止機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_BUZZER(pBuzzer, fp) != 1 ) {
#else /* SH_4 */
	if( MBLLoadStruct( pBuzzer, sizeof( PANEL_MULTIFUNC_BUZZER_RUN ), fp ) ){
#endif /* SH_$ */
		return 1;
	}

#ifdef CPU_BIGEND
	// ブザー停止機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_BUZZER(pBuzzer);
#endif /* CPU_BIGEND */

	return 0;
}

/**
 * MBLSetAddressBuzzerの説明 \n
 * ブザー制御情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : ブザー制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressBuzzer( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncBuzzerの説明 \n
 * ブザー制御を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : ブザー制御機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 */
MBLRESULT MBLFuncBuzzer( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_BUZZER_RUN pBuzzer = NULL;
	short nBuzzer = 0;
	short nNowErrorBeep = 0;

	pBuzzer = ( PPANEL_MULTIFUNC_BUZZER_RUN )pData;

	IPSSGetBuzzerStatus( pHandle, &nBuzzer, &nNowErrorBeep );

	switch( pBuzzer->wAction ){
	case MBL_BUZZER_ACTION_STOP:	/* ブザー停止 */
		if( IPSSControlBuzzer( pHandle, 0 ) == 0 ){
			if( nBuzzer == 2 && nNowErrorBeep == 0 ){
#ifdef _LINUX
				buz_OFF();
#else /* _LINUX */
				IPSSBuzzerStop();
#endif /* _LINUX */
			}
		}
		break;
	case MBL_BUZZER_ACTION_BUZZER1:	/* 連続ブザー */
		if( IPSSControlBuzzer( pHandle, 1 ) == 0 ){
			if( nBuzzer == 2 && nNowErrorBeep == 0 ){
#ifdef _LINUX
				buz_ON();
#else /* _LINUX */
				IPSSBuzzerStart( 0 );
#endif /* _LINUX */
			}
		}
		break;
	case MBL_BUZZER_ACTION_BUZZER2:	/* 断続ブザー短音 */
		if( IPSSControlBuzzer( pHandle, 2 ) == 0 ){
			if( nBuzzer == 2 && nNowErrorBeep == 0 ){
#ifdef _LINUX
				buz_SHORT();
#else /* _LINUX */
				IPSSBuzzerStart( 2 );
#endif /* _LINUX */
			}
		}
		break;
	case MBL_BUZZER_ACTION_BUZZER3:	/* 断続ブザー長音 */
		if( IPSSControlBuzzer( pHandle, 3 ) == 0 ){
			if( nBuzzer == 2 && nNowErrorBeep == 0 ){
#ifdef _LINUX
				buz_LONG();
#else /* _LINUX */
				IPSSBuzzerStart( 1 );
#endif /* _LINUX */
			}
		}
		break;
	default:
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_BUZZER, 0, PANEL_ERROR_BUG );
		break;
	}

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_BUZZER, pBuzzer->wAction, 0 );	
}

/**
 * MBLFreeBuzzerの説明 \n
 * ブザー制御機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ブザー制御機能情報 \n
 * @return	NONE \n
 */
void MBLFreeBuzzer( void* pHandle, void* pData )
{
	;
}

