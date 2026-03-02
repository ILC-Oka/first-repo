#ifndef _RLE_H_
#define _RLE_H_
#include "gprivate.h"
#include "gutility.h"

#ifdef __cplusplus
extern "C" {
#endif

#if		(GD_USE_IMAGE_TRANS == 0)
#define RLE_CODE_MASKBIT 0xc0
#define RLE_CODE_BLANK 0x00
#define RLE_CODE_NORMAL 0x40
#define RLE_CODE_COMPRESS 0xc0

#define		SECTION_LENGTH_MAX		63
#define		COMPRESS_MIN			3
#else /*(GD_USE_IMAGE_TRANS == 0)*/
#define RLE_CODE_MASKBIT 0x80
#define RLE_CODE_NORMAL 0x00
#define RLE_CODE_COMPRESS 0x80

#define		SECTION_LENGTH_MAX		127
#define		COMPRESS_MIN			3
#endif/*(GD_USE_IMAGE_TRANS == 0)*/

/* イメージデータに関するステータスフラグ */
/* genifa.hに同じ宣言があります。genifa.h修正時は同様に修正すること */
#define GRF_STATUS_LONG_INDEX	0x0000		/* 圧縮時のインデックスにlong型を使用 */
#define GRF_STATUS_SHORT_INDEX	0x0001		/* 圧縮時のインデックスにshort型を使用 */
#define GRF_STATUS_BLANK		0x0002		/* 圧縮イメージにブランクデータあり */

/* RLEデータ格納用バッファサイズ */
#define RLE_BUFFER_SIZE(W, H, B)	((sizeof(unsigned long) * H) + ((((W + SECTION_LENGTH_MAX - 1) / SECTION_LENGTH_MAX) + 1) * H) + (W * H * B) + 16)
									/* インデックス分 + セクションコード分 + イメージデータ分 + 予備(16) */


short EncodeRLE( unsigned char *pSrcData, short nWidth, short nHeight, long lSrcSize, short nBitPerData, char cEndian, short nUseKey, unsigned char *pKey, unsigned char *pDstData, long *lDstSize, short *pStatus);


#ifdef __cplusplus
};
#endif

#endif /* _RLE_H_ */
