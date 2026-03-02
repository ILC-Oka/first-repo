/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifdef __USAGE
%C	

%C is for peeping the UnitTable on FinsGateway Messaging.
#endif

#include <stdlib.h>
#include <stdio.h>
#include <Fgw/FgwShmem.h>

int	main(int ac, char* av[])
{
	extern void FgwMsgUnit_peepUnitTable();
	setbuf(stdout, 0);

	(void)av;

	do
	{
		printf("----------------\n");
		FgwMsgUnit_peepUnitTable();
		sleep(1);
	}
	while( ac < 2 );

	return	0;
}

