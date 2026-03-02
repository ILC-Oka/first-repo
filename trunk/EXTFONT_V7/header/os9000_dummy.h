/*
 * os9000_dummy.h
 *
 *  Created on: 04-Sep-2018
 *      Author: ashish
 */

#ifndef HEADER_OS9000_DUMMY_H_
#define HEADER_OS9000_DUMMY_H_
//error_code _os_alarm_cycle(alarm_id *alrm_id, signal_code signal, u_int32 time);
//error_code _os_alarm_delete(alarm_id alrm_id);
//error_code _os_alarm_set(alarm_id *alrm_id, signal_code signal, u_int32 time);
//error_code _os_close(path_id path);
//error_code _os_create(char *name, u_int32 mode, path_id *path, u_int32 perm, ...);
//error_code _os_ev_creat(int32, int32, u_int32, event_id *, char *, int32, u_int32);
error_code _os_datmod(char *mod_name, u_int32 size, u_int16 *attr_rev,u_int16 *type_lang, u_int32 perm, void **mod_exec, mh_data **mod_head);
error_code _os_ev_delete(char *name);
//error_code _os_ev_info(event_id ev_id, u_int32 size, ev_infostr *buffer);
//error_code _os_ev_info(event_id ev_id, u_int32 size, void *buffer);
//error_code _os_ev_link(char *name, event_id *ev_id);
//error_code _os_ev_read(event_id ev_id, int32 *value);
//error_code _os_ev_set(event_id ev_id, int32 *value, u_int32 actv_flag);
//error_code _os_ev_signal(event_id ev_id, int32 *value, u_int32 actv_flag);
//error_code _os_ev_unlink(event_id ev_id);
//error_code _os_ev_wait(event_id ev_id, int32 *value, signal_code *signal,int32 min_val, int32 max_val);
error_code _os_exec(u_int32 (*func)(), u_int32 priority, u_int32 pathcnt,
void *modname, char **argv, char **envp, u_int32 datasize, ...);
error_code _os_get_blkmap(void *start, void *buffer, u_int32 size, u_int32 *min_alloc,
u_int32 *num_segs, u_int32 *tot_mem, u_int32 *free_mem);
error_code _os_getime(time_t *time, u_int32 *ticks);
//error_code _os_getstat(path_id path, u_int32 code, void *pb);
error_code _os_gprdsc(process_id procid, void *buffer, u_int32 *count);
//error_code _os_gs_size(path_id path, u_int32 *size);
error_code _os_id(process_id *proc_id, u_int16 *priority, u_int16 *age,int32 *schedule, u_int16 *group, u_int16 *user);
error_code _os_intercept(void (*func)(), void *data_ptr);
error_code _os_link(char **mod_name, mh_com **mod_head, void **mod_exec,u_int16 *type_lang, u_int16 *attr_rev);
error_code _os_load(char *mod_name, mh_com **mod_head, void **mod_exec, u_int32 mode,u_int16 *type_lang, u_int16 *attr_rev, u_int32 color);
error_code _os_makdir(char *name, u_int32 mode, u_int32 perm, ...);
//error_code _os_open(char *name, u_int32 mode, path_id *path);
error_code _os_permit(void *mem_ptr, u_int32 size, u_int32 perm, process_id pid);
//error_code _os_read(path_id path, void *buffer, u_int32 *count);
error_code _os_rte(void);
//error_code _os_sema_init(semaphore *sema);
//error_code _os_sema_p(semaphore *sema);
//error_code _os_sema_v(semaphore *sema);
error_code _os_sigmask(u_int32 mode);
error_code _os_sigrs(u_int32 signals);
error_code _os_sleep(u_int32 *ticks, signal_code *signal);
error_code _os_srqmem(u_int32 *size, void **mem_ptr, u_int32 color);
error_code _os_srtmem(u_int32 size, void *mem_ptr);
error_code _os_unlink(mh_com *mod_head);
error_code _os_unload(char *mod_name, u_int32 type_lang);
//error_code _os_wait(process_id *child_id, status_code *status);
//error_code _os_write(path_id path, void *buffer, u_int32 *count);
error_code _os_send(u_int32 proc_id,int signl);



error_code
drw_get_context(DRW_CONTEXT_PARAMS *ret_context_params,
DRW_CONTEXT_ID context);

error_code
drw_copy_block(DRW_CONTEXT_ID context,
GFX_POS dstx, GFX_POS dsty,
GFX_POS srcx, GFX_POS srcy,
GFX_DIMEN width, GFX_DIMEN height);

error_code
drw_set_context_src(DRW_CONTEXT_ID context,
const GFX_DMAP *srcdmap);




#endif /* HEADER_OS9000_DUMMY_H_ */
