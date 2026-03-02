#ifndef _OVALPARAM_H_
#define _OVALPARAM_H_

/*
 OVAL用外部変数をハンドルに移動

OVAL関係の関数
 
<共通>
ovalmap -> GDOvalMap
nodash_1_oval -> GDDrawNodashOval
dash_1_oval -> GDDrawDashOval
dash_curve_1 -> GDDrawCurve
　process_it
　　shift1
　　shift2

<OVAL,rrect共通>
　ags_filloval -> GDDrawPhySolidOval
    pat2lines
　ags_ovalclp -> GDDrawPhyConditionalOval
　　Set4lines
<OVAL>
draw_oval -> GDDrawSolidOval
         -> GDDrawPatternOval

<Arc,pie共通>
  ags_arc -> GDDrawPhyArc
    ang_cnvt
    arc_ends_set
    arc_fill
    arc_fat_line
<Arc>
draw_arc -> GDDrawArc
<Pie>
draw_pie -> GDDrawSolidPie
        -> GDDrawPatternPie


*/

#if 0
typedef struct _GDrawParamOval{
/* pgdDraw->gpwOval. */
	/*short dispmode;*/
	short nDispMode;
	/*GS_COLOR line_color,fore_col,back_col;*/
	GColor gcLineColor,gcForeColor,gcBackColor;
	/*short xmax,xmin,ymax,ymin,start_q,end_q,start_x,start_y,end_x,end_y;*/
	short nXmax,nXmin,nYmax,nYmin,nStartQ,nEndQ,nStartX,nStartY,nEndX,nEndY;
	/*long xl,xr,yt,yb;*/
	long lXl,lXr,lYt,lYb;
	/*short *omap,*imap,*ovals,*ivals;*/
	short *pOmap,*pImap,*pOvals,*pIvals;
	/*omna,omja,imna,imja;*/
	short nOmna,nOmja,nImna,nImja;
	/*short start_pix,end_pix,pix_num,inner_pix_num,inner_y,inner_x;*/
	short nStartPix,nEndPix,nPixNum,nInnerPixNum,nInnerY,nInnerX;
	/*short ihalf,ohalf;*/
	short nIhalf,nOhalf;
	/*long inner_inc;*/
	long lInnerInc;

	/* filloval */
	/*char *pattern;*/
	char *pcPattern;

	/* arc */
	/*point ags_pie_start;*/
	GPoint PieStart;
	/*point ags_pie_end;*/
	GPoint PieEnd;
	/*long start_inc;*/
	long lStartInc;
	/*long end_inc;*/
	long lEndInc;
	/*long ang_inc;*/
	long lAngInc;
}GDrawParamOval;
#endif

#ifdef __cplusplus
extern "C" {
#endif


#define NOLINE NO_DRAW


/* pgdDraw->gpwOval. */
	
#define dispmode pgdDraw->gpwOval.nDispMode
#define line_color pgdDraw->gpwOval.gcLineColor
#define fore_col pgdDraw->gpwOval.gcForeColor
#define back_col pgdDraw->gpwOval.gcBackColor
#define xmax pgdDraw->gpwOval.nXmax
#define xmin pgdDraw->gpwOval.nXmin
#define ymax pgdDraw->gpwOval.nYmax
#define ymin pgdDraw->gpwOval.nYmin
#define start_q pgdDraw->gpwOval.nStartQ
#define end_q pgdDraw->gpwOval.nEndQ
#define start_x pgdDraw->gpwOval.nStartX
#define start_y pgdDraw->gpwOval.nStartY
#define end_x pgdDraw->gpwOval.nEndX
#define end_y pgdDraw->gpwOval.nEndY
#define xl pgdDraw->gpwOval.lXl
#define xr pgdDraw->gpwOval.lXr
#define yt pgdDraw->gpwOval.lYt
#define yb pgdDraw->gpwOval.lYb
#define omap pgdDraw->gpwOval.pOmap
#define imap pgdDraw->gpwOval.pImap
#define ovals pgdDraw->gpwOval.pOvals
#define ivals pgdDraw->gpwOval.pIvals
#define omna pgdDraw->gpwOval.nOmna
#define omja pgdDraw->gpwOval.nOmja
#define imna pgdDraw->gpwOval.nImna
#define imja pgdDraw->gpwOval.nImja
#define start_pix pgdDraw->gpwOval.nStartPix
#define end_pix pgdDraw->gpwOval.nEndPix
#define pix_num pgdDraw->gpwOval.nPixNum
#define inner_pix_num pgdDraw->gpwOval.nInnerPixNum
#define inner_y pgdDraw->gpwOval.nInnerY
#define inner_x pgdDraw->gpwOval.nInnerX
#define ihalf pgdDraw->gpwOval.nIhalf
#define ohalf pgdDraw->gpwOval.nOhalf
#define inner_inc pgdDraw->gpwOval.lInnerInc
#define pattern pgdDraw->gpwOval.pcPattern
	/* arc */
#define ags_pie_start pgdDraw->gpwOval.PieStart
#define ags_pie_end pgdDraw->gpwOval.PieEnd
#define start_inc pgdDraw->gpwOval.lStartInc
#define end_inc pgdDraw->gpwOval.lEndInc
#define ang_inc pgdDraw->gpwOval.lAngInc


/* functions */
/*共通*/
#define ovalmap GDOvalMap
#define nodash_1_oval GDDrawNodashOval
#define dash_1_oval GDDrawDashOval
#define dash_curve_1 GDDrawCurve

/*OVAL,rrect共通*/
#define ags_filloval GDDrawPhySolidOval
#define ags_ovalclp GDDrawPhyConditionalOval

/*Arc,pie共通*/
#define ags_arc GDDrawPhyArc


#define agslcline GDDrawPhysicalLine
#define AGS_FRECT GDDrawPhysicalSolidRect
#define AGS_PHRECT GDDrawPhysicalPatternRect
#define ags_line_join GDDrawLineJoin
#define incept_rect GRInceptRect
#define AGS_PLOT GDSetPixel
#define ags_dash_offset pgdDraw->nDashOffset

#ifdef __cplusplus
};
#endif

#endif /* _OVALPARAM_H_ */

