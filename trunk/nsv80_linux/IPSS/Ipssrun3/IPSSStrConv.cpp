/*
 *@file IPSSStrConv.cpp
 *文字列変換用共通関数群を集めたもの
 *2003.02.24 RUN Ver 4.00  S.Nakata
*/
// ============================================================================
// @(h) IPSSStrConv.cpp		   ver 1.00 ( RUN ﾘﾘｰｽﾊﾞｰｼﾞｮﾝ 4.00 20003.02.24 S.Nakata )

// @(s) 文字列変換用共通関数群を集めたもの
// 

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "PnlDlog.h"

#include "EndChg.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/**
 * エコーバック文字列変換関数です。\n
 * 指定された文字数分、'*'で埋めた文字列を作成する。\n
 *
 * @param void   *pHandle \n
 *         O: 部品ハンドルのポインタ(未使用)  \n
 * @param _TCHAR   *pszString \n
 *         O: '*'でエコーバックされた文字列バッファのポインタ（ＮＵＬＬポインタの場合は、変換なし）  \n
 * @param _TCHAR   *pszInput \n
 *         I: エコーバックする文字列バッファのポインタ \n
 *            ※nStrLen>0の場合は、NULL指定でも可とする
 * @param size_t   nStrLen \n
 *         I: '*'でエコーバックする文字列サイズ（最大pszStringのサイズ分指定する）  \n
 *			  ※0指定時、pszInputサイズ分変換しスペース部はエコーバックさせない \n
 *
 * @return int エコーバックする文字列サイズ（バイト数）\n
 *			   =0:変換なし。
 *
 * @see DispParts():文字列表示＆入力,DrawParts():数値表示＆入力
 * @note 2003.02.26 V4.0追加機能改善対応で追加 
 */
int IPSSStrToEchoAsta(	void 	*pHandle,
						_TCHAR 	*pszString,
						_TCHAR 	*pszInput,
						size_t 	nStrLen )
{
	int	i;
	int nlen=0;

	if ( pszString==NULL ) {
		return 0;
	}
	
	nlen = (int)nStrLen;
	/// エコーバックする文字サイズが０の時は、エコーバックする文字列の長さを求める
	if ( nlen == 0 ) {
		if ( pszInput==NULL ) {
			return 0;
		}
		nlen = _tcslen(pszInput);
		if( nlen == 0 ){
			return 0;
		}
		/// スペースは、そのまま
		for ( i = 0; i < nlen; i++ ) {
			if ( pszInput[i] != _T(' ') ) {
				pszString[i] = _T('*');
			}
		}
	} else {
		// 文字サイズ分、'*'で埋める
		for(i=0;i<nlen;i++){
			pszString[i] = _T('*');
		}
	}
	return nlen;

}
