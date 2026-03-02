#include <stdio.h>
#define _OPT_PROTOS
//#include <unix/os9def.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "os9000_dummy.h"
#include "TableIniFunc.h"

#if 0
#define DEBUGWRITE
#endif

error_code getLineOfTable(char * fname, char * strbuf, char * section, int32 goki) {
	/* fname: ini file name e.g. "/fr1/HlkNetTbl.ini" */
	/* strbuf: pointer to buffer to store string read from fname */
	/* section: Section Name */
	/* goki: goki number */
	
	FILE * fileptr;
	char mybuffer[TBLLINESIZE];
#define CHKBUFSIZ 16
	/* NULL���Ƃ���"+1"�ǉ� */
	char checkbuffer[CHKBUFSIZ+1];
	int32 i;
#ifdef DEBUGWRITE
printf("getLineOfTable()\n");	
#endif

	/* �Ώۃe�[�u�����J�� */

	if (NULL == (fileptr = fopen(fname,"r"))) {
		return (ERROR);
	}
#ifdef DEBUGWRITE
printf("FileOpen [%s]\n",fname);
#endif

	/* �������� */

	for (;;) {
		/* �P�s�ǂݏo�� */
		if (NULL == fgets(mybuffer, TBLLINESIZE, fileptr)) {
#ifdef DEBUGWRITE
printf("Cannot find the Section!\n");
#endif
/* 00/08/06 add by naka (S) */
			fclose( fileptr );
/* 00/08/06 add by naka (E)	*/
			return (ERROR);
			/* �w�肳�ꂽ�Z�N�V������������Ȃ��Ƃ� */
		}
		if (mybuffer[0] == '[') {
			/* �Z�N�V�����J�n�L���̔��� */
#ifdef DEBUGWRITE
printf("Find [\n");
#endif
			/* �Z�N�V�������̃`�F�b�N */
			if (0== strncmp(mybuffer+1,section, strlen(section))) {
#ifdef DEBUGWRITE
printf("Find Section %s\n",section);
#endif
				/* Found Section Name */
				for (;;) {
					/* �Z�N�V�������ł̂P�s�Ǎ� */
					if (NULL == fgets(mybuffer, TBLLINESIZE, fileptr)) {
						return (ERROR);
						/* �Z�N�V�������ŁA�t�@�C�����I�[���� */
					}
					if (mybuffer[0] == '[') {
						break;
						/* ���̃Z�N�V�����J�n�L���𔭌����A������Ȃ����� */
					}
					/* �ŏ��̃g�[�N����checkbuffer�ɓ���� */
#ifdef DEBUGWRITE
printf("copying..");						
#endif
					for (i=0;i<CHKBUFSIZ;i++) {
						if ((char)NULL == mybuffer[i] || mybuffer[i] ==',') {
							break;
						}
						checkbuffer[i] = mybuffer[i] ;
#ifdef DEBUGWRITE
printf("%c",checkbuffer[i]);
#endif
					}
					checkbuffer[i] = (char)NULL;
#ifdef DEBUGWRITE
printf("\n1stToken: %s\n",checkbuffer);
#endif
					if (atoi(checkbuffer) == goki) {
/* �K�v�T�C�Y�̂ݐݒ� */
/*						strncpy(strbuf, mybuffer, TBLLINESIZE); */
						strcpy(strbuf, mybuffer);
/* 00/08/06 add by naka (S) */
						fclose( fileptr );
/* 00/08/06 add by naka (E)	*/
						return (SUCCESS);
						/* ���@�ԍ����������� */
					}
				}
#ifdef DEBUGWRITE
printf("Cannot find the goki Number in %s section\n",section);
#endif
/* 00/08/06 add by naka (S) */
				fclose( fileptr );
/* 00/08/06 add by naka (E)	*/
				return (ERROR);
				/* �w�肳�ꂽ�Z�N�V�����ɁA�w�肳�ꂽ���@�ԍ����݂���Ȃ� */
			} 
		}
	}
/* 00/08/06 add by naka (S) */
	fclose( fileptr );
/* 00/08/06 add by naka (E)	*/
}

error_code setLineOfTable(char * fname, char * strbuf, char * section, int32 goki) {
	/* fname: ini file name e.g. "/fr1/HlkNetTbl.ini" */
	/* strbuf: pointer to string which will be written to fname */
	/* section: section name */
	/* goki: goki number */
	FILE * fileptr;
	FILE * tmpptr;
	char * tmpbuf;
	char mybuffer[TBLLINESIZE];
#define CHKBUFSIZ 16
	/* NULL���Ƃ���"+1"�ǉ� */
	char checkbuffer[CHKBUFSIZ+1];
	int32 i;
	char tmpfilename[16];
	error_code ec = ERROR;
	size_t nLen;
	int    nret;

	strcpy( tmpfilename, "/r0/tblcpy.tmp" );

#ifdef DEBUGWRITE
printf("setLineOfTable()\n");	
#endif

	if (NULL == (fileptr = fopen(fname,"r"))) {
		return (ERROR);
	}
#ifdef DEBUGWRITE
printf("FileOpen [%s]\n",fname);
#endif

	if (NULL == (tmpptr = fopen(tmpfilename,"w"))) {
		return (ERROR);
	}
#ifdef DEBUGWRITE
printf("Tempfile Created\n");
#endif

	for (;;) {
		if (NULL == fgets(mybuffer, TBLLINESIZE, fileptr)) {
			break;
			/* �t�@�C���̏I�[�ɂ������� */
		}
		if (mybuffer[0] != '[') {
			fprintf(tmpptr,"%s",mybuffer);
			/* �Y���Z�N�V�����ȊO�̕����̃R�s�[ */
		} else {
#ifdef DEBUGWRITE
printf("Find [\n");
#endif

			/* Compare Section name */
			if (0 != strncmp(mybuffer+1,section, strlen(section))) {
				/* �Y���Z�N�V�����ł͂Ȃ��Z�N�V�����s */
				fprintf(tmpptr,"%s",mybuffer);
			} else {
#ifdef DEBUGWRITE
printf("Find Section %s\n",section);
#endif

				/* Found Section Name */
				fprintf(tmpptr,"%s",mybuffer);
				for (;;) {
					/* �P�s�Ǎ� */
					if (NULL == fgets(mybuffer, TBLLINESIZE, fileptr)) {
						break;
						/* �Z�N�V�����s�̎��ŏI�[���� */
					}
					if (mybuffer[0] == '[') {
						fprintf(tmpptr,"%s",mybuffer);
						break;
						/* �Z�N�V�����ɍ��@�ԍ������݂��Ȃ��B */
					}
					/* �ŏ��̃g�[�N����checkbuffer�ɓ���� */
#ifdef DEBUGWRITE
printf("copying..");						
#endif

					for (i=0;i<CHKBUFSIZ;i++) {
						if ((char)NULL == mybuffer[i] || mybuffer[i] ==',') {
							break;
						}
						checkbuffer[i] = mybuffer[i] ;
#ifdef DEBUGWRITE
printf("%c",checkbuffer[i]);
#endif
					}
					checkbuffer[i] = (char)NULL;
#ifdef DEBUGWRITE
printf("\n1stToken: %s\n",checkbuffer);
#endif

					if (atoi(checkbuffer) == goki) {
						/* [%s]�̌�̉��s�R�[�h�폜 2000.09.04 */
						fprintf(tmpptr,"%s",strbuf);
						ec = SUCCESS;
						break;
					} else {
						fprintf(tmpptr,"%s",mybuffer);
					}
				}
			}
		}
	}

	/* �t�@�C���N���[�Y */
	fclose(fileptr);
	fclose(tmpptr);

	if (ec == SUCCESS) {
		/* �t�@�C�����e���|�������珑���߂� */
#if 0
/***********************************************************'00.9.4 update inoue */
		system("copy -r -f -a /r0/tblcpy.tmp /fr0/etc/ntlprttbl.ini");
/*******************************************************************************
		system("copy -c=do -r -f -a /r0/tblcpy.tmp /fr0/etc/ntlprttbl.ini");
/******************************************************************************/
#else
		unlink( fname );
/* fprintf���g�p�����PortB�����o�����Ɉُ�I������ */
/* �e�L�X�g�ł͂Ȃ��o�C�i���[�������s���悤�ɕύX   */
/* 2000.11.20���݁A�����͕s��                       */
		/*if (NULL == (fileptr = fopen(fname,"w"))) {*/
		if (NULL == (fileptr = fopen(fname,"wb"))) {
			return (ERROR);
		}
		if (NULL == (tmpptr = fopen(tmpfilename,"r"))) {
			return (ERROR);
		}
		for (;NULL!=fgets(mybuffer, TBLLINESIZE, tmpptr);) {
			nLen = strlen( mybuffer );
			nret = fwrite( mybuffer, nLen, 1, fileptr );
/*			fprintf(fileptr,"%s",mybuffer); */
		}
		fclose(tmpptr);
		fclose(fileptr);
#endif
		unlink( tmpfilename );
	}
	return( ec );
}
