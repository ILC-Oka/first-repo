#include <genifa.h>
#include <gprivate.h>
#include <rle.h>

extern GImage pImages[];
extern unsigned long	ulMaxImageResource;	/* 最大立体枠リソース数	*/

/*2005/03/31 イメージデータキャッシュ対応 modify by Sugaya >>*/
#if	GRC_USE_IMAGE_CACHE		/* イメージキャッシュを使用する */
/* イメージキャッシュバッファ管理用シリアルNo. */
static unsigned long    s_ulGRCSerialNo;

/* デコード済みイメージデータ格納領域   */
static unsigned char    s_ucCacheBuffPanel
    [GRC_NUM_CACHE_PANEL  ][GRC_CACHE_SIZE_PANEL  ];/* パネル       */
static unsigned char    s_ucCacheBuffWindow
    [GRC_NUM_CACHE_WINDOW ][GRC_CACHE_SIZE_WINDOW ];/* ウィンドウ   */
static unsigned char    s_ucCacheBuffControl
    [GRC_NUM_CACHE_CONTROL][GRC_CACHE_SIZE_CONTROL];/* コントロール */

/* イメージキャッシュバッファ   */
static GRCCacheInfo     s_grcCacheTablePanel  [GRC_NUM_CACHE_PANEL];
                                               /* パネル        */
static GRCCacheInfo     s_grcCacheTableWindow [GRC_NUM_CACHE_WINDOW];
                                               /* ウィンドウ   */
static GRCCacheInfo     s_grcCacheTableControl[GRC_NUM_CACHE_CONTROL];
                                               /* コントロール */

/* イメージデータ格納領域 */
static GImage			s_gtImagePanel[GRC_NUM_CACHE_PANEL];
                                               /* パネル        */
static GImage			s_gtImageWindow[GRC_NUM_CACHE_WINDOW];
                                               /* ウィンドウ   */
static GImage			s_gtImageControl[GRC_NUM_CACHE_CONTROL];
                                               /* コントロール */

/*
*
*   <histroy>	:	1.00          関数作成	
*
*	<summary>	:	イメージリソースのキャッシュバッファ初期化
*
*	<parameter>	:	なし
*
*	<return>	:	なし
*
*	<description>:	キャッシュバッファとデコード済イメージ格納領域を関連付ける
*					キャッシュバッファ内のシリアルNoとリソースIDを初期化する
*					シリアルNoを初期化する
*
*	<in/out>:		in	:	なし
*					out	:	なし
*						
*/
void GRCInitCacheTable(void)
{
	int		i;

	/* イメージキャッシュバッファ管理用シリアルNo初期化 */
	s_ulGRCSerialNo = 0L;

	/* デコード済イメージデータ格納領域 */
	GDMZeroClear(s_ucCacheBuffPanel,   sizeof(s_ucCacheBuffPanel)  );
	GDMZeroClear(s_ucCacheBuffWindow,  sizeof(s_ucCacheBuffWindow) );
	GDMZeroClear(s_ucCacheBuffControl, sizeof(s_ucCacheBuffControl));

	/* イメージキャッシュバッファの初期化 */
	GDMZeroClear(s_grcCacheTablePanel,   sizeof(s_grcCacheTablePanel)  );
	GDMZeroClear(s_grcCacheTableWindow,  sizeof(s_grcCacheTableWindow) );
	GDMZeroClear(s_grcCacheTableControl, sizeof(s_grcCacheTableControl));

	/* イメージキャッシュバッファとデコード済イメージデータ格納領域の関連付け */
	for(i = 0 ; i < GRC_NUM_CACHE_PANEL ; i++)		/* パネル */
	{
		s_grcCacheTablePanel[i].tGRFHead.pData = s_ucCacheBuffPanel[i];
	}

	for(i = 0 ; i < GRC_NUM_CACHE_WINDOW ; i++)		/* ウィンドウ */
	{
		s_grcCacheTableWindow[i].tGRFHead.pData = s_ucCacheBuffWindow[i];
	}

	for(i = 0 ; i < GRC_NUM_CACHE_CONTROL ; i++)	/* コントロール */
	{
		s_grcCacheTableControl[i].tGRFHead.pData = s_ucCacheBuffControl[i];
	}
}

/*
*
*   <histroy>	:	1.00          関数作成	
*
*	<summary>	:	イメージリソースをキャッシュする
*
*	<parameter>	:	(i) unsigned short usResourceID	イメージリソースのリソースID
*                   (i) GImage *pImageResource		イメージリソースの先頭アドレス
*                   (o) int *pfHit					キャッシュにヒットしたか否か
*
*	<return>	:	デコード済みイメージリソースを格納するGImage構造体の先頭アドレス
*
*	<description>:	キャッシュバッファ内を検索し、キャッシュ済の場合はデコード済
*					イメージデータの先頭アドレスを戻す
*				    キャッシュされていない場合はイメージデータをデコードし
*				    キャッシュして先頭アドレスを戻す
*
*	<in/out>:		in	:	usResourceID	イメージリソースのリソースID
*                           *pImageResource	イメージリソースの先頭アドレス
*					out	:	戻り値：キャッシュしたイメージデータの先頭アドレス
*						
*/
GImage *GRCSearchCacheTable(unsigned short usResourceID, GImage *pImageResource, int *pfHit)
{
	GRCCacheInfo	*pSearchTable;
	GImage			*pDstImage;
	int				nTableMax;
	int				nCacheMax;
	int				nImageSize;
	unsigned long	ulSerialNoMin;
	int				nInsertIndex;
	int				i;
	int				ret;

	pSearchTable = NULL;
	nTableMax = 0;
	nCacheMax = 0;

	/* BPPが異なる場合はキャッシュしない */
	if(pImageResource->pImage->nBpp != GRC_CACHE_BPP)
	{
		return NULL;
	}

	/* イメージサイズ取得*/
	nImageSize = pImageResource->pImage->nWidth * pImageResource->pImage->nHeight;

	/* イメージサイズからキャッシュバッファを選択する */
	if(nImageSize <= (GRC_CACHE_WIDTH__CONTROL * GRC_CACHE_HEIGHT_CONTROL))
	{
		/* コントロール */
		pSearchTable = s_grcCacheTableControl;
		nTableMax    = GRC_NUM_CACHE_CONTROL;
		nCacheMax    = GRC_CACHE_SIZE_CONTROL;
		pDstImage    = s_gtImageControl;
	}
	else if(nImageSize <= (GRC_CACHE_WIDTH__WINDOW * GRC_CACHE_HEIGHT_WINDOW))
	{
		/* ウィンドウ */
		pSearchTable = s_grcCacheTableWindow;
		nTableMax    = GRC_NUM_CACHE_WINDOW;
		nCacheMax    = GRC_CACHE_SIZE_WINDOW;
		pDstImage    = s_gtImageWindow;
	}
	else if(nImageSize <= (GRC_CACHE_WIDTH__PANEL * GRC_CACHE_HEIGHT_PANEL))
	{
		/* パネル */
		pSearchTable = s_grcCacheTablePanel;
		nTableMax    = GRC_NUM_CACHE_PANEL;
		nCacheMax    = GRC_CACHE_SIZE_PANEL;
		pDstImage    = s_gtImagePanel;
	}
	else
	{
		/* キャッシュ用イメージデータより大きい */
		*pfHit = FALSE;
		return NULL;
	}

	/* キャッシュバッファからリソースIDを検索する */
	*pfHit = FALSE;
	for(i = 0 ; i < nTableMax ; i++)
	{
		if(pSearchTable[i].nResourceID == usResourceID)
		{
			/* 既にキャッシュされている */
			*pfHit = TRUE;
			pDstImage[i].pImage = &pSearchTable[i].tGRFHead;
			return (GImage *)&pDstImage[i];
		}
	}

	/* キャッシュされていない */
	nInsertIndex = -1;
	s_ulGRCSerialNo++;

	/* シリアルNoが１周したため、キャッシュを一旦破棄する */
	if(s_ulGRCSerialNo == 0)
	{
		GRCInitCacheTable();
		s_ulGRCSerialNo++;
	}

	/* 空きバッファを検索 */
	for(i = 0 ; i < nTableMax ; i++)
	{
		if((pSearchTable[i].nResourceID == 0) && (pSearchTable[i].ulSerialNo == 0))
		{
			nInsertIndex = i;
			break;
		}
	}

	/* 空きバッファがないため */
	/* 最古のキャッシュデータを検索する */
	if(nInsertIndex == -1)
	{
		ulSerialNoMin = 0xFFFFFFFF;
		for(i = 0 ; i < nTableMax ; i++)
		{
			if(pSearchTable[i].ulSerialNo < ulSerialNoMin)
			{
				ulSerialNoMin = pSearchTable[i].ulSerialNo;
				nInsertIndex = i;
			}
		}
	}

	/* 挿入位置にキャッシュデータを設定 */
	pSearchTable[nInsertIndex].nResourceID      = usResourceID;
	pSearchTable[nInsertIndex].ulSerialNo       = s_ulGRCSerialNo;
	pSearchTable[nInsertIndex].tGRFHead.nType   = pImageResource->pImage->nType;
	pSearchTable[nInsertIndex].tGRFHead.nWidth  = pImageResource->pImage->nWidth;
	pSearchTable[nInsertIndex].tGRFHead.nHeight = pImageResource->pImage->nHeight;
	pSearchTable[nInsertIndex].tGRFHead.nBpp    = pImageResource->pImage->nBpp;
	pSearchTable[nInsertIndex].tGRFHead.lSize   = pImageResource->pImage->lSize;
	/* デコードデータをクリア */
	GDMZeroClear(pSearchTable[nInsertIndex].tGRFHead.pData, nCacheMax);
	pDstImage[nInsertIndex].pImage = &pSearchTable[nInsertIndex].tGRFHead;

	/* イメージデータをデコードする */
	switch(pSearchTable[nInsertIndex].tGRFHead.nType)
	{
	case	GRF_TYPE_DDBRLE:	/* ランレングス圧縮あり(ダイレクトカラー) */
		ret = GRCDecodeGrfDDB(pImageResource, &pDstImage[nInsertIndex]);
		break;
	case	GRF_TYPE_DIBRLE:	/* ランレングス圧縮あり(インデックスカラー) */
		ret = GRCDecodeGrfDIB(pImageResource, &pDstImage[nInsertIndex]);
		break;
	default:					/* その他のフォーマット */
		ret = FALSE;
		break;
	}

	if(ret == TRUE)
	{
		return (GImage *)&pDstImage[nInsertIndex];
	}
	return NULL;
}

/*
*
*   <histroy>	:	1.00          関数作成	
*
*	<summary>	:	不要となったキャッシュデータを破棄する
*
*	<parameter>	:	(i) unsigned short usResourceID	イメージリソースのリソースID
*
*	<return>	:	TRUE(0以外)		キャッシュバッファに該当データがあり、破棄を完了
*                   FALSE(0)		キャッシュバッファに該当データなし
*
*	<description>:	不要となったイメージリソースのキャッシュデータを破棄する
*
*	<in/out>:		in	:	usResourceID	イメージリソースのリソースID
*					out	:	戻り値：TRUE/FALSE
*						
*/
int GRCDeleteCacheTable(unsigned short usResourceID)
{
	int		i;

	/* 該当リソースIDを検索し、キャッシュバッファをクリアする */
	for(i = 0 ; i < GRC_NUM_CACHE_PANEL ; i++)		/* パネル */
	{
		if(s_grcCacheTablePanel[i].nResourceID == usResourceID)
		{
			s_grcCacheTablePanel[i].nResourceID = 0;
			s_grcCacheTablePanel[i].ulSerialNo  = 0;
			return TRUE;
		}
	}

	for(i = 0 ; i < GRC_NUM_CACHE_WINDOW ; i++)		/* ウィンドウ */
	{
		if(s_grcCacheTableWindow[i].nResourceID == usResourceID)
		{
			s_grcCacheTableWindow[i].nResourceID = 0;
			s_grcCacheTableWindow[i].ulSerialNo  = 0;
			return TRUE;
		}
	}

	for(i = 0 ; i < GRC_NUM_CACHE_CONTROL ; i++)	/* コントロール */
	{
		if(s_grcCacheTableControl[i].nResourceID == usResourceID)
		{
			s_grcCacheTableControl[i].nResourceID = 0;
			s_grcCacheTableControl[i].ulSerialNo  = 0;
			return TRUE;
		}
	}
	return FALSE;	/* 該当リソースIDなし */
}

/*
*
*   <histroy>	:	1.00          関数作成	
*
*	<summary>	:	ランレングス圧縮あり(ダイレクトカラー)のイメージデータを展開する
*
*	<parameter>	:	(i) GImage *pSourceImage	デコード対象のイメージデータ
*                   (o) GImage *pDestinationImage	デコード後のイメージデータ
*
*	<return>	:	TRUE(0以外)		正常終了
*                   FALSE(0)		デコード失敗
*
*	<description>:	ランレングス圧縮あり(ダイレクトカラー)のイメージデータを展開する
*
*	<in/out>:		in	:	pSourceImage	デコード対象のイメージデータ
*					out	:	戻り値：TRUE/FALSE
*						
*/
int GRCDecodeGrfDDB(GImage *pSourceImage, GImage *pDestinationImage)
{
	unsigned char	*pSrcData;
	unsigned char	*pDstData;
	unsigned long	nOffset;
	short			nDataSize;
	short			nRowCnt;
	unsigned char	cSectionSize;
	unsigned char	cSectionType;
	unsigned char	cnt;

	nDataSize = (short)((pSourceImage->pImage->nBpp + 7) / 8);
	pDstData = pDestinationImage->pImage->pData;

	for(nRowCnt = 0 ; nRowCnt < pSourceImage->pImage->nHeight ; nRowCnt++)
	{
		if((pSourceImage->pImage->nStatus & GRF_STATUS_SHORT_INDEX) != NULL)
		{
			/* インデックスがshort型 */
#ifdef	ENDIAN_BIG
			pSrcData = pSourceImage->pImage->pData + ((sizeof(unsigned short) * nRowCnt));
			nOffset = ((((unsigned long)(pSrcData[0])) << 8) |
					   ( (unsigned long)(pSrcData[1])      ));
#else /*ENDIAN_BIG*/
			nOffset = *(unsigned short *)(pSourceImage->pImage->pData + (sizeof(unsigned short) * nRowCnt));
#endif/*ENDIAN_BIG*/
		}
		else
		{
			/* インデックスがlong型 */
#ifdef	ENDIAN_BIG
			pSrcData = pSourceImage->pImage->pData + ((sizeof(unsigned long) * nRowCnt));
			nOffset = ((((unsigned long)(pSrcData[0])) << 24) |
					   (((unsigned long)(pSrcData[1])) << 16) |
					   (((unsigned long)(pSrcData[2])) <<  8) |
					   ( (unsigned long)(pSrcData[3])       ));
#else /*ENDIAN_BIG*/
			nOffset = *(unsigned long *)(pSourceImage->pImage->pData + (sizeof(unsigned long) * nRowCnt));
#endif/*ENDIAN_BIG*/
		}
		pSrcData = (unsigned char *)(pSourceImage->pImage->pData + nOffset);

		while(*pSrcData != 0)
		{
			cSectionSize = (unsigned char)(*pSrcData & ~RLE_CODE_MASKBIT);
			cSectionType = (unsigned char)(*pSrcData &  RLE_CODE_MASKBIT);

			pSrcData++;

			switch(cSectionType)
			{
#if		(GD_USE_IMAGE_TRANS == 0)
			case RLE_CODE_BLANK:		/* 無視するデータ(キャッシュ時はブランクはありえない) */
				pDstData += (nDataSize * cSectionSize);
				break;
#endif/*(GD_USE_IMAGE_TRANS == 0)*/

			case RLE_CODE_NORMAL:		/* 圧縮なしデータ */
			case RLE_CODE_COMPRESS:		/* 圧縮ありデータ */
				for(cnt = 0 ; cnt < cSectionSize ; cnt++)
				{
#ifdef	WIN32
					if(gdfEndianBig) {	/* ビッグエンディアン */
						switch(nDataSize)
						{
						case	1:
							*pDstData = *pSrcData;
							break;
						case	2:
							pDstData[0] = pSrcData[1];
							pDstData[1] = pSrcData[0];
							break;
						case	3:
							pDstData[0] = pSrcData[2];
							pDstData[1] = pSrcData[1];
							pDstData[2] = pSrcData[0];
							break;
						default:
							break;
						}
					}
					else {				/* リトルエンディアン */
						GDMMemCopy(pDstData, pSrcData, nDataSize);
					}
#else /*WIN32*/
					GDMMemCopy(pDstData, pSrcData, nDataSize);
#endif/*WIN32*/

					pDstData += nDataSize;	/* デコードデータのポインタを更新 */

					/* 圧縮なしの場合のみ、元データのポインタを更新 */
					if(cSectionType == RLE_CODE_NORMAL)
					{
						pSrcData += nDataSize;
					}
				}
				/* 圧縮ありの場合のみ、元データのポインタを更新 */
				if(cSectionType == RLE_CODE_COMPRESS)
				{
					pSrcData += nDataSize;
				}
				break;

			default:
				break;
			}
		}
	}

	/* ランレングス圧縮なし（ダイレクトカラー）に変更 */
	pDestinationImage->pImage->nType = GRF_TYPE_DDB;

	return TRUE;
}

/*
*
*   <histroy>	:	1.00          関数作成	
*
*	<summary>	:	ランレングス圧縮あり(インデックスカラー)のイメージデータを展開する
*
*	<parameter>	:	(i) GImage *pSourceImage	デコード対象のイメージデータ
*                   (o) GImage *pDestinationImage	デコード後のイメージデータ
*
*	<return>	:	TRUE(0以外)		正常終了
*                   FALSE(0)		デコード失敗
*
*	<description>:	ランレングス圧縮あり(インデックスカラー)のイメージデータを展開する
*
*	<in/out>:		in	:	pSourceImage	デコード対象のイメージデータ
*					out	:	戻り値：TRUE/FALSE
*						
*/
int GRCDecodeGrfDIB(GImage *pSourceImage, GImage *pDestinationImage)
{
	static const unsigned short usMaskPattern[16]={0x0001,0x0003,0x0007,0x000F,0x001F,0x003F,0x007F,0x00FF,0x01FF,0x03FF,0x07FF,0x0FFF,0x1FFF,0x3FFF,0x7FFF,0xFFFF};

	unsigned char	*pSrcData;
	unsigned char	*pDstData;
	unsigned long	nOffset;
	short			nDataSize;
	short			nRowCnt;
	unsigned char	cSectionSize;
	unsigned char	cSectionType;
	unsigned short	usMask;
	unsigned short	usShift;
	unsigned char	cnt;
	unsigned short	index;

	nDataSize = (short)((pSourceImage->pImage->nBpp + 7) / 8);
	pDstData = pDestinationImage->pImage->pData;

	for(nRowCnt = 0 ; nRowCnt < pSourceImage->pImage->nHeight ; nRowCnt++)
	{
		if((pSourceImage->pImage->nStatus & GRF_STATUS_SHORT_INDEX) != NULL)
		{
			/* インデックスがshort型 */
#ifdef	ENDIAN_BIG
			pSrcData = pSourceImage->pImage->pData + ((sizeof(unsigned short) * nRowCnt));
			nOffset = ((((unsigned long)(pSrcData[0])) << 8) |
					   ( (unsigned long)(pSrcData[1])      ));
#else /*ENDIAN_BIG*/
			nOffset = *(unsigned short *)(pSourceImage->pImage->pData + (sizeof(unsigned short) * nRowCnt));
#endif/*ENDIAN_BIG*/
		}
		else
		{
			/* インデックスがlong型 */
#ifdef	ENDIAN_BIG
			pSrcData = pSourceImage->pImage->pData + ((sizeof(unsigned long) * nRowCnt));
			nOffset = ((((unsigned long)(pSrcData[0])) << 24) |
					   (((unsigned long)(pSrcData[1])) << 16) |
					   (((unsigned long)(pSrcData[2])) <<  8) |
					   ( (unsigned long)(pSrcData[3])       ));
#else /*ENDIAN_BIG*/
			nOffset = *(unsigned long *)(pSourceImage->pImage->pData + (sizeof(unsigned long) * nRowCnt));
#endif/*ENDIAN_BIG*/
		}
		pSrcData = (unsigned char *)(pSourceImage->pImage->pData + nOffset);

		while(*pSrcData != 0)
		{
			cSectionSize = (unsigned char)(*pSrcData & ~RLE_CODE_MASKBIT);
			cSectionType = (unsigned char)(*pSrcData &  RLE_CODE_MASKBIT);

			pSrcData++;

			switch(cSectionType)
			{
#if		(GD_USE_IMAGE_TRANS == 0)
			case RLE_CODE_BLANK:		/* 無視するデータ(キャッシュ時はブランクはありえない) */
				pDstData += (nDataSize + cSectionSize);
				break;
#endif/*(GD_USE_IMAGE_TRANS == 0)*/

			case RLE_CODE_NORMAL:		/* 圧縮なしデータ */
			case RLE_CODE_COMPRESS:		/* 圧縮ありデータ */
				for(cnt = 0 ; cnt<cSectionSize ; cnt++)
				{
					usMask  = (unsigned short)(usMaskPattern[pSourceImage->pImage->nBpp - 1] << ((nDataSize * 8) - pSourceImage->pImage->nBpp));
					usShift = (unsigned short)((nDataSize * 8) - pSourceImage->pImage->nBpp);

					while(usMask != 0)
					{
						index = (unsigned short)((*pSrcData & usMask) >> usShift);
						GDMMemCopy(pDstData, &((GPaletteHeader *)(((GRFHeaderDIB *)(pSourceImage->pImage))->pPalette))->pData[index], nDataSize);

						pDstData += nDataSize;

						usMask >>= pSourceImage->pImage->nBpp;
						usShift = (short)(usShift - pSourceImage->pImage->nBpp);
					}

					/* 圧縮なしの場合のみ、元データのポインタを更新 */
					if(cSectionType == RLE_CODE_NORMAL)
					{
						pSrcData++;
					}
				}
				/* 圧縮ありの場合のみ、元データのポインタを更新 */
				if(cSectionType == RLE_CODE_COMPRESS)
				{
					pSrcData++;
				}
				break;

			default:
				break;
			}
		}
	}

	/* ランレングス圧縮なし（ダイレクトカラー）に変更 */
	pDestinationImage->pImage->nType = GRF_TYPE_DDB;

	return TRUE;
}
#endif	/* GRC_USE_IMAGE_CACHE */
/*2005/03/31 イメージデータキャッシュ対応 modify by Sugaya <<*/

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	指定IDのイメージリソース取得
*
*	<parameter>:	(i) unsigned short	usResourceID	:	ID
*
*	<return>:	指定リソースのポインタを返す
*
*	<description>:	指定されたIDに対応するリソースへのポインタを返す。
*					ただし、指定IDがGRESOURCE_USER_IMAGE_BASE以上の場合、
*					ユーザリソース取得関数の呼び出しを行う。
*
*	<in/out>:		in:
*						usResourceID:指定ID
*						pImages[]:画像リソース構造体へのポインタ
*					out:
*						戻り値:指定IDの画像リソース構造体へのポインタ
*						
*/
GImage *GRCLoadImage( unsigned short usResourceID )
{
#if	GRC_USE_IMAGE_CACHE		/* イメージキャッシュを使用する */
	int		fHit;
	GImage	*pCacheImage;
#endif	/* GRC_USE_IMAGE_CACHE */

	/* リソースIDが0の場合は未使用なのでNULLで返す	*/
	if(usResourceID == 0) {
		return NULL;
	}

#if	GRC_USE_IMAGE_CACHE		/* イメージキャッシュを使用する */
	/* イメージデータにブランクデータがある場合はキャッシュしない */
	if(!(pImages[usResourceID].pImage->nStatus & GRF_STATUS_BLANK)) {
		switch(pImages[usResourceID].pImage->nType) {
		case	GRF_TYPE_DDBRLE:	/* ランレングス圧縮あり(ダイレクトカラー) */
		case	GRF_TYPE_DIBRLE:	/* ランレングス圧縮あり(インデックスカラー) */
			pCacheImage = GRCSearchCacheTable(usResourceID, &pImages[usResourceID], &fHit);
			if(pCacheImage != NULL) {
				return pCacheImage;
			}
			break;

		default:
			break;
		}
	}
#endif	/* GRC_USE_IMAGE_CACHE */

	return &pImages[usResourceID];
}
