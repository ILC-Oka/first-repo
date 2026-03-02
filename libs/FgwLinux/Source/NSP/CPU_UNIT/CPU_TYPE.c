#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

// エラーコード定義
enum {
	REG_ERROR_DEV_OPEN = 1,
	REG_ERROR_MMAP,
	REG_ERROR_MUNMAP,
	REG_ERROR_NO_MODULE
};

typedef enum {
	CPUREG_GPIO0,
	CPUREG_GPIO1,
	CPUREG_GPIO2,
	CPUREG_GPIO3,
} ModuleId;

typedef struct {
	ModuleId modId;
	uint32_t base;
	uint32_t size;

} CpuRegister;

// GPIOレジスタオフセットアドレス
#define OFFSET_OE				0x134		// 入出力設定
#define OFFSET_DATA_IN			0x138		// 端子の状態を読み出す。
#define OFFSET_DATA_OUT			0x13c		// 端子にデータを設定する。
#define OFFSET_CLEARDATA		0x190		// 指定したビットをクリアする。
#define OFFSET_SETDATA			0x194		// 指定したビットをセットする。

// レジスタのアドレスと長さを// 機能ブロックごとのレジスタアドレス・サイズを定義する。
// CPUREG_CM_PER のサイズは1KB(0x400)であるが、mmap() が4KB単位を
// 要求するので 0x1000 としてある。
static const CpuRegister cpuReg[] = {
	{ CPUREG_GPIO0,					0x44e07000, 0x1000 },
	{ CPUREG_GPIO1,					0x4804c000, 0x1000 }
};

static int fd;
static const char *devName = "/dev/mem";
static void *regBuf = 0;
static uint32_t regLength = 0;

// レジスタブロックのアクセス準備をする。
// 先頭アドレス(address)とブロック長(length)を与える。
// address はページサイズ(0x1000)境界となっていなければならない。
static int openRegister( uint32_t address, uint32_t length )
{
	fd = open(devName, O_RDWR);
	if ( fd == -1 ) return REG_ERROR_DEV_OPEN;
	regBuf = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, address);
	if ( regBuf == (void *)-1 ) return REG_ERROR_MMAP;
	regLength = length;
	return 0;
}

static int openModuleRegister( ModuleId id )
{
	const CpuRegister *selReg = cpuReg;
	while( selReg->modId != id ) {
		if ( selReg->modId == 0 ) return REG_ERROR_NO_MODULE;
		++selReg;
	}
	int stat = openRegister(selReg->base, selReg->size);
	if ( stat != 0 ) return stat;
	return 0;
}

static int closeRegister( void )
{
	if ( munmap(regBuf, regLength) ) {
		return REG_ERROR_MUNMAP;
	}
	regBuf = 0;
	return close(fd);
}

static int closeModuleRegister( void )
{
	return closeRegister();
}

static uint32_t readRegister( uint32_t offset )
{
	if ( regBuf ) {
		const uint32_t *ptr = (const uint32_t *)(regBuf + offset);
		return *ptr;
	}
	return 0;
}

static void writeRegister( uint32_t offset, uint32_t data )
{
	if ( regBuf ) {
		uint32_t *ptr = (uint32_t *)(regBuf + offset);
		*ptr = data;
	}
}

// 機種情報
// GPMC_AD[15:8] が接続されている。GPIOとの対応は、上位ビットから順に
// GPIO1[15:12}, GPIO0[27:26], GPIO0[23:22] となっている。
//    => [7:4]      => [3:2]      => [1:0]  に配置する。
extern unsigned char readModel( void );

#define GPIO0_BITS      ((3 << 26) | (3 << 22))
#define GPIO1_BITS      (0xf << 12)
unsigned char readModel( void )
{
	uint32_t oe;
	uint32_t d1;
	uint32_t d0;
	uint8_t info;

	openModuleRegister( CPUREG_GPIO1 );
	oe = readRegister( OFFSET_OE );
	writeRegister(OFFSET_OE, oe | GPIO1_BITS);
	d1 = readRegister( OFFSET_DATA_IN );
	closeModuleRegister();

	openModuleRegister( CPUREG_GPIO0 );
	oe = readRegister( OFFSET_OE );
	writeRegister(OFFSET_OE, oe | GPIO0_BITS);
	d0 = readRegister( OFFSET_DATA_IN );
	closeModuleRegister();

	info  = (d1 >> (12 - 4)) & 0xF0;
	info |= (d0 >> (26 - 2)) & 0x0C;
	info |= (d0 >> (22 - 0)) & 0x03;
	return info;
}

