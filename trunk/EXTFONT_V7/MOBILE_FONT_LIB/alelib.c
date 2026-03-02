



#include "aledef.h"
#include "alelib.h"

#ifndef NULL
#define NULL 0
#endif


#ifdef __cplusplus
extern "C"
 {
#endif


       ALE_INT32 AleLineClippingCheck (ALE_UINT16 *Data,
                    ALE_INT16 CodeType,
                    ALE_UINT16 *LineClipBuffer,  ALE_INT32 LineClipBufferSize,
                    ALE_UINT16 *LineCharPos,
                    ALE_UINT16 WidthLimit,
                    ALE_UINT32 Flag,
                    char *WorkBuf)
         {
           AleFontMetrics lIlIIIIllI;   
           ALE_INT32  lIIIllllll, lIIllIlllI;
           AleGetStringFontInfo lllIllIlll;  
           ALE_UINT16 *p, *llllIIlllI;
           ALE_UINT16 *lIlIlIIlll;
           ALE_INT32 lIllIIlIll;
           ALE_INT32 llIlIlIIll;

           ALE_INT32 IIlIllIlll;
           ALE_INT32 lIllIlIlll;
           ALE_INT32 IIIIlIlllI;
           ALE_INT32 llIlllIlll;

           if ( Data [0] == 0 ) 
             return 0;
           if ( WidthLimit < 1 ) 
             return 0;

           llIlllIlll = (AleGetRightClippingMode (WorkBuf) == ALE_RIGHTCLIP_SAFE
)? 0: 1;

           llIlIlIIll = -1;
           if ( Flag & ALE_LINECLIP_CONTINUELASTLINE )
            {
              
              for ( p = LineClipBuffer, llllIIlllI = LineClipBuffer; *p; p ++ )
               {
                  if ( *p == 0x202A || *p == 0x202B || *p == 0x202D || *p == 
0x202E )
                    *(llllIIlllI++) = *p;   
                  else if ( *p == 0x202C ) 
                   {
                     if ( llllIIlllI > LineClipBuffer )
                       llllIIlllI --;
                   }
                  else if ( *p == 0x200E || *p == 0x200F ) 
                     *(llllIIlllI++) = *p;
                  else  
                   {
                     while ( llllIIlllI > LineClipBuffer &&
                         (llllIIlllI [-1] == 0x200E || llllIIlllI [-1] == 0x200F
) )
                       llllIIlllI --;
                   }
               }
              if ( llllIIlllI > LineClipBuffer ) 
                llIlIlIIll = llllIIlllI - LineClipBuffer;
            }

           if ( llIlIlIIll <= 0 )  
            {
              for ( p = Data, lIIIllllll = 0; *p && lIIIllllll < 
LineClipBufferSize - 1; p ++, lIIIllllll ++ )
                 ;
               if ( *p == 0 )
                {
                  lIlIlIIlll = Data;
                  lIllIIlIll = 0;
                  llIlIlIIll = -1;  
                }
               else
                 llIlIlIIll = 0; 
            }

           
           if ( llIlIlIIll >= 0)
            {
              for ( lIIIllllll = llIlIlIIll, p = Data, llllIIlllI = 
LineClipBuffer + lIIIllllll;
                     *p && lIIIllllll < LineClipBufferSize - 1; p ++, lIIIllllll
 ++, llllIIlllI ++ )
                   *llllIIlllI = *p;
              *llllIIlllI = 0;  lIllIIlIll = lIIIllllll;
              lIlIlIIlll = LineClipBuffer;
            }
           else
             llIlIlIIll = 0;
            

            
             AleMemset (&lllIllIlll, 0, sizeof (lllIllIlll));
             lllIllIlll. CodeType = CodeType;
             lllIllIlll. String = lIlIlIIlll;
             lllIllIlll. FontBuffer = NULL;
             lllIllIlll. BufferRowByteTotal = 0;
             lllIllIlll. BufferColumnByteTotal = 0;
             lllIllIlll. FontMetrics = &lIlIIIIllI;
             lllIllIlll. CharPosition = LineCharPos;

             if ( AleGetStringFont (&lllIllIlll, WorkBuf) != SUCCESS_GETFONT )
               return 0;

            if ( (!llIlllIlll && lIlIIIIllI. outBufWidth <= WidthLimit ) ||
                 (llIlllIlll && lIlIIIIllI. horiAdvance <= WidthLimit ) )
              {
                
                return lIllIIlIll - llIlIlIIll;
              }

             
             if ( lIlIlIIlll != LineClipBuffer )
              {
                for ( p = Data, llllIIlllI = LineClipBuffer, lIIIllllll = 0;
                      *p && lIIIllllll < LineClipBufferSize - 1; p ++, 
lIIIllllll ++, llllIIlllI ++ )
                    *llllIIlllI = *p;
               *llllIIlllI = 0;  lIllIIlIll = lIIIllllll;
               lllIllIlll. String = LineClipBuffer;
              }


            
            lIIIllllll = lIllIIlIll; 

            
            do
              {
                 lIIllIlllI = lIIIllllll;
                 IIlIllIlll = LineCharPos [lIIllIlllI];

                 

                 for ( lIIIllllll --;  lIIIllllll > 0; lIIIllllll --)
                  {
                    lIllIlIlll = AleGetDisplayOrder (lIIIllllll+1, WorkBuf) - 1;
                    if ( lIllIlIlll >= 0 && lIllIlIlll <= lIIllIlllI &&
                         LineCharPos [lIllIlIlll] != 0xFFFF )
                     {
                       
                       for ( IIIIlIlllI = lIllIlIlll + 1; IIIIlIlllI < 
lIIllIlllI; IIIIlIlllI ++ )
                         if ( LineCharPos [IIIIlIlllI] != 0xFFFF )
                           break;
                       if ( LineCharPos [IIIIlIlllI] != 0xFFFF )
                          IIlIllIlll -= LineCharPos [IIIIlIlllI] - LineCharPos [
lIllIlIlll];

                       if ( IIlIllIlll <= WidthLimit )
                         break;
                     }
                  }

                 LineClipBuffer [lIIIllllll] = 0;

                 

                 #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                    if ( Flag & ALE_LINECLIP_ARABIC_CROSSLINE )
                      AleSetBiDiBorderJoinInArabic (0xFFFF, Data [lIIIllllll - 
llIlIlIIll], WorkBuf);
                 #endif

                 AleGetStringFont (&lllIllIlll, WorkBuf);

              }  while ((!llIlllIlll && lIlIIIIllI. outBufWidth > WidthLimit ) 
||
                 (llIlllIlll && lIlIIIIllI. horiAdvance > WidthLimit ) );

            
            if (  lIIIllllll < 1 + llIlIlIIll  )
                 lIIIllllll = 1 + llIlIlIIll;

                 #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                    if ( Flag & ALE_LINECLIP_ARABIC_CROSSLINE )
                      AleSetBiDiBorderJoinInArabic (0xFFFF, 0, WorkBuf);
                 #endif


           return lIIIllllll - llIlIlIIll;
         }






       ALE_INT32 AleGetStringFontInBlock (AleGetStringFontInfo *AInfo,
                              AleGetStringFontInBlockInfo *ABlockInfo, char *
WorkBuf)
         {
            ALE_PREPARE_WORKBUFFER

            ALE_UINT16 *line, *llllllllIl;

            ALE_INT32 IllIlIIIlI;
            ALE_UINT16 *IlIllIlIll, *IllIIlIllI;
            ALE_INT32 IIlIIIlIII;
            AleFontMetrics lIlllIIlIl;

            ALE_INT16 lIlIllIIIll = 0;
            ALE_INT16 lIllIIIIll = 0;
            ALE_INT16 IIlIlIlllll = 0;

            AleGetStringFontInfo llIIIIIlIl;
            ALE_INT32 xlimit, ylimit;
            ALE_INT32 IlllIlIllI, lIIIlIIlII;
            ALE_UINT16 *p, *llllIIlllI, *IIlllIllII;
            ALE_INT32  lIlIIIllII, lIllIIlIlI, lIlIlllIIl, IIIIlIlllI, 
lIIlIIIlll, lIIllllIlI;
            char *IllllIIIIl;

            ALE_INT16 lIIlllllll;

            ALE_CHECK_WORKBUFFER_CODE

            IllllIIIIl = WorkBuf;

            
             if ( AInfo == NULL || ABlockInfo == NULL ||
                  (line = ABlockInfo-> ClipBuffer) == NULL ||
                  (llllllllIl = ABlockInfo-> ClipPosBuffer) == NULL )
               return ALE_ILLEGAL_BUFFERSIZE;

             if ( AInfo-> BufferRowByteTotal > 0 &&
                  AInfo-> BufferColumnByteTotal > 0 )
                 PAleCalculateBufferSizeInPixel (AInfo-> BufferRowByteTotal, 
AInfo-> BufferColumnByteTotal,
                                  &xlimit, &ylimit, WorkBuf);
             else
                xlimit = ylimit = 0x7FFF;

             IlllIlIllI = xlimit - AInfo-> StartX;

             if ( ABlockInfo-> LineWidthLimit > 0 &&
                  IlllIlIllI > ABlockInfo-> LineWidthLimit )
                IlllIlIllI = ABlockInfo-> LineWidthLimit;

             lIIIlIIlII = ABlockInfo-> LineHeight;
             lIllIIlIlI = 0;
             IllIIlIllI = AInfo-> String;
             for ( lIIllllIlI = 0, p = AInfo-> String; *p; p ++ )
                lIIllllIlI ++;

             lIIlllllll = 0;

             AInfo-> HorizontalClipped = 0;
             AInfo-> VerticalClipped = 0;
             if ( AInfo-> FontMetrics != NULL )
                AleMemset (AInfo-> FontMetrics, 0, sizeof (AleFontMetrics));


             
             AleMemcpy (&llIIIIIlIl, AInfo, sizeof (llIIIIIlIl));
             llIIIIIlIl. CharPosition = llllllllIl;

             IIlIIIlIII = 0;

                           do
                            {
                               if ( ABlockInfo-> TotalHeightLimit > 0 &&
                                    lIIIlIIlII * (lIIlllllll + 1) > ABlockInfo->
 TotalHeightLimit )
                                   break;

                               #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                               AleSetBiDiBorderJoinInArabic
                                  ( (lIllIIlIlI > 0)? AInfo-> String [lIllIIlIlI
-1]: (ALE_UINT16) 0,
                                     0, WorkBuf);
                               #endif

                               IllIlIIIlI = AleLineClippingCheck
                                   (IllIIlIllI, llIIIIIlIl. CodeType,
                                     line,
                                     ABlockInfo-> LineLengthLimit,
                                     llllllllIl,
                                     (ALE_INT16) IlllIlIllI,
                                      ALE_LINECLIP_ARABIC_CROSSLINE |
                                       ((IIlIIIlIII)? 
ALE_LINECLIP_CONTINUELASTLINE: 0),
                                     IllllIIIIl);

                               if ( IllIlIIIlI > 0 )
                                  IlIllIlIll = line, IllIIlIllI += IllIlIIIlI;
                               else
                                  IlIllIlIll = IllIIlIllI;

                               #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                                  AleSetBiDiBorderJoinInArabic (0xFFFF, (
IllIlIIIlI > 0)? *IllIIlIllI: (ALE_UINT16) 0, WorkBuf);
                               #endif

                               for ( lIlIlllIIl = 0, p = IlIllIlIll; *p; p ++ )
                                  lIlIlllIIl++;
                               if ( IllIlIIIlI > 0 )
                                 lIlIIIllII = lIlIlllIIl - IllIlIIIlI;
                               else
                                 lIlIIIllII = 0;

                               
                               llIIIIIlIl. String = IlIllIlIll;
                               llIIIIIlIl. DoNotClearBuffer =
                                   (ALE_UINT16) ((IIlIIIlIII==0)? AInfo-> 
DoNotClearBuffer: 1 );
                               llIIIIIlIl. FontMetrics = &lIlllIIlIl;

                               if ( (ABlockInfo-> Flag  & 
ALE_BLOCKFLAG_RIGHTALIGN) == 0 )
                                  llIIIIIlIl. StartX = AInfo-> StartX;
                               else
                                {
                                  llIIIIIlIl. FontBuffer = NULL;
                                  AleGetStringFont (&llIIIIIlIl, IllllIIIIl);
                                  llIIIIIlIl. FontBuffer = AInfo-> FontBuffer; 
                                  llIIIIIlIl. StartX = (ALE_INT16)(IlllIlIllI -
                                    ((AleGetRightClippingMode (IllllIIIIl) == 
ALE_RIGHTCLIP_SAFE)?
                                     lIlllIIlIl. outBufWidth:
                                     lIlllIIlIl. horiAdvance) );
                                  if ( llIIIIIlIl. StartX < 0 )
                                    llIIIIIlIl. StartX = 0;
                                }

                               if ( AleGetStringFont (&llIIIIIlIl, IllllIIIIl) 
!= SUCCESS_GETFONT )
                                 break;

                               llIIIIIlIl. StartY += (ALE_INT16) lIIIlIIlII;
                               llIIIIIlIl. CharPosition = NULL;
                               lIlIllIIIll += (ALE_INT16) lIIIlIIlII;
                               if ( lIlllIIlIl. outBufWidth > lIllIIIIll )
                                 lIllIIIIll = lIlllIIlIl. outBufWidth;
                               if ( lIlllIIlIl. horiAdvance > IIlIlIlllll )
                                 IIlIlIlllll = lIlllIIlIl. horiAdvance;

                               if ( IIlIIIlIII == 0 ) 
                                {
                                  
                                  if ( AInfo-> FontMetrics != NULL )
                                    AleMemcpy (AInfo-> FontMetrics, &lIlllIIlIl,
 sizeof (lIlllIIlIl));
                                }

                               if ( AInfo-> HorizontalClipped == 0 && llIIIIIlIl
. HorizontalClipped != 0  )
                                   AInfo-> HorizontalClipped = (ALE_INT16) (
lIllIIlIlI -lIlIIIllII + llIIIIIlIl. HorizontalClipped);
                               if ( AInfo-> VerticalClipped == 0 && llIIIIIlIl. 
VerticalClipped != 0  )
                                   AInfo-> VerticalClipped = 1;

                               if ( AInfo-> CharPosition != NULL )
                                  for ( IIIIlIlllI = lIlIIIllII, p = AInfo-> 
CharPosition + lIllIIlIlI, llllIIlllI = llllllllIl + IIIIlIlllI;
                                        IIIIlIlllI <= lIlIlllIIl && lIllIIlIlI +
 IIIIlIlllI <= lIIllllIlI;
                                        IIIIlIlllI ++, p ++, llllIIlllI ++ )
                                      *p = (ALE_UINT16) (*llllIIlllI + 
llIIIIIlIl. StartX);

                               if ( ABlockInfo-> CharPositionY != NULL )
                                  for ( IIIIlIlllI = lIlIIIllII, p = ABlockInfo
-> CharPositionY + lIllIIlIlI;
                                        IIIIlIlllI <= lIlIlllIIl && lIllIIlIlI +
 IIIIlIlllI <= lIIllllIlI;
                                        IIIIlIlllI ++, p ++)
                                      *p = (ALE_UINT16) (llIIIIIlIl. StartY - 
lIIIlIIlII);

                               if ( ABlockInfo-> CharDisplayWidth != NULL )
                                {
                                  for ( IIIIlIlllI = lIlIIIllII, p = ABlockInfo
-> CharDisplayWidth + lIllIIlIlI,
                                         llllIIlllI = llllllllIl + IIIIlIlllI;

                                        IIIIlIlllI < lIlIlllIIl
                                        && lIllIIlIlI + IIIIlIlllI < lIIllllIlI;
                                                      

                                        IIIIlIlllI ++, p ++, llllIIlllI ++ )
                                     if ( *llllIIlllI != 0xffff )
                                      {
                                         for ( lIIlIIIlll = IIIIlIlllI + 1, 
IIlllIllII = llllIIlllI + 1; lIIlIIIlll < lIlIlllIIl; lIIlIIIlll ++, IIlllIllII 
++ )
                                           if ( *IIlllIllII != 0xffff )
                                             break;
                                          

                                         if ( *IIlllIllII != 0xffff )
                                           *p = (ALE_UINT16) (*IIlllIllII - *
llllIIlllI);
                                         else
                                           *p = 0;
                                      }
                                     else
                                       *p =0;
                                  if ( lIllIIlIlI + IIIIlIlllI <= lIIllllIlI )
                                    *p = 0;
                                }

                               if ( ABlockInfo-> OriginCharIndex != NULL )
                                {
                                  if ((llllIIlllI = AleGetLastBiDiReorderBuffer 
(IllllIIIIl)) != NULL )
                                   {
                                     for ( IIIIlIlllI = lIlIIIllII, p = 
ABlockInfo-> OriginCharIndex + lIllIIlIlI,
                                           llllIIlllI = llllIIlllI + (lIlIlllIIl
+1) + IIIIlIlllI;
                                          IIIIlIlllI <= lIlIlllIIl && lIllIIlIlI
 + IIIIlIlllI <= lIIllllIlI;
                                          IIIIlIlllI ++, p ++, llllIIlllI ++  )
                                       *p = (ALE_UINT16) (lIllIIlIlI + *
llllIIlllI);
                                   }
                                  else
                                   {
                                     for ( IIIIlIlllI = lIlIIIllII, p = 
ABlockInfo-> OriginCharIndex + lIllIIlIlI;
                                          IIIIlIlllI <= lIlIlllIIl && lIllIIlIlI
 + IIIIlIlllI <= lIIllllIlI;
                                          IIIIlIlllI ++, p ++  )
                                       *p = (ALE_UINT16) (lIllIIlIlI + (
IIIIlIlllI - lIlIIIllII + 1));
                                   }
                                }

                               IIlIIIlIII = 1;
                               lIllIIlIlI += (IllIlIIIlI > 0)? IllIlIIIlI: 
lIlIlllIIl;
                               lIIlllllll ++;

                            } while (IllIlIIIlI > 0 && lIlIllIIIll < ylimit &&
                                        (ABlockInfo-> LineTotalLimit == 0 ||
                                           lIIlllllll < ABlockInfo-> 
LineTotalLimit) );

                           #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                              AleSetBiDiBorderJoinInArabic (0, 0, WorkBuf);
                           #endif

                           if ( AInfo-> FontMetrics != NULL )
                            {
                               AInfo-> FontMetrics-> outBufWidth = lIllIIIIll;
                               AInfo-> FontMetrics-> outBufHeight = lIlIllIIIll;
                               AInfo-> FontMetrics-> horiAdvance = IIlIlIlllll;
                            }

                           ABlockInfo-> LineOutputedTotal = lIIlllllll;
                           ABlockInfo-> CharOutputedTotal = (ALE_UINT16) 
lIllIIlIlI;

                           if ( lIllIIlIlI < lIIllllIlI )
                            {
                               if ( AInfo-> CharPosition != NULL )
                                  AleMemset (AInfo-> CharPosition + lIllIIlIlI +
 1, 0, sizeof (ALE_UINT16) * (lIIllllIlI- lIllIIlIlI));
                               if ( ABlockInfo-> CharPositionY != NULL )
                                  AleMemset (ABlockInfo-> CharPositionY + 
lIllIIlIlI + 1, 0, sizeof (ALE_UINT16) * (lIIllllIlI - lIllIIlIlI));
                               if ( ABlockInfo-> CharDisplayWidth != NULL )
                                  AleMemset (ABlockInfo-> CharDisplayWidth + 
lIllIIlIlI + 1, 0, sizeof (ALE_UINT16) * (lIIllllIlI - lIllIIlIlI));
                               if ( ABlockInfo-> OriginCharIndex != NULL )
                                  AleMemset (ABlockInfo-> OriginCharIndex + 
lIllIIlIlI + 1, 0, sizeof (ALE_UINT16) * (lIIllllIlI - lIllIIlIlI));

                            }


             return ALE_SUCCESS_GETFONT;

         }


          ALE_INT32 AleGetCharIndexInBlock (ALE_INT32 x, ALE_INT32 y,
                   ALE_UINT16 *AString, ALE_UINT16 *ACharPosition,
                   ALE_UINT16 *ACharPositionY, ALE_UINT16 *ACharPositionW,
                   ALE_UINT16 *AOriginCharIndex,
                   ALE_INT16 ALineHeight,
                   ALE_INT32 *ADisplayIndex,
                   char *WorkBuf)
            {
               ALE_UINT16 *lIllllIllIl, *px, *py, *IllIIIIllI;
               ALE_INT32 IIIIIIIIlI;

                   for ( lIllllIllIl = AString, px = ACharPosition,
                          py = ACharPositionY, IllIIIIllI = ACharPositionW, 
IIIIIIIIlI = 0;
                          *lIllllIllIl; lIllllIllIl ++, px ++, py ++, IllIIIIllI
 ++, IIIIIIIIlI ++ )
                     if ( *px != 0xffff && *IllIIIIllI > 0 && *px <= x && x < *
px + *IllIIIIllI &&
                          *py <= y && y <= *py + ALineHeight )
                       {
                         if ( ADisplayIndex != NULL )
                           *ADisplayIndex = IIIIIIIIlI + 1;

                         if ( AOriginCharIndex != NULL )
                           return AOriginCharIndex [IIIIIIIIlI];
                         else
                           return IIIIIIIIlI + 1; 
                       }

                   if ( ADisplayIndex != NULL )
                      *ADisplayIndex = 0;

                   return 0;
            }


#ifdef __cplusplus
 };
#endif



