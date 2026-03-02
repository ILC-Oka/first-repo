/****************************************************************************/
/*				(C) Copyright OMRON Corporation. 2001						*/
/*					All Rights Reserved										*/
/*--------------------------------------------------------------------------*/
/*		ターゲット	外部プログラム起動ＡＰＩ								*/
/****************************************************************************/
/* ファイル 名: extprog.c													*/
/* 処 理 概 要: reset(),getExtProgList(),execExtProg()						*/
/****************************************************************************/
/****************************************************************************/
/* 変 更 履 歴 : 															*/
/*	01/04/06 : MMI A.Matsushita : 新規作成									*/
/*	03/10/29 : HMI T.Ohtani		: 外部プログラムは再起動なしに改善			*/
/*	03/11/27 : HMI T.Ohtani		: extprog.lstの20行空け処理を削除<B>		*/
/*	04/05/15 : HMI T.Ohtani		: System Menuメモリカード転送対応			*/
/****************************************************************************/

/****************************************/
/*	インクルードファイル				*/
/****************************************/
#include "runv3commoninclude.h"
#include "ExtProg.h"
#include "portwr_common.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

/****************************************/
/*	マ  ク  ロ  定  義					*/
/****************************************/
#define	CFCTRL		0xB6000008
#define	CPURESET	0x0001

void reset() {
	system("init 6");
#if 0
	error_code 	ec=0;
	path_id 	path;
	ss_pt_prm	pb;

	ec = _os_open("/po0",O_RDWR,&path);
	if (ec!=0) {
		return ;
	}
	pb.addr = (u_int32)CFCTRL;
	pb.data = (u_int32)CPURESET;
	pb.size = (char) 2;
//	ec = _os_setstat(path,SS_PORTSET,&pb);
	if (ec!=0) {
		_os_close(path);
		return ;
	}
	_os_close(path);
	return ;
#endif
}

char * getKeyStr(char * keyval,	/* キーの値 戻り値 */
				 int32 keyvallen, /* キーの値の戻り値バッファの大きさ */
				 char * keyname, /* 取得するキー */
				 char * filename /* 検索するファイル名 */
				 ) {
	FILE * filep;
	char keybuf[MAX_CHAR_PER_LINE];
	size_t keynamelen;

	if (0 == (keynamelen = strlen(keyname))) {
		return NULL;
	}
	if (NULL == (filep = fopen(filename,"r"))) {
		return NULL;
	}
	for (;NULL != fgets(keybuf,MAX_CHAR_PER_LINE,filep);) {
		if (0==strncmp(keybuf,keyname,keynamelen)) {
			if ('=' == *(keybuf+keynamelen)) {
				strncpy(keyval,keybuf+keynamelen+1,keyvallen);
				fclose(filep);
				return keyval;
			}
		}
	}
	fclose(filep);
	return NULL;	/* 見つからないとき */
}

char * myitoa(char * charbuf, u_int32 buflen, u_int32 i) {
	/* [起動改善] 11個めが正しく表示されない不具合修正 */
	if (i>=10) {
		*charbuf++ = i/10+'0';
	}
	*charbuf++ = i%10+'0';
	*charbuf = '\0';
	return charbuf;
}

char *	createprogkey(char * Key, u_int32 KeyLength, u_int32 i, u_int32 langtype) {
	char numchar[10];
	char * keyp;
	Key[0] = '\0';
	strncat(Key,"prog",4);
	myitoa(numchar,10,i);
	strncat(Key,numchar,strlen(numchar));
	strncat(Key,"name",4);
	myitoa(numchar,10,langtype);
	strncat(Key,numchar,strlen(numchar));
	return Key;
}

char * createprogkey2(char * Key, u_int32 KeyLength, u_int32 langtype) {
	char numchar[10];
	char *keyp;
	Key[0] = '\0';
	strncat(Key,"*prog",5);
	strncat(Key,"name",4);
	myitoa(numchar,10,langtype);
	strncat(Key,numchar,strlen(numchar));
	return Key;

}

char *	createprogpagekey(char * Key, u_int32 KeyLength, u_int32 i) {
	char numchar[10];
	char * keyp;
	Key[0] = '\0';
	strncat(Key,"prog",4);
	myitoa(numchar,10,i);
	strncat(Key,numchar,strlen(numchar));
	strncat(Key,"page",4);
	return Key;
}

/* [起動改善] RUNを無条件で起動するスクリプトを出力する関数 */
int32 exec_Run( void ) {
	char Key[KEYLENGTH] ;
	FILE * chkresult;
	FILE * execfile;
	FILE * finishfile;

	system(EXTCHKRUN);
	chkresult = fopen(CHKRESULTFILE,"r");
	if (NULL == chkresult) {
		return ERR_FAIL_TO_EXEC_W;
	}
	fgets(Key,KEYLENGTH,chkresult);
	fclose (chkresult);
	if (NULL == Key) {
		return ERR_FAIL_TO_EXEC_W;
	}
	switch (Key[0]) {
	case '0':
		execfile = fopen(NEW_EXTPROGEXECFILE,"w");
		finishfile = fopen(EXTPROGFINISHFILE,"w");
		fputs(EXTEXECRUN,execfile);
		fputs("\n",execfile);
		fputs(EXTFINISHRUN,finishfile);
		fputs("\n",finishfile);
		fclose(finishfile);
		fclose(execfile);
		return 0;
	case '-':
		switch (Key[1]) {
		case '1':
			return ERR_FAIL_TO_EXEC;
			break;
		case '2':
			return ERR_FAIL_TO_EXEC_W;
			break;
		case '3':
			return ERR_FAIL_TO_EXEC_MSG;
			break;
		default:
			return ERR_FAIL_TO_EXEC_W;
			break;
		}
	default:
		return ERR_FAIL_TO_EXEC_W;
	}
}

/****************************************************************************/
/*モジュール名称: 外部起動プログラム生成用API								*/
/*モジュール説明: 外部起動プログラムのリストを/r0/extprog.lstに出力する		*/
/*引          数: u_int32 langtype : 作成する言語種別(0:日本語,1:英語)		*/
/*リ タ ー ン 値: SUCCESS:一覧作成成功										*/
/*				  その他:一覧作成失敗										*/
/*--------------------------------------------------------------------------*/
/*変  更  履  歴: 															*/
/*	01/04/06 : A.Matsushita:新規作成										*/
/*	03/10/29 : T.Ohtani:起動改善版のＵＩ対応 [起動改善]						*/
/*	03/11/27 : HMI T.Ohtani	: extprog.lstの20行空け処理を削除<B>			*/
/****************************************************************************/
int32 getExtProgList(u_int32 langtype) {

	FILE * outfilep;
	u_int32 totalprog = 0;
	u_int32 prognum = 0;	/* [起動改善] 関数内ローカル変数として移動 */

	char KeyVal[MAX_CHAR_PER_LINE];
	char Key[KEYLENGTH] ;


	/* 出力ファイルオープン */
	outfilep = fopen(PROGLISTOUTPUT, "w");
	if (NULL == outfilep) {
		return (ERR_CANNOTCREATE_PROGLIST);
	}

	/* 組み込みプログラムリスト作成 */
	{
		u_int32 langnum = 0;
		u_int32 i;
		/* プログラム数取得 */
		KeyVal[0] = '\0';
		if (NULL != getKeyStr(KeyVal,MAX_CHAR_PER_LINE,
								"prognum",INTPROGLISTFILE)) {
			prognum = (u_int32)atoi(KeyVal);
		}
		/* 言語数取得 */
		KeyVal[0] = '\0';
		if (NULL != getKeyStr(KeyVal,MAX_CHAR_PER_LINE,
								"numlang",INTPROGLISTFILE)) {
			langnum = (u_int32)atoi(KeyVal);
		}
		/* プログラム数・言語数妥当性チェック */
		if (   (0>=prognum)
			|| (prognum>=MAX_PROGNUMBER)
			|| (0>=langnum)
			|| (langnum>=MAX_LANGNUMBER)) {
				/* サイズが異常なときには、組み込みプログラムリストが
					壊れているため、組み込みプログラムリストはスキップ */
				goto extproglist;
		}
		/* 引数の言語種別の妥当性チェック */
		if (langtype >= langnum) {
			fclose(outfilep);
			return (ERR_CANNOTFIND_PROGLIST);
				/* 呼び出し元から不正な値で呼び出されている */
		}
		/* [起動改善] 組み込みプログラムリストの個数チェック(MAX20個) */
		if(prognum > MAX_PROGNUMBER){
			fclose(outfilep);
			return(ERR_CANNOTCREATE_PROGLIST);
		}
		/* 取り出し */
		for (i=0;i<prognum;i++) {
			KeyVal[0] = '\0';
			Key[0] = '\0';
			if (NULL != getKeyStr(KeyVal,MAX_CHAR_PER_LINE,
							createprogkey(Key,KEYLENGTH,i,langtype),
							INTPROGLISTFILE)) {
				fputs(KeyVal,outfilep);
				totalprog++;
			}
		}
	}

extproglist:
	/* 外部プログラムリスト作成 */
	{
		DIR *rootdirp;
		struct dirent * dir;
		DIR *dirp;
		struct dirent * dir2;
		u_int32 i,j;
		char pathname[MAX_SEARCH_PATH_LENGTH];
		char chkprogname[MAX_SEARCH_PATH_LENGTH];
		struct stat statbuf;
		/* 外部プログラムルートオープン */
		rootdirp = opendir(EXTPROGROOTDIR);
		if (NULL == rootdirp) {
			/* コンパクトフラッシュ未挿入 */
//=========================================
//[NSV3 Porting] : double free not allowed
//=========================================
#ifndef _LINUX
			fclose(outfilep);
#endif
			if (totalprog == 0) {
				fclose(outfilep);
				return (ERR_CANNOTFIND_PROGLIST);
			}
			fclose(outfilep);
			return SUCCESS;
		}
		/* プログラムのそれぞれのエントリに対して調査を行う */
		for (i=0;i<MAX_SEARCH_AT0_DIRS;i++) {
			dir = readdir(rootdirp);
			if (NULL == dir) {
				break;
				/* dir検索終わり */
			}
			pathname[0] = '\0';			/* フルパス名称作成 */
			strcat(pathname,EXTPROGROOTDIR);
			strcat(pathname,"/");
			strcat(pathname,dir->d_name);
			if (-1 == stat(pathname,&statbuf)) {
				/* ディレクトリのエントリの状態取得失敗 */
				continue;
			}
			if (!(S_IFDIR & statbuf.st_mode)) {
				/* パスがディレクトリでないとき */
				continue;
			}
			dirp = opendir(pathname);
			if (NULL == dirp) {
				/* ディレクトリ情報取得失敗 */
				continue;
			}
			/* 各ディレクトリの中身をチェックする */
			for (j=0;j<MAX_SEARCH_AT0_DIRS;j++) {
				dir2 = readdir(dirp);
				if (NULL == dir2) {
					break;
					/* 別のディレクトリのチェックを行う */
				}
				if (0==strncmp(dir2->d_name,EXTPR_CHKPROG_HDR,strlen(EXTPR_CHKPROG_HDR))) {
					/* ファイル名チェック */
					chkprogname[0]='\0';
					strcat(chkprogname,pathname);
					strcat(chkprogname,"/");
					strcat(chkprogname,dir2->d_name);
					Key[0]='\0'; KeyVal[0]='\0';
					if (NULL != getKeyStr(KeyVal,MAX_CHAR_PER_LINE,
							createprogkey2(Key,KEYLENGTH,langtype),
							chkprogname)) {
						fputs(KeyVal,outfilep);
						totalprog++;
					}
				}
			}
			closedir(dirp);
		}
		closedir(rootdirp);
	}
	fclose(outfilep);
	return SUCCESS;
}


/****************************************************************************/
/*モジュール名称: 外部起動プログラム実行用API								*/
/*モジュール説明: 指定された種別のプログラム起動用スクリプトを出力する		*/
/*引          数: u_int32 lprognum : プログラム番号(リスト部品の行番号)		*/
/*				  u_int32 numtype  : 起動のタイプ							*/
/*				  char	  param	   : 起動時のパラメータ(現在未使用)			*/
/*リ タ ー ン 値: 0:起動準備完了											*/
/*				  4000～:RUNに組み込まれている外部プログラム画面番号		*/
/*				  -1:起動失敗(何もしないエラー）							*/
/*				  -2:起動失敗(「起動できませんでした」ダイアログ表示)		*/
/*				  -3:起動失敗(/r0/extresultmsg内のメッセージ表示)			*/
/*				  その他:一覧作成失敗										*/
/*--------------------------------------------------------------------------*/
/*変  更  履  歴: 															*/
/*	01/04/06:A.Matsushita:新規作成											*/
/*	03/10/29:T.Ohtani:起動改善版のＵＩ対応									*/
/*	03/11/27 : HMI T.Ohtani		: extprog.lstの20行空け処理を削除<B>		*/
/*	04/05/15 : HMI T.Ohtani		: System Menuメモリカード転送対応			*/
/*	05/10/28 : ILC S.Nakata		: 起動改善２。*execActionExキー対応		    */
/****************************************************************************/
int32 execExtProg(u_int32 lprognum, u_int32 numtype, char * param ) {
	char KeyVal[MAX_CHAR_PER_LINE];
	char Key[KEYLENGTH] ;

	u_int32 linenum = 0;
	u_int32 elinenum = 0;
	int32 execRun_ret = 0;

/* 組み込みプログラムリスト作成 */
	{
		char execprogname[MAX_SEARCH_PATH_LENGTH];
		char finishprogname[MAX_SEARCH_PATH_LENGTH];
		u_int32 prognum = 0;
		u_int32 langnum = 0;
		u_int32 i;
		FILE * execfile;
		FILE * finishfile;
		FILE * chkresult;

	/* プログラム数取得 */
		KeyVal[0] = '\0';
		if (NULL != getKeyStr(KeyVal,MAX_CHAR_PER_LINE,
								"prognum",INTPROGLISTFILE)) {
			prognum = (u_int32)atoi(KeyVal);
		}
	/* 言語数取得 */
		KeyVal[0] = '\0';
		if (NULL != getKeyStr(KeyVal,MAX_CHAR_PER_LINE,
								"numlang",INTPROGLISTFILE)) {
			langnum = (u_int32)atoi(KeyVal);
		}
	/* プログラム数・言語数妥当性チェック */
		if (   (0>=prognum)
			|| (prognum>=MAX_PROGNUMBER)
			|| (0>=langnum)
			|| (langnum>=MAX_LANGNUMBER)) {
				/* サイズが異常なときには、組み込みプログラムリストが
					壊れているため、組み込みプログラムリストはスキップ */
				goto extproglist2;
		}
	/* 組み込みかどうかを調べる */
		switch (numtype) {
			case 0: /* 行番号指定 */
				linenum=prognum;
			case 1: /* 固定識別番号指定 */
				/* 組み込みの場合、行番号と固定識別番号が同じになる */
				/* NSJ対応　2005.03.10 関上 */
				/* 特殊機能に表示しない機能も動作可能にする */
				if (lprognum < MAX_PROGNUMBER) {
					/* この場合、組み込みプログラムとなる */
					Key[0] = '\0';
					KeyVal[0] = '\0';
					if (NULL != getKeyStr(KeyVal,MAX_CHAR_PER_LINE,
									createprogpagekey(Key,KEYLENGTH,lprognum),
								INTPROGLISTFILE)) {
						i = (int32)atoi(KeyVal);
						if (i >= 4000 && i <= 6000){
							return i;
						}
						else if(9999 == i){ /* メモリカード転送のとき */
							system("/fr0/sys/aptextchk_p01.sh");
							chkresult = fopen(CHKRESULTFILE,"r");
							if (NULL == chkresult) {
								/* チェックプログラムが結果を出力していないので */
								/* 起動チェックに失敗したものとみなす */
								return ERR_FAIL_TO_EXEC_W;
							}
							fgets(Key,KEYLENGTH,chkresult);
							fclose (chkresult);
							if (NULL == Key) {
								return ERR_FAIL_TO_EXEC_W;
							}
							switch (Key[0]) {
							case '0':
								execfile = fopen(NEW_EXTPROGEXECFILE,"w");
								finishfile = fopen(EXTPROGFINISHFILE,"w");
								if (NULL != execfile && NULL != finishfile) {
									/* execfile名,finishfile名生成 */
									execprogname[0]='\0';
									finishprogname[0]='\0';
									strcat(execprogname,"/fr0/sys/aptextexec_p01.sh\n");
									strcat(finishprogname,"/fr0/sys/aptextfinish_p01.sh\n");
									fputs(execprogname,execfile);
									fputs(finishprogname,finishfile);
									fclose(finishfile);
									fclose(execfile);
									if (0!=chmod(NEW_EXTPROGEXECFILE,0x00000777)
												|| 0!=chmod(EXTPROGFINISHFILE,0x00000777)) {
										return ERR_FAIL_TO_EXEC_W;
									}
									return 0;
								}
							case '-':
								switch (Key[1]) {
								case '1':
									return ERR_FAIL_TO_EXEC;
									break;
								case '2':
									return ERR_FAIL_TO_EXEC_W;
									break;
								case '3':
									return ERR_FAIL_TO_EXEC_MSG;
									break;
								default:
									return ERR_FAIL_TO_EXEC_W;
									break;
								}
								break;
							default:
								return ERR_FAIL_TO_EXEC_W;
							}
						} else {
							return ERR_FAIL_TO_EXEC;
								/* 組み込みプログラムなのにキーが取れない */
						}
					}
				break;
			case 2:
			/* [起動改善] RUNの無条件起動用スクリプト出力 */
				return exec_Run();
			default:
				return ERR_INVALID_NUMTYPE;
			}
		}
	}

extproglist2:
/* 外部プログラムリスト作成 */
	{
		DIR *rootdirp;
		struct dirent * dir;
		DIR *dirp;
		struct dirent * dir2;
		u_int32 i,j,extlst_no;
		u_int32 execAction;		/* [起動改善] リセット要否のフラグ(1-9998:リセットなし,0,9999:リセットする) */
		u_int32 execActionEx;	/* [起動改善2] 外部プログラムでもRUNに番号を返す(4036：ラダーモニタ) By ILC */
		char pathname[MAX_SEARCH_PATH_LENGTH];
		char chkprogname[MAX_SEARCH_PATH_LENGTH];
		char execprogname[MAX_SEARCH_PATH_LENGTH];
		char finishprogname[MAX_SEARCH_PATH_LENGTH];
		char KeyVal_2[MAX_CHAR_PER_LINE];
		char str[PROGNAMELENGTH+1] ;
		struct stat statbuf;
		FILE * chkresult;
		FILE * execfile;
		FILE * finishfile;
		FILE * extprog_lst;

		/* [起動改善] 起動プログラム登録外の番号の場合エラーとする */
		extprog_lst = fopen(PROGLISTOUTPUT,"r");
		if (extprog_lst == NULL) {
			return ERR_FAIL_TO_EXEC;
		}
		for (extlst_no=0;;extlst_no++) {
			if (NULL == fgets(str,PROGNAMELENGTH,extprog_lst)) {
				break;
			}
		}
		fclose(extprog_lst);

		if ((0 == numtype) && (extlst_no <= lprognum)) {
			return ERR_FAIL_TO_EXEC;
		}
		/* [起動改善] 外部プログラムの番号が１から並ぶように正規化 */
		if (numtype == 0) {
			elinenum = lprognum - linenum;
		}
		/* 外部プログラムルートオープン */
		rootdirp = opendir(EXTPROGROOTDIR);
		if (NULL == rootdirp) {
			/* コンパクトフラッシュ未挿入 */
			return ERR_FAIL_TO_EXEC_W;
		}
		/* プログラムのそれぞれのエントリに対して調査を行う */
		for (i=0;i<MAX_SEARCH_AT0_DIRS;i++) {
			dir = readdir(rootdirp);
			if (NULL == dir) {
				break;
				/* dir検索終わり */
			}
			pathname[0] = '\0';			/* フルパス名称作成 */
			strcat(pathname,EXTPROGROOTDIR);
			strcat(pathname,"/");
			strcat(pathname,dir->d_name);
			if (-1 == stat(pathname,&statbuf)) {
				/* ディレクトリのエントリの状態取得失敗 */
				continue;
			}
			if (!(S_IFDIR & statbuf.st_mode)) {
				/* パスがディレクトリでないとき */
				continue;
			}
			dirp = opendir(pathname);
			if (NULL == dirp) {
				/* ディレクトリ情報取得失敗 */
				continue;
			}
			/* 各ディレクトリの中身をチェックする */
			for (j=0;j<MAX_SEARCH_AT0_DIRS;j++) {
				dir2 = readdir(dirp);
				if (NULL == dir2) {
					break;
					/* 別のディレクトリのチェックを行う */
				}
				if (0==strncmp(dir2->d_name,EXTPR_CHKPROG_HDR,strlen(EXTPR_CHKPROG_HDR))) {
					/* ファイル名チェック */
					chkprogname[0]='\0';
					strcat(chkprogname,pathname);
					strcat(chkprogname,"/");
					strcat(chkprogname,dir2->d_name);
					/* [起動改善] リセット要否の判定 */
					execAction = 9999;	/* [起動改善] 旧ラダモニ、プロコンの場合、9999となる */
					KeyVal_2[0]='\0';
					if(NULL != getKeyStr(KeyVal_2,MAX_CHAR_PER_LINE,
											"*execAction",chkprogname)){
						execAction = (u_int32)atoi(KeyVal_2);
					}
					/* [起動改善2] ランチャーによりラダーモニタを起動させる場合 By ILC */
					execActionEx = 9999;	/* [起動改善2] 新ラダモニ起動の場合、4036となる By ILC */
					KeyVal_2[0]='\0';
					if(NULL != getKeyStr(KeyVal_2,MAX_CHAR_PER_LINE,
											"*execActionEx",chkprogname)){
						execActionEx = (u_int32)atoi(KeyVal_2);
					}
					/* 起動チェックプログラムの個数と行番号は等しいとみなす */
					switch(numtype) {
					case 0: /* 行番号指定 */
						if (elinenum == 0) {
							system(chkprogname);
							chkresult = fopen(CHKRESULTFILE,"r");
							if (NULL == chkresult) {
								/* チェックプログラムが結果を出力していないので */
								/* 起動チェックに失敗したものとみなす */
								closedir(rootdirp);
								closedir(dirp);
								return ERR_FAIL_TO_EXEC_W;
							}
							fgets(Key,KEYLENGTH,chkresult);
							fclose (chkresult);
							if (NULL == Key) {
								closedir(rootdirp);
								closedir(dirp);
								return ERR_FAIL_TO_EXEC_W;
							}
							switch (Key[0]) {
							case '0':
								/* 起動チェック成功 */
								/* [起動改善2] 新ラダモニ起動の場合、4036となる By ILC */
								if(9999 != execActionEx ) {
									/* APT EXTERNAL PROGRAM CHECK LISTのexecActionExに定義されている値で返す mod by ILC */
									return (execActionEx+EXT_PRG_OFFSET);
								}
								if(9999 == execAction || 0 == execAction){
									/* [起動改善] 旧ラダモニ、プロコンの場合か、リセットしない場合 */
									execfile = fopen(EXTPROGEXECFILE,"w");
									if (NULL != execfile) {
										/* execfile名生成 */
										char * progfooter;
										execprogname[0]='\0';
										strcat(execprogname,pathname);
										strcat(execprogname,"/");
										strcat(execprogname,EXTPR_EXECPROG_HDR);
										progfooter = dir2->d_name;
										progfooter += strlen(EXTPR_CHKPROG_HDR);
										strcat(execprogname,progfooter);
										/* 妥当性チェック */
										/* 今回リリースでは略 */
										if (param != NULL) {
											strcat(execprogname," ");
											strcat(execprogname,param);
										}
										strcat(execprogname,"\n");
										fputs(execprogname,execfile);
										fclose(execfile);
										if (0!=chmod(EXTPROGEXECFILE,0x00000777)) {
											closedir(rootdirp);
											closedir(dirp);
											return ERR_FAIL_TO_EXEC_W;
										}
										reset();
										closedir(rootdirp);
										closedir(dirp);
										return SUCCESS;
									} else {
										closedir(rootdirp);
										closedir(dirp);
										return ERR_FAIL_TO_EXEC_W;
									}
									break;
								} else{
									/* [起動改善] リセットしないアプリの場合 */
									execfile = fopen(NEW_EXTPROGEXECFILE,"w");
									finishfile = fopen(EXTPROGFINISHFILE,"w");
									if (NULL != execfile && NULL != finishfile) {
										/* execfile名,finishfile名生成 */
										char * exec_progfooter;
										char * finish_progfooter;
										execprogname[0]='\0';
										finishprogname[0]='\0';
										strcat(execprogname,pathname);
										strcat(finishprogname,pathname);
										strcat(execprogname,"/");
										strcat(finishprogname,"/");
										strcat(execprogname,EXTPR_EXECPROG_HDR);
										strcat(finishprogname,EXTPR_EXECPROG_HDR_FINISH);
										exec_progfooter = dir2->d_name;
										finish_progfooter = dir2->d_name;
										exec_progfooter += strlen(EXTPR_CHKPROG_HDR);
										finish_progfooter += strlen(EXTPR_CHKPROG_HDR);
										strcat(execprogname,exec_progfooter);
										strcat(finishprogname,finish_progfooter);
										/* 妥当性チェック */
										/* 今回リリースでは略 */
										if (param != NULL) {
											strcat(execprogname," ");
											strcat(finishprogname," ");
											strcat(execprogname,param);
											strcat(finishprogname,param);
										}
										strcat(execprogname,"\n");
										strcat(finishprogname,"\n");
										fputs(execprogname,execfile);
										fputs(finishprogname,finishfile);
										fclose(finishfile);
										fclose(execfile);
										if (0!=chmod(NEW_EXTPROGEXECFILE,0x00000777)
													|| 0!=chmod(EXTPROGFINISHFILE,0x00000777)) {
											closedir(rootdirp);
											closedir(dirp);
											return ERR_FAIL_TO_EXEC_W;
										}
										closedir(rootdirp);
										closedir(dirp);
										return 0;
									}
								}
							case '-':
								switch (Key[1]) {
								case '1':
									closedir(rootdirp);
									closedir(dirp);
									return ERR_FAIL_TO_EXEC;
									break;
								case '2':
									closedir(rootdirp);
									closedir(dirp);
									return ERR_FAIL_TO_EXEC_W;
									break;
								case '3':
									closedir(rootdirp);
									closedir(dirp);
									return ERR_FAIL_TO_EXEC_MSG;
									break;
								default:
									closedir(rootdirp);
									closedir(dirp);
									return ERR_FAIL_TO_EXEC_W;
									break;
								}
								break;
							default:
								closedir(rootdirp);
								closedir(dirp);
								return ERR_FAIL_TO_EXEC_W;
							}
						} else {
							elinenum--;
						}
						break;
					case 1:	/* 固定識別番号指定 */
						break;
					default:
						break;
					}
				}
			}
			closedir(dirp);
		}
		closedir(rootdirp);
	}
	return SUCCESS;
}
