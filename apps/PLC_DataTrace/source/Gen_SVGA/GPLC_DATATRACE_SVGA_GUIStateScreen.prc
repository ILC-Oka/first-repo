#include "GPanel00000.h"
#include "GPanel00001.h"
#include "GWindow00002.h"
#include "GWindow00003.h"
#include "GWindow00004.h"
#include "GPanel00005.h"
#include "GPanel00001Frame00001.h"
#include "GPanel00001Frame00001Panel000.h"
#include "GPanel00001Frame00001Panel001.h"
#include "GPanel00001Frame00001Panel002.h"
#include "GPanel00001Frame00001Panel003.h"

GPLC_DATATRACE_SVGA_GUIStateScreen theScreen;
GScreen *GWGetScreen( void ){ return (GScreen*)&theScreen; }

static const GPanelProperty gppPage0={{GPANEL00000,1,0,0,800,600,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage1={{GPANEL00001,2,0,0,800,600,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage2={{GWINDOW00002,3,0,0,215,325,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage3={{GWINDOW00003,4,0,0,430,120,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage4={{GWINDOW00004,5,0,0,430,120,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage5={{GPANEL00005,6,0,0,800,600,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};

static const GWindowProperty gppWindow2={{GWINDOW,3,0,0,215,325,GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow3={{GWINDOW,4,0,0,430,120,GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow4={{GWINDOW,5,0,0,430,120,GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};

GClassCreateInstance( GPLC_DATATRACE_SVGA_GUIStateScreen )
	GDefCreateInstanceClass( GBASICCONTROL, GBasicControl, GWNewGBasicControl )
	GDefCreateInstanceClass( GBUTTON, GButton, GWNewGButton )
	GDefCreateInstanceClass( GLABEL, GLabel, GWNewGLabel )
	GDefCreateInstanceClass( GLIST, GList, GWNewGList )
	GDefCreateInstanceClass( GPICTURE, GPicture, GWNewGPicture )
	GDefCreateInstanceClass( GTEXTBOX, GTextBox, GWNewGTextBox )
/*	GDefCreateInstanceClass( GTEXTBOXEX, GTextBoxEx, GWNewGTextBoxEx )*/
/*	GDefCreateInstanceClass( GCHECKBOX, GCheckBox, GWNewGCheckBox )*/
/*	GDefCreateInstanceClass( GRADIOBUTTON, GRadioButton, GWNewGRadioButton )*/
/*	GDefCreateInstanceClass( GPROGRESSBAR, GProgressBar, GWNewGProgressBar )*/
/*	GDefCreateInstanceClass( GSCROLLBAREX, GScrollBarEx, GWNewGScrollBarEx )*/
	GDefCreateInstanceClass( GSTATICTEXT, GStaticText, GWNewGStaticText )
/*	GDefCreateInstanceClass( GCACHETEXT, GCacheText, GWNewGCacheText )*/
/*	GDefCreateInstanceClass( GNUMBMP, GNumbmp, GWNewGNumbmp )*/
/*	GDefCreateInstanceClass( GGRID, GGrid, GWNewGGrid )*/
	GDefCreateInstanceClass( GSLINE, GSLine, GWNewGSLine )
	GDefCreateInstanceClass( GSLINES, GSLines, GWNewGSLines )
	GDefCreateInstanceClass( GSRECT, GSRect, GWNewGSRect )
	GDefCreateInstanceClass( GSOVAL, GSOval, GWNewGSOval )
	GDefCreateInstanceClass( GSPOLY, GSPoly, GWNewGSPoly )
	GDefCreateInstanceClass( GSPIE, GSPie, GWNewGSPie )
	GDefCreateInstanceClass( GSARC, GSArc, GWNewGSArc )
	GDefCreateInstanceClass( GSRRECT, GSRRect, GWNewGSRRect )
	GDefCreateInstanceClass( GPANEL00000, GPanel00000, GWNewGPanel00000 )
	GDefCreateInstanceClass( GPANEL00001, GPanel00001, GWNewGPanel00001 )
	GDefCreateInstanceClass( GWINDOW00002, GWindow00002, GWNewGWindow00002 )
	GDefCreateInstanceClass( GWINDOW00003, GWindow00003, GWNewGWindow00003 )
	GDefCreateInstanceClass( GWINDOW00004, GWindow00004, GWNewGWindow00004 )
	GDefCreateInstanceClass( GPANEL00005, GPanel00005, GWNewGPanel00005 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001, GPanel00001Frame00001, GWNewGPanel00001Frame00001 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001PANEL000, GPanel00001Frame00001Panel000, GWNewGPanel00001Frame00001Panel000 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001PANEL001, GPanel00001Frame00001Panel001, GWNewGPanel00001Frame00001Panel001 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001PANEL002, GPanel00001Frame00001Panel002, GWNewGPanel00001Frame00001Panel002 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001PANEL003, GPanel00001Frame00001Panel003, GWNewGPanel00001Frame00001Panel003 )
	GDefCreateInstanceClass( GWINDOW, GWindow, GWNewGWindow )
GEndClassCreateInstance()

GClassShowPanel( GPLC_DATATRACE_SVGA_GUIStateScreen )
	GDefPagePanel( 0, GPANEL00000, gppPage0 )
	GDefPagePanel( 1, GPANEL00001, gppPage1 )
	GDefPagePanel( 2, GWINDOW00002, gppPage2 )
	GDefPagePanel( 3, GWINDOW00003, gppPage3 )
	GDefPagePanel( 4, GWINDOW00004, gppPage4 )
	GDefPagePanel( 5, GPANEL00005, gppPage5 )
GEndClassShowPanel()

GClassCreateGWindow( GPLC_DATATRACE_SVGA_GUIStateScreen )
	GDefPageWindow( 2, GWINDOW, gppWindow2, GWINDOW00002, gppPage2 )
	GDefPageWindow( 3, GWINDOW, gppWindow3, GWINDOW00003, gppPage3 )
	GDefPageWindow( 4, GWINDOW, gppWindow4, GWINDOW00004, gppPage4 )
GEndClassCreateGWindow()

GClassModalGWindow( GPLC_DATATRACE_SVGA_GUIStateScreen )
	GDefPageWindow( 2, GWINDOW, gppWindow2, GWINDOW00002, gppPage2 )
	GDefPageWindow( 3, GWINDOW, gppWindow3, GWINDOW00003, gppPage3 )
	GDefPageWindow( 4, GWINDOW, gppWindow4, GWINDOW00004, gppPage4 )
GEndClassModalGWindow()

GClassLoadGWindow( GPLC_DATATRACE_SVGA_GUIStateScreen )
	GDefPageWindow( 2, GWINDOW, gppWindow2, GWINDOW00002, gppPage2 )
	GDefPageWindow( 3, GWINDOW, gppWindow3, GWINDOW00003, gppPage3 )
	GDefPageWindow( 4, GWINDOW, gppWindow4, GWINDOW00004, gppPage4 )
GEndClassLoadGWindow()

