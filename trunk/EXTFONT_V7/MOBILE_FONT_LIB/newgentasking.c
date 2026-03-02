



                                                                              
#include "newgentasking.h"

#define lIIIIIIllI
#define IIIIlIIlll    (232 + 8)
#define lIllllIlIIl        1
#define IIllIIlIIl        2
#define lIIlIIIIIII        3
#define lIllIlIlIl        IIIIlIIlll - 4
#define lIllIlIIlll        IIIIlIIlll - 3
#define L_P_LINK        IIIIlIIlll - 1






AR_VOID    IllllIIlIll(PTArVarGlobalAll_forCurvGen pp);


BI_VOID    lIIIIllIIII(PTArVarGlobalAll_forCurvGen pp,RASTERLINEout lllIlIllIl)
{
    pp->STout_r2[pp->STout_cnt2].y = lllIlIllIl.y;
    pp->STout_r2[pp->STout_cnt2].xl = lllIlIllIl.xl ;
    pp->STout_r2[pp->STout_cnt2].xr = lllIlIllIl.xr ;
    pp->STout_cnt2++;
    return;
}


AR_VOID    IlllIllIlI(PTArVarGlobalAll_forCurvGen pp)
{
    RASTERLINEout   llIlIIIlII;

    llIlIIIlII.y = (INT16)pp->y;
    llIlIIIlII.xl = (INT16)pp->xl;
    llIlIIIlII.xr = (INT16)pp->xr;


    lIIIIllIIII(pp,llIlIIIlII);
    return;
}

AR_VOID    IllIllIlIII(PTArVarGlobalAll_forCurvGen pp,INT16 llIIIlIlIl)
{
     if(llIIIlIlIl<0) return;
     {
        if (llIIIlIlIl) {
#ifdef lIIIIIIllI
            *pp->ip++ |=((BYTE)pp->xl);
            llIIIlIlIl--;
            while (llIIIlIlIl--)
#else
            *pp->ip++ |= pp->xl;
            while (--llIIIlIlIl)
#endif
                *pp->ip++ = 0xff;
            *pp->ip |=(BYTE) pp->xr;
        } else
            *pp->ip |=(BYTE) (pp->xl & pp->xr);
    }
    return;
}

AR_VOID    IlIIllIlllI(PTArVarGlobalAll_forCurvGen pp,INT16 llIIIlIlIl)
{
     {
        if (llIIIlIlIl) {
#ifdef lIIIIIIllI
            *pp->ip++ &=((BYTE)~pp->xl);
            llIIIlIlIl--;
            while (llIIIlIlIl--)
#else
            *pp->ip++ &= ~pp->xl;
            while (--llIIIlIlIl)
#endif
                *pp->ip++ = 0xff;
            *pp->ip &=(BYTE) ~pp->xr;
        } else
            *pp->ip &=(BYTE) ~(pp->xl & pp->xr);
    }
    return;
}

BI_VOID    IlIllllllll(PTArVarGlobalAll_forCurvGen pp,BI_BYTE *bmapbuf, AR_INT32
 widthB)
{

    RASTERLINEout   *lllIlIllIl;
    INT16   IIIIlIlllI, llIIIlIlIl;

    
    lllIlIllIl = (RASTERLINEout *)pp->STout_r2;
    for (IIIIlIlllI = 0; IIIIlIlllI < (signed)pp->STout_cnt2; IIIIlIlllI++) {
            if(lllIlIllIl[IIIIlIlllI].y>=pp->BuffHeight) continue;
            if(lllIlIllIl[IIIIlIlllI].xr>=pp->BuffWidth) lllIlIllIl[IIIIlIlllI].
xr = pp->BuffWidth;
            if(lllIlIllIl[IIIIlIlllI].y<0) continue;
            if(lllIlIllIl[IIIIlIlllI].xl<0) lllIlIllIl[IIIIlIlllI].xl = 0;
            pp->xl = pp->patternL[lllIlIllIl[IIIIlIlllI].xl & 0x0007];
            pp->xr = pp->patternR[lllIlIllIl[IIIIlIlllI].xr & 0x0007];
            llIIIlIlIl =(INT16)( ((lllIlIllIl[IIIIlIlllI].xr + 8) >> 3) - ((
lllIlIllIl[IIIIlIlllI].xl + 8) >> 3));
            pp->ip = (BYTE *)((bmapbuf+lllIlIllIl[IIIIlIlllI].y*widthB) + (
lllIlIllIl[IIIIlIlllI].xl>>3));
            if(pp->ClearRasterFlag){
                IlIIllIlllI(pp,llIIIlIlIl);
            }else
                IllIllIlIII(pp,llIIIlIlIl);
            
            
    }
    return;
}

AR_INT32   llIIllIllll(PTArVarGlobalAll_forCurvGen pp,AR_INT32 numRASTERs);
AR_VOID    lIIlllIlII(AR_INT32 *B, AR_INT32 *IlIllIIIIl,AR_INT32 numRASTERs);


AR_VOID    lIlIlIIIIll(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   lIlllllIlI, IlIIlIIIlI, IIIllIlIII, lIllIIIIIl;
    AR_INT32   *IIllIllllII, *IIIllIllII;

    pp->y = *pp->frame.topVPTR++;
    lIlllllIlI = *pp->frame.topVPTR - pp->y;
    IIllIllllII = pp->frame.H;
    IIIllIllII = &pp->frame.H[pp->frame.lastHIDX];

    pp->xl = *IIllIllllII++;
    pp->xr = *IIIllIllII--;
    if (pp->xl > pp->xr) {
        lIllIIIIIl = pp->xl;
        pp->xl = pp->xr;
        pp->xr = lIllIIIIIl;
    }
    IlIIlIIIlI = pp->xl;
    IIIllIlIII = pp->xr;
    IlllIllIlI(pp);
    ++pp->y;

    while (lIlllllIlI--) {
        pp->xl = *IIllIllllII++;
        pp->xr = *IIIllIllII--;
        if (pp->xl > pp->xr) {
            lIllIIIIIl = pp->xl;
            pp->xl = pp->xr;
            pp->xr = lIllIIIIIl;
        }
        if (pp->xr < IlIIlIIIlI) pp->xr = IlIIlIIIlI - 1;
        if (pp->xl > IIIllIlIII) pp->xl = IIIllIlIII + 1;
        IlIIlIIIlI = pp->xl;
        IIIllIlIII = pp->xr;

        IlllIllIlI(pp);
        
        ++pp->y;
    }
    return;
}
AR_VOID    IlllIIllIll(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   llIlIIIIII, IlIlIlllII, lIIIIlllIl, IIIIlIlllI, lIlllllIlI;
    AR_INT32   lIIIIIllIl[16 * 2], *IlIIlIIlII;
    pp->numRASTERs=0;
    
    IlIlIlllII = pp->frame.topHidxPTR[(llIlIIIIII = *pp->frame.orderPTR)];
    if (llIlIIIIII & 0x00000001)
        goto lIlIIlllllI;
IlIIIIlIlll:
    
    llIlIIIIII = pp->frame.H[(lIIIIlllIl = IlIlIlllII)];
    for (IIIIlIlllI = 0; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++) {
        if (llIlIIIIII < pp->frame.H[pp->LrasterSEGs[IIIIlIlllI]]) {
            for(; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++) {
                llIlIIIIII = pp->LrasterSEGs[IIIIlIlllI];
                pp->LrasterSEGs[IIIIlIlllI] = IlIlIlllII;
                IlIlIlllII = llIlIIIIII;
            }
            break;
        }
    }
    pp->LrasterSEGs[IIIIlIlllI] = IlIlIlllII;

    
    if (lIIIIlllIl == 0)
        IlIlIlllII = pp->frame.lastHIDX;
    else
        IlIlIlllII = lIIIIlllIl - 1;
    llIlIIIIII = pp->frame.H[IlIlIlllII];
    for (IIIIlIlllI = 0; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++) {
        if (llIlIIIIII < pp->frame.H[pp->RrasterSEGs[IIIIlIlllI]]) {
            for(; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++) {
                llIlIIIIII = pp->RrasterSEGs[IIIIlIlllI];
                pp->RrasterSEGs[IIIIlIlllI] = IlIlIlllII;
                IlIlIlllII = llIlIIIIII;
            }
            break;
        }
    }
    pp->RrasterSEGs[IIIIlIlllI] = IlIlIlllII;
    ++(pp->numRASTERs);
    goto IIllIIIllII;

lIlIIlllllI:
	
    if(--(pp->numRASTERs) <= 0){
         pp->numRASTERs = 0;
         return;
	}

    
    for (IIIIlIlllI = 0; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++) {
        if (IlIlIlllII == pp->RrasterSEGs[IIIIlIlllI]) {
            for(; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++)
                pp->RrasterSEGs[IIIIlIlllI] = pp->RrasterSEGs[IIIIlIlllI + 1];
            break;
        }
    }

    
    --IlIlIlllII;
    for (IIIIlIlllI = 0; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++) {
        if (IlIlIlllII == pp->LrasterSEGs[IIIIlIlllI]) {
            for(; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++)
                pp->LrasterSEGs[IIIIlIlllI] = pp->LrasterSEGs[IIIIlIlllI + 1];
            break;
        }
    }

IIllIIIllII:
    pp->y = pp->frame.topVPTR[*pp->frame.orderPTR++];
    IlIlIlllII = pp->frame.topHidxPTR[(llIlIIIIII = *pp->frame.orderPTR)];
    lIlllllIlI = pp->frame.topVPTR[llIlIIIIII] - pp->y;
    if (lIlllllIlI) {
        if (llIIllIllll(pp,pp->numRASTERs)) {
            lIIlllIlII(pp->LrasterSEGs, pp->LHsegs,pp->numRASTERs);
            lIIlllIlII(pp->RrasterSEGs, pp->RHsegs,pp->numRASTERs);
        }
        IlIIlIIlII = lIIIIIllIl;
        for (IIIIlIlllI = 0; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++) {
            pp->xl = pp->LHsegs[IIIIlIlllI];
            pp->xr = pp->RHsegs[IIIIlIlllI];
            if (pp->xl > pp->xr) {
                lIIIIlllIl = pp->xl;
                pp->xl = pp->xr;
                pp->xr = lIIIIlllIl;
            }
            *IlIIlIIlII++ = pp->xl;
            *IlIIlIIlII++ = pp->xr;
            IlllIllIlI(pp);
        }
        ++pp->y;
        while (--lIlllllIlI) {
            if (llIIllIllll(pp,pp->numRASTERs)) {
                lIIlllIlII(pp->LrasterSEGs, pp->LHsegs,pp->numRASTERs);
                lIIlllIlII(pp->RrasterSEGs, pp->RHsegs,pp->numRASTERs);
            }
            IlIIlIIlII = lIIIIIllIl;
            for (IIIIlIlllI = 0; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++) {
                pp->xl = pp->LHsegs[IIIIlIlllI];
                pp->xr = pp->RHsegs[IIIIlIlllI];
                if (pp->xl > pp->xr) {
                    lIIIIlllIl = pp->xl;
                    pp->xl = pp->xr;
                    pp->xr = lIIIIlllIl;
                }
                
                lIIIIlllIl = *IlIIlIIlII;
                if (pp->xr < lIIIIlllIl) pp->xr = lIIIIlllIl - 1;
                lIIIIlllIl = *(IlIIlIIlII + 1);
                if (pp->xl > lIIIIlllIl) pp->xl = lIIIIlllIl + 1;
                *IlIIlIIlII++ = pp->xl;
                *IlIIlIIlII++ = pp->xr;
                IlllIllIlI(pp);
            }
            ++pp->y;
        }

        IlIIlIIlII = lIIIIIllIl;
        for (IIIIlIlllI = 0; IIIIlIlllI < pp->numRASTERs; IIIIlIlllI++) {
            pp->xl = pp->frame.H[pp->LrasterSEGs[IIIIlIlllI]];
            pp->xr = pp->frame.H[pp->RrasterSEGs[IIIIlIlllI]];
            if (pp->xl > pp->xr) {
                lIIIIlllIl = pp->xl;
                pp->xl = pp->xr;
                pp->xr = lIIIIlllIl;
            }
            
            lIIIIlllIl = *IlIIlIIlII++;
            if (pp->xr < lIIIIlllIl) pp->xr = lIIIIlllIl - 1;
            lIIIIlllIl = *IlIIlIIlII++;
            if (pp->xl > lIIIIlllIl) pp->xl = lIIIIlllIl + 1;
            IlllIllIlI(pp);
        }
        if (llIlIIIIII & 0x00000001)
            goto lIlIIlllllI;
        else
            goto IlIIIIlIlll;
    } else {
        if (llIlIIIIII & 0x00000001) {
            pp->xl = pp->frame.H[IlIlIlllII];
            pp->xr = pp->frame.H[IlIlIlllII - 1];
            if (pp->xl > pp->xr) {
                llIlIIIIII = pp->xl;
                pp->xl = pp->xr;
                pp->xr = llIlIIIIII;
            }
            IlllIllIlI(pp);
            goto lIlIIlllllI;
        } else
            goto IlIIIIlIlll;
    }
}

AR_INT32   llIIllIllll(PTArVarGlobalAll_forCurvGen pp,AR_INT32 numRASTERs)
{
    AR_INT32   IIIIlIlllI = 0, llIlIIIIII = 0, lllIIIIlll = numRASTERs;
    if (lllIIIIlll>0)
    do {
        if ((pp->LHsegs[IIIIlIlllI] = pp->frame.H[(pp->LrasterSEGs[IIIIlIlllI]++
)]) >
            (pp->RHsegs[IIIIlIlllI] = pp->frame.H[(pp->RrasterSEGs[IIIIlIlllI]--
)]))
            llIlIIIIII = 1;
        IIIIlIlllI++;
    } while(--lllIIIIlll);
    return(llIlIIIIII);
}

AR_VOID    lIIlllIlII(AR_INT32 *B, AR_INT32 *IlIllIIIIl,AR_INT32 numRASTERs)
{
    AR_INT32   IIIIlIlllI, lIIlIIIlll, llIlIIIIII, lllIIIIlll = numRASTERs;

    for (IIIIlIlllI = 0; IIIIlIlllI < (lllIIIIlll - 1); IIIIlIlllI++) {
        for (lIIlIIIlll = (IIIIlIlllI + 1); lIIlIIIlll < lllIIIIlll; lIIlIIIlll
++) {
            if (IlIllIIIIl[IIIIlIlllI] > IlIllIIIIl[lIIlIIIlll]) {
                llIlIIIIII = IlIllIIIIl[lIIlIIIlll];
                IlIllIIIIl[lIIlIIIlll] = IlIllIIIIl[IIIIlIlllI];
                IlIllIIIIl[IIIIlIlllI] = llIlIIIIII;
                llIlIIIIII = B[lIIlIIIlll];
                B[lIIlIIIlll] = B[IIIIlIlllI];
                B[IIIIlIlllI] = llIlIIIIII;
            }
        }
    }
    return;
}





AR_VOID    lIllIlIIIIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 IIIIIlIlllI)
{
    pp->frame.H[0] = IIIIIlIlllI >> 4;
    return;
}

AR_VOID    lllIIlIIllI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 lIlllllIlI, 
AR_INT32 y)
{
    AR_INT32     IIIIlIlllI;

    for (IIIIlIlllI = lIlllllIlI; IIIIlIlllI > 0; IIIIlIlllI--)
        pp->frame.H[pp->cntOUT++] = (y + 0x0008) >> 4;
    return;
}

AR_VOID    IIIIIllIll(PTArVarGlobalAll_forCurvGen pp,AR_INT32 lIIllllIll)
{
    AR_INT32   lIlIIIllll;

    lIlIIIllll = pp->CurrentY;
    pp->CurrentY = lIIllllIll;
    pp->frame.H[pp->cntOUT++] = (lIlIIIllll + 0x0008) >> 4;
    return;
}

AR_VOID    IIlIlIlIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 lIIllllIll)
{
    pp->frame.H[pp->cntOUT++] = (lIIllllIll + 0x0008) >> 4;
    return;
}

AR_VOID    IIlllIllIII(PTArVarGlobalAll_forCurvGen pp,INT16 llIIIllIlI)
{
    pp->numXPT = llIIIllIlI;
    pp->frame.lastHIDX = pp->cntOUT - 1;
    return;
}

AR_VOID    IllIIIlIll(PTArVarGlobalAll_forCurvGen pp,INT16 llllIIlllI, AR_INT32 
*llIIIllIlI)
{
    INT16   IIIIlIlllI;

    switch (llllIIlllI) {
        case 1: 
            pp->frame.orderPTR = &pp->frame.H[pp->cntOUT];
            for (IIIIlIlllI = 0; IIIIlIlllI < pp->numXPT; IIIIlIlllI++)
                pp->frame.H[pp->cntOUT++] = llIIIllIlI[IIIIlIlllI] >> 1;
            break;
        case 2: 
            pp->frame.topHidxPTR = &pp->frame.H[pp->cntOUT];
            for (IIIIlIlllI = 0; IIIIlIlllI < pp->numXPT; IIIIlIlllI++)
                pp->frame.H[pp->cntOUT++] = llIIIllIlI[IIIIlIlllI] >> 1;
            break;
        case 3: 
            pp->frame.topVPTR = &pp->frame.H[pp->cntOUT];
            for (IIIIlIlllI = 0; IIIIlIlllI < pp->numXPT; IIIIlIlllI++)
                pp->frame.H[pp->cntOUT++] = llIIIllIlI[IIIIlIlllI];
            pp->cntOUT = 0;
            break;
    }
    return;
}

AR_VOID    IlIlIIlIllI(PTArVarGlobalAll_forCurvGen pp,INT16 *buffer)
{
    pp->frame.H = (AR_INT32 *)buffer;
    return;
}




#define lllIlIIIllI     0       
#define IlIIIllIll  34      
#define llIlIIIllIl  72      
#define llllllIIllI  72      
#define lllllIllIlI     108     
#define llIlllIlII  142     
#define lIlllIlIlII  180     
#define IlIIIllIII  180     
#define lIIllIIIIlI  216     
#define IIlIlIIllIl  217     
#define IIlIIIIIIIl  217     
#define IllIIIIlIII  253     
#define lIIIIIIllII  253     
#define lIIIlllIlIl  289     
#define lIIlllIIlI        0x0002


AR_INT32*  lIlIIIllIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl);
AR_VOID    lIIIllIIII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll);
AR_INT32*  IllIIIIlIIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl);
AR_VOID    IIllllllIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl, AR_INT32 *IlllIIIlll);
AR_VOID    IllIIIlIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll);
AR_INT32*  IllllIIllI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl);
AR_INT32*  IIIlIllllII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl);












AR_VOID    IllIlIlIllI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl, AR_INT32 *IlllIIIlll)
{
    AR_INT32   x1, x2, x3, x4, llIIllIIIl, IlIIlllIlI;

    x1 = *IIIIIIIlll--;
    x2 = *IIIIIIIlll--;
    if (x1 < *IIIIIIIlll)       
        goto IIllIllIIIl;
    else
        goto IIlIIIlIIlI;

lIllIllllII:
    
    x1 = *IIIIIIIlll--;
    x2 = *IIIIIIIlll--;

IIlIIIlIIlI:
    IIlIllIlIl--;
    x3 = *IIIIIIIlll;
    x4 = (x1 + x2) >> 1;
    llIIllIIIl = (x2 + x3) >> 1;
    IlIIlllIlI = (x1 + x2 + x2 + x3) >> 2;
    *IIlIllIlIl-- = x4; 
    *IIlIllIlIl = IlIIlllIlI;   
    IIIIIIIlll++;
    if (IlIIlllIlI < x3) {
        if ((llIIllIIIl + lIIlllIIlI) >= IlIIlllIlI) {
            *IIIIIIIlll++ = IlIIlllIlI; 
            *IIIIIIIlll++ = IlIIlllIlI; 
            IIlIllIlIl--;
#ifdef lIIIIIIllI
            lIlIIIllIl(pp,pp->splt_wrk[0], IlllIIIlll);
#else
            IlllIIIlll = lIlIIIllIl(pp,pp->splt_wrk[0], IlllIIIlll);
#endif
            goto lIllIIIIII;
        }
        *IIIIIIIlll++ = llIIllIIIl;     
        *IIIIIIIlll = IlIIlllIlI;       
        IlllIIIlll = lIlIIIllIl(pp,pp->splt_wrk[0], IlllIIIlll);
        goto IlIlllIlIlI;
    }
    
    if ((llIIllIIIl + lIIlllIIlI) > x3) {
        IIlIllIlIl--;
        *IIlIllIlIl-- = x3;     
        *IIlIllIlIl-- = x3;     
#ifdef lIIIIIIllI
        IllIIIIlIIl(pp,pp->splt_wrk[0], IlllIIIlll);
#else
        IlllIIIlll = IllIIIIlIIl(pp,pp->splt_wrk[0], IlllIIIlll);
#endif
        goto lIllIIIIII;
    }
    *IIIIIIIlll++ = llIIllIIIl;         
    *IIIIIIIlll = IlIIlllIlI;           
    IlllIIIlll = lIlIIIllIl(pp,pp->splt_wrk[0], IlllIIIlll);
    goto lIllIllllII;

IlIlllIlIlI:
    
    x1 = *IIIIIIIlll--;
    x2 = *IIIIIIIlll--;

IIllIllIIIl:
    x3 = *IIIIIIIlll++;
    x4 = (x1 + x2) >> 1;
    llIIllIIIl = (x2 + x3) >> 1;
    IlIIlllIlI = (x1 + x2 + x2 + x3) >> 2;
    *IIIIIIIlll++ = llIIllIIIl;         
    *IIIIIIIlll = IlIIlllIlI;           
    x1 = *IIlIllIlIl;           
    if (IlIIlllIlI < x1) {
        IlIIlllIlI = *IIIIIIIlll++;
        x1 = x4 + lIIlllIIlI;
        if ((x4 + lIIlllIIlI) >= IlIIlllIlI) {
            IIlIllIlIl--;
            *IIlIllIlIl-- = IlIIlllIlI; 
            *IIlIllIlIl-- = IlIIlllIlI; 
#ifdef lIIIIIIllI
            lIlIIIllIl(pp,pp->splt_wrk[0], IlllIIIlll);
#else
            IlllIIIlll = lIlIIIllIl(pp,pp->splt_wrk[0], IlllIIIlll);
#endif
            goto lIllIIIIII;
        }
        *IIIIIIIlll++ = x4;     
        *IIIIIIIlll = x1;       
        lIIIllIIII(pp,pp->splt_wrk[0]);
        goto lIllIllllII;
    }
    
    IIIIIIIlll++;
    if ((x4 + lIIlllIIlI) >= x1) {
        IIlIllIlIl--;
        *IIIIIIIlll++ = x1;     
        *IIIIIIIlll++ = x1;     
        lIIIllIIII(pp,pp->splt_wrk[0]);
        goto lIllIIIIII;
    }
    *IIIIIIIlll++ = x4;         
    *IIIIIIIlll = x1;           
    lIIIllIIII(pp,pp->splt_wrk[0]);
    goto IlIlllIlIlI;

lIllIIIIII:
    *IIlIllIlIl = codeMARK;             
    pp->splt_sav[0] = pp->splt_wrk[0];  
    pp->splt_sav[1] = --IIIIIIIlll;         
    return;
}

AR_INT32*  lIlIIIllIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl)
{
    AR_INT32   y1, y2, y3, IlllllIIIl;

    y1 = *IIIIIIIlll--;
    y2 = *IIIIIIIlll--;
    y3 = *IIIIIIIlll++;
    IlllllIIIl = (y1 + y2 + y2 + y3) >> 2;
    IIlIllIlIl--;
    *IIlIllIlIl-- = (y1 + y2) >> 1;     
    *IIlIllIlIl = IlllllIIIl;                   
    *IIIIIIIlll++ = (y2 + y3) >> 1;     
    *IIIIIIIlll = IlllllIIIl;                   
    pp->splt_wrk[0] = IIIIIIIlll;
    return(IIlIllIlIl);
}

AR_VOID    lIIIllIIII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll)
{
    AR_INT32   y1, y2, y3;

    y1 = *IIIIIIIlll--;
    y2 = *IIIIIIIlll--;
    y3 = *IIIIIIIlll++;
    *IIIIIIIlll++ = (y2 + y3) >> 1;             
    *IIIIIIIlll++ = (y1 + y2 + y2 + y3) >> 2;   
    *IIIIIIIlll++ = (y1 + y2) >> 1;             
    *IIIIIIIlll   = y1;                         
    pp->splt_wrk[0] = IIIIIIIlll;
    return;
}

AR_INT32*  IllIIIIlIIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl)
{
    AR_INT32   y1, y2, y3;

    y1 = *IIIIIIIlll--;
    y2 = *IIIIIIIlll--;
    y3 = *IIIIIIIlll;
    IIlIllIlIl--;
    *IIlIllIlIl-- = (y1 + y2) >> 1;             
    *IIlIllIlIl-- = (y1 + y2 + y2 + y3) >> 2;   
    *IIlIllIlIl-- = (y2 + y3) >> 1;             
    *IIlIllIlIl   = y3;                         
    pp->splt_wrk[0] = IIIIIIIlll;
    return(IIlIllIlIl);
}

AR_VOID    IIIlIlIIlIl(PTArVarGlobalAll_forCurvGen pp)
{
    pp->spl[lIIllIIIIlI] = codeMARK;
    pp->top_d_pt[0] = &pp->spl[IlIIIllIll];
    pp->top_d_pt[1] = &pp->spl[llIlllIlII];
    return;
}

AR_VOID    llIlllIIllI(PTArVarGlobalAll_forCurvGen pp)
{
    pp->spl[lIIllIIIIlI] = codeMARK;
    pp->top_d_pt[0] = &pp->spl[llIlIIIllIl];
    pp->top_d_pt[1] = &pp->spl[lIlllIlIlII];
    return;
}

AR_VOID    lIlllIlIIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIlllll)
{
    AR_INT32   IIIIIIIlll, IIlIllIlIl;

    IIIIIlllll++;
    
    IIIIIIIlll = IllIIIIlIII;
    IIlIllIlIl = IIlIlIIllIl;
    pp->spl[IIIIIIIlll++] = *IIIIIlllll--;  
    pp->spl[IIlIllIlIl++] = *IIIIIlllll--;  
    pp->spl[IIIIIIIlll++] = *IIIIIlllll--;  
    pp->spl[IIlIllIlIl++] = *IIIIIlllll--;  
    pp->spl[IIIIIIIlll] = *IIIIIlllll--;    
    pp->spl[IIlIllIlIl] = *IIIIIlllll;      
    pp->splt_wrk[0] = &pp->spl[IIIIIIIlll];     
    pp->splt_wrk[1] = &pp->spl[IIlIllIlIl];     
    
    *pp->top_d_pt[0] = pp->spl[IIlIllIlIl];     
    *pp->top_d_pt[1] = pp->spl[IIIIIIIlll];     
    IllIlIlIllI(pp,pp->splt_wrk[1], pp->top_d_pt[0], pp->top_d_pt[1]);
    return;
}






AR_VOID    lIlIIIIlIIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIlllll)
{
    AR_INT32   IIIIIIIlll, IIlIllIlIl;

    
    IIlIllIlIl = llllllIIllI;
    IIIIIIIlll = IlIIIllIII;
    pp->spl[IIlIllIlIl--] = *IIIIIlllll++;  
    pp->spl[IIIIIIIlll--] = *IIIIIlllll++;  
    pp->spl[IIlIllIlIl--] = *IIIIIlllll++;  
    pp->spl[IIIIIIIlll--] = *IIIIIlllll++;  
    pp->spl[IIlIllIlIl]   = *IIIIIlllll++;  
#ifdef lIIIIIIllI
    pp->spl[IIIIIIIlll]   = *IIIIIlllll;  
#else
    pp->spl[IIIIIIIlll]   = *IIIIIlllll--;  
#endif
    pp->splt_wrk[0] = &pp->spl[IIIIIIIlll];     
    pp->splt_wrk[1] = &pp->spl[IIlIllIlIl];     
    pp->spl[lIIIIIIllII] = pp->spl[IIIIIIIlll];      
    pp->spl[IIlIIIIIIIl] = pp->spl[IIlIllIlIl];      
    IIllllllIlI(pp,pp->splt_wrk[1], &pp->spl[IIlIIIIIIIl], &pp->spl[lIIIIIIllII]
);
    return;
}









AR_VOID    IIllllllIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl, AR_INT32 *IlllIIIlll)
{
    AR_INT32   x1, x2, x3, x4, llIIllIIIl, IlIIlllIlI, lIlIIIllll;

    x3 = *IIIIIIIlll++;         
    x2 = *IIIIIIIlll++;         
    x1 = *IIIIIIIlll;           
    if (x3 < x1)
        goto lIIlIIllllI;
    else
        goto IllIIIIllII;

llIlIIIIllI:
    x3 = *IIIIIIIlll++;         
    x2 = *IIIIIIIlll++;         

IllIIIIllII:
    x1 = *IIIIIIIlll--;
    x4 = (x2 + x3) >> 1;
    llIIllIIIl = (x1 + x2) >> 1;
    *IIIIIIIlll-- = llIIllIIIl;         
    IlIIlllIlI = (x2 + x3 + x1 + x2) >> 2;
    *IIIIIIIlll = IlIIlllIlI;           
    if (IlIIlllIlI < *IIlIllIlIl)       
        goto lIlIllIIlIl;
    lIlIIIllll = x4 - lIIlllIIlI;
    IlIIlllIlI = *IIIIIIIlll;           
    x3 = *IIlIllIlIl;           
    if (lIlIIIllll <= IlIIlllIlI)
        goto IIllIllIlll;
    IIIIIIIlll--;
    *IIIIIIIlll-- = x4;         
    *IIIIIIIlll = x3;           
    IllIIIlIlI(pp,pp->splt_wrk[0]);
    goto llIlIIlIlIl;

lIlIllIIlIl:
    lIlIIIllll = x4 - lIIlllIIlI;
    x3 = *IIlIllIlIl;           
    IIIIIIIlll--;
    if (lIlIIIllll <= x3)
        goto IlIIlIIllIl;
    *IIIIIIIlll-- = x4;         
    *IIIIIIIlll = x3;           
    IllIIIlIlI(pp,pp->splt_wrk[0]);
    goto llIlIIIIllI;

IIllIllIlll:
    IlIIlllIlI = *IIIIIIIlll--;         
    IIlIllIlIl++;
    *IIlIllIlIl++ = IlIIlllIlI;         
    *IIlIllIlIl++ = IlIIlllIlI;         
    IlllIIIlll = IllllIIllI(pp,pp->splt_wrk[0], IlllIIIlll);
    goto IIIllIIIIl;

IlIIlIIllIl:
    *IIIIIIIlll-- = x3;         
    *IIIIIIIlll-- = x3;         
    IIlIllIlIl++;
    IllIIIlIlI(pp,pp->splt_wrk[0]);
    goto IIIllIIIIl;

llIlIIlIlIl:
    x3 = *IIIIIIIlll++;         
    x2 = *IIIIIIIlll++;

lIIlIIllllI:
    IIlIllIlIl++;
    x1 = *IIIIIIIlll;
    x4 = (x2 + x3) >> 1;
    llIIllIIIl = (x1 + x2) >> 1;
    *IIlIllIlIl++ = x4;         
    IlIIlllIlI = (x2 + x3 + x1 + x2) >> 2;
    *IIlIllIlIl = IlIIlllIlI;           
    if (IlIIlllIlI < x1)
        goto llIIIIllIIl;
    lIlIIIllll = llIIllIIIl - lIIlllIIlI;
    IlIIlllIlI = *IIlIllIlIl;           
    IIIIIIIlll--;
    if (lIlIIIllll <= IlIIlllIlI)
        goto lIlIIlIlIIl;
    *IIIIIIIlll-- = llIIllIIIl;         
    *IIIIIIIlll = IlIIlllIlI;           
    IlllIIIlll = IllllIIllI(pp,pp->splt_wrk[0], IlllIIIlll);
    goto llIlIIIIllI;

llIIIIllIIl:
    lIlIIIllll = llIIllIIIl - lIIlllIIlI;
    x1 = *IIIIIIIlll--;         
    IlIIlllIlI = *IIlIllIlIl;
    if (lIlIIIllll <= x1)
        goto IIIIlllllII;
    *IIIIIIIlll-- = llIIllIIIl;         
    *IIIIIIIlll = IlIIlllIlI;           
    IlllIIIlll = IllllIIllI(pp,pp->splt_wrk[0], IlllIIIlll);
    goto llIlIIlIlIl;

IIIIlllllII:
    IIlIllIlIl++;
    *IIlIllIlIl++ = x1;         
    *IIlIllIlIl++ = x1;         
    IlllIIIlll = IIIlIllllII(pp,pp->splt_wrk[0], IlllIIIlll);
    goto IIIllIIIIl;

lIlIIlIlIIl:
    IlIIlllIlI = *IIlIllIlIl++;
    *IIIIIIIlll-- = IlIIlllIlI;         
    *IIIIIIIlll-- = IlIIlllIlI;         
    IlllIIIlll = IllllIIllI(pp,pp->splt_wrk[0], IlllIIIlll);
    goto IIIllIIIIl;

IIIllIIIIl:
    *IIIIIIIlll = codeMARK;
    pp->splt_sav[0] = IlllIIIlll;  
    pp->splt_sav[1] = --IIlIllIlIl; 
    return;
}

AR_VOID    IllIIIlIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll)
{
    AR_INT32   y1, y2, y3;

    y3 = *IIIIIIIlll++;                         
    y2 = *IIIIIIIlll++;
    y1 = *IIIIIIIlll--;
    *IIIIIIIlll-- = (y1 + y2) >> 1;             
    *IIIIIIIlll-- = (y1 + y2 + y3 + y2) >> 2;   
    *IIIIIIIlll-- = (y3 + y2) >> 1;             
    *IIIIIIIlll   = y3;
    pp->splt_wrk[0] = IIIIIIIlll;
    return;
}

AR_INT32*  IllllIIllI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl)
{
    AR_INT32   y1, y2, y3, IlllllIIIl;

    y3 = *IIIIIIIlll++;                 
    y2 = *IIIIIIIlll++;
    y1 = *IIIIIIIlll--;
    IlllllIIIl = (y1 + y2 + y3 + y2) >> 2;
    *IIIIIIIlll-- = (y1 + y2) >> 1;     
    *IIIIIIIlll = IlllllIIIl;
    IIlIllIlIl++;
    *IIlIllIlIl++ = (y3 + y2) >> 1;     
    *IIlIllIlIl = IlllllIIIl;
    pp->splt_wrk[0] = IIIIIIIlll;
    return(IIlIllIlIl);
}

AR_INT32*  IIIlIllllII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl)
{
    AR_INT32   y1, y2, y3;

    IIlIllIlIl++;
    y3 = *IIIIIIIlll++;                         
    y2 = *IIIIIIIlll++;
    y1 = *IIIIIIIlll;
    *IIlIllIlIl++ = (y3 + y2) >> 1;             
    *IIlIllIlIl++ = (y1 + y2 + y3 + y2) >> 2;   
    *IIlIllIlIl++ = (y1 + y2) >> 1;             
    *IIlIllIlIl = y1;
    pp->splt_wrk[0] = IIIIIIIlll;
    return(IIlIllIlIl);
}



#define llllIIIIlII  0
#define IlIIIIlllIl  1
#define lIllIIllllI 2
#define IlIllllIll           &pp->x_wrk_buf[1]
#define IIIlIIIllI        pp->y_wrk_buf
#define IIIllIIlII        IIIIIllIll

AR_VOID    lIlIlllIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 y1);
AR_VOID    llIllIlIIIl(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    IlIllllIIll(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    IIlllIllll(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    lIllIIIIIlI(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    IllllIlIllI(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    IlllIlIIlI(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    IIllIIllII(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    lIIIIlIllII(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    IllIlIIlII(PTArVarGlobalAll_forCurvGen pp,INT16 Illllllllll, INT16 
IIIIlIlllI);
AR_VOID    lllllIIllll(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    lIllllllIl(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    lIIIlllIIl(PTArVarGlobalAll_forCurvGen pp,INT16 y);
AR_VOID    IllIllllIII(PTArVarGlobalAll_forCurvGen pp);





AR_VOID    lIIllIIIIIl(PTArVarGlobalAll_forCurvGen pp)
{
    
    pp->OutputEntry = (ENTRY_FUNC)lIlIlllIlI;

    
    pp->IsQ4 = -1;

    
    pp->str_ptr = &pp->x_grid[0];

    
    pp->state = 6;

    
    
    
    pp->grid = codeMARK;

    
    pp->GridOffset = pp->grid_scal = 0x10;
    return;
}


AR_INT32   lllIlIllll(PTArVarGlobalAll_forCurvGen pp,AR_INT32 IllIIlIIll, 
AR_INT32 y1)
{
    AR_INT32   IlIIlllIII;

    pp->AAa1 = y1;
    pp->Aa0 = pp->grid;

    IlIIlllIII = pp->grid;
    pp->grid = IllIIlIIll;

    if (IllIIlIIll < IlIIlllIII)
        IllllIlIllI(pp);
    else if (IllIIlIIll > IlIIlllIII)
        IlIllllIIll(pp);
    else
        IlllIlIIlI(pp);

    return(pp->Aa0);
}

AR_VOID    lIlIlllIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 y1)
{
    pp->AAa1 = y1;
    pp->Aa0 = pp->grid;
    pp->grid = pp->p + pp->GridOffset;
    if (pp->grid < pp->Aa0)     
        lIllIIIIIlI(pp);
    else if (pp->grid > pp->Aa0)
        llIllIlIIIl(pp);
    else
        IlllIlIIlI(pp);
    return;
}

AR_VOID    llIllIlIIIl(PTArVarGlobalAll_forCurvGen pp)
{
    
    pp->CvGenOut = pp->OutputEntry;
    IlIllllIIll(pp);
    return;
}


AR_VOID    lllIIIllIII(PTArVarGlobalAll_forCurvGen pp)
{
    IIllIIllII(pp);
    if (pp->ExtendY < pp->CurrentY)
        IIlIlIlIlI(pp,pp->CurrentY);
    else        
        if (pp->Directflag) {
            IIlIlIlIlI(pp,pp->ExtendY);
            IIlIlIlIlI(pp,pp->CurrentY);
            IIlllIllll(pp);
            pp->Directflag = 0;
            return;
        } else
            IIlIlIlIlI(pp,pp->ExtendY);

    IIlIlIlIlI(pp,pp->ExtendY);
    IIlllIllll(pp);
    return;
}


AR_VOID    IlIIIlllIlI(PTArVarGlobalAll_forCurvGen pp)
{
    IIllIIllII(pp);
    IIlIlIlIlI(pp,pp->CurrentY);
    IIIllIIlII(pp,pp->AAa1);
    return;
}

AR_VOID    IlIIIIlIIII(PTArVarGlobalAll_forCurvGen pp)
{
    IIIllIIlII(pp,pp->AAa1);
    return;
}

AR_VOID    IIIllllIIlI(PTArVarGlobalAll_forCurvGen pp)
{
    if (pp->CurrentY < pp->ExtendY)
        IIIllIIlII(pp,pp->AAa1);
    else {
        IIlIlIlIlI(pp,pp->ExtendY);
        IIlllIllll(pp);
    }
    return;
}

AR_VOID    IIIllIIIIIl(PTArVarGlobalAll_forCurvGen pp)
{
    pp->state = 4;
    
    
    pp->FirstY = pp->AAa1;
    pp->OutputEntry = (ENTRY_FUNC)IIIIIllIll;
    IIlllIllll(pp);
    return;
}

AR_VOID    lIIlIlIIlll(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   llIlIIIIII;

    IIllIIllII(pp);
    
    if (pp->CurrentY <= pp->ExtendY)
        llIlIIIIII = pp->ExtendY;
    else {
        llIlIIIIII = pp->CurrentY;
        pp->CurrentY = pp->ExtendY;
    }

    pp->FirstY = llIlIIIIII;
    *pp->BoundAddress       = codeMARK;
    *(pp->BoundAddress + 1) = codeMARK;
    IIIllIIlII(pp,pp->AAa1);
    return;
}

AR_VOID    IllllIllIlI(PTArVarGlobalAll_forCurvGen pp)
{
    IIllIIllII(pp);
    
    *pp->BoundAddress       = codeMARK;
    *(pp->BoundAddress + 1) = codeMARK;
    IIIllIIlII(pp,pp->AAa1);
    return;
}

AR_VOID    IIlllIllll(PTArVarGlobalAll_forCurvGen pp)
{
    
    pp->CurrentY = pp->AAa1;
    return;
}

AR_VOID    lIllIIIIIlI(PTArVarGlobalAll_forCurvGen pp)
{
    
    pp->CvGenOut = pp->OutputEntry;
    IllllIlIllI(pp);
    return;
}


AR_VOID    IIIIllIlIll(PTArVarGlobalAll_forCurvGen pp)
{
    IIllIIllII(pp);
    if (pp->ExtendY >= pp->CurrentY)
        IIlIlIlIlI(pp,pp->CurrentY);
    else        
        if (pp->Directflag) {
            IIlIlIlIlI(pp,pp->ExtendY);
            IIlIlIlIlI(pp,pp->CurrentY);
            IIlllIllll(pp);
            pp->Directflag = 0;
            return;
        } else
            IIlIlIlIlI(pp,pp->ExtendY);
    IIlIlIlIlI(pp,pp->ExtendY);
    IIlllIllll(pp);
    return;
}

AR_VOID    lIlllllIIII(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   lIllIIIIIl;
    INT16   lllIlIIIIl;

    lIllIIIIIl = pp->ExtendY;
    pp->ExtendY = pp->CurrentY;
    pp->CurrentY = pp->AAa1;
    pp->AAa1 = lIllIIIIIl;
    lIIIIlIllII(pp);

    lllIlIIIIl = -3;
    do {
        IIlIlIlIlI(pp,pp->ExtendY);
    } while (lllIlIIIIl++ < 0);

    *pp->BoundAddress       = codeMARK;
    *(pp->BoundAddress + 1) = codeMARK;
    return;
}

AR_VOID    lIlIIIIllll(PTArVarGlobalAll_forCurvGen pp)
{
    INT16   lllIlIIIIl;

    lIIIIlIllII(pp);
    IIIIIllIll(pp,pp->AAa1);

    lllIlIIIIl = -2;
    do {
        IIlIlIlIlI(pp,pp->ExtendY);
    } while(lllIlIIIIl++ < 0);

    *pp->BoundAddress       = codeMARK;
    *(pp->BoundAddress + 1) = codeMARK;
    return;
}

AR_VOID    IlIlIIlIlII(PTArVarGlobalAll_forCurvGen pp)
{
    if (pp->CurrentY < pp->ExtendY) {
        IIlIlIlIlI(pp,pp->ExtendY);
        IIlllIllll(pp);
    } else
        IIIllIIlII(pp,pp->AAa1);
    return;
}

AR_VOID    IlIllllIIll(PTArVarGlobalAll_forCurvGen pp)
{
    INT16   lIllIIIIIl, y;

    y = 0;
    lIllIIIIIl = pp->state;
    pp->state = y;

   

    switch (lIllIIIIIl)
    {
      case 0:
        IlIIIIlIIII(pp);
        break;
      case 1:
        IIIllllIIlI(pp);
        break;
      case 2:
        IlIIIlllIlI(pp);
        break;
      case 3:
        lllIIIllIII(pp);
        break;
      case 4:
        IllllIllIlI(pp);
        break;
      case 5:
        lIIlIlIIlll(pp);
        break;
      case 6:
        IIIllIIIIIl(pp);
        break;
    }



    return;
}
AR_VOID    IllllIlIllI(PTArVarGlobalAll_forCurvGen pp)
{
    INT16   lIllIIIIIl, y;

    y = 2;
    lIllIIIIIl = pp->state;
    pp->state = y;


    switch (lIllIIIIIl)
    {
      case 0:
        IlIIIlllIlI(pp);
        break;
      case 1:
        IIIIllIlIll(pp);
        break;
      case 2:
        IlIIIIlIIII(pp);
        break;
      case 3:
        IlIlIIlIlII(pp);
        break;
      case 4:
        lIlllllIIII(pp);
        break;
      case 5:
        lIlIIIIllll(pp);
        break;
      case 6:
        IIIllIIIIIl(pp);
        break;
    }




    return;
}

AR_VOID    lllIllllIII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 IllIIlIIll, 
AR_INT32 y1)
{
    pp->Aa0 = IllIIlIIll;
    pp->AAa1 = y1;
    pp->CvGenOut = (CVGEN_FUNC)lIlIlllIlI;
    IlllIlIIlI(pp);
    return;
}

AR_VOID    IlllIlIIlI(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   IlIlIlllII;

    switch(pp->state) {
        case 0:     
        case 2:     
            if (pp->state == 0)
                pp->state = 1;
            else
                pp->state = 3;
            pp->ExtendY = pp->AAa1;
            pp->Directflag = 0;
            break;
        case 4:     
            pp->state = 5;
            pp->ExtendY = pp->AAa1;
            *pp->BoundAddress = codeMARK;
            pp->BoundaryY = (AR_INT32 *)pp->BoundAddress + 2;
            *(pp->BoundAddress + 1)= codeMARK;
        case 5:     
        case 3:     
        case 1:     
            if (pp->CurrentY < pp->ExtendY) {
                if (pp->AAa1 >= pp->ExtendY) {
                    pp->ExtendY = pp->AAa1;
                    break;
                }
                if (pp->AAa1 >= pp->CurrentY)
                    break;
            } else {
                
                if (pp->AAa1 < pp->ExtendY) {
                    pp->ExtendY = pp->AAa1;
                    break;
                }
                if (pp->AAa1 <= pp->CurrentY)
                    break;
            }
            IlIlIlllII = pp->ExtendY;
            pp->CurrentY = pp->ExtendY;
            pp->ExtendY = pp->AAa1;
            pp->AAa1 = IlIlIlllII;
            pp->Directflag = 1;
            break;
        case 6:     
            pp->grid = pp->Aa0;
            IIIllIIIIIl(pp);
            break;
    }
    return;
}

AR_VOID    IlllIllllI(PTArVarGlobalAll_forCurvGen pp)
{
    pp->Aa0 = pp->grid;
    IIllIIllII(pp);
    return;
}

AR_VOID    IIllIIllII(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   *IIIIIlllll;
    INT16   lllIlIIIIl;

    lllIlIIIIl = pp->IsQ4;  
    IIIIIlllll = pp->str_ptr;
    pp->Aa0 = pp->Aa0 >> 4;
    if (lllIlIIIIl >= 0)
        pp->Aa0 = pp->Aa0 << 1;
    *IIIIIlllll++ = pp->Aa0;
    pp->str_ptr = IIIIIlllll;       
    return;
}

AR_VOID    IIIlIlIIIlI(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   *IIIIIlllll;

    IIIIIlllll = pp->str_ptr;
    *IIIIIlllll++ = pp->Aa0;
    pp->str_ptr = IIIIIlllll;       
    return;
}

AR_VOID    lIIIIlIllII(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   *IIIIIlllll;

    IIIIIlllll = pp->str_ptr;
    pp->Aa0 = pp->Aa0 >> 4;
    *IIIIIlllll++ = pp->Aa0;
    *IIIIIlllll++ = pp->Aa0 + 1;
    pp->str_ptr = IIIIIlllll;
    return;
}

AR_VOID    IlIllIIIIII(PTArVarGlobalAll_forCurvGen pp)
{
    IllIllllIII(pp);
    return;
}

AR_VOID    llIIlllIlll(PTArVarGlobalAll_forCurvGen pp)
{
    INT16   IIIIlIlllI, lllIlIIIIl;

    
    IIIIlIlllI = pp->state;
    if (pp->state >= 4) {
        IllIllllIII(pp);
        return;
    }
    
    lllIlIIIIl = pp->IsQ4;
    pp->Aa0 = pp->grid >> 4;
    if (lllIlIIIIl++ >= 0)
        pp->Aa0 = pp->Aa0 << 1;
    pp->AAa1 = pp->Aa0 - pp->x_grid[0];     

    if (pp->AAa1 == 0)              
        IllIlIIlII(pp,llllIIIIlII, IIIIlIlllI);
    else if (pp->AAa1 < 0)
                IllIlIIlII(pp,lIllIIllllI, IIIIlIlllI);
         else
                IllIlIIlII(pp,IlIIIIlllIl, IIIIlIlllI);
    return;
}

AR_VOID    IllIlIIlII(PTArVarGlobalAll_forCurvGen pp,INT16 Illllllllll, INT16 
IIIIlIlllI)
{
    switch(Illllllllll) {
        case llllIIIIlII:
            switch(IIIIlIlllI) {
                case 0: goto llIllIlllll;
                case 1: goto lIlIIlIllIl;
                case 2:  
                    if (pp->FirstY < pp->CurrentY)
                        IIlIlIlIlI(pp,pp->CurrentY);
                    else        
                        IIlIlIlIlI(pp,pp->FirstY);
                    return;
                case 3:  
                    if (pp->FirstY <= pp->CurrentY) {           
                        if (pp->ExtendY >= pp->CurrentY)        
                            IIlIlIlIlI(pp,pp->ExtendY);
                        else {                          
                            IIlIlIlIlI(pp,pp->CurrentY);
                            if (pp->ExtendY < pp->FirstY)       
                                lIllIlIIIIl(pp,pp->ExtendY);
                        }
                    } else {                            
                        if (pp->ExtendY < pp->CurrentY) {       
                                IIlIlIlIlI(pp,pp->FirstY);
                                lIllIlIIIIl(pp,pp->ExtendY);
                        } else {                        
                            if (pp->ExtendY > pp->FirstY)       
                                IIlIlIlIlI(pp,pp->ExtendY);
                            else                        
                                IIlIlIlIlI(pp,pp->FirstY);
                            lIllIlIIIIl(pp,pp->CurrentY);
                        }
                    }
                }
            break;
        case IlIIIIlllIl:
            switch(IIIIlIlllI) {
                case 1: 
                        lIllllllIl(pp);
                case 0: 
                        lIIIlllIIl(pp,-1);
                        IlllIllllI(pp);
                        break;
                case 3: 
                        lllllIIllll(pp);
                case 2: 
                        lIIIlllIIl(pp,0);
                }
            break;
        case lIllIIllllI:
            switch(IIIIlIlllI) {
                case 0: goto lllIllIlllI;
                case 1: goto IIlIIlIIIIl;
                case 2: goto IIIIIIllIll;
                case 3: goto lIlIIlIIIll;   
            }
            break;
        }
        return;

IIlIIlIIIIl:
lIlIIlIllIl:
    lIllllllIl(pp);

lllIllIlllI:
llIllIlllll:
    lIIIlllIIl(pp,-3);
    goto llIIIlIIlII;
lIlIIlIIIll:
    lllllIIllll(pp);
IIIIIIllIll:
    lIIIlllIIl(pp,-4);
    IlllIllllI(pp);
llIIIlIIlII:
    pp->Aa0 = pp->x_grid[0];
    pp->Aa0 = pp->Aa0+1;        
    IIIlIlIIIlI(pp);
    return;             
}

AR_VOID    lllllIIllll(PTArVarGlobalAll_forCurvGen pp)
{
    if (pp->ExtendY < pp->CurrentY)
        return;
    pp->CurrentY = pp->ExtendY;
    return;
}

AR_VOID    lIllllllIl(PTArVarGlobalAll_forCurvGen pp)
{
    pp->CurrentY = pp->ExtendY;
    return;
}

AR_VOID    lIIIlllIIl(PTArVarGlobalAll_forCurvGen pp,INT16 y)
{
    INT16  lllIlIIIIl;

    if (pp->AAa1 > 0)
        pp->AAa1 = -pp->AAa1;
    lllIlIIIIl = (INT16)( pp->AAa1 + y);
    do {
        IIlIlIlIlI(pp,pp->CurrentY);
    } while (lllIlIIIIl++ < 0);
    return;
}



AR_VOID    IllIllllIII(PTArVarGlobalAll_forCurvGen pp)
{
    IllllIIlIll(pp);
    IlllIllllI(pp);
    IlllIllllI(pp);
    IIlIlIlIlI(pp,pp->CurrentY);
    IIlIlIlIlI(pp,pp->ExtendY);
    return;
}

AR_VOID    IllIlllIlIl(PTArVarGlobalAll_forCurvGen pp)
{
    IIlllIllIII(pp,pp->state);
    IllIIIlIll(pp,1, IlIllllIll);
    IllIIIlIll(pp,2, IIIlIIIllI);
    IllIIIlIll(pp,3, pp->x_grid);
    return;
}



#define IIIIIlIlII       0x0002
#define IIIlllllll      llIIllIIIl
#define IIIIlIlllI       llIIllIIIl
#define llIlllIIlll     x2
#define lIIIllIIIII     y2

AR_VOID    IIlIIIIIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl);
AR_VOID    IlllIIlllII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 **IIIIIIlllI,
AR_INT32 ** IIIIllIIll,AR_INT32  x1,AR_INT32  x2,AR_INT32  y1,AR_INT32  y2,
AR_INT32  IllIlllIll);
AR_VOID    IlllIllIII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 y1);
AR_INT32   IIllIlIlIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl);
AR_VOID    lllllIIIlII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 **IIIIIIlllI,
AR_INT32 ** IIIIllIIll,AR_INT32 x1,AR_INT32 x2,AR_INT32 y1,AR_INT32 y2,AR_INT32 
IllIlllIll);
AR_VOID    IIlIllIIIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 y1);



AR_VOID    lIIIIllIllI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl, AR_INT32 x1, AR_INT32 x2)
{
    AR_INT32   y1, y2;

    pp->GridSave = pp->p;
    y1 = *IIlIllIlIl--;
    y2 = *IIlIllIlIl--;
    IlllIIlllII(pp,&IIIIIIIlll, &IIlIllIlIl, x1, x2, y1, y2, pp->p);
    IIlIIIIIlI(pp,IIIIIIIlll, IIlIllIlIl);
    return;
}

AR_VOID    lllIIlIlIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl)
{
    AR_INT32   lIlIIIllll, lIIllIIIlI, y;

    pp->GridSave = pp->p;
    lIIllIIIlI = pp->p - pp->grid_scal;
    y = *IIIIIIIlll;            
    lIlIIIllll = *IIlIllIlIl;           
    if (lIIllIIIlI == y)
        IlllIllIII(pp,lIlIIIllll);
    IIlIIIIIlI(pp,IIIIIIIlll, IIlIllIlIl);
    return;
}

AR_VOID    IIlIIIIIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl)
{
    AR_INT32   x1, x2, y1, y2;

    x1 = *IIIIIIIlll--;         
    x2 = *IIIIIIIlll--;         
    while (x2 != (signed)codeMARK) {
        y1 = *IIlIllIlIl--;
        y2 = *IIlIllIlIl--;
        IlllIIlllII(pp,&IIIIIIIlll, &IIlIllIlIl, x1, x2, y1, y2, pp->p);
        x1 = *IIIIIIIlll--;     
        x2 = *IIIIIIIlll--;     
    }

    x2 = pp->GridOffset;
    if (pp->p == pp->GridSave) {
        return;
    }
    pp->grid = (x2 << 1) + pp->p;
    return;
}




AR_VOID    IlllIIlllII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 **IIIIIIlllI,
AR_INT32 ** IIIIllIIll,AR_INT32  x1,AR_INT32  x2,AR_INT32  y1,AR_INT32  y2,
AR_INT32  IllIlllIll)
{
    AR_INT32   x3, llIIllIIIl, y3, IlIIlIlIII, IlllIIIlIl, IlIIlIllll;
    AR_INT32   *IIIIIIIlll, *IIlIllIlIl;

    IIIIIIIlll = *IIIIIIlllI;
    IIlIllIlIl = *IIIIllIIll;

    x3 = *IIIIIIIlll;
    if (x3 < IllIlllIll) {
        IlllIIIlIl = x3 - IllIlllIll + pp->grid_scal;
        if (IlllIIIlIl < 0) {
            *IIIIIIlllI = IIIIIIIlll;
            *IIIIllIIll = IIlIllIlIl;
            return;
        } else {
            IlIIlIlIII = x1 - IllIlllIll + pp->grid_scal;
            y3 = *IIlIllIlIl;
        }
    } else {
    
        y3 = *IIlIllIlIl;               
        while (x3 >= IllIlllIll) {
            *IIIIIIIlll++ = x3;         
            llIIllIIIl = x3 + x2;
            x2 = x1 + x2;       
            x3 = (llIIllIIIl + x2) >> 2;
            llIIllIIIl >>= 1;
            x2 >>= 1;
            *IIIIIIIlll++ = llIIllIIIl;         
            *IIlIllIlIl++ = y3;
            IIIlllllll= y3 + y2;
            y2= y1 + y2;
            y3 =(IIIlllllll + y2) >>2;  
            IIIlllllll >>= 1;
            y2 >>= 1;
            *IIlIllIlIl++ = IIIlllllll;
        }
        *IIIIIIIlll = x3;               

        IlllIIIlIl = x3 - IllIlllIll + pp->grid_scal;
        IlIIlIlIII = x1 - IllIlllIll + pp->grid_scal;
        *IIlIllIlIl = y3;               
        if (IlllIIIlIl <= 0) {
            *IIIIIIlllI = IIIIIIIlll;
            *IIIIllIIll = IIlIllIlIl;
            return;
        }
    }




    IlIIlIllll = y1 - y3;
    if (IlIIlIllll == 0) {
        goto lIIIllllIIl;
    } else {
        if (IlIIlIllll < 0)
          IlIIlIllll = -IlIIlIllll;
        if (IlIIlIllll >= IIIIIlIlII) {
            for ( ; ; ) {
                IIIIlIlllI  = (IlllIIIlIl + IlIIlIlIII) >> 1;
                if (IIIIlIlllI < 0) {
                    IlIIlIlIII = IIIIlIlllI;
                    y1 = (y1 + y3) >> 1;
                    IlIIlIllll = IlIIlIllll >> 1;
                } else {
                    IlllIIIlIl = IIIIlIlllI;
                    y3 = (y1 + y3) >> 1;
                    IlIIlIllll = IlIIlIllll >> 1;
                }
                if (IlIIlIllll <= IIIIIlIlII)
                    break;
            }
        }
    }
lIIIllllIIl:
    *IIIIIIlllI = IIIIIIIlll;
    *IIIIllIIll = IIlIllIlIl;

    
#ifdef IlIlIIlIIll
    if ((y1 & 0x0000000f) == 8)
        IlllIllIII(pp,y3);
    else if ((y3 & 0x0000000f) == 8)
        IlllIllIII(pp,y1);
    else if (y1 >= y3)
        IlllIllIII(pp,y3);
    else
        IlllIllIII(pp,y1);
#else
    if (y1 >= y3)
        IlllIllIII(pp,y3);
    else
        IlllIllIII(pp,y1);
#endif
        return;
}

AR_VOID    IlllIllIII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 y1)
{
    if (pp->startlin != 0) {
        if (pp->startlin == 1) {
            pp->prevopty = y1 << 4;
            pp->startlin = 2;
        } else
            y1 = (pp->prevopty + 8) >> 4;
        if (pp->CvGenOut == (CVGEN_FUNC)lIlIlllIlI)
          lIlIlllIlI(pp,y1);
        else
          IIIIIllIll(pp,y1);
        
        pp->prevopty += pp->linediff;
    } else
        if (pp->CvGenOut == (CVGEN_FUNC)lIlIlllIlI)
          lIlIlllIlI(pp,y1);
        else
          IIIIIllIll(pp,y1);
    

    
    pp->p = pp->p + pp->grid_scal;
    return;
}

AR_VOID    IIlllllllII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl, AR_INT32 x1, AR_INT32 x2)
{
    AR_INT32   y1, y2;

    pp->GridSave = pp->p;
    y1 = *IIlIllIlIl--;
    y2 = *IIlIllIlIl--;
    lllllIIIlII(pp,&IIIIIIIlll, &IIlIllIlIl, x1, x2, y1, y2, pp->p);
    IIllIlIlIlI(pp,IIIIIIIlll, IIlIllIlIl);
    return;
}

AR_INT32   IllIllIIIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl)
{
    AR_INT32   lIlIIIllll, lIIllIIIlI, y;

    pp->GridSave = pp->p;
    lIIllIIIlI = pp->p + pp->grid_scal;
    y = *IIIIIIIlll;            
    lIlIIIllll = *IIlIllIlIl;           
    if (lIIllIIIlI == y)
        IIlIllIIIl(pp,lIlIIIllll);
    lIIllIIIlI = IIllIlIlIlI(pp,IIIIIIIlll, IIlIllIlIl);
    return(lIIllIIIlI);
}


AR_INT32   IIllIlIlIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIIIIIIlll, 
AR_INT32 *IIlIllIlIl)
{
    AR_INT32   x1, x2, y1, y2;

    x1 = *IIIIIIIlll--;         
    x2 = *IIIIIIIlll--;         
    while (x2 != (signed)codeMARK) {
        y1 = *IIlIllIlIl--;
        y2 = *IIlIllIlIl--;
        lllllIIIlII(pp,&IIIIIIIlll, &IIlIllIlIl, x1, x2, y1, y2, pp->p);
        x1 = *IIIIIIIlll--;     
        x2 = *IIIIIIIlll--;     
    }
    pp->Spec_r1 = IIlIllIlIl;

    x2 = pp->GridOffset;
    if (pp->p == pp->GridSave) {
        return(x1);
    }
    pp->grid = (x2 << 1) + pp->p;
    return(x1);
}

AR_VOID    lllllIIIlII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 **IIIIIIlllI,
AR_INT32 ** IIIIllIIll,AR_INT32 x1,AR_INT32 x2,AR_INT32 y1,AR_INT32 y2,AR_INT32 
IllIlllIll)
{
    AR_INT32   x3, llIIllIIIl, y3, IlIIlIlIII, IlllIIIlIl, IlIIlIllll;
    AR_INT32   *IIIIIIIlll, *IIlIllIlIl;

    IIIIIIIlll = *IIIIIIlllI;
    IIlIllIlIl = *IIIIllIIll;
    x3 = *IIIIIIIlll;
    if (x3 > IllIlllIll) {
    
        IlllIIIlIl = x3 - IllIlllIll - pp->grid_scal;
        if (IlllIIIlIl > 0) {
            *IIIIIIlllI = IIIIIIIlll;
            *IIIIllIIll = IIlIllIlIl;
            return;
        } else {
            IlIIlIlIII = x1 - IllIlllIll - pp->grid_scal;
            y3 = *IIlIllIlIl;
        }
    } else {
    
        y3 = *IIlIllIlIl;               

        while (x3 <= IllIlllIll) {
            *IIIIIIIlll++ = x3;         
            llIIllIIIl = x3 + x2;
            x2 = x1 + x2;       
            x3 = (llIIllIIIl + x2) >> 2;
            llIIllIIIl >>= 1;
            x2 >>= 1;
            *IIIIIIIlll++ = llIIllIIIl;         
            *IIlIllIlIl++ = y3;
            IIIlllllll= y3 + y2;
            y2= y1 + y2;
            y3 = (IIIlllllll + y2) >> 2;
            IIIlllllll >>= 1;
            y2 >>= 1;
            *IIlIllIlIl++ = IIIlllllll;
        }
        *IIIIIIIlll = x3;               

        IlllIIIlIl = x3 - IllIlllIll - pp->grid_scal;
        IlIIlIlIII = x1 - IllIlllIll - pp->grid_scal;
        *IIlIllIlIl = y3;
        if (IlllIIIlIl > 0) {
            *IIIIIIlllI = IIIIIIIlll;
            *IIIIllIIll = IIlIllIlIl;
            return;
        }
    }




    IlIIlIllll = y1 - y3;
    if (IlIIlIllll == 0) {
        goto lIlllIllIlI;
    } else {
        if (IlIIlIllll < 0)
            IlIIlIllll = -IlIIlIllll;
        if (IlIIlIllll >= IIIIIlIlII) {
            for ( ; ; ) {
                IIIIlIlllI = (IlllIIIlIl + IlIIlIlIII) >> 1;
                if (IIIIlIlllI >= 0) {
                    IlIIlIlIII = IIIIlIlllI;
                    y1 = (y1 + y3) >> 1;
                    IlIIlIllll = IlIIlIllll >> 1;
                } else {
                    IlllIIIlIl = IIIIlIlllI;
                    y3 = (y1 + y3) >> 1;
                    IlIIlIllll = IlIIlIllll >> 1;
                }
                if (IlIIlIllll <= IIIIIlIlII)
                    break;
            }
        }
    }
lIlllIllIlI:
    *IIIIIIlllI = IIIIIIIlll;
    *IIIIllIIll = IIlIllIlIl;

    
    if (y1 < y3)
        IIlIllIIIl(pp,y3);
    else
        IIlIllIIIl(pp,y1);
    return;
}

AR_VOID    IIlIllIIIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 y1)
{
    if (pp->startlin != 0) {
        if (pp->startlin == 1) {
            pp->prevopty = y1 << 4;
            pp->startlin = 2;
        } else
            y1 = (pp->prevopty + 8) >> 4;
        if (pp->CvGenOut == (CVGEN_FUNC)lIlIlllIlI)
          lIlIlllIlI(pp,y1);
        else
          IIIIIllIll(pp,y1);
        
        pp->prevopty -= pp->linediff;
    } else
        if (pp->CvGenOut == (CVGEN_FUNC)lIlIlllIlI)
          lIlIlllIlI(pp,y1);
        else
          IIIIIllIll(pp,y1);
    
      

    
    pp->p = pp->p - pp->grid_scal;
    return;
}




#define IlIIIllIll  34      
#define llllllIIllI  72      
#define llIlllIlII  142     
#define IlIIIllIII  180     
#define lIIlllIIlI        0x0002
#define lllIIIIIIIl        codeMARK
#define IIIlllIllIl     0x00000008
#define IIlllIllIl       0xfffffff0
#define lIlIIIlIIl              0
#define lIIllIIIll            1
#define IllIIIIIIl          0
#define lIllllIIIII          1
#define llIlIIlIIl            pp->pathbuff
#define lIlIIIlIIll        232 + 8
#define IlIllllIll           &pp->x_wrk_buf[1]
#define lIlIIllIllI          pp->y_wrk_buf
#define IIIlIIIllI        pp->y_wrk_buf
#define IllIIIIlIll    0                                           
#define lIlIlIllIIl         (IllIIIIlIll + sizeof(AR_INT32) * 240)        
#define llIIllIlIlI   (lIlIlIllIIl + sizeof(AR_INT32) * 146 * 2)         
#define lIIllllIIlI   (llIIllIlIlI + sizeof(AR_INT32) * 61 * 2)    
#define lllIIllllIl      (lIIllllIIlI + sizeof(AR_INT32) * 60 * 2)    
#define IIIllIIlIll      (lllIIllllIl + sizeof(AR_INT32) * 25)

AR_VOID    llIlIIIIlIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIlIllllIl);
AR_VOID    IlIllllIlII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIlIllllIl);
AR_VOID    lIIllllIII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 x1, AR_INT32 y1);
AR_VOID    IIlIlIIllll(PTArVarGlobalAll_forCurvGen pp,AR_INT32 x1);
AR_VOID    IIllIIlIllI(PTArVarGlobalAll_forCurvGen pp,INT16 IIIllIlIIII);
AR_VOID    IlIlIllIIIl(PTArVarGlobalAll_forCurvGen pp,INT16 IlIllllIlI);
AR_VOID    IIIllIIIll(PTArVarGlobalAll_forCurvGen pp);
AR_INT32*  lIIIlIlIlIl(PTArVarGlobalAll_forCurvGen pp,INT16 IlIllllIlI, AR_INT32
 **IIIIIIIlll);
AR_VOID    llllIllIIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 x1, AR_INT32 y1);
AR_VOID    IIlIlIllIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 x1, AR_INT32 y1);
AR_VOID    lIlIIIIlIll(PTArVarGlobalAll_forCurvGen pp,INT16 IlIllllIlI, AR_INT32
 *IIIIIIIlll, AR_INT32 *IIIIIlllll);
AR_VOID    IlIllIIllll(PTArVarGlobalAll_forCurvGen pp,INT16 IlIllllIlI, AR_INT32
 *IIIIIIIlll);
AR_VOID    IllllIlllIl(PTArVarGlobalAll_forCurvGen pp);
AR_VOID    lIIlllllIll(PTArVarGlobalAll_forCurvGen pp);
INT16   IIIlIlIllll(PTArVarGlobalAll_forCurvGen pp,INT16 *lllllIIIIll);










AR_VOID    IllIIlIllll(PTArVarGlobalAll_forCurvGen pp)
{
    INT16   lIIIlIIlIll, lIIlIllIIl;


   pp->grid = 0L;
   pp->grid_scal = 0L;
   pp->CurrentY = 0L;
   pp->ExtendY = 0L;
   pp->FirstY = 0L;
   pp->IsQ4 = 0;
   pp->state = 0;
   pp->GridOffset = 0L;
   pp->p = 0L;
   pp->l_p_link = 0;


   
   pp->numXPT = 0;
   pp->cntOUT = 0;
   pp->Directflag=0;
   pp->Aa0=0L;
   pp->AAa1=0L;
   pp->GridSave = 0L; 
   pp->pnt_flag = 0;
   pp->pathflag = 0;
   pp->prevopty = 0L;
   pp->linediff = 0L;
   pp->startlin = 0L;

    pp->pathflag = -1;
    pp->l_p_link =(INT16) llIlIIlIIl[lIlIIIlIIll - 1];

    pp->x_wrk_buf[0] = codeMARK;
    pp->CvGenOut = (CVGEN_FUNC)lIlIlllIlI;   
    lIIllIIIIIl(pp);               

    
    lIIIlIIlIll = IIIlIlIllll(pp,&lIIlIllIIl);

    if (lIIIlIIlIll == IllIIIIIIl)
        IlIllllIlII(pp,&llIlIIlIIl[lIIlIllIIl]);
    else
        llIlIIIIlIl(pp,&llIlIIlIIl[lIIlIllIIl]);
    return;
}

AR_VOID    llIlIIIIlIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIlIllllIl)
{
    AR_INT32   y, *IIIIIlllll;

    IIlIllllIl += 2;
    
    IIIlIlIIlIl(pp);
    pp->pnt_flag = 1;

    
    pp->BoundAddress = IIlIllllIl;

    
    pp->seg_ptr = IIlIllllIl + 2;           
    lIlllIlIIlI(pp,pp->seg_ptr);

    IIIIIlllll = pp->splt_sav[0];
    y = *pp->splt_sav[1];

    pp->FirstY = *IIIIIlllll;
    lIIllllIII(pp,y, *IIIIIlllll);
    lllIIlIlIl(pp,pp->splt_sav[1], IIIIIlllll);
    llIlllIIllI(pp);
    IIllIIlIllI(pp,lIIllIIIll);
    return;
}

AR_VOID    IlIllllIlII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 *IIlIllllIl)
{
    AR_INT32   *IIIIIlllll, y;

    
    llIlllIIllI(pp);
    pp->pnt_flag = -1;
    
    pp->BoundAddress = IIlIllllIl + 2;
    pp->seg_ptr = IIlIllllIl;
    IIIIIlllll = IIlIllllIl;
    y = *IIIIIlllll++;
    pp->FirstY = *IIIIIlllll;
    IIlIlIIllll(pp,y);
    IIllIIlIllI(pp,lIlIIIlIIl);
    return;
}









AR_VOID    lllIlIlllIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 x1, AR_INT32 y1)
{
    if (pp->GridOffset < 0)
        return;
    lIIllllIII(pp,x1, y1);
    return;
}

AR_VOID    lIIllllIII(PTArVarGlobalAll_forCurvGen pp,AR_INT32 x1, AR_INT32 y1)
{
    AR_INT32   lIIllIIIlI, lIlIIIllll;

    
    pp->GridOffset = -pp->grid_scal;

    
    lIlIIIllll = IIlllIllIl & x1;
    lIIllIIIlI = x1 - lIlIIIllll;
    pp->p = lIlIIIllll + pp->grid_scal;
    if (lIIllIIIlI != 0) {
        lIIllIIIlI = lIIllIIIlI << 1;
        pp->p += pp->grid_scal;
        if (lIIllIIIlI < pp->grid_scal) {
            
            lIIllIIIlI = lIlIIIllll;
#ifdef lIIIIIIllI
            lllIlIllll(pp,lIIllIIIlI, y1);
#else
            lIIllIIIlI = lllIlIllll(pp,lIIllIIIlI, y1);
#endif
        }
    }
    pp->CvGenOut = (CVGEN_FUNC)lIlIlllIlI;
    return;
}


AR_VOID    IIlIlIIllll(PTArVarGlobalAll_forCurvGen pp,AR_INT32 x1)
{
    AR_INT32   lIlIIIllll;

    lIlIIIllll = IIlllIllIl & x1;
    pp->GridOffset = pp->grid_scal;
    pp->p = lIlIIIllll - pp->grid_scal;         
    return;
}


AR_VOID    IIllIIlIllI(PTArVarGlobalAll_forCurvGen pp,INT16 IIIllIlIIII)
{
    AR_INT32   *IIIIIIIlll, *IIlIllIlIl, *IIIIIlllll;
    AR_INT32   x1, x2, x3, y1, y2, y3, lIIllIIIlI, lIlIIIllll, lllIlIIIIl;

    if (IIIllIlIIII == lIIllIIIll)
        goto IIlIllIllI;
    else
        goto lIIllllllI;

IIlIllIllI:      
    IIIIIIIlll = pp->seg_ptr;

lIIIIIIIIll:
    x1 = *IIIIIIIlll++;
    IIIIIIIlll++;
    x2 = *IIIIIIIlll++;
    y2 = *IIIIIIIlll++;
    if (x2 != (signed)codeMARK) {       
        x3 = *IIIIIIIlll;
        if (x3 > x2) {
            if (x1 > x2) {
                
                lIlIIIllll = (x1 - x2) - lIIlllIIlI;
                if (lIlIIIllll > 0) {
                    
                    x3 = *IIIIIIIlll;
                    if ((x3 - x2) > lIIlllIIlI) { 
                        IIIIIlllll = pp->seg_ptr;
                        pp->seg_ptr = IIIIIIIlll;
                        x1 = *IIIIIlllll++;             
                        IIlIlIllIl(pp,x1, *IIIIIlllll);
                        goto llIIIlIIIIl;
                    } else {
                        
                        x2 = *IIIIIIIlll--;             
                        IIIIIIIlll--;                   
                        *IIIIIIIlll++ = x2;
                        IIIIIIIlll++;                   
                        x3 = *IIIIIIIlll;
                        if (x1 < x2)
                            goto IlllIIIIlI;
                        else if (x1 == x2)
                            goto lIlIIllIIll;
                    }
                } else {
                    
                    x2 = x1;                    
                    x3 = *IIIIIIIlll--;
                    IIIIIIIlll--;                       
                    *IIIIIIIlll++ = x2;
                    IIIIIIIlll++;                       
                    if (x3 > x2)                
                        goto IlllIIIIlI;
                    else if (x3 == x2)
                        goto lIlIIllIIll;
                }
            } else
                goto IlllIIIIlI;
        } else if (x3 == x2) {
            if (x1 < x2)
                goto IlllIIIIlI;
            else if (x1 > x2)
                goto lIIIIIIllIl;
            goto lIlIIllIIll;
        } else if (x1 >= x2)
            goto lIIIIIIllIl;
        else
            goto llIlIIllIll;
    } else {
        if (y2 == 0) {          
            lllIlIIIIl = -1;
            goto IIIIlIIllIl;
        } else if (y2 == (signed)codeMARK) {
           IlIlIllIIIl(pp,lIIllIIIll);      
           return;
        }

        
        IIIIIIIlll = &llIlIIlIIl[y2];
        pp->seg_ptr = &llIlIIlIIl[y2];

        if (pp->pathflag != -1) {
            if (pp->pathflag != y2)
                goto lIIIIIIIIll;
            else {
                IIIllIIIll(pp);
                return;
            }
        } else {
            pp->pathflag =(INT16) y2;
            goto lIIIIIIIIll;
        }
    }
lIIIIIIllIl:
    IIlIllIlIl = lIIIlIlIlIl(pp,lIlIIIlIIl, &IIIIIIIlll);
    goto lIlllIIllII;

IlllIIIIlI:
    pp->seg_ptr = IIIIIIIlll;       

    
    IIlIllIlIl = pp->y_wrk_buf;
#ifdef lIIIIIIllI
    IIIIIIIlll++;              
#else
    *IIIIIIIlll++;              
#endif
    *IIlIllIlIl++ = *IIIIIIIlll--;
    IIIIIIIlll--;               
    *IIlIllIlIl++ = *IIIIIIIlll--;
    IIIIIIIlll--;               
    *IIlIllIlIl = *IIIIIIIlll--;        

lIllIIIIlIl:
    x1 = *IIIIIIIlll;
    IIIIIIIlll = &pp->x_wrk_buf[1];
    *IIIIIIIlll = x3;
    lIIIIllIllI(pp,IIIIIIIlll, IIlIllIlIl, x1, x2);     
    goto IIlIllIllI;             

lIlIIllIIll:
    lllIlIIIIl = -1;
    goto IlIIllIIlII;

llIlIIllIll:
    IIIIIlllll = pp->seg_ptr;       
    pp->seg_ptr = IIIIIIIlll;       
    lIlIIIIlIIl(pp,IIIIIlllll);

    
    lllIIlIlIl(pp,&pp->spl[llllllIIllI], &pp->spl[IlIIIllIII]);

    
    IIIIIlllll = pp->splt_sav[0];           
    IIIIIIIlll = pp->splt_sav[1];           
    x1 = *IIIIIIIlll;
    if (*pp->seg_ptr >= x1) {
        
        lllIIlIlIl(pp,pp->splt_sav[1], pp->splt_sav[0]);
        goto IIlIllIllI;
    } else {
        IIlIlIllIl(pp,x1, *IIIIIlllll); 
        
        
        IllIllIIIl(pp,pp->splt_sav[1], pp->splt_sav[0]);
        goto lIIllllllI;
    }

lIIllllllI:
    
    IIIIIIIlll = pp->seg_ptr;
IIIlllIIIII:
    x1 = *IIIIIIIlll++;
    IIIIIIIlll++;
    x2 = *IIIIIIIlll++;
    y2 = *IIIIIIIlll++;
    if (x2 != (signed)codeMARK) {       
        x3 = *IIIIIIIlll;
        if (x3 < x2) {
            if (x1 < x2) {
                
                lIlIIIllll = (x1 - x2) + lIIlllIIlI;
                if (lIlIIIllll < 0) {   
       
                    x3 = *IIIIIIIlll;
                    lIlIIIllll = (x3 - x2) + lIIlllIIlI;
                    if (lIlIIIllll < 0) {
                        IIIIIlllll = pp->seg_ptr;
                        x1 = *IIIIIlllll++;     
                        lIIllllIII(pp,x1, *IIIIIlllll);
                        goto llIlIIllIll;
                    } else {
                        x2 = *IIIIIIIlll--;     
                        IIIIIIIlll--;
#ifdef lIIIIIIllI
                        IIIIIIIlll++;
#else
                        *IIIIIIIlll++;
#endif
                        IIIIIIIlll++;           
                        x3 = *IIIIIIIlll;
                        if (x1 > x2)
                            goto lIllllllll;
                        else if (x1 == x2)
                            goto lllllIllIll;
                    }
                } else {
                    
                    x2 = x1;            
                    x3 = *IIIIIIIlll--;
                    IIIIIIIlll--;               
                    *IIIIIIIlll++ = x2;
                    IIIIIIIlll++;               
                    if (x3 < x2)        
                        goto lIllllllll;
                    else if (x3 == x2)
                        goto lllllIllIll;
                }
            } else
                goto lIllllllll;
        } else if (x3 == x2) {
            if (x1 > x2)
                goto lIllllllll;
            else if (x1 < x2)
                goto lIlIIIIIlll;
            goto lllllIllIll;
        } else if (x1 > x2)
            goto lllllIIllIl;
    } else {
        if (y2 == 0)
            goto IIlIIIIIIlI;        
        else if (y2 == (signed)codeMARK) {
           IlIlIllIIIl(pp,lIlIIIlIIl);        
           return;
        }

        
        IIIIIIIlll = &llIlIIlIIl[y2];
        pp->seg_ptr = &llIlIIlIIl[y2];
        if (pp->pathflag != -1) {
            if (pp->pathflag != y2)
                goto IIIlllIIIII;
            else {
                IIIllIIIll(pp);
                return;
            }
        } else {
            pp->pathflag =(INT16) y2;
            goto IIIlllIIIII;
        }
    }
lIlIIIIIlll:
    IIlIllIlIl= lIIIlIlIlIl(pp,lIIllIIIll, &IIIIIIIlll);
    goto lIllIIIIlIl;


lIllllllll:
    pp->seg_ptr = IIIIIIIlll;       

       
    IIlIllIlIl = pp->y_wrk_buf;
#ifdef lIIIIIIllI
    IIIIIIIlll++;              
#else
    *IIIIIIIlll++;              
#endif
    *IIlIllIlIl++ =*IIIIIIIlll--;
    IIIIIIIlll--;               
    *IIlIllIlIl++ = *IIIIIIIlll--;
    IIIIIIIlll--;               
    *IIlIllIlIl = *IIIIIIIlll--;        

lIlllIIllII:
    x1 = *IIIIIIIlll;
    IIIIIIIlll = &pp->x_wrk_buf[1];
    *IIIIIIIlll = x3;
    IIlllllllII(pp,IIIIIIIlll, IIlIllIlIl, x1, x2);      
    goto lIIllllllI;             



lllllIllIll:
    lllIlIIIIl = 1;
    goto IlIIllIIlII;

lllllIIllIl:
    pp->seg_ptr = IIIIIIIlll;
llIIIlIIIIl:
    IIIIIlllll = pp->seg_ptr;
    lIlllIlIIlI(pp,IIIIIlllll);
    
    
    IllIllIIIl(pp,pp->top_d_pt[0], pp->top_d_pt[1]);

    
    IIIIIlllll = pp->splt_sav[0];           
    IIIIIIIlll = pp->splt_sav[1];           
    x1 = *IIIIIIIlll;
    if (*pp->seg_ptr <= x1)
        goto IlIlIIlIlll;

    lIIllllIII(pp,x1, *IIIIIlllll);

    
    
    lllIIlIlIl(pp,pp->splt_sav[1], pp->splt_sav[0]);
    goto IIlIllIllI;

IlIlIIlIlll:
    IllIllIIIl(pp,pp->splt_sav[1], pp->splt_sav[0]);
    goto lIIllllllI;

IIlIIIIIIlI:
    lllIlIIIIl = 1;
IIIIlIIllIl:
    IIIIIlllll = pp->seg_ptr;
    pp->seg_ptr = IIIIIIIlll;
    x3 = *IIIIIIIlll++;
    y3 = *IIIIIIIlll--;
    if (x1 == x3)
        goto IllllIIlIII;
    IIIIIlllll++;               
    y1 = *IIIIIlllll--;
    x1 = *IIIIIlllll++;         
    if (x1 < x3) {
        
        lllIlIlllIl(pp,x1, *IIIIIlllll);
        if (y3 == y1) {
            IlIllIIllll(pp,lIIllIIIll, IIIIIIIlll);
            goto llIlllIIII;
        } else {
            lIlIIIIlIll(pp,lIIllIIIll, IIIIIIIlll, IIIIIlllll);
            goto llIlllIIII;
        }
    } else {
        
        llllIllIIlI(pp,x1, *IIIIIlllll);
        if (y3 == y1) {
            IlIllIIllll(pp,lIlIIIlIIl, IIIIIIIlll);
            goto llIlllIIII;
        } else {
            lIlIIIIlIll(pp,lIlIIIlIIl, IIIIIIIlll, IIIIIlllll);
            goto llIlllIIII;
        }
    }


IlIIllIIlII:       
    IIIIIlllll = pp->seg_ptr;
    pp->seg_ptr = IIIIIIIlll;
IllllIIlIII:
    IIIIIIIlll++;                       
    x1 = *IIIIIlllll++;
    lIlIIIllll = x1 & IIlllIllIl;        
    lIIllIIIlI = lIlIIIllll - x1;
    if (lIIllIIIlI ==0) {
        lIIllIIIlI = lIlIIIllll;
    } else {
        lIIllIIIlI = (-lIIllIIIlI) << 1;        
        if (lllIlIIIIl++ >= 0) {
            if (lIIllIIIlI >= pp->grid_scal)
                lIIllIIIlI = lIlIIIllll + pp->grid_scal;
            else {
                lIIllIIIlI = lIlIIIllll;
#ifdef lIIIIIIllI
                y1 = *IIIIIlllll;
#else
                y1 = *IIIIIlllll--;
#endif
                lIIllIIIlI = lllIlIllll(pp,lIIllIIIlI, y1);
            }
        } else {
            if (lIIllIIIlI <= pp->grid_scal) {      
                lIIllIIIlI = lIlIIIllll;
            } else {
                lIIllIIIlI = lIlIIIllll +pp->grid_scal;     
#ifdef lIIIIIIllI
                y1 = *IIIIIlllll;
#else
                y1 = *IIIIIlllll--;
#endif
                lIIllIIIlI = lllIlIllll(pp,lIIllIIIlI, y1);
            }
        }
    }
    y3 = *IIIIIIIlll;           
    lllIllllIII(pp,lIIllIIIlI, y3);
llIlllIIII:
    if (pp->GridOffset < 0)
        goto IIlIllIllI;
    else
        goto lIIllllllI;
}

AR_VOID    IlIlIllIIIl(PTArVarGlobalAll_forCurvGen pp,INT16 IlIllllIlI)
{
    AR_INT32   x, y, lIIllIIIlI, lIlIIIllll, *IIlIllIlIl;

    if (pp->pnt_flag < 0) {
        IIlIllIlIl = pp->seg_ptr;
        x = *IIlIllIlIl++;
        y = *IIlIllIlIl;
    } else {
        if (IlIllllIlI == lIIllIIIll)
            IIlIlIllIl(pp,pp->spl[IlIIIllIll], pp->spl[llIlllIlII]);
#ifdef lIIIIIIllI
#else
        y = pp->spl[llIlllIlII];
#endif        
        x = IllIllIIIl(pp,&pp->spl[IlIIIllIll], &pp->spl[llIlllIlII]);
        y = *pp->Spec_r1;
    }

    lIlIIIllll = (x & IIlllIllIl);

#ifdef lIIIIIIllI
    lIIllIIIlI = x - lIlIIIllll;
    if (lIIllIIIlI) {
#else
    if (lIIllIIIlI = x - lIlIIIllll) {
#endif
        lIIllIIIlI = lIIllIIIlI << 1;
        lIIllIIIlI = lIIllIIIlI - pp->grid_scal;
        if (lIIllIIIlI < 0)
#ifdef lIIIIIIllI
        lllIlIllll(pp,lIlIIIllll, y);
#else
        lIIllIIIlI = lllIlIllll(pp,lIlIIIllll, y);
#endif
    }
    IIIllIIIll(pp);
    return;
}

AR_VOID    IIIllIIIll(PTArVarGlobalAll_forCurvGen pp)
{
    llIIlllIlll(pp);              
    IllllIlllIl(pp);
    lIIlllllIll(pp);
    IllIlllIlIl(pp);
    
    pp->BoundAddress = 0;
    return;
}

AR_INT32*  lIIIlIlIlIl(PTArVarGlobalAll_forCurvGen pp,INT16 IlIllllIlI, AR_INT32
 **IIIIIIIlll)
{
#ifdef lIIIIIIllI
    AR_INT32   *IIIIIlllll, *IIlIllIlIl, *lIIllIllII, x1;
#else
    AR_INT32   *IIIIIlllll, *IIlIllIlIl, *lIIllIllII, x1, x2, x3;
#endif
    IIIIIlllll = pp->seg_ptr;
    pp->seg_ptr = *IIIIIIIlll;      
    lIIllIllII = *IIIIIIIlll;
    x1 = *IIIIIlllll++;         
    if (IlIllllIlI == lIlIIIlIIl)
        IIlIlIllIl(pp,x1, *IIIIIlllll);
    else                
        lIIllllIII(pp,x1, *IIIIIlllll);
    IIlIllIlIl = pp->y_wrk_buf;
#ifdef lIIIIIIllI
    lIIllIllII++;
#else
    x3 = *lIIllIllII++;
#endif
    *IIlIllIlIl++= *lIIllIllII--;
#ifdef lIIIIIIllI
    lIIllIllII--;
#else
    *lIIllIllII--;
#endif
    *IIlIllIlIl++ = *lIIllIllII--;
#ifdef lIIIIIIllI
    lIIllIllII--;
#else
    x2 = *lIIllIllII--;
#endif
    *IIlIllIlIl = *lIIllIllII--;
    *IIIIIIIlll = lIIllIllII;
    return(IIlIllIlIl);
}


AR_VOID    llllIllIIlI(PTArVarGlobalAll_forCurvGen pp,AR_INT32 x1, AR_INT32 y1)
{
    if (pp->GridOffset >= 0)
        return;
    IIlIlIllIl(pp,x1, y1);
    return;
}

AR_VOID    IIlIlIllIl(PTArVarGlobalAll_forCurvGen pp,AR_INT32 x1, AR_INT32 y1)
{
    AR_INT32   lIIllIIIlI, lIlIIIllll;

    lIlIIIllll = IIlllIllIl & x1;        
    lIIllIIIlI = (x1 - lIlIIIllll) << 1;
    pp->GridOffset = pp->grid_scal;

    
    
    pp->p = lIlIIIllll - pp->grid_scal;
    if (lIIllIIIlI > pp->grid_scal) {       
        lIIllIIIlI = lIlIIIllll + pp->grid_scal;    
#ifdef lIIIIIIllI
        lllIlIllll(pp,lIIllIIIlI, y1);
#else
        lIIllIIIlI = lllIlIllll(pp,lIIllIIIlI, y1);
#endif
    }
    pp->CvGenOut = (CVGEN_FUNC)lIlIlllIlI;
    return;
}

AR_VOID    lIlIIIIlIll(PTArVarGlobalAll_forCurvGen pp,INT16 IlIllllIlI, AR_INT32
 *IIIIIIIlll, AR_INT32 *IIIIIlllll)
{
    AR_INT32   *IIlIllIlIl, x1, x2, x3, y1, y2, y3;

    IIlIllIlIl = pp->y_wrk_buf;
    y1 = *IIIIIlllll--;
    IIIIIIIlll++;               
    y3 = *IIIIIIIlll--;
    y2 = (y1 + y3) >> 1;
    *IIlIllIlIl++ = y3;         
    *IIlIllIlIl++ = y2;         
    *IIlIllIlIl = y1;           
    x1 = *IIIIIlllll;
    x3 = *IIIIIIIlll;
    x2 = (x1 + x3) >> 1;

    IIIIIIIlll = &pp->x_wrk_buf[1];
    *IIIIIIIlll = x3;
    pp->linediff = ((y3 - y1) << 8) / (x3 - x1);
    pp->startlin = 1;

    if (IlIllllIlI == lIlIIIlIIl)
        IIlllllllII(pp,IIIIIIIlll, IIlIllIlIl, x1, x2);
    else        
        lIIIIllIllI(pp,IIIIIIIlll, IIlIllIlIl, x1, x2);
    pp->startlin = 0;
    return;
}

AR_VOID    IlIllIIllll(PTArVarGlobalAll_forCurvGen pp,INT16 IlIllllIlI, AR_INT32
 *IIIIIIIlll)
{
    AR_INT32   *IIlIllIlIl, x3, lIIllIIIlI, lIlIIIllll;
    INT16   lllIlIIIIl;

    if (IlIllllIlI == lIlIIIlIIl) {
        x3 = *IIIIIIIlll++;
        lIIllIIIlI = x3 & IIlllIllIl;
        if (lIIllIIIlI != x3)
            lIIllIIIlI = lIIllIIIlI + pp->grid_scal;
            IIlIllIlIl = &pp->x_wrk_buf[1];
            *IIlIllIlIl = lIIllIIIlI;
            lIIllIIIlI = pp->GridOffset + pp->p;
            if (lIIllIIIlI < *IIlIllIlIl)
                return;
    } else {
        x3 = *IIIIIIIlll++;
        lIlIIIllll = x3 & IIlllIllIl;
        IIlIllIlIl = &pp->x_wrk_buf[1];
        *IIlIllIlIl = lIlIIIllll;
        lIIllIIIlI = pp->GridOffset + pp->p;
        if (lIIllIIIlI > lIlIIIllll)
            return;
    }
    lllIlIIIIl = -1;
    do {
#ifdef lIIIIIIllI
        lllIlIllll(pp,lIIllIIIlI, *IIIIIIIlll); 
#else
        lIIllIIIlI = lllIlIllll(pp,lIIllIIIlI, *IIIIIIIlll); 
#endif
        lIlIIIllll = pp->grid - *IIlIllIlIl;
        if (lIlIIIllll == 0)
            goto llIIllIllII;          
        lIIllIIIlI = pp->grid - pp->GridOffset; 
    } while (lllIlIIIIl++ < 0);

    
    if (lIlIIIllll < 0)
        lIlIIIllll = -lIlIIIllll;
    lIlIIIllll = lIlIIIllll >> 4;
    if (pp->IsQ4 >= 0)
        lIlIIIllll = lIlIIIllll << 1;
    lllIIlIIllI(pp,lIlIIIllll, *IIIIIIIlll);
llIIllIllII:
    
    
    pp->grid = *IIlIllIlIl;
    lIIllIIIlI = *IIlIllIlIl - pp->GridOffset- pp->GridOffset;
    pp->p = lIIllIIIlI;
    return;
}







AR_VOID    IllllIIlIll(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   *IIIIIlllll, *IIlIlIlllII, x, y, *IIIIIlllII;

    IIIIIlllII = pp->pathbuff;
    IIIIIlllII += 0xe2;
    if (pp->BoundAddress != IIIIIlllII)
        IIIIIlllll = &llIlIIlIIl[pp->l_p_link];
    else
        IIIIIlllll = pp->BoundaryY;
    
    IIlIlIlllII = IIIIIlllll;
    x = (*IIIIIlllll + IIIlllIllIl) & IIlllIllIl;
    pp->grid = x;
    
    IIIIIlllll++;               
    y = *IIIIIlllll++;
    pp->CurrentY = y;
    pp->ExtendY = y;
    for ( ; ; ) {
        x = *IIIIIlllll++;
        y = *IIIIIlllll++;
        if (x != (signed)codeMARK) {
            if (y < pp->ExtendY) {
                if (y < pp->CurrentY)
                    pp->CurrentY = y;
            } else
                pp->ExtendY = y;
        } else {
            if (y == 0)
                continue;
            else if (y == (signed)codeMARK) {
                IIIIIlllll--;
                *IIIIIlllll = codeMARK1;
                IIIIIlllll = pp->BoundaryY;
                continue;
            } else if ((IIlIlIlllII == &llIlIIlIIl[y]) || (y == (signed)
codeMARK1))
                break;
            IIIIIlllll = &llIlIIlIIl[y];
        }
    }
    return;
}

AR_VOID    IllllIlllIl(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   *IIIIIIIlll, *IIlIllIlIl, *IIIIIlllll, *IIIIIlIIll, lIIllIIIlI, y
;
    AR_INT32   lllIlIIIIl, lIlIlIIIlll, lIlIIIllll;

    IIIIIlIIll=0;
    lIlIIIllll = (INT16)(pp->str_ptr - pp->x_grid);
    pp->state = (INT16)lIlIIIllll;
    y = codeMARK;
    IIlIllIlIl = lIlIIllIllI;
    lllIlIIIIl = lIlIIIllll;
    do {
        *IIlIllIlIl++ = y;
    } while (--lllIlIIIIl > 0);

    lIlIlIIIlll = lIlIIIllll;
    IIIIIlllll = IlIllllIll;
    do {
        lIIllIIIlI = 0x7fffffff;
        IIlIllIlIl = pp->x_grid;
        IIIIIIIlll = lIlIIllIllI;
        lllIlIIIIl = lIlIIIllll;
        do {
            y = *IIlIllIlIl++;
            if (*IIIIIIIlll++ >= 0)
                continue;
            if (lIIllIIIlI <= y)
                continue;
            lIIllIIIlI = y;
            IIIIIlIIll = IIIIIIIlll;
        } while (--lllIlIIIIl > 0);
        IIIIIIIlll = IIIIIlIIll;
        IIIIIIIlll--;
        *IIIIIIIlll = (INT16)(IIIIIlIIll - (lIlIIllIllI + 1)) << 1;
        *IIIIIlllll++ = *IIIIIIIlll;
    } while (--lIlIlIIIlll > 0);
    return;
}

AR_VOID    lIIlllllIll(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   *IIIIIlllll, *IIlIllIlIl, lIIllIIIlI, y;
    INT16   IlIllIlIIl;

    IlIllIlIIl = pp->state;
    IIIIIlllll = pp->x_grid;
    IIlIllIlIl = IIIlIIIllI;
    y = 0;
    *IIlIllIlIl = y;
    y = *IIIIIlllll++;

    IlIllIlIIl++;
    do {
        lIIllIIIlI = *IIIIIlllll;
        lIIllIIIlI = lIIllIIIlI - y;
#ifdef lIIIIIIllI
#else
        y = pp->grid_scal;
#endif
        if (lIIllIIIlI < 0)
            lIIllIIIlI = -lIIllIIIlI;
        lIIllIIIlI = lIIllIIIlI + 1;
        y = *IIlIllIlIl++;
        *IIlIllIlIl = (lIIllIIIlI << 1) + y;
        y = *IIIIIlllll++;
    } while (IlIllIlIIl-- > 0);
    return;
}
INT16   IIIlIlIllll(PTArVarGlobalAll_forCurvGen pp,INT16 *lllllIIIIll)
{
    AR_INT32   x1, x2, x3, y2, IIIIIIIlll, minX,IlllllllIl;
    INT16   type;

    IIIIIIIlll = pp->l_p_link;
    x1 = llIlIIlIIl[IIIIIIIlll];
#ifdef lIIIIIIllI
#else
    x2 = 0;
#endif
    IlllllllIl = IIIIIIIlll;
    minX = x1;
    type = IllIIIIIIl;
    for ( ; ; ) {
        x2 = llIlIIlIIl[IIIIIIIlll + 2];
        if (x2 == (signed)codeMARK) {
            y2 = llIlIIlIIl[IIIIIIIlll + 3];
            if (y2 == 0)
                goto next;
            else if (y2 == pp->l_p_link)
                break;
            else {
                IIIIIIIlll = y2;
                x1 = llIlIIlIIl[IIIIIIIlll];
                if (x1 < minX) {
                    IlllllllIl = IIIIIIIlll;
                    minX = x1;
                    type = IllIIIIIIl;
                }
                continue;
            }
        }
        if (x2 < minX) {
            IlllllllIl = IIIIIIIlll;
            minX = x2;
            type = lIllllIIIII;
        }
next:
        x3 = llIlIIlIIl[IIIIIIIlll + 4];
        if (x3 < minX) {
            IlllllllIl = IIIIIIIlll + 4;
            minX = x3;
            type = IllIIIIIIl;
        }
        IIIIIIIlll += 4;
    }
    if (llIlIIlIIl[IlllllllIl+2] == (signed)codeMARK)
        if (llIlIIlIIl[IlllllllIl + 3] != 0)
            IlllllllIl = llIlIIlIIl[IlllllllIl + 3];

    *lllllIIIIll =(INT16) IlllllllIl;

    return(type);
}


BI_INT32   Atopdown_newgen_init_multitasking(PTArVarGlobalAll_forCurvGen pp)
{
    BYTE *buffer;

    buffer = (BYTE*)pp->curve_gen_buffer;
    pp->spl       = (AR_INT32 *)&buffer[lIlIlIllIIl];
    pp->x_wrk_buf = (AR_INT32 *)&buffer[llIIllIlIlI];
    pp->y_wrk_buf = (AR_INT32 *)&buffer[lIIllllIIlI];
    pp->x_grid    = (AR_INT32 *)&buffer[lllIIllllIl];
    pp->frame.H = (AR_INT32*)&buffer[IIIllIIlIll];
    pp->STout_r2 = (RASTERLINEout*)&buffer[8*1024];

        pp->patternL[0]=0xff;
        pp->patternL[1]=0x7f;
        pp->patternL[2]=0x3f;
        pp->patternL[3]=0x1f;
        pp->patternL[4]=0x0f;
        pp->patternL[5]=0x07;
        pp->patternL[6]=0x03;
        pp->patternL[7]=0x01;
        pp->patternR[0]=0x80;
        pp->patternR[1]=0xc0;
        pp->patternR[2]=0xe0;
        pp->patternR[3]=0xf0;
        pp->patternR[4]=0xf8;
        pp->patternR[5]=0xfc;
        pp->patternR[6]=0xfe;
        pp->patternR[7]=0xff;
    return(IIIllIIlIll);

}



AR_VOID    lIIlIIIlllI(PTArVarGlobalAll_forCurvGen pp)
{
    AR_INT32   llllIIllII, llIIlllIlI;

    llllIIllII = pp->l_path_ptr;
    llIIlllIlI = pp->r_path_ptr;
    if (pp->GLPathOrientation != 0) {
        llllIIllII = pp->r_path_ptr;
        llIIlllIlI = pp->l_path_ptr;
    }
    if (llllIIllII == 4) {
        pp->pathbuff[llIIlllIlI] = codeMARK;
        pp->pathbuff[llIIlllIlI + 1] = lIllIlIlIl;
        pp->pathbuff[lIllllIlIIl] = lIllIlIlIl;
        pp->pathbuff[L_P_LINK] = llIIlllIlI + 2;
        return;
    } else if (llIIlllIlI == (lIllIlIlIl - 2)) {
        pp->pathbuff[llllIIllII] = codeMARK;
        pp->pathbuff[llllIIllII + 1] = IIllIIlIIl;
        pp->pathbuff[L_P_LINK] = IIllIIlIIl;
        pp->pathbuff[lIllllIlIIl] = llllIIllII - 2;
        return;
    } else {
        if (((llllIIllII - IIllIIlIIl) & 3) == 0) {
            pp->pathbuff[llllIIllII] = pp->pathbuff[llIIlllIlI + 2];
            pp->pathbuff[llllIIllII + 1] = pp->pathbuff[llIIlllIlI + 3];
            llllIIllII += 2;
            pp->l_path_ptr = llllIIllII;
        }
        if (((lIllIlIlIl - llIIlllIlI) & 3) == 0) {
            pp->pathbuff[llIIlllIlI] = pp->pathbuff[llllIIllII - 2];
            pp->pathbuff[llIIlllIlI + 1] = pp->pathbuff[llllIIllII - 1];
            llIIlllIlI -= 2;
            pp->r_path_ptr = llIIlllIlI;
        }
        pp->pathbuff[llllIIllII] = codeMARK;
        pp->pathbuff[llIIlllIlI] = codeMARK;
        llllIIllII -= 2;
        pp->pathbuff[llIIlllIlI + 1] = llllIIllII;
        llIIlllIlI += 2;
        llllIIllII += 3;
        pp->pathbuff[llllIIllII] = llIIlllIlI;
        pp->pathbuff[lIllllIlIIl] = lIllIlIlIl;
        pp->pathbuff[L_P_LINK] = IIllIIlIIl;
    }
    return;
}


BI_INT32   Atopdown_newgen_multitasking(PTArVarGlobalAll_forCurvGen pp,BI_UBYTE 
*bmapbuf,BI_INT32 widthB,BI_INT32 *pathbuff2,BI_INT32 pathbuff9ptr)
{

    pp->STout_cnt2=0;
    pp->pathbuff=pathbuff2;
    pp->l_path_ptr=pathbuff9ptr;
    pp->r_path_ptr=234;
    lIIlIIIlllI(pp);

    {
        {
            IllIIlIllll(pp);

            if (pp->numXPT > 0) {
                if (pp->numXPT == 2)
                    lIlIlIIIIll(pp);
                else
                    IlllIIllIll(pp);
            }

        }
    }
    IlIllllllll(pp,(BI_BYTE *)bmapbuf,widthB);
    return(0);
}




