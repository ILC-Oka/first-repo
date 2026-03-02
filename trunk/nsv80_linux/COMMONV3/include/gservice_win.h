#ifndef __GSERVICE_H__
#define __GSERVICE_H__

/////////////////////////////////////////////////////////////////////////////
// Import GenifaService
extern "C" __declspec(dllimport) short	key_event(AGSWINDOW_SYS *agsGS, short mode, event *pev);
extern "C" __declspec(dllimport) short	init_ags(short all);
extern "C" __declspec(dllimport) void	end_ags();
extern "C" __declspec(dllimport) void	GenifaGetDC();
extern "C" __declspec(dllimport) void	GenifaReleaseDC();


extern "C" __declspec(dllimport) void	pen_color(AGSWINDOW_SYS *agsGS, short color);
extern "C" __declspec(dllimport) void	pen_size(AGSWINDOW_SYS *agsGS, short x, short y);

extern "C" __declspec(dllimport) void	move_to(AGSWINDOW_SYS *agsGS, short x,short y);
extern "C" __declspec(dllimport) void	line_to(AGSWINDOW_SYS *agsGS, short x,short y);
extern "C" __declspec(dllimport) void	draw_arc(AGSWINDOW_SYS *agsGS, struct _rect *sRect,short start_angle,short end_angle,short line_color,short mode);

extern "C" __declspec(dllimport) void	draw_oval(AGSWINDOW_SYS *agsGS, struct _rect *r,short lnecol,short fcol,short bcol,short pat_num,short mode);
extern "C" __declspec(dllimport) void	draw_rect(AGSWINDOW_SYS *agsGS, struct _rect *r,short lnecol,short fcol,short bcol,short pat_num,short mode);
extern "C" __declspec(dllimport) void draw_rrect(AGSWINDOW_SYS *agsGS, rect *sRect, short major_axis, short minor_axis, short lnecol,short fcol,short bcol,short pat_num,short mode);
extern "C" __declspec(dllimport) void draw_crect(AGSWINDOW_SYS *agsGS, rect *sRect, short major_axis, short minor_axis, short lnecol,short fcol,short bcol,short pat_num,short mode);

extern "C" __declspec(dllimport) void	draw_jbstring(AGSWINDOW_SYS *agsGS, char *string,short zm);
extern "C" __declspec(dllimport) void	draw_jbstring_unicode(AGSWINDOW_SYS *agsGS, LPTSTR string,short zm);
extern "C" __declspec(dllimport) void	draw_jszstring(AGSWINDOW_SYS *agsGS, char *string,short size);
extern "C" __declspec(dllimport) short string_width_sz(AGSWINDOW_SYS *agsGS, char *pszString, short size);

extern "C" __declspec(dllimport) void	offset_poly(struct _poly *pl,int x, int y);
extern "C" __declspec(dllimport) void	draw_poly(AGSWINDOW_SYS *agsGS, struct _poly *pl,short lnecol,short fcol,short bcol,short pat_num,short mode);

extern "C" __declspec(dllimport) void   ags_fill(AGSWINDOW_SYS *agsGS, short x,short y,short color);
extern "C" __declspec(dllimport) void   ags_fillp(AGSWINDOW_SYS *agsGS, short x,short y,short fcolor,short bcolor,short pattern);
extern "C" __declspec(dllimport) void	set_pixel(AGSWINDOW_SYS *agsGS, short x,short y);
extern "C" __declspec(dllimport) short	get_pixel(AGSWINDOW_SYS *agsGS, short x,short y);
extern "C" __declspec(dllimport) void	erase_screen(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) BOOL GenifaGetClientRect(AGSWINDOW_SYS *agsGS, LPRECT lprectRect);
extern "C" __declspec(dllimport) void drawing_mode(AGSWINDOW_SYS *agsGS, short sMode);
extern "C" __declspec(dllimport) short push_graphics(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) short pop_graphics(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) BOOL IsGenifaAlive(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) BOOL IsGenifaExit(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) BOOL IsRepaint(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) void ResetRepaint(AGSWINDOW_SYS *agsGS);
//extern "C" __declspec(dllimport) agswindow *GetCurrentAgsData();
extern "C" __declspec(dllimport) void *GetCurrentUserData(AGSWINDOW_SYS *agsGS);
//extern "C" __declspec(dllimport) AGSWINDOW_SYS *GetCurrentAgsSysData();
extern "C" __declspec(dllimport) void SetCurrentUserData(AGSWINDOW_SYS *agsGS, void *pv);

extern "C" __declspec(dllimport) void dup_rect(rect *sr, rect *dr);
extern "C" __declspec(dllimport) short equal_rect(rect *sr, rect *dr);
extern "C" __declspec(dllimport) short incept_rect(rect *s1, rect *s2, rect *d);
extern "C" __declspec(dllimport) short point_in_rect(point *p, rect *r);
extern "C" __declspec(dllimport) void offset_rect(rect *r, short dx, short dy);
extern "C" __declspec(dllimport) void offset_pt(point *r, short dx, short dy);
extern "C" __declspec(dllimport) void map_pt(point *pt, rect *from, rect *to);
extern "C" __declspec(dllimport) void map_rect(rect *r, rect *src, rect *dest);
extern "C" __declspec(dllimport) void map_poly(struct _poly *pl,struct _rect *src, struct _rect *dest);
extern "C" __declspec(dllimport) void set_pt(point *pt, short x, short y);
extern "C" __declspec(dllimport) void set_rect(struct _rect *r, short x0, short y0, short x1, short y1);
extern "C" __declspec(dllimport) void phy2vir_rect(AGSWINDOW_SYS *agsGS, rect *r);
extern "C" __declspec(dllimport) void vir2phy_rect(AGSWINDOW_SYS *agsGS, rect *r);
extern "C" __declspec(dllimport) void phy2vir_pt(AGSWINDOW_SYS *agsGS, point *p);
extern "C" __declspec(dllimport) void vir2phy_pt(AGSWINDOW_SYS *agsGS, point *p);
extern "C" __declspec(dllimport) void union_rect(rect *s1,rect *s2, rect *d);
extern "C" __declspec(dllimport) short shift_rect(rect *dstR,short dx,short dy,rect *oR,rect *pR);
extern "C" __declspec(dllimport) short define_pattern(short pattern, char *pat);
extern "C" __declspec(dllimport) void pen_dash(AGSWINDOW_SYS *agsGS, short n);
extern "C" __declspec(dllimport) void pen_dash_win(AGSWINDOW_SYS *agsGS, short n);
extern "C" __declspec(dllimport) void SetPatternMode(AGSWINDOW_SYS *agsGS, short sMode);
extern "C" __declspec(dllimport) void SetPenDashMode(AGSWINDOW_SYS *agsGS, short sMode);
extern "C" __declspec(dllimport) void back_color(AGSWINDOW_SYS *agsGS, short color);
extern "C" __declspec(dllimport) void draw_pie(AGSWINDOW_SYS *agsGS, struct _rect *sRect, short start_angle, short end_angle, short lneco, short fcol,short bcol,short pat_num,short mode);
extern "C" __declspec(dllimport) void ags_bezier(AGSWINDOW_SYS *agsGS, struct _poly *pl);
extern "C" __declspec(dllimport) void clip_rect(AGSWINDOW_SYS *agsGS, rect *prClip);
extern "C" __declspec(dllimport) void offset_local(AGSWINDOW_SYS *agsGS, point *p);
extern "C" __declspec(dllimport) void virtual_rect(AGSWINDOW_SYS *agsGS, rect *r);
extern "C" __declspec(dllimport) void set_virtual(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) void set_local(AGSWINDOW_SYS *agsGS);
//extern "C" __declspec(dllimport) void begin_paint(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) AGSWINDOW_SYS * begin_paint(HWND hMDIwnd, HINSTANCE hInst, LPSTR strName);
extern "C" __declspec(dllimport) void end_paint(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) AGSWINDOW_SYS * begin_paint2(HWND hMDIwnd, HINSTANCE hInst, LPSTR strName, HDC hOrgDC);
extern "C" __declspec(dllimport) void end_paint2(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) short load_font(AGSWINDOW_SYS *agsGS, char *pszName);
extern "C" __declspec(dllimport) void release_font(AGSWINDOW_SYS *agsGS, short font_num);
extern "C" __declspec(dllimport) short set_font(AGSWINDOW_SYS *agsGS, short font_num);
extern "C" __declspec(dllimport) void set_jfont(AGSWINDOW_SYS *agsGS, short sMode);
extern "C" __declspec(dllimport) void textmode(AGSWINDOW_SYS *agsGS, short sMode);
extern "C" __declspec(dllimport) void draw_string(AGSWINDOW_SYS *agsGS, char *pString);
extern "C" __declspec(dllimport) void draw_jstring(AGSWINDOW_SYS *agsGS, char *pString);
extern "C" __declspec(dllimport) void draw_stringf(AGSWINDOW_SYS *agsGS, char *tmpl, ... );
extern "C" __declspec(dllimport) void draw_char(AGSWINDOW_SYS *agsGS, char c);
extern "C" __declspec(dllimport) void textalign(AGSWINDOW_SYS *agsGS, short sMode);
extern "C" __declspec(dllimport) short query_event(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) short peek_event(AGSWINDOW_SYS *agsGS, event *pev);
extern "C" __declspec(dllimport) void SetMousePosition(AGSWINDOW_SYS *agsGS, short sIndex, event *pev);
extern "C" __declspec(dllimport) short push_event(AGSWINDOW_SYS *agsGS, event *pev);
extern "C" __declspec(dllimport) short flush_events(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) void query_cursor(AGSWINDOW_SYS *agsGS, short *x, short *y, short *level, short *button);
extern "C" __declspec(dllimport) short string_width(AGSWINDOW_SYS *agsGS, char *pszString);
extern "C" __declspec(dllimport) short char_width(AGSWINDOW_SYS *agsGS, char c);
extern "C" __declspec(dllimport) short char_height(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) void begin_path(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) void end_path(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) short WriteBmpPhy(AGSWINDOW_SYS *agsGS, rect *r, char *p);
extern "C" __declspec(dllimport) short WriteBmpVir(AGSWINDOW_SYS *agsGS, rect *r, char *p);
extern "C" __declspec(dllimport) short WriteBmpVir2(AGSWINDOW_SYS *agsGS, rect *r, char *p);
extern "C" __declspec(dllimport) short ReadBmp(AGSWINDOW_SYS *agsGS, rect *r, char *p);
extern "C" __declspec(dllimport) unsigned long BmpSize(AGSWINDOW_SYS *agsGS, rect *r);
extern "C" __declspec(dllimport) unsigned long BmpSizeRECT(AGSWINDOW_SYS *agsGS, RECT *r);
extern "C" __declspec(dllimport) short GetBitMapFilePhy(AGSWINDOW_SYS *agsGS, char *fname, rect *r);
extern "C" __declspec(dllimport) short GetBitMapFileVir(AGSWINDOW_SYS *agsGS, char *fname, rect *r);
extern "C" __declspec(dllimport) short GetBitMapFileVir2(AGSWINDOW_SYS *agsGS, char *fname, rect *r);
extern "C" __declspec(dllimport) short PutBitMapFile(AGSWINDOW_SYS *agsGS, char *fname, rect *r);
extern "C" __declspec(dllimport) void MakeColorRGB(WORD nColor, WORD nRed, WORD nGreen, WORD nBlue);
extern "C" __declspec(dllimport) short Send2ClipboardBmp(AGSWINDOW_SYS *agsGS, rect *r);
extern "C" __declspec(dllimport) short Receive2ClipboardBmp(AGSWINDOW_SYS *agsGS, rect *r, char *p);
extern "C" __declspec(dllimport) void SetColorRGB(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllimport) void get_window(AGSWINDOW_SYS *agsGS, agswindow **cw);
extern "C" __declspec(dllimport) void close_image_file(AGSWINDOW_SYS *agsGS, image_fd *fp);
extern "C" __declspec(dllimport) short get_image_file(AGSWINDOW_SYS *agsGS, rect *r, image_fd *fp, short index);
extern "C" __declspec(dllimport) short put_image_file(AGSWINDOW_SYS *agsGS, rect *r, image_fd *fp, short index);
extern "C" __declspec(dllimport) image_fd *open_image_file(AGSWINDOW_SYS *agsGS, char *fname, short mode);
extern "C" __declspec(dllimport) image_fd *create_image_file(AGSWINDOW_SYS *agsGS, char *fname, short index);
extern "C" __declspec(dllimport) void compress_image_file(AGSWINDOW_SYS *agsGS, image_fd *ifd);
extern "C" __declspec(dllimport) void pen_join(AGSWINDOW_SYS *agsGS, short mode);
extern "C" __declspec(dllimport) void wait_event();
extern "C" __declspec(dllimport) void Restart_event();
extern "C" __declspec(dllimport) void ags_error(AGSWINDOW_SYS *agsGS, DWORD wErrNum);
extern "C" __declspec(dllimport) short load_font_n(AGSWINDOW_SYS *agsGS, char *pszName, short id);


extern "C" __declspec(dllimport) frame_fd *ged_open_frame ( char  *tag_fname );
extern "C" __declspec(dllimport) void ged_close_frame ( frame_fd  *tfd, short sw );
extern "C" __declspec(dllimport) rect *ged_getrect_frame ( frame_fd  *tfd,  char  *name );
extern "C" __declspec(dllimport) short ged_findfirst_frame ( point pt, frame_fd  *tfd,  frame_data  *the_node );
extern "C" __declspec(dllimport) short ged_findnext_frame ( frame_fd  *tfd, frame_data  *the_node );
extern "C" __declspec(dllimport) short ged_add_frame ( frame_fd  *tfd,  frame_data  *data_node );
extern "C" __declspec(dllimport) short ged_del_frame ( frame_fd  *tfd, char *name );

extern "C" __declspec(dllimport) int ged_disp_ife ( ife_fd  *ifd, char *name, rect *r );
extern "C" __declspec(dllimport) void ged_close_ife ( ife_fd	*ifd );
extern "C" __declspec(dllimport) short ged_getinfo_ife ( ife_fd *ifd, char *name, ife_data *the_node, rect *r );
extern "C" __declspec(dllimport) ife_fd *ged_open_ife ( char *ife_fname );
//----- Add  by K. Hara (Feb.05.'98) -----
extern "C" __declspec(dllimport) short ged_getinfo_ife_2 ( AGSWINDOW_SYS *agsSys, ife_fd *ifd, const char *name, ife_data_2 *the_node, rect *r );
//----- Add  by K. Hara (Feb.05.'98) -----
extern "C" __declspec(dllimport) short init_edit(AGSWINDOW_SYS *agsSys);
extern "C" __declspec(dllimport) short end_edit(AGSWINDOW_SYS *agsSys);
extern "C" __declspec(dllimport) short load_dwg(AGSWINDOW_SYS *agsSys, char *filename);
extern "C" __declspec(dllimport) void disp_dwg(AGSWINDOW_SYS *agsGS, rect *r);

//----- Add  by K. Hara (Feb.05.'98) -----
//#ifndef _WIN32_WCE
extern "C" __declspec(dllimport) vect_fd *ged_open_vect(char *fname, short write_mode);
extern "C" __declspec(dllimport) vect_fd *ged_create_vect(AGSWINDOW_SYS *agsSys, char *fname,short max_index);
extern "C" __declspec(dllimport) int ged_close_vect(vect_fd *vfd);
extern "C" __declspec(dllimport) int ged_get_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index, rect *oR);
extern "C" __declspec(dllexport) int ged_get_disp_item2(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index, rect *oR, rect *nR);
extern "C" __declspec(dllimport) int ged_map_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, rect sR, rect dR);
extern "C" __declspec(dllimport) unsigned short ged_put_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index);
extern "C" __declspec(dllimport) int ged_draw_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, rect *oR);
extern "C" __declspec(dllimport) void ged_free_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list);
//#endif
//----- Add  by K. Hara (Feb.05.'98) -----

extern "C" __declspec(dllimport) char *GetGenifaVersion(void);

extern "C" __declspec(dllimport) void ags_getplane(short pln, short ymax, char *p);
extern "C" __declspec(dllimport) void ags_putplane(short pln, short ymax, char *p);
extern "C" __declspec(dllimport) void define_dash(short num, char *pat);
extern "C" __declspec(dllimport) void set_pal(short mode);
extern "C" __declspec(dllimport) void pop_color();
extern "C" __declspec(dllimport) void push_color();
extern "C" __declspec(dllimport) void set_display(short mode);
extern "C" __declspec(dllimport) void ags_move_rect(rect *r, short *dx, short *dy, short button);
extern "C" __declspec(dllimport) rect *ags_str_basic(short type, rect*inR, short constraint, short *x_flipped, short y_flipped, short button);
extern "C" __declspec(dllimport) void clear_text(short mode);
extern "C" __declspec(dllimport) void cursor_map(rect *r, short cursor);
extern "C" __declspec(dllimport) void define_cursor(short cursor_number, short hotx, short hoty, short *maps);
extern "C" __declspec(dllimport) void hide_cursor();
extern "C" __declspec(dllimport) void show_cursor();
extern "C" __declspec(dllimport) void move_cursor(short x, short y);
extern "C" __declspec(dllimport) void protect_off();
extern "C" __declspec(dllimport) void protect_rect(rect *r);
extern "C" __declspec(dllimport) void set_def_cursor(short cursor_num);
extern "C" __declspec(dllimport) void limit_mouse(rect *r);
extern "C" __declspec(dllimport) void scale_mouse(short x, short y);
extern "C" __declspec(dllimport) short start_mouse();
extern "C" __declspec(dllimport) void stop_mouse();
extern "C" __declspec(dllimport) short start_event();
extern "C" __declspec(dllimport) void stop_event();
extern "C" __declspec(dllimport) short check_key(struct menu *m, char n);
extern "C" __declspec(dllimport) void dialog(struct dialog_box *d, char *title);
extern "C" __declspec(dllimport) short input_jstring(short y, short x, char *buf, short n);
extern "C" __declspec(dllimport) void menu_bar(struct menu *md);
extern "C" __declspec(dllimport) void menu_pop_up(struct menu *md, short x, short y);
extern "C" __declspec(dllimport) void menu_bar(struct menu *md);
extern "C" __declspec(dllimport) void SetColorMode(AGSWINDOW_SYS *agsSys, short sMode);
extern "C" __declspec(dllimport) LPSTR GetWindowFunctionName(AGSWINDOW_SYS *agsSys);

extern "C" __declspec(dllimport) short ChangeFontParam(AGSWINDOW_SYS *agsSys, short sNum, WORD nPropX, WORD nPropY);
extern "C" __declspec(dllimport) void GenEditBackFlg(short nMode);
//extern "C" __declspec(dllimport) AGSWINDOW_SYS *GetCurrentAgsSysDataHwnd(AGSWINDOW_SYS *agsSys, HWND hWnd);
extern "C" __declspec(dllimport) void SetOnRepaint(AGSWINDOW_SYS *agsSys);
extern "C" __declspec(dllimport) void ResetOnRepaint(AGSWINDOW_SYS *agsSys);
extern "C" __declspec(dllimport) void SetMouseState(AGSWINDOW_SYS *agsSys, event *pev);
extern "C" __declspec(dllimport) short ChangeSystemFont(AGSWINDOW_SYS *agsSys, char *pszName);
extern "C" __declspec(dllimport) void line_toA(AGSWINDOW_SYS *agsSys, short nX, short nY);
extern "C" __declspec(dllimport) DWORD query_error(AGSWINDOW_SYS *agsSys);
extern "C" __declspec(dllimport) DWORD set_error(AGSWINDOW_SYS *agsSys, DWORD nNewErr);
extern "C" __declspec(dllimport) DWORD set_genedit_error(AGSWINDOW_SYS *agsSys, DWORD nNewErr);
extern "C" __declspec(dllimport) DWORD query_genedit_error(AGSWINDOW_SYS *agsSys);
extern "C" __declspec(dllimport) long image_size(AGSWINDOW_SYS *agsSys, rect *ir);
extern "C" __declspec(dllimport) void read_image(AGSWINDOW_SYS *agsSys, rect *ir, image *i);
extern "C" __declspec(dllimport) void write_image(AGSWINDOW_SYS *agsSys, rect *ir, image *i);
extern "C" __declspec(dllimport) void Client2GenifaPt(AGSWINDOW_SYS *agsSys, POINT *pptClient, point *pptGen);

extern "C" __declspec(dllimport) struct g_font *gfl_search_name( AGSWINDOW_SYS *agsSys, char *fntname );
extern "C" __declspec(dllimport) struct g_font *gfl_search_number( AGSWINDOW_SYS *agsSys, short num );
extern "C" __declspec(dllimport) struct g_font *gfl_add( AGSWINDOW_SYS *agsSys, char *fntname );

extern "C" __declspec(dllexport) short char_width_unicode(AGSWINDOW_SYS *agsGS, TCHAR tc);
extern "C" __declspec(dllexport) void draw_char_unicode(AGSWINDOW_SYS *agsGS, TCHAR tc);
extern "C" __declspec(dllexport) void draw_jstring_unicode(AGSWINDOW_SYS *agsGS, LPTSTR pString);
extern "C" __declspec(dllexport) void draw_string_unicode(AGSWINDOW_SYS *agsGS, LPTSTR pString);
extern "C" __declspec(dllexport) short load_font_unicode(AGSWINDOW_SYS *agsGS, LPTSTR pszName);
extern "C" __declspec(dllexport) short string_width_unicode(AGSWINDOW_SYS *agsGS, LPTSTR pszString);
extern "C" __declspec(dllexport) short PutBitMapFile_unicode(AGSWINDOW_SYS *agsGS, 	LPTSTR fname, rect *r);
extern "C" __declspec(dllexport) short GetBitMapFileVir2_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fname, rect *r);
extern "C" __declspec(dllexport) short GetBitMapFileVir2Transparent_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fname, rect *r, COLORREF colorTransparent);
extern "C" __declspec(dllexport) struct g_font *gfl_search_name_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fntname );
extern "C" __declspec(dllexport) struct g_font *gfl_add_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fntname );
extern "C" __declspec(dllexport) void	draw_jszstring_unicode(AGSWINDOW_SYS *agsGS, LPTSTR string,short size);
extern "C" __declspec(dllexport) short string_width_sz_unicode(AGSWINDOW_SYS *agsGS, LPTSTR pszString, short size);
extern "C" __declspec(dllexport) short GetBitMapFilePhy_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fname, rect *r);
extern "C" __declspec(dllexport) short GetBitMapFileVir_unicode(AGSWINDOW_SYS *agsGS,LPTSTR fname, rect *r);
extern "C" __declspec(dllexport) short GetBitMapFile_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fname, rect *r, short mode);
extern "C" __declspec(dllexport) image_fd *create_image_file_unicode(AGSWINDOW_SYS *agsGS,LPTSTR fname, short index);
extern "C" __declspec(dllexport) short load_font_n_unicode(AGSWINDOW_SYS *agsGS,LPTSTR pszName, short id);
extern "C" __declspec(dllexport) short ChangeSystemFont_unicode(AGSWINDOW_SYS *agsGS,LPTSTR pszName);
extern "C" __declspec(dllexport) image_fd *open_image_file_unicode(AGSWINDOW_SYS *agsGS,LPTSTR fname, short write_mode);
extern "C" __declspec(dllexport) short load_dwg_unicode(AGSWINDOW_SYS *agsSys, LPTSTR filename);
extern "C" __declspec(dllexport) ife_fd *ged_open_ife_unicode( LPTSTR ife_fname );
extern "C" __declspec(dllexport) int ged_disp_ife_unicode( AGSWINDOW_SYS *agsSys, ife_fd  *ifd, LPTSTR name, rect *r );
extern "C" __declspec(dllexport) short ged_getinfo_ife_unicode(  AGSWINDOW_SYS *agsSys, ife_fd *ifd, LPTSTR name,ife_data *the_node, rect *r );
extern "C" __declspec(dllexport) short ged_getinfo_ife_2_unicode( AGSWINDOW_SYS *agsGS, ife_fd *ifd, LPTSTR name, ife_data_2 *the_node, rect *r );
extern "C" __declspec(dllexport) frame_fd *ged_open_frame_unicode( LPTSTR  tag_fname );
extern "C" __declspec(dllexport) rect *ged_getrect_frame_unicode ( frame_fd  *tfd, LPTSTR  name );
extern "C" __declspec(dllexport) short ged_del_frame_unicode( frame_fd  *tfd, LPTSTR name );

extern "C" __declspec(dllexport) short draw_caption(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, char *szText);
extern "C" __declspec(dllexport) short draw_caption_unicode(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, LPTSTR szText);

extern "C" __declspec(dllexport) void disp_dwg_scroll(AGSWINDOW_SYS *agsSys, rect *_this, rect *clip);
extern "C" __declspec(dllexport) void begin_print(HDC hDC,rect *rDisp,rect *rPaper,point *ptPaper);	//ARI for Print
extern "C" __declspec(dllexport) void end_print(void);	//ARI for Print
extern "C" __declspec(dllexport) short draw_caption_unicode_font(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, HFONT hFont, LPTSTR szText);
extern "C" __declspec(dllexport) short draw_caption_font(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, HFONT hFont, char *szText);
extern "C" __declspec(dllexport) short GetJpegFilePhy( AGSWINDOW_SYS *agsGS, char *fname, rect *r);
extern "C" __declspec(dllexport) short GetJpegFileVir( AGSWINDOW_SYS *agsGS, char *fname, rect *r);
extern "C" __declspec(dllexport) short GetBitMapFileVir2Transparent(AGSWINDOW_SYS *agsGS, char *fname, rect *r, COLORREF colorTransparent);
extern "C" __declspec(dllexport) short GetBitMapFileTransparent(AGSWINDOW_SYS *agsGS, char *fname, rect *r, short mode, COLORREF colorTransparent);
extern "C" __declspec(dllimport) short GetBitMapFileHeader(AGSWINDOW_SYS *agsGS, char *fname, BITMAPINFOHEADER *bmdata );

extern "C" __declspec(dllexport) short draw_caption_true(AGSWINDOW_SYS *agsGS, 
									rect *r, TEXTATTRIBUTE *ta, char *szText);
extern "C" __declspec(dllexport) short draw_caption_true_unicode(AGSWINDOW_SYS *agsGS, rect *r, 
												TEXTATTRIBUTE *ta, LPTSTR szText);

// 2001-12-19	Start	H.Ishii
// 印刷中が知るために追加
extern "C" __declspec(dllexport) int is_printing(void);
// 2001-12-19	End

// NS-Designer Ver5.0 太線対応用に追加 2003.07.17
extern "C" __declspec(dllexport) void draw_Boldline(AGSWINDOW_SYS *agsGS, short nX, short nY);
extern "C" __declspec(dllexport) void draw_Boldpoly(AGSWINDOW_SYS *agsGS, point *pts);

///[NSV620] ﾓﾉｸﾛ対応 2004.11.18
///ｶﾗｰ/ﾓﾉｸﾛﾓｰﾄﾞの設定/取得関数
extern "C" __declspec(dllexport) short set_color_mode( short mode );
extern "C" __declspec(dllexport) short get_color_mode();

// 2005-03-01 [WinRun] ちらつき防止
// 本体ランから追加
extern "C" __declspec(dllexport) short GsLockDctx (AGSWINDOW_SYS *agsGS, short nOffScr, short x, short y, short w, short h);
extern "C" __declspec(dllexport) short GsUnlockDctx(AGSWINDOW_SYS *agsGS);
extern "C" __declspec(dllexport) short GsUnlockDctxBack(AGSWINDOW_SYS *agsGS);

// 2005.03.26 [WinRun] Windowsフォント ビットマップ表示
// 本体ランから追加
extern "C" __declspec(dllexport) void Set2Color(AGSWINDOW_SYS *, short, short);	// Ver4
extern "C" __declspec(dllexport) short GetMemBitMapVir2(AGSWINDOW_SYS *agsGS, void *pData, rect *r);

extern "C" __declspec(dllexport) short GetBitMapSize_unicode( WCHAR *fname, int* pnWidth, int* pnHeight );
extern "C" __declspec(dllexport) short GetBitMapSize( char *fname, int* pnWidth, int* pnHeight );
extern "C" __declspec(dllexport) short GetJpegSize_unicode( WCHAR *fname, int* pnWidth, int* pnHeight );
extern "C" __declspec(dllexport) short GetJpegSize( char *fname, int* pnWidth, int* pnHeight );

#endif