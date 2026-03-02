
#ifndef __VLACOMMONINCLUDE__
#define __VLACOMMONINCLUDE__

#ifdef _OS9000


#include <stdio.h>
	#include <stdlib.h>
	#include <string.h>
	#include <time.h>
	#include <io.h>
	#include <math.h>
	#include <ctype.h>
	#include <modes.h>
	#include <process.h>
	#include <memory.h>

	//Finsgateway
//	#define BOOL C_BOOL
//	#define BOOLEAN C_BOOLEAN
//	#include "FinsGW.h"
//	#include "FgwGenlib.h"
//	#include "FinsResp.h"
//	#include "FgwMsgLog.h"
//	#include "FgwError.h"
//	#include "EvtMem.h"
	#include "EmErrorId.h"

//	#undef BOOLEAN
//	#undef BOOL
//	#undef MAX_PATH

	//PAWL(OS9p)
	#include "utl_os9000.h"
	#include "MAUI/MAUI.H"
	#include "windef.h"
	#include "winbase.h"
	#include "windows.h"
	#include "genifa.h"
	#include "gservice.h"
	#include "WinToOs9.h"
	#include "winemu.h"
	#include "tchar.h"
	#include "UNIX/stat.h"
	#undef DM_COPY	
	#include "sg_codes.h"
	#include "srvcb.h"	 
	#include "dir.h"

	//Common_UTIL
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "multivendor.h"
	#include "ipssrun.h"
	#include "IPPIRUN.h"
	#include "run.h"
	#include "apt_commrun.h"
	#include "host.h"
	#include "PnlDlog.h"

	//UTIL
	#include "rcdllh.h"
	#include "nsbs.h"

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

	#pragma warning(disable : 4996)
	#pragma warning(disable : 4018)

	#include <stdio.h>
	#include <stdlib.h>
	#include <io.h>
	#include <time.h>

	#include "utl_win.h"
	#include "os9000_dummy.h"
	#include "maui_dummy.h"
	#include "utl2_win.h"

	//Windows
	#include "..\\..\\WINEMUV3\\tchar.h"

	//PAWL(Windowsp)
	#include "genifa.h"
	#include "gservice.h"

	//Finsgateway
	#include "finsgateway_dummy.h"

	//Common_UTIL
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "MultiVendor.h"
	#include "ipssrun.h"
	#include "ippirun.h"
	#include "WinToOs9.h"
	#include "host.h"
	#include "Video_API.h"
	#include "..\\..\\WINEMUV3\\winemu.h"
	#include "run.h"

	//UTIL
	#include "..\\..\\WINEMUV3\\rcdllh.h"
	#include "nsbs.h"

#endif

//===============================================================
//[NSV3 Porting]:: Datalog Changes
//===============================================================
#ifdef _LINUX
#define GETPTR_ADDR(bptr,offset) ((char *)bptr + bptr->offset)				//[NSV3 Porting]: for Datalog
	#include <stdio.h>
	#include <stdlib.h>
	#include <string.h>
	#include <time.h>
	#include <limits.h>
	
	#include "utl_win.h"
	#include "os9000_dummy.h"
	#include "maui_dummy.h"
	#include "extfont.h"
	#include "Video_API.h"
	#include "utl2_win.h"
	#include "datamodule_dummy.h"
	//Windows
	#include "tchar.h"

	//PAWL(Windowsp)
	#include "genifa.h"
	#include "gservice.h"

	//Finsgateway
	#include "finsgateway_dummy.h"

	//Common_UTIL
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "multivendor.h"
	#include "ipssrun.h"
	#include "IPPIRUN.h"
	#include "WinToOs9.h"
	#include "host.h"
	#include "run.h"

	//UTIL
	#include "nsbs.h"
	
#endif

#endif
