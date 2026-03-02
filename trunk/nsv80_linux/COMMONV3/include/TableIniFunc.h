
#ifndef _TABLEINIFUNC_H
#define _TABLEINIFUNC_H

/* 返り値 error_codeの内容 */

#ifndef SUCCESS
#define SUCCESS 	0
#endif

#ifndef ERROR
#define ERROR		(-1)
#endif

#define TBLLINESIZE	1024
#define TBLFILESIZE 4096

#ifdef __cplusplus
extern "C" {
#endif

error_code getLineOfTable(char * fname, char * strbuf, char * section, int32 goki);
	/* fname: ini file name e.g. "/fr1/HlkNetTbl.ini" */
	/* strbuf: pointer to buffer to store string read from fname */
	/* section: Section Name */
	/* goki: goki number */

error_code setLineOfTable(char * fname, char * strbuf, char * section, int32 goki);
	/* fname: ini file name e.g. "/fr1/HlkNetTbl.ini" */
	/* strbuf: pointer to string which will be written to fname */
	/* section: Section Name */
	/* goki: goki number */

#ifdef __cplusplus
}
#endif

#endif
