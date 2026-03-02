




#include "aledef.h"


#ifdef __cplusplus
extern "C"
 {
#endif



#define IllllllllII   9

#ifdef lIllllllIlI
const ALE_UBYTE llIlIIlllIl[128]={
        0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,
        1,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,
        1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,1,
        1,1,1,1,1,1,1,1,1,1,0,0,0,0,1,1,
        1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,
        1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
#endif


ALE_INT32 AleGetWorkBufferSize (void)
 {
   return sizeof (struct AleWorkInfoType);
 }

ALE_INT16 AleReset (char *AWorkBuf ,ALE_UINT16 bufSize,
                               AleFontDriverInterface *AFontDriver,
                               char *AFontDriverWorkBuf)
 {
   struct AleWorkInfoType *WInfo;

   ALE_INT16 IIIIlIlllI;
   ALE_INT32 IIIllllIll;
   ALE_INT32 llIIIIllIl;

   
   if ( (ALE_INT32) bufSize < AleGetWorkBufferSize ())
      return ALE_ERROR_WORKBUFFER;

  
   
   IIIIlIlllI = sizeof (char);

   

   if ( IIIIlIlllI != 1 )
     return ALE_ERROR_DATATYPE;
   IIIIlIlllI = sizeof (ALE_INT16);
   if ( IIIIlIlllI != 2 )
     return ALE_ERROR_DATATYPE;
   IIIIlIlllI = sizeof (ALE_INT32);
   if ( IIIIlIlllI != 4 )
     return ALE_ERROR_DATATYPE;
   IIIIlIlllI = sizeof (ALE_INT32);
   if ( IIIIlIlllI < 4 )
     return ALE_ERROR_DATATYPE;

   IIIIlIlllI = -1;
   if ( IIIIlIlllI > 0 )  
     return ALE_ERROR_DATATYPE;
   IIIllllIll = -1;
   if ( IIIllllIll > 0 )  
     return ALE_ERROR_DATATYPE;
   llIIIIllIl = -1;
   if ( llIIIIllIl > 0 ) 
     return ALE_ERROR_DATATYPE;



   
   AleMemset (AWorkBuf,0x00,bufSize);

   WInfo = (struct AleWorkInfoType*) AWorkBuf;

      WInfo-> CheckCode = ALE_WORKBUFFER_CHECKCODE;

      WInfo-> FontID = 0xFFFF;
      WInfo-> ExtTableOffset = -1;

   AleSetFontDriver (AFontDriver, AFontDriverWorkBuf, AWorkBuf);

   return 0; 

 }



                  

                  ALE_INT32 llIIIlIlllI (ALE_UINT16 ucode, char *WorkBuf)
                                  { return -1; }

                  ALE_INT16 IIlIlIIIIIl (ALE_INT16 tcodetype, ALE_UINT16 charCod
,
                                char *tFontBuf, AleFontMetrics *fm0, char *
WorkBuf)
                                  {  AleMemset (fm0, 0, sizeof (*fm0)); return 
ALE_ERROR_WORKBUFFER;  }

                  void IlIIlIIIlII (ALE_INT16 ABufferRowByteTotal,
                           ALE_INT16 ABufferColumnByteTotal, ALE_INT32 *x, 
ALE_INT32 *y, char *WorkBuf)
                                  { *x = * y = 0; }

                  ALE_INT32 IIIIlllIIlI (char *WorkBuf) { return 1; }
                  ALE_INT32 IIllIIlIlII (char *WorkBuf) { return 1; }
                  ALE_UBYTE *IlIlIllllII (char *WorkBuf) { return NULL; }
                  ALE_INT32 lllIIlIllIl (ALE_UINT16 ucode, char *WorkBuf) { 
return 0; }
                  ALE_INT32 IlIIllIllII (char *tFontBuf, ALE_INT16 
ABufferRowByteTotal, ALE_INT16 ABufferColumnByteTotal,
                                 ALE_INT16 tcodetype, ALE_UINT16 charCod,
                                 char *tCharFontBuf, AleFontMetrics *charfm,
                                 ALE_INT32 xstart, ALE_INT32 ystart, ALE_INT32 
xlimit, ALE_INT32 ylimit,
                                 ALE_INT32 need_or, ALE_INT32 rightcut, char *
WorkBuf)
                               { return 0;}

                  ALE_INT32 lIllIlIlIll (char *WorkBuf) { return 0; }
                  ALE_INT32 IIlIIlllIlI (ALE_UINT16 PrevChar, ALE_UINT16 
CurrChar, char *WorkBuf) { return 0; }
                  ALE_INT32 lIIlllIIlll (ALE_INT32 AType, ALE_INT32 APara, char 
*WorkBuf) { return 0; }

                  #define lIIlIIIIII(x,y)  if (WInfo->FD. x == NULL ) WInfo-> FD\
. x = y;

ALE_INT16 AleSetFontDriver (AleFontDriverInterface *AFontDriver,
                                  char *AFontDriverWorkBuf, char *WorkBuf)
 {
    

    ALE_PREPARE_WORKBUFFER

    ALE_CHECK_WORKBUFFER_CODE

    if ( AFontDriver != NULL )
     {
       AleMemcpy (&(WInfo-> FD), AFontDriver, sizeof (WInfo-> FD));

       
       lIIlIIIIII (AleGetGlyphIndex, llIIIlIlllI);
       lIIlIIIIII (AleGetFont, IIlIlIIIIIl);
       lIIlIIIIII (AleCalculateBufferSizeInPixel, IlIIlIIIlII);
       lIIlIIIIII (AleGetFontWidthBBox, IIIIlllIIlI);
       lIIlIIIIII (AleGetFontHeightBBox, IIllIIlIlII);
       lIIlIIIIII (AleGetCharFontCache, IlIlIllllII);
       lIIlIIIIII (AleGetFontMetricsExt1, lllIIlIllIl);
       lIIlIIIIII (AleDrawCharOnBuffer, IlIIllIllII);
       lIIlIIIIII (AlePrepareKernPairTable, lIllIlIlIll);
       lIIlIIIIII (AleCheckKernPair, IIlIIlllIlI);
       lIIlIIIIII (AleQueryDriverInfo, lIIlllIIlll);
     }
    AleSetFontDriverWorkBuffer (AFontDriverWorkBuf, WorkBuf);

    WInfo-> RightClippingMode = (ALE_INT16) PAleQueryDriverInfo (
ALE_DRVINFO_DEFAULT_RIGHTCLIP_MODE, 0, WorkBuf);

    return 0;
 }

ALE_INT16 AleSetFontDriverWorkBuffer (char *AFontDriverWorkBuf, char *WorkBuf)
 {
    

    ALE_PREPARE_WORKBUFFER
    ALE_CHECK_WORKBUFFER_CODE

    WInfo-> FontDriverWorkBuffer = AFontDriverWorkBuf;
    return 0;
 }


ALE_INT16 AleGetFontDriver (AleFontDriverInterface **AFontDriver,
                                  char **AFontDriverWorkBuf, char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER

    if ( WInfo-> CheckCode != ALE_WORKBUFFER_CHECKCODE )
     {
       *AFontDriver = NULL;
       *AFontDriverWorkBuf = NULL;
       return ALE_ERROR_WORKBUFFER;
     }

    *AFontDriver = &(WInfo-> FD);
    *AFontDriverWorkBuf = WInfo-> FontDriverWorkBuffer;
    return 0;
 }



char *GetFontDriverWorkBuffer (char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    return (char*)  WInfo-> FontDriverWorkBuffer;
 }









          



          struct AleSubStringForComposeType  AleSubStringForCompose [] = {

              #ifdef __ARPHIC_LAYOUTENGINE_HINDI__

               

              #else
              #endif

                 {0,  { 0, 0, 0, 0, 0} },  
             };




                              

                                                                            
                                                         void AleSetUShort (
ALE_UINT16 *p, ALE_UINT16 value, ALE_INT32 count)
                                                          {
                                                            ALE_INT32 IIIIlIlllI
;
                                                            if ( count > 0 )
                                                             {
                                                               for ( IIIIlIlllI 
= 0; IIIIlIlllI < count; IIIIlIlllI ++, p ++ )
                                                                *p = value;
                                                             }
                                                            else
                                                             {
                                                               *p = value;
                                                               for ( p ++, 
IIIIlIlllI = 1; IIIIlIlllI < -count; IIIIlIlllI ++, p ++ )
                                                                 *p = 0xFFFF;
                                                             }
                                                          }

                                                        ALE_INT32 
AleSeekFromSortedChar (ALE_UINT16 code, ALE_UINT16 *table,
                                                               ALE_INT32 
entrysize, ALE_INT32 entryoffset)
                                                          {
                                                             ALE_UINT32 
IIIIlIlllI, lIIlIIIlll, IlIIlIlllI, lllIlIIIlI;
                                                             ALE_UINT16 *p;
                                                             ALE_INT32 
IIIllllIlI;

                                                             
                                                             if ( (lllIlIIIlI = 
(ALE_UINT32) (table [entrysize * 0 + entryoffset])) == 0xFFFF )
                                                              {
                                                                for ( IIIIlIlllI
 = 0, p = table + entryoffset + entrysize;
                                                                      *p != 
0xFFFF; p += entrysize )
                                                                     IIIIlIlllI 
++;
                                                                 lllIlIIIlI = 
IIIIlIlllI;
                                                                 table [
entrysize * 0 + entryoffset]  = (ALE_UINT16) IIIIlIlllI;
                                                              }

                                                              
                                                              for ( IIIIlIlllI =
 1, lIIlIIIlll = lllIlIIIlI;  IIIIlIlllI <= lIIlIIIlll;  )
                                                               {
                                                                  IlIIlIlllI = (
 IIIIlIlllI + lIIlIIIlll ) / 2;

                                                                  IIIllllIlI = (
(ALE_INT32) code) - ((ALE_INT32)( table [entrysize * IlIIlIlllI + entryoffset] )
);
                                                                  if ( !
IIIllllIlI )
                                                                    return 
IlIIlIlllI;
                                                                  else if ( 
IIIllllIlI > 0 )  
                                                                    IIIIlIlllI =
 IlIIlIlllI + 1;
                                                                  else  
                                                                    lIIlIIIlll =
 IlIIlIlllI - 1;
                                                               }

                                                              return 0; 
                                                          }




                              

                               #ifdef   __ARPHIC_LAYOUTENGINE_INDIC__


                                                                     
                                                              ALE_INT32 
AleGetSubStringLength (ALE_UINT16 *s1, ALE_INT32 maxlen1)
                                                               {
                                                                 ALE_UINT16 *p;
                                                                 ALE_INT32 
IIIIlIlllI;
                                                                 ALE_INT32 
IIIIIIIIlI;
                                                                 for ( 
IIIIlIlllI = 0, p = s1, IIIIIIIIlI = 0; IIIIlIlllI < maxlen1 && *p; IIIIlIlllI 
++, p ++ )
                                                                   IIIIIIIIlI ++
;
                                                                 return 
IIIIIIIIlI;
                                                               }

                                                                         
                                                              ALE_INT32 
AleCompareSubString (ALE_UINT16 *s1, ALE_INT32 maxlen1,

                                                                                                      
ALE_UINT16 *s2, ALE_INT32 maxlen2, ALE_INT32 s2isPrefix)
                                                               {
                                                                 ALE_UINT16 *p, 
*llllIIlllI;
                                                                 ALE_INT32 
IIIIlIlllI;
                                                                 ALE_INT32 
IIIllllIII = maxlen1;
                                                                 if ( IIIllllIII
 > maxlen2 )
                                                                   IIIllllIII = 
maxlen2;
                                                                 for ( p = s1, 
llllIIlllI = s2, IIIIlIlllI = 0;
                                                                        
IIIIlIlllI < IIIllllIII && *p && *llllIIlllI && *p == *llllIIlllI;
                                                                        p ++, 
llllIIlllI ++, IIIIlIlllI ++ )
                                                                    ;
                                                                 if ( IIIIlIlllI
 >= IIIllllIII )
                                                                   return 0;
                                                                 else if ( *p ==
 *llllIIlllI )  
                                                                   return 0;
                                                                 else if ( 
s2isPrefix && *p && *llllIIlllI == 0 )
                                                                   return 0;
                                                                 else if ( *p < 
*llllIIlllI )
                                                                   return -1;
                                                                 else 
                                                                   return 1;

                                                               }

                                                                         

                                                              ALE_INT32 
AleInitializeSubStringTable (struct AleSubStringForComposeType *table)
                                                               {
                                                                 struct 
AleSubStringForComposeType *p;
                                                                 ALE_INT32 
IIIIlIlllI, lllIlIIIlI;
                                                                 ALE_INT32 
llIIlllIll;

                                   
                                   #ifdef lIlIIlIIIII
                                                                 struct 
AleSubStringForComposeType lIllIIIlII;
                                                                 struct 
AleSubStringForComposeType *llllIIlllI, *IIllIIIIlI;
                                                                 static 
ALE_INT32 IllIIlllllI = 0;
                                                                 ALE_INT32 
lIIlIIIlll, IlIlllIlIll;
                                   #endif

                                                                 if ( table-> 
GlyphIndex != 0xFFFF )
                                                                   return 0; 


                                                                 
                                                                 if ( table-> 
SubString [0] == 0xFFFF && table-> SubString [1] == 0xFFFF )
                                                                  {
                                                                    
                                                                    llIIlllIll =
 1;
                                                                    for ( 
lllIlIIIlI = 0, IIIIlIlllI = 1, p = table + IIIIlIlllI; p-> GlyphIndex && p-> 
SubString [0]; p ++, IIIIlIlllI ++ )
                                                                     {
                                                                       
lllIlIIIlI ++;
                                                                       if ( p [1
]. GlyphIndex != 0 &&
                                                                           
AleCompareSubString
                                                                              (p
-> SubString, AleSubStringForComposeType_MAXLEN,
                                                                               p
 [1]. SubString, AleSubStringForComposeType_MAXLEN, 0) == -1 )
                                                                          {
                                                                            
llIIlllIll = 0;
                                                                            
break;
                                                                          }
                                                                     }
                                                                    if ( 
llIIlllIll )
                                                                       table-> 
SubString [0] = (ALE_UINT16) lllIlIIIlI;

                                                                    table-> 
SubString [1] = 0;  
                                                                  }


                                                                 if ( table-> 
SubString [0] != 0xFFFF &&
                                                                           table
 [table-> SubString [0]+1]. GlyphIndex ==  0 &&
                                                                           table
 [table-> SubString [0]+1]. SubString [0] ==  0 )
                                                                  {
                                                                    return 2; 
                                                                  }

                                                                 else  
                                                                  {

                                   #ifdef lIlIIlIIIII
                                                                     
                                                                     if ( 
IllIIlllllI )
                                                                       return 0;
  
                                                                     IllIIlllllI
 = 1;


                                                                    
                                                                    
                                                                    for ( 
lllIlIIIlI = 0, IIIIlIlllI = 1, p = table + IIIIlIlllI; p-> GlyphIndex != 0; p 
++, IIIIlIlllI ++ )
                                                                       
lllIlIIIlI ++;

                                                                    
                                                                    for ( 
IIIIlIlllI = 1, p = table + IIIIlIlllI; IIIIlIlllI < lllIlIIIlI; IIIIlIlllI ++, 
p ++ )
                                                                      {
                                                                        
                                                                        for ( 
IlIlllIlIll = IIIIlIlllI, IIllIIIIlI = p, lIIlIIIlll = IIIIlIlllI + 1, 
llllIIlllI = table + lIIlIIIlll;

                                                                                    
lIIlIIIlll <= lllIlIIIlI; lIIlIIIlll ++, llllIIlllI ++ )
                                                                          if ( 
AleCompareSubString
                                                                                
(IIllIIIIlI-> SubString, IlIIllIIIIl,

                                                                                 
llllIIlllI-> SubString, IlIIllIIIIl, 0) == -1 )
                                                                              
IIllIIIIlI = llllIIlllI, IlIlllIlIll = lIIlIIIlll;

                                                                        if ( 
IlIlllIlIll != IIIIlIlllI )  
                                                                         {
                                                                           
AleMemcpy (&lIllIIIlII, p, sizeof (lIllIIIlII));
                                                                           
AleMemcpy (p, IIllIIIIlI, sizeof (lIllIIIlII));
                                                                           
AleMemcpy (IIllIIIIlI, &lIllIIIlII, sizeof (lIllIIIlII));
                                                                         }
                                                                      }

                                                                    
                                                                    table-> 
SubString [0] = lllIlIIIlI;

                                                                    IllIIlllllI 
= 0;

                                                                    return 1;

                                   #else
                                                                  return 0;   
                                   #endif

                                                                  }

                                                               }

                                                   

                                            struct AleSubStringForComposeType *
AleSeekSubStringFromTable
                                                           (struct 
AleSubStringForComposeType *table,  ALE_UINT16 *AString, ALE_INT32 ALenLimit, 
char *WorkBuf)
                                              {
                                                ALE_PREPARE_WORKBUFFER

                                                struct 
AleSubStringForComposeType *IlIIIIIlIl;
                                                ALE_UINT16  *llllIIlllI, *
IIlllIllII;
                                                ALE_INT32 IIIIlIlllI, IIIIlIllll
, lIIlIIIlll;
                                                ALE_INT32 IlIIlIlllI, lIlllIIlII
;

                                                if ( table == NULL )
                                                  table = AleSubStringForCompose
;

                                                if ( ALenLimit <= 0 )
                                                  return NULL;

                                                if ( !
AleInitializeSubStringTable (table))
                                                 {
                                                     
                                                     for ( IlIIIIIlIl = table; 
IlIIIIIlIl-> GlyphIndex > 0;  IlIIIIIlIl ++ )
                                                      {
                                                         IIIIlIllll = 1;
                                                         
                                                         for ( IIIIlIlllI = 0, 
llllIIlllI = AString, IIlllIllII = IlIIIIIlIl-> SubString;
                                                               IIIIlIlllI < 
AleSubStringForComposeType_MAXLEN && *IIlllIllII && IIIIlIlllI < ALenLimit;
                                                                  IIIIlIlllI ++ 
)
                                                           if ( *llllIIlllI != *
IIlllIllII )
                                                            {
                                                               IIIIlIllll = 0;
                                                               break;
                                                            }
                                                           else
                                                             llllIIlllI ++, 
IIlllIllII ++;

                                                         if ( IIIIlIllll && *
llllIIlllI != ZWNJ &&
                                                              PAleGetGlyphIndex 
(IlIIIIIlIl-> GlyphIndex, WorkBuf) >= 0 )
                                                            return IlIIIIIlIl;
                                                      } 
                                                 }
                                                else
                                                 {
                                                    
                                                    for ( IIIIlIlllI = 1, 
lIIlIIIlll = table-> SubString [0]; IIIIlIlllI <= lIIlIIIlll; )
                                                     {
                                                       IlIIlIlllI = (IIIIlIlllI+
lIIlIIIlll)/2;  IlIIIIIlIl = table + IlIIlIlllI;
                                                       lIlllIIlII = 
AleCompareSubString
                                                                    (AString, 
ALenLimit,
                                                                     IlIIIIIlIl
-> SubString, AleSubStringForComposeType_MAXLEN, 1);

                                                       if ( !lIlllIIlII )  
                                                        {
                                                           if ( 
PAleGetGlyphIndex (IlIIIIIlIl-> GlyphIndex, WorkBuf) >= 0 &&
                                                               AString [
AleGetSubStringLength (IlIIIIIlIl-> SubString,
                                                                     
AleSubStringForComposeType_MAXLEN)] != ZWNJ )
                                                               return IlIIIIIlIl
;
                                                           else
                                                             return NULL;
                                                        }
                                                       else if ( lIlllIIlII > 0 
)  
                                                         lIIlIIIlll = IlIIlIlllI
 - 1;
                                                       else  
                                                         IIIIlIlllI = IlIIlIlllI
 + 1;
                                                     }
                                                 }

                                                return NULL;
                                              }


                                                    
                                            ALE_UINT16 
SeekGlyphForSubStringFromTable
                                                     (struct 
AleSubStringForComposeType *table,
                                                       ALE_UINT16 *AString, 
ALE_INT32 ALenLimit, ALE_INT32 *ASubStringLen, char *WorkBuf)
                                              {
                                                 struct 
AleSubStringForComposeType *IlIIIIIlIl;
                                                 ALE_INT32 IIIIlIlllI;

                                                 if ((IlIIIIIlIl = 
AleSeekSubStringFromTable  (table, AString, ALenLimit, WorkBuf)) != NULL )
                                                  {
                                                     for ( IIIIlIlllI = 0; 
IIIIlIlllI < AleSubStringForComposeType_MAXLEN &&
                                                                 IlIIIIIlIl-> 
SubString [IIIIlIlllI]; IIIIlIlllI ++ )
                                                            ;
                                                     *ASubStringLen = IIIIlIlllI
;
                                                      return IlIIIIIlIl-> 
GlyphIndex;
                                                  }
                                                 else
                                                  {
                                                     *ASubStringLen = 0;
                                                     return 0;
                                                  }
                                              }



                                            
                                            struct AleSubStringForExceptionType 
IlIIIIllIll [] =
                                             {

                                                #ifdef \
__ARPHIC_LAYOUTENGINE_HINDI__
                                                #else
                                                #endif

                                                   
                                                   { {0},  {0xFFFF}, {0}, {0}},
                                             };

                                                   
                                            struct AleSubStringForExceptionType 
*AleSeekSubStringFromExceptionTable
                                                 (struct 
AleSubStringForExceptionType *table,  ALE_UINT16 *AString,
                                                   ALE_INT32 ALenLimit, 
ALE_INT32 *ASubStringLen)
                                             {
                                                struct 
AleSubStringForExceptionType *IlIIIIIlIl;
                                                ALE_UINT16  *llllIIlllI, *
IIlllIllII;
                                                ALE_INT32 IIIIlIlllI, IIIIlIllll
;

                                                if ( table == NULL )
                                                  table = IlIIIIllIll;

                                                if ( ALenLimit <= 0 )
                                                  return NULL;

                                                for ( IlIIIIIlIl = table; 
IlIIIIIlIl-> SubString [0];  IlIIIIIlIl ++ )
                                                 {
                                                    IIIIlIllll = 1;

                                                    
                                                    for ( IIIIlIlllI = 0, 
llllIIlllI = AString, IIlllIllII = IlIIIIIlIl-> SubString;
                                                          IIIIlIlllI < 
AleSubStringForExceptionType_MAXLEN
                                                             && *IIlllIllII && 
IIIIlIlllI < ALenLimit;  IIIIlIlllI ++ )
                                                      if ( *llllIIlllI != *
IIlllIllII )
                                                       {
                                                          IIIIlIllll = 0;
                                                          break;
                                                       }
                                                      else
                                                        llllIIlllI ++, 
IIlllIllII ++;

                                                    if ( IIIIlIllll )
                                                     {
                                                        (*ASubStringLen) = 
IIIIlIlllI;
                                                        return IlIIIIIlIl;
                                                     }

                                                 } 

                                                *ASubStringLen = 0;
                                                return NULL;
                                             }








                                   void AleMultiPhaseCharScanSub (ALE_UINT16 *
start, ALE_UINT16 *next,
                                                               struct 
AleMultiPhaseCharInfoType *AMultiPhaseCharTable,
                                                               char *WorkBuf)
                                      {
                                          ALE_PREPARE_WORKBUFFER
                                          ALE_UINT16 *IllIIllIll, *llllllllll;
                                          ALE_INT32 index;
                                          struct AleMultiPhaseCharInfoType **
IIlIIlIIIl;
                                          struct AleMultiPhaseCharInfoType *
IIIIlIlIII;
                                          ALE_INT32 IIlIIIlIlI;
                                          ALE_UINT16 llIIIIIIII;

                                          
                                          if ( WInfo-> CharGroupPhaseMask & 
HCGP_PrePost_Mask )
                                            WInfo-> CharGroupPhaseMask |=  (
HCGP_Pre_Mask | HCGP_Post_Mask);

                                          
                                          if ( WInfo-> CharGroupPhaseMask &
                                               ((HCGP_Above_Mask) | (
HCGP_Below_Mask) |
                                                (HCGP_MidAbove_Mask) | (
HCGP_MidBelow_Mask) |
                                                (HCGP_PrePost_Mask) ) )
                                           {
                                              IIlIIIlIlI = 0;
                                              for ( llllllllll = start, index = 
0,
                                                          IIlIIlIIIl = WInfo-> 
CharGroupMultiPhaseInfo,
                                                          IllIIllIll = WInfo-> 
CharGroupGlyphIndex;
                                                      llllllllll < next && index
 < CHARGROUPMAXLEN;
                                                      llllllllll ++, index ++, 
IllIIllIll ++, IIlIIlIIIl ++  )
                                                   if ((llIIIIIIII = (*
IllIIllIll)) != 0xFFFF )
                                                    {
                                                      if ( !llIIIIIIII )
                                                        llIIIIIIII = *llllllllll
;

                                                      for ( IIIIlIlIII = 
AMultiPhaseCharTable; IIIIlIlIII-> OriginChar; IIIIlIlIII ++ )
                                                       if ( IIIIlIlIII-> 
OriginChar == llIIIIIIII )
                                                        {
                                                          if ( (IIIIlIlIII-> 
AboveChar != 0xFFFF &&
                                                                    (WInfo-> 
CharGroupPhaseMask & (HCGP_Above_Mask)) != 0 ) ||
                                                                  (IIIIlIlIII-> 
MidAboveChar != 0xFFFF &&
                                                                    (WInfo-> 
CharGroupPhaseMask & (HCGP_MidAbove_Mask)) != 0 ) ||
                                                                  (IIIIlIlIII-> 
MidBelowChar != 0xFFFF &&
                                                                    (WInfo-> 
CharGroupPhaseMask & (HCGP_MidBelow_Mask)) != 0 ) ||
                                                                  (IIIIlIlIII-> 
BelowChar != 0xFFFF &&
                                                                    (WInfo-> 
CharGroupPhaseMask & (HCGP_Below_Mask)) != 0 ) )
                                                             IIlIIIlIlI |= 1, *
IIlIIlIIIl = IIIIlIlIII;

                                                          if (   (IIIIlIlIII-> 
PreChar != 0xFFFF &&
                                                                    (WInfo-> 
CharGroupPhaseMask & (HCGP_Pre_Mask)) != 0 ) ||
                                                                  (IIIIlIlIII-> 
PostChar != 0xFFFF &&
                                                                    (WInfo-> 
CharGroupPhaseMask & (HCGP_Post_Mask)) != 0 ) )
                                                             IIlIIIlIlI |= 2, *
IIlIIlIIIl = IIIIlIlIII;

                                                          break;
                                                        }
                                                    }

                                                if ( IIlIIIlIlI & 1 )
                                                   WInfo-> CharGroupPhaseMask |=
 ((HCGP_Above_Mask) | (HCGP_Below_Mask) |
                                                                   (
HCGP_MidAbove_Mask) | (HCGP_MidBelow_Mask));
                                                if ( IIlIIIlIlI & 2 )
                                                   WInfo-> CharGroupPhaseMask |=
 ((HCGP_Pre_Mask) | (HCGP_Post_Mask) );
                                                  

                                           }  


                                      }

                                        void AleLocateCharGroupGlyphIndex ( 
ALE_UINT16 *start, ALE_UINT16 *next,

                                                                                           
ALE_INT32 currphase, ALE_INT32 nextphase,

                                                                                           
ALE_UINT16 *lastchar, ALE_UINT16 *nextchar,

                                                                                           
ALE_UINT16 **plastglyph, ALE_UINT16 **pnextglyph,

                                                                                           
char *WorkBuf)
                                          {
                                            ALE_PREPARE_WORKBUFFER
                                            ALE_UINT16 *llllllllll, *IllIIllIll;
                                            ALE_CHAR *lIIlllIIII;
                                            ALE_INT32 index;

                                            *plastglyph = NULL;
                                            *pnextglyph = NULL;
                                            *lastchar = *nextchar = 0;

                                             for ( llllllllll = start, index = 0
,
                                                         IllIIllIll = WInfo-> 
CharGroupGlyphIndex,
                                                         lIIlllIIII = WInfo-> 
CharGroupPhase;
                                                     llllllllll < next && index 
< CHARGROUPMAXLEN;
                                                     llllllllll ++, index ++, 
IllIIllIll ++, lIIlllIIII ++ )
                                                 if ( *lIIlllIIII == currphase )
                                                  {
                                                    *plastglyph = IllIIllIll;
                                                     *lastchar = *llllllllll;

                                                     
                                                     if ( nextphase == 0 && 
llllllllll + 1 < next && index + 1 < CHARGROUPMAXLEN )
                                                      {
                                                        *pnextglyph = IllIIllIll
 + 1;
                                                        *nextchar = llllllllll [
1];
                                                      }
                                                  }
                                                 else if ( nextphase > 0 && *
lIIlllIIII == nextphase && *pnextglyph == NULL )
                                                  {
                                                    *pnextglyph = IllIIllIll;
                                                    *nextchar = *llllllllll;
                                                  }

                                          }

                                        void AleCombineCharBeforePhaseSub (
ALE_INT32 phase, ALE_UINT16 *start, ALE_UINT16 *next,
                                                                       
ALE_UINT16 *abovemask, struct AleCombineMarkInfoType *abovecombine,
                                                                       
ALE_UINT16 *midabovemask, struct AleCombineMarkInfoType *midabovecombine,
                                                                       
ALE_UINT16 *midbelowmask, struct AleCombineMarkInfoType *midbelowcombine,
                                                                       
ALE_UINT16 *belowmask, struct AleCombineMarkInfoType *belowcombine,
                                                                       char *
WorkBuf)
                                         {
                                           ALE_PREPARE_WORKBUFFER

                                           ALE_UINT16 *lIIlllIlIl, *p, *
llllllllll, *IllIIllIll;
                                           ALE_CHAR *lIIlllIIII;
                                           struct AleCombineMarkInfoType *
IIllIIllIl, *IIIIlIlIII;
                                           ALE_INT32 IIIIlIlllI, index;
                                           ALE_UINT32 IlllIlIIII;
                                           ALE_INT32 llIllIIIlI;
                                           ALE_UINT16 llIIIIIIII;
                                           struct AleMultiPhaseCharInfoType **
IIlIIlIIIl;

                                           
                                               for ( llllllllll = start, index =
 0,
                                                           IIlIIlIIIl = WInfo-> 
CharGroupMultiPhaseInfo,
                                                           IllIIllIll = WInfo-> 
CharGroupGlyphIndex,
                                                           lIIlllIIII = WInfo-> 
CharGroupPhase;
                                                       llllllllll < next && 
index < CHARGROUPMAXLEN;
                                                       llllllllll ++, index ++, 
IllIIllIll ++, lIIlllIIII ++, IIlIIlIIIl ++  )
                                                 if ( (*IIlIIlIIIl) != NULL )
                                                  {
                                                    switch ( phase )
                                                     {
                                                       case HCGP_Above: *
IllIIllIll = (*IIlIIlIIIl)-> AboveChar; break;
                                                       case HCGP_Below: *
IllIIllIll = (*IIlIIlIIIl)-> BelowChar; break;
                                                       case HCGP_MidAbove: *
IllIIllIll = (*IIlIIlIIIl)-> MidAboveChar; break;
                                                       case HCGP_MidBelow: *
IllIIllIll = (*IIlIIlIIIl)-> MidBelowChar; break;

                                                       default:
                                                                     if ( phase 
== (*IIlIIlIIIl)-> MidPhase )
                                                                         *
IllIIllIll = (*IIlIIlIIIl)-> MidChar;
                                                                     else if ( 
phase == HCGP_Pre )
                                                                         *
IllIIllIll = (*IIlIIlIIIl)-> PreChar;
                                                                     else  if ( 
phase == HCGP_Post )
                                                                         *
IllIIllIll = (*IIlIIlIIIl)-> PostChar;
                                                                     else
                                                                         *
IllIIllIll = 0xFFFF; 
                                                                     break;
                                                     }
                                                     if ( *IllIIllIll != 0xFFFF 
)
                                                       *lIIlllIIII = (ALE_CHAR) 
phase;
                                                  }

                                           
                                           switch (phase)
                                            {
                                               case HCGP_Above:  
                                                      lIIlllIlIl = abovemask;
                                                      IIllIIllIl = abovecombine;
                                                      break;

                                               case HCGP_MidAbove:  
                                                      lIIlllIlIl = midabovemask;
                                                      IIllIIllIl = 
midabovecombine;
                                                      break;

                                               case HCGP_MidBelow:  
                                                      lIIlllIlIl = midbelowmask;
                                                      IIllIIllIl = 
midbelowcombine;
                                                      break;

                                               case HCGP_Below:  
                                                      lIIlllIlIl = belowmask;
                                                      IIllIIllIl = belowcombine;
                                                      break;

                                               default:   
                                                      lIIlllIlIl = NULL;
                                                      IIllIIllIl = NULL;
                                                      break;
                                            }


                                           
                                           if ( lIIlllIlIl == NULL || IIllIIllIl
 == NULL )
                                             return;   

                                           for ( IlllIlIIII = 0, llllllllll = 
start, index = 0,
                                                       IllIIllIll = WInfo-> 
CharGroupGlyphIndex,
                                                       lIIlllIIII = WInfo-> 
CharGroupPhase;
                                                    llllllllll < next && index <
 CHARGROUPMAXLEN;
                                                    llllllllll ++, index ++, 
IllIIllIll ++, lIIlllIIII ++  )
                                             if ( *lIIlllIIII == phase && (
llIIIIIIII = (*IllIIllIll)) != 0xFFFF )
                                              {
                                                if ( llIIIIIIII == 0 )
                                                  llIIIIIIII = *llllllllll;

                                                for ( IIIIlIlllI = 0, p = 
lIIlllIlIl; *p; IIIIlIlllI ++, p ++ )
                                                  if ( *p == llIIIIIIII )
                                                   {
                                                      WInfo-> CharGroupTempData 
[index] = 1 << IIIIlIlllI;
                                                      IlllIlIIII |=  ( 1 << 
IIIIlIlllI);
                                                      break;
                                                   }
                                                 if ( !(*p)) 
                                                   WInfo-> CharGroupTempData [
index] = 0;
                                              }

                                            
                                            for ( IIIIlIlIII = IIllIIllIl; 
IIIIlIlIII-> GlyphIndex && IlllIlIIII; IIIIlIlIII ++ )
                                              if ( (IlllIlIIII & (IIIIlIlIII-> 
Mask))  == IIIIlIlIII-> Mask &&
                                                   PAleGetGlyphIndex (IIIIlIlIII
-> GlyphIndex, WorkBuf) >= 0 )
                                               {
                                                  for ( llIllIIIlI = 1, 
llllllllll = start, index = 0,
                                                          IllIIllIll = WInfo-> 
CharGroupGlyphIndex,
                                                           lIIlllIIII = WInfo-> 
CharGroupPhase;
                                                       llllllllll < next && 
index < CHARGROUPMAXLEN;
                                                       llllllllll ++, index ++, 
IllIIllIll ++, lIIlllIIII ++  )
                                                    if ( (*lIIlllIIII) == phase 
&&
                                                        ((WInfo-> 
CharGroupTempData [index]) & IIIIlIlIII-> Mask) != 0 )
                                                     {
                                                        if ( llIllIIIlI )
                                                         {
                                                           llIllIIIlI = 0;
                                                           *IllIIllIll = 
IIIIlIlIII-> GlyphIndex; 
                                                         }
                                                        else  
                                                          *IllIIllIll = 0xFFFF;

                                                     }

                                                  IlllIlIIII ^=  IIIIlIlIII-> 
Mask;

                                               } 
                                         }


                                #endif  

                                         
                                         #ifdef __ARPHIC_LAYOUTENGINE_THAI__


                                                
                                                ALE_UINT16 IlllllllIII (
ALE_UINT16 llIIIIIIII, ALE_UINT16 *lIllIlIIII,
                                                                              
ALE_UINT16 *AString, AleThaiReplaceInfo *lIIlIlllII,
                                                                              
char *WorkBuf);

                                                void IlIllIllllI (ALE_UINT16 *
IlllllIIll, ALE_UINT16 *ACharPosition,
                                                                             
ALE_UINT16 *lllIIllIIl);
                                                                                

                                                ALE_INT32 lIlIlllIIIl (
ALE_UINT16 *IlIlIllIlIl, ALE_UINT16 *lIllIlIIII);


                                             #ifdef lIlIIllIII
                                                static ALE_INT32 lIlIlIlllI (
ALE_UINT16 c)
                                                 {
                                                   if ( c < 0x0E01 || c > 0x0E5B
 )
                                                     return 0;
                                                   else if ( c >=0xE48 && c <= 
0x0E4B )
                                                     return 0;
                                                   else if ( c == 0x0E31 || (c 
>= 0x0E34 && c <= 0x0E37) ||
                                                        (c >= 0x0E47 && c <= 
0x0E4E))
                                                      return 1;
                                                   else
                                                      return 0;
                                                 }
                                            #endif
                                         #else
                                             #ifdef lIlIIllIII
                                                static ALE_INT32 lIlIlIlllI (
ALE_UINT16 c)
                                                  { return 0; }
                                             #endif
                                         #endif



                                        

                                         #ifdef __ARPHIC_BIDI_SUPPORT__
                                         ALE_UINT16 *AleBiDiReOrder
                                                   (ALE_UINT16 *AString, 
ALE_UINT16 *ABuffer,
                                                    ALE_INT32 ABaseLevel,  
                                                    ALE_INT32 AReOrderOption,
                                                    ALE_INT32 AMaxStringLength, 
char *WorkBuf);
                                         #endif

                                         #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                                                ALE_INT32 IlIlIIlIIII (
ALE_UINT16 c);
                                                ALE_INT32 IlIIlIllIll (
ALE_UINT16 c);
                                         #endif

                                         #ifdef __ARPHIC_LAYOUTENGINE_HEBREW__
                                                ALE_INT32 IIIIllIIlll (
ALE_UINT16 c);
                                                ALE_INT32 lIlIIllIIII (
ALE_UINT16 c);
                                         #endif




                              
                              




                     
                                                    
                                            struct AleSubStringForComposeType *
AleSeekSubStringForCompose (ALE_UINT16 *AString, char *WorkBuf)
                                             {
                                                #ifdef  \
__ARPHIC_LAYOUTENGINE_INDIC__
                                                   return 
AleSeekSubStringFromTable  (AleSubStringForCompose, AString,
                                                                   
AleSubStringForComposeType_MAXLEN, WorkBuf);
                                                #else
                                                   return NULL;
                                                #endif
                                             }



                     ALE_UINT16 *lIlllIIIlIl (ALE_UINT16 *start, ALE_INT32 index
, char *WorkBuf)
                        {
                          
                          #ifdef __ARPHIC_LAYOUTENGINE_HINDI__
                                     ALE_UINT16 *lllIlllIII (ALE_UINT16 *start, 
ALE_INT32 index, char *WorkBuf);
                                                
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_BENGALI__
                                     ALE_UINT16 *lIlIllIlII (ALE_UINT16 *start, 
ALE_INT32 index, char *WorkBuf);
                                                
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_TAMIL__
                                     ALE_UINT16 *llIIlIlIlIl (ALE_UINT16 *start,
 ALE_INT32 index, char *WorkBuf);
                                                
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
                                     ALE_UINT16 *IllIllIIll (ALE_UINT16 *start, 
ALE_INT32 index, char *WorkBuf);
                                                
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GURMUKHI__
                                     ALE_UINT16 *IllIlIlIlI (ALE_UINT16 *start, 
ALE_INT32 index, char *WorkBuf);
                                                
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GUJARATI__
                                     ALE_UINT16 *IlIIlIlIIl (ALE_UINT16 *start, 
ALE_INT32 index, char *WorkBuf);
                                                
                          #endif

                         
                          ALE_UINT16 *IIIIIIIIlI = NULL;

                          #ifdef __ARPHIC_LAYOUTENGINE_HINDI__
                                     if ( IIIIIIIIlI == NULL )
                                       IIIIIIIIlI = lllIlllIII (start, index, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_BENGALI__
                                     if ( IIIIIIIIlI == NULL )
                                       IIIIIIIIlI = lIlIllIlII (start, index, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_TAMIL__
                                     if ( IIIIIIIIlI == NULL )
                                       IIIIIIIIlI = llIIlIlIlIl (start, index, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
                                     if ( IIIIIIIIlI == NULL )
                                       IIIIIIIIlI = IllIllIIll (start, index, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_GURMUKHI__
                                     if ( IIIIIIIIlI == NULL )
                                       IIIIIIIIlI = IllIlIlIlI (start, index, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_GUJARATI__
                                     if ( IIIIIIIIlI == NULL )
                                       IIIIIIIIlI = IlIIlIlIIl (start, index, 
WorkBuf);
                          #endif

                          return IIIIIIIIlI;

                        }



                     void lIIIlIlIlII (ALE_UINT16 *start, ALE_UINT16 *next, char
 *WorkBuf)
                        {
                          #ifdef __ARPHIC_LAYOUTENGINE_HINDI__
                                  void IlIIlIIIIll (ALE_UINT16 *start, 
ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_BENGALI__
                                  void lIIIIlllIII (ALE_UINT16 *start, 
ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_TAMIL__
                                  void IIllIIllIlI (ALE_UINT16 *start, 
ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
                                  void llIIIIlIIll (ALE_UINT16 *start, 
ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GURMUKHI__
                                  void IIIllIllllI (ALE_UINT16 *start, 
ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GUJARATI__
                                  void lllIlIllIII (ALE_UINT16 *start, 
ALE_UINT16 *next, char *WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_HINDI__
                             if ( ((*start) & 0xFF80) == 0x0900 )
                                  IlIIlIIIIll (start, next, WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_BENGALI__
                             if ( ((*start) & 0xFF80) == 0x0980 )
                                  lIIIIlllIII (start, next, WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_TAMIL__
                             if ( ((*start) & 0xFF80) == 0x0B80 )
                                  IIllIIllIlI (start, next, WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
                             if ( ((*start) & 0xFF80) == 0x0D80 )
                                  llIIIIlIIll (start, next, WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GURMUKHI__
                             if ( ((*start) & 0xFF80) == 0x0A00 )
                                  IIIllIllllI (start, next, WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GUJARATI__
                             if ( ((*start) & 0xFF80) == 0x0A80 )
                                  lllIlIllIII (start, next, WorkBuf);
                          #endif
                        }








                                             static ALE_INT32 IlIIlIIIIlI (
AleKernPairType *p, AleKernPairType *llllIIlllI)
                                              {
                                                if ( p-> PrevChar != llllIIlllI
-> PrevChar )
                                                  return ((ALE_INT32) (p-> 
PrevChar)) - ((ALE_INT32) (llllIIlllI-> PrevChar));
                                                else
                                                  return ((ALE_INT32) (p-> 
CurrChar)) - ((ALE_INT32) (llllIIlllI-> CurrChar));
                                              }

                                        ALE_INT32 AleSearchKernPairTable (
AleKernPairType *ATable, ALE_UINT16 PrevChar, ALE_UINT16 CurrChar)
                                         {
                                            ALE_UINT16 lllIlIIIlI, llIIlllIll;
                                            AleKernPairType *p;
                                            ALE_INT32 IIIIlIlllI, lIIlIIIlll, 
IlIIlIlllI, lIlllIIlII;
                                            AleKernPairType target;

                                            
                                            if ( ATable [0]. XAdd == 0 )  
                                             {
                                               llIIlllIll = 1;
                                               for ( lllIlIIIlI = 0, p = ATable 
+ 1; p-> PrevChar != 0xFFFF; p ++ )
                                                {
                                                   if ( IlIIlIIIIlI (p, p + 1) >
 0 )
                                                     {
                                                       llIIlllIll = 0;
                                                       break;
                                                     }
                                                   lllIlIIIlI ++;
                                                }

                                                if ( llIIlllIll )
                                                   ATable [0]. CurrChar = 
lllIlIIIlI;  
                                                else
                                                   ATable [0]. CurrChar = 0xFFFF
;  

                                                ATable [0]. XAdd = 1; 
                                             }

                                            if ( ATable [0]. CurrChar < 0xFFFF )
                                             {
                                               
                                               target. PrevChar = PrevChar, 
target. CurrChar = CurrChar;
                                               for ( IIIIlIlllI = 1, lIIlIIIlll 
= (ALE_INT32) ATable [0]. CurrChar; IIIIlIlllI <= lIIlIIIlll; )
                                                {
                                                   IlIIlIlllI = (IIIIlIlllI + 
lIIlIIIlll) / 2;
                                                   if ( (lIlllIIlII = 
IlIIlIIIIlI (&target, ATable + IlIIlIlllI)) == 0 )
                                                     return (ALE_INT32) ATable [
IlIIlIlllI]. XAdd;

                                                   else if ( lIlllIIlII > 0 )  
                                                     IIIIlIlllI = IlIIlIlllI + 1
;

                                                   else
                                                     lIIlIIIlll = IlIIlIlllI - 1
;
                                                }

                                                return 0; 
                                             }
                                            else
                                             {
                                                
                                                for ( p = ATable + 1; p-> 
PrevChar != 0xFFFF; p ++ )
                                                  if ( p-> PrevChar == PrevChar 
&& p-> CurrChar == CurrChar )
                                                    return (ALE_INT32) p-> XAdd;

                                                return 0; 
                                             }
                                         }



                     void IIlIlllIIll (ALE_INT32 phase, ALE_UINT16 *start, 
ALE_UINT16 *next, char *WorkBuf)
                        {
                          
                          #ifdef __ARPHIC_LAYOUTENGINE_HINDI__
                                  void lIllIIIIIII (ALE_INT32 phase, ALE_UINT16 
*start, ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_BENGALI__
                                  void lIlIllIlIll (ALE_INT32 phase, ALE_UINT16 
*start, ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_TAMIL__
                                  void llIIlIlllIl (ALE_INT32 phase, ALE_UINT16 
*start, ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
                                  void lIllIlIlIII (ALE_INT32 phase, ALE_UINT16 
*start, ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GURMUKHI__
                                  void lllIlIIlllI (ALE_INT32 phase, ALE_UINT16 
*start, ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GUJARATI__
                                  void llIIIIIIIll (ALE_INT32 phase, ALE_UINT16 
*start, ALE_UINT16 *next, char *WorkBuf);
                          #endif
                          
                          #ifdef __ARPHIC_LAYOUTENGINE_HINDI__
                           if ( ((*start) & 0xFF80) == 0x0900 )
                                  lIllIIIIIII (phase, start, next, WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_BENGALI__
                           if ( ((*start) & 0xFF80) == 0x0980 )
                                  lIlIllIlIll (phase, start, next, WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_TAMIL__
                           if ( ((*start) & 0xFF80) == 0x0B80 )
                                  llIIlIlllIl (phase, start, next, WorkBuf);
                           #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
                           if ( ((*start) & 0xFF80) == 0x0D80 )
                                  lIllIlIlIII (phase, start, next, WorkBuf);
                           #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_GURMUKHI__
                           if ( ((*start) & 0xFF80) == 0x0A00 )
                                  lllIlIIlllI (phase, start, next, WorkBuf);
                           #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_GUJARATI__
                           if ( ((*start) & 0xFF80) == 0x0A80 )
                                  llIIIIIIIll (phase, start, next, WorkBuf);
                           #endif
                        }

                     ALE_INT32 IIIIIIIIIII (ALE_UINT16 IIIIllllII,
                                    ALE_INT32 lIllllIlII, ALE_INT32 IIllIlIlII,
                                    ALE_INT32 IIllIlIllI, ALE_INT32 lIllIllIII,
                                    ALE_UINT16 *start, ALE_UINT16 *next, char *
WorkBuf)
                        {
                          
                          #ifdef __ARPHIC_LAYOUTENGINE_HINDI__
                                  ALE_INT32 IIllllIlIll (ALE_UINT16 IIIIllllII,
                                    ALE_INT32 lIllllIlII, ALE_INT32 IIllIlIlII,
                                    ALE_INT32 IIllIlIllI, ALE_INT32 lIllIllIII,
                                    ALE_UINT16 *start, ALE_UINT16 *next, char *
WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_BENGALI__
                                  ALE_INT32 IIIIllIIlII (ALE_UINT16 IIIIllllII,
                                    ALE_INT32 lIllllIlII, ALE_INT32 IIllIlIlII,
                                    ALE_INT32 IIllIlIllI, ALE_INT32 lIllIllIII,
                                    ALE_UINT16 *start, ALE_UINT16 *next, char *
WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_TAMIL__
                                  ALE_INT32 llIlIlIIIll (ALE_UINT16 IIIIllllII,
                                    ALE_INT32 lIllllIlII, ALE_INT32 IIllIlIlII,
                                    ALE_INT32 IIllIlIllI, ALE_INT32 lIllIllIII,
                                    ALE_UINT16 *start, ALE_UINT16 *next, char *
WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
                                  ALE_INT32 lIllIIlIIlI (ALE_UINT16 IIIIllllII,
                                    ALE_INT32 lIllllIlII, ALE_INT32 IIllIlIlII,
                                    ALE_INT32 IIllIlIllI, ALE_INT32 lIllIllIII,
                                    ALE_UINT16 *start, ALE_UINT16 *next, char *
WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GURMUKHI__
                                  ALE_INT32 lIlIIIIIlIl (ALE_UINT16 IIIIllllII,
                                    ALE_INT32 lIllllIlII, ALE_INT32 IIllIlIlII,
                                    ALE_INT32 IIllIlIllI, ALE_INT32 lIllIllIII,
                                    ALE_UINT16 *start, ALE_UINT16 *next, char *
WorkBuf);
                          #endif
                          #ifdef __ARPHIC_LAYOUTENGINE_GUJARATI__
                                  ALE_INT32 IllIIllIIII (ALE_UINT16 IIIIllllII,
                                    ALE_INT32 lIllllIlII, ALE_INT32 IIllIlIlII,
                                    ALE_INT32 IIllIlIllI, ALE_INT32 lIllIllIII,
                                    ALE_UINT16 *start, ALE_UINT16 *next, char *
WorkBuf);
                          #endif

                          
                          #ifdef __ARPHIC_LAYOUTENGINE_HINDI__
                            if ( ((*start) & 0xFF80) == 0x0900 || ((*start) & 
0xFE00) == 0xE000 )
                                  return  IIllllIlIll (IIIIllllII, lIllllIlII,
                                                     IIllIlIlII, IIllIlIllI,
                                                     lIllIllIII, start, next, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_BENGALI__
                            if ( ((*start) & 0xFF80) == 0x0980 || ((*start) & 
0xFF00) == 0xE300 || ((*start) & 0xFF00) == 0xE400 )
                                  return  IIIIllIIlII (IIIIllllII, lIllllIlII,
                                                     IIllIlIlII, IIllIlIllI,
                                                     lIllIllIII, start, next, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_TAMIL__
                            if ( ((*start) & 0xFF80) == 0x0B80 || ((*start) & 
0xFF00) == 0xE500 )
                                  return  llIlIlIIIll (IIIIllllII, lIllllIlII,
                                                     IIllIlIlII, IIllIlIllI,
                                                     lIllIllIII, start, next, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
                            if ( ((*start) & 0xFF80) == 0x0D80 || ((*start) & 
0xFE00) == 0xE600 )
                                  return  lIllIIlIIlI (IIIIllllII, lIllllIlII,
                                                     IIllIlIlII, IIllIlIllI,
                                                     lIllIllIII, start, next, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_GURMUKHI__
                            if ( ((*start) & 0xFF80) == 0x0A00 || ((*start) & 
0xFF80) == 0xE880 )
                                  return  lIlIIIIIlIl (IIIIllllII, lIllllIlII,
                                                     IIllIlIlII, IIllIlIllI,
                                                     lIllIllIII, start, next, 
WorkBuf);
                          #endif

                          #ifdef __ARPHIC_LAYOUTENGINE_GUJARATI__
                            if ( ((*start) & 0xFF80) == 0x0A80 || ((*start) & 
0xFF00) == 0xE900 )
                                  return  IllIIllIIII (IIIIllllII, lIllllIlII,
                                                     IIllIlIlII, IIllIlIllI,
                                                     lIllIllIII, start, next, 
WorkBuf);
                          #endif
                           return 0;
                        }














ALE_INT16 IIlIIIlIIll (ALE_UINT16 *AString, char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER

    struct AleSubStringForComposeType *lIlllllllI;
    ALE_UINT16 *p, *lIllIlllII;
    ALE_INT32 IIIIlIlllI;
    ALE_INT32 lIllllIIll;

   
   for ( p = AString, lIllIlllII = p; *p;  lIllIlllII ++ )
    {
      

      lIlllllllI = AleSeekSubStringForCompose (p, WorkBuf);
      if ( lIlllllllI != NULL && lIlllllllI-> GlyphIndex > 
AleSubStringForComposeType_NewGlyphMin )
       {
          *lIllIlllII = lIlllllllI-> GlyphIndex;
          for ( IIIIlIlllI = 0; IIIIlIlllI < AleSubStringForComposeType_MAXLEN
                 && lIlllllllI-> SubString [IIIIlIlllI]; IIIIlIlllI ++ )
            p ++;
        }
      else  
       {
           if ( *p < 0x7f )
              *lIllIlllII = *p;
           else
            {
               lIllllIIll = PAleGetGlyphIndex (*p, WorkBuf);
              if ( lIllllIIll < 0 )  
                *lIllIlllII =  0x20; 
              else
                 *lIllIlllII  = (ALE_UINT16) lIllllIIll;
            }
            p ++;
       }

    }  

   *lIllIlllII = 0;  


   return 1;
 }


   




     ALE_INT16 AleGetStringFont0 (ALE_INT16 tcodetype, ALE_UINT16 *AString,
                                      char *tFontBuf,
                                      ALE_INT16 ABufferRowByteTotal, ALE_INT16 
ABufferColumnByteTotal,
                                      AleFontMetrics *fm0,
                                      char *tCharFontBuf,  ALE_INT32 ACharSpace,
                                      ALE_UINT16 *ACharPosition,
                                      char *WorkBuf)
        {
           AleGetStringFontInfo lIlIIlIIll;

           AleMemset (&lIlIIlIIll, 0, sizeof (lIlIIlIIll));
           lIlIIlIIll. CodeType = tcodetype;
           lIlIIlIIll. String = AString;
           lIlIIlIIll. FontBuffer = tFontBuf;
           lIlIIlIIll. BufferRowByteTotal = ABufferRowByteTotal;
           lIlIIlIIll. BufferColumnByteTotal = ABufferColumnByteTotal;
           lIlIIlIIll. FontMetrics = fm0;
           lIlIIlIIll. CharFontBuffer = tCharFontBuf;
           lIlIIlIIll. CharSpace = (ALE_INT16) ACharSpace;
           lIlIIlIIll. CharPosition = ACharPosition;
           lIlIIlIIll. DoNotClearBuffer = 0;
           lIlIIlIIll. StartX = 0;
           lIlIIlIIll. StartY = 0;

           return AleGetStringFont (&lIlIIlIIll, WorkBuf);
        }






#ifdef __ARPHIC_LAYOUTENGINE_OLD_BENGALI__
   void lIlIIIllIlI(ALE_UINT16 *lIIlIllIlI,ALE_UINT16 *lIIlIIlIlI,ALE_INT32 
lIlllIllIl, char *WorkBuf);
#endif


ALE_INT16 AleGetStringFont (AleGetStringFontInfo *AInfo,
                                char *WorkBuf)
 {
   ALE_PREPARE_WORKBUFFER

   ALE_INT16 tcodetype;
#ifdef __ARPHIC_LAYOUTENGINE_OLD_BENGALI__
   ALE_UINT16 *IlllIIlIIII;
#else
   ALE_UINT16 *AString;
#endif
   char *tFontBuf;
   ALE_INT16 ABufferRowByteTotal;
   ALE_INT16 ABufferColumnByteTotal;
   AleFontMetrics *fm0;
   char *tCharFontBuf;
   ALE_INT16 ACharSpace;
   ALE_UINT16 *ACharPosition;  


   AleFontMetrics charfm, lIIIIIIIll;
   ALE_INT16 IIIlllIllI;
   ALE_UINT16 *lIllIlIIII;
   ALE_UINT16 llIIIIIIII;
   ALE_UINT16 IIIlIIIIII = 0;

   #if   (  defined (lIlIIllIII) || defined (IlIlIlllIl) )
   ALE_UINT16 llIIIlIlII;
   #endif

   ALE_INT32 IlIIIIlIlI;
   ALE_INT32 xstart, IlIIlllIIl, IIlIIlIIlI, llIllllllI, xlimit, ylimit;
   ALE_INT32 IIIIlIlllI;

   ALE_INT32 need_or = 0;
   ALE_INT32 rightcut, IIlIlIllII, lIIIlIlllII;

   char *lIlIIIIlll;

   ALE_INT32 phase;
   ALE_INT32 lllIIlIIIl, lllIIIIIll, IlllIIlllI;
   struct AleSubStringForComposeType *lIlllllllI;
        

    ALE_INT32 IllIIIlllI;   
    ALE_UINT16 *llIllllIlI;
    ALE_UINT16 *lIllIIllII;
    ALE_UINT16 lIlIllIllIl;
    ALE_UINT16 IIIlllIIlI, lllllIIIIIl;
    ALE_INT32 lIIlllIIll, IllIIllIIl, lllIlIIlll;

    ALE_INT32 IIlIlIIIII, lIlIIlIIIl;
               

    ALE_INT32 IIIlllIIII;


    #if  ( defined (__ARPHIC_LAYOUTENGINE_HINDI__) || defined (\
__ARPHIC_LAYOUTENGINE_BENGALI__) || defined (__ARPHIC_LAYOUTENGINE_GURMUKHI__) \
|| defined (__ARPHIC_LAYOUTENGINE_GUJARATI__) )
    ALE_INT16 IIlllIIlIl = 0;
    ALE_INT16 llIlIllIlI = 0;
    ALE_INT32 llllIIlIlI;
    #endif

    ALE_INT16 llIIllllIl = 0;
    ALE_UINT32 lllIIlIIlIl;

    ALE_UINT16 *IlllllIIll;

#ifdef __ARPHIC_BIDI_SUPPORT__
    ALE_UINT16 *IIlIlIIlIlI;
    ALE_INT32 lIIlllIlll;
#endif

    ALE_INT16 IIIIIIIIlI = ALE_SUCCESS_GETFONT;

    ALE_INT32 lIIllIlIlI;
    ALE_INT32 FHigBBOX;
    ALE_UINT16 IllIIllIlI;
    ALE_INT16 IlIIllIIlll;
    ALE_INT16 IlIlIIllll;


#ifdef __ARPHIC_LAYOUTENGINE_OLD_BENGALI__
    ALE_UINT16 *AString;
    ALE_INT16 llIlIlIIII;
    ALE_INT32 IlIlIIIlll;
#endif
    
    ALE_INT32 IIIllllllI = 0;

#ifdef __ARPHIC_LAYOUTENGINE_THAI__
    ALE_UINT16 *IIlIIlIIII, *llIIIlllIl;
    AleThaiReplaceInfo lIIlIlllII;
    ALE_UINT16 llIIllIlIIl;
#endif
    ALE_INT16 lIIlllIIIIl;


    ALE_CHECK_WORKBUFFER_CODE

    
    WInfo-> LastOutputStringClipped = 0;
    WInfo-> LastBiDiReOrderBuffer = NULL;

    AInfo-> HorizontalClipped = AInfo-> VerticalClipped = 0;

    
    if ( AInfo-> StartX < 0 || AInfo-> StartY < 0 )
       return ALE_ILLEGAL_START;

     tcodetype = AInfo-> CodeType;

    #ifdef __ARPHIC_LAYOUTENGINE_OLD_BENGALI__
           IlllIIlIIII = AInfo-> String;
           AString = WInfo-> InnerBengaliBuffer_OrgStr;
    #else
           AString = AInfo-> String;
    #endif

    tFontBuf = AInfo-> FontBuffer;
    ABufferRowByteTotal = AInfo-> BufferRowByteTotal;
    ABufferColumnByteTotal = AInfo-> BufferColumnByteTotal;
    fm0 = AInfo-> FontMetrics;
    tCharFontBuf = AInfo-> CharFontBuffer;
    ACharSpace = AInfo-> CharSpace;
    ACharPosition = AInfo-> CharPosition;

    lIIllIlIlI =  PAleGetFontWidthBBox (WorkBuf);
    FHigBBOX = PAleGetFontHeightBBox (WorkBuf);

    IlIIllIIlll = (ALE_INT16) PAlePrepareKernPairTable (WorkBuf);

#ifdef __ARPHIC_LAYOUTENGINE_HINDI__
    if ( WInfo-> RenderOption & ALE_RNDO_CompactHindi )
      llIlIllIlI = 1;
#endif

    

#ifdef __ARPHIC_LAYOUTENGINE_OLD_BENGALI__
    IlIlIIIlll = 0;
    for ( lIllIlIIII = IlllIIlIIII, IIIIlIlllI = 0; *lIllIlIIII; IIIIlIlllI ++, 
lIllIlIIII ++ )
      if ( !IlIlIIIlll && ((*lIllIlIIII) & 0xFF80) == 0x0980 )
         IlIlIIIlll = 1;

         
    if ( !IlIlIIIlll || !WInfo-> UseOldBengali)
      AString = AInfo-> String;  

    else if (IIIIlIlllI<250)    
      lIlIIIllIlI(AString,IlllIIlIIII,IIIIlIlllI, WorkBuf);

    else
      return ALE_ERROR_BIDI_INSUFFICIENT_BUFFER;

    WInfo-> LastRenderedStringLength = IIIIlIlllI;  
#else
    for ( lIllIlIIII = AString, IIIIlIlllI = 0; *lIllIlIIII; IIIIlIlllI ++, 
lIllIlIIII ++ )
      ;
    WInfo-> LastRenderedStringLength = IIIIlIlllI;  
#endif

#ifdef __ARPHIC_LAYOUTENGINE_THAI__
    AleMemset (&lIIlIlllII, 0, sizeof (AleThaiReplaceInfo));
#endif

    
    IlllllIIll = AString;



    if ( WInfo-> TextDirection )
     {
#ifdef __ARPHIC_BIDI_SUPPORT__
       if ( (IIlIlIIlIlI = WInfo-> GivenBiDiReOrderBuffer) == NULL )
        {
          IIlIlIIlIlI = WInfo-> InnerBiDiReOrderBuffer;
          lIIlllIlll = ALE_INNER_BIDI_BUFFER_MAXLEN;
        }
       else
          lIIlllIlll = WInfo-> GivenBiDiReOrderBufferSize / 3 / sizeof (
ALE_UINT16) - 1;

                    
       IlllllIIll = AleBiDiReOrder (AString,
                              IIlIlIIlIlI,
                              (WInfo-> TextDirection <= 2)? WInfo-> 
TextDirection - 1: 1,
                              (WInfo-> TextDirection <= 2)? 0: 
ALE_REORDER_ONLY_NECESSARY,  
                              lIIlllIlll, WorkBuf);

       if ( IlllllIIll == NULL )  
          IlllllIIll = AString, IIIIIIIIlI = ALE_ERROR_BIDI_INSUFFICIENT_BUFFER;

       else if ( IlllllIIll == AString ) 
         ;

       else  
         WInfo-> LastBiDiReOrderBuffer = IlllllIIll;
#endif
     }

    

        

   if ( tFontBuf != NULL )
    {
      if ( ABufferColumnByteTotal <= 0 || ABufferRowByteTotal <= 0 )
        return ALE_ILLEGAL_BUFFERSIZE;

      if ( AInfo-> DoNotClearBuffer == 0 )
         AleMemset (tFontBuf, 0, ((ALE_INT32)ABufferColumnByteTotal) * 
ABufferRowByteTotal);
      else
         need_or = 1;

      phase = 1;

      PAleCalculateBufferSizeInPixel (ABufferRowByteTotal, 
ABufferColumnByteTotal,
                                  &xlimit, &ylimit, WorkBuf);

      if ( tCharFontBuf == NULL )
         tCharFontBuf  = (char*) PAleGetCharFontCache (WorkBuf); 

      if ( xlimit <= 0 || ylimit <= 0 || xlimit > 32767 || ylimit > 32767 )
        return ALE_ILLEGAL_BUFFERSIZE;
    }
   else
    {
      phase = 0;

      if ( ABufferRowByteTotal > 0 && ABufferColumnByteTotal > 0 )
          PAleCalculateBufferSizeInPixel (ABufferRowByteTotal, 
ABufferColumnByteTotal,
                                  &xlimit, &ylimit, WorkBuf);
      else
         xlimit = ylimit = 0x7FFF;  
    }

   if ( AInfo-> StartX >= xlimit || AInfo-> StartY >= ylimit )
      return ALE_ILLEGAL_START;

   if ( AInfo-> StartY + FHigBBOX > ylimit )
      AInfo-> VerticalClipped = 1;


   
   AleMemset (&lIIIIIIIll, 0, sizeof (lIIIIIIIll));
   lIIIIIIIll. outBufHeight = (ALE_INT16) FHigBBOX;

   if ( ACharPosition != NULL )
      AleMemset (ACharPosition, 0, sizeof (ALE_UINT16) * (WInfo-> 
LastRenderedStringLength +1));

#ifdef __ARPHIC_LAYOUTENGINE_THAI__
    IIlIIlIIII = IlllllIIll;
    llIIIlllIl = ACharPosition; 
#endif


   

        
        WInfo-> CharGroupLastException = NULL;
        WInfo-> CharGroupLastExceptionStart = WInfo-> CharGroupLastExceptionEnd 
= NULL;
        WInfo-> CharGroupFirstChar = 0;
        WInfo-> PrevCharGroupMask = 0;
        WInfo-> PrevCharGroupAboveExtend = WInfo-> PrevCharGroupBelowExtend = 0;
        WInfo-> CurrCharGroupAboveExtend = WInfo-> CurrCharGroupBelowExtend = 0;

        
        IllIIIlllI = 0;
        llIllllIlI = lIllIIllII = NULL;
        IIIlllIIlI = lllllIIIIIl = 0;
        lIIlllIIll = 0; IllIIllIIl = 0; lllIlIIlll = 0;
        IIlIlIIIII = lIlIIlIIIl = 0;


        if ( phase == 0 )
          lIlIIIIlll = NULL; 
        else
          lIlIIIIlll = tCharFontBuf;  

        
        for ( IIIlllIllI = 1, IIlIIlIIlI = xstart = 0, IlIIlllIIl = 0,
                 lllIIlIIIl = lllIIIIIll = IlllIIlllI = 0,
                 lIllIlIIII = IlllllIIll; *lIllIlIIII || IllIIIlllI > 0 ; 
lIllIlIIII ++ )
           {


#ifdef __ARPHIC_LAYOUTENGINE_OLD_BENGALI__
              llIlIlIIII=BG_SPECIAL_ORGX;
              if ((*lIllIlIIII)==BG_SPECIAL_MARK_CODE && WInfo-> UseOldBengali )
              {
                lIllIlIIII++;
                llIlIlIIII=(ALE_INT16) (*lIllIlIIII);
                lIllIlIIII++;

                IIIllllllI+=2;

                #ifdef __ARPHIC_LAYOUTENGINE_THAI__
                   if ( ACharPosition != NULL &&
                        (WInfo-> RenderOption & ALE_RNDO_ThaiCharGroupEnabled) 
!= 0 )
                     {
                        
                        IlIllIllllI (IIlIIlIIII, llIIIlllIl, lIllIlIIII - 3);

                        
                        IIlIIlIIII = lIllIlIIII;
                        llIIIlllIl = ACharPosition + (lIllIlIIII - IlllllIIll - 
IIIllllllI);
                     }
                #endif
              }
#endif

              llIIIIIIII = *lIllIlIIII;  IlIIIIlIlI = tcodetype;  IIIlllIIII = 0
;

              if (IIIlllIllI)
              {
                IIIlIIIIII=0;

                #if   ( defined (lIlIIllIII) || defined (IlIlIlllIl) )
                llIIIlIlII=0;
                #endif
              }
              else if (IIIlIIIIII==0)
              {
                IIIlIIIIII= *(lIllIlIIII-1);

                #if   ( defined (lIlIIllIII) || defined (IlIlIlllIl))
                llIIIlIlII=0;
                #endif
              }
              else
              {
                #if   ( defined (lIlIIllIII) || defined (IlIlIlllIl))
                llIIIlIlII=IIIlIIIIII;
                #endif

                IIIlIIIIII= *(lIllIlIIII-1);
              }



              
              
              if ( !IllIIIlllI )
               {
                 if ( tcodetype == 1 && (lIllIIllII = lIlllIIIlIl (lIllIlIIII, 0
, WorkBuf)) != NULL )
                  {
                    llIllllIlI = lIllIlIIII;
                    WInfo-> CharGroupFirstChar = *lIllIlIIII;

                    
                    lIIIlIlIlII
                         (llIllllIlI, lIllIIllII, WorkBuf);

                    if ( ACharPosition != NULL )
                       AleSetUShort (ACharPosition + (lIllIlIIII - IlllllIIll - 
IIIllllllI), (ALE_UINT16) xstart, -(lIllIIllII - lIllIlIIII));

                    lIllIlIIII = lIllIIllII; 
                    IllIIIlllI = HCGP_Pre + 1;

                    if ( llIllllIlI > IlllllIIll &&
                         (*(llIllllIlI-1) == ZWJ || *(llIllllIlI-1) == ZWNJ) )
                      ;  
                    else
                      llIIllllIl = 0;
                  }
                 else  
                  {
                     WInfo-> PrevCharGroupMask = 0;
                     WInfo-> PrevCharGroupAboveExtend = WInfo-> 
PrevCharGroupBelowExtend = 0;
                     WInfo-> CurrCharGroupAboveExtend = WInfo-> 
CurrCharGroupBelowExtend = 0;
                  }
               }

              
              if ( IllIIIlllI &&  lIllIlIIII == lIllIIllII )
               {
                 
                 lllIIlIIlIl = WInfo-> CharGroupPhaseMask;
                 lllIIlIIlIl |= (HCGP_Mid_Mask);  

                 do { IllIIIlllI --; }
                  while ( IllIIIlllI > 0 &&
                          (lllIIlIIlIl & (1 << IllIIIlllI)) == 0 ) ;

                 if ( IllIIIlllI > 0 )     
                  {
                    

                    IIlIlIIIII = - IIIIIIIIIII (IIIlllIIlI, IllIIIlllI,
                              lIIlllIIll, IllIIllIIl, lllIlIIlll,
                              llIllllIlI, lIllIIllII, WorkBuf);

                    if ( IllIIIlllI != HCGP_Below && IllIIIlllI != HCGP_Above &&
                         IllIIIlllI != HCGP_MidAbove && IllIIIlllI != 
HCGP_MidBelow )
                         lIlIIlIIIl = IIlIlIIIII, IIlIlIIIII = 0;


                    
                    IIlIlllIIll
                         (IllIIIlllI, llIllllIlI, lIllIIllII, WorkBuf);

                    
                    lIllIlIIII = llIllllIlI;
                  }
                 else 
                  {
                    WInfo-> CharGroupFirstChar = 0, IIlIlIIIII = lIlIIlIIIl = 0;
                    WInfo-> PrevCharGroupMask = WInfo-> CharGroupPhaseMask;

                    WInfo-> PrevCharGroupAboveExtend = WInfo-> 
CurrCharGroupAboveExtend;
                    WInfo-> PrevCharGroupBelowExtend = WInfo-> 
CurrCharGroupBelowExtend;
                    WInfo-> CurrCharGroupAboveExtend = 0;
                    WInfo-> CurrCharGroupBelowExtend = 0;
                  }

                 
                 lIllIlIIII --;
                 continue;
               }

              
              if ( IllIIIlllI )
               {
                
                if ( WInfo-> CharGroupPhase [lIllIlIIII - llIllllIlI] != 
IllIIIlllI )
                 {
                    
                    IllIIllIlI = 0;
                    if ( IllIIIlllI == HCGP_Mid && !llIIllllIl && lIllIlIIII + 1
 == lIllIIllII )
                     {
#ifdef __ARPHIC_LAYOUTENGINE_HINDI__
                       if ( (WInfo-> CharGroupFirstChar & 0xFF80) ==0x0900  )
                          llIIIIIIII =  __HINDI__DUMMYCIRCLE, IllIIllIlI = 1;
#endif

#ifdef __ARPHIC_LAYOUTENGINE_BENGALI__
                       if ( (WInfo-> CharGroupFirstChar & 0xFF80) ==0x0980  )
                          llIIIIIIII =  __BENGALI__DUMMYCIRCLE, IllIIllIlI = 1;
#endif

#ifdef __ARPHIC_LAYOUTENGINE_TAMIL__
                       if ( (WInfo-> CharGroupFirstChar & 0xFF80) ==0x0B80 )
                          llIIIIIIII =  __TAMIL__DUMMYCIRCLE, IllIIllIlI = 1;
#endif

#ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
                       if ( (WInfo-> CharGroupFirstChar & 0xFF80) ==0x0D80 )
                          llIIIIIIII =  __SINHALA__DUMMYCIRCLE, IllIIllIlI = 1;
#endif

#ifdef __ARPHIC_LAYOUTENGINE_GURMUKHI__
                       if ( (WInfo-> CharGroupFirstChar & 0xFF80) ==0x0A00 )
                          llIIIIIIII =  __GURMUKHI__DUMMYCIRCLE, IllIIllIlI = 1;
#endif

#ifdef __ARPHIC_LAYOUTENGINE_GUJARATI__
                       if ( (WInfo-> CharGroupFirstChar & 0xFF80) ==0x0A80 )
                          llIIIIIIII =  __GUJARATI__DUMMYCIRCLE, IllIIllIlI = 1;
#endif
                     }
                    if ( !IllIIllIlI || PAleGetGlyphIndex (llIIIIIIII, WorkBuf) 
< 0 )
                      continue;
                 }
               else
                 {
                   
                   if ((lIlIllIllIl = WInfo-> CharGroupGlyphIndex [lIllIlIIII - 
llIllllIlI]) == 0xffff )
                     continue;
                   else if ( lIlIllIllIl != 0 )  
                    {
                      llIIIIIIII = lIlIllIllIl;

                      
                      IlIIIIlIlI = 1;
                    }

                   if ( IllIIIlllI == HCGP_Mid )
                    {
                       if ( !llIIllllIl )
                         llIIllllIl = 1;

                       if ( (WInfo-> CharGroupFlag [lIllIlIIII - llIllllIlI]) & 
CharGroupFlag_IsBelowMark )
                          IIIlllIIII += - IIIIIIIIIII (IIIlllIIlI, HCGP_Below,
                              lIIlllIIll, IllIIllIIl, lllIlIIlll,
                              llIllllIlI, lIllIIllII, WorkBuf);

                    }


                 }

               }  
              else  
               {
                      
                      if ( lllIIlIIIl == 0 )
                       {
                          if ( tcodetype == 1 )
                           {
                             if ( (lIlllllllI = AleSeekSubStringForCompose (
lIllIlIIII, WorkBuf)) != NULL )
                              {
                                if ( lIlllllllI-> GlyphIndex >= 
AleSubStringForComposeType_NewGlyphMin )  
                                 {
                                   
                                   for ( IIIIlIlllI = 1; IIIIlIlllI < 
AleSubStringForComposeType_MAXLEN; IIIIlIlllI ++ )
                                     if ( lIlllllllI-> SubString [IIIIlIlllI] !=
 0 && *lIllIlIIII)
                                       lIllIlIIII ++;

                                   
                                   llIIIIIIII = lIlllllllI-> GlyphIndex;

                                   
                                   IlIIIIlIlI = 1;



                                 }
                                else
                                 {
                                  switch (lIlllllllI-> GlyphIndex )
                                   {
                                     
                                   }
                                 }
                              }
                           } 
                       }  

                      
                      




                      
        #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                      if ( tcodetype == 1 )
                       {
                         if ( IlIIlIllIll (llIIIIIIII) )
                          {
                            if ( IlIlIIlIIII (llIIIIIIII))
                               IIIlllIIII += - lIIlllIIll + lllIlIIlll;
                            else
                               IIIlllIIII += - lIIlllIIll + IllIIllIIl;
                          }
                       }
        #endif
        #ifdef __ARPHIC_LAYOUTENGINE_HEBREW__
                      if ( tcodetype == 1 )
                       {
                         if ( lIlIIllIIII (llIIIIIIII) )
                          {
                            if ( IIIIllIIlll (llIIIIIIII))
                               IIIlllIIII += - lIIlllIIll + lllIlIIlll;
                            else
                               IIIlllIIII += - lIIlllIIll + IllIIllIIl;
                          }
                       }
        #endif


        #ifdef __ARPHIC_LAYOUTENGINE_THAI__
                      if ( tcodetype == 1 &&
                           ((llIIIIIIII & 0xFF80) == 0x0E00 || ((llIIIIIIII-
__ALE_THAI_ECCB) & 0xFF80) == 0xE200 )
                           )
                       {
                                    

                                #ifdef lllIlIIIlII
                                              
                                              if ( llIIIIIIII == 0x0E4D && 
lIllIlIIII [1] == 0x0E32 )
                                              {
                                                lIllIlIIII++;
                                                llIIIIIIII=0xE33;
                                              }
                                #endif

                               llIIIIIIII = IlllllllIII
                                     (llIIIIIIII, lIllIlIIII, IlllllIIll, &
lIIlIlllII, WorkBuf);


                                if ( AleIsThaiAboveMark (llIIIIIIII) )
                                   IIIlllIIII += IllIIllIIl;
                                else if ( AleIsThaiBelowMark (llIIIIIIII) )
                                   IIIlllIIII += lllIlIIlll;
                                else
                                 {
                                   llIIllIlIIl = llIIIIIIII - __ALE_THAI_ECCB;
                                   if ( AleIsThaiAboveGenMarkExtend (llIIllIlIIl
) )
                                      IIIlllIIII += IllIIllIIl;

                                   
                                 }


                     }
         #endif




               }  


              
             if ( llIIIIIIII == IllllllllII && WInfo-> TabWidth)
              {
                if ( ACharPosition != NULL )
                  ACharPosition [lIllIlIIII - IlllllIIll - IIIllllllI] = (
ALE_UINT16) xstart;

                xstart= ((xstart+WInfo->TabWidth) / WInfo->TabWidth) * WInfo->
TabWidth;

                if ( xstart >= xlimit )
                  xstart = xlimit - 1;

                IIlIIlIIlI = xstart;
                if ( IIIlllIllI )
                  IIIlllIllI = 0;

                  

                continue;
              }


              
             if ( llIIIIIIII == 0xFFFF )   
               IlIlIIllll = 0;

             else if ( PAleGetFont ((ALE_INT16) IlIIIIlIlI, llIIIIIIII,
                              lIlIIIIlll, 
                              &charfm, WorkBuf) == ALE_SUCCESS_GETFONT )
               IlIlIIllll = 1;    

             else 
              {
                    switch (WInfo-> DefaultChar)
                     {
                       case ALE_DEFAULTCHAR_NONE:
                             IlIlIIllll = 0; break;  

                       case ALE_DEFAULTCHAR_SPACE:

                             if ( !IllIIIlllI && ACharPosition != NULL && 
lIllIlIIII > IlllllIIll)
                               ACharPosition [lIllIlIIII - IlllllIIll - 
IIIllllllI] = (ALE_UINT16) xstart;

                             xstart += lIIllIlIlI;
                             if ( xstart >= xlimit )
                               xstart = xlimit;
                             IIlIIlIIlI = xstart;
                             if ( IIIlllIllI )
                               IIIlllIllI = 0;

                             IlIlIIllll = -1;
                             break;

                       case ALE_DEFAULTCHAR_STOP:
                             if ( !IllIIIlllI && ACharPosition != NULL && 
lIllIlIIII > IlllllIIll)
                               ACharPosition [lIllIlIIII - IlllllIIll - 
IIIllllllI] = (ALE_UINT16) xstart;
                             IlIlIIllll = -2; 
                             break;

                       default:
                          if ( PAleGetFont ((ALE_INT16) IlIIIIlIlI, WInfo-> 
DefaultChar,
                              lIlIIIIlll, 
                              &charfm, WorkBuf) == ALE_SUCCESS_GETFONT  )
                              IlIlIIllll = 1;
                          else
                              IlIlIIllll = 0;
                     }

                   if ( IlIlIIllll == -2 ) 
                    {
                       WInfo-> LastOutputStringClipped = lIllIlIIII - IlllllIIll
 - IIIllllllI + 1;
                       IIIIIIIIlI = ALE_MISSING_CHAR;
                       break;
                    }
              }

             if ( IlIlIIllll <= 0 )
              {
                if ( IlIlIIllll == 0 &&
                     !IllIIIlllI && ACharPosition != NULL && lIllIlIIII > 
IlllllIIll)
                  ACharPosition [lIllIlIIII - IlllllIIll - IIIllllllI] = 0xFFFF;
                continue;
              }


             if ( charfm. horiAdvance <= 0 &&
                   (WInfo-> RenderOption & ALE_RNDO_FirstCharNoZeroWidth) != 0 
&&
                    (IIIlllIIlI == 0
                      #ifdef __ARPHIC_LAYOUTENGINE_THAI__
                        || ((*lIllIlIIII & 0xFF80) == 0x0E00
                             && lIlIlllIIIl (IlllllIIll, lIllIlIIII))
                      #endif
                    )
               )
              {
                 

                 if ( charfm. OriginX < 0 )
                  xstart += (ALE_INT32) (-charfm. OriginX);
                 else
                  xstart += (ALE_INT32) (charfm. outBufWidth - charfm. 
horiAdvance);

                 lIIlllIIIIl = 1;
              }
             else
               lIIlllIIIIl = 0;

             rightcut = 0;
             IIlIlIllII = charfm. outBufWidth;

              
#ifdef __ARPHIC_LAYOUTENGINE_OLD_BENGALI__
              if (llIlIlIIII!=BG_SPECIAL_ORGX  && WInfo-> UseOldBengali )
              {
                charfm. OriginX =llIlIlIIII;
                charfm. horiAdvance =0;
              }
              else
                charfm. OriginX += (ALE_INT16)  (IIlIlIIIII + IIIlllIIII);
#else
              charfm. OriginX += (ALE_INT16)  (IIlIlIIIII + IIIlllIIII);
#endif

              if ( ACharSpace > 0 && charfm. horiAdvance == 0 )
                charfm. OriginX -= ACharSpace;


#ifdef lIlIIllIII
              if (lIlIlIlllI(IIIlIIIIII)&&(llIIIIIIII==0xe48)

              #ifndef IllIIlIllII
                  && (FHigBBOX == 12)
              #endif

                 )
              {
                charfm. OriginX --;
              }
              if (((IIIlIIIIII==0xe0b)||(IIIlIIIIII==0xe1b)||
                   (IIIlIIIIII==0xe1d)||(IIIlIIIIII==0xe1f)||(IIIlIIIIII==0xe2c)
)&&
                   lIlIlIlllI(llIIIIIIII))
              {
                charfm. OriginX --;
                charfm. OriginX --;
              }
              else if ((IIIlIIIIII==0xe0b)||(IIIlIIIIII==0xe1b)||
                   (IIIlIIIIII==0xe1d)||(IIIlIIIIII==0xe1f)||(IIIlIIIIII==0xe2c)
)
              {
                if ( llIIIIIIII >= 0x0E48 && llIIIIIIII <= 0x0E4B )
                {
                  charfm. OriginX --;
                  charfm. OriginX --;
                }
              }
              else if ((llIIIlIlII==0xe0b)||(llIIIlIlII==0xe1b)||
                   (llIIIlIlII==0xe1d)||(llIIIlIlII==0xe1f)||(llIIIlIlII==0xe2c)
)
              {
                if (( llIIIIIIII >= 0x0E48 && llIIIIIIII <= 0x0E4B )&&lIlIlIlllI
(IIIlIIIIII))
                {
                  charfm. OriginX --;
                  charfm. OriginX --;
                }
              }


              if (((IIIlIIIIII==0xe0a))&&
                   lIlIlIlllI(llIIIIIIII))
              {
                charfm. OriginX --;
              }
              else if ((IIIlIIIIII==0xe0a))
              {
                if ( llIIIIIIII >= 0x0E48 && llIIIIIIII <= 0x0E4B )
                {
                  charfm. OriginX --;
                }
              }
              else if ((llIIIlIlII==0xe0a))
              {
                if (( llIIIIIIII >= 0x0E48 && llIIIIIIII <= 0x0E4B )&&lIlIlIlllI
(IIIlIIIIII))
                {
                  charfm. OriginX --;
                }
              }
              if ((llIIIIIIII==0xe0a)&&(lIlIlIlllI(*(lIllIlIIII+1))))
                  charfm. OriginX ++;

#endif
#ifdef IlIlIlllIl
              if (AleIsThaiAboveMark(IIIlIIIIII)&&(llIIIIIIII==0xe48)

              #ifndef IllIIlIllII
                  && (FHigBBOX == 12)
              #endif

                 )
              {
                charfm. OriginX --;
              }
              if (((IIIlIIIIII==0xe0a)||(IIIlIIIIII==0xe0b)||(IIIlIIIIII==0xe1b)
||
                   (IIIlIIIIII==0xe1d)||(IIIlIIIIII==0xe1f)||(IIIlIIIIII==0xe2c)
)&&
                   AleIsThaiAboveMark(llIIIIIIII))
              {
                charfm. OriginX --;
                charfm. OriginX --;
              }
              if ((IIIlIIIIII==0xe0a)||(IIIlIIIIII==0xe0b)||(IIIlIIIIII==0xe1b)
||
                   (IIIlIIIIII==0xe1d)||(IIIlIIIIII==0xe1f)||(IIIlIIIIII==0xe2c)
)
              {
                if ( llIIIIIIII >= 0x0E48 && llIIIIIIII <= 0x0E4B )
                {
                  charfm. OriginX --;
                  charfm. OriginX --;
                }
              }
              if ((llIIIlIlII==0xe0a)||(llIIIlIlII==0xe0b)||(llIIIlIlII==0xe1b)
||
                   (llIIIlIlII==0xe1d)||(llIIIlIlII==0xe1f)||(llIIIlIlII==0xe2c)
)
              {
                if (( llIIIIIIII >= 0x0E48 && llIIIIIIII <= 0x0E4B )&&
AleIsThaiAboveMark(IIIlIIIIII))
                {
                  charfm. OriginX --;
                  charfm. OriginX --;
                }
              }



#endif

#ifdef lIllllllIlI
              
              if ((IIIlIIIIII>=0x900 && IIIlIIIIII<=0x97f)&&
                  (llIIIIIIII>=0x900 && llIIIIIIII<=0x97f)&&
                  (FHigBBOX == 12)&&
                  (llIlIIlllIl[llIIIIIIII-0x900]==1))
              {
                charfm. OriginX --;
                charfm. horiAdvance --;
              }
#endif
              if ( IllIIIlllI )
               {
                 if ( tcodetype == 1 )
                  {
                     
                     #if  ( defined (__ARPHIC_LAYOUTENGINE_HINDI__) || defined (\
__ARPHIC_LAYOUTENGINE_BENGALI__) || defined (__ARPHIC_LAYOUTENGINE_GURMUKHI__) \
|| defined (__ARPHIC_LAYOUTENGINE_GUJARATI__) )

                           if ( IIlllIIlIl )   
                            {
                                    if ( ((*llIllllIlI) & 0xFF80) == 0x0900 ) 
                                       llllIIlIlI = -charfm. Extend2;
                                    else if ( ((*llIllllIlI) & 0xFF80) == 0x0980
 ) 
                                       llllIIlIlI = -charfm. Extend2/2;
                                    else
                                       llllIIlIlI = 0;

                                    if ( llllIIlIlI )
                                     {
                                       charfm. OriginX -= (ALE_INT16)  
llllIIlIlI;
                                       charfm. horiAdvance -= (ALE_INT16) 
llllIIlIlI;
                                     }
                            }

                           if ( (WInfo-> CharGroupFlag [lIllIlIIII - llIllllIlI]
) & CharGroupFlag_HalfForm )
                             IIlllIIlIl = 1;

                           else if ( llIIIIIIII == ZWJ || llIIIIIIII == ZWNJ )
                             ;   

                           else if ( IllIIIlllI == HCGP_MidBelow || IllIIIlllI 
== HCGP_MidAbove )
                             ;   

                           else
                            {
                               if ( ((*llIllllIlI) & 0xFF80) == 0x0980 ) 
                                  IIlllIIlIl = (ALE_INT16) ((charfm. Extend2 % 2
)? 1: 0);

                               else if ( llIlIllIlI && ((*llIllllIlI) & 0xFF80) 
== 0x0900
                                         )
                                 {
                                   

                                   if  ( IllIIIlllI == HCGP_Mid || IllIIIlllI ==
 HCGP_Post ||
                                         IllIIIlllI == HCGP_Pre )
                                     IIlllIIlIl = 1;
                                   else if ( IllIIIlllI == HCGP_Above || 
IllIIIlllI == HCGP_Below )
                                      ; 
                                   else
                                     IIlllIIlIl = 0;
                                 }
                               else
                                  IIlllIIlIl = 0;
                            }

                     #endif
                  }

               }
              else  
               {
                #if  ( defined (__ARPHIC_LAYOUTENGINE_HINDI__) || defined (\
__ARPHIC_LAYOUTENGINE_BENGALI__) || defined (__ARPHIC_LAYOUTENGINE_GURMUKHI__) \
|| defined (__ARPHIC_LAYOUTENGINE_GUJARATI__) )
                IIlllIIlIl = 0;
                #endif
               }

              if ( lllIIlIIIl > 0 )
               {
                  switch ( lllIIlIIIl )
                   {
                     default:
                        xstart += charfm. OriginX, llIllllllI = charfm. OriginX;
                   }
                  IlllIIlllI ++;
                  if ( IlllIIlllI > lllIIIIIll )
                    lllIIlIIIl = lllIIIIIll = IlllIIlllI = 0;
               }
              else
                 xstart += charfm. OriginX, llIllllllI = charfm. OriginX;

              if ( lIlIIlIIIl )
                 xstart += lIlIIlIIIl, lIlIIlIIIl = 0;

              if ( IlIIllIIlll )
                 xstart += PAleCheckKernPair (lllllIIIIIl, llIIIIIIII, WorkBuf);

              if ( AInfo-> StartX + xstart < 0 )
               {
                 llIllllllI += ( -AInfo-> StartX - xstart);

                 if ( charfm. horiAdvance > 0 )
                   charfm. horiAdvance += (ALE_INT16) ( -AInfo-> StartX - xstart
);

                 xstart = -AInfo-> StartX;
               }

              
              
              if ( AInfo-> StartX + xstart >= xlimit &&
                   (!IllIIIlllI || lIllIlIIII == llIllllIlI ) )
                {
                  if ( charfm. horiAdvance <= 0 && AInfo-> StartX + xstart == 
xlimit &&
                       WInfo-> RightClippingMode != ALE_RIGHTCLIP_SAFE &&
                       PAleQueryDriverInfo (ALE_DRVINFO_ZEROADV_LOOSECLIP, 0, 
WorkBuf) )
                     ;
                        
                  else
                   {
                      if ( !WInfo-> LastOutputStringClipped )
                        WInfo-> LastOutputStringClipped = lIllIlIIII - 
IlllllIIll - IIIllllllI + 1;
                      break;
                   }
                }


              
              if ( AInfo-> StartX + xstart + IIlIlIllII > xlimit )
               {
                 if ( WInfo-> RightClippingMode == ALE_RIGHTCLIP_SAFE ||
                      (WInfo-> RightClippingMode == ALE_RIGHTCLIP_HORIADV &&
                       AInfo-> StartX + xstart + charfm. horiAdvance > xlimit ) 
)
                  {
                     WInfo-> LastOutputStringClipped = lIllIlIIII - IlllllIIll -
 IIIllllllI + 1;
                     break;
                  }
                 else
                   rightcut = 1;
               }

              if ( !IllIIIlllI && ACharPosition != NULL )
               {
                 if ( charfm. horiAdvance <= 0 && lIllIlIIII >  IlllllIIll && !
lIIlllIIIIl )
                   ACharPosition [lIllIlIIII - IlllllIIll - IIIllllllI] = 0xFFFF
;
                 else if ( xstart >= 0 )
                   ACharPosition [lIllIlIIII - IlllllIIll - IIIllllllI] = (
ALE_UINT16) xstart;
                 else
                   ACharPosition [lIllIlIIII - IlllllIIll - IIIllllllI] = 0;
               }

              if ( xstart < IIlIIlIIlI || IIlIlIllII > charfm. horiAdvance )
                need_or = 1;   

              
              if ( IIIlllIllI )
                AleMemcpy (&lIIIIIIIll, &charfm, sizeof (lIIIIIIIll));
              else
               {
                 if ( lIIIIIIIll. outBufHeight < charfm. outBufHeight )
                   lIIIIIIIll. outBufHeight = charfm. outBufHeight;
               }

              
              if ( phase == 0 )  
               {
               }
              else  
               {
                  lIIIlIlllII = PAleDrawCharOnBuffer (tFontBuf, 
ABufferRowByteTotal, ABufferColumnByteTotal,
                                 (ALE_INT16) IlIIIIlIlI, llIIIIIIII,
                                 lIlIIIIlll,  
                                 &charfm,
                                 AInfo-> StartX + xstart,
                                 AInfo-> StartY, xlimit, ylimit, need_or, 
rightcut, WorkBuf);
                  if ( rightcut && lIIIlIlllII == 1 )
                     rightcut = 0;  
               }

              if ( rightcut )  
               {
                     
                     if ( WInfo-> LastOutputStringClipped == 0 )
                        WInfo-> LastOutputStringClipped = lIllIlIIII - 
IlllllIIll - IIIllllllI + 1;
               }

             

             if ( IIIlllIllI )
               IIIlllIllI = 0;

             if ( xstart + IIlIlIllII > IlIIlllIIl )
                 IlIIlllIIl = xstart + IIlIlIllII;

             xstart += - llIllllllI + charfm. horiAdvance;

             if ( IllIIIlllI != HCGP_Above && IllIIIlllI != HCGP_Below &&
                  IllIIIlllI != HCGP_MidAbove &&  IllIIIlllI != HCGP_MidBelow )
               {
                 if ( charfm. horiAdvance > 0 )
                  {
                   IIIlllIIlI = llIIIIIIII;
                   lIIlllIIll = charfm. horiAdvance;
                   IllIIllIIl = charfm. Extend1;
                   lllIlIIlll = charfm. Extend2;

                   xstart += ACharSpace;
                  }
               }
             lllllIIIIIl = llIIIIIIII;

             IIlIIlIIlI = xstart;




           }  

           lIIIIIIIll. outBufWidth = (ALE_INT16) IlIIlllIIl;
           lIIIIIIIll. horiAdvance = (ALE_INT16) IIlIIlIIlI;
           lIIIIIIIll. Extend1 = lIIIIIIIll. Extend2 = 0;

           if ( lIIIIIIIll. outBufWidth > xlimit )
              lIIIIIIIll. outBufWidth = (ALE_INT16) xlimit;
           if ( lIIIIIIIll. horiAdvance > xlimit )
              lIIIIIIIll. horiAdvance = (ALE_INT16) xlimit;

           if ( lIIIIIIIll. outBufHeight > ylimit )
              lIIIIIIIll. outBufHeight = (ALE_INT16) ylimit;

           AInfo-> HorizontalClipped = (ALE_INT16) WInfo-> 
LastOutputStringClipped;

           if ( ACharPosition != NULL )
            {
               ACharPosition [lIllIlIIII - IlllllIIll - IIIllllllI] = lIIIIIIIll
. horiAdvance;

               #ifdef __ARPHIC_LAYOUTENGINE_THAI__
               if ( (WInfo-> RenderOption & ALE_RNDO_ThaiCharGroupEnabled) != 0 
)  
                 IlIllIllllI (IIlIIlIIII, llIIIlllIl, NULL);
               #endif
            }


   if ( fm0 != NULL )
     AleMemcpy (fm0, &lIIIIIIIll, sizeof (lIIIIIIIll));

    return IIIIIIIIlI;
 }





  

ALE_INT32 AleLastOutputStringClipped (char *WorkBuf)
 {
   ALE_PREPARE_WORKBUFFER
   return WInfo-> LastOutputStringClipped;
 }



   

ALE_INT16 AleSetTextDirection (ALE_INT16 type, char *WorkBuf)
 {
#ifdef  __ARPHIC_BIDI_SUPPORT__
   ALE_PREPARE_WORKBUFFER
   ALE_CHECK_WORKBUFFER_CODE

   if ( type >= 0 && type <= 3 )
    {
      WInfo-> TextDirection = type;
      return 0;
    }
   else
     return ALE_ERROR_BIDI_TYPE_NUMBER;

#else

   if ( type != 0 )
     return ALE_ERROR_BIDI_UNSUPPORTED;
   else
     return 0;

#endif
 }
ALE_INT16 AleGetTextDirection (char *WorkBuf)
 {
#ifdef  __ARPHIC_BIDI_SUPPORT__
   ALE_PREPARE_WORKBUFFER
   if ( WInfo-> CheckCode == ALE_WORKBUFFER_CHECKCODE )
     return WInfo-> TextDirection;
   else
     return (ALE_INT16) ALE_TEXTDIR_DEFAULT;
#else
   return (ALE_INT16) ALE_TEXTDIR_DEFAULT;
#endif

 }
ALE_INT16 AleIsUsingArabicTextDirection (char *WorkBuf)
 {
#ifdef  __ARPHIC_BIDI_SUPPORT__
   ALE_PREPARE_WORKBUFFER
   if ( WInfo-> CheckCode == ALE_WORKBUFFER_CHECKCODE )
      return (WInfo-> TextDirection == (ALE_INT16) ALE_TEXTDIR_ARABIC_MAJOR ||
           WInfo-> TextDirection == (ALE_INT16) ALE_TEXTDIR_ARABIC_SMART )? (
ALE_INT16) 1: (ALE_INT16) 0;
   else
      return (ALE_INT16) 0;
#else
   return (ALE_INT16)0;
#endif

 }

    

ALE_UINT16 *AleGetLastBiDiReorderBuffer (char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    ALE_CHECK_WORKBUFFER_RET(NULL)

    return WInfo-> LastBiDiReOrderBuffer;
 }

    

void AleSetBiDiReorderBuffer (ALE_UINT16 *ABuffer, ALE_INT32 ABufferSize, char *
WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    ALE_CHECK_WORKBUFFER_END

    WInfo-> GivenBiDiReOrderBuffer = ABuffer;
    WInfo-> GivenBiDiReOrderBufferSize = ABufferSize;

    WInfo-> LastBiDiReOrderBuffer = NULL;  
 }





       

ALE_INT32 AleGetCharIndex (ALE_INT32 x, ALE_UINT16 *ALastCharPosition, char *
WorkBuf)
 {
   ALE_PREPARE_WORKBUFFER
   ALE_INT32 IIIIlIlllI, lIIlIIIlll;
   ALE_UINT16 *p, *lIlIIIIlIl;
   ALE_INT32 lIllIlIlll;
   ALE_INT32 lIllIIlIll;

   ALE_CHECK_WORKBUFFER_RET(0)

   if ( ALastCharPosition == NULL )
     return 0;

   if ( x < 0 )
     return 0;

   if ( ALastCharPosition [0] != 0xFFFF && x < ALastCharPosition [0] )
     return 0;

   lIllIIlIll = WInfo-> LastRenderedStringLength;
   lIllIlIlll = lIllIIlIll;
   for ( IIIIlIlllI = 0, p = ALastCharPosition; IIIIlIlllI < lIllIIlIll; 
IIIIlIlllI = lIIlIIIlll, p = lIlIIIIlIl )
    {
      for ( lIlIIIIlIl = p + 1, lIIlIIIlll = IIIIlIlllI + 1; lIIlIIIlll < 
lIllIIlIll && *lIlIIIIlIl == 0xFFFF; lIlIIIIlIl ++, lIIlIIIlll ++ )
         ;
      if ( *p <= x && x <= *lIlIIIIlIl )
      {
        lIllIlIlll = IIIIlIlllI;
        break;
      }
    }

   if ( WInfo-> LastBiDiReOrderBuffer != NULL )
    {
      
      if ( lIllIlIlll >= 0 && lIllIlIlll < lIllIIlIll )
        return WInfo-> LastBiDiReOrderBuffer [(lIllIIlIll+1) + lIllIlIlll];
      else
        return lIllIlIlll + 1;
    }
   else  
     return lIllIlIlll + 1;
 }

       

ALE_INT32 AleGetDisplayOrder (ALE_INT32 index, char *WorkBuf)
 {
   ALE_PREPARE_WORKBUFFER
   ALE_INT32 IIIIlIlllI;
   ALE_UINT16 *p;
   ALE_INT32 lIllIIlIll;

   ALE_CHECK_WORKBUFFER_RET(index)

   if ( WInfo-> LastBiDiReOrderBuffer != NULL )
    {
      
      lIllIIlIll = WInfo-> LastRenderedStringLength;
      for ( IIIIlIlllI = 0, p = WInfo-> LastBiDiReOrderBuffer + (lIllIIlIll+1); 
IIIIlIlllI < lIllIIlIll; IIIIlIlllI ++, p ++ )
         if ( *p == index )
           return IIIIlIlllI + 1;

      return index;
    }
   else  
     return index;
 }

       

ALE_INT32 AleGetDisplayDirection (ALE_INT32 index, char *WorkBuf)
 {
   ALE_PREPARE_WORKBUFFER
   ALE_INT32 IIIIlIlllI;
   ALE_UINT16 *p;
   ALE_INT32 lIllIIlIll;

   ALE_CHECK_WORKBUFFER_RET(0)

   if ( WInfo-> LastBiDiReOrderBuffer != NULL )
    {
      
      lIllIIlIll = WInfo-> LastRenderedStringLength;
      for ( IIIIlIlllI = 0, p = WInfo-> LastBiDiReOrderBuffer + (lIllIIlIll+1); 
IIIIlIlllI < lIllIIlIll; IIIIlIlllI ++, p ++ )
         if ( *p == index )
           return p [lIllIIlIll+1];  

      if ( WInfo-> TextDirection >= 2 )
        return 1;
      else
        return 0;
    }
   else  
     return 0;
 }


             


ALE_INT32 AleGetDisplayLeft  (ALE_INT32 index, ALE_UINT16 *ALastCharPosition, 
char *WorkBuf)
 {
   ALE_PREPARE_WORKBUFFER
   ALE_INT32 IIIIlIlllI;
   ALE_INT32 x = 0;

   ALE_CHECK_WORKBUFFER_RET(0)

   if ( ALastCharPosition == NULL )
     return 0;

   if ( index < 1 )
     return 0;
   else if ( index > WInfo-> LastRenderedStringLength )
     return ALastCharPosition [WInfo-> LastRenderedStringLength];

   IIIIlIlllI = AleGetDisplayOrder (index, WorkBuf);
   if ( IIIIlIlllI >= 1 && IIIIlIlllI <= WInfo-> LastRenderedStringLength )
    {
      while ( IIIIlIlllI >= 1 && (x = ALastCharPosition [IIIIlIlllI-1]) == 
0xFFFF )
        IIIIlIlllI --;
      return x;
    }
   else
     return 0;
 }

    
ALE_INT32 AleGetDisplayRight  (ALE_INT32 index, ALE_UINT16 *ALastCharPosition, 
char *WorkBuf)
 {
   ALE_PREPARE_WORKBUFFER
   ALE_INT32 IIIIlIlllI;
   ALE_INT32 x = 0;

   ALE_CHECK_WORKBUFFER_RET(0)

   if ( ALastCharPosition == NULL )
     return 0;

   if ( index < 1 )
     return 0;
   else if ( index > WInfo-> LastRenderedStringLength )
     return ALastCharPosition [WInfo-> LastRenderedStringLength];

   IIIIlIlllI = AleGetDisplayOrder (index, WorkBuf);
   if ( IIIIlIlllI >= 1 && IIIIlIlllI <= WInfo-> LastRenderedStringLength )
    {
       while ( IIIIlIlllI <= WInfo-> LastRenderedStringLength &&
                  (x = ALastCharPosition [IIIIlIlllI-1  +1]) == 0xFFFF )
         IIIIlIlllI ++;
       return x;
    }
   else
     return 0;
 }



             
ALE_INT32 AleGetCursorPrevIndex (ALE_INT32 index, ALE_UINT16 *ALastCharPosition,
 char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    ALE_INT32 IIIIIIIIlI, orgx, lIIIllllll;

    ALE_CHECK_WORKBUFFER_RET(1)

    if ( index <= 1 )
      return 1;

    if ( index > WInfo-> LastRenderedStringLength + 1)
      index = WInfo-> LastRenderedStringLength + 1;

    orgx = AleGetDisplayLeft (index, ALastCharPosition, WorkBuf);
    IIIIIIIIlI = index;

    
    while ( IIIIIIIIlI > 1 &&
            AleGetDisplayLeft (IIIIIIIIlI, ALastCharPosition, WorkBuf) == orgx )
       IIIIIIIIlI --;

    
    while ( IIIIIIIIlI > 1 && ((lIIIllllll = AleGetDisplayOrder (IIIIIIIIlI, 
WorkBuf)) >= 1 &&
                 lIIIllllll <= WInfo-> LastRenderedStringLength &&
                 ALastCharPosition [lIIIllllll-1] == 0xFFFF) )
       IIIIIIIIlI--;

    return IIIIIIIIlI;
 }

    
ALE_INT32 AleGetCursorNextIndex (ALE_INT32 index, ALE_UINT16 *ALastCharPosition,
 char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER

    ALE_INT32 IIIIIIIIlI, orgx, lIIIllllll;

    ALE_CHECK_WORKBUFFER_RET(1)

    if ( index < 1 )
      return 1;
    else if ( index >= WInfo-> LastRenderedStringLength + 1)
      return WInfo-> LastRenderedStringLength + 1;

    orgx = AleGetDisplayLeft (index, ALastCharPosition, WorkBuf);
    IIIIIIIIlI = index;

    
    while ( IIIIIIIIlI <= WInfo-> LastRenderedStringLength &&
            AleGetDisplayLeft (IIIIIIIIlI, ALastCharPosition, WorkBuf) == orgx )
       IIIIIIIIlI ++;

    
    while ( IIIIIIIIlI <= WInfo-> LastRenderedStringLength &&
                 ((lIIIllllll = AleGetDisplayOrder (IIIIIIIIlI, WorkBuf)) >= 1 
&&
                 lIIIllllll <= WInfo-> LastRenderedStringLength &&
                 ALastCharPosition [lIIIllllll-1] == 0xFFFF) )
       IIIIIIIIlI++;

    return IIIIIIIIlI;
 }

ALE_INT32 AleSetLastRenderedStringLength (ALE_INT32 ANewLength, char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    WInfo-> LastRenderedStringLength = ANewLength;
    return 0;
 }


ALE_INT16 AleSetTab (ALE_UINT16 tabval, char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    WInfo-> TabWidth = tabval;
    return 0;
 }

ALE_INT32 AleSetDefaultChar (ALE_UINT16 charcode, char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    WInfo-> DefaultChar = charcode;
    return 0;
 }


ALE_INT16 AleSetRightClippingMode (ALE_INT16 AMode, char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    ALE_CHECK_WORKBUFFER_RET(0)

    if ( AMode == ALE_RIGHTCLIP_HORIADV  &&
         !PAleQueryDriverInfo (ALE_DRVINFO_SUPPORT_HORIADV_CLIP, 0, WorkBuf))
        return 0; 

    else if ( AMode == ALE_RIGHTCLIP_DISPLAYALL  &&
         !PAleQueryDriverInfo (ALE_DRVINFO_SUPPORT_PARTIAL_CHAR, 0, WorkBuf))
        return 0; 

    WInfo-> RightClippingMode = AMode;
    return 1;
 }


ALE_INT16 AleGetRightClippingMode (char *WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    ALE_CHECK_WORKBUFFER_RET(ALE_RIGHTCLIP_SAFE)

    return WInfo-> RightClippingMode;
 }

ALE_INT16 AleEnableThaiCharGroup (ALE_INT32 enabled, char *WorkBuf)
 {
    return AleSetRenderOption (ALE_RNDO_ThaiCharGroupEnabled, enabled, WorkBuf);
 }


    #ifdef __ARPHIC_LAYOUTENGINE_THAI__
       
       ALE_UINT16 *IllIIlIIIl (ALE_UINT16 *start);
    #endif

ALE_UINT16 *TryToFindNextThaiCharGroup (ALE_UINT16 *start)
 {

    #ifdef __ARPHIC_LAYOUTENGINE_THAI__
      return IllIIlIIIl (start);
    #else
      return NULL;
    #endif

 }

ALE_INT16 AleSetRenderOption (ALE_UINT32 option, ALE_INT32 enabled, char *
WorkBuf)
 {
    ALE_PREPARE_WORKBUFFER
    ALE_CHECK_WORKBUFFER_CODE

    switch (option)
     {
        #ifdef __ARPHIC_LAYOUTENGINE_THAI__
        case ALE_RNDO_ThaiCharGroupEnabled:
        #endif

        #ifdef __ARPHIC_LAYOUTENGINE_SINHALA__
        case ALE_RNDO_SinhalaAutoCombine:
        #endif

        case ALE_RNDO_FirstCharNoZeroWidth:

        #ifdef __ARPHIC_LAYOUTENGINE_HINDI__
        case ALE_RNDO_CompactHindi:
        #endif


           if ( enabled )
             WInfo-> RenderOption |= (ALE_UINT16) option;
           else if ( WInfo-> RenderOption & option )
             WInfo-> RenderOption ^= (ALE_UINT16) option;
           return 0;

     }

      return ALE_NOT_SUPPORTED;

 }



ALE_INT32 AleUseOldBengali (ALE_UINT16 s, char *WorkBuf)
 {
    #ifdef __ARPHIC_LAYOUTENGINE_OLD_BENGALI__
    ALE_PREPARE_WORKBUFFER
    WInfo-> UseOldBengali = s;
    #endif
    return 0;
 }


   

    #ifndef __ARPHIC_LAYOUTENGINE_ARABIC__
    void AleSetBiDiBorderJoinInArabic (ALE_UINT16 CharBeforeBegin, ALE_UINT16 
CharAfterEnd, char *WorkBuf)
     {
     }
    #endif



ALE_UBYTE *AleMemcpy(void *dest ,void *src , ALE_INT32 len)
{
   ALE_INT32 IIIIIIlIII;

#ifndef  lIIIIIlIll
   

   ALE_UBYTE *lIlIlIIIII ,*IIlIIIIIIl;
   ALE_UINT32 *lllIlIIlIl ,*IIlIllIlII;
   ALE_INT32 IIIIIllIIl, lIlllIIlll;
   ALE_UINT32 IlIIIIlIIl, IIIlllIlIl;

   if ( (unsigned) len >= sizeof (ALE_UINT32) )
     lIlllIIlll = len / sizeof (ALE_UINT32), IIIIIllIIl = len % sizeof (
ALE_UINT32);
   else
     IIIIIllIIl = len, lIlllIIlll = 0;

   lIlIlIIIII = (ALE_UBYTE*) dest;
   IIlIIIIIIl = (ALE_UBYTE*) src;

   
   IlIIIIlIIl = (ALE_UINT32) dest;
   IIIlllIlIl = (ALE_UINT32) src;
   if ( IlIIIIlIIl % sizeof (ALE_UINT32) || IIIlllIlIl % sizeof (ALE_UINT32) )
     IIIIIllIIl = len, lIlllIIlll = 0;

   if ( lIlllIIlll > 0 )
    {
      lllIlIIlIl = (ALE_UINT32*) dest;
      IIlIllIlII = (ALE_UINT32*) src;
      for ( IIIIIIlIII = 0; IIIIIIlIII < lIlllIIlll; IIIIIIlIII ++, lllIlIIlIl 
++, IIlIllIlII ++ )
        *lllIlIIlIl = *IIlIllIlII;
      lIlIlIIIII += lIlllIIlll * sizeof (ALE_UINT32), IIlIIIIIIl += lIlllIIlll *
 sizeof (ALE_UINT32);
    }
   if ( IIIIIllIIl > 0 )
    {
      for ( IIIIIIlIII = 0; IIIIIIlIII < IIIIIllIIl; IIIIIIlIII ++, lIlIlIIIII 
++, IIlIIIIIIl ++ )
        *lIlIlIIIII = *IIlIIIIIIl;
    }
#else
   ALE_UBYTE *lIlIlIIIII ,*IIlIIIIIIl;
   lIlIlIIIII= (ALE_UBYTE*) dest;
   IIlIIIIIIl=  (ALE_UBYTE*) src;
   for(IIIIIIlIII=0 ;IIIIIIlIII<len ;IIIIIIlIII++)
      lIlIlIIIII[IIIIIIlIII]=IIlIIIIIIl[IIIIIIlIII];
#endif

   return (ALE_UBYTE*)dest;
}


ALE_UBYTE *AleMemset(void *ss ,ALE_UBYTE IIIlIlllll ,ALE_INT32 len)
{
   

#ifndef  lIIIIIlIll
   register ALE_INT32 IIIIIIlIII;
   register ALE_UBYTE *p;
   register ALE_UINT32 *IlIllIllIl;
   ALE_INT32 lIlllIIlll, IIIIIllIIl;
   ALE_UINT32 IlIIIIlIIl;
   ALE_UINT32 IlIIIIlIll;


   
   IlIIIIlIIl  = (ALE_UINT32) ss;

   if ( IIIlIlllll != 0 || (unsigned) len < sizeof (ALE_UINT32) || IlIIIIlIIl % 
sizeof (ALE_UINT32) )
    {
     for(IIIIIIlIII=0, p = (ALE_UBYTE*) ss ;IIIIIIlIII<len  ;IIIIIIlIII++, p ++ 
)
      *p = IIIlIlllll;
    }
   else
    {
      lIlllIIlll = len / sizeof (ALE_UINT32);
      IIIIIllIIl = len % sizeof (ALE_UINT32);
      IlIIIIlIll = IIIlIlllll;  IlIIIIlIll <<= 24;
      IlIIIIlIll |= IIIlIlllll; IlIIIIlIll <<=16;
      IlIIIIlIll |= IIIlIlllll; IlIIIIlIll <<= 8;
      IlIIIIlIll |= IIIlIlllll;
      for  (IIIIIIlIII = 0, IlIllIllIl = (ALE_UINT32*) ss; IIIIIIlIII < 
lIlllIIlll; IIIIIIlIII ++, IlIllIllIl ++ )
        *IlIllIllIl = IlIIIIlIll;
      for  (IIIIIIlIII = 0, p = ((ALE_UBYTE*)ss) + lIlllIIlll*sizeof (ALE_UINT32
); IIIIIIlIII < IIIIIllIIl; IIIIIIlIII ++, p ++ )
        *p =IIIlIlllll;
    }
#else
   ALE_INT32 IIIIIIlIII;
   ALE_UBYTE *IIlllIlIll;

   IIlllIlIll = (ALE_UBYTE*) ss;
   for(IIIIIIlIII=0 ;IIIIIIlIII<len ;IIIIIIlIII++)
      IIlllIlIll [IIIIIIlIII]=(ALE_UBYTE)IIIlIlllll;
#endif
   return (ALE_UBYTE*) ss;
}


#ifdef __cplusplus
 };
#endif


