/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifdef __USAGE
%C	

%C is for peeping the EventPort on FinsGateway EventMemory.
#endif

#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <Fgw/FgwShmem.h>

void EmEventPort_peepPorts();

BOOL bExit = FALSE;
HANDLE hMem;
void signal_handler()
{
	bExit = TRUE;
}

int main()
{
	setbuf(stdout, 0);

	signal(SIGINT, signal_handler);
	signal(SIGPWR, signal_handler);

	for (;!bExit;)
	{
		printf("----------------\n");
		EmEventPort_peepPorts();
		sleep(1);
	}
	return 0;
}

