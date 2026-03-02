/*--------------------------------------------------------------------------,
|                                                                           |
|              Copyright 1998 by Microware Systems Corporation              |
|                            All Rights Reserved                            |
|                          Reproduced Under License                         |
|                                                                           |
|  This software is confidential property of Microware Systems Corporation, |
|  and is provided under license for internal development purposes only.    |
|  Reproduction, publication, distribution, or creation of derivative works |
|  in any form to any party other than the licensee is strictly prohibited, |
|  unless expressly authorized in writing by Microware Systems Corporation. |
|                                                                           |
|---------------------------------------------------------------------------|
|                                                                           |
| Edition History:                                                          |
|                                                                           |
| Ed. Date     Comments                                                 By  |
| --- -------- -------------------------------------------------------- --- |
|  01 98/05/21 Added edition history.                                   GbG |
|  02 98/07/09 Updated for use with MBM29LV160T.                        GbG |
|              ---- OS-9000 SH7709 Sub-component v1.0 Released ----         |
|              $$                    <RELEASE_INFO>                     $$  |
--------------------------------------------------------------------------*/

#if !defined(__PFLASH_H__)
#define __PFLASH_H__

//#include <types.h>

#define	SUCCESS	0
#define	FALSE	0
#define	TRUE	(!FALSE)

typedef struct {
	volatile u_char	*start_pa;	/* start physical address	*/
	volatile u_char	*end_pa;	/* end physical address + 1	*/
	u_char		*src;		/* source data pointer		*/
	u_int32		size;		/* data size in bytes		*/
	volatile u_char	*ptr;		/* error address		*/
	u_int32		stat;		/* last status			*/
	u_int16		page_size;	/* flash memory page size	*/
	u_int8		dev_width;	/* bus width of one device	*/
	u_int8		bus_width;	/* data bus width		*/
	u_int16		maker_id;	/* manufacture ID		*/
	u_int16		dev_id;		/* device ID			*/
	const char	*dev_name;	/* device name			*/
}	flash_param;
#define EOS_WRITE 0xf5
#define EOS_BPADDR 0xd2
extern error_code	flash_erase_all(flash_param *);
extern error_code	flash_erase_blk(flash_param *);
extern error_code	flash_program(flash_param *);
extern error_code	flash_devid(flash_param *);


#endif

