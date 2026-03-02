
GClassCBMP(  GWindow00017 )
	GDefCBMsg_GWindow00017(GWindow00017, GM_CB_ONRELEASE, GBUTTON00000, GWindow00017_GButton00000OnRelease )
	GDefCBMsg_GWindow00017(GWindow00017, GM_CB_ONRELEASE, GBUTTON00001, GWindow00017_GButton00001OnRelease )
	GDefCBMsg_GWindow00017(GWindow00017, GM_CB_ONRELEASE, GBUTTON00006, GWindow00017_GButton00006OnRelease )
GEndClassCBMP()

static const GFocusInformation pGButton00000FocusInformation =
{
	0,
	NULL
};

static const GFocusInformation pGButton00001FocusInformation =
{
	0,
	NULL
};

static const GFocusInformation pGLabel00004FocusInformation =
{
	0,
	NULL
};

static const GFocusInformation pGList00005FocusInformation =
{
	0,
	NULL
};

static const GFocusInformation pGButton00006FocusInformation =
{
	0,
	NULL
};

static const GFocusInformation pGSLine00002FocusInformation =
{
	0,
	NULL
};
static const GFocusInformation pGSLine00003FocusInformation =
{
	0,
	NULL
};

static const GButtonProperty pGButtonpProperty[3] =
{

	{{{GBUTTON, GBUTTON00000, 0, 0, 392, 26, GW_STYLE_CAPTION | GW_STYLE_VISIBLE | GW_STYLE_ENABLE, (GFocusInformation*)&pGButton00000FocusInformation, ID_PLANE1}}, ID_STRING00545,{15, 15, 15, GCAPTION_POS_LEFT, GCAPTION_POS_CENTER, 4, 4, 0, 0}, ID_FONT00000, ID_BORDER00193,{{FILL_BACK_COLOR, 7, 1}, ID_IMAGE00001},{{FILL_BACK_COLOR, 7, 1}, ID_IMAGE00001},{{FILL_BACK_COLOR, 7, 7}, ID_IMAGE00001},{{FILL_BACK_COLOR, 7, 7}, ID_IMAGE00001}, GBTN_ACT_MOMENTARY, GBTN_DISP_RECT, GFOCUS_EFFECT_NON,{GCSCROLL_SCROLL_DISABLE, GCSCROLL_ONE_SCROLL, 0, 100, 1, GCSCROLL_START_NOW},{GCBLINK_BLINK_DISABLE, GCBLINK_CHANGE_VISIBLE_STRING, 15}} ,
	{{{GBUTTON, GBUTTON00001, 364, 0, 26, 26, GW_STYLE_CAPTION | GW_STYLE_VISIBLE | GW_STYLE_ENABLE, (GFocusInformation*)&pGButton00001FocusInformation, ID_PLANE1}}, 0,{0, 15, 15, GCAPTION_POS_CENTER, GCAPTION_POS_CENTER, 0, 0, 0, 0}, ID_FONT00000, ID_BORDER00092,{{FILL_BACK_COLOR, 7, 14}, ID_IMAGE00001},{{FILL_BACK_COLOR, 7, 7}, ID_IMAGE00001},{{FILL_BACK_COLOR, 7, 7}, ID_IMAGE00001},{{FILL_BACK_COLOR, 7, 7}, ID_IMAGE00001}, GBTN_ACT_MOMENTARY, GBTN_DISP_RECT, GFOCUS_EFFECT_NON,{GCSCROLL_SCROLL_DISABLE, GCSCROLL_ONE_SCROLL, 0, 100, 1, GCSCROLL_START_NOW},{GCBLINK_BLINK_DISABLE, GCBLINK_CHANGE_VISIBLE_STRING, 15}} ,
	{{{GBUTTON, GBUTTON00006, 152, 338, 88, 40, GW_STYLE_CAPTION | GW_STYLE_VISIBLE | GW_STYLE_ENABLE, (GFocusInformation*)&pGButton00006FocusInformation, ID_PLANE1}}, ID_STRING00026,{0, 15, 15, GCAPTION_POS_CENTER, GCAPTION_POS_CENTER, 0, 0, 0, 0}, ID_FONT00000, ID_BORDER00066,{{FILL_BACK_COLOR, 7, 14}, ID_IMAGE00001},{{FILL_BACK_COLOR, 7, 7}, ID_IMAGE00001},{{FILL_BACK_COLOR, 7, 7}, ID_IMAGE00001},{{FILL_BACK_COLOR, 7, 7}, ID_IMAGE00001}, GBTN_ACT_MOMENTARY, GBTN_DISP_RECT, GFOCUS_EFFECT_NON,{GCSCROLL_SCROLL_DISABLE, GCSCROLL_ONE_SCROLL, 0, 100, 1, GCSCROLL_START_NOW},{GCBLINK_BLINK_DISABLE, GCBLINK_CHANGE_VISIBLE_STRING, 15}}
};
static const GLabelProperty pGLabelpProperty[1] =
{

	{{{GLABEL, GLABEL00004, 16, 34, 232, 24, GW_STYLE_CAPTION | GW_STYLE_VISIBLE, (GFocusInformation*)&pGLabel00004FocusInformation, ID_PLANE1}}, ID_STRING00543,{0, 15, 15, GCAPTION_POS_LEFT, GCAPTION_POS_CENTER, 0, 0, 0, 0}, ID_FONT00000,{GCSCROLL_SCROLL_DISABLE, GCSCROLL_ONE_SCROLL, 0, 100, 1, GCSCROLL_START_NOW},{GCBLINK_BLINK_DISABLE, GCBLINK_CHANGE_VISIBLE_STRING, 0}}
};
static const GListProperty pGListpProperty[1] =
{

	{{{GLIST, GLIST00005, 8, 66, 376, 262, GW_STYLE_VISIBLE | GW_STYLE_ENABLE | GW_STYLE_CAPTION, (GFocusInformation*)&pGList00005FocusInformation, ID_PLANE1}},{0, 15, 15, GCAPTION_POS_LEFT, 0, 0, 0, 0, 0}, ID_FONT00000, ID_BORDER00002, 7, 7, 7, 7, 7, 0, 32, 14, 256}
};
static const GSLineProperty pGSLinepProperty[2] =
{

	{{{GSLINE, GSLINE00002, 364, 0, 27, 27, GW_STYLE_VISIBLE, (GFocusInformation*)&pGSLine00002FocusInformation, ID_PLANE1}, 0, 1, 0},{364, 0, 390, 26}} ,
	{{{GSLINE, GSLINE00003, 365, 1, 25, 25, GW_STYLE_VISIBLE, (GFocusInformation*)&pGSLine00003FocusInformation, ID_PLANE1}, 0, 1, 0},{365, 25, 389, 1}}
};

static const GBaseWindowProperty *pProperty[8] =
{
	(const GBaseWindowProperty*) NULL,
	(const GBaseWindowProperty*) &pGButtonpProperty[0],
	(const GBaseWindowProperty*) &pGButtonpProperty[1],
	(const GBaseWindowProperty*) &pGSLinepProperty[0],
	(const GBaseWindowProperty*) &pGSLinepProperty[1],
	(const GBaseWindowProperty*) &pGLabelpProperty[0],
	(const GBaseWindowProperty*) &pGListpProperty[0],
	(const GBaseWindowProperty*) &pGButtonpProperty[2]
};

