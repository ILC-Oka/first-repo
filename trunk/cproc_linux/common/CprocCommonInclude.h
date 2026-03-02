
#ifndef __CPROCCOMMONINCLUDE__
#define __CPROCCOMMONINCLUDE__


#ifdef _LINUX

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <ctype.h>
#include <limits.h>
#include <sys/stat.h> 
	
#include "utl_win.h"
#include "os9000_dummy.h"
#include "maui_dummy.h"
#include "extfont.h"
#include "Video_API.h"
#include "utl2_win.h"
#include "tchar.h"

//Finsgateway
#include "finsgateway_dummy.h"

//UTIL
#include "nsbs.h"

#ifdef __cplusplus
//extern "C" {
#endif


//finsgateway_dummy.h
u_int32 APTProfile_getNetID( const char * UnitName );
u_int32 APTProfile_getToken_TABLE(
								const char * Section,
								u_int32 NodeID,
								u_int32 index,
								const char * defaultString,
								char * userBuffer,
								u_int32 userBufferSize,
								const char * iniFileName);
#define NTLPRTTBL_INI_FILE	"/fr0/etc/NtlPrtTbl.ini"
#define ReadBufferSize	512
#define EntryBufferSize 512

//os9000
//extern void *_glob_data;

//modes.h
#define FAP_READ	0x0001		/* file created with owner read permission */
#define FAP_WRITE	0x0002		/* file created with owner write permission */
#define FAP_EXEC	0x0004		/* file created with owner execute permission */
#define FAP_GREAD	0x0010		/* file created with group read permission */
#define FAP_GWRITE	0x0020		/* file created with group write permission */
#define FAP_GEXEC	0x0040		/* file created with group execute permission */
#define FAP_PREAD	0x0100		/* file created with world read permission */
#define FAP_PWRITE	0x0200		/* file created with world write permission */
#define FAP_PEXEC	0x0400		/* file created with world execute permission */


//stddef.h
#ifndef offsetof
#define offsetof(type, mem_desig) ( \
  (size_t)((char *)&((type *)0)->mem_desig - (char *)0 ) )
#endif

//error.h
#define EOS_PTHFUL  0xc8    /* Path Table full                      */
#define EOS_BPNUM   0xc9    /* Bad Path Number                      */
#define EOS_POLL    0xca    /* Polling Table Full                   */
#define EOS_BMODE   0xcb    /* Bad Mode                             */
#define EOS_DEVOVF  0xcc    /* Device Table Overflow                */
#define EOS_BMID    0xcd    /* Bad Module ID                        */
#define EOS_DIRFUL  0xce    /* Module Directory Full                */
#define EOS_MEMFUL  0xcf    /* Process Memory Full                  */
#define EOS_UNKSVC  0xd0    /* Unknown Service Code                 */
#define EOS_MODBSY  0xd1    /* Module Busy                          */
#define EOS_BPADDR  0xd2    /* Bad Pu_int32 APTProfile_getNetID( const char * UnitName );
age Address                     */
#define EOS_EOF     0xd3    /* End of File                          */
#define EOS_VCTBSY  0xd4    /* IRQ Vector is already used           */
#define EOS_NES     0xd5    /* Non-Existing Segment                 */
#define EOS_FNA     0xd6    /* File Not Accesible                   */
#define EOS_BPNAM   0xd7    /* Bad Path Name                        */
#define EOS_PNNF    0xd8    /* Path Name Not Found                  */
#define EOS_SLF     0xd9    /* Segment List Full                    */
#define EOS_CEF     0xda    /* Creating Existing File               */
#define EOS_IBA     0xdb    /* Illegal Block Address                */
#define EOS_HANGUP  0xdc    /* Phone hangup occurred (modem)        */
#define EOS_MNF     0xdd    /* Module Not Found                     */
#define EOS_NOCLK   0xde    /* System has no clock running          */
#define EOS_DELSP   0xdf    /* Deleting Stack Pointer memory        */
#define EOS_IPRCID  0xe0    /* Illegal Process ID                   */
#define EOS_PARAM   0xe1    /* Impossible polling parameter specified*/
#define EOS_NOCHLD  0xe2    /* No Children                          */
#define EOS_ITRAP   0xe3    /* Invalid or unavailable Trap code     */
#define EOS_PRCABT  0xe4    /* Process Aborted                      */
#define EOS_PRCFUL  0xe5    /* Process Table Full                   */
#define EOS_IFORKP  0xe6    /* Illegal Fork Parameter               */
#define EOS_KWNMOD  0xe7    /* Known Module                         */
#define EOS_BMCRC   0xe8    /* Bad Module CRC                       */

//stdlib.h
//div_t div( int, int );
//
////ctype.h
//int isalnum(int c);
//int tolower(int c);
//int isalpha(int c);
//int isdigit(int c);
//int isspace(int c);
//int toupper(int c);
//int isxdigit(int c);

//pthread.h
#ifdef _BIG_END
#define __SYNC(a,b,c,d) ((u_int32)((((a)&0xff)<<24)|(((b)&0xff)<<16)|(((c)&0xff)<<8)|((d)&0xff)))
#else
#define __SYNC(a,b,c,d) ((u_int32)((((d)&0xff)<<24)|(((c)&0xff)<<16)|(((b)&0xff)<<8)|((a)&0xff)))
#endif

//wchar.h
typedef unsigned short _ino_t;
typedef unsigned int _dev_t;        /* device code */
typedef long _off_t;                /* file offset value */

#if 0
struct stat {
        _dev_t st_dev;
        _ino_t st_ino;
        unsigned short st_mode;
        short st_nlink;
        short st_uid;
        short st_gid;
        _dev_t st_rdev;
        _off_t st_size;
        time_t st_atime;
        time_t st_mtime;
        time_t st_ctime;
        };
//stat.h
int stat (const char *, struct stat *);
#endif

/*      
//#define _PTHREAD_T_TYPE void*
//typedef void *pthread_t;

#define _PTHREAD_MUTEX_SYNC			__SYNC('M','u','t','x')
#define PTHREAD_MUTEX_INITIALIZER 	{ _PTHREAD_MUTEX_SYNC }
*/
int		_pthread_setunsuspendable(void);
int		_pthread_setsuspendable(void);
/*
int 	pthread_mutex_init(pthread_mutex_t *_p_mutex, const pthread_mutexattr_t *_p_attr);
int 	pthread_mutex_lock(pthread_mutex_t *_p_mutex);
int 	pthread_mutex_unlock(pthread_mutex_t *_p_mutex);
int 	pthread_mutex_destroy(pthread_mutex_t *_p_mutex);
int 	pthread_attr_init(pthread_attr_t *_p_attr);
int 	pthread_attr_setstacksize(pthread_attr_t *_p_attr, size_t _p_stacksize);
int 	pthread_create(pthread_t *_p_thread, const pthread_attr_t *_p_attr, void *(*_p_start_routine)(void *), void *_p_arg);
int 	pthread_detach(pthread_t _p_thread);
*/
//finsgateway
u_int32 APTProfile_getString(	const char * Section,
								const char * Entry,
								const char * defaultString,
								char * userBuffer,
								u_int32 userBufferSize,
								const char * iniFileName);
#define TRUE	1
#define FALSE	0

//maui_msg.h
#define SUCCESS 0
error_code msg_init(void);
error_code msg_create_mbox(MSG_MBOX_ID *ret_mbox, const char *mbox_name, u_int32 num_entries, size_t entry_size, u_int32 color);
error_code msg_open_mbox(MSG_MBOX_ID *ret_mbox, const char *mbox_name, size_t *entry_size);
error_code msg_read(MSG_MBOX_ID mbox, void *msg, u_int32 mask, MSG_BLOCK_TYPE block_type);
error_code msg_write(MSG_MBOX_ID mbox, const void *msg, MSG_BLOCK_TYPE block_type, MSG_PLACEMENT placement);
error_code msg_close_mbox(MSG_MBOX_ID mbox);


#ifdef __cplusplus
//}
#endif

#endif //_LINUX

#endif //__CPROCCOMMONINCLUDE__

