/*	Copyright 1992 I.L.C. */
/*	GENEDIT.H */
#ifndef __GENEDIT__
#define __GENEDIT__

#ifndef __GENIFA__
#include "..\genifa.h"
#endif

/* drawing database structures */

/*********************************************************************/
/**********                                                 **********/
/********** Functions  Defines                              **********/
/**********                                                 **********/
/*********************************************************************/
short
init_edit(AGSWINDOW_SYS *agsSys);

short
end_edit(AGSWINDOW_SYS *agsSys);

short
load_dwg(AGSWINDOW_SYS *agsSys, char *filename);

void
disp_dwg(AGSWINDOW_SYS *agsGS, rect *r);

#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----

vect_fd *ged_open_vect(char *fname, short write_mode);


vect_fd *ged_create_vect(AGSWINDOW_SYS *agsSys, char *fname,short max_index);


int ged_close_vect(vect_fd *vfd);


int	ged_get_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index, rect *oR);


int	ged_get_disp_item2(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index, rect *oR, rect *nR);


unsigned short ged_put_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index);


int ged_map_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, rect sR, rect dR);


int ged_draw_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, rect *oR);


void ged_free_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list);
/*KIMURA 2001/12/19 ベクトルデータをメモリ上に保持する start */
disp_item *dup_item( AGSWINDOW_SYS *agsSys, disp_item *item, disp_item *list, short offset_x, short offset_y );
/*KIMURA 2001/12/19 ベクトルデータをメモリ上に保持する end */
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----

short load_dwg_unicode(AGSWINDOW_SYS *agsSys, LPTSTR filename);


#endif	// __GENEDIT__
