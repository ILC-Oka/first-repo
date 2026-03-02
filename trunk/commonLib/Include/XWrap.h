#ifndef XWRAP_H_
#define XWRAP_H_

#include <X11/Xlib.h>
#include <vector>
#include "shared_ptr.h"
#include <map>
#include "utl_win.h"

#ifndef MAIN_NUM_COLORS
#define MAIN_NUM_COLORS	256
#endif

union _WIN_MSG;
struct tagHWND;
struct tagRECT;
struct _GFX_POINT;
typedef _WIN_MSG WIN_MSG;
typedef tagHWND HWND_HANDLE;
typedef HWND_HANDLE* HWND;
typedef tagRECT RECT;
typedef _GFX_POINT GFX_POINT;


/** Xlibの単純なラッパー
 * 2008/09/04 H.Uchiyama (AIMNEXT Inc.)
 */
 
/**	Date 2018.08.02
 *	ver 2.1
 *	[NSV3 Porting]: Agiliad
 */
namespace xw
{
//====================================================================
//[NSV3 Porting]: for width, height and char address of Screen Capture
//====================================================================
	typedef struct _screenshot {
		int width;
		int height;
		char *data;
	} xscreenshot;
	
	class Display;
	struct Rect;
	
	void init(int *argc, char ***argv);
	
	// ウィンドウプロシージャ
	typedef void (*Pfn_CallBack)(const ::WIN_MSG *message, void *user_data);
	
	struct Rect  :  public ::XRectangle //x,y,width,height
	{
	public:
		Rect();
		void SetLeft(short left) {x = left;}
		void SetRight(short right) {width = right - x + 1;}
		void SetTop(short top) {y = top;}
		void SetBottom(short bottom) {height = bottom - y + 1;}

		short Left()   const {return x;}
		short Right()  const {return x + width  - 1;}
		short Top()    const {return y;}
		short Bottom() const {return y + height - 1;}

		Rect Intersect(const Rect& rhs) const;
		
		void CopyTo( ::RECT& dst ) const;

	public:
		//以下、基底クラスより継承
//		short x;
//		short y;
//		unsigned short width;
//		unsigned short height;
	};


	class Font;
	class Drawable;
	class GraphicContext
	{
	private:
		struct Impl  :  public RefCounter
		{
			Impl( Drawable& drawable, unsigned long valuemask, ::XGCValues* values );
			// [NSV3 Porting]: create graphics context
			Impl( Drawable& _drawable, Drawable& drawable_win, unsigned long valuemask, XGCValues* values );
			~Impl();
			void SetForeground( unsigned long pixel );
			void SetBackground( unsigned long pixel );
			void SetLineWidth( unsigned width );
			void SetLineStyle( int style );//[NSV3 Porting] To Set the line Style
			void SetDashes(int dash_offset, char const* const  dashes, int n);//[NSV3 Porting] Dash patterns
			void DrawLine( int x1, int y1, int x2, int y2 );
			void DrawRect( int x, int y, unsigned int width, unsigned int height );
			void FillRect(  int x, int y, unsigned int width, unsigned int height );
			void DrawArc( int x, int y, unsigned int width, unsigned int height, int start_angle, int end_angle );
			void DrawOval( int x, int y, unsigned int width, unsigned int height );
			void FillArc( int x, int y, unsigned int width, unsigned int height, int start_angle, int end_angle );
			void DrawLines( GFX_POINT *points, int npoints, int mode );
			void FillPolygon( GFX_POINT *points, int npoints, int shape, int mode );
			void SetLineAttributes( unsigned line_width, int line_style, int cap_style, int join_style);
			void SetFillStyle( int fill_style );
			void SetClipRectangle( const Rect& rect );
			void DrawText( int x, int y, ::XTextItem16* items, int nitems );
			void Dump(char *);
			//[NSV3 Porting]: Flicker	[library call replaced for drw_set_context_mix()]
			void SetFunction(short sMode);
			
			//[NSV3 Porting]: to draw point on screen
			void DrawPoint(void* XPoints_dmy, int npoint);
			void DrawPointWithColor(int x, int y, unsigned long color);

			//[NSV3 Porting]: get foregroung and background from GC
			void GetForeground(unsigned long* foreground);
			void GetBackground(unsigned long* background);
			void SetClipRect(xw::Rect r);
			xw::Rect GetClipRect();
//====================================================
// [NSV3 Porting] Added for freeing the GC
//====================================================			
#ifdef _LINUX
			void FreeGC(::Display* dpy);
#endif/*_LINUX*/
//====================================================
// [NSV3 Porting] To get line width set to GC
//====================================================
#ifdef _LINUX
			void GetLineWidth(int *LineWidth);
#endif/*_LINUX*/

			Drawable& drawable;
			GC gc;
			xw::Rect r_clip;
		};
		typedef RefPtr<Impl,IntrusiveCount> ImplPtr;
		
	public:
		GraphicContext();
		GraphicContext( Drawable& drawable, unsigned long valuemask  = 0, ::XGCValues* values = NULL );
		// [NSV3 Porting]: create graphics context
		GraphicContext( Drawable& drawable, Drawable& drawable_win, unsigned long valuemask  = 0, ::XGCValues* values = NULL );
		//デフォルトコピーコンストラクタ・デフォルト代入演算子を使用

		void SetForeground( unsigned long pixel ) {
			if(pImpl) pImpl->SetForeground(pixel);}
		void SetBackground( unsigned long pixel ) {
			if(pImpl) pImpl->SetBackground(pixel);}
		void SetLineWidth( unsigned width ) {
			if(pImpl) pImpl->SetLineWidth(width);}
		void SetLineStyle( int style ){	//[NSV3 Porting]
			if(pImpl) pImpl->SetLineStyle(style);}
		void SetDashes( int dash_offset,  char const* const dashes, int n) {//[NSV3 Porting]
			if(pImpl) pImpl->SetDashes(dash_offset, dashes, n);}
		void DrawLine( int x1, int y1, int x2, int y2 ) {
			if(pImpl) pImpl->DrawLine(x1, y1, x2, y2);}
		void DrawRect( int x, int y, unsigned int width, unsigned int height ) {
			if(pImpl) pImpl->DrawRect(x, y, width, height);}
		void FillRect( int x, int y, unsigned int width, unsigned int height ) {
			if(pImpl) pImpl->FillRect(x, y, width, height);}
		void DrawArc( int x, int y, unsigned int width, unsigned int height, int start_angle, int end_angle ) {
			if(pImpl) pImpl->DrawArc(x, y, width, height, start_angle, end_angle);}
		void DrawOval( int x, int y, unsigned int width, unsigned int height )  {
			if(pImpl) pImpl->DrawOval(x, y, width, height);}
		void FillArc(int x, int y, unsigned int width, unsigned int height, int start_angle, int end_angle ) {
			if(pImpl) pImpl->FillArc(x, y, width, height, start_angle, end_angle);}			
		void DrawLines( GFX_POINT *points, int npoints, int mode ) {
			if(pImpl) pImpl->DrawLines( points, npoints, mode );}
		void FillPolygon( GFX_POINT *points, int npoints, int shape, int mode ){
			if(pImpl) pImpl->FillPolygon( points, npoints, shape, mode );}
		void SetLineAttributes( unsigned line_width, int line_style /*= LineSolid*/, int cap_style = CapNotLast, int join_style = JoinMiter) {
			if(pImpl) pImpl->SetLineAttributes(line_width, line_style, cap_style, join_style);}
		void SetFillStyle( int fill_style /*= FillSolid*/ ) {
			if(pImpl) pImpl->SetFillStyle(fill_style);}
		void SetClipRectangle( const Rect& rect ) {
			if(pImpl) pImpl->SetClipRectangle(rect);}
		void DrawText( int x, int y, ::XTextItem16* items, int nitems ) {
			/*if(pImpl)*/ pImpl->DrawText( x, y, items, nitems );}
		void DrawText( int x, int y, Font& font, const char* chars, int nchars = 0 );
		void DrawText16( int x, int y, Font& font, WCHAR* chars, int nchars = 0 );
		void Dump();
		//[NSV3 Porting]: Flicker	[library call replaced for drw_set_context_mix()]
		void SetFunction(short sMode){
			if(pImpl) pImpl->SetFunction(sMode); }
		
		//[NSV3 Porting]: to draw point on screen
		void DrawPoint(void* XPoints_dmy, int npoint){
			if(pImpl) pImpl->DrawPoint(XPoints_dmy, npoint);
		}
		void DrawPointWithColor(int x, int y, unsigned long color){
			if(pImpl) pImpl->DrawPointWithColor(x, y, color);
		}
//====================================================
// [NSV3 Porting] To get line width set to GC
//====================================================
#ifdef _LINUX
		void GetLineWidth(int *LineWidth){
			if(pImpl) pImpl->GetLineWidth(LineWidth);
		}
#endif/*_LINUX*/
		Drawable& getDrawable();
		// Linux Portng: set drawable
		void setDrawable(Drawable& d);
		::GC get();
		
		//[NSV3 Porting]: get foregroung and background from GC
		void GetForeground( unsigned long *foreground ) {
			if(pImpl) pImpl->GetForeground(foreground);}
		void GetBackground( unsigned long *background ) {
			if(pImpl) pImpl->GetBackground(background);}
//====================================================
// [NSV3 Porting] Added for freeing the GC
//====================================================			
#ifdef _LINUX	
		void FreeGC(::Display* dpy){
			if(pImpl) pImpl->FreeGC(dpy);
		}
#endif/*_LINUX*/		
		void SetClipRect(xw::Rect r){
			pImpl->SetClipRect(r);
		}
		xw::Rect GetClipRect(){
			return pImpl->r_clip;
		}

	private:
		ImplPtr pImpl;
	};
	typedef GraphicContext GC;
	
	
	class Drawable
	{
	public:
		virtual ~Drawable() {}
		virtual ::Display* GetDisplay() const = 0;
		virtual ::Drawable get() const = 0;
		bool operator==(const Drawable& rhs) const
		{return (GetDisplay() == rhs.GetDisplay()) && (get() == rhs.get());}
		bool operator!=(const Drawable& rhs) const
		{return !operator==(rhs);}
		
		GraphicContext CreateGC();
		// [NSV3 Porting]: Create graphics context
		GraphicContext CreateGC_pixmap(Drawable& d);
		virtual void Dump() const = 0;
	};
	
	class Pixmap  :  public Drawable
	{
	private:
		// 内部データ型（このクラスの実体）
		struct Impl;
		typedef RefPtr<Impl,IntrusiveCount> ImplPtr;
		struct Impl  :  public RefCounter
		{
			Impl( ::Display* pDisplay, Drawable& d, unsigned width, unsigned height );
			~Impl();
			
		public:
			::Display*	pDisplay;
			::Pixmap  	pixmap;
		};
		
	public:
		Pixmap();
		Pixmap( ::Display* pDisplay, Drawable& d, unsigned width, unsigned height );
		virtual ~Pixmap() {}
		
		virtual ::Display* GetDisplay() const {return pImpl->pDisplay;}
		virtual ::Drawable get() const {return pImpl->pixmap;}
		virtual void Dump() const {}

	private:
		ImplPtr pImpl;
	};
	
	class Window  :  public Drawable
	{
	private:
		// 内部データ型（このクラスの実体）
		struct Impl;
		typedef RefPtr<Impl,IntrusiveCount> ImplPtr;
		struct Impl  :  public RefCounter
		{
		private:
			typedef std::map< ::Window,Impl* > ID2Impl;
		public:
			Impl( ::Display* pDisplay, ::Window window, bool destroy );
			Impl( ::Display* pDisplay, ::Window window, ::Window Parent, bool destroy );
			virtual ~Impl();
			static Impl* Find( ::Window window );
			// [NSV3 Porting]: Checking impl object
			bool Find();
			void MapWindow();
			void XFlushDisp();
			void RegistWndProc( Pfn_CallBack _pWndProc );
			bool GetWindowAttributes( ::XWindowAttributes* attr ) const;
			int ChangeWindowAttributes( unsigned long attrmask, ::XSetWindowAttributes* attr );
			bool RaiseWindow();
			bool DestroyWindow();//a__
			bool LowerWindow();
			bool MoveWindow(int x, int y);
			void GetFocus(::Window * currWindow, int * currStat);//[NSV3 Porting]
			void SetFocus();
			void SelectInput(long event_mask);
			void GetRect( Rect& rect ) const;
			ImplPtr GetBackSibling() const;
			bool QueryTree( Window* parent, std::vector<Window>* child );
			virtual void Dump(char *) const;
//====================================================
// [NSV3 Porting] Used to Select XI event to be used
//====================================================
#ifdef _LINUX
			void XISelectInput();
#endif /*_LINUX*/
		
		public:	
			::Display*	pDisplay;
			::Window	window;		//ウィンドウID (32bit整数)
//====================================================
// [NSV3 Porting] 
// added for keeping copy of Parent Window ID
// and for Pixmap ID
//====================================================			
#ifdef _LINUX			
			::Window 	ParentWin;			
			::Pixmap 	pxmp;		// [NSV3 Porting]: Pixmap
#endif/*_LINUX*/			
			bool destroy;
			Pfn_CallBack pfnWndProc;	//ウィンドウプロシージャ
			mutable Rect rect;			//ウィンドウの位置とサイズのキャッシュ
			mutable bool bDirty;		//キャッシュが無効ならtrue
			static ID2Impl id2Impl;
		};
		
	public:

	public:
		Window();
		Window( ImplPtr pImpl );
		Window( ::Display* pDisplay, ::Window window, bool destroy );
		Window( ::Display* pDisplay, ::Window window, ::Window Parent, bool destroy );
		Window( const XEvent& evt );
		//デフォルトコピーコンストラクタ・デフォルト代入演算子を使用
		virtual ~Window() {}

		void* Detach();
		void  Attach( void* pDetached );
		
		virtual ::Display* GetDisplay() const;
		virtual ::Drawable get() const;
		void MapWindow() {return pImpl->MapWindow();}
		void XFlushDisp() {return pImpl->XFlushDisp();}
		void OnEvent( ::XEvent& evt );
		void OnEvent( unsigned int msg, unsigned int wParam, long lParam );
		void RegistWndProc( Pfn_CallBack _pWndProc ){ return pImpl->RegistWndProc( _pWndProc ); }
		bool GetWindowAttributes( ::XWindowAttributes* attr )
		{return pImpl->GetWindowAttributes(attr);}
		int ChangeWindowAttributes( unsigned long attrmask, ::XSetWindowAttributes* attr )
		{return pImpl->ChangeWindowAttributes(attrmask, attr);}
		bool RaiseWindow(){return pImpl->RaiseWindow();};
		bool DestroyWindow(){return pImpl->DestroyWindow();};//a__

		bool LowerWindow(){return pImpl->LowerWindow();};
		bool MoveWindow(int x, int y){return pImpl->MoveWindow(x,y);};
		void SetFocus() {pImpl->SetFocus();}
		void GetFocus(::Window * currWindow, int * currStat) {pImpl->GetFocus(currWindow, currStat);}//a_
		void SelectInput(){ pImpl->SelectInput(ButtonPressMask| ButtonReleaseMask | ExposureMask | KeyPressMask | KeyReleaseMask| ButtonMotionMask|Button1MotionMask|PointerMotionMask);}
		void SelectInput(long event_mask){ pImpl->SelectInput(event_mask);}
		bool QueryTree( Window* parent, std::vector<Window>* child ){return pImpl->QueryTree(parent,child);}
		
		//ウィンドウの位置と大きさ(x,y,width,height)を取る
		void GetRect( Rect& rect ) const {pImpl->GetRect( rect );}
		
		//自分の直前(back)の兄弟ウィンドウを取る
		Window GetBackSibling() const {return Window( pImpl->GetBackSibling() );}
		
		//比較演算
		bool IsNull() const {return pImpl.get() == NULL;}
		bool IspImplNull()const {return pImpl.IsNull();}
		
		//デバッグ
		void Dump() const {return pImpl->Dump("");}
//====================================================
// [NSV3 Porting] Function to get parent window ID
//====================================================
#ifdef _LINUX		
		::Window GetParentWin() const { return pImpl->ParentWin;}
		void RestackWindows(std::vector<Window> child, int nWins);
#endif/*_LINUX*/		
//====================================================
// [NSV3 Porting] Used to Select XI event to be used
//====================================================
#ifdef _LINUX
		void XISelectInput(){ pImpl->XISelectInput();}
#endif/*_LINUX*/
//====================================================
// [NSV3 Porting] Function returns the TouchID
//====================================================
#ifdef _LINUX
		int GetTouchID();
#endif/*_LINUX*/
	private:
		ImplPtr pImpl;
	public:
//==============================================
// [NSV3 Porting] holds the touch number
//==============================================
#ifdef _LINUX
		static int iTouchID;
#endif/*_LINUX*/
	};
	
	
	class Colormap
	{
	public:
		Colormap(::Display* pDisplay, ::Colormap& cmap);
		~Colormap();
		
		long AllocPixelByNamedColor( const char* color_name );
		
	private:
		::Display*	pDisplay;
		::Colormap	colormap;		//カラーマップID (32bit整数)
		bool destroy;
	};
	
	
	class Pixels
	{
	public:
		Pixels();
		Pixels(const Pixels& rhs);	//コピーコンストラクタ
		~Pixels();
		
		void AllocColor(Colormap& colormap, int idx,
			unsigned char red, unsigned char green, unsigned char blue);
		
		unsigned long operator[](int idx) {return pixels[idx];}
	private:
		unsigned long pixels[MAIN_NUM_COLORS+1];
	};
	
	
	class Font
	{
	private:
		struct Impl  :  public RefCounter
		{
			Impl( ::Display* pDisplay, ::XFontStruct* pFontStruct );
			~Impl();
			void TextExtents( const char* string, int nchars, int* string_width, int* string_height );

		public:
			::Display* pDisplay;
			::XFontStruct* pFontStruct;
		};
		typedef RefPtr<Impl,IntrusiveCount> ImplPtr;
		
	public:
		Font( ::Display* pDisplay, const char* name );
		//デフォルトのコピーコンストラクタ・代入演算子・デストラクタを使用
	
		Font(const int rhs);
		Font();
		Font& operator=(const int rhs);	//NULLを代入したときの挙動を定義
		bool operator==(const int rhs);	//NULLと比較したときの挙動を定義
		
		::Font get();
		
		void TextExtents( const char* string, int nchars, int* string_width, int* string_height )
		{pImpl->TextExtents( string, nchars, string_width, string_height );}
			
	private:
		ImplPtr pImpl;
	};
	
	
	class Display
	{
	private:
		//オブジェクトの構築はファクトリーメソッドからのみ可能
		Display(::Display* pDisplay);
		//オブジェクトのコピーは禁止
 		Display(const Display&);
		Display& operator=(const Display&);
	public:
		~Display();
		
	public:
		/** デフォルトのディスプレイを得る */
		static Display& GetDefault();
//====================================================
// [NSV3 Porting] Added checks for XI xtension availability and gets Opcode
//====================================================
#ifdef _LINUX
		void QueryExtension();
		bool IsExtensionAvail();
#endif /*_LINUX*/
//====================================================
// [NSV3 Porting] added for mouse pointer defining
//====================================================	
#ifdef _LINUX	
		void CreatePixmapCursor();
		void CreateFontCursor();
		void FreeCursorPixmap();
		void DefineCursor();
		void DestroyFontCursor();
#endif /*_LINUX*/		
		
//====================================================
// [NSV3 Porting] added for freeing the gc at X server side
// while ending the paint
//====================================================
#ifdef _LINUX
		void FreeDrawGC(::Display* dpy, ::GC gc);
#endif /*_LINUX*/


		/** ルートウィンドウを得る */
		Window DefRootWindow();
		// [NSV3 Porting]: Create Default root pixmap
		Pixmap DefRootPixmap();
		/** スクリーン番号を得る */
		int DefScreen();
		/** カラーマップを得る */
		Colormap DefColorMap();
		
		/** チャイルドウィンドウを得る */
		// parent:親ウィンドウ、x:表示時の左上隅の座標、y:表示時の左上隅の座標、width:ウィンドウの幅、height:ウィンドウの高さ
		// border_width:ボーダーの幅、border_color:ボーダーの色、back_color:ウィンドウ背景色
		Window CreateSimpleWindow(Window parent, int x, int y, unsigned int width, unsigned int height, 
													unsigned int border_width, unsigned long border_color, unsigned long back_color ); 
#if 1
		/** 白のピクセル値を得る */
		unsigned long WhitePix( int screen );
		
		/** 黒のピクセル値を得る */
		unsigned long BlackPix( int screen );
#endif		
		
		/** XのDisplayポインタに変換する */
		::Display* get();
		
		/** 指定された属性のイベントが届いているかどうか調べる */
		// [NSV3 Porting]: Implementation for peek message
		bool HasEvent( const Window& window, int type, unsigned int Remove) const;
		
		/** Xサーバから届いたメッセージをウィンドウにディスパッチする */	
		void Dispatch();
		// [NSV3 Porting]: Event handling for expose
		bool Dispatch_expose();
		/** メッセージキューから届いたメッセージをウィンドウにディスパッチする */
		void Dispatch( ::Window window, int type );

#if 0
		void Dispatch( HWND hWnd, unsigned int msg );
#endif
		void Dispatch( HWND hWnd, unsigned int msg, unsigned int wParam, long lParam );

		/** Xサーバとの通信に使われているソケットのディスクリプタを取得する */
		int GetConnectionDescriptor();
		
		/** ウィンドウのプロパティ名をAtomに変換する */
		Atom InternAtom(const char* name);

		/** 指定されたフォントのオブジェクトを返す */
		void Display::initFonts();
		Font LoadFont(const char* name);	// name:フォント名
		Font LoadFont(int mode);			// mode:フォントID（NS_FONT_で始まる定数。）
		void ActivateScreenSaver();			// [NSV3 Porting]: ScreenSaver
		void ResetScreenSaver();   // [NSV3 Porting]: Flash (reset screensaver)
		xscreenshot* GetScreenCapture(void);		//[NSV3 Porting]: Screen Capture
	private:
		::Display*	pDisplay;
//====================================================
// [NSV3 Porting] added for mouse pointer display handling
//====================================================	
#ifdef _LINUX	
		::Pixmap	pCursorMask;
		::Cursor 	pCursor;
#endif /*_LINUX*/		
	};
	
}


typedef struct tagHWND
{
public:
	xw::Window	now_win()
	{
		return (root == win) ? root : win;
	}
	
public:
	xw::Window 	root;		// ルートウィンドウ
	xw::Window 	win;		// 自ウィンドウ
	unsigned int nAct;		// 
	xw::Pixels	pix;		// カラーパレット
	
	xw::GC		drwctxoff;	// OFFｽｸﾘｰﾝ用ﾄﾞﾛｰｺﾝﾃｷｽﾄ
	xw::Pixmap	dmapoff;	// OFFｽｸﾘｰﾝ用ﾄﾞﾛｰﾏｯﾌﾟ
} HWND_HANDLE;

//typedef xw::Font UNIFONT;		//[NSV3 Porting]: temp change for FONT
typedef const void* UNIFONT;


#endif /*XWRAP_H_*/
