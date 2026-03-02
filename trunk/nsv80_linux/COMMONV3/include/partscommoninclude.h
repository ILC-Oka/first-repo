
//#ifndef __PARTSCOMMONINCLUDE__
//#define __PARTSCOMMONINCLUDE__


#ifdef _OS9000

	#include <stdio.h>
	#include <stdlib.h>
	#include <string.h>
	#include <time.h>
	#include <io.h>
	#include <math.h>

	//PAWL(OS9�p)
	#include "utl_os9000.h"
	#include "MAUI/MAUI.H"
	#include "windows.h"
	#include "genifa.h"
	#include "gservice.h"
	#include "WinToOs9.h"
	#include "winemu.h"
	#include "tchar.h"

	//Include
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "MultiVendor.h"
	#include "ipssrun.h"
	#include "ippirun.h"
	#include "font.h"
	#include "extfont.h"
	#include "run.h"
	#include "PnlTable.h"
	#include "PnlTrend.h"
	#include "apt2api.h"
	#include "NSConst.h"
	#include "color.h"

	//PARTS_UTIL
	#include "PartsRunDef.h"

	//UTIL
	#include "nsbs.h"
	#include "rcdllh.h"
	#include "TagUtlDef.h"
	#include "Comp_Fread.h"		// ���k���̧�ٓW�J����(Comp_Fread)�p

#endif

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
	#define _WINERROR_

	#pragma warning(disable : 4996)
	#pragma warning(disable : 4018)
	#pragma warning(disable : 4244)


	#define	DISABLE_NS


	#include <string.h>
	#include <stdlib.h>
	#include <math.h>

	#include "utl_win.h"
	#include "os9000_dummy.h"
	#include "maui_dummy.h"
	#include "utl2_win.h"

	//Windows
	#include "../../WINEMUV3/tchar.h"

	//PAWL(Windows�p)
	#include "genifa.h"
	#include "gservice.h"

	//Common_UTIL
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "multivendor.h"
	#include "ipssrun.h"
	#include "IPPIRUN.H"
	#include "WinToOs9.h"
	#include "host.h"
	#include "Video_API.h"
	#include "../../WINEMUV3/winemu.h"
	#include "run.h"
	#include "PnlTable.h"
	#include "PnlTrend.h"
	#include "TagUtlDef.h"
	#include "apt2api.h"
	#include "NSConst.h"
	#include "color.h"

	#include "font.h"

	//PARTS_UTIL
	#include "PartsRunDef.h"

	//UTIL
	#include "nsbs.h"
	#include "../../WINEMUV3/rcdllh.h"

	#include "Comp_Fread.h"		// ���k���̧�ٓW�J����(Comp_Fread)�p

#endif //_WINDOWS

//===============================================================
//[NSV3 Porting]:: Changes for datalog
//===============================================================
#ifdef _LINUX
#define GETPTR_ADDR(bptr,offset) ((char *)bptr + bptr->offset)					//[NSV3 Porting]: for Datalog
	#define	__stdcall
	#define	__cdecl
	#define _MAX_PATH   260 /* max. length of full pathname */

	#define	DISABLE_NS

	#include <stdio.h>

	#include <string.h>
	#include <stdlib.h>
	#include <math.h>

	#include "utl_win.h"
	#include "os9000_dummy.h"
	#include "maui_dummy.h"

	#include "extfont.h"
	#include "Video_API.h"
	#include "utl2_win.h"

	#include "tchar.h"

	//PAWL(Windows�p)
	#include "genifa.h"
	#include "gservice.h"

	//Common_UTIL
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "ipssrun.h"
	#include "IPPIRUN.h"
	#include "WinToOs9.h"
	#include "host.h"

	#include "run.h"
	#include "pnltable.h"
	#include "pnltrend.h"
	#include "TagUtlDef.h"
	#include "apt2api.h"
	#include "nsconst.h"
	#include "COLOR.h"

	//PARTS_UTIL
	//#include "PartsRunDef.h"

	//UTIL
	#include "nsbs.h"

	#include "comp_fread.h"		// ���k���̧�ٓW�J����(Comp_Fread)�p
	#include "font.h"
	#include "PartsCommon.h"
#endif //
//#endif
