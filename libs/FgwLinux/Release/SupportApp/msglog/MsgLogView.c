/*
 * (c) Copyright OMRON Corporation 2000
 * All Rights Reserved
 */
#ifdef __USAGE
%C administrate the Message Log.

%C [-h][-i<numRecs>][-d][-e|-E][-C][-m][-a<unitId>][-r]
-d: report in detail
-i: print last <numRecs> records
-C: clear all records
-e: enable capture
-E: disable capture
-m: print Log information
-a: add capture units
-r: reset capture units
-h: print help
#endif

#include <stdio.h>

#include <Fgw/FgwMsgLog.h>

/*---------------------------------------
 *
 *---------------------------------------*/
static void printUsage(
	char** av
	)
{
	printf("Usage: %s [-i<Int>][-C][-d] [-a<unitId>][-e|-E][-r] [-h|-m]\n", av[0]);
	printf("-i #: print last <Int> records\n");
	printf("-d  : report in Detail: [limit of dump: 32->%d]\n", cFgwMsgLog_DataSizeMax);
	printf("-C  : Clear all records\n");
	printf("***** Filter by unit number(s) *****\n");
	printf("-a #: Add capture units\n");
	printf("-e  : Enable  filter [default: Enabled]\n");
	printf("-E  : disable filter (Enable capturing all)\n");
	printf("-r  : Remove all unit numbers from filter\n");
	printf("*****\n");
	printf("-m  : print Memory log information\n");
	printf("-h  : print Help\n");
}
/*---------------------------------------
 *
 *---------------------------------------*/
int main(
	int ac,
	char** av
	)
{
	int numRecs = -1;
	BOOL bDetail = FALSE;

	/*------------------------------------------*/
	if ( FgwMsgLog_new() == NULL ) {
		printf("FgwMsgLog_new failed\n");
		goto lReturn;
	}
	{
		int opt;
	    extern int      opterr;
	    extern char     *optarg;
	    opterr = 0;
		while( (opt = getopt(ac, av, "CeEhmdra:i:")) != -1 )
		{
			switch(opt)
			{
			case 'r':
				FgwMsgLog_clearCaptureUnits();
				printf("cleared capture units\n");
				goto lReturn;
			case 'C':
				FgwMsgLog_clear();
				printf("cleared all records\n");
				goto lReturn;
			case 'a':
				{
					UNITID unitId = atoi(optarg);
					FgwMsgLog_addCaptureUnit(unitId);
					printf("added capture units(%d)\n", unitId);
				}
				goto lReturn;
			case 'e':
				FgwMsgLog_setFilter(TRUE);
				printf("filter ON\n");
				goto lReturn;
			case 'E':
				FgwMsgLog_setFilter(FALSE);
				printf("filter OFF\n");
				goto lReturn;
			case 'i':
				numRecs = atoi(optarg);
				//FgwMsgLog_get(numRecs, bDetail);
				break;
			case 'm':
				FgwMsgLog_printLog();
				goto lReturn;
			case 'd':
				bDetail = TRUE;
				break;
			case 'h':
				printUsage(av);
				goto lReturn;
			default:
				printUsage(av);
				goto lReturn;
			}
		}
	}

	FgwMsgLog_get(numRecs, bDetail);

lReturn:
	/*------------------------------------------*/
	FgwMsgLog_delete();

	return 0;
}
