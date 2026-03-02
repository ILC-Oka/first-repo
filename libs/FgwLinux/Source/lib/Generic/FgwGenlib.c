/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rgihts Reserved
 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "FgwConfig.h"
#include "FgwGenlib.h"

#ifdef cFgwPlatform_Linux
//==================================================
//	strrev
//==================================================
char* strrev(
	char* str
	)
{
	int length;
	char tmpChar;
	char* head;
	char* tail;
	int index;

	if ( str == NULL)
		return str;

	length = strlen(str);
	if ( length <= 0 )
		return str;

	for ( index = 0, head = str, tail = str+length-1; index < (length/2); index++ )
	{
		tmpChar = *head;
		*head++ = *tail;
		*tail-- = tmpChar;
	}
	return str;
}
#endif //ifdef cFgwPlatform_Linux
//==================================================
// FgwString_cutHeadSpace
//   SP|TAB CHARs NULL-> CHARs NULL
//	 return value: string - non-space string pointer
//	               NULL - consisted only space
//==================================================
char* FgwString_cutHeadSpace(
	LPCTSTR string
	)
{
	if ( string == NULL )
		return NULL;

	for (;*string != '\0'; string++)
		if ( ! isspace(*string) )
			return string;
	return NULL;
}
//==================================================
// FgwString_cutTailSpace
//   SP|TAB CHARs NULL-> CHARs NULL
//	 return value: string - non-space string pointer
//	               NULL - consisted only space
//==================================================
char* FgwString_cutTailSpace(
	LPCTSTR string
	)
{
	if ( string == NULL )
		return NULL;

	string = strrev( string);
	string = FgwString_cutHeadSpace(string);
	if ( string == NULL )
	{
		return NULL;
	}

	return strrev(string);
}
//==================================================
// FgwString_cutHeadAndTailSpace
//   SP|TAB CHARs NULL-> CHARs NULL
//	 return value: string - non-space string pointer
//	               NULL - consisted only space
//==================================================
char* FgwString_cutHeadAndTailSpace(
	LPCTSTR string
	)
{
	string = FgwString_cutHeadSpace(string);
	if ( string == NULL )
		return string;
	return FgwString_cutTailSpace(string);
}
