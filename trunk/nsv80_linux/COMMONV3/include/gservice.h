///////////////////////////////////////////////////////////////////////////////
// GENIFA for OS-9
//
/////////////////////////////////////////////////////////////////////////////
/*KIMURA 2000/09/10 ベクタフォント透過処理追加*/
/*KIMURA 2000/10/03 ポップアップメニューが画面からはみだす*/
#ifdef _OS9000
#include "genifa.h"
#endif

#ifndef _gservice
#define _gservice

#include "GRAPHICS.h"
#include "extfont.h"

//	以下すべて(ILC)
#define TWO_PI (2.0*3.14159)
#define GENIFA_SYS_FONT "ＭＳ 明朝"

//========================================================================================
//  [NSV3 Porting] : Linux line attributes for Xlib
//========================================================================================

#define SOLID_LIST_LENGTH 1

#define DOTTED_LIST_LENGTH 2

#define SINGLE_DOT_DASHED_LIST_LENGTH 4

#define DOUBLE_DOT__DASHED_LIST_LENGTH 6

#define BROKEN_LIST_LENGTH 2

/*Maintain the order of the line patterns*/

/*Corresponding values for 'n' for different lines : n=0 SOLID, n=1 BROKEN, n=2 DOTTED, n=3 1DOT-CHAIN, n=4 2DOT-CHAIN  */

///////Linux_poc LINE ATTRIBUTES///////

DWORD ColorChange(AGSWINDOW_SYS *agsGS, WORD nColor);
void GetRGBColor(AGSWINDOW_SYS *agsGS, WORD nCol, RGBQUAD *rgb);
void PenColorSet(AGSWINDOW_SYS *agsGS, DWORD wColor);
void HatchPatternSet(AGSWINDOW_SYS *agsGS, WORD wColor, WORD wBack, short nPattern);
void GenifaGetCurentPosition(AGSWINDOW_SYS *agsGS);
void InitAgs(AGSWINDOW_SYS* agsService, HWND hMDIwnd, short sIndex);
short GetAgsIndex();
short GetAgsIndexFromHwnd(HWND hWnd);
short load_system_font(AGSWINDOW_SYS *agsGS, char *pszName);
short load_font_it(AGSWINDOW_SYS *agsGS, short sNum, char *pszName);
HPEN ExtCreatePenIndirect(LOGPEN *plp);
short SetColorRGB(AGSWINDOW_SYS *agsGS);
void FreeColorRGB(AGSWINDOW_SYS *agsGS);

//	FUKE	'98.10.22
#ifdef _WIN32_WCE
BOOL LPtoDP(HDC hdc, LPPOINT lp, int Count);
BOOL DPtoLP(HDC hdc, LPPOINT lp, int Count);
#endif
//KIMURA 98/01/28 新DWG対応 start
void gfl_init(AGSWINDOW_SYS *agsSys);
void gfl_term(AGSWINDOW_SYS *agsSys);
struct g_font *gfl_search_name( AGSWINDOW_SYS *agsGS, char *fntname );
struct g_font *gfl_search_number( AGSWINDOW_SYS *agsGS, short num );
struct g_font *gfl_add( AGSWINDOW_SYS *agsGS, char *fntname );
short gfl_read(FILE *fp, struct g_font **nxt);
//KIMURA 98/01/28 新DWG対応 end

static int GetFontID( TCHAR* szFontName );

short	init_ags(short all);
void	end_ags();
AGSWINDOW_SYS * GenifaGetDC( HWND hMDIwnd, HINSTANCE hInst, LPSTR strName);
void GenifaReleaseDC(AGSWINDOW_SYS *agsGS);


void	pen_size(AGSWINDOW_SYS *agsGS, short x, short y);

void	move_to(AGSWINDOW_SYS *agsGS,short x,short y);

void	pen_color(AGSWINDOW_SYS *agsGS, short color);
void	draw_rect(AGSWINDOW_SYS *agsGS, struct _rect *r,short lnecol,short fcol,short bcol,short pat_num,short mode);
void	line_to(AGSWINDOW_SYS *agsGS,short x,short y);
void 	draw_arc(AGSWINDOW_SYS *agsGS, struct _rect *sRect,short start_angle,short end_angle,short line_color,short mode);
void	draw_oval(AGSWINDOW_SYS *agsGS, struct _rect *r,short lnecol,short fcol,short bcol,short pat_num,short mode);
void	draw_poly(AGSWINDOW_SYS *agsGS, struct _poly *pl,short lnecol,short fcol,short bcol,short pat_num,short mode);
void 	draw_polyline(AGSWINDOW_SYS *agsGS, struct _poly *pl, short lnecol, short mode);
void 	draw_pie2(AGSWINDOW_SYS *agsGS, struct _rect *sRect, short start_angle, short end_angle, short lnecol, short fcol,short bcol,short pat_num,short mode);
void 	draw_pie(AGSWINDOW_SYS *agsGS, struct _rect *sRect, short start_angle, short end_angle, short lnecol, short fcol,short bcol,short pat_num,short mode);

/* NSV5:NS用面取り矩形描画 */
//void draw_rrect(AGSWINDOW_SYS *agsGS, rect *sRect, short major_axis, short minor_axis, short lnecol,short fcol,short bcol,short pat_num,short mode);
void 	draw_rrect(AGSWINDOW_SYS *agsGS, rect *sRect, short nRCutSize, short nRCut, short lnecol,short fcol,short bcol,short pat_num,short mode);

void	draw_jbstring(AGSWINDOW_SYS *agsGS, char *string,short zm);
void	draw_jbstring_unicode(AGSWINDOW_SYS *agsGS, LPTSTR string,short zm);
void	draw_jszstring(AGSWINDOW_SYS *agsGS, char *string,short size);
short string_width_sz(AGSWINDOW_SYS *agsGS, char *pszString, short size);

void	offset_poly(struct _poly *pl,int x, int y);

short	get_pixel(AGSWINDOW_SYS *agsGS, short x,short y);
void	erase_screen(AGSWINDOW_SYS *agsGS);
BOOL GenifaGetClientRect(AGSWINDOW_SYS *agsGS, LPRECT lprectRect);
void drawing_mode(AGSWINDOW_SYS *agsGS, short sMode);
short push_graphics(AGSWINDOW_SYS *agsGS);
short pop_graphics(AGSWINDOW_SYS *agsGS);
void *GetCurrentUserData(AGSWINDOW_SYS *agsGS);
void SetCurrentUserData(AGSWINDOW_SYS *agsGS, void *pv);

void dup_rect(rect *sr, rect *dr);
short equal_rect(rect *sr, rect *dr);
short incept_rect(rect *s1, rect *s2, rect *d);
short point_in_rect(point *p, rect *r);
void offset_rect(rect *r, short dx, short dy);
void offset_pt(point *r, short dx, short dy);
void map_pt(point *pt, rect *from, rect *to);
void map_rect(rect *r, rect *src, rect *dest);
void map_poly(struct _poly *pl,struct _rect *src, struct _rect *dest);
void set_pt(point *pt, short x, short y);
void set_rect(struct _rect *r, short x0, short y0, short x1, short y1);
void phy2vir_rect(AGSWINDOW_SYS *agsGS, rect *r);
void vir2phy_rect(AGSWINDOW_SYS *agsGS, rect *r);
void phy2vir_pt(AGSWINDOW_SYS *agsGS, point *p);
void vir2phy_pt(AGSWINDOW_SYS *agsGS, point *p);
void union_rect(rect *s1,rect *s2, rect *d);
/*KIMURA 2000/10/03 ポップアップメニューが画面からはみだす start*/
void attach_rect_in_rect(rect frame,rect *r);
/*KIMURA 2000/10/03 ポップアップメニューが画面からはみだす end*/
short shift_rect(rect *dstR,short dx,short dy,rect *oR,rect *pR);
void pen_dash(AGSWINDOW_SYS *agsGS, short n);
void pen_dash_win(AGSWINDOW_SYS *agsGS, short n);
void SetPatternMode(AGSWINDOW_SYS *agsGS, short sMode);
void SetPenDashMode(AGSWINDOW_SYS *agsGS, short sMode);
void back_color(AGSWINDOW_SYS *agsGS, short color);
void PushPopEl(AGSWINDOW_SYS *agsGS, short sMode);

void ags_bezier(AGSWINDOW_SYS *agsGS,struct _poly *pl);
void clip_rect(AGSWINDOW_SYS *agsGS,rect *prClip);
void offset_local(AGSWINDOW_SYS *agsGS,point *p);
void virtual_rect(AGSWINDOW_SYS *agsGS, rect *r);
void set_virtual(AGSWINDOW_SYS *agsGS);
void set_local(AGSWINDOW_SYS *agsGS);
AGSWINDOW_SYS * begin_paint( HWND hMDIwnd, HINSTANCE hInst, LPSTR strName);
void end_paint(AGSWINDOW_SYS *agsGS);
void end_paint2(AGSWINDOW_SYS *agsGS);
short load_font(AGSWINDOW_SYS *agsGS, char *pszName);
short set_font(AGSWINDOW_SYS *agsGS, short font_num);
void release_font(AGSWINDOW_SYS *agsGS, short font_num);
void textmode(AGSWINDOW_SYS *agsGS, short sMode);
void draw_string(AGSWINDOW_SYS *agsGS, char *pString);
void draw_jstring(AGSWINDOW_SYS *agsGS, char *pString);
void draw_stringf(AGSWINDOW_SYS *agsGS, char *tmpl, ... );
void draw_char(AGSWINDOW_SYS *agsGS, char c);
void textalign(AGSWINDOW_SYS *agsGS, short sMode);
void SetEventTime(SYSTEMTIME *systemTime, event *pev);
ULONG EventTime(AGSWINDOW_SYS *agsGS);
short string_width(AGSWINDOW_SYS *agsGS, char *pszString);
short char_width(AGSWINDOW_SYS *agsGS, char c);
short char_height(AGSWINDOW_SYS *agsGS);
void end_path(AGSWINDOW_SYS *agsGS);
short ReadBmp(AGSWINDOW_SYS *agsGS, rect *r, char *p);
short ReadBmp(AGSWINDOW_SYS *agsGS, rect *r, char *p);
unsigned long BmpSize(AGSWINDOW_SYS *agsGS, rect *r);
unsigned long BmpSizeRECT(AGSWINDOW_SYS *agsGS, RECT *r);
short GetBitMapFileVir(AGSWINDOW_SYS *agsGS, char *fname, rect *r);
short GetBitMapFileVir2(AGSWINDOW_SYS *agsGS, char *fname, rect *r);
void get_window(AGSWINDOW_SYS *agsGS, agswindow **cw);
void close_image_file(AGSWINDOW_SYS *agsGS, image_fd *fp);
short get_image_file(AGSWINDOW_SYS *agsGS, rect *r, image_fd *fp, short index);
image_fd *create_image_file(AGSWINDOW_SYS *agsGS, char *fname, short index);
void pen_join(AGSWINDOW_SYS *agsGS, short mode);
void ags_error(AGSWINDOW_SYS *agsGS, DWORD wErrNum);
short load_font_n(AGSWINDOW_SYS *agsGS, char *pszName, short id);

short init_edit(AGSWINDOW_SYS *agsSys);
short end_edit(AGSWINDOW_SYS *agsSys);
short load_dwg(AGSWINDOW_SYS *agsSys, char *filename);
void disp_dwg(AGSWINDOW_SYS *agsGS, rect *r);

//----- Add  by K. Hara (Feb.05.'98) -----
#ifndef _WIN32_WCE
vect_fd *ged_open_vect(char *fname, short write_mode);
vect_fd *ged_create_vect(AGSWINDOW_SYS *agsSys, char *fname,short max_index);
int ged_close_vect(vect_fd *vfd);
int ged_get_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index, rect *oR);
int ged_get_disp_item2(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index, rect *oR, rect *nR);
int ged_map_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, rect sR, rect dR);
unsigned short ged_put_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index);
int ged_draw_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, rect *oR);
void ged_free_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list);
/*KIMURA 2001/12/19 ベクトルデータをメモリ上に保持する start */
disp_item *dup_item( AGSWINDOW_SYS *agsSys, disp_item *item, disp_item *list, short offset_x, short offset_y );
/*KIMURA 2001/12/19 ベクトルデータをメモリ上に保持する end */
#endif
//----- Add  by K. Hara (Feb.05.'98) -----
char *GetGenifaVersion(void);

void show_cursor();
void dialog(struct dialog_box *d, char *title);
short input_jstring(short y, short x, char *buf, short n);
void SetColorMode(AGSWINDOW_SYS *agsSys, short sMode);
LPSTR GetWindowFunctionName(AGSWINDOW_SYS *agsSys);

unsigned short jtohira(unsigned short c);
#ifndef _LINUX
unsigned short jistojms(unsigned short c);
#endif //_LINUX
void clip_rect2(AGSWINDOW_SYS *agsGS, RECT *prectClip);
short pop_graphics2(AGSWINDOW_SYS *agsGS);

/* TCHAR.H待ち
short char_width_unicode(AGSWINDOW_SYS *agsGS, TCHAR tc);
void draw_char_unicode(AGSWINDOW_SYS *agsGS, TCHAR tc);
*/
short ChangeFontParam(AGSWINDOW_SYS *agsSys, short sNum, WORD nPropX, WORD nPropY);
short ChangeSystemFont(AGSWINDOW_SYS *agsSys, char *pszName);
DWORD query_error(AGSWINDOW_SYS *agsSys);
DWORD set_error(AGSWINDOW_SYS *agsSys, DWORD nNewErr);
DWORD set_genedit_error(AGSWINDOW_SYS *agsSys, DWORD nNewErr);
DWORD query_genedit_error(AGSWINDOW_SYS *agsSys);

struct g_font *gfl_search_name( AGSWINDOW_SYS *agsSys, char *fntname );
struct g_font *gfl_search_number( AGSWINDOW_SYS *agsSys, short num );
struct g_font *gfl_add( AGSWINDOW_SYS *agsSys, char *fntname );

void draw_jstring_unicode(AGSWINDOW_SYS *agsGS, LPTSTR pString);
void draw_string_unicode(AGSWINDOW_SYS *agsGS, LPTSTR pString);
short load_font_unicode(AGSWINDOW_SYS *agsGS, LPTSTR pszName);
short GetBitMapFileVir2_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fname, rect *r);
short GetMemBitMapVir2(AGSWINDOW_SYS *agsGS, void *pData, rect *r);
void SetTrans(AGSWINDOW_SYS *agsGS, short color);
void ResetTrans(AGSWINDOW_SYS *agsGS);
struct g_font *gfl_search_name_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fntname );
struct g_font *gfl_add_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fntname );
void draw_jszstring_unicode(AGSWINDOW_SYS *agsGS, LPTSTR string,short size);
image_fd *create_image_file_unicode(AGSWINDOW_SYS *agsGS,LPTSTR fname, short index);
short load_font_n_unicode(AGSWINDOW_SYS *agsGS,LPTSTR pszName, short id);
short load_dwg_unicode(AGSWINDOW_SYS *agsSys, LPTSTR filename);

short draw_caption(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, char *szText);
short draw_caption_unicode(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, LPTSTR szText);

void disp_dwg_scroll(AGSWINDOW_SYS *agsSys, rect *_this, rect *clip);
void end_print(void);	//ARI for Print
short draw_caption_unicode_font(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, UNIFONT font, LPTSTR szText);
short draw_caption_font(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, HFONT hFont, char *szText);
short GetJpegFileVir( AGSWINDOW_SYS *agsGS, char *fname, rect *r);
short GetBitMapFileVir2Transparent(AGSWINDOW_SYS *agsGS, char *fname, rect *r, COLORREF colorTransparent);

///////////////////////////////////////////////////////////////////////////////
// OS-9 Genifa 専用
void SetTextInfo( AGSWINDOW_SYS *agsGS );
void DelTextInfo( AGSWINDOW_SYS *agsGS );
error_code get_ucm_font(TXT_FONT **ret_font, u_int32 shade, char *fontname);
error_code release_ucm_font(TXT_FONT *font);
void get_clip_rect(AGSWINDOW_SYS *agsGS, rect *prClip);
short GsLockDctx(AGSWINDOW_SYS *agsGS, short nOffScr, short x, short y, short w, short h);
short GsUnlockDctx(AGSWINDOW_SYS *agsGS);
void GsChgOffRect(AGSWINDOW_SYS *agsGS, RECT *pr);
void GsResetLockDctx(AGSWINDOW_SYS *agsGS);

void Set2Color(AGSWINDOW_SYS *, short, short);	// Ver4

BOOL SetRect(RECT *r, int x0, int y0, int x1, int y1);
BOOL IntersectRect(RECT *d, RECT *s1, RECT *s2);
BOOL LPtoDP(HDC hdc, LPPOINT lp, int Count);
BOOL DPtoLP(HDC hdc, LPPOINT lp, int Count);

int DispPixel16Dmap( AGSWINDOW_SYS *, GFX_DMAP *, rect * );
int DispPixel1Dmap ( AGSWINDOW_SYS *, GFX_DMAP *, rect * );
GFX_PIXEL get_pix_color( u_int16, GFX_PIXEL, short );
void SetTransRGB( AGSWINDOW_SYS *, GFX_RGB );
void ResetTransRGB( AGSWINDOW_SYS * );
//===============================================================
//[NSV3 Porting]:: Swap and DrawPoint
//===============================================================
#ifdef _LINUX
void _SWAP_(void *src, int n); 		//[NSV3 Porting]
void DrawPoint(void* agswin, void* XPoints_dmy, int npoint);	//[NSV3 Porting]
#endif
//====================================================
// [NSV3 Porting] added for handling mouse pointer display
// and getting window dimension
//====================================================
#ifdef _LINUX
void DefineCursor(bool IsCursor);
rect GetWinDimension(xw::Window win);
void FlushDisplay(void);
#endif /*_LINUX*/

struct XPoints_dmy{
	short x, y;
};


#endif
