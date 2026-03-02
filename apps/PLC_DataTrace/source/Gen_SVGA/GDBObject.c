#include "GDBObject.h"

#ifdef  WIN32

#include <wchar.h> 
#define DEFINED_PATTERN( type )\
	if( wcscmp( L###type, szTypeName ) == 0 ){\
		*nSize = sizeof( type );\
		return TRUE;\
	}\

short GPIMenuService_SizeOfGDBType( const wchar_t* szTypeName, unsigned int* nSize )
{
	if(!nSize){
		return FALSE;
	}
/*{{_GDB_GETOBJECT_SIZE_*/
	DEFINED_PATTERN(INT);
	DEFINED_PATTERN(INT*);
	DEFINED_PATTERN(GTCHAR);
	DEFINED_PATTERN(GTCHAR*);
/*}}_GDB_GETOBJECT_SIZE_*/
	return FALSE;
}
#endif/*WIN32*/

