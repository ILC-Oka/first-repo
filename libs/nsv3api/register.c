/*
	レジスタアクセス
		<register.c>

	Copyright (c) 2019 OMRON Corporation
*/
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <sys/mman.h>
#include "register.h"

// 機能ブロックごとのレジスタアドレス・サイズを定義する。
// CPUREG_CM_PER のサイズは1KB(0x400)であるが、mmap() が4KB単位を
// 要求するので 0x1000 としてある。
static const CpuRegister cpuReg[] = {
	{ CPUREG_CM_PER,				0x44e00000, 0x1000 },
	{ CPUREG_CONTROL_MODULE,		0x44e10000, 0x2000 },
	{ CPUREG_CPSW,					0x4a100000, 0x1000 },
	{ CPUREG_LCDC,					0x4830e000, 0x1000 },
	{ CPUREG_MMCHS0,				0x48060000, 0x1000 },
	{ CPUREG_GPIO0,					0x44e07000, 0x1000 },
	{ CPUREG_GPIO1,					0x4804c000, 0x1000 },
	{ CPUREG_GPIO2,					0x481ac000, 0x1000 },
	{ CPUREG_GPIO3,					0x481ae000, 0x1000 },
	{ 0, 0, 0 }
};
static int fd;
static const char *devName = "/dev/mem";
static void *regBuf = 0;
static uint32_t regLength = 0;

// レジスタブロックのアクセス準備をする。
// 先頭アドレス(address)とブロック長(length)を与える。
// address はページサイズ(0x1000)境界となっていなければならない。
int openRegister( uint32_t address, uint32_t length )
{
	return 0;
}

// レジスタのアドレスと長さを与える代わりに、モジュールのIDを与えて
// レジスタをオープンする。
int openModuleRegister( ModuleId id )
{
	return 0;
}

int closeRegister( void )
{
	return 0;
}

int closeModuleRegister( void )
{
	return 0;
}

uint32_t readRegister( uint32_t offset )
{
	return 0;
}

void writeRegister( uint32_t offset, uint32_t data )
{
}

