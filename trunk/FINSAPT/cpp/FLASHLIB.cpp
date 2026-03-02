/*--------------------------------------------------------------------------,
|																			|
|			   Copyright 1998 by Microware Systems Corporation				|
|							 All Rights Reserved							|
|						   Reproduced Under License							|
|																			|
|  This software is confidential property of Microware Systems Corporation, |
|  and is provided under license for internal development purposes only.	|
|  Reproduction, publication, distribution, or creation of derivative works |
|  in any form to any party other than the licensee is strictly prohibited, |
|  unless expressly authorized in writing by Microware Systems Corporation. |
|																			|
|---------------------------------------------------------------------------|
| *																			|
| * program flash memory													|
| *																			|
|																			|
| **** supports MBM29LV160T and its compatibles					 ***		|
| **** assumed 16-bit mode, 32-bit bus width (2-chip/32-bit bus) ***		|
|																			|
|---------------------------------------------------------------------------|
|																			|
| Edition History:															|
| #	 Date	  Comments													By	|
| -- -------- --------------------------------------------------------- --- |
| 01 98/03/25 created													tsu |
| 02 98/05/21 reformat of history.										GbG |
| 03 98/07/07 Changed to support MBM29LV160T based on MWKK code.		GbG |
| 04 98/07/11 Added block erase.										GbG |
| 05 98/07/20 For now we will allways erase entire part,					|
|			  no block erase.											GbG |
|				---- OS-9000 SH7709 Sub-component v1.0 Released ----		|
|				$$			 <RELEASE_INFO>								$$	|
|--------------------------------------------------------------------------*/
#include <stdio.h>
#include "utl_win.h"
#include "os9000_dummy.h"
#include "maui_dummy.h"
#include	"portwr_common.h"
#include	"pflash.h"

/*
 * Local prototypes
*/

void wait (int val);
u_int32 get_blksz(u_int16 *blk);
void unlock(volatile u_int16 *p);
void prog_mode(volatile u_int16 *p);
error_code data_poll(volatile u_int16 *blk, u_int16 data);
int toggle_check (u_int16 a, u_int16 b);
error_code chk_er(volatile u_int16 *blk);
void cont_begin(volatile u_int16 *p);
void cont_end(volatile u_int16 *p);
void erase_all_mode(volatile u_int16 *p);

/*
#ifdef DEBUG
#define DBG(a)	(a)
#else
#define DBG(a)
#endif
*/
#define	ADDR1		0x555
#define	ADDR2		0x2aa
#define	RESET		0xf0
#define	ERASE_BLK	0x30
#define	ERASE_ALL	0x10
#define	PROG		0xa0
#define MANUFACTURE_MODE	0x90

#define	DQ3_MASK	0x0404
#define	DQ5_MASK	0x2020
#define	DQ6_MASK	0x4040
#define	DQ7_MASK	0x8080


#define	B8K			8192
#define	B16K		16384
#define	B32K		32768
#define	B64K		65536
#define	B128K		131072
#define	B224K		224*1024
#define	B256K		256*1024


#define	rep32(c)	((c) << 8 | (c))
#define	chk32(x)

#define	put1(p, d)	((p)[ADDR1] = ((d) << 8) | (d))
#define	put2(p, d)	((p)[ADDR2] = ((d) << 8) | (d))

#define	block_num(p)	(((u_int32)(p) & 0x001ff000) >> 12)

#define	chk_er_timeout(p)	((*(p) & DQ3_MASK) == DQ3_MASK)

#define read_stat(p)		(0)

extern path_id	io_path_id;		/* u_int32 */
error_code io_read( void *addr, u_int32 *data, u_int32 stsz );
error_code io_write( void *addr, u_int32 data, u_int32 stsz );

/*
 * Wait()
 *
 * val = number of ticks to wait.
 * The delay here is very small.
 * One tick should do fine.
*/

#if defined(DBGMSG)
#include	<rom.h>
#include <romerrno.h>
#include <p2lib.h>
extern Rominfo v_rinf;
#endif

#if defined(FLASHLIB)
extern	int		wait_count;
#endif

void wait (int val)
{
#if defined(NOP_LOOP)
	u_int32 i ;

	for(i=0;i<val*100;i++)
/*	for(i=0;i<val*500;i++)*/
	{
		_asm("wait_nop: nop
						nop
						nop
						nop
						nop
						nop
						nop
						nop
						nop
						nop");
	}
#else /* NOP_LOOP */
	u_int32 ticks, sig;

/* 2000.5.27 deleted by TDG T.Naito */
/*	ticks = 0x80000000 | (val * 256 / 1000) ;*/
	ticks = 1 ;

#if defined(FLASHLIB)
wait_count++;
/*	v_rinf->cons->rom_puts( "wait = 0x", v_rinf );
	out4hex( ticks, v_rinf );
	v_rinf->cons->rom_puts( "\n", v_rinf );*/
#endif

	_os_sleep (&ticks, &sig);
#endif /* NOP_LOOP */

/*
	u_int32 ticks, sig;
	ticks = val ;
	_os_sleep (&ticks, &sig);
*/
}

/*
 * init_dev()
 *
 * Force FLASH device to known state.
 * Reset will force device to read mode.
*/

error_code init_dev(flash_param *fpar)
{
	u_int32 a;
	error_code	ec;
	/*
	 * Make sure reset takes.
	*/

/*	*(volatile u_int32 *)fpar->start_pa = rep32(RESET);	*/
	ec = io_write( (void *)fpar->start_pa , rep32(RESET) , 4 );
	wait(1);
	if( ec != SUCCESS ){
		return( ec );
	}
/*	*(volatile u_int32 *)fpar->start_pa = rep32(RESET);	*/
	ec = io_write( (void *)fpar->start_pa , rep32(RESET) , 4 );
	wait(1);
	if( ec != SUCCESS ){
		return( ec );
	}
/*	a = *(volatile u_int32 *)fpar->start_pa;	*/
	ec = io_read( (void *)fpar->start_pa , &a , 4 );
	wait(1);
	if( ec != SUCCESS ){
		return( ec );
	}
	return SUCCESS;
}

/*
 * get_blksz()
 *
 * return FLASH block size
*/

u_int32 get_blksz(u_int16 *blk)
{
	u_int32	bnum;

	bnum = block_num(blk);
	if ((bnum & 0x1fe) == 0x000)
	{
		return B16K;
	}

	bnum &= 0x1ff;
	if (bnum < 0x008)
	{
		return B8K;
	}

	return (bnum >= 0x040) ? B64K : B32K;
}

/*
 * unlock()
 *
 * Unlock FLASH device
*/

void unlock(volatile u_int16 *p)
{
	error_code	ec;

	/* p = (u_int16*)((u_int32)p & 0xffff0000); */

	/* チップごとのアドレスしか残さない（下位bitを削る）*/
	p = (u_int16*)((u_int32)p & ~0x001FFFFF);

/*	irq_disable(); */				/* 2000.12.14 IRQ-DISABLE */
/*	put1(p, 0xaa);	*/
	ec = io_write( (void *)(p+ADDR1) , 0xaaaa , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put2(p, 0x55);	*/
	ec = io_write( (void *)(p+ADDR2) , 0x5555 , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put1(p, 0x80);	*/
	ec = io_write( (void *)(p+ADDR1) , 0x8080 , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put1(p, 0xaa);	*/
	ec = io_write( (void *)(p+ADDR1) , 0xaaaa , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put2(p, 0x55);	*/
	ec = io_write( (void *)(p+ADDR2) , 0x5555 , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	irq_enable(); */				/* 2000.12.14 IRQ-ENABLE  */
}

/*
 * manufacture_mode()
 *
 * Set manufacture mode to allow reading device ID
 * information of FLASH part in use.
 *
*/

void manufacture_mode(volatile u_int16 *p)
{
	error_code	ec;

	/*p = (u_int16*)((u_int32)p & 0xffff0000);*/
	
	p = (u_int16*)((u_int32)p & ~0x001FFFFF);

	/*irq_disable();*/				/* 2000.12.14 IRQ-DISABLE */
/*	put1(p, 0xaa);	*/
	ec = io_write( (void *)(p+ADDR1) , 0xaaaa , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put2(p, 0x55);	*/
	ec = io_write( (void *)(p+ADDR2) , 0x5555 , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put1(p, MANUFACTURE_MODE);	*/
	ec = io_write( (void *)(p+ADDR1) , 0x9090 , 2 );
	if( ec != SUCCESS ){
		return;
	}

	/*irq_enable();*/				/* 2000.12.14 IRQ-ENABLE  */
}

/*
 * prog_mode()
 *
 * Enter programming mode.
 *
*/

void prog_mode(volatile u_int16 *p)
{
	error_code	ec;

	/* p = (u_int16*)((u_int32)p & 0xffff0000); */
	p = (u_int16*)((u_int32)p & ~0x003FFFFF);

	/* irq_disable();*/				/* 2000.12.14 IRQ-DISABLE */
/*	put1(p, 0xaa);	*/
	ec = io_write( (void *)(p+ADDR1) , 0xaaaa , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put2(p, 0x55);	*/
	ec = io_write( (void *)(p+ADDR2) , 0x5555 , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put1(p, PROG);	*/
	ec = io_write( (void *)(p+ADDR1) , 0xa0a0 , 2 );
	if( ec != SUCCESS ){
		return;
	}
	/*irq_enable();*/				/* 2000.12.14 IRQ-ENABLE  */
}


void erase_all_mode(volatile u_int16 *p)
{
	error_code	ec;

	/*p = (u_int16*)((u_int32)p & 0xffff0000); */
	p = (u_int16*)((u_int32)p & ~0x003FFFFF);

	/*irq_disable();*/				/* 2000.12.14 IRQ-DISABLE */
/*	put1(p, 0xaa);		*/
	ec = io_write( (void *)(p+ADDR1) , 0xaaaa , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put2(p, 0x55);		*/
	ec = io_write( (void *)(p+ADDR2) , 0x5555 , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put1(p, ERASE_ALL);	*/
	ec = io_write( (void *)(p+ADDR1) , 0x1010 , 2 );
	if( ec != SUCCESS ){
		return;
	}
	/*irq_enable();*/				/* 2000.12.14 IRQ-ENABLE  */
}

/*
 * data_poll()
 *
 * data polling.
 * Check for Flash ready to accept next programming sequence.
*/

error_code data_poll(volatile u_int16 *blk, u_int16 data)
{
	volatile u_int16		d,check;
	u_int32					dd;
	error_code				ec;

	check = data & DQ7_MASK;
	do
	{
/*		d = *blk;	*/
		ec = io_read( (void *)blk , &dd , 2 );
		if( ec != SUCCESS ){
			return( ec );
		}
		d = dd;
		if ((d & DQ7_MASK) == check)
		{
			if (d == data)
				return SUCCESS;

		}

		wait(1);
	} while ((d & DQ5_MASK) != DQ5_MASK);
	wait(1);

/*	d = *blk;	*/
	ec = io_read( (void *)blk , &dd , 2 );
	if( ec != SUCCESS ){
		return( ec );
	}
	d = dd;

	if ((d & DQ7_MASK) == check)
		return SUCCESS;

	return EOS_WRITE;
}

int toggle_check (u_int16 a, u_int16 b)
{

	a = a & DQ6_MASK;
	b = b & DQ6_MASK;

	if (a == b)
		return -1;
	return SUCCESS;
}

/* check erase status */
/* check toggle bit */
error_code chk_er(volatile u_int16 *blk)
{
	volatile u_int16		d0, d1;
	u_int32					dd;
	error_code				ec;

/*	d0 = *blk;	*/
	ec = io_read( (void *)blk , &dd , 2 );
	if( ec != SUCCESS ){
		return( ec );
	}
	d0 = dd;

	do {
		wait(1);
/*		d1 = *blk;	*/
		ec = io_read( (void *)blk , &dd , 2 );
		if( ec != SUCCESS ){
			return( ec );
		}
		d1 = dd;
		if (toggle_check (d0, d1) != SUCCESS)
			return SUCCESS;
		d0 = d1;
	} while ( (d1 & DQ5_MASK) == 0);

/*	d1 = *blk;	*/
	ec = io_read( (void *)blk , &dd , 2 );
	if( ec != SUCCESS ){
		return( ec );
	}
	d1 = dd;

	if (toggle_check (d0, d1) != SUCCESS)
		return SUCCESS;
	return EOS_WRITE;
}

/* erase all unlocked blocks */
error_code	flash_erase_all(flash_param *fpar)
{
	volatile u_int16	*addr;
	error_code	err;

/*	DBG (printf ("Start erase all\n"));*/

	addr = (u_int16 *)fpar->start_pa;
	if ((err = init_dev(fpar)) != SUCCESS)
	{
		return err;
	}

	unlock(addr);

	/*irq_disable();*/				/* 2000.12.14 IRQ-DISABLE */
/*	put1(addr, ERASE_ALL);	*/
	err = io_write( (void *)(addr+ADDR1) , 0x1010 , 2 );
	if( err != SUCCESS ){
		return;
	}
	/*irq_enable();*/				/* 2000.12.14 IRQ-ENABLE  */

	err = chk_er(addr);

	return err ;

}

error_code	flash_erase_blk(flash_param *fpar)
{
	/*
		 * For now we will allways erase entire part
	*/

	error_code	err;
/*	volatile u_char	*blk; */
	volatile u_int16	*blk;

/*	DBG (printf ("Start erase block %x to %x\n",fpar->start_pa,fpar->end_pa));*/
/*	flash_devid(fpar); */

/*	err = flash_devid(fpar);
	if (err != SUCCESS)
	{
		return err;
	}
*/
	fpar->ptr = NULL;
	if ((err = init_dev(fpar)) != SUCCESS)
	{
		return err;
	}

	blk = (u_int16 *)fpar->start_pa;

/*	while (blk < (u_int16 *)fpar->end_pa)
	{*/
		unlock((volatile u_int16 *)blk);
/*		*blk = (u_int16)(rep32(ERASE_BLK));	*/
		err = io_write( (void *)blk , rep32(ERASE_BLK) , 2 );
		if( err != SUCCESS ){
			return( err );
		}

/*#if !defined(NO_STATUS)
			putchar('^');
			fflush(stdout);
#endif*/
		if ((err = chk_er((volatile u_int16 *)blk)) != SUCCESS)
		{
			fpar->ptr = (u_char *)blk;
			fpar->stat = read_stat((volatile u_int16 *)blk);
/*#if !defined(NO_STATUS)
			putchar('!');
			fflush(stdout);
#endif*/
			return err;
		}
/*		blk += (get_blksz((u_int16 *)blk) / 2);
	}*/

	if ((err = init_dev(fpar)) != SUCCESS)
	{
		return err;
	}

	return SUCCESS;
}

/* get device ID */
error_code	flash_devid(flash_param *fpar)
{
	volatile u_int16 *p;
	u_int32	ids;
	error_code	ec;

	fpar->dev_name = "MBM29LV160BE";

	/* p = (u_int16*)((u_int32)fpar->start_pa & 0xffff0000);*/
/*	DBG (printf ("start_pa=%08x\n", p));*/

	p = (u_int16*)((u_int32)fpar->start_pa & ~0x001FFFFF);

/*	do { */

		init_dev(fpar);

		manufacture_mode(p);

/*		ids = *p;	*/
		ec = io_read( (void *)p , &ids , 2 );
		if( ec != SUCCESS ){
			return( ec );
		}

/*	} while (!chk32(ids)); */

	fpar->maker_id = ids & 0xff;

/*	DBG (printf ("maker_id = %02x\n", ids & 0xff));*/

/*	ids = p[1];	*//* Flash A0 <- SH3-A2 */
	ec = io_read( (void *)(p+1) , &ids , 2 );
	if( ec != SUCCESS ){
		return( ec );
	}

/*
	if (!chk32(ids))
	{
		init_dev(fpar);
		return EOS_HARDWARE;
	}
*/
	fpar->dev_id = ids & 0xffff;

	printf ("dev_id = %04x\n", ids & 0xffff);
#if 0
#if 0	/* for NS12 */
	if (fpar->maker_id != 0x04 || fpar->dev_id !=0x2245)
  /* for NS7 */
	/* TA */ 
	/* if (fpar->maker_id != 0x04 || fpar->dev_id !=0x22DA) */
	/* BA */
	if (fpar->maker_id != 0x04 || fpar->dev_id !=0x225B) 
#else
	/* for NS-V1 */
	if (fpar->maker_id != 0x04 || fpar->dev_id !=0x2249) 
#endif
	{
		init_dev(fpar);
		return EOS_BTYP;
	}
#endif
	init_dev (fpar);

	return SUCCESS;
}

/* start continuous mode */
void cont_begin(volatile u_int16 *p)
{
	error_code	ec;

	/*irq_disable();*/				/* 2000.12.14 IRQ-DISABLE */
/*	put1(p, 0xaa);	*/
	ec = io_write( (void *)(p+ADDR1) , 0xaaaa , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put2(p, 0x55);	*/
	ec = io_write( (void *)(p+ADDR2) , 0x5555 , 2 );
	if( ec != SUCCESS ){
		return;
	}
/*	put1(p, 0x20);	*/
	ec = io_write( (void *)(p+ADDR1) , 0x2020 , 2 );
	if( ec != SUCCESS ){
		return;
	}
	/*irq_enable();*/				/* 2000.12.14 IRQ-ENABLE  */
}

/* end continuous mode */
void cont_end(volatile u_int16 *p)
{
	error_code	ec;

	/*irq_disable();*/				/* 2000.12.14 IRQ-DISABLE */
/*	*p = rep32(0x90);	*/
	ec = io_write( (void *)p , rep32(0x90) , 4 );
	if( ec != SUCCESS ){
		return;
	}
/*	*p = rep32(0xf0);	*/
	ec = io_write( (void *)p , rep32(0xf0) , 4 );
	if( ec != SUCCESS ){
		return;
	}
	/*irq_enable();*/				/* 2000.12.14 IRQ-ENABLE  */
}

error_code flash_program(flash_param *fpar)
{
	error_code		err;
	volatile u_int16	*dst;
	u_int16			*src, d;
	u_int32			dd;

	src = (u_int16 *)fpar->src;
	dst = (u_int16 *)fpar->start_pa;

	if ((err = init_dev(fpar)) != SUCCESS)
	{
		return err;
	}
	if (((u_int32)dst & 0x3) != 0 || ((u_int32)src & 0x3) != 0)
	{
		return EOS_BPADDR;
	}


   /*
	* Use flash_devid to force wait for input state
	* If device ID works we can program without error.
   */

/*	flash_devid(fpar);*/


	/*
	 * Program device
	*/

	if (fpar->size <= 4) { /*連続書き込みの意味がないとき*/
		prog_mode ((u_int16 *)dst);
/*		*dst = d = *src;	*/
/*		err = io_read( (void *)src , &dd , 2 );
		if( err != SUCCESS ){
			return( err );
		}
		d = dd;
*/
		d = *src;
		err = io_write( (void *)dst , d , 2 );
		if( err != SUCCESS ){
			return;
		}
		wait(1);
		
		if (data_poll((u_int16 *)dst, d) != SUCCESS)
		{
			fpar->ptr = (u_char *)dst;
			fpar->stat = read_stat(dst);
			return EOS_WRITE;
		}
	
		return init_dev(fpar);
	
	} else { /* 連続書き込みの意味があるとき */
		
		cont_begin((u_int16 *)dst);

		while (dst < (u_int16 *)fpar->end_pa) {
		
/*			*dst = rep32(0xA0);	*/
/*			err = io_write( (void *)dst , rep32(0xA0) , 2 );
			if( err != SUCCESS ){
				return;
			}
*/
			io_write( (void *)dst , 0xA0A0 , 2 );

/*			*dst = d = *src;	*/
/*			err = io_read( (void *)src , &dd , 2 );
			if( err != SUCCESS ){
				return;
			}
			d = dd;
*/
/*
			d = *src;
			err = io_write( (void *)dst , d , 2 );
			if( err != SUCCESS ){
				return;
			}
*/
			d = *src;
			io_write( (void *)dst , d , 2 );
#if 0

		if (((u_int32)(dst) & 0xfff)== 0){
			putchar('.');
			fflush(stdout);
		}

#endif
		wait(1);/* 00/09/07 ADD iwa */

			if (data_poll((u_int16 *)dst, d) != SUCCESS)
			{
/*				DBG (printf ("data poll error %08x\n", dst));*/
				fpar->ptr = (u_char *)dst;
				fpar->stat = read_stat(dst);
				return EOS_WRITE;
			}
			dst++;
			src++;
		}
		cont_end((u_int16 *)dst);
		
		return init_dev(fpar);
	}
}

/************************************************/
/*	関数名	:	io_read							*/
/*	機能	:	各ﾎﾟｰﾄからﾃﾞｰﾀを読み込む		*/
/*	引き数	:	addr:各ﾎﾟｰﾄのｱﾄﾞﾚｽ				*/
/*				stsz:読み込みｻｲｽﾞ				*/
/*	戻り値	:	-1/0=異常終了/正常終了			*/
/*						ERROR/SUCCESS			*/
/************************************************/

error_code io_read( void *addr, u_int32 *data, u_int32 stsz )
{
	int			err;
	int			stat_err;
	ss_pt_prm	gs_port;

	/*	読み出しｱﾄﾞﾚｽ		*/
	gs_port.addr = ( u_int32 )addr;
	/*	読み出しﾊﾞｲﾄ数		*/
	gs_port.size = stsz;
	/*	_os_getstat関数	ﾃﾞｰﾀのread	*/
	stat_err = _os_getstat( io_path_id, GS_PORTGET, &gs_port );
	/*	ﾃﾞｰﾀ	*/
	*data = gs_port.data;

#ifdef	_DEBUG
printf("io_read() addr=%08X data=%08X stsz=%04X\n",addr,*data,stsz);
#endif

	return( stat_err );
}

/********************************************/
/*	関数名	:	io_write					*/
/*	機能	:	各ﾎﾟｰﾄへﾃﾞｰﾀを書き込む		*/
/*	引き数	:	addr:各ﾎﾟｰﾄのｱﾄﾞﾚｽ			*/
/*				data:書き込みデータ			*/
/*				stsz:書き込みﾊﾞｲﾄ数			*/
/*	戻り値	:	-1/0=異常終了/正常終了		*/
/*						ERROR/SUCCESS		*/
/********************************************/

error_code io_write( void *addr, u_int32 data, u_int32 stsz )
{
	int		err;
	int		stat_err;
	ss_pt_prm	ss_port;

#ifdef	_DEBUG
printf("io_write() addr=%08X data=%08X stsz=%04X\n",addr,data,stsz);
#endif
	/*	書き込みｱﾄﾞﾚｽ		*/
	ss_port.addr = ( u_int32 ) addr;
	/*	書き込みﾃﾞｰﾀ		*/
	ss_port.data = data;

	/*	書き込みﾊﾞｲﾄ数		*/
	ss_port.size = stsz;

	/*	_os_setstat関数	ﾃﾞｰﾀのwrite	*/
//==================================================
//[NSV3 Porting] hardcoded stat_err to zero value
//==================================================
#ifdef _LINUX
	stat_err = 0;
#else
	stat_err = _os_setstat( io_path_id, 0x401, &ss_port );
#endif/*_LINUX*/
	return( stat_err );
}
