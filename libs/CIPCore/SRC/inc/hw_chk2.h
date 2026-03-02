#include <sys/types.h>

#define		GETERR		0xFFFF

#define		BKLCON_NG	1
#define		BKLCON_OK	0

#define		LOWBATT		1
#define		HIGHBATT	0

#ifdef __cplusplus
extern "C" {
#endif
	error_code	hwchk_backlight( u_int32* dt );
#ifdef NB_V1
	error_code	hwchk_battery( UINT32* dt );
#else
	error_code	hwchk_battery( u_int32* dt );
#endif
#ifdef __cplusplus
}
#endif
