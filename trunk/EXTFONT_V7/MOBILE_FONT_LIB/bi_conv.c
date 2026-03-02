/************************************************************************
;
;   (C) Copyright Arphic Technology Corp. 1993-2005
;
;    Title:     Arphic Mobile Font Rasterizer
;
;    Module:    routine - big-endian
;
;    Version:   1.00
;
;    Author:    Koffman Huang
;
;***********************************************************************/
/*EncryptOn*/

#include "bi_types.h"

BI_UINT16  BI_ConvertWORD(BI_UBYTE *InArray)
{
   return (BI_UINT16)( (((((BI_UINT16)InArray[0]))       & 0x00ff) |
           ((((BI_UINT16)InArray[1]) << 8 ) & 0xff00)) );
}

BI_UINT32  BI_ConvertDWORD(BI_UBYTE *InArray)
{
  return(((((BI_UINT32)InArray[0]))       & 0x000000ff) |
         ((((BI_UINT32)InArray[1]) << 8)  & 0x0000ff00) |
         ((((BI_UINT32)InArray[2]) << 16) & 0x00ff0000) |
         ((((BI_UINT32)InArray[3]) << 24) & 0xff000000));
}

/* END */
