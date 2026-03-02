#include <stdlib.h>
#include <string.h>
#include <rle.h>

/*

データの並び

  １ラスター目のインデックス
  ２ラスター目のインデックス
  ・・・・・・
　ｎ－１ラスター目のインデックス
  ｎラスター目のインデックス
  コード｜データ｜データ｜･･｜コード｜データ｜データ｜0=終端	←１ラスター
  コード｜データ｜データ｜･･｜コード｜データ｜データ｜0=終端	←２ラスター
　・・・・
  コード｜データ｜データ｜･･｜コード｜データ｜データ｜0=終端	←ｎ－１ラスター
  コード｜データ｜データ｜･･｜コード｜データ｜データ｜0=終端	←ｎラスター

　・コード（1byte）
      0bit タイプ 0:圧縮なしデータ 1:圧縮ありデータ
	1-7bit サイズ 1～127
	 
　・データ（サイズはnBitPerDataに依存）

*/

/*
 * 機能
 *			RLEエンコード
 *
 * 形式
 *			EncodeRLE( unsigned char *pSrcData, short nWidth,
 *				short nHeight, long lSrcSize, short nBitPerData,
 *				char cEndian, short nUseKey, unsigned char *pKey,
 *				unsigned char *pDstData, long *lDstSize, short *pStatus)
 *
 * 引数
 *			(i) unsigned char *pSrcData		: 元データ
 *			(i) short nWidth				: 元データの幅
 *			(i) short nHeight				: 元データの高さ
 *			(i) long lSrcSize				: 元データのサイズ(byte)
 *			(i) short nBitPerData			: １データのビット数
 *			(i) char cEndian				: エンディアン(0:リトル　1:ビック)
 *			(i) short nUseKey				: キー（透過色）を使うか 0以外:使う
 *			(i) unsigned char *pKey			: キー（透過色）
 *			(o) unsigned char *pDstData		: 変換後データ
 *			(o) long *lDstSize				: 変換後データのサイズ
 *			(o) short *pStatus				: イメージステータス
 *
 * 戻り値
 *			FALSE	:エラー
 *			TRUE	:正常完了
 *
 * 入力
 *			なし
 *
 * 出力
 *			なし
 *
 * 機能説明
 *			RLEエンコードする
 *
 * 履歴
 *          作成/改定日 担当者	改定内容
 *          ---------------------------------------------------------
 *          '05.10.21   myoi	圧縮アルゴリズム変更対応 Ver.1.02
 *								セクションの「未使用」フラグを廃止し、
 *								セクションあたりの最大収容ドット数を63から127に拡張
 *          '05.04.06   sugaya	圧縮アルゴリズム変更対応 Ver.1.01
 *								ラスター毎にインデックスを作成する
 *          '??.??.??   ????	新規作成 Ver.1.00
 *								nBitPerDataが 8or16の場合に対応
 */
short EncodeRLE( unsigned char *pSrcData, short nWidth, short nHeight, long lSrcSize, short nBitPerData, char cEndian, short nUseKey, unsigned char *pKey, unsigned char *pDstData, long *lDstSize, short *pStatus)
{
	short			nDataSize;		/* １データサイズ */
	unsigned char	*pSrcNow;		/* 処理中ポインタ */
	unsigned char	*pNextRaster;	/* 次行の先頭データポインタ */
	unsigned char	*pSrcChkNow;	/* 比較元データポインタ */
	unsigned char	*pSrcChkNext;	/* 比較先データポインタ */
	unsigned long	*pIndex;		/* インデックスポインタ */
	unsigned char	*pNowSec;		/* 格納先データセクションポインタ */
	unsigned char	*pNowData;		/* 格納先データポインタ */
	int				CmpCnt;			/* 圧縮ありデータ数 */
	unsigned char	nType;			/* セクションコード */
	short			nHcnt;			/* 行カウンタ */
	unsigned long	nOffset;
	
	nDataSize = (nBitPerData + 7) / 8;
	*pStatus = GRF_STATUS_LONG_INDEX;

	pNextRaster = pSrcData;
	pIndex   = (unsigned long *)pDstData;
	pNowSec  = pDstData + (sizeof(unsigned long) * nHeight);
	pNowData = pNowSec + sizeof(unsigned char);
	
	for(nHcnt = 0 ; nHcnt < nHeight ; nHcnt++)
	{
		/* インデックスポインタ更新 */
		*pIndex = (unsigned long)((unsigned char *)pNowSec - pDstData);
		pIndex++;

		/* 圧縮前イメージのポインタ設定 */
		pSrcNow = pNextRaster;
		pNextRaster = pSrcNow + (nDataSize * nWidth);
	
		/* 変数初期化 */
		*pNowSec = 0;
		nType = (unsigned char)-1;	/* TYPE_UNKNOWN */

		/* １行処理 */
		while(pSrcNow < pNextRaster)
		{
			/* セクションの最大値チェック */
			if(SECTION_LENGTH_MAX <= (*pNowSec & ~RLE_CODE_MASKBIT))
			{
				/* 1セクションのドット限界が来たのでセクションを切りなおす */

				/* セクションタイプを不定にする */
				nType = (unsigned char)-1;	/* TYPE_UNKNOWN */

				/* 格納先ポインタ更新 */
				pNowSec = pNowData;
				*pNowSec = 0;
				pNowData = pNowSec + sizeof(unsigned char);
			}

			CmpCnt = 1;
			pSrcChkNow  = pSrcNow;
			pSrcChkNext = pSrcNow + nDataSize;

			/* 同一データチェック */
			while((pSrcChkNext < pNextRaster) && (memcmp(pSrcChkNow, pSrcChkNext, nDataSize) == 0))
			{
				CmpCnt++;
				pSrcChkNow  = pSrcChkNext;
				pSrcChkNext = pSrcChkNow + nDataSize;

				/* 最大格納数の場合は処理中断 */
				if(SECTION_LENGTH_MAX <= CmpCnt)
				{
					break;
				}
			}

			/* 圧縮可能データ(連続データ) または 透過色の場合 */
			if(COMPRESS_MIN <= CmpCnt || ( (nUseKey) && (memcmp(pSrcNow, pKey, nDataSize) == 0)) )
			{
				/* 新たになセクション用にポインタを遷移させる */
				if(nType == RLE_CODE_NORMAL)
				{
					pNowSec = pNowData;
					*pNowSec = 0;
					pNowData = pNowSec + sizeof(unsigned char);
				}

				nType = RLE_CODE_COMPRESS;

				*pNowSec = RLE_CODE_COMPRESS | CmpCnt;
				
				if(cEndian)		/* ビッグエンディアン */
				{
					switch(nDataSize)
					{
					case	1:
						pNowData[0] = pSrcNow[0];
						break;
					case	2:
						pNowData[0] = pSrcNow[1];
						pNowData[1] = pSrcNow[0];
						break;
					case	3:
						pNowData[0] = pSrcNow[2];
						pNowData[1] = pSrcNow[1];
						pNowData[2] = pSrcNow[0];
						break;
					default:
						break;
					}
				}
				else			/* リトルエンディアン */
				{
					memcpy(pNowData, pSrcNow, nDataSize);
				}

				pSrcNow  += (nDataSize * CmpCnt);

				pNowData += nDataSize;
				pNowSec = pNowData;
				*pNowSec = 0;
				pNowData = pNowSec + sizeof(unsigned char);
			}
			/* 非圧縮(非連続データ)の場合 */
			else
			{
				/* セクションを更新して非連続データに続きを格納する */
				nType = RLE_CODE_NORMAL;

				CmpCnt = *pNowSec & ~RLE_CODE_MASKBIT;
				CmpCnt++;

				*pNowSec = RLE_CODE_NORMAL | CmpCnt;
				
				if(cEndian)		/* ビッグエンディアン */
				{
					switch(nDataSize)
					{
					case	1:
						pNowData[0] = pSrcNow[0];
						break;
					case	2:
						pNowData[0] = pSrcNow[1];
						pNowData[1] = pSrcNow[0];
						break;
					case	3:
						pNowData[0] = pSrcNow[2];
						pNowData[1] = pSrcNow[1];
						pNowData[2] = pSrcNow[0];
						break;
					default:
						break;
					}
				}
				else			/* リトルエンディアン */
				{
					memcpy(pNowData, pSrcNow, nDataSize);
				}

				
				pSrcNow  += nDataSize;
				pNowData += nDataSize;
			}
		}

		/* ラスター終端コード設定 */
		if(nType == RLE_CODE_NORMAL)
		{
			*pNowData = 0x00;
			pNowData++;
		}
		else
		{
			*pNowSec = 0x00;
		}

		/* 次ラスターポインタ設定 */
		pNowSec = pNowData;
		pNowData = pNowSec + sizeof(unsigned char);
	}

	*lDstSize = (pNowSec - pDstData);

	/* インデックス再作成(long → short判定) */
	if(0 < nHeight)
	{
		nOffset = *(unsigned long *)(pDstData + (sizeof(unsigned long) * (nHeight - 1)));

		if(nOffset <= 0x0000FFFF)
		{
			for(nHcnt = 0 ; nHcnt < nHeight ; nHcnt++)
			{
				nOffset = *(unsigned long *)(pDstData + (sizeof(unsigned long) * nHcnt));
				*(unsigned short *)(pDstData + (sizeof(unsigned short) * nHcnt)) = (unsigned short)(nOffset - (sizeof(unsigned short) * nHeight));
			}

			memmove((pDstData + (sizeof(unsigned short) * nHeight)),
					(pDstData + (sizeof(unsigned long ) * nHeight)),
					(*lDstSize - (sizeof(unsigned long) * nHeight)));

			*lDstSize -= (sizeof(unsigned short) * nHeight);
			*pStatus |= GRF_STATUS_SHORT_INDEX;
		}
	}

	/* インデックス部のビッグエンディアン変換 */
	if(cEndian) {
		unsigned char *	pcSrc;
		unsigned char *	pcDst = (unsigned char *)pDstData;

		/* ビッグエンディアンの場合 */
		if((*pStatus) & GRF_STATUS_SHORT_INDEX) {
			/* インデックスがshortサイズの場合	*/
			unsigned short		sIndex;

			pcSrc = (unsigned char *)&sIndex;
			for(nHcnt = 0; nHcnt < nHeight; nHcnt++) {
				sIndex = *(unsigned short *)pcDst;
				pcDst[1] = pcSrc[0];	/* 最上位バイト */
				pcDst[0] = pcSrc[1];	/* 最下位バイト */
				pcDst += sizeof(unsigned short);
			}
		} else {
			/* インデックスがlongサイズの場合 */
			unsigned long		lIndex;

			pcSrc = (unsigned char *)&lIndex;
			for(nHcnt = 0; nHcnt < nHeight; nHcnt++) {
				lIndex = *(unsigned long *)pcDst;
				pcDst[3] = pcSrc[0];	/* 最上位バイト */
				pcDst[2] = pcSrc[1];
				pcDst[1] = pcSrc[2];
				pcDst[0] = pcSrc[3];	/* 最下位バイト */
				pcDst += sizeof(unsigned long);
			}
		}
	}

	return TRUE;
}
