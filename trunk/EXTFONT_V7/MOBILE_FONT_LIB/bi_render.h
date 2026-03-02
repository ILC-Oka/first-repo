/*EncryptOn*/
/************************************************************************
;
;   (C) Copyright Arphic Technology Corp. 1993-2005
;
;    Title:     Arphic Mobile Font Rasterizer
;
;    Module:    render (include file)
;
;    Version:   1.00
;
;    Author:    Koffman Huang
;
;***********************************************************************/
#ifndef _bi_renderH_
#define _bi_renderH_

#include "platform.h"
#include "bi_types.h"

/* option define */
//#define BI_TRANSFORM_SUPPORT           0

/*********************
 * please add this macro in platform.h
 * #define BI_BEARING_POSITION_SUPPORT    1
 *********************/

/*#define FOR_DEVELOP_TOOL               0*/

/* for raster define */
#define MAX_STACK_SIZE          128*6*2     /* min = 53  when size=128 ,
					       memory size=128*6*2  = 1.5KB */
#define MAX_POINT_ARRAY_SIZE    1024*2      /* min = 513 when size=128 ,
                                               memory size=1024*2*2 = 2KB   */

/* display format */
#define BI_DISPLAY_MONOCHROME          0  /* default */
#define BI_DISPLAY_GRAYSCALE           1
#define BI_DISPLAY_SUBPIXEL            2


/* This is used for development tools, */
/* now we define it in "vcft.h"        */
#ifdef FOR_DEVELOP_TOOL
/*
    0x1 left Over Boundary
    0x2 right
    0x4 top
    0x8 button
    0x10 vertail line
    0x20 horizontal line
*/
/*BI_INT16 OverBoundaryFlag;*/
#endif


/* glyph format */
typedef enum  BI_Glyph_Format_
{
    BI_GLYPH_MONOCHROME_RASTERLINE =0,
    BI_GLYPH_GRAYSCALE_RASTERLINE  =1,
    BI_GLYPH_BEZIER_CURVE          =2,
    BI_GLYPH_BITMAP                =3
} BI_Glyph_Format;

typedef struct {
    BI_INT16   y;
    BI_INT16   xl;
    BI_INT16   xr;
}   BI_RASTERLINEout;

typedef struct {
    BI_INT16   x;
    BI_INT16   yt;
    BI_INT16   yd;
}   BI_RASTERLINEoutY;

typedef struct {
    BI_UBYTE   y;
    BI_UBYTE   x;
    BI_UBYTE   cover;
    BI_UBYTE   len;
} BI_GRASTERLINEout;

typedef struct {
    BI_UBYTE x;
    BI_UBYTE y;
} BI_PointXY;

typedef struct {
    BI_UBYTE firstx;
    BI_UBYTE firsty;
    BI_UBYTE secondx;
    BI_UBYTE secondy;
    BI_UBYTE thirdx;
    BI_UBYTE thirdy;
} BI_ControlPointType;

typedef struct BI_RasterRec_*  BI_Raster;

typedef struct BI_BBox_
{
    BI_UINT16 maxx;
    BI_UINT16 maxy;
    BI_UINT16 minx;
    BI_UINT16 miny;
} BI_BBox;

#if BI_TRANSFORM_SUPPORT
typedef struct BI_Matrix_
{
    BI_INT16 xx;
    BI_INT16 xy;
    BI_INT16 yx;
    BI_INT16 yy;
} BI_Matrix;
#endif



typedef struct  BI_Raster_Params_
{
    BI_VOID*                   target;
    BI_VOID*                   source;
    BI_INT16                   ras_count;
    BI_INT16                   height;
    BI_INT16                   width;
    BI_INT16                   base_size; /* base = 2^n , base_size=n */
    BI_INT16                   pitch;
    BI_INT16                   BufferWidth;
    BI_INT16                   BufferHeight;
    BI_INT16                   x;
    BI_INT16                   y; 
    BI_INT16                   dx;
    BI_INT16                   dy;
    BI_INT16                   BoldV;
    BI_BYTE**                  cdx;       /* control point move x */
    BI_BYTE**                  cdy;       /* control point move x */
    BI_INT16                   BoldH;
    BI_INT16                   BoldS;
#if BI_BEARING_POSITION_SUPPORT
    BI_INT16                   bearingx;
    BI_INT16                   bearingy;
#endif
    BI_INT16                   OffsetX;
    BI_INT16                   OffsetY;
    BI_INT32                   flags;
    BI_BBox                 bbox; 
#if BI_TRANSFORM_SUPPORT
    BI_Matrix               matrix;
#endif
    BI_INT32                ClearFlag;
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    BI_INT32                StrokeWidth;
#endif
    BI_VOID*                   user;
} BI_Raster_Params;

typedef int
  (*BI_Raster_New_Func)( BI_VOID*       memory,
                        BI_Raster*  raster );

typedef BI_VOID
  (*BI_Raster_Reset_Func)( BI_Raster       raster,
                          BI_UBYTE*  pool_base,
                          BI_UINT32   pool_size );

typedef int
  (*BI_Raster_Set_Mode_Func)( BI_Raster      *raster,
                            BI_UINT32  mode,
                            BI_VOID*          args );

typedef int
  (*BI_Raster_Render_Func)( BI_Raster          raster,
                            BI_Raster_Params*  params );

typedef BI_VOID
  (*BI_Raster_Done_Func)( BI_Raster  raster );

typedef struct  BI_Raster_Funcs_
{
    BI_Glyph_Format          glyph_format;
    BI_BYTE padding[3]; /* unused,just for four byte alignment padding */
    BI_Raster_New_Func       raster_new;
    BI_Raster_Reset_Func     raster_reset;
    BI_Raster_Set_Mode_Func  raster_set_mode;
    BI_Raster_Render_Func    raster_render;
    BI_Raster_Done_Func      raster_done;
} BI_Raster_Funcs;

#endif  /* #ifndef _bi_renderH_ */

