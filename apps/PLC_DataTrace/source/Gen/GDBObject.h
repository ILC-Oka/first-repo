#ifndef _GDBOBJECT_H_
#define _GDBOBJECT_H_

#include "genifa.h"
#include "gwdb.h"

#ifdef __cplusplus
extern "C" {
#endif

/*{{_GDB_TYPE_DEF_*/
#ifndef INT
typedef int INT;	/* êÆêî */
#endif/*INT*/
#ifndef GTCHAR
/*typedef GTCHAR GTCHAR;*/	/* ï∂éö */
#endif/*GTCHAR*/


/*}}_GDB_TYPE_DEF_*/

/*{{_GDB_OBJECT_ID_*/
/*}}_GDB_OBJECT_ID_*/

#ifdef WIN32
short GPIMenuService_SizeOfGDBType( const wchar_t* szTypeName, unsigned int* nSize );
#endif/*WIN32*/

#ifdef __cplusplus
};
#endif
#endif /* _GDBOBJECT_H_ */
