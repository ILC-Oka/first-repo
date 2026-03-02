





#include "platform.h"
#include "bi_lib.h"
#include "bi_io.h"
#include "bi_conv.h"
#include "newgentasking.h"
#if BI_EMBEDED_BMP_SUPPORT
#include "userdef.h" 
#endif


BI_INT32   IlIIlllIlII(PTArVarGlobalAll pp,BI_INT32 IlIlIIIIIl, BI_VOID** addr);
BI_VOID    lllllIlIIII(PTArVarGlobalAll pp,BI_VOID* lIlIIlllIl,BI_INT32 size);
BI_INT32   IIIIIIlllII(PTArVarGlobalAll pp,BI_UINT16 lllIIlllllI);
BI_INT32   IIIllllIIII(PTArVarGlobalAll pp,BI_INT32 height,BI_INT32 width);
BI_INT32   IIIlllIIll(PTArVarGlobalAll pp,BI_UINT16 code, BI_BYTE* IIlllIIIlll);
BI_INT32   ArInitFont(PTArFontInfo ArFontInfo);
BI_INT32   ArSetFont(PTArFontInfo ArFontInfo);
BI_INT32   ArGetFont(PTArFontInfo ArFontInfo,PTArCharInfo ArCharInfo,BI_INT32 
GetMode);
BI_INT32   ArGetWrk(BI_INT32 height,BI_INT32 width,BI_INT32 grayscale,BI_INT32 
font_num);
BI_INT32   ArGetFontMetrics(PTArFontInfo ArFontInfo,BI_UINT16 FontID,
PTArFontMetrics* FontMetrics);
BI_INT32   ArGetCharWidth(PTArFontInfo ArFontInfo,BI_UINT16 Code);
BI_INT32   ArGetGlyphIndex(PTArFontInfo ArFontInfo,BI_UINT16 Code);
BI_INT32   ArCheckGlyph(PTArFontInfo ArFontInfo,BI_UINT16 code);
BI_INT32   ArGetMinBmpBufferSize(PTArFontInfo ArFontInfo,BI_UINT16* BuffWidth,
BI_UINT16* BuffHeight);
BI_INT32   ArGetBaselinePos(PTArFontInfo ArFontInfo);
BI_VOID    ArGetEngineVer(BI_BYTE* Major,BI_BYTE* Minor,BI_BYTE* Release,BI_BYTE
* Build);
BI_VOID    ArGetSupportFontVer(BI_BYTE* Major,BI_BYTE* Minor,BI_BYTE* Release,
BI_BYTE* Build);
BI_VOID    ArGetFontVer(PTArFontInfo ArFontInfo,BI_BYTE* Major,BI_BYTE* Minor,
BI_BYTE* Release,BI_BYTE* Build);
BI_INT32   lllIIlIlIII(PTArFontInfo ArFontInfo,BI_UINT16 Code);
BI_INT32   ArSetDefaultChar(PTArFontInfo ArFontInfo,BI_UINT16 code);



#if BI_BITMAP_FONT_CACHE
    #define llllllIIIl	8
    #define llIllIIlIl  (llllllIIIl-1)
#endif

#if BI_BITMAP_FONT_CACHE

BI_INT32 IllIlIIIlII(TArVarGlobalAll *pp)
{
  BI_INT32 lllllIllll,IIlIIIlIIl;
  
  for (lllllIllll=0;lllllIllll<pp->MAX_HASH_GROUP;lllllIllll++)
  {
    pp->ArvHTable_lru_ptr[lllllIllll]=0;
    for (IIlIIIlIIl=0;IIlIIIlIIl<llllllIIIl;IIlIIIlIIl++)
    {
      pp->ArvHTable_check[(lllllIllll<<3)+IIlIIIlIIl]=0;
      pp->ArvHTable_ptr[(lllllIllll<<3)+IIlIIIlIIl]  =-1;
    }
  }
  
  for (lllllIllll=0;lllllIllll<pp->MAX_CACHE_NODE-1;lllllIllll++)
    pp->ArvCacheNode[lllllIllll]=lllllIllll+1;
  pp->ArvCacheNode[lllllIllll]=-1;
  *pp->ArvFreeHead=0;
  *pp->ArvCacheNodeCnt=pp->MAX_CACHE_NODE;
  return 0;
}

BI_INT32 ArSetFontCache(PTArFontInfo ArFontInfo,ArsCacheBuff *vCacheBuff,
ArsCacheStatus *vCacheStatus)
{
  TArVarGlobalAll *pp;
  pp = &(ArFontInfo->Internal);
  pp->MAX_HASH_GROUP    =0x1<<vCacheBuff->entrycount;
#ifdef lIlllIllIll
  pp->MAX_CACHE_NODE    =vCacheBuff->cachenodecount/2;
#else
  pp->MAX_CACHE_NODE    =vCacheBuff->cachenodecount;
#endif
  pp->CACHE_NODESHIFT   =vCacheBuff->cachenodesize;
  pp->MAX_CACHE_NODESIZE=0x1<<pp->CACHE_NODESHIFT;

  pp->ArvHTable_check   =(BI_UINT32 *)(vCacheBuff->cachebuff);
  pp->ArvHTable_ptr     =(BI_INT16  *)(vCacheBuff->cachebuff+pp->MAX_HASH_GROUP*
32);
  pp->ArvHTable_lru_ptr =(BI_BYTE   *)(vCacheBuff->cachebuff+pp->MAX_HASH_GROUP*
48);

  pp->ArvCacheNode      =(BI_INT16  *)(vCacheBuff->cachebuff+pp->MAX_HASH_GROUP*
49);
  pp->ArvCacheNodeCnt   =(BI_UINT32 *)(vCacheBuff->cachebuff+pp->MAX_HASH_GROUP*
49+(pp->MAX_CACHE_NODE<<1));
  pp->ArvFreeHead       =(BI_INT16  *)(vCacheBuff->cachebuff+pp->MAX_HASH_GROUP*
49+(pp->MAX_CACHE_NODE<<1)+4);

  pp->ArvCacheBuff      =(BI_BYTE   *)(vCacheBuff->cachebuff+pp->MAX_HASH_GROUP*
49+(pp->MAX_CACHE_NODE<<1)+6);
  
  pp->ArvCacheStatus3.enable=vCacheStatus->enable;
  pp->ArvCacheStatus3.startcode=vCacheStatus->startcode;
  pp->ArvCacheStatus3.finalcode=vCacheStatus->finalcode;
  pp->ArvCacheStatus3.max_cachesize=vCacheStatus->max_cachesize;

  if (pp->ArvCacheStatus3.enable==1)
    IllIlIIIlII(pp);
  return 0;
}

BI_INT32 lllIIIlIllI(TArVarGlobalAll *pp,BI_INT16 code,BI_BYTE *bmapbuf, 
BI_INT16 widthB,BI_UINT16 fWidth,BI_UINT16 fHeight,BI_UINT16 lIIIIllllI)
{
  BI_INT32 lllllIllll,IIlIIIlIIl,IIllllIlIl;
  BI_INT16 lllIIllllI;
  BI_UINT32 IlIlIlllll;
  BI_BYTE * IIIlIlIlIlI;
#ifdef BI_PROCESS_GRAYSCALE_WITH_16_LEVEL
  BI_BYTE * IIllIIIIII;
#endif
  


  
  lllllIllll=(((((((lIIIIllllI<<3)+pp->GLIDidx)<<6)+fHeight)<<6)+fWidth)<<14)+
code;
  
  IIllllIlIl=lllllIllll&(pp->MAX_HASH_GROUP-1); 
  for (IIlIIIlIIl=0;IIlIIIlIIl<llllllIIIl;IIlIIIlIIl++)
  {
    if (pp->ArvHTable_check[(IIllllIlIl<<3)+IIlIIIlIIl]==(BI_UINT32)lllllIllll)
      break;
  }
  if (IIlIIIlIIl==llllllIIIl)
    return 0;  
  
  pp->ArvHTable_lru_ptr[IIllllIlIl]=(IIlIIIlIIl+1)&llIllIIlIl;

  lllIIllllI=pp->ArvHTable_ptr[(IIllllIlIl<<3)+IIlIIIlIIl];
  
  if (lIIIIllllI==0)
    IlIlIlllll=fHeight*((widthB+7)>>3);
  else if (lIIIIllllI==2)
#ifdef BI_PROCESS_GRAYSCALE_WITH_16_LEVEL
  IlIlIlllll=((fHeight*widthB+1)>>1);
#else
  IlIlIlllll=fHeight*widthB;
#endif
  else
    return 0;
  while (lllIIllllI!=-1)
  {
    if (IlIlIlllll>=(BI_UINT32)pp->MAX_CACHE_NODESIZE)
    {
#ifdef BI_PROCESS_GRAYSCALE_WITH_16_LEVEL
     if (lIIIIllllI==0)
     {
      memcpy(bmapbuf,pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT),pp->
MAX_CACHE_NODESIZE);
      bmapbuf+=pp->MAX_CACHE_NODESIZE;
     }
     else
     {
      IIllIIIIII=pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT);
      for (lllllIllll=0;lllllIllll<pp->MAX_CACHE_NODESIZE;lllllIllll++)
      {
        bmapbuf[lllllIllll<<1]=IIllIIIIII[lllllIllll]&0xf0;
        bmapbuf[(lllllIllll<<1)+1]=(IIllIIIIII[lllllIllll]<<4)&0xf0;
      }
      bmapbuf+=(pp->MAX_CACHE_NODESIZE<<1);
     }
#else
      memcpy(bmapbuf,pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT),pp->
MAX_CACHE_NODESIZE);
      bmapbuf+=pp->MAX_CACHE_NODESIZE;
#endif
      IlIlIlllll-=pp->MAX_CACHE_NODESIZE;
    }
    else
    {
#ifdef BI_PROCESS_GRAYSCALE_WITH_16_LEVEL
     if (lIIIIllllI==0)
     {
      memcpy(bmapbuf,pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT),
IlIlIlllll);
      bmapbuf+=IlIlIlllll;
     }
     else
     {
      IIllIIIIII=pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT);
      if (fWidth&1)
      {
        for (lllllIllll=0;lllllIllll<(BI_INT32)IlIlIlllll-1;lllllIllll++)
        {
          bmapbuf[lllllIllll<<1]=IIllIIIIII[lllllIllll]&0xf0;
          bmapbuf[(lllllIllll<<1)+1]=(IIllIIIIII[lllllIllll]<<4)&0xf0;
        }
        bmapbuf[lllllIllll<<1]=IIllIIIIII[lllllIllll]&0xf0;
        bmapbuf+=(IlIlIlllll<<1)-1;
      }
      else
      {
        for (lllllIllll=0;lllllIllll<(BI_INT32)IlIlIlllll;lllllIllll++)
        {
          bmapbuf[lllllIllll<<1]=IIllIIIIII[lllllIllll]&0xf0;
          bmapbuf[(lllllIllll<<1)+1]=(IIllIIIIII[lllllIllll]<<4)&0xf0;
        }
        bmapbuf+=(IlIlIlllll<<1);
      }
     }
#else
      memcpy(bmapbuf,pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT),
IlIlIlllll);
      bmapbuf+=IlIlIlllll;
#endif
      IlIlIlllll=0;
    }
    lllIIllllI=pp->ArvCacheNode[lllIIllllI];
  }
  return 1;
}


BI_INT32 lIIllIllIIl(TArVarGlobalAll *pp,BI_INT32 lIlIIIlllll,BI_INT32 
llllIlIIIlI)
{
  BI_INT16 lllIIllllI,lIIIllIllII;
  
  lllIIllllI=pp->ArvHTable_ptr[(lIlIIIlllll<<3)+llllIlIIIlI];
  while (lllIIllllI!=-1)
  {
    lIIIllIllII=pp->ArvCacheNode[lllIIllllI];
    pp->ArvCacheNode[lllIIllllI]=*pp->ArvFreeHead;
    *pp->ArvFreeHead=lllIIllllI;
    lllIIllllI=lIIIllIllII;
    (*pp->ArvCacheNodeCnt)++;
  }
  pp->ArvHTable_ptr[(lIlIIIlllll<<3)+llllIlIIIlI]=-1;
  pp->ArvHTable_check[(lIlIIIlllll<<3)+llllIlIIIlI]=0;
  return 0;
}

BI_INT32 lIlIIIIlIII(TArVarGlobalAll *pp,BI_UINT32 lllllIllll,BI_UINT32 
IIlIIIlIIl,BI_BYTE *bmapbuf,BI_UINT32 IlIlIlllll,BI_UINT32 IIIIIIIlIll,BI_UINT16
 lIIIIllllI)
{
  BI_UINT32 lllIIllllI;
#ifdef BI_PROCESS_GRAYSCALE_WITH_16_LEVEL
  BI_BYTE * IIllIIIIII;
#endif
  pp->ArvHTable_check[((lllllIllll&(pp->MAX_HASH_GROUP-1))<<3)+IIlIIIlIIl]=
lllllIllll;
  pp->ArvHTable_ptr[((lllllIllll&(pp->MAX_HASH_GROUP-1))<<3)+IIlIIIlIIl]=*pp->
ArvFreeHead;
  while (IlIlIlllll>0)
  {
    lllIIllllI=*pp->ArvFreeHead;
    *pp->ArvFreeHead=pp->ArvCacheNode[*pp->ArvFreeHead];
    (*pp->ArvCacheNodeCnt)--;
    if (IlIlIlllll>=(BI_UINT32)pp->MAX_CACHE_NODESIZE)
    {
#ifdef BI_PROCESS_GRAYSCALE_WITH_16_LEVEL
     if (lIIIIllllI==0)
     {
      memcpy(pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT),bmapbuf,pp->
MAX_CACHE_NODESIZE);
      bmapbuf+=pp->MAX_CACHE_NODESIZE;
     }
     else
     {
      IIllIIIIII=pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT);
      for (lllllIllll=0;lllllIllll<(BI_UINT32)pp->MAX_CACHE_NODESIZE;lllllIllll
++)
        IIllIIIIII[lllllIllll]=(bmapbuf[lllllIllll<<1]&0xf0)|((bmapbuf[(
lllllIllll<<1)+1]>>4)&0xf);
      bmapbuf+=(pp->MAX_CACHE_NODESIZE<<1);
     }
#else
      memcpy(pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT),bmapbuf,pp->
MAX_CACHE_NODESIZE);
      bmapbuf+=pp->MAX_CACHE_NODESIZE;
#endif
      IlIlIlllll-=pp->MAX_CACHE_NODESIZE;
    }
    else
    {
#ifdef BI_PROCESS_GRAYSCALE_WITH_16_LEVEL
     if (lIIIIllllI==0)
     {
      memcpy(pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT),bmapbuf,
IlIlIlllll);
      bmapbuf+=IlIlIlllll;
     }
     else
     {
      IIllIIIIII=pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT);
      if (IIIIIIIlIll)
      {
        for (lllllIllll=0;lllllIllll<IlIlIlllll-1;lllllIllll++)
          IIllIIIIII[lllllIllll]=(bmapbuf[lllllIllll<<1]&0xf0)|((bmapbuf[(
lllllIllll<<1)+1]>>4)&0xf);
        IIllIIIIII[lllllIllll]=(bmapbuf[lllllIllll<<1]&0xf0);
        bmapbuf+=(IlIlIlllll<<1)-1;
      }
      else
      {
        for (lllllIllll=0;lllllIllll<IlIlIlllll;lllllIllll++)
          IIllIIIIII[lllllIllll]=(bmapbuf[lllllIllll<<1]&0xf0)|((bmapbuf[(
lllllIllll<<1)+1]>>4)&0xf);
        bmapbuf+=(IlIlIlllll<<1);
      }
     }
#else
      memcpy(pp->ArvCacheBuff+(lllIIllllI<<pp->CACHE_NODESHIFT),bmapbuf,
IlIlIlllll);
      bmapbuf+=IlIlIlllll;
#endif
      IlIlIlllll=0;
    }
    pp->ArvCacheNode[lllIIllllI]=*pp->ArvFreeHead;
  }
  pp->ArvCacheNode[lllIIllllI]=-1;
  return 0;
}


BI_INT32 IIlIllllIII(TArVarGlobalAll *pp,BI_INT16 code,BI_BYTE *bmapbuf, 
BI_INT16 widthB,BI_UINT16 fWidth,BI_UINT16 fHeight,BI_UINT16 lIIIIllllI)
{
  BI_INT32 lllllIllll,IIllllIlIl,IIlIIIlIIl,lIIlllIIIl,lIIIIlllII;
  BI_UINT32 IlIlIlllll;

  if ((pp->ArvCacheStatus3.enable!=1)||(pp->ArvCacheStatus3.startcode>code)
    ||(pp->ArvCacheStatus3.finalcode<code)||(fWidth>pp->ArvCacheStatus3.
max_cachesize)||(fHeight>pp->ArvCacheStatus3.max_cachesize))
    return 0;
  lllllIllll=(((((((lIIIIllllI<<3)+pp->GLIDidx)<<6)+fHeight)<<6)+fWidth)<<14)+
code;

  lIIlllIIIl=lllllIllll;
  IIllllIlIl=lllllIllll&(pp->MAX_HASH_GROUP-1);
  IIlIIIlIIl=pp->ArvHTable_lru_ptr[IIllllIlIl];
  lIIIIlllII=IIlIIIlIIl;
  
  pp->ArvHTable_lru_ptr[IIllllIlIl]=(IIlIIIlIIl+1)&llIllIIlIl;
  
  
  lIIllIllIIl(pp,IIllllIlIl,IIlIIIlIIl);
  
  if (lIIIIllllI==0)
    IlIlIlllll=fHeight*((widthB+7)>>3);
  else if (lIIIIllllI==2)
#ifdef BI_PROCESS_GRAYSCALE_WITH_16_LEVEL
  IlIlIlllll=((fHeight*widthB+1)>>1);
#else
  IlIlIlllll=fHeight*widthB;
#endif
  else
    return 0;
  while (((*pp->ArvCacheNodeCnt)<<pp->CACHE_NODESHIFT)<IlIlIlllll)
  {
    lllllIllll++;
    IIllllIlIl=lllllIllll&(pp->MAX_HASH_GROUP-1);
    IIlIIIlIIl=pp->ArvHTable_lru_ptr[IIllllIlIl];
    pp->ArvHTable_lru_ptr[IIllllIlIl]=(IIlIIIlIIl+1)&llIllIIlIl;
    lIIllIllIIl(pp,IIllllIlIl,IIlIIIlIIl);
  }
  
  
  lIlIIIIlIII(pp,lIIlllIIIl,lIIIIlllII,bmapbuf,IlIlIlllll,fWidth&1,lIIIIllllI);

  return 0;
}
#endif




BI_INT32   IlIIlllIlII(PTArVarGlobalAll pp,BI_INT32 llIlIIIllI, BI_VOID **
lllIlIlIIIl)
{
    BI_UINT32  IIllIIIIll,IIllIllIll;
    BI_INT32 addr=0;
    BI_INT32 IIIlIIllIll;
    BI_INT16 IIIIlIlllI,IlIIlllllI;
    BI_INT16 IllIIIIlIl;
    BI_INT32  lIllIIIlIl;
    BI_INT32  lIllllIIll;
#if BI_EMBEDED_BMP_SUPPORT
    BI_BYTE* IlllIllIIII;
#endif

    if(llIlIIIllI>0)
    { 
        IIIlIIllIll = llIlIIIllI;
    }else{
      
        IIIlIIllIll = 9999;
    }

    IlIIlllllI = 0;
    lIllIIIlIl=0;

#if BI_EMBEDED_BMP_SUPPORT
    IlllIllIIII = &pp->WorkBuffer[lIllIIIlIl];
    lIllIIIlIl+=2048; 
#endif

#if BI_FILE_ACCESS_SUPPORT
    pp->FileAccessInst.buffer = &pp->WorkBuffer[lIllIIIlIl];
    lIllIIIlIl+=1024;
#endif
    for (IIIIlIlllI = 0; IIIIlIlllI < IIIlIIllIll; IIIIlIlllI++)
    {
        if(llIlIIIllI>0)
            addr = ((BI_INT32*)lllIlIlIIIl)[IIIIlIlllI];
        IIllIIIIll=0;    
        pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,addr, 4, &
IIllIIIIll);
        IIllIIIIll = ConvertDWORD((BI_UBYTE*)&IIllIIIIll);
        if((IIllIIIIll & 0x0000ffff) == 0x000055AA)
        {
            
            pp->ID[IlIIlllllI] = (Font_ID*)&pp->WorkBuffer[lIllIIIlIl];
            lIllIIIlIl += sizeof(Font_ID);
            if(lIllIIIlIl>=pp->WorkBufferLength) return -1;
            pp->BI_Internals[IlIIlllllI] = (BI_InternalFormat*)&pp->WorkBuffer[
lIllIIIlIl];
            lIllIIIlIl += sizeof(BI_InternalFormat);
            if(lIllIIIlIl>=pp->WorkBufferLength) return -1;

            
            pp->ID[IIIIlIlllI]->u.s.ID = 0xffff;
            pp->ID[IIIIlIlllI]->u.s.charset = 0xffff;
            pp->ID[IIIIlIlllI]->u.s.typeface = 0xffff;

            pp->ID[IlIIlllllI]->ptr = addr;
            pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,addr+
HEAD_CUSTOM_ID,2,&IllIIIIlIl);
            pp->ID[IlIIlllllI]->u.s.ID = ConvertWORD((BI_UBYTE*)&IllIIIIlIl);
            pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,addr+
HEAD_CHARSET,2,&IllIIIIlIl);
            pp->ID[IlIIlllllI]->u.s.charset = ConvertWORD((BI_UBYTE*)&IllIIIIlIl
);
            pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,addr+
HEAD_TYPEFACE,2,&IllIIIIlIl);
            pp->ID[IlIIlllllI]->u.s.typeface = ConvertWORD((BI_UBYTE*)&
IllIIIIlIl);
#if BI_EMBEDED_BMP_SUPPORT
            pp->BI_Internals[IlIIlllllI]->RbmInstance.RbmpInfo = IlllIllIIII;
#endif
            pp->BI_Internals[IlIIlllllI]->GetDataFuncs = pp->GetDataFuncs;
            lIllllIIll = Ar_BI_Init(pp->BI_Internals[IlIIlllllI],addr);
            if(lIllllIIll<0) return lIllllIIll;
            pp->BI_Internals[IlIIlllllI]->FontMetrics.FontID =pp->ID[IlIIlllllI]
->u.s.ID;

            IlIIlllllI++;
            
                
            if(llIlIIIllI==0)
            {
                pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,
addr+HEAD_TOTALSIZE,4,&IIllIllIll);
                IIllIllIll =ConvertDWORD((BI_UBYTE*)&IIllIllIll);
                addr+=IIllIllIll;
            }
        }else
            if(llIlIIIllI==0)
                break;
    }
    if(IlIIlllllI>0)
    {
        
        pp->Strokes = (BI_StrokeFormat*)&pp->WorkBuffer[lIllIIIlIl];
        lIllIIIlIl+=sizeof(BI_StrokeFormat)*BI_MAX_STROKE_NUM_OF_ONE_CHAR;
        for(IIIIlIlllI=0;IIIIlIlllI<BI_MAX_STROKE_NUM_OF_ONE_CHAR;IIIIlIlllI++) 
            pp->Strokes->StatusIndex = 0xff;
        if(lIllIIIlIl>=pp->WorkBufferLength) return -1;
        pp->Status = (BI_StatusFormat*)&pp->WorkBuffer[lIllIIIlIl];
        lIllIIIlIl+=sizeof(BI_StatusFormat)*BI_MAX_STATUS;
        if(lIllIIIlIl>=pp->WorkBufferLength) return -1;
        
        for(IIIIlIlllI=0;IIIIlIlllI<MAX_CONTROL_POINT;IIIIlIlllI++)
            pp->Status[BI_MAX_STATUS-1].ControlPointAdjX[IIIIlIlllI]=pp->Status[
BI_MAX_STATUS-1].ControlPointAdjY[IIIIlIlllI]=0;
        for(IIIIlIlllI=0;IIIIlIlllI<(BI_INT16)sizeof(BI_StatusFormat)*
BI_MAX_STATUS;IIIIlIlllI++)
            ((char *)pp->Status)[IIIIlIlllI]=0;
#if !BI_STROKE_NO_COMPRESS
        pp->GlyphDataBuffer = &pp->WorkBuffer[lIllIIIlIl];
        lIllIIIlIl+=BI_GLYPH_BUFFER_SIZE;
        if(lIllIIIlIl>=pp->WorkBufferLength) return -1;
#endif
    }
    pp->WorkBufPtr = lIllIIIlIl;
    for(IIIIlIlllI=0;IIIIlIlllI<IlIIlllllI;IIIIlIlllI++)  
    {
        pp->BI_Internals[IIIIlIlllI]->RasterWorkBuf = &pp->WorkBuffer[lIllIIIlIl
];
        pp->BI_Internals[IIIIlIlllI]->RasterWorkBufferLength = pp->
WorkBufferLength-lIllIIIlIl;
    }
    pp->BI_Internal = pp->BI_Internals[0];
    pp->AvailabileFonts = IlIIlllllI;
    
    return IlIIlllllI;
}



BI_VOID   lllllIlIIII(PTArVarGlobalAll pp,BI_VOID* lIlIIlllIl,BI_INT32 size)
{
    pp->WorkBufferLength = size;
    pp->WorkBuffer = (BI_BYTE*)lIlIIlllIl;
    pp->WorkBufPtr = 0;
}



BI_INT32   IIIIIIlllII(PTArVarGlobalAll pp,BI_UINT16 lllIIlllllI)
{
    BI_INT16 IIIIlIlllI;
    BI_INT16 lIllllIIll = -4;
    for(IIIIlIlllI=0;IIIIlIlllI<pp->AvailabileFonts;IIIIlIlllI++)
    {
        if((pp->ID[IIIIlIlllI]->u.s.ID) == 0xffff) return lIllllIIll;  
        if((pp->ID[IIIIlIlllI]->u.s.ID) == lllIIlllllI)
        {
#if BI_BITMAP_FONT_CACHE
            pp->GLIDidx=lllIIlllllI;
#endif
            lIllllIIll=0;
            pp->BI_Internal = pp->BI_Internals[IIIIlIlllI];
            break;
        }
    }
    if(lIllllIIll==-4) return lIllllIIll; 
    
    return lIllllIIll;
}




BI_INT32   IIIllllIIII(PTArVarGlobalAll pp,BI_INT32 height, BI_INT32 width)
{
    return Ar_BI_SetSize(pp,(BI_INT16)height,(BI_INT16)width);
}




BI_INT32   IIIlllIIll(PTArVarGlobalAll pp,BI_UINT16 code, BI_BYTE* IIlllIIIlll)
{
    pp->bitmap = IIlllIIIlll;
    return Ar_BI_GetFont(pp,code);
}


BI_INT32 ArInitFont(PTArFontInfo ArFontInfo)
{
    BI_INT32 error,IIIIlIlllI;
    BI_BYTE* WorkBuff=ArFontInfo->WorkBuff;
    BI_INT32 lIllllIIIl=ArFontInfo->WorkBuffSize;

    
    ArFontInfo->FontIDList = (BI_UINT16 *)WorkBuff;
    WorkBuff+=(sizeof(BI_UINT16)*BI_MAX_FONT);
    lIllllIIIl-=(sizeof(BI_UINT16)*BI_MAX_FONT);

    
    WorkBuff+=(4-((sizeof(BI_UINT16)*BI_MAX_FONT)%4));
    lIllllIIIl-=(4-((sizeof(BI_UINT16)*BI_MAX_FONT)%4));

    lllllIlIIII(&ArFontInfo->Internal,(BI_VOID*)WorkBuff,lIllllIIIl);

    
#if BI_CALLBACK_ROUTINE
    if(ArFontInfo->GetDataFunc.Mode == BI_GET_DATA_ROM_MODE)
    {
        ArFontInfo->GetDataFunc.GetDataToBuffer = (BIGetDataFunc)
AR_GetDataBufferFuncROM;
#if FOR_ROM_POINTER_ACCESS
        ArFontInfo->GetDataFunc.GetDataDirect = (BIGetDataFunc)
AR_GetDataDirectFuncROM;
#endif        
    }
#if BI_FILE_ACCESS_SUPPORT
    else if(ArFontInfo->GetDataFunc.Mode == BI_GET_DATA_FILE_MODE){
        ArFontInfo->Internal.FileAccessInst.fp = (FILE*)ArFontInfo->GetDataFunc.
Instance;
        ArFontInfo->GetDataFunc.GetDataToBuffer = (BIGetDataFunc)
AR_GetDataBufferFuncFILE;
        ArFontInfo->GetDataFunc.Instance = (BI_VOID*)&ArFontInfo->Internal.
FileAccessInst;
    }
#endif
    else if(ArFontInfo->GetDataFunc.Mode != (BI_INT32)BI_GET_DATA_USER_DEFINE){
        	return BI_ERROR_GET_DATA_FUNCTION_NOT_FOUND;
    }
    ArFontInfo->Internal.GetDataFuncs =  &ArFontInfo->GetDataFunc;
#endif
    error = IlIIlllIlII(&ArFontInfo->Internal,(BI_INT32)ArFontInfo->RomCount, (
BI_VOID**)ArFontInfo->RomAddr);

    
    if(error>=0)
    {
        ArFontInfo->FontCount = (BI_UINT16)error;
        for(IIIIlIlllI=0;IIIIlIlllI<error;IIIIlIlllI++)
            ArFontInfo->FontIDList[IIIIlIlllI] = ArFontInfo->Internal.ID[
IIIIlIlllI]->u.s.ID;
    }

    
    ArFontInfo->ID           = ArFontInfo->FontIDList[0];
    ArFontInfo->Width        = 24;
    ArFontInfo->Height       = 24;
    ArFontInfo->GrayLevel    = BI_SET_GRAY_MONOCHROME;
    ArFontInfo->flag         = 0;         
    ArFontInfo->Style        = 0;         
    ArFontInfo->OutlineWidth = 2;         
    ArFontInfo->CharSet      = BI_SET_CHARSET_UNICODE;
    ArFontInfo->Rotate       = BI_SET_ROTATE_NORMAL;
    ArFontInfo->OutputFormat = BI_OUTPUT_FORMAT_NORMAL_BITMAP;

#if BI_FOR_MULTI_TASKING_OPTION
    ArFontInfo->Internal.multi_ID           = 0xffff;
    ArFontInfo->Internal.multi_CharSet      = 0x7fff;
    ArFontInfo->Internal.multi_Style        = 0xffffffff;
    ArFontInfo->Internal.multi_OutlineWidth = 0xffffffff;
    ArFontInfo->Internal.multi_OutputFormat = 0xffffffff;
    ArFontInfo->Internal.multi_GrayLevel    = 0xffff;
    ArFontInfo->Internal.multi_Rotate       = 0xffff;
    ArFontInfo->Internal.multi_Width        = 0xffff;
    ArFontInfo->Internal.multi_Height       = 0xffff;
    ArFontInfo->Internal.multi_flag         = 0xffffffff;
#endif
#if BI_BITMAP_FONT_CACHE
    ArFontInfo->Internal.ArvCacheStatus3.enable=0;
#endif

    return error;
}


BI_INT32 ArSetFont(PTArFontInfo ArFontInfo)
{
    BI_INT32 lIllllIIll;

#if BI_FOR_MULTI_TASKING_OPTION
    PTArVarGlobalAll IlIlIIIlIl = &ArFontInfo->Internal;
    if(
        (IlIlIIIlIl->multi_ID           == ArFontInfo->ID          )&&
        (IlIlIIIlIl->multi_Width        == ArFontInfo->Width       )&&
        (IlIlIIIlIl->multi_Height       == ArFontInfo->Height      )&&
        (IlIlIIIlIl->multi_GrayLevel    == ArFontInfo->GrayLevel   )&&
        (IlIlIIIlIl->multi_flag         == ArFontInfo->flag        )&&
        (IlIlIIIlIl->multi_Style        == ArFontInfo->Style       )&&
        (IlIlIIIlIl->multi_OutlineWidth == ArFontInfo->OutlineWidth)&&
        (IlIlIIIlIl->multi_CharSet      == ArFontInfo->CharSet     )&&
        (IlIlIIIlIl->multi_Rotate       == ArFontInfo->Rotate      )&&
        (IlIlIIIlIl->multi_OutputFormat == ArFontInfo->OutputFormat)
    ) return 0;
#endif

    lIllllIIll = IIIIIIlllII(&ArFontInfo->Internal,ArFontInfo->ID);
    if(lIllllIIll < 0) return lIllllIIll;
    ArFontInfo->Internal.BI_Internal->GrayLevel = ArFontInfo->GrayLevel;
    ArFontInfo->Internal.BI_Internal->option_flags = ArFontInfo->flag;
    
    
    if(ArFontInfo->Internal.BI_Internal->FontMetrics.Flag & 
BI_FLAG_HAVE_DEFAULT_CHAR)
        ArFontInfo->Internal.BI_Internal->option_flags |= 
BI_OPTION_FLAG_USE_DEFAULT_CHAR;
        
    ArFontInfo->Internal.style_flag = ArFontInfo->Style;
    if(ArFontInfo->OutlineWidth<128)
        ArFontInfo->Internal.style_outline_width = ArFontInfo->OutlineWidth;
    else
        ArFontInfo->Internal.style_outline_width = 1;
    lIllllIIll = IIIllllIIII(&ArFontInfo->Internal,ArFontInfo->Height ,
ArFontInfo->Width);
    if(lIllllIIll < 0) return lIllllIIll;

#if BI_FOR_MULTI_TASKING_OPTION
    IlIlIIIlIl->multi_ID           = ArFontInfo->ID;
    IlIlIIIlIl->multi_Width        = ArFontInfo->Width;
    IlIlIIIlIl->multi_Height       = ArFontInfo->Height;
    IlIlIIIlIl->multi_GrayLevel    = ArFontInfo->GrayLevel;
    IlIlIIIlIl->multi_flag         = ArFontInfo->flag;
    IlIlIIIlIl->multi_Style        = ArFontInfo->Style;
    IlIlIIIlIl->multi_OutlineWidth = ArFontInfo->OutlineWidth;
    IlIlIIIlIl->multi_CharSet      = ArFontInfo->CharSet;
    IlIlIIIlIl->multi_Rotate       = ArFontInfo->Rotate;
    IlIlIIIlIl->multi_OutputFormat = ArFontInfo->OutputFormat;
#endif

    return lIllllIIll;
}

BI_INT32 ArGetFont(PTArFontInfo ArFontInfo,PTArCharInfo ArCharInfo,BI_INT32 
GetMode)
{
    BI_INT32  lIllllIIll;
    BI_UINT16 IlllIllIll;
    BI_INT32  error=1;
    BI_INT16  llIlIlIlll;
    BI_INT32  IIllIllIIl;
    MFONT_UNUSED(GetMode);


#if BI_EMBEDED_BMP_SUPPORT
    if(ArCharInfo->flag & BI_FLAG_GET_FONT_NO_EMBEDDED_BITMAP)
        ArFontInfo->Internal.BI_Internal->RbmInstance.EmBmpFlag = 0;
#endif

    error = ArGetGlyphIndex(ArFontInfo,ArCharInfo->Code);
    if(error<0)
    {
        if(error==BI_ERROR_CODE_NOT_FOUND_IN_TABLE)
        {
            if(ArFontInfo->flag & BI_OPTION_FLAG_USE_DEFAULT_CHAR)
                IlllIllIll = ArFontInfo->Internal.BI_Internal->FontMetrics.
DefaultChar;
            else {
#if BI_BITMAP_FONT_CACHE
#if BI_USE_C_LIB_MEMSET
                FILLZ(0, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo
->BuffWidthB);
#else
                BI_INT32 IIIIlIlllI;
                FILLZ(IIIIlIlllI, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*
ArCharInfo->BuffWidthB);
#endif
#endif
                return 0; 
            }
        }else
            return error;
    }else IlllIllIll = (BI_UINT16)error;


    
    ArFontInfo->Internal.BI_Internal->AddPointCount = 0;
    ArFontInfo->Internal.BI_Internal->DeletePointCount = 0;
    ArFontInfo->Internal.BI_Internal->GlyphOffestX = 0;
    ArFontInfo->Internal.BI_Internal->GlyphOffestY = 0;
    ArFontInfo->Internal.StatusCount = 0;
    ArFontInfo->Internal.BI_Internal->NoEmboldenFlag = 0;

    
    if(ArFontInfo->Internal.BI_Internal->GrayLevel != 2)
        if(ArFontInfo->Internal.BI_Internal->GlobelPtr!=-1)   
            if((ArFontInfo->Internal.style_flag&BI_STYLE_BOLD))
                Ar_BI_GetGlobel_NoEmboldenFlag(&ArFontInfo->Internal,IlllIllIll)
;

    ArFontInfo->Internal.BI_Internal->BitmapEmboldenFlag=0;
    if((ArFontInfo->Internal.style_flag & BI_STYLE_BOLD)&&
       (ArFontInfo->Internal.BI_Internal->GrayLevel==0)&&
       (ArFontInfo->Internal.BI_Internal->BoldV<=3)&&
       (ArFontInfo->Internal.BI_Internal->BoldH<=4)&&
       (!ArFontInfo->Internal.BI_Internal->NoEmboldenFlag))
        ArFontInfo->Internal.BI_Internal->BitmapEmboldenFlag=1;

    
    {
        if((ArFontInfo->Internal.BI_Internal->AdjustFlag) ||
           (ArFontInfo->Internal.BI_Internal->BitmapEmboldenFlag) ||
           (ArFontInfo->Internal.BI_Internal->NoEmboldenFlag))
        {
            error = Ar_BI_GetStatus(&ArFontInfo->Internal,IlllIllIll);
            if(error<0) return error;
        }
        if(ArFontInfo->Internal.BI_Internal->GrayLevel != 2)
            if(ArFontInfo->Internal.BI_Internal->GlobelPtr!=-1)   
                Ar_BI_GetGlobel(&ArFontInfo->Internal,IlllIllIll);     
    }
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    if((ArFontInfo->Internal.BI_Internal->GrayLevel==2)&&(ArFontInfo->Internal.
BI_Internal->GWidthPtr!=-1))
    {
        error = Ar_BI_GetGrayWidth(&ArFontInfo->Internal,(BI_UINT16)IlllIllIll,
ArFontInfo->Internal.Status->Gray_Stroke_Width_Buffer);
        if(error<0) return error;
    }
#endif                                                           


    llIlIlIlll = ArFontInfo->Width;
    if(ArFontInfo->Internal.BI_Internal->option_flags&
BI_OPTION_FLAG_MONO_ODD_USE_EVEN_SIZE)
    {  
        if(ArFontInfo->Width%2)
            llIlIlIlll = (BI_INT16)(ArFontInfo->Width-1);
    }
#if BI_PROPORTIONAL_SUPPORT
    
    if(VERSION_VALUE(ArFontInfo->Internal.BI_Internal->MBF_Version_Major,
ArFontInfo->Internal.BI_Internal->MBF_Version_Minor,0,0)<VERSION_VALUE(1,4,0,0))
        lIllllIIll = Ar_BI_GetMet(&ArFontInfo->Internal,IlllIllIll,llIlIlIlll,
ArFontInfo->Height,&ArFontInfo->Internal.BI_Internal->orgx,&ArFontInfo->Internal
.BI_Internal->orgy,&ArFontInfo->Internal.BI_Internal->advx);
    else
        lIllllIIll = Ar_BI_GetMet2(&ArFontInfo->Internal,IlllIllIll,llIlIlIlll,
ArFontInfo->Height,&ArFontInfo->Internal.BI_Internal->orgx,&ArFontInfo->Internal
.BI_Internal->orgy,&ArFontInfo->Internal.BI_Internal->advx);
    ArFontInfo->Internal.BI_Internal->fix_pitch_move_glyph_when_bold_flags = 0;
    if(lIllllIIll==0)
    {
        ArFontInfo->Internal.BI_Internal->orgx=0;
        ArFontInfo->Internal.BI_Internal->orgy=(BI_INT32)((ArFontInfo->Internal.
BI_Internal->FontMetrics.Ascender*ArFontInfo->Height+128)>>8);
        if(ArFontInfo->Internal.BI_Internal->FontMetrics.Spacing!=0)
        {
            IIllIllIIl = (ArFontInfo->Internal.BI_Internal->FontMetrics.Spacing*
ArFontInfo->Width+128)>>8;
            ArFontInfo->Internal.BI_Internal->advx=llIlIlIlll+IIllIllIIl;
            ArFontInfo->Internal.BI_Internal->orgx=-IIllIllIIl/2;
        }else
            ArFontInfo->Internal.BI_Internal->advx=llIlIlIlll;
        
        if((ArCharInfo->Code==0x20)&&(ArFontInfo->Internal.BI_Internal->
MetDataPtr!=-1))
        {
            ArFontInfo->Internal.BI_Internal->advx=llIlIlIlll>>1;
        }
#if BI_BITMAP_EMBOLDEN_SUPPORT
        ArFontInfo->Internal.BI_Internal->fix_pitch_move_glyph_when_bold_flags =
 1;
        if((ArFontInfo->Internal.style_flag&BI_STYLE_BOLD)&&
           (!ArFontInfo->Internal.BI_Internal->NoEmboldenFlag)&&
           (ArFontInfo->Internal.BI_Internal->option_flags&
BI_OPTION_FLAG_EXTEND_FIX_PITCH_ADVX_WHEN_BOLD))
        {
            ArFontInfo->Internal.BI_Internal->advx += (ArFontInfo->Internal.
BI_Internal->BoldH-
                                                       ArFontInfo->Internal.
BI_Internal->RegularBoldH);
            ArFontInfo->Internal.BI_Internal->
fix_pitch_move_glyph_when_bold_flags = 0;
        }
        if(ArFontInfo->Internal.BI_Internal->NoEmboldenFlag)
            ArFontInfo->Internal.BI_Internal->
fix_pitch_move_glyph_when_bold_flags = 0;
#endif
    }

#else
    ArCharInfo->CharMetrics.OriginX=0;
    ArCharInfo->CharMetrics.OriginY=ArFontInfo->Height;
    ArCharInfo->CharMetrics.Advance=llIlIlIlll;
#endif

    
    ArFontInfo->Internal.BI_Internal->OffsetX = ArCharInfo->StartX;
    ArFontInfo->Internal.BI_Internal->OffsetY = ArCharInfo->StartY;

    ArFontInfo->Internal.pitch = ArCharInfo->BuffWidthB;
    ArFontInfo->Internal.BuffHeight = (BI_INT16)ArCharInfo->BuffHeight;
    if((ArFontInfo->GrayLevel==BI_SET_GRAY_GRAYSCALE_256) ||
       (ArFontInfo->Style & BI_STYLE_OUTLINE))
        ArFontInfo->Internal.BuffWidth  = ArCharInfo->BuffWidthB;
    else
        ArFontInfo->Internal.BuffWidth  = (BI_INT16)(ArCharInfo->BuffWidthB<<3);

#if BI_PROPORTIONAL_SUPPORT
    if((ArCharInfo->StartX==0)&&(ArCharInfo->StartY==0))
    {
        ArFontInfo->Internal.BI_Internal->CoordMode = 0;
    }else{
        ArFontInfo->Internal.BI_Internal->CoordMode = 1;
    }
#endif
#if BI_BITMAP_FONT_CACHE
    if (ArFontInfo->Internal.ArvCacheStatus3.enable!=1)
    {
#if BI_USE_C_LIB_MEMSET
        FILLZ(0, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo->
BuffWidthB);
#else
        BI_INT32 IIIIlIlllI;
        FILLZ(IIIIlIlllI, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo
->BuffWidthB);
#endif
      error = IIIlllIIll(&ArFontInfo->Internal,IlllIllIll,ArCharInfo->BmpBuff);
    }else if (ArFontInfo->Internal.BI_Internal->GrayLevel ==0)
    {
      if ((ArFontInfo->Internal.ArvCacheStatus3.startcode>IlllIllIll)||(((
ArFontInfo->Width+7)>>3)!=ArCharInfo->BuffWidthB)
         ||(ArFontInfo->Internal.ArvCacheStatus3.finalcode<IlllIllIll)||(
llIlIlIlll>ArFontInfo->Internal.ArvCacheStatus3.max_cachesize)||(ArFontInfo->
Height>ArFontInfo->Internal.ArvCacheStatus3.max_cachesize))
      {
#if BI_USE_C_LIB_MEMSET
        FILLZ(0, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo->
BuffWidthB);
#else
        BI_INT32 IIIIlIlllI;
        FILLZ(IIIIlIlllI, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo
->BuffWidthB);
#endif
        error = IIIlllIIll(&ArFontInfo->Internal,IlllIllIll,ArCharInfo->BmpBuff)
;
      }
      else
        if (lllIIIlIllI(&(ArFontInfo->Internal),IlllIllIll,(BI_BYTE *)ArCharInfo
->BmpBuff,llIlIlIlll,llIlIlIlll,ArFontInfo->Height,ArFontInfo->Internal.
BI_Internal->GrayLevel))
        {
          error=1;
        }
        else
        {
#if BI_USE_C_LIB_MEMSET
          FILLZ(0, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo->
BuffWidthB);
#else
          BI_INT32 IIIIlIlllI;
          FILLZ(IIIIlIlllI, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*
ArCharInfo->BuffWidthB);
#endif
          error = IIIlllIIll(&ArFontInfo->Internal,IlllIllIll,ArCharInfo->
BmpBuff);
          if (error>0)
            IIlIllllIII(&ArFontInfo->Internal,IlllIllIll,(BI_BYTE *)ArCharInfo->
BmpBuff,llIlIlIlll,llIlIlIlll,ArFontInfo->Height,ArFontInfo->Internal.
BI_Internal->GrayLevel);
        }
    }
    else if (ArFontInfo->Internal.BI_Internal->GrayLevel ==2)
    {
      if ((ArFontInfo->Internal.ArvCacheStatus3.startcode>IlllIllIll)||(
ArFontInfo->Width!=ArCharInfo->BuffWidthB)
         ||(ArFontInfo->Internal.ArvCacheStatus3.finalcode<IlllIllIll)||(
llIlIlIlll>ArFontInfo->Internal.ArvCacheStatus3.max_cachesize)||(ArFontInfo->
Height>ArFontInfo->Internal.ArvCacheStatus3.max_cachesize))
      {
#if BI_USE_C_LIB_MEMSET
          FILLZ(0, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo->
BuffWidthB);
#else
          BI_INT32 IIIIlIlllI;
          FILLZ(IIIIlIlllI, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*
ArCharInfo->BuffWidthB);
#endif

          error = IIIlllIIll(&ArFontInfo->Internal,IlllIllIll,ArCharInfo->
BmpBuff);

      }
      else
        if (lllIIIlIllI(&(ArFontInfo->Internal),IlllIllIll,(BI_BYTE *)ArCharInfo
->BmpBuff,llIlIlIlll,llIlIlIlll,ArFontInfo->Height,ArFontInfo->Internal.
BI_Internal->GrayLevel))
        {
          error=1;
        }
        else
        {
#if BI_USE_C_LIB_MEMSET
            FILLZ(0, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo->
BuffWidthB);
#else
            BI_INT32 IIIIlIlllI;
            FILLZ(IIIIlIlllI, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*
ArCharInfo->BuffWidthB);
#endif
            error = IIIlllIIll(&ArFontInfo->Internal,IlllIllIll,ArCharInfo->
BmpBuff);
            if (error>0)
                IIlIllllIII(&ArFontInfo->Internal,IlllIllIll,(BI_BYTE *)
ArCharInfo->BmpBuff,llIlIlIlll,llIlIlIlll,ArFontInfo->Height,ArFontInfo->
Internal.BI_Internal->GrayLevel);
        }
    }
    else{
        
#if BI_USE_C_LIB_MEMSET
        FILLZ(0, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo->
BuffWidthB);
#else
        BI_INT32 IIIIlIlllI;
        FILLZ(IIIIlIlllI, ArCharInfo->BmpBuff, ArCharInfo->BuffHeight*ArCharInfo
->BuffWidthB);
#endif
        error = IIIlllIIll(&ArFontInfo->Internal,IlllIllIll,ArCharInfo->BmpBuff)
;
    }
#else
    
    error = IIIlllIIll(&ArFontInfo->Internal,IlllIllIll,ArCharInfo->BmpBuff);
#endif


#if BI_PROPORTIONAL_SUPPORT
    ArCharInfo->CharMetrics.Advance=(BI_INT16)ArFontInfo->Internal.BI_Internal->
advx;
    if(!ArFontInfo->Internal.BI_Internal->CoordMode)
    {
        ArCharInfo->CharMetrics.OriginX =(BI_INT16)ArFontInfo->Internal.
BI_Internal->orgx;
        ArCharInfo->CharMetrics.OriginY=(BI_INT16)ArFontInfo->Internal.
BI_Internal->orgy;
    }else{
        ArCharInfo->CharMetrics.OriginX = ArCharInfo->StartX;
        ArCharInfo->CharMetrics.OriginY= ArCharInfo->StartY;
    }
#endif

    
    if((error==0)&&(ArCharInfo->Code==0x20)) error=1;

    return error;
}

BI_INT32 ArGetWrk(BI_INT32 height,BI_INT32 width,BI_INT32 grayscale,BI_INT32 
font_num)
{
    BI_INT32 BufferLength=0;
    BI_INT32 lIlIllIIll;
    BI_INT32 lIIIlIlIll;

    BufferLength  = sizeof(Font_ID)*font_num;
    BufferLength += sizeof(BI_InternalFormat)*font_num;
    BufferLength += sizeof(BI_StrokeFormat)*BI_MAX_STROKE_NUM_OF_ONE_CHAR;
    BufferLength += sizeof(BI_StatusFormat)*BI_MAX_STATUS;
#if BI_EMBEDED_BMP_SUPPORT
    BufferLength += 2048;  
#endif
#if BI_FILE_ACCESS_SUPPORT
    BufferLength += 1024; 
#endif

#if !BI_STROKE_NO_COMPRESS
    BufferLength += BI_GLYPH_BUFFER_SIZE;
#endif
	if(grayscale==0)
	{
            lIlIllIIll = sizeof(TArVarGlobalAll_forCurvGen)+1024;
            lIIIlIlIll = MAX_STACK_SIZE+MAX_POINT_ARRAY_SIZE;
            if(lIlIllIIll>=lIIIlIlIll)
                BufferLength += lIlIllIIll;
            else
                BufferLength += lIIIlIlIll;
            BufferLength += 28; 
	}
	else if(grayscale==2)
        {
            lIlIllIIll = sizeof(TArVarGlobalAll_forCurvGen)+1024;
            lIlIllIIll += height*2*((width*2+7)>>3);
            lIIIlIlIll = height*width*2+MAX_STACK_SIZE+11360;
            if(lIlIllIIll>=lIIIlIlIll)
                    BufferLength += lIlIllIIll;
            else
                    BufferLength += lIIIlIlIll;
            BufferLength += 28; 
            BufferLength += 60; 
        }

    return BufferLength+(BufferLength/5);
}


BI_INT32 ArGetFontMetrics(PTArFontInfo ArFontInfo,BI_UINT16 FontID,
PTArFontMetrics* FontMetrics)
{
    BI_INT32 error;
    
    error = Ar_BI_GetFontMetrics(&ArFontInfo->Internal,FontMetrics,FontID);

    return error;
}


BI_INT32  ArGetCharIndex(PTArFontInfo ArFontInfo,BI_UINT16 Code)
{
    BI_INT32 lIllllIIll;
    
    lIllllIIll = ArGetGlyphIndex(ArFontInfo,Code);
    if(lIllllIIll<0)
    {
        if(lIllllIIll==BI_ERROR_CODE_NOT_FOUND_IN_TABLE)
        {
             if(ArFontInfo->flag & BI_OPTION_FLAG_USE_DEFAULT_CHAR)
                 Code = ArFontInfo->Internal.BI_Internal->FontMetrics.
DefaultChar;
             else
                 return BI_ERROR_MISSING_CHARACTER;
        }else return lIllllIIll;
    }else Code = (BI_UINT16)lIllllIIll;

    
    lIllllIIll = ArCheckGlyph(ArFontInfo,Code);
    if(lIllllIIll==0)
    {
        if(ArFontInfo->flag & BI_OPTION_FLAG_USE_DEFAULT_CHAR)
            Code = ArFontInfo->Internal.BI_Internal->FontMetrics.DefaultChar;
        else
            return BI_ERROR_MISSING_CHARACTER;
    }
    return Code;
}


BI_INT32 ArGetCharWidth(PTArFontInfo ArFontInfo,BI_UINT16 Code)
{
    BI_INT32 orgx,advx,orgy;
    BI_INT32 lIllllIIll;
    BI_INT16 llIlIlIlll;
#if BI_PROPORTIONAL_SUPPORT
#if BI_EMBEDED_BMP_SUPPORT
    struct  FONTMETRICS fm0;
#endif

    

    
    lIllllIIll = ArGetGlyphIndex(ArFontInfo,Code);
    if(lIllllIIll<0)
    {
        if(lIllllIIll==BI_ERROR_CODE_NOT_FOUND_IN_TABLE)
        {
             if(ArFontInfo->flag & BI_OPTION_FLAG_USE_DEFAULT_CHAR)
                 Code = ArFontInfo->Internal.BI_Internal->FontMetrics.
DefaultChar;
             else
                 return BI_ERROR_MISSING_CHARACTER;
        }else return lIllllIIll;
    }else Code = (BI_UINT16)lIllllIIll;
#endif

    if(ArFontInfo->Internal.BI_Internal->GrayLevel != 2)
        if(ArFontInfo->Internal.BI_Internal->GlobelPtr!=-1)             
            Ar_BI_GetGlobel_NoEmboldenFlag(&ArFontInfo->Internal,Code); 

    llIlIlIlll = ArFontInfo->Width;
    if(ArFontInfo->Internal.BI_Internal->option_flags&
BI_OPTION_FLAG_MONO_ODD_USE_EVEN_SIZE)
    {  
        if(ArFontInfo->Width%2)
            llIlIlIlll = (BI_INT16)(ArFontInfo->Width-1);
    }

#if BI_PROPORTIONAL_SUPPORT
#if BI_EMBEDED_BMP_SUPPORT
    
    if(ArFontInfo->Internal.BI_Internal->RbmInstance.EmBmpFlag)
    {
        if(RbmpGetFont((BI_INT16)ArFontInfo->Internal.BI_Internal->RbmInstance.
CodeType,
           (BI_INT16)Code, (char*)NULL,
           &fm0, (char*)ArFontInfo->Internal.BI_Internal->RbmInstance.RbmpInfo)
==SUCCESS_GETFONT)  
        {
            advx=fm0.horiAdvance;
        }else{
            advx=llIlIlIlll;
        }
        return advx;
    }
#endif

    
    lIllllIIll = ArCheckGlyph(ArFontInfo,Code);
    if(lIllllIIll==0)
    {
        if(ArFontInfo->flag & BI_OPTION_FLAG_USE_DEFAULT_CHAR)
            Code = ArFontInfo->Internal.BI_Internal->FontMetrics.DefaultChar;
        else
            return BI_ERROR_MISSING_CHARACTER;
    }

    if((ArFontInfo->Internal.BI_Internal->MBF_Version_Major<=1)&&(ArFontInfo->
Internal.BI_Internal->MBF_Version_Minor<=4))
    lIllllIIll = Ar_BI_GetMet(&ArFontInfo->Internal,Code,llIlIlIlll,ArFontInfo->
Height,&orgx,&orgy,&advx);
    else
        lIllllIIll = Ar_BI_GetMet2(&ArFontInfo->Internal,Code,llIlIlIlll,
ArFontInfo->Height,&orgx,&orgy,&advx);
    ArFontInfo->Internal.BI_Internal->fix_pitch_move_glyph_when_bold_flags = 0;
    if(lIllllIIll==0)
    {
        if(ArFontInfo->Internal.BI_Internal->FontMetrics.Spacing!=0)
            advx=llIlIlIlll+((ArFontInfo->Internal.BI_Internal->FontMetrics.
Spacing*ArFontInfo->Width+128)>>8);
        else
            advx=llIlIlIlll;
        
        if((Code==0x20)&&(ArFontInfo->Internal.BI_Internal->MetDataPtr!=-1))
        {
            advx=llIlIlIlll>>1;
        }
#if BI_BITMAP_EMBOLDEN_SUPPORT
        ArFontInfo->Internal.BI_Internal->fix_pitch_move_glyph_when_bold_flags =
 1;
        if((ArFontInfo->Internal.style_flag&BI_STYLE_BOLD)&&
           (!ArFontInfo->Internal.BI_Internal->NoEmboldenFlag)&&
           (ArFontInfo->Internal.BI_Internal->option_flags&
BI_OPTION_FLAG_EXTEND_FIX_PITCH_ADVX_WHEN_BOLD))
        {
            ArFontInfo->Internal.BI_Internal->advx += (ArFontInfo->Internal.
BI_Internal->BoldH-
                                                       ArFontInfo->Internal.
BI_Internal->RegularBoldH);
            ArFontInfo->Internal.BI_Internal->
fix_pitch_move_glyph_when_bold_flags = 0;
        }
#endif
    }
#else
    advx=llIlIlIlll;
#endif
    return advx;
}





BI_INT32 ArGetGlyphIndex(PTArFontInfo ArFontInfo,BI_UINT16 Code)
{
    BI_INT32 IlllIllIll;
    BI_INT32  error=1;
    BI_UINT16 IlIlIlIIII;

#if BI_CODE_SYSTEM_SUPPORT
#if BI_FONT_LINK_SUPPORT
    if((ArFontInfo->Internal.BI_Internal->Codepage == 1252)&&(Code>0xff))
    {
        if((ArFontInfo->Internal.BI_Internal->FontLinkID!=-1)&&
           ((ArFontInfo->Internal.BI_Internal->FontLinkID==ArFontInfo->ID)||
           (ArFontInfo->Internal.BI_Internal->FontMetrics.FontID==ArFontInfo->ID
)))
        {
            IlIlIlIIII=ArFontInfo->ID;
            ArFontInfo->ID = (BI_UINT16)ArFontInfo->Internal.BI_Internal->
FontLinkID;
            error = ArSetFont(ArFontInfo);
            ArFontInfo->ID = IlIlIlIIII;
            if(error<0) return error;
        }else{
            error = ArSetFont(ArFontInfo);
            if(error<0) return error;
        }
    }

    if((ArFontInfo->Internal.BI_Internal->Codepage != 1252)&&(Code<0xff))
    {
        if(ArFontInfo->Internal.BI_Internal->FontLinkID!=-1)
        {
            IlIlIlIIII=ArFontInfo->ID;
            ArFontInfo->ID = (BI_UINT16)ArFontInfo->Internal.BI_Internal->
FontLinkID;
            error = ArSetFont(ArFontInfo);
            ArFontInfo->ID = IlIlIlIIII;
            if(error<0) return error;
        }else{
            error = ArSetFont(ArFontInfo);
            if(error<0) return error;
        }
    }
#endif

    
#if BI_EMBEDED_BMP_SUPPORT
    if(ArFontInfo->Internal.BI_Internal->RbmInstance.EmBmpFlag)
    {
        IlllIllIll = Code;
        if(ArFontInfo->CharSet == BI_SET_CHARSET_UNICODE)
            ArFontInfo->Internal.BI_Internal->RbmInstance.CodeType = 1; 
        else
            ArFontInfo->Internal.BI_Internal->RbmInstance.CodeType = 2; 

    }else
#endif
    {
        if(ArFontInfo->CharSet == BI_SET_CHARSET_SEQ){
            IlllIllIll = Code;
#if BI_MAPPING_TABLE_SUPPORT
        }else if(ArFontInfo->CharSet == BI_SET_CHARSET_UNICODE){
            if(ArFontInfo->Internal.BI_Internal->MapTableOffset==-1)
                return BI_ERROR_UNICODE_MAPPING_TABLE_NOT_FOUND;
#if BI_EMBEDED_BMP_SUPPORT
            if(ArFontInfo->Internal.BI_Internal->RbmInstance.RbmDataOffset!=-1)
                IlllIllIll = getGlyIdxU ((BI_UINT16)Code ,(BI_UINT32)ArFontInfo
->Internal.BI_Internal->MapTableOffset, (BI_BYTE *)ArFontInfo->Internal.
BI_Internal->RbmInstance.RbmpInfo); 
            else
                IlllIllIll = BIgetGlyIdxU (Code ,ArFontInfo->Internal.
BI_Internal->MapTableOffset,ArFontInfo->Internal.BI_Internal);
#else
            IlllIllIll = BIgetGlyIdxU (Code ,ArFontInfo->Internal.BI_Internal->
MapTableOffset,ArFontInfo->Internal.BI_Internal);
#endif
#endif
        }else{
            if(ArFontInfo->Internal.BI_Internal->Codepage==0)
            {
                switch(ArFontInfo->CharSet)
                {
                    case BI_SET_CHARSET_LATIN_1: IlllIllIll = ICode_seq2((
BI_UINT16)Code ,(BI_INT16)1252); break;
                    case BI_SET_CHARSET_BIG5   : IlllIllIll = ICode_seq2((
BI_UINT16)Code ,(BI_INT16)950); break;
                    case BI_SET_CHARSET_SJIS   : IlllIllIll = ICode_seq2((
BI_UINT16)Code ,(BI_INT16)932); break;
                    case BI_SET_CHARSET_GB2312 : IlllIllIll = ICode_seq2((
BI_UINT16)Code, (BI_INT16)936); break;
                    case BI_SET_CHARSET_KSC    : IlllIllIll = ICode_seq2((
BI_UINT16)Code ,(BI_INT16)949); break;
                    default:
                        IlllIllIll = ICode_seq2((BI_UINT16)Code ,(BI_INT16)1252)
;
                        error = BI_ERROR_CHARSET_NOT_SUPPORT;
                }
            }else
                IlllIllIll = ICode_seq2((BI_UINT16)Code ,(BI_INT16)ArFontInfo->
Internal.BI_Internal->Codepage); 
        }
    }
#else
    
    IlllIllIll = Code;
#if BI_EMBEDED_BMP_SUPPORT
    ArFontInfo->Internal.BI_Internal->CodeType = 2; 
#endif    
#endif
    if(error<0)
        return error;
    else
        if((IlllIllIll==-206) || (IlllIllIll==-203))
        return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;
    else
        return IlllIllIll;
}





BI_INT32  ArCheckGlyph(PTArFontInfo ArFontInfo,BI_UINT16 code)
{
    return Ar_BI_CheckGlyph(&ArFontInfo->Internal,code);
}






BI_INT32   ArGetMinBmpBufferSize(PTArFontInfo ArFontInfo,BI_UINT16* BuffWidthB,
BI_UINT16* BuffHeight)
{
    *BuffWidthB  = (BI_UINT16)(ArFontInfo->Internal.BI_Internal->FontMetrics.
MaxBoundingBox[2] - ArFontInfo->Internal.BI_Internal->FontMetrics.MaxBoundingBox
[0]);
    *BuffHeight = (BI_UINT16)(ArFontInfo->Internal.BI_Internal->FontMetrics.
Ascender-ArFontInfo->Internal.BI_Internal->FontMetrics.Descender+ ArFontInfo->
Internal.BI_Internal->FontMetrics.LineGap);
    *BuffWidthB = (BI_UINT16)(((*BuffWidthB)*(ArFontInfo->Width)+(ArFontInfo->
Internal.BI_Internal->Org_Width-1))>>(ArFontInfo->Internal.BI_Internal->BaseSize
));
    *BuffHeight = (BI_UINT16)((((*BuffHeight)*(ArFontInfo->Height)+(ArFontInfo->
Internal.BI_Internal->Org_Height-1))>>(ArFontInfo->Internal.BI_Internal->
BaseSize))+1);
    if(ArFontInfo->GrayLevel == BI_SET_GRAY_MONOCHROME)
        *BuffWidthB = (BI_UINT16)((*BuffWidthB+7)>>3);
    return 1;
}




BI_INT32   ArGetBaselinePos(PTArFontInfo ArFontInfo)
{
    BI_INT16 lllIIlIIll;
    BI_INT32 Height;
    BI_INT16 IIlIlIIIlII;

    IIlIlIIIlII = (BI_INT16)ArFontInfo->Internal.BI_Internal->Org_Height;
    lllIIlIIll = ArFontInfo->Internal.BI_Internal->FontMetrics.Ascender;
    lllIIlIIll=(BI_INT16)(lllIIlIIll+ArFontInfo->Internal.BI_Internal->
FontMetrics.LineGap);
    Height = ((lllIIlIIll*ArFontInfo->Height)+IIlIlIIIlII-1)>>ArFontInfo->
Internal.BI_Internal->BaseSize;

    return Height;
}

BI_VOID ArGetEngineVer(BI_BYTE* Major,BI_BYTE* Minor,BI_BYTE* Release,BI_BYTE* 
Build)
{
    *Major   = BI_ENGINE_VERSION_MAJOR;
    *Minor   = BI_ENGINE_VERSION_MINOR;
    *Release = BI_ENGINE_VERSION_RELEASE;
    *Build   = BI_ENGINE_VERSION_BUILD;
}

BI_VOID ArGetSupportFontVer(BI_BYTE* Major,BI_BYTE* Minor,BI_BYTE* Release,
BI_BYTE* Build)
{
    *Major   = BI_MBF_VERSION_MAJOR;
    *Minor   = BI_MBF_VERSION_MINOR;
    *Release = BI_MBF_VERSION_RELEASE;
    *Build   = BI_MBF_VERSION_BUILD;
}

BI_VOID ArGetFontVer(PTArFontInfo ArFontInfo,BI_BYTE* Major,BI_BYTE* Minor,
BI_BYTE* Release,BI_BYTE* Build)
{
    *Major = ArFontInfo->Internal.BI_Internal->MBF_Version_Major;
    *Minor = ArFontInfo->Internal.BI_Internal->MBF_Version_Minor;
    *Release = ArFontInfo->Internal.BI_Internal->MBF_Version_Release;
    *Build = ArFontInfo->Internal.BI_Internal->MBF_Version_Build;
}



BI_INT32 ArSetDefaultChar(PTArFontInfo ArFontInfo,BI_UINT16 code)
{
    BI_INT32 IlllIllIll;
    IlllIllIll = ArGetCharIndex(ArFontInfo,code);
    if(IlllIllIll>0)
    {
        ArFontInfo->Internal.BI_Internal->FontMetrics.DefaultChar = (BI_UINT16)
IlllIllIll;
        return 1;
    }else{
        return IlllIllIll;
    }
}




BI_INT32 ArGetExtTableOffset(PTArFontInfo ArFontInfo,BI_BYTE* Tag)
{
    BI_INT16 IlIlIIIIIl,IIIIlIlllI;

    
    IlIlIIIIIl = -1;
    for(IIIIlIlllI=0;IIIIlIlllI<BI_MAX_FONT;IIIIlIlllI++)
    {
        if(ArFontInfo->Internal.ID[IIIIlIlllI]->u.s.ID == ArFontInfo->ID)
        {
            IlIlIIIIIl = (BI_INT16)IIIIlIlllI;
            break;
        }
    }
    if(IlIlIIIIIl == -1) return BI_ERROR_ID_NOT_FOUND;

    return Ar_BI_GetExtTableOffset(ArFontInfo->Internal.BI_Internal,
                                   ArFontInfo->Internal.ID[IlIlIIIIIl]->ptr,
                                   Tag);
}








