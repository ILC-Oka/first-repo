





#include "platform.h"
#include "bi_gray_render.h"
#include "newgentasking.h"

#define lIIllIIIIl 



#ifndef MFONT_UNUSED
#define MFONT_UNUSED( arg )  ( (arg) = (arg) )
#endif

#define IlIIIIllll 256
#ifdef FOR_DEVELOP_TOOL
BI_INT16 IIlIIIIlIl;
#endif


BI_VOID IIIIIllIIll(BI_VOID* memory,BI_VOID** lIllIlllIll);
BI_VOID IlIllIlIlII(BI_INT32 IlIllIllII,BI_UINT16 *IIllIlIIlI,BI_INT32 
llllIIIIlI,BI_VOID* llIIIllIlI);
#ifdef lIIllIIIIl
BI_VOID IllllIlIlI(BI_INT32 IIllIIIllI,BI_INT32 llIlllllII,BI_UINT16 *IIllIlIIlI
,BI_INT32 llllIIIIlI,BI_UBYTE *IIlllllIII,BI_INT32 lllIIIlllI,BI_INT32 
llllIIlIII,BI_INT32 lIlllllIII,BI_VOID* llIllIlIII,BI_INT32 lIIlllIllI,BI_INT32 
IllIIIlIIl,BI_INT32 lIIIlIllIl,BI_INT32 llIIIIIlII,BI_INT32 IlllllllII);
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
BI_VOID IIlIIIlIll(BI_INT32 IlIlllIlIl,BI_INT32 lIIIIlIlIl,BI_INT32 IIIIlIIlIl,
BI_INT32 lllIllllll,BI_INT32 lIIIIIIlIl,BI_INT32 llIlIlIlIl,BI_INT32 IIllIIIllI,
BI_INT32 llIlllllII,BI_UINT16 *IIllIlIIlI,BI_INT32 llllIIIIlI,BI_INT32 
lIlllllIII,BI_VOID* llIllIlIII,BI_BYTE* IlIlllllll,BI_INT32 lllllIlIlI,BI_INT32 
IlIIlIllIl,BI_INT32 IlllllllII,BI_INT32 llIlIlIlIlI);
#else
BI_VOID IIlIIIlIll(BI_INT32 IlIlllIlIl,BI_INT32 lIIIIlIlIl,BI_INT32 IIIIlIIlIl,
BI_INT32 lllIllllll,BI_INT32 lIIIIIIlIl,BI_INT32 llIlIlIlIl,BI_INT32 IIllIIIllI,
BI_INT32 llIlllllII,BI_UINT16 *IIllIlIIlI,BI_INT32 llllIIIIlI,BI_INT32 
lIlllllIII,BI_VOID* llIllIlIII,BI_BYTE* IlIlllllll,BI_INT32 lllllIlIlI,BI_INT32 
IlIIlIllIl,BI_INT32 IlllllllII);
#endif
#else
BI_VOID IllllIlIlI(BI_INT32 IlIllIllII,BI_UINT16 *IIllIlIIlI,BI_INT32 llllIIIIlI
,BI_UBYTE *IIlllllIII,BI_INT32 lllIIIlllI,BI_INT32 llllIIlIII,BI_INT32 
lIlllllIII,BI_VOID* llIllIlIII,BI_INT32 lIIlllIllI,BI_INT32 IllIIIlIIl,BI_INT32 
lIIIlIllIl,BI_INT32 llIIIIIlII,BI_INT32 IlllllllII);
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
BI_VOID IIlIIIlIll(BI_INT32 IlIlllIlIl,BI_INT32 lIIIIlIlIl,BI_INT32 IIIIlIIlIl,
BI_INT32 lllIllllll,BI_INT32 lIIIIIIlIl,BI_INT32 llIlIlIlIl,BI_INT32 IIllIIIllI,
BI_INT32 llIlllllII,BI_UINT16 *IIllIlIIlI,BI_INT32 llllIIIIlI,BI_INT32 
lIlllllIII,BI_VOID* llIllIlIII,BI_BYTE* IlIlllllll,BI_INT32 lllllIlIlI,BI_INT32 
IlIIlIllIl,BI_INT32 IlllllllII,BI_INT32 llIlIlIlIlI);
#else
BI_VOID IIlIIIlIll(BI_INT32 IlIlllIlIl,BI_INT32 lIIIIlIlIl,BI_INT32 IIIIlIIlIl,
BI_INT32 lllIllllll,BI_INT32 lIIIIIIlIl,BI_INT32 llIlIlIlIl,BI_INT32 IIllIIIllI,
BI_INT32 llIlllllII,BI_UINT16 *IIllIlIIlI,BI_INT32 llllIIIIlI,BI_INT32 
lIlllllIII,BI_VOID* llIllIlIII,BI_BYTE* IlIlllllll,BI_INT32 lllllIlIlI,BI_INT32 
IlIIlIllIl,BI_INT32 IlllllllII);
#endif
#endif

#if BI_TRANSFORM_SUPPORT
BI_VOID lIIIIIIIIl( BI_INT16 *x ,BI_INT16 *y,BI_Matrix*  matrix );   
#endif

typedef struct  lIlIIIlIIII
{
    BI_VOID* memory;
    BI_INT16 height;
    BI_INT16 width;
    BI_INT16 pitch;
    BI_INT16 lllIlIIIIIl;
    BI_BYTE* llIIlIIIll;
    BI_INT16* IIllIIlIII;
    BI_VOID*  IIIllIIlIl;
    BI_BYTE* WorkBuffer;
    PTArVarGlobalAll_forCurvGen llllIIlIll;
    BI_INT16 OffsetX;
    BI_INT16 OffsetY;
    BI_INT16 Density;
    BI_INT16 lIIIIlIIII;
    BI_INT16 FontType;
    BI_INT16 LetterSize;
    BI_INT32 IIlIIIIllI;
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    BI_INT32 lIlIllllIl;
#endif    
} lIIIllIlll;


BI_VOID
lIIIIIIIlIl(lIIIllIlll *IlIlIIlIIl,
               BI_BYTE* llIIlIIIll,
               BI_INT16 pitch,BI_INT16 IlIllllllI,BI_INT16 llIlIlIlll,
               BI_INT16 x,BI_INT16 y,
               BI_INT16 dx,BI_INT16 dy,
               BI_BYTE** cdx,BI_BYTE** cdy,
               BI_BYTE *IIlIIlllIII,BI_INT16 ras_count,
               BI_INT16 lIlllllIII,
               BI_INT32 flag,
               BI_Raster_Params*  params)
{
    BI_INT32 IIIIlIlllI,x1,y1,x2,y2,x3,y3;
    
    BI_BYTE* lIIlIllIll = (BI_BYTE*)IIlIIlllIII;
    BI_ControlPointType *llIIllIlll;
#if BI_TRANSFORM_SUPPORT
    BI_INT16  IllllIllll,llIIllIllI,IlllIIlIIl,IllIlIIlIl,IIlllIIIIl,llIllIIIII;
#endif
	MFONT_UNUSED(llIIlIIIll);
	MFONT_UNUSED(pitch);
	MFONT_UNUSED(llIlIlIlll);
	MFONT_UNUSED(dx);
	MFONT_UNUSED(dy);
	MFONT_UNUSED(cdx);
	MFONT_UNUSED(cdy);
	MFONT_UNUSED(lIlllllIII);
        MFONT_UNUSED(flag);

    for(IIIIlIlllI = 0; IIIIlIlllI< ras_count; IIIIlIlllI++)
    {
        llIIllIlll = (BI_ControlPointType *)(lIIlIllIll+(IIIIlIlllI*6));
        if(llIIllIlll->secondy==(BI_UBYTE)0xff)
        {
            x1 = llIIllIlll->firstx+x;
            y1 = llIIllIlll->firsty+y;
            x3 = llIIllIlll->thirdx+x;
            y3 = llIIllIlll->thirdy+y;

            if(x1>=IlIIIIllll) x1=IlIIIIllll-1;
            if(y1>=IlIIIIllll) y1=IlIIIIllll-1;
            if(x3>=IlIIIIllll) x3=IlIIIIllll-1;
            if(y3>=IlIIIIllll) y3=IlIIIIllll-1;

#if BI_TRANSFORM_SUPPORT
            if ( ( params->matrix.xy | params->matrix.yx ) ||
                   params->matrix.xx != (BI_INT16)0x400L             ||
                   params->matrix.yy != (BI_INT16)0x400L             )
            {
                IllllIllll = (BI_INT16)x1;
                llIIllIllI = (BI_INT16)(y1-(1<<lIlllllIII));
                IIlllIIIIl = (BI_INT16)x3;
                llIllIIIII = (BI_INT16)(y3-(1<<lIlllllIII));
                lIIIIIIIIl( &IllllIllll , &llIIllIllI, &params->matrix );
                lIIIIIIIIl( &IIlllIIIIl , &llIllIIIII, &params->matrix );
                x1 = (BI_INT32)IllllIllll;
                y1 = (BI_INT32)(llIIllIllI+(1<<lIlllllIII));
                x3 = (BI_INT32)IIlllIIIIl;
                y3 = (BI_INT32)(llIllIIIII+(1<<lIlllllIII));
            }
#endif

#ifdef lIIllIIIIl
    #if BI_FOR_GRAYSCALE_WIDTH_CONTROL
            IIlIIIlIll(x1,y1,0,-32768,x3,y3,(BI_INT32)IlIllllllI ,(BI_INT32)
llIlIlIlll,(BI_UINT16*)IlIlIIlIIl->IIllIIlIII,IlIllllllI>llIlIlIlll?IlIllllllI:
llIlIlIlll,IlIIIIllll,IlIlIIlIIl->IIIllIIlIl,IlIlIIlIIl->WorkBuffer,IlIlIIlIIl->
FontType,IlIlIIlIIl->LetterSize,IlIlIIlIIl->IIlIIIIllI,IlIlIIlIIl->lIlIllllIl);
    #else
            IIlIIIlIll(x1,y1,0,-32768,x3,y3,(BI_INT32)IlIllllllI ,(BI_INT32)
llIlIlIlll,(BI_UINT16*)IlIlIIlIIl->IIllIIlIII,IlIllllllI>llIlIlIlll?IlIllllllI:
llIlIlIlll,IlIIIIllll,IlIlIIlIIl->IIIllIIlIl,IlIlIIlIIl->WorkBuffer,IlIlIIlIIl->
FontType,IlIlIIlIIl->LetterSize,IlIlIIlIIl->IIlIIIIllI);
    #endif
#else
    #if BI_FOR_GRAYSCALE_WIDTH_CONTROL
            IIlIIIlIll(x1,y1,0,-32768,x3,y3,(BI_INT32)IlIllllllI,(BI_UINT16*)
IlIlIIlIIl->IIllIIlIII,llIlIlIlll,IlIIIIllll,IlIlIIlIIl->IIIllIIlIl,IlIlIIlIIl->
WorkBuffer,IlIlIIlIIl->FontType,IlIlIIlIIl->LetterSize,IlIlIIlIIl->IIlIIIIllI,
IlIlIIlIIl->lIlIllllIl);
    #else
            IIlIIIlIll(x1,y1,0,-32768,x3,y3,(BI_INT32)IlIllllllI,(BI_UINT16*)
IlIlIIlIIl->IIllIIlIII,llIlIlIlll,IlIIIIllll,IlIlIIlIIl->IIIllIIlIl,IlIlIIlIIl->
WorkBuffer,IlIlIIlIIl->FontType,IlIlIIlIIl->LetterSize,IlIlIIlIIl->IIlIIIIllI);
    #endif
#endif
#ifdef FOR_DEVELOP_TOOL
            if(x1==x3)
                IIlIIIIlIl |= 0x0010; 
            if(y1==y3)
                IIlIIIIlIl |= 0x0020; 
#endif
        }else
        {
            x1 = llIIllIlll->firstx+x;
            y1 = llIIllIlll->firsty+y;
            x2 = llIIllIlll->secondx+x;
            y2 = llIIllIlll->secondy+y;
            x3 = llIIllIlll->thirdx+x;
            y3 = llIIllIlll->thirdy+y;

            if(x1>=IlIIIIllll) x1=IlIIIIllll-1;
            if(y1>=IlIIIIllll) y1=IlIIIIllll-1;
            if(x2>=IlIIIIllll) x2=IlIIIIllll-1;
            if(y2>=IlIIIIllll) y2=IlIIIIllll-1;
            if(x3>=IlIIIIllll) x3=IlIIIIllll-1;
            if(y3>=IlIIIIllll) y3=IlIIIIllll-1;

#if BI_TRANSFORM_SUPPORT
            if ( ( params->matrix.xy | params->matrix.yx ) ||
                   params->matrix.xx != (BI_INT16)0x400L             ||
                   params->matrix.yy != (BI_INT16)0x400L             )
            {
                IllllIllll = (BI_INT16)x1;
                llIIllIllI = (BI_INT16)(y1-(1<<lIlllllIII));
                IlllIIlIIl = (BI_INT16)x2;
                IllIlIIlIl = (BI_INT16)(y2-(1<<lIlllllIII));
                IIlllIIIIl = (BI_INT16)x3;
                llIllIIIII = (BI_INT16)(y3-(1<<lIlllllIII));
                lIIIIIIIIl( &IllllIllll , &llIIllIllI, &params->matrix );
                lIIIIIIIIl( &IlllIIlIIl , &IllIlIIlIl, &params->matrix );
                lIIIIIIIIl( &IIlllIIIIl , &llIllIIIII, &params->matrix );
                x1 = (BI_INT32)IllllIllll;
                y1 = (BI_INT32)(llIIllIllI+(1<<lIlllllIII));
                x2 = (BI_INT32)IlllIIlIIl;
                y2 = (BI_INT32)(IllIlIIlIl+(1<<lIlllllIII));
                x3 = (BI_INT32)IIlllIIIIl;
                y3 = (BI_INT32)(llIllIIIII+(1<<lIlllllIII));
            }
#endif

#ifdef lIIllIIIIl
    #if BI_FOR_GRAYSCALE_WIDTH_CONTROL
            IIlIIIlIll(x1,y1,x2,y2,x3,y3,(BI_INT32)IlIllllllI,(BI_INT32)
llIlIlIlll,(BI_UINT16*)IlIlIIlIIl->IIllIIlIII,IlIllllllI>llIlIlIlll?IlIllllllI:
llIlIlIlll,IlIIIIllll,IlIlIIlIIl->IIIllIIlIl,IlIlIIlIIl->WorkBuffer,IlIlIIlIIl->
FontType,IlIlIIlIIl->LetterSize,IlIlIIlIIl->IIlIIIIllI,IlIlIIlIIl->lIlIllllIl);
    #else
            IIlIIIlIll(x1,y1,x2,y2,x3,y3,(BI_INT32)IlIllllllI,(BI_INT32)
llIlIlIlll,(BI_UINT16*)IlIlIIlIIl->IIllIIlIII,IlIllllllI>llIlIlIlll?IlIllllllI:
llIlIlIlll,IlIIIIllll,IlIlIIlIIl->IIIllIIlIl,IlIlIIlIIl->WorkBuffer,IlIlIIlIIl->
FontType,IlIlIIlIIl->LetterSize,IlIlIIlIIl->IIlIIIIllI);
    #endif
#else
    #if BI_FOR_GRAYSCALE_WIDTH_CONTROL
            IIlIIIlIll(x1,y1,x2,y2,x3,y3,(BI_INT32)IlIllllllI,(BI_UINT16*)
IlIlIIlIIl->IIllIIlIII,llIlIlIlll,IlIIIIllll,IlIlIIlIIl->IIIllIIlIl,IlIlIIlIIl->
WorkBuffer,IlIlIIlIIl->FontType,IlIlIIlIIl->LetterSize,IlIlIIlIIl->IIlIIIIllI,
IlIlIIlIIl->lIlIllllIl);
    #else
            IIlIIIlIll(x1,y1,x2,y2,x3,y3,(BI_INT32)IlIllllllI,(BI_UINT16*)
IlIlIIlIIl->IIllIIlIII,llIlIlIlll,IlIIIIllll,IlIlIIlIIl->IIIllIIlIl,IlIlIIlIIl->
WorkBuffer,IlIlIIlIIl->FontType,IlIlIIlIIl->LetterSize,IlIlIIlIIl->IIlIIIIllI);
    #endif
#endif
#ifdef FOR_DEVELOP_TOOL
            IIlIIIIlIl |= 0x0040; 
#endif
        }
    }
	return;
}


int
IIIllIlllII( BI_VOID*       memory,
                    BI_Raster*  llIllllIII )
{
    lIIIllIlll  *lIIllIlIII=(lIIIllIlll*)memory;
    lIIllIlIII->memory = (BI_VOID*)((BI_BYTE*)memory+sizeof(lIIIllIlll));
    lIIllIlIII->WorkBuffer = (BI_BYTE*)lIIllIlIII->memory;
    lIIllIlIII->IIllIIlIII = (BI_INT16*)&lIIllIlIII->WorkBuffer[11360+
MAX_STACK_SIZE];
    *llIllllIII = (BI_Raster)lIIllIlIII;
    IIIIIllIIll((BI_VOID*)lIIllIlIII->WorkBuffer,&lIIllIlIII->IIIllIIlIl);
    lIIllIlIII->Density = 64;
    lIIllIlIII->lIIIIlIIII = 64;
    lIIllIlIII->FontType = 0;
    lIIllIlIII->LetterSize = 256;
    lIIllIlIII->IIlIIIIllI = QUALITY_FLAG;
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    lIIllIlIII->lIlIllllIl = 15;
#endif
    return 0;
}


extern int
IlIlIIIIllI( BI_Raster*         raster,
                       BI_Raster_Params*  params )
{
    lIIIllIlll  *lIIllIlIII=(lIIIllIlll*)raster;
    BI_INT16 x,y;

    
    lIIllIlIII->height = params->height;
    lIIllIlIII->width = params->width;

    if(params->flags & 0x1)  
    {
        BI_INT32* IllIIIIlII; 
        BI_UINT16 pathbuff9ptr;
        BI_ControlPointType *lIIlIlIIII;
        BI_BYTE* lIIlIllIll;
        BI_INT32 IIIIlIlllI,lIIlIIIlll,lIlllIlIIl,IlIlIlIlll;
        BI_INT16 lIlllllIII = (BI_INT16)(params->base_size-4);
        BI_UBYTE* IIIIlIIIII;
        BI_INT16 IIlIlIllll=2; 
        lIIIllIlll* lIlllIIIlI = (lIIIllIlll*)raster;
        BI_BYTE* llIIIIllll = (BI_BYTE*)lIIllIlIII->IIllIIlIII;
        BI_UBYTE* llllIllIlI;  
        BI_INT16 IlIlIlllII=0;
        BI_INT32 len;

        
        len = sizeof(TArVarGlobalAll_forCurvGen)+1024;
        FILLZ(IIIIlIlllI, llIIIIllll, len);

        
        IllIIIIlII = (BI_INT32*)&llIIIIllll[0];
        lIIllIlIII->llllIIlIll = (PTArVarGlobalAll_forCurvGen)(&llIIIIllll[1024]
);
        llllIllIlI = (BI_UBYTE*)&llIIIIllll[sizeof(TArVarGlobalAll_forCurvGen)+
1024];

        
        len = params->height*IIlIlIllll*((params->width*IIlIlIllll+7)>>3);
        FILLZ(IIIIlIlllI, llllIllIlI, len);

        
        Atopdown_newgen_init_multitasking(lIIllIlIII->llllIIlIll);

        lIIlIllIll = (BI_BYTE*)(params->source);

        
        lIIllIlIII->llllIIlIll->BuffHeight = params->height*IIlIlIllll;
        lIIllIlIII->llllIIlIll->BuffWidth = params->width*IIlIlIllll;

        #if BI_BEARING_POSITION_SUPPORT
            IlIlIlllII = params->bearingx;
        #endif
        IIIIlIlllI=lIIlIIIlll=0;
        while(IIIIlIlllI<params->ras_count)
        {
            pathbuff9ptr=2;
            for(lIIlIIIlll=IIIIlIlllI; (IIIIlIlllI<params->ras_count); 
IIIIlIlllI++)
            {
                lIIlIlIIII = (BI_ControlPointType*)(lIIlIllIll+(IIIIlIlllI*6));
                IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firsty+params->y)*params
->height*IIlIlIllll+(1<<lIlllllIII))>>lIlllllIII)+params->dy;
                if(IllIIIIlII[pathbuff9ptr] > ((params->height*IIlIlIllll-1)<<4)
) IllIIIIlII[pathbuff9ptr] = (params->height*IIlIlIllll-1)<<4;
                pathbuff9ptr++;
                IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firstx+params->x)*params
->width*IIlIlIllll+(1<<lIlllllIII))>>lIlllllIII)+params->dx;
                if(IllIIIIlII[pathbuff9ptr] > ((params->width*IIlIlIllll-1)<<4))
 IllIIIIlII[pathbuff9ptr] = (params->width*IIlIlIllll-1)<<4;
                pathbuff9ptr++;
                if (lIIlIlIIII->secondy!=0xff)
                {
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->secondy+params->y)*
params->height*IIlIlIllll+(1<<lIlllllIII))>>lIlllllIII)+params->dy;
                  if(IllIIIIlII[pathbuff9ptr] > ((params->height*IIlIlIllll-1)<<
4)) IllIIIIlII[pathbuff9ptr] = (params->height*IIlIlIllll-1)<<4;
                  pathbuff9ptr++;
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->secondx+params->x)*
params->width*IIlIlIllll+(1<<lIlllllIII))>>lIlllllIII)+params->dx;
                  if(IllIIIIlII[pathbuff9ptr] > ((params->width*IIlIlIllll-1)<<4
)) IllIIIIlII[pathbuff9ptr] = (params->width*IIlIlIllll-1)<<4;
                  pathbuff9ptr++;
                }
                else
                {
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firsty+params->y)*
params->height*IIlIlIllll+(1<<lIlllllIII))>>lIlllllIII)+params->dy;
                  if(IllIIIIlII[pathbuff9ptr] > ((params->height*IIlIlIllll-1)<<
4)) IllIIIIlII[pathbuff9ptr] = (params->height*IIlIlIllll-1)<<4;
                  pathbuff9ptr++;
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firstx+params->x)*
params->width*IIlIlIllll+(1<<lIlllllIII))>>lIlllllIII)+params->dx;
                  if(IllIIIIlII[pathbuff9ptr] > ((params->width*IIlIlIllll-1)<<4
)) IllIIIIlII[pathbuff9ptr] = (params->width*IIlIlIllll-1)<<4;
                  pathbuff9ptr++;
                }
            }
            IllIIIIlII[pathbuff9ptr++]=IllIIIIlII[2];
            IllIIIIlII[pathbuff9ptr++]=IllIIIIlII[3];

            IllIIIIlII[0]=0x80000000;
            IllIIIIlII[1]=0x80000000;
            IllIIIIlII[238]=0x80000000;
            IllIIIIlII[239]=0x2;

            Atopdown_newgen_multitasking(lIlllIIIlI->llllIIlIll,(BI_UBYTE *)
llllIllIlI,(params->width*IIlIlIllll+7)>>3,IllIIIIlII,pathbuff9ptr);
        }
        IIIIlIIIII = (BI_UBYTE *)params->target;
		IlIlIlIlll=(BI_INT32)(256/(IIlIlIllll*IIlIlIllll));
        for(IIIIlIlllI=0;IIIIlIlllI<params->height*IIlIlIllll;IIIIlIlllI++)
        {
            if(((IIIIlIlllI/IIlIlIllll)+params->OffsetY)>=params->BufferHeight) 
continue;
            if(((IIIIlIlllI/IIlIlIllll)+params->OffsetY)<0) continue;
            for(lIIlIIIlll=0;lIIlIIIlll<params->width*IIlIlIllll;lIIlIIIlll++)
            {
                if(((lIIlIIIlll/IIlIlIllll)+params->OffsetX-IlIlIlllII)>=params
->BufferWidth) continue;
                if(((lIIlIIIlll/IIlIlIllll)+params->OffsetX-IlIlIlllII)<0) 
continue;
		if(llllIllIlI[IIIIlIlllI * ((params->width*IIlIlIllll+7)>>3) + (((lIIlIIIlll+8
)>>3)-1)] & (1<<(7-(lIIlIIIlll%8))))
                {
		    lIlllIlIIl=(BI_INT32)((((IIIIlIlllI/IIlIlIllll)+params->OffsetY)*params->
pitch+(lIIlIIIlll/IIlIlIllll))+ params->OffsetX - IlIlIlllII);
		    if(lIlllIlIIl<0) continue;
                    if(((BI_UINT16)IIIIlIIIII[lIlllIlIIl]+IlIlIlIlll)<=(
BI_UINT16)255)
			IIIIlIIIII[lIlllIlIIl]=(BI_UBYTE)(IIIIlIIIII[lIlllIlIIl]+IlIlIlIlll);
                    else
                        IIIIlIIIII[lIlllIlIIl]=255;
                }    
            }    
        }

    }else{     
        lIIllIlIII->pitch = params->pitch;
        lIIllIlIII->lllIlIIIIIl = params->BufferHeight;
        lIIllIlIII->llIIlIIIll = (BI_BYTE *)params->target;
        lIIllIlIII->OffsetX = params->OffsetX;
        lIIllIlIII->OffsetY = params->OffsetY;

        x = (BI_INT16)(params->x + (params->dx<<8)/params->width);
        y = (BI_INT16)(params->y + (params->dy<<8)/params->height);
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
        lIIllIlIII->lIlIllllIl = params->StrokeWidth;
#endif
#if BI_BEARING_POSITION_SUPPORT
        x = (BI_INT16)(params->x - (params->bearingx<<8)/params->width);
        y = params->y;
	lIIIIIIIlIl(
               (lIIIllIlll*)raster,
               (BI_BYTE*)params->target,
               params->pitch,
               params->height,
               params->width,
               x,y,
               params->dx,params->dy,
               params->cdx,params->cdy,
               (BI_BYTE*)params->source,
               params->ras_count,
               params->base_size,
               params->flags&0x2?1:0,      
               params);
#else
        lIIIIIIIlIl(
               (lIIIllIlll*)raster,
               (BI_BYTE*)params->target,
               params->pitch,
               params->height,
               params->width,
               x,y,
               params->dx,params->dy,
               params->cdx,params->cdy,
               (BI_BYTE*)params->source,
               params->ras_count,
               params->base_size,
               params->flags&0x2?1:0,      
               params);
#endif
        
    }
    return 0;
}

extern int
llIlIlllIII( BI_Raster* raster,
                      BI_UINT32  mode,
                      BI_VOID*   args )
{
    typedef struct{
        BI_INT16 Density;
        BI_INT16 lIIIIlIIII;
        BI_INT16 FontType;
        BI_INT16 LetterSize;
    } IlIllIIlIl;

    lIIIllIlll *lIIllIlIII=(lIIIllIlll*)raster;
    IlIllIIlIl *arg = (IlIllIIlIl*)args; 
    
    MFONT_UNUSED(mode);
    lIIllIlIII->Density = arg->Density;
    lIIllIlIII->lIIIIlIIII = arg->lIIIIlIIII;
    lIIllIlIII->FontType = arg->FontType;
    lIIllIlIII->LetterSize = arg->LetterSize;
    return 0;
}                      


BI_VOID
IlIIIIlIlIl( BI_Raster       raster,
                      BI_UBYTE*  pool_base,
                      BI_UINT32   pool_size )
{
	lIIIllIlll  *lIIllIlIII=(lIIIllIlll*)raster;
	
	MFONT_UNUSED(pool_base);
	IlIllIlIlII(pool_size,(BI_UINT16*)lIIllIlIII->IIllIIlIII,pool_size,lIIllIlIII->
IIIllIIlIl);
}

BI_VOID
llIIIllllII(BI_Raster* raster)
{
    
    lIIIllIlll  *lIIllIlIII=(lIIIllIlll*)raster;

#ifdef lIIllIIIIl
    IllllIlIlI(lIIllIlIII->height,lIIllIlIII->width,(BI_UINT16 *)lIIllIlIII->
IIllIIlIII,lIIllIlIII->pitch,(BI_UBYTE*)lIIllIlIII->llIIlIIIll,lIIllIlIII->pitch
,lIIllIlIII->lllIlIIIIIl,256,
        lIIllIlIII->IIIllIIlIl,lIIllIlIII->OffsetX,lIIllIlIII->OffsetY,
lIIllIlIII->Density,lIIllIlIII->lIIIIlIIII,lIIllIlIII->IIlIIIIllI);
#else
    IllllIlIlI(lIIllIlIII->height,(BI_UINT16 *)lIIllIlIII->IIllIIlIII,lIIllIlIII
->pitch,(BI_UBYTE*)lIIllIlIII->llIIlIIIll,lIIllIlIII->pitch,lIIllIlIII->
lllIlIIIIIl,256,lIIllIlIII->IIIllIIlIl,lIIllIlIII->OffsetX,lIIllIlIII->OffsetY,
lIIllIlIII->Density,lIIllIlIII->lIIIIlIIII,lIIllIlIII->IIlIIIIllI);
#endif
}



const BI_Raster_Funcs  bi_gray_raster =
{
     BI_GLYPH_BEZIER_CURVE,
    { 0,0,0 } ,
    (BI_Raster_New_Func)      IIIllIlllII,
    (BI_Raster_Reset_Func)    IlIIIIlIlIl,
    (BI_Raster_Set_Mode_Func) llIlIlllIII,
    (BI_Raster_Render_Func)   IlIlIIIIllI,
    (BI_Raster_Done_Func)     llIIIllllII,
};


 


