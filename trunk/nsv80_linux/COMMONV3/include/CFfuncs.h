
#ifdef _OS9000
#include <types.h>
#endif

#define ATTR_REV 		0x8001
#define DEAD_LOCK 		99
/* NS-V1 のため変更 */
/* #define CF_FLG_ADDR		0x0803E816 */
#define CF_FLG_ADDR 0x0807E816

#ifndef SUCCESS
#define SUCCESS 	0
#endif

/*プロトタイプ宣言*/
#if !defined(_CFFUNCS_H)
#define _CFFUCS_H

#ifdef __cplusplus
extern "C" {
#endif

error_code	CF_PowerOff(void);	/* 2003/12/19 追加 */
error_code	CF_PullState(void); /* 2003/12/19 追加 */
int			CF_flag_inc(void);
int			CF_flag_dec(void);
u_int8		purse_path(char *, char *, u_int8);
FILE		*CF_open(char *, char *);
error_code	CF_delete(char *, u_int32);
error_code	CF_makdir(char *, u_int32, u_int32);
error_code	CF_deldir(char *);
int			CF_close(FILE *, char *, char *);
#ifdef __cplusplus
}
#endif

#endif
