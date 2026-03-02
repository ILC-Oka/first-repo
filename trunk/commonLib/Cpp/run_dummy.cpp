//run.hのダミー関数
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.18	Ver 02.01	Agiliad Technologies
// ============================================================================
#include "runv3commoninclude.h"
#include "img_cache.h"
#include "finsgateway_dummy.h"
#include "C200com.h"
#include "VLC_WIN.h"
#include "VLCM.h"
#include "ComuConf.h"
#include "AptComDef.h"
#ifdef NB_V1
extern "C" int initFRAM(void);
#ifdef max
#undef max
#endif
#ifdef min
#undef min
#endif
#endif
#include "CacheManager.h"
#include "Comparison.h"
//#include <gdk-pixbuf/gdk-pixbuf.h>
//#include <gdk-pixbuf-xlib/gdk-pixbuf-xlib.h>
#include <glib.h>
#include <string>
#include <algorithm>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xresource.h>
#include <Imlib2.h>
#include <stdlib.h>
//#include <stdio.h>
//#include <stdlib.h>
#include <../../image_cache/transparent_configuration_handler.hpp>

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#if defined(_DEBUG) && 0
#define DEBUG_ONLY(a) a
#else
#define DEBUG_ONLY(a)
#endif

#define _TO_RGB555_LE(r,g,b) ((((r)&0xf8)<<7)|(((g)&0xf8)<<2)|(((b)>>3)&0x1f))
#define COLOR_RESHIFT(color) (((color&0x7C00)<<9) | ((color&0x3E0)<<6) | ((color&0x1F)<<3))

/* Which is correct? In RUN, the above was used, but a compile-time error occurs */
#define	LSWAP(a)	((((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24)))
#define SSWAP(b)	((b & 0xff00)>>8)|((b & 0x00ff)<<8)//(((b>>8)&0xff00)|((b<<8)&0xff))
//#if 0
//#define	LSWAP(a)	((unsigned long)(((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24)))
//#define SSWAP(a)	((unsigned short)((a>>8)&0xff)|((a<<8)&0xff00))
//#else
//#define	SSWAP(a)	(unsigned short)( (*((unsigned char *)(a)+1) << 8) | *(unsigned char *)(a) )
//#define	LSWAP(a)	(unsigned long)( (*((unsigned char *)(a)+3) << 24) | (*((unsigned char *)(a)+2) << 16 ) | (*((unsigned char *)(a)+1) << 8) | *(unsigned char *)(a) )
//#endif

/* ptr must be unsigned char * */
/* Also in BmpOs.9.h, get8 () etc is prototype declared, or the macro like
I am there but I would like to do it with a function */
#if 0
#define	get8(ptr)	 (*(unsigned char *)ptr++)
#define	get16(ptr)	((get8( ptr) <<  8) | get8( ptr))
#define	get32(ptr)	((get16(ptr) << 16) | get16(ptr))
#endif

#define get8(p)			(u_int8)get_data_func(p,1)
#define get16(p)		(u_int16)get_data_func(p,2)
#define get32(p)		(u_int32)get_data_func(p,4)

//==============================================
//[NSV3 Porting]:added for transparency handling
//==============================================
#ifdef _LINUX
static transparent_configuration_handler *tch = NULL;
int img_trans_init();
uint32_t get_transparent_color(const char *filepath);
#endif

u_int32 get_data_func(unsigned char **ptr,int lcnt){
	u_int32 d1,i;
	unsigned char *data ;

	data = *ptr ;	d1 = 0 ;

	for(i=0;i<lcnt;i++){
		d1 = d1 << 8 ;
		d1 |= *data & 0xff ;
		data++;
	}
	*ptr = data ;
	return d1;
}
//===================================
// [NSV3 Porting] removed since not used
//===================================
#ifndef _LINUX
Pixmap BitPixmap;
#endif
//struct BitMap
typedef struct
{
  short Type;
  long Size;
  short Reserve1;
  short Reserve2;
  long OffBits;
  long biSize;
  long biWidth;
  long biHeight;
  short biPlanes;
  short biBitCount;
  long biCompression;
  long biSizeImage;
  long biXPelsPerMeter;
  long biYPelsPerMeter;
  long biClrUsed;
  long biClrImportant;
}BitMapHeader;

typedef struct {
	u_int8	blue;
	u_int8	green;
	u_int8	red;
	u_int8	nada;
} RGB;


BitMapHeader Header;
BitMapHeader bmp;
/**	GObjectのラッパー
 * 	@param T GObjectの派生型
*/
template<class T> class GObjectPtr
{
public:
	GObjectPtr(T* p = NULL) : pObject(p)
	{
		if(pObject)
		{
			g_object_ref(pObject);
		}
		DEBUG_ONLY( AssertValid() );
	}
	
	GObjectPtr(const GObjectPtr& rhs) : pObject(NULL)
	{
		DEBUG_ONLY( AssertValid() );
		DEBUG_ONLY( rhs.AssertValid() );
		GObjectPtr(rhs.pObject).swap(*this);
	}
	
	~GObjectPtr()
	{
		DEBUG_ONLY( AssertValid() );
		if(pObject)
		{
			g_object_unref(pObject);
			pObject = NULL;
		}
	}
	
	GObjectPtr& operator=(const GObjectPtr& rhs)
	{
		DEBUG_ONLY( AssertValid() );
		DEBUG_ONLY( rhs.AssertValid() );
		GObjectPtr(rhs).swap(*this);
		DEBUG_ONLY( AssertValid() );
		DEBUG_ONLY( rhs.AssertValid() );
	}
	
	GObjectPtr& operator=(T* p)
	{
		DEBUG_ONLY( p == NULL || G_IS_OBJECT(p) );
		GObjectPtr(p).swap(*this);
		DEBUG_ONLY( AssertValid() );
	}
	
	
	T* operator->() {return pObject;}
	operator T*() {return pObject;}

	//NULLポインタとの比較
	bool operator==(int p) {assert(!p); return pObject == NULL;}
	bool operator!=(int p) {assert(!p); return pObject != NULL;}

private:
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	void swap(GObjectPtr& rhs)
#else
	GObjectPtr& swap(GObjectPtr& rhs)
#endif
	{
		std::swap(pObject, rhs.pObject);
	}
	
#ifdef _DEBUG
	void AssertValid() const
	{
		if(pObject)
		{
			assert( G_IS_OBJECT(pObject) );
		}
	}
#endif
	
private:
	T* pObject;
};
#ifndef _LINUX
typedef GObjectPtr<GdkPixbuf> GdkPixbufPtr;
#endif

/**	画像をキャッシュするときのキー
 */
struct PixbufKey
{
	std::string name;	//ファイル名
	unsigned width;	//幅
	unsigned height;	//高さ
#ifdef NB_V1
	bool is_org_size;
#endif

	bool operator<(const PixbufKey& rhs) const
	{
#ifdef NB_V1
		MEMBER_LESS_IMPL4(name, width, height, is_org_size);
#else
		MEMBER_LESS_IMPL3(name, width, height);
#endif
	}
};
#ifndef _LINUX
typedef CacheManager<PixbufKey, GdkPixbufPtr, 125> GdkPixbufCache;
#endif

//=================================================
//[NSV3 Porting]: Added for transparency handling
//=================================================
#ifdef _LINUX
int img_trans_init()
{
	if ( tch == NULL ) {
		tch = new transparent_configuration_handler();
		if ( tch == NULL ) {
			return 0; //FALSE
		}
		tch->init();
	}
    return 1; //TRUE
}

uint32_t get_transparent_color(const char *filepath)
{
	return(tch->get_transparent_color(filepath));
}
#endif


/****************************************************************************/
/*  外部変数定義															*/
/****************************************************************************/
extern C200HCM_GLOBALS 	*pC200Hg;
extern CM_GLOBALS 		*pcmg;
extern COMMON_DATA		*wincmn;

static void GetJpgImageSize(char* filename, int* width, int* height){
	FILE *f=fopen(filename,"rb");
	if (f==0) return;
	fseek(f,0,SEEK_END);
	long len=ftell(f);
	fseek(f,0,SEEK_SET);
	if (len<24) {
		fclose(f);
	}
	// Strategy:
	// reading JPEG dimensions requires scanning through jpeg chunks
	// In all formats, the file is at least 24 bytes big, so we'll read that always
	unsigned char buf[24];
	fread(buf,1,24,f);

	// For JPEGs, we need to read the first 12 bytes of each chunk.
	// We'll read those 12 bytes at buf+2...buf+14, i.e. overwriting the existing buf.
	if (buf[0]==0xFF && buf[1]==0xD8 && buf[2]==0xFF && buf[3]==0xE0 && buf[6]=='J' && buf[7]=='F' && buf[8]=='I' && buf[9]=='F')
	{	long pos=2;
		while (buf[2]==0xFF)
		{ if (buf[3]==0xC0 || buf[3]==0xC1 || buf[3]==0xC2 || buf[3]==0xC3 || buf[3]==0xC9 || buf[3]==0xCA || buf[3]==0xCB) break;
		  pos += 2+(buf[4]<<8)+buf[5];
		  if (pos+12>len) break;
		  fseek(f,pos,SEEK_SET);
		  fread(buf+2,1,12,f);
		}
	}
	fclose(f);

	// JPEG: (first two bytes of buf are first two bytes of the jpeg file; rest of buf is the DCT frame
	if (buf[0]==0xFF && buf[1]==0xD8 && buf[2]==0xFF)
	{
		*height = (buf[7]<<8) + buf[8];
		*width = (buf[9]<<8) + buf[10];
	}
}

void  OpelogQuit(void*)
{
	return ;
}

DllExport void WINAPI PNLCommandLine(PPANEL_RUN_GLOBAL prgGlobal, LPTSTR pszCmd)
{
	return ;
}


short InitCom(PPANEL_RUN_GLOBAL pprgGlobal)
{
	int	i;

	/************************************************************************/
	/* 各通信用領域をアロケートする											*/
	/************************************************************************/
	if(pC200Hg==NULL)
	{
		pC200Hg = (C200HCM_GLOBALS*)LinkData2C200HGlobals( &i );
		memset(pC200Hg, 0x00, sizeof(C200HCM_GLOBALS));
  	}
  	
	if(pcmg==NULL){
		pcmg    = (CM_GLOBALS*)LinkData2CmGlobals( &i );
	}

#ifdef NB_V1 //デバック用
	if ( pC200Hg->hfCom != (HANDLE)NULL ){
#else
	if ( pC200Hg->hfCom != (HANDLE)0 ){
#endif
		return 0;
	}

	/// NSV7 RUNのIDをFgwAPT.iniから取得
	char cData[128];
	int nUnitID=UNIT_ADDR_RUN;
	GetIniData( CmuIni[39], cData );
	nUnitID = atoi( cData );
	/************************************************************************/
	/* FinsGatewayをオープンする											*/
	/************************************************************************/
#ifdef NB_V1
	initFRAM();
#endif
#ifdef _LINUX
	Fins_requestVersion( 1, 0 );
	pC200Hg->hfCom = Fins_new( nUnitID, UNIT_NAME_RUN );

#ifdef NB_V1 //デバック用
	if ( pC200Hg->hfCom == (HANDLE)NULL )
#else
	if ( pC200Hg->hfCom == (HANDLE)0 )
#endif
	{
		pC200Hg->hfCom = (HANDLE)-1;
		unexpected( "Fins_new ERROR", 0 );
		return -1;
	}
#endif //_LINUX
	/************************************************************************/
	/* 内部メモリー用オープン($B,$W,$SB,$SW,$TR,$L)							*/
	/************************************************************************/
	for(i=0;i<MAX_PTMEM_NUM;i++) {
		VLA_EvntOpen(i);
	}
	/************************************************************************/
	/* エラースタック初期化													*/
	/************************************************************************/
#ifndef _LINUX
	FgwError_new();
#endif //_LINUX

	PNLReadConfig(pprgGlobal);/* APT20-224: スタート時のcsvファイル読出しエラーでbeepがならない　VLA_ExSendMsgから移動してきました  2002.01.30 木村 */

#ifndef _LINUX
	if ( pcmg->sDebug2 ) {		/*	デバッグモード	*/
		/* ﾒｯｾｰｼﾞﾛｸﾞﾋﾞｭｰ用 */
		FgwMsgLog_new();
		FgwMsgLog_addCaptureUnit(UNIT_ADDR_RUN);
	}
#endif //_LINUX

	/************************************************************************/
	/* todo 1. CPROC用イベントID取得										*/
	/************************************************************************/
	pC200Hg->hfCproc = Cproc_new( UNIT_ADDR_RUN, CPROC_ERROR_EVENT );
	if ( pC200Hg->hfCproc == NULL ){
		return -1;
	}
	return(0);
}			

int PNLGetCaptureFile(
	PPANEL_RUN_GLOBAL	pprgGlobal,
	TCHAR				*pszFileLT,
	TCHAR				*pszFileLB,
	TCHAR				*pszFileRT,
	TCHAR				*pszFileRB )
{
	return 0;
}

void PNLReDispVideo( PPANEL_RUN_GLOBAL pprgGlobal )
{
	return ;
}

void DrawPixel(AGSWINDOW_SYS *agsGS, int x, int y, int width,int height,unsigned long color)
{
	XSetForeground(agsGS->drwctx().getDrawable().GetDisplay(),agsGS->drwctx().get(),color);
	XFillRectangle(agsGS->drwctx().getDrawable().GetDisplay(),agsGS->drwctx().getDrawable().get(),agsGS->drwctx().get(),x,y,width,height);
	//XFlush(agsGS->drwctx().getDrawable().GetDisplay());
}

error_code	bmp_to_pixmap( AGSWINDOW_SYS *agsGS,char *start_ptr, BOOLEAN normalbmp,rect *R){
	u_int32		i,j,n;
	u_int32		count;
	u_int32		bmp_line_size;			/* row length, in bytes */
	u_int32		r_mask_tmp = 0, g_mask_tmp, b_mask_tmp;
	u_int32		colors;
	u_int16		temp_data1, temp_data2;
	RGB			rgb;
	unsigned char		*temp, *temp2, *temp3;
	char		convert = FALSE;
	u_int16		colortable[256];
	u_int32		*stemp;
	unsigned char		*ptr;
	error_code	ec;
	//Pixmap Pxmp;
	int depth;
	int h_count,w_count,bi_PxCnt, wcnt;
	unsigned char PxlVal;
	unsigned long color;

	ptr = (unsigned char *)start_ptr;

	bmp.Type = get16( &ptr );
	/* verify it looks like a bmp file */
	switch( bmp.Type ){
		case 0x424d:	convert = TRUE;		break;	/* BMP file, little endian */
		case 0x4d42:  /* convert = FALSE; break; *//* BMP file, big endian Actually can not be used */
		default:									/* Not a BMP file */
		#ifdef DBG
			fprintf( stderr, "bmp_to_dmap:  not BMP format[%04X].\n" , bmp.type);
		#endif
			return 1;
	}

	/* pull more header values from the image */

	bmp.Size			= get32( &ptr );
	bmp.Reserve1		= get16( &ptr );
	bmp.Reserve2		= get16( &ptr );
	bmp.OffBits			= get32( &ptr );
	bmp.biSize			= get32( &ptr );
	bmp.biWidth			= get32( &ptr );
	bmp.biHeight		= get32( &ptr );
	bmp.biPlanes		= get16( &ptr );
	bmp.biBitCount		= get16( &ptr );
	bmp.biCompression	= get32( &ptr );
	bmp.biSizeImage		= get32( &ptr );
	bmp.biXPelsPerMeter	= get32( &ptr );
	bmp.biYPelsPerMeter	= get32( &ptr );
	bmp.biClrUsed		= get32( &ptr );
	bmp.biClrImportant	= get32( &ptr );

	/* convert that big endian/little endian stuff (if necessary) */
	if ( convert )
	{
		bmp.Type				= SSWAP( bmp.Type );
		bmp.Size				= LSWAP( bmp.Size );
		bmp.OffBits				= LSWAP( bmp.OffBits );
		bmp.biSize				= SSWAP( bmp.biSize );
		bmp.biWidth				= LSWAP( bmp.biWidth );
		bmp.biHeight			= LSWAP( bmp.biHeight );
		bmp.biPlanes			= SSWAP( bmp.biPlanes );
		bmp.biBitCount			= SSWAP( bmp.biBitCount );
		bmp.biCompression 		= LSWAP( bmp.biCompression );
		bmp.biSizeImage			= LSWAP( bmp.biSizeImage );
		bmp.biXPelsPerMeter 	= LSWAP( bmp.biXPelsPerMeter );
		bmp.biYPelsPerMeter		= LSWAP( bmp.biYPelsPerMeter );
		bmp.biClrUsed			= LSWAP( bmp.biClrUsed );
		bmp.biClrImportant		= LSWAP( bmp.biClrImportant );
	}

	/* parse bmp header info */
	/*bmp_show_info(&bmp);*/

	/* "colors" means the number of the palette colors */
	if ( bmp.biClrUsed == 0 ) {		/* 0 = means all colors used, so set */
		if(bmp.biBitCount > 8 ){
			colors = 0;
		}else{
			colors = 1<<bmp.biBitCount;	/* that from the bitcount */
		}
	} else {
		colors = bmp.biClrUsed;		/* else just use the color value */
	}

	/* check to see if it's something we can deal with */

	if ( bmp.biPlanes != 1 ) {
#ifdef DBG
		fprintf( stderr, "bmp_to_dmap:	bitmap planes not supported.\n" );
#endif
		return 2;
	}

/* Optimized color mask BMP also supported 2003-01-20 */
	if (( bmp.biCompression != 0 ) && (bmp.biCompression !=3)) {
#ifdef DEG
		fprintf( stderr, "bmp_to_dmap:	compressed BMP images not supported.\n" );
#endif
		return 3;
	}

	if(bmp.biSizeImage != 0) {
		bmp_line_size = bmp.biSizeImage / bmp.biHeight ;		/* BMP image bytes per row */
	}

	/* now we fill out some drawmap structure items */

	switch( bmp.biBitCount ) {
		case 1:							/* 1 bit per pixel (black and white) */
//			if (normalbmp == 0) {
//				gfx_set_dmap_size( dmap, GFX_CM_1BIT, bmp.width, bmp.height );
//			} else {
//				/*gfx_set_dmap_size( dmap, GFX_CM_RGB555| 0x80000000, bmp.width, bmp.height );*/
//				gfx_set_dmap_size( dmap, GFX_CM_RGB555| 0xac000000, bmp.width, bmp.height );
//			}
			if(bmp.biSizeImage == 0){
				bmp_line_size = ((bmp.biWidth + 31) / 32) * 4;
			}
			break;

		case 8:							/* 8 bits per pixel (256 colors) */
			/*gfx_set_dmap_size( dmap, GFX_CM_RGB555| 0x80000000, bmp.width, bmp.height );*/
			//gfx_set_dmap_size( dmap, GFX_CM_RGB555| 0xac000000, bmp.width, bmp.height );
			if(bmp.biSizeImage == 0){
				bmp_line_size = ((bmp.biWidth + 3) / 4) * 4;
			}
			break;

		case 16:
			/*gfx_set_dmap_size( dmap, GFX_CM_RGB555| 0x80000000, bmp.width, bmp.height );*/
			//gfx_set_dmap_size( dmap, GFX_CM_RGB555| 0xac000000, bmp.width, bmp.height );
			if(bmp.biSizeImage == 0){
				bmp_line_size = ((bmp.biWidth * 2 + 3) / 4) * 4;
			}
			break;

		case 24:
			/*gfx_set_dmap_size( dmap, GFX_CM_RGB555| 0x80000000, bmp.width, bmp.height );*/
			//gfx_set_dmap_size( dmap, GFX_CM_RGB555| 0xac000000, bmp.width, bmp.height );
			if(bmp.biSizeImage == 0){
				bmp_line_size = ((bmp.biWidth * 3 + 3) / 4) * 4;
			}
			break;

		default:
			return 4;
	}
	depth = DefaultDepth(agsGS->drwctx().getDrawable().GetDisplay(),DefaultScreen(agsGS->drwctx().getDrawable().GetDisplay()));
//===================================
// [NSV3 Porting] removed since it is not used
//===================================	
#ifndef _LINUX
	BitPixmap = XCreatePixmap(agsGS->drwctx().getDrawable().GetDisplay(),agsGS->drwctx().getDrawable().get(),
			bmp.biWidth,bmp.biHeight,depth);
#endif			
	count =	( bmp.biHeight * bmp.biWidth * (depth / 8) );

	/* Limit memory allocation maximum amount. A bitmap above 1.5 M is not necessary in practice. */
	/* The file size has already been secured, and after that it will secure dmap */
	if ( count > 1500000 ){
		return 5;
	}

	if ((bmp.biBitCount == 8) || (bmp.biBitCount == 1) && (normalbmp == 1)) {
	/* build color table RGB555*/
	for ( i=0 ; i<colors ; i++ ) {
		rgb.blue	= get8( &ptr );
		rgb.green	= get8( &ptr );
		rgb.red 	= get8( &ptr );
		rgb.nada	= get8( &ptr );
		//creates 16 bit color value with
		//MSB(15bit) = NA, 14-10 = R, 9-5 = G, 4-0=B
		colortable[i] = _TO_RGB555_LE(rgb.red, rgb.green, rgb.blue);
	}
#ifdef DBG
		printf("make pallete = %d\n", colors);
#endif
	}

	/* Only when RGB = 555, RGB = 565 is supported when there is an optimized color mask */
		if ((bmp.biCompression == 3) && (bmp.biBitCount == 16)){
/* 12 bytes Impression */
		r_mask_tmp = get32(&ptr); r_mask_tmp = LSWAP(r_mask_tmp);
		g_mask_tmp = get32(&ptr); g_mask_tmp = LSWAP(g_mask_tmp);
		b_mask_tmp = get32(&ptr); b_mask_tmp = LSWAP(b_mask_tmp);
#ifdef DBG
		printf("r_mask = %x\n",r_mask_tmp);
		printf("g_mask = %x\n",g_mask_tmp);
		printf("b_mask = %x\n",b_mask_tmp);
#endif
		if((r_mask_tmp != 0x00007C00) && (r_mask_tmp != 0x0000F800)) {
			return 5;
		}
		if((g_mask_tmp != 0x000003E0) && (g_mask_tmp != 0x000007E0)) {
			return 5;
		}
		if(b_mask_tmp != 0x0000001F) {
			return 5;
		}
	}

	XPoints_dmy *zeroes_array = (XPoints_dmy*)malloc(sizeof(XPoints_dmy)* (bmp.biWidth*bmp.biHeight));
	XPoints_dmy *ones_array = (XPoints_dmy*)malloc(sizeof(XPoints_dmy)* (bmp.biWidth*bmp.biHeight));
	int zeron = 0;
	int onen = 0;

	ptr = (unsigned char *)(start_ptr + bmp.OffBits);
	/* upon entry, "ptr" points to the start of the BMP image data */
	/* we make "temp" point to the last row of pixel memory */
	unsigned long foreground = 0;
	unsigned long background = 0;
#ifndef _LINUX
	unsigned long pxl_cnt = bmp.biSizeImage - bmp.OffBits;
#else
	unsigned long pxl_cnt = 0;		//[NSV3 Porting] : for Tag check screen labels
	if((bmp.biHeight * bmp.biWidth) > (bmp.biSizeImage - bmp.OffBits))
	{
		pxl_cnt = bmp.biHeight * bmp_line_size;
	}
	else
	{
		pxl_cnt = bmp.biSizeImage - bmp.OffBits;
	}
#endif
	unsigned long pxl_cnt_1 = 0, pxl_cnt_2 = 0;
	bool exit_loop = false;
//===================================================================
// [NSV3 Porting] CXDdata Transfer bmp background colour correction
//===================================================================
#ifdef _LINUX
	unsigned long color_temp;
	bool first_clr=false;
#endif/*_LINUX*/
	switch(bmp.biBitCount)
	{
	case 1:
		temp = ptr;

//		agsGS->drwctx().GetForeground(&foreground);
//		agsGS->drwctx().GetBackground(&background);
		foreground = agsGS->pix[agsGS->font_color_idx];
		background = agsGS->pix[agsGS->trans_color_idx];
		for(h_count = bmp.biHeight-1; h_count >= 0; h_count-- )
		{
			if(normalbmp == 0) /* 1 bit per pixel (black and white) */
			{
				wcnt = 0;
				for(w_count = 0; w_count < (int)(bmp.biWidth/8); w_count++)
				{
					PxlVal = *temp;
					for(bi_PxCnt = 0; bi_PxCnt < 8; bi_PxCnt++)
					{
						if((PxlVal & (0x80 >> bi_PxCnt)) == 0) {
							//color = foreground;//0xff000000;
							zeroes_array[zeron].x = (R->Xmin + wcnt);
							zeroes_array[zeron].y = (R->Ymin +h_count);
							zeron++;
						}
						else {
							//color = background;//0xffffffff;
							ones_array[onen].x = (R->Xmin + wcnt);
							ones_array[onen].y = (R->Ymin +h_count);
							onen++;
						}
						//DrawPixel(agsGS, (R->Xmin + wcnt), (R->Ymin +h_count), 1,1,color);

						wcnt++;
					}
					temp++;
				}

				if((bmp.biWidth % 8) != 0)
				{
					PxlVal = *temp;
					for(bi_PxCnt = 0; bi_PxCnt < (bmp.biWidth % 8); bi_PxCnt++)
					{
						if((PxlVal & (0x80 >> bi_PxCnt)) == 0) {
							//color = foreground;//0xff000000;
							zeroes_array[zeron].x = (R->Xmin + wcnt);
							zeroes_array[zeron].y = (R->Ymin +h_count);
							zeron++;
						}
						else {
							//color = background;//0xffffffff;
							ones_array[onen].x = (R->Xmin + wcnt);
							ones_array[onen].y = (R->Ymin +h_count);
							onen++;
						}
						//DrawPixel(agsGS, (R->Xmin + wcnt), (R->Ymin +h_count), 1,1,color);
						wcnt++;
					}
				}
				ptr = ptr + bmp_line_size;
				temp = ptr;
			}
			else/* 1 bit per pixel Set to 16 bits */
			{
				wcnt = 0;
				for(w_count = 0; w_count < bmp_line_size; w_count++)
				{
					PxlVal = *temp;
					for(bi_PxCnt = 0; bi_PxCnt < 8; bi_PxCnt++)
					{
						if((PxlVal & (0x80 >> bi_PxCnt)) == 0)
							temp_data1 = (u_int16)colortable[0];
						else
							temp_data1 = (u_int16)colortable[1];
						color = COLOR_RESHIFT(temp_data1);
						DrawPixel(agsGS, wcnt, h_count, 1,1,color);
						wcnt++;
					}
					temp++;
				}
				if((bmp.biWidth % 8) != 0)
				{
					PxlVal = *temp;
					for(bi_PxCnt = 0; bi_PxCnt < (bmp.biWidth % 8); bi_PxCnt++)
					{
						if((PxlVal & (0x80 >> bi_PxCnt)) == 0)
							temp_data1 = (u_int16)colortable[0];
						else
							temp_data1 = (u_int16)colortable[1];
						color = COLOR_RESHIFT(temp_data1);
						DrawPixel(agsGS, wcnt, h_count, 1,1,color);
						wcnt++;
					}
				}
				ptr = ptr + bmp_line_size;
				temp = ptr;
			}
		}
		if(normalbmp == 0) /* 1 bit per pixel (black and white) */
		{
			agsGS->drwctx().SetForeground(foreground);
			DrawPoint(agsGS, (void*)zeroes_array, zeron );
			if(agsGS->do_trans == 0)
			{
				agsGS->drwctx().SetForeground(background);
				DrawPoint(agsGS, (void*)ones_array, onen );
			}
		}
		break;
	case 8:
		temp = ptr;
#ifdef _LINUX		//Nsv3 porting: changes for Tag check screen labels
		for(h_count = (bmp.biHeight-1 + R->Ymin); (h_count >= R->Ymin); h_count--)
		{
			for(w_count = R->Xmin; w_count < (bmp.biWidth + R->Xmin); w_count++)
			{
#else
		for(h_count = bmp.biHeight-1; h_count >= 0; h_count++)
		{
			for(w_count = 0; w_count < bmp.biWidth; w_count++)
			{
#endif
				if(pxl_cnt_2 < pxl_cnt)
				{
					j = (int)(*temp & 0xff);
					temp_data1 = (u_int16)colortable[j];
					color = COLOR_RESHIFT(temp_data1);
//===================================================================
// [NSV3 Porting] CXDdata Transfer bmp background colour correction
//===================================================================
#ifdef _LINUX
					color=(((color & 0xff000000))|((color & 0xff0000)>>16)|((color & 0xff00))|((color & 0xff)<<16));
					if(!first_clr)
					{
						color_temp=color;
						first_clr=true;
					}
					if(color_temp!=color)
#endif/*_LINUX*/
						DrawPixel(agsGS, w_count, h_count, 1,1,color);
					temp++;
					pxl_cnt_2++;
				}
				else
				{
					exit_loop = true;
					break;
				}
			}
			if(exit_loop)
				break;
			ptr = ptr + bmp_line_size;
			pxl_cnt_1 += bmp_line_size;
			pxl_cnt_2 = pxl_cnt_1;
			temp = ptr;
		}
		break;
	case 16 :
		temp = ptr;
		for(h_count = bmp.biHeight-1; h_count >= 0; h_count--)
		{
			if((r_mask_tmp == 0) || (r_mask_tmp = 0x00007C00))/* No color mask or RGB 555 */
			{
				for(w_count = 0; w_count < bmp.biWidth; w_count++)
				{
					temp_data1 = ((u_int16)(*(temp+1)) << 8) + (u_int16)(*temp);
					temp += 2;
					color = COLOR_RESHIFT(temp_data1);
					DrawPixel(agsGS,w_count, h_count, 1,1,color);
				}
			}
			else/* Reduce RGB 565 G by 1 bit with color mask */
			{
				for(w_count = 0; w_count < bmp.biWidth; w_count++)
				{
					temp_data1 = (   ((u_int16)(*(temp+1)) << 7) |
									(((u_int16)(*temp) & 0x00C0) >>1) |
									( (u_int16)(*temp) & 0x001F) );
					temp = temp + 2 ;
					color = COLOR_RESHIFT(temp_data1);
					DrawPixel(agsGS,w_count, h_count, 1,1,color);
				}
			}
			ptr = ptr + bmp_line_size;			/* move to next BMP row */
			temp = ptr; 		/* move up to previous pixmem line */
		}
	    break;

	case 24:
		temp = ptr;
		for(h_count = bmp.biHeight-1; h_count >= 0; h_count--)
		{
			for(w_count = 0; w_count < bmp.biWidth; w_count++)
			{
				color = (((u_int32)((*(temp+2) & 0xff) << 16)) |
						 ((u_int32)((*(temp+1) & 0xff) << 8)) |
						 ((u_int32)(*temp & 0xff)));
				DrawPixel(agsGS, w_count, h_count, 1,1,color);
				temp += 3;
			}
		}
		ptr = ptr + bmp_line_size;
		temp = ptr;
		break;
	default : return 5;

	}
	if(zeroes_array)
		free(zeroes_array);
	if(ones_array)
		free(ones_array);	
return 0;
}

short GetMemBitMapVir2(AGSWINDOW_SYS *agsGS,
								void *pData, rect *r)
{
//===================================
// [NSV3 Porting] removed since it is not used
//===================================
#ifndef _LINUX
	XImage *img;
#endif	
	if(bmp_to_pixmap(agsGS,(char*)pData,0,r) != 0)
	{
//===================================
// [NSV3 Porting] removed since it is not used
//===================================	
#ifndef _LINUX
		XFreePixmap(agsGS->drwctx().getDrawable().GetDisplay(),BitPixmap);
#endif		
		return -2;
	}
//	XGetImage(agsGS->drwctx().getDrawable().GetDisplay(),BitPixmap,0,0,bmp.biWidth,bmp.biHeight,0xffffffff,ZPixmap);
//	XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),agsGS->drwctx().getDrawable().get(),agsGS->drwctx().get(),img,0,0,r->Xmin,r->Ymin,bmp.biWidth,bmp.biHeight);
//	XCopyArea(agsGS->drwctx().getDrawable().GetDisplay(),BitPixmap,
//			  agsGS->drwctx().getDrawable().get(),agsGS->drwctx().get(),0,0,bmp.biWidth,bmp.biHeight,
//			  r->Xmin,r->Ymin);
//	XFreePixmap(agsGS->drwctx().getDrawable().GetDisplay(),BitPixmap);
	//XDestroyImage(img);
	return 0;
}
void SetImageCache(unsigned long size)
{
	imlib_set_cache_size(size);
}

#ifdef NB_V1
static inline unsigned short ARGB8888_to_RGB565(uint32_t argb)
{
    // R,G,B をまとめてシフトとマスク
    return ( ((argb & 0x00F80000) >> 8) |   // R8→R5
             ((argb & 0x0000FC00) >> 5) |   // G8→G6
             ((argb & 0x000000F8) >> 3) );  // B8→B5
}

// スケーリングすると色が変化するので判定幅を持たせる
// ±1以内か判定
static inline int is_transparent_like565(uint16_t pix, uint16_t trans) {
    int r1 = (pix >> 11) & 0x1F;
    int g1 = (pix >> 5)  & 0x3F;
    int b1 = pix & 0x1F;

    int r2 = (trans >> 11) & 0x1F;
    int g2 = (trans >> 5)  & 0x3F;
    int b2 = trans & 0x1F;

    if (r1 < r2 - 1 || r1 > r2 + 1) return 0;
    if (g1 < g2 - 1 || g1 > g2 + 1) return 0;
    if (b1 < b2 - 1 || b1 > b2 + 1) return 0;
    return 1;
}


#endif

/**	指定されたBMPファイルを、指定された画面へ描画します。
* @param[in]	agsGS		描画先画面のGenifaハンドル
* @param[in]	szBmp		BMPファイル名（フルパス）
* @param[in]	pRect			表示矩形位置・サイズ
* @param[in]	option		BMP表示オプション
*							0x0001がONなら原寸表示（サポートしない）
*							0x0002がONなら透過色指定有り（サポートしない）
*							0x0004がONなら中央表示（サポートしない）
* @return 0:成功 -1:失敗
*/
int DrawBmp_SaveMem( AGSWINDOW_SYS *agsGS, char* szBmp, rect *pRect, WORD option )
{
	//画像を読み込んだオブジェクトをキャッシュするオブジェクト
#ifndef _LINUX
	//画像を読み込んだオブジェクトをキャッシュするオブジェクト
	static GdkPixbufCache bmp_cache;
	
	FILE *BMPFile = fopen (szBmp, "rb");
	if (BMPFile == NULL)
	return;

	memset(&Header, 0, sizeof(Header));
	fread(&Header.Type, 2, 1, BMPFile);
	fread(&Header.Size, 4, 1, BMPFile);
	fread(&Header.Reserve1, 2, 1, BMPFile);
	fread(&Header.Reserve2, 2, 1, BMPFile);
	fread(&Header.OffBits, 4, 1, BMPFile);
	fread(&Header.biSize, 4, 1, BMPFile);
	fread(&Header.biWidth, 4, 1, BMPFile);
	fread(&Header.biHeight, 4, 1, BMPFile);
	fread(&Header.biPlanes, 2, 1, BMPFile);
	fread(&Header.biBitCount, 2, 1, BMPFile);
	fread(&Header.biCompression, 4, 1, BMPFile);
	fread(&Header.biSizeImage, 4, 1, BMPFile);
	fread(&Header.biXPelsPerMeter, 4, 1, BMPFile);
	fread(&Header.biYPelsPerMeter, 4, 1, BMPFile);
	fread(&Header.biClrUsed, 4, 1, BMPFile);
	fread(&Header.biClrImportant, 4, 1, BMPFile);
	fclose(BMPFile);

	PixbufKey key;
	key.name = szBmp;
	if (option == 1){
		key.width = (int)Header.biWidth;
		key.height = (int)Header.biHeight;
	}
	else{
		key.width = pRect->Xmax - pRect->Xmin + 1;
		key.height = pRect->Ymax - pRect->Ymin + 1;
	}
	
	//[NSV3 Porting] : added temporary pixbuf pointer to get cached bmp in required size
	GdkPixbufPtr pPixbuf;  
	GdkPixbufPtr PixbufTemp;
	//キャッシュから画像オブジェクトを探索します
	DEBUG_ONLY(printf("bmp_cache: name=%s, width=%d, height=%d\n",
		key.name.c_str(), key.width, key.height));
	GdkPixbufCache::iterator p = bmp_cache.find(key);
	if( p != bmp_cache.end() )
	{
		DEBUG_ONLY(puts("bmp_cache: hit!!"));
		PixbufTemp = GdkPixbufCache::get_value(p);
	}
	else
	{
		DEBUG_ONLY(puts("bmp_cache: miss!"));
		//見つからなかったので、画像オブジェクトを新規に作成します
		GError* pError = NULL;
		PixbufTemp = gdk_pixbuf_new_from_file( szBmp, &pError );
		if( PixbufTemp == NULL )
		{
			DEBUG_ONLY(printf("gdk_pixbuf_new_from_file_at_scale(%s, %d, %d, false, NULL): failed: err=%s\n",
				szBmp, key.width, key.height, pError->message));
			return -1;
		}
		//作成したオブジェクトをキャッシュに保存
		bmp_cache.push( key, PixbufTemp );
	}
	pPixbuf = gdk_pixbuf_scale_simple(PixbufTemp, key.width, key.height,GDK_INTERP_BILINEAR);		
	//描画先のDrawableへ転送
	gdk_pixbuf_xlib_render_to_drawable(
		pPixbuf,
		agsGS->drwctx().getDrawable().get(),
		agsGS->drwctx().get(),
		0,
		0,
		pRect->Xmin,
		pRect->Ymin,
		key.width,
		key.height,
		XLIB_RGB_DITHER_NONE,
		0,
		0
		);
#else
#ifndef NB_V1



		unsigned int width, height;
		int TransColor = 0xFFFFFFFF; //used for transparency handling
		int xmin,ymin;//,disph,dispw;

		static Screen *scn = DefaultScreenOfDisplay(agsGS->drwctx().getDrawable().GetDisplay());
	    static int scrn = DefaultScreen(agsGS->drwctx().getDrawable().GetDisplay());
		static int dispw = DisplayWidth(agsGS->drwctx().getDrawable().GetDisplay(),scrn);
	    static int disph = DisplayHeight(agsGS->drwctx().getDrawable().GetDisplay(),scrn);
	    static Visual *vis = DefaultVisual(agsGS->drwctx().getDrawable().GetDisplay(),scrn);
	    imlib_context_set_display(agsGS->drwctx().getDrawable().GetDisplay());
	    imlib_context_set_visual(DefaultVisualOfScreen(scn));
	    imlib_context_set_colormap(DefaultColormapOfScreen(scn));

	    Imlib_Image img = NULL;
	    Imlib_Image img1 = NULL;
	    PixbufKey key;
//	    XImage *xImg;
	    int clr_Val=0;
	    char clrdata;
	    char *data2 = NULL;
	    unsigned int *data1 = NULL;
	    unsigned int * data3 = NULL;
	    int RowByteCnt,RowByteCntUpdate,OrgWd,OrgHt;

		//キャッシュの有無チェック
	    if (!is_cache(szBmp, key.width, key.height)) {
//			img = imlib_load_image(szBmp);
//=======================================================
// [NSV3 Porting] BMP file gets closed using immediately
//=======================================================
#ifdef _LINUX 
			//キャッシュに画像がない場合:画像の読み込み
	    	img = imlib_load_image_immediately(szBmp);
#else /*_LINUX*/
//	    	img = imlib_load_image_without_cache(szBmp);
#endif
			//画像が取得できれば
			if(img != NULL)
			{
			  imlib_context_set_image(img);
			  width = imlib_image_get_width();
			  height = imlib_image_get_height();
		      data1 = imlib_image_get_data();//Imlib2画像オブジェクトから生のピクセルデータを取得
			  data2 = (char *)data1;

			  //画像色順序の変換処理
		      int ColorCnt = width * height * 4;
			  while(clr_Val < ColorCnt)
			  {
				  clrdata = data2[clr_Val];
				  data2[clr_Val] =  data2[clr_Val + 2];
				  data2[clr_Val + 2] = clrdata;
				  clr_Val += 4;
			  }
			  //キャッシュ保存
			  cache_data(szBmp, width, height, data2);
			 // imlib_free_image();
			}
			else
				return 0;
	    }
	    else{ //画像がキャッシュにある場合、キャッシュから画像を取得
	    	 data2 = (char*)get_cache_data(szBmp, &width, &height);
	    	 if(data2 == NULL) return 0;
	    }
//		img = imlib_create_image_using_data(width,height,(unsigned int *)data2);
//		imlib_context_set_image(img);

		//Getting transparent color assigned to bmp file：透明色があれば透明色情報を取得(後でマスク処理する)
	    if(option & IMG_DRAW_TRANS)
	    	TransColor = get_transparent_color(szBmp);
		
	  	if (option == 1 || option == 3){
			//元サイズで表示する場合
	  		key.width = (int)width;
	  		key.height = (int)height;
	  		data3 = (unsigned int*)data2;
	  	}
	  	else{
			//画像のサイズ変換
	  		key.width = pRect->Xmax - pRect->Xmin + 1;
	  		key.height = pRect->Ymax - pRect->Ymin  + 1;
			// 元画像データからImlib画像オブジェクトを作成
			img = imlib_create_image_using_data(width,height,(unsigned int *)data2);
			imlib_context_set_image(img);
			//指定サイズにスケーリングした新しい画像を作成
		    img1 = imlib_create_cropped_scaled_image(0,0,width,height,key.width,key.height);
		    imlib_context_set_image(img1);
		    data3 = imlib_image_get_data();
	  	}
	  	RowByteCnt = key.width * 4; //画像1行のバイト数
  		OrgWd = key.width;
  		OrgHt = key.height;
//============================================
//[NSV3 Porting]: made changes for issue 9844
//============================================
#ifndef _LINUX
if((agsGS->do_offscreen == 1) && (agsGS->nOffScr == 1))
{
		if (( pRect->Xmin == pRect->Xmax) && (pRect->Ymin == pRect->Ymax )){
	/* Xmin == Xmax && Ymin == Ymax display BMP file size as it is */
			;
		}else{
			if ( key.width > ( pRect->Xmax - pRect->Xmin + 1) ){ key.width = ( pRect->Xmax - pRect->Xmin + 1); }
			if ( key.height > ( pRect->Ymax - pRect->Ymin + 1) ){ key.height = ( pRect->Ymax - pRect->Ymin + 1); }
		}	
}
#endif
#ifndef _LINUX
	      scn = DefaultScreenOfDisplay(agsGS->_drwctx.getDrawable().GetDisplay());
	      imlib_context_set_display(agsGS->_drwctx.getDrawable().GetDisplay());
	      imlib_context_set_visual(DefaultVisualOfScreen(scn));
	      imlib_context_set_colormap(DefaultColormapOfScreen(scn));
	      imlib_context_set_drawable(agsGS->drwctx().getDrawable().get());
	      imlib_render_image_on_drawable_at_size(pRect->Xmin,pRect->Ymin,key.width,key.height);
#else
#ifndef _LINUX
	      int scrn = DefaultScreen(agsGS->_drwctx.getDrawable().GetDisplay());
	      dispw= DisplayWidth(agsGS->_drwctx.getDrawable().GetDisplay(),scrn);
	      disph = DisplayHeight(agsGS->_drwctx.getDrawable().GetDisplay(),scrn);
	      scn = DefaultScreenOfDisplay(agsGS->drwctx().getDrawable().GetDisplay());
	      static Pixmap pxmp = XCreatePixmap( agsGS->_drwctx.getDrawable().GetDisplay(),agsGS->_drwctx.getDrawable().get(),dispw,disph,24);
	      imlib_context_set_display(agsGS->drwctx().getDrawable().GetDisplay());
	      imlib_context_set_visual(DefaultVisualOfScreen(scn));
	      imlib_context_set_colormap(DefaultColormapOfScreen(scn));
	      imlib_context_set_drawable(pxmp);
	      imlib_render_image_on_drawable_at_size(pRect->Xmin,pRect->Ymin,key.width,key.height);

#ifndef _LINUX
	      if(!((agsGS->do_offscreen > 0) && (agsGS->nOffScr > 0)))
	      {
	    	  if((pRect->Xmin+key.width) > dispw)
	    		  key.width -= ((pRect->Xmin+key.width) - dispw);
	    	  if((pRect->Ymin+key.height) > disph)
	    		  key.height -= ((pRect->Ymin+key.height) - disph);
	    	  if(pRect->Xmin < 0)
	    		  xmin = 0;
	    	  else
	    		  xmin = pRect->Xmin;
	    	  if(pRect->Ymin < 0)
	    		  ymin = 0;
	    	  else
	    		  ymin = pRect->Ymin;
	    	  xImg = XGetImage(agsGS->drwctx().getDrawable().GetDisplay(),
	    			  agsGS->drwctxoff.getDrawable().get(),
					  xmin,ymin,key.width,key.height,0xffffff,ZPixmap);
	    	  XPutImage(agsGS->_drwctx.getDrawable().GetDisplay(),
	    			  agsGS->_drwctx.getDrawable().get(),
					  agsGS->_drwctx.get(),
	    			  xImg,0,0,
					  xmin,ymin,
					  key.width,key.height);
	      }
#endif
	      if((pRect->Xmin+key.width) > dispw)
	      key.width -= ((pRect->Xmin+key.width) - dispw);
	      if((pRect->Ymin+key.height) > disph)
	      key.height -= ((pRect->Ymin+key.height) - disph);
	      if(pRect->Xmin < 0)
	      xmin = 0;
	      else
	      xmin = pRect->Xmin;
	      if(pRect->Ymin < 0)
	      ymin = 0;
	      else
	      ymin = pRect->Ymin;
	      xImg = XGetImage(agsGS->drwctx().getDrawable().GetDisplay(),
	      pxmp,
	      xmin,ymin,key.width,key.height,0xffffff,ZPixmap);
	      XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
	      agsGS->drwctx().getDrawable().get(),
	      agsGS->drwctx().get(),
	      xImg,0,0,
	      xmin,ymin,
	      key.width,key.height);
	      XDestroyImage(xImg);
#else
	      //used for transparency handling
	      static Pixmap pxmp = XCreatePixmap( agsGS->_drwctx.getDrawable().GetDisplay(),agsGS->_drwctx.getDrawable().get(),dispw,disph,24);

	      char *data = NULL;
	      data = (char *)malloc(4);
	      static XImage *xImg = XCreateImage(agsGS->drwctx().getDrawable().GetDisplay(),vis,24,ZPixmap,0,data,(unsigned int)1,(unsigned int)1,32,(1*4));
	      xImg->data = (char *)data3;
	      xImg->width = key.width;
	      xImg->height = key.height;
	      xImg->bytes_per_line = key.width * 4;
	      xImg->bitmap_bit_order = 0;
	      xImg->bitmap_pad = 32;
	      xImg->bitmap_unit = 32;
	      xImg->bits_per_pixel = 32;
	      xImg->blue_mask = 0xff0000;
	      xImg->red_mask = 0x0000ff;
	      xImg->green_mask = 0x00ff00;
	      xImg->byte_order = 0;
	      xImg->depth = 24;
	      xImg->format = 2;
	      xImg->xoffset = 0;
//========================================================================================================
// [NSV3 Porting] : To enable Image to be drawan at proper coord. (in case of -ive cood.)is shifted: 11196 scr-19
//========================================================================================================
#ifdef _LINUX
		  //座標管理用変数（クリッピングなどに使用する)
	      int xminorg = 0, ximgxminorg = 0;
	      int yminorg = 0, ximgyminorg = 0;
#endif //_LINUX
		  //描画範囲の境界チェック
		  if((pRect->Xmin > dispw) || (pRect->Ymin > disph))
	    	  return 0;
	      if((pRect->Xmax < 0) || (pRect->Ymax < 0))
	    	  return 0;

		  //画面境界での切り抜き
		  if((pRect->Xmin+key.width) > dispw)
			  key.width -= ((pRect->Xmin+key.width) - dispw);
		  if((pRect->Ymin+key.height) > disph)
			  key.height -= ((pRect->Ymin+key.height) - disph);
		  
		  //負の座標の処理(X座標)
		  if(pRect->Xmin < 0)
#ifdef _LINUX
		  {
			  xmin = abs(pRect->Xmin);
			  xminorg = 0;
			  ximgxminorg = xmin;
		  }
#else
			 xmin = 0;
#endif //_LINUX
		  else
#ifdef _LINUX
		  {
			  xmin = pRect->Xmin;
			  xminorg = pRect->Xmin;
		  }
#else
			xmin = pRect->Xmin;
#endif //_LINUX
		  //負の座標の処理(Y座標)
		  if(pRect->Ymin < 0)
#ifdef _LINUX
		  {
			  ymin = abs(pRect->Ymin);
			  yminorg = 0;
			  ximgyminorg = ymin;
			 }
#else
			  ymin = 0;
#endif //_LINUX
		  else
#ifdef _LINUX
		  {
			  ymin = pRect->Ymin;
			  yminorg = pRect->Ymin;
		  }
#else
			  ymin = pRect->Ymin;
#endif //_LINUX
		  
		  //透明色処理用変数の定義
    	  int ColormaskCnt = key.width * key.height * 4; // 32bitデータの総バイト数
    	  char *data4 = (char*)(data3);  // 画像データをバイト単位でアクセス
    	  //used for creating Ximage mask for cropping the required field from pixmap
    	  char *data5 = NULL; // Pixmap用マスクデータ
    	  XImage *xImgMask = NULL; // Pixmap用マスク画像
    	  //used for creating Ximage mask for cropping the required field from window
    	  char *data6 = NULL; // Window用マスクデータ
    	  XImage *xImgMask1 = NULL; // Window用マスク画像

    	  int R,G,B,Rmask,Bmask,Gmask; // RGB成分と基準マスク値
    	  int RmaskOff, BmaskOff, GmaskOff; // 許容範囲のオフセット
    	  int xm = 0,xmbyte = 0,xm_temp = 0; // ループカウンタ
    	  int RwCntbyte = 0, ByteDiff = 0, ByteOffset = 0, RwBmpCnt = 0; // 行処理制御
    	  //holds the transparent image
    	  XImage *xTransImg = NULL; // 最終透明合成画像
//=======================================
// [NSV3 Porting] : Transparency issue
//=======================================
#ifdef _LINUX
		  //透明色処理（Linux: 0も無効扱い）
	      if(TransColor != 0xFFFFFFFF && TransColor != 0)
#else
	      if(TransColor != 0xFFFFFFFF)
#endif//_LINUX
	      {
			  //スケーリング時の行データ調整
	    	  if(key.width != OrgWd){
	    		  RowByteCntUpdate = key.width * 4; // 表示サイズでの1行バイト数
	    		  RowByteCnt = OrgWd * 4; // 元画像サイズでの1行バイト数
	    		  ByteDiff = RowByteCnt - RowByteCntUpdate; // スキップする差分バイト数
	    	  }
	    	  else{
	    		  RowByteCntUpdate = OrgWd * 4;
	    		  RowByteCnt = OrgWd * 4;
	    	  }
	    	  xImgMask = XCreateImage(agsGS->drwctx().getDrawable().GetDisplay(),vis,24,ZPixmap,0,data,(unsigned int)1,(unsigned int)1,32,(1*4));
	    	  xImgMask1 = XCreateImage(agsGS->drwctx().getDrawable().GetDisplay(),vis,24,ZPixmap,0,data,(unsigned int)1,(unsigned int)1,32,(1*4));
	    	  data5 = (char*)malloc(ColormaskCnt);
	    	  data6 = (char*)malloc(ColormaskCnt);
    		  Rmask = ((TransColor & 0x00FF0000)>>16)& 0xF8;
    		  Gmask = ((TransColor & 0x0000FF00)>> 8)& 0xF8;
    		  Bmask = ((TransColor & 0x000000FF) & 0xF8);

    		  // 透明色の許容範囲（下位3bit分）
    		  RmaskOff = ((TransColor & 0x00FF0000)>>16) & 0x07;
    		  GmaskOff = ((TransColor & 0x0000FF00)>> 8) & 0x07;
    		  BmaskOff = ((TransColor & 0x000000FF) & 0x07);

	    	  //creating mask（ピクセル単位のマスク生成）
	    	  while(xm < ColormaskCnt)
	    	  {
	    		  // 現在のピクセルのRGB成分を取得
	    		  R = data4[xm_temp];//data4[xm];
	    		  G = data4[xm_temp+1];//data4[xm+1];
	    		  B = data4[xm_temp+2];//data4[xm+2];
	    		  // 透明色範囲内かチェック
	    		  if((B >= (Bmask - BmaskOff)) && (B <= (Bmask + BmaskOff)) &&
	    		     (G >= (Gmask - GmaskOff)) && (G <= (Gmask + GmaskOff)) &&
					 (R >= (Rmask - RmaskOff)) && (R <= (Rmask + RmaskOff)) )
	    		  {
	    			  // 透明色の場合
	    			  *(data5+xm) = 0;      // Pixmap用: 黒（透明部分を削除）
	    			  *(data5+xm+1) = 0;
	    			  *(data5+xm+2) = 0;
	    			  *(data5+xm+3) = 0;

	    			  *(data6+xm) = 0xFF;   // Window用: 白（透明部分を保護）
					  *(data6+xm+1) = 0xFF;
					  *(data6+xm+2) = 0xFF;
					  *(data6+xm+3) = 0xFF;
	    		  }
	    		  else{
	    			  // 不透明色の場合
	    			  *(data6+xm) = 0;      // Window用: 黒（描画部分を削除）
	    			  *(data6+xm+1) = 0;
	    			  *(data6+xm+2) = 0;
	    			  *(data6+xm+3) = 0;

	    			  *(data5+xm) = 0xFF;   // Pixmap用: 白（描画部分を保護）
	    			  *(data5+xm+1) = 0xFF;
	    			  *(data5+xm+2) = 0xFF;
	    			  *(data5+xm+3) = 0xFF;
	    		  }
	    		  xm += 4;
	    		  xm_temp += 4;
	    		  RwCntbyte++;
	    		  // スケーリング時の行境界処理
	    		  if((xm > RowByteCntUpdate) && (key.width != OrgWd) && (RwCntbyte >= key.width)){
	    			  xm_temp += ByteDiff; // 次の行へスキップ
	    			  RwCntbyte = 0;
	    		  }
	    	  }
	    	  // マスク画像の設定（Pixmap用：透明部分=黒、描画部分=白）
	    	  xImgMask->data = (char *)data5;
	    	  xImgMask->width = key.width;
	    	  xImgMask->height = key.height;
	    	  xImgMask->bytes_per_line = key.width * 4; // 32bitマスク用
	    	  xImgMask->bitmap_bit_order = 0;
	    	  xImgMask->bitmap_pad = 32;
	    	  xImgMask->bitmap_unit = 32;
	    	  xImgMask->bits_per_pixel = 32;
	    	  xImgMask->blue_mask = 0xff0000;
	    	  xImgMask->red_mask = 0x0000ff;
	    	  xImgMask->green_mask = 0x00ff00;
	    	  xImgMask->byte_order = 0;
	    	  xImgMask->depth = 24;
	    	  xImgMask->format = 2;
	    	  xImgMask->xoffset = 0;

	    	  xImgMask1->data = (char *)data6;
	    	  xImgMask1->width = key.width;
	    	  xImgMask1->height = key.height;
	    	  xImgMask1->bytes_per_line = key.width * 4;
	    	  xImgMask1->bitmap_bit_order = 0;
	    	  xImgMask1->bitmap_pad = 32;
	    	  xImgMask1->bitmap_unit = 32;
	    	  xImgMask1->bits_per_pixel = 32;
	    	  xImgMask1->blue_mask = 0xff0000;
	    	  xImgMask1->red_mask = 0x0000ff;
	    	  xImgMask1->green_mask = 0x00ff00;
	    	  xImgMask1->byte_order = 0;
	    	  xImgMask1->depth = 24;
	    	  xImgMask1->format = 2;
	    	  xImgMask1->xoffset = 0;

	    	  //Draw original bitmap on pixmap
	    	  // ステップ1: 元画像をPixmapに描画
#ifdef _LINUX
		      XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
		    		  pxmp,
					  agsGS->drwctx().get(),xImg,
					  ximgxminorg,ximgyminorg,
					  xminorg,yminorg,
					  key.width,key.height);
#else
			XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
		    		  pxmp,
					  agsGS->drwctx().get(),xImg,
					  0,0,
					  xmin,ymin,
					  key.width,key.height);
#endif//_LINUX
		      //Set AND function
		      XSetFunction(agsGS->drwctx().getDrawable().GetDisplay(),agsGS->drwctx().get(),GXand);
		      //Put Mask image on Pixmap with ANDing operation
		      //carving out required field from pixmap which is to be make tranparent
#ifdef _LINUX
		      XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
		    		  pxmp,
					  agsGS->drwctx().get(),xImgMask,
					  ximgxminorg,ximgyminorg,
					  xminorg,yminorg,
					  key.width,key.height);
#else
			 XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
		    		  pxmp,
					  agsGS->drwctx().get(),xImgMask,
					  0,0,
					  xmin,ymin,
					  key.width,key.height);
#endif//_LINUX
		      //adding with inverse ximage
		      // ステップ3: ウィンドウから透明部分以外を削除
		      //ANDing with inverse ximage i.e. keeping transparent area as it is
		      //and carving all other field
#ifdef _LINUX
		      XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
		    		  agsGS->drwctx().getDrawable().get(),
					  agsGS->drwctx().get(),xImgMask1,
					  ximgxminorg,ximgyminorg,
					  xminorg,yminorg,
					  key.width,key.height);
#else
 			 XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
		    		  agsGS->drwctx().getDrawable().get(),
					  agsGS->drwctx().get(),xImgMask1,
					  0,0,
					  xmin,ymin,
					  key.width,key.height);
#endif//_LINUX
		      //Sets the function with Copy attribute
		      // ステップ4: OR演算で合成
		      XSetFunction(agsGS->drwctx().getDrawable().GetDisplay(),agsGS->drwctx().get(),GXor);
		      //Geting image from Pixmap
		      xTransImg = XGetImage(agsGS->drwctx().getDrawable().GetDisplay(),
		      pxmp,
		      xmin,ymin,key.width,key.height,0xffffff,ZPixmap);
		      //Putting Trans image on drawable
#ifdef _LINUX
		      XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
		    		  agsGS->drwctx().getDrawable().get(),
					  agsGS->drwctx().get(),xTransImg,
					  0,0,
					  xminorg,yminorg,
					  key.width,key.height);
#else
			XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
		    		  agsGS->drwctx().getDrawable().get(),
					  agsGS->drwctx().get(),xTransImg,
					  0,0,
					  xmin,ymin,
					  key.width,key.height);
#endif//_LINUX
		      // ステップ5: 設定を元に戻して後片付け
		      XSetFunction(agsGS->drwctx().getDrawable().GetDisplay(),agsGS->drwctx().get(),GXcopy);
		      XDestroyImage(xTransImg);   // 一時画像を破棄
		      XDestroyImage(xImgMask);
		      XDestroyImage(xImgMask1);

	      }
	      else{
		  //透明色がない場合の描画処理
#ifdef _LINUX
	      int mwidth=key.width, mheight=key.height;
	      int moffx = 0,moffy = 0;
	      int mxmin_1,mxmax_1,mymin_1,mymax_1;
	      int mxmin_2,mxmax_2,mymin_2,mymax_2;

	      xw::Rect r1 = agsGS->drwctx().GetClipRect();
	      mxmin_1 = r1.x;
	      mymin_1 = r1.y;
	      mxmax_1 = r1.x + r1.width;
	      mymax_1 = r1.y + r1.height;

	      mxmin_2 = xminorg;
	      mymin_2 = yminorg;
	      mxmax_2 = xminorg + key.width;
	      mymax_2 = yminorg + key.height;

	      if(mxmin_1 > mxmin_2){
	    	  moffx = mxmin_1 - mxmin_2;
	    	  mxmin_2 = mxmin_1;
	      }

	      if(mymin_1 > mymin_2){
	    	  moffy = mymin_1 - mymin_2;
	    	  mymin_2 = mymin_1;
	      }

	      if(mxmax_1 < mxmax_2){
	    	  mxmax_2 = mxmax_1;
	    	  mwidth = mxmax_2 - mxmin_2;
	      }

	      if(mymax_1 < mymax_2){
	    	  mymax_2 = mymax_1;
	    	  mheight = mymax_2 - mymin_2;
	      }
#ifndef _LINUX
	      XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
	    		  agsGS->drwctx().getDrawable().get(),
				  agsGS->drwctx().get(),xImg,
				  ximgxminorg,ximgyminorg,
				  xminorg,yminorg,
				  key.width,key.height);
#else
		  //クリッピングに対応した描画処理
	      XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
	    		  agsGS->drwctx().getDrawable().get(),
				  agsGS->drwctx().get(),xImg,
				  ximgxminorg+moffx,ximgyminorg+moffy,
				  mxmin_2,mymin_2,
				  mwidth,mheight);
#endif/*_LINUX*/				  
	      }
#else
 		 XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
	    		  agsGS->drwctx().getDrawable().get(),
				  agsGS->drwctx().get(),xImg,
				  0,0,
				  xmin,ymin,
				  key.width,key.height);

#endif//_LINUX
 		if (!(option & IMG_DRAW_REALSIZE)){
	      imlib_free_image();
	      free(img);
 		}
	      free(data);
#endif

#endif
//	    }




#else
	unsigned int width, height;
	int TransColor = 0xFFFFFFFF; //used for transparency handling
	int xmin,ymin;//,disph,dispw;

	static Screen *scn = DefaultScreenOfDisplay(agsGS->drwctx().getDrawable().GetDisplay());
	static int scrn = DefaultScreen(agsGS->drwctx().getDrawable().GetDisplay());
	static int dispw = DisplayWidth(agsGS->drwctx().getDrawable().GetDisplay(),scrn);
	static int disph = DisplayHeight(agsGS->drwctx().getDrawable().GetDisplay(),scrn);
	static int depth = DefaultDepth(agsGS->drwctx().getDrawable().GetDisplay(), scrn);  // → 16
	static Visual *vis = DefaultVisual(agsGS->drwctx().getDrawable().GetDisplay(),scrn);
	imlib_context_set_display(agsGS->drwctx().getDrawable().GetDisplay());
	imlib_context_set_visual(DefaultVisualOfScreen(scn));
	imlib_context_set_colormap(DefaultColormapOfScreen(scn));

	Imlib_Image img = NULL;
	Imlib_Image img2 = NULL;
	Imlib_Image img1 = NULL;
	PixbufKey key;
	uint32_t *argb_data = NULL;
    unsigned short *data2 = NULL;

	if (option == 1 || option == 3){
		//元サイズで表示する場合
		key.width = (int)0;
		key.height = (int)0;
		key.is_org_size = true;
	}
	else{
		//画像のサイズ変換
		key.width = pRect->Xmax - pRect->Xmin + 1;
		key.height = pRect->Ymax - pRect->Ymin  + 1;
		key.is_org_size = false;
	}

	//キャッシュの有無チェック
	if (!is_cache(szBmp, key.width, key.height, key.is_org_size)) {
		//=======================================================
		// [NSV3 Porting] BMP file gets closed using immediately
		//=======================================================
		//キャッシュに画像がない場合:画像の読み込み
		img = imlib_load_image_immediately(szBmp);
		//画像が取得できれば
		if(img != NULL)
		{
			imlib_context_set_image(img);
			width = imlib_image_get_width();
			height = imlib_image_get_height();
			argb_data = (uint32_t *)imlib_image_get_data();//Imlib2画像オブジェクトから生のピクセルデータを取得

			if (option == 1 || option == 3){
				//元サイズで表示する場合
				key.width = (int)width;
				key.height = (int)height;
				key.is_org_size = true;
			}
			else{
				//画像のサイズ変換
				key.width = pRect->Xmax - pRect->Xmin + 1;
				key.height = pRect->Ymax - pRect->Ymin  + 1;
				key.is_org_size = false;
				// 元画像データからImlib画像オブジェクトを作成
				img2 = imlib_create_image_using_data(width,height, argb_data);
				imlib_context_set_image(img2);
				//指定サイズにスケーリングした新しい画像を作成
				img1 = imlib_create_cropped_scaled_image(0,0,width,height,key.width,key.height);
				imlib_context_set_image(img1);
				argb_data = imlib_image_get_data();
			}

			// data3（32ビットARGBを16ビットRGB565に変換
			int pixel_count = key.width * key.height;
			uint16_t *rgb565_data = (uint16_t*)malloc(pixel_count * 2);

			int i = 0;
			for (; i + 1 < pixel_count; i += 2) {
				uint64_t px2 = *((uint64_t *)(argb_data + i));
				uint32_t pix0 = (uint32_t)(px2);
				uint32_t pix1 = (uint32_t)(px2 >> 32);

				uint16_t rgb0 =
					((pix0 >> 8)  & 0xF800)    // R: 上位5bitをビット11〜15へ（5bitを左詰め済み）
				| ((pix0 >> 5)  & 0x07E0)    // G: 6bitをビット5〜10へ
				| ((pix0 >> 3)  & 0x001F);   // B: 5bitをビット0〜4へ

				uint16_t rgb1 =
					((pix1 >> 8)  & 0xF800)
				| ((pix1 >> 5)  & 0x07E0)
				| ((pix1 >> 3)  & 0x001F);

				*((uint32_t *)&rgb565_data[i]) = (rgb0 | (rgb1 << 16));
			}

			if (i < pixel_count) {
				uint32_t pix = argb_data[i];
				rgb565_data[i] =
					((pix >> 8)  & 0xF800)
				| ((pix >> 5)  & 0x07E0)
				| ((pix >> 3)  & 0x001F);
			}

			//キャッシュ保存
			data2 = (unsigned short *)cache_data(szBmp, key.width, key.height, (char *)rgb565_data, key.is_org_size);
			free(rgb565_data);

#ifdef NB_V1//暫定対応:NULLチェックの追加
			if (img1 != NULL) {
				imlib_context_set_image(img1);
				imlib_free_image();
			}
			if (img2 != NULL)
			{
				imlib_context_set_image(img2);
				imlib_free_image();
			}
			if (img != NULL) {
				imlib_context_set_image(img);
				imlib_free_image();
			}
#else
			imlib_context_set_image(img1);
			imlib_free_image();
			imlib_context_set_image(img2);
			imlib_free_image();

			imlib_context_set_image(img);
			imlib_free_image();
#endif

			if(data2 == NULL) return 0;
		}
		else
			return 0;
	}
	else{ //画像がキャッシュにある場合、キャッシュから画像を取得
		width = key.width;
		height = key.height;
		data2 = (unsigned short *)get_cache_data(szBmp, &width, &height, key.is_org_size);

#ifdef NB_V1//暫定対応:「元サイズで表示」かつ「キャッシュにヒットした」場合、keyのwidth/heightが0のままになる
		if (key.is_org_size) {
			key.width = width;
			key.height = height;
		}
#endif
		if(data2 == NULL) return 0;
	}

	//Getting transparent color assigned to bmp file：透明色があれば透明色情報を取得(後でマスク処理する)
	if(option & IMG_DRAW_TRANS)
		TransColor = get_transparent_color(szBmp);
	


	//========================================================================================================
	// [NSV3 Porting] : To enable Image to be drawan at proper coord. (in case of -ive cood.)is shifted: 11196 scr-19
	//========================================================================================================
	//座標管理用変数（クリッピングなどに使用する)
	int xminorg = 0, ximgxminorg = 0;
	int yminorg = 0, ximgyminorg = 0;

	//描画範囲の境界チェック
	if((pRect->Xmin > dispw) || (pRect->Ymin > disph))
		return 0;
	if((pRect->Xmax < 0) || (pRect->Ymax < 0))
		return 0;

	//画面境界での切り抜き
	if((pRect->Xmin+key.width) > dispw)
		key.width -= ((pRect->Xmin+key.width) - dispw);
	if((pRect->Ymin+key.height) > disph)
		key.height -= ((pRect->Ymin+key.height) - disph);
	
	//負の座標の処理(X座標)
	if(pRect->Xmin < 0)
	{
		xmin = abs(pRect->Xmin);
		xminorg = 0;
		ximgxminorg = xmin;
	}
	else
	{
		xmin = pRect->Xmin;
		xminorg = pRect->Xmin;
	}
	//負の座標の処理(Y座標)
	if(pRect->Ymin < 0)
	{
		ymin = abs(pRect->Ymin);
		yminorg = 0;
		ximgyminorg = ymin;
	}
	else
	{
		ymin = pRect->Ymin;
		yminorg = pRect->Ymin;
	}

	//透明色処理（Linux: 0も無効扱い）
	if(TransColor != 0xFFFFFFFF && TransColor != 0)
	{
		int xminorg = 0, ximgxminorg = 0;
		int yminorg = 0, ximgyminorg = 0;
		
		if((pRect->Xmin > dispw) || (pRect->Ymin > disph))
			return 0;
		if((pRect->Xmax < 0) || (pRect->Ymax < 0))
			return 0;

		if((pRect->Xmin+key.width) > dispw)
			key.width -= ((pRect->Xmin+key.width) - dispw);
		if((pRect->Ymin+key.height) > disph)
			key.height -= ((pRect->Ymin+key.height) - disph);
		if(pRect->Xmin < 0)
		{
			xmin = abs(pRect->Xmin);
			xminorg = 0;
			ximgxminorg = xmin;
		}
		else
		{
			xmin = pRect->Xmin;
			xminorg = pRect->Xmin;
		}
		if(pRect->Ymin < 0)
		{
			ymin = abs(pRect->Ymin);
			yminorg = 0;
			ximgyminorg = ymin;
		}
		else
		{
			ymin = pRect->Ymin;
			yminorg = pRect->Ymin;
		}
		// TODO: 上の計算をまだ使っていない、クリッピング処理が必要と思われるが、もしかしたら無駄が多いだけで不要かもしれない
		//    透明色がない場合の処理とあわせてもいいのでは
		unsigned short trans_color = ARGB8888_to_RGB565(TransColor);

		// XGetImageで描画済みデータ取得
		XImage *dst = XGetImage(agsGS->drwctx().getDrawable().GetDisplay(),
			agsGS->drwctxoff.getDrawable().get(), 
			xmin, ymin, key.width, key.height, AllPlanes, ZPixmap);
		uint16_t *dst_pixels = (uint16_t*)dst->data;

		// 自前合成
		for (int y = 0; y < key.height; y++) {
			for (int x = 0; x < key.width; x++) {
				uint16_t pix = data2[y * key.width + x];

				// スケーリングすると色が変化するので判定幅を持たせる
		        if (!is_transparent_like565(pix, trans_color)) {
					dst_pixels[y * (dst->bytes_per_line/2) + x] = pix;
				}
			}
		}
		// 上書き描画
		XPutImage(agsGS->drwctx().getDrawable().GetDisplay(), 
			agsGS->drwctxoff.getDrawable().get(), 
			agsGS->_drwctx.get(), dst, 0, 0, xmin, ymin, key.width, key.height);
		XDestroyImage(dst);
        // XFlush(agsGS->drwctx().getDrawable().GetDisplay());

	}
	else{
		//透明色がない場合の描画処理

		//XImage(画像オブジェクト)の作成
		//TODO: NS-V3の実装で　xImgをstaticにしつつ Destroyしていなかったので、一旦それにならう
		char data[2];
		static XImage *xImg = XCreateImage(
			agsGS->drwctx().getDrawable().GetDisplay(),
			vis, 
			depth, 
			ZPixmap, 
			0, 
			(char *)data, 
			(unsigned int)1, 
			(unsigned int)1, 
			16, 
			1 * 2);

	    xImg->data = (char *)data2;
		xImg->width = key.width;
		xImg->height = key.height;
		xImg->bytes_per_line = key.width * (depth/8);
		xImg->bitmap_bit_order = 0;
		xImg->bitmap_pad = 16;
		xImg->bitmap_unit = 16;
		xImg->bits_per_pixel = 16;
		xImg->blue_mask = 0x001F;
		xImg->red_mask = 0xF800;
		xImg->green_mask = 0x07E0;
		xImg->byte_order = 0;
		xImg->depth = depth;
		xImg->format = 2;
		xImg->xoffset = 0;
//========================================================================================================
// [NSV3 Porting] : To enable Image to be drawan at proper coord. (in case of -ive cood.)is shifted: 11196 scr-19
//========================================================================================================
		int mwidth=key.width, mheight=key.height;
		int moffx = 0,moffy = 0;
		int mxmin_1,mxmax_1,mymin_1,mymax_1;
		int mxmin_2,mxmax_2,mymin_2,mymax_2;

		xw::Rect r1 = agsGS->drwctx().GetClipRect();
		mxmin_1 = r1.x;
		mymin_1 = r1.y;
		mxmax_1 = r1.x + r1.width;
		mymax_1 = r1.y + r1.height;

		mxmin_2 = xminorg;
		mymin_2 = yminorg;
		mxmax_2 = xminorg + key.width;
		mymax_2 = yminorg + key.height;

		if(mxmin_1 > mxmin_2){
			moffx = mxmin_1 - mxmin_2;
			mxmin_2 = mxmin_1;
		}

		if(mymin_1 > mymin_2){
			moffy = mymin_1 - mymin_2;
			mymin_2 = mymin_1;
		}

		if(mxmax_1 < mxmax_2){
			mxmax_2 = mxmax_1;
			mwidth = mxmax_2 - mxmin_2;
		}

		if(mymax_1 < mymax_2){
			mymax_2 = mymax_1;
			mheight = mymax_2 - mymin_2;
		}
		//クリッピングに対応した描画処理
		XPutImage(agsGS->drwctx().getDrawable().GetDisplay(),
				agsGS->drwctx().getDrawable().get(),
				agsGS->drwctx().get(), xImg,
				ximgxminorg+moffx,ximgyminorg+moffy,
				mxmin_2,mymin_2,
				mwidth,mheight);

		TRACE19(("[NO CLIP] XPutImage  ximgxminorg+moffx=%d ximgyminorg+moffy=%d mxmin_2=%d mymin_2=%d mwidth=%d mheight=%d\n", ximgxminorg+moffx,ximgyminorg+moffy,mxmin_2,mymin_2,mwidth,mheight));
		//TODO: NS-V3の実装で　xImgをstaticにしつつ XDestroyImageしていなかったので、一旦それにならう
		//XDestroyImage(xImg);
	}

#endif	//NB_V1


#endif	//_LINUX
	return 0;
}

int DrawJpg_SaveMem(AGSWINDOW_SYS *agsGS, char* szJpg, rect *pRect, WORD option)
{
#ifndef _LINUX
	static GdkPixbufCache bmp_cache;
	int image_width = 0, image_height = 0;
	GetJpgImageSize(szJpg, &image_width, &image_height);
	PixbufKey key;
	key.name = szJpg;
	if (option == 1 || option == 3){
		key.width = image_width;
		key.height = image_height;
	}
	else{
		key.width = pRect->Xmax - pRect->Xmin + 1;
		key.height = pRect->Ymax - pRect->Ymin + 1;
	}

//[NSV3 Porting]: made changes for issue 9844
#ifdef _LINUX	
		if (( pRect->Xmin == pRect->Xmax) && (pRect->Ymin == pRect->Ymax )){
	/* Xmin == Xmax && Ymin == Ymax display BMP file size as it is */
			;
		}else{
			if ( key.width > ( pRect->Xmax - pRect->Xmin + 1) ){ key.width = ( pRect->Xmax - pRect->Xmin + 1); }
			if ( key.height > ( pRect->Ymax - pRect->Ymin + 1) ){ key.height = ( pRect->Ymax - pRect->Ymin + 1); }
		}	
#endif			

	GdkPixbufPtr pPixbuf;
	GdkPixbufPtr PixbufTemp;
	//�L���b�V������摜�I�u�W�F�N�g��T�����܂�
	DEBUG_ONLY(printf("bmp_cache: name=%s, width=%d, height=%d\n",
		key.name.c_str(), key.width, key.height));
	GdkPixbufCache::iterator p = bmp_cache.find(key);
	if( p != bmp_cache.end() )
	{
		DEBUG_ONLY(puts("bmp_cache: hit!!"));
		PixbufTemp = GdkPixbufCache::get_value(p);
	}
	else
	{
		DEBUG_ONLY(puts("bmp_cache: miss!"));
		//������Ȃ������̂ŁA�摜�I�u�W�F�N�g��V�K�ɍ쐬���܂�
		GError* pError = NULL;
		//NVS3_Porting:change the function to capture image file only and replace pPixbuf with PixbufTemp.
//		pPixbuf = gdk_pixbuf_new_from_file_at_scale( szJpg, key.width, key.height, false, &pError );
		PixbufTemp = gdk_pixbuf_new_from_file( szJpg, &pError );
		if( PixbufTemp == NULL )
		{
			DEBUG_ONLY(printf("gdk_pixbuf_new_from_file_at_scale(%s, %d, %d, false, NULL): failed: err=%s\n",
				szBmp, key.width, key.height, pError->message));
			return -1;
		}

		//�쐬�����I�u�W�F�N�g���L���b�V���ɕۑ�
		bmp_cache.push( key, PixbufTemp );
	}
	//NVS3_Porting:Add the function for proper scaling file only
	pPixbuf = gdk_pixbuf_scale_simple(PixbufTemp, key.width, key.height,GDK_INTERP_BILINEAR);
	//�`����Drawable�֓]��
	gdk_pixbuf_xlib_render_to_drawable(
		pPixbuf,
		agsGS->drwctx().getDrawable().get(),
		agsGS->drwctx().get(),
		0,
		0,
		pRect->Xmin,
		pRect->Ymin,
		key.width,
		key.height,
		XLIB_RGB_DITHER_NONE,
		0,
		0
		);
	return 0;
#else
	DrawBmp_SaveMem(agsGS, szJpg, pRect, option);
#ifndef _LINUX  //need to remove after verifying
			int width, height;
			int xmin,ymin,disph,dispw;
			Screen *scn = NULL;
		    Imlib_Image img = NULL;
		    PixbufKey key;
		    XImage *xImg;

		    img = imlib_load_image(szJpg);
		    if(img != NULL)
		    {
		      imlib_context_set_image(img);
		      width = imlib_image_get_width();
		      height = imlib_image_get_height();

		  	if (option == 1 || option == 3){
		  		key.width = (int)width;
		  		key.height = (int)height;
		  	}
		  	else{
		  		key.width = pRect->Xmax - pRect->Xmin + 1;
		  		key.height = pRect->Ymax - pRect->Ymin  + 1;
	  	}
		  	int scrn = DefaultScreen(agsGS->_drwctx.getDrawable().GetDisplay());
		  		      dispw= DisplayWidth(agsGS->_drwctx.getDrawable().GetDisplay(),scrn);
		  		      disph = DisplayHeight(agsGS->_drwctx.getDrawable().GetDisplay(),scrn);
		  		      scn = DefaultScreenOfDisplay(agsGS->drwctx().getDrawable().GetDisplay());
		  		      imlib_context_set_display(agsGS->drwctx().getDrawable().GetDisplay());
		  		      imlib_context_set_visual(DefaultVisualOfScreen(scn));
		  		      imlib_context_set_colormap(DefaultColormapOfScreen(scn));
		  		      imlib_context_set_drawable(agsGS->drwctxoff.getDrawable().get());
		  		      imlib_render_image_on_drawable_at_size(pRect->Xmin,pRect->Ymin,key.width,key.height);

		  		      if(!((agsGS->do_offscreen > 0) && (agsGS->nOffScr > 0)))
		  		      {
		  		    	  if((pRect->Xmin+key.width) > dispw)
		  		    		  key.width -= ((pRect->Xmin+key.width) - dispw);
		  		    	  if((pRect->Ymin+key.height) > disph)
		  		    		  key.height -= ((pRect->Ymin+key.height) - disph);
		  		    	  if(pRect->Xmin < 0)
		  		    		  xmin = 0;
		  		    	  else
		  		    		  xmin = pRect->Xmin;
		  		    	  if(pRect->Ymin < 0)
		  		    		  ymin = 0;
		  		    	  else
		  		    		  ymin = pRect->Ymin;
		  		    	  xImg = XGetImage(agsGS->drwctx().getDrawable().GetDisplay(),
		  		    			  agsGS->drwctxoff.getDrawable().get(),
		  						  xmin,ymin,key.width,key.height,0xffffff,ZPixmap);
		  		    	  XPutImage(agsGS->_drwctx.getDrawable().GetDisplay(),
		  		    			  agsGS->_drwctx.getDrawable().get(),
		  						  agsGS->_drwctx.get(),
		  		    			  xImg,0,0,
		  						  xmin,ymin,
		  						  key.width,key.height);
		  		      }
}
#endif
#endif
}
DllExport void WINAPI PNLSetCaption(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, WORD wMode)
{
	return ;
}

DllExport void WINAPI PNLChangeCaptionMode(HWND hWnd, UINT message, WPARAM uParam, 
								LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal)
{
	return ;
}

short PNLSetDeviceSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal )
{
	return 0;
}

int PNLVideoError(PPANEL_RUN_GLOBAL pprgGlobal, short nErrCode, short nCtrl)
{
	return 0;
}

short PNLSetDataSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal )
{
	return 0;
}							
