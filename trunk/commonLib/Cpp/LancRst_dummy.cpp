#ifdef NB_V1
#include <cstdint>
#endif
#include "CprocCommonInclude.h"
#include "LancRst.h"
#include <sys/reboot.h>
#include <portwr_common.h>
extern "C" void selfReset( void );
extern "C" bool isBatteryLow( void );

extern "C" uint32_t writeFram( uint32_t adrs, uint32_t bytes, const uint8_t *data );
extern "C" uint32_t readFram( uint32_t adrs, uint32_t bytes, uint8_t *data );

#ifdef DMALLOC
#include "dmalloc.h"
#endif


u_int16 getBatFLG(void)
{

	//bool flag = isBatteryLow();
	//printf("is battery low = %d\n",flag);
	return isBatteryLow();;
}
//====================================================
// [NSV3 Porting] sync files before reset to avoid corruption
//====================================================
u_int8 execute_reset(void)
{
	sync();
	system("systemctl reboot");
	//selfReset();
}

u_int8 getLANcinfo(void)
{
	// [NSV3 Porting]: TBD write code to detect ethernet
	return 1;
}

#ifdef _LINUX
/**************************************************************************************************************************/
/* Function name: 	ftpflag				  		    																	  */
/* Function description: FTP flag setting in FTP/VNC in FRAM 															  */
/* @Parameters Function parameters description: mode 1 = write, mode 0 = read ,uint_16 *value = data (1/0 =enable/disable)*/
/* @return return value	: error value																				      */
/* @note Date(2019.07.11) [NSV3] : planio 357																			  */
/**************************************************************************************************************************/


error_code ftpflag(u_int8 mode, u_int16 *value){
	error_code 	ec=0;
	path_id 	path;
	ss_pt_prm	pb;


	if (mode == 1) {
		if (*value > 1) {
			return(-1); /* フラグの値は0 or1 */
		}
		pb.addr = (u_int32)FTP_FLG_ADR;
		pb.data = (u_int32)(*value);
		pb.size = (char) 2;


		ec= writeFram(pb.addr,pb.size,(uint8_t*)value);
		if (ec!=0) {
			//_os_close(path);
			return ec;
		}
		//_os_close(path);
	}
	if (mode == 0) {
		pb.addr = (u_int32)FTP_FLG_ADR;
		pb.size = (char) 2;

		ec= readFram(pb.addr,pb.size,(uint8_t*)value);
		if (ec!=0) {

			return ec;
		}


		*value = pb.data;
	}

	return(0);
}
#endif