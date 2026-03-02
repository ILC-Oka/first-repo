#include	<shellapi.h>

/*ｊｐｅｇのコメントなどのテキスト情報を格納するﾃｰﾌﾞﾙ*/
typedef struct tagJPEGTEXT{
	int		memosize;		/*メモのﾊﾞｲﾄ数*/
	HANDLE	hMemo;			/*メモの内容が格納されているﾒﾓﾘﾌﾞﾛｯｸのﾊﾝﾄﾞﾙ*/
} JPEGTEXT;
typedef JPEGTEXT FAR	*LPJPEGTEXT;
typedef JPEGTEXT		*PJPEGTEXT;

/*ｊｐｅｇの画像の情報を格納するﾃｰﾌﾞﾙ*/
typedef struct tagJPEGTABLE{
	WORD	width;			/*画像の幅*/
	WORD	height;			/*画像の高さ*/
	WORD	jColor;			/*色 0:ﾌﾙｶﾗｰ 1:ﾓﾉｸﾛ*/
	WORD	q;				/*画質（綺麗　１・・・２５５　粗い）*/
	WORD	YUVtype;
/*YUVﾀｲﾌﾟ 1=Y:U:V=4:4:4 2=4:2:2(横長) 3=4:2:2(縦長) 4:4:1:1*/
	WORD	rstm;			/*ﾘｽﾀｰﾄﾏｰｶｰ間隔*/
	WORD	qt[2][64];
} JPEGTABLE;

typedef JPEGTABLE FAR	*LPJPEGTABLE;
typedef JPEGTABLE		*PJPEGTABLE;

typedef struct tagJPEG{
	JPEGTEXT			jpegText;
	JPEGTABLE			jpegTable;
} JPEG;
typedef JPEG FAR		*LPJPEG;
typedef JPEG			*PJPEG;

#define MemoryPoorJpegError				101
									/*メモリが確保できなかったよ～ん*/
#define MemoryLockJpegError				102
									/*メモリを移動禁止にできなかったよ～ん*/
#define FileOpenJpegError				103
									/*ファイルがオープンできなかったよ～ん*/
#define FileReadJpegError				104
									/*ファイルのデータを読み込めないよ～ん*/
#define NoJpegDataError					105
									/*ｊｐｅｇデータじゃないみたい*/
#define	NotSupportJpegDataError			106
									/*未対応のｊｐｅｇデータです*/

#ifdef __cplusplus
extern "C" {
#endif

/*ｊｐｅｇファイルを読み込んでＤＩＢのﾒﾓﾘﾌﾞﾛｯｸに格納します*/
int FAR PASCAL ReadJpegFile(LPSTR, HANDLE FAR *);
/*ｊｐｅｇファイルを読み込んでＤＩＢのﾒﾓﾘﾌﾞﾛｯｸに格納します(マルチタスク版)*/
int FAR PASCAL ReadJpegFile1(LPSTR, HANDLE FAR *);

/*ｊｐｅｇの情報をテーブルに読み込みます。*/
int FAR PASCAL ReadJpegTable(LPSTR, HANDLE FAR *);
/*ｊｐｅｇテーブルの初期化とメモリの確保*/
int FAR PASCAL InitJpeg(HANDLE FAR *);
/*ｊｐｅｇテーブルのメモリの解放*/
void FAR PASCAL EndJpeg(HANDLE);

#ifdef __cplusplus
}
#endif

