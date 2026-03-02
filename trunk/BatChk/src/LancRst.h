
#if !defined(_LANCRST_H)
#define _LANCRST_H

//===========================================================
// [NSV3 Porting] include for planio 376 VNC/FTP FRAM enable
//===========================================================
#ifdef _LINUX
#define		FTP_FLG_ADR		(0xA807E81C)
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned short u_int16;
typedef int error_code;
//typedef char  u_int8;

/* LANC check API */
u_int8 getLANcinfo(void);
	/* コントラストの調整 */

/* RESET API */

u_int8 execute_reset(void);
	/* 	ASICのリセットを実行 */

/* ftp flag access API */
error_code ftpflag(u_int8, u_int16 *);

/* Battery Low FLAG check API */
u_int16 getBatFLG(void);

#ifdef __cplusplus
}
#endif

#endif
