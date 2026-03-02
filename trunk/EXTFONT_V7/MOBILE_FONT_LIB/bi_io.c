/************************************************************************
;
;   (C) Copyright Arphic Technology Corp. 1993-2005
;
;    Title:     Arphic Mobile Font Rasterizer
;
;    Module:    bi-io
;
;    Version:   2.00
;
;    Author:    Koffman Huang
;
;***********************************************************************/
/*EncryptOn*/
#include "platform.h"
#include "bi_io.h"
#include <string.h>

/* MFONT_UNUSED is a macro used to indicate that a given parameter is not  */
/* used -- this is only used to get rid of unpleasant compiler warnings    */
#ifndef MFONT_UNUSED
#define MFONT_UNUSED( arg )  ( (arg) = (arg) )
#endif

/*******************************************************************************
    I/O callback functions
*******************************************************************************/

BI_INT32 AR_GetDataBufferFuncROM(BI_VOID* Instance,BI_INT32 offset,BI_INT32 fonlen, BI_VOID *Buff)
{
    BI_BYTE* data_ptr = (BI_BYTE*)((BI_INT32)Instance+offset);
    BI_BYTE* target_ptr = (BI_BYTE*)Buff;
#if BI_USE_C_LIB_MEMCPY
    memcpy(target_ptr,data_ptr,fonlen);
#else
    while(fonlen--)
       target_ptr[fonlen]=data_ptr[fonlen];
#endif
    return 1;
}
#if FOR_ROM_POINTER_ACCESS
BI_INT32 AR_GetDataDirectFuncROM(BI_VOID* Instance,BI_INT32 offset,BI_INT32 fonlen, BI_VOID **Buff)
{
    (*Buff)=(BI_VOID*)((BI_INT32)Instance+offset);
    return 1;
}
#endif

#if BI_FILE_ACCESS_SUPPORT
BI_INT32 AR_GetDataBufferFuncFILE(BI_VOID* Instance,BI_INT32 offset,BI_INT32 fonlen, BI_VOID *Buff)
{
    FileAccessInstance* Is = (FileAccessInstance*)Instance;
    fseek(Is->fp,offset,SEEK_SET);
    fread(Buff,fonlen,1,(FILE*)Is->fp);
    return 1;
}
#endif


/* END */




