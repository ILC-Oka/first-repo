/*
	TS_20: 機種判定
*/
#include <stdio.h>
#include <unistd.h>
#include "nsv3api.h"

/*--------------------------------------------------*/
/* MACROS & DEFINE*/
/*--------------------------------------------------*/
#ifdef	NB_V1
//*   モデル名をmtd1より取得するための定義         */
//*   develop\libs\FgwLinux\Source\NSP\CPU_UNIT\CPU_UNIT.c に同じdefine定義あり  */
#define MTD_DEVICENAME		"/dev/mtd1"
#define MODEL_NAME_OFFSET	0x135
#define MODEL_NAME_LENGTH	25
#endif
/*
	モデル名を表示する。
	[2:0]		LCDサイズ: 000-15inch, 001-12, 010-10, 011-8
						   1xx-reserved
	[4:3]		解像度	 : 00-XGA, 01-SVGA, 10-VGA, 11-QVGA
	5			Etherの有無: 0-無し, 1-有り
	[7:6]		00-default, 00以外-reserved

	reserved の設定になっている場合、NGレスポンスを返す。
*/
int main( void )
{
#ifdef	NB_V1
// [#130 No.8 モデル情報取得処理がNSハード用の処理になっているためNBハードに合わせた処理に作り直す]
	FILE*	f;
	const char *mtd_device = MTD_DEVICENAME;
	off_t offset = MODEL_NAME_OFFSET;			// 読み出す開始オフセット（0始まり）lengthを含んで読出し
	size_t length = MODEL_NAME_LENGTH;			// 読み出す文字数
	char buffer[MODEL_NAME_LENGTH + 1] = {0};	// 文字列のため1バイト多く（ヌル終端用）
	char clen = 0;

	f = fopen(mtd_device, "r");
	if (f == NULL)
	{
	    printf("NG20 open error /dev/mtd1\n");
		return 1;
	 }
	 // NB Model name length & name
	 if (fseek(f, offset, SEEK_SET) < 0)
	{
		printf("NG20 lseek error2\n");
		fclose(f);
		return 1;
	}
	if( fgets(buffer,length,f) == NULL )
	{
		perror("read error:Model name length & name\n");
		fclose(f);
		return 1;
	}
	clen = buffer[0];							// Get Model name length
	fclose(f);
	buffer[clen+1] = 0;
	printf("OK/20_%s\n",&buffer[1]);
	return 0;
#else

	const uint8_t lcdSize[4] = {15, 12, 10, 8};
	const char lcdReso[4] = {'X', 'S', 'V', 'Q'};
	uint8_t model = readModel();
	uint8_t size = model & 0x07;		// bit [2:0]
	uint8_t reso = (model >> 3) & 0x03;	// bit [4:3]
	char ether = (model & 0x20) == 0 ? '0' : '1';
	uint8_t ext  = model & 0xc0;		// bit [7:6]
	if ( size >= 4 || ext != 0 ) {
		// reserved
		printf("NG/20\n");
		return 1;
	}
	printf("OK/20_NS%d-T%c0%c-V3\n", lcdSize[size], lcdReso[reso], ether);
	return 0;
#endif
}
