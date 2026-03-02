//Linux移植のためのmaui関数のダミー 
#include "runv3commoninclude.h"
#include "maui_dummy.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code win_alloc_cmap_color(
							GFX_PIXEL *ret_pixel, 
							WIN_CMAP_ID cmap,
							GFX_COLOR_VALUE color)
{
	return SUCCESS;
}

//WINEMUV3\DestroyWindow.c
error_code win_close_inpdev(WIN_DEV_ID windev, INP_DEV_ID inpdev)
{
	return SUCCESS;
}

//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code win_create_cmap(
						WIN_CMAP_ID *ret_cmap, 
						WIN_DEV_ID windev,
						GFX_COLOR_TYPE color_type)
{
	return SUCCESS;
}

//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code win_create_dev(
						WIN_DEV_ID *ret_windev, 
						GFX_DEV_ID *ret_gfxdev,
						WIN_ID *ret_root, 
						const char *win_devname, 
						const char *gfx_devname,
						u_int8 res_index, 
						u_int8 cm_index, 
						MSG_MBOX_ID mbox)
{
	return SUCCESS;
}
						
//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code win_create_win(
						WIN_ID *ret_win,
						WIN_ID parent_win,
						GFX_POS x, GFX_POS y,
						GFX_DIMEN width, 
						GFX_DIMEN height, 
						WIN_MSG_MASK mask, 
						WIN_PLACEMENT placement, ...)
{
	return SUCCESS;
}

//WINEMUV3\DestroyWindow.c
error_code win_destroy_cmap(WIN_CMAP_ID cmap)
{
	return SUCCESS;
}

//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code win_destroy_dev(WIN_DEV_ID windev)
{
	return SUCCESS;
}

//WINEMUV3\DestroyWindow.c
error_code win_destroy_win(WIN_ID win)
{
	return SUCCESS;
}

//GS\GsV3\JPEG.cpp
//WINEMUV3\GetForegroundWindow.c
//WINEMUV3\GetWindow.c
//WINEMUV3\WinEmuH\CreateWindowEx.c
//GS\GsV3\DispDmap.cpp
//GS\GsV3\GSERVICE.cpp
//GS\GsV3\GSERVICE.cpp
//IPSS\Ipssrun3\Touch.cpp
//IPSS\ipssrunV3\Ipssapi.cpp
//RUNV3\ForOmron\ForOmron.cpp
//RUNV3\Run\Child.cpp
//WINEMUV3\DestroyWindow.c
//WINEMUV3\GetClientRect.c
//WINEMUV3\GetParent.c
//WINEMUV3\GetSystemMetrics.c
//WINEMUV3\GetWindow.c
//WINEMUV3\GetWindowRect.c
//WINEMUV3\SetWindowPos.c
//WINEMUV3\ShowWindow.c
//WINEMUV3\WinEmuH\CreateWindowEx.c
//WINEMUV3\WinEmuH\CreateWindowEx.c
//WINEMUV3\WinEmuH\CtrlWindow.c
//WINEMUV3\WinEmuH\MessageBoxW.c
//WINEMUV3\WinEmuH\TrackPopupMenu.c
error_code win_get_dev_status(WIN_DEV_STATUS *ret_dev_status, WIN_DEV_ID windev)
{
	return SUCCESS;
}

//GS\GsV3\DispDmap.cpp
//GS\GsV3\GSARC.cpp
//GS\GsV3\Gsdrwcap.cpp
//GS\GsV3\GSERVICE.cpp
//GS\GsV3\GSLINE.cpp
//GS\GsV3\GSOVAL.cpp
//GS\GsV3\GSPIE.cpp
//GS\GsV3\GSPOLY.cpp
//GS\GsV3\GSRECT.cp
error_code win_lock_region(
						WIN_ID win, 
						GFX_POS x, 
						GFX_POS y, 
						GFX_DIMEN width,
						GFX_DIMEN height)
{
	return SUCCESS;
}						

//WINEMUV3\MoveWindow.c
//WINEMUV3\SetWindowPos.c
//WINEMUV3\WinEmuH\CtrlWindow.c
//WINEMUV3\WinEmuH\MessageBoxW.c
error_code win_move_win(WIN_ID win, GFX_POS x, GFX_POS y)
{
	return SUCCESS;
}	

//WinEmuH\CreateWindowEx.c
error_code win_open_dev(
						WIN_DEV_ID *ret_windev, 
						GFX_DEV_ID *ret_gfxdev,
						WIN_ID *ret_root, 
						const char *device_name, 
						MSG_MBOX_ID mbox)
{
	return SUCCESS;
}

//WinEmuH\CreateWindowEx.c
error_code win_open_inpdev(
						INP_DEV_ID *ret_inpdev, 
						WIN_DEV_ID windev,
						const char *device_name)
{
	return SUCCESS;
}						

//WINEMUV3\ShowWindow.c
//WINEMUV3\UpdateWindow.c
error_code win_reparent_win(
						WIN_ID win, 
						WIN_ID new_parent_win, 
						GFX_POS new_x,
						GFX_POS new_y, 
						WIN_PLACEMENT placement, ...)
{
	return SUCCESS;
}

//WINEMUV3\SetWindowPos.c
error_code win_resize_win(WIN_ID win, GFX_DIMEN width, GFX_DIMEN height)
{
	return SUCCESS;
}

//WINEMUV3\GetForegroundWindow.c
//WINEMUV3\SetWindowPos.c
//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code win_restack_win(WIN_ID win, WIN_PLACEMENT placement,...)
{
	return SUCCESS;
}

//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code win_set_callback(WIN_ID win, WIN_CALLBACK callback, void *user_data)
{
	return SUCCESS;
}

//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code win_set_cmap(WIN_ID win, WIN_CMAP_ID cmap)
{
	return SUCCESS;
}

//GS\GsV3\DispDmap.cpp
error_code win_set_color_match(WIN_CMAP_ID cmap, WIN_CMATCH method)
{
	return SUCCESS;
}

//GS\GsV3\GSGRPHCS.cpp
error_code win_set_drw_area(
						WIN_ID win, 
						GFX_POS x, 
						GFX_POS y, 
						GFX_DIMEN width,
						GFX_DIMEN height)
{
	return SUCCESS;
}

//GS\GsV3\DispDmap.cpp
//GS\GsV3\GSERVICE.cpp
//WINEMUV3\DestroyWindow.c
error_code win_set_drw_context(WIN_ID win, DRW_CONTEXT_ID context)
{
	return SUCCESS;
}

//RUNV3\Run\Child.cpp
//WINEMUV3\GetForegroundWindow.c
//WINEMUV3\WinEmuH\CreateWindowEx.c
//WINEMUV3\WinEmuH\MessageBoxW.c
//WINEMUV3\WinEmuH\TrackPopupMenu.c
error_code win_set_focus(WIN_ID win)
{
	return SUCCESS;
}

//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code win_set_msg_mask(WIN_ID win, u_int32 mask)
{
	return SUCCESS;
}

//WINEMUV3\ShowWindow.c
//WinEmuH\CreateWindowEx.c
error_code win_set_state(WIN_ID win, BOOLEAN active)
{
	return SUCCESS;
}

//GS\GsV3\GSERVICE.cpp
error_code win_set_txt_context(WIN_ID win, TXT_CONTEXT_ID context)
{
	return SUCCESS;
}

//GS\GsV3\DispDmap.cpp
//GS\GsV3\GSARC.cpp
//GS\GsV3\Gsdrwcap.cpp
//GS\GsV3\GSERVICE.cpp
//GS\GsV3\GSLINE.cpp
//GS\GsV3\GSOVAL.cpp
//GS\GsV3\GSPIE.cpp
//GS\GsV3\GSPOLY.cpp
//GS\GsV3\GSRECT.cpp
//GS\GsV3\GSRRECT.cpp
error_code win_unlock_region(WIN_ID win)
{
	return SUCCESS;
}

//GS\GsV3\ucmfont.cpp
//WINEMUV3\ucmfont.c
error_code txt_create_font(TXT_FONT **ret_font, u_int32 shade, u_int8 num_ranges)
{
	return SUCCESS;
}

//GS\GsV3\ucmfont.cpp
//WINEMUV3\ucmfont.c
error_code txt_destroy_font(TXT_FONT *font)
{
	return SUCCESS;
}

//GS\GsV3\GSFONT.cpp
error_code txt_get_context(
						TXT_CONTEXT_PARAMS *ret_context_params,
						TXT_CONTEXT_ID context)
{
	return SUCCESS;
}

//Cproc\common\commsg.cpp
//WINEMUV3\DestroyWindow.c
error_code msg_close_mbox(MSG_MBOX_ID mbox)
{
	return SUCCESS;
}

//Cproc\common\commsg.cpp
//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code msg_create_mbox(
						MSG_MBOX_ID *ret_mbox, 
						const char *mbox_name,
						u_int32 num_entries, 
						size_t entry_size, 
						u_int32 color)
{
	return SUCCESS;
}

//WINEMUV3\DestroyWindow.c
error_code msg_flush(MSG_MBOX_ID mbox, u_int32 mask)
{
	return SUCCESS;
}

//RUNV3\Run\Child.cpp
//RUNV3\Run\FrameWndProc.cpp
error_code msg_get_mbox_status(MSG_MBOX_STATUS *ret_mbox_status, MSG_MBOX_ID mbox)
{
	return SUCCESS;
}

//Cproc\common\commsg.cpp
error_code msg_open_mbox(
						MSG_MBOX_ID *ret_mbox, 
						const char *mbox_name,
						size_t *entry_size)
{
	return SUCCESS;
}

//WINEMUV3\PeekMessageW.c
error_code msg_peek(
						MSG_MBOX_ID mbox, 
						void *msg, 
						u_int32 mask,
						MSG_BLOCK_TYPE block_type)
{
	return SUCCESS;
}

//Cproc\common\commsg.cpp
//WINEMUV3\PeekMessageW.c
//WINEMUV3\WinEmuH\GetMessageW.c
error_code msg_read(MSG_MBOX_ID mbox, void *msg, u_int32 mask, MSG_BLOCK_TYPE block_type)
{
	return SUCCESS;
}

//WINEMUV3\RegisterClass.c
//WinEmuH\CreateWindowEx.c
//WinEmuH\GetMessageW.c
error_code msg_send_sig(MSG_MBOX_ID mbox, u_int32 mask, signal_code signal)
{
	return SUCCESS;
}

//Cproc\common\commsg.cpp
//WINEMUV3\PostMessageW.c
//WINEMUV3\SendMessageW.c
error_code msg_write(
						MSG_MBOX_ID mbox, 
						const void *msg, 
						MSG_BLOCK_TYPE block_type,
						MSG_PLACEMENT placement)
{
	return SUCCESS;
}

//WINEMUV3\WinEmuH\GetMessageW.c
//WINEMUV3\SendMessageW.c
error_code r13_msg_dispatch(const void *msg)
{
	return SUCCESS;
}

//WINEMUV3\RegisterClass.c
error_code maui_init(void)
{
	return SUCCESS;
}

//WINEMUV3\DestroyWindow.c
error_code maui_term(void)
{
	return SUCCESS;
}

//GS\GsV3\GSERVICE.cpp
error_code gfx_alloc_mem(
						GFX_DEV_ID gfxdev, 
						size_t *size, 
						void **mem_ptr,
						u_int32 color)
{
	return SUCCESS;
}

//RUNV3\Run\RunView.cpp
error_code gfx_close_dev(GFX_DEV_ID gfxdev)
{
	return SUCCESS;
}

//GS\GsV3\BMP.cpp
//GS\GsV3\GSBITMAP.cpp
//GS\GsV3\GSERVICE.cpp
//GS\GsV3\JPEG.cpp
//GS\GsV3\ucmfont.cpp
//IPSS\ipssrunV3\IPSSContents.cpp
//WINEMUV3\WinEmuH\CreateWindowEx.c
//WINEMUV3\ucmfont.c
error_code gfx_create_dmap(GFX_DMAP **ret_dmap, u_int32 dmap_shade)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
error_code gfx_create_vport(
							GFX_VPORT_ID *ret_vport, 
							GFX_DEV_ID gfxdev, 
							GFX_POS x,
							GFX_POS y, 
							GFX_DIMEN width, 
							GFX_DIMEN height, 
							GFX_VPORT_PLACEMENT placement, ...)
{
	return SUCCESS;
}

//C:\MWOS\PROJECTS\APT_SH4\GS\GsV3\GSERVICE.cpp
error_code gfx_dealloc_mem(
							GFX_DEV_ID gfxdev, 
							size_t size, 
							void *mem_ptr,
							u_int32 color)
{
	return SUCCESS;
}

//GS\GsV3\BMP.cpp
//GS\GsV3\GSBITMAP.cpp
//GS\GsV3\GSBITMAP.cpp
//GS\GsV3\GSERVICE.cpp
//GS\GsV3\JPEG.cpp
//GS\GsV3\ucmfont.cpp
//GS\GsV3\ucmfont.cpp
//IPSS\ipssrunV3\IPSSContents.cpp
//WINEMUV3\WinEmuH\CreateWindowEx.c
//WINEMUV3\DestroyWindow.c
//WINEMUV3\ucmfont.c
error_code gfx_destroy_dmap(GFX_DMAP *dmap)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
error_code gfx_destroy_vport(GFX_VPORT_ID vport)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
//GS\GsV3\GSERVICE.cpp
//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code gfx_get_dev_cap(const GFX_DEV_CAP **ret_dev_cap, GFX_DEV_ID gfxdev)
{
	return SUCCESS;
}

//RUNV3\Run\RunView.cpp
error_code gfx_init(void)
{
	return SUCCESS;
}

//RUNV3\ForOmron\ForOmron.cpp
//RUNV3\Run\RunView.cpp
error_code gfx_open_dev(GFX_DEV_ID *ret_gfxdev, const char *device_name)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
//GS\GsV3\GSERVICE.cpp
//GS\GsV3\JPEG.cpp
//GS\GsV3\ucmfont.cpp
//WINEMUV3\WinEmuH\CreateWindowEx.c
//WINEMUV3\ucmfont.c
error_code gfx_set_dmap_pixmem(
							GFX_DMAP *dmap, 
							GFX_PIXEL *pixmem, 
							u_int32 shade,
							size_t size)
{
	return SUCCESS;
}

//GS\GsV3\bmptodmap.cpp
//GS\GsV3\GSBITMAP.cpp
//GS\GsV3\GSERVICE.cpp
//GS\GsV3\JPEG.cpp
//GS\GsV3\ucmfont.cpp
//WINEMUV3\WinEmuH\CreateWindowEx.c
//WINEMUV3\ucmfont.c
error_code gfx_set_dmap_size(
							GFX_DMAP *dmap, 
							GFX_CM coding_method, 
							GFX_DIMEN width,
							GFX_DIMEN height)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
error_code gfx_set_vport_dmap(
							GFX_VPORT_ID vport, 
							const GFX_DMAP *dmap, 
							GFX_POS x,
							GFX_POS y)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
error_code gfx_set_vport_state(GFX_VPORT_ID vport, BOOLEAN active)
{
	return SUCCESS;
}

//RUNV3\Run\RunView.cpp
error_code gfx_term(void)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
error_code gfx_update_display(GFX_DEV_ID gfxdev, BOOLEAN sync)
{
	return SUCCESS;
}

//RUNV3\ForOmron\ForOmron.cpp
//RUNV3\Run\RunView.cpp
/*static error_code open_gfx_dev(GFX_DEV_ID *ret_gfxdev)
{
    return SUCCESS;
}*/

//GS\GsV3\DispDmap.cpp
//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code drw_create_context(DRW_CONTEXT_ID *ret_context, GFX_DEV_ID gfxdev)
{
    return SUCCESS;
}

//GS\GsV3\DRWCIRC.cpp
error_code drw_ellipse(
					DRW_CONTEXT_ID context, 
					GFX_POS x, 
					GFX_POS y, 
					GFX_DIMEN xradius,
					GFX_DIMEN yradius)
{
    return SUCCESS;
}

//GS\GsV3\DRWRECT.cpp
short drw_rectangle2(
					DRW_CONTEXT_ID context, 
					GFX_POS x, 
					GFX_POS y,
		  			GFX_DIMEN width, 
					GFX_DIMEN height)
{
	return SUCCESS;
}

//GS\GsV3\Gsdrwcap.cpp
error_code drw_set_context_cpymix(DRW_CONTEXT_ID context, BLT_MIX mixmode)
{
	return SUCCESS;
}

//GS\GsV3\GSERVICE.cpp
error_code drw_set_context_dst(BLT_CONTEXT_ID context, const GFX_DMAP *dstdmap)
{
	return SUCCESS;
}

//GS\GsV3\Gsdrwcap.cpp
error_code drw_set_context_expmix(DRW_CONTEXT_ID context, BLT_MIX mixmode)
{
	return SUCCESS;
}

//GS\GsV3\Gsdrwcap.cpp
error_code drw_set_context_trans(DRW_CONTEXT_ID context, GFX_PIXEL transpixel)
{
	return SUCCESS;
}

//GS\GsV3\GSERVICE.cpp
//RUNV3\ForOmron\ForOmron.cpp
//RUNV3\Run\RunView.cpp
//WINEMUV3\WinEmuH\CreateWindowEx.c
error_code cdb_get_ddr(CDB_TYPE type, u_int32 num, char *name, char *param)
{
	return SUCCESS;
}

//RUNV3\Run\RunView.cpp
error_code cdb_init(void)
{
	return SUCCESS;
}

//RUNV3\Run\RunView.cpp
error_code cdb_term(void)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
//GS\GsV3\misc.cpp
error_code blt_copy_block(
						BLT_CONTEXT_ID context, 
						GFX_POS dstx, 
						GFX_POS dsty,
						GFX_POS srcx, 
						GFX_POS srcy, 
						GFX_DIMEN width, 
						GFX_DIMEN height)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
error_code blt_create_context(BLT_CONTEXT_ID *ret_context, GFX_DEV_ID gfxdev)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
error_code blt_destroy_context(BLT_CONTEXT_ID context)
{
	return SUCCESS;
}

//GS\GsV3\misc.cpp
error_code blt_draw_vline(
						BLT_CONTEXT_ID context, 
						GFX_POS dstx, 
						GFX_POS dsty,
						GFX_DIMEN height)
{
	return SUCCESS;
}

//RUNV3\Run\RunView.cpp
error_code blt_init(void)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
error_code blt_set_context_dst(BLT_CONTEXT_ID context, const GFX_DMAP *dstdmap)
{
	return SUCCESS;
}

//GS\GsV3\GSBITMAP.cpp
error_code blt_set_context_src(BLT_CONTEXT_ID context, const GFX_DMAP *srcdmap)
{
	return SUCCESS;
}

//RUNV3\Run\RunView.cpp
error_code blt_term(void)
{
	return SUCCESS;
}

error_code win_get_win_status(WIN_STATUS *ret_win_status, WIN_ID win)
{
	return SUCCESS;
}

error_code msg_init(void)
{
	return SUCCESS;
}
