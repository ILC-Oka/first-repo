#include "GPanel00000.h"
#include "GPanel00001.h"
#include "GWindow00002.h"
#include "GWindow00003.h"
#include "GWindow00004.h"
#include "GPanel00005.h"
#include "GPanel00006.h"
#include "GPanel00007.h"
#include "GPanel00008.h"
#include "GPanel00009.h"
#include "GWindow00010.h"
#include "GWindow00011.h"
#include "GWindow00012.h"
#include "GWindow00013.h"
#include "GWindow00014.h"
#include "GWindow00015.h"
#include "GWindow00016.h"
#include "GWindow00017.h"
#include "GWindow00018.h"
#include "GPanel00001Frame00001.h"
#include "GPanel00001Frame00001Panel000.h"
#include "GPanel00001Frame00001Panel001.h"
#include "GPanel00001Frame00001Panel002.h"
#include "GPanel00001Frame00001Panel003.h"

GPLC_DATATRACE_XGA_GUIStateScreen theScreen;
GScreen *GWGetScreen( void ){ return (GScreen*)&theScreen; }

static const GPanelProperty gppPage0={{GPANEL00000,1,0,0,1024,768,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage1={{GPANEL00001,2,0,0,1024,768,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage2={{GWINDOW00002,3,0,0,215,325,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage3={{GWINDOW00003,4,0,0,430,120,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage4={{GWINDOW00004,5,0,0,430,120,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage5={{GPANEL00005,6,0,0,1024,768,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage6={{GPANEL00006,7,0,0,1024,768,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,206,206},0},100,100};
static const GPanelProperty gppPage7={{GPANEL00007,8,0,0,1024,768,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,206,206},0},100,100};
static const GPanelProperty gppPage8={{GPANEL00008,9,0,0,1024,768,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,206,206},0},100,100};
static const GPanelProperty gppPage9={{GPANEL00009,10,0,0,1024,768,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,206,206},0},100,100};
static const GPanelProperty gppPage10={{GWINDOW00010,11,0,0,788,470,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};
static const GPanelProperty gppPage11={{GWINDOW00011,12,0,0,452,394,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,15,15},0},100,100};
static const GPanelProperty gppPage12={{GWINDOW00012,13,0,0,336,202,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,15,15},0},100,100};
static const GPanelProperty gppPage13={{GWINDOW00013,14,0,0,228,260,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,15,15},0},100,100};
static const GPanelProperty gppPage14={{GWINDOW00014,15,0,0,228,218,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,15,15},0},100,100};
static const GPanelProperty gppPage15={{GWINDOW00015,16,0,0,260,336,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,206,206},0},100,100};
static const GPanelProperty gppPage16={{GWINDOW00016,17,0,0,400,336,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,206,206},0},100,100};
static const GPanelProperty gppPage17={{GWINDOW00017,18,0,0,392,386,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,206,206},0},100,100};
static const GPanelProperty gppPage18={{GWINDOW00018,19,0,0,255,340,7,NULL,ID_PLANE1},{{FILL_BACK_COLOR,7,7},0},100,100};

static const GWindowProperty gppWindow2={{GWINDOW,3,0,0,215,325,GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow3={{GWINDOW,4,0,0,430,120,GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow4={{GWINDOW,5,0,0,430,120,GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow10={{GWINDOW,11,0,0,788,470,GWINDOW_STYLE_CLOSEBUTTON | GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow11={{GWINDOW,12,0,0,452,394,GWINDOW_STYLE_CLOSEBUTTON | GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow12={{GWINDOW,13,0,0,336,202,GWINDOW_STYLE_CLOSEBUTTON | GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow13={{GWINDOW,14,0,0,228,260,GWINDOW_STYLE_CLOSEBUTTON | GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow14={{GWINDOW,15,0,0,228,218,GWINDOW_STYLE_CLOSEBUTTON | GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow15={{GWINDOW,16,0,0,260,336,GWINDOW_STYLE_CLOSEBUTTON | GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow16={{GWINDOW,17,0,0,400,336,GWINDOW_STYLE_CLOSEBUTTON | GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow17={{GWINDOW,18,0,0,392,386,GWINDOW_STYLE_CLOSEBUTTON | GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};
static const GWindowProperty gppWindow18={{GWINDOW,19,0,0,255,340,GWINDOW_STYLE_EDGE|7,NULL,ID_PLANE1},0};

GClassCreateInstance( GPLC_DATATRACE_XGA_GUIStateScreen )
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
	GDefCreateInstanceClass( GPANEL00006, GPanel00006, GWNewGPanel00006 )
	GDefCreateInstanceClass( GPANEL00007, GPanel00007, GWNewGPanel00007 )
	GDefCreateInstanceClass( GPANEL00008, GPanel00008, GWNewGPanel00008 )
	GDefCreateInstanceClass( GPANEL00009, GPanel00009, GWNewGPanel00009 )
	GDefCreateInstanceClass( GWINDOW00010, GWindow00010, GWNewGWindow00010 )
	GDefCreateInstanceClass( GWINDOW00011, GWindow00011, GWNewGWindow00011 )
	GDefCreateInstanceClass( GWINDOW00012, GWindow00012, GWNewGWindow00012 )
	GDefCreateInstanceClass( GWINDOW00013, GWindow00013, GWNewGWindow00013 )
	GDefCreateInstanceClass( GWINDOW00014, GWindow00014, GWNewGWindow00014 )
	GDefCreateInstanceClass( GWINDOW00015, GWindow00015, GWNewGWindow00015 )
	GDefCreateInstanceClass( GWINDOW00016, GWindow00016, GWNewGWindow00016 )
	GDefCreateInstanceClass( GWINDOW00017, GWindow00017, GWNewGWindow00017 )
	GDefCreateInstanceClass( GWINDOW00018, GWindow00018, GWNewGWindow00018 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001, GPanel00001Frame00001, GWNewGPanel00001Frame00001 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001PANEL000, GPanel00001Frame00001Panel000, GWNewGPanel00001Frame00001Panel000 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001PANEL001, GPanel00001Frame00001Panel001, GWNewGPanel00001Frame00001Panel001 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001PANEL002, GPanel00001Frame00001Panel002, GWNewGPanel00001Frame00001Panel002 )
	GDefCreateInstanceClass( GPANEL00001FRAME00001PANEL003, GPanel00001Frame00001Panel003, GWNewGPanel00001Frame00001Panel003 )
	GDefCreateInstanceClass( GWINDOW, GWindow, GWNewGWindow )
GEndClassCreateInstance()

GClassShowPanel( GPLC_DATATRACE_XGA_GUIStateScreen )
	GDefPagePanel( 0, GPANEL00000, gppPage0 )
	GDefPagePanel( 1, GPANEL00001, gppPage1 )
	GDefPagePanel( 2, GWINDOW00002, gppPage2 )
	GDefPagePanel( 3, GWINDOW00003, gppPage3 )
	GDefPagePanel( 4, GWINDOW00004, gppPage4 )
	GDefPagePanel( 5, GPANEL00005, gppPage5 )
	GDefPagePanel( 6, GPANEL00006, gppPage6 )
	GDefPagePanel( 7, GPANEL00007, gppPage7 )
	GDefPagePanel( 8, GPANEL00008, gppPage8 )
	GDefPagePanel( 9, GPANEL00009, gppPage9 )
	GDefPagePanel( 10, GWINDOW00010, gppPage10 )
	GDefPagePanel( 11, GWINDOW00011, gppPage11 )
	GDefPagePanel( 12, GWINDOW00012, gppPage12 )
	GDefPagePanel( 13, GWINDOW00013, gppPage13 )
	GDefPagePanel( 14, GWINDOW00014, gppPage14 )
	GDefPagePanel( 15, GWINDOW00015, gppPage15 )
	GDefPagePanel( 16, GWINDOW00016, gppPage16 )
	GDefPagePanel( 17, GWINDOW00017, gppPage17 )
	GDefPagePanel( 18, GWINDOW00018, gppPage18 )
GEndClassShowPanel()

GClassCreateGWindow( GPLC_DATATRACE_XGA_GUIStateScreen )
	GDefPageWindow( 2, GWINDOW, gppWindow2, GWINDOW00002, gppPage2 )
	GDefPageWindow( 3, GWINDOW, gppWindow3, GWINDOW00003, gppPage3 )
	GDefPageWindow( 4, GWINDOW, gppWindow4, GWINDOW00004, gppPage4 )
	GDefPageWindow( 10, GWINDOW, gppWindow10, GWINDOW00010, gppPage10 )
	GDefPageWindow( 11, GWINDOW, gppWindow11, GWINDOW00011, gppPage11 )
	GDefPageWindow( 12, GWINDOW, gppWindow12, GWINDOW00012, gppPage12 )
	GDefPageWindow( 13, GWINDOW, gppWindow13, GWINDOW00013, gppPage13 )
	GDefPageWindow( 14, GWINDOW, gppWindow14, GWINDOW00014, gppPage14 )
	GDefPageWindow( 15, GWINDOW, gppWindow15, GWINDOW00015, gppPage15 )
	GDefPageWindow( 16, GWINDOW, gppWindow16, GWINDOW00016, gppPage16 )
	GDefPageWindow( 17, GWINDOW, gppWindow17, GWINDOW00017, gppPage17 )
	GDefPageWindow( 18, GWINDOW, gppWindow18, GWINDOW00018, gppPage18 )
GEndClassCreateGWindow()

GClassModalGWindow( GPLC_DATATRACE_XGA_GUIStateScreen )
	GDefPageWindow( 2, GWINDOW, gppWindow2, GWINDOW00002, gppPage2 )
	GDefPageWindow( 3, GWINDOW, gppWindow3, GWINDOW00003, gppPage3 )
	GDefPageWindow( 4, GWINDOW, gppWindow4, GWINDOW00004, gppPage4 )
	GDefPageWindow( 10, GWINDOW, gppWindow10, GWINDOW00010, gppPage10 )
	GDefPageWindow( 11, GWINDOW, gppWindow11, GWINDOW00011, gppPage11 )
	GDefPageWindow( 12, GWINDOW, gppWindow12, GWINDOW00012, gppPage12 )
	GDefPageWindow( 13, GWINDOW, gppWindow13, GWINDOW00013, gppPage13 )
	GDefPageWindow( 14, GWINDOW, gppWindow14, GWINDOW00014, gppPage14 )
	GDefPageWindow( 15, GWINDOW, gppWindow15, GWINDOW00015, gppPage15 )
	GDefPageWindow( 16, GWINDOW, gppWindow16, GWINDOW00016, gppPage16 )
	GDefPageWindow( 17, GWINDOW, gppWindow17, GWINDOW00017, gppPage17 )
	GDefPageWindow( 18, GWINDOW, gppWindow18, GWINDOW00018, gppPage18 )
GEndClassModalGWindow()

GClassLoadGWindow( GPLC_DATATRACE_XGA_GUIStateScreen )
	GDefPageWindow( 2, GWINDOW, gppWindow2, GWINDOW00002, gppPage2 )
	GDefPageWindow( 3, GWINDOW, gppWindow3, GWINDOW00003, gppPage3 )
	GDefPageWindow( 4, GWINDOW, gppWindow4, GWINDOW00004, gppPage4 )
	GDefPageWindow( 10, GWINDOW, gppWindow10, GWINDOW00010, gppPage10 )
	GDefPageWindow( 11, GWINDOW, gppWindow11, GWINDOW00011, gppPage11 )
	GDefPageWindow( 12, GWINDOW, gppWindow12, GWINDOW00012, gppPage12 )
	GDefPageWindow( 13, GWINDOW, gppWindow13, GWINDOW00013, gppPage13 )
	GDefPageWindow( 14, GWINDOW, gppWindow14, GWINDOW00014, gppPage14 )
	GDefPageWindow( 15, GWINDOW, gppWindow15, GWINDOW00015, gppPage15 )
	GDefPageWindow( 16, GWINDOW, gppWindow16, GWINDOW00016, gppPage16 )
	GDefPageWindow( 17, GWINDOW, gppWindow17, GWINDOW00017, gppPage17 )
	GDefPageWindow( 18, GWINDOW, gppWindow18, GWINDOW00018, gppPage18 )
GEndClassLoadGWindow()

