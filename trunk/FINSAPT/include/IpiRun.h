/*
//  INTACORE 転送用プログラム　ヘッダーファイル(1999.11.11)
//
//	IPIOpen()						ライブラリ初期化処理
//	IPIClose()						ライブラリ終了処理
//	IPIGetAppVersion()				本体情報関連	本体バージョン取得
//	IPICheckAppDataVersion()		指定データが本体で使用可能かのチェック
//	IPIGetAppLanguageFirst()		本体の対応言語情報取得(1回目)
//	IPIGetAppLanguageNext()			本体の対応言語情報取得(2回目以降)
//	IPIGetPrjData()					プロジェクト情報関連	プロジェクト情報取得
//	IPIGetPrjRelationFileFirst()	プロジェクト関連ファイル名取得(１回目)
//	IPIGetPrjRelationFileNext()		プロジェクト関連ファイル名取得(２回目以降)
//	IPIGetPrjUseMemSize()			プロジェクトの使用メモリサイズ取得
//	IPIGetPrjUseCommFirst()			使用通信先情報取得(１回目)
//	IPIGetPrjUseCommNext()			使用通信先情報取得(２回目以降)
//	IPIGetPrjDispSize()				設定画面サイズ取得
//	IPIGetPageDataFirst()			画面情報関連	画面情報取得(1回目)
//	IPIGetPageDataNext()			画面情報取得(2回目以降)
//	IPIGetPageRelationFileFirst()	画面データ関連ファイル名取得(1回目)
//	IPIGetPageRelationFileNext()	画面データ関連ファイル名取得(2回目以降)
//
//  関数追加( 2001.03.16 T.Shimizu )
//  IPIGetNSInfo()					ＡＰＴ情報取得
*/

/*プロジェクト情報*/
typedef struct _IPIPrjData {
	unsigned long	Ver;				/* データバージョン */
	char			szTittle[130];		/* プロジェクトタイトル */
	unsigned short	nSum;				/* チェックサム     */
} IPIPrjData;

/*画面情報*/
typedef struct _IPIPageData{
	unsigned long	Ver;				/* データバージョン */
	int				nPageNo;			/* 画面番号         */
	char			szTittle[130];		/* 画面タイトル     */
	unsigned short	nSum;				/* チェックサム     */
	short			nPack;				/* 圧縮有無         */
} IPIPageData;

/*ファイル情報*/
typedef struct _IPIFile{
	char			szFile[13];			/* ファイル名       */
	time_t			tTime;				/* タイムスタンプ   */
	long			lSize;				/* ファイルサイズ   */
} IPIFile;

/* ＡＰＴ情報 2001.03.16 T.Shimizu */
typedef struct IPINSINFO{
	unsigned short	nVersion;			/* APTバージョン    */
	short			nLang;				/* 言語情報         */
	char			szType[17];			/* 機種名称         */
} IPINSINFO;

#define IPIHandle void*
#define IPIPrjHandle void*

IPIHandle IPIOpen(
	void );
int IPIClose(
	IPIHandle Handle);		/* (i) ハンドル             */
int IPIGetAppVersion(
	IPIHandle Handle,		/* (i) ハンドル             */
	long *AppVer);			/* (o) バージョン           */
int IPICheckAppDataVersion(
	IPIHandle Handle,		/* (i) ハンドル             */
	long AppVer,			/* (i) 本体バージョン       */
	long DataVer);			/* (i) プロジェクトバージョンまたは画面データバージョン */
int IPIGetAppLanguageFirst(
	IPIHandle Handle,		/* (i) ハンドル             */
	long *pLang);			/* (o) 言語番号             */
int IPIGetAppLanguageNext(
	IPIHandle Handle,		/* (i) ハンドル             */
	long *pLang);			/* (o) 言語番号             */
IPIPrjHandle IPIOpenPrj(
	IPIHandle Handle,		/* (i) ハンドル				*/
	char *szPrjName);		/* (i) プロジェクト名（フルパス）*/
int IPIClosePrj(
	IPIPrjHandle PrjHandle);/* (i) ハンドル             */
int IPIGetPrjData(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
	IPIPrjData *PrjData);	/* (o) プロジェクト情報情報 */
int IPIGetPrjRelationFileFirst(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
	IPIFile *PrjFile);		/* (o) ファイル名 （プロジェクトファイルそのものも含む）*/
int IPIGetPrjRelationFileNext(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
	IPIFile *PrjFile);		/* (o) ファイル名 （プロジェクトファイルそのものも含む）*/
int IPIGetPrjUseMemSize(
	IPIPrjHandle PrjHandle);/* (i) プロジェクトハンドル */
int IPIGetPrjUseCommFirst(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
	char *szUseComm);		/* (o) 通信先情報文字列     */
int IPIGetPrjUseCommNext(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
	char *szUseComm);		/* (o) 通信先情報文字列     */
int IPIGetPrjDispSize(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
	long *SizeX,			/* (o) デフォルト画面サイズ(X) */
	long *SizeY); 			/* (o) デフォルト画面サイズ(Y) */
int IPIGetPageDataFirst(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
	IPIPageData *PageData);	/* (o) 画面情報情報         */
int IPIGetPageDataNext(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
	IPIPageData *PageData);	/* (o) 画面情報情報         */
int IPIGetPageRelationFileFirst(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
	IPIPageData *PageData,	/* (i) 画面情報情報         */
    IPIFile *PrjFile);		/* (o) ファイル名 （プロジェクトファイルそのものも含む）*/
int IPIGetPageRelationFileNext(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
    IPIFile *PrjFile);		/* (o) ファイル名 （プロジェクトファイルそのものも含む）*/

/* APT情報取得 2001.03.16 T.Shimizu */
int IPIGetNSInfo(
	IPIPrjHandle PrjHandle,	/* (i) プロジェクトハンドル */
    IPINSINFO *NsInfo);		/* (o) ＡＰＴ情報へのポインタ */
