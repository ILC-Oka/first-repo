/*
	レジスタアクセス関数
		<register.h>

	Copyright (c) 2019 OMRON Corporation
*/
#pragma once
#include <stdint.h>

// エラーコード定義
enum {
	REG_ERROR_DEV_OPEN = 1,
	REG_ERROR_MMAP,
	REG_ERROR_MUNMAP,
	REG_ERROR_NO_MODULE
};

typedef enum {
	CPUREG_CONTROL_MODULE = 1,
	CPUREG_CPSW,
	CPUREG_LCDC,
	CPUREG_MMCHS0,
	CPUREG_CM_PER,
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

int openRegister( uint32_t address, uint32_t length );
int openModuleRegister( ModuleId id );
int closeRegister( void );
int closeModuleRegister( void );
uint32_t readRegister( uint32_t offset );
void writeRegister( uint32_t offset, uint32_t data );

