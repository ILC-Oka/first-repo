int draw_this_image (AGSWINDOW_SYS *agsSys, ife_list *temp_ptr, rect *display_rect);
//KIMURA 98/07/01 BMP部品登録 start
int draw_this_bmp (ife_list *temp_ptr, rect *display_rect);
//KIMURA 98/07/01 BMP部品登録 end
void disp_vect(AGSWINDOW_SYS *agsSys, rect *r);
int draw_this_vector (AGSWINDOW_SYS *agsSys,ife_list *temp_ptr, rect *display_rect,short version);
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
short draw_this_text ( AGSWINDOW_SYS *agsSys, ife_data_2 *data_node, rect *r );
#else //_IFE_WIN_VER
short draw_this_text ( AGSWINDOW_SYS *agsSys, ife_data  *data_node, rect *r );
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----

FILE *ife_ll_open ( char *filename,  int  MODE,  int  FILE_ID );

#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----

ife_head *ife_ll_load ( FILE *fd, unsigned short *version_no );

#else //_IFE_WIN_VER
ife_head *ife_ll_load ( FILE *fd );
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
int ife_ll_close ( ife_fd  *ptr );
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
int ife_ll_search ( char  *name, ife_head  *ptr,  ife_data_2  *node );
#else //_IFE_WIN_VER
int ife_ll_search ( char  *name, ife_head  *ptr,  ife_data  *node );
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
vect_fd *create_vect_file(AGSWINDOW_SYS *agsSys, char *fname,short max_index);
vect_fd *open_vect_file(char *fname,short write_mode);
void close_vect_file(vect_fd *vfd);
short put_vect_file(AGSWINDOW_SYS *agsSys, disp_item *list,vect_fd *vfd,unsigned short index);
long count_vect_size(disp_item *item);
long count_vect_sub(disp_item *item);
short get_vect_file(AGSWINDOW_SYS *agsGS, disp_item *list,vect_fd *vfd,unsigned short index,rect *oR);
short get_vect_file_info(AGSWINDOW_SYS *agsGS, vect_fd *vfd,unsigned short index,rect *oR);
void draw_items(AGSWINDOW_SYS *agsSys, disp_item *item);
void try_cur_path( char *fpath );

short init_edit(AGSWINDOW_SYS *agsSys);
short end_edit(void);
short load_dwg(char *filename);
void disp_dwg(AGSWINDOW_SYS *agsGS, rect *_this);

void dwg_error(AGSWINDOW_SYS *agsSys, short code);
void de_link(disp_item  *_this);
void clear_poly_pts(AGSWINDOW_SYS *agsSys);
void try_env_path(char *fpath);
void try_cur_path(char *fpath);	// for V1.02 1993.07.18 T.Kobayakawa
void draw_items(AGSWINDOW_SYS *agsSys, disp_item *item);
poly * rpoly2poly (AGSWINDOW_SYS *agsSys, rpoly *rp);
short add_bezier_pts(AGSWINDOW_SYS *agsSys, poly *ph);
short add_poly_point(AGSWINDOW_SYS *agsSys, short x,short y);
void insert(disp_item  *_this,disp_item  *here);
void offset_disp(disp_item *item,short dx,short dy);
void map_disp(disp_item *item,rect src,rect dest);

//static void offset_rpoly (rpoly *ph,short dx,short dy);

void del_all(AGSWINDOW_SYS *agsSys,disp_item  *x);
void del_item(AGSWINDOW_SYS *agsSys, disp_item  *x);

#ifndef _LINUX
text_fd *create_text_file ( char *fname, short max_index );
text_fd *open_text_file ( char *fname, short write_mode );
void close_text_file (text_fd *tfd);
int put_text_file ( char *text_ptr, text_fd  *tfd, short *index );
char *get_text_file ( text_fd  *tfd, short index );
#endif //_LINUX
