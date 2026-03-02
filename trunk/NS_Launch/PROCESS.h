/*
 * PROCESS.h
 *
 *  Created on: 24-Dec-2018
 *      Author: ashish
 */

#ifndef PROCESS_H_
#define PROCESS_H_

#define SUBMAX 16			/* number of per process subroutine modules 	*/
#define TRAPMAX SUBMAX		/* number of per process trap handlers			*/
#define BRKPTS 16			/* maximum number of break points per thread	*/
#define CHILDREN 10			/* number of children per status block			*/
#define CHILD_SLOTSZ 3		/* number of status slots per child in block	*/
#define	THREADS_PER_BLK	10	/* number of threads per status block			*/
#define THREAD_SLOTSZ 3		/* number of slots per thread in block			*/

#define STACKSIZE (4*1024)
#define FTRAP_TTL 16
#define TRAP_TTL  16

typedef struct prdesc 	*Pr_desc, pr_desc;
typedef struct prsrc 	*Pr_rsrc, pr_rsrc;

typedef struct alarm_block {
	u_int32
		ab_id;			 /* reserved 										*/
	process_id
		ab_proc;		 /* owner process ID (zero if none) 				*/
	u_int32
		ab_msiz;		 /* alarm block memory size 						*/
	owner_id
		ab_owner;		 /* owner's group/user number 						*/
	struct alarm_block
		*ab_next,		 /* next block in doubly linked list 				*/
		*ab_prev,		 /* previous block in doubly linked list 			*/
		*ab_linkn,		 /* next list of associated blocks (owner link) 	*/
		*ab_linkp;		 /* previous list of associated blocks (owner link) */
	u_int32
		ab_cycle,		 /* wakeup cycle period 							*/
		ab_wktime,		 /* wakeup time 									*/
		ab_flags;		 /* alarm block flags 								*/
	u_int32
		(*ab_function)(); /* function to execute 							*/
	void
		*ab_func_pb;	 /* parameter block to pass to function 			*/
} alarm_block, *Alarm_block;

struct prsrc {
	u_int32
		pr_sync,	 	/* process resource descriptor sync code 			*/
	  	pr_id;			/* process id associated with these resources		*/
	owner_id
		pr_owner; 		/* group/user numbers								*/
	/*Mh_exec
		pr_pmodul;		 primary module pointer							*/
	u_int32
		pr_pdsize;		/* size of process resource descriptor				*/
	u_char
		*pr_spuimg;		/* pointer to process' SPU image					*/
	/*Mod_dir
		pr_mdir,		 process' current module directory
		pr_altmdir,		 process' alternate module directory
		pr_smdir;		 process' current shared module directory 		*/
	void
		*pr_iopd;		/* pointer to associated I/O process descriptor		*/
    u_int32
		pr_rsrv1[3];	/* align to 16 byte boundary						*/
	error_code
		pr_status;		/* process' exit status 							*/
	Pr_desc
		pr_crnthrd;		/* thread currently using the process				*/
	u_char
		*pr_data;		/* pointer to process' primary data area			*/
	u_int32
		pr_datasz;		/* size of primary data area						*/
	/*Mem_color
		pr_frag[2];		 process memory fragment list						*/
	u_int32
		*pr_miblks,		/* pointer to list of memory image blocks			*/
		*pr_memimg[32*2],	/* allocated memory block pointers & sizes		*/
		*pr_pmiblks;	/* allocated & protectected memory pointers & sizes	*/
	u_int32
		pr_chldcnt,		/* count of process' children						*/
		pr_chldrn[(CHILDREN*CHILD_SLOTSZ)+2], /* child status block			*/
#define PR_CHLDRN_BLKSIZE	0	/* child accounting block size				*/
#define PR_CHLDRN_NEXT		1	/* linked list of child accounting blocks	*/
	  	pr_rsrv2[6],	/* align to 16 byte boundary 						*/
	    pr_actvthrds,	/* number of threads currently alive				*/
	  	pr_thrdcnt,		/* number of thread process descriptors in list		*/
		pr_threads[(THREADS_PER_BLK*THREAD_SLOTSZ)+2];	/* thread id block	*/
#define PR_THREADS_BLKSIZE	0	/* thread accounting block size				*/
#define PR_THREADS_NEXT		1	/* linked list of accounting blocks			*/
	u_int32
		*pr_except[TRAP_TTL];	/* program error exception vectors			*/
	u_char
		*pr_exstk[TRAP_TTL];	/* program error exception stack frame ptrs */
#ifndef _MPFPOWERPC
	u_int32
		*pr_fpexcpt[FTRAP_TTL]; 	/* FPU exception vectors				*/
	u_char
		*pr_fpexstk[FTRAP_TTL]; 	/* FPU exception stack frame pointers	*/
#endif /* _MPFPOWERPC */
	Mh_com
		pr_sublib[SUBMAX];		/* subroutine module pointers				*/
	u_char
		*pr_submem[SUBMAX];		/* subroutine library static memory pointers*/
	/*Mh_trap
		pr_traps[TRAPMAX];		 user's trap vector table					*/
	u_char
		*pr_trpmem[TRAPMAX];	/* user's trap static memory block pointers	*/
	u_int32
		pr_trpsiz[TRAPMAX],		/* trap handler static memory sizes			*/
		pr_rsrv3[4];
};
struct prdesc {
	u_int32
		ps_sync;		/* thread state sync code 							*/
	process_id
		ps_id,			/* thread id										*/
		ps_pid,			/* parent/mother thread id 							*/
	  	ps_waitid;		/* waiting thread id 								*/
	Pr_desc
		ps_mothpd;		/* mother thread state descriptor					*/
	Pr_rsrc
		ps_rd;			/* resource descriptor								*/
	u_int32
		ps_pdsize;		/* size of thread state descriptor					*/
	u_int16
		ps_prior,		/* priority											*/
	  	ps_age;			/* age 												*/
	u_int32
		ps_sched,		/* thread scheduling constant						*/
		ps_state,		/* thread status bit flags							*/
		ps_queueid,		/* current queue id									*/
		ps_preempt,		/* system-state preemption flag, 0 = switchable		*/
		ps_srstat,		/* thread service request capability status			*/
		ps_srmask;		/* thread service request mask						*/
	error_code
		ps_thstat;		/* exit (error) status of condemned thread			*/
	u_int32
		ps_timbeg,		/* time when forked in seconds from system ref. date*/
		ps_uticks,		/* user state ticks elapsed							*/
		ps_sticks;		/* system state tick elapsed						*/
	process_id
		ps_dlockn;		/* thread id of next thread in deadlock chain		*/
	Pr_desc
		ps_queuen,		/* general purpose queue next pointer				*/
		ps_queuep;		/* general purpose queue previous pointer			*/
	Pr_desc
		ps_lockqn,		/* next thread in resource lock queue				*/
		ps_lockqp;		/* previous thread in resource lock queue			*/
	/*Regs
		ps_sp;			 system stack pointer								*/
	u_char
		*ps_usp,		/* user stack pointer								*/
		*ps_excpsp;		/* system state exception recovery stack			*/
	u_int32
		*ps_excppc;		/* system state exception recovery pc				*/
	u_int32
		*ps_tvalue,		/* real-time IRQ support test value					*/
		*ps_taddr;		/* real-time IRQ support test value address			*/
	void
		*ps_rtistate;	/* pointer to restoration state upon rti trigger	*/
  	u_int32
		ps_thflags;		/* thread specific flags							*/
	void
		**ps_tsdptr;	/* thread specific data pointer						*/
	void
		*ps_tsdata;		/* thread specific data value						*/
	u_int16
		ps_sigflg,		/* signal flag										*/
		ps_siglvl;		/* signal interrupt level							*/
	u_int32
		(*ps_sigvec)();	/* signal intercept vector							*/
	u_char
		*ps_sigdat;		/* signal intercept data address					*/
	u_int32
		ps_sigmask,		/* mask to disable signals 2-31						*/
		ps_sigcnt,		/* number of signals pending						*/
		ps_sigiret,		/* signal intercept recursion counter				*/
		ps_siglst,		/* last signal the thread received					*/
		ps_sigsiz,		/* maximum number of queued signals for thread		*/
		*ps_sigque,		/* pointer to head of signal code queue block		*/
		*ps_sigqend,	/* pointer to end of signal code queue block		*/
		*ps_sigin,		/* pointer to next signal "in" slot					*/
		*ps_sigout;		/* pointer to next signal "out" slot				*/
	u_int32
		ps_scall,		/* last user state system call executed				*/
		ps_fcalls,		/* number of system calls executed					*/
		ps_icalls;		/* number of I/O calls executed						*/
	/*Fpu_desc
		ps_fpusave;		 pointer to FPU save area							*/
	Alarm_block
		ps_thread[2];	/* doubly linked system alarm block queue			*/
	Pr_desc
		ps_dbgpar;		/* debugging parent thread state pointer			*/
   	u_int32
		ps_dbgmode,		/* debug thread execution mode						*/
		ps_dbgins;		/* debug execution instruction count				*/
	/*Regs
		ps_dbgreg;		 debug thread register stack frame
	Fregs
		ps_dbgfreg;		 debug thread FPU register stack frame			*/
#if defined(_MPFPOWERPC) || defined(_MPFMIPS) || defined(_MPFARM) || defined(_MPFSPARC)
	u_int32
#else
	u_int16
#endif
		ps_bpvalue[BRKPTS];		/* breakpoint instruction save area			*/
  	u_int32
		ps_rsrv1[4];	/* reserved for expandable bkpt table				*/
	void
		*ps_dbgrsc;		/* additional debugging resources (reserved)*/
  	u_char
		*ps_stackbase,	/* pointer to base of system stack 					*/
  		*ps_expstk;		/* extension stack pointer							*/
    u_int32
		ps_stksize,		/* size of system stack								*/
		ps_expstksz,	/* extension stack size 							*/
		ps_ustksize;	/* size of allocated user stack                     */
	u_char
		*ps_ustkmem;	/* address of base memory for stack                 */
	u_int32
		ps_rsrv2[13];	/* space for expansion 								*/
	u_char
		ps_procstk[STACKSIZE],	/* system state stack for thread			*/
		ps_stackend;
	u_int32
		ps_rsrv3[3];	/* align to 16 byte boundary                        */
};

#define		p_pid		ps_pid

#endif /* PROCESS_H_ */
