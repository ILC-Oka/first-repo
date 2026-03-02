/*
 * utime() for OS-9000
 *      header
 */
/*
#include <const.h>
#include <modes.h>
#include <types.h>
#include <rbf.h>
#include <sg_codes.h>
#include <time.h>
*/

/* ANSI I/F definition	*/
typedef struct {
	time_t	actime;						/* access time			*/
	time_t	modtime;					/* modification time	*/
	time_t	chgtime;					/* change   time	*/
} S_UTIMBUF;

/* access and modify time-stamp update service */
extern error_code utime( char*, S_UTIMBUF* );
extern time_t bcdtotimet( char* );
