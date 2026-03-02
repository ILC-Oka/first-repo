






#include "userdef.h"


#ifndef __RBMP_NO_LAYOUTENGINE__
#include "aledef.h"
#endif

#ifndef NULL
#define NULL 0
#endif

#ifdef __cplusplus
extern "C"
 {
#endif


    
    ALE_INT32 getGlyIdxU(ALE_UINT16 ucode ,ALE_UINT32 mapoffset, char *WorkBuf);
    ALE_UINT16 ICode_seq2(ALE_UINT16 Bcode ,ALE_INT16 tcodePage);


    


    static ALE_INT16 lllIIIlIll (ALE_INT16 lIIIlIlIlI ,ALE_INT16 Illlllllll ,
ALE_INT16 lllIllIIll ,ALE_INT16 IllIlIlIIl,
        char *tFontBuf ,ALE_UINT16 llIIIllIIl,
        ALE_INT16 option, char *WorkBuf);


    static ALE_UBYTE *llIlIlIIlI(void *dest ,void *src ,ALE_INT32 len);
    static ALE_UBYTE *lIIIIIIIII(void *ss ,ALE_UBYTE cc ,ALE_INT32 len);
                            

#ifdef __cplusplus
  };
#endif





#define IllIIIllII  struct lIIIIlIllI *WInfo = (struct lIIIIlIllI*) (WorkBuf);
#define lIllIllllI        WInfo = (struct lIIIIlIllI*) (WorkBuf );

#define lllllllllI(llllIllllI,ADDR,LEN)  (*(WInfo-> RbmpGetDataProc)) (WInfo-> \
RbmpGetDataProcInstance, (llllIllllI), (ADDR), (ALE_UINT16)(LEN))






        

struct lIIIIlIllI
 {
   ALE_UINT32 lIlllIIllI;           
   ALE_UINT32 IlIlIlIlII;                

   void (*RbmpGetDataProc) (void *RbmpInstance, ALE_UINT32 rbmOffs ,void *
dataBuf ,ALE_UINT16 dataLen);
   void *RbmpGetDataProcInstance;   

   ALE_UINT16 IlIIlIIIIl;         

   
   ALE_UINT16 CodePage, lIlIlIIlII, IIlllllllI, lIIlIIllII, IIIlIllIIl;
   ALE_UINT32 IlIIIIllIl;                          

   ALE_UINT32 lllllIIIlI, llllIIllll;
   ALE_UINT16 llIIIIIIIl, lIIllIlIlI, FHigBBOX, lIllIIIllI;
   ALE_UINT32 IlIlIlIIlI;
   ALE_UINT32 lIIIIllIIl;
   ALE_UINT16 lIIIIIlllI;
   ALE_UINT16 lIlIllIIII;  

   ALE_UINT32 llIIIlIllI, lllIlIIlII;
   ALE_UINT16 lIIIllIIlI, llIIIlIIIl, lIlIlIlIlI, llIIIlllII, IlIIIlIlIl, 
lIlllIllll;
   ALE_UINT32 IIllIlIIII;
   ALE_UINT32 lIllIlIlII;
   ALE_UINT16 llIlIlllII;
   ALE_UINT16 lIIIlIIllI;  

     
     ALE_UINT32 LastMapOffs;
     ALE_UINT16 LastMapType;
     ALE_UINT16 LastMapSegCount;

     #define lllIllllII 36
     ALE_UINT16 LastMapSegInfo [lllIllllII *3];

     
    #define IlllIlIIIl 512
            
     ALE_UBYTE llIllIlIll [IlllIlIIIl];

     ALE_INT16 (*IllIIlIIII)
                         (ALE_INT16 tcodetype, ALE_UINT16 charCod,
                           char *tFontBuf ,struct FONTMETRICS *fm0,
                           char *WorkBuf,
                           ALE_INT32 AFullCharWidth, ALE_INT32 AFullCharHeight,
                           ALE_INT32 AHalfCharWidth, ALE_INT32 AHalfCharHeight, 
ALE_INT32 AFontSerial);


   


    
    
   #ifndef __RBMP_NO_LAYOUTENGINE__
    struct AleWorkInfoType  *llllllIlII;
                            

    struct AleWorkInfoType  lIlIIIIIII;
                            
    #endif
               
               
               #define lllIIIIIII 400

               ALE_UBYTE lIllllIIII [lllIIIIIII];
                        


 };











                  
                  
                  #ifndef __RBMP_NO_LAYOUTENGINE__
                  ALE_INT32 lllllllIlI (ALE_UINT16 ucode, char *WorkBuf);
                  ALE_INT16 lIllIllIIl (ALE_INT16 tcodetype, ALE_UINT16 charCod,
                                char *tFontBuf, AleFontMetrics *fm0, char *
WorkBuf);
                  void lIllIlllll (ALE_INT16 ABufferRowByteTotal,
                           ALE_INT16 ABufferColumnByteTotal, ALE_INT32 *x, 
ALE_INT32 *y, char *WorkBuf);
                  ALE_INT32 IlllIIIIIl (char *WorkBuf);
                  ALE_INT32 lIlllIlllI (char *WorkBuf);
                  ALE_UBYTE* IlIIIIIlll (char *WorkBuf);
                  ALE_INT32 IllIIlllll (ALE_UINT16 ucode, char *WorkBuf);
                  ALE_INT32 llIllIIIIl (char *tFontBuf, ALE_INT16 
ABufferRowByteTotal, ALE_INT16 ABufferColumnByteTotal,
                                 ALE_INT16 tcodetype, ALE_UINT16 charCod,
                                 char *tCharFontBuf, AleFontMetrics *charfm,
                                 ALE_INT32 xstart, ALE_INT32 ystart, ALE_INT32 
xlimit, ALE_INT32 ylimit,
                                 ALE_INT32 need_or, ALE_INT32 rightcut, char *
WorkBuf);
                  #endif 


                  static void llIlIIlIlll   (void *RbmpInstance, ALE_UINT32 
rbmOffs,
                               void *dataBuf ,ALE_UINT16 dataLen)
                   {
                     llIlIlIIlI (dataBuf, ((ALE_UBYTE*)RbmpInstance) + rbmOffs, 
dataLen);
                   }



ALE_INT16 RbmpReset (char *AWorkBuf ,ALE_UINT16 bufSize, void *
RbmpGetDataProcInstance,
                       void (*ARbmpGetDataProc) (void *RbmpInstance, ALE_UINT32 
rbmOffs,
                            void *dataBuf ,ALE_UINT16 dataLen) )
{
   struct lIIIIlIllI *WInfo;

   ALE_UBYTE IIlIIllIIl [9];
   ALE_UINT16 IllIlIllII;
   ALE_UBYTE IlIllIllll [9] = "AR_RbmpF";
   ALE_INT16 IIIIlIlllI;
   ALE_INT32 IIIllllIll;
   ALE_INT32 llIIIIllIl;
   char *WorkBuf;

   WorkBuf = AWorkBuf;

  
   
   IIIIlIlllI = sizeof (char);

   
   

   if ( IIIIlIlllI != 1 )
     return ERROR_DATATYPE;

   IIIIlIlllI = sizeof (ALE_INT16);
   if ( IIIIlIlllI != 2 )
     return ERROR_DATATYPE;

   IIIIlIlllI = sizeof (ALE_INT32);
   if ( IIIIlIlllI != 4 )
     return ERROR_DATATYPE;

   IIIIlIlllI = sizeof (ALE_INT32);
   if ( IIIIlIlllI < 4 )
     return ERROR_DATATYPE;

   IIIIlIlllI = -1;
   if ( IIIIlIlllI > 0 )  
     return ERROR_DATATYPE;
   IIIllllIll = -1;
   if ( IIIllllIll > 0 )  
     return ERROR_DATATYPE;
   llIIIIllIl = -1;
   if ( llIIIIllIl > 0 ) 
     return ERROR_DATATYPE;


   
   if ( (ALE_INT32) bufSize < RbmpGetWorkBufferSize ())
      return ERROR_WORKBUFFER;

   lIIIIIIIII(WorkBuf,0x00,bufSize);

   lIllIllllI

   if ((WInfo-> RbmpGetDataProc = ARbmpGetDataProc) == NULL )
     WInfo-> RbmpGetDataProc = llIlIIlIlll ; 
   WInfo-> RbmpGetDataProcInstance = RbmpGetDataProcInstance;

   
   
 #ifndef __RBMP_NO_LAYOUTENGINE__
   WInfo-> llllllIlII =
           &WInfo-> lIlIIIIIII;

   IIIIlIlllI = AleReset ((char*) (WInfo-> llllllIlII),
                      sizeof (WInfo-> lIlIIIIIII),
                      RbmpGetAleInterface (),
                      WorkBuf);
   if ( IIIIlIlllI != 0 )
     return IIIIlIlllI;
 #endif

   
   lllllllllI (0, IIlIIllIIl, 8);
   lllllllllI (0, &IllIlIllII, 2);  IllIlIllII = aUSHORT (IllIlIllII);
   for ( IIIIlIlllI = 0; IIIIlIlllI < 8; IIIIlIlllI ++ )
     if ( IIlIIllIIl [IIIIlIlllI] != IlIllIllll [IIIIlIlllI] )
        return ERROR_WRONGHEADER;

   
   if ( IllIlIllII !=  ((((ALE_UINT16)IlIllIllll [0]) << 8) | IlIllIllll [1]  ) 
)
     return ERROR_ENDIANMISMATCH;



   
   WInfo-> lIlllIIllI = 28;

   lllllllllI (24 ,&(WInfo-> IlIlIlIlII) ,4);
      cvULONG (WInfo-> IlIlIlIlII);

   lllllllllI (WInfo-> IlIlIlIlII ,&(WInfo-> IlIIlIIIIl) ,2);
      cvUSHORT(WInfo-> IlIIlIIIIl);

   
   RbmpSetFontBySerial (0, WorkBuf);

   return 0; 
}

   ALE_INT32 RbmpGetWorkBufferSize (void)
    {
      ALE_INT32 IIIIIIIIlI;
      IIIIIIIIlI = sizeof (struct lIIIIlIllI);
      if ( IIIIIIIIlI < ArphicRBMP_MinWorkBufferSize )
        IIIIIIIIlI = ArphicRBMP_MinWorkBufferSize;
      return IIIIIIIIlI;
    }






ALE_INT32 RbmpSetFont (struct FONTTYPEFACE ftf, char *WorkBuf)
{
   ALE_INT16 lIllllIIll ;

   lIllllIIll= RbmpQueryFont (ftf, WorkBuf);

   if(lIllllIIll<0)
      return ERROR_NOFONT ;
   else
      return RbmpSetFontBySerial (lIllllIIll, WorkBuf);
}




ALE_INT32 getGlyIdxU (ALE_UINT16 ucode ,ALE_UINT32 mapoffset
                      , char *WorkBuf ) 
{
   IllIIIllII

   ALE_CHAR lllIlIlIll[4];
   ALE_UINT16 IIIIlIlIIl;
   ALE_UINT16 IIIIlIIIIl, IlllllIlII;
   ALE_UINT16 llIIlIIlII;
   ALE_INT32 IIIIlllIII;
   ALE_INT32 IIIIIIlIII ,IllllIIIII ,IlIIIlllIl ,lllllIllIl;

   ALE_UINT16 IlllIIllll;
   ALE_UINT32 lIIlIlIlIl;
   ALE_UINT16 llllIIIIIl [2];  
   ALE_UINT16 lIllllIIlI;
   ALE_INT16 lIlIlllIII = 0;
   ALE_UINT16 *IIlIlllIll;

   
   if(mapoffset==0xFFFFFFFF || mapoffset == 0)
    {
      
      if ( ucode < 0x7f )
        return ucode;
      else
        return ERROR_MAPTABLE;
    }


   if ( WInfo-> LastMapOffs == mapoffset )
    {
      lIllllIIlI = WInfo-> LastMapType;
      IIIIlIlIIl = WInfo-> LastMapSegCount;
      if ( IIIIlIlIIl <= lllIllllII && lIllllIIlI == 23 )
        lIlIlllIII = 1;
    }
   else
    {
      lllllllllI (mapoffset ,&lllIlIlIll ,4);

      if (  (lllIlIlIll[0] == 'S') && (lllIlIlIll[1] =='M')  && (lllIlIlIll[2]==
0x01) && (lllIlIlIll[3]==0x00))
        lIllllIIlI = 23;
      else if (  (lllIlIlIll[0] == 'C') && ((lllIlIlIll[1] =='T') || (lllIlIlIll
[1]=='t')) &&
            (lllIlIlIll[2]==0x01) && (lllIlIlIll[3]==0x00))
         lIllllIIlI = (ALE_UINT16) ( (lllIlIlIll [1] == 'T')? 22: 21);
      else if ((lllIlIlIll[0] == 'R') && (lllIlIlIll[1] =='B') && (lllIlIlIll[2]
==0x02) && (lllIlIlIll[3]==0x00))
         lIllllIIlI = 20;
      else
         return ERROR_CODE;

      if ( lIllllIIlI == 21 || lIllllIIlI == 22 ||  lIllllIIlI == 23 )
       {  lllllllllI (mapoffset+4 ,&IIIIlIlIIl ,2);  IIIIlIlIIl=aUSHORT(
IIIIlIlIIl); }
      else
       IIIIlIlIIl = 0;

      
      WInfo-> LastMapOffs = mapoffset;
      WInfo-> LastMapType = lIllllIIlI;
      WInfo-> LastMapSegCount = IIIIlIlIIl;

      if ( IIIIlIlIIl <= lllIllllII && lIllllIIlI == 23 )
       {
         lllllllllI (mapoffset + 6, WInfo-> LastMapSegInfo, IIIIlIlIIl*6);
         for (IIIIIIlIII = IIIIlIlIIl * 3, IIlIlllIll = WInfo-> LastMapSegInfo; 
IIIIIIlIII > 0; IIIIIIlIII --, IIlIlllIll ++ )
            cvUSHORT (*IIlIlllIll);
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
           while(1)
             {
                IIIIIIlIII=lllllIllIl-1 ;

                if ( lIlIlllIII )
                 {
                   IIlIlllIll = WInfo-> LastMapSegInfo + IIIIIIlIII * 3;
                   IIIIlIIIIl = IIlIlllIll [0];   IlllllIlII = IIlIlllIll [1];
                   lIIlIlIlIl = 0;
                 }
                else
                 {
                   lIIlIlIlIl = mapoffset+6+(IIIIIIlIII*6);
                   lllllllllI (lIIlIlIlIl, llllIIIIIl, 4);
                   IIIIlIIIIl=aUSHORT(llllIIIIIl [0]);  IlllllIlII=aUSHORT(
llllIIIIIl [1]);
                   IIlIlllIll = 0; 
                 }

                if((ucode>=IIIIlIIIIl)&&(ucode<=IlllllIlII))
                {
                   
                   if ( lIlIlllIII )
                      llIIlIIlII = IIlIlllIll [2];
                   else
                    {  lllllllllI (lIIlIlIlIl+4 ,&llIIlIIlII ,2);  llIIlIIlII=
aUSHORT(llIIlIIlII); }

                   lllllllllI (mapoffset + 6 + (IIIIlIlIIl)*6 +
                        (llIIlIIlII + ucode - IIIIlIIIIl)*2, &IlllIIllll, 2);
                      IlllIIllll = aUSHORT (IlllIIllll);
                   if ( IlllIIllll < 0xffff )
                      return (ALE_INT32) IlllIIllll;
                   else
                      return ERROR_MAPTABLE;
                }
                else
                {
                   if(IlIIIlllIl==IllllIIIII)
                      return ERROR_CODE;

                   if(ucode<IIIIlIIIIl)
                      IlIIIlllIl=lllllIllIl-1;
                   else
                      IllllIIIII=lllllIllIl+1;

                   if((IlIIIlllIl<IllllIIIII)||(IlIIIlllIl<1)||(IllllIIIII>
IIIIlIlIIl))
                      return ERROR_CODE;
                   lllllIllIl=(IlIIIlllIl+IllllIIIII)>>1;
                }
             }
        }
       else  
        {
          
           for ( IIIIIIlIII = 0; IIIIIIlIII < IIIIlIlIIl; IIIIIIlIII ++ )
            {
                if ( lIlIlllIII )
                 {
                   IIlIlllIll = WInfo-> LastMapSegInfo + IIIIIIlIII * 3;
                   IIIIlIIIIl = IIlIlllIll [0];   IlllllIlII = IIlIlllIll [1];
                   lIIlIlIlIl = 0; 
                 }
                else
                 {
                   lIIlIlIlIl = mapoffset+6+(IIIIIIlIII*6);
                   lllllllllI (lIIlIlIlIl, llllIIIIIl, 4);
                   IIIIlIIIIl=aUSHORT(llllIIIIIl [0]);  IlllllIlII=aUSHORT(
llllIIIIIl [1]);
                   IIlIlllIll= 0; 
                 }

              if((ucode>=IIIIlIIIIl)&&(ucode<=IlllllIlII))
               {
                   
                   if ( lIlIlllIII )
                      llIIlIIlII = IIlIlllIll [2];
                   else
                    {  lllllllllI (lIIlIlIlIl+4 ,&llIIlIIlII ,2);  llIIlIIlII=
aUSHORT(llIIlIIlII); }

                   lllllllllI (mapoffset + 6 + (IIIIlIlIIl)*6 +
                        (llIIlIIlII + ucode - IIIIlIIIIl)*2, &IlllIIllll, 2);
                      IlllIIllll = aUSHORT (IlllIIllll);
                   if ( IlllIIllll < 0xffff )
                      return (ALE_INT32) IlllIIllll;
                   else
                      return ERROR_MAPTABLE;
               }
            }
           return ERROR_CODE;

        }

    }

   

   else if ( lIllllIIlI == 22 || lIllllIIlI == 21 )
    {
      if ( ucode < 0xA000 )
        IlllIIllll = ucode;
      else if ( ucode >= 0xFA00 )
        IlllIIllll = (ALE_UINT16) (ucode - (0xFA00 - 0xA000));
      else
        return ERROR_CODE;

      if ( ucode > 0xff && lIllllIIlI == 21 )  
        return ERROR_CODE;

      lllllllllI (mapoffset+4+(IlllIIllll*2) ,&IlllllIlII ,2);
        IlllllIlII=aUSHORT(IlllllIlII);

      if ( IlllllIlII != 0xffff )
        return IlllllIlII;
      else
        return ERROR_CODE;
    }

   else if ( lIllllIIlI == 20 )
    {
       
       IllllIIIII=1;
       IlIIIlllIl=IIIIlIlIIl;
       lllllIllIl=(IlIIIlllIl+IllllIIIII)>>1;
       while(1)
       {
          IIIIIIlIII=lllllIllIl-1 ;

          lllllllllI (mapoffset+6+(IIIIIIlIII*2) ,&IIIIlIIIIl ,2);
             IIIIlIIIIl=aUSHORT(IIIIlIIIIl);

          lllllllllI (mapoffset+6+(IIIIlIlIIl*2)+(IIIIIIlIII*2) ,&IlllllIlII ,2)
;
             IlllllIlII=aUSHORT(IlllllIlII);

          lllllllllI (mapoffset+6+(IIIIlIlIIl*2)+(IIIIlIlIIl*2)+(IIIIIIlIII*2) ,
&llIIlIIlII ,2);
             llIIlIIlII=aUSHORT(llIIlIIlII);

          if((ucode>=IIIIlIIIIl)&&(ucode<=IlllllIlII))
          {
             IIIIlllIII=llIIlIIlII+(ucode-IIIIlIIIIl);
             if((IIIIlllIII>=0)&&(IIIIlllIII<=0xFFFE))
                return IIIIlllIII;
             else
                return ERROR_MAPTABLE;
          }
          else
          {
             if(IlIIIlllIl==IllllIIIII)
                return ERROR_CODE;

             if(ucode<IIIIlIIIIl)
                IlIIIlllIl=lllllIllIl-1;
             else
                IllllIIIII=lllllIllIl+1;

             if((IlIIIlllIl<IllllIIIII)||(IlIIIlllIl<1)||(IllllIIIII>IIIIlIlIIl)
)
                return ERROR_CODE;
             lllllIllIl=(IlIIIlllIl+IllllIIIII)>>1;
          }
       }
    }
   else  
     return ERROR_CODE;
}






ALE_INT16 RbmpGetFTypeface (ALE_INT16 fidx ,struct FONTTYPEFACE *ftf, char *
WorkBuf )
{
   IllIIIllII
   ALE_UINT32 IlIIIIIIII;

   lIIIIIIIII ((void*)ftf, 0, sizeof (*ftf));

   if(fidx==-999)
      return WInfo-> IlIIlIIIIl;
   else if((fidx>=0)&& (fidx< WInfo-> IlIIlIIIIl))
   {
      IlIIIIIIII = WInfo-> IlIlIlIlII + 2 + fidx * WInfo-> lIlllIIllI;

      lllllllllI (IlIIIIIIII+2 ,&(ftf->CodePage) ,2);
         ftf->CodePage=aUSHORT(ftf->CodePage);
      lllllllllI (IlIIIIIIII+4 ,&(ftf->FontWidth) ,2);
         ftf->FontWidth=aUSHORT(ftf->FontWidth);
      lllllllllI (IlIIIIIIII+6 ,&(ftf->FontHeight) ,2);
         ftf->FontHeight=aUSHORT(ftf->FontHeight);
      lllllllllI (IlIIIIIIII+8 ,&(ftf->FontAttr) ,2);
         ftf->FontAttr=aUSHORT(ftf->FontAttr);
      lllllllllI (IlIIIIIIII+10 ,&(ftf->FontAttrValue) ,2);
         ftf->FontAttrValue=aUSHORT(ftf->FontAttrValue);
      return 0;
   }
   else
      return ERROR_NOFONT;
}





ALE_INT16 RbmpGetFFormat (ALE_INT16 fidx,
                      ALE_UINT16 *FullFontFormat, ALE_UINT16 *HalfFontFormat,
                      char *WorkBuf  )
 {
   IllIIIllII

   ALE_UINT32 IlIIIIIIII;
   ALE_UINT32 IlIlIlIlIl;

   if(fidx==-999)
      return WInfo-> IlIIlIIIIl;
   else if((fidx>=0)&&(fidx< WInfo-> IlIIlIIIIl))
   {
      IlIIIIIIII = WInfo-> IlIlIlIlII + 2 + fidx * WInfo-> lIlllIIllI;

      lllllllllI (IlIIIIIIII+12 ,&IlIlIlIlIl,4);
         IlIlIlIlIl = aULONG (IlIlIlIlIl);
      if ( IlIlIlIlIl != 0 && IlIlIlIlIl != 0xffffffff )
       {
         lllllllllI (IlIlIlIlIl ,FullFontFormat, 2);
         *FullFontFormat = aUSHORT (*FullFontFormat);
       }
      else
        *FullFontFormat = 0;

      lllllllllI (IlIIIIIIII+16 ,&IlIlIlIlIl,4);
         IlIlIlIlIl = aULONG (IlIlIlIlIl);
      if ( IlIlIlIlIl != 0 && IlIlIlIlIl != 0xffffffff )
       {
         lllllllllI (IlIlIlIlIl, HalfFontFormat, 2);
         *HalfFontFormat = aUSHORT (*HalfFontFormat);
       }
      else
        *HalfFontFormat = 0;
      return 0;
   }
   else
    {
      *FullFontFormat = *HalfFontFormat = 0;
      return ERROR_NOFONT;
    }
 }






ALE_INT16 RbmpQueryFont(struct FONTTYPEFACE ftf, char *WorkBuf )
{
  return RbmpQueryFontMore (ftf, 0, WorkBuf );
}




ALE_INT16 RbmpQueryFontMore (struct FONTTYPEFACE ftf, ALE_INT16 index, char *
WorkBuf   )
{
   IllIIIllII

   ALE_INT16 IIIIIIlIII;
   ALE_INT16  IIlIIllllI ,IllIlIIIll ,IlIlIIIIlI ,IIIIIllllI ,llIIlIIIII ;
   ALE_INT16 lIIllIIlII = 0;
   ALE_UINT32 IlIIIIIIII;

   IlIIIIIIII = WInfo-> IlIlIlIlII + 2;

   for(IIIIIIlIII=0 ;IIIIIIlIII< WInfo-> IlIIlIIIIl ;IIIIIIlIII++, IlIIIIIIII +=
 WInfo-> lIlllIIllI)
   {
      lllllllllI (IlIIIIIIII+2 ,&IIlIIllllI ,2);
         IIlIIllllI=aUSHORT(IIlIIllllI);
      lllllllllI (IlIIIIIIII+4 ,&IllIlIIIll ,2);
         IllIlIIIll=aUSHORT(IllIlIIIll);
      lllllllllI (IlIIIIIIII+6 ,&IlIlIIIIlI ,2);
         IlIlIIIIlI=aUSHORT(IlIlIIIIlI);
      lllllllllI (IlIIIIIIII+8 ,&IIIIIllllI ,2);
         IIIIIllllI=aUSHORT(IIIIIllllI);
      lllllllllI (IlIIIIIIII+10 ,&llIIlIIIII ,2);
         llIIlIIIII=aUSHORT(llIIlIIIII);

      if((ftf.CodePage==IIlIIllllI)&&(ftf.FontWidth==IllIlIIIll)&&(ftf.
FontHeight==IlIlIIIIlI)
       &&(ftf.FontAttr==IIIIIllllI)&&(ftf.FontAttrValue==llIIlIIIII))
        {
           if ( lIIllIIlII == index )
             return IIIIIIlIII;
           else
             lIIllIIlII ++;
        }
   }
   return ERROR_NOFONT;
}





          static void IIllIlIIlll (char *lIllIIIlII, ALE_UINT16 llIIIllIllI,
                           ALE_UINT16 width, ALE_UINT16 height)
           {
             ALE_UINT32 IlIIIllIIl;
             if ( ArphicRBMP_IsRowScanFormat (llIIIllIllI))
               IlIIIllIIl = ((width+7)>>3) * height;
             else
               IlIIIllIIl = ((height+7)>>3) * width;
             lIIIIIIIII (lIllIIIlII, 0, IlIIIllIIl);
           }
           #define IIIlllllIl      if ( tFontBuf != NULL )  IIllIlIIlll (\
tFontBuf, WInfo-> llIIIIIIIl, WInfo-> lIlIlIIlII, WInfo-> IIlllllllI);
           #define IIIIIlIIII     if ( lIlIIIIllI != NULL )  lIIIIIIIII ((void*)\
lIlIIIIllI, 0, sizeof (struct FONTMETRICS));


#define IIIlIlIlIl 0x007E


ALE_INT16 RbmpGetFont (ALE_INT16 tcodetype, ALE_UINT16 charCod, char *tFontBuf, 
struct FONTMETRICS *lIlIIIIllI
                             , char *WorkBuf )
{
   IllIIIllII

   ALE_INT32 lIllllIIll;

   ALE_INT32 IIlIlIIlII;
   ALE_INT16 lIIIIIllII;
   ALE_CHAR orgx;
   ALE_CHAR lIIIIIIlll;
   ALE_CHAR lIIlIIlIII = 0, IIlIlIIlll = 0;
   ALE_UINT32 IlIlllIIIl, lllllIllII;

   
   if ( charCod <= IIIlIlIlIl && WInfo-> llIIIlIllI != 0xffffffff
        && tcodetype != 2 )
    {
      lIIIIIllII = 1;
      if ( tcodetype ==1 && WInfo-> IIllIlIIII != 0 && WInfo-> IIllIlIIII != 
0xFFFFffff )
       {
         if ( (lIllllIIll= getGlyIdxU (charCod, WInfo-> IIllIlIIII, WorkBuf  )) 
< 0 )
          {
           IIIlllllIl
           IIIIIlIIII
           return (ALE_INT16) lIllllIIll;
          }
         else
           IIlIlIIlII = lIllllIIll;
       }
      else
        IIlIlIIlII = charCod;
    }
   else
    {
       lIIIIIllII = 0;
       switch (tcodetype)
        {
          case 0:  
              IIlIlIIlII=ICode_seq2 (charCod, WInfo-> CodePage);
              break;

          case 1:  
              if ( (lIllllIIll= getGlyIdxU (charCod, WInfo-> IlIlIlIIlI, WorkBuf
  )) < 0 )
               {
                IIIlllllIl
                IIIIIlIIII
                return (ALE_INT16) lIllllIIll;
               }
              else
                IIlIlIIlII = lIllllIIll;
              break;

          case 2:  
              IIlIlIIlII = charCod;
              break;

          default:
               IIIlllllIl
               IIIIIlIIII
               return ERROR_CODETYPE;
        }
    }

   if ( !lIIIIIllII )
    {
      if ( IIlIlIIlII < 0 || IIlIlIIlII >= (ALE_UINT16) WInfo-> llllIIllll ||
           WInfo-> lllllIIIlI == 0xffffffff )
       {
         IIIlllllIl
         IIIIIlIIII
         return ERROR_CODE;
       }

      IlIlllIIIl = WInfo-> lIIIIllIIl + (IIlIlIIlII* WInfo-> lIIIIIlllI);
      lllllIllII = 0;

       
       if ( ArphicRBMP_IsProportionalFormat (WInfo-> llIIIIIIIl))
        {
          lllllllllI (IlIlllIIIl, &orgx, 1);
          lllllllllI (IlIlllIIIl + 1, &lIIIIIIlll, 1);
          lllllIllII += 2;

          if (ArphicRBMP_FormatHasExtendMetrics (WInfo-> llIIIIIIIl))
           {
            lllllllllI (IlIlllIIIl + 2, &lIIlIIlIII, 1);
            lllllllllI (IlIlllIIIl + 3, &IIlIlIIlll, 1);
            lllllIllII += 2;
           }
        }
       else
         orgx = 0, lIIIIIIlll = (ALE_CHAR) WInfo-> lIlIlIIlII ;


       if ( tFontBuf != NULL )
        {
          lllllllllI ( IlIlllIIIl + lllllIllII, tFontBuf, WInfo-> lIIIIIlllI - 
lllllIllII);

           if ( !WInfo-> lIlIllIIII )
              lllIIIlIll (WInfo-> lIIllIlIlI, WInfo-> FHigBBOX,
                 WInfo-> lIlIlIIlII, WInfo-> IIlllllllI, tFontBuf,
                 WInfo-> llIIIIIIIl, 1, WorkBuf   );
        }

      if ( lIlIIIIllI )
       {
          lIlIIIIllI-> outBufWidth= WInfo-> lIlIlIIlII;
          lIlIIIIllI-> outBufHeight= WInfo-> IIlllllllI;
          lIlIIIIllI-> Ascender= WInfo-> lIllIIIllI;
          lIlIIIIllI-> OriginX = orgx;
          lIlIIIIllI-> horiAdvance = lIIIIIIlll;
          lIlIIIIllI-> Extend1 = lIIlIIlIII;
          lIlIIIIllI-> Extend2 = IIlIlIIlll;
       }
    }
   else
    {
      if ( IIlIlIIlII < 0 || IIlIlIIlII >= (ALE_UINT16) WInfo-> lllIlIIlII ||
           WInfo-> llIIIlIllI == 0xffffffff )
       {
          IIIlllllIl
          IIIIIlIIII
          return ERROR_CODE;
       }

      IlIlllIIIl = WInfo-> lIllIlIlII + (IIlIlIIlII* WInfo-> llIlIlllII);
      lllllIllII = 0;

       
       if ( ArphicRBMP_IsProportionalFormat (WInfo-> lIIIllIIlI))
        {
          lllllllllI (IlIlllIIIl, &orgx, 1);
          lllllllllI (IlIlllIIIl + 1, &lIIIIIIlll, 1);
          lllllIllII += 2;

          if (ArphicRBMP_FormatHasExtendMetrics (WInfo-> lIIIllIIlI))
           {
            lllllllllI (IlIlllIIIl + 2, &lIIlIIlIII, 1);
            lllllllllI (IlIlllIIIl + 3, &IIlIlIIlll, 1);
            lllllIllII += 2;
           }
        }
       else
         orgx = 0, lIIIIIIlll = (ALE_CHAR) WInfo-> llIIIlllII ;


      if ( tFontBuf != NULL )
       {
          lllllllllI (IlIlllIIIl + lllllIllII, tFontBuf, WInfo-> llIlIlllII - 
lllllIllII);

          if ( !WInfo-> lIIIlIIllI )
            lllIIIlIll (WInfo-> llIIIlIIIl, WInfo-> lIlIlIlIlI,
                  WInfo-> llIIIlllII, WInfo-> IlIIIlIlIl, tFontBuf,
                  WInfo-> lIIIllIIlI, 1, WorkBuf  );
       }


      if ( lIlIIIIllI )
       {
          lIlIIIIllI-> outBufWidth= WInfo-> llIIIlllII;
          lIlIIIIllI-> outBufHeight= WInfo-> IlIIIlIlIl;
          lIlIIIIllI-> Ascender= WInfo-> lIlllIllll;
          lIlIIIIllI-> OriginX = orgx;
          lIlIIIIllI-> horiAdvance = lIIIIIIlll;
          lIlIIIIllI-> Extend1 = lIIlIIlIII;
          lIlIIIIllI-> Extend2 = IIlIlIIlll;
       }
    }


   return SUCCESS_GETFONT ;
}






ALE_INT16 lllIIIlIll(ALE_INT16 lIIIlIlIlI ,ALE_INT16 Illlllllll ,ALE_INT16 
lllIllIIll ,ALE_INT16 IllIlIlIIl
    ,char *tFontBuf ,ALE_UINT16 llIIIllIIl,
    ALE_INT16 option, char *WorkBuf  )
{
   IllIIIllII

   ALE_INT32 lllllIIlIl ,lIIllIllIl;
   ALE_INT32 lllIlIlIIl;
   ALE_INT32 lIlIllIlll;
   ALE_INT32 lIlllllIIl;
   

   ALE_INT32 IIIIIIlIII ,IlIlIIIllI ,IllIlllIIl;

   ALE_UBYTE *lIlIlIllll;

   ALE_INT32 lIlIlIllIl, lllIIlIIII;
   ALE_INT32 IIlIlllIlI, IIIIllIlll;
   ALE_INT32 lIIlIlllll;
   ALE_UBYTE *IllIIIlIII, *lIlIlIIIll;
   ALE_INT32 llIIlIIllI;
   ALE_INT32 lIlllIlIll;
   ALE_UBYTE lllIIllIll, lIIIllIIIl;

   lIlIlIllll = WInfo-> llIllIlIll;

   
   lIlIlIllIl =  ArphicRBMP_IsRowScanFormat (llIIIllIIl);
   lllIIlIIII = ArphicRBMP_IsByteAlignedFormat (llIIIllIIl);

   
   if ( !lIlIlIllIl )
    {
        lIlllllIIl= (Illlllllll+7)>>3;
        llIIlIIllI =  ((IllIlIlIIl+7)>>3 ) ;

        
        lllIlIlIIl=  (8-(Illlllllll%8))%8;   
        lIlllIlIll = 8 - lllIlIlIIl;

        IIIIllIlll = lIlllllIIl;
        if ( !lllIIlIIII && lllIlIlIIl > 0 )
          IIIIllIlll = lIlllllIIl-1;

        IlIlIIIllI = lllIllIIll - lIIIlIlIlI;
        IllIlllIIl = (Illlllllll+7)>>3;

        if ( (option == 2 || (IlIlIIIllI <= 0 && llIIlIIllI <= lIlllllIIl)) &&
    
             (lllIlIlIIl == 0 || lllIIlIIII))    
         {
           
           
         }
        else
         {
             if ( lIIIlIlIlI * lIlllllIIl > IlllIlIIIl )
               return -1;  

             llIlIlIIlI (lIlIlIllll, tFontBuf, lIIIlIlIlI * IIIIllIlll);

             
             if ( IIIIllIlll < lIlllllIIl)
              {
                 lIlIllIlll=0;  lllIIllIll = 0x01;

                 lIlIlIIIll = lIlIlIllll + IIIIllIlll * lIIIlIlIlI;
                 IllIIIlIII = ((ALE_UBYTE*)tFontBuf) + IIIIllIlll * lIIIlIlIlI;

                 for(lllllIIlIl= 0; lllllIIlIl < lIIIlIlIlI ;lllllIIlIl++, 
lIlIlIIIll ++)
                 {
                    *lIlIlIIIll = 0;
                    for(lIIllIllIl=0 ;lIIllIllIl < lIlllIlIll ;lIIllIllIl++)
                    {
                       if ( (*IllIIIlIII) &  lllIIllIll )
                          *lIlIlIIIll |=  (ALE_UBYTE) ( 1 << ( lIlIllIlll% 
lIlllIlIll) );

                       lIlIllIlll++;
                       lllIIllIll <<= 1;
                       if ( lllIIllIll == 0 )
                         IllIIIlIII ++, lllIIllIll = 0x01;
                    }
                 }
              }

            
            if ( lIIIlIlIlI >= lllIllIIll && IllIlllIIl >= llIIlIIllI )
              llIlIlIIlI (((ALE_UBYTE*)tFontBuf), lIlIlIllll, IllIlllIIl * 
lIIIlIlIlI);
            else
             {
                for(IIIIIIlIII=0, lIlIlIIIll = ((ALE_UBYTE*)tFontBuf), 
IllIIIlIII = lIlIlIllll;
                      IIIIIIlIII < IllIlllIIl;
                     IIIIIIlIII++, lIlIlIIIll += lllIllIIll, IllIIIlIII += 
lIIIlIlIlI)
                 {
                    llIlIlIIlI(lIlIlIIIll, IllIIIlIII, lIIIlIlIlI);
                    lIIIIIIIII(lIlIlIIIll + lIIIlIlIlI, 0,IlIlIIIllI);
                 }
                for ( IIIIIIlIII = IllIlllIIl, lIlIlIIIll = ((ALE_UBYTE*)
tFontBuf) + IIIIIIlIII * lllIllIIll;
                        IIIIIIlIII < llIIlIIllI;
                        IIIIIIlIII ++, lIlIlIIIll += lllIllIIll)
                    lIIIIIIIII (lIlIlIIIll, 0, lllIllIIll);
             }
         }

    } 

   else  
    {
           lIIlIlllll = (lIIIlIlIlI+7)>>3;
           IIlIlllIlI=  (lllIllIIll+7) >> 3;
           IlIlIIIllI= IIlIlllIlI - lIIlIlllll;  

           if( (option == 2 ||  (IlIlIIIllI <= 0 && IllIlIlIIl <= Illlllllll))  
&&
               (lllIIlIIII || lIIIlIlIlI % 8 == 0 ) )
           {
                
           }
           else  
           {
              
              if ( Illlllllll * lIIlIlllll > IlllIlIIIl)
                return -1;

              if ( lllIIlIIII || (lIIIlIlIlI & 7) == 0 )
                llIlIlIIlI (lIlIlIllll, ((ALE_UBYTE*)tFontBuf) , Illlllllll *
lIIlIlllll);
              else
               {
                 

                 lIIIIIIIII (lIlIlIllll, 0, Illlllllll *lIIlIlllll);
                 for ( IllIIIlIII = ((ALE_UBYTE*)tFontBuf) , lllIIllIll = 0x80, 
lIIllIllIl = 0; lIIllIllIl < Illlllllll; lIIllIllIl ++ )
                  for ( lIlIlIIIll = lIlIlIllll + lIIllIllIl * lIIlIlllll, 
lIIIllIIIl = 0x80,
                           lllllIIlIl = 0; lllllIIlIl < lIIIlIlIlI; lllllIIlIl 
++ )
                    {
                      if ( (*IllIIIlIII) & lllIIllIll )
                        (*lIlIlIIIll) |= lIIIllIIIl;

                       lllIIllIll >>= 1;
                       if ( lllIIllIll == 0 )
                         IllIIIlIII ++, lllIIllIll = 0x80;

                       lIIIllIIIl >>= 1;
                       if ( lIIIllIIIl == 0 )
                         lIlIlIIIll ++, lIIIllIIIl = 0x80;
                    }
               }

              
              lIlllllIIl = Illlllllll;

              for (IIIIIIlIII = 0, lIlIlIIIll = ((ALE_UBYTE*)tFontBuf), 
IllIIIlIII = lIlIlIllll;
                    IIIIIIlIII < lIlllllIIl;
                    IIIIIIlIII ++, lIlIlIIIll += IIlIlllIlI, IllIIIlIII += 
lIIlIlllll )
               {
                 llIlIlIIlI (lIlIlIIIll, IllIIIlIII, lIIlIlllll);
                 lIIIIIIIII (lIlIlIIIll + lIIlIlllll, 0, IlIlIIIllI);
               }
              for ( IIIIIIlIII = Illlllllll, lIlIlIIIll = ((ALE_UBYTE*)tFontBuf)
 + IIIIIIlIII * IIlIlllIlI;
                     IIIIIIlIII < IllIlIlIIl;
                     IIIIIIlIII ++, lIlIlIIIll += IIlIlllIlI )
                 lIIIIIIIII (lIlIlIIIll, 0, IIlIlllIlI);
           }

    } 

   return 0;
}








ALE_INT32 RbmpSetFontMore (struct FONTTYPEFACE ftf, ALE_INT16 index, char *
WorkBuf  )
{
   ALE_INT16 lIllllIIll ;

   lIllllIIll=RbmpQueryFontMore (ftf, index, WorkBuf  );

   if(lIllllIIll<0)
      return ERROR_NOFONT ;
   else
      return RbmpSetFontBySerial (lIllllIIll, WorkBuf);
}



ALE_INT32 RbmpSetFontBySerial (ALE_INT16 index, char *WorkBuf )
{
   IllIIIllII

   ALE_UINT32 IlIIIIIIII;


   if ( index < 0 || index >= WInfo-> IlIIlIIIIl )
      return ERROR_NOFONT;
   else
      WInfo-> IlIIIIllIl= index;

  
    IlIIIIIIII = WInfo-> IlIlIlIlII + 2 + (index * WInfo-> lIlllIIllI);

    lllllllllI (IlIIIIIIII+2, &(WInfo-> CodePage), 2);  cvUSHORT (WInfo-> 
CodePage);
    lllllllllI (IlIIIIIIII+4, &(WInfo-> lIlIlIIlII), 2);  cvUSHORT (WInfo-> 
lIlIlIIlII);
    lllllllllI (IlIIIIIIII+6, &(WInfo-> IIlllllllI), 2);  cvUSHORT (WInfo-> 
IIlllllllI);
    lllllllllI (IlIIIIIIII+8, &(WInfo-> lIIlIIllII), 2);  cvUSHORT (WInfo-> 
lIIlIIllII);
    lllllllllI (IlIIIIIIII+10, &(WInfo-> IIIlIllIIl), 2);  cvUSHORT (WInfo-> 
IIIlIllIIl);

    lllllllllI (IlIIIIIIII+12, &(WInfo-> lllllIIIlI), 4);  cvULONG (WInfo-> 
lllllIIIlI);
    lllllllllI (IlIIIIIIII+16, &(WInfo-> llIIIlIllI), 4);  cvULONG (WInfo-> 
llIIIlIllI);
    lllllllllI (IlIIIIIIII+20, &(WInfo-> IlIlIlIIlI), 4);  cvULONG (WInfo-> 
IlIlIlIIlI);
    lllllllllI (IlIIIIIIII+24, &(WInfo-> IIllIlIIII), 4);  cvULONG (WInfo-> 
IIllIlIIII);

    if ((IlIIIIIIII = WInfo-> lllllIIIlI) != 0 && IlIIIIIIII != 0xffffFFFF )
     {
       lllllllllI (IlIIIIIIII,  &(WInfo-> llIIIIIIIl) ,2);  cvUSHORT (WInfo-> 
llIIIIIIIl);
       lllllllllI (IlIIIIIIII+8 ,&(WInfo-> llllIIllll) ,4);  cvULONG (WInfo-> 
llllIIllll);
       lllllllllI (IlIIIIIIII+2 ,&(WInfo-> lIIllIlIlI) ,2);  cvUSHORT (WInfo-> 
lIIllIlIlI);
       lllllllllI (IlIIIIIIII+4 ,&(WInfo-> FHigBBOX) ,2);  cvUSHORT (WInfo-> 
FHigBBOX);
       lllllllllI (IlIIIIIIII+32 ,&(WInfo-> lIllIIIllI) ,2);  cvUSHORT (WInfo-> 
lIllIIIllI);
       lllllllllI (IlIIIIIIII+6 ,&(WInfo-> lIIIIIlllI) ,2);  cvUSHORT (WInfo-> 
lIIIIIlllI);
       lllllllllI (IlIIIIIIII+16 ,&(WInfo-> lIIIIllIIl) ,4);  cvULONG (WInfo-> 
lIIIIllIIl);
     }
    else
     {
       WInfo-> llIIIIIIIl = 0;
       WInfo-> llllIIllll = 0;
       WInfo-> lIIllIlIlI = 0;
       WInfo-> FHigBBOX = 0;
       WInfo-> lIllIIIllI = 0;
       WInfo-> lIIIIIlllI = 0;
       WInfo-> lIIIIllIIl = 0xFFFFffff;
     }

    if ((IlIIIIIIII = WInfo-> llIIIlIllI) != 0 && IlIIIIIIII != 0xffffFFFF )
     {
       lllllllllI (IlIIIIIIII,  &(WInfo-> lIIIllIIlI) ,2);  cvUSHORT (WInfo-> 
lIIIllIIlI);
       lllllllllI (IlIIIIIIII+8 ,&(WInfo-> lllIlIIlII) ,4);  cvULONG (WInfo-> 
lllIlIIlII);
       lllllllllI (IlIIIIIIII+2 ,&(WInfo-> llIIIlIIIl) ,2);  cvUSHORT (WInfo-> 
llIIIlIIIl);
       lllllllllI (IlIIIIIIII+4 ,&(WInfo-> lIlIlIlIlI) ,2);  cvUSHORT (WInfo-> 
lIlIlIlIlI);
       lllllllllI (IlIIIIIIII+32 ,&(WInfo-> lIlllIllll) ,2);  cvUSHORT (WInfo-> 
lIlllIllll);
       lllllllllI (IlIIIIIIII+6 ,&(WInfo-> llIlIlllII) ,2);  cvUSHORT (WInfo-> 
llIlIlllII);
       lllllllllI (IlIIIIIIII+16 ,&(WInfo-> lIllIlIlII) ,4);  cvULONG (WInfo-> 
lIllIlIlII);

       lllllllllI (IlIIIIIIII+20 ,&(WInfo-> llIIIlllII) ,2);  cvUSHORT (WInfo-> 
llIIIlllII);
       lllllllllI (IlIIIIIIII+22 ,&(WInfo-> IlIIIlIlIl) ,2);  cvUSHORT (WInfo-> 
IlIIIlIlIl);
     }
    else
     {
       WInfo-> lIIIllIIlI = 0;
       WInfo-> lllIlIIlII = 0;
       WInfo-> llIIIlIIIl = 0;
       WInfo-> lIlIlIlIlI = 0;
       WInfo-> lIlllIllll = 0;
       WInfo-> llIlIlllII = 0;
       WInfo-> lIllIlIlII = 0xFFFFffff;

       WInfo-> llIIIlllII = 0;
       WInfo-> IlIIIlIlIl = 0;
     }

  
    if (  ArphicRBMP_IsByteAlignedFormat (WInfo-> llIIIIIIIl) &&
          WInfo-> lIIllIlIlI >= WInfo-> lIlIlIIlII &&
          WInfo-> FHigBBOX >= WInfo-> IIlllllllI )
        WInfo-> lIlIllIIII = 1;
    else
        WInfo-> lIlIllIIII = 0;

    if (  ArphicRBMP_IsByteAlignedFormat (WInfo-> lIIIllIIlI) &&
          WInfo-> llIIIlIIIl >= WInfo-> llIIIlllII &&
          WInfo-> lIlIlIlIlI >= WInfo-> IlIIIlIlIl )
        WInfo-> lIIIlIIllI = 1;
    else
        WInfo-> lIIIlIIllI = 0;

    return (ALE_INT32) (WInfo-> llllIIllll);
}


     

void RbmpChangeGetFontFunction (ALE_INT16 (*NewGetFont)
                         (ALE_INT16 tcodetype, ALE_UINT16 charCod,
                           char *tFontBuf ,struct FONTMETRICS *fm0,
                           char *WorkBuf,
                           ALE_INT32 AFullCharWidth, ALE_INT32 AFullCharHeight,
                           ALE_INT32 AHalfCharWidth, ALE_INT32 AHalfCharHeight,
                           ALE_INT32 AFontSerial), char *WorkBuf)
 {
   IllIIIllII
   WInfo-> IllIIlIIII = NewGetFont;
 }


      

ALE_INT16 IlIIlIlIll (ALE_INT16 tcodetype, ALE_UINT16 charCod,
                                char *tFontBuf ,struct FONTMETRICS *fm0, char *
WorkBuf)
 {
   IllIIIllII

   if ( WInfo-> IllIIlIIII != NULL )
      return (*(WInfo-> IllIIlIIII))
           (tcodetype, charCod, tFontBuf , fm0, WorkBuf,
             WInfo-> lIlIlIIlII, WInfo-> IIlllllllI,
             WInfo-> llIIIlllII, WInfo-> IlIIIlIlIl, WInfo-> IlIIIIllIl);
   else
      return RbmpGetFont (tcodetype, charCod, tFontBuf , fm0, WorkBuf);

 }


ALE_UINT16 IlIllIIllI (ALE_INT16 tcodetype, ALE_UINT16 charCod, char *WorkBuf)
 {
    IllIIIllII

     if ( charCod <= IIIlIlIlIl && WInfo-> llIIIlIllI != 0xffffffff
          && tcodetype != 2 )
        return WInfo-> lIIIllIIlI;
     else
        return WInfo-> llIIIIIIIl;

 }

ALE_INT32 Rbmp_UsingProportionalFormat (ALE_INT16 tcodetype, ALE_UINT16 charCod,
 char *WorkBuf)
 {
    ALE_UINT16 lIllIllIlI;
    lIllIllIlI = IlIllIIllI (tcodetype, charCod, WorkBuf);
    return ArphicRBMP_IsProportionalFormat (lIllIllIlI);
 }
ALE_INT32 Rbmp_UsingRowScanFormat (ALE_INT16 tcodetype, ALE_UINT16 charCod, char
 *WorkBuf)
 {
    ALE_UINT16 lIllIllIlI;
    lIllIllIlI = IlIllIIllI (tcodetype, charCod, WorkBuf);
    return ArphicRBMP_IsRowScanFormat (lIllIllIlI);
 }
ALE_INT32 Rbmp_UsingColumnScanFormat (ALE_INT16 tcodetype, ALE_UINT16 charCod, 
char *WorkBuf)
 {
    ALE_UINT16 lIllIllIlI;
    lIllIllIlI = IlIllIIllI (tcodetype, charCod, WorkBuf);
    return ArphicRBMP_IsColumnScanFormat (lIllIllIlI);
 }
ALE_INT32 Rbmp_UsingFontWithExtendMetrics (ALE_INT16 tcodetype, ALE_UINT16 
charCod, char *WorkBuf)
 {
    ALE_UINT16 lIllIllIlI;
    lIllIllIlI = IlIllIIllI (tcodetype, charCod, WorkBuf);
    return ArphicRBMP_FormatHasExtendMetrics (lIllIllIlI);
 }







ALE_UINT16 ICode_seq2(ALE_UINT16 Bcode ,ALE_INT16 tcodePage)
{
  ALE_UINT16  IlIllllIIl,lIlllllIII;
  ALE_UINT16  lIllllIllI ,llIlIIlIII ;
   lIllllIllI=(ALE_UINT16)((Bcode&0xFF00)>>8)     ;
   llIlIIlIII=(ALE_UINT16)(Bcode&0x00FF) ;
   switch(tcodePage)
   {
     case 950 :  
          if(lIllllIllI>=0xA1 && lIllllIllI<=0xFE)
          {
             lIlllllIII=0;
             lIllllIllI= (ALE_UINT16) (lIllllIllI-0xA1);
          }
          else if(lIllllIllI>=0x8E && lIllllIllI<=0xA0)
          {
            lIlllllIII=14758;
            lIllllIllI= (ALE_UINT16) (lIllllIllI-0x8E);
          }
          else if(lIllllIllI>=0x81 && lIllllIllI<=0x8D)
          {
            lIlllllIII=17741;
            lIllllIllI= (ALE_UINT16) (lIllllIllI-0x81);
          }
          else
          {
            IlIllllIIl=0xffff;
            break;
          }
          if(llIlIIlIII>=0x40 && llIlIIlIII<=0x7E)
          {
            IlIllllIIl=  (ALE_UINT16) (lIlllllIII+(lIllllIllI)*157+(llIlIIlIII-
0x40));
          }
          else if(llIlIIlIII>=0xA1 && llIlIIlIII<=0xFE)
          {
            IlIllllIIl= (ALE_UINT16) (lIlllllIII+(lIllllIllI)*157+(llIlIIlIII-
0xA1)+63);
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
                  IlIllllIIl= (ALE_UINT16) (0+(lIllllIllI-0xA1)*94+(llIlIIlIII-
0xA1));
             else if((llIlIIlIII>=0x21)&&(llIlIIlIII<=0x7E))
                  IlIllllIIl=(ALE_UINT16) (8836+(lIllllIllI-0xA1)*94+(llIlIIlIII
-0x21));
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
                 IlIllllIIl=(ALE_UINT16) ((lIllllIllI-0x81)*188+(llIlIIlIII-0x40
));
             else if (llIlIIlIII>=0x80 && llIlIIlIII<=0xFC)
                     IlIllllIIl=(ALE_UINT16) ((lIllllIllI-0x81)*188+(llIlIIlIII-
0x80)+63);
                  else
                  {
                     IlIllllIIl=0xffff;
                     break;
                  }
          }
          else if(lIllllIllI>=0xE0 && lIllllIllI<=0xFC)
               {
                  if (llIlIIlIII>=0x40 && llIlIIlIII<=0x7E)
                      IlIllllIIl=(ALE_UINT16) (5828+(lIllllIllI-0xE0)*188+(
llIlIIlIII-0x40));
                  else if (llIlIIlIII>=0x80 && llIlIIlIII<=0xFC)
                           IlIllllIIl=(ALE_UINT16) (5828+(lIllllIllI-0xE0)*188+(
llIlIIlIII-0x80)+63);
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





ALE_UBYTE *llIlIlIIlI(void *dest ,void *src , ALE_INT32 len)
{
   ALE_INT32 IIIIIIlIII;

#ifndef  lIIIIIlIll
   

   ALE_UBYTE *lIlIlIIIII ,*IIlIIIIIIl;
   ALE_UINT32 *lllIlIIlIl ,*IIlIllIlII;
   ALE_INT32 IIIIIllIIl, lIlllIIlll;
   ALE_UINT32 IlIIIIlIIl, IIIlllIlIl;

   if ( len >= 4 )
     lIlllIIlll = len / 4, IIIIIllIIl = len % 4;
   else
     IIIIIllIIl = len, lIlllIIlll = 0;

   lIlIlIIIII = (ALE_UBYTE*) dest;
   IIlIIIIIIl = (ALE_UBYTE*) src;

   
   IlIIIIlIIl = (ALE_UINT32) dest;
   IIIlllIlIl = (ALE_UINT32) src;
   if ( IlIIIIlIIl % 4 || IIIlllIlIl % 4 )
     IIIIIllIIl = len, lIlllIIlll = 0;

   if ( lIlllIIlll > 0 )
    {
      lllIlIIlIl = (ALE_UINT32*) dest;
      IIlIllIlII = (ALE_UINT32*) src;
      for ( IIIIIIlIII = 0; IIIIIIlIII < lIlllIIlll; IIIIIIlIII ++, lllIlIIlIl 
++, IIlIllIlII ++ )
        *lllIlIIlIl = *IIlIllIlII;
      lIlIlIIIII += lIlllIIlll * 4, IIlIIIIIIl += lIlllIIlll * 4;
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


ALE_UBYTE *lIIIIIIIII(void *ss ,ALE_UBYTE IIIlIlllll ,ALE_INT32 len)
{
   

#ifndef  lIIIIIlIll
   register ALE_INT32 IIIIIIlIII;
   register ALE_UBYTE *p;
   register ALE_UINT32 *IlIllIllIl;
   ALE_INT32 lIlllIIlll, IIIIIllIIl;
   ALE_UINT32 IlIIIIlIIl;
   ALE_UINT32 IlIIIIlIll;


   
   IlIIIIlIIl  = (ALE_UINT32) ss;

   if ( IIIlIlllll != 0 || len < 4 || IlIIIIlIIl % 4 )
    {
     for(IIIIIIlIII=0, p = (ALE_UBYTE*) ss ;IIIIIIlIII<len  ;IIIIIIlIII++, p ++ 
)
      *p = IIIlIlllll;
    }
   else
    {
      lIlllIIlll = len /4;
      IIIIIllIIl = len %4;
      IlIIIIlIll = IIIlIlllll;  IlIIIIlIll <<= 24;
      IlIIIIlIll |= IIIlIlllll; IlIIIIlIll <<=16;
      IlIIIIlIll |= IIIlIlllll; IlIIIIlIll <<= 8;
      IlIIIIlIll |= IIIlIlllll;
      for  (IIIIIIlIII = 0, IlIllIllIl = (ALE_UINT32*) ss; IIIIIIlIII < 
lIlllIIlll; IIIIIIlIII ++, IlIllIllIl ++ )
        *IlIllIllIl = IlIIIIlIll;
      for  (IIIIIIlIII = 0, p = ((ALE_UBYTE*)ss) + lIlllIIlll*4; IIIIIIlIII < 
IIIIIllIIl; IIIIIIlIII ++, p ++ )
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



#ifndef __RBMP_NO_LAYOUTENGINE__



#define FONT_PREPARE_WORKBUFFER  struct lIIIIlIllI *WInfo = (struct lIIIIlIllI*)\
 GetFontDriverWorkBuffer (WorkBuf);



         void RBMPMetricsToALE (struct FONTMETRICS *rfm, AleFontMetrics *afm)
          {
             if ( rfm == NULL || afm == NULL )
               return;

             afm-> outBufWidth= rfm-> outBufWidth;
             afm-> outBufHeight = rfm-> outBufHeight;
             afm-> Ascender = rfm-> Ascender;
             afm-> OriginX = rfm-> OriginX;
             afm-> horiAdvance = rfm-> horiAdvance;
             afm-> Extend1 = rfm-> Extend1;
             afm-> Extend2 = rfm-> Extend2;
          }

         
         void ALEMetricsToRBMP (AleFontMetrics *afm, struct FONTMETRICS *rfm)
          {
             if ( rfm == NULL || afm == NULL )
               return;

             rfm-> outBufWidth= afm-> outBufWidth;
             rfm-> outBufHeight = afm-> outBufHeight;
             rfm-> Ascender = afm-> Ascender;
             rfm-> OriginX = (ALE_CHAR) afm-> OriginX;
             rfm-> horiAdvance = afm-> horiAdvance;
             rfm-> Extend1 = (ALE_CHAR) afm-> Extend1;
             rfm-> Extend2 = (ALE_CHAR) afm-> Extend2;
          }


ALE_INT32 lllllllIlI (ALE_UINT16 ucode, char *WorkBuf)
 {
   FONT_PREPARE_WORKBUFFER
   return getGlyIdxU(ucode, WInfo-> IlIlIlIIlI, (char*) WInfo );
 }

ALE_INT16 lIllIllIIl (ALE_INT16 tcodetype, ALE_UINT16 charCod,
                                char *tFontBuf, AleFontMetrics *fm0, char *
WorkBuf)
 {
   FONT_PREPARE_WORKBUFFER

   struct FONTMETRICS rfm;
   ALE_INT16 IIIIIIIIlI;

   IIIIIIIIlI =  IlIIlIlIll (tcodetype, charCod,
                                tFontBuf ,  &rfm, (char*) WInfo);
   RBMPMetricsToALE (&rfm, fm0);

   return IIIIIIIIlI;
 }


void lIllIlllll (ALE_INT16 ABufferRowByteTotal,
                           ALE_INT16 ABufferColumnByteTotal, ALE_INT32 *x, 
ALE_INT32 *y, char *WorkBuf)
 {
   FONT_PREPARE_WORKBUFFER
   ALE_INT32 IIIIlllIll;

   IIIIlllIll = ArphicRBMP_IsRowScanFormat (WInfo-> llIIIIIIIl);

      if ( IIIIlllIll )
        *x = ABufferRowByteTotal * 8, *y =  ABufferColumnByteTotal;
      else
        *x = ABufferRowByteTotal, *y =  ABufferColumnByteTotal * 8;
 }

ALE_INT32 IlllIIIIIl (char *WorkBuf)
 {
   FONT_PREPARE_WORKBUFFER
   return WInfo-> lIIllIlIlI;
 }

ALE_INT32 lIlllIlllI (char *WorkBuf)
 {
   FONT_PREPARE_WORKBUFFER
   return WInfo-> FHigBBOX;
 }

ALE_UBYTE* IlIIIIIlll (char *WorkBuf)
 {
   FONT_PREPARE_WORKBUFFER

   ALE_INT32 IlIIIllIIl;
   if ( ArphicRBMP_IsRowScanFormat (WInfo-> llIIIIIIIl) )
     IlIIIllIIl = (WInfo-> lIIllIlIlI + 7) / 8 * WInfo-> FHigBBOX;
   else
     IlIIIllIIl = (WInfo-> FHigBBOX + 7) / 8 * WInfo-> lIIllIlIlI;

   if ( (unsigned) IlIIIllIIl <= sizeof ( WInfo-> lIllllIIII))
     return WInfo-> lIllllIIII;
   else
     return NULL;
 }

ALE_INT32 IllIIlllll (ALE_UINT16 ucode, char *WorkBuf)
 {
   FONT_PREPARE_WORKBUFFER

   ALE_INT32 lIllllIIll;
   ALE_UINT32 IlIlllIIIl;
   ALE_CHAR lIIlIIlIII;

   lIllllIIll = getGlyIdxU(ucode, WInfo-> IlIlIlIIlI, (char*) WInfo );
   if ( lIllllIIll < 0 ) 
     return 0;

   IlIlllIIIl = WInfo-> lIIIIllIIl + (lIllllIIll * WInfo-> lIIIIIlllI);
   (*(WInfo-> RbmpGetDataProc))(WInfo-> RbmpGetDataProcInstance, IlIlllIIIl + 2,
 &lIIlIIlIII, 1);
   return (ALE_INT32) lIIlIIlIII;
 }



ALE_INT32 llIllIIIIl (char *tFontBuf, ALE_INT16 ABufferRowByteTotal, ALE_INT16 
ABufferColumnByteTotal,
                                 ALE_INT16 tcodetype, ALE_UINT16 charCod,
                                 char *tCharFontBuf, AleFontMetrics *charfm,
                                 ALE_INT32 xstart, ALE_INT32 ystart, ALE_INT32 
xlimit, ALE_INT32 ylimit,
                                 ALE_INT32 need_or, ALE_INT32 rightcut, char *
WorkBuf)
 {
   FONT_PREPARE_WORKBUFFER

   ALE_INT32 IllllIlIll, IlIIlIIIII, IllllIlllI, llIlIllIII;
   ALE_INT32 IIIIlIllIl, IllIllIllI, llIlllIIlII;
   ALE_UBYTE *p, *llllIIlllI;
   ALE_UBYTE IIIlIlIIll, lIIllIlIIl, llllIIIIll;
   ALE_INT32 y, x, lIIIIIlIIl;
   ALE_INT32 IIIIIIIIlI = 1;
   ALE_INT32 lIIlIIIIIl, IlllIIllIl, IlIlllllIIl;

   if ( tCharFontBuf == NULL )
     return 0;

   if ( xstart >= xlimit )
     return 0; 

       
    if ( ArphicRBMP_IsRowScanFormat (WInfo-> llIIIIIIIl) )
     {
       IllllIlIll = (charfm-> outBufWidth + 7) / 8;
       IllllIlllI = IllllIlIll;
       IllIllIllI = xstart % 8;
       IIIIlIllIl = 8 - IllIllIllI;
       lIIllIlIIl = (ALE_UBYTE) (0xff >> IIIIlIllIl);

       llIlIllIII = (xstart + charfm-> outBufWidth - 1) / 8;
       llIlllIIlII = 0;
       if ( llIlIllIII >= ABufferRowByteTotal )  
         llIlIllIII = ABufferRowByteTotal - 1, llIlllIIlII = 1;
       llIlIllIII -= xstart / 8;

       lIIIIIlIIl = charfm-> outBufHeight;
       if ( lIIIIIlIIl + ystart > ylimit  )
         lIIIIIlIIl = ylimit - ystart;

           if ( !llIlllIIlII )
            {
                if ( IIIIlIllIl != 8 )
                 {
                    for ( y = 0; y < lIIIIIlIIl; y ++ )
                     {
                         p = (ALE_UBYTE*) (tCharFontBuf + IllllIlIll * y);
                         llllIIlllI = (ALE_UBYTE*) (tFontBuf + 
ABufferRowByteTotal * (y + ystart) + xstart / 8);
                          for ( x = 0; x < IllllIlllI; x ++, p ++, llllIIlllI ++
 )
                             if ( (IIIlIlIIll = *p) != 0 )  
                              {
                                *llllIIlllI |= (ALE_UBYTE) (IIIlIlIIll >> 
IllIllIllI);

                                 

                                 if ((llllIIIIll = (ALE_UBYTE) ((IIIlIlIIll & 
lIIllIlIIl) << IIIIlIllIl)) != 0 )
                                    llllIIlllI [1] |= llllIIIIll;
                              }
                     }
                 }
                else
                 {
                   if ( need_or )
                      for ( y = 0; y < lIIIIIlIIl; y ++ )
                       {
                          p = (ALE_UBYTE*) (tCharFontBuf + IllllIlIll * y);
                          llllIIlllI = (ALE_UBYTE*) (tFontBuf + 
ABufferRowByteTotal * (y + ystart) + xstart / 8);
                          for ( x = 0; x < IllllIlllI; x ++, p ++, llllIIlllI ++
 )
                             *llllIIlllI |= *p;
                       }
                   else
                      for ( y = 0; y < lIIIIIlIIl; y ++ )
                       {
                          p = (ALE_UBYTE*) (tCharFontBuf + IllllIlIll * y);
                          llllIIlllI = (ALE_UBYTE*) (tFontBuf + 
ABufferRowByteTotal * (y + ystart) + xstart / 8);
                          for ( x = 0; x < IllllIlllI; x ++, p ++, llllIIlllI ++
 )
                            *llllIIlllI = *p;
                       }
                 }
            }  
           else 
            {
                for ( y = 0; y < lIIIIIlIIl; y ++ )
                 {
                    p = (ALE_UBYTE*) (tCharFontBuf + IllllIlIll * y);
                    llllIIlllI = (ALE_UBYTE*) (tFontBuf + ABufferRowByteTotal * 
(y + ystart) + xstart / 8);
                    for ( x = 0; x < IllllIlllI; x ++, p ++, llllIIlllI ++ )
                       if ( (IIIlIlIIll = *p) != 0 )  
                        {
                           llllIIIIll = (ALE_UBYTE) (IIIlIlIIll >> IllIllIllI);

                           if ( x <= llIlIllIII )
                            *llllIIlllI |= llllIIIIll;
                           else
                            {
                               if ( IIIIIIIIlI == 1 && llllIIIIll )
                                   IIIIIIIIlI = -1;  
                               if ( IIIIIIIIlI == -1 ) 
                                 break;
                            }

                           
                           if ((llllIIIIll = (ALE_UBYTE) ((IIIlIlIIll & 
lIIllIlIIl) << IIIIlIllIl)) != 0 )
                            {
                              if ( x + 1 <= llIlIllIII )
                                llllIIlllI [1] |= llllIIIIll;
                              else
                               {
                                 if ( IIIIIIIIlI == 1 )
                                   IIIIIIIIlI = -1; 
                                 break;
                               }
                            }
                        } 
                 }
            }  

     }  
    else  
     {
       IlIIlIIIII = (charfm-> outBufHeight + 7) / 8;
       IllllIlllI = charfm-> outBufWidth;

       llIlIllIII = IllllIlllI;
       if ( xstart + llIlIllIII > xlimit )
         llIlIllIII = xlimit - xstart;

       lIIlIIIIIl = ystart / 8;
       IlllIIllIl = ystart % 8;
       IlIlllllIIl = 8 - IlllIIllIl;

       lIIIIIlIIl = IlIIlIIIII;
       if ( lIIIIIlIIl + lIIlIIIIIl > ABufferColumnByteTotal )
           lIIIIIlIIl = ABufferColumnByteTotal - lIIlIIIIIl;

       if ( need_or || IlllIIllIl )
        {
              if ( !IlllIIllIl )
               {
                 for ( y = 0; y < lIIIIIlIIl; y ++ )
                  {
                     p = (ALE_UBYTE*) (tCharFontBuf + charfm-> outBufWidth * y);
                     llllIIlllI = (ALE_UBYTE*) (tFontBuf + ABufferRowByteTotal *
 (y + lIIlIIIIIl) + xstart);
                     for ( x = 0; x < llIlIllIII; x ++, p ++, llllIIlllI ++ )
                        *llllIIlllI |= *p;
                  }
               }
              else
               {
                 for ( y = 0; y < lIIIIIlIIl; y ++ )
                  {
                     p = (ALE_UBYTE*) (tCharFontBuf + charfm-> outBufWidth * y);
                     llllIIlllI = (ALE_UBYTE*) (tFontBuf + ABufferRowByteTotal *
 (y + lIIlIIIIIl) + xstart);

                     for ( x = 0; x < llIlIllIII; x ++, p ++, llllIIlllI ++)
                        *llllIIlllI |= (ALE_UBYTE) ((*p) << IlllIIllIl);

                     if ( lIIlIIIIIl + y + 1 < ABufferColumnByteTotal )
                      {
                        p -= llIlIllIII;
                        llllIIlllI += ABufferRowByteTotal - llIlIllIII;
                        for ( x = 0; x < llIlIllIII; x ++, p ++, llllIIlllI ++ )
                           *llllIIlllI |= (ALE_UBYTE) ((*p) >> IlIlllllIIl);
                      }
                  }
               }
        }
       else
          for ( y = 0; y < lIIIIIlIIl; y ++ )
           {
              p = (ALE_UBYTE*) (tCharFontBuf + charfm-> outBufWidth * y);
              llllIIlllI = (ALE_UBYTE*) (tFontBuf + ABufferRowByteTotal * (y + 
lIIlIIIIIl) + xstart);
                 for ( x = 0; x < llIlIllIII; x ++, p ++, llllIIlllI ++ )
                    *llllIIlllI = *p;
           }

       
       if ( llIlIllIII < IllllIlllI )
        {
          for ( y = 0; IIIIIIIIlI == 1 && y < ABufferColumnByteTotal && y < 
IlIIlIIIII; y ++ )
             for ( x = llIlIllIII,
                    p = (ALE_UBYTE*) (tCharFontBuf + charfm-> outBufWidth * y + 
x);
                    IIIIIIIIlI == 1 && x < IllllIlllI; x ++, p ++ )
                 if ( *p )
                   {
                     IIIIIIIIlI = -1;
                     break;
                   }
        }
     }  

     return IIIIIIIIlI;

 }









#ifdef IllllIlIlIl

 #include "rbmpknpr.h"

#else   

 ALE_INT32 RBMP_AlePrepareKernPairTable (char *WorkBuf)
  {
    return 0;  
  }

 ALE_INT32 RBMP_AleCheckKernPair (ALE_UINT16 PrevChar, ALE_UINT16 CurrChar, char
 *WorkBuf)
  {
    return 0;
  }
#endif

ALE_INT32 IIIIIlIIlIl (ALE_INT32 AType, ALE_INT32 APara, char *WorkBuf)
 {
   switch (AType)
    {
      case ALE_DRVINFO_SUPPORT_HORIADV_CLIP:
             return 1;
      case ALE_DRVINFO_SUPPORT_PARTIAL_CHAR:
             return 1;
      case ALE_DRVINFO_DEFAULT_RIGHTCLIP_MODE:
             return ALE_RIGHTCLIP_DISPLAYALL;
      case ALE_DRVINFO_ZEROADV_LOOSECLIP:
             return 0;
    }
   return 0;
 }


AleFontDriverInterface *RbmpGetAleInterface (void)
 {
   static AleFontDriverInterface llIIIIIlll;

   lIIIIIIIII (&llIIIIIlll, 0, sizeof (llIIIIIlll));

   llIIIIIlll. AleGetGlyphIndex = lllllllIlI;
   llIIIIIlll. AleGetFont  = lIllIllIIl;
   llIIIIIlll. AleCalculateBufferSizeInPixel = lIllIlllll;
   llIIIIIlll. AleGetFontWidthBBox = IlllIIIIIl;
   llIIIIIlll. AleGetFontHeightBBox = lIlllIlllI;
   llIIIIIlll. AleGetCharFontCache = IlIIIIIlll;
   llIIIIIlll. AleGetFontMetricsExt1 = IllIIlllll;
   llIIIIIlll. AleDrawCharOnBuffer = llIllIIIIl;
   llIIIIIlll. AlePrepareKernPairTable = RBMP_AlePrepareKernPairTable;
   llIIIIIlll. AleCheckKernPair = RBMP_AleCheckKernPair;
   llIIIIIlll. AleQueryDriverInfo = IIIIIlIIlIl;

   return &llIIIIIlll;
 }



   #define  llllIlIIlI  ((char*) (WInfo-> llllllIlII))
   ALE_INT16 RbmpGetStringFont (ALE_INT16 tcodetype, ALE_UINT16 *AString,
                                char *tFontBuf,
                                ALE_INT16 ABufferRowByteTotal, ALE_INT16 
ABufferColumnByteTotal,
                                struct FONTMETRICS *fm0,
                                char *tCharFontBuf,  ALE_INT32 ACharSpace,
                                ALE_UINT16 *ACharPosition,
                                char *WorkBuf)
       {
         IllIIIllII

         AleFontMetrics afm;
         ALE_INT16 IIIIIIIIlI;
         AleGetStringFontInfo lIlIIlIIll;

         RBMPMetricsToALE (fm0, &afm);

           lIIIIIIIII (&lIlIIlIIll, 0, sizeof (lIlIIlIIll));
           lIlIIlIIll. CodeType = tcodetype;
           lIlIIlIIll. String = AString;
           lIlIIlIIll. FontBuffer = tFontBuf;
           lIlIIlIIll. BufferRowByteTotal = ABufferRowByteTotal;
           lIlIIlIIll. BufferColumnByteTotal = ABufferColumnByteTotal;
           lIlIIlIIll. FontMetrics = &afm;
           lIlIIlIIll. CharFontBuffer = tCharFontBuf;
           lIlIIlIIll. CharSpace = (ALE_INT16) ACharSpace;
           lIlIIlIIll. CharPosition = ACharPosition;
           lIlIIlIIll. DoNotClearBuffer = 0;
           lIlIIlIIll. StartX = 0;
           lIlIIlIIll. StartY = 0;

         IIIIIIIIlI =  AleGetStringFont (&lIlIIlIIll, llllIlIIlI);
         ALEMetricsToRBMP (&afm, fm0);

         return IIIIIIIIlI;
       }


     ALE_INT32 RbmpLastOutputStringClipped (char *WorkBuf)
      {
         IllIIIllII
         return  AleLastOutputStringClipped (llllIlIIlI);
      }

   
   ALE_INT16 RbmpSetTextDirection (ALE_INT16 type, char *WorkBuf)
     {
        IllIIIllII
        return  AleSetTextDirection (type, llllIlIIlI);
     }

   ALE_UINT16 *RbmpGetLastBiDiReorderBuffer (char *WorkBuf)
     {
       IllIIIllII
       return AleGetLastBiDiReorderBuffer (llllIlIIlI);
     }

   void RbmpSetBiDiReorderBuffer (ALE_UINT16 *ABuffer, ALE_INT32 ABufferSize, 
char *WorkBuf)
    {
       IllIIIllII
       AleSetBiDiReorderBuffer (ABuffer, ABufferSize, llllIlIIlI);
    }

   ALE_INT32 RbmpGetCharIndex (ALE_INT32 x, ALE_UINT16 *ALastCharPosition, char 
*WorkBuf)
    {
      IllIIIllII
      return  AleGetCharIndex (x, ALastCharPosition, llllIlIIlI);
    }

   ALE_INT32 RbmpGetDisplayOrder (ALE_INT32 index, char *WorkBuf)
    {
      IllIIIllII
      return  AleGetDisplayOrder (index, llllIlIIlI);
    }

   ALE_INT32 RbmpGetDisplayDirection (ALE_INT32 index, char *WorkBuf)
    {
      IllIIIllII
      return AleGetDisplayDirection (index, llllIlIIlI);
    }

   ALE_INT32 RbmpGetDisplayLeft  (ALE_INT32 index, ALE_UINT16 *ALastCharPosition
, char *WorkBuf)
    {
       IllIIIllII
       return AleGetDisplayLeft  (index, ALastCharPosition, llllIlIIlI);
    }

   ALE_INT32 RbmpGetDisplayRight  (ALE_INT32 index, ALE_UINT16 *
ALastCharPosition, char *WorkBuf)
    {
       IllIIIllII
       return AleGetDisplayRight  (index, ALastCharPosition, llllIlIIlI);
    }

   ALE_INT32 RbmpGetCursorPrevIndex (ALE_INT32 index, ALE_UINT16 *
ALastCharPosition, char *WorkBuf)
    {
      IllIIIllII
      return AleGetCursorPrevIndex (index, ALastCharPosition, llllIlIIlI);
    }

   ALE_INT32 RbmpGetCursorNextIndex (ALE_INT32 index, ALE_UINT16 *
ALastCharPosition, char *WorkBuf)
    {
       IllIIIllII
       return AleGetCursorNextIndex (index, ALastCharPosition, llllIlIIlI);
    }

    ALE_INT16 RbmpSetTab (ALE_UINT16 tabval, char *WorkBuf)
     {
       IllIIIllII
       return AleSetTab (tabval, llllIlIIlI);
     }

    ALE_UINT16 *RbmpBiDiReOrder
                  (ALE_UINT16 *AString, ALE_UINT16 *ABuffer,
                   ALE_INT32 ABaseLevel,  
                   ALE_INT32 AMaxStringLength, char *WorkBuf)
      {
        #ifdef  __ARPHIC_BIDI_SUPPORT__
        IllIIIllII
        return AleBiDiReOrder
                  (AString, ABuffer,
                   ABaseLevel,  
                   0,
                   AMaxStringLength, llllIlIIlI);
        #else
        return AString;
        #endif
      }

    ALE_UINT16 *RbmpBiDiReOrder2
                  (ALE_UINT16 *AString, ALE_UINT16 *ABuffer,
                   ALE_INT32 ABaseLevel,  
                   ALE_INT32 AMaxStringLength, char *WorkBuf)
      {
        #ifdef  __ARPHIC_BIDI_SUPPORT__
        IllIIIllII
        return AleBiDiReOrder2
                  (AString, ABuffer,
                   ABaseLevel,  
                   AMaxStringLength, llllIlIIlI);
        #else
        return AString;
        #endif
      }

    char *RbmpGetAleWorkBuffer (char *WorkBuf)
     {
        IllIIIllII
        return llllIlIIlI;
     }

    void RbmpSetAleWorkBuffer (char *AleWorkBuf, char *WorkBuf)
     {
        IllIIIllII
        WInfo-> llllllIlII = (struct AleWorkInfoType  *) AleWorkBuf;
     }


#endif  



















    


#ifdef lllIllIIlII


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


               
               char IIIllIIIlI [2048];

               #ifdef __cplusplus
               extern "C"
                {
               #endif

                 void RbmpGetDataProc (void *RbmpInstance, ALE_UINT32 rbmOffs ,
void *dataBuf ,ALE_UINT16 dataLen)
                  {
                       fseek((FILE*) RbmpInstance, rbmOffs ,SEEK_SET);
                       fread(dataBuf , 1, dataLen, (FILE*) RbmpInstance);
                  }

               #ifdef __cplusplus
                };
               #endif


               
               #define IIIlIllllI 70
               #define IlIlIllIlI  20
               ALE_UBYTE FontBuffer [IIIlIllllI*IlIlIllIlI];


               
               char IlIIllIIIl [IlIlIllIlI][IIIlIllllI];
               char IllIllllll [IlIlIllIlI][IIIlIllllI];

               void llIIlllllI (struct FONTMETRICS *lIlIIIIllI, ALE_UBYTE *
lIlIIlIIII,
                                       ALE_INT32 IllIlIlllI)
                {
                  ALE_INT16 lIIlIIIlll, lIlllIlIIl;
                  ALE_INT16 lIIIllllll;
                  ALE_UBYTE *IllIIllllI;
                  ALE_UBYTE IlIlllIIlI;
                  ALE_INT16 x, y, IlIIIIlllI, IllllllIII;

                   IlIIIIlllI = lIlIIIIllI-> outBufWidth;
                   IllllllIII = lIlIIIIllI-> outBufHeight;

                   if ( IlIIIIlllI > IIIlIllllI )
                     IlIIIIlllI = IIIlIllllI;
                   if ( IllllllIII > IlIlIllIlI )
                     IllllllIII = IlIlIllIlI;

                   for ( y = 0; y < IlIlIllIlI; y ++ )
                     for ( x = 0; x < IIIlIllllI; x ++ )
                       {
                         IlIIllIIIl [y][x] = 0;
                         IllIllllll [y][x] = 0;
                       }


                   
                    for ( lIIlIIIlll = 0; lIIlIIIlll < IllllllIII; lIIlIIIlll ++
 )
                      for ( lIlllIlIIl = 0, lIIIllllll = 0, IlIlllIIlI = 0x80, 
IllIIllllI = lIlIIlIIII + lIIlIIIlll * IllIlIlllI;
                              lIlllIlIIl < IlIIIIlllI; lIlllIlIIl ++ )
                        {
                          if ( IllIIllllI [lIIIllllll] & IlIlllIIlI )
                             IllIllllll [lIIlIIIlll][lIlllIlIIl] = 1;  
                          IlIlllIIlI >>= 1;
                          if ( !IlIlllIIlI )
                            IlIlllIIlI = 0x80, lIIIllllll ++;
                        }

                   
                   llIlllIllI ("-------Row Scan Result--------------\r\n");
                   for ( y = 0; y < IllllllIII; y ++ )
                    {
                      llIlllIllI ("        ");
                      for ( x = 0; x < IlIIIIlllI; x ++ )
                        if (IllIllllll [y][x])
                          llIlllIllI ("#");
                        else
                          llIlllIllI (".");
                      llIlllIllI ("\r\n");
                    }

                   llIlllIllI (
"Ascender:%d  OriginX:%d  Horizontal Advance: %d\r\n", (ALE_INT32)lIlIIIIllI-> 
Ascender,(ALE_INT32)lIlIIIIllI-> OriginX,(ALE_INT32)lIlIIIIllI-> horiAdvance);


                }


               void IIllllIIll (struct FONTMETRICS *lIlIIIIllI, ALE_UBYTE *
lIlIIlIIII,
                                       ALE_INT32 IllIlIlllI)
                {
                  ALE_INT16 lIIlIIIlll, lIlllIlIIl, count, IllllllllI, 
llIIIlIlIl;
                  ALE_INT16 x, y, IlIIIIlllI, IllllllIII;

                   IlIIIIlllI = lIlIIIIllI-> outBufWidth;
                   IllllllIII = lIlIIIIllI-> outBufHeight;

                   if ( IlIIIIlllI > IIIlIllllI )
                     IlIIIIlllI = IIIlIllllI;
                   if ( IllllllIII > IlIlIllIlI )
                     IllllllIII = IlIlIllIlI;

                   for ( y = 0; y < IlIlIllIlI; y ++ )
                     for ( x = 0; x < IIIlIllllI; x ++ )
                       {
                         IlIIllIIIl [y][x] = 0;
                         IllIllllll [y][x] = 0;
                       }

                   
                    count = 0, llIIIlIlIl = 0;
                    for(lIIlIIIlll=0; lIIlIIIlll<((IllllllIII+7)>>3); lIIlIIIlll
++)
                     {
                       for(lIlllIlIIl=0,IllllllllI=7, llIIIlIlIl = (ALE_INT16) (
IllIlIlllI * lIIlIIIlll); count<IlIIIIlllI; lIlllIlIIl++)
                       {
                         if((*(lIlIIlIIII+llIIIlIlIl)>>IllllllllI)&0x01)
                            IlIIllIIIl [((lIIlIIIlll<<3)+(7-lIlllIlIIl))][count]
 = 1;   

                         IllllllllI--;
                         if(IllllllllI<0)
                         {
                            IllllllllI=7;
                            count++;
                            llIIIlIlIl++;
                            lIlllIlIIl=-1;
                         }
                       }
                       count=0;
                     }


                   
                   llIlllIllI ("-------Column Scan Result--------------\r\n");
                   for ( y = 0; y < IllllllIII; y ++ )
                    {
                      llIlllIllI ("        ");
                      for ( x = 0; x < IlIIIIlllI; x ++ )
                        if (IlIIllIIIl [y][x])
                          llIlllIllI ("#");
                        else
                          llIlllIllI (".");
                      llIlllIllI ("\r\n");
                    }


                   llIlllIllI (
"Ascender:%d  OriginX:%d  Horizontal Advance: %d\r\n", (ALE_INT32)lIlIIIIllI-> 
Ascender,(ALE_INT32)lIlIIIIllI-> OriginX,(ALE_INT32)lIlIIIIllI-> horiAdvance);


                }




int main (int IlIlIIIIll, char **IlIIlIllII)
 {
   struct FONTTYPEFACE IIIIIlIlIl;
   int IIIIIIIIlI;
   char line [200];
   char lIIlIlIIII [80];
   static ALE_UINT16 lIlIIllIIl  [80];
   static ALE_UINT16 llllllllIl [80];

#ifdef __ARPHIC_BITMAPAPI_ARABIC__
   static ALE_UINT16 lllllIlllI [80*3];
   ALE_UINT16 *IIlIlllIll;
#endif

   ALE_UINT32 IlIIllIIll;
   ALE_INT16 count;
   int IIIIIlIlll, lIIlIIIlll;
   struct FONTMETRICS lIlIIIIllI;

   struct  FONTTYPEFACE ftf0;
   ALE_UINT16 FullFontFormat, HalfFontFormat;
   FILE *fp;

   if ( IlIlIIIIll < 2 )
    {
      llIlllIllI (
"%s [font file] [code page] [width] [height] [index (0~, optional)]", IlIIlIllII
 [0]);
      return 0;
    }

  
   if ((fp = llIIIIIIlIl (IlIIlIllII [1], "rb")) == NULL )
    {
      llIlllIllI ("Cannot open font file.");
      return 1;
    }

   
   if ( (IIIIIIIIlI = RbmpReset (IIIllIIIlI, sizeof (IIIllIIIlI), (void*) fp, 
RbmpGetDataProc )) < 0 )
    {
      switch (IIIIIIIIlI)
       {
         case ERROR_WORKBUFFER:
            llIlllIllI ("API Reset Error, check WorkArea Size");
            break;
         case ERROR_WRONGHEADER:
            llIlllIllI ("Data File Error (Header magic number mismatch)");
            break;
         case ERROR_ENDIANMISMATCH:
            llIlllIllI (
"Little/Big Endian setting in compiling time is error\r\n");
            llIlllIllI (
"Please check apidef.h to see whether #define  RBMP_LITTLE_ENDIAN\r\n");
            llIlllIllI (
"  is set (if you are running on Little Endian CPU, such as Intel)\r\n");
            llIlllIllI (
"  or clearred (if you are running on Big Endian CPU, such as Motorola)\r\n");
            break;
         case ERROR_DATATYPE:
            llIlllIllI (
"Data type (char, ALE_INT16, int, ALE_INT32) of C compiler does not match Arphic's setting"
);
            llIlllIllI ("Please change compiler setting or contact Arphic.");
            break;
         default:
            llIlllIllI ("Rbmp API initialize error (code %d)\r\n", IIIIIIIIlI);
            break;
       }
      return 1;
    }

#ifdef __ARPHIC_BITMAPAPI_ARABIC__
   
   RbmpSetTextDirection (1, IIIllIIIlI);
   RbmpSetBiDiReorderBuffer (lllllIlllI, sizeof (lllllIlllI), IIIllIIIlI);
#endif


   
   count = RbmpGetFTypeface (-999 ,&ftf0  , IIIllIIIlI); 
   for ( lIIlIIIlll = 0; lIIlIIIlll < count; lIIlIIIlll ++ )
    {
      RbmpGetFTypeface ((ALE_INT16)lIIlIIIlll ,&ftf0  , IIIllIIIlI);
      llIlllIllI ("Font %2d: Code Page %4d, Size %dx%d", lIIlIIIlll + 1,
               ftf0.CodePage, ftf0.FontWidth, ftf0.FontHeight);

      RbmpGetFFormat ((ALE_INT16)lIIlIIIlll, &FullFontFormat, &HalfFontFormat  ,
 IIIllIIIlI);
      if ( FullFontFormat )
        llIlllIllI (" Full:%s/%s%s  ",
                          ArphicRBMP_IsRowScanFormat (FullFontFormat)? "Row":
"Col",
                          ArphicRBMP_IsByteAlignedFormat (FullFontFormat)? 
"Byte":"Bit",
                          ArphicRBMP_IsProportionalFormat (FullFontFormat)? 
"/Prop":"");
      if ( HalfFontFormat )
       llIlllIllI (" Half:%sScan/%sAligned%s",
                          ArphicRBMP_IsRowScanFormat (HalfFontFormat)? "Row":
"Col",
                          ArphicRBMP_IsByteAlignedFormat (HalfFontFormat)? 
"Byte":"Bit",
                          ArphicRBMP_IsProportionalFormat (HalfFontFormat)? 
"/Prop":"");


      llIlllIllI ("\r\n");
    }
   llIlllIllI (
"   (Row/Col=Row/ColumnScan, Byte/Bit=Byte/BitAlighed, Prop=Proportional)\r\n");
   llIlllIllI ("Total %d Fonts available.\r\n\r\n", count);


   
   if ( IlIlIIIIll >= 5 )  
    {
       IIIIIlIlIl. CodePage = (ALE_INT16) IIIllIlIll (IlIIlIllII [2]);
       IIIIIlIlIl. FontWidth = (ALE_INT16) IIIllIlIll (IlIIlIllII [3]);
       IIIIIlIlIl. FontHeight = (ALE_INT16) IIIllIlIll (IlIIlIllII [4]);
       IIIIIlIlIl. FontAttr = 0;
       IIIIIlIlIl. FontAttrValue = 0;
       IIIIIlIlIl. reserved = 0;
       if ( IlIlIIIIll >= 6 )
         IIIIIIIIlI = RbmpSetFontMore (IIIIIlIlIl, (ALE_INT16) IIIllIlIll (
IlIIlIllII [5])  , IIIllIIIlI );
       else
         IIIIIIIIlI = RbmpSetFont (IIIIIlIlIl  , IIIllIIIlI);
    }
   else
    {
       llIlllIllI ("Select a font to use:");
       IlllIllIIIl ("%d", &IIIIIIIIlI);

       RbmpGetFTypeface ((ALE_INT16) (IIIIIIIIlI-1) ,&ftf0  , IIIllIIIlI);
       IIIIIlIlIl. CodePage = ftf0. CodePage;
       IIIIIlIlIl. FontWidth = ftf0. FontWidth;
       IIIIIlIlIl. FontHeight = ftf0. FontHeight;

       IIIIIIIIlI = RbmpSetFontBySerial ((ALE_INT16) (IIIIIIIIlI-1)  , 
IIIllIIIlI);
    }


   if ( IIIIIIIIlI < 0 )
    {
      switch (IIIIIIIIlI)
       {
         case ERROR_NOFONT:
            llIlllIllI ("No such font\r\n");
            break;
         default:
            llIlllIllI ("SetFont ERROR\r\n");
       }

      llllIlIIIl (fp);
      return 1;
    }
   else
     llIlllIllI (
"Total %d characters in the font you requested (Code %d, %dx%d).\r\n",
               IIIIIIIIlI, IIIIIlIlIl. CodePage, IIIIIlIlIl. FontWidth, 
IIIIIlIlIl. FontHeight);


   
   llIlllIllI ("press Enter to continue\r\n");
   llIlllIIll (line);

   do
    {
      lIIlIlIIII [0] = lIIlIlIIII [1] = 0;
      memset (lIlIIllIIl, 0, sizeof (lIlIIllIIl));

      llIlllIllI (
"Enter a character(two bytes) or Unicode(in Hex) string(at most 10 chars)  to display, \"END\" to end:"
);

      llIlllIIll (line);
      IIIIIlIlll = IIIIIIlIlI (line, "%20s %hx %hx %hx %hx %hx  %hx %hx %hx %hx"
, lIIlIlIIII,
                     lIlIIllIIl + 1, lIlIIllIIl + 2, lIlIIllIIl + 3, lIlIIllIIl 
+ 4, lIlIIllIIl + 5,
                     lIlIIllIIl + 6, lIlIIllIIl + 7, lIlIIllIIl + 8, lIlIIllIIl 
+ 9);

      if ( !IlIIlIIlIl (lIIlIlIIII, "END") || !IlIIlIIlIl (lIIlIlIIII, "end"))
       {
         lIIlIlIIII [0] = 0;
         continue;
       }

      if ( IIIIIIlIlI (lIIlIlIIII, "%x", &IlIIllIIll) == 1 )
       {

         
         if ( IIIIIlIlll > 1 )
          {
             lIlIIllIIl [0] =  (ALE_UINT16) IlIIllIIll;

                   
            #ifndef __RBMP_NO_LAYOUTENGINE__
            IIIIIIIIlI = RbmpGetStringFont (1, lIlIIllIIl, (char*) FontBuffer, 
IIIlIllllI, IlIlIllIlI,
                                              &lIlIIIIllI , NULL, 0, llllllllIl,
 IIIllIIIlI);
            #else
            IIIIIIIIlI = RbmpGetFont (1, (ALE_UINT16) IlIIllIIll, (char*) 
FontBuffer, &lIlIIIIllI , IIIllIIIlI);
            #endif

            if ( IIIIIIIIlI == SUCCESS_GETFONT )
             {
               llIIlllllI (&lIlIIIIllI, FontBuffer, IIIlIllllI);
               IIllllIIll (&lIlIIIIllI, FontBuffer, IIIlIllllI);

               llIlllIllI ("Char Position: ");
               for ( lIIlIIIlll = 0; lIlIIllIIl [lIIlIIIlll]; lIIlIIIlll ++ )
                 if ( llllllllIl [lIIlIIIlll] != 0xFFFF )
                   llIlllIllI (" %4d", llllllllIl [lIIlIIIlll]);
                 else
                   llIlllIllI ("    -");
               llIlllIllI ("\r\n");

#ifdef  __ARPHIC_BITMAPAPI_ARABIC__
               if ((IIlIlllIll = RbmpGetLastBiDiReorderBuffer (IIIllIIIlI)) != 
NULL )
                {
                  
                  llIlllIllI ("Display String:");
                  for ( lIIlIIIlll = 0; IIlIlllIll [lIIlIIIlll]; lIIlIIIlll ++ )
                    llIlllIllI (" %04x", IIlIlllIll [lIIlIIIlll]);
                  llIlllIllI ("\r\n");

                  llIlllIllI ("Original Order:");
                  for ( lIIlIIIlll ++; IIlIlllIll [lIIlIIIlll]; lIIlIIIlll ++ )
                    llIlllIllI (" %4d", IIlIlllIll [lIIlIIIlll]);
                  llIlllIllI ("\r\n");


                }
#endif

             }
            else if ( IIIIIIIIlI == ERROR_BIDI_INSUFFICIENT_BUFFER )
               llIlllIllI ("Insufficient buffer for BiDirection Text\r\n");

          }

         
         else  
          {
            llIlllIllI ("UniCode %04X\r\n", IlIIllIIll);

                   
            IIIIIIIIlI = RbmpGetFont (1, (ALE_UINT16) IlIIllIIll, (char*) 
FontBuffer, &lIlIIIIllI , IIIllIIIlI);

            if ( IIIIIIIIlI == SUCCESS_GETFONT )
             {
               llIIlllllI (&lIlIIIIllI, FontBuffer, (lIlIIIIllI. outBufWidth +7)
 / 8 );
               IIllllIIll (&lIlIIIIllI, FontBuffer, lIlIIIIllI. outBufWidth );
             }
          }
       }

         
      else
       {
         IlIIllIIll = ((ALE_UBYTE*)lIIlIlIIII) [0] * 256L + ((ALE_UBYTE*)
lIIlIlIIII) [1];
         if ( lIIlIlIIII [1] == 0 )
           IlIIllIIll /= 256;
         llIlllIllI ("Char Code %04X\r\n", IlIIllIIll);

                   
         IIIIIIIIlI = RbmpGetFont (0, (ALE_UINT16) IlIIllIIll, (char*) 
FontBuffer, &lIlIIIIllI  , IIIllIIIlI);

         if ( IIIIIIIIlI == SUCCESS_GETFONT )
          {
            llIIlllllI (&lIlIIIIllI, FontBuffer, (lIlIIIIllI. outBufWidth +7) / 
8 );
            IIllllIIll (&lIlIIIIllI, FontBuffer, lIlIIIIllI. outBufWidth );
          }
       }

       
      if ( IIIIIIIIlI != SUCCESS_GETFONT )
       {
           switch(IIIIIIIIlI)
           {
              case ERROR_CODETYPE :
                    llIlllIllI ("Code type error\r\n");
                    break;
              case ERROR_CODE :
                    llIlllIllI ("input code error or out of range\r\n");
                    break;
              case ERROR_MAPTABLE :
                    llIlllIllI ("mapping table error\r\n");
                    break;
              default :
                    llIlllIllI ("Get font error\r\n");
                    break;
           }
       }

    } while (lIIlIlIIII [0]);


   llllIlIIIl (fp);
   return 0;
 }

#endif
 






