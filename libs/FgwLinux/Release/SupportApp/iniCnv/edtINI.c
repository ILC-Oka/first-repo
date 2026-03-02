/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 2005
 *		All Rights Reserved
 *-----------------------------------------------------*/
#define _OPT_PROTOS
//#include <modes.h>
#include <stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include <FgwGenlib.h>
#include <Fgw/FgwProfile.h>

enum{
	eCMD = 0
,	eOPT = 1
,	eFIL = 2
,	eSEC = 3
,	eKEY = 4
,	eREP = 5
,	eSWP = 6
};

enum {
	eBEFORE
,	eINSECT
,	eAFTER
,	eOUTSECT
,	eREPKEY
,	eADDKEY
,	eDELKEY
,	eREPSTR
,	eADDSTR
,	eDELSTR
,	eFedt = 0x4000
};

char			buff[1024];
char			repb[1024];


#define	TEMPFNAME	"/r0/edit.tmp"

#define		FAM_READ		O_RDONLY
#define		FAM_WRITE		O_RDWR

int readln(int fp, char* buf, int len){
	char*	p = buf;

	if ( len < 1 ){
		return	-1;
	}

	while( len-- > 0 && read( fp, p, 1 ) ){
		p++;
	}

	return	p - buf;
}

int writeln(int fp, char* buf, int len){
	char	cr = 0x0D;
	int		r;
	r = write( fp, buf, len );
	write( fp, &cr, 1 );
	return	r;
}

/*************************************************************
	存在するキーに対するキー内文字列の編集
		eREPSTR
		eADDSTR
		eDELSTR
	buff[]内の=文字以降がキー文字列となる。
	編集した文字列を一旦repb[]に格納する
	編集完了後、repb[]の内容をbuff[]に格納し直す
	編集後の文字列長を返す。
 *************************************************************/
int keyStrEdt( int mode, int argc, char** argv ){
	char*	s;
	char*	s0;
	char*	d;
	char*	e;
	int		q;

	s = buff;		/* 編集対象文字列	*/
	d = repb;		/* 編集後の文字列	*/
	e = argv[eREP];	/* 検索文字列		*/

	/* 後に文字列を追加 */
	if ( (mode == eADDSTR) && (argv[1][2]=='e') ){
		/* repb[]を用いずに、直接buff[]を編集する */
		/* 改行の直前まで進める */
		while( *s++ != 0x0D );

		/* 追加文字列を出力 */
		for ( q = eSWP; q < argc; ){
			e = argv[q];
			while( *e ){
				*s++ = *e++;
			}

			if ( ++q < argc ){
				*s++ = 0x20;
			}
		}

		*s++ = 0x0D;
		return s - buff;
	}

	/* repb[]に編集した文字列を格納 */
	/* 「=」の次の文字まで頭出し */
	while( *s != '=' ){
		*d++ = *s++;
	}
	*d++ = *s++;

	/* 前に文字列を追加 */
	if ( (mode == eADDSTR) && (argv[1][2]=='s') ){
		/* 追加文字列を出力 */
		for ( q = eSWP; q < argc; ){
			e = argv[q];
			while( *e ){
				*d++ = *e++;
			}

			if ( ++q < argc ){
				*d++ = 0x20;
			}
		}

		/* 終端までコピー */
		while( *s++ != 0x0D ){
			*d++ = *s++;
		}
		*s++ = 0x0D;
	}else{
		/* 「=」以降の文字列を編集 */
		while( *s ){
			s0 = s;
			e = argv[eREP];	/* 検索文字列		*/
			while( *s && *e && (*s == *e) ){
				s++;
				e++;
			}

			if ( *e ){
				/* 検索文字列と一致せず */
				*d++ = *s0++;	/* 検索開始時の先頭１文字だけコピー */
				s = s0;			/* 次の検索はその次の文字から */
				continue;
			}

			/* 検索文字列と一致 */
			switch( mode ){
			case eREPSTR:
				/* 置換文字列を出力 */
				for ( q = eSWP; q < argc; ){
					e = argv[q];
					while( *e ){
						*d++ = *e++;
					}
					if ( ++q < argc ){
						*d++ = 0x20;
					}
				}
				/* 次回検索位置は検索中に飛ばした文字位置と一致 */
				break;

			case eDELSTR:
				/* 次回検索位置は検索中に飛ばした文字位置と一致 */
				break;
			}
		}
	}

	/* 編集結果 repb を buff に書き戻す */
	memcpy( buff, repb, sizeof( repb ) );
	return	d - repb;
}

/*************************************************************
	ファイル出力しながらの編集
	mode == eINSECT		: セクション内の各行を出力（抽出）
	mode == eOUTSECT	: セクション外の各行を出力（除去）
	mode == eREPKEY		: キー文字列の置換
	mode == eADDKEY		: キーの追加(既にキーがあれば置換)
	mode == eDELKEY		: キーの削除
 *************************************************************/
void cutSect( int outf, int mode, int argc, char** argv ){
	int		fp;
	int		len;
	int		inSect;
	int		keyRep;
	int		q;
	char*	p;
	char*	t;
	char*	rep;

	rep = argv[eREP];
	fp = open( argv[eFIL], FAM_READ );
	if ( !fp ){
		exit( 216 );	/* MWOSエラーコード:ENOENT */
	}

	inSect = eBEFORE;
	keyRep = eBEFORE;
	for( ; ; ){
		/* １行読み出す */
		len = readln( fp, buff, sizeof(buff) );
		if ( len <= 0 ){
			/* ファイル終端まで来たら終了 */
			if ( (inSect == eINSECT) && ( (keyRep == eBEFORE)
			  && ( (mode == eADDKEY ) || (mode == eADDSTR ) ) ) ){
				/* キー追加を行う場合で、既存キーがなかった場合は、キーを追加 */
				write( outf, argv[eKEY], strlen( argv[eKEY] ) );
				write( outf, "=", 1 );
				write( outf, argv[eREP], strlen( argv[eREP] ) );
				write( outf, "\xD", 1 );
			}
			break;
		}

		if ( buff[0]== '[' ){
			if ( inSect == eBEFORE ){
				/* 目標セクションであるか判定する */
				t = argv[eSEC];
				p = buff + 1;
				while( *t && *p && (*t == *p) ){
					t++;
					p++;
				}
				if ( !*t ){
					inSect = eINSECT;
				}
			}else if ( inSect == eINSECT ){
				/* 目標セクションが終わり、次のセクションに入った */
				inSect = eAFTER;
				if ( (keyRep == eBEFORE)
				  && ( (mode == eADDKEY ) || (mode == eADDSTR ) ) ){
					/* キー追加を行う場合で、既存キーがなかった場合は、キーを追加 */
					write( outf, argv[eKEY], strlen( argv[eKEY] ) );
					write( outf, "=", 1 );
					write( outf, argv[eREP], strlen( argv[eREP] ) );
					write( outf, "\xD", 1 );
				}
			}
		}

		switch( mode ){
		case eINSECT:
			/* セクション内を出力 */
			if ( inSect == eINSECT ){
				writeln( outf, buff, len );
			}
			break;
		case eOUTSECT:
			/* セクション内は出力しない */
			if ( inSect != eINSECT ){
				writeln( outf, buff, len );
			}
			break;
		case eREPKEY:
		case eADDKEY:
		case eDELKEY:
		case eREPSTR:
		case eADDSTR:
		case eDELSTR:
			if ( inSect == eINSECT ){
				/* 指定キーであるかを確認する */
				t = argv[eKEY];
				p = buff;
				while( *t && *p && (*t == *p) ){
					t++;
					p++;
				}
				if ( !*t && (*p == '=') ){
					/* 指定キーを発見 */
					switch( mode ){
					case eDELKEY:
						continue;

					case eREPKEY:
					case eADDKEY:
						/* 「=」の次の文字から */
						p++;
						/* キーの置換 */
						for ( q = eREP; q < argc; ){
							rep = argv[q];
							while( *rep ){
								*p++ = *rep++;
							}
							if ( ++q < argc ){
								*p++ = 0x20;
							}
						}
						/* 最後に改行コードを付加 */
						*p++ = 0xD;
						len = p - buff;
						break;
					case eREPSTR:
					case eADDSTR:
					case eDELSTR:
						/* キー内文字列の置換 */
						len = keyStrEdt( mode, argc, argv );
						break;
					}

					/* キー追加の場合で、既存キーがあった場合は、置換実施し、追加は行わない */
					keyRep = eAFTER;
				}
			}
			writeln( outf, buff, len );
			break;
		}
	}
	close( fp );
}



/*************************************************************
 *	テンポラリファイルの内容を元のファイルに書き戻す
 *************************************************************/
void rewrite( int outf ){
	int		inpf;
	int		len;

	inpf = open( TEMPFNAME, FAM_READ  );
	for( ; ; ){
		len = readln( inpf, buff, sizeof(buff) );
		if ( len <= 0 ){
			break;
		}
		writeln( outf, buff, len );
	}
	close( inpf );
}


/*************************************************************
 *	ファイル連結
 *************************************************************/
void fileMerge( int argc, char** argv ){
	int		inpf;
	int		outf;
	int		len;
	int		q;
	BOOL	mode;
	
	mode = (argv[1][1] != 's');

	if ( mode ){
		outf = creat( TEMPFNAME, FAM_WRITE );
		if ( !outf ){
			exit( 0xFD );
		}
	}else{
		outf = 1;
	}
	for ( q = eFIL; q < argc; q++ ){
		inpf = open( argv[q], FAM_READ );
		for( ; ; ){
			len = readln( inpf, buff, sizeof(buff) );
			if ( len <= 0 ){
				break;
			}
			writeln( outf, buff, len );
		}
		close( inpf );
	}
	if ( mode ){
		close( outf );
		inpf = open( TEMPFNAME,  FAM_READ  );
		outf = creat( argv[eFIL], FAM_WRITE );

		for( ; ; ){
			len = readln( inpf, buff, sizeof(buff) );
			if ( len <= 0 ){
				break;
			}
			writeln( outf, buff, len );
		}
		close( inpf );
		close( outf );
	}
}

void help(void){
		printf(
		"edtINI ss <file> <sec>						get  Section\n"
		"edtINI ks <file> <sec> <key>				get  Key\n"
		"edtINI Ks <file> <sec> <key> <str>			grep Key\n"
		"edtIni sd <file> <sec>						delete secton > stdout\n"
		"edtIni sD <file> <sec>						delete secton and rewrite file\n"
		"edtIni kr <file> <sec> <key> <rep>			replace key as rep > stdout\n"
		"edtIni kR <file> <sec> <key> <rep>			replace key as rep and rewite file\n"
		"edtIni Ka <file> <sec> <key> <str> <rep> 	add rep after key > stdout\n"
		"edtIni KA <file> <sec> <key> <str> <rep> 	add rep after key and rewrite file\n"
		"edtIni Kr <file> <sec> <key> <str> <rep>	replace rep from str of string of key > stdout\n" 
		"edtIni KR <file> <sec> <key> <str> <rep>	replace rep from str of string of key and rewrite\n"
		);
}


/*************************************************************
	プロファイルのセクション/キー/キー内文字列の抽出
		edtIni ss <filename> <section>							セクション抽出
		edtIni ks <filename> <section> <key>					キー取得
		edtIni Ks <filename> <section> <key> <str>				キー内文字列取得(grep代用)

	ファイルのマージ(list代用)
		edtIni ls <filename1> <filename2> <filename3> <filename4>
		edtIni lS <filename1> <filename2> <filename3> <filename4>	結果は<filename1>に出力

	プロファイルのセクション/キー/キー内文字列の編集
					2文字目が小文字		書換後のファイル内容を標準出力に出力
					2文字目が大文字		filenameのファイル自体を書き換える
		edtIni sd <filename> <section>							セクション削除
		edtIni kr <filename> <section> <key> <rep>				キー置換
		edtIni Ka <filename> <section> <key> <str> <rep> 		キー内文字列追加
		edtIni Kr <filename> <section> <key> <str> <rep>		キー内文字列置換

		キー文字列取得の場合のみ、<section>に「/」によるサブセクション指定が可能。
		それ以外では、指定ファイル内にあるセクションしか取り扱えないことに注意。
 **************************************************************/
int main( int argc, char** argv){
	int		mode;
	int		outf;
	char*	pos;

	if ( argc < 2 ){
		help();
		return	-1;
	}
	/* コマンドラインオプションの解析 */
	mode = (argv[1][0]<<8) | argv[1][1];
	switch(  mode ){
	case ('k'<<8)|'s':		/* キー取得 */
		FgwProfile_getString( argv[eSEC], argv[eKEY], "@", buff, sizeof(buff), argv[eFIL] );
		puts( buff );
		return	0;

	case ('K'<<8)|'s':		/* キー文字列からの文字列検索 */
		FgwProfile_getString( argv[eSEC], argv[eKEY], "@", buff, sizeof(buff), argv[eFIL] );
		pos = strstr( buff, argv[eREP] );
		if ( pos ){
			puts( pos );
		}
		return	0;
	
	
	case ('l'<<8)|'s':		/* 複数ファイルの連結：標準出力 */
	case ('l'<<8)|'S':		/* 複数ファイルの連結＋ファイル編集 */
		fileMerge( argc, argv );
		return	0;

	case ('k'<<8)|'r':	mode = eREPKEY;				break;	/* キーの置換：標準出力 */
	case ('k'<<8)|'a':	mode = eADDKEY;				break;	/* キーの追加：標準出力 */
	case ('k'<<8)|'d':	mode = eDELKEY;				break;	/* キーの削除：標準出力 */
	case ('K'<<8)|'r':	mode = eREPSTR;				break;	/* キー文字列の置換：標準出力 */
	case ('K'<<8)|'a':	mode = eADDSTR;				break;	/* キー文字列の追加：標準出力 */
	case ('K'<<8)|'d':	mode = eDELSTR;				break;	/* キー文字列の削除：標準出力 */
	case ('s'<<8)|'s':	mode = eINSECT;				break;	/* セクションの抽出：標準出力 */
	case ('s'<<8)|'d':	mode = eOUTSECT;			break;	/* セクションの除去：標準出力 */
	case ('k'<<8)|'R':	mode = eREPKEY  | eFedt;	break;	/* キーの置換＋ファイル編集 */
	case ('k'<<8)|'A':	mode = eADDKEY  | eFedt;	break;	/* キーの追加＋ファイル編集 */
	case ('k'<<8)|'D':	mode = eDELKEY  | eFedt;	break;	/* キーの削除＋ファイル編集 */
	case ('K'<<8)|'R':	mode = eREPSTR  | eFedt;	break;	/* キー文字列の置換＋ファイル編集 */
	case ('K'<<8)|'A':	mode = eADDSTR  | eFedt;	break;	/* キー文字列の追加＋ファイル編集 */
	case ('K'<<8)|'D':	mode = eDELSTR  | eFedt;	break;	/* キー文字列の削除＋ファイル編集 */
	case ('s'<<8)|'D':	mode = eOUTSECT | eFedt;	break;	/* セクションの除去＋ファイル編集 */
	default:
		return	0xFF;
	}
	/* 一時出力ファイルを使用するか、標準出力に出力するか */
	if ( mode & eFedt ){
		outf = creat( TEMPFNAME, FAM_WRITE );
		if ( !outf ){
			return	0xFE;
		}
	}else{
		outf = 1;
	}

	/* ファイル編集 */
	cutSect( outf, mode & 0xFF, argc, argv );

	/* 一時出力ファイルを、元のファイルに書き戻す */
	if ( mode & eFedt ){
		close( outf );
		outf = open( argv[eFIL], FAM_WRITE );
		rewrite( outf );
		close( outf );
	}
	return	0;
}

