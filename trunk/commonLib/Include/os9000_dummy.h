#ifndef __OS9000_DUMMY_H___
#define __OS9000_DUMMY_H___

///*Linuxコンパイル対応
//os9000_dummy.cppコンパイル対応
#define SUCCESS 	0
#define ERROR		(-1)

#define VOID void
#include <dirent.h>
//#include <time.h>
/*
#define _TIME_T		unsigned long
typedef _TIME_T		time_t;
*/
//os9000_dummy.cppコンパイル対応
//*/

//types.h
typedef unsigned char   u_char;
typedef unsigned char   u_int8;
typedef unsigned short	u_int16;
typedef unsigned int	u_int32;
typedef unsigned short  u_short;
typedef unsigned long   u_long;
typedef unsigned int	u_int;
typedef char			int8;
typedef short			int16;
typedef int				int32;
typedef long long		int64;
typedef long long __int64;

typedef u_int32 process_id;
#ifdef _LINUX
typedef int error_code;
typedef int path_id;
typedef int event_id;
#else //_LINUX
typedef u_int32 error_code;
typedef u_int32 path_id;
typedef u_int32 event_id;
#endif //_LINUX
typedef u_int32 signal_code;
typedef u_int32 status_code;
typedef u_int32 alarm_id;

typedef union {
	u_int32 group_user; 		/* group/user numbers */
	struct {
		u_int16 grp; 			/* group number	*/
		u_int16 usr; 			/* user number	*/
	} grp_usr;
} owner_id;

//modes.h
#define FAM_READ	 0x0001		/* read mode */
#define FAM_WRITE	 0x0002		/* write mode */
#define FAM_EXEC	 0x0004		/* execute mode (search execution directory) */
#define FAM_BLKMODE  0x0080		/* block mode */
#define FAM_NOCREATE 0x0400		/* don't recreate existing file mode */
#define FAM_APPEND	 0x1000		/* append mode */
#define FAM_SIZE	 0x2000		/* initial size specified mode */
#define FAM_NONSHARE 0x4000		/* non-sharable mode */
#define FAM_DIR		 0x8000		/* directory mode */

//module.h
#define MP_OWNER_READ	0x0001
#define MP_OWNER_WRITE	0x0002
#define MP_OWNER_EXEC	0x0004
#define MP_GROUP_READ	0x0010
#define MP_GROUP_WRITE	0x0020
#define MP_GROUP_EXEC	0x0040
#define MP_WORLD_READ	0x0100
#define MP_WORLD_WRITE	0x0200
#define MP_WORLD_EXEC	0x0400
#define MP_WORLD_ACCESS	0x0777
#define MP_OWNER_MASK	0x000f
#define MP_GROUP_MASK	0x00f0
#define MP_WORLD_MASK	0x0f00
#define MP_SYSTM_MASK	0xf000

#define MA_REENT	0x80
#define MA_GHOST	0x40
#define MA_SUPER	0x20
#define MA_MASK		0xff00
#define MR_MASK		0x00ff

#define MT_ANY		0
#define MT_PROGRAM	0x0001
#define MT_SUBROUT	0x0002
#define MT_MULTI	0x0003
#define MT_DATA		0x0004
#define MT_CDBDATA	0x0005
#define MT_TRAPLIB	0x000b
#define MT_SYSTEM	0x000c
#define MT_FILEMAN	0x000d
#define MT_DEVDRVR	0x000e 
#define MT_DEVDESC	0x000f
#define MT_MASK		0xff00

#define ML_ANY		0
#define ML_OBJECT	1
#define ML_ICODE	2
#define ML_PCODE	3
#define ML_CCODE	4
#define ML_CBLCODE	5
#define ML_FRTNCODE	6
#define ML_MASK		0x00ff

#define mktypelang(type,lang)	(((type)<<8)|(lang))
#define mkattrevs(attr, revs)	(((attr)<<8)|(revs))


//sg_codes.h
#define SS_VOLSTORE 0x45	/* Return volume storage statistics getstat		*/
#define SS_DISKFREE	0x47	/* Get disk free space information              */
#define SS_ISDN		0x47	/* Get/Set Stat code for ISDN (with subcodes)	*/
#define SS_PMOD		0x48	/* Protocol Module get/setstat, with subcodes	*/
#define SS_SPF		0x48	/* SPF getstat/setstat with subcodes			*/
#define SS_RTNFM	0x49	/* Real-Time Network FM get/setstat w/ subcodes */
#define SS_DDC_FUNC 0x4a	/* NullFM get/setstat code with subcodes		*/

typedef struct mh_com {
	u_int16
		m_sync,			/* sync bytes       								*/
		m_sysrev;		/* system revision check value						*/
	u_int32
		m_size;			/* module size										*/
	owner_id
		m_owner;		/* group/user id									*/
	u_int32
		m_name;			/* offset to module name							*/
	u_int16
		m_access,		/* access permissions								*/
		m_tylan,		/* type/lang										*/
		m_attrev,		/* attributes/revision   							*/
		m_edit;			/* edition											*/
	u_int32
		m_needs,		/* module hardware requirements flags  (reserved)	*/
		m_share,		/* shared data offset								*/
		m_symbol,		/* symbol table offset								*/
		m_exec,			/* offset to execution entry point					*/
		m_excpt,		/* offset to exception entry point					*/
		m_data,			/* data storage requirement							*/
		m_stack,		/* stack size										*/
		m_idata,		/* offset to initialized data						*/
		m_idref,		/* offset to data reference lists					*/
		m_init,			/* initialization routine offset					*/
		m_term;			/* termination routine offset						*/
	u_int32
		m_dbias,		/* data area bias									*/
		m_cbias;		/* code area bias									*/
	u_int16
		m_ident;		/* ident code for ident program						*/
	char
		m_spare[8];		/* reserved bytes									*/
	u_int16
		m_parity; 		/* header parity									*/
} mh_com, *Mh_com;

typedef mh_com *Mh_data, mh_data;


//semaphor.h
#define EOS_BSIG    0xb1    /* process recieved signal fatal signal or no intercept */
#define EOS_SIGNAL  0xe9    /* Signal Error (replaces EOS_USIGP)    */

typedef unsigned long sema_val;
//typedef unsigned long Pr_desc;

#ifdef _LINUX
#include <sys/sem.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <semaphore.h>
// semctlのコマンド用(開発者がソース内で定義しなくては駄目)
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
    struct seminfo *_buf;
};

#if 0
typedef struct semaphore  {
    int 				sem;
	union	semun 		semcmd;
    struct	sembuf 		*semb;

} semaphore, *Semaphore;
#else
typedef sem_t semaphore, *Semaphore;
#endif

#else // _LINUX
typedef struct semaphore  {
	sema_val
		s_value;		/* semaphore value (free/busy status) */
	u_int32
		s_lock;			/* semaphore structure lock (use count) */
	Pr_desc
		s_qnext,		/* wait queue for process descriptors */
		s_qprev;		/* wait queue for process descriptors */
	u_int32
		s_length,		/* current length of wait queue */
		s_owner,		/* current owner of semaphore (process ID) */
		s_user,			/* reserved for users        */
		s_flags,		/* general purpose bit-field flags */
		s_sync,			/* integrity sync code */
		s_reserved[3];	/* reserved for system use */
} semaphore, *Semaphore;
#endif // _LINUX

//-------------------------------------------
/* SS_DISKFREE parameter block */
typedef struct gs_diskfree_pb {
	u_int32     bavail;
	u_int32     bsize;
	u_int32     blocks;
	u_int32     bcontig;
} gs_diskfree_pb, *Gs_diskfree_pb;

//-------------------------------------------

// dir.h

#ifndef _LINUX 
#define MAXNAMLEN 44

struct direct {
	long	d_addr;				/* fildes address (no inodes on OS-9) */
	short	d_reclen;			/* (not used) */
	short	d_namlen;			/* (not used) */
	char	d_name[MAXNAMLEN+1];/* directory entry name */
};

typedef struct _dirdesc {
	int		dd_fd;				/* fd for open directory */
	long	dd_loc;				/* (not used) */
	long	dd_size;			/* (not used) */
	char	dd_buf[DIRBLKSIZ];	/* buffer for directory entry */
}DIR;
#endif //_LINUX

//-------------------------------------------
#define MEM_ANY 0

//-------------------------------------------
error_code _os_alarm_cycle(alarm_id *alrm_id, signal_code signal, u_int32 time);
error_code _os_alarm_delete(alarm_id alrm_id);
error_code _os_alarm_set(alarm_id *alrm_id, signal_code signal, u_int32 time);
error_code _os_close(path_id path);
error_code _os_create(char *name, u_int32 mode, path_id *path, u_int32 perm, ...);
error_code _os_ev_creat(int32, int32, u_int32, event_id *, char *, int32, u_int32);
error_code _os_datmod(char *mod_name, u_int32 size, u_int16 *attr_rev,u_int16 *type_lang, u_int32 perm, void **mod_exec, mh_data **mod_head);
error_code _os_ev_delete(char *name);
//error_code _os_ev_info(event_id ev_id, u_int32 size, ev_infostr *buffer);
error_code _os_ev_info(event_id ev_id, u_int32 size, void *buffer);
error_code _os_ev_link(char *name, event_id *ev_id);
error_code _os_ev_read(event_id ev_id, int32 *value);
error_code _os_ev_set(event_id ev_id, int32 *value, u_int32 actv_flag);
error_code _os_ev_signal(event_id ev_id, int32 *value, u_int32 actv_flag);
error_code _os_ev_unlink(event_id ev_id);
error_code _os_ev_wait(event_id ev_id, int32 *value, signal_code *signal,int32 min_val, int32 max_val);
error_code _os_exec(u_int32 (*func)(), u_int32 priority, u_int32 pathcnt,
void *modname, char **argv, char **envp, u_int32 datasize, ...);
error_code _os_get_blkmap(void *start, void *buffer, u_int32 size, u_int32 *min_alloc,
u_int32 *num_segs, u_int32 *tot_mem, u_int32 *free_mem);
error_code _os_getime(time_t *time, u_int32 *ticks);
error_code _os_getstat(path_id path, u_int32 code, void *pb);
error_code _os_gprdsc(process_id procid, void *buffer, u_int32 *count);
error_code _os_gs_size(path_id path, u_int32 *size);
error_code _os_id(process_id *proc_id, u_int16 *priority, u_int16 *age,int32 *schedule, u_int16 *group, u_int16 *user);
error_code _os_intercept(void (*func)(), void *data_ptr);
error_code _os_link(char **mod_name, mh_com **mod_head, void **mod_exec,u_int16 *type_lang, u_int16 *attr_rev);
error_code _os_load(char *mod_name, mh_com **mod_head, void **mod_exec, u_int32 mode,u_int16 *type_lang, u_int16 *attr_rev, u_int32 color);
error_code _os_makdir(char *name, u_int32 mode, u_int32 perm, ...);
error_code _os_open(char *name, u_int32 mode, path_id *path);
error_code _os_permit(void *mem_ptr, u_int32 size, u_int32 perm, process_id pid);
error_code _os_read(path_id path, void *buffer, u_int32 *count);
error_code _os_rte(void);
error_code _os_sema_init(semaphore *sema);
error_code _os_sema_p(semaphore *sema);
error_code _os_sema_v(semaphore *sema);
error_code _os_sigmask(u_int32 mode);
error_code _os_sigrs(u_int32 signals);
error_code _os_sleep(u_int32 *ticks, signal_code *signal);
error_code _os_srqmem(u_int32 *size, void **mem_ptr, u_int32 color);
error_code _os_srtmem(u_int32 size, void *mem_ptr);
error_code _os_unlink(mh_com *mod_head);
error_code _os_unload(char *mod_name, u_int32 type_lang);
error_code _os_wait(process_id *child_id, status_code *status);
error_code _os_write(path_id path, void *buffer, u_int32 *count);
error_code _os_send(u_int32 proc_id,int signl);

int _ev_link (const char *);
int _ev_unlink (int);

//WSTDIO.c
//short _isnan_os9( float *pfnum );

//UNIX/stat.c
//int stat (const char *, struct stat *);

#endif //__OS9000_DUMMY_H___
