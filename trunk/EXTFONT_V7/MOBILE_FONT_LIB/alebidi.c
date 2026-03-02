



#include "aledef.h"




  
     
    

   #if ( defined (lIllIllIIlI) || defined (lIIllIlIlIl))
      #define IlIIllIlII
   #endif




#ifdef __cplusplus
extern "C"
 {
#endif





#ifdef  __ARPHIC_BIDI_SUPPORT__



                  #ifndef  ZWNJ
                  #define  ZWNJ  0x200C
                  #endif
                  #ifndef  ZWJ
                  #define  ZWJ   0x200D
                  #endif
                  #ifndef IllIIIIllIl
                  #define IllIIIIllIl  0x202A
                  #endif
                  #ifndef IIlIIlllIl
                  #define IIlIIlllIl  0x202B
                  #endif
                  #ifndef lIlIlIIlllI
                  #define lIlIlIIlllI  0x202C
                  #endif
                  #ifndef IIIIIllIIIl
                  #define IIIIIllIIIl  0x202D
                  #endif
                  #ifndef IIlllIlllI
                  #define IIlllIlllI  0x202E
                  #endif
                  #ifndef IlIllIIlIII
                  #define IlIllIIlIII  0x200E
                  #endif
                  #ifndef IIIIIlIIllI
                  #define IIIIIlIIllI  0x200F
                  #endif

                              
                  #define IIIlIlIllI 16

                  enum lIlIlIIIIII
                   {
                      
                                           
                      IIIIIllIlI = 0,  
                      lIIlIllllI,       
                      llIlIIlIlI,       
                      IIllIIlllI,      
                      lIIIlIIIlI,      
                      lIlIIlIlII,      
                      IIIlIlIlIII,     
                      IlllIllIlII,      
                      IllllIIIIII,      
                      IIlIlllIlII,      

                          
                      IlIlIIIIII,      

                          
                      llIlIlIIlIl,       
                      IlIIIIIlIll,      
                      lIlIllIIlll,       

                          
                      IlIlIlIllI,     
                      lIIIIllIlI,
                      lIIIlllIlI,
                      lllIIIlIlI,
                      IllIllIIIlI,

                          
                      IllIIllIII = IIIIIllIlI   
                   };

                    
                  static void IlIlIIlIlI(ALE_UINT16  *IIIlIllIlII, ALE_INT32 
count, ALE_INT32 lIlIIIIIllI, ALE_UINT16 llIIIIlllII)
                  {
                     ALE_INT32 IIIIlIlllI, llIIIlllIIl;
                     ALE_UINT16 *p;
                     llIIIlllIIl= lIlIIIIIllI - count;
                     for (IIIIlIlllI = lIlIIIIIllI - 1, p = IIIlIllIlII + 
IIIIlIlllI; IIIIlIlllI >= llIIIlllIIl; IIIIlIlllI--, p --)
                         *p = llIIIIlllII;
                  }

               

               

               

       #ifndef lIllIllIIlI

               
               enum llIIIllIlll 
                {
                     IlIlllIllI,             
                     llllIllIll,             
                     lllIlllIll,             

                     IllIllIlIl,             
                     lIIIlIlllI,             
                     llIIllllll,             

                     IIlIlIlllI,             
                     IlllIlllIl,             

                     IIllllllIl,             
                     lIIIllllII,             
                     lIlIIlIlll,             
                     llIIllIlIl,             
                     IllIlIlIII,             

                     IIlIllIIIlI,             
                     IIlIIllllIl,             
                     IlllllIlllI,             
                     IllIIIIIIll,             
                     lIIlIlIIllI,             

                     lllllllllIl,    
                     lIlllIIIIl     
                } ;

                 
               static const ALE_UBYTE IlIIllllIll[][10] =
                {
                    
            { IllIllIlIl, lllIlllIll, llllIllIll, IIllllllIl, IIllllllIl, 
IlIlllIllI, IlIlllIllI, IllIllIlIl, IllIllIlIl, IllIllIlIl }, 
            { lIIIlIlllI, lllIlllIll, llllIllIll, lIIIllllII, lIlIIlIlll, 
IlIlllIllI, llllIllIll, lIIIlIlllI, lIIIlIlllI, IIlIlIlllI }, 
            { llIIllllll, lllIlllIll, llllIllIll, llIIllIlIl, IllIlIlIII, 
IlIlllIllI, lllIlllIll, llIIllllll, llIIllllll, IlllIlllIl }, 

            { IllIllIlIl, lllIlllIll, llllIllIll, IIllllllIl, IIllllllIl, 
IlIlllIllI, IllIllIlIl, IllIllIlIl, IllIllIlIl, IllIllIlIl }, 
            { lIIIlIlllI, lllIlllIll, llllIllIll, lIIIllllII, lIlIIlIlll, 
IlIlllIllI, lIIIlIlllI, lIIIlIlllI, lIIIlIlllI, IIlIlIlllI }, 
            { llIIllllll, lllIlllIll, llllIllIll, llIIllIlIl, IllIlIlIII, 
IlIlllIllI, llIIllllll, llIIllllll, llIIllllll, IlllIlllIl }, 

            { lIIIlIlllI, lllIlllIll, llllIllIll, lIIIllllII, lIlIIlIlll, 
IlIlllIllI, IIlIlIlllI, lIIIlIlllI, lIIIlIlllI, IIlIlIlllI }, 
            { llIIllllll, lllIlllIll, llllIllIll, llIIllIlIl, IllIlIlIII, 
IlIlllIllI, IlllIlllIl, llIIllllll, llIIllllll, IlllIlllIl }, 

            { IllIllIlIl, lllIlllIll, llllIllIll, IIllllllIl, IIllllllIl, 
IlIlllIllI, IIllllllIl, IIlIllIIIlI, IllIllIlIl, IllIllIlIl }, 
            { lIIIlIlllI, lllIlllIll, llllIllIll, lIIIllllII, lIlIIlIlll, 
IlIlllIllI, lIIIllllII, IIlIIllllIl, lIIIlIlllI, IIlIlIlllI }, 
            { lIIIlIlllI, lllIlllIll, llllIllIll, lIIIllllII, lIlIIlIlll, 
IlIlllIllI, lIlIIlIlll, IlllllIlllI, IlllllIlllI, lllllllllIl }, 
            { llIIllllll, lllIlllIll, llllIllIll, llIIllIlIl, IllIlIlIII, 
IlIlllIllI, llIIllIlIl, IllIIIIIIll, llIIllllll, IlllIlllIl }, 
            { llIIllllll, lllIlllIll, llllIllIll, llIIllIlIl, IllIlIlIII, 
IlIlllIllI, IllIlIlIII, lIIlIlIIllI, lIIlIlIIllI, lIlllIIIIl }, 

            { IllIllIlIl, lllIlllIll, llllIllIll, IIllllllIl, IIllllllIl, 
IlIlllIllI, IllIllIlIl, IllIllIlIl, IllIllIlIl, IllIllIlIl }, 
            { lIIIlIlllI, lllIlllIll, llllIllIll, lIIIllllII, lIlIIlIlll, 
IlIlllIllI, lIIIlIlllI, lIIIlIlllI, lIIIlIlllI, IIlIlIlllI }, 
            { lIIIlIlllI, lllIlllIll, llllIllIll, lIIIllllII, lIlIIlIlll, 
IlIlllIllI, lIIIlIlllI, lIIIlIlllI, lIIIlIlllI, IIlIlIlllI }, 
            { llIIllllll, lllIlllIll, llllIllIll, llIIllIlIl, IllIlIlIII, 
IlIlllIllI, llIIllllll, llIIllllll, llIIllllll, IlllIlllIl }, 
            { llIIllllll, lllIlllIll, llllIllIll, llIIllIlIl, IllIlIlIII, 
IlIlllIllI, llIIllllll, llIIllllll, llIIllllll, IlllIlllIl }, 

           { lIIIlIlllI, lllIlllIll, llllIllIll, lIIIllllII, lIlIIlIlll, 
IlIlllIllI, lllllllllIl, lIIIlIlllI, lIIIlIlllI, lllllllllIl }, 
           { llIIllllll, lllIlllIll, llllIllIll, llIIllIlIl, IllIlIlIII, 
IlIlllIllI, lIlllIIIIl, llIIllllll, llIIllllll, lIlllIIIIl }  
                };

               enum llllIlIIlII 
                {
                      
                 lIlIlIllIlI = 0x100,                                 
                 IIIIlIlIlI = 0xF,                                   

                      
                 IllllllIll = (IIIIlIlIlI << 4) + IIIIlIlIlI,               
                 IIIlIlllII =  lIlIlIllIlI + IllllllIll,                     
                 lIIlIIlIIl = (IIIIlIlIlI << 4) + IIIIIllIlI,               
                 IIlIIlIllI = (IIIIlIlIlI << 4) + lIIIlIIIlI,               
                 IllIlIllll = (IIIIlIlIlI << 4) + IIllIIlllI,               
                 IlIlllIIll = (IIIIlIlIlI << 4) + llIlIIlIlI,                
                 IlIIllIllI = (IIIIlIlIlI << 4) + lIIlIllllI,                
                 IlIIIllllI = (IIIIIllIlI << 4) + 0xF,                  
                 lllIllIllII = (IIllIIlllI << 4) + 0xF,                  
                 lIllIIlIIIl = (lIIIlIIIlI << 4) + lIIIlIIIlI,           
                 IlllllIlIl = (IIIIIllIlI << 4) + 0xF + lIlIlIllIlI,         
                 IlIlllllII = (IIIIIllIlI << 4) + IIIIIllIlI,           
                 lIlIIIlIII = (IIIIIllIlI << 4) + llIlIIlIlI,            
                 lIIIlIlllll = (IIIIIllIlI << 4) + lIIIlIIIlI,           

                 llIIIlllIll = (IIllIIlllI << 4) + IIllIIlllI,           
                 llIIlIIIlIl = (IIIIIllIlI << 4) + lIIlIllllI,            
                 llIlIllIlII = (lIIlIllllI << 4) + lIIlIllllI              
                }  ;


               
               static const ALE_INT16 lIIlIlIlIIl[][10] =
                {
                    
            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IllIlIllll, 
IlIlllIIll, IlIlllIIll, lIIlIIlIIl, lIIlIIlIIl, lIIlIIlIIl }, 
            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IIlIIlIllI, 
IlIlllIIll, IlIlllIIll, lIIlIIlIIl, lIIlIIlIIl, IIIlIlllII }, 
            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IlIIllIllI, 
IlIlllIIll, IlIIllIllI, lIIlIIlIIl, lIIlIIlIIl, IIIlIlllII }, 

            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IllIlIllll, 
IlIlllIIll, lIIlIIlIIl, lIIlIIlIIl, lIIlIIlIIl, lIIlIIlIIl }, 
            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IIlIIlIllI, 
IlIlllIIll, lIIlIIlIIl, lIIlIIlIIl, lIIlIIlIIl, IIIlIlllII }, 
            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IlIIllIllI, 
IlIlllIIll, lIIlIIlIIl, lIIlIIlIIl, lIIlIIlIIl, IIIlIlllII }, 

            { IlIIIllllI, IlIIIllllI, IlIIIllllI, IlIIIllllI, lIllIIlIIIl, 
lIlIIIlIII, IIIlIlllII, IlIlllllII, IlIlllllII, IIIlIlllII }, 
            { IlIIIllllI, IlIIIllllI, IlIIIllllI, IlIIIllllI, llIlIllIlII, 
lIlIIIlIII, IIIlIlllII, IlIlllllII, IlIlllllII, IIIlIlllII }, 

            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IllIlIllll, 
IlIlllIIll, IllIlIllll, IIIlIlllII, lIIlIIlIIl, lIIlIIlIIl }, 
            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IIlIIlIllI, 
IlIlllIIll, IllIlIllll, IIIlIlllII, lIIlIIlIIl, IIIlIlllII }, 
            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IIlIIlIllI, 
IlIlllIIll, IIlIIlIllI, IIIlIlllII, IIIlIlllII, IIlIIlIllI }, 
            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IlIIllIllI, 
IlIlllIIll, IllIlIllll, IIIlIlllII, lIIlIIlIIl, IIIlIlllII }, 
            { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IlIIllIllI, 
IlIlllIIll, IlIIllIllI, IIIlIlllII, IIIlIlllII, IlIIllIllI }, 

            { IlIIIllllI, IlIIIllllI, IlIIIllllI, lllIllIllII, llIIIlllIll, 
lIlIIIlIII, IlIlllllII, IlIlllllII, IlIlllllII, IlIlllllII }, 
            { IlIIIllllI, IlIIIllllI, IlIIIllllI, lllIllIllII, lIIIlIlllll, 
lIlIIIlIII, IlIlllllII, IlIlllllII, IlIlllllII, IlllllIlIl }, 
            { IlIIIllllI, IlIIIllllI, IlIIIllllI, IlIIIllllI, lIllIIlIIIl, 
lIlIIIlIII, IlIlllllII, IlIlllllII, IlIlllllII, IlllllIlIl }, 
            { IlIIIllllI, IlIIIllllI, IlIIIllllI, lllIllIllII, llIIlIIIlIl, 
lIlIIIlIII, IlIlllllII, IlIlllllII, IlIlllllII, IlllllIlIl }, 
            { IlIIIllllI, IlIIIllllI, IlIIIllllI, IlIIIllllI, llIlIllIlII, 
lIlIIIlIII, IlIlllllII, IlIlllllII, IlIlllllII, IlllllIlIl }, 

           { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IIlIIlIllI, 
IlIlllIIll, IIlIIlIllI, lIIlIIlIIl, lIIlIIlIIl, IIlIIlIllI }, 
           { IllllllIll, IllllllIll, IllllllIll, IllllllIll, IlIIllIllI, 
IlIlllIIll, IlIIllIllI, lIIlIIlIIl, lIIlIIlIIl, IlIIllIllI }  
                };

               static ALE_INT32 IlIlIIIlllI(ALE_INT32 IlIlIllIIl)
                {
                  return (IlIlIllIIl >> 4) & 0xF;
                }

               static ALE_INT32 llIllIIllII(ALE_INT32 IlIlIllIIl)
                {
                  return IlIlIllIIl & 0xF;
                }
               static ALE_INT32 IlIllIIIII (ALE_INT32 IIIllllIll)
                {
                  return IIIllllIll & 1;
                }
               static ALE_INT32 lIIllIIIII(ALE_INT32 IIlIlIlIll)
                {
                  return IlIllIIIII(IIlIlIlIll) ? llIlIIlIlI : lIIlIllllI;
                }

               

               
               static void lllIlllllIl(ALE_INT32 lIlIIlIllI, ALE_UINT16 *
llIllIIlII, ALE_UINT16 *IllIIIIIII, ALE_INT32 IlIllIIIlI)
                {
                  ALE_INT32 state = IlIllIIIII(lIlIIlIllI) ? llllIllIll : 
lllIlllIll;
                  ALE_INT32 IlIIIlIIIl;
                  ALE_INT32 llIlllIlIl;
                  ALE_INT32 IIlIlIlIll = lIlIIlIllI;
                  ALE_INT32 lIIlllllIl = 0;
                  ALE_INT32 IlIlIllIIl, lIIIIIIlII, llIlIIIIlI;


                  for (llIlllIlIl = 0; llIlllIlIl < IlIllIIIlI; llIlllIlIl++)
                  {
                      if (llIllIIlII[llIlllIlIl] > IlIlIIIIII )
                       {
                         
                         continue;
                       }

                              
                              if (llIllIIlII[llIlllIlIl] == IlIlIIIIII)
                              {
                                      
                                  IllIIIIIII[llIlllIlIl] = (ALE_UINT16) 
IIlIlIlIll;

                                      
                                      if (llIlllIlIl + 1 == IlIllIIIlI && 
IIlIlIlIll != lIlIIlIllI)
                                      {
                                              
                                              llIllIIlII[llIlllIlIl] = (
ALE_UINT16) lIIllIIIII(IIlIlIlIll);
                                      }
                                      else if (llIlllIlIl + 1 < IlIllIIIlI && 
IIlIlIlIll != IllIIIIIII[llIlllIlIl+1] && llIllIIlII[llIlllIlIl+1] != IlIlIIIIII
)
                                      {
                                              
                                              ALE_INT32 lllIIIIIlI = IllIIIIIII[
llIlllIlIl+1];
                                              if (IIlIlIlIll > lllIIIIIlI) {
                                                      lllIIIIIlI = IIlIlIlIll;
                                              }
                                              IllIIIIIII[llIlllIlIl] = (
ALE_UINT16) lllIIIIIlI;

                                              
                                              llIllIIlII[llIlllIlIl] = (
ALE_UINT16) lIIllIIIII(lllIIIIIlI);
                                              IIlIlIlIll = IllIIIIIII[llIlllIlIl
+1];
                                      }
                                      else
                                      {
                                              
                                              if (lIIlllllIl)
                                              {
                                                      lIIlllllIl++;
                                              }
                                              continue;
                                      }
                              }


                      IlIIIlIIIl = llIllIIlII[llIlllIlIl];

                      IlIlIllIIl = (ALE_INT32) lIIlIlIlIIl[state][IlIIIlIIIl];

                      
                      llIlIIIIlI = IlIlIIIlllI(IlIlIllIIl);
                      if (llIlIIIIlI != IIIIlIlIlI)
                      {
                          IlIlIIlIlI(llIllIIlII, lIIlllllIl, llIlllIlIl, (
ALE_UINT16) llIlIIIIlI);
                          lIIlllllIl = 0;
                      }

                      
                      lIIIIIIlII = llIllIIllII(IlIlIllIIl);
                      if (lIIIIIIlII != IIIIlIlIlI)
                          llIllIIlII[llIlllIlIl] = (ALE_UINT16) lIIIIIIlII;

                              
                      if (lIlIlIllIlI & IlIlIllIIl)
                          lIIlllllIl++;

                      state = (ALE_INT32) IlIIllllIll[state][IlIIIlIIIl];
                  }

                  
                      IlIIIlIIIl = lIIllIIIII(IIlIlIlIll);

                  
                  llIlIIIIlI = IlIlIIIlllI( (ALE_INT32) (lIIlIlIlIIl[state][
IlIIIlIIIl]));
                  if (llIlIIIIlI != IIIIlIlIlI)
                      IlIlIIlIlI(llIllIIlII, lIIlllllIl, llIlllIlIl, (ALE_UINT16
) llIlIIIIlI);
                }

               

               
               enum IIIIIIlIIIl
                {
                  
                 IIIllIIlIII = lIIlIllllI,         
                 lIIlllllII = 3 << 4,            
                 lIllllllII = llIlIIlIlI << 4,    
                 IIIlIIllIIl = lIIlIllllI << 4,    
                 lIIlIIIlII = (1<<8),            
                 lIIlIlIllIl = (1<<4)+lIIlIllllI, 
                };

               static ALE_INT32 llIIllllIlI(ALE_INT32 IlIlIllIIl, ALE_INT32 
IIlIlIlIll)
                {
                  IlIlIllIIl = (IlIlIllIIl >> 4) & 0xF;
                  if (IlIlIllIIl == (lIIlllllII >> 4))
                      return lIIllIIIII(IIlIlIlIll);
                  else
                      return IlIlIllIIl;
                }

               static ALE_INT32 llIIIllIIll(ALE_INT32 IlIlIllIIl)
                {
                  IlIlIllIIl = IlIlIllIIl & 0xF;
                  if (IlIlIllIIl == lIIlIIIlII)
                      return 0;
                  else
                      return IlIlIllIIl;
                }

               
               enum lllIlIIlIII
                {
                  
                  lIIlIlIlII,  
                  lIllIlllIl,  
                  IlIIIlIIIll, 
                  IllllllIllI, 
                  IlllIlIlll,  
                  lIIIlllllIl  
                } ;


               

                
               const ALE_INT16 lllIIlIIIIl[][5] =
                {
                
                                                           
                { lIIlIIIlII,  0,  0,  0,  0},                     
                { lIIlIIIlII,  0,  0,  0,  lIIlIllllI},             

                { lIIlIIIlII, lIIlllllII, lIllllllII, lIllllllII, lIllllllII},
   
                { lIIlIIIlII, IIIlIIllIIl, lIIlllllII, lIIlllllII, lIIlIlIllIl},
  

                { lIIlIIIlII,  0,      0,       0,       lIIlIllllI}, 
                { lIIlIIIlII, lIIlllllII, lIllllllII, lIllllllII, lIIlllllII}   
                } ;

               
               ALE_UBYTE IIIIlIIIIII[][5] =
                {
                
                                                         
                 { IlIIIlIIIll, lIllIlllIl,  lIIlIlIlII,  lIIlIlIlII,  
lIIlIlIlII },   
                 { IllllllIllI, lIllIlllIl,  lIIlIlIlII,  IlllIlIlll,  
lIllIlllIl },   

                 { IlIIIlIIIll, lIllIlllIl,  lIIlIlIlII,  lIIlIlIlII,  
lIIlIlIlII },   
                 { IllllllIllI, lIllIlllIl,  lIIlIlIlII,  IlllIlIlll,  
lIllIlllIl },   

                 { lIIIlllllIl, lIllIlllIl,  lIIlIlIlII,  IlllIlIlll,  
lIllIlllIl },   
                 { lIIIlllllIl, lIllIlllIl,  lIIlIlIlII,  IlllIlIlll,  
lIllIlllIl }    
                } ;

                
               static void IIIlllIIIll(ALE_INT32 lIlIIlIllI, ALE_UINT16 *
llIllIIlII, const ALE_UINT16 *IllIIIIIII, ALE_INT32 IlIllIIIlI)
                {
                  
                  ALE_INT32 state = IlIllIIIII(lIlIIlIllI) ? lIIlIlIlII : 
lIllIlllIl;
                  ALE_INT32 IlIIIlIIIl;
                  ALE_INT32 llIlllIlIl;

                  ALE_INT32 lIIlllllIl = 0;
                  ALE_INT32 IIlIlIlIll = lIlIIlIllI;
                  ALE_INT32 IlIlIllIIl, llIlIIIIlI, lIIIIIIlII;

                  for (llIlllIlIl = 0; llIlllIlIl < IlIllIIIlI; llIlllIlIl++)
                  {
                              
                              if (llIllIIlII[llIlllIlIl] == IlIlIIIIII)
                              {
                                      
                                      if (lIIlllllIl)
                                              lIIlllllIl++;

                                      
                                      continue;
                              }

                      
                      if ( llIllIIlII [llIlllIlIl] >= lIlIIlIlII )
                        continue;

                      IlIIIlIIIl = llIllIIlII[llIlllIlIl];

                      IlIlIllIIl = (ALE_INT32) lllIIlIIIIl[state][IlIIIlIIIl];

                      
                      llIlIIIIlI = llIIllllIlI(IlIlIllIIl, IIlIlIlIll);
                      if (llIlIIIIlI != IllIIllIII)
                      {
                          IlIlIIlIlI(llIllIIlII, lIIlllllIl, llIlllIlIl, (
ALE_UINT16) llIlIIIIlI);
                          lIIlllllIl = 0;
                      }

                      
                      lIIIIIIlII = llIIIllIIll(IlIlIllIIl);
                      if (lIIIIIIlII != IllIIllIII)
                          llIllIIlII[llIlllIlIl] =(ALE_UINT16)  lIIIIIIlII;

                      if (lIIlIIIlII & IlIlIllIIl)
                          lIIlllllIl++;

                      state = (ALE_INT32) IIIIlIIIIII[state][IlIIIlIIIl];
                      IIlIlIlIll = IllIIIIIII[llIlllIlIl];
                  }

                  
                  IlIIIlIIIl = lIIllIIIII (IIlIlIlIll);    

                  
                  llIlIIIIlI = llIIllllIlI ( (ALE_INT32) (lllIIlIIIIl[state][
IlIIIlIIIl]), IIlIlIlIll);
                  if (llIlIIIIlI != IllIIllIII)
                      IlIlIIlIlI(llIllIIlII, lIIlllllIl, llIlllIlIl, (ALE_UINT16
) llIlIIIIlI);
                }

                #ifndef IlIIllIlII
                static  void lIIlIIIIlll(ALE_INT32 ABaseLevel, ALE_UINT16 *AType
, ALE_UINT16 *IIIIlllIIl, ALE_INT32 lIllIIlIll)
                #else
                void lIIlIIIIlll(ALE_INT32 ABaseLevel, ALE_UINT16 *AType, 
ALE_UINT16 *IIIIlllIIl, ALE_INT32 lIllIIlIll)
                #endif
                 {
                      
                      lllIlllllIl (ABaseLevel, AType, IIIIlllIIl, lIllIIlIll);

                      
                      IIIlllIIIll (ABaseLevel, AType, (const ALE_UINT16 *)
IIIIlllIIl, lIllIIlIll);
                 }

                           struct IlIIllIlIll
                            {
                              ALE_UINT16 IllIIIIIllI, IIIlIllIIIl;
                            };
                           const struct IlIIllIlIll  llIllllIlll [] =
                              {
                                  

                                  { (ALE_UINT16) '(', (ALE_UINT16)   ')' },
                                  { (ALE_UINT16)'[',  (ALE_UINT16)  ']' },
                                  { (ALE_UINT16)'{',  (ALE_UINT16)  '}' },
                                  { (ALE_UINT16)'<',  (ALE_UINT16)  '>' },
                                  { 0x00AB, 0x00BB },
                                  { 0x2039, 0x203A },
                                  { 0x2045, 0x2046 },
                                  { 0x207D, 0x207E },
                                  { 0x2209, 0x220C },
                                  { 0x208D, 0x208E },
                                  { 0x2208, 0x220B },
                                  { 0x220A, 0x220D },
                                  { 0x2215, 0x29F5 },
                                  { 0x223C, 0x223D },
                                  { 0x2243, 0x22CD },
                                  { 0x2252, 0x2253 },
                                  { 0x2254, 0x2255 },
                                  { 0x2264, 0x2265 },
                                  { 0x2266, 0x2267 },
                                  { 0x2268, 0x2269 },
                                  { 0x226A, 0x226B },
                                  { 0x226E, 0x226F },
                                  { 0x2270, 0x2271 },
                                  { 0x2272, 0x2273 },
                                  { 0x2274, 0x2275 },
                                  { 0x2276, 0x2277 },
                                  { 0x2278, 0x2279 },
                                  { 0x227A, 0x227B },
                                  { 0x227C, 0x227D },
                                  { 0x227E, 0x227F },
                                  { 0x2280, 0x2281 },
                                  { 0x2282, 0x2283 },
                                  { 0x2284, 0x2285 },
                                  { 0x2286, 0x2287 },
                                  { 0x2288, 0x2289 },
                                  { 0x228A, 0x228B },
                                  { 0x228F, 0x2290 },
                                  { 0x2291, 0x2292 },
                                  { 0x2298, 0x29B8 },
                                  { 0x22A2, 0x22A3 },
                                  { 0x22A6, 0x2ADE },
                                  { 0x22A8, 0x2AE4 },
                                  { 0x22A9, 0x2AE3 },
                                  { 0x22AB, 0x2AE5 },
                                  { 0x22B0, 0x22B1 },
                                  { 0x22B2, 0x22B3 },
                                  { 0x22B4, 0x22B5 },
                                  { 0x22B6, 0x22B7 },
                                  { 0x22C9, 0x22CA },
                                  { 0x22CB, 0x22CC },
                                  { 0x22D0, 0x22D1 },
                                  { 0x22D6, 0x22D7 },
                                  { 0x22D8, 0x22D9 },
                                  { 0x22DA, 0x22DB },
                                  { 0x22DC, 0x22DD },
                                  { 0x22DE, 0x22DF },
                                  { 0x22E0, 0x22E1 },
                                  { 0x22E2, 0x22E3 },
                                  { 0x22E4, 0x22E5 },
                                  { 0x22E6, 0x22E7 },
                                  { 0x22E8, 0x22E9 },
                                  { 0x22EA, 0x22EB },
                                  { 0x22EC, 0x22ED },
                                  { 0x22F0, 0x22F1 },
                                  { 0x22F2, 0x22FA },
                                  { 0x22F3, 0x22FB },
                                  { 0x22F4, 0x22FC },
                                  { 0x22F6, 0x22FD },
                                  { 0x22F7, 0x22FE },
                                  { 0x2308, 0x2309 },
                                  { 0x230A, 0x230B },
                                  { 0x2329, 0x232A },
                                  { 0x2768, 0x2769 },
                                  { 0x276A, 0x276B },
                                  { 0x276C, 0x276D },
                                  { 0x276E, 0x276F },
                                  { 0x2770, 0x2771 },
                                  { 0x2772, 0x2773 },
                                  { 0x2774, 0x2775 },
                                  { 0x27D5, 0x27D6 },
                                  { 0x27DD, 0x27DE },
                                  { 0x27E2, 0x27E3 },
                                  { 0x27E4, 0x27E5 },
                                  { 0x27E6, 0x27E7 },
                                  { 0x27E8, 0x27E9 },
                                  { 0x27EA, 0x27EB },
                                  { 0x2983, 0x2984 },
                                  { 0x2985, 0x2986 },
                                  { 0x2987, 0x2988 },
                                  { 0x2989, 0x298A },
                                  { 0x298B, 0x298C },
                                  { 0x298D, 0x2990 },
                                  { 0x298E, 0x298F },
                                  { 0x2991, 0x2992 },
                                  { 0x2993, 0x2994 },
                                  { 0x2995, 0x2996 },
                                  { 0x2997, 0x2998 },
                                  { 0x29C0, 0x29C1 },
                                  { 0x29C4, 0x29C5 },
                                  { 0x29CF, 0x29D0 },
                                  { 0x29D1, 0x29D2 },
                                  { 0x29D4, 0x29D5 },
                                  { 0x29D8, 0x29D9 },
                                  { 0x29DA, 0x29DB },
                                  { 0x29F8, 0x29F9 },
                                  { 0x29FC, 0x29FD },
                                  { 0x2A2B, 0x2A2C },
                                  { 0x2A2D, 0x2A2C },
                                  { 0x2A2E, 0x2A2D },
                                  { 0x2A34, 0x2A35 },
                                  { 0x2A3C, 0x2A3D },
                                  { 0x2A64, 0x2A65 },
                                  { 0x2A79, 0x2A7A },
                                  { 0x2A7D, 0x2A7E },
                                  { 0x2A7F, 0x2A80 },
                                  { 0x2A81, 0x2A82 },
                                  { 0x2A83, 0x2A84 },
                                  { 0x2A8B, 0x2A8C },
                                  { 0x2A91, 0x2A92 },
                                  { 0x2A93, 0x2A94 },
                                  { 0x2A95, 0x2A96 },
                                  { 0x2A97, 0x2A98 },
                                  { 0x2A99, 0x2A9A },
                                  { 0x2A9B, 0x2A9C },
                                  { 0x2AA1, 0x2AA2 },
                                  { 0x2AA6, 0x2AA7 },
                                  { 0x2AA8, 0x2AA9 },
                                  { 0x2AAA, 0x2AAB },
                                  { 0x2AAC, 0x2AAD },
                                  { 0x2AAF, 0x2AB0 },
                                  { 0x2AB3, 0x2AB4 },
                                  { 0x2ABB, 0x2ABC },
                                  { 0x2ABD, 0x2ABE },
                                  { 0x2ABF, 0x2AC0 },
                                  { 0x2AC1, 0x2AC2 },
                                  { 0x2AC3, 0x2AC4 },
                                  { 0x2AC5, 0x2AC6 },
                                  { 0x2ACD, 0x2ACE },
                                  { 0x2ACF, 0x2AD0 },
                                  { 0x2AD1, 0x2AD2 },
                                  { 0x2AD3, 0x2AD4 },
                                  { 0x2AD5, 0x2AD6 },
                                  { 0x2AEC, 0x2AED },
                                  { 0x2AF7, 0x2AF8 },
                                  { 0x2AF9, 0x2AFA },
                                  { 0x3008, 0x3009 },
                                  { 0x300A, 0x300B },
                                  { 0x300C, 0x300D },
                                  { 0x300E, 0x300F },
                                  { 0x3010, 0x3011 },
                                  { 0x3014, 0x3015 },
                                  { 0x3016, 0x3017 },
                                  { 0x3018, 0x3019 },
                                  { 0x301A, 0x301B },
                                  { 0xFF08, 0xFF09 },
                                  { 0xFF1C, 0xFF1E },
                                  { 0xFF3B, 0xFF3D },
                                  { 0xFF5B, 0xFF5D },
                                  { 0xFF5F, 0xFF60 },
                                  { 0xFF62, 0xFF63 },

                                 {0, 0}
                              };

                 static ALE_UINT16 llIIlIlIlII (ALE_UINT16 c)
                  {
                    const struct IlIIllIlIll *p;

                         

                    
                    #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                       if ( (c >= 0x0600 && c <= 0x06FF) ||  
                            (c >= 0x0750 && c <= 0x077F ) ||  
                            (c >= 0xFE70 && c <= 0xFEFF ) ||  
                            (c >= 0xFB50 && c <= 0xFDFF ) )  
                        return c;
                    #endif

                    #ifdef __ARPHIC_LAYOUTENGINE_HEBREW__
                       if (  ( c >= 0x0590 && c <=  0x05FF) ||
                             ( c >= 0xFB00 && c <=  0xFB4F) ) 
                        return c;
                    #endif

                    
                    if ( c == ' ' || c == ',' || c == '.' )
                       return c;

                    for ( p = llIllllIlll; p-> IllIIIIIllI; p ++ )
                      if ( p-> IllIIIIIllI == c )
                        return p-> IIIlIllIIIl;
                      else if ( p-> IIIlIllIIIl == c )
                        return p-> IllIIIIIllI;

                    return c;

                  }

                #ifndef IlIIllIlII
                #else
                   void IIIllIlIIlI (ALE_UINT16 *AString, ALE_UINT16 *IIIllIllll
, ALE_UINT16 *IIIIlllIIl, ALE_INT32 lIllIIlIll)
                    {
                       ALE_UINT16 *p, *llllIIlllI, *IIIllllIll;
                       ALE_INT32 IIIIlIlllI;

                        for ( p = AString, llllIIlllI = IIIllIllll, IIIllllIll =
 IIIIlllIIl, IIIIlIlllI = 0;
                                 IIIIlIlllI < lIllIIlIll; IIIIlIlllI ++, p ++, 
llllIIlllI++, IIIllllIll ++ )
                          {
                              if ( (*IIIllllIll) & 1 )
                                *llllIIlllI = llIIlIlIlII (*p);
                              else
                                *llllIIlllI = *p;
                          }
                    }
                 #endif 

       #else
              
                void lIIlIIIIlll(ALE_INT32 ABaseLevel, ALE_UINT16 *AType, 
ALE_UINT16 *IIIIlllIIl, ALE_INT32 lIllIIlIll);
                void IIIllIlIIlI (ALE_UINT16 *AString, ALE_UINT16 *IIIllIllll, 
ALE_UINT16 *IIIIlllIIl, ALE_INT32 lIllIIlIll);
       #endif 

                 

                 

                 

  #ifndef lIIllIlIlIl

                  static ALE_INT32 IIlIIIlIlll (ALE_UINT16 IIIIlIlllI, ALE_INT32
 IlIllIIIII)
                   {
                     IIIIlIlllI ++;
                     if ( (IIIIlIlllI & 1) != IlIllIIIII )
                       IIIIlIlllI ++;
                     if ( IIIIlIlllI > IIIlIlIllI )
                       return 0; 
                     else
                       return IIIIlIlllI;
                   }

                  static ALE_UINT16 IllIIllIlll (ALE_UINT16 c, ALE_INT32 
llIlIlIIlll)
                   {
                       

                      
                    #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                      if ( (c >= 0x0600 && c <= 0x06FF) )
                       {
                         if ( (c >= 0x0660 && c <= 0x0669) ||
                              (c >= 0x06F0 && c <= 0x06F9) )
                           return IIllIIlllI;
                         else
                           return lIlIIlIlII;
                       }
                      else if  (c >= 0x0750 && c <= 0x077F  )  
                           return lIlIIlIlII;
                      else if ( c >= 0xFE70 && c <= 0xFEFF )  
                           return lIlIIlIlII;
                      else if ( c >= 0xFB50 && c <= 0xFDFF )  
                           return lIlIIlIlII;
                    #endif

                      

                     #ifdef __ARPHIC_LAYOUTENGINE_HEBREW__
                     if ( c >= 0x0590 && c <=  0x05FF )
                        return llIlIIlIlI;
                     else if ( c >= 0xFB00 && c <= 0xFB4F )  
                        return llIlIIlIlI;
                     #endif

                      
                      if ( (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                          (c >= 0xc0 && c <= 0xFF) ||  
                          (c >= 0xFF21 && c <= 0xFF3A) ||  
                          (c >= 0xFF41 && c <= 0xFF5A)
                        )
                        return lIIlIllllI;

                      else if (  (c >= '0' && c <= '9') ||
                                 ( c >= 0xFF10 && c <= 0xFF19) 
                              )
                        return lIIIlIIIlI;

                      else if ( c == ' ' )
                       {
                         if ( llIlIlIIlll )
                           return IlIIIIIlIll;
                         else
                           return IllIIllIII;
                       }

                      else if ( c == ',' || c == ':' || c == '.' ||
                                 c == 0xFF0C || c == 0xFF0E || c == 0xFF1A     
                               )
                        return IlllIllIlII;  

                      else if ( c == 0x9 )
                       {
                         if ( llIlIlIIlll )
                            return llIlIlIIlIl;
                         else
                           return IllIIllIII;
                       }

                      else if ( c == '+' || c == '-' )
                        return IllllIIIIII; 


                      else if ( c == '%' || c == '$' ||
                                (c >= 0xA2 && c <= 0xA5) ||  
                                 c == 0x2030 || c == 0x2031 ||  
                                (c >= 0x3371 && c <= 0x337a) ||  
                                (c >= 0x3380 && c <= 0x33DF) ||  
                                (c >= 0x20A0 && c <= 0x20B5) ||  
                                 c == 0xFFE0 || c == 0xFFE1 || c == 0xFF05     
                               )
                        return IIlIlllIlII; 
                      else if ( c == '`' )

                        return IIIlIlIlIII;

                      

                      
                      else if ( c == IIlIIlllIl )
                        return lIIIIllIlI;
                      else if ( c == IllIIIIllIl )
                        return lllIIIlIlI;
                      else if ( c == IIlllIlllI )
                        return IlIlIlIllI;
                      else if ( c == IIIIIllIIIl )
                        return lIIIlllIlI;
                      else if ( c == lIlIlIIlllI )
                        return IllIllIIIlI;

                      else if ( c == IlIllIIlIII )
                        return lIIlIllllI;
                      else if ( c == IIIIIlIIllI )
                        return llIlIIlIlI;

                      
                      else if ( c <= 0x7F )
                        return IIIIIllIlI;

                      
                      else if ( (c >= 0x2030   && c <= 0x2bFF ) ||
                                   c >= 0xFF00 ||
                                  (c >= 0x3000 && c <= 0x301F) )
                          return IIIIIllIlI;

                      
                      else
                        return lIIlIllllI;
                   }



  #endif 

#endif   



#ifndef lIIllIlIlIl

#ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                ALE_UINT16 *IllIllIIIII (ALE_UINT16 *AString, ALE_INT32 
lIlIIlIIlI,
                                  ALE_UINT16 *IIlllIlIII, ALE_INT32 lIIllllIlIl,
 char *WorkBuf);
#endif
#ifdef __ARPHIC_LAYOUTENGINE_HEBREW__
                ALE_UINT16 *llIlIlllIIl (ALE_UINT16 *AString, ALE_INT32 
lIlIIlIIlI, char *WorkBuf);
#endif
           

         
         #ifdef IllllIllII
         void lIlIIIIlII (int phase);
         #endif

         ALE_UINT16 *IlllllIlIII
             (ALE_UINT16 *AString, ALE_UINT16 *ABuffer,
              ALE_INT32 ABaseLevel,  
              ALE_INT32 AReOrderOption,
              ALE_INT32 AMaxStringLength,
              ALE_INT32 lIlIIlIIlI,
              char *WorkBuf)
          {
#ifdef  __ARPHIC_BIDI_SUPPORT__
             ALE_PREPARE_WORKBUFFER
             


            ALE_UINT16 *p, *llllIIlllI, *IIIllllIll, *IIlIIlllII, *llIIIIIllI, *
IllIllIIII, *lIlIIIIlIl, *IllllllIIII, *IIlIlIlIII, *IIllIllIII;
            ALE_INT32 lIllIIlIll, IIIIlIlllI, lllIIIIlIl, IlIIlIIllI;
            ALE_INT32 lIIIIlIIll;
            ALE_UINT16 llIlIIIlll, IllIlIIIIl, IlIIIlIIIlI;
            ALE_UINT16 *AType, *IIIIlllIIl, *IIIllIllll, *IIlllIlIII;
            ALE_UINT16 *IlllIlllII, *IIIIIlIIlI;
            ALE_INT32 IllIlIIllI;
            ALE_UINT16 lIlIIllIlI, lllIlIlIII, IllIlllIII, IlIlIIIlII, 
IllIIIllIl;
            ALE_INT32 lIllIIIlll;
            AleFontMetrics lIlIIIIllI;

            #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
            ALE_INT32 IIlIIIlllIl = 0;
            #endif

            #ifdef __ARPHIC_LAYOUTENGINE_HEBREW__
            ALE_INT32 lIlIlIIllI = 0;
            #endif

            
            

            ALE_UINT16 IlllIlIlIlI [  (IIIlIlIllI+5) * 2];


                     #ifdef IllllIllII
                     lIlIIIIlII (1); 
                     #endif

            IlllIlllII = IlllIlIlIlI;
            IIIIIlIIlI = IlllIlllII + (IIIlIlIllI+5);

            

            
            if ( !(AReOrderOption &  ALE_REORDER_ONLY_NECESSARY))
              lIIIIlIIll = (ABaseLevel>=1)? ABaseLevel: 0;
            else
              lIIIIlIIll = 0;


            for ( IIIIlIlllI = 0, lIllIIlIll = 0, p = AString; *p; p ++, 
IIIIlIlllI ++ )
             {
               lIllIIlIll ++;

               if ( !lIIIIlIIll )
                {
                  llIlIIIlll = IllIIllIlll (*p, 0);
                  if ( llIlIIIlll  == llIlIIlIlI || llIlIIIlll == lIlIIlIlII || 
*p == IIlllIlllI || *p == IIlIIlllIl )
                    lIIIIlIIll = 1;
                }

               #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
               if ( !IIlIIIlllIl && (  ((*p) & 0xFF00) == 0x0600 ||
                         ((*p) >=0x0750 && (*p) <= 0x077F) ) )
                  IIlIIIlllIl = 1;
               #endif

               #ifdef __ARPHIC_LAYOUTENGINE_HEBREW__
               if ( !lIlIlIIllI &&  (*p) >= 0x0590 && (*p) <= 0x05FF )
                  lIlIlIIllI = 1;
               #endif
             }

            if ( !lIIIIlIIll )  
             {
               ABuffer [0] = 0;
               return AString;
             }

            if ( lIllIIlIll > AMaxStringLength )
              return NULL;  

            IIIllIllll = ABuffer;
            AType = IIIllIllll + (lIllIIlIll + 1);
            IIlllIlIII = AType;  
            IIIIlllIIl = AType + (lIllIIlIll + 1);

            
            for ( IIIIlIlllI = 0, p = AString; *p; p ++, IIIIlIlllI ++ )
             {
                llIlIIIlll = IllIIllIlll (*p, 0); 

                AType [IIIIlIlllI] = llIlIIIlll;
                if ( ABaseLevel < 0 )  
                 {
                   if ( llIlIIIlll  == llIlIIlIlI || llIlIIIlll == lIlIIlIlII )
                     ABaseLevel = 1;
                   else if ( llIlIIIlll == lIIlIllllI )
                     ABaseLevel = 0;
                 }
             }

            if ( ABaseLevel < 0 )      
              ABaseLevel = 0;


            
            for ( p = AType, llllIIlllI = IIIIlllIIl, IIIIlIlllI = 0,
                  IllIlIIllI = 0, lIlIIllIlI = (ALE_UINT16) ABaseLevel, 
lIllIIIlll = IllIIllIII;
                     IIIIlIlllI < lIllIIlIll; IIIIlIlllI ++, p ++, llllIIlllI ++
 )
             {
                switch (*p)
                 {
                   case  IlIlIlIllI:
                   case  lIIIIllIlI:
                                if ( IllIlIIllI < IIIlIlIllI &&
                                     (lllIlIlIII = (ALE_UINT16) IIlIIIlIlll (
lIlIIllIlI, 1)) > 0 )
                                 {
                                   IlllIlllII [IllIlIIllI] = lIlIIllIlI;
                                   IIIIIlIIlI [IllIlIIllI] = (ALE_UINT16) 
lIllIIIlll;
                                   IllIlIIllI ++;
                                   lIllIIIlll = (*p == lIIIIllIlI)? IllIIllIII: 
llIlIIlIlI;
                                   lIlIIllIlI = lllIlIlIII;

                                   *llllIIlllI = lllIlIlIII;
                                 }
                                else  
                                  *llllIIlllI = lIlIIllIlI;

                                *p = IlIlIIIIII;
                                break;

                   case  lIIIlllIlI:
                   case  lllIIIlIlI:
                                if ( IllIlIIllI < IIIlIlIllI &&
                                     (lllIlIlIII = (ALE_UINT16) IIlIIIlIlll (
lIlIIllIlI, 0)) > 0 )
                                 {
                                   IlllIlllII [IllIlIIllI] = lIlIIllIlI;
                                   IIIIIlIIlI [IllIlIIllI] = (ALE_UINT16) 
lIllIIIlll;
                                   IllIlIIllI ++;
                                   lIllIIIlll = (*p == lllIIIlIlI)? IllIIllIII: 
lIIlIllllI;
                                   lIlIIllIlI = lllIlIlIII;

                                   *llllIIlllI = lllIlIlIII;
                                 }
                                else  
                                  *llllIIlllI = lIlIIllIlI;

                                *p = IlIlIIIIII;
                                break;

                   case  IllIllIIIlI:
                                *p = IlIlIIIIII;
                                if ( IllIlIIllI > 0 )
                                 {
                                   IllIlIIllI --;
                                   lIlIIllIlI = IlllIlllII [IllIlIIllI];
                                   lIllIIIlll = (ALE_INT32) (IIIIIlIIlI [
IllIlIIllI]);
                                 }
                                *llllIIlllI = lIlIIllIlI;
                                break;

                   default:  
                                if ( lIllIIIlll != IllIIllIII && *p != 
IlIlIIIIII )
                                   *p = (ALE_UINT16) lIllIIIlll;
                                *llllIIlllI = lIlIIllIlI;

                                break;
                 } 

             }  

                     #ifdef IllllIllII
                     lIlIIIIlII (2); 
                     #endif


            
            lIIlIIIIlll (ABaseLevel, AType, IIIIlllIIl, lIllIIlIll);

            
            for ( p = AType, llllIIlllI = IIIIlllIIl, IIIIlIlllI = 0;  
IIIIlIlllI < lIllIIlIll; IIIIlIlllI ++, p ++, llllIIlllI ++ )
             {
                IllIIIllIl = (ALE_UINT16) (((*llllIIlllI) & 1));
                switch (*p)
                 {
                   case lIIlIllllI:
                          if ( IllIIIllIl )
                           (*llllIIlllI) ++;
                          break;

                   case llIlIIlIlI:
                          if ( !IllIIIllIl )
                           (*llllIIlllI) ++;
                          break;

                   case IIllIIlllI:
                          (*llllIIlllI) += (ALE_UINT16) ((!IllIIIllIl)? 2: 1);
                          break;

                   case lIIIlIIIlI:
                          (*llllIIlllI) += (ALE_UINT16) ((!IllIIIllIl)? 2: 1);
                          break;
                 }
             }

            
            IlIIlIIllI = 0;
            for ( lIlIIllIlI =  (ALE_UINT16) ABaseLevel, IIIIlIlllI = 0, p = 
AString, llllIIlllI = AType, IIIllllIll = IIIIlllIIl;
                         IIIIlIlllI < lIllIIlIll; IIIIlIlllI ++, p ++, 
llllIIlllI++, IIIllllIll ++ )
             {
                llIlIIIlll = *llllIIlllI = IllIIllIlll (*p, 1); 
                switch (llIlIIIlll)
                 {
                    default:  IlIIlIIllI = 0; break;
                    case IlIIIIIlIll:
                              IlIIlIIllI++; break;

                    case lIIIIllIlI:
                    case lllIIIlIlI:
                    case lIIIlllIlI:
                    case IlIlIlIllI:
                    case IllIllIIIlI:
                    case IlIlIIIIII:
                            *IIIllllIll = lIlIIllIlI;
                             IlIIlIIllI ++;
                             break;

                    case llIlIlIIlIl:
                    case lIlIllIIlll:
                       
                       IlIlIIlIlI(IIIIlllIIl, IlIIlIIllI, IIIIlIlllI, (
ALE_UINT16) ABaseLevel);
                       IlIIlIIllI = 0;
                       *IIIllllIll = (ALE_UINT16) ABaseLevel;
                       break;
                   }
                 lIlIIllIlI = *IIIllllIll;
             }
           
           IlIlIIlIlI (IIIIlllIIl, IlIIlIIllI, IIIIlIlllI, (ALE_UINT16) 
ABaseLevel);

                     #ifdef IllllIllII
                     lIlIIIIlII (4); 
                     #endif


            
              #ifndef IlIIllIlII
              #else
                    IIIllIlIIlI (AString, IIIllIllll, IIIIlllIIl, lIllIIlIll);
              #endif



            
            for ( p = AString, llllIIlllI = IIIllIllll, IIIllllIll = IIIIlllIIl,
 IIIIlIlllI = 0, IllIlllIII = IlIlIIIlII = 0;
                     IIIIlIlllI < lIllIIlIll; IIIIlIlllI ++, p ++, llllIIlllI++,
 IIIllllIll ++ )
              {

                #ifndef  IlIIllIlII
                  if ( (*IIIllllIll) & 1 )
                    *llllIIlllI = llIIlIlIlII (*p);
                  else
                    *llllIIlllI = *p;
                #endif

                if ( IlIlIIIlII < *IIIllllIll )
                  IlIlIIIlII = *IIIllllIll;
                if ( ((*IIIllllIll) & 1) != 0 &&
                     (IllIlllIII == 0 || IllIlllIII > (*IIIllllIll)) )
                  IllIlllIII = *IIIllllIll;
              }
            IIIllIllll [lIllIIlIll] = 0;


            
            
            for ( p = IIlllIlIII, IIIIlIlllI = 0; IIIIlIlllI < lIllIIlIll; 
IIIIlIlllI ++, p ++ )
              *p = (ALE_UINT16) (IIIIlIlllI + 1);
            *p = 0;

                     #ifdef IllllIllII
                     lIlIIIIlII (5); 
                     #endif

            
            if ( IllIlllIII > 0 )
             {
                 
                 for ( lllIIIIlIl = IlIlIIIlII; lllIIIIlIl >= IllIlllIII; 
lllIIIIlIl -- )
                  {
                    for ( p = IIIllIllll, IIIllllIll = IIIIlllIIl; *p;  )
                      if ( *IIIllllIll >= lllIIIIlIl )
                       {
                         
                         for ( llllIIlllI = p, IIlIIlllII = IIIllllIll; *
llllIIlllI && (*IIlIIlllII) >= lllIIIIlIl; llllIIlllI ++, IIlIIlllII ++ )
                           ;
                         lIlIIIIlIl = llllIIlllI, IllllllIIII = IIlIIlllII;
                         llllIIlllI --, IIlIIlllII --;

                         
                         if ( llllIIlllI > p )
                          {
                            for ( IllIllIIII = p, llIIIIIllI = IIIllllIll,
                                     IIlIlIlIII = IIlllIlIII + (p - IIIllIllll),
                                     IIllIllIII = IIlllIlIII + (llllIIlllI - 
IIIllIllll);
                                   IllIllIIII < llllIIlllI; IllIllIIII ++, 
llIIIIIllI ++, IIlIlIlIII ++, llllIIlllI --, IIlIIlllII --, IIllIllIII -- )
                             {
                                IllIlIIIIl = *IllIllIIII, *IllIllIIII = *
llllIIlllI, *llllIIlllI = IllIlIIIIl;  
                                IllIlIIIIl = *llIIIIIllI, *llIIIIIllI = *
IIlIIlllII, *IIlIIlllII = IllIlIIIIl;   
                                IllIlIIIIl = *IIlIlIlIII, *IIlIlIlIII = *
IIllIllIII, *IIllIllIII = IllIlIIIIl;   
                             }
                          }
                         p = lIlIIIIlIl, IIIllllIll = IllllllIIII;
                       }
                      else
                        p ++, IIIllllIll ++;
                  }  

                     #ifdef IllllIllII
                     lIlIIIIlII (6); 
                     #endif

                  
                  #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                  if ( IIlIIIlllIl )
                     IllIllIIIII (IIIllIllll, lIlIIlIIlI, IIlllIlIII, lIllIIlIll
, WorkBuf);
                  #endif

                  #ifdef __ARPHIC_LAYOUTENGINE_HEBREW__
                  if ( lIlIlIIllI )
                     llIlIlllIIl (IIIllIllll, lIlIIlIIlI, WorkBuf);
                  #endif


                     #ifdef IllllIllII
                     lIlIIIIlII (10); 
                     #endif

                  
                  if ( ! (AReOrderOption & ALE_REORDER_MARK_BEFORE_CHAR))
                   {
                       for ( p = IIIllIllll, IIIllllIll = IIIIlllIIl, IIIIlIlllI
 = 0, llllIIlllI = IIIllIllll - 1; IIIIlIlllI < lIllIIlIll; IIIIlIlllI ++, p ++,
 IIIllllIll ++ )
                         if ( (*IIIllllIll) & 1)    
                          {
                              if (  *p != 0xFFFF &&

                                     
                                     ! (

                                        #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                                          (*p >= 0xFE80 && *p <= 0xFEFC)  || 
                                          (*p >= 0xFB50 && *p <= 0xFBFF)  ||  
                                          (*p >= 0x0622 && *p <= 0x064A) ||  
                                          (*p >= 0x0675 && *p <= 0x06D1) ||  
                                          (*p >= 0x0750 && *p <= 0x077F) ||  
                                        #endif

                                        #ifdef __ARPHIC_LAYOUTENGINE_HEBREW__
                                          (*p >= 0x05D0 && *p <= 0x05FF) || 
                                          (*p >= 0xFB00 && *p <= 0xFB4F && *p !=
 0xFB1E) || 
                                        #endif

                                          (*p < 0xFF)    
                                       )

                                    &&

                                    (!lIlIIlIIlI || WorkBuf == NULL ||
                                      (PAleGetFont (1, *p, NULL, &lIlIIIIllI, 
WorkBuf) == ALE_SUCCESS_GETFONT &&
                                        (lIlIIIIllI. OriginX < 0 || lIlIIIIllI. 
horiAdvance == 0 ))  ))
                               {
                                  
                                  if ( llllIIlllI < IIIllIllll )
                                    llllIIlllI = p;
                               }
                              else if ( *p == 0xFFFF )
                               {
                                 
                               }
                              else  if ( llllIIlllI >= IIIllIllll )
                               {
                                  
                                  IllIlIIIIl = *p;
                                  IlIIIlIIIlI = * (IIlllIlIII + (p-IIIllIllll));

                                  for ( IllIllIIII = p, IIlIlIlIII = IIlllIlIII 
+ (IllIllIIII-IIIllIllll);
                                        IllIllIIII > llllIIlllI; IllIllIIII --, 
IIlIlIlIII -- )
                                    *IllIllIIII = *(IllIllIIII - 1),  *
IIlIlIlIII = *(IIlIlIlIII - 1);

                                  *llllIIlllI = IllIlIIIIl;
                                  * (IIlllIlIII + (llllIIlllI-IIIllIllll)) = 
IlIIIlIIIlI;

                                  llllIIlllI = IIIllIllll - 1;
                               }
                          }
                         else  
                          {
                            if ( llllIIlllI >= IIIllIllll )
                               llllIIlllI = IIIllIllll - 1;
                          }
                   } 

             }  

                     #ifdef IllllIllII
                     lIlIIIIlII (11); 
                     #endif


            return IIIllIllll;
#else
            return AString;  

#endif  

          }










         ALE_UINT16 *AleBiDiReOrder
             (ALE_UINT16 *AString, ALE_UINT16 *ABuffer,
              ALE_INT32 ABaseLevel,  
              ALE_INT32 AReOrderOption,
              ALE_INT32 AMaxStringLength,
              char *WorkBuf)
            {
              return IlllllIlIII
                          (AString, ABuffer, ABaseLevel,
                           AReOrderOption,
                           AMaxStringLength,
                           1,  
                           WorkBuf);
            }


          ALE_UINT16 *AleBiDiReOrder2
             (ALE_UINT16 *AString, ALE_UINT16 *ABuffer,
              ALE_INT32 ABaseLevel,  
              ALE_INT32 AMaxStringLength,
              char *WorkBuf)
          {
              return IlllllIlIII
                          (AString, ABuffer, ABaseLevel,
                           ALE_REORDER_MARK_BEFORE_CHAR,
                           AMaxStringLength,
                           0,  
                           WorkBuf);

          }




#endif  

#ifdef __cplusplus
 };
#endif




