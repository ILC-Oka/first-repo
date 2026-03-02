#include "CprocCommonInclude.h"

#include "CNSError.h"
#include "MutexLock.h"

#include <byteswap.h>

typedef struct {
	unsigned long key;
	int parm;
} decodeNoTable;

static decodeNoTable *decTable = 0;
static int tableDataNum = 0;

static unsigned long search(int target)
{
    int left, right, middle;

    left = 0;
    right = tableDataNum - 1;
    while (left < right) {
        middle = (left + right) / 2;
        if ((decTable + middle)->key < target) left = middle + 1;
        else right = middle;
    }
    if ((decTable + left)->key == target) return decTable[left].parm;
    return -1;
}

#ifndef STR
#define STR(a) _STR(a)
#define _STR(a) #a
#endif

bool readDecodeTable()
{
	const char* DECODE_TABLE_PATH = "/fr0/run/DECTABLE.TBL";

	struct stat status;
	if (stat(DECODE_TABLE_PATH, &status) == -1){
		Thread_Unsuspendable lock;
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x26,0x00,0x00,0x00,0x00,0x00};
		err.set(0, res, 0);
		return -1;
	}

	///@todo どこで開放する？
	decTable = (decodeNoTable *)malloc(status.st_size);
	tableDataNum = status.st_size / sizeof(decodeNoTable);
	if (0 == decTable) return -1;  ///メモリ取得エラー

	FILE *fp = fopen(DECODE_TABLE_PATH, "rb");
	if (NULL != fp){
		fread(decTable, status.st_size, 1, fp);
		fclose(fp);
	} else {
		Thread_Unsuspendable lock;
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x26,0x00,0x00,0x00,0x00,0x00};
		err.set(0, res, 0);
	}
	return 0;
}

/**
	@biref コマンド番号の取得
	@param model [in] 機種番号
	@param protocol [in] プロトコル
	@param channel [in] チャネル番号
	@param exclusive [in] 排他制御有無
	@param type [in] データタイプ(チャネルorqビット)
	@param kind [in] コマンド種別
	@return コマンド番号(詳細は後述)
*/
//[2008/02/01][NSV800][CJ2/EIP対応][植田]
int getCommandFormat(int model, int protocol, int channel, int exclusive, int type, int kind )
{
	if (0 == decTable){
		Thread_Unsuspendable lock;
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x26,0x00,0x00,0x00,0x00,0x00};
		err.set(0, res, 0);
	}
	//printf("%d %d %d %d %d %d\n", model, protocol, channel, exclusive, type, kind );
	if( protocol < 0 ){
		protocol = 0;
	}
	unsigned long key = (unsigned long)((model << 24)| (protocol << 16) | (channel << 8)| (exclusive << 4)| (type << 2) | kind);
	return search(key);
}
