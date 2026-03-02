//****************************************************************************
//*				(C) Copyright OMRON Corporation. 2002						 *
//*					All Rights Reserved										 *
//*--------------------------------------------------------------------------*
//*			ターゲット：ＮＳシリーズランタイムライブラリ					 *
//****************************************************************************
/// 圧縮ﾀｲﾌﾟの画面ﾃﾞｰﾀﾌｧｲﾙ(IPWﾌｧｲﾙ)を解凍展開する。
/**
 * @file Comp_Fread.cpp
 * 圧縮ﾀｲﾌﾟの画面ﾃﾞｰﾀﾌｧｲﾙ(IPWﾌｧｲﾙ)を解凍しながら読み出す関数とｼｰｸを行う為の関数
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* Vx.xx * <xx> * 02/07/31 * 新規作成                             * MMI石原 *
//* V4.00 * <A>  * 02/12/25 * ﾒﾓﾘからの読み込み処理を追加          * ILC清水 *
//****************************************************************************
//****************************************
//*	include 定義						 *
//****************************************

//#include "IPSSCommonInclude.h"
#include <string.h>
#include <stdlib.h>
#include "utl_win.h"
#include "os9000_dummy.h"
#include "maui_dummy.h"
#define DEF_COMP_FREAD
#include "comp_fread.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//****************************************
//*	define 定義							 *
//****************************************

#define	BUFFERSIZE	(1024 * 64)			///< ﾊﾞｯﾌｧｴﾘｱｻｲｽﾞ

#define MSB			0x80000000			///< ﾌﾗｸﾞﾒﾝﾄ情報の管理用
#define	MAXFRAGS	10000				///< ﾌﾗｸﾞﾒﾝﾄ数
#define	MAXOPFILES	2					///< 最大ｵｰﾌﾟﾝﾌｧｲﾙ数

//****************************************
//*	struct 定義							 *
//****************************************

/// ﾌﾗｸﾞﾒﾝﾄ情報構造体定義
typedef struct _FRAGMENT{
	int				count;			///< ﾊﾞｲﾄ数 MSBがONのときは圧縮ﾃﾞｰﾀ
	unsigned char	*data;			///< ﾃﾞｰﾀ(圧縮の場合)または先頭ﾎﾟｲﾝﾀ(非圧縮の場合)
} FRAGMENT;
/// ﾌｧｲﾙ情報構造体定義
typedef struct _OPINFO{
	int				compress;		///< 圧縮あり/なし情報,読み込み元情報(READ_XXXX)
	int				index;			///< ﾌﾗｸﾞﾒﾝﾄｴﾘｱ内参照位置
	unsigned int	inbufsize;		///< ﾊﾞｯﾌｧｴﾘｱ内のﾃﾞｰﾀ数
	unsigned int	inbufindex;		///< ﾊﾞｯﾌｧｴﾘｱ内のﾌﾗｸﾞﾒﾝﾄ作成済みﾃﾞｰﾀ数
	FILE			*infp;			///< ｵｰﾌﾟﾝ中のﾌｧｲﾙﾎﾟｲﾝﾀ
	unsigned char	*buffer;		///< ｵｰﾌﾟﾝ中ﾌｧｲﾙのﾊﾞｯﾌｧｴﾘｱ
	FRAGMENT		*frags;			///< ｵｰﾌﾟﾝ中ﾌｧｲﾙのﾌﾗｸﾞﾒﾝﾄｴﾘｱ

	unsigned char	*pMemData;		///< メモリ先頭ポインタ	<A>
	int				nMemSize;		///< メモリサイズ		<A>
	int				nOffset;		///< メモリの位置		<A>
} OPINFO;

//****************************************
//*	外部変数定義						 *
//****************************************

static OPINFO	*opfiles[MAXOPFILES];	///< ﾌｧｲﾙ情報をﾎﾟｲﾝﾀ配列
static int		opfileno = 0;			///< ｵｰﾌﾟﾝ中のﾌｧｲﾙ数

//****************************************************************************
/**
 * setup_frags(圧縮画面ﾃﾞｰﾀﾌﾗｸﾞﾒﾝﾄ情報作成)\n
 *          読み出し対象のﾌｧｲﾙからﾊﾞｯﾌｧｴﾘｱに読み出しを行い、ﾊﾞｯﾌｧｴﾘｱの内容
 *          から圧縮ﾃﾞｰﾀ/非圧縮ﾃﾞｰﾀの切り分けを行いながらﾌﾗｸﾞﾒﾝﾄｴﾘｱを作成
 *          する。
 *          Ver4:メモリからのデータ取り出しに対応
 * @param なし
 * @return なし
 * @see fread()
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* Vx.xx * <xx> * 02/07/31 * 新規作成                             * MMI石原 *
//* V4.00 * <xx> * 02/12/25 * ﾒﾓﾘからの読み込み処理を追加          * ILC清水 *
//****************************************************************************

static void setup_frags(void)
{
	unsigned	n, i, j;
	int			index, inbufsize, inbufindex;
	OPINFO		*opinfo;
	int			nCopy;		// メモリから取得する時のサイズ

	opinfo = opfiles[opfileno - 1];

#define	FRAGS	(opinfo->frags)
#define	BUFFER	(opinfo->buffer)

	inbufsize = opinfo->inbufsize;
	inbufindex = opinfo->inbufindex;

	// ﾌﾗｸﾞﾒﾝﾄｴﾘｱ情報ｸﾘｱ
	FRAGS[index = 0].count = -1;
	// ﾊﾞｯﾌｧｴﾘｱへ読み出し
	// ﾊﾞｯﾌｧ内ﾃﾞｰﾀ数=0のとき読出しを行いなおかつﾊﾞｯﾌｧ内ﾃﾞｰﾀ数=0ならEOFと見なす
	if (inbufsize == 0) {
		// Ver4 ﾒﾓﾘから取得する場合はｵﾌｾｯﾄ位置からﾊﾞｯﾌｧｴﾘｱに読出し 2002.12.25
		if(opinfo->compress==READ_MEM_COMP){
			if( opinfo->nMemSize <= opinfo->nOffset ){
				inbufsize = 0;
				goto EXIT;		// EOFのときﾘﾀｰﾝ
			} else if( opinfo->nMemSize < (opinfo->nOffset + BUFFERSIZE) ){
				inbufsize = opinfo->nMemSize - opinfo->nOffset;
				memcpy( BUFFER, &opinfo->pMemData[opinfo->nOffset], inbufsize );
				opinfo->nOffset = opinfo->nMemSize;
			} else {
				inbufsize = BUFFERSIZE;
				memcpy( BUFFER, &opinfo->pMemData[opinfo->nOffset], inbufsize );
				opinfo->nOffset += inbufsize;
			}
		}
		// ﾊﾞｯﾌｧｴﾘｱへのﾌｧｲﾙ内容の読み出し
		else {
		if ((inbufsize = (int)fread(BUFFER, 1, BUFFERSIZE, opinfo->infp)) == 0) {
			goto EXIT;		// EOFのときﾘﾀｰﾝ
		}
		}
		inbufindex = 0;
	}
	// ﾊﾞｯﾌｧ内の有効ﾃﾞｰﾀが4ﾊﾞｲﾄ未満のとき
	if (inbufindex + 4 >= inbufsize) {
		n = inbufsize - inbufindex;					// 有効ﾃﾞｰﾀ数
		// ﾊﾞｯﾌｧ内の有効ﾃﾞｰﾀをﾊﾞｯﾌｧ先頭からに移動
		for (i = 0; inbufindex < inbufsize; ) {
			BUFFER[i++] = BUFFER[inbufindex++];
		}
		// 続きを読出し
		// Ver4 ﾒﾓﾘから取得する場合はｵﾌｾｯﾄ位置からﾊﾞｯﾌｧｴﾘｱに読出し 2002.12.25
		if(opinfo->compress==READ_MEM_COMP){
			if( opinfo->nMemSize <= opinfo->nOffset ){
				inbufsize = n;
			} else if( opinfo->nMemSize < (opinfo->nOffset + (BUFFERSIZE-n)) ){
				nCopy = opinfo->nMemSize - opinfo->nOffset;
				memcpy( BUFFER + n, &opinfo->pMemData[opinfo->nOffset], nCopy );
				opinfo->nOffset = opinfo->nMemSize;
				inbufsize = n + nCopy;
			} else {
				nCopy = BUFFERSIZE-n;
				memcpy( BUFFER + n, &opinfo->pMemData[opinfo->nOffset], nCopy );
				opinfo->nOffset += nCopy;
				inbufsize = n + nCopy;
			}
		} else {
		// 続きをﾌｧｲﾙからﾊﾞｯﾌｧｴﾘｱに読出し
		inbufsize = n + fread(BUFFER + n, 1, BUFFERSIZE - n, opinfo->infp);
		}
		inbufindex = 0;
		// 読出した結果ﾊﾞｯﾌｧ内有効ﾃﾞｰﾀが4ﾊﾞｲﾄ以下のとき
		if (inbufsize <= 4) {
			n = 0;
			while (inbufsize > 0) {
				// 有効ﾃﾞｰﾀが残り2ﾊﾞｲﾄ以下なら残りは非圧縮ﾃﾞｰﾀﾌﾗｸﾞﾒﾝﾄ作成
				if (inbufsize <= 2) {
					FRAGS[n].count = inbufsize;
					FRAGS[n].data  = BUFFER + inbufindex;
					FRAGS[n + 1].count = -1;
					inbufindex = inbufsize = 0;
					goto EXIT;
				// 有効ﾃﾞｰﾀが残り3ﾊﾞｲﾄでかつ圧縮ﾃﾞｰﾀなら圧縮ﾃﾞｰﾀﾌﾗｸﾞﾒﾝﾄ作成
				} else if ((inbufsize == 3) && (BUFFER[inbufindex] == BUFFER[inbufindex + 1])) {
					int	count;
					count = (BUFFER[inbufindex + 2] & 0x7f);
					FRAGS[n].count = (count + 2) | MSB;
					FRAGS[n].data  = (unsigned char *)(&BUFFER[inbufindex]);
					FRAGS[n + 1].count = -1;
					inbufindex = inbufsize = 0;
					goto EXIT;
				// 有効ﾃﾞｰﾀが残り4ﾊﾞｲﾄでかつ先頭が圧縮ﾃﾞｰﾀならさらに条件分け
				} else if (BUFFER[inbufindex] == BUFFER[inbufindex + 1]) {
					int	count;
					// 圧縮ﾃﾞｰﾀが3ﾊﾞｲﾄ圧縮ﾊﾟﾀｰﾝなら圧縮ﾃﾞｰﾀﾌﾗｸﾞﾒﾝﾄ作成して続く
					if (((count = BUFFER[inbufindex + 2]) & 0x80) == 0) {
						FRAGS[n].count = (count + 2) | MSB;
						FRAGS[n].data  = (unsigned char *)(&BUFFER[inbufindex]);
						n++;
						inbufindex += 3;
						inbufsize -= 3;
					// 圧縮ﾃﾞｰﾀが4ﾊﾞｲﾄ圧縮ﾊﾟﾀｰﾝなら圧縮ﾃﾞｰﾀﾌﾗｸﾞﾒﾝﾄ作成して終了
					} else {
						count = (count << 8) + BUFFER[inbufindex + 3];
						count = (((count ^ -1) + 1) & 0xffff) + 2;
						FRAGS[n].count = count | MSB;
						FRAGS[n].data  = (unsigned char *)(&BUFFER[inbufindex]);
						FRAGS[++n].count = -1;
						inbufindex = inbufsize = 0;
						goto EXIT;
					}
				// 有効ﾃﾞｰﾀが残り4ﾊﾞｲﾄでかつ先頭が非圧縮ﾃﾞｰﾀなら1ﾊﾞｲﾄ分非圧縮ﾌﾗｸﾞﾒﾝﾄ作成
				} else {
					FRAGS[n].count = 1;
					FRAGS[n].data = BUFFER + inbufindex;
					n++;
					inbufindex++;
					inbufsize--;
				}
			}
			FRAGS[n].count = -1;
			inbufindex = inbufsize = 0;
			goto EXIT;
		}
	}
	// ﾌﾗｸﾞﾒﾝﾄ情報作成
	// ﾊﾞｯﾌｧ内残りが4ﾊﾞｲﾄ未満またはﾌﾗｸﾞﾒﾝﾄｴﾘｱが一杯になるまで作成続く
	for (n = 0, i = inbufindex; i < inbufsize - 4 && n < MAXFRAGS; i++) {
		int		count;
		// ﾊﾞｯﾌｧ内ﾃﾞｰﾀが圧縮ﾃﾞｰﾀの場合
		// 3ﾊﾞｲﾄ圧縮ﾊﾟﾀｰﾝか4ﾊﾞｲﾄ圧縮ﾊﾟﾀｰﾝか切り分けてﾌﾗｸﾞﾒﾝﾄ作成
		if (BUFFER[i] == BUFFER[i + 1]) {
			FRAGS[n].data = (unsigned char *)(&BUFFER[i]);
			count = (int)(BUFFER[i + 2]);
			// 3ﾊﾞｲﾄ圧縮ﾊﾟﾀｰﾝ
			if ((count & 0x80) == 0) {
				i += 2;
			// 4ﾊﾞｲﾄ圧縮ﾊﾟﾀｰﾝ
			} else {
				count = (count << 8) +  BUFFER[i + 3];
				count = ((count ^ - 1) + 1) & 0xffff;
				i += 3;
			}
			FRAGS[n].count = (count + 2) | MSB;
			n++;
		// ﾊﾞｯﾌｧ内ﾃﾞｰﾀが非圧縮ﾃﾞｰﾀの場合
		// 非圧縮ﾃﾞｰﾀがどこまで続くかﾁｪｯｸしてﾌﾗｸﾞﾒﾝﾄ作成
		} else {
			for (j = i; j < inbufsize - 4; j++) {
				if (BUFFER[j] == BUFFER[j + 1]) {
					break;
				}
			}
			FRAGS[n].count = j - i;
			FRAGS[n].data = BUFFER + i;
			n++;
			i = j - 1;
		}
	}
	FRAGS[n].count = -1;
	inbufindex = i;
EXIT:
	opinfo->index = index;
	opinfo->inbufsize = inbufsize;
	opinfo->inbufindex = inbufindex;
#undef	FRAGS
#undef	BUFFER
}

//****************************************************************************
/**
 * Comp_Fread(圧縮画面ﾃﾞｰﾀﾌｧｲﾙ読出し)\n
 *          指定ﾌｧｲﾙ(画面ﾃﾞｰﾀ)からﾌﾗｸﾞﾒﾝﾄ情報を作成し、ﾌﾗｸﾞﾒﾝﾄ情報を元にして\n
 *          画面ﾃﾞｰﾀの圧縮を解凍展開する。\n
 *          指定ﾌｧｲﾙが非圧縮の場合や解凍中のﾌｧｲﾙと別ﾌｧｲﾙを指定した場合には\n
 *          通常のfreadとして処理する。\n
 *          圧縮ﾌｧｲﾙのｵｰﾌﾟﾝはinit_comp_fread()にて行ない、comp_fread()で読み\n
 *          込みするのは最後にｵｰﾌﾟﾝされたﾌｧｲﾙに対してとなる。\n
 *          (複数ｵｰﾌﾟﾝし同時に両方のﾌｧｲﾙから読込みできない仕様)\n
 *          Ver4:メモリからのデータ取り出しに対応
 * @param void *buf \n
 *        I:ﾌｧｲﾙ読出しﾊﾞｯﾌｧｴﾘｱ
 * @param size_t size \n
 *        I:読出し要素のｻｲｽﾞ
 * @param size_t n \n
 *        I:読出し要素の数
 * @param FILE *fp \n
 *        I:読出しﾌｧｲﾙﾎﾟｲﾝﾀ
 * @return 読出しに成功した要素の数
 * @see fread()
 * @see memset()
 * @see memcpy()
 * @see setup_frags()
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* Vx.xx * <xx> * 02/07/31 * 新規作成                             * MMI石原 *
//* V4.00 * <xx> * 02/12/25 * ﾒﾓﾘからの読み込み処理を追加          * ILC清水 *
//****************************************************************************

size_t comp_fread(void *buf, size_t size, size_t n, FILE *fp)
{
	size_t	total;
	OPINFO	*opinfo;	// 現在ｵｰﾌﾟﾝしているﾌｧｲﾙ情報構造体へのﾎﾟｲﾝﾀ
	
	// 圧縮ﾌｧｲﾙ未ｵｰﾌﾟﾝなら通常のﾌｧｲﾙ読込み
	if (opfileno == 0) {
		return fread(buf, size, n, fp);
	}

	opinfo = opfiles[opfileno - 1];

	// 読込み中のﾌｧｲﾙとは別ﾌｧｲﾙの場合通常のﾌｧｲﾙ読込み
	if ((opinfo->infp) != fp) {
		return fread(buf, size, n, fp);
	}
	// 読込み中のﾌｧｲﾙが非圧縮の場合通常のﾌｧｲﾙ読込み
	if (opinfo->compress==READ_FILE) {
		return fread(buf, size, n, fp);
	}
	// 読込みﾃﾞｰﾀ数が0の場合ﾘﾀｰﾝ
	if ((total = size * n) == 0) {
		return 0;
	}

	// Ver4 メモリから非圧縮データを取得する場合 2002.12.25 T.Shimizu
	if (opinfo->compress==READ_MEM) {
		if( opinfo->nMemSize < (opinfo->nOffset + (size*n)) ){
			return 0;
		} else {
			memcpy( buf, &opinfo->pMemData[opinfo->nOffset], (size*n) );
			opinfo->nOffset += (int)(size*n);
			return( n );
		}
	}

	// ここまできたら圧縮の読み込み
	// ( opinfo->compressは[READ_FILE_COMP]又は[READ_MEM_COMP] )

#define	FRAGS	(opinfo->frags)
#define	INDEX	(opinfo->index)

	char *buf2 = (char *)buf;

	// 読出しﾊﾞｲﾄ数分だけ繰り返す
	while (total > 0) {
		int		count;

		// ﾌﾗｸﾞﾒﾝﾄ情報がない場合にﾌﾗｸﾞﾒﾝﾄ情報を作成
		// ﾌﾗｸﾞﾒﾝﾄ作成実行してもﾌﾗｸﾞﾒﾝﾄ情報がない場合にはﾌｧｲﾙのEOF
		if (FRAGS[INDEX].count == -1) {
			setup_frags();
			if (FRAGS[INDEX].count == -1) {
				break;
			}
		}
		// ﾌﾗｸﾞﾒﾝﾄ情報を参照して圧縮・非圧縮のﾃﾞｰﾀをbufｴﾘｱに書き込む
		// 圧縮ﾃﾞｰﾀの場合ﾌﾗｸﾞﾒﾝﾄｴﾘｱのdataを個数分並べる
		if ((count = FRAGS[INDEX].count) & MSB) {
			count &= -1 ^ MSB;
			FRAGS[INDEX].count = count;
			if (total < (unsigned)(FRAGS[INDEX].count)) {
				count = (int)total;
			}
			memset((void*)buf2, (int)(*FRAGS[INDEX].data), count);//[NSV3 Porting]
			buf2 += count;
			FRAGS[INDEX].count -= count;	// ｻｲｽﾞ更新
			FRAGS[INDEX].count |= MSB;
		// 非圧縮ﾃﾞｰﾀの場合ﾌﾗｸﾞﾒﾝﾄｴﾘｱのdataﾎﾟｲﾝﾀから個数分ｺﾋﾟｰする
		} else {
			if (total < (unsigned)(FRAGS[INDEX].count)) {
				count = (int)total;
			}
			memcpy(buf2, FRAGS[INDEX].data, count);
			buf2 += count;
			FRAGS[INDEX].count -= count;	// ｻｲｽﾞ更新
			FRAGS[INDEX].data += count;		// ﾎﾟｲﾝﾀ更新
		}
		// 読出した結果参照中のﾌﾗｸﾞﾒﾝﾄは読み尽くしたなら次のﾌﾗｸﾞﾒﾝﾄに移動
		if ((FRAGS[INDEX].count & (-1 ^ MSB)) == 0) {
			(INDEX)++;
		}
		total -= count;
	}
/* XXX */
	buf = buf2;
#undef	INDEX
#undef	FRAGS
	return ((size * n - total) / size);
}

//****************************************************************************
/**
 * Init_Comp_Fread(圧縮画面ﾃﾞｰﾀﾌｧｲﾙ読出し初期化)\n
 *          圧縮されている画面ﾃﾞｰﾀに対してcomp_fread()を実行する前に必要な
 *          ｴﾘｱを準備するための初期化処理。
 * @param FILE *fp \n
 *        I:初期化ﾌｧｲﾙﾎﾟｲﾝﾀ
 * @param int iscomp \n
 *        I:初期化ﾌｧｲﾙの圧縮種別(0以外:圧縮、0:非圧縮)
 * @return 初期化結果\n
 *        INIT_SUCCESS          // 正常終了\n
 *        INIT_ERR_MAXFILES     // 初期化失敗(OPEN上限越え)\n
 *        INIT_NOTCOMPRESSED    // 初期化失敗(非圧縮)\n
 *        INIT_MEMERR_FILEINFO  // ﾒﾓﾘ不足(ﾌｧｲﾙ情報)\n
 *        INIT_MEMERR_READBUF   // ﾒﾓﾘ不足(readﾊﾞｯﾌｧｴﾘｱ)\n
 *        INIT_MEMERR_FRAGS     // ﾒﾓﾘ不足(ﾌﾗｸﾞﾒﾝﾄｴﾘｱ)
 * @see calloc()
 * @see malloc()
 * @see free()
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* Vx.xx * <xx> * 02/07/31 * 新規作成                             * MMI石原 *
//****************************************************************************

int init_comp_fread(FILE *fp, int iscomp)
{

	// OPEN上限数すでにﾌｧｲﾙを開いている場合はそれ以上開かない
	if (opfileno >= sizeof(opfiles)/sizeof(opfiles[0])) {
		return INIT_ERR_MAXFILES;
	}
	// 非圧縮ﾌｧｲﾙの場合OPENしない
	if (iscomp == 0) {
		return INIT_ERR_NOTCOMPRESSED;
	}
	// ﾌｧｲﾙOPENに必要な情報を保存するﾒﾓﾘを確保
	opfiles[opfileno] = ((OPINFO *)calloc(1,sizeof(OPINFO)));
	if (opfiles[opfileno] == NULL) {
		return INIT_ERR_MEMFILEINFO;		// ﾒﾓﾘ確保に失敗したらｴﾗｰﾘﾀｰﾝ
	}

	opfiles[opfileno]->infp = fp;			// 今回OPENしたﾌｧｲﾙﾎﾟｲﾝﾀを保存
	opfiles[opfileno]->compress = iscomp;	// 今回OPENしたﾌｧｲﾙの圧縮情報を保存

	// 圧縮ﾌｧｲﾙ読込み用のﾊﾞｯﾌｧｴﾘｱをﾒﾓﾘ確保
	opfiles[opfileno]->buffer = ((unsigned char *)malloc(BUFFERSIZE));
	if (opfiles[opfileno]->buffer == NULL) {
		free(opfiles[opfileno]);			// ﾒﾓﾘ確保に失敗したらﾌｧｲﾙ情報ｴﾘｱを解放
		return INIT_ERR_MEMREADBUF;			// ｴﾗｰﾘﾀｰﾝ
	}
	// ﾌﾗｸﾞﾒﾝﾄｴﾘｱをﾒﾓﾘ確保
	opfiles[opfileno]->frags = (FRAGMENT *)malloc(sizeof(FRAGMENT) * (MAXFRAGS + 1));
	if (opfiles[opfileno]->frags == NULL) {
		free(opfiles[opfileno]->buffer);	// ﾒﾓﾘ確保に失敗したらﾊﾞｯﾌｧｴﾘｱを解放
		free(opfiles[opfileno]);			// ﾌｧｲﾙ情報ｴﾘｱを開放
		return INIT_ERR_MEMFRAGS;			// ｴﾗｰﾘﾀｰﾝ
	}
	// ﾌﾗｸﾞﾒﾝﾄｴﾘｱ未作成をｾｯﾄ
	opfiles[opfileno]->frags[opfiles[opfileno]->index = 0].count 
			= opfiles[opfileno]->frags[MAXFRAGS].count = -1;
	opfileno++;
	return INIT_SUCCESS;
}

//****************************************************************************
/**
 * init_comp_fread_Mem(圧縮画面ﾃﾞｰﾀﾌｧｲﾙ読出し初期化のﾒﾓﾘ版)\n
 *          ﾒﾓﾘに保持した画面データを読み込むための準備
 * @param int nSize \n
 *        I:画面データサイズ
 * @param unsigned char *pData \n
 *        I:画面データを保持した領域の先頭ポインタ
 * @return 初期化結果\n
 *        INIT_SUCCESS          // 正常終了\n
 *        INIT_ERR_MAXFILES     // 初期化失敗(OPEN上限越え)\n
 *        INIT_MEMERR_READBUF   // ﾒﾓﾘ不足(readﾊﾞｯﾌｧｴﾘｱ)\n
 *        INIT_MEMERR_FRAGS     // ﾒﾓﾘ不足(ﾌﾗｸﾞﾒﾝﾄｴﾘｱ)
 * @see	PNLLoadScreenData
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* V4.00 * <xx> * 02/12/25 * 新規作成                             * ILC清水 *
//****************************************************************************
int init_comp_fread_Mem(int nSize, unsigned char *pData)
{

	// OPEN上限数すでにﾌｧｲﾙを開いている場合はそれ以上開かない
	if (opfileno >= sizeof(opfiles)/sizeof(opfiles[0])) {
		return INIT_ERR_MAXFILES;
	}
	// ﾌｧｲﾙOPENに必要な情報を保存するﾒﾓﾘを確保
	opfiles[opfileno] = ((OPINFO *)calloc(1,sizeof(OPINFO)));
	if (opfiles[opfileno] == NULL) {
		return INIT_ERR_MEMFILEINFO;		// ﾒﾓﾘ確保に失敗したらｴﾗｰﾘﾀｰﾝ
	}

	opfiles[opfileno]->infp = (FILE *)pData;// 読み込み元のメモリポインタを保存
	opfiles[opfileno]->compress = READ_MEM;	// 読み込み元をメモリに設定
	opfiles[opfileno]->pMemData = pData;	// 読み込み元のメモリポインタを保存
	opfiles[opfileno]->nMemSize = nSize;	// 読み込み元のメモリサイズ
	opfiles[opfileno]->nOffset  = 0;		// 読み込み元の現在の位置

	// 圧縮ﾌｧｲﾙ読込み用のﾊﾞｯﾌｧｴﾘｱをﾒﾓﾘ確保
	opfiles[opfileno]->buffer = ((unsigned char *)malloc(BUFFERSIZE));
	if (opfiles[opfileno]->buffer == NULL) {
		free(opfiles[opfileno]);			// ﾒﾓﾘ確保に失敗したらﾌｧｲﾙ情報ｴﾘｱを解放
		return INIT_ERR_MEMREADBUF;			// ｴﾗｰﾘﾀｰﾝ
	}
	// ﾌﾗｸﾞﾒﾝﾄｴﾘｱをﾒﾓﾘ確保
	opfiles[opfileno]->frags = (FRAGMENT *)malloc(sizeof(FRAGMENT) * (MAXFRAGS + 1));
	if (opfiles[opfileno]->frags == NULL) {
		free(opfiles[opfileno]->buffer);	// ﾒﾓﾘ確保に失敗したらﾊﾞｯﾌｧｴﾘｱを解放
		free(opfiles[opfileno]);			// ﾌｧｲﾙ情報ｴﾘｱを開放
		return INIT_ERR_MEMFRAGS;			// ｴﾗｰﾘﾀｰﾝ
	}
	// ﾌﾗｸﾞﾒﾝﾄｴﾘｱ未作成をｾｯﾄ
	opfiles[opfileno]->frags[opfiles[opfileno]->index = 0].count 
			= opfiles[opfileno]->frags[MAXFRAGS].count = -1;
	opfileno++;
	return INIT_SUCCESS;
}

//****************************************************************************
/**
 * Set_Read_Mode(ファイル読み込みモードを変更する)\n
 * @param int nMode \n
 *        I:画面読み込みモード\n
 *			READ_FILE      (0)	圧縮無しでﾌｧｲﾙから読み込み\n
 *			READ_FILE_COMP (1)	圧縮有りでﾌｧｲﾙから読み込み\n
 *			READ_MEM       (2)	圧縮無しでﾒﾓﾘから読み込み \n
 *			READ_MEM_COMP  (3)	圧縮有りでﾒﾓﾘから読み込み 
 *			
 * @return 初期化結果\n
 *        INIT_SUCCESS          // 正常終了\n
 *        INIT_ERR_MAXFILES     // 初期化失敗(OPEN上限越え)\n
 *        INIT_MEMERR_READBUF   // ﾒﾓﾘ不足(readﾊﾞｯﾌｧｴﾘｱ)\n
 *        INIT_MEMERR_FRAGS     // ﾒﾓﾘ不足(ﾌﾗｸﾞﾒﾝﾄｴﾘｱ)
 * @see	PNLLoadScreenData
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* V4.00 * <xx> * 02/12/25 * 新規作成                             * ILC清水 *
//****************************************************************************
void Set_Read_Mode(int nMode)
{
	OPINFO	*opinfo;	// 現在ｵｰﾌﾟﾝしているﾌｧｲﾙ情報構造体へのﾎﾟｲﾝﾀ

	// 読み込み中でなければ処理しない
	if (opfileno == 0) {
		return;
	}

	opinfo = opfiles[opfileno - 1];
	opinfo->compress = nMode;
	return;
}


//****************************************************************************
/**
 * Term_Comp_Fread(圧縮画面ﾃﾞｰﾀﾌｧｲﾙ読出し終了処理)\n
 *          comp_fread()を実行完了した後、ﾌｧｲﾙCLOSEする前に必要なﾒﾓﾘを開放
 *          するための処理。
 * @param なし
 * @return なし
 * @see free()
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* Vx.xx * <xx> * 02/07/31 * 新規作成                             * MMI石原 *
//****************************************************************************

void term_comp_fread(void)
{
	// ﾒﾓﾘ一括読込み又は圧縮ﾌｧｲﾙ処理中なら関連ﾒﾓﾘを解放する
	if (opfileno > 0) {
		opfileno--;
		if( (opfiles[opfileno]->compress == READ_MEM) ||
			(opfiles[opfileno]->compress == READ_MEM_COMP) ){
			free((void *)opfiles[opfileno]->infp);
		}
		free(opfiles[opfileno]->frags);
		free(opfiles[opfileno]->buffer);
		free(opfiles[opfileno]);
	}
}

//****************************************************************************
/**
 * Comp_Fseek(圧縮画面ﾃﾞｰﾀﾌｧｲﾙｼｰｸ)\n
 *          現在ｵｰﾌﾟﾝ中の圧縮ﾌｧｲﾙに対してﾌｧｲﾙｼｰｸを行う。\n
 *          指定ﾌｧｲﾙが非圧縮の場合や解凍中のﾌｧｲﾙと別ﾌｧｲﾙを指定した場合には\n
 *          通常のfseekとして処理する。\n
 *          ｼｰｸ開始位置は現在位置から、ｵﾌｾｯﾄは正数とすること。\n
 *          Ver4:メモリからのデータ取り出しに対応
 * @param FILE *fp \n
 *        I:読出しﾌｧｲﾙﾎﾟｲﾝﾀ
 * @param long int offset \n
 *        I:ｼｰｸｵﾌｾｯﾄ
 * @param int whence \n
 *        I:ｼｰｸ開始位置
 * @return ｼｰｸの実行結果\n
 *        SEEK_SUCCESS     // ｼｰｸ成功\n
 *        SEEK_ERROR       // ｼｰｸ失敗
 * @see fseek()
 * @see comp_fread()
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* Vx.xx * <xx> * 02/07/31 * 新規作成                             * MMI石原 *
//* V4.00 * <xx> * 02/12/25 * ﾒﾓﾘからの読み込み時に対応            * ILC清水 *
//****************************************************************************
/* XXX */ /* no use? */
int comp_fseek(FILE *fp, long int offset, int whence)
{
	char buf_DMY[5];
	OPINFO	*opinfo;	// 現在ｵｰﾌﾟﾝしているﾌｧｲﾙ情報構造体へのﾎﾟｲﾝﾀ
	
	// 圧縮ﾌｧｲﾙ未ｵｰﾌﾟﾝなら通常のﾌｧｲﾙｼｰｸ
	if (opfileno == 0) {
		return fseek(fp, offset, whence);
	}

	opinfo = opfiles[opfileno - 1];

	// 読込み中のﾌｧｲﾙとは別ﾌｧｲﾙの場合通常のﾌｧｲﾙｼｰｸ
	if ((opinfo->infp) != fp) {
		return fseek(fp, offset, whence);
	}
	// 読込み中のﾌｧｲﾙが非圧縮の場合通常のﾌｧｲﾙｼｰｸ
	if (opinfo->compress==READ_FILE) {
		return fseek(fp, offset, whence);
	}
	// ｼｰｸ開始位置が現在位置以外の場合失敗ﾘﾀｰﾝ
	if (whence != SEEK_CUR) {
		// メモリから読み込む時は先頭位置を許可する 2002.12.25
		if( opinfo->compress==READ_MEM && whence==SEEK_SET ){
			opinfo->nOffset = offset;
			return SEEK_SUCCESS;
		} else {
		return SEEK_ERROR;
	}
	}
	// ｼｰｸｵﾌｾｯﾄが0の場合成功ﾘﾀｰﾝ
	if (offset == 0) {
		return SEEK_SUCCESS;
	}
	// 指定ｵﾌｾｯﾄ分だけﾀﾞﾐｰﾘｰﾄﾞすることでｼｰｸに代える
	size_t RET_comp_fread = SEEK_ERROR;
	while (offset > 0L) {
		// ｵﾌｾｯﾄがﾀﾞﾐｰﾘｰﾄﾞﾊﾞｯﾌｧより大きいならﾀﾞﾐｰﾘｰﾄﾞﾊﾞｯﾌｧ分だけﾀﾞﾐｰﾘｰﾄﾞ
		if (offset > sizeof(buf_DMY)) {
			// ﾀﾞﾐｰﾘｰﾄﾞの途中でﾘｰﾄﾞに失敗したらｼｰｸ失敗とする
			if ((RET_comp_fread = !comp_fread(buf_DMY, sizeof(buf_DMY), 1, fp)))
				break;
		// ｵﾌｾｯﾄがﾀﾞﾐｰﾘｰﾄﾞﾊﾞｯﾌｧ以下ならｵﾌｾｯﾄ分ﾀﾞﾐｰﾘｰﾄﾞして終了
		}else{
			RET_comp_fread = !comp_fread(buf_DMY, offset, 1, fp);
			break;
		}
		// ｵﾌｾｯﾄの残りを算出
		offset -= sizeof(buf_DMY);
	}
	return (int)RET_comp_fread;
}



