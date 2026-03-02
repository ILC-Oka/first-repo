


#include "aledef.h"

#ifdef __cplusplus
extern "C"
 {
#endif


 
        #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
               ALE_INT32 IlIlIIlIIII (ALE_UINT16 c)
                {
                  if ( c < 0x0600 || c > 0x06FF )
                    return 0;
                  else if ( c == 0x064D || c == 0x0650 || c == 0x0655 || c == 
0x0656 ||
                       c == 0x06E3 || c == 0x06EA || c == 0x06ED )
                     return 1;
                  else
                     return 0;
                }
               ALE_INT32 IlIIlIllIll (ALE_UINT16 c)
                {
                        

                                     
                  if ( c >= 0xE281 + __ALE_ARABIC_ECCB && c <= 0xE283 + 
__ALE_ARABIC_ECCB )
                    return 1; 

                  else if ( c < 0x0600 || c > 0x06FF )
                    return 0;

                  else if ( (c >= 0x0610 && c <= 0x0615) ||
                            (c >= 0x064B && c <= 0x0658) ||
                             c == 0x0670 ||
                            (c >= 0x06D6 && c <= 0x06ED &&
                              c != 0x06DD && c != 0x06DE && c != 0x06E9)  )
                     return 1;
                  else
                     return 0;
                }
        #endif

 

#ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                  enum lIllIIIIlll
                   {
                      llIIlIlIlI = 0,

                      lIlIllIllI, IIIIlIIlllI, IIlIIlIlII,
                      IllllIIlll,

                      llIlIIIlIlI
                   };

                  struct IIIIlIIllI
                   {
                     ALE_INT16  Type;
                     ALE_UINT16 lIlIlIIlIIl, IlllIIlIllI, IIIlllllIIl, 
lIIlIlIllII;
                     ALE_INT16 Padding;

                   };
                  const struct IIIIlIIllI IlIlIIlllll [] =
                     {
                        
                        { llIIlIlIlI,    0xFE80, 0, 0, 0 },                 
                        { lIlIllIllI, 0xFE81, 0xFE82, 0, 0 },            
                        { lIlIllIllI, 0xFE83, 0xFE84, 0, 0 },            
                        { lIlIllIllI, 0xFE85, 0xFE86, 0, 0 },            
                        { lIlIllIllI, 0xFE87, 0xFE88, 0, 0 },            
                        { IIlIIlIlII,  0xFE89, 0xFE8A, 0xFE8C, 0xFE8B },  
                        { lIlIllIllI, 0xFE8D, 0xFE8E, 0, 0 },            
                        { IIlIIlIlII,  0xFE8F, 0xFE90, 0xFE92, 0xFE91 },  
                        { lIlIllIllI, 0xFE93, 0xFE94, 0, 0 },            
                        { IIlIIlIlII,  0xFE95, 0xFE96, 0xFE98, 0xFE97 },  
                        { IIlIIlIlII,  0xFE99, 0xFE9A, 0xFE9C, 0xFE9B },  
                        { IIlIIlIlII,  0xFE9D, 0xFE9E, 0xFEA0, 0xFE9F },  
                        { IIlIIlIlII,  0xFEA1, 0xFEA2, 0xFEA4, 0xFEA3 },  
                        { IIlIIlIlII,  0xFEA5, 0xFEA6, 0xFEA8, 0xFEA7 },  
                        { lIlIllIllI, 0xFEA9, 0xFEAA, 0, 0 },            
                        { lIlIllIllI, 0xFEAB, 0xFEAC, 0, 0 },            
                        { lIlIllIllI, 0xFEAD, 0xFEAE, 0, 0 },            
                        { lIlIllIllI, 0xFEAF, 0xFEB0, 0, 0 },            
                        { IIlIIlIlII,  0xFEB1, 0xFEB2, 0xFEB4, 0xFEB3 },  
                        { IIlIIlIlII,  0xFEB5, 0xFEB6, 0xFEB8, 0xFEB7 },  
                        { IIlIIlIlII,  0xFEB9, 0xFEBA, 0xFEBC, 0xFEBB },  
                        { IIlIIlIlII,  0xFEBD, 0xFEBE, 0xFEC0, 0xFEBF },  
                        { IIlIIlIlII,  0xFEC1, 0xFEC2, 0xFEC4, 0xFEC3 },  
                        { IIlIIlIlII,  0xFEC5, 0xFEC6, 0xFEC8, 0xFEC7 },  
                        { IIlIIlIlII,  0xFEC9, 0xFECA, 0xFECC, 0xFECB },  
                        { IIlIIlIlII,  0xFECD, 0xFECE, 0xFED0, 0xFECF },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IllllIIlll, 0,  0,   0,       0     },  
                        { IIlIIlIlII,  0xFED1, 0xFED2, 0xFED4, 0xFED3 },  
                        { IIlIIlIlII,  0xFED5, 0xFED6, 0xFED8, 0xFED7 },  
                        { IIlIIlIlII,  0xFED9, 0xFEDA, 0xFEDC, 0xFEDB },  
                        { IIlIIlIlII,  0xFEDD, 0xFEDE, 0xFEE0, 0xFEDF },  
                        { IIlIIlIlII,  0xFEE1, 0xFEE2, 0xFEE4, 0xFEE3 },  
                        { IIlIIlIlII,  0xFEE5, 0xFEE6, 0xFEE8, 0xFEE7 },  
                        { IIlIIlIlII,  0xFEE9, 0xFEEA, 0xFEEC, 0xFEEB },  
                        { lIlIllIllI, 0xFEED, 0xFEEE, 0,      0 },       
                        { IIlIIlIlII,  0xFEEF, 0xFEF0, 0, 0},  
                        { IIlIIlIlII,  0xFEF1, 0xFEF2, 0xFEF4, 0xFEF3 }   
                     };

#ifdef __ARPHIC_LAYOUTENGINE_ARABIC_EXTEND__
                  const struct IIIIlIIllI IIllllllIIl [] =
                     {
                        
                        { lIlIllIllI, 0xFB50, 0xFB51, 0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB66, 0xFB67, 0xFB69, 0xFB68 },  
                        { IIlIIlIlII,  0xFB5E, 0xFB5F, 0xFB61, 0xFB60 },  
                        { IIlIIlIlII,  0xFB52, 0xFB53, 0xFB55, 0xFB54 },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB56, 0xFB57, 0xFB59, 0xFB58 },  
                        { IIlIIlIlII,  0xFB62, 0xFB63, 0xFB65, 0xFB64 },  

                        { IIlIIlIlII,  0xFB5A, 0xFB5B, 0xFB5D, 0xFB5C },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB76, 0xFB77, 0xFB79, 0xFB78 },  
                        { IIlIIlIlII,  0xFB72, 0xFB73, 0xFB75, 0xFB74 },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB7A, 0xFB7B, 0xFB7D, 0xFB7C },  
                        { IIlIIlIlII,  0xFB7E, 0xFB7F, 0xFB81, 0xFB80 },  
                        { lIlIllIllI, 0xFB88, 0xFB89, 0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { lIlIllIllI, 0xFB84, 0xFB85, 0,      0      },  
                        { lIlIllIllI, 0xFB82, 0xFB83, 0,      0      },  
                        { lIlIllIllI, 0xFB86, 0xFB87, 0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  

                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { lIlIllIllI, 0xFB8C, 0xFB8D, 0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { lIlIllIllI, 0xFB8A, 0xFB8B, 0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  

                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB6A, 0xFB6B, 0xFB6D, 0xFB6C },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB6E, 0xFB6F, 0xFB71, 0xFB70 },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB8E, 0xFB8F, 0xFB91, 0xFB90 },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFBD3, 0xFBD4, 0xFBD6, 0xFBD5 },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB92, 0xFB93, 0xFB95, 0xFB94 },  

                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB9A, 0xFB9B, 0xFB9D, 0xFB9C },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFB96, 0xFB97, 0xFB99, 0xFB98 },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { lIlIllIllI, 0xFB9E, 0xFB9F, 0,      0      },  
                        { IIlIIlIlII,  0xFBA0, 0xFBA1, 0xFBA3, 0xFBA2 },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { IIlIIlIlII,  0xFBAA, 0xFBAB, 0xFBAD, 0xFBAC },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  

                        { lIlIllIllI, 0xFBA4, 0xFBA5, 0,      0      },  
                        { IIlIIlIlII,  0xFBA6, 0xFBA7, 0xFBA9, 0xFBA8 },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { lIlIllIllI, 0xFBE0, 0xFBE1, 0,      0      },  
                        { lIlIllIllI, 0xFBD9, 0xFBDA, 0,      0      },  
                        { lIlIllIllI, 0xFBD7, 0xFBD8, 0,      0      },  
                        { lIlIllIllI, 0xFBDB, 0xFBDC, 0,      0      },  
                        { lIlIllIllI, 0xFBE2, 0xFBE3, 0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { lIlIllIllI, 0xFBDE, 0xFBDF, 0,      0      },  
                        { IIlIIlIlII,  0xFBFC, 0xFBFD, 0xFBFF, 0xFBFE },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  

                        { IIlIIlIlII,  0xFBE4, 0xFBE5, 0xFBE7, 0xFBE6 },  
                        { llIIlIlIlI,    0     , 0,      0,      0      },  
                        { lIlIllIllI, 0xFBAE, 0xFBAF, 0,      0      },  
                        { lIlIllIllI, 0xFBB0, 0xFBB1, 0,      0      }   



                     };
#endif

                  

                  ALE_INT32 lllIlIIllI (ALE_UINT16 c, const struct IIIIlIIllI **
IlIlIlIIll)
                   {
                     const struct IIIIlIIllI *lIIllllIlII;
                     if ( IlIlIlIIll == NULL )
                       IlIlIlIIll = &lIIllllIlII;
                     else
                       *IlIlIlIIll = NULL;
                     if ( c >= 0x0621 && c <= 0x064A )
                      {
                        *IlIlIlIIll = IlIlIIlllll + (c-0x0621);
                        return (ALE_INT32) ((*IlIlIlIIll)-> Type);
                      }
                     else if ( (c >= 0x0610 && c <= 0x0615) ||
                               (c >= 0x064B && c <= 0x0658) ||
                                c == 0x0670 ||
                               (c >= 0x06D6 && c <= 0x06ED)  )
                       return llIlIIIlIlI;
                     else if ( c == ZWJ )
                       return IllllIIlll;

#ifdef __ARPHIC_LAYOUTENGINE_ARABIC_EXTEND__
                     else if ( c >= 0x0671 && c <= 0x06D3 )
                      {
                        *IlIlIlIIll = IIllllllIIl + (c-0x0671);
                        return (ALE_INT32) ((*IlIlIlIIll)-> Type);
                      }
#endif

                     else
                       return llIIlIlIlI;
                   }



                  #define lllllIlIlII  0x0001
                  #define IIlIIIIIlIl  0x0002
                  #define lIIllIlllll  0x0004
                  #define lIlIIIIlIlI  0x0008
                  #define llIIIIIlIIl  0x0010
                  #define lllIlllIIII  0x0020
                  #define lIIllIlIIlI  0x0040
                  #define llllllllllI  0x0080

                  ALE_UINT32 lIlIlllIlll (ALE_UINT16 c)
                   {
                      if ( c >= 0x064B && c <= 0x0652 )
                         return  ((ALE_UINT32) 1L) <<( c - 0x064B);
                      else
                         return 0;
                   }

                  struct AleCombineMarkInfoType llllIIllllI [] =
                   {
                        
                     
                     { lIlIIIIlIlI | lIIllIlIIlI, 0xE281 + __ALE_ARABIC_ECCB },
                     { llIIIIIlIIl | lIIllIlIIlI, 0xE282 + __ALE_ARABIC_ECCB },
                     { lllIlllIIII | lIIllIlIIlI, 0xE283 + __ALE_ARABIC_ECCB },
                     


                     { 0, 0} 
                   };


                 void AleSetBiDiBorderJoinInArabic (ALE_UINT16 CharBeforeBegin, 
ALE_UINT16 CharAfterEnd, char *WorkBuf)
                  {
                     ALE_INT32 llIlIIIlll;
                     ALE_PREPARE_WORKBUFFER

                     if ( WorkBuf == NULL )
                       return;

                     ALE_CHECK_WORKBUFFER_END

                     if ( CharBeforeBegin != 0xFFFF )
                      {
                         if ( CharBeforeBegin &&
                               ( (llIlIIIlll = lllIlIIllI (CharBeforeBegin, NULL
))  == IIlIIlIlII
                                 || llIlIIIlll == IIIIlIIlllI || llIlIIIlll == 
IllllIIlll ) )
                            WInfo-> BiDiReOrdefFlag |= 
ALE_BIDIREORDER_BEGINBORDERJOIN;
                         else if ( WInfo-> BiDiReOrdefFlag & 
ALE_BIDIREORDER_BEGINBORDERJOIN )
                            WInfo-> BiDiReOrdefFlag ^= 
ALE_BIDIREORDER_BEGINBORDERJOIN;
                      }

                     if ( CharAfterEnd != 0xFFFF )
                      {
                         if ( CharAfterEnd &&
                               ( (llIlIIIlll = lllIlIIllI (CharAfterEnd, NULL))
  == IIlIIlIlII
                                 || llIlIIIlll == lIlIllIllI || llIlIIIlll == 
IllllIIlll ) )
                            WInfo-> BiDiReOrdefFlag |= 
ALE_BIDIREORDER_ENDBORDERJOIN;
                         else if ( WInfo-> BiDiReOrdefFlag & 
ALE_BIDIREORDER_ENDBORDERJOIN )
                            WInfo-> BiDiReOrdefFlag ^= 
ALE_BIDIREORDER_ENDBORDERJOIN;
                      }
                  }



#endif   


                

              ALE_UINT16 *IllIllIIIII (ALE_UINT16 *AString, ALE_INT32 lIlIIlIIlI
,
                                           ALE_UINT16 *IIlllIlIII, ALE_INT32 
lIIllllIlIl, char *WorkBuf)
               {
                 
#ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                  ALE_PREPARE_WORKBUFFER

                 ALE_UINT16 *p, *lIlIIIIlIl, *lIIlIIIllI, *llIllIlIlI;
                 ALE_UINT16 llllIllIIl;
                 
                 ALE_INT32 llIIlIIIlI, lIIIlllIII;
                 const struct IIIIlIIllI *IlIlIlIIll;
                 ALE_INT32 IIlIlIIllI = 0;
                 ALE_INT32 llllIIIlIl;

                 struct AleCombineMarkInfoType *IIIIlIlIII;
                 ALE_UINT32 IlllIlIIII, lllIIllIll;
                 ALE_INT32 lIllIlIIIl;
                 ALE_UINT16 *llllllllll;
                 ALE_INT32 lIlIlIIlIl;

                 for ( lIIlIIIllI = NULL, p = AString, llIllIlIlI = IIlllIlIII; 
*p;  lIIlIIIllI = p, p = lIlIIIIlIl, llIllIlIlI ++ )
                  {
                    llIIlIIIlI = lllIlIIllI (*p, &IlIlIlIIll);
                    lIlIlIIlIl = 0;

                    
                    for (  lIlIIIIlIl = p + 1, lIIIlllIII = lllIlIIllI (*
lIlIIIIlIl, NULL);
                           *lIlIIIIlIl && lIIIlllIII == llIlIIIlIlI;
                          lIlIIIIlIl ++, lIIIlllIII = lllIlIIllI (*lIlIIIIlIl, 
NULL))
                      ;

                    
                    if ( llIIlIIIlI == llIIlIlIlI )
                     {
                      

                      IIlIlIIllI = 0;  

                     }
                    else if ( llIIlIIIlI == llIlIIIlIlI )
                     {
                       
                       lIlIlIIlIl = 1;
                        
                     }
                    else 
                     {
                       

                       if ( lIIIlllIII == IIIIlIIlllI || lIIIlllIII == 
IIlIIlIlII ||
                            lIIIlllIII == IllllIIlll ||
                             (*llIllIlIlI == 1 && WInfo != NULL &&
                               (WInfo-> BiDiReOrdefFlag & 
ALE_BIDIREORDER_BEGINBORDERJOIN))
                          )
                          llllIIIlIl = 1;
                       else
                          llllIIIlIl = 0;

                       if ( *llIllIlIlI == lIIllllIlIl && WInfo != NULL &&
                             llIIlIIIlI != lIlIllIllI &&
                               (WInfo-> BiDiReOrdefFlag & 
ALE_BIDIREORDER_ENDBORDERJOIN))
                         IIlIlIIllI = 1;

                       
                       llllIllIIl = 0;
                       if ( *p == 0x0644 && lIIlIIIllI != NULL )
                        {
                          switch (*lIIlIIIllI)
                           {
                             
                             case 0xFE81:
                             case 0xFE82:
                             case 0x0622: llllIllIIl = (ALE_UINT16) ((llllIIIlIl
)? 0xFEF6: 0xFEF5);
                                                break;

                             case 0xFE83:
                             case 0xFE84:
                             case 0x0623: llllIllIIl = (ALE_UINT16) ((llllIIIlIl
)? 0xFEF8: 0xFEF7);
                                                break;

                             case 0xFE87:
                             case 0xFE88:
                             case 0x0625: llllIllIIl = (ALE_UINT16) ((llllIIIlIl
)? 0xFEFA: 0xFEF9);
                                                break;

                             case 0xFE8D:
                             case 0xFE8E:
                             case 0x0627: llllIllIIl = (ALE_UINT16) ((llllIIIlIl
)? 0xFEFC: 0xFEFB);
                                                break;
                           }
                        }
                       if ( llllIllIIl  

                            
                            
                          )

                        {
                          
                          *lIIlIIIllI = 0xFFFF;  
                          *p = llllIllIIl;
                        }
                       else  
                        {
                          if ( IlIlIlIIll != NULL )
                           {
                             
                             if ( IIlIlIIllI && llllIIIlIl )
                              {
                                if ( IlIlIlIIll-> IIIlllllIIl )
                                 *p = IlIlIlIIll-> IIIlllllIIl;
                              }
                             else if ( IIlIlIIllI )
                              {
                                if (IlIlIlIIll-> lIIlIlIllII )
                                  *p = IlIlIlIIll-> lIIlIlIllII;
                              }
                             else if ( llllIIIlIl )
                              {
                                if ( IlIlIlIIll-> IlllIIlIllI )
                                 *p = IlIlIlIIll-> IlllIIlIllI;
                              }
                             else
                              {
                                if ( IlIlIlIIll-> lIlIlIIlIIl )
                                  *p = IlIlIlIIll-> lIlIlIIlIIl;
                              }


                             
                                 
                             

                           }
                        }

                       
                       if ( llllIIIlIl )
                        {
                         switch (llIIlIIIlI)
                          {
                            case llIIlIlIlI:
                            case IIIIlIIlllI:
                                 IIlIlIIllI = 0;
                                 break;
                            case IIlIIlIlII:
                            case lIlIllIllI:
                            case IllllIIlll:
                                 IIlIlIIllI = 1;
                                 break;
                          }
                        }
                       else
                        IIlIlIIllI = 0;  

                     } 


                    
                    if ( lIlIIIIlIl >= p  + (3- lIlIlIIlIl) )  
                     {
                        
                        for ( IlllIlIIII = 0, llllllllll = p + (1 - lIlIlIIlIl);
 llllllllll < lIlIIIIlIl; llllllllll ++ )
                          if ( (lllIIllIll = lIlIlllIlll (*llllllllll)) != 0 )
                             IlllIlIIII |= lllIIllIll;

                        
                        if ( IlllIlIIII )
                         {
                           for ( IIIIlIlIII = llllIIllllI; IlllIlIIII && 
IIIIlIlIII-> GlyphIndex; IIIIlIlIII ++ )
                             if ( (IlllIlIIII & (IIIIlIlIII-> Mask))  == 
IIIIlIlIII-> Mask &&
                                   WorkBuf != NULL &&  
                                  (!lIlIIlIIlI ||
                                    PAleGetGlyphIndex (IIIIlIlIII-> GlyphIndex, 
WorkBuf) >= 0) )
                              {
                                 
                                 for ( lIllIlIIIl = 1, llllllllll = lIlIIIIlIl -
 1;
                                       llllllllll >= p + (1 - lIlIlIIlIl); 
llllllllll -- )
                                   if ( (lllIIllIll = lIlIlllIlll (*llllllllll))
 != 0  &&
                                        (lllIIllIll & IIIIlIlIII-> Mask) != 0 )
                                    {
                                      if ( lIllIlIIIl )
                                       {
                                         lIllIlIIIl = 0;
                                         *llllllllll = IIIIlIlIII-> GlyphIndex;
                                       }
                                      else
                                        *llllllllll = 0xFFFF;
                                    }
                                  IlllIlIIII ^= IIIIlIlIII-> Mask;
                              }
                         } 

                     } 

                  } 

                 return AString;
#else
                 return AString;  
#endif   


               }








#ifdef __cplusplus
 };
#endif

