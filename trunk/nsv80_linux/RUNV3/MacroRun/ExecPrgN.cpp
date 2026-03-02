/*	@(h) ExecProgN.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(N??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

int ExecNEXTPAGE(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{

	ASSERT(pParam != NULL);

	IPSSPnlCommandButton(pParam->pHandle,4,0);
	return 0;
}
