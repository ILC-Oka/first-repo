/*
	NS System\n
		メモリチェック用のNS本体メモリマップを記載\n
		(ソフ仕：メモリ使用方法編より)

	NsMemMap.h ( for Page.cpp & ImgDraw.cpp )

*/

#ifndef  __NS_MEMMAP_H__
#define  __NS_MEMMAP_H__

#define _NSV700_

// NSシリーズ共通
// NSのワークメモリ先頭アドレス定義
#define NS_WORK_START		0x0C400000			// ワークメモリ先頭
#ifdef _NSV700_
// 2007.06.18 [NSV700] NS5のﾜｰｸｴﾘｱ23.25MBに変更
#define NS5_WORK_START		0x0C2C0000			// ワークメモリ先頭
#else
#define NS5_WORK_START		0x0C4C0000			// ワークメモリ先頭
#endif

// NSのＢＭＰキャッシュメモリ開始／終了アドレス定義
// NS12,10,8用アドレス
#ifdef _NSV700_
// 2007.06.18 [NSV700] BMPｷｬｯｼｭｴﾘｱを20MBに変更
#define NS_IMAGE_START		0x0EC00000			// BMPキャッシュの先頭
#else
#define NS_IMAGE_START		0x0E200000			// BMPキャッシュの先頭
#endif
#define NS_IMAGE_END		0x0FFFFFFF			// BMPキャッシュの最後

// NS5用アドレス
#ifdef _NSV700_
// 2007.06.23 BMPキャッシュ開始アドレスを変更する（ＢＭＰキャッシュを1.5MB減）
#define NS5_IMAGE_START		0x0DB80000			// BMPキャッシュの先頭
#else
#define NS5_IMAGE_START		0x0DA00000			// BMPキャッシュの先頭
#endif
#define NS5_IMAGE_END		0x0DCFFFFF			// BMPキャッシュの最後

#endif //__NS_MEMMAP_H__
