



#include "platform.h"
#include "bi_lib.h"
#if BI_EMBEDED_BMP_SUPPORT
#include "userdef.h" 
#endif

#define IlllIlIlIII
#define lIllIlIIlIl


#if !BI_STROKE_NO_COMPRESS
extern BI_INT32 lIllllllllI(PTArVarGlobalAll pp, BI_INT32 lllllIllll,BI_UBYTE *
IlIllllIII,BI_UBYTE *GLfontdata);
#endif

#if BI_EMBEDED_BMP_SUPPORT
BI_VOID    IllIIlIIlIl(BI_VOID *RbmpInstance, BI_UINT32 RbmpOffs ,BI_VOID *
dataBuf ,BI_UINT16 dataLen)
{
    
    RbmInstanceForMfont* IIIIIIlIIll = (RbmInstanceForMfont*)RbmpInstance;
    IIIIIIlIIll->MfontGetDataFuncs->GetDataToBuffer(IIIIIIlIIll->
MfontGetDataFuncs->Instance,
                                                (BI_INT32)IIIIIIlIIll->
RbmDataOffset+RbmpOffs,
                                                (BI_INT32)dataLen, dataBuf);
}


#if !BI_USE_C_LIB_MEMSET
BI_BYTE *BI_Memset(BI_VOID *ss ,BI_BYTE IIIlIlllll ,BI_UINT16 len)
{

   register BI_UINT16 IIIIIIlIII;
   register BI_BYTE *p;
   for(IIIIIIlIII=0, p = (BI_BYTE*) ss ;IIIIIIlIII<len  ;IIIIIIlIII++, p ++ )
    *p = IIIlIlllll;
   return (BI_BYTE*) ss;
}
#endif

#endif
#if BI_MAPPING_TABLE_SUPPORT
#define aUSHORT_LIB(x) (BI_UINT16)((((BI_UINT16)(x))<<8) | (((BI_UINT16)(x))>>8)\
)
BI_INT32 BIgetGlyIdxU (BI_UINT16 ucode ,BI_UINT32 mapoffset,PBI_InternalFormat 
pint) 
{
   BI_BYTE lllIlIlIll[4];
   BI_UINT16 IIIIlIlIIl;
   BI_UINT16 IIIIlIIIIl, IlllllIlII;
   BI_UINT16 llIIlIIlII;
   BI_INT32 IIIIlllIII;
   BI_INT32 IIIIIIlIII ,IllllIIIII ,IlIIIlllIl ,lllllIllIl;

   BI_UINT16 IlllIIllll;
   BI_UINT32 lIIlIlIlIl=0;
   BI_UINT16 llllIIIIIl [2];  
   BI_UINT16 lIllllIIlI;
   BI_INT16 lIlIlllIII = 0;
   BI_UINT16 *IIlIlllIll=Ar_NULL;

   
   if(mapoffset==0xFFFFFFFF || mapoffset == 0)
   {
      
      if ( ucode < 0x7f )
        return ucode;
      else
        return BI_ERROR_UNICODE_MAPPING_TABLE_NOT_FOUND;
   }


   if ( pint->LastMapOffs == mapoffset )
   {
      lIllllIIlI = pint->LastMapType;
      IIIIlIlIIl = pint->LastMapSegCount;
      if ( IIIIlIlIIl <= BI_LASTMAPSEG_CACHESIZE && lIllllIIlI == 23 )
        lIlIlllIII = 1;
   }
   else
   {
      pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,(BI_INT32
)mapoffset, 4, &lllIlIlIll);
      if (  (lllIlIlIll[0] == 'S') && (lllIlIlIll[1] =='M')  && (lllIlIlIll[2]==
0x01) && (lllIlIlIll[3]==0x00))
          lIllllIIlI = 23;
      else if (  (lllIlIlIll[0] == 'C') && ((lllIlIlIll[1] =='T') || (lllIlIlIll
[1]=='t')) &&
            (lllIlIlIll[2]==0x01) && (lllIlIlIll[3]==0x00))
          lIllllIIlI = (BI_UINT16)((lllIlIlIll [1] == 'T')? 22: 21);
      else if ((lllIlIlIll[0] == 'R') && (lllIlIlIll[1] =='B') && (lllIlIlIll[2]
==0x02) && (lllIlIlIll[3]==0x00))
          lIllllIIlI = 20;
      else
          return BI_ERROR_GET_GLYPH_INDEX_ERROR;

      if ( lIllllIIlI == 21 || lIllllIIlI == 22 ||  lIllllIIlI == 23 )
      { 
          pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,(
BI_INT32)mapoffset+4, 2, &IIIIlIlIIl);
          IIIIlIlIIl = aUSHORT_LIB(IIIIlIlIIl);
          IIIIlIlIIl=ConvertWORD((BI_UBYTE*)&IIIIlIlIIl); }
      else
          IIIIlIlIIl = 0;

      
      pint->LastMapOffs = mapoffset;
      pint->LastMapType = lIllllIIlI;
      pint->LastMapSegCount = IIIIlIlIIl;

      if ( IIIIlIlIIl <= BI_LASTMAPSEG_CACHESIZE && lIllllIIlI == 23 )
       {
         pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,(
BI_INT32)mapoffset+6, IIIIlIlIIl*6, pint->LastMapSegInfo);
         
         for (IIIIIIlIII = IIIIlIlIIl * 3, IIlIlllIll = pint->LastMapSegInfo; 
IIIIIIlIII > 0; IIIIIIlIII --, IIlIlllIll ++ )
         {
            *IIlIlllIll = aUSHORT_LIB(*IIlIlllIll);
            *IIlIlllIll=ConvertWORD ((BI_UBYTE*)IIlIlllIll);
         }
         lIlIlllIII = 1;
       }
   }

   
   if ( lIllllIIlI == 23 )
    {
       if ( IIIIlIlIIl > 8 )
        {
           
           IllllIIIII=1;
           IlIIIlllIl=IIIIlIlIIl;
           lllllIllIl=(IlIIIlllIl+IllllIIIII)>>1;
           for ( ; ; )
             {
                IIIIIIlIII=lllllIllIl-1 ;

                if ( lIlIlllIII )
                 {
                   IIlIlllIll = pint->LastMapSegInfo + IIIIIIlIII * 3;
                   IIIIlIIIIl = IIlIlllIll [0];   IlllllIlII = IIlIlllIll [1];
                 }
                else
                 {
                   lIIlIlIlIl = mapoffset+6+(IIIIIIlIII*6);
                   pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,(BI_INT32)lIIlIlIlIl, 4, llllIIIIIl);
                   IIIIlIIIIl = aUSHORT_LIB(llllIIIIIl[0]);  IlllllIlII = 
aUSHORT_LIB(llllIIIIIl[1]);
                   IIIIlIIIIl=ConvertWORD((BI_UBYTE*)&IIIIlIIIIl);  IlllllIlII=
ConvertWORD((BI_UBYTE*)&IlllllIlII);
                 }

                if((ucode>=IIIIlIIIIl)&&(ucode<=IlllllIlII))
                {
                   
                   if ( lIlIlllIII )
                      llIIlIIlII = IIlIlllIll [2];
                   else
                   {
                     pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,(BI_INT32)lIIlIlIlIl+4, 2, &llIIlIIlII); llIIlIIlII = aUSHORT_LIB(
llIIlIIlII); llIIlIIlII=ConvertWORD((BI_UBYTE*)&llIIlIIlII);
                   }
                   pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,(BI_INT32)mapoffset + 6 + (IIIIlIlIIl)*6 + (llIIlIIlII + ucode - 
IIIIlIIIIl)*2, 2, &IlllIIllll);
                   IlllIIllll = aUSHORT_LIB(IlllIIllll);
                   IlllIIllll = ConvertWORD ((BI_UBYTE*)&IlllIIllll);
                   if ( IlllIIllll < 0xffff )
                      return (BI_INT32) IlllIIllll;
                   else
                      return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;
                }
                else
                {
                   if(IlIIIlllIl==IllllIIIII)
                      return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;

                   if(ucode<IIIIlIIIIl)
                      IlIIIlllIl=lllllIllIl-1;
                   else
                      IllllIIIII=lllllIllIl+1;

                   if((IlIIIlllIl<IllllIIIII)||(IlIIIlllIl<1)||(IllllIIIII>
IIIIlIlIIl))
                      return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;
                   lllllIllIl=(IlIIIlllIl+IllllIIIII)>>1;
                }
             }
        }
       else  
        {
          
           lIIlIlIlIl = mapoffset+6;
           for ( IIIIIIlIII = 0; IIIIIIlIII < IIIIlIlIIl; IIIIIIlIII ++, 
lIIlIlIlIl += 6 )
            {
                if ( lIlIlllIII )
                {
                   IIlIlllIll = pint->LastMapSegInfo + IIIIIIlIII * 3;
                   IIIIlIIIIl = IIlIlllIll [0];   IlllllIlII = IIlIlllIll [1];
                }
                else
                {
                   lIIlIlIlIl = mapoffset+6+(IIIIIIlIII*6);
                   pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,(BI_INT32)lIIlIlIlIl, 4, llllIIIIIl);
                   IIIIlIIIIl = aUSHORT_LIB(llllIIIIIl [0]);
                   IlllllIlII = aUSHORT_LIB(llllIIIIIl [1]);
                   IIIIlIIIIl=ConvertWORD((BI_UBYTE*)&IIIIlIIIIl);
                   IlllllIlII=ConvertWORD((BI_UBYTE*)&IlllllIlII);
               }

              if((ucode>=IIIIlIIIIl)&&(ucode<=IlllllIlII))
               {
                   
                   if ( lIlIlllIII )
                      llIIlIIlII = IIlIlllIll [2];
                   else
                   {   
                        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,(BI_INT32)lIIlIlIlIl+4, 2, &llIIlIIlII); llIIlIIlII = aUSHORT_LIB(
llIIlIIlII); llIIlIIlII=ConvertWORD((BI_UBYTE*)&llIIlIIlII);
                   }
                   pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,(BI_INT32)mapoffset + 6 + (IIIIlIlIIl)*6 + (llIIlIIlII + ucode - 
IIIIlIIIIl)*2, 2, &IlllIIllll);
                   IlllIIllll = aUSHORT_LIB(IlllIIllll);
                   IlllIIllll = ConvertWORD((BI_UBYTE*)&IlllIIllll);
                   if ( IlllIIllll < 0xffff )
                      return (BI_INT32) IlllIIllll;
                   else
                      return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;
               }
            }
           return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;
        }
    }

   

   else if ( lIllllIIlI == 22 || lIllllIIlI == 21 )
    {
      if ( ucode < 0xA000 )
        IlllIIllll = ucode;
      else if ( ucode >= 0xFA00 )
        IlllIIllll = (BI_UINT16)(ucode - (0xFA00 - 0xA000));
      else
        return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;

      if ( ucode > 0xff && lIllllIIlI == 21 )  
        return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;

      pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,(BI_INT32
)mapoffset+4+(IlllIIllll*2), 2, &IlllllIlII);
      IlllllIlII = aUSHORT_LIB(IlllllIlII);
      IlllllIlII=ConvertWORD((BI_UBYTE*)&IlllllIlII);

      if ( IlllllIlII != 0xffff )
        return IlllllIlII;
      else
        return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;
    }

   else if ( lIllllIIlI == 20 )
    {
       
       IllllIIIII=1;
       IlIIIlllIl=IIIIlIlIIl;
       lllllIllIl=(IlIIIlllIl+IllllIIIII)>>1;
       for ( ; ; )
       {
          IIIIIIlIII=lllllIllIl-1 ;

          pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,(
BI_INT32)mapoffset+6+(IIIIIIlIII*2), 2, &IIIIlIIIIl);
             IIIIlIIIIl = aUSHORT_LIB(IIIIlIIIIl);
             IIIIlIIIIl=ConvertWORD((BI_UBYTE*)&IIIIlIIIIl);

          pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,(
BI_INT32)mapoffset+6+(IIIIlIlIIl*2)+(IIIIIIlIII*2), 2, &IlllllIlII);
             IlllllIlII = aUSHORT_LIB(IlllllIlII);
             IlllllIlII=ConvertWORD((BI_UBYTE*)&IlllllIlII);

          pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,(
BI_INT32)mapoffset+6+(IIIIlIlIIl*2)+(IIIIlIlIIl*2)+(IIIIIIlIII*2), 2, &
llIIlIIlII);
             llIIlIIlII = aUSHORT_LIB(llIIlIIlII);
             llIIlIIlII=ConvertWORD((BI_UBYTE*)&llIIlIIlII);

          if((ucode>=IIIIlIIIIl)&&(ucode<=IlllllIlII))
          {
             IIIIlllIII=llIIlIIlII+(ucode-IIIIlIIIIl);
             if((IIIIlllIII>=0)&&(IIIIlllIII<=0xFFFE))
                return IIIIlllIII;
             else
                return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;
          }
          else
          {
             if(IlIIIlllIl==IllllIIIII)
                return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;

             if(ucode<IIIIlIIIIl)
                IlIIIlllIl=lllllIllIl-1;
             else
                IllllIIIII=lllllIllIl+1;

             if((IlIIIlllIl<IllllIIIII)||(IlIIIlllIl<1)||(IllllIIIII>IIIIlIlIIl)
)
                return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;
             lllllIllIl=(IlIIIlllIl+IllllIIIII)>>1;
          }
       }
    }
   else  
     return BI_ERROR_CODE_NOT_FOUND_IN_TABLE;
}
#endif  

#if !BI_EMBEDED_BMP_SUPPORT


BI_UINT16 ICode_seq2(BI_UINT16 Bcode ,BI_INT16 tcodePage)
{
  BI_UINT16  IlIllllIIl,lIlllllIII;
  BI_UINT16  lIllllIllI ,llIlIIlIII ;
   lIllllIllI=(BI_UINT16)((Bcode&0xFF00)>>8) ;
   llIlIIlIII=(BI_UINT16)(Bcode&0x00FF) ;
   switch(tcodePage)
   {
     case 950 :  
          if(lIllllIllI>=0xA1 && lIllllIllI<=0xFE)
          {
             lIlllllIII=0;
             lIllllIllI=(BI_UINT16)(lIllllIllI-0xA1);
          }
          else if(lIllllIllI>=0x8E && lIllllIllI<=0xA0)
          {
            lIlllllIII=14758;
            lIllllIllI=(BI_UINT16)(lIllllIllI-0x8E);
          }
          else if(lIllllIllI>=0x81 && lIllllIllI<=0x8D)
          {
            lIlllllIII=17741;
            lIllllIllI=(BI_UINT16)(lIllllIllI-0x81);
          }
          else
          {
            IlIllllIIl=0xffff;
            break;
          }
          if(llIlIIlIII>=0x40 && llIlIIlIII<=0x7E)
          {
            IlIllllIIl=(BI_UINT16)(lIlllllIII+(lIllllIllI)*157+(llIlIIlIII-0x40)
);
          }
          else if(llIlIIlIII>=0xA1 && llIlIIlIII<=0xFE)
          {
            IlIllllIIl=(BI_UINT16)(lIlllllIII+(lIllllIllI)*157+(llIlIIlIII-0xA1)
+63);
          }
          else
          {
            IlIllllIIl=0xffff;
            break;
          }
          break;
     case 936 :  
     case 949:   
          if((lIllllIllI>=0xA1) && (lIllllIllI<=0xFE))
          {
             if((llIlIIlIII>=0xA1)&&(llIlIIlIII<=0xFE))
                  IlIllllIIl=(BI_UINT16)(0+(lIllllIllI-0xA1)*94+(llIlIIlIII-0xA1
));
             else if((llIlIIlIII>=0x21)&&(llIlIIlIII<=0x7E))
                  IlIllllIIl=(BI_UINT16)(8836+(lIllllIllI-0xA1)*94+(llIlIIlIII-
0x21));
             else
             {
                  IlIllllIIl=0xffff;
                  break;
             }
          }
          else
             IlIllllIIl=0xffff;
          break;
     case 932 :  
          if (lIllllIllI>=0x81 && lIllllIllI<=0x9F)
          {
             if (llIlIIlIII>=0x40 && llIlIIlIII<=0x7E)
                 IlIllllIIl=(BI_UINT16)((lIllllIllI-0x81)*188+(llIlIIlIII-0x40))
;
             else if (llIlIIlIII>=0x80 && llIlIIlIII<=0xFC)
                 IlIllllIIl=(BI_UINT16)((lIllllIllI-0x81)*188+(llIlIIlIII-0x80)+
63);
             else
             {
                 IlIllllIIl=0xffff;
                 break;
             }
          }
          else if(lIllllIllI>=0xE0 && lIllllIllI<=0xFC)
          {
             if (llIlIIlIII>=0x40 && llIlIIlIII<=0x7E)
                 IlIllllIIl=(BI_UINT16)(5828+(lIllllIllI-0xE0)*188+(llIlIIlIII-
0x40));
             else if (llIlIIlIII>=0x80 && llIlIIlIII<=0xFC)
                 IlIllllIIl=(BI_UINT16)(5828+(lIllllIllI-0xE0)*188+(llIlIIlIII-
0x80)+63);
             else
             {
                 IlIllllIIl=0xffff;
                 break;
             } 
          }
          else
                 IlIllllIIl=0xffff;
          break;

     case 1252 :  
     default:     
                  IlIllllIIl = Bcode;
                  break;
   }
   return(IlIllllIIl);
}
#endif

BI_INT16 Ar_BI_Init(PBI_InternalFormat pint,BI_INT32 offset)
{
    BI_INT32  IIIIlIlllI,llIIIIIIlI,IlIIIlIIll;
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    BI_INT32  IIIIIIlIII;
#endif    
    BI_BYTE   IlIIIIIlII[4];

    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_55AA, 4, (BI_VOID*)&IIIIlIlllI);

    IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
    if((IIIIlIlllI&0x0000ffff)!=0x55aa) return 0;

    pint->option_flags =0; 

    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_FONT_METRICS_PTR, 4, (BI_VOID*)&pint->FontMetricsPtr);
    pint->FontMetricsPtr=ConvertDWORD((BI_UBYTE*)&pint->FontMetricsPtr);
#if BI_FONT_LINK_SUPPORT
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_FONT_LINK_ID, 4, (BI_VOID*)&pint->FontLinkID);
    pint->FontLinkID=ConvertDWORD((BI_UBYTE*)&pint->FontLinkID);
#endif
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_DATA_PTR, 4, (BI_VOID*)&pint->FontDataPtr);
    pint->FontDataPtr=ConvertDWORD((BI_UBYTE*)&pint->FontDataPtr);

    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_GLYPH_PTR, 4, (BI_VOID*)&pint->GlyphDataPtr);
    pint->GlyphDataPtr=ConvertDWORD((BI_UBYTE*)&pint->GlyphDataPtr);

    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_ADJ_PTR, 4, (BI_VOID*)&pint->AdjDataPtr);
    pint->AdjDataPtr=ConvertDWORD((BI_UBYTE*)&pint->AdjDataPtr);
#if BI_PROPORTIONAL_SUPPORT
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_MET_PTR, 4, (BI_VOID*)&pint->MetDataPtr);
    pint->MetDataPtr=ConvertDWORD((BI_UBYTE*)&pint->MetDataPtr);
#endif
#if BI_EMBEDED_BMP_SUPPORT
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_BMP_PTR, 4, (BI_VOID*)&pint->RbmInstance.RbmDataOffset);
    pint->RbmInstance.RbmDataOffset=ConvertDWORD((BI_UBYTE*)&pint->RbmInstance.
RbmDataOffset);
    pint->RbmInstance.MfontGetDataFuncs = pint->GetDataFuncs;
#else
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_BMP_PTR, 4, (BI_VOID*)&pint->RbmDataOffset);
    pint->RbmDataOffset=ConvertDWORD((BI_UBYTE*)&pint->RbmDataOffset);
#endif
#if BI_MAPPING_TABLE_SUPPORT
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_MAP_PTR, 4, (BI_VOID*)&pint->MapTableOffset);
    pint->MapTableOffset=ConvertDWORD((BI_UBYTE*)&pint->MapTableOffset);
#if !BI_EMBEDED_BMP_SUPPORT
    pint->LastMapOffs = 0;
    pint->LastMapType = 0;
    pint->LastMapSegCount = 0;
#endif
#endif


    pint->GAdjPtr = -1;      
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    pint->GWidthPtr = -1;    
#endif
    pint->MonoWidthPtr = -1; 
    pint->GlobelPtr = -1;
    
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_TABLE_IDX_PTR, 4, (BI_VOID*)&IlIIIlIIll);
    IlIIIlIIll=ConvertDWORD((BI_UBYTE*)&IlIIIlIIll);
    if(IlIIIlIIll!=-1)
    {
        
        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
IlIIIlIIll, 4, (BI_VOID*)&IIIIlIlllI);
        IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
        if((BI_UINT32)IIIIlIlllI!=BI_TABLE_INDEX_ID) return -1;
        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
IlIIIlIIll+12, 4, (BI_VOID*)&llIIIIIIlI);
        llIIIIIIlI=ConvertDWORD((BI_UBYTE*)&llIIIIIIlI);
        
        while(llIIIIIIlI--)
        {
            pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,
offset+IlIIIlIIll+llIIIIIIlI*12+16, 4, (BI_VOID*)&IIIIlIlllI);
            IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
            switch(IIIIlIlllI)
            {
                case BI_GRAY_ADJ_ID:
                    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,offset+IlIIIlIIll+llIIIIIIlI*12+16+8, 4, (BI_VOID*)&IIIIlIlllI);
                    IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
                    pint->GAdjPtr = offset+IIIIlIlllI;
                    
                    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,pint->GAdjPtr, 4, (BI_VOID*)&IIIIlIlllI);
                    IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
                    if((BI_UINT32)IIIIlIlllI!=BI_GRAY_ADJ_ID) return 
BI_ERROR_GET_GRAY_ADJ_TABLE;
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
                    
                    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,pint->GAdjPtr+4, 4, (BI_VOID*)&IlIIIIIlII);
                    if(VERSION_VALUE(IlIIIIIlII[0],IlIIIIIlII[1],IlIIIIIlII[2],
IlIIIIIlII[3])>=VERSION_VALUE(2,0,0,0)) 
                    {
                        
                        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,pint->GAdjPtr+16, 4, (BI_VOID*)&IIIIlIlllI);
                        IIIIlIlllI = ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
                        
                        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,pint->GAdjPtr+20+(IIIIlIlllI*28), 4, (BI_VOID*)&IIIIIIlIII);
                        IIIIIIlIII = ConvertDWORD((BI_UBYTE*)&IIIIIIlIII);
                        if(IIIIIIlIII==1) pint->GWidthPtr = pint->GAdjPtr+20+(
IIIIlIlllI*28)+4+(IIIIlIlllI*16);
                    }
#endif
                    break;
                case BI_MONO_WIDTH_TABLE_ID:
                    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,offset+IlIIIlIIll+llIIIIIIlI*12+16+8, 4, (BI_VOID*)&IIIIlIlllI);
                    IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
                    pint->MonoWidthPtr = offset+IIIIlIlllI;
                    
                    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,pint->MonoWidthPtr, 4, (BI_VOID*)&IIIIlIlllI);
                    IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
                    if((BI_UINT32)IIIIlIlllI!=BI_MONO_WIDTH_TABLE_ID) return 
BI_ERROR_GET_STROKE_WIDTH;
                    break;
                case BI_GLOBEL_TABLE_ID:
                    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,offset+IlIIIlIIll+llIIIIIIlI*12+16+8, 4, (BI_VOID*)&IIIIlIlllI);
                    IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
                    pint->GlobelPtr = offset+IIIIlIlllI;
                    
                    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->
Instance,pint->GlobelPtr, 4, (BI_VOID*)&IIIIlIlllI);
                    IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
                    if((BI_UINT32)IIIIlIlllI!=BI_GLOBEL_TABLE_ID) return 
BI_ERROR_GET_GLOBEL_TABLE;
                    break;
            }
        }
    }


    pint->flags=0;

    
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr  , 1, (BI_VOID*)&pint->MBF_Version_Major);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr+1, 1, (BI_VOID*)&pint->MBF_Version_Minor);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr+2, 1, (BI_VOID*)&pint->MBF_Version_Release);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr+3, 1, (BI_VOID*)&pint->MBF_Version_Build);

    if((pint->MBF_Version_Major != BI_MBF_VERSION_MAJOR) ||
       (pint->MBF_Version_Minor > BI_MBF_VERSION_MINOR))
        return BI_ERROR_MBF_VERSION_INCOMPATABLE;
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr+4, 4, (BI_VOID*)&pint->DisplayType);
    pint->DisplayType=ConvertDWORD((BI_UBYTE*)&pint->DisplayType);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr+8, 4, (BI_VOID*)&pint->GlyphType);
    pint->GlyphType=ConvertDWORD((BI_UBYTE*)&pint->GlyphType);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr+12, 4, (BI_VOID*)&pint->Most_Freq_Stroke);
    pint->Most_Freq_Stroke=ConvertDWORD((BI_UBYTE*)&pint->Most_Freq_Stroke);
#if BI_CODE_SYSTEM_SUPPORT
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr+16, 4, (BI_VOID*)&pint->Codepage);
    pint->Codepage=ConvertDWORD((BI_UBYTE*)&pint->Codepage);
#endif
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr+20,16, (BI_VOID*)&pint->FaceName);
    pint->FontDataPtr+=256;
    pint->FontDataPtr+=1024;
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr, 4, (BI_VOID*)&pint->MinSeqCode);
    pint->MinSeqCode=ConvertDWORD((BI_UBYTE*)&pint->MinSeqCode);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->FontDataPtr+4, 4, (BI_VOID*)&pint->MaxSeqCode);
    pint->MaxSeqCode=ConvertDWORD((BI_UBYTE*)&pint->MaxSeqCode);
    pint->SegmentOffset = offset+pint->FontDataPtr+8;
    
    if(pint->AdjDataPtr!=-1)
    {
        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
pint->AdjDataPtr, 4, (BI_VOID*)&pint->AdjustSizesCount);
        pint->AdjustSizesCount=ConvertDWORD((BI_UBYTE*)&pint->AdjustSizesCount);
        pint->AdjDataPtr+=4;
        for(IIIIlIlllI=0;IIIIlIlllI<pint->AdjustSizesCount*2;IIIIlIlllI+=2)
        {
            pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,
offset+pint->AdjDataPtr, 4, (BI_VOID*)&pint->AdjustSizes[IIIIlIlllI]);
            pint->AdjustSizes[IIIIlIlllI] = ConvertDWORD((BI_UBYTE*)&pint->
AdjustSizes[IIIIlIlllI]);
            pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,
offset+pint->AdjDataPtr+4, 4, (BI_VOID*)&pint->AdjustSizes[IIIIlIlllI+1]);
            pint->AdjustSizes[IIIIlIlllI+1] = ConvertDWORD((BI_UBYTE*)&pint->
AdjustSizes[IIIIlIlllI+1]);
            pint->AdjDataPtr+=8;
        }
        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
pint->AdjDataPtr, 4, (BI_VOID*)&pint->AdjMinSeqCode);
        pint->AdjMinSeqCode=ConvertDWORD((BI_UBYTE*)&pint->AdjMinSeqCode);
        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
pint->AdjDataPtr+4, 4, (BI_VOID*)&pint->AdjMaxSeqCode);
        pint->AdjMaxSeqCode=ConvertDWORD((BI_UBYTE*)&pint->AdjMaxSeqCode);
        pint->AdjSegmentOffset = offset+pint->AdjDataPtr+8;
    }else
        pint->AdjustSizesCount = 0;

    if(pint->FontMetricsPtr!=-1)
        pint->FontMetricsPtr += offset;
    pint->FontDataPtr += offset;
    if(pint->AdjDataPtr!=-1)
        pint->AdjDataPtr += offset;
#if BI_PROPORTIONAL_SUPPORT
    if(pint->MetDataPtr!=-1)
        pint->MetDataPtr += offset;
#endif

#if BI_EMBEDED_BMP_SUPPORT
    if(pint->RbmInstance.RbmDataOffset!=-1)
        pint->RbmInstance.RbmDataOffset += offset;
#if BI_MAPPING_TABLE_SUPPORT
    if(pint->RbmInstance.RbmDataOffset==-1)
    {
        if(pint->MapTableOffset!=-1)
            pint->MapTableOffset += offset;
    }
#endif
#else
#if BI_MAPPING_TABLE_SUPPORT
    if(pint->RbmDataOffset==-1)
    {
        if(pint->MapTableOffset!=-1)
            pint->MapTableOffset += offset;
    }else{
        if(pint->MapTableOffset!=-1)
            pint->MapTableOffset += offset+pint->RbmDataOffset;
    }
#endif
#endif


    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->GlyphDataPtr, 4, (BI_VOID*)&pint->Org_Height);
    pint->Org_Height = ConvertDWORD((BI_UBYTE*)&pint->Org_Height);
    pint->Org_Height = pint->Org_Height &0x7fffffff;
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+pint
->GlyphDataPtr+4, 4, (BI_VOID*)&pint->Org_Width);
    pint->Org_Width = ConvertDWORD((BI_UBYTE*)&pint->Org_Width);

    switch(pint->Org_Height)
    {
        case 2:  pint->BaseSize = 1; break;
        case 4:  pint->BaseSize = 2; break;
        case 8:  pint->BaseSize = 3; break;
        case 16: pint->BaseSize = 4; break;
        case 32: pint->BaseSize = 5; break;
        case 64: pint->BaseSize = 6; break;
        case 128:pint->BaseSize = 7; break;
        case 256:pint->BaseSize = 8; break;
    }

    if(pint->FontMetricsPtr!=-1)
    {
        
        Ar_BI_GetFontMetricsInternal(pint,&pint->FontMetrics);
    }else{
        pint->FontMetrics.MaxBoundingBox[0]=0;
        pint->FontMetrics.MaxBoundingBox[1]=0;
        pint->FontMetrics.MaxBoundingBox[2]=(BI_INT16)pint->Org_Width;
        pint->FontMetrics.MaxBoundingBox[3]=(BI_INT16)pint->Org_Height;
    }

    pint->Height = 20;
    pint->Width = 20;
    pint->AdjustFlag = 0;

    
    pint->glyph =(BI_BYTE*)(offset+pint->GlyphDataPtr+12);

    
    

#if BI_TRANSFORM_SUPPORT
    pint->matrix.xx = 0x400;
    pint->matrix.xy = 0;
    pint->matrix.yx = 0;
    pint->matrix.yy = 0x400;
#endif

#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    
    pint->Gray_Stroke_Width00_Mapping_Value = 15;
    pint->Gray_Stroke_Width01_Mapping_Value = 15;
    pint->Gray_Stroke_Width10_Mapping_Value = 15;
    pint->Gray_Stroke_Width11_Mapping_Value = 15;
#endif

    return 1;
}




BI_INT32 Ar_BI_GetExtTableOffset(PBI_InternalFormat pint,BI_INT32 offset,BI_BYTE
* Tag)
{
    BI_INT32 IIIIlIlllI,llIIIIIIlI=0;
    BI_INT32 llIIlllllll,llllllIllI;

    
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,offset+
HEAD_BI_TABLE_IDX_PTR, 4, (BI_VOID*)&IIIIlIlllI);
    IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
    if(IIIIlIlllI!=-1)
    {
        llllllIllI = offset + IIIIlIlllI;
        
        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,
llllllIllI, 4, (BI_VOID*)&IIIIlIlllI);
        IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
        if((BI_UINT32)IIIIlIlllI!=BI_TABLE_INDEX_ID) return -1;
        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,
llllllIllI+12, 4, (BI_VOID*)&llIIIIIIlI);
        llIIIIIIlI=ConvertDWORD((BI_UBYTE*)&llIIIIIIlI);
        llIIlllllll = Tag[0]+(Tag[1]<<8)+(Tag[2]<<16)+(Tag[3]<<24);
        
        while(llIIIIIIlI--)
        {
            pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,
llllllIllI+llIIIIIIlI*12+16, 4, (BI_VOID*)&IIIIlIlllI);
            IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
            if(llIIlllllll == IIIIlIlllI)
            {
                pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance
,llllllIllI+llIIIIIIlI*12+16+8, 4, (BI_VOID*)&IIIIlIlllI);
                IIIIlIlllI=ConvertDWORD((BI_UBYTE*)&IIIIlIlllI);
                return offset+IIIIlIlllI;
            }
        }    
    }
    return 0;
}


BI_VOID Ar_BI_Done(PTArVarGlobalAll pp)
{
    MFONT_UNUSED(pp);
    return;
}

#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
BI_INT16 Ar_BI_GetGrayAdj(PTArVarGlobalAll pp,BI_INT32 size,BI_INT16 *lIllIlIIll
,
                          BI_INT16 *boldw,BI_INT16 *FontType,BI_INT16 *
LetterSize,
                          BI_INT16 *GrayToMonoFlag,BI_INT16 *Width00,
                          BI_INT16 *Width01,BI_INT16 *Width10,BI_INT16 *Width11)
#else
BI_INT16 Ar_BI_GetGrayAdj(PTArVarGlobalAll pp,BI_INT32 size,BI_INT16 *lIllIlIIll
,
                          BI_INT16 *boldw,BI_INT16 *FontType,BI_INT16 *
LetterSize,
                          BI_INT16 *GrayToMonoFlag)
#endif
{
    BI_INT32 IlIIIlIIll = pp->BI_Internal->GAdjPtr;
    BI_INT32 llIIIIlIlI,lllllIIllI,llIIIllIII,lIlIllllll,IIIIlllIIII,lllIlIIIlIl
,lIIlIIlIIll,lllIIlIIlII,lIIllIllIll,lIlIlIIIlIl,IIlllIllIlI,lIIlllIIlIl,
llIIlIlllII;
    BIGetDataFunc lIlIIIIIIl = pp->GetDataFuncs->GetDataToBuffer;
    BI_VOID* IIIlIIlllI = pp->GetDataFuncs->Instance;

    
    *lIllIlIIll    = BI_GRAY_ADJ_DENSITY_DEFAULT;
    *boldw      = BI_GRAY_ADJ_DENSITY_DEFAULT;
    *FontType   = BI_GRAY_ADJ_FONT_TYPE_DEFAULT;
    *LetterSize = BI_GRAY_ADJ_LETTER_SIZE_DEFAULT;
    *GrayToMonoFlag = 0;
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    *Width00 = BI_GRAY_ADJ_WIDTH_DEFAULT;
    *Width01 = BI_GRAY_ADJ_WIDTH_DEFAULT;
    *Width10 = BI_GRAY_ADJ_WIDTH_DEFAULT;
    *Width11 = BI_GRAY_ADJ_WIDTH_DEFAULT;
#endif

    if(IlIIIlIIll==-1)
        return 0;
    
    lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+16, 4, (BI_VOID*)&llIIIIlIlI);
    llIIIIlIlI = ConvertDWORD((BI_UBYTE*)&llIIIIlIlI);
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    lllllIIllI = llIIIIlIlI;
#endif
    
    while(llIIIIlIlI--)
    {
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(llIIIIlIlI*28), 4, (BI_VOID*)&
llIIIllIII);
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(llIIIIlIlI*28)+4, 4, (BI_VOID*)&
lIlIllllll);
        llIIIllIII = ConvertDWORD((BI_UBYTE*)&llIIIllIII);
        lIlIllllll = ConvertDWORD((BI_UBYTE*)&lIlIllllll);
        if(!((size>=llIIIllIII)&&(size<=lIlIllllll))) continue;
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(llIIIIlIlI*28)+8, 4, (BI_VOID*)&
IIIIlllIIII);
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(llIIIIlIlI*28)+12, 4, (BI_VOID*)&
lllIlIIIlIl);
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(llIIIIlIlI*28)+16, 4, (BI_VOID*)&
lIIlIIlIIll);
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(llIIIIlIlI*28)+20, 4, (BI_VOID*)&
lllIIlIIlII);
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(llIIIIlIlI*28)+24, 4, (BI_VOID*)&
lIIllIllIll);
        *lIllIlIIll = (BI_INT16)ConvertDWORD((BI_UBYTE*)&IIIIlllIIII);
        *boldw   = (BI_INT16)ConvertDWORD((BI_UBYTE*)&lllIlIIIlIl);
        *FontType = (BI_INT16)ConvertDWORD((BI_UBYTE*)&lIIlIIlIIll);
        *LetterSize   = (BI_INT16)ConvertDWORD((BI_UBYTE*)&lllIIlIIlII);
        *GrayToMonoFlag = (BI_INT16)ConvertDWORD((BI_UBYTE*)&lIIllIllIll);
        break;
    }
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    
    if(pp->BI_Internal->GWidthPtr!=-1) 
    {
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(lllllIIllI*28)+(llIIIIlIlI*16)+4 , 
4, (BI_VOID*)&lIlIlIIIlIl);
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(lllllIIllI*28)+(llIIIIlIlI*16)+8 , 
4, (BI_VOID*)&IIlllIllIlI);
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(lllllIIllI*28)+(llIIIIlIlI*16)+12, 
4, (BI_VOID*)&lIIlllIIlIl);
        lIlIIIIIIl(IIIlIIlllI,IlIIIlIIll+20+(lllllIIllI*28)+(llIIIIlIlI*16)+16, 
4, (BI_VOID*)&llIIlIlllII);
        *Width00 = (BI_INT16)ConvertDWORD((BI_UBYTE*)&lIlIlIIIlIl);
        *Width01 = (BI_INT16)ConvertDWORD((BI_UBYTE*)&IIlllIllIlI);
        *Width10 = (BI_INT16)ConvertDWORD((BI_UBYTE*)&lIIlllIIlIl);
        *Width11 = (BI_INT16)ConvertDWORD((BI_UBYTE*)&llIIlIlllII);
    }
#endif    
    return 1;
}

#if BI_FOR_GRAYSCALE_WIDTH_CONTROL


BI_INT16 Ar_BI_GetGrayWidth(PTArVarGlobalAll pp,BI_UINT16 code,BI_BYTE* 
StrokeBuffer)
{
    BIGetDataFunc lIlIIIIIIl = pp->GetDataFuncs->GetDataToBuffer;
    BI_VOID* IIIlIIlllI = pp->GetDataFuncs->Instance;
    BI_INT32 lIIIllIlIl = pp->BI_Internal->GWidthPtr;
    BI_INT32 IlllIIlIII,IIIlIIlIll,IlllllIllI;
    BI_INT32 IIlIllIIll,lIllIIIIlI,IlIllIIlII,lIIlIIIlIl,IIllllllll,lIIlIIlllIl;
    BI_UBYTE llIlIlIlII;

    
    lIlIIIIIIl(IIIlIIlllI,lIIIllIlIl   , 4, (BI_VOID*)&IlIllIIlII);
    lIlIIIIIIl(IIIlIIlllI,lIIIllIlIl+4 , 4, (BI_VOID*)&lIllIIIIlI);
    lIlIIIIIIl(IIIlIIlllI,lIIIllIlIl+8 , 4, (BI_VOID*)&IIIlIIlIll);
    lIlIIIIIIl(IIIlIIlllI,lIIIllIlIl+12, 4, (BI_VOID*)&IlllllIllI);

    
    IlIllIIlII = (BI_INT32)ConvertDWORD((BI_UBYTE*)&IlIllIIlII);
    lIllIIIIlI = (BI_INT32)ConvertDWORD((BI_UBYTE*)&lIllIIIIlI);

    if((code<IlIllIIlII)||(code>lIllIIIIlI)) return 0; 

    
    IlllIIlIII = lIIIllIlIl+16;
    IIIlIIlIll = (BI_INT32)ConvertDWORD((BI_UBYTE*)&IIIlIIlIll)+lIIIllIlIl;
    IlllllIllI = (BI_INT32)ConvertDWORD((BI_UBYTE*)&IlllllIllI)+lIIIllIlIl;

    
    
    lIlIIIIIIl(IIIlIIlllI,IlllIIlIII+((code>>4)-(IlIllIIlII>>4))*4, 4, (BI_VOID*
)&lIIlIIIlIl);
    lIIlIIIlIl = (BI_INT32)ConvertDWORD((BI_UBYTE*)&lIIlIIIlIl);
    lIlIIIIIIl(IIIlIIlllI,IIIlIIlIll+code-IlIllIIlII, 1, (BI_VOID*)&llIlIlIlII);
    IIllllllll = lIIlIIIlIl+llIlIlIlII;

    
    lIlIIIIIIl(IIIlIIlllI,IlllIIlIII+(((code+1)>>4)-(IlIllIIlII>>4))*4, 4, (
BI_VOID*)&lIIlIIIlIl);
    lIIlIIIlIl = (BI_INT32)ConvertDWORD((BI_UBYTE*)&lIIlIIIlIl);
    lIlIIIIIIl(IIIlIIlllI,IIIlIIlIll+code+1-IlIllIIlII, 1, (BI_VOID*)&llIlIlIlII
);
    lIIlIIlllIl = lIIlIIIlIl+llIlIlIlII;

    
    IIlIllIIll = lIIlIIlllIl-IIllllllll;
    if(IIlIllIIll>BI_GRAY_ADJ_MAX_STROKE_BUFFER)
        return BI_ERROR_GRAY_ADJ_STROKE_BUFFER_OVERFLOW;

    
    lIlIIIIIIl(IIIlIIlllI,IlllllIllI+IIllllllll, IIlIllIIll, (BI_VOID*)
StrokeBuffer);

    return (BI_INT16)IIlIllIIll;
}
#endif

BI_INT16 Ar_BI_GetStrokeWidth(PTArVarGlobalAll pp,BI_INT32 IlIlIIlIII,BI_UINT32 
TableNo,BI_UINT32* V,BI_UINT32* H,BI_UINT32* S)
{
    BI_INT32  Offset,IlllIIllII,size,IIIIlIlllI;
    BI_UBYTE  IlIllIIIll;

    if(pp->BI_Internal->MonoWidthPtr==-1) 
    {
        Offset = pp->BI_Internal->FontDataPtr-1024+(IlIlIIlIII*4);
        pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,Offset  , 1
, (BI_VOID*)&IlIllIIIll);
        *V = (BI_UINT32)IlIllIIIll;
        pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,Offset+1, 1
, (BI_VOID*)&IlIllIIIll);
        *H = (BI_UINT32)IlIllIIIll;
        pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,Offset+2, 1
, (BI_VOID*)&IlIllIIIll);
        *S = (BI_UINT32)IlIllIIIll;
    }else{
        
        Offset = pp->BI_Internal->MonoWidthPtr+16+(TableNo-1)*12;
        pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,Offset+4  ,
 4, (BI_VOID*)&IlllIIllII);
        pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,Offset+8  ,
 4, (BI_VOID*)&Offset);
        IlllIIllII = (BI_INT32)ConvertDWORD((BI_UBYTE*)&IlllIIllII);
        Offset = (BI_INT32)ConvertDWORD((BI_UBYTE*)&Offset);
        Offset += pp->BI_Internal->MonoWidthPtr;
        
        *V = *H = *S = 1;
        for(IIIIlIlllI=0;IIIIlIlllI<IlllIIllII;IIIIlIlllI++)
        {
            pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,Offset
  , 4, (BI_VOID*)&size);
            size = (BI_INT32)ConvertDWORD((BI_UBYTE*)&size);
            if(IlIlIIlIII >= size){
                pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,
Offset+4, 4, (BI_VOID*)&size);
                size = (BI_INT32)ConvertDWORD((BI_UBYTE*)&size);
            }else{
                Offset+=20;
                if(IIIIlIlllI<IlllIIllII-1)
                    continue;
                else
                    return BI_ERROR_GET_STROKE_WIDTH;
            }
            if(IlIlIIlIII <= size)
            {
                pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,
Offset+ 8, 4, (BI_VOID*)&size);
                *V = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&size);
                pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,
Offset+12, 4, (BI_VOID*)&size);
                *H = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&size);
                pp->GetDataFuncs->GetDataToBuffer(pp->GetDataFuncs->Instance,
Offset+16, 4, (BI_VOID*)&size);
                *S = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&size);
                break;
            }else{
                Offset+=20;
                if(IIIIlIlllI<IlllIIllII-1)
                    continue;
                else
                    return BI_ERROR_GET_STROKE_WIDTH;
            }
        }
    }

    return 1;
}

BI_INT16 Ar_BI_SetSize(PTArVarGlobalAll pp,BI_INT16 IlIllllllI,BI_INT16 
llIlIlIlll)
{
    typedef struct{
        BI_INT16 Density;
        BI_INT16 lIIIIlIIII;
        BI_INT16 FontType;
        BI_INT16 LetterSize;
    } IlIllIIlIl;
    BI_INT16 GrayToMonoFlag;
    BI_INT16 IIIIlIlllI;
    IlIllIIlIl IIllIllIlI;
    BI_INT32    lIllllIIll;
    BI_UINT32   V,H,S;
#if BI_EMBEDED_BMP_SUPPORT
    struct  FONTTYPEFACE ftf;
#endif

    if(pp->BI_Internal->GrayLevel == 0)
    {
        if(IlIllllllI>BI_MAX_SIZE) return BI_ERROR_INVALID_SIZE_HEIGHT;
        pp->BI_Internal->Height = IlIllllllI;
        if(llIlIlIlll>BI_MAX_SIZE) return BI_ERROR_INVALID_SIZE_WIDTH;
        pp->BI_Internal->Width = llIlIlIlll;
    }else{
        if(IlIllllllI>BI_GRAYSCALE_MAX_SIZE) return BI_ERROR_INVALID_SIZE_HEIGHT
;
        pp->BI_Internal->Height = IlIllllllI;
        if(llIlIlIlll>BI_GRAYSCALE_MAX_SIZE) return BI_ERROR_INVALID_SIZE_WIDTH;
        pp->BI_Internal->Width = llIlIlIlll;
    }

#if BI_EMBEDED_BMP_SUPPORT
    pp->BI_Internal->RbmInstance.EmBmpFlag = 0;
    if(pp->BI_Internal->RbmInstance.RbmDataOffset!=-1)
    {
        pp->BI_Internal->RbmInstance.MfontGetDataFuncs = pp->GetDataFuncs;
        lIllllIIll = RbmpReset((char*)pp->BI_Internal->RbmInstance.RbmpInfo ,(
unsigned short)RbmpGetWorkBufferSize(),(BI_VOID*)&pp->BI_Internal->RbmInstance,
IllIIlIIlIl);
        if(lIllllIIll<0)
        {
            switch(lIllllIIll)
            {
                case ERROR_ENDIANMISMATCH: return BI_ERROR_RBM_ENDIANMISMATCH;
                case ERROR_WORKBUFFER: return 
BI_ERROR_RBM_INSUFFICIENT_WORKING_BUFFER;  
                default:
                    return (BI_INT16)lIllllIIll;
            }
        }
#if BI_CODE_SYSTEM_SUPPORT
        ftf.CodePage=(BI_INT16)pp->BI_Internal->Codepage;   
#endif
        if((IlIllllllI%2)&&(IlIllllllI>=9)&&(IlIllllllI<=17))
        {
            ftf.FontWidth=(BI_INT16)(llIlIlIlll-1);
            ftf.FontHeight=(BI_INT16)(IlIllllllI-1);
        }else{
            ftf.FontWidth=llIlIlIlll;
            ftf.FontHeight=IlIllllllI;
        }
        ftf.FontAttr=0;
        ftf.FontAttrValue=0;
        ftf.reserved=0;
        lIllllIIll = RbmpSetFont(ftf,(char*)pp->BI_Internal->RbmInstance.
RbmpInfo);
        if((lIllllIIll!=ERROR_NOFONT)&&(lIllllIIll!=ERROR_FONTSIZE))
        {
            pp->BI_Internal->RbmInstance.EmBmpFlag = 1;
        }
        if(pp->style_flag & BI_STYLE_ITALIC)
        {
            pp->BI_Internal->RbmInstance.EmBmpFlag = 0;
        }    
    }else{
#if BI_USE_C_LIB_MEMSET
        FILLZ(0, pp->BI_Internal->RbmInstance.RbmpInfo,RbmpGetWorkBufferSize());
#else
        BI_INT32 IIIIlIlllI;
        FILLZ(IIIIlIlllI, pp->BI_Internal->RbmInstance.RbmpInfo,
RbmpGetWorkBufferSize());
#endif
    }
#endif

    if(pp->style_flag & BI_STYLE_OUTLINE)
        pp->BI_Internal->GrayLevel = 1;

    pp->BI_Internal->flags &= ~BI_FONT_FLAG_BITMAP_1BIT_TO_8BIT;
    if(pp->BI_Internal->GrayLevel == 2)
    {
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
        Ar_BI_GetGrayAdj(pp,IlIllllllI>llIlIlIlll?IlIllllllI:llIlIlIlll,&
IIllIllIlI.Density,&IIllIllIlI.lIIIIlIIII,&IIllIllIlI.FontType,
                         &IIllIllIlI.LetterSize,&GrayToMonoFlag,
                         &pp->BI_Internal->Gray_Stroke_Width00_Mapping_Value,
                         &pp->BI_Internal->Gray_Stroke_Width01_Mapping_Value,
                         &pp->BI_Internal->Gray_Stroke_Width10_Mapping_Value,
                         &pp->BI_Internal->Gray_Stroke_Width11_Mapping_Value);
#else
        Ar_BI_GetGrayAdj(pp,IlIllllllI>llIlIlIlll?IlIllllllI:llIlIlIlll,&
IIllIllIlI.Density,&IIllIllIlI.lIIIIlIIII,&IIllIllIlI.FontType,
                         &IIllIllIlI.LetterSize,&GrayToMonoFlag);
#endif
        if(pp->style_flag & BI_STYLE_BOLD)
        {
            IIllIllIlI.lIIIIlIIII = (IIllIllIlI.lIIIIlIIII*5)/4;
        }

        if(GrayToMonoFlag
#if BI_EMBEDED_BMP_SUPPORT
           &&(!pp->BI_Internal->RbmInstance.EmBmpFlag)
#endif           
        )
        {
            pp->BI_Internal->flags |= BI_FONT_FLAG_BITMAP_1BIT_TO_8BIT;
            pp->BI_Internal->GrayLevel = -1;
        }
    }

    
    if(pp->BI_Internal->GrayLevel == 2)
    {
        pp->BI_Internal->raster_func = bi_gray_raster;

#if BI_EMBEDED_BMP_SUPPORT
#ifdef lIllIlIIlIl
#else
        pp->BI_Internal->RbmInstance.EmBmpFlag = 0;
#endif
#endif
    }else{
        pp->BI_Internal->raster_func = bi_mono_raster;
        if(pp->BI_Internal->option_flags & BI_OPTION_FLAG_MONO_ODD_USE_EVEN_SIZE
)
        {
            if(IlIllllllI%2)
                pp->BI_Internal->Height = IlIllllllI-1;
            if(llIlIlIlll%2)
                pp->BI_Internal->Width = llIlIlIlll-1;
        }
    }
    pp->BI_Internal->raster_func.raster_new(pp->BI_Internal->RasterWorkBuf,(
BI_Raster*)&pp->BI_Internal->raster);
    if(pp->BI_Internal->GrayLevel == 2)
        pp->BI_Internal->raster_func.raster_set_mode((BI_Raster*)pp->BI_Internal
->raster,0,(BI_VOID*)&IIllIllIlI); 

    
    pp->BI_Internal->AdjustFlag = 0;
    for(IIIIlIlllI=0;IIIIlIlllI<pp->BI_Internal->AdjustSizesCount*2;IIIIlIlllI+=
(BI_INT16)2)
    {
        if(pp->BI_Internal->GrayLevel == 2)
        {
            if((pp->BI_Internal->AdjustSizes[IIIIlIlllI]==pp->BI_Internal->
Height+128)&&(pp->BI_Internal->AdjustSizes[IIIIlIlllI+1]==pp->BI_Internal->Width
+128))
            {
                pp->BI_Internal->AdjustFlag = 1;
                break;
            }
        }else{
            if((pp->BI_Internal->AdjustSizes[IIIIlIlllI]==pp->BI_Internal->
Height)&&(pp->BI_Internal->AdjustSizes[IIIIlIlllI+1]==pp->BI_Internal->Width))
            {
                pp->BI_Internal->AdjustFlag = 1;
                break;
            }
        }
    }
    if(pp->style_flag & BI_STYLE_ITALIC)
        pp->BI_Internal->AdjustFlag = 0;

#if BI_TRANSFORM_SUPPORT
    if(pp->style_flag & BI_STYLE_ITALIC)
    {
        pp->BI_Internal->matrix.xy = -265;
    }else{
        pp->BI_Internal->matrix.xy = 0;
    }
    if ( ( pp->BI_Internal->matrix.xy | pp->BI_Internal->matrix.yx ) ||
           pp->BI_Internal->matrix.xx != 0x400L || pp->BI_Internal->matrix.yy !=
 0x400L   )
    {
        
        pp->BI_Internal->AdjustFlag = 0;
#if BI_EMBEDED_BMP_SUPPORT
        pp->BI_Internal->RbmInstance.EmBmpFlag = 0;
#endif        
    }
#endif

    if(pp->BI_Internal->Height == pp->BI_Internal->Width)
    {
        lIllllIIll = Ar_BI_GetStrokeWidth(pp,pp->BI_Internal->Height,1,&V,&H,&S)
;
        if(lIllllIIll < 0) return (BI_INT16)lIllllIIll;
        pp->BI_Internal->BoldV = (BI_UBYTE)V;
        pp->BI_Internal->BoldH = (BI_UBYTE)H;
        pp->BI_Internal->BoldS = (BI_UBYTE)S;
    }else{
        lIllllIIll = Ar_BI_GetStrokeWidth(pp,pp->BI_Internal->Height,1,&V,&H,&S)
;
        if(lIllllIIll < 0) return (BI_INT16)lIllllIIll;
        pp->BI_Internal->BoldV = (BI_UBYTE)V;
        lIllllIIll = Ar_BI_GetStrokeWidth(pp,pp->BI_Internal->Width,1,&V,&H,&S);
        if(lIllllIIll < 0) return (BI_INT16)lIllllIIll;
        pp->BI_Internal->BoldH = (BI_UBYTE)H;
        pp->BI_Internal->BoldS = (BI_UBYTE)S;
    }

    if(pp->style_flag & BI_STYLE_BOLD)
    {
        pp->BI_Internal->NoEmboldenFlag = 0;
        pp->BI_Internal->RegularBoldV = pp->BI_Internal->BoldV;
        pp->BI_Internal->RegularBoldH = pp->BI_Internal->BoldH;
        pp->BI_Internal->RegularBoldS = pp->BI_Internal->BoldS;
        if(pp->BI_Internal->Height == pp->BI_Internal->Width)
        {
            lIllllIIll = Ar_BI_GetStrokeWidth(pp,pp->BI_Internal->Height,4,&V,&H
,&S);
            if(lIllllIIll < 0) return (BI_INT16)lIllllIIll;
            pp->BI_Internal->BoldV = (BI_UBYTE)V;
            pp->BI_Internal->BoldH = (BI_UBYTE)H;
            pp->BI_Internal->BoldS = (BI_UBYTE)S;
        }else{
            lIllllIIll = Ar_BI_GetStrokeWidth(pp,pp->BI_Internal->Height,4,&V,&H
,&S);
            if(lIllllIIll < 0) return (BI_INT16)lIllllIIll;
            pp->BI_Internal->BoldV = (BI_UBYTE)V;
            lIllllIIll = Ar_BI_GetStrokeWidth(pp,pp->BI_Internal->Width,4,&V,&H,
&S);
            if(lIllllIIll < 0) return (BI_INT16)lIllllIIll;
            pp->BI_Internal->BoldH = (BI_UBYTE)H;
            pp->BI_Internal->BoldS = (BI_UBYTE)S;
        }
    }

    
    return 0;
}




BI_INT16 Ar_BI_CheckGlyph(PTArVarGlobalAll pp,BI_INT32 code)
{
    register BI_UINT32  Offset;
    BI_UINT16 IIIlIllIll;
#if BI_EMBEDED_BMP_SUPPORT
    struct  FONTMETRICS fm0;
#endif

#if BI_EMBEDED_BMP_SUPPORT
    
    if(pp->BI_Internal->RbmInstance.EmBmpFlag)
    {
        if(RbmpGetFont((BI_INT16)pp->BI_Internal->RbmInstance.CodeType ,(
BI_INT16)code ,(char*)pp->BI_Internal->RasterWorkBuf ,
           &fm0, (char*)pp->BI_Internal->RbmInstance.RbmpInfo)==SUCCESS_GETFONT)
  
        {
            return 1; 
        }else
            return 0; 
        }
#endif

    
    if((code < pp->BI_Internal->MinSeqCode)||(code > pp->BI_Internal->MaxSeqCode
)) return 0; 

    
    Offset = ((code-pp->BI_Internal->MinSeqCode)*2) + pp->BI_Internal->
FontDataPtr + BI_FONT_DATA_HEADER_SIZE;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,Offset, 2, (BI_VOID*)&IIIlIllIll);
    IIIlIllIll=ConvertWORD((BI_UBYTE*)&IIIlIllIll);
    if(IIIlIllIll == 0xffff) return 0; 

    return 1;
}

void llllIIlllll(BI_UBYTE* IlllIIlIlll,BI_UBYTE* IIllIIIlll,BI_INT16 IIIlIIIIIl,
BI_INT16 IlIIIIlIII,BI_INT16 pitch,BI_INT16 IIIIllIIIl,BI_INT16 lllIllIIII,
BI_INT16 IlIllllllI,BI_INT16 llIlIlIlll,BI_INT16 llIlIllIlIl,BI_INT16 lIIIIlIIII
)
{
    BI_INT16 IIIIlIlllI,lIIlIIIlll,lIlllIlIIl,IIIllllIll;
    
    for(IIIIlIlllI=0;IIIIlIlllI<IlIllllllI;IIIIlIlllI++){
        if(IIIIlIlllI+lllIllIIII>=IIIlIIIIIl) continue;
        for(lIIlIIIlll=0;lIIlIIIlll<llIlIlIlll;lIIlIIIlll++){
            if(lIIlIIIlll+IIIIllIIIl>=IlIIIIlIII) continue;
            if(IlllIIlIlll[IIIIlIlllI * llIlIllIlIl + (((lIIlIIIlll+1+7)>>3)-1)]
 & (1<<(7-((lIIlIIIlll)%8))))
            {
                 *(IIllIIIlll+(lIIlIIIlll+IIIIllIIIl)+((IIIIlIlllI+lllIllIIII)*
pitch))=(BI_UBYTE)255;

                 for(IIIllllIll=0;IIIllllIll<=lIIIIlIIII;IIIllllIll++)
                 {
                     if(IIIIlIlllI+IIIllllIll+lllIllIIII<IIIlIIIIIl)
                     {
                         for(lIlllIlIIl=0;lIlllIlIIl<=lIIIIlIIII;lIlllIlIIl++)
                         {
                             if(lIIlIIIlll+lIlllIlIIl+IIIIllIIIl<IlIIIIlIII)
                                 *(IIllIIIlll+(lIIlIIIlll+IIIIllIIIl)+((
IIIIlIlllI+lllIllIIII+IIIllllIll)*pitch)+lIlllIlIIl)=(BI_UBYTE)255;
                             if(lIIlIIIlll-lIlllIlIIl+IIIIllIIIl>=0)
                                 *(IIllIIIlll+(lIIlIIIlll+IIIIllIIIl)+((
IIIIlIlllI+lllIllIIII+IIIllllIll)*pitch)-lIlllIlIIl)=(BI_UBYTE)255;
                         }
                     }
                     if(IIIIlIlllI-IIIllllIll+lllIllIIII>=0)
                     {
                         for(lIlllIlIIl=0;lIlllIlIIl<=lIIIIlIIII;lIlllIlIIl++)
                         {
                             if(lIIlIIIlll+lIlllIlIIl+IIIIllIIIl<IlIIIIlIII)
                                 *(IIllIIIlll+(lIIlIIIlll+IIIIllIIIl)+((
IIIIlIlllI+lllIllIIII-IIIllllIll)*pitch)+lIlllIlIIl)=(BI_UBYTE)255;
                             if(lIIlIIIlll-lIlllIlIIl+IIIIllIIIl>=0)
                                 *(IIllIIIlll+(lIIlIIIlll+IIIIllIIIl)+((
IIIIlIlllI+lllIllIIII-IIIllllIll)*pitch)-lIlllIlIIl)=(BI_UBYTE)255;
                         }
                     }
                 }

            }
        }
    }
    
    for(IIIIlIlllI=0;IIIIlIlllI<IlIllllllI;IIIIlIlllI++){
        if(IIIIlIlllI+lllIllIIII>=IIIlIIIIIl) continue;
        for(lIIlIIIlll=0;lIIlIIIlll<llIlIlIlll;lIIlIIIlll++){
            if(lIIlIIIlll+IIIIllIIIl>=IlIIIIlIII) continue;
            if(IlllIIlIlll[IIIIlIlllI * llIlIllIlIl + (((lIIlIIIlll+1+7)>>3)-1)]
 & (1<<(7-((lIIlIIIlll)%8))))
            {
                 *(IIllIIIlll+(lIIlIIIlll+IIIIllIIIl)+((IIIIlIlllI+lllIllIIII)*
pitch))=(BI_UBYTE)1;
            }
        }
    }

}

BI_INT16 lIlllIIlIII(PTArVarGlobalAll pp,BI_UBYTE* lIIlIIlIll,BI_INT16 W,
BI_INT16 H)
{
    BI_INT16 error = 1;
    BI_INT16 x,y,lIlIlIIIlI,lIlIIIIIll,lIlIIlIlIl,P;
    BI_UBYTE* IIIlIlllIl = (BI_UBYTE*)pp->bitmap;

    lIlIIIIIll = pp->BuffHeight;
    lIlIIlIlIl = pp->BuffWidth;
    x = pp->BI_Internal->OffsetX;
    y = pp->BI_Internal->OffsetY;
    lIlIlIIIlI = pp->pitch;
    P = (BI_INT16)((W+7)>>3);
    x = (BI_INT16)(x+pp->style_outline_width);
    y = (BI_INT16)(y+pp->style_outline_width);
    llllIIlllll(lIIlIIlIll,IIIlIlllIl,lIlIIIIIll,lIlIIlIlIl,lIlIlIIIlI,
                      x,y,H,W,P,(BI_INT16)pp->style_outline_width);
    if(pp->BI_Internal->advx!=0)
        pp->BI_Internal->advx+=pp->style_outline_width*2;

    return error;
}


BI_INT16 lllllIlIIIl(PTArVarGlobalAll pp)
{
    BI_INT16 error = 1;
    BI_INT16 x,y,IIIIllIIIl,lllIllIIII,lIlIlIIIlI,lIlIIIIIll,lIlIIlIlIl,W,H,P,
lIIlIlIllI;
    BI_UBYTE* IIIlIlllIl = (BI_UBYTE*)pp->bitmap;
    BI_UBYTE* lIIlIIlIll;
    if((pp->style_flag & BI_STYLE_OUTLINE))
    {
        lIlIIIIIll = pp->BuffHeight;
        lIlIIlIlIl = pp->BuffWidth;
        x = IIIIllIIIl = pp->BI_Internal->OffsetX;
        y = lllIllIIII = pp->BI_Internal->OffsetY;
        lIlIlIIIlI = pp->pitch;
        H = (BI_INT16)(pp->BI_Internal->Height+pp->style_outline_width*2);
        W = (BI_INT16)(pp->BI_Internal->Width+pp->style_outline_width*2);
        P = (BI_INT16)((W+7)>>3);
        lIIlIlIllI = (BI_INT16)pp->BI_Internal->CoordMode;
        pp->BuffHeight = H;
        pp->BuffWidth = W;
        pp->BI_Internal->CoordMode = 0;
        pp->BI_Internal->OffsetX = 0;
        pp->BI_Internal->OffsetY = 0;
        pp->pitch = P;
        lIIlIIlIll = (BI_UBYTE*)(pp->WorkBuffer+pp->WorkBufferLength-H*P);
#if BI_USE_C_LIB_MEMSET
        FILLZ(0, lIIlIIlIll, H*P);
#else
        BI_INT32 IIIIlIlllI;
        FILLZ(IIIIlIlllI, lIIlIIlIll, H*P);
#endif
        pp->bitmap = (BI_BYTE*)lIIlIIlIll;
        pp->ClearRasterFlag = 0;
        error = DrawCharB(pp);
        if(lIIlIlIllI==1)
        {
            x -= (BI_INT16)pp->BI_Internal->orgx;
            y -= (BI_INT16)pp->BI_Internal->orgy;
        }
        x = (BI_INT16)(x+pp->style_outline_width);
        y = (BI_INT16)(y+pp->style_outline_width);
        llllIIlllll(lIIlIIlIll,IIIlIlllIl,lIlIIIIIll,lIlIIlIlIl,lIlIlIIIlI,
                          x,y,H,W,P,(BI_INT16)pp->style_outline_width);
        pp->bitmap = (BI_BYTE*)IIIlIlllIl;
        pp->BuffHeight = lIlIIIIIll;
        pp->BuffWidth = lIlIIlIlIl;
        pp->BI_Internal->CoordMode = lIIlIlIllI;
        pp->BI_Internal->OffsetX = IIIIllIIIl;
        pp->BI_Internal->OffsetY = lllIllIIII;
        pp->pitch = lIlIlIIIlI;
        if(pp->BI_Internal->advx!=0)
            pp->BI_Internal->advx+=pp->style_outline_width*2;
    }else{
        pp->ClearRasterFlag = 0;
        error = DrawCharB(pp);
    }

    return error;
}

#if BI_BITMAP_EMBOLDEN_SUPPORT
BI_INT16 IllIIlIIlII(PTArVarGlobalAll pp)
{
    BI_INT16 error = 1;
    BI_INT16 IIIIllIIIl,lllIllIIII,lIlIlIIIlI,lIlIIIIIll,lIlIIlIlIl,W,H,P,
lIIlIlIllI,IIIIlIlllI,lIIlIIIlll;
    BI_UBYTE* IIIlIlllIl = (BI_UBYTE*)pp->bitmap;
    BI_UBYTE* lIIlIIlIll;
    BI_UINT16 s;
    BI_UBYTE llIlllIIlIl,llIlIIllllI,IIIIIlllIll;
    
    {
        lIlIIIIIll = pp->BuffHeight;
        lIlIIlIlIl = pp->BuffWidth;
        IIIIllIIIl = pp->BI_Internal->OffsetX;
        lllIllIIII = pp->BI_Internal->OffsetY;
        lIlIlIIIlI = pp->pitch;
        H = (BI_INT16)(pp->BI_Internal->Height+1); 
        W = (BI_INT16)(pp->BI_Internal->Width+1);  
        P = (BI_INT16)((W+7)>>3);
        lIIlIlIllI = (BI_INT16)pp->BI_Internal->CoordMode;
        pp->BuffHeight = H;
        pp->BuffWidth = W;
        pp->BI_Internal->CoordMode = 0;
        pp->BI_Internal->OffsetX = 0;
        pp->BI_Internal->OffsetY = 0;
        pp->pitch = P;
        lIIlIIlIll = (BI_UBYTE*)(pp->WorkBuffer+pp->WorkBufferLength-H*P);
#if BI_USE_C_LIB_MEMSET
        FILLZ(0, lIIlIIlIll, H*P);
#else
        BI_INT32 IIIIlIlllI;
        FILLZ(IIIIlIlllI, lIIlIIlIll, H*P);
#endif
        pp->bitmap = (BI_BYTE*)lIIlIIlIll;
        pp->ClearRasterFlag = 0;
        llIlllIIlIl = pp->BI_Internal->BoldV;
        llIlIIllllI = pp->BI_Internal->BoldH;
        IIIIIlllIll = pp->BI_Internal->BoldS;
        pp->BI_Internal->BoldV = pp->BI_Internal->RegularBoldV;
        pp->BI_Internal->BoldH = pp->BI_Internal->RegularBoldH;
        pp->BI_Internal->BoldS = pp->BI_Internal->RegularBoldS;
        error = DrawCharB(pp);
        if(lIIlIlIllI==1)
        {
            IIIIllIIIl -= (BI_INT16)pp->BI_Internal->orgx;
            lllIllIIII -= (BI_INT16)pp->BI_Internal->orgy;
        }

        
        {
            BI_INT16 IIIIllIllI = (BI_INT16)pp->pitch;
            BI_BYTE* IIIIIIIIII = pp->bitmap;
            for(IIIIlIlllI=0;IIIIlIlllI<pp->BuffHeight;IIIIlIlllI++)
            {
                lIIlIIIlll=0;
                while(lIIlIIIlll<pp->BuffWidth-1)
                {

                    if(!(IIIIIIIIII[IIIIlIlllI*IIIIllIllI+(((lIIlIIIlll+8)>>3)-1
)] & (1<<(7-(lIIlIIIlll%8))))) { lIIlIIIlll++; continue;}
                    if(lIIlIIIlll<pp->BuffWidth-2)
                    {
                        if((IIIIIIIIII[IIIIlIlllI*IIIIllIllI+(((lIIlIIIlll+9)>>3
)-1)] & (1<<(7-((lIIlIIIlll+1)%8))))) { lIIlIIIlll++; continue;}
                        if(lIIlIIIlll<pp->BuffWidth-3)
                        { if((IIIIIIIIII[IIIIlIlllI*IIIIllIllI+(((lIIlIIIlll+10)
>>3)-1)] & (1<<(7-((lIIlIIIlll+2)%8))))) { lIIlIIIlll=(BI_INT16)(lIIlIIIlll+2); 
continue;} }
                        IIIIIIIIII[IIIIlIlllI*IIIIllIllI+(((lIIlIIIlll+9)>>3)-1)
] |= (BI_BYTE)(1<<(7-((lIIlIIIlll+1)%8))); lIIlIIIlll=(BI_INT16)(lIIlIIIlll+2);
                    }else{ break; }
                }
            }
        }

        
        {
            for(IIIIlIlllI=0;IIIIlIlllI<pp->BuffHeight;IIIIlIlllI++)
            {
                if(((lllIllIIII+IIIIlIlllI)>=lIlIIIIIll)||((lllIllIIII+
IIIIlIlllI)<0)) continue; 
                for(lIIlIIIlll=0;lIIlIIIlll<pp->pitch;lIIlIIIlll++)
                {
                    s = (BI_UBYTE)pp->bitmap[IIIIlIlllI*pp->pitch+lIIlIIIlll];
                    if(s!=0)
                    {
                        if(IIIIllIIIl<0){
                         #if 0
                            if(!((((-IIIIllIIIl>>3)+lIIlIIIlll)>=(lIlIIlIlIl>>3)
)||(((-IIIIllIIIl>>3)+lIIlIIIlll)<0)))
                                IIIlIlllIl[(lllIllIIII+IIIIlIlllI)*lIlIlIIIlI+(-
IIIIllIIIl>>3)+lIIlIIIlll-1] |= (BI_BYTE)((s>>(8-(-IIIIllIIIl%8)))&0x00ff);
                            if(-IIIIllIIIl%8)
                            {
                                if(!((((-IIIIllIIIl>>3)+lIIlIIIlll+1)>=(
lIlIIlIlIl>>3))||(((-IIIIllIIIl>>3)+lIIlIIIlll+1)<0)))
                                    IIIlIlllIl[((lllIllIIII+IIIIlIlllI)*
lIlIlIIIlI)+(-IIIIllIIIl>>3)+lIIlIIIlll] |= (BI_BYTE)(((s<<((-IIIIllIIIl%8)))&(
0xff<<((-IIIIllIIIl%8))))&0x00ff);
                            }
                         #else
                            if(!((((-IIIIllIIIl>>3)+lIIlIIIlll)>=(lIlIIlIlIl>>3)
)||(((-IIIIllIIIl>>3)+lIIlIIIlll)<0)))
                                if((-IIIIllIIIl%8)==0)
                                    IIIlIlllIl[(lllIllIIII+IIIIlIlllI)*
lIlIlIIIlI-(-IIIIllIIIl>>3)+lIIlIIIlll] |= (BI_BYTE)s;
                                else
                                    IIIlIlllIl[(lllIllIIII+IIIIlIlllI)*
lIlIlIIIlI-(-IIIIllIIIl>>3)+lIIlIIIlll-1] |= (BI_BYTE)((s>>(8-(-IIIIllIIIl%8)))&
0x00ff);
                            if(-IIIIllIIIl%8)
                            {
                                if(!((((-IIIIllIIIl>>3)+lIIlIIIlll+1)>=(
lIlIIlIlIl>>3))||(((-IIIIllIIIl>>3)+lIIlIIIlll+1)<0)))
                                    IIIlIlllIl[((lllIllIIII+IIIIlIlllI)*
lIlIlIIIlI)-(-IIIIllIIIl>>3)+lIIlIIIlll] |= (BI_BYTE)(((s<<((-IIIIllIIIl%8)))&(
0xff<<((-IIIIllIIIl%8))))&0x00ff);
                            }
                         #endif
                        }else{
                            if(!((((IIIIllIIIl>>3)+lIIlIIIlll)>=(lIlIIlIlIl>>3))
||(((IIIIllIIIl>>3)+lIIlIIIlll)<0)))
                                IIIlIlllIl[(lllIllIIII+IIIIlIlllI)*lIlIlIIIlI+(
IIIIllIIIl>>3)+lIIlIIIlll] |= (BI_BYTE)((s>>(IIIIllIIIl%8))&0x00ff);
                            if(IIIIllIIIl%8)
                            {
                                if(!((((IIIIllIIIl>>3)+lIIlIIIlll+1)>=(
lIlIIlIlIl>>3))||(((IIIIllIIIl>>3)+lIIlIIIlll+1)<0)))
                                    IIIlIlllIl[((lllIllIIII+IIIIlIlllI)*
lIlIlIIIlI)+(IIIIllIIIl>>3)+lIIlIIIlll+1] |= (BI_BYTE)(((s<<(8-(IIIIllIIIl%8)))&
(0xff<<(8-(IIIIllIIIl%8))))&0x00ff);
                            }
                        }
                    }
                }
            }
        }

        pp->bitmap = (BI_BYTE*)IIIlIlllIl;
        pp->BuffHeight = lIlIIIIIll;
        pp->BuffWidth = lIlIIlIlIl;
        pp->BI_Internal->CoordMode = lIIlIlIllI;
        pp->BI_Internal->OffsetX = IIIIllIIIl;
        pp->BI_Internal->OffsetY = lllIllIIII;
        pp->pitch = lIlIlIIIlI;
        pp->BI_Internal->BoldV = llIlllIIlIl;
        pp->BI_Internal->BoldH = llIlIIllllI;
        pp->BI_Internal->BoldS = IIIIIlllIll;
        
    }

    return error;
}
#endif





BI_INT16 Ar_BI_GetFont(PTArVarGlobalAll pp,BI_INT32 code)
{
    BI_UINT32  Offset;
    BI_INT32 IIIllllIIl;
    BI_UINT16 IIIlIllIll,IIIIIIlIIl;
    BI_UINT32  llIllIlllI,IIIIIIIIll;
    BI_UBYTE  IlIIIIIIIl;
    BI_UINT32 IIIlIIlIIl;
    
#if BI_EMBEDED_BMP_SUPPORT
    struct  FONTMETRICS fm0;
    BI_BYTE* lIIIlllllI;
    BI_UINT16 s;
    BI_INT16  IIIIlIlllI, lIIlIIIlll;
    BI_INT16 IllIIIllll = (BI_INT16)((pp->BI_Internal->Width+7)>>3);
    BI_INT16 IIIIllIIIl,lllIllIIII;
    #ifdef lIllIlIIlIl
        BI_INT32 lllllIllll,IIlIIIlIIl;
    #endif
#endif
    BI_INT16 error = 1;
#ifdef BI_FOR_PROBLEM_FILE_ACCESS
    BI_UBYTE* llIIIllllI = pp->FileAccessBuffer;
    BI_INT32 lIlIIIlIlI;
#endif



#if BI_EMBEDED_BMP_SUPPORT
    
    if(pp->BI_Internal->RbmInstance.EmBmpFlag)
    {
        
        lIIIlllllI = pp->BI_Internal->RasterWorkBuf;
        if(RbmpGetFont((BI_INT16)pp->BI_Internal->RbmInstance.CodeType,
           (BI_INT16)code, (char*)lIIIlllllI,
           &fm0, (char*)pp->BI_Internal->RbmInstance.RbmpInfo)==SUCCESS_GETFONT)
  
        {
#if BI_BITMAP_EMBOLDEN_SUPPORT
            if((pp->style_flag&BI_STYLE_BOLD)&&(!pp->BI_Internal->NoEmboldenFlag
))
            {
                BI_INT16 IIIIllIllI = (BI_INT16)((fm0.outBufWidth+7)>>3);

                
                fm0.horiAdvance++;

                for(IIIIlIlllI=0;IIIIlIlllI<fm0.outBufHeight;IIIIlIlllI++)
                {
                    lIIlIIIlll=0;
                    while(lIIlIIIlll<fm0.outBufWidth-1)
                    {
                        if(!(lIIIlllllI[IIIIlIlllI*IIIIllIllI+(((lIIlIIIlll+8)>>
3)-1)] & (1<<(7-(lIIlIIIlll%8))))) { lIIlIIIlll++; continue;}
                        if(lIIlIIIlll<fm0.outBufWidth-2)
                        {
                            if((lIIIlllllI[IIIIlIlllI*IIIIllIllI+(((lIIlIIIlll+9
)>>3)-1)] & (1<<(7-((lIIlIIIlll+1)%8))))) { lIIlIIIlll++; continue;}
                            if(lIIlIIIlll<fm0.outBufWidth-3)
                            { if((lIIIlllllI[IIIIlIlllI*IIIIllIllI+(((lIIlIIIlll
+10)>>3)-1)] & (1<<(7-((lIIlIIIlll+2)%8))))) { lIIlIIIlll=(BI_INT16)(lIIlIIIlll+
2); continue;} }
                            lIIIlllllI[IIIIlIlllI*IIIIllIllI+(((lIIlIIIlll+9)>>3
)-1)] |= (BI_BYTE)(1<<(7-((lIIlIIIlll+1)%8))); lIIlIIIlll=(BI_INT16)(lIIlIIIlll+
2);
                        }else{ break; }
                    }
                }

                
            }
#endif

#if BI_PROPORTIONAL_SUPPORT
            pp->BI_Internal->orgx = -fm0.OriginX;
            pp->BI_Internal->advx = fm0.horiAdvance;
            pp->BI_Internal->orgy = (pp->BI_Internal->FontMetrics.Ascender*pp->
BI_Internal->Height+128)>>8;
#endif            
            
            if((pp->BI_Internal->OffsetX!=0)||(pp->BI_Internal->OffsetY!=0))
            {
                pp->BI_Internal->OffsetX = (BI_INT16)(pp->BI_Internal->OffsetX -
 pp->BI_Internal->orgx);
                pp->BI_Internal->OffsetY = (BI_INT16)(pp->BI_Internal->OffsetY -
 pp->BI_Internal->orgy);
            }

            
            if((pp->style_flag & BI_STYLE_OUTLINE))
            {
                
                lIlllIIlIII(pp,(BI_UBYTE*)lIIIlllllI,fm0.outBufWidth,fm0.
outBufHeight);
                return 1; 
            }


#ifdef lIllIlIIlIl

    if(pp->BI_Internal->GrayLevel == 2)
    {
            IIIIllIIIl = pp->BI_Internal->OffsetX;
            lllIllIIII = pp->BI_Internal->OffsetY;

            if ((pp->BI_Internal->Height&1)&&(pp->BI_Internal->Height<=17)&&(pp
->BI_Internal->Height>=9))
              Offset=1;
            else
              Offset=0;
            for(IIIIlIlllI=0;(BI_INT32)IIIIlIlllI<pp->BI_Internal->Height-(
BI_INT32)Offset;IIIIlIlllI++)
            {
              if(((lllIllIIII+IIIIlIlllI)>=pp->BuffHeight)||((lllIllIIII+
IIIIlIlllI)<0)) continue; 
              if (pp->BI_Internal->Height==17)
              {
                for(lIIlIIIlll=0;lIIlIIIlll<IllIIIllll-1;lIIlIIIlll++)
                {
                    s = (BI_UBYTE)lIIIlllllI[IIIIlIlllI*(IllIIIllll-1)+
lIIlIIIlll];
                    IIlIIIlIIl=0x80;
                    for (lllllIllll=0;lllllIllll<8;lllllIllll++)
                    {
                      if(((IIIIllIIIl+lIIlIIIlll*8+lllllIllll)>=pp->BuffWidth)||
((IIIIllIIIl+lIIlIIIlll*8+lllllIllll)<0)) continue; 
                      if ((s&(IIlIIIlIIl>>lllllIllll))==0){
                         
                      }else
                        pp->bitmap[(lllIllIIII+IIIIlIlllI)*pp->pitch+(IIIIllIIIl
)+lIIlIIIlll*8+lllllIllll]=(BI_BYTE)(BI_UBYTE)0xff;
                    }
                }


              }
              else
              {
                for(lIIlIIIlll=0;lIIlIIIlll<IllIIIllll-1;lIIlIIIlll++)
                {
                    if(((lllIllIIII+IIIIlIlllI)>=pp->BuffHeight)||((lllIllIIII+
IIIIlIlllI)<0)) continue; 
                    s = (BI_UBYTE)lIIIlllllI[IIIIlIlllI*IllIIIllll+lIIlIIIlll];
                    IIlIIIlIIl=0x80;
                    for (lllllIllll=0;lllllIllll<8;lllllIllll++)
                    {
                      if(((IIIIllIIIl+lIIlIIIlll*8+lllllIllll)>=pp->BuffWidth)||
((IIIIllIIIl+lIIlIIIlll*8+lllllIllll)<0)) continue; 
                      if ((s&(IIlIIIlIIl>>lllllIllll))==0){
                         
                      }else
                        pp->bitmap[(lllIllIIII+IIIIlIlllI)*pp->pitch+(IIIIllIIIl
)+lIIlIIIlll*8+lllllIllll]=(BI_BYTE)(BI_UBYTE)0xff;
                    }
                }

                    s = (BI_UBYTE)lIIIlllllI[IIIIlIlllI*IllIIIllll+lIIlIIIlll];
                    IIlIIIlIIl=0x80;
                    if ((pp->BI_Internal->Width&0x7)==0)
                    {
                    for (lllllIllll=0;lllllIllll<8;lllllIllll++)
                    {
                      if(((IIIIllIIIl+lIIlIIIlll*8+lllllIllll)>=pp->BuffWidth)||
((IIIIllIIIl+lIIlIIIlll*8+lllllIllll)<0)) continue; 
                      if ((s&(IIlIIIlIIl>>lllllIllll))==0){
                          
                      }else
                        pp->bitmap[(lllIllIIII+IIIIlIlllI)*pp->pitch+(IIIIllIIIl
)+lIIlIIIlll*8+lllllIllll]=(BI_BYTE)(BI_UBYTE)0xff;
                    }

                    }
                    else
                    for (lllllIllll=0;lllllIllll<(pp->BI_Internal->Width&0x7);
lllllIllll++)
                    {
                      if(((IIIIllIIIl+lIIlIIIlll*8+lllllIllll)>=pp->BuffWidth)||
((IIIIllIIIl+lIIlIIIlll*8+lllllIllll)<0)) continue; 
                      if ((s&(IIlIIIlIIl>>lllllIllll))==0){
                         
                      }else
                        pp->bitmap[(lllIllIIII+IIIIlIlllI)*pp->pitch+(IIIIllIIIl
)+lIIlIIIlll*8+lllllIllll]=(BI_BYTE)(BI_UBYTE)0xff;
                    }
              }
            }
            return 1; 
    }
#endif

            IIIIllIIIl = pp->BI_Internal->OffsetX;
            lllIllIIII = pp->BI_Internal->OffsetY;
#ifdef IlllIlIlIII
            if ((pp->BI_Internal->Height&1)&&(pp->BI_Internal->Height<=17)&&(pp
->BI_Internal->Height>=9))
              Offset=1;
            else
              Offset=0;
            for(IIIIlIlllI=0;(BI_INT32)IIIIlIlllI<pp->BI_Internal->Height-(
BI_INT32)Offset;IIIIlIlllI++)
#else
            for(IIIIlIlllI=0;IIIIlIlllI<pp->BI_Internal->Height;IIIIlIlllI++)
#endif
            {
              if(((lllIllIIII+IIIIlIlllI)>=pp->BuffHeight)||((lllIllIIII+
IIIIlIlllI)<0)) continue; 
              if (pp->BI_Internal->Height==17)
                for(lIIlIIIlll=0;lIIlIIIlll<IllIIIllll-1;lIIlIIIlll++)
                {
                    s = (BI_UBYTE)lIIIlllllI[IIIIlIlllI*(IllIIIllll-1)+
lIIlIIIlll];
                    if(s!=0)
                    {
                        if(!((((IIIIllIIIl>>3)+lIIlIIIlll)>=(pp->BuffWidth>>3))
||(((IIIIllIIIl>>3)+lIIlIIIlll)<0)))  
                            pp->bitmap[(lllIllIIII+IIIIlIlllI)*pp->pitch+(
IIIIllIIIl>>3)+lIIlIIIlll] |= (BI_BYTE)((s>>(IIIIllIIIl%8))&0x00ff);
                        if(IIIIllIIIl%8)
                        {
                            if(!((((IIIIllIIIl>>3)+lIIlIIIlll+1)>=(pp->BuffWidth
>>3))||(((IIIIllIIIl>>3)+lIIlIIIlll+1)<0))) 
                                pp->bitmap[((lllIllIIII+IIIIlIlllI)*pp->pitch)+(
IIIIllIIIl>>3)+lIIlIIIlll+1] |= (BI_BYTE)(((s<<(8-(IIIIllIIIl%8)))&(0xff<<(8-(
IIIIllIIIl%8))))&0x00ff);
                        }
                    }
                }
              else
                for(lIIlIIIlll=0;lIIlIIIlll<IllIIIllll;lIIlIIIlll++)
                {
                    
                    s = (BI_UBYTE)lIIIlllllI[IIIIlIlllI*IllIIIllll+lIIlIIIlll];
                    if(s!=0)
                    {
                        if(!((((IIIIllIIIl>>3)+lIIlIIIlll)>=(pp->BuffWidth>>3))
||(((IIIIllIIIl>>3)+lIIlIIIlll)<0)))
                            pp->bitmap[(lllIllIIII+IIIIlIlllI)*pp->pitch+(
IIIIllIIIl>>3)+lIIlIIIlll] |= (BI_BYTE)((s>>(IIIIllIIIl%8))&0x00ff);
                        if(IIIIllIIIl%8)
                        {
                            if(!((((IIIIllIIIl>>3)+lIIlIIIlll+1)>=(pp->BuffWidth
>>3))||(((IIIIllIIIl>>3)+lIIlIIIlll+1)<0)))
                                pp->bitmap[((lllIllIIII+IIIIlIlllI)*pp->pitch)+(
IIIIllIIIl>>3)+lIIlIIIlll+1] |= (BI_BYTE)(((s<<(8-(IIIIllIIIl%8)))&(0xff<<(8-(
IIIIllIIIl%8))))&0x00ff);
                        }
                    }
                }
            }

            return (BI_INT16)1; 
        }else
            return (BI_INT16)0; 
    }
#endif

    
    if((code < pp->BI_Internal->MinSeqCode)||(code > pp->BI_Internal->MaxSeqCode
)) return 0; 

    
    Offset = ((code-pp->BI_Internal->MinSeqCode)*2) + pp->BI_Internal->
FontDataPtr + BI_FONT_DATA_HEADER_SIZE;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,Offset, 2, (BI_VOID*)&IIIlIllIll);
    IIIlIllIll=ConvertWORD((BI_UBYTE*)&IIIlIllIll);
    if(IIIlIllIll == 0xffff) return 0; 
    Offset = ((code-pp->BI_Internal->MinSeqCode+1)*2) + pp->BI_Internal->
FontDataPtr + BI_FONT_DATA_HEADER_SIZE;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,Offset, 2, (BI_VOID*)&IIIIIIlIIl);
    IIIIIIlIIl=ConvertWORD((BI_UBYTE*)&IIIIIIlIIl);
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,pp->BI_Internal->SegmentOffset+((code>>BI_SEGMENT_FACTOR)<<2), 4, (
BI_VOID*)&IIIllllIIl);
    IIIllllIIl=ConvertDWORD((BI_UBYTE*)&IIIllllIIl);
    llIllIlllI = IIIlIllIll + IIIllllIIl + pp->BI_Internal->FontDataPtr;
    if(code == pp->BI_Internal->MaxSeqCode)
    {
        pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,pp->BI_Internal->SegmentOffset+(((code>>BI_SEGMENT_FACTOR
)+1)<<2), 4, (BI_VOID*)&IIIllllIIl);
        IIIllllIIl=ConvertDWORD((BI_UBYTE*)&IIIllllIIl);
        IIIIIIIIll = IIIllllIIl + pp->BI_Internal->FontDataPtr;
    }else{
        if(IIIIIIlIIl == 0xffff)
        {
             code+=2;
             Offset = ((code-pp->BI_Internal->MinSeqCode)*2) + pp->BI_Internal->
FontDataPtr + BI_FONT_DATA_HEADER_SIZE;
             pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,Offset, 2, (BI_VOID*)&IIIIIIlIIl);
             IIIIIIlIIl=ConvertWORD((BI_UBYTE*)&IIIIIIlIIl);
             while(IIIIIIlIIl == 0xffff)
             {
                 code++;
                 Offset = ((code-pp->BI_Internal->MinSeqCode)*2) + pp->
BI_Internal->FontDataPtr + BI_FONT_DATA_HEADER_SIZE;
                 pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal
->GetDataFuncs->Instance,Offset, 2, (BI_VOID*)&IIIIIIlIIl);
                 IIIIIIlIIl=ConvertWORD((BI_UBYTE*)&IIIIIIlIIl);
             }
             pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,pp->BI_Internal->SegmentOffset+(((code>>BI_SEGMENT_FACTOR
))<<2), 4, (BI_VOID*)&IIIllllIIl);
             IIIllllIIl=ConvertDWORD((BI_UBYTE*)&IIIllllIIl);
             IIIIIIIIll = IIIIIIlIIl + IIIllllIIl+ pp->BI_Internal->FontDataPtr;
        }else{
             pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,pp->BI_Internal->SegmentOffset+(((code+1)>>
BI_SEGMENT_FACTOR)<<2), 4, (BI_VOID*)&IIIllllIIl);
             IIIllllIIl=ConvertDWORD((BI_UBYTE*)&IIIllllIIl);
             IIIIIIIIll = IIIIIIlIIl + IIIllllIIl + pp->BI_Internal->FontDataPtr
;
        }
    }

    IIIlIIlIIl = pp->BI_Internal->Most_Freq_Stroke;
 
    
    pp->StrokeCount = 0;
#ifdef BI_FOR_PROBLEM_FILE_ACCESS
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,llIllIlllI, 512, (BI_VOID*)llIIIllllI);
    lIlIIIlIlI=0;
    while(llIllIlllI < IIIIIIIIll)
    {
        
        IlIIIIIIIl=llIIIllllI[lIlIIIlIlI++];
        llIllIlllI++;
        if((unsigned)IlIIIIIIIl < IIIlIIlIIl){
            pp->Strokes[pp->StrokeCount].StrokeNo = (BI_UINT32)IlIIIIIIIl;
            
        }else{
            pp->Strokes[pp->StrokeCount].StrokeNo = (BI_UINT32)IlIIIIIIIl;
            IlIIIIIIIl=llIIIllllI[lIlIIIlIlI++];
            llIllIlllI++;
            pp->Strokes[pp->StrokeCount].StrokeNo =
                (BI_UINT16)(((pp->Strokes[pp->StrokeCount].StrokeNo-IIIlIIlIIl)
<<8)+(BI_INT16)IlIIIIIIIl);
        }
        
        if(pp->Strokes[pp->StrokeCount].StrokeNo>=65500)
        {
            if(pp->Strokes[pp->StrokeCount].StrokeNo > 65500)
                pp->Strokes[pp->StrokeCount].StrokeNo = (pp->Strokes[pp->
StrokeCount].StrokeNo-65500)*65536 - 36;
            IlIIIIIIIl=llIIIllllI[lIlIIIlIlI++];
            llIllIlllI++;
            pp->Strokes[pp->StrokeCount].StrokeNo = pp->Strokes[pp->StrokeCount]
.StrokeNo + (IlIIIIIIIl<<8);
            IlIIIIIIIl=llIIIllllI[lIlIIIlIlI++];
            llIllIlllI++;
            pp->Strokes[pp->StrokeCount].StrokeNo = pp->Strokes[pp->StrokeCount]
.StrokeNo + IlIIIIIIIl;
        }
        
        IlIIIIIIIl=llIIIllllI[lIlIIIlIlI++];
        llIllIlllI++;
        pp->Strokes[pp->StrokeCount].px = (BI_UBYTE)IlIIIIIIIl;
        IlIIIIIIIl=llIIIllllI[lIlIIIlIlI++];
        llIllIlllI++;
        pp->Strokes[pp->StrokeCount].py = (BI_UBYTE)IlIIIIIIIl;
        pp->StrokeCount++;
    }
		
#else
    while(llIllIlllI < IIIIIIIIll)
    {
        
        pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
        if((unsigned)IlIIIIIIIl < IIIlIIlIIl){
            pp->Strokes[pp->StrokeCount].StrokeNo = (BI_INT16)IlIIIIIIIl;
            pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
            pp->Strokes[pp->StrokeCount].px = (BI_UBYTE)IlIIIIIIIl;
            pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
            pp->Strokes[pp->StrokeCount].py = (BI_UBYTE)IlIIIIIIIl;
        }else{
            pp->Strokes[pp->StrokeCount].StrokeNo = (BI_INT16)IlIIIIIIIl;
            pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
            pp->Strokes[pp->StrokeCount].StrokeNo =
                ((pp->Strokes[pp->StrokeCount].StrokeNo-IIIlIIlIIl)<<8)+(
BI_INT16)IlIIIIIIIl;
            pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
            pp->Strokes[pp->StrokeCount].px = (BI_UBYTE)IlIIIIIIIl;
            pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
            pp->Strokes[pp->StrokeCount].py = (BI_UBYTE)IlIIIIIIIl;
        }
        pp->StrokeCount++;
    }
#endif


    
    if(pp->style_flag & BI_STYLE_OUTLINE)
    {
        error = lllllIlIIIl(pp);
    }else{
#if BI_BITMAP_EMBOLDEN_SUPPORT
        
        if(pp->BI_Internal->BitmapEmboldenFlag)
        {
            error = IllIIlIIlII(pp);
        }else{
#endif
            pp->ClearRasterFlag = 0;
            error = DrawCharB(pp);
#if BI_BITMAP_EMBOLDEN_SUPPORT
        }
#endif
    }




    return error;
}

BI_VOID
lIIIllllIl(PTArVarGlobalAll pp,BI_UBYTE lIlIllIIIl)
{
    BI_INT16 IIIlIlIlII;
    BI_INT32* IIIlllIlII;
#if !BI_USE_C_LIB_MEMSET
    BI_INT32 IIIIlIlllI;
#endif
    IIIlllIlII = (BI_INT32*)&pp->Status[lIlIllIIIl];
    IIIlIlIlII = sizeof(pp->Status[lIlIllIIIl]);
#if BI_USE_C_LIB_MEMSET
    FILLZ(0, IIIlllIlII, IIIlIlIlII);
#else
    FILLZ(IIIIlIlllI, IIIlllIlII, IIIlIlIlII);
#endif
}

BI_INT16 Ar_BI_GetStatus(PTArVarGlobalAll pp,BI_INT32 code)
{
    BI_UINT32  Offset;
    BI_UBYTE  IIIIlIlllI,h,w;
    BI_INT32 IIIllllIIl;
    BI_UINT16 IIIlIllIll,IIIIIIlIIl;
    BI_UINT32  llIllIlllI,IIIIIIIIll;
    BI_UBYTE  IlIIIIIIIl;
    BI_UINT16 StrokeNo;
    BI_UBYTE  count;
    BI_UINT16 IIIIllIllII;
    BI_UINT16 lllIIIllIl;
    BI_UBYTE lIlIllIIIl=0;
    BI_INT16 IlIllllllI,llIlIlIlll;
    
    
    if((code < pp->BI_Internal->AdjMinSeqCode)||(code > pp->BI_Internal->
AdjMaxSeqCode)) return 0;

    
    Offset = ((code-pp->BI_Internal->AdjMinSeqCode)*2) + pp->BI_Internal->
AdjDataPtr + BI_FONT_DATA_HEADER_SIZE;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,Offset, 2, (BI_VOID*)&IIIlIllIll);
    IIIlIllIll=ConvertWORD((BI_UBYTE*)&IIIlIllIll);
    if(IIIlIllIll == 0xffff) return 0;
    Offset = ((code-pp->BI_Internal->AdjMinSeqCode+1)*2) + pp->BI_Internal->
AdjDataPtr + BI_FONT_DATA_HEADER_SIZE;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,Offset, 2, (BI_VOID*)&IIIIIIlIIl);
    IIIIIIlIIl=ConvertWORD((BI_UBYTE*)&IIIIIIlIIl);
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,pp->BI_Internal->AdjSegmentOffset+((code>>BI_SEGMENT_FACTOR)<<2), 4, 
(BI_VOID*)&IIIllllIIl);
    IIIllllIIl=ConvertDWORD((BI_UBYTE*)&IIIllllIIl);
    llIllIlllI = IIIlIllIll + IIIllllIIl + pp->BI_Internal->AdjDataPtr;
    if(code == pp->BI_Internal->AdjMaxSeqCode)
    {
        pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,pp->BI_Internal->AdjSegmentOffset+(((code>>
BI_SEGMENT_FACTOR)+1)<<2), 4, (BI_VOID*)&IIIllllIIl);
        IIIllllIIl=ConvertDWORD((BI_UBYTE*)&IIIllllIIl);
        IIIIIIIIll = IIIllllIIl + pp->BI_Internal->AdjDataPtr;
    }else{
        if(IIIIIIlIIl == (BI_UINT16)0xffff)
        {
             code+=2;
             Offset = ((code-pp->BI_Internal->AdjMinSeqCode)*2) + pp->
BI_Internal->AdjDataPtr + BI_FONT_DATA_HEADER_SIZE;
             pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,Offset, 2, (BI_VOID*)&IIIIIIlIIl);
             IIIIIIlIIl=ConvertWORD((BI_UBYTE*)&IIIIIIlIIl);
             while(IIIIIIlIIl == 0xffff)
             {
                 code++;
                 Offset = ((code-pp->BI_Internal->AdjMinSeqCode)*2) + pp->
BI_Internal->AdjDataPtr + BI_FONT_DATA_HEADER_SIZE;
                 pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal
->GetDataFuncs->Instance,Offset, 2, (BI_VOID*)&IIIIIIlIIl);
                 IIIIIIlIIl=ConvertWORD((BI_UBYTE*)&IIIIIIlIIl);
             }
             pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,pp->BI_Internal->AdjSegmentOffset+(((code>>
BI_SEGMENT_FACTOR))<<2), 4, (BI_VOID*)&IIIllllIIl);
             IIIllllIIl=ConvertDWORD((BI_UBYTE*)&IIIllllIIl);
             IIIIIIIIll = IIIIIIlIIl + IIIllllIIl+ pp->BI_Internal->AdjDataPtr;
        }else{
             pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,pp->BI_Internal->AdjSegmentOffset+(((code+1)>>
BI_SEGMENT_FACTOR)<<2), 4, (BI_VOID*)&IIIllllIIl);
             IIIllllIIl=ConvertDWORD((BI_UBYTE*)&IIIllllIIl);
             IIIIIIIIll = IIIIIIlIIl + IIIllllIIl + pp->BI_Internal->AdjDataPtr;
        }
    }

    
    IIIIllIllII = 0;
    if(pp->BI_Internal->GrayLevel == 2)
    {
        IlIllllllI = (BI_INT16)(pp->BI_Internal->Height+128);
        llIlIlIlll = (BI_INT16)(pp->BI_Internal->Width+128);
    }else{
        IlIllllllI = (BI_INT16)pp->BI_Internal->Height;
        llIlIlIlll = (BI_INT16)pp->BI_Internal->Width;
    }
    while(llIllIlllI < IIIIIIIIll)
    {
        BI_UBYTE buffer[3];
        
        pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI, 3, (BI_VOID*)buffer);
        llIllIlllI += 3;

        h = buffer[0];
        w = buffer[1];
		
        if(((IlIllllllI == (BI_INT32)h)&&(llIlIlIlll == (BI_INT32)w))||((w==0xff
)&&(h==0xff)))
        {
            IIIIllIllII = 1;
            IIIIIIIIll = llIllIlllI+buffer[2];
            break;
        }else{
            llIllIlllI+=buffer[2];
        }
    }
    if(IIIIllIllII)
    {
        pp->BI_Internal->AddPointCount = 0;
        pp->BI_Internal->DeletePointCount = 0;
        while(llIllIlllI < IIIIIIIIll)
        {
            pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
            StrokeNo = (BI_UINT16)(IlIIIIIIIl-1);
            
            pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
            lllIIIllIl = IlIIIIIIIl;

            
            if(lllIIIllIl == BI_GLYPH_OFFSET_GLOBEL)
            {
                BI_UBYTE buffer[4];
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI, 4, (BI_VOID*)buffer);
                pp->BI_Internal->GlyphOffestX = ConvertWORD((BI_UBYTE*)&buffer[0
]);
                pp->BI_Internal->GlyphOffestY = ConvertWORD((BI_UBYTE*)&buffer[2
]);
                continue;
            }

            
            if(lllIIIllIl == BI_PROPORTIONAL_LOCAL_EX)
            {
                BI_UBYTE buffer[6];
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI, 6, (BI_VOID*)buffer);
                llIllIlllI+=6;
#if BI_PROPORTIONAL_SUPPORT
                pp->BI_Internal->orgx = ConvertWORD((BI_UBYTE*)&buffer[0]);
                pp->BI_Internal->advx = ConvertWORD((BI_UBYTE*)&buffer[2]);
                pp->BI_Internal->orgy = ConvertWORD((BI_UBYTE*)&buffer[4]);
#if BI_BEARING_POSITION_SUPPORT
                
                
                pp->BI_Internal->BearingX = (BI_INT16)(pp->BI_Internal->orgx);
                pp->BI_Internal->orgx = 0;
                
#endif
#endif

#if !BI_PROPORTIONAL_SUPPORT
                continue;
#endif
            }

             
            if(lllIIIllIl == BI_PROPORTIONAL_LOCAL)
            {
                BI_UBYTE buffer[2];
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI, 2, (BI_VOID*)buffer);
                llIllIlllI+=2;
#if BI_PROPORTIONAL_SUPPORT
                pp->BI_Internal->orgx = (BI_INT32)buffer[0];
                pp->BI_Internal->advx = (BI_INT32)buffer[1];
#if BI_BEARING_POSITION_SUPPORT
                
                pp->BI_Internal->BearingX = (BI_INT16)(pp->BI_Internal->orgx);
                pp->BI_Internal->orgx = 0;
#endif
#endif

#if BI_PROPORTIONAL_SUPPORT
                continue;
#endif
            }
            
            if(lllIIIllIl == BI_STROKE_STATUS_ADD_POINT)
            {
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
                pp->BI_Internal->AddPointCount = (BI_UINT16)IlIIIIIIIl;
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI, pp->BI_Internal->AddPointCount*2, (BI_VOID*)&
pp->BI_Internal->AddPoints);
                llIllIlllI+=pp->BI_Internal->AddPointCount*2;
                continue;
            }
            if(lllIIIllIl == BI_STROKE_STATUS_MINUS_POINT)
            {
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IlIIIIIIIl);
                pp->BI_Internal->DeletePointCount = (BI_UINT16)IlIIIIIIIl;
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI, pp->BI_Internal->DeletePointCount*2, (BI_VOID
*)&pp->BI_Internal->DeletePoints);
                llIllIlllI+=pp->BI_Internal->DeletePointCount*2;
                continue;
            }
         
            
            if(lllIIIllIl == BI_STROKE_STATUS_CUSTOM_WIDTH)
            {
                BI_UBYTE buffer[4];
                if(pp->Strokes[StrokeNo].StatusIndex==(BI_UBYTE)0xff)
                {   
                    lIlIllIIIl = (BI_UBYTE)pp->StatusCount;
                    if(++pp->StatusCount>BI_MAX_STATUS-1) return 
BI_ERROR_INSUFFICIENT_HINTING_BUFFER;
                    pp->Strokes[StrokeNo].StatusIndex = lIlIllIIIl;
                    lIIIllllIl(pp,lIlIllIIIl);
                }else
                    lIlIllIIIl = pp->Strokes[StrokeNo].StatusIndex;

                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI, 4, (BI_VOID*)buffer);
                llIllIlllI += 4;
                pp->Status[lIlIllIIIl].BoldValueV[0] = (BI_UBYTE)buffer[0];
                pp->Status[lIlIllIIIl].BoldValueH[0] = (BI_UBYTE)buffer[1];
                pp->Status[lIlIllIIIl].BoldValueS[0] = (BI_UBYTE)buffer[2];
                count=buffer[3];
				
                if(count!=0)
                {
                    while(count-- >0)
                    {
                         BI_UBYTE buffer[4];
                         pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->
BI_Internal->GetDataFuncs->Instance,llIllIlllI, 4, (BI_VOID*)buffer);
                         llIllIlllI += 4;
                         IIIIlIlllI = buffer[0];
                         pp->Status[lIlIllIIIl].BoldValueV[IIIIlIlllI] = buffer[
1];
                         pp->Status[lIlIllIIIl].BoldValueH[IIIIlIlllI] = buffer[
2];
                         pp->Status[lIlIllIIIl].BoldValueS[IIIIlIlllI] = buffer[
3];
                    }
                }
                continue;
            }

            
            if(lllIIIllIl == BI_STROKE_CONTROL_STROKE_MOVE)
            {
                BI_BYTE buffer[2];
                if(pp->Strokes[StrokeNo].StatusIndex==(BI_UBYTE)0xff)
                {   
                    lIlIllIIIl = (BI_UBYTE)pp->StatusCount;
                    if(++pp->StatusCount>BI_MAX_STATUS-1) return 
BI_ERROR_INSUFFICIENT_HINTING_BUFFER;
                    pp->Strokes[StrokeNo].StatusIndex = lIlIllIIIl;
                    lIIIllllIl(pp,lIlIllIIIl);
                }else
                    lIlIllIIIl = pp->Strokes[StrokeNo].StatusIndex;
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI, 2, (BI_VOID*)buffer);
                llIllIlllI += 2;
                pp->Status[lIlIllIIIl].KeyPointAdjX = (BI_BYTE)buffer[0];
                pp->Status[lIlIllIIIl].KeyPointAdjY = (BI_BYTE)buffer[1];
                continue;
            }

            
            if(lllIIIllIl == BI_STROKE_CONTROL_POINT_MOVE)
            {
                if(pp->Strokes[StrokeNo].StatusIndex==(BI_UBYTE)0xff)
                {   
                    lIlIllIIIl = (BI_UBYTE)pp->StatusCount;
                    if(++pp->StatusCount>BI_MAX_STATUS-1) return 
BI_ERROR_INSUFFICIENT_HINTING_BUFFER;
                    pp->Strokes[StrokeNo].StatusIndex = lIlIllIIIl;
                    lIIIllllIl(pp,lIlIllIIIl);
                }else
                    lIlIllIIIl = pp->Strokes[StrokeNo].StatusIndex;
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&count);
                while(count--)
                {
                    BI_BYTE buffer[3];
                    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->
BI_Internal->GetDataFuncs->Instance,llIllIlllI, 3, (BI_VOID*)buffer);
                    llIllIlllI += 3;
                    IIIIlIlllI = (BI_BYTE)buffer[0];
                    pp->Status[lIlIllIIIl].ControlPointAdjX[IIIIlIlllI] = (
BI_BYTE)buffer[1];
                    pp->Status[lIlIllIIIl].ControlPointAdjY[IIIIlIlllI] = (
BI_BYTE)buffer[2];
                }
                continue;
            }

            
			if( (lllIIIllIl <= BI_STROKE_STATUS_OFFSET_BOTTOM_RIGHT)||
                (lllIIIllIl == BI_STROKE_STATUS_NOT_AVAILABLE))
            {
                if(pp->Strokes[StrokeNo].StatusIndex==(BI_UBYTE)0xff)
                {   
                    lIlIllIIIl = (BI_UBYTE)pp->StatusCount;
                    if(++pp->StatusCount>BI_MAX_STATUS-1) return 
BI_ERROR_INSUFFICIENT_HINTING_BUFFER;
                    pp->Strokes[StrokeNo].StatusIndex = lIlIllIIIl;
                    lIIIllllIl(pp,lIlIllIIIl);
                }else
                    lIlIllIIIl = pp->Strokes[StrokeNo].StatusIndex;
                pp->Status[lIlIllIIIl].StrokeAdj[0] = (BI_UBYTE)lllIIIllIl;
                continue;
            }
            
            if((lllIIIllIl == BI_STROKE_STATUS_EXCHANGE_STROKE)||(lllIIIllIl == 
BI_STROKE_STATUS_EXCHANGE_STROKE_EX))
            {
                BI_UBYTE buffer[5];
                if(lllIIIllIl == BI_STROKE_STATUS_EXCHANGE_STROKE)
                {
                    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->
BI_Internal->GetDataFuncs->Instance,llIllIlllI, 3, (BI_VOID*)buffer);
                    llIllIlllI+=3;
                    pp->Strokes[StrokeNo].StrokeNo = (BI_UINT32)ConvertWORD((
BI_UBYTE*)&buffer[0]);
                    lllIIIllIl = buffer[2];
                }else{ 
                    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->
BI_Internal->GetDataFuncs->Instance,llIllIlllI, 5, (BI_VOID*)buffer);
                    llIllIlllI+=5;
                    pp->Strokes[StrokeNo].StrokeNo = ConvertDWORD((BI_UBYTE*)&
buffer[0]);
                    lllIIIllIl = buffer[4];
                }
                if((lllIIIllIl!=0)&&(lllIIIllIl!=
BI_STROKE_STATUS_SUBSTROKE_ADJUESTMENT))
                {
                    if(pp->Strokes[StrokeNo].StatusIndex==(BI_UBYTE)0xff)
                    {   
                        lIlIllIIIl = (BI_UBYTE)pp->StatusCount;
                        if(++pp->StatusCount>BI_MAX_STATUS-1) return 
BI_ERROR_INSUFFICIENT_HINTING_BUFFER;
                        pp->Strokes[StrokeNo].StatusIndex = lIlIllIIIl;
                        lIIIllllIl(pp,lIlIllIIIl);
                    }else
                        lIlIllIIIl = pp->Strokes[StrokeNo].StatusIndex;
                    pp->Status[lIlIllIIIl].StrokeAdj[0]=(BI_UBYTE)lllIIIllIl;
                }
                if(lllIIIllIl!=BI_STROKE_STATUS_SUBSTROKE_ADJUESTMENT)
                    continue;
            }
            
            if(lllIIIllIl == BI_STROKE_STATUS_SUBSTROKE_ADJUESTMENT)
            {
                if(pp->Strokes[StrokeNo].StatusIndex==(BI_UBYTE)0xff)
                {   
                    lIlIllIIIl = (BI_UBYTE)pp->StatusCount;
                    if(++pp->StatusCount>BI_MAX_STATUS-1) return 
BI_ERROR_INSUFFICIENT_HINTING_BUFFER;
                    pp->Strokes[StrokeNo].StatusIndex = lIlIllIIIl;
                    lIIIllllIl(pp,lIlIllIIIl);
                }else
                    lIlIllIIIl = pp->Strokes[StrokeNo].StatusIndex;
                pp->Status[lIlIllIIIl].SubstrokeAdjFlag=lllIIIllIl;
                pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,llIllIlllI++, 1, (BI_VOID*)&IIIIlIlllI);
                while(IIIIlIlllI--)
                {
                    BI_UBYTE buffer[2];
                    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->
BI_Internal->GetDataFuncs->Instance,llIllIlllI, 2, (BI_VOID*)buffer);
                    llIllIlllI += 2;
                    count = (BI_BYTE)buffer[0];
                    pp->Status[lIlIllIIIl].StrokeAdj[count] = buffer[1];
                }
                continue;
            }

        }        
    }

    return 1;
}

BI_INT32 Ar_BI_GetFontMetrics(PTArVarGlobalAll pp,TArFontMetrics** FontMetrics,
BI_UINT16 FontID)
{
    BI_INT32 IIIIlIlllI;
    BI_INT16 IlIlIIIIIl;

    
    IlIlIIIIIl = -1;
    for(IIIIlIlllI=0;IIIIlIlllI<BI_MAX_FONT;IIIIlIlllI++)
    {
        if(pp->ID[IIIIlIlllI]->u.s.ID == FontID)
        {
            IlIlIIIIIl = (BI_INT16)IIIIlIlllI;
            break;
        }
    }
    if(IlIlIIIIIl == -1) return BI_ERROR_ID_NOT_FOUND;

    *FontMetrics =  &pp->BI_Internals[IlIlIIIIIl]->FontMetrics;


    return 1; 
}

BI_INT32 Ar_BI_GetFontMetricsInternal(PBI_InternalFormat pint,TArFontMetrics* 
FontMetrics)
{
    BI_BYTE  IIlIllllll;
    BI_INT32 lllIIlllIII;
    BI_INT32 IIlIllIIlI;

    IIlIllIIlI = pint->FontMetricsPtr;

    if(IIlIllIIlI==-1) return BI_ERROR_GET_FONT_METRICS_TABLE_FAULT;
    
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI
  , 1, (BI_VOID*)&IIlIllllll);
    if(IIlIllllll!='M') return BI_ERROR_GET_FONT_METRICS_TABLE_FAULT;
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
1, 1, (BI_VOID*)&IIlIllllll);
    if(IIlIllllll!='E') return BI_ERROR_GET_FONT_METRICS_TABLE_FAULT;
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
2, 1, (BI_VOID*)&IIlIllllll);
    if(IIlIllllll!='T') return BI_ERROR_GET_FONT_METRICS_TABLE_FAULT;
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
3, 1, (BI_VOID*)&IIlIllllll);
    if(IIlIllllll!='C') return BI_ERROR_GET_FONT_METRICS_TABLE_FAULT;
    
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
4 , 4,(BI_VOID*)&lllIIlllIII);
    lllIIlllIII = ConvertDWORD((BI_UBYTE*)&lllIIlllIII);
    
    
    
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
10 ,128,(BI_VOID*)FontMetrics->FontName);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
138, 64,(BI_VOID*)FontMetrics->FamilyName);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
202 ,64,(BI_VOID*)FontMetrics->SubFamilyName);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
268 , 4,(BI_VOID*)&FontMetrics->Flag);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
272 , 2,(BI_VOID*)&FontMetrics->UnitsPerEM);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
274 , 2,(BI_VOID*)&FontMetrics->FontHeight);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
276 , 2,(BI_VOID*)&FontMetrics->Ascender);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
278 , 2,(BI_VOID*)&FontMetrics->Descender);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
280 , 2,(BI_VOID*)&FontMetrics->InternalLeading);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
282 , 2,(BI_VOID*)&FontMetrics->LineGap);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
284 , 2,(BI_VOID*)&FontMetrics->MaxAdvanceWidth);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
286 , 2,(BI_VOID*)&FontMetrics->MaxAdvanceHeight);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
288 , 2,(BI_VOID*)&FontMetrics->UnderlinePosition);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
290 , 2,(BI_VOID*)&FontMetrics->UnderlineThickness);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
292 , 2,(BI_VOID*)&FontMetrics->StruckOutPosition);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
294 , 2,(BI_VOID*)&FontMetrics->MaxBoundingBox[0]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
296 , 2,(BI_VOID*)&FontMetrics->MaxBoundingBox[1]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
298 , 2,(BI_VOID*)&FontMetrics->MaxBoundingBox[2]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
300 , 2,(BI_VOID*)&FontMetrics->MaxBoundingBox[3]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
304 , 4,(BI_VOID*)&FontMetrics->Weight);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
308 , 4,(BI_VOID*)&FontMetrics->Style);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
312 , 4,(BI_VOID*)&FontMetrics->UnicodeRange[0]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
316 , 4,(BI_VOID*)&FontMetrics->UnicodeRange[1]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
320 , 4,(BI_VOID*)&FontMetrics->UnicodeRange[2]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
324 , 4,(BI_VOID*)&FontMetrics->UnicodeRange[3]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
328 , 4,(BI_VOID*)&FontMetrics->CodePageRange[0]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
332 , 4,(BI_VOID*)&FontMetrics->CodePageRange[1]);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
336 , 2,(BI_VOID*)&FontMetrics->NumGlyphs);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
338 , 2,(BI_VOID*)&FontMetrics->FirstChar);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
340 , 2,(BI_VOID*)&FontMetrics->LastChar);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
342 , 2,(BI_VOID*)&FontMetrics->DefaultChar);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
344 , 2,(BI_VOID*)&FontMetrics->BreakChar);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
346 , 2,(BI_VOID*)&FontMetrics->NumFixedSizes);
    pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,IIlIllIIlI+
348 , 4,(BI_VOID*)&FontMetrics->FixedSizes);
    if(VERSION_VALUE(pint->MBF_Version_Major,pint->MBF_Version_Minor,pint->
MBF_Version_Release,0)>=VERSION_VALUE(1,5,5,0))
        pint->GetDataFuncs->GetDataToBuffer(pint->GetDataFuncs->Instance,
IIlIllIIlI+352 , 2,(BI_VOID*)&FontMetrics->Spacing);
    else
        FontMetrics->Spacing=0;
     
    FontMetrics->Flag = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&FontMetrics->Flag);
    FontMetrics->UnitsPerEM = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
UnitsPerEM);
    FontMetrics->FontHeight = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
FontHeight);
    FontMetrics->Ascender = (BI_INT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
Ascender);
    FontMetrics->Descender = (BI_INT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
Descender);
    FontMetrics->InternalLeading = (BI_UINT16)ConvertWORD((BI_UBYTE*)&
FontMetrics->InternalLeading);
    FontMetrics->LineGap = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
LineGap);
    FontMetrics->MaxAdvanceWidth = (BI_INT16)ConvertWORD((BI_UBYTE*)&FontMetrics
->MaxAdvanceWidth);
    FontMetrics->MaxAdvanceHeight = (BI_INT16)ConvertWORD((BI_UBYTE*)&
FontMetrics->MaxAdvanceHeight);
    FontMetrics->UnderlinePosition = (BI_INT16)ConvertWORD((BI_UBYTE*)&
FontMetrics->UnderlinePosition);
    FontMetrics->UnderlineThickness = (BI_UINT16)ConvertWORD((BI_UBYTE*)&
FontMetrics->UnderlineThickness);
    FontMetrics->StruckOutPosition = (BI_INT16)ConvertWORD((BI_UBYTE*)&
FontMetrics->StruckOutPosition);
    FontMetrics->MaxBoundingBox[0] = (BI_INT16)ConvertWORD((BI_UBYTE*)&
FontMetrics->MaxBoundingBox[0]);
    FontMetrics->MaxBoundingBox[1] = (BI_INT16)ConvertWORD((BI_UBYTE*)&
FontMetrics->MaxBoundingBox[1]);
    FontMetrics->MaxBoundingBox[2] = (BI_INT16)ConvertWORD((BI_UBYTE*)&
FontMetrics->MaxBoundingBox[2]);
    FontMetrics->MaxBoundingBox[3] = (BI_INT16)ConvertWORD((BI_UBYTE*)&
FontMetrics->MaxBoundingBox[3]);
    FontMetrics->Weight = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&FontMetrics->
Weight);
    FontMetrics->Style = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&FontMetrics->Style)
;
    FontMetrics->UnicodeRange[0] = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&
FontMetrics->UnicodeRange[0]);
    FontMetrics->UnicodeRange[1] = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&
FontMetrics->UnicodeRange[1]);
    FontMetrics->UnicodeRange[2] = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&
FontMetrics->UnicodeRange[2]);
    FontMetrics->UnicodeRange[3] = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&
FontMetrics->UnicodeRange[3]);
    FontMetrics->CodePageRange[0] = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&
FontMetrics->CodePageRange[0]);
    FontMetrics->CodePageRange[1] = (BI_UINT32)ConvertDWORD((BI_UBYTE*)&
FontMetrics->CodePageRange[1]);
    FontMetrics->NumGlyphs = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
NumGlyphs);
    FontMetrics->FirstChar = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
FirstChar);
    FontMetrics->LastChar = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
LastChar);
    FontMetrics->DefaultChar = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
DefaultChar);
    FontMetrics->BreakChar = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
BreakChar);
    FontMetrics->NumFixedSizes = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics
->NumFixedSizes);
    FontMetrics->Spacing = (BI_UINT16)ConvertWORD((BI_UBYTE*)&FontMetrics->
Spacing);
    
    return 1; 
}

BI_VOID lllllIlllIl(BI_INT16 H,BI_INT16 W,BI_INT16 llllIlIIll,BI_INT16 
IlllIIIIll,BI_INT16 lllIllIllI,BI_INT16 IllIllIlll,BI_INT16 IllllllIlI,BI_INT16 
*lIlIlllIIlI,BI_INT16 *IllllIIIIll,BI_INT16 *dx,BI_INT16 *dy)
{
    BI_INT16 x,y,IlIllIlIlI,IlIlllIlll;
#if !BI_FOR_MONOCHROME 
    BI_INT16 IIIIllIIIl,lllIllIIII; 
#endif    

#if BI_FOR_MONOCHROME
    MFONT_UNUSED(H);
    MFONT_UNUSED(W);
    x = (BI_INT16)(llllIlIIll-lllIllIllI);
    y = (BI_INT16)(IlllIIIIll-IllIllIlll);
#else
    x = y = 0;
    if(llllIlIIll-lllIllIllI != 0)
    {
        if(llllIlIIll-lllIllIllI > 0)
            x = (BI_INT16)(((llllIlIIll-lllIllIllI)*W+0x80) >> 8);
        else
            x = (BI_INT16)(-(((lllIllIllI-llllIlIIll)*W+0x7f) >> 8));
    }
    if(IlllIIIIll-IllIllIlll != 0)
    {
        if(IlllIIIIll-IllIllIlll >= 0)
            y = (BI_INT16)(((IlllIIIIll-IllIllIlll)*H+0x80) >> 8);
        else
            y = (BI_INT16)(-(((IllIllIlll-IlllIIIIll)*H+0x7f) >> 8));
    }
#endif
    IlIllIlIlI = IlIlllIlll = 0;
 
    switch (IllllllIlI)
    {
            case 0: IlIllIlIlI = 0; IlIlllIlll = 0; break;
            case 1: IlIllIlIlI =-1; IlIlllIlll = 0; break;
            case 2: IlIllIlIlI = 1; IlIlllIlll = 0; break;
            case 3: IlIllIlIlI = 0; IlIlllIlll =-1; break;
            case 4: IlIllIlIlI = 0; IlIlllIlll = 1; break;
            case 5: IlIllIlIlI =-1; IlIlllIlll =-1; break;
            case 6: IlIllIlIlI = 1; IlIlllIlll =-1; break;
            case 7: IlIllIlIlI =-1; IlIlllIlll = 1; break;
            case 8: IlIllIlIlI = 1; IlIlllIlll = 1; break;
    }

    *dx = IlIllIlIlI;
    *dy = IlIlllIlll;
    *lIlIlllIIlI = x;
    *IllllIIIIll = y;
}

#if BI_PROPORTIONAL_SUPPORT

BI_INT16 Ar_BI_GetMet(PTArVarGlobalAll pp,BI_INT32 code,BI_INT32 size,BI_INT32 
sizeH,BI_INT32 *OrgX,BI_INT32 *OrgY,BI_INT32 *AdvX)
{
    BI_UBYTE buffer[12];
    BI_INT32 llIlIllllI = pp->BI_Internal->MetDataPtr;
    BI_INT32 IlIllIIlII,lIllIIIIlI;
#if BI_BEARING_POSITION_SUPPORT
    pp->BI_Internal->BearingX = 0;
    pp->BI_Internal->BearingY = 0;
#endif    
    
    if(llIlIllllI == -1) return 0;   
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,llIlIllllI, 8, (BI_VOID*)buffer);
    IlIllIIlII = (BI_INT32)ConvertDWORD((BI_UBYTE*)&buffer[0]);
    if(code < IlIllIIlII) return 0;  
    lIllIIIIlI = (BI_INT32)ConvertDWORD((BI_UBYTE*)&buffer[4]);
    if(code > lIllIIIIlI) return 0;  

    
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,llIlIllllI+(code-IlIllIIlII)*12+ 8, 12, (BI_VOID*)buffer);
    *OrgX = (BI_INT32)ConvertDWORD((BI_UBYTE*)&buffer[0]);
    *OrgY = (BI_INT32)ConvertDWORD((BI_UBYTE*)&buffer[4]);
    *AdvX = (BI_INT32)ConvertDWORD((BI_UBYTE*)&buffer[8]);
	
    if((*OrgX==-1)&&(*OrgY==-1)&&(*AdvX==-1)) return 0;
    
    
    *OrgX = *OrgX>>1;
    *OrgY = *OrgY>>1;
    *AdvX = *AdvX>>1;

    *AdvX = (((*AdvX+*OrgX+1)*size + 256) >> 8);
    *OrgX = (((*OrgX+1)*size + 256) >> 8);
    *AdvX -= *OrgX;
    (*OrgX)--;

#if BI_BEARING_POSITION_SUPPORT
    pp->BI_Internal->BearingX=(BI_INT16)((*OrgX)-1);
    *OrgX = 0;
    *OrgY = 0;
#endif
    if(*AdvX!=0)
    {
        if((pp->style_flag&BI_STYLE_BOLD)&&pp->BI_Internal->NoEmboldenFlag)
            *AdvX += pp->BI_Internal->RegularBoldH-1;
        else
            *AdvX += pp->BI_Internal->BoldH-1;
    }
    return 1;
}
#endif

#if BI_PROPORTIONAL_SUPPORT

BI_INT16 Ar_BI_GetMet2(PTArVarGlobalAll pp,BI_INT32 code,BI_INT32 size,BI_INT32 
sizeH,BI_INT32 *OrgX,BI_INT32 *OrgY,BI_INT32 *AdvX)
{
    BI_INT32 llIlIllllI = pp->BI_Internal->MetDataPtr;
    BI_INT32 lllllIIIIl,IlIIIlIllI;
    BI_INT16 llIllllIIl;
#if BI_BEARING_POSITION_SUPPORT
    pp->BI_Internal->BearingX = 0;
    pp->BI_Internal->BearingY = 0;
#endif    
    
    if(llIlIllllI == -1) return 0;   

    lllllIIIIl = (code/BI_MET_HORIZONTAL_BLOCK_NUM)*4+12;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,llIlIllllI+lllllIIIIl, 4, (BI_VOID*)&lllllIIIIl);
    lllllIIIIl = (BI_INT32)ConvertDWORD((BI_UBYTE*)&lllllIIIIl);
    if(lllllIIIIl==-1) return 0; 
    IlIIIlIllI = lllllIIIIl+((code%BI_MET_HORIZONTAL_BLOCK_NUM)*
BI_MET_HORIZONTAL_ENTRY_SIZE);
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,llIlIllllI+IlIIIlIllI, 2, (BI_VOID*)&llIllllIIl);
    llIllllIIl = (BI_INT16)ConvertWORD((BI_UBYTE*)&llIllllIIl);
    *OrgX = llIllllIIl;
    if(*OrgX==0x7fff) return 0;   
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,llIlIllllI+IlIIIlIllI+2, 2, (BI_VOID*)&llIllllIIl);
    llIllllIIl = (BI_INT16)ConvertWORD((BI_UBYTE*)&llIllllIIl);
    *OrgY = llIllllIIl;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,llIlIllllI+IlIIIlIllI+4, 2, (BI_VOID*)&llIllllIIl);
    llIllllIIl = (BI_INT16)ConvertWORD((BI_UBYTE*)&llIllllIIl);
    *AdvX = llIllllIIl;
    
     

    *AdvX = (((*AdvX+*OrgX+1)*size + 256) >> 8);
    *OrgX = (((*OrgX+1)*size + 256) >> 8);
    *AdvX -= *OrgX;
    (*OrgX)--;

    *OrgY = (((*OrgY+1)*sizeH + 256) >> 8)-1;

#if BI_BEARING_POSITION_SUPPORT
    pp->BI_Internal->BearingX=(BI_INT16)((*OrgX));
    *OrgX = 0;
#endif
    if(*AdvX!=0)
    {
        if((pp->style_flag&BI_STYLE_BOLD)&&pp->BI_Internal->NoEmboldenFlag)
            *AdvX += pp->BI_Internal->RegularBoldH - 1;
        else
            *AdvX += pp->BI_Internal->BoldH - 1;
    }
    return 1;
}
#endif

#define IlIIllIIII(x) ((x >> 12) & 0x7)
#define IllIIIIIlll(x) (BI_UINT16)((x >> 6) & 0x3f)
#define IIlIIllIllI(x) (BI_UINT16)((x >> 2) & 0xf)
#define IIlIIlIIllI(x) (BI_UINT16)( x & 0x3)
#define IIllIllIlIl(x) (x&0x80)
#define lIIIlIIllII(x) (x&0x3f)
#define llIlIllIll(x) (x&0x800)

BI_INT16 Ar_BI_GetGlobel(PTArVarGlobalAll pp,BI_INT32 code)
{
    BI_INT32 IIIlIIIlIl = pp->BI_Internal->GlobelPtr;
    BI_INT32 lllllIIIIl,IlIIIlIllI;
    BI_UINT16 llIllllIIl,IIIIlIlllI;
    BI_UBYTE llIIlIlllI,llIlIlllIl;
    BI_UINT16 lllIllIlIl,StrokeNo,IlllIIlIlI,TableNo;
    BI_UINT32 V,H,S,lIlIlllIllI;
    BI_UBYTE lIlIllIIIl;

    
    if(IIIlIIIlIl == -1) return 0;   

    lllllIIIIl = (code/BI_GLOBEL_TABLE_BLOCK_NUM)*4+12;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,IIIlIIIlIl+lllllIIIIl, 4, (BI_VOID*)&lllllIIIIl);
    lllllIIIIl = (BI_INT32)ConvertDWORD((BI_UBYTE*)&lllllIIIIl);
    if(lllllIIIIl==-1) return 0; 
    IlIIIlIllI = lllllIIIIl+((code%BI_GLOBEL_TABLE_BLOCK_NUM)*
BI_GLOBEL_TABLE_BLOCK_INDEX_SIZE);
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,IIIlIIIlIl+IlIIIlIllI, 2, (BI_VOID*)&llIllllIIl);
    IlIIIlIllI = (BI_INT32)ConvertWORD((BI_UBYTE*)&llIllllIIl);
    if(IlIIIlIllI==0x7fff) return 0;
    IlIIIlIllI += lllllIIIIl;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,IIIlIIIlIl+IlIIIlIllI, 1, (BI_VOID*)&llIIlIlllI);
    if(IIllIllIlIl(llIIlIlllI))
    {
        llIllllIIl = (BI_UINT16)(llIIlIlllI<<8);
        llIlIlllIl = (BI_UBYTE)IlIIllIIII(llIllllIIl);
        switch(llIlIlllIl)
        {
            case BI_GLOBEL_ATTR_TYPE_CHAR_ATTR:
#if BI_BITMAP_EMBOLDEN_SUPPORT
                llIllllIIl = (llIIlIlllI<<8)&0xff00;
                if(llIlIllIll(llIllllIIl))
                    pp->BI_Internal->NoEmboldenFlag = 1;
#endif
            break;
        }
    }else{
        lllIllIlIl = (BI_UINT16)lIIIlIIllII(llIIlIlllI);
        IIIIlIlllI=0;
        while(IIIIlIlllI<lllIllIlIl)
        {
            pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,IIIlIIIlIl+IlIIIlIllI+1+(IIIIlIlllI*2), 2, (BI_VOID*)&
llIllllIIl);
            llIllllIIl = (BI_UINT16)ConvertWORD((BI_UBYTE*)&llIllllIIl);
            llIlIlllIl = (BI_UBYTE)IlIIllIIII(llIllllIIl);
            switch(llIlIlllIl)
            {
                case BI_GLOBEL_ATTR_TYPE_MONO_STROKE_WIDTH:
                    StrokeNo = IllIIIIIlll(llIllllIIl);
                    StrokeNo--;
                    IlllIIlIlI = IIlIIllIllI(llIllllIIl);
                    TableNo = IIlIIlIIllI(llIllllIIl);
                    if(pp->BI_Internal->Height == pp->BI_Internal->Width)
                    {
                        Ar_BI_GetStrokeWidth(pp,pp->BI_Internal->Height,(
BI_UINT32)TableNo,&V,&H,&S);
                    }else{
                        Ar_BI_GetStrokeWidth(pp,pp->BI_Internal->Height,(
BI_UINT32)TableNo,&V,&lIlIlllIllI,&S);
                        Ar_BI_GetStrokeWidth(pp,pp->BI_Internal->Width,(
BI_UINT32)TableNo,&lIlIlllIllI,&H,&S);
                    }
                    if(pp->Strokes[StrokeNo].StatusIndex==(BI_UBYTE)0xff)
                    {   
                        lIlIllIIIl = (BI_UBYTE)pp->StatusCount;
                        if(++pp->StatusCount>BI_MAX_STATUS-1) return 
BI_ERROR_INSUFFICIENT_HINTING_BUFFER;
                        pp->Strokes[StrokeNo].StatusIndex = lIlIllIIIl;
                        lIIIllllIl(pp,lIlIllIIIl);
                    }else
                        lIlIllIIIl = pp->Strokes[StrokeNo].StatusIndex;

                    if(pp->Status[lIlIllIIIl].BoldValueV[IlllIIlIlI]==0)
                        pp->Status[lIlIllIIIl].BoldValueV[IlllIIlIlI] = (
BI_UBYTE)V;
                    if(pp->Status[lIlIllIIIl].BoldValueH[IlllIIlIlI]==0)
                        pp->Status[lIlIllIIIl].BoldValueH[IlllIIlIlI] = (
BI_UBYTE)H;
                    if(pp->Status[lIlIllIIIl].BoldValueS[IlllIIlIlI]==0)
                        pp->Status[lIlIllIIIl].BoldValueS[IlllIIlIlI] = (
BI_UBYTE)S;
                    break;
                case BI_GLOBEL_ATTR_TYPE_CHAR_ATTR:
#if BI_BITMAP_EMBOLDEN_SUPPORT
                    if(llIlIllIll(llIllllIIl))
                        pp->BI_Internal->NoEmboldenFlag = 1;
#endif
                    break;
            }
            IIIIlIlllI++;
        }
    }
        
    return 1;
}



BI_INT16 Ar_BI_GetGlobel_NoEmboldenFlag(PTArVarGlobalAll pp,BI_INT32 code)
{
    BI_INT32 IIIlIIIlIl = pp->BI_Internal->GlobelPtr;
    BI_INT32 lllllIIIIl,IlIIIlIllI;
    BI_UINT16 llIllllIIl,IIIIlIlllI;
    BI_UBYTE llIIlIlllI,llIlIlllIl;
    BI_UINT16 lllIllIlIl,StrokeNo,IlllIIlIlI,TableNo;
    BI_UINT32 V,H,S,lIlIlllIllI;
    BI_UBYTE lIlIllIIIl;

    
    if(IIIlIIIlIl == -1) return 0;   

    lllllIIIIl = (code/BI_GLOBEL_TABLE_BLOCK_NUM)*4+12;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,IIIlIIIlIl+lllllIIIIl, 4, (BI_VOID*)&lllllIIIIl);
    lllllIIIIl = (BI_INT32)ConvertDWORD((BI_UBYTE*)&lllllIIIIl);
    if(lllllIIIIl==-1) return 0; 
    IlIIIlIllI = lllllIIIIl+((code%BI_GLOBEL_TABLE_BLOCK_NUM)*
BI_GLOBEL_TABLE_BLOCK_INDEX_SIZE);
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,IIIlIIIlIl+IlIIIlIllI, 2, (BI_VOID*)&llIllllIIl);
    IlIIIlIllI = (BI_INT32)ConvertWORD((BI_UBYTE*)&llIllllIIl);
    if(IlIIIlIllI==0x7fff) return 0;
    IlIIIlIllI += lllllIIIIl;
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,IIIlIIIlIl+IlIIIlIllI, 1, (BI_VOID*)&llIIlIlllI);
    if(IIllIllIlIl(llIIlIlllI))
    {
        llIllllIIl = (BI_UINT16)(llIIlIlllI<<8);
        llIlIlllIl = (BI_UBYTE)IlIIllIIII(llIllllIIl);
        switch(llIlIlllIl)
        {
            case BI_GLOBEL_ATTR_TYPE_CHAR_ATTR:
#if BI_BITMAP_EMBOLDEN_SUPPORT
                llIllllIIl = (llIIlIlllI<<8)&0xff00;
                if(llIlIllIll(llIllllIIl))
                    pp->BI_Internal->NoEmboldenFlag = 1;
#endif
            break;
        }
    }else{
        lllIllIlIl = (BI_UINT16)lIIIlIIllII(llIIlIlllI);
        IIIIlIlllI=0;
        while(IIIIlIlllI<lllIllIlIl)
        {
            pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,IIIlIIIlIl+IlIIIlIllI+1+(IIIIlIlllI*2), 2, (BI_VOID*)&
llIllllIIl);
            llIllllIIl = (BI_UINT16)ConvertWORD((BI_UBYTE*)&llIllllIIl);
            llIlIlllIl = (BI_UBYTE)IlIIllIIII(llIllllIIl);
            switch(llIlIlllIl)
            {
                case BI_GLOBEL_ATTR_TYPE_CHAR_ATTR:
#if BI_BITMAP_EMBOLDEN_SUPPORT
                    if(llIlIllIll(llIllllIIl))
                        pp->BI_Internal->NoEmboldenFlag = 1;
#endif
                    break;
            }
            IIIIlIlllI++;
        }
    }

    return 1;
}


void IIIIlIlIlll(BI_UBYTE* llIIIlllll,BI_INT16 IIIlIIIIIl,BI_INT16 IlIIIIlIII,
BI_INT16 pitch,BI_INT16 IIIIllIIIl,BI_INT16 lllIllIIII,BI_INT16 IlIllllllI,
BI_INT16 llIlIlIlll)
{
    BI_INT16 IIIIlIlllI,lIIlIIIlll,lIlllIlIIl;
    BI_BYTE IIIlIlllll;

    MFONT_UNUSED(IIIlIIIIIl);
    MFONT_UNUSED(llIlIlIlll);

    for(IIIIlIlllI=(BI_INT16)(IlIllllllI-1+lllIllIIII);IIIIlIlllI>=lllIllIIII;
IIIIlIlllI--){
      for(lIIlIIIlll=(BI_INT16)(pitch-1+IIIIllIIIl);lIIlIIIlll>=IIIIllIIIl;
lIIlIIIlll--){
        IIIlIlllll=*(llIIIlllll+lIIlIIIlll+(IIIIlIlllI*pitch));
        for(lIlllIlIIl=7;lIlllIlIIl>=0;lIlllIlIIl--){
          if((lIIlIIIlll*8)+lIlllIlIIl+1>IlIIIIlIII)
            continue;
          if((BI_BYTE)((IIIlIlllll<<lIlllIlIIl)&0x80)==(BI_BYTE)0x80)
            *(llIIIlllll+(lIIlIIIlll*8)+lIlllIlIIl+(IIIIlIlllI*IlIIIIlIII))=(
BI_UBYTE)255;
          else
            *(llIIIlllll+(lIIlIIIlll*8)+lIlllIlIIl+(IIIIlIlllI*IlIIIIlIII))=0;
        }
      }
    }
}





BI_INT16 DrawCharB(PTArVarGlobalAll pp)
{
    BI_UINT16 lllIllIllI,IllIllIlll,llllIlIIll,IlllIIIIll;
    BI_INT16 IIIIllIIIl,lllIllIIII,dx,dy,IllllllIlI;
    BI_UINT16 a,IlIllIIIIl;
    BI_INT16 lllIIIIlll,IIIIlIlllI;
    BI_UINT16 lIIlIlIIlI;
    BI_UINT16 IIllllIIlI;
    BI_Raster_Params IIlllIlIlI;
    BI_BYTE **lllIIlIlll,**IlIlIlIlllI; 
    BI_INT16 lllllllIIl=0;
    BI_UBYTE lIlIllIIIl;
    BI_UBYTE *lIIIlIlllIl=Ar_NULL;
#if !BI_STROKE_NO_COMPRESS
	BI_INT16 lIllllIIll;
#endif
    BI_UBYTE *ptr;
    BI_INT16 error = 1; 
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    BI_INT32 llIllIllll;
    BI_BYTE  llllllIIll;
#endif

    if(pp->BI_Internal->GrayLevel == 2)
        pp->BI_Internal->raster_func.raster_reset((BI_Raster)pp->BI_Internal->
raster,lIIIlIlllIl,
            (BI_INT32)pp->BI_Internal->Height>pp->BI_Internal->Width?pp->
BI_Internal->Height:pp->BI_Internal->Width);

#if BI_TRANSFORM_SUPPORT
    IIlllIlIlI.matrix.xx = pp->BI_Internal->matrix.xx;
    IIlllIlIlI.matrix.xy = pp->BI_Internal->matrix.xy;
    IIlllIlIlI.matrix.yx = pp->BI_Internal->matrix.yx;
    IIlllIlIlI.matrix.yy = pp->BI_Internal->matrix.yy;
#endif
    if(pp->ClearRasterFlag == 1)
    {
        IIlllIlIlI.ClearFlag = 1;
    }else{
        IIlllIlIlI.ClearFlag = 0;
    }
   
   
   if(pp->BI_Internal->CoordMode==1) 
   {
       pp->BI_Internal->OffsetX = (BI_INT16)(pp->BI_Internal->OffsetX - pp->
BI_Internal->orgx);
       pp->BI_Internal->OffsetY = (BI_INT16)(pp->BI_Internal->OffsetY - pp->
BI_Internal->orgy);
   }

   if((pp->style_flag&BI_STYLE_BOLD)&&(pp->BI_Internal->
fix_pitch_move_glyph_when_bold_flags))
   {
       pp->BI_Internal->OffsetX -= (pp->BI_Internal->BoldH - pp->BI_Internal->
RegularBoldH);
       pp->BI_Internal->OffsetY -= (pp->BI_Internal->BoldV - pp->BI_Internal->
RegularBoldV);
   }



    if(pp->BI_Internal->DeletePointCount > 0 )
    {
        IIIIlIlllI=0;
        while(IIIIlIlllI<pp->BI_Internal->DeletePointCount)
        {
#if BI_BEARING_POSITION_SUPPORT
            IIIIllIIIl = (BI_INT16)(pp->BI_Internal->DeletePoints[IIIIlIlllI*2]-
pp->BI_Internal->BearingX);
            lllIllIIII = (BI_INT16)(pp->BI_Internal->DeletePoints[(IIIIlIlllI*2)
+1]);
#else
            IIIIllIIIl = pp->BI_Internal->DeletePoints[IIIIlIlllI*2];
            lllIllIIII = pp->BI_Internal->DeletePoints[(IIIIlIlllI*2)+1];
#endif
            IIIIllIIIl = (BI_INT16)(IIIIllIIIl + pp->BI_Internal->OffsetX);
            lllIllIIII = (BI_INT16)(lllIllIIII + pp->BI_Internal->OffsetY);

            if(((IIIIllIIIl<0)||(IIIIllIIIl>=pp->BuffWidth)) ||
               ((lllIllIIII<0)||(lllIllIIII>=pp->BuffHeight))||
               ((pp->bitmap[lllIllIIII * pp->pitch + (((IIIIllIIIl+8)>>3)-1)])&(
1<<(7-(IIIIllIIIl%8))) ))
            {
                pp->BI_Internal->DeletePointCount--;
                pp->BI_Internal->DeletePoints[IIIIlIlllI*2] = pp->BI_Internal->
DeletePoints[pp->BI_Internal->DeletePointCount*2];
                pp->BI_Internal->DeletePoints[(IIIIlIlllI*2)+1] = pp->
BI_Internal->DeletePoints[(pp->BI_Internal->DeletePointCount*2)+1];
            }else
                IIIIlIlllI++;
        }
    }
  

    IIllllIIlI = 0;
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    llIllIllll = 0;
#endif

    for(lllIIIIlll=0;lllIIIIlll<pp->StrokeCount;lllIIIIlll++)
    {
        lIlIllIIIl = pp->Strokes[lllIIIIlll].StatusIndex;
        pp->Strokes[lllIIIIlll].StatusIndex=(BI_UBYTE)0xff; 
        if ( (lIlIllIIIl != 0xff) && (pp->Status[lIlIllIIIl].StrokeAdj[0] == 
BI_STROKE_STATUS_NOT_AVAILABLE) )
        {
            continue;
        }
#if BI_STROKE_NO_COMPRESS
        
        pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(pp->BI_Internal->glyph+((pp->Strokes[
lllIIIIlll].StrokeNo-1)*4)), 4, (BI_VOID*)&lllllIlIlll);
        lllllIlIlll = ConvertDWORD((BI_UBYTE*)&lllllIlIlll);
        ptr = pp->BI_Internal->glyph+lllllIlIlll-12;
#else
        lIllllIIll = (BI_INT16)lIllllllllI(pp, pp->Strokes[lllIIIIlll].StrokeNo-
1,(BI_UBYTE *)pp->GlyphDataBuffer,(BI_UBYTE *)(((BI_INT32)pp->BI_Internal->glyph
)-12));
        if(lIllllIIll > BI_GLYPH_BUFFER_SIZE)
        {
            return BI_ERROR_INSUFFICIENT_GLYPH_BUFFER_SIZE;
        }
        ptr = (BI_UBYTE *)pp->GlyphDataBuffer;
#endif
        a =(BI_UINT16)ptr[0];
        IlIllIIIIl =(BI_UINT16)ptr[1];
        lIIlIlIIlI =(BI_UINT16)ptr[2];
        IIllllIIlI =(BI_UINT16)ptr[3];
        ptr+=4;

        
        lllIllIllI = (BI_UINT16)a;
        IllIllIlll = (BI_UINT16)IlIllIIIIl;
        llllIlIIll  = pp->Strokes[lllIIIIlll].px;
        IlllIIIIll  = pp->Strokes[lllIIIIlll].py; 
        if(lIlIllIIIl != 0xff)
            IllllllIlI = pp->Status[lIlIllIIIl].StrokeAdj[0];
        else
            IllllllIlI = 0;
        lllllIlllIl((BI_INT16)pp->BI_Internal->Org_Height,(BI_INT16)pp->
BI_Internal->Org_Width,(BI_INT16)llllIlIIll,(BI_INT16)IlllIIIIll,(BI_INT16)
lllIllIllI,(BI_INT16)IllIllIlll,IllllllIlI,&IIIIllIIIl,&lllIllIIII,&dx,&dy);
        
        if(lIlIllIIIl != 0xff)
        {
            switch (pp->Status[lIlIllIIIl].StrokeAdj[0])
            {
                case 0: dx = 0; dy = 0; break;
                case 1: dx =-1; dy = 0; break;
                case 2: dx = 1; dy = 0; break;
                case 3: dx = 0; dy =-1; break;
                case 4: dx = 0; dy = 1; break;
                case 5: dx =-1; dy =-1; break;
                case 6: dx = 1; dy =-1; break;
                case 7: dx =-1; dy = 1; break;
                case 8: dx = 1; dy = 1; break;
                default:
                   dx = dy = 0;
            }
            if(lIIlIlIIlI) 
            {
                pp->Status[lIlIllIIIl].KeyPointAdjX = 0;
                pp->Status[lIlIllIIIl].KeyPointAdjY = 0;
            }
            IIlllIlIlI.dx=(BI_INT16)(dx + pp->Status[lIlIllIIIl].KeyPointAdjX);
            IIlllIlIlI.dy=(BI_INT16)(dy + pp->Status[lIlIllIIIl].KeyPointAdjY);
            lllIIlIlll = (BI_BYTE**)&pp->Status[lIlIllIIIl].ControlPointAdjX;
            IlIlIlIlllI = (BI_BYTE**)&pp->Status[lIlIllIIIl].ControlPointAdjY;
            if((pp->style_flag & BI_STYLE_BOLD) && (pp->BI_Internal->
NoEmboldenFlag))
            {
                if(!pp->Status[lIlIllIIIl].BoldValueV[0])
                    pp->Status[lIlIllIIIl].BoldValueV[0] = pp->BI_Internal->
RegularBoldV;
                if(!pp->Status[lIlIllIIIl].BoldValueH[0])
                    pp->Status[lIlIllIIIl].BoldValueH[0] = pp->BI_Internal->
RegularBoldH;
                if(!pp->Status[lIlIllIIIl].BoldValueS[0])
                    pp->Status[lIlIllIIIl].BoldValueS[0] = pp->BI_Internal->
RegularBoldS;
            }else{
                if(!pp->Status[lIlIllIIIl].BoldValueV[0])
                    pp->Status[lIlIllIIIl].BoldValueV[0] = pp->BI_Internal->
BoldV;
                if(!pp->Status[lIlIllIIIl].BoldValueH[0])
                    pp->Status[lIlIllIIIl].BoldValueH[0] = pp->BI_Internal->
BoldH;
                if(!pp->Status[lIlIllIIIl].BoldValueS[0])
                    pp->Status[lIlIllIIIl].BoldValueS[0] = pp->BI_Internal->
BoldS;
            }
        }else{
            dx = dy = 0;
            IIlllIlIlI.dx=0;
            IIlllIlIlI.dy=0;
            lllIIlIlll = (BI_BYTE**)&pp->Status[BI_MAX_STATUS-1].
ControlPointAdjX; 
            IlIlIlIlllI = (BI_BYTE**)&pp->Status[BI_MAX_STATUS-1].
ControlPointAdjY; 
            if((pp->style_flag & BI_STYLE_BOLD) && (pp->BI_Internal->
NoEmboldenFlag))
            {
                IIlllIlIlI.BoldV = pp->BI_Internal->RegularBoldV;
                IIlllIlIlI.BoldH = pp->BI_Internal->RegularBoldH;
                IIlllIlIlI.BoldS = pp->BI_Internal->RegularBoldS;
            }else{
                IIlllIlIlI.BoldV = pp->BI_Internal->BoldV;
                IIlllIlIlI.BoldH = pp->BI_Internal->BoldH;
                IIlllIlIlI.BoldS = pp->BI_Internal->BoldS;
            }
        }
        IIlllIlIlI.x = IIIIllIIIl;
        IIlllIlIlI.y = lllIllIIII;
        IIlllIlIlI.height = (BI_INT16)pp->BI_Internal->Height;
        IIlllIlIlI.width = (BI_INT16)pp->BI_Internal->Width;
        IIlllIlIlI.pitch = pp->pitch;
        IIlllIlIlI.BufferWidth = pp->BuffWidth;
        IIlllIlIlI.BufferHeight = pp->BuffHeight;
        IIlllIlIlI.target = pp->bitmap;
#if BI_BEARING_POSITION_SUPPORT
        IIlllIlIlI.bearingx = pp->BI_Internal->BearingX;
        IIlllIlIlI.bearingy = pp->BI_Internal->BearingY;
#endif        
        IIlllIlIlI.OffsetX = pp->BI_Internal->OffsetX;
        IIlllIlIlI.OffsetY = pp->BI_Internal->OffsetY;
        IIlllIlIlI.cdx = (BI_BYTE**)&lllIIlIlll;          
        IIlllIlIlI.cdy = (BI_BYTE**)&IlIlIlIlllI;          
        IIlllIlIlI.flags = lIIlIlIIlI;

        if(lIIlIlIIlI) lllllllIIl = 1;
        
            IIlllIlIlI.base_size = pp->BI_Internal->BaseSize;

        if(lllllllIIl&&(pp->BI_Internal->GrayLevel==2)&&(lllIIIIlll>0)) 
            pp->BI_Internal->raster_func.raster_done((BI_Raster)pp->BI_Internal
->raster);

        for(IIIIlIlllI=0;IIIIlIlllI<IIllllIIlI;IIIIlIlllI++)
        {
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
            if((pp->BI_Internal->GrayLevel==2)&&(!lllllllIIl))
            {
                IIlllIlIlI.StrokeWidth = 15;
                if(pp->BI_Internal->GWidthPtr!=-1)
                {
                    llllllIIll = pp->Status->Gray_Stroke_Width_Buffer[llIllIllll
>>2];
                    switch(llIllIllll%4)
                    {
                        case 0: llllllIIll = (BI_BYTE)((llllllIIll>>6)&0x3); 
break;
                        case 1: llllllIIll = (BI_BYTE)((llllllIIll>>4)&0x3); 
break;
                        case 2: llllllIIll = (BI_BYTE)((llllllIIll>>2)&0x3); 
break;
                        case 3: llllllIIll = (BI_BYTE)(llllllIIll&0x3);      
break;
                    }
                    switch(llllllIIll)
                    {
                        case 0: IIlllIlIlI.StrokeWidth = pp->BI_Internal->
Gray_Stroke_Width00_Mapping_Value; break;
                        case 1: IIlllIlIlI.StrokeWidth = pp->BI_Internal->
Gray_Stroke_Width01_Mapping_Value; break;
                        case 2: IIlllIlIlI.StrokeWidth = pp->BI_Internal->
Gray_Stroke_Width10_Mapping_Value; break;
                        case 3: IIlllIlIlI.StrokeWidth = pp->BI_Internal->
Gray_Stroke_Width11_Mapping_Value; break;
                    }
                    llIllIllll++;
                    if(llIllIllll > BI_GRAY_ADJ_MAX_STROKE_BUFFER*4)
                        return BI_ERROR_GRAY_ADJ_STROKE_BUFFER_OVERFLOW;
                }
            }
#endif
            if((lIlIllIIIl != 0xff)&&(pp->Status[lIlIllIIIl].SubstrokeAdjFlag ==
 BI_STROKE_STATUS_SUBSTROKE_ADJUESTMENT))
            {
                switch (pp->Status[lIlIllIIIl].StrokeAdj[IIIIlIlllI+1])
                {
                    case 0: IIlllIlIlI.dx = (BI_INT16)(dx + pp->Status[
lIlIllIIIl].KeyPointAdjX);   IIlllIlIlI.dy = (BI_INT16)(dy + pp->Status[
lIlIllIIIl].KeyPointAdjY);   break;
                    case 1: IIlllIlIlI.dx = (BI_INT16)(dx + pp->Status[
lIlIllIIIl].KeyPointAdjX-1); IIlllIlIlI.dy = (BI_INT16)(dy + pp->Status[
lIlIllIIIl].KeyPointAdjY);   break;
                    case 2: IIlllIlIlI.dx = (BI_INT16)(dx + pp->Status[
lIlIllIIIl].KeyPointAdjX+1); IIlllIlIlI.dy = (BI_INT16)(dy + pp->Status[
lIlIllIIIl].KeyPointAdjY);   break;
                    case 3: IIlllIlIlI.dx = (BI_INT16)(dx + pp->Status[
lIlIllIIIl].KeyPointAdjX);   IIlllIlIlI.dy = (BI_INT16)(dy + pp->Status[
lIlIllIIIl].KeyPointAdjY-1); break;
                    case 4: IIlllIlIlI.dx = (BI_INT16)(dx + pp->Status[
lIlIllIIIl].KeyPointAdjX);   IIlllIlIlI.dy = (BI_INT16)(dy + pp->Status[
lIlIllIIIl].KeyPointAdjY+1); break;
                    case 5: IIlllIlIlI.dx = (BI_INT16)(dx + pp->Status[
lIlIllIIIl].KeyPointAdjX-1); IIlllIlIlI.dy = (BI_INT16)(dy + pp->Status[
lIlIllIIIl].KeyPointAdjY-1); break;
                    case 6: IIlllIlIlI.dx = (BI_INT16)(dx + pp->Status[
lIlIllIIIl].KeyPointAdjX+1); IIlllIlIlI.dy = (BI_INT16)(dy + pp->Status[
lIlIllIIIl].KeyPointAdjY-1); break;
                    case 7: IIlllIlIlI.dx = (BI_INT16)(dx + pp->Status[
lIlIllIIIl].KeyPointAdjX-1); IIlllIlIlI.dy = (BI_INT16)(dy + pp->Status[
lIlIllIIIl].KeyPointAdjY+1); break;
                    case 8: IIlllIlIlI.dx = (BI_INT16)(dx + pp->Status[
lIlIllIIIl].KeyPointAdjX+1); IIlllIlIlI.dy = (BI_INT16)(dy + pp->Status[
lIlIllIIIl].KeyPointAdjY+1); break;
                }
            }

            if(lIlIllIIIl != 0xff)
            {
                if((pp->style_flag & BI_STYLE_BOLD) && (!pp->BI_Internal->
NoEmboldenFlag))
                {
                    if(pp->Status[lIlIllIIIl].BoldValueV[IIIIlIlllI+1])
                        IIlllIlIlI.BoldV = pp->Status[lIlIllIIIl].BoldValueV[
IIIIlIlllI+1] + pp->BI_Internal->BoldV - pp->BI_Internal->RegularBoldV;
                    else
                        IIlllIlIlI.BoldV = pp->Status[lIlIllIIIl].BoldValueV[0];
                    if(pp->Status[lIlIllIIIl].BoldValueH[IIIIlIlllI+1])
                        IIlllIlIlI.BoldH = pp->Status[lIlIllIIIl].BoldValueH[
IIIIlIlllI+1] + pp->BI_Internal->BoldH - pp->BI_Internal->RegularBoldH;
                    else
                        IIlllIlIlI.BoldH = pp->Status[lIlIllIIIl].BoldValueH[0];
                    if(pp->Status[lIlIllIIIl].BoldValueS[IIIIlIlllI+1])
                        IIlllIlIlI.BoldS = pp->Status[lIlIllIIIl].BoldValueS[
IIIIlIlllI+1] + pp->BI_Internal->BoldS - pp->BI_Internal->RegularBoldS;
                    else
                        IIlllIlIlI.BoldS = pp->Status[lIlIllIIIl].BoldValueS[0];
                }else{
                    if(pp->Status[lIlIllIIIl].BoldValueV[IIIIlIlllI+1])
                        IIlllIlIlI.BoldV = pp->Status[lIlIllIIIl].BoldValueV[
IIIIlIlllI+1];
                    else
                        IIlllIlIlI.BoldV = pp->Status[lIlIllIIIl].BoldValueV[0];
                    if(pp->Status[lIlIllIIIl].BoldValueH[IIIIlIlllI+1])
                        IIlllIlIlI.BoldH = pp->Status[lIlIllIIIl].BoldValueH[
IIIIlIlllI+1];
                    else
                        IIlllIlIlI.BoldH = pp->Status[lIlIllIIIl].BoldValueH[0];
                    if(pp->Status[lIlIllIIIl].BoldValueS[IIIIlIlllI+1])
                        IIlllIlIlI.BoldS = pp->Status[lIlIllIIIl].BoldValueS[
IIIIlIlllI+1];
                    else
                        IIlllIlIlI.BoldS = pp->Status[lIlIllIIIl].BoldValueS[0];
                }
            }
            IIlllIlIlI.ras_count = (BI_UINT16)ptr[0];
 			ptr++;
            IIlllIlIlI.source = (BI_BYTE*)ptr;
             
            ptr+=IIlllIlIlI.ras_count*6;
            pp->BI_Internal->raster_func.raster_render((BI_Raster)pp->
BI_Internal->raster,(BI_Raster_Params*)&IIlllIlIlI);
            if(lllllllIIl&&(pp->BI_Internal->GrayLevel == 2)) 
                pp->BI_Internal->raster_func.raster_reset((BI_Raster)pp->
BI_Internal->raster,lIIIlIlllIl,
                    (BI_INT32)pp->BI_Internal->Height>pp->BI_Internal->Width?pp
->BI_Internal->Height:pp->BI_Internal->Width);
        }
    }

    if(!lllllllIIl&&(pp->BI_Internal->GrayLevel==2)&&(IIllllIIlI>0)) 
        pp->BI_Internal->raster_func.raster_done((BI_Raster)pp->BI_Internal->
raster);

    
    if(pp->BI_Internal->AddPointCount > 0 )
    {
        for(IIIIlIlllI=0;IIIIlIlllI<pp->BI_Internal->AddPointCount;IIIIlIlllI++)
        {
#if BI_BEARING_POSITION_SUPPORT
            IIIIllIIIl = (BI_INT16)(pp->BI_Internal->AddPoints[IIIIlIlllI*2]-pp
->BI_Internal->BearingX);
            if(IIIIllIIIl<0) continue;
            lllIllIIII = (BI_INT16)(pp->BI_Internal->AddPoints[IIIIlIlllI*2+1]);
            if(lllIllIIII<0) continue;
#else
            IIIIllIIIl = pp->BI_Internal->AddPoints[IIIIlIlllI*2];
            lllIllIIII = pp->BI_Internal->AddPoints[IIIIlIlllI*2+1];
#endif
            IIIIllIIIl = (BI_INT16)(IIIIllIIIl + pp->BI_Internal->OffsetX);
            lllIllIIII = (BI_INT16)(lllIllIIII + pp->BI_Internal->OffsetY);
            if((IIIIllIIIl<0)||(IIIIllIIIl>=pp->BuffWidth)) { error=
BI_ERROR_GLYPH_TRUNCATION; continue;}
            if((lllIllIIII<0)||(lllIllIIII>=pp->BuffHeight)) { error=
BI_ERROR_GLYPH_TRUNCATION; continue;}
            pp->bitmap[lllIllIIII * pp->pitch + (((IIIIllIIIl+8)>>3)-1)] |= (
BI_BYTE)(1<<(7-(IIIIllIIIl%8)));
        }
    }

    if(pp->BI_Internal->DeletePointCount > 0 )
    {
        for(IIIIlIlllI=0;IIIIlIlllI<pp->BI_Internal->DeletePointCount;IIIIlIlllI
++)
        {
#if BI_BEARING_POSITION_SUPPORT
            IIIIllIIIl = (BI_INT16)(pp->BI_Internal->DeletePoints[IIIIlIlllI*2]-
pp->BI_Internal->BearingX);
            lllIllIIII = (BI_INT16)(pp->BI_Internal->DeletePoints[IIIIlIlllI*2+1
]);
#else
            IIIIllIIIl = pp->BI_Internal->DeletePoints[IIIIlIlllI*2];
            lllIllIIII = pp->BI_Internal->DeletePoints[IIIIlIlllI*2+1];
#endif
            IIIIllIIIl = (BI_INT16)(IIIIllIIIl + pp->BI_Internal->OffsetX);
            lllIllIIII = (BI_INT16)(lllIllIIII + pp->BI_Internal->OffsetY);
            if((IIIIllIIIl<0)||(IIIIllIIIl>=pp->BuffWidth)) { error=
BI_ERROR_GLYPH_TRUNCATION; continue;}
            if((lllIllIIII<0)||(lllIllIIII>=pp->BuffHeight)){ error=
BI_ERROR_GLYPH_TRUNCATION; continue;}
            pp->bitmap[lllIllIIII * pp->pitch + (((IIIIllIIIl+8)>>3)-1)] &= (
BI_BYTE)(0xff-(1<<(7-(IIIIllIIIl%8))));
        }
    }

    if(pp->BI_Internal->flags&BI_FONT_FLAG_BITMAP_1BIT_TO_8BIT)
    {
        IIIIlIlIlll((BI_UBYTE*)pp->bitmap,              
                        (BI_INT16)pp->BuffHeight,           
                        (BI_INT16)pp->BuffWidth,            
                        (BI_INT16)pp->pitch,
                        (BI_INT16)pp->BI_Internal->OffsetX, 
                        (BI_INT16)pp->BI_Internal->OffsetY, 
                        (BI_INT16)pp->BI_Internal->Height,  
                        (BI_INT16)pp->BI_Internal->Width);  
    }

    return error;

}





