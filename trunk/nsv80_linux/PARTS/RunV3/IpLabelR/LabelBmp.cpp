// @(h) LabelBmp.cpp

// @(s)
// ラベルのビットマップ表示処理 (OS-9用)
/*KIMURA 2000/09/07 シートのベクタフォントを表示できない*/
/*KIMURA 2000/09/27 縁取りが消える */
/*KIMURA 2000/10/24 一次BMPファイルが残る*/

#define	_OPT_PROTOS
#include "partscommoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


short LBL_GetBitmap( void *pHandle, void **pBmpTbl, long lBmpSize, FILE *fp, short nNo, short nDraw )
{
	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL)pHandle;

	ASSERT(pHandle != NULL);

	PPANEL_DATA 		ppdData  = pPnlData->getpdData();			//	部品データ
	char				*cBuf;
	LABEL_BMP	BmpHead; /* NS_V11-111 2001.06.11 T.Shimiz */

	ASSERT(pBmpTbl != NULL);
	//////////////////////////////////////////////
	//ファイルのサイズ分メモリを取得する
	cBuf = (char *)malloc( lBmpSize );
	if ( cBuf == NULL ){
		*pBmpTbl = NULL;	
		return( -1 );
	}
	//////////////////////////////////////////////
	//画面データからビットマップを取得する
	IPSSfread( cBuf, lBmpSize, 1, fp );
	/* NS_V11-111 2色BMPで前色と背景色が同じ時(背景は非表示)は背景色を変更する 2001.06.11 T.Shimizu↓ */
	/*			  0-252 → 背景色Noにパレット番号+1する ／ 253以上 → 0にする  */
	if ( nDraw==0 ){
		memcpy( &BmpHead, cBuf, sizeof(BmpHead) );
		/* エンディアンの関係で2色BMPを0x0001を0x0100でチェックする */
		if ( BmpHead.BmpBitCnt == 0x0100 ){
			if ( BmpHead.FontCol[3] == BmpHead.BackCol[3] ){
				if ( BmpHead.BackCol[3] >= 253 ) BmpHead.BackCol[3] = 0;
				else							 BmpHead.BackCol[3] += 1;
				memcpy( cBuf, &BmpHead, sizeof(BmpHead) );
			}
		}
	}

	//ポインタを返す
	*pBmpTbl = cBuf;	
	return( 0 );
}

short LBL_DispBitmap( void *pHandle, AGSWINDOW_SYS *agsGS, RECT *prBounds, void *pBmpFile, long lBmpSize, short nFrame )
{
	/* KIMURA 2000/09/27 縁取りが消える */
	/* 縁取り線１ドット分描画開始位置をずらす */
	RECT rDisp;

	if(pBmpFile == NULL) return(-1);	// 00.11.28 K.Konomi error check 追加

	ASSERT(prBounds != NULL);

	/* KIMURA 2000/09/27 縁取りが消える */
	/* 縁取り線１ドット分描画開始位置をずらす */
	rDisp = *prBounds;
	/* NS_V11-21 周辺枠、縁取りが無い時は補正不要 2001.06.15 T.Shimizu↓ */
	if ( nFrame ){				/* 周辺枠、縁取り有り */
		rDisp.left++;
		rDisp.top++;
	}
	IPSSDispMemBmp( pHandle, agsGS, pBmpFile, &rDisp, 0, 0, 0 ); 

	return( 0 );
}

void LBL_FreeBitmap( void *pBmpFile )
{
	if ( pBmpFile ){
		free( pBmpFile );
	}
}

