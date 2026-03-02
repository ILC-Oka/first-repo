/** Xlibの単純なラッパー
 * 2008/09/04 H.Uchiyama (AIMNEXT Inc.)
 */
 
/**	Date: 2018.08.02
 *	ver 2.1
 *	[NSV3 Porting]: Agiliad
 */

#include <X11/cursorfont.h>
#include "XWrap.h"
#include "utl_win.h"
#include "runv3commoninclude.h"
#include <stdio.h>
#include <memory.h>
#include <assert.h>
#ifdef NB_V1
#ifdef max
#undef max
#endif
#ifdef min
#undef min
#endif
#endif
#include <algorithm>
#ifndef NB_V1    //暫定
#include <gdk-pixbuf-xlib/gdk-pixbuf-xlib.h>
#endif
#include <Xrender.h> //for NSV3
#include <X11/extensions/XInput2.h>
#ifdef _DEBUG
#include <typeinfo>
#endif
#define SWAPWORD(a) \
		((a>>8)&0xff)|((a<<8)&0xff00)
#ifdef DMALLOC
#include "dmalloc.h"
#endif
bool utf8_flag=true;
#ifdef max
#undef max
#endif
#ifdef min
#undef min
#endif
#ifdef DrawText
#undef DrawText
#endif

#if defined(_DEBUG) && 0
#define DEBUG_ONLY(a) a
#else
#define DEBUG_ONLY(a)
#endif

#ifdef NB_V1//暫定対応(1ピクセルあたりのビット数)
#define DEPTH_BITNUM 16
#endif

using std::min;
using std::max;
//===================================
// [NSV3 Porting]
//===================================
#ifdef _LINUX
extern bool btn_release;				//used for Popup window display control
bool 		bBtnPressCnfrm = false;		//To confirm if button press event is detected before mouse dragging
#endif	/* _LINUX */
//===================================
// [NSV3 Porting] XI Implementation
//===================================
#ifdef _LINUX
int  XIOpcode;
bool bTouchEvents;
BYTE btTouchCount = 0;
int  dTouchDetails[2]={0,0};
#endif/*_LINUX*/

#if 0
static void* GetPtrProperty( ::Display* pDisplay, ::Window window, const char* name)
{
	::Atom property = XInternAtom( pDisplay, name, False );
	::Atom actual_type;
	int actual_format;
	unsigned long nitems;
	unsigned long bytes_after;
	void* value = NULL;
	void* *prop = NULL;
	
	int ret = XGetWindowProperty(
		pDisplay,			// display
		window,				// w
		property,			// property
		0,					// long_offset
		1,					// long_length
		False,				// delete
		XA_INTEGER,			// req_type
		&actual_type,
		&actual_format,
		&nitems,
		&bytes_after,
		(unsigned char**)&prop
		);
	if( ret == Success && prop != NULL && *prop != NULL )
	{
		value = *prop;
		XFree( prop );
	}
	DEBUG_ONLY(printf("GetPtrProperty(pDisplay=%p, window=%08lx, name=%s, value=%08x)\n", pDisplay, window, name, value));
	return value;
}


static void SetPtrProperty( ::Display* pDisplay, ::Window window, const char* name, void* value )
{
	DEBUG_ONLY(printf("SetPtrProperty(pDisplay=%p, window=%08lx, name=%s, value=%08x)\n", pDisplay, window, name, value));
	::Atom property = XInternAtom( pDisplay, name, False );
	XChangeProperty(
		pDisplay,
		window,
		property,
		XA_INTEGER,
		32,
		PropModeReplace,
		(unsigned char*)&value,
		1
		);
	assert( value == GetPtrProperty( pDisplay, window, name ) );
}
#endif


namespace xw
{

//typedef struct FontData{
		//char fontName[32];
		//xw::Font utf8;
		//xw::Font utf16;
	//};

	void init(int *argc, char ***argv)
	{
//		gdk_init(argc, argv);
#ifndef NB_V1    //暫定
		g_type_init();
#endif
		//xw::Display::GetDefault().initFonts();
	}
	


	//char * fontList[6] = {"Rough", "Standard", "Fine", "ARP_MB_GOTHIC", "OMR_COOL_7SEG", "NUMERAL_GOTHIC"};
	//char * fontFileList[6] = {"-rough_88", "-standard_0816", "-fine_1632", "-standard_0816", "-standard_0816", "-gothicnumeral_0816"};
	//char *Rough[2] = {"-rough_88", "-rough_88"};
	//char *Standard[2] = {"-standard_0816", "-gnu-Unifont-Medium-R-Normal-Sans-16-160-75-75-c-80-iso10646-1"};
	//char *Fine[2] ={"-fine_1632","-fine_1632"};
	//char *ARP_MB_GOTHIC[2] = {"-standard_0816", "-standard_0816CJK"};
	//char *OMR_COOL_7SEG[2] = {"-standard_0816", "-standard_0816"};
	//char *NUMERAL_GOTHIC[2] = {"-gothicnumeral_0816","-gothicnumeral_0816"};

	//char  **fontFileList[6] = {Rough,Standard ,Fine,ARP_MB_GOTHIC,OMR_COOL_7SEG,NUMERAL_GOTHIC};

	//FontData fontDataList[6] = {};
	
	/*=================================================================================
	 * 								xw::Rect
	=================================================================================*/
	
	Rect::Rect()
	{
		x = 0;
		y = 0;
		width = 1;
		height = 1;
	}
	
	//この矩形と、与えられた矩形が重なる部分の矩形を求める
	Rect Rect::Intersect(const Rect& rhs) const
	{
		Rect ret;
#if 0
		ret.x = max( x, rhs.x );
		ret.y = max( y, rhs.y );
		ret.width  = abs( Right()  - rhs.Right() )  + 1;
		ret.height = abs( Bottom() - rhs.Bottom() ) + 1;
#else	
		ret.x = max( x, rhs.x );
		ret.y = max( y, rhs.y );
		ret.width  = min( Right(), rhs.Right() );
    	ret.height = min( Bottom(), rhs.Bottom() );
#endif 
		return ret;
	}
	
	void Rect::CopyTo( ::RECT& dst ) const
	{
		dst.left = Left();
		dst.right = Right();
		dst.top = Top();
		dst.bottom = Bottom();
	}

	
	/*=================================================================================
	 * 								xw::Display
	=================================================================================*/
	
	Display::Display(::Display* _pDisplay)
	: pDisplay(_pDisplay)
	{
		DEBUG_ONLY(printf("Display::Display : display=%p\n", pDisplay));
#ifndef NB_V1    //暫定
		gdk_pixbuf_xlib_init( pDisplay, 0 );
#endif
	}
	
	Display::~Display()
	{
		XCloseDisplay( pDisplay );
		DEBUG_ONLY(printf("XCloseDisplay(pDisplay=%p)\n", pDisplay));
	}
	
	Display& Display::GetDefault()
	{
		static Display display( XOpenDisplay(NULL) );
		return display;
	}
//====================================================
// [NSV3 Porting] Added checks for XI xtension availability and gets Opcode
//====================================================
#ifdef _LINUX
	void Display::QueryExtension()
	{
		int event, error;
		if (!XQueryExtension(pDisplay, "XInputExtension", &XIOpcode, &event, &error)) {
		   //printf("X Input extension not available.\n");
			XIOpcode = -1;
		}
	}

	bool Display::IsExtensionAvail()
	{
		if(XIOpcode == -1)
			return false;
		else
			return true;
	}
#endif/*_LINUX*/
	::Display* Display::get()
	{
		return pDisplay;
	}
	
#ifdef _LINUX
	/****************************************************/
	/* CreatePixmapCursor()					  		   	*/
	/* Creates Pixmap cursor				   			*/
	/* @note Date(2019.07.10) [NSV3]					*/
	/****************************************************/
	void Display::CreatePixmapCursor(){
		::XGCValues  xgc;
		::XColor col;
		::GC CursorGc;
		pCursorMask = XCreatePixmap(pDisplay,DefaultRootWindow( pDisplay ),1,1,1);
		xgc.function = GXclear;
		CursorGc = XCreateGC(pDisplay, pCursorMask, GCFunction, &xgc);
		XFillRectangle(pDisplay, pCursorMask, CursorGc, 0, 0, 1, 1);
		col.pixel = 0;
		col.red = 0;
		col.flags = 4;
		pCursor = XCreatePixmapCursor(pDisplay,
									pCursorMask, pCursorMask,
									&col, &col, 0, 0);
		XFreeGC(pDisplay,CursorGc);
	}
#endif /*_LINUX*/	

#ifdef _LINUX
	/****************************************************/
	/* CreateFontCursor()					  		   	*/
	/* Creates Font cursor				   				*/
	/* @note Date(2019.07.10) [NSV3]					*/
	/****************************************************/
	void Display::CreateFontCursor(){
		pCursor = XCreateFontCursor(pDisplay, XC_top_left_arrow );
	}
#endif /*_LINUX*/

#ifdef _LINUX
	/****************************************************/
	/* DestroyFontCursor()					  		   	*/
	/* Destroys the font cursor			   				*/
	/* @note Date(2019.07.10) [NSV3]					*/
	/****************************************************/
	void Display::DestroyFontCursor(){
		pCursor = XFreeCursor(pDisplay, pCursor );
	}
#endif /*_LINUX*/

#ifdef _LINUX
	/****************************************************/
	/* FreeCursorPixmap()					  		   	*/
	/* Frees Pixmap used for cursor defining	   		*/
	/* @note Date(2019.07.10) [NSV3]					*/
	/****************************************************/
	void Display::FreeCursorPixmap(){
		XFreePixmap(pDisplay,pCursorMask);
	}
#endif /*_LINUX*/

#ifdef _LINUX
	/****************************************************/
	/* DefineCursor()					  		   		*/
	/* Defines the mouse pointer				   		*/
	/* @note Date(2019.07.10) [NSV3]					*/
	/****************************************************/
	void Display::DefineCursor(){
		XDefineCursor(pDisplay, DefaultRootWindow( pDisplay ), pCursor);
	}
#endif /*_LINUX*/
#ifdef _LINUX
	/****************************************************/
	/* FreeDrawGC()					  		   		*/
	/* frees the gc associated with window and pixmap	*/
	/* @note Date(2019.07.10) [NSV3]					*/
	/****************************************************/
	void Display::FreeDrawGC(::Display* dpy, ::GC gc)
	{
		XFreeGC(dpy,gc);
	}
#endif /*_LINUX*/

	Window Display::DefRootWindow()
	{
		static Window root_window( pDisplay, DefaultRootWindow( pDisplay ), false );
		DEBUG_ONLY(printf("DefaultRootWindow(pDiplay=%p) : %08x\n", pDisplay, (unsigned)root_window.get()));
		return root_window;
	}
	// [NSV3 Porting]: Create pixmap
	Pixmap Display::DefRootPixmap()
	{
		Window dr = DefRootWindow();
		static Pixmap root_pixmap( pDisplay, (Drawable&)dr,
						DisplayWidth(pDisplay,DefaultScreen(pDisplay)), DisplayHeight(pDisplay,DefaultScreen(pDisplay)));
		DEBUG_ONLY(printf("DefaultRootPixmap(pDiplay=%p) : %08x\n", pDisplay, (unsigned)root_window.get()));
		return root_pixmap;
	}

	int Display::DefScreen()
	{
		return DefaultScreen( pDisplay );
	}
	
	Colormap Display::DefColorMap()
	{
		Colormap cmap( pDisplay, DefaultColormap( pDisplay, DefScreen() ) );
		DEBUG_ONLY(printf("DefaultColormap(pDisplay=%p, screen=%d\n)", pDisplay, DefScreen()));
		return cmap;
	}
	
	Window Display::CreateSimpleWindow( Window parent, int x, int y, unsigned int width, unsigned int height, 
													unsigned int border_width, unsigned long border_color, unsigned long back_color )
	{
#ifdef _LINUX	//for NSV3
		int VinfoCnt = 0;
//		Visual* Vinfo = DefaultVisual(pDisplay,DefaultScreen(pDisplay));

		::XVisualInfo *xvi;
		::XVisualInfo vi_in;
		::Visual* vis;
		int nvi;
		vi_in.screen = DefaultScreen(pDisplay);
#ifdef NB_V1//暫定対応
		vi_in.depth = DEPTH_BITNUM;
#else
		vi_in.depth = 24;
#endif
		xvi = XGetVisualInfo(pDisplay,
		                     VisualScreenMask |
		                     VisualDepthMask,
		                     &vi_in,
		                     &nvi);
		printf("%d\n",xvi);
//		XRenderPictFormat *fmt = XRenderFindVisualFormat(pDisplay,xvi[0].visual);
		vis = xvi[0].visual;
		vis->red_mask = 0x000000ff;
		vis->blue_mask = 0x00ff0000;
		XSetWindowAttributes attr;
		attr.backing_store = NotUseful;
		attr.override_redirect = 0;
//		attr.colormap = XCreateColormap(pDisplay, parent.get(),
//		                                vis, AllocNone);
		attr.border_pixel = (0xff000000)|(border_color);
		attr.background_pixel = (0xff000000)|(back_color);
		attr.background_pixmap = None;
		attr.bit_gravity = NorthWestGravity;
		attr.win_gravity = NorthWestGravity;
		attr.save_under = 0;
		attr.do_not_propagate_mask = NoEventMask;
		attr.event_mask = KeyPressMask |
		  KeyReleaseMask |
		  ButtonPressMask |
		  ButtonReleaseMask |
		  EnterWindowMask |
		  LeaveWindowMask |
		  PointerMotionMask |
		  ExposureMask |
		  VisibilityChangeMask |
		  StructureNotifyMask |
		  FocusChangeMask |
		  PropertyChangeMask |
		  ColormapChangeMask;
		::Window win = XCreateWindow(pDisplay, parent.get(),
		                    x, y, width, height, 0,
#ifdef NB_V1//暫定対応
							DEPTH_BITNUM,
#else
		                    24,
#endif							

		                    InputOutput,
		                    vis,
		                    CWBackingStore |
		                    CWOverrideRedirect |
//		                    CWColormap |
		                    CWBorderPixel |
							CWBackPixel|
		                    CWBackPixmap |
		                    CWSaveUnder |
		                    CWDontPropagate |
		                    CWEventMask |
		                    CWBitGravity |
		                    CWWinGravity,
		                    &attr);
		XFree((void*)xvi);
		XSync(pDisplay, false);
//		XMapWindow(pDisplay,win);
//		Cursor cursor = XCreateFontCursor(pDisplay, XC_top_left_arrow );		//Linux Pointer : for mouse pointer
//		XDefineCursor(pDisplay, win, cursor);
#else
		::Window win = XCreateSimpleWindow( pDisplay, parent.get(), x, y, width, height, border_width, border_color, back_color );

		// [NSV3 Porting]
		Cursor cursor = XCreateFontCursor(pDisplay, XC_top_left_arrow );
		XDefineCursor(pDisplay, win, cursor);
		//XFlush(pDisplay);
		//

		DEBUG_ONLY(printf("XCreateSimpleWindow : window=%08lx\n", win));
#endif



#ifdef NB_V1//暫定対応(カーソルの表示)
		Cursor cursor = XCreateFontCursor(pDisplay, XC_top_left_arrow );
		XDefineCursor(pDisplay, win, cursor);
#endif


		return Window(pDisplay, win, parent.get(), true);
	}
	
#if 1
	unsigned long Display::WhitePix( int screen )
	{
		long pix = WhitePixel( pDisplay, screen );
		DEBUG_ONLY(printf("WhitePixel(pDisplay=%p, screen=%d) : %08lx\n", pDisplay, screen, pix));
		return pix;
	}
	
	unsigned long Display::BlackPix( int screen )
	{
		long pix = BlackPixel( pDisplay, screen );
		DEBUG_ONLY(printf("BlackPixel(pDisplay=%p, screen=%d) : %08lx\n", pDisplay, screen, pix));
		return pix;
	}
#endif
	
	int Display::GetConnectionDescriptor()
	{
		int ret = ConnectionNumber( pDisplay );
		DEBUG_ONLY(printf("ConnectionNumber=%d\n", ret));
		return ret;
	}

	Atom Display::InternAtom(const char* name)
	{
		return XInternAtom( pDisplay, name, false );
	}

	/** Xサーバから届いたメッセージをウィンドウにディスパッチする */	
	void Display::Dispatch()
	{
		xw::Window *win;
		while( XPending( pDisplay ) )
		{
			XEvent evt;
			XNextEvent( pDisplay, &evt );

			// イベントの宛て先のウィンドウのWindowオブジェクトを作り、メッセージを処理する
#ifndef _LINUX //handling for memory leak
			Window( evt ).OnEvent( evt );
#else
			win = new Window( evt );
			win->OnEvent(evt);
			delete(win);
#endif
			XSync(pDisplay,false);
		}
	}
//===========================================
// [NSV3 Porting]: Event handling for expose
//===========================================
	bool Display::Dispatch_expose()
	{
		XEvent evt;
		if (XCheckTypedEvent( pDisplay, Expose, &evt )) {
			Window( evt ).OnEvent( evt );
			return true;
		}
		return false;
	}

#if 0
	void Display::Dispatch( HWND hWnd, UINT msg )
	{
		hWnd->win.OnEvent( msg );
	}
#endif 
	void Display::Dispatch( HWND hWnd, unsigned int msg, unsigned int wParam, long lParam )
	{
		hWnd->win.OnEvent( msg, wParam, lParam );
	}

	bool Display::HasEvent( const Window& window, int type, unsigned int Remove ) const
	{
	// [NSV3 Porting]: Implementation for peek message

	XEvent evt;
			if(XCheckWindowEvent(window.GetDisplay(),window.get(),type,&evt))
				{
			if(Remove != PM_REMOVE)
			XPutBackEvent(window.GetDisplay(),&evt);

			return true;
	}
		return false;


	}

	//void Display::initFonts()
	//{
		//for (int i=0; i < 6; i++)
		//{
			//strcpy(fontDataList[i].fontName, fontList[i]);
			//fontDataList[i].utf8 = Font(pDisplay, fontFileList[i][0]);//"-rough_88");
			//fontDataList[i].utf16 = Font(pDisplay, fontFileList[i][1]);
		//}
	//}
	Font Display::LoadFont(const char* name)	// name:フォント名
	{
		//return Font( pDisplay, name );
	}
	
	Font Display::LoadFont(int mode)			// mode:フォントID（NS_FONT_で始まる定数。）
	{
		//[NSV3 Porting]
		//if(utf8_flag == true)
			//return fontDataList[mode].utf8;
		//else if(utf8_flag == false)
			//return fontDataList[mode].utf16;
		//return font;
	}
//=================================
	// [NSV3 Porting]: ScreenSaver
//=================================
#ifdef _LINUX
	void Display::ActivateScreenSaver()
	{
		XActivateScreenSaver(pDisplay);
		//XFlush(pDisplay);
	}
#endif
//=================================
//[NSV3 Porting]: Flash (reset screensaver)
//=================================
#ifdef _LINUX
	void Display::ResetScreenSaver()    //[NSV3 Porting]: Flash (reset screensaver)
	{
	    XResetScreenSaver(pDisplay);
	    //XFlush(pDisplay);
	}
#endif
//====================================
	//[NSV3 Porting]: Screen Capture
//===================================
	xscreenshot* Display::GetScreenCapture()				//[NSV3 Porting]: Screen Capture
	{
		XWindowAttributes xattr;
		XGetWindowAttributes(pDisplay, DefaultRootWindow(pDisplay), &xattr);

		XImage *ximage = XGetImage(pDisplay, DefaultRootWindow(pDisplay), 0, 0, xattr.width, xattr.height, XAllPlanes(), ZPixmap);
//		int x,y,top_y,bottom_y;
//		unsigned long pixelvalue1, pixelvalue2;
//		for (top_y=0 ; top_y<xattr.height/2 ; top_y++)
//		{
//			for (x=0 ; x<xattr.width ; x++)
//			{
//				pixelvalue1 = XGetPixel(ximage, x, top_y);
//				bottom_y = xattr.height - (top_y+1);
//				if (top_y != bottom_y)
//				{
//					pixelvalue2 = XGetPixel(ximage, x, bottom_y);
//					XPutPixel(ximage, x, top_y, pixelvalue2);
//				}
//				XPutPixel(ximage, x, bottom_y, pixelvalue1);
//			}
//		}
//		XPutImage(pDisplay, DefaultRootWindow(pDisplay), XCreateGC(pDisplay, DefaultRootWindow(pDisplay), 0, NULL), ximage, 0, 0, 0, 0, xattr.width, xattr.height);
		xscreenshot *img = (xscreenshot *) malloc(sizeof(xscreenshot));
		img->width = ximage->width;
		img->height = ximage->height;
#ifdef _LINUX //for NSV3
		for(int i=0;i<(4*ximage->width*ximage->height);i+=4){
			char red = ximage->data[i+2];
			char blue = ximage->data[i];
			ximage->data[i] = red;
			ximage->data[i+2] = blue;
		}
#endif
		img->data = ximage->data;
		return img;
	}
	/*=================================================================================
	 * 								xw::Drawable
	=================================================================================*/
	
	GraphicContext Drawable::CreateGC()
	{
		return GraphicContext( *this );
	}
	//==========================================
	// [NSV3 Porting]: create GC for Pixmap
	//===========================================
	GraphicContext Drawable::CreateGC_pixmap(Drawable& d)
	{
		return GraphicContext( *this, d );
	}


	/*=================================================================================
	 * 								xw::Pixmap
	=================================================================================*/
	
	Pixmap::Pixmap()
	{
	}
	
	Pixmap::Pixmap( ::Display* pDisplay, Drawable& d, unsigned width, unsigned height )
	: pImpl( new Impl(pDisplay, d, width, height) )
	{
	}
	
	
	/*=================================================================================
	 * 								xw::Pixmap::Impl
	=================================================================================*/
	
	Pixmap::Impl::Impl( ::Display* pDisplay, Drawable& d, unsigned width, unsigned height )
	: pDisplay(pDisplay)
	{
#ifdef NB_V1//暫定対応
		long depth = DEPTH_BITNUM;//DefaultDepth(pDisplay, d.get()); // [NSV3 Porting]: hard coded to 24 depth Later to use DefaultDepth function
#else
		long depth = 24;//DefaultDepth(pDisplay, d.get()); // [NSV3 Porting]: hard coded to 24 depth Later to use DefaultDepth function
#endif
		pixmap = ::XCreatePixmap( pDisplay, d.get(), width, height, depth);
		printf("XCreatePixmap(width=%d, height=%d)\n",
					width, height);
		DEBUG_ONLY(printf("XCreatePixmap(pDisplay=%p, drawable=%08lx, width=%d, height=%d) : %08lx\n",
			pDisplay, d.get(), width, height, pixmap));
	}
	
	Pixmap::Impl::~Impl()
	{
		::XFreePixmap( pDisplay, pixmap );
		DEBUG_ONLY(printf("XFreePixmap(pDisplay=%p)\n", pDisplay));
	}
	
	
	
	
	/*=================================================================================
	 * 								xw::Window
	=================================================================================*/
//===============================================
// [NSv3 Porting] Added for Touch ID tracking
//===============================================
#ifdef _LINUX
	int Window::iTouchID;
#endif/*_LINUX*/
	// デフォルトコンストラクタ
	Window::Window()
	{
	}

	// 与えられた実体を指すように構築するコンストラクタ
	Window::Window( ImplPtr _pImpl )
	: pImpl( _pImpl )
	{
		assert(pImpl);
	}

	// ウィンドウオブジェクト生成時に呼び出すコンストラクタ
	Window::Window(::Display* display, ::Window window, bool destroy)
	: pImpl( new Impl(display, window, destroy) )
	{
		assert(pImpl);
//		SetPtrProperty(display, window, szWindowImplPtrName, pImpl.get());
	}

	// ウィンドウオブジェクト生成時に呼び出すコンストラクタ
	Window::Window(::Display* display, ::Window window, ::Window Parent, bool destroy)
	: pImpl( new Impl(display, window, Parent, destroy) )
	{
		assert(pImpl);
//		SetPtrProperty(display, window, szWindowImplPtrName, pImpl.get());
	}

	// メッセージ処理のためにオブジェクトを復元するコンストラクタ
	Window::Window( const XEvent& evt )
	{
//====================================================
// [NSV3 Porting] Added for XI xtension 
//====================================================	
#ifndef _LINUX
//		pImpl = ImplPtr( (Impl*)GetPtrProperty(evt.xany.display, evt.xany.window, szWindowImplPtrName ) );
		pImpl = ImplPtr( Impl::Find( evt.xany.window ) );
#else
		if (evt.xcookie.type == GenericEvent &&
			evt.xcookie.extension == XIOpcode &&
			XGetEventData(evt.xcookie.display, &evt.xcookie)){
			XIDeviceEvent *d = NULL;
			d = (XIDeviceEvent *)evt.xcookie.data;
			pImpl = ImplPtr( Impl::Find( d->event ) );
//			XFreeEventData(evt.xcookie.display, &evt.xcookie);
		}
		else{
			pImpl = ImplPtr( Impl::Find( evt.xany.window ) );
		}
#endif/*_LINUX*/
#ifndef _LINUX					//handling of window id being zero
		assert(pImpl);
#endif
	}
//========================================================
// [NSv3 Porting] function returns the Touch ID
//========================================================
#ifdef _LINUX
	int Window::GetTouchID()
	{
		return iTouchID;
	}
#endif/*_LINUX*/

	// オブジェクトから実装をデタッチする
	void* Window::Detach()
	{
		assert(pImpl);
		//返したポインタが使われているうちに削除されないように参照カウンタを加算しておく
		pImpl->AddRef();
		return pImpl.get();
	}
	
	// デタッチしたポインタをアタッチする
	void Window::Attach( void* _pDetached )
	{
		Impl* pDetached = reinterpret_cast<Impl*>(_pDetached);
		assert(pDetached != NULL);
		assert(typeid(Impl) == typeid(*pDetached));
		pImpl = ImplPtr( pDetached );
		// デタッチしたときの加算を復元する
		pImpl.get()->Release();
	}
	
	// Xサーバから、このウィンドウに対するイベントが送られてきたときに呼び出される
	void Window::OnEvent( XEvent& evt )
	{
#ifdef _LINUX					//handling of window id being zero
		if (pImpl == NULL){
			if (evt.xcookie.type == GenericEvent &&
				evt.xcookie.extension == XIOpcode /*&&
				XGetEventData(GetDisplay(), &evt.xcookie)*/){
			XFreeEventData(GetDisplay(), &evt.xcookie);
			}
			return ;
		}
#else
		assert(pImpl);
#endif
		assert(pImpl->pfnWndProc);
//===================================
// [NSV3 Porting] Used for mouse move handling
//===================================
#ifdef _LINUX		
		static int MouseMoveX = 0, MouseMoveY = 0;
		static int MouseMoveXmin = 0, MouseMoveYmin = 0, MouseMoveXmax = 0, MouseMoveYmax = 0;
#endif /*_LINUX*/

//===================================
// [NSV3 Porting] added for Touch events
//===================================
#ifdef _LINUX
		static int T1MouseMoveX = 0, T1MouseMoveY = 0;
		static int T1MouseMoveXmin = 0, T1MouseMoveYmin = 0, T1MouseMoveXmax = 0, T1MouseMoveYmax = 0;
		static int T2MouseMoveX = 0, T2MouseMoveY = 0;
		static int T2MouseMoveXmin = 0, T2MouseMoveYmin = 0, T2MouseMoveXmax = 0, T2MouseMoveYmax = 0;
		static int TouchOffset = 25;
#endif /*_LINUX*/
		
		::WIN_MSG maui_msg;
		memset( &maui_msg, 0x00, sizeof(WIN_MSG));
		maui_msg.any_win.com.type = MSG_TYPE_WIN;
//===========================================================================================
// [NSV3 Porting] <handling of flag so that it won't be true if there is no window creation>
//============================================================================================
#ifdef _LINUX
		btn_release = false;
#endif /* _LINUX */
		// XWindowメッセージ→MAUIイベントメッセージへ変更
//====================================================
// [NSV3 Porting] check XI event or X event and respective operation
//====================================================
		if (evt.xcookie.type == GenericEvent &&
			evt.xcookie.extension == XIOpcode /*&&
			XGetEventData(GetDisplay(), &evt.xcookie)*/){

			XIDeviceEvent *d = NULL;
			d = (XIDeviceEvent *)evt.xcookie.data;
			switch(evt.xcookie.evtype)
			{
				case XI_TouchBegin:
					bBtnPressCnfrm = true;
					maui_msg.button.wtype	= WIN_MSG_BUTTON_DOWN;
					maui_msg.button.windev	= GetDisplay();
					maui_msg.button.win		= Detach();
					maui_msg.button.root_pos.x = d->root_x;
					maui_msg.button.root_pos.y = d->root_y;		//[NSV3 Porting]: for move popup
					maui_msg.button.position.x = d->event_x;
					maui_msg.button.position.y = d->event_y;
					maui_msg.button.button = 1; // 1 : Represents the left button of mouse is clicked
												// 2 : Represents the right button of mouse is cliked
					iTouchID = d->detail;
					if((btTouchCount & 0x01) == 0){
						T1MouseMoveX = maui_msg.button.root_pos.x ;
						T1MouseMoveY = maui_msg.button.root_pos.y;
						T1MouseMoveXmin = T1MouseMoveX - TouchOffset;
						T1MouseMoveYmin = T1MouseMoveY - TouchOffset;
						T1MouseMoveXmax = T1MouseMoveX + TouchOffset;
						T1MouseMoveYmax = T1MouseMoveY + TouchOffset;
						btTouchCount |= 0x01;
						dTouchDetails[0] = d->detail;
					}
					else if((btTouchCount & 0x02) == 0){
						T2MouseMoveX = maui_msg.button.root_pos.x ;
						T2MouseMoveY = maui_msg.button.root_pos.y;
						T2MouseMoveXmin = T2MouseMoveX - TouchOffset;
						T2MouseMoveYmin = T2MouseMoveY - TouchOffset;
						T2MouseMoveXmax = T2MouseMoveX + TouchOffset;
						T2MouseMoveYmax = T2MouseMoveY + TouchOffset;
						btTouchCount |= 0x02;
						dTouchDetails[1] = d->detail;
					}
					//Added for precaution, in particular time some TouchUp events are not getting from event qeue
					//which results in improper navigation of touches so clear the existing touch details and update with current details- 
					//<--------there may be some condition, in two touch such that------> 
					// if there are two touch present on display and one of touch's up event is not got while actualy
					//that touch has unpressed and another touch kept as it is without moving, and int that case if suppose the 
					//other touch is done; then below condition fails, since second touch's(which is kept without moving) up event not got
					//and we are try to clear touch variables. This condition should not happen if up-event of particular touch is not get
					//then its library problem
					else{
						if((btTouchCount == 0x03) && (dTouchDetails[0] != d->detail) && (dTouchDetails[1] != d->detail))
						{
							btTouchCount = 0;
							T1MouseMoveX = maui_msg.button.root_pos.x ;
							T1MouseMoveY = maui_msg.button.root_pos.y;
							T1MouseMoveXmin = T1MouseMoveX - TouchOffset;
							T1MouseMoveYmin = T1MouseMoveY - TouchOffset;
							T1MouseMoveXmax = T1MouseMoveX + TouchOffset;
							T1MouseMoveYmax = T1MouseMoveY + TouchOffset;
							btTouchCount |= 0x01;
							dTouchDetails[0] = d->detail;
						}
					}

					break;
				case XI_TouchUpdate:
					maui_msg.winptr.wtype	= WIN_MSG_PTR;
					maui_msg.winptr.windev	= GetDisplay();
					maui_msg.winptr.win		= Detach();
					maui_msg.winptr.root_pos.x = d->root_x;
					maui_msg.winptr.root_pos.y = d->root_y;
					maui_msg.winptr.position.x = d->event_x;
					maui_msg.winptr.position.y = d->event_y;
					iTouchID = d->detail;
					if(btTouchCount != 0){
						if(d->detail == dTouchDetails[0]){
							if(((maui_msg.winptr.root_pos.x > T1MouseMoveXmin) &&
								(maui_msg.winptr.root_pos.x < T1MouseMoveXmax) &&
								(maui_msg.winptr.root_pos.y > T1MouseMoveYmin) &&
								(maui_msg.winptr.root_pos.y < T1MouseMoveYmax)) /*&& (bBtnPressCnfrm)*/){
								XFreeEventData(GetDisplay(), &evt.xcookie);
								return;
							}
							else{
								T1MouseMoveXmin = maui_msg.winptr.root_pos.x - TouchOffset;
								T1MouseMoveXmax = maui_msg.winptr.root_pos.x + TouchOffset;
								T1MouseMoveYmin = maui_msg.winptr.root_pos.y - TouchOffset;
								T1MouseMoveYmax = maui_msg.winptr.root_pos.y + TouchOffset;
							}
						}
						else if(d->detail == dTouchDetails[1]){
							if(((maui_msg.winptr.root_pos.x > T2MouseMoveXmin) &&
								(maui_msg.winptr.root_pos.x < T2MouseMoveXmax) &&
								(maui_msg.winptr.root_pos.y > T2MouseMoveYmin) &&
								(maui_msg.winptr.root_pos.y < T2MouseMoveYmax)) /*&& (bBtnPressCnfrm)*/){
								XFreeEventData(GetDisplay(), &evt.xcookie);
								return;
							}
							else{
								T2MouseMoveXmin = maui_msg.winptr.root_pos.x - TouchOffset;
								T2MouseMoveXmax = maui_msg.winptr.root_pos.x + TouchOffset;
								T2MouseMoveYmin = maui_msg.winptr.root_pos.y - TouchOffset;
								T2MouseMoveYmax = maui_msg.winptr.root_pos.y + TouchOffset;
							}
						}
					}
					break;
				case XI_TouchEnd:
					btn_release = true;		//NSv3 porting: for Planio #240
					maui_msg.button.wtype	= WIN_MSG_BUTTON_UP;
					maui_msg.button.windev	= GetDisplay();
					maui_msg.button.win		= Detach();
					maui_msg.button.root_pos.x = d->root_x;
					maui_msg.button.root_pos.y = d->root_y;		//[NSV3 Porting]: for move popup
					maui_msg.button.position.x = d->event_x;
					maui_msg.button.position.y = d->event_y;
					maui_msg.button.button	= evt.xbutton.button;
					maui_msg.button.button = 1;
					iTouchID = d->detail;
					if(d->detail == dTouchDetails[0]){
						btTouchCount &= 0xFE;
					}
					else if(d->detail == dTouchDetails[1]){
						btTouchCount &= 0xFD;
					}
					if(btTouchCount == 0)
						bBtnPressCnfrm = false;
					break;	
				case XI_Motion:
					maui_msg.winptr.wtype	= WIN_MSG_PTR;
					maui_msg.winptr.windev	= GetDisplay();
					maui_msg.winptr.win		= Detach();
					maui_msg.winptr.root_pos.x = d->root_x;
					maui_msg.winptr.root_pos.y = d->root_y;
					maui_msg.winptr.position.x = d->event_x;
					maui_msg.winptr.position.y = d->event_y;

					if(btTouchCount != 0){
						XFreeEventData(GetDisplay(), &evt.xcookie);
						return;
					}
//					return;
					break;									
				default:
					break;
			}
			XFreeEventData(GetDisplay(), &evt.xcookie);
		}
		else{
		switch( evt.type )
		{	
			case KeyPress:
				maui_msg.winkey.wtype	= WIN_MSG_KEY_DOWN;
				maui_msg.winkey.windev	= GetDisplay();
				maui_msg.winkey.win		= Detach();
				// NSV3 Porting: get keysym values for left and right arrow keys
				if(evt.xkey.keycode == 114 || evt.xkey.keycode == 113)				
#ifdef NB_V1
					XLookupString(&evt.xkey,NULL,0,(KeySym *)&maui_msg.winkey.keysym,0);
#else
					XLookupString(&evt.xkey,NULL,0,&maui_msg.winkey.keysym,0);
#endif
				else
					XLookupString(&evt.xkey,(char *)&maui_msg.winkey.keysym,2,NULL,0);
				break;
			case ButtonPress:
//====================================================
// [NSV3 Porting] confirming button press
//====================================================
#ifdef _LINUX
				bBtnPressCnfrm = true;	
#endif /*_LINUX*/											   
			// 押す
				maui_msg.button.wtype	= WIN_MSG_BUTTON_DOWN;
				maui_msg.button.windev	= GetDisplay();
				maui_msg.button.win		= Detach();
				maui_msg.button.root_pos.x = evt.xbutton.x_root;
				maui_msg.button.root_pos.y = evt.xbutton.y_root;		//[NSV3 Porting]: for move popup
				maui_msg.button.position.x = evt.xbutton.x;
				maui_msg.button.position.y = evt.xbutton.y;
//====================================================
// [NSV3 Porting] defining region for detecting mouse move
//====================================================
#ifdef _LINUX
				MouseMoveX = maui_msg.button.root_pos.x ;
				MouseMoveY = maui_msg.button.root_pos.y;
				MouseMoveXmin = MouseMoveX - 10;
				MouseMoveYmin = MouseMoveY - 10;
				MouseMoveXmax = MouseMoveX + 10;
				MouseMoveYmax = MouseMoveY + 10;
#endif /*_LINUX*/				
				maui_msg.button.button	= evt.xbutton.button;
				if( maui_msg.button.button == 3 ){ 
					// 中央ボタンが押されたときは右ボタンマウス押下したことにする
					maui_msg.button.button = 2;	
				}
					break;
			case KeyRelease:
				maui_msg.winkey.wtype	= WIN_MSG_KEY_UP;
				maui_msg.winkey.windev	= GetDisplay();
				maui_msg.winkey.win		= Detach();
					// NSV3 Porting: get keysym values for left and right arrow keys
				if(evt.xkey.keycode == 114 || evt.xkey.keycode == 113)
#ifdef NB_V1
					XLookupString(&evt.xkey,NULL,0,(KeySym *)&maui_msg.winkey.keysym,0);
#else
					XLookupString(&evt.xkey,NULL,0,&maui_msg.winkey.keysym,0);
#endif
				else
					XLookupString(&evt.xkey,(char *)&maui_msg.winkey.keysym,2,NULL,0);
				break;
			case ButtonRelease:
//====================================================
// [NSV3 Porting] confirming button release
//====================================================
#ifdef _LINUX
				bBtnPressCnfrm = false;						
#endif /*_LINUX*/							
			// 離す
				btn_release = true;		//NSv3 porting: for Planio #240
				maui_msg.button.wtype	= WIN_MSG_BUTTON_UP;
				maui_msg.button.windev	= GetDisplay();
				maui_msg.button.win		= Detach();
				maui_msg.button.root_pos.x = evt.xbutton.x_root;
				maui_msg.button.root_pos.y = evt.xbutton.y_root;		//[NSV3 Porting]: for move popup
				maui_msg.button.position.x = evt.xbutton.x;
				maui_msg.button.position.y = evt.xbutton.y;
				maui_msg.button.button	= evt.xbutton.button;
				if( maui_msg.button.button == 3 ){ 
					// 中央ボタンが離されたときは右ボタンマウス押下したことにする
					maui_msg.button.button = 2;	
				}
				break;
			case Expose:
			// 描画
				maui_msg.expose.wtype	= WIN_MSG_EXPOSE;
				maui_msg.expose.windev	= GetDisplay();
				maui_msg.expose.win		= Detach();
				maui_msg.expose.exposed.x		= evt.xexpose.x;
				maui_msg.expose.exposed.y		= evt.xexpose.y;
				maui_msg.expose.exposed.width	= evt.xexpose.width;
				maui_msg.expose.exposed.height	= evt.xexpose.height;
				break;
//====================================================
// [NSV3 Porting] added for detecting mouse dragging events
//====================================================	
#ifdef _LINUX			
			case MotionNotify:
				maui_msg.winptr.wtype	= WIN_MSG_PTR;
				maui_msg.winptr.windev	= GetDisplay();
				maui_msg.winptr.win		= Detach();
				maui_msg.winptr.root_pos.x = evt.xmotion.x_root;
				maui_msg.winptr.root_pos.y = evt.xmotion.y_root;
				maui_msg.winptr.position.x = evt.xmotion.x;
				maui_msg.winptr.position.y = evt.xmotion.y;
				//if touch is done then return from the motion event
				if(btTouchCount != 0){
					return;
				}
				if(bBtnPressCnfrm){
					//if mouse movement coordinates are within the region of Button press
					//then do not process mouse move operation
					if(((maui_msg.winptr.root_pos.x > MouseMoveXmin) &&
						(maui_msg.winptr.root_pos.x < MouseMoveXmax) &&
						(maui_msg.winptr.root_pos.y > MouseMoveYmin) &&
						(maui_msg.winptr.root_pos.y < MouseMoveYmax)) /*&& (bBtnPressCnfrm)*/){
						return;
					}
	//				printf("MotionNotify : Window = %d \n",evt.xmotion.window);
					MouseMoveXmin = maui_msg.winptr.root_pos.x -10;
					MouseMoveXmax = maui_msg.winptr.root_pos.x +10;
					MouseMoveYmin = maui_msg.winptr.root_pos.y -10;
					MouseMoveYmax = maui_msg.winptr.root_pos.y +10;
				}
				break;
#endif /*_LINUX*/
			default:
			// その他(適当な値を返す)
				maui_msg.any_win.wtype	= WIN_MSG_CURPOS_REQ;
				maui_msg.any_win.windev = GetDisplay();
				maui_msg.any_win.win		= Detach();
				break;
			}
		}	
		
		pImpl->pfnWndProc( &maui_msg, NULL );
	}
	
	void Window::OnEvent( unsigned int msg, unsigned int wParam, long lParam )
	{
		// [NSV3 Porting]: Checking impl object
		if(pImpl->Find())
		{
		assert(pImpl);
		assert(pImpl->pfnWndProc);
		
		typedef void (*MAUI_CALLBACK_C)(const void *msg);
		
		::WIN_MSG maui_msg = {0};
		maui_msg.any_win.com.type	= msg;
		maui_msg.any_win.com.callback = (MAUI_CALLBACK_C)pImpl->pfnWndProc;
		maui_msg.any_win.wtype		= (WIN_MSG_TYPE)-1;
		maui_msg.any_win.windev 	= pImpl->pDisplay;
		maui_msg.any_win.win		= Detach();
		
		USER_DATA user_data = {0};
		user_data.wParam = wParam;
		user_data.lParam = lParam;
		
		assert(pImpl);
		assert(pImpl->pfnWndProc);
		pImpl->pfnWndProc( &maui_msg, &user_data );
		}
	}

	::Display* Window::GetDisplay() const
	{
		assert(pImpl);
		return pImpl->pDisplay;
	}
	
	::Drawable Window::get() const
	{
		assert(pImpl);
		return pImpl->window;
	}
	
	void Window::RestackWindows(std::vector<Window> child, int nWins)
		{
			xw::Window  wCurWin;
			::Window* wins = (::Window*)malloc(sizeof(::Window));
			for(int cnt = 0; cnt<nWins; cnt++){
				wCurWin = child.at(cnt);
				wins[cnt] = wCurWin.get();
			}
			XRestackWindows(pImpl->pDisplay,wins,nWins);
		}

	/*=================================================================================
	 * 								xw::Window::Impl
	=================================================================================*/

	Window::Impl::ID2Impl Window::Impl::id2Impl;
	
	Window::Impl::Impl(::Display* display, ::Window _window, bool _destroy)
	: pDisplay(display), window(_window), destroy(_destroy), pfnWndProc(NULL), bDirty(true)
	{
		id2Impl.insert(ID2Impl::value_type(window, this));
	}
/****************************************************/
/* Window::Impl::Impl()					  		   		*/
/* Introduced new constructor, kept copied Parent window ID	*/
/* @note Date(2019.08.13) [NSV3]						*/
/****************************************************/
#ifdef _LINUX	
	Window::Impl::Impl(::Display* display, ::Window _window, ::Window Parent, bool _destroy)
	: pDisplay(display), window(_window), destroy(_destroy), ParentWin(Parent), pfnWndProc(NULL), bDirty(true)
	{
		id2Impl.insert(ID2Impl::value_type(window, this));
	}
#endif/*_LINUX*/

	Window::Impl::~Impl()
	{
		if(destroy)
		{
			DEBUG_ONLY(printf("XDestroyWindow : window=%08lx\n", window));
			XDestroyWindow( pDisplay, window );
			id2Impl.erase(window);
		}
	}
	
	Window::Impl* Window::Impl::Find( ::Window window )
	{
		ID2Impl::iterator p = id2Impl.find( window );
		return ( p == id2Impl.end() ) ? NULL : p->second;
	}
	
	// [NSV3 Porting]: Iterating ID2Impl to search Impl object
		bool Window::Impl::Find( )
		{
			ID2Impl::iterator pFound;
			for(pFound = id2Impl.begin(); pFound != id2Impl.end(); ++pFound)
			{
				if(pFound->second == this)
					return true;
			}
			return false;
		}
	void Window::Impl::MapWindow()
	{
		XMapWindow( pDisplay, window );	
		//XFlush(pDisplay);
		DEBUG_ONLY(printf("XMapWindow(pDisplay=%p, window=%08lx)\n", pDisplay, window));
	}
	
	void Window::Impl::SelectInput(long event_mask)
	{
		XSelectInput( pDisplay, window, event_mask );
		DEBUG_ONLY(printf("XSelectInput(pDisplay=%p, window=%08lx)\n", pDisplay, window));
	}
//====================================================
// [NSV3 Porting] Used to Select XI event to be used
//====================================================
#ifdef _LINUX
	void Window::Impl::XISelectInput()
	{
		XIEventMask eventmask;
		unsigned char* Ximask = (unsigned char*)malloc(sizeof(unsigned int));
		memset(Ximask,0,sizeof(unsigned int));

		//Setting the TouchBegin,TouchUpdate and TouchEnd Event Mask
		XISetMask(Ximask, XI_TouchBegin);
		XISetMask(Ximask, XI_TouchUpdate);
		XISetMask(Ximask, XI_TouchEnd);
		XISetMask(Ximask, XI_Motion);

		eventmask.deviceid = 2;
		eventmask.mask_len = sizeof(Ximask); /* always in bytes */
		eventmask.mask = Ximask;

		/* select on the window */
		XISelectEvents(pDisplay, window, &eventmask, 1);
		free(Ximask);
	}
#endif/*_LINUX*/

	void Window::Impl::XFlushDisp()//a__ [NSV3 Porting]
	{
		//XFlush( pDisplay);
	}
	void Window::Impl::RegistWndProc( Pfn_CallBack _pWndProc )
	{
		pfnWndProc = _pWndProc;
	}
	
	bool Window::Impl::GetWindowAttributes( ::XWindowAttributes* attr ) const
	{
		DEBUG_ONLY(printf("XGetWindowAttributes(pDisplay=%p, window=%08lx, attr=%p)\n", pDisplay, window, attr));
		int res = XGetWindowAttributes( pDisplay, window, attr );
		if( 0 == res ){
			return false;
		} 
		return true;
	}
	
	int Window::Impl::ChangeWindowAttributes( unsigned long attrmask, ::XSetWindowAttributes* attr )
	{
		DEBUG_ONLY(printf("XChangeWindowAttributes(pDisplay=%p, window=%08lx, attrmask=%08lux, attr=%p)\n", pDisplay, window, attrmask, attr));
		bDirty = true;
		return XChangeWindowAttributes( pDisplay, window, attrmask, attr );
	}

	bool Window::Impl::DestroyWindow()//a__ [NSV3 Porting]
	{
		//id2Impl.erase(window);
		int res = XDestroyWindow(pDisplay, window);

		XSync(pDisplay,false);
		DEBUG_ONLY(printf("XCloseDisplay(pDisplay=%p, window=%08lx)\n", pDisplay, window));
		if( 0 == res )
		{
			return false;
		}
		return true;
	}
	bool Window::Impl::RaiseWindow()
	{
		int res = XRaiseWindow( pDisplay, window );
		DEBUG_ONLY(printf("XRaiseWindow(pDisplay=%p, window=%08lx)\n", pDisplay, window));

		if( 0 == res )
		{
			return false;
		}
		return true;
	}
	
	bool Window::Impl::LowerWindow()
	{
		int res = XLowerWindow( pDisplay, window );
		DEBUG_ONLY(printf("XLowerWindow(pDisplay=%p, window=%08lx)\n", pDisplay, window));
		if( 0 == res )
		{
			return false;
		}
		return true;
	}
	
	bool Window::Impl::MoveWindow( int x, int y )
	{
		int res = XMoveWindow( pDisplay, window, x, y );
		bDirty = true;
		DEBUG_ONLY(printf("XMoveWindow(pDisplay=%p, window=%08lx)\n", pDisplay, window));
		if( 0 == res )
		{
			return false;
		}
		return true;
	}

	void Window::Impl::GetRect( Rect& _rect ) const
	{
		//ウィンドウの位置とサイズの問い合わせは非常に頻繁に発生する。
		//これを毎回Xサーバに問い合わせると、画面更新処理がとても遅くなるのでキャッシュする。
		if(bDirty)
		{
			::XWindowAttributes attr;
			GetWindowAttributes( &attr );
			_rect.x = attr.x;
			_rect.y = attr.y;
			_rect.width = attr.width;
			_rect.height = attr.height;
			rect = _rect;
			bDirty = false;
		}
		else
		{
			_rect = rect;
		}



	}


	
	bool Window::Impl::QueryTree( Window* parent, std::vector<Window>* child )
	{
		::Window rootID;
		::Window parentID;
		::Window* childID;
		unsigned int nChild;
		
		int res = XQueryTree( pDisplay, window, &rootID, &parentID, &childID, &nChild );
		DEBUG_ONLY(printf("XQueryTree(pDisplay=%p, window=%08lx)\n", pDisplay, window));
		if( 0 == res )
		{
			return false;	
		}
		
		if( parent )
		{
			// 親ウィンドウ
			*parent = Window( pDisplay, parentID, false );
			
		}
		
		// 子ウィンドウ
		if( child )
		{ 
			if( !childID )
			{
				return true;
			}
		
			for( unsigned i = 0; i < nChild; i++ )
			{
				child->push_back( Window( pDisplay, *childID, false ) ); 
				childID++;
			} 
//			XFree( childID );
		}
		
		return true;	
	}
	
	Window::ImplPtr Window::Impl::GetBackSibling() const
	{
		::Window root;
		::Window parent, grandparent;
		::Window *pChild = NULL, *pSibling = NULL;
		unsigned int nChild, nSibling;
		
		// 親ウィンドウを得る
		XQueryTree( pDisplay, window, &root, &parent, &pChild, &nChild );
		DEBUG_ONLY(printf("XQueryTree(pDisplay=%p, window=%08lx)\n", pDisplay, window));
		if( pChild != NULL )
		{
			//子ウィンドウの情報は不要
			XFree(pChild);
		}
		
		// 兄弟ウィンドウを得る
		XQueryTree( pDisplay, parent, &root, &grandparent, &pSibling, &nSibling );
		DEBUG_ONLY(printf("XQueryTree(pDisplay=%p, window=%08lx)\n", pDisplay, parent));
		if( pSibling != NULL )
		{
			// 自ウィンドウを探す
			for( unsigned idx=1; idx < nSibling; ++idx )
			{
				if( pSibling[idx] == window )
				{
					// 自分より一つ後ろのウィンドウを返す
					Window::ImplPtr temp_pImplPtr =	ImplPtr( new Impl( pDisplay, pSibling[idx-1], false ) );	// [NSV3 Porting]: 128 Freeing pSibling after creating object of ImplPtr.
					XFree( pSibling );		
					return temp_pImplPtr;
				}
			}
			XFree( pSibling );
		}
		
		// 兄弟ウィンドウがないか、自分が一番後ろのとき、自ウィンドウを返す
		return ImplPtr( const_cast<Impl*>(this) );
	}
	
	void Window::Impl::GetFocus(::Window * currWindow, int * currStat)
	{
		::XGetInputFocus(pDisplay, currWindow, currStat);
	}
	//このウィンドウに、キーボードフォーカスを設定します
	void Window::Impl::SetFocus()
	{
		::XWindowAttributes attribute; // <-- Added
		::XGetWindowAttributes(pDisplay,window,&attribute); // <-- Added
		if(attribute.map_state == IsViewable ){ // <-- Added
		::XSetInputFocus( pDisplay, window, RevertToParent, CurrentTime );
		}
		::XSync(pDisplay, False);
		DEBUG_ONLY(printf("XSetInputFocus(pDisplay=%p, window=%08lx)\n", pDisplay, window));
	}
	
	void Window::Impl::Dump(char * fnName="Test") const
	{
		char data[1024];
		XWindowAttributes attr;
		GetWindowAttributes(&attr);
		sprintf(data, "Window(%x): "
			"x=%d, y=%d, width=%d, height=%d, border_width=%d, depth=%d, "\
			"visual=%p, root=%d, bit_gravity=%d, win_gravity=%d, "\
			"backing_store=%d, backing_planes=%d, backing_pixel=%d,"\
			"save_under=%d, colormap=%d, map_installed=%d, map_state=%d, "\
			"all_event_masks=%d, your_event_mask=%d, do_not_propagate_mask=%d, "\
			"override_redirect=%d, screen=%p [%s]\n",
			window,
			attr.x, attr.y, attr.width, attr.height, attr.border_width, attr.depth,
			attr.visual, attr.root, attr.bit_gravity, attr.win_gravity,
			attr.backing_store, attr.backing_planes, attr.backing_pixel,
			attr.save_under, attr.colormap, attr.map_installed, attr.map_state,
			attr.all_event_masks, attr.your_event_mask, attr.do_not_propagate_mask,
			attr.override_redirect, attr.screen, fnName
			);

//		printf("%s",data);
//		FILE* pFile = fopen(FILENAME, "a");
//		fprintf(pFile, "%s\n", data);
//		fflush(pFile);
//		fclose(pFile);
	}
	
	
	
	/*=================================================================================
	 * 								xw::Colormap
	=================================================================================*/
	
	Colormap::Colormap(::Display* _pDisplay, ::Colormap& _colormap)
	: pDisplay(_pDisplay), colormap(_colormap), destroy(false)
	{
	}
	
	Colormap::~Colormap()
	{
		//このクラスで生成したカラーマップでなければ破棄しない
		//(デフォルトカラーマップなど)
		if(destroy)
		{
			XFreeColormap(pDisplay, colormap);
			DEBUG_ONLY(printf("XFreeColormap(pDisplay=%p, colormap=%08x)\n", pDisplay, (unsigned)colormap));
		}
	}
	
	long Colormap::AllocPixelByNamedColor( const char* color_name )
	{
		XColor screen_def_return, exact_def_return;
		memset( &screen_def_return, 0, sizeof(XColor) );
		XAllocNamedColor( pDisplay, colormap,
			color_name, &screen_def_return, &exact_def_return);
		DEBUG_ONLY(printf("XAllocNamedColor(pDisplay=%p, colormap=%08x, color_name=%s)\n",
			pDisplay, (unsigned)colormap, color_name));
		
		//エラーの時は0を返す
		return screen_def_return.pixel;
	}
	
	
	
	/*=================================================================================
	 * 								xw::Pixels
	=================================================================================*/
	
	Pixels::Pixels()
	{
	}

	Pixels::Pixels(const Pixels& rhs)
	{
		memcpy( pixels, rhs.pixels, sizeof(pixels) );
	}
	
	Pixels::~Pixels()
	{
	}
	
	void Pixels::AllocColor(Colormap& colormap, int idx,
		unsigned char red, unsigned char green, unsigned char blue)
	{
		//Xlibは、数値でのRGB色入力は16ビットカラーとなる。
		//文字列形式ならば8ビットカラーを解釈できるので、Xlibが解釈可能な文字列形式に変換する
		char color_name[256];

#ifdef NB_V1
		snprintf( color_name, sizeof(color_name), "rgb:%02X/%02X/%02X", red, green, blue );
#else
#ifndef _LINUX	//for NSV3
		snprintf( color_name, sizeof(color_name), "rgb:%02X/%02X/%02X", red, green, blue );
#else
		snprintf( color_name, sizeof(color_name), "rgb:%02X/%02X/%02X", blue, green, red );		//for NSV3
#endif
#endif
		
		pixels[idx] = colormap.AllocPixelByNamedColor( color_name );
	}
	
	
	
	/*=================================================================================
	 * 								xw::GraphicContext::Impl
	=================================================================================*/

	#define ChangeGCValue(valuemask, valuename, value) \
	\
		XGCValues values;\
		XGetGCValues( drawable.GetDisplay(), gc, valuemask, &values );\
		DEBUG_ONLY(printf("XGetGCValues(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
		values.valuename = value;\
		XChangeGC( drawable.GetDisplay(), gc, valuemask, &values );\
		DEBUG_ONLY(printf("XChangeGC(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	\
//==================================================================================================
	//[NSV3 Porting] Macro: To set dash pattern for lines(dotted, broken 1dot-chain, 2dot chain)
//=================================================================================================
	#define SetDash(dash_offset, dash_list, list_length)\
	{\
		XSetDashes( drawable.GetDisplay(), gc, dash_offset, dash_list, list_length );\
	}

	GraphicContext::Impl::Impl( Drawable& _drawable, unsigned long valuemask, XGCValues* values )
	: drawable(_drawable)
	{
		DEBUG_ONLY(printf("XCreateGC : display=%p, drawable=%08x\n",
			drawable.GetDisplay(), (unsigned)drawable.get()));
		gc = XCreateGC( drawable.GetDisplay(), drawable.get(), (values ? valuemask : 0), values );
	}
	// [NSV3 Porting]: create GC
	GraphicContext::Impl::Impl( Drawable& _drawable, Drawable& drawable_win, unsigned long valuemask, XGCValues* values )
	: drawable(_drawable)
	{
		DEBUG_ONLY(printf("XCreateGC : display=%p, drawable=%08x\n",
				drawable_win.GetDisplay(), (unsigned)drawable_win.get()));
		gc = XCreateGC( drawable_win.GetDisplay(), drawable_win.get(), (values ? valuemask : 0), values );
	}

	GraphicContext::Impl::~Impl()
	{
		XFreeGC( drawable.GetDisplay(), gc );
		DEBUG_ONLY(printf("XFreeGC(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));
	}

	void GraphicContext::Impl::SetForeground( unsigned long pixel )
	{
		XSetForeground( drawable.GetDisplay(), gc, pixel );
		DEBUG_ONLY(printf("XSetForeground(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}

	void GraphicContext::Impl::SetBackground( unsigned long pixel )
	{
		XSetBackground( drawable.GetDisplay(), gc, pixel );
		DEBUG_ONLY(printf("XSetBackground(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}

	void GraphicContext::Impl::SetLineWidth( unsigned width )
	{
		ChangeGCValue( GCLineWidth, line_width, width );
	}

//====================================================
// [NSV3 Porting] To get line width set to GC
//====================================================
#ifdef _LINUX
	void GraphicContext::Impl::GetLineWidth(int *LineWidth )
	{
		XGCValues values;
		XGetGCValues( drawable.GetDisplay(), gc, GCLineWidth, &values );
		*LineWidth = values.line_width;
	}
#endif/*_LINUX*/
//===============================================
	//[NSV3 Porting] Function: To set line style
//===============================================
	void GraphicContext::Impl::SetLineStyle( int style)	//[NSV3 Porting]
	{
		ChangeGCValue( GCLineStyle, line_style, style );
	}
//=================================================================================================
	//[NSV3 Porting] Function: To set dash pattern for lines(dotted, broken 1dot-chain, 2dot chain)
//=================================================================================================
	void GraphicContext::Impl::SetDashes( int dash_offset, char const* const dashes, int n )
	{
		SetDash(dash_offset, dashes, n );
		DEBUG_ONLY(printf("XSetDashes(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}
			
	void GraphicContext::Impl::DrawLine( int x1, int y1, int x2, int y2 )
	{
		::XDrawLine( drawable.GetDisplay(), drawable.get(), gc, x1, y1, x2, y2 );
		//XFlush(drawable.GetDisplay());//[NSV3 Porting]
		DEBUG_ONLY(printf("XDrawLine(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\

	}
	
	void GraphicContext::Impl::DrawRect( int x, int y, unsigned int width, unsigned int height )
	{
		::XDrawRectangle( drawable.GetDisplay(), drawable.get(), gc, x, y, width, height );
		//XFlush(drawable.GetDisplay());//[NSV3 Porting]
		DEBUG_ONLY(printf("XDrawRectangle(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
		int a = 0;
		if(a)
		{
		::GC gContext = XCreateGC( drawable.GetDisplay(), drawable.get(), 0, 0 );
    	XDrawRectangle( drawable.GetDisplay(), drawable.get(), gContext, x, y, width, height );
    	//XFlush(drawable.GetDisplay());
    	XFreeGC( drawable.GetDisplay(), gContext );
		}
	}
	
	void GraphicContext::Impl::FillRect(  int x, int y, unsigned int width, unsigned int height )
	{
		::XFillRectangle( drawable.GetDisplay(), drawable.get(), gc, x, y, width, height );
		//XFlush(drawable.GetDisplay());//[NSV3 Porting]
		DEBUG_ONLY(printf("XFillRectangle(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}	
	
	void GraphicContext::Impl::DrawArc( int x, int y, unsigned int width, unsigned int height, int start_angle, int end_angle ) 
	{
		::XDrawArc( drawable.GetDisplay(), drawable.get(), gc, x, y, width , height, start_angle, end_angle );		
		//XFlush(drawable.GetDisplay());//[NSV3 Porting]
		DEBUG_ONLY(printf("XDrawArc(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}		
	
	void GraphicContext::Impl::DrawOval( int x, int y, unsigned int width, unsigned int height ) 
	{
		::XDrawArc( drawable.GetDisplay(), drawable.get(), gc, x, y, width, height, 0, 360*64 );
		//XFlush(drawable.GetDisplay());//[NSV3 Porting]
		DEBUG_ONLY(printf("XDrawArc(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}

	void GraphicContext::Impl::FillArc(int x, int y, unsigned int width, unsigned int height, int start_angle, int end_angle ) 
	{
		::XFillArc( drawable.GetDisplay(), drawable.get(), gc, x, y, width, height, start_angle, end_angle );
		//XFlush(drawable.GetDisplay());//[NSV3 Porting]
		DEBUG_ONLY(printf("XFillArc(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}			

	void GraphicContext::Impl::DrawLines( GFX_POINT *_points, int npoints, int mode ) 
	{
		XPoint* points = (XPoint*)alloca( sizeof(XPoint) * npoints );
		for( int idx=0; idx<npoints; ++idx )
		{
			points[idx].x = _points[idx].x;
			points[idx].y = _points[idx].y;
		}
		::XDrawLines( drawable.GetDisplay(), drawable.get(), gc, points, npoints, mode);
		//XFlush(drawable.GetDisplay());//[NSV3 Porting]
		DEBUG_ONLY(printf("XDrawLines(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}

	void GraphicContext::Impl::FillPolygon( GFX_POINT *_points, int npoints, int shape, int mode ) 
	{
		XPoint* points = (XPoint*)alloca( sizeof(XPoint) * npoints );
		for( int idx=0; idx<npoints; ++idx )
		{
			points[idx].x = _points[idx].x;
			points[idx].y = _points[idx].y;
		}
		::XFillPolygon( drawable.GetDisplay(), drawable.get(), gc, points, npoints, shape, mode);
		//XFlush(drawable.GetDisplay());//[NSV3 Porting]
		DEBUG_ONLY(printf("XFillPolygon(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}

	void GraphicContext::Impl::SetLineAttributes( unsigned line_width,
		int line_style /*= LineSolid*/, int cap_style /*= CapNotLast*/, int join_style /*= JoinMiter*/)
	{
		::XSetLineAttributes( drawable.GetDisplay(), gc, line_width, line_style, cap_style, join_style);
		DEBUG_ONLY(printf("XSetLineAttributes(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}
	
	void GraphicContext::Impl::SetFillStyle( int fill_style /*= FillSolid*/ )
	{
		::XSetFillStyle( drawable.GetDisplay(), gc, fill_style );
		DEBUG_ONLY(printf("XSetFillStyle(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)gc));\
	}

	void GraphicContext::Impl::SetClipRectangle( const Rect& rect )
	{
		int a=0;
		if(a)
			::XSetClipRectangles( drawable.GetDisplay(), gc, 205, 242, const_cast<Rect*>(&rect), 1, Unsorted );
		else
			::XSetClipRectangles( drawable.GetDisplay(), gc, 0, 0, const_cast<Rect*>(&rect), 1, Unsorted );
		DEBUG_ONLY(printf("XSetClipRectangles(pDisplay=%p, gc=%08x)\n", drawable.GetDisplay(), (unsigned)(unsigned)gc));\
	}

	void GraphicContext::Impl::DrawText( int x, int y, ::XTextItem16* items, int nitems )
	{
		assert(0 < nitems);
		::XDrawText16( drawable.GetDisplay(), drawable.get(), gc, x, y, items, nitems );		
	}

	void GraphicContext::Impl::SetClipRect( xw::Rect r ){
		r_clip.x = r.x;
		r_clip.y = r.y;
		r_clip.width = r.width;
		r_clip.height = r.height;
	}

	void GraphicContext::Impl::Dump(char *fnName="test")
	{
		// Get Current time
		char curr_time[256];
		char data[1024];
		time_t rawtime;
		struct tm * timeinfo;

		unsigned long valuemask;
		valuemask  = GCFunction;
		valuemask |= GCPlaneMask;
		valuemask |= GCForeground;
		valuemask |= GCBackground;
		valuemask |= GCLineWidth;
		valuemask |= GCLineStyle;
		valuemask |= GCCapStyle;
		valuemask |= GCJoinStyle;
		valuemask |= GCFillStyle;
		valuemask |= GCFillRule;
		valuemask |= GCTile;
		valuemask |= GCStipple;
		valuemask |= GCTileStipXOrigin;
		valuemask |= GCTileStipYOrigin;
		valuemask |= GCFont;
		valuemask |= GCSubwindowMode;
		valuemask |= GCGraphicsExposures;
		valuemask |= GCClipXOrigin;
		valuemask |= GCClipYOrigin;
//		valuemask |= GCClipMask;
		valuemask |= GCDashOffset;
//		valuemask |= GCDashList;
		valuemask |= GCArcMode;

		XGCValues values = {0};
		Status status = ::XGetGCValues(drawable.GetDisplay(), gc, valuemask, &values);
		assert(status != 0);
		sprintf(data, "GraphicContext(%x): function=%x, plane_mask=%x, foreground=%x, background=%x, "\
				"line_width=%d, line_style=%x, cap_style=%x, join_style=%x, fill_style=%x, "\
				"fill_rule=%x, arc_mode=%x, tile=%x, stipple=%x, ts_x_origin=%d, ts_y_origin=%d, "\
				"font=%x, subwindow_mode=%x, graphics_exposure=%d, clip_x_origin=%d, clip_y_origin=%d, "\
				"clip_mask=%x, dash_offset=%d, dashed=%x [%s]\n",
			gc, values.function, values.plane_mask, values.foreground, values.background,
			values.line_width, values.line_style, values.cap_style, values.join_style, values.fill_style,
			values.fill_rule, values.arc_mode, values.tile, values.stipple, values.ts_x_origin, values.ts_y_origin,
			values.font, values.subwindow_mode, values.graphics_exposures, values.clip_x_origin, values.clip_y_origin,
			values.clip_mask, values.dash_offset, values.dashes, fnName
			);

//		time ( &rawtime );
//		timeinfo = localtime ( &rawtime );
//		sprintf(curr_time, "[%02d:%02d:%02d] -- ", timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
	//	sprintf(curr_time, "[%02d:%02d:%02d] -- ", timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
//		printf("%s",data);
//		FILE* pFile = fopen(FILENAME, "a");
//		fprintf(pFile, "%s\n", data);
//		fflush(pFile);
//		fclose(pFile);
	}

#if 0
	void GraphicContext::Impl::Dump()
	{
		unsigned long valuemask;
		valuemask  = GCFunction;
//		valuemask |= GCPlaneMask;
		valuemask |= GCForeground;
		valuemask |= GCBackground;
		valuemask |= GCLineWidth;
		valuemask |= GCLineStyle;
//		valuemask |= GCCapStyle;
//		valuemask |= GCJoinStyle;
//		valuemask |= GCFillStyle;
//		valuemask |= GCFillRule;
//		valuemask |= GCTile;
//		valuemask |= GCStipple;
//		valuemask |= GCTileStipXOrigin;
//		valuemask |= GCTileStipYOrigin;
//		valuemask |= GCFont;
//		valuemask |= GCSubwindowMode;
//		valuemask |= GCGraphicsExposures;
//		valuemask |= GCClipXOrigin;
//		valuemask |= GCClipYOrigin;
//		valuemask |= GCClipMask;
//		valuemask |= GCDashOffset;
//		valuemask |= GCDashList;
//		valuemask |= GCArcMode;
		
		XGCValues values = {0};		
		Status status = ::XGetGCValues(drawable.GetDisplay(), gc, valuemask, &values);
		assert(status != 0);
		printf("GraphicContext(%x): function=%x, plane_mask=%x, foreground=%x, background=%x,\n"
			"    line_width=%d, line_style=%x, cap_style=%x, join_style=%x, fill_style=%x,\n"
			"    fill_rule=%x, arc_mode=%x, tile=%x, stipple=%x, ts_x_origin=%d, ts_y_origin=%d,\n"
			"    font=%x, subwindow_mode=%x, graphics_exposure=%d, clip_x_origin=%d, clip_y_origin=%d,\n"
			"    clip_mask=%x, dash_offset=%d, dashed=%x\n",
			gc, values.function, values.plane_mask, values.foreground, values.background,
			values.line_width, values.line_style, values.cap_style, values.join_style, values.fill_style,
			values.fill_rule, values.arc_mode, values.tile, values.stipple, values.ts_x_origin, values.ts_y_origin,
			values.font, values.subwindow_mode, values.graphics_exposures, values.clip_x_origin, values.clip_y_origin,
			values.clip_mask, values.dash_offset, values.dashes
			);
	}
#endif
	
	//[NSV3 Porting]: Flicker  [library call replaced for drw_set_context_mix()]
	void GraphicContext::Impl::SetFunction(short sMode)
	{
		switch(sMode)
		{
		case agsREP:
			XSetFunction(drawable.GetDisplay(), gc, GXcopy);
			break;
		case agsAND:
			XSetFunction(drawable.GetDisplay(), gc, GXand);
			break;
		case agsOR:
			XSetFunction(drawable.GetDisplay(), gc, GXor);
			break;
		case agsXOR:
			XSetFunction(drawable.GetDisplay(), gc, GXxor);
			break;
		default:
			return;
		}
	}

	//[NSV3 Porting]: to draw point on screen
	void GraphicContext::Impl::DrawPoint(void* XPoints_dmy, int npoint)
	{
		XPoint *xpoints = (XPoint*)XPoints_dmy;
		XDrawPoints(drawable.GetDisplay(), drawable.get(), gc, xpoints, npoint, CoordModeOrigin);
		/*if(xpoints != NULL)
			free(xpoints);*/
	}

	void GraphicContext::Impl::DrawPointWithColor(int x, int y, unsigned long color){
		XColor c;
		c.pixel = color;
		XSetForeground(drawable.GetDisplay(), gc, color);
		XDrawPoint(drawable.GetDisplay(), drawable.get(), gc, x, y);
	}

	//[NSV3 Porting]: get foregroung and background from GC
	void GraphicContext::Impl::GetForeground(unsigned long *foreground)
	{
		//XSync(drawable.GetDisplay(), false);
		unsigned long valuemask;
		valuemask  = GCFunction;
		valuemask |= GCPlaneMask;
		valuemask |= GCForeground;
		valuemask |= GCBackground;
		valuemask |= GCLineWidth;
		valuemask |= GCLineStyle;
		valuemask |= GCCapStyle;
		valuemask |= GCJoinStyle;
		valuemask |= GCFillStyle;
		valuemask |= GCFillRule;
		valuemask |= GCTile;
		valuemask |= GCStipple;
		valuemask |= GCTileStipXOrigin;
		valuemask |= GCTileStipYOrigin;
		valuemask |= GCFont;
		valuemask |= GCSubwindowMode;
		valuemask |= GCGraphicsExposures;
		valuemask |= GCClipXOrigin;
		valuemask |= GCClipYOrigin;
		//		valuemask |= GCClipMask;
		valuemask |= GCDashOffset;
		//		valuemask |= GCDashList;
		valuemask |= GCArcMode;
		XGCValues values = {0};
		Status status = ::XGetGCValues(drawable.GetDisplay(), gc, valuemask, &values);
		*foreground = values.foreground;
	}

	void GraphicContext::Impl::GetBackground(unsigned long *background)
	{
		//XSync(drawable.GetDisplay(), false);
		unsigned long valuemask;
		valuemask  = GCFunction;
		valuemask |= GCPlaneMask;
		valuemask |= GCForeground;
		valuemask |= GCBackground;
		valuemask |= GCLineWidth;
		valuemask |= GCLineStyle;
		valuemask |= GCCapStyle;
		valuemask |= GCJoinStyle;
		valuemask |= GCFillStyle;
		valuemask |= GCFillRule;
		valuemask |= GCTile;
		valuemask |= GCStipple;
		valuemask |= GCTileStipXOrigin;
		valuemask |= GCTileStipYOrigin;
		valuemask |= GCFont;
		valuemask |= GCSubwindowMode;
		valuemask |= GCGraphicsExposures;
		valuemask |= GCClipXOrigin;
		valuemask |= GCClipYOrigin;
		//		valuemask |= GCClipMask;
		valuemask |= GCDashOffset;
		//		valuemask |= GCDashList;
		valuemask |= GCArcMode;
		XGCValues values = {0};
		Status status = ::XGetGCValues(drawable.GetDisplay(), gc, valuemask, &values);
		*background = values.background;
	}
//===================================
// [NSV3 Porting] added for freeing the gc
//===================================
#ifdef _LINUX
	void GraphicContext::Impl::FreeGC(::Display* dpy)
	{
		XFreeGC(dpy,gc);
	}
#endif /*_LINUX*/	

	/*=================================================================================
	 * 								xw::GraphicContext
	=================================================================================*/
	
	GraphicContext::GraphicContext()
	{
	}
	
	GraphicContext::GraphicContext( Drawable& drawable, unsigned long valuemask, ::XGCValues* values )
	: pImpl( new Impl(drawable, valuemask, values) )
	{
	}
	//====================================================
	// [NSV3 Porting]: Added for creating graphics context
	//====================================================
	GraphicContext::GraphicContext( Drawable& drawable, Drawable& drawable_win, unsigned long valuemask, ::XGCValues* values )
	: pImpl( new Impl(drawable, drawable_win, valuemask, values) )
	{
	}

	/*void GraphicContext::DrawText( int x, int y, Font& font, const char* chars, int nchars )
	{
		assert(pImpl);
		XTextItem item;
		item.chars = const_cast<char*>(chars);
		item.nchars = nchars ? nchars : strlen( chars );
		item.delta = 0;
		item.font = font.get();
		pImpl->DrawText( x, y, &item, 1 );
	}
	*/
	void GraphicContext::DrawText16( int x, int y, Font& font, WCHAR* chars, int nchars )
		{
		int i;
			assert(pImpl);
			XTextItem16 item;
			for(i=0;i<nchars;i++)
			{
				*(chars+i) = SWAPWORD( *(chars+i) );
			}
			item.chars = (const XChar2b*)chars;
			item.nchars = nchars ? nchars : gcslen( chars );
			item.delta = 0;
			if (item.chars[0].byte1 == 0x00){
				item.font = font.get();
			}
			else{
				item.font = font.get();
			}

			pImpl->DrawText( x, y, &item, 1 );
		}

	void GraphicContext::Dump()
	{
		if(pImpl)
		{
			pImpl->Dump();
		}
		else
		{
			puts("GraphicContext: null");
		}
	}
	
	Drawable& GraphicContext::getDrawable()
	{
		return pImpl->drawable;
	}
	//=================================
	// [NSV3 Porting]: setting drawable
	//=================================
	void GraphicContext::setDrawable(Drawable& d)
		{
			pImpl->drawable = d;
		}

	::GC GraphicContext::get()
	{
		return pImpl->gc;
	}
	
	
	/*=================================================================================
	 * 								xw::Font::Impl
	=================================================================================*/
	
	Font::Impl::Impl(::Display* _pDisplay, ::XFontStruct* _pFontStruct)
	: pDisplay(_pDisplay), pFontStruct(_pFontStruct)
	{
	}
	
	Font::Impl::~Impl()
	{
		::XFreeFont( pDisplay, pFontStruct );
	}

	void Font::Impl::TextExtents( const char* string, int nchars, int* string_width, int* string_height )
	{
		int direction_return, font_ascent_return, font_descent_return;
		XCharStruct overall_return; 
		::XTextExtents( pFontStruct, string, nchars,
			&direction_return, &font_ascent_return, &font_descent_return, &overall_return );
		*string_width = overall_return.width;
		*string_height = overall_return.ascent + overall_return.descent;
	}
	
	
	/*=================================================================================
	 * 								xw::Font
	=================================================================================*/
	
	Font::Font(::Display* pDisplay, const char* name)
	{
		::XFontStruct* pFontStruct = ::XLoadQueryFont( pDisplay, name );
		if(pFontStruct)
		{
			pImpl = ImplPtr( new Impl(pDisplay, pFontStruct) );
		}
	}

	Font::Font(const int rhs)	//NULLを代入したときの挙動を定義
	{
		assert(rhs == 0);
	}
	
	Font::Font()	//NULL���������Ƃ��̋������`
	{
//		assert(rhs == 0);
	}

	Font& Font::operator=(const int rhs)	//NULLを代入したときの挙動を定義
	{
		assert(rhs == 0);
		pImpl.reset();
		return *this;
	}
	
	bool Font::operator==(const int rhs)	//NULLと比較したときの挙動を定義
	{
		assert(rhs == 0);
		return pImpl.IsNull();
	}
	
	::Font Font::get()
	{
		return pImpl->pFontStruct->fid;
	}
}

