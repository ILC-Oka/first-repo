// @(h) FromIo.c
/*
	INTACORE for OS-9
		SH-4のFromパス取得関数
*/

//===========================================================================
//	_waccess
//===========================================================================

// 2000.11.02	T.Shimizu IPPが有った場合のdirクローズ処理追加
// 2001.05.18	T.Shimizu vecファイルではaccess関数を使用しないよう変更
//===========================================================================

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


#define FROM_PATHW1	"/fr1"
#define FROM_PATHW2	"/fr2"
#define FROM_PATHRAM	"/r0"
#define FROM_PATHCF	"/at0"
#ifdef FR_IO_WR
#define FROM_PATHR1	"/fr1"
#define FROM_PATHR2	"/fr2"
#else

#define FROM_PATHR1	"/fr1"
#define FROM_PATHR2	"/fr2"
#endif
//KIMURA 2000/08/10 IPP読み込み異常処理 start
#define FROM_PATHR0	"/fr0/run"
//KIMURA 2000/08/10 IPP読み込み異常処理 end
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール

static char g_szFullPath[256] = {0};

#ifdef _DEBUG
#define DEBUG_ONLY(a) a
#else
#define DEBUG_ONLY(a)
#endif


/*KIMURA 2001/12/19 FROMチェックを省く start */
/*
//
//  機能     : fromアクセス用のパスを作成する
//  
//  機能説明 : 読み出し書き込みモードによりパスを変える
//			
//  返り値   : パス文字列へのポインタ
//
*/
char *MakeFromPath1(const char *fname, int mode)
{
	if ( !mode ){
		sprintf(g_szFullPath,"%s/%s",FROM_PATHR1,fname);
	}else{
		sprintf(g_szFullPath,"%s/%s",FROM_PATHW1,fname);
	}
	return (g_szFullPath);
}

char *MakeFromPath2(const char *fname, int mode)
{
	/* V1ハード以降は/fr2は存在しない */
	/* Ver6.11以降は/fr1に無い場合は/r0を参照する (YKK対応) */
	sprintf(g_szFullPath,"%s/%s",FROM_PATHRAM,fname);
	return (g_szFullPath);
}
/*KIMURA 2001/12/19 FROMチェックを省く end */

//////////////////////////////////////////////////////////////////////////////
/**
 * ファイル名にオープン用のパスを追加した文字列のポインタを返す\n
 * 各種設定ファイル、形状指定ファイル、画像ファイルのパス作成は本関数にて\n
 * 行われる
 *
 * @param char		*fname \n
 *			I: ファイル名
 * @param int		mode \n
 *			I: オープンモード (0=read / 0以外=write/-1=何もしない)
 *
 * @return	ファイルパスのポインタ\n
 *
 * @note V1ハード以降は/fr2(拡張ﾒﾓﾘ)は存在しない
 * @note NSV61 : V6.11以降は/fr1にﾌｧｲﾙが無い場合は/r0を参照する(YKK対応)
 */
char *FromPathCheck(const char *fname, int mode)
{
	short	i = 0;
	char	cExt[8] = {0};
//======================================
//NSV3 Porting::Fix for Redmine #11431
//======================================
#ifdef _LINUX
	char *temp = fname;
	RemoveExtraR(temp);
#endif
	
	sprintf(g_szFullPath,"%s/%s",FROM_PATHR1,fname);
	
	// todo 1. 
	if( mode == -1 ){
		return g_szFullPath;
	}
	
	/* [性能改善]vecファイルの時は/fr1のみとしopen_vecで対応する 2001.05.18 T.Shimizu */
	short nlen = strlen( g_szFullPath );
	strcpy( cExt, &g_szFullPath[nlen-3] );
	for( i=0 ; cExt[i]!=0x00 ; i++ ){
		cExt[i] = (char)toupper( cExt[i] );
	}
	
	if ( !strcmp( cExt, "VEC" ) ){
		return (g_szFullPath);
	}

	if (access(g_szFullPath, 00) != 0) {
		/* V1ハード以降は/fr2は存在しない */
		/* Ver6.11以降は/fr1に無い場合は/r0を参照する (YKK対応) */
		sprintf(g_szFullPath,"%s/%s",FROM_PATHRAM,fname);
		if (access(g_szFullPath, 00) != 0) {
			/* /r0にも無い場合は/at0を参照する (松下PDP対応) 2005.04.26 */
			sprintf(g_szFullPath,"%s/%s",FROM_PATHCF,fname);
		}
	} else {
		if ( mode ){
			sprintf(g_szFullPath,"%s/%s",FROM_PATHW1,fname);
		}
	}
	return (g_szFullPath);
}

/** …… 
@Todo 1. KIMURA 2000/08/10 意味なし   と思う 
*/

//---------------------------------------------------------------------------
//
// 画面ファイルの検索
//
//Parameters	fname: file name
//				mode : 0 read / 1 write
//Return Value  検索された画面ファイル
// XMLプロジェクトファイル検索機能追加
//---------------------------------------------------------------------------
static const char* SUFFIX_IPP = "IPP";
static const char* SUFFIX_XNB = "XNB";
char *SearchPrjFile( char *lpPath )
{	
	static short fr_flg = 1;
	static DIR * dirp;
#ifdef _LINUX
	const struct dirent *d;
#else //_LINUX
	struct direct *d;
#endif //_LINUX
	uint i;
	static char filename[256];
	
	ASSERT(lpPath != NULL);

	if( wincmn->getfErrorReadIPP() ){               //KIMURA 2000/08/10 IPP読み込み異常処理 start
		dirp = opendir(FROM_PATHR0);
		DEBUG_ONLY(printf("opendir(%s) return %p\n", FROM_PATHR0, dirp));
		strcpy(lpPath,FROM_PATHR0);
		if (dirp == NULL) {
			return (NULL);
		}
	}else{
		if( fr_flg == 1 ){
			dirp = opendir(FROM_PATHR1);
			DEBUG_ONLY(printf("opendir(%s) return %p\n", FROM_PATHR1, dirp));
			strcpy(lpPath,FROM_PATHR1);
			if (dirp == NULL) {
				fr_flg = 2;
				dirp = opendir(FROM_PATHR2);
				DEBUG_ONLY(printf("opendir(%s) return %p\n", FROM_PATHR2, dirp));
				strcpy(lpPath,FROM_PATHR2);
				if (dirp == NULL) {
					fr_flg = 1;
					return (NULL);
				}
			}
		}else{
			dirp = opendir(FROM_PATHR2);
			DEBUG_ONLY(printf("opendir(%s) return dirp\n", FROM_PATHR2, dirp));
			strcpy(lpPath,FROM_PATHR2);
			if (dirp == NULL) {
				fr_flg = 1;
				return (NULL);
			}
		}
	}                                              //KIMURA 2000/08/10 IPP読み込み異常処理 end
	while (d = readdir(dirp)) {
		DEBUG_ONLY(printf("file=%s\n", d->d_name));
#if 0
		char* p = strchr(d->d_name,'.');
		if( p == NULL ) continue;
		for(i=1; i<strlen(d->d_name); i++)
			p[i] = toupper(p[i]);
		p[i]='\0';
		DEBUG_ONLY(printf("ext=%s\n", p));
		if ((!memcmp(&p[1],SUFFIX_IPP,3)) || (!memcmp(&p[1],SUFFIX_XNB,3))) {
			strcpy(filename,d->d_name);
			closedir(dirp);			/* CLOSE�����ǉ� 2000.11.02 */
			return(filename);
		}
#else	//fix:readdir���Ԃ��|�C���^���w�������������������Ă͂Ȃ�Ȃ�!!
		if( 0 == strcmp(d->d_name, ".") ||  0 == strcmp(d->d_name, "..") )
		{
			//�f�B���N�g���G���g�����w���Ă���Ȃ疳��
			continue;
		}
		const char* p = strrchr(d->d_name,'.');	//�g���q������
		if( p != NULL && ( 0 == strcasecmp(p+1, SUFFIX_IPP) || 0 == strcasecmp(p+1, SUFFIX_XNB) ) )
		{
			//�g���q������A���ꂪIPP or XNB�̂Ƃ��A�����ɗ���
			strcpy(filename,d->d_name);
			closedir(dirp);			/* CLOSE処理追加 2000.11.02 */
			return(filename);
		}
#endif
	}

	/* fr1に無ければfr2に切り換えて再度呼び出し */
	if ( fr_flg == 1 ){
		closedir(dirp);
		fr_flg = 2;
		//todo 1
		return( SearchPrjFile(lpPath) );
		//todo 1
	}
	closedir(dirp);
	return (NULL);
}
