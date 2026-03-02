/*

       Arphic Layout Engine    ver 2.13
           Copyright (C) 2001-2007 Arphic Technology Co., Ltd. All rights reserved.

         Additonal Library:
         include file for user

 */

#ifndef  __ARPHIC_ALELIB_H__
#define  __ARPHIC_ALELIB_H__


#include "aleuser.h"


#ifdef __cplusplus
extern "C"
 {
#endif


                  /*
                      Check if Unicode string Data [] can be fully displayed within screen's width
                      If it is too long, get the first line from Data [] to LineClipBuffer [].

                      Parameters:
                      Data [] (input): an Unicode string of the whole data to be displayed.
                         It may be very long
                      CodeType (input): please set to 1 to indicate this is an Unicode string
                      LineClipBuffer [] (output): an Unicode string buffer to get the clipped
                                string (the first line) if Data [] is too long.
                                It should be a little larger than the maximum number of
                                characters each line.

                      LineClipBufferSize (input): array size of LineClipBuffer []
                                          if you declare "ALE_UINT16 LineClipBuffer [100];"
                                          send LineClipBufferSize = 100.
                      LineCharPos [] (output): a buffer for this function to calculate
                                          character position.
                                          Its size should be the same as LineClipBuffer []
                      WidthLimit (input): screen width limit in pixels

                      Flag (input):
                                    ALE_LINECLIP_CONTINUELASTLINE

                                         If you want call this function iteratively to output
                                         a long string in multiple lines, clear this flag
                                         to 0 when output the first line, keep returned
                                         LineClipBuffer [] unchanged and set this flag for
                                         outputting successive lines.
                                         When this flag is set, this
                                          function will try to get Unicode text directional
                                          control codes (such as LRO, PDF...) from
                                          LineClipBuffer [] (it should contain the result
                                          last time you call this function, i.e. the
                                          previous line) so effects of these Unicode
                                         control codes will not be stopped after a
                                         string is broken into several lines.
                                         See following code example.

                                    ALE_LINECLIP_ARABIC_CROSSLINE
                                         If this flag is set, AleLineClippingCheck () will
                                         assume that you will want Arabic ligatures to
                                         cross line. Please see following code example.

                                         (NOTE: if this flag is set, AleSetBiDiBorderJoinInArabic ()
                                          will be invoked, and this API will call
                                          AleSetBiDiBorderJoinInArabic (0xFFFF,0) before return.)



                      WorkBuf (input): layout engine's working buffer

                      Return:
                         0: Data [] can be displayed within screen [], and its
                           string length < LineClipBufferSize.
                         => So, just display Data [] by AleGetStringFont ()

                       non-zero: string Data [] is longer than LineClipBufferSize
                         or screen width, so, this function has copied
                         the first line of Data [] is to LineClipBuffer [].
                         The return value is the string length extracted from
                           Data [] to LineClipBuffer []. (NOTE: If ContinueLastLine
                           is set to 1, LineClipBuffer [] may be longer then return value,
                           because some control code is duplicated for correct ouptut)
                         => So, just display LineClipBuffer [] by AleGetStringFont (),
                           and process from Data [return value] for next line.

                       Code Example:
                           Display Unicode string "icodestr []" in multiple lines,
                           screen width is 160 pixels,
                           at most 39 characters each line.
                           When Arabic is used, more code is added to keep
                           Arabic ligatures when crossing lines.

                           ALE_UINT16 line [40], charpos [40];
                           ALE_UINT16 screenwidth = 160;
                           ALE_INT32 kcut;
                           ALE_UINT16 *currline, *currdata;
                           ALE_INT32 ContLastLine;

                           ALE_INT32 prevtotal = 0;

                           currdata = icodestr;
                           ContLastLine = 0;

                           do
                            {
                               #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                               AleSetBiDiBorderJoinInArabic
                                  ( (prevtotal > 0)? icodestr [prevtotal-1]: (ALE_UINT16) 0,
                                     0, WorkBuf);
                               #endif

                               kcut = AleLineClippingCheck
                                   (currdata, 1, line, 40, charpos, screenwidth,
                                        ALE_LINECLIP_ARABIC_CROSSLINE |
                                     ((ContLastLine)? ALE_LINECLIP_CONTINUELASTLINE: 0),
                                     AleWorkBuffer);

                               if ( kcut > 0 )
                                  currline = line, currdata += kcut;
                               else
                                  currline = currdata;

                               #ifdef __ARPHIC_LAYOUTENGINE_ARABIC__
                                  AleSetBiDiBorderJoinInArabic (0xFFFF, (kcut > 0)? *currdata: (ALE_UINT16) 0, WorkBuf);
                               #endif

                               < Display currline [] by AleGetStringFont () here...>

                               ContLastLine = 1;
                               prevtotal += kcut;

                            } while (kcut > 0 );

                  */

       ALE_INT32 AleLineClippingCheck (ALE_UINT16 *Data,
                    ALE_INT16 CodeType,
                    ALE_UINT16 *LineClipBuffer,  ALE_INT32 LineClipBufferSize,
                    ALE_UINT16 *LineCharPos,
                    ALE_UINT16 WidthLimit,
                    ALE_UINT32 Flag,
                    char *WorkBuf);

                   #define ALE_LINECLIP_CONTINUELASTLINE  1
                   #define ALE_LINECLIP_ARABIC_CROSSLINE  2





                    #define ALE_BLOCKFLAG_RIGHTALIGN 1

                 typedef struct _AleGetStringFontInBlockInfo
                  {
                     ALE_UINT16  LineWidthLimit;
                                     /* maximum line display width in pixels.
                                         NOTE: it must
                                           if 0 is given, this API will calculate
                                           itself (by buffer's width and
                                           startx position)
                                      */

                     ALE_UINT16  LineLengthLimit; /* maximum line length (in characters) */

                     ALE_UINT16  LineTotalLimit;   /* at most how much lines (0 means unlimited) */
                     ALE_UINT16  TotalHeightLimit; /* limitation of total height (0 means unlimited) */

                     ALE_UINT16  LineHeight;       /* height of each line when display */

                     ALE_UINT16  Flag;
                                           /*
                                               OR combination of following flags

                                               ALE_BLOCKFLAG_RIGHTALIGN   display fonts right-aligned
                                            */

                     ALE_UINT16 *ClipBuffer;    /* buffer for clipping, its size must >= LineLengthLimit + 1 */
                     ALE_UINT16 *ClipPosBuffer;  /* buffer for clipping, its size must >= LineLengthLimit + 1 */

                     ALE_UINT16 *CharPositionY;
                                           /* If it is not NULL, it is a buffer to receive upper-left Y position
                                               of each character, its size must >= 1 + string length of
                                               the string to be displayed. */

                     ALE_UINT16 *CharDisplayWidth;
                                          /* If it is not NULL, it is a buffer to receive display
                                              width of each character
                                              its size must >= 1 + string length of
                                              the string to be displayed. */

                     ALE_UINT16 *OriginCharIndex;
                                          /* If it is not NULL, it is a buffer to receive the
                                              mapping from displayed string to origin string.
                                              If the first element is 5, it means the first displayed
                                              character is the 5th character of the given string.

                                              If you are using right-to-left text, this may be
                                              necessary, for the string will be reorderred before
                                              display.
                                              calling AleGetCharIndexInBlock () need this information.
                                              Its size must >= 1 + string length of
                                              the string to be displayed. */

                     ALE_UINT16 LineOutputedTotal;  /* # of lines outputted */
                     ALE_UINT16 CharOutputedTotal;  /* # of characters outputted */

                  } AleGetStringFontInBlockInfo;

       ALE_INT32 AleGetStringFontInBlock (AleGetStringFontInfo *AInfo,
                              AleGetStringFontInBlockInfo *ABlockInfo, char *WorkBuf);
                   /*
                       Display a string in a given buffer. If the string is too long,
                         this API will display it into multiple lines.
                    */



          ALE_INT32 AleGetCharIndexInBlock
                  (ALE_INT32 x, ALE_INT32 y, /* cursor position */
                   ALE_UINT16 *AString,    /* display string */
                   ALE_UINT16 *ACharPosition,
                                            /* X position array returned in
                                                  CharPosition [] of AleGetStringFontInfo
                                                  when calling AleGetStringFontInBlock () */

                   ALE_UINT16 *ACharPositionY, ALE_UINT16 *ACharPositionW,
                   ALE_UINT16 *AOriginCharIndex,
                                            /* Y/width array returned in
                                                CharPositionY [], CharDisplayWidth [],
                                                OriginCharIndex [] of
                                                AleGetStringFontInBlockInfo
                                                  when calling AleGetStringFontInBlock () */
                   ALE_INT16 ALineHeight,   /* line height */

                   ALE_INT32 *ADisplayIndex,
                                  /*if not NULL,
                                     it will be set to the DISPLAY index of the character
                                     where cursor is on. 1 means the first character
                                     displayed. In general, it should be the same as
                                     return value; however, in right-to-left text,
                                     it is the DISPLAY order of the character where
                                     cursor is on (while the return value is the
                                     "DATA" order of the same character).
                                     */


                   char *WorkBuf);

                     /*
                          Get the character where cursor( at (x,y)) is on
                           return: the index of the character, 1 means the
                             cursor is on the first character (i.e. AString [0]),
                             2 means the cursor is on the second character
                             (i.e. AString [1])... etc.
                             0 means cursor is not on any cursor.

                          NOTE: if you are using right-to-left text such as
                            Arabic, you may need to give ADisplayIndex
                            to receive the display order.

                          If return value is not zero,
                          AString [(return value) - 1]  is the character where
                          cursor is on, its upper-left corner is at
                           x = ACharPosition [*ADisplayIndex-1],
                           y = ACharPositionY [*ADisplayIndex-1],
                          and its width is  ACharPositionW [*ADisplayIndex-1],

                      */



#ifdef __cplusplus
 };
#endif



#endif

