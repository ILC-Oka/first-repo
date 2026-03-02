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
#include "nsconst.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#else
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );
#endif /* LINUX */

/**
 * MBLAllocKeyの説明 \n
 * キー送信制御機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocKey( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_KEYBTN_RUN ) );
}

/**
 * MBLLoadKeybtnの説明 \n
 * キー送信機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : キー送信機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadKeybtn( void* pHandle, void* pData, FILE * fp )			
{
	PPANEL_MULTIFUNC_KEYBTN_RUN pKeybtn;

	pKeybtn = ( PPANEL_MULTIFUNC_KEYBTN_RUN )pData;

	// ファイルからキーボタン機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_KEYBTN(pKeybtn, fp) != 1 ) {
#else /* SH_4 */
	if( MBLLoadStruct( pKeybtn, sizeof( PANEL_MULTIFUNC_KEYBTN_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// ファイルからキーボタン機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_KEYBTN(pKeybtn);
#endif /* CPU_BIGEND */

	pKeybtn->szSendStr = NULL;

	if (pKeybtn->nType == 2) { //送信ﾀｲﾌﾟが2:特定文字列
		if (pKeybtn->wStrLen > 0) { //特定文字列があり
			WCHAR* pStr = (WCHAR*)calloc(1, (pKeybtn->wStrLen+1)*sizeof(WCHAR));
			if (pStr == NULL) {
				return 1;
			}

			if (IPSSfread(pStr, ( pKeybtn->wStrLen + 1 ) * sizeof( WCHAR ), 1, fp) != 1) {
				MBL_MEM_FREE( pStr );
				return 1;
			}
#ifdef CPU_BIGEND
			for (int i=0; i<pKeybtn->wStrLen; i++) {
				IPSSChgEndian16((short*)&pStr[i]);
			}
#endif /* CPU_BIGEND */
			MBLW2T( pStr, &pKeybtn->szSendStr );
			MBL_MEM_FREE( pStr );
		}else{
			pKeybtn->szSendStr = NULL;
		}
	}
	return 0;
}

/**
 * MBLSetAddressKeyの説明 \n
 * キー送信情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : キー送信機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressKey( void* pHandle, void* pData, short nSynchronized, short nType )
{
	;
}

/**
 * MBLFuncKeyの説明 \n
 * キー送信を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	WORD		wType \n
 *				I : 動作タイミング \n
 * @param	void*		pData \n
 *				I : キー送信機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果 \n
 * @todo 1. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合ﾓﾆﾀの先頭は文字列長が入るため考慮する
 */
MBLRESULT MBLFuncKey( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	ASSERT(pData != NULL);
	PPANEL_MULTIFUNC_KEYBTN_RUN pMem 		= (PPANEL_MULTIFUNC_KEYBTN_RUN)pData;
	short 						nPage 		= 0;
	unsigned short 				nAction 	= 0;
	short 						nCode[2]	={0};
	short 						*nBuffer 	= NULL; 
	long 						lRet 		= 0;
	void						*pSendData 	= NULL;

	if( pMem->nDes == 0 ){			// 0:ﾌｫｰｶｽ入力欄
		nPage = -2;	
	}else if( pMem->nDes == 1 ){	// 1:指定入力欄
		if ( !((pMem->nType == 1)&& (pMem->wCode+1 == 7 || pMem->wCode+1 == 8) ) ){
			lRet = IPSSSetFocus( pHandle, (short)pMem->wNo );
			if( lRet != 0 ){
				return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_KEYBTN, 0, PANEL_ERROR_NOPARTS );
			}
		}
		nPage = -3;
	}
	switch(pMem->nType){
		case 0:							// 0:銘板送信
			nAction = 1;
			pSendData = NULL;
			break;
		case 1:							// 1:制御コード
			nAction = 2;
			nCode[0] = pMem->wCode+1;	
			nCode[1] = pMem->wNo;
			pSendData = nCode;
			break;	
		case 2:							// 2:特定文字列
			nAction = 0;
			pSendData = (void*)pMem->szSendStr;
			if(pMem->wStrLen == 0){	
				pSendData = NULL;
			}
			break;
		case 3:							// 3:特定文字列間接指定送信
		{								//[NSV3 Porting]: to resolve cross initialization error
			int nBufSize = 0;
			BOOL bSpecFlag = FALSE;
			nAction = 3;	
			/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
			if( IPSSCheckExistenceSTAdreess( pHandle, &pMem->addressSendBin ) ) {
				nBufSize = pMem->wBinLen + 1;		// ﾜｰﾄﾞ位置0分のサイズ加算
				bSpecFlag = TRUE;
			} else {
				nBufSize = pMem->wBinLen;
				bSpecFlag = FALSE;
			}
							
			nBuffer = (short*)calloc(nBufSize+1,sizeof(short));
			pSendData = (void*)nBuffer;

#ifdef _LINUX
			PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
#endif
			/// 送信データ読み出し
			IPSSGetMemData( pHandle, &pMem->addressSendBin, pSendData, nBufSize, 0, CHECK_BYTE_CHANNEL, false );
#ifdef _LINUX
			PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
#endif
			/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
			if(  bSpecFlag ) {
				WORD nByte = 0;
				char *pBuf = (char *)pSendData;
				memcpy(&nByte, pBuf, sizeof(WORD));
				if( nByte < ((nBufSize-1)*2) ) {			// 格納ｻｲｽﾞが小さい場合
					memset(&pBuf[2+nByte],0,2);				// 終端にNULL入れる(UNICODEの場合考慮)
				}
				pSendData = (void*)&pBuf[2];			// 文字列の位置から送信する
			}
#ifndef _LINUX
			WCHAR *wc = ( WCHAR* )pSendData;
			switch( IPSSGetInputUnicode( pHandle ) )
			{
				default:
				case PARTS_CHARCODE_UTF16:		// UTF16
				case PARTS_CHARCODE_UTF8:		// UTF8
					// UTF16、UTF8はバイトオーダーは関係ないので、入替えは行わない。
					break;
				case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
					// [マルチバイトコード/ユニコードの上位下位8ビットを入れ換える]
					for( int i = 0; i < pMem->wBinLen; i++ ){
						wc[i] = ( ( WORD )( wc[i] >> 8 ) & 0xffL ) | ( ( WORD )( wc[i] & 0xffL ) << 8 );
					}
					break;
			}
#endif
			}
			break;
		default:
			printf("MBLFuncKey 未サポート(nType=%d)\n",pMem->nType);
			break;
	}
	
	lRet = IPSSSendData2Parts( pHandle, nPage, nAction, pSendData );
	
//	printf("MBLFuncKey nType=%d, nAction=%d,IPSSSendData2Parts[lRet:%d]\n", pMem->nType,nAction,lRet);
	
	MBL_MEM_FREE( nBuffer );

	/* 正常終了 */
	if( lRet == 0 ){
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_KEYBTN, 0, 0 );
	/* 異常発生  */
	}else{
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_KEYBTN, 0, PANEL_ERROR_NOPARTS );
	}
}

/**
 * MBLFreeKeyの説明 \n
 * キー送信機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : キー送信機能情報 \n
 * @return	NONE \n
 */
void MBLFreeKey( void* pHandle, void* pData )
{
	PPANEL_MULTIFUNC_KEYBTN_RUN pMem = (PPANEL_MULTIFUNC_KEYBTN_RUN)pData;

	MBL_MEM_FREE( pMem->szSendStr );
}
