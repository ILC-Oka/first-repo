
#ifndef _CLIB_INCLUDED

#define _CLIB_INCLUDED 1

#ifdef __cplusplus
extern "C" {
#endif				//	__cplusplus

#define _tolower(_c)	( (_c)-'A'+'a' )
#define _toupper(_c)	( (_c)-'a'+'A' )

#define MAX_SPRINTF_LEN 1024

#define SH_DENYRW 0x10
#define SH_DENYWR 0x20
#define SH_DENYRD 0x30
#define SH_DENYNO 0x40

#define SEEK_SET FILE_BEGIN
#define SEEK_CUR FILE_CURRENT
#define SEEK_END FILE_END

#define EOF     (-1)

typedef struct _FILE {
	HANDLE hFile;		//	handle of this file
	BOOL nType;			//	0:binary 1:text ...now 0 only 
	BYTE* fbuff;
	long fsize;
	size_t fseekp;
}FILE;

//	ANSI functions...
void *calloc(size_t num, size_t size2);
int access( char *path, int mode );
FILE *fopen( char *fname, char *mode );
int fclose(FILE *fp);
FILE *_fsopen( char *fname, char *mode, int shflag );
size_t fread( void *buffer, size_t size, size_t count, FILE *fp );
size_t fwrite( const void*buffer, size_t size, size_t count, FILE *fp );
int sprintf(char *buf, char *format, ...);
int stricmp(char *buf1, char *buf2);
int strcmpi(char *buf1, char *buf2);
int strnicmp(char *buf1, char *buf2, size_t count);
double atof(char *buf);
size_t strspn(char *str1, char *str2);
char *fgets(char *buf, int n, FILE *fp);
int fputs(char *buf, FILE *fp);
int unlink( char *fname );
int sscanf(char *buffer, char *format, ...);
int isxdigit(int c);
int isalnum(int c);
int isdigit(int c);
int islower(int c);
int isupper(int c);
int isalpha(int c);
char *strrchr(char *string, int c);
char *itoa(int value, char *string, int radix);
char *strrev(char *string);

char *__strupr(char *string);
int __tolower(int c);
int toupper(int c);

int fseek( FILE *fp, long offset, DWORD origin );
int chsize( FILE *fp, long size );
void rewind( FILE *fp );
long ftell( FILE *fp );

//	utilty functions...
char conv_radix(unsigned long v);
char *pass_space(char *buf);
char *pass_number(char *buf);
char *pass_xnumber(char *buf);
char *pass_fnumber(char *buf);
unsigned long atoul(char *buf);
unsigned long atox(char *buf);


int waccess( WCHAR *path, int mode );
FILE *wfopen( WCHAR *fname, WCHAR *mode );
int wfclose(FILE *fp);

#ifdef __cplusplus
};
#endif				//	__cplusplus

#endif	//	_CLIB_INCLUDED
