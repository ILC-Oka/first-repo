#define MARGEFILEID	0x19991201
#define PARTITIONFILEID 0x19991202

#define MARGEFILE_MAJORVERSION 1
#define MARGEFILE_MINORVERSION 0

#define PARTITIONFILE_MAJORVERSION 1
#define PARTITIONFILE_MINORVERSION 0

#define NO_COMPRESS	0
#define RUNLENGTH	1

#pragma pack(1)

typedef struct _FILE_INFO{
	DWORD dwFileAttributes;
	FILETIME ftCreationTime;
	FILETIME ftLastAccessTime;
	FILETIME ftLastWriteTime;
	DWORD nFileSizeHight;
	DWORD nFileSizeLow;
	DWORD dwReserved0;
	DWORD dwReserved1;
	WORD cFileName[_MAX_PATH+1];
	WORD cAlternateFileName[14 ];
}FILE_INFO;

typedef struct _COMPFILEDATA{
	FILE_INFO ffData;
	long lOffset;
	long lSize;
	struct _COMPFILEDATA *cfNext;
}COMPFILEDATA;

typedef struct _MARGE_FILE_HEADER{
	DWORD wFileID;
	WORD wMajorVersion;
	WORD wMinorVersion;
	WORD wCompType;
	LONG lTotalFile;
}MARGE_FILE_HEADER;

typedef struct _PARTITION_FILE_HEADER{
	DWORD wFileID;
	WORD wMajorVersion;
	WORD wMinorVersion;
	FILETIME ft;
	WORD wTotal;
	WORD wNo;
}PARTITION_FILE_HEADER;

#pragma pack()
