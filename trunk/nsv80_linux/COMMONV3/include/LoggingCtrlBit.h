/// Log‚‡ingCtrlBit.h
/// ƒƒMƒ“ƒO§Œäƒrƒbƒg—p’è‹`iNSV820@“úˆ³Œü‚¯‘Î‰žj

#ifndef	__LOGGING_CTRL_BIT_H__
#define	__LOGGING_CTRL_BIT_H__

typedef struct _DATALOGGERFILE_CTRL_BIT_INFO_ {
	bool bDataLoggerFileSaveMode;				// •Û‘¶ƒ‚[ƒh
												// false	:Šù‘¶—š—ð•Û‘¶
												// true		:V‹K—š—ð•Û‘¶
	ADDRESS_NUM pnlDataLoggerFileCtrlBitAddr[3];// §Œä—pƒrƒbƒg‚ÌƒAƒhƒŒƒX‚ð•Û‘¶
												// u0vFƒtƒ@ƒCƒ‹•Û‘¶ƒrƒbƒg
												// u1vFƒtƒ@ƒCƒ‹‰Šú‰»ƒrƒbƒg
												// u2vF•Û‘¶I—¹’Ê’mƒrƒbƒg
	NUM_NUM_RUN pnlDataLoggerFileCtrlBitNumr[3];// §Œä—pƒrƒbƒgƒAƒhƒŒƒX‚Ìƒ‚ƒjƒ^’l‚Ì
												//	Ši”[—pƒoƒbƒtƒ@
												// u0vFƒtƒ@ƒCƒ‹•Û‘¶ƒrƒbƒg
												// u1vFƒtƒ@ƒCƒ‹‰Šú‰»ƒrƒbƒg
												// u2vF•Û‘¶I—¹’Ê’mƒrƒbƒg
} DATALOGGERFILE_CTRL_BIT_INFO;

class _PANEL_RUN_GLOBAL;
typedef class _PANEL_RUN_GLOBAL PANEL_RUN_GLOBAL, *PPANEL_RUN_GLOBAL;

class _PANEL_RUN_WINDOW;
typedef class _PANEL_RUN_WINDOW PANEL_RUN_WINDOW, *PPANEL_RUN_WINDOW;

class _PANEL_USER_DLL;
typedef class _PANEL_USER_DLL PANEL_USER_DLL, *PPANEL_USER_DLL;

extern short PNLGetLoggingCtrlBitConfig(PPANEL_RUN_GLOBAL pprgGloba);
extern short PNLSetDefaultDataLoggerFileCtrlBit(PPANEL_RUN_GLOBAL pprgGlobal,
		PPANEL_RUN_WINDOW pprwGlobal, short nDataValid);
extern short PNLSetDeviceDataLoggerFileCtrlBit(PPANEL_RUN_GLOBAL pprgGlobal,
		PPANEL_RUN_WINDOW pprwGlobal, ULONG* pulCount, ULONG* pulSize,
		PRECV_MON prmVal, PENT_MON_HOST pemhLocal);
extern short PNLGetDataLoggerFileCtrlBit(PPANEL_RUN_GLOBAL pprgGlobal);
extern short PNLCheckDataLoggerFileCtrlBit(PANEL_USER_DLL* pudData);

#endif
