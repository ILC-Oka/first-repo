#include "runv3commoninclude.h"
#include "gs.h"
#include "genifa.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

_AGSWINDOW_SYS::_AGSWINDOW_SYS()
: windev( xw::Display::GetDefault() )
{
	pagsList = NULL;	
	memset(&agsUser, 0, sizeof(agswindow));
	sFirstFg = 1;
	ulGetDCCount = 0;
	pvUserData = NULL;
	memset(&rectClient, 0, sizeof(rectClient));
	memset(&rectView, 0, sizeof(rectClient));
	memset(&clip_r, 0, sizeof(rectClient));
	memset(&phy_clip_r, 0, sizeof(rectClient));
	icon_slot = (char*)NULL;
	in_sub = 0;
	poly_pts = (point*)NULL;
	num_pts = 0;
	poly_space = 0;
	
	agsUser.pensize.X  = 1;
	agsUser.pensize.Y  = 1;

	x = 0;
	y = 0;
	w = 0;
	h = 0;
	nOffScr = 0;
	nRgn = 0;

	nPassWord = 0;

	do_trans = 0;
	trans_color_idx = 0;
	font_color_idx = 0;
	do_offscreen = 0;
}

xw::GC& _AGSWINDOW_SYS::drwctx()
{
	return (do_offscreen && nOffScr) ? drwctxoff : _drwctx;
}

//winstat.widthの代用
short _AGSWINDOW_SYS::GetWidth()
{
	xw::Rect rect;
	win.GetRect(rect);
	return rect.width;
}

//winstat.heightの代用
short _AGSWINDOW_SYS::GetHeight()
{
	xw::Rect rect;
	win.GetRect(rect);
	return rect.height;
}
