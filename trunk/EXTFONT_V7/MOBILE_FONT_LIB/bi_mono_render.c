

#include "bi_mono_render.h"
#include "newgentasking.h"

#if BI_LINE_PATTERN_SUPPORT
#include "bi_pattern.h"
#endif



#ifndef MFONT_UNUSED
#define MFONT_UNUSED( arg )  ( (arg) = (arg) )
#endif

#define llIlIIllll       0
#define lIlIIIlIlll      1
#define lllIIlIlII         0
#define IIIlIIIllII 32
#define IlIIIIIIlII 64
#define lIllIIIlIIl 88


#define Ar_ABS(x) (((x)<0) ? (-(x)) : (x))


extern BI_VOID lIIIIlIIIl(BI_INT32 IlIlllIlIl,BI_INT32 lIIIIlIlIl,BI_INT32 
IIIIlIIlIl,BI_INT32 lllIllllll,BI_INT32 lIIIIIIlIl,BI_INT32 llIlIlIlIl,BI_INT16*
 IIllIlIIll,BI_INT32* IIIlIIlIlI,BI_BYTE* IllIIIlIIIl);

#ifdef FOR_DEVELOP_TOOL
BI_INT16 IIlIIIIlIl;
#endif

#if BI_TRANSFORM_SUPPORT
BI_INT16
IIllllIIII( BI_INT16  a,
           BI_INT16  IlIllIIIIl )
{
    BI_INT16 c,s = 1;
    if ( a < 0 ) {  s = -1; a =(BI_INT16) -a; }
    if ( IlIllIIIIl < 0 ) {  s =(BI_INT16) -s; IlIllIIIIl =(BI_INT16) -
IlIllIIIIl; }
    c = (BI_INT16)( ( (BI_INT32)a * IlIllIIIIl + 0x200L ) >> 10 );
    return (BI_INT16)(( s > 0 ) ? c : -c) ;
}

BI_VOID
lIIIIIIIIl( BI_INT16 *x ,BI_INT16 *y,
                     BI_Matrix*  matrix )
{
    BI_INT16 IlIIIIlIIlI, IlIIllIIlIl;
    IlIIIIlIIlI = (BI_INT16)(IIllllIIII(*x,matrix->xx)+IIllllIIII(*y,matrix->xy)
);
    IlIIllIIlIl = (BI_INT16)(IIllllIIII(*x,matrix->yx)+IIllllIIII(*y,matrix->yy)
);
    *x = IlIIIIlIIlI;
    *y = IlIIllIIlIl;
}
#endif

typedef struct  IlIIlIlIlll
{
    BI_VOID* memory;
    BI_BYTE patternL[8];
    BI_BYTE patternR[8];
    BI_UBYTE xl,xr;
    BI_INT16 type; 
     
    BI_BYTE* ip;
    PTArVarGlobalAll_forCurvGen llllIIlIll;
} IIllIIlIlI;

BI_VOID  llIIllIIll(IIllIIlIlI *IlIlIIlIIl,BI_INT16 llIIIlIlIl)
{
    if (llIIIlIlIl) {
        *IlIlIIlIIl->ip++ |= IlIlIIlIIl->xl;
        while (--llIIIlIlIl)
            *IlIlIIlIIl->ip++ = (BI_BYTE)(BI_UBYTE)0xff;
        *IlIlIIlIIl->ip |= IlIlIIlIIl->xr;
    } else
        *IlIlIIlIIl->ip |= (IlIlIIlIIl->xl & IlIlIIlIIl->xr);
    return;
}

BI_VOID  IIIIlIIlII(IIllIIlIlI *IlIlIIlIIl,BI_INT16 llIIIlIlIl)
{
    if (llIIIlIlIl) {
        *IlIlIIlIIl->ip++ = (BI_BYTE)((*IlIlIIlIIl->ip)&(~IlIlIIlIIl->xl));
        while (--llIIIlIlIl)
            *IlIlIIlIIl->ip++ = (BI_BYTE)(BI_UBYTE)0x00;
        *IlIlIIlIIl->ip = (BI_BYTE)((*IlIlIIlIIl->ip)&(~IlIlIIlIIl->xr));
    } else{
        *IlIlIIlIIl->ip = (BI_BYTE)((*IlIlIIlIIl->ip)&(~(IlIlIIlIIl->xl & 
IlIlIIlIIl->xr)));
    }
    return;
}

BI_VOID IllllIllIl(IIllIIlIlI *IlIlIIlIIl,BI_INT32 x,BI_INT32 y,BI_INT16 
IlIllllllI,BI_INT16 llIlIlIlll,BI_BYTE* llIIlIIIll,BI_INT16 widthB,BI_INT16 
lIIIlIIlll,BI_INT16 lllllIlIII,BI_INT16 BoldValueS)
{
    BI_INT32 llIllIllIl;
    BI_INT16 llIIIlIlIl;

    MFONT_UNUSED(BoldValueS);

    IlIlIIlIIl->xl = IlIlIIlIIl->patternL[((BI_INT16)x) & 0x0007];
    if(x+lIIIlIIlll-1>=llIlIlIlll){
#ifdef FOR_DEVELOP_TOOL
        IIlIIIIlIl |= 0x0002;
#endif
        IlIlIIlIIl->xr = IlIlIIlIIl->patternR[((BI_INT16)llIlIlIlll-1) & 0x0007]
;
        llIIIlIlIl = (BI_INT16)((((llIlIlIlll-1)+8) >> 3) - ((x + 8) >> 3));
    }else{
#ifdef FOR_DEVELOP_TOOL
        if(x+lIIIlIIlll-1<0)
            IIlIIIIlIl |= 0x0001;
#endif
        IlIlIIlIIl->xr = IlIlIIlIIl->patternR[((BI_INT16)x+lIIIlIIlll-1) & 
0x0007];
        llIIIlIlIl = (BI_INT16)(((x+lIIIlIIlll+7) >> 3) - ((x + 8) >> 3 ));
    }

    llIllIllIl = y+lllllIlIII;

    while(y<llIllIllIl)
    {
        if(y>=IlIllllllI)
        {
#ifdef FOR_DEVELOP_TOOL
            IIlIIIIlIl |= 0x0008;
#endif
            break;
        }
        if(y<0)
        {
#ifdef FOR_DEVELOP_TOOL
            IIlIIIIlIl |= 0x0004;
#endif
            break;
        }
        IlIlIIlIIl->ip = (BI_BYTE *)((llIIlIIIll+y*widthB) + (x>>3));
        y++;
        if(IlIlIIlIIl->type == llIlIIllll)
            llIIllIIll(IlIlIIlIIl,llIIIlIlIl);
        else{
            IIIIlIIlII(IlIlIIlIIl,llIIIlIlIl);
        }
    }
    return;
}

#ifdef lIlIllIIlI
BI_VOID lllllIlIIl(BI_INT32 x,BI_INT32 y,BI_INT16 IlIllllllI,BI_INT16 llIlIlIlll
,BI_BYTE* llIIlIIIll,BI_INT16 widthB,BI_BYTE* llllIlllll)
{
    int xx,yy;

    if(llllIlllll[4]!=0)
    {
        xx = x; yy = y;
        llIIlIIIll[yy * widthB + (((xx+8)>>3)-1)] |= (1<<(7-(xx%8)));
    }
    if(llllIlllll[0]!=0)
    {
        xx = x-1; yy = y-1;
        if((xx>=0)&&(yy>=0)) llIIlIIIll[yy * widthB + (((xx+8)>>3)-1)] |= (1<<(7
-(xx%8)));
    }
    if(llllIlllll[1]!=0)
    {
        xx = x; yy = y-1;
        if(yy>=0) llIIlIIIll[yy * widthB + (((xx+8)>>3)-1)] |= (1<<(7-(xx%8)));
    }
    if(llllIlllll[2]!=0)
    {
        xx = x+1; yy = y-1;
        if((xx<llIlIlIlll)&&(yy>=0)) llIIlIIIll[yy * widthB + (((xx+8)>>3)-1)] 
|= (1<<(7-(xx%8)));
    }
    if(llllIlllll[3]!=0)
    {
        xx = x-1; yy = y;
        if(xx>=0) llIIlIIIll[yy * widthB + (((xx+8)>>3)-1)] |= (1<<(7-(xx%8)));
    }
    if(llllIlllll[5]!=0)
    {
        xx = x+1; yy = y;
        if(xx<llIlIlIlll) llIIlIIIll[yy * widthB + (((xx+8)>>3)-1)] |= (1<<(7-(
xx%8)));
    }
    if(llllIlllll[6]!=0)
    {
        xx = x-1; yy = y+1;
        if((xx>=0)&&(yy<IlIllllllI)) llIIlIIIll[yy * widthB + (((xx+8)>>3)-1)] 
|= (1<<(7-(xx%8)));
    }
    if(llllIlllll[7]!=0)
    {
        xx = x; yy = y+1;
        if(yy<IlIllllllI) llIIlIIIll[yy * widthB + (((xx+8)>>3)-1)] |= (1<<(7-(
xx%8)));
    }
    if(llllIlllll[8]!=0)
    {
        xx = x+1; yy = y+1;
        if((xx<llIlIlIlll)&&(yy<IlIllllllI)) llIIlIIIll[yy * widthB + (((xx+8)>>
3)-1)] |= (1<<(7-(xx%8)));
    }
}

BI_VOID llIlIllllIl(BI_INT32 x,BI_INT32 y,BI_INT16 IlIllllllI,BI_INT16 
llIlIlIlll,BI_BYTE* llIIlIIIll,BI_INT16 widthB,BI_INT16 IlIIIIIIlI)
{
    llIIlIIIll[y * widthB + (((x+8)>>3)-1)] |= (1<<(7-(x%8)));
}

BI_VOID IllIlIllIII(BI_INT32 x,BI_INT32 y,BI_INT16 IlIllllllI,BI_INT16 
llIlIlIlll,BI_BYTE* llIIlIIIll,BI_INT16 widthB,BI_INT16 IlIIIIIIlI)
{
    BI_BYTE lIIllIIIlIl[9]={0,0,0,
                         0,1,1,
                         0,1,1};
    BI_BYTE llIlllllll[9]={0,1,0,
                         1,1,0,
                         0,0,0};
    BI_BYTE llIIIlIllll[9]={0,1,0,
                         1,0,0,
                         0,0,0};
    BI_BYTE lIlIlllllII[9]={0,0,1,
                         0,1,1,
                         0,0,0};
    BI_BYTE lIIIIlllll[9]={0,1,0,
                         0,1,1,
                         0,0,0};
    BI_BYTE lllIIlIlIll[9]={0,1,0,
                         0,0,1,
                         0,0,0};
    BI_BYTE lIlIIIIllIl[9]={0,0,0,
                         0,1,0,
                         1,1,0};
    BI_BYTE llllIIllIl[9]={0,0,0,
                         0,1,0,
                         0,1,1};
    BI_BYTE IllIIIIIlII[9]={0,0,0,
                         1,1,0,
                         0,1,0};
    BI_BYTE IIIIlIIIIIl[9]={0,0,0,
                         1,0,0,
                         0,1,0};
    BI_BYTE IlIlIllIll[9]={0,0,0,
                         0,1,1,
                         0,0,1};
    BI_BYTE IlllllIlIlI[9]={0,0,0,
                         0,1,1,
                         0,1,0};
    BI_BYTE IllIIllIllI[9]={0,0,0,
                         0,0,1,
                         0,1,0};                     
    switch(IlIIIIIIlI)
    {
        case 0: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
lIIllIIIlIl); break;
        case 1: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
llIlllllll); break;
        case 2: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
lIlIlllllII); break;
        case 3: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
lIIIIlllll); break;
        case 4: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
lIlIIIIllIl); break;
        case 5: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
llllIIllIl); break;
        case 6: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
IllIIIIIlII); break;
        case 7: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
IlIlIllIll); break;
        case 8: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
IlllllIlIlI); break;
        case 11:lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
llIIIlIllll); break;
        case 13:lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
lllIIlIlIll); break;
        case 16:lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
IIIIlIIIIIl); break;
        case 18:lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
IllIIllIllI); break;
    }
}

BI_VOID lIlIIllllII(BI_INT32 x,BI_INT32 y,BI_INT16 IlIllllllI,BI_INT16 
llIlIlIlll,BI_BYTE* llIIlIIIll,BI_INT16 widthB,BI_INT16 IlIIIIIIlI)
{
    BI_BYTE lIIllIIIlIl[9]={1,1,1,
                         1,1,1,
                         1,1,1};
    BI_BYTE llIlllllll[9]={0,1,1,
                         1,1,0,
                         1,0,0};
    BI_BYTE lIlIlllllII[9]={1,0,1,
                         1,1,1,
                         0,0,0};
    BI_BYTE lIIIIlllll[9]={1,1,0,
                         0,1,1,
                         0,0,1};
    BI_BYTE lIlIIIIllIl[9]={1,1,0,
                         0,1,0,
                         1,1,0};
    BI_BYTE llllIIllIl[9]={0,1,1,
                         0,1,0,
                         0,1,1};
    BI_BYTE IllIIIIIlII[9]={1,0,0,
                         1,1,0,
                         0,1,1};
    BI_BYTE IlIlIllIll[9]={0,0,0,
                         1,1,1,
                         1,0,1};
    BI_BYTE IlllllIlIlI[9]={0,0,1,
                         0,1,1,
                         1,1,0};
    switch(IlIIIIIIlI)
    {
        case 0: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
lIIllIIIlIl); break;
        case 11:
        case 1: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
llIlllllll); break;
        case 2: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
lIlIlllllII); break;
        case 13:
        case 3: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
lIIIIlllll); break;
        case 4: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
lIlIIIIllIl); break;
        case 5: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
llllIIllIl); break;
        case 16:
        case 6: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
IllIIIIIlII); break;
        case 7: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
IlIlIllIll); break;
        case 18:
        case 8: lllllIlIIl(x,y,IlIllllllI,llIlIlIlll,llIIlIIIll,widthB,
IlllllIlIlI); break;
    }
}

#endif

BI_VOID IlIllIIIIIl(IIllIIlIlI *IlIlIIlIIl,BI_INT32 x,BI_INT32 y,BI_INT16 
IlIllllllI,BI_INT16 llIlIlIlll,BI_BYTE* llIIlIIIll,BI_INT16 widthB,BI_INT16 
lIIIlIIlll,BI_INT16 lllllIlIII,BI_INT16 BoldValueS)
{
    BI_INT32 llIllIllIl;
    BI_INT16 llIIIlIlIl;

    MFONT_UNUSED(BoldValueS);

    IlIlIIlIIl->xl = IlIlIIlIIl->patternL[((BI_INT16)x) & 0x0007];
    
    if(x+lIIIlIIlll-2>=llIlIlIlll){ 
#ifdef FOR_DEVELOP_TOOL
        IIlIIIIlIl |= 0x0002;
#endif
        IlIlIIlIIl->xr = IlIlIIlIIl->patternR[((BI_INT16)llIlIlIlll-1) & 0x0007]
;
        llIIIlIlIl = (BI_INT16)((((llIlIlIlll-1)+8) >> 3) - ((x + 8) >> 3));
    }else{
#ifdef FOR_DEVELOP_TOOL
        if(x+lIIIlIIlll-1<0)
            IIlIIIIlIl |= 0x0001;
#endif

        IlIlIIlIIl->xr = IlIlIIlIIl->patternR[((BI_INT16)x+lIIIlIIlll-2) & 
0x0007]; 
        llIIIlIlIl = (BI_INT16)(((x+lIIIlIIlll-1+7) >> 3) - ((x + 8) >> 3)); 


    }

    llIllIllIl = y+lllllIlIII;

    while(y<llIllIllIl)
    {
        if(y>=IlIllllllI)
        {
#ifdef FOR_DEVELOP_TOOL
            IIlIIIIlIl |= 0x0008;
#endif
            break;
        }
        if(y<0)
        {
#ifdef FOR_DEVELOP_TOOL
            IIlIIIIlIl |= 0x0004;
#endif
            break;
        }
        IlIlIIlIIl->ip = (BI_BYTE *)((llIIlIIIll+y*widthB) + (x>>3));
        y++;
        if(IlIlIIlIIl->type == llIlIIllll)
            llIIllIIll(IlIlIIlIIl,llIIIlIlIl);
        else
            IIIIlIIlII(IlIlIIlIIl,llIIIlIlIl);
    }
    return;
}

BI_VOID IlllIIllIII(IIllIIlIlI *IlIlIIlIIl,BI_INT32 x,BI_INT32 y,BI_INT16 
IlIllllllI,BI_INT16 llIlIlIlll,BI_BYTE* llIIlIIIll,BI_INT16 widthB,BI_INT16 
lIIIlIIlll,BI_INT16 lllllIlIII,BI_INT16 BoldValueS)
{
    BI_INT32 llIllIllIl;
    BI_INT16 llIIIlIlIl;

    MFONT_UNUSED(BoldValueS);

    IlIlIIlIIl->xl = IlIlIIlIIl->patternL[((BI_INT16)x) & 0x0007];
    if(x+lIIIlIIlll-1>=llIlIlIlll){
#ifdef FOR_DEVELOP_TOOL
        IIlIIIIlIl |= 0x0002;
#endif
        IlIlIIlIIl->xr = IlIlIIlIIl->patternR[((BI_INT16)llIlIlIlll-1) & 0x0007]
;
        llIIIlIlIl = (BI_INT16)((((llIlIlIlll-1)+8) >> 3) - ((x + 8) >> 3));
    }else{
#ifdef FOR_DEVELOP_TOOL
        if(x+lIIIlIIlll-1<0)
            IIlIIIIlIl |= 0x0001;
#endif
        IlIlIIlIIl->xr = IlIlIIlIIl->patternR[((BI_INT16)x+lIIIlIIlll-1) & 
0x0007];
        llIIIlIlIl = (BI_INT16)(((x+lIIIlIIlll+7) >> 3) - ((x + 8) >> 3 ));
    }

    llIllIllIl = y+lllllIlIII-1;

    while(y<llIllIllIl)
    {
        if(y>=IlIllllllI)
        {
#ifdef FOR_DEVELOP_TOOL
            IIlIIIIlIl |= 0x0008;
#endif
            break;
        }
        if(y<0)
        {
#ifdef FOR_DEVELOP_TOOL
            IIlIIIIlIl |= 0x0004;
#endif
            break;
        }
        IlIlIIlIIl->ip = (BI_BYTE *)((llIIlIIIll+y*widthB) + (x>>3));
        y++;
        if(IlIlIIlIIl->type == llIlIIllll)
            llIIllIIll(IlIlIIlIIl,llIIIlIlIl);
        else
            IIIIlIIlII(IlIlIIlIIl,llIIIlIlIl);
    }
    return;
}


BI_VOID IlIlIllIIII(IIllIIlIlI *IlIlIIlIIl,BI_INT32 x,BI_INT32 y,BI_INT16 
IlIllllllI,BI_INT16 llIlIlIlll,BI_BYTE* llIIlIIIll,BI_INT16 widthB)
{
    IlIlIIlIIl->xl = IlIlIIlIIl->patternL[((BI_INT16)x) & 0x0007];
    IlIlIIlIIl->xr = IlIlIIlIIl->patternR[((BI_INT16)x) & 0x0007];
    IlIlIIlIIl->ip = (BI_BYTE *)((llIIlIIIll+y*widthB) + (x>>3));
    if(IlIlIIlIIl->type == llIlIIllll)
        llIIllIIll(IlIlIIlIIl,0);
    else
        IIIIlIIlII(IlIlIIlIIl,0);
#ifdef FOR_DEVELOP_TOOL
    if(x<0)        IIlIIIIlIl |= 0x0001;
    if(x=llIlIlIlll)       IIlIIIIlIl |= 0x0002;
    if(y<0)        IIlIIIIlIl |= 0x0004;
    if(y>=IlIllllllI)      IIlIIIIlIl |= 0x0008;
#else
    MFONT_UNUSED(IlIllllllI);
    MFONT_UNUSED(llIlIlIlll);
#endif
    return;
}

#if 0
BI_VOID lIllIlllllI(BI_INT16 x1,BI_INT16 y1,BI_INT16 x3,BI_INT16 y3,
                            BI_INT16 IlIIllIlll,BI_INT16 IIllllIllI,BI_INT16 
IIIlIIIIlI,BI_INT16 IIIIIllIII,
                            BI_INT16 IlIllllllI,BI_INT16 llIlIlIlll,
                            BI_INT16* IIllIlIIll,BI_INT32* IIIlIIlIlI,BI_BYTE* 
llIIIIllll,BI_VOID* IIllIlllll)
{
    BI_BYTE*  IIllllIlII = (char*)IIllIlllll;
    BI_INT16  llIIIlIIII=0;
    BI_INT16  IlIIIlllII,lIIIIIIIlI,llIIllIlII;
    BI_INT16  IIlIlllllI,lllIIIIllI,IIIlIIIlll,IllllIIlIl;
    BI_INT16  llllllIlll,llIllIIlll,lIIllIllll,lIIllllIIl,IlllIIlIll,lllIIllIlI,
llIllIIIll,IlIlIlIlIII;
    BI_INT32    IIIIlIlllI,lIIlIIIlll;
    BI_INT16  IIIllIIlll;
    BI_INT16  IIIIIIllll,IllIIIIllI,IllIllllllI;

    IIIIIIllll = IIllllIlII[0];  
    IllIIIIllI = IIllllIlII[1];  
    IllIllllllI = IIllllIlII[2];  
    IIllllIlII = IIllllIlII+3;

    *IIIlIIlIlI=0;

    if(Ar_ABS(x3-x1)>Ar_ABS(y3-y1)) llIIIlIIII=1;

    if((x3>=x1)&&(y3>=y1))       llIIllIlII=0;
    else if ((x3>=x1)&&(y3<y1))  llIIllIlII=1;
    else if ((x3<=x1)&&(y3<=y1)) llIIllIlII=0;
    else if ((x3<=x1)&&(y3>y1))  llIIllIlII=1;

    if(x3>=x1) { IIlIlllllI = x1; IIIlIIIlll = x3; IlIIIlllII=0; }
    else       { IIlIlllllI = x3; IIIlIIIlll = x1; IlIIIlllII=1; }

    if(y3>=y1) { lllIIIIllI = y1; IllllIIlIl = y3; lIIIIIIIlI=0; }
    else       { lllIIIIllI = y3; IllllIIlIl = y1; lIIIIIIIlI=1; }

    llllllIlll = IIIlIIIlll - IIlIlllllI + 1;
    llIllIIlll = IllllIIlIl - lllIIIIllI + 1;

    if((llllllIlll==0)&&(llIllIIlll==0)) return;

    if(llllllIlll==llIllIIlll)
    {
        llllllIlll = IllIIIIllI;
        llIllIIlll = IIIIIIllll;
    }else if(llIIIlIIII)
    {
        llIllIIlll = (llIllIIlll*IIIIIIllll)/llllllIlll;
        llllllIlll = IllIIIIllI-1;
    }else{
        llllllIlll = (llllllIlll*IllIIIIllI)/llIllIIlll;
        llIllIIlll = IIIIIIllll-1;
    }

    IIIllIIlll = -1;
    for(IIIIlIlllI=0;IIIIlIlllI<IllIllllllI;IIIIlIlllI++)
    {
        lIIllIllll = IIllllIlII[IIIIlIlllI*IllIIIIllI*2+(IllIIIIllI*2-2)];
        lIIllllIIl = IIllllIlII[IIIIlIlllI*IllIIIIllI*2+(IllIIIIllI*2-1)];
        if((llllllIlll==lIIllIllll)&&(llIllIIlll==lIIllllIIl))
        {
            IIIllIIlll=IIIIlIlllI;
            break;
        }
    }

    if(IIIllIIlll==-1) return;

    llIllIIIll = Ar_ABS(IIIlIIIIlI-IlIIllIlll);
    IlIlIlIlIII = Ar_ABS(IIIIIllIII-IIllllIllI);

    for(IIIIlIlllI=0;IIIIlIlllI<IllIIIIllI;IIIIlIlllI++)
    {
        IlllIIlIll = IIllllIlII[IIIllIIlll*IllIIIIllI*2+IIIIlIlllI*2];
        lllIIllIlI = IIllllIlII[IIIllIIlll*IllIIIIllI*2+IIIIlIlllI*2+1];

        if((IlllIIlIll>llIllIIIll)||(lllIIllIlI>IlIlIlIlIII)) return;
        
        if(llIIllIlII) IlllIIlIll=llIllIIIll-IlllIIlIll;
        if(IlIIIlllII)
        {
            IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)IlllIIlIll-llIllIIIll+
IlIIllIlll;
        }else{
            IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)IlllIIlIll+IlIIllIlll;
        }
        if(lIIIIIIIlI)
        {
            IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)lllIIllIlI-IlIlIlIlIII+
IIllllIllI;
        }else{
            IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)lllIIllIlI+IIllllIllI;
        }
        (*IIIlIIlIlI)++;
    }
}


BI_VOID lIIllIIlIll(BI_INT16 x1,BI_INT16 y1,BI_INT16 x3,BI_INT16 y3,
                             BI_INT16 IlIIllIlll,BI_INT16 IIllllIllI,BI_INT16 
IIIlIIIIlI,BI_INT16 IIIIIllIII,
                             BI_INT16 IlIllllllI,BI_INT16 llIlIlIlll,
                             BI_INT16* IIllIlIIll,BI_INT32* IIIlIIlIlI,BI_BYTE* 
llIIIIllll,BI_VOID* IIllIlllll)
{
    BI_BYTE*  IIllllIlII = (char*)IIllIlllll;
    BI_INT32*  IIIIllIIlI;
    BI_INT16  llIIIlIIII=0;
    BI_INT16  IlIIIlllII,lIIIIIIIlI,llIIllIlII;
    BI_INT16  IIlIlllllI,lllIIIIllI,IIIlIIIlll,IllllIIlIl;
    BI_INT16  llllllIlll,llIllIIlll,lIIllIllll,lIIllllIIl,IlllIIlIll,lllIIllIlI;
    BI_INT32    IIIIlIlllI,lIIlIIIlll;
    BI_INT16  IIIllIIlll;
    BI_INT16  IIlIlIIlIl,IIIllIIllI,lIlIlIlIll;

    IIlIlIIlIl = IIllllIlII[0];  

    *IIIlIIlIlI=0;

    if(Ar_ABS(IIIlIIIIlI-IlIIllIlll)>Ar_ABS(IIIIIllIII-IIllllIllI)) llIIIlIIII=1
;

    if((IIIlIIIIlI>=IlIIllIlll)&&(IIIIIllIII>=IIllllIllI))       llIIllIlII=0;
    else if ((IIIlIIIIlI>=IlIIllIlll)&&(IIIIIllIII<IIllllIllI))  llIIllIlII=1;
    else if ((IIIlIIIIlI<=IlIIllIlll)&&(IIIIIllIII<=IIllllIllI)) llIIllIlII=0;
    else if ((IIIlIIIIlI<=IlIIllIlll)&&(IIIIIllIII>IIllllIllI))  llIIllIlII=1;

    if(IIIlIIIIlI>=IlIIllIlll) { IIlIlllllI = IlIIllIlll; IIIlIIIlll = 
IIIlIIIIlI; IlIIIlllII=0; }
    else         { IIlIlllllI = IIIlIIIIlI; IIIlIIIlll = IlIIllIlll; IlIIIlllII=
1; }

    if(IIIIIllIII>=IIllllIllI) { lllIIIIllI = IIllllIllI; IllllIIlIl = 
IIIIIllIII; lIIIIIIIlI=0; }
    else         { lllIIIIllI = IIIIIllIII; IllllIIlIl = IIllllIllI; lIIIIIIIlI=
1; }

    llllllIlll = IIIlIIIlll - IIlIlllllI;
    llIllIIlll = IllllIIlIl - lllIIIIllI;

    if((llllllIlll==0)&&(llIllIIlll==0)) return;

    if(llIIIlIIII)
    {
        lIlIlIlIll = llllllIlll+1;
        IIIllIIllI = IIllllIlII[(IIlIlIIlIl-lIlIlIlIll)*6+1];
        IIIIllIIlI = IIllllIlII+((IIlIlIIlIl-lIlIlIlIll)*6+2);
        if(IIIIllIIlI==-1) return;
        IIllllIlII += IIIIllIIlI[0];
        IIllllIlII+=(llIllIIlll*IIIllIIllI);
    }else{
        lIlIlIlIll = llIllIIlll+1;
        IIIllIIllI = IIllllIlII[(IIlIlIIlIl-lIlIlIlIll)*6+1];
        IIIIllIIlI = IIllllIlII+((IIlIlIIlIl-lIlIlIlIll)*6+2);
        if(IIIIllIIlI==-1) return;
        IIllllIlII += IIIIllIIlI[0];
        IIllllIlII+=(((lIlIlIlIll*2-1)-llllllIlll-1)*IIIllIIllI);
    }
    
    for(IIIIlIlllI=0;IIIIlIlllI<IIIllIIllI/2;IIIIlIlllI++)
    {
        IlllIIlIll = IIllllIlII[IIIIlIlllI*2];
        lllIIllIlI = IIllllIlII[IIIIlIlllI*2+1];

        if((IlllIIlIll==-1)||(lllIIllIlI==-1)) continue;
        
        if(llIIllIlII) IlllIIlIll=llllllIlll-IlllIIlIll;
        if(IlIIIlllII)
        {
            IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)IlllIIlIll-llllllIlll+
IlIIllIlll;
        }else{
            IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)IlllIIlIll+IlIIllIlll;
        }
        if(lIIIIIIIlI)
        {
            IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)lllIIllIlI-llIllIIlll+
IIllllIllI;
        }else{
            IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)lllIIllIlI+IIllllIllI;
        }
        (*IIIlIIlIlI)++;
    }
}
#endif

#if BI_LINE_PATTERN_SUPPORT
BI_VOID lllIIlIlIlI(BI_INT16 IlIIllIlll,BI_INT16 IIllllIllI,BI_INT16 IIIlIIIIlI,
BI_INT16 IIIIIllIII,
                                 BI_INT16* IIllIlIIll,BI_INT32* IIIlIIlIlI)
{
    BI_BYTE*  IIllllIlII;
    BI_INT16  llIIIlIIII=0;
    BI_INT16  IlIIIlllII,lIIIIIIIlI,llIIllIlII=0;
    BI_INT16  IIlIlllllI,lllIIIIllI,IIIlIIIlll,IllllIIlIl;
    BI_INT16  llllllIlll,llIllIIlll,IlllIIlIll,lllIIllIlI;
    BI_INT32  IIIIlIlllI;
    BI_INT16  IIIllIIllI,lIlIlIlIll;

    *IIIlIIlIlI=0;

    if(Ar_ABS(IIIlIIIIlI-IlIIllIlll)>Ar_ABS(IIIIIllIII-IIllllIllI)) llIIIlIIII=1
;

    if((IIIlIIIIlI>=IlIIllIlll)&&(IIIIIllIII>=IIllllIllI))       llIIllIlII=0;
    else if ((IIIlIIIIlI>=IlIIllIlll)&&(IIIIIllIII<IIllllIllI))  llIIllIlII=1;
    else if ((IIIlIIIIlI<=IlIIllIlll)&&(IIIIIllIII<=IIllllIllI)) llIIllIlII=0;
    else if ((IIIlIIIIlI<=IlIIllIlll)&&(IIIIIllIII>IIllllIllI))  llIIllIlII=1;

    if(IIIlIIIIlI>=IlIIllIlll) { IIlIlllllI = IlIIllIlll; IIIlIIIlll = 
IIIlIIIIlI; IlIIIlllII=0; }
    else         { IIlIlllllI = IIIlIIIIlI; IIIlIIIlll = IlIIllIlll; IlIIIlllII=
1; }

    if(IIIIIllIII>=IIllllIllI) { lllIIIIllI = IIllllIllI; IllllIIlIl = 
IIIIIllIII; lIIIIIIIlI=0; }
    else         { lllIIIIllI = IIIIIllIII; IllllIIlIl = IIllllIllI; lIIIIIIIlI=
1; }

    llllllIlll =(BI_INT16)(IIIlIIIlll - IIlIlllllI);
    llIllIIlll =(BI_INT16)(IllllIIlIl - lllIIIIllI);

    if((llllllIlll==0)&&(llIllIIlll==0)) return;

    if(llIIIlIIII)
    {
        lIlIlIlIll = (BI_INT16)(llllllIlll+1);
        IIIllIIllI = (BI_INT16)(lIlIlIlIll*2);
        IIllllIlII = (BI_BYTE*)PATTERNS[llllllIlll];
        IIllllIlII+=(llIllIIlll*IIIllIIllI);
    }else{
        lIlIlIlIll = (BI_INT16)(llIllIIlll+1);
        IIIllIIllI = (BI_INT16)(lIlIlIlIll*2);
        IIllllIlII = (BI_BYTE*)PATTERNS[llIllIIlll];
        IIllllIlII+=(((lIlIlIlIll*2-1)-llllllIlll-1)*IIIllIIllI);
    }
    
    for(IIIIlIlllI=0;IIIIlIlllI<IIIllIIllI/2;IIIIlIlllI++)
    {
        IlllIIlIll = IIllllIlII[IIIIlIlllI*2];
        lllIIllIlI = IIllllIlII[IIIIlIlllI*2+1];

        if((IlllIIlIll==-1)||(lllIIllIlI==-1)) continue;
        
        if(llIIllIlII) IlllIIlIll=(BI_INT16)(llllllIlll-IlllIIlIll);
        if(IlIIIlllII)
        {
            IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)(IlllIIlIll-llllllIlll+
IlIIllIlll);
        }else{
            IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)(IlllIIlIll+IlIIllIlll);
        }
        if(lIIIIIIIlI)
        {
            IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)(lllIIllIlI-llIllIIlll+
IIllllIllI);
        }else{
            IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)(lllIIllIlI+IIllllIllI);
        }
        (*IIIlIIlIlI)++;
    }
}
#endif

BI_VOID
llllllIlIll(IIllIIlIlI *IlIlIIlIIl,BI_Raster_Params*  params)
{
    BI_INT32   IIIIlIlllI,lllllIllll,x1,y1,x2,y2,x3,y3,px,py;
    BI_INT16  IIlIlIlIIl,llllIIIlII,IIIIIIlIll,IlllIlllll,IIlIllIIII,llIlllIIlI;
    BI_INT32   lIlIlIlIIl;
    BI_INT16* llllIIlIIl = (BI_INT16*)IlIlIIlIIl->memory;
    BI_BYTE*  llIIIIllll= (BI_BYTE*)IlIlIIlIIl->memory+MAX_POINT_ARRAY_SIZE;
    BI_BYTE*  lIIlIllIll = (BI_BYTE*)params->source;
    BI_ControlPointType *llIIllIlll;
    BI_BYTE** cdx  = params->cdx;
    BI_BYTE** cdy  = params->cdy;
    BI_INT16  lIlllllIII = params->base_size;
    BI_INT16  IlIllllllI   = params->height;
    BI_INT16  llIlIlIlll   = params->width;
#if BI_TRANSFORM_SUPPORT
    BI_INT16  IllllIllll,llIIllIllI,IlllIIlIIl,IllIlIIlIl,IIlllIIIIl,llIllIIIII;
#endif
#ifdef llllIIlIIll
    BI_INT32 IllIlIIIII,IIlllIIlll,IIlIIlIlIl,IIllllIlll;
    IllIlIIIII=IIlllIIlll=-1;
#endif    

    if(params->ClearFlag == 1)
    {
        IlIlIIlIIl->type = lIlIIIlIlll;
    }else{
        IlIlIIlIIl->type = llIlIIllll;
    }

    for(IIIIlIlllI = 0; IIIIlIlllI< params->ras_count; IIIIlIlllI++)
    {
        llIIllIlll = (BI_ControlPointType *)( lIIlIllIll+(IIIIlIlllI*6) );
#if lllIIlIlII
        if(llIIllIlll->secondy==(BI_UBYTE)0xff)
        {
            x1 = (llIIllIlll->llIllIIIlI.x+1+params->x)*llIlIlIlll;
            y1 = (llIIllIlll->llIllIIIlI.y+1+params->y)*IlIllllllI;
            x3 = (llIIllIlll->IIIIllllIl.x+1+params->x)*llIlIlIlll;
            y3 = (llIIllIlll->IIIIllllIl.y+1+params->y)*IlIllllllI;
            lIIIIlIIIl(x1,y1,0,-32768,x3,y3,llllIIlIIl,&lIlIlIlIIl,llIIIIllll);
        }else
        {
            x1 = (llIIllIlll->llIllIIIlI.x+1+params->x)*llIlIlIlll;
            y1 = (llIIllIlll->llIllIIIlI.y+1+params->y)*IlIllllllI;
            x2 = (llIIllIlll->lIIIllIIIIl.x+1+params->x)*llIlIlIlll;
            y2 = (llIIllIlll->lIIIllIIIIl.y+1+params->y)*IlIllllllI;
            x3 = (llIIllIlll->IIIIllllIl.x+1+params->x)*llIlIlIlll;
            y3 = (llIIllIlll->IIIIllllIl.y+1+params->y)*IlIllllllI;
            lIIIIlIIIl(x1,y1,x2,y2,x3,y3,llllIIlIIl,&lIlIlIlIIl,llIIIIllll);
        }

#else
        if(llIIllIlll->secondy==(BI_UBYTE)0xff)
        {
        
            IIlIlIlIIl = (BI_INT16)(*(*cdx)++);
            IlllIlllll = (BI_INT16)(*(*cdy)++);
            IIIIIIlIll = (BI_INT16)(*(*cdx)++);
            llIlllIIlI = (BI_INT16)(*(*cdy)++);

            if ((IIlIlIlIIl&0x80)!=0)
              IIlIlIlIIl=(BI_INT16)(IIlIlIlIIl|0xff00);
            if ((IlllIlllll&0x80)!=0)
              IlllIlllll=(BI_INT16)(IlllIlllll|0xff00);
            if ((IIIIIIlIll&0x80)!=0)
              IIIIIIlIll=(BI_INT16)(IIIIIIlIll|0xff00);
            if ((llIlllIIlI&0x80)!=0)
              llIlllIIlI=(BI_INT16)(llIlllIIlI|0xff00);

#ifdef llllIIlIIll
            if((IllIlIIIII==-1)&&(IIlllIIlll==-1))
            {
                IIlIIlIlIl = (((llIIllIlll->firstx+1+params->x)*llIlIlIlll))%256
;
                IIllllIlll = (((llIIllIlll->firstx+1+params->y)*IlIllllllI))%256
;
                if(IIlIIlIlIl<128) IllIlIIIII=-IIlIIlIlIl;
                else        IllIlIIIII=IIlIIlIlIl;
                if(IIllllIlll<128) IIlllIIlll=-IIllllIlll;
                else        IIlllIIlll=IIllllIlll;
            }
            x1 = ((((llIIllIlll->firstx+1+params->x)*llIlIlIlll)+IllIlIIIII+(1<<
lIlllllIII))>>lIlllllIII) + params->dx + IIlIlIlIIl -1;
            y1 = ((((llIIllIlll->firsty+1+params->y)*IlIllllllI)+IIlllIIlll+(1<<
lIlllllIII))>>lIlllllIII) + params->dy + IlllIlllll -1;
            x3 = ((((llIIllIlll->thirdx+1+params->x)*llIlIlIlll)+IllIlIIIII+(1<<
lIlllllIII))>>lIlllllIII) + params->dx + IIIIIIlIll -1;
            y3 = ((((llIIllIlll->thirdy+1+params->y)*IlIllllllI)+IIlllIIlll+(1<<
lIlllllIII))>>lIlllllIII) + params->dy + llIlllIIlI -1;
#else

#ifdef llIllIllIlI
            x1 = ((((llIIllIlll->firstx+1+params->x)*llIlIlIlll)+(1<<(lIlllllIII
-1)))>>lIlllllIII) + params->dx + IIlIlIlIIl -1;
            y1 = ((((llIIllIlll->firsty+1+params->y)*IlIllllllI)+(1<<(lIlllllIII
-1)))>>lIlllllIII) + params->dy + IlllIlllll -1;
            x3 = ((((llIIllIlll->thirdx+1+params->x)*llIlIlIlll)+(1<<(lIlllllIII
-1)))>>lIlllllIII) + params->dx + IIIIIIlIll -1;
            y3 = ((((llIIllIlll->thirdy+1+params->y)*IlIllllllI)+(1<<(lIlllllIII
-1)))>>lIlllllIII) + params->dy + llIlllIIlI -1;
#else
            x1 = ((((llIIllIlll->firstx+1+params->x)*llIlIlIlll)+(1<<lIlllllIII)
)>>lIlllllIII) + params->dx + IIlIlIlIIl -1;
            y1 = ((((llIIllIlll->firsty+1+params->y)*IlIllllllI)+(1<<lIlllllIII)
)>>lIlllllIII) + params->dy + IlllIlllll -1;
            x3 = ((((llIIllIlll->thirdx+1+params->x)*llIlIlIlll)+(1<<lIlllllIII)
)>>lIlllllIII) + params->dx + IIIIIIlIll -1;
            y3 = ((((llIIllIlll->thirdy+1+params->y)*IlIllllllI)+(1<<lIlllllIII)
)>>lIlllllIII) + params->dy + llIlllIIlI -1;
#endif

#endif

            

#if BI_TRANSFORM_SUPPORT
            if ( ( params->matrix.xy | params->matrix.yx ) ||
                   params->matrix.xx != (BI_INT16)0x400L             ||
                   params->matrix.yy != (BI_INT16)0x400L             )
            {
                IllllIllll = (BI_INT16)(x1);
                llIIllIllI = (BI_INT16)(y1-IlIllllllI);
                IIlllIIIIl = (BI_INT16)(x3);
                llIllIIIII = (BI_INT16)(y3-IlIllllllI);
                lIIIIIIIIl( &IllllIllll , &llIIllIllI, &params->matrix );
                lIIIIIIIIl( &IIlllIIIIl , &llIllIIIII, &params->matrix );
                x1 = (BI_INT32)(IllllIllll);
                y1 = (BI_INT32)(llIIllIllI+IlIllllllI);
                x3 = (BI_INT32)(IIlllIIIIl);
                y3 = (BI_INT32)(llIllIIIII+IlIllllllI);
            }
#endif
#if BI_LINE_PATTERN_SUPPORT
            if((Ar_ABS(x3-x1)<MAX_PATTERN_SIZE)&&(Ar_ABS(y3-y1)<MAX_PATTERN_SIZE
)&&((Ar_ABS(x3-x1>=3))||(Ar_ABS(y3-y1>=3))))
                lllIIlIlIlI((BI_INT16)x1,(BI_INT16)y1,(BI_INT16)x3,(BI_INT16)y3,
llllIIlIIl,&lIlIlIlIIl);
            else
#endif
            lIIIIlIIIl(x1,y1,0,-32768,x3,y3,llllIIlIIl,&lIlIlIlIIl,llIIIIllll);
#ifdef FOR_DEVELOP_TOOL
            if(x1==x3)
                IIlIIIIlIl |= 0x0010; 
            if(y1==y3)
                IIlIIIIlIl |= 0x0020; 
#endif
        }else
        {

            IIlIlIlIIl = (BI_INT16)(*(*cdx)++);
            IlllIlllll = (BI_INT16)(*(*cdy)++);
            llllIIIlII = (BI_INT16)(*(*cdx)++);
            IIlIllIIII = (BI_INT16)(*(*cdy)++);
            IIIIIIlIll = (BI_INT16)(*(*cdx)++);
            llIlllIIlI = (BI_INT16)(*(*cdy)++);

            
            if ((IIlIlIlIIl&0x80)!=0)
              IIlIlIlIIl=(BI_INT16)(IIlIlIlIIl|0xff00);
            if ((IlllIlllll&0x80)!=0)
              IlllIlllll=(BI_INT16)(IlllIlllll|0xff00);
            if ((llllIIIlII&0x80)!=0)
              llllIIIlII=(BI_INT16)(llllIIIlII|0xff00);
            if ((IIlIllIIII&0x80)!=0)
              IIlIllIIII=(BI_INT16)(IIlIllIIII|0xff00);
            if ((IIIIIIlIll&0x80)!=0)
              IIIIIIlIll=(BI_INT16)(IIIIIIlIll|0xff00);
            if ((llIlllIIlI&0x80)!=0)
              llIlllIIlI=(BI_INT16)(llIlllIIlI|0xff00);

#ifdef llllIIlIIll
            params->dx = params->dy = 0;
            if((IllIlIIIII==-1)&&(IIlllIIlll==-1))
            {
                IIlIIlIlIl = (((llIIllIlll->firstx+1+params->x)*llIlIlIlll))%256
;
                IIllllIlll = (((llIIllIlll->firstx+1+params->y)*IlIllllllI))%256
;
                if(IIlIIlIlIl<128) IllIlIIIII=-IIlIIlIlIl;
                else        IllIlIIIII=IIlIIlIlIl;
                if(IIllllIlll<128) IIlllIIlll=-IIllllIlll;
                else        IIlllIIlll=IIllllIlll;
            }
            x1 = ((((llIIllIlll->firstx+1+params->x)*llIlIlIlll)+IllIlIIIII+(1<<
lIlllllIII))>>lIlllllIII) + params->dx + IIlIlIlIIl -1;
            y1 = ((((llIIllIlll->firsty+1+params->y)*IlIllllllI)+IIlllIIlll+(1<<
lIlllllIII))>>lIlllllIII) + params->dy + IlllIlllll -1;
            x2 = ((((llIIllIlll->secondx+1+params->x)*llIlIlIlll)+IllIlIIIII+(1
<<lIlllllIII))>>lIlllllIII) + params->dx + llllIIIlII -1;
            y2 = ((((llIIllIlll->secondy+1+params->y)*IlIllllllI)+IIlllIIlll+(1
<<lIlllllIII))>>lIlllllIII) + params->dy + IIlIllIIII -1;
            x3 = ((((llIIllIlll->thirdx+1+params->x)*llIlIlIlll)+IllIlIIIII+(1<<
lIlllllIII))>>lIlllllIII) + params->dx + IIIIIIlIll -1;
            y3 = ((((llIIllIlll->thirdy+1+params->y)*IlIllllllI)+IIlllIIlll+(1<<
lIlllllIII))>>lIlllllIII) + params->dy + llIlllIIlI -1;
#else

#ifdef llIllIllIlI
            x1 = ((((llIIllIlll->firstx+1+params->x)*llIlIlIlll)+(1<<(lIlllllIII
-1)))>>lIlllllIII) + params->dx + IIlIlIlIIl -1;
            y1 = ((((llIIllIlll->firsty+1+params->y)*IlIllllllI)+(1<<(lIlllllIII
-1)))>>lIlllllIII) + params->dy + IlllIlllll -1;
            x2 = ((((llIIllIlll->secondx+1+params->x)*llIlIlIlll)+(1<<(
lIlllllIII-1)))>>lIlllllIII) + params->dx + llllIIIlII -1;
            y2 = ((((llIIllIlll->secondy+1+params->y)*IlIllllllI)+(1<<(
lIlllllIII-1)))>>lIlllllIII) + params->dy + IIlIllIIII -1;
            x3 = ((((llIIllIlll->thirdx+1+params->x)*llIlIlIlll)+(1<<(lIlllllIII
-1)))>>lIlllllIII) + params->dx + IIIIIIlIll -1;
            y3 = ((((llIIllIlll->thirdy+1+params->y)*IlIllllllI)+(1<<(lIlllllIII
-1)))>>lIlllllIII) + params->dy + llIlllIIlI -1;
#else
            x1 = ((((llIIllIlll->firstx+1+params->x)*llIlIlIlll)+(1<<lIlllllIII)
)>>lIlllllIII) + params->dx + IIlIlIlIIl -1;
            y1 = ((((llIIllIlll->firsty+1+params->y)*IlIllllllI)+(1<<lIlllllIII)
)>>lIlllllIII) + params->dy + IlllIlllll -1;
            x2 = ((((llIIllIlll->secondx+1+params->x)*llIlIlIlll)+(1<<lIlllllIII
))>>lIlllllIII) + params->dx + llllIIIlII -1;
            y2 = ((((llIIllIlll->secondy+1+params->y)*IlIllllllI)+(1<<lIlllllIII
))>>lIlllllIII) + params->dy + IIlIllIIII -1;
            x3 = ((((llIIllIlll->thirdx+1+params->x)*llIlIlIlll)+(1<<lIlllllIII)
)>>lIlllllIII) + params->dx + IIIIIIlIll -1;
            y3 = ((((llIIllIlll->thirdy+1+params->y)*IlIllllllI)+(1<<lIlllllIII)
)>>lIlllllIII) + params->dy + llIlllIIlI -1;
#endif

#endif

#if BI_TRANSFORM_SUPPORT
            if ( ( params->matrix.xy | params->matrix.yx ) ||
                   params->matrix.xx != (BI_INT16)0x400L             ||
                   params->matrix.yy != (BI_INT16)0x400L             )
            {

                IllllIllll = (BI_INT16)x1;
                llIIllIllI = (BI_INT16)(y1-IlIllllllI);
                IlllIIlIIl = (BI_INT16)x2;
                IllIlIIlIl = (BI_INT16)(y2-IlIllllllI);
                IIlllIIIIl = (BI_INT16)x3;
                llIllIIIII = (BI_INT16)(y3-IlIllllllI);
                lIIIIIIIIl( &IllllIllll , &llIIllIllI, &params->matrix );
                lIIIIIIIIl( &IlllIIlIIl , &IllIlIIlIl, &params->matrix );
                lIIIIIIIIl( &IIlllIIIIl , &llIllIIIII, &params->matrix );
                x1 = (BI_INT32)IllllIllll;
                y1 = (BI_INT32)(llIIllIllI+IlIllllllI);
                x2 = (BI_INT32)IlllIIlIIl;
                y2 = (BI_INT32)(IllIlIIlIl+IlIllllllI);
                x3 = (BI_INT32)IIlllIIIIl;
                y3 = (BI_INT32)(llIllIIIII+llIlIlIlll);
            }
#endif
            lIIIIlIIIl(x1,y1,x2,y2,x3,y3,llllIIlIIl,&lIlIlIlIIl,llIIIIllll);
#ifdef FOR_DEVELOP_TOOL
            IIlIIIIlIl |= 0x0040; 
#endif
        }
#endif
        for (lllllIllll=0;lllllIllll<lIlIlIlIIl;lllllIllll++)
        {
#if BI_BEARING_POSITION_SUPPORT
            px = llllIIlIIl[lllllIllll<<1]-params->bearingx; 
            
            py = llllIIlIIl[(lllllIllll<<1)+1];
#ifdef lIlIllIIlI
            if(lllllIllll<lIlIlIlIIl-1)
            {
                IIIlIIIlII = llllIIlIIl[(lllllIllll+1)<<1]-params->bearingx;
                lllIllllIl = llllIIlIIl[((lllllIllll+1)<<1)+1]-params->bearingy;
            }else{
                IIIlIIIlII = px;
                lllIllllIl = py;
            }
#endif            
#else
            px = llllIIlIIl[lllllIllll<<1];
            py = llllIIlIIl[(lllllIllll<<1)+1];
#ifdef lIlIllIIlI
            if(lllllIllll<lIlIlIlIIl-1)
            {
                IIIlIIIlII = llllIIlIIl[(lllllIllll+1)<<1];
                lllIllllIl = llllIIlIIl[((lllllIllll+1)<<1)+1];
            }else{
                IIIlIIIlII = llllIIlIIl[(lllllIllll-1)<<1];
                lllIllllIl = llllIIlIIl[((lllllIllll-1)<<1)+1];
            }
#endif
#endif
            px += params->OffsetX;
            py += params->OffsetY;

#ifdef lIlIllIIlI
            IlIIIIIIlI=0;
            if(lIlIlIlIIl<=2) IlIIIIIIlI=0;
            else if((px-IIIlIIIlII> 0)&&(py-lllIllllIl> 0))  if(lllllIllll==
lIlIlIlIIl-1) IlIIIIIIlI=11; else IlIIIIIIlI=1;
            else if((px-IIIlIIIlII==0)&&(py-lllIllllIl> 0))  IlIIIIIIlI = 2;
            else if((px-IIIlIIIlII< 0)&&(py-lllIllllIl> 0))  if(lllllIllll==
lIlIlIlIIl-1) IlIIIIIIlI=13; else IlIIIIIIlI=3;
            else if((px-IIIlIIIlII> 0)&&(py-lllIllllIl==0))  IlIIIIIIlI = 4;
            else if((px-IIIlIIIlII==0)&&(py-lllIllllIl==0))  IlIIIIIIlI = 0;
            else if((px-IIIlIIIlII< 0)&&(py-lllIllllIl==0))  IlIIIIIIlI = 5;
            else if((px-IIIlIIIlII> 0)&&(py-lllIllllIl< 0))  if(lllllIllll==
lIlIlIlIIl-1) IlIIIIIIlI=16; else IlIIIIIIlI=6;
            else if((px-IIIlIIIlII==0)&&(py-lllIllllIl< 0))  IlIIIIIIlI = 7;
            else if((px-IIIlIIIlII< 0)&&(py-lllIllllIl< 0))  if(lllllIllll==
lIlIlIlIIl-1) IlIIIIIIlI=18; else IlIIIIIIlI=8;
            else
                IlIIIIIIlI = 0;
#endif

#if lllIIlIlII
            px += (params->dx -1);
            py += (params->dy -1); 
#endif


            if((py >= params->BufferHeight)||(py < 0))
            {
#ifdef FOR_DEVELOP_TOOL
                if(py >= params->BufferHeight) IIlIIIIlIl |= 0x0008;
                else                           IIlIIIIlIl |= 0x0004;
#endif
                continue;
            }
            if((px >= params->BufferWidth) ||(px < 0))
            {
#ifdef FOR_DEVELOP_TOOL
                if(py >= params->BufferHeight) IIlIIIIlIl |= 0x0002;
                else                           IIlIIIIlIl |= 0x0001;
#endif
                continue;
            }

            if((params->BoldH<=0)&&(params->BoldV<=0)&&(params->BoldS<=0))
            {
                if(IlIllllllI < IIIlIIIllII)
                {
                    IlIlIllIIII(IlIlIIlIIl,px,py,params->BufferHeight,params->
BufferWidth,(BI_BYTE*)params->target,params->pitch);
                }else if(IlIllllllI < IlIIIIIIlII){
                    IllllIllIl(IlIlIIlIIl,px,py,params->BufferHeight,params->
BufferWidth,(BI_BYTE*)params->target,params->pitch,2,2,2);
                }else
                    IllllIllIl(IlIlIIlIIl,px,py,params->BufferHeight,params->
BufferWidth,(BI_BYTE*)params->target,params->pitch,(BI_INT16)(((IlIllllllI-
lIllIIIlIIl)/24)+3),(BI_INT16)(((IlIllllllI-lIllIIIlIIl)/24)+3),(BI_INT16)(((
IlIllllllI-lIllIIIlIIl)/24)+3));
            }else
#ifdef lIlIllIIlI
                if((params->BoldH>=4)&&(params->BoldV>=4))
#else
                if((params->BoldH>=3)&&(params->BoldV>=3))
#endif
                {
                    if((llIIllIlll->secondy==(BI_UBYTE)0xff)&&((x1==x3)||(y1==y3
)))
                        IllllIllIl(IlIlIIlIIl,px,py,params->BufferHeight,params
->BufferWidth,(BI_BYTE*)params->target,params->pitch,params->BoldH,params->BoldV
,params->BoldS);
                    else if (Ar_ABS(x1-x3)>Ar_ABS(y1-y3))
                        IlIllIIIIIl(IlIlIIlIIl,px,py,params->BufferHeight,params
->BufferWidth,(BI_BYTE*)params->target,params->pitch,params->BoldH,params->BoldV
,params->BoldS);
                    else
                        IlllIIllIII(IlIlIIlIIl,px,py,params->BufferHeight,params
->BufferWidth,(BI_BYTE*)params->target,params->pitch,params->BoldH,params->BoldV
,params->BoldS);
                }else
#ifdef lIlIllIIlI
                    if((params->BoldH==3)&&(params->BoldV==3))
                        lIlIIllllII(px,py,params->BufferHeight,params->
BufferWidth,(BI_BYTE*)params->target,params->pitch,IlIIIIIIlI);
                    else
                        if((params->BoldH==1)&&(params->BoldV==1))
                            llIlIllllIl(px,py,params->BufferHeight,params->
BufferWidth,(BI_BYTE*)params->target,params->pitch,IlIIIIIIlI);
                        else
                            IllIlIllIII(px,py,params->BufferHeight,params->
BufferWidth,(BI_BYTE*)params->target,params->pitch,IlIIIIIIlI);
#else
                    IllllIllIl(IlIlIIlIIl,px,py,params->BufferHeight,params->
BufferWidth,(BI_BYTE*)params->target,params->pitch,params->BoldH,params->BoldV,
params->BoldS);
#endif

        }

    }
    return;
}


int
IlIlIlllIII( BI_VOID*       memory,
                    BI_Raster*  llIllllIII )
{
    IIllIIlIlI  *lIIllIlIII;

    lIIllIlIII = (IIllIIlIlI*)memory;
    lIIllIlIII->memory = (BI_VOID*)((BI_BYTE*)memory+sizeof(IIllIIlIlI));

    lIIllIlIII->patternL[0]= (BI_BYTE)(BI_UBYTE)0xff;
    lIIllIlIII->patternL[1]= (BI_BYTE)(BI_UBYTE)0x7f;
    lIIllIlIII->patternL[2]= (BI_BYTE)(BI_UBYTE)0x3f;
    lIIllIlIII->patternL[3]= (BI_BYTE)(BI_UBYTE)0x1f;
    lIIllIlIII->patternL[4]= (BI_BYTE)(BI_UBYTE)0x0f;
    lIIllIlIII->patternL[5]= (BI_BYTE)(BI_UBYTE)0x07;
    lIIllIlIII->patternL[6]= (BI_BYTE)(BI_UBYTE)0x03;
    lIIllIlIII->patternL[7]= (BI_BYTE)(BI_UBYTE)0x01;
    lIIllIlIII->patternR[0]= (BI_BYTE)(BI_UBYTE)0x80;
    lIIllIlIII->patternR[1]= (BI_BYTE)(BI_UBYTE)0xc0;
    lIIllIlIII->patternR[2]= (BI_BYTE)(BI_UBYTE)0xe0;
    lIIllIlIII->patternR[3]= (BI_BYTE)(BI_UBYTE)0xf0;
    lIIllIlIII->patternR[4]= (BI_BYTE)(BI_UBYTE)0xf8;
    lIIllIlIII->patternR[5]= (BI_BYTE)(BI_UBYTE)0xfc;
    lIIllIlIII->patternR[6]= (BI_BYTE)(BI_UBYTE)0xfe;
    lIIllIlIII->patternR[7]= (BI_BYTE)(BI_UBYTE)0xff;

    lIIllIlIII->type = llIlIIllll; 

    *llIllllIII = (BI_Raster)lIIllIlIII;

    return 0;
}                    


extern int
IllIIllIIlI( 	BI_Raster*         raster,
                        BI_Raster_Params*  params )
{
    IIllIIlIlI* lIIllIlIII = (IIllIIlIlI*)raster;
    BI_INT16 lIlllllIII = (BI_INT16)(params->base_size-4);

    if(params->flags == 1)    
    {
        BI_INT32* IllIIIIlII; 
        BI_UINT16 pathbuff9ptr;
        BI_ControlPointType *lIIlIlIIII;
        BI_BYTE* lIIlIllIll; 
        BI_INT16 IIIIlIlllI;
        BI_INT16 IlIlIlllII=0;

        
        IIllIIlIlI* lIlllIIIlI = (IIllIIlIlI*)raster;
        BI_BYTE* llIIIIllll= (BI_BYTE*)lIIllIlIII->memory;
        BI_INT32* lIlllIllllI = (BI_INT32*)llIIIIllll;

        
        for(IIIIlIlllI=0;IIIIlIlllI<((BI_INT16)(sizeof(
TArVarGlobalAll_forCurvGen)+1024)>>2);IIIIlIlllI++) lIlllIllllI[IIIIlIlllI]=0;

        
        IllIIIIlII = (BI_INT32*)&llIIIIllll[0];
        lIIllIlIII->llllIIlIll = (PTArVarGlobalAll_forCurvGen)(&llIIIIllll[1024]
);

        
        Atopdown_newgen_init_multitasking(lIIllIlIII->llllIIlIll);
        lIIllIlIII->llllIIlIll->BuffHeight = params->BufferHeight;
        lIIllIlIII->llllIIlIll->BuffWidth = params->BufferWidth;
        lIIlIllIll = (BI_BYTE*)(params->source);
        
        IIIIlIlllI=0;
        
        #if BI_BEARING_POSITION_SUPPORT
            IlIlIlllII = params->bearingx;
        #endif

        if(params->ClearFlag){
            lIlllIIIlI->llllIIlIll->ClearRasterFlag = 1;
        }else{
            lIlllIIIlI->llllIIlIll->ClearRasterFlag = 0;
        }
        while(IIIIlIlllI<params->ras_count)
        {
            pathbuff9ptr=2;
            
            for(; (IIIIlIlllI<params->ras_count); IIIIlIlllI++)
            {
                lIIlIlIIII =  (BI_ControlPointType*)(lIIlIllIll+(IIIIlIlllI*6));
                IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firsty+params->y+1)*
params->height+(1<<lIlllllIII))>>lIlllllIII)+((params->dy+params->OffsetY)<<4)-1
;
                if(IllIIIIlII[pathbuff9ptr] > ((params->height+params->OffsetY-1
)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->height+params->OffsetY-1)<<4);
                pathbuff9ptr++;
                IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firstx+params->x+1)*
params->width+(1<<lIlllllIII))>>lIlllllIII)+((params->dx+params->OffsetX-
IlIlIlllII)<<4)-1;
                if(IllIIIIlII[pathbuff9ptr] > ((params->width+params->OffsetX-1-
IlIlIlllII)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->width+params->OffsetX-1-
IlIlIlllII)<<4);
                pathbuff9ptr++;
                if (lIIlIlIIII->secondy!=0xff)
                {
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->secondy+params->y+1)*
params->height+(1<<lIlllllIII))>>lIlllllIII)+((params->dy+params->OffsetY)<<4)-1
;
                  if(IllIIIIlII[pathbuff9ptr] > ((params->height+params->OffsetY
-1)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->height+params->OffsetY-1)<<4);
                  pathbuff9ptr++;
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->secondx+params->x+1)*
params->width+(1<<lIlllllIII))>>lIlllllIII)+((params->dx+params->OffsetX-
IlIlIlllII)<<4)-1;
                  if(IllIIIIlII[pathbuff9ptr] > ((params->width+params->OffsetX-
1-IlIlIlllII)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->width+params->OffsetX-1-
IlIlIlllII)<<4);
                  pathbuff9ptr++;
                }
                else
                {
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firsty+params->y+1)*
params->height+(1<<lIlllllIII))>>lIlllllIII)+((params->dy+params->OffsetY)<<4)-1
;
                  if(IllIIIIlII[pathbuff9ptr] > ((params->height-1+params->
OffsetY)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->height+params->OffsetY-1)<<4)
;
                  pathbuff9ptr++;
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firstx+params->x+1)*
params->width+(1<<lIlllllIII))>>lIlllllIII)+((params->dx+params->OffsetX-
IlIlIlllII)<<4)-1;
                  if(IllIIIIlII[pathbuff9ptr] > ((params->width+params->OffsetX-
1-IlIlIlllII)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->width+params->OffsetX-1-
IlIlIlllII)<<4);
                  pathbuff9ptr++;
                }

            #if 0   
                lIIlIlIIII =  (BI_ControlPointType*)(lIIlIllIll+(IIIIlIlllI*6));
                IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firsty+params->y)*params
->height+(1<<lIlllllIII))>>lIlllllIII)+((params->dy+params->OffsetY)<<4);
                if(IllIIIIlII[pathbuff9ptr] > ((params->height+params->OffsetY-1
)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->height+params->OffsetY-1)<<4);
                pathbuff9ptr++;
                IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firstx+params->x)*params
->width+(1<<lIlllllIII))>>lIlllllIII)+((params->dx+params->OffsetX-IlIlIlllII)<<
4);
                if(IllIIIIlII[pathbuff9ptr] > ((params->width+params->OffsetX-1-
IlIlIlllII)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->width+params->OffsetX-1-
IlIlIlllII)<<4);
                pathbuff9ptr++;
                if (lIIlIlIIII->secondy!=0xff)
                {
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->secondy+params->y)*
params->height+(1<<lIlllllIII))>>lIlllllIII)+((params->dy+params->OffsetY)<<4);
                  if(IllIIIIlII[pathbuff9ptr] > ((params->height+params->OffsetY
-1)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->height+params->OffsetY-1)<<4);
                  pathbuff9ptr++;
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->secondx+params->x)*
params->width+(1<<lIlllllIII))>>lIlllllIII)+((params->dx+params->OffsetX-
IlIlIlllII)<<4);
                  if(IllIIIIlII[pathbuff9ptr] > ((params->width+params->OffsetX-
1-IlIlIlllII)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->width+params->OffsetX-1-
IlIlIlllII)<<4);
                  pathbuff9ptr++;
                }
                else
                {
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firsty+params->y)*
params->height+(1<<lIlllllIII))>>lIlllllIII)+((params->dy+params->OffsetY)<<4);
                  if(IllIIIIlII[pathbuff9ptr] > ((params->height-1+params->
OffsetY)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->height+params->OffsetY-1)<<4)
;
                  pathbuff9ptr++;
                  IllIIIIlII[pathbuff9ptr]=(((lIIlIlIIII->firstx+params->x)*
params->width+(1<<lIlllllIII))>>lIlllllIII)+((params->dx+params->OffsetX-
IlIlIlllII)<<4);
                  if(IllIIIIlII[pathbuff9ptr] > ((params->width+params->OffsetX-
1-IlIlIlllII)<<4)) IllIIIIlII[pathbuff9ptr] = ((params->width+params->OffsetX-1-
IlIlIlllII)<<4);
                  pathbuff9ptr++;
                }
              #endif
                
            }
            IllIIIIlII[pathbuff9ptr++]=IllIIIIlII[2];
            IllIIIIlII[pathbuff9ptr++]=IllIIIIlII[3];

            IllIIIIlII[0]=0x80000000;
            IllIIIIlII[1]=0x80000000;
            IllIIIIlII[238]=0x80000000;
            IllIIIIlII[239]=0x2;

            Atopdown_newgen_multitasking(lIlllIIIlI->llllIIlIll,(BI_UBYTE *)
params->target,params->pitch,IllIIIIlII,pathbuff9ptr);
        }
    }else{
        llllllIlIll((IIllIIlIlI *)raster,params);
    }

    return 0;
}

extern int
llIIlIllIlI( BI_Raster*     raster,
                      BI_UINT32  mode,
                      BI_VOID*          args )
{
    MFONT_UNUSED(raster);
    MFONT_UNUSED(mode);
    MFONT_UNUSED(args);
    
    return 0;
}                      


BI_VOID
llllllllIIl(BI_Raster* raster)
{
    MFONT_UNUSED(raster);
}


const BI_Raster_Funcs  bi_mono_raster =
{
     BI_GLYPH_BEZIER_CURVE,
    { 0,0,0 } ,
    (BI_Raster_New_Func)      IlIlIlllIII,
    (BI_Raster_Reset_Func)    0,
    (BI_Raster_Set_Mode_Func) llIIlIllIlI,
    (BI_Raster_Render_Func)   IllIIllIIlI,
    (BI_Raster_Done_Func)     llllllllIIl,
};



 

