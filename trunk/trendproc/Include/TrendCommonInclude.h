/*
 * TrendCommonInclude.h
 *
 *  Created on: 22-Aug-2018
 *      Author: ashish
 */

#ifndef INCLUDE_TRENDCOMMONINCLUDE_H_
#define INCLUDE_TRENDCOMMONINCLUDE_H_
//========================================================================================
//  [NSV3 Porting] : Get address from shared memory by adding offset to base pointer address
//========================================================================================
#define GETPTR_ADDR(bptr,offset) ((char *)bptr + bptr->offset)			//[NSV3 Porting]


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <memory.h>
#include <sys/signal.h>
#include <sys/types.h>
#include <sys/errno.h>
#include <memory.h>
#include <sys/stat.h>
#include <time.h>
#include <ctype.h>
#ifndef NB_V1
#include <sys/io.h>
#endif
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>

	#include "utl_win.h"
	#include "os9000_dummy.h"
	#include "maui_dummy.h"
	#include "extfont.h"
	#include "Video_API.h"
	#include "utl2_win.h"
	#include "datamodule_dummy.h"
	#include "tchar.h"
	#include "apthwchk.h"

	#include "genifa.h"
	#include "gservice.h"

	//#include "structaddr.h" //a__
	#include "pnlcomm.h"
	#include "partscomm.h"
	#include "multivendor.h"

	#include "ipssrun.h"
	#include "IPPIRUN.h"
	#include "run.h"
	#include "dlogrun.h"
	#include "pnltrend.h"

	#include "TagUtlDef.h"

	#include "pnlalarm.h"
	#include "PnlOpelog.h"
	#include "PnlShare.h"

	#include "nsbs.h"
	#include "nsconst.h"
//========================================================
// [NSV3 Porting]: To be removed after complete merging
//========================================================
short WINAPI PNLReadLocalDev(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, bool noRetry);

#endif /* INCLUDE_TRENDCOMMONINCLUDE_H_ */
