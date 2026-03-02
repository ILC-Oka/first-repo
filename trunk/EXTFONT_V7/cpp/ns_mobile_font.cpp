///	@file
///	@brief	Arphic Mobile Font (with Layout Engine) を取り扱うクラスの実装、および static 変数宣言
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@date	Jan. 16. 2007
#include "Extfontcommon.h"
#include "ns_font_manager.hpp"
#include "ns_mobile_font.hpp"


#define GET_PROJECT_VER() font_manager::get_instance().get_project_version()
signed short AleGetStringFont_1(AleGetStringFontInfo *AInfo, unsigned int font_width, unsigned int font_height);
void DisplayFontAsRowScan(AleGetStringFontInfo *AInfo, GFX_DIMEN dstx, GFX_DIMEN dsty, GFX_DIMEN width, GFX_DIMEN height, GFX_DIMEN src_y_offset, DRW_CONTEXT_ID dst_drwctx);
void DrawPoint(void* agswin, void* XPoints_dmy, int npoint);

//=========================================================
//[NSV3 Porting] Added to adjust the height of string
//=========================================================
#ifdef _LINUX
int ActBuffHeight;
int fontheight;
#endif/*_LINUX*/

namespace omron_ns{
	std::auto_ptr<mobile_font_initializer> mobile_font_initializer::p_only_instance;

	//	@brief	MobileFontを初期化します
	bool mobile_font_initializer::init(
		vector<font_base*> &font_list,	///< [out]	フォントクラスのポインタがここに追加されます（初回の初期化成功時のみ）
		u_int16 prjver_major,			///< [in]	プロジェクトのメジャーバージョンを指定します
		u_int16 prjver_minor			///< [in]	プロジェクトのマイナーバージョンを指定します
	)
	{
//		//多重初期化は失敗とする
		//Win32ではフォントファイルを変更しての再初期化を許すように変更。
#if defined (_OS9000)
		if(valid_flag) { return false; }
#endif

		//Mobile Font Engineの初期化
		if(init_mobile_font_engine(prjver_major,prjver_minor,valid_flag)==false) { return false; }
		//Layout Engine の初期化
		if(init_layout_engine(valid_flag)==false) { return false; }
		//フォントを登録
		if(ar_font_info.FontCount<1){
			return false;
		}

		if ( !valid_flag ) {
			mobile_font* new_font = new mobile_font("ARP_MB_GOTHIC"/*,ar_font_info.FontCount, ar_font_info.FontIDList*/);
			if(new_font==NULL) return false;
			valid_flag = true; //有効フラグをON
			font_list.push_back(new_font);
		}
		return true;
	}

	//	MobileFont Engine を初期化します
	//	@retval	true	成功
	//	@retval	false	失敗
	bool mobile_font_initializer::init_mobile_font_engine (
		u_int16 prjver_major,	//< [in] プロジェクトのメジャーバージョン
		u_int16 prjver_minor,	//< [in] プロジェクトのマイナーバージョン
		bool reinit_flag		//< [in] 再初期化フラグ、初回の初期化のときのみ false 、２度目以降の初期化のときは true にします
	) {
#if defined (_OS9000)
		//フォントモジュールをロードする
        void *mod_exec;
		if(link_module("MbGothic",font_module_header,mod_exec) != SUCCESS ) {
			return false;
        }
#elif defined (_WIN32)
		//フォントモジュールを開く（再初期化時はまず閉じる）
		if ( reinit_flag ) {
			if ( font_module_header != NULL )  fclose(font_module_header);
		}
		if ( prjver_major < 8 ) {
			font_module_header = _tfopen(make_font_path(_T("MbGothic")).c_str(),_T("rb"));
		} else {
			font_module_header = _tfopen(make_font_path(_T("MbGothic_V8")).c_str(),_T("rb"));
		}
		if(font_module_header==NULL) { return false; }
#endif
		//ワーキングバッファの確保
		if ( mobile_font_working_buffer == NULL ) {
			mobile_font_working_buffer = new char[MOBILE_FONT_WORK_BUF_SIZE];
		}
		if ( mobile_font_working_buffer == NULL ) return false;

		//ArInitFont関数の呼び出し
		memset(&ar_font_info,0,sizeof(ar_font_info));
		ar_font_info.RomCount             = 0;
		ar_font_info.RomAddr              = 0;
		ar_font_info.WorkBuff             = reinterpret_cast<signed char*>(mobile_font_working_buffer);
		ar_font_info.WorkBuffSize         = MOBILE_FONT_WORK_BUF_SIZE;
#if defined (_OS9000)
		//NSの場合は、モジュールのデータ部分のポインタを渡す
		ar_font_info.GetDataFunc.Mode     = BI_GET_DATA_ROM_MODE;
		ar_font_info.GetDataFunc.Instance = (void*)((char*)mod_exec+120);				//[NSV3 Porting]
#elif defined (_WIN32)	//Windowsの場合は、開いたフォントファイルのファイルポインタをそのまま渡す
		ar_font_info.GetDataFunc.Mode     = BI_GET_DATA_FILE_MODE;
		ar_font_info.GetDataFunc.Instance = font_module_header;
#endif
		BI_INT32 result = ArInitFont(&ar_font_info);
		// 関数が成功を返し、かつフォント数が1以上の場合にtrueを返す
		if ( result > 0 ){
			return true;
		} else {
            delete []mobile_font_working_buffer;
            mobile_font_working_buffer = NULL;
#if defined (_OS9000)
            if(font_module_header){ _os_unlink(font_module_header); }
            font_module_header = NULL;
#elif defined (_WIN32)
            if(font_module_header){ fclose(font_module_header); }
            font_module_header = NULL;
#endif
			return false;
		}
	}

	//	Arphic Layout Engine に対してこのフォントを設定します
	//	@param	width_pixels	[in]	フォントの標準幅
	//	@param	height_pixels	[in]	フォントの標準高さ
	//	@retval	true	成功
	//	@retval	false	失敗
	bool mobile_font::set_font ( unsigned short width_pixels, unsigned short height_pixels ) const
	{
		TArFontInfo& font_info = mobile_font_initializer::get_instance().get_font_info();
		ext_txt_cjk_priority_t pr = font_manager::get_instance().get_cjk_priority();
		font_info.ID       = font_id[pr];
		font_info.CharSet  = BI_SET_CHARSET_UNICODE;
		font_info.Style    = BI_STYLE_REGULAR;
		font_info.OutputFormat = BI_OUTPUT_FORMAT_NORMAL_BITMAP;
		font_info.GrayLevel = BI_SET_GRAY_MONOCHROME;
		//font_info.Rotate   = BI_SET_ROTATE_NORMAL;
		font_info.Width    = width_pixels;
		font_info.Height   = height_pixels;
		font_info.flag     = 0;
		return  ArSetFont( &font_info ) == 0;
	}

	error_code mobile_font::get_string_boundingbox(
		u_int32 attrib,
		const u_int16* drwstring,
		size_t &num_chars_to_be_drawn,
        const int16 pad_array[],
		GFX_DIMEN &drawn_width,
		GFX_DIMEN &drawn_height,
		bool prerasterize_flag
		) const
    {
		// 文字の属性をデコードして幅と高さを取得
		unsigned short char_width, char_height;
		decode_attribute ( attrib, char_width, char_height );

		// フォントを設定する
        if( set_font(char_width,char_height) == false ) {
			drawn_width = drawn_height = 0;
            return EOS_UNKSVC;
        }

		// タイ語が含まれているかどうかのチェックと実際に描画する文字列の作成
		// 文字列にタイ語が1字も入っていない場合、上下の不要な余白(上下合計でchar_heightの5/8)を削る
		// ※V8.0以降では上下合計で(char_heightの47/32)ピクセル削る
		unsigned short height_decrement = 0;
		// MobileFontラスタライザの再改良により場合分けは不要
/*		if ( GET_PROJECT_VER() < 0x00080000 ) {		*/
			height_decrement = (char_height * 5) >> 3;
//		} else {
			//height_decrement = (char_height * 47) >> 5; // [NSV3 Porting]: Corrected for draw_height
/*		}
*/
		u_int16 real_string_to_be_drawn[2048];
		if( is_thai_included_and_make_real_string(drwstring,real_string_to_be_drawn,num_chars_to_be_drawn ) )
		{
/*			if ( GET_PROJECT_VER() < 0x00080000 ) {		*/
				height_decrement = 0;
/*			} else {
				height_decrement = (char_height * 30 + 31) >> 5;
			}
*/
		}
		
		// その他ラスタライズに必要な情報を設定する
        AleGetStringFontInfo info;
		AleFontMetrics metrics;
		set_rasterize_info ( info, real_string_to_be_drawn, &metrics, true );

		GFX_DIMEN already_blted = 0;	//<既に転送された分
		size_t  num_chars_processed = 0;

		while ( true )
		{					
			info.String = reinterpret_cast<unsigned short *>(&real_string_to_be_drawn[num_chars_processed]);
			// ラスタライズ結果のサイズを取得
			// prerasterize_id が 非NULL なら、上でinfo.FontBufferにピクセルバッファが
			// 渡されているので、ここでラスタライズ結果も得られる
            if(AleGetStringFont(&info,mobile_font_initializer::get_instance().get_layout_working_buffer()) == SUCCESS_GETFONT )
			{
				already_blted += info.FontMetrics->horiAdvance;
//====================================================
// [NSV3 Porting] planio 231,232 :height decrement adjusted
//====================================================
			#ifndef _LINUX
				drawn_height = info.FontMetrics->outBufHeight - height_decrement - (char_height/3);			//[NSV3 Porting] Defect ID:9735/10881/10106 Planio 232
			#else
				drawn_height = info.FontMetrics->outBufHeight - height_decrement ;
			#endif	
			
				if( info.HorizontalClipped <= 0 ) {
					num_chars_processed = num_chars_to_be_drawn;
					drawn_width = already_blted;
					return SUCCESS;
				} else {
					num_chars_processed += (info.HorizontalClipped-1);
				}
			} else {
				drawn_width = 0;
				drawn_height = 0;
                return EOS_UNKSVC;
			}
		}
		return EOS_UNKSVC;
    }

	error_code mobile_font::rasterize(
		DRW_CONTEXT_ID drwctx,
		DRW_CONTEXT_ID drwctx_mask,
		GFX_DIMEN dst_x,
		GFX_DIMEN dst_y,
		u_int32 attrib,
		const u_int16* drwstring,
		size_t &num_chars_to_be_drawn,
		GFX_DIMEN &drawn_width,
		GFX_DIMEN &drawn_height,
		const int16 pad_array[]
	) const
	{
		if(!valid_flag) return EOS_UNKSVC;

		// 文字の属性をデコードして幅と高さを取得
		unsigned short char_width, char_height;
		decode_attribute ( attrib, char_width, char_height );

		// フォントを設定する
		if( set_font(char_width,char_height) == false ) {
            return EOS_UNKSVC;
        }

		// タイ語が含まれているかどうかのチェックと実際に描画する文字列の作成
		// プロジェクトバージョンがV8より前で文字列にタイ語が1字も入っていない場合、上下の余白をそれぞれ(char_heightの10/32)ピクセル削る（V7.x, V8以降共通）
		// プロジェクトバージョンがV8以降で文字列にタイ語が1字も入っていない場合、上下の余白をそれぞれ(char_heightの9/32)ピクセル削る（V7.x, V8以降共通）
		unsigned short src_y_offset = 0;
		if ( GET_PROJECT_VER() < 0x00080000 ) {
		
//=======================================================================================
// [NSV3 Porting] planio 232 scalable gothic allignment of font in the given label frame
//=======================================================================================
#ifndef _LINUX
						
			if(char_height >= 220)
				src_y_offset = abs( ((char_height * 5) >> 4 )  + abs ((char_height/7) - abs (255 - char_height)) + 1);			//[NSV3 Porting] Defect ID:9735/10106/10881 PLANIO 232
			
			else if(char_height <=9)
				src_y_offset = abs (((char_height * 5) >> 4 ) ) ;

			else
			{
				src_y_offset = abs (((char_height * 5) >> 4 ) - 1) ;
			}
#else			
			src_y_offset = (char_height * 5) >> 4; //V8より前では上側の余白を 10/32 削る
//========================================================
//[NSV3 Porting] addede to adjust the string height
//========================================================
#ifdef _LINUX
			//Actual height represents the 
			//actual data height
			ActBuffHeight = char_height - src_y_offset;  
			fontheight = char_height;
#endif/*_LINUX*/			
#endif
		} else {
			src_y_offset = (char_height * 4) >> 4; //V8以降では  上側の余白を  8/32 削る
		}

		u_int16 real_string_to_be_drawn[2048];
		if( is_thai_included_and_make_real_string(drwstring,real_string_to_be_drawn,num_chars_to_be_drawn) )
		{
			src_y_offset = 0;
		}

		// その他ラスタライズに必要な情報を設定する
        AleGetStringFontInfo info;
		AleFontMetrics metrics;
		set_rasterize_info ( info, real_string_to_be_drawn, &metrics, true );

		// ラスタライズ結果のサイズを取得し、その範囲だけテンポラリドローマップをクリアする
		if( drawn_width==0 || drawn_height==0 ) {
			if(get_string_boundingbox(attrib,drwstring,num_chars_to_be_drawn,pad_array,drawn_width,drawn_height,false)
					!= SUCCESS)
			{
                return EOS_UNKSVC;
			}
		}

		GFX_DIMEN already_blted = 0;	//<既に転送された分
		size_t  num_chars_processed = 0;
		info.FontBuffer = reinterpret_cast<char*>(g_extdmap.get_pixel_buffer());

		while ( true )
		{					
			g_extdmap.clear_dmap(drawn_width, (char_height<<1)+(char_height>>1)+(char_height>>2));

			info.String = reinterpret_cast<unsigned short *>(&real_string_to_be_drawn[num_chars_processed]);
			// ラスタライズ結果のサイズを取得
			// prerasterize_id が 非NULL なら、上でinfo.FontBufferにピクセルバッファが
			// 渡されているので、ここでラスタライズ結果も得られる
            if(AleGetStringFont(&info,mobile_font_initializer::get_instance().get_layout_working_buffer()) == SUCCESS_GETFONT )
            //if(AleGetStringFont_1(&info,mobile_font_initializer::get_instance().get_layout_working_buffer()) == SUCCESS_GETFONT )
           // if(AleGetStringFont_1(&info, char_width, char_height) == SUCCESS_GETFONT ) // [NSV3 Porting]: Implemented fn from sample code
			{
//				drawn_height = info.FontMetrics->outBufHeight - (src_y_offset<<1);
				if(info.HorizontalClipped==0) {
					num_chars_processed = num_chars_to_be_drawn;
//					bit_blt(g_extdmap, drwctx, already_blted+dst_x, dst_y-drawn_height, drawn_width, drawn_height, 0, src_y_offset, drwctx_mask,NULL );		//[NSV3 Porting]: TBD
				

//==========================================================================================================
// [NSV3 Porting] changes made for planio 232 : correction for pixel  adjustments for text height 255,72,48
//==========================================================================================================
#ifndef  _LINUX															//NSV3 Porting: Planio: 231,232
					if((char_height < 255) && (char_height != 72))
					{
						dst_x++;
					}
					if(char_height == 48)
					{
						src_y_offset--;
					}

#endif		
					
					
					
					DisplayFontAsRowScan(&info, already_blted+dst_x, dst_y-drawn_height, drawn_width, drawn_height, src_y_offset, drwctx);
					drawn_width = already_blted + info.FontMetrics->horiAdvance;
					return SUCCESS;
				} else {
					num_chars_processed += (info.HorizontalClipped-1);
					bit_blt(g_extdmap, drwctx, already_blted+dst_x, dst_y-drawn_height, drawn_width, drawn_height, 0, src_y_offset, drwctx_mask,NULL );		//[NSV3 Porting]: TBD
					already_blted += info.FontMetrics->horiAdvance;
				}
			} else {
				drawn_width = 0;
				drawn_height = 0;
                return EOS_UNKSVC;
			}
		}

		return EOS_UNKSVC;
	}

	const size_t  mobile_font_initializer::MOBILE_FONT_WORK_BUF_SIZE	= 81920;	//ワークバッファは80KB必要(最大サイズ255x255,フォント数3のとき)
	const size_t  mobile_font_initializer::LAYOUT_WORK_BUF_SIZE			= 2048;		//ベンガル語サポートのためには2KB必要

	const unsigned short mobile_font::font_id[4]={0xA042,0xC042,0x9042,0x0000};

} //namespace omron_ns

/*-------------------------------------------------------------------------*/

int loadFile(char *pfname, unsigned char *byteBuf, long bufSize)
{
    size_t  nRead;
    long    fileSize;

    FILE *fp = fopen(pfname, "rb");
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_END);
        fileSize = ftell(fp);
        if (fileSize > bufSize) return -1;

        fseek(fp, 0, SEEK_SET);
	    nRead = fread(byteBuf, 1, fileSize, fp);
	    fclose(fp);
        return (int)nRead;
    }
    return -1;
}

void DisplayFontAsRowScan(AleGetStringFontInfo *AInfo, GFX_DIMEN dstx, GFX_DIMEN dsty, GFX_DIMEN width, GFX_DIMEN height, GFX_DIMEN src_y_offset, DRW_CONTEXT_ID dst_drwctx)
{
    short   x, y, idx, xEnd, yEnd;
    unsigned char bitPos;
    bool adjust = false;
    bool first = false;
    int y_offset = src_y_offset;
    AleFontMetrics *fm = AInfo->FontMetrics;
    char *fontBuffer = AInfo->FontBuffer ;


    xEnd = fm->outBufWidth;
    yEnd = fm->outBufHeight;
    

    XPoints_dmy *points = (XPoints_dmy*)malloc(sizeof(XPoints_dmy)* (fm->outBufHeight * fm->horiAdvance));
    int npoints = 0;
    short y_init = 0;

//========================================================
//[NSV3 Porting] Added to adjust the string height
//========================================================
#ifdef _LINUX
	//keeping scr_y_offset value as it is for font size 125
	//and incrementing font for font size 255
	//other than 125 and 255 font size(8,16,24,48,72) from buffer it is observed that
	//The fonts with 'actual font buff data height' is equal to calculated 'actual height(ActBuffHeight)'
	//then the string of that fonts shifts downwards and 
	//fonts which actual font buff data height is not equal to calculated 'actual height(ActBuffHeight)'
	//its strings draws correctly.
    y = 0;
    if(fontheight != 125)
    {
		while(y < yEnd){
			for (x=0, idx=0, bitPos=0x80; x < fm->horiAdvance; x++)
			 //for (x=0, idx=0, bitPos=0x80; x < xEnd; x++)
			 {
				 if (fontBuffer[y*AInfo->BufferRowByteTotal + idx] & bitPos) {
				 	 //first line detected which has non zero values
					 if(!first){
					 	//calculated y value to check the last line 
						//whether non zero data present on last line 
						 y += ActBuffHeight-1;
						 first = true;
					 }
					 else{
						 adjust = true;						 
					 }
					 break;
				 }
				 bitPos >>= 1;
				 if (bitPos == 0)
				 {
					 idx++;
					 bitPos = 0x80;
				 }
			 }
			y++;
			if(adjust)
				break;
		}
		if(!adjust)
			y_offset = src_y_offset + 1;
    }
    if(fontheight == 255)
    	y_offset = src_y_offset + 1;
#endif/*_LINUX*/		

    for (y=0; y < yEnd; y++)
    {
    	// [NSV3 Porting]: changes for moving message display
        for (x=0, idx=0, bitPos=0x80; x < fm->horiAdvance; x++)
        //for (x=0, idx=0, bitPos=0x80; x < xEnd; x++)
        {
            if (fontBuffer[y*AInfo->BufferRowByteTotal + idx] & bitPos) {
            	if (y_init == 0)
            		y_init = y;
            	points[npoints].x = x+dstx;
		//====================================================
		// [NSV3 Porting] planio 231,232 changes for font printing 
		//====================================================
				
#ifdef _LINUX
				points[npoints].y = y - (y_offset) + dsty;//y - (src_y_offset) + dsty;							//[NSV3 Porting] Defect ID:9735/10106/10881 PLANIO 232
#else				
            	points[npoints].y = y - src_y_offset/2 + dsty + 2;
#endif
//            	points[npoints].y = y + dsty;
            	npoints++;
            }
            bitPos >>= 1;
            if (bitPos == 0)
            {
                idx++;
                bitPos = 0x80;
            }
        }
        //printf("\n");
    }

    DrawPoint(dst_drwctx, (void*)points, npoints );
    if(points != NULL)
    	free(points);
}

static int i = 0;
char *fontData = NULL;
static int setFontData()
{
	long    fileSize;
	if (i > 0)
		return 1;
	FILE   *fpFont=NULL;
	char fontfile_path[100] = "/fr0/font/MbGothic_JGB";
	if ((fpFont = fopen(fontfile_path, "rb")) == NULL)
	{
		printf("\nCannot open font file => %s\n", fontfile_path);
		return 1;   /* error exit */
	}
	fseek(fpFont, 0, SEEK_END);
	fileSize = ftell(fpFont);
	fseek(fpFont, 0, SEEK_SET);
	fclose(fpFont);
	fpFont = NULL;
	if ((fontData = (char*)calloc(fileSize, sizeof(char))) == NULL)
	{
		printf("\nInsufficient memory to load the whole font.");
		return 1;  /* error exit */
	}
	if (loadFile(fontfile_path, (unsigned char*)fontData, fileSize) < 0)
	{
		free(fontData);
		return 1;  /* error exit */
	}
	i++;
}

signed short AleGetStringFont_1(AleGetStringFontInfo *AInfo, unsigned int font_width, unsigned int font_height) {
#define __TESTING_MOBILE_FONT__
	FILE   *fpFont=NULL;
    int     i, kret, kscan;
    char    line[200], str[80];
    /* maximum length of input Unicode string */
    #define MAX_STR_LEN    1000
	//#define FONT_SIZE    16
    /* first, you must decide the size of display area */
    #define DISPLAY_WIDTH   170
    #define DISPLAY_HEIGHT   50
#define FONT_BUFFERSIZEX        (DISPLAY_WIDTH/8)
#define FONT_BUFFERSIZEY        DISPLAY_HEIGHT
    /* Bitmap buffer needed to store rendered result from layout engine */
    //unsigned char FontBuffer[FONT_BUFFERSIZEX * FONT_BUFFERSIZEY];
    /* Layout Engine
       ---------------------------------------- */
    char AleWorkBufferAllocated [2048+4];
    unsigned short unistr[MAX_STR_LEN + 1];
    unsigned short charpos[MAX_STR_LEN + 1];
    //char        MobileFont_wrk[256000];
    char        MobileFont_wrk[81920]; // As per value in MOBILE_FONT_WORK_BUF_SIZE
    TArFontInfo ArFontInfo; /* structures for accessing mobile font */
    //char fontfile_path[100] = "/home/ashish/jagadish/workspaces/Wrkspc_fonts_Sunday_1/Font20070710_R05/R05_J1.mbf";
    char fontfile_path[100] = "/fr0/font/MbGothic_JGB";
    char   *AleWorkBuffer;  /* working buffer for layout engine */
    long    fileSize;

   unsigned short bufsize;
    AleGetStringFontInfo getfont_info;  /* structure for retrieve font */
    AleFontMetrics fm;  /* Font metrics retrived for given string */

    setFontData();
    /* Open font file
       ------------------------ */
//    if ((fpFont = fopen(fontfile_path, "rb")) == NULL)
//    {
//        printf("\nCannot open font file => %s\n", fontfile_path);
//        return 1;   /* error exit */
//    }
//
//    /* Load all font file into memory
//    ---------------------------------------- */
//    fseek(fpFont, 0, SEEK_END);
//    fileSize = ftell(fpFont);
//    fseek(fpFont, 0, SEEK_SET);
//    fclose(fpFont);
//    fpFont = NULL;
//
//    if ((fontData = (char*)calloc(fileSize, sizeof(char))) == NULL)
//    {
//        printf("\nInsufficient memory to load the whole font.");
//        return 1;  /* error exit */
//    }
//
//    if (loadFile(fontfile_path, (unsigned char*)fontData, fileSize) < 0)
//    {
//        free(fontData);
//        return 1;  /* error exit */
//    }

/* Initialize Font Engine & Layout Engine:
     Case B: if you are using Mobile font.
   ---------------------------------------------------------------------------------------- */
     /* Start Mobile Font
        -------------------------------- */
    memset(&ArFontInfo, 0, sizeof(ArFontInfo));

    ArFontInfo.WorkBuff = (BI_BYTE*)MobileFont_wrk; /*  working buffer */
    ArFontInfo.WorkBuffSize = sizeof(MobileFont_wrk); /*  buffer size */

    ArFontInfo.GetDataFunc.Mode = BI_GET_DATA_ROM_MODE;
    ArFontInfo.RomCount = 0;  /* auto scan */
    ArFontInfo.GetDataFunc.Instance = fontData+120;

    kret = ArInitFont(&ArFontInfo);
    if (kret > 0)  /* mobile font initialize success */
    {
        /* try to set font  */
        ArFontInfo.ID = ArFontInfo.FontIDList[0];//(BI_UINT16)41026;//ArFontInfo.FontIDList[0];
        /* font ID will be found in font package. now we select the first available.*/

        ArFontInfo.CharSet = BI_SET_CHARSET_UNICODE;
        ArFontInfo.Style = BI_STYLE_REGULAR;
        ArFontInfo.OutputFormat = BI_OUTPUT_FORMAT_NORMAL_BITMAP;

        ArFontInfo.GrayLevel = BI_SET_GRAY_MONOCHROME;  /* monochrome */

        ArFontInfo.Width = font_width;   /* font width */
        ArFontInfo.Height = font_height;  /* font height */
        kret = ArSetFont(&ArFontInfo);

        if (kret >= 0)
              ; /* set font success */
            else  /* fail to set font */
             {
            printf("\nCannot engage Mobile font: ArSetFont() failed:");
            printf("\nerror code (see bi_error.h  BI_ERROR_xxx): %d", kret);
            //goto exit_; /* error exit */
        }
    }
    else  /* Mobile font initializaton failure */
    {
        switch (kret)
        {
        case BI_ERROR_INSUFFICIENT_WORKING_BUFFER:
            printf("\nCannot initialize Mobile font: ArInitFont() failed:");
            printf("\n  Insufficient working buffer. Please increase size of MobileFont_wrk[].");
            printf("\n  For more information, please see manual of Mobile font..");
            /*
               working buffer insufficient: you should increase the size of MobileFont_wrk []
            */
            break;
        default:
            printf("\nCannot engage Mobile font: ArInitFont() failed");
            printf("\n error code (see bi_error.h  BI_ERROR_xxx): %d", kret);
        }

        //goto exit_; /* error exit */
    }

    /* Start Layout Engine (with Mobile font)
    -------------------------------- */
    AleWorkBuffer = AleWorkBufferAllocated;

//    /* Move working buffer start address to 32-bit aligned */ //Testing
    if (((ALE_UINT32)(*(ALE_UINT32*)AleWorkBuffer)) % 4 != 0)
        AleWorkBuffer += 4 - ((ALE_UINT32)(*(ALE_UINT32*)AleWorkBuffer)) % 4;
//
    bufsize = (unsigned short)(AleWorkBufferAllocated + sizeof(AleWorkBufferAllocated) - AleWorkBuffer);

    kret = AleReset(AleWorkBuffer, bufsize, GetMobileFontAleInterface(), (char*)&ArFontInfo);

    if (kret < 0)
    {
        switch(kret)
        {
        case ALE_ERROR_WORKBUFFER :
            printf("Layout Engine: have not enough memory for WorkBuffer!");
            break;
        case ALE_ERROR_DATATYPE:
            printf("Data type (char, short, int, long) of C compiler does not match Arphic's setting");
            printf("Please change compiler setting or contact Arphic.");
            break;
        default:
            printf("Layout Engine: initialize failure: error code %d\n", kret);
            printf("For error code, see aleuser.h ALE_ERROR_xxxx\n");
        }

        //goto exit_; /* error exit */
    }

    /* set the '?' to replace "missing character", you can chenge '?' to other symbol */
    /* AleSetDefaultChar(0x3f, AleWorkBuffer); */


   /* Get Font & Display
      -------------------------------------------------------- */
    //sscanf (str, "%hx", unistr + 0 );
    unistr[0] = 0x0032;

       memset (&getfont_info, 0, sizeof (getfont_info));

//        getfont_info.CodeType = AInfo->CodeType; //1;  /* use Unicode */
//        getfont_info.String = AInfo->String; //unistr;  /* Address of code (Unicode) array */
//        getfont_info.FontMetrics = AInfo->FontMetrics; //&fm;
//        getfont_info.CharFontBuffer = AInfo->CharFontBuffer; //NULL;  /* generally, send NULL. see manual for more info. */
//        getfont_info.CharSpace = AInfo->CharSpace; //0;    /* space between characters. send 0 in general case. */
//        getfont_info.CharPosition = AInfo->CharPosition; //NULL;
//        getfont_info.DoNotClearBuffer = AInfo->DoNotClearBuffer; //0;
//        getfont_info.StartX = AInfo->StartX; //0;
//        getfont_info.StartY = AInfo->StartY; //0;
//
//        getfont_info.FontBuffer = AInfo->FontBuffer; // (char*)FontBuffer;
//        getfont_info.BufferRowByteTotal = AInfo->BufferRowByteTotal; // FONT_BUFFERSIZEX;
//        getfont_info.BufferColumnByteTotal = AInfo->BufferColumnByteTotal; // FONT_BUFFERSIZEY;

        getfont_info.CodeType = 1;  /* use Unicode */
        getfont_info.String = AInfo->String; //unistr;  /* Address of code (Unicode) array */
        getfont_info.FontMetrics = AInfo->FontMetrics; //&fm;
        getfont_info.CharFontBuffer = NULL;  /* generally, send NULL. see manual for more info. */
        getfont_info.CharSpace = 0;    /* space between characters. send 0 in general case. */
        getfont_info.CharPosition = NULL;
        getfont_info.DoNotClearBuffer = 0;
        getfont_info.StartX = 0;
        getfont_info.StartY = 0;

        getfont_info.FontBuffer = AInfo->FontBuffer; // (char*)FontBuffer;
        getfont_info.BufferRowByteTotal = AInfo->BufferRowByteTotal; //FONT_BUFFERSIZEX;
        getfont_info.BufferColumnByteTotal = AInfo->BufferColumnByteTotal; //FONT_BUFFERSIZEY;

        kret = AleGetStringFont(&getfont_info, AleWorkBuffer);

        if (kret == ALE_SUCCESS_GETFONT)
        {}
}

