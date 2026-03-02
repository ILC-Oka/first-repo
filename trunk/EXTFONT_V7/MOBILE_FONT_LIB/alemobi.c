




#include "bi_lib.h"
#include "aledef.h"


#ifndef NULL
#define NULL 0
#endif


#define lIlIIllllI  TArFontInfo *IlIlllIIII = (TArFontInfo *) \
GetFontDriverWorkBuffer (WorkBuf);


#ifdef __cplusplus
extern "C"
 {
#endif

extern long ArInitFont(PTArFontInfo ArFontInfo);
extern long ArSetFont(PTArFontInfo ArFontInfo);
extern long ArGetFont(PTArFontInfo ArFontInfo,PTArCharInfo,long GetMode);

         
        

                BI_UINT32 lIlIlIIIIl(BI_UBYTE *InArray)
                {
                        return  (
                                  ( (((BI_UINT32)InArray[0])) & 0x000000ff ) |
                                  ( (((BI_UINT32)InArray[1]) << 8) & 0x0000ff00 
)
                                );
                }

        BI_UINT32 IIlIllllIlI(TArFontInfo *lIlIlllIll,char *WorkBuf)
        {
            ALE_PREPARE_WORKBUFFER

            BI_INT32 lIIlllIIIll;
            BI_BYTE IIIIIIIlIII[4] = {'L','E','X','M'};

            if(WInfo->ExtTableOffset == -1 ||WInfo->FontID != lIlIlllIll->ID )
            {
                lIIlllIIIll = ArGetExtTableOffset(lIlIlllIll,IIIIIIIlIII);
                WInfo->FontID = lIlIlllIll->ID;                
                if(lIIlllIIIll<=0)
                {
                    WInfo->ExtTableOffset = 0;
                    return 0;
                }
                WInfo->ExtTableOffset = lIIlllIIIll;
            }

            return  WInfo->ExtTableOffset;
        }

        
         ALE_INT16 IlIIllIIIlI(BI_UINT16 code,BI_INT16 * llIIIIlIlII,BI_INT16 *
IIllIIlllll,BI_INT16 *llIIllIllIl, TArFontInfo *lIlIlllIll,char *WorkBuf)
         {

            BIGetDataFunc lIllIIlIII;
            BI_VOID* IlIlIlIIIl;
            BI_INT32 IlIlIllllI,error;
            BI_INT16 IIlIllllII,IllIllIIlI,IlIIIIIIll;
            BI_INT16 IIIIlIlllI,lIlIlIllII;
            BI_UINT16 IIIIlIllII=0;
            BI_UINT16 start,lllIlllIlI,IIllIlIIIl;

            (*llIIIIlIlII) = 0;
            (*IIllIIlllll) = 0;
            (*llIIllIllIl) = 0;

            IlIlIllllI = IIlIllllIlI(lIlIlllIll,WorkBuf);
            if(IlIlIllllI<=0)
                return 0;


            lIllIIlIII = lIlIlllIll->GetDataFunc.GetDataToBuffer;
            IlIlIlIIIl = lIlIlllIll->GetDataFunc.Instance;

            
            error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+12,2,&IIlIllllII); if(error
<0) goto IIlIIllIll;
            IIlIllllII = (BI_INT16) lIlIlIIIIl((BI_UBYTE*)&IIlIllllII);

            
            for(IIIIlIlllI=0;IIIIlIlllI<IIlIllllII;IIIIlIlllI++)
            {
                error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+14+IIIIlIlllI*4+2,2,&
IllIllIIlI); if(error<0) goto IIlIIllIll;
                IllIllIIlI = (BI_INT16) lIlIlIIIIl((BI_UBYTE*)&IllIllIIlI);
                if(lIlIlllIll->Width <= IllIllIIlI)
                {
                    error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+14+IIIIlIlllI*4,2,&
IIIIlIllII); if(error<0) goto IIlIIllIll;
                    IIIIlIllII = (BI_UINT16) lIlIlIIIIl((BI_UBYTE*)&IIIIlIllII);
                    break;
                }
            }

            if(IIIIlIllII==0)
                return 0;

            
            error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+IIIIlIllII,2,&IlIIIIIIll); 
if(error<0) goto IIlIIllIll;
            IlIIIIIIll = (BI_INT16) lIlIlIIIIl((BI_UBYTE*)&IlIIIIIIll);

            lIlIlIllII = 0;
            for(IIIIlIlllI=0;IIIIlIlllI< IlIIIIIIll;IIIIlIlllI++)
            {
                error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+IIIIlIllII+2+IIIIlIlllI
*6,2,&start); if(error<0) goto IIlIIllIll;
                start = (BI_UINT16) lIlIlIIIIl((BI_UBYTE*)&start);

                error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+IIIIlIllII+2+IIIIlIlllI
*6+2,2,&lllIlllIlI); if(error<0) goto IIlIIllIll;
                lllIlllIlI = (BI_UINT16) lIlIlIIIIl((BI_UBYTE*)&lllIlllIlI);

                if(code>=start && code<=lllIlllIlI)
                {
                    error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+IIIIlIllII+2+
IIIIlIlllI*6+4,2,&IIllIlIIIl); if(error<0) goto IIlIIllIll;
                    IIllIlIIIl = (BI_UINT16) lIlIlIIIIl((BI_UBYTE*)&IIllIlIIIl);

                    error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+IIIIlIllII+
IIllIlIIIl+(code-start)*6+(1-1)*2,2,&lIlIlIllII); if(error<0) goto IIlIIllIll;
                    lIlIlIllII = (BI_INT16) lIlIlIIIIl((BI_UBYTE*)&lIlIlIllII);
                    (*llIIIIlIlII) = (BI_INT16) ( lIlIlIllII * (lIlIlllIll->
Width) / 256);

                    error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+IIIIlIllII+
IIllIlIIIl+(code-start)*6+(2-1)*2,2,&lIlIlIllII); if(error<0) goto IIlIIllIll;
                    lIlIlIllII = (BI_INT16) lIlIlIIIIl((BI_UBYTE*)&lIlIlIllII);
                    (*IIllIIlllll) = (BI_INT16) (lIlIlIllII * (lIlIlllIll->Width
) / 256);

                    error = lIllIIlIII(IlIlIlIIIl,IlIlIllllI+IIIIlIllII+
IIllIlIIIl+(code-start)*6+(3-1)*2,2,&lIlIlIllII); if(error<0) goto IIlIIllIll;
                    lIlIlIllII = (BI_INT16) lIlIlIIIIl((BI_UBYTE*)&lIlIlIllII);
                    (*llIIllIllIl) = lIlIlIllII;

                    return 1;
                }

            }

            IIlIIllIll:
            return 0;
         }


         void llIllIlllII (TArCharInfo *IlIIIIlllll, AleFontMetrics *afm, 
TArFontInfo *lIlIlllIll, char *WorkBuf)
          {
             BI_INT16 lIIlIIlIII,IIlIlIIlll,lIIlIlIIIl;

             if ( IlIIIIlllll == NULL || afm == NULL || lIlIlllIll == NULL )
               return;

             afm-> outBufWidth= lIlIlllIll-> Width;
             afm-> outBufHeight = lIlIlllIll-> Height;
             afm-> Ascender = 0;
             afm-> OriginX =  0;  
                                  
             afm-> horiAdvance = IlIIIIlllll-> CharMetrics. Advance;

               
             IlIIllIIIlI(IlIIIIlllll->Code,&lIIlIIlIII,&IIlIlIIlll,&lIIlIlIIIl,
lIlIlllIll,WorkBuf);

             afm-> Extend1 = lIIlIIlIII;
             afm-> Extend2 = IIlIlIIlll;
          }

         


ALE_INT32 IlllIlIllII (ALE_UINT16 ucode, char *WorkBuf)
 {
   lIlIIllllI
   BI_INT32 lIIIllllll;

   if ( (lIIIllllll = ArGetGlyphIndex (IlIlllIIII, ucode)) < 0 )
     return -1;    

   if ( ArCheckGlyph (IlIlllIIII, (BI_UINT16) lIIIllllll) == 0 )
     return -1;    
   else
     return (ALE_INT32) lIIIllllll;
 }


                            
                            

                             #ifdef __ARPHIC_LAYOUTENGINE_THAI__
                                static ALE_INT16 IIlllIIlIIl []=
                                 {
                                   0,   0,   0,   0,   0,   0,   0,   0, 
                                   0,   0,   0,   0,   0,   0,   0,   0, 
                                   0,   0,   0,   0,   0,   0,   0,   0, 
                                   0, -40,   0, -26,   0, -26,   0, -26, 
                                   0, -26,   0,   0,   0,   0,   0,   0, 
                                   0,   0,   0,   0, -52,   0,   0,   0, 
                                   0
                                 };
                             #endif

                            static ALE_INT16 IIIIIIIIlII (ALE_UINT16 charCod, 
ALE_INT32 lIlllIlllIl)
                             {
                                #ifdef __ARPHIC_LAYOUTENGINE_THAI__
                                if ( charCod >= 0x0E00 && charCod <= 0x0E2F )
                                  return (ALE_INT16) (IIlllIIlIIl [charCod - 
0x0E00] * lIlllIlllIl / 256 );
                                #endif

                                return 0;

                             }


ALE_INT16 llllIIlllII (ALE_INT16 tcodetype, ALE_UINT16 charCod,
                                char *tFontBuf, AleFontMetrics *fm0, char *
WorkBuf)
 {
   lIlIIllllI

   TArCharInfo IllIllllIl;
   ALE_INT32 IIIIIIIIlI;
   ALE_INT32 llIIIIIIll;
   BI_INT32 lIIIllllll;
   BI_UINT16 IlIlIIlllI, IlllIlIlII;
   BI_INT16 lIIlIIlIII,IIlIlIIlll,lIIlIlIIIl;

   if ( tcodetype != 1 )   
     return ALE_ERROR_CODETYPE;

   if ( tFontBuf == NULL )  
    {

       
       
       
       
       lIIIllllll = charCod;

       IIIIIIIIlI = ArGetCharWidth (IlIlllIIII, (BI_UINT16) lIIIllllll);
       if ( IIIIIIIIlI >= 0 )
        {
           ArGetMinBmpBufferSize (IlIlllIIII, &IlIlIIlllI, &IlllIlIlII);

           if ( IlIlllIIII-> GrayLevel == 0 )
             IlIlIIlllI <<= 3;

           fm0-> outBufWidth = (ALE_INT16) IlIlIIlllI;
           fm0-> outBufHeight = (ALE_INT16) IlllIlIlII;
           fm0-> Ascender = 0;
           fm0-> OriginX = 0;
           fm0-> horiAdvance = (ALE_INT16) IIIIIIIIlI;
           
           IlIIllIIIlI(charCod,&lIIlIIlIII,&IIlIlIIlll,&lIIlIlIIIl,IlIlllIIII,
WorkBuf);
           fm0-> Extend1 = lIIlIIlIII;
           fm0-> Extend2 = IIlIlIIlll;


           return ALE_SUCCESS_GETFONT;
        }
       else
        {
          AleMemset (fm0, 0, sizeof (AleFontMetrics));
          return ALE_ERROR_GETFONT;
        }
    }

   if ( IlIlllIIII-> GrayLevel == 0 )
      llIIIIIIll = (IlIlllIIII-> Width + 7) / 8;
   else
      llIIIIIIll =  IlIlllIIII-> Width;

   IllIllllIl. Code = charCod;
   IllIllllIl. BmpBuff = (BI_BYTE*) tFontBuf;
   IllIllllIl. BuffWidthB = (BI_UINT16) llIIIIIIll;
   IllIllllIl. BuffHeight = IlIlllIIII-> Height;
   IllIllllIl. StartX = IllIllllIl. StartY = 0;

   IIIIIIIIlI =  ArGetFont (IlIlllIIII, &IllIllllIl, 0);

   if ( IIIIIIIIlI >= 0 )
    {
      llIllIlllII (&IllIllllIl, fm0, IlIlllIIII, WorkBuf);
      return ALE_SUCCESS_GETFONT;
    }
   else
    {
      AleMemset (fm0, 0, sizeof (AleFontMetrics));
      return ALE_ERROR_GETFONT;
    }
 }


void IllIIllIlIl (ALE_INT16 ABufferRowByteTotal,
                           ALE_INT16 ABufferColumnByteTotal, ALE_INT32 *x, 
ALE_INT32 *y, char *WorkBuf)
 {
   lIlIIllllI

     if ( IlIlllIIII-> GrayLevel == 0 )  
        *x = ABufferRowByteTotal * 8, *y =  ABufferColumnByteTotal;
     else  
        *x = ABufferRowByteTotal, *y =  ABufferColumnByteTotal;
 }

ALE_INT32 lllIllIlIll (char *WorkBuf)
 {
   lIlIIllllI

   
   
   BI_UINT16 IlIlIIlllI, IlllIlIlII;
   ArGetMinBmpBufferSize (IlIlllIIII, &IlIlIIlllI, &IlllIlIlII);
   if ( IlIlIIlllI > IlIlllIIII-> Width )
     return IlIlIIlllI;
   else
     return IlIlllIIII-> Width;
 }

ALE_INT32 lIlIIIIIIIl (char *WorkBuf)
 {
   lIlIIllllI

   
   

   BI_UINT16 IlIlIIlllI, IlllIlIlII;
   ArGetMinBmpBufferSize (IlIlllIIII, &IlIlIIlllI, &IlllIlIlII);
   if ( IlllIlIlII > IlIlllIIII-> Height )
     return IlllIlIlII;
   else
     return IlIlllIIII-> Height;
 }

ALE_UBYTE *IlllIIlllIl (char *WorkBuf)
 {
    return NULL;  
 }

ALE_INT32 IIIIlIIIlII (ALE_UINT16 ucode, char *WorkBuf)
 {
   lIlIIllllI

     
   IIIIIIIIlII (ucode, IlIlllIIII-> Width);
   return 0;
 }




ALE_INT32 IIIlIIlIllI (char *tFontBuf, ALE_INT16 ABufferRowByteTotal, ALE_INT16 
ABufferColumnByteTotal,
                                 ALE_INT16 tcodetype, ALE_UINT16 charCod,
                                 char *tCharFontBuf, AleFontMetrics *charfm,
                                 ALE_INT32 xstart, ALE_INT32 ystart, ALE_INT32 
xlimit, ALE_INT32 ylimit,
                                 ALE_INT32 need_or, ALE_INT32 rightcut, char *
WorkBuf)
 {
   lIlIIllllI
   TArCharInfo IllIllllIl;
   long IIIIIIIIlI;

           if ( xstart > xlimit )
             return 0;  

               
           else if ( xstart == xlimit && charfm-> horiAdvance > 0 )
             return 0;

           IllIllllIl. BmpBuff = (BI_BYTE*) tFontBuf;
           IllIllllIl. BuffWidthB = ABufferRowByteTotal;
           IllIllllIl. BuffHeight = ABufferColumnByteTotal;
           IllIllllIl. StartX = (BI_INT16) xstart;
           IllIllllIl. StartY = (BI_INT16) (ystart + ArGetBaselinePos (
IlIlllIIII));
           IllIllllIl. Code = charCod;
           IllIllllIl. flag = 0;
           IIIIIIIIlI = ArGetFont(IlIlllIIII, &IllIllllIl, 0);
           

           if ( IIIIIIIIlI == BI_ERROR_GLYPH_TRUNCATION )
             return -1;
           else
             return 1;
 }


ALE_INT32 lIIllIlllIl (char *WorkBuf)
 {
   return 0;  
 }

ALE_INT32 IllIllllIlI (ALE_UINT16 PrevChar, ALE_UINT16 CurrChar, char *WorkBuf)
 {
   return 0;
 }

ALE_INT32 IIIlIIIIllI (ALE_INT32 AType, ALE_INT32 APara, char *WorkBuf)
 {
   switch (AType)
    {
      case ALE_DRVINFO_SUPPORT_HORIADV_CLIP:
             return 1;

      case ALE_DRVINFO_SUPPORT_PARTIAL_CHAR:
             return 0;

      case ALE_DRVINFO_DEFAULT_RIGHTCLIP_MODE:
             return ALE_RIGHTCLIP_HORIADV;

      case ALE_DRVINFO_ZEROADV_LOOSECLIP:
             return 1; 
    }
   return 0;
 }




AleFontDriverInterface *GetMobileFontAleInterface (void)
 {
   static AleFontDriverInterface llIIIIIlll;

   char *p;
   ALE_INT32 IIIIlIlllI;
   for ( p = (char*) &llIIIIIlll, IIIIlIlllI = 0; (unsigned) IIIIlIlllI < sizeof
 (llIIIIIlll)/sizeof (char); IIIIlIlllI ++, p ++ )
     *p = 0;

   llIIIIIlll. AleGetGlyphIndex = IlllIlIllII;
   llIIIIIlll. AleGetFont  = llllIIlllII;
   llIIIIIlll. AleCalculateBufferSizeInPixel = IllIIllIlIl;
   llIIIIIlll. AleGetFontWidthBBox = lllIllIlIll;
   llIIIIIlll. AleGetFontHeightBBox = lIlIIIIIIIl;
   llIIIIIlll. AleGetCharFontCache = IlllIIlllIl;
   llIIIIIlll. AleGetFontMetricsExt1 = IIIIlIIIlII;
   llIIIIIlll. AleDrawCharOnBuffer = IIIlIIlIllI;
   llIIIIIlll. AlePrepareKernPairTable = lIIllIlllIl;
   llIIIIIlll. AleCheckKernPair = IllIllllIlI;
   llIIIIIlll. AleQueryDriverInfo = IIIlIIIIllI;

   return &llIIIIIlll;
 }

#ifdef __cplusplus
 };
#endif


