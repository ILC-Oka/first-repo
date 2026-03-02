



#include "aledef.h"


#ifdef __cplusplus
extern "C"
 {
#endif


#ifdef __ARPHIC_LAYOUTENGINE_THAI__


       ALE_UINT16 IlllllllIII (ALE_UINT16 llIIIIIIII, ALE_UINT16 *lIllIlIIII,
                          ALE_UINT16 *AString, AleThaiReplaceInfo *lIIlIlllII,  
char *WorkBuf)
        {


                ALE_UINT16 IIIIIIIIlI;
                ALE_PREPARE_WORKBUFFER

          #ifndef IllIlIIllll
                ALE_UINT16 IIIIlIlllI, IIlllIIlII, llIIlIIIIl, IIIIIIllII, 
IIIIIIIlII, IIlllIIIll;
                ALE_UINT16  IIlIlIIIll, lllllIIIII, lllllllIII, lIllIIllIl;
                ALE_UINT16 *p;
                ALE_UINT16 *IIlIIIIIII;


                IIIIIIIIlI = 0;
                if ( lIIlIlllII-> ReplaceIndex > 0 )
                 {
                   if ( lIIlIlllII-> ReplaceIndex < 
AleThaiReplaceInfo_REPLACEMAX )
                    {
                      IIIIIIIIlI = lIIlIlllII-> ReplaceStr [lIIlIlllII-> 
ReplaceIndex];
                      lIIlIlllII-> ReplaceIndex ++;
                    }

                   if ( IIIIIIIIlI > 0 )
                     return IIIIIIIIlI;
                   else
                     lIIlIlllII-> ReplaceIndex = 0;
                 }

                
                if ( AleIsThaiMark (lIllIlIIII [1]) || lIllIlIIII [1] == 0x0E33 
)
                 {
                      IIlIIIIIII = lIIlIlllII-> ReplaceStr;
                      IIlllIIlII = llIIlIIIIl = IIIIIIllII = IIIIIIIlII = 
IIlllIIIll = 0;
                      lllllllIII =  lIllIIllIl = 0;

                      for ( p = lIllIlIIII, IIIIlIlllI = 0; *p && IIIIlIlllI < 
AleThaiReplaceInfo_REPLACEMAX; IIIIlIlllI ++, p ++ )
                       {
                         IIlIIIIIII [IIIIlIlllI] = *p;
                         if ( *p <= 0x0E2E )
                          {
                             if ( IIIIlIlllI == 0 )
                               IIlllIIlII = (ALE_UINT16) (IIIIlIlllI + 1);
                             else
                               break;
                          }
                         else if ( *p >= 0x0E48 && *p <= 0x0E4C )
                          {
                             if ( !IIIIIIIlII )
                               IIIIIIIlII = (ALE_UINT16) (IIIIlIlllI + 1);
                             else
                               break;
                          }
                         else if ( *p == 0x0E33 || *p == 0x0E4D || *p == 0x0E4E 
)
                          {
                             if ( !IIlllIIIll )
                              {
                                IIlllIIIll = (ALE_UINT16) (IIIIlIlllI + 1);
                                if ( *p == 0x0E33 )
                                 {
                                  IIIIlIlllI ++; 
                                  break;
                                 }
                              }
                             else
                               break;
                          }
                         else if ( AleIsThaiAboveMark (*p))
                          {
                             if ( !llIIlIIIIl )
                                llIIlIIIIl = (ALE_UINT16) (IIIIlIlllI + 1);
                             else
                                break;
                          }
                         else if ( AleIsThaiBelowMark (*p))
                          {
                             if ( !IIIIIIllII )
                                IIIIIIllII = (ALE_UINT16) (IIIIlIlllI + 1);
                             else
                                break;
                          }
                         else
                           break;
                       } 

                     if ( IIIIlIlllI <= 1 ) 
                       return llIIIIIIII;
                     else if ( IIIIlIlllI < AleThaiReplaceInfo_REPLACEMAX  )
                       IIlIIIIIII [IIIIlIlllI] = 0; 

                     
                     if ( IIlllIIlII  )
                      {
                         lllllIIIII = 0;
                         IIlIlIIIll = lIllIlIIII [IIlllIIlII-1];
                         if ( llIIlIIIIl || IIIIIIIlII || IIlllIIIll )
                          {
                            switch (IIlIlIIIll)  
                             {
                                case 0x0E1B: lllllIIIII = 0xE206 + 
__ALE_THAI_ECCB; break;
                                case 0x0E1D: lllllIIIII = 0xE207 + 
__ALE_THAI_ECCB; break;
                                case 0x0E1F: lllllIIIII = 0xE208 + 
__ALE_THAI_ECCB; break;
                                case 0x0E2C: lllllIIIII = 0xE209 + 
__ALE_THAI_ECCB; break;
                             }
                            if ( lllllIIIII > 0 )
                             {
                               if (PAleGetGlyphIndex (lllllIIIII, WorkBuf) >= 0 
)
                                 IIlIIIIIII [IIlllIIlII - 1] = lllllIIIII;
                               lllllllIII = 1;
                             }

                          }  

                         else if ( IIIIIIllII )  
                          {
                            if ( IIlIlIIIll >= 0x0E0D && IIlIlIIIll <= 0x0E10 )
                               lllllIIIII = (ALE_UINT16)((IIlIlIIIll - 0x0E0D) +
 0xE20A + __ALE_THAI_ECCB);
                            else if ( IIlIlIIIll == 0x0E24 )
                               lllllIIIII = 0xE20E + __ALE_THAI_ECCB;
                            else if ( IIlIlIIIll == 0x0E26 )
                               lllllIIIII = 0xE20F + __ALE_THAI_ECCB;

                            if ( lllllIIIII > 0 )
                             {
                                if ( PAleGetGlyphIndex (lllllIIIII, WorkBuf) >= 
0 )
                                  IIlIIIIIII [IIlllIIlII - 1] = lllllIIIII;
                                lIllIIllIl = 1;
                             }
                          } 
                      }

                     
                     if ( IIIIIIllII && lIllIIllIl )
                      {
                        lllllIIIII = (ALE_UINT16) (lIllIlIIII [IIIIIIllII - 1] -
 0x0E38);

                        if (  lllllIIIII <= 2 ) 
                         {
                          lllllIIIII = (ALE_UINT16) ( lllllIIIII  + 0xE218 + 
__ALE_THAI_ECCB);
                          if ( PAleGetGlyphIndex (lllllIIIII, WorkBuf) >= 0 )
                            IIlIIIIIII [IIIIIIllII - 1] = lllllIIIII;
                         }
                      }

                     if ( llIIlIIIIl )
                      {
                            IIlIlIIIll = lIllIlIIII [llIIlIIIIl-1];
                            if ( IIlIlIIIll == 0x0E31 )
                              lllllIIIII = 1;
                            else if ( IIlIlIIIll >= 0x0E34 && IIlIlIIIll <= 
0x0E37 )
                              lllllIIIII = (ALE_UINT16) ((IIlIlIIIll - 0x0E34) +
 2);
                            else if ( IIlIlIIIll == 0x0E47 )
                              lllllIIIII = 6;
                            else
                              lllllIIIII = 0;

                        if ( IIIIIIIlII )
                         {
                            if ( lllllIIIII > 0 && (IIlIlIIIll = lIllIlIIII [
IIIIIIIlII-1]) >= 0x0E48 && IIlIlIIIll <= 0x0E4C )
                             {
                               lllllIIIII = (ALE_UINT16)(  0xE220 + (lllllIIIII-
1) * 5 + (IIlIlIIIll  - 0x0E48) + __ALE_THAI_ECCB);
                               if ( lllllIIIII > 0 && PAleGetGlyphIndex (
lllllIIIII, WorkBuf) >= 0 )
                                {
                                  IIlIIIIIII [llIIlIIIIl - 1] = lllllIIIII;
                                  IIlIIIIIII [IIIIIIIlII - 1] = 0xFFFF;  
                                }
                             }
                         }
                        else if ( lllllllIII )
                         {
                           if ( lllllIIIII > 0 )
                            {
                               lllllIIIII = (ALE_UINT16) (0xE210 + (lllllIIIII -
 1) + __ALE_THAI_ECCB);
                               if ( lllllIIIII > 0 && PAleGetGlyphIndex (
lllllIIIII, WorkBuf) >= 0 )
                                  IIlIIIIIII [llIIlIIIIl - 1] = lllllIIIII;
                            }
                         }
                      }

                     
                     else if ( IIlllIIIll )
                      {
                          if ( IIIIIIIlII )
                           {
                              if ( (lIllIlIIII [IIlllIIIll-1] == 0x0E33 || 
lIllIlIIII [IIlllIIIll-1] == 0x0E4D)
                                   &&
                                   (IIlIlIIIll = lIllIlIIII [IIIIIIIlII-1]) >= 
0x0E48 && IIlIlIIIll <= 0x0E4C )
                               {
                                 lllllIIIII = (ALE_UINT16)(  0xE23E + (
IIlIlIIIll  - 0x0E48) + __ALE_THAI_ECCB);
                                 if ( PAleGetGlyphIndex (lllllIIIII, WorkBuf) >=
 0 )
                                  {
                                    if ( lIllIlIIII [IIlllIIIll-1] == 0x0E33 )
                                     {
                                       IIlIIIIIII [IIlllIIIll - 1] = 0x0E32;
                                       IIlIIIIIII [IIIIIIIlII - 1] = lllllIIIII;
                                     }
                                    else
                                     {
                                       IIlIIIIIII [IIlllIIIll - 1] = lllllIIIII;
                                       IIlIIIIIII [IIIIIIIlII - 1] = 0xFFFF;
                                     }
                                  }
                               }
                           }
                         else if (  lllllllIII )
                           {
                              lllllIIIII = 0;
                              switch ( lIllIlIIII [IIlllIIIll-1] )
                               {
                                  case 0x0E33:
                                     lllllIIIII = 0xE21B + __ALE_THAI_ECCB; 
break;
                                  case 0x0E4D:
                                     lllllIIIII = 0xE21C + __ALE_THAI_ECCB; 
break;
                                  case 0x0E4E:
                                     lllllIIIII = 0xE21D + __ALE_THAI_ECCB; 
break;
                               }

                              if ( lllllIIIII > 0 && PAleGetGlyphIndex (
lllllIIIII, WorkBuf) >= 0 )
                                IIlIIIIIII [IIlllIIIll - 1] = lllllIIIII;
                           }
                      }

                     
                     else if ( IIIIIIIlII && !lllllllIII )
                      {
                            
                            lllllIIIII =  (ALE_UINT16) (lIllIlIIII [IIIIIIIlII -
 1] - 0x0E48 + 0xE201 + __ALE_THAI_ECCB);

                            if ( PAleGetGlyphIndex (lllllIIIII, WorkBuf) >= 0 )
                              IIlIIIIIII [IIIIIIIlII - 1] = lllllIIIII;
                      }


                      lIIlIlllII-> ReplaceIndex = 1;
                      return IIlIIIIIII [0];

                 } 
                else if ( llIIIIIIII >= 0x0E48 && llIIIIIIII <= 0x0E4C )
                 {
                   

                       IIIIIIIIlI = (ALE_UINT16) (llIIIIIIII - 0x0E48 + 0xE201 +
 __ALE_THAI_ECCB);
                                          

                       if ( PAleGetGlyphIndex (IIIIIIIIlI, WorkBuf) >= 0 )
                         return IIIIIIIIlI;
                       else
                         return llIIIIIIII;
                 }
                else
                  return llIIIIIIII;





          #else   

                
                if ( llIIIIIIII >= 0x0E48 && llIIIIIIII <= 0x0E4C )
                 {
                   if ( ! (lIllIlIIII > AString && AleIsThaiAboveMark (
lIllIlIIII [-1])) &&
                        ! AleIsThaiAboveMark (lIllIlIIII [1])
                        && lIllIlIIII [1] != 0x0E33 )   
                    {
                       
                       IIIIIIIIlI = (ALE_UINT16) (llIIIIIIII - 0x0E48 + 0xE201 +
 __ALE_THAI_ECCB);
                                          

                       if ( PAleGetGlyphIndex (IIIIIIIIlI, WorkBuf) >= 0 )
                         return IIIIIIIIlI;
                    }
                 }

                else if ( llIIIIIIII == 0x0E0D )
                 {
                   

                    if ( lIllIlIIII [1] == 0x0E39 ||
                         (lIllIlIIII [1] >= 0x0E48 && lIllIlIIII [1] <= 0x0E4C 
&& lIllIlIIII [2] == 0x0E39) )
                     {
                       IIIIIIIIlI = 0xE20A + __ALE_THAI_ECCB;

                       if ( PAleGetGlyphIndex (IIIIIIIIlI, WorkBuf) >= 0 )
                         return IIIIIIIIlI;
                     }
                 }

                return llIIIIIIII;

          #endif  
        }






                         #define llIIIIlIIl  1
                         #define lllllllIll  2
                         #define lIlIIlllll 3

                       static const ALE_CHAR llIlllIIIII [] =
                          {
                              0,             lllllllIll,  lIlIIlllll, lIlIIlllll
,
                                        llIIIIlIIl,  llIIIIlIIl,  llIIIIlIIl,  
llIIIIlIIl,
                                        lllllllIll,  lIlIIlllll, llIIIIlIIl,  
llIIIIlIIl,
                                        llIIIIlIIl,  llIIIIlIIl,  lllllllIll,  
lllllllIll,
                              lIlIIlllll, llIIIIlIIl,  llIIIIlIIl,  llIIIIlIIl,
                                        lllllllIll,  lllllllIll,  lIlIIlllll, 
llIIIIlIIl,
                                        llIIIIlIIl,  llIIIIlIIl,  lllllllIll,  
lllllllIll,
                                        lIlIIlllll, lIlIIlllll, llIIIIlIIl,  
llIIIIlIIl,
                              llIIIIlIIl,  llIIIIlIIl,  llIIIIlIIl,  llIIIIlIIl,
                                        0,             llIIIIlIIl,  0,
             llIIIIlIIl,
                                        lIlIIlllll, lIlIIlllll, lIlIIlllll, 
lIlIIlllll,
                                        llIIIIlIIl,  lllllllIll,  llIIIIlIIl,  0
                          };


                        static ALE_UINT16 *llIlIIllII (ALE_UINT16 *start)
                          {
                            while ( *start >= 0x0E48 && *start <= 0x0E4B )
                              start ++;
                            return start;
                          }
                        static ALE_UINT16 *IlIlIlIllll (ALE_UINT16 *start)
                          {
                            while ( (*start >= 0x0E47 && *start <= 0x0E4E ) ||
                                    (*start >= 0x0E30 && *start <= 0x0E3A ) )
                              start ++;
                            return start;
                          }

                        static ALE_INT32 IlIlIIIIIII (ALE_UINT16 c)
                          {
                            
                            if ( c >= 0x0E30 && c <= 0x0E3A )
                              return 1;
                            else if ( c >= 0x0E47 && c <= 0x0E4E )
                              return 1;
                            else
                              return 0;
                          }

                        static ALE_UINT16 *llIIIIIlIlI (ALE_UINT16 *start, 
ALE_UINT16 IIlIlllIII)
                          {
                            ALE_CHAR llIlIIIlll;
                            ALE_UINT16 c, IlIllIlllI;
                            ALE_UINT16 *p;

                            c = *start;

                            if ( c <= 0x0E00 || c >= 0x0E2F )
                              return NULL;  

                            llIlIIIlll = llIlllIIIII [c - 0x0E00];
                            if ( llIlIIIlll > 0 )  
                             {
                               
                               p = start + 1;   
                               IlIllIlllI = *p;
                               if ( IlIllIlllI <= 0x0E00 || IlIllIlllI >= 0x0E2F
 )
                                 return llIlIIllII (p);  

                               if ( (llIlIIIlll == lIlIIlllll || llIlIIIlll == 
lllllllIll) )
                                {
                                  if ( llIlllIIIII [IlIllIlllI - 0x0E00] == 
llIIIIlIIl )
                                   {
                                     if ( IlIllIlllI == 0x0E22 &&
                                         (IIlIlllIII == 0x0E44 || IIlIlllIII == 
0x0E40) )
                                        return p;  

                                     else if ( IlIllIlllI == 0x0E27 &&
                                         (IIlIlllIII == 0x0E40 || IIlIlllIII == 
0x0E41) )
                                        return p;  

                                           
                                     return llIlIIllII (p + 1);
                                   }
                                  else
                                    return p; 
                                }
                               else
                                {
                                  if ( (c == 0x0E04 &&  (IlIllIlllI == 0x0E23 ||
 IlIllIlllI == 0x0E25 ||
                                                          (IlIllIlllI == 0x0E27 
&&
                                                            IIlIlllIII != 0x0E40
 && IIlIlllIII != 0x0E41)
                                                         ) )
                                        ||
                                       (c == 0x0E1E &&  (IlIllIlllI == 0x0E23 ||
 IlIllIlllI == 0x0E25) )  )
                                    return llIlIIllII (p + 1);  
                                  else
                                    return llIlIIllII (p); 
                                }
                             }
                            else
                              return NULL;  
                          }


                                   #define IIIIlIIIll 3
                                   typedef struct  lIIlIlIIIll
                                     {
                                       ALE_UINT16 IIIIIIlIIII [IIIIlIIIll];
                                     } IlllllIlll;

                                   static const IlllllIlll lIlIIlIlllI [] =
                                          {
                                            
                                            {{0x0E31, 0x0E27, 0x0E30}},
                                            {{0x0E31, 0x0E27, 0}},
                                            {{0x0E31, 0x0E22, 0}},
                                            {{0x0E32, 0x0E22, 0}},
                                            {{0x0E32, 0x0E27, 0}},
                                            {{0x0E34, 0x0E27, 0}},
                                            {{0x0E38, 0x0E22, 0}},
                                            {{0x0E2D, 0x0E22, 0}},
                                            {{0, 0, 0}}  
                                          };

                                   static const IlllllIlll IlIlIIIIIll [] =
                                          {
                                            
                                            {{0x0E35, 0x0E22, 0x0E27}},
                                            {{0x0E35, 0x0E22, 0x0E30}},
                                            {{0x0E35, 0x0E2D, 0x0E22}},
                                            {{0x0E37, 0x0E2D, 0x0E30}},
                                            {{0x0E2D, 0x0E30, 0}},
                                            {{0x0E32, 0x0E30, 0}},
                                            {{0x0E35, 0x0E22, 0}},
                                            {{0x0E35, 0x0E2D, 0}},
                                            {{0x0E37, 0x0E2D, 0}},
                                            {{0x0E22, 0, 0}},
                                            {{0x0E2D, 0, 0}},
                                            {{0x0E27, 0, 0}},
                                            {{0x0E30, 0, 0}},
                                            {{0x0E32, 0, 0}},
                                            {{0, 0, 0}}  
                                          };


                                               
                                   static ALE_INT32 lllllllIlll
                                           (ALE_UINT16 *IIlIIIIlII, const 
IlllllIlll *table)
                                        {
                                            const IlllllIlll *IlIIIlIIII;
                                            const ALE_UINT16 *p, *llllIIlllI;
                                            ALE_INT32 IIIIlIlllI;
                                            ALE_INT32 IIIllllIlI;

                                            if ( *IIlIIIIlII == 0 )
                                              return 0;

                                            for ( IlIIIlIIII = table; IlIIIlIIII
-> IIIIIIlIIII [0]; IlIIIlIIII ++ )
                                             {
                                               for ( p = IIlIIIIlII, llllIIlllI 
= IlIIIlIIII-> IIIIIIlIIII, IIIIlIlllI = 0, IIIllllIlI = 0;
                                                      IIIIlIlllI < IIIIlIIIll &&
 *llllIIlllI;
                                                      p ++, llllIIlllI ++, 
IIIIlIlllI ++ )
                                                  if ( *p == 0 || *p != *
llllIIlllI )
                                                   {
                                                     IIIllllIlI = 1;
                                                     break;  
                                                   }

                                                if ( IIIllllIlI == 0 ) 
                                                  return IIIIlIlllI;
                                             }
                                             return 0; 
                                        }

                        static ALE_UINT16 *llIllllIlII (ALE_UINT16 *start, 
ALE_UINT16 IIlIlllIII)
                         {
                            ALE_UINT16 IIlIIIIlII [IIIIlIIIll];
                            ALE_UINT16 *llIIIIllII [IIIIlIIIll];
                            ALE_INT32 IIIIlIlllI, lllIlllIlI;
                            ALE_UINT16 *p;
                            ALE_INT32 IIlIIIlIlI;
                            ALE_UINT16 c;

                            if ( *start < 0x0E00 || *start > 0x0E7F )
                              return NULL; 

                            
                            p = llIlIIllII (start);

                            if ( IIlIlllIII == 0 || IIlIlllIII == 0x0E40 )
                              lllIlllIlI = IIIIlIIIll;
                            else
                              lllIlllIlI = 1;

                            for ( IIIIlIlllI = 0; IIIIlIlllI < lllIlllIlI; 
IIIIlIlllI ++ )
                             {
                                if ( *p )
                                 {

                                   
                                   if ( *p >= 0x0E01 && *p <= 0x0E2E &&
                                        IlIlIIIIIII (p[1]) )
                                    {
                                      
                                      IIlIIIIlII [IIIIlIlllI] = 0;
                                      llIIIIllII [IIIIlIlllI] = p;
                                      break;
                                    }
                                   else
                                    {
                                     IIlIIIIlII [IIIIlIlllI] = *p;
                                     p = llIlIIllII (p + 1);
                                     llIIIIllII [IIIIlIlllI] = p;
                                    }
                                 }
                                else
                                 {
                                   IIlIIIIlII [IIIIlIlllI] = 0;
                                   llIIIIllII [IIIIlIlllI] = p;
                                 }
                             }

                             c = IIlIIIIlII [0];

                            if ( IIlIlllIII == 0 )
                             {
                                if ( (IIlIIIlIlI = lllllllIlll (IIlIIIIlII, 
lIlIIlIlllI)) > 0 )
                                 {
                                    
                                    return llIIIIllII [IIlIIIlIlI-1];
                                 }
                                else if ( (c >= 0x0E30 && c <= 0x0E3A) ||
                                         (c == 0x0E24 || c == 0x0E26 || c == 
0x0E2D) ||
                                         (c == 0x0E47) ||
                                         (c >= 0x0E4C && c <= 0x0E4E) )
                                       return llIIIIllII [0];  
                                else
                                       return NULL;
                             }

                            else if ( IIlIlllIII == 0x0E40 )
                             {
                                if ( (IIlIIIlIlI = lllllllIlll (IIlIIIIlII, 
IlIlIIIIIll)) > 0 )
                                 {
                                    
                                    return llIIIIllII [IIlIIIlIlI-1];
                                 }
                                else  
                                  return NULL;  
                             }

                            else if ( IIlIlllIII == 0x0E41 )
                             {
                               
                               if ( c == 0x0E30 || c == 0x0E27 )
                                  return llIIIIllII [0];
                               else
                                  return NULL;  
                             }

                            else if ( IIlIlllIII == 0x0E42 )
                             {
                               
                               if ( c == 0x0E30 )
                                  return llIIIIllII [0];
                               else
                                  return NULL;   

                             }

                            else if ( IIlIlllIII == 0x0E44 )
                             {
                               
                               if ( c == 0x0E22 )
                                  return llIIIIllII [0];
                               else
                                  return NULL;   
                             }

                            else 
                              return NULL;

                         }


                      
       ALE_UINT16 *IllIIlIIIl (ALE_UINT16 *start)
        {
           ALE_UINT16 c, lllIIIlIII;
           ALE_UINT16 *p, *llllIlIlII, *IIlIlIIIIl;

           c = *start;
           if ( c < 0x0E00 || c > 0x0E7F )
             return NULL; 

           
           if ( c >= 0x0E40 && c <= 0x0E44 )
             lllIIIlIII = c, p = start + 1;
           else
             lllIIIlIII = 0, p = start;

           
           if ((llllIlIlII = llIIIIIlIlI (p, lllIIIlIII)) == NULL )
             return start + 1;  

           
           IIlIlIIIIl = llIllllIlII (llllIlIlII, lllIIIlIII);

           if ( IIlIlIIIIl != NULL )  
             return IIlIlIIIIl;    
           else
             return IlIlIlIllll (llllIlIlII);
             


        }


                       
       void IlIllIllllI (ALE_UINT16 *IlllllIIll, ALE_UINT16 *ACharPosition,
                                    ALE_UINT16 *lllIIllIIl)
        {
          ALE_UINT16 *p, *llIlIIIlIl, *lIlIIIIlIl;

          
          

          if ( ACharPosition == NULL )
            return;

          for ( p = IlllllIIll, llIlIIIlIl = ACharPosition;
                 *p && (lllIIllIIl == NULL || p <= lllIIllIIl); )
           {
             
             while ( *p != 0 && *llIlIIIlIl == 0xFFFF )
               llIlIIIlIl ++, p ++;

             if ( *p == 0 )
               break;

             
             if (  *p >= 0x0E00 && *p <= 0x0E7F &&
                   (lIlIIIIlIl = IllIIlIIIl (p)) != NULL &&
                   lIlIIIIlIl > p + 1 )  
              {
                for ( p ++, llIlIIIlIl ++; p < lIlIIIIlIl; p ++, llIlIIIlIl ++ )
                  if ( *llIlIIIlIl != 0xFFFF )
                   *llIlIIIlIl = 0xFFFF;
              }
             else  
               p ++, llIlIIIlIl ++;
           }
        }
                  #define IllIIIIIlI  1
                  #define IIlllIIllI  2
                  #define lllIllIIIl 4
                  #define lIllIlllIII 8

                 static const ALE_CHAR IIlIIlIIIlI [] =
                  {
                    
                     lllIllIIIl, IIlllIIllI, lllIllIIIl, lllIllIIIl,
                     IIlllIIllI, IIlllIIllI, IIlllIIllI, IIlllIIllI,
                     lIllIlllIII, lIllIlllIII, lIllIlllIII, lllIllIIIl,
                     lllIllIIIl, lllIllIIIl, lllIllIIIl, lllIllIIIl,

                    
                     lllIllIIIl, lllIllIIIl, lllIllIIIl, lllIllIIIl,
                     lllIllIIIl, lllIllIIIl, lllIllIIIl, IIlllIIllI,
                     IllIIIIIlI, IllIIIIIlI, IllIIIIIlI, IllIIIIIlI,
                     IllIIIIIlI,  IIlllIIllI, IIlllIIllI, lllIllIIIl
                  };


       ALE_INT32 lIlIlllIIIl (ALE_UINT16 *IlIlIllIlIl, ALE_UINT16 *lIllIlIIII)
        {
           

           ALE_UINT16 *p;
           ALE_CHAR llllIIIllI, llIlIIIlIl;

           p = lIllIlIIII;
           if ( *p < 0x0E30 || *p > 0x0E4F )
              return 0;
           llllIIIllI = IIlIIlIIIlI [*p - 0x0E30];
           if ( llllIIIllI == lllIllIIIl )
              return 0;

           for ( p --; p >= IlIlIllIlIl; p -- )
            {
               if ( (*p & 0xFF80) != 0x0E00 )  
                 return 1;
               else if (  *p < 0x0E30 )   
                 return 0;
               else if ( *p > 0x0E4F )  
                 return 1;
               else
                {
                   llIlIIIlIl = IIlIIlIIIlI [*p - 0x0E30];
                   if ( llllIIIllI & llIlIIIlIl )  
                     return 1;
                   else if ( llIlIIIlIl == lllIllIIIl )  
                     return 1;
                   else
                     llllIIIllI |=  llIlIIIlIl;  
                }
            }

           return 1;
        }




#endif  


#ifdef __cplusplus
 };
#endif



