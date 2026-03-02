
#ifndef __RUNV3COMMONINCLUDE__
#define __RUNV3COMMONINCLUDE__

#ifdef _OS9000
	#include "stdio.h"
	#define	_OPT_PROTOS
	#include "stdlib.h"
	#include "string.h"
	#include "time.h"
	#include "modes.h"

	//PAWL(OS9�p)
	#include "MAUI/MAUI.H"
	#include "windows.h"
	#include "genifa.h"
	#include "gservice.h"
	#include "WinToOs9.h"
	#include "winemu.h"
	#include <ctype.h>
	#include "tchar.h"

	//PARTS_UTIL
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "MultiVendor.h"
	#include "ipssrun.h"
	#include "ippirun.h"
	#include "pnlalarm.h"
	#include "pnlTrend.h" 
	#include "pnlshare.h"
	#include "PnlTable.h"
	#include "run.h"
	#include "dblock.h"
	#include "DblkRun.h"
	#include "memory.h"
	//#include "dlogrun.h"
	#include "PnlOpelog.h"
	#include "PnlDlog.h"
	#include "StructOpelog.h"

	#include "DatMod.h"


	//UTIL
	#include "nsbs.h"
	#include "nsconst.h"
	#include "rcdllh.h"
	#include "TagUtlDef.h"
	#include "tagutl.h"
	#include "TagUtl.h"

	#include "MacroDef.h"
	#include "C:\MWOS\PROJECTS\APT_SH4\RUNV3\MacroRun\MacroRun.h"

	#include "Comp_Fread.h"		// ���k���̧�ٓW�J���(Comp_Fread)�p

	#include "RCDLLH.H"
	#include "apthwchk.h"
//	#include "comsub.h"

	#include "CFfuncs.h"	// CF�A�N�Z�X�֐��p 2002.04.03 T.Shimizu
	#include "dir.h"		/*[NSV700M]�O��Ӽޭ�ًN�����CF���������ނƁARUN�ɖ߂�Ƃ���ۯ����錏�ɑΉ�*/

#endif //_OS9000

#ifdef _WINDOWS
	#define _WINDEF_
	#define _WINBASE_
	#define _WINGDI_
	#define _WINUSER_
	#define _WINNLS_
	#define	_WINCON_
	#define VER_H
	#define _WINREG_
	#define _WINNETWK_
	#define _DDEHEADER_INCLUDED_
	#define _INC_DDEMLH
	#define _LZEXPAND_
	#define _INC_MMSYSTEM
	#define __RPCASYNC_H__	
	#define _INC_SHELLAPI
	#define _WINPERF_
	#define __WINCRYPT_H__
	#define __WINEFS_H__
	#define __wtypes_h__
	#define _WINIOCTL_
	#define _WINSCARD_H_
	#define _BASETSD_H_
	#define __RPCDCE_H__
	#define __RPCNSI_H__
	#define _PRSHT_H_
	#define _WINSPOOL_
	#define __RPCNSIP_H__
	#define __RPCNDR_H__
	#define __unknwn_h__
	#define __objidl_h__
	#define _OBJBASE_H_
	#define _OLEAUTO_H_
	#define __oleidl_h__
	#define _OLE2_H_
	#define _INC_COMMDLG
	#define __STRALIGN_H_
	#define _WINSVC_
	#define _IMM_
	#define _WINSOCKAPI_

	#pragma warning(disable : 4996)
	#pragma warning(disable : 4018)
	#pragma warning(disable : 4312)


	#include <string.h>
	#include <stdlib.h>
	#include <io.h>

	#include "utl_win.h"
	#include "os9000_dummy.h"
	#include "maui_dummy.h"
	#include "utl2_win.h"

	//Windows
	#include "..\\..\\WINEMUV3\\tchar.h"

	//PAWL(Windows�p)
	#include "genifa.h"
	#include "gservice.h"

	//Common_UTIL
	#include "host.h"
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "MultiVendor.h"
	#include "ipssrun.h"
	#include "ippirun.h"
	#include "Video_API.h"
	#include "..\\..\\WINEMUV3\\winemu.h"
	#include "run.h"
	#include "pnlalarm.h"
	#include "pnlTrend.h" 
	#include "pnlshare.h"
	#include "PnlTable.h"
	#include "DBlock.h"
	#include "dblkrun.h"
	#include "memory.h"
	#include "PnlOpelog.h"
	#include "PnlDlog.h"
	#include "StructOpelog.h"

	#include "DatMod.h"

	//UTIL
	#include "nsbs.h"
	#include "nsconst.h"
	#include "tagutl.h"

	#include "MacroDef.h"
	#include "C:\MWOS\PROJECTS\APT_SH4\RUNV3\MacroRun\MacroRun.h"

	#include "..\\..\\WINEMUV3\\RCDLLH.H"
	#include "..\\..\\WINEMUV3\\apthwchk.h"
	#include "..\\..\\WINEMUV3\\comsub.h"

#endif //_WINDOWS

#ifdef _LINUX

	#include <sys/types.h>
	#include <sys/stat.h>
	#include <stdio.h>
	#include <string.h>
	#include <stdlib.h>
	#include <math.h>
	#include <stddef.h>
	#include <time.h>
	#include <unistd.h>
	#include <sys/time.h>
	#include <ctype.h>
	#include <limits.h>
	
	#include "utl_win.h"
	#include "os9000_dummy.h"
	#include "maui_dummy.h"
	#include "extfont.h"
	#include "Video_API.h"
	#include "utl2_win.h"
	#include "datamodule_dummy.h"
	#include "tchar.h"
	#include "apthwchk.h"
	
		//PAWL(Windows�p)
	#include "genifa.h"
	#include "gservice.h"
	
	//#include "structaddr.h" //a__
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "multivendor.h"

	#include "ipssrun.h"
	#include "IPPIRUN.h"
	#include "run.h"
	#include "pnltrend.h"

	#include "TagUtlDef.h"

	#include "pnlalarm.h"
	#include "PnlOpelog.h"
	#include "PnlShare.h"

	#include "nsbs.h"
	#include "nsconst.h"
	//#include "winemu.h"
	#include "MacroDef.h"
	#include "../../RUNV3/MacroRun/MacroRun.h"
	#include "RCDLLH.h"
//#include "C200com.h"

#endif //_LINUX

#endif //__RUNV3COMMONINCLUDE__

